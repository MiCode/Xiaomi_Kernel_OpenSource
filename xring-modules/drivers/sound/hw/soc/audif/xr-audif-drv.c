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
#include <linux/dma-mapping.h>
#include <linux/dma-buf.h>
#include <linux/types.h>
#include <linux/time.h>
#include <linux/ktime.h>
#include <linux/delay.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/interrupt.h>
#include <linux/of_device.h>
#include <linux/of_address.h>
#include <linux/version.h>

#include "xr-audif-drv.h"

#include "xr-acore-utils.h"
#include "adsp_boot_driver.h"

#define DRV_NAME "xr-audif"

#define AUDIF_FIFO_EMPTY_VALUE			(0)
#define AUDIF_FIFO_FULL_WATERMARK		(384)
#define AUDIF_FIFO_FULL_VALUE			(512)

/* period_size must large than AUDIF_FIFO_AP_EMPTY_MS * sample_rate */
#define AUDIF_AP_FIFO_EMPTY_MS			(5)
uint16_t audif_ap_fifo_empty_ms =  AUDIF_AP_FIFO_EMPTY_MS;

typedef void (*audif_handle_func_t)(void *priv);
static audif_handle_func_t audif_ar_handle_funcs[] = {
	xr_audif_ar_cpu_trigger,  // cpu mode
	xr_audif_ar_dma_handle    // dma mode
};
static audif_handle_func_t audif_ap_handle_funcs[] = {
	xr_audif_ap_cpu_trigger,  // cpu mode
	xr_audif_ap_dma_handle    // dma mode
};

static audif_handle_func_t audif_da3_handle_funcs[] = {
	xr_audif_da3_cpu_trigger,  // cpu mode
	xr_audif_da3_dma_handle    // dma mode
};

/******************************************************************************/
/************************************************************************
 * function: xr_audif_data_type_fill
 * description: fill data type info.
 * parameter:
 *		ac_strm : stream instance
 *		type : stream data type info
 * return:
 ************************************************************************/
void xr_audif_data_type_fill(struct stream_format *fmt, struct data_type *type)
{
	if (!fmt || !type) {
		AUD_LOG_ERR(AUD_CORE, "format or type is NULL");
		return;
	}

	/* fill sample rate info */
	switch (fmt->samples) {
	case SAMPLERATE_8K:
		type->data_sample = SAMPLE_8000;
		break;
	case SAMPLERATE_12K:
		type->data_sample = SAMPLE_12000;
		break;
	case SAMPLERATE_16K:
		type->data_sample = SAMPLE_16000;
		break;
	case SAMPLERATE_24K:
		type->data_sample = SAMPLE_24000;
		break;
	case SAMPLERATE_32K:
		type->data_sample = SAMPLE_32000;
		break;
	case SAMPLERATE_441K:
		type->data_sample = SAMPLE_44100;
		break;
	case SAMPLERATE_48K:
		type->data_sample = SAMPLE_48000;
		break;
	default:
		type->data_sample = SAMPLE_48000;
		AUD_LOG_INFO_LIM(AUD_CORE, "unsupport sample rate:%d", fmt->samples);
		break;
	}

	/* fill format info */
	switch (fmt->bit_width) {
	case PCM_FORMAT_8BIT:
		type->data_format = FORMAT_8BIT;
		break;
	case PCM_FORMAT_16BIT:
		type->data_format = FORMAT_16BIT;
		break;
	case PCM_FORMAT_24BIT:
		type->data_format = FORMAT_24BIT;
		break;
	case PCM_FORMAT_32BIT:
		type->data_format = FORMAT_32BIT;
		break;
	default:
		type->data_format = FORMAT_16BIT;
		AUD_LOG_INFO_LIM(AUD_CORE, "unsupport format:%d",
			fmt->bit_width);
		break;
	}

	/* fill channel info */
	switch (fmt->channels) {
	case CHANNEL_MONO:
		type->data_channel = CHANNEL_1;
		break;
	case CHANNEL_STEREO:
		type->data_channel = CHANNEL_2;
		break;
	default:
		type->data_channel = CHANNEL_2;
		AUD_LOG_INFO_LIM(AUD_CORE, "unsupport channel:%d ",
			fmt->channels);
		break;
	}
}

void __iomem *xr_audif_reg_get(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	return audifdev->reg;
}

uint16_t xr_audif_ap_fifo_empty_ms_get(void)
{
	return audif_ap_fifo_empty_ms;
}
EXPORT_SYMBOL(xr_audif_ap_fifo_empty_ms_get);

void xr_audif_ap_fifo_empty_ms_set(uint16_t val)
{
	audif_ap_fifo_empty_ms = val;
}
EXPORT_SYMBOL(xr_audif_ap_fifo_empty_ms_set);

uint16_t xr_audif_use_dma_mode_get(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	return audifdev->dma_mode;
}
EXPORT_SYMBOL(xr_audif_use_dma_mode_get);

void xr_audif_use_dma_mode_set(uint16_t val)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	audifdev->dma_mode = val;
}
EXPORT_SYMBOL(xr_audif_use_dma_mode_set);

static void xr_audif_dma_status_set(bool status, enum audif_device_t audifval)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[audifval];

	dev_info->is_dma_active = status;
}

void xr_audif_dma_ap_lock(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AP];

	mutex_lock(&dev_info->dma_lock);
}

void xr_audif_dma_ap_unlock(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AP];

	mutex_unlock(&dev_info->dma_lock);
}

void xr_audif_dma_ar_lock(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AR];

	mutex_lock(&dev_info->dma_lock);
}

void xr_audif_dma_ar_unlock(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AR];

	mutex_unlock(&dev_info->dma_lock);
}

static void xr_audif_dma_da3_lock(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_DA3];

	mutex_lock(&dev_info->dma_lock);
}

static void xr_audif_dma_da3_unlock(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_DA3];

	mutex_unlock(&dev_info->dma_lock);
}

int xr_audif_ap_dma_alloc(struct acore_stream *ac_strm)
{
	int a_size;
	int ret = 0;
	struct data_type type = {0};
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AP];

	xr_audif_data_type_fill(&ac_strm->fmt, (struct data_type *)&type);
	memcpy(&dev_info->type, (struct data_type *)&type, sizeof(struct data_type));

	if (!xr_audif_use_dma_mode_get()) {
		AUD_LOG_INFO(AUD_COMM, "not dma mode");
		return 0;
	}

	atomic_set(&dev_info->write, 0);
	atomic_set(&dev_info->read, 0);
	atomic_set(&dev_info->dma_flag, 0);
	xr_audif_dma_status_set(true, AUDIF_AP);

	dev_info->dma_buf_num = ac_strm->smem.periods_num;

	dev_info->dma_buf_size = ac_strm->smem.periods_size * AUDIF_WR_BYTES * AUDIF_WR_CH;

	a_size = dev_info->dma_buf_size * dev_info->dma_buf_num;

	dev_info->virt_addr = dma_alloc_coherent(audifdev->dev, a_size,
			&dev_info->phy_addr, GFP_KERNEL);
	if (!dev_info->virt_addr) {
		AUD_LOG_ERR(AUD_COMM, "audif dma alloc failed");
		ret = -1;
	}

	AUD_LOG_INFO(AUD_COMM, "addr=0x%llx, virt_addr=%p",
		(uint64_t)dev_info->phy_addr, dev_info->virt_addr);

	return ret;
}
EXPORT_SYMBOL(xr_audif_ap_dma_alloc);

void xr_audif_ap_dma_free(void)
{
	int a_size;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AP];

	if (!xr_audif_use_dma_mode_get()) {
		AUD_LOG_INFO(AUD_COMM, "not dma mode");
		return;
	}

	if (dev_info->virt_addr) {
		a_size = dev_info->dma_buf_size * dev_info->dma_buf_num;
		dma_free_coherent(audifdev->dev, a_size,
				dev_info->virt_addr, dev_info->phy_addr);
		dev_info->virt_addr = NULL;
		dev_info->phy_addr = 0;
	}
}
EXPORT_SYMBOL(xr_audif_ap_dma_free);

void xr_audif_ap_register(audif_data_cb cb, void *priv)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AP];

	dev_info->cb = cb;
	dev_info->strm = priv;

	if (xr_audif_use_dma_mode_get() == 0) {
		if (!dev_info->irq_enable) {
			enable_irq(dev_info->irqno);
			mutex_lock(&dev_info->lock);
			dev_info->irq_enable = 1;
			mutex_unlock(&dev_info->lock);
		}
	} else {
		if (dev_info->irq_enable) {
			disable_irq_nosync(dev_info->irqno);
			mutex_lock(&dev_info->lock);
			dev_info->irq_enable = 0;
			mutex_unlock(&dev_info->lock);
		}
	}
}

int xr_audif_ap_unregister(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AP];

	dev_info->cb = NULL;
	dev_info->strm = NULL;

	if (xr_audif_use_dma_mode_get() == 0) {
		if (dev_info->irq_enable) {
			disable_irq_nosync(dev_info->irqno);
			mutex_lock(&dev_info->lock);
			dev_info->irq_enable = 0;
			mutex_unlock(&dev_info->lock);
		}
	}

	return 0;
}

