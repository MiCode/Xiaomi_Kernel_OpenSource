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

#include "xr-acore-api.h"
#include "xr-acore-define.h"
#include "xr-audio-usb-config.h"
#include "xr-audio-log.h"

union uac23_clock_source_desc {
	struct uac_clock_source_descriptor v2;
	struct uac3_clock_source_descriptor v3;
};

union uac23_clock_selector_desc {
	struct uac_clock_selector_descriptor v2;
	struct uac3_clock_selector_descriptor v3;
};

union uac23_clock_multiplier_desc {
	struct uac_clock_multiplier_descriptor v2;
	struct uac_clock_multiplier_descriptor v3;
};

/* interface refcounting */
struct snd_usb_iface_ref {
	unsigned char iface;
	bool need_setup;
	int opened;
	int altset;
	struct list_head list;
};

/* clock refcounting */
struct snd_usb_clock_ref {
	unsigned char clock;
	atomic_t locked;
	int opened;
	int rate;
	bool need_setup;
	struct list_head list;
};

#define GET_VAL(p, proto, field) \
	((proto) == UAC_VERSION_3 ? (p)->v3.field : (p)->v2.field)

/*************************** function begin ****************************************/

static void *xr_find_uac_clock_desc(struct usb_host_interface *iface, int id,
	bool (*validator)(void *, int, int),
	u8 type, int proto)
{
	void *cs = NULL;

	while ((cs = snd_usb_find_csint_desc(iface->extra, iface->extralen,
		cs, type))) {
		if (validator(cs, id, proto))
			return cs;
	}

	return NULL;
}

static bool xr_validate_clock_source(void *p, int id, int proto)
{
	union uac23_clock_source_desc *cs = p;

	return GET_VAL(cs, proto, bClockID) == id;
}

static bool xr_validate_clock_selector(void *p, int id, int proto)
{
	union uac23_clock_selector_desc *cs = p;

	return GET_VAL(cs, proto, bClockID) == id;
}

