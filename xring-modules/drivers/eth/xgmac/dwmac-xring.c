// SPDX-License-Identifier: GPL-2.0
/*
 * X-Ring DWMAC specific glue layer.
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */
#include <linux/bitops.h>
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/gpio.h>
#include <linux/mfd/syscon.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/of_net.h>
#include <linux/phy.h>
#include <linux/platform_device.h>
#include <linux/pm_runtime.h>
#include <linux/pm_wakeirq.h>
#include <linux/regmap.h>
#include <linux/pinctrl/consumer.h>
#include <linux/reset.h>
#include <linux/regulator/consumer.h>
#include <linux/version.h>
#include <dt-bindings/gpio/gpio.h>
#include <soc/xring/xr_timestamp.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include <linux/irqchip/chained_irq.h>
#include <soc/xring/securelib/securec.h>
#include <linux/stmmac.h>

#ifdef CONFIG_DEBUG_FS
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#endif /* CONFIG_DEBUG_FS */

#include "dwmac-plat.h"
#include "dwmac-xring.h"
#include "xpcs-xring.h"
#include "pcs-xpcs.h"
#include "stmmac.h"
#include "dwmac-ipc.h"

#include "xr-audio-ipc.h"
#include "xr-acore-define.h"
#include "adsp_ssr_driver.h"

// RGMII TX Delay Module parameter
static int txdelay;
module_param(txdelay, int, 0644);

// PTP timestamp select, 0: internal, 1: external
static int ptp_ts;
module_param(ptp_ts, int, 0644);

static int smmu_disable;
module_param(smmu_disable, int, 0644);

enum ptp_ts_type {
	PTP_TS_INTERNAL = 0,
	PTP_TS_EXTERNAL = 1,
};

struct xr_eth_reset {
	struct reset_control *xgmac;
	struct reset_control *sctrl;
	struct reset_control *tbu;
	struct reset_control *eth;
	struct reset_control *fpga_ip;
	int phy_reset_pin;
	u32 extphy_reset_delay;
};

struct xr_eth_clk {
	const char *name;
	struct clk *clk;
	u32 rate;
	bool rgmii_clk_only;
	bool sgmii_clk_only;
	bool is_mac_core_clk;
};

struct xr_eth_base {
	void __iomem *mac_base;
	void __iomem *xpcs_base;
	void __iomem *sctrl_base;
	void __iomem *actrl_base;
	void __iomem *pctrl_base;
	void __iomem *crg_base;
	void __iomem *smmu_sctrl_base;
	void __iomem *sys_sctrl_base;
	void __iomem *eth_tpc_base;
	resource_size_t mac_phy_base;
	resource_size_t sctrl_phy_base;
};

struct xr_dwmac {
	struct xr_eth_base base;
	struct xr_eth_clk clks[MAX_CLK_NUM];
	int clk_cnt;
	int pll_clk_idx;
	bool is_fpga;
	bool pps_exist;
	bool pto_en;
	bool smmu_mapped;
	bool smmu_enabled;
	u32 sid;
	u32 ssid;
	u32 ssidv;
	enum ptp_ts_type ptp_ts;
	struct wakeup_source *wakeup_src;
	int wakeup_gpio;
	int irq_pwr_wakeup;
	bool wakeup_enabled;
	int virtual_irq;
	u32 speed;
	u32 tx_delay;
	u32 rx_delay;
	u32 giant_size;
	struct pinctrl *pinctrl;
	phy_interface_t phy_iface;
	struct xr_eth_reset resets;
	struct regulator *mac_regulator;
	struct regulator *phy_regulator;
	const struct xr_ops *ops;
	struct device *dev;
	struct net_device *ndev;
	struct plat_stmmacenet_data *plat;
	struct platform_device *pdev;
	struct eth_adsp_msg *adsp_msg;
	struct recovery_ops adsp_recovery_ops;
	struct adsp_ssr_action *adsp_recovery_action;
};

struct xr_ops {
	void (*set_to_rgmii)(struct xr_dwmac *dwmac, u32 tx_delay, u32 rx_delay);
	void (*set_to_sgmii)(struct xr_dwmac *dwmac);
	void (*set_rgmii_speed)(struct xr_dwmac *dwmac, u32 speed);
	void (*set_sgmii_speed)(struct xr_dwmac *dwmac, u32 speed);
	void (*set_clock_select)(struct xr_dwmac *dwmac, u32 speed);
	int (*suspend)(struct xr_dwmac *dwmac, struct stmmac_priv *priv);
	int (*resume)(struct xr_dwmac *dwmac, struct stmmac_priv *priv);
	bool clk_rx_enable_in_suspend;
};

enum xr_adsp_kv_type {
	XR_ADSP_KV_U8,
	XR_ADSP_KV_U16,
	XR_ADSP_KV_U32,
	XR_ADSP_KV_U64,
};

struct kv_parser {
	const char *key;
	enum xr_adsp_kv_type type;
	union {
		u8 *u8p;
		u16 *u16p;
		u32 *u32p;
		u64 *u64p;
	} dst;
};

static int xr_dwmac_init(struct xr_dwmac *dwmac);
static void xr_dwmac_interrupt_unmask(struct xr_dwmac *dwmac);
static void xr_dwmac_interrupt_mask(struct xr_dwmac *dwmac);
static void xr_dwmac_deinit(struct xr_dwmac *dwmac, struct stmmac_priv *priv, bool is_suspend);

#ifdef CONFIG_XRING_O3_SMMU_ENABLE
static int xr_dwmac_smmu_init(struct xr_dwmac *dwmac);
static void xr_dwmac_smmu_deinit(struct xr_dwmac *dwmac);
static int xr_dwmac_smmu_unmap_resource(struct xr_dwmac *dwmac, struct stmmac_priv *priv);
#endif

static int parse_u8(const char *s, u8 *out)
{
	unsigned long v;

	if (kstrtoul(s, 0, &v))
		return -EINVAL;
	if (v > 0xff)
		return -ERANGE;
	*out = (u8)v;
	return 0;
}

static int parse_u16(const char *s, u16 *out)
{
	unsigned long v;

	if (kstrtoul(s, 0, &v))
		return -EINVAL;
	if (v > 0xffff)
		return -ERANGE;
	*out = (u16)v;
	return 0;
}

static int parse_u32(const char *s, u32 *out)
{
	unsigned long v;

	if (kstrtoul(s, 0, &v))
		return -EINVAL;
	if (v > 0xffffffffUL)
		return -ERANGE;
	*out = (u32)v;
	return 0;
}

static int parse_u64(const char *s, u64 *out)
{
	unsigned long long v;

	if (kstrtoull(s, 0, &v))
		return -EINVAL;
	*out = (u64)v;
	return 0;
}

static int get_bit_number(unsigned long mask)
{
	return ffs(mask) - 1;
}

static uint32_t clear_bit_range(uint32_t val, int start, int end)
{
	if (start < 0 || end > 31 || start > end)
		return val;

	return val & ~GENMASK(end, start);
}

static bool xr_dwmac_is_rgmii(struct xr_dwmac *dwmac)
{
	return ((dwmac->phy_iface == PHY_INTERFACE_MODE_RGMII) ||
			(dwmac->phy_iface == PHY_INTERFACE_MODE_RGMII_ID) ||
			(dwmac->phy_iface == PHY_INTERFACE_MODE_RGMII_RXID) ||
			(dwmac->phy_iface == PHY_INTERFACE_MODE_RGMII_TXID));
}

static bool xr_dwmac_is_sgmii(struct xr_dwmac *dwmac)
{
	return (dwmac->phy_iface == PHY_INTERFACE_MODE_SGMII);
}

static int xr_dwmac_early_clk_enable(struct xr_dwmac *dwmac, bool enable)
{
	struct xr_eth_clk *eth_clk;
	int idx = 0;
	int ret = 0;

	for (idx = 0; idx < dwmac->clk_cnt; idx++) {
		eth_clk = &(dwmac->clks[idx]);
		/* Same clocks are only used for RGMII Mode */
		if (!xr_dwmac_is_rgmii(dwmac) && eth_clk->rgmii_clk_only)
			continue;

		/* Same clocks are only used for SGMII Mode */
		if (!xr_dwmac_is_sgmii(dwmac) && eth_clk->sgmii_clk_only)
			continue;

		/* It's mac core clk? */
		if ((eth_clk->is_mac_core_clk) || (strstr(eth_clk->name, "clk_eth_pll")))
			continue;

		if (enable) {
			dev_info(dwmac->dev, "clk enable %s\n", eth_clk->name);
			ret = clk_prepare_enable(eth_clk->clk);
			if (ret) {
				dev_err(dwmac->dev, "clk enable failed\n");
				return ret;
			}
			ret = clk_set_rate(eth_clk->clk, eth_clk->rate);
			if (ret) {
				dev_err(dwmac->dev, "clk set rate failed\n");
				return ret;
			}
		} else {
			dev_info(dwmac->dev, "clk disable %s\n", eth_clk->name);
			clk_disable_unprepare(eth_clk->clk);
		}
	}

	return ret;
}

static int xr_dwmac_core_clk_enable(struct xr_dwmac *dwmac, bool enable)
{
	struct xr_eth_clk *eth_clk;
	int idx = 0;
	int ret = 0;

	for (idx = 0; idx < dwmac->clk_cnt; idx++) {
		eth_clk = &(dwmac->clks[idx]);
		/* Same clocks are only used for RGMII Mode */
		if (!xr_dwmac_is_rgmii(dwmac) && eth_clk->rgmii_clk_only)
			continue;

		/* Same clocks are only used for SGMII Mode */
		if (!xr_dwmac_is_sgmii(dwmac) && eth_clk->sgmii_clk_only)
			continue;

		/* It's not mac core clk? */
		if ((!eth_clk->is_mac_core_clk) || (strstr(eth_clk->name, "clk_eth_pll")))
			continue;

		if (enable) {
			dev_info(dwmac->dev, "clk enable %s\n", eth_clk->name);
			ret = clk_prepare_enable(eth_clk->clk);
			if (ret) {
				dev_err(dwmac->dev, "clk enable failed\n");
				return ret;
			}
			ret = clk_set_rate(eth_clk->clk, eth_clk->rate);
			if (ret) {
				dev_err(dwmac->dev, "clk set rate failed\n");
				return ret;
			}
		} else {
			dev_info(dwmac->dev, "clk disable %s\n", eth_clk->name);
			clk_disable_unprepare(eth_clk->clk);
		}
	}

	return ret;
}

/* function: dwmac_rgmii_set_phase_modulator
 * @param dwmac: dwmac device pointer
 * @param tx_delay: tx delay
 * 1T = 1ns
 * 0x2xx(bit5):     delay add 0.5T
 * 0x00(bit1:0):    delay 0T
 * 0x01(bit1:0):    delay 1T
 * 0x02(bit1:0):    delay 2T == > For F3
 * 0x03(bit1:0):    delay 3T
 * 0x100(bit4:2):   delay 4T
 * 0x101(bit4:2):   delay 5T
 * 0x102(bit4:2):   delay 6T
 * 0x103(bit4:2):   delay 7T
 * @param rx_delay: rx delay
 * @return: none
 */
static void dwmac_rgmii_set_phase_modulator(struct xr_dwmac *dwmac, u32 tx_delay, u32 rx_delay)
{
	u32 value = 0;

	/* Set ETH RGMII TX delay */
	value = tx_delay & RGMII_PHASESEL_MASK; // Set tx delay
	value |= (u32)RGMII_PHASESEL_MASK << 16; // BMRW bits
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG51);

	/* phasesel_vld */
	value = (0x01U << ETH_SCTRL_CFG56_PHASESEL_VLD_SHIFT);
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG56);
}

static void dwmac_set_to_rgmii(struct xr_dwmac *dwmac, u32 tx_delay, u32 rx_delay)
{
	u32 value = 0;

	/* Set ETH SCTRL Interface sel. to rgmii */
	value = (INTERFACE_RGMII | (u32)PHY_INTF_SEL_MASK << 16);
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG50);
	dwmac_rgmii_set_phase_modulator(dwmac, tx_delay, rx_delay);

	/* Set RGMII to 1G - GMII */
	if (!dwmac->is_fpga) {
		value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG11);
		value &= (~(u32)ETH_SPEED_SEL_MASK | (u32)ETH_SPEED_SEL_MASK << 16);
		value |= GMII_1G_MODE;
		writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG11);
	}
}

