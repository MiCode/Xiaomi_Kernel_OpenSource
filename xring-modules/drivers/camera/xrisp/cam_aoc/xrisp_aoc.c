// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "aoc", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "aoc", __func__, __LINE__

#include <linux/fs.h>
#include <linux/io.h>
#include <linux/mm.h>
#include <linux/kernel.h>
#include <linux/debugfs.h>
#include <linux/string.h>
#include <linux/version.h>
#include <linux/of.h>
#include <linux/of_reserved_mem.h>
#include <linux/device.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/of_platform.h>
#include <linux/miscdevice.h>
#include <linux/delay.h>
#include <linux/poll.h>
#include <linux/hwspinlock.h>
#include <dt-bindings/xring/common/xsp_fid/xrsp_fid.h>
#include <dt-bindings/xring/platform-specific/aoc/xrisp_aoc.h>
#include <dt-bindings/xring/platform-specific/ipc_cmds_sh_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_sh_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_protocol.h>
#include <dt-bindings/xring/platform-specific/ipc_resource.h>
#include <soc/xring/ipc/xr_ipc_prot.h>
#include <soc/xring/sensorhub/ipc/shub_ipc_drv.h>
#include <soc/xring/sensorhub/shub_notifier.h>
#include "xsp_ffa.h"
#include "xrisp_aoc_dev.h"
#include "xrisp_aoc_api.h"
#include "xrisp_cam_module_api.h"
#include "xrisp_debug.h"
#include "xrisp_log.h"

#define to_aoc_data(miscdev) container_of(miscdev, struct xrisp_aoc_dev, mdev)

#define XRISP_AOC_MBOX_CH (IPC_VC_LPIS_NS_AP_SH_AOC)
//#define XRISP_AOC_MBOX_CH   (IPC_VC_AO_NS_SH_AP_OIS)
#define XRISP_CAMERA_POWER_SUCCESS   (0x16)
#define XRISP_CAMERA_POWER_FAILURE   (0xDE)
#define AOC_IPC_RETRY_MAX 3

static int xrisp_aoc_ipc_send_sync_retry(u8 vc_id, u16 tag, u8 cmd,
	void *msg, u16 msg_size)
{
	int ret;
	int i;

	for (i = 0; i < AOC_IPC_RETRY_MAX; i++) {
		ret = sh_ipc_send_msg_sync(vc_id, tag, cmd, msg, msg_size);
		if (!ret)
			return 0;
		XRISP_PR_WARN("vc:%d tag:%d cmd:%d retry %d/%d, ret:%d.",
			vc_id, tag, cmd, i + 1, AOC_IPC_RETRY_MAX, ret);
		usleep_range(10000, 11000);
	}
	XRISP_PR_ERROR("vc:%d tag:%d cmd:%d failure after %d retries.",
		vc_id, tag, cmd, AOC_IPC_RETRY_MAX);
	return ret;
}

static int xrisp_aoc_slc_cfg_to_xsp(struct xrisp_aoc_dev *aoc, int enable);
static void xrisp_aoc_set_cam_stat(struct xrisp_aoc_dev *aoc,
	uint32_t cam_id, uint32_t is_enable);

static struct xrisp_aoc_dev *g_aoc;

static struct xrisp_aoc_dev *xrisp_get_aoc_data(void)
{
	return g_aoc;
}

// todo: power sync
static int xrisp_aoc_get_hwlock(struct hwspinlock *hwlock)
{
	int ret = 0;
	unsigned long cur_time, timeout;
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
	int lock_id = 0;
#endif

	if (!hwlock) {
		XRISP_PR_ERROR("hwlock is NULL.");
		return -ENODEV;
	};

	timeout = jiffies + msecs_to_jiffies(GET_HARDWARE_LOCK_TIMEOUT);

	do {
		ret = hwspin_trylock_raw(hwlock);
		if (ret == 0) /* 0: success */
			break;

		cur_time = jiffies;
		if (time_after(cur_time, timeout)) {
#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
			XRISP_PR_ERROR("Get hwlock timeout\n");
#else
			lock_id = hwspin_lock_get_id(hwlock);
			XRISP_PR_ERROR("Get hwlock:%d timeout\n", lock_id);
#endif
			return -EBUSY;
		}
		/* sleep 100~200 us */
		usleep_range(100, 200);
	} while (ret < 0);

	return ret;
}

static void xrisp_aoc_put_hwlock(struct hwspinlock *hwlock)
{
	if (!hwlock) {
		XRISP_PR_ERROR("hwlock is NULL.");
		return;
	}
	hwspin_unlock_raw(hwlock);
}

static int xrisp_aoc_get_pos_width(struct xrisp_aoc_dev *aoc,
		uint32_t cam_id, uint32_t *pos, uint32_t *width)
{
	int i = 0;

	for (i = 0; i < XRISP_AOC_MAX_CAM_NUM; i++) {
		if ((aoc->cam_info[i].is_valid == true) && (cam_id == aoc->cam_info[i].cam_id)) {
			*pos = aoc->cam_info[i].pos;
			*width = aoc->cam_info[i].width;
			break;
		}
	}
	if (i >= XRISP_AOC_MAX_CAM_NUM)
		return -ENODEV;

	return 0;
}

int xrisp_aoc_set_power_status(unsigned int cam_id,
		enum aoc_cam_power_status st, unsigned int is_force)
{
	int ret = 0;
	uint32_t reg_val = 0;
	uint32_t new_val;
	uint32_t pos = 0;
	uint32_t width = 2;
	struct xrisp_aoc_dev *aoc = xrisp_get_aoc_data();

	if (!aoc) {
		XRISP_PR_ERROR("aoc is NULL.");
		return -EINVAL;
	}

	ret = xrisp_aoc_get_pos_width(aoc, cam_id, &pos, &width);
	if (ret) {
		XRISP_PR_DEBUG("Not aoc camera id:%d.", cam_id);
		return 0;
	}

	if (!is_force) {
		if (st != AOC_CAM_POWER_IDLE &&
				st != AOC_CAM_POWER_AP_CAM &&
				st != AOC_CAM_POWER_AP_AOC) {
			XRISP_PR_ERROR("Invalid status:%d cam_id:%d.", st, cam_id);
			return -EINVAL;
		}
	}

