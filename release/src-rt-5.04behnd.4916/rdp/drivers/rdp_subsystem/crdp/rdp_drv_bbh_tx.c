/*
    <:copyright-BRCM:2015:DUAL/GPL:standard

       Copyright (c) 2015 Broadcom
       All Rights Reserved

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
//#define DO_NOT_USE_DPI_PARAMS
#include "rdp_drv_olt_cpe_compat.h"
#include "rdp_drv_bbh_tx.h"
#include "rdp_drv_qm.h"
#include "rdp_platform.h"
#include "hw_defs.h"
#include "rdd_image_macros.h"
#include "xrdp_drv_crdp_ds_cmn_bbh_tx_ag.h"
#include "xrdp_drv_crdp_egr_bbh_tx_ag.h"
extern uintptr_t xrdp_virt2phys(const ru_block_rec *ru_block, uint8_t addr_idx);

dev_log_id log_id_bbh_tx;

#ifdef ENABLE_CLI
extern bcmcli_entry *debug_cli_dir;         /* Pointer to CLI command parent directory */
static bcmcli_entry *debug_bbh_tx_cli_dir;  /* Pointer to CLI command directory */
#endif

static int drv_bbh_tx_read_indirect_debug_register(uint8_t bbh_id, bbh_tx_indirect_debug_registers_t debug_sel, uint32_t addr, uint32_t *data);

#define EGRESS_NUM_BBHTX ONU_NUM_BBHTX
#define NBR_TX_GEMS_PER_PORT 8192


#define BBHTX_PER_PORT_PD_FIFO_POOL 256
/* fixed PD FIFO pool distribution between 8 DS ports of a BBHTX as a function of largest supported port rate and its target aggregation factor
   For DS:
   sum of all <= 256
   PON_speed  pd_size_ref(B) pd_size_expected(B) byteTH(B) PD_FIFO_SIZE   filling_level_ref filling_level_expected
   10G        256            236                 3750      28             52%               57%
   50G        512            637                 12500     36             68%               55%
*/
const uint16_t bbhtx_ds_fixed_pd_fifo_size_per_port[][5] = {
    {0},
    {256,},
    {128,128,},
    {88,88,80},
    {64,64,64,64,},
    {56, 48, 56, 48, 48},
};


const uint16_t num_ports_per_bbh_gsu_idx[8] = {
    5,5,5,5,5,1,3,0
};

    

/* prepartition BBH TX PD FIFO pool amongst all active ports
   register to be coded as (actual size - 1)
   note: inactive ports having register value of 0 are consuming 1 PD */
static int _bbh_tx_calc_pd_fifo_size_per_port(int total_port, int local_bbh_tx_port_idx)
{
    return bbhtx_ds_fixed_pd_fifo_size_per_port[total_port][local_bbh_tx_port_idx];
}

bcmos_errno drv_bbh_tx_init(dpi_params_t *dpi_params)
{
    bcmos_errno rc = BCM_ERR_OK;
    int bbh_tx_id;
    int num_bbh_idx = EGRESS_NUM_BBHTX;
    int num_ports_per_bbh[EGRESS_NUM_BBHTX] = { 5, 1, 3 };
    
    log_id_bbh_tx = bcm_dev_log_id_register("bbh_tx_log", DEV_LOG_LEVEL_INFO, DEV_LOG_ID_TYPE_BOTH);

    for (bbh_tx_id = 0; bbh_tx_id < num_bbh_idx; bbh_tx_id++)
    {
        int num_bbh_ports = num_ports_per_bbh[bbh_tx_id];
        int i;
        int bbh_tx_pd_fifo_pool = 0;
        uint16_t gem_init_mask = 0, gem_init_done_mask = 0;

        /* preconfigure BBH TX PD FIFO sizes */
        for (i = 0; i < num_bbh_ports; i++)
        {
            int pd_fifo_size_per_port = _bbh_tx_calc_pd_fifo_size_per_port(num_bbh_ports, i);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pdsize_set(bbh_tx_id, i, MAX(0, pd_fifo_size_per_port - 1));
            bbh_tx_pd_fifo_pool += pd_fifo_size_per_port;

            /* FIXME gemmask init need to be reviewed */
            gem_init_mask |= (1 << (2 * i + (bbh_tx_id == 1 ?  0 : 1))); /* all-zero for DS PON, all-one for US non-PON */
            gem_init_done_mask |= (3 << (2*i));
        }

        assert(bbh_tx_pd_fifo_pool == BBHTX_PER_PORT_PD_FIFO_POOL);

#if 0 /* todo - only for PON */
#if !defined(SIMULATION_BUILD) && !defined(CONFIG_BCM_QEMU_SIM)
        /* reset gem table to all-zero for DS PON, all-one for US non-PON, for each BBH TX block */
        {
            uint16_t init = gem_init_mask;
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_gem_en_init_set(bbh_tx_id, gem_init_mask);
            while ((init & gem_init_done_mask) && (rc == BCM_ERR_OK))
            {
                bcmos_usleep(1*BCM_HW_POLL_INTERVAL_US);
                rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_gem_en_init_get(bbh_tx_id, &init);
            }
        }
#endif

        /* enable "GEM 0" for all non-PON ports - disabled as not sufficient for e.g. CPU port and replaced by all-one init for non-PON ports above */
        if (0)  /* disabled but keep the code for later experimations */
        {
            for (i = 0; i < num_bbh_ports; i++)
            {
                rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_mac_flow_en_table_gem_en_set(bbh_tx_id, (0 + i * NBR_TX_GEMS_PER_PORT) / 32, 1);
            }
        }
#endif

        /* disable auto otf credits */
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_autootfcredits_set(bbh_tx_id, 0);
        {
#define HN_SIZE 64
#define BUF_1024 3
#define BUF_2048 4
#ifdef DO_NOT_USE_DPI_PARAMS
            int token_size =  BUF_1024;
#else
            int token_size =  BUF_1024;
            if (dpi_params->fpm_buf_size == 1024)
            {
                token_size = BUF_1024;
            }
            else if (dpi_params->fpm_buf_size == 2048)
            {
                token_size = BUF_2048;
            }
            else
            {
                BDMF_TRACE_ERR("BBHTX: non supported buff size (%i)\n", dpi_params->fpm_buf_size);
                rc = BDMF_ERR_NOT_SUPPORTED;
            }
#endif
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_ddrcfg_tx_set(bbh_tx_id, token_size, token_size, HN_SIZE);
        }
        
        {
            crdp_egr_bbh_tx_common_configurations_sbpmcfg sbpm_cfg = {};
            /* Note: buf_size = 0 => 256B per buffer */
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_sbpmcfg_get(bbh_tx_id, &sbpm_cfg);
            sbpm_cfg.second_bn_dis = 1;
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_sbpmcfg_set(bbh_tx_id, &sbpm_cfg);
        }

        {
            uint8_t ubus_responder_idx = 0;
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_reorderfifosize_set(bbh_tx_id, ubus_responder_idx, 0x80);
        }
        
        {
#ifdef DO_NOT_USE_DPI_PARAMS
            /* avaialble DDR on emulator is 
               0x00_0000_0000
               0x00_7fff_ffff
               => 2GB

               0x01_0000_0000
               0x02_7fff_ffff
               => 6 GB 

               With Ben's test_becnh, no clash with Arm...
            */
            uint64_t ddr_address_qm0 =  0x00000000; /* FIXME FPM_DDR_BASE_ADDRESS + FPM_FPMINI_SIZE; */
#else
            uint64_t ddr_address_qm0 = dpi_params->rdp_ddr_pkt_base_phys;
#endif
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_tmbasel_set(bbh_tx_id, QM_DS, (uint32_t)ddr_address_qm0);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_tmbaseh_set(bbh_tx_id, QM_DS, (uint32_t)(ddr_address_qm0>>32));
        }
        

        {
            uint64_t ddr_fpmini_address_qm0 =  0x200000000; /* FIXME FPM_DDR_BASE_ADDRESS; */
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_ddrfpminibasel_set(bbh_tx_id, QM_DS, (uint32_t)ddr_fpmini_address_qm0);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_ddrfpminibaseh_set(bbh_tx_id, QM_DS, (uint32_t)(ddr_fpmini_address_qm0>>32));
        }
        
        {
            /* FIXME need to be retrieved from HW config and common with QM */
            /* int epsram_index = NUM_OF_INGRESS_LAYOUT_BLOCKS*NUM_OF_CHANNELS_PER_INGRESS*2;*/
            int epsram_index = NUM_OF_INGRESS_LAYOUT_BLOCKS*NUM_OF_CHANNELS_PER_INGRESS*2;
            uint64_t psram_addr = xrdp_virt2phys(&RU_BLK(PSRAM_MEM), epsram_index);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_tmbasel_set(bbh_tx_id, 2, (uint32_t)psram_addr);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_tmbaseh_set(bbh_tx_id, 2, (uint32_t)(psram_addr>>32));
        }
        

#if 0 /* recommended by Tal =>disable address spreader */
        {
            crdp_egr_bbh_tx_common_configurations_addr_spreader addr_spreader = {
                .num_active_dram = 2,
                .en_ddr = BCMOS_TRUE,
                .en_epsr = BCMOS_TRUE
            };
            ag_drv_crdp_egr_bbh_tx_common_configurations_addr_spreader_set(bbh_tx_id, &addr_spreader);
        }
#endif
    }

    return rc;
}

