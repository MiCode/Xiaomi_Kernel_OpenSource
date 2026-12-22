// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2020 MediaTek Inc.
 */

#define pr_fmt(fmt) KBUILD_MODNAME "@(%s:%d) " fmt, __func__, __LINE__

#include <linux/gpio/consumer.h>
#include <linux/of_device.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/pinctrl/consumer.h>
#include <linux/platform_device.h>

#include "connv3_hw.h"
#include "connv3_pinctrl_mng.h"

#include "consys_reg_util.h"

/*
 * NOTE: f1 use MPMIC for ext32k clock clk_32k_o2.
 * #define CONNSYS_PIN_NAME_EXT_32K_EN_DEFAULT	"connsys-pin-ext32k-en-default"
 * #define CONNSYS_PIN_NAME_EXT_32K_EN_SET		"connsys-pin-ext32k-en-set"
 * #define CONNSYS_PIN_NAME_EXT_32K_EN_CLR		"connsys-pin-ext32k-en-clr"
 */

/*
 * NOTE: f1 uart for sensorhub is configured by scp owner
 * #define CONNSYS_PIN_NAME_UART_INIT		"connsys-combo-gpio-init"
 * #define CONNSYS_PIN_NAME_UART_PRE_ON		"connsys-combo-gpio-pre-on"
 * #define CONNSYS_PIN_NAME_UART_ON		"connsys-combo-gpio-on"
 */

#define CONNSYS_PIN_NAME_DFD_INIT	"connsys-pin-dfd-init"
#define CONNSYS_PIN_NAME_DFD_TRIGGER	"connsys-pin-dfd-trigger"
#define CONNSYS_PIN_NAME_DFD_DONE	"connsys-pin-dfd-release"

static struct clk *g_clk_32k_o2;
static struct pinctrl *g_pinctrl_ptr = NULL;
static int fmd_flag = false;
static struct pinctrl_state *g_dfd_init = NULL;
static struct pinctrl_state *g_dfd_trigger = NULL;
static struct pinctrl_state *g_dfd_done = NULL;
static bool g_dfd_init_done = false;

/*******************************************************************************
*                  F U N C T I O N   D E C L A R A T I O N S
********************************************************************************
*/
static int connv3_plt_pinctrl_init_(struct platform_device *pdev);
static int connv3_plt_pinctrl_deinit_(void);
static int connv3_plt_pinctrl_setup_pre_(void);
static int connv3_plt_pinctrl_setup_done_(void);
static int connv3_plt_pinctrl_remove_(void);
static int connv3_plt_pinctrl_ext_32k_ctrl_(bool on);
static int connv3_plt_pinctrl_fmd_setting_(u32 enable);
int connv3_plt_pinctrl_dfd_trigger_(bool enable);

const struct connv3_platform_pinctrl_ops g_connv3_platform_pinctrl_ops_mt6653 = {
	.pinctrl_init = connv3_plt_pinctrl_init_,
	.pinctrl_deinit = connv3_plt_pinctrl_deinit_,
	.pinctrl_setup_pre = connv3_plt_pinctrl_setup_pre_,
	.pinctrl_setup_done = connv3_plt_pinctrl_setup_done_,
	.pinctrl_remove = connv3_plt_pinctrl_remove_,
	.pinctrl_ext_32k_ctrl = connv3_plt_pinctrl_ext_32k_ctrl_,
	.pinctrl_fmd_setting = connv3_plt_pinctrl_fmd_setting_,
	.pinctrl_dfd_trigger = connv3_plt_pinctrl_dfd_trigger_,
};

int connv3_plt_pinctrl_dfd_trigger_(bool enable)
{
	int ret;

	/* enable == 1: PU DFD pin
	 * enable == 0: PD DFD pin
	 */
	if (!g_dfd_init_done) {
		pr_notice("[%s] not init, returned\n", __func__);
		return -1;
	}

	if (enable) {
		ret = pinctrl_select_state(g_pinctrl_ptr, g_dfd_trigger);
		mdelay(30);
	} else {
		ret = pinctrl_select_state(g_pinctrl_ptr, g_dfd_done);
	}

	if (ret)
		pr_notice("[%s] enable=[%d] error, ret = %d\n", __func__, enable, ret);
	else
		pr_info("[%s] enable=[%d] done\n", __func__, enable);

	return ret;
}

