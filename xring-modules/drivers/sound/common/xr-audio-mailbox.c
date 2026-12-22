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

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/idr.h>
#include <linux/slab.h>
#include <linux/platform_device.h>
#include <linux/idr.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/workqueue.h>
#include <linux/list.h>

#include "xr-acore.h"
#include "xr-audio-cma.h"
#include "xr-audio-mailbox.h"
#include "xr-audio-log.h"
#include "xr-audio-memory.h"
#if IS_ENABLED(CONFIG_MIEV)
#include <miev/mievent.h>
#endif

struct aud_mbx_drv_priv mbx_drv_p[AUD_MBX_ID_MAX];
struct aud_mbx_base_priv mbx_base_p;

/************************************************************************
 * function: xr_mbx_msg_is_empty
 * description: Check if the mailbox message is empty.
 * parameter:
 *		struct aud_mbx_drv_priv *mbx_p : mbx driver priv data.
 * return:
 *		true: empty
 *		false: not empty
 ************************************************************************/
static bool xr_mbx_msg_is_empty(struct aud_mbx_drv_priv *mbx_p)
{
	int ret = false;
	struct aud_mbx_ch_info *mbx_ch_info = NULL;
	struct aud_mbx_head *mbx_head = NULL;

	mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_p->mbx_drv.mbx_info[MBX_CH_DSP_AP];
	mbx_head = (struct aud_mbx_head *)mbx_ch_info->smem_vir_base;

	if (mbx_head->put_msg_cnt <= mbx_head->get_msg_cnt)
		ret = true;

	return ret;
}

/************************************************************************
 * function: xr_mbx_msg_is_full
 * description: Check if the mailbox message is full.
 * parameter:
 *		struct aud_mbx_drv_priv *mbx_p : mbx driver priv data.
 * return:
 *		true: full
 *		false: not full
 ************************************************************************/
static bool xr_mbx_msg_is_full(struct aud_mbx_drv_priv *mbx_p)
{
	int ret = false;
	struct aud_mbx_ch_info *mbx_ch_info = NULL;
	struct aud_mbx_head *mbx_head = NULL;
	/* try query three times */
	int try_cnt = 0;
#if IS_ENABLED(CONFIG_MIEV)
	struct misight_mievent *mievent;
#endif

	mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_p->mbx_drv.mbx_info[MBX_CH_AP_DSP];
	mbx_head = (struct aud_mbx_head *)mbx_ch_info->smem_vir_base;

	/* When the put index is equal to the get index, but the
	 * put count not equal to the get count. that there are
	 * no avalid buffer block in the mailbox message queue.
	 */
	while ((mbx_head->put_msg_idx == mbx_head->get_msg_idx) &&
		(mbx_head->put_msg_cnt != mbx_head->get_msg_cnt)) {
		udelay(300);
		try_cnt++;
		if (try_cnt < 3)
			continue;
		ret = true;
#if IS_ENABLED(CONFIG_MIEV)
		mievent  = cdev_tevent_alloc(906001451);
		cdev_tevent_add_str(mievent, "Keyword", "mailbox message full");
		cdev_tevent_write(mievent);
		cdev_tevent_destroy(mievent);
#endif
		AUD_LOG_ERR(AUD_COMM, "msg full: put(%x)(%x) get(%x)(%x)",
			mbx_head->put_msg_cnt, mbx_head->put_msg_idx,
			mbx_head->get_msg_cnt, mbx_head->get_msg_idx);
		break;
	}

	return ret;
}

/************************************************************************
 * function: xr_mbx_msg_put
 * description: put message to mailbox message queue.
 * parameter:
 *		void *priv : mailbox drv priv.
 *		void *msg : message data pointer.
 *		uint32_t len : message data length.
 * return:
 *		0: success
 *		other: fail
 ************************************************************************/
