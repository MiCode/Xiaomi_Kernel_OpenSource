// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/bitops.h>
#include <linux/completion.h>
#include <linux/err.h>
#include <linux/errno.h>
#include <linux/i3c/master.h>
#include <linux/interrupt.h>
#include <linux/ioport.h>
#include <linux/iopoll.h>
#include <linux/list.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/atomic.h>

#include "dw-i3c-master.h"

#define NBYTE				4
#define NBYTE_MASK			3
#define NRX_WORDS_DIV_BASE		4

#define DEQUEUE_XFER_DELAY_10US		10	/* 10us */
#define DEQUEUE_XFER_TIMEOUT		1000000	/* 1000000us */

static inline struct dw_i3c_master *to_xr_i3c_master(struct i3c_master_controller *master)
{
	return container_of(master, struct dw_i3c_master, base);
}

static int config_dma_tx_data_chan(struct dw_i3c_master *master)
{
	struct xr_external_dma *dma = master->external_dma;
	int ret;

	dma->tx_config.dst_addr = master->data_fifo_addr;
	dma->tx_config.dst_addr_width = DMA_SLAVE_BUSWIDTH_4_BYTES;
	dma->tx_config.direction = DMA_MEM_TO_DEV;
#if IS_ENABLED(CONFIG_XRING_I3C_V2)
	dma->tx_peri_cfg.force_abort = DMA_CHAN_FORCE_ABORT;
	dma->tx_peri_cfg.dma_per_cfg_flag = USE_DMA_PER_CFG;
	dma->tx_config.peripheral_config = &dma->tx_peri_cfg;
	dma->tx_config.peripheral_size = sizeof(dma->tx_peri_cfg);
#endif
	ret = dmaengine_slave_config(dma->tx_chan, &dma->tx_config);

	return ret;
}

static int config_dma_rx_data_chan(struct dw_i3c_master *master)
{
	struct xr_external_dma *dma = master->external_dma;
	int ret;

	dma->rx_config.src_addr = master->data_fifo_addr;
	dma->rx_config.src_addr_width = DMA_SLAVE_BUSWIDTH_4_BYTES;
	dma->rx_config.direction = DMA_DEV_TO_MEM;
#if IS_ENABLED(CONFIG_XRING_I3C_V2)
	dma->rx_peri_cfg.force_abort = DMA_CHAN_FORCE_ABORT;
	dma->rx_peri_cfg.dma_per_cfg_flag = USE_DMA_PER_CFG;
	dma->rx_config.peripheral_config = &dma->rx_peri_cfg;
	dma->rx_config.peripheral_size = sizeof(dma->rx_peri_cfg);
#endif
	ret = dmaengine_slave_config(dma->rx_chan, &dma->rx_config);

	return ret;
}

static int config_dma_cmd_chan(struct dw_i3c_master *master)
{
	struct xr_external_dma *dma = master->external_dma;
	int ret;

	dma->cmd_config.dst_addr = master->cmd_fifo_addr;
	dma->cmd_config.dst_addr_width = DMA_SLAVE_BUSWIDTH_4_BYTES;
	dma->cmd_config.direction = DMA_MEM_TO_DEV;
	ret = dmaengine_slave_config(dma->cmd_chan, &dma->cmd_config);

	return ret;
}

static int config_dma_resp_chan(struct dw_i3c_master *master)
{
	struct xr_external_dma *dma = master->external_dma;
	int ret;

	dma->resp_config.src_addr = master->resp_fifo_addr;
	dma->resp_config.src_addr_width = DMA_SLAVE_BUSWIDTH_4_BYTES;
	dma->resp_config.direction = DMA_DEV_TO_MEM;
	ret = dmaengine_slave_config(dma->resp_chan, &dma->resp_config);

	return ret;
}

