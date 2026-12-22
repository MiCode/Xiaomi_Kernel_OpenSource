// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/version.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/resource.h>
#include <linux/pm_runtime.h>
#include <linux/fs.h>
#include <linux/cdev.h>
/* for dma_alloc_coherent to allocate mmu &
 * vcmd linear buffers for non-pcie env
 */
#if KERNEL_VERSION(5, 10, 0) > LINUX_VERSION_CODE
#include <linux/dma-contiguous.h>
#else
#include <linux/dma-map-ops.h>
#endif
#include <linux/mod_devicetable.h>
#include <linux/dma-buf.h>

#include <dt-bindings/xring/platform-specific/vpu/venc/vcx_driver.h>
#include "common/vcx_vcmd_priv.h"
#include "common/vcx_vcmd_cfg.h"
#include "xring/xring_venc_dev.h"
#include "xring/xring_venc_dbgfs.h"
#include "plat/include/xring_venc_platform_wrapper.h"
#include "xring/xring_venc_mdr.h"
#include "xring/xring_venc_wfd.h"
#include "xring_vpu_ftrace.h"
#include "xring/xring_venc_noc.h"
#include "xring_memmap.h"

/****************************************************************
 * Xring global variables declarations for module params
 ***************************************************************/
int vsi_kloglvl = XRING_LOGLVL_WARNING;
ulong vsi_klogMask = VENC_LOGMASK_DEFAULT;
ulong xring_ftraceMask = XRING_VENC_FTRACEMASK_DEFAULT;
int vsi_dumplvl = DUMP_REGISTER_LEVEL_BRIEF_ONERROR;
char *enc_dev_n = "xring_venc";
struct platform_device *venc_pdev;

/****************************************************************
 * Vcx global variables declarations for module params
 ***************************************************************/
unsigned long ddr_offset;
u32 arbiter_weight = 0x1d;
u32 arbiter_urgent;
u32 arbiter_timewindow = 0x1d;
u32 arbiter_bw_overflow;
unsigned long sw_timeout_time = SW_TIMEOUT_TIME_FOR_ARBITER;
u32 use_timer_polling_isr;
u32 one_job_wait_time = ONE_JOB_WAIT_TIME;

module_param(vsi_kloglvl, int, 0644);
module_param(vsi_klogMask, ulong, 0644);
module_param(vsi_dumplvl, int, 0644);
module_param(xring_ftraceMask, ulong, 0644);

/******************************************************************
 * platform device and driver related declarations
 ******************************************************************/
#define DRIVER_NAME		"xring_venc"
#define XRING_VPU_ENC    (1 << 0)
#define venc_klog(lvl, fmt, ...) xring_venc_klog(convert_log_level(lvl), fmt, ##__VA_ARGS__)

#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
#define VCE_ASIC_ID                0
#define VCE_SYNTHESIS_CONFIG_1     80
#define VCE_SYNTHESIS_CONFIG_2     214
#define VCE_SYNTHESIS_CONFIG_3     226
#define VCE_SYNTHESIS_CONFIG_4     287
#define VCE_SYNTHESIS_CONFIG_5     430
#define VCE_SYNTHESIS_CONFIG_AIX   319
#define VCE_BUILD_ID               509
#define AXIFE_CONFIG               0
#endif

/* struct used for matching a device */
static const struct of_device_id of_xring_venc_match[] = {
	{
		.compatible = "xring,vpu-enc", // used for matching device and driver
	},
	{ /* sentinel */ }
};

MODULE_DEVICE_TABLE(of, of_xring_venc_match);

static int drv_init(struct xring_venc_dev *enc_dev)
{
	enc_dev->vcmd_ops = &xring_venc_vcmd_ops;
	return 0;
}

