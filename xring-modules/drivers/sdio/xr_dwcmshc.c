// SPDX-License-Identifier: GPL-2.0
/*
 * Driver for Synopsys DesignWare Cores Mobile Storage Host Controller
 *
 * Copyright (C) 2018 Synaptics Incorporated
 *
 * Author: Jisheng Zhang <jszhang@kernel.org>
 */
#define pr_fmt(fmt)     "DWCMSHC-SDIO: " fmt
#define dev_fmt(fmt)    pr_fmt(fmt)

#include <linux/acpi.h>
#include <linux/clk.h>
#include <linux/dma-mapping.h>
#include <linux/iopoll.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/reset.h>
#include <linux/sizes.h>
#include <linux/debugfs.h>
#include <linux/version.h>

#include "drivers/mmc/host/sdhci-pltfm.h"
#include "xr_sdio_platform.h"

#define SDHCI_DWCMSHC_ARG2_STUFF	GENMASK(31, 16)

/* DWCMSHC specific Mode Select value */
#define DWCMSHC_CTRL_HS400		0x7

#define BOUNDARY_OK(addr, len) \
	((addr | (SZ_128M - 1)) == ((addr + len - 1) | (SZ_128M - 1)))

#define MINIMAL_DIVIDER  2
#define DIVIDER_ALIGN    64

#define MINIMAL_CLK_FREQ 200000


/*
 * If DMA addr spans 128MB boundary, we split the DMA transfer into two
 * so that each DMA transfer doesn't exceed the boundary.
 */
static void dwcmshc_adma_write_desc(struct sdhci_host *host, void **desc,
				    dma_addr_t addr, int len, unsigned int cmd)
{
	int tmplen, offset;
	int rd_flag = 0;

	if (host->cmd->data->flags & MMC_DATA_READ)
		rd_flag = 1;

	pr_debug("ADMA addr=0x%llx, len=0x%x, cmd=%d, rd_flag=%d\n", (u64)addr, len, cmd, rd_flag);
	if (likely(!len || BOUNDARY_OK(addr, len))) {
		sdhci_adma_write_desc(host, desc, addr, len, cmd);
		return;
	}

	offset = addr & (SZ_128M - 1);
	tmplen = SZ_128M - offset;
	sdhci_adma_write_desc(host, desc, addr, tmplen, cmd);

	addr += tmplen;
	len -= tmplen;
	sdhci_adma_write_desc(host, desc, addr, len, cmd);
}

static unsigned int dwcmshc_get_max_clock(struct sdhci_host *host)
{
	struct sdhci_pltfm_host *pltfm_host = sdhci_priv(host);

	if (pltfm_host->clk)
		return sdhci_pltfm_clk_get_max_clock(host);
	else
		return pltfm_host->clock;
}

static void dwcmshc_check_auto_cmd23(struct mmc_host *mmc,
				     struct mmc_request *mrq)
{
	struct sdhci_host *host = mmc_priv(mmc);

	/*
	 * No matter V4 is enabled or not, ARGUMENT2 register is 32-bit
	 * block count register which doesn't support stuff bits of
	 * CMD23 argument on dwcmsch host controller.
	 */
	if (mrq->sbc && (mrq->sbc->arg & SDHCI_DWCMSHC_ARG2_STUFF))
		host->flags &= ~SDHCI_AUTO_CMD23;
	else
		host->flags |= SDHCI_AUTO_CMD23;
}

static void dwcmshc_request(struct mmc_host *mmc, struct mmc_request *mrq)
{
	dwcmshc_check_auto_cmd23(mmc, mrq);

	sdhci_request(mmc, mrq);
}

