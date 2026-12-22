// SPDX-License-Identifier: GPL-2.0-only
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

#include <linux/types.h>
#include <linux/workqueue.h>
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#include "dsi_common.h"
#include "dsi_panel.h"
#include "dsi_display.h"
#include "dsi_power.h"
#include "dsi_cmd_send.h"
#include "dpu_idle_helper.h"

#if defined(CONFIG_XRING_DPU_DSI_VIDEO_BTA)

enum video_read_back_state {
	VIDEO_READ_BACK_SEND_NONE = 0,
	VIDEO_READ_BACK_SENDING,
};

/**
 * struct dsi_video_read_back - Structure for DSI video read back (Bus Turn-Around) control
 * @display: Pointer to the DSI display structure
 * @video_bta_en: Flag indicating if video read back is enabled
 * @video_bta_state: Atomic state of video read back operation
 * @frm_mismatch: Flag indicating frame mismatch status
 * @vst_time: Timestamp for vertical sync time
 * @video_read_back_work: Work structure for read back handling
 * @video_read_back_work: Workqueue for read back operations
 */
struct dsi_video_read_back {
	struct dsi_display *display;
	bool video_bta_en;

	atomic_t dsi_timing_vact_st;
	atomic_t dsi_timing_eof;
	atomic_t read_back_state;
	atomic_t dsi_timing_vsync;

	bool frm_mismatch;
	u64 vst_time;
	u64 vsy_time;
	u64 eof_time;

	wait_queue_head_t read_back_waitqueue;
};

static int dsi_video_read_back_debugfs_open(struct inode *inode, struct file *file)
{
	return single_open(file, NULL, inode->i_private);
}

static ssize_t dsi_video_read_back_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_display *display = s->private;
	int ret = 0;
	u8 *buf;

	struct dsi_cmd_set cmd_set = {0};
	struct dsi_cmd_desc cmd_desc = {0};
	u8 rx_buf[READ_BACK_BUFFER_SIZE] = {0};
	u8 payload[1] = {0x0A};
	u8 rx_len = 0;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = sscanf(buf, "%hhu,%hhu\n", payload, &rx_len);
	if (ret != 2) {
		DSI_ERROR("failed to get input params, example: echo 1 > video_read_back\n");
		return -EINVAL;
	}

	cmd_set.cmd_state = DSI_CMD_SET_STATE_HS;
	cmd_set.type = DSI_CMD_SET_COMMON;
	cmd_set.num_infos = 0;
	cmd_set.num_cmds = 1;
	cmd_set.port_index = DSI_PORT_MAX;
	cmd_set.cmds = &cmd_desc;
	cmd_set.payload_size  = 1;
	cmd_desc.msg.channel  = 0;
	cmd_desc.msg.flags    = MIPI_DSI_MSG_USE_LPM;
	cmd_desc.msg.tx_len   = 1;
	cmd_desc.msg.tx_buf   = payload;
	cmd_desc.msg.rx_len   = rx_len;
	cmd_desc.msg.rx_buf   = rx_buf;
	cmd_desc.msg.type     = 0x14;
	cmd_desc.post_wait_us = 0;

	dsi_panel_lock(display->panel);
	if (!dsi_panel_initialized(display->panel)) {
		DSI_INFO("panel is not initialized\n");
		dsi_panel_unlock(display->panel);
		return count;
	}

	ret = dsi_cmd_set_send(display, DSI_CMD_SET_COMMON, &cmd_set, USE_CPU);
	if (!ret) {
		for (int i = 0; i < cmd_desc.msg.rx_len; i++)
			DSI_INFO("panel reg 0x%x: 0x%x\n", payload[0],
					((uint8_t *)cmd_desc.msg.rx_buf)[i]);
	}

	dsi_panel_unlock(display->panel);

	return count;
}

static const struct file_operations dsi_video_rback_debugfs_fops = {
	.open          = dsi_video_read_back_debugfs_open,
	.write         = dsi_video_read_back_debugfs_write,
	.release       = single_release,
};

