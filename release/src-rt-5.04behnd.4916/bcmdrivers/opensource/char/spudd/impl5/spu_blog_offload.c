/*
<:copyright-BRCM:2020:GPL/GPL:spu

   Copyright (c) 2020 Broadcom 
   All Rights Reserved

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License, version 2, as published by
the Free Software Foundation (the "GPL").

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.


A copy of the GPL is available at http://www.broadcom.com/licenses/GPLv2.php, or by
writing to the Free Software Foundation, Inc., 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.

:>
*/

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/crypto.h>
#include <linux/types.h>
#include <linux/kthread.h>
#include <crypto/algapi.h>
#include <linux/rtnetlink.h>
#include <crypto/aead.h>
#include <crypto/authenc.h>
#include <crypto/aes.h>
#include <crypto/des.h>
#include <crypto/md5.h>
#include <crypto/scatterwalk.h>
#include <linux/skbuff.h>
#include <linux/nbuff.h>
#include <linux/ip.h>
#include <linux/if_arp.h>
#include <net/xfrm.h>
#include <net/dst.h>
#include <linux/bcm_version_compat.h>
#include <pktHdr.h>
#include <linux/platform_device.h>
#include "spu.h"
#include "cipher.h"
#include "util.h"
#include "linux/nbuff_types.h"
#include "linux/bcm_netdevice.h"
#include "spu_blog.h"
#include "linux/bcm_log.h"
#include <linux/timer.h>

static spinlock_t spu_blog_offload_lock;
#define SESSION_ALLOCATED	0x1
#define SESSION_DEFINED		0x2

struct spu_blog_offload_session {
	atomic_t taken;
	atomic_t ref_count;
	atomic_t tun_id_map;
	atomic_t evict;
	atomic_t evict_rdy;
	atomic_t hdr_info;
	unsigned long evict_time;
	union {
		struct sec_path *sp;
		struct dst_entry *dst_p;
		void * ptr;
	};
	struct bcmspu_offload_parm parm;

	struct spu_offload_tracker last_update;
};

/* platform specific session memory is managed separatedly */
struct spu_offload_state {
	int next_ds;
	int next_us;
	atomic_t num_us;
	atomic_t num_ds;

	struct spu_blog_offload_session  sessions[MAX_SPU_OFFLOAD_SESSIONS];
};

static struct spu_offload_state state_g;

#define SPU_WAKEUP_EVICTHDL() do { \
		wake_up_interruptible(&state_g.evict_wqh); \
	} while (0)

static void spu_update_xfrm_stats(int i, struct xfrm_state *xfrm);

static inline struct iproc_ctx_s *spu_blog_lookup_ctx_byspi(uint32_t spi, int stream)
{
	struct iproc_ctx_s *ctx;
	struct iproc_ctx_s *rctx = NULL;

	read_lock_bh(&iproc_priv.ctxListLock[stream]);
	list_for_each_entry(ctx, &iproc_priv.ctxList[stream], entry) 
	{
		if (ctx->spi == spi)
		{
			rctx = ctx;
			break;
		}
	}
	read_unlock_bh(&iproc_priv.ctxListLock[stream]);
	flow_log("%s spi 0x%08x dir %d rctx %px\n", __func__, spi, stream, rctx);
	return rctx;
}  /* spu_blog_lookup_ctx_byspi() */

static int create_spu_header(uint8_t *hdr_buff, struct iproc_ctx_s *ctx,
			     uint8_t is_encrypt, bool is_esn, uint32_t seq_hi, bool is_transport_mode, bool ipv6)
{
	uint32_t hdr_size = 0;
	struct spu_request_opts req_opts;
	struct spu_cipher_parms cipher_parms;
	struct spu_hash_parms hash_parms;
	struct spu_aead_parms aead_parms;
	struct spu_hw *spu = &iproc_priv.spu;
	struct SPU2_FMD *fmd = (struct SPU2_FMD *)hdr_buff;

	/* fill in the parameters will be used by the accelerator
	 * create the static header for the flow */
	memset(&req_opts, 0, sizeof(req_opts));
	memset(&hash_parms, 0, sizeof(hash_parms));
	memset(&aead_parms, 0, sizeof(aead_parms));
	memset(&cipher_parms, 0, sizeof(cipher_parms));

	req_opts.is_inbound = !is_encrypt; // inboud = DS = decrypt
	req_opts.auth_first = ctx->auth_first;
	req_opts.is_aead = true;
	req_opts.is_esp = ctx->is_esp;
	req_opts.ipsec_esn = is_esn;
	req_opts.seq_hi = seq_hi;

	cipher_parms.alg = ctx->cipher.alg;
	cipher_parms.mode = ctx->cipher.mode;
	cipher_parms.type = ctx->cipher_type;
	cipher_parms.key_buf = ctx->enckey;
	cipher_parms.key_len = ctx->enckeylen;
	cipher_parms.iv_len = ctx->iv_size + ctx->salt_len;

	hash_parms.alg = ctx->auth.alg;
	hash_parms.mode = ctx->auth.mode;
	hash_parms.type = HASH_TYPE_NONE;
	hash_parms.key_buf = (u8 *)ctx->authkey;
	hash_parms.key_len = ctx->authkeylen;
	hash_parms.digestsize = ctx->digestsize;

	if ((ctx->auth.alg == HASH_ALG_SHA224) &&
	    (ctx->authkeylen < SHA224_DIGEST_SIZE))
		hash_parms.key_len = SHA224_DIGEST_SIZE;

	aead_parms.assoc_size = BLOG_ESP_SPI_LEN + BLOG_ESP_SEQNUM_LEN;
	if (ctx->cipher.mode == CIPHER_MODE_CBC) {
		if (is_encrypt == 0) {
			aead_parms.assoc_size += ctx->iv_size;
		} else {
			aead_parms.return_iv = true;
			aead_parms.ret_iv_len = cipher_parms.iv_len & 0xF;
		}
	} else if (ctx->cipher.mode == CIPHER_MODE_GCM) {
		/* iv for GCM is seq number related, include that in the header */
		if (ctx->esn) {
			/* gcm esn seq hi is part of assoc */
			aead_parms.assoc_size += BLOG_ESP_SEQNUM_HI_LEN;
			/* do not return IV for ESN encrypt */
		} else if (is_encrypt) {
			aead_parms.return_iv = true;
			aead_parms.ret_iv_len = ctx->iv_size;
			aead_parms.ret_iv_off = ctx->salt_len;
		}
	}

	aead_parms.iv_len = spu->spu_aead_ivlen(ctx->cipher.mode, ctx->alg->alg.aead.ivsize);

	if (ctx->auth.alg == HASH_ALG_AES)
		hash_parms.type = (enum hash_type)ctx->cipher_type;

	hdr_size = spu->spu_create_request(hdr_buff, &req_opts,
					   &cipher_parms, &hash_parms,
					   &aead_parms, ctx->digestsize + ctx->salt_len);

	fmd->ctrl1 &= ~(SPU2_RETURN_MD);
	if ((is_encrypt == 0) || (ctx->gcm && ctx->esn))
		fmd->ctrl1 &= ~(SPU2_RETURN_AAD2);

	if (is_encrypt) {
		/* when SPU interaction is offloaded,
		 * the SPU HW is used for padding and IV generation as well */

		/* enable padding */
		if (is_transport_mode) {
			fmd->ctrl0 |= (SPU2_CIPH_PAD_EN | ((uint64_t)BLOG_IPPROTO_UDP << SPU2_CIPH_PAD_SHIFT));
		}
		else {
			if (ctx->inner_ipv6)
				fmd->ctrl0 |= (SPU2_CIPH_PAD_EN | ((uint64_t)BLOG_IPPROTO_IPV6 << SPU2_CIPH_PAD_SHIFT));
			else
				fmd->ctrl0 |= (SPU2_CIPH_PAD_EN | ((uint64_t)BLOG_IPPROTO_IPIP << SPU2_CIPH_PAD_SHIFT));
		}
#if defined(CONFIG_BCM_SPU2_MODULO4_SUPPORT)
		if (ctx->blk_size < 8) {
			fmd->ctrl0 |= ((uint64_t)SPU2_CIPH_MODULO_4_PADDING << SPU2_CIPH_PAD_CTL_SHIFT);
		}
#endif

		if (is_esn == false)
			fmd->ctrl0 |= (SPU2_PROSEL_IPSEC << SPU2_PROTO_SEL_SHIFT);

		if (ctx->cipher.mode == CIPHER_MODE_CBC) {
			fmd->ctrl1 |= SPU2_GENIV; 
			fmd->ctrl1 &= ~SPU2_IV_LEN;
		}
	}
	/* for gcm offloading, put the salt after the keys */
	if (ctx->cipher.mode == CIPHER_MODE_GCM) {
		memcpy(&hdr_buff[hdr_size], ctx->salt, ctx->salt_len);
		hdr_size += ctx->salt_len;
	}
	return hdr_size;
}