static u16 xring_sdhci_calc_clk(struct sdhci_host *host, unsigned int clock,
		   unsigned int *actual_clock)
{
	int div = 0; /* Initialized for compiler warning */
	int clk_mul = 1;
	int divl = 0;
	int divh = 0;
	u16 clk = 0;

	pr_debug("max_clk=%u, clock=%u, clk_mul=%d\n", host->max_clk, clock, host->clk_mul);

	for (div = 1; div <= 1024; div++) {
		if ((host->max_clk * clk_mul / div)
				<= clock)
			break;
	}

	/*
	 * Set Programmable Clock Mode in the Clock
	 * Control register.
	 */
	clk = SDHCI_PROG_CLOCK_MODE;

	if (div > DIVIDER_ALIGN) {
		// xring constraint: div must be 64 aligned
		div = ALIGN(div, DIVIDER_ALIGN);
		divl = DIVIDER_ALIGN;
		divh = div / DIVIDER_ALIGN;
	} else {
		divh = 1;
		divl = div;
	}

	*actual_clock = (host->max_clk * clk_mul) / (divl * divh);

	/* divh is 4bit, max div is 16
	 * divl is 6bit, max div is 64
	 *                        ---       ---
	 * clk_sdio_cclk_base -> |divh| -> |divl| -> cclk_sdio
	 *                        ---       ---
	 * how to map divl and divh to CLK_CTRL_R reg
	 *     divl      -> card_clk_freq_sel[5:0] -> CLK_CTRL_R[13:8]
	 *     divh[1:0] -> card_clk_freq_sel[7:6] -> CLK_CTRL_R[15:14]
	 *     divh[3:2] -> card_clk_freq_sel[9:8] -> CLK_CTRL_R[7:6]
	 */
	clk |= ((divl - 1) << SDHCI_DIVIDER_SHIFT); /* bit[13:8] */
	clk |= ((divh - 1) & 0x3) << 14;  /* bit[15:14] */
	clk |= (((divh - 1) >> 2) & 0x3) << SDHCI_DIVIDER_HI_SHIFT;  /* bit[7:6] */

	pr_info("clk=0x%x, actual_clock=%d, div=%d, divl=%d, divh=%d\n",
			clk, *actual_clock, div, divl, divh);

	return clk;
}

static void dwcmshc_set_clock(struct sdhci_host *host, unsigned int clock)
{
	u16 clk;

	host->mmc->actual_clock = 0;

	sdhci_writew(host, 0, SDHCI_CLOCK_CONTROL);

	if (clock == 0)
		return;

	if (clock <= MINIMAL_CLK_FREQ)
		clock = MINIMAL_CLK_FREQ;

	clk = xring_sdhci_calc_clk(host, clock, &host->mmc->actual_clock);
	sdhci_enable_clk(host, clk);
}

static void dwcmshc_set_uhs_signaling(struct sdhci_host *host,
				      unsigned int timing)
{
	u16 ctrl_2;

	ctrl_2 = sdhci_readw(host, SDHCI_HOST_CONTROL2);
	/* Select Bus Speed Mode for host */
	ctrl_2 &= ~SDHCI_CTRL_UHS_MASK;
	if ((timing == MMC_TIMING_MMC_HS200) ||
	    (timing == MMC_TIMING_UHS_SDR104))
		ctrl_2 |= SDHCI_CTRL_UHS_SDR104;
	else if (timing == MMC_TIMING_UHS_SDR12)
		ctrl_2 |= SDHCI_CTRL_UHS_SDR12;
	else if ((timing == MMC_TIMING_UHS_SDR25) ||
		 (timing == MMC_TIMING_MMC_HS))
		ctrl_2 |= SDHCI_CTRL_UHS_SDR25;
	else if (timing == MMC_TIMING_UHS_SDR50)
		ctrl_2 |= SDHCI_CTRL_UHS_SDR50;
	else if ((timing == MMC_TIMING_UHS_DDR50) ||
		 (timing == MMC_TIMING_MMC_DDR52))
		ctrl_2 |= SDHCI_CTRL_UHS_DDR50;
	else if (timing == MMC_TIMING_MMC_HS400)
		ctrl_2 |= DWCMSHC_CTRL_HS400;

	sdhci_writew(host, ctrl_2, SDHCI_HOST_CONTROL2);
}