int xr_i3c_dma_init(struct dw_i3c_master *master)
{
	struct xr_external_dma *dma = NULL;
	int ret;
	int chan_count;

	if (!master) {
		pr_err("invalid parameter.\n");
		return -EINVAL;
	}

	master->support_dma = false;
	chan_count = of_property_count_strings(master->dev->of_node, "dma-names");
	if (chan_count < 0) {
		dev_warn(master->dev, "not use dma mode, %d\n", chan_count);
		return 0;
	}

	dma = devm_kzalloc(master->dev, sizeof(struct xr_external_dma), GFP_KERNEL);
	if (!dma)
		return -ENOMEM;

	/* assign early so xr_i3c_release_dma can clean up channels on error */
	master->external_dma = dma;

	/* if DMA, IP must support TX and RX */
	dma->tx_chan = dma_request_chan(master->dev, "tx");
	if (IS_ERR(dma->tx_chan)) {
		ret = PTR_ERR(dma->tx_chan);
		dev_warn(master->dev, "can't get the tx channel, ret: %d\n", ret);
		dma->tx_chan = NULL;
		goto i3c_ch_request_error;
	}

	dma->rx_chan = dma_request_chan(master->dev, "rx");
	if (IS_ERR(dma->rx_chan)) {
		ret = PTR_ERR(dma->rx_chan);
		dev_warn(master->dev, "can't get the rx channel, ret: %d\n", ret);
		dma->rx_chan = NULL;
		goto i3c_ch_request_error;
	}

	/* optional */
	dma->cmd_support_dma = true;
	dma->cmd_chan = dma_request_chan(master->dev, "cmd");
	if (IS_ERR(dma->cmd_chan)) {
		ret = PTR_ERR(dma->cmd_chan);
		dev_warn(master->dev, "cmd not support dma, %d\n", ret);
		dma->cmd_chan = NULL;
		dma->cmd_support_dma = false;
	}

	/* optional */
	dma->resp_support_dma = true;
	dma->resp_chan = dma_request_chan(master->dev, "resp");
	if (IS_ERR(dma->resp_chan)) {
		ret = PTR_ERR(dma->resp_chan);
		dev_warn(master->dev, "resp not support dma, %d\n", ret);
		dma->resp_chan = NULL;
		dma->resp_support_dma = false;
	}

	master->support_dma = true;
	init_completion(&master->external_dma->dma_complete);

	ret = dma_set_mask_and_coherent(master->dev, DMA_BIT_MASK(DMA_BIT_MASK_64));
	if (ret) {
		ret = dma_set_mask_and_coherent(master->dev, DMA_BIT_MASK(DMA_BIT_MASK_32));
		if (ret) {
			dev_err(master->dev, "could not set DMA mask\n");
			master->support_dma = false;
		}
	}

	return 0;

i3c_ch_request_error:
	xr_i3c_release_dma(master);

	return ret;
}

void xr_i3c_release_dma(struct dw_i3c_master *master)
{
	struct xr_external_dma *dma = NULL;

	if (!master) {
		pr_err("invalid parameter.\n");
		return;
	}

	if (!master->external_dma)
		return;

	dma = master->external_dma;

	if (dma->tx_chan)
		dma_release_channel(dma->tx_chan);

	if (dma->rx_chan)
		dma_release_channel(dma->rx_chan);

	if (dma->cmd_chan)
		dma_release_channel(dma->cmd_chan);

	if (dma->resp_chan)
		dma_release_channel(dma->resp_chan);

	dma->tx_chan = NULL;
	dma->rx_chan = NULL;
	dma->cmd_chan = NULL;
	dma->resp_chan = NULL;
	master->external_dma = NULL;
}

static void i3c_dma_handle_error(struct dw_i3c_master *master)
{
	u32 status;
	u32 val;

	val = readl(master->regs + DATA_BUFFER_STATUS_LEVEL);
	dev_err(master->dev, "RX_BUF_BLR: 0x%lx, DATA_BUFFER_STATUS_LEVEL_TX: 0x%lx\n",
		RX_BUF_BLR(val), DATA_BUFFER_STATUS_LEVEL_TX(val));

	val = RESET_CTRL_RX_FIFO | RESET_CTRL_TX_FIFO |
		RESET_CTRL_RESP_QUEUE | RESET_CTRL_CMD_QUEUE;
	writel(val, master->regs + RESET_CTRL);

	readl_poll_timeout_atomic(master->regs + RESET_CTRL, status,
		!status, DEQUEUE_XFER_DELAY_10US, DEQUEUE_XFER_TIMEOUT);
}

