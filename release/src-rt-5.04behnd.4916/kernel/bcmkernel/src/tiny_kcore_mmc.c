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
:>
*/

#define pr_fmt(_fmt)	"[%s:mmc] %s: " _fmt, KBUILD_MODNAME, __func__

#include <linux/types.h>
#include <linux/module.h>
#include <linux/mmc/mmc.h>
#include <linux/mmc/card.h>
#include <linux/mmc/host.h>
#include <linux/blkdev.h>
#ifndef MMC_DIRECT_PROXY_API
#include <linux/version.h>
#endif

#include "tiny_kcore_storage.h"

#define TKCORE_MMC_NUM_RW_BLOCKS	(128)

/**
 * struct tkcore_mmc_info - info for access to MMC card
 *
 * @proxy: instance for direct mmc access.
 * @block_data: intermediate buffer for sector alignment.
 */
struct tkcore_mmc_info {
#ifdef MMC_DIRECT_PROXY_API
	struct mmc_direct_proxy *proxy;
#else
	struct mmc_card *card;
	struct block_device *part;
	ulong start_offset;
	ulong block_size;
	ulong max_blocks;
#endif
	u8 *block_data;
};

static struct tkcore_mmc_info mmci;
static bool mmc_storage_setup;
/**
 * tkcore_mmc_devname is module parameter that holds the name of the mmc
 * partition block device to be used to store the core dump information.
 * It must be set by userspace, eg. upon uevent when the device is added
 * to the system.
 */
static char tkcore_mmc_devname[20];

#ifndef MMC_DIRECT_PROXY_API
static struct block_device *tkcore_get_part_bdev(dev_t dev)
{
	struct block_device *bdev;

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 9, 0)
	bdev = blkdev_get_no_open(dev);
#else
	struct file *f;

	f = bdev_file_open_by_dev(dev, BLK_OPEN_READ | BLK_OPEN_WRITE,
				  NULL, NULL);
	if (IS_ERR(f))
		return NULL;

	bdev = file_bdev(f);
	fput(f);
#endif /* KERNEL < 6.9 */
	return bdev;
}
#endif

/**
 * tkcore_set_mmc_devname() - module parameter set callback
 *
 * @v: new value provided by userspace.
 * @kp: module parameter to be modified.
 */
static int tkcore_set_mmc_devname(const char *v, const struct kernel_param *kp)
{
	struct kernel_param kp_tmp = *kp;
	char devpath[30];
	struct block_device *part;
#ifdef MMC_DIRECT_PROXY_API
	struct mmc_direct_proxy *proxy;
#else
	char *str_partno;
	uint partno, major;
	dev_t dev;
	struct mmc_card *card;
#endif
	int err;

	/* only handle parameter change if MMC storage setup */
	if (!mmc_storage_setup)
		return -EINVAL;

	/* first see if we pass default string validation */
	err = param_set_copystring(v, &kp_tmp);
	if (err < 0)
		return err;

	/*
	 * expect module parameter to be set to mmc partition block device
	 * so mmcblkXpY.
	 */
	snprintf(devpath, sizeof(devpath), "/dev/%s", v);
#ifdef MMC_DIRECT_PROXY_API
	proxy = mmc_direct_proxy_setup(devpath, 0, 0);
	if (IS_ERR(proxy))
		return PTR_ERR(proxy);

	mmci.proxy = proxy;
	part = proxy->bdev;

	mmci.block_data = kzalloc(proxy->blksz, GFP_KERNEL);
	if (!mmci.block_data) {
		err = -ENOMEM;
		goto fail;
	}

	err = tkcore_setup(proxy->bdev->bd_meta_info->volname,
			   proxy->blksz * proxy->maxblk, true);
	if (err < 0)
		goto fail;
#else
	str_partno = strrchr(devpath, 'p');
	if (!str_partno || *(str_partno + 1) == '\0')
		return -EINVAL;
	err = kstrtouint(str_partno + 1, 10, &partno);
	if (err < 0)
		return err;

	/* partition device look does not work so lookup parent */
	*str_partno = '\0';
	card = mmc_blk_dev_to_card(devpath);
	if (!card) {
		return -ENODEV;
	}

	err = lookup_bdev(devpath, &dev);
	if (err < 0) {
		return err;
	}

	major = MAJOR(dev);
	dev = MKDEV(major, partno);
	part = tkcore_get_part_bdev(dev);
	if (!part) {
		return -ENODEV;
	}

	mmci.card = card;
	mmci.part = part;
	mmci.start_offset = get_start_sect(part);
	mmci.block_size = bdev_physical_block_size(part);
	mmci.max_blocks = bdev_nr_sectors(part);
	mmci.block_data = kzalloc(mmci.block_size, GFP_KERNEL);
	if (!mmci.block_data) {
		err = -ENOMEM;
		goto fail;
	}

	err = tkcore_setup(part->bd_meta_info->volname, mmci.block_size * mmci.max_blocks, true);
	if (err < 0)
		goto fail;
#endif
	pr_info("using %pg (%s) for coredump storage\n", part,
		(char*)part->bd_meta_info->volname);
	param_set_copystring(v, kp);
	return 0;

fail:
	kfree(mmci.block_data);
	memset(&mmci, 0, sizeof(mmci));
#ifdef MMC_DIRECT_PROXY_API
	mmc_direct_proxy_release(proxy);
#endif
	return err;
}

