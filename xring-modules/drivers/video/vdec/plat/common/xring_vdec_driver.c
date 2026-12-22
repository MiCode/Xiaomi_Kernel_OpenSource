// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/sched.h>
#include <linux/version.h>
#include <linux/of.h>
#include <linux/types.h>
#include <linux/mod_devicetable.h>
#include <linux/platform_device.h>
#include <linux/mod_devicetable.h>
#include <linux/dma-buf.h>
#include <linux/of_device.h>
#include <linux/vmalloc.h>
#include <linux/of_platform.h>

#include "common/subsys.h"
#include "common/klog.h"
#include "common/hantrodec_priv.h"
#include <dt-bindings/xring/platform-specific/vpu/vdec/hantrodec.h>
#include "plat/include/xring_vdec_platform_wrapper.h"
#include "xring/xring_vdec_dbgfs.h"
#include "xring/xring_vdec_dev.h"
#include "xring/xring_vdec_mdr.h"
#include "xring/xring_vdec_wfd.h"
#include "xring_vpu_ftrace.h"
#include "xring_memmap.h"

#define DRIVER_NAME "xring_vdec"
#define XRING_VPU_DEC		(1 << 1)
#ifdef CONFIG_XRING_VIDEO_VPU_O3
#define XRING_VPU_DEC_DRM	(1 << 4)
#endif
/**
 * module param:
 *  base_port        - base address for single core legacy mode
 *  reg_access_opt   - register access option:
 *                     0: access all registers
 *                     1: access specified registers
 *  dec_dev_n        - device name
 *  vsi_kloglvl      - kernel driver log level, default is LOGLVL_ERROR
 *  arbiter_urgent      - 0: normal priority
 *                        1: urgent priority
 *  arbiter_weight      - normal priority, it indicates required bandwidth
 *                        urgent priority, it indicates urgent level
 *  arbiter_timewindow  - time window, 2^n cycles
 *  arbiter_bw_overflow - 0: can't overflow
 *                        1: can overflow
 *  sw_timeout_time     - VF timeout time after PF reset vcmd
 *  use_vcmd            - use vcmd mode or not
 *  ddr_offset          - set ddr offset of available memory
 *  use_timer_polling_isr - whether to use timer polling isr
 *                          0: use, 1: not use
 *  one_job_wait_time     - the time to wait for one job to finish
 */
unsigned long base_port = -1;
unsigned int reg_access_opt;
char *dec_dev_n = "xring_vdec";
int vsi_kloglvl = XRING_LOGLVL_WARNING;
ulong vsi_klogMask = XRING_VDEC_LOGMASK_DEFAULT;
ulong xring_ftraceMask = XRING_VDEC_FTRACEMASK_DEFAULT;
int vsi_dumplvl = DUMP_REGISTER_LEVEL_BRIEF_ONERROR;
u32 arbiter_weight = 0x1d;
u32 arbiter_urgent;
u32 arbiter_timewindow = 0x1d;
u32 arbiter_bw_overflow;
unsigned long sw_timeout_time = SW_TIMEOUT_TIME_FOR_ARBITER;
u32 use_vcmd = 1;
unsigned long ddr_offset;
u32 use_timer_polling_isr;
u32 one_job_wait_time = ONE_JOB_WAIT_TIME;
struct platform_device *vdec_pdev; // pm dfx

/* Xring module_param(name, type, perm) */
module_param(vsi_kloglvl, int, 0644);
module_param(vsi_klogMask, ulong, 0644);
module_param(vsi_dumplvl, int, 0644);
module_param(xring_ftraceMask, ulong, 0644);

/******************************************************************
 * platform device and driver related declarations
 ******************************************************************/

/* for match platform driver.
 */
static const struct platform_device_info xring_vdec_platform_info = {
	.name = DRIVER_NAME,
	.id = -1,
	.dma_mask = DMA_BIT_MASK(32),
};

/* struct used for matching a device */
static const struct of_device_id of_xring_vdec_match[] = {
	{
		.compatible = "xring,vpu-dec", // used for matching device and driver
	},
	{ /* sentinel */ }
};

