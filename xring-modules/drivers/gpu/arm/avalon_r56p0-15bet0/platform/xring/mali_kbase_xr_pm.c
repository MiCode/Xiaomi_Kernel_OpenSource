// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */

#include <mali_kbase.h>
#include <mali_kbase_defs.h>
#include <device/mali_kbase_device.h>
#include <linux/pm_runtime.h>
#include <linux/regulator/consumer.h>
#include <linux/delay.h>
#include <platform/xring/mali_kbase_config_platform.h>
#include <linux/mali_hw_access.h>
#include <platform/xring/mali_kbase_xr_dvfs.h>
#if IS_ENABLED(CONFIG_MALI_XR_GPU_POWER_BACKUP)
#include <platform/xring/mali_kbase_xr_power_backup.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_GPU_SMMU)
#include <soc/xring/xring_smmu_wrapper.h>
#endif

#define REGULATOR_MAX_LOOP_COUNT 3
#define STEP_DELAY_TIME 5
#define BIG_CORE_CPU8 8
#define BIG_CORE_CPU9 9

#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
void kbase_xr_dvfs_resume(struct kbase_device *kbdev)
{
	int gpufreq_refcount = 0;
	struct xr_gpufreq_ops *gpufreq_ops = &kbdev->gpu_dev_data.gpufreq_ops;

	if (atomic_read(&kbdev->gpu_dev_data.gpudvfs_ready) == 1) {
		gpufreq_refcount = atomic_read(&kbdev->gpu_dev_data.gpufreq_refcount);
		if (gpufreq_refcount == 0 && gpufreq_ops->gpufreq_resume) {
			gpufreq_ops->gpufreq_resume(XR_GPUFREQ_TOP);
			gpufreq_ops->gpufreq_resume(XR_GPUFREQ_CORE);
			atomic_inc(&kbdev->gpu_dev_data.gpufreq_refcount);
		}
	}
}

void kbase_xr_dvfs_suspend(struct kbase_device *kbdev)
{
	int gpufreq_refcount = 0;
	struct xr_gpufreq_ops *gpufreq_ops = &kbdev->gpu_dev_data.gpufreq_ops;

	if (atomic_read(&kbdev->gpu_dev_data.gpudvfs_ready) == 1) {
		gpufreq_refcount = atomic_read(&kbdev->gpu_dev_data.gpufreq_refcount);
		if (gpufreq_refcount != 0 && gpufreq_ops->gpufreq_suspend) {
			gpufreq_ops->gpufreq_suspend(XR_GPUFREQ_CORE);
			gpufreq_ops->gpufreq_suspend(XR_GPUFREQ_TOP);
			gpufreq_refcount = atomic_dec_return(&kbdev->gpu_dev_data.gpufreq_refcount);
			if (unlikely(gpufreq_refcount != 0))
				dev_err(kbdev->dev,
					"%s called not match, gpufreq_refcount:[%d]\n",
					__func__, gpufreq_refcount);
		}
	}
}
#endif

#if IS_ENABLED(CONFIG_MALI_XR_GPU_SMMU)
static int kbase_xr_smmu_enable(struct kbase_device *kbdev)
{
	int ret;

	ret = xring_smmu_tcu_ctrl(kbdev->dev, XRING_SMMU_TCU_POWER_ON);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tcu linkup failed: %d", ret);
		return ret;
	}
	ret = xring_smmu_tbu_ctrl(kbdev->dev, "gpu_smmu_tbu0", XRING_SMMU_TBU_POWER_ON);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tbu0 linkup failed: %d", ret);
		return ret;
	}
	ret = xring_smmu_tbu_ctrl(kbdev->dev, "gpu_smmu_tbu1", XRING_SMMU_TBU_POWER_ON);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tbu1 linkup failed: %d", ret);
		return ret;
	}
	ret = xring_smmu_tbu_ctrl(kbdev->dev, "gpu_smmu_tbu2", XRING_SMMU_TBU_POWER_ON);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tbu2 linkup failed: %d", ret);
		return ret;
	}
	ret = xring_smmu_tbu_ctrl(kbdev->dev, "gpu_smmu_tbu3", XRING_SMMU_TBU_POWER_ON);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tbu3 linkup failed: %d", ret);
		return ret;
	}

	return 0;
}

