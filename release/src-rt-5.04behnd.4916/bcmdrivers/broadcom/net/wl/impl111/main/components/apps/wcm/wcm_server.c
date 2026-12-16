/*
 *  WCM server specific functions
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
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <bcmutils.h>
#include <bcmendian.h>
#include <pthread.h>
#include <signal.h>
#include <sys/time.h>
#include <wlioctl_supp.h>
#include <wcm.h>

#define MAX_CLIENTS 10
#define WCM_LOG_FILENAME_SZ 48
#define DUMP_BASE_PATH "/tmp"

/* WCM per client connection state machine */
enum {
	WCM_CLT_ST_IDLE = 0,
	WCM_CLT_ST_ACCEPTED = 1,
	WCM_CLT_ST_ACTIVE = 2,
	WCM_CLT_ST_TIMEOUT = 3,
	WCM_CLT_ST_ERROR = 4,
	WCM_CLT_ST_LAST
};

typedef struct {
	uint state;
	int tcp_sock;
	pthread_t tcp_tid;
	wlc_rev_info_t revinfo[MAX_NUM_WLAN_INTERFACE];
	struct sockaddr_in addr;
	uint16 seq_num;			// control msg sequence
	uint32 pkt_cnt;			// num packets received
	struct timeval last_rx;
	struct timeval last_alive_tx;
} wcm_client_conn_info_t;

typedef struct {
	wcm_info_t *wcm;
	wcm_client_conn_info_t client_conn_info[MAX_CLIENTS];
	pthread_t udp_tid;
	int udp_socks[MAX_NUM_WLAN_INTERFACE];
	int tcp_sock;

	// server specific configurations
	uint active_tcp_session;
} wcm_server_info_t;

/* Global Variables */
wcm_server_info_t wcm_server_info;
static uint16 session_id; // unique session id use for to generate unique dump file name

void wcm_write_buffer_to_file(int sockfd, struct sockaddr_in *client_addr, char *buffer,
	socklen_t length);

void
wcm_svr_send_keep_alive_msg(wcm_server_info_t *wcm_server, uint sock_idx)
{
	struct timezone tz;
	wcm_client_conn_info_t *conn_info = &wcm_server->client_conn_info[sock_idx];
	wcm_keep_alive_t keep_alive;
	WCM_PRINTF_EVENT("%s: >>>> WCM: sending keep alive. sock:%d\n",
		__FUNCTION__, conn_info->tcp_sock);
	wcm_hdr_init(&keep_alive.hdr, WCM_MSG_ALIVE, conn_info->seq_num++);
	keep_alive.pkt_cnt = hton32(conn_info->pkt_cnt);

	send(conn_info->tcp_sock, &keep_alive, sizeof(keep_alive), 0);

	gettimeofday(&conn_info->last_alive_tx, &tz);
}

void
wcm_svr_process_keep_alive_msg(wcm_server_info_t * wcm_server, uint sock_idx, char* buffer,
	int msg_size)
{
	// conn_info->last_rx updated when receive any packet in wcm_svr_process_client_msg()
	wcm_client_conn_info_t *conn_info = &wcm_server->client_conn_info[sock_idx];

	WCM_PRINTF_EVENT("%s: <<<< WCM: keep alive from client sock:%d time:%lld sec\n",
		__FUNCTION__, conn_info->tcp_sock, (long long)(conn_info->last_rx.tv_sec));

	if (msg_size != sizeof(wcm_keep_alive_t)) {
		WCM_PRINTF("%s: Error unexpect msg size. WCM keep alive from client sock:%d."
			" Expected:%d received:%d \n", __FUNCTION__, conn_info->tcp_sock,
			(int)sizeof(wcm_keep_alive_t), msg_size);
		conn_info->state = WCM_CLT_ST_ERROR;
		return;
	}

}

