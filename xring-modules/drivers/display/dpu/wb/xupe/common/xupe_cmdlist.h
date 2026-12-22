/* SPDX-License-Identifier: GPL-2.0-only */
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
#ifndef _XUPE_CMDLIST_H_
#define _XUPE_CMDLIST_H_

#include "xupe_cmdlist.h"

struct xupe_data;
int xupe_cmdlist_commit(struct xupe_data *xupe_data);
void xupe_cmdlist_cleanup(struct xupe_data *xupe_data);
void xupe_cmdlist_dump(struct xupe_data *xupe_data);
u8 get_cmdlist_channel_id(s64 node_id);
#endif
