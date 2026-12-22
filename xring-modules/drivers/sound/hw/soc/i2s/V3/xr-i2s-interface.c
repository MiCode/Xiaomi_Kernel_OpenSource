// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/platform_device.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/kern_levels.h>
#include <linux/mod_devicetable.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/interrupt.h>
#include <linux/of_device.h>
#include <linux/of_address.h>
#include <linux/amba/bus.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/init.h>

#include "xr-i2s-interface.h"
#include "xr-audio-log.h"

static inline unsigned int xr_i2s_reg_read16(const void __iomem *reg)
{
	return __raw_readw(reg);
}

static inline unsigned int xr_i2s_reg_read32(const void __iomem *reg)
{
	return __raw_readl(reg);
}

static inline void xr_i2s_reg_write32(void __iomem *reg, int val)
{
	__raw_writel(val, reg);
}

static inline void xr_i2s_bit_set(void __iomem *reg, int n)
{
	uint32_t ret;

	ret = xr_i2s_reg_read32(reg);
	ret |= BIT(n);
	xr_i2s_reg_write32(reg, ret);
}

static inline void xr_i2s_bit_clr(void __iomem *reg, int n)
{
	uint32_t ret;

	ret = xr_i2s_reg_read32(reg);
	ret &= ~(BIT(n));
	xr_i2s_reg_write32(reg, ret);
}

static inline uint32_t xr_i2s_bit_read(void __iomem *reg, int bit)
{
	uint32_t ret;

	ret = xr_i2s_reg_read32(reg);
	ret &= (1 << bit);
	return ret;
}

static inline void xr_i2s_reg_set(void __iomem *reg, int val, int bit)
{
	uint32_t ret;

	ret = xr_i2s_reg_read32(reg);
	ret |= (val << bit);
	xr_i2s_reg_write32(reg, ret);
}

static inline void xr_i2s_reg_clr(void __iomem *reg, int width, int bit)
{
	uint32_t ret;

	ret = xr_i2s_reg_read32(reg);
	ret &= ~(((1 << width) - 1) << bit);
	xr_i2s_reg_write32(reg, ret);
}

static inline void xr_i2s_reg_val_write(void __iomem *reg,
	uint16_t bit, uint16_t width, uint16_t val)
{
	uint32_t ret;

	ret = xr_i2s_reg_read32(reg);
	ret &= ~(((1 << width) - 1) << bit);
	ret |= (val << bit);
	xr_i2s_reg_write32(reg, ret);
}

static void i2s_pclk_crg_set(struct i2s_interface_priv *i2s_p)
{
	unsigned int val;

	val = xr_i2s_reg_read32(i2s_p->crg_regmap + PERI_CRG_CLKGT5_SET);
	AUD_DRV_LOG("val[0x%x].", val);
	xr_i2s_bit_set(i2s_p->crg_regmap + PERI_CRG_CLKGT5_SET,
		PERI_CRG_CLKGT5_SET_GT_PCLK_I2S16_SHIFT);
	val = xr_i2s_reg_read32(i2s_p->crg_regmap + PERI_CRG_CLKGT5_SET);
	AUD_DRV_LOG("val[0x%x].", val);
}

static void i2s_clk_crg_set(struct i2s_interface_priv *i2s_p)
{
	unsigned int val;

	val = xr_i2s_reg_read32(i2s_p->crg_regmap + PERI_CRG_CLKGT5_SET);
	AUD_DRV_LOG("val[0x%x].", val);
	xr_i2s_bit_set(i2s_p->crg_regmap + PERI_CRG_CLKGT5_SET,
		PERI_CRG_CLKGT5_SET_GT_CLK_I2S16_SHIFT);
	val = xr_i2s_reg_read32(i2s_p->crg_regmap + PERI_CRG_CLKGT5_SET);
	AUD_DRV_LOG("val[0x%x].", val);
}

