// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * Synopsys DesignWare AXI DMA Controller driver.
 *
 * (C) 2017-2018 Synopsys, Inc. (www.synopsys.com)
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include <linux/bitops.h>
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/dmaengine.h>
#include <linux/dmapool.h>
#include <linux/dma-mapping.h>
#include <linux/err.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/iopoll.h>
#include <linux/io-64-nonatomic-lo-hi.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_dma.h>
#include <linux/platform_device.h>
#include <linux/pm_runtime.h>
#include <linux/property.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/reset.h>
#include <linux/version.h>

#include "xring_axi_dmac.h"

static u32 axi_chan_get_xfer_width(struct axi_dma_chan *chan, dma_addr_t src,
				   dma_addr_t dst, size_t len)
{
	u32 max_width = chan->chip->dw->hdata->m_data_width;

	return __ffs(src | dst | len | BIT(max_width));
}

static struct axi_dma_desc *axi_desc_alloc(u32 num)
{
	struct axi_dma_desc *desc = NULL;

	desc = kzalloc(sizeof(*desc), GFP_NOWAIT);
	if (!desc)
		return NULL;

	desc->hw_desc = kcalloc(num, sizeof(*desc->hw_desc), GFP_NOWAIT);
	if (!desc->hw_desc) {
		kfree(desc);
		return NULL;
	}

	return desc;
}

static struct axi_dma_desc *xr_axi_desc_alloc(u32 num, struct axi_dma_chan *chan)
{
	struct axi_dma_desc *desc = NULL;

	desc = kzalloc(sizeof(*desc), GFP_NOWAIT);
	if (!desc)
		return NULL;

	if (chan->is_multi_block == XR_DMA_MULTI_BLOCK_MODE) {
		desc->single_hw_desc = NULL;
		desc->hw_desc = kcalloc(num, sizeof(*desc->hw_desc), GFP_NOWAIT);
		if (!desc->hw_desc) {
			kfree(desc);
			return NULL;
		}
	} else {
		desc->hw_desc = NULL;
		desc->single_hw_desc = kcalloc(num, sizeof(*desc->single_hw_desc), GFP_NOWAIT);
		if (!desc->single_hw_desc) {
			kfree(desc);
			return NULL;
		}
	}

	return desc;
}

static struct axi_dma_lli *axi_desc_get(struct axi_dma_chan *chan,
					dma_addr_t *addr)
{
	struct axi_dma_lli *lli = NULL;
	dma_addr_t phys;

	if (!chan->desc_pool) {
		dev_err(chan2dev(chan), "desc_pool has been released.\n");
		return NULL;
	}

	lli = dma_pool_zalloc(chan->desc_pool, GFP_NOWAIT, &phys);
	if (unlikely(!lli)) {
		dev_err(chan2dev(chan), "%s: not enough descriptors available\n",
			axi_chan_name(chan));
		return NULL;
	}

	atomic_inc(&chan->descs_allocated);
	*addr = phys;

	return lli;
}

static void axi_desc_put(struct axi_dma_desc *desc)
{
	struct axi_dma_chan *chan = NULL;
	int count;
	struct axi_dma_hw_desc *hw_desc = NULL;
	int descs_put = 0;

	if (!desc) {
		pr_err("desc has been free.\n");
		return;
	}

	chan = desc->chan;
	count = atomic_read(&chan->descs_allocated);

	if (desc->hw_desc) {
		for (descs_put = 0; descs_put < count; descs_put++) {
			hw_desc = &desc->hw_desc[descs_put];
			if (!chan->desc_pool) {
				dev_err(chan2dev(chan), "desc_pool has been destroyed.\n");
				break;
			}

			if (!hw_desc->lli) {
				dev_err(chan2dev(chan), "hw_desc->lli has been destroyed.\n");
				break;
			}

			dma_pool_free(chan->desc_pool, hw_desc->lli, hw_desc->llp);
		}

		kfree(desc->hw_desc);
	}

	kfree(desc->single_hw_desc);
	kfree(desc);
	atomic_sub(descs_put, &chan->descs_allocated);
	dev_vdbg(chan2dev(chan), "%s: %d descs put, %d still allocated\n",
		axi_chan_name(chan), descs_put,
		atomic_read(&chan->descs_allocated));
}

static void vchan_desc_put(struct virt_dma_desc *vdesc)
{
	axi_desc_put(vd_to_axi_desc(vdesc));
}

static enum dma_status
dma_chan_tx_status(struct dma_chan *dchan, dma_cookie_t cookie,
		  struct dma_tx_state *txstate)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);
	struct virt_dma_desc *vdesc = NULL;
	enum dma_status status;
	u32 completed_length;
	unsigned long flags;
	u32 completed_blocks;
	size_t bytes = 0;
	u32 length;
	u32 len;
	u32 blk_tfr_size = 0;
	u32 data_left_in_fifo = 0;

	status = dma_cookie_status(dchan, cookie, txstate);
	if (status == DMA_COMPLETE || !txstate)
		return status;

	spin_lock_irqsave(&chan->vc.lock, flags);

	vdesc = vchan_find_desc(&chan->vc, cookie);
	if (vdesc) {
		length = vd_to_axi_desc(vdesc)->length;
		completed_blocks = vd_to_axi_desc(vdesc)->completed_blocks;
		if (chan->is_multi_block == XR_DMA_MULTI_BLOCK_MODE)
			len = vd_to_axi_desc(vdesc)->hw_desc[0].len;
		else
			len = vd_to_axi_desc(vdesc)->single_hw_desc->len;
		completed_length = completed_blocks * len;
		bytes = length - completed_length;

		blk_tfr_size = axi_chan_ioread32(chan, CH_STATUS);
		data_left_in_fifo = axi_chan_ioread32(chan, XR_TO_HIGH_ADDRESS(CH_STATUS));

		blk_tfr_size = blk_tfr_size & CMPLTD_BLK_TFR_SIZE_MASK;
		data_left_in_fifo = data_left_in_fifo & DATA_LEFT_IN_FIFO_MASK;

		/**
		 * When DMA or Source is a Flow controller,
		 * this field is defined in terms of the CHx_CTL.SRC_TR_WIDTH.
		 * dma_slave_buswidth: the width in bytes of the source (RX).
		 */
		if (length == bytes)
			bytes -= chan->config.src_addr_width * blk_tfr_size;

		dev_info(chan2dev(chan), "CMPLTD_BLK_TFR_SIZE: 0x%x, DATA_LEFT_IN_FIFO: 0x%x\n",
				blk_tfr_size, data_left_in_fifo);
	}

	spin_unlock_irqrestore(&chan->vc.lock, flags);
	dma_set_residue(txstate, bytes);

	return status;
}

static void write_desc_llp(struct axi_dma_hw_desc *desc, dma_addr_t adr)
{
	desc->lli->llp = cpu_to_le64(adr);
}

static void write_chan_llp(struct axi_dma_chan *chan, dma_addr_t adr)
{
	axi_chan_iowrite64(chan, CH_LLP, adr);
}

/* Called in chan locked context */
static void axi_chan_block_xfer_start(struct axi_dma_chan *chan,
				      struct axi_dma_desc *first)
{
	u32 priority = chan->chip->dw->hdata->priority[chan->id];
	struct axi_dma_chan_config config = {};
	u32 irq_mask;
	u8 lms = 0; /* Select AXI0 master for LLI fetching */

