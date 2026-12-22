/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VDEC_DEV_H
#define _XRING_VDEC_DEV_H
#include <linux/dcache.h>
#include <linux/cdev.h>

#include "xring_vdec_dbgfs.h"
#include "plat/include/xring_vdec_platform_wrapper.h"
#include "xring_vdec_mdr.h"
#include "xring/power_mgr/xring_vdec_power_common.h"
#include "xring/xring_vdec_clk_manager.h"
#include "xring/xring_vdec_wfd.h"

#define VDEC_MAX_WDT_COUNT 2

#ifdef CONFIG_XRING_SUPPORT_SMMU
#ifdef CONFIG_XRING_VIDEO_VPU_O3
#define VCMDBUF_TOTAL_SIZE (2 * 1024 * 1024 + 16 * 1024)
#else
#define VCMDBUF_TOTAL_SIZE (2 * 1024 * 1024)
#endif
#endif

/* module parameters */
extern u32 arbiter_weight;
extern u32 arbiter_urgent;
extern u32 arbiter_timewindow;
extern u32 arbiter_bw_overflow;
extern unsigned long sw_timeout_time;
extern u32 use_vcmd;
extern unsigned long ddr_offset;
extern u32 use_timer_polling_isr;
extern u32 one_job_wait_time;
extern unsigned long base_port;
extern unsigned int reg_access_opt;
extern struct platform_device *vdec_pdev;

/* A collection of operation interfaces provided by hantrodec */
struct dec_dev_ops {
	const struct file_operations *fops;
	int (*init)(void **handler, struct device *dev);
	void (*cleanup)(void *handler);
};

extern struct dec_dev_ops xring_hantrodec_ops;

/*
 * xring custom feature function,
 * added in the following structure
 */
struct xring_vdec_dev {
	struct cdev cdev;
	dev_t major;
	struct device *dev;
	struct device *vdec_dev;
	struct class *cls;
	/* Save handle of subsys_mgr */
	void *priv_data;
	struct xring_vdec_power_mgr *pm;
	struct xring_vdec_clk_mgr *cm;
	struct xring_vdec_wfd_mgr *wm;
	/* xring debugfs dir */
	struct dentry *vdec_dbgfs_dir;
	/* xring platform file */
	struct dentry *plat_dbgfs_file;
	/* hantrodec ops */
	struct dec_dev_ops *hantro_ops;
	/* xring dbgfs ops */
	struct xring_vdec_dbgfs_ops *dbgfs_ops;
	/* xring force power ops */
	struct xring_vdec_force_power_ops *force_power_ops;
	/* xring power manager ops */
	struct xring_vdec_pm_ops *pm_ops;
	/* xring mdr ops */
	struct xring_vdec_mdr_ops *mdr_ops;
	/* xring clk manager ops */
	struct xring_vdec_clk_ops *clk_ops;
	/* xring wfd ops */
	struct xring_vdec_wfd_ops *wfd_ops;

	// re-power vdec sub-system
	u32 wdt_trigger_count;
};

#if defined(CONFIG_XRING_VPU)
#define XRING_PM_LOCK(dec_dev) \
	do { \
		if (dec_dev && dec_dev->pm) \
			mutex_lock(&(dec_dev)->pm->pm_lock); \
	} while (0)

#define XRING_PM_UNLOCK(dec_dev) \
	do { \
		if (dec_dev && dec_dev->pm) \
			mutex_unlock(&(dec_dev)->pm->pm_lock); \
	} while (0)

#define XRING_PM_SET_ABORT(dec_dev, value) \
	do { \
		if (dec_dev && dec_dev->pm) \
			dec_dev->pm->in_abort = (value); \
	} while (0)

#define XRING_POWER_IS_DESIRED(dec_dev) ({ \
	u8 __ret = 1; \
	struct xring_vdec_dev *__d = (dec_dev); \
	if (__d->pm && __d->pm_ops && __d->pm_ops->power_is_desired) { \
		if (!__d->pm_ops->power_is_desired(__d->pm)) { \
			vcmd_klog(LOGLVL_WARNING, "vdec has been powered off\n"); \
			__ret = 0; \
		} \
	} \
	__ret; \
})

#define XRING_POWER_IS_SUSPENDING(dec_dev) ({ \
	u8 __ret = 0; \
	struct xring_vdec_dev *__d = (dec_dev); \
	if (__d->pm && __d->pm_ops && __d->pm_ops->power_is_suspending) { \
		if (__d->pm_ops->power_is_suspending(__d->pm)) { \
			vcmd_klog(LOGLVL_WARNING, "vdec is suspending!\n"); \
			__ret = 1; \
		} \
	} \
	__ret; \
})

#define XRING_RUNTIME_PM_LOCK(dec_dev) \
	do { \
		if (dec_dev && \
			dec_dev->priv_data && \
			dec_dev->pm && \
			dec_dev->pm->runtime.enable && \
			dec_dev->pm_ops) \
			mutex_lock(&(dec_dev)->pm->runtime.rpm_lock); \
	} while (0)

#define XRING_RUNTIME_PM_UNLOCK(dec_dev) \
	do { \
		if (dec_dev && \
				dec_dev->priv_data && \
				dec_dev->pm && \
				dec_dev->pm->runtime.enable && \
				dec_dev->pm_ops) \
			mutex_unlock(&(dec_dev)->pm->runtime.rpm_lock); \
	} while (0)

#else
#define XRING_PM_LOCK(dec_dev)
#define XRING_PM_UNLOCK(dec_dev)
#define XRING_PM_SET_ABORT(dec_dev, value)
#define XRING_POWER_IS_DESIRED(vcmd_mgr) 1
#define XRING_POWER_IS_SUSPENDING(vcmd_mgr) 0
#define XRING_RUNTIME_PM_LOCK(dec_dev)
#define XRING_RUNTIME_PM_UNLOCK(dec_dev)
#endif

#if defined(CONFIG_XRING_VCMD_BUFFER_OPTIMIZE)
#define XRING_REGBUF_LOCK(vcmd_mgr) \
	do { \
		if (vcmd_mgr) \
			mutex_lock(&vcmd_mgr->reg_buf_lock); \
	} while (0)

#define XRING_REGBUF_UNLOCK(vcmd_mgr) \
	do { \
		if (vcmd_mgr) \
			mutex_unlock(&vcmd_mgr->reg_buf_lock); \
	} while (0)
#else
#define XRING_REGBUF_LOCK(vcmd_mgr)
#define XRING_REGBUF_UNLOCK(vcmd_mgr)
#endif

void xring_hook_subsys_reset(struct xring_vdec_dev *dec_dev, u32 modid, u8 report_mdr);
#endif /* _XRING_VDEC_DEV_H */