static int kbase_xr_smmu_disable(struct kbase_device *kbdev)
{
	int ret;

	ret = xring_smmu_tbu_ctrl(kbdev->dev, "gpu_smmu_tbu0", XRING_SMMU_TBU_POWER_OFF);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tbu linkdown failed: %d\n", ret);
		return ret;
	}
	ret = xring_smmu_tbu_ctrl(kbdev->dev, "gpu_smmu_tbu1", XRING_SMMU_TBU_POWER_OFF);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tbu1 linkdown failed: %d\n", ret);
		return ret;
	}
	ret = xring_smmu_tbu_ctrl(kbdev->dev, "gpu_smmu_tbu2", XRING_SMMU_TBU_POWER_OFF);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tbu2 linkdown failed: %d\n", ret);
		return ret;
	}
	ret = xring_smmu_tbu_ctrl(kbdev->dev, "gpu_smmu_tbu3", XRING_SMMU_TBU_POWER_OFF);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tbu3 linkdown failed: %d\n", ret);
		return ret;
	}

	ret = xring_smmu_tcu_ctrl(kbdev->dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret < 0) {
		dev_err(kbdev->dev, "GPU smmu tcu linkdown failed: %d\n", ret);
		return ret;
	}
	return 0;
}
#endif

static int kbase_xr_regulator_enable(struct kbase_device *kbdev, struct regulator *regulator)
{
	int loop_count = 0;

	while (loop_count < REGULATOR_MAX_LOOP_COUNT && unlikely(regulator_enable(regulator))) {
		dev_err(kbdev->dev, "Failed to enable regulator, retry...%d", ++loop_count);
		udelay(STEP_DELAY_TIME * loop_count);
	}

	if (loop_count == REGULATOR_MAX_LOOP_COUNT) {
		dev_err(kbdev->dev, "Regulator enable failed\n");
#if IS_ENABLED(CONFIG_MALI_XR_MDR)
		kbase_xr_mdr_system_error(kbdev, NULL, MODID_GPU_REGULATOR_ON_FAIL, 0, 0);
#endif
		return -1;
	}
	return 0;
}

static int kbase_xr_regulator_disable(struct kbase_device *kbdev, struct regulator *regulator)
{
	int loop_count = 0;

	while (loop_count < REGULATOR_MAX_LOOP_COUNT && unlikely(regulator_disable(regulator))) {
		dev_err(kbdev->dev, "Failed to disable regulator, retry...%d", ++loop_count);
		udelay(STEP_DELAY_TIME * loop_count);
	}

	if (loop_count == REGULATOR_MAX_LOOP_COUNT) {
		dev_err(kbdev->dev, "Regulator disable failed\n");
#if IS_ENABLED(CONFIG_MALI_XR_MDR)
		kbase_xr_mdr_system_error(kbdev, NULL, MODID_GPU_REGULATOR_OFF_FAIL, 0, 0);
#endif
		return -1;
	}
	return 0;
}

/* Find the best-performing non-idle online CPU, excluding exclude_cpu and big cores 8/9 */
static unsigned int cpuid_max_capacity_exclude(unsigned int exclude_cpu)
{
	int cpu;
	unsigned int best_cpuid = exclude_cpu;
	unsigned long max_capacity = 0;
	unsigned long capability;

	for_each_online_cpu(cpu) {
		if (cpu == exclude_cpu ||
		    cpu == BIG_CORE_CPU8 || cpu == BIG_CORE_CPU9 ||
		    available_idle_cpu(cpu))
			continue;
		capability = arch_scale_freq_capacity(cpu);
		if (capability > max_capacity) {
			max_capacity = capability;
			best_cpuid = cpu;
		}
	}

	return best_cpuid;
}

