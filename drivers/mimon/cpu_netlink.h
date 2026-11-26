// SPDX-License-Identifier: GPL-2.0
/*
 * cpu_netlink.h - CPU monitor netlink interface
 *
 * Copyright (c) 2026 Xiaomi, Inc., All rights reserved.
 */

#ifndef CPU_NETLINK_H
#define CPU_NETLINK_H

#include <linux/types.h>

enum sock_no {
	CPU_HIGH_LOAD		= 1,
	TASK_CPU_OVERUSE	= 2,
	PROC_LOAD		= 5,
	PROC_CPUMASK_BIG	= 6,
};

int cpu_netlink_init(void);
void cpu_netlink_exit(void);
int send_to_user(int sock_no, size_t len, const int *data);
bool is_netlink_caller(void);

#endif /* CPU_NETLINK_H */
