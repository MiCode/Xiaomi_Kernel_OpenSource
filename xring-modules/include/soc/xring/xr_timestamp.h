/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef __XR_TIMESTAMP_H__
#define __XR_TIMESTAMP_H__

#if IS_ENABLED(CONFIG_XRING_TIMESTAMP)
ktime_t xr_timestamp_gettime(void);
u64 xr_timestamp_count2ns(u64 count);
u64 xr_timestamp_getcount(void);
#else
static inline ktime_t xr_timestamp_gettime(void) { return 0; }
static inline u64 xr_timestamp_count2ns(u64 count) { return 0; }
static inline u64 xr_timestamp_getcount(void) { return 0; }
#endif

#endif /* __XR_TIMESTAMP_H__ */
