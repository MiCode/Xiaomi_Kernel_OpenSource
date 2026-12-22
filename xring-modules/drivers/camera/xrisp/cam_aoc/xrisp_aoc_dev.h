/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef XRISP_AOC_H
#define XRISP_AOC_H
#include <linux/fs.h>
#include <linux/atomic.h>
#include <linux/mutex.h>
#include <linux/debugfs.h>
#include <linux/device.h>
#include <aoc/aoc_ap_sh.h>

#define MIN_AOC_CTX_ID 1
#define MAX_AOC_CTX_ID 255
#define GET_HARDWARE_LOCK_TIMEOUT   10  /* 10ms */

#define XRISP_AOC_MAX_CAM_NUM        3

#define WRITE_MASK_ENABLE  16
#define XRISP_MASK(width)     ((1U << (width)) - 1)
#define XRISP_FIELD_MASK(pos, width) (XRISP_MASK(width) << (pos))

#define XRISP_GET_FIELD(reg_val, pos, width) \
	(((reg_val) >> (pos)) & XRISP_MASK(width))

#define XRISP_SET_FIELD(reg_val, pos, width, val) \
	(((reg_val) & ~XRISP_FIELD_MASK(pos, width)) | (((val) & XRISP_MASK(width)) << (pos)) | \
		(XRISP_MASK(width) << (pos + WRITE_MASK_ENABLE)))

#define XR_AOC_IMPORT_MEM_OFFSET   0xE00000
#define XR_AOC_IMPORT_MEM_SIZE     0x200000
#define XR_AOC_ISP_IPC_DATA_SIZE   60
#define XR_AOC_CAM_POWER_TIMEOUT   100


struct xrisp_mem_info {
	uint32_t enable;
	uint32_t size;
	uint64_t phy_addr;
};

struct xrisp_aoc_ctx {
	int id;
	void *drv_data;
	atomic_t slc_enable_cnt;
};

struct xrisp_aoc_cam_info {
	int cam_id;
	uint32_t pos;
	uint32_t width;
	uint32_t is_valid;
	atomic_t power_status;
};

struct xrisp_aoc_dt_cam {
	const char *name;
	uint32_t tab[XRISP_AOC_MAX_CAM_NUM];
};

struct xrisp_aoc_dfx_info {
	struct mutex mlock;
	int available;
	wait_queue_head_t wait_queue;
	char buffer[64];
};

struct xrisp_aoc_dev {
	struct miscdevice mdev;
	struct device *dev;
	void __iomem  *sc_baseaddr;
	uint32_t      sc_basesize;
	struct hwspinlock *hwspin_lock;
	struct workqueue_struct *aoc_wq;
	struct work_struct aoc_pm_work;
	struct list_head cmd_list;
	spinlock_t cmd_lock;
	int32_t slc_enable;
	struct mutex slc_mlock;
	struct mutex power_mlock;
	struct xrisp_mem_info mem_info;
	struct aoc_load_status load_status;
	struct dentry *dentry;
	struct idr ctx_idr;
	spinlock_t id_slock;
	struct xrisp_aoc_dfx_info dfx_info;
	struct ipc_notifier_info sh_notifier;
	uint32_t cam_num;
	uint32_t ipc_counter;
	struct xrisp_aoc_cam_info cam_info[XRISP_AOC_MAX_CAM_NUM];
};

struct aoc_pw_data {
	struct list_head node;
	uint8_t cmd;
	uint8_t info[XR_AOC_ISP_IPC_DATA_SIZE];
};


#endif /* XRISP_AOC_H */
