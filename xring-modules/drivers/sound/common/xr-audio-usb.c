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
#include "xr-audio-usb.h"
#include "xr-audio-usb-config.h"
#include "xr-audio-log.h"


/****************** static parameter begin **********************/

static struct aud_usb_dev audev[SNDRV_CARDS];
static struct aud_usb_cfg aucfg;

/****************** static parameter end ***********************/


/****************** function define begin **********************/
static void xr_audio_usb_ep_info(int card_id);
static void xr_audio_usb_disconnect(struct snd_usb_audio *chip);

/****************** function define end ************************/


void usb2aud_cb_register(usb2adu_cb cb, void *priv)
{
	AUD_LOG_DBG(AUD_COMM, "enter");
	aucfg.usb_cb = cb;
	aucfg.usb_priv = priv;
}
EXPORT_SYMBOL(usb2aud_cb_register);

void usb2aud_cb_unregister(void)
{
	AUD_LOG_DBG(AUD_COMM, "enter");
	aucfg.usb_cb = NULL;
	aucfg.usb_priv = NULL;
}
EXPORT_SYMBOL(usb2aud_cb_unregister);

void usb2aud_ops_register(void *ops, void *priv)
{
	AUD_LOG_DBG(AUD_COMM, "enter");
	aucfg.usb_ops = (struct snd_ops *)ops;
	aucfg.usb_priv = priv;
}
EXPORT_SYMBOL(usb2aud_ops_register);

void usb2aud_ops_unregister(void)
{
	AUD_LOG_DBG(AUD_COMM, "enter");
	aucfg.usb_ops = NULL;
	aucfg.usb_priv = NULL;
}
EXPORT_SYMBOL(usb2aud_ops_unregister);

void xr_audio_usb_mode_set(int usb_offload)
{
	int card_id = -1;
	int i = 0;

	/* set usb no-offload mode */
	if (usb_offload) {
		AUD_LOG_INFO(AUD_COMM, "offload mode");
		aucfg.usb_mode = 0;
	} else {
		AUD_LOG_INFO(AUD_COMM, "no-offload mode");
		aucfg.usb_mode = 1;
	}

	for (i = 0; i < SNDRV_CARDS; i++) {
		if (atomic_read(&audev[i].connected)) {
			card_id = i;
			AUD_LOG_INFO(AUD_COMM, "usb card(%d) connect before mode config", card_id);
			//if (audev[card_id].chip)
			//	xr_audio_usb_disconnect(audev[card_id].chip);
		}
	}
}

static void xr_audio_usb_mode_get(struct snd_usb_audio *chip)
{
	if ((aucfg.usb_cb != NULL) && (chip->dev != NULL)) {
		if (aucfg.usb_cb((void *)chip->dev) == true) {
			AUD_LOG_INFO(AUD_COMM, "offload mode");
			aucfg.usb_mode = 0;
		} else {
			AUD_LOG_INFO(AUD_COMM, "no-offload mode");
			aucfg.usb_mode = 1;
		}
	} else if (aucfg.usb_ops != NULL) {
		if (aucfg.usb_ops->port_offload((void *)chip->dev) == false) {
			AUD_LOG_INFO(AUD_COMM, "no-offload mode");
			aucfg.usb_mode = 1;
		} else {
			AUD_LOG_INFO(AUD_COMM, "offload mode");
			aucfg.usb_mode = 0;
		}
	} else
		AUD_LOG_INFO(AUD_COMM, "usb cb and ops null");
}

void xr_audio_usb_status_notify_complete(int cmd)
{
	AUD_LOG_INFO(AUD_COMM, "usb cmd(0x%x) RSP", cmd);

	atomic_set(&aucfg.ausb_wait, 0);
	wake_up(&aucfg.ausb_wait_que);
}

static int xr_audio_usb_status_notify(struct snd_usb_audio *chip, int cmd)
{
	int ret = EOK;

	AUD_LOG_INFO(AUD_COMM, "cmd is 0x%x.", cmd);

	if (cmd == ADSP_SET_USB_CONNECT)
		ret = xr_audio_usb_connect_msg_send(chip);
	else
		ret = xr_audio_usb_disconnect_msg_send();

	if (ret < 0) {
		ret = -EINVAL;
		AUD_LOG_ERR(AUD_CORE, "send start message failure.");
		return ret;
	}

	atomic_set(&aucfg.ausb_wait, 1);
	/* wait for dsp startup ack */
	ret = wait_event_timeout(aucfg.ausb_wait_que,
		!atomic_read(&aucfg.ausb_wait), WAIT_TIMEOUT_SHORT);
	if (!ret && atomic_read(&aucfg.ausb_wait))
		AUD_LOG_INFO(AUD_CORE, "wait usb notify complete.");

	return ret;
}

