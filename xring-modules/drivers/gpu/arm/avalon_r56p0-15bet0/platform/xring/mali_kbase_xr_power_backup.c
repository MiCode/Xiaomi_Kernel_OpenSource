/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */

#include <mali_kbase.h>
#include <platform/xring/mali_kbase_xr_hw_access.h>
#include <platform/xring/mali_kbase_xr_power_backup.h>
#include "mali_kbase_config_platform.h"

int kbase_xr_power_register_init(struct kbase_device *kbdev)
{
	int err = 0;

	kbdev->gpu_dev_data.peri_crg_reg = ioremap(SYS_REG_PERI_CRG_BASE_ADDR,
		SYS_REG_PERI_CRG_SIZE);
	if (!kbdev->gpu_dev_data.peri_crg_reg) {
		dev_err(kbdev->dev, "Can't remap sys peri crg register window on platform\n");
		err = -EINVAL;
		goto out_peri_crg_ioremap;
	}
	kbdev->gpu_dev_data.xctrl_cpu_cfg_reg = ioremap(SYS_REG_XCTRL_CPU_CFG_BASE_ADDR,
			SYS_REG_XCTRL_CPU_CFG_SIZE);
	if (!kbdev->gpu_dev_data.xctrl_cpu_cfg_reg) {
		dev_err(kbdev->dev, "Can't remap sys xctrl cpu cfg register window on platform\n");
		err = -EINVAL;
		goto out_xctrl_cpu_cfg_ioremap;
	}
	kbdev->gpu_dev_data.lpis_actrl_reg = ioremap(SYS_REG_LPIS_ACTRL_BASE_ADDR,
			SYS_REG_LPIS_ACTRL_SIZE);
	if (!kbdev->gpu_dev_data.lpis_actrl_reg) {
		dev_err(kbdev->dev, "Can't remap sys lpis actrl register window on platform\n");
		err = -EINVAL;
		goto out_lpis_actrl_ioremap;
	}
	kbdev->gpu_dev_data.subchip_crg_reg = ioremap(SYS_REG_GPU_SUBCHIP_CRG,
			SYS_REG_GPU_SUBCHIP_CRG_SIZE);
	if (!kbdev->gpu_dev_data.subchip_crg_reg) {
		dev_err(kbdev->dev, "Can't remap sys gpu subchip crg register window on platform\n");
		err = -EINVAL;
		goto out_subchip_crg_ioremap;
	}
	kbdev->gpu_dev_data.peri_pctrl_reg = ioremap(SYS_REG_PERI_PCTRL_BASE_ADDR,
			SYS_REG_PERI_PCTRL_SIZE);
	if (!kbdev->gpu_dev_data.peri_pctrl_reg) {
		dev_err(kbdev->dev, "Can't remap sys peri pctrl register window on platform\n");
		err = -EINVAL;
		goto out_peri_pctrl_ioremap;
	}

	return err;

out_peri_pctrl_ioremap:
	iounmap(kbdev->gpu_dev_data.subchip_crg_reg);
out_subchip_crg_ioremap:
	iounmap(kbdev->gpu_dev_data.lpis_actrl_reg);
out_lpis_actrl_ioremap:
	iounmap(kbdev->gpu_dev_data.xctrl_cpu_cfg_reg);
out_xctrl_cpu_cfg_ioremap:
	iounmap(kbdev->gpu_dev_data.peri_crg_reg);
out_peri_crg_ioremap:
	return err;
}

