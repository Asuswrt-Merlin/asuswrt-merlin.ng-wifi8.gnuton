#include "includes.h"
#include <sys/socket.h>
#include <net/if.h>
#include <linux/types.h>
#include <sys/ioctl.h>
#include <linux/sockios.h>
#include "common.h"
#include "hostapd.h"
#include "brcm_nl80211.h"
#include "sta_info.h"
#include "common/ieee802_11_defs.h"
#include "ap_drv_ops.h"
#include "l2_packet/l2_packet.h"
#ifdef CONFIG_DRIVER_BRCM
/* TODO: Move wl_ioctl and other common utils to new files */
#include "wpa_auth.h"
#include "wpa_auth_i.h"
#include "wpa_auth_glue.h"
#include "wpa_auth_brcm.h"
#endif /* CONFIG_DRIVER_BRCM */
#include "be_uhr_brcm.h"
#define UHR_LINK_RECONFIG_RQST		0
#define UHR_LINK_RECONFIG_RESP		1
#define UHR_LINK_RECONFIG_NOTIFY	2

static int brcm_hndl_link_reconfig_rqst(struct hostapd_data *hapd, struct sta_info *sta,
	const u8 *addr, const u8 *data, u16 len);

static int brcm_hndl_link_reconfig_resp(struct hostapd_data *hapd, struct sta_info *sta,
	const u8 *addr, const u8 *data, u16 len);

static int brcm_send_actframe_link_recfg(void *ctx, const u8 *addr, const u8 *data,
	size_t data_len);

int
hostapd_setup_be_uhr_conf(struct hostapd_data *hapd)
{
	const char *ft_iface;

	if (hapd->l2 != NULL) {
		wpa_printf(MSG_DEBUG, "l2_packet interface already opened");
		return 0;
	}
	ft_iface = hapd->conf->bridge[0] ? hapd->conf->bridge : hapd->conf->iface;
	hapd->l2 = l2_packet_init(ft_iface, NULL, ETH_P_RRB, hostapd_rrb_receive, hapd, 1);
	if (!hapd->l2) {
		wpa_printf(MSG_ERROR, "Failed to open l2_packet interface");
		return -1;
	}

	return 0;
}

