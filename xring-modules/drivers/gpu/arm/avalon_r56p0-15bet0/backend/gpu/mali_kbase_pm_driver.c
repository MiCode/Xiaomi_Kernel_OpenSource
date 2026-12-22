// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 *
 * (C) COPYRIGHT 2010-2026 ARM Limited. All rights reserved.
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
 * Base kernel Power Management hardware control
 */

#include <mali_kbase.h>
#include <mali_kbase_am.h>
#include <mali_kbase_am_reg.h>
#include <mali_kbase_config_defaults.h>
#include <hw_access/mali_kbase_hw_access_regmap.h>
#include <tl/mali_kbase_tracepoints.h>
#include <mali_kbase_pm.h>
#include <mali_kbase_config_defaults.h>
#include <mali_kbase_smc.h>
#include <mali_kbase_io.h>

#include <csf/ipa_control/mali_kbase_csf_ipa_control.h>

#include <mali_kbase_reset_gpu.h>
#include <mali_kbase_ctx_sched.h>
#include <hwcnt/mali_kbase_hwcnt_context.h>
#include <mali_kbase_pbha.h>
#include <backend/gpu/mali_kbase_cache_policy_backend.h>
#include <device/mali_kbase_device.h>
#include <backend/gpu/mali_kbase_irq_internal.h>
#include <backend/gpu/mali_kbase_pm_internal.h>
#include <backend/gpu/mali_kbase_l2_mmu_config.h>
#if IS_ENABLED(CONFIG_MALI_XR_MDR)
#include <mali_kbase_xr_mdr.h>
#endif
#include "xr_timestamp.h"

#include <linux/delay.h>

#include <linux/of.h>

#define MAX_CORE_NUM 64

#ifdef CONFIG_MALI_CORESTACK
bool corestack_driver_control = true;
#else
bool corestack_driver_control; /* Default value of 0/false */
#endif
module_param(corestack_driver_control, bool, 0444);
MODULE_PARM_DESC(corestack_driver_control,
		 "Let the driver power on/off the GPU core stack independently "
		 "without involving the Power Domain Controller. This should "
		 "only be enabled on platforms for which integration of the PDC "
		 "to the Mali GPU is known to be problematic.");
KBASE_EXPORT_TEST_API(corestack_driver_control);

/**
 * enum kbase_gpu_state - The state of data in the GPU.
 *
 * @GPU_STATE_INTACT: The GPU state is intact
 * @GPU_STATE_LOST: The GPU state is lost
 * @GPU_STATE_IN_RESET: The GPU is in reset state
 *
 * This enumeration is private to the file. It is used as
 * the return values of platform specific PM
 * callback (*power_on_callback).
 */
enum kbase_gpu_state { GPU_STATE_INTACT = 0, GPU_STATE_LOST, GPU_STATE_IN_RESET };

/**
 * enum kbasep_pm_action - Actions that can be performed on a core.
 *
 * @ACTION_PRESENT: The cores that are present
 * @ACTION_READY: The cores that are ready
 * @ACTION_PWRON: Power on the cores specified
 * @ACTION_PWROFF: Power off the cores specified
 * @ACTION_PWRTRANS: The cores that are transitioning
 * @ACTION_PWRACTIVE: The cores that are active
 *
 * This enumeration is private to the file. Its values are set to allow
 * core_type_to_reg() function, which decodes this enumeration, to be simpler
 * and more efficient.
 */
enum kbasep_pm_action {
	ACTION_PRESENT,
	ACTION_READY,
	ACTION_PWRON,
	ACTION_PWROFF,
	ACTION_PWRTRANS,
	ACTION_PWRACTIVE
};

static u64 kbase_pm_get_state(struct kbase_device *kbdev, enum kbase_pm_core_type core_type,
			      enum kbasep_pm_action action);

static void kbase_pm_hw_issues_apply(struct kbase_device *kbdev);

static bool pwr_status_hard_reset_supported(struct kbase_device *kbdev)
{
	return kbdev->gpu_props.gpu_id.arch_id < GPU_ID_ARCH_MAKE(14, 10, 0);
}

static bool pwr_status_gpu_reset_allowed(struct kbase_device *kbdev)
{
	const u64 pwr_status = kbase_reg_read64(kbdev, HOST_POWER_ENUM(PWR_STATUS));

	/* Check if Host is allowed to do the GPU reset */
	if (!PWR_STATUS_ALLOW_SOFT_RESET_GET(pwr_status) ||
	    (pwr_status_hard_reset_supported(kbdev) &&
	     !PWR_STATUS_ALLOW_HARD_RESET_GET(pwr_status))) {
		dev_err(kbdev->dev, "PWR_STATUS value (%llx) doesn't allow GPU reset", pwr_status);
		return false;
	}

	return true;
}

static bool pwr_status_value_valid_post_reset(struct kbase_device *kbdev)
{
	const u64 pwr_status = kbase_reg_read64(kbdev, HOST_POWER_ENUM(PWR_STATUS));

	/* Check if Host is allowed to control the power for all power domains and none
	 * of the controls are delegated.
	 */
	if (!PWR_STATUS_ALLOW_L2_GET(pwr_status) || PWR_STATUS_DELEGATED_L2_GET(pwr_status) ||
	    !PWR_STATUS_ALLOW_TILER_GET(pwr_status) || PWR_STATUS_DELEGATED_TILER_GET(pwr_status) ||
	    !PWR_STATUS_ALLOW_SHADER_GET(pwr_status) ||
	    PWR_STATUS_DELEGATED_SHADER_GET(pwr_status) ||
	    (kbase_csf_dev_has_nx(kbdev) && (!PWR_STATUS_ALLOW_NEURAL_GET(pwr_status) ||
					     PWR_STATUS_DELEGATED_NEURAL_GET(pwr_status)))) {
		dev_err(kbdev->dev, "Unexpected value (%llx) of PWR_STATUS register post reset",
			pwr_status);
		return false;
	}

	return true;
}

bool kbase_pm_is_mcu_desired(struct kbase_device *kbdev)
{
	lockdep_assert_held(&kbdev->hwaccess_lock);

	if (unlikely(!kbdev->csf.firmware_inited))
		return false;

	if (kbdev->pm.backend.l2_force_off_after_mcu_halt)
		return false;

	/* Check if policy changing transition needs MCU to be off. */
	if (unlikely(kbdev->pm.backend.policy_change_clamp_state_to_off))
		return false;

	/* Check if MCU should be ON */
	if (kbdev->pm.backend.mcu_desired)
		return true;

	/* For always_on policy, the MCU needs to be kept on even if not required
	 * by Scheduler.
	 * But if System suspend or unload of Kbase is being done then the whole
	 * GPU needs to be turned off. To know that check for the l2_desired flag.
	 */
	if (kbase_pm_no_mcu_core_pwroff(kbdev) && kbdev->pm.backend.l2_desired)
		return true;

	if (IS_ENABLED(CONFIG_PM)) {
		return kbdev->pm.backend.gpu_wakeup_override ||
		       kbdev->pm.backend.runtime_suspend_abort_reason != ABORT_REASON_NONE;
	}

	return false;
}

bool kbase_pm_is_l2_desired(struct kbase_device *kbdev)
{
	if (unlikely(kbdev->pm.backend.policy_change_clamp_state_to_off))
		return false;

	/* Power up the L2 cache only when MCU is desired */
	if (likely(kbdev->csf.firmware_inited))
		return kbase_pm_is_mcu_desired(kbdev);

	return kbdev->pm.backend.l2_desired;
}

#define ACTION_TYPE_TO_REG_HOST_POWER(core_name)                      \
	{                                                             \
		switch (action) {                                     \
		case ACTION_PRESENT:                                  \
			reg = HOST_POWER_ENUM(core_name##_PRESENT);   \
			break;                                        \
		case ACTION_READY:                                    \
			reg = HOST_POWER_ENUM(core_name##_READY);     \
			break;                                        \
		case ACTION_PWRON:                                    \
			fallthrough;                                  \
		case ACTION_PWROFF:                                   \
			reg = HOST_POWER_ENUM(PWR_CMDARG);            \
			break;                                        \
		case ACTION_PWRTRANS:                                 \
			reg = HOST_POWER_ENUM(core_name##_PWRTRANS);  \
			break;                                        \
		case ACTION_PWRACTIVE:                                \
			reg = HOST_POWER_ENUM(core_name##_PWRACTIVE); \
			break;                                        \
		default:                                              \
			dev_err(kbdev->dev, "Invalid action");        \
			break;                                        \
		}                                                     \
	}

#define ACTION_TYPE_TO_REG_HOST_POWER_NO_PWRACTIVE(core_name)        \
	{                                                            \
		switch (action) {                                    \
		case ACTION_PRESENT:                                 \
			reg = HOST_POWER_ENUM(core_name##_PRESENT);  \
			break;                                       \
		case ACTION_READY:                                   \
			reg = HOST_POWER_ENUM(core_name##_READY);    \
			break;                                       \
		case ACTION_PWRON:                                   \
			fallthrough;                                 \
		case ACTION_PWROFF:                                  \
			reg = HOST_POWER_ENUM(PWR_CMDARG);           \
			break;                                       \
		case ACTION_PWRTRANS:                                \
			reg = HOST_POWER_ENUM(core_name##_PWRTRANS); \
			break;                                       \
		default:                                             \
			dev_err(kbdev->dev, "Invalid action");       \
			break;                                       \
		}                                                    \
	}

#define ACTION_TYPE_TO_REG_GPU_CONTROL(core_name)                      \
	{                                                              \
		switch (action) {                                      \
		case ACTION_PRESENT:                                   \
			reg = GPU_CONTROL_ENUM(core_name##_PRESENT);   \
			break;                                         \
		case ACTION_READY:                                     \
			reg = GPU_CONTROL_ENUM(core_name##_READY);     \
			break;                                         \
		case ACTION_PWRON:                                     \
			reg = GPU_CONTROL_ENUM(core_name##_PWRON);     \
			break;                                         \
		case ACTION_PWROFF:                                    \
			reg = GPU_CONTROL_ENUM(core_name##_PWROFF);    \
			break;                                         \
		case ACTION_PWRTRANS:                                  \
			reg = GPU_CONTROL_ENUM(core_name##_PWRTRANS);  \
			break;                                         \
		case ACTION_PWRACTIVE:                                 \
			reg = GPU_CONTROL_ENUM(core_name##_PWRACTIVE); \
			break;                                         \
		default:                                               \
			dev_err(kbdev->dev, "Invalid action");         \
			break;                                         \
		}                                                      \
	}

/**
 * core_type_to_reg - Decode a core type and action to a register.
 *
 * @kbdev:     The kbase device for the core
 * @core_type: The type of core
 * @action:    The type of action
 *
 * Given a core type (defined by kbase_pm_core_type) and an action (defined
 * by kbasep_pm_action) this function will return the register offset that
 * will perform the action on the core type. The register returned is the _LO
 * register and an offset must be applied to use the _HI register.
 *
 * Return: The register offset of the _LO register that performs an action of
 * type @action on a core of type @core_type.
 */
static u32 core_type_to_reg(struct kbase_device *kbdev, enum kbase_pm_core_type core_type,
			    enum kbasep_pm_action action)
{
	u32 reg = 0x0;

	if (kbdev->pm.backend.has_host_pwr_iface) {
		switch (core_type) {
		case KBASE_PM_CORE_L2:
			ACTION_TYPE_TO_REG_HOST_POWER(L2);
			break;
		case KBASE_PM_CORE_SHADER:
			ACTION_TYPE_TO_REG_HOST_POWER(SHADER);
			break;
		case KBASE_PM_CORE_TILER:
			ACTION_TYPE_TO_REG_HOST_POWER(TILER);
			break;
		case KBASE_PM_CORE_STACK:
			if (corestack_driver_control)
				ACTION_TYPE_TO_REG_HOST_POWER_NO_PWRACTIVE(STACK);
			break;
		case KBASE_PM_CORE_NEURAL:
			ACTION_TYPE_TO_REG_HOST_POWER(NEURAL);
			break;
		case KBASE_PM_CORE_BASE:
			ACTION_TYPE_TO_REG_HOST_POWER(BASE);
			break;
		default:
			dev_err(kbdev->dev, "Invalid core type for host power control");
			break;
		}
	} else {
		switch (core_type) {
		case KBASE_PM_CORE_L2:
			ACTION_TYPE_TO_REG_GPU_CONTROL(L2);
			break;
		case KBASE_PM_CORE_SHADER:
			ACTION_TYPE_TO_REG_GPU_CONTROL(SHADER);
			break;
		case KBASE_PM_CORE_TILER:
			ACTION_TYPE_TO_REG_GPU_CONTROL(TILER);
			break;
		case KBASE_PM_CORE_STACK:
			if (corestack_driver_control) {
				switch (action) {
				case ACTION_PRESENT:
					reg = GPU_CONTROL_ENUM(STACK_PRESENT);
					break;
				case ACTION_READY:
					reg = GPU_CONTROL_ENUM(STACK_READY);
					break;
				case ACTION_PWRON:
					reg = GPU_CONTROL_ENUM(STACK_PWRON);
					break;
				case ACTION_PWROFF:
					reg = GPU_CONTROL_ENUM(STACK_PWROFF);
					break;
				case ACTION_PWRTRANS:
					reg = GPU_CONTROL_ENUM(STACK_PWRTRANS);
					break;
				default:
					dev_err(kbdev->dev, "Invalid action for core stack");
				}
			}
			break;
		default:
			dev_err(kbdev->dev, "Invalid core type for gpu control");
			break;
		}
	}

	WARN_ON(!reg);
	return reg;
}

/**
 * pwr_cmd_constructor - Construct an on or off power command for a core type.
 *
 * @kbdev: The kbase device for the core
 * @core_type: The type of core to control
 * @action: ACTION_PWRON or ACTION_PWROFF
 *
 * Creates the 64 bit number to be written into the POWER_COMMAND register
 * for the specified action, and domain to control.
 * Also controls the ray tracing unit subdomain when controlling the shader.
 *
 * Return: The command to be written to the POWER_COMMAND register.
 */
static u64 pwr_cmd_constructor(struct kbase_device *kbdev, enum kbase_pm_core_type core_type,
			       enum kbasep_pm_action action)
{
	u64 pwr_cmd = 0x0;

	/* Set the command portion of the PWR_COMMAND */
	if (action == ACTION_PWRON)
		pwr_cmd = PWR_COMMAND_COMMAND_SET(pwr_cmd, PWR_COMMAND_COMMAND_POWER_UP);
	else if (action == ACTION_PWROFF)
		pwr_cmd = PWR_COMMAND_COMMAND_SET(pwr_cmd, PWR_COMMAND_COMMAND_POWER_DOWN);
	else
		dev_err(kbdev->dev, "Action invalid, must be ACTION_PWRON or ACTION_PWROFF.");

	/* Set the domain and sub-domain portion of the PWR_COMMAND */
	switch (core_type) {
	case KBASE_PM_CORE_L2:
		pwr_cmd = PWR_COMMAND_DOMAIN_SET(pwr_cmd, PWR_COMMAND_DOMAIN_L2);
		break;
	case KBASE_PM_CORE_TILER:
		pwr_cmd = PWR_COMMAND_DOMAIN_SET(pwr_cmd, PWR_COMMAND_DOMAIN_TILER);
		break;
	case KBASE_PM_CORE_BASE:
		pwr_cmd = PWR_COMMAND_DOMAIN_SET(pwr_cmd, PWR_COMMAND_DOMAIN_BASE);
		break;
	case KBASE_PM_CORE_STACK:
		pwr_cmd = PWR_COMMAND_DOMAIN_SET(pwr_cmd, PWR_COMMAND_DOMAIN_STACK);
		break;
	case KBASE_PM_CORE_SHADER:
		pwr_cmd = PWR_COMMAND_DOMAIN_SET(pwr_cmd, PWR_COMMAND_DOMAIN_SHADER);
		/* Enable RTU subdomain for the shader core */
		if (kbase_csf_dev_has_rtu(kbdev))
			pwr_cmd = PWR_COMMAND_SUBDOMAIN_SET(pwr_cmd, 0x01);
		break;
	case KBASE_PM_CORE_NEURAL:
		pwr_cmd = PWR_COMMAND_DOMAIN_SET(pwr_cmd, PWR_COMMAND_DOMAIN_NEURAL);
		break;
	default:
		dev_err(kbdev->dev, "Invalid core type for PWR_COMMAND use.");
		break;
	}
	return pwr_cmd;
}


/**
 * kbase_pm_invoke - Invokes an action on a core set
 *
 * @kbdev:     The kbase device structure of the device
 * @core_type: The type of core that the action should be performed on
 * @cores:     A bit mask of cores to perform the action on (low 32 bits)
 * @action:    The action to perform on the cores
 *
 * This function performs the action given by @action on a set of cores of a
 * type given by @core_type.
 */
static void kbase_pm_invoke(struct kbase_device *kbdev, enum kbase_pm_core_type core_type,
			    u64 cores, enum kbasep_pm_action action)
{
	u32 reg;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	reg = core_type_to_reg(kbdev, core_type, action);

	/* Tracing */
	if (cores) {
		if (action == ACTION_PWRON)
			switch (core_type) {
			case KBASE_PM_CORE_SHADER:
				KBASE_KTRACE_ADD(kbdev, PM_PWRON, NULL, cores);
				break;
			case KBASE_PM_CORE_TILER:
				KBASE_KTRACE_ADD(kbdev, PM_PWRON_TILER, NULL, cores);
				break;
			case KBASE_PM_CORE_L2:
				KBASE_KTRACE_ADD(kbdev, PM_PWRON_L2, NULL, cores);
				break;
			case KBASE_PM_CORE_NEURAL:
				KBASE_KTRACE_ADD(kbdev, PM_PWRON_NEURAL, NULL, cores);
				break;
			default:
				break;
			}
		else if (action == ACTION_PWROFF)
			switch (core_type) {
			case KBASE_PM_CORE_SHADER:
				KBASE_KTRACE_ADD(kbdev, PM_PWROFF, NULL, cores);
				break;
			case KBASE_PM_CORE_TILER:
				KBASE_KTRACE_ADD(kbdev, PM_PWROFF_TILER, NULL, cores);
				break;
			case KBASE_PM_CORE_L2:
				KBASE_KTRACE_ADD(kbdev, PM_PWROFF_L2, NULL, cores);
				/* disable snoops before L2 is turned off */
				kbase_pm_cache_snoop_disable(kbdev);
				break;
			case KBASE_PM_CORE_NEURAL:
				KBASE_KTRACE_ADD(kbdev, PM_PWROFF_NEURAL, NULL, cores);
				break;
			default:
				break;
			}
	}

	if (kbdev->pm.backend.has_host_pwr_iface) {
		kbase_reg_write64(kbdev, reg, cores);

		if (reg == HOST_POWER_ENUM(PWR_CMDARG)) {
			u64 pwr_cmd = pwr_cmd_constructor(kbdev, core_type, action);

			kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_COMMAND), pwr_cmd);
		}
	} else
		kbase_reg_write64(kbdev, reg, cores);
}

/**
 * kbase_pm_get_state - Get information about a core set
 *
 * @kbdev:     The kbase device structure of the device
 * @core_type: The type of core that the should be queried
 * @action:    The property of the cores to query
 *
 * This function gets information (chosen by @action) about a set of cores of
 * a type given by @core_type. It is a static function used by
 * kbase_pm_get_active_cores(), kbase_pm_get_trans_cores() and
 * kbase_pm_get_ready_cores().
 *
 * Return: A bit mask specifying the state of the cores
 */
static u64 kbase_pm_get_state(struct kbase_device *kbdev, enum kbase_pm_core_type core_type,
			      enum kbasep_pm_action action)
{
	u32 reg = core_type_to_reg(kbdev, core_type, action);

	if (reg == 0 || !kbase_reg_is_valid(kbdev, reg))
		return 0;

	return kbase_reg_read64(kbdev, reg);
}

/**
 * kbase_pm_get_present_cores - Get the cores that are present
 *
 * @kbdev: Kbase device
 * @core_type: The type of cores to query
 *
 * Return: Bitmask of the cores that are present
 */
u64 kbase_pm_get_present_cores(struct kbase_device *kbdev, enum kbase_pm_core_type core_type)
{
	if (WARN_ON(!kbdev))
		return 0;

	switch (core_type) {
	case KBASE_PM_CORE_L2:
		return kbdev->gpu_props.curr_config.l2_present;
	case KBASE_PM_CORE_SHADER:
		return kbdev->gpu_props.curr_config.shader_present;
	case KBASE_PM_CORE_TILER:
		return kbdev->gpu_props.tiler_present;
	case KBASE_PM_CORE_STACK:
		return kbdev->gpu_props.stack_present;
	case KBASE_PM_CORE_NEURAL:
		return kbdev->gpu_props.neural_present;
	case KBASE_PM_CORE_BASE:
		return kbdev->gpu_props.base_present;
	default:
		break;
	}
	WARN_ON(1);

	return 0;
}

KBASE_EXPORT_TEST_API(kbase_pm_get_present_cores);

/**
 * kbase_pm_get_active_cores - Get the cores that are "active"
 *                             (busy processing work)
 *
 * @kbdev: Kbase device
 * @core_type: The type of cores to query
 *
 * Return: Bitmask of cores that are active
 */
u64 kbase_pm_get_active_cores(struct kbase_device *kbdev, enum kbase_pm_core_type core_type)
{
	return kbase_pm_get_state(kbdev, core_type, ACTION_PWRACTIVE);
}

KBASE_EXPORT_TEST_API(kbase_pm_get_active_cores);

/**
 * kbase_pm_get_trans_cores - Get the cores that are transitioning between
 *                            power states
 *
 * @kbdev: Kbase device
 * @core_type: The type of cores to query
 *
 * Return: Bitmask of cores that are transitioning
 */
u64 kbase_pm_get_trans_cores(struct kbase_device *kbdev, enum kbase_pm_core_type core_type)
{
	return kbase_pm_get_state(kbdev, core_type, ACTION_PWRTRANS);
}

KBASE_EXPORT_TEST_API(kbase_pm_get_trans_cores);

/**
 * kbase_pm_get_ready_cores - Get the cores that are powered on
 *
 * @kbdev: Kbase device
 * @core_type: The type of cores to query
 *
 * Return: Bitmask of cores that are ready (powered on)
 */
u64 kbase_pm_get_ready_cores(struct kbase_device *kbdev, enum kbase_pm_core_type core_type)
{
	u64 result;

	result = kbase_pm_get_state(kbdev, core_type, ACTION_READY);

	switch (core_type) {
	case KBASE_PM_CORE_STACK:
		KBASE_KTRACE_ADD(kbdev, PM_CORES_POWERED_STACK, NULL, result);
		break;
	case KBASE_PM_CORE_SHADER:
		KBASE_KTRACE_ADD(kbdev, PM_CORES_POWERED, NULL, result);
		break;
	case KBASE_PM_CORE_TILER:
		KBASE_KTRACE_ADD(kbdev, PM_CORES_POWERED_TILER, NULL, result);
		break;
	case KBASE_PM_CORE_L2:
		KBASE_KTRACE_ADD(kbdev, PM_CORES_POWERED_L2, NULL, result);
		break;
	case KBASE_PM_CORE_NEURAL:
		KBASE_KTRACE_ADD(kbdev, PM_CORES_POWERED_NEURAL, NULL, result);
		break;
	default:
		break;
	}

	return result;
}

KBASE_EXPORT_TEST_API(kbase_pm_get_ready_cores);

static void kbase_pm_trigger_hwcnt_disable(struct kbase_device *kbdev)
{
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	/* See if we can get away with disabling hwcnt
	 * atomically, otherwise kick off a worker.
	 */
	if (kbase_hwcnt_context_disable_atomic(kbdev->hwcnt_gpu_ctx)) {
		backend->hwcnt_disabled = true;

	} else {
		kbase_hwcnt_context_queue_work(kbdev->hwcnt_gpu_ctx, &backend->hwcnt_disable_work);
	}
}

static void kbase_pm_l2_config_override(struct kbase_device *kbdev)
{
	u32 val;

	if (kbdev->am_standalone) {
		/* It is handled on kbase_am_power_on() on standalone mode
		 * where hardware issue is present.
		 */
		if (!kbase_hw_has_issue(kbdev, KBASE_HW_ISSUE_MAGNIHW_2434))
			kbase_am_l2_config_override(kbdev);
		return;
	}

	/*
	 * Skip if it is not supported
	 */
	if (!kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_L2_CONFIG))
		return;

	if (kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_PBHA_HWU)) {
		val = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(L2_CONFIG));
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(L2_CONFIG),
				  L2_CONFIG_PBHA_HWU_SET(val, kbdev->pbha_propagate_bits));
	}

	/*
	 * Skip if size and hash are not given explicitly,
	 * which means default values are used.
	 */
	if ((kbdev->l2_size_override == 0) && (kbdev->l2_hash_override == 0) &&
	    (!kbdev->l2_hash_values_override))
		return;

	val = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(L2_CONFIG));

	if (kbdev->l2_size_override) {
		val &= ~L2_CONFIG_SIZE_MASK;
		val |= (kbdev->l2_size_override << L2_CONFIG_SIZE_SHIFT);
	}

	if (kbdev->l2_hash_override) {
		WARN_ON(kbase_hw_has_l2_slice_hash_feature(kbdev));
		val &= ~L2_CONFIG_HASH_MASK;
		val |= (kbdev->l2_hash_override << L2_CONFIG_HASH_SHIFT);
	} else if (kbdev->l2_hash_values_override) {
		uint i;

		WARN_ON(!kbase_hw_has_l2_slice_hash_feature(kbdev));

		val &= ~L2_CONFIG_L2_SLICE_HASH_ENABLE_MASK;
		val |= (0x1 << L2_CONFIG_L2_SLICE_HASH_ENABLE_SHIFT);
		for (i = 0; i < GPU_L2_SLICE_HASH_COUNT; i++) {
			/* L2_SLICE_HASH, L2C_SLICE_HASH and ASN_HASH alias each other */
			if (kbdev->gpu_props.gpu_id.arch_id >= GPU_ID_ARCH_MAKE(14, 8, 4))
				dev_dbg(kbdev->dev, "Program 0x%x to L2C_SLICE_HASH[%u]\n",
					kbdev->l2_hash_values[i], i);
			else
				dev_dbg(kbdev->dev, "Program 0x%x to ASN_HASH[%u]\n",
					kbdev->l2_hash_values[i], i);
			kbase_reg_write32(kbdev, GPU_L2_SLICE_HASH_OFFSET(i),
					  kbdev->l2_hash_values[i]);
		}
	}

	dev_dbg(kbdev->dev, "Program 0x%x to L2_CONFIG\n", val);
	kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(L2_CONFIG), val);
}

static void kbase_pm_control_gpu_clock(struct kbase_device *kbdev)
{
	struct kbase_pm_backend_data *const backend = &kbdev->pm.backend;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	queue_work(system_wq, &backend->gpu_clock_control_work);
}

static const char *kbase_mcu_state_to_string(enum kbase_mcu_state state)
{
	const char *const strings[] = {
#define KBASEP_MCU_STATE(n) #n,
#include "mali_kbase_pm_mcu_states.h"
#undef KBASEP_MCU_STATE
	};
	if (WARN_ON((size_t)state >= ARRAY_SIZE(strings)))
		return "Bad MCU state";
	else
		return strings[state];
}

static void kbase_ktrace_log_mcu_state(struct kbase_device *kbdev, enum kbase_mcu_state state)
{
#if KBASE_KTRACE_ENABLE
	switch (state) {
#define KBASEP_MCU_STATE(n)                                       \
	case KBASE_MCU_##n:                                       \
		KBASE_KTRACE_ADD(kbdev, PM_MCU_##n, NULL, state); \
		break;
#include "mali_kbase_pm_mcu_states.h"
#undef KBASEP_MCU_STATE
	}
#else
	CSTD_UNUSED(kbdev);
	CSTD_UNUSED(state);
#endif
}

static inline bool kbase_pm_handle_mcu_core_attr_update(struct kbase_device *kbdev)
{
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;
	bool timer_update;
	bool core_mask_update;
	struct kbase_pm_core_masks all_core_masks;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	WARN_ON(backend->mcu_state != KBASE_MCU_ON);

	/* This function is only for cases where the MCU managing Cores, if
	 * the firmware mode is with host control, do nothing here.
	 */
	if (unlikely(kbdev->csf.firmware_hctl_core_pwr))
		return false;

	all_core_masks = kbase_pm_ca_get_core_masks(kbdev);
	core_mask_update = backend->shaders_avail != all_core_masks.pm_core_mask_alloc_en;

	timer_update = kbdev->csf.mcu_core_pwroff_dur_count !=
		       kbdev->csf.mcu_core_pwroff_reg_shadow;

	if (core_mask_update || timer_update)
		kbase_csf_firmware_update_core_attr(kbdev, timer_update, core_mask_update,
						    all_core_masks.pm_core_mask_alloc_en);

	return (core_mask_update || timer_update);
}

bool kbase_pm_is_mcu_inactive(struct kbase_device *kbdev, enum kbase_mcu_state state)
{
	lockdep_assert_held(&kbdev->hwaccess_lock);

	return ((state == KBASE_MCU_OFF) || (state == KBASE_MCU_IN_SLEEP));
}

void kbase_pm_enable_mcu_db_notification(struct kbase_device *kbdev)
{
	u32 val = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(MCU_CONTROL));

	lockdep_assert_held(&kbdev->hwaccess_lock);

	val &= ~MCU_CNTRL_DOORBELL_DISABLE_MASK;
	kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(MCU_CONTROL), val);
}

static int wait_mcu_active(struct kbase_device *kbdev)
{
	int err = 0;
	const u64 timeout_us =
		kbase_get_timeout_ms(kbdev, CSF_FIRMWARE_WAKE_UP_TIMEOUT) * USEC_PER_MSEC;

	if (kbdev->pm.backend.has_host_pwr_iface) {
		u32 glb_ack;
		err = read_poll_timeout_atomic(kbase_csf_fw_io_global_read, glb_ack,
					       GLB_ACK_STATE_GET(glb_ack) == GLB_ACK_STATE_ACTIVE,
					       1, timeout_us, true, &kbdev->csf.fw_io, GLB_ACK);
		if (unlikely(err))
			dev_warn(kbdev->dev, "GLB_ACK_STATE didn't change to active");
	}

	return err;
}

static void handle_sleep_initiate_state(struct kbase_device *kbdev)
{
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	if (likely(test_bit(KBASE_GPU_SUPPORTS_FW_SLEEP_ON_IDLE, &backend->gpu_sleep_allowed))) {
		bool mcu_on_soi = atomic_read(&kbdev->csf.scheduler.gpu_idle_timer_enabled) &&
				  atomic_read(&kbdev->csf.scheduler.fw_soi_enabled);
		bool db_notif_disabled = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(MCU_CONTROL)) &
					 MCU_CNTRL_DOORBELL_DISABLE_MASK;

		if (mcu_on_soi) {
			if (unlikely(!db_notif_disabled))
				goto pend_soi_sleep;
			backend->mcu_state = KBASE_MCU_ON_PEND_SLEEP;
			return;
		}

		WARN_ON_ONCE(db_notif_disabled);
		/* Wait for FW to be active (in case it was waking up
		 * from sleep) before sending the SLEEP request.
		 * If FW won't wake up after this time, we will cancel
		 * the sleep attempt. Transitioning to
		 * ON_PEND_SOI_SLEEP state allows us to roll back.
		 */
		if (wait_mcu_active(kbdev))
			goto pend_soi_sleep;

		/* Also ensure that any pending GLB_IDLE_TIMER config change
		 * has been handled by FW before sending the SLEEP request
		 * (in case it was about to go to automatic sleep). This could
		 * happen if there is a rapid change in the MCU state from
		 * IN_SLEEP->ON->ON_SLEEP_INITIATE: FW might not have handled
		 * the GLB_IDLE_TIMER disable request by this point even though
		 * the gpu_idle_timer_enable flag has been cleared.
		 */
		if (!kbase_csf_global_request_complete(kbdev, GLB_REQ_IDLE_DISABLE_MASK))
			return;
	}

	/* SoI is disabled or unsupported, so send a sleep request to FW.*/
	kbase_csf_firmware_trigger_mcu_sleep(kbdev);
	backend->mcu_state = KBASE_MCU_ON_PEND_SLEEP;
	return;

pend_soi_sleep:
	backend->exit_gpu_sleep_mode = true;
	wake_up(&backend->gpu_in_desired_state_wait);
	kbase_csf_scheduler_invoke_tick(kbdev);
	backend->mcu_state = KBASE_MCU_ON_PEND_SOI_SLEEP;
}

static void kbasep_pm_toggle_mcu_status_interrupt(struct kbase_device *kbdev, bool enable)
{
	u32 irq_mask;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	irq_mask = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_MASK));

	if (enable) {
		irq_mask |= MCU_STATUS_GPU_IRQ;
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_CLEAR), MCU_STATUS_GPU_IRQ);
	} else {
		irq_mask &= ~MCU_STATUS_GPU_IRQ;
	}

	kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_MASK), irq_mask);
}

