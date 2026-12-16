/** \file bcm_uma_internal.c
 *
 * Unified Memory Access (UMA) Core Infrastructure.
 *
 * See https://confluence.broadcom.net/display/BCAWLAN/Unified+Memory+Access+services
 *
 * Portions from GENAI: <Claude-Sonnet-4.5>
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
 * $Id: bcm_uma_internal.c$
 */

#include <typedefs.h>
#include <bcm_uma_internal.h>
#include <bcm_globals.h>
#include <bcm_pcie_bar.h>
#include <bcm_btrace.h>
#include <bcm_context.h>
#include <bcmutils.h>
#include <bcm_cmd.h>
#include <siutils.h>
#include <siutils_priv.h>
#include <osl.h>
#include <hndsoc.h>
#include <bcmdevs.h>
#include <bcmdefs.h>
#if !defined(DONGLEBUILD)
#include <asm/io.h>
#include <linux/uaccess.h>
#include <linux/mm.h>
#include <linux/highmem.h>
#include <linux/vmalloc.h>
#endif /* !DONGLEBUILD */

/* Core-specific definitions */
#define UMA_MAX_IOREMAP_PAGES		256
#define UMA_PCIE_BAR_WINDOW_SHARED	PCIE_BAR_WINDOW(4)

#if defined(BCM_UMA_STATS)
#define STATS_ONLY(exp)			(exp)
#else /* BCM_UMA_STATS */
#define STATS_ONLY(exp)
#endif /* BCM_UMA_STATS */

/* Forward declarations */
static void uma_window_update_stats(uma_window_t *window, uma_pa_t addr_pa, uint size,
	uma_operation_t op);
#if !defined(DONGLEBUILD)
static uint uma_calculate_page_count(uma_pa_t addr_start, uint size, uint page_size);
#endif /* !DONGLEBUILD */

// #region Mapping operations interface (NIC only)

#if !defined(DONGLEBUILD)

#if defined(BCM_UMA_FEATURE_MEMORY_BACKED)

/* Memory mapping operations - for memory-backed windows */

/**
 * Convert physical address to virtual address (MEM mapping).
 *
 * MEM mapping uses identity mapping (VA == PA) as firmware accesses memory directly.
 * No address translation required.
 *
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address to convert.
 * @return		Virtual address (same as physical address).
 *
 * @ref uma_mapping_ops_t
 */
static uma_va_t
uma_mapping_mem_pa_to_va(uma_mapping_t *mapping, uma_pa_t addr_pa)
{
	return (uma_va_t)(uintptr)addr_pa;
}

/**
 * Convert virtual address to physical address (MEM mapping).
 *
 * MEM mapping uses identity mapping (PA == VA) as firmware accesses memory directly.
 * No address translation required.
 *
 * @param mapping	Pointer to mapping structure.
 * @param addr_va	Virtual address to convert.
 * @return		Physical address (same as virtual address).
 *
 * @ref uma_mapping_ops_t
 */
static uma_pa_t
uma_mapping_mem_va_to_pa(uma_mapping_t *mapping, uma_va_t addr_va)
{
	return (uma_pa_t)(uintptr)addr_va;
}

/**
 * Establish or update memory mapping for specified address range (MEM mapping).
 *
 * Initializes mapping structure for lazy-initialized memory-backed windows. Uses identity
 * mapping (VA == PA) as firmware accesses memory directly without address translation.
 * No hardware mapping resources required (no BAR windows, no ioremap).
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address to map.
 * @param size		Size of region to map in bytes.
 * @param flags		Window flags.
 * @return		Virtual address for accessing addr_pa (same as addr_pa).
 *
 * @ref uma_mapping_ops_t
 */
static uma_va_t
uma_mapping_mem_map(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa, uint size,
	uma_window_flag_t flags)
{
	/* Initialize mapping structure for lazy-initialized windows */
	mapping->addr_pa    = addr_pa;
	mapping->addr_va    = (uma_va_t)(uintptr)addr_pa;
	mapping->page_count = uma_calculate_page_count(addr_pa, size, UMA_PAGE_SIZE);

	return (uma_va_t)(uintptr)addr_pa;
}

/**
 * Release memory mapping resources (MEM mapping).
 *
 * No-op for memory-backed windows as no hardware resources require cleanup.
 * MEM mapping uses identity addressing without BAR windows or ioremap.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 *
 * @ref uma_mapping_ops_t
 */
static void
uma_mapping_mem_unmap(uma_info_t *ui, uma_mapping_t *mapping)
{
}

/**
 * Check if MEM mapping is initialized (MEM mapping).
 *
 * Mapping is considered initialized when it has valid memory pointer.
 * MEM mapping uses identity addressing so addr_pa validity indicates initialization.
 *
 * @param mapping	Pointer to mapping structure.
 * @return		TRUE if mapping is initialized, FALSE otherwise.
 *
 * @ref uma_mapping_ops_t
 */
static bool
uma_mapping_mem_is_initialized(uma_mapping_t *mapping)
{
	ASSERT(mapping);
	return mapping->addr_pa != 0 && mapping->page_count != 0;
}

/**
 * Validate MEM mapping access constraints (MEM mapping).
 *
 * No MEM-specific validation performed. All access constraints (page boundaries,
 * ISR safety, READONLY) are validated at window layer.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address for access.
 * @param size		Access size in bytes.
 * @param flags		Window flags.
 * @return		Always returns UMA_ACCESS_OK.
 *
 * @note Requires mapping to be initialized (checked before calling).
 * @ref uma_mapping_ops_t
 */
static uma_access_error_t
uma_mapping_mem_validate_access(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa, uint size,
	uma_window_flag_t flags)
{
	ASSERT(mapping);
	ASSERT(uma_mapping_mem_is_initialized(mapping));

	/* No MEM-specific validation, all checks done at window layer */
	return UMA_ACCESS_OK;
}

/**
 * Check if MEM mapping covers specified range (MEM mapping).
 *
 * Returns FALSE if mapping uninitialized. For initialized mapping, checks if
 * requested range falls within mapped region.
 *
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address to check.
 * @param size		Size of region to check in bytes.
 * @return		TRUE if mapping covers requested range, FALSE otherwise.
 *
 * @ref uma_mapping_ops_t
 */
static bool
uma_mapping_mem_can_access(uma_mapping_t *mapping, uma_pa_t addr_pa, uint size)
{
	ASSERT(mapping);

	/* If uninitialized, range not covered */
	if (!uma_mapping_mem_is_initialized(mapping)) {
		return FALSE;
	}

	return UMA_RANGE_WITHIN(addr_pa, size, mapping->addr_pa,
		mapping->page_count * UMA_PAGE_SIZE);
}

/**
 * Prepare MEM mapping access (MEM mapping).
 *
 * Pure PA to VA translation using identity mapping. All validation already performed
 * by validate_access(). No auto-remapping needed for MEM (fully backed).
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address for access.
 * @param size		Access size in bytes (unused for MEM).
 * @param flags		Window flags (unused for MEM).
 * @return		Virtual address for accessing addr_pa (same as addr_pa).
 *
 * @ref uma_mapping_ops_t
 */
static uma_va_t
uma_mapping_mem_prepare_access(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa, uint size,
	uma_window_flag_t flags)
{
	ASSERT(mapping);

	return uma_mapping_mem_pa_to_va(mapping, addr_pa);
}

/**
 * Get total mapped size in bytes (MEM mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		Total mapped size in bytes.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_mem_get_size(uma_mapping_t *mapping)
{
	ASSERT(mapping);

	return mapping->page_count * UMA_PAGE_SIZE;
}

/**
 * Increment mapping reference count (MEM mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		New reference count.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_mem_reference(uma_mapping_t *mapping)
{
	ASSERT(mapping);

	mapping->refcount++;
	ASSERT(mapping->refcount != 0);
	return mapping->refcount;
}

/**
 * Decrement mapping reference count (MEM mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		New reference count.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_mem_unreference(uma_mapping_t *mapping)
{
	ASSERT(mapping);
	ASSERT(mapping->refcount > 0);

	mapping->refcount--;
	return mapping->refcount;
}

/**
 * Get current reference count (MEM mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		Current reference count.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_mem_get_references(uma_mapping_t *mapping)
{
	ASSERT(mapping);

	return mapping->refcount;
}

static const uma_mapping_ops_t uma_mapping_mem_ops = {
	.pa_to_va        = uma_mapping_mem_pa_to_va,
	.va_to_pa        = uma_mapping_mem_va_to_pa,
	.map             = uma_mapping_mem_map,
	.unmap           = uma_mapping_mem_unmap,
	.is_initialized  = uma_mapping_mem_is_initialized,
	.validate_access = uma_mapping_mem_validate_access,
	.can_access      = uma_mapping_mem_can_access,
	.prepare_access  = uma_mapping_mem_prepare_access,
	.get_size        = uma_mapping_mem_get_size,
	.reference       = uma_mapping_mem_reference,
	.unreference     = uma_mapping_mem_unreference,
	.get_references  = uma_mapping_mem_get_references
};

#endif /* BCM_UMA_FEATURE_MEMORY_BACKED */

/* PCIe mapping operations - for PCIe BAR windows */

/**
 * Convert physical address to virtual address (PCIe mapping).
 *
 * Translates PA to VA using the mapping's PCIe BAR window offset. Requires mapping to be
 * established with valid addr_va.
 *
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address to convert.
 * @return		Virtual address within PCIe BAR window.
 *
 * @ref uma_mapping_ops_t
 */
static uma_va_t
uma_mapping_pcie_pa_to_va(uma_mapping_t *mapping, uma_pa_t addr_pa)
{
	ASSERT(mapping);
	ASSERT(mapping->addr_va != NULL);

	return (uma_va_t)(uintptr)(addr_pa + (uintptr)mapping->addr_va - mapping->addr_pa);
}

/**
 * Convert virtual address to physical address (PCIe mapping).
 *
 * Translates VA to PA using the mapping's PCIe BAR window offset. Requires mapping to be
 * established with valid addr_va.
 *
 * @param mapping	Pointer to mapping structure.
 * @param addr_va	Virtual address to convert.
 * @return		Physical address.
 *
 * @ref uma_mapping_ops_t
 */
static uma_pa_t
uma_mapping_pcie_va_to_pa(uma_mapping_t *mapping, uma_va_t addr_va)
{
	ASSERT(mapping);
	ASSERT(mapping->addr_va != NULL);

	return (uma_pa_t)((uintptr)addr_va - (uintptr)mapping->addr_va + mapping->addr_pa);
}

/**
 * Establish or update PCIe BAR hardware mapping for specified address range.
 *
 * Creates or updates a PCIe BAR window mapping to cover requested physical address range.
 * Handles both fixed and moveable mappings. May reuse existing BAR window or allocate new one.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address to map.
 * @param size		Size of region to map in bytes.
 * @param flags		Window flags.
 * @return		Virtual address for accessing addr_pa, or NULL on failure.
 *
 * @ref uma_mapping_ops_t
 */