int spu_offload_get_ds_session_id(uint32_t spi)
{
	struct spu_blog_offload_session *session;
	int i, hdr_size, offload_id, session_id = -1;
	struct iproc_ctx_s *ctx = NULL;
	struct xfrm_state *xfrm = NULL;
	bool is_esn = false;

	if ((flow_offload_enable & (1 << SPU_STREAM_DS)) == 0)
		return -1;

	ctx = spu_blog_lookup_ctx_byspi(spi, SPU_STREAM_DS);
	if (ctx != NULL)
		xfrm = ctx->xfrm;

	if (xfrm == NULL || xfrm->genid || xfrm->km.dying || xfrm->km.state == XFRM_STATE_DEAD ||
	    xfrm->lft.soft_use_expires_seconds || xfrm->lft.hard_use_expires_seconds) {
		flow_log("offload not supported for dying session spi 0x%x\n", spi);
		return -1;
	}

	if (xfrm->props.mode == XFRM_MODE_TRANSPORT && ctx->ipv6) {
		flow_log("offload not supported for IPv6 transport mode\n");
		return -1;
	}

	if (spu_platform_offload_ds_support(xfrm) == 0) {
		flow_log("offload not supported on this platform\n");
		return -1;
	}

	if (xfrm->encap && ctx->ipv6) {
		flow_log("offload not supported for IPv6 esp_over_udp\n");
		return -1;
	}

	if (xfrm->replay_esn && xfrm->replay_esn->replay_window > MAX_REPLAY_WIN_SIZE) {
		flow_log("replay window size cannot fit in offload memory\n");
		return -1;
	}
	/* sanity check, session should not have offloaded yet */
	offload_id = atomic_read(&ctx->offload_id);
	if (offload_id >= 0) {
		flow_log("ds session already offloaded\n");
		session = &state_g.sessions[offload_id];
		if (atomic_read(&session->taken) == SESSION_DEFINED &&
		    session->parm.esp_spi == spi) {
			atomic_set(&session->evict, 0);
			session_id = offload_id;
		}
		return session_id;
	}

	if (atomic_read(&state_g.num_ds) == MAX_SPU_OFFLOAD_SESSIONS/2)
		return -1;

	/* offload a new DS session */
	session = NULL;
	spin_lock_bh (&spu_blog_offload_lock);
	/* bottom half of the sessions are dedicated for DS */
	for (i = 0; i < MAX_SPU_OFFLOAD_SESSIONS/2; i++) {
		if (atomic_read(&state_g.sessions[state_g.next_ds].taken) == 0) {
			session_id = state_g.next_ds;
			session = &state_g.sessions[session_id];
			session->parm.esp_spi = spi;
			session->parm.u8_0 = 0;
			atomic_set(&session->taken, SESSION_ALLOCATED);
			atomic_set(&session->tun_id_map, -1);
			/* make sure the xfrm remain valid while session is offloaded */
			xfrm_state_hold(xfrm);
		}
		state_g.next_ds = (state_g.next_ds + 1) & (MAX_SPU_OFFLOAD_SESSIONS/2 - 1);
		if (session)
			break;
	}
	if (session == NULL) {
		spin_unlock_bh (&spu_blog_offload_lock);
		return -1;
	}

	/* SPU ESN mode does not support GCM */
	if (xfrm->props.flags & XFRM_STATE_ESN) {
		session->parm.is_esn = 1;
		if (!ctx->gcm)
			is_esn = true;
	}

	hdr_size = create_spu_header(session->parm.spu_header, ctx, 0, is_esn, 0, 0, ctx->ipv6);

	if (hdr_size > MAX_SPU_HEADER_SIZE || hdr_size < FMD_SIZE)
		goto exit_clean;

	memset(&session->last_update, 0, sizeof(struct spu_offload_tracker));

	session->parm.key_size = hdr_size - FMD_SIZE;

	if (is_esn)
		session->parm.key_size -= BLOG_ESP_SEQNUM_HI_LEN;
	session->parm.session_id = session_id;

	if (xfrm->lft.soft_byte_limit != XFRM_INF || xfrm->lft.soft_packet_limit != XFRM_INF ||
	    xfrm->lft.hard_byte_limit != XFRM_INF || xfrm->lft.hard_packet_limit != XFRM_INF)
		session->parm.data_limit = 1;

	spin_lock_bh(&xfrm->lock);
	if (xfrm->replay_esn) {
		session->parm.seq_lo = xfrm->replay_esn->seq;
		session->parm.seq_hi = xfrm->replay_esn->seq_hi;
		session->parm.long_bitmap = 1;
	}
	else {
		session->parm.seq_lo = xfrm->replay.seq;
		session->parm.seq_hi = 0;
	}
	session->last_update.lft_pkts = xfrm->curlft.packets;
	session->last_update.lft_bytes = xfrm->curlft.bytes;
	spin_unlock_bh(&xfrm->lock);

	session->last_update.seq_lo = session->parm.seq_lo;
	session->last_update.seq_hi = session->parm.seq_hi;

	session->parm.digest_size = ctx->digestsize;
	session->parm.iv_size = ctx->iv_size;
	session->parm.esp_o_udp = ctx->esp_over_udp;
	if (ctx->cipher.mode == CIPHER_MODE_GCM)
		session->parm.is_gcm = 1;
	session->parm.ipv6 = ctx->ipv6;
	if (ctx->ipv6)
		session->parm.outer_hdr_size = BLOG_IPV6_HDR_LEN;
	else
		session->parm.outer_hdr_size = BLOG_IPV4_HDR_LEN;
	if (ctx->esp_over_udp)
		session->parm.outer_hdr_size += BLOG_UDP_HDR_LEN;

	atomic_set(&session->evict, 0);
	atomic_set(&session->ref_count, 0);
	atomic_set(&session->hdr_info, 1);

	if (spu_platform_offload_ds_session(session_id, xfrm, &session->parm) != 0)
		goto exit_clean;

#if (LINUX_VERSION_CODE < KERNEL_VERSION(5,15,0))
	{
		struct sec_path *sp;
		sp = secpath_dup(NULL); 
		if (!sp) {
			goto exit_clean;
		}
		sp->xvec[sp->len++] = ctx->xfrm;
		session->sp = secpath_get(sp);
	}
#else
	session->ptr = ctx->xfrm;
#endif
	atomic_inc(&state_g.num_ds);
	atomic_set(&ctx->offload_id, session_id);
	atomic_set(&session->taken, SESSION_DEFINED);

	spin_unlock_bh (&spu_blog_offload_lock);
	return session_id;

exit_clean:
	atomic_set(&session->taken, 0);
	session->parm.esp_spi = 0;
	spin_unlock_bh (&spu_blog_offload_lock);
	return -1;
}

