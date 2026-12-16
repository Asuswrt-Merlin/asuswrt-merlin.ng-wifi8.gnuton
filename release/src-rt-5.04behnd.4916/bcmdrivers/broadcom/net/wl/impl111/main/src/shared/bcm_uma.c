/** \file bcm_uma.c
 *
 * Unified Memory Access (UMA) public API implementation.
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
 * $Id: bcm_uma.c$
 */

#include <typedefs.h>
#include <bcm_uma_internal.h>
#include <bcm_context.h>
#include <bcm_globals.h>
#include <bcm_pcie_bar.h>
#include <bcm_btrace.h>
#include <bcmutils.h>
#include <siutils.h>
#include <osl.h>
#include <bcmdefs.h>

/* Compile-time validation: DMI requires UMA access checking for external input safety */
#if defined(BCM_DMI) && !defined(BCM_UMA_FEATURE_ACCESS_CHECK)
#error "BCM_DMI requires BCM_UMA_FEATURE_ACCESS_CHECK to be defined for safe external access"
#endif

// #region Address validation

/**
 * Validate address range for memory access safety.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_va	Virtual address to validate.
 * @param size		Size of access in bytes.
 * @return		UMA_ACCESS_OK if valid, otherwise error code. @ref uma_access_error_t
 */
uma_access_error_t
uma_validate_address_range(osl_t *osh, uma_va_t addr_va, uint size)
{
	uma_va_t addr_end_va = uma_offset_va(addr_va, size - 1);

	if (size == 0) {
		UMA_DEBUG(osh, "address validation failed: size is zero\n");
		return UMA_ACCESS_FAIL_SIZE_ZERO;
	}

	if (addr_va == NULL) {
		UMA_DEBUG(osh, "address validation failed: NULL pointer\n");
		return UMA_ACCESS_FAIL_ADDRESS_NULL;
	}

	if (addr_end_va < addr_va) {
		UMA_DEBUG(osh, "address validation failed: address overflow\n");
		return UMA_ACCESS_FAIL_ADDRESS_OVERFLOW;
	}

	/* Check for very low addresses (likely corrupted pointers) */
	if (addr_va < UMA_ADDR_VA_MIN) {
		UMA_DEBUG(osh,
			"address validation failed: very low address " FORMAT_VA
			" (likely corrupted pointer)\n", addr_va);
		return UMA_ACCESS_FAIL_ADDRESS_LOW;
	}

	/* Check for obviously invalid high addresses */
	if (addr_end_va > UMA_ADDR_VA_MAX) {
		UMA_DEBUG(osh,
			"address validation failed: very high address " FORMAT_VA "\n", addr_va);
		return UMA_ACCESS_FAIL_ADDRESS_HIGH;
	}

#if !defined(DONGLEBUILD)
	if (is_vmalloc_addr((void*)(uintptr)addr_va) &&
		is_vmalloc_addr((void*)(uintptr)addr_end_va)) {
		/* Valid ioremap/vmalloc region */
	} else if (virt_addr_valid((void*)(uintptr)addr_va) &&
		virt_addr_valid((void*)(uintptr)addr_end_va)) {
		/* Valid direct-mapped kernel address (includes kernel text, modules, etc.) */
	} else {
		UMA_DEBUG(osh,
			"address validation failed: invalid virtual address " FORMAT_VA "\n",
			addr_va);
		return UMA_ACCESS_FAIL_ADDRESS_INVALID;
	}
#endif /* !DONGLEBUILD */

	return UMA_ACCESS_OK;
}

/**
 * Validate window-based access parameters.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_wa	Window-relative address (offset from window base).
 * @param size		Size of access in bytes.
 * @param word_size	Word size of access in bytes, or 0 to use window word size.
 * @param op		Operation type, @ref uma_operation_t.
 * @return		Error bitmap (UMA_ACCESS_OK if valid).
 */
