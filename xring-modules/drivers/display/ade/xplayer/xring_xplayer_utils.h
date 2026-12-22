/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2023-2024 XiaoMi, Inc.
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

#ifndef _XRING_XPLAYER_UTILS_H
#define _XRING_XPLAYER_UTILS_H

#include <display/xring_xplayer_uapi.h>

extern int g_xplayer_msg_level;

#define XPLAYER_ERR(msg, ...) \
	do { if (g_xplayer_msg_level >= 0) \
		pr_err("[XPLAYER E]:%s %d: "msg, __func__, __LINE__, ## __VA_ARGS__); \
	} while (0)

#define XPLAYER_WARN(msg, ...) \
	do { if (g_xplayer_msg_level >= 1) \
		pr_warn("[XPLAYER W]:%s %d: "msg, __func__, __LINE__, ## __VA_ARGS__); \
	} while (0)

#define XPLAYER_INFO(msg, ...) \
	do { if (g_xplayer_msg_level >= 2) \
		pr_info("[XPLAYER I]:%s %d: "msg, __func__, __LINE__, ## __VA_ARGS__); \
	} while (0)

#define XPLAYER_DBG(msg, ...) \
	do { if (g_xplayer_msg_level >= 3) \
		pr_info("[XPLAYER D]:%s %d: "msg, __func__, __LINE__, ## __VA_ARGS__); \
	} while (0)

void xplayer_slice_enc_done(struct dma_buf *buf, int offset,
		int length, int slice_index, u64 timestamp);
void xplayer_set_display_dma_buf(struct dma_buf *buf,
		struct xplayer_cmdlist_config *config,
		struct xplayer_iommu_format_info *iommu_info);
void xplayer_get_cmdlist(struct xplayer_cmdlist_addr *info);

#endif /* _XRING_XPLAYER_UTILS_H */