MODULE_DEVICE_TABLE(of, of_xring_vdec_match);

static int dec_chrdev_register(struct xring_vdec_dev *dec_dev)
{
	dev_t vcx_major;
	int ret;

	dec_dev->cls = class_create("xring_vdec_cls");
	if (IS_ERR(dec_dev->cls)) {
		vdec_klog(LOGLVL_ERROR, "Unable to create class, err = %d\n", (int)PTR_ERR(dec_dev->cls));
		return -EFAULT;
	}

	/* dynamic allocate device number */
	ret = alloc_chrdev_region(&vcx_major, 0, 1, dec_dev_n);
	if (ret < 0) {
		vdec_klog(LOGLVL_ERROR, "%s: unable to get major\n", __func__);
		goto err1;
	}

	dec_dev->major = vcx_major;
	vdec_klog(LOGLVL_FLOW, "device major is %d minor is %d\n",
			MAJOR(vcx_major), MINOR(vcx_major));

	cdev_init(&dec_dev->cdev, dec_dev->hantro_ops->fops);
	dec_dev->cdev.owner = THIS_MODULE;

	ret = cdev_add(&dec_dev->cdev, vcx_major, 1);
	if (ret) {
		vdec_klog(LOGLVL_ERROR, "Failed to add cdev, %d\n", ret);
		goto err1;
	}

	/* register /dev/xring_vdec */
	dec_dev->vdec_dev = device_create(dec_dev->cls, NULL, dec_dev->major, dec_dev, dec_dev_n);
	if (IS_ERR(dec_dev->vdec_dev)) {
		vdec_klog(LOGLVL_ERROR, "device_create fail on %s\n", dec_dev_n);
		ret = -EFAULT;
		goto err2;
	}

	return 0;
err2:
	cdev_del(&dec_dev->cdev);
	unregister_chrdev_region(dec_dev->major, 1);
err1:
	class_destroy(dec_dev->cls);
	return ret;
}

static void dec_chrdev_unregister(struct xring_vdec_dev *dec_dev)
{
	device_destroy(dec_dev->cls, dec_dev->major);
	cdev_del(&dec_dev->cdev);
	unregister_chrdev_region(dec_dev->major, 1);
	if (dec_dev->cls) {
		class_destroy(dec_dev->cls);
		dec_dev->cls = NULL;
	}
}

#ifdef CONFIG_XRING_VIDEO_VPU_O3
static struct platform_device *find_vpu_drm_device(void)
{
	struct device_node *np;
	struct platform_device *pdev = NULL;

	/* find vpu-drm device node */
	np = of_find_compatible_node(NULL, NULL, "xring,vpu-drm");
	if (!np) {
		vdec_klog(LOGLVL_ERROR, "No node with compatible 'xring,vpu-drm'\n");
		return NULL;
	}
	/* find vpu-drm platform device by device node */
	pdev = of_find_device_by_node(np);
	of_node_put(np);

	if (pdev)
		vdec_klog(LOGLVL_FLOW, "Found platform_device: %s\n", dev_name(&pdev->dev));

	return pdev;
}
#endif

/**
 * @brief called after platform-device and platform-driver matched
 */