uma_access_error_t
uma_window_validate_access(uma_window_t *window, uint32 addr_wa, uint32 size, uint word_size,
	uma_operation_t op)
{
	osl_t *osh UNUSED_VAR = window->uma_info->osh;
	uma_access_error_t UNUSED_VAR error;
	uma_pa_t addr_pa;

	word_size = word_size != 0 ? word_size : window->word_size;

	/* Check write to readonly window */
	if (op == UMA_OP_WRITE && (window->flags & UMA_WINDOW_FLAG_READONLY)) {
		UMA_ERROR_WINDOW(osh, window,
			"write to read-only window: addr_wa=0x%x\n", addr_wa);
		return UMA_ACCESS_FAIL_OPERATION;
	}

	/* Check range */
	if (!uma_window_check_range_wa(window, addr_wa, size)) {
		UMA_ERROR_WINDOW(osh, window,
			"access out of range: addr_wa=0x%x size=%u window_size=%u\n",
			addr_wa, size, window->size);
		return UMA_ACCESS_FAIL_RANGE;
	}

	/* Check window word size alignment (address must be aligned to window natural boundary) */
	if (addr_wa & (window->word_size - 1)) {
		UMA_ERROR_WINDOW(osh, window,
			"window alignment error: addr_wa=0x%x not aligned to window word_size=%u\n",
			addr_wa, window->word_size);
		return UMA_ACCESS_FAIL_ALIGN_WINDOW;
	}

	/* Check access size alignment (address must be aligned to access operation size) */
	if (addr_wa & (word_size - 1)) {
		UMA_ERROR_WINDOW(osh, window,
			"access alignment error: addr_wa=0x%x not aligned to access word_size=%u\n",
			addr_wa, word_size);
		return UMA_ACCESS_FAIL_ALIGN_ACCESS;
	}

	/* Check size alignment to access word size */
	if (size & (word_size - 1)) {
		UMA_ERROR_WINDOW(osh, window,
			"size alignment error: size=%u not multiple of access word_size=%u\n",
			size, word_size);
		return UMA_ACCESS_FAIL_ALIGN_ACCESS;
	}

	/* Check page boundary crossing (4K pages) */
	addr_pa = uma_offset_pa(window->addr_pa, addr_wa);
	if (!UMA_SAME_PAGE(addr_pa, addr_pa + size - 1)) {
		UMA_ERROR_WINDOW(osh, window,
			"access crosses page boundary: addr_pa=" FORMAT_PA " size=%u\n",
			addr_pa, size);
		return UMA_ACCESS_FAIL_PAGE;
	}

	/* ISR moveable window check */
	if (in_isr(osh) && (window->flags & UMA_WINDOW_FLAG_MOVEABLE)) {
		UMA_ERROR_WINDOW(osh, window,
			"cannot access moveable window from ISR context\n");
		return UMA_ACCESS_FAIL_CONTEXT;
	}

#if !defined(DONGLEBUILD)
	ASSERT(window->mapping != NULL);
	ASSERT(window->mapping->ops != NULL);

	/* Check mapping initialization */
	if (!window->mapping->ops->is_initialized(window->mapping)) {
		UMA_ERROR_WINDOW(osh, window, "access to uninitialized mapping\n");
		return UMA_ACCESS_FAIL_MAPPING;
	}

	/* Validate mapping-specific constraints */
	error = window->mapping->ops->validate_access(window->uma_info,
		window->mapping, addr_pa, size, window->flags);
	if (error != UMA_ACCESS_OK) {
		return error;
	}
#endif /* !DONGLEBUILD */

	return UMA_ACCESS_OK;
}

/**
 * Convert access error code to descriptive string.
 *
 * @param error		Access error, @ref uma_access_error_t.
 * @return		Pointer to error string.
 */
const char*
uma_access_error_to_string(uma_access_error_t error)
{
	switch (error) {
		case UMA_ACCESS_OK:			return "no_error";
		case UMA_ACCESS_FAIL_ALIGN_WINDOW:	return "window_alignment_error";
		case UMA_ACCESS_FAIL_ALIGN_ACCESS:	return "access_alignment_error";
		case UMA_ACCESS_FAIL_RANGE:		return "window_range_error";
		case UMA_ACCESS_FAIL_PAGE:		return "page_boundary_error";
		case UMA_ACCESS_FAIL_CONTEXT:		return "isr_context_error";
		case UMA_ACCESS_FAIL_OPERATION:		return "invalid_operation";
		case UMA_ACCESS_FAIL_MAPPING:		return "mapping_error";
		case UMA_ACCESS_FAIL_BAR_CONFIG:	return "bar_config_error";
		case UMA_ACCESS_FAIL_SIZE_ZERO:		return "size_zero";
		case UMA_ACCESS_FAIL_ADDRESS_NULL:	return "null_pointer";
		case UMA_ACCESS_FAIL_ADDRESS_LOW:	return "address_too_low";
		case UMA_ACCESS_FAIL_ADDRESS_HIGH:	return "address_too_high";
		case UMA_ACCESS_FAIL_ADDRESS_OVERFLOW:	return "address_overflow";
		case UMA_ACCESS_FAIL_ADDRESS_INVALID:	return "address_invalid";
		default:				return "unknown_error";
	}
}

// #endregion

// #region Register dumping

