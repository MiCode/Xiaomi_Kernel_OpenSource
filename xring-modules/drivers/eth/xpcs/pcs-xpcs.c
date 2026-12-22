// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2020 Synopsys, Inc. and/or its affiliates.
 * Synopsys DesignWare XPCS helpers
 *
 * Author: Jose Abreu <Jose.Abreu@synopsys.com>
 */

#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/firmware.h>
#include <linux/mdio.h>
#include <linux/of.h>
#include <linux/of_mdio.h>
#include <linux/phy.h>
#include <linux/phylink.h>
#include <linux/platform_device.h>
#include <linux/property.h>
#include <linux/pcs/pcs-xpcs.h>
#include <linux/reset.h>

#include "pcs-xpcs.h"
#include "xpcs-xring.h"
#include "dwc_c20mpsr_phy_x1_ns_pcs_raw_sram.h"

#define phylink_pcs_to_xpcs(pl_pcs) \
	container_of((pl_pcs), struct dw_xpcs, pcs)

static const int xpcs_usxgmii_features[] = {
	ETHTOOL_LINK_MODE_Pause_BIT,
	ETHTOOL_LINK_MODE_Asym_Pause_BIT,
	ETHTOOL_LINK_MODE_Autoneg_BIT,
	ETHTOOL_LINK_MODE_1000baseKX_Full_BIT,
	ETHTOOL_LINK_MODE_10000baseKX4_Full_BIT,
	ETHTOOL_LINK_MODE_10000baseKR_Full_BIT,
	ETHTOOL_LINK_MODE_2500baseX_Full_BIT,
	__ETHTOOL_LINK_MODE_MASK_NBITS,
};

static const int xpcs_10gkr_features[] = {
	ETHTOOL_LINK_MODE_Pause_BIT,
	ETHTOOL_LINK_MODE_Asym_Pause_BIT,
	ETHTOOL_LINK_MODE_10000baseKR_Full_BIT,
	__ETHTOOL_LINK_MODE_MASK_NBITS,
};

static const int xpcs_xlgmii_features[] = {
	ETHTOOL_LINK_MODE_Pause_BIT,
	ETHTOOL_LINK_MODE_Asym_Pause_BIT,
	ETHTOOL_LINK_MODE_25000baseCR_Full_BIT,
	ETHTOOL_LINK_MODE_25000baseKR_Full_BIT,
	ETHTOOL_LINK_MODE_25000baseSR_Full_BIT,
	ETHTOOL_LINK_MODE_40000baseKR4_Full_BIT,
	ETHTOOL_LINK_MODE_40000baseCR4_Full_BIT,
	ETHTOOL_LINK_MODE_40000baseSR4_Full_BIT,
	ETHTOOL_LINK_MODE_40000baseLR4_Full_BIT,
	ETHTOOL_LINK_MODE_50000baseCR2_Full_BIT,
	ETHTOOL_LINK_MODE_50000baseKR2_Full_BIT,
	ETHTOOL_LINK_MODE_50000baseSR2_Full_BIT,
	ETHTOOL_LINK_MODE_50000baseKR_Full_BIT,
	ETHTOOL_LINK_MODE_50000baseSR_Full_BIT,
	ETHTOOL_LINK_MODE_50000baseCR_Full_BIT,
	ETHTOOL_LINK_MODE_50000baseLR_ER_FR_Full_BIT,
	ETHTOOL_LINK_MODE_50000baseDR_Full_BIT,
	ETHTOOL_LINK_MODE_100000baseKR4_Full_BIT,
	ETHTOOL_LINK_MODE_100000baseSR4_Full_BIT,
	ETHTOOL_LINK_MODE_100000baseCR4_Full_BIT,
	ETHTOOL_LINK_MODE_100000baseLR4_ER4_Full_BIT,
	ETHTOOL_LINK_MODE_100000baseKR2_Full_BIT,
	ETHTOOL_LINK_MODE_100000baseSR2_Full_BIT,
	ETHTOOL_LINK_MODE_100000baseCR2_Full_BIT,
	ETHTOOL_LINK_MODE_100000baseLR2_ER2_FR2_Full_BIT,
	ETHTOOL_LINK_MODE_100000baseDR2_Full_BIT,
	__ETHTOOL_LINK_MODE_MASK_NBITS,
};

static const int xpcs_10gbaser_features[] = {
	ETHTOOL_LINK_MODE_Pause_BIT,
	ETHTOOL_LINK_MODE_Asym_Pause_BIT,
	ETHTOOL_LINK_MODE_10000baseSR_Full_BIT,
	ETHTOOL_LINK_MODE_10000baseLR_Full_BIT,
	ETHTOOL_LINK_MODE_10000baseLRM_Full_BIT,
	ETHTOOL_LINK_MODE_10000baseER_Full_BIT,
	__ETHTOOL_LINK_MODE_MASK_NBITS,
};

static const int xpcs_sgmii_features[] = {
	ETHTOOL_LINK_MODE_Pause_BIT,
	ETHTOOL_LINK_MODE_Asym_Pause_BIT,
	ETHTOOL_LINK_MODE_Autoneg_BIT,
	ETHTOOL_LINK_MODE_1000baseT_Half_BIT,
	ETHTOOL_LINK_MODE_1000baseT_Full_BIT,
	ETHTOOL_LINK_MODE_2500baseT_Full_BIT,
	__ETHTOOL_LINK_MODE_MASK_NBITS,
};

static const int xpcs_1000basex_features[] = {
	ETHTOOL_LINK_MODE_Pause_BIT,
	ETHTOOL_LINK_MODE_Asym_Pause_BIT,
	ETHTOOL_LINK_MODE_Autoneg_BIT,
	ETHTOOL_LINK_MODE_1000baseX_Full_BIT,
	__ETHTOOL_LINK_MODE_MASK_NBITS,
};

static const int xpcs_2500basex_features[] = {
	ETHTOOL_LINK_MODE_Pause_BIT,
	ETHTOOL_LINK_MODE_Asym_Pause_BIT,
	ETHTOOL_LINK_MODE_Autoneg_BIT,
	ETHTOOL_LINK_MODE_2500baseX_Full_BIT,
	ETHTOOL_LINK_MODE_2500baseT_Full_BIT,
	__ETHTOOL_LINK_MODE_MASK_NBITS,
};

struct dw_xpcs_compat {
	phy_interface_t interface;
	const int *supported;
	int an_mode;
	int (*pma_config)(struct dw_xpcs *xpcs);
};

struct dw_xpcs_desc {
	u32 id;
	u32 mask;
	const struct dw_xpcs_compat *compat;
};

static struct device *mdev;
static const struct dw_xpcs_compat *
xpcs_find_compat(const struct dw_xpcs_desc *desc, phy_interface_t interface)
{
	const struct dw_xpcs_compat *compat;

	for (compat = desc->compat; compat->supported; compat++)
		if (compat->interface == interface)
			return compat;

	return NULL;
}

struct phylink_pcs *xpcs_to_phylink_pcs(struct dw_xpcs *xpcs)
{
	return &xpcs->pcs;
}
EXPORT_SYMBOL_GPL(xpcs_to_phylink_pcs);

int xpcs_get_an_mode(struct dw_xpcs *xpcs, phy_interface_t interface)
{
	const struct dw_xpcs_compat *compat;

	compat = xpcs_find_compat(xpcs->desc, interface);
	if (!compat)
		return -ENODEV;

	return compat->an_mode;
}
EXPORT_SYMBOL_GPL(xpcs_get_an_mode);

static bool __xpcs_linkmode_supported(const struct dw_xpcs_compat *compat,
				      enum ethtool_link_mode_bit_indices linkmode)
{
	int i;

	for (i = 0; compat->supported[i] != __ETHTOOL_LINK_MODE_MASK_NBITS; i++)
		if (compat->supported[i] == linkmode)
			return true;

	return false;
}

