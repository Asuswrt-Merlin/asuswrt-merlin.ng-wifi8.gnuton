/*
 *  WCM client specific functions
 *
 * Copyright (C) 2026, Broadcom. All Rights Reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
 * SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION
 * OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
 * CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 *
 *
 * <<Broadcom-WL-IPTag/Open:>>
 *
 * $Id: $
 */

#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <bcmutils.h>
#include <bcmendian.h>
#include <linux/if.h>
#include <linux/sockios.h>
#include <linux/ethtool.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <bcmstdlib_s.h>
#include <wlioctl_supp.h>
#include <wcm.h>
#include <bcm_wcm.h>

/* WCM client connection state machine */
enum {
	WCM_SVR_ST_IDLE = 0,
	WCM_SVR_ST_REQUESTED = 1,
	WCM_SVR_ST_ACTIVE = 2,
	WCM_SVR_ST_TIMEOUT = 3,
	WCM_SVR_ST_ERROR = 4,
	WCM_SVR_ST_LAST
};

typedef struct {
	uint state;
	int tcp_sock;
	struct sockaddr_in addr;
	struct sockaddr_in6 addr_ipv6;
#ifdef WCM_UDP_KEEP_ALIVE
	int sa_udp_port;
	int udp_sock;
	struct sockaddr_in udp_addr;
#endif /* WCM_UDP_KEEP_ALIVE */
	uint16 seq_num;			// control msg sequence
	uint32 pkt_cnt;			// num packets received
	struct timeval last_rx;		// keep alive timestamp
	struct timeval last_alive_tx;
} wcm_server_conn_info_t;

typedef struct {
	wcm_info_t *wcm;
	uint num_if;
	struct sockaddr_in addr;
	struct sockaddr_in6 addr_ipv6;
	struct ifreq ifr[MAX_NUM_WLAN_INTERFACE];
	wlc_rev_info_t revinfo[MAX_NUM_WLAN_INTERFACE];
	wcm_server_conn_info_t server_conn_info;
} wcm_client_info_t;

/* Global Variables */
wcm_client_info_t wcm_client_info;

#ifdef WCM_UDP_KEEP_ALIVE
void wcm_clt_send_udp_keep_alive_msg(wcm_client_info_t *wcm_client);
#endif /* WCM_UDP_KEEP_ALIVE */

void
wcm_clt_send_keep_alive_msg(wcm_client_info_t *wcm_client)
{
#ifdef WCM_UDP_KEEP_ALIVE
	wcm_info_t *wcm = wcm_client->wcm;
#endif /* WCM_UDP_KEEP_ALIVE */
	struct timezone tz;
	wcm_server_conn_info_t *conn_info = &wcm_client->server_conn_info;
	wcm_keep_alive_t keep_alive;
	if (cfg_print_events) {
		WCM_PRINTF_EVENT("%s: >>>> WCM: sending keep alive. sock:%d\n",
			__FUNCTION__, conn_info->tcp_sock);
		print_sockaddr("send keep alive msg to server:",
			&wcm_client->server_conn_info.addr);
	}

	wcm_hdr_init(&keep_alive.hdr, WCM_MSG_ALIVE, conn_info->seq_num++);
	keep_alive.pkt_cnt = hton32(conn_info->pkt_cnt);

	send(conn_info->tcp_sock, &keep_alive, sizeof(keep_alive), 0);
	gettimeofday(&conn_info->last_alive_tx, &tz);

#ifdef WCM_UDP_KEEP_ALIVE
	if (wcm->udp_keep_alive_en) {
		wcm_clt_send_udp_keep_alive_msg(wcm_client);
	}
#endif /* WCM_UDP_KEEP_ALIVE */
}

void
wcm_clt_process_keep_alive_msg(wcm_client_info_t * wcm_client, char* buffer, int msg_size)
{
	wcm_server_conn_info_t *conn_info = &wcm_client->server_conn_info;

	WCM_PRINTF_EVENT("%s: <<<< WCM: process keep alive from client sock:%d time:%lld\n",
		__FUNCTION__, conn_info->tcp_sock, (long long)(conn_info->last_rx.tv_sec));

	if (msg_size != sizeof(wcm_keep_alive_t)) {
		WCM_PRINTF("%s: Error unexpect msg size. WCM keep alive from server sock:%d."
			" Expected:%d received:%d \n", __FUNCTION__, conn_info->tcp_sock,
			(int)sizeof(wcm_keep_alive_t), msg_size);
		conn_info->state = WCM_SVR_ST_ERROR;
		return;
	}
}

