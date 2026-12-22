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
#include <linux/debugfs.h>

#include "dsi_panel.h"
#include "dsi_mipi_freq.h"
#include "dpu_tui.h"
#include "dsi_display.h"
#include "dpu_hw_power_ops.h"
#include "dsi_connector.h"
#include "dpu_kms.h"
#include "dpu_idle_helper.h"
#include "dpu_hw_dvfs.h"
#include "dpu_core_perf.h"
#include "dsi_power.h"
#include "dsi_cmd_send.h"

#if defined(CONFIG_XRING_DPU_DSI_MIPI_FREQ)

void dsi_mipi_freq_ops_init(struct dsi_mipi_freq_ops *ops);

void dsi_mipi_freq_handler(struct dsi_display *display)
{
	struct dsi_mipi_dyn_freq *mipi_dyn_freq;

	mipi_dyn_freq = display->mipi_dyn_freq;
	if (!mipi_dyn_freq) {
		DPU_INFO("parameter is null\n");
		return;
	}

	if (mipi_dyn_freq->request_freq_id ==
			mipi_dyn_freq->current_freq_id) {
		DPU_INFO("frequency is same, no need change\n");
		return;
	}

	queue_work(mipi_dyn_freq->dyn_freq_workqueue, &mipi_dyn_freq->dyn_freq_work);
}

static bool dsi_mipi_freq_crtc_is_enable(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	struct dsi_display *display;
	struct drm_connector *connector;
	struct drm_crtc *crtc;

	display = mipi_dyn_freq->display;
	if (!display) {
		DPU_INFO("display is null\n");
		return false;
	}

	connector = display->connector;
	if (!connector || !connector->state) {
		DPU_INFO("connector is null\n");
		return false;
	}

	crtc = connector->state->crtc;
	if (!crtc) {
		DPU_INFO("crtc is null\n");
		return false;
	}

	if ((need_enable_crtc(crtc->state)) || (need_disable_crtc(crtc->state))) {
		DPU_INFO("no need in power on frame and pwoer off frame\n");
		return false;
	}

	return true;
}

static bool dsi_mipi_freq_is_active(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	struct drm_connector *connector;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_virt_pipeline *pipeline;
	struct dsi_display *display;
	struct drm_crtc *crtc;
	u32 pipe_id;

	if (!mipi_dyn_freq) {
		DPU_INFO("mipi_dyn_freq is null\n");
		return false;
	}

	display = mipi_dyn_freq->display;
	if (!display) {
		DPU_INFO("display is null\n");
		return false;
	}

	connector = display->connector;
	if (!connector || !connector->state) {
		DPU_INFO("connector is null\n");
		return false;
	}

	dpu_drm_dev = to_dpu_drm_dev(connector->dev);
	if (!dpu_drm_dev) {
		DPU_INFO("dpu_drm_dev is null\n");
		return false;
	}

	crtc = connector->state->crtc;
	if (!crtc) {
		DPU_INFO("crtc is null\n");
		return false;
	}

	if ((need_enable_crtc(crtc->state)) || (need_disable_crtc(crtc->state))) {
		DPU_INFO("no need in power on frame and pwoer off frame\n");
		return false;
	}

	pipe_id = drm_crtc_index(crtc);
	pipeline = &dpu_drm_dev->dpu_kms->virt_pipeline[pipe_id];
	if (!pipeline) {
		DPU_INFO("pipeline is null\n");
		return false;
	}

	if (!dsi_panel_initialized(display->panel)) {
		DSI_INFO("panel is not initialized\n");
		return false;
	}

	if (!is_dsi_powered_on(display->connector)) {
		DSI_INFO("dsi is powered off\n");
		return false;
	}

	return true;
}

static void dsi_mipi_freq_lock(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	struct drm_connector *connector;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_virt_pipeline *pipeline;
	struct dsi_display *display;
	struct drm_crtc *crtc;

	display = mipi_dyn_freq->display;
	connector = display->connector;

	dpu_drm_dev = to_dpu_drm_dev(connector->dev);
	crtc = connector->state->crtc;

	mipi_dyn_freq->pipe_id = drm_crtc_index(crtc);
	pipeline = &dpu_drm_dev->dpu_kms->virt_pipeline[mipi_dyn_freq->pipe_id];

	DPU_DEBUG("----- commit work: %llu -----\n", pipeline->commit_ctx.ctx_frame_no);
	mutex_lock(&pipeline->commit_ctx.commit_lock);
}