static int kbase_xr_power_register_check(struct kbase_device *kbdev)
{
	if (kbdev->gpu_dev_data.subchip_ctrl_reg == NULL) {
		dev_err(kbdev->dev, "gpu subchip ctrl register is NULL\n");
		return -EINVAL;
	}

	if (kbdev->gpu_dev_data.peri_crg_reg == NULL) {
		dev_err(kbdev->dev, "peri crg register is NULL\n");
		return -EINVAL;
	}

	if (kbdev->gpu_dev_data.xctrl_cpu_cfg_reg == NULL) {
		dev_err(kbdev->dev, "xctrl cpu cfg register is NULL\n");
		return -EINVAL;
	}

	if (kbdev->gpu_dev_data.lpis_actrl_reg == NULL) {
		dev_err(kbdev->dev, "lpis actrl register is NULL\n");
		return -EINVAL;
	}

	if (kbdev->gpu_dev_data.subchip_crg_reg == NULL) {
		dev_err(kbdev->dev, "gpu subchip crg register is NULL\n");
		return -EINVAL;
	}

	if (kbdev->gpu_dev_data.peri_pctrl_reg == NULL) {
		dev_err(kbdev->dev, "peri pctrl register is NULL\n");
		return -EINVAL;
	}

	if (kbdev->gpu_dev_data.crg_reg == NULL) {
		dev_err(kbdev->dev, "gpu crg register is NULL\n");
		return -EINVAL;
	}

	return 0;
}