/**
 * wait_mcu_as_inactive - Wait for AS used by MCU FW to get configured
 *
 * @kbdev: Pointer to the device.
 *
 * This function is called to wait for the AS used by MCU FW to get configured
 * before DB notification on MCU is enabled in waking up flow from sleep.
 */
static void wait_mcu_as_inactive(struct kbase_device *kbdev)
{
	u32 val;
	int err;
	const u32 timeout_us =
		kbase_get_timeout_ms(kbdev, KBASE_AS_INACTIVE_TIMEOUT) * USEC_PER_MSEC;
	lockdep_assert_held(&kbdev->hwaccess_lock);

	/* Wait for the AS_ACTIVE_INT bit to become 0 for the AS used by MCU FW */
	err = kbase_reg_poll32_timeout(kbdev, MMU_AS_OFFSET(MCU_AS_NR, STATUS), val,
				       !(val & AS_STATUS_AS_ACTIVE_INT_MASK), 10, timeout_us,
				       false);
	if (!WARN_ON_ONCE(err))
		return;

	dev_err(kbdev->dev, "AS_ACTIVE_INT bit stuck for AS %d used by MCU FW", MCU_AS_NR);

	if (kbase_prepare_to_reset_gpu(kbdev, 0))
		kbase_reset_gpu(kbdev);
}

/**
 * kbasep_pm_toggle_power_interrupt - Toggles the IRQ mask for power interrupts
 *
 * @kbdev:  Pointer to the device
 * @enable: boolean indicating to enable interrupts or not
 *
 * POWER_CHANGED_ALL or PWR_IRQ_POWER_CHANGED_ALL will be raised on PM an action,
 * depending on firmware or host side triggers it
 * The interrupt can be disabled after L2 has been turned on
 * when FW is controlling the power for the shader cores.
 * Correspondingly, the interrupt can be re-enabled
 * after the MCU has been disabled and before the power down of L2,
 * if kbase depends on the interrupt to judge the end of L2 power down,
 * otherwise kbase can poll on the L2 status register and wait till L2 power down ends
 */
static void kbasep_pm_toggle_power_interrupt(struct kbase_device *kbdev, bool enable)
{
	u32 irq_mask;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	if (kbdev->pm.backend.has_host_pwr_iface) {
		irq_mask = kbase_reg_read32(kbdev, HOST_POWER_ENUM(PWR_IRQ_MASK));

		if (enable) {
			irq_mask |= PWR_IRQ_POWER_CHANGED_ALL;
			kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_IRQ_CLEAR),
					  PWR_IRQ_POWER_CHANGED_ALL);
		} else
			irq_mask &= ~PWR_IRQ_POWER_CHANGED_ALL;

		kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_IRQ_MASK), irq_mask);
	} else {
		irq_mask = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_MASK));

		if (enable) {
			irq_mask |= POWER_CHANGED_ALL;
			kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_CLEAR),
					  POWER_CHANGED_ALL);
		} else
			irq_mask &= ~POWER_CHANGED_ALL;

		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_MASK), irq_mask);
	}
}

static u64 get_l2_power_off_done(struct kbase_device *kbdev)
{
	return kbase_pm_get_trans_cores(kbdev, KBASE_PM_CORE_L2) |
	       kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_L2);
}

static bool wait_for_l2_power_off(struct kbase_device *kbdev)
{
	u64 val;
	int err;
	const u32 timeout_us = kbase_get_timeout_ms(kbdev, CSF_PM_TIMEOUT) * USEC_PER_MSEC;

	err = mali_read_poll_timeout_atomic(get_l2_power_off_done, val,
					    ((val == 0) || kbase_io_is_aw_removed(kbdev)), 0,
					    timeout_us, 0, kbdev);

	if (err) {
		dev_err(kbdev->dev, "waiting for L2 power_off failed for error %d", err);
		return false;
	}

	return true;
}

/**
 * hctl_neural_accelerators_active - Check the neural accelerators are active
 *
 * @kbdev:         Pointer to the device
 *
 * This function is called to check if the required neural accelerators are active, after
 * shading engines became inactive. Check is done for the neural accelerator on all the
 * shader cores are not desired.
 *
 * Return: true if required neural accelerators are present and are active, otherwise false.
 */
static bool hctl_neural_accelerators_active(struct kbase_device *kbdev)
{
	u64 engines_active, engines_to_disable, engines_ready;
	const struct kbase_pm_core_masks all_core_masks = kbase_pm_ca_get_core_masks(kbdev);

	if (!kbase_csf_dev_has_nx(kbdev))
		return false;

	engines_active = kbase_pm_get_active_cores(kbdev, KBASE_PM_CORE_NEURAL);
	engines_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_NEURAL);
	engines_to_disable = engines_ready & ~all_core_masks.pm_core_mask_alloc_en;

	return !!(engines_to_disable & engines_active);
}

/**
 * hctl_neural_power_up_done - Trigger the power up of neural accelerators
 *
 * @kbdev:         Pointer to the device
 * @shaders_ready: Bitmask of shader cores (shading engines) that are ready.
 *
 * This function is called to initiate the power up of neural accelerators when Host
 * controls the power for shader cores. Power up is done for the neural accelerator
 * on all the shader cores that are in ready state.
 *
 * Return: true if power up is complete for required neural accelerators or there are
 *         no neural accelerators present, otherwise false.
 */
static bool hctl_neural_power_up_done(struct kbase_device *kbdev, u64 shaders_ready)
{
	u64 neural_trans, neural_ready;
	u64 neural_desired = shaders_ready & kbdev->gpu_props.neural_present;

	if (!kbase_csf_dev_has_nx(kbdev))
		return true;

	WARN_ON_ONCE(!shaders_ready);
	neural_trans = kbase_pm_get_trans_cores(kbdev, KBASE_PM_CORE_NEURAL);
	neural_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_NEURAL);

	if (neural_trans)
		return false;

	if (neural_ready != neural_desired) {
		kbase_pm_invoke(kbdev, KBASE_PM_CORE_NEURAL, ~neural_ready & neural_desired,
				ACTION_PWRON);
		return false;
	}

	return true;
}

/**
 * hctl_neural_power_down_done - Trigger the power down of neural accelerators
 *
 * @kbdev:         Pointer to the device
 * @shaders_ready: Bitmask of shader cores (shading engines) that are ready.
 *
 * This function is called to initiate the power down of neural accelerators when Host
 * controls the power for shader cores. Power down is done for the neural accelerator
 * on all the shader cores that do not have the shading engine in ready state.
 *
 * Return: true if power down is complete for required neural accelerators or there are
 *         no neural accelerators present, otherwise false.
 */
static bool hctl_neural_power_down_done(struct kbase_device *kbdev, u64 shaders_ready)
{
	u64 neural_trans, neural_ready;
	u64 neural_desired = shaders_ready & kbdev->gpu_props.neural_present;

	if (!kbase_csf_dev_has_nx(kbdev))
		return true;

	neural_trans = kbase_pm_get_trans_cores(kbdev, KBASE_PM_CORE_NEURAL);
	neural_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_NEURAL);

	if (neural_trans)
		return false;

	if (neural_ready != neural_desired) {
		kbase_pm_invoke(kbdev, KBASE_PM_CORE_NEURAL, neural_ready & ~neural_desired,
				ACTION_PWROFF);
		return false;
	}

	return true;
}

/**
 * get_base_dependency - Get the dependency of a shader base
 *
 * @id: id for a shader base
 *
 * Return: id of the base which the input base depends on
 */
static u64 get_base_dependency(u64 id)
{
	if (id <= 3 || (id >= 16 && id <= 19))
		return id;

	if ((id >= 32 && id <= 35) || (id >= 48 && id <= 51))
		return id - 20;

	return id - 4;
}

#if MALI_UNIT_TEST && !IS_ENABLED(CONFIG_MALI_NO_MALI)
bool hctl_base_power_down_done(struct kbase_device *kbdev, u64 base_ready, u64 base_trans,
			       u64 shaders_ready, u64 neural_ready)
#else
static bool hctl_base_power_down_done(struct kbase_device *kbdev, u64 base_ready, u64 base_trans,
				      u64 shaders_ready, u64 neural_ready)