void spu_offload_session_evict(struct iproc_ctx_s *ctx)
{
	struct spu_blog_offload_session *session;
	int session_id = atomic_read(&ctx->offload_id);

	/* session is not offloaded */
	if (session_id < 0)
		return;

	session = &state_g.sessions[session_id];

	/* there is already a pending evict */
	if(atomic_read(&session->evict))
		return;

	atomic_inc(&session->evict);
	xfrm_state_put(ctx->xfrm);

	/* not expecting to handle more traffic in offload session */
	atomic_set(&session->taken, 0);
	atomic_set(&session->hdr_info, 0);

	if (ctx->stream == SPU_STREAM_DS) {
		secpath_put(session->sp);
	} else if (session->dst_p) {
		dst_release(session->dst_p);
	}
}

void spu_offload_session_del(int session_id)
{
	struct spu_blog_offload_session *session;

	/* session is not offloaded */
	if (session_id < 0)
		return;

	spin_lock_bh (&spu_blog_offload_lock);
	session = &state_g.sessions[session_id];
	if(atomic_read(&session->evict) == 0) {
		pr_err("session %d evict is not set\n", session_id);
	}

	if(atomic_read(&session->taken)) {
		if(atomic_read(&session->ref_count))
			pr_info("cleaning session %d still with %d flows\n", session_id, atomic_read(&session->ref_count));
#if IS_ENABLED(CONFIG_BCM_FPI)
		if(atomic_read(&session->tun_id_map) != -1) {
			pr_err("session %d spi 0x%x is still mapped to tunnel %d\n", session_id,
				session->parm.esp_spi, atomic_read(&session->tun_id_map));

			spu_platform_offload_tun_map(atomic_read(&session->tun_id_map), 0xFF);
			atomic_set(&session->tun_id_map, -1);
		}
#endif
		spu_platform_offload_free_session(session_id);
	}
	if(session_id >= (MAX_SPU_OFFLOAD_SESSIONS / 2)) {
		atomic_dec(&state_g.num_us);
	}
	else {
		atomic_dec(&state_g.num_ds);
	}

	atomic_set(&session->evict, 0);
	atomic_set(&session->taken, 0);
	atomic_set(&session->hdr_info, 0);

	session->parm.esp_spi = 0;
	session->ptr = NULL;
	spin_unlock_bh (&spu_blog_offload_lock);
}

static int spu_offload_ds_prepend_hdr(struct spu_offload_prephdr_args *a)
{
	struct iproc_ctx_s *ctx = NULL;
	Blog_t *blog_p = a->blog_p;
	struct spu_blog_offload_session *session;
	uint32_t spi;
	int session_id;

	a->prepend_size = 0;
	if (RX_IPV6(blog_p))
		spi = (RX_ESPv6oUDP(blog_p)) ? blog_p->esp_over_udp_spi : _read32_align16((uint16_t *)&blog_p->tupleV6.esp_spi);
	else
		spi = (RX_ESPv4oUDP(blog_p)) ? blog_p->esp_over_udp_spi : _read32_align16((uint16_t *)&blog_p->rx.tuple.esp_spi);

	if (blog_p->spu.offload_ds == 0) {
		pr_info("DS session 0x%x flow not offloaded\n", spi);
		return -1;
	}

	ctx = spu_blog_lookup_ctx_byspi(spi, SPU_STREAM_DS);
	if (ctx == NULL || ctx->xfrm == NULL)
		return -1;

	if (spu_platform_offload_ds_support(ctx->xfrm) == 0)
		return -1;

	session_id = atomic_read(&ctx->offload_id);
	if (session_id < 0) {
		flow_log("ds session 0x%x not offloaded\n", spi);
		return -1;
	}

	session = &state_g.sessions[session_id];
        /* sanity check */
#if IS_ENABLED(CONFIG_BCM_FPI)
	if (blog_p->spu.session_id != atomic_read(&session->tun_id_map)) {
		pr_err("ds tunnel id mismatch, from blog %u actual %d\n",
			blog_p->spu.session_id, atomic_read(&session->tun_id_map));
		return -1;
	}
#else
	if (blog_p->spu.session_id != session_id) {
		pr_err("ds session id mismatch, from blog %u actual %d\n",
			blog_p->spu.session_id, session_id);
		return -1;
	}
#endif
	/* DS flows do not use prepend headers */
	a->prepend_size = 0;

#if IS_ENABLED(CONFIG_BCM_FPI)
	/* special need for FPI, need to get the ivsize from the SPU driver
	 * to avoid the need of FPI accessing the crypto alg details */
	flow_log("%s(): set blog esptx ivsize %d as ctx iv_size %d\n",
			__func__, blog_p->esptx.ivsize, ctx->iv_size);
	blog_p->esptx.ivsize = ctx->iv_size; 
#endif

	blog_p->spu.is_esn = session->parm.is_esn;
	if (session->parm.is_esn && session->parm.is_gcm)
		blog_p->spu.gcm_esn = 1;

	return 0;
}


