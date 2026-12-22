// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023-2026 XiaoMi, Inc.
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

#include <linux/module.h>
#include <linux/pm_runtime.h>
#include <linux/pm_domain.h>
#include <linux/workqueue.h>

#include <soc/xring/flowctrl.h>
#include <soc/xring/doze.h>
#include <dt-bindings/xring/platform-specific/pm/include/sys_doze_plat.h>
#include <dt-bindings/xring/common/pm/include/sys_doze.h>

#include "veu_wb_core.h"
#include "wb_core.h"
#include "wb_log.h"
#include "veu_hw_config.h"

#include "dpu_dts_desc.h"
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_cmdlist_dbg.h"
#include "dpu_cmdlist_node.h"

#include "config/veu_defs_common.h"
#include "dksm/iommu/dksm_iommu.h"

#ifndef VEU_WB_DRV_NAME
#define VEU_WB_DRV_NAME "xring_veu_wb"
#endif

#ifndef DEV_NAME_VEU_OFFLINE
#define DEV_NAME_VEU_OFFLINE "gcb_wb"
#endif

/* VEU backend data structure */
struct veu_backend_data {
	struct platform_device *pdev;
	struct veu_data *veu_priv;
	struct wb_device wb_dev;
};
static struct veu_backend_data g_veu_backend;

/**
 * veu_pm_runtime_suspend - Runtime PM suspend callback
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
static int veu_pm_runtime_suspend(struct device *dev)
{
	struct veu_data *priv = dev_get_drvdata(dev);
	int ret = 0;

	WB_DEBUG("Runtime PM suspend started");
	if (!priv) {
		WB_ERROR("Private data is null");
		return -EINVAL;
	}

	if (priv->is_power_on == false) {
		WB_INFO("Runtime PM is already suspend!");
		return 0;
	}

	/* 1. Disable interrupts (platform-independent registers via common defines) */
	if (!IS_POLL_READ_ENABLE(priv)) {
		if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->irq_hw_disable)
			priv->plat_cfg->ops->irq_hw_disable(priv);
	} else {
		if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->dbg_irq_hw_disable)
			priv->plat_cfg->ops->dbg_irq_hw_disable(priv);
	}
	disable_irq(priv->irq_info.irq_id);

	/* 2. Close MMU (cancel mappings) */
	if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->hw_smmu_deinit)
		priv->plat_cfg->ops->hw_smmu_deinit(priv);

	/* set core clk reset rate to poweroff rate */
	if (priv->clk_mgr.clocks[0].clk && priv->clk_mgr.clocks[0].num_rates > 0) {
		(void)clk_set_rate(priv->clk_mgr.clocks[0].clk, priv->clk_mgr.clocks[0].rates[0]);
		WB_DEBUG("Clock %s set rate: %u Hz",
				priv->clk_mgr.clocks[0].name, priv->clk_mgr.clocks[0].rates[0]);
		priv->clk_mgr.perf_level = 0;
	}

	/* 3. Enter low power mode (close power domain) */
	ret = wb_power_mgr_off(&priv->power_mgr);
	if (ret)
		WB_ERROR("Failed to power off regulators: %d", ret);

	/* Disable clocks (reverse order) */
	for (int i = priv->clk_mgr.num_clocks - 1; i >= 0; i--) {
		if (priv->clk_mgr.clocks[i].clk)
			clk_disable(priv->clk_mgr.clocks[i].clk);
		WB_DEBUG("Clock %s disabled", priv->clk_mgr.clocks[i].name);
	}

	if ((priv->power_mgr.num_supplies > 0) && (priv->power_mgr.wb_supplies[0].handler))
		regulator_disable(priv->power_mgr.wb_supplies[0].handler); /* media1subsys disable */

	veu_ddr_bandwidth_update(0);
	sys_state_doz2nor_unvote(VOTER_DOZAP_VEU);

	if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->poweroff_finish)
		priv->plat_cfg->ops->poweroff_finish(priv);

	priv->is_power_on = false;
	WB_DEBUG("Runtime PM suspend completed");

	return ret;
}

