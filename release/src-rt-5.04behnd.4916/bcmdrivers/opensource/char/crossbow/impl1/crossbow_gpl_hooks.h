/*
  <:copyright-BRCM:2025:DUAL/GPL:standard

  Copyright (c) 2025 Broadcom 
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

/*
*******************************************************************************
* File Name  : crossbow_gpl_hooks.h
*
*******************************************************************************
*/

#ifndef __CROSSBOW_GPL_HOOKS_H__
#define __CROSSBOW_GPL_HOOKS_H__

/*******************************************************************************
 *
 * ETHERNET
 *
 *******************************************************************************/

#include <linux/nbuff.h>

typedef struct {
    uint8_t *pData;
    uint16_t data_len;
    uint8_t ingress_port;
    struct {
        uint8_t rx_csum_verified    : 4;
        uint8_t group_fwd_exception : 4;
    };
} crossbow_gpl_rxq_entry_t;

typedef struct {
    pNBuff_t pNBuff;
    uint16_t egress_port;
    uint16_t egress_queue;
} crossbow_gpl_txq_entry_t;

typedef struct {
    uint32_t size;
    uint32_t level;
    uint32_t discards;
} crossbow_gpl_rxq_stats_t;

typedef struct {
    uint32_t size;
    uint32_t level;
} crossbow_gpl_txq_stats_t;

typedef struct {
    uint32_t size;
    uint32_t level;
    uint32_t bp_count;
} crossbow_gpl_rcq_stats_t;

typedef struct {
    crossbow_gpl_rxq_stats_t rxq[CROSSBOW_RXQ_MAX];
    crossbow_gpl_txq_stats_t txq;
    crossbow_gpl_rcq_stats_t rcq;
} crossbow_gpl_enet_stats_t;

typedef struct {
    // Crossbow Driver
    // RXQ
    int (* rxq_read)(int rxq_index, crossbow_gpl_rxq_entry_t *entry_p);
    int (* rxq_not_empty)(int rxq_index);
    void(* rxq_intr_disable)(int rxq_index);
    void(* rxq_intr_enable)(int rxq_index);
    void(* rxq_intr_clear)(int rxq_index);
    // TXQ
    int (* txq_write)(crossbow_gpl_txq_entry_t *entry_p);
    // RCQ
    int (* rcq_read)(pNBuff_t *pNBuff_p);
    int (* rcq_not_empty)(void);
    void(* rcq_intr_disable)(void);
    void(* rcq_intr_enable)(void);
    void(* rcq_intr_clear)(void);
    void(* rcq_fkb_free)(FkBuff_t *fkb);
    // STATS
    void (* stats_get)(crossbow_gpl_enet_stats_t *stats_p);
    void (* cycle_get)(unsigned long sec);
    // Ethernet Driver
    irqreturn_t (* rxq_isr)(int irq, void *param);
    int rxq_isr_cpu_id;
    irqreturn_t (* rcq_isr)(int irq, void *param);
    int rcq_isr_cpu_id;
    void (* stats_dump)(void);
} crossbow_gpl_enet_hooks_t;

extern crossbow_gpl_enet_hooks_t crossbow_gpl_enet_hooks_g;

static inline int crossbow_gpl_rxq_read(int rxq_index,
                                        crossbow_gpl_rxq_entry_t *entry_p)
{
    return crossbow_gpl_enet_hooks_g.rxq_read(rxq_index, entry_p);
}

static inline int crossbow_gpl_rxq_not_empty(int rxq_index)
{
    return crossbow_gpl_enet_hooks_g.rxq_not_empty(rxq_index);
}

static inline void crossbow_gpl_rxq_intr_disable(int rxq_index)
{
    crossbow_gpl_enet_hooks_g.rxq_intr_disable(rxq_index);
}

static inline void crossbow_gpl_rxq_intr_enable(int rxq_index)
{
    crossbow_gpl_enet_hooks_g.rxq_intr_enable(rxq_index);
}

static inline void crossbow_gpl_rxq_intr_clear(int rxq_index)
{
    crossbow_gpl_enet_hooks_g.rxq_intr_clear(rxq_index);
}

static inline int crossbow_gpl_txq_write(crossbow_gpl_txq_entry_t *entry_p)
{
    return crossbow_gpl_enet_hooks_g.txq_write(entry_p);
}