	if (unlikely(axi_chan_is_hw_enable(chan))) {
		dev_err(chan2dev(chan), "%s is non-idle!\n",
			axi_chan_name(chan));

		return;
	}

	axi_dma_enable(chan->chip);

	if (chan->is_multi_block == XR_DMA_MULTI_BLOCK_MODE) {
		config.dst_multblk_type = DWAXIDMAC_MBLK_TYPE_LL;
		config.src_multblk_type = DWAXIDMAC_MBLK_TYPE_LL;
	} else {
		config.dst_multblk_type = DWAXIDMAC_MBLK_TYPE_CONTIGUOUS;
		config.src_multblk_type = DWAXIDMAC_MBLK_TYPE_CONTIGUOUS;
	}

	config.tt_fc = DWAXIDMAC_TT_FC_MEM_TO_MEM_DMAC;
	config.prior = priority;
	config.hs_sel_dst = DWAXIDMAC_HS_SEL_HW;
	config.hs_sel_src = DWAXIDMAC_HS_SEL_HW;
	switch (chan->direction) {
	case DMA_MEM_TO_DEV:
		config.tt_fc = chan->config.device_fc ?
				DWAXIDMAC_TT_FC_MEM_TO_PER_DST :
				DWAXIDMAC_TT_FC_MEM_TO_PER_DMAC;
		config.dst_per = chan->hw_handshake_num;
		break;
	case DMA_DEV_TO_MEM:
		config.tt_fc = chan->config.device_fc ?
				DWAXIDMAC_TT_FC_PER_TO_MEM_SRC :
				DWAXIDMAC_TT_FC_PER_TO_MEM_DMAC;
		config.src_per = chan->hw_handshake_num;
		break;
	default:
		break;
	}
	axi_chan_config_write(chan, &config);

	dev_dbg(chan2dev(chan), "%s, %s, hw_handshake_num:%u\n",
		axi_chan_name(chan), __func__, chan->hw_handshake_num);

	if (chan->is_multi_block == XR_DMA_MULTI_BLOCK_MODE) {
		write_chan_llp(chan, first->hw_desc[0].llp | lms);
	} else {
		/* src/dst address */
		axi_chan_iowrite64(chan, CH_SAR, first->single_hw_desc->sar);
		axi_chan_iowrite64(chan, CH_DAR, first->single_hw_desc->dar);

		/* block size */
		axi_chan_iowrite32(chan, CH_BLOCK_TS,
			cpu_to_le32(XR_TO_BLOCK_SIZE(first->single_hw_desc->block_ts)));

		axi_chan_iowrite64(chan, CH_CTL, first->single_hw_desc->ctl);
	}

	irq_mask = DWAXIDMAC_IRQ_DMA_TRF | DWAXIDMAC_IRQ_ALL_ERR;
	axi_chan_irq_sig_set(chan, irq_mask);

	/* Generate 'suspend, abort' status but don't generate interrupt */
	irq_mask |= DWAXIDMAC_IRQ_SUSPENDED;
#if IS_ENABLED(CONFIG_XRING_DMA_PERIPHERAL)
	irq_mask |= DWAXIDMAC_IRQ_ABORTED;
#endif
	axi_chan_irq_set(chan, irq_mask);

	axi_chan_enable(chan);
}

static void axi_chan_start_first_queued(struct axi_dma_chan *chan)
{
	struct axi_dma_desc *desc = NULL;
	struct virt_dma_desc *vd = NULL;

	vd = vchan_next_desc(&chan->vc);
	if (!vd)
		return;

	desc = vd_to_axi_desc(vd);

	dev_vdbg(chan2dev(chan), "%s: started %u\n", axi_chan_name(chan),
		vd->tx.cookie);

	axi_chan_block_xfer_start(chan, desc);
}

static void dma_chan_issue_pending(struct dma_chan *dchan)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);
	unsigned long flags;

	spin_lock_irqsave(&chan->vc.lock, flags);
	if (vchan_issue_pending(&chan->vc))
		axi_chan_start_first_queued(chan);
	spin_unlock_irqrestore(&chan->vc.lock, flags);
}

static void dw_axi_dma_synchronize(struct dma_chan *dchan)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);

	vchan_synchronize(&chan->vc);
}

static int dma_chan_alloc_chan_resources(struct dma_chan *dchan)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);

	if (is_secure_chan(chan) == true) {
		dev_err(chan->chip->dev, "secure chan %d, not support.\n", chan->id);
		return -EPERM;
	}

	/* ASSERT: channel is idle */
	if (axi_chan_is_hw_enable(chan)) {
		dev_err(chan2dev(chan), "%s is non-idle!\n",
			axi_chan_name(chan));
		return -EBUSY;
	}

	/* LLI address must be aligned to a 64-byte boundary */
	chan->desc_pool = dma_pool_create(dev_name(chan2dev(chan)),
					  chan->chip->dev,
					  sizeof(struct axi_dma_lli),
					  XR_LLI_DMA_POOL_ALIGN,
					  XR_LLI_DMA_POOL_BOUNDARY);
	if (!chan->desc_pool) {
		dev_err(chan2dev(chan), "No memory for descriptors\n");
		return -ENOMEM;
	}

#if IS_ENABLED(CONFIG_XRING_DMA_PERIPHERAL)
	chan->force_abort = DMA_CHAN_DISABLE_DEF;
#endif
	chan->src_msize = DWAXIDMAC_BURST_TRANS_LEN_16;
	chan->dst_msize = DWAXIDMAC_BURST_TRANS_LEN_16;
	dev_info(dchan2dev(dchan), "%s: allocating\n", axi_chan_name(chan));

	return 0;
}

static void dma_chan_free_chan_resources(struct dma_chan *dchan)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);

	/* ASSERT: channel is idle */
	if (axi_chan_is_hw_enable(chan))
		dev_err(dchan2dev(dchan), "%s is non-idle!\n",
			axi_chan_name(chan));

	axi_chan_disable(chan);
	axi_chan_irq_disable(chan, DWAXIDMAC_IRQ_ALL);

	vchan_free_chan_resources(&chan->vc);

	dma_pool_destroy(chan->desc_pool);
	chan->desc_pool = NULL;
	dev_info(dchan2dev(dchan),
		 "%s: free resources, descriptor still allocated: %u\n",
		 axi_chan_name(chan), atomic_read(&chan->descs_allocated));
}

/*
 * If DW_axi_dmac sees CHx_CTL.ShadowReg_Or_LLI_Last bit of the fetched LLI
 * as 1, it understands that the current block is the final block in the
 * transfer and completes the DMA transfer operation at the end of current
 * block transfer.
 */
static void set_desc_last(struct axi_dma_hw_desc *desc)
{
	u32 val;

	val = le32_to_cpu(desc->lli->ctl_hi);
	val |= CH_CTL_H_LLI_LAST;
	desc->lli->ctl_hi = cpu_to_le32(val);
}

static void write_desc_sar(struct axi_dma_hw_desc *desc, dma_addr_t adr)
{
	desc->lli->sar = cpu_to_le64(adr);
}

static void write_desc_dar(struct axi_dma_hw_desc *desc, dma_addr_t adr)
{
	desc->lli->dar = cpu_to_le64(adr);
}

static void set_desc_src_master(struct axi_dma_hw_desc *desc)
{
	u32 val;

	/* Select AXI0 for source master */
	val = le32_to_cpu(desc->lli->ctl_lo);
	val &= ~CH_CTL_L_SRC_MAST;
	desc->lli->ctl_lo = cpu_to_le32(val);
}

