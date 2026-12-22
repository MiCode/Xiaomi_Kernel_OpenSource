/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DSI_DISPLAY_H_
#define _DSI_DISPLAY_H_

#include <linux/spinlock.h>
#include <drm/drm_atomic.h>

#include "dsi_common.h"
#include "dsi_panel.h"
#include "dsi_ctrl.h"
#include "dsi_phy.h"
#include "dsi_tmg.h"
#include "dsi_cmd_send.h"
#include "dsi_backlight.h"
#include <linux/version.h>

#define display_for_each_port(index, display) \
	for (index = 0; (index < display->port_count) &&\
			(index < DSI_PORT_MAX); index++)

#define display_for_each_active_port(index, display) \
	for (index = 0; (index < display->port_count) &&\
			(index < DSI_PORT_MAX); index++) \
		for_each_if(display->port[index].enabled == true)


enum dsi_ctrl_lp_cap {
	DSI_CTRL_LP_AUTOGATE_EN  = BIT(0),
	DSI_CTRL_LP_PHY_PCLK_DIS = BIT(1),
	DSI_CTRL_LP_DOZE_EN      = BIT(2),
	DSI_CTRL_LP_CAP_MAX,
};

/**
 * dsi_display_info  - the display info, only initialized once during driver
 * registration and can't be updated.
 * @dsc_en: is dsc enabled
 * @is_dual_port: is dual mipi panel
 * @dsi_id: indicate current used dsi-0 or dsi-1
 * @hdisplay: horizontal resolution
 * @vdisplay: vertical resolution
 * @tmg_mask: the mask of enabled timing engine
 * @pixel_clk_rate: the pixel_clk_rate
 * @ipi_pll_sel: the pixel clock mode : main or backup
 * @ctrl_mode: the dsi ctrl mode
 * @boot_up_profile: the dpu boot up profile level
 * @lowpower_ctrl: the panel low power caps, bits define see enum DPU_LP_CTRL
 * @idle_policy: bit mask of idle policy
 * @frame_power_mask: the panel supported frame power ctrl partition mask
 * @frame_power_max_refresh_rate: the max refresh rate enabling frame power ctrl
 * @hw_ulps_max_refresh_rate: max refresh rate of hw ulps
 */
struct dsi_display_info {
	bool dsc_en;
	bool spr_en;
	bool is_dual_port;
	u16 dsi_id;
	u16 hdisplay;
	u16 vdisplay;
	u16 width_mm;
	u16 height_mm;
	u32 tmg_mask;
	unsigned long pixel_clk_rate;
	u8 ipi_pll_sel;
	enum dsi_ctrl_mode ctrl_mode;

	u32 boot_up_profile;
	u32 lowpower_ctrl;
	u32 idle_policy;
	u32 idle_enter_time;
	u32 frame_power_mask;
	u32 frame_power_max_refresh_rate;
	u32 hw_ulps_max_refresh_rate;
	bool is_source_split;
	u32 deeplp11_fps_threshold;
};

/**
 * dsi_display_port  - dsi ctrl/phy information for the display
 * @ctrl: Handle to the DSI controller device.
 * @phy: Handle to the DSI PHY device.
 * @tmg: phandle of timing engine
 * @dsi_id: the hardware id of this port.
 * @enabled: the status of this port
 */
struct dsi_display_port {
	struct dsi_ctrl *ctrl;
	struct dsi_phy *phy;
	struct dsi_tmg *tmg;
	u32 dsi_id;
	bool enabled;
};

/**
 * dsi_display - the dsi display structure
 * @pdev: the dsi platform device
 * @connector: drm connector phandle
 * @tmg_cfg: the tmg config
 * @port: the port of display for single/dual MIPI
 * @port_count: number of dsi port
 * @is_te_tout: te tout irq come on
 * @host: mipi dsi host object
 * @panel: the hanle of dsi panel
 * @bl_device: backlight device pointer
 * @display_lock: mutex lock of display obejct
 * @display_type: indicate the display is primary or external
 * @display_info: display info for dpu
 * @dsi_panel_power_mgr: dsi panel power manager
 * @debugfs: the phandle of dsi debugfs
 * @esd_check_work: the delayed work of panel status reg read
 * @esd_te_completion: the completion for panel err irq
 * @esd_te_irq_enabled: te irq enabled
 * @esd_check_enabled: esd check enabled
 */
