// SPDX-License-Identifier: GPL-2.0-only
/*
 * XRing SPI adapter driver.
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#include <linux/dma-mapping.h>
#include <linux/interrupt.h>
#include <linux/preempt.h>
#include <linux/highmem.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/spi/spi.h>
#include <linux/string.h>
#include <linux/of.h>
#include "spi-xr.h"

#define CMD_ADDR_LEN_MAX 6
#define CMD_ADDR_LEN_MIN 1
#define DMA_BURST_LEN 3
#define CMD_ADDR_LEN_TX 4
#define INTERNAL_DMA_ADDR_ALIGN_SIZE 4
#define INTERNAL_DMA_LENGTH_ALIGN_SIZE 4

enum axi_transfer_width {
	AXI_TRANSFER_WIDTH_1BYTE = 0,
	AXI_TRANSFER_WIDTH_2BYTE,
	AXI_TRANSFER_WIDTH_4BYTE,
	AXI_TRANSFER_WIDTH_8BYTE,
};

enum spi_instruction_length {
	INSTRUCTION_LENGTH_NO = 0,
	INSTRUCTION_LENGTH_4BIT,
	INSTRUCTION_LENGTH_8BIT,
	INSTRUCTION_LENGTH_16BIT,
};

enum spi_address_length {
	ADDRESS_LENGTH_NO = 0,
	ADDRESS_LENGTH_4BIT,
	ADDRESS_LENGTH_8BIT,
	ADDRESS_LENGTH_12BIT,
	ADDRESS_LENGTH_16BIT,
	ADDRESS_LENGTH_20BIT,
	ADDRESS_LENGTH_24BIT,
	ADDRESS_LENGTH_28BIT,
	ADDRESS_LENGTH_32BIT,
};

enum {
	CMD_ADDR_LEN_NO = 0,
	CMD_ADDR_LEN_1BYTE,
	CMD_ADDR_LEN_2BYTE,
	CMD_ADDR_LEN_3BYTE,
	CMD_ADDR_LEN_4BYTE,
};

static int dw_spi_convert_inst_len(int len, int *val)
{
	switch (len) {
	case CMD_ADDR_LEN_NO:
		*val = ADDRESS_LENGTH_NO;
		return 0;
	case CMD_ADDR_LEN_1BYTE:
		*val = INSTRUCTION_LENGTH_8BIT;
		return 0;
	case CMD_ADDR_LEN_2BYTE:
		*val = INSTRUCTION_LENGTH_16BIT;
		return 0;
	default:
		return -EINVAL;
	}
}

static int dw_spi_convert_addr_len(int len, int *val)
{
	switch (len) {
	case CMD_ADDR_LEN_NO:
		*val = ADDRESS_LENGTH_NO;
		return 0;
	case CMD_ADDR_LEN_1BYTE:
		*val = ADDRESS_LENGTH_8BIT;
		return 0;
	case CMD_ADDR_LEN_2BYTE:
		*val = ADDRESS_LENGTH_16BIT;
		return 0;
	case CMD_ADDR_LEN_3BYTE:
		*val = ADDRESS_LENGTH_24BIT;
		return 0;
	case CMD_ADDR_LEN_4BYTE:
		*val = ADDRESS_LENGTH_32BIT;
		return 0;
	default:
		return -EINVAL;
	}

	return 0;
}

static irqreturn_t dw_spi_internal_dma_transfer_handler(struct dw_spi *dws)
{
	u16 irq_status = dw_readl(dws, DW_SPI_ISR);

	if (dw_spi_check_status(dws, false)) {
		spi_finalize_current_transfer(dws->master);
		return IRQ_HANDLED;
	}

	if (irq_status & SPI_DMA_INT_DONE) {
		dw_readl(dws, DW_SPI_ICR);
		spi_mask_intr(dws, SPI_DMA_INT_DONE);
	}

	complete(&dws->dma_completion);
	return IRQ_HANDLED;
}

static int dw_spi_internal_dma_init(struct device *dev, struct dw_spi *dws)
{
	init_completion(&dws->dma_completion);

	return 0;
}

static inline void dw_spi_internal_dma_exit(struct dw_spi *dws) { }


static int setup_rx_dma(struct dw_spi *dws)
{
	const u8 total_cmd_addr_len = *(u8 *)dws->tx;
	u16 spidr_val = 0;
	u32 spiar_val = 0;
	int spidr_len, spiar_len;
	int inst_len_val, addr_len_val;
	int i, ret;

	if (!IS_ALIGNED((size_t)dws->rx, INTERNAL_DMA_ADDR_ALIGN_SIZE) ||
		!IS_ALIGNED(dws->rx_len, INTERNAL_DMA_LENGTH_ALIGN_SIZE)) {
		dev_err(dws->dev, "DMA alignment check failed\n");
		return -EINVAL;
	}

	dws->rx_dma = dma_map_single(dws->dev, dws->rx,
						dws->rx_len, DMA_FROM_DEVICE);
	if (dma_mapping_error(dws->dev, dws->rx_dma)) {
		dev_err(dws->dev, "unable to map rx dma\n");
		return -ENOMEM;
	}

	if (!dws->is_cmd_addr_invalid) {
		if (total_cmd_addr_len > CMD_ADDR_LEN_MAX ||
		    total_cmd_addr_len < CMD_ADDR_LEN_MIN) {
			dev_err(dws->dev, "cmd_addr_len: %d is invalid\n", total_cmd_addr_len);
			ret = -EINVAL;
			goto err_unmap_rx;
		}

		spidr_len = min(total_cmd_addr_len, 2);
		spiar_len = total_cmd_addr_len - spidr_len;

		ret = dw_spi_convert_inst_len(spidr_len, &inst_len_val);
		if (ret) {
			dev_err(dws->dev, "invalid instruction length: %d\n", spidr_len);
			goto err_unmap_rx;
		}

		ret = dw_spi_convert_addr_len(spiar_len, &addr_len_val);
		if (ret) {
			dev_err(dws->dev, "invalid address length: %d\n", spiar_len);
			goto err_unmap_rx;
		}

		for (i = 0; i < spidr_len; i++) {
			spidr_val <<= 8;
			spidr_val |= *((u8 *)dws->tx + 1 + i);
		}

		if (spiar_len > 0) {
			for (i = 0; i < spiar_len; i++) {
				spiar_val <<= 8;
				spiar_val |= *((u8 *)dws->tx + 1 + spidr_len + i);
			}
			dw_writel(dws, DWC_SPI_AR, spiar_val);
		}

		dw_writel(dws, DWC_SPI_DR, spidr_val);
		dw_writel(dws, DW_SPI_CTRLR1, dws->rx_len - 1);
		dw_writel(dws, DWC_SPI_CTRLR0, CLK_STRETCH_EN |
				inst_len_val << DWC_SSI_SPI_CTRLR0_INST_L_OFFSET |
				addr_len_val << DWC_SSI_SPI_CTRLR0_ADDR_L_OFFSET);
	}

	dw_writel(dws, DWC_SPI_AXIAWLEN, DMA_BURST_LEN << DWC_SSI_AXIAWLEN_AWLEN__OFFSET);
	dw_writel(dws, DWC_SPI_AXIAR0, lower_32_bits(dws->rx_dma));
	dw_writel(dws, DWC_SPI_AXIAR1, upper_32_bits(dws->rx_dma));

	return 0;

err_unmap_rx:
	dma_unmap_single(dws->dev, dws->rx_dma, dws->rx_len, DMA_FROM_DEVICE);
	dws->rx_dma = 0;
	return ret;
}

static int setup_tx_dma(struct dw_spi *dws)
{
	u32 spiar_val;

	if (!IS_ALIGNED((size_t)dws->tx, INTERNAL_DMA_ADDR_ALIGN_SIZE) ||
		!IS_ALIGNED(dws->tx_len, INTERNAL_DMA_LENGTH_ALIGN_SIZE)) {
		dev_err(dws->dev, "DMA alignment check failed\n");
		return -EINVAL;
	}

	if (!dws->is_cmd_addr_invalid) {
		dws->tx_dma = dma_map_single(dws->dev, dws->tx + CMD_ADDR_LEN_TX,
				dws->tx_len - CMD_ADDR_LEN_TX, DMA_TO_DEVICE);
		if (dma_mapping_error(dws->dev, dws->tx_dma)) {
			dev_err(dws->dev, "unable to map tx dma\n");
			return -ENOMEM;
		}

		memcpy(&spiar_val, dws->tx, CMD_ADDR_LEN_TX);
		dw_writel(dws, DWC_SPI_AR, be32_to_cpu(spiar_val));
		dw_writel(dws, DW_SPI_CTRLR1, (dws->tx_len - CMD_ADDR_LEN_TX) - 1);
		dw_writel(dws, DWC_SPI_CTRLR0, CLK_STRETCH_EN |
				INSTRUCTION_LENGTH_NO << DWC_SSI_SPI_CTRLR0_INST_L_OFFSET |
				ADDRESS_LENGTH_32BIT << DWC_SSI_SPI_CTRLR0_ADDR_L_OFFSET);
	} else {
		dws->tx_dma = dma_map_single(dws->dev, dws->tx, dws->tx_len, DMA_TO_DEVICE);
		if (dma_mapping_error(dws->dev, dws->tx_dma)) {
			dev_err(dws->dev, "unable to map tx dma\n");
			return -ENOMEM;
		}
	}

	dw_writel(dws, DWC_SPI_AXIARLEN, DMA_BURST_LEN << DWC_SSI_AXIARLEN_ARLEN__OFFSET);
	dw_writel(dws, DWC_SPI_AXIAR0, lower_32_bits(dws->tx_dma));
	dw_writel(dws, DWC_SPI_AXIAR1, upper_32_bits(dws->tx_dma));

	return 0;
}

static int dw_spi_internal_dma_setup(struct dw_spi *dws, struct spi_transfer *xfer)
{
	const u32 dma_ctrl = SPI_INTERNAL_DMA_ENABLE |
				AXI_TRANSFER_WIDTH_4BYTE << DW_SSI_DMACR_ATW |
				DW_SSI_DMACR_INC_ENABLE;
	int ret = 0;

	switch (dws->mode) {
	case SPI_TMOD_RO:
		ret = setup_rx_dma(dws);
		break;
	case SPI_TMOD_TO:
		ret = setup_tx_dma(dws);
		break;
	default:
		return -EINVAL;
	}
	if (ret)
		return ret;

	dw_writel(dws, DW_SPI_DMACR, dma_ctrl);
	/* Set the interrupt mask */
	spi_umask_intr(dws, SPI_INT_TXOI | SPI_INT_RXUI | SPI_INT_RXOI | SPI_DMA_INT_DONE);

	reinit_completion(&dws->dma_completion);

	dws->transfer_handler = dw_spi_internal_dma_transfer_handler;

	return 0;
}

