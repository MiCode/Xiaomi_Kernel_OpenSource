/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VDEC_MDR_H_
#define _XRING_VDEC_MDR_H_

#include <dt-bindings/xring/common/mntn/mdr_pub.h>

struct xring_vdec_mdr_ops {
	int (*mdr_init)(struct device *vdec_dev);
	int (*mdr_deinit)(struct device *vdec_dev);
};

extern struct xring_vdec_mdr_ops xring_vdec_mdr_ops;
#endif /* _XRING_VDEC_MDR_H_ */
