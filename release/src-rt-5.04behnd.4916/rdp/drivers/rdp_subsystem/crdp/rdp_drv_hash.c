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

#include "rdp_drv_hash.h"

#if defined(RDP_SIM)
#include "sim_support.h"
#endif

static bcmcli_entry *hash_dir;
dev_log_id log_id_hash;

#define ASSERT(cond)       ({ __attribute__((unused)) int dummy_assert = 1/(cond); })

#define TABLE_IDX   0
#define POLLING_TIME_OUT  1000

static __attribute__((unused))  bcmos_errno drv_hast_cli_init(bcmcli_entry *parent_dir);

static const uint32_t tbl_num_of_engines = HASH_NUM_OF_ENGINES;
static const uint32_t tbl_num_of_entries = HASH_TOTAL_LINES;
static const uint32_t tbl_eng_num_of_entries = HASH_ENG_LINES;
static const uint32_t tbl_hash_result_mask = HASH_ENG_LINES - 1;
static const uint32_t tbl_key_bit_len = 60;
static const uint32_t tbl_key_extra_bit_len = 4;
static const uint32_t tbl_key_byte_len = 7;
static const uint32_t tbl_ctx_word_len = 2;
static const uint32_t tbl_ctx_len_shift = 0;
static const uint32_t tbl_ctx_byte_len = HASH_CONTEXT_LEN;
static const uint32_t tbl_key_tbl_cfg_byte_offset = 7;

typedef struct 
{
    uint32_t engine_capacity[HASH_NUM_OF_ENGINES];
    uint32_t tbl_full;
    uint32_t cam_hit;
} hash_debug_statistics;

static hash_debug_statistics hash_stat = {};

#define MAP_KEY_IDX_TO_CTX_IDX(key_idx) ((key_idx % HASH_ENG_LINES) + \
    ((key_idx / HASH_ENG_LINES) * tbl_eng_num_of_entries))

#if !(defined(RDP_SIM) && !defined(CONFIG_BRCM_QEMU))
static bcmos_errno _drv_hash_cam_wait_indirect(void)
{
    int time_out = POLLING_TIME_OUT;
    bcmos_bool is_done = 0;
    bcmos_errno rc = BCM_ERR_OK;

    for (time_out = POLLING_TIME_OUT; time_out > 0; time_out--)
    {
        rc = bcmolt_drv_hash_cam_indirect_op_done_get(TABLE_IDX, &is_done);
        if (rc)
            return rc;

        if (is_done)
            break;
    }

    if (!is_done)
        return BCM_ERR_INTERNAL;

    return BCM_ERR_OK;
}

static bcmos_errno _drv_hash_encode_cam_key(uint8_t *key_p, uint8_t *encode_mask,
    hash_cam_indirect_key_in *_indirect_key)
{
    bcmos_errno rc = BCM_ERR_OK;

    memcpy(_indirect_key->key_in, key_p, HASH_KEY_LEN);

    return rc;
}


static bcmos_errno _drv_hash_decode_cam_key(hash_cam_indirect_key_out *_indirect_key, uint8_t *key_p)
{
    bcmos_errno rc = BCM_ERR_OK;

    memcpy(key_p, _indirect_key->key_out, HASH_KEY_LEN);

    return rc;
}


static bcmos_errno _drv_hash_cam_entry_read(uint16_t cam_idx,
    bcmos_bool *valid, uint8_t *key_p)
{
    hash_cam_indirect_key_out key;
    uint8_t _valid;
    bcmos_errno rc = BCM_ERR_OK;

    rc = bcmolt_drv_hash_cam_indirect_addr_set(TABLE_IDX, 0, cam_idx);
    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_op_set(TABLE_IDX, CAM_READ_CMD);
    rc = rc ? rc : _drv_hash_cam_wait_indirect();
    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_vlid_out_get(TABLE_IDX, &_valid);
    if (rc)
        return BCM_ERR_INTERNAL; /* Validation failure, bad input */

    if (valid)
        *valid = _valid;

    if (!_valid)
        return BCM_ERR_NOENT;

    if (!key_p)
        return BCM_ERR_OK;

    rc = bcmolt_drv_hash_cam_indirect_key_out_get(TABLE_IDX, 0, &key);

    _drv_hash_decode_cam_key(&key, key_p);

    return BCM_ERR_OK;
}


