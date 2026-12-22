/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef __INCLUDE_MPAM_HW_OPERATOR_H_
#define __INCLUDE_MPAM_HW_OPERATOR_H_

#include "mpam_base.h"

int mpam_set_partid_sel(struct mpam_msc *msc, const u16 partid);
int mpam_get_partid_sel(struct mpam_msc *msc, u16 *partid);
int mpam_set_cpor_part_config(struct mpam_msc *msc, const u32 val);
int mpam_get_cpor_part_config(struct mpam_msc *msc, u32 *reg);
int mpam_set_mbw_part_config(struct mpam_msc *msc, const u32 val);
int mpam_get_mbw_part_config(struct mpam_msc *msc, u32 *reg);

int mpam_set_partid_cpor_config(struct mpam_msc *msc, u32 partid, u32 cpbm);
int mpam_get_partid_cpor_config(struct mpam_msc *msc, u32 partid, u32 *cpbm);
int mpam_set_partid_mbw_config(struct mpam_msc *msc, u32 partid, u32 mbw);
int mpam_get_partid_mbw_config(struct mpam_msc *msc, u32 partid, u32 *mbw);

int mpam_set_msc_lock(struct mpam_msc *msc);
int mpam_get_msc_lock(struct mpam_msc *msc);
#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
ssize_t mpam_msc_config_dump(struct mpam_msc *msc, char *buf, size_t length);
ssize_t mpam_msc_info_dump(struct mpam_msc *msc, char *buf, size_t length);
#endif
int mpam_msc_hw_probe(struct mpam_msc *msc);

/* MPAM MSC interrupt(s) control */
int mpam_msc_register_irqs(struct mpam_msc *msc);
void mpam_msc_unregister_irq(struct mpam_msc *msc);

#endif /* __INCLUDE_MPAM_HW_OPERATOR_H_ */
