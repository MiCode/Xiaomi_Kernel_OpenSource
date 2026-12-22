/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VENC_MDR_H_
#define _XRING_VENC_MDR_H_

#include <dt-bindings/xring/common/mntn/mdr_pub.h>

struct xring_venc_mdr_ops {
	int (*mdr_init)(struct device *venc_dev);
	int (*mdr_deinit)(struct device *venc_dev);
};

extern struct xring_venc_mdr_ops xring_venc_mdr_ops;
#endif /* _XRING_VENC_MDR_H_ */