static int xring_vdec_probe(struct platform_device *pdev)
{
	struct xring_vdec_dev *dec_dev = NULL;
	struct device *dev = NULL;
	struct SubsysMgr *subsys_mgr = NULL;
#ifdef CONFIG_XRING_VIDEO_VPU_O3
	struct platform_device *pdev_drm = NULL;
#endif
	int ret = 0;
	int i, j;

	vdec_klog(LOGLVL_FLOW, "xring vdec probe called\n");

	dev = &pdev->dev;
	dec_dev = devm_kzalloc(dev, sizeof(*dec_dev), GFP_KERNEL);
	if (!dec_dev)
		return -ENOMEM;

	dec_dev->hantro_ops = &xring_hantrodec_ops;

	platform_set_drvdata(pdev, dec_dev);
	dec_dev->dev = &pdev->dev;
	/* xring dbgfs feature */
	dec_dev->dbgfs_ops = &xring_vdec_dbgfs_ops;
#ifdef CONFIG_XRING_DEC_PM_ENABLE
	/* xring power manager ops */
	dec_dev->pm_ops = &xring_vdec_helper_pm_ops;
#elif defined(CONFIG_XRING_VPU_FORCE_POWER_ENABLE)
	/* xring force power feature */
	dec_dev->force_power_ops = &xring_vdec_force_power_ops;
#endif
#ifdef CONFIG_XRING_DEC_CM_RUNTIME
	/* xring clk manager ops */
	dec_dev->clk_ops = &xring_vdec_clk_ops;
#endif
#ifdef CONFIG_XRING_DEC_WFD_ENABLE
	dec_dev->wfd_ops = &xring_vdec_wfd_ops;
#endif
	/* xring mdr feature */
#ifdef CONFIG_XRING_DEC_MDR_ENABLE
	dec_dev->mdr_ops = &xring_vdec_mdr_ops;
#endif

	if (dec_dev->force_power_ops) {
		ret = dec_dev->force_power_ops->power_on(dev);
		if (ret) {
			vdec_klog(LOGLVL_ERROR, "power on failed !\n");
			goto err1;
		}
	}

	if (dec_dev->dbgfs_ops) {
		ret = dec_dev->dbgfs_ops->dbgfs_init(dec_dev);
		if (ret) {
			vdec_klog(LOGLVL_ERROR, "hantro_dec_dbgfs_init fail, ret=%d\n", ret);
			goto err2;
		}
	}
	if (dec_dev->mdr_ops) {
		ret = dec_dev->mdr_ops->mdr_init(&pdev->dev);
		if (ret) {
			vdec_klog(LOGLVL_ERROR, "Failed to register mdr exception of vdec, %d\n", ret);
			goto err3;
		}
	}

	if (dec_dev->pm_ops) {
		if (dec_dev->pm_ops->pm_init) {
			dec_dev->pm = dec_dev->pm_ops->pm_init(pdev);
			if (IS_ERR_OR_NULL(dec_dev->pm)) {
				vdec_klog(LOGLVL_ERROR, "Failed to init power manager: %p!\n",
						dec_dev->pm);
				goto err4;
			}
		}
		/* vdec power up when probe start */
		if (dec_dev->pm_ops->pm_probe_get) {
			if (dec_dev->pm_ops->pm_probe_get(dec_dev->pm)) {
				vdec_klog(LOGLVL_ERROR, "Failed to probe power on!\n");
				goto err5;
			}
		}
	}

	if (dec_dev->clk_ops) {
		dec_dev->cm = dec_dev->clk_ops->clk_mgr_init((void *)dec_dev->pm->clk_info->clk);
		if (IS_ERR_OR_NULL(dec_dev->cm)) {
			vdec_klog(LOGLVL_ERROR, "Failed to init clock manager: %p!\n",
					dec_dev->cm);
			goto err5;
		}
	}

	if (dec_dev->wfd_ops) {
		dec_dev->wm = dec_dev->wfd_ops->wfd_init();
		if (IS_ERR_OR_NULL(dec_dev->wm)) {
			vdec_klog(LOGLVL_ERROR, "Failed to init wfd manager: %p!\n",
					dec_dev->wm);
			goto err6;
		}
	}

#ifndef CONFIG_XRING_BYPASS_SMMU
	ret = xring_memmap_set_device(&pdev->dev, XRING_VPU_DEC);

	if (ret < 0) {
		vdec_klog(LOGLVL_ERROR, "vdec mem init failed!");
		goto err7;
	}
#ifdef CONFIG_XRING_VIDEO_VPU_O3
	pdev_drm = find_vpu_drm_device();
	ret = xring_memmap_set_device(&pdev_drm->dev, XRING_VPU_DEC_DRM);

	if (ret < 0) {
		vdec_klog(LOGLVL_ERROR, "vdec_drm mem init failed!");
		goto err7;
	}
#endif
#endif

	/* hantro probe exec */
	if (dec_dev->hantro_ops) {
#if KERNEL_VERSION(4, 18, 0) <= LINUX_VERSION_CODE
		of_dma_configure(dev, pdev->dev.of_node, true);
#ifdef CONFIG_XRING_VIDEO_VPU_O3
		of_dma_configure(&pdev_drm->dev, pdev_drm->dev.of_node, true);
#endif
#else
		of_dma_configure(dev, pdev->dev.of_node);
#ifdef CONFIG_XRING_VIDEO_VPU_O3
		of_dma_configure(&pdev_drm->dev, pdev_drm->dev.of_node);
#endif
#endif
		if (dma_set_mask_and_coherent(dev, DMA_BIT_MASK(64)))
			vdec_klog(LOGLVL_ERROR, "64bit xring_vdec dma dev: No suitable DMA available\n");
#ifdef CONFIG_XRING_VIDEO_VPU_O3
		if (dma_set_mask_and_coherent(&pdev_drm->dev, DMA_BIT_MASK(64)))
			vdec_klog(LOGLVL_ERROR, "64bit xring_vdec dma dev: No suitable DMA available\n");
#endif
		ret = dec_dev->hantro_ops->init((void **)(&subsys_mgr), dec_dev->dev);
		if (ret < 0) {
			vdec_klog(LOGLVL_ERROR, "hantro init fail.\n");
			goto err7;
		}

		/* make sure vcmd_mgr data can be obtained by pm.suspend or pm.resume */
		dec_dev->priv_data = (void *)subsys_mgr;
	}

	if (dec_dev->pm_ops) {
		dec_dev->pm->core_info.cores = subsys_mgr->cores;
		for (i = 0; i < subsys_mgr->cores; i++) {
			for (j = 0; j < HW_CORE_MAX; j++)
				dec_dev->pm->core_info.hwregs[i][j] = (u8 *)subsys_mgr->hantrodec_data[i].hwregs[j];
		}
		vdec_pdev = pdev; // pm dfx

		/* Stores virtual address of axife for use in qos configuration */
		dec_dev->pm->qos.axi_vaddr = (void __iomem *)subsys_mgr->hantrodec_data[0].hwregs[HW_AXIFE];
		xring_vdec_qos_cfg(&dec_dev->pm->qos);

		/* vdec power down when probe end */
		if (dec_dev->pm_ops->pm_probe_put)
			dec_dev->pm_ops->pm_probe_put(dec_dev->pm);
	}

	ret = dec_chrdev_register(dec_dev);
	if (ret < 0)
		return ret;

	vdec_klog(LOGLVL_CONFIG, "probe ok. vsi_kloglvl=%#x\n", vsi_kloglvl);
	return 0;

err7:
	if (dec_dev->wfd_ops)
		dec_dev->wfd_ops->wfd_deinit(dec_dev->wm);
err6:
	if (dec_dev->clk_ops)
		dec_dev->clk_ops->clk_mgr_deinit(dec_dev->cm);

	if (dec_dev->pm_ops && dec_dev->pm_ops->pm_probe_put)
		dec_dev->pm_ops->pm_probe_put(dec_dev->pm);
err5:
	if (dec_dev->pm_ops && dec_dev->pm_ops->pm_deinit)
		dec_dev->pm_ops->pm_deinit(dec_dev->pm);
err4:
	if (dec_dev->mdr_ops) {
		if (dec_dev->mdr_ops->mdr_deinit(&pdev->dev))
			vdec_klog(LOGLVL_ERROR, "Failed to unregister mdr exception of vdec, %d\n", ret);
	}
err3:
	dec_dev->dbgfs_ops->dbgfs_deinit(dec_dev);
err2:
	if (dec_dev->force_power_ops)
		dec_dev->force_power_ops->power_off(dev);
err1:
	dec_chrdev_unregister(dec_dev);
	devm_kfree(dev, dec_dev);
	return ret;
}