static void dsi_panel_timing_info_dump(struct seq_file *s, struct dsi_panel_timing *timing)
{
	seq_printf(s, "Frame Rate:%d\n", timing->framerate);
	seq_printf(s, "Hact:%d\n", timing->hdisplay);
	seq_printf(s, "Vact:%d\n", timing->vdisplay);
	seq_printf(s, "HPW:%d\n", timing->hpw);
	seq_printf(s, "HFP:%d\n", timing->hfp);
	seq_printf(s, "HBP:%d\n", timing->hbp);
	seq_printf(s, "H Skew:%d\n", timing->h_skew);
	seq_printf(s, "VPW:%d\n", timing->vpw);
	seq_printf(s, "VFP:%d\n", timing->vfp);
	seq_printf(s, "ETX_VFP:%d\n", timing->ext_vfp);
	seq_printf(s, "VBP:%d\n", timing->vbp);
}

static int dsi_tmg_hsync_mask_debugfs_read(struct seq_file *s, void *unused)
{
	struct dsi_display *display = s->private;
	struct dsi_tmg_cfg *tmg_cfg = &display->tmg_cfg;
	struct dsi_video_read_back *video_read_back;
	struct dsi_panel_info *panel_info;
	struct dsi_panel *panel;

	video_read_back = display->video_read_back;

	panel = display->panel;
	if (!panel) {
		DSI_ERROR("panel is NULL\n");
		return 0;
	}

	panel_info = &panel->panel_info;
	if (!panel_info) {
		DSI_ERROR("panel info is NULL\n");
		return 0;
	}

	if (!panel_info->current_mode) {
		DSI_ERROR("current mode is NULL\n");
		return 0;
	}

	dsi_panel_timing_info_dump(s, panel_info->current_mode->cur_timing);

	seq_printf(s, "\nread_back_state:%d, vsync:%d, vact_st:%d, eof:%d\n",
		atomic_read(&video_read_back->read_back_state),
		atomic_read(&video_read_back->dsi_timing_vsync),
		atomic_read(&video_read_back->dsi_timing_vact_st),
		atomic_read(&video_read_back->dsi_timing_eof));

	seq_printf(s, "\vsync: %12lld, vactive_st: %12lld, eof: %12lld\n",
			video_read_back->vsy_time, video_read_back->vst_time, video_read_back->eof_time);

	seq_printf(s, "\nipi_hsync_mask_start: %d, ipi_hsync_mask_num: %d\n",
			tmg_cfg->ipi_hs_mask.mask_start,
			tmg_cfg->ipi_hs_mask.mask_num);

	return 0;
}

static int dsi_tmg_hsync_mask_debugfs_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_tmg_hsync_mask_debugfs_read, inode->i_private);
}

static ssize_t dsi_tmg_hsync_mask_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_display *display = s->private;
	u32 hsync_mask_set = 0;
	int ret = 0;
	u8 *buf;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = sscanf(buf, "%u\n", &hsync_mask_set);
	if (ret != 1) {
		DSI_ERROR("failed to get input params, example: echo 1 > hsync_mask_set\n");
		return -EINVAL;
	}

	dsi_panel_lock(display->panel);
	if (!dsi_panel_initialized(display->panel)) {
		DSI_INFO("panel is not initialized\n");
		dsi_panel_unlock(display->panel);
		return count;
	}

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_VIDEO_READ_BACK, false);
	ret = dsi_video_read_back_prepare(display);
	if (ret)
		DSI_WARN("failed to prepare video read back\n");

	dsi_video_read_back_unprepare(display);

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_VIDEO_READ_BACK, true);
	dsi_panel_unlock(display->panel);

	return count;
}

static const struct file_operations dsi_tmg_hsync_mask_debugfs_fops = {
	.open          = dsi_tmg_hsync_mask_debugfs_open,
	.read          = seq_read,
	.write         = dsi_tmg_hsync_mask_debugfs_write,
	.release       = single_release,
};

int dsi_video_read_back_debugfs_create(struct dsi_display *display, struct dentry *root)
{
	int ret = 0;
	struct dentry *file;

	file = debugfs_create_file("video_read_back", 0200,
			root, display, &dsi_video_rback_debugfs_fops);
	if (!file) {
		DSI_ERROR("failed to create video_read_back\n");
		ret = PTR_ERR(file);
		goto err;
	}

	file = debugfs_create_file("tmg_hsync_mask", 0600,
			root, display, &dsi_tmg_hsync_mask_debugfs_fops);
	if (!file) {
		DSI_ERROR("failed to create video_read_back\n");
		ret = PTR_ERR(file);
	}

err:
	return ret;
}