static const struct kernel_param_ops mmc_devname_ops = {
	.set = tkcore_set_mmc_devname,
	.get = param_get_string,
};

static const struct kparam_string __param_string_mmcdev	= {
	sizeof(tkcore_mmc_devname), tkcore_mmc_devname
};
__module_param_call(MODULE_PARAM_PREFIX, mmcdev, &mmc_devname_ops,
	.str = &__param_string_mmcdev, 0600, -1, 0);
__MODULE_PARM_TYPE(name, "string");
MODULE_PARM_DESC(mmcdev, "MMC block device name to store coredump");

/**
 * tkcore_mmc_ready() - storage ready for storing dump info
 */
bool tkcore_mmc_ready(void)
{
#ifdef MMC_DIRECT_PROXY_API
	return mmci.proxy ? true : false;
#else
	return mmci.card ? true : false;
#endif
}

/**
 * tkcore_print_mmc_info() - print block device and volume name
 */
void tkcore_print_mmc_info(void)
{
#ifdef MMC_DIRECT_PROXY_API
	pr_cont("%pg (%s)\n", mmci.proxy->bdev,
		mmci.proxy->bdev->bd_meta_info->volname);
#else
	pr_cont("%pg (%s)\n", mmci.part, mmci.part->bd_meta_info->volname);
#endif
}

#ifdef MMC_DIRECT_PROXY_API
#define MMCI_HANDLE(mmci)	((mmci).proxy)
#define MMCI_BLOCKSIZE(mmci)	((mmci).proxy->blksz)
#define MMCI_MAXBLOCKS(mmci)	((mmci).proxy->maxblk)
#define MMCI_START(mmci)	(0)
#else
#define MMCI_HANDLE(mmci)	((mmci).card)
#define MMCI_BLOCKSIZE(mmci)	((mmci).block_size)
#define MMCI_MAXBLOCKS(mmci)	((mmci).max_blocks)
#define MMCI_START(mmci)	((mmci).start_offset)
#endif

/**
 * tkcore_mmc_write() - write operation to MMC card
 *
 * @to: byte offset to write to.
 * @len: number of bytes to write.
 * @retlen: number of bytes written.
 * @buf: data buffer containing the bytes to be written.
 */
