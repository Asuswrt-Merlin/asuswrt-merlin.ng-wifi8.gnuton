/*
    <:copyright-BRCM:2024:DUAL/GPL:standard

    Copyright (c) 2024 Broadcom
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

/* Broadcom WMT module*/
#include <linux/types.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/seq_file.h>
#include <linux/proc_fs.h>

#include "score_int.h"
#include <linux/bcm_log.h>
#include <linux/netdevice.h>
#include <linux/bcm_netdevice.h>
#include <linux/bcm_skb_defines.h>

static spinlock_t   score_wmt_db_lock;
#define SCORE_WMT_DB_LOCK()     spin_lock_bh(&score_wmt_db_lock);
#define SCORE_WMT_DB_UNLOCK()   spin_unlock_bh(&score_wmt_db_lock);

#define WMT_MAX_STREAMS     128

// each stream_key will map to one mac-tid pair, however multiple stream_keys can map to same mac-tid pair
// idx_next, idx_prev double linked list for easier updating stream stats when mac-tid stat is obtained from wl driver.
typedef struct {
    score_stream_key_t      stream_key;
    uint8_t                 dst_mac[6];
    uint8_t                 tid;
    uint8_t                 flags;
    uint8_t                 idx_next, idx_prev;
    void                    *tx_dev;
    wmt_mactid_stats_t      acc_stats;              // accumulated stats
} wmt_stream_mac_tid_t;

#define WMT_FLAG_VALID              (1<<0)
#define WMT_FLAG_ACC_STATS_VALID    (1<<1)
#define WMT_FLAG_DHD                (1<<2)
#define WMT_FLAG_PENDING_DELETE     (1<<3)

#define IS_STREAM_VALID(entry)              ((entry)->flags & WMT_FLAG_VALID)
#define IS_STREAM_ACC_STATS_VALID(entry)    ((entry)->flags & WMT_FLAG_ACC_STATS_VALID)
#define IS_STREAM_DHD(entry)                ((entry)->flags & WMT_FLAG_DHD)
#define IS_STREAM_PENDING_DELETE(entry)     ((entry)->flags & WMT_FLAG_PENDING_DELETE)

wmt_stream_mac_tid_t wmt_db[WMT_MAX_STREAMS];
int active_mactid_count;

static wmt_param_bin_cfg_t cur_bin_cfgs = {
    .op = WMT_BIN_CFG_SET,
    .cfg = {
#define WMT_STAT(name, str, ...) __VA_ARGS__,
    WMT_STAT_GLOBAL_TYPE_LIST
    WMT_STAT_LINK_TYPE_LIST
#undef WMT_STAT
    }
};

#define WMT_IDX_INVALID     0xff

static int _wmt_db_add_mactid_ref(int cur_idx, uint8_t *mac, uint8_t pri)
{
    int idx;
    wmt_stream_mac_tid_t *cur = &wmt_db[cur_idx];
    
    cur->idx_next = cur->idx_prev = WMT_IDX_INVALID;
    for (idx=0; idx<WMT_MAX_STREAMS; idx++)
    {
        wmt_stream_mac_tid_t *head = &wmt_db[idx];
        if (IS_STREAM_VALID(head) && !IS_STREAM_PENDING_DELETE(head) &&
            (idx != cur_idx) && !memcmp(head->dst_mac, mac, 6) && (head->tid == pri))
        {
            // insert before list
            cur->idx_next = idx;
            cur->idx_prev = head->idx_prev;
            if (head->idx_prev != WMT_IDX_INVALID)
                wmt_db[head->idx_prev].idx_next = cur_idx;
            head->idx_prev = cur_idx;
            return idx;
        }
    }
    return SCORE_ERR_STREAM_CT_NOTFOUND;
}

static void _wmt_db_del_mactid_ref(int cur_idx)
{
    wmt_stream_mac_tid_t *cur = &wmt_db[cur_idx];
    if (cur->idx_next != WMT_IDX_INVALID)
        wmt_db[cur->idx_next].idx_prev = cur->idx_prev;
    if (cur->idx_prev != WMT_IDX_INVALID)
        wmt_db[cur->idx_prev].idx_next = cur->idx_next;
//    cur->idx_next = cur->idx_prev = WMT_IDX_INVALID;
}

static int _wmt_db_find_mac_tid_idx(int exclude_idx, uint8_t pri, uint8_t *mac)
{
    int idx;
    for (idx=0; idx<WMT_MAX_STREAMS; idx++)
    {
        wmt_stream_mac_tid_t *cur = &wmt_db[idx];
        if (IS_STREAM_VALID(cur) && !IS_STREAM_PENDING_DELETE(cur) &&
            (idx != exclude_idx) && !memcmp(cur->dst_mac, mac, 6) && (cur->tid == pri))
        {
            //__logDebug("mac-tid[%pM-%x] exclude %d idx=%d", mac, pri, exclude_idx, idx);
            return idx;
        }
    }
    //__logDebug("mac-tid[%pM-%x] exclude %d idx=%d", mac, pri, exclude_idx, SCORE_ERR_STREAM_CT_NOTFOUND);
    return SCORE_ERR_INTERNAL;
}