#endif /* MALI_UNIT_TEST && !IS_ENABLED(CONFIG_MALI_NO_MALI) */
{
	u64 base_expected, base_id;

	if (!kbdev->pm.backend.has_host_pwr_iface)
		return true;

	if (base_trans)
		return false;

	base_expected = kbdev->gpu_props.base_present & (shaders_ready | neural_ready);

	/* Any bases required by another base, is expected
	 * to be ready (even if it's SE and NX are off).
	 * Traverses DOWN from highest base, to resolve the
	 * dependency chain in order.
	 */
	base_id = MAX_CORE_NUM - 1;
	do {
		if (base_expected & (1ULL << base_id))
			base_expected |= 1ULL << get_base_dependency(base_id);
	} while (base_id-- > 0);

	if (base_ready != base_expected)
		WARN(1,
		     "HW is in unexpected state after base power transit: base_ready = %llx, base_expected = %llx, base_trans = %llx, shaders_ready = %llx, neural_ready = %llx",
		     base_ready, base_expected, base_trans, shaders_ready, neural_ready);

	return true;
}
#if MALI_UNIT_TEST && !IS_ENABLED(CONFIG_MALI_NO_MALI)
KBASE_EXPORT_TEST_API(hctl_base_power_down_done);
#endif /* MALI_UNIT_TEST && !IS_ENABLED(CONFIG_MALI_NO_MALI) */

/**
 * hctl_shader_cores_active - Check the shader cores are active
 *
 * @kbdev:         Pointer to the device.
 * @shaders_ready: Bitmask of shader cores that are ready.
 *
 * This function is called to check if the required shader cores are active.
 *
 * Return: true if required shader cores are active, otherwise false.
 */
static bool hctl_shader_cores_active(struct kbase_device *kbdev, u64 shaders_ready)
{
	const u64 shaders_active = kbase_pm_get_active_cores(kbdev, KBASE_PM_CORE_SHADER);
	const struct kbase_pm_core_masks all_core_masks = kbase_pm_ca_get_core_masks(kbdev);
	const u64 shaders_to_disable = shaders_ready & ~all_core_masks.pm_core_mask_alloc_en;
	bool cores_are_active = !!(shaders_to_disable & shaders_active);

	/* Shading engine is inactive in all the required shader cores, but also need
	 * to check for the neural accelerator to be inactive in all those shader cores.
	 */
	cores_are_active = cores_are_active || hctl_neural_accelerators_active(kbdev);

	return cores_are_active;
}

/**
 * hctl_shader_cores_power_up_done - Check the shader cores are powered up.
 *
 * @kbdev:         Pointer to the device
 * @shaders_ready: Bitmask of shader cores that are ready.
 * @shaders_trans: Bitmask of shader cores that are transitioning.
 * @shaders_avail: Bitmask of shader cores that are allowed to be used.
 *
 * This function is called to check if the required number of shader cores have been
 * powered up.
 *
 * Return: true if power up is complete for required shader cores, otherwise false.
 */
static bool hctl_shader_cores_power_up_done(struct kbase_device *kbdev, u64 shaders_ready,
					    u64 shaders_trans, u64 shaders_avail)
{
	if (shaders_trans)
		return false;

	if (shaders_ready != shaders_avail) {
		kbase_pm_invoke(kbdev, KBASE_PM_CORE_SHADER, ~shaders_ready & shaders_avail,
				ACTION_PWRON);
		return false;
	}

	/* Shading engine is powered up in all the required shader cores, but also need
	 * to trigger the power up of neural accelerator present in all those shader cores.
	 */
	if (!hctl_neural_power_up_done(kbdev, shaders_ready))
		return false;

	return true;
}

/**
 * hctl_cores_power_up_done - Check the cores are powered up.
 *
 * @kbdev:       Pointer to the device
 * @cores_ready: Bitmask of cores that are ready.
 * @cores_trans: Bitmask of cores that are transitioning.
 * @cores_avail: Bitmask of cores that are allowed to be used.
 *
 * This function is called to check if the required number of cores have been
 * powered up.
 *
 * Return: true if power up is complete for required cores, otherwise false.
 */
static bool hctl_cores_power_up_done(struct kbase_device *kbdev, u64 cores_ready, u64 cores_trans,
				     u64 cores_avail)
{
	return (!cores_trans && (cores_ready == cores_avail));
}

/*
 * hctl_shader_cores_power_down_done - Check the shader cores are powered down
 *
 * @kbdev:         Pointer to the device
 * @shaders_ready: Bitmask of shader cores that are ready.
 * @shaders_trans: Bitmask of shader cores that are transitioning.
 * @shaders_avail: Bitmask of shader cores that are allowed to be used.
 *
 * This function is called to check if the required number of shader cores have been
 * powered down.
 *
 * Return: true if power down is complete for required shader cores, otherwise false.
 */
static bool hctl_shader_cores_power_down_done(struct kbase_device *kbdev, u64 shaders_ready,
					      u64 shaders_trans, u64 shaders_avail)
{
	u64 base_ready, base_trans, neural_ready;

	if (shaders_trans)
		return false;

	if (shaders_ready != shaders_avail) {
		kbase_pm_invoke(kbdev, KBASE_PM_CORE_SHADER, shaders_ready & ~shaders_avail,
				ACTION_PWROFF);
		return false;
	}

	/* Shading engine is powered down in all the required shader cores, but also need
	 * to trigger the power down of neural accelerator present in all those shader cores.
	 */
	if (!hctl_neural_power_down_done(kbdev, shaders_ready))
		return false;

	/* Also need to wait for the (automatic) power down of shader core base domain. */
	if (!corestack_driver_control &&
	    kbdev->gpu_props.gpu_id.arch_id >= GPU_ID_ARCH_MAKE(14, 8, 0)) {
		base_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_BASE);
		base_trans = kbase_pm_get_trans_cores(kbdev, KBASE_PM_CORE_BASE);

		neural_ready = 0;
		if (kbase_csf_dev_has_nx(kbdev))
			neural_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_NEURAL);

		if (!hctl_base_power_down_done(kbdev, base_ready, base_trans, shaders_ready,
					       neural_ready))
			return false;
	}

	return true;
}

/*
 * hctl_cores_power_down_done - Check the cores are powered down
 *
 * @kbdev:       Pointer to the device
 * @cores_ready: Bitmask of cores that are ready.
 * @cores_trans: Bitmask of cores that are transitioning.
 * @cores_avail: Bitmask of cores that are allowed to be used.
 *
 * This function is called to check if the required number of cores have been
 * powered down.
 *
 * Return: true if power down is complete for required cores, otherwise false.
 */
static bool hctl_cores_power_down_done(struct kbase_device *kbdev, u64 cores_ready, u64 cores_trans,
				       u64 cores_avail)
{
	return (!cores_trans && (cores_ready == cores_avail));
}

static void disable_gpu_idle_timer_no_db(struct kbase_device *kbdev)
{
	unsigned long flags;

	if (!atomic_read(&kbdev->csf.scheduler.gpu_idle_timer_enabled))
		return;

	kbase_csf_fw_io_open_force(&kbdev->csf.fw_io, &flags);
	kbase_csf_fw_io_global_write_mask(&kbdev->csf.fw_io, GLB_REQ, GLB_REQ_REQ_IDLE_DISABLE,
					  GLB_REQ_IDLE_DISABLE_MASK);
	kbase_csf_fw_io_close(&kbdev->csf.fw_io, flags);
	atomic_set(&kbdev->csf.scheduler.gpu_idle_timer_enabled, false);
}

static int kbase_pm_mcu_update_state(struct kbase_device *kbdev)
{
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;
	enum kbase_mcu_state prev_state;
	u64 stacks_avail = 0;
	u64 bases_avail = 0;

	lockdep_assert_held(&kbdev->hwaccess_lock);
	if (corestack_driver_control) {
		/* Always power on all the corestacks. Disabling certain
		 * corestacks when their respective shaders are not in the
		 * available bitmap is not currently supported.
		 */
		stacks_avail = kbase_pm_get_present_cores(kbdev, KBASE_PM_CORE_STACK);
		bases_avail = kbase_pm_get_present_cores(kbdev, KBASE_PM_CORE_BASE);
	}

	/*
	 * Initial load of firmware should have been done to
	 * exercise the MCU state machine.
	 */
	if (unlikely(!kbdev->csf.firmware_inited)) {
		WARN_ON(backend->mcu_state != KBASE_MCU_OFF);
		return 0;
	}

	do {
		u64 shaders_trans = kbase_pm_get_trans_cores(kbdev, KBASE_PM_CORE_SHADER);
		u64 shaders_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_SHADER);
		u64 stacks_trans = 0;
		u64 stacks_ready = 0;
		u64 bases_trans = 0;
		u64 bases_ready = 0;
		struct kbase_pm_core_masks all_core_masks = kbase_pm_ca_get_core_masks(kbdev);
		u64 desired_mask_alloc_en = all_core_masks.pm_core_mask_alloc_en;

		if (corestack_driver_control) {
			stacks_trans = kbase_pm_get_trans_cores(kbdev, KBASE_PM_CORE_STACK);
			stacks_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_STACK);

			bases_trans = kbase_pm_get_trans_cores(kbdev, KBASE_PM_CORE_BASE);
			bases_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_BASE);
		}
		/* This check mirrors the check inside kbase_pm_l2_update_state(). */

		if (unlikely(!kbase_io_has_gpu(kbdev))) {
			if (kbdev->csf.firmware_hctl_core_pwr) {
				backend->hwcnt_desired = false;
				if (!backend->hwcnt_disabled) {
					backend->mcu_state = KBASE_MCU_ON_HWCNT_DISABLE;
					KBASE_KTRACE_ADD(kbdev, PM_MCU_ON_HWCNT_DISABLE, NULL,
							 backend->mcu_state);
					kbase_pm_trigger_hwcnt_disable(kbdev);
				}
			}

			if (backend->mcu_state != KBASE_MCU_OFF &&
			    (backend->hwcnt_disabled || !kbdev->csf.firmware_hctl_core_pwr)) {
				backend->mcu_state = KBASE_MCU_OFF;
				KBASE_KTRACE_ADD(kbdev, PM_MCU_OFF, NULL, backend->mcu_state);
				dev_dbg(kbdev->dev, "GPU lost has occurred - MCU off");
			}
			break;
		}

		/* mask off ready from trans in case transitions finished
		 * between the register reads
		 */
		shaders_trans &= ~shaders_ready;
		if (corestack_driver_control) {
			stacks_trans &= ~stacks_ready;
			bases_trans &= ~bases_ready;
		}

		prev_state = backend->mcu_state;

		switch (backend->mcu_state) {
		case KBASE_MCU_OFF:
			if (kbase_pm_is_mcu_desired(kbdev) &&
			    !backend->policy_change_clamp_state_to_off &&
			    backend->l2_state == KBASE_L2_ON) {
				/* Ensure that FW would not go to sleep immediately after
				 * resumption.
				 */
				disable_gpu_idle_timer_no_db(kbdev);

				kbase_csf_firmware_trigger_reload(kbdev);
				backend->mcu_state = KBASE_MCU_PEND_ON_RELOAD;
			}
			break;

		case KBASE_MCU_PEND_ON_RELOAD:
			/* Host only needs to wait for the first reload,
			 * subsequent reloads could be skipped as the shared
			 * pages have already been set up.
			 */
			if (kbdev->csf.firmware_reloaded || kbdev->csf.firmware_booted_once) {
				kbase_csf_firmware_global_reinit(kbdev, desired_mask_alloc_en);
				if (!kbdev->csf.firmware_hctl_core_pwr)
					kbasep_pm_toggle_power_interrupt(kbdev, false);
				backend->mcu_state = KBASE_MCU_ON_GLB_REINIT_PEND;
			}
			break;

		case KBASE_MCU_ON_GLB_REINIT_PEND:
			/* We must wait for the FW to finish loading here
			 * by means of receiving the first IRQ post-boot
			 * to ensure consistency with H/W counter backend.
			 */
			if (kbdev->csf.firmware_reloaded &&
			    kbase_csf_firmware_global_reinit_complete(kbdev)) {
				backend->shaders_avail = desired_mask_alloc_en;
				kbase_pm_ca_set_core_mask(kbdev, PM_CA_COREMASK_TYPE_REWRITE, 0x0);
				if (kbdev->csf.firmware_hctl_core_pwr) {
					if (corestack_driver_control) {
						kbase_pm_invoke(kbdev, KBASE_PM_CORE_STACK,
								stacks_avail, ACTION_PWRON);
						backend->mcu_state = KBASE_MCU_HCTL_STACK_PEND_ON;
					} else {
						kbase_pm_invoke(kbdev, KBASE_PM_CORE_SHADER,
								backend->shaders_avail,
								ACTION_PWRON);
						backend->mcu_state = KBASE_MCU_HCTL_SHADERS_PEND_ON;
					}
				} else
					backend->mcu_state = KBASE_MCU_ON_HWCNT_ENABLE;
#if IS_ENABLED(CONFIG_MALI_CORESIGHT)
				if (kbase_debug_coresight_csf_state_check(
					    kbdev, KBASE_DEBUG_CORESIGHT_CSF_DISABLED)) {
					kbase_debug_coresight_csf_state_request(
						kbdev, KBASE_DEBUG_CORESIGHT_CSF_ENABLED);
					backend->mcu_state = KBASE_MCU_CORESIGHT_ENABLE;
				} else if (kbase_debug_coresight_csf_state_check(
						   kbdev, KBASE_DEBUG_CORESIGHT_CSF_ENABLED)) {
					backend->mcu_state = KBASE_MCU_CORESIGHT_ENABLE;
				}
#endif /* IS_ENABLED(CONFIG_MALI_CORESIGHT) */
			}
			break;

		case KBASE_MCU_HCTL_STACK_PEND_ON:
			if (!hctl_cores_power_up_done(kbdev, stacks_ready, stacks_trans,
						      stacks_avail))
				break;

			/* Cores now stable, notify MCU the stable mask */
			kbase_csf_firmware_update_core_attr(kbdev, false, true, stacks_ready);

			kbase_pm_invoke(kbdev, KBASE_PM_CORE_BASE, bases_avail, ACTION_PWRON);
			backend->mcu_state = KBASE_MCU_HCTL_BASE_PEND_ON;
			break;

		case KBASE_MCU_HCTL_BASE_PEND_ON:
			if (!hctl_cores_power_up_done(kbdev, bases_ready, bases_trans, bases_avail))
				break;

			/* Cores now stable, notify MCU the stable mask */
			kbase_csf_firmware_update_core_attr(kbdev, false, true, bases_ready);

			kbase_pm_invoke(kbdev, KBASE_PM_CORE_SHADER, backend->shaders_avail,
					ACTION_PWRON);
			backend->mcu_state = KBASE_MCU_HCTL_SHADERS_PEND_ON;
			break;

		case KBASE_MCU_HCTL_SHADERS_PEND_ON:
			if (!hctl_shader_cores_power_up_done(kbdev, shaders_ready, shaders_trans,
							     backend->shaders_avail))
				break;

			/* Cores now stable, notify MCU the stable mask */
			kbase_csf_firmware_update_core_attr(kbdev, false, true, shaders_ready);

			backend->mcu_state = KBASE_MCU_HCTL_CORES_NOTIFY_PEND;
			break;

		case KBASE_MCU_HCTL_CORES_NOTIFY_PEND:
			/* Wait for the acknowledgement */
			if (kbase_csf_firmware_core_attr_updated(kbdev))
				backend->mcu_state = KBASE_MCU_ON_HWCNT_ENABLE;
			break;

		case KBASE_MCU_ON_HWCNT_ENABLE:
			/* This state is only needed for the case of the shader power control
			 * under Host.
			 * HWCNT is left enabled throughout MCU power cycles in the opposite case.
			 */
			if (kbdev->csf.firmware_hctl_core_pwr) {
				backend->hwcnt_desired = true;
				if (backend->hwcnt_disabled) {
					unsigned long flags;

					kbase_csf_scheduler_spin_lock(kbdev, &flags);
					kbase_hwcnt_context_enable(kbdev->hwcnt_gpu_ctx);
					kbase_csf_scheduler_spin_unlock(kbdev, flags);
					backend->hwcnt_disabled = false;
				}
			}

			backend->mcu_state = KBASE_MCU_ON;
			break;

		case KBASE_MCU_ON:
			if (!kbase_pm_is_mcu_desired(kbdev))
				backend->mcu_state = KBASE_MCU_ON_HWCNT_DISABLE;
			else if (kbdev->csf.firmware_hctl_core_pwr) {
				/* Host control scale up/down cores as needed */
				if (desired_mask_alloc_en != shaders_ready) {
					backend->hwcnt_desired = false;
					if (!backend->hwcnt_disabled)
						kbase_pm_trigger_hwcnt_disable(kbdev);

					/* WA to avoid a double call to
					 * kbase_hwcnt_backend_csf_on_after_mcu_on.
					 * If MCU reload hasn't been triggered yet,
					 * firmware_reloaded will be set to false. This will lead to
					 * a call to kbase_csf_firmware_reload_completed() on the
					 * following FW global IRQ. This call should be a no-op.
					 * However, HWC needs a MCU_OFF notification here to pair up
					 * with the first MCU_ON call made during initial FW boot.
					 *
					 * Note: On NO_MALI, there is no call to
					 * kbase_hwcnt_backend_csf_on_after_mcu_on during
					 * firmware init. First call is made on
					 * kbase_csf_firmware_reload_completed() during the first
					 * FW global IRQ. Hence, there is no need to pair up the
					 * MCU power state notifications to HWC.
					 */
					if (!IS_ENABLED(CONFIG_MALI_NO_MALI) &&
					    !kbdev->csf.firmware_reloaded)
						kbase_hwcnt_backend_csf_on_after_mcu_off(
							&kbdev->hwcnt_gpu_iface);

					backend->mcu_state = KBASE_MCU_HCTL_MCU_ON_RECHECK;
				}
			} else if (kbase_pm_handle_mcu_core_attr_update(kbdev))
				backend->mcu_state = KBASE_MCU_ON_CORE_ATTR_UPDATE_PEND;
#if IS_ENABLED(CONFIG_MALI_CORESIGHT)
			else if (kbdev->csf.coresight.disable_on_pmode_enter) {
				kbase_debug_coresight_csf_state_request(
					kbdev, KBASE_DEBUG_CORESIGHT_CSF_DISABLED);
				backend->mcu_state = KBASE_MCU_ON_PMODE_ENTER_CORESIGHT_DISABLE;
			} else if (kbdev->csf.coresight.enable_on_pmode_exit) {
				kbase_debug_coresight_csf_state_request(
					kbdev, KBASE_DEBUG_CORESIGHT_CSF_ENABLED);
				backend->mcu_state = KBASE_MCU_ON_PMODE_EXIT_CORESIGHT_ENABLE;
			}
#endif
			break;

		case KBASE_MCU_HCTL_MCU_ON_RECHECK:
			WARN_ON(!kbdev->csf.firmware_hctl_core_pwr);
			if (!backend->hwcnt_disabled) {
				/* Wait for being disabled */
				;
			} else if (!kbase_pm_is_mcu_desired(kbdev)) {
				/* Converging to MCU powering down flow */
				backend->mcu_state = KBASE_MCU_ON_HWCNT_DISABLE;
			} else if (desired_mask_alloc_en & ~shaders_ready) {
				/* set cores ready but not available to
				 * meet SHADERS_PEND_ON check pass
				 */
				backend->shaders_avail = (desired_mask_alloc_en | shaders_ready);
				if (corestack_driver_control) {
					kbase_pm_invoke(kbdev, KBASE_PM_CORE_STACK, stacks_avail,
							ACTION_PWRON);
					backend->mcu_state = KBASE_MCU_HCTL_STACK_PEND_ON;
				} else {
					kbase_pm_invoke(kbdev, KBASE_PM_CORE_SHADER,
							backend->shaders_avail & ~shaders_ready,
							ACTION_PWRON);
					backend->mcu_state = KBASE_MCU_HCTL_SHADERS_PEND_ON;
				}

			} else if (~desired_mask_alloc_en & shaders_ready) {
				kbase_csf_firmware_update_core_attr(kbdev, false, true,
								    desired_mask_alloc_en);
				backend->mcu_state = KBASE_MCU_HCTL_CORES_DOWN_SCALE_NOTIFY_PEND;
			} else {
				backend->mcu_state = KBASE_MCU_HCTL_SHADERS_PEND_ON;
			}
			break;

		case KBASE_MCU_HCTL_CORES_DOWN_SCALE_NOTIFY_PEND:
			if (kbase_csf_firmware_core_attr_updated(kbdev)) {
				/* wait in queue until cores idle */
				queue_work(backend->core_idle_wq, &backend->core_idle_work);
				backend->mcu_state = KBASE_MCU_HCTL_CORE_INACTIVE_PEND;
			}
			break;

		case KBASE_MCU_HCTL_CORE_INACTIVE_PEND: {
			if (hctl_shader_cores_active(kbdev, shaders_ready))
				break;

			kbase_pm_invoke(kbdev, KBASE_PM_CORE_SHADER,
					shaders_ready & ~desired_mask_alloc_en, ACTION_PWROFF);
			backend->shaders_avail = desired_mask_alloc_en;
			backend->mcu_state = KBASE_MCU_HCTL_SHADERS_CORE_OFF_PEND;
		} break;

		case KBASE_MCU_HCTL_SHADERS_CORE_OFF_PEND:
			if (!hctl_shader_cores_power_down_done(kbdev, shaders_ready, shaders_trans,
							       backend->shaders_avail))
				break;

			/* Cores now stable */
			backend->mcu_state = KBASE_MCU_ON_HWCNT_ENABLE;
			break;

		case KBASE_MCU_ON_CORE_ATTR_UPDATE_PEND:
			if (kbase_csf_firmware_core_attr_updated(kbdev)) {
				backend->shaders_avail = desired_mask_alloc_en;
				backend->mcu_state = KBASE_MCU_ON;
			}
			break;

		case KBASE_MCU_ON_HWCNT_DISABLE:
			if (kbase_pm_is_mcu_desired(kbdev)) {
				backend->mcu_state = KBASE_MCU_ON_HWCNT_ENABLE;
				break;
			}
			if (kbdev->csf.firmware_hctl_core_pwr) {
				backend->hwcnt_desired = false;
				if (!backend->hwcnt_disabled)
					kbase_pm_trigger_hwcnt_disable(kbdev);
			}

			if (backend->hwcnt_disabled || !kbdev->csf.firmware_hctl_core_pwr) {
				if (IS_ENABLED(CONFIG_PM) && backend->gpu_sleep_mode_active)
					backend->mcu_state = KBASE_MCU_ON_SLEEP_INITIATE;
				else {
					backend->mcu_state = KBASE_MCU_ON_HALT;
#if IS_ENABLED(CONFIG_MALI_CORESIGHT)
					kbase_debug_coresight_csf_state_request(
						kbdev, KBASE_DEBUG_CORESIGHT_CSF_DISABLED);
					backend->mcu_state = KBASE_MCU_CORESIGHT_DISABLE;
#endif /* IS_ENABLED(CONFIG_MALI_CORESIGHT) */
				}
			}
			break;

#if IS_ENABLED(CONFIG_MALI_CORESIGHT)
		case KBASE_MCU_ON_PMODE_ENTER_CORESIGHT_DISABLE:
			if (kbase_debug_coresight_csf_state_check(
				    kbdev, KBASE_DEBUG_CORESIGHT_CSF_DISABLED)) {
				backend->mcu_state = KBASE_MCU_ON;
				kbdev->csf.coresight.disable_on_pmode_enter = false;
			}
			break;
		case KBASE_MCU_ON_PMODE_EXIT_CORESIGHT_ENABLE:
			if (kbase_debug_coresight_csf_state_check(
				    kbdev, KBASE_DEBUG_CORESIGHT_CSF_ENABLED)) {
				backend->mcu_state = KBASE_MCU_ON;
				kbdev->csf.coresight.enable_on_pmode_exit = false;
			}
			break;
		case KBASE_MCU_CORESIGHT_DISABLE:
			if (kbase_debug_coresight_csf_state_check(
				    kbdev, KBASE_DEBUG_CORESIGHT_CSF_DISABLED))
				backend->mcu_state = KBASE_MCU_ON_HALT;
			break;

		case KBASE_MCU_CORESIGHT_ENABLE:
			if (kbase_debug_coresight_csf_state_check(
				    kbdev, KBASE_DEBUG_CORESIGHT_CSF_ENABLED))
				backend->mcu_state = KBASE_MCU_ON_HWCNT_ENABLE;
			break;
#endif /* IS_ENABLED(CONFIG_MALI_CORESIGHT) */

		case KBASE_MCU_ON_HALT:
			if (!kbase_pm_is_mcu_desired(kbdev)) {
				/* Ensure that the MCU would be active before
				 * sending the request, in case it has not
				 * finished booting/waking up.
				 */
				wait_mcu_active(kbdev);
				kbase_csf_firmware_trigger_mcu_halt(kbdev);
				backend->mcu_state = KBASE_MCU_ON_PEND_HALT;
#if IS_ENABLED(CONFIG_MALI_CORESIGHT)
			} else {
				kbase_debug_coresight_csf_state_request(
					kbdev, KBASE_DEBUG_CORESIGHT_CSF_ENABLED);
				backend->mcu_state = KBASE_MCU_CORESIGHT_ENABLE;
			}
#else
			} else
				backend->mcu_state = KBASE_MCU_ON_HWCNT_ENABLE;
