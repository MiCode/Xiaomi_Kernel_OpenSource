/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef _ENHANCE_H_
#define _ENHANCE_H_

#include "mpam_base.h"
#if IS_ENABLED(CONFIG_XRING_MPAM_ENHANCE)
int mpam_msc_enhance_init(struct mpam_msc *msc);
int mpam_msc_enhance_partid_sysfs_create(struct mpam_msc *msc, struct kobject *kobj, u32 partid);
int mpam_msc_enhance_sysfs_create(struct mpam_msc *msc);
#else
static inline int mpam_msc_enhance_init(struct mpam_msc *msc) { return 0; }
static inline int mpam_msc_enhance_partid_sysfs_create(struct mpam_msc *msc,
	struct kobject *kobj, u32 partid) { return 0; }
static inline int mpam_msc_enhance_sysfs_create(struct mpam_msc *msc) { return 0; }
#endif /* IS_ENABLED(CONFIG_XRING_MPAM_ENHANCE) */

#endif /* _ENHANCE_H_ */