#define xpcs_linkmode_supported(compat, mode) \
	__xpcs_linkmode_supported(compat, ETHTOOL_LINK_MODE_ ## mode ## _BIT)

int xpcs_read(struct dw_xpcs *xpcs, u32 reg)
{
	return mdiodev_read(xpcs->mdiodev, reg);
}

int xpcs_write(struct dw_xpcs *xpcs, u32 reg, u16 val)
{
	return mdiodev_write(xpcs->mdiodev, reg, val);
}

static int xpcs_modify_changed(struct dw_xpcs *xpcs, u32 reg, u16 mask, u16 set)
{
	return mdiodev_c45_modify_changed(xpcs->mdiodev, MDIO_MMD_PCS, reg, mask, set);
}

static int xpcs_read_vendor(struct dw_xpcs *xpcs, u32 reg)
{
	return xpcs_read(xpcs, DW_VENDOR | reg);
}

static int xpcs_write_vendor(struct dw_xpcs *xpcs, int reg,
				 u16 val)
{
	return xpcs_write(xpcs, DW_VENDOR | reg, val);
}

int xpcs_read_vpcs(struct dw_xpcs *xpcs, int reg)
{
	return xpcs_read_vendor(xpcs, reg);
}

int xpcs_write_vpcs(struct dw_xpcs *xpcs, int reg, u16 val)
{
	return xpcs_write_vendor(xpcs, reg, val);
}

static int xpcs_poll_reset(struct dw_xpcs *xpcs)
{
	/* Poll until the reset bit clears (50ms per retry == 0.6 sec) */
	unsigned int retries = 12;
	int ret;

	do {
		msleep(50);
		ret = xpcs_read(xpcs, SR_MII_CTRL);
		if (ret < 0) {
			dev_err(&xpcs->mdiodev->dev, "Failed to read PCS SR_MII_CTRL\n");
			return ret;
		}
	} while (ret & DW_XPCS_SW_RST && --retries);

	return (ret & DW_XPCS_SW_RST) ? -ETIMEDOUT : 0;
}

static int xpcs_soft_reset(struct dw_xpcs *xpcs)
{
	int ret;

	ret = xpcs_write(xpcs, SR_MII_CTRL, DW_XPCS_SW_RST);
	if (ret < 0)
		return ret;

	return xpcs_poll_reset(xpcs);
}

#define xpcs_warn(__xpcs, __state, __args...) \
({ \
	if ((__state)->link) \
		dev_warn(&(__xpcs)->mdiodev->dev, ##__args); \
})

static int xpcs_read_fault_c73(struct dw_xpcs *xpcs,
				   struct phylink_link_state *state,
				   u16 pcs_stat1)
{
	int ret;

	if (pcs_stat1 & MDIO_STAT1_FAULT) {
		xpcs_warn(xpcs, state, "Link fault condition detected!\n");
		return -EFAULT;
	}

	ret = xpcs_read(xpcs, MDIO_STAT2);
	if (ret < 0)
		return ret;

	if (ret & MDIO_STAT2_RXFAULT)
		xpcs_warn(xpcs, state, "Receiver fault detected!\n");
	if (ret & MDIO_STAT2_TXFAULT)
		xpcs_warn(xpcs, state, "Transmitter fault detected!\n");

	ret = xpcs_read_vendor(xpcs, DW_VR_XS_PCS_DIG_STS);
	if (ret < 0)
		return ret;

	if (ret & DW_RXFIFO_ERR) {
		xpcs_warn(xpcs, state, "FIFO fault condition detected!\n");
		return -EFAULT;
	}

	ret = xpcs_read(xpcs, MDIO_PCS_10GBRT_STAT1);
	if (ret < 0)
		return ret;

	if (!(ret & MDIO_PCS_10GBRT_STAT1_BLKLK))
		xpcs_warn(xpcs, state, "Link is not locked!\n");

	ret = xpcs_read(xpcs, MDIO_PCS_10GBRT_STAT2);
	if (ret < 0)
		return ret;

	if (ret & MDIO_PCS_10GBRT_STAT2_ERR) {
		xpcs_warn(xpcs, state, "Link has errors!\n");
		return -EFAULT;
	}

	return 0;
}

static void xpcs_config_usxgmii(struct dw_xpcs *xpcs, int speed)
{
	int ret, speed_sel;

	switch (speed) {
	case SPEED_10:
		speed_sel = DW_USXGMII_10;
		break;
	case SPEED_100:
		speed_sel = DW_USXGMII_100;
		break;
	case SPEED_1000:
		speed_sel = DW_USXGMII_1000;
		break;
	case SPEED_2500:
		speed_sel = DW_USXGMII_2500;
		break;
	case SPEED_5000:
		speed_sel = DW_USXGMII_5000;
		break;
	case SPEED_10000:
		speed_sel = DW_USXGMII_10000;
		break;
	default:
		/* Nothing to do here */
		return;
	}

	ret = xpcs_read_vpcs(xpcs, SR_MII_CTRL);
	if (ret < 0)
		goto out;

	ret = xpcs_write_vpcs(xpcs, SR_MII_CTRL, ret | DW_USXGMII_EN);
	if (ret < 0)
		goto out;

	ret = xpcs_read(xpcs, SR_MII_CTRL);
	if (ret < 0)
		goto out;

	ret &= ~DW_USXGMII_SS_MASK;
	ret |= speed_sel | DW_USXGMII_FULL;

	ret = xpcs_write(xpcs, SR_MII_CTRL, ret);
	if (ret < 0)
		goto out;

	ret = xpcs_read_vpcs(xpcs, SR_MII_CTRL);
	if (ret < 0)
		goto out;

	ret = xpcs_write_vpcs(xpcs, SR_MII_CTRL, ret | DW_USXGMII_RST);
	if (ret < 0)
		goto out;

	return;

out:
	pr_err("%s: XPCS access returned %pe\n", __func__, ERR_PTR(ret));
}

static int _xpcs_config_aneg_c73(struct dw_xpcs *xpcs,
				 const struct dw_xpcs_compat *compat)
{
	int adv;

	/* SR_AN_ADV */
	adv = DW_C73_AN_ADV_FD;
	if (xpcs_linkmode_supported(compat, Pause))
		adv |= DW_C73_PAUSE;
	if (xpcs_linkmode_supported(compat, Asym_Pause))
		adv |= DW_C73_ASYM_PAUSE;

	return xpcs_write(xpcs, SR_MII_AN_ADV, adv);
}

static int xpcs_config_aneg_c73(struct dw_xpcs *xpcs,
				const struct dw_xpcs_compat *compat)
{
	return _xpcs_config_aneg_c73(xpcs, compat);
}

static int xpcs_aneg_done_c73(struct dw_xpcs *xpcs,
				  struct phylink_link_state *state,
				  const struct dw_xpcs_compat *compat, u16 an_stat1)
{
	return 0;
}

static int xpcs_read_lpa_c73(struct dw_xpcs *xpcs,
				 struct phylink_link_state *state, u16 an_stat1)
{
	return 0;
}

static int xpcs_get_max_xlgmii_speed(struct dw_xpcs *xpcs,
					 struct phylink_link_state *state)
{
	unsigned long *adv = state->advertising;
	int speed = SPEED_UNKNOWN;
	int bit;

	for_each_set_bit(bit, adv, __ETHTOOL_LINK_MODE_MASK_NBITS) {
		int new_speed = SPEED_UNKNOWN;

		switch (bit) {
		case ETHTOOL_LINK_MODE_25000baseCR_Full_BIT:
		case ETHTOOL_LINK_MODE_25000baseKR_Full_BIT:
		case ETHTOOL_LINK_MODE_25000baseSR_Full_BIT:
			new_speed = SPEED_25000;
			break;
		case ETHTOOL_LINK_MODE_40000baseKR4_Full_BIT:
		case ETHTOOL_LINK_MODE_40000baseCR4_Full_BIT:
		case ETHTOOL_LINK_MODE_40000baseSR4_Full_BIT:
		case ETHTOOL_LINK_MODE_40000baseLR4_Full_BIT:
			new_speed = SPEED_40000;
			break;
		case ETHTOOL_LINK_MODE_50000baseCR2_Full_BIT:
		case ETHTOOL_LINK_MODE_50000baseKR2_Full_BIT:
		case ETHTOOL_LINK_MODE_50000baseSR2_Full_BIT:
		case ETHTOOL_LINK_MODE_50000baseKR_Full_BIT:
		case ETHTOOL_LINK_MODE_50000baseSR_Full_BIT:
		case ETHTOOL_LINK_MODE_50000baseCR_Full_BIT:
		case ETHTOOL_LINK_MODE_50000baseLR_ER_FR_Full_BIT:
		case ETHTOOL_LINK_MODE_50000baseDR_Full_BIT:
			new_speed = SPEED_50000;
			break;
		case ETHTOOL_LINK_MODE_100000baseKR4_Full_BIT:
		case ETHTOOL_LINK_MODE_100000baseSR4_Full_BIT:
		case ETHTOOL_LINK_MODE_100000baseCR4_Full_BIT:
		case ETHTOOL_LINK_MODE_100000baseLR4_ER4_Full_BIT:
		case ETHTOOL_LINK_MODE_100000baseKR2_Full_BIT:
		case ETHTOOL_LINK_MODE_100000baseSR2_Full_BIT:
		case ETHTOOL_LINK_MODE_100000baseCR2_Full_BIT:
		case ETHTOOL_LINK_MODE_100000baseLR2_ER2_FR2_Full_BIT:
		case ETHTOOL_LINK_MODE_100000baseDR2_Full_BIT:
			new_speed = SPEED_100000;
			break;
		default:
			continue;
		}

		if (new_speed > speed)
			speed = new_speed;
	}

	return speed;
}

static void xpcs_resolve_pma(struct dw_xpcs *xpcs,
				 struct phylink_link_state *state)
{
	state->pause = MLO_PAUSE_TX | MLO_PAUSE_RX;
	state->duplex = DUPLEX_FULL;

	switch (state->interface) {
	case PHY_INTERFACE_MODE_10GKR:
		state->speed = SPEED_10000;
		break;
	case PHY_INTERFACE_MODE_XLGMII:
		state->speed = xpcs_get_max_xlgmii_speed(xpcs, state);
		break;
	default:
		state->speed = SPEED_UNKNOWN;
		break;
	}
}

static int xpcs_validate(struct phylink_pcs *pcs, unsigned long *supported,
			 const struct phylink_link_state *state)
{
	__ETHTOOL_DECLARE_LINK_MODE_MASK(xpcs_supported) = { 0, };
	const struct dw_xpcs_compat *compat;
	struct dw_xpcs *xpcs;
	int i;

	xpcs = phylink_pcs_to_xpcs(pcs);
	compat = xpcs_find_compat(xpcs->desc, state->interface);
	if (!compat)
		return -EINVAL;

	/* Populate the supported link modes for this PHY interface type.
	 * FIXME: what about the port modes and autoneg bit? This masks
	 * all those away.
	 */
	for (i = 0; compat->supported[i] != __ETHTOOL_LINK_MODE_MASK_NBITS; i++)
		set_bit(compat->supported[i], xpcs_supported);

	linkmode_and(supported, supported, xpcs_supported);

	return 0;
}

static void xpcs_get_interfaces(struct dw_xpcs *xpcs, unsigned long *interfaces)
{
	const struct dw_xpcs_compat *compat;

	for (compat = xpcs->desc->compat; compat->supported; compat++)
		__set_bit(compat->interface, interfaces);
}

static int xpcs_powerup_state_poll(struct dw_xpcs *xpcs, u32 state)
{
	int ret;
	int retry = 1000;

	do {
		ret = xpcs_read(xpcs, VR_MII_DIG_STS);
		if (ret < 0)
			return ret;

		if ((ret & DW_PSEQ_ST) == state)
			return 0;

		fsleep(100);
	} while (--retry);

	return -ETIMEDOUT;
}

static int xpcs_config_c37_sgmii_speed(struct dw_xpcs *xpcs,
					 unsigned int neg_mode)
{
	int ret, mdio_ctrl;
	struct mdio_device *mdiodev = xpcs->mdiodev;
	struct xr_dw_xpcs *pxpcs = mdiodev->bus->priv;

	/* Config VR_MII_DIG_CTRL1 */
	ret = xpcs_read(xpcs, VR_MII_DIG_CTRL1);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "%s: Failed to read DIG_CTRL1\n", __func__);
		return ret;
	}

	if (pxpcs->speed == SPEED_1000)
		ret &= ~DW_VR_MII_DIG_CTRL1_2G5_EN;
	else if (pxpcs->speed == SPEED_2500)
		ret |= DW_VR_MII_DIG_CTRL1_2G5_EN;

	ret = xpcs_write(xpcs, VR_MII_DIG_CTRL1, ret);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "%s: Failed to write DIG_CTRL1\n", __func__);
		return ret;
	}

	/* Config VR_MII_DIG_CTRL3 */
	ret = xpcs_read(xpcs, VR_MII_DIG_CTRL3);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "%s: Failed to read DIG_CTRL3\n", __func__);
		return ret;
	}

	if (pxpcs->speed == SPEED_1000)
		ret &= ~DW_VR_MII_DIG_CTRL3_2G5_EN;
	else if (pxpcs->speed == SPEED_2500)
