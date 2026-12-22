/* SPDX-License-Identifier: GPL-2.0-only
 *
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

#ifndef XR_AUDIF_HW_
#define XR_AUDIF_HW_

#include <asm/bitops.h>
#include <linux/types.h>
#include <linux/interrupt.h>
#include <linux/workqueue.h>
#include <linux/dmaengine.h>
#include <linux/dma-mapping.h>
#include <linux/spinlock.h>
#include <dt-bindings/xring/platform-specific/audio_crg.h>
#include <dt-bindings/xring/platform-specific/dma/xr_dma_consumer.h>

#include "xr-audio-log.h"
#include "xr-audif-reg.h"

extern void __iomem *xr_audif_reg_get(void);

typedef void(*audif_data_cb)(void *priv);

enum {
	FALSE = 0,
	TRUE = 1,
};

#define DMA_MODE_DEFAULT (1)

#define U32_DATA_LEN	2
#define AUD_IF_BASE_ADDR_VIR

#define DMA_AP_FIFO_L 0xCE84C800
#define DMA_AP_FIFO_R 0xCE84C804
#define DMA_AR_FIFO_L 0xCE84C820
#define DMA_AR_FIFO_R 0xCE84C824
#define DMA_DA3_FIFO  0xCE84C81C

#define DMA_AP_L_HANDSHAKE_NUM 29
#define DMA_AP_R_HANDSHAKE_NUM 30
#define DMA_AR_L_HANDSHAKE_NUM 32
#define DMA_AR_R_HANDSHAKE_NUM 33

#define AUDIF_WR_BYTES 4
#define AUDIF_WR_CH 2

#define DMA_CH_L 0
#define DMA_CH_R 1

#define INIT_VALUE    (0x0)
#define SW_OFF        (0x0)
#define SW_ON         (0x1)

enum bit_width {
	BIT_WIDTH_1 = 1,
	BIT_WIDTH_2,
	BIT_WIDTH_3,
	BIT_WIDTH_4,
	BIT_WIDTH_5,
	BIT_WIDTH_6,
	BIT_WIDTH_7,
	BIT_WIDTH_8,
	BIT_WIDTH_9,
	BIT_WIDTH_10,
	BIT_WIDTH_11,
	BIT_WIDTH_12,
	BIT_WIDTH_13,
	BIT_WIDTH_14,
	BIT_WIDTH_15,
	BIT_WIDTH_16,
	BIT_WIDTH_17,
	BIT_WIDTH_18,
	BIT_WIDTH_24 = 24,
	BIT_WIDTH_25,
	BIT_WIDTH_26,
	BIT_WIDTH_27,
	BIT_WIDTH_28,
	BIT_WIDTH_29,
	BIT_WIDTH_30,
	BIT_WIDTH_31,
	BIT_WIDTH_32 = 32,
};

enum audif_iis_t {
	AUDIF_IIS0 = 0,
	AUDIF_IIS1,
	AUDIF_IIS2,
	AUDIF_IIS3,
};



enum audif_dac_src_mode_t {
	AUDIF_DAC_SRC_BYPASS = 0,
	AUDIF_DAC_SRC_44_1K_2_48K,
	AUDIF_DAC_SRC_32K_2_48K,
	AUDIF_DAC_SRC_24K_2_48K,
	AUDIF_DAC_SRC_22_05K_2_48K,
	AUDIF_DAC_SRC_16K_2_48K,
	AUDIF_DAC_SRC_12K_2_48K,
	AUDIF_DAC_SRC_11_025K_2_48K,
	AUDIF_DAC_SRC_8K_2_48K = 8,
	AUDIF_DAC_SRC_96K_2_48K
};

enum audif_dac_src_sw_t {
	AUDIF_DAC_SRC_SW_OFF = 0,
	AUDIF_DAC_SRC_SW_ON
};

enum iis_mode_enable_t {
	PCM_ENABLE = 1,
	IIS_ENABLE,
	TDM_ENABLE,
};

enum audif_iis_fsync_bit_t {
	IIS_FSYNC_BIT_16 = 0,
	IIS_FSYNC_BIT_24,
	IIS_FSYNC_BIT_32,
	IIS_FSYNC_BIT_RESERVED,
};

enum audif_dac1_bt_src_mode_t {
	AUDIF_BTSRC_48K_2_48K = 0,
	AUDIF_BTSRC_48K_2_32K,
	AUDIF_BTSRC_48K_2_16K,
	AUDIF_BTSRC_48K_2_8K,
};

enum audif_dac1_bt_src_sw_t {
	AUDIF_DAC1_BT_SRC_OFF = 0,
	AUDIF_DAC1_BT_SRC_ON
};

enum audif_i2s_tx_sel_t {
	AUDIF_I2S_TX_SEL_NULL = 0,
	AUDIF_I2S_TX_SEL_DAC0,
	AUDIF_I2S_TX_SEL_DAC1,
	AUDIF_I2S_TX_SEL_DAC2,
};

enum audif_iis_channel_num_t {
	ADUIF_IIS_CHN_NUM_RESERVED = 0,
	ADUIF_IIS_CHN_NUM_2,
	ADUIF_IIS_CHN_NUM_3,
	ADUIF_IIS_CHN_NUM_4,
	ADUIF_IIS_CHN_NUM_5,
	ADUIF_IIS_CHN_NUM_6,
	ADUIF_IIS_CHN_NUM_7,
	ADUIF_IIS_CHN_NUM_8 = 7,
};

enum audif_iis_format_t {
	AUDIF_IIS_FORMAT_16BIT = 0,
	AUDIF_IIS_FORMAT_32BIT,
};

enum audif_da0_ap_fifo_select_t {
	AUDIF_DA0_FIFO_ONLY = 0,
	AUDIF_DAAP_FIFO_ONLY,
	AUDIF_DA0_ADD_AP_FIFO,
	AUDIF_DA0_AP_OFF,
};

enum audif_da1_bt_fifo_select_t {
	AUDIF_DA1_FIFO_ONLY = 0,
	AUDIF_BT_FIFO_ONLY,
	AUDIF_DA1_BT_OFF,
};

enum audif_adx_i2s_sel_t {
	AUDIF_ADX_I2S0_L = 1,
	AUDIF_ADX_I2S0_R,
	AUDIF_ADX_I2S1_L,
	AUDIF_ADX_I2S1_R,
	AUDIF_ADX_I2S2_L,
	AUDIF_ADX_I2S2_R,
	AUDIF_ADX_I2S3_L,
	AUDIF_ADX_I2S3_R = 8,
};

enum audif_dac_src_type_t {
	AUDIF_DAC0_SRC = 0,
	AUDIF_DAC1_SRC,
	AUDIF_AP_DAC_SRC,
	AUDIF_DAC1_BT_SRC = 3
};

enum audif_ap_src_type_t {
	SRC_48000_TO_48000 = 0,
	SRC_44100_TO_48000,
	SRC_32000_TO_48000,
	SRC_24000_TO_48000,
	SRC_22050_TO_48000,
	SRC_16000_TO_48000,
	SRC_12000_TO_48000,
	SRC_11025_TO_48000,
	SRC_8000_TO_48000,
};

enum audif_ar_src_type_t {
	SRC_AR_48000_TO_48000 = 0,
	SRC_48000_TO_44100,
	SRC_48000_TO_32000,
	SRC_48000_TO_24000,
	SRC_48000_TO_22050,
	SRC_48000_TO_16000,
	SRC_48000_TO_12000,
	SRC_48000_TO_11025,
	SRC_48000_TO_8000,
};

enum audif_data_sample_type_t {
	SAMPLE_8000 = 0,
	SAMPLE_12000,
	SAMPLE_16000,
	SAMPLE_24000,
	SAMPLE_32000,
	SAMPLE_44100,
	SAMPLE_48000,
};

enum audif_ap_format_cfg_type_t {
	LOW_16BIT = 0,
	HIGH_16BIT,
	LOW_24BIT,
	HIGH_24BIT,
};

enum audif_data_format_type_t {
	FORMAT_8BIT = 0,
	FORMAT_16BIT,
	FORMAT_24BIT,
	FORMAT_32BIT,
};

enum audif_data_channel_type_t {
	CHANNEL_1 = 1,
	CHANNEL_2,
};

enum audif_device_t {
	AUDIF_AP = 0,
	AUDIF_AR,
	AUDIF_DA3,
	AUDIF_PATH_MAX,
};

struct data_type {
	enum audif_data_sample_type_t data_sample;
	enum audif_data_format_type_t data_format;
	enum audif_data_channel_type_t data_channel;
};

struct audif_dev_info {
	unsigned int irqno;
	int irq_enable;
	struct mutex lock;

	audif_data_cb cb;
	struct work_struct audif_work;
	struct data_type type;

	struct acore_stream *strm;

	struct dma_chan *chan;
	uint32_t dma_msg_idx;
	struct dma_slave_config dma_cfg;
	struct dma_async_tx_descriptor *dma_desc;
	/* da3 */
	dma_cookie_t cookie;
	size_t da3_p_size;

	/* DMA address of the buffer in memory */
	dma_addr_t phy_addr;
	void *virt_addr;

	atomic_t write;
	atomic_t read;
	atomic_t dma_flag;
	size_t dma_buf_size;
	uint16_t dma_buf_num;
	struct mutex dma_lock;
	bool is_dma_active;
	spinlock_t spinlock;
};