static void dsi_mipi_freq_unlock(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	struct drm_connector *connector;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_virt_pipeline *pipeline;
	struct dsi_display *display;
	struct drm_crtc *crtc;

	display = mipi_dyn_freq->display;
	connector = display->connector;
	dpu_drm_dev = to_dpu_drm_dev(connector->dev);
	crtc = connector->state->crtc;
	pipeline = &dpu_drm_dev->dpu_kms->virt_pipeline[mipi_dyn_freq->pipe_id];

	mutex_unlock(&pipeline->commit_ctx.commit_lock);
}

static void __maybe_unused dsi_mipi_freq_cmd_send_lock(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	struct dsi_display *display;
	int ret;

	display = mipi_dyn_freq->display;
	mipi_dyn_freq->lock = dsi_cmd_send_lock_create(display->cmd_send);

	if (!mipi_dyn_freq->lock) {
		DSI_ERROR("failed to create cmd send lock\n");
		return;
	}

	ret = dsi_cmd_send_lock(mipi_dyn_freq->lock, DSI_CMD_LOCK_CALLER_MIPI_FREQ);
	if (ret)
		DSI_WARN("failed to lock cmd send in disp_commit\n");

	DSI_DEBUG("lock cmd send in mipi dyn freq\n");
}

static void __maybe_unused dsi_mipi_freq_cmd_send_unlock(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	int ret;

	ret = dsi_cmd_send_unlock(mipi_dyn_freq->lock);
	if (ret)
		DSI_WARN("failed to unlock cmd send in disp_commit\n");

	dsi_cmd_send_lock_destroy(mipi_dyn_freq->lock);
	mipi_dyn_freq->lock = NULL;

	DSI_DEBUG("unlock cmd send in mipi dyn freq\n");
}

int dsi_mipi_freq_state_set(struct dsi_mipi_dyn_freq *mipi_dyn_freq,
		enum dsi_mipi_dyn_freq_state state)
{
	if (unlikely(!mipi_dyn_freq))
		return -EINVAL;
	atomic_set(&mipi_dyn_freq->dyn_freq_state, state);
	return 0;
}

static int dsi_mipi_freq_update(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	int ret = 0;

	DPU_INFO("update start\n");
	if (mipi_dyn_freq->ops.update)
		ret = mipi_dyn_freq->ops.update(mipi_dyn_freq);

	atomic_set(&mipi_dyn_freq->tmg_state, DSI_MIPI_DYN_FREQ_TMG_SUSPEND_NONE);
	DPU_INFO("update end\n");
	return ret;
}

