/*
 * Generic Broadcom PCIE DMA engine SW interface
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
 * $Id: pciedev_dma.h $
 */

#ifndef _PCIEDEV_NONDP_H_
#define _PCIEDEV_NONDP_H_

/**
* The nondp (HWA disabled) functions
*/
#ifdef BCMPCIE_DMA0
typedef struct flowring_s flowring_t;
struct dngl_bus;
struct msgring_s;
typedef struct msgring_s msgring_t;
struct pcie_dma_queue;
typedef struct pcie_dma_queue dma_queue_t;
struct pcie_dma_item_info;
typedef struct pcie_dma_item_info dma_item_info_t;

#ifndef HWA_TXPOST_BUILD
extern int pciedev_v2r_fetch_packets(struct dngl_bus *pciedev,
	flowring_t *flow_ring, uint16 v2r_request, bool sqs_force);
extern bool pciedev_read_rxpost_submit_host_buffer(struct dngl_bus *pciedev);
#endif /* !HWA_TXPOST_BUILD */

/* Common dma functions call by ddma and idma */
extern void pciedev_process_tx_payload(struct dngl_bus *pciedev);

extern void pciedev_xmit_txstatus(struct dngl_bus *pciedev);
extern int pciedev_queue_txstatus(struct dngl_bus *pciedev, uint32 pktid,
	uint8 ifindx, uint16 ringid, uint16 txstatus);
extern void pciedev_xmit_rxcomplete(struct dngl_bus *pciedev);
extern bool pciedev_resource_avail_check(struct dngl_bus *pciedev, msgring_t *msgbuf);
extern void pciedev_queue_rxcomplete_msgring(struct dngl_bus *pciedev, msgring_t *ring);

extern uint32 pciedev_handler_dma_h2d0(uint32 intstatus, void *cbdata);
extern uint32 pciedev_handler_dma_d2h0(uint32 intstatus, void *cbdata);
extern void pciedev_enqueue_dma_info(dma_queue_t *dmaq, uint16 msglen, uint8 msgtype,
	uint8 flags, msgring_t *ring, uint32 addr, uint32 haddr);
extern dma_item_info_t *pciedev_dequeue_dma_info(dma_queue_t *dmaq);

extern int pciedev_ddma_setup(struct dngl_bus *pciedev);
extern void pciedev_ddma_cleanup(struct dngl_bus *pciedev);
extern int pciedev_ddma_init(struct dngl_bus *pciedev);
extern void pciedev_ddma_halt(struct dngl_bus *pciedev);
extern bool pciedev_ddma_dmaxfer_active(struct dngl_bus *pciedev);

extern int BCMATTACHFN(pciedev_ddma_bind_pcie_ipc)(struct dngl_bus *pciedev);
extern int pciedev_ddma_link_pcie_ipc(struct dngl_bus *pciedev);

extern bool pciedev_d2h_dma_taking_too_long(struct dngl_bus *pciedev,
	uint32 now, uint32 *rw_ind);
extern bool pciedev_h2d_dma_taking_too_long(struct dngl_bus *pciedev,
	uint32 now, uint32 *rw_ind);
void pciedev_dma_stall_reg_collect(struct dngl_bus *pciedev,
	bool h2d, uint32 *pcie_config_regs, int size);

extern void pciedev_rxcpl_commit_pend_itmes(struct dngl_bus *pciedev, int lazy);
extern void pciedev_glom_timer_init(struct dngl_bus *pciedev);
#define PCIEDEV_RXCPL_GLOM_TIMER_INIT(pciedev) \
	pciedev_glom_timer_init(pciedev)
#endif /* !BCMPCIE_DMA0 */

#endif	/* _PCIEDEV_NONDP_H_ */