static void dwmac_set_to_sgmii(struct xr_dwmac *dwmac)
{
	u32 value = 0;

	/* Set ETH SCTRL Interface sel. to XGMII/GMII/MII */
	value = (INTERFACE_NON_RGMII | (u32)PHY_INTF_SEL_MASK << 16);
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG50);
}

static void dwmac_set_rgmii_speed(struct xr_dwmac *dwmac, u32 speed)
{
	u32 value = readl(dwmac->base.mac_base + XGMAC_TX_CONFIG);

	// Enable Transmit Configuration in RGMII & Link up
	value |= ((u32)TC_ENABLE << RGMII_TC_SHIFT) | ((u32)LINK_UP << RGMII_LINK_UD_SHIFT);
	writel(value, dwmac->base.mac_base + XGMAC_TX_CONFIG);

	// Clear rgmii speed sel
	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG11);
	value &= (~(u32)ETH_SPEED_SEL_MASK | (u32)ETH_SPEED_SEL_MASK << 16);
	// Set rgmii speed sel
	switch (speed) {
	case 1000:
		value |= GMII_1G_MODE;
		break;

	case 100:
		value |= MII_100M_MODE;
		break;

	case 10:
		value |= MII_10M_MODE;
		break;

	default:
		value |= MII_100M_MODE;
		dev_warn(dwmac->dev, "Invalid RGMII speed: %d\n", speed);
		break;
	}
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG11);

	dev_info(dwmac->dev, "RGMII speed: %d\n", speed);
}

static void dwmac_set_sgmii_speed(struct xr_dwmac *dwmac, u32 speed)
{
	u32 xpcs_cfg = 0;
	u32 value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG11);

	value &= (~(u32)ETH_SPEED_SEL_MASK | (u32)ETH_SPEED_SEL_MASK << 16);
	// unsigned long rate;
	switch (speed) {
	case 1000:
		value |= GMII_1G_MODE;
		xpcs_cfg = ((u32)XPCS_2PT5G_MODE_MASK << 16) & (~(u32)XPCS_2PT5G_MODE_MASK);
		break;

	case 2500:
#ifdef CONFIG_XRING_XGMAC_2G5_XGMII_MODE
		value |= XGMII_2G5_MODE;
		xpcs_cfg = ((u32)XPCS_XGM_2PT5G_MASK << 16) | (u32)XPCS_XGM_2PT5G_MASK;
#else
		value |= GMII_2G5_MODE;
		xpcs_cfg = ((u32)XPCS_2PT5G_MODE_MASK << 16) | (u32)XPCS_2PT5G_MODE_MASK;
#endif
		break;

	default:
		break;
	}

	/* Software gate control */
	xpcs_cfg |= (u32)HW_CTL_FLAG_MASK << 16;
	xpcs_cfg &= ~(u32)HW_CTL_FLAG_MASK;

	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG11);
	writel(xpcs_cfg, dwmac->base.sctrl_base + ETH_SCTRL_CFG46);
}

static void dwmac_clock_select(struct xr_dwmac *dwmac, u32 speed)
{
}

static int xr_dwmac_powerup(struct xr_dwmac *dwmac, bool powerup)
{
	int ret = 0;
	struct regulator *ldo = dwmac->mac_regulator;

	if (ldo) {
		if (powerup) {
			ret = regulator_enable(ldo);
			if (ret) {
				dev_err(dwmac->dev, "fail to enable mac-supply\n");
				return ret;
			}
			pm_runtime_get_sync(dwmac->dev);
		} else if (!powerup) {
			ret = regulator_disable(ldo);
			if (ret) {
				dev_err(dwmac->dev, "fail to disable mac-supply\n");
				return ret;
			}
			pm_runtime_put_sync(dwmac->dev);
		} else {
			/* No action required */
		}
	}

	return ret;
}

static int xr_phy_powerup(struct xr_dwmac *dwmac, bool powerup)
{
	struct regulator *ldo = dwmac->phy_regulator;
	int ret = 0;

	if (ldo) {
		if (powerup) {
			ret = regulator_enable(ldo);
			if (ret) {
				dev_err(dwmac->dev, "fail to enable phy-supply\n");
				return ret;
			}
			pm_runtime_get_sync(dwmac->dev);
		} else if (!powerup) {
			ret = regulator_disable(ldo);
			if (ret) {
				dev_err(dwmac->dev, "fail to disable phy-supply\n");
				return ret;
			}
			pm_runtime_put_sync(dwmac->dev);
		} else {
			/* No action required */
		}
	}

	return ret;
}

static int dwmac_suspend(struct xr_dwmac *dwmac, struct stmmac_priv *priv)
{
	xr_dwmac_deinit(dwmac, priv, true);
	return 0;
}

static int dwmac_resume(struct xr_dwmac *dwmac, struct stmmac_priv *priv)
{
	int ret = 0;

	ret = xr_dwmac_init(dwmac);

	return ret;
}

static struct xr_ops dwmac_dwmac_data = {
	.set_to_rgmii = dwmac_set_to_rgmii,
	.set_to_sgmii = dwmac_set_to_sgmii,
	.set_rgmii_speed = dwmac_set_rgmii_speed,
	.set_sgmii_speed = dwmac_set_sgmii_speed,
	.set_clock_select = dwmac_clock_select,
	.suspend = dwmac_suspend,
	.resume = dwmac_resume,
};

static int xr_dwmac_noc_setup_link(struct xr_dwmac *dwmac)
{
	int ret = 0;
	int timeout = 3;
	u64 value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG60);

	/* Set eth sctrl idle to bit 0 */
	value &= ~(u32)ETH_IDLE_MASK;
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG60);

	value = readl(dwmac->base.actrl_base + XGMAC_IDLE_OFFSET);
	while (CHK_BIT(value, XGMAC_IDLE_SHIFT)) {
		/* Set xgmac idlereq bit to 0 */
		value = readl(dwmac->base.actrl_base + XGMAC_IDLEREQ_OFFSET);
		value &= ~(u32)XGMAC_IDLEREQ_MASK;
		value |= (u32)XGMAC_IDLEREQ_MASK << 16;
		writel(value, dwmac->base.actrl_base + XGMAC_IDLEREQ_OFFSET);

		/* Check xgmac idleack */
		ret = readl_poll_timeout(dwmac->base.actrl_base + XGMAC_IDLE_OFFSET,
			value, !(value & XGMAC_IDLEACK_MASK), 0, 100000);
		/* Check xgmac idle */
		if (!ret)
			ret = readl_poll_timeout(dwmac->base.actrl_base + XGMAC_IDLE_OFFSET,
				value, !(value & XGMAC_IDLE_MASK), 0, 100000);
		else
			dev_err(dwmac->dev, "Wait for xgmac idleack(0x%llx) timeout!!\n", value);

		if (timeout > 0) {
			timeout--;
			value = readl(dwmac->base.actrl_base + XGMAC_IDLE_OFFSET);
		} else
			break;
	}

	return ret;
}

static int xr_dwmac_noc_setdown_link(struct xr_dwmac *dwmac)
{
	int ret = 0;
	u32 value = 0;

	/* Set LPIS ATRCL idlereq to bit 1 */
	value = readl(dwmac->base.actrl_base + XGMAC_IDLEREQ_OFFSET);
	value |= ((u32)XGMAC_IDLEREQ_MASK << 16) | (1U << XGMAC_IDLEREQ_SHIFT);
	writel(value, dwmac->base.actrl_base + XGMAC_IDLEREQ_OFFSET);

	ret = readl_poll_timeout(dwmac->base.actrl_base + XGMAC_IDLE_OFFSET,
		value, (value & XGMAC_IDLE_MASK), 0, 100000);
	if (ret) {
		dev_err(dwmac->dev, "Wait for xgmac idle timeout!!\n");
		return ret;
	}

	/* Set eth sctrl idle to bit 1 */
	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG60);
	value |= ETH_IDLE_MASK;
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG60);

	return ret;
}

/* PERI_PCTRL.XGMAC_MEM exit SD & DS */
static int xr_dwmac_mem_exit_sd_ds(struct xr_dwmac *dwmac)
{
	int ret = 0;
	u32 value = 0;

	/* On FPGA no need SD & DS Ctrl*/
	if (dwmac->is_fpga)
		return ret;

	/* Clean SD and DS bit */
	value = (u32)(XGMAC_MEM_SD_MASK | XGMAC_MEM_DS_MASK) << 16; // BMRW bit
	writel(value, dwmac->base.pctrl_base + MEM_LGROUP0_OFFSET);

	ret = readl_poll_timeout(dwmac->base.pctrl_base + MEM_LPSTATUS0_OFFSET,
		value, (value & (XGMAC_MEM_SD_ACK_MASK | XGMAC_MEM_DS_ACK_MASK)) == 0, 0, 100000);
	if (ret) {
		dev_err(dwmac->dev, "Wait for xgmac mem exit SD timeout!!\n");
		return ret;
	}

	return ret;
}

static int xr_dwmac_mem_entry_sd_ds(struct xr_dwmac *dwmac)
{
	int ret = 0;
	u32 value = 0;

	/* On FPGA no need SD & DS Ctrl*/
	if (dwmac->is_fpga)
		return ret;

	/* Set SD and DS bit */
	value = (u32)(XGMAC_MEM_SD_MASK | XGMAC_MEM_DS_MASK) << 16; // BMRW bit
	value |= XGMAC_MEM_SD_MASK; // Set SD bit
	value |= XGMAC_MEM_DS_MASK; // Set DS bit
	writel(value, dwmac->base.pctrl_base + MEM_LGROUP0_OFFSET);

	ret = readl_poll_timeout(dwmac->base.pctrl_base + MEM_LPSTATUS0_OFFSET,
		value, (value & XGMAC_MEM_SD_ACK_MASK), 0, 100000);
	if (ret) {
		dev_err(dwmac->dev, "Wait for xgmac mem exit SD timeout!!\n");
		return ret;
	}

	ret = readl_poll_timeout(dwmac->base.pctrl_base + MEM_LPSTATUS0_OFFSET,
		value, (value & XGMAC_MEM_DS_ACK_MASK), 0, 100000);
	if (ret) {
		dev_err(dwmac->dev, "Wait for xgmac mem exit DS timeout!!\n");
		return ret;
	}

	return ret;
}

static void xr_dwmac_assert_reset(struct xr_dwmac *dwmac)
{
	struct xr_eth_reset *resets = &dwmac->resets;

	reset_control_assert(resets->eth);
	reset_control_assert(resets->sctrl);
	reset_control_assert(resets->tbu);
	reset_control_assert(resets->xgmac);
}

static void xr_phy_reset(struct xr_dwmac *dwmac)
{
	struct xr_eth_reset *resets = &dwmac->resets;

	if (gpio_is_valid(resets->phy_reset_pin)) {
		gpio_direction_output(resets->phy_reset_pin, 0);
		fsleep(resets->extphy_reset_delay);
		/* Release the phy reset */
		gpio_direction_output(resets->phy_reset_pin, 1);
	}
}

static irqreturn_t dwmac_eth_wakeup_irq_handler(int irq, void *dev_id)
{
	struct xr_dwmac *dwmac = dev_id;

	dev_info(dwmac->dev, "eth_wakeup interrupt!!\n");

	return IRQ_HANDLED;
}

static int enable_wakeup(struct xr_dwmac *dwmac, bool enable)
{
	int ret = 0;

	if (IS_ERR(dwmac->wakeup_src))
		return ret;

	if (enable && !dwmac->wakeup_enabled) {
		ret = enable_irq_wake(dwmac->irq_pwr_wakeup);
		if (ret) {
			dev_err(dwmac->dev, "Can't enable eth_wakeup!!\n");
			return ret;
		}

		__pm_stay_awake(dwmac->wakeup_src);
		dwmac->wakeup_enabled = true;
		dev_info(dwmac->dev, "Enable eth_wakeup on GPIO %d!!\n", dwmac->wakeup_gpio);
	} else if (!enable && dwmac->wakeup_enabled) {
		ret = disable_irq_wake(dwmac->irq_pwr_wakeup);
		if (ret) {
			dev_err(dwmac->dev, "Can't disable eth_wakeup!!\n");
			return ret;
		}
		__pm_relax(dwmac->wakeup_src);
		dwmac->wakeup_enabled = false;
		dev_info(dwmac->dev, "Disable eth_wakeup on GPIO %d!!\n", dwmac->wakeup_gpio);
	} else {
		/* No action required */
	}

	return ret;
}