static void dsi_mipi_freq_work(struct work_struct *dyn_freq_work)
{
	struct dsi_mipi_dyn_freq *mipi_dyn_freq;
	struct drm_connector *connector;
	struct dsi_display *display;
	int ret = 0;

	DSI_INFO("mipi dyn freq work start\n");

	if (!dyn_freq_work) {
		DSI_ERROR("invalid parameters\n");
		return;
	}

	mipi_dyn_freq = container_of(dyn_freq_work,
			struct dsi_mipi_dyn_freq, dyn_freq_work);

	display = mipi_dyn_freq->display;
	connector = display->connector;

	if (!mipi_dyn_freq->enable) {
		DSI_WARN("mipi dyn freq not enable\n");
		return;
	}

	if (dpu_get_tui_state()) {
		DSI_WARN("mipi dyn freq not support in tui\n");
		return;
	}

	if (!dsi_mipi_freq_is_active(mipi_dyn_freq)) {
		DSI_WARN("mipi dyn freq not on\n");
		return;
	}

	dsi_mipi_freq_lock(mipi_dyn_freq);

	ret = dsi_mipi_freq_crtc_is_enable(mipi_dyn_freq);
	if (!ret) {
		DSI_ERROR("crtc is not enable, ret = %d\n", ret);
		goto out;
	}

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_MIPI_FREQ, false);

	if (!need_restore_after_idle(connector->state->crtc, IDLE_RESTORE_P0)) {
		ret = dsi_mipi_freq_prepare(mipi_dyn_freq);
		if (ret) {
			DSI_ERROR("mipi freq request failed, ret = %d\n", ret);
			goto out;
		}

		ret = dsi_mipi_freq_wait(mipi_dyn_freq, DSI_MIPI_DYN_FREQ_TMG_SUSPEND_ENTER);
		if (ret) {
			DSI_ERROR("mipi freq wait suspend enter failed, ret = %d\n", ret);
			goto out;
		}
	}

	ret = dsi_mipi_freq_update(mipi_dyn_freq);
	if (ret) {
		DSI_ERROR("mipi freq update failed, ret = %d\n", ret);
		goto out;
	}

	if (!need_restore_after_idle(connector->state->crtc, IDLE_RESTORE_P0)) {
		ret = dsi_mipi_freq_wait(mipi_dyn_freq, DSI_MIPI_DYN_FREQ_TMG_SUSPEND_EXIT);
		if (ret) {
			DSI_ERROR("mipi freq wait suspend exit failed, ret = %d\n", ret);
			goto out;
		}
	}

	mipi_dyn_freq->current_freq_id = mipi_dyn_freq->request_freq_id;
out:
	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_MIPI_FREQ, true);
	atomic_set(&mipi_dyn_freq->tmg_state, DSI_MIPI_DYN_FREQ_TMG_SUSPEND_NONE);
	dsi_mipi_freq_unlock(mipi_dyn_freq);
	DPU_INFO("mipi dyn freq work end\n");
}

inline void dsi_mipi_freq_work_trigger(struct dsi_display *display)
{
	struct dsi_mipi_dyn_freq *mipi_dyn_freq = display->mipi_dyn_freq;
	int state;

	state = atomic_read(&mipi_dyn_freq->dyn_freq_state);
	if (state == DSI_MIPI_DYN_FREQ_POWERON) {
		atomic_set(&mipi_dyn_freq->dyn_freq_state, DSI_MIPI_DYN_FREQ_WAIT);
	} else if (state == DSI_MIPI_DYN_FREQ_ACCEPTED) {
		wake_up(&mipi_dyn_freq->dyn_freq_waitqueue);
	} else if (state == DSI_MIPI_DYN_FREQ_PREPARE) {
		atomic_set(&mipi_dyn_freq->dyn_freq_state, DSI_MIPI_DYN_FREQ_TRIG);
		queue_work(mipi_dyn_freq->dyn_freq_workqueue,
				&mipi_dyn_freq->dyn_freq_work);
	}
}

int dsi_mipi_freq_wait(struct dsi_mipi_dyn_freq *mipi_dyn_freq, enum dsi_mipi_dyn_freq_tmg_state tmg_state)
{
	int ret = 0;

	if (mipi_dyn_freq->ops.wait) {
		ret = mipi_dyn_freq->ops.wait(mipi_dyn_freq, tmg_state);
		if (ret)
			DSI_ERROR("mipi freq wait failed, ret = %d\n", ret);
	}

	return ret;
}

void dsi_mipi_freq_task_wakeup(struct dpu_kms_module_param *param)
{
}

int dsi_mipi_freq_prepare(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	int ret = 0;

	if (mipi_dyn_freq->ops.prepare)
		ret = mipi_dyn_freq->ops.prepare(mipi_dyn_freq);

	return ret;
}

static int dsi_dyn_freq_debugfs_read(struct seq_file *s, void *unused)
{
	int i;
	struct dsi_display *display = s->private;
	struct dsi_panel_host_info *host_info = &display->panel->panel_info.host_info;

	seq_puts(s, "id\tmipi_lane_rate\tpixel_clock\n");
	seq_printf(s, "%d\t%d\t%d\n", 0, host_info->phy_info.lane_rate,
			host_info->pixel_clk_rate);

	for (i = 1; i <= host_info->phy_info.lane_rate_baks_num; i++) {
		seq_printf(s, "%d\t%d\t%d\n", i,
				host_info->phy_info.lane_rate_baks[i-1],
				host_info->pixel_clk_rate_baks[i-1]);
	}

	seq_printf(s, "\ncurrent mipi_lane_rate: %d, pixel_clock: %d\n",
			host_info->phy_info.cur_lane_rate,
			host_info->cur_pixel_clk_rate);

	return 0;
}