/**
 * veu_pm_runtime_resume - Runtime PM resume callback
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
static int veu_pm_runtime_resume(struct device *dev)
{
	struct veu_data *priv = dev_get_drvdata(dev);
	int ret = 0;

	WB_DEBUG("Runtime PM resume started");
	if (!priv) {
		WB_ERROR("Private data is null");
		return -EINVAL;
	}

	if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->poweron_prepare) {
		ret = priv->plat_cfg->ops->poweron_prepare(priv);
		wb_check_and_return(ret, -1, "dvfs vote on failed");
	}

	/* vote disable soc doze */
	sys_state_doz2nor_vote(VOTER_DOZAP_VEU);
	if ((priv->power_mgr.num_supplies > 0) && (priv->power_mgr.wb_supplies[0].handler)) {
		WB_DEBUG("Regulator %s enabled", priv->power_mgr.wb_supplies[0].name);
		ret = regulator_enable(priv->power_mgr.wb_supplies[0].handler); /* media1subsys enable */
		if (ret) {
			WB_ERROR("media1subsys regulator enable failed");
			goto regulator_error;
		}
	}

	/* Enable clocks first */
	for (int i = 0; i < priv->clk_mgr.num_clocks; i++) {
		if (priv->clk_mgr.clocks[i].clk) {
			ret = clk_prepare_enable(priv->clk_mgr.clocks[i].clk);
			if (ret) {
				WB_ERROR("Failed to enable clock %s: %d", priv->clk_mgr.clocks[i].name, ret);
				/* Disable already enabled clock on error */
				while (--i >= 0) {
					if (priv->clk_mgr.clocks[i].clk)
						clk_disable(priv->clk_mgr.clocks[i].clk);
				}
				goto clock_error;
			}
			WB_DEBUG("Clock %s enabled", priv->clk_mgr.clocks[i].name);
		}
	}

	/* Enable power domain */
	ret = wb_power_mgr_on(&priv->power_mgr);
	if (ret) {
		WB_ERROR("Failed to power on regulators: %d", ret);
		goto error;
	}

#if IS_ENABLED(CONFIG_XRING_SYS_FLOWCTRL)
	xring_flowctrl_veu_top_subsys_cfg();
#endif

	/* set core clk rate to default perf_level  */
	if (priv->clk_mgr.clocks[0].clk && priv->clk_mgr.clocks[0].num_rates > 1) {
		(void)clk_set_rate(priv->clk_mgr.clocks[0].clk, priv->clk_mgr.clocks[0].rates[1]);
		WB_DEBUG("Clock %s set rate: %u Hz",
				priv->clk_mgr.clocks[0].name, priv->clk_mgr.clocks[0].rates[1]);
		priv->clk_mgr.perf_level = 0;
	}

	/* 1. Restore hardware state (reload firmware if needed) */
	WB_DEBUG("Restoring hardware state");
	/* TODO: Add firmware reload if needed */
	if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->hw_init)
		priv->plat_cfg->ops->hw_init(priv);

	/* 2. Enable interrupts */
	if (!IS_POLL_READ_ENABLE(priv)) {
		WB_DEBUG("Enabling interrupts");
		if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->irq_hw_enable)
			priv->plat_cfg->ops->irq_hw_enable(priv);
	} else {
		WB_DEBUG("Enabling debug interrupts");
		if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->dbg_irq_hw_enable)
			priv->plat_cfg->ops->dbg_irq_hw_enable(priv);
	}
	enable_irq(priv->irq_info.irq_id);

	/* 3. Initialize MMU */
	WB_DEBUG("Initializing MMU");
	if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->hw_smmu_init)
		priv->plat_cfg->ops->hw_smmu_init(priv);

	/* For now, just set the power flag */
	priv->is_power_on = true;

	WB_DEBUG("Runtime PM resume completed");
	return 0;