/************************************************************************
 * function: xr_audif_ap_done
 * description: trigger callback function when one block buffer playback
 *		completed.
 * parameter:
 *		ac_strm : stream instance
 *		p_buf : data buffer info
 * return:
 ************************************************************************/
static void xr_audif_ap_done(struct acore_stream *ac_strm, struct buf_blk p_buf)
{
	struct rsp_payload payload = {0};
	struct buf_blk *bufinfo = (struct buf_blk *)&payload.payload.buf_info;

	payload.opCode = OP_PLAYBACK_COPY;
	bufinfo->phy_addr = (uint64_t)p_buf.phy_addr;
	bufinfo->size = p_buf.size;
	bufinfo->result = RSP_MSG_OK;

	/* update block number */
	atomic_inc(&ac_strm->rel_block_no);

	if (ac_strm->cb)
		ac_strm->cb(ac_strm->sess_id, ac_strm->priv, payload);
}

/************************************************************************
 * function: xr_audif_ap_buf_put
 * description: put buffer to data list
 * parameter:
 *		ac_strm : stream instance
 *		p_buf : data buffer info
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_audif_ap_buf_put(struct acore_stream *ac_strm, struct buf_blk p_buf)
{
	int ret = EOK;
	struct data_list_node *data_node = NULL;
	int blk_num = 0;
	int blk_buf_bytes = 0;
	int i = 0;

	if (ac_strm->strm_dir != STRM_DIR_PLAYBACK) {
		AUD_LOG_ERR_LIM(AUD_CORE, "dir(%d) unexpect.", ac_strm->strm_dir);
		return -EINVAL;
	}

	blk_buf_bytes = ac_strm->smem.periods_size * ac_strm->fmt.channels
		* ac_strm->fmt.bit_width / 8;
	blk_num = p_buf.size / blk_buf_bytes;

	for (i = 0; i < blk_num; i++) {
		data_node = kzalloc(sizeof(struct data_list_node), GFP_KERNEL);
		if (!data_node) {
			AUD_LOG_ERR_LIM(AUD_CORE, "alloc data node failure.");
			return -ENOMEM;
		}

		/* fill data node info */
		data_node->p_buf.vir_addr = p_buf.vir_addr + (i * blk_buf_bytes);
		data_node->p_buf.phy_addr = p_buf.phy_addr + (i * blk_buf_bytes);
		data_node->p_buf.size = blk_buf_bytes;
		data_node->p_buf.result = 0;

		if (xr_audif_use_dma_mode_get()) {
			xr_audif_ap_dma_data_set(data_node->p_buf.vir_addr,
				(uint64_t)data_node->p_buf.phy_addr,
				data_node->p_buf.size);
		}

		mutex_lock(&ac_strm->play_lock);

		/* add data node to tail of list */
		list_add_tail(&data_node->data_list, &ac_strm->strm_data_list);

		mutex_unlock(&ac_strm->play_lock);

		/* update put block number */
		atomic_inc(&ac_strm->put_block_no);

		if ((atomic_read(&ac_strm->put_block_no) % 50) == 1)
			AUD_LOG_DBG(AUD_CORE, "blk_num(%d) size(%d) count(%d)",
				blk_num, p_buf.size, atomic_read(&ac_strm->put_block_no));
	}

	return ret;
}
EXPORT_SYMBOL(xr_audif_ap_buf_put);

/************************************************************************
 * function: xr_audif_ap_data_flush
 * description: flush buffer which in data list
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_audif_ap_data_flush(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct list_head *ptr = NULL;
	struct list_head *next = NULL;
	struct data_list_node *data_node = NULL;

	AUD_LOG_INFO(AUD_CORE, "enter");

	mutex_lock(&ac_strm->play_lock);

	/* release the remain data node */
	list_for_each_safe(ptr, next, &ac_strm->strm_data_list) {
		data_node = list_entry(ptr, struct data_list_node, data_list);
		if (data_node) {
			AUD_LOG_DBG(AUD_CORE, "free node:%llx size:%d",
				(uint64_t)data_node, data_node->p_buf.size);

			list_del(&data_node->data_list);
			kfree(data_node);
		}
	}

	mutex_unlock(&ac_strm->play_lock);

	AUD_LOG_DBG(AUD_CORE, "exit");

	return ret;
}

static int xr_audif_ap_data_frame_get(uint32_t size)
{
	int format, channel;
	uint32_t data_frame = 0;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	format = audifdev->dev_info[AUDIF_AP].type.data_format;
	channel = audifdev->dev_info[AUDIF_AP].type.data_channel;

	switch (format) {
	case FORMAT_16BIT:
		data_frame = size / (2 * channel);
		break;
	case FORMAT_24BIT:
		data_frame = size / (3 * channel);
		break;
	case FORMAT_32BIT:
		data_frame = size / (4 * channel);
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unsupport format");
		data_frame = size / (2 * channel);
		break;
	}

	return data_frame;
}

static inline uint32_t xr_audif_ap_data_l_get(void *data_addr, u64 phy_addr,
			uint32_t count)
{
	uint32_t data_l = 0;
	int format, channel;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	format = audifdev->dev_info[AUDIF_AP].type.data_format;
	channel = audifdev->dev_info[AUDIF_AP].type.data_channel;

	if ((format == FORMAT_16BIT) && (channel == CHANNEL_1))
		data_l = *((uint16_t *)data_addr + count);
	else if ((format == FORMAT_16BIT) && (channel == CHANNEL_2))
		data_l = ((*((uint32_t *)data_addr + count)) & 0xFFFF0000) >> BIT_WIDTH_16;
	else if ((format == FORMAT_24BIT) && (channel == CHANNEL_1))
		data_l = *((uint8_t *)data_addr + count * 3);
	else if ((format == FORMAT_24BIT) && (channel == CHANNEL_2))
		data_l = *((uint8_t *)data_addr + count * 6);
	else if ((format == FORMAT_32BIT) && (channel == CHANNEL_1))
		data_l = *((uint32_t *)data_addr + count);
	else if ((format == FORMAT_32BIT) && (channel == CHANNEL_2))
		data_l = *((uint32_t *)data_addr + count * 2);
	else
		data_l = 0;

	return data_l;
}

static inline uint32_t xr_audif_ap_data_r_get(void *data_addr, u64 phy_addr,
			uint32_t count)
{
	uint32_t data_r = 0;
	int format, channel;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	format = audifdev->dev_info[AUDIF_AP].type.data_format;
	channel = audifdev->dev_info[AUDIF_AP].type.data_channel;

	if ((format == FORMAT_16BIT) && (channel == CHANNEL_1))
		data_r = *((uint16_t *)data_addr + count);
	else if ((format == FORMAT_16BIT) && (channel == CHANNEL_2))
		data_r = (*((uint32_t *)data_addr + count)) & 0x0000FFFF;
	else if ((format == FORMAT_24BIT) && (channel == CHANNEL_1))
		data_r = *((uint8_t *)data_addr + count * 3);
	else if ((format == FORMAT_24BIT) && (channel == CHANNEL_2))
		data_r = *((uint8_t *)data_addr + count * 6 + 3);
	else if ((format == FORMAT_32BIT) && (channel == CHANNEL_1))
		data_r = *((uint32_t *)data_addr + count);
	else if ((format == FORMAT_32BIT) && (channel == CHANNEL_2))
		data_r = *((uint32_t *)data_addr + count * 2 + 1);
	else
		data_r = 0;

	return data_r;
}

/* write ap fifo */
int xr_audif_ap_cpu_write_data(void *vir_addr, u64 phy_addr, size_t fifo_size)
{
	/* 32bit 2ch high 24bit */
	uint32_t data_l, data_r, index;

	if (!vir_addr)
		return 0;

	for (index = 0; index < fifo_size; index++) {
		if (audif_ap_fifo_full() == true)
			udelay(5);

		data_l = xr_audif_ap_data_l_get(vir_addr, phy_addr, index);
		data_r = xr_audif_ap_data_r_get(vir_addr, phy_addr, index);
		audif_ap_fifo_write(data_l, data_r);
	}

	return 0;
}

