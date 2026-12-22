/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef _MCM_H_
#define _MCM_H_

#include "mpam_base.h"

#if IS_ENABLED(CONFIG_XRING_MPAM_MCM_V1)
int mcm_v1_init(struct mpam_msc *msc, struct device_node *np);
int mcm_v1_partid_sysfs_create(struct mpam_msc *msc, struct kobject *kobj, u32 partid);
int mcm_v1_dev_sysfs_create(struct mpam_msc *msc);
#else
static inline int mcm_v1_init(struct mpam_msc *msc, struct device_node *np) { return 0; }
static inline int mcm_v1_partid_sysfs_create(struct mpam_msc *msc,
					     struct kobject *kobj,
					     u32 partid)
{
	return 0;
}

static inline int mcm_v1_dev_sysfs_create(struct mpam_msc *msc) { return 0; }
#endif /* CONFIG_XRING_MPAM_MCM_V1 */
#endif /* _MCM_H_ */
