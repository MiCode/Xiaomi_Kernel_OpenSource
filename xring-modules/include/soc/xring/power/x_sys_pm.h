/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef __X_SYS_PM_H__
#define __X_SYS_PM_H__

/* priority of notifier block is an integer type,the default is PRIO_NOTIFIER_DEFAULT
 * x_sys_pm use PRIO_NOTIFIER_DEFAULT
 */
#define PRIO_NOTIFIER_SYS_PM		-1	/* only reserved for x_sys_pm */
#define PRIO_NOTIFIER_DEFAULT		0x0	/* other modules use */

bool is_system_in_suspend_resume(void);

#endif