int xr_audif_ap_dma_data_set(void *vir_addr, u64 phy_addr, size_t size)
{
	/* 32bit 2ch high 24bit */
	uint32_t data_l, data_r, index, t_offset;
	void *base_virt_addr;
	uint32_t frames;
	int write_pos, read_pos;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AP];

	if (!vir_addr)
		return 0;

	write_pos = atomic_read(&dev_info->write);
	read_pos = atomic_read(&dev_info->read);
	if (write_pos < read_pos)
		AUD_LOG_ERR_LIM(AUD_COMM, "underrun");

	xr_audif_dma_ap_lock();
	if (dev_info->virt_addr == NULL) {
		xr_audif_dma_ap_unlock();
		return 0;
	}
	base_virt_addr = dev_info->virt_addr +
		(atomic_read(&dev_info->write) % dev_info->dma_buf_num) * dev_info->dma_buf_size;
	t_offset = dev_info->dma_buf_size / AUDIF_WR_CH;

	frames = dev_info->dma_buf_size / AUDIF_WR_BYTES / AUDIF_WR_CH;
	for (index = 0; index < frames; index++) {
		data_l = xr_audif_ap_data_l_get(vir_addr, phy_addr, index);
		data_r = xr_audif_ap_data_r_get(vir_addr, phy_addr, index);
		*(uint32_t *)(base_virt_addr + 4 * index) = data_l;
		*(uint32_t *)(base_virt_addr + t_offset + 4 * index) = data_r;
	}
	xr_audif_dma_ap_unlock();

	AUD_LOG_DBG_LIM(AUD_COMM, "tx_w=%u", atomic_read(&dev_info->write));

	atomic_inc(&dev_info->write);

	return 0;
}

/************************************************************************
 * function: xr_audif_ap_cpu_trigger
 * description: get data buffer from data list. playback data by audio if.
 * parameter:
 *		priv : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
void xr_audif_ap_cpu_trigger(void *priv)
{
	struct acore_stream *ac_strm = (struct acore_stream *)priv;
	struct data_list_node *data_node = NULL;

	if (ac_strm == NULL) {
		AUD_LOG_INFO(AUD_CORE, "ac_strm is NULL");
		return;
	}

	if (ac_strm->state != ACORE_STATE_RUN) {
		AUD_LOG_INFO(AUD_CORE, "current state = %d", ac_strm->state);
		mdelay(1);
		return;
	}

	mutex_lock(&ac_strm->play_lock);

	/* playback mute data if list empty */
	if (list_empty(&ac_strm->strm_data_list)) {
		AUD_LOG_INFO(AUD_CORE, "under run.");
		mutex_unlock(&ac_strm->play_lock);
		usleep_range(1000, 2000);

		/* TODO: send mute data by audio IF api.
		 * mute data no need trigger playback done.
		 * and exit when stop trigger.
		 */
	} else {
		size_t fifo_size;

		data_node = list_first_entry(&ac_strm->strm_data_list,
			struct data_list_node, data_list);

		/* update current buffer info */
		ac_strm->cur_buf.phy_addr = data_node->p_buf.phy_addr;
		ac_strm->cur_buf.vir_addr = data_node->p_buf.vir_addr;
		ac_strm->cur_buf.size = data_node->p_buf.size;
		ac_strm->cur_buf.result = 0;

		list_del(&data_node->data_list);

		/* free data node resource */
		kfree(data_node);

		fifo_size = xr_audif_ap_data_frame_get(ac_strm->cur_buf.size);
		/* send data by audio IF api */
		xr_audif_ap_cpu_write_data(ac_strm->cur_buf.vir_addr,
			(uint64_t)ac_strm->cur_buf.phy_addr, fifo_size);

		mutex_unlock(&ac_strm->play_lock);

		/* When the length is 0, it is considered as the start of the
		 * first block of data or an illegal data block, and there is
		 * no need to trigger playback done callback.
		 */
		if (ac_strm->cur_buf.size) {
			/* trigger write done to cb handle */
			xr_audif_ap_done(ac_strm, ac_strm->cur_buf);
		}
	}
}

void xr_audif_ap_dma_handle(void *priv)
{
	struct acore_stream *ac_strm = (struct acore_stream *)priv;
	struct data_list_node *data_node = NULL;

	if (ac_strm == NULL) {
		AUD_LOG_INFO(AUD_CORE, "ac_strm is NULL");
		return;
	}

	if (ac_strm->state != ACORE_STATE_RUN) {
		AUD_LOG_INFO(AUD_CORE, "current state = %d", ac_strm->state);
		mdelay(1);
		return;
	}

	mutex_lock(&ac_strm->play_lock);

	/* playback mute data if list empty */
	if (list_empty(&ac_strm->strm_data_list)) {
		AUD_LOG_INFO_LIM(AUD_CORE, "under run.");
		mutex_unlock(&ac_strm->play_lock);
		usleep_range(1000, 2000);

		/* TODO: send mute data by audio IF api.
		 * mute data no need trigger playback done.
		 * and exit when stop trigger.
		 */
	} else {
		data_node = list_first_entry(&ac_strm->strm_data_list,
			struct data_list_node, data_list);

		/* update current buffer info */
		ac_strm->cur_buf.phy_addr = data_node->p_buf.phy_addr;
		ac_strm->cur_buf.vir_addr = data_node->p_buf.vir_addr;
		ac_strm->cur_buf.size = data_node->p_buf.size;
		ac_strm->cur_buf.result = 0;

		list_del(&data_node->data_list);

		/* free data node resource */
		kfree(data_node);

		mutex_unlock(&ac_strm->play_lock);

		/* When the length is 0, it is considered as the start of the
		 * first block of data or an illegal data block, and there is
		 * no need to trigger playback done callback.
		 */
		xr_audif_ap_done(ac_strm, ac_strm->cur_buf);
	}
}

void xr_audif_ap_fifo_workqueue(struct work_struct *work)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AP];

	if (dev_info->cb) {
		dev_info->cb((void *)dev_info->strm);
		if (!xr_audif_use_dma_mode_get())
			audif_aempty_ap_mask_enable(TRUE);
	}
}

irqreturn_t xr_audif_ap_handler(int irqno, void *dev)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	audif_aempty_ap_mask_enable(FALSE);
	schedule_work(&audifdev->dev_info[AUDIF_AP].audif_work);

	return IRQ_HANDLED;
}

int xr_audif_ar_dma_alloc(struct acore_stream *ac_strm)
{
	int a_size;
	int ret = 0;
	struct data_type type = {0};
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AR];

	xr_audif_data_type_fill(&ac_strm->fmt, (struct data_type *)&type);
	memcpy(&dev_info->type, (struct data_type *)&type, sizeof(struct data_type));

	if (xr_audif_use_dma_mode_get() == 0) {
		AUD_LOG_INFO(AUD_COMM, "not dma mode");
		return 0;
	}

	atomic_set(&dev_info->write, 0);
	atomic_set(&dev_info->read, 0);
	atomic_set(&dev_info->dma_flag, 0);
	xr_audif_dma_status_set(true, AUDIF_AR);

	dev_info->dma_buf_num = ac_strm->smem.periods_num;

	dev_info->dma_buf_size = ac_strm->smem.periods_size * AUDIF_WR_BYTES * AUDIF_WR_CH;
	AUD_LOG_INFO(AUD_COMM, "rsize=%ld", dev_info->dma_buf_size);

	a_size = dev_info->dma_buf_size * dev_info->dma_buf_num;

	ret = dma_set_mask_and_coherent(audifdev->dev, DMA_BIT_MASK(64));
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "dma_set_mask_and_coherent failed");
		return -1;
	}

	dev_info->virt_addr = dma_alloc_coherent(audifdev->dev, a_size,
		&dev_info->phy_addr, GFP_KERNEL);
	if (!dev_info->virt_addr) {
		AUD_LOG_ERR(AUD_COMM, "audif dma alloc failed");
		ret = -1;
	}

	AUD_LOG_INFO(AUD_COMM, "addr=0x%llx, virt_addr=%p",
		(uint64_t)dev_info->phy_addr, dev_info->virt_addr);

	return ret;
}
EXPORT_SYMBOL(xr_audif_ar_dma_alloc);

void xr_audif_ar_dma_free(void)
{
	int a_size;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AR];

	if (dev_info->virt_addr) {
		a_size = dev_info->dma_buf_size * dev_info->dma_buf_num;
		dma_free_coherent(audifdev->dev, a_size,
			dev_info->virt_addr, dev_info->phy_addr);
		dev_info->virt_addr = NULL;
		dev_info->phy_addr = 0;
	}
}
EXPORT_SYMBOL(xr_audif_ar_dma_free);

void xr_audif_ar_register(audif_data_cb cb, void *priv)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AR];

	dev_info->cb = cb;
	dev_info->strm = priv;

	if (xr_audif_use_dma_mode_get() == 0) {
		if (!dev_info->irq_enable) {
			enable_irq(dev_info->irqno);
			mutex_lock(&dev_info->lock);
			dev_info->irq_enable = 1;
			mutex_unlock(&dev_info->lock);
		}
	} else {
		if (dev_info->irq_enable) {
			disable_irq_nosync(dev_info->irqno);
			mutex_lock(&dev_info->lock);
			dev_info->irq_enable = 0;
			mutex_unlock(&dev_info->lock);
		}
	}
}

int xr_audif_ar_unregister(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AR];

	dev_info->cb = NULL;
	dev_info->strm = NULL;

	if (xr_audif_use_dma_mode_get() == 0) {
		if (dev_info->irq_enable) {
			disable_irq_nosync(dev_info->irqno);
			mutex_lock(&dev_info->lock);
			dev_info->irq_enable = 0;
			mutex_unlock(&dev_info->lock);
		}
	}

	return 0;
}

