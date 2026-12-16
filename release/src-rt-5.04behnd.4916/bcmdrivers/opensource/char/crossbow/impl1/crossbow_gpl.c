/*
  <:copyright-BRCM:2023:DUAL/GPL:standard
   
  Copyright (c) 2023 Broadcom 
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
*
* File Name  : crossbow_gpl.c
*
* Description: Crossbow GPL Driver
*
*******************************************************************************
*/

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/slab.h>
#include <linux/device.h>
#include <linux/dma-mapping.h>
#include <linux/bcm_log.h>
#include <linux/kthread.h>
#include <linux/nbuff.h>
#include <linux/blog.h>
#include <linux/bcm_skb_defines.h>
#include <linux/debugfs.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <net/ipv6.h>
#include "shared_utils.h"
#include <bcm_OS_Deps.h>
#include <linux/dma-map-ops.h>
#include "bcm_rsvmem.h"

#include "crossbow_gpl.h"
#include "crossbow_gpl_hooks.h"

#define CROSSBOW_GPL_NAME_SIZE  32

#define isLogDebug bcmLog_logIsEnabled(BCM_LOG_ID_CROSSBOW, BCM_LOG_LEVEL_DEBUG)
#define __logDebug(fmt, arg...)   BCM_LOG_DEBUG(BCM_LOG_ID_CROSSBOW, fmt, ##arg)
#define __logInfo(fmt, arg...)    BCM_LOG_INFO(BCM_LOG_ID_CROSSBOW, fmt, ##arg)
#define __logNotice(fmt, arg...)  BCM_LOG_NOTICE(BCM_LOG_ID_CROSSBOW, fmt, ##arg)
#define __logError(fmt, arg...)   BCM_LOG_ERROR(BCM_LOG_ID_CROSSBOW, fmt, ##arg)

typedef struct {
    void __iomem *virt;
    crossbow_phys_addr_t phys;
} crossbow_gpl_block_t;

typedef struct {
    struct platform_device *pdev;
    crossbow_gpl_block_t block;
    int irq[CROSSBOW_IRQ_MAX];
    /* debugfs dir useful for FPI builds only */
    struct dentry *debugfs_dir;
} crossbow_gpl_t;

static crossbow_gpl_t crossbow_gpl_g;
struct crossbow_gpl_dpi_hooks dpi_hooks;

static struct device *crossbow_dummy_dev_g;

/*******************************************************************************
 *
 * Scratchpad functions
 *
 *******************************************************************************/

#include <board.h>

int crossbow_gpl_nvram_get(char *key, char *buf, int len)
{
    return kerSysScratchPadGet(key, buf, len);
}

int crossbow_gpl_nvram_set(char *key, char *buf, int len)
{
    return kerSysScratchPadSet(key, buf, len);
}

EXPORT_SYMBOL(crossbow_gpl_nvram_get);
EXPORT_SYMBOL(crossbow_gpl_nvram_set);

/*******************************************************************************
 *
 * Memory Management
 *
 *******************************************************************************/

static int __init crossbow_dummy_device_alloc(void)
{
    if(crossbow_dummy_dev_g == NULL)
    {
        crossbow_dummy_dev_g = kzalloc(sizeof(struct device), GFP_KERNEL);

        if(crossbow_dummy_dev_g == NULL)
        {
            __logError("Could not allocate dummy_dev");

            return -1;
        }

#ifdef CONFIG_BCM_GLB_COHERENCY
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 8, 0))
        arch_setup_dma_ops(crossbow_dummy_dev_g, true);
#else
        arch_setup_dma_ops(crossbow_dummy_dev_g, 0, 0, NULL, true);
#endif
#else
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 8, 0))
        arch_setup_dma_ops(crossbow_dummy_dev_g, false);
#else
        arch_setup_dma_ops(crossbow_dummy_dev_g, 0, 0, NULL, false);
#endif
#endif
#if defined(CONFIG_ARM64)
        dma_coerce_mask_and_coherent(crossbow_dummy_dev_g, DMA_BIT_MASK(40));
#else
        dma_coerce_mask_and_coherent(crossbow_dummy_dev_g, DMA_BIT_MASK(32));