int xr_audio_usb_connect_status_get(void)
{
	int card_id = aucfg.cur_card_num;
	int conn_status;

	if (card_id >= SNDRV_CARDS) {
		AUD_LOG_INFO(AUD_COMM, "card id %d invalid", card_id);
		return -EINVAL;
	}

	conn_status = atomic_read(&audev[card_id].connected);

	AUD_LOG_INFO(AUD_COMM, "audio usb %d connect status %d", card_id, conn_status);

	return conn_status;
}

int xr_audio_usb_offload_param_prepare(int dir,
	struct dai_format dai_fmt)
{
	int ret = EOK;
	int card_id = aucfg.cur_card_num;
	struct snd_usb_substream *subs = NULL;
	struct snd_usb_endpoint *data_ep = NULL;
	struct snd_usb_endpoint *sync_ep = NULL;
	struct aud_usb_dev *auDev = NULL;
	struct snd_pcm_hw_params params;

	if (dir >= STREAM_DIR_MAX) {
		AUD_LOG_INFO(AUD_COMM, "stream dir(%d) unexpected", dir);
		return -EINVAL;
	}

	if (!atomic_read(&audev[card_id].connected)) {
		AUD_LOG_INFO(AUD_COMM, "audio usb %d not connect", card_id);
		return -EINVAL;
	}
	auDev = (struct aud_usb_dev *)&audev[card_id];

	subs = xr_audio_usb_format_find(auDev->chip, dir, dai_fmt, &params);
	if (subs == NULL) {
		AUD_LOG_INFO(AUD_COMM, "subs unmatch");
		return -EINVAL;
	}

	ret = snd_usb_hw_params(subs, &params);
	if (ret < 0) {
		AUD_LOG_INFO(AUD_COMM, "audio usb parameter fail");
		return -EINVAL;
	}

	data_ep = subs->data_endpoint;
	if (data_ep == NULL) {
		AUD_LOG_INFO(AUD_COMM, "data ep empty");
		return -EINVAL;
	}

	AUD_LOG_INFO(AUD_COMM,
		"dir=%d pipe=0x%x packets=%d, intf=%d alts=%d nurbs=%d max_packet_size=%d",
		dir, data_ep->pipe, data_ep->urb[0].packets,
		data_ep->iface, data_ep->altsetting,
		data_ep->nurbs, data_ep->maxpacksize);

	auDev->info[dir].intf_num = data_ep->iface;
	auDev->info[dir].alt_setting = data_ep->altsetting;
	auDev->info[dir].idle_intf_num = auDev->intf0_num;
	auDev->info[dir].alt_setting = auDev->alt0_setting;
	auDev->info[dir].nurbs = data_ep->nurbs;
	auDev->info[dir].max_packet_size = data_ep->maxpacksize;
	auDev->info[dir].pipe = data_ep->pipe;
	auDev->info[dir].packet_num = data_ep->urb[0].packets;

	sync_ep = subs->sync_endpoint;
	if (sync_ep) {
		auDev->info[dir].sync_pipe = sync_ep->pipe;
		auDev->info[dir].sync_interval = sync_ep->syncinterval;
		AUD_LOG_INFO(AUD_COMM, "sync_pipe=0x%x datainterval=0x%x syncinterval=0x%x",
			sync_ep->pipe, sync_ep->datainterval, sync_ep->syncinterval);
	}

	return ret;
}