#define BBHTX_BYTE_TH_DEFAULT  (3750)  /* 3us*10Gbps = 3750 bytes (was increased from 2 to accomodate deep GSU trees = large roundtrip */
#define BBHTX_BYTE_TH_DEFAULT_50G (12500) /* 2us*50Gbps = 12500 bytes */

static uint32_t _bbh_tx_calc_pd_byte_th(rdpa_speed_type port_speed)
{
    uint32_t pd_byte_th;
    if (port_speed == rdpa_speed_25g || port_speed == rdpa_speed_50g)
    {
        pd_byte_th = BBHTX_BYTE_TH_DEFAULT_50G;
    }
    else
    {
        pd_byte_th = BBHTX_BYTE_TH_DEFAULT;
    }
    return pd_byte_th;
}


/*
    In general, it's bad to have too long tx task, where the GSU is handling a lot of PD's in one go,
    since it makes the processing very bursty.
    But, to reach the absolute max PPS throughput for the overall tx process, you need to
    absorb the fixed cost of the BB message overhead over more PDs - we do this only for
    50G PON, 200G and 400G NNI, where the RNR is less of a limiting factor (1 RNR for 1 GSU)
*/

#define BBHTX_MAX_PD_TH_LOW     1
#define BBHTX_MAX_PD_TH_DEFAULT 4
#define BBHTX_MAX_PD_TH_HIGH    8

static uint16_t _bbh_tx_calc_max_pd_th(tm_hw_info* hw_info, rdpa_speed_type port_speed)
{
    // LOW -> mimic updatefifo_setting in drv_tm_tree.c
    return BBHTX_MAX_PD_TH_DEFAULT;
}

static uint8_t _map_bcmolt_rdp_mac_type_to_bbh_tx_mac_type(bcmolt_rdp_mac_type_e mac_type)
{
    return (mac_type == BCMOLT_RDP_MAC_TYPE_E_GPON ? BBHTX_MAC_TYPE_GPON :
            mac_type == BCMOLT_RDP_MAC_TYPE_E_XGPON || mac_type == BCMOLT_RDP_MAC_TYPE_E_GSPON ? BBHTX_MAC_TYPE_XGPON_ONU /* fake HSP by using always BBHTX_MAC_TYPE_HSP_ONU iso BBHTX_MAC_TYPE_XGPON_ONU */ :
            mac_type == BCMOLT_RDP_MAC_TYPE_E_HSP ? BBHTX_MAC_TYPE_HSP_ONU :
            mac_type == BCMOLT_RDP_MAC_TYPE_E_EPON ? BBHTX_MAC_TYPE_EPON_1G_10G_ONU :
            mac_type == BCMOLT_RDP_MAC_TYPE_E_QM ? BBHTX_MAC_TYPE_QM :
            mac_type == BCMOLT_RDP_MAC_TYPE_E_NNI || mac_type == BCMOLT_RDP_MAC_TYPE_E_XFI ? BBHTX_MAC_TYPE_NNI :
            mac_type == BCMOLT_RDP_MAC_TYPE_E_SYSPORT ? BBHTX_MAC_TYPE_TRAP_GPON :
            mac_type == BCMOLT_RDP_MAC_TYPE_E_AE ? BBHTX_MAC_TYPE_AE :
            mac_type == BCMOLT_RDP_MAC_TYPE_E_REPROC ? BBHTX_MAC_TYPE_REPROC :
            mac_type == BCMOLT_RDP_MAC_TYPE_E_ONU || mac_type == BCMOLT_RDP_MAC_TYPE_E_ONU_TX ? BBHTX_MAC_TYPE_HSP_ONU : BBHTX_MAC_TYPE_UNKNOWN);
}

