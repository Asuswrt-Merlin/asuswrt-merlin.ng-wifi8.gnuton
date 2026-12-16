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

#include <linux/etherdevice.h>
#include <net/pkt_cls.h>
#include <net/tc_act/tc_gact.h>
#include <net/tc_act/tc_police.h>
#include <rdpa_api.h>
#include "tc_int.h"
#include "bcm_tc.h"

#ifndef BYTES_TO_BITS
#define BYTES_TO_BITS(bytes) ((bytes) * 8)
#endif
#define RDPA_INVALID_KEY     (-1)
#define RDPA_INVALID_KEY_U64 (~0ULL)

struct rhashtable tc_policer_map;

const struct rhashtable_params tc_policer_map_params = {
    .key_offset = offsetof(tc_policer_entry_t, index),
    .key_len = sizeof(int),
    .head_offset = offsetof(tc_policer_entry_t, ht_node),
    .automatic_shrinking = true,
};

static void tc_policer_cfg_set(rdpa_tm_policer_cfg_t *policer_cfg, int index, int is_pps, uint64_t rate,
    uint64_t burst, uint32_t mtu, uint64_t peakrate_bytes_ps, uint16_t overhead)
{
    policer_cfg->handle = index;
    /* If is_pps is set, rate is in packets/sec, otherwise it's in bytes/sec and needs conversion to bits/sec */
    if (is_pps)
        policer_cfg->commited_rate = rate; /* packets per second */
    else
        policer_cfg->commited_rate = BYTES_TO_BITS(rate); /* convert bytes/sec to bits/sec */

    /* Handle large burst values that may result from overflow */
    if (burst > rate * 10)
    {
        /* Large burst indicates overflow/auto-calculate case */
        policer_cfg->committed_burst_size = RDPA_INVALID_KEY;
    }
    else
    {
        policer_cfg->committed_burst_size = burst;
    }
    
    if (peakrate_bytes_ps)
    {
        if (peakrate_bytes_ps == RDPA_INVALID_KEY_U64)
        {
            policer_cfg->peak_rate = 0;
            policer_cfg->type = rdpa_tm_policer_sr_overflow_dual_token_bucket;
        }
        else
        {
            policer_cfg->type = rdpa_tm_policer_tr_dual_token_bucket;
            policer_cfg->peak_rate = BYTES_TO_BITS(peakrate_bytes_ps);
        }
        policer_cfg->peak_burst_size = mtu;
    }
    else
    {
        policer_cfg->type = rdpa_tm_policer_single_token_bucket;
        policer_cfg->peak_rate = RDPA_INVALID_KEY_U64;
        policer_cfg->peak_burst_size = RDPA_INVALID_KEY;
    }
    
    policer_cfg->dei_mode = (uint8_t)RDPA_VALUE_UNASSIGNED;
    policer_cfg->color_aware_enabled = (uint8_t)RDPA_VALUE_UNASSIGNED;
    
    if (overhead)
        policer_cfg->rl_overhead = overhead;
    else
        policer_cfg->rl_overhead = (int8_t)RDPA_VALUE_UNASSIGNED;
    policer_cfg->is_pps = is_pps;
}

int tc_policer_modify(int index, int is_pps, uint64_t rate, uint64_t burst, uint32_t mtu,
    uint64_t peakrate_bytes_ps, uint16_t overhead)
{
    bdmf_object_handle policer = NULL;
    rdpa_tm_policer_cfg_t policer_cfg = {};
    tc_policer_entry_t *entry;
    int rc;
    
    /* Look up entry in hash table */
    entry = rhashtable_lookup_fast(&tc_policer_map, &index, tc_policer_map_params);
    if (!entry)
    {
        __logError("Policer index %d not found\n", index);
        return -ENOENT;
    }
    
    if (entry->is_meter)
    {
        __logError("index %d is a Meter. Remove first to define as a policer\n", index);
        return -EINVAL;
    }

    rc = rdpa_policer_get(entry->rdpa_policer_id, &policer);
    if (rc)
    {
        __logError("Failed to get RDPA policer %d: %d\n", entry->rdpa_policer_id, rc);
        return rc;
    }
    
    rc = rdpa_policer_cfg_get(policer, &policer_cfg);
    if (rc)
    {
        __logError("Failed to get RDPA policer config: %d\n", rc);
        bdmf_put(policer);
        return rc;
    }
    
    tc_policer_cfg_set(&policer_cfg, index, is_pps, rate, burst, mtu, peakrate_bytes_ps, overhead);
    
    rc = rdpa_policer_cfg_set(policer, &policer_cfg);
    bdmf_put(policer);
    
    if (rc)
    {
        __logError("Failed to set RDPA policer config: %d\n", rc);
        return rc;
    }
    
    __logInfo("Modified policer index %d, RDPA policer ID %d\n", index, entry->rdpa_policer_id);
    return 0;
}