static uma_va_t
uma_mapping_pcie_map(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa, uint size,
	uma_window_flag_t flags)
{
	uma_pa_t addr_pa_align;
	uint page_count;

	ASSERT(mapping);
	ASSERT(addr_pa != 0);
	ASSERT(size != 0);
	ASSERT(mapping->moveable || mapping->addr_pa == 0);

	addr_pa_align = UMA_ALIGN_TO(addr_pa, PCIE_BAR_PAGE_SIZE);
	page_count    = uma_calculate_page_count(addr_pa, size, PCIE_BAR_PAGE_SIZE);

	mapping->addr_pa    = addr_pa_align;
	mapping->page_count = page_count;

	/* Update PCIe BAR window mapping */
	if (mapping->addr_va) {
		ASSERT(mapping->pcie_window != PCIE_BAR_WINDOW_ANY);
		if (mapping->page_count >= page_count) {
			/* Use current BAR window mapping */
			ASSERT(pcie_bar_window_get_page_count(ui->osh, PCIE_BAR(0),
				mapping->pcie_window) >= page_count);
			mapping->addr_va = pcie_bar_window_set(ui->osh, PCIE_BAR(0),
				mapping->pcie_window, mapping->addr_pa);
			UMA_DEBUG(ui->osh,
				"updated BAR window mapping, addr_pa=" FORMAT_PA " "
				"addr_va=" FORMAT_VA " page_count=%u\n",
				mapping->addr_pa, mapping->addr_va, mapping->page_count);
		} else {
			/* Current BAR window mapping is too small */
			pcie_bar_window_unmap(ui->osh, PCIE_BAR(0), mapping->pcie_window);
			mapping->addr_va = NULL;
			mapping->pcie_window = PCIE_BAR_WINDOW_ANY;
			UMA_DEBUG(ui->osh,
				"unmapping BAR window mapping, "
				"need page_count=%u have page_count=%u\n",
				page_count, mapping->page_count);
		}
	}

	if (mapping->addr_va == NULL) {
		/* Create a new BAR window mapping */
		mapping->addr_va = pcie_bar_window_map(ui->osh,
			PCIE_BAR(0), mapping->pcie_window, page_count, mapping->addr_pa,
			mapping->moveable, &mapping->pcie_window, "uma");
		UMA_DEBUG(ui->osh,
			"created BAR window mapping, addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA
			" page_count=%u\n",
			mapping->addr_pa, mapping->addr_va, page_count);
	}

	if (mapping->addr_va == NULL || mapping->pcie_window == PCIE_BAR_WINDOW_ANY) {
		return NULL;
	}

	ASSERT(addr_pa >= mapping->addr_pa);
	return uma_offset_va(mapping->addr_va, addr_pa - mapping->addr_pa);
}

/**
 * Release PCIe BAR hardware mapping resources.
 *
 * Unmaps the PCIe BAR window associated with this mapping.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 *
 * @ref uma_mapping_ops_t
 */
static void
uma_mapping_pcie_unmap(uma_info_t *ui, uma_mapping_t *mapping)
{
	ASSERT(mapping);

	if (mapping->pcie_window != PCIE_BAR_WINDOW_ANY) {
		pcie_bar_window_unmap(ui->osh, PCIE_BAR(0), mapping->pcie_window);
		mapping->addr_va = NULL;
		mapping->pcie_window = PCIE_BAR_WINDOW_ANY;
	}
}

/**
 * Check if PCIe mapping is initialized (PCIe mapping).
 *
 * Mapping is considered initialized when it has valid PCIe BAR window mapping
 * (addr_va != NULL indicates successful BAR window allocation).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		TRUE if mapping is initialized, FALSE otherwise.
 *
 * @ref uma_mapping_ops_t
 */
static bool
uma_mapping_pcie_is_initialized(uma_mapping_t *mapping)
{
	ASSERT(mapping);

	return mapping->addr_va != NULL && mapping->page_count != 0;
}

/**
 * Validate PCIe mapping access constraints (PCIe mapping).
 *
 * Performs PCIe-specific validation:
 * - AUTOMATIC_BAR ISR safety: Sparse-backed windows unsafe in ISR context
 * - Mapping coverage check: Non-automatic BAR windows must fully cover access range
 *
 * Prints detailed error messages before returning error codes.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address for access.
 * @param size		Access size in bytes.
 * @param flags		Window flags.
 * @return		UMA_ACCESS_OK or specific error code.
 *
 * @note Requires mapping to be initialized (checked before calling).
 * @ref uma_mapping_ops_t
 */
static uma_access_error_t
uma_mapping_pcie_validate_access(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa,
	uint size, uma_window_flag_t flags)
{
	ASSERT(mapping);
	ASSERT(uma_mapping_pcie_is_initialized(mapping));

	/* PCIe-specific ISR safety: AUTOMATIC_BAR not allowed in ISR (sparse backing) */
	if (in_isr(ui->osh) && (flags & UMA_WINDOW_FLAG_AUTOMATIC_BAR)) {
		UMA_ERROR(ui->osh,
			"PCIe: cannot access AUTOMATIC_BAR window from ISR context "
			"(mapping not fully backed)\n");
		return UMA_ACCESS_FAIL_CONTEXT;
	}

	/* PCIe-specific mapping coverage check (non-AUTOMATIC_BAR only) */
	if (!(flags & UMA_WINDOW_FLAG_AUTOMATIC_BAR)) {
		if (!UMA_RANGE_WITHIN(addr_pa, size, mapping->addr_pa,
			mapping->page_count * UMA_PAGE_SIZE)) {
			UMA_ERROR(ui->osh,
				"PCIe: mapping does not cover access: "
				"access_pa=" FORMAT_PA " mapping_pa=" FORMAT_PA " "
				"access_size=%u mapping_size=%u\n",
				addr_pa, mapping->addr_pa, size,
				mapping->page_count * UMA_PAGE_SIZE);
			return UMA_ACCESS_FAIL_BAR_CONFIG;
		}
	}

	return UMA_ACCESS_OK;
}

/**
 * Check if PCIe mapping covers specified range (PCIe mapping).
 *
 * Returns FALSE if mapping uninitialized (instead of ASSERT). Called during auto-remap
 * to check if range already covered before remapping.
 *
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address to check.
 * @param size		Size of region to check in bytes.
 * @return		TRUE if mapping covers requested range, FALSE otherwise.
 *
 * @ref uma_mapping_ops_t
 */
static bool
uma_mapping_pcie_can_access(uma_mapping_t *mapping, uma_pa_t addr_pa, uint size)
{
	ASSERT(mapping);

	/* If uninitialized, range not covered */
	if (!uma_mapping_pcie_is_initialized(mapping)) {
		return FALSE;
	}

	return UMA_RANGE_WITHIN(addr_pa, size, mapping->addr_pa,
		mapping->page_count * UMA_PAGE_SIZE);
}

/**
 * Prepare PCIe mapping access (PCIe mapping).
 *
 * PA to VA translation with automatic BAR window remapping. All validation already
 * performed by validate_access(). Auto-remaps BAR window if AUTOMATIC_BAR flag set
 * and range not covered by current mapping.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address for access.
 * @param size		Access size in bytes.
 * @param flags		Window flags.
 * @return		Virtual address for accessing addr_pa, or NULL on failure.
 *
 * @ref uma_mapping_ops_t
 */
static uma_va_t
uma_mapping_pcie_prepare_access(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa, uint size,
	uma_window_flag_t flags)
{
	ASSERT(mapping);

	/* Auto-remap if needed (validation already passed) */
	if (flags & UMA_WINDOW_FLAG_AUTOMATIC_BAR) {
		if (!uma_mapping_pcie_can_access(mapping, addr_pa, size)) {
			if (uma_mapping_pcie_map(ui, mapping, addr_pa, size, flags) == NULL) {
				return NULL;
			}
		}
	}

	ASSERT(mapping->addr_va != NULL);
	return uma_mapping_pcie_pa_to_va(mapping, addr_pa);
}

/**
 * Get total mapped size in bytes (PCIe mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		Total mapped size in bytes.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_pcie_get_size(uma_mapping_t *mapping)
{
	ASSERT(mapping);
	return mapping->page_count * UMA_PAGE_SIZE;
}

/**
 * Increment mapping reference count (PCIe mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		New reference count.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_pcie_reference(uma_mapping_t *mapping)
{
	ASSERT(mapping);

	mapping->refcount++;
	ASSERT(mapping->refcount != 0);
	return mapping->refcount;
}

/**
 * Decrement mapping reference count (PCIe mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		New reference count.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_pcie_unreference(uma_mapping_t *mapping)
{
	ASSERT(mapping);

	ASSERT(mapping->refcount != 0);
	mapping->refcount--;
	return mapping->refcount;
}

/**
 * Get current reference count (PCIe mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		Current reference count.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_pcie_get_references(uma_mapping_t *mapping)
{
	ASSERT(mapping);
	return mapping->refcount;
}

static const uma_mapping_ops_t uma_mapping_pcie_ops = {
	.pa_to_va        = uma_mapping_pcie_pa_to_va,
	.va_to_pa        = uma_mapping_pcie_va_to_pa,
	.map             = uma_mapping_pcie_map,
	.unmap           = uma_mapping_pcie_unmap,
	.is_initialized  = uma_mapping_pcie_is_initialized,
	.validate_access = uma_mapping_pcie_validate_access,
	.can_access      = uma_mapping_pcie_can_access,
	.prepare_access  = uma_mapping_pcie_prepare_access,
	.get_size        = uma_mapping_pcie_get_size,
	.reference       = uma_mapping_pcie_reference,
	.unreference     = uma_mapping_pcie_unreference,
	.get_references  = uma_mapping_pcie_get_references
};

/**
 * Convert physical address to virtual address (UBUS mapping).
 *
 * Translates PA to VA using the mapping's ioremap offset. Requires mapping to be established
 * with valid addr_va.
 *
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address to convert.
 * @return		Virtual address within ioremap region.
 *
 * @ref uma_mapping_ops_t
 */
static uma_va_t
uma_mapping_ubus_pa_to_va(uma_mapping_t *mapping, uma_pa_t addr_pa)
{
	ASSERT(mapping);
	ASSERT(mapping->addr_va != NULL);

	return (uma_va_t)(uintptr)(addr_pa + (uintptr)mapping->addr_va - mapping->addr_pa);
}

/**
 * Convert virtual address to physical address (UBUS mapping).
 *
 * Translates VA to PA using the mapping's ioremap offset. Requires mapping to be established
 * with valid addr_va.
 *
 * @param mapping	Pointer to mapping structure.
 * @param addr_va	Virtual address to convert.
 * @return		Physical address.
 *
 * @ref uma_mapping_ops_t
 */
static uma_pa_t
uma_mapping_ubus_va_to_pa(uma_mapping_t *mapping, uma_va_t addr_va)
{
	ASSERT(mapping);
	ASSERT(mapping->addr_va != NULL);

	return (uma_pa_t)((uintptr)addr_va - (uintptr)mapping->addr_va + mapping->addr_pa);
}

/**
 * Establish or update ioremap mapping for specified address range (UBUS mapping).
 *
 * Creates or updates ioremap mapping to cover requested physical address range. Uses adaptive
 * sizing to reduce remapping frequency for nearby accesses. Maximum size limited to
 * UMA_MAX_IOREMAP_PAGES.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address to map.
 * @param size		Size of region to map in bytes.
 * @param flags		Window flags.
 * @return		Virtual address for accessing addr_pa, or NULL on failure.
 *
 * @ref uma_mapping_ops_t
 */