static int xr_eth_wakeup_irq_init(struct xr_dwmac *dwmac)
{
	int ret = 0;

	if (gpio_is_valid(dwmac->wakeup_gpio)) {
#if (KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE)
		ret = devm_gpio_request(dwmac->dev, dwmac->wakeup_gpio, "eth_wakeup_gpio");
#else
		ret = devm_gpio_request_one(dwmac->dev, dwmac->wakeup_gpio, GPIOF_IN, "eth_wakeup_gpio");
#endif
		if (ret) {
			dev_err(dwmac->dev, "Can't request eth_wakeup_gpio!!\n");
			return ret;
		}

		ret = gpio_direction_input(dwmac->wakeup_gpio);
		if (ret) {
			dev_err(dwmac->dev, "Can't set eth_wakeup_gpio as input!!\n");
			return ret;
		}

		dwmac->irq_pwr_wakeup = gpio_to_irq(dwmac->wakeup_gpio);
		if (ret) {
			dev_err(dwmac->dev, "Can't get eth_wakeup_irq!!\n");
			return ret;
		}

		dwmac->wakeup_src = wakeup_source_register(dwmac->dev, "eth_wakeup_src");
		if (IS_ERR(dwmac->wakeup_src)) {
			dev_err(dwmac->dev, "Can't register eth_wakeup_src!!\n");
			return ret;
		}

		ret = devm_request_irq(dwmac->dev, dwmac->irq_pwr_wakeup,
			dwmac_eth_wakeup_irq_handler, IRQF_TRIGGER_LOW | IRQF_ONESHOT,
			"eth_wakeup", dwmac);
		if (ret) {
			dev_err(dwmac->dev, "Can't request eth_wakeup_irq!!\n");
			goto request_irq_err;
		}

		ret = enable_wakeup(dwmac, true);
		if (ret) {
			dev_err(dwmac->dev, "Can't enable eth_wakeup!!\n");
			goto request_irq_err;
		}
	}

	return ret;
request_irq_err:
	wakeup_source_unregister(dwmac->wakeup_src);
	return ret;
}

static int xr_dwmac_eth_pll_enable(struct xr_dwmac *dwmac, bool enable)
{
	struct xr_eth_clk *eth_clk;
	int ret = 0;

	if (dwmac->is_fpga)
		return ret;

	eth_clk = &(dwmac->clks[dwmac->pll_clk_idx]);
	/* Disable eth pll */
	if (!enable) {
		clk_disable_unprepare(eth_clk->clk);
		dev_info(dwmac->dev, "ETH PLL disable %s\n", eth_clk->name);
		return ret;
	}

	/* Enable eth pll */
	ret = clk_set_rate(eth_clk->clk, eth_clk->rate);
	if (ret) {
		dev_err(dwmac->dev, "pll clk set rate failed\n");
		return ret;
	}
	ret = clk_prepare_enable(eth_clk->clk);
	if (ret) {
		dev_err(dwmac->dev, "pll clk enable failed\n");
		return ret;
	}

	dev_info(dwmac->dev, "ETH PLL enable %s\n", eth_clk->name);

	return ret;
}

static int xr_dwmac_eth_qos_config(struct xr_dwmac *dwmac)
{
	int ret;
	u32 value;

	ret = readl_poll_timeout(dwmac->base.eth_tpc_base + TPC_ASYNC_CFG,
		value, !(value & TPC_ASYNC_CFG_WRITE_CFG_DONE_MASK), 0, 100000);
	if (ret) {
		dev_err(dwmac->dev, "Wait for xgmac mem exit SD timeout!!\n");
		return ret;
	}

	value = readl(dwmac->base.eth_tpc_base + TPC_CFG_0);
	value &= ~TPC_CFG_0_COUNT_AW_MAX_MASK;
	value |= ((1U << TPC_CFG_0_COUNT_AW_MAX_SHIFT) | TPC_CFG_0_COUNT_OUTSTANDING_W_EN_MASK);
	writel(value, dwmac->base.eth_tpc_base + TPC_CFG_0);

	writel(TPC_HS2_ETH_CFG7_VAL, dwmac->base.eth_tpc_base + TPC_CFG_7);
	writel(TPC_HS2_ETH_CFG8_VAL, dwmac->base.eth_tpc_base + TPC_CFG_8);

	value = readl(dwmac->base.eth_tpc_base + TPC_ASYNC_CFG);
	value |= TPC_ASYNC_CFG_WRITE_CFG_EN_MASK;
	writel(value, dwmac->base.eth_tpc_base + TPC_ASYNC_CFG);

	ret = readl_poll_timeout(dwmac->base.eth_tpc_base + TPC_ASYNC_CFG,
		value, (value & TPC_ASYNC_CFG_WRITE_CFG_DONE_MASK), 0, 100000);
	if (ret) {
		dev_err(dwmac->dev, "Wait for xgmac mem exit SD timeout!!\n");
		return ret;
	}

	value = readl(dwmac->base.eth_tpc_base + TPC_ASYNC_CFG);
	value &= ~(u32)TPC_ASYNC_CFG_WRITE_CFG_EN_MASK;
	writel(value, dwmac->base.eth_tpc_base + TPC_ASYNC_CFG);

	return ret;
}

static int xr_dwmac_pinctrl_config(struct xr_dwmac *dwmac, const char *state)
{
	int ret;
	struct pinctrl_state *pinctrl_state;

	if (dwmac->is_fpga || (!xr_dwmac_is_rgmii(dwmac)))
		return 0;

	if (!dwmac->pinctrl) {
		dev_err(dwmac->dev, "No pinctrl device\n");
		return -ENODEV;
	}

	pinctrl_state = pinctrl_lookup_state(dwmac->pinctrl, state);
	if (IS_ERR(pinctrl_state)) {
		dev_err(dwmac->dev, "Failed to lookup %s pinctrl state\n", state);
		return PTR_ERR(pinctrl_state);
	}

	ret = pinctrl_select_state(dwmac->pinctrl, pinctrl_state);
	if (ret) {
		dev_err(dwmac->dev, "Failed to select %s pinctrl state\n", state);
		return ret;
	}

	return ret;
}

static int xr_dwmac_init(struct xr_dwmac *dwmac)
{
	struct xr_eth_reset *resets = &dwmac->resets;
	const struct xr_ops *ops = dwmac->ops;
	int ret;

	dev_info(dwmac->dev, "dwmac init\n");

	ret = xr_dwmac_powerup(dwmac, true);
	if (ret) {
		dev_err(dwmac->dev, "Power up xgmac failed!!\n");
		return ret;
	}

	ret = xr_dwmac_mem_exit_sd_ds(dwmac);
	if (ret) {
		dev_err(dwmac->dev, "XGMAC memory failed to exit SD/DS\n");
		return ret;
	}

	/* Release eth sub-system reset */
	ret = reset_control_deassert(resets->eth);
	if (ret) {
		dev_err(dwmac->dev, "Failed to deassert eth reset\n");
		return ret;
	}

	/* Release TBU sub-system reset */
	ret = reset_control_deassert(resets->tbu);
	if (ret) {
		dev_err(dwmac->dev, "Failed to deassert tbu reset\n");
		return ret;
	}

	/* Release sctrl sub-system reset */
	ret = reset_control_deassert(resets->sctrl);
	if (ret) {
		dev_err(dwmac->dev, "Failed to deassert sctrl reset\n");
		return ret;
	}

	ret = xr_dwmac_eth_pll_enable(dwmac, true);
	if (ret) {
		dev_err(dwmac->dev, "Config eth pll failed!!\n");
		return ret;
	}

	ret = xr_dwmac_early_clk_enable(dwmac, true);
	if (ret) {
		dev_err(dwmac->dev, "Enable xgmac early clk failed!!\n");
		return ret;
	}

	/*RGMII or SGMII*/
	switch (dwmac->phy_iface) {
	case PHY_INTERFACE_MODE_RGMII:
		dev_info(dwmac->dev, "init for RGMII\n");
		if (ops->set_to_rgmii)
			ops->set_to_rgmii(dwmac, dwmac->tx_delay, dwmac->rx_delay);
		break;

	case PHY_INTERFACE_MODE_RGMII_ID:
		dev_info(dwmac->dev, "init for RGMII_ID\n");
		if (ops->set_to_rgmii)
			ops->set_to_rgmii(dwmac, 0, 0);
		break;

	case PHY_INTERFACE_MODE_RGMII_RXID:
		dev_info(dwmac->dev, "init for RGMII_RXID\n");
		if (ops->set_to_rgmii)
			ops->set_to_rgmii(dwmac, dwmac->tx_delay, 0);
		break;

	case PHY_INTERFACE_MODE_RGMII_TXID:
		dev_info(dwmac->dev, "init for RGMII_TXID\n");
		if (ops->set_to_rgmii)
			ops->set_to_rgmii(dwmac, 0, dwmac->rx_delay);
		break;

	case PHY_INTERFACE_MODE_SGMII:
		dev_info(dwmac->dev, "init for SGMII\n");
		if (ops->set_to_sgmii)
			ops->set_to_sgmii(dwmac);
		break;

	default:
		dev_err(dwmac->dev, "unsupported interface %d", dwmac->phy_iface);
		break;
	}

	/* XGMAC release reset must after phy_intf_sel configed. */
	ret = reset_control_deassert(resets->xgmac);
	if (ret) {
		dev_err(dwmac->dev, "Failed to deassert xgmac reset\n");
		return ret;
	}

	ret = xr_dwmac_core_clk_enable(dwmac, true);
	if (ret) {
		dev_err(dwmac->dev, "Enable xgmac core clk failed!!\n");
		return ret;
	}

#ifdef CONFIG_XRING_O3_SMMU_ENABLE
	ret = xr_dwmac_smmu_init(dwmac);
	if (ret) {
		dev_err(dwmac->dev, "XGMAC SMMU init failed!!\n");
		return ret;
	}
#endif

	/* ETH IOC Config */
	ret = xr_dwmac_pinctrl_config(dwmac, "default");
	if (ret) {
		dev_err(dwmac->dev, "Config xgmac pinctrl failed!!\n");
		return ret;
	}

	ret = xr_dwmac_noc_setup_link(dwmac);
	if (ret) {
		dev_err(dwmac->dev, "Setup xgmac linkup failed!!\n");
		return ret;
	}

	ret = xr_dwmac_eth_qos_config(dwmac);
	if (ret) {
		dev_err(dwmac->dev, "Config xgmac qos failed!!\n");
		return ret;
	}

	/* PHY Powerup */
	ret = xr_phy_powerup(dwmac, true);
	if (ret) {
		dev_err(dwmac->dev, "PHY powerup failed!!\n");
		return ret;
	}

	/* Match 8211E phy */
	fsleep(5000);

	xr_phy_reset(dwmac);

	ret = xr_eth_wakeup_irq_init(dwmac);
	if (ret) {
		dev_err(dwmac->dev, "Config xgmac wakeup failed!!\n");
		return ret;
	}

	xr_dwmac_interrupt_unmask(dwmac);

	return ret;
}

static void xr_dwmac_deinit(struct xr_dwmac *dwmac, struct stmmac_priv *priv, bool is_suspend)
{
	dev_info(dwmac->dev, "Deinit xgmac\n");

	xr_dwmac_interrupt_mask(dwmac);
	xr_phy_powerup(dwmac, false);
	xr_dwmac_noc_setdown_link(dwmac);
	xr_dwmac_pinctrl_config(dwmac, "sleep");

#ifdef CONFIG_XRING_O3_SMMU_ENABLE
	if (priv)
		xr_dwmac_smmu_unmap_resource(dwmac, priv);

	xr_dwmac_smmu_deinit(dwmac);
#endif

	xr_dwmac_assert_reset(dwmac);
	xr_dwmac_core_clk_enable(dwmac, false);
	xr_dwmac_early_clk_enable(dwmac, false);
	xr_dwmac_eth_pll_enable(dwmac, false);
	xr_dwmac_mem_entry_sd_ds(dwmac);
	xr_dwmac_powerup(dwmac, false);

	if (!is_suspend && (!IS_ERR(dwmac->wakeup_src))) {
		enable_wakeup(dwmac, false);
		wakeup_source_unregister(dwmac->wakeup_src);
	}
}