static inline int crossbow_gpl_rcq_read(pNBuff_t *pNBuff_p)
{
    return crossbow_gpl_enet_hooks_g.rcq_read(pNBuff_p);
}

static inline int crossbow_gpl_rcq_not_empty(void)
{
    return crossbow_gpl_enet_hooks_g.rcq_not_empty();
}

static inline void crossbow_gpl_rcq_intr_disable(void)
{
    crossbow_gpl_enet_hooks_g.rcq_intr_disable();
}

static inline void crossbow_gpl_rcq_intr_enable(void)
{
    crossbow_gpl_enet_hooks_g.rcq_intr_enable();
}

static inline void crossbow_gpl_rcq_intr_clear(void)
{
    crossbow_gpl_enet_hooks_g.rcq_intr_clear();
}

static inline void crossbow_gpl_enet_stats_get(crossbow_gpl_enet_stats_t *stats_p)
{
    crossbow_gpl_enet_hooks_g.stats_get(stats_p);
}

static inline irqreturn_t crossbow_gpl_rxq_isr(int irq, void *param)
{
    return crossbow_gpl_enet_hooks_g.rxq_isr(irq, param);
}

static inline int crossbow_gpl_rxq_isr_cpu_id(void)
{
    return crossbow_gpl_enet_hooks_g.rxq_isr_cpu_id;
}

static inline irqreturn_t crossbow_gpl_rcq_isr(int irq, void *param)
{
    return crossbow_gpl_enet_hooks_g.rcq_isr(irq, param);
}

static inline int crossbow_gpl_rcq_isr_cpu_id(void)
{
    return crossbow_gpl_enet_hooks_g.rcq_isr_cpu_id;
}

static inline void crossbow_gpl_rcq_fkb_free(FkBuff_t *fkb)
{
    crossbow_gpl_enet_hooks_g.rcq_fkb_free(fkb);
}

static inline void crossbow_gpl_enet_stats_dump(void)
{
    crossbow_gpl_enet_hooks_g.stats_dump();
}

int crossbow_gpl_enet_bind(crossbow_gpl_enet_hooks_t *hooks_p);

typedef struct {
    int (* driver_bind)(crossbow_gpl_enet_hooks_t *hooks_p);
    int (* driver_config)(crossbow_gpl_enet_config_t *enet_config_p);
} crossbow_gpl_enet_callbacks_t;

extern crossbow_gpl_enet_callbacks_t crossbow_gpl_enet_callbacks_g;

int crossbow_gpl_enet_callbacks_bind(crossbow_gpl_enet_callbacks_t *callbacks_p);

/*******************************************************************************
 *
 * SCORE
 *
 *******************************************************************************/

#include "bcm_score_defs.h"

#define CROSSBOW_TIMESTAMP_HZ  10000 // 100us

#define CROSSBOW_TIMESTAMP_2_MSEC(_timestamp)           \
    ( (_timestamp) / (CROSSBOW_TIMESTAMP_HZ / 1000) )

#define ARCHER_TIMESTAMP_2_USEC100(_timestamp)             \
    ( (_timestamp) / (ARCHER_TIMESTAMP_HZ / 100) )

typedef struct {
    int (* profile_add)(uint32_t *dcp_id_p, const score_profile_cfg_t *dcp_cfg_p);
    int (* profile_get)(uint32_t dcp_id, score_profile_cfg_t *dcp_cfg_p);
    int (* profile_delete)(uint32_t dcp_id);
    void (* qstat_enable)(int enable);
    void (* qstat_dump)(void);
} crossbow_gpl_score_hooks_t;

typedef struct {
    int (* bnl_data_write)(score_bnl_data_t *bnl_data_p);
    void (* bnl_data_notify)(void);
    void (* bnl_queue_dump)(void);
} crossbow_gpl_score_callbacks_t;

extern crossbow_gpl_score_hooks_t crossbow_gpl_score_hooks_g;

extern crossbow_gpl_score_callbacks_t crossbow_gpl_score_callbacks_g;

static inline int crossbow_gpl_score_profile_add(uint32_t *dcp_id_p,
                                                 const score_profile_cfg_t *dcp_cfg_p)
{
    return crossbow_gpl_score_hooks_g.profile_add(dcp_id_p, dcp_cfg_p);
}

