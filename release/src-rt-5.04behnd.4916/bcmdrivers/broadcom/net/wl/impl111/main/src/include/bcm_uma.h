/** \file bcm_uma.h
 *
 * Unified Memory Access (UMA) public API.
 *
 * This is the main public header for UMA services. Clients should include this header to
 * access all UMA functionality.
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
 * $Id: bcm_uma.h$
 */

#ifndef _bcm_uma_h_
#define _bcm_uma_h_

#include <typedefs.h>
#include <siutils.h>
#include <bcm_pcie_bar.h>
#include <bcm_btrace.h>
#include <osl_ext.h>

/* Forward declarations */
struct osl_info;
typedef struct osl_info osl_t;

/**
 * Memory access
 */
#define UMA_READ8_MEM(addr)		(*(volatile uint8*)(addr))
#define UMA_READ16_MEM(addr)		(*(volatile uint16*)(addr))
#define UMA_READ32_MEM(addr)		(*(volatile uint32*)(addr))
#define UMA_READ64_MEM(addr)		(*(volatile uint64*)(addr))
#define UMA_WRITE8_MEM(addr, val)	(*(volatile uint8*)(addr)  = (val))
#define UMA_WRITE16_MEM(addr, val)	(*(volatile uint16*)(addr) = (val))
#define UMA_WRITE32_MEM(addr, val)	(*(volatile uint32*)(addr) = (val))
#define UMA_WRITE64_MEM(addr, val)	(*(volatile uint64*)(addr) = (val))

/**
 * MMIO register access
 */
#if defined(DONGLEBUILD)
#define UMA_READ8(addr)			UMA_READ8_MEM(addr)
#define UMA_READ16(addr)		UMA_READ16_MEM(addr)
#define UMA_READ32(addr)		UMA_READ32_MEM(addr)
#define UMA_READ64(addr)		UMA_READ64_MEM(addr)
#define UMA_WRITE8(addr, val)		UMA_WRITE8_MEM(addr, val)
#define UMA_WRITE16(addr, val)		UMA_WRITE16_MEM(addr, val)
#define UMA_WRITE32(addr, val)		UMA_WRITE32_MEM(addr, val)
#define UMA_WRITE64(addr, val)		UMA_WRITE64_MEM(addr, val)
#elif !defined(DONGLEBUILD) && (defined(__LP64__) || defined(_LP64))
#define UMA_READ8(addr)			readb(addr)
#define UMA_READ16(addr)		readw(addr)
#define UMA_READ32(addr)		readl(addr)
#define UMA_READ64(addr)		readq(addr)
#define UMA_WRITE8(addr, val)		writeb(val, addr)
#define UMA_WRITE16(addr, val)		writew(val, addr)
#define UMA_WRITE32(addr, val)		writel(val, addr)
#define UMA_WRITE64(addr, val)		writeq(val, addr)
#elif !defined(DONGLEBUILD) && (!defined(__LP64__) && !defined(_LP64))
#define UMA_READ8(addr)			readb(addr)
#define UMA_READ16(addr)		readw(addr)
#define UMA_READ32(addr)		readl(addr)
#define UMA_READ64(addr)		(0)
#define UMA_WRITE8(addr, val)		writeb(val, addr)
#define UMA_WRITE16(addr, val)		writew(val, addr)
#define UMA_WRITE32(addr, val)		writel(val, addr)
#define UMA_WRITE64(addr, val)		ASSERT(0)
#endif /* DONGLEBUILD */

#define UMA_WINDOW_4K			0x1000
#define UMA_PAGE_SIZE			0x1000

typedef struct uma_info uma_info_t;
typedef struct uma_mapping uma_mapping_t;
typedef struct uma_window uma_window_t;

/**
 * Platform-aware address types
 */
#if defined(DONGLEBUILD)
typedef uint32		uma_pa_t;	/* Physical address (32-bit on FD) */
#else /* DONGLEBUILD */
typedef uintptr		uma_pa_t;	/* Physical address (platform word size on NIC) */
#endif /* DONGLEBUILD */
typedef volatile void*	uma_va_t;	/* Virtual address (pointer on all platforms) */

/**
 * Window flags
 */
typedef enum {
	UMA_WINDOW_FLAG_NONE		= 0x00,		/* No flags */
	UMA_WINDOW_FLAG_MOVEABLE	= 0x01,		/* Window can be moved */
	UMA_WINDOW_FLAG_AUTOMATIC_BAR	= 0x02,		/* Use a single PCIe BAR window */
	UMA_WINDOW_FLAG_SHARED_BAR	= 0x04,		/* Use the shared PCIe BAR window */
	UMA_WINDOW_FLAG_READONLY	= 0x08,		/* Block write accesses */
	UMA_WINDOW_FLAG_TRACE_DEBUG	= 0x10,		/* Enable debug trace for window */
	UMA_WINDOW_FLAG_TRACE_RW	= 0x20,		/* Enable read/write trace for window */
	UMA_WINDOW_FLAG_BTRACE		= 0x40,		/* Enable btrace for window */
	UMA_WINDOW_FLAG_WORD_SIZE_64	= 0x80,		/* Window word size is 64-bit (8 bytes) */
	UMA_WINDOW_FLAG_WORD_SIZE_16	= 0x100,	/* Window word size is 16-bit (2 bytes) */
	UMA_WINDOW_FLAG_WORD_SIZE_8	= 0x200,	/* Window word size is 8-bit (1 byte) */
	UMA_WINDOW_FLAG_MEMORY_BACKED	= 0x400		/* Window points to memory, not registers */
} uma_window_flag_t;

/**
 * Address types.
 */
typedef enum {
	UMA_ADDR_TYPE_NONE		= 0,		/* No address type */
	UMA_ADDR_TYPE_VA,				/* Virtual address */
	UMA_ADDR_TYPE_PA,				/* Physical address */
	UMA_ADDR_TYPE_WA,				/* Window address */
} uma_addr_type_t;

/**
 * Operation types.
 */
typedef enum {
	UMA_OP_READ			= 0,
	UMA_OP_WRITE
} uma_operation_t;

/**
 * Interceptorstages.
 */
typedef enum {
	UMA_STAGE_PRE_READ		= 0x1,		/* About to read */
	UMA_STAGE_POST_READ		= 0x2,		/* Just after read */
	UMA_STAGE_PRE_WRITE		= 0x4,		/* About to write */
	UMA_STAGE_POST_WRITE		= 0x8,		/* Just after write */
} uma_stage_t;

/**
 * Register read/write intercept function.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address.
 * @param value		Pointer to value storage.
 * @param size		Size of value in bytes.
 * @param stage		Operation stage. See @ref uma_stage_t.
 * @param cbdata	Intercept function data as specified to @ref uma_window_set_intercept.
 * @return		TRUE to proceed with the regular operation, FALSE to skip.
 */
typedef bool (*intercept_fn_t)(uma_window_t *window, uma_pa_t addr_pa, void *value, uint size,
	uma_stage_t stage, void *cbdata);

/**
 * Access error type (defined before mapping ops to allow use in validate_access).
 */
typedef enum {
	UMA_ACCESS_OK			= 0,	/* Access check succeeded */
	UMA_ACCESS_FAIL_ALIGN_WINDOW,		/* Window word size alignment error */
	UMA_ACCESS_FAIL_ALIGN_ACCESS,		/* Access size alignment error */
	UMA_ACCESS_FAIL_RANGE,			/* Window range error */
	UMA_ACCESS_FAIL_PAGE,			/* Page boundary error */
	UMA_ACCESS_FAIL_CONTEXT,		/* Access context error */
	UMA_ACCESS_FAIL_OPERATION,		/* Invalid operation error */
	UMA_ACCESS_FAIL_MAPPING,		/* Window has no mapping */
	UMA_ACCESS_FAIL_BAR_CONFIG,		/* PCIe BAR window config is wrong */
	UMA_ACCESS_FAIL_SIZE_ZERO,		/* Size is zero */
	UMA_ACCESS_FAIL_ADDRESS_NULL,		/* Address is NULL */
	UMA_ACCESS_FAIL_ADDRESS_LOW,		/* Address is too low */
	UMA_ACCESS_FAIL_ADDRESS_HIGH,		/* Address is too high */
	UMA_ACCESS_FAIL_ADDRESS_OVERFLOW,	/* Address overflow */
	UMA_ACCESS_FAIL_ADDRESS_INVALID		/* Address is invalid */
} uma_access_error_t;

/**
 * Mapping operations interface.
 *
 * This interface abstracts physical-to-virtual address translation and mapping management across
 * different bus types (PCIe, UBUS). All mapping-specific validation (initialization state,
 * ISR safety, page boundaries, range coverage) is handled through this interface.
 *
 * Window layer delegates all mapping concerns to prepare_access() which ensures:
 * - Mapping is initialized (via is_initialized check)
 * - ISR safety (moveable windows and unstable mappings rejected in ISR context)
 * - Range coverage (via can_access check, implicit page boundary validation)
 * - Virtual address translation (via pa_to_va or automatic remapping)
 *
 * @note FD builds use compile-time optimization and bypass this interface entirely.
 */
typedef struct uma_mapping_ops {
	uma_va_t (*pa_to_va)(uma_mapping_t *mapping, uma_pa_t addr_pa);
	uma_pa_t (*va_to_pa)(uma_mapping_t *mapping, uma_va_t addr_va);
	uma_va_t (*map)(uma_info_t *ui, uma_mapping_t *mapping, uma_pa_t addr_pa,
		uint size, uma_window_flag_t flags);
	void (*unmap)(uma_info_t *ui, uma_mapping_t *mapping);
	bool (*is_initialized)(uma_mapping_t *mapping);
	uma_access_error_t (*validate_access)(uma_info_t *ui, uma_mapping_t *mapping,
		uma_pa_t addr_pa, uint size, uma_window_flag_t flags);
	bool (*can_access)(uma_mapping_t *mapping, uma_pa_t addr_pa, uint size);
	uma_va_t (*prepare_access)(uma_info_t *ui, uma_mapping_t *mapping,
		uma_pa_t addr_pa, uint size, uma_window_flag_t flags);
	uint (*get_size)(uma_mapping_t *mapping);
	uint (*reference)(uma_mapping_t *mapping);
	uint (*unreference)(uma_mapping_t *mapping);
	uint (*get_references)(uma_mapping_t *mapping);
} uma_mapping_ops_t;

/**
 * Mapping structure
 */
struct uma_mapping {
	uma_pa_t		addr_pa;	/* Mapped region physical address */
	uma_va_t		addr_va;	/* Mapped region virtual address */
	pcie_bar_window_t	pcie_window;	/* Assigned PCIe BAR window */
	uint			page_count;	/* Mapped region page count (4K pages) */
	uint8			refcount;	/* Reference counter */
	bool			moveable;	/* Moveable mapping */
	bool			external;	/* External mapping */
	uma_mapping_t		*next;		/* Linked list of all mappings */
	const uma_mapping_ops_t	*ops;		/* Mapping operations interface */
};

/**
 * UMA window structure (defined here so macros can access directly)
 */
struct uma_window {
	uma_info_t		*uma_info;	/* Backpointer to UMA info */
	uma_pa_t		addr_pa;	/* Physical base addr */
	uint			size;		/* Window size in bytes */
	uma_window_flag_t	flags;		/* Window flags, @ref uma_window_flag_t */
	uint8			word_size;	/* Word size in bytes (2 or 4) */
	const char		*id;		/* Window identifier */
	const char		*struct_type;	/* Window target memory type information */
	uma_window_t		*next;		/* Linked list of all windows */
	uma_mapping_t		*mapping;	/* Mapping */
#if !defined(DONGLEBUILD)
	pcie_bar_window_t	pcie_window;	/* Requested PCIe BAR window */
#endif /* !DONGLEBUILD */

#if defined(BCM_UMA_FEATURE_INTERCEPT)
	intercept_fn_t		intercept_fn;		/* Intercept function pointer, or NULL */
	void			*intercept_cbdata;	/* Intercept function callback data */
#endif /* BCM_UMA_FEATURE_INTERCEPT */

#if defined(BCM_UMA_STATS)
	struct {
		uint32		read_count;		/* Read operation count */
		uint32		write_count;		/* Write operation count */
		uint32		move_count;		/* Window move count */
		uint32		map_count;		/* Mapping changed count */
		uint32		suppress_count;		/* Remap Suppressed count */
		uint32		sharing_count;		/* Mapping shared count */
		uma_pa_t	addr_pa_min;		/* Lowest accessed physical address */
		uma_pa_t	addr_pa_max;		/* Highest accessed physical address */
		uma_pa_t	addr_pa_last;		/* Last accessed physical address */
	} s;
#endif /* BCM_UMA_STATS */
};

/**
 * Register set for @ref uma_dump_registers
 */
typedef struct uma_register_set {
	const char *name;		/* Register name, NULL for last entry */
	union {
		uma_va_t va;		/* Virtual address (UMA_ADDR_TYPE_VA) */
		uma_pa_t pa;		/* Physical address (UMA_ADDR_TYPE_PA) */
		uint32 wa;		/* Window address/offset (UMA_ADDR_TYPE_WA,
					 * also for named addressing with OFFSETOF)
					 */
	} addr;
} uma_register_set_t;

/* Address and window validation functions */
uma_access_error_t uma_validate_address_range(osl_t *osh, volatile void *addr_va, uint size);
uma_access_error_t uma_window_validate_access(uma_window_t *window, uint32 addr_wa, uint32 size,
	uint word_size, uma_operation_t op);
const char* uma_access_error_to_string(uma_access_error_t error);

/**
 * Module lifecycle
 */
uma_info_t*	uma_get_inst(osl_t *osh);
si_t*		uma_get_sih(osl_t *osh);
int		uma_init(osl_t *osh, si_t *sih);
void		uma_deinit(osl_t *osh);

/**
 * Window management and utility functions
 */
uma_window_t*	uma_window_clone_internal(uma_window_t *window, uint offset, uint size,
	/* */		const char *struct_type, const char *id);
uma_window_t*	uma_window_create_internal(osl_t *osh, uintptr addr, uint size,
	/* */		pcie_bar_window_t pcie_window, uma_window_flag_t flags,
	/* */		const char *struct_type, const char *id);

/**
 * Create a UMA window that points directly to memory.
 *
 * This creates a memory-backed window that provides UMA-style access to regular memory structures,
 * enabling unified introspection of both hardware registers and software data structures.
 *
 * The word size is automatically forced to 1 byte (8-bit) unless explicitly overridden by flags
 * to allow access to individual bytes within software structures.
 *
 * @note Requires BCM_UMA_FEATURE_MEMORY_BACKED to be defined. Returns NULL if not available.
 *
 * @param osh		Pointer to OS handle.
 * @param mem		Pointer to memory region.
 * @param size		Size of memory region in bytes.
 * @param flags		Window flags, @ref uma_window_flag_t.
 * @param struct_type	Structure type for type checking, or NULL to disable.
 * @param id		Window identifier string.
 * @return		Pointer to UMA window structure, or NULL on failure.
 */