void enable_xr_gpu_power_control(struct kbase_device *kbdev)
{
	u32 value = 0;
	if (kbase_xr_power_register_check(kbdev) < 0) {
		dev_err(kbdev->dev, "GPU power register check failed\n");
		return;
	}

	dev_info(kbdev->dev, "GPU subchip power on start\n");
	// task_on_gpu_subchip_autofs_off
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x614, ((0x1 << 0) | (0x00000001 << 16)));
	// task_on_gpu_subchip_mtcmos_on
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2014, ((0x1 << 1) | (0x00000002 << 16)));
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2018, value, (value & 0x1), 100) < 0) {
		dev_err(kbdev->dev, "Subchip mtcmos on failed\n");
		return;
	}
	// task_on_gpu_subchip_mem_exit_sd
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x201C, (((0x0 << 1) | (0x00000002 << 16)) | ((0x0 << 0) | (0x00000001 << 16))));
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2020, value, !(value & 0x3), 100) < 0) {
		dev_err(kbdev->dev, "Subchip mem exit sd failed\n");
		return;
	}
	// task_on_gpu_subchip_crg_derst_clkon
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x30D0, (0x1 << 27));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3060, (0x1 << 19));
	// task_on_gpu_subchip_cfg_path_derst_clkon
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x60, (0x1 << 21));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x50, ((0x1 << 8) | (0x1 << 1)));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3070, (0x1 << 12));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3060, (0x1 << 16));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3074, (0x1 << 12));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3064, (0x1 << 16));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x30D0, (0x1 << 8));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2840, (0x1 << 2));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3070, (0x1 << 12));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3060, (0x1 << 16));
	// task_on_gpucfg_noc_reconnect
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.lpis_actrl_reg, 0x1408, ((0x0 << 1) | (0x00000002 << 16)));
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.lpis_actrl_reg, 0x140C, value, !(value & 0x4), 100) < 0) {
		dev_err(kbdev->dev, "Subchip noc reconnect failed\n");
		return;
	}
	// task_on_gpu_subchip_deiso_mem_repair
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2014, ((0x0 << 0) | (0x00000001 << 16)));
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2010, value, (value & 0x4), 100) < 0) {
		dev_err(kbdev->dev, "Subchip deiso mem repair failed\n");
		return;
	}
	// task_on_gpu_subchip_ip_clkon_clkoff
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3060, (0x1 << 10));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x0, ((0x1 << 0) | ((0x1 << 3) | ((0x1 << 4) | ((0x1 << 8) | ((0x1 << 9) | ((0x1 << 15) | ((0x1 << 16) | (0x1 << 17)))))))));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x4, ((0x1 << 0) | ((0x1 << 3) | ((0x1 << 4) | ((0x1 << 8) | ((0x1 << 9) | ((0x1 << 15) | ((0x1 << 16) | (0x1 << 17)))))))));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3064, (0x1 << 10));
	udelay(1);
	// task_on_gpu_subchip_ip_dereset_clkon
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x10, ((0x1 << 5) | ((0x1 << 4) | ((0x1 << 3) | ((0x1 << 2) | ((0x1 << 7) | ((0x1 << 13) | (0x1 << 12))))))));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3060, (0x1 << 10));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x0, ((0x1 << 0) | ((0x1 << 3) | ((0x1 << 4) | ((0x1 << 8) | ((0x1 << 9) | ((0x1 << 15) | ((0x1 << 16) | (0x1 << 17)))))))));
	// task_on_gpucub_reconnect
	value = (kbase_xr_reg_read32(kbdev, kbdev->gpu_dev_data.peri_pctrl_reg, 0x3180) & 0xFFFFFFFE) | 0x1;
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_pctrl_reg, 0x3180, value);
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.peri_pctrl_reg, 0x3184, value, (value & 0x1), 100) < 0) {
		dev_err(kbdev->dev, "Subchip cub reconnect failed\n");
		return;
	}
	// task_on_gpu_subchip_autofs_on
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x614, ((0x0 << 0) | (0x00000001 << 16)));

	dev_info(kbdev->dev, "GPU subsys power on start\n");
	// task_on_gpu_subsys_pdvfs_on
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x10, ((0x1 << 9) | (0x1 << 8)));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x0, ((0x1 << 10) | (0x1 << 11)));
	// task_on_gpu_subsys_mem_exit_sd
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x14C, (((0x0 << 1) | (0x00000002 << 16)) | ((0x0 << 0) | (0x00000001 << 16))));
	udelay(10);
	// task_on_gpu_subsys_crg_derst_clkon
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x30D0, (0x1 << 18));
	// task_on_gpu_subsys_deiso_mem_repair
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x80, ((0x0 << 0) | (0x00000001 << 16)));
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x84, value, (value & 0x1), 100) < 0) {
		dev_err(kbdev->dev, "Subsys deiso mem repair failed\n");
		return;
	}
	// task_on_gpu_subsys_ip_clkon_clkoff
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.crg_reg, 0x100, ((0x1 << 3) | ((0x1 << 4) | (0x1 << 5))));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x20, (0x1 << 0));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.crg_reg, 0x104, ((0x1 << 3) | ((0x1 << 4) | (0x1 << 5))));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x24, (0x1 << 0));
	udelay(1);
	// task_on_gpu_subsys_ip_dereset_clkon
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.crg_reg, 0x110, ((0x1 << 0) | ((0x1 << 1) | (0x1 << 17))));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.crg_reg, 0x100, ((0x1 << 3) | ((0x1 << 4) | (0x1 << 5))));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x20, (0x1 << 0));
	// task_adb_slv_reconnect
	value = (kbase_xr_reg_read32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x114) & 0xFFFFFF0F) | 0xF0;
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x114, value);
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x114, value, (value & 0xF00), 100) < 0) {
		dev_err(kbdev->dev, "Subsys slv reconnect failed\n");
		return;
	}
	dev_info(kbdev->dev, "GPU power on successfully\n");
}

