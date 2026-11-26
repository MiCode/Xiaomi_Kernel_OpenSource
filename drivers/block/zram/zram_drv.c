/*
 * Compressed RAM block device
 *
 * Copyright (C) 2008, 2009, 2010  Nitin Gupta
 *               2012, 2013 Minchan Kim
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * This code is released using a dual license strategy: BSD/GPL
 * You can choose the licence that better fits your requirements.
 *
 * Released under the terms of 3-clause BSD License
 * Released under the terms of GNU General Public License Version 2.0
 *
 */

#define KMSG_COMPONENT "zram"
#define pr_fmt(fmt) KMSG_COMPONENT ": " fmt

#define DFX(fmt, ...) do {} while (0)
#define DFX2(fmt, ...) do {} while (0)

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/bio.h>
#include <linux/bitops.h>
#include <linux/blkdev.h>
#include <linux/buffer_head.h>
#include <linux/device.h>
#include <linux/highmem.h>
#include <linux/slab.h>
#include <linux/backing-dev.h>
#include <linux/string.h>
#include <linux/vmalloc.h>
#include <linux/err.h>
#include <linux/idr.h>
#include <linux/sysfs.h>
#include <linux/debugfs.h>
#include <linux/cpuhotplug.h>
#include <linux/part_stat.h>

#include <linux/memory.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/list.h>
#include <uapi/linux/sched/types.h>

#include "zram_drv.h"
#include "../../soc/qcom/qpace/qpace.h"

static DEFINE_IDR(zram_index_idr);
/* idr index must be protected */
static DEFINE_MUTEX(zram_index_mutex);

static int zram_major;
static const char *default_compressor = CONFIG_ZRAM_DEF_COMP;

/* Module params (documentation at end) */
static unsigned int num_devices = 1;
#if IS_ENABLED(CONFIG_QTI_PAGE_COMPRESSION_ENGINE)
static bool qpace_pinned;
static struct module *qpace_mod_ptr;
static struct notifier_block zram_mod_nb;
#endif
/*
 * Support (1<<14)*4k=64MB of compression requests at the same time.
 * The mempool does not consume its member if they can get obtained directly.
 */
static unsigned int qpace_pool_size = (1 << 14);

static mempool_t zmeta_pool;
/*
 * Pages that compress to sizes equals or greater than this are stored
 * uncompressed in memory.
 */
static size_t huge_class_size;

static const struct block_device_operations zram_devops;
static int global_overflow_shadow = 0;
#if IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)

/* Dynamic bucket: jiffies-based sampling for free_pages evaluation */
static int cached_bucket;
static unsigned long last_bucket_jiffies;
static int last_bucket = -1;

/* Dynamic enable switch - controlled by persist.sys.qpace.dynamic at boot */
static bool dynamic_enable = true;
module_param_named(dynamic_enable, dynamic_enable, bool, 0644);
MODULE_PARM_DESC(dynamic_enable, "Enable DREEM dynamic HW/SW routing (default: true)");
#endif /* CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION */

/* Submit counters for zram status */
static atomic64_t zram_hw_submit_count = ATOMIC64_INIT(0);
static atomic64_t zram_sw_submit_count = ATOMIC64_INIT(0);
static atomic64_t zram_total_submit_count = ATOMIC64_INIT(0);

/* CPU compress/decompress statistics (no QPaCE dependency) */
static atomic64_t zram_submit_cpu_compress_count = ATOMIC64_INIT(0);
static atomic64_t zram_submit_qpace_compress_count = ATOMIC64_INIT(0);
static atomic64_t zram_submit_cpu_decompress_count = ATOMIC64_INIT(0);
#if IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)
static atomic64_t zram_submit_qpace_decompress_count = ATOMIC64_INIT(0);
#endif
static atomic64_t zram_cpu_compress_count = ATOMIC64_INIT(0);
static atomic64_t zram_cpu_decompress_count = ATOMIC64_INIT(0);

static void zram_free_page(struct zram *zram, size_t index);
static int zram_read_page(struct zram *zram, struct page *page, u32 index,
			  struct bio *parent);

static int zram_slot_trylock(struct zram *zram, u32 index)
{
	return spin_trylock(&zram->table[index].lock);
}

static void zram_slot_lock(struct zram *zram, u32 index)
{
	spin_lock(&zram->table[index].lock);
}

static void zram_slot_unlock(struct zram *zram, u32 index)
{
	spin_unlock(&zram->table[index].lock);
}

static inline bool init_done(struct zram *zram)
{
	return zram->disksize;
}

static inline struct zram *dev_to_zram(struct device *dev)
{
	return (struct zram *)dev_to_disk(dev)->private_data;
}

static unsigned long zram_get_handle(struct zram *zram, u32 index)
{
	return zram->table[index].handle;
}

static void zram_set_handle(struct zram *zram, u32 index, unsigned long handle)
{
	zram->table[index].handle = handle;
}

/* flag operations require table entry bit_spin_lock() being held */
static bool zram_test_flag(struct zram *zram, u32 index,
			enum zram_pageflags flag)
{
	return zram->table[index].flags & BIT(flag);
}

static void zram_set_flag(struct zram *zram, u32 index,
			enum zram_pageflags flag)
{
	zram->table[index].flags |= BIT(flag);
}

static void zram_clear_flag(struct zram *zram, u32 index,
			enum zram_pageflags flag)
{
	zram->table[index].flags &= ~BIT(flag);
}

static inline void zram_set_element(struct zram *zram, u32 index,
			unsigned long element)
{
	zram->table[index].element = element;
}

static unsigned long zram_get_element(struct zram *zram, u32 index)
{
	return zram->table[index].element;
}

static size_t zram_get_obj_size(struct zram *zram, u32 index)
{
	return zram->table[index].flags & (BIT(ZRAM_FLAG_SHIFT) - 1);
}

static void zram_set_obj_size(struct zram *zram,
					u32 index, size_t size)
{
	unsigned long flags = zram->table[index].flags >> ZRAM_FLAG_SHIFT;

	zram->table[index].flags = (flags << ZRAM_FLAG_SHIFT) | size;
}

static inline bool zram_allocated(struct zram *zram, u32 index)
{
	return zram_get_obj_size(zram, index) ||
			zram_test_flag(zram, index, ZRAM_SAME) ||
			zram_test_flag(zram, index, ZRAM_WB);
}

#if PAGE_SIZE != 4096
static inline bool is_partial_io(struct bio_vec *bvec)
{
	return bvec->bv_len != PAGE_SIZE;
}
#define ZRAM_PARTIAL_IO		1
#else
static inline bool is_partial_io(struct bio_vec *bvec)
{
	return false;
}
#endif

static inline void zram_set_priority(struct zram *zram, u32 index, u32 prio)
{
	prio &= ZRAM_COMP_PRIORITY_MASK;
	/*
	 * Clear previous priority value first, in case if we recompress
	 * further an already recompressed page
	 */
	zram->table[index].flags &= ~(ZRAM_COMP_PRIORITY_MASK <<
				      ZRAM_COMP_PRIORITY_BIT1);
	zram->table[index].flags |= (prio << ZRAM_COMP_PRIORITY_BIT1);
}

static inline u32 zram_get_priority(struct zram *zram, u32 index)
{
	u32 prio = zram->table[index].flags >> ZRAM_COMP_PRIORITY_BIT1;

	return prio & ZRAM_COMP_PRIORITY_MASK;
}

void zram_accessed(struct zram *zram, u32 index)
{
	zram_clear_flag(zram, index, ZRAM_IDLE);
#ifdef CONFIG_ZRAM_TRACK_ENTRY_ACTIME
	zram->table[index].ac_time = ktime_get_boottime();
#endif
}

static inline void update_used_max(struct zram *zram,
					const unsigned long pages)
{
	unsigned long cur_max = atomic_long_read(&zram->stats.max_used_pages);

	do {
		if (cur_max >= pages)
			return;
	} while (!atomic_long_try_cmpxchg(&zram->stats.max_used_pages,
					  &cur_max, pages));
}

static inline void zram_fill_page(void *ptr, unsigned long len,
					unsigned long value)
{
	WARN_ON_ONCE(!IS_ALIGNED(len, sizeof(unsigned long)));
	memset_l(ptr, value, len / sizeof(unsigned long));
}

static bool page_same_filled(void *ptr, unsigned long *element)
{
	unsigned long *page;
	unsigned long val;
	unsigned int pos, last_pos = PAGE_SIZE / sizeof(*page) - 1;

	page = (unsigned long *)ptr;
	val = page[0];

	if (val != page[last_pos])
		return false;

	for (pos = 1; pos < last_pos; pos++) {
		if (val != page[pos])
			return false;
	}

	*element = val;

	return true;
}

static ssize_t initstate_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	u32 val;
	struct zram *zram = dev_to_zram(dev);

	down_read(&zram->init_lock);
	val = init_done(zram);
	up_read(&zram->init_lock);

	return scnprintf(buf, PAGE_SIZE, "%u\n", val);
}

static ssize_t disksize_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct zram *zram = dev_to_zram(dev);

	return scnprintf(buf, PAGE_SIZE, "%llu\n", zram->disksize);
}

static ssize_t mem_limit_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	u64 limit;
	char *tmp;
	struct zram *zram = dev_to_zram(dev);

	limit = memparse(buf, &tmp);
	if (buf == tmp) /* no chars parsed, invalid input */
		return -EINVAL;

	down_write(&zram->init_lock);
	zram->limit_pages = PAGE_ALIGN(limit) >> PAGE_SHIFT;
	up_write(&zram->init_lock);

	return len;
}

static ssize_t mem_used_max_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	int err;
	unsigned long val;
	struct zram *zram = dev_to_zram(dev);

	err = kstrtoul(buf, 10, &val);
	if (err || val != 0)
		return -EINVAL;

	down_read(&zram->init_lock);
	if (init_done(zram)) {
		atomic_long_set(&zram->stats.max_used_pages,
				zs_get_total_pages(zram->mem_pool));
	}
	up_read(&zram->init_lock);

	return len;
}

/*
 * Mark all pages which are older than or equal to cutoff as IDLE.
 * Callers should hold the zram init lock in read mode
 */
static void mark_idle(struct zram *zram, ktime_t cutoff)
{
	int is_idle = 1;
	unsigned long nr_pages = zram->disksize >> PAGE_SHIFT;
	int index;

	for (index = 0; index < nr_pages; index++) {
		/*
		 * Do not mark ZRAM_UNDER_WB slot as ZRAM_IDLE to close race.
		 * See the comment in writeback_store.
		 *
		 * Also do not mark ZRAM_SAME slots as ZRAM_IDLE, because no
		 * post-processing (recompress, writeback) happens to the
		 * ZRAM_SAME slot.
		 *
		 * And ZRAM_WB slots simply cannot be ZRAM_IDLE.
		 */
		zram_slot_lock(zram, index);
		if (!zram_allocated(zram, index) ||
		    zram_test_flag(zram, index, ZRAM_WB) ||
		    zram_test_flag(zram, index, ZRAM_UNDER_WB) ||
		    zram_test_flag(zram, index, ZRAM_SAME)) {
			zram_slot_unlock(zram, index);
			continue;
		}

#ifdef CONFIG_ZRAM_TRACK_ENTRY_ACTIME
		is_idle = !cutoff ||
			ktime_after(cutoff, zram->table[index].ac_time);
#endif
		if (is_idle)
			zram_set_flag(zram, index, ZRAM_IDLE);
		else
			zram_clear_flag(zram, index, ZRAM_IDLE);
		zram_slot_unlock(zram, index);
	}
}

static ssize_t idle_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	struct zram *zram = dev_to_zram(dev);
	ktime_t cutoff_time = 0;
	ssize_t rv = -EINVAL;

	if (!sysfs_streq(buf, "all")) {
		/*
		 * If it did not parse as 'all' try to treat it as an integer
		 * when we have memory tracking enabled.
		 */
		u64 age_sec;

		if (IS_ENABLED(CONFIG_ZRAM_TRACK_ENTRY_ACTIME) && !kstrtoull(buf, 0, &age_sec))
			cutoff_time = ktime_sub(ktime_get_boottime(),
					ns_to_ktime(age_sec * NSEC_PER_SEC));
		else
			goto out;
	}

	down_read(&zram->init_lock);
	if (!init_done(zram))
		goto out_unlock;

	/*
	 * A cutoff_time of 0 marks everything as idle, this is the
	 * "all" behavior.
	 */
	mark_idle(zram, cutoff_time);
	rv = len;

out_unlock:
	up_read(&zram->init_lock);
out:
	return rv;
}

#ifdef CONFIG_ZRAM_WRITEBACK
static ssize_t writeback_limit_enable_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	struct zram *zram = dev_to_zram(dev);
	u64 val;
	ssize_t ret = -EINVAL;

	if (kstrtoull(buf, 10, &val))
		return ret;

	down_read(&zram->init_lock);
	spin_lock(&zram->wb_limit_lock);
	zram->wb_limit_enable = val;
	spin_unlock(&zram->wb_limit_lock);
	up_read(&zram->init_lock);
	ret = len;

	return ret;
}

static ssize_t writeback_limit_enable_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	bool val;
	struct zram *zram = dev_to_zram(dev);

	down_read(&zram->init_lock);
	spin_lock(&zram->wb_limit_lock);
	val = zram->wb_limit_enable;
	spin_unlock(&zram->wb_limit_lock);
	up_read(&zram->init_lock);

	return scnprintf(buf, PAGE_SIZE, "%d\n", val);
}

static ssize_t writeback_limit_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	struct zram *zram = dev_to_zram(dev);
	u64 val;
	ssize_t ret = -EINVAL;

	if (kstrtoull(buf, 10, &val))
		return ret;

	down_read(&zram->init_lock);
	spin_lock(&zram->wb_limit_lock);
	zram->bd_wb_limit = val;
	spin_unlock(&zram->wb_limit_lock);
	up_read(&zram->init_lock);
	ret = len;

	return ret;
}