void
wcm_clt_send_connect_req_msg(wcm_client_info_t *wcm_client)
{
	wcm_server_conn_info_t *conn_info = &wcm_client->server_conn_info;
	wcm_client_connect_req_t conn_req;
	uint idx, i;

	wcm_hdr_init(&conn_req.hdr, WCM_MSG_CONN_REQ, conn_info->seq_num++);
	conn_req.num_if = hton16(wcm_client->num_if);

	if (cfg_print_events) {
		WCM_PRINTF_EVENT("%s: >>>> WCM: sending connect request. sock:%d num_wif:0x%d\n",
			__FUNCTION__, conn_info->tcp_sock, wcm_client->num_if);
		print_sockaddr("send connect request to server:",
			&wcm_client->server_conn_info.addr);
	}

	for (idx = 0; idx < MAX_NUM_WLAN_INTERFACE; idx++) {
		uint32* s_revinfo = (uint32*)&wcm_client->revinfo[idx];
		uint32* d_revinfo = (uint32*)&conn_req.revinfo[idx];

		for (i = 0; i < sizeof(wlc_rev_info_t)/sizeof(uint32); i++) {
			d_revinfo[i] = hton32(s_revinfo[i]);
		}
	}

	send(conn_info->tcp_sock, &conn_req, sizeof(conn_req), 0);

	conn_info->state = WCM_SVR_ST_REQUESTED;
}

void
wcm_clt_send_connect_confirm_msg(wcm_client_info_t *wcm_client, uint status)
{
	wcm_server_conn_info_t *conn_info = &wcm_client->server_conn_info;
	wcm_client_connect_confirm_t conn_confirm;

	WCM_PRINTF_EVENT("%s: >>>> WCM: sending connect confirm. sock:%d status:0x%x\n",
		__FUNCTION__, conn_info->tcp_sock, status);

	wcm_hdr_init(&conn_confirm.hdr, WCM_MSG_CONN_CONFIRM, conn_info->seq_num++);
	conn_confirm.status = hton16(status);

	send(conn_info->tcp_sock, &conn_confirm, sizeof(conn_confirm), 0);
}

int
wcm_configure_template_header(wcm_client_info_t *wcm_client)
{
	int i, status = 0;
	wcm_conn_config_t conn_config;
	struct ifreq *ifr;

	wcm_server_conn_info_t *conn_info = &wcm_client->server_conn_info;
	wcm_info_t *wcm = wcm_client->wcm;

	// update WCM template memory
	conn_config.ip_type = wcm->server_ip_type;
#ifdef WCM_UDP_KEEP_ALIVE
	conn_config.sa_udp_port = conn_info->sa_udp_port;
#endif	/* WCM_UDP_KEEP_ALIVE */
	conn_config.base_da_udp_port = wcm->udp_base_port;

	// copy local IP address info
	conn_config.local_ip = ntoh32(wcm_client->addr.sin_addr.s_addr);
	memcpy_s(&conn_config.local_ipv6, sizeof(conn_config.local_ipv6),
		&wcm_client->addr_ipv6.sin6_addr.s6_addr,
		sizeof(wcm_client->addr_ipv6.sin6_addr.s6_addr));

	// copy server IP address info
	conn_config.server_ip = ntoh32(conn_info->addr.sin_addr.s_addr);
	memcpy_s(&conn_config.server_ipv6, sizeof(conn_config.server_ipv6),
		&conn_info->addr_ipv6.sin6_addr.s6_addr,
		sizeof(conn_info->addr_ipv6.sin6_addr.s6_addr));

	// handle special local loopback case
	if (conn_config.local_ip == conn_config.server_ip) {
		// increment local_ip to avoid Linux IP stack toss loopback frame on
		// non-loopback interace
		conn_config.local_ip++;
	}

	WCM_PRINTF_VERBOSE("%s: IP type:%d Local IP:0x%08X server IP:0x%08X "
		"sa_udp_port:%d(0x%04X) Port:%d(0x%04X)\n", __FUNCTION__,
		conn_config.ip_type, conn_config.local_ip, conn_config.server_ip,
		conn_config.sa_udp_port, conn_config.sa_udp_port,
		conn_config.base_da_udp_port, conn_config.base_da_udp_port);

	for (i = 0; i < MAX_NUM_WLAN_INTERFACE; i++) {
		ifr = &wcm_client->ifr[i];
		if (ifr->ifr_name[0] == '\0') continue;

		status = wl_iovar_set(ifr->ifr_name, "wcm_conn_config", &conn_config,
				sizeof(wcm_conn_config_t));
		if (status) {
			WCM_PRINTF("%s: iovar(wcm_conn_config) failed. err:%d. \n",
			__FUNCTION__, status);
		}
	}

	return status;
}