error: /* Cleanup on error, Disable clocks (reverse order) */
	for (int i = priv->clk_mgr.num_clocks - 1; i >= 0; i--) {
		if (priv->clk_mgr.clocks[i].clk) {
			clk_disable(priv->clk_mgr.clocks[i].clk);
			WB_DEBUG("Clock %s disabled", priv->clk_mgr.clocks[i].name);
		}
	}

clock_error: /* media1subsys disable */
	if ((priv->power_mgr.num_supplies > 0) && (priv->power_mgr.wb_supplies[0].handler))
		regulator_disable(priv->power_mgr.wb_supplies[0].handler);

regulator_error: /* poweroff finish */
	if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->poweroff_finish)
		priv->plat_cfg->ops->poweroff_finish(priv);
	sys_state_doz2nor_unvote(VOTER_DOZAP_VEU);

	priv->is_power_on = false;
	return -EINVAL;
}

/**
 * veu_pm_runtime_idle - Runtime PM idle callback
 * @dev: Device structure
 *
 * This function is called when the device is idle and can be suspended.
 *
 * Returns: 0 on success
 */
static int veu_pm_runtime_idle(struct device *dev)
{
	WB_DEBUG("Runtime PM idle called");
	return 0;
}

/* Runtime PM operations */
static const struct dev_pm_ops veu_pm_ops = {
	.runtime_suspend = veu_pm_runtime_suspend,
	.runtime_resume = veu_pm_runtime_resume,
	.runtime_idle = veu_pm_runtime_idle,
};

static int cmdlist_node_validation(struct veu_data *priv, struct frame_info *info)
{
	int ret;

	if (info->cmdlist.node_num >= CMDLIST_CH_MAX_NODE_COUNT) {
		WB_ERROR("invalid cmdlist node num!");
		return -1;
	}

	ret = copy_from_user(priv->node_id, info->cmdlist.node_ids, info->cmdlist.node_num * sizeof(s64));
	if (ret) {
		WB_ERROR("get cmdlist id from userspace fail");
		return -EFAULT;
	}

	for (int i = 0; i < info->cmdlist.node_num; i++) {
		if (!is_cmdlist_node(priv->node_id[i]))
			return -1;
	}

	priv->cmdlist_node_count = info->stripe_count * 2;

	return 0;
}

static int32_t veu_set_perf_level(void *backend_data, int perf_level)
{
	struct veu_backend_data *veu_data = backend_data;
	struct veu_data *priv = veu_data->veu_priv;
	int ret = 0;

	WB_DEBUG("Set clock rate request");
	wb_check_and_return(!priv, -EINVAL, "Invalid parameters: priv=%p", priv);

	/* Check if device is powered on */
	if (!priv->is_power_on) {
		WB_ERROR("VEU device is not powered on");
		return -EAGAIN;
	}

	if (perf_level == priv->clk_mgr.perf_level) {
		WB_INFO("Clock is already set perf_level: %d", perf_level);
		return 0;
	}

	/* Set clock rate */
	for (int i = 0; i < priv->clk_mgr.num_clocks; i++) {
		/* Validate clock level */
		if (priv->clk_mgr.clocks[i].rates == NULL)
			continue;

		if (priv->clk_mgr.clocks[i].num_rates < 1) {
			WB_INFO("Invalid %s clock level: %u (max: %d)",
					priv->clk_mgr.clocks[i].name, perf_level, priv->clk_mgr.clocks[i].num_rates);
			continue;
		}

		if (priv->clk_mgr.clocks[i].clk && priv->clk_mgr.clocks[i].rates) {
			if (perf_level >= priv->clk_mgr.clocks[i].num_rates) {
				WB_WARN("perf_level %d out of range (max: %d), clamped",
					perf_level, priv->clk_mgr.clocks[i].num_rates - 1);
				perf_level = priv->clk_mgr.clocks[i].num_rates - 1;
			}

			u32 rate = priv->clk_mgr.clocks[i].rates[perf_level];

			ret = clk_set_rate(priv->clk_mgr.clocks[i].clk, rate);
			if (ret) {
				WB_WARN("Failed to set clock rate: %d, use (perf_level: %d - 1) retry...", ret, perf_level);
				perf_level = perf_level > 0 ? perf_level - 1 : 0;
				rate = priv->clk_mgr.clocks[i].rates[perf_level];
				ret = clk_set_rate(priv->clk_mgr.clocks[i].clk, rate);
				return ret;
			}
			WB_DEBUG("Set clock %s rate to %u Hz", priv->clk_mgr.clocks[i].name, rate);
		} else {
			WB_WARN("Clock %d not available for rate setting", perf_level);
		}
	}
	priv->clk_mgr.perf_level = perf_level;

	return ret;
}