void
wcm_svr_process_conn_confirm_msg(wcm_server_info_t * wcm_server, uint sock_idx,
	char* buffer, int msg_size)
{
	wcm_client_conn_info_t *conn_info = &wcm_server->client_conn_info[sock_idx];
	wcm_client_connect_confirm_t* conn_confirm = (wcm_client_connect_confirm_t*) buffer;

	WCM_PRINTF_EVENT("%s: <<<< WCM: process connection confirm msg from client."
		" status:%d sock:%d\n", __FUNCTION__, conn_confirm->status, conn_info->tcp_sock);

	if (msg_size != sizeof(wcm_client_connect_confirm_t)) {
		WCM_PRINTF("%s: Error unexpect msg size. WCM conn confirm msg from client sock:%d."
			" Expected:%d received:%d \n", __FUNCTION__, conn_info->tcp_sock,
			(int)sizeof(wcm_client_connect_confirm_t), msg_size);
		conn_info->state = WCM_CLT_ST_ERROR;
		return;
	}

	if (ntoh16(conn_confirm->status) == WCM_STATUS_OK) {
		conn_info->state = WCM_CLT_ST_ACTIVE;
	} else {
		conn_info->state = WCM_CLT_ST_ERROR;
	}
}

void
wcm_svr_send_connect_resp_msg(wcm_server_info_t *wcm_server, uint sock_idx, uint status)
{
	wcm_client_conn_info_t *conn_info = &wcm_server->client_conn_info[sock_idx];
	wcm_info_t *wcm = wcm_server->wcm;
	wcm_server_connect_resp_t conn_resp;

	wcm_hdr_init(&conn_resp.hdr, WCM_MSG_CONN_RESP, conn_info->seq_num++);
	conn_resp.udp_base_port = hton16(wcm_server->wcm->udp_base_port);
	conn_resp.status = hton16(status);

	WCM_PRINTF_EVENT("%s: >>>> WCM: Server send connect response. status:0x%x"
		" base udp port:%d\n", __FUNCTION__, conn_resp.status, wcm->udp_base_port);

	send(conn_info->tcp_sock, &conn_resp, sizeof(conn_resp), 0);
	if (status == WCM_STATUS_OK) {
		conn_info->state = WCM_CLT_ST_ACCEPTED;
	} else {
		conn_info->state = WCM_CLT_ST_ERROR;
	}
}

void
wcm_svr_process_connect_req_msg(wcm_server_info_t * wcm_server, uint sock_idx,
	char* buffer, int msg_size)
{
	wcm_client_conn_info_t *conn_info = &wcm_server->client_conn_info[sock_idx];
	uint i, idx, status = WCM_STATUS_OK;
	wcm_client_connect_req_t* conn_req = (wcm_client_connect_req_t*) buffer;
	uint16 num_if = ntoh16(conn_req->num_if);

	WCM_PRINTF_EVENT("%s: <<<< WCM: process connect reqest: num_if:%d\n", __FUNCTION__,
		num_if);

	if (msg_size != sizeof(wcm_client_connect_req_t)) {
		WCM_PRINTF("%s: Error unexpect msg size. WCM conn req from client sock:%d."
			" Expected:%d received:%d \n", __FUNCTION__, conn_info->tcp_sock,
			(int)sizeof(wcm_client_connect_req_t), msg_size);
		conn_info->state = WCM_CLT_ST_ERROR;
		return;
	}

	if (num_if > MAX_NUM_WLAN_INTERFACE) {
		WCM_PRINTF("%s: WCM: Unsupported # of wireless interfaces: %d\n",
			__FUNCTION__, num_if);
		status = WCM_STATUS_DENY;
		goto send_conn_resp;
	}

	for (idx = 0; idx < num_if; idx++) {
		uint32* s_revinfo = (uint32*)&conn_req->revinfo[idx];
		uint32* d_revinfo = (uint32*)&conn_info->revinfo[idx];
		for (i = 0; i < sizeof(wlc_rev_info_t)/sizeof(uint32); i++) {
			d_revinfo[i] = ntoh32(s_revinfo[i]);
		}
		// TODO add code to analyse revinfo
		WCM_PRINTF_VERBOSE("%s: WCM: from wl%d revinfo: corerev:%d.%d \n", __FUNCTION__,
			idx, conn_info->revinfo[idx].corerev,
			conn_info->revinfo[idx].coreminorrev);
	}
send_conn_resp:
	wcm_svr_send_connect_resp_msg(wcm_server, sock_idx, status);
}