/************************************************************************
 * function: xr_audif_ar_done
 * description: trigger callback function when one block buffer capture
 *		completed.
 * parameter:
 *		ac_strm : stream instance
 *		p_buf : buffer info
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
static void xr_audif_ar_done(struct acore_stream *ac_strm, struct buf_blk p_buf)
{
	struct rsp_payload payload = {0};
	struct buf_blk *bufinfo = (struct buf_blk *)&payload.payload.buf_info;

	payload.opCode = OP_CAPTURE_COPY;
	bufinfo->phy_addr = (uint64_t)p_buf.phy_addr;
	bufinfo->size = p_buf.size;
	bufinfo->result = RSP_MSG_OK;

	if (ac_strm->cb)
		ac_strm->cb(ac_strm->sess_id, ac_strm->priv, payload);

	atomic_inc(&ac_strm->rel_block_no);
	ac_strm->total_len += p_buf.size;
}

/************************************************************************
 * function: xr_audif_ar_buf_put
 * description: put empty block buffer to data list.
 * parameter:
 *		ac_strm : stream instance
 *		p_buf : buffer info
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_audif_ar_buf_put(struct acore_stream *ac_strm, struct buf_blk p_buf)
{
	int ret = EOK;
	struct data_list_node *data_node = NULL;
	int blk_num = 0;
	int blk_buf_bytes = 0;
	int i = 0;

	if (ac_strm->strm_dir != STRM_DIR_CAPTURE) {
		AUD_LOG_ERR_LIM(AUD_CORE, "dir(%d) unexpect.",
			ac_strm->strm_dir);
		return -EINVAL;
	}

	blk_buf_bytes = ac_strm->smem.periods_size * ac_strm->fmt.channels
		* ac_strm->fmt.bit_width / 8;
	blk_num = p_buf.size / blk_buf_bytes;
	AUD_LOG_DBG_LIM(AUD_CORE, "blk_num(%d) size(%d) p_size(%d)",
		blk_num, p_buf.size, ac_strm->smem.periods_size);

	for (i = 0; i  < blk_num; i++) {
		data_node = kzalloc(sizeof(struct data_list_node), GFP_KERNEL);
		if (!data_node) {
			AUD_LOG_ERR_LIM(AUD_CORE, "alloc data node failure.");
			return -ENOMEM;
		}

		/* fill data node info */
		data_node->p_buf.vir_addr = p_buf.vir_addr + (i * blk_buf_bytes);
		data_node->p_buf.phy_addr = p_buf.phy_addr + (i * blk_buf_bytes);
		data_node->p_buf.size = blk_buf_bytes;
		data_node->p_buf.result = 0;

		mutex_lock(&ac_strm->cap_lock);
		/* add data node to tail of list */
		list_add_tail(&data_node->data_list, &ac_strm->strm_data_list);
		mutex_unlock(&ac_strm->cap_lock);

		/* update put block number */
		atomic_inc(&ac_strm->put_block_no);
	}

	return ret;
}
EXPORT_SYMBOL(xr_audif_ar_buf_put);

/************************************************************************
 * function: xr_audif_ar_data_flush
 * description: flush buffer node which in data list
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_audif_ar_data_flush(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct list_head *ptr = NULL;
	struct list_head *next = NULL;
	struct data_list_node *data_node = NULL;

	AUD_LOG_INFO_LIM(AUD_CORE, "enter");

	mutex_lock(&ac_strm->cap_lock);

	/* release the remain data node */
	list_for_each_safe(ptr, next, &ac_strm->strm_data_list) {
		data_node = list_entry(ptr, struct data_list_node, data_list);
		if (data_node) {
			list_del(&data_node->data_list);
			/* default len is 0 */
			data_node->p_buf.size = 0;

			AUD_LOG_INFO_LIM(AUD_CORE, "free node(%llx",
				(uint64_t)data_node);
			kfree(data_node);
		}
	}

	mutex_unlock(&ac_strm->cap_lock);

	AUD_LOG_INFO_LIM(AUD_CORE, "exit");

	return ret;
}

static int xr_audif_ar_frame_get(uint32_t size)
{
	int cap_format, cap_channel;
	uint32_t capture_data_frame = 0;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	cap_format = audifdev->dev_info[AUDIF_AR].type.data_format;
	cap_channel = audifdev->dev_info[AUDIF_AR].type.data_channel;

	switch (cap_format) {
	case FORMAT_16BIT:
		capture_data_frame = size / (2 * cap_channel);
		break;
	case FORMAT_24BIT:
		capture_data_frame = size / (3 * cap_channel);
		break;
	case FORMAT_32BIT:
		capture_data_frame = size / (4 * cap_channel);
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unsupport format");
		capture_data_frame = size / (2 * cap_channel);
		break;
	}

	AUD_LOG_DBG_LIM(AUD_COMM, "frame = %d", capture_data_frame);
	return capture_data_frame;
}

static inline void xr_audif_ar_data_set(void *data_addr, u64 phy_addr,
			uint32_t count, uint32_t l_data, uint32_t r_data)
{
	uint32_t data_lr = 0;
	uint32_t data_l = 0;
	uint32_t data_r = 0;
	int cap_format, cap_channel;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	cap_format = audifdev->dev_info[AUDIF_AR].type.data_format;
	cap_channel = audifdev->dev_info[AUDIF_AR].type.data_channel;

	if ((cap_format == FORMAT_16BIT) && (cap_channel == CHANNEL_1)) {
		data_lr = (l_data & 0xFFFF00) >> BIT_WIDTH_8;
		*((uint16_t *)data_addr + count) = (uint16_t)data_lr;
	} else if ((cap_format == FORMAT_16BIT) && (cap_channel == CHANNEL_2)) {
		data_lr = ((l_data & 0xFFFF00) << BIT_WIDTH_8) |
			((r_data & 0xFFFF00) >> BIT_WIDTH_8);
		*((uint32_t *)data_addr + count) = data_lr;
	} else if ((cap_format == FORMAT_24BIT) && (cap_channel == CHANNEL_1)) {
		data_lr = l_data;
		*((uint8_t *)data_addr + count * 3) = data_lr;
	} else if ((cap_format == FORMAT_24BIT) && (cap_channel == CHANNEL_2)) {
		data_l = l_data;
		data_r = r_data;
		*((uint8_t *)data_addr + count * 6) = data_l;
		*((uint8_t *)data_addr + count * 6 + 3) = data_r;
	} else if ((cap_format == FORMAT_32BIT) && (cap_channel == CHANNEL_1)) {
		data_lr = l_data;
		*((uint32_t *)data_addr + count) = data_lr;
	} else if ((cap_format == FORMAT_32BIT) && (cap_channel == CHANNEL_2)) {
		data_l = l_data;
		data_r = r_data;
		*((uint32_t *)data_addr + count * 2) = data_l;
		*((uint32_t *)data_addr + count * 2 + 1) = data_r;
	} else
		AUD_LOG_DBG(AUD_COMM, "format=%d,channel=%d", cap_format, cap_channel);
}

int xr_audif_ar_dma_data_set(void *vir_addr, u64 phy_addr, size_t size)
{
	/* TODO : read data */
	uint32_t data_l, data_r, t_offset;
	uint16_t index, frame_count;
	void *base_virt_addr;
	int write_pos, read_pos;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AR];

	if (!vir_addr)
		return 0;

	frame_count = xr_audif_ar_frame_get(size);

	write_pos = atomic_read(&dev_info->write);
	read_pos = atomic_read(&dev_info->read);
	if (read_pos >= write_pos)
		AUD_LOG_ERR(AUD_COMM, "data exception");

	AUD_LOG_DBG_LIM(AUD_COMM, "rx_r=%u", atomic_read(&dev_info->read));

	xr_audif_dma_ar_lock();
	if (dev_info->virt_addr == NULL) {
		xr_audif_dma_ar_unlock();
		return 0;
	}
	base_virt_addr = dev_info->virt_addr + (atomic_read(&dev_info->read) % dev_info->dma_buf_num) *
			dev_info->dma_buf_size;
	t_offset = dev_info->dma_buf_size / AUDIF_WR_CH;
	for (index = 0; index < frame_count; index++) {
		data_l = *(uint32_t *)(base_virt_addr + index * 4);
		data_r = *(uint32_t *)(base_virt_addr + t_offset + index * 4);
		xr_audif_ar_data_set(vir_addr, phy_addr, index, data_l, data_r);
	}

	xr_audif_dma_ar_unlock();

	atomic_inc(&dev_info->read);

	return frame_count;
}

/* read ar fifo */
int xr_audif_ar_cpu_read_data(void *vir_addr, u64 phy_addr, size_t size)
{
	/* TODO : read data */
	uint32_t data_l, data_r;
	uint16_t index, ar_l_size, a_size, frame_count;

	if (!vir_addr)
		return 0;

	a_size = xr_audif_ar_frame_get(size);
	ar_l_size = audif_fifo_status_ar_l_get();
	frame_count = (a_size <= ar_l_size) ? a_size : ar_l_size;
	for (index = 0; index < frame_count; index++) {
		audif_ar_fifo_read(&data_l, &data_r);
		xr_audif_ar_data_set(vir_addr, phy_addr, index, data_l, data_r);
	}

	return frame_count;
}