static int enc_chrdev_register(struct xring_venc_dev *enc_dev)
{
	dev_t vcx_major;
	int ret;

	enc_dev->cls = class_create("xring_venc_cls");
	if (IS_ERR(enc_dev->cls)) {
		venc_klog(LOGLVL_ERROR, "Unable to create class, err = %d\n", (int)PTR_ERR(enc_dev->cls));
		return -EFAULT;
	}

	/* dynamic allocate device number */
	ret = alloc_chrdev_region(&vcx_major, 0, 1, enc_dev_n);
	if (ret < 0) {
		venc_klog(LOGLVL_ERROR, "%s: unable to get major\n", __func__);
		goto err1;
	}

	enc_dev->major = vcx_major;
	venc_klog(LOGLVL_FLOW, "device major is %d minor is %d\n",
			MAJOR(vcx_major), MINOR(vcx_major));

	cdev_init(&enc_dev->cdev, enc_dev->vcmd_ops->fops);
	enc_dev->cdev.owner = THIS_MODULE;

	ret = cdev_add(&enc_dev->cdev, vcx_major, 1);
	if (ret) {
		venc_klog(LOGLVL_ERROR, "Failed to add cdev, %d\n", ret);
		goto err1;
	}

	/* register /dev/xring_venc */
	enc_dev->venc_dev = device_create(enc_dev->cls, NULL, enc_dev->major, enc_dev, enc_dev_n);
	if (IS_ERR(enc_dev->venc_dev)) {
		venc_klog(LOGLVL_ERROR, "device_create fail on %s", enc_dev_n);
		ret = -EFAULT;
		goto err2;
	}
	return 0;

err2:
	cdev_del(&enc_dev->cdev);
	unregister_chrdev_region(enc_dev->major, 1);
err1:
	class_destroy(enc_dev->cls);
	return ret;
}

static void enc_chrdev_unregister(struct xring_venc_dev *enc_dev)
{
	device_destroy(enc_dev->cls, enc_dev->major);
	cdev_del(&enc_dev->cdev);
	unregister_chrdev_region(enc_dev->major, 1);
	if (enc_dev->cls) {
		class_destroy(enc_dev->cls);
		enc_dev->cls = NULL;
	}
}

void xring_hook_subsys_reset(struct xring_venc_dev *enc_dev, u32 modid, u8 report_mdr)
{
	int ret;

	vcmd_klog(LOGLVL_WARNING, "[enc] subsys reset: wdt_trigger_count %d, report_mdr %d!\n",
		enc_dev->wdt_trigger_count, report_mdr);

#ifdef CONFIG_XRING_PM_RESET_AXIFE
#ifdef CONFIG_XRING_ENC_MDR_ENABLE
	/*
	 * xring_o3 chip cannot automatically reset after an Axife flush;
	 * a power cycle is required to trigger a VPU subsystem reset.
	 */
	if (report_mdr)
		mdr_system_error(modid, 0, 0);
#endif

	if (enc_dev->pm_ops && enc_dev->pm_ops->pm_hw_reset) {
		ret = enc_dev->pm_ops->pm_hw_reset(enc_dev->dev);
		if (ret) {
			vcmd_klog(LOGLVL_ERROR, "Fail to reset venc, ret %d!\n", ret);
			return;
		}
	}
#else
	if (!report_mdr)
		return;

#ifdef CONFIG_XRING_ENC_MDR_ENABLE
	mdr_system_error(modid, 0, 0);
#endif

	if (enc_dev->pm_ops && enc_dev->pm_ops->pm_hw_reset) {
		ret = enc_dev->pm_ops->pm_hw_reset(enc_dev->dev);
		if (ret) {
			vcmd_klog(LOGLVL_ERROR, "Fail to reset venc, ret %d!\n", ret);
			return;
		}
	}
#endif
}