int xr_audio_usb_offload_param_get(struct aud_usb_offload_info *info,
	int dir, struct dai_format dai_fmt, int *usb_card_id)
{
	int ret = EOK;
	int card_id = aucfg.cur_card_num;
	struct aud_usb_dev *auDev = NULL;
	struct snd_usb_audio *chip = NULL;

	if (card_id >= SNDRV_CARDS) {
		AUD_LOG_INFO(AUD_COMM, "card id %d invalid", card_id);
		ret = -EINVAL;
		goto out;
	}

	if (!atomic_read(&audev[card_id].connected)) {
		AUD_LOG_INFO(AUD_COMM, "audio usb %d not connect", card_id);
		ret = -EINVAL;
		goto out;
	}
	auDev = (struct aud_usb_dev *)&audev[card_id];

	chip = auDev->chip;
	if ((chip == NULL) || (chip->card == NULL)) {
		AUD_LOG_INFO(AUD_COMM, "chip or card(%d) is NULL.", card_id);
		ret = -EINVAL;
		goto out;
	}

	if (dir == STRM_DIR_PLAYBACK) {
		if ((auDev->jack_type & SND_JACK_HEADPHONE) == 0) {
			AUD_LOG_INFO(AUD_COMM, "jack type(%d) unmatch", auDev->jack_type);
			ret = -EINVAL;
			goto out;
		}
	} else {
		if ((auDev->jack_type & SND_JACK_MICROPHONE) == 0) {
			AUD_LOG_INFO(AUD_COMM, "jack type(%d) unmatch", auDev->jack_type);
			ret = -EINVAL;
			goto out;
		}
	}

	ret = xr_audio_usb_param_config(auDev, info, dir, dai_fmt, true);
	if (ret < 0) {
		AUD_LOG_INFO(AUD_COMM, "parameter config fail");
		ret = -EINVAL;
		goto cfg_fail;
	}

	if (aucfg.usb_ops != NULL) {
		void *context = aucfg.usb_priv;
		struct snd_usb_substream *subs = auDev->subs[!!dir];

		AUD_LOG_INFO(AUD_COMM, "usb pid: 0x%x vid: 0x%x, start stream",
			USB_ID_PRODUCT(chip->usb_id),
			USB_ID_VENDOR(chip->usb_id));

		if (IS_ERR_OR_NULL(subs)) {
			AUD_LOG_ERR(AUD_COMM, "subs null");
			ret = -EINVAL;
			goto cfg_fail;
		}

		if (snd_usb_lock_shutdown(chip)) {
			AUD_LOG_ERR(AUD_COMM, "shutdown lock fail");
			ret = -EINVAL;
			goto cfg_fail;
		}

		ret = aucfg.usb_ops->start_stream(context, subs);
		if (ret < 0) {
			AUD_LOG_INFO(AUD_COMM, "parameter config fail");
			ret = -EINVAL;
			goto unlock_fail;
		}
		snd_usb_unlock_shutdown(chip);
	}

	*usb_card_id = card_id;

	return ret;

unlock_fail:
	snd_usb_unlock_shutdown(chip);

cfg_fail:
	xr_audio_usb_param_config(auDev, NULL, dir, dai_fmt, false);

out:
	return ret;
}

int xr_audio_usb_offload_param_release(int dir, struct dai_format dai_fmt, int usb_card_id)
{
	int ret = EOK;
	int card_id = usb_card_id;
	struct aud_usb_dev *auDev = NULL;
	struct snd_usb_audio *chip = NULL;

	if (!aucfg.usb_cfg_type)
		return ret;

	if (card_id >= SNDRV_CARDS) {
		AUD_LOG_INFO(AUD_COMM, "card id %d invalid", card_id);
		return -EINVAL;
	}

	if (!atomic_read(&audev[card_id].connected)) {
		AUD_LOG_INFO(AUD_COMM, "audio usb %d not connect", card_id);
		return ret;
	}
	auDev = (struct aud_usb_dev *)&audev[card_id];

	chip = auDev->chip;
	if ((chip == NULL) || (chip->card == NULL)) {
		AUD_LOG_INFO(AUD_COMM, "chip or card(%d) is NULL.", card_id);
		ret = -EINVAL;
		goto err_out;
	}

	if (dir == STRM_DIR_PLAYBACK) {
		if ((auDev->jack_type & SND_JACK_HEADPHONE) == 0) {
			AUD_LOG_INFO(AUD_COMM, "jack type(%d) unmatch",
				auDev->jack_type);
			ret = -EINVAL;
			goto err_out;
		}
	} else {
		if ((auDev->jack_type & SND_JACK_MICROPHONE) == 0) {
			AUD_LOG_INFO(AUD_COMM, "jack type(%d) unmatch",
				auDev->jack_type);
			ret = -EINVAL;
			goto err_out;
		}
	}

	AUD_LOG_INFO(AUD_COMM,
		"usb pid: 0x%x vid: 0x%x dir(%d) disable usb parameter",
		USB_ID_PRODUCT(chip->usb_id), USB_ID_VENDOR(chip->usb_id), dir);

	ret = xr_audio_usb_param_config(auDev, NULL, dir, dai_fmt, false);
	if (ret < 0)
		AUD_LOG_INFO(AUD_COMM, "parameter config fail");

err_out:
	return ret;
}

