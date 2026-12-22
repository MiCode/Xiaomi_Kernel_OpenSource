// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * Synopsys DesignWare AXI DMA Controller driver.
 *
 * (C) 2017-2018 Synopsys, Inc. (www.synopsys.com)
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 */

#include <linux/bitops.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/iopoll.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/property.h>
#include <linux/reset.h>

#include <dt-bindings/xring/platform-specific/peri_smmu_ctrl.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include <soc/xring/xr_dmabuf_helper.h>

#include "../xring_axi_dmac.h"

#define TBU_BYPASS_ENABLE_IS_SMMU_BYPASS	1
#define TBU_BYPASS_DISABLE_IS_SMMU_NOT_BYPASS	2

void chan_config_write(struct axi_dma_chan *chan,
			struct axi_dma_chan_config *config)
{
	u32 cfg_lo;
	u32 cfg_hi;

	cfg_lo = (config->dst_multblk_type << CH_CFG_L_DST_MULTBLK_TYPE_POS |
		  config->src_multblk_type << CH_CFG_L_SRC_MULTBLK_TYPE_POS);
	if (XR_CHAN_LESS_EQUAL_THAN_8(chan->chip->dw->hdata->nr_channels)) {
		cfg_hi = config->tt_fc << CH_CFG_H_TT_FC_POS |
			 config->hs_sel_src << CH_CFG_H_HS_SEL_SRC_POS |
			 config->hs_sel_dst << CH_CFG_H_HS_SEL_DST_POS |
			 config->src_per << CH_CFG_H_SRC_PER_POS |
			 config->dst_per << CH_CFG_H_DST_PER_POS |
			 config->prior << CH_CFG_H_PRIORITY_POS;
	} else {
		cfg_lo |= config->src_per << CH_CFG2_L_SRC_PER_POS |
			  config->dst_per << CH_CFG2_L_DST_PER_POS;
		cfg_hi = config->tt_fc << CH_CFG2_H_TT_FC_POS |
			 config->hs_sel_src << CH_CFG2_H_HS_SEL_SRC_POS |
			 config->hs_sel_dst << CH_CFG2_H_HS_SEL_DST_POS |
			 config->prior << CH_CFG2_H_PRIORITY_POS;
	}
	axi_chan_iowrite32(chan, CH_CFG_L, cfg_lo);
	axi_chan_iowrite32(chan, CH_CFG_H, cfg_hi);

	dev_dbg(chan2dev(chan), "%s, %s, CH_CFG_H, CH_CFG_L: 0x%08x, 0x%08x\n",
		dma_chan_name(&chan->vc.chan), __func__, cfg_hi, cfg_lo);
}

void chan_disable(struct axi_dma_chan *chan)
{
	axi_chan_iowrite32(chan, CHX_EN, 0x0);
}

void chan_enable(struct axi_dma_chan *chan)
{
	axi_chan_iowrite32(chan, CHX_EN, DMA_CHAN_ENABLE_MASK);
}

bool chan_is_hw_enable(struct axi_dma_chan *chan)
{
	u32 val;

	val = axi_chan_ioread32(chan, CHX_EN);
	dev_dbg(chan->chip->dev, "chan-%d, CHX_EN: 0x%x\n", chan->id, val);

	return val & DMA_CHAN_ENABLE_MASK;
}

int chan_abort(struct axi_dma_chan *chan)
{
	u32 val;

	if (!chan) {
		pr_err("chan is NULL\n");
		return -EINVAL;
	}

	axi_chan_iowrite32(chan, CHX_EN, DMA_CHAN_ABORT_MASK);

	/* Wait time range 1000-10000 us, dma abort interrupt */
	return readl_poll_timeout_atomic(chan->chan_regs + CH_INTSTATUS,
					val,
					(val & DWAXIDMAC_IRQ_ABORTED),
					TERMINATE_TIMEOUT_RANGE_MINI,
					TERMINATE_TIMEOUT_RANGE_MAX);
}

static void axi_dma_hw_init(struct axi_dma_chip *chip)
{
	int ret;
	u32 i;

	if (!chip) {
		pr_err("chip is NULL\n");
		return;
	}

	for (i = 0; i < chip->dw->hdata->nr_channels; i++) {
		if (is_secure_chan(&chip->dw->chan[i]) == true)
			continue;

		axi_chan_irq_disable(&chip->dw->chan[i], DWAXIDMAC_IRQ_ALL);
		axi_chan_disable(&chip->dw->chan[i]);
	}
	ret = dma_set_mask_and_coherent(chip->dev, DMA_BIT_MASK(XR_DMA_BIT_MASK_BIT));
	if (ret)
		dev_warn(chip->dev, "Unable to set coherent mask\n");
}