/**
 * Dump a set of registers.
 *
 * This function dumps a set of registers with proper formatting and supports all UMA addressing
 * modes to specify register addresses. Register addresses can be specified as NULL (for virtual
 * addressing mode) or -1 (for physical and window addressing modes) to automatically calculate
 * the address from the previous entry and register size (determined from window word size).
 *
 * All register values are displayed in standard big-endian hex format (CPU-independent).
 *
 * **Addressing modes:**
 * - UMA_ADDR_TYPE_VA: Uses virtual addresses (uma_va_t)
 * - UMA_ADDR_TYPE_PA: Uses physical addresses (uma_pa_t)
 * - UMA_ADDR_TYPE_WA: Uses window addresses/offsets (uint32)
 * - For type-safe named addressing, use UMA_ADDR_TYPE_WA mode with OFFSETOF().
 *
 * An optional print callback function can be specified for custom formatting of register values.
 * This function will be called for each register entry. If no callback function is specified, the
 * default table format will be used.
 *
 * The set of registers to dump must be specified in a @ref uma_register_set_t array, and the
 * array should be terminated with a {NULL, {0}} entry.
 *
 * Examples:
 *
 * // Virtual addressing
 * uma_register_set_t va_set[] = {
 *     { "CFG",    .addr.addr_va = &regs->cfg },
 *     { "CTL",    .addr.addr_va = NULL },
 *     { "STATUS", .addr.addr.va = NULL },
 *     { NULL, {0} }
 * };
 * uma_dump_registers_va(window, va_set, uma_dump_register_header_table_format, buf);
 *
 * // Physical addressing
 * uma_register_set_t pa_set[] = {
 *     { "CFG",    .addr.addr_pa = 0x28000000 },
 *     { "CTL",    .addr.addr_pa = -1 },
 *     { "STATUS", .addr.addr.pa = -1 },
 *     { NULL, {0} }
 * };
 * uma_dump_registers_pa(window, pa_set, uma_dump_register_header_table_format, buf);
 *
 * // Window addressing (offsets)
 * uma_register_set_t wa_set[] = {
 *     { "CFG",    .addr.addr_wa = 0 },
 *     { "CTL",    .addr.addr_wa = -1 },
 *     { "STATUS", .addr.addr.wa = -1 },
 *     { NULL, {0} }
 * };
 * uma_dump_registers_wa(window, wa_set, uma_dump_register_header_table_format, buf);
 *
 * // Named addressing (type-safe, using WA mode with OFFSETOF)
 * uma_register_set_t named_set[] = {
 *     { "CFG",    .addr.addr_wa = OFFSETOF(my_regs_t, cfg) },
 *     { "CTL",    .addr.addr_wa = OFFSETOF(my_regs_t, ctl) },
 *     { "STATUS", .addr.addr.wa = OFFSETOF(my_regs_t, status_field) },
 *     { NULL, {0} }
 * };
 * uma_dump_registers_wa(window, named_set, uma_dump_register_header_table_format, buf);
 *
 * @param window		Pointer to UMA window structure.
 * @param addr_type		Addressing mode, @ref uma_addr_type_t.
 * @param set			Array of register set entries, terminated with {NULL, {0}}.
 * @param dump_register_fn	Callback function for printing each register entry, or NULL to use
 *				default table format.
 * @param buf			Pointer to output buffer, or NULL to print directly to console.
 */
void
uma_dump_registers(uma_window_t *window, uma_addr_type_t addr_type, const uma_register_set_t *set,
	uma_dump_register_fn_t dump_register_fn, struct bcmstrbuf *buf)
{
	const uma_register_set_t *entry = set;
	uma_pa_t addr_pa = 0, prev_addr_pa = 0;
	uma_va_t addr_va = NULL;
	uint32 addr_wa = 0, value = 0;
	uint index = 0;

	ASSERT(UMA_WINDOW_VALID(window));
	ASSERT(set != NULL);

	/* Use standard print function if not provided */
	if (dump_register_fn == NULL) {
		dump_register_fn = uma_dump_register_table_format;
	}

	/* Iterate over register set */
	while (entry->name != NULL) {
		/* Calculate physical address based on mode and window base */
		if (addr_type == UMA_ADDR_TYPE_VA) {
			addr_va = entry->addr.va;
			if (addr_va == NULL) {
				ASSERT(index);
				addr_pa = uma_offset_pa(prev_addr_pa, window->word_size);
				addr_va = uma_window_pa_to_va(window, addr_pa);
			} else {
				addr_pa = uma_window_va_to_pa(window, addr_va);
			}
			addr_wa = uma_window_pa_to_wa(window, addr_pa);
		} else if (addr_type == UMA_ADDR_TYPE_PA) {
			addr_pa = entry->addr.pa;
			if (addr_pa == -1) {
				ASSERT(index);
				addr_pa = uma_offset_pa(prev_addr_pa, window->word_size);
			}
			addr_va = uma_window_pa_to_va(window, addr_pa);
			addr_wa = uma_window_pa_to_wa(window, addr_pa);
		} else { /* UMA_ADDR_TYPE_WA */
			addr_wa = entry->addr.wa;
			if (addr_wa == -1) {
				ASSERT(index);
				addr_pa = uma_offset_pa(prev_addr_pa, window->word_size);
				addr_wa = uma_window_pa_to_wa(window, addr_pa);
			} else {
				addr_pa = uma_window_wa_to_pa(window, addr_wa);
			}
			addr_va = uma_window_pa_to_va(window, addr_pa);
		}

		prev_addr_pa = addr_pa;

		if (window->word_size == 2) {
			value = uma_read16_internal(window, addr_pa, btrace_get_caller());
		} else {
			value = uma_read32_internal(window, addr_pa, btrace_get_caller());
		}

		/* We are always providing 32-bit values to the print function, which should handle
		 * correct display based on window->word_size.
		 */
		(*dump_register_fn)(window, index, addr_va, addr_pa, addr_wa,
			entry->name, value, buf);

		entry++;
		index = entry->name ? index + 1 : -1;
	}
}

/**
 * Standard register print function for values-only format.
 *
 * This register entry printing function should be used with @ref uma_dump_registers.
 * Also @ref uma_dump_register_fn_t.
 */
void
uma_dump_register_values_only_format(uma_window_t *window, uint index, uma_va_t addr_va,
	uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value, struct bcmstrbuf *buf)
{
	if (window->word_size == 2) {
		bcm_bprintf(buf, "0x%04x\n", value);
	} else {
		bcm_bprintf(buf, "0x%08x\n", value);
	}
}

/**
 * Standard register print function for condensed format.
 *
 * This register entry printing function should be used with @ref uma_dump_registers.
 * Also @ref uma_dump_register_fn_t.
 */