static int xr_mbx_msg_put(void *priv, void *msg, uint32_t len)
{
	int ret = 0;
	struct aud_mbx_ch_info *mbx_ch_info = NULL;
	struct aud_mbx_head *mbx_head = NULL;
	void *msg_blk_ptr = NULL;
	struct aud_mbx_drv_priv *mbx_p = (struct aud_mbx_drv_priv *)priv;

	mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_p->mbx_drv.mbx_info[MBX_CH_AP_DSP];
	mbx_head = (struct aud_mbx_head *)mbx_ch_info->smem_vir_base;

	if (len > mbx_head->mbx_blk_size) {
		ret = -1;
		AUD_LOG_INFO(AUD_COMM, "invalid length(%d)(%d)",
			len, mbx_head->mbx_blk_size);
		return ret;
	}

	if ((mbx_head->put_msg_idx >= AP_DSP_MBX_BLK_NUM) ||
		(mbx_head->mbx_blk_size != MBX_BLK_SIZE)) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "invalid idx(%d) size(%d)",
			mbx_head->put_msg_idx, mbx_head->mbx_blk_size);
		return ret;
	}

	mutex_lock(&mbx_ch_info->lock);

	if (xr_mbx_msg_is_full(mbx_p) == true) {
		mutex_unlock(&mbx_ch_info->lock);
		mbx_head->ov_flag++;
		AUD_LOG_INFO(AUD_COMM, "msg full. data(0x%x)", *(uint32_t *)msg);
		AUD_LOG_INFO(AUD_COMM, "base(%p)", mbx_ch_info->smem_vir_base);
		return -1;
	}

	/* calculate the share memory address of message block */
	msg_blk_ptr = mbx_ch_info->smem_vir_base + sizeof(struct aud_mbx_head) +
			mbx_head->put_msg_idx * mbx_head->mbx_blk_size;

	/* copy message data to the share memory */
	memcpy(msg_blk_ptr, msg, len);

	/* update put message count */
	if (mbx_head->put_msg_cnt == 0xFFFFFFFF)
		mbx_head->put_msg_cnt = 0;
	else
		mbx_head->put_msg_cnt++;

	/* update put message index */
	if (mbx_head->put_msg_idx == (mbx_head->mbx_blk_num - 1))
		mbx_head->put_msg_idx = 0;
	else
		mbx_head->put_msg_idx++;

	mutex_unlock(&mbx_ch_info->lock);

	return ret;
}

/************************************************************************
 * function: xr_mbx_msg_dump
 * description: dump mailbox message info
 * parameter:
 * return:
 *
 ************************************************************************/
static void xr_mbx_msg_dump(void *priv)
{
	struct aud_mbx_drv_priv *mbx_p = (struct aud_mbx_drv_priv *)priv;
	struct aud_mbx_ch_info *mbx_ch_info = NULL;
	struct aud_mbx_head *mbx_head = NULL;
	int ch = 0;
	int idx = 0;
	int blk_num;

	void *msg_blk_ptr = NULL;
	struct xring_aud_msg *aud_msg;

	for (ch = 0; ch < MBX_CH_MAX; ch++) {
		mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_p->mbx_drv.mbx_info[ch];
		mbx_head = (struct aud_mbx_head *)mbx_ch_info->smem_vir_base;

		AUD_LOG_DBG(AUD_COMM, "mbx id: %d", ch);
		AUD_LOG_DBG(AUD_COMM, "mbx info:%d. size:%d",
			mbx_ch_info->mbx_blk_num, mbx_ch_info->mbx_blk_size);

		AUD_LOG_DBG(AUD_COMM, "message base:%x blk_num:%d blk_size:%d",
			mbx_head->msg_base, mbx_head->mbx_blk_num, mbx_head->mbx_blk_size);
		AUD_LOG_DBG(AUD_COMM, "message put count:%d index:%d",
			mbx_head->put_msg_cnt, mbx_head->put_msg_idx);
		AUD_LOG_DBG(AUD_COMM, "message get count:%d index:%d",
			mbx_head->get_msg_cnt, mbx_head->get_msg_idx);

		blk_num = mbx_head->mbx_blk_num;
		for (idx = 0; idx < blk_num; idx++) {
			msg_blk_ptr = mbx_ch_info->smem_vir_base + sizeof(struct aud_mbx_head) +
				idx * mbx_head->mbx_blk_size;
			aud_msg = msg_blk_ptr;
			AUD_LOG_DBG(AUD_COMM, "message %d: scene:%d ins:%d cmd:%d func:%d",
				idx, aud_msg->header.scene_id, aud_msg->header.ins_id,
				aud_msg->header.cmd_id, aud_msg->header.func_id);
		}
	}

}

/************************************************************************
 * function: xr_mbx_msg_get
 * description: get message from mailbox message queue.
 * parameter:
 *		void *priv : mailbox drv priv.
 *		void *msg : message data pointer.
 *		uint32_t len : message data length.
 * return:
 *		>0: message data length
 *		<=0: get message data fail
 ************************************************************************/