#endif /* IS_ENABLED(CONFIG_MALI_CORESIGHT) */
			break;

		case KBASE_MCU_ON_PEND_HALT:
			if (kbase_csf_firmware_mcu_halt_req_complete(kbdev)) {
				KBASE_KTRACE_ADD(kbdev, CSF_FIRMWARE_MCU_HALTED, NULL,
						 kbase_csf_ktrace_gpu_cycle_cnt(kbdev));

				kbase_hwcnt_backend_csf_on_after_mcu_off(&kbdev->hwcnt_gpu_iface);

				if (kbdev->csf.firmware_hctl_core_pwr)
					backend->mcu_state = KBASE_MCU_HCTL_SHADERS_READY_OFF;
				else
					backend->mcu_state = KBASE_MCU_POWER_DOWN;
			}
			break;

		case KBASE_MCU_HCTL_SHADERS_READY_OFF:
			kbase_pm_invoke(kbdev, KBASE_PM_CORE_SHADER, shaders_ready, ACTION_PWROFF);
			backend->mcu_state = KBASE_MCU_HCTL_SHADERS_PEND_OFF;
			break;

		case KBASE_MCU_HCTL_SHADERS_PEND_OFF:
			if (!hctl_shader_cores_power_down_done(kbdev, shaders_ready, shaders_trans,
							       0))
				break;

			if (corestack_driver_control) {
				kbase_pm_invoke(kbdev, KBASE_PM_CORE_BASE, bases_ready,
						ACTION_PWROFF);
				backend->mcu_state = KBASE_MCU_HCTL_BASE_PEND_OFF;
			} else
				backend->mcu_state = KBASE_MCU_POWER_DOWN;
			break;

		case KBASE_MCU_HCTL_BASE_PEND_OFF:
			if (!hctl_cores_power_down_done(kbdev, bases_ready, bases_trans, 0))
				break;

			kbase_pm_invoke(kbdev, KBASE_PM_CORE_STACK, stacks_ready, ACTION_PWROFF);
			backend->mcu_state = KBASE_MCU_HCTL_STACK_PEND_OFF;
			break;

		case KBASE_MCU_HCTL_STACK_PEND_OFF:
			if (!hctl_cores_power_down_done(kbdev, stacks_ready, stacks_trans, 0))
				break;

			backend->mcu_state = KBASE_MCU_POWER_DOWN;
			break;

		case KBASE_MCU_POWER_DOWN:
			if (kbase_hw_has_issue(kbdev, KBASE_HW_ISSUE_TITANHW_2922)) {
				/* delay mcu disable to after l2 off */
				backend->l2_force_off_after_mcu_halt = true;
			} else {
				kbase_csf_firmware_disable_mcu(kbdev);

				/* wait synchronously for the MCU to get disabled,
				 * with the MCU_STATUS update IRQ disabled
				 */
				kbasep_pm_toggle_mcu_status_interrupt(kbdev, false);
				kbase_csf_firmware_disable_mcu_wait(kbdev);
				kbasep_pm_toggle_mcu_status_interrupt(kbdev, true);
			}
			backend->mcu_state = KBASE_MCU_OFF;
			break;

		case KBASE_MCU_ON_SLEEP_INITIATE:
			if (!kbase_pm_is_mcu_desired(kbdev))
				handle_sleep_initiate_state(kbdev);
			else
				backend->mcu_state = KBASE_MCU_ON_HWCNT_ENABLE;
			break;

		case KBASE_MCU_ON_PEND_SOI_SLEEP:
			if (kbase_pm_is_mcu_desired(kbdev)) {
				/* Assume the transition is complete and prepare to goto ON state */
				WARN_ON_ONCE(backend->l2_state != KBASE_L2_ON);
				kbase_hwcnt_backend_csf_on_after_mcu_off(&kbdev->hwcnt_gpu_iface);
				backend->mcu_state = KBASE_MCU_IN_SLEEP;
				break;
			}
			fallthrough;

		case KBASE_MCU_ON_PEND_SLEEP:
			if (kbase_csf_firmware_is_mcu_in_sleep(kbdev)) {
				KBASE_KTRACE_ADD(kbdev, CSF_FIRMWARE_MCU_SLEEP, NULL,
						 kbase_csf_ktrace_gpu_cycle_cnt(kbdev));
				kbase_hwcnt_backend_csf_on_after_mcu_off(&kbdev->hwcnt_gpu_iface);
				backend->mcu_state = KBASE_MCU_IN_SLEEP;
				kbase_pm_enable_db_mirror_interrupt(kbdev);
				kbase_csf_scheduler_reval_idleness_post_sleep(kbdev);
				/* Enable PM interrupt, after MCU has been put
				 * to sleep, for the power down of L2.
				 */
				if (!kbdev->csf.firmware_hctl_core_pwr)
					kbasep_pm_toggle_power_interrupt(kbdev, true);
				/* If PM refcount is not zero then the early wakeup
				 * on reaching the sleep state can be skipped as the waiting thread
				 * (like Scheduler kthread) would be interested in MCU being
				 * turned ON.
				 * In the more regular flow, the refcount is very likely to be zero
				 * and there would be no waiters. The wake_up() call won't have an
				 * effect if there are no waiters.
				 */
				if (likely(!atomic_read(&kbdev->pm.active_count)))
					wake_up(&backend->gpu_in_desired_state_wait);
			}
			break;

		case KBASE_MCU_IN_SLEEP:
			if (kbase_pm_is_mcu_desired(kbdev) && backend->l2_state == KBASE_L2_ON) {
				wait_mcu_as_inactive(kbdev);

				/* Ensure that FW would not go to sleep immediately after
				 * resumption.
				 */
				disable_gpu_idle_timer_no_db(kbdev);

				/* Set the state to ACTIVE before waking up MCU */
				if (kbdev->pm.backend.has_host_pwr_iface)
					kbase_csf_firmware_set_glb_state_active(kbdev);
				kbase_pm_enable_mcu_db_notification(kbdev);
				kbase_pm_disable_db_mirror_interrupt(kbdev);
				/* Disable PM interrupt after L2 has been
				 * powered up for the wakeup of MCU.
				 */
				if (!kbdev->csf.firmware_hctl_core_pwr)
					kbasep_pm_toggle_power_interrupt(kbdev, false);

				backend->mcu_state = KBASE_MCU_ON_HWCNT_ENABLE;
				kbase_csf_ring_doorbell(kbdev, CSF_KERNEL_DOORBELL_NR);
				kbase_hwcnt_backend_csf_on_after_mcu_on(&kbdev->hwcnt_gpu_iface);
			}
			break;

		case KBASE_MCU_RESET_WAIT:
			/* Reset complete  */
			if (!backend->in_reset) {
				kbase_hwcnt_backend_csf_on_after_mcu_off_reset(
					&kbdev->hwcnt_gpu_iface);
				backend->mcu_state = KBASE_MCU_OFF;
			}

#if IS_ENABLED(CONFIG_MALI_CORESIGHT)
			kbdev->csf.coresight.disable_on_pmode_enter = false;
			kbdev->csf.coresight.enable_on_pmode_exit = false;
#endif /* IS_ENABLED(CONFIG_MALI_CORESIGHT) */
			break;

		default:
			WARN(1, "Invalid state in mcu_state: %d", backend->mcu_state);
		}

		if (backend->mcu_state != prev_state) {
			dev_dbg(kbdev->dev, "MCU state transition: %s to %s\n",
				kbase_mcu_state_to_string(prev_state),
				kbase_mcu_state_to_string(backend->mcu_state));
			kbase_ktrace_log_mcu_state(kbdev, backend->mcu_state);
			KBASE_TLSTREAM_TL_KBASE_DEVICE_MCU_STATE(kbdev, kbdev->id,
								 backend->mcu_state);
		}

	} while (backend->mcu_state != prev_state);

	return 0;
}

static void core_idle_worker(struct work_struct *work)
{
	struct kbase_device *kbdev =
		container_of(work, struct kbase_device, pm.backend.core_idle_work);
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;
	unsigned long flags;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	while (kbase_io_is_gpu_powered(kbdev) &&
	       (backend->mcu_state == KBASE_MCU_HCTL_CORE_INACTIVE_PEND)) {
		const unsigned int core_inactive_wait_ms = 1;
		u64 shaders_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_SHADER);

		if (!hctl_shader_cores_active(kbdev, shaders_ready)) {
			kbase_pm_update_state(kbdev);
			break;
		}

		spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
		msleep(core_inactive_wait_ms);
		spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	}

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
}

static const char *kbase_l2_core_state_to_string(enum kbase_l2_core_state state)
{
	const char *const strings[] = {
#define KBASEP_L2_STATE(n) #n,
#include "mali_kbase_pm_l2_states.h"
#undef KBASEP_L2_STATE
	};
	if (WARN_ON((size_t)state >= ARRAY_SIZE(strings)))
		return "Bad level 2 cache state";
	else
		return strings[state];
}

static void kbase_ktrace_log_l2_core_state(struct kbase_device *kbdev,
					   enum kbase_l2_core_state state)
{
#if KBASE_KTRACE_ENABLE
	switch (state) {
#define KBASEP_L2_STATE(n)                                       \
	case KBASE_L2_##n:                                       \
		KBASE_KTRACE_ADD(kbdev, PM_L2_##n, NULL, state); \
		break;
#include "mali_kbase_pm_l2_states.h"
#undef KBASEP_L2_STATE
	}
#else
	CSTD_UNUSED(kbdev);
	CSTD_UNUSED(state);
#endif
}

static bool can_power_down_l2(struct kbase_device *kbdev)
{
	lockdep_assert_held(&kbdev->hwaccess_lock);

	/* Defer the power-down if MMU is in process of page migration or
	 * page/bus fault is being handled.
	 */
	return !kbdev->mmu_page_migrate_in_progress && !atomic_read(&kbdev->faults_pending);
}

static bool can_power_up_l2(struct kbase_device *kbdev)
{
	lockdep_assert_held(&kbdev->hwaccess_lock);

	/* Avoiding l2 transition if MMU is undergoing page migration */
	return !kbdev->mmu_page_migrate_in_progress;
}

static bool need_tiler_control(struct kbase_device *kbdev)
{
	if (kbase_pm_no_mcu_core_pwroff(kbdev))
		return true;
	else
		return false;
}

/**
 * hctl_l2_power_down - Initiate power down of L2 cache
 *
 * @kbdev: The kbase device structure for the device.
 *
 * This function initiates the power down of L2 cache when Host controls the power
 * for Tiler block. The function expects that power down of Tiler to already have
 * been initiated and it triggers the L2 power down only after the power down for
 * Tiler is complete.
 * The function shall be called only if L2 is in ready state.
 */
static void hctl_l2_power_down(struct kbase_device *kbdev)
{
	u64 tiler_trans, tiler_ready;

	if (!kbdev->pm.backend.has_host_pwr_iface)
		return;

	/* If using host power control, then tiler must already be powering down */
	tiler_ready = kbase_pm_get_ready_cores(kbdev, GET_TILER_PM_CORE_ID(kbdev));
	WARN_ON_ONCE(tiler_ready);
	tiler_trans = kbase_pm_get_trans_cores(kbdev, GET_TILER_PM_CORE_ID(kbdev));
	if (tiler_trans)
		return;

	kbase_pm_invoke(kbdev, KBASE_PM_CORE_L2, kbdev->gpu_props.curr_config.l2_present,
			ACTION_PWROFF);
}

/**
 * hctl_tiler_power_up_done - Check and/or initiate power up of Tiler
 *
 * @kbdev: The kbase device structure for the device.
 *
 * This function initiates the power up of Tiler, when Host controls the power
 * for Tiler block, but only if the caller hasn't already triggered the power up
 * of Tiler.
 * The function shall be called only if L2 is in ready state.
 *
 * Return: true if power up is complete for Tiler, otherwise false.
 */
static bool hctl_tiler_power_up_done(struct kbase_device *kbdev)
{
	u64 tiler_trans = kbase_pm_get_trans_cores(kbdev, GET_TILER_PM_CORE_ID(kbdev));
	const u64 tiler_ready = kbase_pm_get_ready_cores(kbdev, GET_TILER_PM_CORE_ID(kbdev));

	tiler_trans &= ~tiler_ready;
	if (tiler_trans)
		return false;

	if (!tiler_ready) {
		if (kbdev->pm.backend.has_host_pwr_iface) {
			kbase_pm_invoke(kbdev, GET_TILER_PM_CORE_ID(kbdev),
					kbdev->gpu_props.tiler_present, ACTION_PWRON);
		}
		return false;
	}

	KBASE_KTRACE_ADD(kbdev, PM_CORES_CHANGE_AVAILABLE_TILER, NULL, tiler_ready);
	return true;
}

static int delegate_pm_domain_control_to_fw(struct kbase_device *kbdev, u32 pm_domain)
{
	u64 val;
	int err;
	const u32 timeout_us =
		kbase_get_timeout_ms(kbdev, CSF_PWR_DELEGATE_TIMEOUT) * USEC_PER_MSEC;
	u64 pwr_cmd = PWR_COMMAND_COMMAND_SET(0, PWR_COMMAND_COMMAND_DELEGATE);

	const u32 allow_mask = 1 << (PWR_STATUS_ALLOW_L2_SHIFT + pm_domain);
	const u32 delegate_mask = 1 << (PWR_STATUS_DELEGATED_L2_SHIFT + pm_domain);

	pwr_cmd = PWR_COMMAND_DOMAIN_SET(pwr_cmd, pm_domain);
	kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_COMMAND), pwr_cmd);

	err = kbase_reg_poll64_timeout(kbdev, HOST_POWER_ENUM(PWR_STATUS), val,
				       !(val & allow_mask) && (val & delegate_mask), 0, timeout_us,
				       false);
	if (!err) {
		dev_dbg(kbdev->dev, "Delegated pm domain %u", pm_domain);
		return 0;
	}

	dev_err(kbdev->dev, "Delegate command for pm domain %u failed", pm_domain);

	if (kbase_prepare_to_reset_gpu(kbdev, RESET_FLAGS_HWC_UNRECOVERABLE_ERROR))
		kbase_reset_gpu(kbdev);
	return err;
}

static int retract_pm_domain_control_from_fw(struct kbase_device *kbdev, u32 pm_domain)
{
	u64 val;
	int err;
	const u32 timeout_us =
		kbase_get_timeout_ms(kbdev, CSF_PWR_DELEGATE_TIMEOUT) * USEC_PER_MSEC;
	u64 pwr_cmd = PWR_COMMAND_COMMAND_SET(0, PWR_COMMAND_COMMAND_RETRACT);

	pwr_cmd = PWR_COMMAND_DOMAIN_SET(pwr_cmd, pm_domain);
	kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_COMMAND), pwr_cmd);

	err = kbase_reg_poll64_timeout(kbdev, HOST_POWER_ENUM(PWR_STATUS), val,
				       !PWR_STATUS_RETRACT_PENDING_GET(val), 0, timeout_us, false);

	if (!err) {
		dev_dbg(kbdev->dev, "Retracted pm domain %u", pm_domain);
		return 0;
	}

	dev_err(kbdev->dev, "Retract command for pm domain %u failed, error no: %d", pm_domain,
		err);

	if (kbase_prepare_to_reset_gpu(kbdev, RESET_FLAGS_HWC_UNRECOVERABLE_ERROR))
		kbase_reset_gpu(kbdev);
	return err;
}

/**
 * delegate_pm_domains_control_to_fw - Delegate power control for Tiler, Shading engine and
 *                                     Neural engine to MCU firmware.
 *
 * @kbdev: The kbase device structure for the device.
 *
 * This function is called before the L2 cache is powered up, when power control for
 * Tiler, Shading engine and Neural engine is supposed to be controlled by the MCU firmware.
 * This function needs to be called after the GPU power cycle and GPU reset.
 *
 * GPU reset would be triggered to recover if the delegation of any of the 3 PM domains fails.
 * If a PM domain is found to be already delegated then the DELEGATE command won't be sent for
 * that domain.
 */
