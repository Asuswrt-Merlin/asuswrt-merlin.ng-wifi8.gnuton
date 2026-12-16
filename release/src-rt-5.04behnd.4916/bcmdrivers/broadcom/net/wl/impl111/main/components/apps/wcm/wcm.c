/*
 *  WCM application that can be configured as server or client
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
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <bcmutils.h>
#include <bcmendian.h>
#include <signal.h>
#include <sys/time.h>
#include <bcmutils.h>
#include <wlioctl_supp.h>
#include <wcm.h>

bool cfg_verbose = 0;
bool cfg_print_events = 0;

#define MAX_ARGS 25
#define MAX_ARG_LEN 32

/* WCM mode */
enum wcm_mode_t {
	WCM_MODE_UNSET = 0,
	WCM_MODE_SERVER = 1,
	WCM_MODE_CLIENT = 2
};

#define WCM_SERVER(wcm_info)        ((wcm_info)->mode == WCM_MODE_SERVER)
#define WCM_CLIENT(wcm_info)        ((wcm_info)->mode == WCM_MODE_CLIENT)

void usage(void);

/* Global Variables */
wcm_info_t wcm_info;

void
catch_signal(int sig)
{
	wcm_info_t *wcm = &wcm_info;
	WCM_PRINTF("\n[INFO] Caught SIGINT:%d...\n", sig);
	if (wcm->mode == WCM_MODE_SERVER) {
		wcm_server_stop(wcm);
	} else if (wcm->mode == WCM_MODE_CLIENT) {
		wcm_client_stop(wcm);
	}
	exit(0);
}

int
main(int argc, char*argv[])
{
	wcm_info_t *wcm = &wcm_info;
	char *myargv[MAX_ARGS];
	uint i;

	// initialize default value
	wcm->tcp_port = WCM_DEFAULT_TCP_PORT;
	wcm->udp_base_port = WCM_DEFAULT_BASE_UDP_PORT;
	wcm->mode = WCM_MODE_UNSET;
#ifdef WCM_UDP_KEEP_ALIVE
	wcm->udp_keep_alive_en = FALSE;
#endif /* WCM_UDP_KEEP_ALIVE */

	/* Get the command line options */
	for (i = 0; (i < argc) && (i < MAX_ARGS); i++) {
		myargv[i] = argv[i];
	}

	for (i = 1; i < argc; i++) {
		/* Check for log output option */

		// check for operating mode.
		if (strncmp(myargv[i], "-s", MAX_ARG_LEN) == 0) {
			wcm->mode = WCM_MODE_SERVER;
			continue;
		}
		if (strncmp(myargv[i], "-c", MAX_ARG_LEN) == 0) {
			const char *ip_str;
			char ip_out[INET6_ADDRSTRLEN];

			if ((i + 1) < argc) {
				if (myargv[i + 1][0] != '-') {
					i++;
					ip_str = myargv[i];
					if (inet_pton(AF_INET, ip_str,
							&wcm->server_ipv4_addr) == 1) {
						// Parsed successfully as IPv4
						inet_ntop(AF_INET, &wcm->server_ipv4_addr,
							ip_out, sizeof(ip_out));
						wcm->server_ip_type = AF_INET;
						WCM_PRINTF_VERBOSE("Valid IPv4 address: %s\n",
							ip_out);
					} else if (inet_pton(AF_INET6, ip_str,
						&wcm->server_ipv6_addr) == 1) {

						// Parsed successfully as IPv6
						inet_ntop(AF_INET6, &wcm->server_ipv6_addr,
							ip_out, sizeof(ip_out));
						wcm->server_ip_type = AF_INET6;
						WCM_PRINTF_VERBOSE("Valid IPv6 address: %s\n",
							ip_out);
					} else {
						WCM_PRINTF("Missing valid server IP address: %s\n",
							ip_str);
						goto print_help;
					}
				} else {
					WCM_PRINTF("Missing valid server IP address.\n");
					goto print_help;
				}
			}
			wcm->mode = WCM_MODE_CLIENT;
			continue;
		}

		// custom TCP port # for both client and server
		if (strncmp(myargv[i], "-p", MAX_ARG_LEN) == 0) {
			if ((i + 1) < argc) {
				if (myargv[i + 1][0] != '-') {
					i++;
					wcm->tcp_port = atoi(myargv[i]);
				} else {
					printf("Missing valid TCP port\n");
					goto print_help;
				}
			}
			continue;
		}

		// custom base UDP port # for server
		if (strncmp(myargv[i], "-u", MAX_ARG_LEN) == 0) {
			if ((i + 1) < argc) {
				if (myargv[i + 1][0] != '-') {
					i++;
					wcm->udp_base_port = atoi(myargv[i]);
				} else {
					printf("Missing valid UDP port\n");
					goto print_help;
				}
			}
			continue;
		}

		// specific duration for client
		if (strncmp(myargv[i], "-i", MAX_ARG_LEN) == 0) {
			if ((i + 1) < argc) {
				if (myargv[i + 1][0] != '-') {
					i++;
					wcm->duration_s = atoi(myargv[i]);
				}
			}
			continue;
		}

#ifdef WCM_UDP_KEEP_ALIVE
		// check for UDP debug more for client
		if (strncmp(myargv[i], "-d", MAX_ARG_LEN) == 0) {
			wcm->udp_keep_alive_en = TRUE;
			continue;
		}
#endif /* WCM_UDP_KEEP_ALIVE */

		if ((strncmp(myargv[i], "-v", MAX_ARG_LEN) == 0) ||
			(strncmp(myargv[i], "-verbose", MAX_ARG_LEN) == 0)) {
			cfg_verbose = 1;
			continue;
		}

		if (strncmp(myargv[i], "-print_events", MAX_ARG_LEN) == 0) {
			cfg_print_events = 1;
			continue;
		}

		/* Check for help options */
		if ((strncmp(myargv[i], "-h", MAX_ARG_LEN) == 0) ||
			(strncmp(myargv[i], "-help", MAX_ARG_LEN) == 0)) {
print_help:
			usage();
			exit(0);
		}
	}

	/* wait for user to signal quit */
	signal(SIGINT, catch_signal);
	signal(SIGTERM, catch_signal);

	if (wcm->mode == WCM_MODE_SERVER) {
		wcm_server_start(wcm);
	} else if (wcm->mode == WCM_MODE_CLIENT) {
		wcm_client_start(wcm);
	} else {
		WCM_PRINTF("Invalid configuration: needs to designate either server(-s) or"
			" client(-c)\n");
		exit(0);
	}

	return 0;
}

