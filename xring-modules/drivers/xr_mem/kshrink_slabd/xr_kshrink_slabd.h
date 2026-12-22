/* SPDX-License-Identifier: GPL-2.0 */
/*
 * XRING shrink slabd Feature
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */

#ifndef __LINUX_XRING_SHRINK_SLABD_H
#define __LINUX_XRING_SHRINK_SLABD_H

extern unsigned long shrink_slab(gfp_t gfp_mask, int nid,
	struct mem_cgroup *memcg,
	int priority);

#ifdef CONFIG_XRING_KSHRINK_SLABD
int __init shrink_slabd_init(void);
void __exit shrink_slabd_exit(void);
#else
static inline int __init shrink_slabd_init(void) { return 0; }
static inline void __exit shrink_slabd_exit(void) {}
#endif

#endif /* __LINUX_XRING_SHRINK_SLABD_H */