static int dw_spi_internal_dma_transfer(struct dw_spi *dws, struct spi_transfer *xfer)
{
	int ret = 0;
	unsigned long long ms;

	ms = xfer->len * MSEC_PER_SEC * BITS_PER_BYTE;
	do_div(ms, xfer->effective_speed_hz);
	ms += ms + 200;

	if (ms > UINT_MAX)
		ms = UINT_MAX;

	if (dws->wait_timeout)
		ms = dws->wait_timeout;
	ms = wait_for_completion_timeout(&dws->dma_completion,
					 msecs_to_jiffies(ms));
	if (ms == 0) {
		dw_readl(dws, DW_SPI_ICR);
		spi_mask_intr(dws, SPI_DMA_INT_DONE);
		dev_err(&dws->master->cur_msg->spi->dev,
			"internal_dma transaction timed out\n");
		ret = -ETIMEDOUT;
	}

	/* TX mode: wait for TXFIFO to drain and SPI bus idle */
	if (!ret && dws->mode == SPI_TMOD_TO)
		ret = dw_spi_dma_wait_tx_done(dws, xfer);

	spi_enable_chip(dws, 0);
	dw_writel(dws, DW_SPI_DMACR, 0);

	if (dws->rx_dma) {
		dma_unmap_single(dws->dev, dws->rx_dma, dws->rx_len, DMA_FROM_DEVICE);
		dws->rx_dma = 0;
	}

	if (dws->tx_dma) {
		if (!dws->is_cmd_addr_invalid)
			dma_unmap_single(dws->dev, dws->tx_dma, dws->tx_len - CMD_ADDR_LEN_TX, DMA_TO_DEVICE);
		else
			dma_unmap_single(dws->dev, dws->tx_dma, dws->tx_len, DMA_TO_DEVICE);

		dws->tx_dma = 0;
	}

	return ret;
}

