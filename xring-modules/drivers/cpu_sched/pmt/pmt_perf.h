/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: pmt driver
 */

#ifndef __PMT_PERF_H
#define __PMT_PERF_H

#include <linux/types.h>
#include <linux/cpumask.h>
#include <soc/xring/sched.h>

/* pmu events number */
#define L1I_CACHE_REFILL                0x0001
#define L1D_CACHE                       0x0004
#define INST_RETIRED                    0x0008
#define BR_MIS_PRED                     0x0010
#define CYCLES                          0x0011
#define L2D_CACHE                       0x0016
#define L2D_CACHE_REFILL                0x0017
#define INST_SPEC                       0x001b
#define STALL_FRONTEND                  0x0023
#define STALL_BACKEND                   0x0024
#define L3D_CACHE_REFILL                0x002a
#define OP_SPEC                         0x003b
#define L3D_CACHE_REFILL_C0             0x00a2
#define IF_RSURC_CHK_OK                 0x104b
#define DSP_STALL                       0x200e
#define ROB_FLUSH                       0x2010
#define FETCH_BUBBLE                    0x2011
#define FSU_ISQ_STALL                   0x2015
#define RETIRED_LOAD                    0x2037
#define STQ_STALL                       0x50b6
#define CME_CYCLES                      0x3246
#define CME_INST_RETIRED                0x3247

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
#define TASK_PMT_INFO(p)                                                    \
	(((struct xr_task_struct *)(p->android_vendor_data1))->pmt_info)
#else
#define TASK_PMT_INFO(p)                                                    \
	(((struct xr_task_struct *)android_task_vendor_data(p))->pmt_info)
#endif


#ifdef CONFIG_PMT_TASK_PERF
void pmt_perf_task_read_events(struct task_struct *p, u64 *pdata, u64 *fdata,
	u64 pdata_size, u64 fdata_size);
void clear_task_pmt_count(struct task_struct *p);
#endif

#ifdef CONFIG_PMT_PERF
extern unsigned int sysctl_pmt_exclude_hv;
extern unsigned int sysctl_pmt_exclude_idle;
extern unsigned int sysctl_pmt_exclude_kernel;

int pmt_perf_create(int *pevents, int *fevents, const struct cpumask *cpus);
void pmt_perf_release(const struct cpumask *cpus);
void pmt_perf_read_events(int cpu, u64 *pdata, u64 *fdata);
void clear_cpu_pmt_count(int cpu);

int *pmt_perf_pinned_events(void);
int *pmt_perf_flexible_events(void);
void release_cpu_pmt_count(int cpu);

#else

static inline int pmt_perf_create(int *pevents, int *fevents, const struct cpumask *cpus)
{
	return 0;
}

static inline void pmt_perf_release(const struct cpumask *cpus)
{
}

static inline void pmt_perf_read_events(int cpu, u64 *pdata, u64 *fdata)
{
}

static inline int *pmt_perf_pinned_events(void)
{
	return NULL;
}

static inline int *pmt_perf_flexible_events(void)
{
	return NULL;
}
#endif

#endif