int xr_audio_usb_quirk_info_set(uint32_t usb_id, uint32_t quirk_type)
{
	int card_id = aucfg.cur_card_num;
	struct aud_usb_dev *auDev = NULL;
	struct snd_usb_audio *chip = NULL;

	if (!atomic_read(&audev[card_id].connected)) {
		AUD_LOG_INFO(AUD_COMM, "audio usb %d not connect", card_id);
		return -EINVAL;
	}
	auDev = (struct aud_usb_dev *)&audev[card_id];
	chip = auDev->chip;

	if ((usb_id != chip->usb_id) ||
	   (quirk_type & ~QUIRK_TYPE_VALID_MASK)) {
		AUD_LOG_ERR(AUD_COMM,
			"invalid usb_id 0x%x:0x%x quirk_type 0x%x, valid mask 0x%x",
			usb_id, chip->usb_id, quirk_type, QUIRK_TYPE_VALID_MASK);
		return -EINVAL;
	}

	chip->quirk_flags |= quirk_type;
	AUD_LOG_INFO(AUD_COMM, "chip->quirk_flags = 0x%x", chip->quirk_flags);

	return 0;
}

int xr_audio_usb_quirk_info_get(uint32_t *usb_id)
{
	int card_id = aucfg.cur_card_num;
	struct aud_usb_dev *auDev = NULL;
	struct snd_usb_audio *chip = NULL;


	if (!atomic_read(&audev[card_id].connected)) {
		AUD_LOG_INFO(AUD_COMM, "audio usb %d not connect", card_id);
		return -EINVAL;
	}
	auDev = (struct aud_usb_dev *)&audev[card_id];
	chip = auDev->chip;

	*usb_id = chip->usb_id;

	return 0;
}

bool xr_audio_usb_port_config_allow(int dir)
{
	int card_id = aucfg.cur_card_num;
	bool ret = true;

	struct aud_usb_dev *auDev = NULL;

	if (!aucfg.usb_cfg_type)
		return true;

	if (!atomic_read(&audev[card_id].connected)) {
		AUD_LOG_INFO(AUD_COMM, "audio usb %d not connect", card_id);
		return -EINVAL;
	}
	auDev = (struct aud_usb_dev *)&audev[card_id];

	if (atomic_read(&auDev->strm_active[!!dir]))
		ret = false;
	else
		ret = true;

	AUD_LOG_INFO(AUD_COMM, "ret:%d", ret);

	return ret;
}

int xr_audio_usb_info_query(void)
{
	int ret = EOK;
	int i = 0;

	AUD_LOG_INFO(AUD_COMM, "as follow:");

	for (i = 0; i < SNDRV_CARDS; i++) {
		if (atomic_read(&audev[i].connected)) {
			AUD_LOG_INFO(AUD_COMM, "  : card[%d] usb connect.", i);
			xr_audio_usb_ep_info(i);

			AUD_LOG_INFO(AUD_COMM, "    : intf(%d)(%d).",
				audev[i].info[0].intf_num, audev[i].info[1].intf_num);
			AUD_LOG_INFO(AUD_COMM, "    : alt_setting(%d)(%d).",
				audev[i].info[0].alt_setting, audev[i].info[1].alt_setting);
			AUD_LOG_INFO(AUD_COMM, "    : nurbs(%d)(%d).",
				audev[i].info[0].nurbs, audev[i].info[1].nurbs);
			AUD_LOG_INFO(AUD_COMM, "    : packet_num(%d)(%d).",
				audev[i].info[0].packet_num, audev[i].info[1].packet_num);
			AUD_LOG_INFO(AUD_COMM, "    : pipe(%x)(%x).",
				audev[i].info[0].pipe, audev[i].info[1].pipe);
			AUD_LOG_INFO(AUD_COMM, "    : max_packet_size(%x)(%x).",
				audev[i].info[0].max_packet_size, audev[i].info[1].max_packet_size);
		}
	}

	return ret;
}

