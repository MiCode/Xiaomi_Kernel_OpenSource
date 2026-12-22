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

#include "../xring_axi_dmac.h"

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
	u64 val;

	val = axi_dma_ioread64(chan->chip, DMAC_CHENREG2);
	if (XR_CHAN_LESS_EQUAL_THAN_8(chan->chip->dw->hdata->nr_channels)) {
		val &= ~(BIT_ULL(chan->id) << DMAC_CHAN_EN_SHIFT);
		val |= BIT_ULL(chan->id) << DMAC_CHAN_EN_WE_SHIFT;
	} else {
		if (XR_CHAN_GREATER_THAN_16(chan->id)) {
			val &= (~((BIT_ULL(chan->id)) << XR_CHAN_17_32_EN2_SHIFT));
			val |= BIT_ULL(chan->id) << XR_CHAN_17_32_EN2_WE_SHIFT;
		} else {
			val &= (~((BIT_ULL(chan->id) << XR_CHAN_1_16_EN2_SHIFT)));
			val |= BIT_ULL(chan->id) << XR_CHAN_1_16_EN2_WE_SHIFT;
		}
	}
	axi_dma_iowrite64(chan->chip, DMAC_CHENREG2, val);
}

void chan_enable(struct axi_dma_chan *chan)
{
	u64 val;

	val = axi_dma_ioread64(chan->chip, DMAC_CHENREG2);
	if (XR_CHAN_LESS_EQUAL_THAN_8(chan->chip->dw->hdata->nr_channels)) {
		val |= BIT_ULL(chan->id) << DMAC_CHAN_EN_SHIFT |
			BIT_ULL(chan->id) << DMAC_CHAN_EN_WE_SHIFT;
	} else {
		if (XR_CHAN_GREATER_THAN_16(chan->id)) {
			val |= BIT_ULL(chan->id) << XR_CHAN_17_32_EN2_SHIFT |
				BIT_ULL(chan->id) << XR_CHAN_17_32_EN2_WE_SHIFT;
		} else {
			val |= BIT_ULL(chan->id) << XR_CHAN_1_16_EN2_SHIFT |
				BIT_ULL(chan->id) << XR_CHAN_1_16_EN2_WE_SHIFT;
		}
	}
	axi_dma_iowrite64(chan->chip, DMAC_CHENREG2, val);

	dev_dbg(chan2dev(chan), "%s, %s, enable OK, DMAC_CHENREG2:0x%016llx\n",
		dma_chan_name(&chan->vc.chan), __func__, val);
}

bool chan_is_hw_enable(struct axi_dma_chan *chan)
{
	u64 val;
	bool result;

	val = axi_dma_ioread64(chan->chip, DMAC_CHENREG2);

	if (XR_CHAN_LESS_EQUAL_THAN_8(chan->chip->dw->hdata->nr_channels)) {
		result = !!(val & (BIT(chan->id) << DMAC_CHAN_EN_SHIFT));
	} else {
		if (XR_CHAN_GREATER_THAN_16(chan->id))
			result = !!(val & (BIT_ULL(chan->id) << XR_CHAN_17_32_EN2_SHIFT));
		else
			result = !!(val & (BIT_ULL(chan->id) << XR_CHAN_1_16_EN2_SHIFT));
	}

	return result;
}

int chan_abort(struct axi_dma_chan *chan)
{
	return 0;
}

void axi_dma_hw_init(struct axi_dma_chip *chip)
{
	int ret;
	u32 i;

	for (i = 0; i < chip->dw->hdata->nr_channels; i++) {
		axi_chan_irq_disable(&chip->dw->chan[i], DWAXIDMAC_IRQ_ALL);
		axi_chan_disable(&chip->dw->chan[i]);
	}
	ret = dma_set_mask_and_coherent(chip->dev, DMA_BIT_MASK(XR_DMA_BIT_MASK_BIT));
	if (ret)
		dev_warn(chip->dev, "Unable to set coherent mask\n");
}