void
uma_dump_register_condensed_format(uma_window_t *window, uint index, uma_va_t addr_va,
	uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value, struct bcmstrbuf *buf)
{
	bcm_bprintf(buf, "%s:0x%x ", name, value);
	if (index == -1 || !(index % 8)) {
		bcm_bprintf(buf, "\n");
	}
}

/**
 * Standard register print function for the headerless table format.
 *
 * This register entry printing function should be used with @ref uma_dump_registers.
 * Also @ref uma_dump_register_fn_t.
 */
void
uma_dump_register_headerless_table_format(uma_window_t *window, uint index, uma_va_t addr_va,
	uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value, struct bcmstrbuf *buf)
{
	if (window->word_size == 2) {
		bcm_bprintf(buf, "    0x%04x %10u %s\n", value, value, name);
	} else {
		bcm_bprintf(buf, "0x%08x %10u %s\n", value, value, name);
	}
}

/**
 * Standard register print function for the full table format.
 *
 * This register entry printing function should be used with @ref uma_dump_registers.
 * Also @ref uma_dump_register_fn_t.
 */
void
uma_dump_register_table_format(uma_window_t *window, uint index, uma_va_t addr_va,
	uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value, struct bcmstrbuf *buf)
{
	if (index == 0) {
		bcm_bprintf(buf, "%10s %10s %s\n", "HEX_VAL", "DEC_VAL", "NAME");
	}

	uma_dump_register_headerless_table_format(window, index, addr_va, addr_pa, addr_wa,
		name, value, buf);
}

/**
 * Standard register print function for the headerless table format.
 *
 * This register entry printing function should be used with @ref uma_dump_registers.
 * Also @ref uma_dump_register_fn_t.
 */
void
uma_dump_register_headerless_full_table_format(uma_window_t *window, uint index,
	uma_va_t addr_va, uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value,
	struct bcmstrbuf *buf)
{
	if (window->word_size == 2) {
		bcm_bprintf(buf, "0x%08x " FORMAT_PTR " " FORMAT_PA "     0x%04x %10u %s\n",
			addr_wa, addr_va, addr_pa, value, value, name);
	} else {
		bcm_bprintf(buf, "0x%08x " FORMAT_PTR " " FORMAT_PA " 0x%08x %10u %s\n",
			addr_wa, addr_va, addr_pa, value, value, name);
	}
}

/**
 * Standard register print function for the full table format.
 *
 * This register entry printing function should be used with @ref uma_dump_registers.
 * Also @ref uma_dump_register_fn_t.
 */
void
uma_dump_register_full_table_format(uma_window_t *window, uint index, uma_va_t addr_va,
	uma_pa_t addr_pa, uint32 addr_wa, const char *name, uint32 value, struct bcmstrbuf *buf)
{
	if (index == 0) {
		bcm_bprintf(buf, "%10s " HEADER_PTR " %10s %10s %10s %s\n",
			"ADDR_WA", "ADDR_VA", "ADDR_PA", "HEX_VAL", "DEC_VAL", "NAME");
	}

	uma_dump_register_headerless_full_table_format(window, index, addr_va, addr_pa, addr_wa,
		name, value, buf);
}

/**
 * Dump window information.
 *
 * @param window	Pointer to UMA window structure.
 * @param buf		Pointer to output buffer, or NULL to print directly to console.
 */
void
uma_dump_window(uma_window_t *window, struct bcmstrbuf *buf)
{
	bcm_bprintf(buf,
		"window:%s addr_va:" FORMAT_VA " addr_pa:" FORMAT_PA " size:0x%x word_size:%u\n",
		window->id, uma_window_get_va(window, 0), uma_window_get_pa(window, 0),
		window->size, window->word_size);
#if !defined(DONGLEBUILD)
	bcm_bprintf(buf,
		"\tusing mapping addr_pa:" FORMAT_PA " addr_va:" FORMAT_VA " size:0x%x "
		"pcie_window:%u refcount:%u moveable:%u\n",
		window->mapping->addr_pa, window->mapping->addr_va,
		uma_mapping_get_size(window->mapping), window->mapping->pcie_window,
		window->mapping->refcount, window->mapping->moveable);
#endif /* !DONGLEBUILD */
}

// #endregion

// #region Memory access operations

/**
 * Read a 16-bit register.
 *
 * @note For internal use, in most cases one should use @ref uma_read16_pa for physical addresses,
 * @ref uma_read16_va for virtual addresses, or @ref uma_read16_wa for window addresses.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 * @return		Register value.
 */
uint16
uma_read16_internal(uma_window_t *window, uma_pa_t addr_pa, btrace_id_t caller_id)
{
	uint16 value = 0;
	uma_access_result_t result;

	ASSERT(UMA_WINDOW_VALID(window));

	result = uma_prepare_access(window, addr_pa, sizeof(value), UMA_OP_READ, 0, caller_id);
	if (result.addr_va == NULL) {
		ASSERT(0);
		return 0;
	}

	if (uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_PRE_READ)) {
		value = UMA_READ16(result.addr_va);
		uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_POST_READ);
	}

	UMA_RW(window->uma_info->osh, window,
		"read16 addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA " value=0x%08x\n",
		addr_pa, result.addr_va, value);

	if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(window->uma_info->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_READ16,
			btrace_get_id(window), btrace_get_arg(result.addr_va),
			btrace_get_arg(addr_pa), value, btrace_get_caller_ex(caller_id));
	}

	return value;
}