static int brcm_hndl_link_reconfig_rqst(struct hostapd_data *hapd, struct sta_info *sta,
	const u8 *addr, const u8 *data, u16 len)
{
	const struct ieee80211_mgmt *mgmt;
	struct rrb_frame  *ptr_rrb;
	struct l2_ethhdr *ptr_l2hdr;
	vendor_uhr_ie_t *vndr_uhr_ie;
	const u8 *sta_addr, *target_ap;
	const u8 *ies;
	size_t ies_len;
	int ret;
	const u8 *pos, *ml_ie;
	u8 action;
	u8 *buf;
	u16 buflen = 0;
	if (!hapd->conf->uhr_sbt) {
		wpa_printf(MSG_DEBUG, "UHR not enable, ignore processing link reconfig rqst\n");
		return 0;
	}

	if (len < (14 + sizeof(vendor_uhr_ie_t))) {
		wpa_printf(MSG_DEBUG, "WNM: Ignore too short Link recfg rqst frame[%d] bytes from"
			   MACSTR, MAC2STR(addr), len);
		return -1;
	}
	//wpa_hexdump(MSG_DEBUG, "WPA: link reconfig request", data, len);
	mgmt = (const struct ieee80211_mgmt*)data;

	/* HACK: content of link reconfig request action to get target ap info
	 * from driver:
	 * | action[1] | category[1] | src[6] | dst[6] | payload .....|
	 *
	 * TODO: target mld info
	 */
	action = mgmt->u.action.u.uhr_protected_frm.action;
	pos = ml_ie = &mgmt->u.action.u.uhr_protected_frm.variable[0];

	sta_addr = addr;
	target_ap = pos + 14;
	ies = data + 14;
	ies_len = len - 14;

	wpa_printf(MSG_DEBUG, "Received link recfg rqst frame (STA=" MACSTR
		   " Target AP=" MACSTR ", action[%d])",
		   MAC2STR(sta_addr), MAC2STR(target_ap), action);

	if (os_memcmp(sta_addr, sta->wpa_sm->addr, ETH_ALEN) != 0) {
		wpa_printf(MSG_DEBUG, "Mismatch in Action STA address: "
			   "STA=" MACSTR " STA-Address=" MACSTR,
			   MAC2STR(sta->wpa_sm->addr), MAC2STR(sta_addr));
		return -1;
	}

	/*
	 * Do some validity checking on the target AP address (not own and not
	 * broadcast. This could be extended to filter based on a list of known
	 * APs in the MD (if such a list were configured).
	 */
	if ((target_ap[0] & 0x01) ||
	    os_memcmp(target_ap, sta->wpa_sm->wpa_auth->addr, ETH_ALEN) == 0) {
		wpa_printf(MSG_DEBUG, "Invalid Target AP in FT Action "
			   "frame");
		return -1;
	}

	if (hapd->l2 == NULL) {
		wpa_printf(MSG_DEBUG, "%s: ERROR!!!: l2 socket not initialized for RRB packet"
			" to be use for sending link reconfig rqst to target AP\n", __FUNCTION__);
		return -1;
	}
	/* Calculate payload: skip only the 802.11 header, keep category byte onwards */
	len -= IEEE80211_HDRLEN; /* Skip 802.11 header, keep category byte onwards */
	buflen = sizeof(struct l2_ethhdr) + sizeof(struct rrb_frame) + len;
	buf = os_malloc(buflen);

	ptr_l2hdr = (struct l2_ethhdr*)buf;
	os_memcpy(ptr_l2hdr->h_dest, target_ap, ETH_ALEN);
	os_memcpy(ptr_l2hdr->h_source, hapd->own_addr, ETH_ALEN);
	ptr_l2hdr->h_proto = host_to_be16(ETH_P_RRB);

	ptr_rrb = (struct rrb_frame*)(buf + sizeof(struct l2_ethhdr));

	ptr_rrb->frame_type = RRB_PACKET_FRAME_TYPE;
	ptr_rrb->packet_type = RRB_LINK_RECFG_RQST;
	ptr_rrb->action_length = host_to_le16(len);
	os_memcpy(ptr_rrb->ap_address, sta->wpa_sm->wpa_auth->addr, ETH_ALEN);
	os_memcpy(ptr_rrb->sta_address, sta_addr, ETH_ALEN);
	/* Copy from category byte onwards */
	os_memcpy(ptr_rrb + 1, (data + IEEE80211_HDRLEN), len);

	wpa_hexdump(MSG_DEBUG, "before l2_packet_send, RRB PKT: \n", buf, buflen);

	ret = l2_packet_send(hapd->l2, target_ap, ETH_P_RRB, (u8 *) buf, buflen);
	os_free(buf);
	return 0;
}

static int brcm_hndl_link_reconfig_resp(struct hostapd_data *hapd,
	struct sta_info *sta, const u8 *addr, const u8 *data, u16 len)
{
	const struct ieee80211_mgmt *mgmt;
	struct rrb_frame  *ptr_rrb;
	struct l2_ethhdr *ptr_l2hdr;
	vendor_uhr_ie_t *vndr_uhr_ie;
	const u8 *sta_addr, *target_ap;
	const u8 *ies;
	size_t ies_len;
	//size_t ml_ie_len;
	int ret;
	u8 action;
	u8 *buf;
	u16 buflen = 0;
	struct wpa_state_machine *sm;

	if (!hapd->conf->uhr_sbt) {
		wpa_printf(MSG_DEBUG, "UHR not enable, ignore processing link reconfig rqst\n");
		return 0;
	}

	if (len < 14) {
		wpa_printf(MSG_DEBUG, "WNM: Ignore too short Link recfg rqst frame from"
			   MACSTR, MAC2STR(addr));
		return -1;
	}
	mgmt = (const struct ieee80211_mgmt*)data;

	/* HACK: content of link reconfig request action to get target ap info
	 * from driver:
	 * | action[1] | category[1] | payload .....| vendor_uhr_ie |
	 *
	 * TODO: target mld info
	 */
	action = mgmt->u.action.u.uhr_protected_frm.action;
	sta = ap_get_sta(hapd, mgmt->sa);
	sm = sta->wpa_sm;
	target_ap = (const u8*)&sm->uhr_sbt_current_ap;