static int xr_mbx_msg_get(void *priv, void *msg)
{
	int ret = 0;
	struct aud_mbx_ch_info *mbx_ch_info = NULL;
	struct aud_mbx_head *mbx_head = NULL;
	void *msg_blk_ptr = NULL;
	struct aud_mbx_drv_priv *mbx_p = (struct aud_mbx_drv_priv *)priv;

	mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_p->mbx_drv.mbx_info[MBX_CH_DSP_AP];
	mbx_head = (struct aud_mbx_head *)mbx_ch_info->smem_vir_base;

	if ((mbx_head->get_msg_idx >= DSP_AP_MBX_BLK_NUM) ||
		(mbx_head->mbx_blk_size != MBX_BLK_SIZE)) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "invalid idx(%d) size(%d) put(%d) get(%d)",
			mbx_head->put_msg_idx, mbx_head->mbx_blk_size,
			mbx_head->put_msg_cnt, mbx_head->get_msg_cnt);
		return ret;
	}

	if ((mbx_head->get_msg_cnt + DSP_AP_MBX_BLK_NUM) <
		mbx_head->put_msg_cnt) {
		/* delay + re-read to rule out DSP write buffer not yet drained to DDR */
		usleep_range(1000, 1500);
		/* Ensure stale mailbox counters are re-fetched from DDR after delay */
		rmb();
		if ((mbx_head->get_msg_cnt + DSP_AP_MBX_BLK_NUM) <
			mbx_head->put_msg_cnt) {
			ret = -1;
			AUD_LOG_ERR(AUD_COMM, "invalid idx(%d) size(%d) put(%d) get(%d)",
				mbx_head->put_msg_idx, mbx_head->mbx_blk_size,
				mbx_head->put_msg_cnt, mbx_head->get_msg_cnt);
			return ret;
		}
	}

	mutex_lock(&mbx_ch_info->lock);

	if (xr_mbx_msg_is_empty(mbx_p) == true) {
		mutex_unlock(&mbx_ch_info->lock);
		return -1;
	}

	msg_blk_ptr = mbx_ch_info->smem_vir_base + sizeof(struct aud_mbx_head) +
		mbx_head->get_msg_idx * mbx_head->mbx_blk_size;

	/* copy message data from the share memory
	 * Note: Exit atomic state to avoid entering sleep
	 * when page fault occurs
	 */
	memcpy(msg, msg_blk_ptr, MBX_BLK_SIZE);

	/* update get message count and index */
	if (mbx_head->get_msg_cnt == 0xFFFFFFFF)
		mbx_head->get_msg_cnt = 0;
	else
		mbx_head->get_msg_cnt++;

	if (mbx_head->get_msg_idx == (mbx_head->mbx_blk_num - 1))
		mbx_head->get_msg_idx = 0;
	else
		mbx_head->get_msg_idx++;

	ret = mbx_head->mbx_blk_size;

	mutex_unlock(&mbx_ch_info->lock);

	return ret;
}

/************************************************************************
 * function: xr_mbx_msg_param_get
 * description: get mailbox channel info.
 * parameter:
 * return:
 *		0: success
 *		other: fail
 ************************************************************************/
static int xr_mbx_msg_param_get(void *priv, int cmd, void *val,
			enum aud_mbx_ch_idx ch)
{
	int ret = 0;
	struct aud_mbx_ch_info *mbx_ch_info = NULL;
	struct aud_mbx_head *mbx_head = NULL;
	uint32_t *data = (uint32_t *)val;
	struct aud_mbx_drv_priv *mbx_p = (struct aud_mbx_drv_priv *)priv;

	/* Check if the channel ID is legal */
	if (ch >= MBX_CH_MAX) {
		ret = -1;
		AUD_LOG_INFO(AUD_COMM, "invalid ch(%d)", ch);
		return ret;
	}

	if (data == NULL) {
		ret = -1;
		AUD_LOG_INFO(AUD_COMM, "val is NULL");
		return ret;
	}

	mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_p->mbx_drv.mbx_info[ch];
	mbx_head = (struct aud_mbx_head *)mbx_ch_info->smem_vir_base;

	mutex_lock(&mbx_ch_info->lock);

	switch (cmd) {
	case MBX_PARAM_OV_INFO:
		*data = mbx_head->ov_flag;
		break;
	case MBX_PARAM_PUT_INFO:
		*data = mbx_head->put_msg_cnt;
		break;
	case MBX_PARAM_GET_INFO:
		*data = mbx_head->get_msg_cnt;
		break;
	case MBX_PARAM_BLK_SIZE_INFO:
		*data = (uint32_t)mbx_head->mbx_blk_size;
		break;
	default:
		ret = -1;
		break;
	}

	mutex_unlock(&mbx_ch_info->lock);

	AUD_LOG_INFO(AUD_COMM, "parameter(%x) is %x", cmd, *data);

