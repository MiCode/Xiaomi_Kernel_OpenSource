// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#ifndef _KBASE_GPU_BCL_H_
#define _KBASE_GPU_BCL_H_

int kbase_xr_bcl_control_init(struct kbase_device *kbdev);
void kbase_xr_bcl_control_term(void);
#endif