static const struct sdhci_ops sdhci_dwcmshc_ops = {
	.set_clock          = dwcmshc_set_clock,
	.set_bus_width      = sdhci_set_bus_width,
	.set_uhs_signaling  = dwcmshc_set_uhs_signaling,
	.get_max_clock      = dwcmshc_get_max_clock,
	.reset              = sdhci_reset,
	.adma_write_desc    = dwcmshc_adma_write_desc,
};

static const struct sdhci_pltfm_data sdhci_dwcmshc_pdata = {
	.ops = &sdhci_dwcmshc_ops,
	.quirks = SDHCI_QUIRK_CAP_CLOCK_BASE_BROKEN,
	.quirks2 = SDHCI_QUIRK2_PRESET_VALUE_BROKEN |
				SDHCI_QUIRK2_BROKEN_HS200 |
				SDHCI_QUIRK2_BROKEN_DDR50,
};

static const struct of_device_id sdhci_dwcmshc_dt_ids[] = {
	{
		.compatible = "xring,dwcmshc-sdio",
		.data = &sdhci_dwcmshc_pdata,
	},
	{},
};
MODULE_DEVICE_TABLE(of, sdhci_dwcmshc_dt_ids);

static void xr_sdio_pltfm_deinit(struct platform_device *pdev)
{
	struct sdhci_host *host = platform_get_drvdata(pdev);
	struct sdhci_pltfm_host *pltfm_host = sdhci_priv(host);
	struct xr_sdio_pltfm_data *priv = sdhci_pltfm_priv(pltfm_host);

	xr_sdio_platform_deinit();

	regulator_disable(priv->pwr_supply);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	sdhci_pltfm_free(pdev);
#endif
}

static int xr_sdio_pinctrl_init(struct device *dev, struct xr_sdio_pltfm_data *priv)
{
	struct pinctrl *pinctrl;
	struct pinctrl_state *pinctrl_state_default;
	struct pinctrl_state *pinctrl_state_sleep;
	int ret;

	priv->skip_pinctrl = device_property_read_bool(dev, "skip-pinctrl");
	dev_info(dev, "skip-pinctrl = %d\n", priv->skip_pinctrl);
	if (priv->skip_pinctrl)
		return 0;

	pinctrl = devm_pinctrl_get(dev);
	if (IS_ERR_OR_NULL(pinctrl)) {
		dev_err(dev, "pinctrl_get fail, ret=%ld!\n", PTR_ERR(pinctrl));
		return PTR_ERR(pinctrl);
	}

	pinctrl_state_default = pinctrl_lookup_state(pinctrl, "default");
	if (IS_ERR_OR_NULL(pinctrl_state_default)) {
		dev_err(dev, "pinctrl lookup default fail, ret=%ld!\n",
				PTR_ERR(pinctrl_state_default));
		return PTR_ERR(pinctrl_state_default);
	}

	pinctrl_state_sleep = pinctrl_lookup_state(pinctrl, "sleep");
	if (IS_ERR_OR_NULL(pinctrl_state_sleep)) {
		dev_err(dev, "pinctrl lookup sleep fail, ret=%ld!\n",
				PTR_ERR(pinctrl_state_sleep));
		return PTR_ERR(pinctrl_state_sleep);
	}

	ret = pinctrl_select_state(pinctrl, pinctrl_state_default);
	if (ret) {
		dev_err(dev, "failed to set sleep configuration\n");
		return ret;
	}

	priv->pinctrl = pinctrl;
	priv->pinctrl_state_default = pinctrl_state_default;
	priv->pinctrl_state_sleep = pinctrl_state_sleep;

	return 0;
}

