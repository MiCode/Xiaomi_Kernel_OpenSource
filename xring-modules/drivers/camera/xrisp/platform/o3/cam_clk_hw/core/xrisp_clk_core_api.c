// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "clk", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "clk", __func__, __LINE__

#include <linux/module.h>
#include <linux/err.h>
#include "xrisp_clk_core.h"
#include "xrisp_clk_core_hw.h"
#include "xrisp_clk_api.h"
#include "xrisp_log.h"

#define CLK_ISP_MCU_CPU_DEINIT_RATE 26112000
#define CLK_ISP_CRG_DEINIT_RATE 26112000
#define CLK_XRISP_PERI_I2C_RATE 50641455
#define CLK_XRISP_PERI_I3C_RATE 128551385

static unsigned int mcu_rate_array[XRISP_MCU_CLK_RATE_MAX] = {
	[XRISP_MCU_CLK_RATE_1190M] = 1190400000,
	[XRISP_MCU_CLK_RATE_960M] = 960000000,
};

static unsigned int crg_rate_array[XRISP_CLK_RATE_MAX][3] = {
	[XRISP_CLK_RATE_080V] = {729600000, 729600000, 729600000},
	[XRISP_CLK_RATE_070V] = {595200000, 595200000, 595200000},
	[XRISP_CLK_RATE_060V] = {557056000, 396800000, 396800000},
	[XRISP_CLK_RATE_055V] = {396800000, 278530000, 278530000},
};

static unsigned int peri_clk_array[XRISP_CLK_PERI_CLK_MAX][3] = {
	[XRISP_CLK_I2C_15] = {PCLK_I2C15, CLK_I2C15, CLK_XRISP_PERI_I2C_RATE},
	[XRISP_CLK_I2C_16] = {PCLK_I2C16, CLK_I2C16, CLK_XRISP_PERI_I2C_RATE},
	[XRISP_CLK_I2C_18] = {PCLK_I2C18, CLK_I2C18, CLK_XRISP_PERI_I2C_RATE},
	[XRISP_CLK_I2C_19] = {PCLK_I2C19, CLK_I2C19, CLK_XRISP_PERI_I2C_RATE},
	[XRISP_CLK_I3C_2] = {PCLK_I3C2, CLK_I3C2, CLK_XRISP_PERI_I3C_RATE},
	[XRISP_CLK_I3C_3] = {PCLK_I3C3, CLK_I3C3, CLK_XRISP_PERI_I3C_RATE},
	[XRISP_CLK_I3C_4] = {PCLK_I3C4, CLK_I3C4, CLK_XRISP_PERI_I3C_RATE},

};

