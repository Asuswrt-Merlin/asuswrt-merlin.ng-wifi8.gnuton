/*
 * +--------------------------------------------------------------------------+
 * bcm_wcm.h
 *
 * External Interface for WLAN Channel Mirror module, shared
 * between dongle firmware (producer) and host driver (consumer).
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
 *
 * +--------------------------------------------------------------------------+
 */
#ifndef __bcm_wcm_h__
#define __bcm_wcm_h__
#include <bcmwifi_rspec.h>
#include <802.11.h>

/* Debug and feature control flags */
// #define WCM_DEBUG_ON       /* General debug [DEBUG] */
// #define WCM_VERBOSE        /* Additional debug trace [DEBUG] */
// #define CB_DEBUG           /* Special debug headroom/tailroom corruption [DEBUG] */
// #define WCM_BUFFER_POISON  /* Enable WCM circular buffer poisoning [DEBUG] */
// #define WCM_STREAM         /* Enable WCM stream to consumer application [DEFAULT behavior] */
#define WCM_FILTER              /* Enable WCM filtering capability [DEFAULT behavior] */
#define WCM_FILE_BUILD          /* Enable WCM logging to local file [DEBUG] */
#define WCM_DMA_BASE_ADDR_ADJUST /* Enable WCM buffer base address offset based on template
				  * and common header size relative to DMA cycle data width
				  */

/** Section: BCM_WCM Compatibility Control <version, release, patch> */
/** 32 bit [ <16 bit version> : <8 bit release> : <8 bit patch> ] */
#define WCM_VERSION              (1)
#define WCM_RELEASE              (1)
#define WCM_PATCH                (1)
#define WCM_VERSIONCODE          \
	(((WCM_VERSION) << 16) + ((WCM_RELEASE) << 8) + ((WCM_PATCH) << 0))

/** Version Release Patch: Dot Notation Form */
#define WCM_VRP_FMT              " %s[%u.%u.%u]"
#define WCM_VRP_VAL(vercode)     "WCM", \
	                                (((vercode) >> 16) & 0xFFFF), \
	                                (((vercode) >>  8) & 0x00FF), \
	                                (((vercode) >>  0) & 0x00FF)

//  WCM_ASSERT redirected to ASSERT in internal builds
#define WCM_ASSERT(expr)            ASSERT(expr)

/* WCM Configuration Flags */
/* Mode Enable Flags */
#define WLC_WCM_PROMISC_EN          0x01    /* Promiscuous mode enable */
#define WLC_WCM_RXCOPY_EN           0x02    /* RX copy mode enable */
#define WLC_WCM_TXCOPY_EN           0x04    /* TX copy mode enable */
#define WLC_WCM_MODE_EN_MASK        (WLC_WCM_PROMISC_EN | WLC_WCM_RXCOPY_EN | WLC_WCM_TXCOPY_EN)

/* Promiscuous Mode Configuration (OBSS) */
#define WLC_WCM_PROMISC_BADFCS      0x100
#define WLC_WCM_PROMISC_MAX_LEN     0x200
#define WLC_WCM_PROMISC_FIRST_MPDU  0x200
#define WLC_WCM_PROMISC_TYPE_FILTER 0x400
#define WLC_WCM_PROMISC_NONDECODE   0x800
#define WLC_WCM_PROMISC_RESERVE     0x1000

/* RX Copy Mode Configuration (IBSS) */
#define WLC_WCM_RXCOPY_MAX_LEN      0x2000
#define WLC_WCM_RXCOPY_FIRST_MPDU  0x4000
#define WLC_WCM_RXCOPY_TYPE_FILTER 0x8000
#define WLC_WCM_RXCOPY_RESERVE     0x10000

/* TX Copy Mode Configuration */
#define WLC_WCM_TXCOPY_MAX_LEN      0x20000
#define WLC_WCM_TXCOPY_FIRST_MPDU  0x40000
#define WLC_WCM_TXCOPY_TYPE_FILTER 0x80000
#define WLC_WCM_TXCOPY_RESERVE     0x100000