struct dsi_display {
	struct platform_device *pdev;
	struct drm_connector *connector;

	struct dsi_display_port port[DSI_PORT_MAX];
	struct dsi_tmg_cfg tmg_cfg;
	u32 port_count;
	u32 sel_mixer_id;

	bool is_te_tout;
	struct mipi_dsi_host host;
	struct dsi_panel *panel;

	enum dsi_display_type display_type;
	struct dsi_display_info display_info;
	struct mutex display_lock;

	struct dsi_panel_power_mgr *dsi_panel_power_mgr;
	struct dsi_mipi_dyn_freq *mipi_dyn_freq;
	struct dsi_esd *esd;
	struct dsi_cmd_send *cmd_send;
	struct dsi_cmd_mgr *cmd_mgr;
	struct dsi_video_read_back *video_read_back;
	struct dsi_backlight backlight;
#ifdef MI_DISPLAY_MODIFY
	bool need_exit_doze;
#endif

	struct deeplp11_state *deeplp11;
};

int dsi_display_ulps_ctrl(struct dsi_display *display,
		u8 ulps_enable, u8 transfer_type, s64 node_id);

int dsi_display_check_ulps_state(struct dsi_display *display, bool enter);

void dsi_display_force_refresh_event_notify(struct dsi_display *display);

void dsi_display_all_initialized_reset(void);

bool dsi_display_is_cmd_mode(struct dsi_display *display);
bool dsi_display_is_ipi_command_mode(struct dsi_display *display);

int dsi_connected_display_count_get(void);

/**
 * dsi_display_get - get dsi display pointer
 * @index: the index of dsi display
 *
 * Return: valid pointer on success, NULL on failure
 */
struct dsi_display *dsi_display_get(u8 index);

/**
 * dsi_panel_info_get - get panel info
 * @connector: pointer to drm connector
 *
 * Return: panel info pointer on success, error pointer on failure.
 */
struct dsi_panel_info *dsi_panel_info_get(
		struct drm_connector *connector);

/**
 * dsi_display_info_get - get displlay info
 * @connector: pointer to drm connector
 *
 * Return: display info pointer on success, error pointer on failure.
 */
struct dsi_display_info *dsi_display_info_get(
		struct drm_connector *connector);

/**
 * dsi_display_panel_timing_switch - send timing switch cmd set to panel
 * @display: pointer to dsi display
 *
 * Return 0 if the display has been successful enable, otherwise for failure.
 */
int dsi_display_panel_timing_switch(struct dsi_display *display);

/**
 * dsi_display_skipped_te_cnt_calculate - Calculate the skip te num
 * @src_fps: the base fps
 * @dest_fps: the target fps
 * @skip_te: the result
 *
 * Return 0 if the display has been successful enable, otherwise for failure.
 */
int dsi_display_skipped_te_cnt_calculate(u32 src_fps,
		u32 dest_fps, u32 *skip_te);

/**
 * dsi_display_front_porch_calculate - Calculate the new front porch.
 * Note that this function is only available when src_fps >= dest_fps.
 * @src_fps: the base fps
 * @dest_fps: the target fps
 * @src_total: the src total
 * @src_fp: the src front porch
 * @tgt_fp: the result tgt porch
 *
 * Return 0 if the display has been successful enable, otherwise for failure.
 */
int dsi_display_front_porch_calculate(u32 src_fps, u32 dest_fps,
		u32 src_total, u32 src_fp, u32 *tgt_fp);

/**
 * dsi_display_modes_get - get drm_display_mode from panel and probe it to drm
 * @connector: drm connector
 * @display: dsi display object pointer
 *
 * Returns the count of successful probed drm mode.
 */