static irqreturn_t dw_axi_dma_interrupt(int irq, void *dev_id)
{
	struct axi_dma_chip *chip = dev_id;
	struct dw_axi_dma *dw = chip->dw;
	struct axi_dma_chan *chan = NULL;

	u32 status, i;

	/* Disable DMAC interrupts. We'll enable them after processing channels */
	axi_dma_irq_disable(chip);

	/* Poll, clear and process every channel interrupt status */
	for (i = 0; i < dw->hdata->nr_channels; i++) {
		chan = &dw->chan[i];
		status = axi_chan_irq_read(chan);
		axi_chan_irq_clear(chan, status);

		if (status & DWAXIDMAC_IRQ_ALL_ERR) {
			axi_chan_handle_err(chan, status);
		} else if (status & DWAXIDMAC_IRQ_DMA_TRF) {
#ifdef CONFIG_DEBUG_FS
			chan->xr_chan_intr_state = status;
			chan->dma_tranfer_done_count++;
#endif

			dev_dbg(chip->dev, "%s %u IRQ status: 0x%08x\n",
				axi_chan_name(chan), i, status);

			axi_chan_block_xfer_complete(chan);
		}
	}

	/* Re-enable interrupts */
	axi_dma_irq_enable(chip);

	return IRQ_HANDLED;
}

void _dma_chan_pause(struct axi_dma_chan *chan)
{
	u64 val;

	if (XR_CHAN_LESS_EQUAL_THAN_8(chan->chip->dw->hdata->nr_channels)) {
		val = axi_dma_ioread32(chan->chip, DMAC_CHENREG2);
		val |= BIT(chan->id) << DMAC_CHAN_SUSP_SHIFT |
			BIT(chan->id) << DMAC_CHAN_SUSP_WE_SHIFT;
		axi_dma_iowrite32(chan->chip, DMAC_CHENREG2, val);
	} else {
		val = axi_dma_ioread64(chan->chip, DMAC_CHSUSPREG);
		if (XR_CHAN_GREATER_THAN_16(chan->id)) {
			val |= BIT_ULL(chan->id) << XR_CHAN_17_32_SUSP2_SHIFT |
				BIT_ULL(chan->id) << XR_CHAN_17_32_SUSP2_WE_SHIFT;
		} else {
			val |= BIT_ULL(chan->id) << XR_CHAN_1_16_SUSP2_SHIFT |
				BIT_ULL(chan->id) << XR_CHAN_1_16_SUSP2_WE_SHIFT;
		}
		axi_dma_iowrite64(chan->chip, DMAC_CHSUSPREG, val);
	}
}

/* Called in chan locked context */
void _axi_chan_resume(struct axi_dma_chan *chan)
{
	u64 val;

	if (XR_CHAN_LESS_EQUAL_THAN_8(chan->chip->dw->hdata->nr_channels)) {
		val = axi_dma_ioread32(chan->chip, DMAC_CHENREG2);
		val &= ~(BIT(chan->id) << DMAC_CHAN_SUSP_SHIFT);
		val |=  (BIT(chan->id) << DMAC_CHAN_SUSP_WE_SHIFT);
		axi_dma_iowrite32(chan->chip, DMAC_CHENREG2, val);
	} else {
		val = axi_dma_ioread64(chan->chip, DMAC_CHSUSPREG);
		if (XR_CHAN_GREATER_THAN_16(chan->id)) {
			val &= (~((BIT_ULL(chan->id)) << XR_CHAN_17_32_SUSP2_SHIFT));
			val |= BIT_ULL(chan->id) << XR_CHAN_17_32_SUSP2_WE_SHIFT;
		} else {
			val &= ~(BIT_ULL(chan->id) << DMAC_CHAN_SUSP2_SHIFT);
			val |=  (BIT_ULL(chan->id) << DMAC_CHAN_SUSP2_WE_SHIFT);
		}
		axi_dma_iowrite64(chan->chip, DMAC_CHSUSPREG, val);
	}

	chan->is_paused = false;
}