static int xr_sdio_parse_dts(struct platform_device *pdev, struct xr_sdio_pltfm_data *priv)
{
	struct resource *res;
	u32 max_freq = 0;
	int err;

	if (device_property_present(&pdev->dev, "iommus")) {
		priv->is_smmu_enabled = true;
		dev_info(&pdev->dev, "SMMU is enabled\n");
	} else
		priv->is_smmu_enabled = false;

	err = device_property_read_u32(&pdev->dev, "max-frequency", &max_freq);
	if (err) {
		dev_info(&pdev->dev, "max-frequency is not found!\n");
		return err;
	}
	dev_info(&pdev->dev, "max-frequency=%u\n", max_freq);
	priv->max_freq = max_freq;

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "smmu_ctrl");
	if (!res) {
		dev_err(&pdev->dev, "Can not smmu_ctrl ioresource\n");
		return -EINVAL;
	}
	priv->smmu_ctrl_base = devm_ioremap(&pdev->dev, res->start, resource_size(res));
	if (IS_ERR_OR_NULL(priv->smmu_ctrl_base)) {
		dev_err(&pdev->dev, "fail to map smmu_ctrl, ret=%ld\n",
				PTR_ERR(priv->smmu_ctrl_base));
		return -EINVAL;
	}

	return 0;
}

static struct sdhci_host *xr_sdio_pltfm_init(struct platform_device *pdev)
{
	const struct sdhci_pltfm_data *pltfm_data;
	struct sdhci_host *host;
	struct sdhci_pltfm_host *pltfm_host;
	struct xr_sdio_pltfm_data *priv;
	struct regulator *pwr_supply;
	int ret;

	/* init sdhci_host and platform data */
	pltfm_data = device_get_match_data(&pdev->dev);
	if (!pltfm_data) {
		dev_err(&pdev->dev, "Error: No device match data found\n");
		return ERR_PTR(-ENODEV);
	}

	host = sdhci_pltfm_init(pdev, pltfm_data,
				sizeof(struct xr_sdio_pltfm_data));
	if (IS_ERR(host))
		return host;

	pltfm_host = sdhci_priv(host);
	priv = sdhci_pltfm_priv(pltfm_host);

	ret = xr_sdio_parse_dts(pdev, priv);
	if (ret)
		goto free_pltfm;

	/* get power supply */
	pwr_supply = devm_regulator_get(&pdev->dev, "power");
	if (IS_ERR(pwr_supply)) {
		ret = PTR_ERR(pwr_supply);
		pr_err("power-supply not found, ret=%d!\n", ret);
		goto free_pltfm;
	}
	priv->pwr_supply = pwr_supply;
	ret = regulator_enable(pwr_supply);
	if (ret) {
		pr_err("enable pwr_supply failed(%d)!\n", ret);
		goto free_pltfm;
	}

	ret = xr_sdio_pinctrl_init(&pdev->dev, priv);
	if (ret) {
		dev_err(&pdev->dev, "pinctrl init failed(%d)\n", ret);
		goto disable_pwr_supply;
	}

	ret = xr_sdio_platform_init();
	if (ret) {
		dev_err(&pdev->dev, "platform_init failed(%d)\n", ret);
		goto disable_pwr_supply;
	}

	return host;

disable_pwr_supply:
	regulator_disable(priv->pwr_supply);
free_pltfm:
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	sdhci_pltfm_free(pdev);
#endif
	return ERR_PTR(ret);
}

