// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 *
 * Description: bootup track stage2 driver
 */

#define pr_fmt(fmt) "[xr_bootup][bootup track]:%s:%d " fmt, __func__, __LINE__

#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/ktime.h>
#include <linux/fs.h>
#include <linux/proc_fs.h>
#include <linux/bio.h>
#include <linux/blkdev.h>
#include <linux/string.h>
#include <linux/errno.h>
#include <linux/path.h>
#include <soc/xring/xr_timestamp.h>

#if IS_ENABLED(CONFIG_MIEV)
#include <miev/mievent.h>
#endif

#include <dt-bindings/xring/platform-specific/dfx_memory_layout.h>
#include <dt-bindings/xring/common/bootup_track/bootup_track_common.h>

#define UNUSED(x) ((void)(x))

#define BOOTUP_TRACK_PROC_NAME "bootup_track"
#define BOOTUP_TRACK_ARG_MAX 1
#define U64_STR_MAX_LEN 20
#define BOOTUP_TRACK_TRIGGER_VAL 1

#define BOOTUP_TRACK_NO (1000)
#define BOOTUP_TRACK_APPID "31000402203"
#define BOOTUP_TRACK_AUTH_EVT_NAME "secAuthed"
#define BOOTUP_TRACK_AUTH_STATUS_NAME "authStatus"
#define BOOTUP_TRACK_TIMEOUT_EVT_NAME "bootTimeout"
#define BOOTUP_TRACK_TIMEOUT_DDR_FULLBOOT "ddrIsFullBoot"
#define BOOTUP_TRACK_FLASH_EVT_NAME "bootFlash"
#define BOOTUP_TRACK_FLASH_STATE_NAME "flashState"
#define BOOTUP_TRACK_BOOT_RETRY_EVT_NAME "bootRetry"
#define BOOTUP_TRACK_ROM_RETRY_COUNT_A_NAME "romRetryCountA"
#define BOOTUP_TRACK_ROM_RETRY_COUNT_B_NAME "romRetryCountB"
#define BOOTUP_TRACK_XLOADER_RETRY_COUNT_A_NAME "xloaderRetryCountA"
#define BOOTUP_TRACK_XLOADER_RETRY_COUNT_B_NAME "xloaderRetryCountB"
#define BOOTUP_TRACK_UEFI_RETRY_COUNT_A_NAME "uefiRetryCountA"
#define BOOTUP_TRACK_UEFI_RETRY_COUNT_B_NAME "uefiRetryCountB"
#define BOOTUP_TRACK_GBL_PANIC_NAME "bootGblPanic"
#define BOOTUP_TRACK_GBL_PANIC_TYPE_NAME "gblPanicType"
#define BOOTUP_TRACK_MULTI_CORE_EVT_NAME "bootMultiCoreFail"
#define BOOTUP_TRACK_MULTI_CORE_STATUS_NAME "bootMultiCoreStatus"

/*bio read or write*/
#define BIO_READ 0x0
#define BIO_WRITE 0x1

static void *g_bootup_track_mem_addr;
static bool g_reported;
static struct proc_dir_entry *g_proc_file;
static u64 g_boot_time_limit[STAGE_MAX] = {
	BOOTROM_THRESHOLD,
	XLOADER_THRESHOLD,
	UEFI_THRESHOLD,
	KERNEL_THRESHOLD,
	ANDROID_THRESHOLD,
};

#if IS_ENABLED(CONFIG_MIEV)
static const char *g_boot_evt_para_name[STAGE_MAX] = {
	"bootromTime",
	"xloaderTime",
	"uefiTime",
	"kernelTime",
	"androidTime",
};

static const char *g_boot_track_gbl_panic_type[BOOTUP_GBL_PANIC_NUM] = {
	"gbl assertion failure",
	"gbl partition related error",
	"gbl image load error",
	"gbl boot failure",
};
#endif

