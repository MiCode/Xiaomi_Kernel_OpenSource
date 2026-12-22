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
#include <sound/core.h>
#include <sound/pcm.h>
#include <sound/soc.h>
#include <linux/ktime.h>

#include "xr-audif-hw.h"

struct xr_audif_dev audifDev;

struct xr_audif_dev *xr_audif_dev_get(void)
{
	return (struct xr_audif_dev *)&audifDev;
}

static inline unsigned int audif_reg_read16(const void __iomem *reg)
{
	return __raw_readw(reg);
}

static inline unsigned int audif_reg_read32(const void __iomem *reg)
{
	return __raw_readl(reg);
}

static inline void audif_reg_write32(void __iomem *reg, int val)
{
	__raw_writel(val, reg);
}

static void audif_bit_set(void __iomem *reg, int n)
{
	uint32_t ret;

	ret = audif_reg_read32(reg);
	ret |= BIT(n);
	audif_reg_write32(reg, ret);
}

static void audif_bit_clr(void __iomem *reg, int n)
{
	uint32_t ret;

	ret = audif_reg_read32(reg);
	ret &= ~(BIT(n));
	audif_reg_write32(reg, ret);
}

static uint32_t audif_bit_read(void __iomem *reg, int bit)
{
	uint32_t ret;

	ret = audif_reg_read32(reg);
	ret &= (1 << bit);
	return ret;
}

static __maybe_unused void audif_reg_set(void __iomem *reg, int val, int bit)
{
	uint32_t ret;

	ret = audif_reg_read32(reg);
	ret |= (val << bit);
	audif_reg_write32(reg, ret);
}


static __maybe_unused void audif_reg_clr(void __iomem *reg, int width, int bit)
{
	uint32_t ret;

	ret = audif_reg_read32(reg);
	ret &= ~(((1 << width) - 1) << bit);
	audif_reg_write32(reg, ret);
}

static void audif_reg_val_write(void __iomem *reg, uint16_t bit, uint16_t width, uint16_t val)
{
	uint32_t ret;

	ret = audif_reg_read32(reg);
	ret &= ~(((1 << width) - 1) << bit);
	ret |= (val << bit);
	audif_reg_write32(reg, ret);
}

void audif_fifo_empty_watermark_ap_set(uint16_t ap_empty_watermark)
{
	audif_reg_val_write(AF_AE_LEVEL_AFIFO_WRAP_AP, AE_LEVEL_AFIFO_WRAP_AP,
				BIT_WIDTH_10, ap_empty_watermark);
}

void audif_fifo_full_watermark_ar_set(uint16_t ar_full_watermark)
{
	audif_reg_val_write(AF_AE_LEVEL_AFIFO_WRAP_AR, AF_LEVEL_AFIFO_WRAP_AR,
				BIT_WIDTH_10, ar_full_watermark);
}

void audif_fifo_empty_watermark_da3_set(uint16_t e_watermark)
{
	audif_reg_val_write(AF_AE_LEVEL_AFIFO_WRAP_DA3, AE_LEVEL_AFIFO_WRAP_DA3,
				BIT_WIDTH_10, e_watermark);
}

void audif_aempty_ap_mask_enable(bool enable)
{
	uint16_t aempty_ap_mask_l;
	uint16_t aempty_ap_mask_r;

	if (enable) {
		aempty_ap_mask_l = 0x0;
		aempty_ap_mask_r = 0x0;
	} else {
		aempty_ap_mask_l = 0x1;
		aempty_ap_mask_r = 0x1;
	}

	audif_reg_val_write(AFULL_AEMPTY_INTR_MASK, AEMPTY_AP_L_MASK,
				BIT_WIDTH_1, aempty_ap_mask_l);
	audif_reg_val_write(AFULL_AEMPTY_INTR_MASK, AEMPTY_AP_R_MASK,
				BIT_WIDTH_1, aempty_ap_mask_r);
}

