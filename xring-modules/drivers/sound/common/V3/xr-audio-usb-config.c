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

#include <linux/init.h>
#include <linux/err.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/time.h>
#include <linux/slab.h>
#include <linux/errno.h>
#include <linux/delay.h>
#include <linux/debugfs.h>
#include <linux/usb/audio.h>
#include <linux/usb/audio-v2.h>
#include <linux/uaccess.h>
#include <linux/input.h>
#include <sound/pcm.h>
#include <sound/pcm_params.h>
#include <sound/core.h>
#include <sound/asound.h>
#include <linux/usb.h>
#include <linux/iommu.h>
#include <linux/dma-mapping.h>
#include <linux/dma-map-ops.h>
#include <linux/platform_device.h>
#include <linux/usb.h>
#include <linux/usb/audio.h>
#include <linux/usb/audio-v2.h>
#include <linux/usb/audio-v3.h>
#include <linux/version.h>

#include "xr-acore.h"
#include "xr-acore-api.h"
#include "xr-acore-utils.h"
#include "xr-audio-mailbox.h"
#include "xr-audio-usb-config.h"
#include "xr-audio-log.h"

#define XR_AUSB_CFG_TYPE (1)

/*************************************************************************/

int xr_audio_usb_config_type(void)
{
	return XR_AUSB_CFG_TYPE;
}

int xr_audio_usb_offload_info_query(struct aud_usb_dev *dev,
	struct aud_usb_offload_info *info, struct snd_usb_substream *subs)
{
	struct snd_usb_endpoint *data_ep = NULL;
	const struct audioformat *fmt;
	int ret = EOK;
#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
	struct usb_host_interface *usb_ctrl_intf;
#endif

	if (IS_ERR_OR_NULL(subs)) {
		AUD_LOG_INFO(AUD_COMM, "subs null");
		ret = -EINVAL;
		goto out;
	}

	ret = snd_usb_lock_shutdown(dev->chip);
	if (ret < 0)
		goto out;

	data_ep = subs->data_endpoint;
	if (data_ep == NULL) {
		AUD_LOG_INFO(AUD_COMM, "data ep empty");
		ret = -EINVAL;
		goto unlock_out;
	}

	/* get format attributes for sample rate config */
	fmt = data_ep->cur_audiofmt;
	if (fmt && (fmt->protocol == UAC_VERSION_1)) {
		AUD_LOG_DBG(AUD_COMM, "attributes=0x%x", fmt->attributes);
		info->attributes = (uint8_t)fmt->attributes;
	} else
		info->attributes = 0;

	AUD_LOG_DBG(AUD_COMM, "intf=%d alts=%d nurbs=%d max_packet_size=%d",
		data_ep->iface, data_ep->altsetting,
		data_ep->nurbs, data_ep->maxpacksize);
	AUD_LOG_DBG(AUD_COMM, "pipe=0x%x packets=%d", data_ep->pipe,
		data_ep->urb[0].packets);

	info->intf_num = data_ep->iface;
	info->alt_setting = data_ep->altsetting;
	info->nurbs = data_ep->nurbs;
	info->max_packet_size = data_ep->maxpacksize;
	info->pipe = data_ep->pipe;
	info->packet_num = data_ep->urb[0].packets;
	info->datainterval = data_ep->datainterval;

	info->idle_intf_num = dev->intf0_num;
	info->idle_alt_setting = dev->alt0_setting;

	if (subs->sync_endpoint) {
		info->sync_pipe = subs->sync_endpoint->pipe;
		info->sync_interval = subs->sync_endpoint->syncinterval;
		AUD_LOG_DBG(AUD_COMM, "sync ep: pipe(0x%x) datainterval(0x%x) syncinterval(0x%x)",
			subs->sync_endpoint->pipe, subs->sync_endpoint->datainterval,
			subs->sync_endpoint->syncinterval);
	}

	AUD_LOG_DBG(AUD_COMM, "intf0=%d alt0=%d intr_num=%d alt_setting=%d interval=%d",
		info->idle_intf_num, info->idle_alt_setting,
		info->intf_num, info->alt_setting, info->datainterval);