#if (KERNEL_VERSION(6, 11, 0) > LINUX_VERSION_CODE)
static int xring_vdec_remove(struct platform_device *pdev)
#else
static void xring_vdec_remove(struct platform_device *pdev)
#endif
{
	struct xring_vdec_dev *dec_dev;
	struct device *dev = &pdev->dev;
	int ret = 0;

	vdec_klog(LOGLVL_FLOW, "removed driver!\n");

	dec_dev = platform_get_drvdata(pdev);
	if (!dec_dev) {
		vdec_klog(LOGLVL_ERROR, "dec_dev is NULL!\n");
		ret = -EINVAL;
		goto err;
	}

	dec_chrdev_unregister(dec_dev);

	if (dec_dev && dec_dev->pm_ops && dec_dev->pm->runtime.enable)
		dec_dev->pm_ops->pm_runtime_deinit(pdev);

	if (dec_dev->hantro_ops) {
		dec_dev->hantro_ops->cleanup(dec_dev->priv_data);
		dec_dev->priv_data = NULL;
	}

	if (dec_dev->wfd_ops) {
		ret = dec_dev->wfd_ops->wfd_deinit(dec_dev->wm);
		if (ret)
			vdec_klog(LOGLVL_ERROR, "Failed to deinit wfd manager: %p!\n", dec_dev->wm);
	}

	if (dec_dev->clk_ops) {
		ret = dec_dev->clk_ops->clk_mgr_deinit(dec_dev->cm);
		if (ret)
			vdec_klog(LOGLVL_ERROR, "Failed to deinit clock manager: %p!\n", dec_dev->cm);
	}
	if (dec_dev->mdr_ops) {
		ret = dec_dev->mdr_ops->mdr_deinit(&pdev->dev);
		if (ret)
			vdec_klog(LOGLVL_ERROR, "Failed to unregister mdr exception of vdec, %d\n", ret);
	}

	if (dec_dev->dbgfs_ops)
		dec_dev->dbgfs_ops->dbgfs_deinit(dec_dev);

	if (dec_dev->force_power_ops) {
		ret = dec_dev->force_power_ops->power_off(dev);
		if (ret)
			vdec_klog(LOGLVL_ERROR, "vdec force power off fail.\n");
	}
	if (dec_dev->pm_ops) {
		if (dec_dev->pm_ops->pm_deinit) {
			dec_dev->pm_ops->pm_deinit(dec_dev->pm);
			dec_dev->pm = NULL;
		}
	}

err:
	if (!ret)
		vdec_klog(LOGLVL_FLOW, "remove ok.\n");

#if (KERNEL_VERSION(6, 11, 0) > LINUX_VERSION_CODE)
	return ret;
#endif
}

