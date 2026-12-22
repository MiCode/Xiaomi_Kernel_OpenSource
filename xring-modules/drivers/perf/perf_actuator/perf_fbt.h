/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef PERF_FBT_H
#define PERF_FBT_H

#include <linux/init.h>
#include <linux/sync_file.h>

struct draw_frame_info {
	int pid;
	int tid;
	int layer_id;
	int64_t frame_id;
	int fence_id;
	int buffer_num;
	int exp_dur_us;
	int flags;
	int64_t layer_hash;
	int64_t timestamp;
};

struct do_frame_info {
	int pid;
	int tid;
	int64_t frame_id;
	int frame_dur_us;
	int input_dur_us;
	int animation_dur_us;
	int traversal_dur_us;
	int exp_dur_us;
	int64_t timestamp;
};

struct common_frame_info {
	int frame_type;
	int pid;
	int tid;
	int layer_id;
	int64_t frame_id;
	int buffer_num;
	int frame_dur_us;
	int exp_dur_us;
	int64_t timestamp;
};

struct frame_info {
	int frame_type;
	int pid;
	int tid;
	int64_t frame_id;
	int layer_id;
	int fence_id;
	int buffer_num;
	int exp_dur_us;
	int frame_dur_us;
	int input_dur_us;
	int animation_dur_us;
	int traversal_dur_us;
	int flags;
	int64_t layer_hash;
	int64_t timestamp;
	int64_t stored_timestamp;
};

struct fps_info {
	int pid;
	int layer_id;
	int scaled_fps;
	int64_t timestamp;
	int64_t stored_timestamp;
};

#define MAX_FRAME_INFO 20
#define MAX_FPS_INFO 5

#define MAX_FENCE_ENTRIES 128
#define MAX_FENCE_ID 1024
#define SIGNALED_BEFORE_QUEUE 2

#define EPOLL_EVENT_TYPE_FENCE 0x1
#define EPOLL_EVENT_TYPE_FRAME 0x2
#define EPOLL_EVENT_TYPE_SF_INFO 0x4
#define EPOLL_EVENT_TYPE_FPS_INFO 0x8
#define EPOLL_EVENT_TYPE_LIMIT_PID 0x10

struct frame_info_queue {
	int head;
	int rear;
	int cmd_type[MAX_FRAME_INFO];
	struct frame_info info[MAX_FRAME_INFO];
};

struct fps_info_queue {
	int head;
	int rear;
	struct fps_info info[MAX_FPS_INFO];
};

struct fence_entry {
	uint64_t addr;
	uint64_t seqno;
	ktime_t timestamp;
	int fence_id;
	int fence_type;
};

enum cmd_type {
	CMD_TYPE_DEQUEUE_BUFFER = 0,
	CMD_TYPE_QUEUE_BUFFER,
	CMD_TYPE_DO_FRAME,
	CMD_TYPE_DO_FRAME_END,
	CMD_TYPE_COMMON_FRAME,
	CMD_TYPE_COMMON_FRAME_END,
	CMD_TYPE_HWC_FENCE,
};

enum frame_info_type {
	FRAME_TYPE_DRAW_FRAME = 0,
	FRAME_TYPE_DO_FRAME,
	FRAME_TYPE_CAMERA_ONLINE,
	FRAME_TYPE_CAMERA_OFFLINE,
	FRAME_TYPE_HWC_FENCE,
};

enum fence_type {
	FENCE_TYPE_GPU = 0,
	FENCE_TYPE_HWC,
	FENCE_TYPE_QUEUE,
};

enum screen_status {
	SCREEN_STATUS_OFF,
	SCREEN_STATUS_ON,
};

extern atomic_t g_epoll_event_type;
extern atomic_t g_screen_status;
extern struct frame_info_queue g_frame_queue;
extern struct fps_info_queue g_fps_queue;
extern spinlock_t g_frame_queue_lock;
extern spinlock_t g_fps_queue_lock;
extern spinlock_t g_fence_id_queue_lock;
extern int g_next_fence_id;
extern struct fence_entry g_fence_table[MAX_FENCE_ENTRIES];

int __init xr_fbt_dev_init(void);
void __exit xr_fbt_dev_exit(void);
void check_timestamp(int64_t *timestamp);
void transfer_do_frame_info(struct do_frame_info *do_frame, struct frame_info *frame);
void transfer_draw_frame_info(struct draw_frame_info *draw_frame, struct frame_info *frame);
void transfer_common_frame_info(struct common_frame_info *common_frame, struct frame_info *frame);
uint64_t mix_tid_and_addr(int pid, uint64_t addr);
bool check_limit_pid(int pid);
void xr_fbt_common_init(void);
int insert_fence_addr(uint64_t addr, uint64_t seqno, bool is_queue);
int create_fence_id(uint64_t addr, int64_t timestamp, uint64_t seqno);

#endif