static void xr_audio_usb_ep_info(int card_id)
{
	int i = 0;
	struct snd_usb_audio *chip = NULL;
	struct snd_usb_stream *as = NULL;
	struct snd_usb_substream *subs = NULL;

	chip = audev[card_id].chip;
	AUD_LOG_INFO(AUD_COMM, "card[%d] connect status:%d",
		card_id, atomic_read(&audev[card_id].connected));

	if (chip) {
		list_for_each_entry(as, &chip->pcm_list, list) {
			for (i = 0; i < STREAM_DIR_MAX; i++) {
				subs = &as->substream[i];
				if (subs->data_endpoint) {
					AUD_LOG_INFO(AUD_COMM,
						"strm[%d]: rate(%d) chs(%d) format(%s) p_bytes(%d)",
						i, subs->data_endpoint->cur_rate,
						subs->data_endpoint->cur_channels,
						snd_pcm_format_name(subs->data_endpoint->cur_format),
						subs->data_endpoint->cur_frame_bytes);
				}
			}
		}
	}
}



static int xr_audio_usb_suspend(struct usb_interface *intf, pm_message_t message)
{
	int card_id = aucfg.cur_card_num;
	int ret = EOK;
	struct aud_usb_dev *auDev = NULL;

	if (!atomic_read(&audev[card_id].connected)) {
		AUD_LOG_INFO(AUD_COMM, "audio usb %d not connect", card_id);
		return -EINVAL;
	}
	auDev = (struct aud_usb_dev *)&audev[card_id];

	if (!atomic_read(&auDev->strm_active[0]) &&
		!atomic_read(&auDev->strm_active[1])) {
		AUD_LOG_INFO(AUD_COMM, "trigger suspend");
		ret = auDev->suspend(intf, message);
		if (ret != EOK) {
			AUD_LOG_ERR(AUD_COMM, "suspend fail");
			return ret;
		}

		auDev->suspend_num++;
	}

	AUD_LOG_INFO(AUD_COMM, "suspend num %d", auDev->suspend_num);

	return ret;
}

static int xr_audio_usb_resume(struct usb_interface *intf)
{
	int card_id = aucfg.cur_card_num;
	int ret = EOK;
	struct aud_usb_dev *auDev = NULL;

	if (!atomic_read(&audev[card_id].connected)) {
		AUD_LOG_INFO(AUD_COMM, "audio usb %d not connect", card_id);
		return -EINVAL;
	}
	auDev = (struct aud_usb_dev *)&audev[card_id];

	if (auDev->suspend_num) {
		auDev->resume(intf);
		if (ret != EOK) {
			AUD_LOG_ERR(AUD_COMM, "resume fail");
			return ret;
		}

		auDev->suspend_num--;
	}
	AUD_LOG_INFO(AUD_COMM, "suspend num %d", auDev->suspend_num);

	return ret;
}

static void xr_audio_usb_sr_redirect(struct usb_interface *intf, struct aud_usb_dev *dev)
{
	struct usb_driver *drv;

	if (intf && intf->dev.driver) {
		drv = to_usb_driver(intf->dev.driver);
		if (drv) {
			dev->suspend = xr_audio_usb_suspend;
			dev->resume = xr_audio_usb_resume;

			AUD_LOG_INFO(AUD_COMM, "sr(%llx)(%llx) complete",
				(uint64_t)drv->suspend, (uint64_t)drv->resume);
		} else
			AUD_LOG_INFO(AUD_COMM, "usb driver null");
	} else
		AUD_LOG_INFO(AUD_COMM, "usb interface null");
}