static irqreturn_t dma_chan_interrupt(int irq, void *dev_id)
{
	struct axi_dma_chan *chan = (struct axi_dma_chan *)dev_id;
	u32 status;

	status = axi_chan_irq_read(chan);
	axi_chan_irq_clear(chan, status);
	chan->xr_chan_intr_state = status;

	if (status & DWAXIDMAC_IRQ_ALL_ERR) {
		axi_chan_handle_err(chan, status);
	} else if (status & DWAXIDMAC_IRQ_DMA_TRF) {

#ifdef CONFIG_DEBUG_FS
		chan->xr_chan_intr_state = status;
		chan->dma_tranfer_done_count++;
#endif

		dev_dbg(chan->chip->dev, "%s IRQ status: 0x%08x\n",
			axi_chan_name(chan), status);

		axi_chan_block_xfer_complete(chan);
	}

	return IRQ_HANDLED;
}

void _dma_chan_pause(struct axi_dma_chan *chan)
{
	/* Note: This bit is cleared when channel is disabled */
	axi_chan_iowrite32(chan, CHX_EN, DMA_CHAN_SUSPEND_MASK | DMA_CHAN_ENABLE_MASK);
}

/* Called in chan locked context */
void _axi_chan_resume(struct axi_dma_chan *chan)
{
	axi_chan_iowrite32(chan, CHX_EN, DMA_CHAN_ENABLE_MASK);
	chan->is_paused = false;
}

static int smmu_bypass_disable_or_enable(struct device *dev, int flag)
{
	enum xring_smmu_tbu_bypass_option smmu_bypass_op;
	int ret;

	if (!dev) {
		pr_err("invalid ftest dev.\n");
		return -EINVAL;
	}

	if (flag == TBU_BYPASS_DISABLE_IS_SMMU_NOT_BYPASS) {
		smmu_bypass_op = XRING_SMMU_TBU_BYPASS_DISABLE; /* not bypass */
		pr_info("DMA config SMMU NOT BYPASS\n");
	} else {
		smmu_bypass_op = XRING_SMMU_TBU_BYPASS_ENABLE; /* bypass */
		pr_info("DMA config SMMU BYPASS\n");
	}

	/* tbu1 bypass disable */
	ret = xring_smmu_tbu_bypass(dev, "peri_smmu_tbu1_bypass", smmu_bypass_op);
	if (ret < 0) {
		dev_err(dev, "peri_smmu_tbu1_bypass error.\n");
		return ret;
	}

	return 0;
}
int dma_smmu_link_up(struct axi_dma_chip *chip)
{
	struct device *dev;
	int ret = 0;

	if (!chip) {
		pr_err("invalid chip.\n");
		return -EINVAL;
	}

	chip->has_iommu = device_property_present(chip->dev, "iommus");
	if (!chip->has_iommu)
		return 0;

	dev = chip->dev;

	/* smmu bypass disable */
	ret = smmu_bypass_disable_or_enable(dev, TBU_BYPASS_DISABLE_IS_SMMU_NOT_BYPASS);
	if (ret < 0) {
		chip->has_iommu = false;
		dev_err(dev, "xring_smmu_tcu_ctrl error.\n");
		return ret;
	}

	/* tcu linkup */
	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
	if (ret < 0) {
		dev_err(dev, "xring_smmu_tcu_ctrl error.\n");
		goto tcu_linkup_faild;
	}

	/* tbu1 linkup */
	ret = xring_smmu_tbu_ctrl(dev, "peri_smmu_tbu1", XRING_SMMU_TBU_POWER_ON);
	if (ret < 0) {
		dev_err(dev, "peri_smmu_tbu1 error.\n");
		goto tbu1_linkup_faild;
	}

	return 0;

tbu1_linkup_faild:
	xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
tcu_linkup_faild:
	smmu_bypass_disable_or_enable(dev, TBU_BYPASS_ENABLE_IS_SMMU_BYPASS);

	chip->has_iommu = false;

	return ret;
}

int dma_smmu_link_down(struct axi_dma_chip *chip)
{
	struct device *dev;
	int ret = 0;

	if (!chip) {
		pr_err("invalid chip.\n");
		return -EINVAL;
	}

	if (!chip->has_iommu)
		return 0;

	dev = chip->dev;

	/* tbu1 linkdown */
	ret = xring_smmu_tbu_ctrl(dev, "peri_smmu_tbu1", XRING_SMMU_TBU_POWER_OFF);
	if (ret < 0)
		dev_err(dev, "peri_smmu_tbu1 POWER OFF faild, ret = %d\n", ret);

	/* tcu linkdown */
	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret < 0)
		dev_err(dev, "peri_smmu_tcu POWER OFF faild, ret = %d\n", ret);

	ret = smmu_bypass_disable_or_enable(dev, TBU_BYPASS_ENABLE_IS_SMMU_BYPASS);
	if (ret < 0)
		dev_err(dev, "smmu_bypass failed, ret = %d\n", ret);

	return 0;
}