#endif
    }

    return 0;
}

static void __exit crossbow_dummy_device_free(void)
{
    if(crossbow_dummy_dev_g)
    {
        kfree(crossbow_dummy_dev_g);
    }
}

volatile void *crossbow_coherent_mem_alloc(int size, crossbow_phys_addr_t *phys_addr_p)
{
    dma_addr_t dma_addr;

    volatile void *p = dma_alloc_coherent(crossbow_dummy_dev_g,
                                          size, &dma_addr, GFP_KERNEL);

    if(dma_addr & (L1_CACHE_BYTES-1))
    {
        __logError("Not Cache Aligned\n");

        dma_free_coherent(crossbow_dummy_dev_g, size, (void *)p, dma_addr);

        return NULL;
    }

    *phys_addr_p = (crossbow_phys_addr_t)dma_addr;

    return p; /* return host address */
}
EXPORT_SYMBOL(crossbow_coherent_mem_alloc);

void crossbow_coherent_mem_free(int size, crossbow_phys_addr_t phys_addr, volatile void *p)
{
    dma_addr_t dma_addr = (dma_addr_t)phys_addr;

    dma_free_coherent(crossbow_dummy_dev_g, size, (void *)p, dma_addr);
}
EXPORT_SYMBOL(crossbow_coherent_mem_free);

int crossbow_gpl_flow_memory_get(crossbow_gpl_flow_memory_t *flow_mem_p)
{
    int ret;

    ret = BcmMemReserveGetByName(RNRMEM_BASE_ADDR_STR, &flow_mem_p->virt_p,
                                 &flow_mem_p->phys_addr, &flow_mem_p->size);
    if(ret)
    {
        __logError("Could not BcmMemReserveGetByName (%s)", RNRMEM_BASE_ADDR_STR);

        return ret;
    }

    return 0;
}
EXPORT_SYMBOL(crossbow_gpl_flow_memory_get);

/*******************************************************************************
 *
 * Ethernet
 *
 *******************************************************************************/

#define CROSSBOW_GPL_INTR_NAME_SIZE  32

const char *crossbow_irq_type_name_g[CROSSBOW_IRQ_TYPE_MAX] =
{
    "rxq",
    "rcq",
    "stats",
    "mailbox",
    "vrq",
    "socket"
};
EXPORT_SYMBOL(crossbow_irq_type_name_g);

crossbow_gpl_enet_hooks_t crossbow_gpl_enet_hooks_g;
EXPORT_SYMBOL(crossbow_gpl_enet_hooks_g);

crossbow_gpl_enet_callbacks_t crossbow_gpl_enet_callbacks_g;
EXPORT_SYMBOL(crossbow_gpl_enet_callbacks_g);

static int crossbow_gpl_request_irq(irq_handler_t handler, void *param, int irq,
                                    crossbow_irq_type_t type, int type_index)
{
    unsigned long irq_flags = 0;
    char *irq_name;
    int ret;

    irq_name = kmalloc(CROSSBOW_GPL_INTR_NAME_SIZE, GFP_KERNEL);

    if(irq_name == NULL)
    {
        __logError("kmalloc(%d, GFP_KERNEL) failed\n", CROSSBOW_GPL_INTR_NAME_SIZE);

        return -1;
    }

    snprintf(irq_name, CROSSBOW_GPL_INTR_NAME_SIZE, "crossbow_%s[%d]:%d",
             crossbow_irq_type_name_g[type], type_index, irq);

    ret = request_irq(irq, handler, irq_flags, irq_name, param);
    if(ret)
    {
        __logError("request_irq failed for irq %d (%s), ret %d",
                   irq, irq_name, ret);
    }

    kfree(irq_name);

    return ret;
}

