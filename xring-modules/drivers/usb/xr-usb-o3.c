// SPDX-License-Identifier: GPL-2.0
/*
 * xr-usb-o3.h - USB hardware config for XRing O3 Platform
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include "xr-usb-plat.h"
#include "xr-usb-core.h"
#include "xr-usb-generic-phy.h"
#include "xr-usb-util.h"

#include <asm-generic/errno-base.h>
#include <dt-bindings/xring/platform-specific/hss1_crg.h>
#include <dt-bindings/xring/platform-specific/lpis_actrl.h>
#include <dt-bindings/xring/platform-specific/usb_sctrl.h>
#include <dt-bindings/xring/platform-specific/sys_ctrl.h>
#include <dt-bindings/xring/xr-usb-combophy.h>
#include <dt-bindings/xring/xr-usb-hsphy.h>
#include <linux/version.h>
#if IS_ENABLED(CONFIG_XRING_USB_DWC3)
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
#include "gki-usb-612/dwc3/core.h"
#else
#include "gki-usb-618/dwc3/core.h"
#endif
#else
#include <dwc3/core.h>
#endif
#include <linux/io.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/iopoll.h>
#include <linux/seq_file.h>
#include <linux/types.h>
#include <linux/usb/ch9.h>
#include <soc/xring/xring_smmu_wrapper.h>

#define BMBW(n)	(BIT(n) << 16)
#define HSS1_BUS_USB_IDLEACK_REQ_STATUS                                         \
	(BIT(LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_USB_IDLEACK_SHIFT) |	\
	 BIT(LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_USB_IDLE_SHIFT))
#define HSS1_BUSIDLE_WAIT_INTERVAL      (1000ul)
#define HSS1_BUSIDLE_LOOP_NUM           (100ul)

#define USBDP_MEM_SDDS_WAIT_INTERVAL	(10ul)
#define USBDP_MEM_SDDS_LOOP_NUM		(50ul)

#define USBDP_MEM_SDDS_STATUS	(BIT(SYS_CTRL_MEM_LPSTATUS_USEC_USBDP_MEM_SD_ACK_SHIFT) | \
				 BIT(SYS_CTRL_MEM_LPSTATUS_USEC_USBDP_MEM_DS_ACK_SHIFT))

#define USB_MUX_GET_HW_STATE		0x10000u
#define DSSR_STATEA_MASK		0xFu
#define DSSR_STATE_SHIFT		0
#define PRT_STATEA_MASK			0x7C00000u
#define PRT_STATE_SHIFT			22
#define LTSSM_STATEA_MASK		0x3C0000u
#define LTSSM_STATE_SHIFT		18
#define DWC3_LLUCTL_SUPORT_P4		BIT(28)
#define DWC3_LLUCTL_SUPORT_P4PG		BIT(29)
#define USB3_INDEX			1
#define UPCS_PIPE_CONFIG_P4PG		BIT(9)
#define LANE1_POWER_DOWN_P4PG		0xCu
#define LANE1_POWER_DOWN_NORMAL		0x3u

/* Reg of xHCI USB3 portsc */
#define XHCI_USB3_PORTSC		0x440
#define XHCI_PORTSC_PR			BIT(9)

struct xring_usb_o3 {
	void __iomem *usbcore;
	void __iomem *usbsctrl;
	void __iomem *hss1actrl;
	void __iomem *hss1crg;
	void __iomem *lmssctrl;
	struct clk *usbsctrl_apb_clk;
	struct reset_control *glb_reset;
};

static const unsigned int hsphy_eye_default[HSPHY_EYE_PARAM_MAX] = {0x1090386};
static const unsigned int combophy_eye_default[COMBOPHY_EYE_PARAM_MAX] = {
	0x0, 0x0, 0x1800, 0x7F};

static inline struct xring_usb_o3 *xr_usb_to_o3(struct xring_usb *xr_usb)
{
	return (struct xring_usb_o3 *)(xr_usb->plat_priv);
}

static void xr_usb_usbphy_eye_default_set(struct xring_usb *xr_usb)
{
	unsigned int index;

	for (index = 0; index < HSPHY_EYE_PARAM_MAX; index++)
		xr_usb->device_u2eye[index] = hsphy_eye_default[index];

	for (index = 0; index < HSPHY_EYE_PARAM_MAX; index++)
		xr_usb->host_u2eye[index] = hsphy_eye_default[index];

	for (index = 0; index < COMBOPHY_EYE_PARAM_MAX; index++)
		xr_usb->device_u3eye[index] = combophy_eye_default[index];

	for (index = 0; index < COMBOPHY_EYE_PARAM_MAX; index++)
		xr_usb->host_u3eye[index] = combophy_eye_default[index];
}

static void o3_usb_subsys_sctrl_apb_reset(struct xring_usb_o3 *usb_o3, bool reset)
{
	unsigned int reg;

	if (reset) {
		/* hss1 usb_subsys_sctrl_apb reset */
		reg = BIT(HSS1_CRG_RST0_CLR_IP_PRST_USB_SUBSYS_SCTRL_APB_N_SHIFT);
		writel(reg, usb_o3->hss1crg + HSS1_CRG_RST0_CLR);
	} else {
		/* hss1 usb_subsys_sctrl_apb release */
		reg = BIT(HSS1_CRG_RST0_SET_IP_PRST_USB_SUBSYS_SCTRL_APB_N_SHIFT);
		writel(reg, usb_o3->hss1crg + HSS1_CRG_RST0_SET);
	}
}