void
wcm_svr_process_client_msg(wcm_server_info_t *wcm_server, uint sock_idx, char* buffer, int msg_size)
{
	wcm_hdr_t* hdr = (wcm_hdr_t*) buffer;
	uint16 type = ntoh16(hdr->type);
	struct timezone tz;

	// update the keep alive timestamp
	gettimeofday(&wcm_server->client_conn_info[sock_idx].last_rx, &tz);
	if (wcm_server->client_conn_info[sock_idx].state == WCM_CLT_ST_TIMEOUT) {
		wcm_server->client_conn_info[sock_idx].state = WCM_CLT_ST_ACTIVE;
	}

	switch (type) {
	case (WCM_MSG_CONN_REQ):
		wcm_svr_process_connect_req_msg(wcm_server, sock_idx, buffer, msg_size);
		break;
	case (WCM_MSG_CONN_CONFIRM):
		wcm_svr_process_conn_confirm_msg(wcm_server, sock_idx, buffer, msg_size);
		break;
	case (WCM_MSG_ALIVE):
		wcm_svr_process_keep_alive_msg(wcm_server, sock_idx, buffer, msg_size);
		break;
	default:
		WCM_PRINTF("WCM: Error: Unknown msg type(0x%X)\n", type);
	}
}

void*
wcm_svr_handle_client(void* client_socket)
{
	wcm_server_info_t *wcm_server = &wcm_server_info;
	//wcm_info_t *wcm = wcm_server->wcm;
	struct sockaddr_in local_addr;
	int sock = *(int*)client_socket;
	char buffer[1024] = {0};
	int read_size, sock_idx;
	socklen_t addr_len;

	if (wcm_server->active_tcp_session == MAX_CLIENTS) {
		WCM_PRINTF("WCM: Error: maximum active WCM TCP session(%d) exceeded."
			" Disconnect TCP session\n", wcm_server->active_tcp_session);
		goto close_sock;
	}

	for (sock_idx = 0; sock_idx < MAX_CLIENTS; sock_idx++) {
		if (wcm_server->client_conn_info[sock_idx].state == WCM_CLT_ST_IDLE) {
			wcm_server->client_conn_info[sock_idx].tcp_sock = sock;
			wcm_server->client_conn_info[sock_idx].tcp_tid = pthread_self();

			addr_len = sizeof(wcm_server->client_conn_info[sock_idx].addr);
			if (getpeername(sock,
				(struct sockaddr *)&wcm_server->client_conn_info[sock_idx].addr,
				&addr_len) == 0) {
				print_sockaddr("New client connected:",
					&wcm_server->client_conn_info[sock_idx].addr);
			}
			if (getsockname(sock,
				(struct sockaddr *)&local_addr,
				&addr_len) == 0) {
				print_sockaddr("to Server:", &local_addr);
			}

			break;
		}
	}
	wcm_server->active_tcp_session++;

	// Receive messages from the client
	while ((read_size = recv(sock, buffer, sizeof(buffer), 0)) > 0) {
		//WCM_PRINTF("%s: Message from client: %s\n", __FUNCTION__, buffer);
		wcm_svr_process_client_msg(wcm_server, sock_idx, buffer, read_size);
	}

	if (read_size == 0) {
		WCM_PRINTF("%s: WCM Server: Client disconnected\n", __FUNCTION__);
	} else if (read_size == -1) {
		WCM_PRINTF("%s: WCM Server: ClientRecv failed", __FUNCTION__);
	}

	print_sockaddr("Disconnecting client:", &wcm_server->client_conn_info[sock_idx].addr);

	wcm_server->client_conn_info[sock_idx].tcp_sock = 0;
	wcm_server->client_conn_info[sock_idx].state = WCM_CLT_ST_IDLE;
	wcm_server->active_tcp_session--;
close_sock:
	// Close the socket
	close(sock);
	free(client_socket);
	pthread_exit(NULL);

	return 0;
}

