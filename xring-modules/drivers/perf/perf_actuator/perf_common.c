// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#include <uapi/linux/sched/types.h>
#include <linux/file.h>
#include <linux/ktime.h>
#include <linux/sched/cputime.h>
#include <linux/sched/prio.h>
#include <linux/sched.h>
#include <linux/arm-smccc.h>
#include <soc/xring/perf_actuator.h>
#include <soc/xring/xr-clk-provider.h>
#include <dt-bindings/xring/common/xhee_hvc/hvc_id.h>
#include <soc/xring/xhee_status.h>
#include "perf_fbt.h"
#include "perf_common.h"
#include "perf_pg.h"

#define TID_ADDR_SHIFT 48

DECLARE_WAIT_QUEUE_HEAD(g_event_wait_queue);
atomic_t g_epoll_event_type = ATOMIC_INIT(0);
atomic_t g_screen_status = ATOMIC_INIT(SCREEN_STATUS_ON);
atomic_t g_hwc_fence_enabled = ATOMIC_INIT(0);  // HWC fence 上报开关，默认关闭

/* use cap to track the difference of the ioctl cmd */
enum {
	CAP_AI_SCHED_COMM_CMD = 0,
	CAP_RTG_CMD,
	CAP_RT_TRACKER_CMD,
};

enum sg_xhee_task_type {
	SG_XHEE_GET_REGULATE_RES = 0,
	SG_XHEE_GET_DISCOUNT_COEF,
};

struct sched_prio {
	pid_t pid;
	int priority;
};

#define SG_REGULATE_ARGS_NUM	8

uint64_t mix_tid_and_addr(int pid, uint64_t addr)
{
	return addr ^ (((uint64_t)pid) << TID_ADDR_SHIFT);
}

struct frame_regulate_info {
	uint64_t args[SG_REGULATE_ARGS_NUM];
};

#define MAX_LAYER_NUM 8
struct sf_info {
	int64_t timestamp; // vsync-sf
	int component_dur_us;
	int sf_pid;
	int layer_num;
	int64_t stored_timestamp;
	int owner_pids[MAX_LAYER_NUM];
	int layer_ids[MAX_LAYER_NUM];
	int pending_bufs[MAX_LAYER_NUM];
	int64_t vsync_period;
	int64_t real_time_stamp;
};

#define MAX_FENCE_INFO 20
#define MAX_SF_INFO 5
#define MAX_LIMIT_PID_INFO 10

struct fence_info {
	int pid;
	int tid;
	int fence_id;
	int index;
	int64_t timestamp;
	int64_t stored_timestamp;
};

struct fence_info_queue {
	int head;
	int rear;
	int fence_type[MAX_FENCE_INFO];
	struct fence_info info[MAX_FENCE_INFO];
};

struct sf_info_queue {
	int head;
	int rear;
	struct sf_info info[MAX_SF_INFO];
};

struct limit_pid_info_queue {
	int head;
	int rear;
	struct limit_pid_list list;
	struct limit_pid_info info[MAX_LIMIT_PID_INFO];
};

struct frame_info_queue g_frame_queue = {0};
struct fps_info_queue g_fps_queue = {0};
DEFINE_SPINLOCK(g_frame_queue_lock);
DEFINE_SPINLOCK(g_fps_queue_lock);
DEFINE_SPINLOCK(g_fence_id_queue_lock);
int g_next_fence_id;
struct fence_entry g_fence_table[MAX_FENCE_ENTRIES] = {0};

static struct fence_info_queue g_fence_queue = {0};
static struct sf_info_queue g_sf_queue = {0};
static struct limit_pid_info_queue g_limit_pid_queue = {0};
static struct limit_pid_list g_limit_pid_list = {0};
static DEFINE_SPINLOCK(g_fence_queue_lock);
static DEFINE_SPINLOCK(g_sf_queue_lock);
static DEFINE_SPINLOCK(g_limit_pid_queue_lock);
static DEFINE_SPINLOCK(g_limit_pid_list_lock);