static int i3c_error_check(struct dw_i3c_master *master, struct xr_external_dma *dma)
{
	u32 nresp;
	u32 resp;
	u32 tid;
	u32 data_len = 0;
	u32 error;
	int ret = 0;
	int i;

	if (!master || !dma) {
		pr_err("invalid parameter.\n");
		return -EINVAL;
	}

	if (dma->using_resp_dma == false) {
		nresp = readl(master->regs + QUEUE_STATUS_LEVEL);
		nresp = QUEUE_STATUS_LEVEL_RESP(nresp);
		for (i = 0; i < nresp; i++) {
			resp = readl(master->regs + RESPONSE_QUEUE_PORT);
			dma->resp_buf[i] = resp;
		}
	} else {
		nresp = dma->resp_len;
	}

	for (i = 0; i < nresp; i++) {
		tid = RESPONSE_PORT_TID(dma->resp_buf[i]);
		data_len += RESPONSE_PORT_DATA_LEN(dma->resp_buf[i]);
		error = RESPONSE_PORT_ERR_STATUS(dma->resp_buf[i]);

		switch (error) {
		case RESPONSE_NO_ERROR:
			break;
		case RESPONSE_ERROR_PARITY:
		case RESPONSE_ERROR_IBA_NACK:
		case RESPONSE_ERROR_TRANSF_ABORT:
		case RESPONSE_ERROR_CRC:
		case RESPONSE_ERROR_FRAME:
			ret = -EIO;
			break;
		case RESPONSE_ERROR_OVER_UNDER_FLOW:
			ret = -ENOSPC;
			break;
		case RESPONSE_ERROR_I2C_W_NACK_ERR:
		case RESPONSE_ERROR_ADDRESS_NACK:
		default:
			ret = -EREMOTEIO;
			break;
		}

		if (ret) {
			dev_warn(master->dev,
				"%u, len: %u, tid: 0x%x, resp: 0x%x, %s, ret: %d\n",
				i, data_len, tid, nresp, !dma->rx_buf ? "tx" : "rx", ret);
		}
	}

	return ret;
}

int i3c_dma_irq_handler(struct dw_i3c_master *master)
{
	if ((master->external_dma->using_tx_dma == true) ||
		(master->external_dma->using_rx_dma == true) ||
		(master->external_dma->using_cmd_dma == true) ||
		(master->external_dma->using_resp_dma == true))
		complete(&master->external_dma->dma_complete);

	return 0;
}

static void tx_callback(void *data)
{
	struct dw_i3c_master *master = (struct dw_i3c_master *)data;
	int cnt;

	cnt = atomic_inc_return(&master->external_dma->complete_cnt);
	if (cnt == master->external_dma->used_dma_cnt)
		complete(&master->external_dma->dma_complete);
}

static void rx_callback(void *data)
{
	struct dw_i3c_master *master = (struct dw_i3c_master *)data;
	int cnt;

	cnt = atomic_inc_return(&master->external_dma->complete_cnt);
	if (cnt == master->external_dma->used_dma_cnt)
		complete(&master->external_dma->dma_complete);
}

static void cmd_callback(void *data)
{
	struct dw_i3c_master *master = (struct dw_i3c_master *)data;
	int cnt;

	cnt = atomic_inc_return(&master->external_dma->complete_cnt);
	if (cnt == master->external_dma->used_dma_cnt)
		complete(&master->external_dma->dma_complete);
}

static void resp_callback(void *data)
{
	struct dw_i3c_master *master = (struct dw_i3c_master *)data;
	int cnt;

	cnt = atomic_inc_return(&master->external_dma->complete_cnt);
	if (cnt == master->external_dma->used_dma_cnt)
		complete(&master->external_dma->dma_complete);
}