int
wcm_fileopen(int sockfd, struct sockaddr_in *client_addr)
{
	wcm_server_info_t * wcm_server = &wcm_server_info;
	uint32 fileflags = (O_CREAT | O_WRONLY | O_SYNC | O_APPEND);
	char filename[WCM_LOG_FILENAME_SZ] = {0};
	char client_ip[INET_ADDRSTRLEN];
	int fd;
	uint wif;
	struct sockaddr_in dest_addr;
	socklen_t dest_len = sizeof(dest_addr);

	if (getsockname(sockfd, (struct sockaddr*)&dest_addr, &dest_len) == 0) {
		wif = ntoh16(dest_addr.sin_port) - wcm_server->wcm->udp_base_port;
	} else {
		WCM_PRINTF("%s:  Error.  getsockname() failed.\n", __FUNCTION__);
		return 0;
	}

	if (wif > MAX_NUM_WLAN_INTERFACE) {
		WCM_PRINTF("%s:  Error.  wif idx:%d interface out of the range: dest port:%d"
			" UDP base port:%d\n", __FUNCTION__, wif, ntoh16(dest_addr.sin_port),
			wcm_server->wcm->udp_base_port);
	}

	inet_ntop(AF_INET, &(client_addr->sin_addr), client_ip, sizeof(client_ip));

	snprintf(filename, WCM_LOG_FILENAME_SZ,
		DUMP_BASE_PATH "/wcm_wl%d_%s_%04x.wcm",
		wif, client_ip, session_id);

	fd = open(filename, fileflags, 0664);
	if (fd < 0) {
		WCM_PRINTF("%s: open() error. fp:%d", __FUNCTION__, fd);
	}

	return fd;
}

void
wcm_write_buffer_to_file(int sockfd, struct sockaddr_in *client_addr, char *buffer,
	socklen_t length)
{
	int fd;
	ssize_t written;

	if ((fd = wcm_fileopen(sockfd, client_addr)) < 0) {
		return;
	}

	// write entire buffer to file
	written = write(fd, buffer, length);
	if (written < length) {
		WCM_PRINTF("%s: WCM file write failure. %s\n", __FUNCTION__, strerror(errno));
	}

	if (fd) {
		close(fd);
	}
}

void
handle_udp_received_data(int sockfd)
{
	char buffer[WCM_DEFAULT_UDP_BUFFER_SIZE];
	struct sockaddr_in client_addr;
	socklen_t addr_len = sizeof(client_addr);
	int bytes_received = recvfrom(sockfd, buffer, WCM_DEFAULT_UDP_BUFFER_SIZE, 0,
		(struct sockaddr*)&client_addr, &addr_len);
	if (bytes_received < 0) {
		WCM_PRINTF("%s: sockfd:0x%x recvfrom failed\n", __FUNCTION__, sockfd);
		return;
	}

	if (cfg_verbose) {
		print_sockaddr("UDP from", &client_addr);
		WCM_PRINTF_VERBOSE("%s: UDP bytes_received:%d\n", __FUNCTION__, bytes_received);
	}

	wcm_write_buffer_to_file(sockfd, &client_addr, buffer, bytes_received);
	WCM_PRINTF("Received %d bytes. Writing to file!\n", bytes_received);
}

void*
wcm_upd_server_start(void *wcm_info)
{
	wcm_info_t *wcm = (wcm_info_t *)wcm_info;
	wcm_server_info_t *wcm_server = &wcm_server_info;
	struct sockaddr_in server_addr;
	fd_set read_fds;
	int max_fd = -1;
	uint wif;
	int status;

	// create a unique session id
	session_id = rand() % 0xFFFF;

	for (wif = 0; wif < MAX_NUM_WLAN_INTERFACE; wif++) {
		wcm_server->udp_socks[wif] = socket(AF_INET, SOCK_DGRAM, 0);
		if (wcm_server->udp_socks[wif] < 0) {
			WCM_PRINTF("Socket creation failed");
			exit(EXIT_FAILURE);
		}

		// Prepare server address for binding
		memset(&server_addr, 0, sizeof(server_addr));
		server_addr.sin_family = AF_INET;
		server_addr.sin_addr.s_addr = INADDR_ANY;
		server_addr.sin_port = hton16(wcm->udp_base_port + wif);

		status = bind(wcm_server->udp_socks[wif], (struct sockaddr*)&server_addr,
				sizeof(server_addr));
		if (status < 0) {
			WCM_PRINTF("%s: UDP server Bind failed. Status:%d", __FUNCTION__, status);
			exit(EXIT_FAILURE);
		}

		WCM_PRINTF("Listening on UDP port %d...\n", wcm->udp_base_port + wif);

		// Track the maximum socket file descriptor for select()
		if (wcm_server->udp_socks[wif] > max_fd) {
			max_fd = wcm_server->udp_socks[wif];
		}
	}

	// self detach
	pthread_detach(pthread_self());

	while (1) {
		// Initialize the read_fds set
		FD_ZERO(&read_fds);

		// Add all sockets to the read_fds set
		for (int i = 0; i < MAX_NUM_WLAN_INTERFACE; i++) {
			FD_SET(wcm_server->udp_socks[i], &read_fds);
		}

		// Wait for any socket to become ready for reading
		int activity = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
		if (activity < 0) {
			WCM_PRINTF("Select failed");
			exit(EXIT_FAILURE);
		}

		// Check which socket has data available
		for (wif = 0; wif < MAX_NUM_WLAN_INTERFACE; wif++) {
			if (FD_ISSET(wcm_server->udp_socks[wif], &read_fds)) {
				// Handle data from the socket
				handle_udp_received_data(wcm_server->udp_socks[wif]);
			}
		}
	}
	return 0;
}