#define CMD_GET_DEV_CAP	PERF_R_CMD(GET_DEV_CAP, unsigned long)
#define CMD_SET_SCHED_PRIO	PERF_W_CMD(SET_SCHED_PRIO, struct sched_prio)
#define CMD_GET_REGULATE_RES	PERF_R_CMD(GET_REGULATE_RES, struct frame_regulate_info)
#define CMD_GET_DISCOUNT_COEF	PERF_R_CMD(GET_DISCOUNT_COEF, struct frame_regulate_info)
#define CMD_SET_PERI_RATE	PERF_W_CMD(SET_PERI_RATE, unsigned int)

#define CMD_GET_FENCE_QUEUE	PERF_R_CMD(GET_FENCE_QUEUE, struct fence_info_queue)
#define CMD_SET_VSYNC_SF	PERF_W_CMD(SET_VSYNC_SF, struct sf_info)
#define CMD_SET_LIMIT_PID	PERF_W_CMD(SET_LIMIT_PID, struct limit_pid_info)

#define CMD_GET_FRAME_QUEUE	PERF_R_CMD(GET_FRAME_QUEUE, struct frame_info_queue)
#define CMD_GET_SF_QUEUE	PERF_R_CMD(GET_SF_QUEUE, struct sf_info_queue)
#define CMD_GET_FPS_QUEUE	PERF_R_CMD(GET_FPS_QUEUE, struct fps_info_queue)
#define CMD_GET_LIMIT_PID_QUEUE	PERF_R_CMD(GET_LIMIT_PID_QUEUE, struct limit_pid_info_queue)

#define CMD_SET_SCREEN_STATUS PERF_W_CMD(SET_SCREEN_STATUS, int)

void check_timestamp(int64_t *timestamp)
{
	int64_t cur_time = ktime_to_ns(ktime_get());

	if (*timestamp > cur_time)
		*timestamp = cur_time;
}

static int perf_actuator_get_dev_cap(void __user *uarg)
{
	unsigned long cap = 0;

	if (uarg == NULL)
		return -EINVAL;

	cap |= BIT(CAP_AI_SCHED_COMM_CMD);
	cap |= BIT(CAP_RTG_CMD);
	cap |= BIT(CAP_RT_TRACKER_CMD);

	if (copy_to_user(uarg, &cap, sizeof(unsigned long)))
		return -EFAULT;

	return 0;
}

static int perf_actuator_set_sched_prio(void __user *uarg)
{
	struct sched_prio sched_val;
	struct task_struct *task = NULL;
	struct sched_param param;
	int policy;
	int ret;
	int nice;

	if (uarg == NULL)
		return -EINVAL;

	if (copy_from_user(&sched_val, uarg, sizeof(struct sched_prio)))
		return -EFAULT;

	if (sched_val.priority >= 140 || sched_val.priority < 0)
		return -EFAULT;

	param.sched_priority = sched_val.priority;
	if (param.sched_priority >= 100) {
		nice = PRIO_TO_NICE(param.sched_priority);
		policy = SCHED_NORMAL;
		param.sched_priority = 0;
	} else {
		policy = SCHED_FIFO;
		param.sched_priority = 100 - param.sched_priority;
	}

	rcu_read_lock();
	task = find_task_by_vpid(sched_val.pid);
	if (task == NULL) {
		rcu_read_unlock();
		return -ENOENT;
	}

	ret = sched_setscheduler_nocheck(task, policy, &param);
	if (param.sched_priority == 0)
		set_user_nice(task, nice);
	rcu_read_unlock();

	return ret;
}