static uint8_t _drv_hash_cam_free_idx_get(void)
{
    uint8_t cam_idx;
    bcmos_errno rc;

    for (cam_idx = 0; cam_idx < HASH_CAM_NUM_ENTRIES; cam_idx++)
    {
        rc = _drv_hash_cam_entry_read(cam_idx, NULL, NULL);
        if (rc)
        {
            if (rc == BCM_ERR_NOENT)
                break; /* Empty slot found */

            return HASH_CAM_NUM_ENTRIES;
        }
    }

    return cam_idx;
}

static bcmos_errno _drv_hash_rule_cam_find(uint8_t *key_p, hash_result_t *hash_res)
{
    hash_cam_indirect_key_in indirect_key_in;
    uint8_t cam_idx;
    bcmos_bool cam_match;
    bcmos_errno rc = BCM_ERR_OK;

    rc = _drv_hash_encode_cam_key(key_p, NULL, &indirect_key_in);

    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_key_in_set(TABLE_IDX, 0, &indirect_key_in);
    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_op_set(TABLE_IDX, CAM_SEARCH_CMD);
    if (rc)
        return rc;

    rc = _drv_hash_cam_wait_indirect();

    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_rslt_get(TABLE_IDX, &cam_match, &cam_idx);
    if (rc)
        return rc;

    if (cam_match)
    {
        hash_res->match = HASH_LKP_MATCH_IN_CAM;
        hash_res->match_idx = cam_idx;
    }
    else
    {
        cam_idx = _drv_hash_cam_free_idx_get();

        if (cam_idx < HASH_CAM_NUM_ENTRIES && hash_res->first_free_idx == HASH_INVALID_IDX)
            hash_res->first_free_idx = GET_ABS_HASH_INDEX(cam_idx);
    }

    return rc;
}
#endif

static bcmos_errno _drv_hash_read_ram_context(uint32_t idx, uint8_t *ctx_p)
{
    uint32_t word_idx, i;
    uint32_t ctx;
    bcmos_errno rc = BCM_ERR_OK;

    word_idx = idx << tbl_ctx_len_shift;

    for (i = 0; !rc && i < tbl_ctx_word_len; i++)
    {
        if (i != (tbl_ctx_word_len - 1))
        {
            rc = bcmolt_drv_hash_context_ram_context_get(TABLE_IDX, (word_idx + i),
                (uint32_t *)(ctx_p + (i * sizeof(uint32_t))));
        }
        else
        {
            rc = bcmolt_drv_hash_context_ram_context_get(TABLE_IDX, (word_idx + i), &ctx);
            if (!rc)
                *(uint16_t *)(ctx_p +  + (i * sizeof(uint32_t))) = (uint16_t)(ctx >> 16);
        }
    }
    return rc;
}


static bcmos_errno _drv_hash_write_ram_context(uint32_t idx,uint8_t *ctx_p)
{
    uint32_t word_idx, i;
    bcmos_errno rc = BCM_ERR_OK;

    word_idx = idx << tbl_ctx_len_shift;

    for (i = 0; i < tbl_ctx_word_len; i++) 
    {
        if (i != (tbl_ctx_word_len - 1))
        {
            rc = rc ? rc : bcmolt_drv_hash_context_ram_context_set(TABLE_IDX, (word_idx + i),
                *(uint32_t *)(ctx_p + (i * sizeof(uint32_t))));
            BCM_LOG(DEBUG, log_id_hash, "_drv_hash_write_ram_context: word_idx: %d = 0x%08x\n",
                word_idx + i, *(uint32_t *)(ctx_p + (i * sizeof(uint32_t))));
        }
        else
        {
            rc = rc ? rc : bcmolt_drv_hash_context_ram_context_set(TABLE_IDX, (word_idx + i),
                *(uint16_t *)(ctx_p + (i * sizeof(uint32_t))) << 16);
            BCM_LOG(DEBUG, log_id_hash, "_drv_hash_write_ram_context: word_idx: %d = 0x%08x\n",
                word_idx + i, *(uint16_t *)(ctx_p + (i * sizeof(uint32_t))) << 16);
        }
    }

    return rc;
}