static void kbase_xr_slc_enable_async(void *data)
{
	struct kbase_device *kbdev = (struct kbase_device *)data;

	if (atomic_cmpxchg(&kbdev->gpu_dev_data.slc_enable_claimed, 0, 1) != 0)
		return;

#if IS_ENABLED(CONFIG_MALI_XR_SLC)
	kbase_xr_slc_enable(kbdev);
#endif
	WRITE_ONCE(kbdev->gpu_dev_data.slc_enabled, true);
	wake_up(&kbdev->gpu_dev_data.slc_enable_wq);
}

static int kbase_xr_update_power_state(struct kbase_device *kbdev, bool power_on_desired)
{
	if (!kbdev->gpu_dev_data.gpu_subchip || !kbdev->gpu_dev_data.gpu_subsys || !kbdev->gpu_dev_data.gpu_core) {
		dev_err(kbdev->dev, "Invalid regulator\n");
		return -EINVAL;
	}
#if IS_ENABLED(CONFIG_MALI_XR_SHOW_TRACE)
	GPU_ATRACE_FUNC_BEGIN();
#endif
	if (power_on_desired) {
		unsigned int target_cpu;
		if (unlikely(kbase_xr_regulator_enable(kbdev,
			kbdev->gpu_dev_data.gpu_subchip)))
				return -EINVAL;
		WRITE_ONCE(kbdev->gpu_dev_data.slc_enabled, false);
		atomic_set(&kbdev->gpu_dev_data.slc_enable_claimed, 0);

		if (num_online_cpus() > 1) {
			target_cpu = cpuid_max_capacity_exclude(smp_processor_id());
			smp_call_function_single(target_cpu, kbase_xr_slc_enable_async, kbdev, 0);
		} else {
#if IS_ENABLED(CONFIG_MALI_XR_SLC)
			kbase_xr_slc_enable(kbdev);
#endif
			WRITE_ONCE(kbdev->gpu_dev_data.slc_enabled, true);
		}
#if IS_ENABLED(CONFIG_MALI_XR_GPU_SMMU)
		kbase_xr_smmu_enable(kbdev);
#endif

		if (unlikely(kbase_xr_regulator_enable(kbdev,
			kbdev->gpu_dev_data.gpu_subsys)))
			return -EINVAL;

		if (unlikely(kbase_xr_regulator_enable(kbdev,
			kbdev->gpu_dev_data.gpu_core)))
			return -EINVAL;

		if (!READ_ONCE(kbdev->gpu_dev_data.slc_enabled)) {
			if (atomic_cmpxchg(&kbdev->gpu_dev_data.slc_enable_claimed, 0, 1) == 0) {

#if IS_ENABLED(CONFIG_MALI_XR_SLC)
				kbase_xr_slc_enable(kbdev);
#endif
			} else {
				wait_event(kbdev->gpu_dev_data.slc_enable_wq,
					READ_ONCE(kbdev->gpu_dev_data.slc_enabled));
			}
		}
	} else {
#if IS_ENABLED(CONFIG_MALI_XR_SLC)
		kbase_xr_slc_disable(kbdev);
#endif
#if IS_ENABLED(CONFIG_MALI_XR_GPU_SMMU)
		kbase_xr_smmu_disable(kbdev);
#endif
		kbase_xr_regulator_disable(kbdev,
					kbdev->gpu_dev_data.gpu_core);
		kbase_xr_regulator_disable(kbdev,
					kbdev->gpu_dev_data.gpu_subsys);
		kbase_xr_regulator_disable(kbdev,
					kbdev->gpu_dev_data.gpu_subchip);
	}
#if IS_ENABLED(CONFIG_MALI_XR_SHOW_TRACE)
	GPU_ATRACE_FUNC_END();
#endif
	return 0;
}