#ifdef CONFIG_XRING_XGMAC_2G5_XGMII_MODE
		ret |= DW_VR_MII_DIG_CTRL3_2G5_EN;
#else
		ret &= ~DW_VR_MII_DIG_CTRL3_2G5_EN;
#endif
	ret = xpcs_write(xpcs, VR_MII_DIG_CTRL3, ret);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "speed:2500 Failed to write DIG_CTRL3\n");
		return ret;
	}

	/* Config SR_MII_CTRL */
	mdio_ctrl = xpcs_read(xpcs, SR_MII_CTRL);
	if (mdio_ctrl < 0) {
		dev_err(&mdiodev->dev, "Failed to read SR_MII_CTRL\n");
		return mdio_ctrl;
	}

	mdio_ctrl |= SGMII_DUPLEX_FULL;
	if ((pxpcs->speed == SPEED_1000) || (pxpcs->speed == SPEED_2500))  {
		mdio_ctrl |= SGMII_SPEED_SS6;
		mdio_ctrl &= ~SGMII_SPEED_SS13;
	}
	ret = xpcs_write(xpcs, SR_MII_CTRL, mdio_ctrl);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to write MDIO_CTRL\n");
		return ret;
	}

	if (pxpcs->speed == SPEED_1000) {
		/* 1G GMII */
		ret = DW_ETH_SCTRL_CMN_CNTX_SEL_1G_2G5 | DW_ETH_SCTRL_MPLLB_CNTX_SEL_1G |
				DW_ETH_SCTRL_TX_CNTX_SEL_1G | DW_ETH_SCTRL_RX_CNTX_SEL_1G;
	} else if (pxpcs->speed == SPEED_2500) {
		/* 2.5G GMII */
		ret = DW_ETH_SCTRL_CMN_CNTX_SEL_1G_2G5 | DW_ETH_SCTRL_MPLLB_CNTX_SEL_2G5 |
				DW_ETH_SCTRL_TX_CNTX_SEL_2G5 | DW_ETH_SCTRL_RX_CNTX_SEL_2G5;
	}
	writel(ret, pxpcs->sctrl_base + ETH_SCTRL_CFG52);


	/* Config VR_MII_DBG_CTRL */
	ret = xpcs_read(xpcs, VR_MII_DBG_CTRL);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to read DBG_CTRL\n");
		return ret;
	}

	if (pxpcs->speed == SPEED_1000)
		ret &= ~DW_VR_MII_DBG_CTRL_LOS_SEL;
	else if (pxpcs->speed == SPEED_2500)
		ret |= DW_VR_MII_DBG_CTRL_LOS_SEL;

	ret = xpcs_write(xpcs, VR_MII_DBG_CTRL, ret);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to write DBG_CTRL\n");
		return ret;
	}

	/* Config VR_MII_Consumer_10G_RX_SIGDET_CTRL */
	ret = xpcs_read(xpcs, VR_MII_Consumer_10G_RX_SIGDET_CTRL);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to read Consumer_10G_RX_SIGDET_CTRL\n");
		return ret;
	}

	if (pxpcs->speed == SPEED_1000) {
		ret |= DW_10G_RX_SIGDET_CTRL_LF_EN0;
		ret &= ~DW_10G_RX_SIGDET_CTRL_HF_EN0;
	} else if (pxpcs->speed == SPEED_2500) {
		ret &= ~DW_10G_RX_SIGDET_CTRL_LF_EN0;
		ret |= DW_10G_RX_SIGDET_CTRL_HF_EN0;
	}
	ret |= DW_10G_RX_SIGDET_CTRL_HF_FLT_DIS0;

	ret = xpcs_write(xpcs, VR_MII_Consumer_10G_RX_SIGDET_CTRL, ret);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to write Consumer_10G_RX_SIGDET_CTRL\n");
		return ret;
	}

	/* Config SR_MII_CTRL LPM Down */
	mdio_ctrl |= DW_SR_MII_CTRL_LPM;
	ret = xpcs_write(xpcs, SR_MII_CTRL, mdio_ctrl);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to write MDIO_CTRL\n");
		return ret;
	}

	ret = xpcs_powerup_state_poll(xpcs, DW_PSEQ_ST_POWERDN);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to power up\n");
		return ret;
	}

	/* Config SR_MII_CTRL LPM Up */
	mdio_ctrl &= ~DW_SR_MII_CTRL_LPM;
	ret = xpcs_write(xpcs, SR_MII_CTRL, mdio_ctrl);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to write MDIO_CTRL\n");
		return ret;
	}

	ret = xpcs_powerup_state_poll(xpcs, DW_PSEQ_ST_GOOD);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to power up\n");
		return ret;
	}

	return ret;
}

