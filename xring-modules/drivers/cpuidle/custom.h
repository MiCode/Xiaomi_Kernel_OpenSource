/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#ifndef __XRING_CPUIDLE_CUSTOM_H__
#define __XRING_CPUIDLE_CUSTOM_H__

#include <linux/cpuidle.h>
#include <linux/kobject.h>


#if IS_ENABLED(CONFIG_XRING_SCHED_WALT)
extern struct cpumask __cpu_halt_mask;
extern struct cpumask __cpu_partial_halt_mask;

#define cpu_halt_mask ((struct cpumask *)&__cpu_halt_mask)
#define cpu_partial_halt_mask ((struct cpumask *)&__cpu_partial_halt_mask)

#define cpu_halted(cpu) cpumask_test_cpu((cpu), cpu_halt_mask)
#define cpu_partial_halted(cpu) cpumask_test_cpu((cpu), cpu_partial_halt_mask)

extern void walt_cpu_waking_up(unsigned int cpu_id, unsigned int interval);
extern ktime_t walt_get_next_arrival_cpu(int cpu, ktime_t now);
#endif

#define custom_idle_attr_ro(_name) \
static struct custom_idle_attr attr_custom_##_name = \
	__ATTR(_name, 0444, show_##_name, NULL)
#define custom_idle_attr_rw(_name) \
static struct custom_idle_attr attr_custom_##_name = \
	__ATTR(_name, 0644, show_##_name, store_##_name)

#define custom_value_read(_name)					\
static ssize_t show_##_name(struct cpuidle_driver *drv,			\
			  struct cpuidle_device *dev,			\
			  int idx, char *buf)				\
{									\
	return sprintf(buf, "%u\n", _name);				\
}

#define custom_value_write(_name)					\
static ssize_t store_##_name(struct cpuidle_driver *drv,		\
			     struct cpuidle_device *dev,		\
			     int idx, const char *buf, size_t count)	\
{									\
	unsigned long val;						\
	int ret;							\
									\
	ret = kstrtoul(buf, 0, &val);					\
	if (ret < 0)							\
		return ret;						\
									\
	_name = val;							\
									\
	return count;							\
}

#define custom_attr_value_rw(name) \
custom_value_read(name); \
custom_value_write(name); \
custom_idle_attr_rw(name)


enum algo_id {
	ALGO_MENU = 0,
	ALGO_MAPE = 1,
	ALGO_MAX,
};

struct algo_ops {
	const char *name;
	int  (*enable)(struct cpuidle_driver *drv, struct cpuidle_device *dev);
	void (*disable)(struct cpuidle_driver *drv, struct cpuidle_device *dev);
	void (*activate)(struct cpuidle_device *dev);
	void (*deactivate)(struct cpuidle_device *dev);
	int  (*select)(struct cpuidle_driver *drv, struct cpuidle_device *dev, bool *stop_tick);
	void (*reflect)(struct cpuidle_device *dev, int state);
};

extern struct algo_ops *algo_ops[ALGO_MAX];

struct custom_idle_attr {
	struct attribute attr;
	ssize_t (*show)(struct cpuidle_driver *drv, struct cpuidle_device *dev,
			int idx, char *buf);
	ssize_t (*store)(struct cpuidle_driver *drv, struct cpuidle_device *dev,
			 int idx, const char *buf, size_t size);
};

enum reason {
	ORIGIN,
	PREDICT,
	IRQ,
	SCHED,
	DOMAIN,
	PREP,
	LATENCY,
	HALTED,
	LIMITED,
	IPI,
	REASON_MAX
};

struct state_config {
	unsigned int residency_us;
	unsigned int latency_us;
};

struct custom_kobj {
	struct kobject kobj;
	struct cpuidle_device *dev;
	struct cpuidle_driver *drv;
	int idx;
};

struct custom_config {
	struct state_config state[CPUIDLE_STATE_MAX];
	struct custom_kobj *st_kobj[CPUIDLE_STATE_MAX];
	struct custom_kobj *cpu_kobj;
};

struct custom_stat {
	unsigned int state_map[CPUIDLE_STATE_MAX][CPUIDLE_STATE_MAX];
	unsigned int reason_cnt[CPUIDLE_STATE_MAX][REASON_MAX];
};

struct ret_mode {
	int vpu;
	int wfi;
	int wfe;
};

struct custom_device {
	atomic_t ipi_pending;
	int cluster;
	int reason;
	struct custom_stat stat;
	struct ret_mode ret;
	enum algo_id active_algo;    /* algo used in the last activate call */
	enum algo_id selected_algo;  /* algo used in the most recent select call */
};

extern bool suspend_in_progress;
DECLARE_PER_CPU(struct custom_config, custom_idle_config);
DECLARE_PER_CPU(struct custom_device, custom_idle_device);

static inline int custom_get_actual_state(struct cpuidle_driver *drv,
					  struct custom_config *config,
					  int duration_us)
{
	int actual = 0;

	for (int i = 0; i < drv->state_count; i++) {
		if (duration_us < config->state[i].residency_us)
			break;

		actual = i;
	}

	return actual;
}

#endif