static void i2s_ip_reset(struct i2s_interface_priv *i2s_p)
{
	unsigned int val;

	val = xr_i2s_reg_read32(i2s_p->crg_regmap + PERI_CRG_RST3_CLR);
	AUD_DRV_LOG("val[0x%x].", val);
	xr_i2s_reg_write32(i2s_p->crg_regmap + PERI_CRG_RST3_CLR,
		BIT(PERI_CRG_RST3_CLR_IP_RST_I2S16_N_SHIFT));
	val = xr_i2s_reg_read32(i2s_p->crg_regmap + PERI_CRG_RST3_CLR);
	AUD_DRV_LOG("val[0x%x].", val);

	val = xr_i2s_reg_read32(i2s_p->crg_regmap + PERI_CRG_RST3_SET);
	AUD_DRV_LOG("val[0x%x].", val);
	xr_i2s_reg_write32(i2s_p->crg_regmap + PERI_CRG_RST3_SET,
		BIT(PERI_CRG_RST3_SET_IP_RST_I2S16_N_SHIFT));
	val = xr_i2s_reg_read32(i2s_p->crg_regmap + PERI_CRG_RST3_SET);
	AUD_DRV_LOG("val[0x%x].", val);
}

static void i2s_ip_init(struct i2s_interface_priv *i2s_p)
{
	/* pclk & clk set */
	i2s_pclk_crg_set(i2s_p);
	i2s_clk_crg_set(i2s_p);

	i2s_ip_reset(i2s_p);
	AUD_DRV_LOG("end.");
}

static void i2s_fifo_clear(struct i2s_interface_priv *i2s_p)
{
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_TX_FIFO_FLUSH_CHN0,
		DSP_IIS_TX_FIFO_FLUSH_CHN0_BIT, B_WIDTH_1, 1);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_FIFO_FLUSH_CHN0,
		DSP_IIS_RX_FIFO_FLUSH_CHN0_BIT, B_WIDTH_1, 1);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_FIFO_FLUSH_CHN1,
		DSP_IIS_RX_FIFO_FLUSH_CHN1_BIT, B_WIDTH_1, 1);

}

static __maybe_unused void i2s_rxfifo_clear(struct i2s_interface_priv *i2s_p)
{
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_FIFO_FLUSH_CHN0,
		DSP_IIS_RX_FIFO_FLUSH_CHN0_BIT, B_WIDTH_1, 1);
}

static __maybe_unused void i2s_txfifo_clear(struct i2s_interface_priv *i2s_p)
{
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_TX_FIFO_FLUSH_CHN0,
		DSP_IIS_TX_FIFO_FLUSH_CHN0_BIT, B_WIDTH_1, 1);
}

static void i2s_rxfifo_reset(struct i2s_interface_priv *i2s_p)
{
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_FIFO_RESET,
		DSP_IIS_RXFFR, B_WIDTH_1, 1);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_ENABLE_CHN0,
		DSP_IIS_RXCHEN0, B_WIDTH_1, 1);
}

static void i2s_rx_enable(struct i2s_interface_priv *i2s_p)
{
	/* I2S & CLK disable*/
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_ENA,
		DSP_IIS_RXEN, B_WIDTH_1, 1);

	AUD_DRV_LOG("end!\n");
}

static void i2s_rx_disable(struct i2s_interface_priv *i2s_p)
{
	/* I2S & CLK disable*/
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_ENA,
		DSP_IIS_RXEN, B_WIDTH_1, 0);

	AUD_DRV_LOG("end!\n");
}

static void i2s_enable(struct i2s_interface_priv *i2s_p)
{
	/* I2S & CLK disable*/
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_IIS_ENA,
		DSP_IIS_IEN, B_WIDTH_1, 1);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_CLK_ENA,
		DSP_IIS_CLKEN, B_WIDTH_1, 1);
	AUD_DRV_LOG("end!\n");
}

static void i2s_disable(struct i2s_interface_priv *i2s_p)
{
	/* I2S & CLK disable*/
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_IIS_ENA,
		DSP_IIS_IEN, B_WIDTH_1, 0);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_CLK_ENA,
		DSP_IIS_CLKEN, B_WIDTH_1, 0);
	AUD_DRV_LOG("end!\n");
}