#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
void xring_venc_read_registers(vcmd_mgr_t *vcmd_mgr)
{
	void __iomem *base;
	struct hantrovcmd_dev *dev;
	u32 reg_off;

	dev = &vcmd_mgr->dev_ctx[0];
	// vce reg 0, 80, 214, 226, 287, 319, 430, 509, 510
	base = (void __iomem *)vcmd_mgr->core_array[0].hwregs[SUB_MOD_MAIN];
	reg_off = vcmd_mgr->core_array[0].reg_off[SUB_MOD_MAIN];
	vcmd_mgr->vcmd_reg_buf[VCE_ASIC_ID + reg_off / 4] = readl(base + VCE_ASIC_ID * 4);
	vcmd_mgr->vcmd_reg_buf[VCE_SYNTHESIS_CONFIG_1 + reg_off / 4] = readl(base + VCE_SYNTHESIS_CONFIG_1 * 4);
	vcmd_mgr->vcmd_reg_buf[VCE_SYNTHESIS_CONFIG_2 + reg_off / 4] = readl(base + VCE_SYNTHESIS_CONFIG_2 * 4);
	vcmd_mgr->vcmd_reg_buf[VCE_SYNTHESIS_CONFIG_3 + reg_off / 4] = readl(base + VCE_SYNTHESIS_CONFIG_3 * 4);
	vcmd_mgr->vcmd_reg_buf[VCE_SYNTHESIS_CONFIG_4 + reg_off / 4] = readl(base + VCE_SYNTHESIS_CONFIG_4 * 4);
	vcmd_mgr->vcmd_reg_buf[VCE_SYNTHESIS_CONFIG_AIX + reg_off / 4] = readl(base + VCE_SYNTHESIS_CONFIG_AIX * 4);
	vcmd_mgr->vcmd_reg_buf[VCE_SYNTHESIS_CONFIG_5 + reg_off / 4] = readl(base + VCE_SYNTHESIS_CONFIG_5 * 4);
	vcmd_mgr->vcmd_reg_buf[VCE_BUILD_ID + reg_off / 4] = readl(base + VCE_BUILD_ID * 4);
	dev->hw_build_id = vcmd_mgr->vcmd_reg_buf[VCE_BUILD_ID + reg_off / 4];
	vcmd_klog(LOGLVL_INFO, "venc asic_id %#x\n", vcmd_mgr->vcmd_reg_buf[VCE_ASIC_ID + reg_off / 4]);

	base = (void __iomem *)vcmd_mgr->core_array[0].hwregs[SUB_MOD_AXIFE0];
	reg_off = vcmd_mgr->core_array[0].reg_off[SUB_MOD_AXIFE0];
	vcmd_mgr->vcmd_reg_buf[AXIFE_CONFIG + reg_off / 4] = readl(base + AXIFE_CONFIG * 4); // axife reg0

	vcmd_klog(LOGLVL_INFO, "venc axife reg0 %#x\n", vcmd_mgr->vcmd_reg_buf[AXIFE_CONFIG + reg_off / 4]);
}
#endif

static int xring_venc_driver_init(
		struct xring_venc_dev *enc_dev, struct platform_device *pdev)
{
	dma_addr_t dma_handle = 0;
	int ret = 0;

	if (!enc_dev) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "enc_dev is NULL\n");
		return -EINVAL;
	}

	ret = xring_memmap_set_device(&pdev->dev, XRING_VPU_ENC);
	if (ret < 0) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed to set devices\n");
		return ret;
	}

	ret = xring_venc_parse_dts(pdev);
	if (ret) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "hantrovcmd: parse dts failed !\n");
		return ret;
	}

#if KERNEL_VERSION(4, 18, 0) <= LINUX_VERSION_CODE
	of_dma_configure(&pdev->dev, pdev->dev.of_node, true);
#else
	of_dma_configure(&pdev->dev, pdev->dev.of_node);
