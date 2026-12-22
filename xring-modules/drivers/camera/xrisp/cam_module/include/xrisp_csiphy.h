/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef XRISP_CSIPHY_H
#define XRISP_CSIPHY_H

#include <linux/device.h>
#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/atomic.h>
#include "xrisp_sensor_utils.h"

#define XRISP_CSIPHY_DEBUG

#define CSI_SYS_CLK_TARGET_FREQ_MHZ  600
#define CSI_SYS_CLK_VOTE_SUB_CHANNEL 0

enum csiphy_power_seq_type {
	CSI_SYS_CLK = 0,
	CSI_VDD_FIXVP,
	CSI_VIP,
	CSI_SEQ_TYPE_MAX,
};

struct csiphy_dev {
	struct device        *dev;
	struct dentry        *dentry;
	struct cam_hw_info   *hw_info;
	struct vote_mng      *clk_vote;
	uint32_t             bypass;
	struct mutex         mlock;
	atomic_t             power_cnt;
	struct wakeup_source *xrispcsi_wakelock;
};

#endif /* XRISP_CSIPHY_H */
