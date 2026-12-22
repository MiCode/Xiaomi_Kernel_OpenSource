/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */


#ifndef _CPUFREQ_H
#define _CPUFREQ_H

#include <linux/sched.h>
#include <linux/pm_qos.h>

#define CPUFREQ_QOS_REQUEST_MAX 1024
#define MAX_COMM_LEN			100
#define WORKER_HOOK_SIZE	1024

enum freq_qos_opt_type {
	CPUFREQ_QOS_OPT_ADD,
	CPUFREQ_QOS_OPT_UPDATE,
	CPUFREQ_QOS_OPT_REMOVE,
};
struct cpufreq_qos_request_info {
	struct freq_qos_request *req;
	struct cpufreq_policy *policy;
	char comm[MAX_COMM_LEN];
};
struct cpufreq_qos_infos {
	struct cpufreq_qos_request_info max_req_info[CPUFREQ_QOS_REQUEST_MAX];
	struct cpufreq_qos_request_info min_req_info[CPUFREQ_QOS_REQUEST_MAX];
	int max_count;
	int min_count;
	spinlock_t lock;
};


int xr_cpufreq_qos_init(struct device_node *xr_node);
void xr_cpufreq_remove_init_limit(void);
void xr_cpufreq_qos_exit(void);

#endif