static bool xr_validate_clock_multiplier(void *p, int id, int proto)
{
	union uac23_clock_multiplier_desc *cs = p;

	return GET_VAL(cs, proto, bClockID) == id;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
struct usb_host_interface *snd_usb_find_ctrl_interface(struct snd_usb_audio *chip, int ifnum)
{
	int i;

	for (i = 0; i < chip->num_intf_to_ctrl; ++i)
		if (chip->intf_to_ctrl[i].interface == ifnum)
			return chip->intf_to_ctrl[i].ctrl_intf;

	/* Fallback to first audiocontrol interface */
	return chip->ctrl_intf;
}
#endif


static union uac23_clock_source_desc
	*xr_aud_usb_find_clock_source(struct snd_usb_audio *chip, int id, int proto)
{
	u8 type;
	union uac23_clock_source_desc *source_desc = NULL;

	type = (proto == UAC_VERSION_3 ? (UAC3_CLOCK_SOURCE) : (UAC2_CLOCK_SOURCE));
	source_desc = (union uac23_clock_source_desc *)xr_find_uac_clock_desc(chip->ctrl_intf,
		id, xr_validate_clock_source, type, proto);
	return source_desc;
}

static union uac23_clock_selector_desc
	*xr_aud_usb_find_clock_selector(struct snd_usb_audio *chip, int id, int proto)
{
	u8 type;
	union uac23_clock_selector_desc *selector_desc = NULL;

	type = (proto == UAC_VERSION_3 ? (UAC3_CLOCK_SELECTOR) : (UAC2_CLOCK_SELECTOR));
	selector_desc = (union uac23_clock_selector_desc *)xr_find_uac_clock_desc(chip->ctrl_intf,
		id, xr_validate_clock_selector, type, proto);
	return selector_desc;
}

static union uac23_clock_multiplier_desc
	*xr_aud_usb_find_clock_multiplier(struct snd_usb_audio *chip, int id, int proto)
{
	u8 type;
	union uac23_clock_multiplier_desc *multi_desc = NULL;

	type = (proto == UAC_VERSION_3 ? (UAC3_CLOCK_MULTIPLIER) : (UAC2_CLOCK_MULTIPLIER));
	multi_desc = (union uac23_clock_multiplier_desc *)xr_find_uac_clock_desc(chip->ctrl_intf,
		id, xr_validate_clock_multiplier, type, proto);
	return multi_desc;
}

static int xr_update_clock_ref_rate(struct snd_usb_audio *chip,
				 struct snd_usb_endpoint *ep)
{
	struct snd_usb_clock_ref *clock = ep->clock_ref;
	int rate = ep->cur_rate;

	if (!clock || clock->rate == rate)
		return rate;
	if (clock->rate) {
		if (atomic_read(&clock->locked))
			return clock->rate;
		if (clock->rate != rate) {
			AUD_LOG_INFO(AUD_COMM, "Mismatched sample rate %d vs %d for EP 0x%x",
				clock->rate, rate, ep->ep_num);
			return clock->rate;
		}
	}
	clock->rate = rate;
	clock->need_setup = true;
	return rate;
}

void xr_snd_usb_ctl_msg_quirk(struct usb_device *dev, unsigned int pipe,
	__u8 request, __u8 requesttype, __u16 value,
	__u16 index, void *data, __u16 size)
{
	struct snd_usb_audio *chip = dev_get_drvdata(&dev->dev);

	if (!chip || (requesttype & USB_TYPE_MASK) != USB_TYPE_CLASS)
		return;

	if (chip->quirk_flags & QUIRK_FLAG_CTL_MSG_DELAY)
		msleep(20);
	else if (chip->quirk_flags & QUIRK_FLAG_CTL_MSG_DELAY_1M)
		usleep_range(1000, 2000);
	else if (chip->quirk_flags & QUIRK_FLAG_CTL_MSG_DELAY_5M)
		usleep_range(5000, 6000);
	else
		AUD_LOG_DBG(AUD_COMM, "quirk_flags=%d", chip->quirk_flags);
}

int xr_snd_usb_ctl_msg(struct usb_device *dev, unsigned int pipe, __u8 request,
		__u8 requesttype, __u16 value, __u16 index, void *data,
		__u16 size)
{
	int err;
	void *buf = NULL;
	int timeout;

	if (usb_pipe_type_check(dev, pipe))
		return -EINVAL;

	if (size > 0) {
		buf = kmemdup(data, size, GFP_KERNEL);
		if (!buf)
			return -ENOMEM;
	}

	if (requesttype & USB_DIR_IN)
		timeout = USB_CTRL_GET_TIMEOUT;
	else
		timeout = USB_CTRL_SET_TIMEOUT;

	err = usb_control_msg(dev, pipe, request, requesttype,
		value, index, buf, size, timeout);

	if (size > 0) {
		memcpy(data, buf, size);
		kfree(buf);
	}

	xr_snd_usb_ctl_msg_quirk(dev, pipe, request, requesttype,
		value, index, data, size);

	return err;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static int xr_uac_clock_selector_get_val(struct snd_usb_audio *chip,
	int selector_id, int iface_no)
{
	struct usb_host_interface *ctrl_intf;
	unsigned char buf;
	int ret;

	ctrl_intf = snd_usb_find_ctrl_interface(chip, iface_no);
	ret = xr_snd_usb_ctl_msg(chip->dev, usb_rcvctrlpipe(chip->dev, 0),
		UAC2_CS_CUR, USB_RECIP_INTERFACE | USB_TYPE_CLASS | USB_DIR_IN,
		UAC2_CX_CLOCK_SELECTOR << 8,
		snd_usb_ctrl_intf(ctrl_intf) | (selector_id << 8),
		&buf, sizeof(buf));

	if (ret < 0)
		return ret;

	return buf;
}

static int xr_uac_clock_selector_set_val(struct snd_usb_audio *chip, int selector_id,
					unsigned char pin, int iface_no)
{
	struct usb_host_interface *ctrl_intf;
	int ret;

	ctrl_intf = snd_usb_find_ctrl_interface(chip, iface_no);
	ret = xr_snd_usb_ctl_msg(chip->dev, usb_sndctrlpipe(chip->dev, 0),
		UAC2_CS_CUR, USB_RECIP_INTERFACE | USB_TYPE_CLASS | USB_DIR_OUT,
		UAC2_CX_CLOCK_SELECTOR << 8,
		snd_usb_ctrl_intf(ctrl_intf) | (selector_id << 8),
		&pin, sizeof(pin));
	if (ret < 0)
		return ret;

	if (ret != sizeof(pin)) {
		AUD_LOG_INFO(AUD_COMM,
			"setting selector (id %d) unexpected length %d",
			selector_id, ret);
		return -EINVAL;
	}

	ret = xr_uac_clock_selector_get_val(chip, selector_id, iface_no);
	if (ret < 0)
		return ret;

	if (ret != pin) {
		AUD_LOG_INFO(AUD_COMM,
			"setting selector (id %d) to %x failed (current: %d)",
			selector_id, pin, ret);
		return -EINVAL;
	}

	return ret;
}
#else
static int xr_uac_clock_selector_get_val(struct snd_usb_audio *chip, int selector_id)
{
	unsigned char buf;
	int ret;

	ret = xr_snd_usb_ctl_msg(chip->dev, usb_rcvctrlpipe(chip->dev, 0),
		UAC2_CS_CUR, USB_RECIP_INTERFACE | USB_TYPE_CLASS | USB_DIR_IN,
		UAC2_CX_CLOCK_SELECTOR << 8,
		snd_usb_ctrl_intf(chip) | (selector_id << 8),
		&buf, sizeof(buf));

	if (ret < 0)
		return ret;

	return buf;
}

static int xr_uac_clock_selector_set_val(struct snd_usb_audio *chip, int selector_id,
	unsigned char pin)
{
	int ret;

	ret = xr_snd_usb_ctl_msg(chip->dev, usb_sndctrlpipe(chip->dev, 0),
		UAC2_CS_CUR, USB_RECIP_INTERFACE | USB_TYPE_CLASS | USB_DIR_OUT,
		UAC2_CX_CLOCK_SELECTOR << 8,
		snd_usb_ctrl_intf(chip) | (selector_id << 8),
		&pin, sizeof(pin));
	if (ret < 0)
		return ret;

	if (ret != sizeof(pin)) {
		AUD_LOG_INFO(AUD_COMM,
			"setting selector (id %d) unexpected length %d",
			selector_id, ret);
		return -EINVAL;
	}

	ret = xr_uac_clock_selector_get_val(chip, selector_id);
	if (ret < 0)
		return ret;

	if (ret != pin) {
		AUD_LOG_INFO(AUD_COMM,
			"setting selector (id %d) to %x failed (current: %d)",
			selector_id, pin, ret);
		return -EINVAL;
	}

	return ret;
}
#endif

static bool xr_uac_clock_source_is_valid_quirk(struct snd_usb_audio *chip,
	const struct audioformat *fmt,
	int source_id)
{
	bool ret = false;
	int count;
	unsigned char data;
	struct usb_device *dev = chip->dev;
	union uac23_clock_source_desc *cs_desc;

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
	struct usb_host_interface *ctrl_intf;

	ctrl_intf = snd_usb_find_ctrl_interface(chip, fmt->iface);
#endif

	AUD_LOG_INFO(AUD_COMM, "find clock source");
	cs_desc = xr_aud_usb_find_clock_source(chip, source_id, fmt->protocol);
	if (!cs_desc)
		return false;

	if (fmt->protocol == UAC_VERSION_2) {
		/*
		 * Assume the clock is valid if clock source supports only one
		 * single sample rate, the terminal is connected directly to it
		 * (there is no clock selector) and clock type is internal.
		 * This is to deal with some Denon DJ controllers that always
		 * reports that clock is invalid.
		 */
		if (fmt->nr_rates == 1 &&
			(fmt->clock & 0xff) == cs_desc->v2.bClockID &&
			(cs_desc->v2.bmAttributes & 0x3) !=
				UAC_CLOCK_SOURCE_TYPE_EXT)
			return true;
	}

	/*
	 * MOTU MicroBook IIc
	 * Sample rate changes takes more than 2 seconds for this device. Clock
	 * validity request returns false during that period.
	 */
	if (chip->usb_id == USB_ID(0x07fd, 0x0004)) {
		count = 0;

		while ((!ret) && (count < 50)) {
			int err;

			msleep(100);

			AUD_LOG_INFO(AUD_COMM, "check usb id. count=%d", count);
#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
			err = xr_snd_usb_ctl_msg(dev, usb_rcvctrlpipe(dev, 0), UAC2_CS_CUR,
				USB_TYPE_CLASS | USB_RECIP_INTERFACE | USB_DIR_IN,
				UAC2_CS_CONTROL_CLOCK_VALID << 8,
				snd_usb_ctrl_intf(ctrl_intf) | (source_id << 8),
				&data, sizeof(data));
#else
			err = xr_snd_usb_ctl_msg(dev, usb_rcvctrlpipe(dev, 0), UAC2_CS_CUR,
				USB_TYPE_CLASS | USB_RECIP_INTERFACE | USB_DIR_IN,
				UAC2_CS_CONTROL_CLOCK_VALID << 8,
				snd_usb_ctrl_intf(chip) | (source_id << 8),
				&data, sizeof(data));
#endif

			if (err < 0) {
				AUD_LOG_ERR(AUD_COMM,
					"cannot get clock validity for id %d",
					source_id);
				return false;
			}

			ret = !!data;
			count++;
		}
	}

	return ret;
}

static bool xr_uac_clock_source_is_valid(struct snd_usb_audio *chip,
	const struct audioformat *fmt,
	int source_id)
{
	int err;
	unsigned char data;
	struct usb_device *dev = chip->dev;
	u32 bmControls;
	union uac23_clock_source_desc *cs_desc;
#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
	struct usb_host_interface *ctrl_intf;

	ctrl_intf = snd_usb_find_ctrl_interface(chip, fmt->iface);
#endif

	cs_desc = xr_aud_usb_find_clock_source(chip, source_id, fmt->protocol);
	if (!cs_desc)
		return false;

	if (fmt->protocol == UAC_VERSION_3)
		bmControls = le32_to_cpu(cs_desc->v3.bmControls);
	else
		bmControls = cs_desc->v2.bmControls;

	/* If a clock source can't tell us whether it's valid, we assume it is */
	if (!uac_v2v3_control_is_readable(bmControls,
			UAC2_CS_CONTROL_CLOCK_VALID)) {
		AUD_LOG_INFO(AUD_COMM, "check readable");
		return true;
	}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
	err = xr_snd_usb_ctl_msg(dev, usb_rcvctrlpipe(dev, 0), UAC2_CS_CUR,
		USB_TYPE_CLASS | USB_RECIP_INTERFACE | USB_DIR_IN,
		UAC2_CS_CONTROL_CLOCK_VALID << 8,
		snd_usb_ctrl_intf(ctrl_intf) | (source_id << 8),
		&data, sizeof(data));
#else
	err = xr_snd_usb_ctl_msg(dev, usb_rcvctrlpipe(dev, 0), UAC2_CS_CUR,
		USB_TYPE_CLASS | USB_RECIP_INTERFACE | USB_DIR_IN,
		UAC2_CS_CONTROL_CLOCK_VALID << 8,
		snd_usb_ctrl_intf(chip) | (source_id << 8),
		&data, sizeof(data));
#endif

	if (err < 0) {
		AUD_LOG_INFO(AUD_COMM,
			"cannot get clock validity for id %d",
			source_id);
		return false;
	}

	if (data)
		return true;
	else
		return xr_uac_clock_source_is_valid_quirk(chip, fmt, source_id);
}

static int xr_uac_clock_find_source(struct snd_usb_audio *chip,
	const struct audioformat *fmt, int entity_id,
	unsigned long *visited, bool validate)
{
	union uac23_clock_source_desc *source;
	union uac23_clock_selector_desc *selector;
	union uac23_clock_multiplier_desc *multiplier;
	int ret, i, cur, err, pins, clock_id;
	const u8 *sources;
	int proto = fmt->protocol;

	entity_id &= 0xff;

	if (test_and_set_bit(entity_id, visited)) {
		AUD_LOG_INFO(AUD_COMM,
			"recursive clock topology detected, id %d.",
			entity_id);
		return -EINVAL;
	}

	/* first, see if the ID we're looking at is a clock source already */
	source = xr_aud_usb_find_clock_source(chip, entity_id, proto);
	if (source) {
		entity_id = GET_VAL(source, proto, bClockID);
		if (validate && !xr_uac_clock_source_is_valid(chip, fmt,
								entity_id)) {
			AUD_LOG_INFO(AUD_COMM,
				"clock source %d is not valid, cannot use",
				entity_id);
			return -ENXIO;
		}
		AUD_LOG_DBG(AUD_COMM, "entity id 0x%x", entity_id);
		return entity_id;
	}

	AUD_LOG_DBG(AUD_COMM, "find clock selector");

	selector = xr_aud_usb_find_clock_selector(chip, entity_id, proto);
	if (selector) {
		pins = GET_VAL(selector, proto, bNrInPins);
		clock_id = GET_VAL(selector, proto, bClockID);
		sources = GET_VAL(selector, proto, baCSourceID);
		cur = 0;

		if (pins == 1) {
			ret = 1;
			goto find_source;
		}

		AUD_LOG_DBG(AUD_COMM, "get clock selector");
		/* the entity ID we are looking at is a selector.
		 * find out what it currently selects.
		 */
#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
		ret = xr_uac_clock_selector_get_val(chip, clock_id, fmt->iface);
#else
		ret = xr_uac_clock_selector_get_val(chip, clock_id);
#endif
		if (ret < 0) {
			if (!chip->autoclock)
				return ret;
			goto find_others;
		}

		/* Selector values are one-based */

		if (ret > pins || ret < 1) {
			AUD_LOG_DBG(AUD_COMM,
				"selector reported illegal value, id %d, ret %d",
				clock_id, ret);

			if (!chip->autoclock)
				return -EINVAL;
			goto find_others;
		}

find_source:
		AUD_LOG_DBG(AUD_COMM, "find source");
		cur = ret;
		ret = xr_uac_clock_find_source(chip, fmt,
			sources[ret - 1], visited, validate);
		if (ret > 0) {
			/* Skip setting clock selector again for some devices */
			if (chip->quirk_flags & QUIRK_FLAG_SKIP_CLOCK_SELECTOR)
				return ret;

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
			err = xr_uac_clock_selector_set_val(chip, entity_id, cur, fmt->iface);
#else
			err = xr_uac_clock_selector_set_val(chip, entity_id, cur);
#endif

			if (err < 0) {
				if (pins == 1) {
					AUD_LOG_DBG(AUD_COMM,
						"selector returned an error. id %d, ret %d",
						clock_id, err);
					return ret;
				}
				return err;
			}
		}

		if (!validate || ret > 0 || !chip->autoclock)
			return ret;

find_others:
		AUD_LOG_DBG(AUD_COMM, "find other source");
		/* The current clock source is invalid, try others. */
		for (i = 1; i <= pins; i++) {
			if (i == cur)
				continue;

			ret = xr_uac_clock_find_source(chip, fmt,
				sources[i - 1],
				visited, true);
			if (ret < 0)
				continue;

			AUD_LOG_DBG(AUD_COMM, "set clock selector(%d)", i);
#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
			err = xr_uac_clock_selector_set_val(chip, entity_id, i, fmt->iface);
#else
			err = xr_uac_clock_selector_set_val(chip, entity_id, i);
#endif

			if (err < 0)
				continue;

			AUD_LOG_DBG(AUD_COMM,
				"found and selected valid clock source %d",
				ret);
			return ret;
		}

		return -ENXIO;
	}

	/* FIXME: multipliers only act as pass-thru element for now */
	multiplier = xr_aud_usb_find_clock_multiplier(chip, entity_id, proto);
	if (multiplier)
		return xr_uac_clock_find_source(chip, fmt,
			GET_VAL(multiplier, proto, bCSourceID),
			visited, validate);

	AUD_LOG_DBG(AUD_COMM, "end");
	return -EINVAL;
}

static int xr_convert_bytes_value(struct usb_mixer_elem_info *cval, int val)
{
	int ret = 0;

	switch (cval->val_type) {
	case USB_MIXER_BOOLEAN:
		ret = !!val;
		break;
	case USB_MIXER_INV_BOOLEAN:
		ret = !val;
		break;
	case USB_MIXER_S8:
	case USB_MIXER_U8:
		ret = val & 0xff;
		break;
	case USB_MIXER_S16:
	case USB_MIXER_U16:
		ret = val & 0xffff;
		break;
	default:
		ret = 0;
		break;
	}
	return ret;
}

static int xr_uac2_ctl_value_size(int val_type)
{
	int ret = 0;

	switch (val_type) {
	case USB_MIXER_S32:
	case USB_MIXER_U32:
		ret = 4;
		break;
	case USB_MIXER_S16:
	case USB_MIXER_U16:
		ret = 2;
		break;
	default:
		ret = 1;
		break;
	}
	return ret;
}

static int xr_get_abs_value(struct usb_mixer_elem_info *cval, int val)
{
	if (val < 0)
		return cval->min;
	if (!cval->res)
		cval->res = 1;
	val *= cval->res;
	val += cval->min;
	if (val > cval->max)
		return cval->max;
	return val;
}

static inline unsigned int xr_get_usb_full_speed_rate(unsigned int rate)
{
	return ((rate << 13) + 62) / 125;
}

static inline unsigned int xr_get_usb_high_speed_rate(unsigned int rate)
{
	return ((rate << 10) + 62) / 125;
}

static struct snd_usb_iface_ref *
xr_iface_ref_find(struct snd_usb_audio *chip, int iface)
{
	struct snd_usb_iface_ref *ip;

	list_for_each_entry(ip, &chip->iface_ref_list, list)
		if (ip->iface == iface)
			return ip;

	ip = kzalloc(sizeof(*ip), GFP_KERNEL);
	if (!ip)
		return NULL;
	ip->iface = iface;
	list_add_tail(&ip->list, &chip->iface_ref_list);
	return ip;
}

static struct snd_usb_clock_ref *
xr_clock_ref_find(struct snd_usb_audio *chip, int clock)
{
	struct snd_usb_clock_ref *ref;

	list_for_each_entry(ref, &chip->clock_ref_list, list)
		if (ref->clock == clock)
			return ref;

	ref = kzalloc(sizeof(*ref), GFP_KERNEL);
	if (!ref)
		return NULL;
	ref->clock = clock;
	atomic_set(&ref->locked, 0);
	list_add_tail(&ref->list, &chip->clock_ref_list);
	return ref;
}

struct usb_host_interface *
xr_usb_get_host_interface(struct snd_usb_audio *chip, int ifnum, int altsetting)
{
	struct usb_interface *iface;

	iface = usb_ifnum_to_if(chip->dev, ifnum);
	if (!iface)
		return NULL;
	return usb_altnum_to_altsetting(iface, altsetting);
}

static int xr_usb_mixer_set_ctl_value(struct usb_mixer_elem_info *cval,
	int request, int validx, struct usb_ctrl_param *ctrl_param, int value_set)
{
	struct snd_usb_audio *chip = cval->head.mixer->chip;
	unsigned char buf[4];
	int idx = 0, val_len;

	validx += cval->idx_off;

	AUD_LOG_INFO(AUD_COMM, "validx=%d off=%d",
		validx, cval->idx_off);

	if (cval->head.mixer->protocol == UAC_VERSION_1) {
		val_len = cval->val_type >= USB_MIXER_S16 ? 2 : 1;
	} else { /* UAC_VERSION_2/3 */
		val_len = xr_uac2_ctl_value_size(cval->val_type);

		if (request != UAC_SET_CUR) {
			AUD_LOG_INFO(AUD_COMM, "RANGE setting not yet supported");
			return -EINVAL;
		}

		request = UAC2_CS_CUR;
	}

	value_set = xr_convert_bytes_value(cval, value_set);
	buf[0] = value_set & 0xff;
	buf[1] = (value_set >> 8) & 0xff;
	buf[2] = (value_set >> 16) & 0xff;
	buf[3] = (value_set >> 24) & 0xff;

	AUD_LOG_INFO(AUD_COMM, "type=%d value_set=%x", cval->val_type, value_set);
	idx = get_iface_desc(cval->head.mixer->hostif)->bInterfaceNumber
		| (cval->head.id << 8);
	AUD_LOG_INFO(AUD_COMM, "set ctl value:req=%#x wValue=%#x, wIndex=%#x, type=%d",
		request, validx, idx, cval->val_type);
	AUD_LOG_INFO(AUD_COMM, "set ctl value:pipe=%x data = %#x/%#x",
		usb_sndctrlpipe(chip->dev, 0), buf[0], buf[1]);

	/* update xr_snd_usb_ctl_msg parameter info */
	ctrl_param->pipe = usb_sndctrlpipe(chip->dev, 0);
	ctrl_param->request = request;
	ctrl_param->request_type = USB_RECIP_INTERFACE | USB_TYPE_CLASS | USB_DIR_OUT;
	ctrl_param->value = validx;
	ctrl_param->index = idx;
	ctrl_param->buf = value_set;
	ctrl_param->size = val_len;

	return 0;
}

static int xr_usb_set_mix_value(struct usb_mixer_elem_info *cval, int channel,
	int index, struct usb_ctrl_param *ctrl_param, int value)
{
	int err;
	unsigned int read_only = (channel == 0) ?
		cval->master_readonly :
		cval->ch_readonly & (1 << (channel - 1));

	if (read_only) {
		AUD_LOG_INFO(AUD_COMM,
			"channel %d of control %d is read_only",
			channel, cval->control);
		return 0;
	}

	AUD_LOG_INFO(AUD_COMM,
		"channel %d of control %d value %d",
		channel, cval->control, value);

	err = xr_usb_mixer_set_ctl_value(cval, UAC_SET_CUR,
		(cval->control << 8) | channel, ctrl_param, value);
	if (err < 0)
		return err;
	cval->cached |= 1 << channel;
	cval->cache_val[index] = value;
	return 0;
}

static int xr_usb_power_domain_set(struct snd_usb_audio *chip,
	struct snd_usb_power_domain *pd, unsigned char state,
	const struct audioformat *fmt)
{
	unsigned char current_state;
	int err, idx;
	int ret = 0;

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
	struct usb_host_interface *usb_ctrl_intf;

	usb_ctrl_intf = snd_usb_find_ctrl_interface(chip, fmt->iface);
	idx = snd_usb_ctrl_intf(usb_ctrl_intf) | (pd->pd_id << 8);
#else
	idx = snd_usb_ctrl_intf(chip) | (pd->pd_id << 8);
#endif

	err = xr_snd_usb_ctl_msg(chip->dev, usb_rcvctrlpipe(chip->dev, 0),
		UAC2_CS_CUR, USB_RECIP_INTERFACE | USB_TYPE_CLASS | USB_DIR_IN,
		UAC3_AC_POWER_DOMAIN_CONTROL << 8, idx,
		&current_state, sizeof(current_state));
	if (err < 0) {
		AUD_LOG_INFO(AUD_COMM, "Can't get UAC3 power state for id %d",
			pd->pd_id);
		return err;
	}

	if (current_state == state) {
		AUD_LOG_INFO(AUD_COMM, "UAC3 power domain id %d already in state %d",
			pd->pd_id, state);
		return 0;
	}

	err = xr_snd_usb_ctl_msg(chip->dev, usb_sndctrlpipe(chip->dev, 0),
		UAC2_CS_CUR, USB_RECIP_INTERFACE | USB_TYPE_CLASS | USB_DIR_OUT,
		UAC3_AC_POWER_DOMAIN_CONTROL << 8, idx, &state, sizeof(state));
	if (err < 0) {
		AUD_LOG_INFO(AUD_COMM, "Can't set UAC3 power state to %d for id %d",
			state, pd->pd_id);
		return err;
	}

	if (state == UAC3_PD_STATE_D0) {
		switch (current_state) {
		case UAC3_PD_STATE_D2:
			udelay(pd->pd_d2d0_rec * 50);
			break;
		case UAC3_PD_STATE_D1:
			udelay(pd->pd_d1d0_rec * 50);
			break;
		default:
			ret = -EINVAL;
			break;
		}
	}

	AUD_LOG_INFO(AUD_COMM, "UAC3 power domain id %d change to state %d",
		pd->pd_id, state);

	return ret;
}

static int xr_usb_pcm_fmt_get(uint32_t bit_width, struct snd_usb_substream *subs)
{
	struct audioformat *fp = NULL;
	snd_pcm_format_t fmt;
	int ret = 0;

	list_for_each_entry(fp, &subs->fmt_list, list) {
		if (fp->fmt_bits == bit_width) {
			pcm_for_each_format(fmt)
				if (fp->formats & pcm_format_to_bits(fmt)) {
					AUD_LOG_INFO(AUD_COMM, "fmt(%d) format(%llx)",
						fmt, fp->formats);
					return (int)fmt;
				}
		}
	}

	switch (bit_width) {
	case PCM_FMTBIT_8:
		ret = SNDRV_PCM_FORMAT_S8;
		break;
	case PCM_FMTBIT_24:
		ret = SNDRV_PCM_FORMAT_S24_3LE;
		break;
	case PCM_FMTBIT_32:
		ret = SNDRV_PCM_FORMAT_S32_LE;
		break;
	case PCM_FMTBIT_16:
	default:
		ret = SNDRV_PCM_FORMAT_S16_LE;
		break;
	}
	return ret;
}


static struct snd_usb_substream *xr_find_matching_substream(
	struct snd_usb_audio *chip, int stream, int ep_num, int fmt_type)
{
	struct snd_usb_stream *as;
	struct snd_usb_substream *subs;

	list_for_each_entry(as, &chip->pcm_list, list) {
		subs = &as->substream[stream];
		if (as->fmt_type == fmt_type && subs->ep_num == ep_num)
			return subs;
	}

	return NULL;
}

static int xr_match_endpoint_audioformats(struct snd_usb_substream *subs,
	const struct audioformat *fp, int rate, int channels,
	snd_pcm_format_t pcm_format)
{
	int i, score;

	if (fp->channels < 1)
		return 0;

	if (!(fp->formats & pcm_format_to_bits(pcm_format)))
		return 0;

	if (fp->rates & SNDRV_PCM_RATE_CONTINUOUS) {
		if (rate < fp->rate_min || rate > fp->rate_max)
			return 0;
	} else {
		for (i = 0; i < fp->nr_rates; i++) {
			if (fp->rate_table[i] == rate)
				break;
		}
		if (i >= fp->nr_rates)
			return 0;
	}

	score = 1;
	if (fp->channels == channels)
		score++;

	return score;
}

static const struct audioformat *
xr_usb_find_implicit_fb_sync_format(struct snd_usb_audio *chip,
	const struct audioformat *target, const struct snd_pcm_hw_params *params,
	int stream, bool *fixed_rate)
{
	struct snd_usb_substream *subs;
	const struct audioformat *fp, *sync_fmt = NULL;
	int score, high_score;

	/* Use the original audioformat as fallback for the shared altset */
	if (target->iface == target->sync_iface &&
		target->altsetting == target->sync_altsetting)
		sync_fmt = target;

	subs = xr_find_matching_substream(chip, stream, target->sync_ep,
		target->fmt_type);
	if (!subs)
		goto end;

	high_score = 0;
	list_for_each_entry(fp, &subs->fmt_list, list) {
		score = xr_match_endpoint_audioformats(subs, fp,
			params_rate(params),
			params_channels(params),
			params_format(params));
		if (score > high_score) {
			sync_fmt = fp;
			high_score = score;
		}
	}

end:
	if (fixed_rate)
		*fixed_rate = xr_audio_usb_pcm_has_fixed_rate(subs);
	return sync_fmt;
}

static int xr_usb_pcm_change_state(struct snd_usb_substream *subs, int state)
{
	int ret;

	if (!subs->str_pd)
		return 0;

	ret = xr_usb_power_domain_set(subs->stream->chip, subs->str_pd, state, subs->cur_audiofmt);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM,
			"Cannot change Power Domain ID: %d to state: %d. Err: %d",
			subs->str_pd->pd_id, state, ret);
		return ret;
	}

	return 0;
}

