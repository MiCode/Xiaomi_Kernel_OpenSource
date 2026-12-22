// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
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

#include <linux/atomic.h>
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#include <linux/mutex.h>
#include <drm/drm_crtc.h>

#include "dpu_crtc.h"
#include "dpu_kms.h"
#include "dpu_log.h"
#include "dpu_power_helper.h"
#include "dsi_connector.h"
#include "dsi_display.h"
#include "dsi_encoder.h"
#include "dsi_tmg.h"
#include "dsi_deeplp11.h"
#include "dsi_power.h"

struct deeplp11_state {
	/* function param */
	bool ready;
	bool status;
	atomic_t vote;
	struct mutex lock;
	uint32_t framerate;
	uint32_t fps_threshold;

	/* debug param */
	uint64_t enter_frame_no;
	uint64_t exit_frame_no;
	ktime_t enter_time;
	ktime_t exit_time;
	enum deeplp11_trigger enter_by;
	enum deeplp11_trigger exit_by;
};

#if defined(CONFIG_XRING_DPU_DSI_DEEPLP11)

static const char *dsi_deeplp11_status_name(int status)
{
	switch (status) {
	case 1:
		return "enable";
	case 0:
		return "disable";
	default:
		return "invalid";
	}
	return "invalid";
}

static int dsi_deeplp11_status(struct dsi_display *display)
{
	struct dsi_ctrl *ctrl;
	int status[DSI_PORT_MAX], status_cnt, ret, i;

	if (!display) {
		DPU_ERROR("invalid param: display %p\n", display);
		return -EINVAL;
	}

	if (!is_dsi_powered_on(display->connector)) {
		DPU_WARN("DSI is not powered on\n");
		return -1;
	}

	status_cnt = 0;
	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		if (!ctrl) {
			DPU_ERROR("failed to get ctrl-%d for deeplp11 status\n", i);
			return -EINVAL;
		}

		status[status_cnt++] = dsi_ctrl_deep_lp11_status(ctrl);
	}

	ret = status[0];
	for (i = 1; i < status_cnt; i++) {
		if (ret != status[i])
			DPU_ERROR("deeplp11 status mismatch on port %d, status[0] %d, status[%d] %d\n", i, ret, i, status[i]);
	}

	return ret;
}

static int dsi_deeplp11_ctrl(struct dsi_encoder *encoder, bool enable,
		enum deeplp11_trigger trigger)
{
	struct dpu_crtc_state *dpu_cstate = NULL;
	struct deeplp11_state *deeplp11;
	struct dsi_display *display;
	struct drm_connector *connector;
	struct drm_crtc *crtc;
	struct dsi_tmg *tmg;
	uint64_t frame_no = 0;
	int ret = 0;
	int i;

	if (!encoder) {
		DPU_ERROR("invalid encoder\n");
		WARN_ON(1);
		return -EINVAL;
	}

	if (!encoder->display || !encoder->connector) {
		DPU_ERROR("invalid param: display %p, connector %p\n",
				encoder->display, encoder->connector);
		WARN_ON(1);
		return -EINVAL;
	}

	display = encoder->display;
	connector = encoder->connector;
	crtc = connector->state ? connector->state->crtc : NULL;
	if (crtc && crtc->state) {
		dpu_cstate = to_dpu_crtc_state(crtc->state);
		frame_no = dpu_cstate->frame_no;
	}

	deeplp11 = display->deeplp11;
	if (!deeplp11) {
		DPU_ERROR("invalid param: deeplp11 %p\n", deeplp11);
			return -EINVAL;
	}

	display_for_each_active_port(i, display) {
		tmg = display->port[i].tmg;
		if (!tmg) {
			DPU_ERROR("failed to get tmg-%d for deeplp11 control\n", i);
			return -EINVAL;
		}

		ret = dsi_tmg_hw_deep_lp11_en(tmg, enable);
		if (ret) {
			DPU_ERROR("deeplp11_config failed on port %d, enable:%d\n",
					i, enable);
			return ret;
		}
	}

	if (enable) {
		deeplp11->status = true;
		deeplp11->enter_frame_no = frame_no;
		deeplp11->enter_time = ktime_get();
		deeplp11->enter_by = trigger;
		DPU_DEBUG("display%u deeplp11 enter, frame_no:%llu, trigger_by:%s\n",
				display->display_type,
				deeplp11->enter_frame_no,
				deeplp11_trigger_str[trigger]);
	} else {
		deeplp11->status = false;
		deeplp11->exit_frame_no = frame_no;
		deeplp11->exit_time = ktime_get();
		deeplp11->exit_by = trigger;
		DPU_DEBUG("display%u deeplp11 exit, frame_no:%llu, trigger_by:%s\n",
				display->display_type,
				deeplp11->enter_frame_no,
				deeplp11_trigger_str[trigger]);
	}