static int xpcs_config_c37_sgmii_aneg(struct dw_xpcs *xpcs,
					  unsigned int neg_mode)
{
	int ret, tx_conf;
	struct mdio_device *mdiodev = xpcs->mdiodev;

	/* Config VR_MII_AN_CTRL */
	ret = xpcs_read(xpcs, VR_MII_AN_CTRL);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to read AN_CTRL\n");
		return ret;
	}

	ret &= ~(DW_VR_MII_PCS_MODE_MASK | DW_VR_MII_TX_CONFIG_MASK);
	ret |= (DW_VR_MII_PCS_MODE_C37_SGMII <<
		DW_VR_MII_AN_CTRL_PCS_MODE_SHIFT &
		DW_VR_MII_PCS_MODE_MASK);

	tx_conf = DW_VR_MII_TX_CONFIG_MAC_SIDE_SGMII;

	if (!xpcs->pcs.poll)
		ret |= DW_VR_MII_AN_INTR_EN;

	ret |= tx_conf << DW_VR_MII_AN_CTRL_TX_CONFIG_SHIFT &
		DW_VR_MII_TX_CONFIG_MASK;
	ret |= DW_VR_MII_AN_CTRL_8BIT;
	ret = xpcs_write(xpcs, VR_MII_AN_CTRL, ret);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to write AN_CTRL\n");
		return ret;
	}

	/* Config VR_MII_DIG_CTRL1 */
	ret = xpcs_read(xpcs, VR_MII_DIG_CTRL1);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to read DIG_CTRL1\n");
		return ret;
	}

	//if (neg_mode == PHYLINK_PCS_NEG_INBAND_ENABLED)
		ret |= DW_VR_MII_DIG_CTRL1_MAC_AUTO_SW;
	//else
	//	ret &= ~DW_VR_MII_DIG_CTRL1_MAC_AUTO_SW;

	ret = xpcs_write(xpcs, VR_MII_DIG_CTRL1, ret);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to write DIG_CTRL1\n");
		return ret;
	}

	return ret;
}

static int xpcs_config_c37_sgmii(struct dw_xpcs *xpcs,
					  unsigned int neg_mode)
{
	int ret, mdio_ctrl;
	struct mdio_device *mdiodev = xpcs->mdiodev;
	struct xr_dw_xpcs *pxpcs = mdiodev->bus->priv;

	/* For AN for C37 SGMII mode, the settings are :-
	 * 1) VR_MII_MMD_CTRL Bit(12) [AN_ENABLE] = 0b (Disable SGMII AN in case
		  it is already enabled)
	 * 2) VR_MII_AN_CTRL Bit(2:1)[PCS_MODE] = 10b (SGMII AN)
	 * 3) VR_MII_AN_CTRL Bit(3) [TX_CONFIG] = 0b (MAC side SGMII)
	 *    DW xPCS used with DW EQoS MAC is always MAC side SGMII.
	 * 4) VR_MII_DIG_CTRL1 Bit(9) [MAC_AUTO_SW] = 1b (Automatic
	 *    speed/duplex mode change by HW after SGMII AN complete)
	 * 5) VR_MII_MMD_CTRL Bit(12) [AN_ENABLE] = 1b (Enable SGMII AN)
	 *
	 * Note: Since it is MAC side SGMII, there is no need to set
	 *	 SR_MII_AN_ADV. MAC side SGMII receives AN Tx Config from
	 *	 PHY about the link state change after C28 AN is completed
	 *	 between PHY and Link Partner. There is also no need to
	 *	 trigger AN restart for MAC-side SGMII.
	 */
	mdio_ctrl = xpcs_read(xpcs, SR_MII_CTRL);
	if (mdio_ctrl < 0) {
		dev_err(&mdiodev->dev, "Failed to read MDIO_CTRL\n");
		return mdio_ctrl;
	}

	if (mdio_ctrl & AN_CL37_EN) {
		ret = xpcs_write(xpcs, SR_MII_CTRL,
				 mdio_ctrl & ~AN_CL37_EN);
		if (ret < 0) {
			dev_err(&mdiodev->dev, "Failed to disable SGMII AN\n");
			return ret;
		}
	}

	if (pxpcs->speed != SPEED_2500) {
		ret = xpcs_config_c37_sgmii_aneg(xpcs, neg_mode);
		if (ret < 0) {
			dev_err(&mdiodev->dev, "Failed to config SGMII AN\n");
			return ret;
		}
	}

	ret = xpcs_config_c37_sgmii_speed(xpcs, neg_mode);
	if (ret < 0) {
		dev_err(&mdiodev->dev, "Failed to config SGMII speed\n");
		return ret;
	}

	/* Config VR_MII_LINK_TIMER_CTRL */
	if (pxpcs->speed == SPEED_2500) {
		ret = SGMII_2G5_1MS_600US;
		ret = xpcs_write(xpcs, VR_MII_LINK_TIMER_CTRL, ret);
		if (ret < 0) {
			dev_err(&mdiodev->dev, "Failed to write LINK_TIMER_CTRL\n");
			return ret;
		}

		ret = xpcs_read(xpcs, VR_MII_DIG_CTRL1);
		if (ret < 0) {
			dev_err(&mdiodev->dev, "Failed to read DIG_CTRL1\n");
			return ret;
		}

		ret |= DW_VR_MII_DIG_CTRL1_CL37_TMR_OVR_RIDE;
		ret = xpcs_write(xpcs, VR_MII_DIG_CTRL1, ret);
		if (ret < 0) {
			dev_err(&mdiodev->dev, "Failed to write DIG_CTRL1\n");
			return ret;
		}
	}

	/* Enable SGMII AN */
	if (/*(neg_mode == PHYLINK_PCS_NEG_INBAND_ENABLED) &&*/ (pxpcs->speed != SPEED_2500)) {
		mdio_ctrl = xpcs_read(xpcs, SR_MII_CTRL);
		mdio_ctrl |= AN_CL37_EN;

		dev_info(&mdiodev->dev, "%s: mdio_ctrl=>SR_MII_CTRL: 0x%x\n", __func__, mdio_ctrl);

		ret = xpcs_write(xpcs, SR_MII_CTRL, mdio_ctrl);
		if (ret < 0) {
			dev_err(&mdiodev->dev, "Failed to write MDIO_CTRL\n");
			return ret;
		}

		dev_info(&mdiodev->dev, "%s: xpcs_read(SR_MII_CTRL): 0x%x\n", __func__, xpcs_read(xpcs, SR_MII_CTRL));
	}

	return ret;
}

static int xpcs_config_aneg_c37_1000basex(struct dw_xpcs *xpcs,
					  unsigned int neg_mode,
					  const unsigned long *advertising)
{
	phy_interface_t interface = PHY_INTERFACE_MODE_1000BASEX;
	int ret, mdio_ctrl, adv;
	bool changed = 0;

	/* According to Chap 7.12, to set 1000BASE-X C37 AN, AN must
	 * be disabled first:-
	 * 1) VR_MII_MMD_CTRL Bit(12)[AN_ENABLE] = 0b
	 * 2) VR_MII_AN_CTRL Bit(2:1)[PCS_MODE] = 00b (1000BASE-X C37)
	 */
	mdio_ctrl = xpcs_read(xpcs, SR_MII_CTRL);
	if (mdio_ctrl < 0)
		return mdio_ctrl;

	if (mdio_ctrl & AN_CL37_EN) {
		ret = xpcs_write(xpcs, SR_MII_CTRL,
				 mdio_ctrl & ~AN_CL37_EN);
		if (ret < 0)
			return ret;
	}

	ret = xpcs_read(xpcs, VR_MII_AN_CTRL);
	if (ret < 0)
		return ret;

	ret &= ~DW_VR_MII_PCS_MODE_MASK;
	if (!xpcs->pcs.poll)
		ret |= DW_VR_MII_AN_INTR_EN;
	ret = xpcs_write(xpcs, VR_MII_AN_CTRL, ret);
	if (ret < 0)
		return ret;

	/* Check for advertising changes and update the C45 MII ADV
	 * register accordingly.
	 */
	adv = phylink_mii_c22_pcs_encode_advertisement(interface,
							   advertising);
	if (adv >= 0) {
		ret = xpcs_modify_changed(xpcs, MII_ADVERTISE, 0xffff, adv);
		if (ret < 0)
			return ret;

		changed = ret;
	}

	/* Clear CL37 AN complete status */
	ret = xpcs_write(xpcs, VR_MII_AN_INTR_STS, 0);
	if (ret < 0)
		return ret;

	if (neg_mode == PHYLINK_PCS_NEG_INBAND_ENABLED) {
		ret = xpcs_write(xpcs, SR_MII_CTRL,
				 mdio_ctrl | AN_CL37_EN);
		if (ret < 0)
			return ret;
	}

	return changed;
}

static int xpcs_config_2500basex(struct dw_xpcs *xpcs)
{
	int ret;

	ret = xpcs_read(xpcs, VR_MII_DIG_CTRL1);
	if (ret < 0)
		return ret;
	ret |= DW_VR_MII_DIG_CTRL1_2G5_EN;
	ret &= ~DW_VR_MII_DIG_CTRL1_MAC_AUTO_SW;
	ret = xpcs_write(xpcs, VR_MII_DIG_CTRL1, ret);
	if (ret < 0)
		return ret;

	ret = xpcs_read(xpcs, SR_MII_CTRL);
	if (ret < 0)
		return ret;
	ret &= ~AN_CL37_EN;
	ret |= SGMII_SPEED_SS6;
	ret &= ~SGMII_SPEED_SS13;
	return xpcs_write(xpcs, SR_MII_CTRL, ret);
}