static struct snd_usb_endpoint *
xr_usb_get_endpoint(struct snd_usb_audio *chip, int ep_num)
{
	struct snd_usb_endpoint *ep;

	list_for_each_entry(ep, &chip->ep_list, list) {
		if (ep->ep_num == ep_num)
			return ep;
	}

	return NULL;
}

static bool xr_endpoint_compatible(struct snd_usb_endpoint *ep,
	const struct audioformat *fp,
	const struct snd_pcm_hw_params *params)
{
	if (!ep->opened)
		return false;
	if (ep->cur_audiofmt != fp)
		return false;
	if (ep->cur_rate != params_rate(params) ||
		ep->cur_format != params_format(params) ||
		ep->cur_period_frames != params_period_size(params) ||
		ep->cur_buffer_periods != params_periods(params))
		return false;
	return true;
}

int xr_usb_endpoint_set_params(struct snd_usb_audio *chip,
	struct snd_usb_endpoint *ep)
{
	const struct audioformat *fmt = ep->cur_audiofmt;
	int err = 0;

	mutex_lock(&chip->mutex);
	if (!ep->need_setup)
		goto unlock;

	ep->datainterval = fmt->datainterval;
	ep->maxpacksize = fmt->maxpacksize;
	ep->fill_max = !!(fmt->attributes & UAC_EP_CS_ATTR_FILL_MAX);