	return ret;
}

static void dsi_deeplp11_try_enable(struct dsi_encoder *encoder,
		enum deeplp11_trigger trigger)
{
	struct deeplp11_state *deeplp11;

	if (!encoder || !encoder->display || !encoder->display->deeplp11) {
		DPU_ERROR("invalid param\n");
		return;
	}

	deeplp11 = encoder->display->deeplp11;

	DPU_DEBUG("display%u try enable, trigger by %s\n",
			encoder->display->display_type, deeplp11_trigger_str[trigger]);

	if (!deeplp11->ready) {
		DPU_DEBUG("not ready, return");
		return;
	}
	if (atomic_read(&deeplp11->vote) > 0) {
		DPU_DEBUG("vote > 0, return");
		return;
	}
	if (deeplp11->framerate > deeplp11->fps_threshold) {
		DPU_DEBUG("framerate %d > threshold %d, return",
				deeplp11->framerate, deeplp11->fps_threshold);
		return;
	}
	if (deeplp11->status) {
		DPU_DEBUG("status already true, return");
		return;
	}

	dsi_deeplp11_ctrl(encoder, true, trigger);
}

static inline bool dsi_deeplp11_lowpower_ctrl_enable(struct dpu_power_ctrl *power_ctrl)
{
	if (!power_ctrl || !(power_ctrl->lowpower_ctrl & DPU_LP_DEEPLP11_CTRL_ENABLE)
			|| !is_dpu_lp_enabled(DPU_LP_DEEPLP11_CTRL_ENABLE))
		return false;

	return true;
}

int dsi_deeplp11_update(struct dsi_encoder *encoder,
		struct dsi_panel_mode *mode)
{
	struct deeplp11_state *deeplp11;
	struct dsi_display *display;
	struct dpu_power_ctrl *power_ctrl;

	if (!encoder || !mode || !encoder->connector || !encoder->connector->state) {
		DPU_ERROR("invalid parameters: encoder %p, mode %p, connector %p, state %p\n",
			encoder, mode, encoder ? encoder->connector : NULL,
			(encoder && encoder->connector) ? encoder->connector->state : NULL);
		return -EINVAL;
	}

	power_ctrl = get_power_ctrl_inst(encoder->base.crtc);
	if (!dsi_deeplp11_lowpower_ctrl_enable(power_ctrl))
		return 0;

	display = encoder->display;
	if (!display) {
		DPU_ERROR("invalid display\n");
		return -EINVAL;
	}

	deeplp11 = display->deeplp11;
	if (!deeplp11) {
		DPU_ERROR("invalid deeplp11 state for update\n");
		return -EINVAL;
	}

	mutex_lock(&deeplp11->lock);

	deeplp11->framerate = mode->timing.framerate;

	if (atomic_read(&deeplp11->vote) > 0) {
		mutex_unlock(&deeplp11->lock);
		return 0;
	}

	if (deeplp11->framerate > deeplp11->fps_threshold && deeplp11->status)
		dsi_deeplp11_ctrl(encoder, false, DEEPLP11_TRIGGER_VRR);
	else
		dsi_deeplp11_try_enable(encoder, DEEPLP11_TRIGGER_VRR);

	mutex_unlock(&deeplp11->lock);

	return 0;
}

int dsi_deeplp11_enable(struct dsi_encoder *encoder,
		enum deeplp11_trigger trigger)
{
	struct deeplp11_state *deeplp11;
	struct dsi_display *display;

	if (!encoder) {
		DPU_ERROR("invalid encoder for deeplp11 enable\n");
		return -ENODEV;
	}

	display = encoder->display;
	if (!display) {
		DPU_ERROR("invalid display\n");
		return -EINVAL;
	}

	deeplp11 = display->deeplp11;
	if (!deeplp11) {
		DPU_ERROR("invalid deeplp11 state for enable\n");
		return -EINVAL;
	}

	mutex_lock(&deeplp11->lock);

	atomic_dec(&deeplp11->vote);
	dsi_deeplp11_try_enable(encoder, trigger);

	mutex_unlock(&deeplp11->lock);

	return 0;
}

int dsi_deeplp11_disable(struct dsi_encoder *encoder,
		enum deeplp11_trigger trigger)
{
	struct deeplp11_state *deeplp11;
	struct dsi_display *display;

	if (!encoder) {
		DPU_ERROR("invalid encoder for deeplp11 disable\n");
		return -ENODEV;
	}

	display = encoder->display;
	if (!display) {
		DPU_ERROR("invalid display\n");
		return -EINVAL;
	}