int crossbow_gpl_enet_config(crossbow_gpl_enet_config_t *enet_config_p)
{
    int irq_index;
    int ret;

    if(!crossbow_gpl_enet_callbacks_g.driver_config)
    {
        __logError("Crossbow ENET Configuration is not available\n");

        return -1;
    }

    ret = crossbow_gpl_enet_callbacks_g.driver_config(enet_config_p);
    if(ret)
    {
        __logError("Could not driver_config");

        return ret;
    }

    for(irq_index=0; irq_index<CROSSBOW_IRQ_MAX; ++irq_index)
    {
        crossbow_irq_t *irq_p = &enet_config_p->irq.irq[irq_index];

        if(irq_p->isr)
        {
            int irq = crossbow_gpl_g.irq[irq_index];

            ret = crossbow_gpl_request_irq(irq_p->isr, irq_p->param, irq,
                                           irq_p->type, irq_p->type_index);
            if(ret)
            {
                return ret;
            }

            if(irq_p->cpu_id != CROSSBOW_GPL_CPU_ID_INVALID)
            {
                if(bcm_set_affinity(irq, irq_p->cpu_id, 0))
                {
                    __logError("Could not bcm_set_affinity");

                    return -1;
                }
            }

            bcm_print("Crossbow IRQ[%u]: irq %u, cpu_id %d, crossbow_%s (0x%px)\n",
                      irq_index, irq, irq_p->cpu_id,
                      crossbow_irq_type_name_g[irq_p->type], irq_p->isr);
        }
    }

    return 0;
}
EXPORT_SYMBOL(crossbow_gpl_enet_config);

static int crossbow_proc_cpu_profile_init(void);

int crossbow_gpl_enet_bind(crossbow_gpl_enet_hooks_t *hooks_p)
{
    int ret;

    if(!crossbow_gpl_enet_callbacks_g.driver_bind)
    {
        __logError("Crossbow ENET binding is not available");

        return -1;
    }

    crossbow_gpl_enet_hooks_g.rxq_isr = hooks_p->rxq_isr;
    crossbow_gpl_enet_hooks_g.rxq_isr_cpu_id = hooks_p->rxq_isr_cpu_id;
    crossbow_gpl_enet_hooks_g.rcq_isr = hooks_p->rcq_isr;
    crossbow_gpl_enet_hooks_g.rcq_isr_cpu_id = hooks_p->rcq_isr_cpu_id;
    crossbow_gpl_enet_hooks_g.stats_dump = hooks_p->stats_dump;

    ret = crossbow_gpl_enet_callbacks_g.driver_bind(&crossbow_gpl_enet_hooks_g);
    if(ret)
    {
        __logError("Could not driver_bind");

        return ret;
    }

    crossbow_proc_cpu_profile_init();

    return 0;
}
EXPORT_SYMBOL(crossbow_gpl_enet_bind);

int crossbow_gpl_enet_callbacks_bind(crossbow_gpl_enet_callbacks_t *callbacks_p)
{
    crossbow_gpl_enet_callbacks_g = *callbacks_p;

    return 0;
}
EXPORT_SYMBOL(crossbow_gpl_enet_callbacks_bind);

/*******************************************************************************
 *
 * System Port Resources
 *
 *******************************************************************************/

static int crossbow_gpl_probe(struct platform_device *pdev)
{
    char *block_name = "crossbow-base";
    char irq_name[CROSSBOW_GPL_NAME_SIZE];
    struct device *dev;
    struct resource *res;
    int irq_index;

    crossbow_gpl_g.pdev = pdev;

    dev = &pdev->dev;

    res = platform_get_resource_byname(pdev, IORESOURCE_MEM, block_name);
    if(!res)
    {
        dev_err(dev, "Could not find %s\n", block_name);

        return -ENODEV;
    }

    crossbow_gpl_g.block.virt = devm_ioremap(dev, res->start, resource_size(res));

    if(IS_ERR_OR_NULL(crossbow_gpl_g.block.virt))
    {
        dev_err(dev, "Could not map %s\n", block_name);

        crossbow_gpl_g.block.virt = NULL;

        return -ENXIO;
    }

    crossbow_gpl_g.block.phys = res->start;

    dev_info(dev, "%s (0x%px, 0x%llx): %pr\n", block_name,
             crossbow_gpl_g.block.virt, crossbow_gpl_g.block.phys, res);

    for(irq_index=0; irq_index<CROSSBOW_IRQ_MAX; ++irq_index)
    {
        snprintf(irq_name, CROSSBOW_GPL_NAME_SIZE, "crossbow-irq-%u", irq_index);

        crossbow_gpl_g.irq[irq_index] = platform_get_irq_byname(pdev, irq_name);

        if(crossbow_gpl_g.irq[irq_index] > 0)
        {
            bcm_print("CROSSBOW_IRQ[%d] -> %d\n",
                      irq_index, crossbow_gpl_g.irq[irq_index]);
        }
        else
        {
            __logError("CROSSBOW_IRQ[%d] %s failed\n", irq_index, irq_name);

            return -EINVAL;
        }
    }

    bcm_print("Crossbow Probe Successfull\n");

    return 0;
}