static inline bool dsi_video_bta_support(struct dsi_display *display)
{
	if (display && display->video_read_back &&
			display->video_read_back->video_bta_en && display->tmg_cfg.tmg_mode == DSI_VIDEO_MODE)
		return true;

	return false;
}

static bool dsi_video_hsync_mask_check(struct dsi_display *display)
{
	struct dsi_tmg_cfg *tmg_cfg = &display->tmg_cfg;
	struct dsi_tmg *tmg;
	uint32_t mask_start;
	int i;

	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		mask_start = dsi_tmg_ipi_hsync_get(tmg);
		if (mask_start != tmg_cfg->ipi_hs_mask.mask_start) {
			DSI_INFO("tmg-%d ipi hsync %d is not matched\n", i, mask_start);
			return false;
		}
	}

	DSI_DEBUG("hsync_mask_start: %d, hsync_mask_num: %d, get mask_start = %d\n",
			tmg_cfg->ipi_hs_mask.mask_start, tmg_cfg->ipi_hs_mask.mask_num, mask_start);

	return true;
}

int dsi_video_read_back_prepare(struct dsi_display *display)
{
	struct dsi_video_read_back *video_read_back;
	uint32_t wait_timeout;
	struct dsi_ctrl *ctrl;
	struct dsi_tmg *tmg;
	int ret = 0;
	int i;

	if (!dsi_video_bta_support(display)) {
		DSI_WARN("is not video panel or not support bta\n");
		return -EPERM;
	}

	video_read_back = display->video_read_back;

	display_frame_timeout_get(display, &wait_timeout);
	if (g_frame_timeout_ms)
		wait_timeout = g_frame_timeout_ms * 2;

	if (atomic_read(&video_read_back->read_back_state) == VIDEO_READ_BACK_SENDING) {
		DSI_WARN("video read back is already sending\n");
		return -EPERM;
	}

	atomic_set(&video_read_back->read_back_state, VIDEO_READ_BACK_SENDING);
	ret = wait_event_interruptible_timeout(video_read_back->read_back_waitqueue,
			(atomic_read(&video_read_back->dsi_timing_vact_st) == 1),
			msecs_to_jiffies(wait_timeout));
	if (ret <= 0) {
		DSI_WARN("wait vact_st irq exceeds %dms, state %d\n",
				wait_timeout, atomic_read(&video_read_back->dsi_timing_vact_st));
		ret = -EPERM;
		goto err_reset_state;
	}

	if (!dsi_video_hsync_mask_check(display)) {
		DSI_WARN("hsync mask is invalid\n");
		ret = -EPERM;
		goto err_reset_state;
	}

	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		ret = dsi_tmg_ipi_hsync_mask(tmg, &display->tmg_cfg);
		if (ret) {
			DSI_ERROR("failed to set tmg-%d ipi hsync\n", i);
			ret = -EPERM;
			goto err_reset_state;
		}
	}

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ctrl->ctrl_hw.ops.dsi_mode_set(&ctrl->ctrl_hw.ctrl_blks, IPI_COMMAND_MODE);
	}

	if (atomic_read(&display->video_read_back->dsi_timing_eof) == 1) {
		DSI_WARN("hsync mask set exceed eof, pls try again\n");
		return -ETIMEDOUT;
	}

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ret = ctrl->ctrl_hw.ops.dsi_mode_wait(&ctrl->ctrl_hw.ctrl_blks, IPI_COMMAND_MODE, wait_timeout);
		if (ret) {
			DSI_ERROR("failed to wait dsi ctrl-%d command mode\n", i);
			return -ETIMEDOUT;
		}
	}

	return ret;

err_reset_state:
	atomic_set(&video_read_back->read_back_state, VIDEO_READ_BACK_SEND_NONE);
	return ret;
}