static int _wmt_db_find_stream_idx(uint16_t streamkey)
{
    int idx;
    for (idx=0; idx<WMT_MAX_STREAMS; idx++)
        if ((wmt_db[idx].flags & WMT_FLAG_VALID) && (wmt_db[idx].stream_key.val == streamkey))
        {
            //__logDebug("streamkey=%x idx=%d", streamkey, idx);
            return idx;
        }
    //__logDebug("streamkey=%x idx=%d", streamkey, SCORE_ERR_STREAM_CT_NOTFOUND);
    return SCORE_ERR_INTERNAL;
}

static int _wmt_db_alloc_stream_idx(uint16_t streamkey)
{
    int idx;
    for (idx=0; idx<WMT_MAX_STREAMS; idx++)
        if ((wmt_db[idx].flags & WMT_FLAG_VALID) == 0)
        {
            //__logDebug("streamkey=%x idx=%d", streamkey, idx);
            return idx;
        }
    //__logDebug("streamkey=%x idx=%d", streamkey, SCORE_ERR_STREAM_ID_ALLOC_FAIL);
    return SCORE_ERR_INTERNAL;
}

static int _wmt_mac_tid_mon_op(uint8_t op, wmt_stream_mac_tid_t *entry);

static int _wmt_db_entry_add(int idx, uint16_t streamkey, uint8_t pri, uint8_t *mac, blog_score_flow_info_t *score_flow_info)
{
    wmt_stream_mac_tid_t *entry;
    entry = &wmt_db[idx];

    // validation for priority/tid
    if (pri >= 8)
    {
        __logError("wmt_db[%d] streamkey=%x mac[%pM] priority %d invalid", idx, streamkey, mac, pri);
        return SCORE_ERR_INTERNAL;
    }
    // validation
    if (IS_STREAM_VALID(entry)) 
    {
        if (entry->stream_key.val != streamkey)
        {
            __logError("wmt_db[%d] streamkey %x != %x", idx, entry->stream_key.val, streamkey);
            return SCORE_ERR_STREAM_ID_INVALID;
        }
        if (memcmp(entry->dst_mac, mac, 6))
        {
            __logError("wmt_db[%d] mac %pM != %pM", idx, entry->dst_mac, mac);
            return SCORE_ERR_INTERNAL;
        }
        if (entry->tid != pri)
        {
            __logError("wmt_db[%d] streamkey=%x mac[%pM] priority %d != %d", idx, streamkey, mac, entry->tid, pri);
            return SCORE_ERR_INTERNAL;
        }
    }
    else
    {
        entry->stream_key.val = streamkey;
        memcpy(entry->dst_mac, mac, 6);
        entry->tid = pri;
        entry->flags |= WMT_FLAG_VALID;
        if (is_netdev_wlan_dhd((struct net_device *)(score_flow_info->tx_dev)))
            entry->flags |= WMT_FLAG_DHD;
        entry->tx_dev = score_flow_info->tx_dev;
        
        _wmt_db_add_mactid_ref(idx, mac, pri);

        __logDebug("streamkey=%x idx=%d flags=%x prev=%x next=%x", streamkey, idx, entry->flags, entry->idx_prev, entry->idx_next);

        if (_wmt_db_find_mac_tid_idx(idx, pri, mac) < 0)  // 1st occurance of mac-tid do enable
            _wmt_mac_tid_mon_op(WMT_MON_ENABLE, entry);
    }

    return SCORE_ERR_OK;
}

static int _wmt_db_entry_del(int idx, uint16_t streamkey, uint8_t pri, uint8_t *mac)
{
    wmt_stream_mac_tid_t *entry;
    entry = &wmt_db[idx];

    // validation for priority/tid
    if (pri >= 8)
    {
        __logError("wmt_db[%d] streamkey=%x mac[%pM] priority %d invalid", idx, streamkey, mac, pri);
        return SCORE_ERR_INTERNAL;
    }
    // validation
    if (IS_STREAM_VALID(entry))
    {
        if (entry->stream_key.val != streamkey)
        {
            __logError("wmt_db[%d] streamkey %x != %x", idx, entry->stream_key.val, streamkey);
            return SCORE_ERR_STREAM_ID_INVALID;
        }
        if (memcmp(entry->dst_mac, mac, 6))
        {
            __logError("wmt_db[%d] mac %pM != %pM", idx, entry->dst_mac, mac);
            return SCORE_ERR_INTERNAL;
        }
        if (entry->tid != pri)
        {
            __logError("wmt_db[%d] streamkey=%x mac[%pM] priority %d != %d", idx, streamkey, mac, entry->tid, pri);
            return SCORE_ERR_INTERNAL;
        }

        _wmt_db_del_mactid_ref(idx);

        if (_wmt_db_find_mac_tid_idx(idx, pri, mac) < 0)    // last occurance of mac-tid, do disable
        {
            _wmt_mac_tid_mon_op(WMT_MON_DISABLE, entry);
        }
        else
        {
            memset(entry, 0, sizeof(wmt_stream_mac_tid_t));
            entry->idx_next = WMT_IDX_INVALID;
            entry->idx_prev = WMT_IDX_INVALID;
        }
    }
    return SCORE_ERR_OK;
}

