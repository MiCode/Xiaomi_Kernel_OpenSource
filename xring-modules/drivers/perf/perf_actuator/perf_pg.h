/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __PERF_PG_H__
#define __PERF_PG_H__

#if IS_ENABLED(CONFIG_XRING_CPU_PG)
int perf_pg_init(void);
#else
static int perf_pg_init(void)
{
	return 0;
}
#endif

#endif /* __PERF_PG_H__ */