static void set_desc_dest_master(struct axi_dma_hw_desc *hw_desc,
				 struct axi_dma_desc *desc)
{
	u32 val;

	/* Select AXI1 for source master if available */
	val = le32_to_cpu(hw_desc->lli->ctl_lo);
	if (desc->chan->chip->dw->hdata->nr_masters > 1)
		val |= CH_CTL_L_DST_MAST;
	else
		val &= ~CH_CTL_L_DST_MAST;

	hw_desc->lli->ctl_lo = cpu_to_le32(val);
}

static int dw_axi_dma_set_hw_desc(struct axi_dma_chan *chan,
				  struct axi_dma_hw_desc *hw_desc,
				  dma_addr_t mem_addr, size_t len)
{
	u32 data_width = BIT(chan->chip->dw->hdata->m_data_width);
	u32 reg_width;
	u32 mem_width;
	dma_addr_t device_addr;
	size_t axi_block_ts;
	size_t block_ts;
	u32 ctllo;
	u32 ctlhi;

	axi_block_ts = chan->chip->dw->hdata->block_size[chan->id];

	mem_width = __ffs(data_width | mem_addr | len);
	if (mem_width > DWAXIDMAC_TRANS_WIDTH_32)
		mem_width = DWAXIDMAC_TRANS_WIDTH_32;

	dev_dbg(chan2dev(chan), "%s, mem_width:0x%08x\n",
		axi_chan_name(chan), mem_width);

	if (!IS_ALIGNED(mem_addr, BIT(mem_width))) {
		dev_err(chan->chip->dev, "invalid buffer alignment\n");
		return -EINVAL;
	}

	switch (chan->direction) {
	case DMA_MEM_TO_DEV:
		if (chan->config.dst_addr_width == 0)
			return -EINVAL;

		reg_width = __ffs(chan->config.dst_addr_width);
		device_addr = chan->config.dst_addr;
		ctllo = reg_width << CH_CTL_L_DST_WIDTH_POS |
			mem_width << CH_CTL_L_SRC_WIDTH_POS |
			DWAXIDMAC_CH_CTL_L_NOINC << CH_CTL_L_DST_INC_POS |
			DWAXIDMAC_CH_CTL_L_INC << CH_CTL_L_SRC_INC_POS;
		block_ts = len >> mem_width;
		break;
	case DMA_DEV_TO_MEM:
		if (chan->config.src_addr_width == 0)
			return -EINVAL;

		reg_width = __ffs(chan->config.src_addr_width);
		device_addr = chan->config.src_addr;
		ctllo = reg_width << CH_CTL_L_SRC_WIDTH_POS |
			mem_width << CH_CTL_L_DST_WIDTH_POS |
			DWAXIDMAC_CH_CTL_L_INC << CH_CTL_L_DST_INC_POS |
			DWAXIDMAC_CH_CTL_L_NOINC << CH_CTL_L_SRC_INC_POS;
		block_ts = len >> reg_width;
		break;
	default:
		return -EINVAL;
	}

	dev_dbg(chan2dev(chan), "%s, consumer reg_width:0x%08x\n",
		axi_chan_name(chan), reg_width);

	dev_dbg(chan2dev(chan), "%s, item block size:0x%08zx\n",
		axi_chan_name(chan), block_ts);

	if (block_ts > axi_block_ts)
		return -EINVAL;

	hw_desc->lli = axi_desc_get(chan, &hw_desc->llp);
	if (unlikely(!hw_desc->lli))
		return -ENOMEM;

	ctlhi = CH_CTL_H_LLI_VALID;

	hw_desc->lli->ctl_hi = cpu_to_le32(ctlhi);

	if (chan->direction == DMA_MEM_TO_DEV) {
		write_desc_sar(hw_desc, mem_addr);
		write_desc_dar(hw_desc, device_addr);
	} else {
		write_desc_sar(hw_desc, device_addr);
		write_desc_dar(hw_desc, mem_addr);
	}

	dev_dbg(chan2dev(chan), "%s, mem_addr:0x%llx, device_addr:0x%llx\n",
		axi_chan_name(chan), mem_addr, device_addr);

	hw_desc->lli->block_ts_lo = cpu_to_le32(XR_TO_BLOCK_SIZE(block_ts));

	ctllo |= chan->dst_msize << CH_CTL_L_DST_MSIZE_POS |
		 chan->src_msize << CH_CTL_L_SRC_MSIZE_POS;
	hw_desc->lli->ctl_lo = cpu_to_le32(ctllo);

	set_desc_src_master(hw_desc);

	hw_desc->len = len;

	dev_dbg(chan2dev(chan), "%s, CTL-H:0x%08x, CTL-L:0x%08x\n\n",
		axi_chan_name(chan), hw_desc->lli->ctl_hi, hw_desc->lli->ctl_lo);

	return 0;
}

static int xr_axi_dma_set_single_hw_desc(struct axi_dma_chan *chan,
				struct xr_dma_single_hw_desc *single_hw_desc,
				dma_addr_t mem_addr, size_t len)
{
	u32 data_width = BIT(chan->chip->dw->hdata->m_data_width);
	u32 reg_width;
	u32 mem_width;
	dma_addr_t device_addr;
	size_t axi_block_ts;
	size_t block_ts;
	u32 ctllo = 0;

	axi_block_ts = chan->chip->dw->hdata->block_size[chan->id];

	mem_width = __ffs(data_width | mem_addr | len);
	if (mem_width > DWAXIDMAC_TRANS_WIDTH_32)
		mem_width = DWAXIDMAC_TRANS_WIDTH_32;

	dev_dbg(chan2dev(chan), "%s, mem_width:0x%08x\n",
		axi_chan_name(chan), mem_width);

	if (!IS_ALIGNED(mem_addr, BIT(mem_width))) {
		dev_err(chan->chip->dev, "invalid buffer alignment\n");
		return -EINVAL;
	}

	ctllo &= ~CH_CTL_L_SRC_MAST;
	ctllo &= ~CH_CTL_L_DST_MAST;

	switch (chan->direction) {
	case DMA_MEM_TO_DEV:
		if (chan->config.dst_addr_width == 0)
			return -EINVAL;

		reg_width = __ffs(chan->config.dst_addr_width);
		device_addr = chan->config.dst_addr;
		ctllo = reg_width << CH_CTL_L_DST_WIDTH_POS |
			mem_width << CH_CTL_L_SRC_WIDTH_POS |
			DWAXIDMAC_CH_CTL_L_NOINC << CH_CTL_L_DST_INC_POS |
			DWAXIDMAC_CH_CTL_L_INC << CH_CTL_L_SRC_INC_POS;
		block_ts = len >> mem_width;
		break;
	case DMA_DEV_TO_MEM:
		if (chan->config.src_addr_width == 0)
			return -EINVAL;

		reg_width = __ffs(chan->config.src_addr_width);
		device_addr = chan->config.src_addr;
		ctllo = reg_width << CH_CTL_L_SRC_WIDTH_POS |
			mem_width << CH_CTL_L_DST_WIDTH_POS |
			DWAXIDMAC_CH_CTL_L_INC << CH_CTL_L_DST_INC_POS |
			DWAXIDMAC_CH_CTL_L_NOINC << CH_CTL_L_SRC_INC_POS;
		block_ts = len >> reg_width;
		break;
	default:
		return -EINVAL;
	}

	dev_dbg(chan2dev(chan), "%s, consumer reg_width:0x%08x\n",
		axi_chan_name(chan), reg_width);

	dev_dbg(chan2dev(chan), "%s, item block size:0x%08zx\n",
		axi_chan_name(chan), block_ts);

	if (block_ts > axi_block_ts)
		return -EINVAL;

	single_hw_desc->block_ts = block_ts;

	ctllo |= chan->dst_msize << CH_CTL_L_DST_MSIZE_POS |
		 chan->src_msize << CH_CTL_L_SRC_MSIZE_POS;

	single_hw_desc->ctl = cpu_to_le32(ctllo);

	if (chan->direction == DMA_MEM_TO_DEV) {
		single_hw_desc->sar = mem_addr;
		single_hw_desc->dar = device_addr;
	} else {
		single_hw_desc->sar = device_addr;
		single_hw_desc->dar = mem_addr;
	}

	dev_dbg(chan2dev(chan), "%s, mem_addr:0x%llx, device_addr:0x%llx\n",
		axi_chan_name(chan), mem_addr, device_addr);

	dev_dbg(chan2dev(chan), "%s, CTL:0x%016llx\n",
		axi_chan_name(chan), single_hw_desc->ctl);

	return 0;
}