static uma_va_t
uma_mapping_ubus_map(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa, uint size,
	uma_window_flag_t flags)
{
	uma_pa_t addr_pa_align, delta;
	uint page_count;

	ASSERT(mapping);
	ASSERT(addr_pa != 0);
	ASSERT(size != 0);
	ASSERT(mapping->moveable || mapping->addr_pa == 0);

	addr_pa_align = UMA_ALIGN_TO(addr_pa, PAGE_SIZE);
	page_count    = uma_calculate_page_count(addr_pa, size, PAGE_SIZE);

	/* Scale up page count if moving within limited range to reduce remapping */
	delta = (addr_pa_align > mapping->addr_pa) ?
		(addr_pa_align - mapping->addr_pa) : (mapping->addr_pa - addr_pa_align);
	if (delta <= UMA_MAX_IOREMAP_PAGES * PAGE_SIZE) {
		page_count = MAX(page_count,
			MIN(mapping->page_count * 2, UMA_MAX_IOREMAP_PAGES));
	} else {
		page_count = MAX(page_count, mapping->page_count);
	}

	mapping->addr_pa    = addr_pa_align;
	mapping->page_count = page_count;

	/* Unmap current mapping */
	if (mapping->addr_va != NULL) {
		iounmap(mapping->addr_va);
	}

	/* Configure new ioremap mapping */
	mapping->addr_va = ioremap(mapping->addr_pa, page_count * PAGE_SIZE);
	UMA_DEBUG(ui->osh,
		"created ioremap mapping, addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA " "
		"page_count=%u\n",
		mapping->addr_pa, mapping->addr_va, page_count);

	if (mapping->addr_va == NULL) {
		return NULL;
	}

	ASSERT(addr_pa >= mapping->addr_pa);
	return uma_offset_va(mapping->addr_va, addr_pa - mapping->addr_pa);
}

/**
 * Release ioremap hardware mapping resources (UBUS mapping).
 *
 * Unmaps the ioremap region associated with this mapping.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 *
 * @ref uma_mapping_ops_t
 */
static void
uma_mapping_ubus_unmap(uma_info_t *ui, uma_mapping_t *mapping)
{
	ASSERT(mapping);

	if (mapping->addr_va) {
		iounmap(mapping->addr_va);
		mapping->addr_va = NULL;
	}
}

/**
 * Check if UBUS mapping is initialized (UBUS mapping).
 *
 * Mapping is considered initialized when it has valid ioremap region
 * (addr_va != NULL indicates successful ioremap allocation).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		TRUE if mapping is initialized, FALSE otherwise.
 *
 * @ref uma_mapping_ops_t
 */
static bool
uma_mapping_ubus_is_initialized(uma_mapping_t *mapping)
{
	ASSERT(mapping);

	return mapping->addr_va != NULL && mapping->page_count != 0;
}

/**
 * Validate UBUS mapping access constraints (UBUS mapping).
 *
 * Performs UBUS-specific validation:
 * - Mapping coverage check: UBUS windows must fully cover access range (no auto-remap)
 *
 * Prints detailed error messages before returning error codes.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address for access.
 * @param size		Access size in bytes.
 * @param flags		Window flags (unused for UBUS).
 * @return		UMA_ACCESS_OK or specific error code.
 *
 * @note Requires mapping to be initialized (checked before calling).
 * @ref uma_mapping_ops_t
 */
static uma_access_error_t
uma_mapping_ubus_validate_access(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa,
	uint size, uma_window_flag_t flags)
{
	ASSERT(mapping);
	ASSERT(uma_mapping_ubus_is_initialized(mapping));

	/* UBUS-specific mapping coverage check (UBUS doesn't auto-remap) */
	if (!UMA_RANGE_WITHIN(addr_pa, size, mapping->addr_pa,
		mapping->page_count * UMA_PAGE_SIZE)) {
		UMA_ERROR(ui->osh,
			"UBUS: mapping does not cover access: "
			"access_pa=" FORMAT_PA " mapping_pa=" FORMAT_PA " "
			"access_size=%u mapping_size=%u\n",
			addr_pa, mapping->addr_pa, size,
			mapping->page_count * UMA_PAGE_SIZE);
		return UMA_ACCESS_FAIL_BAR_CONFIG;
	}

	return UMA_ACCESS_OK;
}

/**
 * Check if UBUS mapping covers specified range (UBUS mapping).
 *
 * Returns FALSE if mapping uninitialized. For initialized mapping, checks if
 * requested range falls within ioremap region.
 *
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address to check.
 * @param size		Size of region to check in bytes.
 * @return		TRUE if mapping covers requested range, FALSE otherwise.
 *
 * @ref uma_mapping_ops_t
 */
static bool
uma_mapping_ubus_can_access(uma_mapping_t *mapping, uma_pa_t addr_pa, uint size)
{
	ASSERT(mapping);

	/* If uninitialized, range not covered */
	if (!uma_mapping_ubus_is_initialized(mapping)) {
		return FALSE;
	}

	return UMA_RANGE_WITHIN(addr_pa, size, mapping->addr_pa,
		mapping->page_count * UMA_PAGE_SIZE);
}

/**
 * Prepare UBUS mapping access (UBUS mapping).
 *
 * Pure PA to VA translation using ioremap offset. All validation already performed
 * by validate_access(). No auto-remapping for UBUS (mapping must be moved explicitly).
 *
 * @param ui		Pointer to UMA info (unused for UBUS).
 * @param mapping	Pointer to mapping structure.
 * @param addr_pa	Physical address for access.
 * @param size		Access size in bytes (unused for UBUS).
 * @param flags		Window flags (unused for UBUS).
 * @return		Virtual address for accessing addr_pa.
 *
 * @ref uma_mapping_ops_t
 */
static uma_va_t
uma_mapping_ubus_prepare_access(uma_info_t *ui, uma_mapping_t *mapping,
	uma_pa_t addr_pa, uint size, uma_window_flag_t flags)
{
	ASSERT(mapping);
	return uma_mapping_ubus_pa_to_va(mapping, addr_pa);
}

/**
 * Get total mapped size in bytes (UBUS mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		Total mapped size in bytes.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_ubus_get_size(uma_mapping_t *mapping)
{
	ASSERT(mapping);
	return mapping->page_count * UMA_PAGE_SIZE;
}

/**
 * Increment mapping reference count (UBUS mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		New reference count.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_ubus_reference(uma_mapping_t *mapping)
{
	ASSERT(mapping);
	mapping->refcount++;
	ASSERT(mapping->refcount != 0);
	return mapping->refcount;
}

/**
 * Decrement mapping reference count (UBUS mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		New reference count.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_ubus_unreference(uma_mapping_t *mapping)
{
	ASSERT(mapping);
	ASSERT(mapping->refcount != 0);
	mapping->refcount--;
	return mapping->refcount;
}

/**
 * Get current reference count (UBUS mapping).
 *
 * @param mapping	Pointer to mapping structure.
 * @return		Current reference count.
 *
 * @ref uma_mapping_ops_t
 */
static uint
uma_mapping_ubus_get_references(uma_mapping_t *mapping)
{
	ASSERT(mapping);
	return mapping->refcount;
}

static const uma_mapping_ops_t uma_mapping_ubus_ops = {
	.pa_to_va        = uma_mapping_ubus_pa_to_va,
	.va_to_pa        = uma_mapping_ubus_va_to_pa,
	.map             = uma_mapping_ubus_map,
	.unmap           = uma_mapping_ubus_unmap,
	.is_initialized  = uma_mapping_ubus_is_initialized,
	.validate_access = uma_mapping_ubus_validate_access,
	.can_access      = uma_mapping_ubus_can_access,
	.prepare_access  = uma_mapping_ubus_prepare_access,
	.get_size        = uma_mapping_ubus_get_size,
	.reference       = uma_mapping_ubus_reference,
	.unreference     = uma_mapping_ubus_unreference,
	.get_references  = uma_mapping_ubus_get_references
};

/**
 * Get appropriate mapping operations based on window flags and bus type.
 *
 * @param ui		Pointer to UMA info.
 * @param window_flags	Window flags.
 * @return		Pointer to appropriate mapping ops structure.
 */
static const uma_mapping_ops_t*
uma_get_mapping_ops(uma_info_t *ui, uma_window_flag_t window_flags)
{
	if (window_flags & UMA_WINDOW_FLAG_MEMORY_BACKED) {
#if defined(BCM_UMA_FEATURE_MEMORY_BACKED)
		return &uma_mapping_mem_ops;
#else /* BCM_UMA_FEATURE_MEMORY_BACKED */
		/* Memory-backed windows not supported in this build */
		ASSERT(0);
		return NULL;
#endif /* BCM_UMA_FEATURE_MEMORY_BACKED */
	}

	if (BUSTYPE(ui->bustype) == PCI_BUS) {
		return &uma_mapping_pcie_ops;
	} else {
		return &uma_mapping_ubus_ops;
	}
}

#endif /* !DONGLEBUILD */

// #endregion

// #region Mapping management

#if !defined(DONGLEBUILD)

/**
 * Calculate number of pages needed to fully cover specified address range.
 *
 * @param addr_start	Starting physical address.
 * @param size		Address range size in bytes.
 * @param page_size	Page size (PCIE_BAR_PAGE_SIZE or PAGE_SIZE).
 * @return		Number of pages required.
 */
static uint
uma_calculate_page_count(uma_pa_t addr_start, uint size, uint page_size)
{
	uint64 start_page, end_page;
	uint page_count;

	ASSERT(size != 0);
	ASSERT(page_size != 0);

	start_page = addr_start / page_size;
	end_page   = (addr_start + size + page_size - 1) / page_size;
	page_count = (uint)(end_page - start_page);

	ASSERT(page_count == (end_page - start_page)); /* Ensure no overflow */
	return page_count;
}

/**
 * Set a UMA mapping to a new physical address.
 *
 * Updates an existing mapping to point to a new physical address region. The mapping
 * implementation handles all address alignment and page boundary details internally.
 *
 * @note Only moveable mappings can be moved.
 * @note Mapping implementations may round up size and align addresses as needed.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to UMA mapping structure.
 * @param addr_pa	New physical address (must not be 0).
 * @param size		New size in bytes.
 * @param window_flags	Window flags for tracing and debugging.
 * @return		Virtual address corresponding to addr_pa, or NULL on mapping failure.
 */
static uma_va_t
uma_mapping_set(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa, uint size,
	uma_window_flag_t window_flags)
{
	uma_va_t addr_va;

	ASSERT(mapping);
	ASSERT(addr_pa != 0);
	ASSERT(size != 0);
	ASSERT(mapping->moveable || mapping->addr_pa == 0);
	ASSERT(mapping->ops && mapping->ops->map);
	ASSERT(!mapping->external);

	UMA_DEBUG(ui->osh,
		"setting mapping, addr_pa=" FORMAT_PA " size=0x%08x\n", addr_pa, size);

#if defined(BCM_BTRACE)
	if (window_flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(ui->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_MAPPING_SET_START,
			btrace_get_id(mapping), addr_pa, size, 0);
	}
#endif /* BCM_BTRACE */

	/* Use ops interface to perform platform-specific remapping - returns client-ready VA */
	addr_va = mapping->ops->map(ui, mapping, addr_pa, size, window_flags);
	if (addr_va == NULL) {
		UMA_ERROR(ui->osh, "mapping remap failed\n");
		ASSERT(FALSE);
		return NULL;
	}

	UMA_DEBUG(ui->osh,
		"mapping set, addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA "\n",
		addr_pa, addr_va);

#if defined(BCM_BTRACE)
	if (window_flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(ui->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_MAPPING_SET_END,
			btrace_get_id(mapping), btrace_get_id(addr_va));
	}
#endif /* BCM_BTRACE */

	return addr_va;
}