static void delegate_pm_domains_control_to_fw(struct kbase_device *kbdev)
{
	u64 pwr_status;
	bool nx_pwr_status_delegated;

	if (kbase_io_is_aw_removed(kbdev))
		return;

	pwr_status = kbase_reg_read64(kbdev, HOST_POWER_ENUM(PWR_STATUS));
	nx_pwr_status_delegated =
		kbase_csf_dev_has_nx(kbdev) ? PWR_STATUS_DELEGATED_NEURAL_GET(pwr_status) : false;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	WARN_ONCE(PWR_STATUS_DELEGATED_TILER_GET(pwr_status) ||
			  PWR_STATUS_DELEGATED_SHADER_GET(pwr_status) || nx_pwr_status_delegated,
		  "Trying to delegate control for already delegated PM domains, pwr_status %llx",
		  pwr_status);

	if (delegate_pm_domain_control_to_fw(kbdev, PWR_COMMAND_DOMAIN_TILER))
		return;

	if (delegate_pm_domain_control_to_fw(kbdev, PWR_COMMAND_DOMAIN_SHADER))
		return;

	if (kbase_csf_dev_has_nx(kbdev))
		delegate_pm_domain_control_to_fw(kbdev, PWR_COMMAND_DOMAIN_NEURAL);
}

/**
 * retract_pm_domains_control_from_fw - Retract power control for Tiler, shading engine and
 *                                      neural accelerator from MCU firmware.
 *
 * @kbdev: The kbase device structure for the device.
 *
 * This function is called before the L2 cache is powered up, when power control for
 * Tiler, shading engine and neural accelerator is supposed to be controlled by the host.
 * This function must be called only if the power control was previously delegated to
 * the firmware.
 *
 * GPU reset would be triggered to recover if the retract fails for any of the 3 PM domains.
 * If a PM domain is already not delegated then the RETRACT command won't be sent for that domain.
 */
static void retract_pm_domains_control_from_fw(struct kbase_device *kbdev)
{
	u64 pwr_status;
	bool nx_pwr_status_not_delegated;

	if (kbase_io_is_aw_removed(kbdev))
		return;

	pwr_status = kbase_reg_read64(kbdev, HOST_POWER_ENUM(PWR_STATUS));
	nx_pwr_status_not_delegated = kbase_csf_dev_has_nx(kbdev) ?
						    (!PWR_STATUS_DELEGATED_NEURAL_GET(pwr_status)) :
						    false;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	WARN_ONCE(
		!PWR_STATUS_DELEGATED_TILER_GET(pwr_status) ||
			!PWR_STATUS_DELEGATED_SHADER_GET(pwr_status) || nx_pwr_status_not_delegated,
		"Trying to retract control for PM domains that were not delegated, pwr_status %llx",
		pwr_status);

	if (retract_pm_domain_control_from_fw(kbdev, PWR_COMMAND_DOMAIN_TILER))
		return;

	if (retract_pm_domain_control_from_fw(kbdev, PWR_COMMAND_DOMAIN_SHADER))
		return;

	if (kbase_csf_dev_has_nx(kbdev))
		retract_pm_domain_control_from_fw(kbdev, PWR_COMMAND_DOMAIN_NEURAL);
}

int kbase_pm_get_domain_status(struct kbase_device *kbdev, u32 pm_domain, u32 endpoint,
			       u32 *domain_status)
{
	u64 val;
	int err;
	u64 pwr_cmd = 0;
	const u32 timeout_us = kbase_get_timeout_ms(kbdev, CSF_PWR_INSPECT_TIMEOUT) * USEC_PER_MSEC;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	/* Send INSPECT command for the power domain */
	kbase_reg_write64(kbdev, HOST_POWER_ENUM(PWR_CMDARG), 1UL << endpoint);
	pwr_cmd = PWR_COMMAND_COMMAND_SET(pwr_cmd, PWR_COMMAND_COMMAND_INSPECT);
	pwr_cmd = PWR_COMMAND_DOMAIN_SET(pwr_cmd, pm_domain);
	kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_COMMAND), pwr_cmd);

	err = kbase_reg_poll64_timeout(kbdev, HOST_POWER_ENUM(PWR_STATUS), val,
				       !PWR_STATUS_INSPECT_PENDING_GET(val), 0, timeout_us, false);

	if (!err) {
		u32 reg_status = (u32)kbase_reg_read64(kbdev, HOST_POWER_ENUM(PWR_CMDARG));

		dev_dbg(kbdev->dev, "Inpect pm domain status = %05x", reg_status);
		*domain_status = reg_status;
		return 0;
	}

	dev_err(kbdev->dev, "Inspect command for pm domain %u failed", pm_domain);
	return err;
}
KBASE_EXPORT_TEST_API(kbase_pm_get_domain_status);

static int kbase_pm_l2_update_state(struct kbase_device *kbdev)
{
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;
	u64 l2_present = kbdev->gpu_props.curr_config.l2_present;
	u64 tiler_present = kbdev->gpu_props.tiler_present;
	const bool has_host_pwr_iface = backend->has_host_pwr_iface;
	bool l2_power_up_done;
	enum kbase_l2_core_state prev_state;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	do {
		/* Get current state */
		u64 l2_trans = kbase_pm_get_trans_cores(kbdev, KBASE_PM_CORE_L2);
		u64 l2_ready = kbase_pm_get_ready_cores(kbdev, KBASE_PM_CORE_L2);

		/*
		 * kbase_pm_get_ready_cores and kbase_pm_get_trans_cores
		 * are vulnerable to corruption if gpu is lost
		 */
		if (!kbase_io_has_gpu(kbdev)) {
			backend->shaders_state = KBASE_SHADERS_OFF_CORESTACK_OFF;
			if (kbdev->csf.firmware_hctl_core_pwr) {
				backend->hwcnt_desired = false;
				if (!backend->hwcnt_disabled) {
					/* Don't progress until hw counters are disabled
					 * This may involve waiting for a worker to complete.
					 * The HW counters backend disable code checks for the
					 * GPU removed case and will error out without touching
					 * the hardware. This step is needed to keep the HW
					 * counters in a consistent state after a GPU lost.
					 */
					backend->l2_state = KBASE_L2_ON_HWCNT_DISABLE;
					KBASE_KTRACE_ADD(kbdev, PM_L2_ON_HWCNT_DISABLE, NULL,
							 backend->l2_state);
					kbase_pm_trigger_hwcnt_disable(kbdev);
				}
			}

			if ((backend->hwcnt_disabled || !kbdev->csf.firmware_hctl_core_pwr) &&
			    (backend->l2_state != KBASE_L2_OFF)) {
				backend->l2_state = KBASE_L2_OFF;
				KBASE_KTRACE_ADD(kbdev, PM_L2_OFF, NULL, backend->l2_state);
				dev_dbg(kbdev->dev, "GPU lost has occurred - L2 off\n");
			}
			break;
		}

		/* mask off ready from trans in case transitions finished
		 * between the register reads
		 */
		l2_trans &= ~l2_ready;

		prev_state = backend->l2_state;

		switch (backend->l2_state) {
		case KBASE_L2_OFF:
			if (kbase_pm_is_l2_desired(kbdev) && can_power_up_l2(kbdev)) {
				if (IS_ENABLED(CONFIG_PM)) {
					/* Enable HW timer of IPA control before
					 * L2 cache is powered-up.
					 */
					if (!kbase_hw_has_feature(
						    kbdev, KBASE_HW_FEATURE_EXTERNAL_IPA_DEVFREQ))
						kbase_ipa_control_handle_gpu_sleep_exit(kbdev);
				}
				/*
				 * Set the desired config for L2 before
				 * powering it on.
				 */
				kbase_pm_l2_config_override(kbdev);
				kbase_pbha_write_settings(kbdev);

				/* If Host is controlling the power for shader
				 * cores, then it also needs to control the
				 * power for Tiler.
				 * Powering on the tiler will also power the
				 * L2 cache.
				 */
				if (need_tiler_control(kbdev)) {
					if (backend->pwr_cntl_delegated) {
						retract_pm_domains_control_from_fw(kbdev);
						backend->pwr_cntl_delegated = false;
					}
					if (has_host_pwr_iface) {
						/* When using the host power interface,
						 * L2 needs to be explicitly powered up
						 * before the tiler.
						 */
						kbase_pm_invoke(kbdev, KBASE_PM_CORE_L2, l2_present,
								ACTION_PWRON);
					} else
						kbase_pm_invoke(kbdev, GET_TILER_PM_CORE_ID(kbdev),
								tiler_present, ACTION_PWRON);
				} else {
					if (has_host_pwr_iface && !backend->pwr_cntl_delegated) {
						delegate_pm_domains_control_to_fw(kbdev);
						backend->pwr_cntl_delegated = true;
					}

					kbase_pm_invoke(kbdev, KBASE_PM_CORE_L2, l2_present,
							ACTION_PWRON);
				}
				backend->l2_state = KBASE_L2_PEND_ON;
			}
			break;

		case KBASE_L2_PEND_ON:
			l2_power_up_done = false;
			if (!l2_trans && l2_ready == l2_present) {
				if (need_tiler_control(kbdev)) {
					l2_power_up_done = hctl_tiler_power_up_done(kbdev);
				} else {
					KBASE_KTRACE_ADD(kbdev, PM_CORES_CHANGE_AVAILABLE_L2, NULL,
							 l2_ready);
					l2_power_up_done = true;
				}
			}
			if (l2_power_up_done) {
				/*
				 * Ensure snoops are enabled after L2 is powered
				 * up. Note that kbase keeps track of the snoop
				 * state, so safe to repeatedly call.
				 */
				kbase_pm_cache_snoop_enable(kbdev);

				/* With the L2 enabled, we can now enable
				 * hardware counters.
				 */
				if (kbdev->pm.backend.gpu_clock_slow_down_wa)
					backend->l2_state = KBASE_L2_RESTORE_CLOCKS;
				else
					backend->l2_state = KBASE_L2_ON_HWCNT_ENABLE;

				/* Now that the L2 is on, the shaders can start
				 * powering on if they're required. The obvious
				 * way to do this would be to call
				 * kbase_pm_shaders_update_state() here.
				 * However, that would make the two state
				 * machines mutually recursive, as the opposite
				 * would be needed for powering down. Instead,
				 * callers of this function should use the
				 * kbase_pm_update_state() wrapper, which will
				 * call the shader state machine immediately
				 * after the L2 (for power up), or
				 * automatically re-invoke the L2 state machine
				 * when the shaders power down.
				 */
			}
			break;

		case KBASE_L2_RESTORE_CLOCKS:
			/* We always assume only GPUs being affected by
			 * KBASE_HW_ISSUE_GPU2017_1336 fall into this state
			 */
			WARN_ON_ONCE(!kbdev->pm.backend.gpu_clock_slow_down_wa);

			/* If L2 not needed, we need to make sure cancellation
			 * of any previously issued work to restore GPU clock.
			 * For it, move to KBASE_L2_SLOW_DOWN_CLOCKS state.
			 */
			if (!kbase_pm_is_l2_desired(kbdev)) {
				backend->l2_state = KBASE_L2_SLOW_DOWN_CLOCKS;
				break;
			}

			backend->gpu_clock_slow_down_desired = false;
			if (backend->gpu_clock_slowed_down)
				kbase_pm_control_gpu_clock(kbdev);
			else
				backend->l2_state = KBASE_L2_ON_HWCNT_ENABLE;
			break;

		case KBASE_L2_ON_HWCNT_ENABLE:
			backend->l2_state = KBASE_L2_ON;
			break;

		case KBASE_L2_ON:
			if (!kbase_pm_is_l2_desired(kbdev)) {
				/* Do not power off L2 until the MCU has been stopped */
				if ((backend->mcu_state != KBASE_MCU_OFF) &&
				    (backend->mcu_state != KBASE_MCU_IN_SLEEP))
					break;

				/* We need to make sure hardware counters are
				 * disabled before powering down the L2, to
				 * prevent loss of data.
				 *
				 * We waited until after the cores were powered
				 * down to prevent ping-ponging between hwcnt
				 * enabled and disabled, which would have
				 * happened if userspace submitted more work
				 * while we were trying to power down.
				 */
				backend->l2_state = KBASE_L2_ON_HWCNT_DISABLE;
			}
			break;

		case KBASE_L2_ON_HWCNT_DISABLE:
			if (backend->hwcnt_disabled || !kbdev->csf.firmware_hctl_core_pwr) {
				if (kbdev->pm.backend.gpu_clock_slow_down_wa)
					backend->l2_state = KBASE_L2_SLOW_DOWN_CLOCKS;
				else
					backend->l2_state = KBASE_L2_POWER_DOWN;
			}
			break;

		case KBASE_L2_SLOW_DOWN_CLOCKS:
			/* We always assume only GPUs being affected by
			 * KBASE_HW_ISSUE_GPU2017_1336 fall into this state
			 */
			WARN_ON_ONCE(!kbdev->pm.backend.gpu_clock_slow_down_wa);

			/* L2 needs to be powered up. And we need to make sure
			 * cancellation of any previously issued work to slow
			 * down GPU clock. For it, we move to the state,
			 * KBASE_L2_RESTORE_CLOCKS.
			 */
			if (kbase_pm_is_l2_desired(kbdev)) {
				backend->l2_state = KBASE_L2_RESTORE_CLOCKS;
				break;
			}

			backend->gpu_clock_slow_down_desired = true;
			if (!backend->gpu_clock_slowed_down)
				kbase_pm_control_gpu_clock(kbdev);
			else
				backend->l2_state = KBASE_L2_POWER_DOWN;

			break;

		case KBASE_L2_POWER_DOWN:
			if (kbase_pm_is_l2_desired(kbdev))
				backend->l2_state = KBASE_L2_PEND_ON;
			else if (can_power_down_l2(kbdev)) {
				if (!backend->l2_always_on) {
					if (need_tiler_control(kbdev) && has_host_pwr_iface) {
						/* If using host power control,
						 * the tiler must be explicitly turned off
						 * before the L2
						 */
						kbase_pm_invoke(kbdev, GET_TILER_PM_CORE_ID(kbdev),
								tiler_present, ACTION_PWROFF);
					} else
						/* Powering off the L2 will also power off the tiler. */
						kbase_pm_invoke(kbdev, KBASE_PM_CORE_L2, l2_present,
								ACTION_PWROFF);
				} else
					/* If L2 cache is powered then we must flush it
					 * before we power off the GPU. Normally this
					 * would have been handled when the L2 was
					 * powered off.
					 */
					kbase_gpu_start_cache_clean_nolock(
						kbdev, GPU_COMMAND_CACHE_CLN_INV_L2);
				KBASE_KTRACE_ADD(kbdev, PM_CORES_CHANGE_AVAILABLE_L2, NULL, 0u);
				backend->l2_state = KBASE_L2_PEND_OFF;
			}
			break;

		case KBASE_L2_PEND_OFF:
			if (likely(!backend->l2_always_on)) {
				if (need_tiler_control(kbdev) && l2_ready)
					hctl_l2_power_down(kbdev);

				/* Try polling for L2 power down completion first */
				if ((l2_trans || l2_ready) && !wait_for_l2_power_off(kbdev)) {
					/* If polling fails, then enable power IRQ
					 * and fall back to wait for it before we can proceed.
					 */
					if (!kbdev->csf.firmware_hctl_core_pwr)
						kbasep_pm_toggle_power_interrupt(kbdev, true);
					break;
				}

				/* enable power interrupt
				 * in case L2 will be powered on right afterwards
				 */
				if (!kbdev->csf.firmware_hctl_core_pwr)
					kbasep_pm_toggle_power_interrupt(kbdev, true);
			} else if (kbdev->cache_clean_in_progress)
				break;

			if (IS_ENABLED(CONFIG_PM)) {
				/* Allow clock gating within the GPU and prevent it
				* from being seen as active during sleep.
				*/
				if (!kbase_hw_has_feature(kbdev,
							  KBASE_HW_FEATURE_EXTERNAL_IPA_DEVFREQ))
					kbase_ipa_control_handle_gpu_sleep_enter(kbdev);
			}

			/* Disabling MCU after L2 cache power down is to address
			 * KBASE_HW_ISSUE_TITANHW_2922 hardware issue.
			 */
			if (backend->l2_force_off_after_mcu_halt) {
				kbase_csf_stop_firmware_and_wait(kbdev);
				WARN_ON_ONCE(backend->mcu_state != KBASE_MCU_OFF);
				backend->l2_force_off_after_mcu_halt = false;
			}
			/* L2 is now powered off */
			backend->l2_state = KBASE_L2_OFF;

			break;

		case KBASE_L2_RESET_WAIT:
			/* Reset complete  */
			if (!backend->in_reset) {
				backend->l2_force_off_after_mcu_halt = false;
				backend->l2_state = KBASE_L2_OFF;
			}

			break;

		default:
			WARN(1, "Invalid state in l2_state: %d", backend->l2_state);
		}

		if (backend->l2_state != prev_state) {
			dev_dbg(kbdev->dev, "L2 state transition: %s to %s\n",
				kbase_l2_core_state_to_string(prev_state),
				kbase_l2_core_state_to_string(backend->l2_state));
			kbase_ktrace_log_l2_core_state(kbdev, backend->l2_state);
			KBASE_TLSTREAM_TL_KBASE_DEVICE_L2_CORE_STATE(kbdev, kbdev->id,
								     backend->l2_state);
		}

	} while (backend->l2_state != prev_state);

	if (kbdev->pm.backend.invoke_poweroff_wait_wq_when_l2_off &&
	    backend->l2_state == KBASE_L2_OFF) {
		kbdev->pm.backend.invoke_poweroff_wait_wq_when_l2_off = false;
		kbase_csf_scheduler_enqueue_power_off_work(kbdev);
	}

	return 0;
}

static void shader_poweroff_timer_stop_callback(struct work_struct *data)
{
	unsigned long flags;
	struct kbasep_pm_tick_timer_state *stt =
		container_of(data, struct kbasep_pm_tick_timer_state, work);
	struct kbase_device *kbdev =
		container_of(stt, struct kbase_device, pm.backend.shader_tick_timer);

	hrtimer_cancel(&stt->timer);

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);

	stt->cancel_queued = false;
	if (kbase_io_is_gpu_powered(kbdev))
		kbase_pm_update_state(kbdev);

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
}

/**
 * shader_poweroff_timer_queue_cancel - cancel the shader poweroff tick timer
 * @kbdev:      pointer to kbase device
 *
 * Synchronization between the shader state machine and the timer thread is
 * difficult. This is because situations may arise where the state machine
 * wants to start the timer, but the callback is already running, and has
 * already passed the point at which it checks whether it is required, and so
 * cancels itself, even though the state machine may have just tried to call
 * hrtimer_start.
 *
 * This cannot be stopped by holding hwaccess_lock in the timer thread,
 * because there are still infinitesimally small sections at the start and end
 * of the callback where the lock is not held.
 *
 * Instead, a new state is added to the shader state machine,
 * KBASE_SHADERS_OFF_CORESTACK_OFF_TIMER_PEND_OFF. This is used to guarantee
 * that when the shaders are switched off, the timer has definitely been
 * cancelled. As a result, when KBASE_SHADERS_ON_CORESTACK_ON is left and the
 * timer is started, it is guaranteed that either the timer is already running
 * (from an availability change or cancelled timer), or hrtimer_start will
 * succeed. It is critical to avoid ending up in
 * KBASE_SHADERS_WAIT_OFF_CORESTACK_ON without the timer running, or it could
 * hang there forever.
 */
static void shader_poweroff_timer_queue_cancel(struct kbase_device *kbdev)
{
	struct kbasep_pm_tick_timer_state *stt = &kbdev->pm.backend.shader_tick_timer;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	stt->needed = false;

	if (hrtimer_active(&stt->timer) && !stt->cancel_queued) {
		stt->cancel_queued = true;
		queue_work(stt->wq, &stt->work);
	}
}

static bool kbase_pm_mcu_is_in_desired_state(struct kbase_device *kbdev)
{
	bool in_desired_state;
	unsigned long flags;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	in_desired_state = kbase_pm_mcu_is_in_desired_state_locked(kbdev);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	return in_desired_state;
}

static bool kbase_pm_is_in_desired_state_nolock(struct kbase_device *kbdev)
{
	bool in_desired_state = true;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	in_desired_state = kbase_pm_l2_is_in_desired_state_locked(kbdev);
	in_desired_state &= kbase_pm_mcu_is_in_desired_state_locked(kbdev);

	return in_desired_state;
}

static bool kbase_pm_is_in_desired_state(struct kbase_device *kbdev)
{
	bool in_desired_state;
	unsigned long flags;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	in_desired_state = kbase_pm_is_in_desired_state_nolock(kbdev);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	return in_desired_state;
}

static bool kbase_pm_is_in_desired_state_with_l2_powered(struct kbase_device *kbdev)
{
	bool in_desired_state = false;
	unsigned long flags;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	if (kbase_pm_is_in_desired_state_nolock(kbdev) && kbdev->pm.backend.l2_state == KBASE_L2_ON)
		in_desired_state = true;
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	return in_desired_state;
}