void disable_xr_gpu_power_control(struct kbase_device *kbdev)
{
	u32 value = 0;
	if (kbase_xr_power_register_check(kbdev) < 0) {
		dev_err(kbdev->dev, "GPU power register check failed\n");
		return;
	}

	dev_info(kbdev->dev, "GPU subsys power off start\n");
	// task_adb_slv_disconnect
	value = (kbase_xr_reg_read32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x114) & 0xFFFFFF0F) | 0x0;
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x114, value);
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x114, value, !(value & 0xF00), 100) < 0) {
		dev_err(kbdev->dev, "Subsys slv disconnect failed\n");
		return;
	}
	// task_off_gpu_subsys_ip_clkoff_rst
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.crg_reg, 0x104, ((0x1 << 3) | ((0x1 << 4) | (0x1 << 5))));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x24, (0x1 << 0));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.crg_reg, 0x114, ((0x1 << 0) | ((0x1 << 1) | (0x1 << 17))));
	// task_off_gpu_subsys_iso
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x80, ((0x1 << 0) | (0x00000001 << 16)));
	udelay(1);
	// task_off_gpu_subsys_crg_clkoff_rst
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x30D4, (0x1 << 18));
	// task_off_gpu_subsys_mem_enter_sd
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, 0x14C, (((0x1 << 1) | (0x00000002 << 16)) | ((0x1 << 0) | (0x00000001 << 16))));
	udelay(10);
	// task_off_gpu_subsys_pdvfs_off
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x4, ((0x1 << 10) | (0x1 << 11)));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x14, ((0x1 << 9) | (0x1 << 8)));

	dev_info(kbdev->dev, "GPU subchip power off start\n");
	// task_off_gpu_subchip_autofs_off
	udelay(10);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x614, ((0x1 << 0) | (0x00000001 << 16)));
	// task_off_gpucub_disconnect
	value = (kbase_xr_reg_read32(kbdev, kbdev->gpu_dev_data.peri_pctrl_reg, 0x3180) & 0xFFFFFFFE) | 0x0;
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_pctrl_reg, 0x3180, value);
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.peri_pctrl_reg, 0x3184, value, !(value & 0x1), 50) < 0) {
		dev_err(kbdev->dev, "Subchip cub disconnect failed\n");
		return;
	}
	// task_off_gpu_subchip_ip_clkoff_reset
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x4, ((0x1 << 0) | ((0x1 << 3) | ((0x1 << 4) | ((0x1 << 8) | ((0x1 << 9) | ((0x1 << 15) | ((0x1 << 16) | (0x1 << 17)))))))));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3064, (0x1 << 10));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_crg_reg, 0x14, ((0x1 << 5) | ((0x1 << 4) | ((0x1 << 3) | ((0x1 << 2) | ((0x1 << 7) | ((0x1 << 13) | (0x1 << 12))))))));
	// task_off_gpucfg_noc_disconnect
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.lpis_actrl_reg, 0x1408, ((0x1 << 1) | (0x00000002 << 16)));
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.lpis_actrl_reg, 0x140C, value, (value & 0xc), 100) < 0) {
		dev_err(kbdev->dev, "Subchip noc disconnect failed\n");
		return;
	}
	// task_off_gpu_subchip_cfg_path_clkoff_rst
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3074, (0x1 << 12));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3064, (0x1 << 16));
	udelay(1);
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x30D4, (0x1 << 8));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2844, (0x1 << 2));
	// task_off_gpu_subchip_iso_assert
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2014, ((0x1 << 0) | (0x00000001 << 16)));
	udelay(1);
	// task_off_gpu_peri_rs_off
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x64, (0x1 << 21));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x54, ((0x1 << 8) | (0x1 << 1)));
	// task_off_gpu_subchip_crg_clkoff_rst
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x3064, (0x1 << 19));
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x30D4, (0x1 << 27));
	// task_off_gpu_subchip_mem_enter_sd
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x201C, (((0x1 << 1) | (0x00000002 << 16)) | ((0x1 << 0) | (0x00000001 << 16))));
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2020, value, (value & 0x3), 100) < 0) {
		dev_err(kbdev->dev, "Subchip mem enter sd failed\n");
		return;
	}
	// task_off_gpu_subchip_mtcmos_off
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2014, ((0x0 << 1) | (0x00000002 << 16)));
	if (kbase_xr_reg_read_poll32(kbdev, kbdev->gpu_dev_data.xctrl_cpu_cfg_reg, 0x2018, value, !(value & 0x1), 100) < 0) {
		dev_err(kbdev->dev, "Subchip mtcmos off failed\n");
		return;
	}
	// task_off_gpu_subchip_autofs_on
	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.peri_crg_reg, 0x614, ((0x0 << 0) | (0x00000001 << 16)));
	dev_info(kbdev->dev, "GPU power off successfully\n");
}