static void _drv_hash_create_key_and_internal_context(uint8_t table_id, uint8_t *key_p, uint8_t *hash_key)
{
    memcpy(hash_key, key_p, tbl_key_byte_len);
    hash_key[tbl_key_tbl_cfg_byte_offset] = (table_id << 1);
}


static bcmos_errno _drv_hash_read_key_and_internal_context(uint32_t entry_idx, uint8_t *key_p)
{
    uint32_t word_idx = entry_idx * sizeof(uint32_t);
    bcmos_errno rc = BCM_ERR_OK;

    rc = bcmolt_drv_hash_ram_hash_ram_get(TABLE_IDX, word_idx++, (uint32_t *)(key_p + 0));
    rc = rc ? rc : bcmolt_drv_hash_ram_hash_ram_get(TABLE_IDX, word_idx++, (uint32_t *)(key_p + 4));

    return rc;
}


static bcmos_errno _drv_hash_write_key_and_internal_context(uint32_t entry_idx, uint8_t *key_p)
{
    uint32_t word_idx = entry_idx * sizeof(uint32_t);
    bcmos_errno rc = BCM_ERR_OK;

    BCM_LOG(DEBUG, log_id_hash, " word_idx= %d  key[0] = 0x%08x  key[1] = 0x%08x\n",
        word_idx, *(uint32_t *)(key_p + 0), *(uint32_t *)(key_p + 4));

    rc = bcmolt_drv_hash_ram_hash_ram_set(TABLE_IDX, word_idx++, *(uint32_t *)(key_p + 0));
    rc = rc ? rc : bcmolt_drv_hash_ram_hash_ram_set(TABLE_IDX, word_idx++, *(uint32_t *)(key_p + 4));

    return rc;
}


static bcmos_errno _drv_hash_rule_insert(uint32_t key_idx, uint8_t *key_p, uint8_t *ctx_p)
{
    bcmos_errno rc = BCM_ERR_OK;
    uint32_t ctx_idx = MAP_KEY_IDX_TO_CTX_IDX(key_idx);

    BCM_LOG(DEBUG, log_id_hash, "_drv_hash_rule_insert: key_idx = %d ; ctx_idx = %d\n", key_idx, ctx_idx);

    rc = _drv_hash_write_ram_context(ctx_idx, ctx_p);
    rc = rc ? rc : _drv_hash_write_key_and_internal_context(key_idx, key_p);

    return rc;
}

#if !(defined(RDP_SIM) && !defined(CONFIG_BRCM_QEMU))
static bcmos_errno _drv_hash_cam_modify_context(uint8_t cam_idx, uint8_t *ctx_p)
{
    uint32_t word_idx, i;
    bcmos_errno rc = BCM_ERR_OK;

    word_idx = cam_idx << tbl_ctx_len_shift;

    for (i = 0; i < tbl_ctx_word_len; i++)
    {
        BCM_LOG(DEBUG, log_id_hash, "_drv_hash_cam_modify_context: word_idx %d = 0x%08x\n",
            word_idx, *(uint32_t *)(ctx_p + (i * HASH_TABLES_NUM)));
        rc = rc ? rc : bcmolt_drv_hash_cam_context_ram_context_cam_set(TABLE_IDX,
            (word_idx + i), *(uint32_t *)(ctx_p + (i * HASH_TABLES_NUM)));
    }

    return rc;
}

static bcmos_errno _drv_hash_cam_remove_index(uint32_t entry_idx)
{
    uint8_t cam_idx;
    bcmos_errno rc = BCM_ERR_OK;

    cam_idx = GET_CAM_INDEX(entry_idx);

    rc = bcmolt_drv_hash_cam_indirect_addr_set(TABLE_IDX, 0, cam_idx);
    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_vlid_in_set(TABLE_IDX, 0);
    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_op_set(TABLE_IDX, CAM_WRITE_CMD);
    rc = rc ? rc : _drv_hash_cam_wait_indirect();

    return rc;
}