static inline void dw_spi_internal_dma_stop(struct dw_spi *dws) { }

static const struct dw_spi_dma_ops dw_spi_internal_dma_ops = {
	.dma_init	= dw_spi_internal_dma_init,
	.dma_exit	= dw_spi_internal_dma_exit,
	.dma_setup	= dw_spi_internal_dma_setup,
	.can_dma	= dw_spi_can_dma,
	.dma_transfer	= dw_spi_internal_dma_transfer,
	.dma_stop	= dw_spi_internal_dma_stop,
};

void dw_spi_internal_dma_setup_generic(struct dw_spi *dws)
{
	dws->dma_ops = &dw_spi_internal_dma_ops;
}

static int dw_spi_internal_dma_transfer_one(struct spi_controller *master,
		struct spi_device *spi, struct spi_transfer *transfer)
{
	struct dw_spi *dws = spi_controller_get_devdata(master);
	struct dw_spi_cfg cfg = {
		.tmode = SPI_TMOD_TR,
		.dfs = transfer->bits_per_word,
		.freq = transfer->speed_hz,
		.ndf = transfer->len,
		.is_dual = (transfer->rx_nbits == SPI_NBITS_DUAL ? true : false),
	};
	int ret;

	dws->dma_mapped = 0;
	dws->n_bytes = DIV_ROUND_UP(transfer->bits_per_word, BITS_PER_BYTE);
	dws->tx = (void *)transfer->tx_buf;
	dws->tx_len = transfer->len / dws->n_bytes;
	dws->rx = transfer->rx_buf;
	dws->rx_len = dws->tx_len;