struct xr_audif_dev {
	struct device *dev;
	void __iomem *reg;
	void __iomem *audsys_poweroff_state;
	void __iomem *audif_clk_state;

	// audif data transmission mode switch（0: default（cpu mode），1: dma mode）
	uint16_t dma_mode;

	struct audif_dev_info dev_info[AUDIF_PATH_MAX];
};

struct xr_audif_dev *xr_audif_dev_get(void);
void audif_fifo_empty_watermark_ap_set(uint16_t ap_empty_watermark);
void audif_fifo_full_watermark_ar_set(uint16_t ar_full_watermark);
void audif_fifo_empty_watermark_da3_set(uint16_t e_watermark);
void audif_aempty_ap_mask_enable(bool enable);
void audif_afull_ar_mask_enable(bool enable);
void audif_aempty_da3_mask_enable(bool enable);
void audif_ad_fifo_enable_ar(bool enable);
bool audif_ap_fifo_full(void);
bool audif_da3_fifo_full(void);

void audif_da3_i2s_tx_cfg(void);
void audif_dac_src_module_config(enum audif_dac_src_type_t type,
	enum audif_dac_src_mode_t dac_src_mode, uint16_t src_sw);
void audif_dac_format_config(struct data_type *type);
void audif_src_daap_set(bool enable, uint16_t ap_src_mode);
void audif_ar_control_mux_src_set(bool enable, uint16_t ar_src_mode);
void audif_daap_dg_control_set(bool enable, uint16_t daap_dg_l, uint16_t daap_dg_r);

int audif_fifo_status_ar_l_get(void);

void audif_ap_format_config(struct data_type *type);
void audif_ar_format_config(struct data_type *type);

void audif_ap_fifo_write(uint32_t data_l, uint32_t data_r);
void audif_da3_fifo_write(uint32_t data);
void audif_ar_fifo_read(uint32_t *data_l, uint32_t *data_r);

void audif_enable_dma(void);
void audif_disable_dma(void);
int xr_audif_da3_config_dma_chan(void);
int xr_audif_ap_handle_chan(void);
int xr_audif_ar_handle_chan(void);
int xr_audif_ap_dma_start(uint16_t ch);
int xr_audif_ar_dma_start(uint16_t ch);
int xr_audif_da3_dma_start(void);
void xr_audif_ap_dma_stop(void);
void xr_audif_ar_dma_stop(void);
void xr_audif_da3_dma_stop(void);

int audif_clk_status_read(void __iomem *power_state, void __iomem *clk_state);
void __iomem *audsys_power_state_get(void);
void __iomem *audif_clk_state_get(void);


#endif