static int xpcs_do_config(struct dw_xpcs *xpcs, phy_interface_t interface,
		   const unsigned long *advertising, unsigned int neg_mode)
{
	const struct dw_xpcs_compat *compat;
	int ret;

	compat = xpcs_find_compat(xpcs->desc, interface);
	if (!compat)
		return -ENODEV;

	switch (compat->an_mode) {
	case DW_10GBASER:
		break;

	case DW_AN_C73:
		if (neg_mode == PHYLINK_PCS_NEG_INBAND_ENABLED) {
			ret = xpcs_config_aneg_c73(xpcs, compat);
			if (ret)
				return ret;
		}
		break;

	case DW_AN_C37_SGMII:
		ret = xpcs_config_c37_sgmii(xpcs, neg_mode);
		if (ret)
			return ret;
		break;

	case DW_AN_C37_1000BASEX:
		ret = xpcs_config_aneg_c37_1000basex(xpcs, neg_mode,
							 advertising);
		if (ret)
			return ret;
		break;

	case DW_2500BASEX:
		ret = xpcs_config_2500basex(xpcs);
		if (ret)
			return ret;
		break;
	default:
		return -EINVAL;
	}

	if (compat->pma_config) {
		ret = compat->pma_config(xpcs);
		if (ret)
			return ret;
	}

	return 0;
}

static int xpcs_config(struct phylink_pcs *pcs, unsigned int neg_mode,
			   phy_interface_t interface,
			   const unsigned long *advertising,
			   bool permit_pause_to_mac)
{
	struct dw_xpcs *xpcs = phylink_pcs_to_xpcs(pcs);

	return xpcs_do_config(xpcs, interface, advertising, neg_mode);
}

static int xpcs_get_state_c73(struct dw_xpcs *xpcs,
				  struct phylink_link_state *state,
				  const struct dw_xpcs_compat *compat)
{
	bool an_enabled;
	int pcs_stat1;
	int an_stat1;
	int ret;

	/* The link status bit is latching-low, so it is important to
	 * avoid unnecessary re-reads of this register to avoid missing
	 * a link-down event.
	 */
	pcs_stat1 = xpcs_read(xpcs, MDIO_STAT1);
	if (pcs_stat1 < 0) {
		state->link = false;
		return pcs_stat1;
	}

	/* Link needs to be read first ... */
	state->link = !!(pcs_stat1 & MDIO_STAT1_LSTATUS);

	/* ... and then we check the faults. */
	ret = xpcs_read_fault_c73(xpcs, state, pcs_stat1);
	if (ret) {
		ret = xpcs_soft_reset(xpcs);
		if (ret)
			return ret;

		state->link = 0;

		return xpcs_do_config(xpcs, state->interface, NULL,
					  PHYLINK_PCS_NEG_INBAND_ENABLED);
	}

	/* There is no point doing anything else if the link is down. */
	if (!state->link)
		return 0;

	an_enabled = linkmode_test_bit(ETHTOOL_LINK_MODE_Autoneg_BIT,
					   state->advertising);
	if (an_enabled) {
		/* The link status bit is latching-low, so it is important to
		 * avoid unnecessary re-reads of this register to avoid missing
		 * a link-down event.
		 */
		an_stat1 = xpcs_read(xpcs, MDIO_STAT1);
		if (an_stat1 < 0) {
			state->link = false;
			return an_stat1;
		}

		state->an_complete = xpcs_aneg_done_c73(xpcs, state, compat,
							an_stat1);
		if (!state->an_complete) {
			state->link = false;
			return 0;
		}

		ret = xpcs_read_lpa_c73(xpcs, state, an_stat1);
		if (ret < 0) {
			state->link = false;
			return ret;
		}

		phylink_resolve_c73(state);
	} else {
		xpcs_resolve_pma(xpcs, state);
	}

	return 0;
}

static int xpcs_get_state_c37_sgmii(struct dw_xpcs *xpcs,
					struct phylink_link_state *state)
{
	int ret;
	struct mdio_device *mdiodev = xpcs->mdiodev;
	struct xr_dw_xpcs *pxpcs = mdiodev->bus->priv;

	/* Reset link_state */
	state->link = false;
	state->speed = SPEED_UNKNOWN;
	state->duplex = DUPLEX_UNKNOWN;
	state->pause = 0;

	/* For C37 SGMII mode, we check VR_MII_AN_INTR_STS for link
	 * status, speed and duplex.
	 */
	ret = xpcs_read(xpcs, VR_MII_AN_INTR_STS);
	if (ret < 0)
		return ret;

	if (ret & DW_VR_MII_C37_ANSGM_SP_LNKSTS) {
		int speed_value;

		state->link = true;

		/* F3 only support 1G and 2.5G, and can't negotiation */
		if (pxpcs->speed > 0) {
			speed_value = (ret & DW_VR_MII_AN_STS_C37_ANSGM_SP) >>
					DW_VR_MII_AN_STS_C37_ANSGM_SP_SHIFT;
			if (speed_value == DW_VR_MII_C37_ANSGM_SP_1000)
				state->speed = SPEED_1000;
			else if (speed_value == DW_VR_MII_C37_ANSGM_SP_100)
				state->speed = SPEED_100;
			else
				state->speed = SPEED_10;
		} else
			state->speed = pxpcs->speed;

		if (ret & DW_VR_MII_AN_STS_C37_ANSGM_FD)
			state->duplex = DUPLEX_FULL;
		else
			state->duplex = DUPLEX_HALF;
	} else if (ret & DW_VR_MII_AN_STS_C37_ANCMPLT_INTR) {
		int speed, duplex;

		ret = xpcs_read(xpcs, SR_MII_STS);
		if (ret & DW_SR_MII_STS_LINK_STS)
			state->link = true;

		speed = xpcs_read(xpcs, SR_MII_CTRL);
		if (speed < 0)
			return speed;

		speed &= SGMII_SPEED_SS13 | SGMII_SPEED_SS6;
		if (speed == SGMII_SPEED_SS6)
			state->speed = pxpcs->speed;

		duplex = xpcs_read(xpcs, MII_ADVERTISE);
		if (duplex < 0)
			return duplex;

		if (duplex & DW_FULL_DUPLEX)
			state->duplex = DUPLEX_FULL;
		else if (duplex & DW_HALF_DUPLEX)
			state->duplex = DUPLEX_HALF;

		/* Clear AN complete interrupt */
		if (!xpcs->pcs.poll) {
			int an_intr;

			an_intr = xpcs_read(xpcs, VR_MII_AN_INTR_STS);
			if (an_intr & DW_VR_MII_AN_STS_C37_ANCMPLT_INTR) {
				an_intr &= ~DW_VR_MII_AN_STS_C37_ANCMPLT_INTR;
				xpcs_write(xpcs, VR_MII_AN_INTR_STS, an_intr);
			}
		}
	}

	return 0;
}

static int xpcs_get_state_c37_1000basex(struct dw_xpcs *xpcs,
					unsigned int neg_mode,
					struct phylink_link_state *state)
{
	int lpa, bmsr;

	if (linkmode_test_bit(ETHTOOL_LINK_MODE_Autoneg_BIT,
				  state->advertising)) {
		/* Reset link state */
		state->link = false;

		lpa = xpcs_read(xpcs, MII_LPA);
		if (lpa < 0 || lpa & LPA_RFAULT)
			return lpa;

		bmsr = xpcs_read(xpcs, MII_BMSR);
		if (bmsr < 0)
			return bmsr;

		/* Clear AN complete interrupt */
		if (!xpcs->pcs.poll) {
			int an_intr;

			an_intr = xpcs_read(xpcs, VR_MII_AN_INTR_STS);
			if (an_intr & DW_VR_MII_AN_STS_C37_ANCMPLT_INTR) {
				an_intr &= ~DW_VR_MII_AN_STS_C37_ANCMPLT_INTR;
				xpcs_write(xpcs, VR_MII_AN_INTR_STS, an_intr);
			}
		}

		phylink_mii_c22_pcs_decode_state(state, neg_mode, bmsr, lpa);
	}

	return 0;
}

static int xpcs_get_state_2500basex(struct dw_xpcs *xpcs,
					struct phylink_link_state *state)
{
	int ret;

	ret = xpcs_read(xpcs, DW_VR_MII_MMD_STS);
	if (ret < 0) {
		state->link = 0;
		return ret;
	}

	state->link = !!(ret & DW_VR_MII_MMD_STS_LINK_STS);
	if (!state->link)
		return 0;

