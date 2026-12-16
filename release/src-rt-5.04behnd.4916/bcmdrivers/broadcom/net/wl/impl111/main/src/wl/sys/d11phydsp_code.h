/*
 * PHY-DSP related declarations
 * Broadcom 802.11 Networking Device Driver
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
 * $Id: d11phydsp_code.h 864461 2025-11-21 07:27:41Z $
 *
 */

#ifndef __D11PHYDSP_CODE_H__
#define __D11PHYDSP_CODE_H__

#include <typedefs.h>
#include <bcmdefs.h>
#include <bcmutils.h>

/* PHY DSP FW Version 2.34 */
#define PHYDSP_FW_VER_MAJOR 2
#define PHYDSP_FW_VER_MINOR 34

extern CONST uint32 d11phydspcode_major;
extern CONST uint32 d11phydspcode_minor;

enum {
	__phydsp_map_airiq_capture_count                 = 0,
	__phydsp_map_airiq_capture_datasync              = 1,
	__phydsp_map_airiq_capture_enable                = 2,
	__phydsp_map_airiq_capture_interval              = 3,
	__phydsp_map_airiq_capture_memfull_count         = 4,
	__phydsp_map_airiq_capture_mode                  = 5,
	__phydsp_map_airiq_capture_p1cmode               = 6,
	__phydsp_map_airiq_capture_seqnum                = 7,
	__phydsp_map_airiq_capture_stride                = 8,
	__phydsp_map_airiq_capture_ticks_per_microsec    = 9,
	__phydsp_map_grouping_cnt                        = 10,
	__phydsp_map_grouping_errcnt                     = 11,
	__phydsp_map_grouping_forced                     = 12,
	__phydsp_map_grouping_forced_buf                 = 13,
	__phydsp_map_grouping_forced_mcs                 = 14,
	__phydsp_map_grouping_history_buf                = 15,
	__phydsp_map_grouping_m2v_nuser_cnt_eht          = 16,
	__phydsp_map_grouping_m2v_nuser_cnt_he           = 17,
	__phydsp_map_grouping_m2v_nuser_cnt_vht          = 18,
	__phydsp_map_grouping_v2m_nuser_cnt_eht          = 19,
	__phydsp_map_grouping_v2m_nuser_cnt_he           = 20,
	__phydsp_map_grouping_v2m_nuser_cnt_vht          = 21,
	__phydsp_map_hmp_cmd_cnt                         = 22,
	__phydsp_map_hmp_command_buf                     = 23,
	__phydsp_map_hmp_err_decimvp                     = 24,
	__phydsp_map_hmp_err_fullmvp                     = 25,
	__phydsp_map_hmp_err_txvhdr                      = 26,
	__phydsp_map_hmp_seqnum                          = 27,
	__phydsp_map_hmp_v2m_cnt                         = 28,
	__phydsp_map_hmp_wait_cnt                        = 29,
	__phydsp_map_irqcnt                              = 30,
	__phydsp_map_mac2phy_buf0                        = 31,
	__phydsp_map_mac2phy_buf1                        = 32,
	__phydsp_map_mac2phy_buf_grouping_eht            = 33,
	__phydsp_map_mac2phy_buf_grouping_he             = 34,
	__phydsp_map_mac2phy_buf_grouping_vht            = 35,
	__phydsp_map_mac2phy_buf_subband_rssi            = 36,
	__phydsp_map_mac2phy_ipc_cnt                     = 37,
	__phydsp_map_mac2phy_pending_cnt                 = 38,
	__phydsp_map_mcs_map                             = 39,
	__phydsp_map_mmuppdu_info                        = 40,
	__phydsp_map_mmuppduinfo_ipc_cnt                 = 41,
	__phydsp_map_phy2mac_buf_grouping_eht            = 42,
	__phydsp_map_phy2mac_buf_grouping_he             = 43,
	__phydsp_map_phy2mac_buf_grouping_vht            = 44,
	__phydsp_map_phy2mac_buf_subband_rssi            = 45,
	__phydsp_map_phy2mac_err_pending_cnt             = 46,
	__phydsp_map_phy2mac_ipc_cnt                     = 47,
	__phydsp_map_phyrev                              = 48,
	__phydsp_map_snr_calib_active                    = 49,
	__phydsp_map_snr_calib_cnt                       = 50,
	__phydsp_map_snr_calib_dis_cnt                   = 51,
	__phydsp_map_snr_calib_en                        = 52,
	__phydsp_map_snr_calib_err                       = 53,
	__phydsp_map_snr_calib_mode                      = 54,
	__phydsp_map_snr_calib_reset_cnt                 = 55,
	__phydsp_map_snr_calib_su_lowlimit               = 56,
	__phydsp_map_snr_calib_value                     = 57,
	__phydsp_map_subband_rssi_cnt                    = 58,
	__phydsp_map_subband_rssi_errcnt                 = 59,
	__phydsp_map_txbf_ppr_tbl                        = 60,
	__phydsp_map_v2m_hmp                             = 61,
	__phydsp_map_v2m_shmdma_others_cnt               = 62,
	__phydsp_map_v2m_shmdma_rualloc_cnt              = 63,
	phydspfw_symbol_count                            = 64
};

typedef struct {
	CONST uint16 *map;
	CONST uint16 *size;
	CONST uint32 *code;
	CONST uint code_size;
	CONST uint ntx;
} phydsp_fw_t;

extern CONST phydsp_fw_t phydsp_11bn_4x4_fw;
extern CONST phydsp_fw_t phydsp_11be_4x4_fw;
extern CONST phydsp_fw_t phydsp_11be_4x4_wav2_fw;
extern CONST phydsp_fw_t phydsp_11be_2x2_fw;
extern CONST phydsp_fw_t phydsp_11be_3x3_fw;

#endif /* __D11PHYDSP_CODE_H__ */
