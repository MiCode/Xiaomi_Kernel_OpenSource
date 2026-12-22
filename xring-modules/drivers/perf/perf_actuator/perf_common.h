/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#ifndef __PERF_COMMON_H__
#define __PERF_COMMON_H__

#include <linux/poll.h>
#include <linux/wait.h>

#define MAX_LIMIT_PID_NUM 10

struct limit_pid_info {
	int pid;
	int limit_time;
	int64_t timestamp;
};

struct limit_pid_list {
	int num;
	int pid[MAX_LIMIT_PID_NUM];
};

void perf_actuator_common_init(void);

void set_gpu_fence(int pid, int tid, uint64_t fence_addr, uint64_t seqno);
void set_hwc_fence_timestamp(int64_t timestamp, int index);
u32 get_poll_notify_type(void);
bool fetch_fence_id(uint64_t addr, int *fence_id, uint64_t seqno);
int add_limit_pid_to_list(int pid, struct limit_pid_list *limit_pid_list);
int remove_limit_pid_from_list(int pid, struct limit_pid_list *limit_pid_list);
void notify_limit_pid(struct limit_pid_info limit_pid_val, struct limit_pid_list *limit_pid_list);

extern wait_queue_head_t g_event_wait_queue;

#endif /* __PERF_COMMON_H__ */
