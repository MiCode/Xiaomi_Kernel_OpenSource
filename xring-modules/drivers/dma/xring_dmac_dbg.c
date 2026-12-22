// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * Synopsys DesignWare AXI DMA Controller driver.
 *
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 */

#include "xring_axi_dmac.h"

#define DEBUGFS_CHAN_NAME_LEN		24
#define DEBUGFS_FILE_MASK		0644

#define DEBUG_FS_PRINT_FORMAT(x)	((x) > 0 && !((x) % 8))

#define DEBUG_FS_DMA_WIDTH_TO_BYTE(x)	(1ul << (x))

#ifdef CONFIG_DEBUG_FS
static u64 xr_dma_chan_debugfs_read_reg(struct axi_dma_chan *chan, u32 reg)
{
	u64 val_hi;
	u64 val_lo;

	val_hi = ioread32(XR_TO_HIGH_ADDRESS(chan->chan_regs + reg));
	val_lo = ioread32(chan->chan_regs + reg);
	val_hi = TO_READ_REG_VALUE(val_hi, val_lo);

	return val_hi;
}

static int active_chan_show(struct seq_file *s, void *p)
{
	struct axi_dma_chip *chip = NULL;
	struct dw_axi_dma *dw = NULL;
	struct axi_dma_chan *chan = NULL;
	struct dw_axi_dma_hcfg *hdata = NULL;
	int i;
	int result;

	chip = s->private;
	if (chip != NULL)
		dw = chip->dw;
	else
		return -EINVAL;

	hdata = dw->hdata;

	seq_puts(s, "==================================\n");
	seq_printf(s, "X-Ring AXI DMA channel nums: %u, running chan:\n", hdata->nr_channels);

	for (i = 0; i < hdata->nr_channels; i++) {
		chan = &dw->chan[i];
		if (is_secure_chan(chan) == true)
			continue;

		result = chan_is_hw_enable(chan);
		if (result)
			seq_printf(s, "\tChannel %u is DMA running.\n", chan->id);
	}

	return 0;
}
DEFINE_SHOW_ATTRIBUTE(active_chan);

static int dma_info_show(struct seq_file *s, void *p)
{
	struct axi_dma_chip *chip = NULL;
	struct dw_axi_dma *dw = NULL;
	struct dw_axi_dma_hcfg *hdata = NULL;
	int i;

	chip = s->private;
	if (chip != NULL)
		dw = chip->dw;
	else
		return -EINVAL;

	hdata = dw->hdata;

	seq_puts(s, "===============X-Ring AXI DMA===================\n");
	seq_printf(s, "channel nums:\t %u\n", hdata->nr_channels);

	seq_puts(s, "max block size(Byte):\n\t");
	for (i = 0; i < hdata->nr_channels; i++) {
		if (DEBUG_FS_PRINT_FORMAT(i))
			seq_puts(s, "\n\t");

		seq_printf(s, "0x%x, ", hdata->block_size[i]);
	}

	seq_printf(s, "\nmax data width(byte):\t %lu\n",
			DEBUG_FS_DMA_WIDTH_TO_BYTE(hdata->m_data_width));

	seq_puts(s, "priority(0 Max):\n\t");
	for (i = 0; i < hdata->nr_channels; i++) {
		if (DEBUG_FS_PRINT_FORMAT(i))
			seq_puts(s, "\n\t");

		seq_printf(s, "%u, ", hdata->priority[i]);
	}

#if IS_ENABLED(CONFIG_DMA_SECURE_BYPASS)
	u64 val;

	val = axi_dma_ioread64(chip, DMAC_CFGREG);
	seq_printf(s, "DMAC_CFG_REG:\t 0x%llx\n", val);
	seq_printf(s, "\tDMAC_EN, enable(1)/disable(0):\t %u\n",
			!!(val & BIT(DMAC_CFGREG_DMAC_EN_BitAddressOffset)));

	seq_printf(s, "\tINT_EN, enable(1)/disable(0):\t %u\n",
			!!(val & BIT(DMAC_CFGREG_INT_EN_BitAddressOffset)));

	val = axi_dma_ioread64(chip, DMAC_CHENREG2);
	seq_printf(s, "DMAC_CHENREG2:\t 0x%llx\n", val);
#endif

	return 0;
}
DEFINE_SHOW_ATTRIBUTE(dma_info);