static int bio_request(struct block_device *bdev,
			sector_t sector,
			struct page *page,
			u32 page_order,
			u32 op,
			u32 op_flags)
{
	int ret = 0;
	struct bio *bio = NULL;

	bio = bio_alloc(bdev, 1 << page_order, op | op_flags, GFP_KERNEL);
	if (!bio) {
		pr_err("Failed to allocate bio\n");
		ret = -ENOMEM;
		goto out;
	}

	bio->bi_iter.bi_sector = sector;

	ret = bio_add_page(bio, page, PAGE_SIZE << page_order, 0);
	if (ret != PAGE_SIZE << page_order) {
		pr_err("Failed to bio_add_page\n");
		ret = -EIO;
		goto out;
	}

	ret = submit_bio_wait(bio);
	if (ret)
		pr_err("Failed to submit_bio_wait\n");

out:
	bio_put(bio);

	return ret;
}

static int bio_read(struct block_device *bdev,
		    loff_t offset,
		    size_t len,
		    u8 *buf)
{
	struct page *page = NULL;
	u32 blkbits = blksize_bits(bdev_logical_block_size(bdev));
	u32 sectors_per_block = 1 << (blkbits - SECTOR_SHIFT);
	sector_t sector_addr = (offset >> blkbits) * sectors_per_block;
	u32 offset_in_page = offset & ((1 << blkbits) - 1);
	u32 num_pages = (len + PAGE_SIZE - 1) / PAGE_SIZE;
	u32 page_order = get_order(num_pages * PAGE_SIZE);
	int ret;

	page = alloc_pages(GFP_KERNEL, page_order);
	if (!page) {
		pr_err("Failed to allocate page\n");
		ret = -ENOMEM;
		goto out;
	}

	ret = bio_request(bdev, sector_addr, page, page_order,
				REQ_OP_READ, 0);
	if (ret) {
		pr_err("bio_request failed, ret:%d\n", ret);
		goto out;
	}

	memcpy(buf, page_address(page) + offset_in_page, len);

out:
	if (page)
		__free_pages(page, page_order);

	return ret;
}

static int bio_write(struct block_device *bdev,
		     loff_t offset,
		     size_t len,
		     u8 *buf)
{
	struct page *page = NULL;
	u32 blkbits = blksize_bits(bdev_logical_block_size(bdev));
	u32 sectors_per_block = 1 << (blkbits - SECTOR_SHIFT);
	sector_t sector_addr = (offset >> blkbits) * sectors_per_block;
	u32 offset_in_page = offset & ((1 << blkbits) - 1);
	u32 num_pages = (len + PAGE_SIZE - 1) / PAGE_SIZE;
	u32 page_order = get_order(num_pages * PAGE_SIZE);
	int ret;

	page = alloc_pages(GFP_KERNEL, page_order);
	if (!page) {
		pr_err("Failed to allocate page\n");
		ret = -ENOMEM;
		goto out;
	}

	ret = bio_request(bdev, sector_addr, page, page_order,
				REQ_OP_READ, 0);
	if (ret) {
		pr_err("bio_request failed, ret:%d\n", ret);
		goto out;
	}

	memcpy(page_address(page) + offset_in_page, buf, len);

	ret = bio_request(bdev, sector_addr, page, page_order,
				REQ_OP_WRITE, REQ_SYNC | REQ_FUA);
	if (ret)
		pr_err("bio_request failed, ret:%d\n", ret);

out:
	__free_pages(page, page_order);

	return ret;
}

static int bcp_a_read_write(loff_t offset, size_t len, u8 *buf, u8 op)
{
	struct block_device *bdev = NULL;
	int ret;
	struct file *bdev_file;

	bdev_file = bdev_file_open_by_path(TRACK_BCP_A_NODE_PATH_NAME, FMODE_WRITE | FMODE_READ, NULL, NULL);
	if (IS_ERR(bdev_file)) {
		pr_err("failed to open device %s\n", TRACK_BCP_A_NODE_PATH_NAME);
		return PTR_ERR(bdev_file);
	}
	bdev = file_bdev(bdev_file);
	if (IS_ERR(bdev)) {
		pr_err("open bcp_a partition for track data failed\n");
		return -ENOMEM;
	}
	if (op == BIO_READ) {
		ret = bio_read(bdev, offset, len, buf);
		if (ret)
			pr_err("Failed to bio_read\n");
	} else {
		ret = bio_write(bdev, offset, len, buf);
		if (ret)
			pr_err("Failed to bio_write\n");
	}

	fput(bdev_file);
	return ret;
}

