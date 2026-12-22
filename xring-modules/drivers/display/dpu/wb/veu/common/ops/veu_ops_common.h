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

#ifndef _VEU_OPS_COMMON_H_
#define _VEU_OPS_COMMON_H_

#include <linux/irqreturn.h>
#include <linux/types.h>

struct veu_data;

/**
 * struct veu_ops - VEU platform operations
 *
 * This structure provides the platform-specific callbacks used by the VEU
 * backend core. All callbacks are optional unless explicitly required by
 * the core code path; NULL callbacks are treated as no-op.
 *
 * @hw_init:
 *	Initialize hardware after power/clock are enabled and registers are
 *	accessible.
 * @hw_scene_ctrl_start:
 *	Start hardware scene control (e.g. kick-off a configured cmdlist/scene).
 * @hw_smmu_init:
 *	Initialize SMMU/MMU mapping and related configuration.
 * @hw_smmu_deinit:
 *	De-initialize SMMU/MMU state and cancel mappings.
 * @irq_hw_disable:
 *	Disable interrupt sources and/or mask IRQ at hardware level.
 * @irq_hw_enable:
 *	Enable interrupt sources and/or unmask IRQ at hardware level.
 * @irq_hw_handler:
 *	ISR handler for the platform IRQ.
 * @poweron_prepare:
 *	Optional. Earliest power-on stage hook, executed before regulator/clock
 *	operations in runtime-resume. Use this to apply platform constraints
 *	(e.g. DVFS vote) that must be in place prior to clock configuration.
 * @poweroff_finish:
 *	Optional. After power-off stage hook, executed after runtime-suspend
 *	finish turning off resources; also used by resume error unwind.
 * @drm_sid_set:
 *	Configure master's normal or drm sid.
 */
struct veu_ops {
	int (*hw_init)(struct veu_data *priv);
	int (*hw_scene_ctrl_start)(struct veu_data *priv);
	void (*hw_smmu_init)(struct veu_data *priv);
	void (*hw_smmu_deinit)(struct veu_data *priv);

	void (*irq_hw_disable)(struct veu_data *priv);
	void (*irq_hw_enable)(struct veu_data *priv);
	void (*dbg_irq_hw_disable)(struct veu_data *priv);
	void (*dbg_irq_hw_enable)(struct veu_data *priv);
	irqreturn_t (*irq_hw_handler)(int irq, void *ptr);
	irqreturn_t (*dbg_irq_hw_handler)(int irq, void *ptr);
	bool (*irq_hw_check)(struct veu_data *priv);

	int (*poweron_prepare)(struct veu_data *priv);
	void (*poweroff_finish)(struct veu_data *priv);
	void (*drm_sid_set)(struct veu_data *priv, bool drm_enable);
};

#endif /* _VEU_OPS_COMMON_H_ */