struct dma_chan *dma_of_xlate(struct of_phandle_args *dma_spec,
				struct of_dma *ofdma)
{
	struct dw_axi_dma *dw = ofdma->of_dma_data;
	struct axi_dma_chan *chan = NULL;
	struct dma_chan *dchan = NULL;
	u32 chan_id;

	if (dma_spec->args_count < XR_DMA_CONSUMER_ARG_NUM) {
		dev_err(dw->dma.dev, "%s, require minimum 2 args, client passed:%d args\n",
			__func__, dma_spec->args_count);
		return NULL;
	}

	chan_id = dma_spec->args[XR_DMA_CONSUMER_CHAN];
	if (chan_id > dw->hdata->nr_channels) {
		dev_err(dw->dma.dev, "%s, Invalid dma channel number:%u\n",
			__func__, chan_id);
		return NULL;
	}

	chan = &dw->chan[XR_DMA_CHAN_INDEX(chan_id)];
	if (is_secure_chan(chan) == true) {
		dev_err(chan->chip->dev, "%s, secure chan %d, not support.\n",
			__func__, chan->id);
		return NULL;
	}

	chan->hw_handshake_num = dma_spec->args[XR_DMA_CONSUMER_HANDSHAKE];
	if (chan->hw_handshake_num > dw->hdata->nr_handshake) {
		dev_err(dw->dma.dev, "%s, invalid hw_handshake_num:%u\n",
			__func__, chan->hw_handshake_num);
		return NULL;
	}

	dchan = dma_get_slave_channel(&chan->vc.chan);
	if (!dchan)
		return NULL;

	dev_info(dchan2dev(dchan), "%s, hw_handshake_num:%u, chan id:%u\n",
		__func__, chan->hw_handshake_num, chan->id);

	return dchan;
}

int wait_chan_idle(struct axi_dma_chan *chan)
{
	u32 chan_active;
	u32 val;

	if (!chan) {
		pr_err("chan is NULL\n");
		return -EINVAL;
	}

	chan_active = DMA_CHAN_ENABLE_MASK;

	/* Wait time range 1000-10000 us */
	return readl_poll_timeout_atomic(chan->chan_regs + CHX_EN,
					val,
					!(val & chan_active),
					TERMINATE_TIMEOUT_RANGE_MINI,
					TERMINATE_TIMEOUT_RANGE_MAX);
}

bool is_secure_chan(struct axi_dma_chan *chan)
{
	if (!chan) {
		pr_err("chan is NULL\n");
		return false;
	}

	if (chan->chip->dw->hdata->secure[chan->id] == SEC) {
		dev_err(chan->chip->dev, "secure chan %d, not support.\n", chan->id);
		return true;
	}

	return false;
}

int dma_irq_request(struct platform_device *pdev, struct axi_dma_chip *chip)
{
	return 0;
}

int parse_new_feature(struct axi_dma_chip *chip)
{
	u32 carr[DMAC_MAX_CHANNELS];
	u32 tmp;
	int ret;

	if (!chip) {
		pr_err("chip is NULL\n");
		return -EINVAL;
	}

	ret = device_property_read_u32_array(chip->dev, "xr,vmid", carr,
					chip->dw->hdata->nr_channels);
	if (ret) {
		dev_err(chip->dev, "xr,vmid not found\n");
		return ret;
	}

	/* vimd value must be programmed within [0:nr_channels-1] range */
	for (tmp = 0; tmp < chip->dw->hdata->nr_channels; tmp++) {
		if (carr[tmp] >= chip->dw->hdata->nr_channels)
			return -EINVAL;

		chip->dw->hdata->vmid[tmp] = carr[tmp];
	}

	/* SEC: 0x0,  NOSEC: 0x1 */
	ret = device_property_read_u32_array(chip->dev, "xr,secure", chip->dw->hdata->secure,
					chip->dw->hdata->nr_channels);
	if (ret) {
		dev_err(chip->dev, "xr,secure not found\n");
		return ret;
	}

	ret = device_property_read_u32(chip->dev, "dma-id", &chip->dma_id);
	if (ret) {
		dev_err(chip->dev, "dma-id not found\n");
		return ret;
	}

	return 0;
}

