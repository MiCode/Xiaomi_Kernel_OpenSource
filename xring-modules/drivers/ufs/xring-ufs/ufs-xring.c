// SPDX-License-Identifier: GPL-2.0-only
/*
 * UFS Host driver for Xring-UFS
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 */
#include <linux/time.h>
#include <linux/delay.h>
#include <linux/of.h>
#include <linux/of_reserved_mem.h>
#include <linux/platform_device.h>
#include <linux/gpio/consumer.h>
#include <linux/bits.h>
#include <linux/pm_runtime.h>
#include <linux/cpuhotplug.h>
#include <linux/tracepoint.h>
#include <peri_crg.h>
#include <hss1_crg.h>
#include <ufs_sys_ctrl.h>
#include <DWC_ufshc_header.h>
#include <lms_crg.h>
#include <lpis_actrl.h>
#include <sys_ctrl.h>
#include <trace/hooks/ufshcd.h>
#include <ufs/ufshcd.h>
#include "drivers/ufs/host/ufshcd-pltfrm.h"
#include <ufs/unipro.h>
#include <ufs/ufshci.h>
#include <ufs/ufs_quirks.h>
#include "drivers/ufs/core/ufshcd-priv.h"
#include "drivers/ufs/core/ufshcd-crypto.h"
#include "ufs-xring.h"
#include "ufs-xring-platform.h"
#include "ufs-xring-mphy.h"
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 6, 0))
#include "ufs-xring-mcq.h"
#endif
#include "ufs-xring-rpmb.h"
#include "ufs-xring-crypto.h"
#include "ufs-xring-debug.h"
#include "ufs-xring-sysfs.h"

static struct ufs_xring_host *s_ufs_xring_host = NULL;

#define ufs_xring_hex_dump(prefix_str, buf, len) do {                  \
	size_t __len = (len);                                            \
	print_hex_dump(KERN_ERR, prefix_str,                             \
		       __len > 4 ? DUMP_PREFIX_OFFSET : DUMP_PREFIX_NONE,\
		       16, 4, buf, __len, false);                        \
} while (0)


#define NONE_CPU_ID 0xFFFF
static void ufs_xring_irq_set_affinity(struct ufs_hba *hba,  unsigned int cpuid);
static int ufs_xring_cpu_online(unsigned int cpu);

/* UFS access alone regs */
unsigned int xr_ufs_readl(void __iomem *base, unsigned int offset)
{
	return readl(base + offset);
}

void xr_ufs_writel(void __iomem *base, unsigned int value, unsigned int offset)
{
	writel(value, base + offset);
}

void xr_ufs_rmwl(void __iomem *base, u32 mask, u32 val, u32 offset)
{
	u32 tmp;

	tmp = xr_ufs_readl(base, offset);
	tmp &= ~mask;
	tmp |= (val & mask);
	xr_ufs_writel(base, tmp, offset);
}

/**
 * xr_ufs_wait_for_reg_timeout - wait for ufs internal register value to change
 * @base: ufs internal mmio
 * @offset: mmio register offset
 * @mask: mask to apply to the read register value
 * @val: value to wait for
 * @interval_us: polling interval in microseconds
 * @timeout_ms: timeout in milliseconds
 *
 * Return:
 * -ETIMEDOUT on error, zero on success.
 */
int xr_ufs_wait_for_reg_timeout(void __iomem *base, unsigned int offset, u32 mask, u32 val,
				unsigned long interval_us, unsigned long timeout_ms)
{
	int ret = 0;
	unsigned long timeout = jiffies + msecs_to_jiffies(timeout_ms);

	/* ignore bits that we don't intend to wait on */
	val = val & mask;

	while ((xr_ufs_readl(base, offset) & mask) != val) {
		usleep_range(interval_us, interval_us + 50);
		if (time_after(jiffies, timeout)) {
			if ((xr_ufs_readl(base, offset) & mask) != val)
				ret = -ETIMEDOUT;
			break;
		}
	}

	return ret;
}

/* UFS and other subsys share regs */
unsigned int xr_ufs_syscon_readl(struct regmap *base, unsigned int offset)
{
	u32 val;
	int ret;

	ret = regmap_read(base, offset, &val);
	if (ret < 0)
		pr_err_once("%s failed to syscon read address:0x%x\n", __func__, offset);

	return val;
}

void xr_ufs_syscon_writel(struct regmap *base, u32 val, unsigned int offset)
{
	int ret;

	ret = regmap_write(base, offset, val);
	if (ret < 0)
		pr_err_once("%s failed to syscon write address:0x%x\n", __func__, offset);
}

/**
 * xr_ufs_syscon_wait_for_reg_timeout - wait for ufs external register value to change
 * @base: ufs externel reg mmio
 * @offset: mmio register offset
 * @mask: mask to apply to the read register value
 * @val: value to wait for
 * @interval_us: polling interval in microseconds
 * @timeout_ms: timeout in milliseconds
 *
 * Return:
 * -ETIMEDOUT on error, zero on success.
 */
int xr_ufs_syscon_wait_for_reg_timeout(struct regmap *base, unsigned int offset, u32 mask,
				u32 val, unsigned long interval_us,
				unsigned long timeout_ms)
{
	int err = 0;
	unsigned long timeout = jiffies + msecs_to_jiffies(timeout_ms);

	/* ignore bits that we don't intend to wait on */
	val = val & mask;

	while ((xr_ufs_syscon_readl(base, offset) & mask) != val) {
		usleep_range(interval_us, interval_us + 50);
		if (time_after(jiffies, timeout)) {
			if ((xr_ufs_syscon_readl(base, offset) & mask) != val)
				err = -ETIMEDOUT;
			break;
		}
	}

	return err;
}