#define uma_window_create_memory(osh, mem, size, flags, struct_type, id) \
	uma_window_create_internal((osh), (uintptr)(mem), (size), PCIE_BAR_WINDOW_ANY, \
		(flags) | UMA_WINDOW_FLAG_MEMORY_BACKED, #struct_type, (id))

uma_window_t*	uma_window_find_by_id(osl_t *osh, const char *id);
osl_t*		uma_window_get_osh(uma_window_t *window);
si_t*		uma_get_sih(osl_t *osh);
void		uma_window_set_flag(uma_window_t *window, uint32 flags, uint32 value);
void		uma_window_set_flag_all(osl_t *osh, uint32 flags, uint32 value);
void		uma_window_destroy(uma_window_t *window);
void		uma_window_set_intercept(uma_window_t *window, intercept_fn_t fn, void *cbdata);
void		uma_window_set_internal(uma_window_t *window, uma_pa_t addr_pa,
	/* */		btrace_id_t caller_id);

/**
 * Shared window access
 */
uma_window_t*	uma_get_shared_window(osl_t *osh);
uma_window_t*	uma_get_shared_window_at(osl_t *osh, uma_pa_t addr_pa);

/**
 * Internal functions for type-safe macro wrappers
 */
bool		uma_window_check_type_internal(uma_window_t *window, const char *struct_type);
bool		uma_window_assert_type_internal(uma_window_t *window, const char *struct_type,
	/* */		const char *id);

/**
 * Register dump callback function for printing each register entry.
 *
 * @note  We are always providing 32-bit values to the print function, which should handle
 * correct display based on window->word_size.
 *
 * @param window	Pointer to UMA window structure.
 * @param index		Index of the register in the set, 0 for the first, -1 for the last entry.
 * @param addr_va	Virtual address of the register.
 * @param addr_pa	Physical address of the register.
 * @param addr_wa	Window address of the register.
 * @param name		Name of the register.
 * @param value		Value of the register.
 * @param buf		Pointer to output buffer, or NULL to print directly to console.
 */
typedef void (*uma_dump_register_fn_t)(uma_window_t *window, uint index,
	uma_va_t addr_va, uma_pa_t addr_pa, uint32 addr_wa, const char *name,
	uint32 value, struct bcmstrbuf *buf);

/**
 * Generic callback function type for uma_spinwait32_generic.
 *
 * @param window		UMA window pointer for register access
 * @param cbdata		Opaque user data
 * @return			TRUE if exit condition is met, FALSE to continue polling
 */
typedef bool (*uma_spinwait32_generic_callback_fn_t)(uma_window_t *window, void *cbdata);

typedef struct {
	uint32	mask;			/* Mask to apply to the read value */
	uint32	compare_value;		/* Value to compare against */
	uint32	last_value;		/* Stores the last value read by the callback */
} uma_spinwait32_compare_common_t;

/**
 * Data structure for single-register comparison callbacks for physical addressing (PA)
 */
typedef struct {
	uma_pa_t addr_pa;		/* Physical address of the register */
	uma_spinwait32_compare_common_t common; /* Common comparison data */
} uma_spinwait32_compare_data_pa_t;

/**
 * Generic callback functions for single-register comparison checks
 */
bool uma_spinwait32_generic(uma_window_t *window, uma_spinwait32_generic_callback_fn_t callback,
	void *cbdata, time_us_t timeout);
bool uma_spinwait32_callback_generic_eq_pa(uma_window_t *window, void *cbdata);
bool uma_spinwait32_callback_generic_ne_pa(uma_window_t *window, void *cbdata);

/**
 * Check if a UMA window references the specified structure type.
 *
 * @note Type checking is disabled in release builds or when the window was created with
 * struct_type == NULL.
 *
 * @param window	Pointer to UMA window structure.
 * @param struct_type	Structure type for type checking.
 * @return		TRUE if types match or window has no type, FALSE otherwise.
 */
#define uma_window_check_type(_window, struct_type) \
	uma_window_check_type_internal((_window), #struct_type)

/**
 * Assert that a UMA window references the specified structure type.
 *
 * This function will report an error and ASSERT in debug builds if struct_type does not match the
 * window's struct type (unless the window was created with struct_type == NULL).
 *
 * @note Type checking is disabled in release builds or when the window was created with
 * struct_type == NULL.
 *
 * @param window	Pointer to UMA window structure.
 * @param struct_type	Structure type for type checking.
 * @param id		Caller id.
 * @return		TRUE if types match or window has no type, FALSE if mismatch.
 */
#define uma_window_assert_type(_window, struct_type, id) \
	uma_window_assert_type_internal((_window), #struct_type, (id))

/**
 * Check if a UMA window has a valid mapping for virtual address operations.
 *
 * This function verifies that a window has a mapping structure with a valid virtual address
 * pointer, which is required for all virtual address operations.
 *
 * Memory-backed windows always have a valid mapping (addr_pa holds the memory pointer).
 * Register-backed windows: NIC requires mapping, FD always has VA=PA.
 *
 * @param window	Pointer to UMA window structure.
 * @return		TRUE if window has valid mapping for VA operations, FALSE otherwise.
 */
#if !defined(DONGLEBUILD)
#define uma_window_has_mapping(window) \
	((window)->mapping != NULL && (window)->mapping->addr_va != NULL)
#else /* !DONGLEBUILD */
#define uma_window_has_mapping(window) \
	(TRUE)
#endif /* !DONGLEBUILD */

/**
 * Get the size of a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 * @return		Size of the window in bytes.
 */
#define uma_window_get_size(window) \
	((window)->size)

/**
 * Get the word size of a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 * @return		Register word size of the window in bytes.
 */
#define uma_window_get_word_size(window) \
	((window)->word_size)

/**
 * Get the virtual address of a UMA window for use with UMA accessors.
 *
 * Windows configured for automatic PCIe BAR mapping or that use the shared BAR mapping are not
 * fully backed by the correct PCIe BAR windows at all times. The underlying physical address space
 * is mapped on demand when using UMA accessors. When using legacy R_REG/W_REG accessors, the
 * virtual address must be checked for safety using @ref uma_window_can_use_legacy to ensure the
 * window mode is compatible with legacy access.
 *
 * @warning The virtual address pointer returned by this function should only be used with UMA
 * read/write functions.
 *
 * @param window	Pointer to UMA window structure.
 * @param offset	Offset from the base address.
 * @return		Virtual address, or NULL if offset is out of bounds or no mapping
 *	is available.
 */
#define uma_window_get_va(window, offset) \
	(((offset) >= (window)->size || !uma_window_has_mapping(window)) ? NULL : \
	 uma_window_pa_to_va_internal(window, (window)->addr_pa + (offset)))

/**
 * Get the virtual address of a UMA window for use with legacy R_REG/W_REG functions.
 *
 * Windows configured for automatic PCIe BAR mapping or that use the shared BAR mapping are not
 * fully backed by the correct PCIe BAR windows at all times. The underlying physical address space
 * is mapped on demand when using UMA accessors. When using legacy R_REG/W_REG accessors, the
 * virtual address must be checked for safety using @ref uma_window_can_use_legacy to ensure the
 * window mode is compatible with legacy access.
 *
 * @warning The virtual address pointer returned by this function is suitable for use with
 * both UMA and legacy R_REG/W_REG accessors, but this function will return NULL if the window mode
 * is not compatible with legacy access.
 *
 * @param window	Pointer to UMA window structure.
 * @param offset	Offset from the base address.
 * @return		Virtual address, or NULL if no virtual address is available, no mapping
 *			is available, or the window mode is not compatible with legacy
 *			R_REG/W_REG access.
 */
#define uma_window_get_va_for_legacy(window, offset) \
	(uma_window_can_use_legacy(window) ? uma_window_get_va((window), (offset)) : NULL)

/**
 * Get the virtual address of a UMA window using type-checked named addressing.
 *
 * @warning This function will return NULL if the window's type does not match struct_type.
 * Use @ref uma_window_check_type to validate before calling.
 *
 * @param window	Pointer to UMA window structure.
 * @param struct_type	Structure type for field offset calculation.
 * @param field_name	Field name within the structure.
 * @return		Virtual address of the specified field, or NULL if type mismatch.
 */
#define uma_window_get_va_na(window, struct_type, field_name) \
	(uma_window_check_type((window), #struct_type) ? \
		uma_window_get_va((window), OFFSETOF(struct_type, field_name)) : NULL)

/**
 * Get the virtual address of a UMA window using type-checked named addressing for legacy access.
 *
 * Windows configured for automatic PCIe BAR mapping or that use the shared BAR mapping are not
 * fully backed by the correct PCIe BAR windows at all times. The underlying physical address space
 * is mapped on demand when using UMA accessors. When using legacy R_REG/W_REG accessors, the
 * virtual address must be checked for safety using @ref uma_window_can_use_legacy to ensure the
 * window mode is compatible with legacy access.
 *
 * @warning The virtual address pointer returned by this function is suitable for use with
 * both UMA and legacy R_REG/W_REG accessors, but this function will return NULL if the window mode
 * is not compatible with legacy access.
 *
 * @warning This function will return NULL if the window's type does not match struct_type.
 * Use @ref uma_window_check_type to validate before calling.
 *
 * @param window	Pointer to UMA window structure.
 * @param struct_type	Structure type for field offset calculation.
 * @param field_name	Field name within the structure.
 * @return		Virtual address of the specified field, or NULL if type mismatch.
 */
#define uma_window_get_va_na_for_legacy(window, struct_type, field_name) \
	(uma_window_check_type((window), #struct_type) ? \
		uma_window_get_va_for_legacy((window), OFFSETOF(struct_type, field_name)) : NULL)

/**
 * Get the physical address of a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 * @param offset	Offset from the base address.
 * @return		Physical address.
 */
#define uma_window_get_pa(window, offset) \
	(uma_offset_pa((window)->addr_pa, (offset)))

/**
 * Create a UMA window for accessing a specific memory range.
 *
 * This function allocates a new uma_window_t structure and configures it. It is the caller's
 * responsibility to free the allocated memory using @ref uma_window_destroy.
 *
 * Windows configured for automatic PCIe BAR mapping are not fully backed by PCIe BAR windows at all
 * times. The underlying physical address space is mapped on demand when using UMA accessors. When
 * using legacy R_REG/W_REG accessors, the virtual address must be checked for safety to ensure the
 * window mode is compatible with legacy access.
 *
 * - Use @ref uma_window_get_va_for_legacy to get the virtual address of the window when
 * using the legacy R_REG/W_REG macros.
 * - Use @ref uma_window_get_va to get the virtual address of the window when using the
 * UMA read/write functions.
 *
 * @warning Window accesses using named addressing will ASSERT in debug builds if struct_type
 * does not match the window's type. Type checking is disabled in release builds or when the window
 * is created with struct_type == NULL.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Starting physical address.
 * @param size		Address range size in bytes.
 * @param flags		Window flags, @ref uma_window_flag_t.
 * @param struct_type	Structure type for type checking, or NULL to disable.
 * @param id		Unique window id.
 * @return		Pointer to new UMA window, or NULL if an error occurs.
 */
#define uma_window_create(osh, addr_pa, size, flags, struct_type, id) \
	uma_window_create_internal(osh, (uintptr)(addr_pa), size, PCIE_BAR_WINDOW_ANY,	\
		flags, #struct_type, id)

/**
 * Create a UMA window with additional configuration.
 *
 * @param osh		OS handle.
 * @param addr_pa	Physical address.
 * @param size		Window size.
 * @param pcie_window	PCIE window preference.
 * @param flags		Window flags.
 * @param struct_type	Structure type for type checking, or NULL to disable.
 * @param id		Window identifier string.
 * @return		Pointer to UMA window or NULL on failure.
 */
#define uma_window_create_ex(osh, addr_pa, size, pcie_window, flags, struct_type, id) \
	uma_window_create_internal(osh, (uintptr)(addr_pa), size, pcie_window, \
		flags, #struct_type, id)

/**
 * Create a UMA sub-window using virtual address.
 *
 * This function creates a child UMA window that maps to a specific offset within a parent window.
 * The child window inherits the parent's traits but provides and independent access window. In most
 * cases, the child will share the mapping with the parent window.
 *
 * @param window	Pointer to parent UMA window structure.
 * @param addr_va	Virtual address pointer, must be within parent window.
 * @param size		Sub-window size in bytes.
 * @param struct_type	Structure type for type checking, or NULL to disable.
 * @param id		Identifier string for the new window.
 * @return		Pointer to new UMA window or NULL on failure.
 */
#define uma_window_clone_va(window, addr_va, size, struct_type, id) \
	(uma_window_check_range_va(window, addr_va, size) ? \
		uma_window_clone_internal(window, uma_va_to_wa(window, addr_va), \
			size, #struct_type, id) : NULL)

/**
 * Create a UMA sub-window using physical address.
 *
 * This function creates a child UMA window that maps to a specific offset within a parent window.
 * The child window inherits the parent's traits but provides and independent access window. In most
 * cases, the child will share the mapping with the parent window.
 *
 * @param window	Pointer to parent UMA window structure.
 * @param addr_pa	Physical address pointer, must be within parent window.
 * @param size		Sub-window size in bytes.
 * @param struct_type	Structure type for type checking, or NULL to disable.
 * @param id		Identifier string for the new window.
 * @return		Pointer to new UMA window or NULL on failure.
 */
#define uma_window_clone_pa(window, addr_pa, size, struct_type, id) \
	uma_window_clone_internal((window), (_addr_pa) - (window)->addr_pa, \
		(size), #struct_type, (id))

/**
 * Create a UMA sub-window using window address offset from parent window.
 *
 * This function creates a child UMA window that maps to a specific offset within a parent window.
 * The child window inherits the parent's traits but provides and independent access window. In most
 * cases, the child will share the mapping with the parent window.
 *
 * @param window	Pointer to parent UMA window structure.
 * @param addr_wa	Window address pointer, must be within parent window.
 * @param size		Sub-window size in bytes.
 * @param struct_type	Structure type for type checking, or NULL to disable.
 * @param id		Identifier string for the new window.
 * @return		Pointer to new UMA window or NULL on failure.
 */
#define uma_window_clone_wa(window, addr_wa, size, struct_type, id) \
	uma_window_clone_internal((window), (addr_wa), (size), #struct_type, (id))

/**
 * Create a UMA sub-window using named addressing for field offset calculation.
 *
 * This function creates a child UMA window that maps to a specific offset within a parent window.
 * The child window inherits the parent's traits but provides and independent access window. In most
 * cases, the child will share the mapping with the parent window.
 *
 * @warning Window accesses using named addressing will ASSERT in debug builds if struct_type
 * does not match the window's type. Type checking is disabled in release builds or when the window
 * is created with struct_type == NULL.
 *
 * @param window		Pointer to parent UMA window structure.
 * @param parent_struct_type	Structure type of parent window.
 * @param reg_name		Field name within parent structure.
 * @param size			Sub-window size in bytes.
 * @param struct_type		Structure type for sub-window.
 * @param id			Identifier string for new window.
 * @return			Pointer to new UMA window or NULL on failure.
 */
#define uma_window_clone_na(window, parent_struct_type, reg_name, size, struct_type, id) \
	uma_window_clone_internal((window), OFFSETOF(parent_struct_type, reg_name), \
		(size), #struct_type, (id))

/**
 * Change UMA window physical address mapping.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	New physical address for window
 */
#define uma_window_set(window, addr_pa) \
	uma_window_set_internal((window), (addr_pa), 0)

/**
 * Window accessors
 */
uint16	uma_read16_internal(uma_window_t *window, uma_pa_t addr_pa, btrace_id_t caller_id);
uint32	uma_read32_internal(uma_window_t *window, uma_pa_t addr_pa, btrace_id_t caller_id);
uint64	uma_read64_internal(uma_window_t *window, uma_pa_t addr_pa, btrace_id_t caller_id);
void	uma_read_internal(uma_window_t *window, uma_pa_t addr_pa, void *value, uint size,
		uint word_size, btrace_id_t caller_id);
void	uma_write16_internal(uma_window_t *window, uma_pa_t addr_pa, uint16 value,
		btrace_id_t caller_id);
void	uma_write32_internal(uma_window_t *window, uma_pa_t addr_pa, uint32 value,
		btrace_id_t caller_id);
void	uma_write64_internal(uma_window_t *window, uma_pa_t addr_pa, uint64 value,
		btrace_id_t caller_id);
void	uma_write_internal(uma_window_t *window, uma_pa_t addr_pa, void *value, uint size,
		uint word_size, btrace_id_t caller_id);

/**
 * Shared window accessors
 */
uint16	uma_shared_read16_internal(osl_t *osh, uma_pa_t addr_pa, btrace_id_t caller_id);
uint32	uma_shared_read32_internal(osl_t *osh, uma_pa_t addr_pa, btrace_id_t caller_id);
uint64	uma_shared_read64_internal(osl_t *osh, uma_pa_t addr_pa, btrace_id_t caller_id);
void	uma_shared_read_internal(osl_t *osh, uma_pa_t addr_pa, void *value, uint size,
		btrace_id_t caller_id);
void	uma_shared_write16_internal(osl_t *osh, uma_pa_t addr_pa, uint16 value,
		btrace_id_t caller_id);
void	uma_shared_write32_internal(osl_t *osh, uma_pa_t addr_pa, uint32 value,
		btrace_id_t caller_id);
void	uma_shared_write64_internal(osl_t *osh, uma_pa_t addr_pa, uint64 value,
		btrace_id_t caller_id);
void	uma_shared_write_internal(osl_t *osh, uma_pa_t addr_pa, void *value, uint size,
		btrace_id_t caller_id);

/**
 * 16-bit read operation through the shared window, using physical addressing.
 *
 * Reads a 16-bit register value using the shared UMA window. The shared window is a 4K sized, 4K
 * aligned window for shared use across the system. The user is responsible for correctly
 * positioning the shared window before use.
 *
 * @warning The shared window is not thread-safe. Ensure exclusive access during use.
 * The shared window mapping may change between calls.
 *
 * @param osh		Pointer to OS handle
 * @param addr_pa	Physical address of the register
 * @return		16-bit register value
 *
 * @see uma_get_shared_window, uma_get_shared_window_at, uma_window_set @see uma_shared_read32
 */
#define uma_shared_read16(osh, addr_pa) \
	uma_shared_read16_internal((osh), (addr_pa), 0)

/**
 * 32-bit read operation through the shared window, using physical addressing.
 *
 * Reads a 32-bit register value using the shared UMA window. The shared window is a 4K sized, 4K
 * aligned window for shared use across the system. The user is responsible for correctly
 * positioning the shared window before use.
 *
 * @warning The shared window is not thread-safe. Ensure exclusive access during use.
 * The shared window mapping may change between calls.
 *
 * @param osh		Pointer to OS handle
 * @param addr_pa	Physical address of the register
 * @return		32-bit register value
 *
 * @see uma_get_shared_window, uma_get_shared_window_at, uma_window_set @see uma_shared_read16
 */
#define uma_shared_read32(osh, addr_pa) \
	uma_shared_read32_internal((osh), (addr_pa), 0)

/**
 * 64-bit read operation through the shared window, using physical addressing.
 *
 * Reads a 64-bit register value using the shared UMA window. The shared window is a 4K sized, 4K
 * aligned window for shared use across the system. The user is responsible for correctly
 * positioning the shared window before use.
 */
#define uma_shared_read64(osh, addr_pa) \
	uma_shared_read64_internal((osh), (addr_pa), 0)

/**
 * Variable-size read operation through the shared window, using physical addressing.
 *
 * Reads variable-size data using the shared UMA window. The shared window is a 4K sized, 4K aligned
 * window for shared use across the system. Unlike the register functions, this accepts a buffer and
 * size parameter for reading multiple bytes. The user is responsible for correctly positioning the
 * shared window before use.
 *
 * @warning The shared window is not thread-safe. Ensure exclusive access during use.
 * The shared window mapping may change between calls.
 *
 * @param osh		Pointer to OS handle
 * @param addr_pa	Physical address of the data
 * @param value		Pointer to buffer for storing read data
 * @param size		Size in bytes to read
 *
 * @see uma_get_shared_window, uma_get_shared_window_at, uma_window_set @see uma_shared_read16,
 * uma_shared_read32
 */
#define uma_shared_read(osh, addr_pa, value, size) \
	uma_shared_read_internal((osh), (addr_pa), (value), (size), 0)

/**
 * 16-bit write operation through the shared window, using physical addressing.
 *
 * Writes a 16-bit value to a register using the shared UMA window. The shared window is a 4K sized,
 * 4K aligned window for shared use across the system. The user is responsible for correctly
 * positioning the shared window before use.
 *
 * @warning The shared window is not thread-safe. Ensure exclusive access during use.
 * The shared window mapping may change between calls.
 *
 * @param osh		Pointer to OS handle
 * @param addr_pa	Physical address of the register
 * @param value		16-bit value to write to register
 *
 * @see uma_get_shared_window, uma_get_shared_window_at, uma_window_set @see uma_shared_write32
 */
#define uma_shared_write16(osh, addr_pa, value) \
	uma_shared_write16_internal((osh), (addr_pa), (value), 0)

/**
 * 32-bit write operation through the shared window, using physical addressing.
 *
 * Writes a 32-bit value to a register using the shared UMA window. The shared window is a 4K sized,
 * 4K aligned window for shared use across the system. The user is responsible for correctly
 * positioning the shared window before use.
 *
 * @warning The shared window is not thread-safe. Ensure exclusive access during use.
 * The shared window mapping may change between calls.
 *
 * @param osh		Pointer to OS handle
 * @param addr_pa	Physical address of the register
 * @param value		32-bit value to write to register
 *
 * @see uma_get_shared_window, uma_get_shared_window_at, uma_window_set @see uma_shared_write16
 */
#define uma_shared_write32(osh, addr_pa, value) \
	uma_shared_write32_internal((osh), (addr_pa), (value), 0)

/**
 * 64-bit write operation through the shared window, using physical addressing.
 *
 * Writes a 64-bit value to a register using the shared UMA window. The shared window is a 4K sized,
 * 4K aligned window for shared use across the system. The user is responsible for correctly
 * positioning the shared window before use.
 */
#define uma_shared_write64(osh, addr_pa, value) \
	uma_shared_write64_internal((osh), (addr_pa), (value), 0)

/**
 * Variable-size write operation through the shared window, using physical addressing.
 *
 * Writes variable-size data using the shared UMA window. The shared window is a 4K sized, 4K
 * aligned window for shared use across the system. Unlike the register functions, this accepts a
 * buffer and size parameter for writing multiple bytes. The user is responsible for correctly
 * positioning the shared window before use.
 *
 * @warning The shared window is not thread-safe. Ensure exclusive access during use.
 * The shared window mapping may change between calls.
 *
 * @param osh		Pointer to OS handle
 * @param addr_pa	Physical address of the data
 * @param value		Pointer to buffer containing data to write
 * @param size		Size in bytes to write
 *
 * @see uma_get_shared_window, uma_get_shared_window_at, uma_window_set @see uma_shared_write16,
 * uma_shared_write32
 */
#define uma_shared_write(osh, addr_pa, value, size) \
	uma_shared_write_internal((osh), (addr_pa), (value), (size), 0)

/**
 * Dump functions
 */
void uma_dump_window(uma_window_t *window, struct bcmstrbuf *buf);
void uma_dump_registers(uma_window_t *window, uma_addr_type_t mode,
	const uma_register_set_t *set, uma_dump_register_fn_t dump_register_fn,
	struct bcmstrbuf *buf);

/**
 * Command handler
 */
int uma_cmd(void *context, uint argc, char **argv, struct bcmstrbuf *buf);

/**
 * Register dump operation using virtual addressing.
 *
 * Convenience macro that dumps a set of registers using virtual addressing mode. Simplifies calls
 * to uma_dump_registers with predefined virtual addressing mode.
 *
 * @param window		Pointer to UMA window structure
 * @param set			Pointer to register set definition
 * @param dump_register_fn	Callback function for formatting output
 * @param buf			Pointer to output buffer, or NULL to print to console
 *
 * @see uma_dump_registers_pa, uma_dump_registers_wa @see uma_dump_registers
 */
#define uma_dump_registers_va(window, set, dump_register_fn, buf) \
	uma_dump_registers((window), UMA_ADDR_TYPE_VA, (set), (dump_register_fn), (buf))

/**
 * Register dump operation using physical addressing.
 *
 * Convenience macro that dumps a set of registers using physical addressing mode. Simplifies calls
 * to uma_dump_registers with predefined physical addressing mode.
 *
 * @param window		Pointer to UMA window structure
 * @param set			Pointer to register set definition
 * @param dump_register_fn	Callback function for formatting output
 * @param buf			Pointer to output buffer, or NULL to print to console
 *
 * @see uma_dump_registers_va, uma_dump_registers_wa @see uma_dump_registers
 */
#define uma_dump_registers_pa(window, set, dump_register_fn, buf) \
	uma_dump_registers((window), UMA_ADDR_TYPE_PA, (set), (dump_register_fn), (buf))

/**
 * Register dump operation using window addressing.
 *
 * Convenience macro that dumps a set of registers using window addressing mode. Simplifies calls to
 * uma_dump_registers with predefined window addressing mode.
 *
 * @param window		Pointer to UMA window structure
 * @param set			Pointer to register set definition
 * @param dump_register_fn	Callback function for formatting output
 * @param buf			Pointer to output buffer, or NULL to print to console
 *
 * @see uma_dump_registers_va, uma_dump_registers_pa @see uma_dump_registers
 */
#define uma_dump_registers_wa(window, set, dump_register_fn, buf) \
	uma_dump_registers((window), UMA_ADDR_TYPE_WA, (set), (dump_register_fn), (buf))

/**
 * Standard register print callback functions for use with @ref uma_dump_registers
 */
void uma_dump_register_headerless_table_format(uma_window_t *window, uint index,
	uma_va_t addr_va, uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value,
	struct bcmstrbuf *buf);
void uma_dump_register_table_format(uma_window_t *window, uint index, uma_va_t addr_va,
	uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value, struct bcmstrbuf *buf);
void uma_dump_register_values_only_format(uma_window_t *window, uint index, uma_va_t addr_va,
	uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value, struct bcmstrbuf *buf);
void uma_dump_register_condensed_format(uma_window_t *window, uint index, uma_va_t addr_va,
	uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value, struct bcmstrbuf *buf);
void uma_dump_register_headerless_full_table_format(uma_window_t *window, uint index,
	uma_va_t addr_va, uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value,
	struct bcmstrbuf *buf);
void uma_dump_register_full_table_format(uma_window_t *window, uint index, uma_va_t addr_va,
	uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value, struct bcmstrbuf *buf);

/* Range checking helpers */

/**
 * Check if a physical address range falls within a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address start.
 * @param size		Access size in bytes.
 * @return		TRUE if range is within window bounds, FALSE otherwise.
 */
#define uma_window_check_range_pa(window, _addr_pa, _size) \
	((_addr_pa) >= (window)->addr_pa && \
	 (_addr_pa) + (_size) <= (window)->addr_pa + (window)->size)

/**
 * Check if a virtual address range falls within a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_va	Virtual address start.
 * @param size		Access size in bytes.
 * @return		TRUE if range is within window bounds, FALSE otherwise.
 */
#if !defined(DONGLEBUILD)
#define uma_window_check_range_va(window, _addr_va, _size) \
	({ \
		uma_va_t _addr_va_start = uma_window_pa_to_va_internal(window, (window)->addr_pa); \
		(window)->mapping && (window)->mapping->addr_va && _addr_va_start && \
		(uintptr)(_addr_va) >= (uintptr)_addr_va_start && \
		(uintptr)(_addr_va) + (_size) <= (uintptr)uma_offset_va(_addr_va_start, \
			(window)->size); \
	})
#else /* !DONGLEBUILD */
#define uma_window_check_range_va(window, _addr_va, _size) \
	uma_window_check_range_pa((window), (uint32)(uintptr)(_addr_va), (_size))
#endif /* !DONGLEBUILD */

/**
 * Check if a window address range falls within a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_wa	Window address (offset) start.
 * @param size		Access size in bytes.
 * @return		TRUE if range is within window bounds, FALSE otherwise.
 */
#define uma_window_check_range_wa(window, addr_wa, size) \
	((addr_wa) + (size) <= (window)->size)

/**
 * Check if a physical address offset falls within a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address to check.
 * @return		TRUE if offset is within window bounds, FALSE otherwise.
 */
#define uma_window_check_addr_pa(window, _addr_pa) \
	((_addr_pa) >= (window)->addr_pa && \
	 (_addr_pa) < (window)->addr_pa + (window)->size)

/**
 * Check if a window address offset falls within a UMA window.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_wa	Window address offset to check.
 * @return		TRUE if offset is within window bounds, FALSE otherwise.
 */
#define uma_window_check_addr_wa(window, addr_wa) \
	((addr_wa) < (window)->size)

/**
 * Check if a virtual address is valid and within a UMA window.
 *
 * This function validates that a window has a mapping and that the specified virtual address falls
 * within the window's virtual address range.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_va	Virtual address to check.
 * @return		TRUE if VA is valid and within window, FALSE otherwise.
 */
#define uma_window_check_addr_va(window, addr_va) \
	uma_window_check_range_va(window, addr_va, 1)

/* Address conversion helpers */

/**
 * Convert a physical address to virtual address within a UMA window.
 *
 * This macro uses the mapping interface for NIC/SOC, direct VA=PA for FD:
 * - NIC/SOC: Use mapping->ops->pa_to_va() (handles MEM, PCIe, UBUS)
 * - FD: VA=PA, direct cast
 *
 * @param window	Pointer to UMA window structure.
 * @param _addr_pa	Physical address to convert.
 * @return		Virtual address, or NULL if no mapping available.
 */
#if !defined(DONGLEBUILD)
#define uma_window_pa_to_va_internal(window, addr_pa) \
	(((window)->mapping && (window)->mapping->ops) ? \
		((window)->mapping->ops->pa_to_va((window)->mapping, (addr_pa))) : (NULL))
#else /* !DONGLEBUILD */
#define uma_window_pa_to_va_internal(window, addr_pa) \
	((uma_va_t)(uintptr)(addr_pa))
#endif /* !DONGLEBUILD */

/**
 * Convert a virtual address to physical address within a UMA window.
 *
 * This macro uses the mapping interface for NIC/SOC, direct PA=VA for FD:
 * - NIC/SOC: Use mapping->ops->va_to_pa() (handles MEM, PCIe, UBUS)
 * - FD: PA=VA, direct cast
 *
 * @param window	Pointer to UMA window structure.
 * @param _addr_va	Virtual address to convert.
 * @return		Physical address, or 0 if no mapping available.
 */
#if !defined(DONGLEBUILD)
#define uma_window_va_to_pa_internal(window, addr_va) \
	((window)->mapping && (window)->mapping->ops ? \
		(window)->mapping->ops->va_to_pa((window)->mapping, (addr_va)) : 0)
#else /* !DONGLEBUILD */
#define uma_window_va_to_pa_internal(window, addr_va) \
	((uint32)(uintptr)(addr_va))
#endif /* !DONGLEBUILD */

/**
 * Convert virtual address to physical address.
 *
 * @warning This function assumes the virtual address is valid and within the window.
 * Use @ref uma_window_check_addr_va to check this precondition. In debug builds, will ASSERT
 * if the VA is invalid or window has no mapping. In release builds, may return
 * garbage if preconditions are not met.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_va	Virtual address.
 * @return		Physical address.
 */
#define uma_window_va_to_pa(window, _addr_va) \
	uma_window_va_to_pa_internal((window), (_addr_va))

/**
 * Convert physical address to virtual address.
 *
 * Windows configured for automatic PCIe BAR mapping or that use the shared BAR mapping are not
 * fully backed by the correct PCIe BAR windows at all times. The underlying physical address space
 * is mapped on demand when using UMA accessors. When using legacy R_REG/W_REG accessors, the
 * virtual address must be checked for safety using @ref uma_window_can_use_legacy to ensure the
 * window mode is compatible with legacy access.
 *
 * @warning This function assumes the window has a valid mapping. Use @ref uma_window_has_mapping
 * to check this precondition. In debug builds, will ASSERT if no mapping is available. In release
 * builds, may return garbage if no mapping is available.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address.
 * @return		Virtual address.
 */
#define uma_window_pa_to_va(window, addr_pa) \
	uma_window_pa_to_va_internal((window), (addr_pa))

/**
 * Convert window address to physical address.
 *
 * Window addresses are offsets within the window.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_wa	Window address (offset within window).
 * @return		Physical address.
 */
#define uma_window_wa_to_pa(window, addr_wa) \
	((uma_pa_t)((window)->addr_pa + (uma_pa_t)(addr_wa)))

/**
 * Convert physical address to window address.
 *
 * Window addresses are offsets within the window.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address.
 * @return		Window address (offset within window).
 */
#define uma_window_pa_to_wa(window, _addr_pa) \
	((_addr_pa) - window->addr_pa)

/**
 * Convert window address to virtual address.
 *
 * Windows configured for automatic PCIe BAR mapping or that use the shared BAR mapping are not
 * fully backed by the correct PCIe BAR windows at all times. The underlying physical address space
 * is mapped on demand when using UMA accessors. When using legacy R_REG/W_REG accessors, the
 * virtual address must be checked for safety using @ref uma_window_can_use_legacy to ensure the
 * window mode is compatible with legacy access.
 *
 * @warning This function assumes the window has a valid mapping. Use @ref uma_window_has_mapping
 * to check this precondition. In debug builds, will ASSERT if no mapping is available. In release
 * builds, may return garbage if no mapping is available.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_wa	Window address (offset within window).
 * @return		Virtual address.
 */
#define uma_wa_to_va(window, addr_wa) \
	({	\
		ASSERT(uma_window_has_mapping(window)); \
		uma_window_pa_to_va_internal(window, (window)->addr_pa + (addr_wa)); \
	})

/**
 * Convert virtual address to window address.
 *
 * @warning This function assumes the virtual address is valid and within the window.
 * Use @ref uma_window_check_addr_va to check this precondition. In debug builds, will ASSERT
 * if the VA is invalid or window has no mapping. In release builds, may return
 * garbage if preconditions are not met.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_va	Virtual address.
 * @return		Window address (offset within window).
 */
#define uma_va_to_wa(window, addr_va) \
	({	\
		ASSERT(uma_window_check_addr_va(window, addr_va)); \
		uma_window_va_to_pa_internal(window, addr_va) - (window)->addr_pa; \
	})

/**
 * Convert named address to virtual address.
 *
 * @warning This function assumes the window has a valid mapping. Use @ref uma_window_has_mapping
 * to check this precondition. In debug builds, will ASSERT if no mapping is available. In release
 * builds, may return garbage if no mapping is available.
 *
 * @param window	Pointer to UMA window structure.
 * @param struct_type	Structure type for field offset calculation.
 * @param field_name	Field name within the structure.
 * @return		Virtual address.
 */
#define uma_na_to_va(window, struct_type, field_name) \
	({ uma_window_assert_type((window), struct_type, __FUNCTION__); \
	   uma_wa_to_va((window), OFFSETOF(struct_type, field_name)); })

/**
 * Convert named address to physical address.
 *
 * @param window	Pointer to UMA window structure.
 * @param struct_type	Structure type for field offset calculation.
 * @param field_name	Field name within the structure.
 * @return		Physical address.
 */
#define uma_na_to_pa(window, struct_type, field_name) \
	({ uma_window_assert_type((window), struct_type, __FUNCTION__); \
	   uma_window_wa_to_pa((window), OFFSETOF(struct_type, field_name)); })

/**
 * Get the start of the current core physical address space.
 *
 * @param osh		OS handle.
 * @param spidx		Core slave port index.
 * @param baidx		Core base address index.
 * @param offset	Optional offset to add, in bytes.
 * @return		Current core physical address space, or 0 on error;
 */
#define uma_get_current_core_pa(osh, spidx, baidx, offset) \
	({ uint32 _addr = si_addrspace(uma_get_sih(osh), (spidx), (baidx)); \
	   _addr ? _addr + (offset) : 0; })

/**
 * Get the start of the specified core physical address space.
 *
 * @param osh		OS handle.
 * @param coreid	Core ID.
 * @param coreunit	Core instance number.
 * @param spidx		Core slave port index.
 * @param baidx		Core base address index.
 * @param offset	Optional offset to add, in bytes.
 * @return		Specified core physical address space, or 0 on error;
 */
#define uma_get_core_pa(osh, coreid, coreunit, spidx, baidx, offset) \
	(si_addrspace_ex(uma_get_sih(osh), (coreid), (coreunit), (spidx), (baidx), (offset)))

/**
 * Check if a window can be safely accessed through legacy R_REG/W_REG.
 *
 * Windows configured for automatic PCIe BAR mapping or that use the shared BAR mapping are not
 * fully backed by the correct PCIe BAR windows at all times. The underlying physical address space
 * is mapped on demand when using UMA accessors. When using legacy R_REG/W_REG accessors, the
 * virtual address must be checked for safety using @ref uma_window_can_use_legacy to ensure the
 * window mode is compatible with legacy access.
 *
 * @param window	Pointer to UMA window structure.
 * @return		TRUE if window can be safely accessed through legacy R_REG/W_REG accessors.
 */
#if !defined(DONGLEBUILD)
#define uma_window_can_use_legacy(window) \
	(((window)->flags & UMA_WINDOW_FLAG_AUTOMATIC_BAR) == 0)
#else /* !DONGLEBUILD */
#define uma_window_can_use_legacy(window) \
	(TRUE)
#endif /* !DONGLEBUILD */

/* Address offsetting helpers */

/**
 * Add an offset to a physical address.
 *
 * @param addr_pa	Physical address.
 * @param offset	Offset to add in bytes.
 * @return		Offset physical address.
 */
#define uma_offset_pa(addr_pa, offset) \
	((uma_pa_t)(addr_pa) + (uma_pa_t)(offset))

/**
 * Add an offset to a virtual address.
 *
 * @param addr_va	Virtual address.
 * @param offset	Offset to add in bytes.
 * @return		Offset virtual address.
 */
#define uma_offset_va(addr_va, offset) \
	((uma_va_t)((uintptr)(addr_va) + (offset)))

/**
 * Add an offset to a window address.
 *
 * @param addr_wa	Window address.
 * @param offset	Offset to add in bytes.
 * @return		Offset window address.
 */
#define uma_offset_wa(addr_wa, offset) \
	((uint32)(addr_wa) + (uint32)(offset))

/**
 * Read 64-bit value from memory (not MMIO).
 *
 * USE ONLY FOR NORMAL MEMORY ACCESS (MALLOC'd buffers, RAM). For MMIO register access, use
 * uma_read64_* functions instead.
 *
 * @param addr_va	Virtual address pointer.
 * @return		64-bit value read from memory.
 */
#define uma_read64_mem(addr_va)	\
	(*(volatile uint64*)(addr_va))

/**
 * Write 64-bit value to memory (not MMIO).
 *
 * USE ONLY FOR NORMAL MEMORY ACCESS (MALLOC'd buffers, RAM). For MMIO register access, use
 * uma_write64_* functions instead.
 *
 * @param addr_va	Virtual address pointer.
 * @param value		64-bit value to write.
 */
#define uma_write64_mem(addr_va, value)	\
	(*(volatile uint64*)(addr_va) = (value))

/**
 * Foundation operation macros
 *
 * These macros provide the core implementation for all UMA register operations. They handle
 * size-specific dispatch and implement the fundamental boolean operations used by higher-level
 * addressing mode variants.
 *
 * @warning These are internal implementation macros. Use the addressing-specific
 * variants (uma_*_pa, uma_*_va, uma_*_wa, uma_*_na) instead of calling these directly.
 */

/* Read operation: Dispatch to size-specific internal function */
#define uma_read_op(size, window, addr_pa) \
	uma_read##size##_internal((window), (addr_pa), 0)

/* Write operation: Dispatch to size-specific internal function */
#define uma_write_op(size, window, addr_pa, value) \
	uma_write##size##_internal(window, addr_pa, value, 0)

/* Mask operation: Combined read-modify-write using (register & and_mask) | or_mask */
#define uma_mask_op(size, window, addr_pa, and_mask, or_mask) \
	uma_write##size##_pa((window), (addr_pa), \
		(uma_read##size##_pa((window), (addr_pa)) & (and_mask)) | (or_mask))

/* Test operation: Compare masked register value - (register & mask) == value */
#define uma_test_op(size, window, addr_pa, mask, value) \
	({ ASSERT(((value) & ~(mask)) == 0); \
		((uma_read##size##_pa((window), (addr_pa)) & (uint##size)(mask)) == \
		((uint##size)(value) & (uint##size)(mask))); \
	})

/* Modify operation: Clear then set - (register & ~mask) | value */
#define uma_mod_op(size, window, addr_pa, mask, value) \
	do { ASSERT(((value) & ~(mask)) == 0); \
	     uma_mask_op(size, window, addr_pa, ~(mask), (value) & (mask)); \
	} while (0)

/* Set operation: Set all masked bits - register | mask */
#define uma_set_op(size, window, addr_pa, mask) \
	uma_mask_op(size, window, addr_pa, ~0, mask)

/* Clear operation: Clear all masked bits - register & ~mask */
#define uma_clear_op(size, window, addr_pa, mask) \
	uma_mask_op(size, window, addr_pa, ~(mask), 0)

/**
 * 16-bit read operation using physical addressing.
 *
 * Reads a 16-bit register value from a physical address within a UMA window. This provides the
 * highest performance access with minimal validation overhead.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @return		16-bit register value
 *
 * @see uma_read16_va, uma_read16_wa, uma_read16_na @see uma_read32_pa
 */
#define uma_read16_pa(window, addr_pa) \
	uma_read_op(16, window, addr_pa)

/**
 * 16-bit read operation using virtual addressing.
 *
 * Reads a 16-bit register value from a virtual address within a UMA window. The virtual address is
 * converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @return		16-bit register value
 *
 * @see uma_read16_pa, uma_read16_wa, uma_read16_na @see uma_read32_va
 */
#define uma_read16_va(window, addr_va) \
	uma_read16_pa((window), uma_window_va_to_pa((window), addr_va))

/**
 * 16-bit read operation using window addressing.
 *
 * Reads a 16-bit register value from an offset within a UMA window. The offset is relative to the
 * window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @return		16-bit register value
 *
 * @see uma_read16_pa, uma_read16_va, uma_read16_na @see uma_read32_wa
 */
#define uma_read16_wa(window, addr_wa) \
	uma_read16_pa((window), uma_window_wa_to_pa((window), (addr_wa)))

/**
 * 16-bit read operation using named addressing.
 *
 * Reads a 16-bit register value from a named field within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @return		16-bit register value
 *
 * @see uma_read16_pa, uma_read16_va, uma_read16_wa @see uma_read32_na
 */
#define uma_read16_na(window, struct_type, field_name) \
	uma_read16_pa((window), uma_na_to_pa((window), struct_type, field_name))

/**
 * 32-bit read operation using physical addressing.
 *
 * Reads a 32-bit register value from a physical address within a UMA window. This provides the
 * highest performance access with minimal validation overhead.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @return		32-bit register value
 *
 * @see uma_read32_va, uma_read32_wa, uma_read32_na @see uma_read16_pa
 */
#define uma_read32_pa(window, addr_pa) \
	uma_read_op(32, window, addr_pa)

/**
 * 32-bit read operation using virtual addressing.
 *
 * Reads a 32-bit register value from a virtual address within a UMA window. The virtual address is
 * converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @return		32-bit register value
 *
 * @see uma_read32_pa, uma_read32_wa, uma_read32_na @see uma_read16_va
 */
#define uma_read32_va(window, addr_va) \
	uma_read32_pa((window), uma_window_va_to_pa((window), addr_va))

/**
 * 32-bit read operation using window addressing.
 *
 * Reads a 32-bit register value from an offset within a UMA window. The offset is relative to the
 * window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @return		32-bit register value
 *
 * @see uma_read32_pa, uma_read32_va, uma_read32_na @see uma_read16_wa
 */
#define uma_read32_wa(window, addr_wa) \
	uma_read32_pa((window), uma_window_wa_to_pa((window), (addr_wa)))

/**
 * 32-bit read operation using named addressing.
 *
 * Reads a 32-bit register value from a named field within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @return		32-bit register value
 *
 * @see uma_read32_pa, uma_read32_va, uma_read32_wa @see uma_read16_na
 */
#define uma_read32_na(window, struct_type, field_name) \
	uma_read32_pa((window), uma_na_to_pa((window), struct_type, field_name))

/**
 * Variable-size read operation using physical addressing.
 *
 * Reads a variable-size block of data from a physical address within a UMA window. Data is copied
 * to the provided buffer.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address to read from
 * @param value		Pointer to buffer for read data
 * @param size		Size in bytes to read
 *
 * @see uma_read_va, uma_read_wa, uma_read_na @see uma_read16_pa, uma_read32_pa
 */
#define uma_read_pa(window, addr_pa, value, size) \
	uma_read_internal((window), (addr_pa), (value), (size), 1, 0)

/**
 * Variable-size read operation using virtual addressing.
 *
 * Reads a variable-size block of data from a virtual address within a UMA window. The virtual
 * address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address to read from
 * @param value		Pointer to buffer for read data
 * @param size		Size in bytes to read
 *
 * @see uma_read_pa, uma_read_wa, uma_read_na @see uma_read16_va, uma_read32_va
 */
#define uma_read_va(window, addr_va, value, size) \
	uma_read_pa((window), uma_window_va_to_pa((window), addr_va), (value), (size))

/**
 * Variable-size read operation using window addressing.
 *
 * Reads a variable-size block of data from an offset within a UMA window. The offset is relative to
 * the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset to read from
 * @param value		Pointer to buffer for read data
 * @param size		Size in bytes to read
 *
 * @see uma_read_pa, uma_read_va, uma_read_na @see uma_read16_wa, uma_read32_wa
 */
#define uma_read_wa(window, addr_wa, value, size) \
	uma_read_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (value), (size))

/**
 * Variable-size read operation using named addressing.
 *
 * Reads a variable-size block of data from a named field within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param value		Pointer to buffer for read data
 * @param size		Size in bytes to read
 *
 * @see uma_read_pa, uma_read_va, uma_read_wa @see uma_read16_na, uma_read32_na
 */
#define uma_read_na(window, struct_type, field_name, value, size) \
	uma_read_pa((window), uma_na_to_pa((window), struct_type, field_name), \
		    (value), (size))

/**
 * 16-bit field read operation using physical addressing.
 *
 * Reads a bit field value from a 16-bit register at a physical address within a UMA window. The
 * field value is extracted and shifted to the least significant bits.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @return		Extracted 16-bit field value
 *
 * @see uma_read16_field_va, uma_read16_field_wa, uma_read16_field_na @see uma_read32_field_pa,
 * uma_read16_pa
 */
#define uma_read16_field_pa(window, addr_pa, field) \
	({ ASSERT(((field##_MASK >> field##_SHIFT) & ~0xffff) == 0); \
	   BCM_GBF(uma_read16_pa((window), (addr_pa)), field); })

/**
 * 16-bit field read operation using virtual addressing.
 *
 * Reads a bit field value from a 16-bit register at a virtual address within a UMA window. The
 * virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @return		Extracted 16-bit field value
 *
 * @see uma_read16_field_pa, uma_read16_field_wa, uma_read16_field_na @see uma_read32_field_va,
 * uma_read16_va
 */
#define uma_read16_field_va(window, addr_va, field) \
	uma_read16_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field)

/**
 * 16-bit field read operation using window addressing.
 *
 * Reads a bit field value from a 16-bit register at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @return		Extracted 16-bit field value
 *
 * @see uma_read16_field_pa, uma_read16_field_va, uma_read16_field_na @see uma_read32_field_wa,
 * uma_read16_wa
 */
#define uma_read16_field_wa(window, addr_wa, field) \
	uma_read16_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field)

/**
 * 16-bit field read operation using named addressing.
 *
 * Reads a bit field value from a 16-bit register within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @return		Extracted 16-bit field value
 *
 * @see uma_read16_field_pa, uma_read16_field_va, uma_read16_field_wa @see uma_read32_field_na,
 * uma_read16_na
 */
#define uma_read16_field_na(window, struct_type, reg_name, field) \
	uma_read16_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), field)

/**
 * 32-bit field read operation using physical addressing.
 *
 * Reads a bit field value from a 32-bit register at a physical address within a UMA window. The
 * field value is extracted and shifted to the least significant bits.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @return		Extracted 32-bit field value
 *
 * @see uma_read32_field_va, uma_read32_field_wa, uma_read32_field_na @see uma_read16_field_pa,
 * uma_read32_pa
 */
#define uma_read32_field_pa(window, addr_pa, field) \
	BCM_GBF(uma_read32_pa((window), (addr_pa)), field)

/**
 * 32-bit field read operation using virtual addressing.
 *
 * Reads a bit field value from a 32-bit register at a virtual address within a UMA window. The
 * virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @return		Extracted 32-bit field value
 *
 * @see uma_read32_field_pa, uma_read32_field_wa, uma_read32_field_na @see uma_read16_field_va,
 * uma_read32_va
 */
#define uma_read32_field_va(window, addr_va, field) \
	uma_read32_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field)

/**
 * 32-bit field read operation using window addressing.
 *
 * Reads a bit field value from a 32-bit register at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @return		Extracted 32-bit field value
 *
 * @see uma_read32_field_pa, uma_read32_field_va, uma_read32_field_na @see uma_read16_field_wa,
 * uma_read32_wa
 */
#define uma_read32_field_wa(window, addr_wa, field) \
	uma_read32_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field)

/**
 * 32-bit field read operation using named addressing.
 *
 * Reads a bit field value from a 32-bit register within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @return		Extracted 32-bit field value
 *
 * @see uma_read32_field_pa, uma_read32_field_va, uma_read32_field_wa @see uma_read16_field_na,
 * uma_read32_na
 */
#define uma_read32_field_na(window, struct_type, reg_name, field) \
	uma_read32_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), field)

/**
 * 16-bit write operation using physical addressing.
 *
 * Writes a 16-bit value to a register at a physical address within a UMA window. This provides the
 * highest performance access with minimal validation overhead.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param value		16-bit value to write
 *
 * @see uma_write16_va, uma_write16_wa, uma_write16_na @see uma_write32_pa, uma_read16_pa
 */
#define uma_write16_pa(window, addr_pa, value) \
	uma_write_op(16, window, addr_pa, value)

/**
 * 16-bit write operation using virtual addressing.
 *
 * Writes a 16-bit value to a register at a virtual address within a UMA window. The virtual address
 * is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param value		16-bit value to write
 *
 * @see uma_write16_pa, uma_write16_wa, uma_write16_na @see uma_write32_va, uma_read16_va
 */
#define uma_write16_va(window, addr_va, value) \
	uma_write16_pa((window), uma_window_va_to_pa((window), addr_va), (value))

/**
 * 16-bit write operation using window addressing.
 *
 * Writes a 16-bit value to a register at an offset within a UMA window. The offset is relative to
 * the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param value		16-bit value to write
 *
 * @see uma_write16_pa, uma_write16_va, uma_write16_na @see uma_write32_wa, uma_read16_wa
 */
#define uma_write16_wa(window, addr_wa, value) \
	uma_write16_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (value))

/**
 * 16-bit write operation using named addressing.
 *
 * Writes a 16-bit value to a named field within a structured UMA window. Provides compile-time type
 * checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param value		16-bit value to write
 *
 * @see uma_write16_pa, uma_write16_va, uma_write16_wa @see uma_write32_na, uma_read16_na
 */
#define uma_write16_na(window, struct_type, field_name, value) \
	uma_write16_pa((window), uma_na_to_pa((window), struct_type, field_name), (value))

/**
 * 32-bit write operation using physical addressing.
 *
 * Writes a 32-bit value to a register at a physical address within a UMA window. This provides the
 * highest performance access with minimal validation overhead.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param value		32-bit value to write
 *
 * @see uma_write32_va, uma_write32_wa, uma_write32_na @see uma_write16_pa, uma_read32_pa
 */
#define uma_write32_pa(window, addr_pa, value) \
	uma_write_op(32, window, addr_pa, value)

/**
 * 32-bit write operation using virtual addressing.
 *
 * Writes a 32-bit value to a register at a virtual address within a UMA window. The virtual address
 * is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param value		32-bit value to write
 *
 * @see uma_write32_pa, uma_write32_wa, uma_write32_na @see uma_write16_va, uma_read32_va
 */
#define uma_write32_va(window, addr_va, value) \
	uma_write32_pa((window), uma_window_va_to_pa((window), addr_va), (value))

/**
 * 64-bit read operation using physical addressing.
 *
 * Reads a 64-bit value from a register or memory location at a physical address within a UMA
 * window.
 *
 * @note This function is only available on 64-bit NIC platforms and FD.
 * On 32-bit NIC, 64-bit MMIO operations are not supported.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register or memory location
 * @return		64-bit value
 *
 * @see uma_read64_va, uma_read64_wa @see uma_read32_pa, uma_write64_pa
 */
#define uma_read64_pa(window, addr_pa) \
	uma_read_op(64, window, addr_pa)

/**
 * 64-bit read operation using virtual addressing.
 *
 * Reads a 64-bit value from a virtual address within a UMA window. The virtual address is converted
 * to physical address internally.
 *
 * @note This function is only available on 64-bit NIC platforms and FD.
 * On 32-bit NIC, 64-bit MMIO operations are not supported.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register or memory location
 * @return		64-bit value
 *
 * @see uma_read64_pa, uma_read64_wa @see uma_read32_va
 */
#define uma_read64_va(window, addr_va) \
	uma_read64_pa((window), uma_window_va_to_pa((window), addr_va))

/**
 * 64-bit read operation using window addressing.
 *
 * Reads a 64-bit value from an offset within a UMA window. The offset is relative to the window's
 * base address.
 *
 * @note This function is only available on 64-bit NIC platforms and FD.
 * On 32-bit NIC, 64-bit MMIO operations are not supported.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register or memory location
 * @return		64-bit value
 *
 * @see uma_read64_pa, uma_read64_va @see uma_read32_wa
 */
#define uma_read64_wa(window, addr_wa) \
	uma_read64_pa((window), uma_window_wa_to_pa((window), (addr_wa)))

/**
 * 64-bit write operation using physical addressing.
 *
 * Writes a 64-bit value to a register or memory location at a physical address within a UMA window.
 *
 * @note This function is only available on 64-bit NIC platforms and FD.
 * On 32-bit NIC, 64-bit MMIO operations are not supported.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register or memory location
 * @param value		64-bit value to write
 *
 * @see uma_write64_va, uma_write64_wa @see uma_write32_pa, uma_read64_pa
 */
#define uma_write64_pa(window, addr_pa, value) \
	uma_write_op(64, window, addr_pa, value)

/**
 * 64-bit write operation using virtual addressing.
 *
 * Writes a 64-bit value to a register or memory location at a virtual address within a UMA window.
 * The virtual address is converted to physical address internally.
 *
 * @note This function is only available on 64-bit NIC platforms and FD.
 * On 32-bit NIC, 64-bit MMIO operations are not supported.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register or memory location
 * @param value		64-bit value to write
 *
 * @see uma_write64_pa, uma_write64_wa @see uma_write32_va, uma_read64_va
 */
#define uma_write64_va(window, addr_va, value) \
	uma_write64_pa((window), uma_window_va_to_pa((window), addr_va), (value))

/**
 * 64-bit write operation using window addressing.
 *
 * Writes a 64-bit value to an offset within a UMA window. The offset is relative to the window's
 * base address.
 *
 * @note This function is only available on 64-bit NIC platforms and FD.
 * On 32-bit NIC, 64-bit MMIO operations are not supported.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register or memory location
 * @param value		64-bit value to write
 *
 * @see uma_write64_pa, uma_write64_va @see uma_write32_wa, uma_read64_wa
 */
#define uma_write64_wa(window, addr_wa, value) \
	uma_write64_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (value))

/**
 * 32-bit write operation using window addressing.
 *
 * Writes a 32-bit value to a register at an offset within a UMA window. The offset is relative to
 * the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param value		32-bit value to write
 *
 * @see uma_write32_pa, uma_write32_va, uma_write32_na @see uma_write16_wa, uma_read32_wa
 */
#define uma_write32_wa(window, addr_wa, value) \
	uma_write32_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (value))

/**
 * 32-bit write operation using named addressing.
 *
 * Writes a 32-bit value to a named field within a structured UMA window. Provides compile-time type
 * checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param value		32-bit value to write
 *
 * @see uma_write32_pa, uma_write32_va, uma_write32_wa @see uma_write16_na, uma_read32_na
 */
#define uma_write32_na(window, struct_type, field_name, value) \
	uma_write32_pa((window), uma_na_to_pa((window), struct_type, field_name), (value))

/**
 * Variable-size write operation using physical addressing.
 *
 * Writes a variable-size block of data to a physical address within a UMA window. Data is copied
 * from the provided buffer to the hardware registers.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address to write to
 * @param value		Pointer to data to write
 * @param size		Size in bytes to write
 *
 * @see uma_write_va, uma_write_wa, uma_write_na @see uma_write16_pa, uma_write32_pa, uma_read_pa
 */
#define uma_write_pa(window, addr_pa, value, size) \
	uma_write_internal((window), (addr_pa), (value), (size), 1, 0)

/**
 * Variable-size write operation using virtual addressing.
 *
 * Writes a variable-size block of data to a virtual address within a UMA window. The virtual
 * address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address to write to
 * @param value		Pointer to data to write
 * @param size		Size in bytes to write
 *
 * @see uma_write_pa, uma_write_wa, uma_write_na @see uma_write16_va, uma_write32_va, uma_read_va
 */
#define uma_write_va(window, addr_va, value, size) \
	uma_write_pa((window), uma_window_va_to_pa((window), addr_va), (value), (size))

/**
 * Variable-size write operation using window addressing.
 *
 * Writes a variable-size block of data to an offset within a UMA window. The offset is relative to
 * the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset to write to
 * @param value		Pointer to data to write
 * @param size		Size in bytes to write
 *
 * @see uma_write_pa, uma_write_va, uma_write_na @see uma_write16_wa, uma_write32_wa, uma_read_wa
 */
#define uma_write_wa(window, addr_wa, value, size) \
	uma_write_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (value), (size))

/**
 * Variable-size write operation using named addressing.
 *
 * Writes a variable-size block of data to a named field within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param value		Pointer to data to write
 * @param size		Size in bytes to write
 *
 * @see uma_write_pa, uma_write_va, uma_write_wa @see uma_write16_na, uma_write32_na, uma_read_na
 */
#define uma_write_na(window, struct_type, field_name, value, size) \
	uma_write_pa((window), uma_na_to_pa((window), struct_type, field_name), \
		     (value), (size))

/**
 * 16-bit field write operation using physical addressing.
 *
 * Writes a bit field value to a 16-bit register at a physical address within a UMA window. Performs
 * a read-modify-write operation to update only the specified field bits.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		16-bit field value to write
 *
 * @see uma_write16_field_va, uma_write16_field_wa, uma_write16_field_na @see uma_write32_field_pa,
 * uma_read16_field_pa
 */
#define uma_write16_field_pa(window, addr_pa, field, value) \
	do { ASSERT(((field##_MASK >> field##_SHIFT) & ~0xffff) == 0); \
	     ASSERT(((value) & ~(field##_MASK >> field##_SHIFT)) == 0); \
	     uma_mod16_pa((window), (addr_pa), field##_MASK, BCM_SBF((value), field)); \
	} while (0)

/**
 * 16-bit field write operation using virtual addressing.
 *
 * Writes a bit field value to a 16-bit register at a virtual address within a UMA window. The
 * virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		16-bit field value to write
 *
 * @see uma_write16_field_pa, uma_write16_field_wa, uma_write16_field_na @see uma_write32_field_va,
 * uma_read16_field_va
 */
#define uma_write16_field_va(window, addr_va, field, value) \
	uma_write16_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field, (value))

/**
 * 16-bit field write operation using window addressing.
 *
 * Writes a bit field value to a 16-bit register at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		16-bit field value to write
 *
 * @see uma_write16_field_pa, uma_write16_field_va, uma_write16_field_na @see uma_write32_field_wa,
 * uma_read16_field_wa
 */
#define uma_write16_field_wa(window, addr_wa, field, value) \
	uma_write16_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, (value))

/**
 * 16-bit field write operation using named addressing.
 *
 * Writes a bit field value to a 16-bit register within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		16-bit field value to write
 *
 * @see uma_write16_field_pa, uma_write16_field_va, uma_write16_field_wa @see uma_write32_field_na,
 * uma_read16_field_na
 */
#define uma_write16_field_na(window, struct_type, reg_name, field, value) \
	uma_write16_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
		field, (value))

/**
 * 32-bit field write operation using physical addressing.
 *
 * Writes a bit field value to a 32-bit register at a physical address within a UMA window. Performs
 * a read-modify-write operation to update only the specified field bits.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		32-bit field value to write
 *
 * @see uma_write32_field_va, uma_write32_field_wa, uma_write32_field_na @see uma_write16_field_pa,
 * uma_read32_field_pa
 */
#define uma_write32_field_pa(window, addr_pa, field, value) \
	do { ASSERT(((value) & ~(field##_MASK >> field##_SHIFT)) == 0); \
	     uma_mod32_pa((window), (addr_pa), field##_MASK, BCM_SBF((value), field)); \
	} while (0)

/**
 * 32-bit field write operation using virtual addressing.
 *
 * Writes a bit field value to a 32-bit register at a virtual address within a UMA window. The
 * virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		32-bit field value to write
 *
 * @see uma_write32_field_pa, uma_write32_field_wa, uma_write32_field_na @see uma_write16_field_va,
 * uma_read32_field_va
 */
#define uma_write32_field_va(window, addr_va, field, value) \
	uma_write32_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field, (value))

/**
 * 32-bit field write operation using window addressing.
 *
 * Writes a bit field value to a 32-bit register at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		32-bit field value to write
 *
 * @see uma_write32_field_pa, uma_write32_field_va, uma_write32_field_na @see uma_write16_field_wa,
 * uma_read32_field_wa
 */
#define uma_write32_field_wa(window, addr_wa, field, value) \
	uma_write32_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, (value))

/**
 * 32-bit field write operation using named addressing.
 *
 * Writes a bit field value to a 32-bit register within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		32-bit field value to write
 *
 * @see uma_write32_field_pa, uma_write32_field_va, uma_write32_field_wa @see uma_write16_field_na,
 * uma_read32_field_na
 */
#define uma_write32_field_na(window, struct_type, reg_name, field, value) \
	uma_write32_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
		field, (value))

/**
 * 16-bit mask operation using physical addressing.
 *
 * Performs a 16-bit read-modify-write operation using bitwise AND and OR operations at a physical
 * address within a UMA window: register = (register & and_mask) | or_mask.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param and		Bit mask to AND with current register value
 * @param or		Bit mask to OR with result after AND operation
 *
 * @see uma_mask16_va, uma_mask16_wa, uma_mask16_na @see uma_mask32_pa, uma_mod16_pa
 */
#define uma_mask16_pa(window, addr_pa, and, or) \
	uma_mask_op(16, window, addr_pa, and, or)

/**
 * 16-bit mask operation using virtual addressing.
 *
 * Performs a 16-bit read-modify-write operation using bitwise AND and OR operations at a virtual
 * address within a UMA window. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param and		Bit mask to AND with current register value
 * @param or		Bit mask to OR with result after AND operation
 *
 * @see uma_mask16_pa, uma_mask16_wa, uma_mask16_na @see uma_mask32_va, uma_mod16_va
 */
#define uma_mask16_va(window, addr_va, and, or) \
	uma_mask16_pa((window), uma_window_va_to_pa((window), addr_va), (and), (or))

/**
 * 16-bit mask operation using window addressing.
 *
 * Performs a 16-bit read-modify-write operation using bitwise AND and OR operations at an offset
 * within a UMA window. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param and		Bit mask to AND with current register value
 * @param or		Bit mask to OR with result after AND operation
 *
 * @see uma_mask16_pa, uma_mask16_va, uma_mask16_na @see uma_mask32_wa, uma_mod16_wa
 */
#define uma_mask16_wa(window, addr_wa, and, or) \
	uma_mask16_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (and), (or))

/**
 * 16-bit mask operation using named addressing.
 *
 * Performs a 16-bit read-modify-write operation using bitwise AND and OR operations within a
 * structured UMA window. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param and		Bit mask to AND with current register value
 * @param or		Bit mask to OR with result after AND operation
 *
 * @see uma_mask16_pa, uma_mask16_va, uma_mask16_wa @see uma_mask32_na, uma_mod16_na
 */
#define uma_mask16_na(window, struct_type, field_name, and, or) \
	uma_mask16_pa((window), uma_na_to_pa((window), struct_type, field_name), (and), (or))

/**
 * 32-bit mask operation using physical addressing.
 *
 * Performs a 32-bit read-modify-write operation using bitwise AND and OR operations at a physical
 * address within a UMA window: register = (register & and_mask) | or_mask.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param and		Bit mask to AND with current register value
 * @param or		Bit mask to OR with result after AND operation
 *
 * @see uma_mask32_va, uma_mask32_wa, uma_mask32_na @see uma_mask16_pa, uma_mod32_pa
 */
#define uma_mask32_pa(window, addr_pa, and, or)	\
	uma_mask_op(32, window, addr_pa, and, or)

/**
 * 32-bit mask operation using virtual addressing.
 *
 * Performs a 32-bit read-modify-write operation using bitwise AND and OR operations at a virtual
 * address within a UMA window. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param and		Bit mask to AND with current register value
 * @param or		Bit mask to OR with result after AND operation
 *
 * @see uma_mask32_pa, uma_mask32_wa, uma_mask32_na @see uma_mask16_va, uma_mod32_va
 */
#define uma_mask32_va(window, addr_va, and, or) \
	uma_mask32_pa((window), uma_window_va_to_pa((window), addr_va), (and), (or))

/**
 * 32-bit mask operation using window addressing.
 *
 * Performs a 32-bit read-modify-write operation using bitwise AND and OR operations at an offset
 * within a UMA window. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param and		Bit mask to AND with current register value
 * @param or		Bit mask to OR with result after AND operation
 *
 * @see uma_mask32_pa, uma_mask32_va, uma_mask32_na @see uma_mask16_wa, uma_mod32_wa
 */
#define uma_mask32_wa(window, addr_wa, and, or) \
	uma_mask32_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (and), (or))

/**
 * 32-bit mask operation using named addressing.
 *
 * Performs a 32-bit read-modify-write operation using bitwise AND and OR operations within a
 * structured UMA window. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param and		Bit mask to AND with current register value
 * @param or		Bit mask to OR with result after AND operation
 *
 * @see uma_mask32_pa, uma_mask32_va, uma_mask32_wa @see uma_mask16_na, uma_mod32_na
 */
#define uma_mask32_na(window, struct_type, field_name, and, or) \
	uma_mask32_pa((window), uma_na_to_pa((window), struct_type, field_name), (and), (or))

/**
 * 16-bit test operation using physical addressing.
 *
 * Tests if a 16-bit register matches a specific value after applying a bit mask at a physical
 * address within a UMA window. Returns TRUE if (register_value & mask) == value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @return		TRUE if masked register value equals expected value
 *
 * @see uma_test16_va, uma_test16_wa, uma_test16_na @see uma_test32_pa, uma_read16_pa
 */
#define uma_test16_pa(window, addr_pa, mask, value) \
	uma_test_op(16, window, addr_pa, mask, value)

/**
 * 16-bit test operation using virtual addressing.
 *
 * Tests if a 16-bit register matches a specific value after applying a bit mask at a virtual
 * address within a UMA window. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @return		TRUE if masked register value equals expected value
 *
 * @see uma_test16_pa, uma_test16_wa, uma_test16_na @see uma_test32_va, uma_read16_va
 */
#define uma_test16_va(window, addr_va, mask, value) \
	uma_test16_pa((window), uma_window_va_to_pa((window), (addr_va)), (mask), (value))

/**
 * 16-bit test operation using window addressing.
 *
 * Tests if a 16-bit register matches a specific value after applying a bit mask at an offset within
 * a UMA window. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @return		TRUE if masked register value equals expected value
 *
 * @see uma_test16_pa, uma_test16_va, uma_test16_na @see uma_test32_wa, uma_read16_wa
 */
#define uma_test16_wa(window, addr_wa, mask, value) \
	uma_test16_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (mask), (value))

/**
 * 16-bit test operation using named addressing.
 *
 * Tests if a 16-bit register matches a specific value after applying a bit mask within a structured
 * UMA window. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @return		TRUE if masked register value equals expected value
 *
 * @see uma_test16_pa, uma_test16_va, uma_test16_wa @see uma_test32_na, uma_read16_na
 */
#define uma_test16_na(window, struct_type, field_name, mask, value) \
	uma_test16_pa((window), uma_na_to_pa((window), struct_type, field_name), \
	(mask), (value))

/**
 * 32-bit test operation using physical addressing.
 *
 * Tests if a 32-bit register matches a specific value after applying a bit mask at a physical
 * address within a UMA window. Returns TRUE if (register_value & mask) == value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @return		TRUE if masked register value equals expected value
 *
 * @see uma_test32_va, uma_test32_wa, uma_test32_na @see uma_test16_pa, uma_read32_pa
 */
#define uma_test32_pa(window, addr_pa, mask, value) \
	uma_test_op(32, window, addr_pa, mask, value)

/**
 * 32-bit test operation using virtual addressing.
 *
 * Tests if a 32-bit register matches a specific value after applying a bit mask at a virtual
 * address within a UMA window. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @return		TRUE if masked register value equals expected value
 *
 * @see uma_test32_pa, uma_test32_wa, uma_test32_na @see uma_test16_va, uma_read32_va
 */
#define uma_test32_va(window, addr_va, mask, value) \
	uma_test32_pa((window), uma_window_va_to_pa((window), (addr_va)), (mask), (value))

/**
 * 32-bit test operation using window addressing.
 *
 * Tests if a 32-bit register matches a specific value after applying a bit mask at an offset within
 * a UMA window. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @return		TRUE if masked register value equals expected value
 *
 * @see uma_test32_pa, uma_test32_va, uma_test32_na @see uma_test16_wa, uma_read32_wa
 */
#define uma_test32_wa(window, addr_wa, mask, value) \
	uma_test32_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (mask), (value))

/**
 * 32-bit test operation using named addressing.
 *
 * Tests if a 32-bit register matches a specific value after applying a bit mask within a structured
 * UMA window. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @return		TRUE if masked register value equals expected value
 *
 * @see uma_test32_pa, uma_test32_va, uma_test32_wa @see uma_test16_na, uma_read32_na
 */
#define uma_test32_na(window, struct_type, field_name, mask, value) \
	uma_test32_pa((window), uma_na_to_pa((window), struct_type, field_name), \
	(mask), (value))

/**
 * 16-bit modify operation using physical addressing.
 *
 * Performs a 16-bit combined clear-then-set operation at a physical address within a UMA window
 * using the formula: register = (register & ~mask) | value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask specifying which bits to clear
 * @param value		Bit mask specifying which bits to set after clearing
 *
 * @see uma_mod16_va, uma_mod16_wa, uma_mod16_na @see uma_mod32_pa, uma_mask16_pa
 */
#define uma_mod16_pa(window, addr_pa, mask, value) \
	uma_mod_op(16, window, addr_pa, mask, value)

/**
 * 16-bit modify operation using virtual addressing.
 *
 * Performs a 16-bit combined clear-then-set operation at a virtual address within a UMA window. The
 * virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask specifying which bits to clear
 * @param value		Bit mask specifying which bits to set after clearing
 *
 * @see uma_mod16_pa, uma_mod16_wa, uma_mod16_na @see uma_mod32_va, uma_mask16_va
 */
#define uma_mod16_va(window, addr_va, mask, value) \
	uma_mod16_pa((window), uma_window_va_to_pa((window), (addr_va)), (mask), (value))

/**
 * 16-bit modify operation using window addressing.
 *
 * Performs a 16-bit combined clear-then-set operation at an offset within a UMA window. The offset
 * is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask specifying which bits to clear
 * @param value		Bit mask specifying which bits to set after clearing
 *
 * @see uma_mod16_pa, uma_mod16_va, uma_mod16_na @see uma_mod32_wa, uma_mask16_wa
 */
#define uma_mod16_wa(window, addr_wa, mask, value) \
	uma_mod16_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (mask), (value))

/**
 * 16-bit modify operation using named addressing.
 *
 * Performs a 16-bit combined clear-then-set operation within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask specifying which bits to clear
 * @param value		Bit mask specifying which bits to set after clearing
 *
 * @see uma_mod16_pa, uma_mod16_va, uma_mod16_wa @see uma_mod32_na, uma_mask16_na
 */
#define uma_mod16_na(window, struct_type, field_name, mask, value) \
	uma_mod16_pa((window), uma_na_to_pa((window), struct_type, field_name), \
		(mask), (value))

/**
 * 32-bit modify operation using physical addressing.
 *
 * Performs a 32-bit combined clear-then-set operation at a physical address within a UMA window
 * using the formula: register = (register & ~mask) | value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask specifying which bits to clear
 * @param value		Bit mask specifying which bits to set after clearing
 *
 * @see uma_mod32_va, uma_mod32_wa, uma_mod32_na @see uma_mod16_pa, uma_mask32_pa
 */
#define uma_mod32_pa(window, addr_pa, mask, value) \
	uma_mod_op(32, window, addr_pa, mask, value)

/**
 * 32-bit modify operation using virtual addressing.
 *
 * Performs a 32-bit combined clear-then-set operation at a virtual address within a UMA window. The
 * virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask specifying which bits to clear
 * @param value		Bit mask specifying which bits to set after clearing
 *
 * @see uma_mod32_pa, uma_mod32_wa, uma_mod32_na @see uma_mod16_va, uma_mask32_va
 */
#define uma_mod32_va(window, addr_va, mask, value) \
	uma_mod32_pa((window), uma_window_va_to_pa((window), (addr_va)), (mask), (value))

/**
 * 32-bit modify operation using window addressing.
 *
 * Performs a 32-bit combined clear-then-set operation at an offset within a UMA window. The offset
 * is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask specifying which bits to clear
 * @param value		Bit mask specifying which bits to set after clearing
 *
 * @see uma_mod32_pa, uma_mod32_va, uma_mod32_na @see uma_mod16_wa, uma_mask32_wa
 */
#define uma_mod32_wa(window, addr_wa, mask, value) \
	uma_mod32_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (mask), (value))

/**
 * 32-bit modify operation using named addressing.
 *
 * Performs a 32-bit combined clear-then-set operation within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask specifying which bits to clear
 * @param value		Bit mask specifying which bits to set after clearing
 *
 * @see uma_mod32_pa, uma_mod32_va, uma_mod32_wa @see uma_mod16_na, uma_mask32_na
 */
#define uma_mod32_na(window, struct_type, field_name, mask, value) \
	uma_mod32_pa((window), uma_na_to_pa((window), struct_type, field_name), \
		(mask), (value))

/**
 * 16-bit set operation using physical addressing.
 *
 * Sets specific bits in a 16-bit register at a physical address within a UMA window using the
 * formula: register = register | mask.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask specifying which bits to set
 *
 * @see uma_set16_field_va, uma_set16_field_wa, uma_set16_field_na @see uma_set32_field_pa,
 * uma_clear16_pa
 */
#define uma_set16_pa(window, addr_pa, mask) \
	uma_set_op(16, window, addr_pa, mask)

/**
 * 16-bit set operation using virtual addressing.
 *
 * Sets specific bits in a 16-bit register at a virtual address within a UMA window. The virtual
 * address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask specifying which bits to set
 *
 * @see uma_set16_pa, uma_set16_wa, uma_set16_na @see uma_set32_field_va, uma_clear16_va
 */
#define uma_set16_va(window, addr_va, mask) \
	uma_set16_pa((window), uma_window_va_to_pa((window), (addr_va)), (mask))

/**
 * 16-bit set operation using window addressing.
 *
 * Sets specific bits in a 16-bit register at an offset within a UMA window. The offset is relative
 * to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask specifying which bits to set
 *
 * @see uma_set16_pa, uma_set16_va, uma_set16_na @see uma_set32_field_wa, uma_clear16_wa
 */
#define uma_set16_wa(window, addr_wa, mask) \
	uma_set16_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (mask))

/**
 * 16-bit set operation using named addressing.
 *
 * Sets specific bits in a 16-bit register within a structured UMA window. Provides compile-time
 * type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask specifying which bits to set
 *
 * @see uma_set16_pa, uma_set16_va, uma_set16_wa @see uma_set32_field_na, uma_clear16_na
 */
#define uma_set16_na(window, struct_type, field_name, mask) \
	uma_set16_pa((window), uma_na_to_pa((window), struct_type, field_name), (mask))

/**
 * 32-bit set operation using physical addressing.
 *
 * Sets specific bits in a 32-bit register at a physical address within a UMA window using the
 * formula: register = register | mask.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask specifying which bits to set
 *
 * @see uma_set32_field_va, uma_set32_field_wa, uma_set32_field_na @see uma_set16_pa, uma_clear32_pa
 */
#define uma_set32_pa(window, addr_pa, mask) \
	uma_set_op(32, window, addr_pa, mask)

/**
 * 32-bit set operation using virtual addressing.
 *
 * Sets specific bits in a 32-bit register at a virtual address within a UMA window. The virtual
 * address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask specifying which bits to set
 *
 * @see uma_set32_pa, uma_set32_wa, uma_set32_na @see uma_set16_field_va, uma_clear32_va
 */
#define uma_set32_va(window, addr_va, mask) \
	uma_set32_pa((window), uma_window_va_to_pa((window), (addr_va)), (mask))

/**
 * 32-bit set operation using window addressing.
 *
 * Sets specific bits in a 32-bit register at an offset within a UMA window. The offset is relative
 * to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask specifying which bits to set
 *
 * @see uma_set32_pa, uma_set32_va, uma_set32_na @see uma_set16_wa, uma_clear32_wa
 */
#define uma_set32_wa(window, addr_wa, mask) \
	uma_set32_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (mask))

/**
 * 32-bit set operation using named addressing.
 *
 * Sets specific bits in a 32-bit register within a structured UMA window. Provides compile-time
 * type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask specifying which bits to set
 *
 * @see uma_set32_pa, uma_set32_va, uma_set32_wa @see uma_set16_na, uma_clear32_na
 */
#define uma_set32_na(window, struct_type, field_name, mask) \
	uma_set32_pa((window), uma_na_to_pa((window), struct_type, field_name), (mask))

/**
 * 16-bit clear operation using physical addressing.
 *
 * Clears specific bits in a 16-bit register at a physical address within a UMA window using the
 * formula: register = register & ~mask.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask specifying which bits to clear
 *
 * @see uma_clear16_field_va, uma_clear16_field_wa, uma_clear16_field_na @see uma_clear32_field_pa,
 * uma_set16_pa
 */
#define uma_clear16_pa(window, addr_pa, mask) \
	uma_clear_op(16, window, addr_pa, mask)

/**
 * 16-bit clear operation using virtual addressing.
 *
 * Clears specific bits in a 16-bit register at a virtual address within a UMA window. The virtual
 * address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask specifying which bits to clear
 *
 * @see uma_clear16_pa, uma_clear16_wa, uma_clear16_na @see uma_clear32_field_va, uma_set16_va
 */
#define uma_clear16_va(window, addr_va, mask) \
	uma_clear16_pa((window), uma_window_va_to_pa((window), (addr_va)), (mask))

/**
 * 16-bit clear operation using window addressing.
 *
 * Clears specific bits in a 16-bit register at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask specifying which bits to clear
 *
 * @see uma_clear16_pa, uma_clear16_va, uma_clear16_na @see uma_clear32_field_wa, uma_set16_wa
 */
#define uma_clear16_wa(window, addr_wa, mask) \
	uma_clear16_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (mask))

/**
 * 16-bit clear operation using named addressing.
 *
 * Clears specific bits in a 16-bit register within a structured UMA window. Provides compile-time
 * type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask specifying which bits to clear
 *
 * @see uma_clear16_pa, uma_clear16_va, uma_clear16_wa @see uma_clear32_field_na, uma_set16_na
 */
#define uma_clear16_na(window, struct_type, field_name, mask) \
	uma_clear16_pa((window), uma_na_to_pa((window), struct_type, field_name), (mask))

/**
 * 32-bit clear operation using physical addressing.
 *
 * Clears specific bits in a 32-bit register at a physical address within a UMA window using the
 * formula: register = register & ~mask.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask specifying which bits to clear
 *
 * @see uma_clear32_field_va, uma_clear32_field_wa, uma_clear32_field_na @see uma_clear16_pa,
 * uma_set32_pa
 */
#define uma_clear32_pa(window, addr_pa, mask) \
	uma_clear_op(32, window, addr_pa, mask)

/**
 * 32-bit clear operation using virtual addressing.
 *
 * Clears specific bits in a 32-bit register at a virtual address within a UMA window. The virtual
 * address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask specifying which bits to clear
 *
 * @see uma_clear32_field_pa, uma_clear32_field_wa, uma_clear32_field_na @see uma_clear16_va,
 * uma_set32_va
 */
#define uma_clear32_va(window, addr_va, mask) \
	uma_clear32_pa((window), uma_window_va_to_pa((window), (addr_va)), (mask))

/**
 * 32-bit clear operation using window addressing.
 *
 * Clears specific bits in a 32-bit register at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask specifying which bits to clear
 *
 * @see uma_clear32_field_pa, uma_clear32_field_va, uma_clear32_field_na @see uma_clear16_wa,
 * uma_set32_wa
 */
#define uma_clear32_wa(window, addr_wa, mask) \
	uma_clear32_pa((window), uma_window_wa_to_pa((window), (addr_wa)), (mask))

/**
 * 32-bit clear operation using named addressing.
 *
 * Clears specific bits in a 32-bit register within a structured UMA window. Provides compile-time
 * type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask specifying which bits to clear
 *
 * @see uma_clear32_field_pa, uma_clear32_field_va, uma_clear32_field_wa @see uma_clear16_na,
 * uma_set32_na
 */
#define uma_clear32_na(window, struct_type, field_name, mask) \
	uma_clear32_pa((window), uma_na_to_pa((window), struct_type, field_name), (mask))

/**
 * 16-bit field mask operation using physical addressing.
 *
 * Performs a combined read-modify-write operation on a 16-bit register bit field at a physical
 * address using the formula: field = (field & and_mask) | or_mask.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param and		AND mask
 * @param or		OR mask
 *
 * @see uma_mask16_field_va, uma_mask16_field_wa, uma_mask16_field_na @see uma_mask32_field_pa
 */
#define uma_mask16_field_pa(window, addr_pa, field, and, or) \
	uma_mask16_pa((window), (addr_pa), (and) & field##_MASK, (or) & field##_MASK)

/**
 * 32-bit field mask operation using physical addressing.
 *
 * Performs a combined read-modify-write operation on a 32-bit register bit field at a physical
 * address using the formula: field = (field & and_mask) | or_mask.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param and		AND mask
 * @param or		OR mask
 *
 * @see uma_mask32_field_va, uma_mask32_field_wa, uma_mask32_field_na @see uma_mask16_field_pa
 */
#define uma_mask32_field_pa(window, addr_pa, field, and, or) \
	uma_mask32_pa((window), (addr_pa), (and) & field##_MASK, (or) & field##_MASK)

/**
 * 16-bit field mask operation using virtual addressing.
 *
 * Performs a combined read-modify-write operation on a 16-bit register bit field at a virtual
 * address. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param and		AND mask
 * @param or		OR mask
 *
 * @see uma_mask16_field_pa, uma_mask16_field_wa, uma_mask16_field_na @see uma_mask32_field_va
 */
#define uma_mask16_field_va(window, addr_va, field, and, or) \
	uma_mask16_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field, (and), (or))

/**
 * 32-bit field mask operation using virtual addressing.
 *
 * Performs a combined read-modify-write operation on a 32-bit register bit field at a virtual
 * address. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param and		AND mask
 * @param or		OR mask
 *
 * @see uma_mask32_field_pa, uma_mask32_field_wa, uma_mask32_field_na @see uma_mask16_field_va
 */
#define uma_mask32_field_va(window, addr_va, field, and, or) \
	uma_mask32_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field, (and), (or))

/**
 * 16-bit field mask operation using window addressing.
 *
 * Performs a combined read-modify-write operation on a 16-bit register bit field at an offset
 * within a UMA window. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param and		AND mask
 * @param or		OR mask
 *
 * @see uma_mask16_field_pa, uma_mask16_field_va, uma_mask16_field_na @see uma_mask32_field_wa
 */
#define uma_mask16_field_wa(window, addr_wa, field, and, or) \
	uma_mask16_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, (and), (or))

/**
 * 32-bit field mask operation using window addressing.
 *
 * Performs a combined read-modify-write operation on a 32-bit register bit field at an offset
 * within a UMA window. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param and		AND mask
 * @param or		OR mask
 *
 * @see uma_mask32_field_pa, uma_mask32_field_va, uma_mask32_field_na @see uma_mask16_field_wa
 */
#define uma_mask32_field_wa(window, addr_wa, field, and, or) \
	uma_mask32_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, (and), (or))

/**
 * 16-bit field mask operation using named addressing.
 *
 * Performs a combined read-modify-write operation on a 16-bit register bit field within a
 * structured UMA window. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param and		AND mask
 * @param or		OR mask
 *
 * @see uma_mask16_field_pa, uma_mask16_field_va, uma_mask16_field_wa @see uma_mask32_field_na
 */
#define uma_mask16_field_na(window, struct_type, reg_name, field, and, or) \
	uma_mask16_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
	field, (and), (or))