#define WLC_WCM_PROMISC_CONFIG_MASK (WLC_WCM_PROMISC_BADFCS | WLC_WCM_PROMISC_MAX_LEN |\
			WLC_WCM_PROMISC_FIRST_MPDU | WLC_WCM_PROMISC_TYPE_FILTER |\
			WLC_WCM_PROMISC_NONDECODE)
#define WLC_WCM_RXCOPY_CONFIG_MASK (WLC_WCM_RXCOPY_MAX_LEN | WLC_WCM_RXCOPY_FIRST_MPDU |\
			WLC_WCM_RXCOPY_TYPE_FILTER)
#define WLC_WCM_TXCOPY_CONFIG_MASK (WLC_WCM_TXCOPY_MAX_LEN | WLC_WCM_TXCOPY_FIRST_MPDU |\
			WLC_WCM_TXCOPY_TYPE_FILTER)

#define WLC_WCM_CONFIG_DEFAULT (WLC_WCM_MODE_EN_MASK | WLC_WCM_PROMISC_TYPE_FILTER |\
				WLC_WCM_RXCOPY_TYPE_FILTER | WLC_WCM_TXCOPY_TYPE_FILTER)

/* WCM Config macros */
#define WCM_CFG_ANY_MODE(cfg)		(((cfg) & WLC_WCM_MODE_EN_MASK)   != 0)
#define WCM_CFG_PROMISC(cfg)		(((cfg) & WLC_WCM_PROMISC_EN)     != 0)
#define WCM_CFG_RXCOPY(cfg)		(((cfg) & WLC_WCM_RXCOPY_EN)      != 0)
#define WCM_CFG_TXCOPY(cfg)		(((cfg) & WLC_WCM_TXCOPY_EN)      != 0)

#define WCM_CFG_PROMISC_BADFCS(cfg)		(((cfg) & WLC_WCM_PROMISC_BADFCS)  != 0)
#define WCM_CFG_PROMISC_MAX_LEN(cfg)		(((cfg) & WLC_WCM_PROMISC_MAX_LEN)  != 0)
#define WCM_CFG_PROMISC_FIRST_MPDU(cfg)		(((cfg) & WLC_WCM_PROMISC_FIRST_MPDU)  != 0)
#define WCM_CFG_PROMISC_TYPE_FILTER(cfg)	(((cfg) & WLC_WCM_PROMISC_TYPE_FILTER)  != 0)
#define WCM_CFG_PROMISC_NONDECODE(cfg)		(((cfg) & WLC_WCM_PROMISC_NONDECODE)  != 0)

#define WCM_CFG_RXCOPY_MAX_LEN(cfg)	(((cfg) & WLC_WCM_RXCOPY_MAX_LEN)  != 0)
#define WCM_CFG_RXCOPY_FIRST_MPDU(cfg)	(((cfg) & WLC_WCM_RXCOPY_FIRST_MPDU)  != 0)
#define WCM_CFG_RXCOPY_TYPE_FILTER(cfg)	(((cfg) & WLC_WCM_RXCOPY_TYPE_FILTER)  != 0)

#define WCM_CFG_TXCOPY_MAX_LEN(cfg)	(((cfg) & WLC_WCM_TXCOPY_MAX_LEN)  != 0)
#define WCM_CFG_TXCOPY_FIRST_MPDU(cfg)	(((cfg) & WLC_WCM_TXCOPY_FIRST_MPDU)  != 0)
#define WCM_CFG_TXCOPY_TYPE_FILTER(cfg)	(((cfg) & WLC_WCM_TXCOPY_TYPE_FILTER)  != 0)

#define WLC_WCM_COPY_MAXLEN_DEFAULT	128

/* Type and sub type frames to capture */
#define	WCM_FILTER_MGMT_SUBTYPE_ALL	0xFFFF
#define	WCM_FILTER_CTRL_SUBTYPE_ALL	0xFFFF
#define	WCM_FILTER_DATA_SUBTYPE_ALL	0xFFFF
#define	WCM_FILTER_RSVD_SUBTYPE_ALL	0xFFFF

/* dhd->wcm.wcm_filter holds type and subtype frames to be captured.
 * user can select particular type and subtype frame to be captured using wl cmd.
 * From 802.11 spec, type is 2-bits and subtype is 4-bits, total 64 bit combinations are possible.
 * (1 << (((type) << 4) | (subtype))) - Will provide filter combination selected by user.
 *
 */