int ufs_sysctrl_dump_regs(struct ufs_hba *hba, size_t offset, size_t len,
		     const char *prefix)
{
	u32 *regs;
	size_t pos;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	if (offset % 4 != 0 || len % 4 != 0) /* keep readl happy */
		return -EINVAL;

	regs = kzalloc(len, GFP_ATOMIC);
	if (!regs)
		return -ENOMEM;

	for (pos = 0; pos < len; pos += 4)
		regs[pos / 4] = xr_ufs_readl(host->ufs_sctrl_mmio, offset + pos);

	ufs_xring_hex_dump(prefix, regs, len);
	kfree(regs);

	return 0;
}

static bool ufs_xring_crypto_enable(struct ufs_hba *hba)
{
	if (!(hba->caps & UFSHCD_CAP_CRYPTO))
		return false;

	/* Reset might clear all keys, so reprogram all the keys. */
	blk_crypto_reprogram_all_keys(&hba->crypto_profile);

	if (hba->android_quirks & UFSHCD_QUIRK_BROKEN_CRYPTO_ENABLE)
		return false;

	return true;
}

static int ufs_xring_hce_enable_notify(struct ufs_hba *hba,
					enum ufs_notify_change_status status)
{
	int ret = 0;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	switch (status) {
	case PRE_CHANGE:
		if (host->is_fpga) {
			/* excute m-phy pro calibration */
			ret = ufs_xring_setup_mphy_pro_calibration(hba);
			if (ret)
				dev_err(hba->dev, "setup mphy pro calibration failed (%d)\n", ret);

			/* excute m-phy power up seq */
			ret = ufs_xring_setup_mphy_pwr_up_seq(hba);
			if (ret)
				dev_err(hba->dev, "setup mphy pwrup seq failed (%d)\n", ret);

			/* Clear IS and UEC err status. ROC */
			ufshcd_writel(hba, 0xFFFFFFFF, REG_INTERRUPT_STATUS);
			ufshcd_readl(hba, REG_UIC_ERROR_CODE_PHY_ADAPTER_LAYER);
			ufshcd_readl(hba, REG_UIC_ERROR_CODE_DATA_LINK_LAYER);
			ufshcd_readl(hba, REG_UIC_ERROR_CODE_NETWORK_LAYER);
			ufshcd_readl(hba, REG_UIC_ERROR_CODE_TRANSPORT_LAYER);
			ufshcd_readl(hba, REG_UIC_ERROR_CODE_DME);
		} else {
			/* xring power up */
			ret = ufs_xring_subsys_reset(hba);
			if (ret) {
				dev_err(hba->dev, "%s ufs subsystem reset fail:%d\n", __func__, ret);
				return ret;
			}
			ret = ufs_xring_program_div_clk(hba);
			if (ret) {
				dev_err(hba->dev, "%s: div clk fail\n", __func__);
				return ret;
			}
			ufs_xring_mphy_clk_cfg(hba);
			ufs_xring_mphy_fw_init(hba);
			ret = ufs_host_controller_init(hba);
			if (ret) {
				dev_err(hba->dev, "%s : %d, ufs_host_controller_init fail, ret is = %d.\n",
					__func__, __LINE__, ret);
				return ret;
			}
		}
		break;

	case POST_CHANGE:
		if (host->is_fpga)
			break;

		/* disable AH8 Lower power gating */
		ufshcd_rmwl(hba, GENMASK(17, 16), 0x0, BUSTHRTL);

		/* setting axi */
		if (IS_ENABLED(CONFIG_XRING_UFS_O1))
			ufshcd_rmwl(hba, GENMASK(15, 13), 0x3 << 13, BUSTHRTL);

		if (IS_ENABLED(CONFIG_XRING_UFS_CRYPTO)) {
			if (!ufs_xring_crypto_enable(hba)) {
				ret = -EOPNOTSUPP;
				dev_err(hba->dev, "%s ufs hw key reprogram fail %d\n", __func__, ret);
				return ret;
			}
		}
		ret = ufs_xring_init_mphy(hba);
		if (ret)
			return ret;

		/* enable mphy ULP */
		ufshcd_dme_set(hba, UIC_ARG_MIB(VS_MPHYCBULPH8), 0x01);

		/* tx_cfgupdt_0/1 */
		ufshcd_dme_set(hba, UIC_ARG_MIB(VS_MPHYCFGUPDT), 0x01);
		break;
	default:
		dev_err(hba->dev, "%s: invalid status %d\n", __func__, status);
		ret = -EINVAL;
		break;
	}
	return ret;
}

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
static int ufs_xring_negotiate_pwr_mode(struct ufs_hba *hba,
				      const struct ufs_pa_layer_attr *dev_max_params,
				      struct ufs_pa_layer_attr *dev_req_params)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct ufs_host_params ufs_xring_cap;
	int ret = 0;

	ufshcd_writel(hba, (ufshcd_readl(hba, REG_INTERRUPT_STATUS)), REG_INTERRUPT_STATUS);

	ufs_xring_init_pwr_dev_param(host, &ufs_xring_cap);

	ret = ufshcd_negotiate_pwr_params(&ufs_xring_cap,
		dev_max_params,
		dev_req_params);
	if (ret) {
		dev_info(hba->dev, "%s: failed to determine capabilities\n", __func__);
		return ret;
	}

	ufshcd_dme_configure_adapt(hba,
		dev_req_params->gear_tx,
		PA_INITIAL_ADAPT);

	return 0;
}
#endif

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
static int ufs_xring_pwr_change_notify(struct ufs_hba *hba,
				enum ufs_notify_change_status status,
				struct ufs_pa_layer_attr *dev_max_params,
				struct ufs_pa_layer_attr *dev_req_params)
{
#else
static int ufs_xring_pwr_change_notify(struct ufs_hba *hba,
				enum ufs_notify_change_status status,
				struct ufs_pa_layer_attr *dev_req_params)
{
#endif
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	struct ufs_host_params ufs_xring_cap;
#endif
	int ret = 0;