	return ret;
}

/************************************************************************
 * function: xr_mbx_msg_reset
 * description: reset mailbox channel info.
 * parameter:
 * return:
 ************************************************************************/
static void xr_mbx_msg_reset(void *priv)
{
	struct aud_mbx_ch_info *mbx_ch_info = NULL;
	struct aud_mbx_head *mbx_head = NULL;
	int i, j;

	for (j = 0; j < AUD_MBX_ID_MAX; j++) {
		if (mbx_drv_p[j].mbx_drv.virt_base) {
			/* init mailbox channel share memory head info */
			for (i = 0; i < MBX_CH_MAX; i++) {
				mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_drv_p[j].mbx_drv.mbx_info[i];

				mutex_lock(&mbx_ch_info->lock);

				mbx_head = (struct aud_mbx_head *)mbx_ch_info->smem_vir_base;
				mbx_head->msg_base = mbx_ch_info->smem_phy_l +
					sizeof(struct aud_mbx_head);

				mbx_head->put_msg_cnt = 0;
				mbx_head->put_msg_idx = 0;
				mbx_head->get_msg_cnt = 0;
				mbx_head->get_msg_idx = 0;
				mbx_head->ov_flag = 0;

				mutex_unlock(&mbx_ch_info->lock);
			}
		}
	}

	AUD_LOG_INFO(AUD_COMM, "mbx smem head reset.");
}

struct aud_mbx_drv_priv *aud_mbx_drv_get(enum aud_mbx_id_idx mbx_id)
{
	return &mbx_drv_p[mbx_id];
}

static struct aud_mbx_drv_ops mbx_drv_ops = {
	.msg_put = xr_mbx_msg_put,
	.msg_get = xr_mbx_msg_get,
	.msg_dump = xr_mbx_msg_dump,
	.msg_param_get = xr_mbx_msg_param_get,
	.reset = xr_mbx_msg_reset,
};

static void xr_mbx_param_init(struct aud_mbx_drv *mbx_drv)
{
	struct aud_mbx_ch_info *mbx_ch_info = NULL;
	struct aud_mbx_head *mbx_head = NULL;
	int i = 0;
	void *smem_base_ptr = NULL;
	uint32_t mbx_ch_base = 0;
	uint32_t mbx_ch_smem_size = 0;

	/* map mailbox share memory get */
	switch (mbx_drv->mbx_id) {
	case AUD_MBX_ID_1:
		smem_base_ptr = mbx_drv->virt_base;
		mbx_ch_base = mbx_drv->phy_base;
		break;
	case AUD_MBX_ID_2:
		smem_base_ptr = mbx_drv->virt_base + mbx_drv->base_offset;
		mbx_ch_base = mbx_drv->phy_base + mbx_drv->base_offset;
		break;
	case AUD_MBX_ID_3:
		smem_base_ptr = mbx_drv->virt_base + mbx_drv->base_offset;
		mbx_ch_base = mbx_drv->phy_base + mbx_drv->base_offset;
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "error mbx id: %d", mbx_drv->mbx_id);
		break;
	}

	/* init ap to dsp mailbox channel driver info */
	mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_drv->mbx_info[MBX_CH_AP_DSP];
	mbx_ch_info->smem_vir_base = smem_base_ptr;
	mbx_ch_info->smem_phy_h = 0;
	mbx_ch_info->smem_phy_l = mbx_ch_base;
	mbx_ch_info->mbx_blk_num = AP_DSP_MBX_BLK_NUM;
	mbx_ch_smem_size = sizeof(struct aud_mbx_head) +
		AP_DSP_MBX_BLK_NUM * MBX_BLK_SIZE;
	AUD_LOG_DBG(AUD_COMM, "mbx ap-dsp smem init. phy(0x%x) vir(%p)",
		mbx_ch_info->smem_phy_l, mbx_ch_info->smem_vir_base);

	/* init dsp to ap mailbox channel driver info */
	mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_drv->mbx_info[MBX_CH_DSP_AP];
	mbx_ch_info->smem_vir_base = smem_base_ptr + mbx_ch_smem_size;
	mbx_ch_info->smem_phy_h = 0;
	mbx_ch_info->smem_phy_l = mbx_ch_base + mbx_ch_smem_size;
	mbx_ch_info->mbx_blk_num = DSP_AP_MBX_BLK_NUM;
	AUD_LOG_DBG(AUD_COMM, "mbx dsp-ap smem init. phy(0x%x) vir(%p)",
		mbx_ch_info->smem_phy_l, mbx_ch_info->smem_vir_base);

	/* init mailbox channel share memory head info */
	for (i = 0; i < MBX_CH_MAX; i++) {
		mbx_ch_info = (struct aud_mbx_ch_info *)&mbx_drv->mbx_info[i];

		mbx_ch_info->mbx_blk_size = MBX_BLK_SIZE;
		mutex_init(&mbx_ch_info->lock);

		mbx_head = (struct aud_mbx_head *)mbx_ch_info->smem_vir_base;
		mbx_head->msg_base = mbx_ch_info->smem_phy_l +
			sizeof(struct aud_mbx_head);

		if (i == MBX_CH_AP_DSP)
			mbx_head->mbx_blk_num = AP_DSP_MBX_BLK_NUM;
		else
			mbx_head->mbx_blk_num = DSP_AP_MBX_BLK_NUM;

		mbx_head->mbx_blk_size = MBX_BLK_SIZE;
		mbx_head->put_msg_cnt = 0;
		mbx_head->put_msg_idx = 0;
		mbx_head->get_msg_cnt = 0;
		mbx_head->get_msg_idx = 0;
		mbx_head->ov_flag = 0;
	}
}