static void _wmt_db_add_stat_hist(wmt_stat_hist_t *sum, wmt_stat_hist_t *cur)
{
    int idx;

    // add histogram
    for (idx=0; idx<WMT_MAX_BINS; idx++)
        sum->hist.val[idx] += cur->hist.val[idx];

    // add stat
    sum->stat.reports_num += cur->stat.reports_num;
    if (sum->stat.max_value < cur->stat.max_value)
        sum->stat.max_value = cur->stat.max_value;
    if (sum->stat.min_value > cur->stat.min_value)
        sum->stat.min_value = cur->stat.min_value;
    sum->stat.acc_value += cur->stat.acc_value;
    sum->stat.acc_sq_value += cur->stat.acc_sq_value;
}

static int _wmt_db_add_entry_stat(wmt_stream_mac_tid_t *entry, wmt_param_mon_ops_t *result)
{
    if (entry->flags & WMT_FLAG_ACC_STATS_VALID)
    {
        int link_idx, stype_idx;
        //global stats
        for (stype_idx = 0; stype_idx < WMT_STAT_GLOBAL_TYPE_MAX; stype_idx++)
            _wmt_db_add_stat_hist(&(entry->acc_stats.global_stats.wmt_stat_hist[stype_idx]), 
                                  &(result->mactid_stats.global_stats.wmt_stat_hist[stype_idx]));
        entry->acc_stats.global_stats.timestamp = result->mactid_stats.global_stats.timestamp;
        //per link stats
        for (link_idx = 0; link_idx < result->mactid_stats.link_cnt; link_idx++)
        {
            if (link_idx == WLAN_MLO_LINK_MAX)
                break;  /* error check */

            for (stype_idx = 0; stype_idx < WMT_STAT_LINK_TYPE_MAX; stype_idx++)
                _wmt_db_add_stat_hist(&(entry->acc_stats.link_stats[link_idx].wmt_stat_hist[stype_idx]), 
                                      &(result->mactid_stats.link_stats[link_idx].wmt_stat_hist[stype_idx]));
            entry->acc_stats.link_stats[link_idx].timestamp = result->mactid_stats.link_stats[link_idx].timestamp;
        }
    }
    else
    {
        entry->acc_stats = result->mactid_stats;
        /* error check */
        if (result->mactid_stats.link_cnt > WLAN_MLO_LINK_MAX)
        {
            __logError("Error: per channel cnt %d > %d\n", result->mactid_stats.link_cnt, WLAN_MLO_LINK_MAX);
            entry->acc_stats.link_cnt = WLAN_MLO_LINK_MAX;
        }
        entry->flags |= WMT_FLAG_ACC_STATS_VALID;
    }
    return SCORE_ERR_OK;
}

/* return idx of wmt_db being updated, otherwise  negative error code */
static int _wmt_db_refresh_stats(wmt_param_mon_ops_t *mactid_result)
{
    int idx;
    wmt_stream_mac_tid_t *entry, *next, *prev;

    if (0 > (idx = _wmt_db_find_mac_tid_idx(-1, mactid_result->tid, mactid_result->mac)))
        return idx;

    /* block out rx stats during 1st phase  */
    memset(&(mactid_result->mactid_stats.global_stats.wmt_stat_hist[WMT_RX_REORDER]), 0, sizeof(wmt_stat_hist_t));

    entry = &wmt_db[idx];

    _wmt_db_add_entry_stat(entry, mactid_result);

    for (prev = entry; prev->idx_prev != WMT_IDX_INVALID;)
    {
        if (prev->idx_prev >= WMT_MAX_STREAMS)
            break;  /* Bounds check to prevent array overflow */
        prev = &wmt_db[prev->idx_prev];
        _wmt_db_add_entry_stat(prev, mactid_result);
    }

    for (next = entry; next->idx_next != WMT_IDX_INVALID;)
    {
        if (next->idx_next >= WMT_MAX_STREAMS)
            break;  /* Bounds check to prevent array overflow */    
        next = &wmt_db[next->idx_next];
        _wmt_db_add_entry_stat(next, mactid_result);
    }

    return idx;
}

