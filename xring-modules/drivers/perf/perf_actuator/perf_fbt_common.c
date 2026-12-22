// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#include <linux/file.h>
#include <linux/ktime.h>
#include <linux/sched.h>
#include <linux/uaccess.h>
#include <soc/xring/perf_actuator.h>
#include "perf_common.h"
#include "perf_fbt.h"

#define CMD_SET_DEQUEUE_BUFFER	XR_FBT_W_CMD(SET_DEQUEUE_BUFFER, struct draw_frame_info)
#define CMD_SET_QUEUE_BUFFER	XR_FBT_W_CMD(SET_QUEUE_BUFFER, struct draw_frame_info)
#define CMD_SET_DO_FRAME	XR_FBT_W_CMD(SET_DO_FRAME, struct do_frame_info)
#define CMD_SET_DO_FRAME_END	XR_FBT_W_CMD(SET_DO_FRAME_END, struct do_frame_info)
#define CMD_SET_COMMON_FRAME	XR_FBT_W_CMD(SET_COMMON_FRAME, struct common_frame_info)
#define CMD_SET_COMMON_FRAME_END	XR_FBT_W_CMD(SET_COMMON_FRAME_END, struct common_frame_info)
#define CMD_SET_FPS	XR_FBT_W_CMD(SET_FPS, struct fps_info)

#define FENCE_QUEUE_MAXTIME_NS 1000000

static int xr_fbt_set_dequeue_buffer(void __user *uarg)
{
	struct draw_frame_info draw_frame_info_val;

	if (uarg == NULL)
		return -EINVAL;

	if (copy_from_user(&draw_frame_info_val, uarg, sizeof(struct draw_frame_info)))
		return -EFAULT;

	if (draw_frame_info_val.pid != current->tgid)
		return -EACCES;

	if (check_limit_pid(draw_frame_info_val.pid))
		return 0;

	check_timestamp(&draw_frame_info_val.timestamp);

	spin_lock(&g_frame_queue_lock);
	g_frame_queue.head = (g_frame_queue.head + 1) % MAX_FRAME_INFO;
	if (g_frame_queue.head == g_frame_queue.rear)
		g_frame_queue.rear = (g_frame_queue.rear + 1) % MAX_FRAME_INFO;
	g_frame_queue.cmd_type[g_frame_queue.head] = CMD_TYPE_DEQUEUE_BUFFER;
	transfer_draw_frame_info(&draw_frame_info_val, &g_frame_queue.info[g_frame_queue.head]);
	atomic_or(EPOLL_EVENT_TYPE_FRAME, &g_epoll_event_type);
	spin_unlock(&g_frame_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);

	return 0;
}

int create_fence_id(uint64_t addr, int64_t timestamp, uint64_t seqno)
{
	int i, rs;

	spin_lock(&g_fence_id_queue_lock);

	for (i = 0; i < MAX_FENCE_ENTRIES; i++) {
		if (g_fence_table[i].addr == addr && g_fence_table[i].fence_id >= 0) {
			if (g_fence_table[i].fence_type == FENCE_TYPE_QUEUE || g_fence_table[i].seqno != seqno) { // use new to recover old
				g_fence_table[i].seqno = seqno;
				g_fence_table[i].fence_id = g_next_fence_id;
				g_fence_table[i].fence_type = FENCE_TYPE_QUEUE;
				g_fence_table[i].timestamp = timestamp;
				rs = g_next_fence_id;
				g_next_fence_id = (g_next_fence_id + 1) % MAX_FENCE_ID;
				spin_unlock(&g_fence_id_queue_lock);
				return rs;
			}
			// when matched with signal
			rs = -SIGNALED_BEFORE_QUEUE;
			g_fence_table[i].seqno = 0;
			g_fence_table[i].fence_id = -1;
			spin_unlock(&g_fence_id_queue_lock);
			return rs;
		}
	}

	rs = insert_fence_addr(addr, seqno, true);
	spin_unlock(&g_fence_id_queue_lock);
	return rs;
}

static uint64_t parse_seqno(struct sync_file *file)
{
	if (file == NULL || file->fence == NULL)
		return 0;

	return file->fence->seqno;
}

/*
 * resolve_fence_id - 解析 fence fd，返回 fence_id
 * sync_file_get_fence 内部校验 file->f_op == &sync_file_fops，
 * 非 sync_file 的 fd 会返回 NULL，避免非法访问 private_data
 */