void
wcm_clt_process_connect_resp_msg(wcm_client_info_t * wcm_client, char* buffer, int msg_size)
{
	wcm_server_conn_info_t *conn_info = &wcm_client->server_conn_info;
	wcm_info_t *wcm = wcm_client->wcm;
	uint status = WCM_STATUS_OK;
	wcm_server_connect_resp_t* conn_resp = (wcm_server_connect_resp_t*) buffer;

	wcm->udp_base_port = ntoh16(conn_resp->udp_base_port);

	WCM_PRINTF_EVENT("%s: <<<< WCM: Client conn resp received. status:0x%x base UDP port:%d\n",
		__FUNCTION__, ntoh16(conn_resp->status), wcm->udp_base_port);

	if (msg_size != sizeof(wcm_server_connect_resp_t)) {
		WCM_PRINTF("%s: Error unexpect msg size. WCM conn resp from server sock:%d."
			" Expected:%d received:%d \n", __FUNCTION__, conn_info->tcp_sock,
			(int)sizeof(wcm_server_connect_resp_t), msg_size);
		conn_info->state = WCM_SVR_ST_ERROR;
		return;
	}

	if (ntoh16(conn_resp->status) != WCM_STATUS_OK) {
		WCM_PRINTF("%s: WCM: connect request failed. response status:0x%x\n",
			__FUNCTION__, ntoh16(conn_resp->status));
		conn_info->state = WCM_SVR_ST_ERROR;
	} else {
		// connection success
		// update WCM template memory
		conn_info->state = WCM_SVR_ST_ACTIVE;
		if (wcm_configure_template_header(wcm_client)) {
			WCM_PRINTF("%s: WCM: wcm_configure_template_header() failed. status:0x%x\n",
				__FUNCTION__, status);
			conn_info->state = WCM_SVR_ST_ERROR;
			status = WCM_STATUS_ERR;
		}
		// send connection confirmation msg to server
		wcm_clt_send_connect_confirm_msg(wcm_client, status);
	}
}

void
wcm_clt_process_server_msg(wcm_client_info_t *wcm_client, uint sock, char* buffer, int msg_size)
{
	wcm_hdr_t* hdr = (wcm_hdr_t*) buffer;
	uint16 type = ntoh16(hdr->type);
	struct timezone tz;

	gettimeofday(&wcm_client->server_conn_info.last_rx, &tz);

	if (wcm_client->server_conn_info.state == WCM_SVR_ST_TIMEOUT) {
		wcm_client->server_conn_info.state = WCM_SVR_ST_ACTIVE;
	}

	switch (type) {
	case (WCM_MSG_CONN_RESP):
		wcm_clt_process_connect_resp_msg(wcm_client, buffer, msg_size);
		break;
	case (WCM_MSG_ALIVE):
		wcm_clt_process_keep_alive_msg(wcm_client, buffer, msg_size);
		break;
	default:
		WCM_PRINTF("WCM: Error: Unknown msg type(0x%X)\n", type);
	}
}

void
wcm_clt_connection_watchdog_handler(int signum)
{
	wcm_client_info_t *wcm_client = &wcm_client_info;
	wcm_info_t *wcm = wcm_client->wcm;
	wcm_server_conn_info_t *conn_info = &wcm_client->server_conn_info;
	int diff_sec;
	struct timezone tz;
	struct timeval curr_time;

	gettimeofday(&curr_time, &tz);

	switch (conn_info->state) {
	case WCM_SVR_ST_ACTIVE:
		// 1) send keep alive mesg
		wcm_clt_send_keep_alive_msg(wcm_client);
		// 2) check last connection update time
		diff_sec = curr_time.tv_sec - conn_info->last_rx.tv_sec;
		if (diff_sec > WCM_CONNECTION_TIMEOUT) {
			conn_info->state = WCM_SVR_ST_TIMEOUT;
			WCM_PRINTF("WCM: TCP connection to server timeout for %d seconds.\n",
				diff_sec);
		}
		break;
	case WCM_SVR_ST_TIMEOUT:
	case WCM_SVR_ST_ERROR:
		// shutdown client
		wcm_client_stop(wcm);
		break;
	case WCM_SVR_ST_IDLE:
	case WCM_SVR_ST_REQUESTED:
	default:
		// do nothing
		break;
	}
}

