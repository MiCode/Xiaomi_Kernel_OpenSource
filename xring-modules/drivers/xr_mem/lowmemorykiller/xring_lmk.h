/* SPDX-License-Identifier: GPL-2.0 */
/*
 * X-Ring Lowmemkiller Feature.
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */

#ifndef __LINUX_XRING_LMK_H
#define __LINUX_XRING_LMK_H

#ifdef CONFIG_XRING_LMK
int __init lowmem_init(void);
void __exit lowmem_exit(void);
#else
static inline int __init lowmem_init(void) { return 0; }
static inline void __exit lowmem_exit(void) {}
#endif

#endif /* __LINUX_XRING_LMK_H */