static int spu_offload_us_prepend_hdr(struct spu_offload_prephdr_args *a)
{
	struct iproc_ctx_s *ctx = NULL;
	struct spu_blog_offload_session *session;
	Blog_t *blog_p = a->blog_p;
	uint32_t spi;
	int session_id;
	uint8_t ttl_hop;

	if (TX_IPV6_DEL(blog_p)) {
		/* IPv6 IPsec tunnel */
		spi = (TX_ESPoUDP(blog_p)) ? blog_p->esp_over_udp_spi : _read32_align16((uint16_t *)&blog_p->esp6tx_tuple_p->esp_spi);
		ttl_hop = blog_p->esp6tx_tuple_p->tx_hop_limit;
	} else {
		/* IPv4 IPsec tunnel */
		spi = (TX_ESPoUDP(blog_p)) ? blog_p->esp_over_udp_spi : _read32_align16((uint16_t *)&blog_p->esptx_tuple_p->esp_spi);
		ttl_hop = blog_p->esptx_tuple_p->ttl;
	}

	ctx = spu_blog_lookup_ctx_byspi(spi, SPU_STREAM_US);
	if (ctx == NULL || ctx->xfrm == NULL)
		return -1;

	if (spu_platform_offload_us_support(ctx->xfrm) == 0)
		return -1;

	session_id = atomic_read(&ctx->offload_id);
	if (session_id < 0) {
		flow_log("us session 0x%x not offloaded \n", spi);
		return -1;
	}

	session = &state_g.sessions[session_id];
	/* sanity check */
#if IS_ENABLED(CONFIG_BCM_FPI)
	if (blog_p->spu.session_id != atomic_read(&session->tun_id_map)) {
		pr_err("us tunnel id mismatch, from blog %u actual %d\n",
			blog_p->spu.session_id, atomic_read(&session->tun_id_map));
		return -1;
	}
#else
	if (blog_p->spu.session_id != session_id) {
		pr_err("us session id mismatch, from blog %u actual %d\n",
			blog_p->spu.session_id, session_id);
		return -1;
	}
#endif

	if(atomic_read(&session->hdr_info) == 0) {
		printk("session %d header info not added yet\n", session_id);
		return -1;
	}

	spu_platform_offload_us_prepend(a, NULL, TX_IPV6_DEL(blog_p));
	return 0;
}

static int spu_offload_prepend_hdr(void *x)
{
	struct spu_offload_prephdr_args *a = (struct spu_offload_prephdr_args *)x;
	Blog_t *blog_p = a->blog_p;

	if (blog_p->tx.info.phyHdrType == BLOG_SPU_US)
		return spu_offload_us_prepend_hdr(a);
	else
		return spu_offload_ds_prepend_hdr(a);
}

void spu_offload_get_rx_info(uint32_t session_id, struct spu_offload_rx_info *info)
{
	struct spu_blog_offload_session *session = &state_g.sessions[session_id];
	struct iproc_ctx_s *ctx = NULL;
	uint32_t spi;
	enum spu_stream_type stream;

	info->ptr = NULL;

	spin_lock_bh(&spu_blog_offload_lock);
	if (atomic_read(&session->taken) == SESSION_DEFINED) {
		spi = session->parm.esp_spi;
		if (session->parm.is_enc) {
			info->dst_p = dst_clone(session->dst_p);
			stream = SPU_STREAM_US;
		}
		else {
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5,15,0))
			info->sp = secpath_get(session->sp);
#else
			xfrm_state_hold(session->ptr);
			info->ptr = session->ptr;
#endif
			stream = SPU_STREAM_DS;
		}
	}
	spin_unlock_bh(&spu_blog_offload_lock);

	if (info->ptr) {
		ctx = spu_blog_lookup_ctx_byspi(spi, stream);
		if (ctx) {
			info->spi = spi;
			info->iv_size = ctx->iv_size;
			info->digestsize = ctx->digestsize;
			info->blog_chan_id = ctx->blog_chan_id;
			info->esp_over_udp = ctx->esp_over_udp;
			info->ipv6 = ctx->ipv6;
			info->dev = ctx->dev;
		} else {
			if (stream == SPU_STREAM_US)
				dst_release(info->dst_p);
			else {
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5,15,0))
				secpath_put(info->sp);
#else
				xfrm_state_put(info->ptr);
#endif
			}
			info->ptr = NULL;
		}
	}
}

static void spu_update_xfrm_stats(int id, struct xfrm_state *xfrm)
{
	struct spu_offload_tracker curr_stats = {};
	uint32_t bitmap[MAX_REPLAY_WIN_SIZE/32] = {0};
	struct spu_blog_offload_session *session = &state_g.sessions[id];

	if (atomic_read(&session->hdr_info))
		spu_platform_offload_stats(id, &curr_stats, bitmap, session->parm.long_bitmap);

	if (curr_stats.lft_pkts == session->last_update.lft_pkts &&
	    curr_stats.replay_window == session->last_update.replay_window &&
	    curr_stats.replay == session->last_update.replay)
		return;

	/* if the lock is taken, this function is called from xfrm_state_delete
	 * where lock is held, can skip */
	if (spin_trylock_bh(&xfrm->lock) == 0)
		return;

	if (session->parm.is_enc == 0) {
		xfrm->stats.replay_window += curr_stats.replay_window - session->last_update.replay_window;
		xfrm->stats.replay += curr_stats.replay - session->last_update.replay;
		if (xfrm->replay_esn) {
			uint32_t wsize = xfrm->replay_esn->replay_window;
			uint32_t i, nr = wsize >> 5;
			for (i=0; i < nr; i++) {
				xfrm->replay_esn->bmp[i] |= bitmap[i];
			}
			xfrm->replay_esn->seq = curr_stats.seq_lo ;
			xfrm->replay_esn->seq_hi = curr_stats.seq_hi;
		} else {
			/* combine the host information if applicable */
			if ((curr_stats.seq_lo - xfrm->replay.seq) < xfrm->props.replay_window)
				xfrm->replay.bitmap = bitmap[0] | 
						      (xfrm->replay.bitmap << (curr_stats.seq_lo - xfrm->replay.seq));
			else
				xfrm->replay.bitmap = bitmap[0];
			xfrm->replay.seq = curr_stats.seq_lo ;
		}

	} else {
		if (xfrm->replay_esn) {
			xfrm->replay_esn->oseq = curr_stats.seq_lo;
			xfrm->replay_esn->oseq_hi = curr_stats.seq_hi;
		} else {
			xfrm->replay.oseq = curr_stats.seq_lo;
		}

	}
	xfrm->curlft.bytes += (curr_stats.lft_bytes - session->last_update.lft_bytes);
	xfrm->curlft.packets += (curr_stats.lft_pkts - session->last_update.lft_pkts);

	spin_unlock_bh(&xfrm->lock);

	memcpy(&session->last_update, &curr_stats, sizeof(struct spu_offload_tracker));
}