/************************************************************************
 * function: xr_audif_ar_cpu_trigger
 * description: get data buffer from data list. capture data by audio if.
 * parameter:
 *		priv : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
void xr_audif_ar_cpu_trigger(void *priv)
{
	struct acore_stream *ac_strm = (struct acore_stream *)priv;
	struct data_list_node *data_node = NULL;
	struct buf_blk p_buf;
	int read_size = 0;

	if (ac_strm == NULL) {
		AUD_LOG_INFO(AUD_CORE, "ac_strm is NULL");
		return;
	}

	mutex_lock(&ac_strm->cap_lock);

	/* drop data if list empty */
	if (list_empty(&ac_strm->strm_data_list)) {
		AUD_LOG_INFO_LIM(AUD_CORE, "over run. size(%d)", read_size);
		mutex_unlock(&ac_strm->cap_lock);
		usleep_range(1000, 2000);
		/* TODO: flush audio IF fifo. */
	} else {
		/* get data node */
		data_node = list_first_entry(&ac_strm->strm_data_list,
				struct data_list_node, data_list);

		/* read data from audio IF fifo */
		read_size = xr_audif_ar_cpu_read_data(data_node->p_buf.vir_addr,
			(uint64_t)data_node->p_buf.phy_addr, data_node->p_buf.size);
		if (read_size <= 0) {
			data_node->p_buf.size = 0;
			mutex_unlock(&ac_strm->cap_lock);
			AUD_LOG_DBG_LIM(AUD_CORE, "read fail. size(%d)", read_size);
		} else {
			list_del(&data_node->data_list);
			data_node->p_buf.size = read_size;

			p_buf.phy_addr = data_node->p_buf.phy_addr;
			p_buf.vir_addr = data_node->p_buf.vir_addr;
			p_buf.size = data_node->p_buf.size;
			p_buf.result = 0;

			AUD_LOG_DBG_LIM(AUD_CORE, "free node(%llx)", (uint64_t)data_node);
			/* free data node resource */
			kfree(data_node);

			mutex_unlock(&ac_strm->cap_lock);

			/* trigger read done to cb handle */
			xr_audif_ar_done(ac_strm, p_buf);
		}
	}
}

void xr_audif_ar_dma_handle(void *priv)
{
	struct acore_stream *ac_strm = (struct acore_stream *)priv;
	struct data_list_node *data_node = NULL;
	struct buf_blk p_buf;
	int read_size = 0;

	if (ac_strm == NULL) {
		AUD_LOG_INFO(AUD_CORE, "ac_strm is NULL");
		return;
	}

	mutex_lock(&ac_strm->cap_lock);

	/* drop data if list empty */
	if (list_empty(&ac_strm->strm_data_list)) {
		AUD_LOG_INFO_LIM(AUD_CORE, "over run. size(%d)", read_size);
		mutex_unlock(&ac_strm->cap_lock);
		usleep_range(1000, 2000);
		/* TODO: flush audio IF fifo. */
	} else {
		/* get data node */
		data_node = list_first_entry(&ac_strm->strm_data_list,
				struct data_list_node, data_list);

		/* read data from audio IF fifo */
		read_size = xr_audif_ar_dma_data_set(data_node->p_buf.vir_addr,
			(uint64_t)data_node->p_buf.phy_addr, data_node->p_buf.size);
		if (read_size <= 0) {
			data_node->p_buf.size = 0;
			mutex_unlock(&ac_strm->cap_lock);
			AUD_LOG_DBG_LIM(AUD_CORE, "read fail. size(%d)", read_size);
		} else {
			list_del(&data_node->data_list);
			data_node->p_buf.size = read_size;

			p_buf.phy_addr = data_node->p_buf.phy_addr;
			p_buf.vir_addr = data_node->p_buf.vir_addr;
			p_buf.size = data_node->p_buf.size;
			p_buf.result = 0;

			AUD_LOG_DBG_LIM(AUD_CORE, "free node(%llx)", (uint64_t)data_node);
			/* free data node resource */
			kfree(data_node);

			mutex_unlock(&ac_strm->cap_lock);

			/* trigger read done to cb handle */
			xr_audif_ar_done(ac_strm, p_buf);
		}
	}
}

void xr_audif_ar_fifo_workqueue(struct work_struct *work)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_AR];

	if (dev_info->cb) {
		dev_info->cb((void *)dev_info->strm);
		if (!xr_audif_use_dma_mode_get())
			audif_afull_ar_mask_enable(TRUE);
	}
}

irqreturn_t xr_audif_ar_handler(int irqno, void *dev)
{
	audif_afull_ar_mask_enable(FALSE);
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	schedule_work(&audifdev->dev_info[AUDIF_AR].audif_work);

	return IRQ_HANDLED;
}

int xr_audif_da3_dma_alloc(struct acore_stream *ac_strm)
{
	int ret = 0;
	int a_size;
	struct data_type type = {0};
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_DA3];

	xr_audif_data_type_fill(&ac_strm->fmt, (struct data_type *)&type);
	memcpy(&dev_info->type, (struct data_type *)&type, sizeof(struct data_type));

	if (!xr_audif_use_dma_mode_get()) {
		AUD_LOG_INFO(AUD_COMM, "not dma mode");
		return 0;
	}

	atomic_set(&dev_info->write, 0);
	atomic_set(&dev_info->read, 0);
	xr_audif_dma_status_set(true, AUDIF_DA3);

	dev_info->dma_buf_num = ac_strm->smem.periods_num;

	dev_info->dma_buf_size = ac_strm->smem.periods_size * AUDIF_WR_BYTES; //20ms data (8000 32bit)
	a_size = dev_info->dma_buf_size * dev_info->dma_buf_num; //p_size * 6 block

	dev_info->virt_addr = dma_alloc_coherent(audifdev->dev, a_size,
			&dev_info->phy_addr, GFP_KERNEL);
	if (!dev_info->virt_addr) {
		AUD_LOG_ERR(AUD_COMM, "audif dma alloc failed");
		ret = -1;
	}

	AUD_LOG_INFO(AUD_COMM, "addr=0x%llx, virt_addr=%p",
		(uint64_t)dev_info->phy_addr, dev_info->virt_addr);

	return ret;
}
EXPORT_SYMBOL(xr_audif_da3_dma_alloc);

void xr_audif_da3_dma_free(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_DA3];

	if (!xr_audif_use_dma_mode_get()) {
		AUD_LOG_INFO(AUD_COMM, "not dma mode");
		return;
	}

	if (dev_info->virt_addr) {
		dma_free_coherent(audifdev->dev, dev_info->dma_buf_size * dev_info->dma_buf_num,
				dev_info->virt_addr, dev_info->phy_addr);
		dev_info->virt_addr = NULL;
		dev_info->phy_addr = 0;
	}
}
EXPORT_SYMBOL(xr_audif_da3_dma_free);

int xr_audif_da3_register(audif_data_cb cb, void *priv)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_DA3];

	AUD_LOG_INFO(AUD_COMM, "enter");

	if (!cb) {
		AUD_LOG_ERR(AUD_COMM, "invalid cb");
		return -EINVAL;
	}

	dev_info->cb = cb;
	dev_info->strm = priv;

	if (xr_audif_use_dma_mode_get() == 0) {
		if (!dev_info->irq_enable) {
			enable_irq(dev_info->irqno);
			mutex_lock(&dev_info->lock);
			dev_info->irq_enable = 1;
			mutex_unlock(&dev_info->lock);
		}
	} else {
		if (dev_info->irq_enable) {
			disable_irq_nosync(dev_info->irqno);
			mutex_lock(&dev_info->lock);
			dev_info->irq_enable = 0;
			mutex_unlock(&dev_info->lock);
		}
	}

	return 0;
}

int xr_audif_da3_unregister(void)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_DA3];

	AUD_LOG_DBG_LIM(AUD_COMM, "audif");
	dev_info->cb = NULL;
	dev_info->strm = NULL;

	if (xr_audif_use_dma_mode_get() == 0) {
		if (dev_info->irq_enable) {
			disable_irq_nosync(dev_info->irqno);
			mutex_lock(&dev_info->lock);
			dev_info->irq_enable = 0;
			mutex_unlock(&dev_info->lock);
		}
	}

	return 0;
}

static void xr_audif_da3_done(struct acore_stream *ac_strm, struct buf_blk p_buf)
{
	struct rsp_payload payload = {0};
	struct buf_blk *bufinfo = (struct buf_blk *)&payload.payload.buf_info;

	payload.opCode = OP_PLAYBACK_COPY;
	bufinfo->phy_addr = (uint64_t)p_buf.phy_addr;
	bufinfo->size = p_buf.size;
	bufinfo->result = RSP_MSG_OK;

	/* update block number */
	atomic_inc(&ac_strm->rel_block_no);

	if (ac_strm->cb)
		ac_strm->cb(ac_strm->sess_id, ac_strm->priv, payload);
}