int tc_policer_add(int index, int is_pps, uint64_t rate, uint64_t burst, uint32_t mtu,
    uint64_t peakrate_bytes_ps, uint16_t overhead)
{
    bdmf_object_handle policer = NULL;
    rdpa_tm_policer_cfg_t policer_cfg = {};
    tc_policer_entry_t *entry = NULL;
    bdmf_mattr_handle mattr;
    bdmf_number rdpa_policer_id;
    int rc;
    
    /* Check if index already exists */
    entry = rhashtable_lookup_fast(&tc_policer_map, &index, tc_policer_map_params);
    if (entry)
    {
        __logError("Policer index %d already exists\n", index);
        return -EEXIST;
    }
     
    tc_policer_cfg_set(&policer_cfg, index, is_pps, rate, burst, mtu, peakrate_bytes_ps, overhead);

    mattr = bdmf_mattr_alloc(rdpa_policer_drv());
    if (!mattr)
    {
        __logError("Failed to allocate policer mattr\n");
        return -ENOMEM;
    }

    rc = rdpa_policer_cfg_set(mattr, &policer_cfg);
    if (rc)
    {
        __logError("Failed to set RDPA policer config: %d\n", rc);
        goto cleanup;
    }

    rc = bdmf_new_and_set(rdpa_policer_drv(), NULL, mattr, &policer);
    if (rc)
        goto cleanup;

    rc = rdpa_policer_index_get(policer, &rdpa_policer_id);
    if (rc)
    {
        __logError("Failed to get RDPA policer index, rc=%d\n", rc);
        goto cleanup;
    }

    /* Allocate and store the mapping entry */
    entry = kmalloc(sizeof(*entry), GFP_KERNEL);
    if (!entry)
    {
        rc = -ENOMEM;
        goto cleanup;
    }
    
    entry->index = index;
    entry->rdpa_policer_id = (int)rdpa_policer_id;
    entry->is_meter = false;
    entry->ref_count = 1;
    
    rc = rhashtable_insert_fast(&tc_policer_map, &entry->ht_node, tc_policer_map_params);
    if (rc)
        __logError("Failed to insert policer into map: %d\n", rc);
    
cleanup:
    if (rc)
    {
        if (policer)
            bdmf_destroy(policer);
        if (entry)
            kfree(entry);
    }
    else
    {
        __logInfo("Added policer index %d, RDPA policer ID %d\n", index, rdpa_policer_id);
    }

    bdmf_mattr_free(mattr);
    return rc;
}

static int _tc_policer_leave(int index, int delete)
{
    bdmf_object_handle policer = NULL;
    tc_policer_entry_t *entry;
    int rdpa_policer_id;
    int rc;
    
    /* Look up entry in hash table */
    entry = rhashtable_lookup_fast(&tc_policer_map, &index, tc_policer_map_params);
    if (!entry || entry->is_meter)
    {
        __logError("Policer index %d not found\n", index);
        return -ENOENT;
    }

    if (--entry->ref_count > 0)
    {
        if (delete)
        {
            __logInfo("Cannot delete policer index %d, ref_count=%u (still in use)\n", 
                  index, entry->ref_count);
            return -EBUSY;
        }
        return 0;
    }

    rdpa_policer_id = entry->rdpa_policer_id;
    
    /* Remove from map */
    rc = rhashtable_remove_fast(&tc_policer_map, &entry->ht_node, tc_policer_map_params);
    if (rc)
        __logError("Failed to remove policer from map: %d\n", rc);
    kfree(entry);

    rc = rdpa_policer_get(rdpa_policer_id, &policer);
    if (rc)
    {
        __logError("Failed to get RDPA policer %d: %d\n", rdpa_policer_id, rc);
        return rc;
    }
    bdmf_put(policer);
    
    bdmf_destroy(policer);

    return rc;
}

int tc_policer_delete(int index)
{
    return _tc_policer_leave(index, 1);
}

int tc_policer_leave(int index)
{
    return _tc_policer_leave(index, 0);
}

int tc_policer_take(int index, void *policer)
{
    tc_policer_entry_t *entry;
    
    /* Look up entry in hash table */
    entry = rhashtable_lookup_fast(&tc_policer_map, &index, tc_policer_map_params);
    if (!entry || entry->is_meter)
        return -ENOENT;

    /* Hold a reference to the policer object */
    if (rdpa_policer_get(entry->rdpa_policer_id, policer))
    {
        __logError("Inconsistent policer handling %d\n", entry->rdpa_policer_id);
        return -EINVAL;
    }

    return entry->rdpa_policer_id;
}

int tc_policer_id_get(int index)
{
    tc_policer_entry_t *entry;
    
    entry = rhashtable_lookup_fast(&tc_policer_map, &index, tc_policer_map_params);
    if (!entry || entry->is_meter)
        return -ENOENT;

    return entry->rdpa_policer_id;
}

/* Initialize policer map - call during module init */
int tc_policer_init(void)
{
    return rhashtable_init(&tc_policer_map, &tc_policer_map_params);
}

/* Cleanup policer map - call during module exit */
void tc_policer_exit(void)
{
    tc_policer_entry_t *entry;
    struct rhashtable_iter iter;

    rhashtable_walk_enter(&tc_policer_map, &iter);
    /* coverity[uninit_use_in_call: FALSE] */
    rhashtable_walk_start(&iter);

    while ((entry = rhashtable_walk_next(&iter)) != NULL)
    {
        if (IS_ERR(entry))
            continue;
        
        rhashtable_remove_fast(&tc_policer_map, &entry->ht_node, tc_policer_map_params);
        kfree(entry);
    }

    rhashtable_walk_stop(&iter);
    rhashtable_walk_exit(&iter);
    rhashtable_destroy(&tc_policer_map);
}

EXPORT_SYMBOL(tc_policer_add);
EXPORT_SYMBOL(tc_policer_modify);
EXPORT_SYMBOL(tc_policer_delete);
EXPORT_SYMBOL(tc_policer_take);
EXPORT_SYMBOL(tc_policer_leave);
EXPORT_SYMBOL(tc_policer_id_get);