static int xhee_hvc_regulate(struct frame_regulate_info *frame_info_val, enum sg_xhee_task_type type)
{
	/* check whether xhee is enabled */
	if (!xhee_status_enabled()) {
		pr_err("perf_actuator: xhee is disabled, so regulator would not visit hvc\n");
		return -EINVAL;
	}

	struct arm_smccc_res res = { 0ULL };

	/* regulate in xhee */
	switch (type) {
	case SG_XHEE_GET_REGULATE_RES:
		arm_smccc_hvc(FID_XHEE_SCHEDGENIUS_REGULATE, frame_info_val->args[1], frame_info_val->args[2],
			frame_info_val->args[3], frame_info_val->args[4], frame_info_val->args[5],
			frame_info_val->args[6], frame_info_val->args[7], &res);
		break;
	case SG_XHEE_GET_DISCOUNT_COEF:
		arm_smccc_hvc(FID_XHEE_SCHEDGENIUS_DISCOUNT, frame_info_val->args[1], frame_info_val->args[2],
			frame_info_val->args[3], frame_info_val->args[4], frame_info_val->args[5],
			frame_info_val->args[6], frame_info_val->args[7], &res);
		break;
	default:
		pr_err("perf_actuator: hvc does not support this task type\n");
		return -EINVAL;
	}

	if (res.a0 != 0) {
		pr_err("perf_actuator: hvc does not return success value\n");
		return -EINVAL;
	}

	frame_info_val->args[1] = res.a1;
	frame_info_val->args[2] = res.a2;
	frame_info_val->args[3] = res.a3;

	return 0;
}

static int perf_actuator_sg_regulate(void __user *uarg)
{
	struct frame_regulate_info frame_info_val = { 0ULL };

	if (uarg == NULL)
		return -EINVAL;

	if (copy_from_user(&frame_info_val, uarg, sizeof(struct frame_regulate_info)))
		return -EFAULT;

	int ret = xhee_hvc_regulate(&frame_info_val, SG_XHEE_GET_REGULATE_RES);

	if (ret != 0)
		return ret;

	if (copy_to_user(uarg, &frame_info_val, sizeof(struct frame_regulate_info)))
		ret = -EFAULT;

	return ret;
}

static int perf_actuator_get_discount_coef(void __user *uarg)
{
	struct frame_regulate_info picked_freq_comb_info = { 0ULL };

	if (uarg == NULL)
		return -EINVAL;

	if (copy_from_user(&picked_freq_comb_info, uarg, sizeof(struct frame_regulate_info)))
		return -EFAULT;

	int ret = xhee_hvc_regulate(&picked_freq_comb_info, SG_XHEE_GET_DISCOUNT_COEF);

	if (ret != 0)
		return ret;

	if (copy_to_user(uarg, &picked_freq_comb_info, sizeof(struct frame_regulate_info)))
		ret = -EFAULT;

	return ret;
}

static int perf_actuator_set_peri_rate(void __user *uarg)
{
	unsigned int rate = 0;

	if (uarg == NULL)
		return -EINVAL;

	if (copy_from_user(&rate, uarg, sizeof(unsigned int)))
		return -EFAULT;

	return peribus_set_rate(0, rate);
}

static inline bool is_expired(ktime_t now, ktime_t ts)
{
	ktime_t delta = ktime_sub(now, ts);

	return ktime_to_ns(delta) > 5000000000LL;  // 5s == 5e9 ns
}

int insert_fence_addr(uint64_t addr, uint64_t seqno, bool is_queue)
{	int created_idx = -1, oldest_idx = -1;
	ktime_t oldest_time = KTIME_MAX;
	ktime_t now;
	int i;

	// Step 1. find an empty slot
	for (i = 0; i < MAX_FENCE_ENTRIES; i++) {
		if (g_fence_table[i].fence_id < 0) {
			created_idx = i;
			break;
		}
	}

	// Step 2. if no empty slot, clear all expired items
	now = ktime_get();
	if (created_idx < 0) {
		for (i = MAX_FENCE_ENTRIES - 1; i >= 0; i--) {
			if (is_expired(now, g_fence_table[i].timestamp)) {
				g_fence_table[i].fence_id = -1;
				created_idx = i;
			}
		}
	}

	// Step 3. if still no empty slot, instead the oldest item
	if (created_idx < 0) {
		for (i = 0; i < MAX_FENCE_ENTRIES; i++) {
			if (ktime_before(g_fence_table[i].timestamp, oldest_time)) {
				oldest_time = g_fence_table[i].timestamp;
				oldest_idx = i;
			}
		}
		created_idx = oldest_idx;
	}

	g_fence_table[created_idx].addr = addr;
	g_fence_table[created_idx].seqno = seqno;
	g_fence_table[created_idx].timestamp = ktime_to_ns(ktime_get());
	g_fence_table[created_idx].fence_id = g_next_fence_id;
	if (is_queue)
		g_fence_table[created_idx].fence_type = FENCE_TYPE_QUEUE;
	else
		g_fence_table[created_idx].fence_type = FENCE_TYPE_GPU;
	g_next_fence_id = (g_next_fence_id + 1) % MAX_FENCE_ID;
	return g_fence_table[created_idx].fence_id;
}