#if IS_ENABLED(CONFIG_BCM_FPI)
static int spu_fpi_tunnel_add (void *a)
{
	struct spu_fpi_tunnel_add_args *args = &((struct spu_fpi_tunnel_args *)a)->add;
	struct xfrm_state *x = args->x;
	struct spu_blog_offload_session *session;

	struct iproc_ctx_s *ctx = NULL;
	int session_id;

	ctx = spu_blog_lookup_ctx_byspi(x->id.spi, (args->is_us) ? SPU_STREAM_US : SPU_STREAM_DS);

	/* ctx should have been added and offloaded */
	if (ctx == NULL)
		return -1;

	session_id = atomic_read(&ctx->offload_id);
	if(session_id < 0)
		return -1;

	session = &state_g.sessions[session_id];
	if(atomic_read(&session->tun_id_map) != -1) {
		flow_log("tunnel 0x%x has already been added with tun_id %u\n", x->id.spi,
			 atomic_read(&session->tun_id_map));
		return -1;
	}
	/* hold the xfrm state so flow reference counts can be tracked with FPI
	 * the miatching put is in fpi_tunnel_delete */
	xfrm_state_hold(x);
	atomic_set(&session->tun_id_map, args->tun_id);
	spu_platform_offload_tun_map(args->tun_id, session_id);

	if (args->is_us) {
		/* hardcode ttl for outer IP header to be 64 for FPI case */
		spu_offload_us_add_session_info(ctx, NULL, 64);
	}
	return 0;
}

static int spu_fpi_tunnel_delete (void *a)
{
	struct spu_blog_offload_session *session;
	struct iproc_ctx_s *ctx = NULL;
	struct spu_fpi_tunnel_del_args *args = &((struct spu_fpi_tunnel_args *)a)->del;
	int session_id = -1, tun_id;

	/* local the tunnel's ctx memory */
	ctx = spu_blog_lookup_ctx_byspi(ntohl(args->esp_spi), (args->is_us) ? SPU_STREAM_US : SPU_STREAM_DS);

	if (ctx != NULL)
		session_id = atomic_read(&ctx->offload_id);

	/* tunnel not offloaded, return an error */
	if(session_id < 0)
		return -1;

	session = &state_g.sessions[session_id];

	tun_id = atomic_read(&session->tun_id_map);
	if(tun_id >= 0) {
		spu_platform_offload_tun_map(tun_id, 0xFF);
		atomic_set(&session->tun_id_map, -1);

		xfrm_state_put(ctx->xfrm);
	}
	return 0;
}

static int spu_fpi_tunnel_remap(void *a)
{
	struct iproc_ctx_s *ctx1, *ctx2;
	int32_t session_id1 = -1, session_id2 = -1;
	struct spu_blog_offload_session *session1, *session2;
	struct spu_fpi_tunnel_remap_args *args = &((struct spu_fpi_tunnel_args *)a)->remap;
	int ret = -1;

	ctx1 = spu_blog_lookup_ctx_byspi(ntohl(args->esp_spi1), SPU_STREAM_US);
	ctx2 = spu_blog_lookup_ctx_byspi(ntohl(args->esp_spi2), SPU_STREAM_US);

	if (ctx1 != NULL) {
		session_id1 = atomic_read(&ctx1->offload_id);
		if (session_id1 >= 0) {
			session1 = &state_g.sessions[session_id1];
			if (args->tun_id1 != atomic_read(&session1->tun_id_map)) {
				pr_err("session %d spi 0x%x tun id is not %d (%d)\n", session_id1,
					args->esp_spi1, atomic_read(&session1->tun_id_map), args->tun_id1);
				session_id1 = -1;
			}
		}
	}
	if (ctx2 != NULL) {
		session_id2 = atomic_read(&ctx2->offload_id);
		if (session_id2 >= 0) {
			session2 = &state_g.sessions[session_id2];
			if (args->tun_id2 != atomic_read(&session2->tun_id_map)) {
				pr_err("session %d spi 0x%x tun id is not %d (%d)\n", session_id2,
					args->esp_spi2, atomic_read(&session2->tun_id_map), args->tun_id2);
				session_id2 = -1;
			}
			if (atomic_read(&session2->ref_count)) {
				pr_err("session %d spi 0x%x has flows attached\n", session_id2,
					args->esp_spi2);
				session_id2 = -1;
			}
		}
	}
	if (session_id1 >= 0 && session_id2 >= 0) {
		spin_lock_bh (&spu_blog_offload_lock);
		/* switch session content */
		spu_platform_offload_copy_fwd(session_id2, session_id1);
		spu_platform_offload_tun_map(args->tun_id1, session_id2);
		spu_platform_offload_tun_map(args->tun_id2, session_id1);

		atomic_set(&session2->ref_count, atomic_read(&session1->ref_count));
		atomic_set(&session1->ref_count, 0);
		atomic_set(&session2->tun_id_map, args->tun_id1);
		atomic_set(&session1->tun_id_map, args->tun_id2);
		spin_unlock_bh (&spu_blog_offload_lock);
		ret = 0;
	}
	return ret;
}

#endif

int spu_update_xfrm_offload_stats(void *x)
{
	int i;
	struct spu_blog_offload_session *session;
	struct xfrm_state *xfrm = (struct xfrm_state *)x;
	uint32_t spi = xfrm->id.spi;

	/* look for offloaded xfrm */
	spin_lock_bh(&spu_blog_offload_lock);
	for (i = 0; i < MAX_SPU_OFFLOAD_SESSIONS; i++) {
		session = &state_g.sessions[i];
		if (atomic_read(&session->taken) == SESSION_DEFINED && session->parm.esp_spi == spi) {
			spu_update_xfrm_stats (i, xfrm);
			break;
		}
	}
	spin_unlock_bh(&spu_blog_offload_lock);

	return 0;
}

