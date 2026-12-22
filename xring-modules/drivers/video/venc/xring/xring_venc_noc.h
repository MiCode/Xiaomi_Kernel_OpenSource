/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VENC_NOC_H_
#define _XRING_VENC_NOC_H_

struct xring_venc_noc_ops {
	int (*noc_init)(void *__venc_dev);
	void (*noc_deinit)(void *__venc_dev);
};

extern struct xring_venc_noc_ops xring_venc_noc_ops;
#endif /* _XRING_VENC_NOC_H_ */