static const struct of_device_id crossbow_gpl_match_table[] = {
    { .compatible = "brcm,crossbow", .data = NULL, },
    {},
};
MODULE_DEVICE_TABLE(of, crossbow_gpl_match_table);

static struct platform_driver crossbow_gpl_driver = {
    .probe = crossbow_gpl_probe,
    .driver = {
        .name = "crossbow-gpl",
        .of_match_table = crossbow_gpl_match_table,
    },
};

static int __init crossbow_gpl_init(void)
{
    return platform_driver_register(&crossbow_gpl_driver);
}

void crossbow_gpl_block_get(volatile uint32_t **reg_base_pp,
                            crossbow_phys_addr_t *phys_addr_p)
{
    *reg_base_pp = crossbow_gpl_g.block.virt;
    *phys_addr_p = crossbow_gpl_g.block.phys;
}
EXPORT_SYMBOL(crossbow_gpl_block_get);

/*******************************************************************************
 *
 * Hooks and Callbacks
 *
 *******************************************************************************/

// SCORE

crossbow_gpl_score_hooks_t crossbow_gpl_score_hooks_g;
EXPORT_SYMBOL(crossbow_gpl_score_hooks_g);

int crossbow_gpl_score_bind(crossbow_gpl_score_hooks_t *hooks_p)
{
    crossbow_gpl_score_hooks_g = *hooks_p;

    return 0;
}
EXPORT_SYMBOL(crossbow_gpl_score_bind);

crossbow_gpl_score_callbacks_t crossbow_gpl_score_callbacks_g;
EXPORT_SYMBOL(crossbow_gpl_score_callbacks_g);

int crossbow_gpl_score_callbacks_bind(crossbow_gpl_score_callbacks_t *callbacks_p)
{
    crossbow_gpl_score_callbacks_g = *callbacks_p;

    return 0;
}
EXPORT_SYMBOL(crossbow_gpl_score_callbacks_bind);

/* SPDSVC */
crossbow_gpl_spdsvc_callbacks_t crossbow_gpl_spdsvc_callbacks_g;
EXPORT_SYMBOL(crossbow_gpl_spdsvc_callbacks_g);

int crossbow_gpl_spdsvc_callbacks_bind(crossbow_gpl_spdsvc_callbacks_t *callbacks_p)
{
    crossbow_gpl_spdsvc_callbacks_g = *callbacks_p;

    return 0;
}
EXPORT_SYMBOL(crossbow_gpl_spdsvc_callbacks_bind);

/* DPI */
int crossbow_gpl_dpi_mode_set(archer_dpi_mode_t mode)
{
    if (!dpi_hooks.mode_set)
    {
        __logError("Crossbow GPL DPI hooks are not registered");
        return -ESRCH;
    }

    return dpi_hooks.mode_set(mode);
}
EXPORT_SYMBOL(crossbow_gpl_dpi_mode_set);

int crossbow_gpl_dpi_ds_port_config(int kbps, int mbs)
{
    if (!dpi_hooks.ds_port_config)
    {
        __logError("Crossbow GPL DPI hooks are not registered");
        return -ESRCH;
    }

    return dpi_hooks.ds_port_config(kbps, mbs);
}
EXPORT_SYMBOL(crossbow_gpl_dpi_ds_port_config);