	info->clock_id = (int32_t)xr_audio_usb_clock_find_source(dev->chip,
			subs->cur_audiofmt, true);
	if (info->clock_id < 0) {
		/* We did not find a valid clock, but that might be
		 * because the current sample rate does not match an
		 * external clock source. Try again without validation
		 * and we will do another validation after setting the
		 * rate.
		 */
		AUD_LOG_DBG(AUD_COMM, "try find clock again");
		info->clock_id = xr_audio_usb_clock_find_source(dev->chip,
			subs->cur_audiofmt, false);

		/* Hardcoded sample rates */
		if (dev->chip->quirk_flags & QUIRK_FLAG_IGNORE_CLOCK_SOURCE)
			info->clock_id = 0;

		if (info->clock_id < 0)
			info->clock_id = 0;
	}

	info->protocol = subs->cur_audiofmt->protocol;

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
	if (fmt) {
		usb_ctrl_intf = snd_usb_find_ctrl_interface(dev->chip, fmt->iface);
		info->ctrl_intf = snd_usb_ctrl_intf(usb_ctrl_intf);
	} else {
		AUD_LOG_ERR(AUD_COMM, "fmt is null");
		ret = -1;
		goto unlock_out;
	}
#else
	info->ctrl_intf = snd_usb_ctrl_intf(dev->chip);
#endif

	if (dev->jack_type == SND_JACK_MICROPHONE)
		info->dev_type = 1;
	else if (dev->jack_type == SND_JACK_HEADPHONE)
		info->dev_type = 2;
	else
		info->dev_type = 0;

	AUD_LOG_INFO(AUD_COMM, "clock_id(0x%x) protocol(0x%x) ctrl_intf(0x%x), usb device type(%d)",
		info->clock_id, info->protocol, info->ctrl_intf, info->dev_type);

unlock_out:
	snd_usb_unlock_shutdown(dev->chip);

out:
	return ret;
}

int xr_audio_usb_port_disable(struct aud_usb_dev *dev, int dir,
	struct dai_format dai_fmt)
{
	struct snd_usb_audio *chip = dev->chip;
	struct snd_pcm_hw_params params;
	struct snd_usb_substream *subs = NULL;
	int strm_act = 0;
	int ret = EOK;

	if (dir > STRM_DIR_CAPTURE) {
		AUD_LOG_INFO(AUD_COMM, "dir:%d invalid", dir);
		return ret;
	}

	strm_act = atomic_read(&dev->strm_active[!!dir]);
	if (!strm_act) {
		AUD_LOG_INFO(AUD_COMM, "stream %d already inactive.", dir);
		goto out;
	} else if (strm_act > 1) {
		atomic_dec(&dev->strm_active[!!dir]);
		AUD_LOG_INFO(AUD_COMM, "dec active count.");
		goto out;
	} else
		AUD_LOG_DBG(AUD_COMM, "strm_act=%d", strm_act);

	subs = dev->subs[!!dir];
	atomic_dec(&dev->strm_active[!!dir]);

	if (IS_ERR_OR_NULL(subs) || IS_ERR_OR_NULL(subs->stream)) {
		AUD_LOG_INFO(AUD_COMM, "subs or stream is NULL.");
		goto out;
	}

	if (!snd_usb_lock_shutdown(chip)) {
		if (subs != xr_audio_usb_format_find(chip, dir, dai_fmt, &params))
			AUD_LOG_INFO(AUD_COMM, "subs unmatch.");
		snd_usb_unlock_shutdown(chip);
	}

	xr_audio_usb_hw_free(subs);

	xr_audio_usb_close(subs);

	if (dir == STRM_DIR_PLAYBACK)
		dev->subs[0] = NULL;
	else
		dev->subs[1] = NULL;

out:
	AUD_LOG_INFO(AUD_COMM, "dir:%d disable:%d completed.", dir, strm_act);

	return ret;
}

int xr_audio_usb_port_enable(struct aud_usb_dev *dev,
	struct aud_usb_offload_info *info, int dir,
	struct dai_format dai_fmt)
{
	struct snd_usb_audio *chip = dev->chip;
	struct snd_pcm_hw_params params;
	struct snd_usb_substream *subs = NULL;
	int strm_act = 0;
	int ret = EOK;

