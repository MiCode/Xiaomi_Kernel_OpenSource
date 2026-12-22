/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 * Description: xring rust secure partition driver header file
 * Modify time: 2024-07-06
 */

#ifndef _XSP_FFA_H
#define _XSP_FFA_H

#include <linux/device.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/uuid.h>
#include <linux/notifier.h>

struct xsp_ffa_msg {
	union {
		unsigned long fid;
		unsigned long ret;
	};

	unsigned long data0;
	unsigned long data1;
	unsigned long data2;
	unsigned long data3;
};

struct xrsp_ffa {
	int is_inited;
	struct ffa_device *dev;
	const struct ffa_ops *ops;
	struct mutex mutex;
};

#if IS_ENABLED(CONFIG_XRING_RSP)
int xrsp_ffa_direct_message(struct xsp_ffa_msg *msg);

struct atomic_notifier_head *get_sec_notifier_list(void);
#else
static inline int xrsp_ffa_direct_message(struct xsp_ffa_msg *msg)
{
	if (!msg) {
		pr_err("%s not implement, msg is null ptr, error\n", __func__);
		return -EOPNOTSUPP;
	}
	msg->ret = 0;
	pr_err("%s not implement, return 0\n", __func__);
	return 0;
}

static inline struct atomic_notifier_head *get_sec_notifier_list(void)
{
	return NULL;
}

#endif

#if (IS_ENABLED(CONFIG_DEBUG_FS) || IS_ENABLED(CONFIG_XRING_RSP_DFX)) && IS_ENABLED(CONFIG_XRING_RSP)
struct xrsp_ffa *xrsp_ffa_get_context(void);
#else
static inline struct xrsp_ffa *xrsp_ffa_get_context(void)
{
	return NULL;
}
#endif

enum {
	SEC_CALL_PREPARE,
	SEC_CALL_RETURNED,
};

#endif
