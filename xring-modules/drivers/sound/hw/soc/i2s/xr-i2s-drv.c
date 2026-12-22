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
#include <linux/version.h>

#include "xr-i2s-drv.h"

void xr_i2s_para_set(struct snd_pcm_runtime *runtime, void *priv)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;

	drv_p->sample_nums = runtime->period_size;
	drv_p->buf_nums = runtime->periods;
	drv_p->p_buf_len = drv_p->sample_nums * IIS_WR_BYTES * IIS_WR_CH;
	drv_p->r_buf_len = drv_p->p_buf_len * drv_p->buf_nums;
	drv_p->rx_addr = runtime->dma_area;
	drv_p->fifo_dma_addr = runtime->dma_addr;
}
EXPORT_SYMBOL(xr_i2s_para_set);

int xr_i2s_register(xr_i2s_cb cb, void *priv)
{
	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);

	i2s_p->i2s_cb = cb;
	i2s_p->priv = priv;

	return 0;
}
EXPORT_SYMBOL(xr_i2s_register);

static void xr_i2s_dma_callback(void *priv)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;

	schedule_work(&drv_p->i2s_work);

}

static int xr_i2s_drv_dma_config(struct i2s_drv_priv *drv_p)
{
	dma_cookie_t rx_cookie;
	int ret;

	AUD_DRV_LOG("addr= 0x%llx, rlen=%u, plen=%u",
			drv_p->fifo_dma_addr, drv_p->r_buf_len, drv_p->p_buf_len);
	drv_p->dma_p->rx_desc = dmaengine_prep_dma_cyclic(
					drv_p->dma_p->rx_fifo_chan,
					drv_p->fifo_dma_addr,
					drv_p->r_buf_len,
					drv_p->p_buf_len,
					DMA_DEV_TO_MEM,
					DMA_PREP_INTERRUPT | DMA_CTRL_ACK);

	if (!drv_p->dma_p->rx_desc) {
		AUD_DRV_LOG("Not able to get desc for DMA xfer, RX\n");
		goto rx_pre_error;
	}

	drv_p->dma_p->rx_desc->callback = xr_i2s_dma_callback;
	drv_p->dma_p->rx_desc->callback_param = (void *)drv_p;

	rx_cookie = dmaengine_submit(drv_p->dma_p->rx_desc);
	ret = dma_submit_error(rx_cookie);
	if (ret) {
		dmaengine_terminate_sync(drv_p->dma_p->rx_fifo_chan);
		AUD_DRV_LOG("dmaengine_submit err, RX\n");
		goto rx_submit_error;
	}

	AUD_DRV_LOG("done.");
	return 0;

rx_submit_error:
	rx_cookie = 0;
rx_pre_error:
	drv_p->dma_p->rx_desc = NULL;

	return -EINVAL;
}

static void xr_i2s_drv_dma_trigger(struct i2s_drv_priv *drv_p)
{
	dma_async_issue_pending(drv_p->dma_p->rx_fifo_chan);
}

static int xr_i2s_drv_dma_deconfig(struct i2s_drv_priv *drv_p)
{
	AUD_DRV_LOG("enter.");
	dmaengine_terminate_sync(drv_p->dma_p->rx_fifo_chan);
	AUD_DRV_LOG("done.");

	return 0;
}

static int xr_i2s_drv_startup(i2s_data_cb cb, void *priv)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;
	struct i2s_interface_priv i2s_data = {0};

	AUD_DRV_LOG("enter.");
	if (!priv) {
		AUD_DRV_LOG("invalid i2s drv priv data.");
		return -EINVAL;
	}

	if (!cb) {
		AUD_DRV_LOG("invalid cb func.");
		return -EINVAL;
	}

	if ((!drv_p->regmap) || (!drv_p->crg_regmap))
		return -EINVAL;

	drv_p->cb = cb;
	i2s_data.regmap = drv_p->regmap;
	i2s_data.crg_regmap = drv_p->crg_regmap;
	i2s_data.interface_type = &drv_p->interface_type;
	i2s_data.ae_watermark = drv_p->ae_watermark;
	i2s_data.af_watermark = drv_p->af_watermark;
	i2s_data.task_period = drv_p->task_period;
	i2s_data.ms_mode = drv_p->ms_mode;
	i2s_data.i2s_mode = drv_p->i2s_mode;
	i2s_data.use_dma = drv_p->dma_p->use_dma;
	i2s_startup(&i2s_data);

	AUD_DRV_LOG("done.");
	return 0;
}

