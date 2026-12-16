/** \file bcm_pcie_bar.h
 *
 * PCIe BAR management.
 *
 * See https://confluence.broadcom.net/display/BCAWLAN/PCIe+BAR+management+services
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
 * $Id: bcm_pcie_bar.h 864762 2025-11-28 16:36:30Z $
 */

#ifndef _bcm_pcie_bar_h_
#define _bcm_pcie_bar_h_

#include <typedefs.h>
#include <siutils.h>
#include <bcm_btrace.h>

/**
 * BAR window identifiers as applicable to BAR0 in NIC and DHD builds:
 *
 * NEW IDENTIFIER    LEGACY IDENTIFIER        NOTES
 * ----------------  -----------------------  ---------------------------------------------------
 * PCIE_BAR_WINDOW0  PCI_BAR0_WIN
 * PCIE_BAR_WINDOW1  PCIE2_BAR0_WIN2
 * PCIE_BAR_WINDOW2                           Fixed mapping to 1st 4K Region in PCIE enum space
 * PCIE_BAR_WINDOW3                           Fixed mapping to CC core enum space
 * PCIE_BAR_WINDOW4  PCIE2_BAR0_CORE2_WIN
 * PCIE_BAR_WINDOW5  PCIE2_BAR0_CORE2_WIN2
 * PCIE_BAR_WINDOW6                           Fixed mapping to 2nd 4K Region in PCIE enum space
 * PCIE_BAR_WINDOW7                           Fixed mapping to OOBR core enum space
 * PCIE_BAR_WINDOW8                           Fixed mapping to 3rd 4K Region in PCIE enum space
 * PCIE_BAR_WINDOW9  PCIE_ENUM_BAR0_WIN_EXT0  Extended 28K BAR0 windows for PCIe rev >= 132
 *      ...
 * PCIE_BAR_WINDOW15 PCIE_ENUM_BAR0_WIN_EXT6
 * PCIE_BAR_WINDOW16                          Extended 192K BAR0 windows for PCIe rev >= 138
 *      ...
 * PCIE_BAR_WINDOW63
 */

#define PCIE_BAR_INVALID_ADDR		0xffffffff
#define PCIE_BAR_WINDOW_4K		0x1000
#define PCIE_BAR_PAGE_SIZE		PCIE_BAR_WINDOW_4K

/* BARs */
#define PCIE_BAR_COUNT			3
#define PCIE_BAR(index)			((pcie_bar_t)(index))
typedef uint8 pcie_bar_t;

/* BAR windows */
#define PCIE_BAR_WINDOW_COUNT		64
#define PCIE_BAR_WINDOW_CONFIG		0xfe	/* Use static config, @see get_window_config */
#define PCIE_BAR_WINDOW_ANY		0xff	/* Automatic selection */
#define PCIE_BAR_WINDOW(index)		((pcie_bar_window_t)(index))
typedef uint8 pcie_bar_window_t;

typedef struct bar_window_saved {
	pcie_bar_t		bar;
	pcie_bar_window_t	window;
	uint32			addr_pa;	/* Saved address, or 0 if no address saved */
} pcie_bar_window_saved_t;

typedef struct pcie_bar_info pcie_bar_info_t;

/**
 * Static PCIe BAR window configuration callback function prototype.
 *
 * Implement a callback function to return the window to use when PCIE_BAR_WINDOW_CONFIG is used
 * during PCIe BAR window mapping, and register it with @see pcie_bar_set_config_provider.
 *
 * @note PCIe BAR windows assigned through this mechanism should be excluded from automatic
 *       selection through PCIE_BAR_WINDOW_ANY, @see pcie_bar_set_selectable.
 *
 * @param osh		Pointer to OS handle.
 * @param si		Pointer to SI handle.
 * @param bar		BAR index, @see pcie_bar_t.
 * @param id		Window id for which to retrieve configuration data.
 * @param window_count	Requested BAR window count.
 * @param window	Pointer to BAR window index, @see pcie_bar_window_t.
 */

typedef void (*pcie_bar_config_fn_t)(osl_t *osh, si_t *sih, pcie_bar_t bar,
	const char *id, uint window_count, pcie_bar_window_t *window);

/* Indirect interface definition */
typedef struct pcie_bar_indirect_intf {
	void   (*set_bus_handle)(osl_t *osh, si_t *sih);
	void*  (*window_map_fixed)(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window,
			uint window_count, uint32 addr_pa, pcie_bar_window_t *assigned,
			const char *id);
	void*  (*window_map_dynamic)(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window,
			uint window_count, uint32 addr_pa, pcie_bar_window_t *assigned,
			const char *id);
	void*  (*window_switch)(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window,
			uint32 addr_pa, pcie_bar_window_saved_t *saved);
	uint32 (*window_save)(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window,
			pcie_bar_window_saved_t *saved);
	void   (*window_restore)(osl_t *osh, pcie_bar_window_saved_t *saved);
	uint32 (*window_get)(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window);
	void*  (*window_set)(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window, uint32 addr_pa);
} pcie_bar_indirect_intf_t;

/* Initialization */
pcie_bar_info_t* pcie_bar_get_inst(osl_t *osh);
int    pcie_bar_init(osl_t *osh);
void   pcie_bar_deinit(osl_t *osh);
int    pcie_bar_register(osl_t *osh, pcie_bar_t bar, void *vaddr, uint64 addr_pa,
		uint size, uint window_count, uint window_size);
void   pcie_bar_set_selectable(osl_t *osh, pcie_bar_t bar,
		pcie_bar_window_t start, pcie_bar_window_t end, bool selectable);