static bcmos_bool _map_bcmolt_rdp_mac_type_to_remeh(bcmolt_rdp_mac_type_e mac_type)
{
    /* note: per VLSI, redundant field for sysport (always kept), NNI (always removed), PON (always removed) - only used for REPROC */
    return (mac_type == BCMOLT_RDP_MAC_TYPE_E_REPROC ? BCMOS_TRUE : (mac_type == BCMOLT_RDP_MAC_TYPE_E_SYSPORT ? BCMOS_FALSE : BCMOS_TRUE));
}

static bcmos_errno _bbh_tx_port_configure_otf_credits_for_ddr(int abs_bbh_tx_chan_idx, int local_bbh_tx_port_idx, rdpa_speed_type port_speed)
{
    bcmos_errno rc;
    uint16_t ddr_otf_bytes;
    uint16_t ddr_otf_cmds;

    switch (port_speed)
    {
        case rdpa_speed_none:
            ddr_otf_bytes = 0;
            ddr_otf_cmds = 0;
            break;
        case rdpa_speed_100m:
        case rdpa_speed_1g:
        case rdpa_speed_2_5g:
        case rdpa_speed_5g:
        case rdpa_speed_10g:
            ddr_otf_bytes = 32;
            ddr_otf_cmds = 8;
            break;
        case rdpa_speed_25g:
            ddr_otf_bytes = 32*2;
            ddr_otf_cmds = 8*2;
            break;
        case rdpa_speed_50g:
            ddr_otf_bytes = 32*4;
            ddr_otf_cmds = 8*4;
            break;
        default:
            ddr_otf_bytes = 0xFFFF;
            ddr_otf_cmds = 0xFFFF;
    }

    assert(ddr_otf_bytes != 0xFFFF && ddr_otf_cmds != 0xFFFF);

    rc = ag_drv_crdp_egr_bbh_tx_per_port_configurations_otfbytes_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, ddr_otf_bytes, 0, 0);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_otfcmd_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, ddr_otf_cmds, 0, 0);

    return rc;
}

static bcmos_errno drv_bbh_tx_tcont_profile_set(int abs_bbh_tx_chan_idx, int profile_index, int fifo_size, int num_pd_per_request, int byte_th)
{
    bcmos_errno rc;
    uint8_t byte_th_en = 0, pd_th_en = 0, dis_fe_sf = 0;

    rc = ag_drv_crdp_egr_bbh_tx_per_port_configurations_pdsize_set(abs_bbh_tx_chan_idx, profile_index, fifo_size-1); 
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pdwkuph_set(abs_bbh_tx_chan_idx, profile_index, fifo_size-num_pd_per_request);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_max_pd_th_set(abs_bbh_tx_chan_idx, profile_index, num_pd_per_request);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_set(abs_bbh_tx_chan_idx, profile_index, byte_th/8);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_get(abs_bbh_tx_chan_idx, &byte_th_en, &pd_th_en, &dis_fe_sf);
    byte_th_en |= (1<<profile_index);
    pd_th_en |= (1<<profile_index);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_set(abs_bbh_tx_chan_idx,  byte_th_en,  pd_th_en, dis_fe_sf);
    return rc;
}


bcmos_errno drv_bbh_tx_common_pdrnrcfg(int abs_bbh_tx_chan_idx, int local_bbh_tx_port_idx, tm_hw_info* hw_info, int gsu_idx, rdpa_speed_type port_speed, bcmos_bool multi_tcont, bcmos_bool reset)
{
    int rnr_abs_index = TM_RNR_IDX_FROM_GSU_IDX(gsu_idx);
    int rnr_image = GET_TM_RUNNER_IMAGE(rnr_abs_index);
    int rnr_relative_idx = TM_RNR_RELATIVE_IDX_FROM_GSU_IDX(gsu_idx);
    int task_idx = GET_TRANSMIT_TASK_ID(rnr_image, rnr_relative_idx);
    int sram_address  = (intptr_t)(GET_OFFSET_BBHTX_WAKE_UP(rnr_image, rnr_relative_idx)>>3);
    uint8_t byte_th_en = 0, pd_th_en = 0, dis_fe_sf;

    bcmos_errno rc;

    if (reset)
    {
        rc = ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_get(abs_bbh_tx_chan_idx, &byte_th_en, &pd_th_en, &dis_fe_sf);
        byte_th_en &= ~(1<<local_bbh_tx_port_idx);
        pd_th_en &= ~(1<<local_bbh_tx_port_idx);
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_set(abs_bbh_tx_chan_idx,  byte_th_en,  pd_th_en, dis_fe_sf);
    }
    else
    {
        uint16_t max_pd_th = _bbh_tx_calc_max_pd_th(hw_info, port_speed);
        uint32_t pd_byte_th = _bbh_tx_calc_pd_byte_th(port_speed);
        int pd_fifo_size_per_port = _bbh_tx_calc_pd_fifo_size_per_port( num_ports_per_bbh_gsu_idx[gsu_idx], local_bbh_tx_port_idx);

        rc = ag_drv_crdp_egr_bbh_tx_common_configurations_pdrnrcfg_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, sram_address, task_idx, BB_ID_TM_RNR(rnr_abs_index));

        if (abs_bbh_tx_chan_idx == BBHTX_ID_WAN)  /* multi t-cont mode for BBHTX[1]=WAN */
        {
            crdp_egr_bbh_tx_common_configurations_general_cfg cfg;
            ag_drv_crdp_egr_bbh_tx_common_configurations_general_cfg_get(abs_bbh_tx_chan_idx, &cfg);
            cfg.multi_tcont = 1;
            cfg.takedflt = 0;
            if (!multi_tcont)
                cfg.disfecrdtchk = 1; /* only disable in case of single port :
                                         AE and BBHTX_copy */
            ag_drv_crdp_egr_bbh_tx_common_configurations_general_cfg_set(abs_bbh_tx_chan_idx, &cfg);

            {
                /*
                  WAN BBHTX is has 16K PD's (256 for all others)
                  no need to worry about how to split.
                  Control of effective buffer size will happen through byte_th.
                  Control of flow through num_pd_per_request.                   
                */
                crdp_egr_bbh_tx_per_port_configurations_qprof per_port_configurations_qprof = { .q0 = 0, .q1 = 0, .q2 = 0, .q3 = 0, .q4 = 0, .q5 = 0, .q6 = 0, .q7 = 0};
                int tcont_index;
                /* profile 0 */ 
                drv_bbh_tx_tcont_profile_set(abs_bbh_tx_chan_idx, 0, 256, 4, 12500); /* fifo_size=256, num_pd_per_request=4, byte_th = 12500 = 2us at 50G */
              
                /* now assign a profile to every T-CONTs */           
                for (tcont_index = 0; tcont_index <= 33; tcont_index+=8)
                    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_qprof_set(abs_bbh_tx_chan_idx, tcont_index/8 , &per_port_configurations_qprof);            
            }
        }
        else
        {
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pdwkuph_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, MAX(pd_fifo_size_per_port - max_pd_th, 0));
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_max_pd_th_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, max_pd_th);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, MIN(65535, pd_byte_th/8) /* 8-byte granularity */);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_get(abs_bbh_tx_chan_idx, &byte_th_en, &pd_th_en, &dis_fe_sf);
            byte_th_en |= (1<<local_bbh_tx_port_idx);
            pd_th_en |= (1<<local_bbh_tx_port_idx);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_set(abs_bbh_tx_chan_idx,  byte_th_en,  pd_th_en, dis_fe_sf);
        }

        #if 0
        if (rnr_image != IMAGE_TM_DS) /* PFC task not available on IMAGE_TM_DS */
        {
            int pfc_task_idx = GET_PFC_TASK_ID(rnr_image);
            int pfc_sram_address  = (intptr_t)(GET_OFFSET_BBHTX_PFC_WAKE_UP(rnr_image, rnr_relative_idx)>>3);
            uint16_t fc_stblfilter;
            bcmos_bool fc_en;
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_fcrnrcfg_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, pfc_sram_address, pfc_task_idx, BB_ID_TM_RNR(rnr_abs_index));
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_fccfg_get(abs_bbh_tx_chan_idx, &fc_stblfilter, &fc_en);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_fccfg_set(abs_bbh_tx_chan_idx, fc_stblfilter, BCMOS_TRUE);
        }
        #endif
    }
    return rc;
}