static void config_i3c_dma_req_threshold(struct dw_i3c_master *master, int i3c_nxfers)
{
	u32 thld_ctrl;

	thld_ctrl = readl(master->regs + QUEUE_THLD_CTRL);
	thld_ctrl &= ~QUEUE_THLD_CTRL_RESP_BUF_MASK;
	thld_ctrl &= ~CMD_EMPTY_BUF_THLD_MASK;
	thld_ctrl |= QUEUE_THLD_CTRL_RESP_BUF(i3c_nxfers);
	thld_ctrl |= CMD_EMPTY_BUF_THLD(i3c_nxfers);
	writel(thld_ctrl, master->regs + QUEUE_THLD_CTRL);

	thld_ctrl = I3C_DMA_TX_REQ_THLD; /* TX empty */
	thld_ctrl |= I3C_DMA_RX_REQ_THLD; /* RX full */
	thld_ctrl |= I3C_DMA_TX_START_THLD; /* TX start, 1 */
	thld_ctrl |= I3C_DMA_RX_START_THLD; /* RX start, 1 */
	writel(thld_ctrl, master->regs + DATA_BUFFER_THLD_CTRL);

	writel(INTR_ALL, master->regs + INTR_STATUS);
	writel(INTR_ALL, master->regs + INTR_STATUS_EN);
	writel(INTR_TRANSFER_ERR_STAT, master->regs + INTR_SIGNAL_EN);  /* only err intr */
}

static void xr_i3c_dma_enable(struct dw_i3c_master *master, bool enable)
{
	u32 val;

	val = readl(master->regs + DEVICE_CTRL);
	if (enable)
		val |= DEV_DMA_ENABLE;
	else
		val &= ~DEV_DMA_ENABLE;

	writel(val, master->regs + DEVICE_CTRL);
}

static int i3c_dma_alloc_source(struct dw_i3c_master *master,
				struct i3c_priv_xfer *i3c_xfers, int i3c_nxfers)
{
	struct xr_external_dma *dma = master->external_dma;
	u32 nrxwords = 0;
	u32 ntxwords = 0;
	int ret = 0;
	int i;

	for (i = 0; i < i3c_nxfers; i++) {
		if (i3c_xfers[i].rnw)
			nrxwords += DIV_ROUND_UP(i3c_xfers[i].len, NRX_WORDS_DIV_BASE);
		else
			ntxwords += DIV_ROUND_UP(i3c_xfers[i].len, NRX_WORDS_DIV_BASE);
	}

	dma->tx_buf = NULL;
	dma->rx_buf = NULL;
	dma->cmd_buf = NULL;
	dma->resp_buf = NULL;

	dma->tx_len = ntxwords * sizeof(u32);
	if (dma->tx_len) {
		dma->tx_buf = kzalloc(dma->tx_len, GFP_KERNEL);
		if (!dma->tx_buf)
			return -ENOMEM;

		dma->tx_dma_buf_phy = dma_map_single(master->dev,
						(void *)dma->tx_buf,
						dma->tx_len,
						DMA_TO_DEVICE);
		if (dma_mapping_error(master->dev, dma->tx_dma_buf_phy)) {
			dev_err(master->dev, "tx data buf, DMA mapping failed\n");
			goto dma_prepare_error;
		}
	}

	dma->rx_len = nrxwords * sizeof(u32);
	if (dma->rx_len) {
		dma->rx_buf = kzalloc(dma->rx_len, GFP_KERNEL);
		if (!dma->rx_buf) {
			ret = -ENOMEM;
			goto dma_prepare_error;
		}

		dma->rx_dma_buf_phy = dma_map_single(master->dev,
						(void *)dma->rx_buf,
						dma->rx_len,
						DMA_FROM_DEVICE);
		if (dma_mapping_error(master->dev, dma->rx_dma_buf_phy)) {
			dev_err(master->dev, "rx data buf, DMA mapping failed\n");
			goto dma_prepare_error;
		}
	}

	/* every xfers, nxfer == 2 cmds, cmd: hi-lo, 8 bytes */
	dma->cmd_len = XR_DMA_I3C_CMD_NUM(i3c_nxfers);
	if (i3c_nxfers > DMA_CMD_THRESHOLD) {
		dma->cmd_buf = kzalloc(CMD_TO_WORD_BYTES(dma->cmd_len), GFP_KERNEL);
		if (!dma->cmd_buf) {
			ret = -ENOMEM;
			goto dma_prepare_error;
		}

		dma->cmd_dma_buf_phy = dma_map_single(master->dev,
						(void *)dma->cmd_buf,
						dma->cmd_len,
						DMA_TO_DEVICE);
		if (dma_mapping_error(master->dev, dma->cmd_dma_buf_phy)) {
			dev_err(master->dev, "cmd buf, DMA mapping failed\n");
			goto dma_prepare_error;
		}
	} else {
		dma->cmd_buf = dma->cmd_buf_def;
	}