	wpa_printf(MSG_DEBUG, "Received Action frame (STA=" MACSTR
		   " Target AP=" MACSTR ")",
		   MAC2STR(sta->addr), MAC2STR(target_ap));

	/*
	 * Do some validity checking on the target AP address (not own and not
	 * broadcast. This could be extended to filter based on a list of known
	 * APs in the MD (if such a list were configured).
	 */
	if ((target_ap[0] & 0x01) ||
	    os_memcmp(target_ap, sta->wpa_sm->wpa_auth->addr, ETH_ALEN) == 0) {
		wpa_printf(MSG_DEBUG, "Invalid Target AP in Link reconfig resp Action "
			   "frame");
		return -1;
	}

	if (hapd->l2 == NULL) {
		wpa_printf(MSG_DEBUG, "%s: ERROR!!!: l2 socket not initialized for RRB packet"
			" to be use for sending link reconfig rqst to target AP\n", __FUNCTION__);
		return -1;
	}

	/* Calculate payload: skip only the 802.11 header, keep category byte onwards */
	len -= IEEE80211_HDRLEN; /* Skip 802.11 header, keep category byte onwards */
	buflen = sizeof(struct l2_ethhdr) + sizeof(struct rrb_frame) + len;
	buf = os_malloc(buflen);

	ptr_l2hdr = (struct l2_ethhdr*)buf;
	os_memcpy(ptr_l2hdr->h_dest, target_ap, ETH_ALEN);
	os_memcpy(ptr_l2hdr->h_source, hapd->own_addr, ETH_ALEN);
	ptr_l2hdr->h_proto = host_to_be16(ETH_P_RRB);

	ptr_rrb = (struct rrb_frame*)(buf + sizeof(struct l2_ethhdr));

	ptr_rrb->frame_type = RRB_PACKET_FRAME_TYPE;
	ptr_rrb->packet_type = RRB_LINK_RECFG_RESP;
	ptr_rrb->action_length = host_to_le16(len);
	os_memcpy(ptr_rrb->ap_address, sta->wpa_sm->wpa_auth->addr, ETH_ALEN);
	os_memcpy(ptr_rrb->sta_address, sta->addr, ETH_ALEN);
	/* Copy from category byte onwards */
	os_memcpy(ptr_rrb + 1, (data + IEEE80211_HDRLEN), len);

	wpa_hexdump(MSG_DEBUG, "%s: before l2_packet_send, RRB PKT: \n", buf, buflen);

	ret = l2_packet_send(hapd->l2, target_ap, ETH_P_RRB, (u8 *) buf, buflen);
	os_free(buf);

	return 0;
}

int ieee802_11_rx_protected_uhr_frame(struct hostapd_data *hapd,
	struct sta_info *sta, const struct ieee80211_mgmt *mgmt, size_t len)
{
	const u8 *payload;
	size_t	 plen;
	//u8	 action;
	const u8 *pcategory, *paction;
	u8 category, act;

	if (len < IEEE80211_HDRLEN + 2)
		return -1;
	payload = ((const u8*)mgmt);
	plen = len;
	pcategory = ((const u8*)mgmt + IEEE80211_HDRLEN);
	paction = ((const u8*)mgmt + IEEE80211_HDRLEN + 1);

	category = *pcategory;
	act = *paction;

	wpa_printf(MSG_DEBUG, "%s: category[%d] action[%d]\n", __FUNCTION__, category,
		act);

	switch (act) {
	case UHR_LINK_RECONFIG_RQST:
		brcm_hndl_link_reconfig_rqst(hapd, sta, mgmt->sa, payload, plen);
		return 0;
	case UHR_LINK_RECONFIG_RESP:
		brcm_hndl_link_reconfig_resp(hapd, sta, mgmt->sa, payload, plen);
		return 0;
	}

	wpa_printf(MSG_DEBUG, "Unsupported UHR Action %u from " MACSTR, act, MAC2STR(mgmt->sa));
	return -1;
}

static int
brcm_send_actframe_link_recfg(void *ctx, const u8 *addr, const u8 *data, size_t data_len)
{
	struct hostapd_data *hapd = ctx;
	return hostapd_drv_send_action(hapd, hapd->iface->freq, 0, hapd->own_addr, data, data_len);
}

