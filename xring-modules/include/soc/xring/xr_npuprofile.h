/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __XR_NPUPROFILE_H__
#define __XR_NPUPROFILE_H__

#include <dt-bindings/xring/platform-specific/xctrl_cpu_rpc/npu_profile_info.h>

int xr_npu_profile_info_get(struct npu_profile_info *info);

#endif