static void xr_audio_usb_connect(struct snd_usb_audio *chip)
{
	struct usb_interface *intf;
	struct usb_host_interface *alts;
	struct snd_usb_stream *as;
	struct snd_usb_substream *subs;
	struct audioformat *fp;

	struct aud_usb_dev *auDev;
	int card_num = 0;
	int num_fmt = 0;

	struct acore_client *ac = NULL;

	if (!chip || !chip->card) {
		AUD_LOG_ERR(AUD_COMM, "chip is null");
		return;
	}

	xr_audio_usb_mode_get(chip);

	if (!aucfg.usb_cfg_type && aucfg.usb_mode)
		return;

	AUD_LOG_INFO(AUD_COMM, "intf num=%d", chip->num_interfaces);

	card_num = chip->card->number;
	if (card_num >= SNDRV_CARDS) {
		AUD_LOG_ERR(AUD_COMM, "Invalid card number(%d)", card_num);
		return;
	}

	auDev = (struct aud_usb_dev *)&audev[card_num];
	if (atomic_read(&auDev->connected)) {
		AUD_LOG_ERR(AUD_COMM, "card number %d already connect", card_num);
		return;
	}

	/* get usb interface */
	intf = chip->intf[chip->num_interfaces - 1];
	if (intf == NULL) {
		AUD_LOG_ERR(AUD_COMM, "intf is null");
		return;
	}

	AUD_LOG_INFO(AUD_COMM, "intf: %s. card_number:%d",
		dev_name(&intf->dev), card_num);

	/* update audio usb device info */
	auDev->udev = interface_to_usbdev(intf);
	auDev->chip = chip;
	auDev->card_num = chip->card->number;

	alts = &intf->altsetting[0];
	auDev->intf0_num =
		get_iface_desc(alts)->bInterfaceNumber;
	auDev->alt0_setting =
		get_iface_desc(alts)->bAlternateSetting;
	auDev->intf = intf;

	AUD_LOG_INFO(AUD_COMM, "intf0_num: %d. alt0_setting:%d",
		auDev->intf0_num, auDev->alt0_setting);

	list_for_each_entry(as, &chip->pcm_list, list) {
		AUD_LOG_INFO(AUD_COMM, "fmt list: type %d", as->fmt_type);

		subs = &as->substream[0];
		AUD_LOG_INFO(AUD_COMM, "as0: index(%d) dir(%d) ep(%d).",
			as->pcm_index, subs->direction, subs->endpoint);
		if (subs->cur_audiofmt)
			AUD_LOG_INFO(AUD_COMM, "subs0 fmt: channels(%d) type(%d) iface(%d) altsetting(%d).",
				subs->cur_audiofmt->channels,
				subs->cur_audiofmt->fmt_type,
				subs->cur_audiofmt->iface,
				subs->cur_audiofmt->altsetting);

		if (subs->sync_endpoint)
			AUD_LOG_INFO(AUD_COMM, "subs0 sync ep pipe=0x%x", subs->sync_endpoint->pipe);

		AUD_LOG_INFO(AUD_COMM, "subs0 format num=%d", subs->num_formats);
		num_fmt = subs->num_formats;

		list_for_each_entry(fp, &subs->fmt_list, list) {
			AUD_LOG_INFO(AUD_COMM, "fp num index:%d", num_fmt);

			if ((num_fmt > 0) && fp) {
				num_fmt--;
				AUD_LOG_INFO(AUD_COMM, "out protocol:%d", fp->protocol);

				AUD_LOG_INFO(AUD_COMM,
					"subs[0]: endpoint(%d) iface(%d) altsetting(%d)",
					fp->endpoint, fp->iface, fp->altsetting);
				AUD_LOG_INFO(AUD_COMM,
					"subs[0]: rate max(%d) min(%d)",
					fp->rate_max, fp->rate_min);
				AUD_LOG_INFO(AUD_COMM,
					"subs[0]: fmt_type(%d) fmt_bits(%d) formats(%llx) channels(%d)",
					fp->fmt_type, fp->fmt_bits, fp->formats, fp->channels);
				auDev->jack_type |= SND_JACK_HEADPHONE;
			} else
				break;
		}

		subs = &as->substream[1];
		AUD_LOG_INFO(AUD_COMM, "as1: index(%d) dir(%d) ep(%d).",
			as->pcm_index, subs->direction, subs->endpoint);
		if (subs->cur_audiofmt)
			AUD_LOG_INFO(AUD_COMM, "subs1 fmt: channels(%d) type(%d) iface(%d) altsetting(%d).",
				subs->cur_audiofmt->channels,
				subs->cur_audiofmt->fmt_type,
				subs->cur_audiofmt->iface,
				subs->cur_audiofmt->altsetting);

		if (subs->sync_endpoint)
			AUD_LOG_INFO(AUD_COMM, "subs0 sync ep pipe=0x%x", subs->sync_endpoint->pipe);

		AUD_LOG_INFO(AUD_COMM, "subs1 format num=%d", subs->num_formats);
		num_fmt = subs->num_formats;

		list_for_each_entry(fp, &subs->fmt_list, list) {
			AUD_LOG_INFO(AUD_COMM, "fp num index:%d", num_fmt);

			if ((num_fmt > 0) && fp) {
				num_fmt--;
				AUD_LOG_INFO(AUD_COMM, "in protocol:%d", fp->protocol);
				AUD_LOG_INFO(AUD_COMM,
					"subs[1]: endpoint(%d) iface(%d) altsetting(%d)",
					fp->endpoint, fp->iface, fp->altsetting);
				AUD_LOG_INFO(AUD_COMM,
					"subs[1]: rate max(%d) min(%d)",
					fp->rate_max, fp->rate_min);
				AUD_LOG_INFO(AUD_COMM,
					"subs[1]: fmt_type(%d) fmt_bits(%d) formats(%llx) channels(%d)",
					fp->fmt_type, fp->fmt_bits, fp->formats, fp->channels);
				auDev->jack_type |= SND_JACK_MICROPHONE;
			} else
				break;
		}
	}

	if (!aucfg.pu_flag && (xr_adsp_vote_register(AUDIO_USB_CONN_SESS) < 0))
		AUD_LOG_INFO(AUD_COMM, "register usb connect power up fail.");

	/* update power flag status */
	aucfg.pu_flag = true;

	ac = (struct acore_client *)xr_acore_get_acore_client();
	if (!ac) {
		AUD_LOG_INFO(AUD_CORE, "audio client is NULL");
		return;
	}

	if (!ac->usb_conn)
		xr_audio_usb_status_notify(chip, ADSP_SET_USB_CONNECT);
	else
		ac->usb_conn = 1;

	if (aucfg.usb_cfg_type) {
		xr_audio_usb_sr_redirect(intf, auDev);

		/*
		 *	get keep adsp power on flag from usb driver
		 *	clear keep power on flag and vote unregister if false
		 */
		if (aucfg.usb_ops) {
			bool port_offload = aucfg.usb_ops->port_offload((void *)chip->dev);

			AUD_LOG_INFO(AUD_COMM, "keep power up flag(%d).",
				port_offload);

			/* power down */
			if (aucfg.pu_flag && (!port_offload)) {
				xr_adsp_vote_unregister(AUDIO_USB_CONN_SESS);
				aucfg.pu_flag = false;
			}
		}
	}

	atomic_set(&audev[card_num].connected, 1);
	aucfg.cur_card_num = card_num;

	AUD_LOG_INFO(AUD_COMM, "completed.");
}

