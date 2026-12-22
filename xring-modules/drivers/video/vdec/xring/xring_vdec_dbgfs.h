/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VDEC_DBGFS_H
#define _XRING_VDEC_DBGFS_H

struct xring_vdec_dbgfs_ops {
	const char *name;
	int (*dbgfs_init)(void *vdec_dev);
	void (*dbgfs_deinit)(void *vdec_dev);
};

extern struct xring_vdec_dbgfs_ops xring_vdec_dbgfs_ops;

#endif /* _XRING_VDEC_DBGFS_H */