bool fetch_fence_id(uint64_t addr, int *fence_id, uint64_t seqno)
{
	int i;
	*fence_id = -1;

	spin_lock(&g_fence_id_queue_lock);
	for (i = 0; i < MAX_FENCE_ENTRIES; i++) {
		if (g_fence_table[i].fence_id >= 0 && g_fence_table[i].addr == addr) {
			if (g_fence_table[i].fence_type == FENCE_TYPE_GPU || g_fence_table[i].seqno != seqno) {
				// recover with new info
				g_fence_table[i].seqno = seqno;
				g_fence_table[i].fence_id = g_next_fence_id;
				g_fence_table[i].fence_type = FENCE_TYPE_GPU;
				g_fence_table[i].timestamp = ktime_to_ns(ktime_get());
				*fence_id = g_next_fence_id;
				g_next_fence_id = (g_next_fence_id + 1) % MAX_FENCE_ID;
				spin_unlock(&g_fence_id_queue_lock);
				return false;
			}
			// matched with queue
			*fence_id = g_fence_table[i].fence_id;
			g_fence_table[i].fence_id = -1;
			spin_unlock(&g_fence_id_queue_lock);
			return true;
		}
	}
	*fence_id = insert_fence_addr(addr, seqno, false);
	spin_unlock(&g_fence_id_queue_lock);
	return false;
}

void transfer_draw_frame_info(struct draw_frame_info *draw_frame, struct frame_info *frame)
{
	memset(frame, 0, sizeof(struct frame_info));
	frame->frame_type = FRAME_TYPE_DRAW_FRAME;
	frame->pid = draw_frame->pid;
	frame->tid = draw_frame->tid;
	frame->layer_id = draw_frame->layer_id;
	frame->frame_id = draw_frame->frame_id;
	frame->fence_id = draw_frame->fence_id;
	frame->buffer_num = draw_frame->buffer_num;
	frame->exp_dur_us = draw_frame->exp_dur_us;
	frame->flags = draw_frame->flags;
	frame->layer_hash = draw_frame->layer_hash;
	frame->timestamp = draw_frame->timestamp;
	frame->stored_timestamp = ktime_to_ns(ktime_get());
}

void transfer_do_frame_info(struct do_frame_info *do_frame, struct frame_info *frame)
{
	memset(frame, 0, sizeof(struct frame_info));
	frame->frame_type = FRAME_TYPE_DO_FRAME;
	frame->pid = do_frame->pid;
	frame->tid = do_frame->tid;
	frame->frame_id = do_frame->frame_id;
	frame->frame_dur_us = do_frame->frame_dur_us;
	frame->input_dur_us = do_frame->input_dur_us;
	frame->animation_dur_us = do_frame->animation_dur_us;
	frame->traversal_dur_us = do_frame->traversal_dur_us;
	frame->exp_dur_us = do_frame->exp_dur_us;
	frame->timestamp = do_frame->timestamp;
	frame->stored_timestamp = ktime_to_ns(ktime_get());
}