void audif_afull_ar_mask_enable(bool enable)
{
	uint16_t afull_ar_mask_l;
	uint16_t afull_ar_mask_r;

	if (enable) {
		afull_ar_mask_l = 0x0;
		afull_ar_mask_r = 0x0;
	} else {
		afull_ar_mask_l = 0x1;
		afull_ar_mask_r = 0x1;
	}

	audif_reg_val_write(AFULL_AEMPTY_INTR_MASK, AFULL_AR_L_MASK,
				BIT_WIDTH_1, afull_ar_mask_l);
	audif_reg_val_write(AFULL_AEMPTY_INTR_MASK, AFULL_AR_R_MASK,
				BIT_WIDTH_1, afull_ar_mask_r);
}

void audif_aempty_da3_mask_enable(bool enable)
{
	uint16_t aempty_da3_mask;

	if (enable)
		aempty_da3_mask = 0x0;
	else
		aempty_da3_mask = 0x1;

	audif_reg_val_write(AFULL_AEMPTY_INTR_MASK, AEMPTY_DA3_MASK,
				BIT_WIDTH_1, aempty_da3_mask);
}

void audif_ad_fifo_enable_ar(bool enable)
{
	uint16_t ar_fifo_enable;

	if (enable)
		ar_fifo_enable = SW_ON;
	else
		ar_fifo_enable = SW_OFF;

	audif_reg_val_write(AD_FIFO_ENABLE, AR_FIFO_ENABLE,
				BIT_WIDTH_1, ar_fifo_enable);
}

bool audif_ap_fifo_full(void)
{
	uint32_t ret = 0;

	ret = audif_bit_read(AFIFO_STATUS_AP_L, 31);
	if (ret) {
		AUD_LOG_DBG(AUD_COMM, "ap_l full = %x", ret);
		return true;
	}

	ret = audif_bit_read(AFIFO_STATUS_AP_R, 31);
	if (ret) {
		AUD_LOG_DBG(AUD_COMM, "ap_r full = %x", ret);
		return true;
	}

	return false;
}

bool audif_da3_fifo_full(void)
{
	if (audif_bit_read(AFIFO_STATUS_DA3, 31)) {
		AUD_LOG_DBG(AUD_COMM, "da3 full");
		return true;
	}

	return false;
}

void audif_da3_i2s_tx_cfg(void)
{
	uint32_t val = (1UL << PATH_CLR_DA3) | (1UL << IIS11_CLR);
	/*clear da3 fifo*/
	audif_reg_write32(PATH_IIS_CLR, val);
}

void audif_dac_src_module_config(enum audif_dac_src_type_t type,
	enum audif_dac_src_mode_t dac_src_mode, uint16_t src_sw)
{
	uint16_t mode = dac_src_mode;
	uint16_t mode_bit = 0;

	switch (type) {
	case AUDIF_AP_DAC_SRC:
		if (mode != AUDIF_DAC_SRC_BYPASS)
			audif_bit_set(AUDIF_DAC_SRC_CFG, AP_DAC_SRC_SW);
		mode_bit = AP_DAC_SRC_MODE;
		break;
	case AUDIF_DAC0_SRC:
		if (mode != AUDIF_DAC_SRC_BYPASS)
			audif_bit_set(AUDIF_DAC_SRC_CFG, DAC0_SRC_SW);
		mode_bit = DAC0_SRC_MODE;
		break;
	case AUDIF_DAC1_SRC:
		if (mode != AUDIF_DAC_SRC_BYPASS)
			audif_bit_set(AUDIF_DAC_SRC_CFG, DAC1_SRC_SW);
		mode_bit = DAC1_SRC_MODE;
		break;
	case AUDIF_DAC1_BT_SRC:
		mode = AUDIF_DAC_SRC_BYPASS;
		mode_bit = DAC1_BT_SRC_MODE;
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "ERROR");
		break;
	}

	if (src_sw == AUDIF_DAC_SRC_SW_ON)
		audif_reg_val_write(AUDIF_DAC_SRC_CFG, mode_bit, BIT_WIDTH_4, mode);
	else
		audif_bit_clr(AUDIF_DAC_SRC_CFG, type << BIT_WIDTH_3);
}

