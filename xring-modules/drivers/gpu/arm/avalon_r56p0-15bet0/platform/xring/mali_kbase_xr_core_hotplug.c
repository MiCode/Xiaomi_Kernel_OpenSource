// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */

#include <mali_kbase.h>
#include <mali_kbase_defs.h>
#include <mali_kbase_hwaccess_pm.h>
#include <backend/gpu/mali_kbase_pm_internal.h>
#include <mali_kbase_xr_core_hotplug.h>

static int kbase_xr_set_coremask(struct kbase_device *kbdev, u64 new_core_mask)
{
	u64 shader_present;
	u64 devfreq_mask;
	u64 debug_mask;
	unsigned long flags;
	int ret = 0;
	struct kbase_pm_core_masks all_core_masks;

	kbase_csf_scheduler_lock(kbdev);
	kbase_pm_lock(kbdev);
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);

	all_core_masks = kbase_pm_ca_get_core_masks(kbdev);
	debug_mask = all_core_masks.pm_core_mask_debug;
	devfreq_mask = all_core_masks.pm_core_mask_devfreq;

	shader_present = kbdev->gpu_props.shader_present;

	/* Sanity checks on the new core-mask */
	if (kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_GOV_CORE_MASK_SUPPORT) &&
	    (new_core_mask == 0))
		/* Skip sanity checks when the value is 0x0 on GOV-CORE_MASK.
		 * 0x0 is a valid to ignore sys-core-mask and to use devfreq-core-mask instead.
		 */
		dev_dbg(kbdev->dev,
			"Zero is set on core-mask. Devfreq core-mask will be applied instead.");
	else if ((new_core_mask & shader_present) != new_core_mask) {
		dev_err(kbdev->dev,
			"Invalid requested core mask 0x%llX: Includes non-existent cores (present = 0x%llX)",
			new_core_mask, shader_present);
		ret = -EINVAL;
		goto exit;
	} else if (!(new_core_mask & shader_present & devfreq_mask)) {
		dev_err(kbdev->dev,
			"Invalid requested core mask 0x%llX: No intersection with currently available cores (present = 0x%llX, CA enabled = 0x%llX)",
			new_core_mask, kbdev->gpu_props.shader_present, devfreq_mask);
		ret = -EINVAL;
		goto exit;
	} else if (kbase_csf_dev_has_nx(kbdev)) {
		u64 neural_present = kbdev->gpu_props.neural_present;
		u64 sc_with_nx = shader_present & neural_present;

		if (!sc_with_nx) {
			dev_err(kbdev->dev,
				"No shader cores with NE cores present in configuration with NE!");
			ret = -EINVAL;
			goto exit;
		}

		if (!(new_core_mask & sc_with_nx)) {
			dev_err(kbdev->dev,
				"Invalid requested core mask 0x%llX: need to keep 1 core enabled for NE workloads!",
				new_core_mask);
			ret = -EINVAL;
			goto exit;
		}
	}

	if (debug_mask != new_core_mask)
		kbase_pm_set_debug_core_mask(kbdev, new_core_mask);

exit:
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
	kbase_pm_unlock(kbdev);
	kbase_csf_scheduler_unlock(kbdev);

	return ret;
}

static void kbase_xr_set_coremask_worker(struct work_struct *work)
{
	if (!work) {
		pr_err("mali: invalid work parameter");
		return;
	}
	struct kbase_device *kbdev =
		container_of(work, struct kbase_device,
			     gpu_dev_data.core_info.set_coremask_work);
	kbase_xr_set_coremask(kbdev, kbdev->gpu_dev_data.core_info.desired_coremask);
}

int kbase_xr_hotplug_core_init(struct kbase_device *kbdev)
{
	u64 *core_mask_table = NULL;
	const u32 max_core_num = hweight64(kbdev->gpu_props.shader_present);
	int i = 0;
	int j = 0;
	u64 shader_present = 0;
	u64 core_mask = 0;

	kbdev->gpu_dev_data.core_info.current_policy = HOTPLUG_POLICY_NONE;
	core_mask_table = kmalloc_array(max_core_num, sizeof(u64), GFP_KERNEL);
	if (!core_mask_table) {
		dev_err(kbdev->dev, "Kmalloc core_mask table failed");
		return -ENOMEM;
	}

	/* init core_mask_table */
	for (i = 0; i < max_core_num; i++) {
		shader_present = kbdev->gpu_props.shader_present;
		core_mask = 0;
		for (j = 0; j <= i; j++) {
			core_mask |= (1ull << (ffs(shader_present) - 1));
			shader_present &=  ~(1ull << (ffs(shader_present) - 1));
		}
		core_mask_table[i] = core_mask;
	}
	kbdev->gpu_dev_data.core_info.core_mask_table = core_mask_table;

	/* use workqueue to set coremask avoid deadlock */
	INIT_WORK(&kbdev->gpu_dev_data.core_info.set_coremask_work,
		  kbase_xr_set_coremask_worker);

	return 0;
}