#define WCM_TY_SBTY_BMAP(type, subty)	(((uint64)1) << (((type) << 4) | (subtype)))

/** Section: BCM_WCM Buffer Shared Structure */
#define WCM_ALIGNMENT            (64)
#define __wcm_aligned            __attribute__ ((aligned (WCM_ALIGNMENT)))

/** Circular Ring write and read index */
typedef uint32 wcm_ring_idx_t;

#define WCM_RW_INDEX_SZ		sizeof(wcm_ring_idx_t)

typedef enum wcm_buffer_type
{
	WCM_TYPE_RX_MPDU	= 0,
	WCM_TYPE_RX_AMSDU	= 1,
	WCM_TYPE_TX_MPDU	= 2,
	WCM_TYPE_TX_AMSDU	= 3,
	WCM_TYPE_CONT		= 4,	/* Continuation buffer */
	WCM_TYPE_RX_STAT_ONLY	= 5,	/* PHY RX status(no MPDU data) */
	WCM_TYPE_RX_STAT_SU	= 6,	/* PHY RX status SU */
	WCM_TYPE_RX_STAT_MU	= 7,	/* PHY RX status MU */
	WCM_TYPE_TX_STAT_SU	= 8,	/* PHY TX status SU */
	WCM_TYPE_TX_STAT_MU	= 9	/* PHY TX status MU */
					/* 10 to 255 reserved */
} wcm_buffer_type_t;

#include <packed_section_start.h>
/** WCM Common Header for TX/RX buffers */
typedef BWL_PRE_PACKED_STRUCT struct {
	uint8	type;			/* 0: type (wcm_buffer_type_t) */
	uint8	index;			/* 1: index */
	uint32	sequence;		/* 2: sequence # for each MPDU */
	uint16	mac_status;		/* 6: MAC status TODO define mac status bit mapping */
	uint16	mpdu_length;		/* 8: MPDU Length.  valid if mac_status.valid == 1 */
	uint16	flags;			/* 10: Flags TODO define TX/TX flag types */
	uint16	ppdu_id;		/* 12: PPDU ID */
	uint32	misc;			/* 14: Reserved */
} BWL_POST_PACKED_STRUCT wcm_common_header_t;

/* WCM iovar related strcutures */
#define IPV6_ADDR_SIZE	16
typedef BWL_PRE_PACKED_STRUCT struct wcm_conn_config {
	char ip_type;				// AF_INET(2) or AF_INET6(10)
	uint32 local_ip;			// uint32
	char local_ipv6[IPV6_ADDR_SIZE];	// char[16]
	uint32 server_ip;
	char server_ipv6[IPV6_ADDR_SIZE];
	uint16 sa_udp_port;			/* source local UDP port */
	uint16 base_da_udp_port;		/* base destination UDP port */
} BWL_POST_PACKED_STRUCT wcm_conn_config_t;
#include <packed_section_end.h>

/* WCM PHY RX Status */
/* TODO need to define actual structure for phy_data */
#define HE_PHY_LEN	100
#define EHT_PHY_LEN	100
#define UHR_PHY_LEN	100
struct wcm_phy_rx_status {
	uint64		timestamp;		/* 0: MAC TSF timestamp */
	uint8		rssi0;			/* 8: RSSI - Core 0 */
	uint8		rssi1;			/* 9: RSSI - Core 1 */
	uint8		rssi2;			/* 10: RSSI - Core 2 */
	uint8		rssi3;			/* 11: RSSI - Core 3 */
	uint16		chanpsec;		/* 12: Chanspec */
	uint16		reserved;		/* 14: Reserved */
	union {					/* 16: phy_data: valid only for MU */
		uint8 he_phy[HE_PHY_LEN];	/* HE-SIGB including all user info per-user RSSI */
		uint8 eht_phy[EHT_PHY_LEN];	/* EHT-SIG including all user info */
		uint8 uhr_phy[UHR_PHY_LEN];	/* TBD */
	} phy_data;
};
typedef struct wcm_phy_rx_status wcm_phy_rx_status_t;