void audif_dac_format_config(struct data_type *type)
{
	int ap_format;

	ap_format = type->data_format;

	switch (ap_format) {
	case FORMAT_16BIT:
		audif_reg_val_write(AUDIF_DAC_FORMAT_CFG, AP_DAC_FORMAT,
				BIT_WIDTH_2, LOW_16BIT);
		break;
	case FORMAT_24BIT:
		audif_reg_val_write(AUDIF_DAC_FORMAT_CFG, AP_DAC_FORMAT,
				BIT_WIDTH_2, LOW_24BIT);
		break;
	case FORMAT_32BIT:
		audif_reg_val_write(AUDIF_DAC_FORMAT_CFG, AP_DAC_FORMAT,
				BIT_WIDTH_2, HIGH_24BIT);
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "unsupport format cfg");
		break;
	}
}

void audif_src_daap_set(bool enable, uint16_t ap_src_mode)
{
/* AP SRC  0:48000->48000;1:44100->48000;2:32000->48000;3:24000->48000;
 * 4:22050->48000;5:16000->48000;6:12000->48000;7:11025->48000;8:8000->48000;
 */
	uint16_t ap_dac_src_sw;

	if (enable == TRUE)
		ap_dac_src_sw = SW_ON;
	else
		ap_dac_src_sw = SW_OFF;

	audif_reg_val_write(AUDIF_DAC_SRC_CFG, AP_DAC_SRC_SW,
				BIT_WIDTH_1, ap_dac_src_sw);
	audif_reg_val_write(AUDIF_DAC_SRC_CFG, AP_DAC_SRC_MODE,
				BIT_WIDTH_4, ap_src_mode);
	audif_dac_src_module_config(AUDIF_AP_DAC_SRC, ap_src_mode, ap_dac_src_sw);
}

void audif_ar_control_mux_src_set(bool enable, uint16_t ar_src_mode)
{
//MUX_AR 0:0,1:adc0_l,2:adc1_l,3:adc2_l
/*
 * AR_SRC 0:48000->48000;  1:48000->44100;	2:48000->32000;	3:48000->24000;
 * 4:48000->22050;	5:48000->16000;	6:48000->12000;   7:48000->11025;	 8:48000->8000;
 */
	uint16_t ar_src_sw;

	if (enable == TRUE)
		ar_src_sw = SW_ON;
	else
		ar_src_sw = SW_OFF;

	audif_reg_val_write(AUDIF_AR_CFG, AR_SRC_MODE, BIT_WIDTH_4, ar_src_mode);
	audif_reg_val_write(AUDIF_AR_CFG, AR_SRC_SW, BIT_WIDTH_1, ar_src_sw);
}

void audif_daap_dg_control_set(bool enable, uint16_t daap_dg_l, uint16_t daap_dg_r)
{
	uint16_t daap_dg_en;

	if (enable == TRUE)
		daap_dg_en = SW_ON;
	else
		daap_dg_en = SW_OFF;

	audif_reg_val_write(AUDIF_AP_DG_CFG, DAC_AP_DG_L, BIT_WIDTH_8, daap_dg_l);
	audif_reg_val_write(AUDIF_AP_DG_CFG, DAC_AP_DG_R, BIT_WIDTH_8, daap_dg_r);
	audif_reg_val_write(AUDIF_AP_DG_CFG, DAC_AP_DG_EN, BIT_WIDTH_1, daap_dg_en);
}

int audif_fifo_status_ar_l_get(void)
{
	int size;

	size = (audif_reg_read32(AFIFO_STATUS_AR_L) >> BIT_WIDTH_18) & 0x3FF;

	return size;
}

