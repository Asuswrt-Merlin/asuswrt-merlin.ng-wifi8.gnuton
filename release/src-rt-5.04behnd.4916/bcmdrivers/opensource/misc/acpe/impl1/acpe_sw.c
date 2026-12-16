/*
 * <:copyright-BRCM:2025:DUAL/GPL:standard
 *
 *    Copyright (c) 2025 Broadcom
 *    All Rights Reserved
 *
 * Unless you and Broadcom execute a separate written software license
 * agreement governing use of this software, this software is licensed
 * to you under the terms of the GNU General Public License version 2
 * (the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
 * with the following added to such license:
 *
 *    As a special exception, the copyright holders of this software give
 *    you permission to link this software with independent modules, and
 *    to copy and distribute the resulting executable under terms of your
 *    choice, provided that you also meet, for each linked independent
 *    module, the terms and conditions of the license of that module.
 *    An independent module is a module which is not derived from this
 *    software.  The special exception does not apply to any modifications
 *    of the software.
 *
 * Not withstanding the above, under no circumstances may you combine
 * this software in any way with any other Broadcom software provided
 * under a license other than the GPL, without Broadcom's express prior
 * written consent.
 *
 * :>
 */

#include <linux/module.h>
#include <linux/platform_device.h>

#include "acpe_common.h"
#include "bcm_lib.h"

#define ACPE_WKB_ALIGNMENT	256

/**
 * bcm_acpe_sw_probe - Probe function for software-emulated ACPE
 * @pdev: Platform device pointer
 * @priv: ACPE private data structure
 *
 * This function initializes software emulation data structures.
 * No hardware register mapping is performed.
 */
int bcm_acpe_sw_probe(struct platform_device *pdev, struct bcm_acpe_priv *priv)
{
	struct device *dev = &pdev->dev;
	struct acpe_sw_data *sw = &priv->sw;

	dev_info(dev, "ACPE software emulation driver probe\n");

	/* Initialize software emulation data */
	sw->prefetch_count = 0;
	sw->initialized = true;

	dev_info(dev, "ACPE software emulation initialized successfully\n");

	return 0;
}

/**
 * bcm_acpe_sw_remove - Remove function for software-emulated ACPE
 * @pdev: Platform device pointer
 * @priv: ACPE private data structure
 *
 * This function cleans up software emulation resources.
 */
int bcm_acpe_sw_remove(struct platform_device *pdev, struct bcm_acpe_priv *priv)
{
	struct device *dev = &pdev->dev;
	struct acpe_sw_data *sw = &priv->sw;

	dev_info(dev, "ACPE software emulation driver removed\n");
	dev_info(dev, "  Total prefetch operations: %llu\n", sw->prefetch_count);

	sw->initialized = false;

	return 0;
}

/**
 * acpe_sw_invoke - Invoke ACPE software prefetch emulation
 * @res: ACPE resource handle
 * @vaddr: Virtual address to prefetch
 * @rule_wkn: Rule index to apply
 *
 * Performs software prefetch emulation using CPU prefetch instructions.
 * This function uses l1_prefetch() to issue prefetch hints to the CPU.
 *
 * Returns: 0 on success, negative error code on failure
 */
int acpe_sw_invoke(struct acpe_resource *res, void *vaddr,
		   acpe_rule_well_known_t rule_wkn)
{
	int i;
	int num_cachelines;

	if (!vaddr) {
		pr_err("ACPE SW: Invalid parameters\n");
		return -EINVAL;
	}

	/* Validate alignment of virtual address */
	if (!IS_ALIGNED((unsigned long)vaddr, ACPE_WKB_ALIGNMENT)) {
		pr_warn("ACPE SW: Misaligned virtual address %p\n", vaddr);
		return -EINVAL;
	}

	/* Validate rule index */
	if (rule_wkn >= 16) {
		pr_warn("ACPE SW: Invalid rule index %u\n", rule_wkn);
		return -EINVAL;
	}

	/* Determine number of cache lines to prefetch based on rule
	 * This is a simplified implementation - in reality, we would
	 * decode the rule bitmap to determine exact offsets
	 */
	switch (rule_wkn) {
	case ACPE_RULE_INDEX_none:
		num_cachelines = 0;
		break;
	case ACPE_RULE_INDEX_w1cl:
		num_cachelines = 1;
		break;
	case ACPE_RULE_INDEX_w2cl:
		num_cachelines = 2;
		break;
	case ACPE_RULE_INDEX_w3cl:
		num_cachelines = 3;
		break;
	case ACPE_RULE_INDEX_w4cl:
		num_cachelines = 4;
		break;
	default:
		/* For other rules, prefetch 3 cache lines as a reasonable default */
		num_cachelines = 3;
		break;
	}

	/* Issue prefetch hints for each cache line */
	for (i = 0; i < num_cachelines; i++) {
		void *prefetch_addr = (char *)vaddr + (i * L1_CACHE_BYTES);
		l1_prefetch(prefetch_addr, l1_pref_ld_data_keep_c);
	}

	/* Update statistics */
	if (res && res->type == ACPE_RESOURCE_TYPE_SW) {
		res->stats.invoke_count++;
	}

	return 0;
}