static void o3_usb_glb_reset(struct xring_usb_o3 *usb_o3, bool reset)
{
	unsigned int reg;

	if (reset) {
		/* hss1 usb_glb reset */
		reg = BIT(HSS1_CRG_RST0_CLR_IP_RST_USB_GLB_N_SHIFT);
		writel(reg, usb_o3->hss1crg + HSS1_CRG_RST0_CLR);
	} else {
		/* hss1 usb_glb release */
		reg = BIT(HSS1_CRG_RST0_SET_IP_RST_USB_GLB_N_SHIFT);
		writel(reg, usb_o3->hss1crg + HSS1_CRG_RST0_SET);
	}
}

static void plat_usb_global_reset(struct xring_usb_o3 *usb_o3,
				  bool enable)
{
	if (enable) {
		/* hss1 usb_subsys_sctrl_apb reset */
		o3_usb_subsys_sctrl_apb_reset(usb_o3, true);
		/* hss1 usb_glb reset */
		o3_usb_glb_reset(usb_o3, true);
	} else {
		/* hss1 usb_subsys_sctrl_apb release */
		o3_usb_subsys_sctrl_apb_reset(usb_o3, false);
		/* hss1 usb_glb release */
		o3_usb_glb_reset(usb_o3, false);
	}
}

static void plat_fpga_clk_config(struct xring_usb_o3 *usb_o3, bool on)
{
	unsigned int reg;

	if (on) {
		pr_info("usb clk enable+\n");
		reg = BIT(HSS1_CRG_CLKGT0_SET_GT_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT) |
		      BIT(HSS1_CRG_CLKGT0_SET_GT_PCLK_USBCTRL_TPC_SHIFT);
		writel(reg, usb_o3->hss1crg + HSS1_CRG_CLKGT0_SET);
		pr_info("usb clk enbale-\n");
	} else {
		pr_info("usb clk disable+\n");
		reg = BIT(HSS1_CRG_CLKGT0_CLR_GT_PCLK_USB_SUBSYS_SCTRL_APB_SHIFT) |
		      BIT(HSS1_CRG_CLKGT0_CLR_GT_PCLK_USBCTRL_TPC_SHIFT);
		writel(reg, usb_o3->hss1crg + HSS1_CRG_CLKGT0_CLR);
		pr_info("usb clk disable-\n");
	}
}

static int plat_fpga_sys_init(struct xring_usb_o3 *usb_o3)
{
	unsigned int reg;

	/* enable sctrl_apb clk */
	plat_fpga_clk_config(usb_o3, true);

	plat_usb_global_reset(usb_o3, false);

	/* release PHY */
	writel(0, usb_o3->usbsctrl + USB_SCTRL_FPGA_WIDTH_RST);
	/* wait for release */
	msleep(2000);

	/* release Controller */
	reg = BIT(USB_SCTRL_RST_CTRL_N_SET_IP_RST_CONTROLLER_REG_N_SHIFT);
	writel(reg, usb_o3->usbsctrl + USB_SCTRL_RST_CTRL_N_SET);

	/* enable vbus valid */
	reg = readl(usb_o3->usbsctrl + USB_SCTRL_CC_SEL);
	reg &= ~BIT(USB_SCTRL_CC_SEL_CTRL_SRPOTG_VALID_SEL_SHIFT);
	reg |= BIT(USB_SCTRL_CC_SEL_USB_VBUS_VALID_CC_SHIFT);
	writel(reg, usb_o3->usbsctrl + USB_SCTRL_CC_SEL);

	/* combophy bypass */
	reg = readl(usb_o3->usbsctrl + USB_SCTRL_COMBOPHY_BPS);
	reg |= BIT(USB_SCTRL_COMBOPHY_BPS_USB_EUSB_COMBO_DIV_EN_SHIFT) |
		   BIT(USB_SCTRL_COMBOPHY_BPS_USB2_ONLY_MODE_ENABLE_SHIFT);
	writel(reg, usb_o3->usbsctrl + USB_SCTRL_COMBOPHY_BPS);

	reg = readl(usb_o3->usbsctrl + USB_SCTRL_STAR_FIX_DISABLE_CTL_INP);
	reg |= BIT(3); /* Decouple USB3 PHY */
	writel(reg, usb_o3->usbsctrl + USB_SCTRL_STAR_FIX_DISABLE_CTL_INP);

	return 0;
}

static int plat_sys_init(struct xring_usb *xr_usb)
{
	int ret;
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	if (!xr_usb->is_fpga)
		return 0;

	ret = plat_fpga_sys_init(usb_o3);
	if (ret)
		dev_err(xr_usb->dev, "failed to sys_init\n");

	return ret;
}

static int plat_fpga_sys_exit(struct xring_usb_o3 *usb_o3)
{
	/* disable sctrl_apb clk */
	plat_fpga_clk_config(usb_o3, false);
	plat_usb_global_reset(usb_o3, true);

	return 0;
}

static int plat_asic_suspend(struct xring_usb *xr_usb)
{
	int ret = 0;
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	if (xr_usb->usb2_only) {
		ret = usbdp_global_setting_unvote(xr_usb, VOTER_USB);
		if (ret)
			dev_err(xr_usb->dev, "vote_ops unvote failed\n");
	} else {
		plat_usb_global_reset(usb_o3, true);
	}

	return ret;
}

