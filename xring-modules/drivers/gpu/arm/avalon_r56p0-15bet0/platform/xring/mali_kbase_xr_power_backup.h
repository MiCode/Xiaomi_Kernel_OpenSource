/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */

#ifndef _MALI_KBASE_XR_POWER_BACKUP_H_
#define _MALI_KBASE_XR_POWER_BACKUP_H_

int kbase_xr_power_register_init(struct kbase_device *kbdev);
void enable_xr_gpu_power_control(struct kbase_device *kbdev);
void disable_xr_gpu_power_control(struct kbase_device *kbdev);

#endif // _MALI_KBASE_XR_POWER_BACKUP_H_