static int32_t veu_present(void *backend_data, void *frame)
{
	struct veu_backend_data *veu_data = backend_data;
	struct veu_data *priv = veu_data->veu_priv;
	struct frame_info *frame_info = frame;
	int ret = 0;

	WB_DEBUG("Frame presentation request");
	wb_check_and_return(!priv || !frame_info, -EINVAL, "Invalid parameters: priv=%p, frame=%p", priv, frame_info);

	/* Check if device is powered on */
	if (!priv->is_power_on) {
		WB_ERROR("VEU device is not powered on");
		return -EAGAIN;
	}

	/* Validate frame parameters */
	if ((frame_info->stripe_count <= 0) || (frame_info->stripe_count > WB_STRIPE_NUM_MAX)) {
		WB_ERROR("Invalid stripe_count: %d (max allowed: %d)",
			frame_info->stripe_count, WB_STRIPE_NUM_MAX);
		return -EINVAL;
	}

	WB_DEBUG("Processing frame with %d stripes", frame_info->stripe_count);
	ret = cmdlist_node_validation(priv, frame_info);
	if (ret) {
		WB_WARN("veu cmdlist node invalid, return");
		return -EINVAL;
	}

	WB_DEBUG("Using %d command list nodes for frame processing", priv->cmdlist_node_count);
	/* Call VEU presentation function */
	if (priv->cmdlist_node_count > 0) {
		veu_ddr_bandwidth_update(frame_info->ddr_bandwidth);
		veu_set_perf_level(veu_data, frame_info->perf_level);

		veu_cmdlist_wait_event_update(priv);
		ret = veu_cmdlist_commit(priv);
		if (ret) {
			WB_WARN("veu cmdlist frame id invalid, return");
			priv->cmdlist_frame_id = 0;
			return ret;
		}

		if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->drm_sid_set)
			priv->plat_cfg->ops->drm_sid_set(priv, frame_info->drm_enable);

		if (priv->plat_cfg && priv->plat_cfg->ops && priv->plat_cfg->ops->hw_scene_ctrl_start)
			priv->plat_cfg->ops->hw_scene_ctrl_start(priv);

		ktime_t timeout_start = ktime_get();
		int interval_us = 100;
		int max_count = (priv->irq_info.timeout_threshold * 1000) / interval_us;
		bool is_finish = false;

		if (IS_POLL_READ_ENABLE(priv)) {
			for (int loop = 0; loop < max_count; loop++) {
				if (priv->plat_cfg->ops->irq_hw_check(priv)) {
					is_finish = true;
					break;
				}
				udelay(interval_us);
			}
		} else {
			ret = wait_event_interruptible_timeout(priv->irq_info.frm_done_wq,
							priv->irq_info.frm_done_flag, msecs_to_jiffies(priv->irq_info.timeout_threshold));
			if (ret > 0)
				is_finish = true;
		}

		ktime_t wait_end = ktime_get();
		u32 actual_wait_ms = ktime_to_ms(ktime_sub(wait_end, timeout_start));

		if (!is_finish) {
			WB_ERROR("wait %d ms for frm done irq timeout, sw clear begin", priv->irq_info.timeout_threshold);
			/* for debug */
			veu_debug_regs_dump(priv);
			dpu_cmdlist_frame_set_dump_cnt(1);
			dpu_cmdlist_frame_dump_to_file(priv->cmdlist_frame_id, priv->cmdlist_frame_id,
				0U, NORMAL_DUMP);
			if (veu_hw_sw_clear(priv)) {
				pm_runtime_put_sync(priv->pm_dev);
				pm_runtime_get_sync(priv->pm_dev);
			}
			ret = -EIO;
		} else {
			ret = 0;
			if (actual_wait_ms > 10)
				WB_WARN("Frame processing completed but took %ums", actual_wait_ms);
		}
		cmdlist_frame_destroy(priv->cmdlist_frame_id);
		priv->cmdlist_frame_id = 0;
		priv->irq_info.frm_done_flag = 0;
	} else {
		WB_WARN("No command list nodes configured, skipping frame processing");
		ret = -ENODEV;
	}

	WB_DEBUG("Frame presentation completed with result: %d", ret);
	return ret;
}