static ssize_t writeback_limit_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	u64 val;
	struct zram *zram = dev_to_zram(dev);

	down_read(&zram->init_lock);
	spin_lock(&zram->wb_limit_lock);
	val = zram->bd_wb_limit;
	spin_unlock(&zram->wb_limit_lock);
	up_read(&zram->init_lock);

	return scnprintf(buf, PAGE_SIZE, "%llu\n", val);
}

static void reset_bdev(struct zram *zram)
{
	if (!zram->backing_dev)
		return;

	/* hope filp_close flush all of IO */
	filp_close(zram->backing_dev, NULL);
	zram->backing_dev = NULL;
	zram->bdev = NULL;
	zram->disk->fops = &zram_devops;
	kvfree(zram->bitmap);
	zram->bitmap = NULL;
}

static ssize_t backing_dev_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct file *file;
	struct zram *zram = dev_to_zram(dev);
	char *p;
	ssize_t ret;

	down_read(&zram->init_lock);
	file = zram->backing_dev;
	if (!file) {
		memcpy(buf, "none\n", 5);
		up_read(&zram->init_lock);
		return 5;
	}

	p = file_path(file, buf, PAGE_SIZE - 1);
	if (IS_ERR(p)) {
		ret = PTR_ERR(p);
		goto out;
	}

	ret = strlen(p);
	memmove(buf, p, ret);
	buf[ret++] = '\n';
out:
	up_read(&zram->init_lock);
	return ret;
}

static ssize_t backing_dev_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	char *file_name;
	size_t sz;
	struct file *backing_dev = NULL;
	struct inode *inode;
	unsigned int bitmap_sz;
	unsigned long nr_pages, *bitmap = NULL;
	int err;
	struct zram *zram = dev_to_zram(dev);

	file_name = kmalloc(PATH_MAX, GFP_KERNEL);
	if (!file_name)
		return -ENOMEM;

	down_write(&zram->init_lock);
	if (init_done(zram)) {
		pr_info("Can't setup backing device for initialized device\n");
		err = -EBUSY;
		goto out;
	}

	strscpy(file_name, buf, PATH_MAX);
	/* ignore trailing newline */
	sz = strlen(file_name);
	if (sz > 0 && file_name[sz - 1] == '\n')
		file_name[sz - 1] = 0x00;

	backing_dev = filp_open_block(file_name, O_RDWR | O_LARGEFILE | O_EXCL, 0);
	if (IS_ERR(backing_dev)) {
		err = PTR_ERR(backing_dev);
		backing_dev = NULL;
		goto out;
	}

	inode = backing_dev->f_mapping->host;

	/* Support only block device in this moment */
	if (!S_ISBLK(inode->i_mode)) {
		err = -ENOTBLK;
		goto out;
	}

	nr_pages = i_size_read(inode) >> PAGE_SHIFT;
	/* Refuse to use zero sized device (also prevents self reference) */
	if (!nr_pages) {
		err = -EINVAL;
		goto out;
	}

	bitmap_sz = BITS_TO_LONGS(nr_pages) * sizeof(long);
	bitmap = kvzalloc(bitmap_sz, GFP_KERNEL);
	if (!bitmap) {
		err = -ENOMEM;
		goto out;
	}

	reset_bdev(zram);

	zram->bdev = I_BDEV(inode);
	zram->backing_dev = backing_dev;
	zram->bitmap = bitmap;
	zram->nr_pages = nr_pages;
	up_write(&zram->init_lock);

	pr_info("setup backing device %s\n", file_name);
	kfree(file_name);

	return len;
out:
	kvfree(bitmap);

	if (backing_dev)
		filp_close(backing_dev, NULL);

	up_write(&zram->init_lock);

	kfree(file_name);

	return err;
}

static unsigned long alloc_block_bdev(struct zram *zram)
{
	unsigned long blk_idx = 1;
retry:
	/* skip 0 bit to confuse zram.handle = 0 */
	blk_idx = find_next_zero_bit(zram->bitmap, zram->nr_pages, blk_idx);
	if (blk_idx == zram->nr_pages)
		return 0;

	if (test_and_set_bit(blk_idx, zram->bitmap))
		goto retry;

	atomic64_inc(&zram->stats.bd_count);
	return blk_idx;
}

static void free_block_bdev(struct zram *zram, unsigned long blk_idx)
{
	int was_set;

	was_set = test_and_clear_bit(blk_idx, zram->bitmap);
	WARN_ON_ONCE(!was_set);
	atomic64_dec(&zram->stats.bd_count);
}

static void read_from_bdev_async(struct zram *zram, struct page *page,
			unsigned long entry, struct bio *parent)
{
	struct bio *bio;

	bio = bio_alloc(zram->bdev, 1, parent->bi_opf, GFP_NOIO);
	bio->bi_iter.bi_sector = entry * (PAGE_SIZE >> 9);
	__bio_add_page(bio, page, PAGE_SIZE, 0);
	bio_chain(bio, parent);
	submit_bio(bio);
}

#define PAGE_WB_SIG "page_index="

#define PAGE_WRITEBACK			0
#define HUGE_WRITEBACK			(1<<0)
#define IDLE_WRITEBACK			(1<<1)
#define INCOMPRESSIBLE_WRITEBACK	(1<<2)

static ssize_t writeback_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	struct zram *zram = dev_to_zram(dev);
	unsigned long nr_pages = zram->disksize >> PAGE_SHIFT;
	unsigned long index = 0;
	struct bio bio;
	struct bio_vec bio_vec;
	struct page *page;
	ssize_t ret = len;
	int mode, err;
	unsigned long blk_idx = 0;

	if (sysfs_streq(buf, "idle"))
		mode = IDLE_WRITEBACK;
	else if (sysfs_streq(buf, "huge"))
		mode = HUGE_WRITEBACK;
	else if (sysfs_streq(buf, "huge_idle"))
		mode = IDLE_WRITEBACK | HUGE_WRITEBACK;
	else if (sysfs_streq(buf, "incompressible"))
		mode = INCOMPRESSIBLE_WRITEBACK;
	else {
		if (strncmp(buf, PAGE_WB_SIG, sizeof(PAGE_WB_SIG) - 1))
			return -EINVAL;

		if (kstrtol(buf + sizeof(PAGE_WB_SIG) - 1, 10, &index) ||
				index >= nr_pages)
			return -EINVAL;

		nr_pages = 1;
		mode = PAGE_WRITEBACK;
	}

	down_read(&zram->init_lock);
	if (!init_done(zram)) {
		ret = -EINVAL;
		goto release_init_lock;
	}

	if (!zram->backing_dev) {
		ret = -ENODEV;
		goto release_init_lock;
	}

	page = alloc_page(GFP_KERNEL);
	if (!page) {
		ret = -ENOMEM;
		goto release_init_lock;
	}

	for (; nr_pages != 0; index++, nr_pages--) {
		spin_lock(&zram->wb_limit_lock);
		if (zram->wb_limit_enable && !zram->bd_wb_limit) {
			spin_unlock(&zram->wb_limit_lock);
			ret = -EIO;
			break;
		}
		spin_unlock(&zram->wb_limit_lock);

		if (!blk_idx) {
			blk_idx = alloc_block_bdev(zram);
			if (!blk_idx) {
				ret = -ENOSPC;
				break;
			}
		}

		zram_slot_lock(zram, index);
		if (!zram_allocated(zram, index))
			goto next;

		if (zram_test_flag(zram, index, ZRAM_WB) ||
				zram_test_flag(zram, index, ZRAM_SAME) ||
				zram_test_flag(zram, index, ZRAM_UNDER_WB))
			goto next;

		if (mode & IDLE_WRITEBACK &&
		    !zram_test_flag(zram, index, ZRAM_IDLE))
			goto next;
		if (mode & HUGE_WRITEBACK &&
		    !zram_test_flag(zram, index, ZRAM_HUGE))
			goto next;
		if (mode & INCOMPRESSIBLE_WRITEBACK &&
		    !zram_test_flag(zram, index, ZRAM_INCOMPRESSIBLE))
			goto next;

		/*
		 * Clearing ZRAM_UNDER_WB is duty of caller.
		 * IOW, zram_free_page never clear it.
		 */
		zram_set_flag(zram, index, ZRAM_UNDER_WB);
		/* Need for hugepage writeback racing */
		zram_set_flag(zram, index, ZRAM_IDLE);
		zram_slot_unlock(zram, index);
		if (zram_read_page(zram, page, index, NULL)) {
			zram_slot_lock(zram, index);
			zram_clear_flag(zram, index, ZRAM_UNDER_WB);
			zram_clear_flag(zram, index, ZRAM_IDLE);
			zram_slot_unlock(zram, index);
			continue;
		}

		bio_init(&bio, zram->bdev, &bio_vec, 1,
			 REQ_OP_WRITE | REQ_SYNC);
		bio.bi_iter.bi_sector = blk_idx * (PAGE_SIZE >> 9);
		__bio_add_page(&bio, page, PAGE_SIZE, 0);

		/*
		 * XXX: A single page IO would be inefficient for write
		 * but it would be not bad as starter.
		 */
		err = submit_bio_wait(&bio);
		if (err) {
			zram_slot_lock(zram, index);
			zram_clear_flag(zram, index, ZRAM_UNDER_WB);
			zram_clear_flag(zram, index, ZRAM_IDLE);
			zram_slot_unlock(zram, index);
			/*
			 * BIO errors are not fatal, we continue and simply
			 * attempt to writeback the remaining objects (pages).
			 * At the same time we need to signal user-space that
			 * some writes (at least one, but also could be all of
			 * them) were not successful and we do so by returning
			 * the most recent BIO error.
			 */
			ret = err;
			continue;
		}

		atomic64_inc(&zram->stats.bd_writes);
		/*
		 * We released zram_slot_lock so need to check if the slot was
		 * changed. If there is freeing for the slot, we can catch it
		 * easily by zram_allocated.
		 * A subtle case is the slot is freed/reallocated/marked as
		 * ZRAM_IDLE again. To close the race, idle_store doesn't
		 * mark ZRAM_IDLE once it found the slot was ZRAM_UNDER_WB.
		 * Thus, we could close the race by checking ZRAM_IDLE bit.
		 */
		zram_slot_lock(zram, index);
		if (!zram_allocated(zram, index) ||
			  !zram_test_flag(zram, index, ZRAM_IDLE)) {
			zram_clear_flag(zram, index, ZRAM_UNDER_WB);
			zram_clear_flag(zram, index, ZRAM_IDLE);
			goto next;
		}

		zram_free_page(zram, index);
		zram_clear_flag(zram, index, ZRAM_UNDER_WB);
		zram_set_flag(zram, index, ZRAM_WB);
		zram_set_element(zram, index, blk_idx);
		blk_idx = 0;
		atomic64_inc(&zram->stats.pages_stored);
		spin_lock(&zram->wb_limit_lock);
		if (zram->wb_limit_enable && zram->bd_wb_limit > 0)
			zram->bd_wb_limit -=  1UL << (PAGE_SHIFT - 12);
		spin_unlock(&zram->wb_limit_lock);
next:
		zram_slot_unlock(zram, index);
	}

	if (blk_idx)
		free_block_bdev(zram, blk_idx);
	__free_page(page);
release_init_lock:
	up_read(&zram->init_lock);

	return ret;
}

struct zram_work {
	struct work_struct work;
	struct zram *zram;
	unsigned long entry;
	struct page *page;
	int error;
};

static void zram_sync_read(struct work_struct *work)
{
	struct zram_work *zw = container_of(work, struct zram_work, work);
	struct bio_vec bv;
	struct bio bio;

	bio_init(&bio, zw->zram->bdev, &bv, 1, REQ_OP_READ);
	bio.bi_iter.bi_sector = zw->entry * (PAGE_SIZE >> 9);
	__bio_add_page(&bio, zw->page, PAGE_SIZE, 0);
	zw->error = submit_bio_wait(&bio);
}

/*
 * Block layer want one ->submit_bio to be active at a time, so if we use
 * chained IO with parent IO in same context, it's a deadlock. To avoid that,
 * use a worker thread context.
 */
static int read_from_bdev_sync(struct zram *zram, struct page *page,
				unsigned long entry)
{
	struct zram_work work;

	work.page = page;
	work.zram = zram;
	work.entry = entry;

	INIT_WORK_ONSTACK(&work.work, zram_sync_read);
	queue_work(system_unbound_wq, &work.work);
	flush_work(&work.work);
	destroy_work_on_stack(&work.work);

	return work.error;
}

static int read_from_bdev(struct zram *zram, struct page *page,
			unsigned long entry, struct bio *parent)
{
	atomic64_inc(&zram->stats.bd_reads);
	if (!parent) {
		if (WARN_ON_ONCE(!IS_ENABLED(ZRAM_PARTIAL_IO)))
			return -EIO;
		return read_from_bdev_sync(zram, page, entry);
	}
	read_from_bdev_async(zram, page, entry, parent);
	return 0;
}
#else
static inline void reset_bdev(struct zram *zram) {};
static int read_from_bdev(struct zram *zram, struct page *page,
			unsigned long entry, struct bio *parent)
{
	return -EIO;
}

static void free_block_bdev(struct zram *zram, unsigned long blk_idx) {};
#endif

#if defined(CONFIG_ZRAM_MEMORY_TRACKING) || IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)

static struct dentry *zram_debugfs_root;
#endif

/* dynamic_enable debugfs */
#if IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)
static int dynamic_enable_get(void *data, u64 *val)
{
	*val = dynamic_enable;
	return 0;
}

static int dynamic_enable_set(void *data, u64 val)
{
	dynamic_enable = !!val;
	pr_info("zram: dynamic_enable set to %llu\n", val);
	return 0;
}

DEFINE_SIMPLE_ATTRIBUTE(dynamic_enable_fops, dynamic_enable_get, dynamic_enable_set, "%llu\n");