#endif
	if (dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(64)))
		venc_klog(LOGLVL_ERROR, "64bit xring_venc dma dev: No suitable DMA available\n");

	if (enc_dev->vcmd_ops) {
		ret = enc_dev->vcmd_ops->init(&enc_dev->priv_data, &pdev->dev);
		if (ret) {
			xring_venc_klog(XRING_LOGLVL_ERROR, "vcmd init fail\n");
			return ret;
		}
	}

	xring_venc_klog(XRING_LOGLVL_INFO, "xring venc driver module inserted\n");
	return ret;
}

static int xring_venc_probe(struct platform_device *pdev)
{
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = NULL;
	int ret = 0;

	venc_klog(LOGLVL_FLOW, "xring venc probe called\n");

	enc_dev = devm_kzalloc(&pdev->dev, sizeof(*enc_dev), GFP_KERNEL);
	if (!enc_dev)
		return -ENOMEM;

	enc_dev->dev = &pdev->dev;
	/* xring dbgfs feature */
	enc_dev->dbgfs_ops = &xring_venc_dbgfs_ops;
#ifdef CONFIG_XRING_ENC_PM_ENABLE
	/* xring power manager ops */
	enc_dev->pm_ops = &xring_venc_helper_pm_ops;
#elif defined(CONFIG_XRING_VPU_FORCE_POWER_ENABLE)
	/* xring force power feature */
	enc_dev->force_power_ops = &xring_venc_force_power_ops;
#endif
	/* xring mdr feature */
#ifdef CONFIG_XRING_ENC_MDR_ENABLE
	enc_dev->mdr_ops = &xring_venc_mdr_ops;
#endif
	/* xring clk manager ops */
#ifdef CONFIG_XRING_ENC_CM_RUNTIME
	enc_dev->clk_ops = &xring_venc_clk_ops;
#endif
	/* xring wfd manager ops */
#ifdef CONFIG_XRING_ENC_WFD_ENABLE
	enc_dev->wfd_ops = &xring_venc_wfd_ops;
#endif
	/* xring noc manager ops */
#ifdef CONFIG_XRING_ENC_NOC_ENABLE
	enc_dev->noc_ops = &xring_venc_noc_ops;
#endif
	/* vcmd ops */
	drv_init(enc_dev);

	/* xring modify */
	platform_set_drvdata(pdev, enc_dev);

	if (enc_dev->force_power_ops) {
		ret = enc_dev->force_power_ops->power_on(enc_dev->dev);
		if (ret) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "hantrovcmd: power on failed!\n");
			goto force_power_on_fail;
		}
	}

	if (enc_dev->dbgfs_ops) {
		ret = enc_dev->dbgfs_ops->dbgfs_init(enc_dev);
		if (ret) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "venc dbgfs init fail\n");
			goto dbgfs_init_fail;
		}
	}

	if (enc_dev->noc_ops) {
		ret = enc_dev->noc_ops->noc_init(enc_dev);
		if (ret) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR,
					"Failed to register noc bus of venc, %d\n", ret);
			goto noc_init_fail;
		}
	}

	if (enc_dev->mdr_ops) {
		ret = enc_dev->mdr_ops->mdr_init(&pdev->dev);
		if (ret) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR,
				"Failed to register mdr exception of venc, %d\n", ret);
			goto mdr_fail;
		}
	}

	if (enc_dev->pm_ops) {
		if (enc_dev->pm_ops->pm_init) {
			enc_dev->pm = enc_dev->pm_ops->pm_init(pdev);
			if (IS_ERR_OR_NULL(enc_dev->pm)) {
				xring_venc_init_klog(XRING_LOGLVL_ERROR, "Failed to init power manager: %p!\n",
						enc_dev->pm);
				goto pm_init_fail;
			}
		}
		/* venc power up when probe start */
		if (enc_dev->pm_ops->pm_probe_get) {
			if (enc_dev->pm_ops->pm_probe_get(enc_dev->pm)) {
				xring_venc_init_klog(XRING_LOGLVL_ERROR, "Failed to probe power on!\n");
				goto pm_power_on_fail;
			}
		}
	}
	if (enc_dev->clk_ops) {
		enc_dev->cm = enc_dev->clk_ops->clk_mgr_init(enc_dev->pm->clk_info->clk);
		if (IS_ERR_OR_NULL(enc_dev->cm)) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "Failed to init clk manager: %p!\n",
					enc_dev->cm);
			goto clk_mgr_init_fail;
		}
	}

	if (enc_dev->wfd_ops) {
		enc_dev->wm = enc_dev->wfd_ops->wfd_init();
		if (IS_ERR_OR_NULL(enc_dev->wm)) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "Failed to init wfd manager: %p!\n",
					enc_dev->wm);
			goto wfd_mgr_init_fail;
		}
	}

	ret = xring_venc_driver_init(enc_dev, pdev);
	if (ret) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "xring_venc_pdev_init failed!\n");
		goto venc_init_fail;
	}

	if (enc_dev->pm_ops) {
		/* Stores virtual address of axife for use in qos configuration */
		vcmd_mgr = (vcmd_mgr_t *)enc_dev->priv_data;
		enc_dev->pm->qos.axi_vaddr = (void __iomem *)vcmd_mgr->core_array[0].hwregs[SUB_MOD_AXIFE0];

		ret = xring_venc_qos_dts_parse(&enc_dev->pm->qos);
		if (ret) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "venc_qos_dts_parse failed!\n");
			goto ven_qos_dts_parse_fail;
		}

		xring_venc_qos_cfg(&enc_dev->pm->qos);
		venc_pdev = pdev; // pm dfx use

		/* venc power down when probe end */
		if (enc_dev->pm_ops->pm_probe_put)
			enc_dev->pm_ops->pm_probe_put(enc_dev->pm);
	}

	ret = enc_chrdev_register(enc_dev);
	if (ret < 0)
		return ret;

	return 0;

