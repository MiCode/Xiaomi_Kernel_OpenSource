/* SPDX-License-Identifier: GPL-2.0 */
#ifndef XR_AUDIO_USB_H_
#define XR_AUDIO_USB_H_

#include <sound/pcm.h>
#include <sound/soc.h>
#include <sound/pcm_params.h>
#include <sound/core.h>
#include <sound/asound.h>
#include <sound/soc-jack.h>
#include <sound/jack.h>

#include "../../../common/sound/usb/usbaudio.h"
#include "../../../common/sound/usb/card.h"

/****************** define callback function begin *************/
typedef bool (*usb2adu_cb)(void *priv);
/****************** define callback function begin *************/
struct snd_ops {
	bool (*port_offload)(void *priv);
	int (*start_stream)(void *context,
		struct snd_usb_substream *subs);
};

struct aud_usb_offload_info {
	uint8_t intf_num;
	uint8_t alt_setting;
	uint8_t idle_intf_num;
	uint8_t idle_alt_setting;
	uint16_t nurbs; /* urb numbers */
	int32_t packet_num; /* number of packets per urb */
	uint32_t pipe; /* the data io pipe */
	uint16_t max_packet_size; /* max packet size in bytes */
	uint8_t datainterval;      /* log_2 of data packet interval */
	int32_t clock_id;
	uint8_t protocol;
	uint8_t ctrl_intf;
	uint32_t sync_pipe; /* sync endpoint io pipe */
	uint8_t sync_interval; /* sync endpoint interval */
	uint8_t attributes; /* ep format attributes */
	uint8_t dev_type; /* device type, capture&playbcak */
};

void usb2aud_cb_register(usb2adu_cb cb, void *priv);
void usb2aud_cb_unregister(void);
void usb2aud_ops_register(void *ops, void *priv);
void usb2aud_ops_unregister(void);

int xr_audio_usb_connect_status_get(void);
int xr_audio_usb_offload_param_get(struct aud_usb_offload_info *info,
	int dir, struct dai_format dai_fmt, int *usb_card_id);
int xr_audio_usb_offload_param_release(int dir, struct dai_format dai_fmt, int usb_card_id);
int xr_audio_usb_info_query(void);
bool xr_audio_usb_port_config_allow(int dir);
int xr_audio_usb_drv_init(struct snd_soc_dai *dai);
void xr_audio_usb_status_notify_complete(int cmd);

int xr_audio_usb_quirk_info_set(uint32_t usb_id, uint32_t quirk_type);
int xr_audio_usb_quirk_info_get(uint32_t *usb_id);
int xr_endpoint_set_interface(struct snd_usb_audio *chip,
	struct snd_usb_endpoint *ep, bool set);

#endif //_XR_AUDIO_USB_H_

