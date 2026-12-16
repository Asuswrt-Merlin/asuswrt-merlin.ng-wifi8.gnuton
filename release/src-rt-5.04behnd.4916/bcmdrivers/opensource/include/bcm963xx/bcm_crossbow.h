/*
   Copyright (c) 2025 Broadcom Corporation
   All Rights Reserved

<:label-BRCM:2025:DUAL/GPL:standard

Unless you and Broadcom execute a separate written software license
agreement governing use of this software, this software is licensed
to you under the terms of the GNU General Public License version 2
(the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
with the following added to such license:

   As a special exception, the copyright holders of this software give
   you permission to link this software with independent modules, and
   to copy and distribute the resulting executable under terms of your
   choice, provided that you also meet, for each linked independent
   module, the terms and conditions of the license of that module.
   An independent module is a module which is not derived from this
   software.  The special exception does not apply to any modifications
   of the software.

Not withstanding the above, under no circumstances may you combine
this software in any way with any other Broadcom software provided
under a license other than the GPL, without Broadcom's express prior
written consent.

:>
*/

/*
 *******************************************************************************
 * File Name  : bcm_crossbow.h
 *
 * Description: This file contains the specification of some common definitions
 *      and interfaces to other modules. This file may be included by both
 *      Kernel and userapp (C only).
 *
 *******************************************************************************
 */

#ifndef __BCM_CROSSBOW_H_INCLUDED__
#define __BCM_CROSSBOW_H_INCLUDED__

#define CROSSBOW_VERSION            "1.0"
#define CROSSBOW_VER_STR            "v" CROSSBOW_VERSION
#define CROSSBOW_MODNAME            "Broadcom Crossbow Network Processor"

/* ARCHER Character Device */
#define CROSSBOW_DRV_MAJOR          340
#define CROSSBOW_DRV_NAME           "crossbow"
#define CROSSBOW_DRV_DEVICE_NAME    "/dev/" CROSSBOW_DRV_NAME

/* ARCHER Control Utility Executable */
#define ARCHER_CTL_PATH             "/bin/archerctl"

#define ARCHER_DONT_CARE        ~0
#define ARCHER_IS_DONT_CARE(_x) ( ((_x) == (typeof(_x))(ARCHER_DONT_CARE)) )

#define ARCHER_IFNAMSIZ  16

#if defined(CHIP_6765) || defined(CONFIG_BCM96765) || \
    defined(CHIP_6766) || defined(CONFIG_BCM96766)
#define HW_TXQ_SHAPER
#define HW_SVQ_SHAPER
#define CC_CROSSBOW_QMON
#elif defined(CHIP_6764) || defined(CONFIG_BCM96764)
#define HW_TXQ_SHAPER
#endif

#include "archer_dpi.h"

/*
 *------------------------------------------------------------------------------
 * Common defines for ARCHER layers.
 *------------------------------------------------------------------------------
 */
#undef CROSSBOW_DECL
#define CROSSBOW_DECL(x)                 x,  /* for enum declaration in H file */

/*
 *------------------------------------------------------------------------------
 * Archer character device driver IOCTL enums
 * A character device and the associated userspace utility for debug.
 *------------------------------------------------------------------------------
 */
typedef enum {
/* IOCTL cmd values 1 and 2 are mapped to FIBMAP and FIGETBSZ on ARM
   processor. Hence start all IOCTL values from 100 to prevent conflicts */
    CROSSBOW_IOC_DUMMY=99,
    CROSSBOW_DECL(CROSSBOW_IOC_STATUS)
    CROSSBOW_DECL(CROSSBOW_IOC_DEBUG)
    CROSSBOW_DECL(CROSSBOW_IOC_FLOWS)
    CROSSBOW_DECL(CROSSBOW_IOC_UCAST_L3)
    CROSSBOW_DECL(CROSSBOW_IOC_UCAST_L2)
    CROSSBOW_DECL(CROSSBOW_IOC_MCAST)
    CROSSBOW_DECL(CROSSBOW_IOC_HOST)
    CROSSBOW_DECL(CROSSBOW_IOC_STATS)
    CROSSBOW_DECL(CROSSBOW_REG_DUMP)
    CROSSBOW_DECL(CROSSBOW_IOC_MPDCFG)
    CROSSBOW_DECL(CROSSBOW_IOC_WOL)
    CROSSBOW_DECL(CROSSBOW_IOC_DPI)
    CROSSBOW_DECL(CROSSBOW_IOC_ENETTXQSTATS_GET)
    CROSSBOW_DECL(CROSSBOW_IOC_WLFLCTLCFG_SET)
    CROSSBOW_DECL(CROSSBOW_IOC_WLFLCTLCFG_GET)
    CROSSBOW_DECL(CROSSBOW_IOC_PKTFWD_SPC_SET)
    CROSSBOW_DECL(CROSSBOW_IOC_PKTFWD_SPC_GET)
    CROSSBOW_DECL(CROSSBOW_IOC_SOCKET_BUDGET_GET)
    CROSSBOW_DECL(CROSSBOW_IOC_SOCKET_BUDGET_SET)
    CROSSBOW_DECL(CROSSBOW_IOC_SOCKET_RXQ_CFG_GET)
    CROSSBOW_DECL(CROSSBOW_IOC_SOCKET_RXQ_CFG_SET)
    CROSSBOW_DECL(CROSSBOW_IOC_NOTIFY_SETPORTSHAPER)
    CROSSBOW_DECL(CROSSBOW_IOC_QMON)
    CROSSBOW_DECL(CROSSBOW_IOC_MAX)
} crossbow_ioctl_cmd_t;

