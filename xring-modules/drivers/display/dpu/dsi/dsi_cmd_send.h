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

#ifndef _DSI_CMD_SEND_H_
#define _DSI_CMD_SEND_H_

struct dpu_kms_module_param;
struct dsi_cmd_send;
struct dsi_cmd_mgr;
struct dsi_video_read_back;
struct dsi_encoder;

/**
 * Create debugfs interface for DSI command manager
 *
 * @param display Pointer to dsi_display structure containing display device info
 * @param root The root entry node for debugfs
 * @return 0 on success, error code on failure
 */
int dsi_cmd_mgr_debugfs_create(struct dsi_display *display, struct dentry *root);

/**
 * @brief Check if DSI command manager is enabled
 *
 * @param cmd_mgr Pointer to DSI command manager structure
 * @return true if command manager is enabled
 * @return false if command manager is disabled
 */
bool dsi_cmd_mgr_is_enabled(struct dsi_cmd_mgr *cmd_mgr);

/**
 * @brief Flush the command queue in DSI command manager
 *
 * This function sends all pending commands in the queue and clears it
 *
 * @param cmd_mgr Pointer to DSI command manager structure
 * @return int 0 on success, negative error code on failure
 */
int dsi_cmd_mgr_flush(struct dsi_cmd_mgr *cmd_mgr);

/**
 * @brief Reset the quota counter in DSI command manager
 *
 * This function resets the internal command quota counter to initial state,
 * typically called after flushing the command queue
 *
 * @param cmd_mgr Pointer to DSI command manager structure
 */
void dsi_cmd_mgr_quota_reset(struct dsi_cmd_mgr *cmd_mgr);

/**
 * Initialize DSI command manager
 *
 * @param display Pointer to dsi_display structure containing display device info
 * @return 0 on success, error code on failure
 *
 * Must be called before any other command manager operations
 */
int dsi_cmd_mgr_init(struct dsi_display *display);

/**
 * Deinitialize DSI command manager
 *
 * @param display Pointer to dsi_display structure containing display device info
 *
 * Must be called after all other command manager operations
 */
void dsi_cmd_mgr_deinit(struct dsi_display *display);

/**
 * enum dsi_cmd_lock_caller - identifies the code path acquiring the lock
 * @DSI_CMD_LOCK_CALLER_NONE:          sentinel, not locked
 * @DSI_CMD_LOCK_CALLER_CPU_CMD:       CPU command send path
 * @DSI_CMD_LOCK_CALLER_CMDLIST:       cmdlist frame commit path
 * @DSI_CMD_LOCK_CALLER_CTRL_MODE_INIT: modeset init path
 */
enum dsi_cmd_lock_caller {
	DSI_CMD_LOCK_CALLER_NONE = 0,
	DSI_CMD_LOCK_CALLER_CPU_CMD = 1,
	DSI_CMD_LOCK_CALLER_CMDLIST,
	DSI_CMD_LOCK_CALLER_CTRL_MODE_INIT,
	DSI_CMD_LOCK_CALLER_MIPI_FREQ,
};

/**
 * @brief Create DSI command send lock handle
 *
 * This function creates a lock handle associated with DSI command sending for synchronization control.
 *
 * @param cmd_send Pointer to dsi_cmd_send structure, representing the command sending object to be associated
 * @return struct dsi_cmd_lock_handle Returns pointer to newly created lock handle
 * @note handle must be destroyed by dsi_cmd_send_lock_destroy()
 */
struct dsi_cmd_lock_handle *dsi_cmd_send_lock_create(struct dsi_cmd_send *cmd_send);

/**
 * @brief Destroy DSI command send lock handle
 *
 * This function destroys the lock handle associated with DSI command sending for synchronization control.
 *
 * @param handle Pointer to dsi_cmd_lock_handle structure, representing the lock handle to be destroyed
 */
void dsi_cmd_send_lock_destroy(struct dsi_cmd_lock_handle *handle);

/**
 * @brief Lock MIPITX for sending DSI commands by cmdlist
 *
 * This function locks MIPITX before sending DSI commands by cmdlist to ensure atomicity.
 * Typically called before cmdlist begins to config DSI registers.
 *
 * @param param Pointer to DPU KMS module parameters, containing DSI related configuration
 *
 * @note Must be paired with unlock function call after use
 */
void dsi_cmd_send_lock_for_cmdlist(struct dpu_kms_module_param *param);

/**
 * @brief Unlock MIPITX for sending DSI commands by cmdlist
 *
 * This function unlocks MIPITX after sending DSI commands by cmdlist to ensure atomicity.
 * Typically called after cmdlist ends to config DSI registers.
 *
 * @param param Pointer to DPU KMS module parameters, containing DSI related configuration
 *
 * @note Must be paired with lock function call before use
 */
void dsi_cmd_send_unlock_for_cmdlist(struct dpu_kms_module_param *param);

/**
 * @brief Send DSI command set which input from debugfs
 *
 * @param cmd_send Pointer to dsi_cmd_send structure
 * @return bool Operation status
 * - true: some commands are sent
 * - false: there is no command to send
 */
bool dsi_cmd_set_send_debug(struct dsi_cmd_send *cmd_send);

/**
 * Create debug interface for sending DSI commands in debugfs
 *
 * @param display Pointer to DSI display structure
 * @param root The root directory node of debugfs
 * @return 0 on success, error code on failure
 */
int dsi_cmd_send_debugfs_create(struct dsi_display *display, struct dentry *root);

/**
 * Destroy debug interface for sending DSI commands in debugfs
 *
 * @param display Pointer to DSI display structure
 */