bcmos_errno drv_bbh_tx_pdrnrcfg_absq(int abs_bbh_tx_chan_idx, int local_bbh_tx_port_idx, int rnr_bb_id, bcmos_bool reset, int task_idx, int sram_address_abs)
{
    int sram_address  = (intptr_t)(sram_address_abs>>3);
    uint8_t q;

    bcmos_errno rc;
    
    if (abs_bbh_tx_chan_idx != BBHTX_ID_REPROC || local_bbh_tx_port_idx != BBHTX_2_CHANNEL_ABS)
      rc = BCM_ERR_NOT_SUPPORTED;
    else
      rc = BCM_ERR_OK;
    
    rc = rc ? rc : drv_bbh_tx_common_pdrnrcfg_nogsu(abs_bbh_tx_chan_idx,
                                          local_bbh_tx_port_idx,
                                          rnr_bb_id,
                                          0 /*reset*/,
                                          task_idx,
                                          sram_address_abs);

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_absrnrcfg_set(abs_bbh_tx_chan_idx /* bbh_tx_id */,
                                                                              sram_address /*BBHTX_ABS_WAKE_UP_BB_MSG_STRUCT wkpaddr - to be set if PD_ABS_TO_BBHTX_STRUCT->wakeup = 1*/, 
                                                                              task_idx /*task*/, 
                                                                              rnr_bb_id /*bbsrcid*/, 
                                                                              0 /*ptrrst*/);
    ag_drv_crdp_egr_bbh_tx_per_port_configurations_absq_get(abs_bbh_tx_chan_idx, &q);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_absq_set(abs_bbh_tx_chan_idx /* bbh_tx_id */, 
                                                                                   q |(1<<local_bbh_tx_port_idx) /*q*/);
    return rc;
}


bcmos_errno drv_bbh_tx_pdrnrcfg_cso(int abs_bbh_tx_chan_idx, int local_bbh_tx_port_idx, int rnr_bb_id, bcmos_bool reset, int task_idx, int sram_address_abs)
{
    uint8_t checksum_reg;
    bcmos_errno rc;

    rc =  drv_bbh_tx_common_pdrnrcfg_nogsu(abs_bbh_tx_chan_idx /*abs_bbh_tx_chan_idx*/,
                                           local_bbh_tx_port_idx /*local_bbh_tx_port_idx*/,
                                           rnr_bb_id /*rnr_bb_id*/,
                                           0 /*reset*/,
                                           task_idx /*task_idx*/,
                                           sram_address_abs /*sram_address_abs*/);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_checksumq_get(abs_bbh_tx_chan_idx, &checksum_reg);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_checksumq_set(abs_bbh_tx_chan_idx, (1<<local_bbh_tx_port_idx) | checksum_reg);
    
    return rc;
}

bcmos_errno drv_bbh_tx_common_pdrnrcfg_nogsu(int abs_bbh_tx_chan_idx, int local_bbh_tx_port_idx, int rnr_bb_id, bcmos_bool reset, int task_idx, int sram_address_abs)
{
    int sram_address  = (intptr_t)(sram_address_abs>>3);
    uint8_t byte_th_en = 0, pd_th_en = 0, dis_fe_sf = 0;
    bcmos_errno rc;

    if (reset)
    {
        rc = ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_get(abs_bbh_tx_chan_idx, &byte_th_en, &pd_th_en, &dis_fe_sf);
        byte_th_en &= ~(1<<local_bbh_tx_port_idx);
        pd_th_en &= ~(1<<local_bbh_tx_port_idx);
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_set(abs_bbh_tx_chan_idx,  byte_th_en,  pd_th_en, dis_fe_sf);
    }
    else
    {
        rc = ag_drv_crdp_egr_bbh_tx_common_configurations_pdrnrcfg_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, sram_address, task_idx, rnr_bb_id);
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pdsize_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, 0xff);
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pdwkuph_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, 4);
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_max_pd_th_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx,4);
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, 16000 /* 8-byte granularity */);
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_get(abs_bbh_tx_chan_idx, &byte_th_en, &pd_th_en, &dis_fe_sf);
        byte_th_en |= (1<<local_bbh_tx_port_idx);
        pd_th_en |= (1<<local_bbh_tx_port_idx);
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_set(abs_bbh_tx_chan_idx,  byte_th_en,  pd_th_en, dis_fe_sf);
    }

    return rc;
}