static size_t calculate_block_len(struct axi_dma_chan *chan,
				  dma_addr_t dma_addr, size_t buf_len,
				  enum dma_transfer_direction direction)
{
	u32 data_width;
	u32 reg_width;
	u32 mem_width;
	size_t axi_block_ts;
	size_t block_len;

	axi_block_ts = chan->chip->dw->hdata->block_size[chan->id];

	switch (direction) {
	case DMA_MEM_TO_DEV:
		data_width = BIT(chan->chip->dw->hdata->m_data_width);
		mem_width = __ffs(data_width | dma_addr | buf_len);
		if (mem_width > DWAXIDMAC_TRANS_WIDTH_32)
			mem_width = DWAXIDMAC_TRANS_WIDTH_32;

		block_len = axi_block_ts << mem_width;
		break;
	case DMA_DEV_TO_MEM:
		if (chan->config.src_addr_width == 0) {
			block_len = 0;
		} else {
			reg_width = __ffs(chan->config.src_addr_width);
			block_len = axi_block_ts << reg_width;
		}
		break;
	default:
		block_len = 0;
		break;
	}

	dev_dbg(chan2dev(chan), "%s, axi_block_len, dts:0x%x, calculate(bts*width):0x%zx\n",
		axi_chan_name(chan),
		chan->chip->dw->hdata->block_size[chan->id],
		block_len);

	return block_len;
}

static struct dma_async_tx_descriptor *
dw_axi_dma_chan_prep_cyclic(struct dma_chan *dchan, dma_addr_t dma_addr,
			    size_t buf_len, size_t period_len,
			    enum dma_transfer_direction direction,
			    unsigned long flags)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);
	struct axi_dma_hw_desc *hw_desc = NULL;
	struct axi_dma_desc *desc = NULL;
	dma_addr_t src_addr = dma_addr;
	u32 num_periods;
	u32 num_segments;
	size_t axi_block_len;
	u32 total_segments;
	u32 segment_len;
	unsigned int i;
	int status;
	u64 llp = 0;
	u8 lms = 0; /* Select AXI0 master for LLI fetching */

	num_periods = buf_len / period_len;

	axi_block_len = calculate_block_len(chan, dma_addr, buf_len, direction);
	if (axi_block_len == 0)
		return NULL;

	chan->is_multi_block = XR_DMA_MULTI_BLOCK_MODE;

	num_segments = DIV_ROUND_UP(period_len, axi_block_len);
	segment_len = DIV_ROUND_UP(period_len, num_segments);

	total_segments = num_periods * num_segments;

	desc = axi_desc_alloc(total_segments);
	if (unlikely(!desc))
		goto err_desc_get;

	chan->direction = direction;
	desc->chan = chan;
	chan->cyclic = true;
	desc->length = 0;
	desc->period_len = period_len;

	for (i = 0; i < total_segments; i++) {
		hw_desc = &desc->hw_desc[i];

		status = dw_axi_dma_set_hw_desc(chan, hw_desc, src_addr,
						segment_len);
		if (status < 0)
			goto err_desc_get;

		desc->length += hw_desc->len;
		/* Set end-of-link to the linked descriptor, so that cyclic
		 * callback function can be triggered during interrupt.
		 */
		set_desc_last(hw_desc);

		src_addr += segment_len;
	}

	llp = desc->hw_desc[0].llp;

	/* Managed transfer list */
	do {
		hw_desc = &desc->hw_desc[--total_segments];
		write_desc_llp(hw_desc, llp | lms);
		llp = hw_desc->llp;
	} while (total_segments);

	return vchan_tx_prep(&chan->vc, &desc->vd, flags);

err_desc_get:
	if (desc)
		axi_desc_put(desc);

	return NULL;
}

static struct dma_async_tx_descriptor *
dw_axi_dma_chan_prep_slave_sg(struct dma_chan *dchan, struct scatterlist *sgl,
			      unsigned int sg_len,
			      enum dma_transfer_direction direction,
			      unsigned long flags, void *context)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);
	struct axi_dma_hw_desc *hw_desc = NULL;
	struct axi_dma_desc *desc = NULL;
	u32 num_segments;
	u32 segment_len;
	unsigned int loop = 0;
	struct scatterlist *sg = NULL;
	size_t axi_block_len;  /* item size, block * width */
	u32 len;
	u32 num_sgs = 0;
	unsigned int i;
	dma_addr_t mem;
	int status;
	u64 llp = 0;
	u8 lms = 0; /* Select AXI0 master for LLI fetching */

	if (unlikely(!is_slave_direction(direction) || !sg_len))
		return NULL;

	mem = sg_dma_address(sgl);
	len = sg_dma_len(sgl);

	axi_block_len = calculate_block_len(chan, mem, len, direction);
	if (axi_block_len == 0)
		return NULL;

	for_each_sg(sgl, sg, sg_len, i)
		num_sgs += DIV_ROUND_UP(sg_dma_len(sg), axi_block_len);

	chan->is_multi_block = XR_DMA_MULTI_BLOCK_MODE;
	/**
	 * If the number of sg list members is 1 and
	 * the data to be moved is less than (block size * width),
	 * that is, the number of data transmission descriptors to be constructed is 1,
	 * use contiguous to contiguous mode.
	 */
	if ((sg_len == 1) && (num_sgs == 1) && (len < axi_block_len))
		chan->is_multi_block = !XR_DMA_MULTI_BLOCK_MODE;

	desc = xr_axi_desc_alloc(num_sgs, chan);
	if (unlikely(!desc))
		goto err_desc_get;

	chan->direction = direction;
	desc->chan = chan;

	if (chan->is_multi_block != XR_DMA_MULTI_BLOCK_MODE) {
		num_segments = DIV_ROUND_UP(len, axi_block_len);
		segment_len = DIV_ROUND_UP(len, num_segments);

		dev_dbg(chan2dev(chan),
			"%s, %u, sg_dma_address(sg):0x%llx, sg_dma_len(sg):0x%x\n",
			axi_chan_name(chan), i, mem, len);
		dev_dbg(chan2dev(chan),
			"%s, %u, num_segments:0x%x, segment_len:0x%x\n",
			axi_chan_name(chan), i, num_segments, segment_len);

		status = xr_axi_dma_set_single_hw_desc(chan,
				desc->single_hw_desc, mem, segment_len);
		if (status < 0)
			goto err_desc_get;

		desc->length = segment_len;
		desc->single_hw_desc->len = segment_len;

		return vchan_tx_prep(&chan->vc, &desc->vd, flags);
	}

	desc->length = 0;
	chan->direction = direction;

	for_each_sg(sgl, sg, sg_len, i) {
		mem = sg_dma_address(sg);
		len = sg_dma_len(sg);
		num_segments = DIV_ROUND_UP(sg_dma_len(sg), axi_block_len);
		segment_len = DIV_ROUND_UP(sg_dma_len(sg), num_segments);

		dev_dbg(chan2dev(chan), "%s, %u, sg_dma_address(sg):0x%llx, sg_dma_len(sg):0x%x\n",
			axi_chan_name(chan), i, mem, len);
		dev_dbg(chan2dev(chan), "%s, %u, num_segments:0x%x, segment_len:0x%x\n",
			axi_chan_name(chan), i, num_segments, segment_len);

		do {
			hw_desc = &desc->hw_desc[loop++];
			status = dw_axi_dma_set_hw_desc(chan, hw_desc, mem, segment_len);
			if (status < 0)
				goto err_desc_get;

			desc->length += hw_desc->len;
			len -= segment_len;
			mem += segment_len;
		} while (len >= segment_len);
	}

	/* Set end-of-link to the last link descriptor of list */
	set_desc_last(&desc->hw_desc[num_sgs - 1]);

	/* Managed transfer list */
	do {
		hw_desc = &desc->hw_desc[--num_sgs];
		write_desc_llp(hw_desc, llp | lms);
		llp = hw_desc->llp;
	} while (num_sgs);

	return vchan_tx_prep(&chan->vc, &desc->vd, flags);