	deeplp11 = display->deeplp11;
	if (!deeplp11) {
		DPU_ERROR("invalid deeplp11 state for disable\n");
		return -EINVAL;
	}

	mutex_lock(&deeplp11->lock);

	atomic_inc(&deeplp11->vote);
	if (deeplp11->status)
		dsi_deeplp11_ctrl(encoder, false, trigger);

	mutex_unlock(&deeplp11->lock);

	return 0;
}

void dsi_deeplp11_status_dump(struct drm_crtc_state *new_state)
{
	struct drm_connector *connector;
	struct dsi_connector *dsi_connector;
	struct dsi_encoder *dsi_encoder;
	struct deeplp11_state *deeplp11;
	struct dpu_power_ctrl *power_ctrl;

	if (!new_state || !new_state->crtc) {
		DPU_ERROR("invalid crtc state for deeplp11 dump\n");
		return;
	}

	power_ctrl = get_power_ctrl_inst(new_state->crtc);
	if (!dsi_deeplp11_lowpower_ctrl_enable(power_ctrl))
		return;

	connector = dsi_primary_connector_get(new_state->crtc->dev);
	if (!connector) {
		DPU_ERROR("invalid connector for deeplp11 dump\n");
		return;
	}

	dsi_connector = to_dsi_connector(connector);
	if (!dsi_connector || !dsi_connector->encoder) {
		DPU_ERROR("invalid dsi_connector for deeplp11 dump\n");
		return;
	}

	dsi_encoder = to_dsi_encoder(dsi_connector->encoder);
	if (!dsi_encoder || !dsi_encoder->display ||
			!dsi_encoder->display->deeplp11) {
		DPU_ERROR("invalid param: dsi encoder %p, display %p\n",
				dsi_encoder, dsi_encoder->display);
		return;
	}

	deeplp11 = dsi_encoder->display->deeplp11;

	mutex_lock(&deeplp11->lock);
	DPU_INFO("display%u deeplp11 status: %s, ready: %d, vote: %d, enter: frame_no:%llu time:%lluus by:%s, exit: frame_no:%llu time:%lluus by:%s\n",
			dsi_encoder->display->display_type,
			deeplp11->status ? "enabled" : "disabled",
			deeplp11->ready,
			atomic_read(&deeplp11->vote),
			deeplp11->enter_frame_no,
			ktime_to_us(deeplp11->enter_time),
			deeplp11_trigger_str[deeplp11->enter_by],
			deeplp11->exit_frame_no,
			ktime_to_us(deeplp11->exit_time),
			deeplp11_trigger_str[deeplp11->exit_by]);
	mutex_unlock(&deeplp11->lock);
}

static int deeplp11_debugfs_read(struct seq_file *s, void *unused)
{
	struct dsi_display *display = s->private;
	struct deeplp11_state *deeplp11;
	int deeplp11_status;

	if (!display) {
		seq_puts(s, "invalid display\n");
		return 0;
	}

	deeplp11 = display->deeplp11;
	if (!deeplp11) {
		seq_puts(s, "deeplp11 not initialized\n");
		return 0;
	}

	deeplp11_status = dsi_deeplp11_status(display);

	mutex_lock(&deeplp11->lock);
	seq_printf(s, "deeplp11 status: %s\n",
			deeplp11->status ? "enabled" : "disabled");
	seq_printf(s, "enter: frame_no:%llu time:%lluus by:%s\n",
			deeplp11->enter_frame_no,
			ktime_to_us(deeplp11->enter_time),
			deeplp11_trigger_str[deeplp11->enter_by]);
	seq_printf(s, "exit:  frame_no:%llu time:%lluus by:%s\n",
			deeplp11->exit_frame_no,
			ktime_to_us(deeplp11->exit_time),
			deeplp11_trigger_str[deeplp11->exit_by]);
	seq_printf(s, "dsi hw lp status: %s\n",
			dsi_deeplp11_status_name(deeplp11_status));
	mutex_unlock(&deeplp11->lock);

	return 0;
}

static int deeplp11_debugfs_open(struct inode *inode, struct file *file)
{
	return single_open(file, deeplp11_debugfs_read, inode->i_private);
}

static ssize_t deeplp11_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_display *display = s->private;
	struct dsi_connector *connector;
	struct dsi_encoder *encoder;
	struct dsi_ctrl *ctrl;
	u8 enable = 0;
	bool dpu_set = true;
	u8 *buf;
	int ret = 0, i;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = sscanf(buf, "tmg %hhu\n", &enable);
	if (ret == 1) {
		dpu_set = true;
		goto setting;
	}
	ret = sscanf(buf, "dsi %hhu\n", &enable);
	if (ret == 1) {
		dpu_set = false;
		goto setting;
	}
	DPU_ERROR("failed to get input params, example: echo tmg 1 > deeplp11; "
			"echo dsi 1 > deeplp11\n");
	ret = -EINVAL;
	goto out;