/**
 * Create a UMA mapping.
 *
 * Creates a new UMA mapping structure that maps physical memory regions into virtual address
 * space. All mappings operate on full 4K page boundaries. If addr_pa is 0, the mapping
 * structure is created but actual hardware mapping is deferred until uma_mapping_set() is
 * called.
 *
 * Moveable mappings can be moved after creation using uma_mapping_set(). Fixed mappings
 * can only be set once.
 *
 * @param ui		Pointer to UMA info.
 * @param moveable	TRUE if mapping can be moved after creation, FALSE if fixed.
 * @param pcie_window	PCIe BAR window hint for PCIe bus, ignored on other buses.
 * @param window_flags	Window flags for tracing and debugging.
 * @return		Pointer to mapping structure, or NULL on memory allocation error.
 */
static uma_mapping_t*
uma_mapping_create(uma_info_t *ui, bool moveable, pcie_bar_window_t pcie_window,
	uma_window_flag_t window_flags)
{
	UMA_DEBUG(ui->osh, "creating mapping, moveable=%u pcie_window=%u\n", moveable, pcie_window);

	uma_mapping_t *mapping = (uma_mapping_t*)MALLOCZ(ui->osh, sizeof(uma_mapping_t));
	if (mapping) {
#if defined(BCM_BTRACE)
		if (window_flags & UMA_WINDOW_FLAG_BTRACE) {
			btrace(ui->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_MAPPING_CREATE,
				btrace_get_id(mapping), moveable | ((pcie_window & 0xFF) << 8));
		}
#endif /* BCM_BTRACE */

		mapping->moveable     = moveable;
		mapping->pcie_window  = pcie_window;
		mapping->ops	      = uma_get_mapping_ops(ui, window_flags);
		mapping->next	      = ui->mapping[moveable];
		ui->mapping[moveable] = mapping;
	}

	ASSERT(mapping != NULL);
	return mapping;
}

/**
 * Destroy a UMA mapping.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to UMA mapping structure.
 * @param window_flags	Window flags for tracing and debugging.
 */
static void
uma_mapping_destroy(uma_info_t *ui, uma_mapping_t *mapping, uma_window_flag_t window_flags)
{
	if (mapping) {
		UMA_DEBUG(ui->osh,
			"destroying mapping for addr_pa=" FORMAT_PA "\n", mapping->addr_pa);

		ASSERT(mapping->ops && mapping->ops->unmap);

#if defined(BCM_BTRACE)
		if (window_flags & UMA_WINDOW_FLAG_BTRACE) {
			btrace(ui->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_MAPPING_DESTROY,
				btrace_get_id(mapping));
		}
#endif /* BCM_BTRACE */

		/* Nobody can be referncing this mapping anymore */
		ASSERT(mapping->ops->get_references(mapping) == 0);

		mapping->ops->unmap(ui, mapping);

		/* Remove from mapping list */
		if (ui->mapping[mapping->moveable] == mapping) {
			ui->mapping[mapping->moveable] = mapping->next;
		} else {
			uma_mapping_t *it = ui->mapping[mapping->moveable];
			while (it) {
				if (it->next == mapping) {
					it->next = mapping->next;
					break;
				}
				it = it->next;
			}
		}

		MFREE(ui->osh, mapping, sizeof(uma_mapping_t));
	}
}

/**
 * Increment the reference count for a UMA mapping.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to UMA mapping structure.
 * @param window_flags	Window flags for tracing and debugging.
 * @return		New reference count.
 */
static int
uma_mapping_start_use(uma_info_t *ui, uma_mapping_t *mapping, uma_window_flag_t window_flags)
{
	uint refcount;

	ASSERT(mapping);
	ASSERT(mapping->ops && mapping->ops->reference);

	refcount = mapping->ops->reference(mapping);

	UMA_DEBUG(ui->osh,
		"mapping start use, addr_pa=" FORMAT_PA " refcount=%u\n",
		mapping->addr_pa, refcount);

	return refcount;
}

/**
 * Decrement the reference count for a UMA mapping.
 *
 * If reference count reaches 0, the mapping is automatically destroyed.
 *
 * @param ui		Pointer to UMA info.
 * @param mapping	Pointer to UMA mapping structure.
 * @param window_flags	Window flags for tracing and debugging.
 * @return		New reference count, or 0 if mapping was destroyed.
 */
static int
uma_mapping_end_use(uma_info_t *ui, uma_mapping_t *mapping, uma_window_flag_t window_flags)
{
	uint refcount;

	ASSERT(mapping);
	ASSERT(mapping->ops && mapping->ops->unreference);

	refcount = mapping->ops->unreference(mapping);

	UMA_DEBUG(ui->osh,
		"mapping end use, addr_pa=" FORMAT_PA " refcount=%u\n",
		mapping->addr_pa, refcount);

	if (refcount == 0) {
		uma_mapping_destroy(ui, mapping, window_flags);
	}

	return refcount;
}

#endif /* !DONGLEBUILD */

/**
 * Get the size for a UMA mapping.
 *
 * This function calculates the total mapping size in bytes from the page count. The returned size
 * represents the full 4K page-aligned region that is actually mapped in hardware, which may
 * be larger than the originally requested size due to page alignment requirements.
 *
 * @param mapping	Pointer to UMA mapping structure, may be NULL.
 * @return		Total mapped size in bytes, or 0 if mapping is NULL.
 */
uint
uma_mapping_get_size(uma_mapping_t *mapping)
{
	ASSERT(mapping);
	ASSERT(mapping->ops && mapping->ops->get_size);

	return mapping->ops->get_size(mapping);
}

/**
 * Get mapping physical address.
 *
 * @param mapping	Pointer to UMA mapping structure.
 * @return		Mapped physical address, or 0 if mapping is NULL.
 */
uma_pa_t
uma_mapping_get_pa(uma_mapping_t *mapping)
{
	ASSERT(mapping);

	return mapping->addr_pa;
}

/**
 * Get mapping virtual address.
 *
 * @param mapping	Pointer to UMA mapping structure.
 * @return		Mapped virtual address, or NULL if mapping is NULL.
 */
uma_va_t
uma_mapping_get_va(uma_mapping_t *mapping)
{
	ASSERT(mapping);

	return mapping->addr_va;
}

#if !defined(DONGLEBUILD)

/**
 * Check if a UMA mapping can provide access to the specified physical address region.
 *
 * Validates that the mapping has an active hardware mapping (addr_va != NULL) and that the
 * requested physical address region falls entirely within the mapped 4K page boundaries.
 *
 * @param mapping	Pointer to UMA mapping structure, may be NULL.
 * @param addr_pa	Starting physical address to check.
 * @param size		Region size in bytes.
 * @return		TRUE if mapping exists, has valid hardware mapping, and fully contains
 *			the requested region within 4K page boundaries, FALSE otherwise.
 */
bool
uma_mapping_can_access(uma_mapping_t *mapping, uma_pa_t addr_pa, uint size)
{
	if (mapping) {
		ASSERT(mapping->ops && mapping->ops->can_access);
		return mapping->ops->can_access(mapping, addr_pa, size);
	}
	return FALSE;
}

/**
 * Look up a UMA mapping that can provide access to the specified physical address region.
 *
 * Since this function is used to search for existing mappings that can be shared, only
 * fixed mappings are searched.
 *
 * @param ui		Pointer to UMA info.
 * @param addr_pa	Starting physical address.
 * @param size		Region size in bytes.
 * @return		Pointer to compatible mapping, or NULL if none found.
 */
static uma_mapping_t*
uma_mapping_lookup(uma_info_t *ui, uma_pa_t addr_pa, uint size)
{
	uma_mapping_t * mapping;

	ASSERT(addr_pa != 0);
	ASSERT(size != 0);

	mapping = ui->mapping[UMA_MAPPING_FIXED];
	while (mapping) {
		ASSERT(!mapping->moveable);

		UMA_DEBUG(ui->osh,
			"checking mapping, addr_pa=" FORMAT_PA " size=0x%08x\n",
			mapping->addr_pa, uma_mapping_get_size(mapping));

		if (uma_mapping_can_access(mapping, addr_pa, size)) {
			UMA_DEBUG(ui->osh, "found mapping\n");
			return mapping;
		}
		mapping = mapping->next;
	}

	return NULL;
}

/**
 * Get the shared mapping, create if needed.
 *
 * @param ui		Pointer to UMA info.
 * @param window_flags	Window flags for tracing and debugging.
 * @return		Pointer to shared mapping, or NULL if not available.
 */
static uma_mapping_t*
uma_mapping_get_shared(uma_info_t *ui, uma_window_flag_t window_flags)
{
	/* Create the shared mapping if it doesn't exist */
	if (ui->shared_mapping == NULL) {
		UMA_DEBUG(ui->osh, "creating shared mapping\n");
		ui->shared_mapping =
			uma_mapping_create(ui, TRUE, UMA_PCIE_BAR_WINDOW_SHARED, window_flags);
		ASSERT(ui->shared_mapping);
	}

	return ui->shared_mapping;
}

/**
 * Set the mapping address for a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Starting physical address.
 */
static void
uma_window_set_mapping(uma_window_t *window, uma_pa_t addr_pa)
{
	ASSERT(window->mapping != NULL);
	ASSERT(addr_pa != 0);

	if (window->flags & UMA_WINDOW_FLAG_AUTOMATIC_BAR) {
		/* AUTOMATIC_BAR windows are always mapped to a single page */
		uma_mapping_set(window->uma_info, window->mapping,
			UMA_ALIGN_TO_PAGE(addr_pa), UMA_PAGE_SIZE, window->flags);
	} else {
		/* Non-AUTOMATIC_BAR windows are mapped to the entire window size */
		uma_mapping_set(window->uma_info, window->mapping,
			addr_pa, window->size, window->flags);
	}
}

#endif /* !DONGLEBUILD */

// #endregion

// #region Access preparation

/**
 * Prepares a UMA window for access and validates access parameters.
 *
 * - For NIC drivers over PCIe with windows configured to use either automatic BAR mapping or
 *   to use the shared PCIe BAR window, this function maps the PCIe BAR window to enable
 *   access to the specified memory range.
 * - For NIC drivers over SOC, PCIe BAR flags are cleared during window creation, so windows
 *   follow the normal mapping flow and each gets its own dedicated ioremap mapping.
 * - For FD drivers over AXI, no explicit action is needed to access the memory range.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Starting physical address.
 * @param size		Access size in bytes.
 * @param op		Planned memory operation, @ref uma_operation_t.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 * @return		Structure containing virtual address and access result code.
 */
uma_access_result_t
uma_prepare_access(uma_window_t *window, uma_pa_t addr_pa, uint size, uma_operation_t op,
	uint word_size, btrace_id_t caller_id)
{
	uma_access_result_t result = { NULL, UMA_ACCESS_OK };

#if defined(BCM_UMA_FEATURE_ACCESS_CHECK)
	result.errors = uma_window_validate_access(window,
		uma_window_pa_to_wa(window, addr_pa), size, word_size, op);
	if (result.errors != UMA_ACCESS_OK) {
		return result;
	}
#endif /* BCM_UMA_FEATURE_ACCESS_CHECK */

	uma_window_update_stats(window, addr_pa, size, op);

#if !defined(DONGLEBUILD)
	/* Use mapping interface for NIC/SOC builds */
	ASSERT(window->mapping);
	ASSERT(window->mapping->ops);

	/* Prepare access and get VA (handles validation, remapping, and translation) */
	result.addr_va = window->mapping->ops->prepare_access(window->uma_info, window->mapping,
		addr_pa, size, window->flags);
	if (result.addr_va == NULL) {
		result.errors = UMA_ACCESS_FAIL_MAPPING;
	}
#else /* DONGLEBUILD */
	result.addr_va = (uma_va_t)(uintptr)addr_pa;
#endif /* !DONGLEBUILD */

	return result;
}

