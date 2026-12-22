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

#include <linux/file.h>
#include <linux/sync_file.h>
#include <linux/dma-buf.h>
#include <linux/version.h>
#include "dpu_log.h"
#include "dpu_release_fence.h"
#include "dpu_fence_utils.h"
#include "dpu_trace.h"
#include "dpu_exception.h"

#define FENCE_SIGNAL_TIMESPAN_MAX 1000000000

// 5s: relaxed threshold to suppress DFS false-positives (exceeds GPU 4.5s reset)
#define GPU_FENCE_SIGNAL_TIMESPAN_MAX 5000000000

static const char *dpu_release_fence_get_driver_name(struct dma_fence *fence)
{
	struct dpu_release_fence *dpu_fence = container_of(fence, struct dpu_release_fence, base);

	return dpu_fence->name;
}

static const char *dpu_release_fence_get_timeline_name(struct dma_fence *fence)
{
	struct dpu_timeline *timeline = dpu_release_fence_get_timeline(fence);

	return timeline->name;
}

static bool dpu_release_fence_enable_signaling(struct dma_fence *fence)
{
	return true;
}

static bool dpu_release_fence_is_signaled_gt(struct dma_fence *fence)
{
	struct dpu_timeline *timeline = dpu_release_fence_get_timeline(fence);
	bool ret = ((s32)(timeline->pt_value - fence->seqno)) >= 0;

	if (g_debug_fence_timeline && ret)
		DPU_INFO("fence signal=%d at %s timeline_value=%llu fence->seqno:%llu",
				ret, timeline->name, timeline->pt_value, fence->seqno);

	return ret;
}