struct dma_chan *dma_of_xlate(struct of_phandle_args *dma_spec,
				struct of_dma *ofdma)
{
	struct dw_axi_dma *dw = ofdma->of_dma_data;
	struct axi_dma_chan *chan = NULL;
	struct dma_chan *dchan = NULL;

	dchan = dma_get_any_slave_channel(&dw->dma);
	if (!dchan)
		return NULL;

	chan = dchan_to_axi_dma_chan(dchan);
	chan->hw_handshake_num = dma_spec->args[0];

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

	chan_active = BIT(chan->id) << DMAC_CHAN_EN_SHIFT;

	/* Wait time range 1000-10000 us */
	return readl_poll_timeout_atomic(chan->chip->regs + DMAC_CHENREG2,
		val,
		!(val & chan_active),
		TERMINATE_TIMEOUT_RANGE_MINI,
		TERMINATE_TIMEOUT_RANGE_MAX);
}

bool is_secure_chan(struct axi_dma_chan *chan)
{
	return false;
}

int dma_irq_request(struct platform_device *pdev, struct axi_dma_chip *chip)
{
	int ret = 0;

	chip->irq = platform_get_irq(pdev, 0);
	if (chip->irq < 0)
		return chip->irq;

	ret = devm_request_irq(chip->dev, chip->irq, dw_axi_dma_interrupt,
			IRQF_SHARED, KBUILD_MODNAME, chip);
	if (ret) {
		dev_err(chip->dev, "Failed to request IRQ %d, ret: %d\n",
			chip->irq, ret);
		return ret;
	}

	return 0;
}

int parse_new_feature(struct axi_dma_chip *chip)
{
	return 0;
}

int dma_init(struct platform_device *pdev, struct axi_dma_chip *chip)
{
	if (!chip || !pdev) {
		pr_err("chip or pdev is NULL\n");
		return -EINVAL;
	}

	axi_dma_enable(chip);
	axi_dma_irq_enable(chip);
	axi_dma_hw_init(chip);

	return 0;
}

int dma_exit(struct axi_dma_chip *chip)
{
	u32 i;

	if (!chip) {
		pr_err("chip is NULL\n");
		return -EINVAL;
	}

	axi_dma_irq_disable(chip);
	for (i = 0; i < chip->dw->hdata->nr_channels; i++) {
		axi_chan_disable(&chip->dw->chan[i]);
		axi_chan_irq_disable(&chip->dw->chan[i], DWAXIDMAC_IRQ_ALL);
	}
	axi_dma_disable(chip);

	return 0;
}

int get_crg_clk_rst(struct platform_device *pdev, struct axi_dma_chip *chip)
{
	const char *clk_name = NULL;
	int i;
	int ret = 0;

	if (!chip || !pdev) {
		pr_err("chip or pdev is NULL\n");
		return -EINVAL;
	}

	chip->rst = devm_reset_control_get_exclusive(&pdev->dev, "rst");
	if (IS_ERR(chip->rst)) {
		ret = PTR_ERR(chip->rst);
		dev_err(chip->dev, "Couldn't get reset control: %d\n", ret);
		return ret;
	}

	chip->tpc_rst = devm_reset_control_get_exclusive(&pdev->dev, "tpc_rst");
	if (IS_ERR(chip->tpc_rst)) {
		ret = PTR_ERR(chip->tpc_rst);
		dev_err(chip->dev, "Couldn't get tpc reset control: %d\n", ret);
		return ret;
	}

	ret = reset_control_deassert(chip->rst);
	if (ret < 0) {
		dev_err(chip->dev, "Couldn't deassert rst control: %d\n", ret);
		return ret;
	}

	ret = reset_control_deassert(chip->tpc_rst);
	if (ret < 0) {
		dev_err(chip->dev, "Couldn't deassert tpc_rst control: %d\n", ret);
		return ret;
	}

	for (i = 0; i < XR_DMA_CLK_NUMS; i++) {
		ret = of_property_read_string_index(
					(&pdev->dev)->of_node,
					"clock-names",
					i,
					&clk_name);
		if (ret < 0) {
			dev_err(&pdev->dev, "clock-names get failed.\n");
			return ret;
		}

		if (memcmp(clk_name, XR_PCLK_PREFIX_NAME, XR_PCLK_PREFIX_LEN) == 0) {
			chip->cfgr_clk = devm_clk_get(&pdev->dev, clk_name);
			if (IS_ERR(chip->cfgr_clk)) {
				dev_err(&pdev->dev, "get %s error.", clk_name);
				return PTR_ERR(chip->cfgr_clk);
			}
		} else {
			chip->core_clk = devm_clk_get(&pdev->dev, clk_name);
			if (IS_ERR(chip->core_clk)) {
				dev_err(&pdev->dev, "get %s error.", clk_name);
				return PTR_ERR(chip->core_clk);
			}
		}
	}

	return 0;
}