/************************************************************************
 * function: xr_audif_da3_buf_put
 * description: put buffer to data list
 * parameter:
 *		ac_strm : stream instance
 *		p_buf : data buffer info
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_audif_da3_buf_put(struct acore_stream *ac_strm, struct buf_blk p_buf)
{
	int ret = EOK;
	struct data_list_node *data_node = NULL;
	int blk_num = 0;
	int blk_buf_bytes = 0;
	int i = 0;

	if (ac_strm->strm_dir != STRM_DIR_PLAYBACK) {
		AUD_LOG_ERR_LIM(AUD_CORE, "dir(%d) unexpect.", ac_strm->strm_dir);
		return -EINVAL;
	}

	blk_buf_bytes = ac_strm->smem.periods_size * ac_strm->fmt.channels
		* ac_strm->fmt.bit_width / 8;
	blk_num = p_buf.size / blk_buf_bytes;

	for (i = 0; i < blk_num; i++) {
		data_node = kzalloc(sizeof(struct data_list_node), GFP_KERNEL);
		if (!data_node) {
			AUD_LOG_ERR_LIM(AUD_CORE, "alloc data node failure.");
			return -ENOMEM;
		}

		/* fill data node info */
		data_node->p_buf.vir_addr = p_buf.vir_addr + (i * blk_buf_bytes);
		data_node->p_buf.phy_addr = p_buf.phy_addr + (i * blk_buf_bytes);
		data_node->p_buf.size = blk_buf_bytes;
		data_node->p_buf.result = 0;

		if (xr_audif_use_dma_mode_get()) {
			xr_audif_da3_dma_data_set(data_node->p_buf.vir_addr,
				(uint64_t)data_node->p_buf.phy_addr,
				data_node->p_buf.size);
		}

		mutex_lock(&ac_strm->play_lock);

		/* add data node to tail of list */
		list_add_tail(&data_node->data_list, &ac_strm->strm_data_list);

		mutex_unlock(&ac_strm->play_lock);

		/* update put block number */
		atomic_inc(&ac_strm->put_block_no);

		if ((atomic_read(&ac_strm->put_block_no) % 50) == 1)
			AUD_LOG_DBG(AUD_CORE, "blk_num(%d) size(%d) count(%d)",
				blk_num, p_buf.size, atomic_read(&ac_strm->put_block_no));
	}

	return ret;
}
EXPORT_SYMBOL(xr_audif_da3_buf_put);

/************************************************************************
 * function: xr_audif_da3_data_flush
 * description: flush buffer which in data list
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_audif_da3_data_flush(struct acore_stream *ac_strm)
{
	int ret = EOK;
	struct list_head *ptr = NULL;
	struct list_head *next = NULL;
	struct data_list_node *data_node = NULL;

	AUD_LOG_INFO(AUD_CORE, "enter");

	mutex_lock(&ac_strm->play_lock);

	/* release the remain data node */
	list_for_each_safe(ptr, next, &ac_strm->strm_data_list) {
		data_node = list_entry(ptr, struct data_list_node, data_list);
		if (data_node) {
			AUD_LOG_DBG(AUD_CORE, "free node:%llx size:%d",
				(uint64_t)data_node, data_node->p_buf.size);

			list_del(&data_node->data_list);
			kfree(data_node);
		}
	}

	mutex_unlock(&ac_strm->play_lock);

	AUD_LOG_DBG(AUD_CORE, "exit");

	return ret;
}

static int xr_audif_da3_data_frame_get(uint32_t size)
{
	int format, channel;
	uint32_t data_frame = 0;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	format = audifdev->dev_info[AUDIF_DA3].type.data_format;
	channel = audifdev->dev_info[AUDIF_DA3].type.data_channel;

	switch (format) {
	case FORMAT_16BIT:
		data_frame = size / (2 * channel);
		break;
	case FORMAT_24BIT:
		data_frame = size / (3 * channel);
		break;
	case FORMAT_32BIT:
		data_frame = size / (4 * channel);
		break;
	default:
		AUD_LOG_INFO(AUD_COMM, "unsupport format");
		data_frame = size / (2 * channel);
		break;
	}

	return data_frame;
}

static inline uint32_t xr_audif_da3_data_get(void *data_addr, u64 phy_addr,
			uint32_t count)
{
	uint32_t data_l = 0;
	int format, channel;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	format = audifdev->dev_info[AUDIF_DA3].type.data_format;
	channel = audifdev->dev_info[AUDIF_DA3].type.data_channel;

	if ((format == FORMAT_16BIT) && (channel == CHANNEL_1))
		data_l = (uint32_t)(*((uint16_t *)data_addr + count)) << BIT_WIDTH_16;
	else if ((format == FORMAT_16BIT) && (channel == CHANNEL_2))
		data_l = ((*((uint32_t *)data_addr + count)) & 0xFFFF0000);
	else if ((format == FORMAT_24BIT) && (channel == CHANNEL_1))
		data_l = (uint32_t)(*((uint8_t *)data_addr + count * 3)) << BIT_WIDTH_8;
	else if ((format == FORMAT_24BIT) && (channel == CHANNEL_2))
		data_l = (uint32_t)(*((uint8_t *)data_addr + count * 6)) << BIT_WIDTH_8;
	else if ((format == FORMAT_32BIT) && (channel == CHANNEL_1))
		data_l = *((uint32_t *)data_addr + count);
	else if ((format == FORMAT_32BIT) && (channel == CHANNEL_2))
		data_l = *((uint32_t *)data_addr + count * 2);
	else
		data_l = 0;

	return data_l;
}

/* write da3 fifo */
int xr_audif_da3_cpu_write_data(void *vir_addr, u64 phy_addr, size_t fifo_size)
{
	/* 32bit 2ch high 24bit */
	uint32_t data, index;

	AUD_LOG_DBG(AUD_COMM, "enter");

	if (!vir_addr)
		return 0;

	for (index = 0; index < fifo_size; index++) {
		if (audif_da3_fifo_full() == true)
			udelay(5);
		data = xr_audif_da3_data_get(vir_addr, phy_addr, index);
		audif_da3_fifo_write(data);
	}

	return 0;
}

int xr_audif_da3_dma_data_set(void *vir_addr, u64 phy_addr, size_t size)
{
	/* 32bit 2ch high 24bit */
	uint32_t data, index, fifo_size;
	void *base_virt_addr;
	int write_pos, read_pos;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_DA3];

	if (!vir_addr)
		return 0;

	write_pos = atomic_read(&dev_info->write);
	read_pos = atomic_read(&dev_info->read);
	if (write_pos < read_pos)
		AUD_LOG_INFO_LIM(AUD_COMM, "underrun");

	xr_audif_dma_da3_lock();
	if (dev_info->virt_addr == NULL) {
		xr_audif_dma_da3_unlock();
		return 0;
	}
	base_virt_addr = dev_info->virt_addr +
		(atomic_read(&dev_info->write) % dev_info->dma_buf_num) * dev_info->dma_buf_size;

	fifo_size = dev_info->dma_buf_size / AUDIF_WR_BYTES;

	for (index = 0; index < fifo_size; index++) {
		data = xr_audif_da3_data_get(vir_addr, phy_addr, index);
		*(uint32_t *)(base_virt_addr + 4 * index) = data;
	}
	xr_audif_dma_da3_unlock();

	AUD_LOG_DBG_LIM(AUD_COMM, "tx_w=%u", atomic_read(&dev_info->write));

	atomic_inc(&dev_info->write);

	return 0;
}

void xr_audif_da3_cpu_trigger(void *priv)
{
	struct acore_stream *ac_strm = (struct acore_stream *)priv;
	struct data_list_node *data_node = NULL;

	if (ac_strm == NULL) {
		AUD_LOG_INFO(AUD_CORE, "ac_strm is NULL");
		return;
	}

	if (ac_strm->state != ACORE_STATE_RUN) {
		AUD_LOG_INFO(AUD_CORE, "current state = %d", ac_strm->state);
		mdelay(1);
		return;
	}

	mutex_lock(&ac_strm->play_lock);

	/* playback mute data if list empty */
	if (list_empty(&ac_strm->strm_data_list)) {
		AUD_LOG_INFO(AUD_CORE, "under run.");
		mutex_unlock(&ac_strm->play_lock);
		usleep_range(1000, 2000);

		/* TODO: send mute data by audio IF api.
		 * mute data no need trigger playback done.
		 * and exit when stop trigger.
		 */
	} else {
		size_t fifo_size;

		data_node = list_first_entry(&ac_strm->strm_data_list,
			struct data_list_node, data_list);

		/* update current buffer info */
		ac_strm->cur_buf.phy_addr = data_node->p_buf.phy_addr;
		ac_strm->cur_buf.vir_addr = data_node->p_buf.vir_addr;
		ac_strm->cur_buf.size = data_node->p_buf.size;
		ac_strm->cur_buf.result = 0;

		list_del(&data_node->data_list);

		/* free data node resource */
		kfree(data_node);

		fifo_size = xr_audif_da3_data_frame_get(ac_strm->cur_buf.size);
		/* send data by audio IF api */
		xr_audif_da3_cpu_write_data(ac_strm->cur_buf.vir_addr,
			(uint64_t)ac_strm->cur_buf.phy_addr, fifo_size);

		mutex_unlock(&ac_strm->play_lock);

		/* When the length is 0, it is considered as the start of the
		 * first block of data or an illegal data block, and there is
		 * no need to trigger playback done callback.
		 */
		if (ac_strm->cur_buf.size) {
			/* trigger write done to cb handle */
			xr_audif_da3_done(ac_strm, ac_strm->cur_buf);
		}
	}
}