/**
 * Run read/write intercept function if available.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Starting physical address.
 * @param value		Pointer to value storage.
 * @param size		Value size in bytes.
 * @param stage		Operation type and stage, @ref uma_stage_t.
 * @return		TRUE to proceed with regular read/write operation, FALSE to skip.
 */
bool
uma_run_intercept(uma_window_t *window, uma_pa_t addr_pa, void *value, uint size, uma_stage_t stage)
{
#if defined(BCM_UMA_FEATURE_INTERCEPT)
	return window->intercept_fn == NULL ||
		(*window->intercept_fn)(window, addr_pa, value, size, stage,
			window->intercept_cbdata);
#else /* BCM_UMA_FEATURE_INTERCEPT */
	return TRUE;
#endif /* BCM_UMA_FEATURE_INTERCEPT */
}

// #endregion

// #region Statistics

static void
uma_window_update_stats(uma_window_t *window, uma_pa_t addr_pa, uint size, uma_operation_t op)
{
#if defined(BCM_UMA_STATS)
	window->s.addr_pa_min  = MIN(window->s.addr_pa_min, addr_pa);
	window->s.addr_pa_max  = MAX(window->s.addr_pa_max, addr_pa + size - 1);
	window->s.addr_pa_last = addr_pa;

	if (op == UMA_OP_READ) {
		window->s.read_count++;
	} else if (op == UMA_OP_WRITE) {
		window->s.write_count++;
	}
#endif /* BCM_UMA_STATS */
}

/**
 * Reset statistics.
 *
 * @param ui		Pointer to UMA info.
 */
void
uma_reset_stats(uma_info_t *ui)
{
#if defined(BCM_UMA_STATS)
	ASSERT(ui);

	uma_window_t *window = ui->windows;
	while (window != NULL) {
		bzero(&window->s, sizeof(window->s));
		window->s.addr_pa_min  = UMA_ADDR_PA_NONE;
		window->s.addr_pa_last = UMA_ADDR_PA_NONE;
		window = window->next;
	}
#endif /* BCM_UMA_STATS */
}

// #endregion

// #region Window management (internal)

/**
 * Get the UMA instance.
 *
 * @param osh		Pointer to OS handle.
 * @return		Pointer to UMA instance.
 */
uma_info_t*
uma_get_inst(osl_t *osh)
{
	return globals(osh)->uma;
}

/**
 * Get the SI handle.
 *
 * @param osh		Pointer to OS handle.
 * @return		Pointer to SI handle.
 */
si_t*
uma_get_sih(osl_t *osh)
{
	return uma_get_inst(osh)->sih;
}

/**
 * Find a UMA window by id.
 *
 * @param osh		Pointer to OS handle.
 * @param id		Window identifier string.
 * @return		Pointer to UMA window structure, or NULL if not found.
 */
uma_window_t*
uma_window_find_by_id(osl_t *osh, const char *id)
{
	uma_info_t *ui = uma_get_inst(osh);
	uma_window_t *window = ui->windows;

	while (window && id) {
		if (strncmp(window->id, id, 64) == 0) {
			return window;
		}
		window = window->next;
	}
	return NULL;
}

/**
 * Calculate all three address types from one known address type.
 *
 * Given one address type (PA, VA, or WA), calculates the other two address types
 * relative to the specified window. This enables efficient address type conversion
 * without redundant calculations.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_type	Which address type is provided in addr structure.
 * @param addr		Pointer to address set structure (input/output).
 *			On input: Contains one address (PA, VA, or WA) depending on addr_type.
 *			On output: All three address fields populated.
 * @return		TRUE on success, FALSE if addr_type invalid.
 */
bool
uma_window_calculate_addresses(uma_window_t *window, uma_addr_type_t addr_type,
	uma_addr_set_t *addr)
{
	ASSERT(window != NULL);
	ASSERT(addr != NULL);

	switch (addr_type) {
		case UMA_ADDR_TYPE_PA:
			addr->addr_va = uma_window_pa_to_va(window, addr->addr_pa);
			addr->addr_wa = uma_window_pa_to_wa(window, addr->addr_pa);
			return TRUE;
		case UMA_ADDR_TYPE_VA:
			addr->addr_pa = uma_window_va_to_pa(window, addr->addr_va);
			addr->addr_wa = uma_window_pa_to_wa(window, addr->addr_pa);
			return TRUE;
		case UMA_ADDR_TYPE_WA:
			addr->addr_pa = uma_window_wa_to_pa(window, addr->addr_wa);
			addr->addr_va = uma_window_pa_to_va(window, addr->addr_pa);
			return TRUE;
		default:
			ASSERT(FALSE);
			return FALSE;
	}
}

/**
 * Modify flags for the specified window.
 *
 * @note Not all flags can be modified.
 *
 * @param window	Pointer to UMA window structure.
 * @param flags		Flags to modify.
 * @param value		New flags value.
 */
void
uma_window_set_flag(uma_window_t *window, uint32 flags, uint32 value)
{
	ASSERT(UMA_WINDOW_VALID(window));

	flags &= (UMA_WINDOW_FLAG_TRACE_DEBUG | UMA_WINDOW_FLAG_TRACE_RW | UMA_WINDOW_FLAG_BTRACE);

	window->flags &= ~flags;
	window->flags |= (value & flags);
}

/**
 * Modify flags for all windows
 *
 * @note Not all flags can be modified.
 *
 * @param osh		Pointer to OS handle.
 * @param flags		Flags to modify.
 * @param value		New flags value.
 */
void
uma_window_set_flag_all(osl_t *osh, uint32 flags, uint32 value)
{

	uma_info_t *ui = uma_get_inst(osh);
	uma_window_t *window;

	ASSERT(ui);

	window = ui->windows;
	while (window) {
		uma_window_set_flag(window, flags, value);
		window = window->next;
	}
}

/**
 * Get the UMA shared window.
 *
 * - The shared window is intended for infrequent or short-term use.
 * - The shared window is a 4K page-aligned window.
 * - Clients can change the window mapping and then use it to access the mapped memory region.
 * - There is no obligation to restore the shared window after use
 * - Clients need to make sure the window remains static for the duration of use.
 * - Shared windows are not thread safe.
 *
 * Also see dedicated read/write functions that use the shared window: @ref uma_shared_read16,
 * @ref uma_shared_read32, @ref uma_shared_write16, @ref uma_shared_write32
 *
 * @param osh		Pointer to OS handle.
 * @return		Pointer to shared window.
 */
uma_window_t*
uma_get_shared_window(osl_t *osh)
{
	return uma_get_inst(osh)->shared_window;
}

/**
 * Get the UMA shared window and set it to the specified physical address.
 *
 * This function retrieves the shared UMA window and then configures it to access the specified
 * physical address. This is a convenience function that combines the
 * @ref uma_get_shared_window and @ref uma_window_set.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Starting physical address.
 * @return		Pointer to shared window.
 */
uma_window_t*
uma_get_shared_window_at(osl_t *osh, uma_pa_t addr_pa)
{
	uma_window_t *window = uma_get_shared_window(osh);
	uma_window_set_internal(window, addr_pa, btrace_get_caller());
	return window;
}

/**
 * Create a UMA window for accessing a specific memory range.
 *
 * This function allocates a new uma_window_t structure and configures it. It is the caller's
 * responsibility to free the allocated memory using @ref uma_window_destroy.
 *
 * Windows configured for automatic PCIe BAR mapping are not fully backed by PCIe BAR windows at
 * all times. The underlying physical address space is mapped on demand when using UMA accessors.
 * When using legacy R_REG/W_REG accessors, the virtual address must be checked for safety to
 * ensure the window mode is compatible with legacy access.
 *
 * - Use @ref uma_window_get_va_for_legacy to get the virtual address of the window when
 * using the legacy R_REG/W_REG macros.
 * - Use @ref uma_window_get_va to get the virtual address of the window when using the
 * UMA read/write functions.
 *
 * When PCIE_BAR_WINDOW_CONFIG is specified as the pcie_window parameter, the PCIe BAR window
 * management service will determine the window index to use from static configuration.
 *
 * When PCIE_BAR_WINDOW_ANY is specified as the pcie_window parameter, the PCIe BAR window
 * management service will automatically select an appropriate window index to use.
 *
 * @warning Window accesses using named addressing will ASSERT in debug builds if struct_type
 * does not match the window's type. Type checking is disabled in release builds or when the window
 * is created with struct_type == NULL.
 *
 * @param osh		Pointer to OS handle.
 * @param addr		Physical address for window.
 * @param size		Address range size in bytes.
 * @param pcie_window	PCIe BAR window index, PCIE_BAR_WINDOW_ANY or PCIE_BAR_WINDOW_CONFIG,
 *			see @ref pcie_bar_window_t.
 * @param flags		Window flags, @ref uma_window_flag_t.
 * @param struct_type	Structure type for type checking, or NULL to disable.
 * @param id		Unique window id.
 * @return		Pointer to new UMA window, or NULL if an error occurs.
 */
