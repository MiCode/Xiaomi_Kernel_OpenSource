/* SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note */
/*
 * Copyright (c) 2023, The Linux Foundation. All rights reserved.
 */

#ifndef MI_DISP_H
#define MI_DISP_H

#include <linux/types.h>
#include <asm/ioctl.h>

#if defined(__cplusplus)
extern "C" {
#endif

enum disp_display_type {
	MI_DISP_PRIMARY = 0,
	MI_DISP_SECONDARY = 1,
	MI_DISP_MAX,
};

enum common_feature_state {
	FEATURE_OFF = 0,
	FEATURE_ON  = 1,
};

/* supported feature ids */
enum disp_feature_id {
	DISP_FEATURE_DIMMING = 0,
	DISP_FEATURE_HBM = 1,
	DISP_FEATURE_HBM_FOD = 2,
	DISP_FEATURE_DOZE_BRIGHTNESS = 3,
	DISP_FEATURE_FOD_CALIBRATION_BRIGHTNESS = 4,
	DISP_FEATURE_FOD_CALIBRATION_HBM = 5,
	DISP_FEATURE_FLAT_MODE = 6,
	DISP_FEATURE_CRC = 7,
	DISP_FEATURE_DC = 8,
	DISP_FEATURE_LOCAL_HBM = 9,
	DISP_FEATURE_SENSOR_LUX = 10,
	DISP_FEATURE_LOW_BRIGHTNESS_FOD = 11,
	DISP_FEATURE_FP_STATUS = 12,
	DISP_FEATURE_FOLD_STATUS = 13,
	DISP_FEATURE_NATURE_FLAT_MODE = 14,
	DISP_FEATURE_SPR_RENDER = 15,
	DISP_FEATURE_AOD_TO_NORMAL = 16,
	DISP_FEATURE_COLOR_INVERT = 17,
	DISP_FEATURE_DC_BACKLIGHT = 18,
	DISP_FEATURE_GIR = 19,
	DISP_FEATURE_DBI = 20,
	DISP_FEATURE_DDIC_ROUND_CORNER = 21,
	DISP_FEATURE_HBM_BACKLIGHT = 22,
	DISP_FEATURE_BACKLIGHT = 23,
	DISP_FEATURE_BRIGHTNESS = 24,
	DISP_FEATURE_LCD_HBM = 25,
	DISP_FEATURE_DOZE_STATE = 26,
	DISP_FEATURE_PEAK_HDR_MODE = 27,
	DISP_FEATURE_CABC = 28,
	DISP_FEATURE_BIST_MODE = 29,
	DISP_FEATURE_BIST_MODE_COLOR = 30,
	DISP_FEATURE_ROUND_MODE = 31,
	DISP_FEATURE_GAMUT = 32,
	DISP_FEATURE_COLORMODE_NOTIFY = 33,
	DISP_FEATURE_DOLBY_STATUS = 34,
	DISP_FEATURE_FULLSCREEN_AOD_STATUS = 35,
	DISP_FEATURE_APL_DIMMING = 36,
	DISP_FEATURE_REPAINT_STATUS = 37,
	DISP_FEATURE_VIDLE = 38,
	DISP_FEATURE_LAYER_HAS_AOD = 39,
	DISP_FEATURE_EARLY_SCREEN_STATUS = 40,
	DISP_FEATURE_MAX,
};

/* feature_id: DISP_FEATURE_LOCAL_HBM corresponding feature_val */
enum local_hbm_state {
	LOCAL_HBM_OFF_TO_NORMAL = 0,
	LOCAL_HBM_NORMAL_WHITE_1000NIT = 1,
	LOCAL_HBM_NORMAL_WHITE_750NIT = 2,
	LOCAL_HBM_NORMAL_WHITE_500NIT = 3,
	LOCAL_HBM_NORMAL_WHITE_110NIT = 4,
	LOCAL_HBM_NORMAL_GREEN_500NIT = 5,
	LOCAL_HBM_HLPM_WHITE_1000NIT = 6,
	LOCAL_HBM_HLPM_WHITE_110NIT = 7,
	LOCAL_HBM_OFF_TO_HLPM = 8,
	LOCAL_HBM_OFF_TO_LLPM = 9,
	LOCAL_HBM_OFF_TO_NORMAL_BACKLIGHT = 10,
	LOCAL_HBM_OFF_TO_NORMAL_BACKLIGHT_RESTORE = 11,
	LOCAL_HBM_MAX,
};

/* fp unlock status */
enum fingerprint_unlock_state {
	FINGERPRINT_UP = 0,
	FINGERPRINT_DOWN = 1,
	FINGERPRINT_UNLOCK_SUCCESS = 2,
	FINGERPRINT_UNLOCK_FAIL = 3,
};

/* feature_id: DISP_FEATURE_DBI corresponding feature_val */
enum dbi_by_temp_state {
	TEMP_INDEX_20 = 20,
	TEMP_INDEX_25 = 25,
	TEMP_INDEX_28 = 28,
	TEMP_INDEX_32 = 32,
	TEMP_INDEX_36 = 36,
	TEMP_INDEX_37 = 37,
	TEMP_INDEX_38 = 38,
	TEMP_INDEX_39 = 39,
	TEMP_INDEX_40 = 40,
	TEMP_INDEX_41 = 41,
	TEMP_INDEX_42 = 42,
	TEMP_INDEX_43 = 43,
	TEMP_INDEX_44 = 44,
	TEMP_INDEX_45 = 45,
	TEMP_INDEX_46 = 46,
	TEMP_INDEX_47 = 47,
	TEMP_INDEX_48 = 48,
	TEMP_INDEX_49 = 49,
	TEMP_INDEX_50 = 50,
	TEMP_INDEX_51 = 51,
	TEMP_INDEX_52 = 52,
	TEMP_INDEX_MAX,
};

/* feature_id: DISP_FEATURE_FP_STATUS corresponding feature_val */
enum fingerprint_status {
	FINGERPRINT_NONE = 0,
	ENROLL_START = 1,
	ENROLL_STOP = 2,
	AUTH_START = 3,
	AUTH_STOP = 4,
	HEART_RATE_START = 5,
	HEART_RATE_STOP = 6,
};

/* feature_id: DISP_FEATURE_SPR_RENDER corresponding feature_val */
enum spr_render_status {
	SPR_1D_RENDERING = 1,
	SPR_2D_RENDERING = 2,
};

/* feature_id: DISP_FEATURE_LCD_HBM corresponding feature_val */
enum lcd_hbm_level {
	LCD_HBM_OFF   = 0,
	LCD_HBM_L1_ON = 1,
	LCD_HBM_L2_ON = 2,
	LCD_HBM_L3_ON = 3,
	LCD_HBM_MAX,
};

/* feature_id: DISP_FEATURE_CRC corresponding feature_val */
enum crc_mode {
	CRC_OFF      = 0,
	CRC_SRGB     = 1,
	CRC_P3       = 2,
	CRC_P3_D65   = 3,
	CRC_P3_FLAT  = 4,
	CRC_SRGB_D65 = 5,
	CRC_MODE_MAX,
};

/* feature_id: DISP_FEATURE_GIR corresponding feature_val */
enum gir_mode {
	GIR_OFF = 0,
	GIR_ON  = 1,
	GIR_MODE_MAX,
};

/* feature_id: DISP_FEATURE_CABC corresponding feature_val */
enum cabc_status {
	LCD_CABC_OFF = 0,
	LCD_CABC_UI_ON = 1,
	LCD_CABC_MOVIE_ON = 2,
	LCD_CABC_STILL_ON = 3,
};

struct disp_base {
	__u32 flag;
	__u32 disp_id;
};

/* IOCTL: MI_DISP_IOCTL_VERSION parameter */
struct disp_version {
	struct disp_base base;
	__u32 version;
};

/* IOCTL: MI_DISP_IOCTL_SET_FEATURE parameter */
struct disp_feature_req {
	struct disp_base base;
	__u32 feature_id;
	__s32 feature_val;
	__u32 tx_len;
	__u64 tx_ptr;
	__u32 rx_len;
	__u64 rx_ptr;
};

/* IOCTL: MI_DISP_IOCTL_SET_FP_UNLOCK_STATE parameter */
struct disp_fingerprint_unlock_state {
	struct disp_base base;
	__u32 fp_unlock_value;
};

/* IOCTL:
 * MI_DISP_IOCTL_GET_ROUND_CORNER parameter
 */
struct disp_round_corner_req {
	struct disp_base base;
	bool panel_round_corner_type;
};

/* dp_in_request values for disp_dp_in_state */
enum dp_in_request {
	DP_IN_POWER_OFF = 0,
	DP_IN_POWER_ON = 1,
	DP_IN_ENABLE_VIDEO_STREAM = 2,
	DP_IN_DISABLE_VIDEO_STREAM = 3,
};

/* IOCTL: MI_DISP_IOCTL_SET_DP_IN_STATE parameter */
struct disp_dp_in_state {
	struct disp_base base;
	__u32 dp_in_value;
	__u32 working_state;
};

/**
 * enum doze_brightness_state - set doze brightness state
 * @DOZE_TO_NORMAL     : doze mode to normal mode
 * @DOZE_BRIGHTNESS_HBM: doze mode high brightness (60 nit)
 * @DOZE_BRIGHTNESS_LBM: doze mode low brightness (5 nit)
 * @DOZE_BRIGHTNESS_MAX
 */
enum doze_brightness_state {
	DOZE_TO_NORMAL = 0,
	DOZE_BRIGHTNESS_HBM = 1,
	DOZE_BRIGHTNESS_LBM = 2,
	DOZE_BRIGHTNESS_MAX,
};

/* IOCTL:
 * MI_DISP_IOCTL_SET_DOZE_BRIGHTNESS parameter
 * MI_DISP_IOCTL_GET_DOZE_BRIGHTNESS parameter
 */
struct disp_doze_brightness_req {
	struct disp_base base;
	__u32 doze_brightness;
};

/* local_hbm_value value */
enum lhbm_target_brightness_state {
	LHBM_TARGET_BRIGHTNESS_OFF_FINGER_UP = 0,
	LHBM_TARGET_BRIGHTNESS_OFF_AUTH_STOP = 1,
	LHBM_TARGET_BRIGHTNESS_WHITE_1000NIT = 2,
	LHBM_TARGET_BRIGHTNESS_WHITE_110NIT  = 3,
	LHBM_TARGET_BRIGHTNESS_GREEN_500NIT  = 4,
	LHBM_TARGET_BRIGHTNESS_MAX
};

/* feature_id: DISP_FEATURE_COLORMODE_NOTIFY feature_val */
enum display_color_mode_id {
	COLOR_MODE_STANDARD = 0,
	COLOR_MODE_ACNORMAL = 1,
	COLOR_MODE_CONTRAST = 2,
	COLOR_MODE_EXPERT_NATURE = 3,
	COLOR_MODE_EXPERT_OTHERS = 4,
};

/* IOCTL: MI_DISP_IOCTL_SET_LOCAL_HBM parameter */
struct disp_local_hbm_req {
	struct disp_base base;
	__u32 local_hbm_value;
};

/* IOCTL:
 * MI_DISP_IOCTL_GET_BRIGHTNESS parameter
 * MI_DISP_IOCTL_SET_BRIGHTNESS parameter
 */
struct disp_brightness_req {
	struct disp_base base;
	__u32 brightness;
	__u32 brightness_clone;
};

/* IOCTL: MI_DISP_IOCTL_GET_PANEL_INFO parameter */
struct disp_panel_info {
	struct disp_base base;
	__u32 info_len;
	char *info;
};

/* IOCTL: MI_DISP_IOCTL_GET_WP_INFO parameter */
struct disp_wp_info {
	struct disp_base base;
	__u32 info_len;
	char *info;
};


/**
 * enum ddic_mode_type - ddic mode
 * @DDIC_MODE_NORMAL: TE frequency is equal to screen refresh rate
 * @DDIC_MODE_IDLE:   TE frequency is fixed(120/60Hz), idle mode
 *                         the screen refresh rate dimming to ddic minimum
 * @DDIC_MODE_AUTO:   TE frequency is fixed(120/60Hz), adaptive mode
 *                         the screen refresh rate adaptive app refresh frequency
 * @DDIC_MODE_QSYNC:  TE frequency and screen refresh rate adaptive app refresh frequency
 * @DDIC_MODE_DIFF:   The surfaceflinger refresh rate is different with kernel timing refresh rate
 * @DDIC_MODE_TEST:   Used for testing, or factory version with special refresh rate
 */
enum ddic_mode_type {
	DDIC_MODE_NORMAL = 0,
	DDIC_MODE_IDLE   = 1,
	DDIC_MODE_AUTO   = 2,
	DDIC_MODE_QSYNC  = 3,
	DDIC_MODE_DIFF   = 4,
	DDIC_MODE_TEST   = 5,
	DDIC_MODE_MAX,
};

/**
 * struct mi_dsi_display_sub_mode - specifies xiaomi timing parameters for dsi display
 * @ddic_mode:             ddic mode.
 * @timing_refresh_rate:   kernel timing refresh rate.
 * @sf_refresh_rate:       surfaceflinger refresh rate.
 * @ddic_min_refresh_rate: ddic mininum refresh rate.
 */
struct mi_mode_info {
	__u32 ddic_mode;
	__u32 timing_refresh_rate;
	__u32 sf_refresh_rate;
	__u32 ddic_min_refresh_rate;
};

/* IOCTL: MI_DISP_IOCTL_GET_FPS parameter */
struct disp_fps_info {
	struct disp_base base;
	__u32 fps;
	struct mi_mode_info mode;
};

enum disp_event_type {
	MI_DISP_EVENT_POWER = 0,
	MI_DISP_EVENT_BACKLIGHT = 1,
	MI_DISP_EVENT_FOD = 2,
	MI_DISP_EVENT_DOZE = 3,
	MI_DISP_EVENT_FPS = 4,
	MI_DISP_EVENT_BRIGHTNESS_CLONE = 5,
	MI_DISP_EVENT_51_BRIGHTNESS = 6,
	MI_DISP_EVENT_HBM = 7,
	MI_DISP_EVENT_DC = 8,
	MI_DISP_EVENT_PANEL_DEAD = 9,
	MI_DISP_EVENT_PANEL_EVENT = 10,
	MI_DISP_EVENT_DDIC_RESOLUTION = 11,
	MI_DISP_EVENT_FLAT_MODE = 12,
	MI_DISP_EVENT_FP = 13,
	MI_DISP_EVENT_LOCAL_HBM_VALUE = 14,
	MI_DISP_EVENT_FULLSCREEN_AOD = 15,
	MI_DISP_EVENT_MQS_COMMON_LOG_CAPTURE = 16,
	MI_DISP_EVENT_DP_IN = 17,
	MI_DISP_EVENT_MAX,
};

/* IOCTL:
 * MI_DISP_IOCTL_REGISTER_EVENT parameter
 * MI_DISP_IOCTL_DEREGISTER_EVENT parameter
 */
struct disp_event_req {
	struct disp_base base;
	__u32 type;
};

struct disp_event {
	__s32 disp_id;
	__u32 type;
	__u32 length;
};

struct disp_event_resp {
	struct disp_event base;
	__u8 data[];
};

/* Define supported power modes */
enum panel_power_state {
	MI_DISP_POWER_ON         = 0,
	MI_DISP_POWER_LP1        = 1,
	MI_DISP_POWER_LP2        = 2,
	MI_DISP_POWER_STANDBY   = 3,
	MI_DISP_POWER_SUSPEND   = 4,
	MI_DISP_POWER_OFF        = 5,
};

/**
 * enum disp_dsi_cmd_state - command set state
 * @MI_DSI_CMD_LP_STATE:   dsi low power mode
 * @MI_DSI_CMD_HS_STATE:   dsi high speed mode
 * @MI_DSI_CMD_MAX_STATE
 */
enum disp_dsi_cmd_state {
	MI_DSI_CMD_LP_STATE = 0,
	MI_DSI_CMD_HS_STATE = 1,
	MI_DSI_CMD_MAX_STATE,
};

/* IOCTL:
 * MI_DISP_IOCTL_WRITE_DSI_CMD parameter
 * MI_DISP_IOCTL_READ_DSI_CMD parameter
 */
struct disp_dsi_cmd_req {
	struct disp_base base;
	__u8  tx_state;
	__u32 tx_len;
	__u64 tx_ptr;
	__u8  rx_state;
	__u32 rx_len;
	__u64 rx_ptr;
};

/* supported count info ids */
enum disp_count_info_type {
	DISP_COUNT_INFO_POWERSTATUS = 0,
	DISP_COUNT_INFO_SYSTEM_BUILD_VERSION = 1,
	DISP_COUNT_INFO_FRAME_DROP_COUNT = 2,
	DISP_COUNT_INFO_SWITCH_KERNEL_FUNCTION_TIMER = 3,
	DISP_COUNT_INFO_TPIDLE_COUNT = 4,
	DISP_COUNT_INFO_DBI_CURR_TIME_COUNT = 6,
	DISP_COUNT_INFO_DBI_RATIO_COUNT = 7,
	DISP_COUNT_INFO_MAX,
};

/* IOCTL: MI_DISP_IOCTL_SET_COUNT_INFO parameter */
struct disp_count_info_req {
	struct disp_base base;
	__u32 count_info_type;
	__s32 count_info_val;
	__u32 tx_len;
	__u64 tx_ptr;
	__u32 rx_len;
	__u64 rx_ptr;
};

#if defined(__KERNEL__)
static inline int is_support_disp_id(__u32 disp_id)
{
	return (disp_id < MI_DISP_MAX) ? 1 : 0;
}

static inline const char *get_disp_id_name(__u32 disp_id)
{
	const char *name;

	switch (disp_id) {
	case MI_DISP_PRIMARY:
		name = "primary";
		break;
	case MI_DISP_SECONDARY:
		name = "secondary";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline int is_support_doze_brightness(__u32 doze_brightness)
{
	return (doze_brightness < DOZE_BRIGHTNESS_MAX) ? 1 : 0;
}

static inline int is_aod_brightness(__u32 doze_brightness)
{
	return (doze_brightness == DOZE_BRIGHTNESS_HBM ||
		doze_brightness == DOZE_BRIGHTNESS_LBM) ? 1 : 0;
}

static inline const char *get_doze_brightness_name(__u32 doze_brightness)
{
	const char *name;

	switch (doze_brightness) {
	case DOZE_TO_NORMAL:
		name = "doze_to_normal";
		break;
	case DOZE_BRIGHTNESS_HBM:
		name = "doze_brightness_high";
		break;
	case DOZE_BRIGHTNESS_LBM:
		name = "doze_brightness_low";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline int is_support_lcd_hbm_level(__u32 lcd_hbm_level)
{
	return (lcd_hbm_level < LCD_HBM_MAX) ? 1 : 0;
}

static inline int is_support_disp_event_type(__u32 event_type)
{
	return (event_type < MI_DISP_EVENT_MAX) ? 1 : 0;
}

static inline const char *get_disp_event_type_name(__u32 event_type)
{
	const char *name;

	switch (event_type) {
	case MI_DISP_EVENT_POWER:
		name = "Power";
		break;
	case MI_DISP_EVENT_BACKLIGHT:
		name = "Backlight";
		break;
	case MI_DISP_EVENT_FOD:
		name = "Fod";
		break;
	case MI_DISP_EVENT_DOZE:
		name = "Doze";
		break;
	case MI_DISP_EVENT_FPS:
		name = "Fps";
		break;
	case MI_DISP_EVENT_BRIGHTNESS_CLONE:
		name = "Brightness_clone";
		break;
	case MI_DISP_EVENT_51_BRIGHTNESS:
		name = "51_brightness";
		break;
	case MI_DISP_EVENT_HBM:
		name = "HBM";
		break;
	case MI_DISP_EVENT_DC:
		name = "DC";
		break;
	case MI_DISP_EVENT_PANEL_DEAD:
		name = "panel_dead";
		break;
	case MI_DISP_EVENT_PANEL_EVENT:
		name = "panel_event";
		break;
	case MI_DISP_EVENT_DDIC_RESOLUTION:
		name = "ddic_resolution";
		break;
	case MI_DISP_EVENT_FLAT_MODE:
		name = "flat_mode";
		break;
	case MI_DISP_EVENT_FP:
		name = "fp_status";
		break;
	case MI_DISP_EVENT_LOCAL_HBM_VALUE:
		name = "local_hbm_value";
		break;
	case MI_DISP_EVENT_FULLSCREEN_AOD:
		name = "fullscreen_aod";
		break;
	case MI_DISP_EVENT_MQS_COMMON_LOG_CAPTURE:
		name = "mqs_common_log_capture";
		break;
	case MI_DISP_EVENT_DP_IN:
		name = "dp_in";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline int is_support_disp_feature_id(__u32 feature_id)
{
	return (feature_id < DISP_FEATURE_MAX) ? 1 : 0;
}

static inline const char *get_local_hbm_state_name(int state)
{
	const char *name;

	switch (state) {
	case LOCAL_HBM_OFF_TO_NORMAL:
		name = "[lhbm off to nomal]";
		break;
	case LOCAL_HBM_NORMAL_WHITE_1000NIT:
		name = "[lhbm normal white 1000nit]";
		break;
	case LOCAL_HBM_NORMAL_WHITE_750NIT:
		name = "[lhbm normal white 750nit]";
		break;
	case LOCAL_HBM_NORMAL_WHITE_500NIT:
		name = "[lhbm normal white 500nit]";
		break;
	case LOCAL_HBM_NORMAL_WHITE_110NIT:
		name = "[lhbm normal white 110nit]";
		break;
	case LOCAL_HBM_NORMAL_GREEN_500NIT:
		name = "[lhbm normal green 500nit]";
		break;
	case LOCAL_HBM_HLPM_WHITE_1000NIT:
		name = "[lhbm H-doze to white 1000nit]";
		break;
	case LOCAL_HBM_HLPM_WHITE_110NIT:
		name = "[lhbm H-doze to white 110nit]";
		break;
	case LOCAL_HBM_OFF_TO_HLPM:
		name = "[lhbm off to H-doze]";
		break;
	case LOCAL_HBM_OFF_TO_LLPM:
		name = "[lhbm off to L-doze]";
		break;
	case LOCAL_HBM_OFF_TO_NORMAL_BACKLIGHT:
		name = "[lhbm off to nomal backlight]";
		break;
	case LOCAL_HBM_OFF_TO_NORMAL_BACKLIGHT_RESTORE:
		name = "[lhbm off to nomal backlight restore]";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline const char *get_fingerprint_status_name(int status)
{
	const char *name;

	switch (status) {
	case FINGERPRINT_NONE:
		name = "none";
		break;
	case ENROLL_START:
		name = "enroll_start";
		break;
	case ENROLL_STOP:
		name = "enroll_stop";
		break;
	case AUTH_START:
		name = "authenticate_start";
		break;
	case AUTH_STOP:
		name = "authenticate_stop";
		break;
	case HEART_RATE_START:
		name = "heart_rate_start";
		break;
	case HEART_RATE_STOP:
		name = "heart_rate_stop";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline const char *get_disp_feature_id_name(__u32 feature_id)
{
	const char *name;

	switch (feature_id) {
	case DISP_FEATURE_DIMMING:
		name = "dimming";
		break;
	case DISP_FEATURE_HBM:
		name = "hbm";
		break;
	case DISP_FEATURE_HBM_FOD:
		name = "hbm_fod";
		break;
	case DISP_FEATURE_DOZE_BRIGHTNESS:
		name = "doze_brightness";
		break;
	case DISP_FEATURE_FOD_CALIBRATION_BRIGHTNESS:
		name = "fod_calibration_brightness";
		break;
	case DISP_FEATURE_FOD_CALIBRATION_HBM:
		name = "fod_calibration_hbm";
		break;
	case DISP_FEATURE_FLAT_MODE:
		name = "flat_mode";
		break;
	case DISP_FEATURE_CRC:
		name = "crc";
		break;
	case DISP_FEATURE_DC:
		name = "dc_mode";
		break;
	case DISP_FEATURE_LOCAL_HBM:
		name = "local_hbm";
		break;
	case DISP_FEATURE_SENSOR_LUX:
		name = "sensor_lux";
		break;
	case DISP_FEATURE_LOW_BRIGHTNESS_FOD:
		name = "low_brightness_fod";
		break;
	case DISP_FEATURE_FP_STATUS:
		name = "fp_status";
		break;
	case DISP_FEATURE_FOLD_STATUS:
		name = "fold_status";
		break;
	case DISP_FEATURE_NATURE_FLAT_MODE:
		name = "nature_flat_mode";
		break;
	case DISP_FEATURE_SPR_RENDER:
		name = "spr_render";
		break;
	case DISP_FEATURE_AOD_TO_NORMAL:
		name = "aod_to_normal";
		break;
	case DISP_FEATURE_COLOR_INVERT:
		name = "color_invert";
		break;
	case DISP_FEATURE_DC_BACKLIGHT:
		name = "dc_backlight";
		break;
	case DISP_FEATURE_GIR:
		name = "gir";
		break;
	case DISP_FEATURE_DBI:
		name = "dbi";
		break;
	case DISP_FEATURE_DDIC_ROUND_CORNER:
		name = "ddic_round_corner";
		break;
	case DISP_FEATURE_HBM_BACKLIGHT:
		name = "hbm_backlight_level";
		break;
	case DISP_FEATURE_BACKLIGHT:
		name = "backlight";
		break;
	case DISP_FEATURE_BRIGHTNESS:
		name = "brightness";
		break;
	case DISP_FEATURE_LCD_HBM:
		name = "lcd_hbm";
		break;
	case DISP_FEATURE_DOZE_STATE:
		name = "doze_state";
		break;
	case DISP_FEATURE_PEAK_HDR_MODE:
		name = "peak_hdr_mode";
		break;
	case DISP_FEATURE_CABC:
		name = "cabc";
		break;
	case DISP_FEATURE_BIST_MODE:
		name = "bist_mode";
		break;
	case DISP_FEATURE_BIST_MODE_COLOR:
		name = "bist_mode_color";
		break;
	case DISP_FEATURE_ROUND_MODE:
		name = "round_mode";
		break;
	case DISP_FEATURE_GAMUT:
		name = "gamut";
		break;
	case DISP_FEATURE_COLORMODE_NOTIFY:
		name = "colormode_notify";
		break;
	case DISP_FEATURE_DOLBY_STATUS:
		name = "dolby_status";
		break;
	case DISP_FEATURE_FULLSCREEN_AOD_STATUS:
		name = "fullscreen_aod_status";
		break;
	case DISP_FEATURE_APL_DIMMING:
		name = "apl_dimming";
		break;
	case DISP_FEATURE_REPAINT_STATUS:
		name = "repaint status";
		break;
	case DISP_FEATURE_VIDLE:
		name = "vidle";
		break;
	case DISP_FEATURE_LAYER_HAS_AOD:
		name = "layer_has_aod";
		break;
	case DISP_FEATURE_EARLY_SCREEN_STATUS:
		name = "early_screen_status";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline const char *get_lhbm_value_name(__u32 lhbm_value)
{
	const char *name;

	switch (lhbm_value) {
	case LHBM_TARGET_BRIGHTNESS_OFF_FINGER_UP:
		name = "LHBM_OFF_FINGER_UP";
		break;
	case LHBM_TARGET_BRIGHTNESS_OFF_AUTH_STOP:
		name = "LHBM_OFF_AUTH_STOP";
		break;
	case LHBM_TARGET_BRIGHTNESS_WHITE_1000NIT:
		name = "LHBM_ON_WHITE_1000NIT";
		break;
	case LHBM_TARGET_BRIGHTNESS_WHITE_110NIT:
		name = "LHBM_ON_WHITE_110NIT";
		break;
	case LHBM_TARGET_BRIGHTNESS_GREEN_500NIT:
		name = "LHBM_ON_GREEN_500NIT";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline const char *get_ddic_mode_name(__u32 ddic_mode)
{
	const char *name;

	switch (ddic_mode) {
	case DDIC_MODE_NORMAL:
		name = "normal";
		break;
	case DDIC_MODE_IDLE:
		name = "idle";
		break;
	case DDIC_MODE_AUTO:
		name = "auto";
		break;
	case DDIC_MODE_QSYNC:
		name = "qsync";
		break;
	case DDIC_MODE_DIFF:
		name = "diff";
		break;
	case DDIC_MODE_TEST:
		name = "test";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline int is_support_disp_count_info_type(__u32 count_info_type)
{
	return (count_info_type < DISP_COUNT_INFO_MAX) ? 1 : 0;
}

static inline const char *get_disp_count_info_type_name(__u32 count_info_type)
{
	const char *name;

	switch (count_info_type) {
	case DISP_COUNT_INFO_POWERSTATUS:
		name = "power_status";
		break;
	case DISP_COUNT_INFO_SYSTEM_BUILD_VERSION:
		name = "system_build_version";
		break;
	case DISP_COUNT_INFO_FRAME_DROP_COUNT:
		name = "frame_drop_count";
		break;
	case DISP_COUNT_INFO_SWITCH_KERNEL_FUNCTION_TIMER:
		name = "swith_function_timer";
		break;
	case DISP_COUNT_INFO_TPIDLE_COUNT:
		name = "tpidle_count";
		break;
	case DISP_COUNT_INFO_DBI_CURR_TIME_COUNT:
		name = "dbi_curr_time_count";
		break;
	case DISP_COUNT_INFO_DBI_RATIO_COUNT:
		name = "dbi_ratio_count";
		break;
	default:
		name = "Unknown count info type";
		break;
	}
	return name;
}

#else
static inline int isSupportDispId(__u32 disp_id)
{
	return (disp_id < MI_DISP_MAX) ? 1 : 0;
}

static inline const char *getDispIdName(__u32 disp_id)
{
	const char *name;

	switch (disp_id) {
	case MI_DISP_PRIMARY:
		name = "primary";
		break;
	case MI_DISP_SECONDARY:
		name = "secondary";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline int isSupportDozeBrightness(__u32 doze_brightness)
{
	return (doze_brightness < DOZE_BRIGHTNESS_MAX) ? 1 : 0;
}

static inline int isAodBrightness(__u32 doze_brightness)
{
	return (doze_brightness == DOZE_BRIGHTNESS_HBM ||
		doze_brightness == DOZE_BRIGHTNESS_LBM) ? 1 : 0;
}

static inline const char *getDozeBrightnessName(__u32 doze_brightness)
{
	const char *name;

	switch (doze_brightness) {
	case DOZE_TO_NORMAL:
		name = "doze_to_normal";
		break;
	case DOZE_BRIGHTNESS_HBM:
		name = "doze_brightness_high";
		break;
	case DOZE_BRIGHTNESS_LBM:
		name = "doze_brightness_low";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline int isSupportLcdHbmLevel(__u32 lcd_hbm_level)
{
	return (lcd_hbm_level < LCD_HBM_MAX) ? 1 : 0;
}

static inline int isSupportDispEventType(__u32 event_type)
{
	return (event_type < MI_DISP_EVENT_MAX) ? 1 : 0;
}

static inline const char *getDispEventTypeName(__u32 event_type)
{
	const char *name;

	switch (event_type) {
	case MI_DISP_EVENT_POWER:
		name = "Power";
		break;
	case MI_DISP_EVENT_BACKLIGHT:
		name = "Backlight";
		break;
	case MI_DISP_EVENT_FOD:
		name = "Fod";
		break;
	case MI_DISP_EVENT_DOZE:
		name = "Doze";
		break;
	case MI_DISP_EVENT_FPS:
		name = "Fps";
		break;
	case MI_DISP_EVENT_BRIGHTNESS_CLONE:
		name = "Brightness_clone";
		break;
	case MI_DISP_EVENT_51_BRIGHTNESS:
		name = "51_brightness";
		break;
	case MI_DISP_EVENT_HBM:
		name = "HBM";
		break;
	case MI_DISP_EVENT_DC:
		name = "DC";
		break;
	case MI_DISP_EVENT_PANEL_DEAD:
		name = "panel_dead";
		break;
	case MI_DISP_EVENT_PANEL_EVENT:
		name = "panel_event";
		break;
	case MI_DISP_EVENT_DDIC_RESOLUTION:
		name = "ddic_resolution";
		break;
	case MI_DISP_EVENT_FLAT_MODE:
		name = "flat_mode";
		break;
	case MI_DISP_EVENT_FP:
		name = "fp_status";
		break;
	case MI_DISP_EVENT_LOCAL_HBM_VALUE:
		name = "local_hbm_value";
		break;
	case MI_DISP_EVENT_FULLSCREEN_AOD:
		name = "fullscreen_aod";
		break;
	case MI_DISP_EVENT_MQS_COMMON_LOG_CAPTURE:
		name = "mqs_common_log_capture";
		break;
	case MI_DISP_EVENT_DP_IN:
		name = "dp_in";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline int isSupportDispFeatureId(__u32 feature_id)
{
	return (feature_id < DISP_FEATURE_MAX) ? 1 : 0;
}

static inline const char *getLocalHbmStateName(int state)
{
	const char *name;

	switch (state) {
	case LOCAL_HBM_OFF_TO_NORMAL:
		name = "[lhbm off to nomal]";
		break;
	case LOCAL_HBM_NORMAL_WHITE_1000NIT:
		name = "[lhbm normal white 1000nit]";
		break;
	case LOCAL_HBM_NORMAL_WHITE_750NIT:
		name = "[lhbm normal white 750nit]";
		break;
	case LOCAL_HBM_NORMAL_WHITE_500NIT:
		name = "[lhbm normal white 500nit]";
		break;
	case LOCAL_HBM_NORMAL_WHITE_110NIT:
		name = "[lhbm normal white 110nit]";
		break;
	case LOCAL_HBM_NORMAL_GREEN_500NIT:
		name = "[lhbm normal green 500nit]";
		break;
	case LOCAL_HBM_HLPM_WHITE_1000NIT:
		name = "[lhbm H-doze to white 1000nit]";
		break;
	case LOCAL_HBM_HLPM_WHITE_110NIT:
		name = "[lhbm H-doze to white 110nit]";
		break;
	case LOCAL_HBM_OFF_TO_HLPM:
		name = "[lhbm off to H-doze]";
		break;
	case LOCAL_HBM_OFF_TO_LLPM:
		name = "[lhbm off to L-doze]";
		break;
	case LOCAL_HBM_OFF_TO_NORMAL_BACKLIGHT:
		name = "[lhbm off to nomal backlight]";
		break;
	case LOCAL_HBM_OFF_TO_NORMAL_BACKLIGHT_RESTORE:
		name = "[lhbm off to nomal backlight restore]";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline const char *getFingerprintStatusName(int status)
{
	const char *name;

	switch (status) {
	case FINGERPRINT_NONE:
		name = "none";
		break;
	case ENROLL_START:
		name = "enroll_start";
		break;
	case ENROLL_STOP:
		name = "enroll_stop";
		break;
	case AUTH_START:
		name = "authenticate_start";
		break;
	case AUTH_STOP:
		name = "authenticate_stop";
		break;
	case HEART_RATE_START:
		name = "heart_rate_start";
		break;
	case HEART_RATE_STOP:
		name = "heart_rate_stop";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline const char *getDispFeatureIdName(__u32 feature_id)
{
	const char *name;

	switch (feature_id) {
	case DISP_FEATURE_DIMMING:
		name = "dimming";
		break;
	case DISP_FEATURE_HBM:
		name = "hbm";
		break;
	case DISP_FEATURE_HBM_FOD:
		name = "hbm_fod";
		break;
	case DISP_FEATURE_DOZE_BRIGHTNESS:
		name = "doze_brightness";
		break;
	case DISP_FEATURE_FOD_CALIBRATION_BRIGHTNESS:
		name = "fod_calibration_brightness";
		break;
	case DISP_FEATURE_FOD_CALIBRATION_HBM:
		name = "fod_calibration_hbm";
		break;
	case DISP_FEATURE_FLAT_MODE:
		name = "flat_mode";
		break;
	case DISP_FEATURE_CRC:
		name = "crc";
		break;
	case DISP_FEATURE_DC:
		name = "dc_mode";
		break;
	case DISP_FEATURE_LOCAL_HBM:
		name = "local_hbm";
		break;
	case DISP_FEATURE_SENSOR_LUX:
		name = "sensor_lux";
		break;
	case DISP_FEATURE_LOW_BRIGHTNESS_FOD:
		name = "low_brightness_fod";
		break;
	case DISP_FEATURE_FP_STATUS:
		name = "fp_status";
		break;
	case DISP_FEATURE_FOLD_STATUS:
		name = "fold_status";
		break;
	case DISP_FEATURE_NATURE_FLAT_MODE:
		name = "nature_flat_mode";
		break;
	case DISP_FEATURE_SPR_RENDER:
		name = "spr_render";
		break;
	case DISP_FEATURE_AOD_TO_NORMAL:
		name = "aod_to_normal";
		break;
	case DISP_FEATURE_COLOR_INVERT:
		name = "color_invert";
		break;
	case DISP_FEATURE_DC_BACKLIGHT:
		name = "dc_backlight";
		break;
	case DISP_FEATURE_GIR:
		name = "gir";
		break;
	case DISP_FEATURE_DBI:
		name = "dbi";
		break;
	case DISP_FEATURE_DDIC_ROUND_CORNER:
		name = "ddic_round_corner";
		break;
	case DISP_FEATURE_HBM_BACKLIGHT:
		name = "hbm_backlight_level";
		break;
	case DISP_FEATURE_BACKLIGHT:
		name = "backlight";
		break;
	case DISP_FEATURE_BRIGHTNESS:
		name = "brightness";
		break;
	case DISP_FEATURE_LCD_HBM:
		name = "lcd_hbm";
		break;
	case DISP_FEATURE_DOZE_STATE:
		name = "doze_state";
		break;
	case DISP_FEATURE_PEAK_HDR_MODE:
		name = "peak_hdr_mode";
		break;
	case DISP_FEATURE_CABC:
		name = "cabc";
		break;
	case DISP_FEATURE_BIST_MODE:
		name = "bist_mode";
		break;
	case DISP_FEATURE_BIST_MODE_COLOR:
		name = "bist_mode_color";
		break;
	case DISP_FEATURE_ROUND_MODE:
		name = "round_mode";
		break;
	case DISP_FEATURE_GAMUT:
		name = "gamut";
		break;
	case DISP_FEATURE_COLORMODE_NOTIFY:
		name = "colormode_notify";
		break;
	case DISP_FEATURE_DOLBY_STATUS:
		name = "dolby_status";
		break;
	case DISP_FEATURE_FULLSCREEN_AOD_STATUS:
		name = "fullscreen_aod_status";
		break;
	case DISP_FEATURE_APL_DIMMING:
		name = "apl_dimming";
		break;
	case DISP_FEATURE_REPAINT_STATUS:
		name = "repaint status";
		break;
	case DISP_FEATURE_VIDLE:
		name = "vidle";
		break;
	case DISP_FEATURE_LAYER_HAS_AOD:
		name = "layer_has_aod";
		break;
	case DISP_FEATURE_EARLY_SCREEN_STATUS:
		name = "early_screen_status";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline const char *getLhbmValueName(__u32 lhbm_value)
{
	const char *name;

	switch (lhbm_value) {
	case LHBM_TARGET_BRIGHTNESS_OFF_FINGER_UP:
		name = "LHBM_OFF_FINGER_UP";
		break;
	case LHBM_TARGET_BRIGHTNESS_OFF_AUTH_STOP:
		name = "LHBM_OFF_AUTH_STOP";
		break;
	case LHBM_TARGET_BRIGHTNESS_WHITE_1000NIT:
		name = "LHBM_ON_WHITE_1000NIT";
		break;
	case LHBM_TARGET_BRIGHTNESS_WHITE_110NIT:
		name = "LHBM_ON_WHITE_110NIT";
		break;
	case LHBM_TARGET_BRIGHTNESS_GREEN_500NIT:
		name = "LHBM_ON_GREEN_500NIT";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline const char *getDdicModeName(__u32 ddic_mode)
{
	const char *name;

	switch (ddic_mode) {
	case DDIC_MODE_NORMAL:
		name = "normal";
		break;
	case DDIC_MODE_IDLE:
		name = "idle";
		break;
	case DDIC_MODE_AUTO:
		name = "auto";
		break;
	case DDIC_MODE_QSYNC:
		name = "qsync";
		break;
	case DDIC_MODE_DIFF:
		name = "diff";
		break;
	case DDIC_MODE_TEST:
		name = "test";
		break;
	default:
		name = "Unknown";
		break;
	}
	return name;
}

static inline int isSupportDispCountInfoType(__u32 count_info_type)
{
	return (count_info_type < DISP_COUNT_INFO_MAX) ? 1 : 0;
}

static inline const char *getDispCountInfoTypeName(__u32 count_info_type)
{
	const char *name;

	switch (count_info_type) {
	case DISP_COUNT_INFO_POWERSTATUS:
		name = "power_status";
		break;
	case DISP_COUNT_INFO_SYSTEM_BUILD_VERSION:
		name = "system_build_version";
		break;
	case DISP_COUNT_INFO_FRAME_DROP_COUNT:
		name = "frame_drop_count";
		break;
	case DISP_COUNT_INFO_SWITCH_KERNEL_FUNCTION_TIMER:
		name = "swith_function_timer";
		break;
	case DISP_COUNT_INFO_TPIDLE_COUNT:
		name = "tpidle_count";
		break;
	case DISP_COUNT_INFO_DBI_CURR_TIME_COUNT:
		name = "dbi_curr_time_count";
		break;
	case DISP_COUNT_INFO_DBI_RATIO_COUNT:
		name = "dbi_ratio_count";
		break;
	default:
		name = "Unknown count info type";
		break;
	}
	return name;
}

#endif

#define MI_DISP_FLAG_BLOCK     0x0000
#define MI_DISP_FLAG_NONBLOCK  0x0001

#define MI_DISP_FEATURE_VERSION_MAJOR 1
#define MI_DISP_FEATURE_VERSION_MINOR 0
#define MI_DISP_FEATURE_VERSION (((MI_DISP_FEATURE_VERSION_MAJOR & 0xFF) << 8) | \
		(MI_DISP_FEATURE_VERSION_MINOR & 0xFF))

#define MI_DISP_IOCTL_VERSION                  _IOR('D', 0x00, struct disp_version)
#define MI_DISP_IOCTL_SET_FEATURE             _IOWR('D', 0x01, struct disp_feature_req)
#define MI_DISP_IOCTL_SET_DOZE_BRIGHTNESS      _IOW('D', 0x02, struct disp_doze_brightness_req)
#define MI_DISP_IOCTL_GET_DOZE_BRIGHTNESS      _IOR('D', 0x03, struct disp_doze_brightness_req)
#define MI_DISP_IOCTL_GET_PANEL_INFO          _IOWR('D', 0x04, struct disp_panel_info)
#define MI_DISP_IOCTL_GET_WP_INFO             _IOWR('D', 0x05, struct disp_wp_info)
#define MI_DISP_IOCTL_GET_FPS                  _IOR('D', 0x06, struct disp_fps_info)
#define MI_DISP_IOCTL_REGISTER_EVENT           _IOW('D', 0x07, struct disp_event_req)
#define MI_DISP_IOCTL_DEREGISTER_EVENT         _IOW('D', 0x08, struct disp_event_req)
#define MI_DISP_IOCTL_WRITE_DSI_CMD            _IOW('D', 0x09, struct disp_dsi_cmd_req)
#define MI_DISP_IOCTL_READ_DSI_CMD            _IOWR('D', 0x0A, struct disp_dsi_cmd_req)
#define MI_DISP_IOCTL_GET_BRIGHTNESS           _IOR('D', 0x0B, struct disp_brightness_req)
#define MI_DISP_IOCTL_SET_BRIGHTNESS           _IOW('D', 0x0C, struct disp_brightness_req)
#define MI_DISP_IOCTL_SET_COUNT_INFO          _IOWR('D', 0x0D, struct disp_count_info_req)
#define MI_DISP_IOCTL_SET_LOCAL_HBM            _IOW('D', 0x0E, struct disp_local_hbm_req)
#define MI_DISP_IOCTL_GET_FEATURE             _IOWR('D', 0x0F, struct disp_feature_req)
#define MI_DISP_IOCTL_SET_FP_UNLOCK_STATE     _IOWR('D', 0x10, struct disp_fingerprint_unlock_state)
#define MI_DISP_IOCTL_GET_ROUND_CORNER        _IOR('D', 0x11, struct disp_round_corner_req)
#define MI_DISP_IOCTL_SET_DP_IN_STATE         _IOWR('D', 0x12, struct disp_dp_in_state)

#if defined(__cplusplus)
}
#endif

#endif /* MI_DISP_H */
