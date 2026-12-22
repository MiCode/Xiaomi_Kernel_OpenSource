// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/reset-controller.h>
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/mod_devicetable.h>
#include <dt-bindings/xring/platform-specific/hss2_sub_crg.h>
#include <dt-bindings/xring/platform-specific/peri_crg.h>
#include <dt-bindings/xring/platform-specific/lpis_crg.h>
#include <dt-bindings/xring/platform-specific/lms_crg.h>
#include <dt-bindings/xring/platform-specific/xr_reset_resource.h>
#include "xr_reset_internal.h"

/* PERI Reset */
#define PERI_RST_OFF(n)         PERI_CRG_RST##n##_SET
#define PERI_RST_SFT(n, field)  PERI_CRG_RST##n##_SET_IP_##field##_N_SHIFT
#define PERI_RST_INIT(name, secured, n, field) \
		{#name, secured, PERI_RST_OFF(n), PERI_RST_SFT(n, field)}

static const struct xr_reset_config peri_resets[] = {
	[XR_PERI_PRST_SPINLOCK]  = PERI_RST_INIT(prst_peri_spinlock, false, 0, PRST_PERI_SPINLOCK),
	[XR_PERI_PRST_TIMER_NS]  = PERI_RST_INIT(prst_peri_timer_ns, false, 0, PRST_PERI_TIMER_NS),
	[XR_PERI_RST_TIMER0]     = PERI_RST_INIT(rst_peri_timer0, false, 0, RST_PERI_TIMER0),
	[XR_PERI_RST_TIMER1]     = PERI_RST_INIT(rst_peri_timer1, false, 0, RST_PERI_TIMER1),
	[XR_PERI_RST_TIMER2]     = PERI_RST_INIT(rst_peri_timer2, false, 0, RST_PERI_TIMER2),
	[XR_PERI_RST_TIMER3]     = PERI_RST_INIT(rst_peri_timer3, false, 0, RST_PERI_TIMER3),

	[XR_PERI_PRST_I2C0]      = PERI_RST_INIT(prst_i2c0, false, 2, PRST_I2C0),
	[XR_PERI_PRST_I2C1]      = PERI_RST_INIT(prst_i2c1, false, 2, PRST_I2C1),
	[XR_PERI_PRST_I2C2]      = PERI_RST_INIT(prst_i2c2, false, 2, PRST_I2C2),
	[XR_PERI_PRST_I2C3]      = PERI_RST_INIT(prst_i2c3, false, 2, PRST_I2C3),
	[XR_PERI_PRST_I2C4]      = PERI_RST_INIT(prst_i2c4, false, 2, PRST_I2C4),
	[XR_PERI_PRST_I2C5]      = PERI_RST_INIT(prst_i2c5, false, 2, PRST_I2C5),
	[XR_PERI_PRST_I2C6]      = PERI_RST_INIT(prst_i2c6, false, 2, PRST_I2C6),
	[XR_PERI_PRST_I2C7]      = PERI_RST_INIT(prst_i2c7, false, 2, PRST_I2C7),
	[XR_PERI_PRST_I2C8]      = PERI_RST_INIT(prst_i2c8, false, 2, PRST_I2C8),
	[XR_PERI_PRST_I2C9]      = PERI_RST_INIT(prst_i2c9, false, 2, PRST_I2C9),
	[XR_PERI_PRST_I2C11]     = PERI_RST_INIT(prst_i2c11, false, 2, PRST_I2C11),
	[XR_PERI_PRST_I2C12]     = PERI_RST_INIT(prst_i2c12, false, 2, PRST_I2C12),
	[XR_PERI_PRST_I2C13]     = PERI_RST_INIT(prst_i2c13, false, 2, PRST_I2C13),
	[XR_PERI_PRST_I2C14]     = PERI_RST_INIT(prst_i2c14, false, 2, PRST_I2C14),
	[XR_PERI_PRST_I2C15]     = PERI_RST_INIT(prst_i2c15, false, 2, PRST_I2C15),
	[XR_PERI_PRST_I2C16]     = PERI_RST_INIT(prst_i2c16, false, 2, PRST_I2C16),
	[XR_PERI_PRST_I2C17]     = PERI_RST_INIT(prst_i2c17, false, 2, PRST_I2C17),
	[XR_PERI_PRST_I2C18]     = PERI_RST_INIT(prst_i2c18, false, 2, PRST_I2C18),
	[XR_PERI_PRST_I2C19]     = PERI_RST_INIT(prst_i2c19, false, 2, PRST_I2C19),
	[XR_PERI_RST_I2C0]       = PERI_RST_INIT(rst_i2c0, false, 1, RST_I2C0),
	[XR_PERI_RST_I2C1]       = PERI_RST_INIT(rst_i2c1, false, 1, RST_I2C1),
	[XR_PERI_RST_I2C2]       = PERI_RST_INIT(rst_i2c2, false, 1, RST_I2C2),
	[XR_PERI_RST_I2C3]       = PERI_RST_INIT(rst_i2c3, false, 1, RST_I2C3),
	[XR_PERI_RST_I2C4]       = PERI_RST_INIT(rst_i2c4, false, 1, RST_I2C4),
	[XR_PERI_RST_I2C5]       = PERI_RST_INIT(rst_i2c5, false, 1, RST_I2C5),
	[XR_PERI_RST_I2C6]       = PERI_RST_INIT(rst_i2c6, false, 1, RST_I2C6),
	[XR_PERI_RST_I2C7]       = PERI_RST_INIT(rst_i2c7, false, 1, RST_I2C7),
	[XR_PERI_RST_I2C8]       = PERI_RST_INIT(rst_i2c8, false, 1, RST_I2C8),
	[XR_PERI_RST_I2C9]       = PERI_RST_INIT(rst_i2c9, false, 1, RST_I2C9),
	[XR_PERI_RST_I2C11]      = PERI_RST_INIT(rst_i2c11, false, 1, RST_I2C11),
	[XR_PERI_RST_I2C12]      = PERI_RST_INIT(rst_i2c12, false, 1, RST_I2C12),
	[XR_PERI_RST_I2C13]      = PERI_RST_INIT(rst_i2c13, false, 1, RST_I2C13),
	[XR_PERI_RST_I2C14]      = PERI_RST_INIT(rst_i2c14, false, 1, RST_I2C14),
	[XR_PERI_RST_I2C15]      = PERI_RST_INIT(rst_i2c15, false, 1, RST_I2C15),
	[XR_PERI_RST_I2C16]      = PERI_RST_INIT(rst_i2c16, false, 1, RST_I2C16),
	[XR_PERI_RST_I2C17]      = PERI_RST_INIT(rst_i2c17, false, 1, RST_I2C17),
	[XR_PERI_RST_I2C18]      = PERI_RST_INIT(rst_i2c18, false, 1, RST_I2C18),
	[XR_PERI_RST_I2C19]      = PERI_RST_INIT(rst_i2c19, false, 1, RST_I2C19),

	/* secure */
	[XR_PERI_PRST_I2C10]     = PERI_RST_INIT(prst_i2c10, true, 4, PRST_I2C10),
	[XR_PERI_RST_I2C10]      = PERI_RST_INIT(rst_i2c10, true, 4, RST_I2C10),

	[XR_PERI_RST_DMA0]       = PERI_RST_INIT(rst_dma0, false, 3, RST_DMA0),
	[XR_PERI_RST_DMA1]       = PERI_RST_INIT(rst_dma1, false, 3, RST_DMA1),
	[XR_PERI_RST_DMA0_TPC]   = PERI_RST_INIT(rst_dma0_tpc, false, 3, RST_DMA0_TPC),
	[XR_PERI_RST_DMA1_TPC]   = PERI_RST_INIT(rst_dma1_tpc, false, 3, RST_DMA1_TPC),

	[XR_PERI_RST_PWM0]       = PERI_RST_INIT(rst_pwm0, false, 1, RST_PWM0),
	[XR_PERI_RST_PWM1]       = PERI_RST_INIT(rst_pwm1, false, 1, RST_PWM1),

	[XR_PERI_RST_UART0]      = PERI_RST_INIT(rst_uart0, false, 1, RST_UART0),
	[XR_PERI_RST_UART1]      = PERI_RST_INIT(rst_uart1, false, 1, RST_UART1),
	[XR_PERI_RST_UART2]      = PERI_RST_INIT(rst_uart2, false, 1, RST_UART2),
	[XR_PERI_RST_UART3]      = PERI_RST_INIT(rst_uart3, false, 1, RST_UART3),
	[XR_PERI_RST_UART4]      = PERI_RST_INIT(rst_uart4, false, 1, RST_UART4),
	[XR_PERI_RST_UART5]      = PERI_RST_INIT(rst_uart5, false, 1, RST_UART5),
	[XR_PERI_RST_UART6]      = PERI_RST_INIT(rst_uart6, false, 1, RST_UART6),
	[XR_PERI_RST_UART7]      = PERI_RST_INIT(rst_uart7, false, 1, RST_UART7),
	[XR_PERI_RST_UART15]     = PERI_RST_INIT(rst_uart15, false, 1, RST_UART15),

	[XR_PERI_RST_I3C0]       = PERI_RST_INIT(rst_i3c0, false, 0, RST_I3C0),
	[XR_PERI_RST_I3C2]       = PERI_RST_INIT(rst_i3c2, false, 0, RST_I3C2),
	[XR_PERI_RST_I3C3]       = PERI_RST_INIT(rst_i3c3, false, 0, RST_I3C3),
	[XR_PERI_RST_I3C4]       = PERI_RST_INIT(rst_i3c4, false, 0, RST_I3C4),

	/* secure */
	[XR_PERI_RST_I3C1]       = PERI_RST_INIT(rst_i3c1, true, 4, RST_I3C1),

	[XR_PERI_RST_SPI2]       = PERI_RST_INIT(rst_spi2, false, 3, RST_SPI2),
	[XR_PERI_RST_SPI3]       = PERI_RST_INIT(rst_spi3, false, 3, RST_SPI3),
	[XR_PERI_RST_SPI4]       = PERI_RST_INIT(rst_spi4, false, 3, RST_SPI4),
	[XR_PERI_RST_SPI5]       = PERI_RST_INIT(rst_spi5, false, 3, RST_SPI5),
	[XR_PERI_RST_SPI6]       = PERI_RST_INIT(rst_spi6, false, 3, RST_SPI6),
	[XR_PERI_RST_SPI8]       = PERI_RST_INIT(rst_spi8, false, 3, RST_SPI8),

	/* secure */
	[XR_PERI_RST_SPI0]       = PERI_RST_INIT(rst_spi0, true, 4, RST_SPI0),
	[XR_PERI_RST_SPI1_DMA]   = PERI_RST_INIT(rst_spi1_dma, true, 4, RST_SPI1_DMA),
	[XR_PERI_RST_SPI7]       = PERI_RST_INIT(rst_spi7, true, 4, RST_SPI7),
	[XR_PERI_RST_QSPI9]      = PERI_RST_INIT(rst_qspi9, true, 4, RST_QSPI9),
};

static struct xr_reset_desc peri_reset_desc = {
	.resets = peri_resets,
	.num_resets = ARRAY_SIZE(peri_resets),
};

/* LPIS Reset */
#define LPIS_RST_OFF(n)         LPIS_CRG_RST##n##_SET
#define LPIS_RST_SFT(n, field)  LPIS_CRG_RST##n##_SET_IP_##field##_N_SHIFT
#define LPIS_RST_INIT(name, secured, n, field) \
		{#name, secured, LPIS_RST_OFF(n), LPIS_RST_SFT(n, field)}
static const struct xr_reset_config lpis_resets[] = {
	[XR_LPIS_PRST_I2C28]    = LPIS_RST_INIT(prst_i2c28, false, 0, PRST_I2C28),
	[XR_LPIS_PRST_I2C29]    = LPIS_RST_INIT(prst_i2c29, false, 0, PRST_I2C29),
	[XR_LPIS_RST_I2C28]     = LPIS_RST_INIT(rst_i2c28, false, 0, RST_I2C28),
	[XR_LPIS_RST_I2C29]     = LPIS_RST_INIT(rst_i2c29, false, 0, RST_I2C29),
	[XR_LPIS_RST_UART12]	= LPIS_RST_INIT(rst_uart12, false, 0, RST_UART12),
};

static struct xr_reset_desc lpis_reset_desc = {
	.resets = lpis_resets,
	.num_resets = ARRAY_SIZE(lpis_resets),
};

/* LMS Reset */
#define LMS_RST_OFF(n)         LMS_CRG_RST##n##_SET
#define LMS_RST_SFT(n, field)  LMS_CRG_RST##n##_SET_IP_##field##_N_SHIFT
#define LMS_RST_INIT(name, secured, n, field) \
		{#name, secured, LMS_RST_OFF(n), LMS_RST_SFT(n, field)}
static const struct xr_reset_config lms_resets[] = {
	[XR_LMS_RST_RTC1]       = LMS_RST_INIT(rst_lms_rtc1, false, 0, RST_LMS_RTC1),
	[XR_LMS_PRST_RTC1]      = LMS_RST_INIT(prst_lms_rtc1, false, 0, PRST_LMS_RTC1),
	[XR_LMS_PRST_TIMER2]    = LMS_RST_INIT(prst_lms_timer2, false, 0, PRST_LMS_TIMER2),
	[XR_LMS_RST_TIMER60]    = LMS_RST_INIT(rst_lms_timer60, false, 0, RST_LMS_TIMER60),

	[XR_LMS_PRST_SPI12]     = LMS_RST_INIT(prst_spi12, false, 0, PRST_SPI12),
	[XR_LMS_PRST_SPI14]     = LMS_RST_INIT(prst_spi14, false, 0, PRST_SPI14),

	[XR_LMS_RST_I3C5]     = LMS_RST_INIT(prst_i3c5, false, 0, PRST_I3C5),
	[XR_LMS_RST_I3C6]     = LMS_RST_INIT(prst_i3c6, false, 0, PRST_I3C6),

	/* secure */
	[XR_LMS_PRST_SPI10]     = LMS_RST_INIT(prst_spi10, true, 11, PRST_SPI10),
	[XR_LMS_PRST_SPI11]     = LMS_RST_INIT(prst_spi11, true, 11, PRST_SPI11),
	[XR_LMS_PRST_SPI15_DMA] = LMS_RST_INIT(prst_spi15_dma, true, 8, PRST_SPI15_DMA),
	[XR_LMS_PRST_SPI16_DMA] = LMS_RST_INIT(prst_spi16_dma, true, 8, PRST_SPI16_DMA),

	[XR_LMS_RST_I3C7]     = LMS_RST_INIT(prst_i3c7, true, 8, PRST_I3C7),
	[XR_LMS_RST_I3C8]     = LMS_RST_INIT(prst_i3c8, true, 8, PRST_I3C8),
};

static struct xr_reset_desc lms_reset_desc = {
	.resets = lms_resets,
	.num_resets = ARRAY_SIZE(lms_resets),
};

/* HSS2 Sub-CRG Reset */
#define HSS2_SUBCRG_RST_OFF(n)		HSS2_SUB_CRG_RST##n##_SET
#define HSS2_SUBCRG_RST_SFT(n, field)	HSS2_SUB_CRG_RST##n##_SET_IP_##field##_N_SHIFT
#define HSS2_SUBCRG_RST_INIT(name, secured, n, field) \
		{#name, secured, HSS2_SUBCRG_RST_OFF(n), HSS2_SUBCRG_RST_SFT(n, field)}

static const struct xr_reset_config hss2_subcrg_resets[] = {
	[XR_HSS2_PRST_TBU]      = HSS2_SUBCRG_RST_INIT(rst_tbu, false, 0, ARST_HSS2_ETH_TBU),
	[XR_HSS2_PRST_SUBETH]   = HSS2_SUBCRG_RST_INIT(rst_eth, false, 0, RST_ETH),
	[XR_HSS2_PRST_SCTRL]    = HSS2_SUBCRG_RST_INIT(rst_sctrl, false, 0, PRST_ETH_SCTRL),
	[XR_HSS2_PRST_XGMAC]    = HSS2_SUBCRG_RST_INIT(rst_xgmac, false, 0, ARST_XGMAC),
	[XR_HSS2_PRST_PHY5]     = HSS2_SUBCRG_RST_INIT(rst_eth_phy, false, 0, PRST_PCIE_SUB2_APB),
	[XR_HSS2_PRST_XPCS]     = HSS2_SUBCRG_RST_INIT(rst_xpcs, false, 0, RST_ETH_XPCS),
};

static struct xr_reset_desc hss2_subcrg_reset_desc = {
	.resets = hss2_subcrg_resets,
	.num_resets = ARRAY_SIZE(hss2_subcrg_resets),
};

static const struct of_device_id xring_o3_of_match_tbl[] = {
	{
		.compatible = "xring,peri_reset",
		.data = &peri_reset_desc,
	},
	{
		.compatible = "xring,lpis_reset",
		.data = &lpis_reset_desc,
	},
	{
		.compatible = "xring,lms_reset",
		.data = &lms_reset_desc,
	},
	{
		.compatible = "xring,hss2_subcrg_reset",
		.data = &hss2_subcrg_reset_desc,
	},
	{ /* end */ }

};

static int xring_o3_reset_probe(struct platform_device *pdev)
{
	const struct xr_reset_desc *desc;
	int ret;

	desc = of_device_get_match_data(&pdev->dev);
	if (!desc)
		return -EINVAL;

	ret = xr_reset_probe(pdev, desc);

	if (ret)
		dev_err(&pdev->dev, "probe failed\n");
	else
		dev_info(&pdev->dev, "probe success\n");

	return ret;
}

MODULE_DEVICE_TABLE(of, xring_o3_of_match_tbl);

static struct platform_driver xring_o3_reset_driver = {
	.probe = xring_o3_reset_probe,
	.driver  = {
		.name = "xring_o3_reset",
		.of_match_table = xring_o3_of_match_tbl,
	},
};

module_platform_driver(xring_o3_reset_driver);

MODULE_AUTHOR("Jiawei Zhang <zhangjiawei8@xiaomi.com>");
MODULE_DESCRIPTION("X-Ring O3 Reset Driver");
MODULE_LICENSE("GPL v2");