void dsi_video_read_back_unprepare(struct dsi_display *display)
{
	struct dsi_video_read_back *video_read_back;
	struct dsi_ctrl *ctrl;
	uint32_t wait_timeout;
	int ret;
	int i;

	video_read_back = display->video_read_back;

	display_frame_timeout_get(display, &wait_timeout);
	if (g_frame_timeout_ms)
		wait_timeout = g_frame_timeout_ms * 2;

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ctrl->ctrl_hw.ops.dsi_mode_set(&ctrl->ctrl_hw.ctrl_blks, IPI_VIDEO_MODE);
	}

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ret = ctrl->ctrl_hw.ops.dsi_mode_wait(&ctrl->ctrl_hw.ctrl_blks, IPI_VIDEO_MODE, wait_timeout);
		if (ret)
			DSI_ERROR("failed to update dsi ctrl-%d video mode\n", i);
	}

	atomic_set(&video_read_back->dsi_timing_vact_st, 0);
	atomic_set(&video_read_back->read_back_state, VIDEO_READ_BACK_SEND_NONE);
}

void dsi_video_read_back_vsync_irq_handler(struct dsi_encoder *encoder, int intr_id)
{
	struct dsi_video_read_back *video_read_back;
	struct dsi_display *display;

	display = encoder->display;
	video_read_back = display->video_read_back;

	if (!display || !video_read_back)
		return;

	if (!dsi_video_bta_support(display))
		return;

	atomic_set(&video_read_back->dsi_timing_eof, 0);
	atomic_set(&video_read_back->dsi_timing_vact_st, 0);
	atomic_set(&video_read_back->dsi_timing_vsync, 1);
	video_read_back->vsy_time = ktime_to_us(ktime_get());
}

void dsi_video_read_back_vact_st_irq_handler(struct dsi_encoder *encoder, int intr_id)
{
	struct dsi_video_read_back *video_read_back;
	struct dsi_display *display;

	display = encoder->display;
	video_read_back = display->video_read_back;

	if (!display || !video_read_back)
		return;

	if (!dsi_video_bta_support(display))
		return;

	if (atomic_read(&video_read_back->read_back_state) == VIDEO_READ_BACK_SENDING &&
			atomic_read(&video_read_back->dsi_timing_vact_st) == 0) {
		atomic_set(&video_read_back->dsi_timing_vact_st, 1);
		video_read_back->vst_time = ktime_to_us(ktime_get());
		wake_up(&video_read_back->read_back_waitqueue);
	}
}

void dsi_video_read_back_eof_irq_handler(struct dsi_encoder *encoder, int intr_id)
{
	struct dsi_video_read_back *video_read_back;
	struct dsi_display *display;

	display = encoder->display;
	video_read_back = display->video_read_back;

	if (!display || !video_read_back)
		return;

	if (!dsi_video_bta_support(display))
		return;

	if (atomic_read(&video_read_back->read_back_state) == VIDEO_READ_BACK_SENDING) {
		atomic_set(&video_read_back->dsi_timing_eof, 1);
		video_read_back->eof_time = ktime_to_us(ktime_get());
	}
}

void dsi_video_read_back_flush(struct dsi_video_read_back *video_read_back)
{
}

int dsi_video_read_back_init(struct dsi_display *display)
{
	struct dsi_video_read_back *video_read_back;
	int ret = 0;

	video_read_back = kzalloc(sizeof(*video_read_back), GFP_KERNEL);
	if (!video_read_back) {
		DSI_ERROR("failed to alloc video_read_back\n");
		ret = -ENOMEM;
		goto end;
	}

	if (!display || !display->panel)
		DSI_ERROR("failed to alloc panel\n");

	init_waitqueue_head(&video_read_back->read_back_waitqueue);
	video_read_back->video_bta_en = display->panel->panel_info.host_info.bta_en;
	atomic_set(&video_read_back->dsi_timing_eof, 0);
	atomic_set(&video_read_back->dsi_timing_vact_st, 0);
	video_read_back->display = display;
	display->video_read_back = video_read_back;

end:
	return ret;
}

void dsi_video_read_back_deinit(struct dsi_display *display)
{
	struct dsi_video_read_back *video_read_back;

	if (unlikely(!display))
		return;

	video_read_back = display->video_read_back;
	kfree(video_read_back);
	display->video_read_back = NULL;
}

#endif /* CONFIG_XRING_DPU_DSI_VIDEO_BTA */