static int zram_status_show(struct seq_file *m, void *v)
{
	seq_printf(m, "%-20s %-20s %-20s %-20s %-20s %-20s\n",
		   "Sub_QPaCE_Comp", "Sub_CPU_Comp", "Sub_QPaCE_Decomp", "Sub_CPU_Decomp", "CPU_Comp", "CPU_Decomp");
	seq_printf(m, "%-20llu %-20llu %-20llu %-20llu %-20llu %-20llu\n",
		   atomic64_read(&zram_submit_qpace_compress_count),
		   atomic64_read(&zram_submit_cpu_compress_count),
		   atomic64_read(&zram_submit_qpace_decompress_count),
		   atomic64_read(&zram_submit_cpu_decompress_count),
		   atomic64_read(&zram_cpu_compress_count),
		   atomic64_read(&zram_cpu_decompress_count));
	return 0;
}

DEFINE_SHOW_ATTRIBUTE(zram_status);
#endif /* CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION */

#if defined(CONFIG_ZRAM_MEMORY_TRACKING) || IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)
static void zram_debugfs_create(void)
{
	zram_debugfs_root = debugfs_create_dir("zram", NULL);
	if (IS_ERR_OR_NULL(zram_debugfs_root)) {
		pr_err("zram: failed to create debugfs dir\n");
		zram_debugfs_root = NULL;
		return;
	}

#ifdef CONFIG_ZRAM_MEMORY_TRACKING
	debugfs_create_file("submit_stats", 0400, zram_debugfs_root,
			    NULL, &zram_submit_stats_fops);
#endif

#if IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)
	debugfs_create_file("dynamic_enable", 0644, zram_debugfs_root,
			    NULL, &dynamic_enable_fops);
	debugfs_create_file("status", 0444, zram_debugfs_root,
			    NULL, &zram_status_fops);
#endif

	pr_info("zram: debugfs created at /sys/kernel/debug/zram\n");
}

static void zram_debugfs_destroy(void)
{
	debugfs_remove_recursive(zram_debugfs_root);
}
#else
static void zram_debugfs_create(void) {};
static void zram_debugfs_destroy(void) {};
#endif

#ifdef CONFIG_ZRAM_MEMORY_TRACKING
static ssize_t read_block_state(struct file *file, char __user *buf,
				size_t count, loff_t *ppos)
{
	char *kbuf;
	ssize_t index, written = 0;
	struct zram *zram = file->private_data;
	unsigned long nr_pages = zram->disksize >> PAGE_SHIFT;
	struct timespec64 ts;

	kbuf = kvmalloc(count, GFP_KERNEL);
	if (!kbuf)
		return -ENOMEM;

	down_read(&zram->init_lock);
	if (!init_done(zram)) {
		up_read(&zram->init_lock);
		kvfree(kbuf);
		return -EINVAL;
	}

	for (index = *ppos; index < nr_pages; index++) {
		int copied;

		zram_slot_lock(zram, index);
		if (!zram_allocated(zram, index))
			goto next;

		ts = ktime_to_timespec64(zram->table[index].ac_time);
		copied = snprintf(kbuf + written, count,
			"%12zd %12lld.%06lu %c%c%c%c%c%c\n",
			index, (s64)ts.tv_sec,
			ts.tv_nsec / NSEC_PER_USEC,
			zram_test_flag(zram, index, ZRAM_SAME) ? 's' : '.',
			zram_test_flag(zram, index, ZRAM_WB) ? 'w' : '.',
			zram_test_flag(zram, index, ZRAM_HUGE) ? 'h' : '.',
			zram_test_flag(zram, index, ZRAM_IDLE) ? 'i' : '.',
			zram_get_priority(zram, index) ? 'r' : '.',
			zram_test_flag(zram, index,
				       ZRAM_INCOMPRESSIBLE) ? 'n' : '.');

		if (count <= copied) {
			zram_slot_unlock(zram, index);
			break;
		}
		written += copied;
		count -= copied;
next:
		zram_slot_unlock(zram, index);
		*ppos += 1;
	}

	up_read(&zram->init_lock);
	if (copy_to_user(buf, kbuf, written))
		written = -EFAULT;
	kvfree(kbuf);

	return written;
}

static const struct file_operations proc_zram_block_state_op = {
	.open = simple_open,
	.read = read_block_state,
	.llseek = default_llseek,
};

static void zram_debugfs_register(struct zram *zram)
{
	if (!zram_debugfs_root)
		return;

	zram->debugfs_dir = debugfs_create_dir(zram->disk->disk_name,
						zram_debugfs_root);
	debugfs_create_file("block_state", 0400, zram->debugfs_dir,
				zram, &proc_zram_block_state_op);
}

static void zram_debugfs_unregister(struct zram *zram)
{
	debugfs_remove_recursive(zram->debugfs_dir);
}
#else
static void zram_debugfs_register(struct zram *zram) {};
static void zram_debugfs_unregister(struct zram *zram) {};
#endif

/*
 * We switched to per-cpu streams and this attr is not needed anymore.
 * However, we will keep it around for some time, because:
 * a) we may revert per-cpu streams in the future
 * b) it's visible to user space and we need to follow our 2 years
 *    retirement rule; but we already have a number of 'soon to be
 *    altered' attrs, so max_comp_streams need to wait for the next
 *    layoff cycle.
 */
static ssize_t max_comp_streams_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%d\n", num_online_cpus());
}

static ssize_t max_comp_streams_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	return len;
}

static void comp_algorithm_set(struct zram *zram, u32 prio, const char *alg)
{
	/* Do not free statically defined compression algorithms */
	if (zram->comp_algs[prio] != default_compressor)
		kfree(zram->comp_algs[prio]);

	zram->comp_algs[prio] = alg;
}

static ssize_t __comp_algorithm_show(struct zram *zram, u32 prio, char *buf)
{
	ssize_t sz;

	down_read(&zram->init_lock);
	sz = zcomp_available_show(zram->comp_algs[prio], buf);
	up_read(&zram->init_lock);

	return sz;
}

static int __comp_algorithm_store(struct zram *zram, u32 prio, const char *buf)
{
	char *compressor;
	size_t sz;

	sz = strlen(buf);
	if (sz >= CRYPTO_MAX_ALG_NAME)
		return -E2BIG;

	compressor = kstrdup(buf, GFP_KERNEL);
	if (!compressor)
		return -ENOMEM;

	/* ignore trailing newline */
	if (sz > 0 && compressor[sz - 1] == '\n')
		compressor[sz - 1] = 0x00;

	if (!zcomp_available_algorithm(compressor)) {
		kfree(compressor);
		return -EINVAL;
	}

	down_write(&zram->init_lock);
	if (init_done(zram)) {
		up_write(&zram->init_lock);
		kfree(compressor);
		pr_info("Can't change algorithm for initialized device\n");
		return -EBUSY;
	}

	comp_algorithm_set(zram, prio, compressor);
	up_write(&zram->init_lock);
	return 0;
}

static ssize_t comp_algorithm_show(struct device *dev,
				   struct device_attribute *attr,
				   char *buf)
{
	struct zram *zram = dev_to_zram(dev);

	return __comp_algorithm_show(zram, ZRAM_PRIMARY_COMP, buf);
}

static ssize_t comp_algorithm_store(struct device *dev,
				    struct device_attribute *attr,
				    const char *buf,
				    size_t len)
{
	struct zram *zram = dev_to_zram(dev);
	int ret;

	ret = __comp_algorithm_store(zram, ZRAM_PRIMARY_COMP, buf);
	return ret ? ret : len;
}

#ifdef CONFIG_ZRAM_MULTI_COMP
static ssize_t recomp_algorithm_show(struct device *dev,
				     struct device_attribute *attr,
				     char *buf)
{
	struct zram *zram = dev_to_zram(dev);
	ssize_t sz = 0;
	u32 prio;

	for (prio = ZRAM_SECONDARY_COMP; prio < ZRAM_MAX_COMPS; prio++) {
		if (!zram->comp_algs[prio])
			continue;

		sz += scnprintf(buf + sz, PAGE_SIZE - sz - 2, "#%d: ", prio);
		sz += __comp_algorithm_show(zram, prio, buf + sz);
	}

	return sz;
}

static ssize_t recomp_algorithm_store(struct device *dev,
				      struct device_attribute *attr,
				      const char *buf,
				      size_t len)
{
	struct zram *zram = dev_to_zram(dev);
	int prio = ZRAM_SECONDARY_COMP;
	char *args, *param, *val;
	char *alg = NULL;
	int ret;

	args = skip_spaces(buf);
	while (*args) {
		args = next_arg(args, &param, &val);

		if (!val || !*val)
			return -EINVAL;

		if (!strcmp(param, "algo")) {
			alg = val;
			continue;
		}

		if (!strcmp(param, "priority")) {
			ret = kstrtoint(val, 10, &prio);
			if (ret)
				return ret;
			continue;
		}
	}

	if (!alg)
		return -EINVAL;

	if (prio < ZRAM_SECONDARY_COMP || prio >= ZRAM_MAX_COMPS)
		return -EINVAL;

	ret = __comp_algorithm_store(zram, prio, alg);
	return ret ? ret : len;
}
#endif

static ssize_t compact_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	struct zram *zram = dev_to_zram(dev);

	down_read(&zram->init_lock);
	if (!init_done(zram)) {
		up_read(&zram->init_lock);
		return -EINVAL;
	}

	zs_compact(zram->mem_pool);
	up_read(&zram->init_lock);

	return len;
}

static ssize_t io_stat_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct zram *zram = dev_to_zram(dev);
	ssize_t ret;

	down_read(&zram->init_lock);
	ret = scnprintf(buf, PAGE_SIZE,
			"%8llu %8llu 0 %8llu\n",
			(u64)atomic64_read(&zram->stats.failed_reads),
			(u64)atomic64_read(&zram->stats.failed_writes),
			(u64)atomic64_read(&zram->stats.notify_free));
	up_read(&zram->init_lock);

	return ret;
}

static ssize_t mm_stat_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct zram *zram = dev_to_zram(dev);
	struct zs_pool_stats pool_stats;
	u64 orig_size, mem_used = 0;
	long max_used;
	ssize_t ret;

	memset(&pool_stats, 0x00, sizeof(struct zs_pool_stats));

	down_read(&zram->init_lock);
	if (init_done(zram)) {
		mem_used = zs_get_total_pages(zram->mem_pool);
		zs_pool_stats(zram->mem_pool, &pool_stats);
	}

	orig_size = atomic64_read(&zram->stats.pages_stored);
	max_used = atomic_long_read(&zram->stats.max_used_pages);

	ret = scnprintf(buf, PAGE_SIZE,
			"%8llu %8llu %8llu %8lu %8ld %8llu %8lu %8llu %8llu\n",
			orig_size << PAGE_SHIFT,
			(u64)atomic64_read(&zram->stats.compr_data_size),
			mem_used << PAGE_SHIFT,
			zram->limit_pages << PAGE_SHIFT,
			max_used << PAGE_SHIFT,
			(u64)atomic64_read(&zram->stats.same_pages),
			atomic_long_read(&pool_stats.pages_compacted),
			(u64)atomic64_read(&zram->stats.huge_pages),
			(u64)atomic64_read(&zram->stats.huge_pages_since));
	up_read(&zram->init_lock);

	return ret;
}

#ifdef CONFIG_ZRAM_WRITEBACK
#define FOUR_K(x) ((x) * (1 << (PAGE_SHIFT - 12)))
static ssize_t bd_stat_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct zram *zram = dev_to_zram(dev);
	ssize_t ret;

	down_read(&zram->init_lock);
	ret = scnprintf(buf, PAGE_SIZE,
		"%8llu %8llu %8llu\n",
			FOUR_K((u64)atomic64_read(&zram->stats.bd_count)),
			FOUR_K((u64)atomic64_read(&zram->stats.bd_reads)),
			FOUR_K((u64)atomic64_read(&zram->stats.bd_writes)));
	up_read(&zram->init_lock);

	return ret;
}
#endif

static ssize_t debug_stat_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	int version = 1;
	struct zram *zram = dev_to_zram(dev);
	ssize_t ret;

	down_read(&zram->init_lock);
	ret = scnprintf(buf, PAGE_SIZE,
			"version: %d\n%8llu %8llu\n",
			version,
			(u64)atomic64_read(&zram->stats.writestall),
			(u64)atomic64_read(&zram->stats.miss_free));
	up_read(&zram->init_lock);

	return ret;
}

static DEVICE_ATTR_RO(io_stat);
static DEVICE_ATTR_RO(mm_stat);
#ifdef CONFIG_ZRAM_WRITEBACK
static DEVICE_ATTR_RO(bd_stat);
#endif
static DEVICE_ATTR_RO(debug_stat);

static void zram_meta_free(struct zram *zram, u64 disksize)
{
	size_t num_pages = disksize >> PAGE_SHIFT;
	size_t index;

	if (!zram->table)
		return;

	/* Free all pages that are still in this zram device */
	for (index = 0; index < num_pages; index++)
		zram_free_page(zram, index);

	zs_destroy_pool(zram->mem_pool);
	vfree(zram->table);
	zram->table = NULL;
}

static bool zram_meta_alloc(struct zram *zram, u64 disksize)
{
	size_t num_pages, index;

	num_pages = disksize >> PAGE_SHIFT;
	zram->table = vzalloc(array_size(num_pages, sizeof(*zram->table)));
	if (!zram->table)
		return false;

	zram->mem_pool = zs_create_pool(zram->disk->disk_name);
	if (!zram->mem_pool) {
		vfree(zram->table);
		zram->table = NULL;
		return false;
	}

	if (!huge_class_size)
		huge_class_size = zs_huge_class_size(zram->mem_pool);

	for (index = 0; index < num_pages; index++)
		spin_lock_init(&zram->table[index].lock);

	return true;
}

/*
 * To protect concurrent access to the same index entry,
 * caller should hold this table index entry's bit_spinlock to
 * indicate this index entry is accessing.
 */