	state->speed = SPEED_2500;
	state->pause |= MLO_PAUSE_TX | MLO_PAUSE_RX;
	state->duplex = DUPLEX_FULL;

	return 0;
}

static void xpcs_get_state(struct phylink_pcs *pcs, unsigned int neg_mode,
			   struct phylink_link_state *state)
{
	struct dw_xpcs *xpcs = phylink_pcs_to_xpcs(pcs);
	const struct dw_xpcs_compat *compat;
	int ret;

	compat = xpcs_find_compat(xpcs->desc, state->interface);
	if (!compat)
		return;

	switch (compat->an_mode) {
	case DW_10GBASER:
		phylink_mii_c45_pcs_get_state(xpcs->mdiodev, state);
		break;
	case DW_AN_C73:
		ret = xpcs_get_state_c73(xpcs, state, compat);
		if (ret)
			dev_err(&xpcs->mdiodev->dev, "%s returned %pe\n",
				"xpcs_get_state_c73", ERR_PTR(ret));
		break;
	case DW_AN_C37_SGMII:
		ret = xpcs_get_state_c37_sgmii(xpcs, state);
		if (ret)
			dev_err(&xpcs->mdiodev->dev, "%s returned %pe\n",
				"xpcs_get_state_c37_sgmii", ERR_PTR(ret));
		break;
	case DW_AN_C37_1000BASEX:
		ret = xpcs_get_state_c37_1000basex(xpcs, neg_mode, state);
		if (ret)
			dev_err(&xpcs->mdiodev->dev, "%s returned %pe\n",
				"xpcs_get_state_c37_1000basex", ERR_PTR(ret));
		break;
	case DW_2500BASEX:
		ret = xpcs_get_state_2500basex(xpcs, state);
		if (ret)
			dev_err(&xpcs->mdiodev->dev, "%s returned %pe\n",
				"xpcs_get_state_2500basex", ERR_PTR(ret));
		break;
	default:
		return;
	}
}

static void xpcs_link_up_sgmii(struct dw_xpcs *xpcs, unsigned int neg_mode,
				   int speed, int duplex)
{
	int val, ret;

	if (neg_mode == PHYLINK_PCS_NEG_INBAND_ENABLED) {
		pr_info("neg_mode:inabnd enabled\n");
		return;
	}

	val = xpcs_read(xpcs, SR_MII_CTRL);
	val |= mii_bmcr_encode_fixed(speed, duplex);
	ret = xpcs_write(xpcs, SR_MII_CTRL, val);
	if (ret)
		pr_err("%s: xpcs_write returned %pe\n", __func__, ERR_PTR(ret));
}

static void xpcs_link_up_1000basex(struct dw_xpcs *xpcs, unsigned int neg_mode,
				   int speed, int duplex)
{
	int val, ret;

	if (neg_mode == PHYLINK_PCS_NEG_INBAND_ENABLED)
		return;

	switch (speed) {
	case SPEED_1000:
		val = BMCR_SPEED1000;
		break;
	case SPEED_100:
	case SPEED_10:
	default:
		pr_err("%s: speed = %d\n", __func__, speed);
		return;
	}

	if (duplex == DUPLEX_FULL)
		val |= BMCR_FULLDPLX;
	else
		pr_err("%s: half duplex not supported\n", __func__);

	ret = xpcs_write(xpcs, SR_MII_CTRL, val);
	if (ret)
		pr_err("%s: xpcs_write returned %pe\n", __func__, ERR_PTR(ret));
}

static void xpcs_link_up(struct phylink_pcs *pcs, unsigned int neg_mode,
		  phy_interface_t interface, int speed, int duplex)
{
	struct dw_xpcs *xpcs = phylink_pcs_to_xpcs(pcs);

	if (interface == PHY_INTERFACE_MODE_USXGMII)
		return xpcs_config_usxgmii(xpcs, speed);
	if (interface == PHY_INTERFACE_MODE_SGMII)
		return xpcs_link_up_sgmii(xpcs, neg_mode, speed, duplex);
	if (interface == PHY_INTERFACE_MODE_1000BASEX)
		return xpcs_link_up_1000basex(xpcs, neg_mode, speed, duplex);
}

static void xpcs_an_restart(struct phylink_pcs *pcs)
{
	struct dw_xpcs *xpcs = phylink_pcs_to_xpcs(pcs);
	int ret;

	ret = xpcs_read(xpcs, SR_MII_CTRL);
	if (ret >= 0) {
		ret |= DW_XPCS_RESTART_AN;
		xpcs_write(xpcs, SR_MII_CTRL, ret);
	}
}

/**
 * xpcs_config_eee_mult_fact() - set the EEE clock multiplying factor
 * @xpcs: pointer to a &struct dw_xpcs instance
 * @mult_fact: the multiplying factor
 *
 * Configure the EEE clock multiplying factor. This value should be such that
 * clk_eee_time_period * (mult_fact + 1) is within the range 80 to 120ns.
 */
void xpcs_config_eee_mult_fact(struct dw_xpcs *xpcs, u8 mult_fact)
{
	xpcs->eee_mult_fact = mult_fact;
}
EXPORT_SYMBOL_GPL(xpcs_config_eee_mult_fact);