static void xr_audio_mbx_drv_init(struct audio_mbx_dev *mbx_dev)
{
	/* get mbx static mem */
	if (!mbx_base_p.mbx_ch_base) {
		mbx_base_p.smem_base_ptr = xr_audio_memory_alloc(MBX_MEM, NULL,
			(void *)&mbx_base_p.mbx_ch_base, MBH_MAX_SIZE);
	}

	/* fill mbox param */
	mbx_drv_p[mbx_dev->id].mbx_drv.mbx_id = mbx_dev->id;
	mbx_drv_p[mbx_dev->id].ops = &mbx_drv_ops;
	mbx_drv_p[mbx_dev->id].mbx_drv.virt_base = mbx_base_p.smem_base_ptr;
	mbx_drv_p[mbx_dev->id].mbx_drv.phy_base = mbx_base_p.mbx_ch_base;
	mbx_drv_p[mbx_dev->id].mbx_drv.base_offset = mbx_dev->mbx_base_offset;
	xr_mbx_param_init(&mbx_drv_p[mbx_dev->id].mbx_drv);
}

static int xr_audio_mbx_probe(struct platform_device *pdev)
{
	struct audio_mbx_dev *mbx_dev;
	int ret;

	mbx_dev = devm_kzalloc(&pdev->dev, sizeof(struct audio_mbx_dev), GFP_KERNEL);
	if (!mbx_dev)
		return -ENOMEM;

	mbx_dev->dev = &pdev->dev;
	platform_set_drvdata(pdev, mbx_dev);

	ret = of_property_read_u32(pdev->dev.of_node, "mbx-id",
				&mbx_dev->id);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "missing mbx id:%d", mbx_dev->id);
		return -EINVAL;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "mbx-base-offset",
				&mbx_dev->mbx_base_offset);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "missing mbx base offset:%d", mbx_dev->mbx_base_offset);
		return -EINVAL;
	}

	AUD_LOG_DBG(AUD_COMM, "mbx id: %d, offset: 0x%x", mbx_dev->id,
		mbx_dev->mbx_base_offset);

	xr_audio_mbx_drv_init(mbx_dev);

	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_audio_mbx_remove(struct platform_device *pdev)
{
	//struct audio_mbx_dev *mbx_dev = platform_get_drvdata(pdev);

	AUD_LOG_INFO(AUD_COMM, "end");
}
#else
static int xr_audio_mbx_remove(struct platform_device *pdev)
{
	//struct audio_mbx_dev *mbx_dev = platform_get_drvdata(pdev);

	AUD_LOG_INFO(AUD_COMM, "end");
	return 0;
}
#endif

static const struct of_device_id xr_audio_mbx_dt_match[] = {
	{ .compatible = "xring,audio-mbx-drv", },
	{},
};

static struct platform_driver xr_audio_mbx_driver = {
	.driver = {
		.name = "xr-audio-mbx",
		.owner = THIS_MODULE,
		.of_match_table = xr_audio_mbx_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_audio_mbx_probe,
	.remove = xr_audio_mbx_remove,
};

int xr_audio_mbx_init(void)
{
	return platform_driver_register(&xr_audio_mbx_driver);
}

void xr_audio_mbx_exit(void)
{
	platform_driver_unregister(&xr_audio_mbx_driver);
}

/* Module information */
MODULE_DESCRIPTION("XRING AUDIO MBX DRV");
MODULE_LICENSE("Dual BSD/GPL");
