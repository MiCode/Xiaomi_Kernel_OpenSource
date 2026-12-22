// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "common", __func__, __LINE__

#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/ioctl.h>
#include <soc/xring/xr_timestamp.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>

#include "xrisp_cdm.h"
#include "xrisp_log.h"

int xrisp_common_set_ioctl(void *arg, uint32_t uid)
{
	struct xrisp_control_arg *cmd = NULL;
	int ret = 0;

	if (!arg) {
		XRISP_PR_ERROR("input arg is invalid");
		return -EINVAL;
	}

	cmd = (struct xrisp_control_arg *)arg;

	switch (cmd->op_code) {
	case XRISP_COMMON_IOC_GET_TIMESTAMP: {
		struct xrisp_timestamp timestamp;

		if (cmd->size != sizeof(timestamp)) {
			XRISP_PR_ERROR("failed check cmd size %d", cmd->size);
			return -EINVAL;
		}

		timestamp.time_ns = xr_timestamp_gettime();

		if (timestamp.time_ns == 0) {
			XRISP_PR_ERROR("failed get timestamp");
			return -EFAULT;
		}

		if (copy_to_user(u64_to_user_ptr((u64)cmd->handle), &timestamp, cmd->size) != 0) {
			XRISP_PR_ERROR("failed copying to user");
			ret = -EFAULT;
		}
	} break;

	default: {
		XRISP_PR_ERROR("unknown op_code %d", cmd->op_code);
		ret = -EINVAL;
	} break;
	}
	return ret;
}