void transfer_common_frame_info(struct common_frame_info *common_frame, struct frame_info *frame)
{
	memset(frame, 0, sizeof(struct frame_info));
	frame->frame_type = common_frame->frame_type;
	frame->pid = common_frame->pid;
	frame->tid = common_frame->tid;
	frame->layer_id = common_frame->layer_id;
	frame->frame_id = common_frame->frame_id;
	frame->buffer_num = common_frame->buffer_num;
	frame->frame_dur_us = common_frame->frame_dur_us;
	frame->exp_dur_us = common_frame->exp_dur_us;
	frame->timestamp = common_frame->timestamp;
	frame->stored_timestamp = ktime_to_ns(ktime_get());
}

bool check_limit_pid(int pid)
{
	int i;

	spin_lock(&g_limit_pid_list_lock);

	for (i = 0; i < MAX_LIMIT_PID_NUM; i++) {
		if (g_limit_pid_list.pid[i] == pid) {
			spin_unlock(&g_limit_pid_list_lock);
			return true;
		}
		if (g_limit_pid_list.pid[i] == 0)
			break;
	}
	spin_unlock(&g_limit_pid_list_lock);
	return false;
}

static int perf_actuator_set_vsync_sf(void __user *uarg)
{
	struct sf_info sf_info_val;

	if (uarg == NULL)
		return -EINVAL;

	if (atomic_read(&g_screen_status) == SCREEN_STATUS_OFF)
		return 0;

	if (copy_from_user(&sf_info_val, uarg, sizeof(struct sf_info)))
		return -EFAULT;

	if (sf_info_val.sf_pid < 0)
		return -EINVAL;

	for (int i = 0; i < sf_info_val.layer_num && i < MAX_LAYER_NUM; i++) {
		if (check_limit_pid(sf_info_val.owner_pids[i])) {
			sf_info_val.owner_pids[i] = -1;
			sf_info_val.layer_ids[i] = -1;
		}
	}

	check_timestamp(&sf_info_val.timestamp);

	spin_lock(&g_sf_queue_lock);
	g_sf_queue.head = (g_sf_queue.head + 1) % MAX_SF_INFO;
	if (g_sf_queue.head == g_sf_queue.rear)
		g_sf_queue.rear = (g_sf_queue.rear + 1) % MAX_SF_INFO;
	sf_info_val.stored_timestamp = ktime_to_ns(ktime_get());
	g_sf_queue.info[g_sf_queue.head] = sf_info_val;
	atomic_or(EPOLL_EVENT_TYPE_SF_INFO, &g_epoll_event_type);
	spin_unlock(&g_sf_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);

	return 0;
}

void set_gpu_fence(int pid, int tid, uint64_t fence_addr, uint64_t seqno)
{
	int fence_id;
	bool matched;
	int64_t now_time;

	if (atomic_read(&g_screen_status) == SCREEN_STATUS_OFF)
		return;

	if (!atomic_read(&g_hwc_fence_enabled))
		return;

	if (check_limit_pid(pid))
		return;

	if (unlikely(seqno == 0))
		return;

	fence_addr = mix_tid_and_addr(pid, fence_addr);
	matched = fetch_fence_id(fence_addr, &fence_id, seqno);
	if (!matched)
		return;

	spin_lock(&g_fence_queue_lock);
	now_time = ktime_to_ns(ktime_get());
	g_fence_queue.head = (g_fence_queue.head + 1) % MAX_FENCE_INFO;
	if (g_fence_queue.head == g_fence_queue.rear)
		g_fence_queue.rear = (g_fence_queue.rear + 1) % MAX_FENCE_INFO;
	g_fence_queue.fence_type[g_fence_queue.head] = FENCE_TYPE_GPU;
	g_fence_queue.info[g_fence_queue.head].pid = pid;
	g_fence_queue.info[g_fence_queue.head].tid = tid;
	g_fence_queue.info[g_fence_queue.head].fence_id = fence_id;
	g_fence_queue.info[g_fence_queue.head].index = 0;
	g_fence_queue.info[g_fence_queue.head].timestamp = now_time;
	g_fence_queue.info[g_fence_queue.head].stored_timestamp = now_time;
	atomic_or(EPOLL_EVENT_TYPE_FENCE, &g_epoll_event_type);
	spin_unlock(&g_fence_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);
}