typedef enum {
    CROSSBOW_MODE_L3,
    CROSSBOW_MODE_L2_L3,
    CROSSBOW_MODE_MAX
} crossbow_mode_t;

typedef enum {
    ARCHER_DPI_CMD_MODE_SET,
    ARCHER_DPI_CMD_MODE_GET,
    ARCHER_DPI_CMD_STATS,
    ARCHER_SQ_CMD_QUEUE_MAP_DUMP,
    ARCHER_SQ_CMD_QUEUE_MAP,
    ARCHER_SQ_CMD_QUEUE_SET,
    ARCHER_SQ_CMD_QUEUE_GET,
    ARCHER_SQ_CMD_QUEUE_STATS_GET,
    ARCHER_SQ_CMD_GROUP_ENABLE,
    ARCHER_SQ_CMD_GROUP_SET,
    ARCHER_SQ_CMD_GROUP_GET,
    ARCHER_SQ_CMD_ARBITER_SET,
    ARCHER_SQ_CMD_ARBITER_GET,
    ARCHER_DPI_CMD_MAX
} archer_dpi_cmd_t;

typedef struct {
    char if_name[ARCHER_IFNAMSIZ];
    int kbps;
} archer_notify_setportshaper_t;

typedef enum {
    ARCHER_SQ_ARBITER_SP,
    ARCHER_SQ_ARBITER_RR,
    ARCHER_SQ_ARBITER_WRR,
    ARCHER_SQ_ARBITER_MAX
} archer_sq_arbiter_t;

typedef struct {
    archer_dpi_cmd_t cmd;
    archer_dpi_mode_t mode;
    archer_sq_arbiter_t arbiter;
    unsigned int group_index;
    unsigned int group_queue_index;
    unsigned int queue_index;
#define QUEUE_IS_2RATE      (1<<6)  // flag in queue_index
    int min_kbps;
    int max_kbps;
    unsigned int tx_pkts, tx_bytes;
    unsigned int dropped_pkts, dropped_bytes;
} archer_dpi_arg_t;

typedef struct {
    int socket;
    int budget;
    uint8_t fwq;
} archer_socket_budget_ioctl_t;

typedef struct {
    int socket;
    int max_pkts;
    int budget;
} archer_socket_rxq_cfg_ioctl_t;

typedef struct
{
    uint32_t txPackets;
    uint32_t txBytes;
    uint32_t droppedPackets;
    uint32_t droppedBytes;
} archer_txq_stats_t;

typedef struct
{
    char if_name[ARCHER_IFNAMSIZ];
    unsigned int queue_id;
    archer_txq_stats_t stats;
} archer_txq_stats_ioctl_t;

typedef struct
{
    uint32_t radio_idx;
    uint32_t skb_exhaustion_lo;
    uint32_t skb_exhaustion_hi;
    uint32_t pkt_prio_favor;

} archer_wlflctl_config_t;

typedef struct
{
    uint32_t radio_idx;
    uint32_t spc_capable;
} archer_pktfwd_spc_cmd_t;

#if defined(CC_CROSSBOW_QMON)
typedef enum {
    ARCHER_QMON_CMD_DISABLE,
    ARCHER_QMON_CMD_STAT,
    ARCHER_QMON_CMD_FWQ,
    ARCHER_QMON_CMD_MAX
} archer_qmon_cmd_t;

typedef struct {
    archer_qmon_cmd_t   cmd;
    int                 qmap;
} archer_qmon_cfg_t;
#endif

#endif  /* __BCM_CROSSBOW_H_INCLUDED__ */