static int dsi_dyn_freq_debugfs_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_dyn_freq_debugfs_read, inode->i_private);
}

static ssize_t dsi_dyn_freq_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_display *display = s->private;
	u8 freq_id = 0;
	u8 *buf;
	int ret = 0;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = sscanf(buf, "%hhu\n", &freq_id);
	if (ret != 1) {
		DSI_ERROR("failed to get input params, example: echo 1 > mipi_dyn_freq\n");
		ret = -EINVAL;
		goto out;
	}

	DSI_INFO("freq_id: %d\n", freq_id);
	display->mipi_dyn_freq->request_freq_id = freq_id;

	dsi_mipi_freq_handler(display);

	ret = count;

out:
	kfree(buf);
	return ret;
}

static const struct file_operations dsi_dyn_freq_debugfs_fops = {
	.open          = dsi_dyn_freq_debugfs_open,
	.read          = seq_read,
	.write         = dsi_dyn_freq_debugfs_write,
	.release       = single_release,
};

int dsi_mipi_freq_debugfs_create(struct dsi_display *display, struct dentry *root)
{
	int ret = 0;
	struct dentry *file;

	file = debugfs_create_file("mipi_dyn_freq", 0600,
			root, display, &dsi_dyn_freq_debugfs_fops);
	if (!file) {
		DSI_ERROR("failed to create mipi_dyn_freq\n");
		ret = PTR_ERR(file);
	}

	return ret;
}

int dsi_mipi_freq_init(struct dsi_display *display)
{
	struct dsi_mipi_dyn_freq *mipi_dyn_freq;
	int ret = 0;

	if (unlikely(!display)) {
		DSI_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	mipi_dyn_freq = kzalloc(sizeof(*mipi_dyn_freq), GFP_KERNEL);
	if (!mipi_dyn_freq) {
		DSI_ERROR("failed to allocate memory\n");
		ret = -ENOMEM;
		goto error;
	}

	atomic_set(&mipi_dyn_freq->tmg_state, DSI_MIPI_DYN_FREQ_TMG_SUSPEND_NONE);
	init_waitqueue_head(&mipi_dyn_freq->dyn_freq_waitqueue);

	mipi_dyn_freq->dyn_freq_workqueue =
			create_singlethread_workqueue("dsi_mipi_dyn_freq");
	if (IS_ERR_OR_NULL(mipi_dyn_freq->dyn_freq_workqueue)) {
		DSI_ERROR("failed to create dyn freq workqueue\n");
		ret = -EPERM;
		goto error;
	}

	INIT_WORK(&mipi_dyn_freq->dyn_freq_work, dsi_mipi_freq_work);

	dsi_mipi_freq_ops_init(&mipi_dyn_freq->ops);

	mipi_dyn_freq->display = display;
	display->mipi_dyn_freq = mipi_dyn_freq;

	if (mipi_dyn_freq->ops.init)
		mipi_dyn_freq->ops.init(mipi_dyn_freq);

	return 0;

error:
	kfree(mipi_dyn_freq);
	return ret;
}

void dsi_mipi_freq_deinit(struct dsi_display *display)
{
	struct dsi_mipi_dyn_freq *mipi_dyn_freq;

	if (!unlikely(display))
		return;

	mipi_dyn_freq = display->mipi_dyn_freq;
	cancel_work_sync(&mipi_dyn_freq->dyn_freq_work);
	flush_workqueue(mipi_dyn_freq->dyn_freq_workqueue);
	destroy_workqueue(mipi_dyn_freq->dyn_freq_workqueue);
	mipi_dyn_freq->dyn_freq_workqueue = NULL;

	kfree(mipi_dyn_freq);
	display->mipi_dyn_freq = NULL;
}

#endif /* CONFIG_XRING_DPU_DSI_MIPI_FREQ */
