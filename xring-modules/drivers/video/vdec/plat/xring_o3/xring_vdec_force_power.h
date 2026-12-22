/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef __XRING_VDEC_FORCE_POWER_TMP_H__
#define __XRING_VDEC_FORCE_POWER_TMP_H__

struct xring_vdec_force_power_ops {
	int (*power_on)(struct device *dev);
	int (*power_off)(struct device *dev);
};

extern struct xring_vdec_force_power_ops xring_vdec_force_power_ops;

#endif /* __XRING_VDEC_FORCE_POWER_TMP_H__ */