err_desc_get:
	if (desc)
		axi_desc_put(desc);

	return NULL;
}

static struct dma_async_tx_descriptor *
dma_chan_prep_dma_memcpy(struct dma_chan *dchan, dma_addr_t dst_adr,
			 dma_addr_t src_adr, size_t len, unsigned long flags)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);
	size_t block_ts;
	size_t max_block_ts;
	size_t xfer_len;
	size_t item_size;
	struct axi_dma_hw_desc *hw_desc = NULL;
	struct axi_dma_desc *desc = NULL;
	u32 xfer_width;
	u32 reg = 0;
	u32 num;
	u64 llp = 0;
	u8 lms = 0; /* Select AXI0 master for LLI fetching */

	dev_dbg(chan2dev(chan), "%s: memcpy: src: %pad dst: %pad length: %zd flags: %#lx",
		axi_chan_name(chan), &src_adr, &dst_adr, len, flags);

	max_block_ts = chan->chip->dw->hdata->block_size[chan->id];
	xfer_width = axi_chan_get_xfer_width(chan, src_adr, dst_adr, len);

	if (!IS_ALIGNED(dst_adr, BIT_ULL(xfer_width))) {
		dev_err(chan->chip->dev, "dst, invalid buffer alignment\n");
		return NULL;
	}

	if (!IS_ALIGNED(src_adr, BIT_ULL(xfer_width))) {
		dev_err(chan->chip->dev, "src, invalid buffer alignment\n");
		return NULL;
	}

	chan->direction = DMA_MEM_TO_MEM;
	chan->is_multi_block = XR_DMA_MULTI_BLOCK_MODE;

	item_size = max_block_ts << xfer_width;
	if (len < item_size)
		chan->is_multi_block = !XR_DMA_MULTI_BLOCK_MODE;

	num = DIV_ROUND_UP(len, item_size);
	desc = xr_axi_desc_alloc(num, chan);
	if (unlikely(!desc))
		goto err_desc_get;

	desc->chan = chan;
	if (len < item_size) {
		desc->single_hw_desc->sar = src_adr;
		desc->single_hw_desc->dar = dst_adr;

		desc->single_hw_desc->block_ts = len >> xfer_width;

		reg = (chan->dst_msize << CH_CTL_L_DST_MSIZE_POS |
		       chan->src_msize << CH_CTL_L_SRC_MSIZE_POS |
		       xfer_width << CH_CTL_L_DST_WIDTH_POS |
		       xfer_width << CH_CTL_L_SRC_WIDTH_POS |
		       DWAXIDMAC_CH_CTL_L_INC << CH_CTL_L_DST_INC_POS |
		       DWAXIDMAC_CH_CTL_L_INC << CH_CTL_L_SRC_INC_POS);
		reg &= ~CH_CTL_L_SRC_MAST;
		reg &= ~CH_CTL_L_DST_MAST;
		desc->single_hw_desc->ctl = cpu_to_le32(reg);

		desc->single_hw_desc->len = len;
		desc->length = len;

		return vchan_tx_prep(&chan->vc, &desc->vd, flags);
	}

	num = 0;
	desc->length = 0;
	while (len) {
		xfer_len = len;

		hw_desc = &desc->hw_desc[num];
		/*
		 * Take care for the alignment.
		 * Actually source and destination widths can be different, but
		 * make them same to be simpler.
		 */
		xfer_width = axi_chan_get_xfer_width(chan, src_adr, dst_adr, xfer_len);

		/*
		 * block_ts indicates the total number of data of width
		 * to be transferred in a DMA block transfer.
		 * BLOCK_TS register should be set to block_ts - 1
		 */
		block_ts = xfer_len >> xfer_width;
		if (block_ts > max_block_ts) {
			block_ts = max_block_ts;
			xfer_len = max_block_ts << xfer_width;
		}

		hw_desc->lli = axi_desc_get(chan, &hw_desc->llp);
		if (unlikely(!hw_desc->lli))
			goto err_desc_get;

		write_desc_sar(hw_desc, src_adr);
		write_desc_dar(hw_desc, dst_adr);

		hw_desc->lli->block_ts_lo = cpu_to_le32(block_ts - 1);

		reg = CH_CTL_H_LLI_VALID;
		if (chan->chip->dw->hdata->restrict_axi_burst_len) {
			u32 burst_len = chan->chip->dw->hdata->axi_rw_burst_len;

			reg |= (CH_CTL_H_ARLEN_EN |
				burst_len << CH_CTL_H_ARLEN_POS |
				CH_CTL_H_AWLEN_EN |
				burst_len << CH_CTL_H_AWLEN_POS);
		}
		hw_desc->lli->ctl_hi = cpu_to_le32(reg);

		reg = (chan->dst_msize << CH_CTL_L_DST_MSIZE_POS |
		       chan->src_msize << CH_CTL_L_SRC_MSIZE_POS |
		       xfer_width << CH_CTL_L_DST_WIDTH_POS |
		       xfer_width << CH_CTL_L_SRC_WIDTH_POS |
		       DWAXIDMAC_CH_CTL_L_INC << CH_CTL_L_DST_INC_POS |
		       DWAXIDMAC_CH_CTL_L_INC << CH_CTL_L_SRC_INC_POS);
		hw_desc->lli->ctl_lo = cpu_to_le32(reg);

		set_desc_src_master(hw_desc);
		set_desc_dest_master(hw_desc, desc);

		hw_desc->len = xfer_len;
		desc->length += hw_desc->len;
		/* update the length and addresses for the next loop cycle */
		len -= xfer_len;
		dst_adr += xfer_len;
		src_adr += xfer_len;
		num++;
	}

	/* Set end-of-link to the last link descriptor of list */
	set_desc_last(&desc->hw_desc[num - 1]);
	/* Managed transfer list */
	do {
		hw_desc = &desc->hw_desc[--num];
		write_desc_llp(hw_desc, llp | lms);
		llp = hw_desc->llp;
	} while (num);

	return vchan_tx_prep(&chan->vc, &desc->vd, flags);