	if (snd_usb_get_speed(chip->dev) == USB_SPEED_FULL) {
		ep->freqn = xr_get_usb_full_speed_rate(ep->cur_rate);
		ep->pps = 1000 >> ep->datainterval;
	} else {
		ep->freqn = xr_get_usb_high_speed_rate(ep->cur_rate);
		ep->pps = 8000 >> ep->datainterval;
	}

	ep->sample_rem = ep->cur_rate % ep->pps;
	ep->packsize[0] = ep->cur_rate / ep->pps;
	ep->packsize[1] = (ep->cur_rate + (ep->pps - 1)) / ep->pps;

	/* calculate the frequency in 16.16 format */
	ep->freqm = ep->freqn;
	ep->freqshift = INT_MIN;

	ep->phase = 0;

	//switch (ep->type) {
	//case  SND_USB_ENDPOINT_TYPE_DATA:
	//	err = data_ep_set_params(ep);
	//	break;
	//case  SND_USB_ENDPOINT_TYPE_SYNC:
	//	err = sync_ep_set_params(ep);
	//	break;
	//default:
	//	err = -EINVAL;
	//}

	AUD_LOG_INFO(AUD_COMM, "Set up %d URBS", ep->nurbs);

	//if (err < 0)
	//	goto unlock;

	/* some unit conversions in runtime */
	ep->maxframesize = ep->maxpacksize / ep->cur_frame_bytes;
	ep->curframesize = ep->curpacksize / ep->cur_frame_bytes;