/**
 * 32-bit field mask operation using named addressing.
 *
 * Performs a combined read-modify-write operation on a 32-bit register bit field within a
 * structured UMA window. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param and		AND mask
 * @param or		OR mask
 *
 * @see uma_mask32_field_pa, uma_mask32_field_va, uma_mask32_field_wa @see uma_mask16_field_na
 */
#define uma_mask32_field_na(window, struct_type, reg_name, field, and, or) \
	uma_mask32_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
	field, (and), (or))

/**
 * 16-bit field test operation using physical addressing.
 *
 * Tests a 16-bit register bit field value at a physical address using the formula: (field & mask)
 * == value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Test mask
 * @param value		Expected value
 * @return		TRUE if (field & mask) == value, FALSE otherwise
 *
 * @see uma_test16_field_va, uma_test16_field_wa, uma_test16_field_na @see uma_test32_field_pa
 */
#define uma_test16_field_pa(window, addr_pa, field, mask, value) \
	uma_test16_pa((window), (addr_pa), (mask) & field##_MASK, (value) & field##_MASK)

/**
 * 32-bit field test operation using physical addressing.
 *
 * Tests a 32-bit register bit field value at a physical address using the formula: (field & mask)
 * == value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Test mask
 * @param value		Expected value
 * @return		TRUE if (field & mask) == value, FALSE otherwise
 *
 * @see uma_test32_field_va, uma_test32_field_wa, uma_test32_field_na @see uma_test16_field_pa
 */
#define uma_test32_field_pa(window, addr_pa, field, mask, value) \
	uma_test32_pa((window), (addr_pa), (mask) & field##_MASK, (value) & field##_MASK)

/**
 * 16-bit field test operation using virtual addressing.
 *
 * Tests a 16-bit register bit field value at a virtual address. The virtual address is converted to
 * physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Test mask
 * @param value		Expected value
 * @return		TRUE if (field & mask) == value, FALSE otherwise
 *
 * @see uma_test16_field_pa, uma_test16_field_wa, uma_test16_field_na @see uma_test32_field_va
 */
#define uma_test16_field_va(window, addr_va, field, mask, value) \
	uma_test16_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field, \
	(mask), (value))

/**
 * 32-bit field test operation using virtual addressing.
 *
 * Tests a 32-bit register bit field value at a virtual address. The virtual address is converted to
 * physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Test mask
 * @param value		Expected value
 * @return		TRUE if (field & mask) == value, FALSE otherwise
 *
 * @see uma_test32_field_pa, uma_test32_field_wa, uma_test32_field_na @see uma_test16_field_va
 */
#define uma_test32_field_va(window, addr_va, field, mask, value) \
	uma_test32_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field, \
	(mask), (value))