/**
 * Read a 32-bit register.
 *
 * @note For internal use, in most cases one should use @ref uma_read32_pa for physical addresses,
 * @ref uma_read32_va for virtual addresses, or @ref uma_read32_wa for window addresses.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 * @return		Register value.
 */
uint32
uma_read32_internal(uma_window_t *window, uma_pa_t addr_pa, btrace_id_t caller_id)
{
	uint32 value = 0;
	uma_access_result_t result;

	ASSERT(UMA_WINDOW_VALID(window));

	result = uma_prepare_access(window, addr_pa, sizeof(value), UMA_OP_READ, 0, caller_id);
	if (result.addr_va == NULL) {
		ASSERT(0);
		return 0;
	}

	if (uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_PRE_READ)) {
		value = UMA_READ32(result.addr_va);
		uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_POST_READ);
	}

	UMA_RW(window->uma_info->osh, window,
		"read32 addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA " value=0x%08x\n",
		addr_pa, result.addr_va, value);

	if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(window->uma_info->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_READ32,
			btrace_get_id(window), btrace_get_arg(result.addr_va),
			btrace_get_arg(addr_pa), value, btrace_get_caller_ex(caller_id));
	}

	return value;
}

/**
 * Read a register range.
 *
 * @note For internal use, in most cases one should use @ref uma_read for physical addresses,
 * @ref uma_read_va for virtual addresses, or @ref uma_read_wa for window addresses.
 *
 * @note Currently register range reads can't cross 4K page boundaries on NIC over PCIe.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address.
 * @param value		Pointer to target buffer.
 * @param size		Number of bytes to read.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_read_internal(uma_window_t *window, uma_pa_t addr_pa, void *value, uint size,
	uint word_size, btrace_id_t caller_id)
{
	uma_access_result_t result;
	uint8 *dst = (uint8*)value;
#if !defined(DONGLEBUILD)
	volatile uint8 *src;
	volatile uint32 *src32;
	uint size_left = size;
#endif /* !DONGLEBUILD */

	ASSERT(UMA_WINDOW_VALID(window));
	ASSERT(value != NULL);
	ASSERT(size > 0);

	result = uma_prepare_access(window, addr_pa, size, UMA_OP_READ, word_size, caller_id);
	if (result.addr_va == NULL) {
		UMA_ERROR_WINDOW(window->uma_info->osh, window,
			"window not initialized or mapping failed\n");
		bzero(value, size);
		ASSERT(0);
		return;
	}

	UMA_RW(window->uma_info->osh, window,
		"read addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA " size=%u\n",
		addr_pa, result.addr_va, size);

	if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(window->uma_info->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_READ,
			btrace_get_id(window), btrace_get_arg(result.addr_va),
			btrace_get_arg(addr_pa), size, btrace_get_caller_ex(caller_id));
	}

	if (uma_run_intercept(window, addr_pa, value, size, UMA_STAGE_PRE_READ)) {
#if defined(DONGLEBUILD)
		/* memcpy_s would add significant overhead for zero benefit (access is checked) */
		/* coverity[dont_call] */
		memcpy(dst, (const void*)(uintptr)result.addr_va, size);
#else /* DONGLEBUILD */
		src = (volatile uint8*)result.addr_va;

		/* Handle unaligned prefix with byte reads */
		while (size_left > 0 && ((unsigned long)src & 0x3)) {
			*dst++ = UMA_READ8(src++);
			size_left--;
		}

		/* Use 32-bit reads for aligned bulk */
		src32 = (volatile uint32*)src;
		while (size_left >= 4) {
			*(uint32*)dst = UMA_READ32(src32++);
			dst  += 4;
			size_left -= 4;
		}

		/* Handle remaining bytes */
		src = (volatile uint8*)src32;
		while (size_left > 0) {
			*dst++ = UMA_READ8(src++);
			size_left--;
		}
#endif /* DONGLEBUILD */

		uma_run_intercept(window, addr_pa, value, size, UMA_STAGE_POST_READ);
	}
}