static int resolve_fence_id(int fence_fd, int pid, int64_t timestamp)
{
	struct file *file;
	struct sync_file *sync_file;
	struct dma_fence *fence;
	uint64_t mix_addr;
	uint64_t seqno;

	/* 第一步：通过 sync_file_get_fence 校验 fd 是否为合法 sync_file */
	fence = sync_file_get_fence(fence_fd);
	if (fence == NULL)
		return -SIGNALED_BEFORE_QUEUE;
	dma_fence_put(fence);

	/* 第二步：fget 获取 sync_file 指针，用于地址匹配 */
	file = fget(fence_fd);
	if (file == NULL)
		return -SIGNALED_BEFORE_QUEUE;

	sync_file = (struct sync_file *)file->private_data;

	/* fence 已 signal，GPU 任务已完成 */
	if (sync_file && sync_file->fence && dma_fence_is_signaled(sync_file->fence)) {
		pr_debug("%s dma_fence_is_signaled, pid %d!\n", __func__, pid);
		fput(file);
		return -SIGNALED_BEFORE_QUEUE;
	}

	/* 正常流程：用 sync_file 地址创建 fence_id，与 GPU fence signal 回调匹配 */
	mix_addr = mix_tid_and_addr(pid, (uint64_t)sync_file);
	seqno = parse_seqno(sync_file);
	fput(file);

	if (unlikely(seqno == 0))
		return -SIGNALED_BEFORE_QUEUE;

	return create_fence_id(mix_addr, timestamp, seqno);
}

static int xr_fbt_set_queue_buffer(void __user *uarg)
{
	struct draw_frame_info draw_frame_info_val;

	if (uarg == NULL)
		return -EINVAL;

	if (atomic_read(&g_screen_status) == SCREEN_STATUS_OFF)
		return 0;

	if (copy_from_user(&draw_frame_info_val, uarg, sizeof(struct draw_frame_info)))
		return -EFAULT;

	if (draw_frame_info_val.pid != current->tgid)
		return -EACCES;

	if (check_limit_pid(draw_frame_info_val.pid))
		return 0;

	check_timestamp(&draw_frame_info_val.timestamp);

	if (draw_frame_info_val.fence_id > 0)
		draw_frame_info_val.fence_id = resolve_fence_id(draw_frame_info_val.fence_id,
				draw_frame_info_val.pid, draw_frame_info_val.timestamp);

	spin_lock(&g_frame_queue_lock);
	g_frame_queue.head = (g_frame_queue.head + 1) % MAX_FRAME_INFO;
	if (g_frame_queue.head == g_frame_queue.rear)
		g_frame_queue.rear = (g_frame_queue.rear + 1) % MAX_FRAME_INFO;
	g_frame_queue.cmd_type[g_frame_queue.head] = CMD_TYPE_QUEUE_BUFFER;
	transfer_draw_frame_info(&draw_frame_info_val, &g_frame_queue.info[g_frame_queue.head]);
	atomic_or(EPOLL_EVENT_TYPE_FRAME, &g_epoll_event_type);
	spin_unlock(&g_frame_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);

	return 0;
}

static int xr_fbt_set_doframe(void __user *uarg)
{
	struct do_frame_info do_frame_info_val;

	if (uarg == NULL)
		return -EINVAL;

	if (atomic_read(&g_screen_status) == SCREEN_STATUS_OFF)
		return 0;

	if (copy_from_user(&do_frame_info_val, uarg, sizeof(struct do_frame_info)))
		return -EFAULT;

	if (do_frame_info_val.pid != current->tgid)
		return -EACCES;

	if (check_limit_pid(do_frame_info_val.pid))
		return 0;

	check_timestamp(&do_frame_info_val.timestamp);

	spin_lock(&g_frame_queue_lock);
	g_frame_queue.head = (g_frame_queue.head + 1) % MAX_FRAME_INFO;
	if (g_frame_queue.head == g_frame_queue.rear)
		g_frame_queue.rear = (g_frame_queue.rear + 1) % MAX_FRAME_INFO;
	g_frame_queue.cmd_type[g_frame_queue.head] = CMD_TYPE_DO_FRAME;
	transfer_do_frame_info(&do_frame_info_val, &g_frame_queue.info[g_frame_queue.head]);
	atomic_or(EPOLL_EVENT_TYPE_FRAME, &g_epoll_event_type);
	spin_unlock(&g_frame_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);

	return 0;
}

static int xr_fbt_set_do_frame_end(void __user *uarg)
{
	struct do_frame_info do_frame_info_val;

	if (uarg == NULL)
		return -EINVAL;

	if (atomic_read(&g_screen_status) == SCREEN_STATUS_OFF)
		return 0;

	if (copy_from_user(&do_frame_info_val, uarg, sizeof(struct do_frame_info)))
		return -EFAULT;

	if (do_frame_info_val.pid != current->tgid)
		return -EACCES;

	if (check_limit_pid(do_frame_info_val.pid))
		return 0;

	check_timestamp(&do_frame_info_val.timestamp);

	spin_lock(&g_frame_queue_lock);
	g_frame_queue.head = (g_frame_queue.head + 1) % MAX_FRAME_INFO;
	if (g_frame_queue.head == g_frame_queue.rear)
		g_frame_queue.rear = (g_frame_queue.rear + 1) % MAX_FRAME_INFO;
	g_frame_queue.cmd_type[g_frame_queue.head] = CMD_TYPE_DO_FRAME_END;
	transfer_do_frame_info(&do_frame_info_val, &g_frame_queue.info[g_frame_queue.head]);
	atomic_or(EPOLL_EVENT_TYPE_FRAME, &g_epoll_event_type);
	spin_unlock(&g_frame_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);

	return 0;
}