void
usage(void)
{
	printf("\n");
	printf("Usage:\n\n");
	printf("wcm application suport two modes: server or client\n");
	printf("Server mode:\n\n");
	printf("   wcm -s [-p [TCP_PORT]] [-u [BASE_UDP_PORT]] [-h] [-help] [-v]"
		" [-print_events]\n\n");
	printf("Client mode:\n\n");
	printf("   wcm -c [SERVER_IP_ADDR] [-p [TCP_PORT]] [-t [DURATION]] [-h] [-help]"
		" [-v] [-print_events]\n\n");
	printf("For single radio interface \n");
	printf("-s                  Server mode\n");
	printf("-c [SERVER_IP_ADDR] Client mode with server IP address\n");
	printf("-p [TCP_PORT]       Specify TCP port(Default port:%d\n", WCM_DEFAULT_TCP_PORT);
	printf("-u [BASE_UDP_PORT]  Specify UDP port(Default port:%d\n",
		WCM_DEFAULT_BASE_UDP_PORT);
	printf("-t [DURATION]       [Client-only] Specify connection duration in second\n");
#ifdef WCM_UDP_KEEP_ALIVE
	printf("-d		    [Client-only] enable UDP keep alive\n");
#endif /* WCM_UDP_KEEP_ALIVE */
	printf("-v                  Enable verbose output\n");
	printf("-print_events       Enable printing of event data\n");
	printf("-h or -help         Display the command line help text.\n");
}

void
wcm_hdr_init(wcm_hdr_t* hdr, uint msg_type, uint seq)
{
	hdr->version = hton16(WCM_CAPTURE_PROT_VERSION);
	hdr->type = hton16(msg_type);
	hdr->seq = hton16(seq);
}

void
print_sockaddr(const char *label, struct sockaddr_in *addr)
{
	char ip[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &(addr->sin_addr), ip, INET_ADDRSTRLEN);
	int port = ntoh16(addr->sin_port);
	WCM_PRINTF_VERBOSE("%s: %s:%d\n", label, ip, port);
}

void
print_hex_buffer(char* name, char* buffer, uint size)
{
	int i;

	WCM_PRINTF_VERBOSE("%s:", name);
	for (i = 0; i < size; i++)
	{
		if ((i%4) == 0) {
			WCM_PRINTF_VERBOSE("\n");
		}

		WCM_PRINTF_VERBOSE("%02X ", buffer[i]);
	}

	WCM_PRINTF_VERBOSE("\n");
}