/**
 * Write a 16-bit register.
 *
 * @note For internal use, in most cases one should use @ref uma_write16_pa for physical addresses,
 * @ref uma_write16_va for virtual addresses, or @ref uma_write16_wa for window addresses.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address.
 * @param value		Value to write.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_write16_internal(uma_window_t *window, uma_pa_t addr_pa, uint16 value,
	btrace_id_t caller_id)
{
	uma_access_result_t result;

	ASSERT(UMA_WINDOW_VALID(window));

	result = uma_prepare_access(window, addr_pa, sizeof(value), UMA_OP_WRITE, 0, caller_id);
	if (result.addr_va == NULL) {
		ASSERT(0);
		return;
	}

	UMA_RW(window->uma_info->osh, window,
		"write16 addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA " value=0x%08x\n",
		addr_pa, result.addr_va, value);

	if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(window->uma_info->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_WRITE16,
			btrace_get_id(window), btrace_get_arg(result.addr_va),
			btrace_get_arg(addr_pa), value, btrace_get_caller_ex(caller_id));
	}

	if (uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_PRE_WRITE)) {
		UMA_WRITE16(result.addr_va, value);
		uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_POST_WRITE);
	}
}

/**
 * Write a 32-bit register.
 *
 * @note For internal use, in most cases one should use @ref uma_write32_pa for physical addresses,
 * @ref uma_write32_va for virtual addresses, or @ref uma_write32_wa for window addresses.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address.
 * @param value		Value to write.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_write32_internal(uma_window_t *window, uma_pa_t addr_pa, uint32 value,
	btrace_id_t caller_id)
{
	uma_access_result_t result;

	ASSERT(UMA_WINDOW_VALID(window));

	result = uma_prepare_access(window, addr_pa, sizeof(value), UMA_OP_WRITE, 0, caller_id);
	if (result.addr_va == NULL) {
		ASSERT(0);
		return;
	}

	UMA_RW(window->uma_info->osh, window,
		"write32 addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA " value=0x%08x\n",
		addr_pa, result.addr_va, value);

	if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(window->uma_info->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_WRITE32,
			btrace_get_id(window), btrace_get_arg(result.addr_va),
			btrace_get_arg(addr_pa), value, btrace_get_caller_ex(caller_id));
	}

	if (uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_PRE_WRITE)) {
		UMA_WRITE32(result.addr_va, value);
		uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_POST_WRITE);
	}
}

/**
 * Read 64-bit register or memory value.
 *
 * Reads a 64-bit value from a register or memory location within a UMA window.
 *
 * @note 64-bit memory access works on all platforms (including 32-bit). 64-bit MMIO is only
 * supported on 64-bit NIC platforms. On 32-bit NIC, 64-bit MMIO operations are not supported.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address of the register or memory location.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 * @return		64-bit value in CPU-native endianness.
 */
uint64
uma_read64_internal(uma_window_t *window, uma_pa_t addr_pa, btrace_id_t caller_id)
{
	uint64 value = 0;
	uma_access_result_t result;

	ASSERT(UMA_WINDOW_VALID(window));

	result = uma_prepare_access(window, addr_pa, sizeof(value), UMA_OP_READ, 0, caller_id);
	if (result.addr_va == NULL) {
		ASSERT(0);
		return 0;
	}

	if (uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_PRE_READ)) {
		value = UMA_READ64(result.addr_va);
		uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_POST_READ);
	}

	UMA_RW(window->uma_info->osh, window,
		"read64 addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA " value=0x%016llx\n",
		addr_pa, result.addr_va, (unsigned long long)value);

	if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(window->uma_info->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_READ64,
			btrace_get_id(window), btrace_get_arg(result.addr_va),
			btrace_get_arg(addr_pa), (uint32)value, btrace_get_caller_ex(caller_id));
	}

	return value;
}

/**
 * Write 64-bit register or memory value.
 *
 * @note 64-bit memory access works on all platforms (including 32-bit). 64-bit MMIO is only
 * supported on 64-bit NIC platforms. On 32-bit NIC, 64-bit MMIO operations are not supported.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address of the register or memory location.
 * @param value		64-bit value in CPU-native endianness.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_write64_internal(uma_window_t *window, uma_pa_t addr_pa, uint64 value,
	btrace_id_t caller_id)
{
	uma_access_result_t result;

	ASSERT(UMA_WINDOW_VALID(window));

	result = uma_prepare_access(window, addr_pa, sizeof(value), UMA_OP_WRITE, 0, caller_id);
	if (result.addr_va == NULL) {
		ASSERT(0);
		return;
	}

	UMA_RW(window->uma_info->osh, window,
		"write64 addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA " value=0x%016llx\n",
		addr_pa, result.addr_va, (unsigned long long)value);

	if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(window->uma_info->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_WRITE64,
			btrace_get_id(window), btrace_get_arg(result.addr_va),
			btrace_get_arg(addr_pa), (uint32)value, btrace_get_caller_ex(caller_id));
	}

	if (uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_PRE_WRITE)) {
		UMA_WRITE64(result.addr_va, value);
		uma_run_intercept(window, addr_pa, &value, sizeof(value), UMA_STAGE_POST_WRITE);
	}
}

/**
 * Write a register range.
 *
 * @note For internal use, in most cases one should use @ref uma_write for physical addresses,
 * @ref uma_write_va for virtual addresses, or @ref uma_write_wa for window addresses.
 * @note Currently register range writes can't cross 4K page boundaries on NIC over PCIe.
 *
 * @param window	Pointer to UMA window structure.
 * @param addr_pa	Physical address.
 * @param value		Pointer to source buffer.
 * @param size		Number of bytes to write.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_write_internal(uma_window_t *window, uma_pa_t addr_pa, void *value, uint size,
	uint word_size, btrace_id_t caller_id)
{
	uma_access_result_t result;
	uint8 *src = (uint8*)value;
#if !defined(DONGLEBUILD)
	volatile uint8 *dst;
	volatile uint32 *dst32;
	uint size_left = size;
#endif /* !DONGLEBUILD */

	ASSERT(UMA_WINDOW_VALID(window));
	ASSERT(value != NULL);
	ASSERT(size > 0);

	result = uma_prepare_access(window, addr_pa, size, UMA_OP_WRITE, 0, caller_id);
	if (result.addr_va == NULL) {
		UMA_ERROR_WINDOW(window->uma_info->osh, window,
			"window not initialized or mapping failed\n");
		ASSERT(0);
		return;
	}

	UMA_RW(window->uma_info->osh, window,
		"write addr_pa=" FORMAT_PA " addr_va=" FORMAT_VA " size=%u\n",
		addr_pa, result.addr_va, size);

	if (window->flags & UMA_WINDOW_FLAG_BTRACE) {
		btrace(window->uma_info->osh, BTRACE_EVT_CAT_UMA, BTRACE_EVT_TYPE_UMA_WRITE,
			btrace_get_id(window), btrace_get_arg(result.addr_va),
			btrace_get_arg(addr_pa), size, btrace_get_caller_ex(caller_id));
	}

	if (uma_run_intercept(window, addr_pa, value, size, UMA_STAGE_PRE_WRITE)) {
#if defined(DONGLEBUILD)
		/* memcpy_s would add significant overhead for zero benefit (access is checked) */
		/* coverity[dont_call] */
		memcpy((void*)(uintptr)result.addr_va, src, size);
#else /* !DONGLEBUILD */
		dst = (volatile uint8*)result.addr_va;

		/* Handle unaligned prefix with byte writes */
		while (size_left > 0 && ((unsigned long)dst & 0x3)) {
			UMA_WRITE8(dst++, *src++);
			size_left--;
		}

		/* Use 32-bit writes for aligned bulk */
		dst32 = (volatile uint32*)dst;
		while (size_left >= 4) {
			UMA_WRITE32(dst32++, *(uint32*)src);
			src += 4;
			size_left -= 4;
		}

		/* Handle remaining bytes */
		dst = (volatile uint8*)dst32;
		while (size_left > 0) {
			UMA_WRITE8(dst++, *src++);
			size_left--;
		}
#endif /* DONGLEBUILD */

		uma_run_intercept(window, addr_pa, value, size, UMA_STAGE_POST_WRITE);
	}
}