/* default config from simulator */
#define TEST_RING_FIFO_SIZE 32
#define TEST_PD_LIMIT 4
bcmos_errno drv_bbh_tx_cpu_interface_cfg(int abs_bbh_tx_chan_idx, int local_bbh_tx_port_idx, int gsu_idx)
{
    bcmos_errno rc;
    int tm_rnr_index = TM_RNR_IDX_FROM_GSU_IDX(gsu_idx);
    int rnr_image = GET_TM_RUNNER_IMAGE(tm_rnr_index);
    int rnr_relative_idx = TM_RNR_RELATIVE_IDX_FROM_GSU_IDX(gsu_idx);
    int task_idx = GET_TRANSMIT_TASK_ID(rnr_image, rnr_relative_idx);
    int sram_address  = (intptr_t)(GET_OFFSET_BBHTX_WAKE_UP(rnr_image, rnr_relative_idx)>>3);
    int ring_idx = local_bbh_tx_port_idx-BBHTX_2_CHANNEL_CPU0;

    rc = ag_drv_crdp_egr_bbh_tx_wakeup_acc_ringrnrcfg_set(abs_bbh_tx_chan_idx, sram_address, task_idx, BB_ID_TM_RNR(tm_rnr_index));
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_wakeup_acc_ringsize_set(abs_bbh_tx_chan_idx, ring_idx, TEST_RING_FIFO_SIZE-1);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_wakeup_acc_ringwkuph_set(abs_bbh_tx_chan_idx, ring_idx, TEST_RING_FIFO_SIZE-8);

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_wakeup_acc_ring_max_pd_th_set(abs_bbh_tx_chan_idx, ring_idx, TEST_PD_LIMIT);

    rc = rc ? rc :  ag_drv_crdp_egr_bbh_tx_wakeup_acc_ringempty_set(abs_bbh_tx_chan_idx, ring_idx, 1);
    rc = rc ? rc :  ag_drv_crdp_egr_bbh_tx_wakeup_acc_pd_wr_ptr_set(abs_bbh_tx_chan_idx, ring_idx, 0);
    rc = rc ? rc :  ag_drv_crdp_egr_bbh_tx_wakeup_acc_pd_rd_ptr_set(abs_bbh_tx_chan_idx, ring_idx, 0);

    return rc;
}

#define PERSISTENCY_COUNT 10

bcmos_errno drv_bbh_tx_port_configure(int abs_bbh_tx_chan_idx, int local_bbh_tx_port_idx, uint8_t channel_group_idx, rdpa_speed_type port_speed, bcmolt_rdp_mac_type_e mac_type, bcmos_bool reset, bcmos_bool full)
{
    bcmos_errno rc = BCM_ERR_OK;
    crdp_egr_bbh_tx_common_cfg_multibbhcfg common_cfg_multibbhcfg;
    int bbh_tx_multibbhcfg_mode = BBHTX_MULTIBBHCFG_DEFAULT_MODE;
    uint8_t internal_bbh_tx_mac_type;
    bcmos_bool remeh;
    
    /* check that bbh tx is empty in case of reset */
    if (reset)
    {
        uint16_t sn;
        uint8_t pd_fifo_empty = 0, pd_array_empty = 0, pfb_ing_empty = 0, fe_pd_empty = 0, fe_data_empty = 0, port_vld;
        int count = PERSISTENCY_COUNT;

        while (rc == BCM_ERR_OK && count)
        {
            rc = ag_drv_crdp_egr_bbh_tx_debug_counters_flush_info_get(abs_bbh_tx_chan_idx, &sn, &pd_fifo_empty, &pd_array_empty);
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_flush_info2_get(abs_bbh_tx_chan_idx, &pfb_ing_empty, &fe_pd_empty, &fe_data_empty, &port_vld);
            if (((pd_fifo_empty & pd_array_empty & pfb_ing_empty & fe_pd_empty & fe_data_empty) & (1 << local_bbh_tx_port_idx)) == 0)
                count = PERSISTENCY_COUNT;
            else
                count--;
            BCM_HW_USLEEP(1);
        }
    }

    /* limited flush/disable/enable */
    if (!full)
        return rc;

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_cfg_multibbhcfg_get(abs_bbh_tx_chan_idx, &common_cfg_multibbhcfg);
    common_cfg_multibbhcfg.mode = (channel_group_idx == 0 || reset ? bbh_tx_multibbhcfg_mode : BBHTX_SECONDARY_CHANNEL_MODE);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_cfg_multibbhcfg_set(abs_bbh_tx_chan_idx, &common_cfg_multibbhcfg);

    /* handle slave channels for 200G/400G BBH TX channel group */
    if (channel_group_idx > 0)
    {
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_pdrnrcfg_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, 0, 0, reset ? 0 : BB_ID_BBHTX(abs_bbh_tx_chan_idx - channel_group_idx));
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_multibbsrc_set(abs_bbh_tx_chan_idx - channel_group_idx, channel_group_idx - 1, reset ? 0 : BB_ID_BBHTX(abs_bbh_tx_chan_idx));

        /* [KV] Workaround for slave channels not reporting empty BBH TX FE FIFOs until bb transaction for first tx packet occurs.
           Tal B: in simulations we added a mechanism that initializes the credits counters on the first bb transaction.
           This mechanism should have been removed but it's still part of the design.
           Anyway, it can bypassed by configuring the credits up front. Then you will be able to see the flush info updated before traffic starts. */
        if (!reset)
        {
            uint8_t init;
            uint16_t min_pd, min_data;
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_fe_credits_get(abs_bbh_tx_chan_idx, &init, &min_pd, &min_data);
            init = 1;
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_fe_credits_set(abs_bbh_tx_chan_idx, init, min_pd, min_data);
            init = 0;
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_fe_credits_set(abs_bbh_tx_chan_idx, init, min_pd, min_data);
        }
    }

    internal_bbh_tx_mac_type = !reset ? _map_bcmolt_rdp_mac_type_to_bbh_tx_mac_type(mac_type) : BBHTX_MAC_TYPE_GPON;
    remeh = !reset ? _map_bcmolt_rdp_mac_type_to_remeh(mac_type) : BCMOS_FALSE;

    assert(internal_bbh_tx_mac_type != BBHTX_MAC_TYPE_UNKNOWN);

#ifdef OLT_ONU_SIM
    /* when working with WAN, we need a specific MAC_TYPE - this should
       actually come from an rdp port option */
    if (abs_bbh_tx_chan_idx==9)
        internal_bbh_tx_mac_type = 9; /* mandatory to get WAN us up and
                                       * running -- should be depending on
                                       * the configuration/cli */
