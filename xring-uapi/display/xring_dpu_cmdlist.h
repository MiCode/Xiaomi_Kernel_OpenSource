/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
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

#ifndef __XRING_DPU_CMDLIST_H__
#define __XRING_DPU_CMDLIST_H__

#include <linux/types.h>

enum cmdlist_top_type {
	CMDLIST_TOP_DPU_TYPE = 0,
	CMDLIST_TOP_VEU_TYPE = 1,
};

struct cmdlist_frame_create_param {
	union {
		struct {
			__u8 cmdlist_top_type;
			__u8 rsv[7];
		};
		/* return value */
		__s64 frame_id;
	};
};

struct cmdlist_node_create_param {
	union {
		struct {
			__u8 ch_id;
			__u8 type;
			__u8 async_enable;
			__u8 cmdlist_top_type;
			int max_reg_num;
			__u64 wait_event;
		};
		// return values
		struct {
			__s64 node_id;
			__u32 mem_offset;
			__u32 limit_idx;
		};
	};
};

struct cmdlist_node_sync_param {
	union {
		struct {
			__s64 node_id;
			__u32 curr_index;
			__u32 last_cfg_info;
			__u8 config_done;
			__u8 rsv[7];
		};
		// return values
		struct {
			__u32 mem_offset;
			__u32 limit_idx;
			__u64 rsv1[2];
		};
	};
};

struct cmdlist_info {
	union {
		struct {
			__u8 cmdlist_top_type;
			__u8 rsv[7];
		};
		// return values
		struct {
			__u8 channel_count;
			__u8 rch_count;
			__u16 rsv1;
			__u32 buffer_size;
		};
	};
};

#define DPU_CMDLIST_FRAME_CREATE _IOR('C', 0x1, struct cmdlist_frame_create_param)

#define DPU_CMDLIST_NODE_CREATE _IOR('C', 0x10, struct cmdlist_node_create_param)
#define DPU_CMDLIST_NODE_DESTROY _IOW('C', 0x11, __s64)
#define DPU_CMDLIST_NODE_DUMP _IOW('C', 0x12, __s64)
#define DPU_CMDLIST_NODE_SYNC _IOW('C', 0x13, struct cmdlist_node_sync_param)

#define DPU_CMDLIST_INFO_GET _IOR('C', 0x100, struct cmdlist_info)

#endif