uma_window_t*
uma_window_create_internal(osl_t *osh, uintptr addr, uint size, pcie_bar_window_t pcie_window,
	uma_window_flag_t flags, const char *struct_type, const char *id)
{
	uma_info_t *ui = uma_get_inst(osh);
	uma_window_t *window;

	ASSERT(ui);
	ASSERT(size != 0);
	ASSERT(id && *id);

	window = (uma_window_t*)MALLOCZ(osh, sizeof(uma_window_t));
	if (window == NULL) {
		UMA_ERROR(osh, "failed to allocate window, size=%u id=%s\n", size, id);
		ASSERT(FALSE);
		return NULL;
	}

#if defined(BCMDBG)
	/* Always enable btrace and text tracing for the window in internal builds */
	flags |= UMA_WINDOW_FLAG_BTRACE;
	//flags |= UMA_WINDOW_FLAG_TRACE_DEBUG;
	//flags |= UMA_WINDOW_FLAG_TRACE_RW;
#endif /* BCMDBG */

	if (flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_WINDOW_CREATE_START,
			btrace_get_id(window), (uint32)addr, (uint16)size | (flags << 16),
			btrace_get_caller());
	}

	window->uma_info    = ui;
	window->flags       = flags;
	window->size        = size;
	window->word_size   = 4;	/* Default: 32-bit */
	window->word_size   = (flags & UMA_WINDOW_FLAG_WORD_SIZE_64) ? 8 : window->word_size;
	window->word_size   = (flags & UMA_WINDOW_FLAG_WORD_SIZE_16) ? 2 : window->word_size;
	window->word_size   = (flags & UMA_WINDOW_FLAG_WORD_SIZE_8)  ? 1 : window->word_size;
	window->id          = id;
	window->struct_type = struct_type && strncmp(struct_type, "NULL", INT_MAX) ?
		/* */			struct_type : NULL;

	/* Handle memory-backed vs register-backed windows */
	if (flags & UMA_WINDOW_FLAG_MEMORY_BACKED) {
#if !defined(BCM_UMA_FEATURE_MEMORY_BACKED)
		/* Feature not enabled - cannot create memory-backed windows */
		UMA_ERROR(osh, "Memory-backed windows not supported "
			"(BCM_UMA_FEATURE_MEMORY_BACKED not defined)\n");
		MFREE(osh, window, sizeof(uma_window_t));
		return NULL;
#else /* BCM_UMA_FEATURE_MEMORY_BACKED */
		/* Memory-backed window: store memory pointer in addr_pa */
		window->addr_pa = (uma_pa_t)addr;
#if !defined(DONGLEBUILD)
		/* Create a MEM mapping for memory-backed windows */
		window->mapping = uma_mapping_create(window->uma_info,
			(flags & UMA_WINDOW_FLAG_MOVEABLE) ? TRUE : FALSE,
			PCIE_BAR_WINDOW_ANY, flags);
		if (window->mapping) {
			/* Initialize mapping only if addr is valid (lazy mapping support) */
			if ((uma_pa_t)addr != 0) {
				window->mapping->addr_pa = (uma_pa_t)addr;
				window->mapping->addr_va = (uma_va_t)(uintptr)addr;
				window->mapping->page_count = uma_calculate_page_count(
					window->mapping->addr_pa, size, UMA_PAGE_SIZE);
			}
			uma_mapping_start_use(window->uma_info, window->mapping, window->flags);
		}
#endif /* !DONGLEBUILD */
#endif /* !BCM_UMA_FEATURE_MEMORY_BACKED */
	} else {
		/* Register-backed window: store physical address in addr_pa */
		window->addr_pa = (uma_pa_t)addr;

#if !defined(DONGLEBUILD)
		if (BUSTYPE(window->uma_info->bustype) == PCI_BUS) {
			window->pcie_window = pcie_window;

			/* Shared BAR implies moveable window */
			if (window->flags & UMA_WINDOW_FLAG_SHARED_BAR) {
				ASSERT(size == UMA_WINDOW_4K);
				window->flags |= UMA_WINDOW_FLAG_MOVEABLE;
				window->pcie_window = UMA_PCIE_BAR_WINDOW_SHARED;
			}
		} else {
			/* Clear PCIe-specific flags for SOC builds */
			window->flags &= ~UMA_WINDOW_FLAG_AUTOMATIC_BAR;
			window->flags &= ~UMA_WINDOW_FLAG_SHARED_BAR;
			window->pcie_window = PCIE_BAR_WINDOW_ANY;
		}
#else /* !DONGLEBUILD */
		/* Clear PCIe-specific flags for FD builds */
		window->flags &= ~UMA_WINDOW_FLAG_AUTOMATIC_BAR;
		window->flags &= ~UMA_WINDOW_FLAG_SHARED_BAR;
#endif /* !DONGLEBUILD */

#if !defined(DONGLEBUILD)
		/* Attach mapping for register-backed windows only */
		UMA_DEBUG_WINDOW(osh, window,
			"attaching mapping to window, addr_pa=" FORMAT_PA " size=0x%08x\n",
			(uma_pa_t)addr, window->size);

		if (window->flags & UMA_WINDOW_FLAG_SHARED_BAR) {
			/* Handle windows that use the shared mapping */
			UMA_DEBUG_WINDOW(osh, window, "using shared mapping\n");
			window->mapping = uma_mapping_get_shared(window->uma_info, window->flags);
		} else if (window->flags & UMA_WINDOW_FLAG_AUTOMATIC_BAR) {
			/* Handle windows that use automatic BAR mapping */
			UMA_DEBUG_WINDOW(osh, window, "creating new automatic mapping\n");
			window->mapping = uma_mapping_create(window->uma_info, TRUE,
				window->pcie_window, window->flags);
		} else {
			/* Check if we can share a mapping */
			if ((uma_pa_t)addr != 0 && !(window->flags & UMA_WINDOW_FLAG_MOVEABLE)) {
				window->mapping = uma_mapping_lookup(window->uma_info,
					(uma_pa_t)addr, window->size);
				if (window->mapping != NULL) {
					UMA_DEBUG_WINDOW(osh, window,
						"sharing existing fixed mapping for "
						"addr_pa=" FORMAT_PA "\n",
						(uma_pa_t)addr);
					STATS_ONLY(window->s.sharing_count++);
				}
			}

			if (window->mapping == NULL) {
				/* Create a new mapping */
				window->mapping = uma_mapping_create(window->uma_info,
					(window->flags & UMA_WINDOW_FLAG_MOVEABLE) != 0,
					window->pcie_window, window->flags);

				/* Configure the mapping only if we have a valid physical address */
				if ((uma_pa_t)addr != 0) {
					uma_window_set_mapping(window, (uma_pa_t)addr);
					STATS_ONLY(window->s.map_count++);
				}
			}
		}

		ASSERT(window->mapping != NULL);
		uma_mapping_start_use(window->uma_info, window->mapping, window->flags);
#endif /* !DONGLEBUILD */
	}

#if defined(BCM_UMA_STATS)
	window->s.addr_pa_min  = UMA_ADDR_PA_NONE;
	window->s.addr_pa_last = UMA_ADDR_PA_NONE;
#endif /* BCM_UMA_STATS */

	window->next = ui->windows;
	ui->windows  = window;

	UMA_DEBUG_WINDOW(osh, window,
		"creating window, window=" FORMAT_PTR " addr_pa=" FORMAT_PA " size=0x%08x "
		"pcie_window=%u flags=0x%x struct_type=%s\n",
		window, (uma_pa_t)addr, size, pcie_window, window->flags, window->struct_type);

	if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_WINDOW_CREATE_END,
			btrace_get_id(window), NIC_ONLY(btrace_get_id(window->mapping), 0),
			btrace_get_id(uma_window_get_va(window, 0)),
			NIC_ONLY(window->mapping->pcie_window, PCIE_BAR_WINDOW_ANY));
	}

	return window;
}

/**
 * Destroy a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 */
void
uma_window_destroy(uma_window_t *window)
{
	if (UMA_WINDOW_VALID(window)) {
		UMA_DEBUG_WINDOW(window->uma_info->osh, window,
			"destroying window, addr_pa=" FORMAT_PA "\n", window->addr_pa);

#if !defined(DONGLEBUILD)
		/* Release the mapping */
		if (window->mapping != NULL) {
			uma_mapping_end_use(window->uma_info, window->mapping, window->flags);
			window->mapping = NULL;
		}
#endif /* !DONGLEBUILD */

		/* Remove from window list */
		if (window->uma_info->windows == window) {
			window->uma_info->windows = window->next;
		} else {
			uma_window_t *it = window->uma_info->windows;
			while (it) {
				if (it->next == window) {
					it->next = window->next;
					break;
				}
				it = it->next;
			}
		}

		MFREE(window->uma_info->osh, window, sizeof(uma_window_t));
	}
}

/**
 * Create a UMA sub-window using a physical address offset from parent window.
 *
 * This function creates a child UMA window that maps to a specific offset within a parent
 * window.The child window inherits the parent's traits but provides and independent access
 * window. In most cases, the child will share the mapping with the parent window.
 *
 * @warning This function will ASSERT in debug builds if offset is outside the parent
 * window's address range. In release builds, providing an out-of-bounds offset will
 * lead to undefined behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa
 * to validate offsets before calling.
 *
 * @param window	Parent UMA window.
 * @param offset	Byte offset from parent window base address.
 * @param size		Sub-window size in bytes.
 * @param struct_type	Structure type for type checking, or NULL to disable.
 * @param id		Identifier string for the new window.
 * @return		Pointer to new UMA window or NULL on failure.
 */
uma_window_t*
uma_window_clone_internal(uma_window_t *window, uint offset, uint size, const char *struct_type,
	const char *id)
{
	ASSERT(UMA_WINDOW_VALID(window));
	ASSERT(uma_window_check_range_wa(window, offset, size));

	return uma_window_create_internal(window->uma_info->osh,
		uma_offset_pa(window->addr_pa, offset), size, PCIE_BAR_WINDOW_ANY,
		window->flags, struct_type, id);
}

/**
 * Check if a UMA window references the specified structure type.
 *
 * @note Type checking is disabled in release builds or when the window was created with
 * struct_type == NULL.
 *
 * @param window	Pointer to UMA window structure.
 * @param struct_type	Structure type to validate against window (as string).
 * @return		TRUE if types match or window has no type, FALSE otherwise.
 */
bool
uma_window_check_type_internal(uma_window_t *window, const char *struct_type)
{
#if defined(BCMDBG)
	ASSERT(UMA_WINDOW_VALID(window));

	if (window->struct_type && struct_type) {
		return strncmp(window->struct_type, struct_type, INT_MAX) == 0;
	}
#endif /* !defined(BCMDBG) */

	return TRUE;
}

/**
 * Assert that a UMA window references the specified structure type.
 *
 * This function will report an error and ASSERT in debug builds if struct_type does not match
 * the window's struct type (unless the window was created with struct_type == NULL).

 *
 * @note Type checking is disabled in release builds or when the window was created with
 * struct_type == NULL.
 *
 * @param window	Pointer to UMA window structure.
 * @param struct_type	The type that was requested in the accessor (as string).
 * @param id		Caller id.
 * @return		TRUE if types match or window has no type, FALSE if mismatch.
 */
bool
uma_window_assert_type_internal(uma_window_t *window, const char *struct_type, const char *id)
{
#if defined(BCMDBG)
	if (!uma_window_check_type_internal(window, struct_type)) {
		UMA_ERROR_WINDOW(window->uma_info->osh, window,
			"type check failed! expected=%s requested=%s caller=%s\n",
			window->struct_type ? window->struct_type : "none",
			struct_type ? struct_type : "none",
			id ? id : "unknown");
		ASSERT(FALSE);
		return FALSE;
	}
#endif /* !defined(BCMDBG) */

	return TRUE;
}

/**
 * Set a UMA window to the specified physical address.
 *
 * Windows configured for automatic PCIe BAR mapping are not fully backed by PCIe BAR windows at
 * all times. The underlying physical address space is mapped on demand when using UMA accessors.
 * When using legacy R_REG/W_REG accessors, the virtual address must be checked for safety to
 * ensure the window mode is compatible with legacy access.
 *
 * - Use @ref uma_window_get_va_for_legacy to get the virtual address of the window when
 * using the legacy R_REG/W_REG macros.
 * - Use @ref uma_window_get_va to get the virtual address of the window when using the
 * UMA read/write functions.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Starting physical address.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_window_set_internal(uma_window_t *window, uma_pa_t addr_pa, btrace_id_t caller_id)
{
	osl_t *osh;

	ASSERT(UMA_WINDOW_VALID(window));

	osh = window->uma_info->osh;

	if (addr_pa != 0 && addr_pa != window->addr_pa) {
		/* Block changes to fixed windows */
		if (window->addr_pa != 0 && !(window->flags & UMA_WINDOW_FLAG_MOVEABLE)) {
			UMA_ERROR_WINDOW(osh, window,
				"fixed window is already set! addr_pa=" FORMAT_PA "\n",
				window->addr_pa);
			ASSERT(FALSE);
			return;
		}

		if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
			btrace(osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_WINDOW_SET_START,
				btrace_get_id(window), window->addr_pa,
				btrace_get_caller_ex(caller_id));
		}

#if !defined(DONGLEBUILD)
		/* Check if we need to reconfigure the hardware mapping */
		ASSERT(window->mapping != NULL);
		if (!uma_mapping_can_access(window->mapping, addr_pa, window->size)) {
			/* Configure hardware mapping for the new address */
			uma_window_set_mapping(window, addr_pa);
			STATS_ONLY(window->s.move_count++);
		} else {
			STATS_ONLY(window->s.suppress_count++);
		}
#endif /* !DONGLEBUILD */

		window->addr_pa = addr_pa;

		STATS_ONLY(window->s.move_count++);

		if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
			btrace(osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_WINDOW_SET_END,
				btrace_get_id(window), btrace_get_id(uma_window_get_va(window, 0)));
		}

		UMA_DEBUG_WINDOW(osh, window,
			"set window, addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA "\n",
			window->addr_pa, uma_window_get_va(window, 0));
	}
}

// #endregion

// #region Command handlers