static int plat_sys_exit(struct xring_usb *xr_usb)
{
	int ret;
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	if (!xr_usb->is_fpga)
		return 0;

	ret = plat_fpga_sys_exit(usb_o3);
	if (ret)
		dev_err(xr_usb->dev, "failed to sys_exit\n");

	return ret;
}

static int plat_exit_bus_idle(struct xring_usb_o3 *usb_o3, bool set)
{
	unsigned int reg;
	unsigned int val;
	int ret = 0;

	if (set) {
		reg = readl(usb_o3->hss1actrl + LPIS_ACTRL_HSS1_NOC_PDOM_IDLE);
		reg &= BIT(LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_USB_IDLEACK_SHIFT) |
		       BIT(LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_USB_IDLE_SHIFT);
		if (reg) {
			reg = BMBW(LPIS_ACTRL_HSS1_NOC_PDOM_REQ_HSS1_NOC_PDOM_USB_IDLEREQ_SHIFT);
			writel(reg, usb_o3->hss1actrl + LPIS_ACTRL_HSS1_NOC_PDOM_REQ);
			ret = read_poll_timeout(readl, val, !(val & HSS1_BUS_USB_IDLEACK_REQ_STATUS),
						HSS1_BUSIDLE_WAIT_INTERVAL, HSS1_BUSIDLE_WAIT_INTERVAL *
						HSS1_BUSIDLE_LOOP_NUM, false, usb_o3->hss1actrl +
						LPIS_ACTRL_HSS1_NOC_PDOM_IDLE);
		}
	} else {
		reg = BMBW(LPIS_ACTRL_HSS1_NOC_PDOM_REQ_HSS1_NOC_PDOM_USB_IDLEREQ_SHIFT) |
		      BIT(LPIS_ACTRL_HSS1_NOC_PDOM_REQ_HSS1_NOC_PDOM_USB_IDLEREQ_SHIFT);
		writel(reg, usb_o3->hss1actrl + LPIS_ACTRL_HSS1_NOC_PDOM_REQ);
		ret = read_poll_timeout(readl, val, (val & HSS1_BUS_USB_IDLEACK_REQ_STATUS) ==
					HSS1_BUS_USB_IDLEACK_REQ_STATUS,
					HSS1_BUSIDLE_WAIT_INTERVAL, HSS1_BUSIDLE_WAIT_INTERVAL *
					HSS1_BUSIDLE_LOOP_NUM, false, usb_o3->hss1actrl +
					LPIS_ACTRL_HSS1_NOC_PDOM_IDLE);
	}

	return ret;
}

static void plat_power_up(struct xring_usb *xr_usb)
{
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	plat_usb_global_reset(usb_o3, true);
	/* wait 10us for exit powerdown */
	usleep_range(10, 20);
}

static int plat_usb_phy_set_powerdown(struct xring_usb *xr_usb)
{
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);
	unsigned int reg;
	int ret;

	ret = clk_prepare_enable(usb_o3->usbsctrl_apb_clk);
	if (ret < 0) {
		dev_err(xr_usb->dev, "failed to enable usbsctrl_apb_clk\n");
		return ret;
	}

	plat_usb_global_reset(usb_o3, false);

	reg = readl(usb_o3->usbsctrl + USB_SCTRL_PHY_TEST_MODE);
	reg |= BIT(USB_SCTRL_PHY_TEST_MODE_PHY_TEST_POWERDOWN_SHIFT);
	writel(reg, usb_o3->usbsctrl + USB_SCTRL_PHY_TEST_MODE);

	reg = readl(usb_o3->usbsctrl + USB_SCTRL_TEST_IDDQ);
	reg |= BIT(USB_SCTRL_TEST_IDDQ_TEST_IDDQ_SHIFT);
	writel(reg, usb_o3->usbsctrl + USB_SCTRL_TEST_IDDQ);

	usleep_range(20, 40);

	clk_disable_unprepare(usb_o3->usbsctrl_apb_clk);

	return 0;
}

static void plat_init_standby(struct xring_usb *xr_usb, bool en)
{
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);
	unsigned int reg;

	reg = readl(usb_o3->usbsctrl + USB_SCTRL_PHY_PG_MODE_EN);
	if (en)
		reg |= BIT(USB_SCTRL_PHY_PG_MODE_EN_PHY_PG_MODE_EN_SHIFT);
	else
		reg &= ~BIT(USB_SCTRL_PHY_PG_MODE_EN_PHY_PG_MODE_EN_SHIFT);
	writel(reg, usb_o3->usbsctrl + USB_SCTRL_PHY_PG_MODE_EN);

	reg = readl(usb_o3->usbsctrl + USB_SCTRL_UPCS_PIPE_CONFIG);
	if (en)
		reg |= UPCS_PIPE_CONFIG_P4PG;
	writel(reg, usb_o3->usbsctrl + USB_SCTRL_UPCS_PIPE_CONFIG);
}

static void plat_enter_p4pg(struct xring_usb_o3 *usb_o3, bool en)
{
	unsigned int reg;

#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
	reg = readl(usb_o3->usbcore + DWC3_LLUCTL);
#else
	reg = readl(usb_o3->usbcore + DWC3_LLUCTL(0));
#endif
	if (en)
		reg |= (DWC3_LLUCTL_SUPORT_P4PG | DWC3_LLUCTL_SUPORT_P4);
	else
		reg &= ~(DWC3_LLUCTL_SUPORT_P4PG | DWC3_LLUCTL_SUPORT_P4);
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
	writel(reg, usb_o3->usbcore + DWC3_LLUCTL);
#else
	writel(reg, usb_o3->usbcore + DWC3_LLUCTL(0));
#endif
}