void
wcm_clt_connection_watchdog_cleanup(wcm_info_t *wcm)
{
	struct itimerval* timer = &wcm->watchdog_timer;

	// Configure the timer to expire every 2 seconds
	timer->it_value.tv_sec = 0;        // Initial delay
	timer->it_value.tv_usec = 0;
	timer->it_interval.tv_sec = 0;     // Interval for periodic timer
	timer->it_interval.tv_usec = 0;

	// Stop the timer
	if (setitimer(ITIMER_REAL, timer, NULL) == -1) {
		WCM_PRINTF("setitimer");
		exit(EXIT_FAILURE);
	}
}

void
wcm_clt_connection_watchdog_start(wcm_info_t *wcm)
{
	struct itimerval* timer = &wcm->watchdog_timer;
	struct sigaction sa;

	// Setup the signal handler for SIGALRM
	sa.sa_handler = wcm_clt_connection_watchdog_handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);

	if (sigaction(SIGALRM, &sa, NULL) == -1) {
		WCM_PRINTF("sigaction");
		exit(EXIT_FAILURE);
	}

	// Configure the timer to expire every 2 seconds
	timer->it_value.tv_sec = 2; // set initial delay
	timer->it_value.tv_usec = 0;
	// Interval for periodic timer
	timer->it_interval.tv_sec = WCM_KEEP_ALIVE_INTERVAL;
	timer->it_interval.tv_usec = 0;

	// Start the timer
	if (setitimer(ITIMER_REAL, timer, NULL) == -1) {
		WCM_PRINTF("setitimer");
		exit(EXIT_FAILURE);
	}
}