static void zram_free_page(struct zram *zram, size_t index)
{
	unsigned long handle;

#ifdef CONFIG_ZRAM_TRACK_ENTRY_ACTIME
	zram->table[index].ac_time = 0;
#endif
	if (zram_test_flag(zram, index, ZRAM_IDLE))
		zram_clear_flag(zram, index, ZRAM_IDLE);

	if (zram_test_flag(zram, index, ZRAM_HUGE)) {
		zram_clear_flag(zram, index, ZRAM_HUGE);
		atomic64_dec(&zram->stats.huge_pages);
	}

	if (zram_test_flag(zram, index, ZRAM_INCOMPRESSIBLE))
		zram_clear_flag(zram, index, ZRAM_INCOMPRESSIBLE);

#if IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)
	if (zram_test_flag(zram, index, ZRAM_OFFLOADED))
		zram_clear_flag(zram, index, ZRAM_OFFLOADED);
#endif

	zram_set_priority(zram, index, 0);

	if (zram_test_flag(zram, index, ZRAM_WB)) {
		zram_clear_flag(zram, index, ZRAM_WB);
		free_block_bdev(zram, zram_get_element(zram, index));
		goto out;
	}

	/*
	 * No memory is allocated for same element filled pages.
	 * Simply clear same page flag.
	 */
	if (zram_test_flag(zram, index, ZRAM_SAME)) {
		zram_clear_flag(zram, index, ZRAM_SAME);
		atomic64_dec(&zram->stats.same_pages);
		goto out;
	}

	handle = zram_get_handle(zram, index);
	if (!handle)
		return;

	zs_free(zram->mem_pool, handle);

	atomic64_sub(zram_get_obj_size(zram, index),
			&zram->stats.compr_data_size);
out:
	atomic64_dec(&zram->stats.pages_stored);
	zram_set_handle(zram, index, 0);
	zram_set_obj_size(zram, index, 0);
	WARN_ON_ONCE(zram->table[index].flags &
		~(1UL << ZRAM_UNDER_WB));
}

/*
 * Reads (decompresses if needed) a page from zspool (zsmalloc).
 * Corresponding ZRAM slot should be locked.
 */
static int zram_read_from_zspool(struct zram *zram, struct page *page,
				 u32 index)
{
	struct zcomp_strm *zstrm;
	unsigned long handle;
	unsigned int size;
	void *src, *dst;
	u32 prio;
	int ret;

	handle = zram_get_handle(zram, index);
	if (!handle || zram_test_flag(zram, index, ZRAM_SAME)) {
		unsigned long value;
		void *mem;

		value = handle ? zram_get_element(zram, index) : 0;
		mem = kmap_local_page(page);
		zram_fill_page(mem, PAGE_SIZE, value);
		kunmap_local(mem);
		return 0;
	}

	size = zram_get_obj_size(zram, index);

	if (size != PAGE_SIZE) {
		prio = zram_get_priority(zram, index);
		zstrm = zcomp_stream_get(zram->comps[prio]);
	}

	src = zs_map_object(zram->mem_pool, handle, ZS_MM_RO);
	if (size == PAGE_SIZE) {
		dst = kmap_local_page(page);
		copy_page(dst, src);
		kunmap_local(dst);
		ret = 0;
	} else {
		dst = kmap_local_page(page);
#if IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)
		if (zram_test_flag(zram, index, ZRAM_OFFLOADED)) {
			atomic64_inc(&zram_submit_qpace_decompress_count);
			pr_debug("%d: About to urgent-decomp: src: %p, dest: %p, size: %x!\n",
				 current->pid, src, dst, size);

			ret = qpace_urgent_decompress(virt_to_phys(src),
						      virt_to_phys(dst),
						      size);

			if (ret > 0) {
				pr_debug("Decompressed: src: %p, dest: %p, size: %x!\n",
					 src, dst, size);
				ret = 0;
				atomic64_inc(&zram_cpu_decompress_count);
			}
		} else
#endif
		{
			atomic64_inc(&zram_submit_cpu_decompress_count);
			ret = zcomp_decompress(zstrm, src, size, dst);
			if (!ret)
				atomic64_inc(&zram_cpu_decompress_count);
		}

		kunmap_local(dst);
		zcomp_stream_put(zram->comps[prio]);
	}
	zs_unmap_object(zram->mem_pool, handle);
	return ret;
}

static int zram_read_page(struct zram *zram, struct page *page, u32 index,
			  struct bio *parent)
{
	int ret;

	zram_slot_lock(zram, index);

	if (!zram_test_flag(zram, index, ZRAM_WB)) {
		/* Slot should be locked through out the function call */
		ret = zram_read_from_zspool(zram, page, index);
		zram_slot_unlock(zram, index);
	} else {
		/*
		 * The slot should be unlocked before reading from the backing
		 * device.
		 */
		zram_slot_unlock(zram, index);

		ret = read_from_bdev(zram, page, zram_get_element(zram, index),
				     parent);
	}

	/* Should NEVER happen. Return bio error if it does. */
	if (WARN_ON(ret < 0))
		pr_err("Decompression failed! err=%d, page=%u\n", ret, index);

	return ret;
}

/*
 * Use a temporary buffer to decompress the page, as the decompressor
 * always expects a full page for the output.
 */
static int zram_bvec_read_partial(struct zram *zram, struct bio_vec *bvec,
				  u32 index, int offset)
{
	struct page *page = alloc_page(GFP_NOIO);
	int ret;

	if (!page)
		return -ENOMEM;
	ret = zram_read_page(zram, page, index, NULL);
	if (likely(!ret))
		memcpy_to_bvec(bvec, page_address(page) + offset);
	__free_page(page);
	return ret;
}

static int zram_bvec_read(struct zram *zram, struct bio_vec *bvec,
			  u32 index, int offset, struct bio *bio)
{
	if (is_partial_io(bvec))
		return zram_bvec_read_partial(zram, bvec, index, offset);
	return zram_read_page(zram, bvec->bv_page, index, bio);
}

static int zram_write_page(struct zram *zram, struct page *page, u32 index)
{
	int ret = 0;
	unsigned long alloced_pages;
	unsigned long handle = -ENOMEM;
	unsigned int comp_len = 0;
	void *src, *dst, *mem;
	struct zcomp_strm *zstrm;
	unsigned long element = 0;
	enum zram_pageflags flags = 0;

	mem = kmap_local_page(page);
	if (page_same_filled(mem, &element)) {
		kunmap_local(mem);
		/* Free memory associated with this sector now. */
		flags = ZRAM_SAME;
		atomic64_inc(&zram->stats.same_pages);
		goto out;
	}
	kunmap_local(mem);

compress_again:
	zstrm = zcomp_stream_get(zram->comps[ZRAM_PRIMARY_COMP]);
	src = kmap_local_page(page);
	ret = zcomp_compress(zstrm, src, &comp_len);
	kunmap_local(src);

	if (unlikely(ret)) {
		zcomp_stream_put(zram->comps[ZRAM_PRIMARY_COMP]);
		pr_err("Compression failed! err=%d\n", ret);
		zs_free(zram->mem_pool, handle);
		return ret;
	}

	if (comp_len >= huge_class_size)
		comp_len = PAGE_SIZE;
	/*
	 * handle allocation has 2 paths:
	 * a) fast path is executed with preemption disabled (for
	 *  per-cpu streams) and has __GFP_DIRECT_RECLAIM bit clear,
	 *  since we can't sleep;
	 * b) slow path enables preemption and attempts to allocate
	 *  the page with __GFP_DIRECT_RECLAIM bit set. we have to
	 *  put per-cpu compression stream and, thus, to re-do
	 *  the compression once handle is allocated.
	 *
	 * if we have a 'non-null' handle here then we are coming
	 * from the slow path and handle has already been allocated.
	 */
	if (IS_ERR_VALUE(handle))
		handle = zs_malloc(zram->mem_pool, comp_len,
				__GFP_KSWAPD_RECLAIM |
				__GFP_NOWARN |
				__GFP_HIGHMEM |
				__GFP_MOVABLE);
	if (IS_ERR_VALUE(handle)) {
		zcomp_stream_put(zram->comps[ZRAM_PRIMARY_COMP]);
		atomic64_inc(&zram->stats.writestall);
		handle = zs_malloc(zram->mem_pool, comp_len,
				GFP_NOIO | __GFP_HIGHMEM |
				__GFP_MOVABLE);
		if (IS_ERR_VALUE(handle))
			return PTR_ERR((void *)handle);

		if (comp_len != PAGE_SIZE)
			goto compress_again;
		/*
		 * If the page is not compressible, you need to acquire the
		 * lock and execute the code below. The zcomp_stream_get()
		 * call is needed to disable the cpu hotplug and grab the
		 * zstrm buffer back. It is necessary that the dereferencing
		 * of the zstrm variable below occurs correctly.
		 */
		zstrm = zcomp_stream_get(zram->comps[ZRAM_PRIMARY_COMP]);
	}

	alloced_pages = zs_get_total_pages(zram->mem_pool);
	update_used_max(zram, alloced_pages);

	if (zram->limit_pages && alloced_pages > zram->limit_pages) {
		zcomp_stream_put(zram->comps[ZRAM_PRIMARY_COMP]);
		zs_free(zram->mem_pool, handle);
		return -ENOMEM;
	}

	dst = zs_map_object(zram->mem_pool, handle,
			    ZS_MM_WO);

	src = zstrm->buffer;
	if (comp_len == PAGE_SIZE)
		src = kmap_local_page(page);
	memcpy(dst, src, comp_len);
	if (comp_len == PAGE_SIZE)
		kunmap_local(src);

	zcomp_stream_put(zram->comps[ZRAM_PRIMARY_COMP]);
	zs_unmap_object(zram->mem_pool, handle);
	atomic64_add(comp_len, &zram->stats.compr_data_size);
	atomic64_inc(&zram_cpu_compress_count);
out:
	/*
	 * Free memory associated with this sector
	 * before overwriting unused sectors.
	 */
	zram_slot_lock(zram, index);
	zram_free_page(zram, index);

	if (comp_len == PAGE_SIZE) {
		zram_set_flag(zram, index, ZRAM_HUGE);
		atomic64_inc(&zram->stats.huge_pages);
		atomic64_inc(&zram->stats.huge_pages_since);
	}

	if (flags) {
		zram_set_flag(zram, index, flags);
		zram_set_element(zram, index, element);
	}  else {
		zram_set_handle(zram, index, handle);
		zram_set_obj_size(zram, index, comp_len);
	}
	zram_slot_unlock(zram, index);

	/* Update stats */
	atomic64_inc(&zram->stats.pages_stored);
	return ret;
}

struct qpace_request_meta {
	struct zram *zram;
	struct bio *bio;
	struct page *page;
	u32 bdev_page_index;
	unsigned long handle;
	struct list_head list_node;
};

struct qpace_request {
	struct qpace_request_meta *zmeta;
	/* For compression ring, holds temporary buffers */
	struct page *out_page;
};

struct qpace_request_queue {
	struct qpace_request *request_arr;
	int arr_offset;
};

typedef int (*qpace_queue_op)(int tr_num, struct page *bio_page,
			      struct page *tmp_output_page);

struct qpace_control {
	int queue_size;
	bool queue_non_empty;
	enum ring_vals ring;
	qpace_queue_op qpace_queue_op;
	int (*request_submit)(struct qpace_request_meta *zmeta);
	struct mutex queue_lock;
	struct list_head queue_overflow_list;
	struct mutex queue_overflow_list_lock;
	int overflow_list_count;
	struct qpace_request_queue *output_queue;
	struct completion work_available;
	spinlock_t work_available_lock;
	struct timer_list work_available_timer;
};

/* Compression and copy control */
static struct qpace_request comp_out_arr[DESCRIPTORS_PER_RING];
static struct qpace_request_queue comp_out_queue = {
	.request_arr = comp_out_arr,
};

static struct qpace_request copy_out_arr[DESCRIPTORS_PER_RING];
static struct qpace_request_queue copy_out_queue = {
	.request_arr = copy_out_arr,
};

static DECLARE_WAIT_QUEUE_HEAD(qpace_compress_wait);

static struct task_struct *comp_thread;
static void signal_comp_work_available(struct timer_list *unused);
static int comp_request_submit(struct qpace_request_meta *zmeta);
static int qpace_queue_compress_wrapper(int tr_num, struct page *bio_page,
					struct page *tmp_output_page);

struct qpace_control comp_control = {
	.queue_size = 0,
	.queue_non_empty = false,
	.ring = COMPRESS_RING,
	.qpace_queue_op = qpace_queue_compress_wrapper,
	.request_submit = comp_request_submit,
	.queue_lock = __MUTEX_INITIALIZER(comp_control.queue_lock),
	.queue_overflow_list = LIST_HEAD_INIT(comp_control.queue_overflow_list),
	.queue_overflow_list_lock = __MUTEX_INITIALIZER(comp_control.queue_overflow_list_lock),
	.overflow_list_count = 0,
	.output_queue = &comp_out_queue,
	.work_available = COMPLETION_INITIALIZER(comp_control.work_available),
	.work_available_lock = __SPIN_LOCK_UNLOCKED(comp_control.work_available_lock),
	.work_available_timer = __TIMER_INITIALIZER(signal_comp_work_available, 0),
};

static long qpace_congestion_wait(unsigned long timeout)
{
	long ret;
	DEFINE_WAIT(wait);
	wait_queue_head_t *qwh = &qpace_compress_wait;

	/* to ensure precise control of wakeup count */
	prepare_to_wait_exclusive(qwh, &wait, TASK_UNINTERRUPTIBLE);
	ret = io_schedule_timeout(timeout);
	finish_wait(qwh, &wait);

	return ret;
}

/* after enqueue_from_overflow_list, we get hw slot */
static void clear_qpace_congested(int overflow_consumed)
{
	/*
	 * avoid wake_up*() when no waiters, safe because missing wakeup
	 * one time is fine.
	 */
	if (waitqueue_active(&qpace_compress_wait))
		wake_up_nr(&qpace_compress_wait, overflow_consumed);
}