	/* Ensure the data above is visible for all CPUs */
	smp_mb();

	spi_enable_chip(dws, 0);

	/* Check if current transfer is a DMA transaction */
	if (master->can_dma && master->can_dma(master, spi, transfer))
		dws->dma_mapped = 1;

	if (cfg.is_dual) {
		cfg.tmode = SPI_TMOD_RO;
	} else if (dws->dma_mapped) {
		if (transfer->tx_buf && transfer->rx_buf)
			cfg.tmode = SPI_TMOD_RO;
	} else {
		cfg.tmode = SPI_TMOD_TR;
	}

	ret = dw_spi_update_config(dws, spi, &cfg);
	if (ret < 0)
		return ret;

	transfer->effective_speed_hz = dws->current_freq;

	/* For poll mode just disable all interrupts */
	spi_mask_intr(dws, 0xff);

	if (cfg.tmode == SPI_TMOD_RO || cfg.tmode == SPI_TMOD_TO) {
		dws->mode = cfg.tmode;
		ret = dws->dma_ops->dma_setup(dws, transfer);
		if (ret)
			return ret;
	}

	spi_enable_chip(dws, 1);

	if (cfg.tmode == SPI_TMOD_RO || cfg.tmode == SPI_TMOD_TO)
		return dws->dma_ops->dma_transfer(dws, transfer);

	dw_spi_irq_setup(dws);

	return 1;
}

static int spi_dma_switch_clock_mask(struct dw_spi *dws)
{
	u32 bypass_address;
	u32 bypass_bit;
	void __iomem *spi_bypass;
	int ret = 0;

	ret = device_property_read_u32(dws->dev, "bypass_address", &bypass_address);
	if (ret) {
		dev_err(dws->dev, "failed to get bypass_address, ret = %d\n", ret);
		return ret;
	}

	ret = device_property_read_u32(dws->dev, "bypass_bit", &bypass_bit);
	if (ret) {
		dev_err(dws->dev, "failed to get bypass_bit, ret = %d\n", ret);
		return ret;
	}

	spi_bypass = ioremap(bypass_address, 4);
	if (!spi_bypass) {
		dev_err(dws->dev, "failed to ioremap 0x%x\n", bypass_address);
		return -ENOMEM;
	}

	writel(BIT(bypass_bit), spi_bypass);
	iounmap(spi_bypass);

	return ret;
}

