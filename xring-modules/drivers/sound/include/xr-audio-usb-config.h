/* SPDX-License-Identifier: GPL-2.0 */
#ifndef XR_AUDIO_USB_CONFIG_H_
#define XR_AUDIO_USB_CONFIG_H_


#include "mixer.h"
#include "usbaudio.h"
#include "card.h"
#include "endpoint.h"
#include "helper.h"
#include "pcm.h"
#include "quirks.h"
#include "power.h"
#include "media.h"
#include "implicit.h"

#include "xr-audio-usb.h"

#define SUBSTREAM_FLAG_DATA_EP_STARTED	0
#define SUBSTREAM_FLAG_SYNC_EP_STARTED	1
#define STREAM_DIR_MAX 2
#define MAX_ID_ELEMS	256

#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
enum aud_usb_quirk {
	QUIRK_TYPE_GET_SAMPLE_RATE = 0,
	QUIRK_TYPE_SHARE_MEDIA_DEVICE,
	QUIRK_TYPE_ALIGN_TRANSFER,
	QUIRK_TYPE_TX_LENGTH,
	QUIRK_TYPE_PLAYBACK_FIRST,
	QUIRK_TYPE_SKIP_CLOCK_SELECTOR,
	QUIRK_TYPE_IGNORE_CLOCK_SOURCE,
	QUIRK_TYPE_ITF_USB_DSD_DAC,
	QUIRK_TYPE_CTL_MSG_DELAY,
	QUIRK_TYPE_CTL_MSG_DELAY_1M,
	QUIRK_TYPE_CTL_MSG_DELAY_5M,
	QUIRK_TYPE_IFACE_DELAY,
	QUIRK_TYPE_VALIDATE_RATES,
	QUIRK_TYPE_DISABLE_AUTOSUSPEND,
	QUIRK_TYPE_IGNORE_CTL_ERROR,
	QUIRK_TYPE_DSD_RAW,
	QUIRK_TYPE_SET_IFACE_FIRST,
	QUIRK_TYPE_GENERIC_IMPLICIT_FB,
	QUIRK_TYPE_IFACE_SKIP_CLOSE,
	QUIRK_TYPE_FORCE_IFACE_RESET,
	QUIRK_TYPE_FIXED_RATE,
	QUIRK_TYPE_MAX,
};
#else
#define QUIRK_TYPE_MAX  (QUIRK_TYPE_MIXER_CAPTURE_MIN_MUTE + 1)
#endif

#define QUIRK_TYPE_VALID_MASK   ((1U << QUIRK_TYPE_MAX) - 1)

//struct xr_snd_ops {
//	bool port_offload;
//	int (*start_stream)(void *context, struct snd_usb_substream *subs);
//	int (*stop_stream)(void *context, struct snd_usb_substream *subs);
//};

struct aud_usb_dev {
	struct platform_device *pdev;
	struct usb_device *udev;
	struct snd_usb_audio *chip;
	unsigned int card_num;

	struct snd_soc_dai *dai;

	/* status */
	atomic_t connected;
	int jack_type;
	struct snd_soc_jack hs_jack;
	struct input_dev *input;

	/* interface specific */
	struct usb_interface *intf;
	uint8_t intf0_num;
	uint8_t alt0_setting;
	struct aud_usb_offload_info info[STREAM_DIR_MAX];

	int (*suspend)(struct usb_interface *intf, pm_message_t message);
	int (*resume)(struct usb_interface *intf);
	int suspend_num;

	atomic_t strm_active[STREAM_DIR_MAX];
	void *subs[STREAM_DIR_MAX];
};

struct ausb_quirk_info {
	int quirk_flag;
	int quirk_val[QUIRK_TYPE_MAX];
};

struct aud_usb_cfg {
	int usb_mode; //0: offload; 1: no-offload
	int usb_cfg_type; //0: cofig by adsp; 1: config by ap

	int cur_card_num; //current actvie usb sound card id

	usb2adu_cb usb_cb;
	void *usb_priv;

	struct snd_ops *usb_ops;
	bool pu_flag; //true: adsp power on now

	wait_queue_head_t ausb_wait_que;
	atomic_t ausb_wait;

	struct ausb_quirk_info quirk_info;
};


/* audio usb config API */
int xr_audio_usb_config_type(void);
int xr_audio_usb_param_config(struct aud_usb_dev *dev,
	struct aud_usb_offload_info *info, int dir,
	struct dai_format dai_fmt, bool en);
int xr_audio_usb_connect_msg_send(struct snd_usb_audio *chip);
int xr_audio_usb_disconnect_msg_send(void);


/* audio usb driver API */
struct snd_usb_substream *xr_audio_usb_format_find(
	struct snd_usb_audio *chip, int dir,
	struct dai_format dai_fmt,
	struct snd_pcm_hw_params *params);
bool xr_audio_usb_pcm_has_fixed_rate(struct snd_usb_substream *subs);
int xr_audio_usb_clock_find_source(struct snd_usb_audio *chip,
	const struct audioformat *fmt, bool validate);
int xr_audio_usb_ctrl_put(struct snd_usb_audio *chip,
	struct usb_mixer_elem_info *cval,
	struct usb_ctrl_param *ctrl_param, int val);
struct snd_usb_substream *xr_audio_usb_open(
	struct snd_usb_audio *chip, int dir,
	struct dai_format dai_fmt,
	struct snd_pcm_hw_params *params);
int xr_audio_usb_close(struct snd_usb_substream *subs);
int xr_audio_usb_hw_params(struct snd_usb_substream *subs,
	struct snd_pcm_hw_params *hw_params);
int xr_audio_usb_hw_free(struct snd_usb_substream *subs);
int xr_audio_usb_pcm_prepare(struct snd_usb_substream *subs);


#endif //_XR_AUDIO_USB_CONFIG_H_
