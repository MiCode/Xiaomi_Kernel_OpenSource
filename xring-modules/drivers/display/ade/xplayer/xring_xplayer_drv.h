/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef _XRING_XPLAYER_DRV_H_
#define _XRING_XPLAYER_DRV_H_

#include <linux/dma-buf.h>
#include <linux/platform_device.h>
#include <linux/types.h>
#include <linux/kfifo.h>
#include <linux/spinlock.h>
#include <linux/wait.h>
#include <display/xring_xplayer_uapi.h>

#define xplayer_check_and_return(condition, ret, msg, ...) \
	do { \
		if (condition) { \
			pr_err(msg, ##__VA_ARGS__);\
			return ret; \
		} \
	} while (0)

#define xplayer_check(condition, msg, ...) \
	do { \
		if (condition) { \
			pr_err(msg, ##__VA_ARGS__);\
			return; \
		} \
	} while (0)

typedef void (*xplayer_notify_event_func)(enum xplayer_event);

/**
 * @xplayer_data - core data for xplayer driver
 * @pdev: platform device for xplayer driver
 * @chr_major: device num for xplayer device
 * @chr_class: class xplayer device belong to
 * @chr_dev: character device for xplayer drivers
 * @source_opened: source opened
 * @sink_opened: sink opened
 */
struct xplayer_data {
	struct platform_device *pdev;

	int chr_major;
	struct class *chr_class;
	struct device *chr_dev;

	atomic_t source_opened;
	atomic_t sink_opened;
};

/**
 * @xplayer_info_work - work for xplayer service
 * @data: data for xplayer service
 * @lock: lock for xplayer service
 * @wq: wait queue for xplayer service
 */
struct xplayer_info_work {
	struct kfifo data;
	spinlock_t lock;
	wait_queue_head_t wq;
};

/**
 * @xplayer_base - base for xplayer driver
 * @is_source: is source
 * @stopped: stopped
 * @wr_count: write and read count
 * @info_work: work for xplayer service
 */
struct xplayer_base {
	bool is_source;
	atomic_t stopped;
	atomic_t wr_count;
	struct xplayer_info_work *info_work;
};

/**
 * @xplayer_drv_register - xplayer driver register
 * @return:0 on success, other on failure
 */
int xplayer_drv_register(void);

/**
 * @xplayer_drv_unregister - xplayer driver unregister
 */
void xplayer_drv_unregister(void);

/**
 * @xplayer_get_device - get xplayer device
 */
struct platform_device *xplayer_get_device(void);

extern int dpu_wfd_sink_init(void);
extern int dpu_wfd_sink_deinit(void);
extern void dpu_wfd_sink_set_sg_table(struct dma_buf *buf, struct sg_table *sgt,
		int tlb_index, struct xplayer_iommu_format_info *iommu_info);
extern void dpu_wfd_event_register(xplayer_notify_event_func func, bool is_source);
extern void dpu_wfd_event_unregister(bool is_source);
extern void dpu_wfd_sink_set_present_index(u8 slice_index);
extern void dpu_wfd_sink_get_cmdlist_addr(dma_addr_t phy_addr[]);
extern void dpu_wfd_sink_get_cmdlist_config(uint32_t phy_addr[], int *tlb_index);
extern void dpu_wfd_sink_get_tlb_index(int *tlb_index);

#endif /* _XRING_XPLAYER_DRV_H_ */