	err = xr_update_clock_ref_rate(chip, ep);
	if (err >= 0) {
		ep->need_setup = false;
		err = 0;
	}

 unlock:
	mutex_unlock(&chip->mutex);
	return err;
}

static void xr_endpoint_set_syncinterval(struct snd_usb_audio *chip,
	struct snd_usb_endpoint *ep)
{
	struct usb_host_interface *alts;
	struct usb_endpoint_descriptor *desc;

	alts = xr_usb_get_host_interface(chip, ep->iface, ep->altsetting);
	if (!alts)
		return;

	desc = get_endpoint(alts, ep->ep_idx);
	if (desc->bLength >= USB_DT_ENDPOINT_AUDIO_SIZE &&
	    desc->bRefresh >= 1 && desc->bRefresh <= 9)
		ep->syncinterval = desc->bRefresh;
	else if (snd_usb_get_speed(chip->dev) == USB_SPEED_FULL)
		ep->syncinterval = 1;
	else if (desc->bInterval >= 1 && desc->bInterval <= 16)
		ep->syncinterval = desc->bInterval - 1;
	else
		ep->syncinterval = 3;

	ep->syncmaxsize = le16_to_cpu(desc->wMaxPacketSize);
}

int xr_endpoint_set_interface(struct snd_usb_audio *chip,
	struct snd_usb_endpoint *ep, bool set)
{
	int altset = set ? ep->altsetting : 0;
	int err;

