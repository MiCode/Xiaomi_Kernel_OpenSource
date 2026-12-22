/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: pmt driver
 */

#ifndef __PMT_FEATURE_H
#define __PMT_FEATURE_H

#include "pmt_perf.h"
#include "pmt.h"

#define PMT_SCALE(x)         ((x) * 10000)

DECLARE_STATIC_KEY_FALSE(sched_pmt);

extern struct cpumask sysctl_pmt_cpumask;
extern int sysctl_pmt_nop_fevents[PMT_FEVENT_NUM];
extern int sysctl_pmt_nop_pevents[PMT_PEVENT_NUM];
extern int sysctl_pmt_preempt_event;
extern int sysctl_pmt_preempt_interval;
extern int sysctl_pmt_preempt_method;
extern unsigned int sysctl_pmt_reverse_enabled;
extern unsigned int sysctl_pmt_reverse_default_val;
extern unsigned int sysctl_pmt_forward_enabled;
extern unsigned int sysctl_pmt_forward_default_val;
extern unsigned int sysctl_pmt_calc_feature_mode;
extern unsigned int sysctl_pmt_invalid_interval_ns;
extern unsigned int sysctl_pmt_counter_window_size[NR_SMT_MODE];
extern unsigned int sysctl_pmt_counter_window_policy;
extern unsigned int sysctl_pmt_nr_core_find;
extern unsigned int sysctl_pmt_check_interval_ns;
extern unsigned int sysctl_pmt_exclude_hv;
extern unsigned int sysctl_pmt_exclude_idle;
extern unsigned int sysctl_pmt_exclude_kernel;

static inline bool pmt_task_valid(struct task_struct *p, enum smt_mode smt)
{
	struct pmt_info *pmt_info = TASK_PMT_INFO(p);

	return pmt_info->valid[smt];
}

static inline bool pmt_task_new(struct task_struct *p)
{
	struct pmt_info *pmt_info = TASK_PMT_INFO(p);

	return pmt_info->new_task;
}

#define PMT_TK_NAME_SIZE		20
extern char pmt_tk_name[PMT_TK_NAME_SIZE];

enum pmt_predict_mode {
	FORWARD_MODE = ST_MODE,
	REVERSE_MODE = SMT_MODE,
	NR_PREDICT_MODE,
};

enum pmt_preempt_method {
	TICK_PREEMPT,
	EVENT_PREEMPT,
	PREEMPT_METHOD_LAST
};

struct pmt_think_class {
	unsigned int id;
	char *name;
	struct pmt_think_class *next;
	int *pevents;
	int *fevents;
	int (*create)(void);
	void (*release)(void);
	bool (*predict)(struct task_struct *picked,
			struct task_struct *pick,
			enum pmt_predict_mode predict_mode);
	struct task_struct* (*sched_core_find)(struct rb_node *node,
					       unsigned long cookie,
					       struct task_struct *picked);
	void *private_data;
};

#define PMT_TK_ID_NOP			0
#define PMT_TK_ID_DECISION_TREE	1
#define PMT_TK_ID_KMEANS_CLUTER	2
#define PMT_TK_ID_MULTI_FEATURE_REGRESSION	3

extern struct pmt_think_class *pmt_tk;
extern struct pmt_think_class pmt_tk_nop;
#ifdef CONFIG_PMT_FORWARD
extern struct pmt_think_class pmt_tk_decision_tree;
extern struct pmt_think_class pmt_tk_kmeans_lsvm;
extern struct pmt_think_class pmt_tk_mfregression;
#endif

static inline int pmt_tk_create_one_cpu(int cpu)
{
	return pmt_perf_create(pmt_tk->pevents, pmt_tk->fevents, cpumask_of(cpu));
}

static inline void pmt_tk_release_one_cpu(int cpu)
{
	pmt_perf_release(cpumask_of(cpu));
}

static inline int pmt_tk_create(void)
{
	int err;
	struct cpumask online_pmt_cpumask;

	cpumask_and(&online_pmt_cpumask, &sysctl_pmt_cpumask, cpu_online_mask);
	err = pmt_perf_create(pmt_tk->pevents, pmt_tk->fevents, &online_pmt_cpumask);
	if (err)
		return err;

	if (pmt_tk->create) {
		err = pmt_tk->create();
		if (err) {
			pmt_perf_release(&online_pmt_cpumask);
			return err;
		}
	}

	return 0;
}

static inline void pmt_tk_release(void)
{
	struct cpumask online_pmt_cpumask;

	cpumask_and(&online_pmt_cpumask, &sysctl_pmt_cpumask, cpu_online_mask);
	pmt_perf_release(&online_pmt_cpumask);

	if (pmt_tk->release)
		pmt_tk->release();
}

static inline bool pmt_tk_has_sched_core_find(void)
{
	return pmt_tk->sched_core_find && (!!pmt_tk->predict);
}

static inline struct task_struct *pmt_tk_sched_core_find(struct rb_node *node,
							   unsigned long cookie,
							   struct task_struct *picked)
{
	struct task_struct *pmt_core_pick = NULL;

	if (pmt_tk->sched_core_find)
		pmt_core_pick = pmt_tk->sched_core_find(node, cookie, picked);

	return pmt_core_pick;
}

static inline bool pmt_tk_predict(struct task_struct *picked,
				    struct task_struct *pick,
				    enum pmt_predict_mode predict_mode)
{
	if (unlikely(pmt_task_new(picked)) ||
	    unlikely(pmt_task_new(pick))) {
		TASK_PMT_INFO(picked)->new_task = false;
		TASK_PMT_INFO(pick)->new_task = false;
		return true;
	}

	if (!pmt_task_valid(picked, (enum smt_mode)predict_mode) ||
	    !pmt_task_valid(pick, (enum smt_mode)predict_mode))
		return false;

	if (picked == pick)
		return false;

	if (pmt_tk->predict)
		return pmt_tk->predict(picked, pick, predict_mode);

	return false;
}

#ifdef CONFIG_PMT_COUNTER_WINDOW
struct pmt_event_pcount *pmt_active_counter(struct pmt_counter_queue *queue,
						enum pmt_window_policy policy);

static inline struct pmt_event_pcount *pmt_get_counter(struct pmt_info *info,
							   enum smt_mode smt)
{
	struct pmt_counter_queue *queue = &info->window.queue[smt];

	return pmt_active_counter(queue, sysctl_pmt_counter_window_policy);
}

#else

static inline struct pmt_event_pcount *pmt_active_counter(pmt_counter_window *window)
{
	return window;
}

static inline struct pmt_event_pcount *pmt_get_counter(struct pmt_info *info,
							   enum smt_mode smt)
{
	return pmt_active_counter(&info->window);
}
#endif

struct task_struct *pmt_sched_core_find_default(struct rb_node *node,
						  unsigned long cookie,
						  struct task_struct *picked);

void pmt_feature_reverse_tick(struct rq *rq, struct task_struct *p, int cpu);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
int pmt_proc_update_thinking(struct ctl_table *table, int write,
			       void __user *buffer, size_t *lenp, loff_t *ppos);
#else
int pmt_proc_update_thinking(const struct ctl_table *table, int write,
			       void *buffer, size_t *lenp, loff_t *ppos);
#endif
extern bool consume_line(const char *str, s64 *start, const s64 end);
extern void get_matches(const char *str, const char *format, ...);
extern char *load_from_file(const char *file_path, loff_t *size);
extern int parse_one_line(int *arr, char *buf, int col);
extern int set_pmt_preempt_method(int method);

#endif /* __PMT_FEATURE_H */