int spu_offload_get_us_session_id(uint32_t spi)
{
	struct iproc_ctx_s *ctx;
	struct spu_blog_offload_session *session;
	struct xfrm_state *xfrm;
	int i, session_id, hdr_size;
	bool is_esn = false;
	bool is_transport_mode = false;
	uint32_t seqhi;

	if ((flow_offload_enable & (1<<SPU_STREAM_US)) == 0)
		return -1;

	ctx = spu_blog_lookup_ctx_byspi(spi, SPU_STREAM_US);
	if (ctx == NULL)
		return -1;

	xfrm = ctx->xfrm;
	/* do not offload a dying tunnel */
	if (xfrm->genid || xfrm->km.dying || xfrm->km.state == XFRM_STATE_DEAD) {
		pr_info("session is dying\n");
		return -1;
	}

	/* conversative check if the session has been offloaded */
	session_id = atomic_read(&ctx->offload_id);
	if (session_id > 0) {
		pr_info("session already offloaded %u\n", session_id);
		return session_id;
	}

	if (ctx->ipv6 == 1 &&
	    (xfrm->props.mode == XFRM_MODE_TRANSPORT || xfrm->encap != NULL)) {
		flow_log("offload not supported\n");
		return -1;
	}

	if (spu_platform_offload_us_support(xfrm) == 0) {
		flow_log("offload not supported on this platform\n");
		return -1;
	}

	if (atomic_read(&state_g.num_us) == MAX_SPU_OFFLOAD_SESSIONS/2) {
		flow_log("no more free spot for us offload session\n");
		return -1;
	}

	spin_lock_bh (&spu_blog_offload_lock);
	/* need a new session, reserve a spot for it */
	/* US flows can only take session id 32 onwards */
	session = NULL;
	for (i = 0; i < MAX_SPU_OFFLOAD_SESSIONS/2; i++) {
		int taken = atomic_read(&state_g.sessions[state_g.next_us + MAX_SPU_OFFLOAD_SESSIONS/2].taken);
		if (taken == 0) {
			session_id = state_g.next_us + MAX_SPU_OFFLOAD_SESSIONS/2;
			session = &state_g.sessions[session_id];
			session->parm.u8_0 = 0;
			session->parm.is_enc = 1;
			session->parm.esp_spi = spi;
			atomic_set(&session->evict, 0);
			atomic_set(&session->taken, SESSION_ALLOCATED);
			atomic_set(&session->ref_count, 0);
			atomic_set(&session->tun_id_map, -1);
			atomic_set(&session->hdr_info, 0);

			/* make sure the xfrm remain valid while session is offloaded */
			xfrm_state_hold(xfrm);
		}
		state_g.next_us = (state_g.next_us + 1) & (MAX_SPU_OFFLOAD_SESSIONS/2 - 1);
		if (session)
			break;
	}

	if (session == NULL) {
		spin_unlock_bh (&spu_blog_offload_lock);
		return -1;
	}
	memset(&session->last_update, 0, sizeof(struct spu_offload_tracker));

	if (xfrm->lft.soft_byte_limit != XFRM_INF || xfrm->lft.soft_packet_limit != XFRM_INF ||
	    xfrm->lft.hard_byte_limit != XFRM_INF || xfrm->lft.hard_packet_limit != XFRM_INF)
		session->parm.data_limit = 1;

	spin_lock_bh(&xfrm->lock);
	if (xfrm->replay_esn) {
		session->parm.seq_lo = xfrm->replay_esn->oseq;
		session->parm.seq_hi = xfrm->replay_esn->oseq_hi;
	}
	else {
		session->parm.seq_lo = xfrm->replay.oseq;
		session->parm.seq_hi = 0;
	}
	if (xfrm->props.mode == XFRM_MODE_TRANSPORT) {
		is_transport_mode = true;
	}
	session->last_update.lft_pkts = xfrm->curlft.packets;
	session->last_update.lft_bytes = xfrm->curlft.bytes;
	spin_unlock_bh(&xfrm->lock);

	session->last_update.seq_lo = session->parm.seq_lo;
	session->last_update.seq_hi = session->parm.seq_hi;

	if (ctx->cipher.mode == CIPHER_MODE_GCM) {
		uint8_t *data_p;
		memcpy(session->parm.gcm_iv_aad2, ctx->iv, ctx->iv_size);
		data_p = &session->parm.gcm_iv_aad2[ctx->iv_size];
		*((uint32_t *)data_p) = spi;
		session->parm.is_gcm = 1;
	}
	/* SPU HW cannot handle GCM ESN mode */
	if (xfrm->props.flags & XFRM_STATE_ESN && !ctx->gcm)
		is_esn = true;

	seqhi = htonl(session->parm.seq_hi);
	hdr_size = create_spu_header(session->parm.spu_header, ctx, 1, is_esn, seqhi, is_transport_mode, ctx->ipv6);

	if (hdr_size > MAX_SPU_HEADER_SIZE || hdr_size < FMD_SIZE) {
		spin_unlock_bh (&spu_blog_offload_lock);
		flow_log("hdr_size is not valid %d\n", hdr_size);
		return -1;
	}
	session->parm.key_size = hdr_size - FMD_SIZE;
	if (is_esn)
		session->parm.key_size -= BLOG_ESP_SEQNUM_HI_LEN;

	session->parm.is_esn = ctx->esn;
	session->parm.blk_size = ctx->blk_size;
	session->parm.ipv6 = ctx->ipv6;
	session->parm.inner_ipv6 = ctx->inner_ipv6;
	session->parm.digest_size = ctx->digestsize;
	session->parm.iv_size = ctx->iv_size;
	session->parm.blog_chan_id = ctx->blog_chan_id;
	session->parm.esp_spi = spi;
	session->parm.session_id = session_id;
	if (ctx->ipv6 == 0) {
		session->parm.outer_hdr_size = BLOG_IPV4_HDR_LEN;
		if (xfrm->encap) {
			session->parm.esp_o_udp = 1;
			session->parm.outer_hdr_size += BLOG_UDP_HDR_LEN;
		}
	} else {
		session->parm.outer_hdr_size = BLOG_IPV6_HDR_LEN;
	}
	spu_platform_offload_us_session(session_id, xfrm, &session->parm);

	atomic_set(&session->taken, SESSION_DEFINED);
	atomic_set(&ctx->offload_id, session_id);
	atomic_inc(&state_g.num_us);

	atomic_set(&session->tun_id_map, -1);

	spin_unlock_bh (&spu_blog_offload_lock);
	return session_id;
}