void dsi_cmd_send_debugfs_destroy(struct dsi_display *display);

/**
 * @brief Send DSI command set
 *
 * @param display Pointer to DSI display structure
 * @param type Command set type to send
 * @param cmd_set Pointer to DSI command set to send
 * @param transfer_type Type of transfer to send
 * @return int Execution result (0 for success, negative for error code)
 */
int dsi_cmd_set_send(struct dsi_display *display, enum dsi_cmd_set_type type,
		struct dsi_cmd_set *cmd_set, u8 transfer_type);

int dsi_cmd_send_lock(struct dsi_cmd_lock_handle *handle,
		enum dsi_cmd_lock_caller caller);
int dsi_cmd_send_unlock(struct dsi_cmd_lock_handle *handle);

/**
 * @brief Initialize the DSI command sending contex
 *
 * @param display Pointer to DSI display structure
 * @return int 0 on success, negative error code on failure
 */
int dsi_cmd_send_init(struct dsi_display *display);

/**
 * @brief Deinitializes the DSI command sending context
 *
 * @param display Pointer to the DSI display structure
 */
void dsi_cmd_send_deinit(struct dsi_display *display);

/**
 * @brief Append dsi command node to cmdlist
 *
 * @param connector Pointer to the DRM connector structure
 * @param frame_id Frame ID
 * @return int Execution result (0 for success, negative for error code)
 */
int dsi_cmd_cmdlist_node_append(struct drm_connector *connector, s64 frame_id);

/**
 * @brief Initialize the DSI command list node list
 *
 * @param cmd_send Pointer to dsi_cmd_send structure
 * @param crtc Pointer to the DRM CRTC structure
 */
void dsi_cmd_cmdlist_node_list_init(struct dsi_cmd_send *cmd_send,
		struct drm_crtc *crtc);

/**
 * @brief Deinitialize the DSI command list node list
 *
 * @param cmd_send Pointer to dsi_cmd_send structure
 */
void dsi_cmd_cmdlist_node_list_deinit(struct dsi_cmd_send *cmd_send);

#if defined(CONFIG_XRING_DPU_DSI_VIDEO_BTA)
/**
 * @brief Triggers a BTA (Bus Turn-Around) for video mode
 * @param encoder Pointer to the dsi_encoder structure
 * @param intr_id Id of interrupt to trigger
 */
inline void dsi_video_read_back_vsync_irq_handler(struct dsi_encoder *encoder, int intr_id);

/**
 * @brief Triggers a BTA (Bus Turn-Around) for video mode
 * @param encoder Pointer to the dsi_encoder structure
 * @param intr_id Id of interrupt to trigger
 */
inline void dsi_video_read_back_vact_st_irq_handler(struct dsi_encoder *encoder, int intr_id);

/**
 * @brief Triggers a BTA (Bus Turn-Around) for video mode
 * @param encoder Pointer to the dsi_encoder structure
 * @param intr_id Id of interrupt to trigger
 */
inline void dsi_video_read_back_eof_irq_handler(struct dsi_encoder *encoder, int intr_id);

/**
 * @brief Flushes the BTA (Bus Turn-Around) operation for video mode
 *
 * @param video_bta Pointer to the DSI video BTA structure
 */
void dsi_video_read_back_flush(struct dsi_video_read_back *video_read_back);

/**
 * @brief Initialize video read back for video mode DSI display
 *
 * @param display Pointer to the DSI display structure
 * @return int 0 on success, error code otherwise
 */
int dsi_video_read_back_init(struct dsi_display *display);

/**
 * @brief Deinitializes the video read back functionality for video mode DSI display
 *
 * @param display Pointer to the DSI display structure
 */
void dsi_video_read_back_deinit(struct dsi_display *display);

/**
 * @brief Create the debugfs functionality for video mode DSI display
 *
 * @param display Pointer to the DSI display structure
 */
int dsi_video_read_back_debugfs_create(struct dsi_display *display, struct dentry *root);

/**
 * @brief Prepare the read back functionality for video mode DSI display
 *
 * @param display Pointer to the DSI display structure
 */
int dsi_video_read_back_prepare(struct dsi_display *display);

/**
 * @brief Unprepare the read back functionality for video mode DSI display
 *
 * @param display Pointer to the DSI display structure
 */
void dsi_video_read_back_unprepare(struct dsi_display *display);

#else /* no defined(CONFIG_XRING_DPU_DSI_VIDEO_BTA) */

static inline void dsi_video_read_back_vsync_irq_handler(struct dsi_encoder *encoder, int intr_id)
{ }

static inline void dsi_video_read_back_vact_st_irq_handler(struct dsi_encoder *encoder, int intr_id)
{ }

static inline void dsi_video_read_back_eof_irq_handler(struct dsi_encoder *encoder, int intr_id)
{ }

static inline void dsi_video_read_back_flush(struct dsi_video_read_back *video_read_back)
{ }

static inline int dsi_video_read_back_init(struct dsi_display *display)
{
	return 0;
}

static inline void dsi_video_read_back_deinit(struct dsi_display *display)
{ }

static inline int dsi_video_read_back_prepare(struct dsi_display *display)
{
	DSI_INFO("not support video read back, return\n");
	return -EPERM;
}
static inline void dsi_video_read_back_unprepare(struct dsi_display *display)
{ }

static inline int dsi_video_read_back_debugfs_create(struct dsi_display *display,
		struct dentry *root)
{
	return 0;
}
#endif /* defined(CONFIG_XRING_DPU_DSI_VIDEO_BTA) */

#endif /* _DSI_CMD_SEND_H_ */