struct wcm_phy_rx_status_elem {
	wcm_common_header_t common_header;		/* WCM common header */
	wcm_phy_rx_status_t rx_status;
};
typedef struct wcm_phy_rx_status_elem wcm_phy_rx_status_elem_t;

/* WCM PHY TX Status */
struct wcm_phy_tx_status {
	uint64		timestamp;		/* 0: MAC TSF timestamp */
	uint16		chanpsec;		/* 8: Chanspec */
	uint16		txctl_length;		/* 10: TX CTRL length */
	union {					/* 12: TX CTRL length */
		uint32 he_txctrl;		/* TODO: TBD  */
	} txctl_word;
	union {					/* 8+txctl_length: phy_data: valid only for MU */
		uint8 he_phy[HE_PHY_LEN];	/* HE-SIGB including all user info per-user RSSI */
		uint8 eht_phy[EHT_PHY_LEN];	/* EHT-SIG including all user info */
		uint8 uhr_phy[UHR_PHY_LEN];	/* TBD */
	} plcp;
};

typedef struct wcm_phy_tx_status wcm_phy_tx_status_t;

struct wcm_phy_tx_status_elem {
	wcm_common_header_t common_header;		/* WCM common header */
	wcm_phy_tx_status_t tx_status;
};
typedef struct wcm_phy_tx_status_elem wcm_phy_tx_status_elem_t;

/** Each WCM structure posted into the circular ring */
#ifdef CB_DEBUG
#define WCM_RING_ELEM_PACKET_MAX_SIZE	(1008)
// TODO headroom and tailroom to be configurable
#define WCM_RING_ELEM_HEADROOM_SIZE	(16)
#define WCM_RING_ELEM_TAILROOM_SIZE	(1024)
#else /* CB_DEBUG */
#define WCM_RING_ELEM_PACKET_MAX_SIZE	(2048)
// TODO headroom and tailroom to be configurable
#define WCM_RING_ELEM_HEADROOM_SIZE	(256)
#define WCM_RING_ELEM_TAILROOM_SIZE	(256)
#endif /* CB_DEBUG */
#define WCM_RING_BUFFER_SIZE (WCM_RING_ELEM_HEADROOM_SIZE + WCM_RING_ELEM_PACKET_MAX_SIZE + \
		WCM_RING_ELEM_TAILROOM_SIZE)
struct wcm_ring_elem {
	union {
		wcm_phy_tx_status_elem_t tx_status_elem;	/* TX status element */
		wcm_phy_rx_status_elem_t rx_status_elem;	/* RX status element */
		uint8 buffer[WCM_RING_BUFFER_SIZE];
	} ring_elem;
};
typedef struct wcm_ring_elem wcm_ring_elem_t;

/** WCM ring buffer shared structure in Host Memory Extension (HME) */
#if defined(BCM_ROUTER) || defined(DONGLEBUILD)
/* WCM_RING_SIZE: number of elements/packets in the circular buffer */
#define WCM_RING_SIZE 2048	/* router platform with CMA */
#else
#define WCM_RING_SIZE 1536	/* BUPC non-router platform */
#endif

#define WCM_RING_SZ_BYTE (WCM_RING_SIZE * WCM_RING_BUFFER_SIZE)

/* WCM Circular buffer data */
typedef struct wcm_cb_data {
	/* WCM/HW is producer, SW is consumer */
	wcm_ring_elem_t	table[WCM_RING_SIZE];
	wcm_ring_idx_t	write_idx;

	/* SW is producer, WCM/HW is consumer */
	wcm_ring_idx_t	read_idx __wcm_aligned; /* Align on cache line boundary */
} wcm_cb_data_t;

typedef struct wcm_ipc_hme {
	uint32		circular_buffer_length;
	uint32		circular_buffer_bytes;
	uint16		headroom;
	uint16		tailroom;
	uint16		payload_size;
	wcm_cb_data_t	circular_buffer;
} wcm_ipc_hme_t;

/* Offset into wcm_cb_data_t */
#define WCM_CB_DATA_WR_IDX_OFFSET (OFFSETOF(wcm_cb_data_t, write_idx))
#define WCM_CB_DATA_RD_IDX_OFFSET (OFFSETOF(wcm_cb_data_t, read_idx))