/**
 * 16-bit field test operation using window addressing.
 *
 * Tests a 16-bit register bit field value at an offset within a UMA window. The offset is relative
 * to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Test mask
 * @param value		Expected value
 * @return		TRUE if (field & mask) == value, FALSE otherwise
 *
 * @see uma_test16_field_pa, uma_test16_field_va, uma_test16_field_na @see uma_test32_field_wa
 */
#define uma_test16_field_wa(window, addr_wa, field, mask, value) \
	uma_test16_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, \
	(mask), (value))

/**
 * 32-bit field test operation using window addressing.
 *
 * Tests a 32-bit register bit field value at an offset within a UMA window. The offset is relative
 * to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Test mask
 * @param value		Expected value
 * @return		TRUE if (field & mask) == value, FALSE otherwise
 *
 * @see uma_test32_field_pa, uma_test32_field_va, uma_test32_field_na @see uma_test16_field_wa
 */
#define uma_test32_field_wa(window, addr_wa, field, mask, value) \
	uma_test32_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, \
	(mask), (value))

/**
 * 16-bit field test operation using named addressing.
 *
 * Tests a 16-bit register bit field value within a structured UMA window. Provides compile-time
 * type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Test mask
 * @param value		Expected value
 * @return		TRUE if (field & mask) == value, FALSE otherwise
 *
 * @see uma_test16_field_pa, uma_test16_field_va, uma_test16_field_wa @see uma_test32_field_na
 */
