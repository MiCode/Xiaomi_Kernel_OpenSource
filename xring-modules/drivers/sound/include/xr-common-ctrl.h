/* SPDX-License-Identifier: GPL-2.0 */

#ifndef XR_COMMON_CTRL_H_
#define XR_COMMON_CTRL_H_

#include <sound/soc.h>

#include "xr-acore-define.h"

/* pdm device type */
enum pdm_dev_type {
	NONE_DEV,
	PDM0,
	PDM1,
	PDM2,
	PDM3,
	PDM0_1,
	PDM0_1_2,
};

int xr_loopback_type_query(void);
int xr_audif_fmtbit_query(void);
int xr_audio_tdm_fmtchs_query(void);
int xr_audif_fmtchs_query(void);
int xr_voice_type_query(void);
int xr_codec_type_query(void);
int xr_bt_config_query(struct bt_codec_config *bt_config);
int xr_ec_ref_ch_query(void);
int xr_ec_ref_bit_format_query(void);
int xr_ec_ref_sample_rate_query(void);
int xr_ec_ref_type_query(void);
int xr_ec_type_from_val(int ec_val);
int xr_adsp_reset_done_query(void);
void xr_adsp_reset_done_set(int adsp_fixed);
void xr_device_type_set(int device_type);
int xr_epu_port_query(void);
int xr_pdm_dev_type_query(void);

void xr_common_controls_add(struct snd_soc_component *component);
int xr_audio_dpin_scene_delaytime_query(void);

#endif //_XR_COMMON_CTRL_H_
