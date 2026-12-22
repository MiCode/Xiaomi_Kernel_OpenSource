/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef _VEU_DEFS_COMMON_H_
#define _VEU_DEFS_COMMON_H_

#include <linux/types.h>

struct veu_data;

extern int dpu_hw_dvfs_vote(bool enable);
extern void veu_debug_regs_dump(struct veu_data *priv);
extern int veu_hw_sw_clear(struct veu_data *priv);

extern uint64_t veu_cmdlist_event_get(bool is_last_stripe);
extern void veu_cmdlist_wait_event_update(struct veu_data *priv);
extern int veu_cmdlist_commit(struct veu_data *priv);

#endif /* _VEU_DEFS_COMMON_H_ */