int dsi_display_modes_get(struct drm_connector *connector,
		struct dsi_display *display);

/**
 * dsi_display_modes_put - release the mode resource
 * @display: dsi display object pointer
 */
void dsi_display_modes_put(struct dsi_display *display);

/**
 * dsi_display_mode_set - set current panel mode
 * @display: dsi display object pointer
 * @mode: the drm mode tobe setted
 * @adjusted_mode: the adjusted drm mode tobe setted
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_mode_set(struct dsi_display *display,
		struct drm_display_mode *mode,
		struct drm_display_mode *adjusted_mode);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
int dsi_display_mode_validate(struct dsi_display *display,
		struct drm_display_mode *mode);
#else
int dsi_display_mode_validate(struct dsi_display *display,
		const struct drm_display_mode *mode);
#endif

/**
 * dsi_display_ctrl_cfg_get - get dsi ctrl configuration from current panel mode
 * @display: dsi display object pointer
 * @ctrl_cfg: the output config
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_ctrl_cfg_get(struct dsi_display *display,
		struct dsi_ctrl_cfg *ctrl_cfg);

/**
 * dsi_display_phy_cfg_get - get dsi phy configuration from current panel mode
 * @display: dsi display object pointer
 * @phy_cfg: the output config
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_phy_cfg_get(struct dsi_display *display,
		struct dsi_phy_cfg *phy_cfg);

/**
 * dsi_display_tmg_cfg_init - get dsi tmg configuration from current panel mode
 * @display: dsi display object pointer
 * @tmg_cfg: the output config
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_tmg_cfg_init(struct dsi_display *display,
		struct dsi_tmg_cfg *tmg_cfg);

/**
 * dsi_display_tmg_cfg_update - update the tmg config of  timing engine
 * @display: dsi display object pointer
 * @transfer_type: USE_CPU or USE_CMDLIST.
 * @is_frame_update: tmg cfg for frame update
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_tmg_cfg_update(struct dsi_display *display,
		u8 transfer_type, bool is_frame_update);

/**
 * dsi_display_sleeping_out - set display sleeping out
 * @display: dsi display object pointer
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_sleeping_out(struct dsi_display *display);

int dsi_display_ctrl_mode_get(struct dsi_display *display,
		enum dsi_ctrl_mode *ctrl_mode);

enum {
	EXIT_ULPS = 0,
	ENTER_ULPS = 1,
};

/**
 * dsi_display_debug - dsi controller and cdphy debug interface
 * @ctrl: dsi ctrl phandle
 * @type: debug function select
 * @parm_cnt: parameters count
 * @parm: debug parameters
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_debug(struct dsi_display *display,
		enum dsi_debug type, u8 parm_cnt, u8 *parm);

/**
 * dsi_display_tmg_status_check - dump dsi tmg debug-v information
 * @crtc_state: drm crtc state
 *
 * Return: true on tmg abnormal
 */
bool dsi_display_tmg_status_check(struct drm_crtc_state *crtc_state);

/**
 * dsi_display_timestamp_get - get tmg hardware time stamp
 * @display: dsi display object pointer
 *
 * Return: time stamp.
 */
u64 dsi_display_timestamp_get(struct dsi_display *display);

/**
 * dsi_display_pu_area_update - set panel partial update area by dsi
 * @display: dsi display object pointer
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_pu_area_update(struct dsi_display *display);

/**
 * dsi_display_ctrl_init - init dsi display ctrl
 * @display: dsi display object pointer
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_ctrl_init(struct dsi_display *display);

/**
 * dsi_display_esd_te_no_detect - force TMG to NO_DETECT on panel dead
 * @display: dsi display object pointer
 *
 * Check panel_dead and DPU power state, force TMG TE detection to NO_DETECT
 * mode to avoid TE timeout during ESD recovery. Safe for power-on frames
 * (will skip if DPU is not powered on).
 */
void dsi_display_esd_te_no_detect(struct dsi_display *display);