/*
 * rrb packet rcvd from peer hostapd, data starting from rrb_hdr + payload
 */
int
be_uhr_brcm_rrb_rx(struct hostapd_data *hapd, const u8 *src_addr, const u8 *data, size_t data_len)
{
	struct ft_rrb_frame *rrb_frame;
	u16 alen;
	const u8 *pos, *end, *start;
	u8 action;
	const u8 *sta_addr, *target_ap_addr, *src_ap_addr;
	const u8 *data_to_fw;
	struct sta_info *sta = NULL;
	struct wpa_state_machine *sm;

	wpa_printf(MSG_DEBUG, "BE_UHR: RRB received frame from remote AP " MACSTR,
		MAC2STR(src_addr));

	if (data_len < sizeof(*rrb_frame)) {
		wpa_printf(MSG_DEBUG, "Too short RRB frame (data_len=%lu)",
			(unsigned long) data_len);
		return -1;
	}

	pos = data;
	rrb_frame = (struct ft_rrb_frame *) pos;
	pos += sizeof(*rrb_frame);

	alen = le_to_host16(rrb_frame->action_length);
	wpa_printf(MSG_DEBUG, "RRB frame - frame_type=%d packet_type=%d "
		   "action_length=%d ap_address=" MACSTR,
		   rrb_frame->frame_type, rrb_frame->packet_type, alen,
		   MAC2STR(rrb_frame->ap_address));

	if (rrb_frame->frame_type != RRB_PACKET_FRAME_TYPE) {
		/* Discard frame per IEEE Std 802.11r-2008, 11A.10.3 */
		wpa_printf(MSG_DEBUG, "RRB discarded frame with "
			   "unrecognized type %d", rrb_frame->frame_type);
		return -1;
	}

	if (alen > data_len - sizeof(*rrb_frame)) {
		wpa_printf(MSG_DEBUG, "BE_UHR: RRB frame too short for action "
			   "frame");
		return -1;
	}

	wpa_hexdump(MSG_DEBUG, "RRB - BE_UHR Action frame", pos, alen);

	start = pos;
	end = pos + alen;
	data_to_fw = pos;

	sta_addr = rrb_frame->sta_address;
	src_ap_addr = rrb_frame->ap_address;
	wpa_printf(MSG_DEBUG, "FT: RRB Frame: action=%d sta_addr="
		   MACSTR " src_ap_addr=" MACSTR,
		   action, MAC2STR(sta_addr), MAC2STR(src_ap_addr));

	if ((rrb_frame->packet_type == RRB_LINK_RECFG_RQST) ||
		(rrb_frame->packet_type == RRB_LINK_RECFG_RESP)) {
		wpa_printf(MSG_DEBUG, "UHR: Packet Type[%d] - LINK RECFG ACTION FRAME to FW",
			rrb_frame->packet_type);

		if (rrb_frame->packet_type == RRB_LINK_RECFG_RQST) {
			sta = ap_sta_add(hapd, sta_addr);
			if (!sta) {
				wpa_printf(MSG_DEBUG, "ap_sta_add() failed");
				return -1;
			}
			wpa_printf(MSG_DEBUG, "Received RRB_LINK_RECFG_RQST frame for sta"
				MACSTR "from current AP" MACSTR, MAC2STR(sta_addr), MAC2STR(src_ap_addr));

			/* TODO: Set added_unassoc here, once reconfig prep assoc from driver is processed in hostapd */
			sta->added_unassoc = 0;
			sta->wpa_sm = wpa_auth_sta_init(hapd->wpa_auth, sta->addr, NULL);
			if (sta->wpa_sm == NULL) {
				ap_free_sta(hapd, sta);
				return -1;
			}

			sm = sta->wpa_sm;
			os_memcpy(sm->uhr_sbt_current_ap, src_ap_addr, ETH_ALEN);
			sta->flags |= WLAN_STA_AUTH;
			/* TODO: Remove assoc flag setting here, once reconfig prep assoc from driver is processed in hostapd,
			 * it should be set in that path */
			sta->flags |= WLAN_STA_ASSOC;
			hostapd_set_sta_flags(hapd, sta);
		} else {
			sta = ap_get_sta(hapd, sta_addr);
			if (!sta) {
				wpa_printf(MSG_DEBUG, "ap_get_add() failed");
				return -1;
			}
			wpa_printf(MSG_DEBUG, "Received RRB_LINK_RECFG_RESP frame for sta"
				MACSTR "from current AP" MACSTR, MAC2STR(sta_addr), MAC2STR(src_ap_addr));
		}

		wpa_hexdump(MSG_DEBUG, "RRB, - DATA TO FW:", data_to_fw,
			(data_len - sizeof(*rrb_frame)));
		/* expected format: eht act frame hdr + ml ie data + vs ie */
		if (brcm_send_actframe_link_recfg(hapd, rrb_frame->sta_address,
			data_to_fw, (data_len - sizeof(*rrb_frame))) != 0) {

			wpa_printf(MSG_DEBUG, "Error in sending Link recfg rqst to FW, DEBUG!!!!");
			return -1;
		}
	} else if (rrb_frame->packet_type == RRB_SMD_PTK_BROADCAST) {
		/* Handle SMD PTK broadcast from peer AP */
		wpa_printf(MSG_INFO, "UHR: Packet Type[%d] - SMD PTK BROADCAST from peer AP",
			rrb_frame->packet_type);

		if (alen < sizeof(smd_ptk_broadcast_t)) {
			wpa_printf(MSG_ERROR, "SMD PTK Broadcast: Packet too short (%d bytes)", alen);
			return -1;
		}

		/* Install received PTK for the STA */
		if (be_uhr_smd_install_received_ptk(hapd, sta_addr,
			(const smd_ptk_broadcast_t *)pos, alen) != 0) {
			wpa_printf(MSG_ERROR, "SMD PTK Broadcast: Failed to install PTK");
			return -1;
		}

		wpa_printf(MSG_INFO, "SMD PTK Broadcast: Successfully processed PTK for STA " MACSTR,
			MAC2STR(sta_addr));
	} else {
		wpa_printf(MSG_DEBUG, "RRB discarded frame with unknown "
			   "packet_type %d", rrb_frame->packet_type);
		return -1;
	}

	return 0;
}

