/*
 * Command structure for WCM application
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
 * $Id:  $
 */

#ifndef _wcm_h_
#define _wcm_h_

// use for UDP keep client - [Debug only]
// #define WCM_UDP_KEEP_ALIVE

extern bool cfg_verbose;
extern bool cfg_print_events;

#define WCM_PRINTF(...) \
	do { \
		printf(__VA_ARGS__); \
	} while (0)

#define WCM_PRINTF_EVENT(...) \
	do { \
		if (cfg_print_events) { \
			printf(__VA_ARGS__); \
		} \
	} while (0)

#define WCM_PRINTF_VERBOSE(...) \
	do { \
		if (cfg_verbose) { \
			printf(__VA_ARGS__); \
		} \
	} while (0)

#define WCM_DEFAULT_TCP_PORT		9460
#define WCM_DEFAULT_BASE_UDP_PORT	9460
#define WCM_DEFAULT_UDP_BUFFER_SIZE	2048
#define WCM_CAPTURE_PROT_VERSION	1	// WCM capture protocol version
#define MAX_NUM_WLAN_INTERFACE		4
#define DEV_TYPE_LEN			3 /* length for devtype 'wl'/'et' */
#define WCM_KEEP_ALIVE_INTERVAL		1	// watchdog timer interval(sec)
#define WCM_CONNECTION_TIMEOUT		60	// maximum connection timeout limit(sec)

typedef struct {
	struct sockaddr client_sockaddr;

	char server_ip_type;
	struct in_addr server_ipv4_addr;
	struct in6_addr server_ipv6_addr;
	uint duration_s;				// limited duration in seconds

	// common configuration
	struct itimerval watchdog_timer;		// connection watchdog timer
	uint udp_base_port;
	uint tcp_port;

	int mode;					// WCM mode: server or client
#ifdef WCM_UDP_KEEP_ALIVE
	int udp_keep_alive_en;				// UDP keep alive enable
#endif /* WCM_UDP_KEEP_ALIVE */
} wcm_info_t;

// WCM capture protol msg type
enum {
	WCM_MSG_CONN_REQ = 1,		// Client->Server: connection request
	WCM_MSG_CONN_RESP = 2,		// Server->Client: connection response
	WCM_MSG_CONN_CONFIRM = 3,	// Client->Server: connection confirmation
	WCM_MSG_ALIVE = 4,		// Server<->Client: keep alive msg
	WCM_MSG__LAST
};

typedef struct {
	uint16	type;		// msg type
	uint16	version;	// protocol version
	uint16	seq;
} wcm_hdr_t;

// WCM CAP message status
enum {
	WCM_STATUS_OK = 0,
	WCM_STATUS_DENY = 1,
	WCM_STATUS_ERR = 2,
	WCM_STATUS_LAST
};

typedef struct {
	wcm_hdr_t hdr;
	uint16 udp_base_port;
	uint16 status;
} wcm_server_connect_resp_t;

typedef struct {
	wcm_hdr_t hdr;
	uint16 status;
} wcm_client_connect_confirm_t;

typedef struct {
	wcm_hdr_t hdr;
	uint16 num_if;
	wlc_rev_info_t revinfo[MAX_NUM_WLAN_INTERFACE];
} wcm_client_connect_req_t;

typedef struct {
	wcm_hdr_t hdr;
	uint32 pkt_cnt;		// running counter of message sent/received from
				// client/server pair
} wcm_keep_alive_t;

extern void print_sockaddr(const char *label, struct sockaddr_in *addr);
extern void print_hex_buffer(char* name, char* buffer, uint size);
extern void wcm_hdr_init(wcm_hdr_t* hdr, uint msg_type, uint seq);
extern void wcm_server_start(wcm_info_t *wcm);
extern void wcm_server_stop(wcm_info_t *wcm);
extern void wcm_client_start(wcm_info_t *wcm);
extern void wcm_client_stop(wcm_info_t *wcm);

#endif /* _wcm_h_ */