void set_hwc_fence_timestamp(int64_t timestamp, int index)
{
	if (atomic_read(&g_screen_status) == SCREEN_STATUS_OFF)
		return;
	if (!atomic_read(&g_hwc_fence_enabled))
		return;

	check_timestamp(&timestamp);
	spin_lock(&g_fence_queue_lock);
	int64_t now_time = ktime_to_ns(ktime_get());

	g_fence_queue.head = (g_fence_queue.head + 1) % MAX_FENCE_INFO;
	if (g_fence_queue.head == g_fence_queue.rear)
		g_fence_queue.rear = (g_fence_queue.rear + 1) % MAX_FENCE_INFO;
	g_fence_queue.fence_type[g_fence_queue.head] = FENCE_TYPE_HWC;
	g_fence_queue.info[g_fence_queue.head].pid = 0;
	g_fence_queue.info[g_fence_queue.head].fence_id = 0;
	g_fence_queue.info[g_fence_queue.head].index = index;
	g_fence_queue.info[g_fence_queue.head].timestamp = timestamp;
	g_fence_queue.info[g_fence_queue.head].stored_timestamp = now_time;
	atomic_or(EPOLL_EVENT_TYPE_FENCE, &g_epoll_event_type);
	spin_unlock(&g_fence_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);
}

static int perf_actuator_get_fence_queue(void __user *uarg)
{
	struct fence_info_queue temp_queue;

	if (uarg == NULL)
		return -EINVAL;

	spin_lock(&g_fence_queue_lock);
	temp_queue = g_fence_queue;
	g_fence_queue.rear = g_fence_queue.head;
	atomic_andnot(EPOLL_EVENT_TYPE_FENCE, &g_epoll_event_type);
	spin_unlock(&g_fence_queue_lock);

	if (copy_to_user(uarg, &temp_queue, sizeof(struct fence_info_queue)))
		return -EFAULT;

	return 0;
}

static int perf_actuator_get_frame_queue(void __user *uarg)
{
	struct frame_info_queue temp_queue;

	if (uarg == NULL)
		return -EINVAL;

	spin_lock(&g_frame_queue_lock);
	temp_queue = g_frame_queue;
	g_frame_queue.rear = g_frame_queue.head;
	atomic_andnot(EPOLL_EVENT_TYPE_FRAME, &g_epoll_event_type);
	spin_unlock(&g_frame_queue_lock);

	if (copy_to_user(uarg, &temp_queue, sizeof(struct frame_info_queue)))
		return -EFAULT;

	return 0;
}

static int perf_actuator_get_sf_queue(void __user *uarg)
{
	struct sf_info_queue temp_queue;

	if (uarg == NULL)
		return -EINVAL;

	spin_lock(&g_sf_queue_lock);
	temp_queue = g_sf_queue;
	g_sf_queue.rear = g_sf_queue.head;
	atomic_andnot(EPOLL_EVENT_TYPE_SF_INFO, &g_epoll_event_type);
	spin_unlock(&g_sf_queue_lock);

	if (copy_to_user(uarg, &temp_queue, sizeof(struct sf_info_queue)))
		return -EFAULT;

	return 0;
}

static int perf_actuator_get_fps_queue(void __user *uarg)
{
	struct fps_info_queue temp_queue;

	if (uarg == NULL)
		return -EINVAL;

	spin_lock(&g_fps_queue_lock);
	temp_queue = g_fps_queue;
	g_fps_queue.rear = g_fps_queue.head;
	atomic_andnot(EPOLL_EVENT_TYPE_FPS_INFO, &g_epoll_event_type);
	spin_unlock(&g_fps_queue_lock);

	if (copy_to_user(uarg, &temp_queue, sizeof(struct fps_info_queue)))
		return -EFAULT;

	return 0;
}