static void plat_hsphy_power_standby(struct xring_usb_o3 *usb_o3)
{
	unsigned int reg;

	reg = readl(usb_o3->usbsctrl + USB_SCTRL_TEST_IDDQ);
	reg |= BIT(USB_SCTRL_TEST_IDDQ_TEST_IDDQ_SHIFT);
	writel(reg, usb_o3->usbsctrl + USB_SCTRL_TEST_IDDQ);

	usleep_range(20, 40);
}

static void plat_usb_controller_reset(struct xring_usb_o3 *usb_o3, bool reset)
{
	unsigned int reg;

	if (reset) {
		reg = BIT(USB_SCTRL_RST_CTRL_N_CLR_IP_RST_CONTROLLER_REG_N_SHIFT);
		writel(reg, usb_o3->usbsctrl + USB_SCTRL_RST_CTRL_N_CLR);
	} else {
		reg = BIT(USB_SCTRL_RST_CTRL_N_SET_IP_RST_CONTROLLER_REG_N_SHIFT);
		writel(reg, usb_o3->usbsctrl + USB_SCTRL_RST_CTRL_N_SET);
	}
}

static void plat_usb_reset_standby(struct xring_usb_o3 *usb_o3, bool reset)
{
	unsigned int reg;

	if (reset) {
		reg = readl(usb_o3->usbsctrl + USB_SCTRL_CC_SEL);
		reg &= ~BIT(USB_SCTRL_CC_SEL_USB_VBUS_VALID_CC_SHIFT);
		writel(reg, usb_o3->usbsctrl + USB_SCTRL_CC_SEL);
	} else {
		reg = readl(usb_o3->usbsctrl + USB_SCTRL_CC_SEL);
		reg |= BIT(USB_SCTRL_CC_SEL_USB_VBUS_VALID_CC_SHIFT);
		writel(reg, usb_o3->usbsctrl + USB_SCTRL_CC_SEL);
	}
}

static void plat_power_down(struct xring_usb *xr_usb)
{
	int ret;

	if (xr_usb->lpstate < LP_POWERDOWN)
		return;

	ret = plat_usb_phy_set_powerdown(xr_usb);
	if (ret)
		dev_err(xr_usb->dev, "lpstate:%d, set powerdown fail\n", xr_usb->lpstate);
}

static void xr_usb_init_property(struct xring_usb *xr_usb)
{
	if (xr_usb->is_fpga || xr_usb->usb2_only)
		xr_usb->lpstate = LP_NORMAL;
	else
		xr_usb->lpstate = LP_P4PG;
}

static int o3_plat_sys_init(struct xring_usb *xr_usb)
{
	return plat_sys_init(xr_usb);
}

static int o3_plat_sys_exit(struct xring_usb *xr_usb)
{
	return plat_sys_exit(xr_usb);
}

static void o3_plat_mask_irq(struct xring_usb *xr_usb, enum usb_intr_mode mode)
{
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);
	unsigned int reg;

	reg = readl(usb_o3->usbsctrl + USB_SCTRL_INTR_MASK);

	switch (mode) {
	case USB_INTR_AP_OFF:
		reg |= USB_SCTRL_INTR_MASK_INTR_USB_ACPU_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_USB_ADSP_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_RT_USB_ACPU_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_RT_USB_ADSP_MASK_MASK;
		break;
	case USB_INTR_AP_ON:
		reg &= ~USB_SCTRL_INTR_MASK_INTR_USB_ACPU_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_USB_ADSP_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_RT_USB_ACPU_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_RT_USB_ADSP_MASK_MASK;
		break;
	case USB_INTR_ADSP_OFF:
		reg &= ~USB_SCTRL_INTR_MASK_INTR_USB_ACPU_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_USB_ADSP_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_RT_USB_ACPU_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_RT_USB_ADSP_MASK_MASK;
		break;
	case USB_INTR_ADSP_ON:
		reg &= ~USB_SCTRL_INTR_MASK_INTR_USB_ACPU_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_USB_ADSP_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_RT_USB_ACPU_MASK_MASK;
		reg &= ~USB_SCTRL_INTR_MASK_INTR_RT_USB_ADSP_MASK_MASK;
		break;
	case USB_INTR_SUSPEND:
		reg |= USB_SCTRL_INTR_MASK_INTR_USB_ACPU_MASK_MASK;
		reg &= ~USB_SCTRL_INTR_MASK_INTR_USB_ADSP_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_RT_USB_ACPU_MASK_MASK;
		reg &= ~USB_SCTRL_INTR_MASK_INTR_RT_USB_ADSP_MASK_MASK;
		break;
	case USB_INTR_RESUME:
		reg &= ~USB_SCTRL_INTR_MASK_INTR_USB_ACPU_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_USB_ADSP_MASK_MASK;
		reg |= USB_SCTRL_INTR_MASK_INTR_RT_USB_ACPU_MASK_MASK;
		reg &= ~USB_SCTRL_INTR_MASK_INTR_RT_USB_ADSP_MASK_MASK;
		break;
	default:
		dev_err(xr_usb->dev, "invalid irq to mask:%d\n", mode);
		break;
	}

	writel(reg, usb_o3->usbsctrl + USB_SCTRL_INTR_MASK);
	dev_info(xr_usb->dev, "set interrupt mode:%d\n", mode);
}