int crossbow_gpl_dpi_ds_queue_config(unsigned int queue_index, int min_kbps, int min_mbs, int max_kbps, int max_mbs)
{
    if (!dpi_hooks.ds_queue_config)
    {
        __logError("Crossbow GPL DPI hooks are not registered");
        return -ESRCH;
    }

    return dpi_hooks.ds_queue_config(queue_index, min_kbps, min_mbs, max_kbps, max_mbs);
}
EXPORT_SYMBOL(crossbow_gpl_dpi_ds_queue_config);

int crossbow_gpl_dpi_sq_is_enabled(unsigned int queue_index)
{
    if (!dpi_hooks.sq_is_enabled)
    {
        __logError("Crossbow GPL DPI hooks are not registered");
        return -ESRCH;
    }

    return dpi_hooks.sq_is_enabled(queue_index);
}
EXPORT_SYMBOL(crossbow_gpl_dpi_sq_is_enabled);

int crossbow_gpl_dpi_hooks_register(struct crossbow_gpl_dpi_hooks *hooks)
{
    memcpy(&dpi_hooks, hooks, sizeof(dpi_hooks));
    return 0;
}
EXPORT_SYMBOL(crossbow_gpl_dpi_hooks_register);

void crossbow_gpl_dpi_hooks_unregister(void)
{
    memset(&dpi_hooks, 0, sizeof(dpi_hooks));
}
EXPORT_SYMBOL(crossbow_gpl_dpi_hooks_unregister);

/*******************************************************************************
 *
 * PROC FS
 *
 *******************************************************************************/

#define CROSSBOW_PROC_DIR  "driver/crossbow"
#define CPU_PROC_FILE      "cpu_usage"

static struct proc_dir_entry *crossbow_proc_dir_g;

static ssize_t cpu_show(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
    unsigned long sec;

    if (kstrtoul_from_user(buf, count, 10, &sec))
        return -1;

    if (!crossbow_gpl_enet_hooks_g.cycle_get)
        return -1;

    crossbow_gpl_enet_hooks_g.cycle_get(sec);

    return count;
}

static int cpu_open(struct seq_file *s, void *v)
{
    return 0;
}

static int cpu_proc_open(struct inode *inode, struct file *file) {
    return single_open(file, cpu_open, NULL);
}

static const struct proc_ops cpu_proc_fops = {
    .proc_open    = cpu_proc_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
    .proc_write   = cpu_show,
};

static int crossbow_proc_cpu_profile_init(void)
{
    if (!proc_create(CPU_PROC_FILE, 0666, crossbow_proc_dir_g, &cpu_proc_fops))
    {
        pr_err("failed to create %s entry\n", CPU_PROC_FILE);

        goto err;
    }

    return 0;

 err:
    return -ENOMEM;
}

#if IS_ENABLED(CONFIG_BCM_SCORE)

#define PROC_FILE_QSTAT_ENABLE  "qstat_enable"
#define PROC_FILE_QSTAT_DUMP    "qstat_dump"

static ssize_t crossbow_proc_qstat_enable(struct file *file, const char __user *buf,
                                          size_t count, loff_t *ppos)
{
    unsigned long enable;

    if(kstrtoul_from_user(buf, count, 10, &enable))
    {
        return -1;
    }

    crossbow_gpl_score_qstat_enable(enable);

    return count;
}

static ssize_t crossbow_proc_qstat_dump(struct file *file, const char __user *buf,
                                        size_t count, loff_t *ppos)
{
    crossbow_gpl_score_qstat_dump();

    return count;
}

static int crossbow_proc_single_open(struct seq_file *s, void *v)
{
    return 0;
}

static int crossbow_proc_open(struct inode *inode, struct file *file)
{
    return single_open(file, crossbow_proc_single_open, NULL);
}

static const struct proc_ops crossbow_proc_qstat_enable_fops = {
    .proc_open    = crossbow_proc_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
    .proc_write   = crossbow_proc_qstat_enable
};

static const struct proc_ops crossbow_proc_qstat_dump_fops = {
    .proc_open    = crossbow_proc_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
    .proc_write   = crossbow_proc_qstat_dump
};

