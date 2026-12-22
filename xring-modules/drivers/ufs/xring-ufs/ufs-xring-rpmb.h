/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (C) 2023-2024 XiaoMi, Inc.
 */
#ifndef __UFS_XRING_RPMB_H__
#define __UFS_XRING_RPMB_H__

#include <ufs/ufshcd.h>

#if IS_ENABLED(CONFIG_XRING_UFS_RPMB)
void ufs_xring_rpmb_probe(struct ufs_hba *hba);
void ufs_xring_rpmb_remove(struct ufs_hba *hba);
#else
static inline void ufs_xring_rpmb_probe(struct ufs_hba *hba) {}
static inline void ufs_xring_rpmb_remove(struct ufs_hba *hba) {}
#endif

#endif