/**
 * be_uhr_smd_broadcast_ptk - Broadcast PTK from Current AP to Target AP via RRB
 * @hapd: Pointer to hostapd data (current AP)
 * @sta: Pointer to STA info (must have valid PTK)
 * @target_ap_addr: Target AP MAC address
 * Returns: 0 on success, -1 on failure
 *
 * Broadcasts the entire PTK structure that was derived during the 4-way handshake.
 * Uses sm->PTK directly instead of copying individual components.
 * Includes SMD ID (6 bytes per 802.11be spec) for receiver verification.
 * Current AP, Target AP, and Client addresses are in RRB/L2 headers.
 */
int
be_uhr_smd_broadcast_ptk(struct hostapd_data *hapd, struct sta_info *sta,
	const u8 *target_ap_addr)
{
	struct wpa_state_machine *sm;
	struct l2_ethhdr *ptr_l2hdr;
	struct rrb_frame *ptr_rrb;
	smd_ptk_broadcast_t *ptk_bcast;
	u8 *buf;
	size_t buflen, ptk_data_len;
	int ret;

	if (!hapd || !sta || !target_ap_addr) {
		wpa_printf(MSG_ERROR, "PTK Broadcast: Invalid parameters");
		return -1;
	}

	sm = sta->wpa_sm;
	if (!sm || !sm->PTK_valid) {
		wpa_printf(MSG_ERROR, "PTK Broadcast: No valid PTK for STA " MACSTR,
			MAC2STR(sta->addr));
		return -1;
	}

	/* Check if SMD ID is configured */
	if (is_zero_ether_addr(hapd->conf->uhr_sbt_smd_id)) {
		wpa_printf(MSG_ERROR, "PTK Broadcast: SMD ID not configured");
		return -1;
	}

	/* PTK data length: entire PTK structure */
	ptk_data_len = sizeof(struct wpa_ptk);

	/* Allocate buffer: L2 + RRB + PTK broadcast header + PTK structure */
	buflen = sizeof(struct l2_ethhdr) + sizeof(struct rrb_frame) +
		sizeof(smd_ptk_broadcast_t) + ptk_data_len;

	buf = os_zalloc(buflen);
	if (!buf) {
		wpa_printf(MSG_ERROR, "PTK Broadcast: Memory allocation failed");
		return -1;
	}

	/* Fill L2 Ethernet header (contains Target AP and Current AP addresses) */
	ptr_l2hdr = (struct l2_ethhdr *)buf;
	os_memcpy(ptr_l2hdr->h_dest, target_ap_addr, ETH_ALEN);
	os_memcpy(ptr_l2hdr->h_source, hapd->own_addr, ETH_ALEN);
	ptr_l2hdr->h_proto = host_to_be16(ETH_P_RRB);

	/* Fill RRB frame header (contains Current AP and STA addresses) */
	ptr_rrb = (struct rrb_frame *)(buf + sizeof(struct l2_ethhdr));
	ptr_rrb->frame_type = RRB_PACKET_FRAME_TYPE;
	ptr_rrb->packet_type = RRB_SMD_PTK_BROADCAST;
	ptr_rrb->action_length = host_to_le16(sizeof(smd_ptk_broadcast_t) + ptk_data_len);
	os_memcpy(ptr_rrb->ap_address, hapd->own_addr, ETH_ALEN);
	os_memcpy(ptr_rrb->sta_address, sta->addr, ETH_ALEN);

	/* Fill PTK broadcast header with SMD ID (6 bytes per 802.11be spec) */
	ptk_bcast = (smd_ptk_broadcast_t *)(ptr_rrb + 1);
	os_memcpy(ptk_bcast->smd_id, hapd->conf->uhr_sbt_smd_id, SMD_ID_LEN);
	os_memset(ptk_bcast->reserved, 0, sizeof(ptk_bcast->reserved));

	/* Copy entire PTK structure directly */
	os_memcpy(ptk_bcast->ptk_data, &sm->PTK, sizeof(struct wpa_ptk));

	wpa_printf(MSG_INFO, "PTK Broadcast: Sending PTK for STA " MACSTR " to AP " MACSTR
		" (SMD ID: " MACSTR ", PTK size=%zu bytes, KCK=%u, KEK=%u, TK=%u, KDK=%u)",
		MAC2STR(sta->addr), MAC2STR(target_ap_addr),
		MAC2STR(hapd->conf->uhr_sbt_smd_id),
		sizeof(struct wpa_ptk),
		sm->PTK.kck_len, sm->PTK.kek_len, sm->PTK.tk_len, sm->PTK.kdk_len);

	/* Send via L2 */
	if (hapd->l2 == NULL) {
		wpa_printf(MSG_ERROR, "PTK Broadcast: L2 socket not initialized");
		os_free(buf);
		return -1;
	}

	ret = l2_packet_send(hapd->l2, target_ap_addr, ETH_P_RRB, buf, buflen);
	os_free(buf);

	if (ret < 0) {
		wpa_printf(MSG_ERROR, "PTK Broadcast: Failed to send packet");
		return -1;
	}

	wpa_printf(MSG_INFO, "PTK Broadcast: Successfully sent PTK to AP " MACSTR,
		MAC2STR(target_ap_addr));

	return 0;
}