	if (!dev_req_params) {
		dev_err(hba->dev, "%s: incoming dev_req_params is NULL\n", __func__);
		ret = -EINVAL;
		return ret;
	}

	switch (status) {
	case PRE_CHANGE:
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
		ufshcd_writel(hba, (ufshcd_readl(hba, REG_INTERRUPT_STATUS)), REG_INTERRUPT_STATUS);

		ufs_xring_init_pwr_dev_param(host, &ufs_xring_cap);

		ret = ufshcd_negotiate_pwr_params(&ufs_xring_cap,
			dev_max_params,
			dev_req_params);
		if (ret) {
			dev_info(hba->dev, "%s: failed to determine capabilities\n", __func__);
			break;
		}

		ufshcd_dme_configure_adapt(hba,
			dev_req_params->gear_tx,
			PA_INITIAL_ADAPT);
#endif
		ufs_pwr_change_ops_pre(hba);

		break;
	case POST_CHANGE:
		ufs_pwr_change_ops_post(hba);

		/* cache the power mode parameters to use internally */
		memcpy(&host->dev_req_params,
			dev_req_params, sizeof(*dev_req_params));

		break;
	default:
		ret = -EINVAL;
		break;
	}

	return ret;
}

static void ufs_xring_fixup_dev_quirks(struct ufs_hba *hba)
{
	return;
}

static int ufs_xring_apply_dev_quirks(struct ufs_hba *hba)
{
	unsigned long flags;

	spin_lock_irqsave(hba->host->host_lock, flags);
	/* Set the default auto-hiberate idle timer value to 5ms */
	hba->ahit = FIELD_PREP(UFSHCI_AHIBERN8_TIMER_MASK, 5) |
		FIELD_PREP(UFSHCI_AHIBERN8_SCALE_MASK, 3);
	spin_unlock_irqrestore(hba->host->host_lock, flags);

	return 0;
}

/**
 * ufs_xring_advertise_quirks - advertise the known XRING UFS controller quirks
 * @hba: host controller instance
 *
 * XRING UFS host controller might have some non standard behaviours (quirks)
 * than what is specified by UFSHCI specification. Advertise all such
 * quirks to standard UFS host controller driver so standard takes them into
 * account.
 */
static void ufs_xring_advertise_quirks(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	/* Legacy UniPro mode still need following quirks */
	hba->quirks |= UFSHCD_QUIRK_DELAY_BEFORE_DME_CMDS;

	if (host->is_emu)
		hba->quirks &= ~UFSHCD_QUIRK_DELAY_BEFORE_DME_CMDS;

	/* For external PHY in FPGA/EMU, Do not use the AH8 function for now */
	if (host->is_fpga || host->is_emu)
		hba->quirks |= UFSHCD_QUIRK_BROKEN_AUTO_HIBERN8;

	if (IS_ENABLED(CONFIG_XRING_UFS_CRYPTO))
		hba->quirks |= UFSHCD_QUIRK_CUSTOM_CRYPTO_PROFILE;

	dev_dbg(hba->dev, "%s,%d: hba->quirks = 0x%x\n", __func__, __LINE__, hba->quirks);
}

/**
 * ufs_xring_set_caps() - set UFS host cap.
 * @hba: per-adapter instance
 *
 */
static void ufs_xring_set_caps(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	if (host->is_fpga | host->is_emu) {
		hba->caps |= UFSHCD_CAP_AUTO_BKOPS_SUSPEND;
	} else {
		hba->caps |= UFSHCD_CAP_AUTO_BKOPS_SUSPEND;

		/* Enable WriteBooster */
		hba->caps |= UFSHCD_CAP_WB_EN;

		/* Enable temperature notify */
		hba->caps |= UFSHCD_CAP_TEMP_NOTIF;

		/* enable ufs crypt */
		if (IS_ENABLED(CONFIG_XRING_UFS_CRYPTO))
			hba->caps |= UFSHCD_CAP_CRYPTO;
	}
	ufs_xring_set_platform_caps(hba);
}

static void set_ufs_device_ref_clk(struct ufs_hba *hba, u32 clk)
{
	switch (clk) {
	case REF_CLK_FREQ_19_2_MHZ:
	case REF_CLK_FREQ_26_MHZ:
	case REF_CLK_FREQ_38_4_MHZ:
	case REF_CLK_FREQ_52_MHZ:
		hba->dev_ref_clk_freq = clk;
		break;
	default:
		dev_err(hba->dev, "unsupport ufs device ref clk\n");
		break;
	}

	return;
}

static int ufs_get_reserved_memory(struct ufs_hba *hba)
{
	struct device_node *node;
	phys_addr_t mem_phys;
	size_t mem_size;
	struct reserved_mem *rsv_mem = NULL;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	node = of_parse_phandle(hba->dev->of_node, "memory-region", 0);
	if (!node) {
		dev_err(hba->dev, "no memory-region specified\n");
		return -EINVAL;
	}

	rsv_mem = of_reserved_mem_lookup(node);
	if (!rsv_mem) {
		pr_err("Xring heap: %s is not find in reserved memory list\n", node->name);
		return -ENOMEM;
	}

	mem_phys = rsv_mem->base;
	mem_size = rsv_mem->size;

	/* ufs reserved memory IO remap */
	host->resv_mm = (struct ufs_reserved_memory *)memremap(mem_phys, mem_size, MEMREMAP_WB);

	if (IS_ERR_OR_NULL(host->resv_mm)) {
		dev_err(hba->dev, "[UFS] %s host reserved mm ioremap fail\n", __func__);
		return PTR_ERR(host->resv_mm);
	}

	return 0;
}

/**
 * ufs_xring_init - bind phy with controller
 * @hba: host controller instance
 *
 * Binds PHY with controller and powers up PHY enabling clocks
 * and regulators.
 *
 * Returns -EPROBE_DEFER if binding fails, returns negative error
 * on phy power up failure and returns zero on success.
 */
static int ufs_xring_init(struct ufs_hba *hba)
{
	int ret;
	struct resource *res;
	struct ufs_xring_host *host;
	struct device *dev = hba->dev;
	struct platform_device *pdev = to_platform_device(dev);
	struct device_node *np = dev->of_node;
	struct ufs_xring_clk *clk;
	u32 dev_ref_clk;

	host = devm_kzalloc(dev, sizeof(*host), GFP_KERNEL);
	if (IS_ERR(host)) {
		dev_err(dev, "%s: no memory for xring ufs host\n", __func__);
		return PTR_ERR(host);
	}

	clk = devm_kzalloc(dev, sizeof(*clk), GFP_KERNEL);
	if (IS_ERR(clk)) {
		dev_err(dev, "%s: no memory for xring ufs clk\n", __func__);
		return PTR_ERR(clk);
	}
	host->clk = clk;

	/* Make a two way bind between the xring host and the hba */
	host->hba = hba;
	s_ufs_xring_host = host;
	ufshcd_set_variant(hba, host);

	/* esi irq status init */
	host->esi_is_requested = false;

	/* Setup the UFS_SCTRL ioremap*/
	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "ufs_sctrl_mem");
	if (IS_ERR(res)) {
		ret = PTR_ERR(res);
		dev_warn(dev, "UFS_SCTRL registers not found\n");
		goto out_variant_clear;
	}