/**
 * Read a 16-bit register using the shared window.
 *
 * @note Accesses through the shared window always uses physical addressing.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Physical address.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 * @return		Register value.
 */
uint16
uma_shared_read16_internal(osl_t *osh, uma_pa_t addr_pa, btrace_id_t caller_id)
{
	uma_window_t *window = uma_get_shared_window(osh);

	ASSERT(UMA_WINDOW_VALID(window));

	caller_id = btrace_get_caller_ex(caller_id);
	uma_window_set_internal(window, UMA_ALIGN_TO_PAGE(addr_pa), caller_id);
	return uma_read16_internal(window, addr_pa, caller_id);
}

/**
 * Read a 32-bit register using the shared window.
 *
 * @note Accesses through the shared window always uses physical addressing.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Physical address.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 * @return		Register value.
 */
uint32
uma_shared_read32_internal(osl_t *osh, uma_pa_t addr_pa, btrace_id_t caller_id)
{
	uma_window_t *window = uma_get_shared_window(osh);

	ASSERT(UMA_WINDOW_VALID(window));

	caller_id = btrace_get_caller_ex(caller_id);
	uma_window_set_internal(window, UMA_ALIGN_TO_PAGE(addr_pa), caller_id);
	return uma_read32_internal(window, addr_pa, caller_id);
}

/**
 * Read a 64-bit register using the shared window.
 *
 * @note Accesses through the shared window always uses physical addressing.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Physical address.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 * @return		Register value.
 */
uint64
uma_shared_read64_internal(osl_t *osh, uma_pa_t addr_pa, btrace_id_t caller_id)
{
	uma_window_t *window = uma_get_shared_window(osh);

	ASSERT(UMA_WINDOW_VALID(window));

	caller_id = btrace_get_caller_ex(caller_id);
	uma_window_set_internal(window, UMA_ALIGN_TO_PAGE(addr_pa), caller_id);
	return uma_read64_internal(window, addr_pa, caller_id);
}

/**
 * Read a register range using the shared window.
 *
 * @note Accesses through the shared window always uses physical addressing.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Physical address.
 * @param value		Pointer to target buffer.
 * @param size		Number of bytes to read.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_shared_read_internal(osl_t *osh, uma_pa_t addr_pa, void *value, uint size,
	btrace_id_t caller_id)
{
	uma_window_t *window = uma_get_shared_window(osh);

	ASSERT(UMA_WINDOW_VALID(window));

	caller_id = btrace_get_caller_ex(caller_id);
	uma_window_set_internal(window, UMA_ALIGN_TO_PAGE(addr_pa), caller_id);
	return uma_read_internal(window, addr_pa, value, size, 0, caller_id);
}

/**
 * Write a 16-bit register using the shared window.
 *
 * @note Accesses through the shared window always uses physical addressing.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Physical address.
 * @param value		Value to write.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_shared_write16_internal(osl_t *osh, uma_pa_t addr_pa, uint16 value, btrace_id_t caller_id)
{
	uma_window_t *window = uma_get_shared_window(osh);

	ASSERT(UMA_WINDOW_VALID(window));

	caller_id = btrace_get_caller_ex(caller_id);
	uma_window_set_internal(window, UMA_ALIGN_TO_PAGE(addr_pa), caller_id);
	uma_write16_internal(window, addr_pa, value, caller_id);
}

/**
 * Write a 32-bit register using the shared window.
 *
 * @note Accesses through the shared window always uses physical addressing.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Physical address.
 * @param value		Value to write.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_shared_write32_internal(osl_t *osh, uma_pa_t addr_pa, uint32 value, btrace_id_t caller_id)
{
	uma_window_t *window = uma_get_shared_window(osh);

	ASSERT(UMA_WINDOW_VALID(window));

	caller_id = btrace_get_caller_ex(caller_id);
	uma_window_set_internal(window, UMA_ALIGN_TO_PAGE(addr_pa), caller_id);
	uma_write32_internal(window, addr_pa, value, caller_id);
}

/**
 * Write a 64-bit register using the shared window.
 *
 * @note Accesses through the shared window always uses physical addressing.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Physical address.
 * @param value		Value to write.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_shared_write64_internal(osl_t *osh, uma_pa_t addr_pa, uint64 value, btrace_id_t caller_id)
{
	uma_window_t *window = uma_get_shared_window(osh);

	ASSERT(UMA_WINDOW_VALID(window));

	caller_id = btrace_get_caller_ex(caller_id);
	uma_window_set_internal(window, UMA_ALIGN_TO_PAGE(addr_pa), caller_id);
	uma_write64_internal(window, addr_pa, value, caller_id);
}

/**
 * Write a register range using the shared window.
 *
 * @note Accesses through the shared window always uses physical addressing.
 *
 * @param osh		Pointer to OS handle.
 * @param addr_pa	Physical address.
 * @param value		Pointer to source buffer.
 * @param size		Number of bytes to write.
 * @param caller_id	Caller identifier, or 0 if unspecified.
 */