static bcmos_errno _drv_hash_rule_cam_insert(uint8_t *key_p, uint8_t *ctx_p)
{
    hash_cam_indirect_key_in indirect_key_in;
    uint32_t cam_idx;
    bcmos_errno rc = BCM_ERR_OK;

    cam_idx = _drv_hash_cam_free_idx_get();

    if (cam_idx == HASH_CAM_NUM_ENTRIES)
        return BCM_ERR_NOMEM; /* CAM table is full */

    rc = _drv_hash_cam_modify_context(cam_idx, ctx_p);

    rc = rc ? rc : _drv_hash_encode_cam_key(key_p, NULL, &indirect_key_in);

    BCM_LOG(DEBUG, log_id_hash, "_drv_hash_rule_cam_insert: cam_idx = %d  indirect_key_in[0] = 0x%08x  indirect_key_in[1] = 0x%08x\n",
       cam_idx, indirect_key_in.key_in[0], indirect_key_in.key_in[1]);

    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_vlid_in_set(TABLE_IDX, 1);
    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_addr_set(TABLE_IDX, 0, cam_idx);
    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_key_in_set(TABLE_IDX, 0, &indirect_key_in);
    rc = rc ? rc : bcmolt_drv_hash_cam_indirect_op_set(TABLE_IDX, CAM_WRITE_CMD);
    rc = rc ? rc : _drv_hash_cam_wait_indirect();

    return rc;
}
#endif

#if defined (SIMULATION_BUILD)
static bcmos_errno _drv_hash_remove_index(uint32_t entry_idx)
{
    return BCM_ERR_OK;
}
#else
static bcmos_errno bcmolt_drv_hash_ram_hash_ram_set_128(uint8_t hash_id, uint32_t word_idx, __uint128_t data)
{
    BCMOLT_DRV_RAM_WRITE_128(hash_id, word_idx, HASH, RAM_HASH_RAM, data);
    return BCM_ERR_OK;
}

static bcmos_errno _drv_hash_remove_index(uint32_t entry_idx)
{
    uint32_t word_idx = entry_idx * sizeof(uint32_t);

    return bcmolt_drv_hash_ram_hash_ram_set_128(TABLE_IDX, word_idx, 0);
}
#endif

bcmos_errno drv_hash_init(hash_lkup_tbl_cfg_cntxt_cfg *lkup_tbl_cfg_cntxt_cfg, hash_mask *mask)
{
    uint32_t tbl_cfg_id;
    bcmos_errno rc = BCM_ERR_OK;
    static bcmos_bool first_time = 1; 

    if (first_time)
    {
        /* If a user wants to see the hash_log messages, he needs to set the log level. */
        log_id_hash = bcm_dev_log_id_register("hash_log", DEV_LOG_LEVEL_NO_LOG, DEV_LOG_ID_TYPE_BOTH);
        first_time = 0;
    }
    
    bcmolt_drv_hash_general_configuration_auto_init_en_set(TABLE_IDX, 1);
    {
#if defined (SIMULATION_BUILD)
        bcmos_bool auto_init_en = sim_platform_using_emu() &&
            sim_platform_shmem_get_emu_available_from_name("HASH", TABLE_IDX,"") ? BCMOS_TRUE : BCMOS_FALSE;
#elif defined (CONFIG_BCM_QEMU_SIM)
        bcmos_bool auto_init_en = BCMOS_FALSE;
#else
        bcmos_bool auto_init_en = BCMOS_TRUE;
#endif   
        while (auto_init_en && rc == BCM_ERR_OK)
        {
            rc = bcmolt_drv_hash_general_configuration_auto_init_en_get(TABLE_IDX, &auto_init_en);
            bcmos_usleep(1*BCM_HW_POLL_INTERVAL_US);
        }
        for (tbl_cfg_id = HASH_TABLE_CFG_0; tbl_cfg_id <= HASH_TABLE_CFG_7; tbl_cfg_id++)
        {
            bcmolt_drv_hash_lkup_tbl_cfg_cntxt_cfg_set(TABLE_IDX, tbl_cfg_id,
                &lkup_tbl_cfg_cntxt_cfg[tbl_cfg_id]);
            bcmolt_drv_hash_mask_set(TABLE_IDX, tbl_cfg_id, &mask[tbl_cfg_id]);
        }
    }

    return rc;
}

/*********************/
/* External HASH API */
/*********************/