	host->ufs_sctrl_mmio = devm_ioremap_resource(dev, res);
	if (IS_ERR(host->ufs_sctrl_mmio)) {
		ret = PTR_ERR(host->ufs_sctrl_mmio);
		dev_err(dev, "Failed to map UFS_SCTRL registers; ret=%d\n", ret);
		goto out_variant_clear;
	}

	/* Setup the HSS1_CRG ioremap*/
	host->hss1_regmap = syscon_regmap_lookup_by_phandle(dev->of_node,
				"hss1-crg-syscon");
	if (IS_ERR(host->hss1_regmap)) {
		dev_err(dev, "unable to find hsscrg syscon registers\n");
		ret = PTR_ERR(host->hss1_regmap);
		goto out_variant_clear;
	}

	/* Setup the PERI_CRG ioremap*/
	host->peri_crg_regmap = syscon_regmap_lookup_by_phandle(dev->of_node,
				"peri-crg-syscon");
	if (IS_ERR(host->peri_crg_regmap)) {
		dev_err(dev, "unable to find peri crg syscon registers\n");
		ret = PTR_ERR(host->peri_crg_regmap);
		goto out_variant_clear;
	}

	/* Setup ufs device ref_clk */
	ret = of_property_read_u32(dev->of_node, "ufs-dev-ref-clk", &dev_ref_clk);
	if (ret) {
		dev_err(dev, "get ufs ref clk fail\n");
		goto out_variant_clear;
	}
	set_ufs_device_ref_clk(hba, dev_ref_clk);

	host->is_mphy_fw_sram_init = of_property_read_bool(np, "xring,ufs-mphy-fw-sram-init");

	host->is_fpga = of_property_read_bool(np, "is_fpga");
	host->is_emu = of_property_read_bool(np, "is_emu");

	/* Setup the lms_crg ioremap*/
	host->lms_crg_regmap = syscon_regmap_lookup_by_phandle(dev->of_node,
				"lms-crg-syscon");
	if (IS_ERR(host->lms_crg_regmap)) {
		dev_err(dev, "unable to find lms_crg syscon registers\n");
		ret = PTR_ERR(host->lms_crg_regmap);
		return ret;
	}

	/* Setup the lpis_actrl ioremap*/
	host->lpis_actrl_regmap = syscon_regmap_lookup_by_phandle(dev->of_node,
				"lpis-actrl-syscon");
	if (IS_ERR(host->lpis_actrl_regmap)) {
		dev_err(dev, "unable to find lpis_actrl syscon registers\n");
		ret = PTR_ERR(host->lpis_actrl_regmap);
		return ret;
	}