static int xr_i2s_drv_shutdown(void *priv)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;
	struct i2s_interface_priv i2s_data = {0};

	AUD_DRV_LOG("enter.");

	if (!drv_p->regmap) {
		AUD_DRV_LOG("regmap is NULL.");
		return -EINVAL;
	}
	i2s_data.regmap = drv_p->regmap;
	i2s_shutdown(&i2s_data);

	if (!drv_p->dma_p->use_dma) {
		if (drv_p->irq_enable) {
			disable_irq_nosync(drv_p->irq);
			mutex_lock(&drv_p->lock);
			drv_p->irq_enable = 0;
			mutex_unlock(&drv_p->lock);
		}
	}

	AUD_DRV_LOG("done.");
	return 0;
}

static int xr_i2s_drv_trigger_start(void *priv)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;
	struct i2s_interface_priv i2s_data = {0};

	AUD_DRV_LOG("enter.");

	if (drv_p->dma_p->use_dma) {
		if (drv_p->irq_enable) {
			disable_irq_nosync(drv_p->irq);
			mutex_lock(&drv_p->lock);
			drv_p->irq_enable = 0;
			mutex_unlock(&drv_p->lock);
		}
		xr_i2s_drv_dma_config(drv_p);
	} else {
		if (!drv_p->irq_enable) {
			enable_irq(drv_p->irq);
			mutex_lock(&drv_p->lock);
			drv_p->irq_enable = 1;
			mutex_unlock(&drv_p->lock);
		}
	}

	if (!drv_p->regmap) {
		AUD_DRV_LOG("regmap is NULL.");
		return -EINVAL;
	}
	i2s_data.regmap = drv_p->regmap;
	i2s_trigger_start(&i2s_data);
	if (drv_p->dma_p->use_dma)
		xr_i2s_drv_dma_trigger(drv_p);

	AUD_DRV_LOG("done.");
	return 0;
}

static int xr_i2s_drv_trigger_stop(void *priv)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;
	struct i2s_interface_priv i2s_data = {0};

	AUD_DRV_LOG("enter.");

	if (!drv_p->regmap) {
		AUD_DRV_LOG("regmap is NULL.");
		return -EINVAL;
	}
	i2s_data.regmap = drv_p->regmap;
	i2s_trigger_stop(&i2s_data);
	if (drv_p->dma_p->use_dma)
		xr_i2s_drv_dma_deconfig(drv_p);

	AUD_DRV_LOG("done.");
	return 0;
}

static int xr_i2s_drv_write(void *priv,
	void *vir_addr, u64 phy_addr, size_t size)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;
	struct i2s_interface_priv i2s_data = {0};

	i2s_data.regmap = drv_p->regmap;
	/* write data to i2s fifo */
	i2s_write(&i2s_data);

	return 0;
}

static int xr_i2s_drv_read(void *priv,
	void *vir_addr, u64 phy_addr, size_t size)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;
	struct i2s_interface_priv i2s_data = {0};
	int read_size = 0;

	i2s_data.regmap = drv_p->regmap;
	i2s_data.read_vaddr = vir_addr;
	i2s_data.read_size = size;
	i2s_data.sample_nums = drv_p->sample_nums;
	/* read data from i2s fifo */
	read_size = i2s_read(&i2s_data);

	return read_size;
}

static int xr_i2s_drv_get_fifo_size(void *priv,
	unsigned int dir)
{
	struct i2s_drv_priv *drv_p = (struct i2s_drv_priv *)priv;
	struct i2s_interface_priv i2s_data = {0};
	int fifo_size = 0;

	AUD_DRV_LOG("enter.");
	i2s_data.regmap = drv_p->regmap;
	/* read fifo size from i2s fifo */
	return fifo_size;
}

struct xr_i2s_drv_ops i2s_drv_ops = {
	.startup = xr_i2s_drv_startup,
	.shutdown = xr_i2s_drv_shutdown,
	.trigger_start = xr_i2s_drv_trigger_start,
	.trigger_stop = xr_i2s_drv_trigger_stop,
	.write = xr_i2s_drv_write,
	.read = xr_i2s_drv_read,
	.get_fifo_size = xr_i2s_drv_get_fifo_size,
};

