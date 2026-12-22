/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 * Description: ub exception header
 */

#ifndef __UB_EXCEPTION_H__
#define __UB_EXCEPTION_H__

#include <linux/types.h>

#if IS_ENABLED(CONFIG_XRING_UB_EXCEPTION_PROCESS)
int ub_exception_init(struct ub_device *ub_dev);
void ub_exception_remove(struct ub_device *ub_dev);
void ub_exception_process(struct ub_device *ub_dev);
void set_ub_tmo_flag(struct ub_device *ub_dev);
#else
static inline int ub_exception_init(struct ub_device *ub_dev)
{
	return 0;
}
static inline void ub_exception_remove(struct ub_device *ub_dev) {}
static inline void ub_exception_process(struct ub_device *ub_dev) {}
static inline void set_ub_tmo_flag(struct ub_device *ub_dev) {}
#endif

#endif /* __UB_EXCEPTION_H__ */
