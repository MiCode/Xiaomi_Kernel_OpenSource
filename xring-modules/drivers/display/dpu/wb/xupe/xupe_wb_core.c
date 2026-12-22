// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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

#include <linux/platform_device.h>
#include <linux/version.h>
#include <linux/ktime.h>
#include <linux/pm_runtime.h>
#include <linux/pm_domain.h>
#include <linux/dma-buf.h>
#include <linux/dma-mapping.h>
#include "display/xring_wb.h"
#include "dpu_dts_desc.h"
#include "wb_core.h"
#include "wb_log.h"
#include "xupe_wb_core.h"
#include "common/xupe_present.h"
#include "xupe_hw_ops.h"

#ifndef XUPE_WB_DEV_DRV_NAME
#define XUPE_WB_DEV_DRV_NAME "xring_xupe_wb"
#endif

#ifndef DEV_NAME_XUPE_OFFLINE
#define DEV_NAME_XUPE_OFFLINE "xupe_wb"
#endif

/* XUPE backend data structure */
struct xupe_backend_data {
	struct platform_device *pdev;
	struct xupe_data *xupe_priv; /* Hardware specific data */
	struct wb_device wb_dev; /* Writeback device */
};

/* Global XUPE backend instance */
static struct xupe_backend_data g_xupe_backend;

static int32_t xupe_set_perf_level(void *backend_data, int perf_level)
{
	WB_DEBUG("XUPE set clock rate to %d", perf_level);
	/* TODO: Implement XUPE specific clock rate setting */
	return 0;
}

static int32_t xupe_present_ops(void *backend_data, void *frame)
{
	// struct xupe_backend_data *xupe_data = backend_data;
	struct frame_info *frame_info = frame;
	struct xupe_backend_data *xupe_backend_data = backend_data;
	struct xupe_data *priv = xupe_backend_data->xupe_priv;
	int ret;

	wb_check_and_return(!frame_info, -EINVAL, "frame_info is null");

	/* Validate frame parameters */
	if ((frame_info->stripe_count <= 0) || (frame_info->stripe_count > WB_STRIPE_NUM_MAX)) {
		WB_ERROR("invalid stripe_count: %d (max allowed: %d)",
			frame_info->stripe_count, WB_STRIPE_NUM_MAX);
		return -EINVAL;
	}

	WB_DEBUG("XUPE present processing");
	/* TODO: Implement XUPE specific presentation logic */
	ret = xupe_present(priv, frame_info);
	if (ret < 0)
		WB_ERROR("xupe_present failed: %d\n", ret);

	return ret;
}

/* XUPE backend operations */
static struct wb_backend_ops xupe_backend_ops = {
	.set_perf_level = xupe_set_perf_level,
	.present = xupe_present_ops,
};

static int xupe_parse_hw_blk(struct device_node *np, struct xupe_data *priv, const char *block_name, int index)
{
	int ret;
	char offset_prop[32];
	char len_prop[32];

	priv->xupe_hw_blks[index].iomem_base = priv->mem_info.base;
	priv->xupe_hw_blks[index].base_addr = priv->mem_info.addr;
	priv->xupe_hw_blks[index].blk_id = index;
	WB_INFO("iomem_base is %p", priv->xupe_hw_blks[index].iomem_base);
	WB_INFO("base_addr is 0x%08x", priv->xupe_hw_blks[index].base_addr);

	snprintf(offset_prop, sizeof(offset_prop), "%s-offset", block_name);
	snprintf(len_prop, sizeof(len_prop), "%s-len", block_name);

	ret = of_property_read_u32(np, offset_prop, &priv->xupe_hw_blks[index].blk_offset);
	if (ret) {
		WB_ERROR("XUPE parse %s fail\n", offset_prop);
		return ret;
	}
	WB_INFO("%s is 0x%08x", offset_prop, priv->xupe_hw_blks[index].blk_offset);

	ret = of_property_read_u32(np, len_prop, &priv->xupe_hw_blks[index].blk_len);
	if (ret) {
		WB_ERROR("XUPE parse %s fail\n", len_prop);
		return ret;
	}
	WB_INFO("%s is 0x%08x", len_prop, priv->xupe_hw_blks[index].blk_len);

	return 0;
}