static inline void do_end_bio(struct qpace_request_meta *zmeta)
{
	struct zram *zram = zmeta->zram;
	struct bio *bio = zmeta->bio;

	if (bio->bi_status == BLK_STS_IOERR)
		atomic64_inc(&zram->stats.failed_writes);

	bio_end_io_acct(bio, bio_start_io_acct(bio));
	bio_endio(bio);
}

static void put_qpace_request_meta(struct qpace_request_meta *zmeta)
{
	mempool_free(zmeta, &zmeta_pool);
}

static int zram_write_finish(struct qpace_request_meta *zmeta,
			     unsigned int comp_len,
			     unsigned long element,
			     enum zram_pageflags flags)
{
	struct zram *zram = zmeta->zram;

	unsigned long handle = zmeta->handle;
	u32 index = zmeta->bdev_page_index;

	/*
	 * Free memory associated with this sector
	 * before overwriting unused sectors.
	 */
	zram_slot_lock(zram, index);
	zram_free_page(zram, index);

	if (comp_len == PAGE_SIZE) {
		zram_set_flag(zram, index, ZRAM_HUGE);
		atomic64_inc(&zram->stats.huge_pages);
		atomic64_inc(&zram->stats.huge_pages_since);
	}
	/* Mark this sector is handled by QPaCE */
#if IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)
	zram_set_flag(zram, index, ZRAM_OFFLOADED);
#endif

	if (flags) {
		zram_set_flag(zram, index, flags);
		zram_set_element(zram, index, element);
	}  else {
		zram_set_handle(zram, index, handle);
		zram_set_obj_size(zram, index, comp_len);
	}

	zram_accessed(zram, index);
	zram_slot_unlock(zram, index);

	/* Update stats */
	atomic64_inc(&zram->stats.pages_stored);

	do_end_bio(zmeta);
	put_qpace_request_meta(zmeta);

	return 0;
}

static void zram_qpace_req_err_handler(struct qpace_request_meta *zmeta)
{
	zmeta->bio->bi_status = BLK_STS_IOERR;
	do_end_bio(zmeta);
	put_qpace_request_meta(zmeta);
}

static inline void zram_ring_increment(struct qpace_request_queue *queue)
{
	if (queue->arr_offset == DESCRIPTORS_PER_RING - 1)
		queue->arr_offset = 0;
	else
		queue->arr_offset++;
}

static inline void _signal_work_available(struct qpace_control *qpace_ctl)
{
	timer_delete(&qpace_ctl->work_available_timer);
	if (READ_ONCE(qpace_ctl->queue_non_empty)) {
		WRITE_ONCE(qpace_ctl->queue_non_empty, false);
		complete(&qpace_ctl->work_available);
	}
}

static inline void signal_work_available(struct qpace_control *qpace_ctl)
{
	spin_lock_irq(&qpace_ctl->work_available_lock);
	_signal_work_available(qpace_ctl);
	spin_unlock_irq(&qpace_ctl->work_available_lock);
}

static void signal_comp_work_available(struct timer_list *unused)
{
	signal_work_available(&comp_control);
}

static inline int _zram_req_queue(struct qpace_control *qpace_ctl,
	struct qpace_request_meta *zmeta)
{
	int pos;
	int arr_offset = qpace_ctl->output_queue->arr_offset;
	struct page *tmp_output_page;

	lockdep_assert_held(&qpace_ctl->queue_lock);

	if (qpace_ctl->queue_size == DESCRIPTORS_PER_RING - 1)
		return -ENOMEM;

	tmp_output_page = qpace_ctl->output_queue->request_arr[arr_offset].out_page;

	pos = qpace_ctl->qpace_queue_op(qpace_ctl->ring, zmeta->page, tmp_output_page);
	/* if get_ring failed because of suspend */
	if (pos < 0)
		return pos;
	qpace_ctl->output_queue->request_arr[pos].zmeta = zmeta;

	qpace_ctl->queue_size++;
	zram_ring_increment(qpace_ctl->output_queue);

	/*
	 * Trigger compression immediately if the queue is full, queue
	 * delayed work otherwise. Kick compressor wait-queue if not kicked
	 * already.
	 */
	spin_lock_irq(&qpace_ctl->work_available_lock);
	if (qpace_ctl->queue_size == DESCRIPTORS_PER_RING - 1) {
		/*
		 * This case occurs when the timer has just been triggered,
		 * and queue_non_empty hasn’t yet been set to true by any other
		 * queue operation.
		 * Ensure that queue_non_empty is set to true so that complete()
		 * will be invoked.
		 */
		WRITE_ONCE(qpace_ctl->queue_non_empty, true);
		_signal_work_available(qpace_ctl);
	} else if (!READ_ONCE(qpace_ctl->queue_non_empty)) {
		WRITE_ONCE(qpace_ctl->queue_non_empty, true);
		mod_timer(&qpace_ctl->work_available_timer,
			jiffies + 1);
	}
	spin_unlock_irq(&qpace_ctl->work_available_lock);

	return 0;
}

static int _zram_req_queue_overflow_list_insert(struct qpace_control *qpace_ctl,
						struct qpace_request_meta *zmeta)
{
	lockdep_assert_held(&qpace_ctl->queue_overflow_list_lock);
	list_add(&zmeta->list_node, &qpace_ctl->queue_overflow_list);
	qpace_ctl->overflow_list_count++;
	WRITE_ONCE(global_overflow_shadow, qpace_ctl->overflow_list_count);

	return 0;
}

static int qpace_queue_compress_wrapper(int tr_num, struct page *bio_page,
					struct page *tmp_output_page)
{
	return qpace_queue_compress(tr_num, page_to_phys(bio_page),
				    page_to_phys(tmp_output_page));
}

static int comp_request_submit(struct qpace_request_meta *zmeta)
{
	int queue_ret;

	pr_debug("%s: queueing page\n", __func__);

	mutex_lock(&comp_control.queue_lock);
	queue_ret = _zram_req_queue(&comp_control, zmeta);

	/*
	 * suspend errors are not placed on overflow_list
	 * which will be handled by upper layer function
	 */
	if (queue_ret == -ENOMEM) {
		mutex_lock(&comp_control.queue_overflow_list_lock);
		queue_ret = _zram_req_queue_overflow_list_insert(&comp_control, zmeta);
		mutex_unlock(&comp_control.queue_overflow_list_lock);
	}
	mutex_unlock(&comp_control.queue_lock);

	return queue_ret;
}

static void zram_abandon_requests(struct qpace_control *qpace_ctl)
{
	/* Brownout detected, drop older half of the overflow list */
	struct qpace_request_meta *zmeta, *tmp;
	int i = 0, num_to_drop;

	mutex_lock(&qpace_ctl->queue_overflow_list_lock);
	num_to_drop = qpace_ctl->overflow_list_count / 2;
	list_for_each_entry_safe(zmeta, tmp,
				 &qpace_ctl->queue_overflow_list,
				 list_node) {
		if (++i >= num_to_drop)
			break;
		list_del(&zmeta->list_node);
		qpace_ctl->overflow_list_count--;
		WRITE_ONCE(global_overflow_shadow, qpace_ctl->overflow_list_count);
		zram_qpace_req_err_handler(zmeta);
	}
	mutex_unlock(&qpace_ctl->queue_overflow_list_lock);
}

static int enqueue_from_overflow_list(struct qpace_control *qpace_ctl)
{
	lockdep_assert_held(&qpace_ctl->queue_lock);
	int consumed = 0;
	/*
	 * Check overflow list. Grab its contents and queue it up, oldest
	 * submissions are at the tail of the list.
	 */
	mutex_lock(&qpace_ctl->queue_overflow_list_lock);

	if (!list_empty(&qpace_ctl->queue_overflow_list)) {
		struct qpace_request_meta *zmeta, *tmp;

		list_for_each_entry_safe_reverse(zmeta, tmp,
			&qpace_ctl->queue_overflow_list,
						 list_node) {
			if (qpace_ctl->queue_size == DESCRIPTORS_PER_RING - 1)
				break;

			list_del(&zmeta->list_node);
			qpace_ctl->overflow_list_count--;
			WRITE_ONCE(global_overflow_shadow, qpace_ctl->overflow_list_count);
			/* wait lock hold, no need to check return value */
			_zram_req_queue(qpace_ctl, zmeta);
			consumed++;
		}
	}
	mutex_unlock(&qpace_ctl->queue_overflow_list_lock);

	return consumed;
}

static inline void zram_copy_queue(struct qpace_request_meta *zmeta,
				   phys_addr_t compressed_input_addr,
				   phys_addr_t output_addr,
				   unsigned int size)
{
	int pos = qpace_queue_copy(COPY_RING, compressed_input_addr,
			 output_addr, size);

	copy_out_queue.request_arr[pos].zmeta = zmeta;

	zram_ring_increment(&copy_out_queue);
}

static void zram_compress_success_handler(struct qpace_event_descriptor *ed, int ed_index)
{
	unsigned long handle;
	unsigned int comp_len = 0;
	phys_addr_t comp_source;
	struct qpace_request_meta *zmeta = comp_out_queue.request_arr[ed_index].zmeta;

	unsigned long alloced_pages;
	void *dst;
	unsigned int no_reclaim;

	pr_debug("comp-success-handler, index: %d\n", ed_index);

	/* TODO: dump all QPACE_COMP_CORE_* registers */
	if (qpace_check_compress_err(ed))
		panic("Compression failed! err=%d, index=%d\n", ed->completion_code, ed_index);

	if (zmeta->bio->bi_status == BLK_STS_IOERR) {
		pr_debug("comp-success-handler, index: %d, bio failed\n", ed_index);

		zram_qpace_req_err_handler(zmeta);
		return;
	}

	if (ed->replication_found) {
		unsigned long rep_word = ed->rep_word;
		atomic64_inc(&zmeta->zram->stats.same_pages);
		zram_write_finish(zmeta, comp_len, (rep_word << 32) | rep_word, ZRAM_SAME);
		return;
	}

	comp_len = ed->size;

	if (comp_len >= huge_class_size) {
		comp_len = PAGE_SIZE;
		comp_source = page_to_phys(zmeta->page);
	} else {
		comp_source = ed->out_addr;
	}
	no_reclaim = memalloc_noreclaim_save();

	handle = zs_malloc(zmeta->zram->mem_pool, comp_len,
			   GFP_NOIO |
			   __GFP_HIGHMEM |
			   __GFP_MOVABLE);

	memalloc_noreclaim_restore(no_reclaim);
	if (IS_ERR_VALUE(handle)) {
		zram_abandon_requests(&comp_control);
		atomic64_inc(&zmeta->zram->stats.writestall);
		zram_qpace_req_err_handler(zmeta);
		return;
	}

	zmeta->handle = handle;

	alloced_pages = zs_get_total_pages(zmeta->zram->mem_pool);
	update_used_max(zmeta->zram, alloced_pages);

	if (zmeta->zram->limit_pages && alloced_pages > zmeta->zram->limit_pages) {
		zs_free(zmeta->zram->mem_pool, handle);
		pr_err("Surpassed ZRAM limit of %lu pages, bailing!\n",
		       zmeta->zram->limit_pages);

		zram_qpace_req_err_handler(zmeta);
		return;
	}

	dst = zs_map_object(zmeta->zram->mem_pool, handle, ZS_MM_WO);

	memcpy(dst, phys_to_virt(comp_source), comp_len);

	/*
	 * The object in the zspage straddles two physical pages. This means
	 * that zs_unmap_object() will do the final copy for us.
	 * Mark the underlying bio as complete.
	 */
	zs_unmap_object(zmeta->zram->mem_pool, handle);
	atomic64_add(comp_len, &zmeta->zram->stats.compr_data_size);
	zram_write_finish(zmeta, comp_len, 0, 0);
}

static void __maybe_unused zram_copy_success_handler(struct qpace_event_descriptor *ed,
						     int ed_index)
{
	struct qpace_request_meta *zmeta = copy_out_queue.request_arr[ed_index].zmeta;

	if (zmeta->bio->bi_status == BLK_STS_IOERR) {
		zram_qpace_req_err_handler(zmeta);
		return;
	}

	atomic64_add(ed->size, &zmeta->zram->stats.compr_data_size);
	zram_write_finish(zmeta, ed->size, 0, 0);
}

static void __maybe_unused zram_copy_failure_handler(struct qpace_event_descriptor *ed,
						     int ed_index)
{
	struct qpace_request_meta *zmeta = copy_out_queue.request_arr[ed_index].zmeta;

	pr_debug("Copy failed! err=%d\n", ed->completion_code);

	zram_qpace_req_err_handler(zmeta);
}

static int zram_qpace_comp(void *unused)
{
	int n_entries_consumed = 0;
	size_t triggered_compress;
	int overflow_consumed;

	struct sched_attr attr = {
		.sched_policy = SCHED_NORMAL,
		.sched_nice = -10,
	};

	WARN_ON_ONCE(sched_setattr_nocheck(current, &attr) != 0);

	while (!kthread_should_stop()) {
		pr_debug("waiting for comp work\n");
		wait_for_completion(&comp_control.work_available);
		get_qpace();
		pr_debug("kthread: about to kick off compression\n");

		/*
		 * Triggering a ring is not atomic, and must be syncrhonized with
		 * adding items to a ring.
		 */
		mutex_lock(&comp_control.queue_lock);
		triggered_compress = qpace_trigger_tr(COMPRESS_RING);
		mutex_unlock(&comp_control.queue_lock);

		if (!triggered_compress) {
			pr_debug("Nothing to compress!\n");
			goto wait_for_comp_request;
		}

		qpace_wait_for_tr_consumption(COMPRESS_RING, triggered_compress, false);

		pr_debug("compression done\n");

		/*
		 * For now, use the same handler for errors to cover compression failures,
		 * which is not a failure case for ZRAM.
		 */
		n_entries_consumed = qpace_consume_er(COMPRESS_RING,
							zram_compress_success_handler,
							zram_compress_success_handler, true);

		/*
		* Protects comp_control.queue_size and the compression queue itself, if
		* we end up placing items into the queue from the overflow list.
		* Grabbing this lock also prevents starvation for the requests coming
		* from the overflow list, by preventing new submissions going to the
		* now-empty compression queue until we fully empty the overflow list.
		*
		* As get_qpace() called, it is holding wakelock.
		*/
		mutex_lock(&comp_control.queue_lock);
		comp_control.queue_size -= n_entries_consumed;
		overflow_consumed = enqueue_from_overflow_list(&comp_control);
		mutex_unlock(&comp_control.queue_lock);

		/* get sw slots in overflow_list now, wake up */
		if (overflow_consumed)
			clear_qpace_congested(overflow_consumed);

wait_for_comp_request:
		put_qpace();
	}

	return 0;
}

