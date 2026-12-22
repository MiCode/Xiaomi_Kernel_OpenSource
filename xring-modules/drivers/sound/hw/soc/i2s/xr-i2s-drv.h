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

#ifndef XR_I2S_DEV_
#define XR_I2S_DEV_

#include <linux/types.h>
#include <linux/interrupt.h>

#include <linux/dmaengine.h>
#include <linux/dma-mapping.h>
#include <linux/scatterlist.h>

#include <sound/pcm.h>

#include "V3/xr-i2s-interface.h"

#define IIS_WR_BYTES 4
#define IIS_WR_CH 2

#define I2S_PORTS_MAX       2
#define I2S_DMA_MAX_MSGS	7
#define I2S_RX_FIFO         (ACPU_PERI_I2S16 + DSP_IIS_RX_FIFO)
#define TEST_I2S16_RX_DDR   0x492d1800
#define TEST_I2S16_RX_DDR_LEN   0x4B000


#define I2S_INTERFACE_SAMPLE			(2048000)
#define I2S_INTERFACE_WIDTH				(32)
#define I2S_INTERFACE_CHANNEL			(1)
#define I2S16_FIFO_FULL_WATERMARK		(640)
#define I2S16_FIFO_EMPTY_WATERMARK		(320)
#define I2S16_TASK_PERIOD				(320)
#define I2S17_FIFO_FULL_WATERMARK		(320)
#define I2S17_FIFO_EMPTY_WATERMARK		(320)
#define I2S17_TASK_PERIOD				(320)

typedef void(*i2s_data_cb)(void *priv);
typedef void (*xr_i2s_cb)(void *priv);

enum i2s_port_type {
	AP_MI2S16 = 0,
	AP_MI2S17,
};

struct dma_rx_msgs {
	uint32_t index;
	uint8_t *dma_buf;
};

struct i2s_dma_priv {
	unsigned int use_dma;

	struct dma_chan	*tx_fifo_chan;
	struct dma_chan	*rx_fifo_chan;
	struct scatterlist tx_data_cmd_sg;
	struct scatterlist rx_data_sg[I2S_DMA_MAX_MSGS];
	uint16_t dma_tx_msg_idx;
	uint16_t dma_rx_msg_idx;
	uint16_t *dma_tx_buf;
	struct dma_rx_msgs	dma_rx_msgs[I2S_DMA_MAX_MSGS];
	struct dma_slave_config	tx_config;
	struct dma_slave_config	rx_config;
	struct dma_async_tx_descriptor *rx_desc;
	struct dma_async_tx_descriptor *tx_desc;
};

struct xr_i2s_drv_ops {
	int (*startup)(i2s_data_cb cb, void *priv);
	int (*shutdown)(void *priv);
	int (*trigger_start)(void *priv);
	int (*trigger_stop)(void *priv);
	int (*write)(void *priv, void *vir_addr, u64 phy_addr, size_t size);
	int (*read)(void *priv, void *vir_addr, u64 phy_addr, size_t size);
	int (*get_fifo_size)(void *priv, unsigned int dir);
};

struct i2s_drv_priv {
	struct device *dev;
	void __iomem *crg_regmap;
	void __iomem *regmap;
	unsigned int irq;
	int irq_enable;
	struct mutex lock;
	unsigned int chan_dir;
	struct param_type interface_type;
	uint16_t ae_watermark;
	uint16_t af_watermark;
	uint16_t task_period;
	uint16_t sample_nums;
	uint16_t buf_nums;
	enum i2s_ms_mode_type ms_mode;
	enum i2s_mode_type i2s_mode;

	struct i2s_dma_priv *dma_p;
	uint32_t r_buf_len;
	uint32_t p_buf_len;
	dma_addr_t fifo_dma_addr;
	void *rx_addr;
	uint16_t period_len;

	struct xr_i2s_drv_ops *ops;
	i2s_data_cb cb;

	xr_i2s_cb i2s_cb;
	void *priv;
	atomic_t read;
	struct work_struct i2s_work;

};

struct xr_i2s_dev {
	struct device *dev;
	void __iomem *crg_regmap;
	void __iomem *regmap[I2S_PORTS_MAX];
	unsigned int irq[I2S_PORTS_MAX];
	struct i2s_dma_priv *i2s_dma;

	dma_addr_t fifo_dma_addr;
};

struct i2s_drv_priv *i2s_drv_get(enum i2s_port_type port_id);
int xr_audio_i2s_init(void);
void xr_audio_i2s_exit(void);
uint16_t xr_i2s16_use_dma_mode_get(void);
void xr_i2s16_use_dma_mode_set(uint16_t val);
int xr_i2s_register(xr_i2s_cb cb, void *priv);
void xr_i2s_para_set(struct snd_pcm_runtime *runtime, void *priv);

#endif

