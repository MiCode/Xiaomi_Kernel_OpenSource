/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: dfx_switch_rw header
 */

#ifndef __DFX_SWITCH_RW_H__
#define __DFX_SWITCH_RW_H__

#include <linux/types.h>

enum dfx_switch_type {
	DFX_SWITCH_OFF	= 0,
	DFX_SWITCH_ON	= 1,
	DFX_SWITCH_MAX	= 2,
};

struct dfx_switch_list {
	u32 switch_idx;
	const char *switch_name;
};

#endif /* __DFX_SWITCH_RW_H__ */