static int qpace_zram_submit_bio(struct zram *zram, struct bio *bio,
				 struct qpace_control *qpace_control)
{
	struct bvec_iter iter = bio->bi_iter;
	struct qpace_request_meta *zmeta;
	int ret = 0;

	atomic64_inc(&zram_hw_submit_count);
	do {
		u32 index = iter.bi_sector >> SECTORS_PER_PAGE_SHIFT;
		u32 offset = (iter.bi_sector & (SECTORS_PER_PAGE - 1)) <<
				SECTOR_SHIFT;
		struct bio_vec bv = bio_iter_iovec(bio, iter);

		/*
		 * GFP_NOWAIT disallows use of the mempool waitqueue.
		 * We have implemented exclusive waitqueue to precisely control
		 * the number of tasks which need to be waken up.
		 * mempool_alloc() also sets __GFP_NOMEMALLOC, so it will not
		 * deplete low memory reserves if called from direct reclaim.
		 */
		while (!(zmeta =
			    mempool_alloc(&zmeta_pool, GFP_NOWAIT))) {
			atomic64_inc(&zram->stats.writestall);
			qpace_congestion_wait(HZ/10);
		}

		zmeta->zram = zram;
		zmeta->bio = bio;

		zmeta->handle = -ENOMEM;

		/*
		 * zmeta stands for every page request! which has 1 max refcount now.
		 * Use bio->__bi_remaining for bio refcount instead.
		 */
		bio_inc_remaining(bio);

		bv.bv_len = min_t(u32, bv.bv_len, PAGE_SIZE - offset);
		if (bv.bv_len != PAGE_SIZE) {
			pr_err("%s: Offset leads to non-page-sized request\n", __func__);
			zram_qpace_req_err_handler(zmeta);
			ret = -EINVAL;
			break;
		}

		zmeta->page = bv.bv_page;
		zmeta->bdev_page_index = index;

		ret = qpace_control->request_submit(zmeta);
		if (ret) {
			zram_qpace_req_err_handler(zmeta);
			break;
		}

		bio_advance_iter_single(bio, &iter, bv.bv_len);
	} while (iter.bi_size);

	/* release original bio refcount */
	bio_endio(bio);

	return ret;
}

/*
 * This is a partial IO. Read the full page before writing the changes.
 */
static int zram_bvec_write_partial(struct zram *zram, struct bio_vec *bvec,
				   u32 index, int offset, struct bio *bio)
{
	struct page *page = alloc_page(GFP_NOIO);
	int ret;

	if (!page)
		return -ENOMEM;

	ret = zram_read_page(zram, page, index, bio);
	if (!ret) {
		memcpy_from_bvec(page_address(page) + offset, bvec);
		ret = zram_write_page(zram, page, index);
	}
	__free_page(page);
	return ret;
}

static int zram_bvec_write(struct zram *zram, struct bio_vec *bvec,
			   u32 index, int offset, struct bio *bio)
{
	if (is_partial_io(bvec))
		return zram_bvec_write_partial(zram, bvec, index, offset, bio);
	return zram_write_page(zram, bvec->bv_page, index);
}

#ifdef CONFIG_ZRAM_MULTI_COMP
/*
 * This function will decompress (unless it's ZRAM_HUGE) the page and then
 * attempt to compress it using provided compression algorithm priority
 * (which is potentially more effective).
 *
 * Corresponding ZRAM slot should be locked.
 */
static int zram_recompress(struct zram *zram, u32 index, struct page *page,
			   u64 *num_recomp_pages, u32 threshold, u32 prio,
			   u32 prio_max)
{
	struct zcomp_strm *zstrm = NULL;
	unsigned long handle_old;
	unsigned long handle_new;
	unsigned int comp_len_old;
	unsigned int comp_len_new;
	unsigned int class_index_old;
	unsigned int class_index_new;
	u32 num_recomps = 0;
	void *src, *dst;
	int ret;

	handle_old = zram_get_handle(zram, index);
	if (!handle_old)
		return -EINVAL;

	comp_len_old = zram_get_obj_size(zram, index);
	/*
	 * Do not recompress objects that are already "small enough".
	 */
	if (comp_len_old < threshold)
		return 0;

	ret = zram_read_from_zspool(zram, page, index);
	if (ret)
		return ret;

	/*
	 * We touched this entry so mark it as non-IDLE. This makes sure that
	 * we don't preserve IDLE flag and don't incorrectly pick this entry
	 * for different post-processing type (e.g. writeback).
	 */
	zram_clear_flag(zram, index, ZRAM_IDLE);

	class_index_old = zs_lookup_class_index(zram->mem_pool, comp_len_old);
	/*
	 * Iterate the secondary comp algorithms list (in order of priority)
	 * and try to recompress the page.
	 */
	for (; prio < prio_max; prio++) {
		if (!zram->comps[prio])
			continue;

		/*
		 * Skip if the object is already re-compressed with a higher
		 * priority algorithm (or same algorithm).
		 */
		if (prio <= zram_get_priority(zram, index))
			continue;

		num_recomps++;
		zstrm = zcomp_stream_get(zram->comps[prio]);
		src = kmap_local_page(page);
		ret = zcomp_compress(zstrm, src, &comp_len_new);
		kunmap_local(src);

		if (ret) {
			zcomp_stream_put(zram->comps[prio]);
			return ret;
		}

		class_index_new = zs_lookup_class_index(zram->mem_pool,
							comp_len_new);

		/* Continue until we make progress */
		if (class_index_new >= class_index_old ||
		    (threshold && comp_len_new >= threshold)) {
			zcomp_stream_put(zram->comps[prio]);
			continue;
		}

		/* Recompression was successful so break out */
		break;
	}

	/*
	 * We did not try to recompress, e.g. when we have only one
	 * secondary algorithm and the page is already recompressed
	 * using that algorithm
	 */
	if (!zstrm)
		return 0;

	/*
	 * Decrement the limit (if set) on pages we can recompress, even
	 * when current recompression was unsuccessful or did not compress
	 * the page below the threshold, because we still spent resources
	 * on it.
	 */
	if (*num_recomp_pages)
		*num_recomp_pages -= 1;

	if (class_index_new >= class_index_old) {
		/*
		 * Secondary algorithms failed to re-compress the page
		 * in a way that would save memory, mark the object as
		 * incompressible so that we will not try to compress
		 * it again.
		 *
		 * We need to make sure that all secondary algorithms have
		 * failed, so we test if the number of recompressions matches
		 * the number of active secondary algorithms.
		 */
		if (num_recomps == zram->num_active_comps - 1)
			zram_set_flag(zram, index, ZRAM_INCOMPRESSIBLE);
		return 0;
	}

	/* Successful recompression but above threshold */
	if (threshold && comp_len_new >= threshold)
		return 0;

	/*
	 * No direct reclaim (slow path) for handle allocation and no
	 * re-compression attempt (unlike in zram_write_bvec()) since
	 * we already have stored that object in zsmalloc. If we cannot
	 * alloc memory for recompressed object then we bail out and
	 * simply keep the old (existing) object in zsmalloc.
	 */
	handle_new = zs_malloc(zram->mem_pool, comp_len_new,
			       __GFP_KSWAPD_RECLAIM |
			       __GFP_NOWARN |
			       __GFP_HIGHMEM |
			       __GFP_MOVABLE);
	if (IS_ERR_VALUE(handle_new)) {
		zcomp_stream_put(zram->comps[prio]);
		return PTR_ERR((void *)handle_new);
	}

	dst = zs_map_object(zram->mem_pool, handle_new, ZS_MM_WO);
	memcpy(dst, zstrm->buffer, comp_len_new);
	zcomp_stream_put(zram->comps[prio]);

	zs_unmap_object(zram->mem_pool, handle_new);

	zram_free_page(zram, index);
	zram_set_handle(zram, index, handle_new);
	zram_set_obj_size(zram, index, comp_len_new);
	zram_set_priority(zram, index, prio);

	atomic64_add(comp_len_new, &zram->stats.compr_data_size);
	atomic64_inc(&zram->stats.pages_stored);

	return 0;
}

#define RECOMPRESS_IDLE		(1 << 0)
#define RECOMPRESS_HUGE		(1 << 1)

static ssize_t recompress_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t len)
{
	u32 prio = ZRAM_SECONDARY_COMP, prio_max = ZRAM_MAX_COMPS;
	struct zram *zram = dev_to_zram(dev);
	unsigned long nr_pages = zram->disksize >> PAGE_SHIFT;
	char *args, *param, *val, *algo = NULL;
	u64 num_recomp_pages = ULLONG_MAX;
	u32 mode = 0, threshold = 0;
	unsigned long index;
	struct page *page;
	ssize_t ret;

	args = skip_spaces(buf);
	while (*args) {
		args = next_arg(args, &param, &val);

		if (!val || !*val)
			return -EINVAL;

		if (!strcmp(param, "type")) {
			if (!strcmp(val, "idle"))
				mode = RECOMPRESS_IDLE;
			if (!strcmp(val, "huge"))
				mode = RECOMPRESS_HUGE;
			if (!strcmp(val, "huge_idle"))
				mode = RECOMPRESS_IDLE | RECOMPRESS_HUGE;
			continue;
		}

		if (!strcmp(param, "max_pages")) {
			/*
			 * Limit the number of entries (pages) we attempt to
			 * recompress.
			 */
			ret = kstrtoull(val, 10, &num_recomp_pages);
			if (ret)
				return ret;
			continue;
		}

		if (!strcmp(param, "threshold")) {
			/*
			 * We will re-compress only idle objects equal or
			 * greater in size than watermark.
			 */
			ret = kstrtouint(val, 10, &threshold);
			if (ret)
				return ret;
			continue;
		}

		if (!strcmp(param, "algo")) {
			algo = val;
			continue;
		}
	}

	if (threshold >= huge_class_size)
		return -EINVAL;

	down_read(&zram->init_lock);
	if (!init_done(zram)) {
		ret = -EINVAL;
		goto release_init_lock;
	}

	if (algo) {
		bool found = false;

		for (; prio < ZRAM_MAX_COMPS; prio++) {
			if (!zram->comp_algs[prio])
				continue;

			if (!strcmp(zram->comp_algs[prio], algo)) {
				prio_max = min(prio + 1, ZRAM_MAX_COMPS);
				found = true;
				break;
			}
		}

		if (!found) {
			ret = -EINVAL;
			goto release_init_lock;
		}
	}

	page = alloc_page(GFP_KERNEL);
	if (!page) {
		ret = -ENOMEM;
		goto release_init_lock;
	}

	ret = len;
	for (index = 0; index < nr_pages; index++) {
		int err = 0;

		if (!num_recomp_pages)
			break;

		zram_slot_lock(zram, index);

		if (!zram_allocated(zram, index))
			goto next;

		if (mode & RECOMPRESS_IDLE &&
		    !zram_test_flag(zram, index, ZRAM_IDLE))
			goto next;

		if (mode & RECOMPRESS_HUGE &&
		    !zram_test_flag(zram, index, ZRAM_HUGE))
			goto next;

		if (zram_test_flag(zram, index, ZRAM_WB) ||
		    zram_test_flag(zram, index, ZRAM_UNDER_WB) ||
		    zram_test_flag(zram, index, ZRAM_SAME) ||
		    zram_test_flag(zram, index, ZRAM_INCOMPRESSIBLE))
			goto next;

		err = zram_recompress(zram, index, page, &num_recomp_pages,
				      threshold, prio, prio_max);
next:
		zram_slot_unlock(zram, index);
		if (err) {
			ret = err;
			break;
		}

		cond_resched();
	}

	__free_page(page);

release_init_lock:
	up_read(&zram->init_lock);
	return ret;
}
#endif

static void zram_bio_discard(struct zram *zram, struct bio *bio)
{
	size_t n = bio->bi_iter.bi_size;
	u32 index = bio->bi_iter.bi_sector >> SECTORS_PER_PAGE_SHIFT;
	u32 offset = (bio->bi_iter.bi_sector & (SECTORS_PER_PAGE - 1)) <<
			SECTOR_SHIFT;

	/*
	 * zram manages data in physical block size units. Because logical block
	 * size isn't identical with physical block size on some arch, we
	 * could get a discard request pointing to a specific offset within a
	 * certain physical block.  Although we can handle this request by
	 * reading that physiclal block and decompressing and partially zeroing
	 * and re-compressing and then re-storing it, this isn't reasonable
	 * because our intent with a discard request is to save memory.  So
	 * skipping this logical block is appropriate here.
	 */
	if (offset) {
		if (n <= (PAGE_SIZE - offset))
			return;

		n -= (PAGE_SIZE - offset);
		index++;
	}

	while (n >= PAGE_SIZE) {
		zram_slot_lock(zram, index);
		zram_free_page(zram, index);
		zram_slot_unlock(zram, index);
		atomic64_inc(&zram->stats.notify_free);
		index++;
		n -= PAGE_SIZE;
	}

	bio_endio(bio);
}

