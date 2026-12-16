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

#ifndef _ACPE_API_H_
#define _ACPE_API_H_

#include <linux/types.h>
#include <linux/nbuff.h> /* because wkbuff.h is included in nbuff.h */

#ifndef CONFIG_BCM_WKB
/* FIXME: temporary definition when WKB is not enabled (non-WLAN builds). */
typedef u64 vu64_t;
#endif

/**
 * DOC: ACPE Public API
 *
 * This header provides the public API for the ACPE (ARM Cache Prefetch Engine)
 * module. Users of ACPE should only include this header and use the opaque
 * handle types and functions defined here.
 */

/* Forward declaration for opaque handle */
struct acpe_resource;

/**
 * typedef acpe_handle_t - Opaque handle for ACPE resources
 *
 * This handle represents an allocated ACPE resource. Users should not
 * access the internals of this structure directly.
 */
typedef struct acpe_resource *acpe_handle_t;

/**
 * enum acpe_request_type - ACPE resource request type
 * @ACPE_REQUEST_PRIVILEGED_HW: Reserve first HW cmd, fallback to SW
 * @ACPE_REQUEST_PREFER_HW: Use HW if available, fallback to SW
 * @ACPE_REQUEST_SW_ONLY: Always use SW
 *
 * Defines the type of resource allocation requested from ACPE.
 */
enum acpe_request_type {
	ACPE_REQUEST_PRIVILEGED_HW = 0,
	ACPE_REQUEST_PREFER_HW = 1,
	ACPE_REQUEST_SW_ONLY = 2,
};

/**
 * enum acpe_rule_well_known - Well-known ACPE rule indices
 * @ACPE_RULE_INDEX_none: No rule
 * @ACPE_RULE_INDEX_w1cl: 1 cache line wide
 * @ACPE_RULE_INDEX_w2cl: 2 cache lines wide
 * @ACPE_RULE_INDEX_w3cl: 3 cache lines wide
 * @ACPE_RULE_INDEX_w4cl: 4 cache lines wide
 * @ACPE_RULE_INDEX_h1cl: 1 cache line high
 * @ACPE_RULE_INDEX_h2cl: 2 cache lines high
 * @ACPE_RULE_INDEX_t2cl: 2 cache lines tall
 * @ACPE_RULE_INDEX_p1cl: 1 cache line prefetch
 * @ACPE_RULE_INDEX_user: User-defined rule
 * @ACPE_RULE_INDEX_f_dl: Fast downlink
 * @ACPE_RULE_INDEX_f_ul: Fast uplink
 * @ACPE_RULE_INDEX_n_dl: Normal downlink
 * @ACPE_RULE_INDEX_n_ul: Normal uplink
 * @ACPE_RULE_INDEX_l_dl: Low-priority downlink
 * @ACPE_RULE_INDEX_l_ul: Low-priority uplink
 *
 * Predefined prefetch rule indices for common patterns.
 */
typedef enum acpe_rule_well_known {
	ACPE_RULE_INDEX_none = 0,
	ACPE_RULE_INDEX_w1cl = 1,
	ACPE_RULE_INDEX_w2cl = 2,
	ACPE_RULE_INDEX_w3cl = 3,
	ACPE_RULE_INDEX_w4cl = 4,
	ACPE_RULE_INDEX_h1cl = 5,
	ACPE_RULE_INDEX_h2cl = 6,
	ACPE_RULE_INDEX_t2cl = 7,
	ACPE_RULE_INDEX_p1cl = 8,
	ACPE_RULE_INDEX_user = 9,
	ACPE_RULE_INDEX_f_dl = 10,
	ACPE_RULE_INDEX_f_ul = 11,
	ACPE_RULE_INDEX_n_dl = 12,
	ACPE_RULE_INDEX_n_ul = 13,
	ACPE_RULE_INDEX_l_dl = 14,
	ACPE_RULE_INDEX_l_ul = 15,
} acpe_rule_well_known_t;

/**
 * acpe_request - Request an ACPE resource
 * @name: Name of the requester (for tracking/debugging)
 * @unit: Unit number of the requester
 * @type: Type of resource requested
 *
 * Allocates an ACPE resource based on the request type. The function will
 * attempt to allocate hardware resources if available and requested, falling
 * back to software emulation as needed.
 *
 * Return: Opaque handle to allocated resource, or NULL on failure
 */
acpe_handle_t acpe_request(const char *name, int unit,
			   enum acpe_request_type type);

/**
 * acpe_invoke - Invoke ACPE prefetch operation
 * @handle: ACPE resource handle (can be NULL for fallback to SW)
 * @vaddr: Virtual address to prefetch
 * @rule_wkn: Rule index to apply for prefetch pattern
 *
 * Executes a prefetch operation using the specified resource handle.
 * If handle is NULL, the function falls back to software prefetch.
 *
 * Return: 0 on success, negative error code on failure
 */
int acpe_invoke(acpe_handle_t handle, void *vaddr,
		acpe_rule_well_known_t rule_wkn);

/**
 * acpe_release - Release an ACPE resource
 * @handle: ACPE resource handle to release
 *
 * Releases a previously allocated ACPE resource, making it available
 * for other requesters. After calling this function, the handle should
 * not be used.
 *
 * Return: 0 on success, negative error code on failure
 */
int acpe_release(acpe_handle_t handle);

#endif /* _ACPE_API_H_ */