static void record_android_boot_time(void)
{
	struct bootup_track_data *track_data;
	ktime_t android_boot_timestamp;

	track_data = (struct bootup_track_data *)g_bootup_track_mem_addr;
	android_boot_timestamp = xr_timestamp_gettime();

	track_data->boot_time[STAGE_ANDROID] =
		(u64)android_boot_timestamp / NSEC_PER_MSEC;
	pr_info("record android time: %llu\n",
		track_data->boot_time[STAGE_ANDROID]);
}

static bool is_boot_time_abnormal(const struct bootup_track_data *track_data)
{
	size_t i;

	/* ignore booting from fastboot */
	if (track_data->stayed_in_fastboot == 1)
		return false;

	if (track_data->ddr_fullboot == 1)
		g_boot_time_limit[STAGE_XLOADER] += DDR_FULL_BOOT_TIME;

	/* time should be increasing and not exceed limit*/
	if (track_data->boot_time[STAGE_BOOTROM] >
	    g_boot_time_limit[STAGE_BOOTROM])
		return true;

	for (i = STAGE_BOOTROM; i < STAGE_MAX - 1; ++i) {
		if (track_data->boot_time[i] >= track_data->boot_time[i + 1])
			return true;
		if (track_data->boot_time[i + 1] >
		    track_data->boot_time[i] + g_boot_time_limit[i + 1])
			return true;
	}

	return false;
}

static void report_miev_event(enum bootup_track_event event_type,
			      const struct bootup_track_data *track_data)
{
#if IS_ENABLED(CONFIG_MIEV)
	struct misight_mievent *event;
	size_t i;

	event = cdev_tevent_alloc(BOOTUP_TRACK_NO);
	if (!event) {
		pr_err("misight event allocate fail\n");
		return;
	}

	cdev_tevent_add_str(event, "appId", BOOTUP_TRACK_APPID);

	switch (event_type) {
	case BOOTUP_TRACK_EVENT_AUTH:
		cdev_tevent_add_str(event, "eventName",
				    BOOTUP_TRACK_AUTH_EVT_NAME);
		cdev_tevent_add_int(event, BOOTUP_TRACK_AUTH_STATUS_NAME,
				    (long)track_data->auth_state);
		cdev_tevent_write(event);
		break;
	case BOOTUP_TRACK_EVENT_BOOT_TIMEOUT:
		cdev_tevent_add_str(event, "eventName",
				    BOOTUP_TRACK_TIMEOUT_EVT_NAME);

		for (i = STAGE_BOOTROM; i < STAGE_MAX; ++i) {
			if (track_data->boot_time[i] > LONG_MAX)
				cdev_tevent_add_int(event,
						    g_boot_evt_para_name[i], LONG_MAX);
			else
				cdev_tevent_add_int(event,
						    g_boot_evt_para_name[i],
						    (long)track_data->boot_time[i]);
		}

		cdev_tevent_add_int(event, BOOTUP_TRACK_TIMEOUT_DDR_FULLBOOT,
					(long)track_data->ddr_fullboot);

		cdev_tevent_write(event);
		break;
	default:
		break;
	}
	cdev_tevent_destroy(event);
#else
	return;
#endif
}

static void track_data_bcp_clear(struct bootup_bcp_track_data *track_data)
{
#if IS_ENABLED(CONFIG_MIEV)
	int ret = 0;

	track_data->flash_state = 0;
	track_data->boot_rom_retry_count_a = 0;
	track_data->boot_rom_retry_count_b = 0;
	track_data->boot_xloader_retry_count_a = 0;
	track_data->boot_xloader_retry_count_b = 0;
	track_data->boot_uefi_retry_count_a = 0;
	track_data->boot_uefi_retry_count_b = 0;
	track_data->gbl_panic_type = 0;
	track_data->gbl_panic_state = 0;
	track_data->multi_core_state = 0;
	ret = bcp_a_read_write(BOOTUP_BCP_TRACK_DATA_OFFSET, BOOTUP_BCP_TRACK_DATA_SIZE - BOOTUP_BCP_TRACK_DATA_OFFSET, (u8 *)track_data, BIO_WRITE);
	if (ret)
		pr_err("bcp_a_write failed, ret:%d\n", ret);
	pr_info("bcp track data clear success");
#else
	UNUSED(track_data);
#endif
}