void xr_audif_da3_dma_handle(void *priv)
{
	struct acore_stream *ac_strm = (struct acore_stream *)priv;
	struct data_list_node *data_node = NULL;

	if (ac_strm == NULL) {
		AUD_LOG_INFO(AUD_CORE, "ac_strm is NULL");
		return;
	}

	if (ac_strm->state != ACORE_STATE_RUN) {
		AUD_LOG_INFO(AUD_CORE, "current state = %d", ac_strm->state);
		mdelay(1);
		return;
	}

	mutex_lock(&ac_strm->play_lock);

	/* playback mute data if list empty */
	if (list_empty(&ac_strm->strm_data_list)) {
		AUD_LOG_INFO_LIM(AUD_CORE, "under run.");
		mutex_unlock(&ac_strm->play_lock);
		usleep_range(1000, 2000);

		/* TODO: send mute data by audio IF api.
		 * mute data no need trigger playback done.
		 * and exit when stop trigger.
		 */
	} else {
		data_node = list_first_entry(&ac_strm->strm_data_list,
			struct data_list_node, data_list);

		list_del(&data_node->data_list);

		/* free data node resource */
		kfree(data_node);

		mutex_unlock(&ac_strm->play_lock);

		/* When the length is 0, it is considered as the start of the
		 * first block of data or an illegal data block, and there is
		 * no need to trigger playback done callback.
		 */
		xr_audif_da3_done(ac_strm, ac_strm->cur_buf);
	}
}

void xr_audif_da3_fifo_workqueue(struct work_struct *work)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();
	struct audif_dev_info *dev_info = &audifdev->dev_info[AUDIF_DA3];

	if (dev_info->cb) {
		dev_info->cb((void *)dev_info->strm);
		if (!xr_audif_use_dma_mode_get())
			audif_aempty_da3_mask_enable(TRUE);
	}
}

irqreturn_t xr_audif_da3_handler(int irqno, void *dev)
{
	audif_aempty_da3_mask_enable(FALSE);
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	schedule_work(&audifdev->dev_info[AUDIF_DA3].audif_work);

	return IRQ_HANDLED;
}

int xr_audif_clk_status_read(void)
{
	void __iomem *power_state;
	void __iomem *clk_state;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	power_state = (void __iomem *)audifdev->audsys_poweroff_state;
	clk_state = (void __iomem *)audifdev->audif_clk_state;

	if (!power_state || !clk_state)
		return 0;

	return audif_clk_status_read(power_state, clk_state);
}

int xr_audif_dma_init(struct platform_device *pdev)
{
	struct xr_audif_dev *adev = xr_audif_dev_get();
	int ret = 0;
	int chan_count;

	chan_count = of_property_count_strings(pdev->dev.of_node, "dma-names");
	if (chan_count < 0)
		return chan_count;

	adev->dev_info[AUDIF_AR].chan = dma_request_chan(&(pdev->dev), "rx-lx");
	if (IS_ERR(adev->dev_info[AUDIF_AR].chan)) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "can't get the rx channel");
		adev->dev_info[AUDIF_AR].chan = NULL;
		goto out;
	}

	adev->dev_info[AUDIF_AP].chan = dma_request_chan(&(pdev->dev), "tx-lx");
	if (IS_ERR(adev->dev_info[AUDIF_AP].chan)) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "can't get the tx channel");
		adev->dev_info[AUDIF_AP].chan = NULL;
		goto err_out;
	}

	adev->dev_info[AUDIF_DA3].chan = dma_request_chan(&(pdev->dev), "tx-da3");
	if (IS_ERR(adev->dev_info[AUDIF_DA3].chan)) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "can't get the da3 tx channel");
		adev->dev_info[AUDIF_DA3].chan = NULL;
		goto err1_out;
	}

	return ret;

err1_out:
	dma_release_channel(adev->dev_info[AUDIF_AP].chan);
	adev->dev_info[AUDIF_AP].chan = NULL;

err_out:
	dma_release_channel(adev->dev_info[AUDIF_AR].chan);
	adev->dev_info[AUDIF_AR].chan = NULL;

out:
	return ret;
}

/************************************************************************
 * function: xr_audif_open
 * description: audif driver open
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_audif_open(struct acore_stream *ac_strm)
{
	int ret = EOK;

	AUD_LOG_INFO(AUD_CORE, "enter");

	INIT_LIST_HEAD(&ac_strm->strm_data_list);

	ac_strm->cur_buf.phy_addr = 0xFFFFFFFF;
	ac_strm->cur_buf.vir_addr = NULL;
	ac_strm->cur_buf.size = 0;

	return ret;
}
EXPORT_SYMBOL(xr_audif_open);

/************************************************************************
 * function: xr_audif_close
 * description: audif driver close
 * parameter:
 *		ac_strm : stream instance
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
int xr_audif_close(struct acore_stream *ac_strm)
{
	int ret = EOK;

	AUD_LOG_INFO(AUD_CORE, "enter");

	return ret;
}
EXPORT_SYMBOL(xr_audif_close);

/************************************************************************
 * function: xr_audif_start
 * description: config audio if to start data transfer.
 * parameter:
 *		ac_strm : stream instance
 * return:
 ************************************************************************/
void xr_audif_start(struct acore_stream *ac_strm)
{
	struct data_type type = {0};
	int ap_fifo_watermark = 0;
	uint16_t dma_mode = xr_audif_use_dma_mode_get();

	if (xr_audif_clk_status_read()) {
		AUD_LOG_INFO(AUD_CORE, "audif clock status invalid");
		return;
	}

	AUD_LOG_INFO(AUD_CORE, "put process start cond");
	/* fill data info and register to audif driver */
	xr_audif_data_type_fill(&ac_strm->fmt, (struct data_type *)&type);

	if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) {
		audif_ap_format_config((struct data_type *)&type);
		xr_audif_ap_register(audif_ap_handle_funcs[dma_mode], ac_strm);

		/* set AP fifo empty watermark */
		ap_fifo_watermark = ac_strm->fmt.samples * xr_audif_ap_fifo_empty_ms_get() / 1000;
		AUD_LOG_INFO(AUD_CORE, "ap_fifo_watermark = %d", ap_fifo_watermark);
		audif_fifo_empty_watermark_ap_set(ap_fifo_watermark);

		if (dma_mode == 0) {
			/* unmask ap interrupt */
			audif_aempty_ap_mask_enable(true);
		} else {
			audif_enable_dma();
			/* one dma for two audif fifo, trigger left channel first */
			xr_audif_ap_dma_start(DMA_CH_L);
		}
	} else if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD) {
		audif_ar_format_config((struct data_type *)&type);
		xr_audif_ar_register(audif_ar_handle_funcs[dma_mode], ac_strm);
		/* set AR fifo full watermark */
		if ((ac_strm->smem.periods_size > AUDIF_FIFO_EMPTY_VALUE) &&
			(ac_strm->smem.periods_size < AUDIF_FIFO_FULL_VALUE))
			audif_fifo_full_watermark_ar_set(ac_strm->smem.periods_size);
		else
			audif_fifo_full_watermark_ar_set(AUDIF_FIFO_FULL_WATERMARK);

		/* enable ar fifo */
		audif_ad_fifo_enable_ar(true);

		if (dma_mode == 0) {
			/* unmask ar interrupt */
			audif_afull_ar_mask_enable(true);
		} else {
			audif_enable_dma();
			xr_audif_ar_dma_start(DMA_CH_L);
		}
	} else if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_HAPTIC) {
		int da3_fifo_watermark = 0;

		audif_da3_i2s_tx_cfg();
		xr_audif_da3_register(audif_da3_handle_funcs[dma_mode], ac_strm);

		/* set AP fifo empty watermark */
		da3_fifo_watermark = ac_strm->fmt.samples * xr_audif_ap_fifo_empty_ms_get() / 1000;//ac_strm->fmt.samples * xr_audif_da3_fifo_empty_ms_get() / 1000;
		AUD_LOG_INFO(AUD_CORE, "da3_fifo_watermark = %d", da3_fifo_watermark);
		audif_fifo_empty_watermark_da3_set(da3_fifo_watermark);

		if (dma_mode == 0) {
			audif_aempty_da3_mask_enable(true);
		} else {
			/* config dma */
			int ret = 0;

			audif_enable_dma();
			ret = xr_audif_da3_config_dma_chan();
			if (ret < 0) {
				AUD_LOG_ERR(AUD_CORE, "can't configure da3 channel");
				return;
			}

			ret = xr_audif_da3_dma_start();
			if (ret) {
				AUD_LOG_ERR(AUD_CORE, "da3 dma start fail");
				return;
			}
		}
	} else
		AUD_LOG_DBG(AUD_CORE, "adsp scene=%d", ac_strm->adsp_sc_t);
}
EXPORT_SYMBOL(xr_audif_start);