/* VEU backend operations */
static struct wb_backend_ops veu_backend_ops = {
	.set_perf_level = veu_set_perf_level,
	.present = veu_present,
};

static int veu_dev_parse_dts(struct platform_device *pdev)
{
	struct veu_data *priv = platform_get_drvdata(pdev);
	int ret;

	WB_INFO("Device tree parsing started");

	/* Parse IRQ information */
	ret = wb_parse_irq_from_dt(pdev, "veu_irq", &priv->irq_info);
	if (ret) {
		WB_ERROR("Failed to parse IRQ: %d", ret);
		return ret;
	}

	/* Parse memory information */
	ret = wb_iomem_remap(pdev, "veu_base", &priv->mem_info);
	if (ret) {
		WB_ERROR("Failed to parse memory: %d", ret);
		return ret;
	}

	/* Parse clock information */
	ret = wb_parse_clocks_from_dt(pdev, &priv->clk_mgr);
	if (ret) {
		WB_ERROR("Failed to parse clocks: %d", ret);
		return ret;
	}

	/* Parse regulator information */
	ret = wb_parse_regulator_from_dt(pdev, &priv->power_mgr);
	if (ret) {
		WB_ERROR("Failed to parse regulators: %d", ret);
		return ret;
	}

	WB_INFO("Device tree parsing completed successfully");
	return 0;
}

static void veu_mmu_tbu_dump_handler(struct work_struct *work)
{
	struct veu_data *priv = container_of(work, struct veu_data, mmu_dump_work);
	int i;

	WB_INFO("ts=%llu, frame=%llu\n", priv->fault_ts, priv->fault_frame_no);

	for (i = 0; i < VEU_MMU_NOC_DUMP_MASTER_NUM; i++) {
		WB_INFO("tbu%d tlb_pa=0x%llx\n", i, priv->fault_tlb_pa[i]);
		dksm_iommu_dump_tlb_buffer((phys_addr_t)priv->fault_tlb_pa[i],
					   priv->fault_frame_no,
					   priv->fault_ts, i);
	}

	dpu_mem_bill_dump_to_file(priv->fault_frame_no, priv->fault_ts);
}

