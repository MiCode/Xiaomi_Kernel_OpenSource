/* SPDX-License-Identifier: GPL-2.0 */
#ifndef XR_ACORE_UTILS_H_
#define XR_ACORE_UTILS_H_

#include "xr-acore.h"

#define AUDIO_USB_CONN_SESS		(0x8001)
#define AUDIO_TOOL_CONN_SESS	(0x8002)
#define AUDIO_COMMON_CONN_SESS	(0x8003)
#define AUDIO_LOG_CONN_SESS	    (0x8004)
#define AUDIO_DUMP_CONN_SESS	(0x8005)
#define USB_ADSP_CONN_SESS	(0x8007)

enum {
	XR_BE_PORT_RX = 0,
	XR_BE_PORT_TX,
};

int xr_acore_adsp_codec_caps_check(struct acore_stream *ac_strm);
int xr_acore_get_adsp_codec_type(int format_type);
int xr_acore_get_bytes_per_sample(struct acore_stream *ac_strm);
int xr_compr_block_size_get(struct acore_stream *ac_strm, uint16_t frames_perblk);
int xr_compr_frames_perblk_get(struct acore_stream *ac_strm, uint32_t size);

int xr_acore_periods_size_check(struct acore_stream *ac_strm, uint32_t periods_size);

void xr_be_item_table_update(void *route_table, uint32_t items_num);
int xr_stream_port_info_update(struct acore_stream *ac_strm);
int xr_port_id_get_by_session(uint16_t session_id);
int xr_port_id_get_by_sess_dir(uint16_t session_id, uint16_t dir);
struct adsp_vote_info *xr_adsp_vote_item_get(uint16_t session_id);
int xr_adsp_vote_register(uint16_t session_id);
int xr_adsp_vote_unregister(uint16_t session_id);
int xr_adsp_vote_reset(void);
int xr_adsp_vote_info_query(void);
int xr_adsp_vote_config(int flag);
bool xr_adsp_vote_config_query(void);
int xr_adsp_vote(bool enable);
int xr_adsp_power_status_get(void);

void xr_acore_get_rtc_time(struct xring_aud_msg *sc_msg);

void xr_acore_usb_cfg_lock(bool usb_scene);
void xr_acore_usb_cfg_unlock(bool usb_scene);

#endif //_XR_ACORE_UTILS_H_
