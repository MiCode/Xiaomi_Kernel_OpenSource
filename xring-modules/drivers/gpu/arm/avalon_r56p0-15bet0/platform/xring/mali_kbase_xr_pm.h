// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2023-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#ifndef _MALI_KBASE_PM_H_
#define _MALI_KBASE_PM_H_

/**
 * kbase_xr_power_init - init xr platform power config.
 *
 * @kbdev: The kbase device structure for the device (must be a valid pointer)
 *
 */
int kbase_xr_power_init(struct kbase_device *kbdev);

void kbase_xr_dvfs_resume(struct kbase_device *kbdev);

void kbase_xr_dvfs_suspend(struct kbase_device *kbdev);
#endif /* _MALI_KBASE_PM_H_ */