	/* every xfers, resp == nxfer, 8bytes */
	dma->resp_len = i3c_nxfers;
	if (i3c_nxfers > DMA_RESP_THRESHOLD) {
		dma->resp_buf = kzalloc(RESP_TO_WORD_BYTES(dma->resp_len), GFP_KERNEL);
		if (!dma->resp_buf) {
			ret = -ENOMEM;
			goto dma_prepare_error;
		}

		dma->resp_dma_buf_phy = dma_map_single(master->dev,
						(void *)dma->resp_buf,
						dma->resp_len,
						DMA_FROM_DEVICE);
		if (dma_mapping_error(master->dev, dma->resp_dma_buf_phy)) {
			dev_err(master->dev, "resp data buf, DMA mapping failed\n");
			goto dma_prepare_error;
		}
	} else {
		dma->resp_buf = dma->resp_buf_def;
	}

	return 0;

dma_prepare_error:
	i3c_dma_unmap(master);

	return ret;
}

int i3c_dma_unmap(struct dw_i3c_master *master)
{
	struct xr_external_dma *dma = NULL;

	if (!master) {
		pr_err("invalid parameter.\n");
		return -EINVAL;
	}

	if (!master->external_dma) {
		dev_err(master->dev, "this i3c does not support dma.\n");
		return -EINVAL;
	}
	dma = master->external_dma;

	if (dma->tx_buf) {
		dma_unmap_single(master->dev,
				dma->tx_dma_buf_phy,
				dma->tx_len,
				DMA_TO_DEVICE);
		kfree(dma->tx_buf);
		dma->tx_buf = NULL;
	}

	if (dma->rx_buf) {
		dma_unmap_single(master->dev,
				dma->rx_dma_buf_phy,
				dma->rx_len,
				DMA_FROM_DEVICE);
		kfree(dma->rx_buf);
		dma->rx_buf = NULL;
	}

	if (dma->cmd_buf && dma->cmd_buf != dma->cmd_buf_def) {
		if (dma->using_cmd_dma == true)
			dma_unmap_single(master->dev,
					dma->cmd_dma_buf_phy,
					dma->cmd_len,
					DMA_TO_DEVICE);
		kfree(dma->cmd_buf);
		dma->cmd_buf = NULL;
	}

	if (dma->resp_buf && dma->resp_buf != dma->resp_buf_def) {
		if (dma->using_resp_dma == true)
			dma_unmap_single(master->dev,
					dma->resp_dma_buf_phy,
					dma->resp_len,
					DMA_FROM_DEVICE);
		kfree(dma->resp_buf);
		dma->resp_buf = NULL;
	}

	return 0;
}

static void copy_tx_byte(void *dest, const void *src, size_t size)
{
	const size_t chunks = size / NBYTE;
	const size_t remainder = size % NBYTE;
	const uint8_t *src_byte = NULL;
	uint8_t *dest_byte = NULL;

	memcpy(dest, src, chunks * NBYTE);

	if (remainder > 0) {
		src_byte = (const uint8_t *)src + chunks * NBYTE;
		dest_byte = (uint8_t *)dest + chunks * NBYTE;
		memcpy(dest_byte, src_byte, remainder);
	}
}