static void xr_audio_usb_disconnect(struct snd_usb_audio *chip)
{
	int card_num;
	struct usb_interface *intf;
	struct acore_client *ac = NULL;
	struct aud_usb_dev *auDev;
	int i;

	if (!chip || !chip->card) {
		AUD_LOG_ERR(AUD_COMM, "chip null");
		return;
	}

	if (!aucfg.usb_cfg_type && aucfg.usb_mode) {
		AUD_LOG_INFO(AUD_COMM, "no-offload mode.");
		return;
	}

	card_num = chip->card->number;
	if (card_num >= SNDRV_CARDS) {
		AUD_LOG_ERR(AUD_COMM, "invalid card number(%d)", card_num);
		return;
	}

	AUD_LOG_INFO(AUD_COMM, "set audio usb card disconnect. number:%d.",
		chip->num_interfaces);

	/* get usb interface */
	intf = chip->intf[chip->num_interfaces - 1];
	if (intf == NULL) {
		AUD_LOG_ERR(AUD_COMM, "intf is null");
		return;
	}

	AUD_LOG_INFO(AUD_COMM, "intf: %s: card: %d",
		dev_name(&intf->dev), card_num);

	auDev = (struct aud_usb_dev *)&audev[card_num];
	if (atomic_read(&auDev->connected) == 0)
		return;

	atomic_set(&auDev->connected, 0);
	auDev->suspend_num = 0;
	auDev->jack_type = 0;
	atomic_set(&auDev->strm_active[0], 0);
	atomic_set(&auDev->strm_active[1], 0);
	auDev->subs[0] = NULL;
	auDev->subs[1] = NULL;

	if ((!aucfg.pu_flag) && (xr_adsp_vote_register(AUDIO_USB_CONN_SESS) < 0))
		AUD_LOG_INFO(AUD_COMM, "register usb connect power up fail.");
	aucfg.pu_flag = true;

	/* switch current card number */
	for (i = 0; i < SNDRV_CARDS; i++) {
		if (atomic_read(&audev[SNDRV_CARDS - i - 1].connected))
			break;
	}

	if (i >= SNDRV_CARDS) {
		xr_audio_usb_status_notify(chip, ADSP_SET_USB_DISCONNECT);

		ac = (struct acore_client *)xr_acore_get_acore_client();
		if (!ac) {
			AUD_LOG_INFO(AUD_CORE, "audio client is NULL");
			return;
		}
		ac->usb_conn = 0;
		aucfg.cur_card_num = 0;

		if (xr_adsp_vote_unregister(AUDIO_USB_CONN_SESS) < 0)
			AUD_LOG_INFO(AUD_COMM, "register usb disconnect power down fail.");
		aucfg.pu_flag = false;
		aucfg.quirk_info.quirk_flag = 0;
	} else {
		aucfg.cur_card_num = SNDRV_CARDS - i - 1;
		AUD_LOG_INFO(AUD_COMM, "switch card number %d.", aucfg.cur_card_num);

		if (aucfg.usb_ops) {
			/* power down */
			if (aucfg.pu_flag && (!aucfg.usb_ops->port_offload((void *)chip->dev))) {
				xr_adsp_vote_unregister(AUDIO_USB_CONN_SESS);
				aucfg.pu_flag = false;
			}
		} else
			AUD_LOG_ERR(AUD_COMM, "usb ops unregister.");
	}

	AUD_LOG_INFO(AUD_COMM, "completed.");
}

