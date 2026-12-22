/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * Description: dfx switch header
 */

#ifndef __DFX_SWITCH_H__
#define __DFX_SWITCH_H__

#include <linux/types.h>
#include "dt-bindings/xring/platform-specific/mntn/mdr_public_if.h"

#if IS_ENABLED(CONFIG_XRING_DFX_SWITCH)
bool is_switch_on(u32 switch_name);
#else
static inline bool is_switch_on(u32 switch_name)
{
	return false;
}
#endif

#endif /* __DFX_SWITCH_H__ */