	ret = xrisp_aoc_get_hwlock(aoc->hwspin_lock);
	if (ret != 0) {
		XRISP_PR_ERROR("hwlock is not available!!");
		return -EINVAL;
	}
	reg_val = readl(aoc->sc_baseaddr);
	new_val = XRISP_SET_FIELD((reg_val), (pos), (width), (st));
	writel(new_val, aoc->sc_baseaddr);
	xrisp_aoc_put_hwlock(aoc->hwspin_lock);

	if (st == AOC_CAM_POWER_IDLE)
		xrisp_aoc_set_cam_stat(aoc, cam_id, false);

	XRISP_PR_INFO("camera id:%d set reg old:0x%x to new:0x%x status:0x%x.",
		cam_id, reg_val, new_val, st);
	return ret;

}

int xrisp_aoc_get_power_status(unsigned int cam_id)
{
	int ret = 0;
	uint32_t reg_val = 0;
	uint32_t status = 0;
	uint32_t pos = 0;
	uint32_t width = 2;
	struct xrisp_aoc_dev *aoc = xrisp_get_aoc_data();

	if (!aoc) {
		XRISP_PR_ERROR("aoc is NULL.");
		return -EINVAL;
	}

	ret = xrisp_aoc_get_pos_width(aoc, cam_id, &pos, &width);
	if (ret) {
		XRISP_PR_INFO("Not aoc camera id:%d.", cam_id);
		return 0;
	}

	ret = xrisp_aoc_get_hwlock(aoc->hwspin_lock);
	if (ret != 0) {
		XRISP_PR_ERROR("hwlock is not available!!");
		return -EINVAL;
	}
	reg_val = readl(aoc->sc_baseaddr);
	status = XRISP_GET_FIELD(reg_val, pos, width);
	xrisp_aoc_put_hwlock(aoc->hwspin_lock);

	XRISP_PR_DEBUG("camera id:%d reg_val:0x%x status:0x%x.", cam_id, reg_val, status);
	return status;
}

static int xrisp_aoc_slc_cfg_to_xsp(struct xrisp_aoc_dev *aoc, int enable)
{
	int ret = 0;
	struct xsp_ffa_msg msg = {0};

	msg.fid = FID_XRSP_AOC_SLC_CFG;
	msg.data0 = enable;
	ret = xrsp_ffa_direct_message(&msg);
	if (ret != 0) {
		XRISP_PR_ERROR("ffa message not arrive in respondent, ret:%d.", ret);
		return ret;
	}
	XRISP_PR_INFO("slc %s cfg to %d.", (msg.ret ? "change" : "already"), enable);

	return 0;
}

static int xrisp_aoc_slc_cfg(struct xrisp_aoc_dev *aoc,
		struct xrisp_aoc_ctx *ctx, struct aoc_slc_config slc_cfg)
{
	int ret = 0;
	int slc_enable_cnt;

	if (aoc == NULL) {
		XRISP_PR_ERROR("aoc is NULL.");
		return -EINVAL;
	}

	if (ctx == NULL) {
		XRISP_PR_ERROR("ctx is NULL.");
		return -EINVAL;
	}

	mutex_lock(&aoc->slc_mlock);
	if (slc_cfg.enable) {
		if (aoc->slc_enable == 0) {
			ret = xrisp_aoc_slc_cfg_to_xsp(aoc, true);
			if (ret) {
				XRISP_PR_ERROR("Send slc enable to xsp failure.");
				goto slc_unlock;
			}
		}
		aoc->slc_enable++;
		atomic_inc(&ctx->slc_enable_cnt);
	} else {
		if (aoc->slc_enable == 1) {
			ret = xrisp_aoc_slc_cfg_to_xsp(aoc, false);
			if (ret) {
				XRISP_PR_ERROR("Send slc disable to xsp failure.");
				goto slc_unlock;
			}
		}
		aoc->slc_enable--;
		atomic_dec(&ctx->slc_enable_cnt);
		if (aoc->slc_enable < 0) {
			aoc->slc_enable = 0;
			atomic_set(&ctx->slc_enable_cnt, 0);
			XRISP_PR_ERROR("Invalid slc_enable:%d", aoc->slc_enable);
		}
	}

	slc_enable_cnt = atomic_read(&ctx->slc_enable_cnt);
	{
		int ctx_id;

		spin_lock(&aoc->id_slock);
		ctx_id = ctx->id;
		spin_unlock(&aoc->id_slock);
		XRISP_PR_INFO("id:%d ctx_cnt:%d slc_enable:%d",
			ctx_id, slc_enable_cnt, aoc->slc_enable);
	}
slc_unlock:
	mutex_unlock(&aoc->slc_mlock);

	return ret;
}