static inline int kbase_xr_power_on(struct kbase_device *kbdev)
{
	int ret = 0;

#if IS_ENABLED(CONFIG_MALI_XR_GPU_POWER_BACKUP)
	ret = enable_xr_gpu_power_control(kbdev);
	if (ret == -1)
		dev_err(kbdev->dev, "GPU power on backup failed");
#else
	ret = kbase_xr_update_power_state(kbdev, true);
#endif
	return ret;
}

static inline int kbase_xr_power_off(struct kbase_device *kbdev)
{
	int ret = 0;
#if IS_ENABLED(CONFIG_MALI_XR_GPU_POWER_BACKUP)
	ret = disable_xr_gpu_power_control(kbdev);
	if (ret == -1)
		dev_err(kbdev->dev, "GPU power off backup failed");
#else
	ret = kbase_xr_update_power_state(kbdev, false);
#endif
	return ret;
}

int kbase_xr_power_init(struct kbase_device *kbdev)
{
#if defined(CONFIG_REGULATOR)
	kbdev->gpu_dev_data.gpu_subchip = devm_regulator_get(kbdev->dev, "gpu_subchip");
	if (IS_ERR(kbdev->gpu_dev_data.gpu_subchip)) {
		dev_err(kbdev->dev, "Failed to get gpu_subchip regulator\n");
		return -EINVAL;
	}

	kbdev->gpu_dev_data.gpu_subsys = devm_regulator_get(kbdev->dev, "gpu_top");
	if (IS_ERR(kbdev->gpu_dev_data.gpu_subsys)) {
		dev_err(kbdev->dev, "Failed to get gpu_subsys regulator\n");
		return -EINVAL;
	}

	kbdev->gpu_dev_data.gpu_core = devm_regulator_get(kbdev->dev, "gpu_core");
	if (IS_ERR(kbdev->gpu_dev_data.gpu_core)) {
		dev_err(kbdev->dev, "Failed to get gpu_core regulator\n");
		return -EINVAL;
	}
#else
	return -ENODEV;
#endif
	atomic_set(&kbdev->gpu_dev_data.regulator_refcount, 0);

	init_waitqueue_head(&kbdev->gpu_dev_data.slc_enable_wq);
	return 0;
}

static int pm_callback_power_on(struct kbase_device *kbdev)
{
	unsigned long flags;

	dev_dbg(kbdev->dev, "%s %pK\n", __func__, (void *)kbdev->dev->pm_domain);

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	WARN_ON(kbase_io_is_gpu_powered(kbdev));
	if (likely(kbdev->csf.firmware_inited)) {
		WARN_ON(!atomic_read(&kbdev->pm.active_count));
		WARN_ON(kbdev->pm.runtime_active);
	}
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	kbase_xr_power_on(kbdev);

	return 1;
}

static void pm_callback_power_off(struct kbase_device *kbdev)
{
	unsigned long flags;

	dev_dbg(kbdev->dev, "%s\n", __func__);

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	WARN_ON(kbase_io_is_gpu_powered(kbdev));
	if (likely(kbdev->csf.firmware_inited)) {
		if (IS_ENABLED(CONFIG_MALI_DEBUG))
			WARN_ON(kbase_csf_scheduler_get_nr_active_csgs(kbdev) &&
				!kbase_io_is_aw_removed(kbdev));
		WARN_ON(kbdev->pm.backend.mcu_state != KBASE_MCU_OFF);
	}
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	/* Power down the GPU immediately */
	kbase_xr_power_off(kbdev);
}

static void pm_callback_runtime_gpu_active(struct kbase_device *kbdev)
{
	unsigned long flags;
	int error;

	lockdep_assert_held(&kbdev->pm.lock);
	if (!IS_ENABLED(CONFIG_PM))
		return;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	WARN_ON(!kbase_io_is_gpu_powered(kbdev));
	WARN_ON(!atomic_read(&kbdev->pm.active_count));
	WARN_ON(kbdev->pm.runtime_active);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	/* Call the async version here, otherwise there could be
	 * a deadlock if the runtime suspend operation is ongoing.
	 * Caller would have taken the kbdev->pm.lock and/or the
	 * scheduler lock, and the runtime suspend callback function
	 * will also try to acquire the same lock(s).
	 */
	error = pm_runtime_get(kbdev->dev);
	dev_dbg(kbdev->dev, "pm_runtime_get returned %d", error);

	kbdev->pm.runtime_active = true;
}