int dma_init(struct platform_device *pdev, struct axi_dma_chip *chip)
{
	struct axi_dma_chan *chan = NULL;
	struct dw_axi_dma_hcfg *hdata = NULL;
	struct dw_axi_dma *dw = NULL;
	int ret;
	u32 i;

	if (!chip || !pdev) {
		pr_err("chip or pdev is NULL\n");
		return -EINVAL;
	}

	if (!chip->dw->hdata) {
		pr_err("chip or pdev is NULL\n");
		return -EINVAL;
	}

	dw = chip->dw;
	hdata = chip->dw->hdata;

	axi_dma_hw_init(chip);

	for (i = 0; i < hdata->nr_channels; i++) {
		chan = &dw->chan[i];
		if (hdata->secure[chan->id] == SEC)
			continue;

		chan->chan_irq = platform_get_irq(pdev, i);
		if (chan->chan_irq < 0) {
			dev_err(chip->dev, "Failed to get IRQ %d: %d\n", i, chan->chan_irq);
			return chan->chan_irq;
		}

		ret = devm_request_irq(chip->dev, chan->chan_irq, dma_chan_interrupt,
			IRQF_SHARED, KBUILD_MODNAME, chan);
		if (ret) {
			dev_err(&pdev->dev, "Failed to request IRQ %d, ret: %d\n", chan->chan_irq, ret);
			return ret;
		}

		dev_dbg(&pdev->dev, "chan-%d config success, priority: %u, vmid: %u, secure: %s\n",
			i, hdata->priority[i], hdata->vmid[i], chip->dw->hdata->secure[i] ? "NOSEC" : "SEC");
	}

	return 0;
}

int dma_exit(struct axi_dma_chip *chip)
{
	return 0;
}

int get_crg_clk_rst(struct platform_device *pdev, struct axi_dma_chip *chip)
{
	return 0;
}

int dma_deassert_crg(void)
{
	void __iomem *crg = ioremap(ACPU_PERI_CRG, ACPU_PERI_CRG_SIZE);
	u32 val;

	if (!crg) {
		pr_err("ioremap ACPU_PERI_CRG failed\n");
		return -ENOMEM;
	}

	/**
	 * RST3，0x1100	ip_rst_dma1_tpc_n	bit[14]
	 * RST3，0x1100	ip_rst_dma0_tpc_n	bit[13]
	 * RST3，0x1100	ip_rst_dma1_n	bit[11]
	 * RST3，0x1100	ip_rst_dma0_n	bit[10]
	 */
	val = BIT(PERI_CRG_RST3_SET_IP_RST_DMA1_N_SHIFT) |
		BIT(PERI_CRG_RST3_SET_IP_RST_DMA0_N_SHIFT) |
		BIT(PERI_CRG_RST3_SET_IP_RST_DMA1_TPC_N_SHIFT) |
		BIT(PERI_CRG_RST3_SET_IP_RST_DMA0_TPC_N_SHIFT);
	writel(val, crg + PERI_CRG_RST3_SET);

	/**
	 * CLKGT4，0x1000	gt_pclk_dma1_tpc	bit[12]
	 * CLKGT4，0x1000	gt_pclk_dma0_tpc	bit[11]
	 * CLKGT4，0x1000	gt_clk_dma1_tpc	bit[10]
	 * CLKGT4，0x1000	gt_clk_dma0_tpc	bit[9]
	 * CLKGT4，0x1000	gt_pclk_dma1	bit[8]
	 * CLKGT4，0x1000	gt_pclk_dma0	bit[7]
	 * CLKGT4，0x1000	gt_clk_dma1	bit[6]
	 * CLKGT4，0x1000	gt_clk_dma0	bit[5]
	 */
	val = GENMASK(PERI_CRG_CLKGT4_SET_GT_PCLK_DMA1_TPC_SHIFT,
			PERI_CRG_CLKGT4_SET_GT_CLK_DMA0_SHIFT);
	writel(val, crg + PERI_CRG_CLKGT4_SET);

	iounmap(crg);

	return 0;
}

void dma_debugfs_dentry_name(struct axi_dma_chip *chip, char *name[], int len)
{
	if (!name) {
		pr_err("name is NULL\n");
		return;
	}

	scnprintf(*name, len, "xring-dmac-%d", chip->dma_id);
}

int xr_dma_suspend(struct device *dev)
{
	struct axi_dma_chip *chip = dev_get_drvdata(dev);

	dev_info(dev, "%s ++\n", __func__);
	dma_smmu_link_down(chip);
	dev_info(dev, "%s --\n", __func__);

	return 0;
}

int xr_dma_resume(struct device *dev)
{
	struct axi_dma_chip *chip = dev_get_drvdata(dev);

	dev_info(dev, "%s ++\n", __func__);
	dma_deassert_crg();
	dma_smmu_link_up(chip);
	dev_info(dev, "%s --\n", __func__);

	return 0;
}