static int connv3_plt_pinctrl_initial_state(void)
{
	return 0;
}

static int connv3_plt_pinctrl_init_(struct platform_device *pdev)
{
	int ret;

	g_clk_32k_o2 = devm_clk_get(&pdev->dev, "clk_32k_o2");
	g_pinctrl_ptr = devm_pinctrl_get(&pdev->dev);

	if (IS_ERR_OR_NULL(g_clk_32k_o2) || IS_ERR_OR_NULL(g_pinctrl_ptr)) {
		pr_err("[%s] fail to get g_clk_32k_o2 clk or pinctrl", __func__);
		return -1;
	}

	g_dfd_init = pinctrl_lookup_state(
			g_pinctrl_ptr, CONNSYS_PIN_NAME_DFD_INIT);
	g_dfd_trigger = pinctrl_lookup_state(
			g_pinctrl_ptr, CONNSYS_PIN_NAME_DFD_TRIGGER);
	g_dfd_done = pinctrl_lookup_state(
			g_pinctrl_ptr, CONNSYS_PIN_NAME_DFD_DONE);
	if (IS_ERR_OR_NULL(g_dfd_init) ||
		IS_ERR_OR_NULL(g_dfd_trigger) ||
		IS_ERR_OR_NULL(g_dfd_done))
		pr_notice("[%s] get dfd gpio fail: [%p][%p][%p]\n",
			__func__, g_dfd_init, g_dfd_trigger, g_dfd_done);
	else {
		g_dfd_init_done = true;
		ret = pinctrl_select_state(g_pinctrl_ptr, g_dfd_init);
		if (ret)
			pr_notice("[%s] g_dfd_init fail, ret = %d\n", __func__, ret);
	}

	return 0;
}

static int connv3_plt_pinctrl_deinit_(void)
{
	pr_info("[%s] do nothing", __func__);

	return 0;
}

static int connv3_plt_pinctrl_setup_pre_(void)
{
	pr_info("[%s] do nothing", __func__);

	return 0;
}

static int connv3_plt_pinctrl_setup_done_(void)
{
	pr_info("[%s] do nothing", __func__);

	return 0;
}

static int connv3_plt_pinctrl_remove_(void)
{
	connv3_plt_pinctrl_initial_state();
	return 0;
}
static int connv3_plt_pinctrl_fmd_setting_(u32 enable) {
	fmd_flag = true;
	return 0;
}
static int connv3_plt_pinctrl_ext_32k_ctrl_(bool on)
{
	int ret = 0;

	static enum {CLK_OFF, CLK_ON} clk = CLK_OFF;

	if (IS_ERR_OR_NULL(g_clk_32k_o2)) {
		pr_info("%s: no ext32k g_clk_32k_o2 configured\n", __func__);
		return 0;
	}

	if (on) {
		if (clk == CLK_ON) {
			pr_info("%s: pmic clk_32k_o2 already ON\n", __func__);
			goto exit;
		}
		ret = clk_prepare_enable(g_clk_32k_o2);
		if (!ret)
			clk = CLK_ON;
	} else {
		if (fmd_flag == true) {
			pr_info("%s[%d] Don't turn off PMIC_EN0 in co-clock FMD device\n", __func__, __LINE__);
			return 0;
		}
          	if (clk == CLK_OFF) {
			pr_info("%s: pmic clk_32k_o2 already OFF\n", __func__);
			goto exit;
		}
		clk_disable_unprepare(g_clk_32k_o2);
		clk = CLK_OFF;
		mdelay(1);
	}
	pr_info("[%s][%s] ext32k control: ret=[%d]",
			__func__, on ? "ON" : "OFF", ret);
exit:
	return ret;
}