#define uma_test16_field_na(window, struct_type, reg_name, field, mask, value) \
	uma_test16_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
	field, (mask), (value))

/**
 * 32-bit field test operation using named addressing.
 *
 * Tests a 32-bit register bit field value within a structured UMA window. Provides compile-time
 * type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Test mask
 * @param value		Expected value
 * @return		TRUE if (field & mask) == value, FALSE otherwise
 *
 * @see uma_test32_field_pa, uma_test32_field_va, uma_test32_field_wa @see uma_test16_field_na
 */
#define uma_test32_field_na(window, struct_type, reg_name, field, mask, value) \
	uma_test32_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
	field, (mask), (value))

/**
 * 16-bit field modify operation using physical addressing.
 *
 * Performs a combined clear-then-set operation on a 16-bit register bit field at a physical address
 * using the formula: field = (field & ~mask) | value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Bit mask
 * @param value		Value to set
 *
 * @see uma_mod16_field_va, uma_mod16_field_wa, uma_mod16_field_na @see uma_mod32_field_pa
 */
#define uma_mod16_field_pa(window, addr_pa, field, mask, value) \
	uma_mod16_pa((window), (addr_pa), (mask) & field##_MASK, (value) & field##_MASK)

/**
 * 32-bit field modify operation using physical addressing.
 *
 * Performs a combined clear-then-set operation on a 32-bit register bit field at a physical address
 * using the formula: field = (field & ~mask) | value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Bit mask
 * @param value		Value to set
 *
 * @see uma_mod32_field_va, uma_mod32_field_wa, uma_mod32_field_na @see uma_mod16_field_pa
 */
#define uma_mod32_field_pa(window, addr_pa, field, mask, value) \
	uma_mod32_pa((window), (addr_pa), (mask) & field##_MASK, (value) & field##_MASK)

/**
 * 16-bit field modify operation using virtual addressing.
 *
 * Performs a combined clear-then-set operation on a 16-bit register bit field at a virtual address.
 * The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Bit mask
 * @param value		Value to set
 *
 * @see uma_mod16_field_pa, uma_mod16_field_wa, uma_mod16_field_na @see uma_mod32_field_va
 */
#define uma_mod16_field_va(window, addr_va, field, mask, value) \
	uma_mod16_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field, \
	(mask), (value))

/**
 * 32-bit field modify operation using virtual addressing.
 *
 * Performs a combined clear-then-set operation on a 32-bit register bit field at a virtual address.
 * The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Bit mask
 * @param value		Value to set
 *
 * @see uma_mod32_field_pa, uma_mod32_field_wa, uma_mod32_field_na @see uma_mod16_field_va
 */
#define uma_mod32_field_va(window, addr_va, field, mask, value) \
	uma_mod32_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field, \
	(mask), (value))