static int wb_parse_xupe_res(struct platform_device *pdev, struct xupe_data *priv)
{
	int ret;
	int err_cnt = 0;
	struct device_node *np = pdev->dev.of_node;
	const char *block_names[HW_BLK_MAX] = {
		[HW_BLK_SCENE_CTL] = "scene-ctl",
		[HW_BLK_CTL_TOP]   = "ctl-top",
		[HW_BLK_VEU_TOP]   = "veu-top",
		[HW_BLK_MIXER]     = "mixer",
		[HW_BLK_WDMA]      = "wdma",
		[HW_BLK_RDMA]      = "rdma",
		[HW_BLK_RDMA_TOP]    = "rdma-top",
		[HW_BLK_CMDLIST_TOP] = "cmdlist-top"
	};

	for (enum xupe_hw_blk_index i = 0; i < HW_BLK_MAX; i++) {
		ret = xupe_parse_hw_blk(np, priv, block_names[i], i);
		if (ret)
			err_cnt++;
	}

	/* Initialize hw_blk_count */
	priv->hw_blk_count = HW_BLK_MAX;

	if (err_cnt > 0)
		return -ENODEV;

	WB_DEBUG("xupe offset len parse success\n");
	return 0;
}

static void init_xupe_backend(struct xupe_backend_data *backend, struct platform_device *pdev, struct xupe_data *priv)
{
	/* Initialize XUPE backend data */
	backend->pdev = pdev;
	backend->xupe_priv = priv; /* Will be populated with hardware data */

	/* Initialize wb_device */
	backend->wb_dev.backend_type = WB_BACKEND_XUPE;
	backend->wb_dev.backend_ops = &xupe_backend_ops;
	backend->wb_dev.backend_data = backend;
	backend->wb_dev.pdev = pdev;
	backend->wb_dev.pm_dev = &pdev->dev;
	backend->wb_dev.name = DEV_NAME_XUPE_OFFLINE;
}

static int xupe_dev_parse_dts(struct platform_device *pdev)
{
	struct xupe_data *priv = platform_get_drvdata(pdev);
	int ret;

	WB_INFO("Device tree parsing started");

	/* Parse IRQ information */
	ret = wb_parse_irq_from_dt(pdev, "comb3_irq", &priv->irq_info);
	if (ret) {
		WB_ERROR("Failed to parse IRQ: %d", ret);
		return ret;
	}

	/* Parse memory information */
	ret = wb_iomem_remap(pdev, "xupe_base", &priv->mem_info);
	if (ret) {
		WB_ERROR("Failed to parse memory: %d", ret);
		return ret;
	}

	/* Parse xupe offset/len */
	ret = wb_parse_xupe_res(pdev, priv);
	if (ret) {
		WB_ERROR("Failed to parse common blk: %d", ret);
		return ret;
	}

	/* Parse clock information */
	ret = wb_parse_clocks_from_dt(pdev, &priv->clk_mgr);
	if (ret)
		WB_WARN("Failed to parse clocks: %d", ret); // warn only, in case of not use clock explicitely, hw dvfs do it

	/* Parse regulator information */
	ret = wb_parse_regulator_from_dt(pdev, &priv->power_mgr);
	if (ret)
		WB_ERROR("Failed to parse regulators: %d", ret);

	WB_INFO("Device tree parsing completed successfully");
	return 0;
}

/**
 * xupe_pm_runtime_suspend - Runtime PM suspend callback
 * @dev: Device structure
 *
 * This function is called when the device is being suspended by Runtime PM.
 * It performs the following operations:
 * 1. Closes MMU (cancels mappings)
 * 2. Disables interrupts
 * 3. Enters low power mode (closes power domain)
 *
 * Returns: 0 on success, negative error code on failure
 */
static int xupe_pm_runtime_suspend(struct device *dev)
{
	struct xupe_data *priv = dev_get_drvdata(dev);

	WB_INFO("Runtime PM suspend started");
	if (!priv) {
		WB_ERROR("Private data is null");
		return -EINVAL;
	}

	/* Check if device is already powered off */
	if (!priv->is_power_on) {
		WB_DEBUG("Device is already powered off");
		return 0;
	}

	if (!priv->hw_ops) {
		WB_ERROR("Hardware ops not registered");
		return -EINVAL;
	}

	/* Deinitialize device */
	if (priv->hw_ops->deinit)
		priv->hw_ops->deinit(priv);

	/* Deinitialize IRQs */
	if (priv->hw_ops->irq_disable)
		priv->hw_ops->irq_disable(priv);

	/* Deinitialize SMMU */
	if (priv->hw_ops->smmu_deinit)
		priv->hw_ops->smmu_deinit(priv);

	/* Power off regulators */
	if (priv->hw_ops->power_off)
		priv->hw_ops->power_off(priv);

	/* Clear power flag */
	priv->is_power_on = false;

	WB_INFO("Runtime PM suspend completed");
	return 0;
}