/**
 * UMA trace command - enable/disable trace flags for windows.
 *
 * @param ui		Pointer to UMA info structure.
 * @param argc		Argument count.
 * @param argv		Pointer to argument strings.
 * @param buf		Pointer to response buffer.
 */
static void
uma_cmd_trace(uma_info_t *ui, uint argc, char **argv, struct bcmstrbuf *buf)
{
	osl_t *osh = ui->osh;
	const char *window_id = NULL;
	uma_window_t *window = NULL; /* Apply to all windows */
	uint32 flags = UMA_WINDOW_FLAG_TRACE_DEBUG | UMA_WINDOW_FLAG_TRACE_RW;
	bool enable;

	if (bcm_cmd_is_cry_for_help(argc-1, argv+1, TRUE, FALSE)) {
		bcm_bprintf(buf, "usage: %s %s [window:<id>] {enable|disable}\n", argv[0], argv[1]);
		return;
	}

	argc -= 2;
	argv += 2;

	/* Parse optional window argument */
	(void)bcm_cmd_has_option_str(argc, argv, "window", &window_id);
	if (window_id) {
		window = uma_window_find_by_id(osh, window_id);
		if (!window) {
			bcm_bprintf(buf, "window '%s' not found\n", window_id);
			return;
		}
	}

	/* Parse enable/disable using bcm_cmd helpers */
	enable = !bcm_cmd_has_option(argc, argv, "disable", NULL);

	/* Apply to specific window or all windows */
	if (window) {
		uma_window_set_flag(window, flags, enable ? flags : 0);
		bcm_bprintf(buf, "trace flags %s for window '%s'\n",
			enable ? "enabled" : "disabled", window->id);
	} else {
		uma_window_set_flag_all(osh, flags, enable ? flags : 0);
		bcm_bprintf(buf, "trace flags %s for all windows\n",
			enable ? "enabled" : "disabled");
	}
}

/**
 * UMA btrace command - enable/disable btrace flag for windows.
 *
 * @param ui		Pointer to UMA info structure.
 * @param argc		Argument count.
 * @param argv		Pointer to argument strings.
 * @param buf		Pointer to response buffer.
 */
static void
uma_cmd_btrace(uma_info_t *ui, uint argc, char **argv, struct bcmstrbuf *buf)
{
	osl_t *osh = ui->osh;
	const char *window_id = NULL;
	uma_window_t *window = NULL; /* Apply to all windows */
	uint32 flags = UMA_WINDOW_FLAG_BTRACE;
	bool enable;

	if (bcm_cmd_is_cry_for_help(argc-1, argv+1, TRUE, FALSE)) {
		bcm_bprintf(buf, "usage: %s %s [window:<id>] {enable|disable}\n", argv[0], argv[1]);
		return;
	}

	argc -= 2;
	argv += 2;

	/* Parse optional window argument */
	(void)bcm_cmd_has_option_str(argc, argv, "window", &window_id);
	if (window_id) {
		window = uma_window_find_by_id(osh, window_id);
		if (!window) {
			bcm_bprintf(buf, "window '%s' not found\n", window_id);
			return;
		}
	}

	/* Parse enable/disable using bcm_cmd helpers */
	enable = !bcm_cmd_has_option(argc, argv, "disable", NULL);

	/* Apply to specific window or all windows */
	if (window) {
		uma_window_set_flag(window, flags, enable ? flags : 0);
		bcm_bprintf(buf, "btrace flag %s for window '%s'\n",
			enable ? "enabled" : "disabled", window->id);
	} else {
		uma_window_set_flag_all(osh, flags, enable ? flags : 0);
		bcm_bprintf(buf, "btrace flag %s for all windows\n",
			enable ? "enabled" : "disabled");
	}
}

/**
 * Handle 'status' subcommand.
 *
 * @param ui		Pointer to UMA info.
 * @param argc		Argument count.
 * @param argv		Pointer to argument strings.
 * @param buf		Pointer to response buffer.
 */
static void
uma_cmd_status(uma_info_t *ui, uint argc, char **argv, struct bcmstrbuf *buf)
{
	uma_window_t *window = ui->windows, *current_window = ui->windows;
	uma_mapping_t *mapping UNUSED_VAR;
	uint max_type_len = 8, page = 0;
	bool reset;

	const uint page_count = 2;
	static const char *page_descriptions[] = {
		"unknown", "windows", "statistics"
	};

	if (bcm_cmd_is_cry_for_help(argc-1, argv+1, TRUE, FALSE)) {
		bcm_bprintf(buf, "usage: %s %s [page:<n>] [reset]\n", argv[0], argv[1]);
		return;
	}

	argc -= 2;
	argv += 2;

	/* Parse optional page argument */
	(void)  bcm_cmd_has_option(argc, argv, "page", &page);
	reset = bcm_cmd_has_option(argc, argv, "reset", NULL);

	page = MAX(1, page);
	if (page > page_count) {
		bcm_bprintf(buf, "invalid page %u\n", page);
		return;
	}

	if (page == 1) {
		while (current_window) {
			uint len = current_window->struct_type ?
				strlen(current_window->struct_type) : 0;
			max_type_len = MAX(max_type_len, len);
			current_window = current_window->next;
		}

		bcm_bprintf(buf,
			HEADER_PTR_L " " HEADER_PTR " " HEADER_PTR
			" %10s %4s %9s " HEADER_PTR " %-*s %s\n",
			"WINDOW", "ADDR_VA", "ADDR_PA", "SIZE", "WORD", "FLAG", "MAPPING",
			(int)max_type_len, "TYPE", "ID");
	} else {
		bcm_bprintf(buf,
			HEADER_PTR_L " %10s %10s %10s %10s %10s %10s %10s %10s %10s %10s %s\n",
			"WINDOW", "READ_CNT", "WRITE_CNT", "MOVE_CNT", "MAP_CNT",
			"SUP_CNT", "SHARE_CNT", "PA_MIN", "PA_MAX", "PA_SPAN", "PA_LAST", "ID");
	}

	while (window) {
		if (page == 1) {
			bcm_bprintf(buf,
				FORMAT_PTR " " FORMAT_PTR " " FORMAT_PA " 0x%08x %4u "
				"%c%c%c%c%c%c%c%c%c " FORMAT_PTR " %-*s %s\n",
				window,
				uma_window_get_va(window, 0),
				uma_window_get_pa(window, 0),
				uma_window_get_size(window),
				uma_window_get_word_size(window),
				'R',  /* All windows are register-backed */
				window->flags & UMA_WINDOW_FLAG_MOVEABLE ?      'M' : 'F',
				window->flags & UMA_WINDOW_FLAG_AUTOMATIC_BAR ? 'A' : '.',
				window->flags & UMA_WINDOW_FLAG_SHARED_BAR ?    'S' : '.',
				window->flags & UMA_WINDOW_FLAG_READONLY ?      'R' : '.',
				window->flags & UMA_WINDOW_FLAG_TRACE_DEBUG ?   'd' : '.',
				window->flags & UMA_WINDOW_FLAG_TRACE_RW ?      'r' : '.',
				window->flags & UMA_WINDOW_FLAG_BTRACE ?        'B' : '.',
#if defined(BCM_UMA_FEATURE_INTERCEPT)
				window->intercept_fn ? 'I' : '.',
#else /* BCM_UMA_FEATURE_INTERCEPT */
				'.',
#endif /* BCM_UMA_FEATURE_INTERCEPT */
#if !defined(DONGLEBUILD)
				window->mapping,
#else /* DONGLEBUILD */
				(void*)UMA_ADDR_PA_NONE,
#endif /* DONGLEBUILD */
				(uint)max_type_len,
				window->struct_type ? window->struct_type : "no type",
				window->id);
		} else {
#if defined(BCM_UMA_STATS)
			bcm_bprintf(buf,
				FORMAT_PTR " %10u %10u %10u %10u %10u %10u 0x%08x 0x%08x "
				"0x%08x 0x%08x %s\n",
				window,
				window->s.read_count,
				window->s.write_count,
				window->s.move_count,
				window->s.map_count,
				window->s.suppress_count,
				window->s.sharing_count,
				(uint32)window->s.addr_pa_min,
				(uint32)window->s.addr_pa_max,
				(uint32)((window->s.addr_pa_min != UMA_ADDR_PA_NONE) ?
					window->s.addr_pa_max - window->s.addr_pa_min + 1 : 0),
				(uint32)window->s.addr_pa_last,
				window->id);
#else /* BCM_UMA_STATS */
			bcm_bprintf(buf,
				FORMAT_PTR " %10u %10u %10u %10u %10u %10u 0x%08x 0x%08x "
				"0x%08x 0x%08x %s\n",
				window,
				0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				window->id);
#endif /* BCM_UMA_STATS */
		}
		window = window->next;
	}

	if (page == 1) {
		/* Print mapping list */
		bcm_bprintf(buf, "\n"
			HEADER_PTR_L " " HEADER_PTR " %10s %10s %10s %4s %7s %7s %s\n",
			"MAPPING", "ADDR_VA", "ADDR_PA", "SIZE", "PAGE_CNT", "FLAG",
			"BAR_WIN", "REF_CNT", "USERS");

		for (int i = UMA_MAPPING_FIXED; i <= UMA_MAPPING_DYNAMIC; i++) {
			mapping = ui->mapping[i];
			while (mapping) {
				bcm_bprintf(buf,
					FORMAT_PTR " " FORMAT_VA " " FORMAT_PA " 0x%08x %10u "
					"  %c%c %7u %7d ",
					mapping,
					mapping->addr_va,
					mapping->addr_pa,
					uma_mapping_get_size(mapping),
					mapping->page_count,
					mapping->moveable ? 'M' : 'F',
					mapping->external ? 'E' : '.',
					mapping->pcie_window,
					mapping->refcount);

				window = ui->windows;
				while (window) {
					if (window->mapping == mapping) {
						bcm_bprintf(buf, "%s ", window->id);
					}
					window = window->next;
				}
				bcm_bprintf(buf, "\n");

				mapping = mapping->next;
			}
		}
	}

	bcm_cmd_paging_footer(page, page_count,
		page <= page_count ? page_descriptions[page] : "unknown", buf);

	if (reset) {
		uma_reset_stats(ui);
	}
}

#if defined(BCM_BTRACE)

/**
 * Get trace metadata for UMA module.
 *
 * Outputs window ID to name mappings for btrace event correlation. The output format matches
 * the convention used by other modules: each line contains an 8-digit hex ID, type string,
 * and identifier string.
 *
 * @param ui	Pointer to UMA info.
 * @param buf	Pointer to target buffer.
 */
static void
uma_tracedata_cmd(uma_info_t *ui, struct bcmstrbuf *buf)
{
	uma_window_t *window;

	ASSERT(ui != NULL);

	btrace_tracedata_header(ui->osh, "uma", buf);

	window = ui->windows;
	while (window) {
		bcm_bprintf(buf, "%08x uma_window %s\n",
			btrace_get_id(window), window->id);
		window = window->next;
	}
}

#endif /* BCM_BTRACE */

/**
 * Main UMA command handler.
 *
 * @param context	Pointer to UMA info.
 * @param argc		Argument count.
 * @param argv		Pointer to argument strings.
 * @param buf		Pointer to response buffer.
 * @return		BCME_OK.
 */