	if (ep->iface_ref->altset == altset)
		return 0;

	AUD_LOG_INFO(AUD_COMM, "Setting usb interface %d:%d for EP 0x%x",
		ep->iface, altset, ep->ep_num);
	err = usb_set_interface(chip->dev, ep->iface, altset);
	if (err < 0) {
		AUD_LOG_ERR(AUD_COMM, "%d:%d: usb_set_interface failed (%d)",
			ep->iface, altset, err);
		return err;
	}

	if (chip->quirk_flags & QUIRK_FLAG_IFACE_DELAY)
		msleep(50);
	ep->iface_ref->altset = altset;
	return 0;
}

struct snd_usb_endpoint *
xr_usb_endpoint_open(struct snd_usb_audio *chip, const struct audioformat *fp,
	const struct snd_pcm_hw_params *params, bool is_sync_ep, bool fixed_rate)
{
	struct snd_usb_endpoint *ep;
	int ep_num = is_sync_ep ? fp->sync_ep : fp->endpoint;

	mutex_lock(&chip->mutex);
	ep = xr_usb_get_endpoint(chip, ep_num);
	if (!ep) {
		AUD_LOG_ERR(AUD_COMM, "Cannot find EP 0x%x to open", ep_num);
		goto unlock;
	}

	if (!ep->opened) {
		if (is_sync_ep) {
			ep->iface = fp->sync_iface;
			ep->altsetting = fp->sync_altsetting;
			ep->ep_idx = fp->sync_ep_idx;
		} else {
			ep->iface = fp->iface;
			ep->altsetting = fp->altsetting;
			ep->ep_idx = fp->ep_idx;
		}
		AUD_LOG_INFO(AUD_COMM, "Open EP 0x%x, iface=%d:%d, idx=%d",
			ep_num, ep->iface, ep->altsetting, ep->ep_idx);

		ep->iface_ref = xr_iface_ref_find(chip, ep->iface);
		if (!ep->iface_ref) {
			ep = NULL;
			goto unlock;
		}

		if (fp->protocol != UAC_VERSION_1) {
			ep->clock_ref = xr_clock_ref_find(chip, fp->clock);
			if (!ep->clock_ref) {
				ep = NULL;
				goto unlock;
			}
			ep->clock_ref->opened++;
		}

		ep->cur_audiofmt = fp;
		ep->cur_channels = fp->channels;
		ep->cur_rate = params_rate(params);
		ep->cur_format = params_format(params);
		ep->cur_frame_bytes = snd_pcm_format_physical_width(ep->cur_format) *
			ep->cur_channels / 8;
		ep->cur_period_frames = params_period_size(params);
		ep->cur_period_bytes = ep->cur_period_frames * ep->cur_frame_bytes;
		ep->cur_buffer_periods = params_periods(params);

		if (ep->type == SND_USB_ENDPOINT_TYPE_SYNC)
			xr_endpoint_set_syncinterval(chip, ep);

		ep->implicit_fb_sync = fp->implicit_fb;
		ep->need_setup = true;
		ep->need_prepare = true;
		ep->fixed_rate = fixed_rate;

		AUD_LOG_INFO(AUD_COMM,
			"  ch=%d, rate=%d, format=%s, p_bytes=%d, periods=%d, impl_fb=%d",
			ep->cur_channels, ep->cur_rate,
			snd_pcm_format_name(ep->cur_format),
			ep->cur_period_bytes, ep->cur_buffer_periods,
			ep->implicit_fb_sync);

	} else {
		if (WARN_ON(!ep->iface_ref)) {
			ep = NULL;
			goto unlock;
		}

		if (!xr_endpoint_compatible(ep, fp, params)) {
			AUD_LOG_INFO(AUD_COMM, "Incompatible EP setup for 0x%x",
				ep_num);
			ep = NULL;
			goto unlock;
		}

		AUD_LOG_INFO(AUD_COMM, "Reopened EP 0x%x (count %d)",
			ep_num, ep->opened);
	}

	if (!ep->iface_ref->opened++)
		ep->iface_ref->need_setup = true;

	ep->opened++;

unlock:
	mutex_unlock(&chip->mutex);
	return ep;
}

static void xr_usb_endpoint_close(struct snd_usb_audio *chip,
	struct snd_usb_endpoint *ep)
{
	mutex_lock(&chip->mutex);
	AUD_LOG_INFO(AUD_COMM, "Closing EP 0x%x (count %d)",
		ep->ep_num, ep->opened);

	if (!--ep->iface_ref->opened &&
		!(chip->quirk_flags & QUIRK_FLAG_IFACE_SKIP_CLOSE))
		xr_endpoint_set_interface(chip, ep, false);

	if (!--ep->opened) {
		if (ep->clock_ref) {
			if (!--ep->clock_ref->opened)
				ep->clock_ref->rate = 0;
		}
		ep->iface = 0;
		ep->altsetting = 0;
		ep->cur_audiofmt = NULL;
		ep->cur_rate = 0;
		ep->iface_ref = NULL;
		ep->clock_ref = NULL;
		AUD_LOG_INFO(AUD_COMM, "EP 0x%x closed", ep->ep_num);
	}
	mutex_unlock(&chip->mutex);
}

static void xr_close_endpoints(struct snd_usb_audio *chip,
	struct snd_usb_substream *subs)
{
	if (subs->data_endpoint) {
		subs->data_endpoint->sync_source = NULL;
		xr_usb_endpoint_close(chip, subs->data_endpoint);
		subs->data_endpoint = NULL;
	}

	if (subs->sync_endpoint) {
		xr_usb_endpoint_close(chip, subs->sync_endpoint);
		subs->sync_endpoint = NULL;
	}
}


/*************************************************************************************/

struct snd_usb_substream *xr_audio_usb_format_find(
	struct snd_usb_audio *chip, int dir,
	struct dai_format dai_fmt,
	struct snd_pcm_hw_params *params)
{
	struct snd_usb_stream *as = NULL;
	struct snd_usb_substream *subs = NULL;
	const struct audioformat *found = NULL;

