#ifndef _be_uhr_brcm_h_
#define _be_uhr_brcm_h_

#include "includes.h"
#include "common.h"

#define RRB_PACKET_FRAME_TYPE	1
#define RRB_LINK_RECFG_RQST	0
#define RRB_LINK_RECFG_RESP	1
#define RRB_SMD_PTK_BROADCAST	2

#ifdef _MSC_VER
#pragma pack(push, 1)
#endif /* _MSC_VER */

/* IEEE Std 802.11r-2008, 11A.10.3 - Remote request/response frame definition
 */
struct rrb_frame {
	u8 frame_type; /* RRB_PACKET_FRAME_TYPE_FT */
	u8 packet_type; /* REQUEST/RESPONSE */
	le16 action_length; /* little endian length of action_frame */
	u8 ap_address[ETH_ALEN];
	u8 sta_address[ETH_ALEN];
	/*
	 * Followed by action_length bytes of FT Action frame (from Category
	 * field to the end of Action Frame body.
	 */
} STRUCT_PACKED;

typedef struct link_recfg_rqst {
	u8	version;
	u8	rqst_type;			/* preparation, execution */
	u8	curr_ap_addr[ETH_ALEN];
	u8	client_addr[ETH_ALEN];	/* client's mld address */
	u16	data_len;
	u8	data[];
} __attribute__ ((__packed__)) link_recfg_rqst_t;

typedef struct link_recfg_resp {
	u8	version;
	u8	rqst_type;			/* preparation, execution */
	u8	curr_ap_addr[ETH_ALEN];
	u8	client_addr[ETH_ALEN];	/* client's mld address */
	u16	data_len;
	u8	data[];
} __attribute__ ((__packed__)) link_recfg_resp_t;

/* SMD BSS Transition - PTK Broadcast Frame
 * Minimal structure to broadcast PTK from current AP to target AP via RRB.
 * Uses sm->PTK directly - no individual component copying.
 * SMD Identifier is 6 bytes (48-bit MAC address format) per IEEE 802.11be spec.
 * No encryption - for testing/development only.
 * Note: Current AP, Target AP, and Client addresses are in RRB/L2 headers, not in payload.
 */
#define SMD_ID_LEN 6  /* 6 bytes - 48-bit MAC address format per 802.11be */

typedef struct smd_ptk_broadcast {
	u8	smd_id[SMD_ID_LEN];		/* SMD identifier (6 bytes) */
	u8	reserved[2];			/* Padding for alignment */
	/*
	 * Followed by complete PTK structure (struct wpa_ptk):
	 * Contains KCK, KEK, TK, KDK and their lengths
	 */
	u8	ptk_data[];
} __attribute__ ((__packed__)) smd_ptk_broadcast_t;

int hostapd_setup_be_uhr_conf(struct hostapd_data *hapd);
int ieee802_11_rx_protected_uhr_frame(struct hostapd_data *hapd,
	struct sta_info *sta, const struct ieee80211_mgmt *mgmt, size_t len);
int
be_uhr_brcm_rrb_rx(struct hostapd_data *hapd, const u8 *src_addr, const u8 *data,
	size_t data_len);

/* SMD BSS Transition PTK Broadcast Functions - Simple, no security */
int be_uhr_smd_broadcast_ptk(struct hostapd_data *hapd, struct sta_info *sta,
	const u8 *target_ap_addr);

int be_uhr_smd_install_received_ptk(struct hostapd_data *hapd,
	const u8 *sta_addr, const smd_ptk_broadcast_t *ptk_data,
	size_t data_len);

#endif /* _be_uhr_brcm_h_ */