static void zram_bio_read(struct zram *zram, struct bio *bio)
{
	unsigned long start_time = bio_start_io_acct(bio);
	struct bvec_iter iter = bio->bi_iter;

	do {
		u32 index = iter.bi_sector >> SECTORS_PER_PAGE_SHIFT;
		u32 offset = (iter.bi_sector & (SECTORS_PER_PAGE - 1)) <<
				SECTOR_SHIFT;
		struct bio_vec bv = bio_iter_iovec(bio, iter);

		bv.bv_len = min_t(u32, bv.bv_len, PAGE_SIZE - offset);

		if (zram_bvec_read(zram, &bv, index, offset, bio) < 0) {
			atomic64_inc(&zram->stats.failed_reads);
			bio->bi_status = BLK_STS_IOERR;
			break;
		}
		flush_dcache_page(bv.bv_page);

		zram_slot_lock(zram, index);
		zram_accessed(zram, index);
		zram_slot_unlock(zram, index);

		bio_advance_iter_single(bio, &iter, bv.bv_len);
	} while (iter.bi_size);

	bio_end_io_acct(bio, start_time);
	bio_endio(bio);
}

static void zram_bio_write(struct zram *zram, struct bio *bio)
{
	unsigned long start_time = bio_start_io_acct(bio);
	struct bvec_iter iter = bio->bi_iter;

	atomic64_inc(&zram_sw_submit_count);
	do {
		u32 index = iter.bi_sector >> SECTORS_PER_PAGE_SHIFT;
		u32 offset = (iter.bi_sector & (SECTORS_PER_PAGE - 1)) <<
				SECTOR_SHIFT;
		struct bio_vec bv = bio_iter_iovec(bio, iter);

		bv.bv_len = min_t(u32, bv.bv_len, PAGE_SIZE - offset);

		if (zram_bvec_write(zram, &bv, index, offset, bio) < 0) {
			atomic64_inc(&zram->stats.failed_writes);
			bio->bi_status = BLK_STS_IOERR;
			break;
		}

		zram_slot_lock(zram, index);
		zram_accessed(zram, index);
		zram_slot_unlock(zram, index);

		bio_advance_iter_single(bio, &iter, bv.bv_len);
	} while (iter.bi_size);

	bio_end_io_acct(bio, start_time);
	bio_endio(bio);
}

#if IS_ENABLED(CONFIG_QTI_PAGE_COMPRESSION_ENGINE)
#define QPACE_READY() static_branch_likely(&qpace_drv_probed)
#else
#define QPACE_READY()    (false)
#endif

#if IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)
/*
 * Bucket-based overflow threshold mapping.
 * bucket 0~5 maps to increasingly generous overflow thresholds.
 * Lower bucket (fewer free pages) = tighter threshold = easier fallback to SW.
 */
static inline int dyqpace_bucket_overflow_thres(int bucket)
{
	static const int thres_multiplier[6] = {
		8, 8, 8, 8, 8, 8
	};

	return 128 * thres_multiplier[bucket];
}

/*
 * Dynamic comp_thread priority based on memory pressure bucket.
 * Only boost priority when memory is tight (bucket 0~2).
 * Never lower below default nice=-10 to avoid priority inversion
 * (comp_thread holds queue_lock).
 */
static void dyqpace_update_comp_priority(int bucket)
{
	static const int nice_map[6] = {
		-20, -16, -12, -10, -10, -10
	};
	struct sched_attr attr = {
		.size = sizeof(attr),
		.sched_policy = SCHED_NORMAL,
		.sched_nice = nice_map[bucket],
	};

	if (!comp_thread)
		return;

	sched_setattr_nocheck(comp_thread, &attr);
}

/*
 * Refresh cached_bucket from free_pages, but only once every ~10ms.
 * Avoids calling global_zone_page_state() on every bio.
 */
static inline void dyqpace_refresh_bucket(void)
{
	int free_pages, bucket;
	struct zone *zone = &NODE_DATA(0)->node_zones[ZONE_NORMAL];

	if (!time_after(jiffies, READ_ONCE(last_bucket_jiffies) + HZ / 100))
		return;

	WRITE_ONCE(last_bucket_jiffies, jiffies);

	free_pages = zone_page_state(zone, NR_FREE_PAGES);
	bucket = clamp(free_pages >> 12, 0, 5);

	if (bucket != READ_ONCE(last_bucket)) {

		dyqpace_update_comp_priority(bucket);
		WRITE_ONCE(last_bucket, bucket);
	}
	WRITE_ONCE(cached_bucket, bucket);
}

static void dynamic_bio_write(struct zram *zram, struct bio *bio,
				struct qpace_control *qpace_control)
{
	int dyqpace_shadow_overflowlist_count;
	int overflowlist_count_threshold;
	int bucket;
	bool is_kswapd;

	/* Refresh bucket at most once per ~100ms */
	dyqpace_refresh_bucket();
	bucket = READ_ONCE(cached_bucket);


	is_kswapd = (current->flags & PF_KSWAPD) != 0;
	if (bucket >= 5 && !is_kswapd) {
		zram_bio_write(zram, bio);
		return;
	}

	overflowlist_count_threshold = dyqpace_bucket_overflow_thres(bucket);

	dyqpace_shadow_overflowlist_count = READ_ONCE(global_overflow_shadow);
	if (dyqpace_shadow_overflowlist_count < overflowlist_count_threshold) {
		qpace_zram_submit_bio(zram, bio, &comp_control);
	} else {
		zram_bio_write(zram, bio);
	}
}
#endif /* CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION */

/*
 * Handler function for all zram I/O requests.
 */
static void zram_submit_bio(struct bio *bio)
{
	struct zram *zram = bio->bi_bdev->bd_disk->private_data;

	switch (bio_op(bio)) {
	case REQ_OP_READ:
		zram_bio_read(zram, bio);
		break;
	case REQ_OP_WRITE:
		atomic64_inc(&zram_total_submit_count);
		/* qpace_drv should in theory probed earlier than zram */
#if IS_ENABLED(CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION)
		if (zram->qpace && QPACE_READY() && dynamic_enable) {
			atomic64_inc(&zram_submit_qpace_compress_count);
			dynamic_bio_write(zram, bio, &comp_control);
		} else if (zram->qpace && QPACE_READY()) {
#else
		if (zram->qpace && QPACE_READY()) {
#endif /* CONFIG_QTI_PAGE_DYNAMIC_COMPRESSION */
			atomic64_inc(&zram_submit_qpace_compress_count);
			qpace_zram_submit_bio(zram, bio, &comp_control);
		} else {
			atomic64_inc(&zram_submit_cpu_compress_count);
			zram_bio_write(zram, bio);
		}
		break;
	case REQ_OP_DISCARD:
	case REQ_OP_WRITE_ZEROES:
		zram_bio_discard(zram, bio);
		break;
	default:
		WARN_ON_ONCE(1);
		bio_endio(bio);
	}
}

static void zram_slot_free_notify(struct block_device *bdev,
				unsigned long index)
{
	struct zram *zram;

	zram = bdev->bd_disk->private_data;

	atomic64_inc(&zram->stats.notify_free);
	if (!zram_slot_trylock(zram, index)) {
		atomic64_inc(&zram->stats.miss_free);
		return;
	}

	zram_free_page(zram, index);
	zram_slot_unlock(zram, index);
}

static void zram_destroy_comps(struct zram *zram)
{
	u32 prio;

	for (prio = 0; prio < ZRAM_MAX_COMPS; prio++) {
		struct zcomp *comp = zram->comps[prio];

		zram->comps[prio] = NULL;
		if (!comp)
			continue;
		zcomp_destroy(comp);
		zram->num_active_comps--;
	}
}

static void zram_reset_device(struct zram *zram)
{
	down_write(&zram->init_lock);

	zram->limit_pages = 0;

	set_capacity_and_notify(zram->disk, 0);
	part_stat_set_all(zram->disk->part0, 0);

	/* I/O operation under all of CPU are done so let's free */
	zram_meta_free(zram, zram->disksize);
	zram->disksize = 0;
	zram_destroy_comps(zram);
	memset(&zram->stats, 0, sizeof(zram->stats));
	reset_bdev(zram);

	comp_algorithm_set(zram, ZRAM_PRIMARY_COMP, default_compressor);
	up_write(&zram->init_lock);
}

static ssize_t disksize_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	u64 disksize;
	struct zcomp *comp;
	struct zram *zram = dev_to_zram(dev);
	int err;
	u32 prio;

	disksize = memparse(buf, NULL);
	if (!disksize)
		return -EINVAL;

	down_write(&zram->init_lock);
	if (init_done(zram)) {
		pr_info("Cannot change disksize for initialized device\n");
		err = -EBUSY;
		goto out_unlock;
	}

	disksize = PAGE_ALIGN(disksize);
	if (!zram_meta_alloc(zram, disksize)) {
		err = -ENOMEM;
		goto out_unlock;
	}

	for (prio = 0; prio < ZRAM_MAX_COMPS; prio++) {
		if (!zram->comp_algs[prio])
			continue;

		comp = zcomp_create(zram->comp_algs[prio]);
		if (IS_ERR(comp)) {
			pr_err("Cannot initialise %s compressing backend\n",
			       zram->comp_algs[prio]);
			err = PTR_ERR(comp);
			goto out_free_comps;
		}

		zram->comps[prio] = comp;
		zram->num_active_comps++;
	}
	zram->disksize = disksize;
	set_capacity_and_notify(zram->disk, zram->disksize >> SECTOR_SHIFT);
	up_write(&zram->init_lock);

	return len;

out_free_comps:
	zram_destroy_comps(zram);
	zram_meta_free(zram, disksize);
out_unlock:
	up_write(&zram->init_lock);
	return err;
}

static ssize_t reset_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t len)
{
	int ret;
	unsigned short do_reset;
	struct zram *zram;
	struct gendisk *disk;

	ret = kstrtou16(buf, 10, &do_reset);
	if (ret)
		return ret;

	if (!do_reset)
		return -EINVAL;

	zram = dev_to_zram(dev);
	disk = zram->disk;

	mutex_lock(&disk->open_mutex);
	/* Do not reset an active device or claimed device */
	if (disk_openers(disk) || zram->claim) {
		mutex_unlock(&disk->open_mutex);
		return -EBUSY;
	}

	/* From now on, anyone can't open /dev/zram[0-9] */
	zram->claim = true;
	mutex_unlock(&disk->open_mutex);

	/* Make sure all the pending I/O are finished */
	sync_blockdev(disk->part0);
	zram_reset_device(zram);

	mutex_lock(&disk->open_mutex);
	zram->claim = false;
	mutex_unlock(&disk->open_mutex);

	return len;
}

static int zram_open(struct gendisk *disk, blk_mode_t mode)
{
	struct zram *zram = disk->private_data;

	WARN_ON(!mutex_is_locked(&disk->open_mutex));

	/* zram was claimed to reset so open request fails */
	if (zram->claim)
		return -EBUSY;
	return 0;
}

static const struct block_device_operations zram_devops = {
	.open = zram_open,
	.submit_bio = zram_submit_bio,
	.swap_slot_free_notify = zram_slot_free_notify,
	.owner = THIS_MODULE
};

static DEVICE_ATTR_WO(compact);
static DEVICE_ATTR_RW(disksize);
static DEVICE_ATTR_RO(initstate);
static DEVICE_ATTR_WO(reset);
static DEVICE_ATTR_WO(mem_limit);
static DEVICE_ATTR_WO(mem_used_max);
static DEVICE_ATTR_WO(idle);
static DEVICE_ATTR_RW(max_comp_streams);
static DEVICE_ATTR_RW(comp_algorithm);
#ifdef CONFIG_ZRAM_WRITEBACK
static DEVICE_ATTR_RW(backing_dev);
static DEVICE_ATTR_WO(writeback);
static DEVICE_ATTR_RW(writeback_limit);
static DEVICE_ATTR_RW(writeback_limit_enable);
#endif
#ifdef CONFIG_ZRAM_MULTI_COMP
static DEVICE_ATTR_RW(recomp_algorithm);
static DEVICE_ATTR_WO(recompress);
#endif

static struct attribute *zram_disk_attrs[] = {
	&dev_attr_disksize.attr,
	&dev_attr_initstate.attr,
	&dev_attr_reset.attr,
	&dev_attr_compact.attr,
	&dev_attr_mem_limit.attr,
	&dev_attr_mem_used_max.attr,
	&dev_attr_idle.attr,
	&dev_attr_max_comp_streams.attr,
	&dev_attr_comp_algorithm.attr,
#ifdef CONFIG_ZRAM_WRITEBACK
	&dev_attr_backing_dev.attr,
	&dev_attr_writeback.attr,
	&dev_attr_writeback_limit.attr,
	&dev_attr_writeback_limit_enable.attr,
#endif
	&dev_attr_io_stat.attr,
	&dev_attr_mm_stat.attr,
#ifdef CONFIG_ZRAM_WRITEBACK
	&dev_attr_bd_stat.attr,
#endif
	&dev_attr_debug_stat.attr,
#ifdef CONFIG_ZRAM_MULTI_COMP
	&dev_attr_recomp_algorithm.attr,
	&dev_attr_recompress.attr,
#endif
	NULL,
};

ATTRIBUTE_GROUPS(zram_disk);

static void zram_delete_compress_queue(int page_index)
{
	for (; page_index >= 0; page_index--) {
		__free_page(comp_out_queue.request_arr[page_index].out_page);
		comp_out_queue.request_arr[page_index].out_page = NULL;
	}
}

static int zram_init_compress_queue(void)
{
	struct page *page_ptr;
	int page_index;

	for (page_index = 0; page_index < DESCRIPTORS_PER_RING; page_index++) {
		page_ptr = alloc_page(GFP_KERNEL);
		if (!page_ptr) {
			pr_err("qpace mem alloc failed\n");
			goto free_pages;
		}

		comp_out_queue.request_arr[page_index].out_page = page_ptr;
	}

	return 0;

free_pages:
	/* page_index - 1 holds the last allocated page */
	zram_delete_compress_queue(page_index - 1);

	return -ENOMEM;
}

