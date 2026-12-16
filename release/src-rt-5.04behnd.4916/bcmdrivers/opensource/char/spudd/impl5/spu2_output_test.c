/*
<:copyright-BRCM:2025:DUAL/GPL:standard

   Copyright (c) 2025 Broadcom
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

#include <linux/platform_device.h>
#include "util.h"
#include "cipher.h"
#include "spu.h"
#include "spu2.h"
#if defined(CONFIG_BCM_KF_NBUFF)
#include <linux/nbuff.h>
#else
#include <linux/dma-mapping.h>
#endif
#include <linux/dmapool.h>
#include <linux/cdev.h>
#include <linux/atomic.h>
#include "spu_test_ioctl.h"

#if defined(CONFIG_BCM_SPU2_TEST_VEC)

static struct bcmspu_message test_msg;
static struct bcmspu_test_info test_info;

typedef struct {
	int major;
	struct device *device;
	struct class *class;
	struct cdev cdev;
	uint8_t *test_buff_src;
	uint8_t *test_buff_dst;
	int expected_return;
	spu_test_data_t *test_data;
	atomic_t return_rdy;
	atomic_t key_pending;
} spu2_output_test_t;

static int hmac_hash_key_limit[] = {
	0, /* HASH_ALG_NONE */
	0, /* HASH_ALG_MD5 */
	SHA1_BLOCK_SIZE, /* HASH_ALG_SHA1 */
	SHA224_BLOCK_SIZE, /* HASH_ALG_SHA224 */
	SHA256_BLOCK_SIZE, /* HASH_ALG_SHA256 */
	0, /* HASH_ALG_AES */
	SHA384_BLOCK_SIZE, /* HASH_ALG_SHA384 */
	SHA512_BLOCK_SIZE, /* HASH_ALG_SHA512 */
	/* Keep SHA3 algorithms at the end always */
	SHA3_224_BLOCK_SIZE, /* HASH_ALG_SHA3_224 */
	SHA3_256_BLOCK_SIZE, /* HASH_ALG_SHA3_256 */
	SHA3_384_BLOCK_SIZE, /* HASH_ALG_SHA3_384 */
	SHA3_512_BLOCK_SIZE, /* HASH_ALG_SHA3_512 */
	0, /* HASH_ALG_POLY1305 */
	0, /* HASH_ALG_LAST */
};

static int hmac_hash_digest_size[] = {
	0, /* HASH_ALG_NONE */
	0, /* HASH_ALG_MD5 */
	SHA1_DIGEST_SIZE, /* HASH_ALG_SHA1 */
	SHA224_DIGEST_SIZE, /* HASH_ALG_SHA224 */
	SHA256_DIGEST_SIZE, /* HASH_ALG_SHA256 */
	0, /* HASH_ALG_AES */
	SHA384_DIGEST_SIZE, /* HASH_ALG_SHA384 */
	SHA512_DIGEST_SIZE, /* HASH_ALG_SHA512 */
	SHA3_224_DIGEST_SIZE, /* HASH_ALG_SHA3_224 */
	SHA3_256_DIGEST_SIZE, /* HASH_ALG_SHA3_256 */
	SHA3_384_DIGEST_SIZE, /* HASH_ALG_SHA3_384 */
	SHA3_512_DIGEST_SIZE, /* HASH_ALG_SHA3_512 */
	0, /* HASH_ALG_POLY1305 */
	0, /* HASH_ALG_LAST */
};

static spu2_output_test_t spu2_test;

static void spu2_test_callback(struct bcmspu_message *msg)
{
	if(atomic_read(&spu2_test.key_pending)) {
		atomic_set(&spu2_test.key_pending, 0);
	} else {
		atomic_set(&spu2_test.return_rdy, 1);
	}
}