#ifdef CONFIG_XRING_O3_SMMU_ENABLE
static int xr_dwmac_smmu_unmap_resource(struct xr_dwmac *dwmac, struct stmmac_priv *priv)
{

	struct device *dev = dwmac->dev;
	struct iommu_domain *domain;
	struct stmmac_dma_conf *dma_conf = &priv->dma_conf;
	struct stmmac_rx_queue *rx_q;
	struct stmmac_tx_queue *tx_q;
	u32 rx_count = priv->plat->rx_queues_to_use;
	u32 tx_count = priv->plat->tx_queues_to_use;
	u32 queue;

	if (!dwmac->smmu_enabled)
		return 0;

	if (!dwmac->smmu_mapped)
		return 0;

	domain = iommu_get_domain_for_dev(dev);

	if (IS_ERR(domain)) {
		dev_err(dev, "failed to get iommu domain\n");
		return PTR_ERR(domain);
	}

	for (queue = 0; queue < rx_count; queue++) {
		rx_q = &dma_conf->rx_queue[queue];
		xring_smmu_iommu_unmap(domain, rx_q->dma_rx_phy,
			dma_conf->dma_rx_size * sizeof(struct dma_desc));
	}

	for (queue = 0; queue < tx_count; queue++) {
		tx_q = &dma_conf->tx_queue[queue];
		xring_smmu_iommu_unmap(domain, tx_q->dma_tx_phy,
			dma_conf->dma_tx_size * sizeof(struct dma_desc));
	}

	dwmac->smmu_mapped = false;

	return 0;
};

static int xr_dwmac_smmu_map_resource(struct xr_dwmac *dwmac, struct stmmac_priv *priv)
{

	struct device *dev = dwmac->dev;
	struct iommu_domain *domain;
	struct stmmac_dma_conf *dma_conf = &priv->dma_conf;
	struct stmmac_rx_queue *rx_q;
	struct stmmac_tx_queue *tx_q;
	u32 rx_count = priv->plat->rx_queues_to_use;
	u32 tx_count = priv->plat->tx_queues_to_use;
	u32 queue;
	int prot = IOMMU_READ | IOMMU_WRITE;

	domain = iommu_get_domain_for_dev(dev);
	if (IS_ERR(domain)) {
		dev_err(dev, "failed to get iommu domain\n");
		return PTR_ERR(domain);
	}

	for (queue = 0; queue < rx_count; queue++) {
		rx_q = &dma_conf->rx_queue[queue];
		xring_smmu_iommu_map(domain, rx_q->dma_rx_phy,
			rx_q->dma_rx_phy,
			dma_conf->dma_rx_size * sizeof(struct dma_desc),
			prot,
			GFP_KERNEL);
	}

	for (queue = 0; queue < tx_count; queue++) {
		tx_q = &dma_conf->tx_queue[queue];
		xring_smmu_iommu_map(domain, tx_q->dma_tx_phy,
			tx_q->dma_tx_phy,
			dma_conf->dma_tx_size * sizeof(struct dma_desc),
			prot,
			GFP_KERNEL);
	}

	dwmac->smmu_mapped = true;

	return 0;
};

static void xr_dwmac_tbu_release_reset(struct xr_dwmac *dwmac)
{
	writel(1U << HSS2_SUB_CRG_CLKGT1_SET_GT_ACLK_HSS2_ETH_TBU_SHIFT, dwmac->base.crg_base + HSS2_SUB_CRG_CLKGT1_SET);
	writel(1U << HSS2_SUB_CRG_CLKGT1_SET_GT_PCLK_ETH_PERF_STAT_SHIFT, dwmac->base.crg_base + HSS2_SUB_CRG_CLKGT1_SET);
	writel(1U << HSS2_SUB_CRG_CLKGT1_SET_GT_PCLK_ETH_TPC_SHIFT, dwmac->base.crg_base + HSS2_SUB_CRG_CLKGT1_SET);
	writel(1U << HSS2_SUB_CRG_RST0_SET_IP_ARST_HSS2_ETH_TBU_N_SHIFT, dwmac->base.crg_base + HSS2_SUB_CRG_RST0_SET);
}

static void xr_dwmac_smmu_set_sid(struct xr_dwmac *dwmac)
{
	u32 value;

	writel(XGMAC_SMMU_SID(dwmac->sid), dwmac->base.sys_sctrl_base + PCIE_ETH_SYS_SCTRL_TBU_ETH_SID);

	value = XGMAC_SMMU_SSID(dwmac->ssid) | XGMAC_SMMU_SSIDV(dwmac->ssidv);
	writel(value, dwmac->base.sys_sctrl_base + PCIE_ETH_SYS_SCTRL_TBU_ETH_SSID);
}

static void xring_eth_smmu_tbu_bypass(struct xr_dwmac *dwmac, enum xring_smmu_tbu_bypass_option option)
{
	if (option == XRING_SMMU_TBU_BYPASS_ENABLE)
		writel(1, dwmac->base.smmu_sctrl_base + PCIE_ETH_SMMU_SCTRL_TBU_ETH_BYPASS);
	else
		writel(0, dwmac->base.smmu_sctrl_base + PCIE_ETH_SMMU_SCTRL_TBU_ETH_BYPASS);
}

static int xr_dwmac_smmu_init(struct xr_dwmac *dwmac)
{

	struct device *dev = dwmac->dev;
	int ret;

	if (dwmac->smmu_enabled) {
		dev_info(dev, "smmu is enabled, enable smmu");

		xr_dwmac_tbu_release_reset(dwmac);

		ret = xring_smmu_tbu_bypass(dev, (char *)"hss2_smmu_tbu6_bypass", XRING_SMMU_TBU_BYPASS_DISABLE);
		if (ret) {
			dev_err(dev, "smmu tbu6 bypass disable failed: %d\n", ret);
			return ret;
		}

		ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
		if (ret) {
			dev_err(dev, "smmu tcu power on failed: %d\n", ret);
			return ret;
		}

		ret = xring_smmu_tbu_ctrl(dev, (char *)"hss2_smmu_tbu6", XRING_SMMU_TBU_POWER_ON);
		if (ret) {
			dev_err(dev, "smmu tbu6 power on failed: %d\n", ret);
			return ret;
		}

		xr_dwmac_smmu_set_sid(dwmac);
	} else {
		dev_info(dev, "smmu is disabled, bypass smmu");

		xring_eth_smmu_tbu_bypass(dwmac, XRING_SMMU_TBU_BYPASS_ENABLE);
	}

	return 0;
}

static void xr_dwmac_smmu_deinit(struct xr_dwmac *dwmac)
{
	struct device *dev = dwmac->dev;
	int ret;

	if (dwmac->smmu_enabled) {
		ret = xring_smmu_tbu_ctrl(dev, (char *)"hss2_smmu_tbu6", XRING_SMMU_TBU_POWER_OFF);
		if (ret)
			dev_err(dev, "smmu tbu6 power off failed: %d\n", ret);

		ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
		if (ret)
			dev_err(dev, "smmu tcu power off failed: %d\n", ret);

		ret = xring_smmu_tbu_bypass(dev, (char *)"hss2_smmu_tbu6_bypass", XRING_SMMU_TBU_BYPASS_ENABLE);
		if (ret)
			dev_err(dev, "smmu tbu6 bypass enable failed: %d\n", ret);
	}
}
#endif

static void xr_dwmac_init_config(struct stmmac_priv *priv)
{
	struct xr_dwmac *dwmac = (struct xr_dwmac *)priv->plat->bsp_priv;
	struct plat_stmmacenet_data *plat = priv->plat;
	u32 tx_channels_count = plat->tx_queues_to_use;
	// u32 rx_channels_count = plat->rx_queues_to_use;
	u32 value;

	value = readl(dwmac->base.mac_base + XGMAC_DMA_MODE);
	value |= XGMAC_INTM_MASK;
	writel(value, dwmac->base.mac_base + XGMAC_DMA_MODE);

	/* Enable Transmit Error,Receive Error,Frame Preemption INT */
	value = readl(dwmac->base.mac_base + XGMAC_INT_EN);
	value |= ((u32)INT_ENABLE << XGMAC_FPEIE_SHIFT) |
				((u32)INT_ENABLE << XGMAC_RXESIE_SHIFT) |
				((u32)INT_ENABLE << XGMAC_TXESIE_SHIFT) |
				((u32)INT_ENABLE << XGMAC_LSIE_SHIFT);
	value &= ~((u32)INT_ENABLE << XGMAC_LPIE_SHIFT);
	writel(value, dwmac->base.mac_base + XGMAC_INT_EN);

	for (int channel = 0; channel < tx_channels_count - 2; channel++) {
		/* Enable Transmit Queue Underflow Interrupt Enable */
		value = readl(dwmac->base.mac_base + XGMAC_MTL_QINTEN(channel));
		value |= XGMAC_TXUIE;
		writel(value, dwmac->base.mac_base + XGMAC_MTL_QINTEN(channel));

		/* Enable Fatal Bus Error Enable, RX stopped Enable, TX Stopped Enable */
		value = readl(dwmac->base.mac_base + XGMAC_DMA_CH_INT_EN(channel));
		value |= XGMAC_FBEE | XGMAC_RXSE | XGMAC_TXSE;
		writel(value, dwmac->base.mac_base + XGMAC_DMA_CH_INT_EN(channel));
	}

	/* Set TDPS to 1 */
	value = readl(dwmac->base.mac_base + XGMAC_TX_EDMA_CTRL);
	value &= ~XGMAC_TDPS;
	value |= 0x01U;
	writel(value, dwmac->base.mac_base + XGMAC_TX_EDMA_CTRL);

	/* Set RDPS to 0 */
	value = readl(dwmac->base.mac_base + XGMAC_RX_EDMA_CTRL);
	value &= ~XGMAC_RDPS;
	writel(value, dwmac->base.mac_base + XGMAC_RX_EDMA_CTRL);

	/* Enable PTP Offload */
	if (dwmac->pto_en) {
		value = readl(priv->ptpaddr + PTP_PTO);
		value |= PTO_ENABLE;
		writel(value, priv->ptpaddr + PTP_PTO);
	}

	/* Disable jabber for TX */
	value = readl(dwmac->base.mac_base + XGMAC_TX_CONFIG);
	value &= ~XGMAC_CONFIG_JD;
	writel(value, dwmac->base.mac_base + XGMAC_TX_CONFIG);

	/* Set Giant Packet Size Limit for RX */
	value = readl(dwmac->base.mac_base + XGMAC_RX_CONFIG);
	value &= ~XGMAC_CONFIG_GPSL;
	value |= XGMAC_CONFIG_GPSLCE;
	value |= dwmac->giant_size << XGMAC_CONFIG_GPSL_SHIFT;
	writel(value, dwmac->base.mac_base + XGMAC_RX_CONFIG);
}

/* MTL_RxQ(#i)_Operation_Mode
 * FUP: h bit3 1 Forward Undersized Good Packets
 * FEP: h bit4 0 Forward Error Packets dropped.
 */
static void xr_dwmac_mtl_fup_fep(struct stmmac_priv *priv)
{
	struct xr_dwmac *dwmac = (struct xr_dwmac *)priv->plat->bsp_priv;
	u32 rx_channels_count = priv->plat->rx_queues_to_use;

	for (int channel = 0; channel < rx_channels_count; channel++) {
		u32 value = readl(dwmac->base.mac_base + XGMAC_MTL_RXQ_OPMODE(channel));
		/* Rx queue forwards the undersized good packets */
		value |= FUP_MASK;
		/* Rx queue drops the error packets */
		value &= ~FEP_MASK;
		writel(value, dwmac->base.mac_base + XGMAC_MTL_RXQ_OPMODE(channel));
	}
}