static int wmt_cfg_add(uint16_t streamkey, int dcp, blog_score_flow_info_t *score_flow_info)
{
    int idx, rc = SCORE_ERR_OK;
    uint8_t priority;

    priority = score_flow_info->queue_id;
    __logNotice("stream=%x dcp=%d mac/tid=[%pM/%d]", streamkey, dcp, score_flow_info->dst_mac.u8, priority);

    SCORE_WMT_DB_LOCK();

    if ((idx = _wmt_db_find_stream_idx(streamkey)) < 0)
        if ((idx = _wmt_db_alloc_stream_idx(streamkey)) < 0)
        {
            SCORE_WMT_DB_UNLOCK();
            return idx;
        }

    rc = _wmt_db_entry_add(idx, streamkey, priority, score_flow_info->dst_mac.u8, score_flow_info);

    SCORE_WMT_DB_UNLOCK();

    return rc;
}

static int wmt_cfg_del(uint16_t streamkey, int dcp, blog_score_flow_info_t *score_flow_info)
{
    int idx, rc = SCORE_ERR_OK;
    uint8_t priority;

    priority = score_flow_info->queue_id;
    __logNotice("stream=%x dcp=%d mac/tid=[%pM/%d]", streamkey, dcp, score_flow_info->dst_mac.u8, priority);

    SCORE_WMT_DB_LOCK();

    if ((idx = _wmt_db_find_stream_idx(streamkey)) < 0)
    {
        SCORE_WMT_DB_UNLOCK();
        return idx;
    }

    rc = _wmt_db_entry_del(idx, streamkey, priority, score_flow_info->dst_mac.u8);

    SCORE_WMT_DB_UNLOCK();

    return rc;
}

int score_hw_wmt_cfg(uint16_t streamkey, uint16_t dcp_add_bmap, uint16_t dcp_del_bmap, blog_score_flow_info_t *score_flow_info)
{
    int i, rc = SCORE_ERR_OK;

    /* In case of flow deletion during boot process, score_flow_info might be NULL */
    if (!score_flow_info)
        return 0;

    // dest is not wlan, no need to check further for wmt
    if (!is_netdev_wlan((struct net_device *)(score_flow_info->tx_dev)))
        return 0;
        
    if (dcp_del_bmap)
    {
        /* first delete all to free resources */
        for (i = 0; i < SCORE_MAX_DCP_NUM; i++)
        {
            if (IS_BIT_ON(dcp_del_bmap, i))
            {
                if (dcp_db[i].info.dcp_type == DCP_TYPE_WMT)
                    rc = wmt_cfg_del(streamkey, i, score_flow_info);
            }
        }
    }

    if (dcp_add_bmap)
    {
        for (i = 0; i < SCORE_MAX_DCP_NUM; i++)
        {
            if (IS_BIT_ON(dcp_add_bmap, i))
            {
                if (dcp_db[i].info.dcp_type == DCP_TYPE_WMT)
                    rc = wmt_cfg_add(streamkey, i, score_flow_info);
            }
        }
    }

    return rc;
}

int wmt_get_map(score_wmt_map_t *wmt_map)
{
    int idx;
    
    SCORE_WMT_DB_LOCK();
    
    if ((idx = _wmt_db_find_stream_idx(wmt_map->stream_key.val)) < 0)
    {
        SCORE_WMT_DB_UNLOCK();
        return idx;
    }

    memcpy(wmt_map->dst_mac, wmt_db[idx].dst_mac, 6);
    wmt_map->tid = wmt_db[idx].tid;

    SCORE_WMT_DB_UNLOCK();

    return SCORE_ERR_OK;
}

static int _wmt_bin_cfg_set(uint8_t is_dhd, void *tx_dev)
{
    bcmFun_t *wl_wmt_bin_cfg = bcmFun_get(is_dhd ? BCM_FUN_ID_WMT_SCORE_DHD_BIN_CFG : BCM_FUN_ID_WMT_SCORE_NIC_BIN_CFG);
    wmt_param_bin_cfg_t bin_cfgs;
    int rc;

    if (!wl_wmt_bin_cfg)
    {
        __logError("BCM_FUN_ID_WMT_SCORE_%s_BIN_CFG is not registered", is_dhd ? "DHD" : "NIC");
        return SCORE_ERR_WMT_NO_CB_FUNC;
    }

    bin_cfgs = cur_bin_cfgs;
    bin_cfgs.tx_dev = tx_dev;
    
    if((rc = wl_wmt_bin_cfg(&bin_cfgs)))
    {
        __logError("_wmt_bin_cfg_set() set rc=%d", rc);
        return SCORE_ERR_INTERNAL;
    }

    return SCORE_ERR_OK;
}