int dw_spi_internal_dma_add_host(struct device *dev, struct dw_spi *dws)
{
	struct spi_controller *master = NULL;
	struct dw_spi_mmio *dwsmmio = container_of(dws, struct dw_spi_mmio, dws);
	int ret;

	if (!dws)
		return -EINVAL;

	dwsmmio->aclk = devm_clk_get(dev, "aclk");
	if (IS_ERR(dwsmmio->aclk)) {
		dev_err(dev, "failed to get spi_dma aclk\n");
		ret = PTR_ERR(dwsmmio->aclk);
		return ret;
	}

	ret = clk_prepare_enable(dwsmmio->aclk);
	if (ret) {
		dev_err(dev, "failed to enable spi_dma aclk\n");
		return ret;
	}
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	master = spi_alloc_host(dev, 0);
#else
	master = spi_alloc_master(dev, 0);
#endif
	if (!master)
		return -ENOMEM;

	dws->master = master;
	dws->dma_addr = (dma_addr_t)(dws->paddr + DW_SPI_DR);

	spi_controller_set_devdata(master, dws);

	/* Basic HW init */
	spi_hw_init(dev, dws);

	dws->is_cmd_addr_invalid = device_property_read_bool(dev, "cmd-addr-invalid");
	if (dws->is_cmd_addr_invalid) {
		ret = spi_dma_switch_clock_mask(dws);
		if (ret)
			goto err_free_master;
	}

	ret = request_irq(dws->irq, dw_spi_irq, IRQF_TRIGGER_HIGH, dev_name(dev),
				master);
	if (ret < 0 && ret != -ENOTCONN) {
		dev_err(dev, "can not get IRQ\n");
		goto err_free_master;
	}

	master->use_gpio_descriptors = true;
	master->mode_bits = SPI_CPOL | SPI_CPHA | SPI_LOOP | SPI_RX_DUAL;
	if (dws->caps & DW_SPI_CAP_DFS32)
		master->bits_per_word_mask = SPI_BPW_RANGE_MASK(4, 32);
	else
		master->bits_per_word_mask = SPI_BPW_RANGE_MASK(4, 16);
	master->bus_num = dws->bus_num;
	master->num_chipselect = dws->num_cs;
	master->setup = dw_spi_setup;
	master->cleanup = dw_spi_cleanup;
	master->prepare_transfer_hardware = dw_spi_prepare_transfer_hardware;
	master->unprepare_transfer_hardware = dw_spi_unprepare_transfer_hardware;
	master->transfer_one = dw_spi_internal_dma_transfer_one;
	master->handle_err = dw_spi_handle_err;
	if (dws->mem_ops.exec_op)
		master->mem_ops = &dws->mem_ops;
	master->max_speed_hz = BUS_MAX_SPEED_HZ;
	master->dev.of_node = dev->of_node;
	master->dev.fwnode = dev->fwnode;
	master->flags = SPI_CONTROLLER_GPIO_SS;
	master->auto_runtime_pm = false;
	/* Get default rx sample delay */
	ret = device_property_read_u32(dev, "rx-sample-delay-ns",
				 &dws->def_rx_sample_dly_ns);
	if (ret < 0)
		dws->def_rx_sample_dly_ns = 0;

	if (dws->dma_ops && dws->dma_ops->dma_init) {
		ret = dws->dma_ops->dma_init(dev, dws);
		if (ret)
			dev_warn(dev, "DMA init failed\n");
		else
			master->can_dma = dws->dma_ops->can_dma;
		ret = dma_set_mask(dws->dev, DMA_BIT_MASK(64));
		if (ret)
			dev_err(dws->dev, "Failed to set DMA mask, ret:%d\n", ret);
	}

	ret = spi_register_controller(master);
	if (ret) {
		dev_err(&master->dev, "problem registering spi master\n");
		goto err_dma_exit;
	}

	dev_info(dev, "spi_register_controller success\n");

	return 0;

err_dma_exit:
	if (dws->dma_ops && dws->dma_ops->dma_exit)
		dws->dma_ops->dma_exit(dws);
	spi_enable_chip(dws, 0);
	free_irq(dws->irq, master);
err_free_master:
	spi_controller_put(master);
	return ret;
}