int tkcore_mmc_write(loff_t to, size_t len, size_t *retlen, const u8 *buf)
{
	u64 block_to = to;
	loff_t blocks, remain;
	size_t copy_len;
	int err;

	/* all writes must start on block_size boundary */
	if (WARN_ON(do_div(block_to, MMCI_BLOCKSIZE(mmci))))
		return -EINVAL;

	err = 0;
	*retlen = 0;

	blocks = len / MMCI_BLOCKSIZE(mmci);
	remain = len % MMCI_BLOCKSIZE(mmci);

	pr_debug("to %llu blocks %llu remain %llu\n", block_to, blocks, remain);
	if (blocks) {
		if (MMCI_MAXBLOCKS(mmci) <= block_to + blocks) {
			blocks = MMCI_MAXBLOCKS(mmci) - block_to;
			err = remain ? -ENOSPC : 0;
			remain = 0;
		}
		mmc_panic_write(MMCI_HANDLE(mmci), buf, MMCI_BLOCKSIZE(mmci),
			MMCI_START(mmci) + block_to, blocks);
		block_to += blocks;
		copy_len = MMCI_BLOCKSIZE(mmci) * blocks;
		buf += copy_len;
		len -= copy_len;
		*retlen += copy_len;
	}

	if (remain) {
		if (MMCI_MAXBLOCKS(mmci) <= block_to)
			return -ENOSPC;
		memset(mmci.block_data, 0, MMCI_BLOCKSIZE(mmci));
		memcpy(mmci.block_data, buf, remain);
		mmc_panic_write(MMCI_HANDLE(mmci), mmci.block_data,
			MMCI_BLOCKSIZE(mmci), MMCI_START(mmci) + block_to, 1);
		*retlen += remain;
	}
	return err;
}

/**
 * tkcore_mmc_read() - read operation from MMC card
 *
 * @from: bytes offset to start reading from.
 * @len: number of bytes to read.
 * @retlen: number of bytes read from card.
 * @buf: buffer to be filled with read bytes.
 */
int tkcore_mmc_read(loff_t from, size_t len, size_t *retlen, u8 *buf)
{
	u64 block_from = from;
	loff_t from_skip;
	loff_t blocks, remain;
	size_t copy_len;

	from_skip = do_div(block_from, MMCI_BLOCKSIZE(mmci));

	*retlen = 0;

	pr_debug("from %llu len %zu skip %llu block_from %llu\n", from, len,
		from_skip, block_from);

	/* @from byte offset on block_size boundary? */
	if (from_skip) {
		if (MMCI_MAXBLOCKS(mmci) <= block_from)
			return -EIO;
		mmc_direct_read(MMCI_HANDLE(mmci), mmci.block_data, MMCI_BLOCKSIZE(mmci),
			MMCI_START(mmci) + block_from, 1);
		copy_len = min_t(size_t, len, MMCI_BLOCKSIZE(mmci) - from_skip);
		memcpy(buf, mmci.block_data + from_skip, copy_len);

		*retlen += copy_len;
		len -= copy_len;
		/* requested length read? */
		if (!len)
			return 0;
		block_from++;
		buf += copy_len;
	}

	blocks = len / MMCI_BLOCKSIZE(mmci);
	remain = len % MMCI_BLOCKSIZE(mmci);

	pr_debug("blocks %llu remain %llu\n", blocks, remain);
	if (blocks) {
		if (MMCI_MAXBLOCKS(mmci) <= block_from + blocks) {
			blocks = MMCI_MAXBLOCKS(mmci) - block_from;
			remain = 0;
		}
		mmc_direct_read(MMCI_HANDLE(mmci), buf, MMCI_BLOCKSIZE(mmci),
			MMCI_START(mmci) + block_from, blocks);
		block_from += blocks;
		copy_len = MMCI_BLOCKSIZE(mmci) * blocks;
		buf += copy_len;
		len -= copy_len;
		*retlen += copy_len;
	}

	if (remain) {
		if (MMCI_MAXBLOCKS(mmci) <= block_from)
			return -EIO;
		mmc_direct_read(MMCI_HANDLE(mmci), mmci.block_data, MMCI_BLOCKSIZE(mmci),
			MMCI_START(mmci) + block_from, 1);
		memcpy(buf, mmci.block_data, remain);
		*retlen += remain;
	}
	return 0;
}

static const struct tkcore_storage_ops mmc_ops = {
	.ready = tkcore_mmc_ready,
	.print_info = tkcore_print_mmc_info,
	.write = tkcore_mmc_write,
	.read = tkcore_mmc_read,
};

/**
 * tkcore_mmc_setup() - initial step if any
 *
 * @volname: volume name of the storage to use.
 */
void tkcore_mmc_setup(struct tkcore_storage_info *tsi, const char *volname)
{
	tsi->blocksize = (TKCORE_MMC_NUM_RW_BLOCKS * 512);
	tsi->ops = &mmc_ops;
	mmc_storage_setup = true;
	pr_debug("done\n");
}