int wmt_bin_cfg(wmt_param_bin_cfg_t *bin_cfg)
{
    if (bin_cfg->op == WMT_BIN_CFG_SET)
        memcpy(cur_bin_cfgs.cfg, bin_cfg->cfg, sizeof(cur_bin_cfgs.cfg));
    else
        memcpy(bin_cfg->cfg, cur_bin_cfgs.cfg, sizeof(cur_bin_cfgs.cfg));

    return 0;
}

int wmt_get_mactid_result(wmt_param_mon_ops_t *mactid_result)
{
    bcmFun_t *wl_wmt_mactid_result;
    int idx, rc;
    uint8_t is_dhd;

    SCORE_WMT_DB_LOCK();

    if (0 > (idx = _wmt_db_find_mac_tid_idx(-1, mactid_result->tid, mactid_result->mac)))
    {
        SCORE_WMT_DB_UNLOCK();
        return idx;
    }

    is_dhd = IS_STREAM_DHD(&wmt_db[idx]);
    wl_wmt_mactid_result = bcmFun_get(is_dhd ? BCM_FUN_ID_WMT_SCORE_DHD_MONITOR_OPS : BCM_FUN_ID_WMT_SCORE_NIC_MONITOR_OPS);

    if (!wl_wmt_mactid_result)
    {
        __logError("BCM_FUN_ID_WMT_SCORE_%s_MONITOR_OPS is not registered", is_dhd ? "DHD" : "NIC");
        SCORE_WMT_DB_UNLOCK();
        return SCORE_ERR_WMT_NO_CB_FUNC;
    }

    if (is_dhd)
    {
        __logError("for DHD %s() is not supported due to async result fetch", __FUNCTION__);
        SCORE_WMT_DB_UNLOCK();
        return SCORE_ERR_WMT_INVALID_OP;
    }

    mactid_result->tx_dev = wmt_db[idx].tx_dev;

    SCORE_WMT_DB_UNLOCK();

    if ((rc = wl_wmt_mactid_result(mactid_result)))
    {
        __logError("wl_wmt_mactid_result([%pM-%d]) rc=%d", mactid_result->mac, mactid_result->tid, rc);
        return SCORE_ERR_INTERNAL;
    }

    SCORE_WMT_DB_LOCK();
    // refresh db stat
    _wmt_db_refresh_stats(mactid_result);
    SCORE_WMT_DB_UNLOCK();

    return SCORE_ERR_OK;
}

#include <linux/kthread.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/completion.h>

static struct task_struct *score_wmt_dhd_thread;

#define WMT_DHD_STATS_TIMEOUT_MS    100

/* Event queue for DHD thread */
typedef struct wmt_dhd_event {
    struct list_head list;
    wmt_mon_op_t op;
    int idx;
    struct completion *done;    /* non-NULL: caller is blocking for result */
    int rc;                     /* return code from DHD op */
} wmt_dhd_event_t;

static LIST_HEAD(wmt_dhd_event_queue);
static spinlock_t wmt_dhd_event_lock;

static int wmt_dhd_enqueue_event(wmt_mon_op_t op, int idx,
                                 struct completion *done)
{
    wmt_dhd_event_t *event;
    unsigned long flags;

    event = kmalloc(sizeof(wmt_dhd_event_t), GFP_ATOMIC);
    if (!event)
    {
        __logError("Failed to allocate event for idx=%d op=%d", idx, op);
        return -ENOMEM;
    }

    event->op = op;
    event->idx = idx;
    event->done = done;
    event->rc = 0;

    spin_lock_irqsave(&wmt_dhd_event_lock, flags);
    list_add_tail(&event->list, &wmt_dhd_event_queue);
    spin_unlock_irqrestore(&wmt_dhd_event_lock, flags);

    if (score_wmt_dhd_thread)
        wake_up_process(score_wmt_dhd_thread);

    return 0;
}

static wmt_dhd_event_t* wmt_dhd_dequeue_event(void)
{
    wmt_dhd_event_t *event = NULL;
    unsigned long flags;

    spin_lock_irqsave(&wmt_dhd_event_lock, flags);
    if (!list_empty(&wmt_dhd_event_queue))
    {
        event = list_first_entry(&wmt_dhd_event_queue, wmt_dhd_event_t, list);
        list_del(&event->list);
    }
    spin_unlock_irqrestore(&wmt_dhd_event_lock, flags);

    return event;
}