static long xrisp_aoc_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int ret = 0;
	struct xrisp_aoc_ctx *ctx = (struct xrisp_aoc_ctx *)file->private_data;
	struct xrisp_aoc_dev *aoc;
	void __user *user_ptr;

	if ((ctx == NULL) || (ctx->drv_data == NULL)) {
		XRISP_PR_ERROR("ctx or drv_data are NULL.");
		return -EINVAL;
	}
	aoc = (struct xrisp_aoc_dev *)ctx->drv_data;

	switch (cmd) {
	case XRING_IOC_AOC_SLC: {
		struct aoc_slc_config slc_cfg;

		user_ptr = u64_to_user_ptr((u64)arg);
		ret = copy_from_user(&slc_cfg, user_ptr,
			sizeof(struct aoc_slc_config));
		if (ret) {
			XRISP_PR_ERROR("slc copy data from user failure.");
			ret = -EFAULT;
			break;
		}
		ret = xrisp_aoc_slc_cfg(aoc, ctx, slc_cfg);
		if (ret) {
			XRISP_PR_ERROR("slc config fail ret = %d", ret);
			ret = -EFAULT;
			break;
		}
	} break;
	case XRING_IOC_AOC_GET_MEM: {
		struct xrisp_mem_info *mem_info = &aoc->mem_info;
		struct aoc_dfx_mem dfx_mem;

		memset(&dfx_mem, 0, sizeof(dfx_mem));
		user_ptr = u64_to_user_ptr((u64)arg);
		dfx_mem.paddr = mem_info->phy_addr;
		dfx_mem.size  = mem_info->size;
		if (copy_to_user(user_ptr, &dfx_mem,
				sizeof(struct aoc_dfx_mem))) {
			XRISP_PR_ERROR("get_mem copy to user failure.");
			return -EFAULT;
		}
	} break;
	case XRING_IOC_AOC_SET_MODEL_STATUS: {
		struct aoc_load_status load_status = {0};

		user_ptr = u64_to_user_ptr((u64)arg);
		ret = copy_from_user(&load_status, user_ptr,
			sizeof(struct aoc_load_status));
		if (ret) {
			XRISP_PR_ERROR("model load status copy from user failure.");
			ret = -EFAULT;
			break;
		}
		aoc->load_status.model_load = load_status.model_load;
	} break;
	case XRING_IOC_AOC_SET_SENSORBIN_STATUS: {
		struct aoc_load_status load_status = {0};

		user_ptr = u64_to_user_ptr((u64)arg);
		ret = copy_from_user(&load_status, user_ptr,
			sizeof(struct aoc_load_status));
		if (ret) {
			XRISP_PR_ERROR("sensorbin load status copy from user failure.");
			ret = -EFAULT;
			break;
		}
		aoc->load_status.sensorbin_load = load_status.sensorbin_load;
	} break;
	case XRING_IOC_AOC_GET_LOAD_STATUS: {
		user_ptr = u64_to_user_ptr((u64)arg);
		ret = copy_to_user(user_ptr,
			&aoc->load_status, sizeof(struct aoc_load_status));
	} break;
	default: {
		XRISP_PR_ERROR("Invalid cmd:%d", cmd);
		ret = -ENOIOCTLCMD;
		break;
	}
	}

	return ret;
}

static int xrisp_aoc_mmap(struct file *file, struct vm_area_struct *vma)
{
	unsigned long page;
	unsigned long start = (unsigned long)vma->vm_start;
	unsigned long size = (unsigned long)(vma->vm_end - vma->vm_start);
	unsigned long offset = vma->vm_pgoff << PAGE_SHIFT;
	unsigned long pos;
	struct xrisp_mem_info *mem_info;
	struct xrisp_aoc_ctx *ctx = (struct xrisp_aoc_ctx *)file->private_data;
	struct xrisp_aoc_dev *aoc;

	if ((ctx == NULL) || (ctx->drv_data == NULL)) {
		XRISP_PR_ERROR("ctx or drv_data are NULL.");
		return -EINVAL;
	}
	aoc = (struct xrisp_aoc_dev *)ctx->drv_data;
	mem_info = &aoc->mem_info;

	if (!mem_info->enable) {
		XRISP_PR_ERROR("memory is not enable.");
		return -EINVAL;
	}

	if ((size == 0) || ((offset + size) > mem_info->size)) {
		XRISP_PR_ERROR("Outbound offset:%lu mmap_size:%lu max_size:%d.",
			offset, size, mem_info->size);
		return -EINVAL;
	}

	pos = (unsigned long)mem_info->phy_addr + offset;
	page = pos >> PAGE_SHIFT;

	vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);
	if (remap_pfn_range(vma, start, page, size, vma->vm_page_prot)) {
		XRISP_PR_INFO("remap base:0x%lx size:%lu failure", pos, size);
		return -EINVAL;
	}

	XRISP_PR_INFO("remap base:0x%lx size:%lu", pos, size);
	return 0;
}

static unsigned int xrisp_aoc_poll(struct file *file, struct poll_table_struct *wait)
{
	struct xrisp_aoc_ctx *ctx = (struct xrisp_aoc_ctx *)file->private_data;
	struct xrisp_aoc_dev *aoc;
	struct xrisp_aoc_dfx_info *dfx_info;
	unsigned int mask = 0;

	if ((ctx == NULL) || (ctx->drv_data == NULL)) {
		XRISP_PR_ERROR("ctx or drv_data are NULL.");
		return -EINVAL;
	}
	aoc = (struct xrisp_aoc_dev *)ctx->drv_data;
	dfx_info = &aoc->dfx_info;

	poll_wait(file, &dfx_info->wait_queue, wait);
	mutex_lock(&dfx_info->mlock);
	if (dfx_info->available)
		mask |= POLLIN | POLLRDNORM;
	mutex_unlock(&dfx_info->mlock);
	return mask;
}

static ssize_t xrisp_aoc_read(struct file *file, char __user *user_buf,
		size_t count, loff_t *offset)
{
	struct xrisp_aoc_ctx *ctx = (struct xrisp_aoc_ctx *)file->private_data;
	struct xrisp_aoc_dev *aoc;
	struct xrisp_aoc_dfx_info *dfx_info;
	size_t data_size;
	size_t size;
	int ret = 0;

	if ((ctx == NULL) || (ctx->drv_data == NULL)) {
		XRISP_PR_ERROR("ctx or drv_data are NULL.");
		return -EINVAL;
	}
	aoc = (struct xrisp_aoc_dev *)ctx->drv_data;
	dfx_info = &aoc->dfx_info;

	mutex_lock(&dfx_info->mlock);
	data_size = strlen(dfx_info->buffer) + 1;
	size = min((count), (data_size));
	ret = copy_to_user(user_buf, dfx_info->buffer, size);
	if (ret) {
		XRISP_PR_ERROR("copy failure, ret:%d.", ret);
		mutex_unlock(&dfx_info->mlock);
		return -EINVAL;
	}
	XRISP_PR_INFO("read buffer:%s offset:%lld, size:%zu",
		dfx_info->buffer, *offset, size);
	memset(dfx_info->buffer, 0, sizeof(dfx_info->buffer));
	dfx_info->available = 0;
	mutex_unlock(&dfx_info->mlock);

	return size;
}