static int chan_info_show(struct seq_file *s, void *p)
{
	struct axi_dma_chan *chan = NULL;

	chan = s->private;
	if (chan == NULL)
		return -EINVAL;

	if (is_secure_chan(chan) == true) {
		seq_puts(s, "secure chan, not support.\n");
		return 0;
	}

	seq_printf(s, "transfer type and flow ctrl(TT_FC): %u\n", chan->config.device_fc);
	seq_printf(s, "\t %u, XRAXIDMAC_TT_FC_MEM_TO_MEM_DMAC\n", DWAXIDMAC_TT_FC_MEM_TO_MEM_DMAC);
	seq_printf(s, "\t %u, XRAXIDMAC_TT_FC_MEM_TO_PER_DMAC\n", DWAXIDMAC_TT_FC_MEM_TO_PER_DMAC);
	seq_printf(s, "\t %u, XRAXIDMAC_TT_FC_PER_TO_MEM_DMAC\n", DWAXIDMAC_TT_FC_PER_TO_MEM_DMAC);

	seq_printf(s, "hw_handshake_num: %u\n", chan->hw_handshake_num);

	seq_printf(s, "direction: %u\n", chan->direction);
	seq_printf(s, "\t %u, DMA_MEM_TO_MEM\n", DMA_MEM_TO_MEM);
	seq_printf(s, "\t %u, DMA_MEM_TO_DEV\n", DMA_MEM_TO_DEV);
	seq_printf(s, "\t %u, DMA_DEV_TO_MEM\n", DMA_DEV_TO_MEM);
	seq_printf(s, "\t %u, DMA_DEV_TO_DEV\n", DMA_DEV_TO_DEV);

	seq_printf(s, "src width: %u\n", chan->config.src_addr_width);
	seq_printf(s, "dst width: %u\n", chan->config.dst_addr_width);
	seq_printf(s, "\t %u, DMA_SLAVE_BUSWIDTH_1_BYTE\n", DMA_SLAVE_BUSWIDTH_1_BYTE);
	seq_printf(s, "\t %u, DMA_SLAVE_BUSWIDTH_2_BYTES\n", DMA_SLAVE_BUSWIDTH_2_BYTES);
	seq_printf(s, "\t %u, DMA_SLAVE_BUSWIDTH_3_BYTES\n", DMA_SLAVE_BUSWIDTH_3_BYTES);
	seq_printf(s, "\t %u, DMA_SLAVE_BUSWIDTH_4_BYTES\n", DMA_SLAVE_BUSWIDTH_4_BYTES);
	seq_printf(s, "\t %u, DMA_SLAVE_BUSWIDTH_8_BYTES\n", DMA_SLAVE_BUSWIDTH_8_BYTES);
	seq_printf(s, "\t %u, DMA_SLAVE_BUSWIDTH_16_BYTES\n", DMA_SLAVE_BUSWIDTH_16_BYTES);
	seq_printf(s, "\t %u, DMA_SLAVE_BUSWIDTH_32_BYTES\n", DMA_SLAVE_BUSWIDTH_32_BYTES);

	seq_printf(s, "src msize: %u\n", chan->src_msize);
	seq_printf(s, "dst msize: %u\n", chan->dst_msize);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_1\n", DWAXIDMAC_BURST_TRANS_LEN_1);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_4\n", DWAXIDMAC_BURST_TRANS_LEN_4);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_8\n", DWAXIDMAC_BURST_TRANS_LEN_8);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_16\n", DWAXIDMAC_BURST_TRANS_LEN_16);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_32\n", DWAXIDMAC_BURST_TRANS_LEN_32);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_64\n", DWAXIDMAC_BURST_TRANS_LEN_64);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_128\n", DWAXIDMAC_BURST_TRANS_LEN_128);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_256\n", DWAXIDMAC_BURST_TRANS_LEN_256);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_512\n", DWAXIDMAC_BURST_TRANS_LEN_512);
	seq_printf(s, "\t %u, DWAXIDMAC_BURST_TRANS_LEN_1024\n", DWAXIDMAC_BURST_TRANS_LEN_1024);

	return 0;
}
DEFINE_SHOW_ATTRIBUTE(chan_info);