int wmt_get_streamkey_result(score_wmt_result_t *streamkey_result)
{
    bcmFun_t *wl_wmt_mactid_result;
    wmt_param_mon_ops_t mactid_result;
    int idx, rc;
    uint8_t is_dhd;

    SCORE_WMT_DB_LOCK();

    if ((idx = _wmt_db_find_stream_idx(streamkey_result->stream_key.val)) < 0)
    {
        SCORE_WMT_DB_UNLOCK();
        return idx;
    }

    is_dhd = IS_STREAM_DHD(&wmt_db[idx]);
    wl_wmt_mactid_result = bcmFun_get(is_dhd ? BCM_FUN_ID_WMT_SCORE_DHD_MONITOR_OPS : BCM_FUN_ID_WMT_SCORE_NIC_MONITOR_OPS);

    if (!wl_wmt_mactid_result)
    {
        __logError("BCM_FUN_ID_WMT_SCORE_%s_MONITOR_OPS is not registered", is_dhd ? "DHD" : "NIC");
        SCORE_WMT_DB_UNLOCK();
        return SCORE_ERR_WMT_NO_CB_FUNC;
    }

    if (is_dhd)
    {
        /* For DHD, the wl iovar may sleep, so we cannot call it directly
         * under spinlock. Enqueue a request to the DHD kthread and block
         * until it completes. The caller (ioctl path) must NOT hold
         * SCORE_DRV_LOCK so that we can sleep here.
         */
        DECLARE_COMPLETION_ONSTACK(done);

        rc = wmt_dhd_enqueue_event(WMT_MON_GET_STATS, idx, &done);

        SCORE_WMT_DB_UNLOCK();

        if (rc)
            return SCORE_ERR_INTERNAL;

        if (!wait_for_completion_timeout(&done,
                                         msecs_to_jiffies(WMT_DHD_STATS_TIMEOUT_MS)))
        {
            __logError("DHD stats request timed out for stream %d",
                       streamkey_result->stream_key.val);
            return SCORE_ERR_INTERNAL;
        }

        /* Re-acquire lock and re-lookup; entry may have moved */
        SCORE_WMT_DB_LOCK();
        idx = _wmt_db_find_stream_idx(streamkey_result->stream_key.val);
        if (idx < 0)
        {
            SCORE_WMT_DB_UNLOCK();
            return idx;
        }
    }
    else
    {
        mactid_result.op = WMT_MON_GET_STATS;
        mactid_result.tid = wmt_db[idx].tid;
        memcpy(mactid_result.mac, wmt_db[idx].dst_mac, 6);
        mactid_result.tx_dev = wmt_db[idx].tx_dev;

        SCORE_WMT_DB_UNLOCK();

        if ((rc = wl_wmt_mactid_result(&mactid_result)))
        {
            __logError("wl_wmt_mactid_result([%pM-%d]) rc=%d", mactid_result.mac, mactid_result.tid, rc);
            return SCORE_ERR_INTERNAL;
        }

        SCORE_WMT_DB_LOCK();
        // refresh db stat
        if ((idx = _wmt_db_refresh_stats(&mactid_result)) < 0)
        {
            SCORE_WMT_DB_UNLOCK();
            return idx;
        }
    }

    // copy accumulated stats
    streamkey_result->tid = wmt_db[idx].tid;
    memcpy(streamkey_result->mac, wmt_db[idx].dst_mac, 6);
    streamkey_result->data_valid = IS_STREAM_ACC_STATS_VALID(&wmt_db[idx]) ? 1 : 0;
    if (streamkey_result->data_valid)
        streamkey_result->data = wmt_db[idx].acc_stats;
    else
        memset(&(streamkey_result->data), 0, sizeof(wmt_mactid_stats_t));

    if (streamkey_result->reset_on_read && streamkey_result->data_valid)
        wmt_db[idx].flags &= ~WMT_FLAG_ACC_STATS_VALID;

    SCORE_WMT_DB_UNLOCK();

    return SCORE_ERR_OK;
}