int
uma_cmd(void *context, uint argc, char **argv, struct bcmstrbuf *buf)
{
	uma_info_t *ui = (uma_info_t*)context;

	if (!bcm_cmd_is_cry_for_help(argc, argv, FALSE, TRUE)) {
		if (bcm_cmd_is_arg(argc, argv, 1, "status")) {
			uma_cmd_status(ui, argc, argv, buf);
		} else if (bcm_cmd_is_arg(argc, argv, 1, "trace")) {
			uma_cmd_trace(ui, argc, argv, buf);
		} else if (bcm_cmd_is_arg(argc, argv, 1, "btrace")) {
			uma_cmd_btrace(ui, argc, argv, buf);
		} else if (bcm_cmd_is_arg(argc, argv, 1, "reset")) {
			uma_reset_stats(ui);
#if defined(BCM_BTRACE)
		} else if (bcm_cmd_is_arg(argc, argv, 1, "tracedata")) {
			uma_tracedata_cmd(ui, buf);
#endif /* BCM_BTRACE */
		} else {
			bcm_bprintf(buf, "unknown subcommand\n");
		}
	} else {
		bcm_bprintf(buf, "usage: %s {status|trace|btrace|reset|tracedata}\n", argv[0]);
	}

	return BCME_OK;
}

// #endregion

/**
 * Initialize the UMA module.
 *
 * @param osh		Pointer to OS handle.
 * @param sih		Pointer to SI handle.
 * @return		BCME_OK on success, or error code.
 */
int
BCMATTACHFN(uma_init)(osl_t *osh, si_t *sih)
{
	uma_info_t *ui;

	ASSERT(osh != NULL);
	ASSERT(sih != NULL);

	/* Only one instance allowed */
	if (uma_get_inst(osh) != NULL) {
		return BCME_OK;
	}

	UMA_DEBUG(osh, "init, bustype=%d\n", sih->bustype);

	ui = (uma_info_t*)MALLOCZ(osh, sizeof(uma_info_t));
	if (ui == NULL) {
		ASSERT(FALSE);
		return BCME_NOMEM;
	}

	ui->osh     = osh;
	ui->sih     = sih;
	ui->bustype = sih->bustype;

	/* Set global instance first since it is needed for the window creation */
	globals(osh)->uma = ui;

	/* Create a dedicated window for shared use */
	ui->shared_window = uma_window_create(osh,
		0x0, UMA_WINDOW_4K,
		UMA_WINDOW_FLAG_MOVEABLE |
		UMA_WINDOW_FLAG_WORD_SIZE_16 |
		UMA_WINDOW_FLAG_SHARED_BAR,
		NULL, "uma_shared");
	if (ui->shared_window == NULL) {
		ASSERT(FALSE);
		return BCME_NOMEM;
	}

#if defined(BCM_UMA_FEATURE_SIMULATE)
	/* Allocate simulation buffer (8KB for split windows) */
	ui->sim_buffer = MALLOCZ(osh, UMA_WINDOW_4K * 2);
	if (ui->sim_buffer == NULL) {
		ASSERT(FALSE);
		return BCME_NOMEM;
	}

	/*
	 * Create debug simulation windows (split 32/64-bit windows for pointer following tests)
	 * Layout:
	 *   0x000-0x3ff: uma_sim_8 (1KB, 8-bit word size)
	 *   0x400-0x7ff: uma_sim_16 (1KB, 16-bit word size)
	 *   0x800-0x9ff: uma_sim_32_1 (512B, 32-bit word size, first half)
	 *   0xa00-0xbff: uma_sim_32_2 (512B, 32-bit word size, second half)
	 *   0xc00-0xdff: uma_sim_64_1 (512B, 64-bit word size, first half)
	 *   0xe00-0xfff: uma_sim_64_2 (512B, 64-bit word size, second half)
	 *   0x000-0x3ff: uma_sim_readonly (1KB, readonly, overlaps uma_sim_8 for testing)
	 */
	ui->sim_window[0] =
		uma_window_create_memory(osh, uma_offset_va(ui->sim_buffer, 0), 1024,
		UMA_WINDOW_FLAG_MEMORY_BACKED | UMA_WINDOW_FLAG_WORD_SIZE_8, NULL, "uma_sim_8");
	ui->sim_window[1] =
		uma_window_create_memory(osh, uma_offset_va(ui->sim_buffer, 0x400), 1024,
		UMA_WINDOW_FLAG_MEMORY_BACKED | UMA_WINDOW_FLAG_WORD_SIZE_16, NULL, "uma_sim_16");
	ui->sim_window[2] =
		uma_window_create_memory(osh, uma_offset_va(ui->sim_buffer, 0x800), 512,
		UMA_WINDOW_FLAG_MEMORY_BACKED, NULL, "uma_sim_32_1");
	ui->sim_window[3] =
		uma_window_create_memory(osh, uma_offset_va(ui->sim_buffer, 0xa00), 512,
		UMA_WINDOW_FLAG_MEMORY_BACKED, NULL, "uma_sim_32_2");
	ui->sim_window[4] =
		uma_window_create_memory(osh, uma_offset_va(ui->sim_buffer, 0xc00), 512,
		UMA_WINDOW_FLAG_MEMORY_BACKED | UMA_WINDOW_FLAG_WORD_SIZE_64, NULL, "uma_sim_64_1");
	ui->sim_window[5] =
		uma_window_create_memory(osh, uma_offset_va(ui->sim_buffer, 0xe00), 512,
		UMA_WINDOW_FLAG_MEMORY_BACKED | UMA_WINDOW_FLAG_WORD_SIZE_64, NULL, "uma_sim_64_2");
	ui->sim_window[6] =
		uma_window_create_memory(osh, uma_offset_va(ui->sim_buffer, 0), 1024,
		UMA_WINDOW_FLAG_MEMORY_BACKED | UMA_WINDOW_FLAG_READONLY, NULL, "uma_sim_readonly");

	/*
	 * Setup test pointer chains for both in-window and cross-window following
	 * Works on both 64-bit NIC and 32-bit FD platforms
	 */
#if defined(__LP64__) || defined(_LP64)
	/* 64-bit platform: use uma_sim_64_1 and uma_sim_64_2 for cross-window test */
	if (ui->sim_window[4] != NULL && ui->sim_window[5] != NULL) {
		uintptr *va;
		uint i;

		/* Test 1: In-window pointer chain (stays within uma_sim_64_1) */
		va = (uintptr*)(uintptr)uma_window_get_va(ui->sim_window[4], 0x50);
		for (i = 0; i < 10; i++) {
			*va = (uintptr)uma_offset_va(va, sizeof(uintptr));
			va = (uintptr*)(uintptr)uma_offset_va(va, sizeof(uintptr));
		}
		*va = 0xDEADBEEFCAFEBABE;	/* Final value with bitfields */

		/* Test 2: Cross-window pointer chain (escapes uma_sim_64_1 into uma_sim_64_2) */
		va = (uintptr*)(uintptr)uma_window_get_va(ui->sim_window[4], 0x100);
		/* First 3 hops within uma_sim_64_1 (address range check) */
		for (i = 0; i < 3; i++) {
			*va = (uintptr)uma_offset_va(va, sizeof(uintptr));
			va = (uintptr*)(uintptr)uma_offset_va(va, sizeof(uintptr));
		}
		/* 4th hop escapes into uma_sim_64_2 */
		*va = (uintptr)uma_window_get_va(ui->sim_window[5], 0x10);
		va = (uintptr*)(uintptr)uma_window_get_va(ui->sim_window[5], 0x10);
		/* Continue chain within uma_sim_64_2 */
		for (i = 0; i < 5; i++) {
			*va = (uintptr)uma_offset_va(va, sizeof(uintptr));
			va = (uintptr*)(uintptr)uma_offset_va(va, sizeof(uintptr));
		}
		*va = 0x123456789ABCDEF0;	/* Different final value for cross-window test */
	}
#else /* 32-bit platform */
	/* 32-bit platform: use uma_sim_32_1 and uma_sim_32_2 for cross-window test */
	if (ui->sim_window[2] != NULL && ui->sim_window[3] != NULL) {
		uint32 *va;
		uint i;

		/* Test 1: In-window pointer chain (stays within uma_sim_32_1) */
		va = (uint32*)(uintptr)uma_window_get_va(ui->sim_window[2], 0x50);
		for (i = 0; i < 10; i++) {
			*va = (uint32)uma_offset_va(va, sizeof(uint32));
			va = (uint32*)(uintptr)uma_offset_va(va, sizeof(uint32));
		}
		*va = 0xDEADBEEF;	/* Final value with bitfields */

		/* Test 2: Cross-window pointer chain (escapes uma_sim_32_1 into uma_sim_32_2) */
		va = (uint32*)(uintptr)uma_window_get_va(ui->sim_window[2], 0x100);
		/* First 3 hops within uma_sim_32_1 (address range check) */
		for (i = 0; i < 3; i++) {
			*va = (uint32)uma_offset_va(va, sizeof(uint32));
			va = (uint32*)(uintptr)uma_offset_va(va, sizeof(uint32));
		}
		/* 4th hop escapes into uma_sim_32_2 */
		*va = (uint32)uma_window_get_va(ui->sim_window[3], 0x10);
		va = (uint32*)(uintptr)uma_window_get_va(ui->sim_window[3], 0x10);
		/* Continue chain within uma_sim_32_2 */
		for (i = 0; i < 5; i++) {
			*va = (uint32)uma_offset_va(va, sizeof(uint32));
			va = (uint32*)(uintptr)uma_offset_va(va, sizeof(uint32));
		}
		*va = 0x12345678;	/* Different final value for cross-window test */
	}
#endif /* __LP64__ || _LP64 */
#endif /* BCM_UMA_FEATURE_SIMULATE */

	/* Register status command handler */
	bcm_cmd_add_handler(osh, "uma", uma_cmd, ui);

	return BCME_OK;
}

/**
 * Deinitialize the UMA module.
 *
 * @param osh		Pointer to OS handle.
 */
void
BCMATTACHFN(uma_deinit)(osl_t *osh)
{
	uma_info_t *ui = uma_get_inst(osh);
	if (ui) {
		UMA_DEBUG(osh, "deinit\n");

		/* Destroy all windows */
		while (ui->windows != NULL) {
			uma_window_t *next = ui->windows->next;
			uma_window_destroy(ui->windows);
			ui->windows = next;
		}

#if defined(BCM_UMA_FEATURE_SIMULATE)
		/* Free simulation buffer allocated in uma_init */
		if (ui->sim_buffer != NULL) {
			MFREE(osh, ui->sim_buffer, UMA_WINDOW_4K * 2);
			ui->sim_buffer = NULL;
		}
#endif /* BCM_UMA_FEATURE_SIMULATE */

#if !defined(DONGLEBUILD)
		/* Make sure all mappings are destroyed */
		ASSERT(ui->mapping[UMA_MAPPING_FIXED] == NULL);
		ASSERT(ui->mapping[UMA_MAPPING_DYNAMIC] == NULL);
#endif /* !DONGLEBUILD */

		MFREE(osh, ui, sizeof(uma_info_t));
		globals(osh)->uma = NULL;
	}
}

#if defined(BCM_UMA_FEATURE_INTERCEPT)

/**
 * Configure read/write intercept function.
 *
 * @param window	Pointer to UMA window structure.
 * @param fn		Pointer to intercept function, @ref intercept_fn_t, or NULL to disable.
 * @param cbdata	Intercept function data.
 */
void
BCMATTACHFN(uma_window_set_intercept)(uma_window_t *window, intercept_fn_t fn, void *cbdata)
{
	ASSERT(UMA_WINDOW_VALID(window));

	window->intercept_fn	 = fn;
	window->intercept_cbdata = cbdata;
}

#endif /* BCM_UMA_FEATURE_INTERCEPT */

// #endregion