	/* setup the lms sys_ctrl ioremap */
	host->sys_ctrl_regmap = syscon_regmap_lookup_by_phandle(dev->of_node,
				"lms-sysctrl-syscon");
	if (IS_ERR(host->sys_ctrl_regmap)) {
		dev_err(dev, "unable to find host->sys_ctrl_regmap syscon registers\n");
		ret = PTR_ERR(host->sys_ctrl_regmap);
		return ret;
	}

	/* get platform dts configurations*/
	ufs_dts_config_parse_platform(hba);

	if (host->is_fpga) {
		ret = ufs_xring_platform_ioremap(hba);
		if (ret)
			goto out_variant_clear;
	}

	ret = ufs_get_reserved_memory(hba);
	if (ret) {
		dev_err(hba->dev, "%s host get reserved mm fail not write calibration\n", __func__);
		return ret;
	}

	ret = xring_ufs_platform_parse_clk(hba);
	if (ret)
		goto out_variant_clear;

	/* match kernel clk framework hardware status */
	ret = ufs_xring_open_hss1_clk(hba);
	if (ret) {
		dev_err(hba->dev, "%s match clk hw status fail:%d\n", __func__, ret);
		return ret;
	}

	/*
	 * ufs subsystem reset
	 */
	ret = ufs_xring_subsys_reset(hba);
	if (ret) {
		dev_err(hba->dev, "ufs subsystem reset fail:%d\n", ret);
		goto out_variant_clear;
	}

	ret = ufs_xring_program_div_clk(hba);
	if (ret) {
		dev_err(dev, "%s: div clk fail\n", __func__);
		goto out_variant_clear;
	}

	if (host->is_fpga)
		/* Register TAG version-dependent subfunctions */
		ufs_xring_ufs_subsystem_clk_cfg_platform(hba);
	else
		ufs_xring_mphy_clk_cfg(hba);

	ufs_xring_mphy_fw_init(hba);
	ret = ufs_host_controller_init(hba);
	if (ret) {
		dev_err(hba->dev, "%s : %d, ufs_host_controller_init fail, ret is = %d.\n",
			__func__, __LINE__, ret);
		goto out_variant_clear;
	}

	ufs_xring_set_caps(hba);
	ufs_xring_advertise_quirks(hba);

	/* init crypto capbilities for wrapped key */
	ret = ufshcd_xring_hba_init_crypto_capabilities(hba);
	if (ret) {
		dev_err(hba->dev, "Ufs init crypto capblities fail,err=%d\n", ret);
		goto out_variant_clear;
	}

	host->mphy_pro_calibration_status = MPHY_PRO_UNCALIBRATION;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 6, 0))
	ufs_xring_mcq_alloc_priv(hba);
	ufs_xring_mcq_get_dts_info(hba);
	ufs_xring_mcq_install_tracepoints(hba);
#endif
	ufs_xring_init_sysfs(hba);

	if (ufs_xring_dbg_register(hba))
		dev_warn(hba->dev, "ufs register tracepoint func fail\n");

	dev_info(hba->dev,
		"fpga:%s emu:%s dev_ref_clk=0x%x\n",
		host->is_fpga ? "yes" : "no", host->is_emu ? "yes" : "no",
		hba->dev_ref_clk_freq);

out_variant_clear:
	if (ret) {
		ufshcd_set_variant(hba, NULL);
		s_ufs_xring_host = NULL;
	}

	return ret;
}

static void __iomem *mcq_opr_base(struct ufs_hba *hba,
					 enum ufshcd_mcq_opr n, int i)
{
	struct ufshcd_mcq_opr_info_t *opr = &hba->mcq_opr[n];

	return opr->base + opr->stride * i;
}

static int ufs_xring_mcq_dump_regs(struct ufs_hba *hba, size_t offset, size_t len,
		     const char *prefix)
{
	u32 *regs;
	size_t pos;

	if (offset % 4 != 0 || len % 4 != 0) /* keep readl happy */
		return -EINVAL;
	regs = kzalloc(len, GFP_ATOMIC);
	if (!regs)
		return -ENOMEM;
	for (pos = 0; pos < len; pos += 4) {
		if (offset == 0 &&
		    pos >= REG_UIC_ERROR_CODE_PHY_ADAPTER_LAYER &&
		    pos <= REG_UIC_ERROR_CODE_DME)
			continue;
		regs[pos / 4] = ufsmcq_readl(hba, offset + pos);
	}
	ufs_xring_hex_dump(prefix, regs, len);
	kfree(regs);
	return 0;
}

void ufs_xring_mcq_dump_register(struct ufs_hba *hba)
{
	u32 i;
	u32 offset;
	/* dump mcq sq/cq registers */
	for (i = 0; i < hba->nr_hw_queues; i++) {
		offset = MCQ_QCFG_SIZE * i;
		dev_err(hba->dev, "Dump mcq related register, queue id: %d, offset: 0x%x\n",
						i, offset);
		ufs_xring_mcq_dump_regs(hba, offset, MCQ_QCFG_SIZE, "mcq_related_regs: ");
	}
	/* dump mcq operation&runtime registers */
	for (i = 0; i < hba->nr_hw_queues; i++) {
		dev_err(hba->dev, "Dump mcq opr register, queue id: %d\n", i);
		ufs_xring_hex_dump("OPR_SQD: ", mcq_opr_base(hba, OPR_SQD, i), 0x14);
		ufs_xring_hex_dump("OPR_SQIS: ", mcq_opr_base(hba, OPR_SQIS, i), 0x14);
		ufs_xring_hex_dump("OPR_CQD: ", mcq_opr_base(hba, OPR_CQD, i), 0x14);
		ufs_xring_hex_dump("OPR_CQIS: ", mcq_opr_base(hba, OPR_CQIS, i), 0x14);
	}
}

