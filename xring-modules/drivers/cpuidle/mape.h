/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#ifndef __CPUIDLE_MAPE_H__
#define __CPUIDLE_MAPE_H__

#include <linux/cpuidle.h>
#include <linux/jiffies.h>
#include <linux/kernel.h>
#include <linux/sched/clock.h>
#include <linux/tick.h>
#include <linux/math64.h>
#include <linux/pm_qos.h>
#include <linux/interrupt.h>
#include <linux/cpufreq.h>
#include <linux/sched/cputime.h>
#include "custom.h"


#define RESIDENCY_THRESHOLD	30

/* IRQs */
#define IPI_MAX			16
#define TIMER_IRQ		27
#define WAKEUP_BROADCAST_IRQ	331
#define IPI_RESCHEDULE		0
#define IPI_CALL_FUNC		1

#define SCORE_STEP		100
#define SCORE_DECAY		3
#define DEFAULT_ENERGY_SAVE	100

#define NR_HIST_SHIFT		3
#define NR_HIST_MAX		8

#define FREQ_60HZ		16700
#define FREQ_120HZ		8350
#define FREQ_THRES		1000


struct history {
	int idx;
	ktime_t last_event;			/* Last time history gets updated */
	u64 data[NR_HIST_MAX];			/* The array of history value */
};

enum agent_id {
	AGENT_TIMER,
	AGENT_IDLE,
	AGENT_IRQ,
	AGENT_SCHED,
	AGENT_LAST
};

struct agent_op {
	int reason;
	unsigned int	(*pred_next_event)(struct cpuidle_driver *drv,
					   struct cpuidle_device *dev,
					   unsigned int next_timer_us);
};

struct agent {
	int score;					/* Total reward earned by the agent */
	int found;					/* Whether the target event interval is found */
	int predicted;					/* The state selected by the agent */
	unsigned int duration;				/* The idle duration predicted by the agent */
	struct agent_op *op;				/* Points to shared data & operations of the agent */
	int shallow_miss_streak;			/* Consecutive too-shallow predictions; resets on full credit recovery */
	int correct_streak;				/* Consecutive correct predictions; resets on wrong */
	int state0_credits;				/* Debt owed before state-0 early-exit is re-enabled */
};

struct mape_state {
	int prep_time_us;				/* The prepare time to cover the exit latency */
};

struct mape_cpu {
	struct custom_config *cfg;
	struct custom_device *dev;
	ktime_t exit_time;				/* The time CPU exits idle */
	ktime_t select_time;				/* ktime_get() snapshot taken at the top of mape_select */
	unsigned int total_residency_us;		/* Total sleep time before a true wakeup with workload */
	unsigned int exec_us;				/* Execution time after last idle */
	struct history idle_hist;
	struct history sched_hist;
	struct history irq_hist;
	int timer_state;				/* Pre-computed deepest state for next_timer_us; set at agent_predict entry */
	int timeout_state;
	int last_state_idx;				/* Internal sentinel for mape_update */
	int winning_agent;				/* The agent made the most promising prediction */
	int target_irq;					/* The IRQ to track */
	int freq_found;
	unsigned int prep_armed;
	unsigned int prep_hit;
	unsigned int shallow_armed;
	unsigned int shallow_prep_wait;
	unsigned int shallow_prep_hit;
	unsigned int shallow_underest;
	struct agent agents[AGENT_LAST];
	struct mape_state state[CPUIDLE_STATE_MAX];
};

DECLARE_PER_CPU(struct mape_cpu, mape_cpus);

extern unsigned int lookback_window_us;
extern unsigned int long_exec_us;
extern unsigned int shallow_wakeup_thres;
extern unsigned int agent_conf_thres;
extern int idle_floor_enable;
extern unsigned int idle_floor_streak;

extern int agent_irq_enable;
extern int agent_sched_enable;

extern int prep_enable;
extern int prep_report_wakeup;
extern int prep_period_us;
extern int prep_target_freq;
extern int prep_freq_thres;
extern cpumask_t prep_active_mask;

int mape_sysfs_enable(struct cpuidle_driver *drv,
		      struct cpuidle_device *dev);
void mape_sysfs_disable(struct cpuidle_driver *drv,
			struct cpuidle_device *dev);
int mape_sysfs_init(void);
void mape_sysfs_exit(void);
void mape_update_history(struct history *hist, unsigned int val, ktime_t now);

int mape_init(void);
void mape_exit(void);

#endif