void spu_offload_us_add_session_info(struct iproc_ctx_s *ctx, struct dst_entry *dst_p, uint8_t ttl_hop)
{
	int session_id;
	uint16_t *data_p;
	struct spu_blog_offload_session *session;
	struct xfrm_state *xfrm = ctx->xfrm;

	session_id = atomic_read(&ctx->offload_id);
	if (session_id < 0)
		return;

	spin_lock_bh (&spu_blog_offload_lock);
	session = &state_g.sessions[session_id];

	/* info is already filled, return */
	if(atomic_read(&session->hdr_info)) {
		spin_unlock_bh (&spu_blog_offload_lock);
		return;
	}

	if(dst_p && (session->dst_p == NULL)) {
		session->dst_p = dst_clone(dst_p);
	}

	data_p = (uint16_t *)session->parm.outer_header;

	/* create the generic outer IP header for the offload session */
	if (ctx->ipv6 == 0) {
		uint16_t base_chksm;

		*((uint16_t *)data_p + 0) = htons(0x4500);
		*((uint16_t *)data_p + 1) = 0; /* length to be filled */
		*((uint16_t *)data_p + 2) = 0; /* id to be filled */
		*((uint16_t *)data_p + 3) = 0; /* no fragmentation options */

		/* makeup ttl for now */
		if (ctx->esp_over_udp)
			*((uint16_t *)data_p + 4) = htons(((uint16_t)ttl_hop << 8) | (BLOG_IPPROTO_UDP & 0xFF));
		else
			*((uint16_t *)data_p + 4) = htons(((uint16_t)ttl_hop << 8) | (BLOG_IPPROTO_ESP & 0xFF));

		((BlogIpv4Hdr_t *)data_p)->chkSum = 0;

		memcpy(&((BlogIpv4Hdr_t *)data_p)->sAddr, &ctx->ipsaddr, sizeof(BlogIpv4Addr_t));
		memcpy(&((BlogIpv4Hdr_t *)data_p)->dAddr, &ctx->ipdaddr, sizeof(BlogIpv4Addr_t));

		base_chksm = ip_fast_csum(data_p, (BLOG_IPV4_HDR_LEN/4));
		((BlogIpv4Hdr_t *)data_p)->chkSum = base_chksm;

		if (ctx->esp_over_udp) {
			BlogUdpHdr_t *udp = (BlogUdpHdr_t *)&session->parm.outer_header[BLOG_IPV4_HDR_LEN];
			udp->sPort = xfrm->encap->encap_sport;
			udp->dPort = xfrm->encap->encap_dport;
			udp->chkSum = 0; /* bypass UDP checksum */
		}
	} else {
		*((uint16_t *)data_p + 0) = htons(0x6000);
		*((uint16_t *)data_p + 1) = 0; /* bottom 16 bit of flow label */
		*((uint16_t *)data_p + 2) = 0; /* length to be filled */

		((BlogIpv6Hdr_t*)data_p)->hopLmt = ttl_hop;
		((BlogIpv6Hdr_t *)data_p)->nextHdr = BLOG_IPPROTO_ESP;

		memcpy(&((BlogIpv6Hdr_t*)data_p)->sAddr, &ctx->ipsaddr, sizeof(BlogIpv6Addr_t));
		memcpy(&((BlogIpv6Hdr_t*)data_p)->dAddr, &ctx->ipdaddr, sizeof(BlogIpv6Addr_t));
	}
	spu_platform_offload_us_add_outer(session_id, xfrm, &session->parm);
	atomic_set(&session->hdr_info, 1);
	spin_unlock_bh (&spu_blog_offload_lock);
}

#if IS_ENABLED(CONFIG_BCM_FPI)
int spu_offload_get_tun_id(int session_id)
{
	int tun_id = -1;
	struct spu_blog_offload_session *session;
	session = &state_g.sessions[session_id];

	if (atomic_read(&session->taken))
		tun_id = atomic_read(&session->tun_id_map);

	return tun_id;
}
#endif

int spu_offload_us_hdr_offset(uint32_t session_id, uint32_t *hdr_offset, int *fpi_tun_id)
{
	struct spu_blog_offload_session *session;

	session = &state_g.sessions[session_id];
	if(atomic_read(&session->hdr_info) == 0)
		return -1;

	spin_lock_bh (&spu_blog_offload_lock);
	if (atomic_read(&session->taken) == SESSION_DEFINED) {
		*hdr_offset = session->parm.outer_hdr_size + session->parm.iv_size + BLOG_ESP_SPI_LEN + BLOG_ESP_SEQNUM_LEN;

#if IS_ENABLED(CONFIG_BCM_FPI)
		*fpi_tun_id = atomic_read(&session->tun_id_map);
#endif
	}
	spin_unlock_bh (&spu_blog_offload_lock);
	return 0;
}

void spu_offload_handle_exception(uint32_t session_id, uint8_t data_limit, uint8_t overflow)
{
	int ret;
	struct xfrm_state *xfrm = NULL;
	struct iproc_ctx_s *ctx = NULL;
	struct spu_blog_offload_session *session = &state_g.sessions[session_id];

	if (atomic_read(&session->taken) != SESSION_DEFINED) {
		flow_log("session %d not taken, cannot handle exception\n", session_id);
		return;
	}
	ctx = spu_blog_lookup_ctx_byspi(session->parm.esp_spi, (session_id < MAX_SPU_OFFLOAD_SESSIONS/2) ? SPU_STREAM_DS : SPU_STREAM_US);
	if (ctx == NULL) {
		flow_log("session %u: context lookup failed\n", session_id);
		return;
	}
	xfrm = ctx->xfrm;

	/* update the session stats */
	spu_update_xfrm_stats (session_id, xfrm);
	ret = 0;

	spin_lock_bh(&xfrm->lock);
	if (data_limit)
		ret |= xfrm_state_check_expire(xfrm);
	if (overflow)
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5,15,0))
		ret |= xfrm->repl->overflow(xfrm, NULL);
#else
		ret |= xfrm_replay_overflow(xfrm, NULL);
#endif

	spin_unlock_bh(&xfrm->lock);
	/* stop accelerating the IPsec tunnel with the exception */
	if (ret && ctx)
		spu_blog_evict(ctx);
}

ssize_t spu_offload_debug_info(char *buf, ssize_t out_count)
{
	int i;
	ssize_t out_offset = 0;
	struct spu_blog_offload_session *session;
	struct spu_offload_debug_info info = {};

	spu_platform_offloaded(&info);
	out_offset += scnprintf(buf + out_offset, out_count - out_offset,
				"Total offloaded reqquest %u cmpl %u\n",
				info.requests, info.complete);

	out_offset += scnprintf(buf + out_offset, out_count - out_offset,
				"number of invalid crypto output %u invalid insert request %u\n",
				info.invalid_rx, info.invalid_insert);

	out_offset += scnprintf(buf + out_offset, out_count - out_offset,
				"number of slow path us %u ds %u\n",
				info.slowpath_us, info.slowpath_ds);

	out_offset += scnprintf(buf + out_offset, out_count - out_offset,
				"offload icv_err %u seqno_err %u\n",
				info.icv_err, info.seqno_err);

	spin_lock_bh (&spu_blog_offload_lock);

	out_offset += scnprintf(buf + out_offset, out_count - out_offset,
				"%d DS offload sessions....(next_ds %d)\n",
				atomic_read(&state_g.num_ds), state_g.next_ds);

	for (i = 0; i < MAX_SPU_OFFLOAD_SESSIONS/2; i++) {
		session = &state_g.sessions[i];
		if (atomic_read(&session->taken) == 0)
			continue;
		out_offset += scnprintf(buf + out_offset, out_count - out_offset,
				"session %d spi 0x%x taken %d ref_count %d tun_id %d evict %d rdy %d\n", i, session->parm.esp_spi,
				atomic_read(&session->taken), atomic_read(&session->ref_count),
				atomic_read(&session->tun_id_map),
				atomic_read(&session->evict), atomic_read(&session->evict_rdy));
	}

	out_offset += scnprintf(buf + out_offset, out_count - out_offset,
				"%d US offload sessions....(next_us %d)\n", atomic_read(&state_g.num_us), state_g.next_us);
	for (i = MAX_SPU_OFFLOAD_SESSIONS/2; i < MAX_SPU_OFFLOAD_SESSIONS; i++) {
		session = &state_g.sessions[i];
		if (atomic_read(&session->taken) == 0)
			continue;
		out_offset += scnprintf(buf + out_offset, out_count - out_offset,
				"session %d spi 0x%x taken %d ref_count %d tun_id %d evict %d rdy %d\n", i, session->parm.esp_spi,
				atomic_read(&session->taken), atomic_read(&session->ref_count),
				atomic_read(&session->tun_id_map),
				atomic_read(&session->evict), atomic_read(&session->evict_rdy));
	}
	spin_unlock_bh (&spu_blog_offload_lock);
	return out_offset;
}