/**
 * xupe_pm_runtime_resume - Runtime PM resume callback
 * @dev: Device structure
 *
 * This function is called when the device is being resumed by Runtime PM.
 * It performs the following operations:
 * 1. Initializes MMU (configures page tables, maps registers)
 * 2. Enables interrupts
 * 3. Restores hardware state (reloads firmware if needed)
 *
 * Returns: 0 on success, negative error code on failure
 */
static int xupe_pm_runtime_resume(struct device *dev)
{
	struct xupe_data *priv = dev_get_drvdata(dev);
	int ret = 0;

	WB_INFO("Runtime PM resume started");
	if (!priv) {
		WB_ERROR("Private data is null");
		return -EINVAL;
	}

	if (!priv->hw_ops) {
		WB_ERROR("Hardware ops not registered");
		return -EINVAL;
	}

	/* Enable power domain */
	if (priv->hw_ops->power_on) {
		ret = priv->hw_ops->power_on(priv);
		if (ret) {
			WB_ERROR("Failed to power on regulators: %d", ret);
			goto error_power_on;
		}
	}

	if (priv->hw_ops->smmu_init) {
		ret = priv->hw_ops->smmu_init(priv); /* SMMU init */
		if (ret) {
			WB_ERROR("Failed to init smmu: %d", ret);
			goto error_smmu_init;
		}
	}

	if (priv->hw_ops->irq_enable) {
		ret = priv->hw_ops->irq_enable(priv);
		if (ret) {
			WB_ERROR("Failed to initialize IRQs: %d", ret);
			goto error_irq_init;
		}
	}

	if (priv->hw_ops->init) {
		ret = priv->hw_ops->init(priv);
		if (ret) {
			WB_ERROR("Failed to initialize device: %d", ret);
			goto error_init;
		}
	}

	/* For now, just set the power flag */
	priv->is_power_on = true;

	/* TODO: Initialize cmdlist nodes */

	WB_INFO("Runtime PM resume completed");
	return 0;

error_init:
	if (priv->hw_ops->irq_disable)
		priv->hw_ops->irq_disable(priv);
error_irq_init:
	if (priv->hw_ops->smmu_deinit)
		priv->hw_ops->smmu_deinit(priv);
error_smmu_init:
	if (priv->hw_ops->power_off)
		priv->hw_ops->power_off(priv);
error_power_on:
	priv->is_power_on = false;
	return ret;
}

/**
 * xupe_pm_runtime_idle - Runtime PM idle callback
 * @dev: Device structure
 *
 * This function is called when the device is idle and can be suspended.
 *
 * Returns: 0 on success
 */
static int xupe_pm_runtime_idle(struct device *dev)
{
	WB_DEBUG("Runtime PM idle called");
	return 0;
}

/* Runtime PM operations */
static const struct dev_pm_ops xupe_pm_ops = {
	.runtime_suspend = xupe_pm_runtime_suspend,
	.runtime_resume = xupe_pm_runtime_resume,
	.runtime_idle = xupe_pm_runtime_idle,
};