static int xr_sdio_smmu_init(struct sdhci_host *host, struct xr_sdio_pltfm_data *priv)
{
	struct mmc_host *mmc = host->mmc;
	struct device *dev = mmc_dev(mmc);
	int ret;

	if (!priv->is_smmu_enabled) {
		dev_info(dev, "smmu is disabled, bypass smmu");
		xr_sdio_smmu_tbu_bypass(priv, 1);
		return 0;
	}

	/* smmu is enabled */
	xr_sdio_smmu_tbu_bypass(priv, 0);

	/* config smmu */
	if (host->flags & SDHCI_USE_ADMA) {
		size_t inner_buffer_sz = host->align_buffer_sz + host->adma_table_sz;
		void *inner_va = host->align_buffer;
		dma_addr_t inner_pa = host->align_addr;
		dma_addr_t inner_iova;

		dev_info(dev, "ADMA buffer info:\n");
		dev_info(dev, "  desc_sz=%u, amda_table_sz=%zu, align_buffer_sz=%zu\n",
				host->desc_sz, host->adma_table_sz, host->align_buffer_sz);
		dev_info(dev, "inner buffer va=0x%llx, pa=0x%llx\n",
				(unsigned long long)inner_va, (unsigned long long)inner_pa);

		/* create smmu map for inner buffer */
		inner_iova = dma_map_page(dev, phys_to_page(inner_pa),
				0, inner_buffer_sz, DMA_BIDIRECTIONAL);
		if (dma_mapping_error(dev, inner_iova)) {
			pr_err("map inner_pa failed, iova=0x%llx\n", (unsigned long long)inner_iova);
			return -ENOMEM;
		}
		dev_info(dev, "inner_iova=0x%llx\n", inner_iova);
		priv->saved_align_addr = host->align_addr;
		host->align_addr = inner_iova;
		host->adma_addr = inner_iova + host->align_buffer_sz;
	} else {
		dev_err(dev, "SDHCI flags 0x%x, TODO support smmu\n", host->flags);
		return -EINVAL;
	}

	ret = xr_sdio_smmu_enable(dev);

	return ret;
}

static int xr_sdio_smmu_deinit(struct sdhci_host *host, struct xr_sdio_pltfm_data *priv)
{
	struct mmc_host *mmc = host->mmc;

	if (!priv->is_smmu_enabled)
		return 0;

	if (host->flags & SDHCI_USE_ADMA) {
		size_t inner_buffer_sz = host->align_buffer_sz + host->adma_table_sz;
		dma_addr_t inner_iova;

		if (priv->saved_align_addr) {
			inner_iova = host->align_addr;
			dma_unmap_page(mmc_dev(mmc), inner_iova, inner_buffer_sz, DMA_BIDIRECTIONAL);
			host->align_addr = priv->saved_align_addr;
		}
	}

	xr_sdio_smmu_disable(mmc_dev(mmc));

	return 0;
}

static int dwcmshc_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct sdhci_host *host;
	struct sdhci_pltfm_host *pltfm_host;
	struct xr_sdio_pltfm_data *priv;
	int err;
	u32 extra;

	host = xr_sdio_pltfm_init(pdev);
	if (IS_ERR(host))
		return PTR_ERR(host);

	pltfm_host = sdhci_priv(host);
	priv = sdhci_pltfm_priv(pltfm_host);

	/*
	 * extra adma table cnt for cross 128M boundary handling.
	 */
	extra = DIV_ROUND_UP_ULL(dma_get_required_mask(dev), SZ_128M);
	if (extra > SDHCI_MAX_SEGS)
		extra = SDHCI_MAX_SEGS;
	host->adma_table_cnt += extra;

	if (dev->of_node) {
		pltfm_host->clk = devm_clk_get(dev, "core");
		if (IS_ERR(pltfm_host->clk)) {
			err = PTR_ERR(pltfm_host->clk);
			dev_err(dev, "failed to get core clk: %d\n", err);
			goto free_pltfm;
		}

		if (priv->max_freq) {
			err = clk_set_rate(pltfm_host->clk, priv->max_freq);
			if (err) {
				dev_err(dev, "failed to set core clk freq %u, err=%d\n",
						priv->max_freq, err);
				goto free_pltfm;
			}
		}

		err = clk_prepare_enable(pltfm_host->clk);
		if (err) {
			dev_err(dev, "failed to enable core clk: %d\n", err);
			goto free_pltfm;
		}
	}

	xr_sdio_platform_poweron();

	err = mmc_of_parse(host->mmc);
	if (err)
		goto free_clk;

	sdhci_get_of_property(pdev);

	host->mmc_host_ops.request = dwcmshc_request;

	host->mmc->caps |= MMC_CAP_WAIT_WHILE_BUSY;

	err = sdhci_add_host(host);
	if (err)
		goto free_clk;

	err = xr_sdio_smmu_init(host, priv);
	if (err)
		goto remove_host;

	pr_info("probe done: host flags=0x%x\n", host->flags);

	return 0;