static int chan_reg_show(struct seq_file *s, void *p)
{
	struct axi_dma_chan *chan = NULL;
	u32 blk_tfr_size;
	u32 data_left_in_fifo;

	chan = s->private;
	if (chan == NULL)
		return -EINVAL;

	if (is_secure_chan(chan) == true) {
		seq_puts(s, "secure chan, not support.\n");
		return 0;
	}

	seq_printf(s, "CH_CFG:\t 0x%016llx\n", xr_dma_chan_debugfs_read_reg(chan, CH_CFG));
	seq_printf(s, "CH_CTL:\t 0x%016llx\n", xr_dma_chan_debugfs_read_reg(chan, CH_CTL));
	seq_printf(s, "CH_SAR:\t 0x%016llx\n", xr_dma_chan_debugfs_read_reg(chan, CH_SAR));
	seq_printf(s, "CH_DAR:\t 0x%016llx\n", xr_dma_chan_debugfs_read_reg(chan, CH_DAR));
	seq_printf(s, "CH_BLOCK_TS: 0x%llx\n", xr_dma_chan_debugfs_read_reg(chan, CH_BLOCK_TS));

	blk_tfr_size = axi_chan_ioread32(chan, CH_STATUS);
	data_left_in_fifo = axi_chan_ioread32(chan, XR_TO_HIGH_ADDRESS(CH_STATUS));
	seq_printf(s, "CMPLTD_BLK_TFR_SIZE: 0x%lx, DATA_LEFT_IN_FIFO: 0x%lx\n",
			blk_tfr_size & CMPLTD_BLK_TFR_SIZE_MASK,
			data_left_in_fifo & DATA_LEFT_IN_FIFO_MASK);

	return 0;
}
DEFINE_SHOW_ATTRIBUTE(chan_reg);

static int chan_intr_show(struct seq_file *s, void *p)
{
	struct axi_dma_chan *chan = NULL;

	chan = s->private;
	if (chan == NULL)
		return -EINVAL;

	if (is_secure_chan(chan) == true) {
		seq_puts(s, "secure chan, not support.\n");
		return 0;
	}

	seq_printf(s, "Channel %u last interrupt status:\t 0x%08x\n",
			chan->id, chan->xr_chan_intr_state);
	seq_printf(s, "Channel %u current interrupt status:\t 0x%08x\n",
			chan->id, axi_chan_irq_read(chan));
	seq_printf(s, "Block transfer done count:\t %u\n", chan->block_tranfer_done_count);
	seq_printf(s, "DMA transfer done count:\t %u\n", chan->dma_tranfer_done_count);

	return 0;
}
DEFINE_SHOW_ATTRIBUTE(chan_intr);