static struct snd_usb_platform_ops usb_plat_ops = {
	.connect_cb = xr_audio_usb_connect,
	.disconnect_cb = xr_audio_usb_disconnect,
};

int xr_audio_usb_drv_init(struct snd_soc_dai *dai)
{
	int i;

	AUD_LOG_INFO(AUD_COMM, "enter");

	for (i = 0; i < SNDRV_CARDS; i++)
		audev[i].dai = dai;

	return 0;
}

static int xr_audio_usb_dev_probe(struct platform_device *pdev)
{
	int ret = EOK;
	int i;

	aucfg.usb_cfg_type = !!xr_audio_usb_config_type();
	AUD_LOG_INFO(AUD_SOC, "usb config type %d.", aucfg.usb_cfg_type);

	/* init usb config */
	aucfg.usb_mode = 0;
	aucfg.cur_card_num = 0;
	aucfg.usb_cb = NULL;
	aucfg.usb_priv = NULL;
	aucfg.usb_ops = NULL;
	aucfg.pu_flag = false;

	ret = snd_usb_register_platform_ops(&usb_plat_ops);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM,
			"register audio usb OP failure. ret = %d", ret);

	for (i = 0; i < SNDRV_CARDS; i++) {
		atomic_set(&audev[i].connected, 0);
		audev[i].pdev = pdev;
		audev[i].dai = NULL;
		audev[i].jack_type = 0;
		audev[i].input = NULL;
		audev[i].suspend_num = 0;
		atomic_set(&audev[i].strm_active[0], 0);
		atomic_set(&audev[i].strm_active[1], 0);
	}

	/* init wait condition */
	init_waitqueue_head(&aucfg.ausb_wait_que);
	atomic_set(&aucfg.ausb_wait, 0);

	/* init quirk info */
	aucfg.quirk_info.quirk_flag = 0;

	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_audio_usb_dev_remove(struct platform_device *pdev)
{
}
#else
static int xr_audio_usb_dev_remove(struct platform_device *pdev)
{
	AUD_LOG_INFO(AUD_SOC, "enter");

	return 0;
}
#endif

static const struct of_device_id xr_audio_usb_dt_match[] = {
	{ .compatible = "xring,xr-audio-usb", },
	{},
};

static struct platform_driver xr_audio_usb_driver = {
	.driver = {
		.name = "xr-audio-usb",
		.owner = THIS_MODULE,
		.of_match_table = xr_audio_usb_dt_match,
		.suppress_bind_attrs = true,
	},
	.probe = xr_audio_usb_dev_probe,
	.remove = xr_audio_usb_dev_remove,
};

int xr_audio_usb_init(void)
{
	return platform_driver_register(&xr_audio_usb_driver);
}

void xr_audio_usb_exit(void)
{
	platform_driver_unregister(&xr_audio_usb_driver);
}

MODULE_DESCRIPTION("Generic XR AUDIO USB driver");
MODULE_LICENSE("Dual BSD/GPL");