int xr_i3c_dma_xfers(struct i3c_dev_desc *dev,
				struct i3c_priv_xfer *i3c_xfers,
				int i3c_nxfers)
{
	struct dw_i3c_i2c_dev_data *data = i3c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i3c_dev_get_master(dev);
	struct dw_i3c_master *master = to_xr_i3c_master(m);
	struct xr_external_dma *dma = master->external_dma;
	u32 rx_buf_offset = 0;
	u32 tx_buf_offset = 0;
	int ret = 0;
	int i;
	u8 tmp;
	u32 cmd_lo;
	u32 cmd_hi;
	u32 nrxwords = 0;
	u32 ntxwords = 0;

	if (i3c_nxfers > master->caps.cmdfifodepth) {
		dev_err(master->dev, "cmdfifodepth: %u, invalid i3c_nxfers: %u\n",
			master->caps.cmdfifodepth, i3c_nxfers);
		return -ENOTSUPP;
	}

	ret = i3c_dma_alloc_source(master, i3c_xfers, i3c_nxfers);
	if (ret) {
		dev_err(master->dev, "alloc dma source failed, ret: %d\n", ret);
		return ret;
	}

	dma->tx_msg_idx = 0;
	dma->rx_msg_idx = 0;
	for (i = 0; i < i3c_nxfers; i++) {
		cmd_hi = COMMAND_PORT_ARG_DATA_LEN(i3c_xfers[i].len) |
			COMMAND_PORT_TRANSFER_ARG;

		if (i3c_xfers[i].rnw) {
			cmd_lo = COMMAND_PORT_READ_TRANSFER |
				COMMAND_PORT_SPEED(dev->info.max_read_ds);

			dma->rx_msgs[dma->rx_msg_idx].buf = dma->rx_buf + rx_buf_offset;
			dma->rx_msgs[dma->rx_msg_idx].len = i3c_xfers[i].len;

			sg_dma_address(&dma->rx_sg[dma->rx_msg_idx]) = dma->rx_dma_buf_phy + rx_buf_offset;

			nrxwords = DIV_ROUND_UP(i3c_xfers[i].len, NRX_WORDS_DIV_BASE);
			sg_dma_len(&dma->rx_sg[dma->rx_msg_idx]) = nrxwords;

			dma->rx_msg_idx++;
			rx_buf_offset += I3C_FIFO_WORD_TO_BYTES(nrxwords); /* 4bytes word-aligned */

			dev_info(master->dev, "[R], xfer[%d], rx_msgs[%u], dma addr:0x%llx, xfer buf len:%u\n",
				i, dma->rx_msg_idx, dma->rx_dma_buf_phy, i3c_xfers[i].len);
		} else {
			cmd_lo = COMMAND_PORT_SPEED(dev->info.max_write_ds);

			dma->tx_msgs[dma->tx_msg_idx].buf = dma->tx_buf + tx_buf_offset;
			dma->tx_msgs[dma->tx_msg_idx].len = i3c_xfers[i].len;
			copy_tx_byte(dma->tx_msgs[dma->tx_msg_idx].buf,
					i3c_xfers[i].data.out, i3c_xfers[i].len);

			sg_dma_address(&dma->tx_sg[dma->tx_msg_idx]) = dma->tx_dma_buf_phy + tx_buf_offset;
			ntxwords = DIV_ROUND_UP(i3c_xfers[i].len, NRX_WORDS_DIV_BASE);
			sg_dma_len(&dma->tx_sg[dma->tx_msg_idx]) = ntxwords;

			dma->tx_msg_idx++;
			tx_buf_offset += I3C_FIFO_WORD_TO_BYTES(ntxwords);

			dev_info(master->dev, "[W], xfer[%d], tx_msgs[%u], dma addr:0x%llx, xfer buf len:%u\n",
				i, dma->tx_msg_idx, dma->tx_dma_buf_phy, i3c_xfers[i].len);
		}

		cmd_lo |= COMMAND_PORT_TID(i) |
				(u32)COMMAND_PORT_DEV_INDEX(data->index) |
				COMMAND_PORT_ROC;

		/* last xfer */
		if (i == (i3c_nxfers - 1))
			cmd_lo |= COMMAND_PORT_TOC;

		dma->cmd_buf[XR_DMA_I3C_CMD_HI(i)] = cmd_hi;
		dma->cmd_buf[XR_DMA_I3C_CMD_LO(i)] = cmd_lo;

		dev_info(master->dev, "%u, cmd hi:0x%x, lo:0x%x\n",
			i, dma->cmd_buf[XR_DMA_I3C_CMD_HI(i)], dma->cmd_buf[XR_DMA_I3C_CMD_LO(i)]);
	}

	if (dma->tx_msg_idx)
		dma_sync_single_for_device(master->dev, dma->tx_dma_buf_phy,
			dma->tx_len, DMA_TO_DEVICE);

	if (i3c_nxfers > DMA_CMD_THRESHOLD)
		dma_sync_single_for_device(master->dev, dma->cmd_dma_buf_phy,
			dma->cmd_len, DMA_TO_DEVICE);

	config_i3c_dma_req_threshold(master, i3c_nxfers);

	reinit_completion(&dma->dma_complete);
	atomic_xchg(&dma->complete_cnt, 0);
	dma->used_dma_cnt = 0;
	dma->using_tx_dma = false;
	dma->using_rx_dma = false;
	dma->using_cmd_dma = false;
	dma->using_resp_dma = false;

	if (dma->tx_msg_idx) {
		config_dma_tx_data_chan(master);

		dma->tx_desc = dmaengine_prep_slave_sg(
						dma->tx_chan,
						dma->tx_sg,
						dma->tx_msg_idx,
						DMA_MEM_TO_DEV,
						DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
		if (!dma->tx_desc) {
			dev_err(master->dev, "Not able to get desc for DMA xfer, TX\n");
			goto prepare_dma_failed;
		}
		dma->tx_desc->callback = tx_callback;
		dma->tx_desc->callback_param = (void *)master;

		dma->tx_cookie = dmaengine_submit(dma->tx_desc);
		ret = dma_submit_error(dma->tx_cookie);
		if (ret) {
			dmaengine_terminate_sync(dma->tx_chan);
			dev_err(master->dev, "dmaengine_submit err, TX\n");
			goto prepare_dma_failed;
		}

		dma->using_tx_dma = true;
		dma->used_dma_cnt++;
		dev_info(master->dev, "i3c tx_desc dmaengine_submit OK, using tx dma:[yes]\n");

		dma_async_issue_pending(dma->tx_chan);
	}

	if (i3c_nxfers > DMA_CMD_THRESHOLD && dma->cmd_support_dma) {
		config_dma_cmd_chan(master);

		dma->cmd_desc = dmaengine_prep_slave_single(
						dma->cmd_chan,
						dma->cmd_dma_buf_phy,
						dma->cmd_len,
						DMA_MEM_TO_DEV,
						DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
		if (!dma->cmd_desc) {
			dev_err(master->dev, "Not able to get desc for DMA xfer, CMD\n");
			goto prepare_dma_failed;
		}

		dma->cmd_desc->callback = cmd_callback;
		dma->cmd_desc->callback_param = (void *)master;

		dma->cmd_cookie = dmaengine_submit(dma->cmd_desc);
		ret = dma_submit_error(dma->cmd_cookie);
		if (ret) {
			dmaengine_terminate_sync(dma->cmd_chan);
			dev_err(master->dev, "dmaengine_submit err, CMD\n");
			goto prepare_dma_failed;
		}

		dma->using_cmd_dma = true;
		dma->used_dma_cnt++;
		dev_info(master->dev, "i3c cmd_desc dmaengine_submit OK, CMD using dma:[yes]\n");

		dma_async_issue_pending(dma->cmd_chan);
	} else {
		dev_info(master->dev, "cpu write cmd.\n");
		for (i = 0; i < i3c_nxfers; i++) {
			writel(dma->cmd_buf[XR_DMA_I3C_CMD_HI(i)], master->regs + COMMAND_QUEUE_PORT);
			writel(dma->cmd_buf[XR_DMA_I3C_CMD_LO(i)], master->regs + COMMAND_QUEUE_PORT);
		}
	}

	if (i3c_nxfers > DMA_RESP_THRESHOLD && dma->resp_support_dma) {
		config_dma_resp_chan(master);

		dma->resp_desc = dmaengine_prep_slave_single(
						dma->resp_chan,
						dma->resp_dma_buf_phy,
						dma->resp_len,
						DMA_DEV_TO_MEM,
						DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
		if (!dma->resp_desc) {
			dev_err(master->dev, "Not able to get desc for DMA xfer, RESP\n");
			goto prepare_dma_failed;
		}
		dma->resp_desc->callback = resp_callback;
		dma->resp_desc->callback_param = master;

		dma->resp_cookie = dmaengine_submit(dma->resp_desc);
		ret = dma_submit_error(dma->resp_cookie);
		if (ret) {
			dmaengine_terminate_sync(dma->resp_chan);
			dev_err(master->dev, "dmaengine_submit err, RESP\n");
			goto prepare_dma_failed;
		}

		dma->used_dma_cnt++;
		dma->using_resp_dma = true;
		dev_info(master->dev, "i3c resp_desc dmaengine_submit OK, using resp dma:[yes]\n");

		dma_async_issue_pending(dma->resp_chan);
	}

	if (dma->rx_msg_idx) {
		config_dma_rx_data_chan(master);
		dma->rx_desc = dmaengine_prep_slave_sg(
						dma->rx_chan,
						dma->rx_sg,
						dma->rx_msg_idx,
						DMA_DEV_TO_MEM,
						DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
		if (!dma->rx_desc) {
			dev_err(master->dev, "Not able to get desc for DMA xfer, RX\n");
			goto prepare_dma_failed;
		}
		dma->rx_desc->callback = rx_callback;
		dma->rx_desc->callback_param = master;

		dma->rx_cookie = dmaengine_submit(dma->rx_desc);
		ret = dma_submit_error(dma->rx_cookie);
		if (ret) {
			dmaengine_terminate_sync(dma->rx_chan);
			dev_err(master->dev, "dmaengine_submit err, RX\n");
			goto prepare_dma_failed;
		}

		dma->using_rx_dma = true;
		dma->used_dma_cnt++;
		dev_info(master->dev, "i3c rx_desc dmaengine_submit OK, using rx dma:[yes]\n");

		dma_async_issue_pending(dma->rx_chan);
	}

	xr_i3c_dma_enable(master, true);

	if (!wait_for_completion_timeout(&dma->dma_complete, msecs_to_jiffies(XFER_TIMEOUT))) {
		dev_err(master->dev, "dma transfer timed out\n");
		i3c_error_check(master, dma);
		i3c_generic_scl_recovery(master);
		ret = -ETIMEDOUT;
		goto prepare_dma_failed;
	}

	ret = i3c_error_check(master, dma);
	if (ret)
		goto prepare_dma_failed;

	if (dma->rx_msg_idx) {
		dma_sync_single_for_cpu(master->dev, dma->rx_dma_buf_phy,
					dma->rx_len, DMA_FROM_DEVICE);
		tmp = 0;
		for (i = 0; i < i3c_nxfers; i++) {
			if (i3c_xfers[i].rnw) {
				if (i3c_xfers[i].len == dma->rx_msgs[tmp].len) {
					memcpy(i3c_xfers[i].data.in,
						dma->rx_msgs[tmp].buf,
						dma->rx_msgs[tmp].len);
					tmp++;
				}
			}
		}
	}

	xr_i3c_dma_enable(master, false);
	i3c_dma_unmap(master);

	return 0;

prepare_dma_failed:
	xr_i3c_dma_enable(master, false);
	terminate_dma_transfer(master);
	i3c_dma_handle_error(master);
	i3c_dma_unmap(master);

	return ret;
}

int terminate_dma_transfer(struct dw_i3c_master *master)
{
	if (!master) {
		pr_err("invalid parameter.\n");
		return -EINVAL;
	}

	if (master->external_dma->using_tx_dma == true)
		dmaengine_terminate_sync(master->external_dma->tx_chan);

	if (master->external_dma->using_rx_dma == true)
		dmaengine_terminate_sync(master->external_dma->rx_chan);

	if (master->external_dma->using_cmd_dma == true)
		dmaengine_terminate_sync(master->external_dma->cmd_chan);

	if (master->external_dma->using_resp_dma == true)
		dmaengine_terminate_sync(master->external_dma->resp_chan);

	master->external_dma->using_tx_dma = false;
	master->external_dma->using_rx_dma = false;
	master->external_dma->using_cmd_dma = false;
	master->external_dma->using_resp_dma = false;

	return 0;
}