void
wcm_svr_connection_watchdog_handler(int signum)
{
	wcm_server_info_t *wcm_server = &wcm_server_info;
	//wcm_info_t *wcm = wcm_server->wcm;
	wcm_client_conn_info_t *conn_info;
	int client_idx, diff_sec;
	struct timezone tz;
	struct timeval curr_time;

	if (!wcm_server->active_tcp_session) {
		// no client connected
		return;
	}

	gettimeofday(&curr_time, &tz);

	// loop through all active connections to
	// 1) send keep alive mesg
	// 2) check last connection update time
	for (client_idx = 0; client_idx < MAX_CLIENTS; client_idx++) {
		conn_info = &wcm_server->client_conn_info[client_idx];

		switch (conn_info->state) {
		case WCM_CLT_ST_ACTIVE:
			// send keep alive
			wcm_svr_send_keep_alive_msg(wcm_server, client_idx);
			diff_sec = curr_time.tv_sec - conn_info->last_rx.tv_sec;
			if (diff_sec > WCM_CONNECTION_TIMEOUT) {
				// client connect timeout
				conn_info->state = WCM_CLT_ST_TIMEOUT;
			}
			break;
		case WCM_CLT_ST_TIMEOUT:
		case WCM_CLT_ST_ERROR:
			// explicitly shutdown the TCP connect for both direction
			// the rest of thread/TCP socket clean is done
			// in wcm_svr_handle_client()
			WCM_PRINTF("%s: Closing TCP connect for client index:%d sock:%d\n",
				__FUNCTION__, client_idx, conn_info->tcp_sock);
			shutdown(conn_info->tcp_sock, SHUT_RDWR);
			break;
		case WCM_CLT_ST_IDLE:
		case WCM_CLT_ST_ACCEPTED:
		default:
			// do nothing
			break;
		}
	}
}

void
wcm_svr_connection_watchdog_cleanup(wcm_info_t *wcm)
{
	struct itimerval* timer = &wcm->watchdog_timer;

	// Configure the timer to expire every 2 seconds
	timer->it_value.tv_sec = 0;        // Initial delay
	timer->it_value.tv_usec = 0;
	timer->it_interval.tv_sec = 0;     // Interval for periodic timer
	timer->it_interval.tv_usec = 0;

	// Start the timer
	if (setitimer(ITIMER_REAL, timer, NULL) == -1) {
		WCM_PRINTF("setitimer");
		exit(EXIT_FAILURE);
	}
}

void
wcm_svr_connection_watchdog_start(wcm_info_t *wcm)
{
	struct itimerval* timer = &wcm->watchdog_timer;
	struct sigaction sa;

	// Setup the signal handler for SIGALRM
	sa.sa_handler = wcm_svr_connection_watchdog_handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);

	if (sigaction(SIGALRM, &sa, NULL) == -1) {
		WCM_PRINTF("sigaction");
		exit(EXIT_FAILURE);
	}

	// Configure the timer to expire every 2 seconds
	timer->it_value.tv_sec = 2;        // Initial delay
	timer->it_value.tv_usec = 0;
	timer->it_interval.tv_sec = WCM_KEEP_ALIVE_INTERVAL;
	timer->it_interval.tv_usec = 0;

	// Start the timer
	if (setitimer(ITIMER_REAL, timer, NULL) == -1) {
		WCM_PRINTF("setitimer");
		exit(EXIT_FAILURE);
	}
}