	struct snd_interval *rate = NULL;
	struct snd_interval *channels = NULL;
	unsigned int bits_fmt;

	if (dir >= STREAM_DIR_MAX) {
		AUD_LOG_INFO(AUD_COMM, "stream dir(%d) unexpected", dir);
		return NULL;
	}

	if (chip == NULL) {
		AUD_LOG_INFO(AUD_COMM, "chip is NULL.");
		return NULL;
	}

	if (params == NULL) {
		AUD_LOG_INFO(AUD_COMM, "params is NULL.");
		return NULL;
	}

	rate = hw_param_interval(params, SNDRV_PCM_HW_PARAM_RATE);
	channels = hw_param_interval(params, SNDRV_PCM_HW_PARAM_CHANNELS);
	rate->min = rate->max = dai_fmt.samples;
	channels->min = channels->max = dai_fmt.channels;

	list_for_each_entry(as, &chip->pcm_list, list) {
		if (!as) {
			AUD_LOG_INFO(AUD_COMM, "as(%d) null", dir);
			return NULL;
		}
		subs = &as->substream[dir];

		bits_fmt = (unsigned int)xr_usb_pcm_fmt_get(dai_fmt.bit_width, subs);
		params_set_format(params, bits_fmt);

		AUD_LOG_INFO(AUD_COMM, "fmt list:%d fmt:%d rate:%d channels:%d",
			as->fmt_type, params_format(params),
			params_rate(params), params_channels(params));

		if ((subs->pcm_substream != NULL) && (subs->pcm_substream->pcm != NULL))
			AUD_LOG_INFO(AUD_COMM, "pcm stream name(%s) index(%d).",
				(char *)&subs->pcm_substream->pcm->name, as->pcm_index);
		found = snd_usb_find_format(&subs->fmt_list, params_format(params),
			params_rate(params), params_channels(params), true, subs);
		if (found != NULL) {
			AUD_LOG_INFO(AUD_COMM, "audio format match. iface=%d altsetting=%d",
				(int)found->iface, (int)found->altsetting);
			subs->cur_audiofmt = found;
			return subs;
		}
	}

	AUD_LOG_INFO(AUD_COMM, "audio format unmatch");

	return NULL;
}

int xr_audio_usb_clock_find_source(struct snd_usb_audio *chip,
	const struct audioformat *fmt, bool validate)
{
	DECLARE_BITMAP(visited, 256);

	memset(visited, 0, sizeof(visited));

	if ((fmt->protocol == UAC_VERSION_2) || (fmt->protocol == UAC_VERSION_3))
		return xr_uac_clock_find_source(chip, fmt, fmt->clock, visited, validate);
	else
		return -EINVAL;
}

bool xr_audio_usb_pcm_has_fixed_rate(struct snd_usb_substream *subs)
{
	const struct audioformat *fp;
	struct snd_usb_audio *chip;
	int rate = -1;

	if (!subs || !subs->stream)
		return false;
	chip = subs->stream->chip;
	if (!chip)
		return false;

	if (!(chip->quirk_flags & QUIRK_FLAG_FIXED_RATE))
		return false;

	list_for_each_entry(fp, &subs->fmt_list, list) {
		if (fp->rates & SNDRV_PCM_RATE_CONTINUOUS)
			return false;

		if (fp->nr_rates < 1)
			continue;

		if (fp->nr_rates > 1)
			return false;

		if (rate < 0) {
			rate = fp->rate_table[0];
			continue;
		}

		if (rate != fp->rate_table[0])
			return false;
	}

	return true;
}

int xr_audio_usb_ctrl_put(struct snd_usb_audio *chip,
	struct usb_mixer_elem_info *cval,
	struct usb_ctrl_param *ctrl_param,
	int val)
{
	int c;
	int cnt = 0;
	int abs_val;

	if (cval->cmask) {
		for (c = 0; c < MAX_CHANNELS; c++) {
			if (!(cval->cmask & (1 << c)))
				continue;

			abs_val = xr_get_abs_value(cval, val);
			xr_usb_set_mix_value(cval, c + 1, cnt, ctrl_param, abs_val);
			cnt++;
			ctrl_param++;

			AUD_LOG_INFO(AUD_COMM, "mask=0x%x cnt=%d val=%d",
				cval->cmask, cnt, abs_val);
		}
	} else {
		/* master channel */
		abs_val = xr_get_abs_value(cval, val);
		xr_usb_set_mix_value(cval, 0, 0, ctrl_param, abs_val);
		cnt++;

		AUD_LOG_INFO(AUD_COMM, "mask=0x%x val=%d", cval->cmask, abs_val);
	}

	return cnt;
}

struct snd_usb_substream *xr_audio_usb_open(
	struct snd_usb_audio *chip, int dir,
	struct dai_format dai_fmt,
	struct snd_pcm_hw_params *params)
{
	struct snd_usb_substream *subs = NULL;
	int ret = 0;

	if (IS_ERR_OR_NULL(chip)) {
		AUD_LOG_ERR(AUD_COMM, "chip ptr invalid.");
		goto out;
	}

	ret = snd_usb_lock_shutdown(chip);
	if (ret < 0)
		goto out;

	subs = xr_audio_usb_format_find(chip, dir, dai_fmt, params);
	if (IS_ERR_OR_NULL(subs)) {
		AUD_LOG_INFO(AUD_COMM, "subs unmatch");
		subs = NULL;
		goto unlock;
	}

	ret = snd_usb_autoresume(subs->stream->chip);
	if (ret < 0) {
		AUD_LOG_INFO(AUD_COMM, "auto resume fail");
		subs = NULL;
		goto unlock;
	}

unlock:
	snd_usb_unlock_shutdown(chip);

out:
	return subs;
}

int xr_audio_usb_close(struct snd_usb_substream *subs)
{
	struct snd_usb_audio *chip = subs->stream->chip;
	int ret = 0;

	if (IS_ERR_OR_NULL(chip)) {
		AUD_LOG_INFO(AUD_COMM, "chip ptr invalid.");
		ret = -EINVAL;
		goto out;
	}

	if (!snd_usb_lock_shutdown(chip)) {
		ret = xr_usb_pcm_change_state(subs, UAC3_PD_STATE_D1);
		snd_usb_unlock_shutdown(subs->stream->chip);
		if (ret < 0)
			AUD_LOG_ERR(AUD_COMM, "set state fail.");
	} else {
		AUD_LOG_ERR(AUD_COMM, "shutdown lock fail.");
		subs->cur_audiofmt = NULL;
		subs->pcm_substream = NULL;
		ret = -EINVAL;
		goto out;
	}

	AUD_LOG_INFO(AUD_COMM, "set autosuspend.");

	mutex_lock(&chip->mutex);
	subs->cur_audiofmt = NULL;
	mutex_unlock(&chip->mutex);

	subs->pcm_substream = NULL;
	snd_usb_autosuspend(chip);

out:
	return ret;
}

int xr_audio_usb_hw_params(struct snd_usb_substream *subs,
	struct snd_pcm_hw_params *hw_params)
{
	struct snd_usb_audio *chip = subs->stream->chip;
	const struct audioformat *fmt;
	const struct audioformat *sync_fmt;
	bool fixed_rate, sync_fixed_rate;
	int ret = 0;