/**
 * 16-bit field modify operation using window addressing.
 *
 * Performs a combined clear-then-set operation on a 16-bit register bit field at an offset within a
 * UMA window. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Bit mask
 * @param value		Value to set
 *
 * @see uma_mod16_field_pa, uma_mod16_field_va, uma_mod16_field_na @see uma_mod32_field_wa
 */
#define uma_mod16_field_wa(window, addr_wa, field, mask, value) \
	uma_mod16_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, \
	(mask), (value))

/**
 * 32-bit field modify operation using window addressing.
 *
 * Performs a combined clear-then-set operation on a 32-bit register bit field at an offset within a
 * UMA window. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Bit mask
 * @param value		Value to set
 *
 * @see uma_mod32_field_pa, uma_mod32_field_va, uma_mod32_field_na @see uma_mod16_field_wa
 */
#define uma_mod32_field_wa(window, addr_wa, field, mask, value) \
	uma_mod32_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, \
	(mask), (value))

/**
 * 16-bit field modify operation using named addressing.
 *
 * Performs a combined clear-then-set operation on a 16-bit register bit field within a structured
 * UMA window. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Bit mask
 * @param value		Value to set
 *
 * @see uma_mod16_field_pa, uma_mod16_field_va, uma_mod16_field_wa @see uma_mod32_field_na
 */