void kbase_pm_update_state(struct kbase_device *kbdev)
{
	enum kbase_mcu_state prev_mcu_state = kbdev->pm.backend.mcu_state;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	if (!kbdev->pm.backend.gpu_ready)
		return; /* Do nothing if the GPU is not ready */

	if (kbase_pm_l2_update_state(kbdev))
		return;

	if (kbase_pm_mcu_update_state(kbdev))
		return;

	if (!kbase_pm_is_mcu_inactive(kbdev, prev_mcu_state) &&
	    kbase_pm_is_mcu_inactive(kbdev, kbdev->pm.backend.mcu_state)) {
		if (kbase_pm_l2_update_state(kbdev))
			return;
	}

	if (kbase_pm_is_in_desired_state_nolock(kbdev) ||
	    (kbase_pm_mcu_is_in_desired_state_locked(kbdev) &&
	     atomic_read(&kbdev->faults_pending))) {
		KBASE_KTRACE_ADD(kbdev, PM_DESIRED_REACHED, NULL, kbdev->pm.backend.shaders_avail);

		KBASE_KTRACE_ADD(kbdev, PM_WAKE_WAITERS, NULL, 0);
		wake_up(&kbdev->pm.backend.gpu_in_desired_state_wait);
	}
}
KBASE_EXPORT_TEST_API(kbase_pm_update_state);

static enum hrtimer_restart shader_tick_timer_callback(struct hrtimer *timer)
{
	struct kbasep_pm_tick_timer_state *stt =
		container_of(timer, struct kbasep_pm_tick_timer_state, timer);
	struct kbase_device *kbdev =
		container_of(stt, struct kbase_device, pm.backend.shader_tick_timer);
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;
	unsigned long flags;
	enum hrtimer_restart restart = HRTIMER_NORESTART;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);

	if (stt->remaining_ticks && backend->shaders_state == KBASE_SHADERS_WAIT_OFF_CORESTACK_ON) {
		const struct kbase_pm_core_masks all_core_masks = kbase_pm_ca_get_core_masks(kbdev);
		stt->remaining_ticks--;

		/* If the remaining ticks just changed from 1 to 0, invoke the
		 * PM state machine to power off the shader cores.
		 */
		if (!stt->remaining_ticks && !all_core_masks.pm_core_mask_alloc_en)
			kbase_pm_update_state(kbdev);
	}

	if (stt->needed) {
		hrtimer_forward_now(timer, stt->configured_interval);
		restart = HRTIMER_RESTART;
	}

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	return restart;
}

int kbase_pm_state_machine_init(struct kbase_device *kbdev)
{
	struct kbasep_pm_tick_timer_state *stt = &kbdev->pm.backend.shader_tick_timer;

	stt->wq = alloc_workqueue("kbase_pm_shader_poweroff", WQ_HIGHPRI | WQ_UNBOUND, 1);
	if (!stt->wq)
		return -ENOMEM;

	INIT_WORK(&stt->work, shader_poweroff_timer_stop_callback);

#if KERNEL_VERSION(6, 15, 0) <= LINUX_VERSION_CODE
	hrtimer_setup(&stt->timer, shader_tick_timer_callback, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
#else
	hrtimer_init(&stt->timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	stt->timer.function = shader_tick_timer_callback;
#endif
	stt->configured_interval = HR_TIMER_DELAY_NSEC(DEFAULT_PM_GPU_POWEROFF_TICK_NS);
	stt->default_ticks = DEFAULT_PM_POWEROFF_TICK_SHADER;
	stt->configured_ticks = stt->default_ticks;

	if (kbdev->pm.backend.has_host_pwr_iface) {
		const u64 neural_present = kbase_pm_get_present_cores(kbdev, KBASE_PM_CORE_NEURAL);
		const u64 shader_present = kbase_pm_get_present_cores(kbdev, KBASE_PM_CORE_SHADER);
		int err = -EINVAL;

		if (kbase_csf_dev_has_nx(kbdev)) {
			if (!neural_present)
				dev_err(kbdev->dev,
					"NEURAL_PRESENT 0 when device reports NX cores");
			else if ((neural_present & shader_present) != neural_present)
				dev_err(kbdev->dev,
					"Detected NX core without a corresponding shader core: NEURAL_PRESENT %llx SHADER_PRESENT %llx",
					neural_present, shader_present);
			else
				err = 0;
		} else {
			if (neural_present)
				dev_err(kbdev->dev, "Unexpectedly, NEURAL_PRESENT %llx is not zero",
					neural_present);
			else
				err = 0;
		}

		if (err) {
			destroy_workqueue(stt->wq);
			return -EINVAL;
		}

		VALIDATE_ALL_POWER_REG_ENUMS;
	}

	kbdev->pm.backend.core_idle_wq = alloc_workqueue("coreoff_wq", WQ_HIGHPRI | WQ_UNBOUND, 1);
	if (!kbdev->pm.backend.core_idle_wq) {
		destroy_workqueue(stt->wq);
		return -ENOMEM;
	}

	INIT_WORK(&kbdev->pm.backend.core_idle_work, core_idle_worker);

	return 0;
}

void kbase_pm_state_machine_term(struct kbase_device *kbdev)
{
	destroy_workqueue(kbdev->pm.backend.core_idle_wq);
	hrtimer_cancel(&kbdev->pm.backend.shader_tick_timer.timer);
	destroy_workqueue(kbdev->pm.backend.shader_tick_timer.wq);
}

void kbase_pm_reset_start_locked(struct kbase_device *kbdev)
{
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;

	lockdep_assert_held(&kbdev->hwaccess_lock);

	backend->in_reset = true;
	backend->l2_state = KBASE_L2_RESET_WAIT;
	KBASE_KTRACE_ADD(kbdev, PM_L2_RESET_WAIT, NULL, backend->l2_state);
	/* MCU state machine is exercised only after the initial load/boot
	 * of the firmware.
	 */
	if (likely(kbdev->csf.firmware_inited)) {
		backend->mcu_state = KBASE_MCU_RESET_WAIT;
		KBASE_KTRACE_ADD(kbdev, PM_MCU_RESET_WAIT, NULL, backend->mcu_state);
		if (IS_ENABLED(CONFIG_PM))
			backend->exit_gpu_sleep_mode = true;

		kbdev->csf.firmware_reload_needed = true;
	} else {
		WARN_ON(backend->mcu_state != KBASE_MCU_OFF);
	}
	kbdev->csf.firmware_booted_once = false;

	/* We're in a reset, so hwcnt will have been synchronously disabled by
	 * this function's caller as part of the reset process. We therefore
	 * know that any call to kbase_hwcnt_context_disable_atomic, if
	 * required to sync the hwcnt refcount with our internal state, is
	 * guaranteed to succeed.
	 */
	backend->hwcnt_desired = false;
	if (!backend->hwcnt_disabled) {
		WARN_ON(!kbase_hwcnt_context_disable_atomic(kbdev->hwcnt_gpu_ctx));
		backend->hwcnt_disabled = true;
	}

	shader_poweroff_timer_queue_cancel(kbdev);
}

void kbase_pm_reset_complete(struct kbase_device *kbdev)
{
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;
	unsigned long flags;

	if (!kbase_io_is_aw_removed(kbdev))
		WARN_ON(!kbase_reset_gpu_is_active(kbdev));
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);

	/* As GPU has just been reset, that results in implicit flush of L2
	 * cache, can safely mark the pending cache flush operation (if there
	 * was any) as complete and unblock the waiter.
	 * No work can be submitted whilst GPU reset is ongoing.
	 */
	kbase_gpu_cache_clean_wait_complete(kbdev);
	backend->in_reset = false;
	if (IS_ENABLED(CONFIG_PM)) {
		backend->gpu_wakeup_override = false;
		backend->db_mirror_interrupt_enabled = false;
		backend->gpu_sleep_mode_active = false;
		backend->exit_gpu_sleep_mode = false;
	}
	kbase_pm_update_state(kbdev);

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
}

static void kbase_pm_timed_out(struct kbase_device *kbdev, const char *timeout_msg)
{
	unsigned long flags;

	dev_err(kbdev->dev, "%s", timeout_msg);
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	dev_err(kbdev->dev, "\tMCU desired = %s\n",
		kbase_pm_is_mcu_desired(kbdev) ? "true" : "false");
	dev_err(kbdev->dev, "\tMCU sw state = %d\n", kbdev->pm.backend.mcu_state);
	dev_err(kbdev->dev, "\tL2 desired = %s\n",
		kbase_pm_is_l2_desired(kbdev) ? "true" : "false");
	dev_err(kbdev->dev, "\tL2 sw state = %d\n", kbdev->pm.backend.l2_state);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
	dev_err(kbdev->dev, "Current state :\n");

	if (kbase_io_is_aw_removed(kbdev)) {
		dev_err(kbdev->dev, "\tGPU lost");
		return;
	}

	dev_err(kbdev->dev, "\tStack =%016llx\n",
		kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(STACK_READY)));
	dev_err(kbdev->dev, "\tShader=%016llx\n",
		kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(SHADER_READY)));
	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(TILER_READY)))
		dev_err(kbdev->dev, "\tTiler =%016llx\n",
			kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(TILER_READY)));
	dev_err(kbdev->dev, "\tL2    =%016llx\n",
		kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(L2_READY)));
	dev_err(kbdev->dev, "\tMCU status = %d\n",
		kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(MCU_STATUS)));
	dev_err(kbdev->dev, "Cores transitioning :\n");
	dev_err(kbdev->dev, "\tStack =%016llx\n",
		kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(STACK_PWRTRANS)));
	dev_err(kbdev->dev, "\tShader=%016llx\n",
		kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(SHADER_PWRTRANS)));
	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(TILER_PWRTRANS)))
		dev_err(kbdev->dev, "\tTiler =%016llx\n",
			kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(TILER_PWRTRANS)));
	dev_err(kbdev->dev, "\tL2    =%016llx\n",
		kbase_reg_read64(kbdev, GPU_CONTROL_ENUM(L2_PWRTRANS)));

	if (kbase_prepare_to_reset_gpu(kbdev, RESET_FLAGS_HWC_UNRECOVERABLE_ERROR)) {
		dev_err(kbdev->dev, "Sending reset to GPU - all running jobs will be lost\n");
		kbase_reset_gpu(kbdev);
	}
}

int kbase_pm_wait_for_l2_powered(struct kbase_device *kbdev)
{
	unsigned long flags;
	unsigned long timeout;
	long remaining;
	int err = 0;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	kbase_pm_update_state(kbdev);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	timeout = (unsigned long)kbase_csf_timeout_in_jiffies(
		kbase_get_timeout_ms(kbdev, CSF_PM_TIMEOUT));

	/* Wait for cores */
#if KERNEL_VERSION(4, 13, 1) <= LINUX_VERSION_CODE
	remaining = kbase_csf_wait_event_killable_timeout(
		kbdev, kbdev->pm.backend.gpu_in_desired_state_wait,
		kbase_pm_is_in_desired_state_with_l2_powered(kbdev), (long)timeout);
#else
	remaining = kbase_csf_wait_event_timeout(
		kbdev, kbdev->pm.backend.gpu_in_desired_state_wait,
		kbase_pm_is_in_desired_state_with_l2_powered(kbdev), (long)timeout);
#endif

	if (!remaining) {
		kbase_pm_timed_out(kbdev, "Wait for desired PM state with L2 powered timed out");
		err = -ETIMEDOUT;
	} else if (remaining < 0) {
		dev_info(kbdev->dev, "Wait for desired PM state with L2 powered got interrupted");
		err = (int)remaining;
	}

	return err;
}

static int pm_wait_for_desired_mcu_state(struct kbase_device *kbdev, bool killable_wait)
{
	unsigned long flags;
	long remaining;
	long timeout = kbase_csf_timeout_in_jiffies(kbase_get_timeout_ms(kbdev, CSF_PM_TIMEOUT));
	int err = 0;

	/* Let the state machine latch the most recent desired state. */
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	kbase_pm_update_state(kbdev);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	/* Wait for cores */
#if KERNEL_VERSION(4, 13, 1) <= LINUX_VERSION_CODE
	if (killable_wait)
		remaining = kbase_csf_wait_event_killable_timeout(
			kbdev, kbdev->pm.backend.gpu_in_desired_state_wait,
			kbase_pm_mcu_is_in_desired_state(kbdev) || kbase_io_is_aw_removed(kbdev),
			timeout);
#else
	killable_wait = false;
#endif
	if (!killable_wait)
		remaining = kbase_csf_wait_event_timeout(
			kbdev, kbdev->pm.backend.gpu_in_desired_state_wait,
			kbase_pm_mcu_is_in_desired_state(kbdev) || kbase_io_is_aw_removed(kbdev),
			timeout);

	if (!remaining) {
		kbase_pm_timed_out(kbdev, "PM wait for MCU desired state timed out");
		err = -ETIMEDOUT;
	} else if (remaining < 0) {
		WARN_ON_ONCE(!killable_wait);
		dev_info(kbdev->dev, "Wait for power transition got interrupted");
		err = (int)remaining;
	} else if (kbase_io_is_aw_removed(kbdev) && !kbase_pm_is_in_desired_state(kbdev)) {
		dev_warn(kbdev->dev, "%s(): aborting, AW is no longer connected", __func__);
		err = -ETIMEDOUT;
	}

	return err;
}

static int pm_wait_for_desired_state(struct kbase_device *kbdev, bool killable_wait)
{
	unsigned long flags;
	long remaining;
	long timeout = kbase_csf_timeout_in_jiffies(kbase_get_timeout_ms(kbdev, CSF_PM_TIMEOUT));
	int err = 0;

	/* Let the state machine latch the most recent desired state. */
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	kbase_pm_update_state(kbdev);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	/* Wait for cores */
#if KERNEL_VERSION(4, 13, 1) <= LINUX_VERSION_CODE
	if (killable_wait)
		remaining = kbase_csf_wait_event_killable_timeout(
			kbdev, kbdev->pm.backend.gpu_in_desired_state_wait,
			kbase_pm_is_in_desired_state(kbdev) || kbase_io_is_aw_removed(kbdev),
			timeout);
#else
	killable_wait = false;
#endif
	if (!killable_wait)
		remaining = kbase_csf_wait_event_timeout(
			kbdev, kbdev->pm.backend.gpu_in_desired_state_wait,
			kbase_pm_is_in_desired_state(kbdev) || kbase_io_is_aw_removed(kbdev),
			timeout);

	if (!remaining) {
		kbase_pm_timed_out(kbdev, "Wait for power transition timed out");
		err = -ETIMEDOUT;
	} else if (remaining < 0) {
		WARN_ON_ONCE(!killable_wait);
		dev_info(kbdev->dev, "Wait for power transition got interrupted");
		err = (int)remaining;
	} else if (kbase_io_is_aw_removed(kbdev) && !kbase_pm_is_in_desired_state(kbdev)) {
		dev_warn(kbdev->dev, "%s(): aborting, AW is no longer connected", __func__);
		err = -ETIMEDOUT;
	}

	return err;
}

int kbase_pm_killable_wait_for_desired_state(struct kbase_device *kbdev)
{
	return pm_wait_for_desired_state(kbdev, true);
}

int kbase_pm_wait_for_desired_state(struct kbase_device *kbdev)
{
	return pm_wait_for_desired_state(kbdev, false);
}
KBASE_EXPORT_TEST_API(kbase_pm_wait_for_desired_state);

int kbase_pm_wait_for_desired_mcu_state(struct kbase_device *kbdev)
{
	return pm_wait_for_desired_mcu_state(kbdev, false);
}

/**
 * core_mask_update_done - Check if downscaling of shader cores is done
 *
 * @kbdev: The kbase device structure for the device.
 *
 * This function checks if the downscaling of cores is effectively complete.
 *
 * Return: true if the downscale is done.
 */
static bool core_mask_update_done(struct kbase_device *kbdev)
{
	bool update_done = false;
	unsigned long flags;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	/* If MCU is in stable ON state then it implies that the downscale
	 * request had completed.
	 * If MCU is not active then it implies all cores are off, so can
	 * consider the downscale request as complete.
	 */
	if ((kbdev->pm.backend.mcu_state == KBASE_MCU_ON) ||
	    kbase_pm_is_mcu_inactive(kbdev, kbdev->pm.backend.mcu_state))
		update_done = true;
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	return update_done;
}

int kbase_pm_wait_for_cores_down_scale(struct kbase_device *kbdev)
{
	long timeout = kbase_csf_timeout_in_jiffies(kbase_get_timeout_ms(kbdev, CSF_PM_TIMEOUT));
	long remaining;
	int err = 0;

	/* Wait for core mask update to complete  */
#if KERNEL_VERSION(4, 13, 1) <= LINUX_VERSION_CODE
	remaining = kbase_csf_wait_event_killable_timeout(
		kbdev, kbdev->pm.backend.gpu_in_desired_state_wait, core_mask_update_done(kbdev),
		timeout);
#else
	remaining = kbase_csf_wait_event_timeout(kbdev, kbdev->pm.backend.gpu_in_desired_state_wait,
						 core_mask_update_done(kbdev), timeout);
#endif

	if (!remaining) {
		kbase_pm_timed_out(kbdev, "Wait for cores down scaling timed out");
		err = -ETIMEDOUT;
	} else if (remaining < 0) {
		dev_info(kbdev->dev, "Wait for cores down scaling got interrupted");
		err = (int)remaining;
	}

	return err;
}

static bool is_poweroff_wait_in_progress(struct kbase_device *kbdev)
{
	bool ret;
	unsigned long flags;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	ret = kbdev->pm.backend.poweroff_wait_in_progress;
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	return ret;
}

static int pm_wait_for_poweroff_work_complete(struct kbase_device *kbdev, bool killable_wait)
{
	long remaining;
	/* Indefinite wait needed when arbitration is enabled */
	/* gpu_poweroff_wait_work would be subjected to the kernel scheduling
	 * and so the wait time can't only be the function of GPU frequency.
	 */
	const unsigned int extra_wait_time_ms = 2000;
	const long timeout_extra_wait_time = kbase_csf_timeout_in_jiffies(
		kbase_get_timeout_ms(kbdev, CSF_PM_TIMEOUT) + extra_wait_time_ms);
	const long timeout = timeout_extra_wait_time;
	int err = 0;
	unsigned long flags;

	if (kbase_io_is_aw_removed(kbdev)) {
		dev_info(kbdev->dev, "%s: AW disconnected, exiting early", __func__);
		spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
		kbdev->pm.backend.poweroff_wait_in_progress = false;
		spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
		return err;
	}

#if KERNEL_VERSION(4, 13, 1) <= LINUX_VERSION_CODE
	if (killable_wait)
		remaining = kbase_csf_wait_event_killable_timeout(
			kbdev, kbdev->pm.backend.poweroff_wait,
			!is_poweroff_wait_in_progress(kbdev) || kbase_io_is_aw_removed(kbdev),
			timeout);
#else
	killable_wait = false;
#endif

	if (!killable_wait)
		remaining = kbase_csf_wait_event_timeout(kbdev, kbdev->pm.backend.poweroff_wait,
							 !is_poweroff_wait_in_progress(kbdev),
							 timeout) ||
			    kbase_io_is_aw_removed(kbdev);
	if (!remaining) {
		kbase_pm_timed_out(kbdev, "Wait for poweroff work timed out");
		err = -ETIMEDOUT;
	} else if (remaining < 0) {
		WARN_ON_ONCE(!killable_wait);
		dev_info(kbdev->dev, "Wait for poweroff work got interrupted");
		err = (int)remaining;
	}

	return err;
}

int kbase_pm_killable_wait_for_poweroff_work_complete(struct kbase_device *kbdev)
{
	return pm_wait_for_poweroff_work_complete(kbdev, true);
}

int kbase_pm_wait_for_poweroff_work_complete(struct kbase_device *kbdev)
{
	return pm_wait_for_poweroff_work_complete(kbdev, false);
}
KBASE_EXPORT_TEST_API(kbase_pm_wait_for_poweroff_work_complete);

void kbase_pm_enable_interrupts(struct kbase_device *kbdev)
{
	unsigned long flags;
	bool is_legacy_gpu_irq_mask;

	KBASE_DEBUG_ASSERT(kbdev != NULL);
	is_legacy_gpu_irq_mask = !kbdev->pm.backend.has_host_pwr_iface;

	/*
	 * Clear all interrupts,
	 * and unmask them all.
	 */
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_CLEAR),
			  kbase_reg_gpu_irq_all(is_legacy_gpu_irq_mask));
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_MASK),
				  kbase_reg_gpu_irq_all(is_legacy_gpu_irq_mask));

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	kbase_reg_write32(kbdev, JOB_CONTROL_ENUM(JOB_IRQ_CLEAR), 0xFFFFFFFF);
	kbase_reg_write32(kbdev, JOB_CONTROL_ENUM(JOB_IRQ_MASK), 0xFFFFFFFF);

	kbase_reg_write32(kbdev, MMU_CONTROL_ENUM(IRQ_CLEAR), 0xFFFFFFFF);
	/* Enable only the Page fault bits part */
	kbase_reg_write32(kbdev, MMU_CONTROL_ENUM(IRQ_MASK), 0xFFFF);

	if (kbdev->pm.backend.has_host_pwr_iface) {
		kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_IRQ_CLEAR), PWR_IRQ_REG_ALL);
		kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_IRQ_MASK), PWR_IRQ_REG_ALL);
	}
}