int dma_deassert_crg(void)
{
	return 0;
}

void dma_debugfs_dentry_name(struct axi_dma_chip *chip, char **name, int len)
{
	if (!name) {
		pr_err("name is NULL\n");
		return;
	}

	scnprintf(*name, len, "xring-dmac");
}

int xr_dma_suspend(struct device *dev)
{
	struct axi_dma_chip *chip = dev_get_drvdata(dev);
	struct dw_axi_dma *dw = NULL;
	struct axi_dma_chan *chan = NULL;
	int i;

	if (!chip) {
		dev_err(dev, "%s: get drvdata failed\n", __func__);
		return -EINVAL;
	}

	dw = chip->dw;

	dev_info(dev, "%s ++\n", __func__);

	axi_dma_irq_disable(chip);
	for (i = 0; i < dw->hdata->nr_channels; i++) {
		chan = &dw->chan[i];
		if (is_secure_chan(chan) == true)
			continue;

		if (unlikely(axi_chan_is_hw_enable(chan))) {
			dev_warn(chan2dev(chan),
				"%s, channel not idle!\n", axi_chan_name(chan));
			axi_chan_disable(&chip->dw->chan[i]);
		}
		axi_chan_irq_disable(&chip->dw->chan[i], DWAXIDMAC_IRQ_ALL);
	}
	axi_dma_disable(chip);

	clk_disable_unprepare(chip->core_clk);
	clk_disable_unprepare(chip->cfgr_clk);

	dev_info(dev, "%s --\n", __func__);

	return 0;
}

int xr_dma_resume(struct device *dev)
{
	struct axi_dma_chip *chip = dev_get_drvdata(dev);
	int ret;
	int i;

	if (!chip) {
		dev_err(dev, "%s: get drvdata failed\n", __func__);
		return -EINVAL;
	}

	dev_info(dev, "%s ++\n", __func__);

	ret = reset_control_deassert(chip->rst);
	if (ret < 0) {
		dev_err(dev, "Couldn't deassert rst control: %d\n", ret);
		return ret;
	}

	ret = reset_control_deassert(chip->tpc_rst);
	if (ret < 0) {
		dev_err(dev, "Couldn't deassert tpc_rst control: %d\n", ret);
		return ret;
	}

	ret = clk_prepare_enable(chip->cfgr_clk);
	if (ret < 0)
		return ret;

	ret = clk_prepare_enable(chip->core_clk);
	if (ret < 0)
		return ret;

	axi_dma_enable(chip);
	axi_dma_irq_enable(chip);
	for (i = 0; i < chip->dw->hdata->nr_channels; i++) {
		axi_chan_irq_disable(&chip->dw->chan[i], DWAXIDMAC_IRQ_ALL);
		axi_chan_disable(&chip->dw->chan[i]);
	}

	dev_info(dev, "%s --\n", __func__);

	return 0;
}

int dma_smmu_link_up(struct axi_dma_chip *chip)
{
	return 0;
}

int dma_smmu_link_down(struct axi_dma_chip *chip)
{
	return 0;
}