static struct i2s_drv_priv i2s_drv_priv_table[] = {
	/* mi2s16 interface param */
	{
		.interface_type = {
			.sample_rate = I2S_INTERFACE_SAMPLE,
			.bit_width = I2S_INTERFACE_WIDTH,
			.channel_num = I2S_INTERFACE_CHANNEL,
		},
		.ae_watermark = I2S16_FIFO_EMPTY_WATERMARK,
		.af_watermark = I2S16_FIFO_FULL_WATERMARK,
		.task_period = I2S16_TASK_PERIOD,
		.ms_mode = I2S_SLAVE_MODE,
		.i2s_mode = TDM_MODE,
		.ops = &i2s_drv_ops,
	},
	/* mi2s17 interface param */
	{
		.interface_type = {
			.sample_rate = I2S_INTERFACE_SAMPLE,
			.bit_width = I2S_INTERFACE_WIDTH,
			.channel_num = I2S_INTERFACE_CHANNEL,
		},
		.ae_watermark = I2S17_FIFO_EMPTY_WATERMARK,
		.af_watermark = I2S17_FIFO_FULL_WATERMARK,
		.task_period = I2S17_TASK_PERIOD,
		.ms_mode = I2S_SLAVE_MODE,
		.i2s_mode = TDM_MODE,
		.ops = &i2s_drv_ops,
	},
};

uint16_t xr_i2s16_use_dma_mode_get(void)
{
	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);

	return i2s_p->dma_p->use_dma;
}
EXPORT_SYMBOL(xr_i2s16_use_dma_mode_get);

void xr_i2s16_use_dma_mode_set(uint16_t val)
{
	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);

	i2s_p->dma_p->use_dma = val;
}
EXPORT_SYMBOL(xr_i2s16_use_dma_mode_set);

struct i2s_drv_priv *i2s_drv_get(enum i2s_port_type port_id)
{
	struct i2s_drv_priv *i2s_drv;

	if ((port_id < 0) || (port_id > AP_MI2S17)) {
		AUD_DRV_LOG("invalid port id:%d.", port_id);
		return NULL;
	}

	i2s_drv = &i2s_drv_priv_table[port_id];
	return i2s_drv;
}
EXPORT_SYMBOL(i2s_drv_get);

static void xr_i2s_fifo_workqueue(struct work_struct *work)
{
	struct i2s_drv_priv *drv_p = i2s_drv_get(AP_MI2S16);
	struct i2s_interface_priv i2s_data = {0};

	if (!drv_p->regmap) {
		AUD_DRV_LOG("regmap is NULL.");
		return;
	}
	i2s_data.regmap = drv_p->regmap;

	if (i2s_drv_priv_table[AP_MI2S16].cb) {
		i2s_drv_priv_table[AP_MI2S16].cb(drv_p);
		if (!drv_p->dma_p->use_dma)
			i2s_trigger_start(&i2s_data);
	}
}

static irqreturn_t xr_i2s_drv_handler(int irqno, void *dev)
{
	struct i2s_drv_priv *drv_p = i2s_drv_get(AP_MI2S16);
	struct i2s_interface_priv i2s_data = {0};

	if (!drv_p->regmap) {
		AUD_DRV_LOG("regmap is NULL.");
		return -1;
	}
	i2s_data.regmap = drv_p->regmap;
	i2s_trigger_stop(&i2s_data);

	schedule_work(&i2s_drv_priv_table[AP_MI2S16].i2s_work);

	return IRQ_HANDLED;
}

static int xr_i2s_dma_init(struct xr_i2s_dev *dev_p)
{
	struct i2s_dma_priv *i2s_dma = NULL;
	int chan_count, ret;

	AUD_DRV_LOG("enter.");

	if (!dev_p) {
		AUD_DRV_LOG("invalid parameter.\n");
		return -EINVAL;
	}

	if (!dev_p->dev->of_node) {
		AUD_DRV_LOG("invalid dev node.\n");
		return -EINVAL;
	}

	i2s_dma = devm_kzalloc(dev_p->dev, sizeof(struct i2s_dma_priv), GFP_KERNEL);
	if (!i2s_dma)
		return -ENOMEM;

	dev_p->i2s_dma = i2s_dma;

	chan_count = of_property_count_strings(dev_p->dev->of_node, "dma-names");
	if (chan_count < 0)
		return chan_count;

	i2s_dma->rx_fifo_chan = dma_request_chan(dev_p->dev, "rx");
	if (IS_ERR(i2s_dma->rx_fifo_chan)) {
		ret = PTR_ERR(i2s_dma->rx_fifo_chan);
		AUD_DRV_LOG("can't get the rx channel, %d\n", ret);
		i2s_dma->rx_fifo_chan = NULL;
		return ret;
	}

	i2s_dma->rx_config.src_addr = I2S_RX_FIFO;
	i2s_dma->rx_config.src_addr_width = DMA_SLAVE_BUSWIDTH_4_BYTES;
	i2s_dma->rx_config.direction = DMA_DEV_TO_MEM;
	ret = dmaengine_slave_config(i2s_dma->rx_fifo_chan, &i2s_dma->rx_config);
	if (ret < 0) {
		AUD_DRV_LOG("can't configure rx channel (%d)\n", ret);
		goto i2s_ch_request_error;
	}

	i2s_dma->use_dma = 1;

	return 0;

i2s_ch_request_error:
	dma_release_channel(i2s_dma->rx_fifo_chan);

	return ret;
}