err_desc_get:
	if (desc)
		axi_desc_put(desc);
	return NULL;
}

static int dw_axi_dma_chan_slave_config(struct dma_chan *dchan,
					struct dma_slave_config *config)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);
	unsigned long flags;

	if (!config) {
		dev_err(chan2dev(chan), "Invalid slave config.\n");
		return -EINVAL;
	}

	spin_lock_irqsave(&chan->vc.lock, flags);
	memcpy(&chan->config, config, sizeof(*config));

#if IS_ENABLED(CONFIG_XRING_DMA_PERIPHERAL)
	struct xr_dma_peripheral_config *periph_config = config->peripheral_config;

	/**
	 * Scenario:
	 * 1. One channel corresponds to multiple handshakes,
	 * with multiple FIFOs with different addresses, modify the handshake request signal.
	 * 2.Terminate API, supporting forced abort of channel.
	 * 3. Support custom TX/RX MSIZE
	 */
	if (periph_config) {
		if (periph_config->dma_per_cfg_flag == USE_DMA_PER_CFG) {
			if (periph_config->per_hw_handshake_flag == DMA_CHAN_CUSTOM_HW_SH)
				chan->hw_handshake_num = periph_config->per_hw_handshake;

			chan->force_abort = periph_config->force_abort;
			if (periph_config->custom_msize_flag == DMA_CHAN_CUSTOM_MSIZE) {
				chan->src_msize = periph_config->src_msize;
				chan->dst_msize = periph_config->dst_msize;
			}
		}
	}
#endif
	spin_unlock_irqrestore(&chan->vc.lock, flags);

	return 0;
}

static void dma_chan_status(struct axi_dma_chan *chan)
{
	u32 blk_tfr_size;
	u32 data_left_in_fifo;

	blk_tfr_size = axi_chan_ioread32(chan, CH_STATUS);
	data_left_in_fifo = axi_chan_ioread32(chan, XR_TO_HIGH_ADDRESS(CH_STATUS));

	dev_err(chan2dev(chan), "CMPLTD_BLK_TFR_SIZE: 0x%lx, DATA_LEFT_IN_FIFO: 0x%lx\n",
			blk_tfr_size & CMPLTD_BLK_TFR_SIZE_MASK,
			data_left_in_fifo & DATA_LEFT_IN_FIFO_MASK);
}

static void axi_chan_dump_lli(struct axi_dma_chan *chan,
			      struct axi_dma_hw_desc *desc)
{
	if (!desc->lli) {
		dev_err(dchan2dev(&chan->vc.chan), "NULL LLI\n");
		return;
	}

	dev_err(dchan2dev(&chan->vc.chan),
		"SAR: 0x%llx DAR: 0x%llx LLP: 0x%llx BTS 0x%x CTL: 0x%x:%08x",
		le64_to_cpu(desc->lli->sar),
		le64_to_cpu(desc->lli->dar),
		le64_to_cpu(desc->lli->llp),
		le32_to_cpu(desc->lli->block_ts_lo),
		le32_to_cpu(desc->lli->ctl_hi),
		le32_to_cpu(desc->lli->ctl_lo));
}

static void axi_chan_list_dump_lli(struct axi_dma_chan *chan,
				   struct axi_dma_desc *desc_head)
{
	int count = atomic_read(&chan->descs_allocated);
	int i;

	if (chan->is_multi_block == XR_DMA_MULTI_BLOCK_MODE) {
		for (i = 0; i < count; i++)
			axi_chan_dump_lli(chan, &desc_head->hw_desc[i]);
	} else {
		dev_info(chan2dev(chan), "ctl: 0x%llx\n", desc_head->single_hw_desc->ctl);
		dev_info(chan2dev(chan), "block_ts: 0x%x\n", desc_head->single_hw_desc->block_ts);
		dev_info(chan2dev(chan), "src_addr: 0x%llx\n", desc_head->single_hw_desc->sar);
		dev_info(chan2dev(chan), "dst_addr: 0x%llx\n", desc_head->single_hw_desc->dar);
	}

	dma_chan_status(chan);
}

void axi_chan_handle_err(struct axi_dma_chan *chan, u32 status)
{
	struct virt_dma_desc *vd = NULL;
	unsigned long flags;

	spin_lock_irqsave(&chan->vc.lock, flags);

	axi_chan_disable(chan);

	/* The bad descriptor currently is in the head of vc list */
	vd = vchan_next_desc(&chan->vc);
	if (!vd) {
		dev_err(chan2dev(chan), "BUG: %s, IRQ with no descriptors, irq: 0x%08x\n",
			axi_chan_name(chan), status);
		dma_chan_status(chan);
		goto out;
	}

	/* Remove the completed descriptor from issued list */
	list_del(&vd->node);

	/* WARN about bad descriptor */
	dev_err(chan2dev(chan),
		"Bad descriptor submitted for %s, cookie: %d, irq: 0x%08x\n",
		axi_chan_name(chan), vd->tx.cookie, status);
	axi_chan_list_dump_lli(chan, vd_to_axi_desc(vd));

	vchan_cookie_complete(vd);

	/* Try to restart the controller */
	axi_chan_start_first_queued(chan);

out:
	spin_unlock_irqrestore(&chan->vc.lock, flags);
}

void axi_chan_block_xfer_complete(struct axi_dma_chan *chan)
{
	int count = atomic_read(&chan->descs_allocated);
	struct axi_dma_hw_desc *hw_desc = NULL;
	struct axi_dma_desc *desc = NULL;
	struct virt_dma_desc *vd = NULL;
	unsigned long flags;
	u64 llp;
	int i;

	spin_lock_irqsave(&chan->vc.lock, flags);
	if (unlikely(axi_chan_is_hw_enable(chan))) {
		dev_warn(chan2dev(chan), "BUG: %s caught DWAXIDMAC_IRQ_DMA_TRF, but channel not idle!\n",
			axi_chan_name(chan));
		axi_chan_disable(chan);
	}

	/* The completed descriptor currently is in the head of vc list */
	vd = vchan_next_desc(&chan->vc);
	if (!vd) {
		dev_err(chan2dev(chan), "BUG: %s, IRQ with no descriptors\n",
			axi_chan_name(chan));
		goto out;
	}

	if (chan->cyclic) {
		desc = vd_to_axi_desc(vd);
		if (desc) {
			llp = lo_hi_readq(chan->chan_regs + CH_LLP);
			for (i = 0; i < count; i++) {
				hw_desc = &desc->hw_desc[i];
				if (hw_desc->llp == llp) {
					axi_chan_irq_clear(chan, hw_desc->lli->status_lo);
					hw_desc->lli->ctl_hi |= CH_CTL_H_LLI_VALID;
					desc->completed_blocks = i;

					if (((hw_desc->len * (i + 1)) % desc->period_len) == 0)
						vchan_cyclic_callback(vd);
					break;
				}
			}

			axi_chan_enable(chan);
		}
	} else {
		/* Remove the completed descriptor from issued list before completing */
		list_del(&vd->node);
		vchan_cookie_complete(vd);

		/* Submit queued descriptors after processing the completed ones */
		axi_chan_start_first_queued(chan);
	}

out:
	spin_unlock_irqrestore(&chan->vc.lock, flags);
}