void
wcm_server_stop(wcm_info_t *wcm)
{
	int sock_idx, wif;
	wcm_client_conn_info_t *conn_info;
	wcm_server_info_t *wcm_server = &wcm_server_info;

	WCM_PRINTF("%s: Closing TCP connection!!!!\n", __FUNCTION__);
	// stop up watchdog
	wcm_svr_connection_watchdog_cleanup(wcm);

	// clean up UDP sockets
	for (wif = 0; wif < MAX_NUM_WLAN_INTERFACE; wif++) {
		close(wcm_server->udp_socks[wif]);
	}

	// clean up any active client TCP sockets and thread
	for (sock_idx = 0; sock_idx < MAX_CLIENTS; sock_idx++) {
		conn_info = &wcm_server->client_conn_info[sock_idx];
		if ((wcm_server->client_conn_info[sock_idx].state != WCM_CLT_ST_IDLE)) {
			shutdown(conn_info->tcp_sock, SHUT_RDWR);
			close(conn_info->tcp_sock);
		}
	}

	// clean up server TCP socket
	shutdown(wcm_server->tcp_sock, SHUT_RDWR);
	close(wcm_server->tcp_sock);
}

void
wcm_server_start(wcm_info_t *wcm)
{
	int err;
	wcm_server_info_t *wcm_server = &wcm_server_info;
	int *client_socket;
	int new_socket, opt;
	socklen_t client_len;
	struct sockaddr_in server_addr, client_addr;
	pthread_t thread_id;

	memset(wcm_server, 0, sizeof(wcm_server_info_t));
	wcm_server->wcm = wcm;

	// Create socket
	if ((wcm_server->tcp_sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
		WCM_PRINTF("%s: Server TCP Socket failed", __FUNCTION__);
		exit(EXIT_FAILURE);
	}

	// Set socket option before bind()
	opt = 1;
	if (setsockopt(wcm_server->tcp_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
		WCM_PRINTF("%s: setsockopt() failed. err:%s", __FUNCTION__, strerror(errno));
	}

	// TCP socket set up
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = hton16(wcm->tcp_port);

	// Bind the socket
	if ((err = bind(wcm_server->tcp_sock,
			(struct sockaddr*)&server_addr, sizeof(server_addr))) < 0) {
		WCM_PRINTF("%s: Server TCP socket bind failed. err:%s", __FUNCTION__,
			strerror(errno));
		close(wcm_server->tcp_sock);
		exit(EXIT_FAILURE);
	}

	// Listen for incoming connections
	if ((err = listen(wcm_server->tcp_sock, MAX_CLIENTS)) < 0) {
		WCM_PRINTF("Listen failed. err:%d(0x%x)", err, err);
		close(wcm_server->tcp_sock);
		exit(EXIT_FAILURE);
	}

	// start watchdog timer for sending keep alive and checking for tcp connections health
	wcm_svr_connection_watchdog_start(wcm);

	// create new thread to start UDP server
	if (pthread_create(&wcm_server->udp_tid, NULL, wcm_upd_server_start, (void*)wcm) < 0) {
		perror("Thread creation failed");
		WCM_PRINTF("UDP server thread creation failed");
	}

	WCM_PRINTF("WCM: WCM TCP Server listening on port %d...\n", wcm->tcp_port);
	// Accept incoming connections in a loop
	client_len = sizeof(client_addr);
	while (1) {
		if ((new_socket = accept(wcm_server->tcp_sock,
			(struct sockaddr*)&client_addr, &client_len)) < 0) {

			if (errno != EINTR) {
				WCM_PRINTF("TCP socket accept() failure. errno = %d (%s)\n",
					errno, strerror(errno));
			}
			continue;
		}

		WCM_PRINTF("WCM: New client connected\n");

		// Allocate memory for the client socket
		client_socket = malloc(sizeof(int));
		*client_socket = new_socket;

		// Create a new thread to handle the client
		if (pthread_create(&thread_id, NULL, wcm_svr_handle_client,
			(void*)client_socket) < 0) {

			WCM_PRINTF("TCP client Thread creation failed");
			free(client_socket);
		}

		// Detach the thread so that it cleans up automatically
		pthread_detach(thread_id);
	}

	wcm_server_stop(wcm);
}