static int xpcs_get_id(struct dw_xpcs *xpcs)
{
	int ret;
	u32 id;

	/* First, search C73 PCS using PCS MMD 3. Return ENODEV if communication
	 * failed indicating that device couldn't be reached.
	 */
	ret = xpcs_read(xpcs, SR_MII_DEV_ID1);
	if (ret < 0) {
		pr_err("%s: xpcs_read1 returned %pe\n", __func__, ERR_PTR(ret));
		return -ENODEV;
	}

	id = ret << 16;

	ret = xpcs_read(xpcs, SR_MII_DEV_ID2);
	if (ret < 0) {
		pr_err("%s: xpcs_read2 returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	id |= ret;

	pr_info("%s: id = 0x%x\n", __func__, id);

	/* If Device IDs are not all zeros or ones, then 10GBase-X/R or C73
	 * KR/KX4 PCS found. Otherwise fallback to detecting 1000Base-X or C37
	 * PCS in MII MMD 31.
	 */
	if (!id || id == 0xffffffff) {
		ret = xpcs_read(xpcs, MII_PHYSID1);
		if (ret < 0) {
			pr_err("%s: xpcs_read3 returned %pe\n", __func__, ERR_PTR(ret));
			return ret;
		}

		id = ret << 16;

		ret = xpcs_read(xpcs, MII_PHYSID2);
		if (ret < 0) {
			pr_err("%s: xpcs_read4 returned %pe\n", __func__, ERR_PTR(ret));
			return ret;
		}

		id |= ret;
	}

	/* Set the PCS ID if it hasn't been pre-initialized */
	if (xpcs->info.pcs == DW_XPCS_ID_NATIVE)
		xpcs->info.pcs = id;

	/* Find out PMA/PMD ID from MMD 1 device ID registers */
	ret = xpcs_read(xpcs, SR_VSMMD_PMA_ID1);
	if (ret < 0) {
		pr_err("%s: xpcs_read5 returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	id = ret;

	ret = xpcs_read(xpcs, SR_VSMMD_PMA_ID2);
	if (ret < 0) {
		pr_err("%s: xpcs_read6 returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	/* Note the inverted dword order and masked out Model/Revision numbers
	 * with respect to what is done with the PCS ID...
	 */
	ret = (ret >> 10) & 0x3F;
	id |= ret << 16;

	/* Set the PMA ID if it hasn't been pre-initialized */
	if (xpcs->info.pma == DW_XPCS_PMA_ID_NATIVE)
		xpcs->info.pma = id;

	return 0;
}

static const struct dw_xpcs_compat synopsys_xpcs_compat[] = {
	{
		.interface = PHY_INTERFACE_MODE_USXGMII,
		.supported = xpcs_usxgmii_features,
		.an_mode = DW_AN_C73,
	}, {
		.interface = PHY_INTERFACE_MODE_10GKR,
		.supported = xpcs_10gkr_features,
		.an_mode = DW_AN_C73,
	}, {
		.interface = PHY_INTERFACE_MODE_XLGMII,
		.supported = xpcs_xlgmii_features,
		.an_mode = DW_AN_C73,
	}, {
		.interface = PHY_INTERFACE_MODE_10GBASER,
		.supported = xpcs_10gbaser_features,
		.an_mode = DW_10GBASER,
	}, {
		.interface = PHY_INTERFACE_MODE_SGMII,
		.supported = xpcs_sgmii_features,
		.an_mode = DW_AN_C37_SGMII,
	}, {
		.interface = PHY_INTERFACE_MODE_1000BASEX,
		.supported = xpcs_1000basex_features,
		.an_mode = DW_AN_C37_1000BASEX,
	}, {
		.interface = PHY_INTERFACE_MODE_2500BASEX,
		.supported = xpcs_2500basex_features,
		.an_mode = DW_2500BASEX,
	}, {
	}
};

static const struct dw_xpcs_desc xpcs_desc_list[] = {
	{
		.id = DW_XPCS_ID,
		.mask = DW_XPCS_ID_MASK,
		.compat = synopsys_xpcs_compat,
	},
};

static const struct phylink_pcs_ops xpcs_phylink_ops = {
	.pcs_validate = xpcs_validate,
	.pcs_config = xpcs_config,
	.pcs_get_state = xpcs_get_state,
	.pcs_an_restart = xpcs_an_restart,
	.pcs_link_up = xpcs_link_up,
};

static struct dw_xpcs *xpcs_create_data(struct mdio_device *mdiodev)
{
	struct dw_xpcs *xpcs;

	if (!mdiodev) {
		pr_err("Invalid mdio_device pointer\n");
		return ERR_PTR(-EINVAL);
	}

	xpcs = kzalloc(sizeof(*xpcs), GFP_KERNEL);
	if (!xpcs)
		return ERR_PTR(-ENOMEM);

	mdio_device_get(mdiodev);
	xpcs->mdiodev = mdiodev;
	xpcs->pcs.ops = &xpcs_phylink_ops;
	xpcs->pcs.poll = true;

	return xpcs;
}

static void xpcs_free_data(struct dw_xpcs *xpcs)
{
	mdio_device_put(xpcs->mdiodev);
	kfree(xpcs);
}

static int xpcs_init_id(struct dw_xpcs *xpcs)
{
	const struct dw_xpcs_info *info;
	int i, ret;

	info = dev_get_platdata(&xpcs->mdiodev->dev);
	if (!info) {
		xpcs->info.pcs = DW_XPCS_ID_NATIVE;
		xpcs->info.pma = DW_XPCS_PMA_ID_NATIVE;
	} else {
		xpcs->info = *info;
	}

	/* Wait for 10us before bypass power-up */
	fsleep(10);
	/* Bypass power-up sequence */
	ret = xpcs_write(xpcs, VR_MII_DIG_CTRL1, DW_VR_MII_DIG_CTRL1_BYP_PWRUP);
	if (ret) {
		pr_err("%s: xpcs_write returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	ret = xpcs_soft_reset(xpcs);
	if (ret) {
		pr_err("%s: xpcs_soft_reset failed %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	ret = xpcs_get_id(xpcs);
	if (ret < 0)
		return ret;

	for (i = 0; i < ARRAY_SIZE(xpcs_desc_list); i++) {
		const struct dw_xpcs_desc *desc = &xpcs_desc_list[i];

		if ((xpcs->info.pcs & desc->mask) != desc->id) {
			pr_info("xpcs->info.pcs & desc->mask=0x%x, desc->id=0x%x\n",
				   (xpcs->info.pcs & desc->mask), desc->id);
			continue;
		}

		xpcs->desc = desc;

		break;
	}

	if (!xpcs->desc) {
		pr_err("Can't find xpcs desc!\n");
		return -ENODEV;
	}

	return 0;
}

static int xpcs_init_hw(struct dw_xpcs *xpcs)
{
	int ret;
	u32 value;
	struct mdio_device *mdiodev = xpcs->mdiodev;
	struct xr_dw_xpcs *pxpcs = mdiodev->bus->priv;

	/* ref_range_sel */
	value = readl(pxpcs->sctrl_base + ETH_SCTRL_CFG65);
	value |= ETH_SCTRL_CFG65_REF_RANGE_SEL_MASK;
	writel(value, pxpcs->sctrl_base + ETH_SCTRL_CFG65);

	/* cfg_ref_range */
	value = readl(pxpcs->sctrl_base + ETH_SCTRL_CFG66);
	value &= ~ETH_SCTRL_CFG66_CFG_REF_RANGE_MASK;
	value |= (0x3 << ETH_SCTRL_CFG66_CFG_REF_RANGE_SHIFT);
	writel(value, pxpcs->sctrl_base + ETH_SCTRL_CFG66);

	/* xpcs_sctrl_sel */
	value = readl(pxpcs->sctrl_base + ETH_SCTRL_CFG53);
	value |= ETH_SCTRL_CFG53_XPCS_SCTRL_SEL_MASK;
	writel(value, pxpcs->sctrl_base + ETH_SCTRL_CFG53);

	value = xpcs_read(xpcs, VR_MII_MP_32G_LN_LINK_CTRL);
	value &= ~LINK_NUM_0_MASK;
	value |= (0x1 << LINK_NUM_0_SHIFT);
	ret = xpcs_write(xpcs, VR_MII_MP_32G_LN_LINK_CTRL, value);
	if (ret) {
		pr_err("%s: xpcs_mmio_write_reg_indirect returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	/* 2.5G GMII */
	value = DW_ETH_SCTRL_CMN_CNTX_SEL_1G_2G5 | DW_ETH_SCTRL_MPLLB_CNTX_SEL_2G5 |
				DW_ETH_SCTRL_TX_CNTX_SEL_2G5 | DW_ETH_SCTRL_RX_CNTX_SEL_2G5;
	writel(value, pxpcs->sctrl_base + ETH_SCTRL_CFG52);

	/* Not bypass power-up sequence */
	ret = xpcs_write(xpcs, VR_MII_DIG_CTRL1, DW_VR_MII_DIG_CTRL1_NO_BYP_PWRUP);
	if (ret) {
		pr_err("%s: xpcs_write returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	/* VR_MII_DIG_CTRL1 VR_RST */
	ret = xpcs_read(xpcs, VR_MII_DIG_CTRL1);
	if (ret < 0) {
		pr_err("%s: xpcs_read returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}
	ret |= VR_MII_DIG_CTRL1_VR_RST;
	ret = xpcs_write(xpcs, VR_MII_DIG_CTRL1, (u16)ret);
	if (ret) {
		pr_err("%s: xpcs_write returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	return 0;
}

static int xr_poll_sram_init_status(struct dw_xpcs *xpcs)
{
	/* Poll until the reset bit clears (50ms per retry == 0.6 sec) */
	unsigned int retries = 12;
	int ret;

	do {
		fsleep(500);
		ret = xpcs_read(xpcs, VR_MII_MP_12G_16G_25G_SRAM);
		if (ret < 0)
			return ret;
	} while (!(ret & SRAM_INIT_DONE) && --retries);

	return !(ret & SRAM_INIT_DONE) ? -ETIMEDOUT : 0;
}

static int xr_phy_firmware_load(struct dw_xpcs *xpcs)
{
	int i;
	struct mdio_device *mdiodev = xpcs->mdiodev;
	struct xr_dw_xpcs *pxpcs = mdiodev->bus->priv;
	u32 value;

	for (i = 0; i < sizeof(dwc_c20mpsr_phy_pcs_fw) / sizeof(u32); i++) {
		writel(dwc_c20mpsr_phy_pcs_fw[i], pxpcs->phy5_cr_base + ((PHY5_CR_FW_OFFSET + i) << 2));
		value = readl(pxpcs->phy5_cr_base + ((PHY5_CR_FW_OFFSET + i) << 2));

		if (value != dwc_c20mpsr_phy_pcs_fw[i]) {
			pr_err("%s: dwc_c20mpsr_phy_pcs_fw[%d] = 0x%x, value = 0x%x\n",
				   __func__, i, dwc_c20mpsr_phy_pcs_fw[i], value);
			return -EIO;
		}
	}

	/* Wait for phy FW load done. */
	fsleep(10);

	return 0;
}

static int xr_combo_phy_init(struct dw_xpcs *xpcs)
{
	int ret;

	ret = xr_poll_sram_init_status(xpcs);
	if (ret) {
		pr_err("%s: xr_poll_sram_init_status timeout %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	/* Wait for a moment before load FW. */
	fsleep(100);

	ret = xr_phy_firmware_load(xpcs);
	if (ret) {
		pr_err("%s: xr_phy_firmware_load failed %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	ret = xpcs_read(xpcs, VR_MII_MP_12G_16G_25G_SRAM);
	if (ret < 0) {
		pr_err("%s: xpcs_read returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	ret |= SRAM_EXT_LOAD_DONE;
	ret = xpcs_write(xpcs, VR_MII_MP_12G_16G_25G_SRAM, (u16)ret);
	if (ret) {
		pr_err("%s: xpcs_write returned %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	return 0;
}

static int xr_combophy_powerup(struct dw_xpcs *xpcs, bool powerup)
{
	int ret = 0;
	u32 value;
	struct mdio_device *mdiodev = xpcs->mdiodev;
	struct xr_dw_xpcs *pxpcs = mdiodev->bus->priv;

	if (powerup) {
		ret = reset_control_deassert(pxpcs->phy_reset);
		if (ret) {
			pr_err("%s: reset_control_deassert failed %pe\n", __func__, ERR_PTR(ret));
			return ret;
		}

		xpcs_clk_enable(&pxpcs->pcie_sub2_pclk, true);

		value = readl(pxpcs->phy45_ext_base + PCIE_PHY_APP_PHY_PMA_PWR_EN);
		value &= ~PCIE_PHY_APP_PHY_PMA_PWR_EN_SW_PHY1_PMA_PWR_EN_MASK;
		writel(value, pxpcs->phy45_ext_base + PCIE_PHY_APP_PHY_PMA_PWR_EN);

		value = readl(pxpcs->sys_sctrl_base + PCIE_ETH_SYS_SCTRL_ETH_SEL_REG);
		value |= PCIE_ETH_SYS_SCTRL_ETH_SEL_REG_SEL_PCIE_ETH_MASK;
		writel(value, pxpcs->sys_sctrl_base + PCIE_ETH_SYS_SCTRL_ETH_SEL_REG);

		value = readl(pxpcs->phy45_ext_base + PCIE_PHY_PHY1_RES_REQ_IN_SEL);
		value &= ~PCIE_PHY_PHY1_RES_REQ_IN_SEL_PHY1_RES_REQ_IN_SEL_MASK;
		writel(value, pxpcs->phy45_ext_base + PCIE_PHY_PHY1_RES_REQ_IN_SEL);

		value = readl(pxpcs->phy45_ext_base + PCIE_PHY_PHY0_RES_ACK_IN_SEL);
		value &= ~PCIE_PHY_PHY0_RES_ACK_IN_SEL_PHY0_RES_ACK_IN_SEL_MASK;
		writel(value, pxpcs->phy45_ext_base + PCIE_PHY_PHY0_RES_ACK_IN_SEL);

		value = readl(pxpcs->sctrl_base + ETH_SCTRL_CFG54);
		value &= ~ETH_SCTRL_CFG54_ETH_PG_MODE_EN_MASK;
		writel(value, pxpcs->sctrl_base + ETH_SCTRL_CFG54);

		value = xpcs_read(xpcs, VR_MII_Consumer_20G_REF_CLK_CTRL);
		value &= ~DW_20G_REF_CLK_CTRL_REF_USE_PAD;
		ret = xpcs_write(xpcs, VR_MII_Consumer_20G_REF_CLK_CTRL, value);
		if (ret) {
			pr_err("%s: xpcs_mmio_write_reg_indirect returned %pe\n", __func__, ERR_PTR(ret));
			return ret;
		}

		value = readl(pxpcs->phy45_ext_base + PCIE_PHY_PHY_LINE1_CFG);
		value &= ~PCIE_PHY_PHY_LINE1_CFG_PIPE_LANE1_PHY_SRC_SEL_MASK;
		value |= (0x1 << PCIE_PHY_PHY_LINE1_CFG_PIPE_LANE1_PHY_SRC_SEL_SHIFT);
		writel(value, pxpcs->phy45_ext_base + PCIE_PHY_PHY_LINE1_CFG);

		xpcs_clk_enable(&pxpcs->combophy_ref, true);
	} else {
		value = readl(pxpcs->phy45_ext_base + PCIE_PHY_APP_PHY_PMA_PWR_EN);
		value |= PCIE_PHY_APP_PHY_PMA_PWR_EN_SW_PHY1_PMA_PWR_EN_MASK;
		writel(value, pxpcs->phy45_ext_base + PCIE_PHY_APP_PHY_PMA_PWR_EN);
		xpcs_clk_enable(&pxpcs->combophy_ref, false);
		xpcs_clk_enable(&pxpcs->pcie_sub2_pclk, false);
		reset_control_assert(pxpcs->phy_reset);
	}

	return ret;
}

static int xpcs_init_iface(struct dw_xpcs *xpcs)
{
	int ret;

	ret = xr_combophy_powerup(xpcs, true);
	if (ret) {
		pr_err("%s: xr_combophy_powerup failed %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	ret = xpcs_init_hw(xpcs);
	if (ret) {
		pr_err("%s: xpcs_init_hw failed %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	ret = xr_combo_phy_init(xpcs);
	if (ret) {
		pr_err("%s: xr_combo_phy_init failed %pe\n", __func__, ERR_PTR(ret));
		return ret;
	}

	return xpcs_poll_reset(xpcs);
}

static struct dw_xpcs *xpcs_create(struct mdio_device *mdiodev)
{
	struct dw_xpcs *xpcs;
	int ret;

	xpcs = xpcs_create_data(mdiodev);
	if (IS_ERR(xpcs)) {
		pr_err("%s: xpcs_create_data failed\n", __func__);
		return xpcs;
	}

	ret = xpcs_init_id(xpcs);
	if (ret) {
		pr_err("%s: xpcs_init_id failed %pe\n", __func__, ERR_PTR(ret));
		goto out_free_data;
	}

	ret = xpcs_init_iface(xpcs);
	if (ret)
		goto out_free_data;

	xpcs_get_interfaces(xpcs, xpcs->pcs.supported_interfaces);

	return xpcs;

out_free_data:
	xpcs_free_data(xpcs);
	return ERR_PTR(ret);
}

/**
 * xpcs_create_mdiodev() - create a DW xPCS instance with the MDIO @addr
 * @bus: pointer to the MDIO-bus descriptor for the device to be looked at
 * @addr: device MDIO-bus ID
 *
 * Return: a pointer to the DW XPCS handle if successful, otherwise -ENODEV if
 * the PCS device couldn't be found on the bus and other negative errno related
 * to the data allocation and MDIO-bus communications.
 */
struct dw_xpcs *xpcs_create_mdiodev(struct mii_bus *bus, int addr)
{
	struct mdio_device *mdiodev;
	struct dw_xpcs *xpcs;

	mdiodev = mdio_device_create(bus, addr);
	if (IS_ERR(mdiodev))
		return ERR_CAST(mdiodev);

	xpcs = xpcs_create(mdiodev);
	if (xpcs)
		xpcs->mdiodev = mdiodev;

	/* xpcs_create() has taken a refcount on the mdiodev if it was
	 * successful. If xpcs_create() fails, this will free the mdio
	 * device here. In any case, we don't need to hold our reference
	 * anymore, and putting it here will allow mdio_device_put() in
	 * xpcs_destroy() to automatically free the mdio device.
	 */
	mdio_device_put(mdiodev);

	return xpcs;
}
EXPORT_SYMBOL_GPL(xpcs_create_mdiodev);

struct phylink_pcs *xpcs_create_pcs_mdiodev(struct mii_bus *bus, int addr)
{
	struct dw_xpcs *xpcs;

	xpcs = xpcs_create_mdiodev(bus, addr);
	if (IS_ERR(xpcs))
		return ERR_CAST(xpcs);

	return &xpcs->pcs;
}
EXPORT_SYMBOL_GPL(xpcs_create_pcs_mdiodev);

/**
 * xpcs_create_fwnode() - Create a DW xPCS instance from @fwnode
 * @fwnode: fwnode handle poining to the DW XPCS device
 * @interface: requested PHY interface
 *
 * Return: a pointer to the DW XPCS handle if successful, otherwise -ENODEV if
 * the fwnode device is unavailable or the PCS device couldn't be found on the
 * bus, -EPROBE_DEFER if the respective MDIO-device instance couldn't be found,
 * other negative errno related to the data allocations and MDIO-bus
 * communications.
 */
struct dw_xpcs *xpcs_create_fwnode(struct fwnode_handle *fwnode)
{
	struct mdio_device *mdiodev;
	struct dw_xpcs *xpcs;

	if (!fwnode_device_is_available(fwnode))
		return ERR_PTR(-ENODEV);

	mdiodev = fwnode_mdio_find_device(fwnode);
	if (!mdiodev)
		return ERR_PTR(-EPROBE_DEFER);

	xpcs = xpcs_create(mdiodev);

	/* xpcs_create() has taken a refcount on the mdiodev if it was
	 * successful. If xpcs_create() fails, this will free the mdio
	 * device here. In any case, we don't need to hold our reference
	 * anymore, and putting it here will allow mdio_device_put() in
	 * xpcs_destroy() to automatically free the mdio device.
	 */
	mdio_device_put(mdiodev);

	return xpcs;
}
EXPORT_SYMBOL_GPL(xpcs_create_fwnode);

void xpcs_destroy(struct dw_xpcs *xpcs)
{
	if (!xpcs)
		return;

	xr_combophy_powerup(xpcs, false);
	xpcs_free_data(xpcs);

	/* XPCS release reference count */
	if (mdev)
		put_device(mdev);
}
EXPORT_SYMBOL_GPL(xpcs_destroy);

MODULE_DESCRIPTION("Synopsys DesignWare XPCS library");
MODULE_LICENSE("GPL v2");