#define uma_mod16_field_na(window, struct_type, reg_name, field, mask, value) \
	uma_mod16_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
	field, (mask), (value))

/**
 * 32-bit field modify operation using named addressing.
 *
 * Performs a combined clear-then-set operation on a 32-bit register bit field within a structured
 * UMA window. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param mask		Bit mask
 * @param value		Value to set
 *
 * @see uma_mod32_field_pa, uma_mod32_field_va, uma_mod32_field_wa @see uma_mod16_field_na
 */
#define uma_mod32_field_na(window, struct_type, reg_name, field, mask, value) \
	uma_mod32_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
	field, (mask), (value))

/**
 * 16-bit field set operation using physical addressing.
 *
 * Sets all bits in a 16-bit register bit field at a physical address using the formula: field =
 * field | field_MASK.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_set16_field_va, uma_set16_field_wa, uma_set16_field_na @see uma_set32_field_pa
 */
#define uma_set16_field_pa(window, addr_pa, field) \
	uma_set16_pa((window), (addr_pa), field##_MASK)

/**
 * 32-bit field set operation using physical addressing.
 *
 * Sets all bits in a 32-bit register bit field at a physical address using the formula: field =
 * field | field_MASK.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_set32_field_va, uma_set32_field_wa, uma_set32_field_na @see uma_set16_field_pa
 */
#define uma_set32_field_pa(window, addr_pa, field) \
	uma_set32_pa((window), (addr_pa), field##_MASK)

/**
 * 16-bit field set operation using virtual addressing.
 *
 * Sets all bits in a 16-bit register bit field at a virtual address. The virtual address is
 * converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_set16_field_pa, uma_set16_field_wa, uma_set16_field_na @see uma_set32_field_va
 */
#define uma_set16_field_va(window, addr_va, field) \
	uma_set16_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field)

/**
 * 32-bit field set operation using virtual addressing.
 *
 * Sets all bits in a 32-bit register bit field at a virtual address. The virtual address is
 * converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_set32_field_pa, uma_set32_field_wa, uma_set32_field_na @see uma_set16_field_va
 */
#define uma_set32_field_va(window, addr_va, field) \
	uma_set32_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field)

/**
 * 16-bit field set operation using window addressing.
 *
 * Sets all bits in a 16-bit register bit field at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_set16_field_pa, uma_set16_field_va, uma_set16_field_na @see uma_set32_field_wa
 */
#define uma_set16_field_wa(window, addr_wa, field) \
	uma_set16_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field)

/**
 * 32-bit field set operation using window addressing.
 *
 * Sets all bits in a 32-bit register bit field at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_set32_field_pa, uma_set32_field_va, uma_set32_field_na @see uma_set16_field_wa
 */
#define uma_set32_field_wa(window, addr_wa, field) \
	uma_set32_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field)

/**
 * 16-bit field set operation using named addressing.
 *
 * Sets all bits in a 16-bit register bit field within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_set16_field_pa, uma_set16_field_va, uma_set16_field_wa @see uma_set32_field_na
 */
#define uma_set16_field_na(window, struct_type, reg_name, field) \
	uma_set16_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), field)

/**
 * 32-bit field set operation using named addressing.
 *
 * Sets all bits in a 32-bit register bit field within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_set32_field_pa, uma_set32_field_va, uma_set32_field_wa @see uma_set16_field_na
 */
#define uma_set32_field_na(window, struct_type, reg_name, field) \
	uma_set32_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), field)

/**
 * 16-bit field clear operation using physical addressing.
 *
 * Clears all bits in a 16-bit register bit field at a physical address using the formula: field =
 * field & ~field_MASK.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_clear16_field_va, uma_clear16_field_wa, uma_clear16_field_na @see uma_clear32_field_pa
 */
#define uma_clear16_field_pa(window, addr_pa, field) \
	uma_clear16_pa((window), (addr_pa), field##_MASK)

/**
 * 32-bit field clear operation using physical addressing.
 *
 * Clears all bits in a 32-bit register bit field at a physical address using the formula: field =
 * field & ~field_MASK.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_clear32_field_va, uma_clear32_field_wa, uma_clear32_field_na @see uma_clear16_field_pa
 */
#define uma_clear32_field_pa(window, addr_pa, field) \
	uma_clear32_pa((window), (addr_pa), field##_MASK)

/**
 * 16-bit field clear operation using virtual addressing.
 *
 * Clears all bits in a 16-bit register bit field at a virtual address. The virtual address is
 * converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_clear16_field_pa, uma_clear16_field_wa, uma_clear16_field_na @see uma_clear32_field_va
 */
#define uma_clear16_field_va(window, addr_va, field) \
	uma_clear16_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field)

/**
 * 32-bit field clear operation using virtual addressing.
 *
 * Clears all bits in a 32-bit register bit field at a virtual address. The virtual address is
 * converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_clear32_field_pa, uma_clear32_field_wa, uma_clear32_field_na @see uma_clear16_field_va
 */
#define uma_clear32_field_va(window, addr_va, field) \
	uma_clear32_field_pa((window), uma_window_va_to_pa((window), (addr_va)), field)

/**
 * 16-bit field clear operation using window addressing.
 *
 * Clears all bits in a 16-bit register bit field at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_clear16_field_pa, uma_clear16_field_va, uma_clear16_field_na @see uma_clear32_field_wa
 */
#define uma_clear16_field_wa(window, addr_wa, field) \
	uma_clear16_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field)

/**
 * 32-bit field clear operation using window addressing.
 *
 * Clears all bits in a 32-bit register bit field at an offset within a UMA window. The offset is
 * relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_clear32_field_pa, uma_clear32_field_va, uma_clear32_field_na @see uma_clear16_field_wa
 */
#define uma_clear32_field_wa(window, addr_wa, field) \
	uma_clear32_field_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field)

/**
 * 16-bit field clear operation using named addressing.
 *
 * Clears all bits in a 16-bit register bit field within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_clear16_field_pa, uma_clear16_field_va, uma_clear16_field_wa @see uma_clear32_field_na
 */
#define uma_clear16_field_na(window, struct_type, reg_name, field) \
	uma_clear16_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), field)

/**
 * 32-bit field clear operation using named addressing.
 *
 * Clears all bits in a 32-bit register bit field within a structured UMA window. Provides
 * compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 *
 * @see uma_clear32_field_pa, uma_clear32_field_va, uma_clear32_field_wa @see uma_clear16_field_na
 */
#define uma_clear32_field_na(window, struct_type, reg_name, field) \
	uma_clear32_field_pa((window), uma_na_to_pa((window), struct_type, reg_name), field)

/**
 * 32-bit spinwait equality operation using physical addressing.
 *
 * Polls a 32-bit register at a physical address until the masked value equals the expected value or
 * timeout occurs. Uses the condition: (register & mask) == value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param _addr_pa	Physical address of the register
 * @param _mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_eq_va, uma_spinwait32_eq_wa, uma_spinwait32_eq_na @see uma_spinwait32_ne_pa
 */
#define uma_spinwait32_eq_pa(window, _addr_pa, _mask, value, timeout, out_value) \
	({\
		bool _spinwait_result; \
		uint32 *out_value_ptr = (uint32*)out_value; \
		uma_spinwait32_compare_data_pa_t _spinwait_cb_data = { \
			.addr_pa = (_addr_pa), \
			.common = { \
				.mask		= (_mask), \
				.compare_value	= (value), \
				.last_value	= 0, \
			}, \
		}; \
		_spinwait_result = uma_spinwait32_generic((window), \
			uma_spinwait32_callback_generic_eq_pa, &_spinwait_cb_data, (timeout)); \
		if (out_value_ptr) { \
			*out_value_ptr = _spinwait_cb_data.common.last_value; \
		} \
		_spinwait_result; \
	})

/**
 * 32-bit spinwait equality operation using virtual addressing.
 *
 * Polls a 32-bit register at a virtual address until the masked value equals the expected value or
 * timeout occurs. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_eq_pa, uma_spinwait32_eq_wa, uma_spinwait32_eq_na @see uma_spinwait32_ne_va
 */
#define uma_spinwait32_eq_va(window, addr_va, mask, value, timeout, out_value) \
	uma_spinwait32_eq_pa((window), uma_window_va_to_pa((window), (addr_va)), \
	(mask), (value), (timeout), (out_value))

/**
 * 32-bit spinwait equality operation using window addressing.
 *
 * Polls a 32-bit register at an offset within a UMA window until the masked value equals the
 * expected value or timeout occurs. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_eq_pa, uma_spinwait32_eq_va, uma_spinwait32_eq_na @see uma_spinwait32_ne_wa
 */
#define uma_spinwait32_eq_wa(window, addr_wa, mask, value, timeout, out_value) \
	uma_spinwait32_eq_pa((window), uma_window_wa_to_pa((window), (addr_wa)), \
	(mask), (value), (timeout), (out_value))

/**
 * 32-bit spinwait equality operation using named addressing.
 *
 * Polls a 32-bit register within a structured UMA window until the masked value equals the expected
 * value or timeout occurs. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask to apply to register value
 * @param value		Expected value after masking
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_eq_pa, uma_spinwait32_eq_va, uma_spinwait32_eq_wa @see uma_spinwait32_ne_na
 */
#define uma_spinwait32_eq_na(window, struct_type, field_name, mask, value, timeout, out_value) \
	uma_spinwait32_eq_pa((window), uma_na_to_pa((window), struct_type, field_name), \
	(mask), (value), (timeout), (out_value))

/**
 * 32-bit spinwait inequality operation using physical addressing.
 *
 * Polls a 32-bit register at a physical address until the masked value does NOT equal the expected
 * value or timeout occurs. Uses the condition: (register & mask) != value.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param _addr_pa	Physical address of the register
 * @param _mask		Bit mask to apply to register value
 * @param value		Value to compare against (condition true when NOT equal)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_ne_va, uma_spinwait32_ne_wa, uma_spinwait32_ne_na @see uma_spinwait32_eq_pa
 */
#define uma_spinwait32_ne_pa(window, _addr_pa, _mask, value, timeout, out_value) \
	({\
		bool _spinwait_result; \
		uint32 *out_value_ptr = (uint32*)out_value; \
		uma_spinwait32_compare_data_pa_t _spinwait_cb_data = { \
			.addr_pa = (_addr_pa), \
			.common = { \
				.mask		= (_mask), \
				.compare_value	= (value), \
				.last_value	= 0, \
			}, \
		}; \
		_spinwait_result = uma_spinwait32_generic((window), \
			uma_spinwait32_callback_generic_ne_pa, &_spinwait_cb_data, (timeout)); \
		if (out_value_ptr) { \
			*out_value_ptr = _spinwait_cb_data.common.last_value; \
		} \
		_spinwait_result; \
	})

/**
 * 32-bit spinwait inequality operation using virtual addressing.
 *
 * Polls a 32-bit register at a virtual address until the masked value does NOT equal the expected
 * value or timeout occurs. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Value to compare against (condition true when NOT equal)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_ne_pa, uma_spinwait32_ne_wa, uma_spinwait32_ne_na @see uma_spinwait32_eq_va
 */
#define uma_spinwait32_ne_va(window, addr_va, mask, value, timeout, out_value) \
	uma_spinwait32_ne_pa((window), uma_window_va_to_pa((window), (addr_va)), \
	(mask), (value), (timeout), (out_value))

