/*
   Copyright (c) 2025 Broadcom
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



/* This is an automated file. Do not edit its contents. */


#include "bdmf_shell.h"
#include "rdd_map_auto.h"
#include "rdd_runner_reg_dump.h"
#include "rdd_runner_reg_dump_addrs.h"
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_COMPLETE_COMMON_RADIO_DATA =
{
	192,
	{
		{ dump_RDD_DHD_COMPLETE_COMMON_RADIO_ENTRY, set_RDD_DHD_COMPLETE_COMMON_RADIO_ENTRY, 0x0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_TO_METER_TABLE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x240 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RXQ_SCRATCH_TABLE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x280 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_FLOW_TABLE =
{
	1,
	{
		{ dump_RDD_TX_FLOW_ENTRY, set_RDD_TX_FLOW_ENTRY, 0x300 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_INT_INTERRUPT_SCRATCH =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3d4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0x3d8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_FEED_RING_RSV_TABLE =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_SCRATCHPAD =
{
	8,
	{
		{ dump_RDD_BYTES_8, set_RDD_BYTES_8, 0x400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_PROFILING_TRACE_BUFFER =
{
	4,
	{
		{ dump_RDD_TRACE_EVENT, set_RDD_TRACE_EVENT, 0x800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_FLOW_TABLE =
{
	2,
	{
		{ dump_RDD_RX_FLOW_ENTRY, set_RDD_RX_FLOW_ENTRY, 0xa00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_INTERRUPT_ID_DDR_ADDR =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0xba8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_AUX_INT_SCRATCHPAD =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xbb0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPV6_HOST_ADDRESS_CRC_TABLE =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xbc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING0_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xc00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_LOCAL_SCRATCH =
{
	8,
	{
		{ dump_RDD_BYTES_8, set_RDD_BYTES_8, 0xd70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_FEED_RING_CACHE_TABLE =
{
	8,
	{
		{ dump_RDD_BYTES_8, set_RDD_BYTES_8, 0xd80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING1_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xe00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_INTERRUPT_COALESCING_TABLE =
{
	16,
	{
		{ dump_RDD_CPU_INTERRUPT_COALESCING_ENTRY, set_RDD_CPU_INTERRUPT_COALESCING_ENTRY, 0xf70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_COPY_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xf80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING_8_TASKS_PACKET_BUFFER =
{
	512,
	{
		{ dump_RDD_PACKET_BUFFER, set_RDD_PACKET_BUFFER, 0x1000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING2_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_FEED_RING_DESCRIPTOR_TABLE =
{
	16,
	{
		{ dump_RDD_CPU_RING_DESCRIPTOR, set_RDD_CPU_RING_DESCRIPTOR, 0x2170 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER =
{
	8,
	{
		{ dump_RDD_GENERAL_TIMER_ENTRY, set_RDD_GENERAL_TIMER_ENTRY, 0x2180 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING3_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_GEN_PARAM =
{
	4,
	{
		{ dump_RDD_SPDTEST_GEN_CFG, set_RDD_SPDTEST_GEN_CFG, 0x2370 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_RX_COMPLETE_0_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2380 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_L2_REASON_TABLE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x23f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING4_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_COPY_DISPATCHER_CREDIT_TABLE =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2570 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RXQ_BUF_GLOBAL_CFG_TABLE =
{
	4,
	{
		{ dump_RDD_CPU_RXQ_BUF_GLOBAL_CFG_ENTRY, set_RDD_CPU_RXQ_BUF_GLOBAL_CFG_ENTRY, 0x257c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_RX_COMPLETE_1_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2580 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_QUEUE_DYNAMIC_MNG_TABLE =
{
	12,
	{
		{ dump_RDD_QUEUE_DYNAMIC_MNG_ENTRY, set_RDD_QUEUE_DYNAMIC_MNG_ENTRY, 0x25f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MUTEX_TABLE =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x25fc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING5_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_FPM_THRESHOLDS =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2770 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_HOST_CNT_DISABLE_TABLE =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x277c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_RX_COMPLETE_FLOW_RING_BUFFER =
{
	32,
	{
		{ dump_RDD_DHD_RX_COMPLETE_DESCRIPTOR, set_RDD_DHD_RX_COMPLETE_DESCRIPTOR, 0x2780 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPV4_HOST_ADDRESS_TABLE =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x27e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING6_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_DOORBELL_TX_COMPLETE_VALUE =
{
	4,
	{
		{ dump_RDD_DHD_DOORBELL, set_RDD_DHD_DOORBELL, 0x2970 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_BAD_IPV4_HDR_CSUM_PACKETS =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x297c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_RX_POST_FLOW_RING_BUFFER =
{
	32,
	{
		{ dump_RDD_DHD_RX_POST_DESCRIPTOR, set_RDD_DHD_RX_POST_DESCRIPTOR, 0x2980 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_GLOBAL_REGISTERS_INIT =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x29e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING7_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2a00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_DOORBELL_RX_COMPLETE_VALUE =
{
	4,
	{
		{ dump_RDD_DHD_DOORBELL, set_RDD_DHD_DOORBELL, 0x2b70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RNR_WR_TEST_FROM =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2b7c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_TABLE =
{
	4,
	{
		{ dump_RDD_VPORT_CFG_ENTRY, set_RDD_VPORT_CFG_ENTRY, 0x2b80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_DOORBELL_RX_POST_VALUE =
{
	4,
	{
		{ dump_RDD_DHD_DOORBELL, set_RDD_DHD_DOORBELL, 0x2bd0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RNR_WR_TEST_TO =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2bdc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_POOL_NUMBER_MAPPING_TABLE =
{
	1,
	{
		{ dump_RDD_FPM_POOL_NUMBER, set_RDD_FPM_POOL_NUMBER, 0x2be0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_SRAM_PD_FIFO =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x2c00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RING_INTERRUPT_COUNTER_TABLE =
{
	8,
	{
		{ dump_RDD_CPU_RING_INTERRUPT_COUNTER_ENTRY, set_RDD_CPU_RING_INTERRUPT_COUNTER_ENTRY, 0x2d00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_COMPLETE_0_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2dc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_COPY_PD_FIFO_TABLE =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x2e00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_COMPLETE_1_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2ec0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2f00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_CPU_INT_ID =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2fb0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_INTERRUPT_SCRATCH =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2fbc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_AND_VPORT_TO_METER_TABLE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2fc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDSVC_WLAN_GEN_PARAMS_TABLE =
{
	10,
	{
		{ dump_RDD_SPDSVC_WLAN_GEN_PARAMS, set_RDD_SPDSVC_WLAN_GEN_PARAMS, 0x2ff0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DOS_DROP_REASONS_CFG =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2ffa },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TASK_IDX =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2ffc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RING_DESCRIPTORS_TABLE =
{
	16,
	{
		{ dump_RDD_CPU_RING_DESCRIPTOR, set_RDD_CPU_RING_DESCRIPTOR, 0x3000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3180 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SYSTEM_CONFIGURATION =
{
	8,
	{
		{ dump_RDD_SYSTEM_CONFIGURATION_ENTRY, set_RDD_SYSTEM_CONFIGURATION_ENTRY, 0x31c8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_RING_DESCRIPTOR_TABLE =
{
	16,
	{
		{ dump_RDD_CPU_RING_DESCRIPTOR, set_RDD_CPU_RING_DESCRIPTOR, 0x31d0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_STATUS_TABLE =
{
	32,
	{
		{ dump_RDD_BUFMNG_STATUS_ENTRY, set_RDD_BUFMNG_STATUS_ENTRY, 0x31e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_CONTEXT_TABLE =
{
	160,
	{
		{ dump_RDD_CSO_CONTEXT_ENTRY, set_RDD_CSO_CONTEXT_ENTRY, 0x3200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_STACK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x32a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TR471_SPDSVC_RX_PKT_ID_TABLE =
{
	12,
	{
		{ dump_RDD_TR471_SPDSVC_RX_PKT_ID, set_RDD_TR471_SPDSVC_RX_PKT_ID, 0x32c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_RING_INDEX_DDR_ADDR_TABLE =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0x32f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT POLICER_PARAMS_TABLE =
{
	2,
	{
		{ dump_RDD_POLICER_PARAMS_ENTRY, set_RDD_POLICER_PARAMS_ENTRY, 0x3300 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_HW_CFG =
{
	20,
	{
		{ dump_RDD_DHD_HW_CONFIGURATION, set_RDD_DHD_HW_CONFIGURATION, 0x33a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_ACTION_VEC =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x33b4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MCAST_MAX_REPLICATION_FLAG_TABLE =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x33b6 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0x33b8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_COMPLETE_FLOW_RING_BUFFER =
{
	16,
	{
		{ dump_RDD_DHD_TX_COMPLETE_DESCRIPTOR, set_RDD_DHD_TX_COMPLETE_DESCRIPTOR, 0x33c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_INTERRUPT_COALESCING_TABLE =
{
	16,
	{
		{ dump_RDD_CPU_INTERRUPT_COALESCING_ENTRY, set_RDD_CPU_INTERRUPT_COALESCING_ENTRY, 0x33f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_PROFILE_TABLE =
{
	8,
	{
		{ dump_RDD_INGRESS_FILTER_CTRL, set_RDD_INGRESS_FILTER_CTRL, 0x3400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_SCRATCHPAD =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3480 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REGISTERS_BUFFER =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3548 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_RX_POST_RING_SIZE =
{
	2,
	{
		{ dump_RDD_DHD_RING_SIZE, set_RDD_DHD_RING_SIZE, 0x35c8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT AQM_NUM_QUEUES =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x35ce },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_INTERRUPT_SCRATCH =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x35d0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_RX_COMPLETE_RING_SIZE =
{
	2,
	{
		{ dump_RDD_DHD_RING_SIZE, set_RDD_DHD_RING_SIZE, 0x35d8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_NUM_OF_RX_FLOWS =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x35de },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_WAN_FLOW_TABLE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x35df },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_GLOBAL_CFG =
{
	28,
	{
		{ dump_RDD_FPM_GLOBAL_CFG, set_RDD_FPM_GLOBAL_CFG, 0x35e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_CONFIGURATION =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x35fc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_MIRRORING_CONFIGURATION =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x35fe },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_CPU_RECYCLE_RING_DESCRIPTOR_TABLE =
{
	16,
	{
		{ dump_RDD_CPU_RING_DESCRIPTOR, set_RDD_CPU_RING_DESCRIPTOR, 0x3600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_TABLE =
{
	16,
	{
		{ dump_RDD_DEBUG_PRINT_INFO, set_RDD_DEBUG_PRINT_INFO, 0x3630 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_RX_COMPLETE_DISPATCHER_CREDIT_TABLE =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3640 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_GENERIC_FIELDS =
{
	2,
	{
		{ dump_RDD_TCAM_GENERIC, set_RDD_TCAM_GENERIC, 0x3670 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_COMPLETE_DISPATCHER_CREDIT_TABLE =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3680 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TC_TO_CPU_RXQ =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x36b0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT EXC_TC_TO_CPU_RXQ =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3700 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GDX_PARAMS_TABLE =
{
	12,
	{
		{ dump_RDD_GDX_PARAMS, set_RDD_GDX_PARAMS, 0x3750 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CORE_ID_TABLE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x375c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PRINTR_CNTR =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x375d },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_DISABLE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x375e },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RNR_WR_TEST_START =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x375f },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_COMPLETE_RING_SIZE =
{
	2,
	{
		{ dump_RDD_DHD_RING_SIZE, set_RDD_DHD_RING_SIZE, 0x3760 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_FEED_RING_CACHE_OFFSET =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3766 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REDIRECT_MODE =
{
	1,
	{
		{ dump_RDD_CPU_REDIRECT_MODE_ENTRY, set_RDD_CPU_REDIRECT_MODE_ENTRY, 0x3767 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_RING_INTERRUPT_COUNTER_TABLE =
{
	8,
	{
		{ dump_RDD_CPU_RING_INTERRUPT_COUNTER_ENTRY, set_RDD_CPU_RING_INTERRUPT_COUNTER_ENTRY, 0x3768 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RNR_WR_TEST_ADDR =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0x3770 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_FEED_RING_INDEX_DDR_ADDR_TABLE =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0x3778 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_TABLE =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x3780 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_DDR_CTX_TABLE_ADDRESS =
{
	8,
	{
		{ dump_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, set_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, 0x37a8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_SHADOW_RD_IDX =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x37b0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_CORE_LOCK =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x37b2 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_CLASSIFICATION_CFG_TABLE =
{
	1,
	{
		{ dump_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, set_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, 0x37b3 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SRAM_DUMMY_STORE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x37b4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_SHADOW_WR_IDX =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x37b8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT HOST_TX_TRUNCATE_MIRRORING_TABLE =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x37c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_TABLE_CFG_TABLE =
{
	1,
	{
		{ dump_RDD_TCAM_TABLE_CFG, set_RDD_TCAM_TABLE_CFG, 0x37e8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_NEXT_PTR_TABLE =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x37f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_QUEUE_TABLE =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_TELEMETRY_BUFFER_LOCATION =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3830 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_EX_TABLE =
{
	2,
	{
		{ dump_RDD_VPORT_CFG_EX_ENTRY, set_RDD_VPORT_CFG_EX_ENTRY, 0x3840 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_DESCRIPTOR_TABLE =
{
	2,
	{
		{ dump_RDD_BUFMNG_DESCRIPTOR_ENTRY, set_RDD_BUFMNG_DESCRIPTOR_ENTRY, 0x3880 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_TO_TC =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x38a8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RXQ_DATA_BUF_TYPE_TABLE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3900 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FW_ERROR_VECTOR_TABLE =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3920 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT UPDATE_FIFO_TABLE =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x3940 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MULTICAST_KEY_MASK =
{
	4,
	{
		{ dump_RDD_MULTICAST_KEY_MASK_ENTRY, set_RDD_MULTICAST_KEY_MASK_ENTRY, 0x3960 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_METER_TO_POLICER_TABLE =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3980 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_COPY_UPDATE_FIFO_TABLE =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x39c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PD_FIFO_TABLE =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x3a00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_FPM_REPLY =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3a40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_RL_OVERHEAD_TABLE =
{
	1,
	{
		{ dump_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, set_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, 0x3a80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_LOOKUP_PORT_MAPPING_TABLE =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3ac0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BITS_CALC_MASKS_TABLE =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3b00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_CPU_OBJ =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3b40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_STREAM_TABLE_1 =
{
	376,
	{
		{ dump_RDD_TCPSPDTEST_STREAM, set_RDD_TCPSPDTEST_STREAM, 0x0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_GLOBAL_REGISTERS_INIT_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x5e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_FLOW_TABLE_1 =
{
	2,
	{
		{ dump_RDD_RX_FLOW_ENTRY, set_RDD_RX_FLOW_ENTRY, 0x600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_INTERRUPT_ID_DDR_ADDR_1 =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0x7a8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_GEN_PARAM_1 =
{
	4,
	{
		{ dump_RDD_SPDTEST_GEN_CFG, set_RDD_SPDTEST_GEN_CFG, 0x7b0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_TO_METER_TABLE_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x7c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_TX_STREAM_TABLE_1 =
{
	136,
	{
		{ dump_RDD_PKTGEN_TX_STREAM_ENTRY, set_RDD_PKTGEN_TX_STREAM_ENTRY, 0x800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_POOL_NUMBER_MAPPING_TABLE_1 =
{
	1,
	{
		{ dump_RDD_FPM_POOL_NUMBER, set_RDD_FPM_POOL_NUMBER, 0xa20 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_UPLOAD_TIMER_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xa40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_SCRATCHPAD_1 =
{
	8,
	{
		{ dump_RDD_BYTES_8, set_RDD_BYTES_8, 0xa80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_FLOW_TABLE_1 =
{
	1,
	{
		{ dump_RDD_TX_FLOW_ENTRY, set_RDD_TX_FLOW_ENTRY, 0xb00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MUTEX_TABLE_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xbd4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SYSTEM_CONFIGURATION_1 =
{
	8,
	{
		{ dump_RDD_SYSTEM_CONFIGURATION_ENTRY, set_RDD_SYSTEM_CONFIGURATION_ENTRY, 0xbd8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_STATUS_TABLE_1 =
{
	32,
	{
		{ dump_RDD_BUFMNG_STATUS_ENTRY, set_RDD_BUFMNG_STATUS_ENTRY, 0xbe0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_PROFILING_TRACE_BUFFER_1 =
{
	4,
	{
		{ dump_RDD_TRACE_EVENT, set_RDD_TRACE_EVENT, 0xc00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING0_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xe00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_L2_REASON_TABLE_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xf70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDSVC_GEN_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xf80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING_8_TASKS_PACKET_BUFFER_1 =
{
	512,
	{
		{ dump_RDD_PACKET_BUFFER, set_RDD_PACKET_BUFFER, 0x1000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING1_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDSVC_GEN_DISPATCHER_CREDIT_TABLE_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2170 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_HOST_CNT_DISABLE_TABLE_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x217c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_DOWNLOAD_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2180 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING2_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_DOWNLOAD_DISPATCHER_CREDIT_TABLE_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2370 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_BAD_IPV4_HDR_CSUM_PACKETS_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x237c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_UPLOAD_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2380 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING3_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_UPLOAD_DISPATCHER_CREDIT_TABLE_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2570 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TASK_IDX_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x257c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_TABLE_1 =
{
	4,
	{
		{ dump_RDD_VPORT_CFG_ENTRY, set_RDD_VPORT_CFG_ENTRY, 0x2580 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT COMMON_REPROCESSING_DISPATCHER_CREDIT_TABLE_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x25d0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DOS_DROP_REASONS_CFG_1 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x25dc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDSVC_TCPSPDTEST_COMMON_TABLE_1 =
{
	2,
	{
		{ dump_RDD_SPDSVC_TCPSPDTEST_COMMON_ENTRY, set_RDD_SPDSVC_TCPSPDTEST_COMMON_ENTRY, 0x25de },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_ENGINE_GLOBAL_TABLE_1 =
{
	20,
	{
		{ dump_RDD_TCPSPDTEST_ENGINE_GLOBAL_INFO, set_RDD_TCPSPDTEST_ENGINE_GLOBAL_INFO, 0x25e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MCAST_MAX_REPLICATION_FLAG_TABLE_1 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x25f4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT AQM_NUM_QUEUES_1 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x25f6 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_ABS_RECYCLE_COUNTERS_1 =
{
	8,
	{
		{ dump_RDD_TX_ABS_RECYCLE_COUNTERS_ENTRY, set_RDD_TX_ABS_RECYCLE_COUNTERS_ENTRY, 0x25f8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING4_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_UPLOAD_TIMER_DISPATCHER_CREDIT_TABLE_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2770 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_NUM_OF_RX_FLOWS_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x277c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_WAN_FLOW_TABLE_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x277d },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_CONFIGURATION_1 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x277e },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDSVC_ANALYZER_PD_FIFO_TABLE_1 =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x2780 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT COMMON_REPROCESSING_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x27c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING5_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_QUEUE_DYNAMIC_MNG_TABLE_1 =
{
	12,
	{
		{ dump_RDD_QUEUE_DYNAMIC_MNG_ENTRY, set_RDD_QUEUE_DYNAMIC_MNG_ENTRY, 0x2970 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_MIRRORING_CONFIGURATION_1 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x297c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CORE_ID_TABLE_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x297e },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PRINTR_CNTR_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x297f },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_SBPM_HDR_BNS_1 =
{
	2,
	{
		{ dump_RDD_PKTGEN_SBPM_HDR_BN, set_RDD_PKTGEN_SBPM_HDR_BN, 0x2980 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDSVC_GEN_PARAMS_TABLE_1 =
{
	60,
	{
		{ dump_RDD_SPDSVC_GEN_PARAMS, set_RDD_SPDSVC_GEN_PARAMS, 0x29c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_DISABLE_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x29fc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REDIRECT_MODE_1 =
{
	1,
	{
		{ dump_RDD_CPU_REDIRECT_MODE_ENTRY, set_RDD_CPU_REDIRECT_MODE_ENTRY, 0x29fd },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_CORE_LOCK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x29fe },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_CLASSIFICATION_CFG_TABLE_1 =
{
	1,
	{
		{ dump_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, set_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, 0x29ff },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING6_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2a00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REGISTERS_BUFFER_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2b70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_FPM_THRESHOLDS_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2bf0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SRAM_DUMMY_STORE_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2bfc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING7_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2c00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT UDPSPDT_SCRATCH_TABLE_1 =
{
	8,
	{
		{ dump_RDD_UDPSPDT_SCRATCH_IPERF3_RX, set_RDD_UDPSPDT_SCRATCH_IPERF3_RX, 0x2d70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_CURR_SBPM_HDR_PTR_1 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2d78 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT COMMON_REPROCESSING_PD_FIFO_TABLE_1 =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x2d80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_AND_VPORT_TO_METER_TABLE_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2dc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_SBPM_EXTS_1 =
{
	4,
	{
		{ dump_RDD_PKTGEN_SBPM_EXT, set_RDD_PKTGEN_SBPM_EXT, 0x2df0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT UDPSPDT_STREAM_RX_STAT_TABLE_1 =
{
	48,
	{
		{ dump_RDD_UDPSPDT_STREAM_RX_STAT, set_RDD_UDPSPDT_STREAM_RX_STAT, 0x2e00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TR471_SPDSVC_RX_PKT_ID_TABLE_1 =
{
	12,
	{
		{ dump_RDD_TR471_SPDSVC_RX_PKT_ID, set_RDD_TR471_SPDSVC_RX_PKT_ID, 0x2ec0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_BBMSG_REPLY_SCRATCH_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2ef0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_NUM_OF_AVAIL_SBPM_HDRS_1 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2ef8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDSVC_ANALYZER_STACK_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2f00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_TX_STREAM_SCRATCH_TABLE_1 =
{
	8,
	{
		{ dump_RDD_PKTGEN_TX_STREAM_SCRATCH_ENTRY, set_RDD_PKTGEN_TX_STREAM_SCRATCH_ENTRY, 0x2fb0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_SBPM_END_PTR_1 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2fb8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_TABLE_1 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x2fc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_DDR_CTX_TABLE_ADDRESS_1 =
{
	8,
	{
		{ dump_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, set_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, 0x2fe8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_TABLE_1 =
{
	16,
	{
		{ dump_RDD_DEBUG_PRINT_INFO, set_RDD_DEBUG_PRINT_INFO, 0x2ff0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT UDPSPDT_STREAM_TX_STAT_TABLE_1 =
{
	40,
	{
		{ dump_RDD_UDPSPDT_STREAM_TX_STAT, set_RDD_UDPSPDT_STREAM_TX_STAT, 0x3000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_HW_CFG_1 =
{
	20,
	{
		{ dump_RDD_DHD_HW_CONFIGURATION, set_RDD_DHD_HW_CONFIGURATION, 0x30a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_TABLE_CFG_TABLE_1 =
{
	1,
	{
		{ dump_RDD_TCAM_TABLE_CFG, set_RDD_TCAM_TABLE_CFG, 0x30b8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT HOST_TX_TRUNCATE_MIRRORING_TABLE_1 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x30c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_GENERIC_FIELDS_1 =
{
	2,
	{
		{ dump_RDD_TCAM_GENERIC, set_RDD_TCAM_GENERIC, 0x30e8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT POLICER_PARAMS_TABLE_1 =
{
	2,
	{
		{ dump_RDD_POLICER_PARAMS_ENTRY, set_RDD_POLICER_PARAMS_ENTRY, 0x3100 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_GLOBAL_CFG_1 =
{
	28,
	{
		{ dump_RDD_FPM_GLOBAL_CFG, set_RDD_FPM_GLOBAL_CFG, 0x31a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_QUEUE_TABLE_1 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x31c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GDX_PARAMS_TABLE_1 =
{
	12,
	{
		{ dump_RDD_GDX_PARAMS, set_RDD_GDX_PARAMS, 0x31f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_PROFILE_TABLE_1 =
{
	8,
	{
		{ dump_RDD_INGRESS_FILTER_CTRL, set_RDD_INGRESS_FILTER_CTRL, 0x3200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_SCRATCHPAD_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3280 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FW_ERROR_VECTOR_TABLE_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3360 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_DOWNLOAD_PD_FIFO_TABLE_1 =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x3380 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_EX_TABLE_1 =
{
	2,
	{
		{ dump_RDD_VPORT_CFG_EX_ENTRY, set_RDD_VPORT_CFG_EX_ENTRY, 0x33c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT UDPSPDT_TX_PARAMS_TABLE_1 =
{
	24,
	{
		{ dump_RDD_UDPSPDT_TX_PARAMS, set_RDD_UDPSPDT_TX_PARAMS, 0x3400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MULTICAST_KEY_MASK_1 =
{
	4,
	{
		{ dump_RDD_MULTICAST_KEY_MASK_ENTRY, set_RDD_MULTICAST_KEY_MASK_ENTRY, 0x3460 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_UPLOAD_PD_FIFO_TABLE_1 =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x3480 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_DESCRIPTOR_TABLE_1 =
{
	2,
	{
		{ dump_RDD_BUFMNG_DESCRIPTOR_ENTRY, set_RDD_BUFMNG_DESCRIPTOR_ENTRY, 0x34c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_METER_TO_POLICER_TABLE_1 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3500 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_SESSION_DATA_1 =
{
	32,
	{
		{ dump_RDD_PKTGEN_TX_PARAMS, set_RDD_PKTGEN_TX_PARAMS, 0x3540 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT COMMON_REPROCESSING_UPDATE_FIFO_TABLE_1 =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x3580 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDSVC_ANALYZER_UPDATE_FIFO_TABLE_1 =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x35c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_DOWNLOAD_UPDATE_FIFO_TABLE_1 =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x3600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCPSPDTEST_UPLOAD_UPDATE_FIFO_TABLE_1 =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x3640 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PKTGEN_FPM_UG_MGMT_1 =
{
	20,
	{
		{ dump_RDD_PKTGEN_FPM_UG_MGMT_ENTRY, set_RDD_PKTGEN_FPM_UG_MGMT_ENTRY, 0x3680 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_RL_OVERHEAD_TABLE_1 =
{
	1,
	{
		{ dump_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, set_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, 0x36c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_LOOKUP_PORT_MAPPING_TABLE_1 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3700 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BITS_CALC_MASKS_TABLE_1 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3740 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_PD_FIFO_TABLE_2 =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_TX_SCRATCHPAD_2 =
{
	8,
	{
		{ dump_RDD_BYTES_8, set_RDD_BYTES_8, 0x400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_PROFILING_TRACE_BUFFER_2 =
{
	4,
	{
		{ dump_RDD_TRACE_EVENT, set_RDD_TRACE_EVENT, 0x800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_FLOW_TABLE_2 =
{
	2,
	{
		{ dump_RDD_RX_FLOW_ENTRY, set_RDD_RX_FLOW_ENTRY, 0xa00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SERVICE_QUEUES_SCRATCHPAD_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xba8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_RATE_LIMITER_BUDGET_VALID_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xbb0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_TO_METER_TABLE_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xbc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING0_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xc00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_INTERRUPT_COALESCING_TABLE_2 =
{
	16,
	{
		{ dump_RDD_CPU_INTERRUPT_COALESCING_ENTRY, set_RDD_CPU_INTERRUPT_COALESCING_ENTRY, 0xd70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_RATE_LIMITER_PROFILE_TABLE_2 =
{
	4,
	{
		{ dump_RDD_RATE_LIMITER_PROFILE, set_RDD_RATE_LIMITER_PROFILE, 0xd80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING1_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xe00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_GEN_PARAM_2 =
{
	4,
	{
		{ dump_RDD_SPDTEST_GEN_CFG, set_RDD_SPDTEST_GEN_CFG, 0xf70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SERVICE_QUEUES_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xf80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING_8_TASKS_PACKET_BUFFER_2 =
{
	512,
	{
		{ dump_RDD_PACKET_BUFFER, set_RDD_PACKET_BUFFER, 0x1000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING2_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_L2_REASON_TABLE_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2170 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_DCL_IMG_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2180 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING3_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFFER_ALLOC_REPLY_2 =
{
	8,
	{
		{ dump_RDD_BYTES_8, set_RDD_BYTES_8, 0x2370 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_2 =
{
	8,
	{
		{ dump_RDD_GENERAL_TIMER_ENTRY, set_RDD_GENERAL_TIMER_ENTRY, 0x2380 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING4_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_SECONDARY_SCHEDULER_TABLE_2 =
{
	12,
	{
		{ dump_RDD_SECONDARY_SCHEDULER_DESCRIPTOR, set_RDD_SECONDARY_SCHEDULER_DESCRIPTOR, 0x2570 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT AQM_SQ_BITMAP_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x257c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SG_DESC_TABLE_2 =
{
	48,
	{
		{ dump_RDD_SG_DESC_ENTRY, set_RDD_SG_DESC_ENTRY, 0x2580 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_RATE_LIMITER_PROFILE_RESIDUE_TABLE_2 =
{
	1,
	{
		{ dump_RDD_RATE_LIMITER_PROFILE_RESIDUE, set_RDD_RATE_LIMITER_PROFILE_RESIDUE, 0x25e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING5_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_DISPATCHER_CREDIT_TABLE_2 =
{
	12,
	{
		{ dump_RDD_DISPATCHER_CREDIT_DESCRIPTOR, set_RDD_DISPATCHER_CREDIT_DESCRIPTOR, 0x2770 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_INT_INTERRUPT_SCRATCH_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x277c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_TABLE_2 =
{
	4,
	{
		{ dump_RDD_VPORT_CFG_ENTRY, set_RDD_VPORT_CFG_ENTRY, 0x2780 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SERVICE_QUEUES_AQM_TIMER_DISPATCHER_CREDIT_TABLE_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x27d0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DDR_LATENCY_DBG_USEC_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x27dc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_GLOBAL_REGISTERS_INIT_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x27e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING6_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_TX_EGRESS_DISPATCHER_CREDIT_TABLE_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2970 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DDR_LATENCY_DBG_USEC_MAX_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x297c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2980 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR_2 =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0x29c8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_TX_INGRESS_DISPATCHER_CREDIT_TABLE_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x29d0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MUTEX_TABLE_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x29dc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_POOL_NUMBER_MAPPING_TABLE_2 =
{
	1,
	{
		{ dump_RDD_FPM_POOL_NUMBER, set_RDD_FPM_POOL_NUMBER, 0x29e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING7_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2a00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_AQM_QUEUE_TABLE_2 =
{
	4,
	{
		{ dump_RDD_AQM_QUEUE_DESCRIPTOR, set_RDD_AQM_QUEUE_DESCRIPTOR, 0x2b70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_QUEUE_DYNAMIC_MNG_TABLE_2 =
{
	12,
	{
		{ dump_RDD_QUEUE_DYNAMIC_MNG_ENTRY, set_RDD_QUEUE_DYNAMIC_MNG_ENTRY, 0x2bf0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_HOST_CNT_DISABLE_TABLE_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2bfc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_SCHEDULING_QUEUE_TABLE_2 =
{
	10,
	{
		{ dump_RDD_SCHEDULING_QUEUE_DESCRIPTOR, set_RDD_SCHEDULING_QUEUE_DESCRIPTOR, 0x2c00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REGISTERS_BUFFER_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2d40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFFER_CONG_SCRATCHPAD_2 =
{
	8,
	{
		{ dump_RDD_BUFFER_CONG_Q_OCCUPANCY, set_RDD_BUFFER_CONG_Q_OCCUPANCY, 0x2dc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_RATE_LIMITER_BUDGET_DESCRIPTOR_TABLE_2 =
{
	8,
	{
		{ dump_RDD_RATE_LIMITER_BUDGET_DESCRIPTOR, set_RDD_RATE_LIMITER_BUDGET_DESCRIPTOR, 0x2e00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_RATE_LIMITER_PARAMS_DESCRIPTOR_TABLE_2 =
{
	8,
	{
		{ dump_RDD_RATE_LIMITER_PARAMS_DESCRIPTOR, set_RDD_RATE_LIMITER_PARAMS_DESCRIPTOR, 0x2f00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_SRAM_PD_FIFO_2 =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x3000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_FLOW_TABLE_2 =
{
	1,
	{
		{ dump_RDD_TX_FLOW_ENTRY, set_RDD_TX_FLOW_ENTRY, 0x3100 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_BAD_IPV4_HDR_CSUM_PACKETS_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x31d4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RX_INTERRUPT_ID_DDR_ADDR_2 =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0x31d8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_STATUS_TABLE_2 =
{
	32,
	{
		{ dump_RDD_BUFMNG_STATUS_ENTRY, set_RDD_BUFMNG_STATUS_ENTRY, 0x31e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_TX_0_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT AQM_SQ_TABLE_2 =
{
	2,
	{
		{ dump_RDD_AQM_SQ_ENTRY, set_RDD_AQM_SQ_ENTRY, 0x32c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_TX_1_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3300 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFFER_CONG_DQM_NOT_EMPTY_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x33c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_UPDATE_FIFO_START_INDEX_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x33f4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SYSTEM_CONFIGURATION_2 =
{
	8,
	{
		{ dump_RDD_SYSTEM_CONFIGURATION_ENTRY, set_RDD_SYSTEM_CONFIGURATION_ENTRY, 0x33f8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT POLICER_PARAMS_TABLE_2 =
{
	2,
	{
		{ dump_RDD_POLICER_PARAMS_ENTRY, set_RDD_POLICER_PARAMS_ENTRY, 0x3400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_TX_QUEUE_DROP_TABLE_2 =
{
	8,
	{
		{ dump_RDD_PACKETS_AND_BYTES, set_RDD_PACKETS_AND_BYTES, 0x34a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_BUFMNG_STATUS_TABLE_2 =
{
	32,
	{
		{ dump_RDD_BUFMNG_STATUS_ENTRY, set_RDD_BUFMNG_STATUS_ENTRY, 0x35a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_AND_VPORT_TO_METER_TABLE_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x35c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_FPM_THRESHOLDS_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x35f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TASK_IDX_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x35fc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_PROFILE_TABLE_2 =
{
	8,
	{
		{ dump_RDD_INGRESS_FILTER_CTRL, set_RDD_INGRESS_FILTER_CTRL, 0x3600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TR471_SPDSVC_RX_PKT_ID_TABLE_2 =
{
	12,
	{
		{ dump_RDD_TR471_SPDSVC_RX_PKT_ID, set_RDD_TR471_SPDSVC_RX_PKT_ID, 0x3680 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_RING_DESCRIPTOR_TABLE_2 =
{
	16,
	{
		{ dump_RDD_CPU_RING_DESCRIPTOR, set_RDD_CPU_RING_DESCRIPTOR, 0x36b0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_BUFFER_CONG_MGT_CFG_2 =
{
	48,
	{
		{ dump_RDD_BUFFER_CONG_MGT, set_RDD_BUFFER_CONG_MGT, 0x36c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_RING_INDEX_DDR_ADDR_TABLE_2 =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0x36f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SG_CONTEXT_TABLE_2 =
{
	64,
	{
		{ dump_RDD_SG_CONTEXT_ENTRY, set_RDD_SG_CONTEXT_ENTRY, 0x3700 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_SCRATCHPAD_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3780 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_RING_INTERRUPT_COUNTER_TABLE_2 =
{
	8,
	{
		{ dump_RDD_CPU_RING_INTERRUPT_COUNTER_ENTRY, set_RDD_CPU_RING_INTERRUPT_COUNTER_ENTRY, 0x3848 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_INTERRUPT_SCRATCH_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3850 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_TX_RING_INDICES_VALUES_TABLE_2 =
{
	4,
	{
		{ dump_RDD_CPU_TX_RING_INDICES, set_RDD_CPU_TX_RING_INDICES, 0x3858 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_STACK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3860 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_TABLE_2 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x3880 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_DDR_CTX_TABLE_ADDRESS_2 =
{
	8,
	{
		{ dump_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, set_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, 0x38a8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_TABLE_2 =
{
	16,
	{
		{ dump_RDD_DEBUG_PRINT_INFO, set_RDD_DEBUG_PRINT_INFO, 0x38b0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT HOST_TX_TRUNCATE_MIRRORING_TABLE_2 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x38c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_GENERIC_FIELDS_2 =
{
	2,
	{
		{ dump_RDD_TCAM_GENERIC, set_RDD_TCAM_GENERIC, 0x38e8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_SHADOW_RD_IDX_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x38f8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DOS_DROP_REASONS_CFG_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x38fa },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_ACTION_VEC_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x38fc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MCAST_MAX_REPLICATION_FLAG_TABLE_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x38fe },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_QUEUE_TABLE_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3900 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_SHADOW_WR_IDX_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3928 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT AQM_NUM_QUEUES_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x392a },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_FIRST_QUEUE_MAPPING_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x392c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_NUM_OF_RX_FLOWS_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x392e },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_WAN_FLOW_TABLE_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x392f },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GDX_PARAMS_TABLE_2 =
{
	12,
	{
		{ dump_RDD_GDX_PARAMS, set_RDD_GDX_PARAMS, 0x3930 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_CONFIGURATION_2 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x393c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_MIRRORING_CONFIGURATION_2 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x393e },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_EX_TABLE_2 =
{
	2,
	{
		{ dump_RDD_VPORT_CFG_EX_ENTRY, set_RDD_VPORT_CFG_EX_ENTRY, 0x3940 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_TABLE_CFG_TABLE_2 =
{
	1,
	{
		{ dump_RDD_TCAM_TABLE_CFG, set_RDD_TCAM_TABLE_CFG, 0x3968 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CORE_ID_TABLE_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x396a },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PRINTR_CNTR_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x396b },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_DISABLE_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x396c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REDIRECT_MODE_2 =
{
	1,
	{
		{ dump_RDD_CPU_REDIRECT_MODE_ENTRY, set_RDD_CPU_REDIRECT_MODE_ENTRY, 0x396d },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_CORE_LOCK_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x396e },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_CLASSIFICATION_CFG_TABLE_2 =
{
	1,
	{
		{ dump_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, set_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, 0x396f },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_RECYCLE_NEXT_PTR_TABLE_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3970 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SRAM_DUMMY_STORE_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3972 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_DESCRIPTOR_TABLE_2 =
{
	2,
	{
		{ dump_RDD_BUFMNG_DESCRIPTOR_ENTRY, set_RDD_BUFMNG_DESCRIPTOR_ENTRY, 0x3980 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_ENABLED_QUEUES_TABLE_2 =
{
	34,
	{
		{ dump_RDD_ENABLED_QUEUES_ENTRY, set_RDD_ENABLED_QUEUES_ENTRY, 0x39c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_UPDATE_FIFO_TABLE_2 =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x3a00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_FW_FLUSH_TABLE_2 =
{
	28,
	{
		{ dump_RDD_FW_FLUSH_ENTRY, set_RDD_FW_FLUSH_ENTRY, 0x3a20 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_SCHEDULER_TABLE_2 =
{
	24,
	{
		{ dump_RDD_SCHEDULER_DESCRIPTOR, set_RDD_SCHEDULER_DESCRIPTOR, 0x3a40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_HW_CFG_2 =
{
	20,
	{
		{ dump_RDD_DHD_HW_CONFIGURATION, set_RDD_DHD_HW_CONFIGURATION, 0x3a60 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_DCL_DATA_BASE_2 =
{
	32,
	{
		{ dump_RDD_DCL_DATA, set_RDD_DCL_DATA, 0x3a80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_SCHEDULER_POOL_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3aa0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_RL_OVERHEAD_TABLE_2 =
{
	1,
	{
		{ dump_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, set_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, 0x3ac0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_AQM_QUEUE_TIMER_TABLE_2 =
{
	1,
	{
		{ dump_RDD_AQM_QUEUE_TIMER_DESCRIPTOR, set_RDD_AQM_QUEUE_TIMER_DESCRIPTOR, 0x3ad8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_METER_TO_POLICER_TABLE_2 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3b00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_TX_RING_DESCRIPTOR_TABLE_2 =
{
	16,
	{
		{ dump_RDD_CPU_RING_DESCRIPTOR, set_RDD_CPU_RING_DESCRIPTOR, 0x3b20 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_LOOKUP_PORT_MAPPING_TABLE_2 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3b40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_GLOBAL_CFG_2 =
{
	28,
	{
		{ dump_RDD_FPM_GLOBAL_CFG, set_RDD_FPM_GLOBAL_CFG, 0x3b60 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RING_CPU_TX_DESCRIPTOR_DATA_TABLE_2 =
{
	16,
	{
		{ dump_RDD_RING_CPU_TX_DESCRIPTOR, set_RDD_RING_CPU_TX_DESCRIPTOR, 0x3b80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FW_ERROR_VECTOR_TABLE_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3ba0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT QUEUE_THRESHOLD_VECTOR_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3bc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MULTICAST_KEY_MASK_2 =
{
	4,
	{
		{ dump_RDD_MULTICAST_KEY_MASK_ENTRY, set_RDD_MULTICAST_KEY_MASK_ENTRY, 0x3be0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SQ_TM_PI2_PROBABILITY_CALC_DESCRIPTOR_2 =
{
	20,
	{
		{ dump_RDD_PI2_PROBABILITY_CALC_DESCRIPTOR, set_RDD_PI2_PROBABILITY_CALC_DESCRIPTOR, 0x3c00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BITS_CALC_MASKS_TABLE_2 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3c40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_TX_SYNC_FIFO_TABLE_2 =
{
	8,
	{
		{ dump_RDD_CPU_TX_SYNC_FIFO_ENTRY, set_RDD_CPU_TX_SYNC_FIFO_ENTRY, 0x3c80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_AUX_INFO_CACHE_TABLE_3 =
{
	24,
	{
		{ dump_RDD_DHD_AUX_INFO_CACHE_ENTRY, set_RDD_DHD_AUX_INFO_CACHE_ENTRY, 0x0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_FPM_BUFMNG_RELEASE_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x480 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_DOORBELL_TX_POST_VALUE_3 =
{
	4,
	{
		{ dump_RDD_DHD_DOORBELL, set_RDD_DHD_DOORBELL, 0x500 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_FLOW_TABLE_3 =
{
	2,
	{
		{ dump_RDD_RX_FLOW_ENTRY, set_RDD_RX_FLOW_ENTRY, 0x600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SYSTEM_CONFIGURATION_3 =
{
	8,
	{
		{ dump_RDD_SYSTEM_CONFIGURATION_ENTRY, set_RDD_SYSTEM_CONFIGURATION_ENTRY, 0x7a8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_GEN_PARAM_3 =
{
	4,
	{
		{ dump_RDD_SPDTEST_GEN_CFG, set_RDD_SPDTEST_GEN_CFG, 0x7b0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_TO_METER_TABLE_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x7c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_FLOW_RING_CACHE_CTX_TABLE_3 =
{
	16,
	{
		{ dump_RDD_DHD_FLOW_RING_CACHE_CTX_ENTRY, set_RDD_DHD_FLOW_RING_CACHE_CTX_ENTRY, 0x800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_FLOW_TABLE_3 =
{
	1,
	{
		{ dump_RDD_TX_FLOW_ENTRY, set_RDD_TX_FLOW_ENTRY, 0xb00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MUTEX_TABLE_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xbd4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR_3 =
{
	8,
	{
		{ dump_RDD_DDR_ADDRESS, set_RDD_DDR_ADDRESS, 0xbd8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_GLOBAL_REGISTERS_INIT_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xbe0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_POST_COMMON_RADIO_DATA_3 =
{
	216,
	{
		{ dump_RDD_DHD_POST_COMMON_RADIO_ENTRY, set_RDD_DHD_POST_COMMON_RADIO_ENTRY, 0xc00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_DDR_CTX_TABLE_ADDRESS_3 =
{
	8,
	{
		{ dump_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, set_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, 0xe88 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_L2_REASON_TABLE_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xe90 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_POOL_NUMBER_MAPPING_TABLE_3 =
{
	1,
	{
		{ dump_RDD_FPM_POOL_NUMBER, set_RDD_FPM_POOL_NUMBER, 0xea0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_AND_VPORT_TO_METER_TABLE_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xec0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT NULL_BUFFER_3 =
{
	8,
	{
		{ dump_RDD_BYTES_8, set_RDD_BYTES_8, 0xef0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT POLICER_PARAMS_TABLE_3 =
{
	2,
	{
		{ dump_RDD_POLICER_PARAMS_ENTRY, set_RDD_POLICER_PARAMS_ENTRY, 0xf00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_STATUS_TABLE_3 =
{
	32,
	{
		{ dump_RDD_BUFMNG_STATUS_ENTRY, set_RDD_BUFMNG_STATUS_ENTRY, 0xfa0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TR471_SPDSVC_RX_PKT_ID_TABLE_3 =
{
	12,
	{
		{ dump_RDD_TR471_SPDSVC_RX_PKT_ID, set_RDD_TR471_SPDSVC_RX_PKT_ID, 0xfc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_QUEUE_DYNAMIC_MNG_TABLE_3 =
{
	12,
	{
		{ dump_RDD_QUEUE_DYNAMIC_MNG_ENTRY, set_RDD_QUEUE_DYNAMIC_MNG_ENTRY, 0xff0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_HOST_CNT_DISABLE_TABLE_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xffc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING_8_TASKS_PACKET_BUFFER_3 =
{
	512,
	{
		{ dump_RDD_PACKET_BUFFER, set_RDD_PACKET_BUFFER, 0x1000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_PROFILING_TRACE_BUFFER_3 =
{
	4,
	{
		{ dump_RDD_TRACE_EVENT, set_RDD_TRACE_EVENT, 0x2000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING0_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_FPM_THRESHOLDS_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2370 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_BAD_IPV4_HDR_CSUM_PACKETS_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x237c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_BACKUP_INDEX_CACHE_3 =
{
	32,
	{
		{ dump_RDD_DHD_BACKUP_IDX_CACHE_TABLE, set_RDD_DHD_BACKUP_IDX_CACHE_TABLE, 0x2380 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TIMER_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x23e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING1_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_CPU_INT_ID_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2570 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDSVC_WLAN_TXPOST_PARAMS_TABLE_3 =
{
	2,
	{
		{ dump_RDD_SPDSVC_WLAN_TXPOST_PARAMS, set_RDD_SPDSVC_WLAN_TXPOST_PARAMS, 0x257c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DOS_DROP_REASONS_CFG_3 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x257e },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_TABLE_3 =
{
	4,
	{
		{ dump_RDD_VPORT_CFG_ENTRY, set_RDD_VPORT_CFG_ENTRY, 0x2580 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_MIRRORING_DISPATCHER_CREDIT_TABLE_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x25d0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TASK_IDX_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x25dc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_POST_UPDATE_FIFO_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x25e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING2_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_TABLE_3 =
{
	16,
	{
		{ dump_RDD_DEBUG_PRINT_INFO, set_RDD_DEBUG_PRINT_INFO, 0x2770 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_L2_HEADER_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2780 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_GENERIC_FIELDS_3 =
{
	2,
	{
		{ dump_RDD_TCAM_GENERIC, set_RDD_TCAM_GENERIC, 0x27c8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MCAST_MAX_REPLICATION_FLAG_TABLE_3 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x27d8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT AQM_NUM_QUEUES_3 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x27da },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_NUM_OF_RX_FLOWS_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x27dc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_WAN_FLOW_TABLE_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x27dd },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_CONFIGURATION_3 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x27de },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_HW_CFG_3 =
{
	20,
	{
		{ dump_RDD_DHD_HW_CONFIGURATION, set_RDD_DHD_HW_CONFIGURATION, 0x27e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_MIRRORING_CONFIGURATION_3 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x27f4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CORE_ID_TABLE_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x27f6 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PRINTR_CNTR_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x27f7 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_TABLE_CFG_TABLE_3 =
{
	1,
	{
		{ dump_RDD_TCAM_TABLE_CFG, set_RDD_TCAM_TABLE_CFG, 0x27f8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_DISABLE_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x27fa },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REDIRECT_MODE_3 =
{
	1,
	{
		{ dump_RDD_CPU_REDIRECT_MODE_ENTRY, set_RDD_CPU_REDIRECT_MODE_ENTRY, 0x27fb },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_CORE_LOCK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x27fc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_CLASSIFICATION_CFG_TABLE_3 =
{
	1,
	{
		{ dump_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, set_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, 0x27fd },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SRAM_DUMMY_STORE_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x27fe },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING3_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REGISTERS_BUFFER_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2970 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GDX_PARAMS_TABLE_3 =
{
	12,
	{
		{ dump_RDD_GDX_PARAMS, set_RDD_GDX_PARAMS, 0x29f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING4_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2a00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_CPU_TX_POST_RING_DESCRIPTOR_TABLE_3 =
{
	16,
	{
		{ dump_RDD_CPU_RING_DESCRIPTOR, set_RDD_CPU_RING_DESCRIPTOR, 0x2b80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_TABLE_3 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x2bc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING5_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2c00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_CPU_RECYCLE_RING_DESCRIPTOR_TABLE_3 =
{
	16,
	{
		{ dump_RDD_CPU_RING_DESCRIPTOR, set_RDD_CPU_RING_DESCRIPTOR, 0x2d80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT HOST_TX_TRUNCATE_MIRRORING_TABLE_3 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x2dc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING6_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2e00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_QUEUE_TABLE_3 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2f80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_EX_TABLE_3 =
{
	2,
	{
		{ dump_RDD_VPORT_CFG_EX_ENTRY, set_RDD_VPORT_CFG_EX_ENTRY, 0x2fc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING7_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_DESCRIPTOR_TABLE_3 =
{
	2,
	{
		{ dump_RDD_BUFMNG_DESCRIPTOR_ENTRY, set_RDD_BUFMNG_DESCRIPTOR_ENTRY, 0x3180 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_POST_UPDATE_FIFO_TABLE_3 =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x31c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_GLOBAL_CFG_3 =
{
	28,
	{
		{ dump_RDD_FPM_GLOBAL_CFG, set_RDD_FPM_GLOBAL_CFG, 0x31e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_POST_FLOW_RING_BUFFER_3 =
{
	48,
	{
		{ dump_RDD_DHD_TX_POST_DESCRIPTOR, set_RDD_DHD_TX_POST_DESCRIPTOR, 0x3200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FW_ERROR_VECTOR_TABLE_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x32a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_RL_OVERHEAD_TABLE_3 =
{
	1,
	{
		{ dump_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, set_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, 0x32c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MULTICAST_KEY_MASK_3 =
{
	4,
	{
		{ dump_RDD_MULTICAST_KEY_MASK_ENTRY, set_RDD_MULTICAST_KEY_MASK_ENTRY, 0x32e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_POST_0_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3300 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_LOOKUP_PORT_MAPPING_TABLE_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x33c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_POST_1_STACK_3 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BITS_CALC_MASKS_TABLE_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x34c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_PROFILE_TABLE_3 =
{
	8,
	{
		{ dump_RDD_INGRESS_FILTER_CTRL, set_RDD_INGRESS_FILTER_CTRL, 0x3500 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_SCRATCHPAD_3 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3580 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_METER_TO_POLICER_TABLE_3 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3680 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_TX_POST_PD_FIFO_TABLE_3 =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x3700 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_FLOW_RING_CACHE_LKP_TABLE_3 =
{
	2,
	{
		{ dump_RDD_DHD_FLOW_RING_CACHE_LKP_ENTRY, set_RDD_DHD_FLOW_RING_CACHE_LKP_ENTRY, 0x3800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_FLOW_TABLE_4 =
{
	1,
	{
		{ dump_RDD_TX_FLOW_ENTRY, set_RDD_TX_FLOW_ENTRY, 0x0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MUTEX_TABLE_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xd4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_BBH_TX_WAKE_UP_DATA_TABLE_4 =
{
	8,
	{
		{ dump_RDD_BBH_TX_WAKE_UP_DATA_ENTRY, set_RDD_BBH_TX_WAKE_UP_DATA_ENTRY, 0xd8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_RATE_LIMITER_PROFILE_RESIDUE_TABLE_4 =
{
	1,
	{
		{ dump_RDD_RATE_LIMITER_PROFILE_RESIDUE, set_RDD_RATE_LIMITER_PROFILE_RESIDUE, 0xe0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DIRECT_FLOW_PD_TABLE_4 =
{
	16,
	{
		{ dump_RDD_PROCESSING_RX_DESCRIPTOR, set_RDD_PROCESSING_RX_DESCRIPTOR, 0x100 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_RATE_LIMITER_BUDGET_VALID_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x110 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_GLOBAL_REGISTERS_INIT_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x120 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_TM_FLOW_CNTR_TABLE_4 =
{
	1,
	{
		{ dump_RDD_TM_FLOW_CNTR_ENTRY, set_RDD_TM_FLOW_CNTR_ENTRY, 0x140 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_RATE_LIMITER_PROFILE_TABLE_4 =
{
	4,
	{
		{ dump_RDD_RATE_LIMITER_PROFILE, set_RDD_RATE_LIMITER_PROFILE, 0x180 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_FLOW_TABLE_4 =
{
	2,
	{
		{ dump_RDD_RX_FLOW_ENTRY, set_RDD_RX_FLOW_ENTRY, 0x200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MIRRORING_SCRATCH_4 =
{
	8,
	{
		{ dump_RDD_BYTES_8, set_RDD_BYTES_8, 0x3a8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_GEN_PARAM_4 =
{
	4,
	{
		{ dump_RDD_SPDTEST_GEN_CFG, set_RDD_SPDTEST_GEN_CFG, 0x3b0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_TO_METER_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_SCHEDULING_QUEUE_TABLE_4 =
{
	10,
	{
		{ dump_RDD_SCHEDULING_QUEUE_DESCRIPTOR, set_RDD_SCHEDULING_QUEUE_DESCRIPTOR, 0x400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_L2_REASON_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x770 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_DCL_IMG_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x780 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_RATE_LIMITER_BUDGET_DESCRIPTOR_TABLE_4 =
{
	8,
	{
		{ dump_RDD_RATE_LIMITER_BUDGET_DESCRIPTOR, set_RDD_RATE_LIMITER_BUDGET_DESCRIPTOR, 0x800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT UPDATE_FIFO_STACK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xac0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_SCHEDULER_TABLE_4 =
{
	24,
	{
		{ dump_RDD_SCHEDULER_DESCRIPTOR, set_RDD_SCHEDULER_DESCRIPTOR, 0xb00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SYSTEM_CONFIGURATION_4 =
{
	8,
	{
		{ dump_RDD_SYSTEM_CONFIGURATION_ENTRY, set_RDD_SYSTEM_CONFIGURATION_ENTRY, 0xba8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_MIRRORING_DISPATCHER_CREDIT_TABLE_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xbb0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_HOST_CNT_DISABLE_TABLE_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xbbc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFFER_CONG_SCRATCHPAD_4 =
{
	8,
	{
		{ dump_RDD_BUFFER_CONG_Q_OCCUPANCY, set_RDD_BUFFER_CONG_Q_OCCUPANCY, 0xbc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_RATE_LIMITER_PARAMS_DESCRIPTOR_TABLE_4 =
{
	8,
	{
		{ dump_RDD_RATE_LIMITER_PARAMS_DESCRIPTOR, set_RDD_RATE_LIMITER_PARAMS_DESCRIPTOR, 0xc00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFFER_CONG_DQM_NOT_EMPTY_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xec0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_BAD_IPV4_HDR_CSUM_PACKETS_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xef4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_DDR_CTX_TABLE_ADDRESS_4 =
{
	8,
	{
		{ dump_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, set_RDD_IPTV_DDR_CTX_TABLE_ADDRESS, 0xef8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_TASK_0_STACK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xf00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_POOL_NUMBER_MAPPING_TABLE_4 =
{
	1,
	{
		{ dump_RDD_FPM_POOL_NUMBER, set_RDD_FPM_POOL_NUMBER, 0xfa0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REASON_AND_VPORT_TO_METER_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0xfc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_QUEUE_DYNAMIC_MNG_TABLE_4 =
{
	12,
	{
		{ dump_RDD_QUEUE_DYNAMIC_MNG_ENTRY, set_RDD_QUEUE_DYNAMIC_MNG_ENTRY, 0xff0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_DCL_MULTIPLE_CNTR_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0xffc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING_4_TASKS_PACKET_BUFFER_4 =
{
	512,
	{
		{ dump_RDD_PACKET_BUFFER, set_RDD_PACKET_BUFFER, 0x1000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_PROFILING_TRACE_BUFFER_4 =
{
	4,
	{
		{ dump_RDD_TRACE_EVENT, set_RDD_TRACE_EVENT, 0x1800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING0_STACK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x1a00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_FPM_THRESHOLDS_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x1b70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TASK_IDX_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x1b7c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_4 =
{
	8,
	{
		{ dump_RDD_GENERAL_TIMER_ENTRY, set_RDD_GENERAL_TIMER_ENTRY, 0x1b80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING1_STACK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x1c00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_TABLE_4 =
{
	16,
	{
		{ dump_RDD_DEBUG_PRINT_INFO, set_RDD_DEBUG_PRINT_INFO, 0x1d70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DIRECT_FLOW_STACK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x1d80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING2_STACK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x1e00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_GENERIC_FIELDS_4 =
{
	2,
	{
		{ dump_RDD_TCAM_GENERIC, set_RDD_TCAM_GENERIC, 0x1f70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_AQM_QUEUE_TIMER_TABLE_4 =
{
	1,
	{
		{ dump_RDD_AQM_QUEUE_TIMER_DESCRIPTOR, set_RDD_AQM_QUEUE_TIMER_DESCRIPTOR, 0x1f80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DOS_DROP_REASONS_CFG_4 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x1fd8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_ACTION_VEC_4 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x1fda },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MCAST_MAX_REPLICATION_FLAG_TABLE_4 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x1fdc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT AQM_NUM_QUEUES_4 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x1fde },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_STATUS_TABLE_4 =
{
	32,
	{
		{ dump_RDD_BUFMNG_STATUS_ENTRY, set_RDD_BUFMNG_STATUS_ENTRY, 0x1fe0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_PD_FIFO_TABLE_4 =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x2000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT POLICER_PARAMS_TABLE_4 =
{
	2,
	{
		{ dump_RDD_POLICER_PARAMS_ENTRY, set_RDD_POLICER_PARAMS_ENTRY, 0x2900 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DIRECT_FLOW_CNTR_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x29a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TR471_SPDSVC_RX_PKT_ID_TABLE_4 =
{
	12,
	{
		{ dump_RDD_TR471_SPDSVC_RX_PKT_ID, set_RDD_TR471_SPDSVC_RX_PKT_ID, 0x29c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GDX_PARAMS_TABLE_4 =
{
	12,
	{
		{ dump_RDD_GDX_PARAMS, set_RDD_GDX_PARAMS, 0x29f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_BB_DESTINATION_TABLE_4 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x29fc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DIRECT_FLOW_WAN_VIQ_EXCLUSIVE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x29fe },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SPDTEST_NUM_OF_RX_FLOWS_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x29ff },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PROCESSING3_STACK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2a00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TCAM_TABLE_CFG_TABLE_4 =
{
	1,
	{
		{ dump_RDD_TCAM_TABLE_CFG, set_RDD_TCAM_TABLE_CFG, 0x2b70 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_CONFIGURATION_4 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x2b72 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_MIRRORING_CONFIGURATION_4 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x2b74 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_WAN_FLOW_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2b76 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CORE_ID_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2b77 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MAC_TYPE_4 =
{
	2,
	{
		{ dump_RDD_MAC_TYPE_ENTRY, set_RDD_MAC_TYPE_ENTRY, 0x2b78 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_FIRST_QUEUE_MAPPING_4 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2b7a },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PRINTR_CNTR_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2b7c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_TX_PAUSE_NACK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2b7d },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_EXCEPTION_4 =
{
	1,
	{
		{ dump_RDD_TX_EXCEPTION_ENTRY, set_RDD_TX_EXCEPTION_ENTRY, 0x2b7e },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CSO_DISABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2b7f },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_SECONDARY_SCHEDULER_TABLE_4 =
{
	12,
	{
		{ dump_RDD_SECONDARY_SCHEDULER_DESCRIPTOR, set_RDD_SECONDARY_SCHEDULER_DESCRIPTOR, 0x2b80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_REDIRECT_MODE_4 =
{
	1,
	{
		{ dump_RDD_CPU_REDIRECT_MODE_ENTRY, set_RDD_CPU_REDIRECT_MODE_ENTRY, 0x2bd4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_CORE_LOCK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2bd5 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT IPTV_CLASSIFICATION_CFG_TABLE_4 =
{
	1,
	{
		{ dump_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, set_RDD_IPTV_CLASSIFICATION_CFG_ENTRY, 0x2bd6 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_DIRECT_ENABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2bd7 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SRAM_DUMMY_STORE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2bd8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BACKUP_BBH_INGRESS_COUNTERS_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2bd9 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BACKUP_BBH_EGRESS_COUNTERS_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2bda },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_FW_FLUSH_TABLE_4 =
{
	28,
	{
		{ dump_RDD_FW_FLUSH_ENTRY, set_RDD_FW_FLUSH_ENTRY, 0x2be0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_AQM_QUEUE_TABLE_4 =
{
	4,
	{
		{ dump_RDD_AQM_QUEUE_DESCRIPTOR, set_RDD_AQM_QUEUE_DESCRIPTOR, 0x2c00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_TX_QUEUE_DROP_TABLE_4 =
{
	8,
	{
		{ dump_RDD_PACKETS_AND_BYTES, set_RDD_PACKETS_AND_BYTES, 0x2d60 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_TABLE_4 =
{
	4,
	{
		{ dump_RDD_VPORT_CFG_ENTRY, set_RDD_VPORT_CFG_ENTRY, 0x2f80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DIRECT_FLOW_EPON_CONTROL_SCRATCH_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2fe0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DIRECT_FLOW_RX_MIRRORING_SCRATCHPAD_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_PI2_PROBABILITY_CALC_DESCRIPTOR_4 =
{
	20,
	{
		{ dump_RDD_PI2_PROBABILITY_CALC_DESCRIPTOR, set_RDD_PI2_PROBABILITY_CALC_DESCRIPTOR, 0x30a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_BUFFER_CONG_MGT_CFG_4 =
{
	48,
	{
		{ dump_RDD_BUFFER_CONG_MGT, set_RDD_BUFFER_CONG_MGT, 0x30c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT INGRESS_FILTER_PROFILE_TABLE_4 =
{
	8,
	{
		{ dump_RDD_INGRESS_FILTER_CTRL, set_RDD_INGRESS_FILTER_CTRL, 0x3100 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_SCRATCHPAD_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3180 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_SCHEDULER_POOL_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3248 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DHD_HW_CFG_4 =
{
	20,
	{
		{ dump_RDD_DHD_HW_CONFIGURATION, set_RDD_DHD_HW_CONFIGURATION, 0x3320 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_TABLE_4 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x3340 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_STACK_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3380 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_GLOBAL_CFG_4 =
{
	28,
	{
		{ dump_RDD_FPM_GLOBAL_CFG, set_RDD_FPM_GLOBAL_CFG, 0x33e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_BBH_QUEUE_TABLE_4 =
{
	8,
	{
		{ dump_RDD_BBH_QUEUE_DESCRIPTOR, set_RDD_BBH_QUEUE_DESCRIPTOR, 0x3400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REGISTERS_BUFFER_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3440 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_CPU_TX_ABS_COUNTERS_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x34c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_TABLE_4 =
{
	40,
	{
		{ dump_RDD_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_ENTRY, set_RDD_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_ENTRY, 0x3540 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FW_ERROR_VECTOR_TABLE_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x35a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT HOST_TX_TRUNCATE_MIRRORING_TABLE_4 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x35c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_TX_TRUNCATE_MIRRORING_TABLE_4 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x3600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT LOOPBACK_QUEUE_TABLE_4 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3640 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_CFG_EX_TABLE_4 =
{
	2,
	{
		{ dump_RDD_VPORT_CFG_EX_ENTRY, set_RDD_VPORT_CFG_EX_ENTRY, 0x3680 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_DESCRIPTOR_TABLE_4 =
{
	2,
	{
		{ dump_RDD_BUFMNG_DESCRIPTOR_ENTRY, set_RDD_BUFMNG_DESCRIPTOR_ENTRY, 0x36c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_ENABLED_QUEUES_TABLE_4 =
{
	34,
	{
		{ dump_RDD_ENABLED_QUEUES_ENTRY, set_RDD_ENABLED_QUEUES_ENTRY, 0x3700 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT UPDATE_FIFO_TABLE_4 =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x3740 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MULTICAST_KEY_MASK_4 =
{
	4,
	{
		{ dump_RDD_MULTICAST_KEY_MASK_ENTRY, set_RDD_MULTICAST_KEY_MASK_ENTRY, 0x3760 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT ETH_TM_DCL_DATA_BASE_4 =
{
	32,
	{
		{ dump_RDD_DCL_DATA, set_RDD_DCL_DATA, 0x3780 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_RL_OVERHEAD_TABLE_4 =
{
	1,
	{
		{ dump_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, set_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, 0x37c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CPU_METER_TO_POLICER_TABLE_4 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x3800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_VPORT_TO_RL_OVERHEAD_TABLE_4 =
{
	1,
	{
		{ dump_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, set_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, 0x3840 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT VPORT_TO_LOOKUP_PORT_MAPPING_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3880 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BITS_CALC_MASKS_TABLE_4 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x38c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DS_TM_BBH_TX_EGRESS_COUNTER_TABLE_4 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3900 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_PD_FIFO_TABLE_5 =
{
	16,
	{
		{ dump_RDD_PROCESSING_TX_DESCRIPTOR, set_RDD_PROCESSING_TX_DESCRIPTOR, 0x0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT WAN_EPON_STACK_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x1080 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REPORTING_QUEUE_ACCUMULATED_TABLE_5 =
{
	16,
	{
		{ dump_RDD_QM_QUEUE_COUNTER_DATA, set_RDD_QM_QUEUE_COUNTER_DATA, 0x1100 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_SECONDARY_SCHEDULER_TABLE_5 =
{
	12,
	{
		{ dump_RDD_SECONDARY_SCHEDULER_DESCRIPTOR, set_RDD_SECONDARY_SCHEDULER_DESCRIPTOR, 0x1200 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_RATE_LIMITER_PROFILE_TABLE_5 =
{
	4,
	{
		{ dump_RDD_RATE_LIMITER_PROFILE, set_RDD_RATE_LIMITER_PROFILE, 0x1380 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_SCHEDULER_TABLE_5 =
{
	24,
	{
		{ dump_RDD_SCHEDULER_DESCRIPTOR, set_RDD_SCHEDULER_DESCRIPTOR, 0x1400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MIRRORING_SCRATCH_5 =
{
	8,
	{
		{ dump_RDD_BYTES_8, set_RDD_BYTES_8, 0x1718 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_RATE_LIMITER_PROFILE_RESIDUE_TABLE_5 =
{
	1,
	{
		{ dump_RDD_RATE_LIMITER_PROFILE_RESIDUE, set_RDD_RATE_LIMITER_PROFILE_RESIDUE, 0x1720 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT UPDATE_FIFO_STACK_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x1740 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_DCL_IMG_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x1780 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_SCHEDULING_QUEUE_TABLE_5 =
{
	10,
	{
		{ dump_RDD_SCHEDULING_QUEUE_DESCRIPTOR, set_RDD_SCHEDULING_QUEUE_DESCRIPTOR, 0x1800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REPORT_BBH_TX_QUEUE_ID_TABLE_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x1d28 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_RATE_LIMITER_BUDGET_VALID_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x1d30 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFFER_CONG_SCRATCHPAD_5 =
{
	8,
	{
		{ dump_RDD_BUFFER_CONG_Q_OCCUPANCY, set_RDD_BUFFER_CONG_Q_OCCUPANCY, 0x1d40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_TM_FLOW_CNTR_TABLE_5 =
{
	1,
	{
		{ dump_RDD_TM_FLOW_CNTR_ENTRY, set_RDD_TM_FLOW_CNTR_ENTRY, 0x1d80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_BBH_QUEUE_TABLE_5 =
{
	8,
	{
		{ dump_RDD_BBH_QUEUE_DESCRIPTOR, set_RDD_BBH_QUEUE_DESCRIPTOR, 0x1e00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CHANNEL_STASH_LEFTOVER_TABLE_5 =
{
	8,
	{
		{ dump_RDD_CHANNEL_STASH_LEFTOVER_ENTRY, set_RDD_CHANNEL_STASH_LEFTOVER_ENTRY, 0x1f08 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_DISPATCHER_CREDIT_TABLE_5 =
{
	12,
	{
		{ dump_RDD_DISPATCHER_CREDIT_DESCRIPTOR, set_RDD_DISPATCHER_CREDIT_DESCRIPTOR, 0x1f10 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GHOST_REPORTING_GLOBAL_CFG_5 =
{
	4,
	{
		{ dump_RDD_GHOST_REPORTING_GLOBAL_CFG_ENTRY, set_RDD_GHOST_REPORTING_GLOBAL_CFG_ENTRY, 0x1f1c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_GLOBAL_REGISTERS_INIT_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x1f20 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFFER_CONG_DQM_NOT_EMPTY_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x1f40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MUTEX_TABLE_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x1f74 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SYSTEM_CONFIGURATION_5 =
{
	8,
	{
		{ dump_RDD_SYSTEM_CONFIGURATION_ENTRY, set_RDD_SYSTEM_CONFIGURATION_ENTRY, 0x1f78 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_5 =
{
	8,
	{
		{ dump_RDD_GENERAL_TIMER_ENTRY, set_RDD_GENERAL_TIMER_ENTRY, 0x1f80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_RATE_LIMITER_BUDGET_DESCRIPTOR_TABLE_5 =
{
	8,
	{
		{ dump_RDD_RATE_LIMITER_BUDGET_DESCRIPTOR, set_RDD_RATE_LIMITER_BUDGET_DESCRIPTOR, 0x2000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_POOL_NUMBER_MAPPING_TABLE_5 =
{
	1,
	{
		{ dump_RDD_FPM_POOL_NUMBER, set_RDD_FPM_POOL_NUMBER, 0x2420 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_BUFFER_CONG_MGT_CFG_5 =
{
	48,
	{
		{ dump_RDD_BUFFER_CONG_MGT, set_RDD_BUFFER_CONG_MGT, 0x2440 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_MIRRORING_DISPATCHER_CREDIT_TABLE_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2470 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BUFMNG_HOST_CNT_DISABLE_TABLE_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x247c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_STASH_TABLE_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2480 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT WAN_STACK_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2500 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT EPON_UPDATE_FIFO_STACK_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x25a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT HOST_TX_TRUNCATE_MIRRORING_TABLE_5 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x25c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_WAN_0_BBH_TX_WAKE_UP_DATA_TABLE_5 =
{
	8,
	{
		{ dump_RDD_BBH_TX_WAKE_UP_DATA_ENTRY, set_RDD_BBH_TX_WAKE_UP_DATA_ENTRY, 0x25e8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DISPATCHER_CREDIT_TABLE_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x25f0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TASK_IDX_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x25fc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REPORTING_QUEUE_COUNTER_TABLE_5 =
{
	2,
	{
		{ dump_RDD_REPORTING_QUEUE_COUNTER, set_RDD_REPORTING_QUEUE_COUNTER, 0x2600 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_TX_TRUNCATE_MIRRORING_TABLE_5 =
{
	2,
	{
		{ dump_RDD_MIRRORING_TRUNCATE_ENTRY, set_RDD_MIRRORING_TRUNCATE_ENTRY, 0x2702 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_ACTION_VEC_5 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2704 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_WAN_0_BB_DESTINATION_TABLE_5 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2706 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_SCRATCHPAD_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2708 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_QUEUE_DYNAMIC_MNG_TABLE_5 =
{
	12,
	{
		{ dump_RDD_QUEUE_DYNAMIC_MNG_ENTRY, set_RDD_QUEUE_DYNAMIC_MNG_ENTRY, 0x27d0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_BBH_TX_WAN_0_FIFO_BYTES_USED_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x27dc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REPORTING_STACK_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x27e0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_RATE_LIMITER_PARAMS_DESCRIPTOR_TABLE_5 =
{
	8,
	{
		{ dump_RDD_RATE_LIMITER_PARAMS_DESCRIPTOR, set_RDD_RATE_LIMITER_PARAMS_DESCRIPTOR, 0x2800 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_SCHEDULER_POOL_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2c20 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BBH_TX_EPON_WAKE_UP_DATA_TABLE_5 =
{
	8,
	{
		{ dump_RDD_BBH_TX_WAKE_UP_DATA_ENTRY, set_RDD_BBH_TX_WAKE_UP_DATA_ENTRY, 0x2d58 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_FW_FLUSH_TABLE_5 =
{
	28,
	{
		{ dump_RDD_FW_FLUSH_ENTRY, set_RDD_FW_FLUSH_ENTRY, 0x2d60 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT QEMU_SYNC_MEM_5 =
{
	1,
	{
		{ dump_RDD_QEMU_DATA, set_RDD_QEMU_DATA, 0x2d7c },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT CORE_ID_TABLE_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2d7d },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RX_MIRRORING_CONFIGURATION_5 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x2d7e },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GENERAL_TIMER_STACK_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2d80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BBH_TX_EGRESS_REPORT_COUNTER_TABLE_5 =
{
	8,
	{
		{ dump_RDD_BBH_TX_EGRESS_COUNTER_ENTRY, set_RDD_BBH_TX_EGRESS_COUNTER_ENTRY, 0x2dc8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_TABLE_5 =
{
	16,
	{
		{ dump_RDD_DEBUG_PRINT_INFO, set_RDD_DEBUG_PRINT_INFO, 0x2dd0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_PI2_PROBABILITY_CALC_DESCRIPTOR_5 =
{
	20,
	{
		{ dump_RDD_PI2_PROBABILITY_CALC_DESCRIPTOR, set_RDD_PI2_PROBABILITY_CALC_DESCRIPTOR, 0x2de0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_MIRRORING_CONFIGURATION_5 =
{
	2,
	{
		{ dump_RDD_MIRRORING_DESCRIPTOR, set_RDD_MIRRORING_DESCRIPTOR, 0x2df4 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_VPORT_TO_RL_OVERHEAD_TABLE_5 =
{
	1,
	{
		{ dump_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, set_RDD_VPORT_TO_RL_OVERHEAD_ENTRY, 0x2df6 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PRINTR_CNTR_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2df7 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT MAC_TYPE_5 =
{
	2,
	{
		{ dump_RDD_MAC_TYPE_ENTRY, set_RDD_MAC_TYPE_ENTRY, 0x2df8 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_FIRST_QUEUE_MAPPING_5 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2dfa },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BBH_TX_US_WAN_0_FIFO_BYTES_THRESHOLD_5 =
{
	2,
	{
		{ dump_RDD_BYTES_2, set_RDD_BYTES_2, 0x2dfc },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT TX_EXCEPTION_5 =
{
	1,
	{
		{ dump_RDD_TX_EXCEPTION_ENTRY, set_RDD_TX_EXCEPTION_ENTRY, 0x2dfe },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT DEBUG_PRINT_CORE_LOCK_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2dff },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_AQM_QUEUE_TIMER_TABLE_5 =
{
	1,
	{
		{ dump_RDD_AQM_QUEUE_TIMER_DESCRIPTOR, set_RDD_AQM_QUEUE_TIMER_DESCRIPTOR, 0x2e00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BBH_TX_INGRESS_COUNTER_TABLE_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2e84 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT SRAM_DUMMY_STORE_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2e85 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT WAN_0_BBH_TX_FIFO_SIZE_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2e86 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT XGPON_REPORT_ZERO_SENT_TABLE_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2e88 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_STASH_BIT_VECTOR_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2ea0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_ENABLED_QUEUES_TABLE_5 =
{
	34,
	{
		{ dump_RDD_ENABLED_QUEUES_ENTRY, set_RDD_ENABLED_QUEUES_ENTRY, 0x2ec0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REPORTING_COUNTER_TABLE_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x2f00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FPM_GLOBAL_CFG_5 =
{
	28,
	{
		{ dump_RDD_FPM_GLOBAL_CFG, set_RDD_FPM_GLOBAL_CFG, 0x2fa0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_WAN_0_BBH_TX_EGRESS_COUNTER_TABLE_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x2fc0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_AQM_QUEUE_TABLE_5 =
{
	4,
	{
		{ dump_RDD_AQM_QUEUE_DESCRIPTOR, set_RDD_AQM_QUEUE_DESCRIPTOR, 0x3000 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REGISTERS_BUFFER_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3210 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_CPU_TX_ABS_COUNTERS_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3290 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT GHOST_REPORTING_QUEUE_STATUS_BIT_VECTOR_TABLE_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3320 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BBH_TX_EPON_EGRESS_COUNTER_TABLE_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3340 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT QUEUE_TO_REPORT_BIT_VECTOR_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x3360 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT PON_TM_DCL_DATA_BASE_5 =
{
	32,
	{
		{ dump_RDD_DCL_DATA, set_RDD_DCL_DATA, 0x3380 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT FW_ERROR_VECTOR_TABLE_5 =
{
	4,
	{
		{ dump_RDD_BYTES_4, set_RDD_BYTES_4, 0x33a0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT UPDATE_FIFO_TABLE_5 =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x33c0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT REPORTING_QUEUE_DESCRIPTOR_TABLE_5 =
{
	4,
	{
		{ dump_RDD_REPORTING_QUEUE_DESCRIPTOR, set_RDD_REPORTING_QUEUE_DESCRIPTOR, 0x3400 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_TX_QUEUE_DROP_TABLE_5 =
{
	8,
	{
		{ dump_RDD_PACKETS_AND_BYTES, set_RDD_PACKETS_AND_BYTES, 0x3608 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT EPON_UPDATE_FIFO_TABLE_5 =
{
	4,
	{
		{ dump_RDD_UPDATE_FIFO_ENTRY, set_RDD_UPDATE_FIFO_ENTRY, 0x3a40 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT BBH_TX_EPON_INGRESS_COUNTER_TABLE_5 =
{
	1,
	{
		{ dump_RDD_BYTE_1, set_RDD_BYTE_1, 0x3a80 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_TX_OCTETS_COUNTERS_TABLE_5 =
{
	8,
	{
		{ dump_RDD_PACKETS_AND_BYTES, set_RDD_PACKETS_AND_BYTES, 0x3aa0 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT US_TM_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_TABLE_5 =
{
	40,
	{
		{ dump_RDD_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_ENTRY, set_RDD_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_ENTRY, 0x3b00 },
		{ 0, 0 },
	}
};
#endif
#if defined BCM6855
static DUMP_RUNNERREG_STRUCT RUNNER_PROFILING_TRACE_BUFFER_5 =
{
	4,
	{
		{ dump_RDD_TRACE_EVENT, set_RDD_TRACE_EVENT, 0x3c00 },
		{ 0, 0 },
	}
};
#endif

TABLE_STRUCT RUNNER_TABLES[NUMBER_OF_TABLES] =
{
#if defined BCM6855
	{ "DHD_COMPLETE_COMMON_RADIO_DATA", 1, CORE_0_INDEX, &DHD_COMPLETE_COMMON_RADIO_DATA, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_TO_METER_TABLE", 1, CORE_0_INDEX, &CPU_REASON_TO_METER_TABLE, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RXQ_SCRATCH_TABLE", 1, CORE_0_INDEX, &CPU_RXQ_SCRATCH_TABLE, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_FLOW_TABLE", 1, CORE_0_INDEX, &TX_FLOW_TABLE, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_INT_INTERRUPT_SCRATCH", 1, CORE_0_INDEX, &CPU_INT_INTERRUPT_SCRATCH, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR", 1, CORE_0_INDEX, &CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_FEED_RING_RSV_TABLE", 1, CORE_0_INDEX, &CPU_FEED_RING_RSV_TABLE, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_SCRATCHPAD", 1, CORE_0_INDEX, &CPU_RX_SCRATCHPAD, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_PROFILING_TRACE_BUFFER", 1, CORE_0_INDEX, &RUNNER_PROFILING_TRACE_BUFFER, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_FLOW_TABLE", 1, CORE_0_INDEX, &RX_FLOW_TABLE, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_INTERRUPT_ID_DDR_ADDR", 1, CORE_0_INDEX, &CPU_RX_INTERRUPT_ID_DDR_ADDR, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_AUX_INT_SCRATCHPAD", 1, CORE_0_INDEX, &CPU_RX_AUX_INT_SCRATCHPAD, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "IPV6_HOST_ADDRESS_CRC_TABLE", 1, CORE_0_INDEX, &IPV6_HOST_ADDRESS_CRC_TABLE, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING0_STACK", 1, CORE_0_INDEX, &PROCESSING0_STACK, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_LOCAL_SCRATCH", 1, CORE_0_INDEX, &CPU_RX_LOCAL_SCRATCH, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_FEED_RING_CACHE_TABLE", 1, CORE_0_INDEX, &CPU_FEED_RING_CACHE_TABLE, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING1_STACK", 1, CORE_0_INDEX, &PROCESSING1_STACK, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_INTERRUPT_COALESCING_TABLE", 1, CORE_0_INDEX, &CPU_RECYCLE_INTERRUPT_COALESCING_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_COPY_STACK", 1, CORE_0_INDEX, &CPU_RX_COPY_STACK, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING_8_TASKS_PACKET_BUFFER", 1, CORE_0_INDEX, &PROCESSING_8_TASKS_PACKET_BUFFER, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING2_STACK", 1, CORE_0_INDEX, &PROCESSING2_STACK, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_FEED_RING_DESCRIPTOR_TABLE", 1, CORE_0_INDEX, &CPU_FEED_RING_DESCRIPTOR_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER", 1, CORE_0_INDEX, &GENERAL_TIMER, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING3_STACK", 1, CORE_0_INDEX, &PROCESSING3_STACK, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_GEN_PARAM", 1, CORE_0_INDEX, &SPDTEST_GEN_PARAM, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_RX_COMPLETE_0_STACK", 1, CORE_0_INDEX, &DHD_RX_COMPLETE_0_STACK, 112, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_L2_REASON_TABLE", 1, CORE_0_INDEX, &INGRESS_FILTER_L2_REASON_TABLE, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING4_STACK", 1, CORE_0_INDEX, &PROCESSING4_STACK, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_COPY_DISPATCHER_CREDIT_TABLE", 1, CORE_0_INDEX, &CPU_RX_COPY_DISPATCHER_CREDIT_TABLE, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RXQ_BUF_GLOBAL_CFG_TABLE", 1, CORE_0_INDEX, &CPU_RXQ_BUF_GLOBAL_CFG_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_RX_COMPLETE_1_STACK", 1, CORE_0_INDEX, &DHD_RX_COMPLETE_1_STACK, 112, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_QUEUE_DYNAMIC_MNG_TABLE", 1, CORE_0_INDEX, &GENERAL_QUEUE_DYNAMIC_MNG_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "MUTEX_TABLE", 1, CORE_0_INDEX, &MUTEX_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING5_STACK", 1, CORE_0_INDEX, &PROCESSING5_STACK, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_FPM_THRESHOLDS", 1, CORE_0_INDEX, &DHD_FPM_THRESHOLDS, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_HOST_CNT_DISABLE_TABLE", 1, CORE_0_INDEX, &BUFMNG_HOST_CNT_DISABLE_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_RX_COMPLETE_FLOW_RING_BUFFER", 1, CORE_0_INDEX, &DHD_RX_COMPLETE_FLOW_RING_BUFFER, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "IPV4_HOST_ADDRESS_TABLE", 1, CORE_0_INDEX, &IPV4_HOST_ADDRESS_TABLE, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING6_STACK", 1, CORE_0_INDEX, &PROCESSING6_STACK, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_DOORBELL_TX_COMPLETE_VALUE", 1, CORE_0_INDEX, &DHD_DOORBELL_TX_COMPLETE_VALUE, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_BAD_IPV4_HDR_CSUM_PACKETS", 1, CORE_0_INDEX, &CSO_BAD_IPV4_HDR_CSUM_PACKETS, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_RX_POST_FLOW_RING_BUFFER", 1, CORE_0_INDEX, &DHD_RX_POST_FLOW_RING_BUFFER, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_GLOBAL_REGISTERS_INIT", 1, CORE_0_INDEX, &RUNNER_GLOBAL_REGISTERS_INIT, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING7_STACK", 1, CORE_0_INDEX, &PROCESSING7_STACK, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_DOORBELL_RX_COMPLETE_VALUE", 1, CORE_0_INDEX, &DHD_DOORBELL_RX_COMPLETE_VALUE, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "RNR_WR_TEST_FROM", 1, CORE_0_INDEX, &RNR_WR_TEST_FROM, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_TABLE", 1, CORE_0_INDEX, &VPORT_CFG_TABLE, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_DOORBELL_RX_POST_VALUE", 1, CORE_0_INDEX, &DHD_DOORBELL_RX_POST_VALUE, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "RNR_WR_TEST_TO", 1, CORE_0_INDEX, &RNR_WR_TEST_TO, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_POOL_NUMBER_MAPPING_TABLE", 1, CORE_0_INDEX, &FPM_POOL_NUMBER_MAPPING_TABLE, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_SRAM_PD_FIFO", 1, CORE_0_INDEX, &CPU_RECYCLE_SRAM_PD_FIFO, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RING_INTERRUPT_COUNTER_TABLE", 1, CORE_0_INDEX, &CPU_RING_INTERRUPT_COUNTER_TABLE, 24, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_COMPLETE_0_STACK", 1, CORE_0_INDEX, &DHD_TX_COMPLETE_0_STACK, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_COPY_PD_FIFO_TABLE", 1, CORE_0_INDEX, &CPU_RX_COPY_PD_FIFO_TABLE, 12, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_COMPLETE_1_STACK", 1, CORE_0_INDEX, &DHD_TX_COMPLETE_1_STACK, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_STACK", 1, CORE_0_INDEX, &CPU_RX_STACK, 176, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_CPU_INT_ID", 1, CORE_0_INDEX, &DHD_CPU_INT_ID, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_INTERRUPT_SCRATCH", 1, CORE_0_INDEX, &CPU_RX_INTERRUPT_SCRATCH, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_AND_VPORT_TO_METER_TABLE", 1, CORE_0_INDEX, &CPU_REASON_AND_VPORT_TO_METER_TABLE, 48, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDSVC_WLAN_GEN_PARAMS_TABLE", 1, CORE_0_INDEX, &SPDSVC_WLAN_GEN_PARAMS_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DOS_DROP_REASONS_CFG", 1, CORE_0_INDEX, &DOS_DROP_REASONS_CFG, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TASK_IDX", 1, CORE_0_INDEX, &TASK_IDX, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RING_DESCRIPTORS_TABLE", 1, CORE_0_INDEX, &CPU_RING_DESCRIPTORS_TABLE, 24, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER_STACK", 1, CORE_0_INDEX, &GENERAL_TIMER_STACK, 72, 1, 1 },
#endif
#if defined BCM6855
	{ "SYSTEM_CONFIGURATION", 1, CORE_0_INDEX, &SYSTEM_CONFIGURATION, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_RING_DESCRIPTOR_TABLE", 1, CORE_0_INDEX, &CPU_RECYCLE_RING_DESCRIPTOR_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_STATUS_TABLE", 1, CORE_0_INDEX, &BUFMNG_STATUS_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_CONTEXT_TABLE", 1, CORE_0_INDEX, &CSO_CONTEXT_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_STACK", 1, CORE_0_INDEX, &CPU_RECYCLE_STACK, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "TR471_SPDSVC_RX_PKT_ID_TABLE", 1, CORE_0_INDEX, &TR471_SPDSVC_RX_PKT_ID_TABLE, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_RING_INDEX_DDR_ADDR_TABLE", 1, CORE_0_INDEX, &CPU_RECYCLE_RING_INDEX_DDR_ADDR_TABLE, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "POLICER_PARAMS_TABLE", 1, CORE_0_INDEX, &POLICER_PARAMS_TABLE, 80, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_HW_CFG", 1, CORE_0_INDEX, &DHD_HW_CFG, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER_ACTION_VEC", 1, CORE_0_INDEX, &GENERAL_TIMER_ACTION_VEC, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "MCAST_MAX_REPLICATION_FLAG_TABLE", 1, CORE_0_INDEX, &MCAST_MAX_REPLICATION_FLAG_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR", 1, CORE_0_INDEX, &DHD_CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_COMPLETE_FLOW_RING_BUFFER", 1, CORE_0_INDEX, &DHD_TX_COMPLETE_FLOW_RING_BUFFER, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_INTERRUPT_COALESCING_TABLE", 1, CORE_0_INDEX, &CPU_INTERRUPT_COALESCING_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_PROFILE_TABLE", 1, CORE_0_INDEX, &INGRESS_FILTER_PROFILE_TABLE, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_SCRATCHPAD", 1, CORE_0_INDEX, &DEBUG_SCRATCHPAD, 50, 1, 1 },
#endif
#if defined BCM6855
	{ "REGISTERS_BUFFER", 1, CORE_0_INDEX, &REGISTERS_BUFFER, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_RX_POST_RING_SIZE", 1, CORE_0_INDEX, &DHD_RX_POST_RING_SIZE, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "AQM_NUM_QUEUES", 1, CORE_0_INDEX, &AQM_NUM_QUEUES, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_INTERRUPT_SCRATCH", 1, CORE_0_INDEX, &CPU_RECYCLE_INTERRUPT_SCRATCH, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_RX_COMPLETE_RING_SIZE", 1, CORE_0_INDEX, &DHD_RX_COMPLETE_RING_SIZE, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_NUM_OF_RX_FLOWS", 1, CORE_0_INDEX, &SPDTEST_NUM_OF_RX_FLOWS, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_WAN_FLOW_TABLE", 1, CORE_0_INDEX, &LOOPBACK_WAN_FLOW_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_GLOBAL_CFG", 1, CORE_0_INDEX, &FPM_GLOBAL_CFG, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_CONFIGURATION", 1, CORE_0_INDEX, &RX_MIRRORING_CONFIGURATION, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_MIRRORING_CONFIGURATION", 1, CORE_0_INDEX, &TX_MIRRORING_CONFIGURATION, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_CPU_RECYCLE_RING_DESCRIPTOR_TABLE", 1, CORE_0_INDEX, &DHD_CPU_RECYCLE_RING_DESCRIPTOR_TABLE, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_TABLE", 1, CORE_0_INDEX, &DEBUG_PRINT_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_RX_COMPLETE_DISPATCHER_CREDIT_TABLE", 1, CORE_0_INDEX, &DHD_RX_COMPLETE_DISPATCHER_CREDIT_TABLE, 12, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_GENERIC_FIELDS", 1, CORE_0_INDEX, &TCAM_GENERIC_FIELDS, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_COMPLETE_DISPATCHER_CREDIT_TABLE", 1, CORE_0_INDEX, &DHD_TX_COMPLETE_DISPATCHER_CREDIT_TABLE, 12, 1, 1 },
#endif
#if defined BCM6855
	{ "TC_TO_CPU_RXQ", 1, CORE_0_INDEX, &TC_TO_CPU_RXQ, 80, 1, 1 },
#endif
#if defined BCM6855
	{ "EXC_TC_TO_CPU_RXQ", 1, CORE_0_INDEX, &EXC_TC_TO_CPU_RXQ, 80, 1, 1 },
#endif
#if defined BCM6855
	{ "GDX_PARAMS_TABLE", 1, CORE_0_INDEX, &GDX_PARAMS_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CORE_ID_TABLE", 1, CORE_0_INDEX, &CORE_ID_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PRINTR_CNTR", 1, CORE_0_INDEX, &PRINTR_CNTR, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_DISABLE", 1, CORE_0_INDEX, &CSO_DISABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RNR_WR_TEST_START", 1, CORE_0_INDEX, &RNR_WR_TEST_START, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_COMPLETE_RING_SIZE", 1, CORE_0_INDEX, &DHD_TX_COMPLETE_RING_SIZE, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_FEED_RING_CACHE_OFFSET", 1, CORE_0_INDEX, &CPU_FEED_RING_CACHE_OFFSET, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REDIRECT_MODE", 1, CORE_0_INDEX, &CPU_REDIRECT_MODE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_RING_INTERRUPT_COUNTER_TABLE", 1, CORE_0_INDEX, &CPU_RECYCLE_RING_INTERRUPT_COUNTER_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RNR_WR_TEST_ADDR", 1, CORE_0_INDEX, &RNR_WR_TEST_ADDR, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_FEED_RING_INDEX_DDR_ADDR_TABLE", 1, CORE_0_INDEX, &CPU_FEED_RING_INDEX_DDR_ADDR_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_TABLE", 1, CORE_0_INDEX, &RX_MIRRORING_TABLE, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_DDR_CTX_TABLE_ADDRESS", 1, CORE_0_INDEX, &IPTV_DDR_CTX_TABLE_ADDRESS, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_SHADOW_RD_IDX", 1, CORE_0_INDEX, &CPU_RECYCLE_SHADOW_RD_IDX, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_CORE_LOCK", 1, CORE_0_INDEX, &DEBUG_PRINT_CORE_LOCK, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_CLASSIFICATION_CFG_TABLE", 1, CORE_0_INDEX, &IPTV_CLASSIFICATION_CFG_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SRAM_DUMMY_STORE", 1, CORE_0_INDEX, &SRAM_DUMMY_STORE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_SHADOW_WR_IDX", 1, CORE_0_INDEX, &CPU_RECYCLE_SHADOW_WR_IDX, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "HOST_TX_TRUNCATE_MIRRORING_TABLE", 1, CORE_0_INDEX, &HOST_TX_TRUNCATE_MIRRORING_TABLE, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_TABLE_CFG_TABLE", 1, CORE_0_INDEX, &TCAM_TABLE_CFG_TABLE, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_NEXT_PTR_TABLE", 1, CORE_0_INDEX, &CPU_RECYCLE_NEXT_PTR_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_QUEUE_TABLE", 1, CORE_0_INDEX, &LOOPBACK_QUEUE_TABLE, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_TELEMETRY_BUFFER_LOCATION", 1, CORE_0_INDEX, &CPU_RX_TELEMETRY_BUFFER_LOCATION, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_EX_TABLE", 1, CORE_0_INDEX, &VPORT_CFG_EX_TABLE, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_DESCRIPTOR_TABLE", 1, CORE_0_INDEX, &BUFMNG_DESCRIPTOR_TABLE, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_TO_TC", 1, CORE_0_INDEX, &CPU_REASON_TO_TC, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RXQ_DATA_BUF_TYPE_TABLE", 1, CORE_0_INDEX, &CPU_RXQ_DATA_BUF_TYPE_TABLE, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "FW_ERROR_VECTOR_TABLE", 1, CORE_0_INDEX, &FW_ERROR_VECTOR_TABLE, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "UPDATE_FIFO_TABLE", 1, CORE_0_INDEX, &UPDATE_FIFO_TABLE, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "MULTICAST_KEY_MASK", 1, CORE_0_INDEX, &MULTICAST_KEY_MASK, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_METER_TO_POLICER_TABLE", 1, CORE_0_INDEX, &CPU_METER_TO_POLICER_TABLE, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_COPY_UPDATE_FIFO_TABLE", 1, CORE_0_INDEX, &CPU_RX_COPY_UPDATE_FIFO_TABLE, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "PD_FIFO_TABLE", 1, CORE_0_INDEX, &PD_FIFO_TABLE, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_FPM_REPLY", 1, CORE_0_INDEX, &DHD_FPM_REPLY, 24, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_RL_OVERHEAD_TABLE", 1, CORE_0_INDEX, &VPORT_TO_RL_OVERHEAD_TABLE, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_LOOKUP_PORT_MAPPING_TABLE", 1, CORE_0_INDEX, &VPORT_TO_LOOKUP_PORT_MAPPING_TABLE, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "BITS_CALC_MASKS_TABLE", 1, CORE_0_INDEX, &BITS_CALC_MASKS_TABLE, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_CPU_OBJ", 1, CORE_0_INDEX, &VPORT_TO_CPU_OBJ, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_STREAM_TABLE", 1, CORE_1_INDEX, &TCPSPDTEST_STREAM_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_GLOBAL_REGISTERS_INIT", 1, CORE_1_INDEX, &RUNNER_GLOBAL_REGISTERS_INIT_1, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_FLOW_TABLE", 1, CORE_1_INDEX, &RX_FLOW_TABLE_1, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_INTERRUPT_ID_DDR_ADDR", 1, CORE_1_INDEX, &CPU_RX_INTERRUPT_ID_DDR_ADDR_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_GEN_PARAM", 1, CORE_1_INDEX, &SPDTEST_GEN_PARAM_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_TO_METER_TABLE", 1, CORE_1_INDEX, &CPU_REASON_TO_METER_TABLE_1, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_TX_STREAM_TABLE", 1, CORE_1_INDEX, &PKTGEN_TX_STREAM_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_POOL_NUMBER_MAPPING_TABLE", 1, CORE_1_INDEX, &FPM_POOL_NUMBER_MAPPING_TABLE_1, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_UPLOAD_TIMER_STACK", 1, CORE_1_INDEX, &TCPSPDTEST_UPLOAD_TIMER_STACK_1, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_SCRATCHPAD", 1, CORE_1_INDEX, &TCPSPDTEST_SCRATCHPAD_1, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_FLOW_TABLE", 1, CORE_1_INDEX, &TX_FLOW_TABLE_1, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "MUTEX_TABLE", 1, CORE_1_INDEX, &MUTEX_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SYSTEM_CONFIGURATION", 1, CORE_1_INDEX, &SYSTEM_CONFIGURATION_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_STATUS_TABLE", 1, CORE_1_INDEX, &BUFMNG_STATUS_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_PROFILING_TRACE_BUFFER", 1, CORE_1_INDEX, &RUNNER_PROFILING_TRACE_BUFFER_1, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING0_STACK", 1, CORE_1_INDEX, &PROCESSING0_STACK_1, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_L2_REASON_TABLE", 1, CORE_1_INDEX, &INGRESS_FILTER_L2_REASON_TABLE_1, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDSVC_GEN_STACK", 1, CORE_1_INDEX, &SPDSVC_GEN_STACK_1, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING_8_TASKS_PACKET_BUFFER", 1, CORE_1_INDEX, &PROCESSING_8_TASKS_PACKET_BUFFER_1, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING1_STACK", 1, CORE_1_INDEX, &PROCESSING1_STACK_1, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDSVC_GEN_DISPATCHER_CREDIT_TABLE", 1, CORE_1_INDEX, &SPDSVC_GEN_DISPATCHER_CREDIT_TABLE_1, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_HOST_CNT_DISABLE_TABLE", 1, CORE_1_INDEX, &BUFMNG_HOST_CNT_DISABLE_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_DOWNLOAD_STACK", 1, CORE_1_INDEX, &TCPSPDTEST_DOWNLOAD_STACK_1, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING2_STACK", 1, CORE_1_INDEX, &PROCESSING2_STACK_1, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_DOWNLOAD_DISPATCHER_CREDIT_TABLE", 1, CORE_1_INDEX, &TCPSPDTEST_DOWNLOAD_DISPATCHER_CREDIT_TABLE_1, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_BAD_IPV4_HDR_CSUM_PACKETS", 1, CORE_1_INDEX, &CSO_BAD_IPV4_HDR_CSUM_PACKETS_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_UPLOAD_STACK", 1, CORE_1_INDEX, &TCPSPDTEST_UPLOAD_STACK_1, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING3_STACK", 1, CORE_1_INDEX, &PROCESSING3_STACK_1, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_UPLOAD_DISPATCHER_CREDIT_TABLE", 1, CORE_1_INDEX, &TCPSPDTEST_UPLOAD_DISPATCHER_CREDIT_TABLE_1, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "TASK_IDX", 1, CORE_1_INDEX, &TASK_IDX_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_TABLE", 1, CORE_1_INDEX, &VPORT_CFG_TABLE_1, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "COMMON_REPROCESSING_DISPATCHER_CREDIT_TABLE", 1, CORE_1_INDEX, &COMMON_REPROCESSING_DISPATCHER_CREDIT_TABLE_1, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "DOS_DROP_REASONS_CFG", 1, CORE_1_INDEX, &DOS_DROP_REASONS_CFG_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDSVC_TCPSPDTEST_COMMON_TABLE", 1, CORE_1_INDEX, &SPDSVC_TCPSPDTEST_COMMON_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_ENGINE_GLOBAL_TABLE", 1, CORE_1_INDEX, &TCPSPDTEST_ENGINE_GLOBAL_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "MCAST_MAX_REPLICATION_FLAG_TABLE", 1, CORE_1_INDEX, &MCAST_MAX_REPLICATION_FLAG_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "AQM_NUM_QUEUES", 1, CORE_1_INDEX, &AQM_NUM_QUEUES_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_ABS_RECYCLE_COUNTERS", 1, CORE_1_INDEX, &TX_ABS_RECYCLE_COUNTERS_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING4_STACK", 1, CORE_1_INDEX, &PROCESSING4_STACK_1, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_UPLOAD_TIMER_DISPATCHER_CREDIT_TABLE", 1, CORE_1_INDEX, &TCPSPDTEST_UPLOAD_TIMER_DISPATCHER_CREDIT_TABLE_1, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_NUM_OF_RX_FLOWS", 1, CORE_1_INDEX, &SPDTEST_NUM_OF_RX_FLOWS_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_WAN_FLOW_TABLE", 1, CORE_1_INDEX, &LOOPBACK_WAN_FLOW_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_CONFIGURATION", 1, CORE_1_INDEX, &RX_MIRRORING_CONFIGURATION_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDSVC_ANALYZER_PD_FIFO_TABLE", 1, CORE_1_INDEX, &SPDSVC_ANALYZER_PD_FIFO_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "COMMON_REPROCESSING_STACK", 1, CORE_1_INDEX, &COMMON_REPROCESSING_STACK_1, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING5_STACK", 1, CORE_1_INDEX, &PROCESSING5_STACK_1, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_QUEUE_DYNAMIC_MNG_TABLE", 1, CORE_1_INDEX, &GENERAL_QUEUE_DYNAMIC_MNG_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_MIRRORING_CONFIGURATION", 1, CORE_1_INDEX, &TX_MIRRORING_CONFIGURATION_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CORE_ID_TABLE", 1, CORE_1_INDEX, &CORE_ID_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PRINTR_CNTR", 1, CORE_1_INDEX, &PRINTR_CNTR_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_SBPM_HDR_BNS", 1, CORE_1_INDEX, &PKTGEN_SBPM_HDR_BNS_1, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDSVC_GEN_PARAMS_TABLE", 1, CORE_1_INDEX, &SPDSVC_GEN_PARAMS_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_DISABLE", 1, CORE_1_INDEX, &CSO_DISABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REDIRECT_MODE", 1, CORE_1_INDEX, &CPU_REDIRECT_MODE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_CORE_LOCK", 1, CORE_1_INDEX, &DEBUG_PRINT_CORE_LOCK_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_CLASSIFICATION_CFG_TABLE", 1, CORE_1_INDEX, &IPTV_CLASSIFICATION_CFG_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING6_STACK", 1, CORE_1_INDEX, &PROCESSING6_STACK_1, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "REGISTERS_BUFFER", 1, CORE_1_INDEX, &REGISTERS_BUFFER_1, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_FPM_THRESHOLDS", 1, CORE_1_INDEX, &DHD_FPM_THRESHOLDS_1, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "SRAM_DUMMY_STORE", 1, CORE_1_INDEX, &SRAM_DUMMY_STORE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING7_STACK", 1, CORE_1_INDEX, &PROCESSING7_STACK_1, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "UDPSPDT_SCRATCH_TABLE", 1, CORE_1_INDEX, &UDPSPDT_SCRATCH_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_CURR_SBPM_HDR_PTR", 1, CORE_1_INDEX, &PKTGEN_CURR_SBPM_HDR_PTR_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "COMMON_REPROCESSING_PD_FIFO_TABLE", 1, CORE_1_INDEX, &COMMON_REPROCESSING_PD_FIFO_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_AND_VPORT_TO_METER_TABLE", 1, CORE_1_INDEX, &CPU_REASON_AND_VPORT_TO_METER_TABLE_1, 48, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_SBPM_EXTS", 1, CORE_1_INDEX, &PKTGEN_SBPM_EXTS_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "UDPSPDT_STREAM_RX_STAT_TABLE", 1, CORE_1_INDEX, &UDPSPDT_STREAM_RX_STAT_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "TR471_SPDSVC_RX_PKT_ID_TABLE", 1, CORE_1_INDEX, &TR471_SPDSVC_RX_PKT_ID_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_BBMSG_REPLY_SCRATCH", 1, CORE_1_INDEX, &PKTGEN_BBMSG_REPLY_SCRATCH_1, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_NUM_OF_AVAIL_SBPM_HDRS", 1, CORE_1_INDEX, &PKTGEN_NUM_OF_AVAIL_SBPM_HDRS_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDSVC_ANALYZER_STACK", 1, CORE_1_INDEX, &SPDSVC_ANALYZER_STACK_1, 176, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_TX_STREAM_SCRATCH_TABLE", 1, CORE_1_INDEX, &PKTGEN_TX_STREAM_SCRATCH_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_SBPM_END_PTR", 1, CORE_1_INDEX, &PKTGEN_SBPM_END_PTR_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_TABLE", 1, CORE_1_INDEX, &RX_MIRRORING_TABLE_1, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_DDR_CTX_TABLE_ADDRESS", 1, CORE_1_INDEX, &IPTV_DDR_CTX_TABLE_ADDRESS_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_TABLE", 1, CORE_1_INDEX, &DEBUG_PRINT_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "UDPSPDT_STREAM_TX_STAT_TABLE", 1, CORE_1_INDEX, &UDPSPDT_STREAM_TX_STAT_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_HW_CFG", 1, CORE_1_INDEX, &DHD_HW_CFG_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_TABLE_CFG_TABLE", 1, CORE_1_INDEX, &TCAM_TABLE_CFG_TABLE_1, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "HOST_TX_TRUNCATE_MIRRORING_TABLE", 1, CORE_1_INDEX, &HOST_TX_TRUNCATE_MIRRORING_TABLE_1, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_GENERIC_FIELDS", 1, CORE_1_INDEX, &TCAM_GENERIC_FIELDS_1, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "POLICER_PARAMS_TABLE", 1, CORE_1_INDEX, &POLICER_PARAMS_TABLE_1, 80, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_GLOBAL_CFG", 1, CORE_1_INDEX, &FPM_GLOBAL_CFG_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_QUEUE_TABLE", 1, CORE_1_INDEX, &LOOPBACK_QUEUE_TABLE_1, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "GDX_PARAMS_TABLE", 1, CORE_1_INDEX, &GDX_PARAMS_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_PROFILE_TABLE", 1, CORE_1_INDEX, &INGRESS_FILTER_PROFILE_TABLE_1, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_SCRATCHPAD", 1, CORE_1_INDEX, &DEBUG_SCRATCHPAD_1, 50, 1, 1 },
#endif
#if defined BCM6855
	{ "FW_ERROR_VECTOR_TABLE", 1, CORE_1_INDEX, &FW_ERROR_VECTOR_TABLE_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_DOWNLOAD_PD_FIFO_TABLE", 1, CORE_1_INDEX, &TCPSPDTEST_DOWNLOAD_PD_FIFO_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_EX_TABLE", 1, CORE_1_INDEX, &VPORT_CFG_EX_TABLE_1, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "UDPSPDT_TX_PARAMS_TABLE", 1, CORE_1_INDEX, &UDPSPDT_TX_PARAMS_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "MULTICAST_KEY_MASK", 1, CORE_1_INDEX, &MULTICAST_KEY_MASK_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_UPLOAD_PD_FIFO_TABLE", 1, CORE_1_INDEX, &TCPSPDTEST_UPLOAD_PD_FIFO_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_DESCRIPTOR_TABLE", 1, CORE_1_INDEX, &BUFMNG_DESCRIPTOR_TABLE_1, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_METER_TO_POLICER_TABLE", 1, CORE_1_INDEX, &CPU_METER_TO_POLICER_TABLE_1, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_SESSION_DATA", 1, CORE_1_INDEX, &PKTGEN_SESSION_DATA_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "COMMON_REPROCESSING_UPDATE_FIFO_TABLE", 1, CORE_1_INDEX, &COMMON_REPROCESSING_UPDATE_FIFO_TABLE_1, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDSVC_ANALYZER_UPDATE_FIFO_TABLE", 1, CORE_1_INDEX, &SPDSVC_ANALYZER_UPDATE_FIFO_TABLE_1, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_DOWNLOAD_UPDATE_FIFO_TABLE", 1, CORE_1_INDEX, &TCPSPDTEST_DOWNLOAD_UPDATE_FIFO_TABLE_1, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "TCPSPDTEST_UPLOAD_UPDATE_FIFO_TABLE", 1, CORE_1_INDEX, &TCPSPDTEST_UPLOAD_UPDATE_FIFO_TABLE_1, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "PKTGEN_FPM_UG_MGMT", 1, CORE_1_INDEX, &PKTGEN_FPM_UG_MGMT_1, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_RL_OVERHEAD_TABLE", 1, CORE_1_INDEX, &VPORT_TO_RL_OVERHEAD_TABLE_1, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_LOOKUP_PORT_MAPPING_TABLE", 1, CORE_1_INDEX, &VPORT_TO_LOOKUP_PORT_MAPPING_TABLE_1, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "BITS_CALC_MASKS_TABLE", 1, CORE_1_INDEX, &BITS_CALC_MASKS_TABLE_1, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_PD_FIFO_TABLE", 1, CORE_2_INDEX, &SQ_TM_PD_FIFO_TABLE_2, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_TX_SCRATCHPAD", 1, CORE_2_INDEX, &CPU_TX_SCRATCHPAD_2, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_PROFILING_TRACE_BUFFER", 1, CORE_2_INDEX, &RUNNER_PROFILING_TRACE_BUFFER_2, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_FLOW_TABLE", 1, CORE_2_INDEX, &RX_FLOW_TABLE_2, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "SERVICE_QUEUES_SCRATCHPAD", 1, CORE_2_INDEX, &SERVICE_QUEUES_SCRATCHPAD_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_RATE_LIMITER_BUDGET_VALID", 1, CORE_2_INDEX, &SQ_TM_RATE_LIMITER_BUDGET_VALID_2, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_TO_METER_TABLE", 1, CORE_2_INDEX, &CPU_REASON_TO_METER_TABLE_2, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING0_STACK", 1, CORE_2_INDEX, &PROCESSING0_STACK_2, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_INTERRUPT_COALESCING_TABLE", 1, CORE_2_INDEX, &CPU_RECYCLE_INTERRUPT_COALESCING_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_RATE_LIMITER_PROFILE_TABLE", 1, CORE_2_INDEX, &SQ_TM_RATE_LIMITER_PROFILE_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING1_STACK", 1, CORE_2_INDEX, &PROCESSING1_STACK_2, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_GEN_PARAM", 1, CORE_2_INDEX, &SPDTEST_GEN_PARAM_2, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "SERVICE_QUEUES_STACK", 1, CORE_2_INDEX, &SERVICE_QUEUES_STACK_2, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING_8_TASKS_PACKET_BUFFER", 1, CORE_2_INDEX, &PROCESSING_8_TASKS_PACKET_BUFFER_2, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING2_STACK", 1, CORE_2_INDEX, &PROCESSING2_STACK_2, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_L2_REASON_TABLE", 1, CORE_2_INDEX, &INGRESS_FILTER_L2_REASON_TABLE_2, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_DCL_IMG", 1, CORE_2_INDEX, &SQ_TM_DCL_IMG_2, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING3_STACK", 1, CORE_2_INDEX, &PROCESSING3_STACK_2, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFFER_ALLOC_REPLY", 1, CORE_2_INDEX, &BUFFER_ALLOC_REPLY_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER", 1, CORE_2_INDEX, &GENERAL_TIMER_2, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING4_STACK", 1, CORE_2_INDEX, &PROCESSING4_STACK_2, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_SECONDARY_SCHEDULER_TABLE", 1, CORE_2_INDEX, &SQ_TM_SECONDARY_SCHEDULER_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "AQM_SQ_BITMAP", 1, CORE_2_INDEX, &AQM_SQ_BITMAP_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SG_DESC_TABLE", 1, CORE_2_INDEX, &SG_DESC_TABLE_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_RATE_LIMITER_PROFILE_RESIDUE_TABLE", 1, CORE_2_INDEX, &SQ_TM_RATE_LIMITER_PROFILE_RESIDUE_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING5_STACK", 1, CORE_2_INDEX, &PROCESSING5_STACK_2, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_DISPATCHER_CREDIT_TABLE", 1, CORE_2_INDEX, &SQ_TM_DISPATCHER_CREDIT_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_INT_INTERRUPT_SCRATCH", 1, CORE_2_INDEX, &CPU_INT_INTERRUPT_SCRATCH_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_TABLE", 1, CORE_2_INDEX, &VPORT_CFG_TABLE_2, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "SERVICE_QUEUES_AQM_TIMER_DISPATCHER_CREDIT_TABLE", 1, CORE_2_INDEX, &SERVICE_QUEUES_AQM_TIMER_DISPATCHER_CREDIT_TABLE_2, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "DDR_LATENCY_DBG_USEC", 1, CORE_2_INDEX, &DDR_LATENCY_DBG_USEC_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_GLOBAL_REGISTERS_INIT", 1, CORE_2_INDEX, &RUNNER_GLOBAL_REGISTERS_INIT_2, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING6_STACK", 1, CORE_2_INDEX, &PROCESSING6_STACK_2, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_TX_EGRESS_DISPATCHER_CREDIT_TABLE", 1, CORE_2_INDEX, &CPU_TX_EGRESS_DISPATCHER_CREDIT_TABLE_2, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "DDR_LATENCY_DBG_USEC_MAX", 1, CORE_2_INDEX, &DDR_LATENCY_DBG_USEC_MAX_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER_STACK", 1, CORE_2_INDEX, &GENERAL_TIMER_STACK_2, 72, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR", 1, CORE_2_INDEX, &CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_TX_INGRESS_DISPATCHER_CREDIT_TABLE", 1, CORE_2_INDEX, &CPU_TX_INGRESS_DISPATCHER_CREDIT_TABLE_2, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "MUTEX_TABLE", 1, CORE_2_INDEX, &MUTEX_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_POOL_NUMBER_MAPPING_TABLE", 1, CORE_2_INDEX, &FPM_POOL_NUMBER_MAPPING_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING7_STACK", 1, CORE_2_INDEX, &PROCESSING7_STACK_2, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_AQM_QUEUE_TABLE", 1, CORE_2_INDEX, &SQ_TM_AQM_QUEUE_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_QUEUE_DYNAMIC_MNG_TABLE", 1, CORE_2_INDEX, &GENERAL_QUEUE_DYNAMIC_MNG_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_HOST_CNT_DISABLE_TABLE", 1, CORE_2_INDEX, &BUFMNG_HOST_CNT_DISABLE_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_SCHEDULING_QUEUE_TABLE", 1, CORE_2_INDEX, &SQ_TM_SCHEDULING_QUEUE_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "REGISTERS_BUFFER", 1, CORE_2_INDEX, &REGISTERS_BUFFER_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFFER_CONG_SCRATCHPAD", 1, CORE_2_INDEX, &BUFFER_CONG_SCRATCHPAD_2, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_RATE_LIMITER_BUDGET_DESCRIPTOR_TABLE", 1, CORE_2_INDEX, &SQ_TM_RATE_LIMITER_BUDGET_DESCRIPTOR_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_RATE_LIMITER_PARAMS_DESCRIPTOR_TABLE", 1, CORE_2_INDEX, &SQ_TM_RATE_LIMITER_PARAMS_DESCRIPTOR_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_SRAM_PD_FIFO", 1, CORE_2_INDEX, &CPU_RECYCLE_SRAM_PD_FIFO_2, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_FLOW_TABLE", 1, CORE_2_INDEX, &TX_FLOW_TABLE_2, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_BAD_IPV4_HDR_CSUM_PACKETS", 1, CORE_2_INDEX, &CSO_BAD_IPV4_HDR_CSUM_PACKETS_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RX_INTERRUPT_ID_DDR_ADDR", 1, CORE_2_INDEX, &CPU_RX_INTERRUPT_ID_DDR_ADDR_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_STATUS_TABLE", 1, CORE_2_INDEX, &BUFMNG_STATUS_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_TX_0_STACK", 1, CORE_2_INDEX, &CPU_TX_0_STACK_2, 192, 1, 1 },
#endif
#if defined BCM6855
	{ "AQM_SQ_TABLE", 1, CORE_2_INDEX, &AQM_SQ_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_TX_1_STACK", 1, CORE_2_INDEX, &CPU_TX_1_STACK_2, 192, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFFER_CONG_DQM_NOT_EMPTY", 1, CORE_2_INDEX, &BUFFER_CONG_DQM_NOT_EMPTY_2, 13, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_UPDATE_FIFO_START_INDEX", 1, CORE_2_INDEX, &SQ_TM_UPDATE_FIFO_START_INDEX_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SYSTEM_CONFIGURATION", 1, CORE_2_INDEX, &SYSTEM_CONFIGURATION_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "POLICER_PARAMS_TABLE", 1, CORE_2_INDEX, &POLICER_PARAMS_TABLE_2, 80, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_TX_QUEUE_DROP_TABLE", 1, CORE_2_INDEX, &SQ_TM_TX_QUEUE_DROP_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_BUFMNG_STATUS_TABLE", 1, CORE_2_INDEX, &SQ_TM_BUFMNG_STATUS_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_AND_VPORT_TO_METER_TABLE", 1, CORE_2_INDEX, &CPU_REASON_AND_VPORT_TO_METER_TABLE_2, 48, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_FPM_THRESHOLDS", 1, CORE_2_INDEX, &DHD_FPM_THRESHOLDS_2, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "TASK_IDX", 1, CORE_2_INDEX, &TASK_IDX_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_PROFILE_TABLE", 1, CORE_2_INDEX, &INGRESS_FILTER_PROFILE_TABLE_2, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "TR471_SPDSVC_RX_PKT_ID_TABLE", 1, CORE_2_INDEX, &TR471_SPDSVC_RX_PKT_ID_TABLE_2, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_RING_DESCRIPTOR_TABLE", 1, CORE_2_INDEX, &CPU_RECYCLE_RING_DESCRIPTOR_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_BUFFER_CONG_MGT_CFG", 1, CORE_2_INDEX, &SQ_BUFFER_CONG_MGT_CFG_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_RING_INDEX_DDR_ADDR_TABLE", 1, CORE_2_INDEX, &CPU_RECYCLE_RING_INDEX_DDR_ADDR_TABLE_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "SG_CONTEXT_TABLE", 1, CORE_2_INDEX, &SG_CONTEXT_TABLE_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_SCRATCHPAD", 1, CORE_2_INDEX, &DEBUG_SCRATCHPAD_2, 50, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_RING_INTERRUPT_COUNTER_TABLE", 1, CORE_2_INDEX, &CPU_RECYCLE_RING_INTERRUPT_COUNTER_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_INTERRUPT_SCRATCH", 1, CORE_2_INDEX, &CPU_RECYCLE_INTERRUPT_SCRATCH_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_TX_RING_INDICES_VALUES_TABLE", 1, CORE_2_INDEX, &CPU_TX_RING_INDICES_VALUES_TABLE_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_STACK", 1, CORE_2_INDEX, &CPU_RECYCLE_STACK_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_TABLE", 1, CORE_2_INDEX, &RX_MIRRORING_TABLE_2, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_DDR_CTX_TABLE_ADDRESS", 1, CORE_2_INDEX, &IPTV_DDR_CTX_TABLE_ADDRESS_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_TABLE", 1, CORE_2_INDEX, &DEBUG_PRINT_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "HOST_TX_TRUNCATE_MIRRORING_TABLE", 1, CORE_2_INDEX, &HOST_TX_TRUNCATE_MIRRORING_TABLE_2, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_GENERIC_FIELDS", 1, CORE_2_INDEX, &TCAM_GENERIC_FIELDS_2, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_SHADOW_RD_IDX", 1, CORE_2_INDEX, &CPU_RECYCLE_SHADOW_RD_IDX_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DOS_DROP_REASONS_CFG", 1, CORE_2_INDEX, &DOS_DROP_REASONS_CFG_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER_ACTION_VEC", 1, CORE_2_INDEX, &GENERAL_TIMER_ACTION_VEC_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "MCAST_MAX_REPLICATION_FLAG_TABLE", 1, CORE_2_INDEX, &MCAST_MAX_REPLICATION_FLAG_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_QUEUE_TABLE", 1, CORE_2_INDEX, &LOOPBACK_QUEUE_TABLE_2, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_SHADOW_WR_IDX", 1, CORE_2_INDEX, &CPU_RECYCLE_SHADOW_WR_IDX_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "AQM_NUM_QUEUES", 1, CORE_2_INDEX, &AQM_NUM_QUEUES_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_FIRST_QUEUE_MAPPING", 1, CORE_2_INDEX, &SQ_TM_FIRST_QUEUE_MAPPING_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_NUM_OF_RX_FLOWS", 1, CORE_2_INDEX, &SPDTEST_NUM_OF_RX_FLOWS_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_WAN_FLOW_TABLE", 1, CORE_2_INDEX, &LOOPBACK_WAN_FLOW_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GDX_PARAMS_TABLE", 1, CORE_2_INDEX, &GDX_PARAMS_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_CONFIGURATION", 1, CORE_2_INDEX, &RX_MIRRORING_CONFIGURATION_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_MIRRORING_CONFIGURATION", 1, CORE_2_INDEX, &TX_MIRRORING_CONFIGURATION_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_EX_TABLE", 1, CORE_2_INDEX, &VPORT_CFG_EX_TABLE_2, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_TABLE_CFG_TABLE", 1, CORE_2_INDEX, &TCAM_TABLE_CFG_TABLE_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "CORE_ID_TABLE", 1, CORE_2_INDEX, &CORE_ID_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PRINTR_CNTR", 1, CORE_2_INDEX, &PRINTR_CNTR_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_DISABLE", 1, CORE_2_INDEX, &CSO_DISABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REDIRECT_MODE", 1, CORE_2_INDEX, &CPU_REDIRECT_MODE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_CORE_LOCK", 1, CORE_2_INDEX, &DEBUG_PRINT_CORE_LOCK_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_CLASSIFICATION_CFG_TABLE", 1, CORE_2_INDEX, &IPTV_CLASSIFICATION_CFG_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_RECYCLE_NEXT_PTR_TABLE", 1, CORE_2_INDEX, &CPU_RECYCLE_NEXT_PTR_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SRAM_DUMMY_STORE", 1, CORE_2_INDEX, &SRAM_DUMMY_STORE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_DESCRIPTOR_TABLE", 1, CORE_2_INDEX, &BUFMNG_DESCRIPTOR_TABLE_2, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_ENABLED_QUEUES_TABLE", 1, CORE_2_INDEX, &SQ_TM_ENABLED_QUEUES_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_UPDATE_FIFO_TABLE", 1, CORE_2_INDEX, &SQ_TM_UPDATE_FIFO_TABLE_2, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_FW_FLUSH_TABLE", 1, CORE_2_INDEX, &SQ_TM_FW_FLUSH_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_SCHEDULER_TABLE", 1, CORE_2_INDEX, &SQ_TM_SCHEDULER_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_HW_CFG", 1, CORE_2_INDEX, &DHD_HW_CFG_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_DCL_DATA_BASE", 1, CORE_2_INDEX, &SQ_TM_DCL_DATA_BASE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_SCHEDULER_POOL", 1, CORE_2_INDEX, &SQ_TM_SCHEDULER_POOL_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_RL_OVERHEAD_TABLE", 1, CORE_2_INDEX, &VPORT_TO_RL_OVERHEAD_TABLE_2, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_AQM_QUEUE_TIMER_TABLE", 1, CORE_2_INDEX, &SQ_TM_AQM_QUEUE_TIMER_TABLE_2, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_METER_TO_POLICER_TABLE", 1, CORE_2_INDEX, &CPU_METER_TO_POLICER_TABLE_2, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_TX_RING_DESCRIPTOR_TABLE", 1, CORE_2_INDEX, &CPU_TX_RING_DESCRIPTOR_TABLE_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_LOOKUP_PORT_MAPPING_TABLE", 1, CORE_2_INDEX, &VPORT_TO_LOOKUP_PORT_MAPPING_TABLE_2, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_GLOBAL_CFG", 1, CORE_2_INDEX, &FPM_GLOBAL_CFG_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RING_CPU_TX_DESCRIPTOR_DATA_TABLE", 1, CORE_2_INDEX, &RING_CPU_TX_DESCRIPTOR_DATA_TABLE_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "FW_ERROR_VECTOR_TABLE", 1, CORE_2_INDEX, &FW_ERROR_VECTOR_TABLE_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "QUEUE_THRESHOLD_VECTOR", 1, CORE_2_INDEX, &QUEUE_THRESHOLD_VECTOR_2, 5, 1, 1 },
#endif
#if defined BCM6855
	{ "MULTICAST_KEY_MASK", 1, CORE_2_INDEX, &MULTICAST_KEY_MASK_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SQ_TM_PI2_PROBABILITY_CALC_DESCRIPTOR", 1, CORE_2_INDEX, &SQ_TM_PI2_PROBABILITY_CALC_DESCRIPTOR_2, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BITS_CALC_MASKS_TABLE", 1, CORE_2_INDEX, &BITS_CALC_MASKS_TABLE_2, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_TX_SYNC_FIFO_TABLE", 1, CORE_2_INDEX, &CPU_TX_SYNC_FIFO_TABLE_2, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_AUX_INFO_CACHE_TABLE", 1, CORE_3_INDEX, &DHD_AUX_INFO_CACHE_TABLE_3, 48, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_FPM_BUFMNG_RELEASE_STACK", 1, CORE_3_INDEX, &CPU_FPM_BUFMNG_RELEASE_STACK_3, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_DOORBELL_TX_POST_VALUE", 1, CORE_3_INDEX, &DHD_DOORBELL_TX_POST_VALUE_3, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_FLOW_TABLE", 1, CORE_3_INDEX, &RX_FLOW_TABLE_3, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "SYSTEM_CONFIGURATION", 1, CORE_3_INDEX, &SYSTEM_CONFIGURATION_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_GEN_PARAM", 1, CORE_3_INDEX, &SPDTEST_GEN_PARAM_3, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_TO_METER_TABLE", 1, CORE_3_INDEX, &CPU_REASON_TO_METER_TABLE_3, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_FLOW_RING_CACHE_CTX_TABLE", 1, CORE_3_INDEX, &DHD_FLOW_RING_CACHE_CTX_TABLE_3, 48, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_FLOW_TABLE", 1, CORE_3_INDEX, &TX_FLOW_TABLE_3, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "MUTEX_TABLE", 1, CORE_3_INDEX, &MUTEX_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR", 1, CORE_3_INDEX, &DHD_CPU_RECYCLE_INTERRUPT_ID_DDR_ADDR_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_GLOBAL_REGISTERS_INIT", 1, CORE_3_INDEX, &RUNNER_GLOBAL_REGISTERS_INIT_3, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_POST_COMMON_RADIO_DATA", 1, CORE_3_INDEX, &DHD_POST_COMMON_RADIO_DATA_3, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_DDR_CTX_TABLE_ADDRESS", 1, CORE_3_INDEX, &IPTV_DDR_CTX_TABLE_ADDRESS_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_L2_REASON_TABLE", 1, CORE_3_INDEX, &INGRESS_FILTER_L2_REASON_TABLE_3, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_POOL_NUMBER_MAPPING_TABLE", 1, CORE_3_INDEX, &FPM_POOL_NUMBER_MAPPING_TABLE_3, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_AND_VPORT_TO_METER_TABLE", 1, CORE_3_INDEX, &CPU_REASON_AND_VPORT_TO_METER_TABLE_3, 48, 1, 1 },
#endif
#if defined BCM6855
	{ "NULL_BUFFER", 1, CORE_3_INDEX, &NULL_BUFFER_3, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "POLICER_PARAMS_TABLE", 1, CORE_3_INDEX, &POLICER_PARAMS_TABLE_3, 80, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_STATUS_TABLE", 1, CORE_3_INDEX, &BUFMNG_STATUS_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TR471_SPDSVC_RX_PKT_ID_TABLE", 1, CORE_3_INDEX, &TR471_SPDSVC_RX_PKT_ID_TABLE_3, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_QUEUE_DYNAMIC_MNG_TABLE", 1, CORE_3_INDEX, &GENERAL_QUEUE_DYNAMIC_MNG_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_HOST_CNT_DISABLE_TABLE", 1, CORE_3_INDEX, &BUFMNG_HOST_CNT_DISABLE_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING_8_TASKS_PACKET_BUFFER", 1, CORE_3_INDEX, &PROCESSING_8_TASKS_PACKET_BUFFER_3, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_PROFILING_TRACE_BUFFER", 1, CORE_3_INDEX, &RUNNER_PROFILING_TRACE_BUFFER_3, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING0_STACK", 1, CORE_3_INDEX, &PROCESSING0_STACK_3, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_FPM_THRESHOLDS", 1, CORE_3_INDEX, &DHD_FPM_THRESHOLDS_3, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_BAD_IPV4_HDR_CSUM_PACKETS", 1, CORE_3_INDEX, &CSO_BAD_IPV4_HDR_CSUM_PACKETS_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_BACKUP_INDEX_CACHE", 1, CORE_3_INDEX, &DHD_BACKUP_INDEX_CACHE_3, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TIMER_STACK", 1, CORE_3_INDEX, &DHD_TIMER_STACK_3, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING1_STACK", 1, CORE_3_INDEX, &PROCESSING1_STACK_3, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_CPU_INT_ID", 1, CORE_3_INDEX, &DHD_CPU_INT_ID_3, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDSVC_WLAN_TXPOST_PARAMS_TABLE", 1, CORE_3_INDEX, &SPDSVC_WLAN_TXPOST_PARAMS_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DOS_DROP_REASONS_CFG", 1, CORE_3_INDEX, &DOS_DROP_REASONS_CFG_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_TABLE", 1, CORE_3_INDEX, &VPORT_CFG_TABLE_3, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_MIRRORING_DISPATCHER_CREDIT_TABLE", 1, CORE_3_INDEX, &DHD_MIRRORING_DISPATCHER_CREDIT_TABLE_3, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "TASK_IDX", 1, CORE_3_INDEX, &TASK_IDX_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_POST_UPDATE_FIFO_STACK", 1, CORE_3_INDEX, &DHD_TX_POST_UPDATE_FIFO_STACK_3, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING2_STACK", 1, CORE_3_INDEX, &PROCESSING2_STACK_3, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_TABLE", 1, CORE_3_INDEX, &DEBUG_PRINT_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_L2_HEADER", 1, CORE_3_INDEX, &DHD_L2_HEADER_3, 72, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_GENERIC_FIELDS", 1, CORE_3_INDEX, &TCAM_GENERIC_FIELDS_3, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "MCAST_MAX_REPLICATION_FLAG_TABLE", 1, CORE_3_INDEX, &MCAST_MAX_REPLICATION_FLAG_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "AQM_NUM_QUEUES", 1, CORE_3_INDEX, &AQM_NUM_QUEUES_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_NUM_OF_RX_FLOWS", 1, CORE_3_INDEX, &SPDTEST_NUM_OF_RX_FLOWS_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_WAN_FLOW_TABLE", 1, CORE_3_INDEX, &LOOPBACK_WAN_FLOW_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_CONFIGURATION", 1, CORE_3_INDEX, &RX_MIRRORING_CONFIGURATION_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_HW_CFG", 1, CORE_3_INDEX, &DHD_HW_CFG_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_MIRRORING_CONFIGURATION", 1, CORE_3_INDEX, &TX_MIRRORING_CONFIGURATION_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CORE_ID_TABLE", 1, CORE_3_INDEX, &CORE_ID_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PRINTR_CNTR", 1, CORE_3_INDEX, &PRINTR_CNTR_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_TABLE_CFG_TABLE", 1, CORE_3_INDEX, &TCAM_TABLE_CFG_TABLE_3, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_DISABLE", 1, CORE_3_INDEX, &CSO_DISABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REDIRECT_MODE", 1, CORE_3_INDEX, &CPU_REDIRECT_MODE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_CORE_LOCK", 1, CORE_3_INDEX, &DEBUG_PRINT_CORE_LOCK_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_CLASSIFICATION_CFG_TABLE", 1, CORE_3_INDEX, &IPTV_CLASSIFICATION_CFG_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SRAM_DUMMY_STORE", 1, CORE_3_INDEX, &SRAM_DUMMY_STORE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING3_STACK", 1, CORE_3_INDEX, &PROCESSING3_STACK_3, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "REGISTERS_BUFFER", 1, CORE_3_INDEX, &REGISTERS_BUFFER_3, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "GDX_PARAMS_TABLE", 1, CORE_3_INDEX, &GDX_PARAMS_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING4_STACK", 1, CORE_3_INDEX, &PROCESSING4_STACK_3, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_CPU_TX_POST_RING_DESCRIPTOR_TABLE", 1, CORE_3_INDEX, &DHD_CPU_TX_POST_RING_DESCRIPTOR_TABLE_3, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_TABLE", 1, CORE_3_INDEX, &RX_MIRRORING_TABLE_3, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING5_STACK", 1, CORE_3_INDEX, &PROCESSING5_STACK_3, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_CPU_RECYCLE_RING_DESCRIPTOR_TABLE", 1, CORE_3_INDEX, &DHD_CPU_RECYCLE_RING_DESCRIPTOR_TABLE_3, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "HOST_TX_TRUNCATE_MIRRORING_TABLE", 1, CORE_3_INDEX, &HOST_TX_TRUNCATE_MIRRORING_TABLE_3, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING6_STACK", 1, CORE_3_INDEX, &PROCESSING6_STACK_3, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_QUEUE_TABLE", 1, CORE_3_INDEX, &LOOPBACK_QUEUE_TABLE_3, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_EX_TABLE", 1, CORE_3_INDEX, &VPORT_CFG_EX_TABLE_3, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING7_STACK", 1, CORE_3_INDEX, &PROCESSING7_STACK_3, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_DESCRIPTOR_TABLE", 1, CORE_3_INDEX, &BUFMNG_DESCRIPTOR_TABLE_3, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_POST_UPDATE_FIFO_TABLE", 1, CORE_3_INDEX, &DHD_TX_POST_UPDATE_FIFO_TABLE_3, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_GLOBAL_CFG", 1, CORE_3_INDEX, &FPM_GLOBAL_CFG_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_POST_FLOW_RING_BUFFER", 1, CORE_3_INDEX, &DHD_TX_POST_FLOW_RING_BUFFER_3, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "FW_ERROR_VECTOR_TABLE", 1, CORE_3_INDEX, &FW_ERROR_VECTOR_TABLE_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_RL_OVERHEAD_TABLE", 1, CORE_3_INDEX, &VPORT_TO_RL_OVERHEAD_TABLE_3, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "MULTICAST_KEY_MASK", 1, CORE_3_INDEX, &MULTICAST_KEY_MASK_3, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_POST_0_STACK", 1, CORE_3_INDEX, &DHD_TX_POST_0_STACK_3, 144, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_LOOKUP_PORT_MAPPING_TABLE", 1, CORE_3_INDEX, &VPORT_TO_LOOKUP_PORT_MAPPING_TABLE_3, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_POST_1_STACK", 1, CORE_3_INDEX, &DHD_TX_POST_1_STACK_3, 144, 1, 1 },
#endif
#if defined BCM6855
	{ "BITS_CALC_MASKS_TABLE", 1, CORE_3_INDEX, &BITS_CALC_MASKS_TABLE_3, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_PROFILE_TABLE", 1, CORE_3_INDEX, &INGRESS_FILTER_PROFILE_TABLE_3, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_SCRATCHPAD", 1, CORE_3_INDEX, &DEBUG_SCRATCHPAD_3, 50, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_METER_TO_POLICER_TABLE", 1, CORE_3_INDEX, &CPU_METER_TO_POLICER_TABLE_3, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_TX_POST_PD_FIFO_TABLE", 1, CORE_3_INDEX, &DHD_TX_POST_PD_FIFO_TABLE_3, 6, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_FLOW_RING_CACHE_LKP_TABLE", 1, CORE_3_INDEX, &DHD_FLOW_RING_CACHE_LKP_TABLE_3, 48, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_FLOW_TABLE", 1, CORE_4_INDEX, &TX_FLOW_TABLE_4, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "MUTEX_TABLE", 1, CORE_4_INDEX, &MUTEX_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_BBH_TX_WAKE_UP_DATA_TABLE", 1, CORE_4_INDEX, &DS_TM_BBH_TX_WAKE_UP_DATA_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_RATE_LIMITER_PROFILE_RESIDUE_TABLE", 1, CORE_4_INDEX, &ETH_TM_RATE_LIMITER_PROFILE_RESIDUE_TABLE_4, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "DIRECT_FLOW_PD_TABLE", 1, CORE_4_INDEX, &DIRECT_FLOW_PD_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_RATE_LIMITER_BUDGET_VALID", 1, CORE_4_INDEX, &ETH_TM_RATE_LIMITER_BUDGET_VALID_4, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_GLOBAL_REGISTERS_INIT", 1, CORE_4_INDEX, &RUNNER_GLOBAL_REGISTERS_INIT_4, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_TM_FLOW_CNTR_TABLE", 1, CORE_4_INDEX, &DS_TM_TM_FLOW_CNTR_TABLE_4, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_RATE_LIMITER_PROFILE_TABLE", 1, CORE_4_INDEX, &ETH_TM_RATE_LIMITER_PROFILE_TABLE_4, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_FLOW_TABLE", 1, CORE_4_INDEX, &RX_FLOW_TABLE_4, 212, 1, 1 },
#endif
#if defined BCM6855
	{ "MIRRORING_SCRATCH", 1, CORE_4_INDEX, &MIRRORING_SCRATCH_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_GEN_PARAM", 1, CORE_4_INDEX, &SPDTEST_GEN_PARAM_4, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_TO_METER_TABLE", 1, CORE_4_INDEX, &CPU_REASON_TO_METER_TABLE_4, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_SCHEDULING_QUEUE_TABLE", 1, CORE_4_INDEX, &ETH_TM_SCHEDULING_QUEUE_TABLE_4, 88, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_L2_REASON_TABLE", 1, CORE_4_INDEX, &INGRESS_FILTER_L2_REASON_TABLE_4, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_DCL_IMG", 1, CORE_4_INDEX, &ETH_TM_DCL_IMG_4, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_RATE_LIMITER_BUDGET_DESCRIPTOR_TABLE", 1, CORE_4_INDEX, &ETH_TM_RATE_LIMITER_BUDGET_DESCRIPTOR_TABLE_4, 88, 1, 1 },
#endif
#if defined BCM6855
	{ "UPDATE_FIFO_STACK", 1, CORE_4_INDEX, &UPDATE_FIFO_STACK_4, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_SCHEDULER_TABLE", 1, CORE_4_INDEX, &ETH_TM_SCHEDULER_TABLE_4, 7, 1, 1 },
#endif
#if defined BCM6855
	{ "SYSTEM_CONFIGURATION", 1, CORE_4_INDEX, &SYSTEM_CONFIGURATION_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_MIRRORING_DISPATCHER_CREDIT_TABLE", 1, CORE_4_INDEX, &TX_MIRRORING_DISPATCHER_CREDIT_TABLE_4, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_HOST_CNT_DISABLE_TABLE", 1, CORE_4_INDEX, &BUFMNG_HOST_CNT_DISABLE_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFFER_CONG_SCRATCHPAD", 1, CORE_4_INDEX, &BUFFER_CONG_SCRATCHPAD_4, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_RATE_LIMITER_PARAMS_DESCRIPTOR_TABLE", 1, CORE_4_INDEX, &ETH_TM_RATE_LIMITER_PARAMS_DESCRIPTOR_TABLE_4, 88, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFFER_CONG_DQM_NOT_EMPTY", 1, CORE_4_INDEX, &BUFFER_CONG_DQM_NOT_EMPTY_4, 13, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_BAD_IPV4_HDR_CSUM_PACKETS", 1, CORE_4_INDEX, &CSO_BAD_IPV4_HDR_CSUM_PACKETS_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_DDR_CTX_TABLE_ADDRESS", 1, CORE_4_INDEX, &IPTV_DDR_CTX_TABLE_ADDRESS_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_TASK_0_STACK", 1, CORE_4_INDEX, &TX_TASK_0_STACK_4, 160, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_POOL_NUMBER_MAPPING_TABLE", 1, CORE_4_INDEX, &FPM_POOL_NUMBER_MAPPING_TABLE_4, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REASON_AND_VPORT_TO_METER_TABLE", 1, CORE_4_INDEX, &CPU_REASON_AND_VPORT_TO_METER_TABLE_4, 48, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_QUEUE_DYNAMIC_MNG_TABLE", 1, CORE_4_INDEX, &GENERAL_QUEUE_DYNAMIC_MNG_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_DCL_MULTIPLE_CNTR", 1, CORE_4_INDEX, &ETH_TM_DCL_MULTIPLE_CNTR_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING_4_TASKS_PACKET_BUFFER", 1, CORE_4_INDEX, &PROCESSING_4_TASKS_PACKET_BUFFER_4, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_PROFILING_TRACE_BUFFER", 1, CORE_4_INDEX, &RUNNER_PROFILING_TRACE_BUFFER_4, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING0_STACK", 1, CORE_4_INDEX, &PROCESSING0_STACK_4, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_FPM_THRESHOLDS", 1, CORE_4_INDEX, &DHD_FPM_THRESHOLDS_4, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "TASK_IDX", 1, CORE_4_INDEX, &TASK_IDX_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER", 1, CORE_4_INDEX, &GENERAL_TIMER_4, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING1_STACK", 1, CORE_4_INDEX, &PROCESSING1_STACK_4, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_TABLE", 1, CORE_4_INDEX, &DEBUG_PRINT_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DIRECT_FLOW_STACK", 1, CORE_4_INDEX, &DIRECT_FLOW_STACK_4, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING2_STACK", 1, CORE_4_INDEX, &PROCESSING2_STACK_4, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_GENERIC_FIELDS", 1, CORE_4_INDEX, &TCAM_GENERIC_FIELDS_4, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_AQM_QUEUE_TIMER_TABLE", 1, CORE_4_INDEX, &ETH_TM_AQM_QUEUE_TIMER_TABLE_4, 88, 1, 1 },
#endif
#if defined BCM6855
	{ "DOS_DROP_REASONS_CFG", 1, CORE_4_INDEX, &DOS_DROP_REASONS_CFG_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER_ACTION_VEC", 1, CORE_4_INDEX, &GENERAL_TIMER_ACTION_VEC_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "MCAST_MAX_REPLICATION_FLAG_TABLE", 1, CORE_4_INDEX, &MCAST_MAX_REPLICATION_FLAG_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "AQM_NUM_QUEUES", 1, CORE_4_INDEX, &AQM_NUM_QUEUES_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_STATUS_TABLE", 1, CORE_4_INDEX, &BUFMNG_STATUS_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_PD_FIFO_TABLE", 1, CORE_4_INDEX, &DS_TM_PD_FIFO_TABLE_4, 144, 1, 1 },
#endif
#if defined BCM6855
	{ "POLICER_PARAMS_TABLE", 1, CORE_4_INDEX, &POLICER_PARAMS_TABLE_4, 80, 1, 1 },
#endif
#if defined BCM6855
	{ "DIRECT_FLOW_CNTR_TABLE", 1, CORE_4_INDEX, &DIRECT_FLOW_CNTR_TABLE_4, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "TR471_SPDSVC_RX_PKT_ID_TABLE", 1, CORE_4_INDEX, &TR471_SPDSVC_RX_PKT_ID_TABLE_4, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "GDX_PARAMS_TABLE", 1, CORE_4_INDEX, &GDX_PARAMS_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_BB_DESTINATION_TABLE", 1, CORE_4_INDEX, &DS_TM_BB_DESTINATION_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DIRECT_FLOW_WAN_VIQ_EXCLUSIVE", 1, CORE_4_INDEX, &DIRECT_FLOW_WAN_VIQ_EXCLUSIVE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SPDTEST_NUM_OF_RX_FLOWS", 1, CORE_4_INDEX, &SPDTEST_NUM_OF_RX_FLOWS_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PROCESSING3_STACK", 1, CORE_4_INDEX, &PROCESSING3_STACK_4, 368, 1, 1 },
#endif
#if defined BCM6855
	{ "TCAM_TABLE_CFG_TABLE", 1, CORE_4_INDEX, &TCAM_TABLE_CFG_TABLE_4, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_CONFIGURATION", 1, CORE_4_INDEX, &RX_MIRRORING_CONFIGURATION_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_MIRRORING_CONFIGURATION", 1, CORE_4_INDEX, &TX_MIRRORING_CONFIGURATION_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_WAN_FLOW_TABLE", 1, CORE_4_INDEX, &LOOPBACK_WAN_FLOW_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CORE_ID_TABLE", 1, CORE_4_INDEX, &CORE_ID_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "MAC_TYPE", 1, CORE_4_INDEX, &MAC_TYPE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_FIRST_QUEUE_MAPPING", 1, CORE_4_INDEX, &DS_TM_FIRST_QUEUE_MAPPING_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PRINTR_CNTR", 1, CORE_4_INDEX, &PRINTR_CNTR_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_TX_PAUSE_NACK", 1, CORE_4_INDEX, &US_TM_TX_PAUSE_NACK_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_EXCEPTION", 1, CORE_4_INDEX, &TX_EXCEPTION_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CSO_DISABLE", 1, CORE_4_INDEX, &CSO_DISABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_SECONDARY_SCHEDULER_TABLE", 1, CORE_4_INDEX, &ETH_TM_SECONDARY_SCHEDULER_TABLE_4, 7, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_REDIRECT_MODE", 1, CORE_4_INDEX, &CPU_REDIRECT_MODE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_CORE_LOCK", 1, CORE_4_INDEX, &DEBUG_PRINT_CORE_LOCK_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "IPTV_CLASSIFICATION_CFG_TABLE", 1, CORE_4_INDEX, &IPTV_CLASSIFICATION_CFG_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_DIRECT_ENABLE", 1, CORE_4_INDEX, &RX_MIRRORING_DIRECT_ENABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SRAM_DUMMY_STORE", 1, CORE_4_INDEX, &SRAM_DUMMY_STORE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BACKUP_BBH_INGRESS_COUNTERS_TABLE", 1, CORE_4_INDEX, &BACKUP_BBH_INGRESS_COUNTERS_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BACKUP_BBH_EGRESS_COUNTERS_TABLE", 1, CORE_4_INDEX, &BACKUP_BBH_EGRESS_COUNTERS_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_FW_FLUSH_TABLE", 1, CORE_4_INDEX, &ETH_TM_FW_FLUSH_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_AQM_QUEUE_TABLE", 1, CORE_4_INDEX, &ETH_TM_AQM_QUEUE_TABLE_4, 88, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_TX_QUEUE_DROP_TABLE", 1, CORE_4_INDEX, &DS_TM_TX_QUEUE_DROP_TABLE_4, 65, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_TABLE", 1, CORE_4_INDEX, &VPORT_CFG_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "DIRECT_FLOW_EPON_CONTROL_SCRATCH", 1, CORE_4_INDEX, &DIRECT_FLOW_EPON_CONTROL_SCRATCH_4, 22, 1, 1 },
#endif
#if defined BCM6855
	{ "DIRECT_FLOW_RX_MIRRORING_SCRATCHPAD", 1, CORE_4_INDEX, &DIRECT_FLOW_RX_MIRRORING_SCRATCHPAD_4, 136, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_PI2_PROBABILITY_CALC_DESCRIPTOR", 1, CORE_4_INDEX, &DS_TM_PI2_PROBABILITY_CALC_DESCRIPTOR_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_BUFFER_CONG_MGT_CFG", 1, CORE_4_INDEX, &DS_BUFFER_CONG_MGT_CFG_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "INGRESS_FILTER_PROFILE_TABLE", 1, CORE_4_INDEX, &INGRESS_FILTER_PROFILE_TABLE_4, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_SCRATCHPAD", 1, CORE_4_INDEX, &DEBUG_SCRATCHPAD_4, 50, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_SCHEDULER_POOL", 1, CORE_4_INDEX, &ETH_TM_SCHEDULER_POOL_4, 186, 1, 1 },
#endif
#if defined BCM6855
	{ "DHD_HW_CFG", 1, CORE_4_INDEX, &DHD_HW_CFG_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_TABLE", 1, CORE_4_INDEX, &RX_MIRRORING_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER_STACK", 1, CORE_4_INDEX, &GENERAL_TIMER_STACK_4, 72, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_GLOBAL_CFG", 1, CORE_4_INDEX, &FPM_GLOBAL_CFG_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_BBH_QUEUE_TABLE", 1, CORE_4_INDEX, &DS_TM_BBH_QUEUE_TABLE_4, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "REGISTERS_BUFFER", 1, CORE_4_INDEX, &REGISTERS_BUFFER_4, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_CPU_TX_ABS_COUNTERS", 1, CORE_4_INDEX, &DS_TM_CPU_TX_ABS_COUNTERS_4, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_TABLE", 1, CORE_4_INDEX, &DS_TM_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_TABLE_4, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "FW_ERROR_VECTOR_TABLE", 1, CORE_4_INDEX, &FW_ERROR_VECTOR_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "HOST_TX_TRUNCATE_MIRRORING_TABLE", 1, CORE_4_INDEX, &HOST_TX_TRUNCATE_MIRRORING_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_TX_TRUNCATE_MIRRORING_TABLE", 1, CORE_4_INDEX, &ETH_TM_TX_TRUNCATE_MIRRORING_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "LOOPBACK_QUEUE_TABLE", 1, CORE_4_INDEX, &LOOPBACK_QUEUE_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_CFG_EX_TABLE", 1, CORE_4_INDEX, &VPORT_CFG_EX_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_DESCRIPTOR_TABLE", 1, CORE_4_INDEX, &BUFMNG_DESCRIPTOR_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_ENABLED_QUEUES_TABLE", 1, CORE_4_INDEX, &ETH_TM_ENABLED_QUEUES_TABLE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "UPDATE_FIFO_TABLE", 1, CORE_4_INDEX, &UPDATE_FIFO_TABLE_4, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "MULTICAST_KEY_MASK", 1, CORE_4_INDEX, &MULTICAST_KEY_MASK_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "ETH_TM_DCL_DATA_BASE", 1, CORE_4_INDEX, &ETH_TM_DCL_DATA_BASE_4, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_RL_OVERHEAD_TABLE", 1, CORE_4_INDEX, &VPORT_TO_RL_OVERHEAD_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "CPU_METER_TO_POLICER_TABLE", 1, CORE_4_INDEX, &CPU_METER_TO_POLICER_TABLE_4, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_VPORT_TO_RL_OVERHEAD_TABLE", 1, CORE_4_INDEX, &DS_TM_VPORT_TO_RL_OVERHEAD_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "VPORT_TO_LOOKUP_PORT_MAPPING_TABLE", 1, CORE_4_INDEX, &VPORT_TO_LOOKUP_PORT_MAPPING_TABLE_4, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "BITS_CALC_MASKS_TABLE", 1, CORE_4_INDEX, &BITS_CALC_MASKS_TABLE_4, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "DS_TM_BBH_TX_EGRESS_COUNTER_TABLE", 1, CORE_4_INDEX, &DS_TM_BBH_TX_EGRESS_COUNTER_TABLE_4, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_PD_FIFO_TABLE", 1, CORE_5_INDEX, &US_TM_PD_FIFO_TABLE_5, 264, 1, 1 },
#endif
#if defined BCM6855
	{ "WAN_EPON_STACK", 1, CORE_5_INDEX, &WAN_EPON_STACK_5, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "REPORTING_QUEUE_ACCUMULATED_TABLE", 1, CORE_5_INDEX, &REPORTING_QUEUE_ACCUMULATED_TABLE_5, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_SECONDARY_SCHEDULER_TABLE", 1, CORE_5_INDEX, &PON_TM_SECONDARY_SCHEDULER_TABLE_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_RATE_LIMITER_PROFILE_TABLE", 1, CORE_5_INDEX, &PON_TM_RATE_LIMITER_PROFILE_TABLE_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_SCHEDULER_TABLE", 1, CORE_5_INDEX, &PON_TM_SCHEDULER_TABLE_5, 33, 1, 1 },
#endif
#if defined BCM6855
	{ "MIRRORING_SCRATCH", 1, CORE_5_INDEX, &MIRRORING_SCRATCH_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_RATE_LIMITER_PROFILE_RESIDUE_TABLE", 1, CORE_5_INDEX, &PON_TM_RATE_LIMITER_PROFILE_RESIDUE_TABLE_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "UPDATE_FIFO_STACK", 1, CORE_5_INDEX, &UPDATE_FIFO_STACK_5, 64, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_DCL_IMG", 1, CORE_5_INDEX, &PON_TM_DCL_IMG_5, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_SCHEDULING_QUEUE_TABLE", 1, CORE_5_INDEX, &PON_TM_SCHEDULING_QUEUE_TABLE_5, 132, 1, 1 },
#endif
#if defined BCM6855
	{ "REPORT_BBH_TX_QUEUE_ID_TABLE", 1, CORE_5_INDEX, &REPORT_BBH_TX_QUEUE_ID_TABLE_5, 2, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_RATE_LIMITER_BUDGET_VALID", 1, CORE_5_INDEX, &PON_TM_RATE_LIMITER_BUDGET_VALID_5, 4, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFFER_CONG_SCRATCHPAD", 1, CORE_5_INDEX, &BUFFER_CONG_SCRATCHPAD_5, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_TM_FLOW_CNTR_TABLE", 1, CORE_5_INDEX, &US_TM_TM_FLOW_CNTR_TABLE_5, 128, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_BBH_QUEUE_TABLE", 1, CORE_5_INDEX, &US_TM_BBH_QUEUE_TABLE_5, 33, 1, 1 },
#endif
#if defined BCM6855
	{ "CHANNEL_STASH_LEFTOVER_TABLE", 1, CORE_5_INDEX, &CHANNEL_STASH_LEFTOVER_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_DISPATCHER_CREDIT_TABLE", 1, CORE_5_INDEX, &PON_TM_DISPATCHER_CREDIT_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GHOST_REPORTING_GLOBAL_CFG", 1, CORE_5_INDEX, &GHOST_REPORTING_GLOBAL_CFG_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_GLOBAL_REGISTERS_INIT", 1, CORE_5_INDEX, &RUNNER_GLOBAL_REGISTERS_INIT_5, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFFER_CONG_DQM_NOT_EMPTY", 1, CORE_5_INDEX, &BUFFER_CONG_DQM_NOT_EMPTY_5, 13, 1, 1 },
#endif
#if defined BCM6855
	{ "MUTEX_TABLE", 1, CORE_5_INDEX, &MUTEX_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SYSTEM_CONFIGURATION", 1, CORE_5_INDEX, &SYSTEM_CONFIGURATION_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER", 1, CORE_5_INDEX, &GENERAL_TIMER_5, 16, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_RATE_LIMITER_BUDGET_DESCRIPTOR_TABLE", 1, CORE_5_INDEX, &PON_TM_RATE_LIMITER_BUDGET_DESCRIPTOR_TABLE_5, 132, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_POOL_NUMBER_MAPPING_TABLE", 1, CORE_5_INDEX, &FPM_POOL_NUMBER_MAPPING_TABLE_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "US_BUFFER_CONG_MGT_CFG", 1, CORE_5_INDEX, &US_BUFFER_CONG_MGT_CFG_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_MIRRORING_DISPATCHER_CREDIT_TABLE", 1, CORE_5_INDEX, &TX_MIRRORING_DISPATCHER_CREDIT_TABLE_5, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "BUFMNG_HOST_CNT_DISABLE_TABLE", 1, CORE_5_INDEX, &BUFMNG_HOST_CNT_DISABLE_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_STASH_TABLE", 1, CORE_5_INDEX, &PON_TM_STASH_TABLE_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "WAN_STACK", 1, CORE_5_INDEX, &WAN_STACK_5, 160, 1, 1 },
#endif
#if defined BCM6855
	{ "EPON_UPDATE_FIFO_STACK", 1, CORE_5_INDEX, &EPON_UPDATE_FIFO_STACK_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "HOST_TX_TRUNCATE_MIRRORING_TABLE", 1, CORE_5_INDEX, &HOST_TX_TRUNCATE_MIRRORING_TABLE_5, 20, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_WAN_0_BBH_TX_WAKE_UP_DATA_TABLE", 1, CORE_5_INDEX, &US_TM_WAN_0_BBH_TX_WAKE_UP_DATA_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DISPATCHER_CREDIT_TABLE", 1, CORE_5_INDEX, &DISPATCHER_CREDIT_TABLE_5, 3, 1, 1 },
#endif
#if defined BCM6855
	{ "TASK_IDX", 1, CORE_5_INDEX, &TASK_IDX_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "REPORTING_QUEUE_COUNTER_TABLE", 1, CORE_5_INDEX, &REPORTING_QUEUE_COUNTER_TABLE_5, 129, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_TX_TRUNCATE_MIRRORING_TABLE", 1, CORE_5_INDEX, &PON_TM_TX_TRUNCATE_MIRRORING_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER_ACTION_VEC", 1, CORE_5_INDEX, &GENERAL_TIMER_ACTION_VEC_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_WAN_0_BB_DESTINATION_TABLE", 1, CORE_5_INDEX, &US_TM_WAN_0_BB_DESTINATION_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_SCRATCHPAD", 1, CORE_5_INDEX, &DEBUG_SCRATCHPAD_5, 50, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_QUEUE_DYNAMIC_MNG_TABLE", 1, CORE_5_INDEX, &GENERAL_QUEUE_DYNAMIC_MNG_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_BBH_TX_WAN_0_FIFO_BYTES_USED", 1, CORE_5_INDEX, &US_TM_BBH_TX_WAN_0_FIFO_BYTES_USED_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "REPORTING_STACK", 1, CORE_5_INDEX, &REPORTING_STACK_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_RATE_LIMITER_PARAMS_DESCRIPTOR_TABLE", 1, CORE_5_INDEX, &PON_TM_RATE_LIMITER_PARAMS_DESCRIPTOR_TABLE_5, 132, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_SCHEDULER_POOL", 1, CORE_5_INDEX, &PON_TM_SCHEDULER_POOL_5, 312, 1, 1 },
#endif
#if defined BCM6855
	{ "BBH_TX_EPON_WAKE_UP_DATA_TABLE", 1, CORE_5_INDEX, &BBH_TX_EPON_WAKE_UP_DATA_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_FW_FLUSH_TABLE", 1, CORE_5_INDEX, &PON_TM_FW_FLUSH_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "QEMU_SYNC_MEM", 1, CORE_5_INDEX, &QEMU_SYNC_MEM_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "CORE_ID_TABLE", 1, CORE_5_INDEX, &CORE_ID_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RX_MIRRORING_CONFIGURATION", 1, CORE_5_INDEX, &RX_MIRRORING_CONFIGURATION_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "GENERAL_TIMER_STACK", 1, CORE_5_INDEX, &GENERAL_TIMER_STACK_5, 72, 1, 1 },
#endif
#if defined BCM6855
	{ "BBH_TX_EGRESS_REPORT_COUNTER_TABLE", 1, CORE_5_INDEX, &BBH_TX_EGRESS_REPORT_COUNTER_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_TABLE", 1, CORE_5_INDEX, &DEBUG_PRINT_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_PI2_PROBABILITY_CALC_DESCRIPTOR", 1, CORE_5_INDEX, &US_TM_PI2_PROBABILITY_CALC_DESCRIPTOR_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_MIRRORING_CONFIGURATION", 1, CORE_5_INDEX, &TX_MIRRORING_CONFIGURATION_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_VPORT_TO_RL_OVERHEAD_TABLE", 1, CORE_5_INDEX, &PON_TM_VPORT_TO_RL_OVERHEAD_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PRINTR_CNTR", 1, CORE_5_INDEX, &PRINTR_CNTR_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "MAC_TYPE", 1, CORE_5_INDEX, &MAC_TYPE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_FIRST_QUEUE_MAPPING", 1, CORE_5_INDEX, &US_TM_FIRST_QUEUE_MAPPING_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "BBH_TX_US_WAN_0_FIFO_BYTES_THRESHOLD", 1, CORE_5_INDEX, &BBH_TX_US_WAN_0_FIFO_BYTES_THRESHOLD_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "TX_EXCEPTION", 1, CORE_5_INDEX, &TX_EXCEPTION_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "DEBUG_PRINT_CORE_LOCK", 1, CORE_5_INDEX, &DEBUG_PRINT_CORE_LOCK_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_AQM_QUEUE_TIMER_TABLE", 1, CORE_5_INDEX, &PON_TM_AQM_QUEUE_TIMER_TABLE_5, 132, 1, 1 },
#endif
#if defined BCM6855
	{ "BBH_TX_INGRESS_COUNTER_TABLE", 1, CORE_5_INDEX, &BBH_TX_INGRESS_COUNTER_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "SRAM_DUMMY_STORE", 1, CORE_5_INDEX, &SRAM_DUMMY_STORE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "WAN_0_BBH_TX_FIFO_SIZE", 1, CORE_5_INDEX, &WAN_0_BBH_TX_FIFO_SIZE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "XGPON_REPORT_ZERO_SENT_TABLE", 1, CORE_5_INDEX, &XGPON_REPORT_ZERO_SENT_TABLE_5, 10, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_STASH_BIT_VECTOR", 1, CORE_5_INDEX, &PON_TM_STASH_BIT_VECTOR_5, 5, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_ENABLED_QUEUES_TABLE", 1, CORE_5_INDEX, &PON_TM_ENABLED_QUEUES_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "REPORTING_COUNTER_TABLE", 1, CORE_5_INDEX, &REPORTING_COUNTER_TABLE_5, 40, 1, 1 },
#endif
#if defined BCM6855
	{ "FPM_GLOBAL_CFG", 1, CORE_5_INDEX, &FPM_GLOBAL_CFG_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_WAN_0_BBH_TX_EGRESS_COUNTER_TABLE", 1, CORE_5_INDEX, &US_TM_WAN_0_BBH_TX_EGRESS_COUNTER_TABLE_5, 33, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_AQM_QUEUE_TABLE", 1, CORE_5_INDEX, &PON_TM_AQM_QUEUE_TABLE_5, 132, 1, 1 },
#endif
#if defined BCM6855
	{ "REGISTERS_BUFFER", 1, CORE_5_INDEX, &REGISTERS_BUFFER_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_CPU_TX_ABS_COUNTERS", 1, CORE_5_INDEX, &US_TM_CPU_TX_ABS_COUNTERS_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "GHOST_REPORTING_QUEUE_STATUS_BIT_VECTOR_TABLE", 1, CORE_5_INDEX, &GHOST_REPORTING_QUEUE_STATUS_BIT_VECTOR_TABLE_5, 5, 1, 1 },
#endif
#if defined BCM6855
	{ "BBH_TX_EPON_EGRESS_COUNTER_TABLE", 1, CORE_5_INDEX, &BBH_TX_EPON_EGRESS_COUNTER_TABLE_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "QUEUE_TO_REPORT_BIT_VECTOR", 1, CORE_5_INDEX, &QUEUE_TO_REPORT_BIT_VECTOR_5, 5, 1, 1 },
#endif
#if defined BCM6855
	{ "PON_TM_DCL_DATA_BASE", 1, CORE_5_INDEX, &PON_TM_DCL_DATA_BASE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "FW_ERROR_VECTOR_TABLE", 1, CORE_5_INDEX, &FW_ERROR_VECTOR_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "UPDATE_FIFO_TABLE", 1, CORE_5_INDEX, &UPDATE_FIFO_TABLE_5, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "REPORTING_QUEUE_DESCRIPTOR_TABLE", 1, CORE_5_INDEX, &REPORTING_QUEUE_DESCRIPTOR_TABLE_5, 129, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_TX_QUEUE_DROP_TABLE", 1, CORE_5_INDEX, &US_TM_TX_QUEUE_DROP_TABLE_5, 129, 1, 1 },
#endif
#if defined BCM6855
	{ "EPON_UPDATE_FIFO_TABLE", 1, CORE_5_INDEX, &EPON_UPDATE_FIFO_TABLE_5, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "BBH_TX_EPON_INGRESS_COUNTER_TABLE", 1, CORE_5_INDEX, &BBH_TX_EPON_INGRESS_COUNTER_TABLE_5, 32, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_TX_OCTETS_COUNTERS_TABLE", 1, CORE_5_INDEX, &US_TM_TX_OCTETS_COUNTERS_TABLE_5, 8, 1, 1 },
#endif
#if defined BCM6855
	{ "US_TM_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_TABLE", 1, CORE_5_INDEX, &US_TM_BBH_QUEUE_TO_BBH_QUEUE_DESC_MAPPING_TABLE_5, 1, 1, 1 },
#endif
#if defined BCM6855
	{ "RUNNER_PROFILING_TRACE_BUFFER", 1, CORE_5_INDEX, &RUNNER_PROFILING_TRACE_BUFFER_5, 128, 1, 1 },
#endif
};

TABLE_STACK_STRUCT RUNNER_STACK_TABLES[NUMBER_OF_STACK_TABLES] =
{
    { "PROCESSING0_STACK", CORE_0_INDEX, 0xc00, 368},
    { "PROCESSING1_STACK", CORE_0_INDEX, 0xe00, 368},
    { "CPU_RX_COPY_STACK", CORE_0_INDEX, 0xf80, 128},
    { "PROCESSING2_STACK", CORE_0_INDEX, 0x2000, 368},
    { "PROCESSING3_STACK", CORE_0_INDEX, 0x2200, 368},
    { "DHD_RX_COMPLETE_0_STACK", CORE_0_INDEX, 0x2380, 112},
    { "PROCESSING4_STACK", CORE_0_INDEX, 0x2400, 368},
    { "DHD_RX_COMPLETE_1_STACK", CORE_0_INDEX, 0x2580, 112},
    { "PROCESSING5_STACK", CORE_0_INDEX, 0x2600, 368},
    { "PROCESSING6_STACK", CORE_0_INDEX, 0x2800, 368},
    { "PROCESSING7_STACK", CORE_0_INDEX, 0x2a00, 368},
    { "DHD_TX_COMPLETE_0_STACK", CORE_0_INDEX, 0x2dc0, 64},
    { "DHD_TX_COMPLETE_1_STACK", CORE_0_INDEX, 0x2ec0, 64},
    { "CPU_RX_STACK", CORE_0_INDEX, 0x2f00, 176},
    { "GENERAL_TIMER_STACK", CORE_0_INDEX, 0x3180, 72},
    { "CPU_RECYCLE_STACK", CORE_0_INDEX, 0x32a0, 32},
    { "TCPSPDTEST_UPLOAD_TIMER_STACK", CORE_1_INDEX, 0xa40, 64},
    { "PROCESSING0_STACK", CORE_1_INDEX, 0xe00, 368},
    { "SPDSVC_GEN_STACK", CORE_1_INDEX, 0xf80, 128},
    { "PROCESSING1_STACK", CORE_1_INDEX, 0x2000, 368},
    { "TCPSPDTEST_DOWNLOAD_STACK", CORE_1_INDEX, 0x2180, 128},
    { "PROCESSING2_STACK", CORE_1_INDEX, 0x2200, 368},
    { "TCPSPDTEST_UPLOAD_STACK", CORE_1_INDEX, 0x2380, 128},
    { "PROCESSING3_STACK", CORE_1_INDEX, 0x2400, 368},
    { "PROCESSING4_STACK", CORE_1_INDEX, 0x2600, 368},
    { "COMMON_REPROCESSING_STACK", CORE_1_INDEX, 0x27c0, 64},
    { "PROCESSING5_STACK", CORE_1_INDEX, 0x2800, 368},
    { "PROCESSING6_STACK", CORE_1_INDEX, 0x2a00, 368},
    { "PROCESSING7_STACK", CORE_1_INDEX, 0x2c00, 368},
    { "SPDSVC_ANALYZER_STACK", CORE_1_INDEX, 0x2f00, 176},
    { "PROCESSING0_STACK", CORE_2_INDEX, 0xc00, 368},
    { "PROCESSING1_STACK", CORE_2_INDEX, 0xe00, 368},
    { "SERVICE_QUEUES_STACK", CORE_2_INDEX, 0xf80, 128},
    { "PROCESSING2_STACK", CORE_2_INDEX, 0x2000, 368},
    { "PROCESSING3_STACK", CORE_2_INDEX, 0x2200, 368},
    { "PROCESSING4_STACK", CORE_2_INDEX, 0x2400, 368},
    { "PROCESSING5_STACK", CORE_2_INDEX, 0x2600, 368},
    { "PROCESSING6_STACK", CORE_2_INDEX, 0x2800, 368},
    { "GENERAL_TIMER_STACK", CORE_2_INDEX, 0x2980, 72},
    { "PROCESSING7_STACK", CORE_2_INDEX, 0x2a00, 368},
    { "CPU_TX_0_STACK", CORE_2_INDEX, 0x3200, 192},
    { "CPU_TX_1_STACK", CORE_2_INDEX, 0x3300, 192},
    { "CPU_RECYCLE_STACK", CORE_2_INDEX, 0x3860, 32},
    { "CPU_FPM_BUFMNG_RELEASE_STACK", CORE_3_INDEX, 0x480, 128},
    { "PROCESSING0_STACK", CORE_3_INDEX, 0x2200, 368},
    { "DHD_TIMER_STACK", CORE_3_INDEX, 0x23e0, 32},
    { "PROCESSING1_STACK", CORE_3_INDEX, 0x2400, 368},
    { "DHD_TX_POST_UPDATE_FIFO_STACK", CORE_3_INDEX, 0x25e0, 32},
    { "PROCESSING2_STACK", CORE_3_INDEX, 0x2600, 368},
    { "PROCESSING3_STACK", CORE_3_INDEX, 0x2800, 368},
    { "PROCESSING4_STACK", CORE_3_INDEX, 0x2a00, 368},
    { "PROCESSING5_STACK", CORE_3_INDEX, 0x2c00, 368},
    { "PROCESSING6_STACK", CORE_3_INDEX, 0x2e00, 368},
    { "PROCESSING7_STACK", CORE_3_INDEX, 0x3000, 368},
    { "DHD_TX_POST_0_STACK", CORE_3_INDEX, 0x3300, 144},
    { "DHD_TX_POST_1_STACK", CORE_3_INDEX, 0x3400, 144},
    { "UPDATE_FIFO_STACK", CORE_4_INDEX, 0xac0, 64},
    { "TX_TASK_0_STACK", CORE_4_INDEX, 0xf00, 160},
    { "PROCESSING0_STACK", CORE_4_INDEX, 0x1a00, 368},
    { "PROCESSING1_STACK", CORE_4_INDEX, 0x1c00, 368},
    { "DIRECT_FLOW_STACK", CORE_4_INDEX, 0x1d80, 128},
    { "PROCESSING2_STACK", CORE_4_INDEX, 0x1e00, 368},
    { "PROCESSING3_STACK", CORE_4_INDEX, 0x2a00, 368},
    { "GENERAL_TIMER_STACK", CORE_4_INDEX, 0x3380, 72},
    { "WAN_EPON_STACK", CORE_5_INDEX, 0x1080, 128},
    { "UPDATE_FIFO_STACK", CORE_5_INDEX, 0x1740, 64},
    { "WAN_STACK", CORE_5_INDEX, 0x2500, 160},
    { "EPON_UPDATE_FIFO_STACK", CORE_5_INDEX, 0x25a0, 32},
    { "REPORTING_STACK", CORE_5_INDEX, 0x27e0, 32},
    { "GENERAL_TIMER_STACK", CORE_5_INDEX, 0x2d80, 72}
};
