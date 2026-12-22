// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2021 MediaTek Inc.
 */

#define pr_fmt(fmt) KBUILD_MODNAME "@(%s:%d) " fmt, __func__, __LINE__

#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/math64.h>
#include <linux/of.h>
#include <linux/types.h>
#include <linux/pm_runtime.h>

#include "osal.h"
#include "connv3_hw.h"
#include "coredump/connv3_dump_mng.h"

/*******************************************************************************
*                         C O M P I L E R   F L A G S
********************************************************************************
*/

/*******************************************************************************
*                                 M A C R O S
********************************************************************************
*/
#define PLATFORM_SOC_CHIP		0x6991
#define CONN_HW_VER			0x6653
#define CONN_ADIE_ID			0x6653

#define MT6653_PLAT_CUSTOM_DATA_SIZE	4
/*******************************************************************************
*                    E X T E R N A L   R E F E R E N C E S
********************************************************************************
*/

extern struct platform_device *g_connv3_pdev;

/*******************************************************************************
*                              C O N S T A N T S
********************************************************************************
*/

/*******************************************************************************
*                             D A T A   T Y P E S
********************************************************************************
*/

static u32 g_custom_data_size = 0;
static u8 g_custom_param[MT6653_PLAT_CUSTOM_DATA_SIZE] = {0};
static bool g_is_co_clock = true;

/*******************************************************************************
*                  F U N C T I O N   D E C L A R A T I O N S
********************************************************************************
*/

static u32 connv3_soc_get_chipid_(void);
static u32 connv3_get_adie_chipid_(void);
static u32 connv3_reset_type_support_(void);
static u8 * connv3_get_custom_option_(u32 *size);
static u32 connv3_clk_init_(
	struct platform_device *pdev,
	struct connv3_dev_cb *dev_cb);
static u32 connv3_check_clock_status_(void);


/*******************************************************************************
*                            P U B L I C   D A T A
********************************************************************************
*/

struct connv3_hw_ops_struct g_connv3_hw_ops_mt6653 = {
	.connsys_plt_clk_init = connv3_clk_init_,
	.connsys_plt_get_chipid = connv3_soc_get_chipid_,
	.connsys_plt_get_adie_chipid = connv3_get_adie_chipid_,
	.connsys_plt_reset_type_support = connv3_reset_type_support_,
	.connsys_plt_get_custom_option = connv3_get_custom_option_,
	.connsys_plt_check_status = connv3_check_clock_status_,
};

const struct connv3_coredump_platform_ops g_connv3_dump_ops_mt6653 = {
	.connv3_dump_plt_get_chipid = connv3_get_adie_chipid_,
};

extern struct connv3_platform_pmic_ops g_connv3_platform_pmic_ops_mt6653;
extern struct connv3_platform_pinctrl_ops g_connv3_platform_pinctrl_ops_mt6653;
extern const struct connv3_platform_dbg_ops g_connv3_hw_dbg_mt6653;

const struct connv3_plat_data g_connv3_mt6653_plat_data = {
	.chip_id = PLATFORM_SOC_CHIP,
	.consys_hw_version = CONN_HW_VER,
	.hw_ops = &g_connv3_hw_ops_mt6653,
	.platform_pmic_ops = &g_connv3_platform_pmic_ops_mt6653,
	.platform_pinctrl_ops = &g_connv3_platform_pinctrl_ops_mt6653,
	.platform_coredump_ops = &g_connv3_dump_ops_mt6653,
	.platform_dbg_ops = &g_connv3_hw_dbg_mt6653,
};

static u32 connv3_soc_get_chipid_(void)
{
	return PLATFORM_SOC_CHIP;
}

static u32 connv3_get_adie_chipid_(void)
{
	return CONN_ADIE_ID;
}

static u32 connv3_reset_type_support_(void)
{
	return 1;
}

static u32 connv3_clk_init_(
	struct platform_device *pdev,
	struct connv3_dev_cb *dev_cb)
{
	int ret;
	u32 value;

	ret = of_property_read_u32(pdev->dev.of_node, "co-clock", &value);
	if (ret)
		pr_notice("[%s] read co_clock prop fail\n", __func__);
	else
		g_is_co_clock = (bool)value;
	pr_info("[%s] g_is_co_clock=%d\n", __func__, value);

	return 0;
}

static u32 connv3_check_clock_status_(void)
{
	pr_info("[%s] CFG_CONNINFRA_EAP_COCLOCK not support\n", __func__);
	return 0;
}

static u8 * connv3_get_custom_option_(u32 *size)
{
	static bool is_init = false;
	static u16 ext_32K_ticks = 0;
	static u16 pmic_uvlo_level = 0; /* 0: skip, 1: 2.0V, 2: 2.1V, 3: 2.2V */
	static u16 pmic_rising_uvlo_level = 0; /* 0: skip, 1: 2.6V, 2: 2.7V */

	u32 value;
	int ret;

	if (!is_init) {
		ret = of_property_read_u32(g_connv3_pdev->dev.of_node, "ext-32k-ticks", &value);
		if (ret)
			pr_notice("[%s] read co_clock prop fail\n", __func__);
		else
			ext_32K_ticks = (u16)value;

		ret = of_property_read_u32(g_connv3_pdev->dev.of_node, "pmic-uvlo-level", &value);
		if (ret)
			pr_notice("[%s] use default PMIC UVLO level\n", __func__);
		else
			pmic_uvlo_level = (u16)value;

		ret = of_property_read_u32(g_connv3_pdev->dev.of_node, "pmic-rising-uvlo-level", &value);
		if (ret)
			pr_notice("[%s] use default PMIC rising-UVLO level\n", __func__);
		else
			pmic_rising_uvlo_level = (u16)value;

		/* Copy data to array */
		memcpy(g_custom_param, &ext_32K_ticks, 2);
		g_custom_param[2] = g_is_co_clock;
		/* g_custom_param[2] bit[2:3] */
		if (pmic_uvlo_level)
			g_custom_param[2] |= ((pmic_uvlo_level & 0x3) << 2);
		/* g_custom_param[3] bit[4:6] */
		if (pmic_rising_uvlo_level)
			g_custom_param[2] |= ((pmic_rising_uvlo_level & 0x7) << 4);
		g_custom_data_size = MT6653_PLAT_CUSTOM_DATA_SIZE; /* one byte as reserved. */

		is_init = true;
	}

	if (size == NULL) {
		pr_notice("[%s] input error, size == NULL\n", __func__);
		return NULL;
	}

	*size = g_custom_data_size;
	pr_info("[%s] data size = %d data=[0x%x 0x%x 0x%x 0x%x]\n",
		__func__, *size,
		g_custom_param[0], g_custom_param[1], g_custom_param[2], g_custom_param[3]);
	return g_custom_param;
}