static int xr_adsp_msg_parse_kv(const char *buf, size_t count,
	struct eth_adsp_msg *out)
{
	char *kbuf, *p, *tok;
	int err = 0;
	size_t i;
	const struct kv_parser parsers[] = {
		{ "link_status",        XR_ADSP_KV_U8,  { .u8p = &out->link_status } },
		{ "gcl_status",         XR_ADSP_KV_U8,  { .u8p = &out->gcl_status } },
		{ "vlan_tag",           XR_ADSP_KV_U8,  { .u8p = &out->vlan_tag } },
		{ "stream_id",          XR_ADSP_KV_U64, { .u64p = &out->stream_id } },
		{ "max_transit_time",   XR_ADSP_KV_U32, { .u32p = &out->max_transit_time } },
		{ "format",             XR_ADSP_KV_U8,  { .u8p = &out->format } },
		{ "nsr",                XR_ADSP_KV_U32, { .u32p = &out->nsr } },
		{ "channels_per_frame", XR_ADSP_KV_U16, { .u16p = &out->channels_per_frame } },
		{ "bit_depth",          XR_ADSP_KV_U8,  { .u8p = &out->bit_depth } },
		{ "data_length",        XR_ADSP_KV_U16, { .u16p = &out->data_length } },
		{ "sparse_timestamp",   XR_ADSP_KV_U8,  { .u8p = &out->sparse_timestamp } },
		{ "reserved1",          XR_ADSP_KV_U16, { .u16p = &out->reserved1 } },
		{ "reserved2",          XR_ADSP_KV_U32, { .u32p = &out->reserved2 } },
	};

	if (!buf || !out)
		return -EINVAL;

	if (!count || count > PAGE_SIZE)
		return -EINVAL;

	kbuf = kmemdup_nul(buf, count, GFP_KERNEL);
	if (!kbuf)
		return -ENOMEM;

	p = kbuf;
	while ((tok = strsep(&p, " \t\n")) != NULL) {
		char *eq, *key, *val;
		bool matched = false;

		if (!*tok)
			continue;

		eq = strchr(tok, '=');
		if (!eq) {
			err = -EINVAL;
			goto out_free;
		}

		*eq = '\0';
		key = tok;
		val = eq + 1;

		for (i = 0; i < ARRAY_SIZE(parsers); i++) {
			if (strcmp(key, parsers[i].key))
				continue;

			matched = true;
			switch (parsers[i].type) {
			case XR_ADSP_KV_U8:
				err = parse_u8(val, parsers[i].dst.u8p);
				break;
			case XR_ADSP_KV_U16:
				err = parse_u16(val, parsers[i].dst.u16p);
				break;
			case XR_ADSP_KV_U32:
				err = parse_u32(val, parsers[i].dst.u32p);
				break;
			case XR_ADSP_KV_U64:
				err = parse_u64(val, parsers[i].dst.u64p);
				break;
			default:
				err = -EINVAL;
				break;
			}
			break;
		}

		if (!matched)
			err = -EINVAL;

		if (err)
			goto out_free;
	}

out_free:
	kfree(kbuf);
	return err;
}

static int xr_adsp_msg_send(struct xr_dwmac *dwmac)
{
	struct eth_adsp_msg *msg = dwmac->adsp_msg;
	int ret;

	/* config msg header */
	msg->header.cmd_id = XR_ETH_AP_MSG_ID_LINK_STATUS;

	ret = xr_eth_ipc_send_msg_wait_ack(msg, sizeof(struct eth_adsp_msg),
					     ETH_IPC_DEFAULT_TIMEOUT);
	if (ret) {
		dev_err(dwmac->dev, "Failed to send adsp msg or wait ack failed: %d\n", ret);
		return ret;
	}

	return ret;
}

static ssize_t adsp_cfg_store(struct device *dev, struct device_attribute *attr,
	const char *buf, size_t count)
{
	struct net_device *ndev = dev_get_drvdata(dev->parent);
	struct stmmac_priv *priv = netdev_priv(ndev);
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;
	int ret;

	ret = xr_adsp_msg_parse_kv(buf, count, dwmac->adsp_msg);
	if (ret) {
		dev_err(dwmac->dev, "Failed to parse adsp msg\n");
		return ret;
	}

	ret = xr_adsp_msg_send(dwmac);
	if (ret) {
		dev_err(dwmac->dev, "Failed to send adsp msg\n");
		return ret;
	}

	return count;
}

static ssize_t adsp_cfg_show(struct device *dev, struct device_attribute *attr,
	char *buf)
{
	struct net_device *ndev = dev_get_drvdata(dev->parent);
	struct stmmac_priv *priv = netdev_priv(ndev);
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;
	struct eth_adsp_msg *msg = dwmac->adsp_msg;

	return scnprintf(buf, PAGE_SIZE,
		"link_status=%u\n"
		"gcl_status=%u\n"
		"vlan_tag=%u\n"
		"stream_id=%llu\n"
		"max_transit_time=%u\n"
		"format=%u\n"
		"nsr=%u\n"
		"channels_per_frame=%u\n"
		"bit_depth=%u\n"
		"data_length=%u\n"
		"sparse_timestamp=%u\n",
		msg->link_status,
		msg->gcl_status,
		msg->vlan_tag,
		msg->stream_id,
		msg->max_transit_time,
		msg->format,
		msg->nsr,
		msg->channels_per_frame,
		msg->bit_depth,
		msg->data_length,
		msg->sparse_timestamp);
}

static DEVICE_ATTR_RW(adsp_cfg);

static int link_state_change(struct net_device *ndev, enum stmmac_link_status state)
{
	struct stmmac_priv *priv = netdev_priv(ndev);
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;
	struct eth_adsp_msg *msg = dwmac->adsp_msg;
	int ret;

	dev_info(dwmac->dev, "link state change to %u\n", state);

	msg->link_status = state;
	ret = xr_adsp_msg_send(dwmac);
	if (ret)
		return ret;

	return ret;
}

static int xr_drv_init_config(struct net_device *ndev)
{
	struct stmmac_priv *mac_priv = netdev_priv(ndev);
	struct xr_dwmac *dwmac = mac_priv->plat->bsp_priv;
	struct mac_device_info *mac = mac_priv->hw;
	struct plat_stmmacenet_data *plat = mac_priv->plat;

	/* Not support eee */
	mac_priv->dma_cap.eee = 0;

	/* Disable ptp offload */
	mac_priv->dma_cap.ptoen = dwmac->pto_en;

	/* AXI Undefined Burst Length */
	plat->axi->axi_fb = true;

	/* Disable Double VLAN */
	mac_priv->dma_cap.dvlan = 0;

	/* Max speed limited */
	if (dwmac->is_fpga) {
		mac->link.caps = clear_bit_range(mac->link.caps, get_bit_number(MAC_10HD), get_bit_number(MAC_400000FD));
		mac->link.caps |= MAC_100FD;
	}

	mac_priv->xr_cb = devm_kzalloc(dwmac->dev, sizeof(*mac_priv->xr_cb), GFP_KERNEL);
	if (!mac_priv->xr_cb)
		return -ENOMEM;

	mac_priv->xr_cb->link_state_change = link_state_change;

	return 0;
}

static struct phylink_pcs *xr_dwmac_select_pcs(struct stmmac_priv *priv, phy_interface_t interface)
{
	if (priv->hw->xpcs)
		return &priv->hw->xpcs->pcs;
	else
		return NULL;
}

static void rgmii_clk_check(struct xr_dwmac *dwmac, struct xr_eth_clk *xr_clk)
{
	struct device_node *np = dwmac->dev->of_node;
	const char *rgmii_clk_name = NULL;
	int cnt = 0;
	int i;

	cnt = of_property_count_strings(np, "rgmii-clock-names");
	for (i = 0; i < cnt; i++) {
		if (of_property_read_string_index(np, "rgmii-clock-names", i, &rgmii_clk_name)) {
			dev_err(dwmac->dev, "Can not read rgmii-clock-names property!!\n");
			continue;
		}

		if (strstr(xr_clk->name, rgmii_clk_name))
			xr_clk->rgmii_clk_only = true;
	}
}

static void sgmii_clk_check(struct xr_dwmac *dwmac, struct xr_eth_clk *xr_clk)
{
	struct device_node *np = dwmac->dev->of_node;
	const char *sgmii_clk_name = NULL;
	int cnt = 0;
	int i;

	cnt = of_property_count_strings(np, "sgmii-clock-names");
	for (i = 0; i < cnt; i++) {
		if (of_property_read_string_index(np, "sgmii-clock-names", i, &sgmii_clk_name)) {
			dev_err(dwmac->dev, "Can not read sgmii-clock-names property!!\n");
			continue;
		}

		if (strstr(xr_clk->name, sgmii_clk_name))
			xr_clk->sgmii_clk_only = true;
	}
}

static void mac_core_clk_check(struct xr_dwmac *dwmac, struct xr_eth_clk *xr_clk)
{
	struct device_node *np = dwmac->dev->of_node;
	const char *mac_core_clk_name = NULL;
	int cnt = 0;
	int i;

	cnt = of_property_count_strings(np, "mac-core-clock-names");
	for (i = 0; i < cnt; i++) {
		if (of_property_read_string_index(np, "mac-core-clock-names", i, &mac_core_clk_name)) {
			dev_err(dwmac->dev, "Can not read mac-core-clock-names property!!\n");
			continue;
		}

		if (strstr(xr_clk->name, mac_core_clk_name))
			xr_clk->is_mac_core_clk = true;
	}
}

static int xr_dwmac_get_clocks(struct plat_stmmacenet_data *plat)
{
	struct xr_dwmac *dwmac = (struct xr_dwmac *)plat->bsp_priv;
	struct device_node *np = dwmac->dev->of_node;
	struct xr_eth_clk *xr_clk;
	int ret = 0;
	int idx;

	dwmac->clk_cnt = of_property_count_strings(np, "clock-names");
	if ((dwmac->clk_cnt < MAX_CLK_NUM) && (dwmac->clk_cnt > 0)) {
		for (idx = 0; idx < dwmac->clk_cnt; idx++) {
			xr_clk = &(dwmac->clks[idx]);
			/* Get clock names */
			ret = of_property_read_string_index(np, "clock-names", idx, &xr_clk->name);
			if (ret) {
				dev_err(dwmac->dev, "Can not read clock-names property!!\n");
				dwmac->clk_cnt = 0;
				return ret;
			}

			rgmii_clk_check(dwmac, xr_clk);
			sgmii_clk_check(dwmac, xr_clk);
			mac_core_clk_check(dwmac, xr_clk);

			/* Get clk */
			xr_clk->clk = devm_clk_get(dwmac->dev, xr_clk->name);
			if (IS_ERR(xr_clk->clk)) {
				dev_err(dwmac->dev, "Can not get clocks: %s\n", xr_clk->name);
				dwmac->clk_cnt = 0;
				return -ENODEV;
			}

			/* Get clk rate */
			ret = of_property_read_u32_index(np, "clocks-freq", idx, &xr_clk->rate);
			if (ret) {
				dev_err(dwmac->dev, "Can not read clocks-freq property!!\n");
				dwmac->clk_cnt = 0;
				return ret;
			}

			/* Set ptp ref */
			if (strstr(xr_clk->name, "ptp_ref"))
				plat->clk_ptp_rate = xr_clk->rate;

			if (strstr(xr_clk->name, "clk_eth_pll")) {
				dwmac->pll_clk_idx = idx;
				if (xr_dwmac_is_rgmii(dwmac))
					of_property_read_u32(np, "rgmii-pll-freq", &xr_clk->rate);
				else
					of_property_read_u32(np, "sgmii-pll-freq", &xr_clk->rate);
			}

			dev_info(dwmac->dev, "clk: %s, rate: %u\n", xr_clk->name, xr_clk->rate);
		}
	}

	return ret;
}