static int score_wmt_dhd_func(void *thread_data)
{
    while (!kthread_should_stop())
    {
        wmt_dhd_event_t *event;
        
        /* Process all pending events */
        while ((event = wmt_dhd_dequeue_event()) != NULL)
        {
            int idx = event->idx;
            wmt_mon_op_t op = event->op;
            struct completion *done = event->done;
            wmt_stream_mac_tid_t *entry;
            bcmFun_t *wl_wmt_mactid_op;
            wmt_param_mon_ops_t mactid_op;
            int rc;

            kfree(event);  /* Free event early */

            SCORE_WMT_DB_LOCK();
            
            /* Validate index and entry */
            if (idx < 0 || idx >= WMT_MAX_STREAMS)
            {
                __logError("Invalid idx=%d", idx);
                goto unlock_and_next_event;
            }

            entry = &wmt_db[idx];
            if (!IS_STREAM_VALID(entry))
                goto unlock_and_next_event;

            /* Copy data under lock */
            mactid_op.op = op;
            mactid_op.tid = entry->tid;
            memcpy(mactid_op.mac, entry->dst_mac, 6);
            mactid_op.tx_dev = entry->tx_dev;

            SCORE_WMT_DB_UNLOCK();

            /* Call driver function outside lock */
            if (op == WMT_MON_ENABLE)
                _wmt_bin_cfg_set(1 /*is_dhd*/, mactid_op.tx_dev);

            wl_wmt_mactid_op = bcmFun_get(BCM_FUN_ID_WMT_SCORE_DHD_MONITOR_OPS);
            if (!wl_wmt_mactid_op)
                goto next_event;

            if ((rc = wl_wmt_mactid_op(&mactid_op)))
            {
                __logError("wl_wmt_mactid_op([%pM-%d]) op=%d rc=%d dhd", 
                           mactid_op.mac, mactid_op.tid, mactid_op.op, rc);
                goto next_event;
            }

            /* Update state under lock */
            SCORE_WMT_DB_LOCK();
            entry = &wmt_db[idx];

            /* Re-validate entry after re-acquiring lock - it may have been deleted */
            if (!IS_STREAM_VALID(entry))
            {
                __logDebug("Entry idx=%d became invalid while processing op=%d", idx, op);
                goto unlock_and_next_event;
            }

            /* Additional validation: check if mac/tid still match */
            if (entry->tid != mactid_op.tid || memcmp(entry->dst_mac, mactid_op.mac, 6) != 0)
            {
                __logDebug("Entry idx=%d changed (tid %d->%d) while processing op=%d",
                           idx, mactid_op.tid, entry->tid, op);
                goto unlock_and_next_event;
            }

            if (op == WMT_MON_ENABLE)
            {
                active_mactid_count++;
                __logDebug("wl_wmt_mactid_op([%pM-%d]) monitor start active_cnt=%d", 
                           mactid_op.mac, mactid_op.tid, active_mactid_count);
            }
            else if (op == WMT_MON_DISABLE)
            {
                active_mactid_count--;
                memset(entry, 0, sizeof(wmt_stream_mac_tid_t));
                entry->idx_next = WMT_IDX_INVALID;
                entry->idx_prev = WMT_IDX_INVALID;
                __logDebug("wl_wmt_mactid_op([%pM-%d]) monitor stop active_cnt=%d", 
                           mactid_op.mac, mactid_op.tid, active_mactid_count);
            }
            else if (op == WMT_MON_GET_STATS)
            {
                _wmt_db_refresh_stats(&mactid_op);
                __logDebug("wl_wmt_mactid_op([%pM-%d]) monitor get_stats active_cnt=%d", 
                           mactid_op.mac, mactid_op.tid, active_mactid_count);
            }
            
unlock_and_next_event:
            SCORE_WMT_DB_UNLOCK();

next_event:
            if (done)
                complete(done);
        }

        set_current_state(TASK_INTERRUPTIBLE);
        schedule();
    }
    return 0;
}

static int _wmt_mac_tid_mon_op(uint8_t op, wmt_stream_mac_tid_t *entry)
{
    int is_dhd = IS_STREAM_DHD(entry);
    bcmFun_t *wl_wmt_mactid_op = bcmFun_get(is_dhd ? BCM_FUN_ID_WMT_SCORE_DHD_MONITOR_OPS : BCM_FUN_ID_WMT_SCORE_NIC_MONITOR_OPS);
    wmt_param_mon_ops_t mactid_op;
    int rc, idx;

    if (!wl_wmt_mactid_op)
    {
        __logError("BCM_FUN_ID_WMT_SCORE_%s_MONITOR_OPS is not registered", is_dhd ? "DHD" : "NIC");
        return SCORE_ERR_WMT_NO_CB_FUNC;
    }

    if (is_dhd)
    {
        /* Calculate index from entry pointer */
        idx = entry - wmt_db;

        if (op == WMT_MON_DISABLE)
            entry->flags |= WMT_FLAG_PENDING_DELETE;

        /* Enqueue event */
        wmt_dhd_enqueue_event(op, idx, NULL);
        return SCORE_ERR_OK;
    }
    if (op == WMT_MON_ENABLE)
        _wmt_bin_cfg_set(0 /*is_dhd*/, entry->tx_dev);

    mactid_op.op = op;
    mactid_op.tid = entry->tid;
    memcpy(mactid_op.mac, entry->dst_mac, 6);
    mactid_op.tx_dev = entry->tx_dev;

    if ((rc = wl_wmt_mactid_op(&mactid_op)))
    {
        __logError("wl_wmt_mactid_op([%pM-%d]) op=%d rc=%d", mactid_op.mac, mactid_op.tid, mactid_op.op, rc);
        return SCORE_ERR_INTERNAL;
    }

    if (op == WMT_MON_ENABLE)
        active_mactid_count++;
    else
    {
        active_mactid_count--;
        memset(entry, 0, sizeof(wmt_stream_mac_tid_t));
        entry->idx_next = WMT_IDX_INVALID;
        entry->idx_prev = WMT_IDX_INVALID;
    }

    __logDebug("wl_wmt_mactid_op([%pM-%d]) monitor %s active_cnt=%d", mactid_op.mac, mactid_op.tid, (mactid_op.op == WMT_MON_ENABLE)? "start" : "stop", active_mactid_count);
    return SCORE_ERR_OK;
}