remove_host:
	sdhci_remove_host(host, 0);
free_clk:
	xr_sdio_platform_poweroff();
	if (pltfm_host->clk)
		clk_disable_unprepare(pltfm_host->clk);
free_pltfm:
	xr_sdio_pltfm_deinit(pdev);
	return err;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int dwcmshc_remove(struct platform_device *pdev)
#else
static void dwcmshc_remove(struct platform_device *pdev)
#endif
{
	struct sdhci_host *host = platform_get_drvdata(pdev);
	struct sdhci_pltfm_host *pltfm_host = sdhci_priv(host);
	struct xr_sdio_pltfm_data *priv = sdhci_pltfm_priv(pltfm_host);

	xr_sdio_smmu_deinit(host, priv);

	sdhci_remove_host(host, 0);

	xr_sdio_platform_poweroff();
	clk_disable_unprepare(pltfm_host->clk);

	xr_sdio_pltfm_deinit(pdev);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	return 0;
#endif
}

#ifdef CONFIG_PM_SLEEP
static int dwcmshc_suspend(struct device *dev)
{
	struct sdhci_host *host = dev_get_drvdata(dev);
	struct sdhci_pltfm_host *pltfm_host = sdhci_priv(host);
	struct xr_sdio_pltfm_data *priv = sdhci_pltfm_priv(pltfm_host);
	int ret;

	dev_info(dev, "%s ++\n", __func__);

	ret = sdhci_suspend_host(host);
	if (ret)
		return ret;

	xr_sdio_platform_poweroff();

	clk_disable_unprepare(pltfm_host->clk);

	regulator_disable(priv->pwr_supply);

	dev_info(dev, "%s --\n", __func__);

	return ret;
}

static int dwcmshc_resume(struct device *dev)
{
	struct sdhci_host *host = dev_get_drvdata(dev);
	struct sdhci_pltfm_host *pltfm_host = sdhci_priv(host);
	struct xr_sdio_pltfm_data *priv = sdhci_pltfm_priv(pltfm_host);
	int ret;

	dev_info(dev, "%s ++\n", __func__);

	ret = regulator_enable(priv->pwr_supply);
	if (ret) {
		dev_err(dev, "enable pwr_supply failed(%d)!\n", ret);
		return ret;
	}

	ret = clk_prepare_enable(pltfm_host->clk);
	if (ret) {
		pr_err("enable clk failed(%d)\n", ret);
		return ret;
	}

	xr_sdio_platform_poweron();

	ret = sdhci_resume_host(host);

	dev_info(dev, "%s --\n", __func__);
	return ret;
}
#endif

static const struct dev_pm_ops dwcmshc_pmops = {
	SET_SYSTEM_SLEEP_PM_OPS(dwcmshc_suspend, dwcmshc_resume)
};

static struct platform_driver sdhci_dwcmshc_driver = {
	.driver	= {
		.name	= "xring-sdhci-dwcmshc-sdio",
		.probe_type = PROBE_PREFER_ASYNCHRONOUS,
		.of_match_table = sdhci_dwcmshc_dt_ids,
		.pm = &dwcmshc_pmops,
	},
	.probe	= dwcmshc_probe,
	.remove	= dwcmshc_remove,
};
module_platform_driver(sdhci_dwcmshc_driver);

MODULE_DESCRIPTION("SDHCI platform driver for Synopsys DWC MSHC");
MODULE_AUTHOR("Jisheng Zhang <jszhang@kernel.org>");
MODULE_LICENSE("GPL v2");