static inline int crossbow_gpl_score_profile_get(uint32_t dcp_id,
                                                 score_profile_cfg_t *dcp_cfg_p)
{
    return crossbow_gpl_score_hooks_g.profile_get(dcp_id, dcp_cfg_p);
}

static inline int crossbow_gpl_score_profile_delete(uint32_t dcp_id)
{
    return crossbow_gpl_score_hooks_g.profile_delete(dcp_id);
}

static inline void crossbow_gpl_score_qstat_enable(int enable)
{
    crossbow_gpl_score_hooks_g.qstat_enable(enable);
}

static inline void crossbow_gpl_score_qstat_dump(void)
{
    crossbow_gpl_score_hooks_g.qstat_dump();
}

int crossbow_gpl_score_bind(crossbow_gpl_score_hooks_t *hooks_p);

static inline int crossbow_gpl_score_bnl_data_write(score_bnl_data_t *bnl_data_p)
{
    if(likely(crossbow_gpl_score_callbacks_g.bnl_data_write))
    {
        return crossbow_gpl_score_callbacks_g.bnl_data_write(bnl_data_p);
    }

    return -1;
}

static inline void crossbow_gpl_score_bnl_data_notify(void)
{
    if(likely(crossbow_gpl_score_callbacks_g.bnl_data_notify))
    {
        crossbow_gpl_score_callbacks_g.bnl_data_notify();
    }
}

static inline void crossbow_gpl_score_bnl_queue_dump(void)
{
    if(likely(crossbow_gpl_score_callbacks_g.bnl_queue_dump))
    {
        crossbow_gpl_score_callbacks_g.bnl_queue_dump();
    }
}

int crossbow_gpl_score_callbacks_bind(crossbow_gpl_score_callbacks_t *callbacks_p);

/*******************************************************************************
 *
 * DPI
 *
 *******************************************************************************/

struct crossbow_gpl_dpi_hooks {
    int (*mode_set)(archer_dpi_mode_t mode);
    int (*ds_port_config)(int kbps, int mbs);
    int (*ds_queue_config)(unsigned int queue_index, int min_kbps, int min_mbs, int max_kbps, int max_mbs);
    int (*sq_is_enabled)(unsigned int queue_index);
};

int crossbow_gpl_dpi_mode_set(archer_dpi_mode_t mode);
int crossbow_gpl_dpi_ds_port_config(int kbps, int mbs);
int crossbow_gpl_dpi_ds_queue_config(unsigned int queue_index, int min_kbps, int min_mbsd, int max_kbps, int max_mbs);
int crossbow_gpl_dpi_sq_is_enabled(unsigned int queue_index);
int crossbow_gpl_dpi_hooks_register(struct crossbow_gpl_dpi_hooks *hooks);
void crossbow_gpl_dpi_hooks_unregister(void);

/*******************************************************************************
 *
 * SPDSVC
 *
 *******************************************************************************/

typedef struct {
    void (* buff_release)(pNBuff_t, unsigned long, uint32_t);
} crossbow_gpl_spdsvc_callbacks_t;

extern crossbow_gpl_spdsvc_callbacks_t crossbow_gpl_spdsvc_callbacks_g;

static inline int crossbow_gpl_spdsvc_buff_release(pNBuff_t pNBuff)
{
    if(likely(crossbow_gpl_spdsvc_callbacks_g.buff_release))
    {
        crossbow_gpl_spdsvc_callbacks_g.buff_release(pNBuff, 0, 0);
        return 0;
    }
    return -1;
}

int crossbow_gpl_spdsvc_callbacks_bind(crossbow_gpl_spdsvc_callbacks_t *callbacks_p);

/*******************************************************************************
 *
 * REASM
 *
 *******************************************************************************/

typedef struct {
    int (*enable_get)(int frag_enable);
    void (*enable_set)(int frag_enable, int value);
} crossbow_fpi_frag_reasm_hooks_t;

void crossbow_gpl_fpi_frag_reasm_enable_bind(crossbow_fpi_frag_reasm_hooks_t *hooks_p);

#endif /* __CROSSBOW_GPL_HOOKS_H__ */
