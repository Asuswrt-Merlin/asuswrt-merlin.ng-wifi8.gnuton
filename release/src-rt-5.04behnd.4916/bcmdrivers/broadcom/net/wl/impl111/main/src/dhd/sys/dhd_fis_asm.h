/*
 * FIS (Force Immediate Save) ASM arrays for DHD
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
 * $Id$
 */

#ifndef _DHD_FIS_DUMP_ASM_H_INCLUDED_
#define _DHD_FIS_DUMP_ASM_H_INCLUDED_

/* 6726(6716) ASM load address in BM */
#define FIS6726_ASM_START_ADDR		0x004A0000
#define FIS6726_ASM_ALL_SIZE		(18696) //bytes - end : 0x4a4908
#define FIS6726_ASM_CORE_SIZE		(256 * 1024) //bytes

/* The start address of FIS data for each core */
#define FIS6726_CORE_DATA_START_ADDR	0x004A4000
#define FIS6726_CORE_DATA_SIZE		(256 * 1024)

/*
 * The start address of FIS data for all the cores
 * The size of the ASM for all the cores (0x4a0000 ~ 0x4a4908) is 18696 Bytes.
 * So if the ASM is loaded,
 * the start address of FIS data for all the cores is 0x4a8000.
 */
#define FIS6726_ALL_DATA_START_ADDR		0x004A8000
#define FIS6726_ALL_DATA_END_ADDR		0x0059BEB0
#define FIS6726_ALL_DATA_END_REDUCED_ADDR	0x00579E90

/* The FIS data size for all the cores */
#define FIS6726_ALL_DATA_SIZE_REDUCED	\
	(FIS6726_ALL_DATA_END_REDUCED_ADDR - FIS6726_ALL_DATA_START_ADDR) // 859792 bytes
#define FIS6726_ALL_DATA_SIZE		\
	(FIS6726_ALL_DATA_END_ADDR - FIS6726_ALL_DATA_START_ADDR) // 999088 bytes

/*
 * The FIS data size for each core
 * mac1 : 0x4a4000 ~ 0x4d712c = 209196 Bytes
 * mac2 : 0x4a4000 ~ 0x4b0ffc = 53244 Bytes
 * phy1phy2 : 0x4a4000 ~ 0x4dc4ec = 230636 Bytes
 * rx1 : 0x4a4000 ~ 0x4cb46c = 160876 Bytes
 * rx2 : 0x4a4000 ~ 0x4c37ac = 128940 Bytes
 * rx4 : 0x4a4000 ~ 0x4b172c = 55084 Bytes
 * cpu : 0x4a4000 ~ 0x4a969c = 22172 Bytes
 *
 * For all the cores (w/o DDIG)
 * w/o DIG : 0x4a8000 ~ 0x579e90 = 859792 Bytes
 * w/ DIG  : 0x4a8000 ~ 0x59beb0 = 999088 Bytes
 */

/* asm binaries */
uint32 asm_array_6726_d11mac1[] =
#include "sr_asm/6726/wl_chip_pcie_82777_d11mac1_inst.h"
;

uint32 asm_array_6726_d11mac2[] =
#include "sr_asm/6726/wl_chip_pcie_82778_d11mac2_inst.h"
;

uint32 asm_array_6726_all[] =
#include "sr_asm/6726/wl_chip_pcie_82779_chip_with_dig_inst.h"
;

uint32 asm_array_6726_all_reduced[] =
#include "sr_asm/6726/wl_chip_pcie_82779_chip_wo_dig_inst.h"
;

uint32 asm_array_6726_phy12[] =
#include "sr_asm/6726/wl_chip_pcie_82773_phy1phy2_inst.h"
;

uint32 asm_array_6726_rx1[] =
#include "sr_asm/6726/wl_chip_pcie_82774_phyrx1_inst.h"
;

uint32 asm_array_6726_rx2[] =
#include "sr_asm/6726/wl_chip_pcie_82775_phyrx2_inst.h"
;

uint32 asm_array_6726_rx4[] =
#include "sr_asm/6726/wl_chip_pcie_82776_phyrx4_inst.h"
;

uint32 asm_array_6726_cpusub[] =
#include "sr_asm/6726/wl_chip_pcie_82770_cpusub_inst.h"
;

uint32 asm_array_6726_dig[] =
#include "sr_asm/6726/wl_chip_pcie_82771_dig_inst.h"
;

uint32 asm_array_6726_all_mac_phy_only[] =
#include "sr_asm/6726/wl_chip_pcie_82780_chip_only_mac_phy_inst.h"
;

/*
 * 6718
 * ASM Load Addr : 0x28c00800
 * ASM Load Addr War: 0x28c00000 (for whole chip asm)
 * ASM Data addr : 0x28c04000 (each core) & 0x28c08000 (all cores)
 */

#define ASM_START_ADDR_REG_VAL		0x2
#define ASM_START_ADDR_REG_WAR_VAL	0x0

#define FIS6718_ASM_START_ADDR		0x28C00800

#define FIS6718_ASM_END_ADDR		0x28C08800
#define FIS6718_ASM_ALL_SIZE		(FIS6718_ASM_END_ADDR - FIS6718_ASM_START_ADDR)
#define FIS6718_ASM_CORE_SIZE		(16 * 1024) /* bytes */

#define FIS6718_CORE_DATA_START_ADDR	0x28C04800
#define FIS6718_CORE_DATA_SIZE		(256 * 1024) /* bytes */

#define FIS6718_ALL_DATA_START_ADDR	0x28C08800
#define FIS6718_ALL_DATA_END_ADDR	0x28CFAA80

/* The FIS data size for all the cores */
#define FIS6718_ALL_DATA_SIZE \
	(FIS6718_ALL_DATA_END_ADDR - FIS6718_ALL_DATA_START_ADDR)

/* Default timer values */
#define FIS6718_WATCHDOG_TIMER_ONE_SEC	0x7D00

/* 6718 asm binaries */
uint32 asm_array_6718_all[] =
#include "sr_asm/6718/wl_chip_pcie_82780d_chip_inst.h"
;

uint32 asm_array_6718_chipnomac1[] =
#include "sr_asm/6718/wl_chip_pcie_82780c_chip_inst.h"
;

uint32 asm_array_6718_d11mac1[] =
#include "sr_asm/6718/wl_chip_pcie_82770_d11mac1_inst.h"
;

uint32 asm_array_6718_d11mac2[] =
#include "sr_asm/6726/wl_chip_pcie_82778_d11mac2_inst.h"
;

uint32 asm_array_6718_phy1[] =
#include "sr_asm/6718/wl_chip_pcie_82773_phy1_inst.h"
;

uint32 asm_array_6718_phy2[] =
#include "sr_asm/6718/wl_chip_pcie_82779_phy2_inst.h"
;

uint32 asm_array_6718_rx1[] =
#include "sr_asm/6718/wl_chip_pcie_82774_phyrx1_inst.h"
;

uint32 asm_array_6718_rx2[] =
#include "sr_asm/6718/wl_chip_pcie_82775_phyrx2_inst.h"
;

uint32 asm_array_6718_rx4[] =
#include "sr_asm/6718/wl_chip_pcie_82776_phyrx4_inst.h"
;

uint32 asm_array_6718_cpusub[] =
#include "sr_asm/6718/wl_chip_pcie_82777_cpusub_inst.h"
;

uint32 asm_array_6718_dig[] =
#include "sr_asm/6718/wl_chip_pcie_82771_dig_inst.h"
;

#endif /* _DHD_FIS_DUMP_ASM_H_INCLUDED_ */