void wmt_init(void)
{
    spin_lock_init(&score_wmt_db_lock);
    spin_lock_init(&wmt_dhd_event_lock);

    score_wmt_dhd_thread = kthread_run(score_wmt_dhd_func, NULL, "score_wmt_dhd");
    if (IS_ERR(score_wmt_dhd_thread)) {
        __logError("Failed to create score_wmt_dhd thread");
        score_wmt_dhd_thread = NULL;
        return;
    }

}

void wmt_uninit(void)
{
    wmt_dhd_event_t *event, *tmp;
    unsigned long flags;

    if (score_wmt_dhd_thread)
        kthread_stop(score_wmt_dhd_thread);

    /* Clean up event queue */
    spin_lock_irqsave(&wmt_dhd_event_lock, flags);
    list_for_each_entry_safe(event, tmp, &wmt_dhd_event_queue, list)
    {
        list_del(&event->list);
        kfree(event);
    }
    spin_unlock_irqrestore(&wmt_dhd_event_lock, flags);

    if (active_mactid_count > 0)
    {
        int idx;

        SCORE_WMT_DB_LOCK();
        for (idx=0; (idx < WMT_MAX_STREAMS) && active_mactid_count; idx++)
        {
            wmt_stream_mac_tid_t *entry = &wmt_db[idx];
            if (IS_STREAM_VALID(entry))
            {
                _wmt_db_del_mactid_ref(idx);

                if (_wmt_db_find_mac_tid_idx(idx, entry->tid, entry->dst_mac) < 0)    // last occurance of mac-tid, do disable
                {
                    _wmt_mac_tid_mon_op(WMT_MON_DISABLE, entry);
                }
                else
                {
                    memset(entry, 0, sizeof(wmt_stream_mac_tid_t));
                    entry->idx_next = WMT_IDX_INVALID;
                    entry->idx_prev = WMT_IDX_INVALID;
                }
            }
        }
        SCORE_WMT_DB_UNLOCK();
    }

}

/* Generate the string array using WMT_STAT-macro from bcm_score_defs.h */
char *wmt_stat_type_str[] = {
#define WMT_STAT(name, str, ...) str,
    WMT_STAT_GLOBAL_TYPE_LIST
    WMT_STAT_LINK_TYPE_LIST
#undef WMT_STAT
};

int score_wmt_cfg_show(struct seq_file *sf, void *v)
{
    int idx;
    {
        bcm_seq_printf(sf, "\nSCORE WMT active monitors\n");
        bcm_seq_printf(sf, "= i:stream === mac-tid ======= nxt prv flag =\n");

        SCORE_WMT_DB_LOCK();
        for (idx=0; idx<WMT_MAX_STREAMS; idx++)
        {
            wmt_stream_mac_tid_t *cur;
            if (!(wmt_db[idx].flags & WMT_FLAG_VALID))
                continue;
            cur = &wmt_db[idx];
            bcm_seq_printf(sf, " %2d: %04x [%pM-%d]", idx, cur->stream_key.val, cur->dst_mac, cur->tid);
            if (cur->idx_next == WMT_IDX_INVALID)
                bcm_seq_printf(sf, "   ");
            else                
                bcm_seq_printf(sf, " %2d", cur->idx_next);
            if (cur->idx_prev == WMT_IDX_INVALID)
                bcm_seq_printf(sf, "   ");
            else                
                bcm_seq_printf(sf, " %2d", cur->idx_prev);
            bcm_seq_printf(sf, "   %2x\n", cur->flags);
        }
        bcm_seq_printf(sf, "\n    %d active mac-tid monitoring\n", active_mactid_count);
        SCORE_WMT_DB_UNLOCK();
    }
    {
        wmt_param_bin_cfg_t bin_cfg;
        int bin;

        bcm_seq_printf(sf, "\n\nSCORE WMT bins configurations\n");
        bcm_seq_printf(sf, "== stat_type ========= bin_limits==========\n");

        bin_cfg.op = WMT_BIN_CFG_GET;
        if (wmt_bin_cfg(&bin_cfg) < 0)
        {
            bcm_seq_printf(sf, "wl bin_cfg callback not registered!!\n");
            return 0;
        }

        for (idx = 0; idx < WMT_STAT_TYPE_MAX; idx++)
        {
            bcm_seq_printf(sf, "%s (%d):[ ", wmt_stat_type_str[idx], idx);
            for (bin = 0; bin < bin_cfg.cfg[idx].bin_count-1; bin++)
                bcm_seq_printf(sf, "%u ", bin_cfg.cfg[idx].bin_threshold[bin]);
            bcm_seq_printf(sf, "]\n");
        }
 
        bcm_seq_printf(sf, "\n");
    }
 
    return 0;
}