KBASE_EXPORT_TEST_API(kbase_pm_enable_interrupts);

void kbase_pm_disable_interrupts_nolock(struct kbase_device *kbdev)
{
	bool is_legacy_gpu_irq_mask;

	KBASE_DEBUG_ASSERT(kbdev != NULL);
	is_legacy_gpu_irq_mask = !kbdev->pm.backend.has_host_pwr_iface;
	/*
	 * Mask all interrupts,
	 * and clear them all.
	 */
	lockdep_assert_held(&kbdev->hwaccess_lock);

	kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_MASK), 0);
	kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_IRQ_CLEAR),
			  kbase_reg_gpu_irq_all(is_legacy_gpu_irq_mask));

	kbase_reg_write32(kbdev, JOB_CONTROL_ENUM(JOB_IRQ_MASK), 0);
	kbase_reg_write32(kbdev, JOB_CONTROL_ENUM(JOB_IRQ_CLEAR), 0xFFFFFFFF);

	kbase_reg_write32(kbdev, MMU_CONTROL_ENUM(IRQ_MASK), 0);
	kbase_reg_write32(kbdev, MMU_CONTROL_ENUM(IRQ_CLEAR), 0xFFFFFFFF);

	if (kbdev->pm.backend.has_host_pwr_iface) {
		kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_IRQ_MASK), 0);
		kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_IRQ_CLEAR), PWR_IRQ_REG_ALL);
	}
}

void kbase_pm_disable_interrupts(struct kbase_device *kbdev)
{
	unsigned long flags;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	kbase_pm_disable_interrupts_nolock(kbdev);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
}

KBASE_EXPORT_TEST_API(kbase_pm_disable_interrupts);

/**
 * update_user_reg_page_mapping - Update the mapping for USER Register page
 *
 * @kbdev: The kbase device structure for the device.
 * @use_dummy: Flag that tells whether to use dummy or not. Only for MAGNIHW-2434.
 *
 * This function must be called to unmap the dummy or real page from USER Register page
 * mapping whenever GPU is powered up or down. The dummy or real page would get
 * appropriately mapped in when Userspace reads the LATEST_FLUSH value.
 */
static void update_user_reg_page_mapping(struct kbase_device *kbdev, bool use_dummy)
{
	struct kbase_context *kctx, *n;

	lockdep_assert_held(&kbdev->pm.lock);

	if (use_dummy)
		kbase_io_set_status(kbdev->io, KBASE_IO_STATUS_DUMMY_USER_REG);
	else
		kbase_io_clear_status(kbdev->io, KBASE_IO_STATUS_DUMMY_USER_REG);

	mutex_lock(&kbdev->csf.reg_lock);
	list_for_each_entry_safe(kctx, n, &kbdev->csf.user_reg.list, csf.user_reg.link) {
		/* This would zap the PTE corresponding to the mapping of User
		 * Register page of the kbase context. The mapping will be reestablished
		 * when the context (user process) needs to access to the page.
		 */
		unmap_mapping_range(kbdev->csf.user_reg.filp->f_inode->i_mapping,
				    (loff_t)kctx->csf.user_reg.file_offset << PAGE_SHIFT, PAGE_SIZE,
				    1);
		list_del_init(&kctx->csf.user_reg.link);
		dev_dbg(kbdev->dev, "Updated USER Reg page mapping of ctx %d_%d", kctx->tgid,
			kctx->id);
	}
	mutex_unlock(&kbdev->csf.reg_lock);
}

void kbase_pm_clock_on(struct kbase_device *kbdev, bool is_resume)
{
	struct kbase_pm_backend_data *backend = &kbdev->pm.backend;
	int ret = is_resume;
	unsigned long flags;

	KBASE_DEBUG_ASSERT(kbdev != NULL);
	lockdep_assert_held(&kbdev->pm.lock);

	if (WARN_ON(kbase_io_is_aw_removed(kbdev))) {
		dev_err(kbdev->dev, "%s: Cannot power up while GPU lost", __func__);
		return;
	}

	if (kbase_io_is_gpu_powered(kbdev)) {
		if (IS_ENABLED(CONFIG_PM) && backend->gpu_idled) {
			backend->callback_power_runtime_gpu_active(kbdev);
			backend->gpu_idled = false;
		}

		/* Already turned on */
		if (kbdev->poweroff_pending)
			kbase_pm_enable_interrupts(kbdev);
		kbdev->poweroff_pending = false;
		KBASE_DEBUG_ASSERT(!is_resume);
		return;
	}

	/* Cancel any pending run-time suspend work item since on certain
	 * platforms, such work items might prevent the GPU from being powered
	 * on. A RT suspend callback invoked after this point would otherwise
	 * immediately indicate busy.
	 */
	kbase_pm_cancel_pending_runtime_suspend(kbdev);

	kbdev->poweroff_pending = false;

	KBASE_KTRACE_ADD(kbdev, PM_GPU_ON, NULL, 0u);

	if (is_resume && backend->callback_power_resume) {
		backend->callback_power_resume(kbdev);
		return;
	} else if (backend->callback_power_on) {
		ret = backend->callback_power_on(kbdev);
	}

	/* Call AM power-on handler if it is am_standalone mode. */
	if (kbdev->am_standalone) {
		int err;

		spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
		kbase_io_clear_status(kbdev->io, KBASE_IO_STATUS_AM_OFF);
		err = kbase_am_power_on(kbdev);
		if (err) {
			err = kbase_am_system_reset(kbdev);
			WARN(err, "Access manager resume failed (err=%d).", err);
			spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
			return;
		}
		/* On standlone, ipa power_off callback gets called before clearing
		 * KBASE_IO_STATUS_GPU_OFF.
		 * This is possible only on standalone because IPA has AM registers.
		 */
		if (!kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_EXTERNAL_IPA_DEVFREQ)) {
			if (ret != GPU_STATE_INTACT) {
				/* GPU reset was done after the power on, so send the post
				 * reset event instead. This is okay as GPU power off event
				 * is same as pre GPU reset event.
				 */
				kbase_ipa_control_handle_gpu_reset_post(kbdev, true);
			} else {
				kbase_ipa_control_handle_gpu_power_on(kbdev, true);
			}
		}
		spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
	}

	kbase_io_clear_status(kbdev->io, KBASE_IO_STATUS_GPU_OFF);


	if (ret == GPU_STATE_IN_RESET) {
		/* GPU is already in reset state after power on and no
		 * soft-reset needed. Just reconfiguration is needed.
		 */
		kbase_pm_init_hw(kbdev, PM_ENABLE_IRQS | PM_NO_RESET);
	} else if (ret == GPU_STATE_LOST) {
		/* GPU state was lost, reset GPU to ensure it is in a
		 * consistent state
		 */
		kbase_pm_init_hw(kbdev, PM_ENABLE_IRQS);
	}

	mutex_lock(&kbdev->mmu_hw_mutex);
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	kbase_ctx_sched_restore_all_as(kbdev);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
	mutex_unlock(&kbdev->mmu_hw_mutex);

	/* Enable the interrupts */
	kbase_pm_enable_interrupts(kbdev);

	/* Turn on the L2 caches */
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	backend->gpu_ready = true;
	backend->l2_desired = true;
	if (!kbdev->am_standalone &&
	    !kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_EXTERNAL_IPA_DEVFREQ)) {
		if (ret != GPU_STATE_INTACT) {
			/* GPU reset was done after the power on, so send the post
			 * reset event instead. This is okay as GPU power off event
			 * is same as pre GPU reset event.
			 */
			kbase_ipa_control_handle_gpu_reset_post(kbdev, true);
		} else {
			kbase_ipa_control_handle_gpu_power_on(kbdev, true);
		}
	}
	kbase_pm_update_state(kbdev);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
	/* Resume dvfs after poweron */
	kbase_xr_dvfs_resume(kbdev);
#endif
	/* GPU has been turned on, switch to real user-reg page */
	update_user_reg_page_mapping(kbdev, false);

	/* GPU is now powered up. Invoke the GPU active callback as GPU idle
	 * callback would have been invoked before the power down.
	 */
	if (IS_ENABLED(CONFIG_PM) && backend->gpu_idled) {
		backend->callback_power_runtime_gpu_active(kbdev);
		backend->gpu_idled = false;
	}
}

KBASE_EXPORT_TEST_API(kbase_pm_clock_on);

bool kbase_pm_clock_off(struct kbase_device *kbdev)
{
	unsigned long flags;

	KBASE_DEBUG_ASSERT(kbdev != NULL);
	lockdep_assert_held(&kbdev->pm.lock);

	/* ASSERT that the cores should now be unavailable. No lock needed. */
	WARN_ON(kbdev->pm.backend.shaders_state != KBASE_SHADERS_OFF_CORESTACK_OFF);

	kbdev->poweroff_pending = true;

	if (!kbase_io_is_gpu_powered(kbdev)) {
		/* Already turned off */
		return true;
	}

	KBASE_KTRACE_ADD(kbdev, PM_GPU_OFF, NULL, 0u);

	/* Disable interrupts. This also clears any outstanding interrupts */
	kbase_pm_disable_interrupts(kbdev);
	/* Ensure that any IRQ handlers have finished */
	kbase_synchronize_irqs(kbdev);

	/* GPU is about to be turned off, so switch to dummy user-reg page */
	update_user_reg_page_mapping(kbdev, true);
#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
	/* Suspend dvfs before poweroff */
	kbase_xr_dvfs_suspend(kbdev);
#endif
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);

	if (atomic_read(&kbdev->faults_pending)) {
		/* Page/bus faults are still being processed. The GPU can not
		 * be powered off until they have completed
		 */
		spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

		/* Move back to real user-reg page */
		update_user_reg_page_mapping(kbdev, false);
		return false;
	}

	kbase_pm_cache_snoop_disable(kbdev);
	if (!kbdev->am_standalone &&
	    !kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_EXTERNAL_IPA_DEVFREQ))
		kbase_ipa_control_handle_gpu_power_off(kbdev);

	if (kbase_io_is_aw_removed(kbdev)) {
		/* Ensure we unblock any threads that are stuck waiting
		 * for the GPU
		 */
		kbase_gpu_cache_clean_wait_complete(kbdev);
	}

	kbdev->pm.backend.gpu_ready = false;

	/* The GPU power may be turned off from this point */
	kbase_io_set_status(kbdev->io, KBASE_IO_STATUS_GPU_OFF);

	/* On standlone, ipa power_off callback gets called after setting
	 * KBASE_IO_STATUS_GPU_OFF.
	 * This is possible only on standalone because IPA has AM registers.
	 */
	if (kbdev->am_standalone &&
	    !kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_EXTERNAL_IPA_DEVFREQ))
		kbase_ipa_control_handle_gpu_power_off(kbdev);

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);


	/* Call AM power-off handler if it is am_standalone mode. */
	if (kbdev->am_standalone) {
		spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
		kbase_am_power_off(kbdev);
		kbase_io_set_status(kbdev->io, KBASE_IO_STATUS_AM_OFF);
		spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
	}

	if (kbdev->pm.backend.callback_power_off)
		kbdev->pm.backend.callback_power_off(kbdev);
	return true;
}

KBASE_EXPORT_TEST_API(kbase_pm_clock_off);

struct kbasep_reset_timeout_data {
	struct hrtimer timer;
	bool timed_out;
	struct kbase_device *kbdev;
};

void kbase_pm_reset_done(struct kbase_device *kbdev)
{
	KBASE_DEBUG_ASSERT(kbdev != NULL);
	kbdev->pm.backend.reset_done_by_hw = true;
	kbdev->pm.backend.reset_done = true;
	wake_up(&kbdev->pm.backend.reset_done_wait);
}

/**
 * kbase_pm_wait_for_reset - Wait for a reset to happen
 *
 * @kbdev: Kbase device
 *
 * Wait for the %RESET_COMPLETED IRQ to occur, then reset the waiting state.
 */
static void kbase_pm_wait_for_reset(struct kbase_device *kbdev)
{

	lockdep_assert_held(&kbdev->pm.lock);

	wait_event(kbdev->pm.backend.reset_done_wait, (kbdev->pm.backend.reset_done));

	kbdev->pm.backend.reset_done = false;
	atomic_set(&kbdev->pm.backend.reset_in_progress, 0);
}

KBASE_EXPORT_TEST_API(kbase_pm_reset_done);

static enum hrtimer_restart kbasep_reset_timeout(struct hrtimer *timer)
{
	struct kbasep_reset_timeout_data *rtdata =
		container_of(timer, struct kbasep_reset_timeout_data, timer);

	rtdata->timed_out = true;

	/* Set the wait queue to wake up kbase_pm_init_hw even though the reset
	 * hasn't completed
	 */
	rtdata->kbdev->pm.backend.reset_done = true;
	wake_up(&rtdata->kbdev->pm.backend.reset_done_wait);

	return HRTIMER_NORESTART;
}

/**
 * kbase_nx_control_apply - Apply DT values to NEURAL_CONTROL register
 *
 * @kbdev: Kbase device
 *
 * Set mac_step_cycles register value from DT if present.
 *
 * Return: 0 on success, or error code
 */
static int kbase_nx_control_apply(struct kbase_device *kbdev)
{
	const u32 default_mac_step_cycles = 0;
	u32 mac_step_cycles = 0;
	u32 reg_val;

	if (of_property_read_u32(kbdev->dev->of_node, "mac-step-cycles", &mac_step_cycles))
		return 0;

	if (mac_step_cycles > NEURAL_CONTROL_MAC_STEP_CYCLES_MAX_VALUE) {
		dev_warn(kbdev->dev,
			 "mac-step-cycles value (%d) is too large - using default value of %d",
			 mac_step_cycles, default_mac_step_cycles);
		mac_step_cycles = default_mac_step_cycles;
	}

	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(NEURAL_CONTROL))) {
		reg_val = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(NEURAL_CONTROL));
		reg_val = (reg_val & ~NEURAL_CONTROL_MAC_STEP_CYCLES_MASK) |
			  (mac_step_cycles << NEURAL_CONTROL_MAC_STEP_CYCLES_SHIFT);

		if (!kbase_io_has_gpu(kbdev))
			return -EIO;

		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(NEURAL_CONTROL), reg_val);
	}

	return 0;
}

static int kbase_set_gpu_quirks(struct kbase_device *kbdev)
{
	int i;

	/* Read quirks from register */
	if (kbdev->am_standalone)
		for (i = 0; i < kbdev->hw_quirks_reg_size; i++)
			kbdev->hw_quirks_gpu[i] = kbase_am_reg_read32(kbdev, KBASE_REG_EXT_SYS,
								      AM_SYSTEM__CSF_CONFIG(i));
	else if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(CSF_CONFIG)))
		/* All non-AM GPUs have single word size quirk register. */
		kbdev->hw_quirks_gpu[0] = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(CSF_CONFIG));

	/* Apply required bits */
	if (kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_IDVS_GROUP_SIZE)) {
		u32 default_idvs_group_size = 0xF;
		u32 group_size = 0;

		if (of_property_read_u32(kbdev->dev->of_node, "idvs-group-size", &group_size))
			group_size = default_idvs_group_size;

		if (group_size > IDVS_GROUP_MAX_SIZE) {
			dev_err(kbdev->dev,
				"idvs-group-size of %d is too large. Maximum value is %d",
				group_size, IDVS_GROUP_MAX_SIZE);
			group_size = default_idvs_group_size;
		}

		kbdev->hw_quirks_gpu[0] |= group_size << IDVS_GROUP_SIZE_SHIFT;
	}

#define MANUAL_POWER_CONTROL ((u32)(1 << 8))
	if (corestack_driver_control)
		kbdev->hw_quirks_gpu[0] |= MANUAL_POWER_CONTROL;

	return 0;
}

static int kbase_set_sc_quirks(struct kbase_device *kbdev)
{
	int i;

	/* Read quirks from register */
	if (kbdev->am_standalone)
		for (i = 0; i < kbdev->hw_quirks_reg_size; i++)
			kbdev->hw_quirks_sc[i] = kbase_am_reg_read32(kbdev, KBASE_REG_EXT_SYS,
								     AM_SYSTEM__SHADER_CONFIG(i));
	else if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(SHADER_CONFIG)))
		/* All non-AM GPUs have single word size quirk register. */
		kbdev->hw_quirks_sc[0] = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(SHADER_CONFIG));

	/* Apply required bits */
	if (kbase_hw_has_issue(kbdev, KBASE_HW_ISSUE_KRAKEHW_2348)) {
		if (!(kbdev->hw_quirks_sc[0] & SC_DISABLE_CRC_AFBC_COMPRESSED))
			dev_warn(
				kbdev->dev,
				"SC_DISABLE_CRC_AFBC_COMPRESSED not set in SHADER_CONFIG dt entry. Overriding, since this GPU requires it.\n");

		kbdev->hw_quirks_sc[0] |= SC_DISABLE_CRC_AFBC_COMPRESSED;
	}

	return 0;
}

static int kbase_set_tiler_quirks(struct kbase_device *kbdev)
{
	int i;

	/* Read quirks from register */
	if (kbdev->am_standalone)
		for (i = 0; i < kbdev->hw_quirks_reg_size; i++)
			kbdev->hw_quirks_tiler[i] = kbase_am_reg_read32(kbdev, KBASE_REG_EXT_SYS,
									AM_SYSTEM__TILER_CONFIG(i));
	else if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(TILER_CONFIG)))
		/* All non-AM GPUs have single word size quirk register. */
		kbdev->hw_quirks_tiler[0] = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(TILER_CONFIG));

	/* Set tiler clock gate override if required */
	if (kbase_hw_has_issue(kbdev, KBASE_HW_ISSUE_T76X_3953))
		kbdev->hw_quirks_tiler[0] |= TC_CLOCK_GATE_OVERRIDE;

	return 0;
}

static int kbase_set_nx_quirks(struct kbase_device *kbdev)
{
	int i;

	/* Read quirks from register */
	if (kbdev->am_standalone)
		for (i = 0; i < kbdev->hw_quirks_reg_size; i++)
			kbdev->hw_quirks_nx[i] = kbase_am_reg_read32(kbdev, KBASE_REG_EXT_SYS,
								     AM_SYSTEM__NEURAL_CONFIG(i));
	else if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(NEURAL_CONFIG)))
		/* All non-AM GPUs have single word size quirk register. */
		kbdev->hw_quirks_nx[0] = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(NEURAL_CONFIG));

	return 0;
}

static int kbase_pm_hw_issues_detect(struct kbase_device *kbdev)
{
	struct device_node *np = kbdev->dev->of_node;
	int error = 0;
	int i;

	for (i = 0; i < kbdev->hw_quirks_reg_size; i++) {
		kbdev->hw_quirks_gpu[i] = 0;
		kbdev->hw_quirks_sc[i] = 0;
		kbdev->hw_quirks_tiler[i] = 0;
		kbdev->hw_quirks_mmu[i] = 0;
		kbdev->hw_quirks_nx[i] = 0;
	}

	/* Read the "-" versions of the properties and fall back to
	 * the "_" versions if these are not found
	 */

	if (!of_property_read_u32_array(np, "quirks-gpu", kbdev->hw_quirks_gpu,
					kbdev->hw_quirks_reg_size) ||
	    !of_property_read_u32_array(np, "quirks_gpu", kbdev->hw_quirks_gpu,
					kbdev->hw_quirks_reg_size)) {
		for (i = 0; i < kbdev->hw_quirks_reg_size; i++)
			dev_info(kbdev->dev, "Found quirks_gpu[%d] = [0x%x] in Devicetree\n", i,
				 kbdev->hw_quirks_gpu[i]);
	} else {
		error = kbase_set_gpu_quirks(kbdev);
		if (error)
			return error;
	}

	if (!of_property_read_u32_array(np, "quirks-sc", kbdev->hw_quirks_sc,
					kbdev->hw_quirks_reg_size) ||
	    !of_property_read_u32_array(np, "quirks_sc", kbdev->hw_quirks_sc,
					kbdev->hw_quirks_reg_size)) {
		for (i = 0; i < kbdev->hw_quirks_reg_size; i++)
			dev_info(kbdev->dev, "Found quirks_sc[%d] = [0x%x] in Devicetree\n", i,
				 kbdev->hw_quirks_sc[i]);
	} else {
		error = kbase_set_sc_quirks(kbdev);
		if (error)
			return error;
	}

	if (!of_property_read_u32_array(np, "quirks-tiler", kbdev->hw_quirks_tiler,
					kbdev->hw_quirks_reg_size) ||
	    !of_property_read_u32_array(np, "quirks_tiler", kbdev->hw_quirks_tiler,
					kbdev->hw_quirks_reg_size)) {
		for (i = 0; i < kbdev->hw_quirks_reg_size; i++)
			dev_info(kbdev->dev, "Found quirks_tiler[%d] = [0x%x] in Devicetree\n", i,
				 kbdev->hw_quirks_tiler[i]);
	} else {
		error = kbase_set_tiler_quirks(kbdev);
		if (error)
			return error;
	}

	if (!of_property_read_u32_array(np, "quirks-mmu", kbdev->hw_quirks_mmu,
					kbdev->hw_quirks_reg_size) ||
	    !of_property_read_u32_array(np, "quirks_mmu", kbdev->hw_quirks_mmu,
					kbdev->hw_quirks_reg_size)) {
		for (i = 0; i < kbdev->hw_quirks_reg_size; i++)
			dev_info(kbdev->dev, "Found MMU quirks [%d] = [0x%x] in Devicetree\n", i,
				 kbdev->hw_quirks_mmu[i]);
	} else {
		error = kbase_set_mmu_quirks(kbdev);
	}

	if (!of_property_read_u32_array(np, "quirks-nx", kbdev->hw_quirks_nx,
					kbdev->hw_quirks_reg_size)) {
		for (i = 0; i < kbdev->hw_quirks_reg_size; i++)
			dev_info(kbdev->dev, "Found NX quirks [%d] = [0x%x] in Devicetree\n", i,
				 kbdev->hw_quirks_nx[i]);
	} else {
		error = kbase_set_nx_quirks(kbdev);
		if (error)
			return error;
	}

	return error;
}

