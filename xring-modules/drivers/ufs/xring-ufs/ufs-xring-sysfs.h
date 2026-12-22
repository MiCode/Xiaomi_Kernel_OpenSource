/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef __UFS_XRING_SYSFS_H__
#define __UFS_XRING_SYSFS_H__

#if IS_ENABLED(CONFIG_XRING_DEBUG) || IS_ENABLED(CONFIG_XRING_UFS_DEBUG)
/* for power_mode sysfs */
#define PA_PEERSCRAMBLING 0x155B
#define PA_SCRAMBLING 0x1585
#define PA_SCRAMBLING_UNCHANGE 0x2
#define PA_HS_MODE_UNCHANGE 0x0
#define DOORBELL_CLR_TOUT_US		(10 * 1000 * 1000)		/* 10 sec */
#endif

int ufs_xring_init_sysfs(struct ufs_hba *hba);

#endif