static int xr_dwmac_get_phy_reset(struct plat_stmmacenet_data *plat)
{
	struct xr_dwmac *dwmac = (struct xr_dwmac *)plat->bsp_priv;
	struct xr_eth_reset *resets = &dwmac->resets;
	int ret = 0;

	/* Get phy reset */
	if (plat->phy_node) {
		/* external phy reset */
		resets->phy_reset_pin = of_get_named_gpio(plat->phy_node, "phy-reset-gpios", 0);
		if (gpio_is_valid(resets->phy_reset_pin)) {
			ret = of_property_read_u32(plat->phy_node, "reset-assert-us", &resets->extphy_reset_delay);
			if (ret) {
				resets->extphy_reset_delay = 10000;
				dev_warn(dwmac->dev, "Can not read property: reset-assert-us. Use default value: %d\n",
					resets->extphy_reset_delay);
			}
#if (KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE)
			ret = devm_gpio_request_one(dwmac->dev, resets->phy_reset_pin, GPIOF_OUT_INIT_LOW, "phy_reset");
#else
			ret = devm_gpio_request(dwmac->dev, resets->phy_reset_pin, "phy_reset");
#endif
			if (ret) {
				dev_err(dwmac->dev, "Request phy reset pin failed!!\n");
				return ret;
			}
		} else {
			dev_err(dwmac->dev, "Can not get PHY reset pin!!\n");
			return -EINVAL;
		}
	} else {
		dev_err(dwmac->dev, "Can not find phy node!!\n");
	}

	return ret;
}

static int xr_dwmac_parse_data(struct plat_stmmacenet_data *plat)
{
	struct xr_dwmac *dwmac = (struct xr_dwmac *)plat->bsp_priv;
	struct device_node *np = dwmac->dev->of_node;
	struct xr_eth_reset *resets = &dwmac->resets;
	u32 value = 0;
	int ret = 0;

	dwmac->is_fpga = of_property_read_bool(np, "is-fpga");

	/* Get phy regulator */
	dwmac->phy_regulator = devm_regulator_get(dwmac->dev, "phy");
	if (IS_ERR(dwmac->phy_regulator)) {
		ret = PTR_ERR(dwmac->phy_regulator);
		dev_err_probe(dwmac->dev, ret, "failed to get phy regulator\n");
	}

	/* Get eth regulator */
	dwmac->mac_regulator = devm_regulator_get(dwmac->dev, "mac");
	if (IS_ERR(dwmac->mac_regulator)) {
		ret = PTR_ERR(dwmac->mac_regulator);
		dev_err_probe(dwmac->dev, ret, "failed to get eth regulator\n");
		return ret;
	}

	/* Get eth reset */
	resets->xgmac = devm_reset_control_get_exclusive(dwmac->dev, "rst_xgmac");
	if (IS_ERR(resets->xgmac)) {
		ret = PTR_ERR(resets->xgmac);
		dev_err(dwmac->dev, "Can't get reset control for xgmac!!\n");
		return ret;
	}

	/* Get TBU reset */
	resets->tbu = devm_reset_control_get_optional_exclusive(dwmac->dev, "rst_tbu");
	if (IS_ERR(resets->tbu)) {
		ret = PTR_ERR(resets->tbu);
		dev_err(dwmac->dev, "Can't get reset control for tbu!!\n");
		return ret;
	}

	/* Get sctrl reset */
	resets->sctrl = devm_reset_control_get_optional_shared(dwmac->dev, "rst_sctrl");
	if (IS_ERR(resets->sctrl)) {
		ret = PTR_ERR(resets->sctrl);
		dev_err(dwmac->dev, "Can't get reset control for sctrl!!\n");
		return ret;
	}

	/* Get eth reset */
	resets->eth = devm_reset_control_get_optional_shared(dwmac->dev, "rst_eth");
	if (IS_ERR(resets->eth)) {
		ret = PTR_ERR(resets->eth);
		dev_err(dwmac->dev, "Can't get reset control for eth!!\n");
		return ret;
	}

	dwmac->pps_exist = of_property_read_bool(np, "has-pps");
	dwmac->pto_en = of_property_read_bool(np, "pto-en");

	ret = of_property_read_u32(np, "eth,smmu-sid", &dwmac->sid);
	if (ret)
		dev_err(dwmac->dev, "Can't get smmu-sid from DT!!\n");

	ret = of_property_read_u32(np, "eth,smmu-ssid", &dwmac->ssid);
	if (ret)
		dev_err(dwmac->dev, "Can't get smmu-ssid from DT!!\n");

	ret = of_property_read_u32(np, "eth,smmu-ssidv", &dwmac->ssidv);
	if (ret)
		dev_err(dwmac->dev, "Can't get smmu-ssidv from DT!!\n");

	dwmac->smmu_enabled = of_property_read_bool(np, "eth,smmu_enable");
	if (smmu_disable)
		dwmac->smmu_enabled = false;

	/* Get phy mode */
	ret = of_get_phy_mode(np, &dwmac->phy_iface);
	if (ret) {
		dev_err(dwmac->dev, "Can't get phy mode from DT!!\n");
		return ret;
	}

	/* Get phy mode */
	dwmac->phy_iface = plat->phy_interface;

	/* Get eth clocks. */
	ret = xr_dwmac_get_clocks(plat);
	if (ret)
		return ret;
	/* Get phy reset */
	ret = xr_dwmac_get_phy_reset(plat);
	if (ret)
		return ret;

	ret = of_property_read_u32(np, "rx_delay", &value);
	if (ret) {
		dwmac->rx_delay = 0x10;
		dev_warn(dwmac->dev, "Can not read property: rx_delay.");
		dev_warn(dwmac->dev, "set rx_delay to 0x%x\n", dwmac->rx_delay);
	} else {
		dev_info(dwmac->dev, "RX delay(0x%x).\n", value);
		dwmac->rx_delay = value;
	}

	ret = of_property_read_u32(np, "tx_delay", &value);
	if (ret) {
		dwmac->tx_delay = txdelay;
		dev_warn(dwmac->dev, "Can not read property: tx_delay.");
		dev_warn(dwmac->dev, "set tx_delay to 0x%x\n", dwmac->tx_delay);
	} else {
		dev_info(dwmac->dev, "TX delay(0x%x).\n", value);
		dwmac->tx_delay = value;
	}

	if (txdelay > 0)
		dwmac->tx_delay = txdelay;

	ret = of_property_read_u32(np, "ptp_ts_select", &value);
	if (ret) {
		dwmac->ptp_ts = ptp_ts;
		dev_warn(dwmac->dev, "Can not read property: ptp_ts_select.");
		dev_warn(dwmac->dev, "PTP timestamp select: %s\n",
			(dwmac->ptp_ts ? "external_timestamp" : "internal_timestamp"));
		ret = 0;
	} else {
		dev_info(dwmac->dev, "PTP timestamp select: %s.\n",
			(value ? "external_timestamp" : "internal_timestamp"));
		dwmac->ptp_ts = value;
	}

	if (!dwmac->is_fpga && xr_dwmac_is_rgmii(dwmac)) {
		dwmac->pinctrl = devm_pinctrl_get(dwmac->dev);
		if (IS_ERR(dwmac->pinctrl)) {
			dev_err(dwmac->dev, "Can't get pinctrl!!\n");
			return PTR_ERR(dwmac->pinctrl);
		}
	}

	dwmac->wakeup_gpio = of_get_named_gpio(np, "eth_wakeup_gpio", 0);
	if (!gpio_is_valid(dwmac->wakeup_gpio))
		dev_err(dwmac->dev, "Can't get eth_wakeup_gpio!!\n");

	ret = of_property_read_u32(np, "giant-size", &value);
	if (ret) {
		dev_warn(dwmac->dev, "Can not read property: giant-size.");
		dev_warn(dwmac->dev, "set giant-size to 1522 bytes\n");
		dwmac->giant_size = 1522; /* 1522 bytes with vlan tag */
		ret = 0;
	} else
		dwmac->giant_size = value;

	return ret;
}

#if (KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE)
static void xr_dwmac_fix_speed(void *priv, unsigned int speed, unsigned int mode)
#else
static void xr_dwmac_fix_speed(void *priv, int speed, unsigned int mode)
#endif
{
	struct xr_dwmac *dwmac = priv;

	const struct xr_ops *ops = dwmac->ops;

	dwmac->speed = speed;

	switch (dwmac->phy_iface) {
	case PHY_INTERFACE_MODE_RGMII:
	case PHY_INTERFACE_MODE_RGMII_ID:
	case PHY_INTERFACE_MODE_RGMII_RXID:
	case PHY_INTERFACE_MODE_RGMII_TXID:
		if (ops->set_rgmii_speed)
			ops->set_rgmii_speed(dwmac, speed);
		break;
	case PHY_INTERFACE_MODE_SGMII:
		if (ops->set_sgmii_speed)
			ops->set_sgmii_speed(dwmac, speed);
		break;

	default:
		dev_err(dwmac->dev, "unsupported interface %d", dwmac->phy_iface);
		break;
	}
}

static void __iomem *xr_devm_ioremap_resource_byname(struct platform_device *pdev, const char *name)
{
	struct resource *res;

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, name);
	if (!res) {
		dev_err(&pdev->dev, "Can not get %s for ioremap\n", name);
		return ERR_PTR(-EINVAL);
	}

	if (!res || resource_type(res) != IORESOURCE_MEM) {
		dev_err(&pdev->dev, "invalid resource %pR\n", res);
		return IOMEM_ERR_PTR(-EINVAL);
	}

	return devm_ioremap(&pdev->dev, res->start, resource_size(res));
}

static int xr_dwmac_get_platform_resources(struct platform_device *pdev, struct xr_dwmac *dwmac,
	struct stmmac_resources *stmmac_res)
{
	struct resource *res;

	/* Get IRQ information early to have an ability to ask for deferred
	 * probe if needed before we went too far with resource allocation.
	 */
	stmmac_res->irq = platform_get_irq_byname(pdev, "macirq");
	if (stmmac_res->irq < 0) {
		dev_err(&pdev->dev, "IRQ macirq not found\n");
		return stmmac_res->irq;
	}

	/* Note: lpi_irq removed, handled via other mechanisms */

	dwmac->base.mac_base = devm_platform_ioremap_resource_byname(pdev, "xgmac");
	if (PTR_ERR_OR_ZERO(dwmac->base.mac_base)) {
		dev_err(&pdev->dev, "Can not get xgmac for ioremap\n");
		return PTR_ERR_OR_ZERO(dwmac->base.mac_base);
	}

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "xgmac");
	if (!res) {
		dev_err(&pdev->dev, "Can not get xgmac base for ioremap\n");
		return -EINVAL;
	}

	dwmac->base.mac_phy_base = res->start;

	dwmac->base.sctrl_base = devm_platform_ioremap_resource_byname(pdev, "eth_sctrl");
	if (PTR_ERR_OR_ZERO(dwmac->base.sctrl_base)) {
		dev_err(&pdev->dev, "Can not get sctrl for ioremap\n");
		return PTR_ERR_OR_ZERO(dwmac->base.sctrl_base);
	}

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "eth_sctrl");
	if (!res) {
		dev_err(&pdev->dev, "Can not get xgmac base for ioremap\n");
		return -EINVAL;
	}

	dwmac->base.sctrl_phy_base = res->start;

	dwmac->base.actrl_base = xr_devm_ioremap_resource_byname(pdev, "lpis_actrl");
	if (PTR_ERR_OR_ZERO(dwmac->base.actrl_base)) {
		dev_err(&pdev->dev, "Can not get lpis_actrl for ioremap\n");
		return PTR_ERR_OR_ZERO(dwmac->base.actrl_base);
	}

	dwmac->base.pctrl_base = xr_devm_ioremap_resource_byname(pdev, "peri_pctrl");
	if (PTR_ERR_OR_ZERO(dwmac->base.pctrl_base)) {
		dev_err(&pdev->dev, "Can not get peri_pctrl for ioremap\n");
		return PTR_ERR_OR_ZERO(dwmac->base.pctrl_base);
	}

	dwmac->base.crg_base = xr_devm_ioremap_resource_byname(pdev, "hss2_subcrg");
	if (PTR_ERR_OR_ZERO(dwmac->base.crg_base)) {
		dev_err(&pdev->dev, "Can not get hss2_subcrg for ioremap\n");
		return PTR_ERR_OR_ZERO(dwmac->base.crg_base);
	}

	dwmac->base.sys_sctrl_base = xr_devm_ioremap_resource_byname(pdev, "pcie_eth_sys_sctrl");
	if (PTR_ERR_OR_ZERO(dwmac->base.sys_sctrl_base)) {
		dev_err(&pdev->dev, "Can not get pcie_eth_sys_sctrl for ioremap\n");
		return PTR_ERR_OR_ZERO(dwmac->base.sys_sctrl_base);
	}

	dwmac->base.smmu_sctrl_base = xr_devm_ioremap_resource_byname(pdev, "pcie_eth_smmu_sctrl");
	if (PTR_ERR_OR_ZERO(dwmac->base.smmu_sctrl_base)) {
		dev_err(&pdev->dev, "Can not get pcie_eth_smmu_sctrl for ioremap\n");
		return PTR_ERR_OR_ZERO(dwmac->base.smmu_sctrl_base);
	}

	dwmac->base.eth_tpc_base = xr_devm_ioremap_resource_byname(pdev, "eth_tpc");
	if (PTR_ERR_OR_ZERO(dwmac->base.eth_tpc_base)) {
		dev_err(&pdev->dev, "Can not get eth_tpc for ioremap\n");
		return PTR_ERR_OR_ZERO(dwmac->base.eth_tpc_base);
	}

	stmmac_res->addr = dwmac->base.mac_base;

	return 0;
}

