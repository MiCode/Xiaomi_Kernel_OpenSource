/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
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

#ifndef _DPU_VIRT_PIPE_O3_H_
#define _DPU_VIRT_PIPE_O3_H_

#include "dpu_virt_pipe.h"
#include "dpu_kms.h"

void dpu_virt_pipe_prepare(struct dpu_kms_module_param *param);

void dpu_virt_pipe_commit(struct dpu_kms_module_param *param);

void dpu_virt_pipe_trigger(struct dpu_kms_module_param *param);

void dpu_virt_pipe_finish(struct dpu_kms_module_param *param);

#endif