static int xrisp_aoc_release(struct inode *inode, struct file *file)
{
	struct xrisp_aoc_ctx *ctx = (struct xrisp_aoc_ctx *)file->private_data;
	struct xrisp_aoc_dev *aoc;
	struct aoc_slc_config slc_cfg;
	int ret = 0;

	if ((ctx == NULL) || (ctx->drv_data == NULL)) {
		XRISP_PR_ERROR("ctx or drv_data are NULL.");
		return -EINVAL;
	}
	aoc = (struct xrisp_aoc_dev *)ctx->drv_data;

	XRISP_PR_INFO("close id:%d ctx_cnt:%d slc_enable:%d",
		ctx->id, atomic_read(&ctx->slc_enable_cnt), aoc->slc_enable);
	if (atomic_xchg(&ctx->slc_enable_cnt, 0) > 0) {
		slc_cfg.enable = 0;
		ret = xrisp_aoc_slc_cfg(aoc, ctx, slc_cfg);
		if (ret)
			XRISP_PR_ERROR("id:%d disable slc failure ret = %d", ctx->id, ret);
	}

	spin_lock(&aoc->id_slock);
	idr_remove(&aoc->ctx_idr, ctx->id);
	spin_unlock(&aoc->id_slock);
	kfree(ctx);
	return 0;
}

static int xrisp_aoc_open(struct inode *inode, struct file *file)
{
	int ret = 0;
	struct xrisp_aoc_ctx *ctx;
	struct xrisp_aoc_dev *aoc = NULL;

	if ((file == NULL) || (file->private_data == NULL)) {
		XRISP_PR_ERROR("file is NULL.");
		return -EINVAL;
	}

	aoc = to_aoc_data(file->private_data);

	ctx = kzalloc(sizeof(struct xrisp_aoc_ctx), GFP_KERNEL);
	if (!ctx)
		return -ENOMEM;

	ctx->drv_data = (void *)aoc;
	spin_lock(&aoc->id_slock);
	ctx->id = idr_alloc(&aoc->ctx_idr, ctx,
		MIN_AOC_CTX_ID, MAX_AOC_CTX_ID, GFP_NOWAIT);
	if (ctx->id < 0) {
		spin_unlock(&aoc->id_slock);
		XRISP_PR_ERROR("idr alloc fail");
		ret = -EINVAL;
		goto free_ctx;
	}
	XRISP_PR_INFO("open id:%d slc_enable:%d", ctx->id, aoc->slc_enable);
	spin_unlock(&aoc->id_slock);

	file->private_data = (void *)ctx;
	atomic_set(&ctx->slc_enable_cnt, 0);
	return 0;
free_ctx:
	kfree(ctx);
	return ret;
}

static const struct file_operations xrisp_aoc_fops = {
	.owner = THIS_MODULE,
	.open = xrisp_aoc_open,
	.release = xrisp_aoc_release,
	.read = xrisp_aoc_read,
	.poll = xrisp_aoc_poll,
	.mmap = xrisp_aoc_mmap,
	.unlocked_ioctl = xrisp_aoc_ioctl,
};

static int xrisp_aoc_get_cam_stat(struct xrisp_aoc_dev *aoc, uint32_t cam_id)
{
	int i = 0;
	int ret = 0;

	for (i = 0; i < aoc->cam_num; i++) {
		if (aoc->cam_info[i].cam_id == cam_id) {
			ret = atomic_read(&aoc->cam_info[i].power_status);
			break;
		}
	}

	return ret;
}

__maybe_unused int xrisp_aoc_is_cam_sh_using(unsigned int cam_id)
{
	struct xrisp_aoc_dev *aoc = xrisp_get_aoc_data();

	if (!aoc)
		return 0;

	return xrisp_aoc_get_cam_stat(aoc, cam_id);
}

__maybe_unused int xrisp_aoc_get_shared_pos_sh_cam(unsigned int cam_id)
{
	struct xrisp_aoc_dev *aoc = xrisp_get_aoc_data();
	uint32_t pos = 0;
	uint32_t width = 0;
	int i;
	int ret;

	if (!aoc)
		return -ENODEV;

	ret = xrisp_aoc_get_pos_width(aoc, cam_id, &pos, &width);
	if (ret)
		return -ENODEV;

	for (i = 0; i < aoc->cam_num; i++) {
		if (aoc->cam_info[i].cam_id == cam_id)
			continue;
		if (aoc->cam_info[i].pos == pos)
			return aoc->cam_info[i].cam_id;
	}

	return -ENODEV;
}

int xrisp_aoc_get_shared_sh_cam_status(unsigned int cam_id, unsigned int *real_cam_id)
{
	struct xrisp_aoc_dev *aoc = xrisp_get_aoc_data();
	uint32_t pos = 0;
	uint32_t width = 0;
	int i;
	int ret;

	if (!aoc || !real_cam_id)
		return -EINVAL;

	ret = xrisp_aoc_get_pos_width(aoc, cam_id, &pos, &width);
	if (ret)
		return -ENODEV;

	/*
	 * HW register pos maps to multiple camera IDs — cannot distinguish them
	 * from HW alone. Use cam_stat (software flag) to find which camera ID
	 * SH is actually using on this power rail.
	 */
	for (i = 0; i < aoc->cam_num; i++) {
		if (!aoc->cam_info[i].is_valid)
			continue;
		if (aoc->cam_info[i].pos != pos)
			continue;
		if (atomic_read(&aoc->cam_info[i].power_status)) {

			*real_cam_id = aoc->cam_info[i].cam_id;

			if (cam_id == aoc->cam_info[i].cam_id)
				return 1;

			return 2;
		}
	}

	return -ENODEV;
}

static void xrisp_aoc_set_cam_stat(struct xrisp_aoc_dev *aoc, uint32_t cam_id, uint32_t is_enable)
{
	int i = 0;

	for (i = 0; i < aoc->cam_num; i++) {
		if (aoc->cam_info[i].cam_id == cam_id) {
			atomic_set(&aoc->cam_info[i].power_status, (!!is_enable));
			break;
		}
	}
}