void audif_ap_format_config(struct data_type *type)
{
/* TODO: bypass src just for verify, will remove later */
	int ap_sample;
	uint32_t val = (1UL << PATH_CLR_AP) | (1UL << IIS13_CLR);

	AUD_LOG_DBG(AUD_COMM, "audif");

	ap_sample = type->data_sample;
	switch (ap_sample) {
	case SAMPLE_8000:
		audif_src_daap_set(TRUE, SRC_8000_TO_48000);
		break;
	case SAMPLE_12000:
		audif_src_daap_set(TRUE, SRC_12000_TO_48000);
		break;
	case SAMPLE_16000:
		audif_src_daap_set(TRUE, SRC_16000_TO_48000);
		break;
	case SAMPLE_24000:
		audif_src_daap_set(TRUE, SRC_24000_TO_48000);
		break;
	case SAMPLE_32000:
		audif_src_daap_set(TRUE, SRC_32000_TO_48000);
		break;
	case SAMPLE_44100:
		audif_src_daap_set(TRUE, SRC_44100_TO_48000);
		break;
	case SAMPLE_48000:
		audif_src_daap_set(TRUE, SRC_48000_TO_48000);
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "unsupport sample");
		audif_src_daap_set(FALSE, SRC_48000_TO_48000);
		break;
	}

	/*clear ap fifo*/
	audif_reg_write32(PATH_IIS_CLR, val);

	audif_dac_format_config(type);
}

void audif_ar_format_config(struct data_type *type)
{
	int ar_sample;

	AUD_LOG_DBG_LIM(AUD_COMM, "audif");
	ar_sample = type->data_sample;

	switch (ar_sample) {
	case SAMPLE_8000:
		audif_ar_control_mux_src_set(TRUE, SRC_48000_TO_8000);
		break;
	case SAMPLE_12000:
		audif_ar_control_mux_src_set(TRUE, SRC_48000_TO_12000);
		break;
	case SAMPLE_16000:
		audif_ar_control_mux_src_set(TRUE, SRC_48000_TO_16000);
		break;
	case SAMPLE_24000:
		audif_ar_control_mux_src_set(TRUE, SRC_48000_TO_24000);
		break;
	case SAMPLE_32000:
		audif_ar_control_mux_src_set(TRUE, SRC_48000_TO_32000);
		break;
	case SAMPLE_44100:
		audif_ar_control_mux_src_set(TRUE, SRC_48000_TO_44100);
		break;
	case SAMPLE_48000:
		audif_ar_control_mux_src_set(FALSE, SRC_AR_48000_TO_48000);
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unsupport sample");
		audif_ar_control_mux_src_set(FALSE, SRC_AR_48000_TO_48000);
		break;
	}

	/*clear ar fifo*/
	audif_bit_set(PATH_IIS_CLR, PATH_CLR_AR);

	/* FPGA stage: ADC DG set 18db */
	audif_reg_write32(AUDIF_ADC0_DG_CFG, 0x1);
}

/* write ap fifo */
void audif_ap_fifo_write(uint32_t data_l, uint32_t data_r)
{
	audif_reg_write32(AP_FIFO_L, data_l);
	audif_reg_write32(AP_FIFO_R, data_r);
}

void audif_da3_fifo_write(uint32_t data)
{
	audif_reg_write32(DA3_FIFO, data);
}

/* read ar fifo */
void audif_ar_fifo_read(uint32_t *data_l, uint32_t *data_r)
{
	*data_l = audif_reg_read32(AR_FIFO_L);
	*data_r = audif_reg_read32(AR_FIFO_R);
}

void audif_enable_dma(void)
{
	audif_reg_val_write(DMA_REQ_EN, DMA_REQ_EN_BIT, BIT_WIDTH_1, 1);
}

void audif_disable_dma(void)
{
	audif_reg_val_write(DMA_REQ_EN, DMA_REQ_EN_BIT, BIT_WIDTH_1, 0);
}