ven_qos_dts_parse_fail:
	if (enc_dev->vcmd_ops)
		enc_dev->vcmd_ops->cleanup(enc_dev->priv_data);
venc_init_fail:
	if (enc_dev->wfd_ops)
		enc_dev->wfd_ops->wfd_deinit(enc_dev->wm);
wfd_mgr_init_fail:
	if (enc_dev->clk_ops)
		enc_dev->clk_ops->clk_mgr_deinit(enc_dev->cm);
clk_mgr_init_fail:
	if (enc_dev->pm_ops && enc_dev->pm_ops->pm_probe_put)
		enc_dev->pm_ops->pm_probe_put(enc_dev->pm);
pm_power_on_fail:
	if (enc_dev->pm_ops && enc_dev->pm_ops->pm_deinit)
		enc_dev->pm_ops->pm_deinit(enc_dev->pm);
pm_init_fail:
	if (enc_dev->mdr_ops) {
		if (enc_dev->mdr_ops->mdr_deinit(&pdev->dev))
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "xring venc mdr deinit failed!\n");
	}
mdr_fail:
	if (enc_dev->noc_ops)
		enc_dev->noc_ops->noc_deinit(enc_dev);
noc_init_fail:
	if (enc_dev->dbgfs_ops)
		enc_dev->dbgfs_ops->dbgfs_deinit(enc_dev);
dbgfs_init_fail:
	if (enc_dev->force_power_ops) {
		if (enc_dev->force_power_ops->power_off(enc_dev->dev))
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "force power off fail.");
	}
force_power_on_fail:
	enc_chrdev_unregister(enc_dev);
	devm_kfree(&pdev->dev, enc_dev);
	return ret;
}