	AUD_LOG_INFO(AUD_COMM, "open dir:%d", dir);
	if (dir > STRM_DIR_CAPTURE) {
		AUD_LOG_INFO(AUD_COMM, "dir:%d invalid", dir);
		return ret;
	}

	strm_act = atomic_read(&dev->strm_active[!!dir]);
	if (strm_act && dev->subs[!!dir]) {
		atomic_inc(&dev->strm_active[!!dir]);
		subs = dev->subs[!!dir];
		goto out;
	}

	subs = xr_audio_usb_open(chip, dir, dai_fmt, &params);
	if (IS_ERR_OR_NULL(subs)) {
		AUD_LOG_ERR(AUD_COMM, "audio usb open fail");
		ret = -EINVAL;
		goto open_fail;
	}

	AUD_LOG_DBG(AUD_COMM, "prepare hw parameter config");

	ret = xr_audio_usb_hw_params(subs, &params);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "audio usb parameter fail");
		goto hw_fail;
	}

	ret = xr_audio_usb_pcm_prepare(subs);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "audio usb prepare fail");
		goto pre_fail;
	}

	atomic_inc(&dev->strm_active[!!dir]);
	dev->subs[!!dir] = subs;

out:
	ret = xr_audio_usb_offload_info_query(dev, info, subs);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "audio usb offload info query failed");

	return ret;

pre_fail:
	xr_audio_usb_hw_free(subs);

hw_fail:
	xr_audio_usb_close(subs);

open_fail:
	return ret;
}

int xr_audio_usb_param_config(struct aud_usb_dev *dev,
	struct aud_usb_offload_info *info, int dir,
	struct dai_format dai_fmt, bool en)
{
	int ret = EOK;
	int strm_active0, strm_active1;

	strm_active0 = atomic_read(&dev->strm_active[0]);
	strm_active1 = atomic_read(&dev->strm_active[1]);

	AUD_LOG_INFO(AUD_COMM, "en:%d dir:%d active:%d %d",
		en, dir, strm_active0, strm_active1);

	if (en)
		ret = xr_audio_usb_port_enable(dev, info, dir, dai_fmt);
	else
		ret = xr_audio_usb_port_disable(dev, dir, dai_fmt);

	return ret;
}

int xr_audio_usb_connect_msg_send(struct snd_usb_audio *chip)
{
	struct xring_aud_msg usb_status_msg = {0};

	/* fill usb status notify message */
	usb_status_msg.header.scene_id = (uint8_t)ADSP_SCENE_NONE;
	usb_status_msg.header.ins_id = 0;
	usb_status_msg.header.cmd_id = ADSP_HW_MODULE_CTRL;

	usb_status_msg.header.func_id = ADSP_SET_USB_CONNECT;
	usb_status_msg.header.len = sizeof(struct xring_aud_msg_header);

	if (usb_status_msg.header.len > MBX_BLK_SIZE) {
		AUD_LOG_ERR(AUD_COMM, "Invalid message length(%d)",
			usb_status_msg.header.len);
		return -EINVAL;
	}

	usb_status_msg.header.result = 0;
	usb_status_msg.header.msg_source = AP_AUDIO_MSG;

	/* send audio usb status message */
	return xr_acore_message_send((struct xring_aud_msg *)&usb_status_msg);
}

int xr_audio_usb_disconnect_msg_send(void)
{
	struct xring_aud_msg usb_status_msg = {0};

	/* fill usb status notify message */
	usb_status_msg.header.scene_id = (uint8_t)ADSP_SCENE_NONE;
	usb_status_msg.header.ins_id = 0;
	usb_status_msg.header.cmd_id = ADSP_HW_MODULE_CTRL;

	usb_status_msg.header.func_id = ADSP_SET_USB_DISCONNECT;
	usb_status_msg.header.len = sizeof(struct xring_aud_msg_header);
	usb_status_msg.header.result = 0;
	usb_status_msg.header.msg_source = AP_AUDIO_MSG;

	/* send audio usb status message */
	return xr_acore_message_send((struct xring_aud_msg *)&usb_status_msg);
}