static int dma_chan_terminate_all(struct dma_chan *dchan)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);
	unsigned long flags;
	int ret;
	LIST_HEAD(head);

	if (is_secure_chan(chan) == true) {
		dev_err(chan->chip->dev, "secure chan %d, not support.\n", chan->id);
		return 0;
	}

#if IS_ENABLED(CONFIG_XRING_DMA_PERIPHERAL)
		if (chan->force_abort == DMA_CHAN_FORCE_ABORT) {
			ret = chan_abort(chan);
			if (ret)
				dev_err(chan->chip->dev, "chan %d not abort, ret = %d.\n", chan->id, ret);
		}
#endif

	axi_chan_disable(chan);

	ret = wait_chan_idle(chan);
	if (ret == -ETIMEDOUT) {
		dev_warn(dchan2dev(dchan),
			"%s failed to stop.\n", axi_chan_name(chan));
		dma_chan_status(chan);
	}

	spin_lock_irqsave(&chan->vc.lock, flags);

	vchan_get_all_descriptors(&chan->vc, &head);

	chan->cyclic = false;
	spin_unlock_irqrestore(&chan->vc.lock, flags);

	vchan_dma_desc_free_list(&chan->vc, &head);

	dev_vdbg(dchan2dev(dchan), "terminated: %s\n", axi_chan_name(chan));

	return 0;
}

static int dma_chan_pause(struct dma_chan *dchan)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);
	unsigned long flags;
	unsigned int timeout = XR_DMA_CHAN_PAUSE_TIMEOUT; /* timeout iterations */

	if (is_secure_chan(chan) == true) {
		dev_err(chan->chip->dev, "secure chan %d, not support.\n", chan->id);
		return 0;
	}

	spin_lock_irqsave(&chan->vc.lock, flags);

	_dma_chan_pause(chan);

	do  {
		if (axi_chan_irq_read(chan) & DWAXIDMAC_IRQ_SUSPENDED)
			break;

		udelay(XR_DMA_CHAN_PAUSE_UDELAY);
	} while (--timeout);

	axi_chan_irq_clear(chan, DWAXIDMAC_IRQ_SUSPENDED);

	chan->is_paused = true;

	spin_unlock_irqrestore(&chan->vc.lock, flags);

	return timeout ? 0 : -EAGAIN;
}

/* Called in chan locked context */
static inline void axi_chan_resume(struct axi_dma_chan *chan)
{
	_axi_chan_resume(chan);
}

static int dma_chan_resume(struct dma_chan *dchan)
{
	struct axi_dma_chan *chan = dchan_to_axi_dma_chan(dchan);
	unsigned long flags;

	if (is_secure_chan(chan) == true) {
		dev_err(chan->chip->dev, "secure chan %d, not support.\n", chan->id);
		return 0;
	}

	spin_lock_irqsave(&chan->vc.lock, flags);

	if (chan->is_paused)
		axi_chan_resume(chan);

	spin_unlock_irqrestore(&chan->vc.lock, flags);

	return 0;
}

static int __maybe_unused axi_dma_runtime_suspend(struct device *dev)
{
	struct axi_dma_chip *chip = dev_get_drvdata(dev);

	axi_dma_irq_disable(chip);
	axi_dma_disable(chip);

	clk_disable_unprepare(chip->core_clk);
	clk_disable_unprepare(chip->cfgr_clk);

	return 0;
}

static int __maybe_unused axi_dma_runtime_resume(struct device *dev)
{
	struct axi_dma_chip *chip = dev_get_drvdata(dev);
	int ret;

	ret = clk_prepare_enable(chip->cfgr_clk);
	if (ret < 0)
		return ret;

	ret = clk_prepare_enable(chip->core_clk);
	if (ret < 0)
		return ret;

	axi_dma_enable(chip);
	axi_dma_irq_enable(chip);

	return ret;
}

static struct dma_chan *dw_axi_dma_of_xlate(struct of_phandle_args *dma_spec,
					    struct of_dma *ofdma)
{
	if (!dma_spec || !ofdma) {
		pr_err("invalid dma spec\n");
		return NULL;
	}

	return dma_of_xlate(dma_spec, ofdma);
}

static int parse_device_properties(struct axi_dma_chip *chip)
{
	struct device *dev = chip->dev;
	u32 tmp;
	u32 carr[DMAC_MAX_CHANNELS];
	int ret;

	ret = device_property_read_u32(dev, "dma-channels", &tmp);
	if (ret) {
		dev_err(dev, "dma-channels not found\n");
		return ret;
	}
	if (tmp == 0 || tmp > DMAC_MAX_CHANNELS) {
		dev_err(dev, "dma-channels invalid\n");
		return -EINVAL;
	}

	chip->dw->hdata->nr_channels = tmp;

	ret = device_property_read_u32(dev, "dma-requests", &chip->dw->hdata->nr_handshake);
	if (ret) {
		dev_err(dev, "dma-requests not found\n");
		return ret;
	}

	ret = device_property_read_u32(dev, "snps,dma-masters", &tmp);
	if (ret) {
		dev_err(dev, "snps,dma-masters not found\n");
		return ret;
	}
	if (tmp == 0 || tmp > DMAC_MAX_MASTERS) {
		dev_err(dev, "snps,dma-masters invalid\n");
		return -EINVAL;
	}

	chip->dw->hdata->nr_masters = tmp;

	ret = device_property_read_u32(dev, "snps,data-width", &tmp);
	if (ret) {
		dev_err(dev, "snps,data-width not found\n");
		return ret;
	}
	if (tmp > DWAXIDMAC_TRANS_WIDTH_MAX) {
		dev_err(dev, "snps,data-width invalid\n");
		return -EINVAL;
	}

	chip->dw->hdata->m_data_width = tmp;

	ret = device_property_read_u32_array(dev, "snps,block-size", carr,
					     chip->dw->hdata->nr_channels);
	if (ret) {
		dev_err(dev, "snps,block-size not found\n");
		return ret;
	}
	for (tmp = 0; tmp < chip->dw->hdata->nr_channels; tmp++) {
		if (carr[tmp] == 0 || carr[tmp] > DMAC_MAX_BLK_SIZE)
			return -EINVAL;

		chip->dw->hdata->block_size[tmp] = carr[tmp];
	}

	ret = device_property_read_u32_array(dev, "snps,priority", carr,
					     chip->dw->hdata->nr_channels);
	if (ret) {
		dev_err(dev, "snps,priority not found\n");
		return ret;
	}
	/* Priority value must be programmed within [0:nr_channels-1] range */
	for (tmp = 0; tmp < chip->dw->hdata->nr_channels; tmp++) {
		if (carr[tmp] >= chip->dw->hdata->nr_channels)
			return -EINVAL;

		chip->dw->hdata->priority[tmp] = carr[tmp];
	}

	ret = parse_new_feature(chip);
	if (ret) {
		dev_err(dev, "parse_new_feature failed.\n");
		return ret;
	}

	return 0;
}

