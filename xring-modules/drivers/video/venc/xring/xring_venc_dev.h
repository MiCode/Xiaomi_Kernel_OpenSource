/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VENC_DEV_H
#define _XRING_VENC_DEV_H
#include <linux/dcache.h>
#include <linux/cdev.h>
#include "xring/xring_venc_dbgfs.h"
#include "plat/include/xring_venc_platform_wrapper.h"
#include "xring/xring_venc_mdr.h"
#include "xring/power_mgr/xring_venc_power_common.h"
#include "xring/xring_venc_clk_manager.h"
#include "xring/xring_venc_wfd.h"
#include "plat/include/xring_venc_noc_plat.h"

#define VENC_MAX_WDT_COUNT 1

#ifdef CONFIG_XRING_SUPPORT_SMMU
#ifdef CONFIG_XRING_VIDEO_VPU_O3
#define VCMDBUF_TOTAL_SIZE (2 * 1024 * 1024 + 16 * 1024)
#else
#define VCMDBUF_TOTAL_SIZE (2 * 1024 * 1024)
#endif
#endif

/****************************************************************
 * external/global variables declarations for module params
 ***************************************************************/
extern unsigned long ddr_offset;
extern u32 arbiter_weight;
extern u32 arbiter_urgent;
extern u32 arbiter_timewindow;
extern u32 arbiter_bw_overflow;
extern unsigned long sw_timeout_time;
extern u32 use_timer_polling_isr;
extern u32 one_job_wait_time;
extern struct platform_device *venc_pdev;

/* A collection of operation interfaces provided by vcx_enc */
struct xring_vcmd_dev_ops {
	const struct file_operations *fops;
	int (*init)(void **handler, struct device *dev);
	int (*cleanup)(void *handler);
};

/***************************************************************
 * xring_venc driver functions declarations
 ***************************************************************/
extern struct xring_vcmd_dev_ops xring_venc_vcmd_ops;

/*
 * xring custom feature function,
 * added in the following structure
 */
struct xring_venc_dev {
	struct cdev cdev;
	dev_t major;
	struct device *dev;
	struct device *venc_dev;
	struct class *cls;
	/* Save handle of vcmd_mgr_t */
	void *priv_data;
	struct xring_venc_power_mgr *pm;
	struct xring_venc_clk_mgr *cm;
	struct xring_venc_wfd_mgr *wm;
	struct xring_venc_noc_mgr *noc_mgr;
	/* xring debugfs dir */
	struct dentry *venc_dbgfs_dir;
	/* xring platform file */
	struct dentry *plat_dbgfs_file;
	/* vcx_vcmd ops */
	struct xring_vcmd_dev_ops *vcmd_ops;
	/* xring dbgfs ops */
	struct xring_venc_dbgfs_ops *dbgfs_ops;
	/* xring force power ops */
	struct xring_venc_force_power_ops *force_power_ops;
	/* xring power manager ops */
	struct xring_venc_pm_ops *pm_ops;
	/* xring mdr ops */
	struct xring_venc_mdr_ops *mdr_ops;
	/* xring clk manager ops */
	struct xring_venc_clk_ops *clk_ops;
	/* xring wfd ops */
	struct xring_venc_wfd_ops *wfd_ops;
	struct xring_venc_noc_ops *noc_ops;
	// re-power venc sub-system
	u32 wdt_trigger_count;
};


#if defined(CONFIG_XRING_VPU)
#define XRING_PM_LOCK(enc_dev) \
	do { \
		if (enc_dev && enc_dev->pm) \
			mutex_lock(&(enc_dev)->pm->pm_lock); \
	} while (0)

#define XRING_PM_UNLOCK(enc_dev) \
	do { \
		if (enc_dev && enc_dev->pm) \
			mutex_unlock(&(enc_dev)->pm->pm_lock); \
	} while (0)

#define XRING_PM_SET_ABORT(enc_dev, value) \
	do { \
		if (enc_dev && enc_dev->pm) \
			enc_dev->pm->in_abort = (value); \
	} while (0)

#define XRING_POWER_IS_DESIRED(enc_dev) ({ \
	u8 __ret = 1; \
	struct xring_venc_dev *__d = (enc_dev); \
	if (__d->pm && __d->pm_ops && __d->pm_ops->power_is_desired) { \
		if (!__d->pm_ops->power_is_desired(__d->pm)) { \
			vcmd_klog(LOGLVL_WARNING, "venc has been powered off\n"); \
			__ret = 0; \
		} \
	} \
	__ret; \
})

#define XRING_POWER_IS_SUSPENDING(enc_dev) ({ \
	u8 __ret = 0; \
	struct xring_venc_dev *__d = (enc_dev); \
	if (__d->pm && __d->pm_ops && __d->pm_ops->power_is_suspending) { \
		if (__d->pm_ops->power_is_suspending(__d->pm)) { \
			vcmd_klog(LOGLVL_WARNING, "venc is suspending!\n"); \
			__ret = 1; \
		} \
	} \
	__ret; \
})


#define XRING_RUNTIME_PM_LOCK(enc_dev) \
	do { \
		if (enc_dev && \
			enc_dev->priv_data && \
			enc_dev->pm && \
			enc_dev->pm->runtime.enable && \
			enc_dev->pm_ops) \
			mutex_lock(&(enc_dev)->pm->runtime.rpm_lock); \
	} while (0)

#define XRING_RUNTIME_PM_UNLOCK(enc_dev) \
	do { \
		if (enc_dev && \
				enc_dev->priv_data && \
				enc_dev->pm && \
				enc_dev->pm->runtime.enable && \
				enc_dev->pm_ops) \
			mutex_unlock(&(enc_dev)->pm->runtime.rpm_lock); \
	} while (0)
#else
#define XRING_PM_LOCK(enc_dev)
#define XRING_PM_UNLOCK(enc_dev)
#define XRING_PM_SET_ABORT(enc_dev, value)
#define XRING_POWER_IS_DESIRED(enc_dev) 1
#define XRING_POWER_IS_SUSPENDING(enc_dev) 0
#define XRING_RUNTIME_PM_LOCK(enc_dev)
#define XRING_RUNTIME_PM_UNLOCK(enc_dev)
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

void xring_hook_subsys_reset(struct xring_venc_dev *enc_dev, u32 modid, u8 report_mdr);
void xring_venc_read_registers(vcmd_mgr_t *vcmd_mgr);

#endif /* _XRING_VENC_DEV_H */
