/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: pmt driver
 */

#ifndef _LINUX_PMT_H
#define _LINUX_PMT_H

#ifdef pr_fmt
#undef pr_fmt
#define pr_fmt(fmt)				 "PMT: " fmt
#endif

#include <linux/sched/smt.h>
#include <linux/sched/cputime.h>
#include <linux/sched.h>
#include <kernel/sched/sched.h>
#include <soc/xring/securelib/securec.h>

#define PMT_EVENT_OVERFLOW	(~0ULL)
#define PMT_RESET_MT_INFO	0x01
#define PMT_PREV_MODE		0x02
#define PMT_TASK_SWITCH	0x04
#define PMT_TASK_TICK		0x08
#define PMT_TASK_FORCEIDLE	0x10
#define PMT_CONTEXT_ROTATE	0x20
#define PMT_ARM_IRQ		0x40
#define PMT_TASK_EVENT	0x80

enum smt_mode {
	ST_MODE = 0,
	ST_IDLE_MODE = 0,
	ST_HOTPULG_MODE = 0,
	SMT_MODE = 1,
	NR_SMT_MODE,
	NO_SMT_MODE,
};

#define PMT_PEVENT_NUM		25
#define PMT_FEVENT_NUM		25
#define PMT_EVENT_GROUP_TERMINATOR	-1
#define PMT_EVENT_FINAL_TERMINATOR	-2

#define for_each_pmt_pevents(index, events) \
	for (index = 0; events != NULL && index < PMT_PEVENT_NUM && \
	     events[index] != PMT_EVENT_FINAL_TERMINATOR; index++)

#define for_each_pmt_fevents(index, events) \
	for (index = 0; events != NULL && index < PMT_FEVENT_NUM && \
	     events[index] != PMT_EVENT_FINAL_TERMINATOR; index++)

enum pmt_window_policy {
	WINDOW_POLICY_LATEST = 0,
	WINDOW_POLICY_RECENT,
	WINDOW_POLICY_AVERAGE,
	NR_WINDOW_POLICY,
};

struct pmt_event_pcount {
	u64 data[PMT_PEVENT_NUM];
};

struct pmt_event_fcount {
	u64 data[PMT_FEVENT_NUM];
};

struct pmt_event_count {
	struct pmt_event_pcount pcount;
	struct pmt_event_fcount fcount;
};

static inline enum smt_mode next_smt_mode(enum smt_mode smt)
{
	return (smt + NR_SMT_MODE) % NR_SMT_MODE;
}

#define PMT_WINDOW_SIZE	4000000 /* ns */
#define NR_PMT_WINDOW		5

#ifdef CONFIG_PMT_COUNTER_WINDOW
struct pmt_counter_queue {
	struct pmt_event_pcount buffer[NR_PMT_WINDOW];
	struct pmt_event_pcount counter;
	unsigned int rear;
	unsigned int size;
	u64 last_delta;
};

typedef struct {
	struct pmt_counter_queue queue[NR_SMT_MODE];
} pmt_counter_window;

static inline unsigned int pmt_window_front(pmt_counter_window *window,
					      enum smt_mode smt)
{
	return (window->queue[smt].rear + 1 + NR_PMT_WINDOW -
		window->queue[smt].size) % NR_PMT_WINDOW;
}

static inline unsigned int pmt_window_size(pmt_counter_window *window,
					     enum smt_mode smt)
{
	return window->queue[smt].size;
}

static inline struct pmt_event_pcount *pmt_window_counter(pmt_counter_window *window,
							      enum smt_mode smt, int index)
{
	struct pmt_counter_queue *queue = &window->queue[smt];

	return &queue->buffer[index];
}

static inline u64 pmt_active_window_size(pmt_counter_window *window,
					   enum smt_mode smt)
{
	return window->queue[smt].last_delta;
}

#else /* !CONFIG_PMT_COUNTER_WINDOW */

typedef struct pmt_event_pcount pmt_counter_window;

static inline struct pmt_event_pcount *pmt_window_counter(pmt_counter_window *window,
							      enum smt_mode smt __maybe_unused,
							      int index __maybe_unused)
{
	return window;
}

static inline u64 pmt_active_window_size(pmt_counter_window *window __maybe_unused,
					   enum smt_mode smt __maybe_unused)
{
	return 0;
}
#endif /* CONFIG_PMT_COUNTER_WINDOW */

struct pmt_info {
	pmt_counter_window window;
	u64 last_update_time;
	u64 left_decay_time_ns;
	u64 total_inst;
	u64 curr_delta;
	enum smt_mode last_mode;
	bool valid[NR_SMT_MODE];
	bool new_task;
#ifdef CONFIG_PMT_TASK_PERF
	bool tracked;
	struct perf_event *pevents[PMT_PEVENT_NUM];
	struct perf_event *fevents[PMT_FEVENT_NUM];
	struct pmt_event_count prev;
	struct pmt_event_count curr;
	u64 last_update_time_task;
	u64 total_inst_task;
#endif
};

void pmt_account_task(struct task_struct *prev_task, struct task_struct *next_task, int cpu, unsigned long flags);
int pmt_fork(struct task_struct *p);
void pmt_free(struct task_struct *p);

int pmt_perf_init(void);
int pmt_sysctl_init(void);

#ifdef CONFIG_PMT_TASK_PERF
extern unsigned int sysctl_pmt_task_event_delta;
extern unsigned int sysctl_pmt_task_event;
extern pid_t        sysctl_pmt_task_event_pid;
void pmt_task_event(struct task_struct *p, unsigned long flags);
int pmt_set_task_track(struct task_struct *p, unsigned int track);
int pmt_track_write(int state);
#endif

#endif /* _LINUX_PMT_H */