/* Offset into wcm_ipc_hme_t for PCIE FD */
#define WCM_IPC_CB_DATA_OFFSET (OFFSETOF(wcm_ipc_hme_t, circular_buffer))
#define WCM_IPC_WR_IDX_OFFSET (WCM_IPC_CB_DATA_OFFSET + WCM_CB_DATA_WR_IDX_OFFSET)
#define WCM_IPC_RD_IDX_OFFSET (WCM_IPC_CB_DATA_OFFSET + WCM_CB_DATA_RD_IDX_OFFSET)

/** BCM_WCM HME Sizing */
#define WCM_IPC_HME_BYTES        (sizeof(wcm_ipc_hme_t))
#define WCM_CB_DATA_BYTES        (sizeof(wcm_cb_data_t))

/** Compute an element index, given a table base and an element pointer */
#define WCM_TABLE_ELEM2IDX(table_base, elem) \
	((int)(((struct wcm_ring_elem *)(elem))   \
	     - ((struct wcm_ring_elem *)(table_base))))

/** Compute an element pointer, given a table base and the element's index */
#define WCM_TABLE_IDX2ELEM(table_base, idx) \
	(((struct wcm_ring_elem *)(table_base)) + (idx))

#define WCM_DEFAULT_TIMEOUT_MSEC      (50)    /* 50 milliseconds */

#if !defined(DONGLEBUILD)
#include <bcmutils.h>
/* host driver */
typedef struct wcm_host_driver wcm_host_driver_t;

/* Callback function types for driver-specific operations */
typedef int (*wcm_iovar_getint_fn_t)(void *context, const char *name, int *val);
typedef void (*wcm_lock_fn_t)(void *context);
typedef void (*wcm_unlock_fn_t)(void *context);
typedef int (*wcm_rd_idx_upd_fn_t)(void *context, uint32 read_idx);

typedef struct wcm_init_params {
	void *osh;
	void *context;
	uint32 circular_buffer_length;
	uint32 circular_buffer_bytes;
	uint16 headroom;
	uint16 tailroom;
	uint16 payload_size;
	wcm_cb_data_t *circular_buffer;

	/* Driver-specific information */
	uint16 unit;
	uint16 corerev;
	char *ifname;

	/* Callback functions for driver-specific operations */
	wcm_iovar_getint_fn_t iovar_getint_fn;
	wcm_lock_fn_t lock_fn;
	wcm_unlock_fn_t unlock_fn;
	wcm_rd_idx_upd_fn_t rd_idx_upd_fn;
} wcm_init_params_t;

/* function prototypes */
wcm_host_driver_t *wcm_host_driver_init(wcm_init_params_t *params);
int wcm_host_driver_fini(wcm_host_driver_t *wcm);
int wcm_stream_fini(wcm_host_driver_t *wcm);
int wcm_stream_alloc_netdev(wcm_host_driver_t *wcm);
void wcm_set_netdev_addr(wcm_host_driver_t *wcm, struct ether_addr *addr);
void wcm_get_netdev_addr(wcm_host_driver_t *wcm, struct ether_addr *addr);
bool wcm_process_data(wcm_host_driver_t *wcm);
bool wcm_data_pending(wcm_host_driver_t *wcm);
int wcm_set_buffer(wcm_host_driver_t *wcm, uint8 val);
int wcm_dump(wcm_host_driver_t *wcm, struct bcmstrbuf *strbuf);
void wcm_down(wcm_host_driver_t *wcm);

#ifdef WCM_FILE_BUILD
/* WCM Stream to local File Support - WCM_FILE_BUILD */
#define WCM_FILENAME		"wcm"
#define WCM_FILE_CONFIG_MARKER	0x89ABCDEF
#define WCM_DUMP_FILENAME	"wcm_dump"
#define WCM_FILENAME_LEN	32
#define WCM_MAX_FILESIZE		(1 * 1024 * 1024) /* max filesize */
#define WCM_FILE_OPEN_FAIL_LIMIT 32

void wcm_buffer_dump2file(wcm_host_driver_t *wcm);
#endif /* WCM_FILE_BUILD */

#endif /* ! DONGLEBUILD */

#endif /* __bcm_wcm_h__ */