static int
wl_get_dev_type(struct ifreq *ifr)
{
	int s;
	int ret;
	struct ethtool_drvinfo info;

	/* open socket to kernel */
	if ((s = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
		WCM_PRINTF("%s: socket fail. s:%d\n", __FUNCTION__, s);
	}

	/* get device type */
	memset(&info, 0, sizeof(info));
	info.cmd = ETHTOOL_GDRVINFO;
	ifr->ifr_data = (caddr_t)&info;

	if ((ret = ioctl(s, SIOCETHTOOL, ifr)) < 0) {
		/* print a good diagnostic if not superuser */
		if (errno == EPERM) {
			//syserr("wl_get_dev_type");
			WCM_PRINTF("%s: ioctl fail. errno:%d\n", __FUNCTION__, errno);
		}
	}

	close(s);
	ifr->ifr_data = NULL;
	return ret;
}

static int
find_all_wlan_interfaces(wcm_client_info_t * wcm_client)
{
	int ret = BCME_OK;
	struct ifreq ifr, *ifr_wlan;
	wlc_rev_info_t *revinfo;
	struct dirent **namelist;
	int n, i, pass;
	char file[64];
	bool found = FALSE;

	/* Using two passes : for first pass, we check that found interface has
	 * file /sys/class/net/%s/wireless that exists, so to exclude quickly
	 * non-wireless interfaces
	 * If first pass find no results, then query each interfaces,
	 * for systems that might not set this file
	 */
	for (pass = 0; (pass <= 1) && !found; pass++) {
		n = scandir("/sys/class/net", &namelist, NULL, alphasort);
		if (n >= 0) {
			for (i = 0; i < n; i++) {
				strlcpy(ifr.ifr_name, namelist[i]->d_name, sizeof(ifr.ifr_name));
				snprintf(file, sizeof(file), "/sys/class/net/%s/wireless",
					ifr.ifr_name);

				if ((access(file, F_OK) && !pass) ||
					!strncmp(ifr.ifr_name, "wds", strlen("wds"))) {
					/* ignore non wireless interfaces during first pass
					 * or wds interfaces
					 */
					free(namelist[i]);
					continue;
				}

				if ((wl_get_dev_type(&ifr) >= 0) &&
					(wl_check((void *)&ifr) == 0)) {

					found = TRUE;

					ifr_wlan = &wcm_client->ifr[wcm_client->num_if];
					revinfo = &wcm_client->revinfo[wcm_client->num_if];
					strlcpy(ifr_wlan->ifr_name, ifr.ifr_name,
						sizeof(ifr.ifr_name));
					if ((ret = wl_ioctl(ifr_wlan->ifr_name, WLC_GET_REVINFO,
						revinfo, sizeof(wlc_rev_info_t), FALSE)) < 0) {
						WCM_PRINTF("%s: WCM: failed to revinfo. err:%d\n",
							__FUNCTION__, ret);
						/* Mark as not-found */
						ifr_wlan->ifr_name[0] = '\0';
					} else {
						wcm_client->num_if++;
					}
				}
				free(namelist[i]);
			}
			free(namelist);
		}
	}

	return ret;
}

void
wcm_client_stop(wcm_info_t *wcm)
{
	wcm_client_info_t *wcm_client = &wcm_client_info;

	WCM_PRINTF("%s: Closing TCP connection!!!!\n", __FUNCTION__);
	wcm_clt_connection_watchdog_cleanup(wcm);

	shutdown(wcm_client->server_conn_info.tcp_sock, SHUT_RDWR);
	close(wcm_client->server_conn_info.tcp_sock);
#ifdef WCM_UDP_KEEP_ALIVE
	shutdown(wcm_client->server_conn_info.udp_sock, SHUT_RDWR);
	close(wcm_client->server_conn_info.udp_sock);
#endif
}

#ifdef WCM_UDP_KEEP_ALIVE
void
wcm_clt_send_udp_keep_alive_msg(wcm_client_info_t *wcm_client)
{
	wcm_server_conn_info_t *conn_info = &wcm_client->server_conn_info;
	socklen_t addr_len = sizeof(conn_info->udp_addr);
	const char *message = "UDP Keep alive";
	struct sockaddr_in addr;

	if (getsockname(conn_info->udp_sock, (struct sockaddr *)&addr, &addr_len) == -1) {
		WCM_PRINTF("%s: Debug UDP getsockname failed!!!!\n", __FUNCTION__);
	}

	if (cfg_print_events) {
		print_sockaddr(">>>> WCM: sending UDP keep alive to:", &conn_info->udp_addr);
		print_sockaddr(">>>> WCM: From client:", &addr);
	}

	sendto(conn_info->udp_sock, message, sizeof(message), 0,
		(struct sockaddr *)&conn_info->udp_addr, addr_len);
}

void
wcm_client_upd_client_init(wcm_info_t *wcm)
{
	wcm_client_info_t *wcm_client = &wcm_client_info;
	wcm_server_conn_info_t *conn_info = &wcm_client->server_conn_info;
	struct sockaddr_in *server_addr = &conn_info->udp_addr;
	struct sockaddr_in addr;
	socklen_t addr_len = sizeof(addr);

	conn_info->udp_sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (conn_info->udp_sock < 0) {
		WCM_PRINTF("%s: Debug UDP socket failed!!!!\n", __FUNCTION__);
	}

	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY; // Bind to all interfaces
	addr.sin_port = 0; // Let OS pick the port

	if (bind(conn_info->udp_sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
		WCM_PRINTF("%s: Debug UDP bind local socket failed!!!!\n", __FUNCTION__);
	}

	if (getsockname(conn_info->udp_sock, (struct sockaddr *)&addr, &addr_len) == -1) {
		WCM_PRINTF("%s: Debug UDP getsockname failed!!!!\n", __FUNCTION__);
	}
	conn_info->sa_udp_port = ntoh16(addr.sin_port);

	WCM_PRINTF("%s: Client UPD port: %d\n", __FUNCTION__, conn_info->sa_udp_port);

	// IPV4
	server_addr->sin_family = wcm->server_ip_type;
	server_addr->sin_port = hton16(wcm->udp_base_port);
	memcpy_s(&server_addr->sin_addr, sizeof(server_addr->sin_addr),
		&wcm->server_ipv4_addr, sizeof(wcm->server_ipv4_addr));
}
#endif /* WCM_UDP_KEEP_ALIVE */

void
wcm_client_start(wcm_info_t *wcm)
{
	wcm_client_info_t *wcm_client = &wcm_client_info;
	int sock, err;
	struct sockaddr_in server_addr;
	struct sockaddr_in6 server_addr_ipv6;

	char buffer[1024] = {0};
	int read_size;

	// Create socket
	if ((sock = socket(wcm->server_ip_type, SOCK_STREAM, 0)) == 0) {
		WCM_PRINTF("Socket failed");
		exit(EXIT_FAILURE);
	}

	memset(wcm_client, 0, sizeof(wcm_client_info_t));
	wcm_client->wcm = wcm;

	// TCP socket set up
	if (wcm->server_ip_type == AF_INET6) {
		socklen_t addr_len = sizeof(wcm_client->addr_ipv6);
		char local_ip[INET6_ADDRSTRLEN];

		// IPV6
		server_addr_ipv6.sin6_family = wcm->server_ip_type;
		server_addr_ipv6.sin6_port = hton16(wcm->tcp_port);
		memcpy_s(&server_addr_ipv6.sin6_addr, sizeof(server_addr_ipv6.sin6_addr),
			&wcm->server_ipv6_addr, sizeof(wcm->server_ipv6_addr));
		// Connect to the server
		if ((err = connect(sock, (struct sockaddr*)&server_addr_ipv6,
				sizeof(server_addr_ipv6))) < 0) {
			WCM_PRINTF("%s: socket Connect() failed, err%d(0x%x)\n",
				__FUNCTION__, err, err);
			close(sock);
			exit(EXIT_FAILURE);
		}
		memcpy_s(&wcm_client->server_conn_info.addr_ipv6, sizeof(struct sockaddr_in6),
			&server_addr_ipv6, sizeof(server_addr_ipv6));

		if (getsockname(sock, (struct sockaddr *)&wcm_client->addr_ipv6, &addr_len) == 0) {
			inet_ntop(AF_INET6, &wcm_client->addr_ipv6.sin6_addr, local_ip,
				sizeof(local_ip));
			WCM_PRINTF("%s: Local IP: %s Port:%d\n", __FUNCTION__,
				local_ip, ntoh16(wcm_client->addr_ipv6.sin6_port));
		} else {
			WCM_PRINTF("getsockname failed");
		}
	} else {
		socklen_t addr_len = sizeof(wcm_client->addr);
		char local_ip[INET_ADDRSTRLEN];
		// IPV4
		server_addr.sin_family = wcm->server_ip_type;
		server_addr.sin_port = hton16(wcm->tcp_port);
		memcpy_s(&server_addr.sin_addr, sizeof(server_addr.sin_addr),
			&wcm->server_ipv4_addr, sizeof(wcm->server_ipv4_addr));

		// Connect to the server
		if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
			WCM_PRINTF("Connection failed");
			close(sock);
			exit(EXIT_FAILURE);
		}

		memcpy_s(&wcm_client->server_conn_info.addr, sizeof(struct sockaddr_in),
			&server_addr, sizeof(server_addr));

		if (getsockname(sock, (struct sockaddr *)&wcm_client->addr, &addr_len) == 0) {
			inet_ntop(AF_INET, &wcm_client->addr.sin_addr, local_ip, sizeof(local_ip));
			WCM_PRINTF_VERBOSE("%s: Local IP: %s Port:%d\n", __FUNCTION__,
				local_ip, ntoh16(wcm_client->addr.sin_port));
		} else {
			WCM_PRINTF("%s: getsockname failed", __FUNCTION__);
		}
	}
	wcm_client->server_conn_info.tcp_sock = sock;

#ifdef WCM_UDP_KEEP_ALIVE
	wcm_client_upd_client_init(wcm);
#endif /* WCM_UDP_KEEP_ALIVE */

	// gather revinfo/interface info
	find_all_wlan_interfaces(wcm_client);

	// start watchdog timer for sending keep alive and checking for tcp connections health
	wcm_clt_connection_watchdog_start(wcm);

	// send connection request msg to server
	wcm_clt_send_connect_req_msg(wcm_client);

	WCM_PRINTF("WCM: WCM TCP CLIENT on port %d...\n", wcm->tcp_port);

	// Receive messages from the client
	while (1) {
		read_size = recv(sock, buffer, sizeof(buffer), 0);
		if (read_size == 0) {
			WCM_PRINTF("%s: WCM Client: Server disconnected\n", __FUNCTION__);
			break;
		} else if (read_size == -1) {
			if (errno == EINTR) {
				continue;
			} else {
				WCM_PRINTF("%s: WCM Client: ServerRecv failed. errno:%s (%d)\n",
					__FUNCTION__, strerror(errno), errno);
				break;
			}
		}
		wcm_clt_process_server_msg(wcm_client, sock, buffer, read_size);
	}

	// TODO [optional] disable WCM
	wcm_client_stop(wcm);
}