/* Platform driver probe function */
static int veu_wb_probe(struct platform_device *pdev)
{
	struct veu_data *priv = NULL;
	int32_t ret;

	WB_INFO("VEU device probe started for device: %s", pdev ? pdev->name : "NULL");

	if (!pdev || !pdev->dev.of_node) {
		WB_ERROR("Invalid platform device or device tree node");
		return -ENODEV;
	}

	/* Step 1: Allocate basic resources */
	priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
	if (!priv) {
		WB_ERROR("Failed to allocate memory for VEU private data");
		return -ENOMEM;
	}
	platform_set_drvdata(pdev, priv);
	priv->pdev = pdev;
	priv->plat_cfg = VEU_PLATFORM_CONFIG;

	/* Initialize VEU backend data */
	g_veu_backend.pdev = pdev;
	g_veu_backend.veu_priv = priv;

	/* Initialize wb_device */
	g_veu_backend.wb_dev.backend_type = WB_BACKEND_VEU;
	g_veu_backend.wb_dev.backend_ops = &veu_backend_ops;
	g_veu_backend.wb_dev.backend_data = &g_veu_backend;
	g_veu_backend.wb_dev.pdev = pdev;
	g_veu_backend.wb_dev.pm_dev = &pdev->dev;
	g_veu_backend.wb_dev.name = DEV_NAME_VEU_OFFLINE;

	/* Initialize power management structures */
	priv->is_power_on = false;

	/* Step 2: Parse device tree */
	ret = veu_dev_parse_dts(pdev);
	if (ret) {
		WB_ERROR("parse dts fail");
		goto cleanup_mutex;
	}

	/* Step 3: Register interrupt (devm_request_irq) */
	/* If irq_hw_check interface is registered, only register the debug interrupt handler. */
	if (!IS_POLL_READ_ENABLE(priv))
		priv->irq_info.isr_fnc = priv->plat_cfg->ops->irq_hw_handler;
	else
		priv->irq_info.isr_fnc = priv->plat_cfg->ops->dbg_irq_hw_handler;
	ret = wb_init_isr(pdev, &priv->irq_info);
	if (ret) {
		WB_ERROR("init isr fail");
		goto cleanup_mutex;
	}
	WB_INFO("veu register isr_fnc");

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
	if (priv->plat_cfg->setup_config) {
		ret = priv->plat_cfg->setup_config(priv);
		if (ret) {
			WB_ERROR("setup config failed %d!", ret);
			goto cleanup_pm;
		}
	}

	/* Step 6: Create character device */
	ret = wb_device_create(&g_veu_backend.wb_dev);
	if (ret) {
		WB_ERROR("Failed to create wb device: %d\n", ret);
		goto cleanup_pm;
	}

	/* Mark device as initialized */
	priv->device_initialized = true;
	priv->dbg_irq_enable = false;
	priv->drm_enable = false;

	/* Initialize MMU fault dump workqueue */
	INIT_WORK(&priv->mmu_dump_work, veu_mmu_tbu_dump_handler);

	WB_INFO("VEU backend registered successfully with Runtime PM support");
	return 0;

cleanup_pm:
	pm_runtime_disable(&pdev->dev);
	wb_free_isr(&priv->irq_info);
cleanup_mutex:
	return ret;
}

/* Platform driver remove function */
static void veu_wb_remove(struct platform_device *pdev)
{
	struct veu_data *priv = platform_get_drvdata(pdev);

	wb_check_and_no_retval(!priv, "get veu private data failed!");

	if (!priv->device_initialized)
		return;

	/* Ensure device is in low power state */
	if (priv->is_power_on)
		pm_runtime_put_sync(&pdev->dev);

	/* Cancel pending SMMU fault dump work */
	cancel_work_sync(&priv->mmu_dump_work);

	/* Disable Runtime PM */
	pm_runtime_disable(&pdev->dev);

	/* Destroy wb device */
	wb_device_destroy(&g_veu_backend.wb_dev);

	/* Free resources */
	wb_free_isr(&priv->irq_info);

	priv->is_power_on = false;
	priv->device_initialized = false;
	priv->dbg_irq_enable = false;
	priv->drm_enable = false;

	WB_INFO("VEU backend unregistered");
}

static struct platform_driver veu_wb_driver = {
	.probe = veu_wb_probe,
	.remove = veu_wb_remove,
	.driver = {
		.name = VEU_WB_DRV_NAME,
		.of_match_table = veu_wb_dev_of_match,
		.pm = &veu_pm_ops,
	},
};

int veu_wb_drv_register(void)
{
	return platform_driver_register(&veu_wb_driver);
}

void veu_wb_drv_unregister(void)
{
	platform_driver_unregister(&veu_wb_driver);
}
