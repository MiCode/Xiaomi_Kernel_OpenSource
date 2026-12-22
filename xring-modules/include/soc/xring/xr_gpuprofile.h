/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __XR_GPUPROFILE_H__
#define __XR_GPUPROFILE_H__

#include <dt-bindings/xring/platform-specific/xctrl_cpu_rpc/gpu_profile_info.h>

int xr_gpu_info_get(struct gpu_profile_info *info);
int xr_gpu_profile_info_get(unsigned int dev_id, struct gpu_profile_dev_info *info);

#endif