static int xr_audif_ap_config_dma_chan(uint16_t ch)
{
	int ret;
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AP];
	struct xr_dma_peripheral_config audif_peri_cfg;

	audif_peri_cfg.dma_per_cfg_flag = USE_DMA_PER_CFG;
	audif_peri_cfg.custom_msize_flag = DMA_CHAN_CUSTOM_MSIZE;
	audif_peri_cfg.dst_msize = DMA_MSIZE_BURST_TRANS_LEN_256;
	audif_peri_cfg.src_msize = DMA_MSIZE_BURST_TRANS_LEN_256;
	audif_peri_cfg.per_hw_handshake_flag = DMA_CHAN_CUSTOM_HW_SH;
	if (ch == DMA_CH_L) {
		audif_peri_cfg.per_hw_handshake = DMA_AP_L_HANDSHAKE_NUM;
		dev_info->dma_cfg.dst_addr = DMA_AP_FIFO_L;
	} else {
		audif_peri_cfg.per_hw_handshake = DMA_AP_R_HANDSHAKE_NUM;
		dev_info->dma_cfg.dst_addr = DMA_AP_FIFO_R;
	}

	dev_info->dma_cfg.peripheral_config = &audif_peri_cfg;
	dev_info->dma_cfg.peripheral_size = sizeof(audif_peri_cfg);
	dev_info->dma_cfg.dst_addr_width = DMA_SLAVE_BUSWIDTH_4_BYTES;
	dev_info->dma_cfg.direction = DMA_MEM_TO_DEV;
	ret = dmaengine_slave_config(dev_info->chan, &dev_info->dma_cfg);

	return ret;
}

static void xr_audif_ap_dma_callback(void *param)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AP];

	atomic_inc(&dev_info->dma_flag);

	AUD_LOG_DBG_LIM(AUD_COMM, "tx_r=%u", atomic_read(&dev_info->read));

	if (xr_audif_ap_handle_chan())
		schedule_work(&dev_info->audif_work);
}

int xr_audif_ap_handle_chan(void)
{
	int ret = 0;
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AP];

	if (dev_info->is_dma_active == true) {
		if ((atomic_read(&dev_info->dma_flag) & 0x1) == 0) {
			AUD_LOG_DBG_LIM(AUD_COMM, "l");
			atomic_inc(&dev_info->read);
			xr_audif_ap_dma_start(DMA_CH_L);
			ret = 1;
		} else {
			AUD_LOG_DBG_LIM(AUD_COMM, "r");
			xr_audif_ap_dma_start(DMA_CH_R);
		}
	} else
		AUD_LOG_INFO_LIM(AUD_COMM, "dma de-active");

	return ret;
}

//ch: 0->left, 1->right
int xr_audif_ap_dma_start(uint16_t ch)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AP];

	dma_cookie_t tx_cookie;
	dma_addr_t phy_addr;
	int ret = 0;
	unsigned long flags = 0;

	ret = xr_audif_ap_config_dma_chan(ch);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_CORE, "can't configure tx channel");
		return ret;
	}

	phy_addr = dev_info->phy_addr + (atomic_read(&dev_info->read) % dev_info->dma_buf_num)
		* dev_info->dma_buf_size;

	spin_lock_irqsave(&dev_info->spinlock, flags);
	if (dev_info->is_dma_active == false) {
		spin_unlock_irqrestore(&dev_info->spinlock, flags);
		return 0;
	}
	if (ch == DMA_CH_L) {
		dev_info->dma_desc = dmaengine_prep_slave_single(
			dev_info->chan, phy_addr, dev_info->dma_buf_size / AUDIF_WR_CH,
				DMA_MEM_TO_DEV, DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
	} else {
		/* calc right channel address */
		phy_addr += dev_info->dma_buf_size / AUDIF_WR_CH;

		dev_info->dma_desc = dmaengine_prep_slave_single(
			dev_info->chan, phy_addr, dev_info->dma_buf_size / AUDIF_WR_CH,
			DMA_MEM_TO_DEV, DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
	}

	if (!dev_info->dma_desc) {
		AUD_LOG_ERR(AUD_COMM, "Not able to get desc for DMA xfer, TX");
		spin_unlock_irqrestore(&dev_info->spinlock, flags);
		return -1;
	}

	dev_info->dma_desc->callback = xr_audif_ap_dma_callback;
	dev_info->dma_desc->callback_param = NULL;

	tx_cookie = dmaengine_submit(dev_info->dma_desc);

	spin_unlock_irqrestore(&dev_info->spinlock, flags);
	ret = dma_submit_error(tx_cookie);
	if (ret) {
		dmaengine_terminate_sync(dev_info->chan);
		AUD_LOG_ERR(AUD_COMM, "dmaengine_submit err, TX");
		return ret;
	}

	dma_async_issue_pending(dev_info->chan);

	return 0;
}

void xr_audif_ap_dma_stop(void)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AP];
	unsigned long flags = 0;

	spin_lock_irqsave(&dev_info->spinlock, flags);
	dmaengine_terminate_all(dev_info->chan);
	spin_unlock_irqrestore(&dev_info->spinlock, flags);
}