static void xr_i2s_pdata_init(struct xr_i2s_dev *dev_p)
{
	struct i2s_interface_priv i2s_data = {0};

	AUD_DRV_LOG("enter.");
	i2s_drv_priv_table[AP_MI2S16].crg_regmap = dev_p->crg_regmap;
	i2s_drv_priv_table[AP_MI2S16].regmap = dev_p->regmap[AP_MI2S16];
	i2s_drv_priv_table[AP_MI2S16].irq = dev_p->irq[AP_MI2S16];
	i2s_drv_priv_table[AP_MI2S16].dma_p = dev_p->i2s_dma;
	i2s_drv_priv_table[AP_MI2S16].dev = dev_p->dev;

	mutex_init(&i2s_drv_priv_table[AP_MI2S16].lock);

	i2s_drv_priv_table[AP_MI2S16].irq_enable = 1;

	INIT_WORK(&i2s_drv_priv_table[AP_MI2S16].i2s_work, xr_i2s_fifo_workqueue);

	i2s_data.regmap = dev_p->regmap[AP_MI2S16];
	i2s_data.crg_regmap = dev_p->crg_regmap;
}

static int xr_i2s_dev_probe(struct platform_device *pdev)
{
	struct xr_i2s_dev *adev;

	AUD_DRV_LOG("dev name %s", dev_name(&pdev->dev));
	adev = devm_kzalloc(&pdev->dev, sizeof(struct xr_i2s_dev), GFP_KERNEL);
	if (!adev)
		return -ENOMEM;

	adev->dev = &pdev->dev;
	platform_set_drvdata(pdev, adev);

	adev->crg_regmap = ioremap(ACPU_PERI_CRG, ACPU_PERI_CRG_SIZE);
	AUD_DRV_LOG("crg reg=%p", adev->crg_regmap);
	if (IS_ERR(adev->crg_regmap)) {
		AUD_DRV_LOG("iomap error");
		return PTR_ERR(adev->crg_regmap);
	}

	adev->regmap[AP_MI2S16] = ioremap(ACPU_PERI_I2S16, ACPU_PERI_I2S16_SIZE);
	AUD_DRV_LOG("i2s16 reg=%p", adev->regmap[AP_MI2S16]);
	if (IS_ERR(adev->regmap[AP_MI2S16])) {
		AUD_DRV_LOG("iomap error");
		return PTR_ERR(adev->regmap[AP_MI2S16]);
	}

	adev->irq[AP_MI2S16] = irq_of_parse_and_map(pdev->dev.of_node, 0);
	AUD_DRV_LOG("irq: %d", adev->irq[AP_MI2S16]);

	if (request_irq(adev->irq[AP_MI2S16], xr_i2s_drv_handler,
			IRQF_TRIGGER_HIGH, "xring-audio-i2s-drv", (void *)&pdev->dev)) {
		AUD_DRV_LOG("request_irq error");
		return -EINVAL;
	}

	xr_i2s_dma_init(adev);
	xr_i2s_pdata_init(adev);

	AUD_DRV_LOG("end.");
	return 0;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_i2s_dev_remove(struct platform_device *pdev)
{
	struct xr_i2s_dev *adev = platform_get_drvdata(pdev);

	free_irq(adev->irq[AP_MI2S16], &pdev->dev);
}
#else
static int xr_i2s_dev_remove(struct platform_device *pdev)
{
	struct xr_i2s_dev *adev = platform_get_drvdata(pdev);

	free_irq(adev->irq[AP_MI2S16], &pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_i2s_dt_match[] = {
	{ .compatible = "xring,audio-i2s-drv", },
	{},
};

static struct platform_driver xr_i2s_driver = {
	.driver = {
		.name = "xr-i2s",
		.owner = THIS_MODULE,
		.of_match_table = xr_i2s_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_i2s_dev_probe,
	.remove = xr_i2s_dev_remove,
};

int xr_audio_i2s_init(void)
{
	return platform_driver_register(&xr_i2s_driver);
}

void xr_audio_i2s_exit(void)
{
	platform_driver_unregister(&xr_i2s_driver);
}

MODULE_DESCRIPTION("XR AUDIO HW I2S");
MODULE_LICENSE("Dual BSD/GPL");