/************************************************************************
 * function: xr_audif_stop
 * description: config audio if to stop data transfer.
 * parameter:
 *		ac_strm : stream instance
 * return:
 ************************************************************************/
void xr_audif_stop(struct acore_stream *ac_strm)
{
	uint16_t dma_mode = xr_audif_use_dma_mode_get();

	if (xr_audif_clk_status_read()) {
		AUD_LOG_ERR(AUD_CORE, "audif clock status invalid");
		return;
	}

	AUD_LOG_INFO(AUD_CORE, "put process stop cond");
	if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_PLAY) {
		/* disable audio if ap fifo interrupt */
		audif_aempty_ap_mask_enable(false);

		xr_audif_ap_unregister();

		xr_audif_ap_data_flush(ac_strm);

		if (dma_mode) {
			xr_audif_dma_status_set(false, AUDIF_AP);
			xr_audif_ap_dma_stop();
			xr_audif_dma_ap_lock();
			xr_audif_ap_dma_free();
			xr_audif_dma_ap_unlock();
			AUD_LOG_DBG(AUD_CORE, "after free tx dma");
		}
	} else if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_FAST_RECORD) {
		/* disable ar fifo interrupt and stop data thread */
		audif_afull_ar_mask_enable(false);

		/* disable ar fifo */
		audif_ad_fifo_enable_ar(false);
		xr_audif_ar_unregister();

		xr_audif_ar_data_flush(ac_strm);

		if (dma_mode) {
			xr_audif_dma_status_set(false, AUDIF_AR);
			xr_audif_ar_dma_stop();
			xr_audif_dma_ar_lock();
			xr_audif_ar_dma_free();
			xr_audif_dma_ar_unlock();
			AUD_LOG_INFO(AUD_CORE, "after free rx dma");
		}
	} else if (ac_strm->adsp_sc_t == ADSP_SCENE_ULTRA_HAPTIC) {
		/* disable audio if ap fifo interrupt */
		audif_aempty_da3_mask_enable(false);
		xr_audif_da3_unregister();
		xr_audif_da3_data_flush(ac_strm);

		if (dma_mode) {
			xr_audif_dma_status_set(false, AUDIF_DA3);
			xr_audif_da3_dma_stop();
			xr_audif_dma_da3_lock();
			xr_audif_da3_dma_free();
			xr_audif_dma_da3_unlock();
			AUD_LOG_INFO(AUD_CORE, "after free tx dma");
		}
	} else
		AUD_LOG_DBG(AUD_CORE, "adsp scene=%d", ac_strm->adsp_sc_t);
}
EXPORT_SYMBOL(xr_audif_stop);

static int xr_audif_probe(struct platform_device *pdev)
{
	int ret = 0;
	struct resource *mem = NULL;
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	AUD_LOG_INFO(AUD_COMM, "dev name %s", dev_name(&pdev->dev));

	audifdev->reg = devm_platform_get_and_ioremap_resource(pdev, 0, &mem);
	AUD_LOG_INFO(AUD_COMM, "xr_audif_dev reg=%p", audifdev->reg);
	if (!audifdev->reg) {
		AUD_LOG_ERR(AUD_COMM, "iomap error");
		ret = -ENODEV;
	}

	audifdev->dev_info[AUDIF_AP].irqno = irq_of_parse_and_map(pdev->dev.of_node, 0);
	audifdev->dev_info[AUDIF_AR].irqno = irq_of_parse_and_map(pdev->dev.of_node, 1);
	audifdev->dev_info[AUDIF_DA3].irqno = irq_of_parse_and_map(pdev->dev.of_node, 2);

	AUD_LOG_INFO(AUD_COMM, "irqno_ap = %d, irqno_ar = %d, irqno_da3 = %d",
		audifdev->dev_info[AUDIF_AP].irqno,
		audifdev->dev_info[AUDIF_AR].irqno,
		audifdev->dev_info[AUDIF_DA3].irqno);

	mutex_init(&audifdev->dev_info[AUDIF_AP].lock);
	mutex_init(&audifdev->dev_info[AUDIF_AR].lock);
	mutex_init(&audifdev->dev_info[AUDIF_DA3].lock);

	mutex_init(&audifdev->dev_info[AUDIF_AP].dma_lock);
	mutex_init(&audifdev->dev_info[AUDIF_AR].dma_lock);
	mutex_init(&audifdev->dev_info[AUDIF_DA3].dma_lock);

	spin_lock_init(&audifdev->dev_info[AUDIF_AP].spinlock);
	spin_lock_init(&audifdev->dev_info[AUDIF_AR].spinlock);
	spin_lock_init(&audifdev->dev_info[AUDIF_DA3].spinlock);

	INIT_WORK(&audifdev->dev_info[AUDIF_AP].audif_work, xr_audif_ap_fifo_workqueue);
	INIT_WORK(&audifdev->dev_info[AUDIF_AR].audif_work, xr_audif_ar_fifo_workqueue);
	INIT_WORK(&audifdev->dev_info[AUDIF_DA3].audif_work, xr_audif_da3_fifo_workqueue);

	if (request_irq(audifdev->dev_info[AUDIF_AP].irqno, xr_audif_ap_handler,
		IRQF_TRIGGER_HIGH, "audif ap dev", (void *)&audifdev->dev)) {
		AUD_LOG_ERR(AUD_COMM, "request_irq ap error");
		return -EINVAL;
	}

	if (request_irq(audifdev->dev_info[AUDIF_AR].irqno, xr_audif_ar_handler,
		IRQF_TRIGGER_HIGH, "audif ar dev", (void *)&audifdev->dev)) {
		AUD_LOG_ERR(AUD_COMM, "request_irq ar error");
		return -EINVAL;
	}

	if (request_irq(audifdev->dev_info[AUDIF_DA3].irqno, xr_audif_da3_handler,
		IRQF_TRIGGER_HIGH, "audif da3 dev", (void *)&audifdev->dev)) {
		AUD_LOG_ERR(AUD_COMM, "request_irq da3 error");
		return -EINVAL;
	}

	audifdev->dev_info[AUDIF_AP].irq_enable = 1;
	audifdev->dev_info[AUDIF_AR].irq_enable = 1;
	audifdev->dev_info[AUDIF_DA3].irq_enable = 1;

	audifdev->audsys_poweroff_state = audsys_power_state_get();
	audifdev->audif_clk_state = audif_clk_state_get();

	audifdev->dev = &pdev->dev;
	if (xr_audif_dma_init(pdev))
		AUD_LOG_ERR(AUD_COMM, "audif not support DMA");

	audifdev->dma_mode = DMA_MODE_DEFAULT;

	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_audif_remove(struct platform_device *pdev)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	free_irq(audifdev->dev_info[AUDIF_AP].irqno, &audifdev->dev);
	free_irq(audifdev->dev_info[AUDIF_AR].irqno, &audifdev->dev);
	free_irq(audifdev->dev_info[AUDIF_DA3].irqno, &audifdev->dev);

	if (audifdev->audsys_poweroff_state)
		iounmap(audifdev->audsys_poweroff_state);
	if (audifdev->audif_clk_state)
		iounmap(audifdev->audif_clk_state);

	snd_soc_unregister_component(&pdev->dev);
}
#else
static int xr_audif_remove(struct platform_device *pdev)
{
	struct xr_audif_dev *audifdev = xr_audif_dev_get();

	free_irq(audifdev->dev_info[AUDIF_AP].irqno, &audifdev->dev);
	free_irq(audifdev->dev_info[AUDIF_AR].irqno, &audifdev->dev);
	free_irq(audifdev->dev_info[AUDIF_DA3].irqno, &audifdev->dev);

	if (audifdev->audsys_poweroff_state)
		iounmap(audifdev->audsys_poweroff_state);
	if (audifdev->audif_clk_state)
		iounmap(audifdev->audif_clk_state);

	snd_soc_unregister_component(&pdev->dev);
	return 0;
}
#endif

static const struct of_device_id xr_audif_dt_match[] = {
	{ .compatible = "xring,xr-audif", },
	{},
};

static struct platform_driver xr_audif_driver = {
	.driver = {
		.name = "xr-audif",
		.owner = THIS_MODULE,
		.of_match_table = xr_audif_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_audif_probe,
	.remove = xr_audif_remove,
};

int __init xr_audif_init(void)
{
	return platform_driver_register(&xr_audif_driver);
}

void xr_audif_exit(void)
{
	platform_driver_unregister(&xr_audif_driver);
}

MODULE_DESCRIPTION("XRING AUDIO COMMON AUDIF");
MODULE_LICENSE("Dual BSD/GPL");