	if (IS_ERR_OR_NULL(chip)) {
		AUD_LOG_INFO(AUD_COMM, "chip is NULL.");
		ret = -EINVAL;
		goto out;
	}

	ret = snd_usb_lock_shutdown(chip);
	if (ret < 0)
		goto out;

	if (subs->data_endpoint && subs->data_endpoint->opened) {
		AUD_LOG_INFO(AUD_COMM, "ep(0x%x) already open",
			subs->data_endpoint->ep_num);
		ret = 0;
		goto unlock;
	}

	fixed_rate = xr_audio_usb_pcm_has_fixed_rate(subs);
	//fmt = snd_usb_find_substream_format(subs, hw_params);
	fmt = snd_usb_find_format(&subs->fmt_list, params_format(hw_params),
			params_rate(hw_params), params_channels(hw_params), true, subs);
	if (!fmt) {
		AUD_LOG_ERR(AUD_COMM, "cannot find format: format=%s, rate=%d, channels=%d",
			snd_pcm_format_name(params_format(hw_params)),
			params_rate(hw_params), params_channels(hw_params));
		ret = -EINVAL;
		goto unlock;
	}

	if (fmt->implicit_fb) {
		sync_fmt = xr_usb_find_implicit_fb_sync_format(chip, fmt,
			hw_params, !subs->direction, &sync_fixed_rate);
		if (!sync_fmt) {
			AUD_LOG_ERR(AUD_COMM,
				"cannot find sync format: ep=0x%x, iface=%d:%d, format=%s, rate=%d, channels=%d",
				fmt->sync_ep, fmt->sync_iface,
				fmt->sync_altsetting,
				snd_pcm_format_name(params_format(hw_params)),
				params_rate(hw_params), params_channels(hw_params));
			ret = -EINVAL;
			goto unlock;
		}
	} else {
		sync_fmt = fmt;
		sync_fixed_rate = fixed_rate;
	}

	ret = xr_usb_pcm_change_state(subs, UAC3_PD_STATE_D0);
	if (ret < 0)
		goto unlock;

	subs->data_endpoint = xr_usb_endpoint_open(chip, fmt, hw_params, false, fixed_rate);
	if (!subs->data_endpoint) {
		AUD_LOG_ERR(AUD_COMM, "data ep(%d) open fail", fmt->endpoint);
		ret = -EINVAL;
		goto unlock;
	}

	AUD_LOG_INFO(AUD_COMM, "Open date EP 0x%x, iface=%d:%d, idx=%d",
		subs->data_endpoint->ep_num, subs->data_endpoint->iface,
		subs->data_endpoint->altsetting, subs->data_endpoint->ep_idx);
	AUD_LOG_INFO(AUD_COMM, "  channels=%d, rate=%d, format=%s",
		subs->data_endpoint->cur_channels, subs->data_endpoint->cur_rate,
		snd_pcm_format_name(subs->data_endpoint->cur_format));
	AUD_LOG_INFO(AUD_COMM, "  period_bytes=%d, periods=%d, implicit_fb=%d max_pkt=%d",
		subs->data_endpoint->cur_period_bytes,
		subs->data_endpoint->cur_buffer_periods,
		subs->data_endpoint->implicit_fb_sync,
		subs->data_endpoint->maxpacksize);

	if (fmt->sync_ep) {
		subs->sync_endpoint = xr_usb_endpoint_open(chip, sync_fmt,
			hw_params, fmt == sync_fmt, sync_fixed_rate);
		if (!subs->sync_endpoint) {
			AUD_LOG_ERR(AUD_COMM, "sync ep(%d) open fail", fmt->sync_ep);
			ret = -EINVAL;
			goto unlock;
		}

		AUD_LOG_INFO(AUD_COMM, "Open sync EP 0x%x, iface=%d:%d, idx=%d",
			subs->sync_endpoint->ep_num, subs->sync_endpoint->iface,
			subs->sync_endpoint->altsetting, subs->sync_endpoint->ep_idx);
		AUD_LOG_INFO(AUD_COMM, "  channels=%d, rate=%d, format=%s",
			subs->sync_endpoint->cur_channels, subs->sync_endpoint->cur_rate,
			snd_pcm_format_name(subs->sync_endpoint->cur_format));
		AUD_LOG_INFO(AUD_COMM, "  period_bytes=%d, periods=%d, implicit_fb=%d",
			subs->data_endpoint->cur_period_bytes,
			subs->data_endpoint->cur_buffer_periods,
			subs->data_endpoint->implicit_fb_sync);

		subs->data_endpoint->sync_source = subs->sync_endpoint;
	}

	mutex_lock(&chip->mutex);
	subs->cur_audiofmt = fmt;
	mutex_unlock(&chip->mutex);

	if (!subs->data_endpoint->need_setup)
		goto unlock;

	if (subs->sync_endpoint) {
		ret = xr_usb_endpoint_set_params(chip, subs->sync_endpoint);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_COMM, "sync ep(%d) set parameter fail",
				subs->sync_endpoint->ep_num);
			goto unlock;
		}
	}

	ret = xr_usb_endpoint_set_params(chip, subs->data_endpoint);

unlock:
	if (ret < 0) {
		AUD_LOG_INFO(AUD_COMM, "close EP");
		xr_close_endpoints(chip, subs);
	}

	snd_usb_unlock_shutdown(chip);
out:
	return ret;
}

int xr_audio_usb_hw_free(struct snd_usb_substream *subs)
{
	struct snd_usb_audio *chip = subs->stream->chip;

	if (IS_ERR_OR_NULL(chip)) {
		AUD_LOG_INFO(AUD_COMM, "chip is NULL.");
		return -EINVAL;
	}

	if (!snd_usb_lock_shutdown(chip)) {
		xr_close_endpoints(chip, subs);
		snd_usb_unlock_shutdown(chip);
	}

	return 0;
}

int xr_audio_usb_pcm_prepare(struct snd_usb_substream *subs)
{
	struct snd_usb_audio *chip = subs->stream->chip;
	int ret = 0;

	if (chip == NULL) {
		AUD_LOG_INFO(AUD_COMM, "chip is NULL.");
		ret = -EINVAL;
		goto out;
	}

	ret = snd_usb_lock_shutdown(chip);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "shutdown lock fail.");
		goto out;
	}

	AUD_LOG_INFO(AUD_COMM, "chip->quirk_flags = 0x%x", chip->quirk_flags);

	if (subs->sync_endpoint) {
		AUD_LOG_DBG(AUD_COMM, "sync EP prepare.");
		ret = snd_usb_endpoint_prepare(chip, subs->sync_endpoint);
		if (ret < 0) {
			AUD_LOG_ERR(AUD_COMM, "sync ep prepare fail.");
			goto unlock;
		}
	}

	AUD_LOG_DBG(AUD_COMM, "data EP prepare.");
	ret = snd_usb_endpoint_prepare(chip, subs->data_endpoint);
	if (ret < 0)
		AUD_LOG_INFO(AUD_COMM, "data ep prepare fail.");

unlock:
	snd_usb_unlock_shutdown(chip);

out:
	return ret;
}