/**
 * 32-bit spinwait inequality operation using window addressing.
 *
 * Polls a 32-bit register at an offset within a UMA window until the masked value does NOT equal
 * the expected value or timeout occurs. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask to apply to register value
 * @param value		Value to compare against (condition true when NOT equal)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_ne_pa, uma_spinwait32_ne_va, uma_spinwait32_ne_na @see uma_spinwait32_eq_wa
 */
#define uma_spinwait32_ne_wa(window, addr_wa, mask, value, timeout, out_value) \
	uma_spinwait32_ne_pa((window), uma_window_wa_to_pa((window), (addr_wa)), \
	(mask), (value), (timeout), (out_value))

/**
 * 32-bit spinwait inequality operation using named addressing.
 *
 * Polls a 32-bit register within a structured UMA window until the masked value does NOT equal the
 * expected value or timeout occurs. Provides compile-time type checking and field offset
 * calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask to apply to register value
 * @param value		Value to compare against (condition true when NOT equal)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_ne_pa, uma_spinwait32_ne_va, uma_spinwait32_ne_wa @see uma_spinwait32_eq_na
 */
#define uma_spinwait32_ne_na(window, struct_type, field_name, mask, value, timeout, out_value) \
	uma_spinwait32_ne_pa((window), uma_na_to_pa((window), struct_type, field_name), \
	(mask), (value), (timeout), (out_value))

/**
 * 32-bit spinwait any-bits-set operation using physical addressing.
 *
 * Polls a 32-bit register at a physical address until any of the masked bits are set (non-zero) or
 * timeout occurs. Uses the condition: (register & mask) != 0.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask to apply to register value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_any_va, uma_spinwait32_any_wa, uma_spinwait32_any_na @see
 * uma_spinwait32_zero_pa
 */
#define uma_spinwait32_any_pa(window, addr_pa, mask, timeout, out_value) \
	uma_spinwait32_ne_pa((window), (addr_pa), (mask), 0, (timeout), (out_value))

/**
 * 32-bit spinwait any-bits-set operation using virtual addressing.
 *
 * Polls a 32-bit register at a virtual address until any of the masked bits are set (non-zero) or
 * timeout occurs. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask to apply to register value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_any_pa, uma_spinwait32_any_wa, uma_spinwait32_any_na @see
 * uma_spinwait32_zero_va
 */
#define uma_spinwait32_any_va(window, addr_va, mask, timeout, out_value) \
	uma_spinwait32_any_pa((window), uma_window_va_to_pa((window), (addr_va)), \
	(mask), (timeout), (out_value))

/**
 * 32-bit spinwait any-bits-set operation using window addressing.
 *
 * Polls a 32-bit register at an offset within a UMA window until any of the masked bits are set
 * (non-zero) or timeout occurs. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask to apply to register value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_any_pa, uma_spinwait32_any_va, uma_spinwait32_any_na @see
 * uma_spinwait32_zero_wa
 */
#define uma_spinwait32_any_wa(window, addr_wa, mask, timeout, out_value) \
	uma_spinwait32_any_pa((window), uma_window_wa_to_pa((window), (addr_wa)), \
	(mask), (timeout), (out_value))

/**
 * 32-bit spinwait any-bits-set operation using named addressing.
 *
 * Polls a 32-bit register within a structured UMA window until any of the masked bits are set
 * (non-zero) or timeout occurs. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask to apply to register value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_any_pa, uma_spinwait32_any_va, uma_spinwait32_any_wa @see
 * uma_spinwait32_zero_na
 */
#define uma_spinwait32_any_na(window, struct_type, field_name, mask, timeout, out_value) \
	uma_spinwait32_any_pa((window), uma_na_to_pa((window), struct_type, field_name), \
	(mask), (timeout), (out_value))

/**
 * 32-bit spinwait all-bits-clear operation using physical addressing.
 *
 * Polls a 32-bit register at a physical address until all of the masked bits are clear (zero) or
 * timeout occurs. Uses the condition: (register & mask) == 0.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param mask		Bit mask to apply to register value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_zero_va, uma_spinwait32_zero_wa, uma_spinwait32_zero_na @see
 * uma_spinwait32_any_pa
 */
#define uma_spinwait32_zero_pa(window, addr_pa, mask, timeout, out_value) \
	uma_spinwait32_eq_pa((window), (addr_pa), (mask), 0, (timeout), (out_value))

/**
 * 32-bit spinwait all-bits-clear operation using virtual addressing.
 *
 * Polls a 32-bit register at a virtual address until all of the masked bits are clear (zero) or
 * timeout occurs. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param mask		Bit mask to apply to register value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_zero_pa, uma_spinwait32_zero_wa, uma_spinwait32_zero_na @see
 * uma_spinwait32_any_va
 */
#define uma_spinwait32_zero_va(window, addr_va, mask, timeout, out_value) \
	uma_spinwait32_zero_pa((window), uma_window_va_to_pa((window), (addr_va)), \
	(mask), (timeout), (out_value))

/**
 * 32-bit spinwait all-bits-clear operation using window addressing.
 *
 * Polls a 32-bit register at an offset within a UMA window until all of the masked bits are clear
 * (zero) or timeout occurs. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param mask		Bit mask to apply to register value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_zero_pa, uma_spinwait32_zero_va, uma_spinwait32_zero_na @see
 * uma_spinwait32_any_wa
 */
#define uma_spinwait32_zero_wa(window, addr_wa, mask, timeout, out_value) \
	uma_spinwait32_zero_pa((window), uma_window_wa_to_pa((window), (addr_wa)), \
	(mask), (timeout), (out_value))

/**
 * 32-bit spinwait all-bits-clear operation using named addressing.
 *
 * Polls a 32-bit register within a structured UMA window until all of the masked bits are clear
 * (zero) or timeout occurs. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param field_name	Field name within the structure
 * @param mask		Bit mask to apply to register value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_zero_pa, uma_spinwait32_zero_va, uma_spinwait32_zero_wa @see
 * uma_spinwait32_any_na
 */
#define uma_spinwait32_zero_na(window, struct_type, field_name, mask, timeout, out_value) \
	uma_spinwait32_zero_pa((window), uma_na_to_pa((window), struct_type, field_name), \
	(mask), (timeout), (out_value))

/**
 * 32-bit field-based spinwait equality operation using physical addressing.
 *
 * Polls a 32-bit register bit field at a physical address until the field value equals the expected
 * value or timeout occurs. Uses field-specific masking and value encoding.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		Expected field value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_eq_va, uma_spinwait32_field_eq_wa, uma_spinwait32_field_eq_na @see
 * uma_spinwait32_field_ne_pa
 */
#define uma_spinwait32_field_eq_pa(window, addr_pa, field, value, timeout, out_value) \
	uma_spinwait32_eq_pa((window), (addr_pa), field##_MASK, BCM_SBF((value), field), \
	(timeout), (out_value))

/**
 * 32-bit field-based spinwait equality operation using virtual addressing.
 *
 * Polls a 32-bit register bit field at a virtual address until the field value equals the expected
 * value or timeout occurs. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		Expected field value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_eq_pa, uma_spinwait32_field_eq_wa, uma_spinwait32_field_eq_na @see
 * uma_spinwait32_field_ne_va
 */
#define uma_spinwait32_field_eq_va(window, addr_va, field, value, timeout, out_value) \
	uma_spinwait32_field_eq_pa((window), uma_window_va_to_pa((window), (addr_va)), field, \
	(value), (timeout), (out_value))

/**
 * 32-bit field-based spinwait equality operation using window addressing.
 *
 * Polls a 32-bit register bit field at an offset within a UMA window until the field value equals
 * the expected value or timeout occurs. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		Expected field value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_eq_pa, uma_spinwait32_field_eq_va, uma_spinwait32_field_eq_na @see
 * uma_spinwait32_field_ne_wa
 */
#define uma_spinwait32_field_eq_wa(window, addr_wa, field, value, timeout, out_value) \
	uma_spinwait32_field_eq_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, \
	(value), (timeout), (out_value))

/**
 * 32-bit field-based spinwait equality operation using named addressing.
 *
 * Polls a 32-bit register bit field within a structured UMA window until the field value equals the
 * expected value or timeout occurs. Provides compile-time type checking and field offset
 * calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		Expected field value
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_eq_pa, uma_spinwait32_field_eq_va, uma_spinwait32_field_eq_wa @see
 * uma_spinwait32_field_ne_na
 */
#define uma_spinwait32_field_eq_na(window, struct_type, reg_name, field, value, \
	timeout, out_value) \
	uma_spinwait32_field_eq_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
	field, (value), (timeout), (out_value))

/**
 * 32-bit field-based spinwait inequality operation using physical addressing.
 *
 * Polls a 32-bit register bit field at a physical address until the field value does NOT equal the
 * expected value or timeout occurs. Uses field-specific masking and value encoding.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		Value to compare against (condition true when NOT equal)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_ne_va, uma_spinwait32_field_ne_wa, uma_spinwait32_field_ne_na @see
 * uma_spinwait32_field_eq_pa
 */
#define uma_spinwait32_field_ne_pa(window, addr_pa, field, value, timeout, out_value) \
	uma_spinwait32_ne_pa((window), (addr_pa), field##_MASK, BCM_SBF((value), field), \
	(timeout), (out_value))

/**
 * 32-bit field-based spinwait inequality operation using virtual addressing.
 *
 * Polls a 32-bit register bit field at a virtual address until the field value does NOT equal the
 * expected value or timeout occurs. The virtual address is converted to physical address
 * internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		Value to compare against (condition true when NOT equal)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_ne_pa, uma_spinwait32_field_ne_wa, uma_spinwait32_field_ne_na @see
 * uma_spinwait32_field_eq_va
 */
#define uma_spinwait32_field_ne_va(window, addr_va, field, value, timeout, out_value) \
	uma_spinwait32_field_ne_pa((window), uma_window_va_to_pa((window), (addr_va)), field, \
	(value), (timeout), (out_value))

/**
 * 32-bit field-based spinwait inequality operation using window addressing.
 *
 * Polls a 32-bit register bit field at an offset within a UMA window until the field value does NOT
 * equal the expected value or timeout occurs. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		Value to compare against (condition true when NOT equal)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_ne_pa, uma_spinwait32_field_ne_va, uma_spinwait32_field_ne_na @see
 * uma_spinwait32_field_eq_wa
 */
#define uma_spinwait32_field_ne_wa(window, addr_wa, field, value, timeout, out_value) \
	uma_spinwait32_field_ne_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, \
	(value), (timeout), (out_value))

/**
 * 32-bit field-based spinwait inequality operation using named addressing.
 *
 * Polls a 32-bit register bit field within a structured UMA window until the field value does NOT
 * equal the expected value or timeout occurs. Provides compile-time type checking and field offset
 * calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param value		Value to compare against (condition true when NOT equal)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_ne_pa, uma_spinwait32_field_ne_va, uma_spinwait32_field_ne_wa @see
 * uma_spinwait32_field_eq_na
 */
#define uma_spinwait32_field_ne_na(window, struct_type, reg_name, field, value, \
	timeout, out_value) \
	uma_spinwait32_field_ne_pa((window), uma_na_to_pa((window), struct_type, reg_name), \
	field, (value), (timeout), (out_value))

/**
 * 32-bit field-based spinwait any-bits-set operation using physical addressing.
 *
 * Polls a 32-bit register bit field at a physical address until any field bits are set (non-zero)
 * or timeout occurs. Uses field-specific masking.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_any_va, uma_spinwait32_field_any_wa, uma_spinwait32_field_any_na @see
 * uma_spinwait32_field_zero_pa
 */
#define uma_spinwait32_field_any_pa(window, addr_pa, field, timeout, out_value) \
	uma_spinwait32_any_pa((window), (addr_pa), field##_MASK, (timeout), (out_value))

/**
 * 32-bit field-based spinwait any-bits-set operation using virtual addressing.
 *
 * Polls a 32-bit register bit field at a virtual address until any field bits are set (non-zero) or
 * timeout occurs. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_any_pa, uma_spinwait32_field_any_wa, uma_spinwait32_field_any_na @see
 * uma_spinwait32_field_zero_va
 */
#define uma_spinwait32_field_any_va(window, addr_va, field, timeout, out_value) \
	uma_spinwait32_field_any_pa((window), uma_window_va_to_pa((window), (addr_va)), field, \
	(timeout), (out_value))

/**
 * 32-bit field-based spinwait any-bits-set operation using window addressing.
 *
 * Polls a 32-bit register bit field at an offset within a UMA window until any field bits are set
 * (non-zero) or timeout occurs. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_any_pa, uma_spinwait32_field_any_va, uma_spinwait32_field_any_na @see
 * uma_spinwait32_field_zero_wa
 */
#define uma_spinwait32_field_any_wa(window, addr_wa, field, timeout, out_value) \
	uma_spinwait32_field_any_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, \
	(timeout), (out_value))

/**
 * 32-bit field-based spinwait any-bits-set operation using named addressing.
 *
 * Polls a 32-bit register bit field within a structured UMA window until any field bits are set
 * (non-zero) or timeout occurs. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_any_pa, uma_spinwait32_field_any_va, uma_spinwait32_field_any_wa @see
 * uma_spinwait32_field_zero_na
 */
#define uma_spinwait32_field_any_na(window, struct_type, reg_name, field, timeout, out_value) \
	uma_spinwait32_field_any_pa((window), \
	uma_na_to_pa((window), struct_type, reg_name), field, (timeout), (out_value))

/**
 * 32-bit field-based spinwait all-bits-clear operation using physical addressing.
 *
 * Polls a 32-bit register bit field at a physical address until all field bits are clear (zero) or
 * timeout occurs. Uses field-specific masking.
 *
 * @warning This function will ASSERT in debug builds if addr_pa is outside the window's
 * physical address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_pa or @ref uma_window_check_range_pa to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_pa	Physical address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_zero_va, uma_spinwait32_field_zero_wa, uma_spinwait32_field_zero_na
 * @see uma_spinwait32_field_any_pa
 */
#define uma_spinwait32_field_zero_pa(window, addr_pa, field, timeout, out_value) \
	uma_spinwait32_zero_pa((window), (addr_pa), field##_MASK, (timeout), (out_value))

/**
 * 32-bit field-based spinwait all-bits-clear operation using virtual addressing.
 *
 * Polls a 32-bit register bit field at a virtual address until all field bits are clear (zero) or
 * timeout occurs. The virtual address is converted to physical address internally.
 *
 * @warning This function will ASSERT in debug builds if addr_va is outside the window's
 * virtual address range. In release builds, providing an out-of-bounds address will lead to
 * undefined behavior. Use @ref uma_window_check_addr_va or @ref uma_window_check_range_va to
 * validate addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_va	Virtual address of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_zero_pa, uma_spinwait32_field_zero_wa, uma_spinwait32_field_zero_na
 * @see uma_spinwait32_field_any_va
 */
#define uma_spinwait32_field_zero_va(window, addr_va, field, timeout, out_value) \
	uma_spinwait32_field_zero_pa((window), uma_window_va_to_pa((window), (addr_va)), field, \
	(timeout), (out_value))

/**
 * 32-bit field-based spinwait all-bits-clear operation using window addressing.
 *
 * Polls a 32-bit register bit field at an offset within a UMA window until all field bits are clear
 * (zero) or timeout occurs. The offset is relative to the window's base address.
 *
 * @warning This function will ASSERT in debug builds if addr_wa is outside the window's
 * address range. In release builds, providing an out-of-bounds address will lead to undefined
 * behavior. Use @ref uma_window_check_addr_wa or @ref uma_window_check_range_wa to validate
 * addresses before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param addr_wa	Window address offset of the register
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_zero_pa, uma_spinwait32_field_zero_va, uma_spinwait32_field_zero_na
 * @see uma_spinwait32_field_any_wa
 */
#define uma_spinwait32_field_zero_wa(window, addr_wa, field, timeout, out_value) \
	uma_spinwait32_field_zero_pa((window), uma_window_wa_to_pa((window), (addr_wa)), field, \
	(timeout), (out_value))

/**
 * 32-bit field-based spinwait all-bits-clear operation using named addressing.
 *
 * Polls a 32-bit register bit field within a structured UMA window until all field bits are clear
 * (zero) or timeout occurs. Provides compile-time type checking and field offset calculation.
 *
 * @warning This function will ASSERT in debug builds if the calculated field offset
 * is outside the window's address range, or if struct_type does not match the window's
 * struct type (unless the window was created with struct_type == NULL). In release builds,
 * invalid addresses or type mismatches will lead to undefined behavior. Use
 * @ref uma_window_check_type to validate struct types before calling.
 *
 * @param window	Pointer to UMA window structure
 * @param struct_type	Structure type for type checking
 * @param reg_name	Register name within the structure
 * @param field		Bit field name prefix (without _MASK or _SHIFT suffixes)
 * @param timeout	Timeout in microseconds
 * @param out_value	Pointer to store final register value, or NULL
 * @return		TRUE if condition met before timeout, FALSE if timeout occurred
 *
 * @see uma_spinwait32_field_zero_pa, uma_spinwait32_field_zero_va, uma_spinwait32_field_zero_wa
 * @see uma_spinwait32_field_any_na
 */
#define uma_spinwait32_field_zero_na(window, struct_type, reg_name, field, timeout, out_value) \
	uma_spinwait32_field_zero_pa((window), \
	uma_na_to_pa((window), struct_type, reg_name), field, (timeout), (out_value))

#endif /* _bcm_uma_h_ */