static void ufs_xring_hibern8_notify(struct ufs_hba *hba, enum uic_cmd_dme uic_cmd,
					enum ufs_notify_change_status status)
{
	if (status == PRE_CHANGE) {
		if (uic_cmd == UIC_CMD_DME_HIBER_ENTER) {
			if (!ufshcd_is_auto_hibern8_supported(hba))
				return;
			/* close AH8 */
			ufshcd_rmwl(hba, UFSHCI_AHIBERN8_TIMER_MASK, 0x0,
						REG_AUTO_HIBERNATE_IDLE_TIMER);
		}
	}
}

static int ufs_xring_get_hba_mac(struct ufs_hba *hba)
{
	struct device_node *np = hba->dev->of_node;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct ufs_host_params dev_param;

	ufs_xring_init_pwr_dev_param(host, &dev_param);

	if (of_property_read_u32(np, "xring,ufs-mcq-q-depth",
		&host->mcq_queue_depth))
		host->mcq_queue_depth = 32;

	/* Micron UFS device limit: only HS_G5 support QD64, otherwise QD is 32 */
	if ((hba->dev_info.wmanufacturerid == UFS_VENDOR_MICRON) &&
		((dev_param.hs_rx_gear < UFS_HS_G5) ||
		(dev_param.hs_tx_gear < UFS_HS_G5)))
		host->mcq_queue_depth = 32;

	return host->mcq_queue_depth;
}

static int ufs_xring_op_runtime_config(struct ufs_hba *hba)
{
	struct ufshcd_mcq_opr_info_t *opr;
	int i;
	u32 doorbell_offsets[OPR_MAX];

	/*
	 * Configure doorbell address offsets in MCQ configuration registers.
	 * These values are offsets relative to mmio_base (UFS_HCI_BASE).
	 *
	 * Memory Layout:
	 * - mmio_base = UFS_HCI_BASE
	 * - mcq_base  = MCQ_CONFIG_BASE = mmio_base + (UFS_XRING_MCQCAP_QCFGPTR * 0x200)
	 * - Doorbell registers are at: mmio_base + (UFS_XRING_MCQCAP_QCFGPTR * 0x200) +
	 * -				UFS_XRING_MCQ_SQD_OFFSET
	 * - Which is also: mcq_base +  UFS_XRING_MCQ_SQD_OFFSET
	 */

	doorbell_offsets[OPR_SQD] = UFS_XRING_SQD_ADDR_OFFSET;
	doorbell_offsets[OPR_SQIS] = UFS_XRING_SQIS_ADDR_OFFSET;
	doorbell_offsets[OPR_CQD] = UFS_XRING_CQD_ADDR_OFFSET;
	doorbell_offsets[OPR_CQIS] = UFS_XRING_CQIS_ADDR_OFFSET;

	/*
	 * Configure MCQ operation registers.
	 *
	 * The doorbell registers are physically located within the MCQ region:
	 * - doorbell_physical_addr = mmio_base + doorbell_offset
	 * - doorbell_physical_addr = mcq_base + (doorbell_offset - MCQ_CONFIG_OFFSET)
	 */
	for (i = 0; i < OPR_MAX; i++) {
		opr = &hba->mcq_opr[i];
		opr->offset = doorbell_offsets[i];  /* Offset relative to mmio_base */
		opr->stride = UFS_XRING_MCQ_STRIDE;  /* 256 bytes between queues */

		/*
		 * Calculate the actual doorbell base address within MCQ region:
		 * base = mcq_base + (doorbell_offset - MCQ_CONFIG_OFFSET)
		 */
		opr->base = hba->mcq_base + (opr->offset - UFS_XRING_MCQ_CONFIG_OFFSET);
	}

	return 0;
}

static void ufs_xring_mcq_get_dts_info(struct ufs_hba *hba)
{
	struct device_node *np = hba->dev->of_node;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	host->esi_supported = false;
	if (of_property_read_bool(np, "xring,ufs-esi-enabled"))
		host->esi_supported = true;
	else
		host->esi_supported = false;

	if (of_property_read_u32(np, "xring,ufs-mcq-nr-hwq",
		&hba->nr_hw_queues))
		return;
}

static int ufs_xring_mcq_config_resource(struct ufs_hba *hba)
{
	struct platform_device *pdev = to_platform_device(hba->dev);
	struct resource *res;

	ufs_xring_mcq_get_dts_info(hba);

	/* Map the MCQ configuration region */
	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "mcq");
	if (!res) {
		dev_err(hba->dev, "MCQ resource not found in device tree\n");
		return -ENODEV;
	}

	hba->mcq_base = devm_ioremap_resource(hba->dev, res);
	if (IS_ERR(hba->mcq_base)) {
		dev_err(hba->dev, "Failed to map MCQ region: %ld\n",
			PTR_ERR(hba->mcq_base));
		return PTR_ERR(hba->mcq_base);
	}

	return 0;
}

