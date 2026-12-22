/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VPU_FTRACE_H_
#define _XRING_VPU_FTRACE_H_

#define XRING_VDEC_FTRACEMASK_DEFAULT 0x01
#define XRING_VENC_FTRACEMASK_DEFAULT 0x01

extern ulong xring_ftraceMask;

enum {
	FTRACEMASK_COMMON  = 1 << 0,		// common
	FTRACEMASK_PM      = 1 << 1,		// power manager
	FTRACEMASK_CM      = 1 << 2,		// clk manager
	FTRACEMASK_WFD     = 1 << 3,		// wfd
	FTRACEMASK_VCMD    = 1 << 4,		// VCMD

	FTRACEMASK_Max     = 32,
};
#endif