static int xr_audif_ar_config_dma_chan(uint16_t ch)
{
	int ret;
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AR];
	struct xr_dma_peripheral_config audif_peri_cfg;

	audif_peri_cfg.dma_per_cfg_flag = USE_DMA_PER_CFG;
	audif_peri_cfg.per_hw_handshake_flag = DMA_CHAN_CUSTOM_HW_SH;

	if (ch == DMA_CH_L) {
		audif_peri_cfg.per_hw_handshake = DMA_AR_L_HANDSHAKE_NUM;
		dev_info->dma_cfg.src_addr = DMA_AR_FIFO_L;
	} else {
		audif_peri_cfg.per_hw_handshake = DMA_AR_R_HANDSHAKE_NUM;
		dev_info->dma_cfg.src_addr = DMA_AR_FIFO_R;
	}

	dev_info->dma_cfg.peripheral_config = &audif_peri_cfg;
	dev_info->dma_cfg.peripheral_size = sizeof(audif_peri_cfg);
	dev_info->dma_cfg.src_addr_width = DMA_SLAVE_BUSWIDTH_4_BYTES;
	dev_info->dma_cfg.direction = DMA_DEV_TO_MEM;
	ret = dmaengine_slave_config(dev_info->chan, &dev_info->dma_cfg);

	return ret;
}

static void xr_audif_ar_dma_callback(void *param)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AR];

	atomic_inc(&dev_info->dma_flag);
	if ((atomic_read(&dev_info->dma_flag) % 100) == 0)
		AUD_LOG_INFO(AUD_COMM, "rx_w=%u", atomic_read(&dev_info->write));

	if (xr_audif_ar_handle_chan())
		schedule_work(&dev_info->audif_work);
}

int xr_audif_ar_handle_chan(void)
{
	int ret = 0;
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AR];

	if (dev_info->is_dma_active == true) {
		if ((atomic_read(&dev_info->dma_flag) & 0x1) == 0) {
			AUD_LOG_DBG_LIM(AUD_COMM, "l");
			atomic_inc(&dev_info->write);
			xr_audif_ar_dma_start(DMA_CH_L);
			ret = 1;
		} else {
			AUD_LOG_DBG_LIM(AUD_COMM, "r");
			xr_audif_ar_dma_start(DMA_CH_R);
		}
	} else
		AUD_LOG_INFO_LIM(AUD_COMM, "dma de-active");

	return ret;
}

int xr_audif_ar_dma_start(uint16_t ch)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AR];

	dma_cookie_t rx_cookie;
	dma_addr_t phy_addr;
	int ret = 0;
	unsigned long flags = 0;

	ret = xr_audif_ar_config_dma_chan(ch);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_CORE, "can't configure rx channel");
		return ret;
	}

	phy_addr = dev_info->phy_addr + (atomic_read(&dev_info->write) % dev_info->dma_buf_num) * dev_info->dma_buf_size;

	spin_lock_irqsave(&dev_info->spinlock, flags);
	if (dev_info->is_dma_active == false) {
		spin_unlock_irqrestore(&dev_info->spinlock, flags);
		return 0;
	}
	if (ch == DMA_CH_L) {
		dev_info->dma_desc = dmaengine_prep_slave_single(
			dev_info->chan, phy_addr, dev_info->dma_buf_size / AUDIF_WR_CH,
			DMA_DEV_TO_MEM, DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
	} else {
		/* calc right channel address */
		phy_addr += dev_info->dma_buf_size / AUDIF_WR_CH;

		dev_info->dma_desc = dmaengine_prep_slave_single(
			dev_info->chan, phy_addr, dev_info->dma_buf_size / AUDIF_WR_CH,
			DMA_DEV_TO_MEM, DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
	}

	if (!dev_info->dma_desc) {
		AUD_LOG_ERR(AUD_COMM, "Not able to get desc for DMA xfer, RX");
		spin_unlock_irqrestore(&dev_info->spinlock, flags);
		return -1;
	}

	dev_info->dma_desc->callback = xr_audif_ar_dma_callback;
	dev_info->dma_desc->callback_param = NULL;

	rx_cookie = dmaengine_submit(dev_info->dma_desc);
	spin_unlock_irqrestore(&dev_info->spinlock, flags);

	ret = dma_submit_error(rx_cookie);
	if (ret) {
		dmaengine_terminate_sync(dev_info->chan);
		AUD_LOG_ERR(AUD_COMM, "dmaengine_submit err, RX");
		return ret;
	}

	dma_async_issue_pending(dev_info->chan);

	return 0;
}

void xr_audif_ar_dma_stop(void)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_AR];
	unsigned long flags = 0;

	spin_lock_irqsave(&dev_info->spinlock, flags);
	dmaengine_terminate_all(dev_info->chan);
	spin_unlock_irqrestore(&dev_info->spinlock, flags);
}