static void report_bcp_miev_event(enum bootup_track_event event_type,
			      const struct bootup_bcp_track_data *track_data)
{
#if IS_ENABLED(CONFIG_MIEV)
	struct misight_mievent *event;

	event = cdev_tevent_alloc(BOOTUP_TRACK_NO);
	if (!event) {
		pr_err("misight event allocate fail\n");
		return;
	}

	cdev_tevent_add_str(event, "appId", BOOTUP_TRACK_APPID);

	switch (event_type) {
	case BOOTUP_TRACK_EVENT_BOOT_FLASH:
		cdev_tevent_add_str(event, "eventName",
				    BOOTUP_TRACK_FLASH_EVT_NAME);
		cdev_tevent_add_int(event, BOOTUP_TRACK_FLASH_STATE_NAME,
					(long)track_data->flash_state);

		cdev_tevent_write(event);
		break;
	case BOOTUP_TRACK_EVENT_BOOT_RETRY:
		cdev_tevent_add_str(event, "eventName",
				    BOOTUP_TRACK_BOOT_RETRY_EVT_NAME);
		cdev_tevent_add_int(event, BOOTUP_TRACK_ROM_RETRY_COUNT_A_NAME,
					(long)track_data->boot_rom_retry_count_a);
		cdev_tevent_add_int(event, BOOTUP_TRACK_ROM_RETRY_COUNT_B_NAME,
					(long)track_data->boot_rom_retry_count_b);
		cdev_tevent_add_int(event, BOOTUP_TRACK_XLOADER_RETRY_COUNT_A_NAME,
					(long)track_data->boot_xloader_retry_count_a);
		cdev_tevent_add_int(event, BOOTUP_TRACK_XLOADER_RETRY_COUNT_B_NAME,
					(long)track_data->boot_xloader_retry_count_b);
		cdev_tevent_add_int(event, BOOTUP_TRACK_UEFI_RETRY_COUNT_A_NAME,
					(long)track_data->boot_uefi_retry_count_a);
		cdev_tevent_add_int(event, BOOTUP_TRACK_UEFI_RETRY_COUNT_B_NAME,
					(long)track_data->boot_uefi_retry_count_b);

		cdev_tevent_write(event);
		break;
	case BOOTUP_TRACK_EVENT_BOOT_GBL_PANIC:
		if (track_data->gbl_panic_type < BOOTUP_GBL_PANIC_NUM) {
			cdev_tevent_add_str(event, "eventName",
				    BOOTUP_TRACK_GBL_PANIC_NAME);
			cdev_tevent_add_str(event, BOOTUP_TRACK_GBL_PANIC_TYPE_NAME,
						g_boot_track_gbl_panic_type[track_data->gbl_panic_type]);

			cdev_tevent_write(event);
		} else {
			pr_err("invalid gbl_panic_type, will not report event\n");
		}
		break;
	case BOOTUP_TRACK_EVENT_BOOT_MULTI_CORE:
		cdev_tevent_add_str(event, "eventName",
				    BOOTUP_TRACK_MULTI_CORE_EVT_NAME);
		cdev_tevent_add_int(event, BOOTUP_TRACK_MULTI_CORE_STATUS_NAME,
				    (long)track_data->multi_core_state);

		cdev_tevent_write(event);
		break;
	default:
		break;
	}
	cdev_tevent_destroy(event);
#else
	UNUSED(event_type);
	UNUSED(track_data);
#endif
}