static int o3_plat_exit_bus_idle(struct xring_usb *xr_usb, bool set)
{
	struct xring_usb_o3 *usb_o3 = NULL;

	usb_o3 = xr_usb_to_o3(xr_usb);
	return plat_exit_bus_idle(usb_o3, set);
}

static int o3_plat_power_up(struct xring_usb *xr_usb)
{
	if (xr_usb->usb2_only)
		return 0;

	plat_power_up(xr_usb);
	return 0;
}

static void o3_plat_power_down(struct xring_usb *xr_usb)
{
	if (xr_usb->usb2_only)
		return;

	plat_power_down(xr_usb);
}

static int o3_plat_suspend(struct xring_usb *xr_usb)
{
	int ret = 0;
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	if (xr_usb->lpstate >= LP_POWERDOWN) {
		if (xr_usb->is_fpga)
			ret = plat_fpga_sys_exit(usb_o3);
		else
			ret = plat_asic_suspend(xr_usb);
		if (ret)
			dev_err(xr_usb->dev, "lpstate:%d, plat suspend fail\n", xr_usb->lpstate);
	}

	return ret;
}

static int o3_plat_resume(struct xring_usb *xr_usb)
{
	return 0;
}

static int o3_plat_enter_standby(struct xring_usb *xr_usb)
{
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);
	int ret;

	if (!xr_usb->usb3_phy || !xr_usb->usb2_phy) {
		dev_err(xr_usb->dev, "fail to enter standby with no phy\n");
		return -EINVAL;
	}

	ret = plat_exit_bus_idle(usb_o3, true);
	if (ret)
		dev_err(xr_usb->dev, "failed to exit bus idle standby\n");

	ret = plat_sys_init(xr_usb);
	if (ret) {
		dev_err(xr_usb->dev, "failed to init usb sys\n");
		goto err_sys_init;
	}

	plat_init_standby(xr_usb, true);

	ret = xr_usb_hsphy_role_set_mode_ext(xr_usb->usb2_phy,
				PHY_MODE_USB_DEVICE, 0);
	if (ret) {
		dev_err(xr_usb->dev, "failed to set hsphy role mode standby\n");
		goto err_hsphy_role_set_mode;
	}

	ret = xr_usb_hsphy_init(xr_usb->usb2_phy);
	if (ret) {
		dev_err(xr_usb->dev, "failed to init hsphy standby\n");
		goto err_hsphy_init;
	}

	ret = xr_usb_combophy_role_set_mode_ext(xr_usb->usb3_phy,
		PHY_MODE_USB_DEVICE, 0);
	if (ret) {
		dev_err(xr_usb->dev, "hsphy_role_set_mode fail\n");
		goto err_combophy_role_set;
	}

	ret = xr_usb_combophy_init(xr_usb->usb3_phy);
	if (ret) {
		dev_err(xr_usb->dev, "failed to init combphy standby\n");
		goto err_combophy_init;
	}

	plat_usb_reset_standby(usb_o3, false);
	plat_usb_controller_reset(usb_o3, false);

	ret = xr_usb_combophy_mode_toggle(xr_usb->usb3_phy, USB_MODE);
	if (ret) {
		dev_err(xr_usb->dev, "failed to phy toggle mode standby\n");
		goto err_toggle_mode_standby;
	}

	plat_enter_p4pg(usb_o3, true);

	ret = xr_usb_combophy_lpcheck(xr_usb->usb3_phy);
	if (ret) {
		dev_err(xr_usb->dev, "failed to combophy lpcheck\n");
		goto err_toggle_mode_standby;
	}

	plat_usb_reset_standby(usb_o3, true);
	plat_exit_bus_idle(usb_o3, false);
	xr_usb_hsphy_exit(xr_usb->usb2_phy);

	plat_hsphy_power_standby(usb_o3);

	if (usb_o3->glb_reset) {
		ret = reset_control_deassert(usb_o3->glb_reset);
		if (ret) {
			dev_err(xr_usb->dev, "failed to deassert glb\n");
			goto err_toggle_mode_standby;
		}
	}

	return 0;

err_toggle_mode_standby:
	plat_usb_controller_reset(usb_o3, true);
	plat_usb_reset_standby(usb_o3, true);
	xr_usb_combophy_exit(xr_usb->usb3_phy);
err_combophy_init:
	xr_usb_combophy_role_set_mode_ext(xr_usb->usb3_phy, PHY_MODE_INVALID, 0);
err_combophy_role_set:
	xr_usb_hsphy_exit(xr_usb->usb2_phy);
err_hsphy_init:
	xr_usb_hsphy_role_set_mode_ext(xr_usb->usb2_phy, PHY_MODE_INVALID, 0);
err_hsphy_role_set_mode:
	plat_sys_exit(xr_usb);
err_sys_init:
	plat_exit_bus_idle(usb_o3, false);
	return ret;
}

static int o3_plat_exit_standby(struct xring_usb *xr_usb)
{
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);
	int ret;

	if (!xr_usb->usb3_phy) {
		dev_err(xr_usb->dev, "fail to exit standby with no u3phy\n");
		return -EINVAL;
	}

	ret = clk_prepare_enable(usb_o3->usbsctrl_apb_clk);
	if (ret < 0) {
		dev_err(xr_usb->dev, "standby failed to enable usbsctrl_apb_clk\n");
		return ret;
	}

	ret = xr_usb_combophy_exit(xr_usb->usb3_phy);
	if (ret)
		dev_err(xr_usb->dev, "standby combophy_exit fail\n");

	clk_disable_unprepare(usb_o3->usbsctrl_apb_clk);

	if (usb_o3->glb_reset) {
		ret = reset_control_assert(usb_o3->glb_reset);
		if (ret)
			dev_err(xr_usb->dev, "failed to assert glb\n");
	}

	return 0;
}

