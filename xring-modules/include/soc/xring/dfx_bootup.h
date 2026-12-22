/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 * Description: bootup keypoint header
 */

#ifndef __BOOTUP_KEYPOINT_H__
#define __BOOTUP_KEYPOINT_H__

#include "dt-bindings/xring/platform-specific/mntn/mdr_public_if.h"

#if IS_ENABLED(CONFIG_XRING_BOOTUP_STAGE1)
int set_wdt_irq_handler_status(u32 value);
int set_bootup_status(u32 value);
u32 get_bootup_status(void);
int bootup_keypoint_addr_init(void);
#else
static inline int set_wdt_irq_handler_status(u32 value)
{
	return 0;
}
static inline int set_bootup_status(u32 value)
{
	return 0;
}
static inline u32 get_bootup_status(void)
{
	return 0;
}
static inline int bootup_keypoint_addr_init(void)
{
	return 0;
}
#endif

#endif /* __BOOTUP_KEYPOINT_H__ */