static int xrisp_aoc_reset_cb(struct notifier_block *nb,
				 unsigned long action, void *data)
{
	struct xrisp_aoc_dev *aoc = xrisp_get_aoc_data();
	int ret = 0;
	int i = 0;

	if (aoc == NULL) {
		XRISP_PR_ERROR("aoc is NULL.");
		return -EINVAL;
	}

	mutex_lock(&aoc->power_mlock);
	for (i = 0; i < aoc->cam_num; i++) {
		if (atomic_read(&aoc->cam_info[i].power_status) &&
			(xrisp_aoc_get_power_status(aoc->cam_info[i].cam_id) ==
				 AOC_CAM_POWER_AP_AOC)) {
			ret = xrisp_sensor_power_set_from_sh(aoc->cam_info[i].cam_id, false);
			if (ret) {
				XRISP_PR_ERROR("sh reset, cam_id:%d power down failure.",
					aoc->cam_info[i].cam_id);
			} else {
				XRISP_PR_INFO("sh reset, cam_id:%d power down success.",
					aoc->cam_info[i].cam_id);
			}
			atomic_set(&aoc->cam_info[i].power_status, false);
		}
	}
	mutex_unlock(&aoc->power_mlock);

	aoc->load_status.model_load = 0;

	XRISP_PR_INFO("sh reset, power down done.");
	return NOTIFY_DONE;
}

static struct notifier_block xrisp_aoc_reset_notifier = {
	.notifier_call = xrisp_aoc_reset_cb,
};

static int xrisp_aoc_dfx_register(void)
{
	int ret = 0;

	ret = sh_reset_notifier_register(&xrisp_aoc_reset_notifier);
	if (ret) {
		XRISP_PR_ERROR("xrisp aoc register sh reset notify failure, ret:%d.", ret);
		return ret;
	}

	return 0;
}

static int xrisp_aoc_dfx_unregister(void)
{
	sh_reset_notifier_unregister(&xrisp_aoc_reset_notifier);
	return 0;
}

void xrisp_aoc_power_status_cleanup(void)
{
	struct xrisp_aoc_dev *aoc = xrisp_get_aoc_data();
	int i;

	if (aoc == NULL) {
		XRISP_PR_ERROR("aoc is NULL.");
		return;
	}

	for (i = 0; i < aoc->cam_num; i++) {
		if (xrisp_aoc_get_power_status(aoc->cam_info[i].cam_id) ==
				AOC_CAM_POWER_AP_AOC) {
			xrisp_aoc_set_power_status(aoc->cam_info[i].cam_id,
				AOC_CAM_POWER_IDLE, false);
			XRISP_PR_INFO("camera id:%d set power status from AP_AOC to IDLE.",
				aoc->cam_info[i].cam_id);
		}
	}
}

int xrisp_aoc_ap_to_sh_pw_request(unsigned int cam_id)
{
	struct xrisp_aoc_dev *aoc = xrisp_get_aoc_data();
	struct aoc_isp_pw_request aoc_req;
	int i, j;
	int ret = 0;

	if (aoc == NULL)
		return 0;

	aoc->ipc_counter++;
	XRISP_PR_INFO("ID:%d Send request to SH power off camera id:%d.", aoc->ipc_counter, cam_id);
	for (i = 0; i < aoc->cam_num; i++) {
		if (cam_id == aoc->cam_info[i].cam_id)
			break;
	}
	if (i >= aoc->cam_num) {
		XRISP_PR_ERROR("ID:%d Invalid camera id:%d.", aoc->ipc_counter, cam_id);
		return -EINVAL;
	}

	aoc_req.counter = aoc->ipc_counter;
	aoc_req.power_type = AOC_CAM_POWER_OFF;
	aoc_req.cam_id = cam_id;

	ret = xrisp_aoc_ipc_send_sync_retry(XRISP_AOC_MBOX_CH, TAG_SH_AOC_CAM,
		CMD_AP_TO_SH_AOC_ISP_POWER_REQUEST, &aoc_req, sizeof(aoc_req));
	if (ret) {
		XRISP_PR_ERROR("ID:%d Send request power off camera id:%d to sh failure.",
			aoc_req.counter, cam_id);
		return -EIO;
	}

	for (j = 0; j < XR_AOC_CAM_POWER_TIMEOUT; j++) {
		if (xrisp_aoc_get_power_status(cam_id) == AOC_CAM_POWER_IDLE)
			break;
		usleep_range(2000, 3000);
	}
	if (j >= XR_AOC_CAM_POWER_TIMEOUT) {
		if (xrisp_aoc_get_power_status(cam_id) == AOC_CAM_POWER_AP_AOC) {
			XRISP_PR_INFO("ID:%d Send request power off camera id:%d timeout, powerdown.",
				aoc_req.counter, cam_id);
			mutex_lock(&aoc->power_mlock);
			if (!xrisp_aoc_get_cam_stat(aoc, cam_id)) {
				XRISP_PR_INFO("ID:%d camera id:%d cam_stat=0, already off, skip.",
					aoc_req.counter, cam_id);
				mutex_unlock(&aoc->power_mlock);
				return 0;
			}

			ret = xrisp_sensor_power_set_from_sh(aoc_req.cam_id, false);
			if (!ret)
				xrisp_aoc_set_cam_stat(aoc, aoc_req.cam_id, false);
			usleep_range(10000, 11000);
			mutex_unlock(&aoc->power_mlock);
		} else {
			XRISP_PR_ERROR("ID:%d Send request power off camera id:%d timeout, status:%d.",
				aoc_req.counter, cam_id, xrisp_aoc_get_power_status(cam_id));
			return -EIO;
		}
		return ret;
	}

	return ret;
}