#endif

    /* dont reset port 0 mac_type upon reset as other ports may rely on it */
    if (local_bbh_tx_port_idx != 0 || !reset)
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_mactype_set(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, internal_bbh_tx_mac_type, remeh);

    /* make sure to align port 0 mac_type when configuring port !=0 */
    if (local_bbh_tx_port_idx != 0 && !reset)
    {
        uint8_t bbh_tx_port_0_mac_type = 0;
        bcmos_bool bbh_tx_port_0_remeh;
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_mactype_get(abs_bbh_tx_chan_idx, 0, &bbh_tx_port_0_mac_type, &bbh_tx_port_0_remeh);
        if (bbh_tx_port_0_mac_type != internal_bbh_tx_mac_type)
        {
            BCM_LOG_TM(DEV_LOG_LEVEL_INFO, log_id_bbh_tx, "BBH-TX port 0 mac_type (%d) is different from port mac_type (%d)\n", bbh_tx_port_0_mac_type, internal_bbh_tx_mac_type);
            if ((internal_bbh_tx_mac_type == BBHTX_MAC_TYPE_NNI) || (internal_bbh_tx_mac_type == BBHTX_MAC_TYPE_EPON_1G_10G_ONU) || (internal_bbh_tx_mac_type == BBHTX_MAC_TYPE_AE)
                   || ((internal_bbh_tx_mac_type == BBHTX_MAC_TYPE_XGPON_ONU) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_GPON))
                   || ((internal_bbh_tx_mac_type == BBHTX_MAC_TYPE_GPON) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_XGPON_ONU))
                   || ((internal_bbh_tx_mac_type == BBHTX_MAC_TYPE_REPROC) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_NNI) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_TRAP_GPON) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_TRAP_EPON))
                   || ((internal_bbh_tx_mac_type == BBHTX_MAC_TYPE_NNI) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_REPROC) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_TRAP_GPON) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_TRAP_EPON))
                   || ((internal_bbh_tx_mac_type == BBHTX_MAC_TYPE_TRAP_GPON) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_NNI) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_REPROC) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_TRAP_EPON))
                   || ((internal_bbh_tx_mac_type == BBHTX_MAC_TYPE_TRAP_EPON) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_NNI) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_TRAP_GPON) && (bbh_tx_port_0_mac_type != BBHTX_MAC_TYPE_REPROC)))
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_common_configurations_mactype_set(abs_bbh_tx_chan_idx, 0, internal_bbh_tx_mac_type, remeh);
        }
    }

    if (mac_type == BCMOLT_RDP_MAC_TYPE_E_NNI)
    {
        /* disable store and forward to FE buffer for NNI */
        uint8_t byte_th_en = 0, pd_th_en, dis_fe_sf = 0;
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_get(abs_bbh_tx_chan_idx, &byte_th_en, &pd_th_en, &dis_fe_sf);
        if (reset)
        {
            dis_fe_sf &= ~(1 << local_bbh_tx_port_idx);
        }
        else
        {
            dis_fe_sf |= (1 << local_bbh_tx_port_idx);
        }
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_per_port_configurations_pd_byte_th_en_set(abs_bbh_tx_chan_idx, byte_th_en, pd_th_en, dis_fe_sf);
    }

    /* configure OTF bytes and commands for DDR as a function of port speed */
    rc = rc ? rc : _bbh_tx_port_configure_otf_credits_for_ddr(abs_bbh_tx_chan_idx, local_bbh_tx_port_idx, (reset ? rdpa_speed_none : port_speed));

    return rc;
}