static void report_event(void)
{
	const struct bootup_track_data *track_data =
		(const struct bootup_track_data *)g_bootup_track_mem_addr;
	struct bootup_bcp_track_data *bcp_track_data = NULL;
	int ret = 0;

	if (track_data->magic == BOOTUP_TRACK_DATA_HDR_MAGIC) {
		if (track_data->auth_state != 0)
			report_miev_event(BOOTUP_TRACK_EVENT_AUTH, track_data);

		if (is_boot_time_abnormal(track_data))
			report_miev_event(BOOTUP_TRACK_EVENT_BOOT_TIMEOUT, track_data);
	} else {
		pr_err("invalid track data magic in dfx, will not report event\n");
	}

	bcp_track_data = kzalloc(sizeof(struct bootup_bcp_track_data), GFP_KERNEL);
	if (!bcp_track_data) {
		ret = -ENOMEM;
		pr_err("kzalloc fail: %d\n", ret);
		return;
	}

	ret = bcp_a_read_write(BOOTUP_BCP_TRACK_DATA_OFFSET, BOOTUP_BCP_TRACK_DATA_SIZE - BOOTUP_BCP_TRACK_DATA_OFFSET, (u8 *)bcp_track_data, BIO_READ);
	if (ret) {
		pr_err("bcp_a_read failed, ret:%d\n", ret);
		goto out;
	}

	if (bcp_track_data->magic == BOOTUP_BCP_TRACK_DATA_HDR_MAGIC) {
		if (bcp_track_data->flash_state != 0)
			report_bcp_miev_event(BOOTUP_TRACK_EVENT_BOOT_FLASH, bcp_track_data);

		if (bcp_track_data->boot_rom_retry_count_a != 0 || bcp_track_data->boot_rom_retry_count_b != 0 ||
		bcp_track_data->boot_xloader_retry_count_a != 0 || bcp_track_data->boot_xloader_retry_count_b != 0 ||
		bcp_track_data->boot_uefi_retry_count_a != 0 || bcp_track_data->boot_uefi_retry_count_b != 0)
			report_bcp_miev_event(BOOTUP_TRACK_EVENT_BOOT_RETRY, bcp_track_data);

		if (bcp_track_data->gbl_panic_state != 0)
			report_bcp_miev_event(BOOTUP_TRACK_EVENT_BOOT_GBL_PANIC, bcp_track_data);

		if (bcp_track_data->multi_core_state != 0)
			report_bcp_miev_event(BOOTUP_TRACK_EVENT_BOOT_MULTI_CORE, bcp_track_data);
		track_data_bcp_clear(bcp_track_data);
	} else {
		pr_err("invalid track data magic in bcp, will not report event\n");
	}

out:
	kfree(bcp_track_data);
	bcp_track_data = NULL;
}

static ssize_t bootup_track_proc_write(struct file *file,
				       const char __user *buffer, size_t count,
				       loff_t *f_pos)
{
	u32 data;

	if (count > BOOTUP_TRACK_ARG_MAX) {
		pr_err("count: %lu too large", count);
		return -EINVAL;
	}

	if (kstrtouint_from_user(buffer, count, 10, &data) < 0) {
		pr_err("Fail to get uint from user");
		return -EFAULT;
	}

	if (data == BOOTUP_TRACK_TRIGGER_VAL && g_reported == false) {
		record_android_boot_time();
		report_event();
		g_reported = true;
	}

	return count;
}

static const struct proc_ops bootup_track_proc_fops = {
	.proc_write = bootup_track_proc_write,
};

static int bootup_track_proc_init(void)
{
	g_proc_file = proc_create(BOOTUP_TRACK_PROC_NAME, 0640, NULL,
				  &bootup_track_proc_fops);
	if (!g_proc_file) {
		pr_err("proc_create failed!\n");
		return -ENOMEM;
	}
	pr_info(" ==> success\n");
	return 0;
}

static int __init bootup_track_stage2_init(void)
{
	int ret;

	g_reported = false;
	g_proc_file = NULL;
	g_bootup_track_mem_addr =
		ioremap_wc(DFX_MEM_BOOT_INFO_ADDR, DFX_MEM_BOOT_INFO_SIZE);

	if (!g_bootup_track_mem_addr) {
		pr_err("bootup_track_mem ioremap error\n");
		return -ENOMEM;
	}

	ret = bootup_track_proc_init();
	if (ret) {
		pr_err("init proc failed!\n");
		iounmap(g_bootup_track_mem_addr);
		g_bootup_track_mem_addr = NULL;
		return ret;
	}

	return 0;
}

static void __exit bootup_track_stage2_exit(void)
{
	if (g_proc_file) {
		proc_remove(g_proc_file);
		g_proc_file = NULL;
	}

	iounmap(g_bootup_track_mem_addr);
	g_bootup_track_mem_addr = NULL;
	pr_info("remove bootup_stage2.ko");
}

module_init(bootup_track_stage2_init);
module_exit(bootup_track_stage2_exit);

MODULE_LICENSE("GPL");