int add_limit_pid_to_list(int pid, struct limit_pid_list *limit_pid_list)
{
	int index = -1;
	int i;

	spin_lock(&g_limit_pid_list_lock);
	for (i = 0; i < g_limit_pid_list.num; i++) {
		if (g_limit_pid_list.pid[i] == pid) {
			index = i;
			break;
		}
	}
	if (index == -1 && g_limit_pid_list.num >= MAX_LIMIT_PID_NUM) {
		spin_unlock(&g_limit_pid_list_lock);
		pr_err("limit pid num is full!\n");
		return -EINVAL;
	}
	if (index == -1) {
		g_limit_pid_list.pid[g_limit_pid_list.num] = pid;
		g_limit_pid_list.num++;
	}
	*limit_pid_list = g_limit_pid_list;
	spin_unlock(&g_limit_pid_list_lock);
	return 0;
}

int remove_limit_pid_from_list(int pid, struct limit_pid_list *limit_pid_list)
{
	int index = -1;
	int i;

	spin_lock(&g_limit_pid_list_lock);

	for (i = 0; i < g_limit_pid_list.num; i++) {
		if (g_limit_pid_list.pid[i] == pid) {
			index = i;
			break;
		}
	}
	if (index == -1) {
		spin_unlock(&g_limit_pid_list_lock);
		return 0;
	}
	for (i = index; i < g_limit_pid_list.num - 1; i++)
		g_limit_pid_list.pid[i] = g_limit_pid_list.pid[i + 1];
	g_limit_pid_list.pid[g_limit_pid_list.num - 1] = 0;
	g_limit_pid_list.num--;
	*limit_pid_list = g_limit_pid_list;
	spin_unlock(&g_limit_pid_list_lock);
	return 0;
}

void notify_limit_pid(struct limit_pid_info limit_pid_val, struct limit_pid_list *limit_pid_list)
{
	spin_lock(&g_limit_pid_queue_lock);
	g_limit_pid_queue.head = (g_limit_pid_queue.head + 1) % MAX_LIMIT_PID_INFO;
	if (g_limit_pid_queue.head == g_limit_pid_queue.rear)
		g_limit_pid_queue.rear = (g_limit_pid_queue.rear + 1) % MAX_LIMIT_PID_INFO;
	g_limit_pid_queue.info[g_limit_pid_queue.head] = limit_pid_val;
	g_limit_pid_queue.list = *limit_pid_list;
	atomic_or(EPOLL_EVENT_TYPE_LIMIT_PID, &g_epoll_event_type);
	spin_unlock(&g_limit_pid_queue_lock);
	wake_up_interruptible(&g_event_wait_queue);
}

static int perf_actuator_set_limit_pid(void __user *uarg)
{
	struct limit_pid_info limit_pid_val;
	struct limit_pid_list limit_pid_list;
	int ret;

	if (uarg == NULL)
		return -EINVAL;

	if (copy_from_user(&limit_pid_val, uarg, sizeof(struct limit_pid_info)))
		return -EFAULT;

	if (limit_pid_val.pid <= 0)
		return -EINVAL;

	check_timestamp(&limit_pid_val.timestamp);

	if (limit_pid_val.limit_time == 0)
		ret = remove_limit_pid_from_list(limit_pid_val.pid, &limit_pid_list);
	else
		ret = add_limit_pid_to_list(limit_pid_val.pid, &limit_pid_list);
	if (ret != 0)
		return ret;

	notify_limit_pid(limit_pid_val, &limit_pid_list);

	return 0;
}

static int perf_actuator_set_screen_status(void __user *uarg)
{
	int target_status;

	if (uarg == NULL)
		return -EINVAL;

	if (copy_from_user(&target_status, uarg, sizeof(int)))
		return -EFAULT;

	if (atomic_read(&g_screen_status) == target_status) {
		pr_warn("target screen status is same with current: %d", target_status);
		return -EFAULT;
	}

	atomic_set(&g_screen_status, target_status);

	return 0;
}

