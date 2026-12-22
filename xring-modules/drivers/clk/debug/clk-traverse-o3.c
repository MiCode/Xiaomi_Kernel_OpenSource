// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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
#include <linux/kernel.h>
#include <soc/xring/xr-pmic-spmi.h>
#include "dt-bindings/xring/xr-clock-base.h"
#include "spmi_soft_ch.h"
#include "clk_resource.h"
#include "dvs_resource.h"
#include "../clk.h"

#include "../../debug/xr-clk-test.h"
#include "clk_resource.h"


static struct clk_check peri_crg_traverse[] = {
	/* peri_crg */
	{.clk_name = "pclk_peri_spinlock",
	.rate_num = 0},
	{.clk_name = "pclk_peri_wdt0",
	.rate_num = 0},
	{.clk_name = "pclk_peri_ipc0",
	.rate_num = 0},
	{.clk_name = "pclk_i2c0",
	.rate_num = 0},
	{.clk_name = "pclk_pwm0",
	.rate_num = 0},
	{.clk_name = "pclk_i2s16",
	.rate_num = 0},
	{.clk_name = "clk_peri_timer0",
	.rate = {38400000},
	.exp_rate = {38400000},
	.rate_num = 1},
	{.clk_name = "clk_peri_timer1",
	.rate = {38400000},
	.exp_rate = {38400000},
	.rate_num = 1},
	{.clk_name = "clk_peri_timer2",
	.rate = {38400000},
	.exp_rate = {38400000},
	.rate_num = 1},
	{.clk_name = "clk_peri_timer3",
	.rate = {38400000},
	.exp_rate = {38400000},
	.rate_num = 1},
	{.clk_name = "clk_peri_wdt0",
	.rate_num = 0},
	{.clk_name = "clk_spi2",
	.rate = {104450000},
	.exp_rate = {104448000},
	.rate_num = 1},
	{.clk_name = "clk_spi3",
	.rate = {104450000},
	.exp_rate = {104448000},
	.rate_num = 1},
	{.clk_name = "clk_spi4",
	.rate = {104450000},
	.exp_rate = {104448000},
	.rate_num = 1},
	{.clk_name = "clk_spi5",
	.rate = {104450000},
	.exp_rate = {104448000},
	.rate_num = 1},
	{.clk_name = "clk_spi6",
	.rate = {104450000},
	.exp_rate = {104448000},
	.rate_num = 1},
	{.clk_name = "clk_spi8",
	.rate = {104450000},
	.exp_rate = {104448000},
	.rate_num = 1},
	{.clk_name = "clk_i2c0",
	.rate = {50650000},
	.exp_rate = {50641454},
	.rate_num = 1},
	{.clk_name = "clk_i2c1",
	.rate = {50650000},
	.exp_rate = {50641454},
	.rate_num = 1},
	{.clk_name = "clk_i3c_ini",
	.rate = {128560000},
	.exp_rate = {128551384},
	.rate_num = 1},
	{.clk_name = "pclk_perfmon_peri",
	.rate = {104450000},
	.exp_rate = {104448000},
	.rate_num = 1},
	{.clk_name = "clk_pwm0",
	.rate = {1920000},
	.exp_rate = {1920000},
	.rate_num = 1},
	{.clk_name = "clk_csi_sys",
	.rate = {595200000},
	.exp_rate = {595200000},
	.rate_num = 1},
	{.clk_name = "clk_cam1",
	.rate = {49152000},
	.exp_rate = {49152000},
	.rate_num = 1},
	{.clk_name = "clk_cam2",
	.rate = {49152000},
	.exp_rate = {49152000},
	.rate_num = 1},
	{.clk_name = "clk_cam3",
	.rate = {49152000},
	.exp_rate = {49152000},
	.rate_num = 1},
	{.clk_name = "clk_cam4",
	.rate = {49152000},
	.exp_rate = {49152000},
	.rate_num = 1},
	{.clk_name = "clk_bbip_origin",
	.rate = {595200000},
	.exp_rate = {595200000},
	.rate_num = 1},
};