static int xrisp_aoc_ap_to_sh_pw_ack(struct aoc_isp_pw_request *aoc_req, int result)
{
	int ret = 0;
	struct aoc_isp_pw_ack aoc_ack = {0};

	if (result == 0)
		aoc_ack.result = AOC_ISP_SUCCESS;
	else
		aoc_ack.result = AOC_ISP_FAIL;

	if (aoc_req->power_type == AOC_CAM_POWER_ON)
		aoc_ack.power_type = AOC_CAM_POWER_ON_ACK;
	else if (aoc_req->power_type == AOC_CAM_POWER_OFF)
		aoc_ack.power_type = AOC_CAM_POWER_OFF_ACK;
	else
		XRISP_PR_ERROR("Invalid power_type:%d.", aoc_req->power_type);

	aoc_ack.cam_id = aoc_req->cam_id;
	aoc_ack.counter = aoc_req->counter;
	ret = xrisp_aoc_ipc_send_sync_retry(XRISP_AOC_MBOX_CH, TAG_SH_AOC_CAM,
		CMD_AP_TO_SH_AOC_ISP_POWER_ACK, &aoc_ack, sizeof(aoc_ack));
	if (ret) {
		XRISP_PR_ERROR("ID:%d camera id:%d ack power_type:%d %s to sh failure.",
			aoc_ack.counter, aoc_ack.cam_id, aoc_ack.power_type,
			(aoc_ack.result == AOC_ISP_SUCCESS) ? "success" : "failure");
	} else {
		XRISP_PR_ERROR("ID:%d camera id:%d ack power_type:%d %s to sh success.",
			aoc_ack.counter, aoc_ack.cam_id, aoc_ack.power_type,
			(aoc_ack.result == AOC_ISP_SUCCESS) ? "success" : "fail");
	}

	return ret;
}

static int xrisp_aoc_process_sh_pw_request(struct xrisp_aoc_dev *aoc,
	struct aoc_isp_pw_request *aoc_req)
{
	int ret = 0;
	bool is_enable;
	unsigned long start_time = 0;
	unsigned long end_time = 0;

	switch (aoc_req->power_type) {
	case AOC_CAM_POWER_ON:
		is_enable = true;
		break;
	case AOC_CAM_POWER_OFF:
		is_enable = false;
		break;
	default:
		XRISP_PR_ERROR("ID:%d Invalid power_type:%d.",
			aoc_req->counter, aoc_req->power_type);
		ret = -EINVAL;
		break;
	}

	if (ret)
		return ret;

	mutex_lock(&aoc->power_mlock);
	if (xrisp_aoc_get_cam_stat(aoc, aoc_req->cam_id) == is_enable) {
		XRISP_PR_INFO("ID:%d camera id:%d already power %s.",
			aoc_req->counter, aoc_req->cam_id, (is_enable ? "on":"off"));
		mutex_unlock(&aoc->power_mlock);
		return ret;
	}

	if (is_enable && xrisp_aoc_get_power_status(aoc_req->cam_id) == AOC_CAM_POWER_AP_CAM) {
		XRISP_PR_ERROR("ID:%d camera id:%d is in AP_CAM, reject SH power on.",
			aoc_req->counter, aoc_req->cam_id);
		mutex_unlock(&aoc->power_mlock);
		return -EBUSY;
	}

	start_time = jiffies;
	if (is_enable)
		xrisp_aoc_set_cam_stat(aoc, aoc_req->cam_id, true);
	ret = xrisp_sensor_power_set_from_sh(aoc_req->cam_id, is_enable);
	if (ret) {
		XRISP_PR_ERROR("ID:%d camera id:%d power %s failure:%d.",
			aoc_req->counter, aoc_req->cam_id, (is_enable ? "on":"off"), ret);
		xrisp_aoc_set_cam_stat(aoc, aoc_req->cam_id, false);
	} else {
		if (!is_enable)
			xrisp_aoc_set_cam_stat(aoc, aoc_req->cam_id, false);
		end_time = jiffies;
		XRISP_PR_INFO("ID:%d camera id:%d power %s success, used-time:%dms.",
			aoc_req->counter, aoc_req->cam_id, (is_enable ? "on":"off"),
			(unsigned int)jiffies_to_msecs((end_time - start_time)));
	}
	mutex_unlock(&aoc->power_mlock);

	return ret;
}

static void xrisp_aoc_pm_handler(struct work_struct *work)
{
	int ret = 0;
	struct xrisp_aoc_dev *aoc = container_of(work, struct xrisp_aoc_dev, aoc_pm_work);
	unsigned long flags;
	struct aoc_pw_data *cmd_data = NULL;

	while (1) {
		cmd_data = NULL;

		spin_lock_irqsave(&aoc->cmd_lock, flags);
		if (!list_empty(&aoc->cmd_list)) {
			cmd_data = list_first_entry(&aoc->cmd_list,
					struct aoc_pw_data, node);
			list_del(&cmd_data->node);
		}
		spin_unlock_irqrestore(&aoc->cmd_lock, flags);

		if (!cmd_data)
			break;

		switch (cmd_data->cmd) {
		case CMD_SH_TO_AP_AOC_ISP_POWER_REQUEST: {
			struct aoc_isp_pw_request aoc_req;
			int power_ret = 0;

			/* MISRA compliance: copy from byte array to struct */
			if (sizeof(aoc_req) > XR_AOC_ISP_IPC_DATA_SIZE) {
				XRISP_PR_ERROR("data too large for buffer");
				kfree(cmd_data);
				continue;
			}
			memcpy(&aoc_req, cmd_data->info, sizeof(aoc_req));
			XRISP_PR_INFO("ID:%d Request camera id:%d power_type:%d.",
				aoc_req.counter, aoc_req.cam_id, aoc_req.power_type);
			power_ret = xrisp_aoc_process_sh_pw_request(aoc, &aoc_req);
			xrisp_aoc_ap_to_sh_pw_ack(&aoc_req, power_ret);
		} break;
		case CMD_SH_TO_AP_AOC_ISP_POWER_ACK: {
			struct aoc_isp_pw_ack aoc_ack;

			/* MISRA compliance: copy from byte array to struct */
			if (sizeof(aoc_ack) > XR_AOC_ISP_IPC_DATA_SIZE) {
				XRISP_PR_ERROR("data too large for buffer");
				kfree(cmd_data);
				continue;
			}
			memcpy(&aoc_ack, cmd_data->info, sizeof(aoc_ack));
			XRISP_PR_INFO("ID:%d Ack camera id:%d power_type:%d %s .",
				aoc_ack.counter, aoc_ack.cam_id, aoc_ack.power_type,
				(aoc_ack.result == AOC_ISP_SUCCESS) ? "success" : "fail");
		} break;
		default: {
			XRISP_PR_ERROR("Invalid cmd:%d.", cmd_data->cmd);
			ret = -EINVAL;
		} break;
		}

		kfree(cmd_data);
	}
}