int xrisp_crg_clk_enable_init_rate(int rate_index)
{
	int ret = 0;
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_CRG_CLK];
	uint64_t mask = (1LL << CLK_ISP_CRG_OUT_MAX) - 1;

	mask &= ~(1LL << CLK_ISP_NOC_CFG | 1LL << CLK_ISP_MCU_NOC_CFG);

	if (rate_index < XRISP_CLK_RATE_080V || rate_index >= XRISP_CLK_RATE_MAX) {
		XRISP_PR_ERROR("rate_index = %d is invalid", rate_index);
		return -EINVAL;
	}

	ret = xrisp_clk_enable(clk_data, mask);
	if (ret) {
		XRISP_PR_ERROR("xrisp_crg_clk_enable fail, ret = %d", ret);
		return ret;
	}

	ret = xrisp_clk_set_rate(clk_data, CLK_ISP2CSI_FE, crg_rate_array[rate_index][0]);
	if (ret) {
		XRISP_PR_ERROR("xrisp clk set func1 rate fail, ret = %d", ret);
		return ret;
	}
	ret = xrisp_clk_set_rate(clk_data, CLK_ISP_BE, crg_rate_array[rate_index][1]);
	if (ret) {
		XRISP_PR_ERROR("xrisp clk set func2 rate fail, ret = %d", ret);
		return ret;
	}
	ret = xrisp_clk_set_rate(clk_data, CLK_ISP_CVE_LA, crg_rate_array[rate_index][2]);
	if (ret) {
		XRISP_PR_ERROR("xrisp clk set func3 rate fail, ret = %d", ret);
		return ret;
	}
	return ret;
}
int xrisp_crg_clk_set_rate(int rate_index)
{
	int ret = 0;
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_CRG_CLK];

	if (rate_index < XRISP_CLK_RATE_080V || rate_index >= XRISP_CLK_RATE_MAX) {
		XRISP_PR_ERROR("rate_index = %d is invalid", rate_index);
		return -EINVAL;
	}

	ret = xrisp_clk_set_rate(clk_data, CLK_ISP2CSI_FE, crg_rate_array[rate_index][0]);
	if (ret) {
		XRISP_PR_ERROR("xrisp clk set func1 rate fail, ret = %d", ret);
		return ret;
	}
	ret = xrisp_clk_set_rate(clk_data, CLK_ISP_BE, crg_rate_array[rate_index][1]);
	if (ret) {
		XRISP_PR_ERROR("xrisp clk set func2 rate fail, ret = %d", ret);
		return ret;
	}
	ret = xrisp_clk_set_rate(clk_data, CLK_ISP_CVE_LA, crg_rate_array[rate_index][2]);
	if (ret) {
		XRISP_PR_ERROR("xrisp clk set func3 rate fail, ret = %d", ret);
		return ret;
	}
	return 0;
}
void xrisp_crg_clk_disable(void)
{
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_CRG_CLK];
	uint64_t mask = (1LL << CLK_ISP_CRG_OUT_MAX) - 1;

	mask &= ~(1LL << CLK_ISP_NOC_CFG | 1LL << CLK_ISP_MCU_NOC_CFG);

	xrisp_clk_disable(clk_data, mask);
}
void xrisp_crg_clk_deinit(void)
{
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_CRG_CLK];

	xrisp_clk_set_rate(clk_data, CLK_ISP2CSI_FE, CLK_ISP_CRG_DEINIT_RATE);
	xrisp_clk_set_rate(clk_data, CLK_ISP_BE, CLK_ISP_CRG_DEINIT_RATE);
	xrisp_clk_set_rate(clk_data, CLK_ISP_CVE_LA, CLK_ISP_CRG_DEINIT_RATE);
}
int xrisp_mcu_clk_enable_init_rate(int rate_index)
{
	int ret = 0;
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_MCU_CLK];
	uint64_t mask = (1LL << CLK_ISP_MCU_OUT_MAX) - 1;

	if (rate_index < XRISP_MCU_CLK_RATE_1190M || rate_index >= XRISP_MCU_CLK_RATE_MAX) {
		XRISP_PR_ERROR("rate_index = %d is invalid", rate_index);
		return -EINVAL;
	}

	ret = xrisp_clk_enable(clk_data, mask);
	if (ret) {
		XRISP_PR_ERROR("xrisp_mcu_clk_enable fail, ret = %d", ret);
		return ret;
	}

	ret = xrisp_clk_set_rate(clk_data, CLK_ISP_MCU_CPU, mcu_rate_array[rate_index]);
	if (ret) {
		XRISP_PR_ERROR("xrisp_clk_set_rate fail, ret = %d", ret);
		return ret;
	}
	return ret;
}
int xrisp_mcu_clk_set_rate(int rate_index)
{
	int ret = 0;
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_MCU_CLK];

	if (rate_index < XRISP_MCU_CLK_RATE_1190M || rate_index >= XRISP_MCU_CLK_RATE_MAX) {
		XRISP_PR_ERROR("rate_index = %d is invalid", rate_index);
		return -EINVAL;
	}

	ret = xrisp_clk_set_rate(clk_data, CLK_ISP_MCU_CPU, mcu_rate_array[rate_index]);
	if (ret) {
		XRISP_PR_ERROR("xrisp_clk_set_rate_by_mask fail, ret = %d", ret);
		return ret;
	}
	return ret;
}
void xrisp_mcu_clk_disable(void)
{
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_MCU_CLK];
	uint64_t mask = (1LL << CLK_ISP_MCU_OUT_MAX) - 1;

	xrisp_clk_disable(clk_data, mask);
}
void xrisp_mcu_clk_deinit(void)
{
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_MCU_CLK];

	xrisp_clk_deinit_clk(clk_data, CLK_ISP_MCU_CPU, CLK_ISP_MCU_CPU_DEINIT_RATE);
}

int xrisp_peri_clk_enable_init_rate(int clk_id)
{
	int ret = 0;
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_PERI_CLK];
	int plck_index;
	int clk_index;
	uint64_t mask;
	int rate;

	if (clk_id < 0 || clk_id >= XRISP_CLK_PERI_CLK_MAX) {
		XRISP_PR_ERROR("clk_id = %d is invalid", clk_id);
		return -EINVAL;
	}

	plck_index = peri_clk_array[clk_id][0];
	clk_index = peri_clk_array[clk_id][1];
	mask = (1LL << plck_index) | (1LL << clk_index);
	rate = peri_clk_array[clk_id][2];

	ret = xrisp_clk_set_rate(clk_data, clk_index, rate);
	if (ret) {
		XRISP_PR_ERROR("xrisp peri clk set rate fail, ret = %d", ret);
		return ret;
	}

	ret = xrisp_clk_enable(clk_data, mask);
	if (ret) {
		XRISP_PR_ERROR("xrisp_peri_clk_enable fail, ret = %d", ret);
		return ret;
	}

	return ret;
}

void xrisp_peri_clk_disable(int clk_id)
{
	struct xrisp_clk_data *clk_data = &xrisp_clk_priv_p[XRISP_PERI_CLK];
	int plck_index;
	int clk_index;
	uint64_t mask;

	if (clk_id < 0 || clk_id >= XRISP_CLK_PERI_CLK_MAX) {
		XRISP_PR_ERROR("clk_id = %d is invalid", clk_id);
		return;
	}

	plck_index = peri_clk_array[clk_id][0];
	clk_index = peri_clk_array[clk_id][1];
	mask = (1LL << plck_index) | (1LL << clk_index);

	xrisp_clk_disable(clk_data, mask);
}