int spu2_test_output(spu_test_data_t *test_data)
{
	struct device *dev = &iproc_priv.pdev->dev;
	struct spu_hw *spu = &iproc_priv.spu;

	struct scatterlist *sg;
	struct bcmspu_message *mssg;
	struct spu_request_opts req_opts = {};
	struct spu_cipher_parms cipher_parms = {};
	struct spu_hash_parms hash_parms = {};
	struct spu_aead_parms aead_parms = {};
	uint8_t *data_p;
	int size, new_key_len;
	struct SPU2_FMD *fmd;
	uint8_t *key_buff = NULL;
	u16 status;
	int status_pos;

	mssg = &test_msg;
	atomic_set(&spu2_test.return_rdy, 0);
	atomic_set(&spu2_test.key_pending, 0);

	data_p = spu2_test.test_buff_src;
	size = 0;

	if(test_data->encrypt == 0)
		req_opts.is_inbound = 1;
	req_opts.auth_first = test_data->auth_first;
	req_opts.is_aead = test_data->is_aead;

	cipher_parms.alg = test_data->cipher_alg;
	cipher_parms.mode = test_data->cipher_mode;
	cipher_parms.type = test_data->cipher_type;
	cipher_parms.key_buf = test_data->cipher_keys;
	cipher_parms.key_len = test_data->cipher_keylen;
	cipher_parms.iv_len = test_data->iv_size;
	cipher_parms.iv_buf = test_data->iv;

	new_key_len = test_data->hash_keylen;

	fmd = (struct SPU2_FMD *)data_p;
	if(test_data->is_aead) {
		flow_log("%s: AEAD operation\n", __func__);
		/* TODO AEAD requests */
	}
	aead_parms.assoc_size = test_data->aad2_size;
	if(HASH_ALG_NONE != test_data->hash_alg) {
		flow_log("%s: Hash operation with algorithm %d\n", __func__, test_data->hash_alg);
		if(test_data->cipher_alg == CIPHER_ALG_NONE) {
			req_opts.bd_suppress = true;

			if(test_data->hash_mode == HASH_MODE_HMAC &&
			   test_data->hash_keylen > hmac_hash_key_limit[test_data->hash_alg]) {

				new_key_len = hmac_hash_digest_size[test_data->hash_alg];

				/* hash the key first, use the hash results as the key */
				hash_parms.alg = test_data->hash_alg;
				hash_parms.mode = HASH_MODE_HASH;
				hash_parms.key_len = 0;
				hash_parms.key_buf = NULL;
				hash_parms.digestsize = new_key_len;

				spu2_test.expected_return = new_key_len;
				size = spu->spu_create_request(data_p, &req_opts,
							       &cipher_parms, &hash_parms,
							       &aead_parms, test_data->hash_keylen);

				fmd->ctrl1 &= ~(SPU2_RETURN_MD);
				fmd->ctrl1 &= ~(SPU2_RETURN_AAD2);

				spu->spu_dump_msg_hdr(data_p, size);
				memcpy(&data_p[size], test_data->hash_keys, test_data->hash_keylen);

				memset(mssg, 0, sizeof(*mssg));
				mssg->rx_callback = spu2_test_callback;
				mssg->test_info = &test_info;
				/* reallocate the scatterlist for the real message */
				mssg->dst = kcalloc(1, sizeof(struct scatterlist), GFP_ATOMIC);
				if(!mssg->dst) {
					pr_err("no memory for mssg->dst\n");
					return -ENOMEM;
				}
				sg = mssg->dst;
				sg_init_table(sg, 1);
				key_buff = kcalloc(1, MAX_CRYPTO_KEY_SIZE, GFP_ATOMIC);
				
				sg_set_buf(sg, key_buff, new_key_len);

				mssg->src = kcalloc(1, sizeof(struct scatterlist), GFP_ATOMIC);

				if(!mssg->src) {
					pr_err("no memory for mssg->src\n");
					return -ENOMEM;
				}
				sg = mssg->src;
				sg_init_table(sg, 1);

				sg_set_buf(sg, spu2_test.test_buff_src, size + test_data->hash_keylen);

				dma_map_sg(dev, mssg->src, sg_nents(mssg->src), DMA_TO_DEVICE);
				dma_map_sg(dev, mssg->dst, sg_nents(mssg->dst), DMA_FROM_DEVICE);

				atomic_set(&spu2_test.key_pending, 1);

				spu->spu_send_data(0, mssg);

			        while(atomic_read(&spu2_test.key_pending) != 0)
				{
					/* wait till SPU2 response is back */
				}

				dma_unmap_sg(dev, mssg->src, sg_nents(mssg->src), DMA_TO_DEVICE);
				dma_unmap_sg(dev, mssg->dst, sg_nents(mssg->dst), DMA_FROM_DEVICE);

				packet_dump("keys:", key_buff, new_key_len);

				kfree(mssg->src);
				kfree(mssg->dst);
				size = 0;
			}
		}
		hash_parms.alg = test_data->hash_alg;
		hash_parms.mode = test_data->hash_mode;
		hash_parms.type = HASH_TYPE_NONE;
		if(key_buff == NULL)
			hash_parms.key_buf = test_data->hash_keys;
		else
			hash_parms.key_buf = key_buff;
		hash_parms.key_len = new_key_len;
		hash_parms.digestsize = test_data->digestsize;

		size += spu->spu_create_request(data_p, &req_opts,
						&cipher_parms, &hash_parms,
						&aead_parms, test_data->payloadlen);

		/* TODO, for hash only, only the digest */
		if(test_data->is_aead == 0 && test_data->cipher_alg == CIPHER_ALG_NONE) {
			flow_log("hash only operation\n");
			spu2_test.expected_return = test_data->digestsize;
		} else {
			flow_log("cipher and hash operation\n");
			spu2_test.expected_return = test_data->payloadlen;
			if(test_data->encrypt == 1)
				spu2_test.expected_return += test_data->digestsize;
		}
	} else {
		int hdr_len = spu->spu_cipher_req_init(data_p, &cipher_parms);
		flow_log("%s: Cipher-only operation\n", __func__);
		spu->spu_cipher_req_finish(data_p, hdr_len, !test_data->encrypt,
					   &cipher_parms, test_data->payloadlen);

		size += hdr_len;
		spu2_test.expected_return = test_data->payloadlen;
	}

	status_pos = spu2_test.expected_return;
	if (cipher_parms.mode == CIPHER_MODE_GCM && test_data->encrypt == 0) {
		status_pos += test_data->digestsize;
	}

	memset(mssg, 0, sizeof(*mssg));
	mssg->rx_callback = spu2_test_callback;
	mssg->test_info = &test_info;

	mssg->dst = kcalloc(1, sizeof(struct scatterlist), GFP_ATOMIC);
	if(!mssg->dst) {
		pr_err("no memory for mssg->dst\n");
		return -ENOMEM;
	}
	sg = mssg->dst;
	sg_init_table(sg, 1);
	sg_set_buf(sg, spu2_test.test_buff_dst, MAX_AAD_SIZE + MAX_PAYLOAD_SIZE + 32);

	mssg->src = kcalloc(1, sizeof(struct scatterlist), GFP_ATOMIC);

	if(!mssg->src) {
		pr_err("no memory for mssg->src\n");
		return -ENOMEM;
	}
	sg = mssg->src;
	sg_init_table(sg, 1);

	fmd->ctrl1 &= ~(SPU2_RETURN_MD);
	fmd->ctrl1 &= ~(SPU2_RETURN_AAD2);

	spu->spu_dump_msg_hdr(data_p, size);

	data_p += size;
	if(test_data->aad2_size) {
		memcpy(data_p, test_data->aad2, test_data->aad2_size);
		data_p += test_data->aad2_size;
		size += test_data->aad2_size;
	}
	memcpy(data_p, test_data->payload, test_data->payloadlen);
	size += test_data->payloadlen;
	if(test_data->encrypt == 0 && test_data->digestsize) {
		memcpy(&data_p[test_data->payloadlen],
		       &test_data->payload[test_data->payloadlen],
		       test_data->digestsize);
		size += test_data->digestsize;
	}

	packet_dump("src:", spu2_test.test_buff_src, size);
	sg_set_buf(sg, spu2_test.test_buff_src, size);

	dma_map_sg(dev, mssg->src, sg_nents(mssg->src), DMA_TO_DEVICE);
	dma_map_sg(dev, mssg->dst, sg_nents(mssg->dst), DMA_FROM_DEVICE);

	spu->spu_send_data(0, mssg);

        while(atomic_read(&spu2_test.return_rdy) == 0)
	{
		/* wait till SPU2 response is back */
	}

	dma_unmap_sg(dev, mssg->src, sg_nents(mssg->src), DMA_TO_DEVICE);
	dma_unmap_sg(dev, mssg->dst, sg_nents(mssg->dst), DMA_FROM_DEVICE);

	packet_dump("dst:", spu2_test.test_buff_dst, status_pos+16);

	/* Log the operation status */
	flow_log("expected return: %d\n", spu2_test.expected_return);
	flow_log("status position: %d\n", status_pos);
	status = spu->spu_status_process(&spu2_test.test_buff_dst[status_pos]);
	flow_log("Operation status: %#x (0 = success, 0x4000 = invalid ICV)\n", status);

	if (status) {
		flow_log("Non-zero status: %#x\n", status);
		return -EBADMSG;
	}

	/* return the crypto output to caller */
	memset(test_data->payload, 0, test_data->payloadlen);
	memcpy(test_data->payload, spu2_test.test_buff_dst,
	       spu2_test.expected_return);
	test_data->payloadlen = spu2_test.expected_return;

	kfree(mssg->src);
	kfree(mssg->dst);
	if(key_buff)
		kfree(key_buff);
	flow_log("Exit: %s\n", __func__);
	return 0;
}