int xr_audif_da3_config_dma_chan(void)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_DA3];
	int ret;

	dev_info->dma_cfg.dst_addr = DMA_DA3_FIFO;
	dev_info->dma_cfg.dst_addr_width = DMA_SLAVE_BUSWIDTH_4_BYTES;
	dev_info->dma_cfg.direction = DMA_MEM_TO_DEV;
	ret = dmaengine_slave_config(dev_info->chan, &dev_info->dma_cfg);

	return ret;
}

static void xr_audif_da3_dma_callback(void *data)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_DA3];

	AUD_LOG_DBG_LIM(AUD_COMM, "da3 dma cb");

	if (dev_info->is_dma_active == true) {
		atomic_inc(&dev_info->read);
		xr_audif_da3_dma_start();
		schedule_work(&dev_info->audif_work);
	}
}

int xr_audif_da3_dma_start(void)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_DA3];
	dma_addr_t phy_addr;
	int ret = 0;
	unsigned long flags = 0;

	phy_addr = dev_info->phy_addr + (atomic_read(&dev_info->read) % dev_info->dma_buf_num)
			* dev_info->dma_buf_size;

	spin_lock_irqsave(&dev_info->spinlock, flags);
	if (dev_info->is_dma_active == false) {
		spin_unlock_irqrestore(&dev_info->spinlock, flags);
		return 0;
	}
	dev_info->dma_desc = dmaengine_prep_slave_single(
			dev_info->chan, phy_addr, dev_info->dma_buf_size,
			DMA_MEM_TO_DEV, DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
	if (!dev_info->dma_desc) {
		AUD_LOG_ERR(AUD_COMM, "Not able to get desc for DMA xfer, RX");
		spin_unlock_irqrestore(&dev_info->spinlock, flags);
		return -1;
	}

	dev_info->dma_desc->callback = xr_audif_da3_dma_callback;
	dev_info->dma_desc->callback_param = (void *)dev_info;

	dev_info->cookie = dmaengine_submit(dev_info->dma_desc);
	spin_unlock_irqrestore(&dev_info->spinlock, flags);
	ret = dma_submit_error(dev_info->cookie);
	if (ret) {
		dmaengine_terminate_sync(dev_info->chan);
		AUD_LOG_ERR(AUD_COMM, "dmaengine_submit err, da3");
		return ret;
	}

	dma_async_issue_pending(dev_info->chan);

	return 0;
}

void xr_audif_da3_dma_stop(void)
{
	struct audif_dev_info *dev_info = &audifDev.dev_info[AUDIF_DA3];
	unsigned long flags = 0;

	AUD_LOG_DBG(AUD_COMM, "da3 dma stop");

	spin_lock_irqsave(&dev_info->spinlock, flags);

	dmaengine_terminate_all(dev_info->chan);

	spin_unlock_irqrestore(&dev_info->spinlock, flags);
}

int audif_clk_status_read(void __iomem *power_state, void __iomem *clk_state)
{
	return 0;
}

void __iomem *audsys_power_state_get(void)
{
	return NULL;
}

void __iomem *audif_clk_state_get(void)
{
	return NULL;
}