bcmos_errno drv_hash_rule_find(rdd_hash_table table_id, uint8_t *key_p, hash_result_t *hash_res)
{
    uint32_t key[2], eng_idx, entry_idx, word_idx;
    uint16_t eng_hash_result[HASH_NUM_OF_ENGINES];
    uint8_t key_p_swapped[HASH_KEY_LEN];
    hash_mask mask;
    bcmos_errno rc = BCM_ERR_OK;

    hash_res->match = HASH_LKP_MISS;
    hash_res->first_free_idx = HASH_INVALID_IDX;

    bcmolt_drv_hash_mask_get(TABLE_IDX, table_id, &mask);

    *(uint32_t *)&key_p_swapped[0] = swap4bytes(*(uint32_t *)&key_p[0] & mask.maskh);
    *(uint32_t *)&key_p_swapped[4] = swap4bytes(*(uint32_t *)&key_p[4] & (mask.maskl << 4));

    BCM_LOG(DEBUG, log_id_hash, "drv_hash_rule_find() key: 0x%08x  0x%08x\n", *(uint32_t *)&key_p_swapped[0], *(uint32_t *)&key_p_swapped[4]);

    for (eng_idx = 0; eng_idx < tbl_num_of_engines; eng_idx++)
    {
        /* engine 0,4,8,12 has the same 1st polynom, engine 1,5,9,13 has the same 2nd polynom ,
         * engine 2,6,10,14 has the same 3rd polynom engine 3,7,11 has the same 4th polynom */
        eng_hash_result[eng_idx] =  rdd_crc_bit_by_bit_hash(key_p_swapped, tbl_key_bit_len, HASH_CRC_BYTE_SIZE, (crc16_polynom_t)eng_idx, 0);

        eng_hash_result[eng_idx] &= tbl_hash_result_mask;

        entry_idx = (eng_idx * HASH_ENG_LINES) + eng_hash_result[eng_idx];

        word_idx = entry_idx * 4;

        rc = bcmolt_drv_hash_ram_hash_ram_get(TABLE_IDX, word_idx++, &key[0]);
        rc = rc ? rc : bcmolt_drv_hash_ram_hash_ram_get(TABLE_IDX, word_idx++, &key[1]);
        if (rc)
            return rc;

        if (key[0] == 0 && key[1] == 0)
        {
            if (hash_res->first_free_idx == HASH_INVALID_IDX)
            {
                hash_res->first_free_idx = entry_idx;
                hash_res->eng_idx = eng_idx;
            }
            continue;
        }

        if (((key[0] & mask.maskh) == (*(uint32_t *)key_p & mask.maskh)) &&
            ((key[1] & (mask.maskl << 1)) == (*(uint32_t *)(key_p + 4) & (mask.maskl << 1))))
        {
            BCM_LOG(DEBUG, log_id_hash, "drv_hash_rule_find: entry found\n");
            hash_res->match = HASH_LKP_MATCH_IN_TABLE;
            hash_res->match_idx = entry_idx;
            break;
        }
    }

#if !(defined(RDP_SIM) && !defined(CONFIG_BRCM_QEMU))
    rc = _drv_hash_rule_cam_find(key_p, hash_res);
#endif

    return rc;
}