static long spu2_output_test_ioctl(struct file *filep, unsigned int command,
				   unsigned long arg)
{
	int rc;

	if(copy_from_user(spu2_test.test_data, (uint8_t *)arg, sizeof(spu_test_data_t)) != 0) {
		pr_err("%s copy from user error\n", __func__);
		return -EINVAL;
	}

	rc = spu2_test_output(spu2_test.test_data);

	if(copy_to_user((uint8_t *)arg, spu2_test.test_data, sizeof(spu_test_data_t)) != 0) {
		pr_err("%s copy to user error\n", __func__);
		return -EINVAL;
	}

	return rc;
}

static int spu2_output_test_open(struct inode *inode, struct file *flip)
{
	return 0;
}

static const struct file_operations spu2_output_test_fops = {

	.unlocked_ioctl = spu2_output_test_ioctl,
#if defined(CONFIG_COMPAT)
	.compat_ioctl = spu2_output_test_ioctl,
#endif
	.open = spu2_output_test_open,
};

static void spu2_test_drv_deinit(void)
{
	if (!IS_ERR(spu2_test.device)) {
		device_destroy(spu2_test.class, MKDEV(spu2_test.major, 0));
		cdev_del(&spu2_test.cdev);
	}

	if (!IS_ERR(spu2_test.class))
		class_destroy(spu2_test.class);

	if (spu2_test.major)
		unregister_chrdev_region(MKDEV(spu2_test.major, 0), 1);

	kfree(spu2_test.test_buff_src);
	kfree(spu2_test.test_buff_dst);
	kfree(spu2_test.test_data);
}