static void disable_usb3_port(struct xring_usb_o3 *usb_o3, bool dis)
{
	unsigned int reg;

	reg = readl(usb_o3->usbcore + XHCI_USB3_PORTSC);
	if (dis)
		reg &= ~XHCI_PORTSC_PR;
	else
		reg |= XHCI_PORTSC_PR;
	writel(reg, usb_o3->usbcore + XHCI_USB3_PORTSC);
}

static void o3_plat_usb3_enter_standby(struct xring_usb *xr_usb)
{
	int ret;
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	if (xr_usb->is_fpga)
		return;

	if (!xr_usb->usb3_phy) {
		dev_err(xr_usb->dev, "fail to enter usb3 standby with no phy\n");
		return;
	}

	disable_usb3_port(usb_o3, true);
	plat_init_standby(xr_usb, true);
	plat_enter_p4pg(usb_o3, true);

	ret = xr_usb_combophy_lpcheck(xr_usb->usb3_phy);
	if (ret)
		dev_err(xr_usb->dev, "failed to combophy lpcheck\n");
}

static void o3_plat_usb3_exit_standby(struct xring_usb *xr_usb)
{
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	if (xr_usb->is_fpga)
		return;

	plat_enter_p4pg(usb_o3, false);
	plat_init_standby(xr_usb, false);
	disable_usb3_port(usb_o3, false);
}

static bool o3_plat_adsp_close_restart(void)
{
	return false;
}

static int plat_exit_mem_sd_ds(struct xring_usb_o3 *usb_o3, bool set)
{
	unsigned int reg;
	unsigned int val;
	int ret = 0;

	if (set) {
		reg = readl(usb_o3->lmssctrl + SYS_CTRL_MEM_LPSTATUS_USEC);
		reg &= BIT(SYS_CTRL_MEM_LPSTATUS_USEC_USBDP_MEM_SD_ACK_SHIFT) |
		       BIT(SYS_CTRL_MEM_LPSTATUS_USEC_USBDP_MEM_DS_ACK_SHIFT);
		if (reg) {
			reg = BMBW(SYS_CTRL_MEM_LPCTRL_GROUP_USEC_SC_USBDP_MEM_SD_SHIFT) |
			      BMBW(SYS_CTRL_MEM_LPCTRL_GROUP_USEC_SC_USBDP_MEM_DS_SHIFT);
			writel(reg, usb_o3->lmssctrl + SYS_CTRL_MEM_LPCTRL_GROUP_USEC);
			ret = read_poll_timeout(readl, val, !(val & USBDP_MEM_SDDS_STATUS),
				USBDP_MEM_SDDS_WAIT_INTERVAL, USBDP_MEM_SDDS_WAIT_INTERVAL *
				USBDP_MEM_SDDS_LOOP_NUM, false, usb_o3->lmssctrl +
				SYS_CTRL_MEM_LPSTATUS_USEC);
		}
	} else {
		reg = BMBW(SYS_CTRL_MEM_LPCTRL_GROUP_USEC_SC_USBDP_MEM_SD_SHIFT) |
		      BMBW(SYS_CTRL_MEM_LPCTRL_GROUP_USEC_SC_USBDP_MEM_DS_SHIFT) |
		      BIT(SYS_CTRL_MEM_LPCTRL_GROUP_USEC_SC_USBDP_MEM_SD_SHIFT) |
		      BIT(SYS_CTRL_MEM_LPCTRL_GROUP_USEC_SC_USBDP_MEM_DS_SHIFT);
		writel(reg, usb_o3->lmssctrl + SYS_CTRL_MEM_LPCTRL_GROUP_USEC);
		ret = read_poll_timeout(readl, val, (val & USBDP_MEM_SDDS_STATUS) ==
			USBDP_MEM_SDDS_STATUS, USBDP_MEM_SDDS_WAIT_INTERVAL,
			USBDP_MEM_SDDS_WAIT_INTERVAL * USBDP_MEM_SDDS_LOOP_NUM,
			false, usb_o3->lmssctrl + SYS_CTRL_MEM_LPSTATUS_USEC);
	}

	return ret;
}

static int o3_plat_exit_mem_sd_ds(struct xring_usb *xr_usb, bool set)
{
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	return plat_exit_mem_sd_ds(usb_o3, set);
}

static int o3_plat_global_setting_enable(
		struct xring_usb *xr_usb, bool enable)
{
	int ret = 0;
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	if (enable) {
		ret = plat_exit_mem_sd_ds(usb_o3, true);
		if (ret) {
			dev_err(xr_usb->dev, "failed to exit mem_sd_ds\n");
			return ret;
		}

		plat_usb_global_reset(usb_o3, false);
		/* usb sctrl apb clk enable */
		ret = clk_prepare_enable(usb_o3->usbsctrl_apb_clk);
		if (ret < 0) {
			dev_err(xr_usb->dev, "enable usbsctrl_apb_clk failed\n");
			return ret;
		}
	} else {
		/* usb sctrl apb clk disable */
		clk_disable_unprepare(usb_o3->usbsctrl_apb_clk);
		plat_usb_global_reset(usb_o3, true);
		ret = plat_exit_mem_sd_ds(usb_o3, false);
		if (ret) {
			dev_err(xr_usb->dev, "failed to enter mem_sd_ds\n");
			return ret;
		}
	}

