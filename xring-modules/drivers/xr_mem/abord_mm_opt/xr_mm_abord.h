/* SPDX-License-Identifier: GPL-2.0 */
/*
 * XRING MM ABORD Feature
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */

#ifndef __LINUX_XRING_MM_ABORD_H
#define __LINUX_XRING_MM_ABORD_H

#ifdef CONFIG_XRING_MM_ABORD
int __init abort_mm_opt_init(void);
void __exit abort_mm_opt_exit(void);
#else
static inline int __init abort_mm_opt_init(void) { return 0; }
static inline void __exit abort_mm_opt_exit(void) {}
#endif

#endif /* __LINUX_XRING_MM_ABORD_H */
