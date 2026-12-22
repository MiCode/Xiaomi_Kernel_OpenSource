/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef _DPU_DEBUGFS_H_
#define _DPU_DEBUGFS_H_

#include "dpu_kms.h"

/**
 * dpu_reg_dump_info - the reg dump info structure
 * @offset: the register offset based on dpu
 * @len: the register count which need to be dumped
 */
struct dpu_reg_dump_info {
	u32 offset;
	u32 len;
};

/**
 * dpu_debugfs - dpu debugfs data structure
 * @kms: dpu kms pointer
 * @debug_root: the dentry pointer of dpu debugfs root
 * @dpu_mem: the dpu memory info pointer
 * @reg_dump_info: the dpu iomem info pointer
 */
struct dpu_debugfs {
	struct dpu_kms *kms;
	struct dentry *debug_root;

	struct dpu_iomem *dpu_mem;
	struct dpu_reg_dump_info reg_dump_info;
};

static inline int dpu_debugfs_init(struct dpu_debugfs **debugfs, struct dpu_kms *kms)
{
	return 0;
}

static inline void dpu_debugfs_deinit(struct dpu_debugfs *debugfs)
{
}

#endif /* _DPU_DEBUGFS_H_ */
