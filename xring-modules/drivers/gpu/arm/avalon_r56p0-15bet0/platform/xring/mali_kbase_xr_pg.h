// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#ifndef _MALI_KBASE_PG_H_
#define _MALI_KBASE_PG_H_

int kbase_xr_get_pg_info(struct kbase_device *kbdev, u64 *core_mask, u64 *ne_mask);
#endif