static struct clk_check hss1_crg_traverse[] = {
	{.clk_name = "pclk_hss1_sctrl",
	.rate_num = 0},
	{.clk_name = "pclk_ufs_apb",
	.rate_num = 0},
	{.clk_name = "pclk_usb_combophy_sram",
	.rate_num = 0},
	{.clk_name = "pclk_dptx_controller_apb0",
	.rate_num = 0},
	{.clk_name = "pclk_ufsctrl_tpc",
	.rate_num = 0},
	{.clk_name = "pclk_usb_eusb_apb",
	.rate = {104450000},
	.exp_rate = {104448000},
	.rate_num = 1},
	{.clk_name = "clk_ufs_core",
	.rate = {417792000},
	.exp_rate = {417792000},
	.rate_num = 1},
	{.clk_name = "clk_ufs_mphy_cfg",
	.rate = {104448000},
	.exp_rate = {104448000},
	.rate_num = 1},
	{.clk_name = "clk_dptx_esm_aux16mhz",
	.rate = {16711680},
	.exp_rate = {16711680},
	.rate_num = 1},
	{.clk_name = "clk_dsi_sys_ini",
	.rate = {417792000},
	.exp_rate = {417792000},
	.rate_num = 1},
};

static struct clk_check hss2_crg_traverse[] = {
	{.clk_name = "clk_pcie0_aux",
	.rate_num = 0},
	{.clk_name = "clk_pcie4_aux",
	.rate_num = 0},
	{.clk_name = "pclk_pcie0_perf_stat",
	.rate_num = 0},
	{.clk_name = "pclk_hss2_tcu_perf_stat",
	.rate_num = 0},
	{.clk_name = "pclk_pcie_sub0_apb",
	.rate_num = 0},
	{.clk_name = "pclk_pcie0_tpc",
	.rate_num = 0},
	{.clk_name = "pclk_hss2_smmu_sctrl_abrg_slv",
	.rate_num = 0},
	{.clk_name = "clk_hss2_noc_data_ini",
	.rate = {417792000},
	.exp_rate = {417792000},
	.rate_num = 1},
	{.clk_name = "aclk_pcie0_axi_abrg_mst",
	.rate_num = 0},
	{.clk_name = "aclk_sdio_abrg_mst",
	.rate_num = 0},
	{.clk_name = "clk_hss2_sub_noc_data",
	.rate_num = 0},
	{.clk_name = "aclk_hss2_eth_tbu",
	.rate_num = 0},
	{.clk_name = "aclk_pcie3_axi_mst",
	.rate = {417792000},
	.exp_rate = {417792000},
	.rate_num = 1},
	{.clk_name = "aclk_pcie4_axi_mst",
	.rate = {417792000},
	.exp_rate = {417792000},
	.rate_num = 1},
	{.clk_name = "clk_pcie0_fw",
	.rate = {208896000},
	.exp_rate = {208896000},
	.rate_num = 1},
	{.clk_name = "aclk_xgmac_axi",
	.rate = {208896000},
	.exp_rate = {208896000},
	.rate_num = 1},
	{.clk_name = "hclk_sdio",
	.rate = {139264000},
	.exp_rate = {139264000},
	.rate_num = 1},
	{.clk_name = "clk_sdio_tx",
	.rate = {99200000},
	.exp_rate = {99200000},
	.rate_num = 1},
	{.clk_name = "clk_eth_phase_modulator",
	.rate_num = 0},
};

static struct clk_check media1_crg_traverse[] = {
	{.clk_name = "clk_dpu_veu",
	.rate = {835584000, 557060000, 417792000, 208896000},
	.exp_rate = {835584000, 557056000, 417792000, 208896000},
	.rate_num = 4},
	{.clk_name = "clk_vdec_core",
	.rate = {960000000, 595200000, 238738286, 139264000},
	.exp_rate = {960000000, 595200000, 238738285, 139264000},
	.rate_num = 4},
	{.clk_name = "clk_media1_noc_data",
	.rate = {960000000, 595200000, 417792000, 208896000},
	.exp_rate = {960000000, 595200000, 417792000, 208896000},
	.rate_num = 4},
	{.clk_name = "pclk_media1_sys_cfg",
	.rate = {238738286, 185685333, 119369143, 87956300},
	.exp_rate = {238738285, 185685333, 119369142, 87956210},
	.rate_num = 4},
	{.clk_name = "clk_media1_hpm",
	.rate = {38400000},
	.exp_rate = {38400000},
	.rate_num = 1},
	{.clk_name = "clk_veu_gpc",
	.rate_num = 0},
};