static int xrisp_aoc_recv_callback(struct ipc_pkt *pkt, u16 ipc_tag, u8 cmd, void *arg)
{
	struct xrisp_aoc_dev *aoc = (struct xrisp_aoc_dev *)arg;
	struct aoc_pw_data   *cmd_data = NULL;
	unsigned long flags = 0;
	uint32_t data_size = 0;

	if (!pkt) {
		XRISP_PR_ERROR("pkt is NULL.");
		return -EINVAL;
	}
	if (!aoc) {
		XRISP_PR_ERROR("aoc is NULL");
		return -EFAULT;
	}
	if (ipc_tag != TAG_SH_AOC_CAM) {
		XRISP_PR_ERROR("xrisp aoc protocol tag invalid.");
		return -EPROTO;
	}

	if (cmd == CMD_SH_TO_AP_AOC_ISP_POWER_REQUEST) {
		data_size = sizeof(struct aoc_isp_pw_request);
	} else if (cmd == AOC_CAM_POWER_OFF_ACK) {
		data_size = sizeof(struct aoc_isp_pw_ack);
	} else {
		XRISP_PR_ERROR("Invalid cmd:%d.", cmd);
		return -EINVAL;
	}

	if ((pkt->header.data_len != data_size) ||
		pkt->header.data_len > XR_AOC_ISP_IPC_DATA_SIZE) {
		XRISP_PR_ERROR("mismatch data_size:%d, expect:%u max:%u",
			pkt->header.data_len, data_size, XR_AOC_ISP_IPC_DATA_SIZE);
		return -EINVAL;
	}

	cmd_data = kzalloc(sizeof(struct aoc_pw_data), GFP_ATOMIC);
	if (cmd_data == NULL) {
		XRISP_PR_ERROR("xrisp allocate cmd data failure.");
		return -ENOMEM;
	}

	INIT_LIST_HEAD(&cmd_data->node);
	cmd_data->cmd = cmd;
	memcpy(cmd_data->info, pkt->data, data_size);

	spin_lock_irqsave(&aoc->cmd_lock, flags);
	list_add_tail(&cmd_data->node, &aoc->cmd_list);
	spin_unlock_irqrestore(&aoc->cmd_lock, flags);

	queue_work(aoc->aoc_wq, &aoc->aoc_pm_work);
	return 0;
}

static int xrisp_aoc_ipc_init(struct xrisp_aoc_dev *aoc)
{
	int ret = -1;
	struct ipc_notifier_info *sh_notifier;

	if (!aoc) {
		XRISP_PR_ERROR("aoc is NULL\n");
		return -EINVAL;
	}

	aoc->aoc_wq = alloc_workqueue("xrisp_aoc_wq", WQ_HIGHPRI | WQ_UNBOUND | WQ_MEM_RECLAIM, 0);
	if (!aoc->aoc_wq) {
		XRISP_PR_ERROR("alloc_workqueue failure\n");
		return -ENOMEM;
	}

	INIT_WORK(&aoc->aoc_pm_work, xrisp_aoc_pm_handler);

	sh_notifier = &aoc->sh_notifier;
	sh_notifier->callback = xrisp_aoc_recv_callback;
	sh_notifier->arg = (void *)aoc;
	ret = sh_register_recv_notifier(XRISP_AOC_MBOX_CH, TAG_SH_AOC_CAM, sh_notifier);
	if (ret) {
		XRISP_PR_ERROR("register aoc recv cb failure, ret:%d", ret);
		goto put_wq;
	}
	xrisp_aoc_dfx_register();

	return 0;

put_wq:
	destroy_workqueue(aoc->aoc_wq);
	return ret;
}

static int xrisp_aoc_ipc_deinit(struct xrisp_aoc_dev *aoc)
{
	int ret = -1;

	if (!aoc) {
		XRISP_PR_ERROR("aoc is NULL\n");
		return -EINVAL;
	}
	xrisp_aoc_dfx_unregister();
	ret = sh_unregister_recv_notifier(XRISP_AOC_MBOX_CH, TAG_SH_AOC_CAM, &aoc->sh_notifier);
	if (ret) {
		XRISP_PR_ERROR("unregister aoc recv cb failure, ret:%d", ret);
		return ret;
	}

	if (aoc->aoc_wq)
		destroy_workqueue(aoc->aoc_wq);

	return 0;
}

static void xrisp_dump_mem_init(struct xrisp_aoc_dev *aoc)
{
	struct device_node *np = NULL;
	struct reserved_mem *rsv_mem = NULL;
	struct xrisp_mem_info *mem_info = &aoc->mem_info;

	np = of_find_node_by_name(NULL, "rsv_mem_aoc_dump");
	if (!np) {
		XRISP_PR_INFO("aoc dump memory not found.");
		goto disable_mem;
	}

	rsv_mem = of_reserved_mem_lookup(np);
	if (!rsv_mem) {
		XRISP_PR_ERROR("parse aoc rsv mem failure.");
		goto disable_mem;
	}

	mem_info->phy_addr = rsv_mem->base + XR_AOC_IMPORT_MEM_OFFSET;
	mem_info->size = XR_AOC_IMPORT_MEM_SIZE;
	mem_info->enable = 1;

	XRISP_PR_INFO("aoc rsv mem:0x%lx size:0x%x.",
		(unsigned long)mem_info->phy_addr, mem_info->size);

	return;

disable_mem:
	mem_info->enable = 0;
}


static int xrisp_aoc_parse_cam_info(struct device_node *np,
	const char *name, uint32_t count, uint32_t tab[])
{
	int ret = 0;

	ret = of_property_count_u32_elems(np, name);
	if (ret <= 0) {
		XRISP_PR_ERROR("Not found %s, ret:%d.", name, ret);
		return ret;
	}
	if (ret != count) {
		XRISP_PR_ERROR("mismatch %s tab size, ret:%d", name, ret);
		return -EINVAL;
	}
	ret = of_property_read_u32_array(np, name, tab, count);
	if (ret) {
		XRISP_PR_ERROR("get %s failure, ret:%d", name, ret);
		return -EINVAL;
	}

	return 0;
}

