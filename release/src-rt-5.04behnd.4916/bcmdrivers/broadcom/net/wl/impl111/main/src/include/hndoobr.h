/*
 * HND OOBR interface header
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
 * <<Broadcom-WL-IPTag/Dual:>>
 * $Id: $
 */

#ifndef _hndoobr_h_
#define _hndoobr_h_

#include <typedefs.h>
#include <siutils.h>

/* for 'srcpidx' of hnd_oobr_get_intr_config() */
#define HND_CORE_MAIN_INTR	0
#define HND_CORE_ALT_INTR	1

typedef enum {
	HND_OOBR_DUMP_PRINT,
	HND_OOBR_DUMP_GET_SIZE,
	HND_OOBR_DUMP_IN_BUF
} hnd_oobr_dump_op_t;

uint32 hnd_oobr_get_clkpwrreq(si_t *sih, uint coreid);
uint32 hnd_oobr_get_intstatus(si_t *sih);
int hnd_oobr_get_intr_config(si_t *sih, uint srccidx, uint srcpidx, uint dstcidx, uint *dstpidx);
int hnd_oobr_get_intr_config_arm(si_t *sih, uint srccidx, uint srcpidx);
int hnd_oobr_set_intr_src(si_t *sih, uint dstcidx, uint dstpidx, uint intrnum);
void hnd_oobr_init(si_t *sih);
uint32 hnd_oobr_dump_op(si_t *sih, uchar *p, hnd_oobr_dump_op_t op);

#define OOBR_INVALID_PORT       0xFFu

/* per core source/dest sel reg */
#define OOBR_INTR_PER_CONFREG           4u           /* 4 interrupts per configure reg */
#define OOBR_INTR_NUM_MASK              0x7Fu
#define OOBR_INTR_EN                    0x80u
/* per core config reg */
#define OOBR_CORECNF_OUTPUT_MASK        0x0000FF00u
#define OOBR_CORECNF_OUTPUT_SHIFT       8u
#define OOBR_CORECNF_INPUT_MASK         0x00FF0000u
#define OOBR_CORECNF_INPUT_SHIFT        16u

#define OOBR_EXT_RSRC_REQ_PERCORE_OFFSET 0x34u
#define OOBR_EXT_RSRC_OFFSET 0x100u
#define OOBR_EXT_RSRC_SHIFT 7u
#define OOBR_EXT_RSRC_REQ_ADDR(oodr_base, core_idx) (uint32)((uintptr)(oodr_base) +\
	 OOBR_EXT_RSRC_OFFSET + ((core_idx) << OOBR_EXT_RSRC_SHIFT) +\
	 OOBR_EXT_RSRC_REQ_PERCORE_OFFSET)

typedef volatile struct hndoobr_percore_reg {
	uint32 sourcesel[OOBR_INTR_PER_CONFREG];        /* 0x00 - 0x0c */
	uint32 destsel[OOBR_INTR_PER_CONFREG];          /* 0x10 - 0x1c */
	uint32 reserved[4];
	uint32 clkpwrreq;                               /* 0x30 */
	uint32 extrsrcreq;                              /* 0x34 */
	uint32 config;                                  /* 0x38 */
	uint32 reserved1[17];                           /* 0x3c to 0x7c */
} hndoobr_percore_reg_t;

/* capability reg */
#define OOBR_CAP_CORECNT_SHIFT		0
#define OOBR_CAP_CORECNT_MASK \
	(0x1f << OOBR_CAP_CORECNT_SHIFT)
#define OOBR_CAP_MAX_INT2CORE_3_0_SHIFT	20
#define OOBR_CAP_MAX_INT2CORE_3_0_MASK \
	(0xf << OOBR_CAP_MAX_INT2CORE_3_0_SHIFT)
#define OOBR_CAP_MAX_INT2CORE_3_0_BITS	4

#define OOBR_MAX_INT_PER_REG				4u

#define HWA_TOP_HWAHWCAP2_HWABLKSPRESENT_SHIFT      0
#define HWA_TOP_HWAHWCAP2_HWABLKSPRESENT_MASK \
	(0x3ff << HWA_TOP_HWAHWCAP2_HWABLKSPRESENT_SHIFT)

/* capability2 reg */
#define OOBR_CAP2_MAX_INT2CORE_4_SHIFT	11
#define OOBR_CAP2_MAX_INT2CORE_4_MASK \
	(0x1 << OOBR_CAP2_MAX_INT2CORE_4_SHIFT)

/* CoreNConfig reg */
#define OOBR_PERCORE_CORENCONFIG_INTOUTPUTS_MASK	0x0000FF00u
#define OOBR_PERCORE_CORENCONFIG_INTOUTPUTS_SHIFT	8u

typedef volatile struct hndoobr_reg {
	uint32 capability;                      /* 0x00 - 0x03 */
	uint32 capability2;                     /* 0x04 - 0x07 */
	uint32 reserved[2];
	uint32 intstatus[4];                    /* 0x10 - 0x1c */
	uint32 reserved1[4];                    /* 0x20 - 0x2c */
	uint32 topintdestsel[4];                /* 0x30 - 0x3c */
	uint32 topextrsrcmap[4];                /* 0x40 - 0x4c */
	uint32 reserved2[44];                   /* 0x50 - 0xfc */
	hndoobr_percore_reg_t percore_reg[1];   /* 0x100 */
} hndoobr_reg_t;

/*
 * Top2 OOBR Resource
 */
#define PTM_CLKREQ_PMU_RSRC		15

#endif /* _hndoobr_h_ */