static void xr_ptp_internal_config(struct stmmac_priv *priv)
{
	u32 value;
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;

	// Config PTP TCR for internal timestamp
	value = readl(priv->ptpaddr + PTP_TCR);
	value &= ~PTP_TCR_ESTI_MASK;
	writel(value, priv->ptpaddr + PTP_TCR);

	value = readl(dwmac->base.sctrl_base + PPS_OUT_SR_OFFSET);
	/* Config PPS OUT Source from xgmac */
	value |= (u32)PPS_OUT_SR_MASK;
	writel(value, dwmac->base.sctrl_base + PPS_OUT_SR_OFFSET);
}

static void xr_ptp_external_config(struct stmmac_priv *priv)
{
	u32 value;
	struct timespec64 now;
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;

	/* initialize system time */
	ktime_get_real_ts64(&now);

	/* Config PTP Timestamp */
	writel((u32)now.tv_nsec, dwmac->base.sctrl_base + PTP_TIMESTAMP_L);
	writel((u32)now.tv_sec, dwmac->base.sctrl_base + PTP_TIMESTAMP_H);
	/* Config local PTP Timestamp */
	writel((u32)now.tv_nsec, dwmac->base.sctrl_base + LOCAL_PTP_TIMESTAMP_L);
	writel((u32)now.tv_sec, dwmac->base.sctrl_base + LOCAL_PTP_TIMESTAMP_H);

	/* Config PTP TCR for external timestamp input */
	value = readl(priv->ptpaddr + PTP_TCR);
	value |= PTP_TCR_ESTI_MASK;
	writel(value, priv->ptpaddr + PTP_TCR);

	/* Config PPS OUT Source from misc */
	value = readl(dwmac->base.sctrl_base + PPS_OUT_SR_OFFSET);
	value &= ~(u32)PPS_OUT_SR_MASK;
	writel(value, dwmac->base.sctrl_base + PPS_OUT_SR_OFFSET);

	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG32);
	if (dwmac->pps_exist) {
		// Config pps INT mask
		value = readl(dwmac->base.sctrl_base + PPS_INTR_MASK_OFFSET);
		value &= ~(u32)PPS_INTR_MASK_MASK;
		writel(value, dwmac->base.sctrl_base + PPS_INTR_MASK_OFFSET);
	}
}

#ifdef CONFIG_DEBUG_FS
static int xr_dwmac_mac_reg_show(struct seq_file *seq, void *v)
{
	struct net_device *dev = seq->private;
	struct stmmac_priv *priv = netdev_priv(dev);
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;
	u32 reg;
	int i;

	seq_puts(seq, "==============================\n");
	seq_puts(seq, "\tMAC registers:\n");
	seq_puts(seq, "==============================\n");

	for (i = 0; i < XGMAC_REGSIZE; i++) {
		void __iomem *reg_addr = priv->ioaddr + (i * 4);

		reg = readl(reg_addr);
		seq_printf(seq, "[0x%8llx]: 0x%x\n", (dwmac->base.mac_phy_base + (i * 4)),
			le32_to_cpu(reg));
	}

	seq_puts(seq, "==============================\n");
	seq_puts(seq, "\tSCTRL registers:\n");
	seq_puts(seq, "==============================\n");
	for (i = 0; i < ETH_SCTRL_REGSIZE; i++) {
		void __iomem *reg_addr = dwmac->base.sctrl_base + (i * 4);

		reg = readl(reg_addr);
		seq_printf(seq, "[0x%8llx]: 0x%x\n", (dwmac->base.sctrl_phy_base + (i * 4)),
			le32_to_cpu(reg));
	}

	return 0;
}
DEFINE_SHOW_ATTRIBUTE(xr_dwmac_mac_reg);

static int xr_dwmac_phy_reg_show(struct seq_file *seq, void *v)
{
	struct net_device *dev = seq->private;
	struct stmmac_priv *priv = netdev_priv(dev);
	struct dw_xpcs *xpcs = priv->hw->xpcs;
	struct mdio_device *mdiodev = xpcs->mdiodev;
	struct xr_dw_xpcs *pxpcs = mdiodev->bus->priv;
	u32 reg;
	int i;

	seq_puts(seq, "==============================\n");
	seq_puts(seq, "\tPHY registers:\n");
	seq_puts(seq, "==============================\n");

	for (i = 0; i <= DW_ETH_PHY_END_REG; i++) {
		void __iomem *reg_addr = pxpcs->phy5_cr_base + (i << 2);

		reg = readl(reg_addr);
		seq_printf(seq, "[0x%8llx]: 0x%x\n", (pxpcs->phy5_cr_phyaddr + (i << 2)),
					le32_to_cpu(reg));
	}

	return 0;
}
DEFINE_SHOW_ATTRIBUTE(xr_dwmac_phy_reg);

static struct dentry *mac_reg_file;
static struct dentry *phy_reg_file;
static void xr_create_debug_fs(struct stmmac_priv *priv)
{
	if (priv->dbgfs_dir) {
		mac_reg_file = debugfs_create_file("mac_reg", 0444, priv->dbgfs_dir, priv->dev,
										&xr_dwmac_mac_reg_fops);
		if (!mac_reg_file)
			netdev_err(priv->dev, "Failed to create mac_reg file\n");

		phy_reg_file = debugfs_create_file("phy_reg", 0444, priv->dbgfs_dir, priv->dev,
										&xr_dwmac_phy_reg_fops);
		if (!phy_reg_file)
			netdev_err(priv->dev, "Failed to create phy_reg file\n");
	}

}

static void xr_remove_debug_fs(struct stmmac_priv *priv)
{
	if (!priv->dbgfs_dir)
		return;

	debugfs_remove(mac_reg_file);
	debugfs_remove(phy_reg_file);
}
#endif

// Config for external PTP timestamp and etc.
static void xr_xgmac_spec_config(struct stmmac_priv *priv)
{
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;

	if (dwmac->ptp_ts == PTP_TS_INTERNAL)
		xr_ptp_internal_config(priv);
	else
		xr_ptp_external_config(priv);

#ifdef CONFIG_XRING_O3_SMMU_ENABLE
	if (dwmac->smmu_enabled)
		xr_dwmac_smmu_map_resource(dwmac, priv);
#endif

	/* Config the specfication of the xgmac */
	xr_dwmac_init_config(priv);

	/* Set fup & fep bit */
	xr_dwmac_mtl_fup_fep(priv);

#ifdef CONFIG_DEBUG_FS
	xr_create_debug_fs(priv);
#endif
}

static void update_ptp_timestamp(struct xr_dwmac *dwmac)
{
	struct timespec64 now;
	u32 value;

	// Clear pps INT
	value = readl(dwmac->base.sctrl_base + PPS_INTR_MASK_OFFSET);
	value |= PPS_INTR_MASK_MASK;
	writel(value, dwmac->base.sctrl_base + PPS_INTR_MASK_OFFSET);

	/* initialize system time */
	ktime_get_real_ts64(&now);

	// Config PTP
	writel((u32)now.tv_nsec, dwmac->base.sctrl_base + PTP_TIMESTAMP_L);
	writel((u32)now.tv_sec, dwmac->base.sctrl_base + PTP_TIMESTAMP_H);
	// Config local PTP
	writel((u32)now.tv_nsec, dwmac->base.sctrl_base + LOCAL_PTP_TIMESTAMP_L);
	writel((u32)now.tv_sec, dwmac->base.sctrl_base + LOCAL_PTP_TIMESTAMP_H);

	// Config pps INT mask
	value = readl(dwmac->base.sctrl_base + PPS_INTR_MASK_OFFSET);
	value &= ~(u32)PPS_INTR_MASK_MASK;
	writel(value, dwmac->base.sctrl_base + PPS_INTR_MASK_OFFSET);
}

static struct irq_chip mac_virtual_intc_irq_chip = {
	.name = "mac_virtual_intc",
};

static void xr_dwmac_interrupt_unmask(struct xr_dwmac *dwmac)
{
	u32 value;

	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG57);
	value &= ~(XGMAC_SBD_PERCH_TX_INTR_O_ACPU_MASK | XGMAC_SBD_PERCH_RX_INTR_O_ACPU_MASK);
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG57);

	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG59);
	value &= ~(XGMAC_SBD_INTR_O_ACPU_MASK | XPCS_SBD_INTR_O_ACPU_MASK | INTR_PPS_ACPU_MASK | PMT_INTR_O_ACPU_MASK);
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG59);

	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG61);
	value &= ~(INTR_ETH_HSS2_ACPU_MASK | INTR_ETHPMT_HSS2_ACPU_MASK);
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG61);
}

static void xr_dwmac_interrupt_mask(struct xr_dwmac *dwmac)
{
	u32 value;

	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG57);
	value |= XGMAC_SBD_PERCH_TX_INTR_O_ACPU_MASK | XGMAC_SBD_PERCH_RX_INTR_O_ACPU_MASK;
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG57);

	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG58);
	value |= XGMAC_SBD_PERCH_CH6_TX_INTR_O_ADSP_MASK | XGMAC_SBD_PERCH_CH7_TX_INTR_O_ADSP_MASK
			| XGMAC_SBD_PERCH_CH6_RX_INTR_O_ADSP_MASK | XGMAC_SBD_PERCH_CH7_RX_INTR_O_ADSP_MASK;
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG58);

	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG59);
	value |= XGMAC_SBD_INTR_O_ACPU_MASK | XPCS_SBD_INTR_O_ACPU_MASK | INTR_PPS_ACPU_MASK | PMT_INTR_O_ACPU_MASK;
	value |= DMA_SBD_PERCH_CH6_TX_INTR_O_ADSP_MASK | DMA_SBD_PERCH_CH7_TX_INTR_O_ADSP_MASK;
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG59);

	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_CFG61);
	value |= INTR_ETH_HSS2_ACPU_MASK | INTR_ETHPMT_HSS2_ACPU_MASK;
	value |= INTR_ETHDMA_TX_HSS2_ADSP_MASK | INTR_ETH_HSS2_ADSP_MASK;
	writel(value, dwmac->base.sctrl_base + ETH_SCTRL_CFG61);
}

static void xr_dwmac_update_error_status(struct xr_dwmac *dwmac, struct stmmac_extra_stats *xstats)
{
	struct stmmac_priv *mac_priv;

	if (dwmac->ndev)
		mac_priv = netdev_priv(dwmac->ndev);
	else
		return;

	mac_priv->xstats.rx_errors += xstats->rx_errors;
	mac_priv->xstats.tx_errors += xstats->tx_errors;
}