static void ufs_xring_irq_set_affinity(struct ufs_hba *hba, unsigned int cpuid)
{
	u32 cpu, irq, _irq, queue_id;
	int ret, i;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	u32 target_cpu;

	if (!host->esi_supported)
		return;

	for_each_possible_cpu(cpu) {
		queue_id = cpu;
		irq = queue_id * ESI_IRQ_TYPE + host->esi_base;
		if (cpu == 0)
			target_cpu = 1;
		else
			target_cpu = cpu;
		if (cpuid != NONE_CPU_ID && cpuid != target_cpu)
			continue;

		for (i = 0; i < ESI_IRQ_TYPE; i++) {
			_irq = irq + i;
			ret = irq_set_affinity(_irq, cpumask_of(target_cpu));
			if (ret)
				dev_err(hba->dev, "ufs: irq_set_affinity irq %d on CPU %d failed\n",
					_irq, target_cpu);
		}
	}
}

static int ufs_xring_cpu_online(unsigned int cpu)
{
	if (s_ufs_xring_host)
		ufs_xring_irq_set_affinity(s_ufs_xring_host->hba, cpu);

	return 0;
}

struct ufs_xring_irq {
	unsigned int		irq;
	unsigned int		idx;
	struct ufs_hba		*hba;
};

static void ufs_xring_write_msi_msg(struct msi_desc *desc, struct msi_msg *msg)
{
	/* hw config, sw do nothing here */
}

static irqreturn_t ufs_xring_esi_handler(int irq, void *data)
{
	struct ufs_xring_irq *xi = data;
	struct ufs_hba *hba = xi->hba;
	struct ufs_hw_queue *hwq = &hba->uhq[xi->idx];

	ufshcd_mcq_write_cqis(hba, 0x1, xi->idx);
	ufshcd_mcq_poll_cqe_lock(hba, hwq);

	return IRQ_HANDLED;
}

static int ufs_xring_config_esi(struct ufs_hba *hba)
{
	int ret = 0;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct ufs_xring_irq *xi;

	if (!host->esi_supported) {
		dev_notice(hba->dev, "%s: ESI mode is not enabled\n", __func__);
		return -EOPNOTSUPP;
	}

	if (host->esi_is_requested)
		goto out;

	ret = platform_device_msi_init_and_alloc_irqs(hba->dev, ESI_NR_IRQS,
					     ufs_xring_write_msi_msg);
	if (ret) {
		pr_err("%s alloc esi irq fail ret=%d\n", __func__, ret);
		host->esi_supported = 0;
		return ret;
	}

	xi = devm_kcalloc(hba->dev, ESI_NR_IRQS, sizeof(*xi), GFP_KERNEL);

	if (!xi) {
		platform_device_msi_free_irqs_all(hba->dev);
		return -ENOMEM;
	}

	for (int idx = 0; idx < ESI_NR_IRQS; idx++) {
		xi[idx].irq = msi_get_virq(hba->dev, idx);
		xi[idx].idx = idx / ESI_IRQ_TYPE;
		xi[idx].hba = hba;

		ret = devm_request_irq(hba->dev, xi[idx].irq, ufs_xring_esi_handler,
				       IRQF_SHARED, "xring-mcq-esi", xi + idx);
		if (ret) {
			dev_err(hba->dev, "%s: Failed to request IRQ for %d, err = %d\n",
				__func__, xi[idx].irq, ret);
			/* Free previously allocated IRQs */
			for (int j = 0; j < idx; j++)
				devm_free_irq(hba->dev, xi[j].irq, xi + j);
			platform_device_msi_free_irqs_all(hba->dev);
			devm_kfree(hba->dev, xi);
			return ret;
		}
	}

	host->esi_is_requested = true;
	host->esi_base = xi[0].irq;

	if (!host->is_fpga) {
		ufs_xring_irq_set_affinity(hba, NONE_CPU_ID);
		ret = cpuhp_setup_state_nocalls(CPUHP_AP_ONLINE_DYN,
				"ufs_xring:online", ufs_xring_cpu_online, NULL);
		if (ret < 0)
			dev_err(hba->dev, "%s: Failed to set cpuhp hook (ret = %d)\n",
				__func__, ret);
	}

out:
	ufs_xring_enable_esi(hba);
	host->is_esi_intr_enabled = true;

	return 0;
}

static int ufs_xr_hibernate_confirm(struct ufs_hba *hba)
{
	int ret;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	ret = xr_ufs_wait_for_reg_timeout(host->ufs_sctrl_mmio, UFS_SYS_CTRL_DWC_UFSHC_STAT,
						UFS_SYS_CTRL_DWC_UFSHC_STAT_UFS_HIBERNATE_STATE_MASK,
						UFS_SYS_CTRL_DWC_UFSHC_STAT_UFS_HIBERNATE_STATE_MASK,
						10, UFS_WAIT_FOR_REG_TIMEOUT);
	if (ret) {
		dev_err(hba->dev, "ufs wait for hibetnate state fail\n");
		return ret;
	}

	return 0;
}

static int ufs_xring_suspend(struct ufs_hba *hba, enum ufs_pm_op op,
				enum ufs_notify_change_status status)
{
	int ret = 0;

	if (status == PRE_CHANGE) {
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
		cancel_delayed_work_sync(&hba->ufs_rtc_update_work);
#endif
		return 0;
	}

	dev_info(hba->dev, "%s enter\n", __func__);
	ret = ufs_xr_hibernate_confirm(hba);
	if (ret) {
		dev_err(hba->dev, "ufs_xr_hibernate_confirm fail:%d", ret);
		return ret;
	}

	ret = ufs_subsys_power_off(hba);
	if (ret) {
		dev_err(hba->dev, "Ufs Subsys PowerOff fail: %d\n", ret);
		return ret;
	}