static void i2s_slot_disable(struct i2s_interface_priv *i2s_p)
{
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_TX_ENABLE_CHN0, DSP_IIS_TXCHEN0, B_WIDTH_1, 0);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_TX_ENABLE_CHN1, DSP_IIS_TXCHEN1, B_WIDTH_1, 0);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_TX_ENABLE_CHN2, DSP_IIS_TXCHEN2, B_WIDTH_1, 0);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_TX_ENABLE_CHN3, DSP_IIS_TXCHEN3, B_WIDTH_1, 0);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_ENABLE_CHN0, DSP_IIS_RXCHEN0, B_WIDTH_1, 0);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_ENABLE_CHN1, DSP_IIS_RXCHEN1, B_WIDTH_1, 0);
	xr_i2s_reg_write32((i2s_p->regmap + DSP_IIS_RX_SLOT_EN_0), 0);
	xr_i2s_reg_write32((i2s_p->regmap + DSP_IIS_TX_SLOT_EN_0), 0);
	xr_i2s_reg_write32((i2s_p->regmap + DSP_IIS_RX_SLOT_EN_1), 0);
	xr_i2s_reg_write32((i2s_p->regmap + DSP_IIS_TX_SLOT_EN_1), 0);
	xr_i2s_reg_write32((i2s_p->regmap + DSP_IIS_TX_SLOT_EN_2), 0);
	xr_i2s_reg_write32((i2s_p->regmap + DSP_IIS_TX_SLOT_EN_3), 0);

	AUD_DRV_LOG("end!\n");
}

static void i2s_set_rx_fifo_afull_watermark(struct i2s_interface_priv *i2s_p)
{
	AUD_DRV_LOG("af_watermark[%d].", i2s_p->af_watermark);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_RX_FIFO_CFG_CHN0,
		DSP_IIS_RXCHET_CHN0, B_WIDTH_14, i2s_p->af_watermark);
}

static void i2s_ms_mode_set(struct i2s_interface_priv *i2s_p)
{
	AUD_DRV_LOG("ms_mode[%d].", i2s_p->ms_mode);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_IIS_ENA, DSP_IIS_MASTER_MODE_REG,
		B_WIDTH_1, i2s_p->ms_mode);
}

static void i2s_format_params_set(struct i2s_interface_priv *i2s_p)
{
	AUD_DRV_LOG("enter.");

	if (i2s_p->i2s_mode == I2S_MODE) {
		/* i2s mode 32k 32bit 2ch*/
		xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_CLK_CFG, DSP_IIS_WSS, B_WIDTH_3, 2);       //ws bitwidth set
		xr_i2s_reg_write32(i2s_p->regmap + DSP_IIS_RX_CFG_CHN0, BIT32_WLEN);
		//xr_i2s_reg_write32(i2s_p->regmap + DSP_IIS_RX_CFG_CHN1, BIT32_WLEN);
		xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_IIS_ENA, DSP_IIS_INTF_TYPE,
			B_WIDTH_3, I2S_MODE);
		xr_i2s_reg_write32(i2s_p->regmap + DSP_IIS_RX_SLOT_EN_0, (2 << (2 - 1)) - 1);
		//xr_i2s_reg_write32(i2s_p->regmap + DSP_IIS_TX_SLOT_EN_0, (2 << (2 - 1)) - 1);
	} else {
		/* to do tdm mode 2.048m*32*1slot */
		/* tdm mode set */
		xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_IIS_ENA, DSP_IIS_INTF_TYPE,
			B_WIDTH_3, TDM_MODE);
		/* tdm slot number of one tdm frame set 0: 1slot */
		xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_IIS_ENA, DSP_IIS_TDM_SLOTS,
			B_WIDTH_5, 0);
		/* tdm slot length set 0x4: 32bit */
		xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_CLK_CFG, DSP_TDM_SLOT_LENGTH,
			B_WIDTH_3, 0x4);
		/* tdm slot worth length set 0x4: 32bit */
		xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_CLK_CFG, DSP_IIS_WSS,
			B_WIDTH_5, 0x4);
		/* tdm slot en 1: 1slot en */
		xr_i2s_reg_write32(i2s_p->regmap + DSP_IIS_RX_SLOT_EN_0, 0x1);
	}
}

static void i2s_internal_dma_config(struct i2s_interface_priv *i2s_p)
{
	AUD_DRV_LOG("enter.");
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_DMA_CONTROL,
		DSP_IIS_RSVD_DMAEN_RXCH_0, B_WIDTH_1, 1);
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_DMA_CONTROL,
		DSP_IIS_DMAEN_RXBLOCK, B_WIDTH_1, 1);
}

static void i2s_internal_dma_deconfig(struct i2s_interface_priv *i2s_p)
{
	AUD_DRV_LOG("enter.");
}