static struct clk_check media2_crg_traverse[] = {
	{.clk_name = "clk_isp_func1_ini",
	.rate = {729600000, 595200000, 557056000, 396800000},
	.exp_rate = {729600000, 595200000, 557056000, 396800000},
	.rate_num = 4},
	{.clk_name = "clk_isp_func2_ini",
	.rate = {729600000, 595200000, 396800000, 278528000},
	.exp_rate = {729600000, 595200000, 396800000, 278528000},
	.rate_num = 4},
	{.clk_name = "clk_isp_func3_ini",
	.rate = {729600000, 595200000, 396800000, 278528000},
	.exp_rate = {729600000, 595200000, 396800000, 278528000},
	.rate_num = 4},
	{.clk_name = "clk_isp_mcu_func_ini",
	.rate = {1190400000},
	.exp_rate = {1190400000},
	.rate_num = 1},
	{.clk_name = "clk_venc_core",
	.rate = {1190400000, 729600000, 334233600, 167116800},
	.exp_rate = {1190400000, 729600000, 334233600, 167116800},
	.rate_num = 4},
	{.clk_name = "clk_media2_noc_data_ini",
	.rate = {729600000, 557060000, 364800000, 238738286},
	.exp_rate = {729600000, 557060000, 364800000, 238738286},
	.rate_num = 4},
	{.clk_name = "clk_media2_noc_cfg",
	.rate = {238738286, 198400000, 139264000, 119369143},
	.exp_rate = {238738286, 198400000, 139264000, 119369142},
	.rate_num = 4},
	{.clk_name = "clk_media2_hpm",
	.rate = {38400000},
	.exp_rate = {38400000},
	.rate_num = 1},
};


static struct clk_traverse g_clk_traverse_group[] = {
	{XR_CLK_CRGCTRL,     peri_crg_traverse,   NULL,  ARRAY_SIZE(peri_crg_traverse)},
	{XR_CLK_HSIF1CRG,    hss1_crg_traverse,   NULL,  ARRAY_SIZE(hss1_crg_traverse)},
	{XR_CLK_HSIF2CRG,    hss2_crg_traverse,   NULL,  ARRAY_SIZE(hss2_crg_traverse)},
	{XR_CLK_MEDIA1CRG,   media1_crg_traverse, NULL,  ARRAY_SIZE(media1_crg_traverse)},
	{XR_CLK_MEDIA2CRG,   media2_crg_traverse, NULL,  ARRAY_SIZE(media2_crg_traverse)},
};

struct clk_traverse *get_clk_traverse_group(void)
{
	return &g_clk_traverse_group[0];
}
EXPORT_SYMBOL_GPL(get_clk_traverse_group);

unsigned int get_clk_traverse_group_num(void)
{
	return ARRAY_SIZE(g_clk_traverse_group);
}
EXPORT_SYMBOL_GPL(get_clk_traverse_group_num);

static struct media_bus media1_bus_cfg[] = {
	{.clk_name = "clk_media1_noc_data",
	.rate = {960000000, 595200000, 417792000, 208896000}},
	{.clk_name = "pclk_media1_sys_cfg",
	.rate = {238738285, 185685333, 119369142, 87956210}},
};

static struct media_bus media2_bus_cfg[] = {
	{.clk_name = "clk_media2_noc_data_ini",
	.rate = {729600000, 557056000, 364800000, 238738286}},
	{.clk_name = "clk_media2_noc_cfg",
	.rate = {238738286, 198400000, 139264000, 119369142}},
};

static struct dvfs_check media1_crg_dvfs[] = {
	{.clk_name = "clk_dpu_veu",
	.rate = {835584000, 557060000, 417792000, 208896000},
	.exp_rate = {835584000, 557056000, 417792000, 208896000},
	.exp_dvs_val = {4, 3, 2, 1},
	.exp_pmu_val = {0x78, 0x64, 0x50, 0x46},
	.dev_id = XR_VEU_DVS_CFG,
	.dvs_cfg = {4, 3, 2, 1},
	.bus_cfg = media1_bus_cfg,
	.bus_num = 2,
	.rate_num = 4},
	{.clk_name = "clk_vdec_core",
	.rate = {960000000, 595200000, 238740000, 139264000},
	.exp_rate = {960000000, 595200000, 238738285, 139264000},
	.exp_dvs_val = {4, 3, 2, 1},
	.exp_pmu_val = {0x78, 0x64, 0x50, 0x46},
	.dev_id = XR_VDEC_DVS_CFG,
	.dvs_cfg = {4, 3, 2, 1},
	.bus_cfg = media1_bus_cfg,
	.bus_num = 2,
	.rate_num = 4},
};