void   pcie_bar_set_config_provider(osl_t *osh, pcie_bar_t bar, pcie_bar_config_fn_t fn);
void   pcie_bar_set_bus_handle(osl_t *osh, si_t *sih);
si_t*  pcie_bar_get_bus_handle(osl_t *osh);

/* Accessors */
bool   pcie_bar_is_available(osl_t *osh, pcie_bar_t bar);
void*  pcie_bar_get_vaddr(osl_t *osh, pcie_bar_t bar);
uint64 pcie_bar_get_paddr(osl_t *osh, pcie_bar_t bar);
uint   pcie_bar_get_size(osl_t *osh, pcie_bar_t bar);
bool   pcie_bar_can_access(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window, void *addr_va,
		uint size);

/* Methods */
void*  pcie_bar_window_map_fixed(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window,
		uint window_count, uint32 addr_pa, pcie_bar_window_t *assigned, const char *id);
void*  pcie_bar_window_map_dynamic(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window,
		uint window_count, uint32 addr_pa, pcie_bar_window_t *assigned, const char *id);
void*  pcie_bar_window_map(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window,
		uint window_count, uint32 addr_pa, bool dynamic, pcie_bar_window_t *assigned,
		const char *id);
void   pcie_bar_window_unmap(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window);
void*  pcie_bar_window_switch(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window, uint32 addr_pa,
		pcie_bar_window_saved_t *saved);
uint32 pcie_bar_window_save(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window,
		pcie_bar_window_saved_t *saved);
void   pcie_bar_window_restore(osl_t *osh, pcie_bar_window_saved_t *saved);
uint32 pcie_bar_window_get_offset(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window);
uint32 pcie_bar_window_get_size(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window);
uint32 pcie_bar_window_get_page_count(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window);
void*  pcie_bar_window_translate_to_va(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window,
		uint32 offset);
#ifdef DONGLEBUILD
#define pcie_bar_window_get(a, b, c) 0
#define pcie_bar_window_set(a, b, c, d)	do {BCM_REFERENCE(d);} while (0)
#else
uint32 pcie_bar_window_get(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window);
void*  pcie_bar_window_set(osl_t *osh, pcie_bar_t bar, pcie_bar_window_t window, uint32 addr_pa);
#endif
/**
 * Get the start of the current core physical address space.
 *
 * @param sih		SI handle.
 * @param spidx		Core slave port index.
 * @param baidx		Core base address index.
 * @param offset	Optional offset to add, in bytes.
 * @return		Current core physical address space.
 */
#define pcie_bar_get_current_core_pa(sih, spidx, baidx, offset)					\
	({ uint32 _addr = si_addrspace((sih), (spidx), (baidx)); _addr ? _addr + (offset) : 0; })

/**
 * Get the start of the specified core physical address space.
 *
 * @param sih		SI handle.
 * @param coreid	Core ID.
 * @param coreunit	Core instance number.
 * @param spidx		Core slave port index.
 * @param baidx		Core base address index.
 * @param offset	Optional offset to add, in bytes.
 * @return		Specified core physical address space.
 */
#define pcie_bar_get_core_pa(sih, coreid, coreunit, spidx, baidx, offset)			\
	(si_addrspace_ex((sih), (coreid), (coreunit), (spidx), (baidx), (offset)))

/* Indirect interface */
#define pcie_bar_set_bus_handle_indirect(osh, sih)						\
		({ pcie_bar_indirect_intf_t *_if = osl_get_pcie_bar_indirect_intf(osh);		\
		_if->set_bus_handle((osh), (sih)); })
#define pcie_bar_window_map_fixed_indirect(osh, bar, window, window_count, addr_pa, assigned,	\
		id)										\
		({ pcie_bar_indirect_intf_t *_if = osl_get_pcie_bar_indirect_intf(osh);		\
		_if->window_map_fixed((osh), (bar), (window), (window_count), (addr_pa),	\
		(assigned), (id)); })
#define pcie_bar_window_map_dynamic_indirect(osh, bar, window, window_count, addr_pa, assigned,	\
		id)										\
		({ pcie_bar_indirect_intf_t *_if = osl_get_pcie_bar_indirect_intf(osh);		\
		_if->window_map_dynamic((osh), (bar), (window), (window_count), (addr_pa),	\
		(assigned), (id)); })
#define pcie_bar_window_switch_indirect(osh, bar, window, addr_pa, saved)			\
		({ pcie_bar_indirect_intf_t *_if = osl_get_pcie_bar_indirect_intf(osh);		\
		_if->window_switch((osh), (bar), (window), (addr_pa), (saved)); })
#define pcie_bar_window_save_indirect(osh, bar, window, saved)					\
		({ pcie_bar_indirect_intf_t *_if = osl_get_pcie_bar_indirect_intf(osh);		\
		_if->window_save((osh), (bar), (window), (saved)); })
#define pcie_bar_window_restore_indirect(osh, saved)						\
		({ pcie_bar_indirect_intf_t *_if = osl_get_pcie_bar_indirect_intf(osh);		\
		_if->window_restore((osh), (saved)); })
#define pcie_bar_window_get_indirect(osh, bar, window)						\
		({ pcie_bar_indirect_intf_t *_if = osl_get_pcie_bar_indirect_intf(osh);		\
		_if->window_get((osh), (bar), (window)); })
#define pcie_bar_window_set_indirect(osh, bar, window, addr_pa)					\
		({ pcie_bar_indirect_intf_t *_if = osl_get_pcie_bar_indirect_intf(osh);		\
		_if->window_set((osh), (bar), (window), (addr_pa)); })

#endif /* _bcm_pcie_bar_h_ */