static int perf_actuator_set_hwc_fence_ctrl(void __user *uarg)
{
	struct hwc_fence_ctrl ctrl;

	if (uarg == NULL)
		return -EINVAL;

	if (copy_from_user(&ctrl, uarg, sizeof(ctrl)))
		return -EFAULT;

	atomic_set(&g_hwc_fence_enabled, ctrl.enable ? 1 : 0);

	return 0;
}

static int perf_actuator_get_limit_pid_queue(void __user *uarg)
{
	struct limit_pid_info_queue temp_queue;

	if (uarg == NULL)
		return -EINVAL;

	spin_lock(&g_limit_pid_queue_lock);
	temp_queue = g_limit_pid_queue;
	g_limit_pid_queue.rear = g_limit_pid_queue.head;
	atomic_andnot(EPOLL_EVENT_TYPE_LIMIT_PID, &g_epoll_event_type);
	spin_unlock(&g_limit_pid_queue_lock);

	if (copy_to_user(uarg, &temp_queue, sizeof(struct limit_pid_info_queue)))
		return -EFAULT;

	return 0;
}

u32 get_poll_notify_type(void)
{
	return atomic_read(&g_epoll_event_type);
}

static void init_epoll_data(void)
{
	int i;

	spin_lock(&g_fence_queue_lock);
	g_fence_queue.head = -1;
	g_fence_queue.rear = -1;
	spin_unlock(&g_fence_queue_lock);

	spin_lock(&g_frame_queue_lock);
	g_frame_queue.head = -1;
	g_frame_queue.rear = -1;
	spin_unlock(&g_frame_queue_lock);

	spin_lock(&g_sf_queue_lock);
	g_sf_queue.head = -1;
	g_sf_queue.rear = -1;
	spin_unlock(&g_sf_queue_lock);

	spin_lock(&g_fps_queue_lock);
	g_fps_queue.head = -1;
	g_fps_queue.rear = -1;
	spin_unlock(&g_fps_queue_lock);

	spin_lock(&g_limit_pid_queue_lock);
	g_limit_pid_queue.head = -1;
	g_limit_pid_queue.rear = -1;
	spin_unlock(&g_limit_pid_queue_lock);

	spin_lock(&g_fence_id_queue_lock);
	for (i = 0; i < MAX_FENCE_ENTRIES; i++)
		g_fence_table[i].fence_id = -1;
	spin_unlock(&g_fence_id_queue_lock);
}

void perf_actuator_common_init(void)
{
	register_perf_actuator(CMD_GET_DEV_CAP, perf_actuator_get_dev_cap);
	register_perf_actuator(CMD_SET_SCHED_PRIO, perf_actuator_set_sched_prio);
	register_perf_actuator(CMD_GET_FENCE_QUEUE, perf_actuator_get_fence_queue);
	register_perf_actuator(CMD_SET_VSYNC_SF, perf_actuator_set_vsync_sf);
	register_perf_actuator(CMD_GET_FRAME_QUEUE, perf_actuator_get_frame_queue);
	register_perf_actuator(CMD_GET_SF_QUEUE, perf_actuator_get_sf_queue);
	register_perf_actuator(CMD_GET_FPS_QUEUE, perf_actuator_get_fps_queue);
	register_perf_actuator(CMD_GET_LIMIT_PID_QUEUE, perf_actuator_get_limit_pid_queue);
	register_perf_actuator(CMD_SET_LIMIT_PID, perf_actuator_set_limit_pid);
	register_perf_actuator(CMD_SET_SCREEN_STATUS, perf_actuator_set_screen_status);
	register_perf_actuator(CMD_SET_HWC_FENCE_CTRL, perf_actuator_set_hwc_fence_ctrl);
	if (xhee_status_enabled()) {
		register_perf_actuator(CMD_GET_REGULATE_RES, perf_actuator_sg_regulate);
		register_perf_actuator(CMD_GET_DISCOUNT_COEF, perf_actuator_get_discount_coef);
	}
	register_perf_actuator(CMD_SET_PERI_RATE, perf_actuator_set_peri_rate);
	init_epoll_data();
	perf_pg_init();
}