	return 0;
}

static int xr_usb_plat_set_sid(struct xring_usb *xr_usb,
			       struct device *dwc3_dev, bool set)
{
	struct xring_usb_o3 *usb_o3 = NULL;
	struct of_phandle_args smmu_args;
	unsigned int sid;
	int ret;

	ret = of_parse_phandle_with_args(dwc3_dev->of_node, "iommus",
					"#iommu-cells", 0, &smmu_args);
	if (ret) {
		dev_err(xr_usb->dev, "xr_usb failed to get smmu_args\n");
		return -EINVAL;
	}

	usb_o3 = xr_usb_to_o3(xr_usb);
	sid = set ? smmu_args.args[0] : 0;
	writel(sid, usb_o3->usbsctrl + USB_SCTRL_SMMU_SID);

	return 0;
}

static struct device *of_get_dwc3_device(struct device *dev)
{
	struct device_node *np = dev->of_node;
	struct device_node *dwc3_np = NULL;
	struct platform_device *dwc3 = NULL;

#if IS_ENABLED(CONFIG_XRING_USB_DWC3)
	dwc3_np = of_get_compatible_child(np, "xring,snps,dwc3");
#else
	dwc3_np = of_get_compatible_child(np, "snps,dwc3");
#endif
	if (!dwc3_np) {
		dev_err(dev, "failed to find dwc3 core child\n");
		goto err_get_child;
	}

	dwc3 = of_find_device_by_node(dwc3_np);
	if (!dwc3) {
		dev_err(dev, "failed to get dwc3 platform device\n");
		goto err_find_device;
	}

	return &dwc3->dev;

err_find_device:
	of_node_put(dwc3_np);
err_get_child:
	return NULL;
}

static int o3_plat_smmu_config(struct xring_usb *xr_usb,
				bool config)
{
	struct device *dwc3_dev = NULL;
	struct xring_usb_o3 *usb_o3 = NULL;
	int ret = 0;

	dwc3_dev = of_get_dwc3_device(xr_usb->dev);
	if (!dwc3_dev) {
		dev_err(xr_usb->dev, "failed to get dwc3_dev\n");
		return -EINVAL;
	}

	usb_o3 = xr_usb_to_o3(xr_usb);

	if (config) {
		ret = xring_smmu_tbu_bypass(dwc3_dev, "peri_smmu_tbu0_bypass",
					    XRING_SMMU_TBU_BYPASS_DISABLE);
		if (ret) {
			dev_err(xr_usb->dev, "fail to disable bypass tbu\n");
			return ret;
		}

		ret = xring_smmu_tcu_ctrl(dwc3_dev, XRING_SMMU_TCU_POWER_ON);
		if (ret) {
			dev_err(xr_usb->dev, "failed to power on tcu\n");
			goto err_tcu_ctrl;
		}

		ret = xring_smmu_tbu_ctrl(dwc3_dev, "peri_smmu_tbu0",
					  XRING_SMMU_TBU_POWER_ON);
		if (ret) {
			dev_err(xr_usb->dev, "failed to power on tbu\n");
			goto err_tbu_ctrl;
		}

		/* set sid & ssid */
		ret = xr_usb_plat_set_sid(xr_usb, dwc3_dev, true);
		if (ret) {
			dev_err(xr_usb->dev, "failed to set sid\n");
			goto err_set_sid;
		}
	} else {
		ret = xring_smmu_tbu_ctrl(dwc3_dev, "peri_smmu_tbu0",
				    XRING_SMMU_TBU_POWER_OFF);
		if (ret)
			dev_err(xr_usb->dev, "failed to power off tbu\n");

		ret = xring_smmu_tcu_ctrl(dwc3_dev, XRING_SMMU_TCU_POWER_OFF);
		if (ret)
			dev_err(xr_usb->dev, "failed to power off tcu\n");

		ret = xring_smmu_tbu_bypass(dwc3_dev, "peri_smmu_tbu0_bypass",
				      XRING_SMMU_TBU_BYPASS_ENABLE);
		if (ret)
			dev_err(xr_usb->dev, "fail to enable bypass tbu\n");

		ret = xr_usb_plat_set_sid(xr_usb, dwc3_dev, false);
		if (ret)
			dev_err(xr_usb->dev, "failed to unset sid\n");
	}

	return 0;

err_set_sid:
	(void)xring_smmu_tbu_ctrl(dwc3_dev, "peri_smmu_tbu0",
			    XRING_SMMU_TBU_POWER_OFF);
err_tbu_ctrl:
	(void)xring_smmu_tcu_ctrl(dwc3_dev, XRING_SMMU_TCU_POWER_OFF);
err_tcu_ctrl:
	(void)xring_smmu_tbu_bypass(dwc3_dev, "peri_smmu_tbu0",
			      XRING_SMMU_TBU_BYPASS_ENABLE);

	return ret;
}