/**
 * be_uhr_smd_install_received_ptk - Install PTK received from peer AP via RRB
 * @hapd: Pointer to hostapd data (target AP)
 * @sta_addr: STA MAC address (from RRB header)
 * @ptk_data: Received PTK broadcast data
 * @data_len: Length of PTK data
 * Returns: 0 on success, -1 on failure
 *
 * Installs the entire PTK structure received from the current AP.
 * Verifies SMD ID (6 bytes per 802.11be spec) before processing to ensure sender is part of same SMD.
 * The PTK was already derived during the 4-way handshake at the current AP.
 * Current AP address is obtained from RRB header, not payload.
 */
int
be_uhr_smd_install_received_ptk(struct hostapd_data *hapd,
	const u8 *sta_addr, const smd_ptk_broadcast_t *ptk_data,
	size_t data_len)
{
	struct sta_info *sta;
	struct wpa_state_machine *sm;
	struct wpa_ptk *received_ptk;
	size_t expected_len;

	if (!hapd || !sta_addr || !ptk_data) {
		wpa_printf(MSG_ERROR, "PTK Install: Invalid parameters");
		return -1;
	}

	if (!hapd->conf->uhr_sbt) {
		wpa_printf(MSG_DEBUG, "UHR not enable, ignore processing PTK\n");
		return -1;
	}

	/* Validate minimum packet size */
	expected_len = sizeof(smd_ptk_broadcast_t) + sizeof(struct wpa_ptk);
	if (data_len < expected_len) {
		wpa_printf(MSG_ERROR, "PTK Install: Data too short (got %zu, expected %zu)",
			data_len, expected_len);
		return -1;
	}

	/* Verify local SMD ID is configured */
	if (is_zero_ether_addr(hapd->conf->uhr_sbt_smd_id)) {
		wpa_printf(MSG_ERROR, "PTK Install: Local SMD ID not configured, rejecting PTK");
		return -1;
	}

	/* Verify SMD ID matches - reject if not part of same SMD */
	if (os_memcmp(ptk_data->smd_id, hapd->conf->uhr_sbt_smd_id, SMD_ID_LEN) != 0) {
		wpa_printf(MSG_ERROR, "PTK Install: SMD ID mismatch - sender not part of same SMD");
		wpa_printf(MSG_ERROR, "PTK Install: Expected SMD ID: " MACSTR ", "
			"Received: " MACSTR,
			MAC2STR(hapd->conf->uhr_sbt_smd_id),
			MAC2STR(ptk_data->smd_id));
		return -1;
	}

	wpa_printf(MSG_INFO, "PTK Install: Received PTK for STA " MACSTR
		" (SMD ID verified: " MACSTR ", PTK size=%zu bytes)",
		MAC2STR(sta_addr),
		MAC2STR(ptk_data->smd_id),
		sizeof(struct wpa_ptk));

	/* Find or create STA entry */
	sta = ap_get_sta(hapd, sta_addr);
	if (!sta) {
		wpa_printf(MSG_INFO, "PTK Install: Creating new STA entry for " MACSTR,
			MAC2STR(sta_addr));
		sta = ap_sta_add(hapd, sta_addr);
		if (!sta) {
			wpa_printf(MSG_ERROR, "PTK Install: Failed to create STA entry");
			return -1;
		}
		sta->added_unassoc = 1;
	}

	/* Initialize WPA state machine */
	if (!sta->wpa_sm) {
		sta->wpa_sm = wpa_auth_sta_init(hapd->wpa_auth, sta->addr, NULL);
		if (!sta->wpa_sm) {
			wpa_printf(MSG_ERROR, "PTK Install: Failed to init WPA SM");
			ap_free_sta(hapd, sta);
			return -1;
		}
	}

	sm = sta->wpa_sm;

	/* Extract PTK structure directly from packet */
	received_ptk = (struct wpa_ptk *)ptk_data->ptk_data;

	/* Validate PTK component lengths before copying */
	if (received_ptk->kck_len > WPA_KCK_MAX_LEN ||
	    received_ptk->kek_len > WPA_KEK_MAX_LEN ||
	    received_ptk->tk_len > WPA_TK_MAX_LEN ||
	    received_ptk->kdk_len > WPA_KDK_MAX_LEN) {
		wpa_printf(MSG_ERROR, "PTK Install: Invalid PTK component lengths");
		return -1;
	}

	/* Copy entire PTK structure directly to state machine */
	os_memcpy(&sm->PTK, received_ptk, sizeof(struct wpa_ptk));
	sm->PTK_valid = 1;

	/* Mark STA as authorized */
	sta->flags |= WLAN_STA_AUTH;
	sta->flags |= WLAN_STA_ASSOC;
	hostapd_set_sta_flags(hapd, sta);

	wpa_printf(MSG_INFO, "PTK Install: Successfully installed PTK for STA " MACSTR
		" (KCK=%u, KEK=%u, TK=%u, KDK=%u bytes)",
		MAC2STR(sta_addr),
		sm->PTK.kck_len, sm->PTK.kek_len, sm->PTK.tk_len, sm->PTK.kdk_len);

	return 0;
}
