
// MIUI ADD: Task_Attribute_Sched
/*
 * Copyright (C) 2024 Xiaomi Inc.
 *
 * MIUI Task Attribute Scheduler Module - Public Interface
 *
 * This header provides the public interface for the MIUI Task Attribute
 * Scheduler feature. The feature is implemented in task_attribute.c and
 * can be controlled via sysctl.
 *
 * To use this feature in the WALT scheduler:
 *   1. Enable CONFIG_MI_TASK_ATTRIBUTE
 *   2. The miui_power_enhance variable is exported by this module
 *   3. Use the feature check macros to conditionally enable optimizations
 */
#ifndef _TASK_ATTRIBUTE_H
#define _TASK_ATTRIBUTE_H
#include <linux/types.h>
/* Feature Bit Definitions */
#define MIUI_POWER_ENHANCE_TRAILBLAZER		BIT(0)
#define MIUI_POWER_ENHANCE_IPC			BIT(1)
#define MIUI_POWER_ENHANCE_CLUSTER_PACKING	BIT(2)
#define MIUI_POWER_ENHANCE_CPU_BUSY_THRES	BIT(3)
/* External Variable - defined and exported by task_attribute.c */
extern unsigned int __read_mostly miui_power_enhance;
/* Feature Access Macros */
#define miui_power_enhance_feat(feat)		(READ_ONCE(miui_power_enhance) & (feat))
#define miui_power_enhance_feat_set(feat)	WRITE_ONCE(miui_power_enhance,READ_ONCE(miui_power_enhance) | (feat))
#define miui_power_enhance_feat_unset(feat)	WRITE_ONCE(miui_power_enhance,READ_ONCE(miui_power_enhance) & ~(feat))
/* Helper function types and callback interface */
struct cpumask;
struct task_struct;
typedef unsigned long (*task_attr_cpu_util_fn)(int cpu);
typedef unsigned long (*task_attr_capacity_fn)(int cpu);
typedef unsigned long (*task_attr_task_util_fn)(struct task_struct *p);
typedef unsigned long (*task_attr_freq_capacity_fn)(int cpu);
/* Cluster packing callback function pointer type */
typedef int (*miui_cluster_packing_fn)(int packing_cpu, int cluster_id,
			int num_sched_clusters,
			const struct cpumask *unhalted_cpus,
			struct task_struct *p,
			task_attr_cpu_util_fn get_cpu_util,
			task_attr_capacity_fn get_capacity_orig_of,
			task_attr_task_util_fn get_task_util,
			task_attr_freq_capacity_fn get_freq_capacity);
/*
 * Callback pointer - defined in kernel/sched/walt/sysctl.c, exported for
 * task_attribute.ko to set via rcu_assign_pointer.
 *
 * Declared as a function pointer (single-star) with __rcu annotation, NOT as
 * a pointer-to-function-pointer. Earlier drafts had `__rcu *` which caused a
 * type mismatch at rcu_dereference() in walt.h; corrected here.
 */
extern miui_cluster_packing_fn __rcu miui_cluster_packing_callback;
/* Cluster Packing Mode Selection */
enum cluster_packing_mode {
	CLUSTER_PACKING_MODE_DISABLED = 0,      /* No packing */
	CLUSTER_PACKING_MODE_SIMPLE_SPREAD = 1, /* Simple CPU0 skip */
	CLUSTER_PACKING_MODE_LOAD_BALANCED = 2, /* Load-aware selection */
	CLUSTER_PACKING_MODE_ADAPTIVE = 3,       /* Sticky + load-aware (Recommended) */
};
#endif /* _TASK_ATTRIBUTE_H */
// END Task_Attribute_Sched