static int dw_probe(struct platform_device *pdev)
{
	struct axi_dma_chip *chip = NULL;
	struct resource *mem = NULL;
	struct dw_axi_dma *dw = NULL;
	struct dw_axi_dma_hcfg *hdata = NULL;
	struct axi_dma_chan *chan = NULL;
	u32 i;
	int ret;

	chip = devm_kzalloc(&pdev->dev, sizeof(*chip), GFP_KERNEL);
	if (!chip)
		return -ENOMEM;

	dw = devm_kzalloc(&pdev->dev, sizeof(*dw), GFP_KERNEL);
	if (!dw)
		return -ENOMEM;

	hdata = devm_kzalloc(&pdev->dev, sizeof(*hdata), GFP_KERNEL);
	if (!hdata)
		return -ENOMEM;

	chip->dw = dw;
	chip->dev = &pdev->dev;
	chip->dw->hdata = hdata;
	raw_spin_lock_init(&chip->dw->lock);

	mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	chip->regs = devm_ioremap_resource(chip->dev, mem);
	if (IS_ERR(chip->regs))
		return PTR_ERR(chip->regs);

	ret = get_crg_clk_rst(pdev, chip);
	if (ret) {
		dev_err(chip->dev, "get_crg_clk_rst failed.\n");
		return ret;
	}

	ret = dma_deassert_crg();
	if (ret)
		return ret;

	ret = parse_device_properties(chip);
	if (ret)
		return ret;

	dw->chan = devm_kcalloc(chip->dev, hdata->nr_channels,
				sizeof(*dw->chan), GFP_KERNEL);
	if (!dw->chan)
		return -ENOMEM;

	ret = dma_irq_request(pdev, chip);
	if (ret < 0)
		return ret;

	INIT_LIST_HEAD(&dw->dma.channels);
	for (i = 0; i < hdata->nr_channels; i++) {
		chan = &dw->chan[i];

		chan->chip = chip;
		chan->id = i;
		chan->chan_regs = chip->regs + i * XRING_CHAN_REG_LEN;
		chan->src_msize = DWAXIDMAC_BURST_TRANS_LEN_16;
		chan->dst_msize = DWAXIDMAC_BURST_TRANS_LEN_16;

		atomic_set(&chan->descs_allocated, 0);

		chan->vc.desc_free = vchan_desc_put;
		vchan_init(&chan->vc, &dw->dma);
	}

	/* Set capabilities */
	dma_cap_set(DMA_MEMCPY, dw->dma.cap_mask);
	dma_cap_set(DMA_SLAVE, dw->dma.cap_mask);
	dma_cap_set(DMA_CYCLIC, dw->dma.cap_mask);

	/* DMA capabilities */
	dw->dma.chancnt = hdata->nr_channels;
	dw->dma.max_burst = hdata->axi_rw_burst_len;
	dw->dma.src_addr_widths = AXI_DMA_BUSWIDTHS;
	dw->dma.dst_addr_widths = AXI_DMA_BUSWIDTHS;
	dw->dma.directions = BIT(DMA_MEM_TO_MEM);
	dw->dma.directions |= BIT(DMA_MEM_TO_DEV) | BIT(DMA_DEV_TO_MEM);
	dw->dma.residue_granularity = DMA_RESIDUE_GRANULARITY_BURST;

	dw->dma.dev = chip->dev;
	dw->dma.device_tx_status = dma_chan_tx_status;
	dw->dma.device_issue_pending = dma_chan_issue_pending;
	dw->dma.device_terminate_all = dma_chan_terminate_all;
	dw->dma.device_pause = dma_chan_pause;
	dw->dma.device_resume = dma_chan_resume;

	dw->dma.device_alloc_chan_resources = dma_chan_alloc_chan_resources;
	dw->dma.device_free_chan_resources = dma_chan_free_chan_resources;

	dw->dma.device_prep_dma_memcpy = dma_chan_prep_dma_memcpy;
	dw->dma.device_synchronize = dw_axi_dma_synchronize;
	dw->dma.device_config = dw_axi_dma_chan_slave_config;
	dw->dma.device_prep_slave_sg = dw_axi_dma_chan_prep_slave_sg;
	dw->dma.device_prep_dma_cyclic = dw_axi_dma_chan_prep_cyclic;

	platform_set_drvdata(pdev, chip);

	ret = clk_prepare_enable(chip->cfgr_clk);
	if (ret < 0)
		return ret;

	ret = clk_prepare_enable(chip->core_clk);
	if (ret < 0)
		return ret;

	ret = dma_init(pdev, chip);
	if (ret < 0)
		return ret;

	ret = dma_smmu_link_up(chip);
	if (ret < 0)
		return ret;

	ret = dma_async_device_register(&dw->dma);
	if (ret)
		return ret;

	/* Register with OF helpers for DMA lookups */
	ret = of_dma_controller_register(pdev->dev.of_node,
					 dw_axi_dma_of_xlate, dw);
	if (ret < 0) {
		dev_warn(&pdev->dev,
			 "Failed to register OF DMA controller, fallback to MEM_TO_MEM mode\n");
		dma_async_device_unregister(&dw->dma);
		return ret;
	}

	xr_dma_debugfs_init(chip);

	dev_info(chip->dev, "DesignWare AXI DMA Controller, %d channels\n",
		 dw->hdata->nr_channels);

	return 0;
}
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int dw_remove(struct platform_device *pdev)
#else
static void dw_remove(struct platform_device *pdev)
#endif
{
	struct axi_dma_chip *chip = platform_get_drvdata(pdev);
	struct dw_axi_dma *dw = chip->dw;
	struct axi_dma_chan *chan = NULL;
	struct axi_dma_chan *_chan = NULL;

	dma_smmu_link_down(chip);
	dma_exit(chip);

	devm_free_irq(chip->dev, chip->irq, chip);

	dma_async_device_unregister(&dw->dma);
	of_dma_controller_free(chip->dev->of_node);

	list_for_each_entry_safe(chan, _chan, &dw->dma.channels,
			vc.chan.device_node) {
		list_del(&chan->vc.chan.device_node);
		tasklet_kill(&chan->vc.task);
	}

	xr_dma_cleanup_debugfs(chip);

	clk_disable_unprepare(chip->core_clk);
	clk_disable_unprepare(chip->cfgr_clk);

	dev_info(chip->dev, "X-Ring AXI DMA Controller driver remove.\n");
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	return 0;
#endif
}

static const struct dev_pm_ops dw_axi_dma_pm_ops = {
	NOIRQ_SYSTEM_SLEEP_PM_OPS(xr_dma_suspend, xr_dma_resume)
	SET_RUNTIME_PM_OPS(axi_dma_runtime_suspend, axi_dma_runtime_resume, NULL)
};

static const struct of_device_id dw_dma_of_id_table[] = {
	{ .compatible = "xring,axi-dma" },
	{}
};
MODULE_DEVICE_TABLE(of, dw_dma_of_id_table);

static struct platform_driver dw_driver = {
	.probe		= dw_probe,
	.remove		= dw_remove,
	.driver = {
		.name	= KBUILD_MODNAME,
		.of_match_table = dw_dma_of_id_table,
		.pm = &dw_axi_dma_pm_ops,
	},
};
module_platform_driver(dw_driver);

MODULE_SOFTDEP("pre: xr_ip_reset");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Synopsys DesignWare AXI DMA Controller platform driver");
MODULE_AUTHOR("Eugeniy Paltsev <Eugeniy.Paltsev@synopsys.com>");
MODULE_AUTHOR("Hu Wei <huwei19@xiaomi.com>");