/* Check comp_thread for NULL before use */
static void kill_comp_thread(void)
{
	complete_all(&comp_control.work_available);

       /*
        * The kthread (zram_qpace_comp) may be blocked on
        * ev_rings[COMPRESS_RING].ring_has_events inside
        * qpace_wait_for_tr_consumption().  Signal it so the
        * thread can exit and kthread_stop() does not hang forever.
        */
#if IS_ENABLED(CONFIG_QTI_PAGE_COMPRESSION_ENGINE)
	qpace_signal_tr_consumption(COMPRESS_RING);
#endif
	kthread_stop(comp_thread);
	comp_thread = NULL;
}

/*
 * Allocate and initialize new zram device. the function returns
 * '>= 0' device_id upon success, and negative value otherwise.
 */
static int zram_add(void)
{
	struct queue_limits lim = {
		.logical_block_size		= ZRAM_LOGICAL_BLOCK_SIZE,
		/*
		 * To ensure that we always get PAGE_SIZE aligned and
		 * n*PAGE_SIZED sized I/O requests.
		 */
		.physical_block_size		= PAGE_SIZE,
		.io_min				= PAGE_SIZE,
		.io_opt				= PAGE_SIZE,
		.max_hw_discard_sectors		= UINT_MAX,
		/*
		 * zram_bio_discard() will clear all logical blocks if logical
		 * block size is identical with physical block size(PAGE_SIZE).
		 * But if it is different, we will skip discarding some parts of
		 * logical blocks in the part of the request range which isn't
		 * aligned to physical block size.  So we can't ensure that all
		 * discarded logical blocks are zeroed.
		 */
#if ZRAM_LOGICAL_BLOCK_SIZE == PAGE_SIZE
		.max_write_zeroes_sectors	= UINT_MAX,
#endif
		.features			= BLK_FEAT_STABLE_WRITES |
						  BLK_FEAT_SYNCHRONOUS,
	};
	struct zram *zram;
	int ret, device_id;

	static bool use_qpace = true;

	zram = kzalloc(sizeof(struct zram), GFP_KERNEL);
	if (!zram)
		return -ENOMEM;

	/*
	 * Override the first ZRAM device to use QPaCE, let other block devices
	 * use chosen algorithm.
	 */
#if !IS_ENABLED(CONFIG_QTI_PAGE_COMPRESSION_ENGINE)
	use_qpace = false;
#else
	if (!is_qpace_dev_available())
		use_qpace = false;
#endif
	if (use_qpace) {
		zram->qpace = true;
		lim.features &= ~BLK_FEAT_SYNCHRONOUS;
		/*
		 * only for qpace.. to use the mempool to ensure memory
		 * allocation success.
		 * align the pool size with qpace_pool_size.
		 */
		if (mempool_init_kmalloc_pool(&zmeta_pool, qpace_pool_size,
			sizeof(struct qpace_request_meta))) {
			pr_err("zmeta mempool create failed\n");
			ret = -ENOMEM;
			goto free_zram;
		}
		/*
		 * qpace case is asynchronous, need to allocate bio. Increase
		 * bio pool to qpace_pool_size to mitigate bio allocation
		 * delay/pending.
		 */
		if (mempool_resize(&fs_bio_set.bio_pool, qpace_pool_size))
			pr_warn("Failed to resize fs_bio_set pool, continuing with default size\n");

		ret = zram_init_compress_queue();
		if (ret) {
			ret = -ENOMEM;
			goto mempool_exit;
		}
		/*
		 * only allowed to enter once, unlikely to fail and if it fails
		 * qpace functionality will be broken.
		 */
		comp_thread = kthread_run(zram_qpace_comp, NULL, "zramdreem");
		if (IS_ERR(comp_thread)) {
			pr_warn("Failed to run zram_qpace_comp\n");
			ret = PTR_ERR(comp_thread);
			goto delete_comp_queue;
		}

		use_qpace = false;
	}

	ret = idr_alloc(&zram_index_idr, zram, 0, 0, GFP_KERNEL);
	if (ret < 0)
		goto stop_thread;
	device_id = ret;

	init_rwsem(&zram->init_lock);
#ifdef CONFIG_ZRAM_WRITEBACK
	spin_lock_init(&zram->wb_limit_lock);
#endif

	/* gendisk structure */
	zram->disk = blk_alloc_disk(&lim, NUMA_NO_NODE);
	if (IS_ERR(zram->disk)) {
		pr_err("Error allocating disk structure for device %d\n",
			device_id);
		ret = PTR_ERR(zram->disk);
		goto out_free_idr;
	}

	zram->disk->major = zram_major;
	zram->disk->first_minor = device_id;
	zram->disk->minors = 1;
	zram->disk->flags |= GENHD_FL_NO_PART;
	zram->disk->fops = &zram_devops;
	zram->disk->private_data = zram;
	snprintf(zram->disk->disk_name, 16, "zram%d", device_id);

	comp_algorithm_set(zram, ZRAM_PRIMARY_COMP, default_compressor);

	/* Actual capacity set using sysfs (/sys/block/zram<id>/disksize */
	set_capacity(zram->disk, 0);
	ret = device_add_disk(NULL, zram->disk, zram_disk_groups);
	if (ret)
		goto out_cleanup_disk;

	zram_debugfs_register(zram);
	pr_info("Added device: %s\n", zram->disk->disk_name);
	return device_id;

out_cleanup_disk:
	put_disk(zram->disk);
out_free_idr:
	idr_remove(&zram_index_idr, device_id);
stop_thread:
	if (zram->qpace && comp_thread)
		kill_comp_thread();
delete_comp_queue:
	if (zram->qpace)
		zram_delete_compress_queue(DESCRIPTORS_PER_RING - 1);
mempool_exit:
	if (zram->qpace)
		mempool_exit(&zmeta_pool);
free_zram:
	kfree(zram);
	return ret;
}

static int zram_remove(struct zram *zram)
{
	mutex_lock(&zram->disk->open_mutex);
	/* Prevent new opens */
	zram->claim = true;
	mutex_unlock(&zram->disk->open_mutex);

	/* Reset capacity to 0 to stop new I/O */
	set_capacity_and_notify(zram->disk, 0);

	/* Stop comp_thread before freeing resources it may access */
	if (zram->qpace && comp_thread) {
		timer_delete(&comp_control.work_available_timer);
		kill_comp_thread();
	}

	/* Wait for pending I/O to finish */
	sync_blockdev(zram->disk->part0);

	zram_debugfs_unregister(zram);

	/* Reset device state */
	zram_reset_device(zram);

	/* Now safe to free mempool since comp_thread is stopped */
	if (zram->qpace)
		mempool_exit(&zmeta_pool);

	pr_info("Removed device: %s\n", zram->disk->disk_name);

	del_gendisk(zram->disk);

	/*
	 * disksize_store() may be called in between zram_reset_device()
	 * and del_gendisk(), so run the last reset to avoid leaking
	 * anything allocated with disksize_store()
	 */
	zram_reset_device(zram);

	put_disk(zram->disk);
	kfree(zram);
	return 0;
}

/* zram-control sysfs attributes */

/*
 * NOTE: hot_add attribute is not the usual read-only sysfs attribute. In a
 * sense that reading from this file does alter the state of your system -- it
 * creates a new un-initialized zram device and returns back this device's
 * device_id (or an error code if it fails to create a new device).
 */
static ssize_t hot_add_show(const struct class *class,
			const struct class_attribute *attr,
			char *buf)
{
	int ret;

	mutex_lock(&zram_index_mutex);
	ret = zram_add();
	mutex_unlock(&zram_index_mutex);

	if (ret < 0)
		return ret;
	return scnprintf(buf, PAGE_SIZE, "%d\n", ret);
}
/* This attribute must be set to 0400, so CLASS_ATTR_RO() can not be used */
static struct class_attribute class_attr_hot_add =
	__ATTR(hot_add, 0400, hot_add_show, NULL);

static ssize_t hot_remove_store(const struct class *class,
			const struct class_attribute *attr,
			const char *buf,
			size_t count)
{
	struct zram *zram;
	int ret, dev_id;

	/* dev_id is gendisk->first_minor, which is `int' */
	ret = kstrtoint(buf, 10, &dev_id);
	if (ret)
		return ret;
	if (dev_id < 0)
		return -EINVAL;

	mutex_lock(&zram_index_mutex);

	zram = idr_find(&zram_index_idr, dev_id);
	if (zram) {
		ret = zram_remove(zram);
		if (!ret)
			idr_remove(&zram_index_idr, dev_id);
	} else {
		ret = -ENODEV;
	}

	mutex_unlock(&zram_index_mutex);
	return ret ? ret : count;
}
static CLASS_ATTR_WO(hot_remove);

static struct attribute *zram_control_class_attrs[] = {
	&class_attr_hot_add.attr,
	&class_attr_hot_remove.attr,
	NULL,
};
ATTRIBUTE_GROUPS(zram_control_class);

static struct class zram_control_class = {
	.name		= "zram-control",
	.class_groups	= zram_control_class_groups,
};

static int zram_remove_cb(int id, void *ptr, void *data)
{
	WARN_ON_ONCE(zram_remove(ptr));
	return 0;
}

static void destroy_devices(void)
{
	class_unregister(&zram_control_class);
	idr_for_each(&zram_index_idr, &zram_remove_cb, NULL);
	zram_debugfs_destroy();
	idr_destroy(&zram_index_idr);
	unregister_blkdev(zram_major, "zram");
	cpuhp_remove_multi_state(CPUHP_ZCOMP_PREPARE);
}

#if IS_ENABLED(CONFIG_QTI_PAGE_COMPRESSION_ENGINE)
static int zram_mod_notify(struct notifier_block *nb, unsigned long action,
			   void *data)
{
	struct module *mod = data;

	if (strcmp(mod->name, "qpace_drv") != 0)
		return NOTIFY_DONE;

	switch (action) {
	case MODULE_STATE_COMING:
		if (!qpace_pinned && try_module_get(mod)) {
			qpace_mod_ptr = mod;
			qpace_pinned = true;
			pr_info("zram: pinned qpace_drv (late load)\n");
		}
		break;
	case MODULE_STATE_GOING:
		if (qpace_pinned) {
			if (qpace_mod_ptr)
				module_put(qpace_mod_ptr);
			qpace_mod_ptr = NULL;
			qpace_pinned = false;
			pr_warn("zram: qpace_drv unloading, QPaCE disabled\n");
		}
		break;
	}
	return NOTIFY_DONE;
}
#endif

static int __init zram_init(void)
{
	int ret;

#if IS_ENABLED(CONFIG_QTI_PAGE_COMPRESSION_ENGINE)
		/*
		 * Register module notifier to track qpace_drv load/unload.
		 * When qpace_drv loads after zram, the notifier callback will
		 * pin it with try_module_get().  When qpace_drv loads before
		 * zram, MODULE_SOFTDEP("pre: qpace_drv") ensures proper
		 * ordering and the kernel module loader maintains the
		 * dependency (zram references EXPORT_SYMBOL_GPL qpace symbols).
		 */
		zram_mod_nb.notifier_call = zram_mod_notify;
		zram_mod_nb.priority = 0;
		register_module_notifier(&zram_mod_nb);
		pr_info("zram: watching for qpace_drv load/unload\n");
#endif

	BUILD_BUG_ON(
		__NR_ZRAM_PAGEFLAGS >
		BITS_PER_TYPE(typeof_member(struct zram_table_entry, flags)));

	ret = cpuhp_setup_state_multi(CPUHP_ZCOMP_PREPARE, "block/zram:prepare",
				      zcomp_cpu_up_prepare, zcomp_cpu_dead);
	if (ret < 0)
		goto out_unregister_notifier;

	ret = class_register(&zram_control_class);
	if (ret) {
		pr_err("Unable to register zram-control class\n");
		cpuhp_remove_multi_state(CPUHP_ZCOMP_PREPARE);
		goto out_unregister_notifier;
	}

	zram_debugfs_create();
	zram_major = register_blkdev(0, "zram");
	if (zram_major <= 0) {
		pr_err("Unable to get major number\n");
		class_unregister(&zram_control_class);
		cpuhp_remove_multi_state(CPUHP_ZCOMP_PREPARE);
		ret = -EBUSY;
		goto out_unregister_notifier;
	}

	while (num_devices != 0) {
		mutex_lock(&zram_index_mutex);
		ret = zram_add();
		mutex_unlock(&zram_index_mutex);
		if (ret < 0)
			goto out_error;
		num_devices--;
	}

	return 0;

out_error:
	destroy_devices();
out_unregister_notifier:
#if IS_ENABLED(CONFIG_QTI_PAGE_COMPRESSION_ENGINE)
	unregister_module_notifier(&zram_mod_nb);
#endif
	return ret;
}

static void __exit zram_exit(void)
{
	destroy_devices();

#if IS_ENABLED(CONFIG_QTI_PAGE_COMPRESSION_ENGINE)
	unregister_module_notifier(&zram_mod_nb);
	if (qpace_pinned && qpace_mod_ptr) {
		module_put(qpace_mod_ptr);
		qpace_mod_ptr = NULL;
	}
	qpace_pinned = false;
#endif
}

module_init(zram_init);
module_exit(zram_exit);

module_param(num_devices, uint, 0);
MODULE_PARM_DESC(num_devices, "Number of pre-created zram devices");

module_param(qpace_pool_size, uint, 0);
MODULE_PARM_DESC(qpace_pool_size, "fs_bio_set pool size used by QPaCE");

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("Nitin Gupta <ngupta@vflare.org>");
MODULE_DESCRIPTION("Compressed RAM Block Device. QPaCE CONFIG: "__stringify(IS_ENABLED(CONFIG_QTI_PAGE_COMPRESSION_ENGINE)));
MODULE_SOFTDEP("pre: qpace_drv");