static struct platform_driver xring_vdec_driver = {
	.probe = xring_vdec_probe,
	.remove = xring_vdec_remove,
	.driver = {
		.name = DRIVER_NAME,
		.of_match_table = of_match_ptr(of_xring_vdec_match),
#ifdef CONFIG_XRING_DEC_PM_ENABLE
		.pm = &xring_vdec_dev_pm_ops,
#endif
	},
};

/**
 * @brief register platform device and driver
 */
static int __init xring_vdec_platform_init(void)
{
	int ret = 0;

	ret = platform_driver_register(&xring_vdec_driver);
	if (ret)
		vdec_klog(LOGLVL_ERROR, "platform driver register failed!\n");
	vdec_klog(LOGLVL_FLOW, "Create platform device success\n");
	return ret;
}

/**
 * @brief xring vdec driver exit
 */
static void __exit xring_vdec_platform_exit(void)
{
	struct device *dev;
	struct platform_device *pdev = NULL;
	struct xring_vdec_dev *dec_dev = NULL;

	vdec_klog(LOGLVL_FLOW, "xring vdec exit enter.\n");
	platform_driver_unregister(&xring_vdec_driver);
	vdec_klog(LOGLVL_FLOW, "Unregister platform device-driver.\n");
}

module_init(xring_vdec_platform_init);
module_exit(xring_vdec_platform_exit);

/* module description */
MODULE_LICENSE("GPL v2");
#if IS_ENABLED(CONFIG_XRING_VPU_WFD)
MODULE_SOFTDEP("pre: xring-ade");
#endif
MODULE_AUTHOR("XRING VPU");
MODULE_DESCRIPTION("driver module for Hantro video decoder VCD");