setting:
	connector = to_dsi_connector(display->connector);
	if (!connector || !connector->encoder) {
		DPU_ERROR("invalid connector\n");
		ret = -EINVAL;
		goto out;
	}

	DPU_INFO("deeplp11 %s by debugfs\n", enable ? "enable" : "disable");

	encoder = to_dsi_encoder(connector->encoder);
	if (dpu_set) {
		if (enable)
			dsi_deeplp11_enable(encoder, DEEPLP11_TRIGGER_DEBUGFS);
		else
			dsi_deeplp11_disable(encoder, DEEPLP11_TRIGGER_DEBUGFS);
	} else {
		display_for_each_active_port(i, display) {
			ctrl = display->port[i].ctrl;
			if (!ctrl) {
				DPU_ERROR("failed to get ctrl-%d for deeplp11 status\n", i);
				return -EINVAL;
			}

			dsi_ctrl_deep_lp11_ctrl(ctrl, enable);
		}
	}

	ret = count;

out:
	kfree(buf);
	return ret;
}

static const struct file_operations deeplp11_debugfs_fops = {
	.open          = deeplp11_debugfs_open,
	.read          = seq_read,
	.write         = deeplp11_debugfs_write,
	.release       = single_release,
};

int dsi_deeplp11_debugfs_create(struct dsi_display *display, struct dentry *root)
{
	struct dentry *file;

	file = debugfs_create_file("deep_lp11", 0644,
			root, display, &deeplp11_debugfs_fops);
	if (IS_ERR_OR_NULL(file)) {
		DPU_ERROR("failed to create deeplp11 debugfs\n");
		return file ? PTR_ERR(file) : -ENOMEM;
	}

	return 0;
}

int dsi_deeplp11_init(struct dsi_encoder *encoder,
		enum deeplp11_trigger trigger)
{
	struct deeplp11_state *deeplp11;
	struct dpu_power_ctrl *power_ctrl;

	if (!encoder || !encoder->connector || !encoder->connector->state) {
		DPU_ERROR("invalid encoder for deeplp11 init\n");
		return -ENODEV;
	}

	power_ctrl = get_power_ctrl_inst(encoder->base.crtc);
	if (!dsi_deeplp11_lowpower_ctrl_enable(power_ctrl))
		return 0;

	deeplp11 = encoder->display->deeplp11;
	if (!deeplp11) {
		DPU_ERROR("invalid deeplp11 state for init\n");
		return -EINVAL;
	}

	mutex_lock(&deeplp11->lock);
	deeplp11->ready = true;
	dsi_deeplp11_try_enable(encoder, trigger);
	mutex_unlock(&deeplp11->lock);

	return 0;
}

int dsi_deeplp11_deinit(struct dsi_encoder *encoder,
		enum deeplp11_trigger trigger)
{
	struct deeplp11_state *deeplp11;
	struct dpu_power_ctrl *power_ctrl;

	if (!encoder || !encoder->connector || !encoder->connector->state) {
		DPU_ERROR("invalid encoder for deeplp11 deinit\n");
		return -ENODEV;
	}

	power_ctrl = get_power_ctrl_inst(encoder->base.crtc);
	if (!dsi_deeplp11_lowpower_ctrl_enable(power_ctrl))
		return 0;

	deeplp11 = encoder->display->deeplp11;
	if (!deeplp11) {
		DPU_ERROR("invalid deeplp11 state for deinit\n");
		return -EINVAL;
	}

	mutex_lock(&deeplp11->lock);
	deeplp11->ready = false;
	if (deeplp11->status)
		dsi_deeplp11_ctrl(encoder, false, trigger);
	mutex_unlock(&deeplp11->lock);

	return 0;
}

int dsi_deeplp11_alloc(struct dsi_display *display)
{
	struct deeplp11_state *deeplp11 =
			kzalloc(sizeof(struct deeplp11_state), GFP_KERNEL);
	if (!deeplp11) {
		DPU_ERROR("failed to allocate deeplp11_state\n");
		return -ENOMEM;
	}

	mutex_init(&deeplp11->lock);
	atomic_set(&deeplp11->vote, 0);
	deeplp11->fps_threshold = display->display_info.deeplp11_fps_threshold;

	display->deeplp11 = deeplp11;

	return 0;
}

void dsi_deeplp11_free(struct dsi_display *display)
{
	kfree(display->deeplp11);
	display->deeplp11 = NULL;
}

#endif /* CONFIG_XRING_DPU_DSI_DEEPLP11 */