bcmos_errno drv_bbh_tx_cli_sanity_get(bcmcli_session *session, const bcmcli_cmd_parm parm[], uint16_t nParms)
{
    uint8_t bbh_tx_id;
    bcmos_errno rc = BCM_ERR_OK;
    uint16_t val, val2;

    for (bbh_tx_id = 0; bbh_tx_id < RU_BLK_CNT(CRDP_EGR_BBH_TX); bbh_tx_id++)
    {
        rc = ag_drv_crdp_egr_bbh_tx_debug_counters_pddrop_get(bbh_tx_id, &val);
        if (!rc && val)
        {
            bcmcli_print(session, "\n[Error] bbh_tx_id %d ; pddrop: %d\n\r", bbh_tx_id, val);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_getnextnull_get(bbh_tx_id, &val);
        if (!rc && val)
        {
            bcmcli_print(session, "\n[Error] bbh_tx_id %d ; getnextnull: %d\n\r", bbh_tx_id, val);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_getnextdrop_get(bbh_tx_id, &val);
        if (!rc && val)
        {
            bcmcli_print(session, "\n[Error] bbh_tx_id %d ; getnextdrop: %d\n\r", bbh_tx_id, val);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_inputfifodrop_get(bbh_tx_id, &val);
        if (!rc && val)
        {
            bcmcli_print(session, "\n[Error] bbh_tx_id %d ; inputfifodrop: %d\n\r", bbh_tx_id, val);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_ecnlenerr_get(bbh_tx_id, &val, &val2);
        if (!rc && val)
        {
            bcmcli_print(session, "\n[Error] bbh_tx_id %d ; ecnlenerr: cnt1 %d, cnt2 %d\n\r", bbh_tx_id, val, val2);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_ecnmarkerr_get(bbh_tx_id, &val, &val2);
        if (!rc && val)
        {
            bcmcli_print(session, "\n[Error] bbh_tx_id %d ; ecnmarkerr: cnt1 %d, cnt2 %d\n\r", bbh_tx_id, val, val2);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_pd_eh_mismatch_get(bbh_tx_id, &val);
        if (!rc && val)
        {
            uint8_t port, pkt_num;
            uint16_t plen;
            rc = ag_drv_crdp_egr_bbh_tx_debug_counters_pd_eh_mismatch_data_get(bbh_tx_id, &port, &plen, &pkt_num);
            bcmcli_print(session, "\n[Error] bbh_tx_id %d ; [PD-EH mismatch] val: %d, port: %d, plen %d, pkt_num %d\n\r", bbh_tx_id, val, port, plen, pkt_num);
        }

        {
            bcmos_bool mac_flow, ctr_idx;
            uint8_t port;
            rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_outofrange_errors_get(bbh_tx_id, &mac_flow, &ctr_idx, &port);

            if (!rc && (mac_flow || ctr_idx))
            {
                bcmcli_print(session, "\n[Error] bbh_tx_id %d ; out of range error for port: %d: mac_flow %d, ctr_idx %d\n\r", bbh_tx_id, port, mac_flow, ctr_idx);
            }
        }

        if (bbh_tx_id == BBHTX_ID_WAN) /* only consider PON BBH TX */
        {
            uint32_t pkt_count, byte_count;
            int port = 0;
            /* FIXME : decides whether we need to go through all TCONT */
            {
                rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_gemdroppkt_get(bbh_tx_id, port, &pkt_count);
                rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_gemdropbytes_get(bbh_tx_id, port, &byte_count);

                if (!rc && (pkt_count || byte_count))
                {
                    bcmcli_print(session, "\n[Error] bbh_tx_id %d, port %d: gem pkt drop count: %d: gem byte drop count %d\n\r", bbh_tx_id, port, pkt_count, byte_count);
                }
            }
        }

    }
    return rc;
}

#ifdef ENABLE_CLI
/*================================  CLI =======================================*/
/*
    Directory: /dEbug/bbh_tx
    Commands: print_counters

    Examples:
       /debug/bbh_tx/print_counters 0 1   - Print counter of bbh_tx_id 0 channel 1
*/

/** Print counters of specified (bbh_id, channel_idx) entry
 * @param param[0] Input: bbh_tx_id
 * @param param[1] Input: channel_idx
 */
static bcmos_errno _cli_bbh_tx_nz_print_counters(bcmcli_session *session, const bcmcli_cmd_parm parm[], uint16_t nParms)
{
    bcmos_errno rc = 0;

    uint8_t bbh_tx_id = parm[0].value.number;
    uint32_t val32, val32_1;
    uint16_t val16, i;
    uint8_t val8;

    rc = ag_drv_crdp_egr_bbh_tx_debug_counters_txsram0pd_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "txsram0pd: %d\n\r", val32);
    }
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_txsram1pd_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "txsram1pd: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_txddrpd_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "txddrpd: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_pddrop_get(bbh_tx_id, &val16);
    if (!rc && val16)
    {
        bcmcli_print(session, "pddrop: %d\n\r", val16);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_getnextnull_get(bbh_tx_id, &val16);
    if (!rc && val16)
    {
        bcmcli_print(session, "getnextnull: %d\n\r", val16);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_getnextdrop_get(bbh_tx_id, &val16);
    if (!rc && val16)
    {
        bcmcli_print(session, "getnextdrop: %d\n\r", val16);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_inputfifodrop_get(bbh_tx_id, &val16);
    if (!rc && val16)
    {
        bcmcli_print(session, "inputfifodrop: %d\n\r", val16);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_sram0pkt_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "sram0pkt: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_sram1pkt_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "sram1pkt: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_txsram0byte_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "txsram0byte: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_txsram1byte_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "txsram1byte: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_ddrpkt_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "ddrpkt: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_txddrbyte_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "txddrbyte: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_disflowdroppkt_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "disabled flow drop pkt: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_disflowdropbyte_get(bbh_tx_id, &val32);
    if (!rc && val32)
    {
        bcmcli_print(session, "disabled flow drop byte: %d\n\r", val32);
    }

    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_pd_eh_mismatch_get(bbh_tx_id, &val16);
    if (!rc && val16)
    {
        bcmcli_print(session, "pd_eh_mismatch: %d\n\r", val16);
    }

    for (i = 0; i < 8; i++)
    {
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_bytesotfddr_get(bbh_tx_id, i, &val16);
        if (!rc && val16)
        {
            bcmcli_print(session, "ch %d, bytes_of_ddr: %d\n\r", i, val16);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_bytesotfepsram_get(bbh_tx_id, i, &val16);
        if (!rc && val16)
        {
            bcmcli_print(session, "ch %d, bytes_of_epsram: %d\n\r", i, val16);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_cmdotfddr_get(bbh_tx_id, i, &val8);
        if (!rc && val8)
        {
            bcmcli_print(session, "ch %d, cmd_of_ddr: %d\n\r", i, val8);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_cmdotfepsram_get(bbh_tx_id, i, &val8);
        if (!rc && val8)
        {
            bcmcli_print(session, "ch %d, cmd_of_epsram: %d\n\r", i, val8);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_gemdroppkt_get(bbh_tx_id, i, &val32);
        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_gemdropbytes_get(bbh_tx_id, i, &val32_1);
        if (!rc && val32)
        {
            bcmcli_print(session, "gemdrop [%d][%d]: %d\n\r", i, val32, val32_1);
        }

        rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_unifiedpkt_get(bbh_tx_id, i, &val32);
        if (!rc && val32)
        {
            bcmcli_print(session, "unifiedpkt [%d]: %d\n\r", i, val32);
        }
    }

    return rc;
}

/** bbh_tx directory under deBug. */
bcmos_errno rdp_drv_bbh_tx_debug_cli_init(void)
{
    if (debug_bbh_tx_cli_dir)
    {
        return BCM_ERR_OK;
    }

    debug_bbh_tx_cli_dir = bcmcli_dir_add(debug_cli_dir, "bbh_tx", "BBH_TX debug CLI commands", BCMCLI_ACCESS_DEBUG, NULL);
    BCMOS_CHECK_RETURN_ERROR(!debug_bbh_tx_cli_dir, BCM_ERR_INTERNAL);

    BCMCLI_MAKE_CMD(debug_bbh_tx_cli_dir, "print_counters_nz", "Print bbh tx none zero counter",
                    _cli_bbh_tx_nz_print_counters,
                    BCMCLI_MAKE_PARM("bbh_id", "BBH TX index", BCMCLI_PARM_UDECIMAL, 0)
                   );

    return BCM_ERR_OK;
}
#endif



int drv_bbh_tx_config_clock_autogate(bdmf_boolean auto_gate, uint8_t timer_val, bdmf_boolean keep_alive, bdmf_boolean wan_enabled)
{
    return 0;
}

#ifdef USE_BDMF_SHELL

    struct bdmfmon_enum_val bbh_tx_indirect_debug_enum_table[] = {
    {"PDSEL", PDSEL},
    {"PDVSEL", PDVSEL},
    {"PDEMPTYSEL", PDEMPTYSEL},
    {"PDFULLSEL", PDFULLSEL},
    {"PDBEMPTYSEL", PDBEMPTYSEL},
    {"PDFFWKPSEL", PDFFWKPSEL},
    {"FBN_0_SEL", FBN_0_SEL},
    {"FBNV_0_SEL", FBNV_0_SEL},
    {"FBNEMPTY_0_SEL", FBNEMPTY_0_SEL},
    {"FBNFULL_0_SEL", FBNFULL_0_SEL},
    {"GETNEXT_0_SEL", GETNEXT_0_SEL},
    {"GETNEXTV_0_SEL", GETNEXTV_0_SEL},
    {"GETNEXTEMPTY_0_SEL", GETNEXTEMPTY_0_SEL},
    {"GETNEXTFULL_0_SEL", GETNEXTFULL_0_SEL},
    {"FPM_0_FIFO_sel", FPM_0_FIFO_sel},
    {"SBPM_0_SEL", SBPM_0_SEL},
    {"FBNV_1_SEL", FBNV_1_SEL},
    {"FBNEMPTY_1_SEL", FBNEMPTY_1_SEL},
    {"GETNEXT_1_SEL", GETNEXT_1_SEL},
    {"FBNFULL_1_SEL", FBNFULL_1_SEL},
    {"GETNEXTV_1_SEL", GETNEXTV_1_SEL},
    {"GETNEXTEMPTY_1_SEL", GETNEXTEMPTY_1_SEL},
    {"GETNEXTFULL_1_SEL", GETNEXTFULL_1_SEL},
    {"FPM_1_SEL", FPM_1_SEL},
    {"SBPM_1_SEL", SBPM_1_SEL},
    {"FBN_1_SEL", FBN_1_SEL},
    {NULL, 0},
};

static int drv_bbh_tx_read_indirect_debug_register(uint8_t bbh_id, bbh_tx_indirect_debug_registers_t debug_sel, uint32_t addr, uint32_t *data)
{
    bdmf_error_t rc;
    crdp_egr_bbh_tx_debug_counters_swrden swrden = {};
    bdmf_boolean *swrden_p = (bdmf_boolean *)&swrden;
    swrden_p[debug_sel] = 1;

    /* set read address, vector and read the data */
    rc = ag_drv_crdp_egr_bbh_tx_debug_counters_swrdaddr_set(bbh_id, addr);
    rc = rc ? rc :ag_drv_crdp_egr_bbh_tx_debug_counters_swrden_set(bbh_id, &swrden);
    rc = rc ? rc :ag_drv_crdp_egr_bbh_tx_debug_counters_swrddata_get(bbh_id, data);
    return rc;
}

static int drv_bbh_tx_cli_indirect_register_get(bdmf_session_handle session, const bdmfmon_cmd_parm_t parm[], uint16_t n_parms)
{
    bbh_id_e bbh_id = parm[0].value.unumber;
    bbh_tx_indirect_debug_registers_t debug_reg = parm[1].value.unumber;
    uint32_t start_offset = parm[2].value.unumber;
    uint32_t end_offset = parm[3].value.unumber;
    uint32_t data;
    uint32_t i;
    bdmf_error_t rc = 0;
    bdmf_session_print(session, "reading debug indirect register %s (%d-%d)\n\r", bbh_tx_indirect_debug_enum_table[debug_reg].name, start_offset, end_offset);

    for (i = start_offset; i <= end_offset; i++)
    {
        rc = drv_bbh_tx_read_indirect_debug_register(bbh_id, debug_reg, i, &data);
        if (rc)
            return rc;
        bdmf_session_print(session, "(%d) : %d\n\r", i, data);
    }
    return rc;
}


static bdmfmon_handle_t bbh_dir;


static int drv_bbh_tx_cli_debug_counters_get(bdmf_session_handle session, const bdmfmon_cmd_parm_t parm[], uint16_t n_parms)
{
    bbh_id_e bbh_id = parm[0].value.unumber;
    bdmf_error_t rc = 0;

    uint32_t bytes_get;
    uint32_t unified_pkt;

    rc = ag_drv_crdp_egr_bbh_tx_debug_counters_unifiedpkt_get(0, bbh_id, &unified_pkt);
    rc = rc ? rc : ag_drv_crdp_egr_bbh_tx_debug_counters_unifiedbyte_get(0, bbh_id, &bytes_get);

    if (!rc)
    {
        bdmf_session_print(session, "BBH TX debug counters for port %d:\n\r", bbh_id);
        bdmf_session_print(session, "=====================================\n\r");
        bdmf_session_print(session, "packets:        %d\n\r", unified_pkt);
        bdmf_session_print(session, "bytes:          %d\n\r", bytes_get);
    }

    return rc;
}

#define TX_QEUEU_PAIRS 20
typedef struct {
    uint8_t egress_cnt[TX_QEUEU_PAIRS*2];
    uint8_t ingress_cnt[TX_QEUEU_PAIRS*2];
    uint8_t fifo_size [TX_QEUEU_PAIRS*2];
    uint8_t almostFull[8];
    uint8_t full[8];
    uint8_t empty[8];
} bbh_tx_occupancy_info_t;


static int drv_bbh_tx_cli_occupancy_get(bdmf_session_handle session, const bdmfmon_cmd_parm_t parm[], uint16_t n_parms)
{
    /* CRDP TODO */
    return 0;
}

void drv_bbh_tx_cli_init(bdmfmon_handle_t driver_dir)
{
    bbh_dir = ag_drv_crdp_egr_bbh_tx_cli_init(driver_dir);

#if defined(BCM_DSL_XRDP)
    BDMFMON_MAKE_CMD(bbh_dir, "debug_counter_get", "bbh tx counters", drv_bbh_tx_cli_debug_counters_get,
        BDMFMON_MAKE_PARM_ENUM("bbh_id", "bbh_id", bbh_id_enum_table, 0));
#else
    BDMFMON_MAKE_CMD(bbh_dir, "debug_counter_get", "bbh tx counters", drv_bbh_tx_cli_debug_counters_get,
        BDMFMON_MAKE_PARM("bbh_id", "bbh_id", BDMFMON_PARM_NUMBER, 0));
#endif
    BDMFMON_MAKE_CMD(bbh_dir, "sanity_get", "bbh tx counters", drv_bbh_tx_cli_sanity_get,
        BDMFMON_MAKE_PARM("bbh_id", "bbh_id", BDMFMON_PARM_NUMBER, 0));
    BDMFMON_MAKE_CMD(bbh_dir, "occupancy_get", "bbh tx occupancy", drv_bbh_tx_cli_occupancy_get,
        BDMFMON_MAKE_PARM("bbh_id", "bbh_id", BDMFMON_PARM_NUMBER, 0));
    BDMFMON_MAKE_CMD(bbh_dir, "indirect_register_get", "read indirect debug registers", drv_bbh_tx_cli_indirect_register_get,
        BDMFMON_MAKE_PARM("bbh_id", "bbh_id", BDMFMON_PARM_NUMBER, 0),
        BDMFMON_MAKE_PARM_ENUM("reg", "debug register", bbh_tx_indirect_debug_enum_table, 0),
        BDMFMON_MAKE_PARM("start_offset", "start offset", BDMFMON_PARM_NUMBER, 0),
        BDMFMON_MAKE_PARM("end_offset", "end offset", BDMFMON_PARM_NUMBER, 0));
}

void drv_bbh_tx_cli_exit(bdmfmon_handle_t driver_dir)
{
    if (bbh_dir)
    {
        bdmfmon_token_destroy(bbh_dir);
        bbh_dir = NULL;
    }
}

/******************************************************************************/
/*                                                                            */
/* Driver shell functions                                                     */
/*                                                                            */
/******************************************************************************/
/*
    cfg_get
    ag:
        pf_cfg_get (0_31 & group0_1)
        error_pm_counters
        pm_counters
*/
#endif /* USE_BDMF_SHELL */

