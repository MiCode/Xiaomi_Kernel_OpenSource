/* SPDX-License-Identifier: GPL-2.0 */
#ifndef XR_ACORE_CONFIG_H_
#define XR_ACORE_CONFIG_H_

#include <linux/init.h>
#include <linux/err.h>
#include <linux/types.h>
#include <linux/slab.h>

#include "xr-acore.h"
#include "xr-audio-tool-core.h"

/************************ MACRO define begin ****************************/

#define CFG_INFO_MAX	(1536)

/************************ MACRO define end ((****************************/

/************************ struct define begin ***************************/

struct channel_map_config {
	uint8_t pcm_id;
	/* 0:playback 1:capture */
	uint8_t dir;
	struct channel_map_info map_info;
	struct ec_ref_info ref_info[REF_DEV_MAX];
};

struct channel_map_item {
	const char *name;
	int scene_id;
	int stream_id;
	struct channel_map_info *map_info;
	struct ec_ref_info *ref_info;
};

enum config_cmd_id {
	CFG_CMD_NONE = 0,
	CFG_TOPO_MAP,
	CFG_STRM_CH_MAP,
	CFG_ADSP_AIF_RESET,
	CFG_CMD_MAX,
};

struct config_info_data {
	uint32_t size;
	uint32_t cmd;
	char data[CFG_INFO_MAX];
};
/************************ struct define end ***************************/

/************************ function define begin *************************/
int xr_acore_loop_mode_set(struct acore_stream *ac_strm, void *info);
int xr_acore_strm_info_config(struct acore_stream *ac_strm, struct stream_info *strm_info);
int xr_acore_mem_info_config(struct acore_stream *ac_strm, struct share_mem smem);

int xr_acore_reference_config_port(int port_id);
uint32_t xr_acore_port_dir_get(int port_id);
uint32_t xr_acore_port_id_get(int port_id);
int xr_acore_port_set(struct acore_stream *ac_strm, void *info, bool en);
//int xr_acore_peri_sel_set(struct acore_stream *ac_strm, void *info);
int xr_acore_add_path_config(struct acore_stream *ac_strm);
int xr_acore_path_update(struct acore_stream *ac_strm, bool en);

int xr_acore_get_session_id(uint32_t stream_id, int port_id);
int xr_acore_get_scene_id(uint16_t session_id);
int xr_acore_voice_speech_on_off(struct acore_stream *ac_strm, bool speech_status);
int xr_acore_epu_set(struct acore_stream *ac_strm, void *info);

int xr_acore_stream_trigger_stop_config(struct acore_stream *ac_strm);
int xr_acore_dualcore_set(struct acore_stream *ac_strm, void *info);
int xr_acore_strm_chan_map_update(uint8_t scene_id, uint8_t stream_id);
int xr_acore_chan_map_info_cfg(struct channel_map_config *map_cfg);
int xr_scene_topo_map_config(struct scene_topo_map *topo_map);

void xr_acore_adsp_panic_handle(struct xring_aud_msg *sc_msg);
int xr_acore_ctrl_info_set(unsigned long arg);

/************************ function define end ***************************/

#endif //_XR_ACORE_CONFIG_H_