void kbase_xr_hotplug_core_term(struct kbase_device *kbdev)
{
	cancel_work_sync(&kbdev->gpu_dev_data.core_info.set_coremask_work);
	if (kbdev->gpu_dev_data.core_info.core_mask_table) {
		kfree(kbdev->gpu_dev_data.core_info.core_mask_table);
		kbdev->gpu_dev_data.core_info.core_mask_table= NULL;
	}
}

static int kbase_xr_core_num_to_mask(struct kbase_device *kbdev, u32 core_num, u64 *core_mask)
{
	int max_core_num = hweight64(kbdev->gpu_props.shader_present);
	u64 *core_mask_table = kbdev->gpu_dev_data.core_info.core_mask_table;
	if (!core_mask_table) {
		dev_err(kbdev->dev, "Core mask table is null");
		return -EINVAL;
	}
	if (core_num < 1) {
		dev_warn(kbdev->dev, "Invalid core num parameter");
		return -EINVAL;
	}
	if (core_num > max_core_num)
		*core_mask = kbdev->gpu_props.shader_present;
	else
		*core_mask = core_mask_table[core_num - 1];

	return 0;
}

static int kbase_xr_enqueue_set_core_worker(struct kbase_device *kbdev, u32 core_num, enum kbase_hotplug_policy target_policy)
{
	int ret = 0;
	u64 core_mask = 0;

	ret = kbase_xr_core_num_to_mask(kbdev, core_num, &core_mask);
	if (ret) {
		dev_warn(kbdev->dev, " Invalid core_num param %d from policy %d",
			core_num, target_policy);
		return ret;
	}
	kbdev->gpu_dev_data.core_info.desired_coremask = core_mask;

	queue_work(system_freezable_power_efficient_wq,
			   &kbdev->gpu_dev_data.core_info.set_coremask_work);

	/* reset current policy when all core are set*/
	if (core_mask == kbdev->gpu_props.shader_present)
		kbdev->gpu_dev_data.core_info.current_policy = HOTPLUG_POLICY_NONE;
	else
		kbdev->gpu_dev_data.core_info.current_policy = target_policy;

	return 0;
}

int kbase_xr_hotplug_core_set_num(struct kbase_device *kbdev,
				enum kbase_hotplug_policy target_policy, u32 core_num)
{
	int ret = 0;
	u64 current_mask = 0;
	unsigned long flags;
	enum kbase_hotplug_policy current_policy;
	struct kbase_pm_core_masks all_core_masks;

	mutex_lock(&kbdev->gpu_dev_data.core_info.hotplug_policy_lock);
	current_policy = kbdev->gpu_dev_data.core_info.current_policy;
	if ((current_policy == HOTPLUG_POLICY_BCL_CONTROL && target_policy == HOTPLUG_POLICY_THERMAL_CONTROL) ||
			(current_policy == HOTPLUG_POLICY_THERMAL_CONTROL && target_policy == HOTPLUG_POLICY_BCL_CONTROL)) {
		current_mask = kbdev->pm.debug_core_mask;
		spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
		all_core_masks = kbase_pm_ca_get_core_masks(kbdev);
		current_mask = all_core_masks.pm_core_mask_alloc_en;

		if (core_num < hweight64(current_mask)) {
			spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
			ret = kbase_xr_enqueue_set_core_worker(kbdev, core_num, target_policy);
			mutex_unlock(&kbdev->gpu_dev_data.core_info.hotplug_policy_lock);
			return ret;
		}
		spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
	}

	if (current_policy < target_policy) {
		mutex_unlock(&kbdev->gpu_dev_data.core_info.hotplug_policy_lock);
		dev_warn(kbdev->dev, "Skip policy %d because there is higer policy %d in use",
			target_policy, current_policy);
		return -EINVAL;
	}

	ret = kbase_xr_enqueue_set_core_worker(kbdev, core_num, target_policy);
	mutex_unlock(&kbdev->gpu_dev_data.core_info.hotplug_policy_lock);
	return ret;
}

int kbase_xr_hotplug_core_set_mask(struct kbase_device *kbdev,
				enum kbase_hotplug_policy target_policy, u64 core_mask)
{
	enum kbase_hotplug_policy current_policy;

	mutex_lock(&kbdev->gpu_dev_data.core_info.hotplug_policy_lock);
	current_policy = kbdev->gpu_dev_data.core_info.current_policy;
	if (current_policy < target_policy) {
		mutex_unlock(&kbdev->gpu_dev_data.core_info.hotplug_policy_lock);
		dev_warn(kbdev->dev, "Skip policy %d because there is higer policy %d in use",
			target_policy, current_policy);
		return -EINVAL;
	}

	core_mask &= kbdev->gpu_props.shader_present;
	kbdev->gpu_dev_data.core_info.desired_coremask = core_mask;
	queue_work(system_freezable_power_efficient_wq,
			   &kbdev->gpu_dev_data.core_info.set_coremask_work);

	/* reset current policy when all core are set*/
	if (core_mask == kbdev->gpu_props.shader_present)
		kbdev->gpu_dev_data.core_info.current_policy = HOTPLUG_POLICY_NONE;
	else
		kbdev->gpu_dev_data.core_info.current_policy = target_policy;
	mutex_unlock(&kbdev->gpu_dev_data.core_info.hotplug_policy_lock);

	return 0;
}