static void xr_dwmac_error_status_handler(struct xr_dwmac *dwmac)
{
	u64 value;
	u32 queue_count;
	u32 tx_cnt = dwmac->plat->tx_queues_to_use;
	u32 rx_cnt = dwmac->plat->rx_queues_to_use;
	struct stmmac_extra_stats xstats = { 0 };

	queue_count = (rx_cnt > tx_cnt) ? rx_cnt : tx_cnt;

	/* Check MAC Interrupt Status */
	value = readl(dwmac->base.mac_base + XGMAC_INT_STATUS);
#ifdef CONFIG_XRING_XGMAC_2G5_XGMII_MODE
	if ((value & XGMII_LINK_STATUS_MASK) == XGMII_LOCAL_LINK_FAULT)
		dev_err(dwmac->dev, "XGMII local link fault\n");

	if ((value & XGMII_LINK_STATUS_MASK) == XGMII_REMOTE_LINK_FAULT)
		dev_err(dwmac->dev, "XGMII remote link fault\n");
#endif
	if (CHK_BIT(value, XGMAC_RXESIE_STATUS_SHIFT)) {
		dev_err(dwmac->dev, "Receive Error Status Interrupt\n");
		xstats.rx_errors++;
	}

	if (CHK_BIT(value, XGMAC_TXESIE_STATUS_SHIFT)) {
		dev_err(dwmac->dev, "Transmit Error Status Interrupt\n");
		xstats.tx_errors++;
	}

	if (CHK_BIT(value, XGMIAC_FPEIE_STATUS_SHIFT))
		dev_err(dwmac->dev, "Frame preemption interrupt occured\n");

	/* Check RX/TX Error Status */
	value = readl(dwmac->base.mac_base + XGMAC_RX_TX_STATUS);
	if (value & XGMAC_PCE)
		dev_err(dwmac->dev, "Payload checksum error\n");

	if (value & XGMAC_IHE)
		dev_err(dwmac->dev, "IP header error\n");

	/* Check MTL Interrupt Status */
	value = readl(dwmac->base.mac_base + XGMAC_MTL_INT_STATUS);
	for (int channel = 0; channel < queue_count; channel++) {
		if (value & BIT(channel)) {
			u32 chan_status = readl(dwmac->base.mac_base + XGMAC_MTL_QINT_STATUS(channel));

			/* Check RX Over Flow */
			if (chan_status & XGMAC_RXOVFIS)
				dev_err(dwmac->dev, "RX channel %d overflow\n", channel);

			/* Check TX Over Flow */
			if (chan_status & XGMAC_TXUNFIS)
				dev_err(dwmac->dev, "TX channel %d underflow\n", channel);

			writel(~0x0U, dwmac->base.mac_base + XGMAC_MTL_QINT_STATUS(channel));
		}
	}

	xr_dwmac_update_error_status(dwmac, &xstats);
}

static void xr_dwmac_chained_eth_irq(struct irq_desc *desc)
{
	struct irq_chip *chip = irq_desc_get_chip(desc);
	struct xr_dwmac *dwmac = irq_desc_get_handler_data(desc);
	u64 value;

	chained_irq_enter(chip, desc);

	xr_dwmac_error_status_handler(dwmac);

	/* Read eth acpu intr status */
	value = readl(dwmac->base.sctrl_base + ETH_SCTRL_OBV61);

	if (CHK_BIT(value, ETH_INTR_PPS_SHIFT))
		update_ptp_timestamp(dwmac);

	// read XGMAC_INT_STATUS to clear LSI
	if (CHK_BIT(value, ETH_INTR_XGMAC_SHIFT))
		value = readl(dwmac->base.mac_base + XGMAC_INT_STATUS);

	generic_handle_irq(dwmac->virtual_irq);

	chained_irq_exit(chip, desc);
}

static void xr_dwmac_chain_irq_init(struct xr_dwmac *dwmac, struct stmmac_resources *stmmac_res)
{
	dwmac->virtual_irq = devm_irq_alloc_descs(dwmac->dev, -1, stmmac_res->irq, 1, NUMA_NO_NODE);

	if (dwmac->virtual_irq < 0) {
		dev_err(dwmac->dev, "Failed to allocate irqs\n");
		return;
	}

	// set virtual irq chip and handler
	irq_set_chip_and_handler(dwmac->virtual_irq, &mac_virtual_intc_irq_chip, handle_level_irq);

	if (stmmac_res->irq > 0)
		irq_set_chained_handler_and_data(stmmac_res->irq, xr_dwmac_chained_eth_irq, dwmac);

	// set mac irq to virtual irq
	stmmac_res->irq = dwmac->virtual_irq;

	if (irq_set_affinity(dwmac->virtual_irq, cpumask_of(0x300)))
		dev_err(dwmac->dev, "Failed to set irq affinity\n");
}

static void dwmac_adsp_exception_post_handler(void *priv)
{
	struct xr_dwmac *dwmac = (struct xr_dwmac *)priv;
	struct eth_adsp_msg *msg;
	int ret;

	if (!dwmac) {
		pr_err("priv is null\n");
		return;
	}

	dev_info(dwmac->dev, "adsp exception, reset dsp mac driver\n");

	msg = dwmac->adsp_msg;
	msg->link_status = STMMAC_LINK_DOWN;
	ret = xr_adsp_msg_send(dwmac);
	if (ret)
		dev_err(dwmac->dev, "failed to set adsp mac link down\n");

	msg->link_status = STMMAC_LINK_UP;
	ret = xr_adsp_msg_send(dwmac);
	if (ret)
		dev_err(dwmac->dev, "failed to set adsp mac link up\n");
}

static void xr_eth_register_adsp_ssr_func(struct xr_dwmac *dwmac)
{
	struct recovery_ops *ops = NULL;

	ops = &dwmac->adsp_recovery_ops;
	ops->pre_recovery = NULL;
	ops->post_recovery = dwmac_adsp_exception_post_handler;
	dwmac->adsp_recovery_action = xr_adsp_ssr_register(ops, dwmac);
	if (dwmac->adsp_recovery_action == NULL)
		dev_err(dwmac->dev, "failed to register adsp ssr action\n");
}

static void xr_eth_unregister_adsp_ssr_func(struct xr_dwmac *dwmac)
{
	if (dwmac->adsp_recovery_action != NULL) {
		xr_adsp_ssr_unregister(dwmac->adsp_recovery_action);
		dwmac->adsp_recovery_action = NULL;
	}
}

static int xr_dwmac_probe(struct platform_device *pdev)
{
	struct net_device *ndev;
	struct plat_stmmacenet_data *plat_dat;
	struct stmmac_resources stmmac_res = {};
	struct xr_dwmac *dwmac;
	const struct xr_ops *data;
	int ret;

	plat_dat = xr_stmmac_probe_config_dt(pdev, stmmac_res.mac);
	if (IS_ERR(plat_dat))
		return PTR_ERR(plat_dat);

	dwmac = devm_kzalloc(&pdev->dev, sizeof(*dwmac), GFP_KERNEL);
	if (!dwmac) {
		ret = -ENOMEM;
		goto err_remove_config_dt;
	}

	dwmac->adsp_msg = devm_kzalloc(&pdev->dev, sizeof(struct eth_adsp_msg), GFP_KERNEL);
	if (!dwmac->adsp_msg) {
		ret = -ENOMEM;
		goto err_remove_config_dt;
	}

	data = of_device_get_match_data(&pdev->dev);

	if (!data) {
		dev_err(&pdev->dev, "no of match data provided\n");
		ret = -EINVAL;
		goto err_remove_config_dt;
	}

	ret = xr_dwmac_get_platform_resources(pdev, dwmac, &stmmac_res);
	if (ret)
		goto err_remove_config_dt;

	plat_dat->fix_mac_speed = xr_dwmac_fix_speed;
	plat_dat->ptp_clk_freq_config = xr_xgmac_spec_config;
	plat_dat->select_pcs = xr_dwmac_select_pcs;
	plat_dat->bsp_priv = dwmac;

	dwmac->ops = data;
	dwmac->dev = &pdev->dev;
	dwmac->pdev = pdev;
	dwmac->plat = plat_dat;

	ret = xr_dwmac_parse_data(plat_dat);
	if (ret) {
		dev_err(&pdev->dev, "Unable to parse OF data\n");
		goto err_remove_config_dt;
	}

	ret = xr_dwmac_init(dwmac);
	if (ret)
		goto dwmac_init_failed;

	ret = xr_eth_ipc_init(&pdev->dev);
	if (ret) {
		dev_err(&pdev->dev, "Failed to init eth ipc\n");
		goto dwmac_init_failed;
	}

	xr_eth_register_adsp_ssr_func(dwmac);

	xr_dwmac_chain_irq_init(dwmac, &stmmac_res);

	ret = stmmac_dvr_probe(&pdev->dev, plat_dat, &stmmac_res);
	if (ret)
		goto dvr_probe_failed;

	ndev = dev_get_drvdata(&pdev->dev);
	dwmac->ndev = ndev;

	if (ndev) {
		ret = device_create_file(&ndev->dev, &dev_attr_adsp_cfg);
		if (ret) {
			dev_err(&ndev->dev, "Failed to create adsp_cfg file\n");
			goto create_file_failed;
		}

		xr_drv_init_config(ndev);
	} else {
		dev_err(&pdev->dev, "Failed to create adsp_cfg file\n");
		goto create_file_failed;
	}

	dev_info(&pdev->dev, "%s: XR DWMAC driver load success!\n", __func__);
	return 0;

create_file_failed:
	stmmac_dvr_remove(&pdev->dev);
dvr_probe_failed:
	xr_eth_unregister_adsp_ssr_func(dwmac);
	xr_eth_ipc_exit();
dwmac_init_failed:
	xr_dwmac_deinit(dwmac, NULL, false);
err_remove_config_dt:
	xr_stmmac_remove_config_dt(pdev, plat_dat);

	return ret;
}

static void xr_dwmac_remove(struct platform_device *pdev)
{
	struct net_device *ndev = platform_get_drvdata(pdev);
	struct stmmac_priv *priv = netdev_priv(ndev);
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;

	xr_dwmac_interrupt_mask(dwmac);
#ifdef CONFIG_DEBUG_FS
	xr_remove_debug_fs(priv);
#endif

	device_remove_file(&ndev->dev, &dev_attr_adsp_cfg);

	stmmac_dvr_remove(&pdev->dev);
	xr_eth_unregister_adsp_ssr_func(dwmac);
	xr_eth_ipc_exit();
	xr_dwmac_deinit(dwmac, priv, false);
}

#if IS_ENABLED(CONFIG_PM_SLEEP)
static int xr_dwmac_suspend(struct device *dev)
{
	struct net_device *ndev = dev_get_drvdata(dev);
	struct stmmac_priv *priv = netdev_priv(ndev);
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;
	int ret;

	xr_dwmac_interrupt_mask(dwmac);

	ret = stmmac_suspend(dev);
	if (ret) {
		dev_err(dev, "stmmac_suspend failed\n");
		xr_dwmac_interrupt_unmask(dwmac);
		return ret;
	}

	if (dwmac->ops->suspend)
		ret = dwmac->ops->suspend(dwmac, priv);

	return ret;
}

static int xr_dwmac_resume(struct device *dev)
{
	struct net_device *ndev = dev_get_drvdata(dev);
	struct stmmac_priv *priv = netdev_priv(ndev);
	struct xr_dwmac *dwmac = priv->plat->bsp_priv;
	int ret = 0;

	if (dwmac->ops->resume)
		ret = dwmac->ops->resume(dwmac, priv);

	if (!ret)
		ret = stmmac_resume(dev);
	else
		dev_err(dev, "xpcs resume failed\n");

	xr_dwmac_interrupt_unmask(dwmac);

	return ret;
}
#endif

static SIMPLE_DEV_PM_OPS(xr_dwmac_pm_ops, xr_dwmac_suspend, xr_dwmac_resume);

static const struct of_device_id xr_dwmac_match[] = {
	{ .compatible = "xiaomi,xr-dwmac", .data = &dwmac_dwmac_data },
	{ }
};

MODULE_DEVICE_TABLE(of, xr_dwmac_match);

static struct platform_driver xr_dwmac_driver = {
	.probe = xr_dwmac_probe,
#if (KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE)
	.remove_new = xr_dwmac_remove,
#else
	.remove = xr_dwmac_remove,
#endif
	.driver = {
		.name = "xr-dwmac",
		.pm = &xr_dwmac_pm_ops,
		.of_match_table = xr_dwmac_match,
	},
};
module_platform_driver(xr_dwmac_driver);

MODULE_SOFTDEP("pre: xring_audio_asoc");
MODULE_AUTHOR("Xandy Xiong <xiongliang@xiaomi.com>");
MODULE_DESCRIPTION("X-Ring DWMAC specific glue layer");
MODULE_LICENSE("GPL v2");