static struct dvfs_check media2_crg_dvfs[] = {
	{.clk_name = "clk_isp_func1_ini",
	.rate = {729600000, 595200000, 557056000, 396800000},
	.exp_rate = {729600000, 595200000, 557056000, 396800000},
	.exp_dvs_val = {4, 3, 2, 1},
	.exp_pmu_val = {0x78, 0x64, 0x50, 0x46},
	.dev_id = XR_ISP_DVS_CFG,
	.bus_cfg = media2_bus_cfg,
	.bus_num = 2,
	.rate_num = 4},
	{.clk_name = "clk_isp_func2_ini",
	.rate = {729600000, 595200000, 396800000, 278530000},
	.exp_rate = {729600000, 595200000, 396800000, 278528000},
	.exp_dvs_val = {4, 3, 2, 1},
	.exp_pmu_val = {0x78, 0x64, 0x50, 0x46},
	.dev_id = XR_ISP_DVS_CFG,
	.dvs_cfg = {4, 3, 2, 1},
	.bus_cfg = media2_bus_cfg,
	.bus_num = 2,
	.rate_num = 4},
	{.clk_name = "clk_isp_func3_ini",
	.rate = {729600000, 595200000, 396800000, 278530000},
	.exp_rate = {729600000, 595200000, 396800000, 278528000},
	.exp_dvs_val = {4, 3, 2, 1},
	.exp_pmu_val = {0x78, 0x64, 0x50, 0x46},
	.dev_id = XR_ISP_DVS_CFG,
	.dvs_cfg = {4, 3, 2, 1},
	.bus_cfg = media2_bus_cfg,
	.bus_num = 2,
	.rate_num = 4},
	{.clk_name = "clk_venc_core",
	.rate = {1190400000, 729600000, 334233600, 167116800},
	.exp_rate = {1190400000, 729600000, 334233600, 167116800},
	.exp_dvs_val = {4, 3, 2, 1},
	.exp_pmu_val = {0x78, 0x64, 0x50, 0x46},
	.dev_id = XR_VENC_DVS_CFG,
	.dvs_cfg = {4, 3, 2, 1},
	.bus_cfg = media2_bus_cfg,
	.bus_num = 2,
	.rate_num = 4},
};

static struct clk_traverse g_clk_dvfs_group[] = {
	{XR_CLK_MEDIA1CRG, NULL,  media1_crg_dvfs,   2},
	{XR_CLK_MEDIA2CRG, NULL,  media2_crg_dvfs,   4},
};

struct clk_traverse *get_clk_dvfs_group(void)
{
	return &g_clk_dvfs_group[0];
}
EXPORT_SYMBOL_GPL(get_clk_dvfs_group);

unsigned int get_clk_dvfs_group_num(void)
{
	return ARRAY_SIZE(g_clk_dvfs_group);
}
EXPORT_SYMBOL_GPL(get_clk_dvfs_group_num);

static int __dvs_vote_check(unsigned int dev_id, uint8_t data)
{
	unsigned int val, base;

	if (dev_id > XR_MEDIA_DVS_CFG)
		base = XR_CLK_DVSPERI;
	else
		base = XR_CLK_DVSMEDIA;

	/* check dvs vote */
	val = readl(get_xr_clk_base(base) + DVS_SOFT_VOTE_OFFSET(dev_id)) & 0xff;
	if (val != data) {
		clkerr("[%u] dvs set:%u actual:%u!\n", dev_id, data, val);
		return -EINVAL;
	}

	return 0;
}

int dvs_vote_check(unsigned int dev_id, uint8_t data, uint8_t exp_val)
{
	unsigned int val;
	int ret1 = 0, ret2, ret3;

	if (dev_id > XR_MAX_DVS_CFG) {
		clkerr("dev_id %u invalid!\n", dev_id);
		return -EINVAL;
	}

	dev_id--;

	/* check actrl vote */
	val = readl(get_xr_clk_base(XR_CLK_LPISACTRLCRG) + 0x1fb0);
	val = (val >> (dev_id * 3)) & 0x7;
	if (val != data) {
		clkerr("[%u] actrl set:%u actual:%u!\n", dev_id, data, val);
		ret1 = -EINVAL;
	}

	ret2 = __dvs_vote_check(dev_id, data);

	/* check pmic vote */
	ret3 = xr_pmic_sec_reg_read(0xE, CBUCK_VR_CTRL_SW_BUCK4_VSET, &val);
	if (ret3 || val != exp_val)
		clkerr("[%u] pmic set:0x%x actual:0x%x!\n", dev_id, exp_val, val);

	return ret1 + ret2 + ret3;
}
EXPORT_SYMBOL_GPL(dvs_vote_check);