int spu2_output_test_construct(void)
{
	dev_t dev = 0;
	dev_t devno;
	int rc;

	rc = alloc_chrdev_region(&dev, 0, 1, SPU_TEST_DEV_NAME);
	if(rc < 0) {
		pr_err("%s:alloc_chrdev_region() failed\n", __func__);
		return -ENODEV;
	}
	spu2_test.major = MAJOR(dev);

	spu2_test.class = class_create(THIS_MODULE, SPU_TEST_DEV_NAME);
	if (IS_ERR(spu2_test.class)) {
		rc = PTR_ERR(spu2_test.class);
		pr_err("%s: Fail to create class %s, rc = %d\n", __func__,
			SPU_TEST_DEV_NAME, rc);
		goto fail;
	}

	devno = MKDEV(spu2_test.major, 0);
	cdev_init(&spu2_test.cdev, &spu2_output_test_fops);
 	spu2_test.cdev.owner = THIS_MODULE;

 	rc = cdev_add(&spu2_test.cdev, devno, 1);
	if (rc) {
		pr_err("%s: Fail to add cdev spu2_test, rc = %d\n", __func__, rc);
		goto fail;
	}

	spu2_test.device = device_create(spu2_test.class, NULL, devno, NULL, SPU_TEST_DEV_NAME);
	if (IS_ERR(spu2_test.device)) {
		rc = PTR_ERR(spu2_test.device);
		pr_err("%s: Fail to create device spu2_test, rc = %d\n", __func__, rc);
		goto fail;
	}
	pr_info("Broadcom SPU2 test module Char Driver Registered<%d>", spu2_test.major);

	spu2_test.test_buff_src = (uint8_t *)kzalloc(MAX_PAYLOAD_SIZE + MAX_AAD_SIZE + 256, GFP_ATOMIC); /* Space for payload, AAD, and digest */
	spu2_test.test_buff_dst = (uint8_t *)kzalloc(MAX_PAYLOAD_SIZE + MAX_AAD_SIZE + 256, GFP_ATOMIC); /* Match source buffer size */
	spu2_test.test_data = (spu_test_data_t *)kzalloc(sizeof(spu_test_data_t), GFP_ATOMIC);

	pr_info("spu2 test buffers src 0x%px dst 0x%px\n",
		spu2_test.test_buff_src, spu2_test.test_buff_dst);

	return spu2_test.major;

fail:
	spu2_test_drv_deinit();
	return rc;
}
#endif /* CONFIG_BCM_SPU2_TEST_VEC */