static void i2s_write_tfifo(struct i2s_interface_priv *i2s_p)
{
	uint32_t sample_nums = i2s_p->sample_nums;

	for (int i = 0; i < sample_nums; i++)
		xr_i2s_reg_write32(i2s_p->regmap + DSP_IIS_TX_FIFO, 0);
}

static uint32_t i2s_read_rfifo(struct i2s_interface_priv *i2s_p)
{
	uint32_t sample_nums = i2s_p->sample_nums;

	for (int i = 0; i < sample_nums * 2; i++)
		*((uint32_t *)i2s_p->read_vaddr + i) = xr_i2s_reg_read32(i2s_p->regmap + DSP_IIS_RX_FIFO);

	return sample_nums;
}

static __maybe_unused void i2s_tx_enable(struct i2s_interface_priv *i2s_p)
{
	xr_i2s_reg_val_write(i2s_p->regmap + DSP_IIS_TX_ENA, DSP_IIS_TXEN, B_WIDTH_1, 1);
}

static __maybe_unused void i2s_tx_intr_set(struct i2s_interface_priv *i2s_p)
{
	if (i2s_p->tx_mask)
		xr_i2s_bit_set((i2s_p->regmap + DSP_IIS_ISR_MSK_CHN0),
			DSP_IIS_TX_EMPTY_MASK_CHN0);
	else
		xr_i2s_bit_clr((i2s_p->regmap + DSP_IIS_ISR_MSK_CHN0),
			DSP_IIS_TX_EMPTY_MASK_CHN0);
}

static void i2s_rx_intr_set(struct i2s_interface_priv *i2s_p)
{
	if (i2s_p->rx_mask)
		xr_i2s_bit_set((i2s_p->regmap + DSP_IIS_ISR_MSK_CHN0),
			DSP_IIS_RX_FULL_MASK_CHN0);
	else
		xr_i2s_bit_clr((i2s_p->regmap + DSP_IIS_ISR_MSK_CHN0),
			DSP_IIS_RX_FULL_MASK_CHN0);
}

int i2s_startup(struct i2s_interface_priv *i2s_p)
{
	AUD_DRV_LOG("enter.");

	i2s_ip_init(i2s_p);
	/* before set reg must disable i2s clock first */
	i2s_disable(i2s_p);
	i2s_slot_disable(i2s_p);

	i2s_fifo_clear(i2s_p);
	i2s_p->rx_mask = INTR_MASK;
	i2s_rx_intr_set(i2s_p);
	i2s_set_rx_fifo_afull_watermark(i2s_p);
	/* to do */
	i2s_ms_mode_set(i2s_p);
	i2s_format_params_set(i2s_p);
	i2s_rxfifo_reset(i2s_p);
	i2s_set_rx_fifo_afull_watermark(i2s_p);

	i2s_internal_dma_config(i2s_p);
	i2s_rx_enable(i2s_p);

	i2s_enable(i2s_p);
	AUD_DRV_LOG("end.");

	return 0;
}

int i2s_shutdown(struct i2s_interface_priv *i2s_p)
{
	AUD_DRV_LOG("enter.");
	i2s_fifo_clear(i2s_p);
	i2s_internal_dma_deconfig(i2s_p);
	i2s_rx_disable(i2s_p);
	i2s_disable(i2s_p);

	return 0;
}

int i2s_trigger_start(struct i2s_interface_priv *i2s_p)
{
	i2s_p->rx_mask = INTR_UNMASK;
	i2s_rx_intr_set(i2s_p);
	return 0;
}

int i2s_trigger_stop(struct i2s_interface_priv *i2s_p)
{
	i2s_p->rx_mask = INTR_MASK;
	i2s_rx_intr_set(i2s_p);
	return 0;
}

int i2s_write(struct i2s_interface_priv *i2s_p)
{
	AUD_DRV_LOG("enter.");
	/* write data to i2s fifo */
	i2s_write_tfifo(i2s_p);
	return 0;
}

int i2s_read(struct i2s_interface_priv *i2s_p)
{
	int read_size = 0;

	/* read data from i2s fifo */
	read_size = i2s_read_rfifo(i2s_p);
	return read_size;
}

MODULE_DESCRIPTION("XR AUDIO I2S INTERFACE");
MODULE_LICENSE("Dual BSD/GPL");