static int o3_plat_clk_enable_deassert(struct xring_usb *xr_usb)
{
	int ret;
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	if (!xr_usb->clks || !xr_usb->sys_reset) {
		dev_err(xr_usb->dev, "clks or sys_reset is NULL\n");
		return -EINVAL;
	}

	if (usb_o3->glb_reset) {
		ret = reset_control_deassert(usb_o3->glb_reset);
		if (ret) {
			dev_err(xr_usb->dev, "failed to deassert glb\n");
			return ret;
		}
	}

	ret = reset_control_deassert(xr_usb->sys_reset);
	if (ret) {
		dev_err(xr_usb->dev, "failed to deassert sys\n");
		goto exit;
	}

	ret = clk_bulk_prepare_enable(xr_usb->num_clks, xr_usb->clks);
	if (ret) {
		dev_err(xr_usb->dev, "failed to enable clks\n");
		goto err_clk_enable;
	}

	return 0;

err_clk_enable:
	reset_control_assert(xr_usb->sys_reset);
exit:
	return ret;
}

static int o3_plat_clk_disable_assert(struct xring_usb *xr_usb)
{
	int ret;
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);

	if (!xr_usb->clks || !xr_usb->sys_reset) {
		dev_err(xr_usb->dev, "clks or sys_reset is NULL\n");
		return -EINVAL;
	}

	clk_bulk_disable_unprepare(xr_usb->num_clks, xr_usb->clks);

	ret = reset_control_assert(xr_usb->sys_reset);
	if (ret)
		dev_err(xr_usb->dev, "failed to assert sys\n");

	if (usb_o3->glb_reset) {
		ret = reset_control_assert(usb_o3->glb_reset);
		if (ret)
			dev_err(xr_usb->dev, "failed to assert glb\n");
	}

	return ret;
}


static int o3_plat_probe(struct xring_usb *xr_usb)
{
	struct platform_device *pdev = to_platform_device(xr_usb->dev);
	struct xring_usb_o3 *usb_o3 = xr_usb_to_o3(xr_usb);
	int ret = 0;

	usb_o3->usbcore =
		devm_ioremap_resource_byname_no_req_region(pdev, "usbcore");
	if (!usb_o3->usbcore) {
		dev_err(xr_usb->dev, "unable to remap \"usbcore\" memory\n");
		return -ENOMEM;
	}

	usb_o3->usbsctrl =
		devm_ioremap_resource_byname_no_req_region(pdev, "usbsctrl");
	if (!usb_o3->usbsctrl) {
		dev_err(xr_usb->dev, "failed to get usbsctrl\n");
		return -ENOMEM;
	}

	usb_o3->hss1actrl =
		devm_ioremap_resource_byname_no_req_region(pdev, "hss1actrl");
	if (!usb_o3->hss1actrl) {
		dev_err(xr_usb->dev, "failed to get hss1actrl\n");
		return -ENOMEM;
	}

	usb_o3->hss1crg =
		devm_ioremap_resource_byname_no_req_region(pdev, "hss1crg");
	if (!usb_o3->hss1crg) {
		dev_err(xr_usb->dev, "failed to get hss1crg\n");
		return -ENOMEM;
	}

	usb_o3->lmssctrl =
		devm_ioremap_resource_byname_no_req_region(pdev, "lmssctrl");
	if (!usb_o3->lmssctrl) {
		dev_err(xr_usb->dev, "failed to get lmssctrl\n");
		return -ENOMEM;
	}

	usb_o3->usbsctrl_apb_clk = devm_clk_get(xr_usb->dev, "usbsctrl_apb_clk");
	if (IS_ERR(usb_o3->usbsctrl_apb_clk)) {
		dev_err(xr_usb->dev, "failed to get usbsctrl_apb_clk\n");
		return  -EFAULT;
	}

	/* usb2only only be set true in cdc platfrom */
	if (!xr_usb->usb2_only) {
		usb_o3->glb_reset =
			devm_reset_control_get_shared(xr_usb->dev, "usbsys_glb_reset");
		if (IS_ERR(usb_o3->glb_reset)) {
			dev_err(xr_usb->dev, "failed to get usbsys_glb_reset\n");
			return  -EFAULT;
		}
	} else {
		usb_o3->glb_reset = NULL;
	}

	xr_usb_init_property(xr_usb);

	xr_usb_usbphy_eye_default_set(xr_usb);

	return ret;
}

struct xring_usb_plat g_xr_usb_o3_plat = {
	.priv_size = sizeof(struct xring_usb_o3),
	.plat_probe = o3_plat_probe,
	.plat_remove = NULL,
	.set_quirks = NULL,
	.sys_init = o3_plat_sys_init,
	.sys_exit = o3_plat_sys_exit,
	.mask_irq = o3_plat_mask_irq,
	.exit_bus_idle = o3_plat_exit_bus_idle,
	.powerup = o3_plat_power_up,
	.powerdown = o3_plat_power_down,
	.plat_suspend = o3_plat_suspend,
	.plat_resume = o3_plat_resume,
	.enter_standby = o3_plat_enter_standby,
	.exit_standby = o3_plat_exit_standby,
	.usb3_enter_standby = o3_plat_usb3_enter_standby,
	.usb3_exit_standby = o3_plat_usb3_exit_standby,
	.adsp_close_restart = o3_plat_adsp_close_restart,
	.usb_flowctrl_qos_cfg = NULL,
	.exit_mem_sdds = o3_plat_exit_mem_sd_ds,
	.clk_enable_deassert = o3_plat_clk_enable_deassert,
	.clk_disable_assert = o3_plat_clk_disable_assert,
	.smmu_config = o3_plat_smmu_config,
	.global_setting_enable = o3_plat_global_setting_enable,
};