static int chan_next_desc_show(struct seq_file *s, void *p)
{
	struct axi_dma_chan *chan = NULL;
	struct axi_dma_desc *desc;
	struct axi_dma_hw_desc *hw_desc;
	struct virt_dma_desc *vd;
	int i;
	int desc_count;

	chan = s->private;
	if (chan == NULL)
		return -EINVAL;

	if (is_secure_chan(chan) == true) {
		seq_puts(s, "secure chan, not support.\n");
		return 0;
	}

	vd = vchan_next_desc(&chan->vc);
	if (!vd) {
		seq_puts(s, "Not have next description.\n");
		return -EINVAL;
	}
	desc = vd_to_axi_desc(vd);

	desc_count = atomic_read(&chan->descs_allocated);
	seq_printf(s, "dma transfer description nums: %u\nn", desc_count);
	for (i = 0; i < desc_count; i++) {
		hw_desc = &desc->hw_desc[i];
		seq_printf(s, "==============desc-%u==============\n", i);
		seq_printf(s, "\tSAR: 0x%llx\n", le64_to_cpu(desc->hw_desc->lli->sar));
		seq_printf(s, "\tDAR: 0x%llx\n", le64_to_cpu(desc->hw_desc->lli->dar));
		seq_printf(s, "\tLLP: 0x%llx\n", le64_to_cpu(desc->hw_desc->lli->llp));
		seq_printf(s, "\tBTS: 0x%llx\n", le64_to_cpu(desc->hw_desc->lli->block_ts_lo));
		seq_printf(s, "\tCTL: 0x%x-%x\n",
						le32_to_cpu(desc->hw_desc->lli->ctl_hi),
						le32_to_cpu(desc->hw_desc->lli->ctl_lo));
	}

	return 0;
}
DEFINE_SHOW_ATTRIBUTE(chan_next_desc);

int xr_dma_debugfs_init(struct axi_dma_chip *chip)
{
	struct dentry *xr_chan = NULL;
	struct axi_dma_chan *chan = NULL;
	char dma_dentry_name[DEBUGFS_CHAN_NAME_LEN] = {0};
	char *dentry_name = dma_dentry_name;
	char chan_name[DEBUGFS_CHAN_NAME_LEN] = {0};
	int i;

	/* create dir */
	dma_debugfs_dentry_name(chip, &dentry_name, sizeof(dma_dentry_name));
	chip->dw->xr_dma_dentry = debugfs_create_dir(dma_dentry_name, NULL);

	if (!chip->dw->xr_dma_dentry) {
		pr_err("xring-dmac is NULL");
		return -EINVAL;
	}

	debugfs_create_file("info", DEBUGFS_FILE_MASK,
			chip->dw->xr_dma_dentry, chip, &dma_info_fops);

	debugfs_create_file("active", DEBUGFS_FILE_MASK,
			chip->dw->xr_dma_dentry, chip, &active_chan_fops);

	for (i = 0; i < chip->dw->hdata->nr_channels; i++) {
		chan = &chip->dw->chan[i];

		chan->dma_tranfer_done_count = 0;
		chan->block_tranfer_done_count = 0;
		chan->xr_chan_intr_state = 0;

		scnprintf(chan_name, sizeof(chan_name), "dma-chan-%d", i);
		xr_chan = debugfs_create_dir(chan_name, chip->dw->xr_dma_dentry);
		if (!xr_chan) {
			dev_info(chip->dev, "xring-dmac is NULL");
			return -EINVAL;
		}

		debugfs_create_file("status", DEBUGFS_FILE_MASK,
				xr_chan, chan, &chan_info_fops);
		debugfs_create_file("reg", DEBUGFS_FILE_MASK,
				xr_chan, chan, &chan_reg_fops);
		debugfs_create_file("intr", DEBUGFS_FILE_MASK,
				xr_chan, chan, &chan_intr_fops);
		debugfs_create_file("next-desc", DEBUGFS_FILE_MASK,
				xr_chan, chan, &chan_next_desc_fops);
	}

	return 0;
}

void xr_dma_cleanup_debugfs(struct axi_dma_chip *chip)
{
	debugfs_remove_recursive(chip->dw->xr_dma_dentry);
}
#else
int xr_dma_debugfs_init(struct axi_dma_chip *chip) { return 0; }
void xr_dma_cleanup_debugfs(struct axi_dma_chip *chip) {}
#endif