/**
 * dsi_display_power_mode_process - update power mode setting to dsi and panel
 * @display: dsi display object pointer
 * @new_power_mode: new power mode
 *
 * Returns: 0 - success, else - failure
 */
int dsi_display_power_mode_process(struct dsi_display *display, uint32_t new_power_mode);

/**
 * get_dpu_power_mode_name - get power mode string
 * @power_mode: power mode
 *
 * Returns: name string
 */
char *get_dpu_power_mode_name(int power_mode);

/**
 * dsi_display_line_buf_level_cfg - set obuf level
 * @display: dsi display object pointer
 * @port_id：obuf id
 */
void dsi_display_line_buf_level_cfg(struct dsi_display *display, int port_id);

/**
 * dsi_display_obuf_init - set obuf en
 * @display: dsi display object pointer
 * @id：obuf id
 */
void dsi_display_obuf_init(struct dsi_display *display, int id);

/**
 * dsi_display_obuf_deinit - disable obuf
 * @display: dsi display object pointer
 * @id：obuf id
 */
void dsi_display_obuf_deinit(struct dsi_display *display, int id);

/**
 * dsi_display_tmg_init - init tmg
 *
 * @display: dsi display object pointer
 * Returns: 0 - success, else for failure
 */
int dsi_display_tmg_init(struct dsi_display *display);

/**
 * dsi_display_tmg_deinit - deinit tmg
 *
 * @display: dsi display object pointer
 * @update_obufen: update obfen config
 * Returns: 0 - success, else for failure
 */
int dsi_display_tmg_deinit(struct dsi_display *display, bool update_obufen);

/**
 * dsi_display_ctrl_mode_init - enable dsi
 *
 * @display: dsi display object pointer
 * Returns: 0 - success, else for failure
 */
int dsi_display_ctrl_mode_init(struct dsi_display *display);
int dsi_display_ctrl_deinit(struct dsi_display *display);

inline void dsi_display_lock(struct dsi_display *display);

inline void dsi_display_unlock(struct dsi_display *display);

static inline void display_frame_timeout_get(struct dsi_display *display,
		u32 *frame_timeout_ms)
{
	struct dsi_panel_mode *old_mode, *new_mode;

	if (!display || !display->panel) {
		DPU_ERROR("display or display->panel is null");
		return;
	}

	old_mode = display->panel->panel_info.old_mode;
	new_mode = display->panel->panel_info.current_mode;

	if (!old_mode || !new_mode) {
		DPU_ERROR("old_mode or new_mode is null");
		return;
	}

	*frame_timeout_ms =
			old_mode->frame_timeout_ms > new_mode->frame_timeout_ms ?
			old_mode->frame_timeout_ms : new_mode->frame_timeout_ms;
}

const char *dsi_display_type_name_get(struct dsi_display *display);

/**
 * dsi_display_cmd_flush - force flush cmd send use cpu
 *
 * @display: dsi display object pointer
 */
void dsi_display_cmd_flush(struct dsi_display *display);

/**
 * dsi_display_status_dump - dump dsi debug information
 * @crtc_state: drm crtc state
 */
void dsi_display_status_dump(struct drm_crtc_state *crtc_state);

/**
 * dsi_display_at_once_update - update at once config,
 * the at_once should triggerd after config ready.
 *
 * @display: dsi display object pointer
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_display_at_once_update(struct dsi_display *display);

void dsi_display_tmg_cfg_dump(struct dsi_tmg_cfg *tmg_cfg);

int dsi_display_finish(struct dsi_display *display);

static inline void display_frame_duration_get(struct dsi_display *display,
	u32 *frame_duration_ms)
{
	struct dsi_panel_mode *old_mode, *new_mode;

	old_mode = display->panel->panel_info.old_mode;
	new_mode = display->panel->panel_info.current_mode;

	*frame_duration_ms =
			old_mode->frame_duration_ms > new_mode->frame_duration_ms ?
			old_mode->frame_duration_ms : new_mode->frame_duration_ms;
}

#endif /* _DSI_DISPLAY_H_ */