static int xupe_wb_probe(struct platform_device *pdev)
{
	struct xupe_data *priv = NULL;
	int ret;

	WB_DEBUG("XUPE device probe");

	/* Step 1: Allocate basic resources */
	priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
	if (!priv) {
		WB_ERROR("Failed to allocate memory for XUPE private data");
		return -ENOMEM;
	}
	platform_set_drvdata(pdev, priv);
	priv->pdev = pdev;

	/* Initialize XUPE backend data */
	init_xupe_backend(&g_xupe_backend, pdev, priv);

	/* Initialize power management structures */
	priv->is_power_on = false;

	/* Serialize present/cmdlist frame lifecycle */
	mutex_init(&priv->present_lock);
	priv->cmdlist_frame_id = -1;

	/* Step 2: Platform-specific probe */
	ret = xupe_platform_probe(priv);
	if (ret) {
		WB_ERROR("Platform-specific probe failed");
		goto cleanup_mutex;
	}

	/* Step 3: Parse device tree */
	ret = xupe_dev_parse_dts(pdev);
	if (ret) {
		WB_ERROR("parse dts fail");
		goto cleanup_platform;
	}

	/* Step 4: Register interrupt */
	if (priv->hw_ops && priv->hw_ops->irq_handler)
		priv->irq_info.isr_fnc = priv->hw_ops->irq_handler;
	ret = wb_init_isr(pdev, &priv->irq_info);
	if (ret) {
		WB_ERROR("init isr fail");
		goto cleanup_platform;
	}

	/* Step 4: Enable Runtime PM framework */
	pm_runtime_set_active(&pdev->dev);
	pm_runtime_enable(&pdev->dev);
	priv->pm_dev = &pdev->dev;

	/* Step 5: Set DMA mask */
	ret = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(64));
	if (ret) {
		WB_ERROR("dma set mask and coherent failed %d!", ret);
		goto cleanup_pm;
	}

	/* Step 6: Create character device */
	ret = wb_device_create(&g_xupe_backend.wb_dev);
	if (ret) {
		WB_ERROR("Failed to create wb device: %d", ret);
		goto cleanup_pm;
	}

	/* Mark device as initialized */
	priv->device_initialized = true;

	WB_INFO("XUPE backend registered successfully");
	return 0;

cleanup_pm:
	pm_runtime_disable(&pdev->dev);
	wb_free_isr(&priv->irq_info);
cleanup_platform:
	xupe_platform_remove(priv);
cleanup_mutex:
	mutex_destroy(&priv->present_lock);
	return ret;
}

static void xupe_wb_remove(struct platform_device *pdev)
{
	WB_DEBUG("XUPE device remove");

	struct xupe_data *priv = platform_get_drvdata(pdev);

	wb_check_and_no_retval(!priv, "get xupe private data failed!");

	if (!priv->device_initialized)
		return;

	/* Disable Runtime PM */
	pm_runtime_disable(&pdev->dev); // TODO: check if pm_runtime_set_suspended should be called ?

	/* Ensure device is in low power state */
	if (priv->is_power_on) {
		pm_runtime_put_sync(&pdev->dev); // TODO: use power_off instead? how to make sure this can power off device ?
		priv->is_power_on = false;
	}

	/* Destroy wb device */
	wb_device_destroy(&g_xupe_backend.wb_dev);

	/* Free resources */
	wb_free_isr(&priv->irq_info);
	xupe_platform_remove(priv);
	mutex_destroy(&priv->present_lock);

	priv->is_power_on = false;
	priv->device_initialized = false;

	WB_INFO("XUPE backend unregistered");
}

static struct platform_driver xupe_wb_driver = {
	.probe = xupe_wb_probe,
	.remove = xupe_wb_remove,
	.driver = {
		.name = XUPE_WB_DEV_DRV_NAME,
		.of_match_table = xupe_wb_dev_of_match,
		.suppress_bind_attrs = true,
		.pm = &xupe_pm_ops,
	},
};

int xupe_wb_drv_register(void)
{
	return platform_driver_register(&xupe_wb_driver);
}

void xupe_wb_drv_unregister(void)
{
	platform_driver_unregister(&xupe_wb_driver);
}

/**
 * xupe_register_hw_ops - Register hardware operation interface
 * @xupe_data: XUPE driver data
 * @ops: Hardware operation interface structure
 *
 * This function registers the hardware operation interface for the current
 * platform version. It should be called during driver probe.
 *
 * Return: 0 on success, negative error code on failure
 */
int xupe_register_hw_ops(struct xupe_data *xupe_data, const struct xupe_hw_ops *ops)
{
	if (!xupe_data) {
		WB_ERROR("XUPE private data cannot be NULL");
		return -EINVAL;
	}

	if (!ops) {
		WB_ERROR("Hardware ops cannot be NULL");
		return -EINVAL;
	}

	xupe_data->hw_ops = ops;
	WB_INFO("XUPE hardware ops registered for platform version");

	return 0;
}

/**
 * xupe_unregister_hw_ops - Unregister hardware operation interface
 * @xupe_data: XUPE driver data
 *
 * This function unregisters the hardware operation interface.
 */
void xupe_unregister_hw_ops(struct xupe_data *xupe_data)
{
	if (xupe_data) {
		xupe_data->hw_ops = NULL;
		WB_INFO("XUPE hardware ops unregistered");
	}
}