static void dpu_release_fence_release(struct dma_fence *fence)
{
	if (g_debug_fence_timeline)
		DPU_INFO("%s release for %s\n",
			fence->ops->get_timeline_name(fence),
			fence->ops->get_driver_name(fence));

	kfree_rcu(fence, rcu);
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
static void dpu_release_fence_value_str(struct dma_fence *fence, char *str, s32 size)
{
	int ret;

	ret = snprintf(str, size, "%llu", fence->seqno);

	if (g_debug_fence_timeline)
		DPU_INFO("fence release\n");

	if (ret < 0)
		DPU_ERROR("snprintf of fence->seqno failed!\n");
}

static void dpu_release_fence_timeline_value_str(struct dma_fence *fence, char *str, s32 size)
{
	int ret;
	struct dpu_timeline *timeline = dpu_release_fence_get_timeline(fence);

	ret = snprintf(str, size, "%llu", timeline->pt_value);
	if (ret < 0)
		DPU_ERROR("snprintf of timeline->pt_value failed!\n");
}
#endif

static struct dma_fence_ops g_dpu_release_fence_ops = {
	.get_driver_name = dpu_release_fence_get_driver_name,
	.get_timeline_name = dpu_release_fence_get_timeline_name,
	.enable_signaling = dpu_release_fence_enable_signaling,
	.signaled = dpu_release_fence_is_signaled_gt,
	.wait = dma_fence_default_wait,
	.release = dpu_release_fence_release,
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	.fence_value_str = dpu_release_fence_value_str,
	.timeline_value_str = dpu_release_fence_timeline_value_str,
#endif
};

static void dpu_release_fence_init(struct dpu_release_fence *fence,
	struct dpu_timeline *timeline, u64 pt_value, u64 frame_no)
{
	int ret;

	fence->timeline = timeline;
	fence->frame_no = frame_no;
	fence->create_timestamp = ktime_get_mono_fast_ns();

	dma_fence_init(&fence->base, &g_dpu_release_fence_ops,
		 &timeline->value_lock, timeline->context, pt_value);

	if (timeline->is_present_timeline) {
		timeline->create_fence_timestamp[timeline->create_fence_idx] = fence->create_timestamp;
		timeline->create_fence_frame_no[timeline->create_fence_idx] = fence->frame_no;
		timeline->create_fence_idx = (timeline->create_fence_idx + 1) % DPU_TIMELINE_DEBUG_COUNT;
	}

	ret = snprintf(fence->name, SYNC_NAME_SIZE, "frame%llu_fence_pt%llu",
			frame_no, pt_value);
	if (ret < 0)
		DPU_ERROR("snprintf of dpu_release_fence failed!\n");
}

/* release fence listener begin */
static const char *dpu_release_fence_get_name(struct timeline_listener *listener)
{
	struct dpu_release_fence *fence = (struct dpu_release_fence *)listener->listener_data;

	return dpu_release_fence_get_driver_name(&fence->base);
}

static bool dpu_release_fence_is_signaled(struct timeline_listener *listener, u64 tl_val)
{
	struct dpu_release_fence *dpu_release_fence =
			(struct dpu_release_fence *)listener->listener_data;
	struct dma_fence *fence = &dpu_release_fence->base;

	if (test_bit(DMA_FENCE_FLAG_SIGNALED_BIT, &fence->flags))
		return true;

	if (fence->ops->signaled && fence->ops->signaled(fence)) {
		dma_fence_signal_timestamp(fence, listener->notify_timestamp);
		DPU_ATRACE_INST(dpu_release_fence->timeline->name);
		DPU_ATRACE_INST(dpu_release_fence->name);
		return true;
	}

	return false;
}

static s32 dpu_release_fence_handle_signal(struct timeline_listener *listener)
{
	struct dpu_release_fence *dpu_fence = (struct dpu_release_fence *)listener->listener_data;
	struct dpu_timeline *timeline = dpu_fence->timeline;

	if (timeline->signal_cb)
		timeline->signal_cb(dpu_fence);
	if (timeline->is_present_timeline) {
		timeline->handle_signal_timestamp[timeline->handle_signal_idx] = ktime_get_mono_fast_ns();
		timeline->handle_signal_frame_no[timeline->handle_signal_idx] = dpu_fence->frame_no;
		timeline->handle_signal_pt_value[timeline->handle_signal_idx] = dpu_fence->base.seqno;
		timeline->handle_signal_idx = (timeline->handle_signal_idx + 1) % DPU_TIMELINE_DEBUG_COUNT;
	}

	return 0;
}

static void dpu_release_fence_handle_release(struct timeline_listener *listener)
{
	struct dpu_release_fence *dpu_fence = (struct dpu_release_fence *)listener->listener_data;

	dma_fence_put(&dpu_fence->base);
}

static void dpu_release_fence_check_timestamp(struct timeline_listener *listener)
{
	struct dpu_release_fence *dpu_fence = (struct dpu_release_fence *)listener->listener_data;
	struct dpu_timeline *timeline = dpu_fence->timeline;
	u64 now = ktime_get_mono_fast_ns();
	u64 elapsed = now - dpu_fence->create_timestamp;

	if (elapsed > FENCE_SIGNAL_TIMESPAN_MAX)
		dump_timeline_dfx_info(timeline->parent);

}

static struct timeline_listener_ops g_dpu_release_fence_listener_ops = {
	.get_listener_name = dpu_release_fence_get_name,
	.is_signaled = dpu_release_fence_is_signaled,
	.handle_signal = dpu_release_fence_handle_signal,
	.check_timestamp = dpu_release_fence_check_timestamp,
	.release = dpu_release_fence_handle_release,
};
/* release fence listener end */

s32 dpu_release_fence_create(struct dpu_timeline *timeline, u64 frame_no)
{
	struct dpu_release_fence *fence = NULL;
	struct timeline_listener *listener = NULL;
	u64 next_value;
	s32 fd;

	if (!timeline) {
		DPU_ERROR("timeline input error is null");
		return -1;
	}

	fence = kzalloc(sizeof(*fence), GFP_KERNEL);
	if (!fence) {
		DPU_ERROR("kzalloc fence fail");
		return -1;
	}
	next_value = timeline_get_next_value(timeline);
	dpu_release_fence_init(fence, timeline, next_value, frame_no);

	fd = fence_get_fence_fd(&fence->base);
	if (fd < 0) {
		timeline_dec_next_value(timeline);
		kfree(fence);
		return -1;
	}

	listener = dpu_timeline_alloc_listener(&g_dpu_release_fence_listener_ops, fence, next_value);
	if (!listener) {
		DPU_ERROR("alloc fence listener fail, sync_pt=%llu", next_value);
		timeline_dec_next_value(timeline);
		put_unused_fd(fd);
		kfree(fence);
		return -1;
	}
	dpu_timeline_add_listener(timeline, listener);

	if (g_debug_fence_timeline)
		DPU_INFO("fence created at frame%lld_fence_pt%llu of %s timeline_value=%llu, next_value=%u",
				frame_no, next_value, timeline->name, timeline->pt_value, timeline->next_value);

	return fd;
}
