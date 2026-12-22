
#include "dpu_platform_pipeline.h"
#include "pipeline_hw_res.h"

/*
 * This includes only the master connector, which is still SCENE_ID_0 in the case of dual mipi
 */
struct pipeline_hw_res g_pipeline_hw_res[SCENE_ID_MAX] = {
	[SCENE_ID_0] = {MIXER0, CONNECTOR_DSI0, ONLINE_SCENE},
	[SCENE_ID_1] = {MIXER0, CONNECTOR_DSI1, ONLINE_SCENE},
	[SCENE_ID_2] = {MIXER1, CONNECTOR_DSI0, ONLINE_SCENE},
	[SCENE_ID_3] = {MIXER1, CONNECTOR_DSI1, ONLINE_SCENE},
	[SCENE_ID_4] = {MIXER1, CONNECTOR_WB0, COMBO_SCENE},
	[SCENE_ID_5] = {MIXER1, CONNECTOR_WB1, COMBO_SCENE},
	[SCENE_ID_6] = {MIXER2, CONNECTOR_DSI0, ONLINE_SCENE},
	[SCENE_ID_7] = {MIXER3, CONNECTOR_DP1, ONLINE_SCENE},
	[SCENE_ID_8] = {MIXER4, CONNECTOR_DP2, ONLINE_SCENE},
	[SCENE_ID_9] = {MIXER5, CONNECTOR_DP3, ONLINE_SCENE},
};

int dpu_check_display1_avaliable(const char *path, const char *lcd_name)
{
	if (is_o3_udp_phone() && !dpu_str_cmp(path, DSI_DISPLAY1_DTS_PATH)) {
		if (!dpu_str_cmp(lcd_name, "dsi_panel_q18_41_02_0a_dsc_cmd_sec")) {
			/* disable conflict node for q18 secondary panel in udp-fold */
			dpu_save_update_dts_string(CAMERA_ET5907MV3_PATH, "status", "disabled");
			dpu_save_update_dts_string(CAMERA_ET5907MV13_PATH, "status", "disabled");
			dpu_save_update_dts_string(AUDIO_CS47l92_PATH, "status", "disabled");
			dpu_save_update_dts_string(AUDIO_PINCTRL_PATH, "status", "disabled");

			dpu_save_update_dts_string(DPU_ET5907MV_PATH, "status", "ok");
			dpu_save_update_dts_u32_val(DSI_DISPLAY0_DTS_PATH, "sel_mixer_id", 1);
		} else {
			dpu_save_update_dts_string(path, "status", "disabled");
			return -1;
		}
	}

	return 0;
}