#if (KERNEL_VERSION(6, 11, 0) > LINUX_VERSION_CODE)
static int xring_venc_remove(struct platform_device *pdev)
#else
static void xring_venc_remove(struct platform_device *pdev)
#endif
{
	struct xring_venc_dev *enc_dev;
	struct device *dev;
	int ret = 0;

	venc_klog(LOGLVL_INFO, "%s: removed driver!\n", __func__);

	dev = &pdev->dev;
	enc_dev = platform_get_drvdata(pdev);
	if (!enc_dev) {
		venc_klog(LOGLVL_ERROR, "enc_dev is NULL\n");
		ret = -EINVAL;
		goto err;
	}

	enc_chrdev_unregister(enc_dev);

	if (enc_dev->pm_ops && enc_dev->pm->runtime.enable)
		enc_dev->pm_ops->pm_runtime_deinit(pdev);

	if (enc_dev->vcmd_ops) {
		ret = enc_dev->vcmd_ops->cleanup(enc_dev->priv_data);
		if (ret)
			venc_klog(LOGLVL_ERROR, "Failed to cleanup vcmd, %d\n", ret);

		/* vcmd manager has been freed */
		enc_dev->priv_data = NULL;
		enc_dev->vcmd_ops = NULL;
	}

	if (enc_dev->mdr_ops) {
		ret = enc_dev->mdr_ops->mdr_deinit(&pdev->dev);
		if (ret)
			venc_klog(LOGLVL_ERROR, "xring venc mdr deinit failed!\n");
		enc_dev->mdr_ops = NULL;
	}

	if (enc_dev->dbgfs_ops) {
		enc_dev->dbgfs_ops->dbgfs_deinit(enc_dev);
		enc_dev->dbgfs_ops = NULL;
	}

	if (enc_dev->force_power_ops) {
		ret = enc_dev->force_power_ops->power_off(dev);
		if (ret)
			venc_klog(LOGLVL_ERROR, "force power off fail.");
		enc_dev->force_power_ops = NULL;
	}

	if (enc_dev->pm_ops) {
		xring_venc_qos_remove(&enc_dev->pm->qos);
		if (enc_dev->pm_ops->pm_deinit) {
			enc_dev->pm_ops->pm_deinit(enc_dev->pm);
			enc_dev->pm = NULL;
		}
		enc_dev->pm_ops = NULL;
	}

	if (enc_dev->clk_ops) {
		enc_dev->clk_ops->clk_mgr_deinit(enc_dev->cm);
		enc_dev->clk_ops = NULL;
	}

	if (enc_dev->wfd_ops) {
		ret = enc_dev->wfd_ops->wfd_deinit(enc_dev->wm);
		if (ret)
			venc_klog(LOGLVL_ERROR, "wfd deinit failed!\n");
		enc_dev->wfd_ops = NULL;
	}

	if (enc_dev->noc_ops) {
		enc_dev->noc_ops->noc_deinit(enc_dev);
		enc_dev->noc_ops = NULL;
	}

err:
	if (!ret)
		venc_klog(LOGLVL_FLOW, "remove ok.\n");

#if (KERNEL_VERSION(6, 11, 0) > LINUX_VERSION_CODE)
	return ret;
#endif
}

static struct platform_driver xring_venc_driver = {
	.probe = xring_venc_probe,
	.remove = xring_venc_remove,
	.driver = {
		.name = DRIVER_NAME,
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(of_xring_venc_match),
#ifdef CONFIG_XRING_ENC_PM_ENABLE
		.pm = &xring_venc_dev_pm_ops,
#endif
	},
};

static int __init xring_venc_init(void)
{
	return platform_driver_register(&xring_venc_driver);
}

static void __exit xring_venc_cleanup(void)
{
	platform_driver_unregister(&xring_venc_driver);
}

module_init(xring_venc_init);
module_exit(xring_venc_cleanup);

/* module description */
MODULE_LICENSE("GPL v2");
#if IS_ENABLED(CONFIG_XRING_VPU_WFD)
MODULE_SOFTDEP("pre: xring-ade");
#endif
MODULE_AUTHOR("XRING VPU");
MODULE_DESCRIPTION("XRING VCX driver");