bcmos_errno drv_hash_rule_add(rdd_hash_table table_id, uint8_t *key_p, uint8_t *ctx_p, uint8_t ctx_len,
    uint32_t *entry_index)
{
    uint8_t hash_key[HASH_KEY_LEN] = {};
    hash_result_t hash_res = {};
    bcmos_errno rc = BCM_ERR_OK;
    uint8_t hash_ctx[HASH_CONTEXT_LEN] = {};

    ASSERT(ctx_len <= sizeof(hash_ctx));

    memcpy(hash_ctx, ctx_p, ctx_len);

    _drv_hash_create_key_and_internal_context(table_id, key_p, hash_key);

    BCM_LOG(DEBUG, log_id_hash, "drv_hash_rule_add() key: 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x\n",
        hash_key[0], hash_key[1], hash_key[2], hash_key[3], hash_key[4], hash_key[5], hash_key[6], hash_key[7]);
    BCM_LOG(DEBUG, log_id_hash, "drv_hash_rule_add() context: 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x\n",
        hash_ctx[0], hash_ctx[1], hash_ctx[2], hash_ctx[3], hash_ctx[4], hash_ctx[5]);

    rc = drv_hash_rule_find(table_id, hash_key, &hash_res);
    if (rc)
        return rc;

    BCM_LOG(DEBUG, log_id_hash, "drv_hash_rule_add: hash_res.match = %d  hash_res.match_idx = %d  hash_res.first_free_idx = %d\n",
        hash_res.match, hash_res.match_idx, hash_res.first_free_idx);

    if (hash_res.match != HASH_LKP_MISS)
    {
        BCM_LOG(DEBUG, log_id_hash, "drv_hash_rule_add: already\n");
        return BCM_ERR_ALREADY;
    }

    if (hash_res.first_free_idx == HASH_INVALID_IDX) /* this means no free place in hash or cam table was found */
    {
        hash_stat.tbl_full++;
        return BCM_ERR_NOMEM;
    }

#if !(defined(RDP_SIM) && !defined(CONFIG_BRCM_QEMU))
    if (IS_INDEX_IN_CAM(hash_res.first_free_idx))
    {
        rc = _drv_hash_rule_cam_insert(hash_key, hash_ctx);
        if (!rc)
            hash_stat.cam_hit++;
        return rc;
    }
#endif

    rc = _drv_hash_rule_insert(hash_res.first_free_idx, hash_key, hash_ctx);

    if (entry_index)
        *entry_index = hash_res.first_free_idx;

    hash_stat.engine_capacity[hash_res.eng_idx]++; 

    return rc;
}


bcmos_errno drv_hash_rule_modify(rdd_hash_table table_id, uint8_t *key_p, uint8_t *ctx_p, uint8_t ctx_len)
{
    uint8_t hash_key[HASH_KEY_LEN] = {};
    hash_result_t hash_res = {};
    bcmos_errno rc = BCM_ERR_OK;
    uint8_t hash_ctx[HASH_CONTEXT_LEN] = {};

    ASSERT(ctx_len <= sizeof(hash_ctx));

    memcpy(hash_ctx, ctx_p, ctx_len);

    _drv_hash_create_key_and_internal_context(table_id, key_p, hash_key);

    rc = drv_hash_rule_find(table_id, hash_key, &hash_res);
    if (rc)
        return rc;

    if (hash_res.match == HASH_LKP_MISS)
        return BCM_ERR_NOENT;

#if !(defined(RDP_SIM) && !defined(CONFIG_BRCM_QEMU))
    if (IS_INDEX_IN_CAM(hash_res.match_idx))
        return _drv_hash_cam_modify_context(hash_res.match_idx, hash_ctx);
#endif

    rc = _drv_hash_write_ram_context(hash_res.match_idx, hash_ctx);
    rc = rc ? rc : _drv_hash_write_key_and_internal_context(hash_res.match_idx, hash_key);

    return rc;
}


bcmos_errno drv_hash_rule_delete(rdd_hash_table table_id, uint8_t *key_p)
{
    uint8_t hash_key[HASH_KEY_LEN] = {};
    hash_result_t hash_res = {};
    bcmos_errno rc = BCM_ERR_OK;

    _drv_hash_create_key_and_internal_context(table_id, key_p, hash_key);

    rc = drv_hash_rule_find(table_id, hash_key, &hash_res);
    if (rc)
        return rc;

    if (hash_res.match == HASH_LKP_MISS)
        return BCM_ERR_NOENT;

#if !(defined(RDP_SIM) && !defined(CONFIG_BRCM_QEMU))
    if (IS_INDEX_IN_CAM(hash_res.match_idx))
         return _drv_hash_cam_remove_index(hash_res.match_idx);
#endif

    rc = _drv_hash_remove_index(hash_res.match_idx);
    if (rc)
        return rc;

    hash_stat.engine_capacity[hash_res.eng_idx]--;
    return rc;
}


