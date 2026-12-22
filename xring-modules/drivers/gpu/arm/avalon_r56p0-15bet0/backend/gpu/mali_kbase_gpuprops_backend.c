// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 *
 * (C) COPYRIGHT 2014-2025 ARM Limited. All rights reserved.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU license.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, you can access it online at
 * http://www.gnu.org/licenses/gpl-2.0.html.
 *
 */

/*
 * Base kernel property query backend APIs
 */

#include <mali_kbase.h>
#include <mali_kbase_am_reg.h>
#include <device/mali_kbase_device.h>
#include <mali_kbase_hwaccess_gpuprops.h>
#include <mali_kbase_gpuprops_private_types.h>
#include <mali_kbase_io.h>
#if IS_ENABLED(CONFIG_MALI_XR_PG_SUPPORT)
#include <mali_kbase_xr_pg.h>
#endif

int kbase_backend_gpuprops_get(struct kbase_device *kbdev, struct kbasep_gpuprops_regdump *regdump)
{
	uint i;
#if IS_ENABLED(CONFIG_MALI_XR_PG_SUPPORT)
	u64 shader_present_mask = 0;
	u64 ne_present_mask = 0;
#endif
	/* regdump is zero intiialized, individual entries do not need to be explicitly set */
	regdump->gpu_id = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(GPU_ID));

	regdump->shader_present = kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(SHADER_PRESENT));
#if IS_ENABLED(CONFIG_MALI_XR_PG_SUPPORT)
	if (kbase_xr_get_pg_info(kbdev, &shader_present_mask, &ne_present_mask))
		return -EINVAL;
	if (shader_present_mask != 0)
		regdump->shader_present = regdump->shader_present & shader_present_mask;
#endif
	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(TILER_PRESENT)))
		regdump->tiler_present = kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(TILER_PRESENT));
	regdump->l2_present = kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(L2_PRESENT));
	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(AS_PRESENT)))
		regdump->as_present = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(AS_PRESENT));
	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(STACK_PRESENT)))
		regdump->stack_present = kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(STACK_PRESENT));

	regdump->thread_max_threads = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(THREAD_MAX_THREADS));
	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(THREAD_MAX_WORKGROUP_SIZE)))
		regdump->thread_max_workgroup_size =
			kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(THREAD_MAX_WORKGROUP_SIZE));
	if (kbase_reg_is_valid(kbdev, WINDOW_DISCOVER_ENUM(THREAD_NUM_ACTIVE_GRANULARITY)))
		regdump->thread_num_active_granularity = kbase_reg_read32(
			kbdev, WINDOW_DISCOVER_ENUM(THREAD_NUM_ACTIVE_GRANULARITY));
	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(THREAD_MAX_BARRIER_SIZE)))
		regdump->thread_max_barrier_size =
			kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(THREAD_MAX_BARRIER_SIZE));

	regdump->thread_features = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(THREAD_FEATURES));

	/* Feature Registers */
	/* AMBA_FEATURES enum is mapped to COHERENCY_FEATURES enum */
	regdump->coherency_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(COHERENCY_FEATURES));

	if (kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_CORE_FEATURES))
		regdump->core_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(CORE_FEATURES));

	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(GPU_FEATURES)))
		regdump->gpu_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(GPU_FEATURES));
	/* Only applicable to GPUs with power control domain registers */
	if (kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_POWER_CONTROL)) {
		regdump->base_present = kbase_reg_read64(kbdev, HOST_POWER_ENUM(BASE_PRESENT));
		regdump->neural_present = kbase_reg_read64(kbdev, HOST_POWER_ENUM(NEURAL_PRESENT));
#if IS_ENABLED(CONFIG_MALI_XR_PG_SUPPORT)
		if (ne_present_mask != 0)
			regdump->neural_present = regdump->neural_present & ne_present_mask;
#endif
	}

	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(TILER_FEATURES)))
		regdump->tiler_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(TILER_FEATURES));
	regdump->l2_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(L2_FEATURES));
	regdump->mem_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(MEM_FEATURES));
	regdump->mmu_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(MMU_FEATURES));

	if (kbdev->gpu_props.gpu_id.arch_id >= GPU_ID_ARCH_MAKE(14, 10, 0)) {
		u64 texture_features =
			kbase_reg_read64(kbdev, WINDOW_DISCOVER_ENUM(TEXTURE_FEATURES));
		regdump->texture_features[0] = (u32)texture_features;
		regdump->texture_features[1] = (u32)(texture_features >> 32);
	} else {
		for (i = 0; i < BASE_GPU_NUM_TEXTURE_FEATURES_REGISTERS; i++)
			regdump->texture_features[i] =
				kbase_reg_read32(kbdev, GPU_TEXTURE_FEATURES_OFFSET(i));
	}

	if (!kbase_io_has_gpu(kbdev))
		return -EIO;
	return 0;
}

int kbase_backend_gpuprops_get_curr_config(struct kbase_device *kbdev,
					   struct kbase_current_config_regdump *curr_config_regdump)
{
	if (WARN_ON(!kbdev) || WARN_ON(!curr_config_regdump))
		return -EINVAL;

	curr_config_regdump->mem_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(MEM_FEATURES));
	curr_config_regdump->l2_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(L2_FEATURES));
	curr_config_regdump->shader_present =
		kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(SHADER_PRESENT));
	curr_config_regdump->l2_present = kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(L2_PRESENT));

	if (!kbase_io_has_gpu(kbdev))
		return -EIO;

	return 0;
}

int kbase_backend_gpuprops_get_l2_features(struct kbase_device *kbdev,
					   struct kbasep_gpuprops_regdump *regdump)
{
	if (kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_L2_CONFIG)) {
		regdump->l2_features = KBASE_REG_READ(kbdev, GPU_CONTROL_ENUM(L2_FEATURES));
		if (kbdev->am_standalone)
			regdump->l2_config =
				kbase_am_reg_read32(kbdev, KBASE_REG_EXT_SYS, AM_SYSTEM__L2_CONFIG);
		else
			regdump->l2_config = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(L2_CONFIG));

		if (kbase_hw_has_l2_slice_hash_feature(kbdev)) {
			uint i;
			for (i = 0; i < GPU_L2_SLICE_HASH_COUNT; i++) {
				if (kbdev->am_standalone)
					regdump->l2_slice_hash[i] =
						kbase_am_reg_read32(kbdev, KBASE_REG_EXT_SYS,
								    AM_SYSTEM__L2C_SLICE_HASH(i));
				else
					regdump->l2_slice_hash[i] = kbase_reg_read32(
						kbdev, GPU_L2_SLICE_HASH_OFFSET(i));
			}
		}

		if (!kbase_io_has_gpu(kbdev))
			return -EIO;
	}

	return 0;
}