static int crossbow_proc_qstat_init(void)
{
    if(!proc_create(PROC_FILE_QSTAT_ENABLE, 0666, crossbow_proc_dir_g,
                    &crossbow_proc_qstat_enable_fops))
    {
        __logError("failed to create %s entry\n", PROC_FILE_QSTAT_ENABLE);

        goto err;
    }

    if(!proc_create(PROC_FILE_QSTAT_DUMP, 0666, crossbow_proc_dir_g,
                    &crossbow_proc_qstat_dump_fops))
    {
        __logError("failed to create %s entry\n", PROC_FILE_QSTAT_DUMP);

        goto err;
    }

    return 0;

err:
    return -ENOMEM;
}

#endif /* CONFIG_BCM_SCORE */

/*******************************************************************************
 *
 * DEBUG FS
 *
 *******************************************************************************/

#if IS_ENABLED(CONFIG_BCM_FPI)

typedef struct {
    struct dentry *frag_enable;
    struct dentry *reasm_enable;
    crossbow_fpi_frag_reasm_hooks_t enable_hooks;
} crossbow_fpi_frag_reasm_t;

crossbow_fpi_frag_reasm_t crossbow_gpl_fpi_frag_reasm_g;

static ssize_t crossbow_debugfs_fpi_frag_enable_get(struct file *file,
        char __user *user_buf, size_t count, loff_t *ppos)
{
    ssize_t ret, out_offset = 0, out_count = 64;
    char *buf = kmalloc(out_count, GFP_KERNEL);

    if(buf == NULL)
        return -ENOMEM;

    if(crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_get)
    {
        int val = crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_get(1);
        out_offset += snprintf(buf + out_offset, out_count - out_offset,
            "ip_frag_enable is set to %d\n", val);
    }
    else
    {
        out_offset += snprintf(buf + out_offset, out_count - out_offset,
            "fpi_frag_reasm_hooks not set\n");
    }
    ret = simple_read_from_buffer(user_buf, count, ppos, buf, out_offset);
    kfree(buf);
    return ret;
}

static ssize_t crossbow_debugfs_fpi_frag_enable_set(struct file *file,
        const char __user *user_buf, size_t count, loff_t *ppos)
{
    char buf[16];
    size_t buf_size;
    int val;

    buf_size = min(count, (sizeof(buf) - 1));
    if(copy_from_user(buf, user_buf, buf_size))
        return -EFAULT;

    buf[buf_size] = '\0';
    val = simple_strtol(buf, NULL, 10);

    if(crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_set)
        crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_set(1, val);
    else
        pr_err("fpi_frag_reasm_hooks not set\n");
    return count;
}

static ssize_t crossbow_debugfs_fpi_reasm_enable_get(struct file *file,
        char __user *user_buf, size_t count, loff_t *ppos)
{
    ssize_t ret, out_offset = 0, out_count = 64;
    char *buf = kmalloc(out_count, GFP_KERNEL);

    if(buf == NULL)
        return -ENOMEM;

    if(crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_get)
    {
        int val = crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_get(0);
        out_offset += snprintf(buf + out_offset, out_count - out_offset,
            "ip_reasm_enable is set to %d\n", val);
    }
    else
    {
        out_offset += snprintf(buf + out_offset, out_count - out_offset,
            "fpi_frag_reasm_hooks not set\n");
    }
    ret = simple_read_from_buffer(user_buf, count, ppos, buf, out_offset);
    kfree(buf);
    return ret;
}

static ssize_t crossbow_debugfs_fpi_reasm_enable_set(struct file *file,
        const char __user *user_buf, size_t count, loff_t *ppos)
{
    char buf[16];
    size_t buf_size;
    int val;

    buf_size = min(count, (sizeof(buf) - 1));
    if(copy_from_user(buf, user_buf, buf_size))
        return -EFAULT;

    buf[buf_size] = '\0';
    val = simple_strtol(buf, NULL, 10);

    if(crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_set)
        crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_set(0, val);
    else
        pr_err("fpi_frag_reasm_hooks not set\n");
    return count;
}

static const struct file_operations crossbow_debugfs_fpi_frag_enable = {
    .owner = THIS_MODULE,
    .open = simple_open,
    .write = crossbow_debugfs_fpi_frag_enable_set,
    .read = crossbow_debugfs_fpi_frag_enable_get,
};