	dev_info(hba->dev, "%s end ret=%d ufs_pm_op=%d hba->rpm_lvl=%d hba->spm_lvl=%d hba->uic_link_state=%d hba->curr_dev_pwr_mode=%d  outstanding=0x%lx\n",
			__func__, ret, op, hba->rpm_lvl, hba->spm_lvl, hba->uic_link_state, hba->curr_dev_pwr_mode, hba->outstanding_reqs);

	return ret;
}

static int ufs_xring_resume(struct ufs_hba *hba, enum ufs_pm_op op)
{
	int ret;

	dev_info(hba->dev, "%s enter\n", __func__);
	ret = ufs_subsys_power_on(hba);
	if (ret) {
		dev_err(hba->dev, "Ufs Subsys PowerOn fail: %d\n", ret);
		return ret;
	}

	dev_info(hba->dev, "%s end ret=%d ufs_pm_op=%d hba->rpm_lvl=%d hba->spm_lvl=%d hba->uic_link_state=%d hba->curr_dev_pwr_mode=%d outstanding=0x%lx\n",
			__func__, ret, op, hba->rpm_lvl, hba->spm_lvl, hba->uic_link_state, hba->curr_dev_pwr_mode, hba->outstanding_reqs);

	return 0;
}

static void ufs_xring_config_scsi_dev(struct scsi_device *sdev)
{
	sdev->broken_fua = 1;
}
/*
 * struct ufs_hba_vops - UFS XRING specific variant operations
 * The variant operations configure the necessary controller and PHY
 * handshake during initialization.
 */
static const struct ufs_hba_variant_ops ufs_hba_vops = {
	.name                   = "xring-ufs",
	.init                   = ufs_xring_init,
	.hce_enable_notify      = ufs_xring_hce_enable_notify,
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	.negotiate_pwr_mode = ufs_xring_negotiate_pwr_mode,
#endif
	.pwr_change_notify      = ufs_xring_pwr_change_notify,
	.apply_dev_quirks       = ufs_xring_apply_dev_quirks,
	.dbg_register_dump      = ufs_xring_dump_dbg_regs,
	.fixup_dev_quirks       = ufs_xring_fixup_dev_quirks,
	.link_startup_notify    = ufs_xring_link_startup_notify,
	.hibern8_notify         = ufs_xring_hibern8_notify,
	.suspend                = ufs_xring_suspend,
	.resume                 = ufs_xring_resume,
	/* mcq vops */
	.get_hba_mac         = ufs_xring_get_hba_mac,
	.op_runtime_config   = ufs_xring_op_runtime_config,
	.mcq_config_resource = ufs_xring_mcq_config_resource,
	.config_esi          = ufs_xring_config_esi,
#if IS_ENABLED(CONFIG_XRING_UFS_O3)
	.config_scaling_param = ufs_xring_config_scaling_param,
	.clk_scale_notify       = ufs_xring_clk_scale_notify,
	.event_notify        = ufs_xring_event_notify,
#endif
	.config_scsi_dev	= ufs_xring_config_scsi_dev,
};

static const struct of_device_id ufs_xring_of_match[] = {
	{ .compatible = "xring,ufs", .data = &ufs_hba_vops},
	{},
};
MODULE_DEVICE_TABLE(of, ufs_xring_of_match);

/**
 * ufs_xring_probe - probe routine of the driver
 * @pdev: pointer to Platform device handle
 *
 * Return zero for success and non-zero for failure
 */
static int ufs_xring_probe(struct platform_device *pdev)
{
	int ret;
	const struct of_device_id *of_id;

	of_id = of_match_node(ufs_xring_of_match, pdev->dev.of_node);

	/* Perform generic probe */
	ret = ufshcd_pltfrm_init(pdev, of_id->data);
	if (ret) {
		dev_err(&pdev->dev, "ufshcd_pltfrm_init() failed %d\n", ret);
		return ret;
	}

	ufs_xring_rpmb_probe(platform_get_drvdata(pdev));

	return ret;
}

/**
 * ufs_xring_remove - set driver_data of the device to NULL
 * @pdev: pointer to platform device handle
 */
static void ufs_xring_remove(struct platform_device *pdev)
{
	struct ufs_hba *hba =  platform_get_drvdata(pdev);
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	ufs_xring_rpmb_remove(hba);
	ufs_xring_dbg_unregister();
	ufshcd_pltfrm_remove(pdev);
	if (host->esi_is_requested)
		platform_device_msi_free_irqs_all(hba->dev);

}

static const struct dev_pm_ops ufs_xring_pm_ops = {
	SET_SYSTEM_SLEEP_PM_OPS(ufshcd_system_suspend, ufshcd_system_resume)
	SET_RUNTIME_PM_OPS(ufshcd_runtime_suspend, ufshcd_runtime_resume, NULL)
	.prepare	 = ufshcd_suspend_prepare,
	.complete	 = ufshcd_resume_complete,
};

static struct platform_driver ufs_xring_pltform = {
	.probe	= ufs_xring_probe,
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	.remove_new	= ufs_xring_remove,
#else
	.remove	= ufs_xring_remove,
#endif
	.driver	= {
		.name	= "ufshcd-xring",
		.pm	= &ufs_xring_pm_ops,
		.of_match_table = of_match_ptr(ufs_xring_of_match),
	},
};
module_platform_driver(ufs_xring_pltform);
MODULE_LICENSE("GPL v2");