bcmos_errno drv_hash_rule_read(rdd_hash_table table_id, uint8_t *key_p,
    uint8_t *ctx_p, uint8_t ctx_len)
{
    uint8_t hash_key[HASH_KEY_LEN] = {};
    uint8_t hash_ctx[HASH_CONTEXT_LEN] = {};
    hash_result_t hash_res = {};
    bcmos_errno rc = BCM_ERR_OK;

    ASSERT(ctx_len <= sizeof(hash_ctx));

    _drv_hash_create_key_and_internal_context(table_id, key_p, hash_key);

    rc = drv_hash_rule_find(table_id, hash_key, &hash_res);
    if (rc)
        return rc;

    if (hash_res.match == HASH_LKP_MISS)
        return BCM_ERR_NOENT;

    rc = _drv_hash_read_ram_context(hash_res.match_idx, hash_ctx);
    if (!rc)
        memcpy(ctx_p, &hash_ctx, tbl_ctx_byte_len);

    rc = rc ? rc : _drv_hash_read_key_and_internal_context(hash_res.match_idx, hash_key);
    if (!rc)
        memcpy(key_p, hash_key, tbl_key_byte_len);

    return rc;
}

bcmos_errno drv_hash_rule_direct_delete(rdd_hash_table table_id, uint32_t entry_index)
{
    bcmos_errno rc;

#if !(defined(RDP_SIM) && !defined(CONFIG_BRCM_QEMU))
    if (IS_INDEX_IN_CAM(entry_index))
         return _drv_hash_cam_remove_index(entry_index);
#endif

    rc = _drv_hash_remove_index(entry_index);
    if (rc)
        return rc;

    hash_stat.engine_capacity[entry_index/HASH_ENG_LINES]--;

    return BCM_ERR_OK;
}


bcmos_errno drv_hash_rule_direct_key_read(rdd_hash_table table_id, uint32_t entry_idx, uint8_t *buf_p)
{
    uint32_t key[2], word_idx;
    bcmos_errno rc = BCM_ERR_OK;

    word_idx = entry_idx * 4;

    rc = bcmolt_drv_hash_ram_hash_ram_get(TABLE_IDX, word_idx++, &key[0]);
    rc = rc ? rc : bcmolt_drv_hash_ram_hash_ram_get(TABLE_IDX, word_idx++, &key[1]);

    *(uint32_t *)(buf_p + 0) = key[0];
    *(uint32_t *)(buf_p + 4) = key[1];

    BCM_LOG(DEBUG, log_id_hash, "drv_hash_rule_direct_read: *(uint32_t *)buf_p = 0x%08x  *(uint32_t *)buf_p + 4) = 0x%08x\n",
        *(uint32_t *)buf_p, *(uint32_t *)(buf_p + 4));

    return rc;
}

bcmos_errno drv_hash_rule_direct_key_write(rdd_hash_table table_id, uint32_t entry_idx, uint8_t *buf_p)
{
    uint32_t word_idx;
    bcmos_errno rc = BCM_ERR_OK;

    word_idx = entry_idx * 4;

    rc = bcmolt_drv_hash_ram_hash_ram_set(TABLE_IDX, word_idx++, *(uint32_t *)(buf_p + 0));
    rc = rc ? rc : bcmolt_drv_hash_ram_hash_ram_set(TABLE_IDX, word_idx++, *(uint32_t *)(buf_p + 4));

    return rc;
}

bcmos_errno drv_hash_rule_direct_context_read(rdd_hash_table table_id, uint32_t entry_idx, uint8_t *ctx, uint8_t ctx_len)
{
    bcmos_errno rc;
    uint8_t hash_ctx[HASH_CONTEXT_LEN] = {};

    ASSERT(ctx_len <= HASH_CONTEXT_LEN);

    rc = _drv_hash_read_ram_context(entry_idx, hash_ctx);
    if (rc)
        return rc;

    memcpy(ctx, hash_ctx, ctx_len);

    return BCM_ERR_OK;
}

bcmos_errno drv_hash_rule_direct_context_write(rdd_hash_table table_id, uint32_t entry_idx, uint8_t *ctx, uint8_t ctx_len)
{
    uint8_t hash_ctx[HASH_CONTEXT_LEN] = {};

    ASSERT(ctx_len <= HASH_CONTEXT_LEN);

    memcpy(hash_ctx, ctx, ctx_len);
    return _drv_hash_write_ram_context(entry_idx, hash_ctx);
}