static const struct file_operations crossbow_debugfs_fpi_reasm_enable = {
    .owner = THIS_MODULE,
    .open = simple_open,
    .write = crossbow_debugfs_fpi_reasm_enable_set,
    .read = crossbow_debugfs_fpi_reasm_enable_get,
};

#endif /* CONFIG_BCM_FPI */

void crossbow_gpl_fpi_frag_reasm_enable_bind(crossbow_fpi_frag_reasm_hooks_t *hooks_p)
{
#if IS_ENABLED(CONFIG_BCM_FPI)
    crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_get = hooks_p->enable_get;
    crossbow_gpl_fpi_frag_reasm_g.enable_hooks.enable_set = hooks_p->enable_set;
#endif
}
EXPORT_SYMBOL(crossbow_gpl_fpi_frag_reasm_enable_bind);

/*******************************************************************************
 *
 * Driver Initialization
 *
 *******************************************************************************/

static int __init crossbow_gpl_construct(void)
{
    int ret;

    bcm_print(CLRcb "Broadcom Crossbow GPL Driver" CLRnl);

    memset(&crossbow_gpl_enet_hooks_g, 0, sizeof(crossbow_gpl_enet_hooks_t));
    memset(&crossbow_gpl_score_hooks_g, 0, sizeof(crossbow_gpl_score_hooks_t));
    memset(&crossbow_gpl_score_callbacks_g, 0, sizeof(crossbow_gpl_score_callbacks_t));
    memset(&crossbow_gpl_spdsvc_callbacks_g, 0, sizeof(crossbow_gpl_spdsvc_callbacks_t));

    memset(&crossbow_gpl_g, 0, sizeof(crossbow_gpl_t));

    crossbow_proc_dir_g = proc_mkdir(CROSSBOW_PROC_DIR, NULL);
    if (!crossbow_proc_dir_g)
    {
        __logError("couldn't create %s proc directory\n", CROSSBOW_PROC_DIR);

	return -1;
    }

#if IS_ENABLED(CONFIG_BCM_SCORE)
    ret = crossbow_proc_qstat_init();
    if(ret)
    {
        __logError("Could not crossbow_proc_qstat_init");

        return ret;
    }
#endif

    ret = crossbow_gpl_init();
    if(ret)
    {
        __logError("Could not crossbow_gpl_init");

        return ret;
    }

    ret = crossbow_dummy_device_alloc();
    if(ret)
    {
        return ret;
    }

#if IS_ENABLED(CONFIG_BCM_FPI)
    if(crossbow_gpl_g.debugfs_dir == NULL)
        crossbow_gpl_g.debugfs_dir = debugfs_create_dir("crossbow", NULL);

    memset(&crossbow_gpl_fpi_frag_reasm_g, 0, sizeof(crossbow_fpi_frag_reasm_t));
    crossbow_gpl_fpi_frag_reasm_g.frag_enable = debugfs_create_file("ip_frag_enable",
            0600, debugfs_dir, &crossbow_gpl_fpi_frag_reasm_g, &crossbow_debugfs_fpi_frag_enable);
    crossbow_gpl_fpi_frag_reasm_g.reasm_enable = debugfs_create_file("ip_reasm_enable",
            0600, debugfs_dir, &crossbow_gpl_fpi_frag_reasm_g, &crossbow_debugfs_fpi_reasm_enable);
#endif

    return 0;
}

static void __exit crossbow_gpl_destruct(void)
{
#if IS_ENABLED(CONFIG_BCM_FPI)
    debugfs_remove(crossbow_gpl_fpi_frag_reasm_g.frag_enable);
    debugfs_remove(crossbow_gpl_fpi_frag_reasm_g.reasm_enable);
#endif

    if(crossbow_gpl_g.debugfs_dir)
        debugfs_remove_recursive(crossbow_gpl_g.debugfs_dir);

    crossbow_dummy_device_free();
}

module_init(crossbow_gpl_construct);
module_exit(crossbow_gpl_destruct);

MODULE_DESCRIPTION(CROSSBOW_MODNAME "GPL");
MODULE_VERSION(CROSSBOW_VERSION);
MODULE_LICENSE("GPL");