static int xr_fbt_set_common_frame(void __user *uarg)
{
	struct common_frame_info common_frame_info_val;

	if (uarg == NULL)
		return -EINVAL;

	if (atomic_read(&g_screen_status) == SCREEN_STATUS_OFF)
		return 0;

	if (copy_from_user(&common_frame_info_val, uarg, sizeof(struct common_frame_info)))
		return -EFAULT;

	if (common_frame_info_val.pid != current->tgid)
		return -EACCES;

	if (check_limit_pid(common_frame_info_val.pid))
		return 0;

	check_timestamp(&common_frame_info_val.timestamp);

	spin_lock(&g_frame_queue_lock);
	g_frame_queue.head = (g_frame_queue.head + 1) % MAX_FRAME_INFO;
	if (g_frame_queue.head == g_frame_queue.rear)
		g_frame_queue.rear = (g_frame_queue.rear + 1) % MAX_FRAME_INFO;
	g_frame_queue.cmd_type[g_frame_queue.head] = CMD_TYPE_COMMON_FRAME;
	transfer_common_frame_info(&common_frame_info_val, &g_frame_queue.info[g_frame_queue.head]);
	atomic_or(EPOLL_EVENT_TYPE_FRAME, &g_epoll_event_type);
	spin_unlock(&g_frame_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);

	return 0;
}

static int xr_fbt_set_common_frame_end(void __user *uarg)
{
	struct common_frame_info common_frame_info_val;

	if (uarg == NULL)
		return -EINVAL;

	if (atomic_read(&g_screen_status) == SCREEN_STATUS_OFF)
		return 0;

	if (copy_from_user(&common_frame_info_val, uarg, sizeof(struct common_frame_info)))
		return -EFAULT;

	if (common_frame_info_val.pid != current->tgid)
		return -EACCES;

	if (check_limit_pid(common_frame_info_val.pid))
		return 0;

	check_timestamp(&common_frame_info_val.timestamp);

	spin_lock(&g_frame_queue_lock);
	g_frame_queue.head = (g_frame_queue.head + 1) % MAX_FRAME_INFO;
	if (g_frame_queue.head == g_frame_queue.rear)
		g_frame_queue.rear = (g_frame_queue.rear + 1) % MAX_FRAME_INFO;
	g_frame_queue.cmd_type[g_frame_queue.head] = CMD_TYPE_COMMON_FRAME_END;
	transfer_common_frame_info(&common_frame_info_val, &g_frame_queue.info[g_frame_queue.head]);
	atomic_or(EPOLL_EVENT_TYPE_FRAME, &g_epoll_event_type);
	spin_unlock(&g_frame_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);

	return 0;
}

static int xr_fbt_set_fps(void __user *uarg)
{
	struct fps_info fps_info_val;

	if (uarg == NULL)
		return -EINVAL;

	if (atomic_read(&g_screen_status) == SCREEN_STATUS_OFF)
		return 0;

	if (copy_from_user(&fps_info_val, uarg, sizeof(struct fps_info)))
		return -EFAULT;

	if (fps_info_val.pid <= 0)
		return -EINVAL;

	check_timestamp(&fps_info_val.timestamp);

	spin_lock(&g_fps_queue_lock);
	g_fps_queue.head = (g_fps_queue.head + 1) % MAX_FPS_INFO;
	if (g_fps_queue.head == g_fps_queue.rear)
		g_fps_queue.rear = (g_fps_queue.rear + 1) % MAX_FPS_INFO;
	fps_info_val.stored_timestamp = ktime_to_ns(ktime_get());
	g_fps_queue.info[g_fps_queue.head] = fps_info_val;
	atomic_or(EPOLL_EVENT_TYPE_FPS_INFO, &g_epoll_event_type);
	spin_unlock(&g_fps_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);

	return 0;
}

void xr_fbt_common_init(void)
{
	/* Register all xr_fbt commands */
	register_xr_fbt(CMD_SET_DEQUEUE_BUFFER, xr_fbt_set_dequeue_buffer);
	register_xr_fbt(CMD_SET_QUEUE_BUFFER, xr_fbt_set_queue_buffer);
	register_xr_fbt(CMD_SET_DO_FRAME, xr_fbt_set_doframe);
	register_xr_fbt(CMD_SET_DO_FRAME_END, xr_fbt_set_do_frame_end);
	register_xr_fbt(CMD_SET_COMMON_FRAME, xr_fbt_set_common_frame);
	register_xr_fbt(CMD_SET_COMMON_FRAME_END, xr_fbt_set_common_frame_end);
	register_xr_fbt(CMD_SET_FPS, xr_fbt_set_fps);
}