static int xrisp_aoc_parse_cam(struct xrisp_aoc_dev *aoc)
{
	int ret = 0;
	int i = 0;
	struct xrisp_aoc_dt_cam dt_cam[] = {
		{.name = "cam-id-tab"},
		{.name = "cam-pos-tab"},
		{.name = "cam-width-tab"}
	};

	ret = of_property_count_u32_elems(aoc->dev->of_node, "cam-id-tab");
	if (ret <= 0) {
		XRISP_PR_ERROR("Not found cam-id-tab, ret:%d.", ret);
		return -EINVAL;
	}
	if (ret > XRISP_AOC_MAX_CAM_NUM) {
		XRISP_PR_ERROR("max support cam:%d current cam:%d.", XRISP_AOC_MAX_CAM_NUM, ret);
		return -EINVAL;
	}
	aoc->cam_num = ret;

	for (i = 0; i < ARRAY_SIZE(dt_cam); i++) {
		ret = xrisp_aoc_parse_cam_info(aoc->dev->of_node,
			dt_cam[i].name, aoc->cam_num, dt_cam[i].tab);
		if (ret) {
			XRISP_PR_ERROR("parse %s failure.", dt_cam[i].name);
			return -EINVAL;
		}
	}

	for (i = 0; i < aoc->cam_num; i++) {
		aoc->cam_info[i].cam_id = dt_cam[0].tab[i];
		aoc->cam_info[i].pos = dt_cam[1].tab[i];
		aoc->cam_info[i].width = dt_cam[2].tab[i];
		aoc->cam_info[i].is_valid = true;
		atomic_set(&(aoc->cam_info[i].power_status), 0);
	}
	return 0;
}

static int xrisp_aoc_probe(struct platform_device *pdev)
{
	int ret = 0;
	struct xrisp_aoc_dev *aoc;
	struct resource *res;
	unsigned int hw_spinlock_id = 0;

	aoc = devm_kzalloc(&pdev->dev, sizeof(struct xrisp_aoc_dev), GFP_KERNEL);
	if (!aoc) {
		XRISP_PR_ERROR("alloc aoc dev failure.");
		return -ENOMEM;
	}

	aoc->dev = &pdev->dev;
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (!res) {
		XRISP_PR_ERROR("aoc get mem resource failure!");
		return -EINVAL;
	}
	aoc->sc_basesize = resource_size(res);
	aoc->sc_baseaddr = devm_ioremap(&pdev->dev, res->start, aoc->sc_basesize);
	if (!aoc->sc_baseaddr) {
		XRISP_PR_ERROR("aoc mem ioremap failure!");
		return -ENOMEM;
	}

	ret = of_property_read_u32(aoc->dev->of_node, "hw-spinlock", &hw_spinlock_id);
	if (ret < 0) {
		XRISP_PR_ERROR("get hwspin id failure");
		return ret;
	}
	XRISP_PR_INFO("aoc get hwspin_lock id: %u\n", hw_spinlock_id);
	aoc->hwspin_lock = hwspin_lock_request_specific(hw_spinlock_id);
	if (!aoc->hwspin_lock) {
		XRISP_PR_ERROR("get hwspin_lock failure");
		return -EBUSY;
	}

	ret = xrisp_aoc_parse_cam(aoc);
	if (ret) {
		XRISP_PR_ERROR("get cam dt failure");
		return -EINVAL;
	}

	INIT_LIST_HEAD(&aoc->cmd_list);
	spin_lock_init(&aoc->cmd_lock);

	aoc->mdev.name = "xrisp-aoc";
	aoc->mdev.minor = MISC_DYNAMIC_MINOR;
	aoc->mdev.parent = &pdev->dev;
	aoc->mdev.fops = &xrisp_aoc_fops;

	ret = misc_register(&aoc->mdev);
	if (ret) {
		XRISP_PR_ERROR("aoc register misc device failure!");
		return ret;
	}

	mutex_init(&aoc->slc_mlock);
	mutex_init(&aoc->power_mlock);
	idr_init(&aoc->ctx_idr);
	spin_lock_init(&aoc->id_slock);
	platform_set_drvdata(pdev, aoc);
	g_aoc = aoc;
	init_waitqueue_head(&aoc->dfx_info.wait_queue);
	mutex_init(&aoc->dfx_info.mlock);
	xrisp_dump_mem_init(aoc);
	xrisp_aoc_ipc_init(aoc);
	for (int i = 0; i < aoc->cam_num; i++)
		xrisp_aoc_set_power_status(aoc->cam_info[i].cam_id, AOC_CAM_POWER_IDLE, true);

	XRISP_PR_DEBUG("aoc probe success!");
	return ret;
}

static void xrisp_aoc_remove(struct platform_device *pdev)
{
	struct xrisp_aoc_dev *aoc;

	g_aoc = NULL;
	aoc = platform_get_drvdata(pdev);
	if (!aoc) {
		XRISP_PR_ERROR("get aoc data failure!");
		return;
	}

	if (aoc->hwspin_lock)
		hwspin_lock_free(aoc->hwspin_lock);

	xrisp_aoc_ipc_deinit(aoc);
	misc_deregister(&aoc->mdev);
	XRISP_PR_INFO("xrisp aoc remove success!\n");
}

static const struct of_device_id xrisp_aoc_dt_match[] = {
	{.compatible = "xring,aoc-isp"},
	{ }
};

MODULE_DEVICE_TABLE(of, xrisp_aoc_dt_match);

static struct platform_driver xrisp_aoc_driver = {
	.probe = xrisp_aoc_probe,
	.remove = xrisp_aoc_remove,
	.driver = {
		.name = "xring,aoc-isp",
		.owner = THIS_MODULE,
		.of_match_table = xrisp_aoc_dt_match,
	},
};

int xrisp_aoc_init(void)
{
	int32_t ret = 0;

	ret = platform_driver_register(&xrisp_aoc_driver);
	if (ret < 0)
		XRISP_PR_ERROR("platform_driver_register failed, ret =%d", ret);
	return ret;
}

void xrisp_aoc_exit(void)
{
	platform_driver_unregister(&xrisp_aoc_driver);
}

MODULE_DESCRIPTION("xrisp aoc driver");
MODULE_LICENSE("GPL");