/******************************************************************************/
/*                                                                            */
/* Driver shell functions                                                     */
/*                                                                            */
/******************************************************************************/

#ifdef USE_BDMF_SHELL

static bcmos_errno _hash_cli_print_stat(bcmcli_session *session, const bcmcli_cmd_parm parm[], uint16_t n_parms)
{
    uint8_t eng_idx;
    uint32_t num_of_occupied_entries = 0;

    num_of_occupied_entries = 0;
    bcmcli_print(session, "IPTV:\n");
    for (eng_idx = 0; eng_idx < HASH_NUM_OF_ENGINES; eng_idx++)
    {
        uint32_t eng_stat = hash_stat.engine_capacity[eng_idx];
        if (eng_stat)
        {
            bcmcli_print(session, "engine_capacity %d: %d\n", eng_idx, eng_stat);
            num_of_occupied_entries += eng_stat;
        }
    }
    if (hash_stat.tbl_full)
        bcmcli_print(session, "No empty entry state: %d\n", hash_stat.tbl_full);
#if !(defined(RDP_SIM) && !defined(CONFIG_BRCM_QEMU))
    if (hash_stat.cam_hit)
        bcmcli_print(session, "Cam hit state: %d\n", hash_stat.cam_hit);
#endif
    if (num_of_occupied_entries)
        bcmcli_print(session, "table utilization: %d percent\n",
            num_of_occupied_entries*100/tbl_num_of_entries);
    return BCM_ERR_OK;
}

static bcmos_errno _hash_cli_print_handler(bcmcli_session *session, const bcmcli_cmd_parm parm[], uint16_t n_parms)
{
    rdd_hash_table table_id;
    uint32_t cnt = 0;
    hash_mask mask;

    table_id = (int32_t)parm[0].value.number;

    bcmcli_print(session, "Hash table: ");

    switch((int32_t)table_id)
    {
        case HASH_TABLE_IPTV:
            bcmcli_print(session, "IPTV\n");
            break;
        default:
            break;
    }

    bcmolt_drv_hash_pm_counters_srchs_get(TABLE_IDX, &cnt);
    bcmcli_print(session, "Search: %d\n", cnt);

    bcmolt_drv_hash_pm_counters_hits_get(TABLE_IDX, &cnt);
    bcmcli_print(session, "Hits: %d\n", cnt);

    bcmolt_drv_hash_pm_counters_miss_get(TABLE_IDX, &cnt);
    bcmcli_print(session, "Miss: %d\n", cnt);

    bcmolt_drv_hash_mask_get(TABLE_IDX, HASH_TABLE_IPTV, &mask);
    bcmcli_print(session, "IPTV lookup mask: high = 0x%08x  low = 0x%08x\n", mask.maskh, mask.maskl);

    return BCM_ERR_OK;
}

static __attribute__((unused))  bcmos_errno drv_hast_cli_init(bcmcli_entry *parent_dir)
{
    static bcmcli_enum_val hash_id_enum_table[] = {
        { .name = "iptv", .val = HASH_TABLE_IPTV},
        BCMCLI_ENUM_LAST
    };

    if (hash_dir)
    {
        return BCM_ERR_ALREADY;
    }
#ifdef ONU
    ag_drv_hash_cli_init(parent_dir);
#endif

    hash_dir = bcmcli_dir_find(parent_dir, "hash");
    if (hash_dir == NULL)
    {
        hash_dir = bcmcli_dir_add(parent_dir, "hash", "HASH debug CLI commands", BCMCLI_ACCESS_DEBUG, NULL);
    }
    BCMCLI_MAKE_CMD(hash_dir, "print", "Print Hash Info", _hash_cli_print_handler,
        BCMCLI_MAKE_PARM_ENUM("id", "Hash id", hash_id_enum_table, BCMCLI_PARM_FLAG_NONE));
    BCMCLI_MAKE_CMD_NOPARM(hash_dir, "stat", "Print hash statistics", _hash_cli_print_stat);

    return BCM_ERR_OK;
}

void drv_hash_cli_exit(bdmfmon_handle_t driver_dir)
{
    if (hash_dir)
    {
        bdmfmon_token_destroy(hash_dir);
        hash_dir = NULL;
    }
}
#endif
