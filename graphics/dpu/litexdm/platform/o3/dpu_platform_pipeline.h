
#ifndef _DPU_PLATFORM_PIPELINE_H_
#define _DPU_PLATFORM_PIPELINE_H_

#ifdef __KERNEL__
#else
#include "xr_ioc_user_def.h"
#endif

#define DPU_DTS_PATH "/soc/dpu@D0000000"
#define DSI_DISPLAY0_DTS_PATH "/soc/dsi_display0"
#define DSI_DISPLAY1_DTS_PATH "/soc/dsi_display1"
#define PHY_DTS_PATH "/soc/dsi_phy@D4100000"
#define PHY1_DTS_PATH "/soc/dsi_phy@D4200000"
#define DSI_TMG_DTS_PATH "/soc/dsi_tmg@D0089000"
#define DSI_TMG1_DTS_PATH "/soc/dsi_tmg@D0089800"
#define OBUF_DTS_PATH "/soc/obuf@D0088000"
#define DSI_CTRL_DTS_PATH "/soc/dsi_ctrl@D4144000"
#define DSI_CTRL1_DTS_PATH "/soc/dsi_ctrl@D4244000"

#define CAMERA_ET5907MV3_PATH "/soc/i2c@CF258000/xrisp_et5907mv3@35"
#define CAMERA_ET5907MV13_PATH "/soc/i2c@CF258000/xrisp_et5907mv13@35"
#define AUDIO_CS47l92_PATH "/soc/i2c@DEA1C000/codec@1a"
#define AUDIO_PINCTRL_PATH "/xring,xr-audio-pinctrl"
#define DPU_ET5907MV_PATH "/soc/i2c@CF258000/etek,ldo@35"

#define COMBO_SCENE OFFLINE_SCENE
#define DPU_PARTATION3_EXIST
enum {
	CONNECTOR_NONE = -1,
	CONNECTOR_DSI0,
	CONNECTOR_DSI1,
	CONNECTOR_DP0,
	CONNECTOR_DP1,
	CONNECTOR_DP2,
	CONNECTOR_DP3,
	CONNECTOR_WB0,
	CONNECTOR_WB1,
	CONNECTOR_MAX,
};

enum {
	MIXER0,
	MIXER1,
	MIXER2,
	MIXER3,
	MIXER4,
	MIXER5,
	MIXER_CNT,
};

enum {
	ONLINE_SCENE,
	OFFLINE_SCENE,
};

/* refer to lowlevel enum DVFS_PROFILE_TABLE */
#define DPU_BOOT_VOLT_LEVEL 4

int dpu_check_display1_avaliable(const char *path, const char *lcd_name);
#endif