void
uma_shared_write_internal(osl_t *osh, uma_pa_t addr_pa, void *value, uint size,
	btrace_id_t caller_id)
{
	uma_window_t *window = uma_get_shared_window(osh);

	ASSERT(UMA_WINDOW_VALID(window));

	caller_id = btrace_get_caller_ex(caller_id);
	uma_window_set_internal(window, UMA_ALIGN_TO_PAGE(addr_pa), caller_id);
	uma_write_internal(window, addr_pa, value, size, 0, caller_id);
}

// #endregion

// #region Spinwait operations

/**
 * Generic UMA spinwait function with user-defined exit condition callback.
 *
 * This function provides a flexible spinwait mechanism that allows user-defined callbacks to
 * implement complex exit conditions. This function provides maximum flexibility for
 * single-register access patterns, this function allows the callback to perform arbitrary
 * operations during each iteration of the polling loop.
 *
 * The callback function has full access to the UMA window and can:
 * - Read multiple registers
 * - Perform complex calculations
 * - Maintain state between iterations
 * - Return custom values via the cbdata parameter itself
 *
 * This function is specifically designed for cases where the standard single-register spinwait
 * macros are insufficient for complex polling requirements.
 *
 * @param window	Pointer to UMA window structure
 * @param callback	User-defined callback function that determines exit condition
 * @param cbdata	Opaque user data passed to callback function (also carries output)
 * @param timeout_us	Timeout in microseconds
 * @return		TRUE if callback returned TRUE (condition met), FALSE if timeout
 */
bool
uma_spinwait32_generic(uma_window_t *window, uma_spinwait32_generic_callback_fn_t callback,
	void *cbdata, uint timeout_us)
{
	uint32 start_time = OSL_SYSUPTIME_US();

	ASSERT(UMA_WINDOW_VALID(window));
	ASSERT(callback);
	ASSERT(timeout_us != 0);

	/* Poll until timeout or exit condition met */
	while (TRUE) {
		/* Check exit condition via callback */
		if (callback(window, cbdata)) {
			return TRUE;
		}

		/* Check timeout */
		if (OSL_SYSUPTIME_US() - start_time >= timeout_us) {
			return FALSE;
		}

		OSL_DELAY(10);
	}
}

/**
 * Generic callback function for single-register equality checks using physical addressing (PA).
 *
 * This callback implements a standard equality check for a single register. The register
 * address is specified as a physical address offset within the UMA window.
 *
 * @param window	UMA window pointer for register access
 * @param cbdata	Pointer to uma_spinwait32_compare_data_pa_t structure
 * @return		TRUE if (register_value & mask) == compare_value, FALSE otherwise
 */
bool
uma_spinwait32_callback_generic_eq_pa(uma_window_t *window, void *cbdata)
{
	uma_spinwait32_compare_data_pa_t *data = (uma_spinwait32_compare_data_pa_t*)cbdata;

	data->common.last_value = uma_read32_pa(window, data->addr_pa);
	return ((data->common.last_value & data->common.mask) == data->common.compare_value);
}

/**
 * Generic callback function for single-register inequality checks using physical addressing (PA).
 *
 * This callback implements a standard inequality check for a single register. The register
 * address is specified as a physical address offset within the UMA window.
 *
 * @param window		UMA window pointer for register access
 * @param cbdata		Pointer to uma_spinwait32_compare_data_pa_t structure
 * @return			TRUE if (register_value & mask) != compare_value, FALSE otherwise
 */
bool
uma_spinwait32_callback_generic_ne_pa(uma_window_t *window, void *cbdata)
{
	uma_spinwait32_compare_data_pa_t *data = (uma_spinwait32_compare_data_pa_t *)cbdata;

	data->common.last_value = uma_read32_pa(window, data->addr_pa);
	return ((data->common.last_value & data->common.mask) != data->common.compare_value);
}

// #endregion