static void kbase_pm_hw_issues_apply(struct kbase_device *kbdev)
{
	if (kbdev->am_standalone) {
		/* It is handled on kbase_am_power_on() on standalone mode
		 * where hardware issue is present.
		 */
		if (!kbase_hw_has_issue(kbdev, KBASE_HW_ISSUE_MAGNIHW_2434))
			kbase_am_hw_issues_apply(kbdev);
		return;
	}

	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(SHADER_CONFIG)))
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(SHADER_CONFIG), kbdev->hw_quirks_sc[0]);

	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(TILER_CONFIG)))
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(TILER_CONFIG), kbdev->hw_quirks_tiler[0]);

	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(L2_MMU_CONFIG)))
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(L2_MMU_CONFIG), kbdev->hw_quirks_mmu[0]);

	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(CSF_CONFIG)))
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(CSF_CONFIG), kbdev->hw_quirks_gpu[0]);

	if (kbase_reg_is_valid(kbdev, GPU_CONTROL_ENUM(NEURAL_CONFIG)))
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(NEURAL_CONFIG), kbdev->hw_quirks_nx[0]);
}

void kbase_pm_cache_snoop_enable(struct kbase_device *kbdev)
{
}

void kbase_pm_cache_snoop_disable(struct kbase_device *kbdev)
{
}

static int kbase_pm_do_reset_soft(struct kbase_device *kbdev)
{
	int ret;

	if (kbdev->pm.backend.callback_soft_reset) {
		ret = kbdev->pm.backend.callback_soft_reset(kbdev);
		if (ret < 0)
			return ret;
		else if (ret > 0)
			return 0;
	} else {
		/* Check if soft reset needs to be issued via PWR_COMMAND */
		if (kbdev->pm.backend.has_host_pwr_iface)
			kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_COMMAND),
					  PWR_COMMAND_COMMAND_RESET_SOFT);
		else {
			kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_COMMAND),
					  GPU_COMMAND_SOFT_RESET);
		}
	}
	return 0;
}

static int kbase_pm_do_reset(struct kbase_device *kbdev)
{
	struct kbasep_reset_timeout_data rtdata;
	u32 reg_offset, reg_val;
	int ret;

	KBASE_KTRACE_ADD(kbdev, CORE_GPU_SOFT_RESET, NULL, 0);

	KBASE_TLSTREAM_JD_GPU_SOFT_RESET(kbdev, kbdev);

	atomic_set(&kbdev->pm.backend.reset_in_progress, 1);
	kbdev->pm.backend.reset_done = false;
	kbdev->pm.backend.reset_done_by_hw = false;

	if (kbdev->gpu_props.gpu_id.arch_id >= GPU_ID_ARCH_MAKE(14, 10, 0)) {
		/*
		 * Invalidate user page mapping to prevent access to real register page
		 * whilst GPU is removed on reset.
		 */
		update_user_reg_page_mapping(kbdev, true);

		/*
		 * set PWR_IRQ_MASK before calling RESET_SOFT as it closes the AW which
		 * makes subsequent register accesses invalid.
		 */
		kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_IRQ_MASK), PWR_IRQ_RESET_COMPLETED);
		ret = kbase_pm_do_reset_soft(kbdev);
		if (ret)
			return ret;
	} else {
		ret = kbase_pm_do_reset_soft(kbdev);
		if (ret)
			return ret;

		reg_offset = GPU_CONTROL_ENUM(GPU_IRQ_MASK);
		reg_val = RESET_COMPLETED;

		/* Unmask the reset complete interrupt only */
		if (kbdev->pm.backend.has_host_pwr_iface) {
			reg_offset = HOST_POWER_ENUM(PWR_IRQ_MASK);
			reg_val = PWR_IRQ_RESET_COMPLETED;
		}
		kbase_reg_write32(kbdev, reg_offset, reg_val);
	}

	/* Initialize a structure for tracking the status of the reset */
	rtdata.kbdev = kbdev;
	rtdata.timed_out = false;

	/* Create a timer to use as a timeout on the reset */
#if KERNEL_VERSION(6, 13, 0) <= LINUX_VERSION_CODE
	hrtimer_setup_on_stack(&rtdata.timer, kbasep_reset_timeout, CLOCK_MONOTONIC,
			       HRTIMER_MODE_REL);
#else
	hrtimer_init_on_stack(&rtdata.timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	rtdata.timer.function = kbasep_reset_timeout;
#endif

	hrtimer_start(&rtdata.timer, HR_TIMER_DELAY_MSEC(RESET_TIMEOUT), HRTIMER_MODE_REL);

	/* Wait for the RESET_COMPLETED interrupt to be raised */
	kbase_pm_wait_for_reset(kbdev);

	if (kbase_io_is_aw_removed(kbdev)) {
		dev_warn(kbdev->dev, "%s: AW removed, exiting early", __func__);
		hrtimer_cancel(&rtdata.timer);
		destroy_hrtimer_on_stack(&rtdata.timer);

		return -ENODEV;
	}

	if (kbdev->gpu_props.gpu_id.arch_id >= GPU_ID_ARCH_MAKE(14, 10, 0)) {
		/*
		 * Invalidate user page mapping to prevent access to dummy page that was mapped
		 * in whilst GPU was removed on reset.
		 */
		update_user_reg_page_mapping(kbdev, false);
	}

	if (!rtdata.timed_out) {
		/* GPU has been reset */
		hrtimer_cancel(&rtdata.timer);
		destroy_hrtimer_on_stack(&rtdata.timer);
		return 0;
	}

	reg_offset = GPU_CONTROL_ENUM(GPU_IRQ_RAWSTAT);
	reg_val = RESET_COMPLETED;

	if (kbdev->pm.backend.has_host_pwr_iface) {
		reg_offset = HOST_POWER_ENUM(PWR_IRQ_RAWSTAT);
		reg_val = PWR_IRQ_RESET_COMPLETED;
	}

	/* No interrupt has been received - check if the RAWSTAT register says
	 * the reset has completed.
	 */
	if (kbase_reg_read32(kbdev, reg_offset) & reg_val) {
		/* The interrupt is set in the RAWSTAT; this suggests that the
		 * interrupts are not getting to the CPU
		 */
#if IS_ENABLED(CONFIG_MALI_XR_MDR)
		kbase_xr_mdr_system_error(kbdev, NULL, MODID_GPU_INTERRUPT_TIMEOUT, 0, 0);
#endif
		struct timespec64 timestamp = ktime_to_timespec64(xr_timestamp_gettime());
		dev_err(kbdev->dev,
			"[%d.%.6d]Reset interrupt didn't reach CPU. Check interrupt assignments.\n",
			(int)timestamp.tv_sec,
			(int)(timestamp.tv_nsec / 1000));
		/* If interrupts aren't working we can't continue. */
		destroy_hrtimer_on_stack(&rtdata.timer);
		return -EINVAL;
	}

	if (!kbase_io_has_gpu(kbdev)) {
		dev_dbg(kbdev->dev, "GPU has been removed, reset no longer needed.\n");
		destroy_hrtimer_on_stack(&rtdata.timer);
		return -EINVAL;
	}

	if (kbdev->pm.backend.reset_done_by_hw) {
		dev_warn(kbdev->dev,
			 "Soft reset timed out (%d ms) but HW IRQ confirmed completion - scheduling delay detected, treating as success\n",
			 RESET_TIMEOUT);
		destroy_hrtimer_on_stack(&rtdata.timer);
		return 0;
	}

	/* The GPU doesn't seem to be responding to the reset so try a hard
	 * reset, but only when NOT in arbitration mode.
	 */
	if (kbdev->am_standalone) {
		unsigned long flags;

		dev_err(kbdev->dev,
			"Failed to soft-reset GPU (timed out after %d ms), now attempting a hard reset\n",
			RESET_TIMEOUT);
		KBASE_KTRACE_ADD(kbdev, CORE_GPU_HARD_RESET, NULL, 0);

		atomic_set(&kbdev->pm.backend.reset_in_progress, 1);

		spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
		ret = kbase_am_system_reset(kbdev);
		kbdev->am_reset_done = true;
		atomic_set(&kbdev->pm.backend.reset_in_progress, 0);
		spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

		if (!ret)
			return 0;
	}
	else {
		dev_err(kbdev->dev,
			"Failed to soft-reset GPU (timed out after %d ms), now attempting a hard reset\n",
			RESET_TIMEOUT);
		KBASE_KTRACE_ADD(kbdev, CORE_GPU_HARD_RESET, NULL, 0);

		atomic_set(&kbdev->pm.backend.reset_in_progress, 1);

		if (kbdev->pm.backend.has_host_pwr_iface)
			kbase_reg_write32(kbdev, HOST_POWER_ENUM(PWR_COMMAND),
						PWR_COMMAND_COMMAND_RESET_HARD);
		else {
			kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_COMMAND),
						GPU_COMMAND_HARD_RESET);
		}

		/* Restart the timer to wait for the hard reset to complete */
		rtdata.timed_out = false;
		kbdev->pm.backend.reset_done = false;
		kbdev->pm.backend.reset_done_by_hw = false;

		hrtimer_start(&rtdata.timer, HR_TIMER_DELAY_MSEC(RESET_TIMEOUT), HRTIMER_MODE_REL);

		/* Wait for the RESET_COMPLETED interrupt to be raised */
		kbase_pm_wait_for_reset(kbdev);

		if (!rtdata.timed_out) {
			/* GPU has been reset */
			hrtimer_cancel(&rtdata.timer);
			destroy_hrtimer_on_stack(&rtdata.timer);
			return 0;
		}

		destroy_hrtimer_on_stack(&rtdata.timer);

		dev_err(kbdev->dev, "Failed to hard-reset the GPU (timed out after %d ms)\n",
			RESET_TIMEOUT);
	}

	return -EINVAL;
}

int kbase_pm_protected_mode_enable(struct kbase_device *const kbdev)
{
	kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_COMMAND), GPU_COMMAND_SET_PROTECTED_MODE);
	return 0;
}

int kbase_pm_protected_mode_disable(struct kbase_device *const kbdev)
{
	lockdep_assert_held(&kbdev->pm.lock);

	return kbase_pm_do_reset(kbdev);
}

int kbase_pm_init_hw(struct kbase_device *kbdev, unsigned int flags)
{
	unsigned long irq_flags;
	int err = 0;

	KBASE_DEBUG_ASSERT(kbdev != NULL);
	lockdep_assert_held(&kbdev->pm.lock);

	/* Ensure the clock is on before attempting to access the hardware */
	if (!kbase_io_is_gpu_powered(kbdev)) {
		if (kbdev->pm.backend.callback_power_on)
			kbdev->pm.backend.callback_power_on(kbdev);

		/* Call AM power-on handler if it is am_standalone mode. */
		if (kbdev->am_standalone) {
			int err;

			spin_lock_irqsave(&kbdev->hwaccess_lock, irq_flags);
			kbase_io_clear_status(kbdev->io, KBASE_IO_STATUS_AM_OFF);
			err = kbase_am_power_on(kbdev);
			spin_unlock_irqrestore(&kbdev->hwaccess_lock, irq_flags);
			if (err) {
				WARN(1, "Access manager resume failed (err=%d).", err);
				return err;
			}
		}

		kbase_io_clear_status(kbdev->io, KBASE_IO_STATUS_GPU_OFF);
	}

	if (kbdev->pm.backend.has_host_pwr_iface && !pwr_status_gpu_reset_allowed(kbdev))
		return -EINVAL;

	/* Ensure interrupts are off to begin with, this also clears any
	 * outstanding interrupts
	 */
	kbase_pm_disable_interrupts(kbdev);
	/* Ensure cache snoops are disabled before reset. */
	kbase_pm_cache_snoop_disable(kbdev);
	/* Prepare for the soft-reset */
	kbdev->pm.backend.reset_done = false;
	atomic_set(&kbdev->pm.backend.reset_in_progress, 0);

	/* The cores should be made unavailable due to the reset */
	spin_lock_irqsave(&kbdev->hwaccess_lock, irq_flags);
	if (kbdev->pm.backend.shaders_state != KBASE_SHADERS_OFF_CORESTACK_OFF)
		KBASE_KTRACE_ADD(kbdev, PM_CORES_CHANGE_AVAILABLE, NULL, 0u);
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, irq_flags);

	/* Soft reset the GPU */
	if (!(flags & PM_NO_RESET)) {
		err = kbdev->protected_ops->protected_mode_disable(kbdev->protected_dev);

		/* As a workaround for MAGNIHW_2434, kbase_ipa_control_handle_gpu_reset_post()
		 * gets called earlier when reset is done on AM-SYSTEM level.
		 */
		if (!kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_EXTERNAL_IPA_DEVFREQ) &&
		    kbase_hw_has_issue(kbdev, KBASE_HW_ISSUE_MAGNIHW_2434) &&
		    kbdev->am_reset_done) {
			update_user_reg_page_mapping(kbdev, true);
			spin_lock_irqsave(&kbdev->hwaccess_lock, irq_flags);
			kbase_io_set_status(kbdev->io, KBASE_IO_STATUS_GPU_OFF);
			kbase_ipa_control_handle_gpu_reset_post(kbdev, true);
			kbase_io_clear_status(kbdev->io, KBASE_IO_STATUS_GPU_OFF);
			spin_unlock_irqrestore(&kbdev->hwaccess_lock, irq_flags);
			update_user_reg_page_mapping(kbdev, false);
		}
		kbdev->am_reset_done = false;
	}

	spin_lock_irqsave(&kbdev->hwaccess_lock, irq_flags);
	if (kbdev->protected_mode) {
		unsigned long flags;

		kbase_ipa_control_protm_exited(kbdev);

		kbase_csf_scheduler_spin_lock(kbdev, &flags);
		kbase_hwcnt_backend_csf_protm_exited(&kbdev->hwcnt_gpu_iface);
		kbase_csf_scheduler_spin_unlock(kbdev, flags);
	}
	kbdev->protected_mode = false;
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, irq_flags);

	if (err)
		goto exit;

	/* Check power status register value after GPU reset */
	if (kbdev->pm.backend.has_host_pwr_iface && !pwr_status_value_valid_post_reset(kbdev)) {
		err = -EINVAL;
		goto exit;
	}

	/* As GPU has been reset, so the power control delegation done previously
	 * would have been undone.
	 */
	kbdev->pm.backend.pwr_cntl_delegated = false;

	if (kbdev->gpu_props.gpu_id.arch_id >= GPU_ID_ARCH_MAKE(14, 8, 0) &&
	    kbase_csf_dev_has_nx(kbdev)) {
		err = kbase_nx_control_apply(kbdev);
		if (err)
			goto exit;
	}
	if (flags & PM_HW_ISSUES_DETECT) {
		err = kbase_pm_hw_issues_detect(kbdev);
		if (err)
			goto exit;
	}

	kbase_pm_hw_issues_apply(kbdev);
	kbase_cache_set_coherency_mode(kbdev, kbdev->system_coherency);
	kbase_amba_set_shareable_cache_support(kbdev);

	if (!IS_ENABLED(CONFIG_MALI_NO_MALI))
		kbase_backend_update_gpu_timestamp_offset(kbdev);

	kbdev->csf.compute_progress_timeout_cc = 0;

	/* Sanity check protected mode was left after reset */
	WARN_ON(kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(GPU_STATUS)) &
		GPU_STATUS_PROTECTED_MODE_ACTIVE);

	if (flags & PM_ENABLE_IRQS)
		kbase_pm_enable_interrupts(kbdev);

exit:

	return err;
}

/**
 * kbase_pm_request_gpu_cycle_counter_do_request - Request cycle counters
 * @kbdev:     The kbase device structure of the device
 *
 * Increase the count of cycle counter users and turn the cycle counters on if
 * they were previously off
 *
 * This function is designed to be called by
 * kbase_pm_request_gpu_cycle_counter() or
 * kbase_pm_request_gpu_cycle_counter_l2_is_on() only
 *
 * When this function is called the l2 cache must be on - i.e., the GPU must be
 * on.
 */
static void kbase_pm_request_gpu_cycle_counter_do_request(struct kbase_device *kbdev)
{
	unsigned long flags;

	spin_lock_irqsave(&kbdev->pm.backend.gpu_cycle_counter_requests_lock, flags);
	++kbdev->pm.backend.gpu_cycle_counter_requests;

	if (kbdev->pm.backend.gpu_cycle_counter_requests == 1)
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_COMMAND),
				  GPU_COMMAND_CYCLE_COUNT_START);
	else {
		/* This might happen after GPU reset.
		 * Then counter needs to be kicked.
		 */
	}

	spin_unlock_irqrestore(&kbdev->pm.backend.gpu_cycle_counter_requests_lock, flags);
}

void kbase_pm_request_gpu_cycle_counter(struct kbase_device *kbdev)
{
	KBASE_DEBUG_ASSERT(kbdev != NULL);

	KBASE_DEBUG_ASSERT(kbase_io_is_gpu_powered(kbdev));

	KBASE_DEBUG_ASSERT(kbdev->pm.backend.gpu_cycle_counter_requests < INT_MAX);

	kbase_pm_wait_for_l2_powered(kbdev);

	kbase_pm_request_gpu_cycle_counter_do_request(kbdev);
}

KBASE_EXPORT_TEST_API(kbase_pm_request_gpu_cycle_counter);

void kbase_pm_request_gpu_cycle_counter_l2_is_on(struct kbase_device *kbdev)
{
	KBASE_DEBUG_ASSERT(kbdev != NULL);

	KBASE_DEBUG_ASSERT(kbase_io_is_gpu_powered(kbdev));

	KBASE_DEBUG_ASSERT(kbdev->pm.backend.gpu_cycle_counter_requests < INT_MAX);

	kbase_pm_request_gpu_cycle_counter_do_request(kbdev);
}

KBASE_EXPORT_TEST_API(kbase_pm_request_gpu_cycle_counter_l2_is_on);

void kbase_pm_release_gpu_cycle_counter_nolock(struct kbase_device *kbdev)
{
	unsigned long flags;

	KBASE_DEBUG_ASSERT(kbdev != NULL);

	lockdep_assert_held(&kbdev->hwaccess_lock);

	spin_lock_irqsave(&kbdev->pm.backend.gpu_cycle_counter_requests_lock, flags);

	KBASE_DEBUG_ASSERT(kbdev->pm.backend.gpu_cycle_counter_requests > 0);

	--kbdev->pm.backend.gpu_cycle_counter_requests;

	if (kbdev->pm.backend.gpu_cycle_counter_requests == 0)
		kbase_reg_write32(kbdev, GPU_CONTROL_ENUM(GPU_COMMAND),
				  GPU_COMMAND_CYCLE_COUNT_STOP);

	spin_unlock_irqrestore(&kbdev->pm.backend.gpu_cycle_counter_requests_lock, flags);
}

void kbase_pm_release_gpu_cycle_counter(struct kbase_device *kbdev)
{
	unsigned long flags;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);

	kbase_pm_release_gpu_cycle_counter_nolock(kbdev);

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);
}

KBASE_EXPORT_TEST_API(kbase_pm_release_gpu_cycle_counter);