int spu_offload_init(void)
{
	spin_lock_init(&spu_blog_offload_lock);

	memset(&state_g, 0, sizeof(struct spu_offload_state));

	atomic_set(&state_g.num_us, 0);
	atomic_set(&state_g.num_ds, 0);

	return spu_platform_offload_init();
}

static int spu_blog_offload_flowevent(struct notifier_block *nb, unsigned long event, void *info)
{
	BlogFlowEventInfo_t *einfo = info;
	struct spu_blog_offload_session *session;

	if (event != FLOW_EVENT_ACTIVATE && event != FLOW_EVENT_DEACTIVATE)
		return NOTIFY_OK;

	flow_log("%s event %lu us %u ds %u session %u\n", __func__,
		 event, einfo->spu_offload_us,
		 einfo->spu_offload_ds, einfo->spu_session_id);

        if (einfo->spu_offload_us == 0 && einfo->spu_offload_ds == 0)
	    return NOTIFY_OK;

	if (einfo->spu_session_id >= MAX_SPU_OFFLOAD_SESSIONS)
	    return NOTIFY_OK;

	spin_lock_bh (&spu_blog_offload_lock);
	if (einfo->flow_event_type == FLOW_EVENT_TYPE_HW) {
#if IS_ENABLED(CONFIG_BCM_FPI)
		int i, tun_id = -1;

		/* for FPI, tunnel ID is passed in, look up the actual session */
		for (i = 0; i < MAX_SPU_OFFLOAD_SESSIONS; i++) {
			session = &state_g.sessions[i];

			if(atomic_read(&session->taken) &&
			   atomic_read(&session->tun_id_map) == einfo->spu_session_id) {
				tun_id = i;
				break;
			}
		}
		if (tun_id == -1) {
			spin_unlock_bh (&spu_blog_offload_lock);
			return NOTIFY_OK;
		}
#else
		session = &state_g.sessions[einfo->spu_session_id];
#endif
		if (atomic_read(&session->taken) != 0) {
			if (event == FLOW_EVENT_ACTIVATE) {
				atomic_inc(&session->ref_count);
			} else if (event == FLOW_EVENT_DEACTIVATE) {
				atomic_dec_if_positive(&session->ref_count);
				if (session->parm.is_enc == 0 && 
				    atomic_read(&session->ref_count) == 0) {
					/* last decryption flow, make sure stats is updated on the host */
					/* NOTE: the following code only works for kernel 5-15 */
					spu_update_xfrm_stats(einfo->spu_session_id, session->ptr);
				}
			}
		} else {
			flow_log("session %d spi 0x%x is not taken, cannot be freed\n",
				einfo->spu_session_id, session->parm.esp_spi);
		}
	}
	spin_unlock_bh (&spu_blog_offload_lock);
	return NOTIFY_OK;
}

static struct notifier_block _spu_blog_offload_notifier = {
	.notifier_call = spu_blog_offload_flowevent,
};

static void spu_offload_disable(enum spu_stream_type stream)
{
	struct iproc_ctx_s *ctx;

	read_lock_bh(&iproc_priv.ctxListLock[stream]);
	list_for_each_entry(ctx, &iproc_priv.ctxList[stream], entry) {
		int offload_id = atomic_read(&ctx->offload_id);
		if(offload_id != -1) {
			/* session is offloaded, make sure all flows are cleaned */
			spin_lock_bh (&spu_blog_offload_lock);
			spu_update_xfrm_stats (offload_id, ctx->xfrm);
			spin_unlock_bh(&spu_blog_offload_lock);

			spu_blog_evict(ctx);
			/* delete offload session */
			spu_offload_session_del(offload_id);
			atomic_set(&ctx->offload_id, -1);
		}
	}
	read_unlock_bh(&iproc_priv.ctxListLock[stream]);

}

void spu_blog_offload_enable(int enable)
{
	if((flow_offload_enable & (1 << SPU_STREAM_US)) &&
	   ((enable & (1 << SPU_STREAM_US)) == 0)) {
		/* disabling US offload */
		spu_offload_disable (SPU_STREAM_US);
	}

	if((flow_offload_enable & (1 << SPU_STREAM_DS)) &&
	   ((enable & (1 << SPU_STREAM_DS)) == 0)) {
		/* disabling DS offload */
		spu_offload_disable (SPU_STREAM_DS);
	}
}

int spu_blog_offload_register(void)
{
	if (spu_platform_offload_register())
		return -1;

	blog_flowevent_register_notifier(&_spu_blog_offload_notifier);
	bcmFun_reg(BCM_FUN_ID_SPUOFFLOAD_STATS_UPDATE, spu_update_xfrm_offload_stats);
	bcmFun_reg(BCM_FUN_ID_SPU_PREPEND_HDR, spu_offload_prepend_hdr);

#if IS_ENABLED(CONFIG_BCM_FPI)
	bcmFun_reg(BCM_FUN_ID_SPU_FPI_TUNNEL_CREATE, spu_fpi_tunnel_add);
	bcmFun_reg(BCM_FUN_ID_SPU_FPI_TUNNEL_DELETE, spu_fpi_tunnel_delete);
	bcmFun_reg(BCM_FUN_ID_SPU_FPI_TUNNEL_REMAP, spu_fpi_tunnel_remap);
#endif
	return 0;
}

void spu_blog_offload_deregister(void)
{
	int i;

	blog_flowevent_unregister_notifier(&_spu_blog_offload_notifier);
	/* sanity check, we should have no more offload sessions */
	for (i=0; i < MAX_SPU_OFFLOAD_SESSIONS; i++)
	{
		if (atomic_read(&state_g.sessions[i].taken))
			pr_err("spu offload active session %d spi 0x%x\n",
				i, state_g.sessions[i].parm.esp_spi);
	}
	bcmFun_dereg(BCM_FUN_ID_SPUOFFLOAD_STATS_UPDATE);
	bcmFun_dereg(BCM_FUN_ID_SPU_PREPEND_HDR);
#if IS_ENABLED(CONFIG_BCM_FPI)
	bcmFun_dereg(BCM_FUN_ID_SPU_FPI_TUNNEL_CREATE);
	bcmFun_dereg(BCM_FUN_ID_SPU_FPI_TUNNEL_DELETE);
	bcmFun_dereg(BCM_FUN_ID_SPU_FPI_TUNNEL_REMAP);
#endif
	spu_platform_offload_deregister();
}
