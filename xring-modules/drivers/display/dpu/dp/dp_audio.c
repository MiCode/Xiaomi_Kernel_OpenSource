// SPDX-License-Identifier: GPL-2.0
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
#include "dpu_log.h"
#include "dp_display.h"
#include "dp_hw_ctrl.h"

/**
 * TODO:
 * add parameter of stream_id to indicate which video stream
 */
int dp_get_audio_cta_blk(struct dp_audio_cta_blk *audio_blk)
{
	int stream_id = 0;
	struct dp_display *display = NULL;

	display = dp_display_get();
	if (display == NULL) {
		DP_ERROR("dp device is not prepared yet\n");
		return -EBUSY;
	}

	if (stream_id > display->max_stream_count) {
		DP_ERROR("invalid parameter of stream_id: %d, max: %d\n",
				stream_id, display->max_stream_count);
		return -EINVAL;
	}

	if (audio_blk == NULL) {
		DP_ERROR("invalid parameter of audio_blk: NULL\n");
		return -EINVAL;
	}

	if (!display->status.is_training_done) {
		DP_INFO("there is no displayport device prepared\n");
		return -ENODEV;
	}

	memcpy(audio_blk, &display->streams[stream_id]->panel->sink_caps.audio_blk,
			sizeof(struct dp_audio_cta_blk));

	return 0;
}
EXPORT_SYMBOL_GPL(dp_get_audio_cta_blk);

/**
 * TODO:
 * add parameter of stream_id to indicate which video stream
 */
int dp_enable_audio(struct dp_audio_fmt_info *ainfo, bool enable)
{
	// struct platform_device *pdev = NULL;
	int stream_id = 0;

	struct dp_display_stream *stream;
	struct dp_display *display;
	struct dp_hw_ctrl *hw_ctrl;

	display = dp_display_get();
	if (display == NULL) {
		DP_ERROR("dp device is not prepared yet\n");
		return -EBUSY;
	}

	if (stream_id > display->max_stream_count) {
		DP_ERROR("invalid parameter of stream_id: %d, max: %d\n",
				stream_id, display->max_stream_count);
		return -EINVAL;
	}

	if (enable && ainfo == NULL) {
		DP_ERROR("invalid parameter of ainfo: NULL\n");
		return -EINVAL;
	}

	if (!display->status.is_training_done) {
		DP_INFO("there is no displayport device prepared\n");
		return -ENODEV;
	}

	hw_ctrl = display->hw_modules.hw_ctrl;
	stream = display->streams[stream_id];

	if (enable)
		hw_ctrl->ops->config_audio_info(hw_ctrl->hw, stream_id, ainfo);

	hw_ctrl->ops->enable_audio_transfer(hw_ctrl->hw, stream_id, enable);

	stream->status.is_audio_playing = enable;
	DP_INFO("dp audio info transfer is %s\n", enable ? "on" : "off");

	return 0;
}
EXPORT_SYMBOL_GPL(dp_enable_audio);

int dp_register_audio_cb(struct dp_audio_cb *cb, void *priv_data)
{
	struct dp_display *display;

	display = dp_display_get();
	if (display == NULL) {
		DP_ERROR("dp device is not prepared yet\n");
		return -EBUSY;
	}

	display->audio_cb = cb;
	display->audio_priv_data = priv_data;

	return 0;
}
EXPORT_SYMBOL_GPL(dp_register_audio_cb);
