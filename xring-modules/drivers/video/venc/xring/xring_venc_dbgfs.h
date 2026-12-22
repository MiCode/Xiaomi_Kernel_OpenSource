/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VENC_DBGFS_H
#define _XRING_VENC_DBGFS_H

struct xring_venc_dbgfs_ops {
	const char *name;
	int (*dbgfs_init)(void *venc_dev);
	void (*dbgfs_deinit)(void *venc_dev);
};

extern struct xring_venc_dbgfs_ops xring_venc_dbgfs_ops;

#endif /* _XRING_VENC_DBGFS_H */