static void pm_callback_runtime_gpu_idle(struct kbase_device *kbdev)
{
	unsigned long flags;

	lockdep_assert_held(&kbdev->pm.lock);
	if (!IS_ENABLED(CONFIG_PM))
		return;

	dev_dbg(kbdev->dev, "%s", __func__);

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	WARN_ON(!kbase_io_is_gpu_powered(kbdev));
	WARN_ON(kbdev->pm.backend.l2_state != KBASE_L2_OFF);
	WARN_ON(atomic_read(&kbdev->pm.active_count));
	WARN_ON(!kbdev->pm.runtime_active);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	pm_runtime_mark_last_busy(kbdev->dev);
	pm_runtime_put_autosuspend(kbdev->dev);
	kbdev->pm.runtime_active = false;
}

static int kbase_device_runtime_init(struct kbase_device *kbdev)
{
	int ret = 0;

	dev_dbg(kbdev->dev, "%s\n", __func__);
	if (!IS_ENABLED(CONFIG_PM))
		return 0;

	pm_runtime_set_autosuspend_delay(kbdev->dev, AUTO_SUSPEND_DELAY);
	pm_runtime_use_autosuspend(kbdev->dev);

	pm_runtime_set_active(kbdev->dev);
	pm_runtime_enable(kbdev->dev);

	if (!pm_runtime_enabled(kbdev->dev)) {
		dev_warn(kbdev->dev, "pm_runtime not enabled");
		ret = -EINVAL;
	}
#if IS_ENABLED(CONFIG_PM)
	else if (atomic_read(&kbdev->dev->power.usage_count)) {
		dev_warn(kbdev->dev, "%s: Device runtime usage count unexpectedly non zero %d",
			__func__, atomic_read(&kbdev->dev->power.usage_count));
		ret = -EINVAL;
	}
#endif

	return ret;
}

static void kbase_device_runtime_disable(struct kbase_device *kbdev)
{
	dev_dbg(kbdev->dev, "%s\n", __func__);
	if (!IS_ENABLED(CONFIG_PM))
		return;
#if IS_ENABLED(CONFIG_PM)
	if (atomic_read(&kbdev->dev->power.usage_count))
		dev_warn(kbdev->dev, "%s: Device runtime usage count unexpectedly non zero %d",
			__func__, atomic_read(&kbdev->dev->power.usage_count));
#endif
	pm_runtime_disable(kbdev->dev);
}

static int pm_callback_runtime_on(struct kbase_device *kbdev)
{
	dev_dbg(kbdev->dev, "%s\n", __func__);
	return 0;
}

static void pm_callback_runtime_off(struct kbase_device *kbdev)
{
	dev_dbg(kbdev->dev, "%s\n", __func__);
}

static void pm_callback_resume(struct kbase_device *kbdev)
{
	int ret = pm_callback_runtime_on(kbdev);

	WARN_ON(ret);
}

static void pm_callback_suspend(struct kbase_device *kbdev)
{
	pm_callback_runtime_off(kbdev);
}

struct kbase_pm_callback_conf pm_callbacks = {
	.power_on_callback = pm_callback_power_on,
	.power_off_callback = pm_callback_power_off,
	.power_suspend_callback = pm_callback_suspend,
	.power_resume_callback = pm_callback_resume,
	.power_runtime_init_callback = kbase_device_runtime_init,
	.power_runtime_term_callback = kbase_device_runtime_disable,
	.power_runtime_on_callback = pm_callback_runtime_on,
	.power_runtime_off_callback = pm_callback_runtime_off,
	.power_runtime_gpu_idle_callback = pm_callback_runtime_gpu_idle,
	.power_runtime_gpu_active_callback = pm_callback_runtime_gpu_active,
};
