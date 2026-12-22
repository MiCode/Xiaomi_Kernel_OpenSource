/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VDEC_PLATFORM_WRAPPER_H_
#define _XRING_VDEC_PLATFORM_WRAPPER_H_

#if defined(CONFIG_XRING_VIDEO_VPU_O3)
#include "plat/xring_o3/xring_vdec_dump.h"
#include "plat/xring_o3/xring_vdec_force_power.h"
#include "plat/xring_o3/xring_vdec_power_hw_config.h"
#include "plat/xring_o3/xring_vdec_wfd_hw_config.h"
#endif

#endif /* _XRING_VDEC_PLATFORM_WRAPPER_H_ */
