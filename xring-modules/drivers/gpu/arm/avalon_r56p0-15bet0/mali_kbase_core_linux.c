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

#include <mali_kbase.h>
#include <mali_kbase_am_reg.h>
#include <mali_kbase_io.h>
#include <mali_kbase_config_defaults.h>
#include <hw_access/mali_kbase_hw_access_regmap.h>
#include <mali_kbase_gator.h>
#include <mali_kbase_reg_track.h>
#include <mali_kbase_mem_linux.h>
#ifdef CONFIG_MALI_DEVFREQ
#include <linux/devfreq.h>
#include <backend/gpu/mali_kbase_devfreq.h>
#if IS_ENABLED(CONFIG_DEVFREQ_THERMAL)
#include <ipa/mali_kbase_ipa_debugfs.h>
#endif /* CONFIG_DEVFREQ_THERMAL */
#endif /* CONFIG_MALI_DEVFREQ */
#include "backend/gpu/mali_kbase_model_linux.h"
#include "uapi/gpu/arm/midgard/mali_kbase_mem_profile_debugfs_buf_size.h"
#include "mali_kbase_mem.h"
#include "mali_kbase_mem_pool_debugfs.h"
#include "mali_kbase_mem_pool_group.h"
#include "mali_kbase_debugfs_helper.h"
#include <mali_kbase_hwaccess_backend.h>
#include <mali_kbase_hwaccess_time.h>
#ifdef CONFIG_MALI_PRFCNT_SET_SELECT_VIA_DEBUG_FS
#include <mali_kbase_hwaccess_instr.h>
#endif
#include <mali_kbase_reset_gpu.h>
#include <uapi/gpu/arm/midgard/mali_kbase_ioctl.h>
#include "hwcnt/mali_kbase_hwcnt_context.h"
#include "hwcnt/mali_kbase_hwcnt_virtualizer.h"
#include "mali_kbase_kinstr_prfcnt.h"
#include "csf/mali_kbase_csf_firmware.h"
#include "csf/mali_kbase_csf_tiler_heap.h"
#include "csf/mali_kbase_csf_csg_debugfs.h"
#include "csf/mali_kbase_csf_cpu_queue.h"
#include "csf/mali_kbase_csf_event.h"
#include "csf/mali_kbase_csf_nx_debugfs.h"

#include "mali_kbase_cs_experimental.h"

#include "backend/gpu/mali_kbase_pm_internal.h"
#include "mali_kbase_dvfs_debugfs.h"
#if IS_ENABLED(CONFIG_DEBUG_FS)
#include "mali_kbase_pbha_debugfs.h"
#endif
#include "mali_kbase_ioctl_helpers.h"

#include <linux/module.h>
#include <linux/init.h>
#include <linux/poll.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/platform_device.h>
#include <linux/of_platform.h>
#include <linux/miscdevice.h>
#include <linux/list.h>
#include <linux/semaphore.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/mm.h>
#include <linux/compat.h> /* is_compat_task/in_compat_syscall */
#include <linux/mman.h>
#include <linux/version.h>
#include <linux/version_compat_defs.h>
#include <mali_kbase_hw.h>
#if IS_ENABLED(CONFIG_SYNC_FILE)
#include <mali_kbase_sync.h>
#endif /* CONFIG_SYNC_FILE */
#include <linux/clk.h>
#include <linux/clk-provider.h>
#include <linux/delay.h>
#include <linux/log2.h>
#include <linux/mali_hw_access.h>

#include <mali_kbase_config.h>

#include <linux/pm_opp.h>
#include <linux/pm_runtime.h>

#include <tl/mali_kbase_timeline.h>

#include <mali_kbase_as_fault_debugfs.h>
#include <device/mali_kbase_device.h>
#include <context/mali_kbase_context.h>
#include <platform/xring/mali_kbase_xr_debugfs.h>

#include <mali_kbase_caps.h>
#include "mali_kbase_gpu_memory_procfs.h"
#if IS_ENABLED(CONFIG_MALI_XR_VIRTUAL_DEVFREQ)
#include <platform/xring/mali_kbase_xr_virtual_freq.h>
#endif

#if IS_ENABLED(CONFIG_MALI_XR_MDR)
#include <mali_kbase_xr_mdr.h>
#endif
#if IS_ENABLED(CONFIG_MALI_XR_CORE_HOTPLUG)
#include <platform/xring/mali_kbase_xr_core_hotplug.h>
#endif

#define KERNEL_SIDE_DDK_VERSION_STRING "K:" MALI_RELEASE_NAME "(GPL)"


/**
 * KBASE_API_VERSION - KBase API Version
 * @major: Kernel major version
 * @minor: Kernel minor version
 */
#define KBASE_API_VERSION(major, minor) \
	((((major)&0xFFFU) << 20U) | (((minor)&0xFFFU) << 8U) | ((0U & 0xFFU) << 0U))

/**
 * struct mali_kbase_capability_def - kbase capabilities table
 *
 * @required_major: required major
 * @required_minor: required minor
 */
struct mali_kbase_capability_def {
	u16 required_major;
	u16 required_minor;
};

/*
 * This must be kept in-sync with mali_kbase_cap
 *
 * The table must specify all available capabilities defined in mali_kbase_cap.
 * The major and minor version of unsupported capabilities must be set to U16_MAX.
 *
 * TODO: The alternative approach would be to embed the cap enum values
 * in the table. Less efficient but potentially safer.
 */
static const struct mali_kbase_capability_def kbase_caps_table[MALI_KBASE_NUM_CAPS] = {
	{ 1, 0 }, /* SYSTEM_MONITOR */
	{ 1, 0 }, /* JIT_PRESSURE_LIMIT */
	{ 1, 22 }, /* QUERY_MEM_DONT_NEED */
	{ 1, 0 }, /* QUERY_MEM_GROW_ON_GPF */
	{ 1, 0 }, /* QUERY_MEM_PROTECTED */
	{ 1, 26 }, /* QUERY_MEM_IMPORT_SYNC_ON_MAP_UNMAP */
	{ 1, 26 }, /* QUERY_MEM_KERNEL_SYNC */
	{ 1, 28 }, /* QUERY_MEM_SAME_VA */
	{ 1, 31 }, /* REJECT_ALLOC_MEM_DONT_NEED */
	{ 1, 31 }, /* REJECT_ALLOC_MEM_PROTECTED_IN_UNPROTECTED_ALLOCS */
	{ U16_MAX, U16_MAX }, /* REJECT_ALLOC_MEM_UNUSED_BIT_8 */
	{ U16_MAX, U16_MAX }, /* REJECT_ALLOC_MEM_UNUSED_BIT_19 */
	{ 1, 31 }, /* REJECT_ALLOC_MEM_UNUSED_BIT_20 */
	{ 1, 31 }, /* REJECT_ALLOC_MEM_UNUSED_BIT_27 */
	{ U16_MAX, U16_MAX }, /* REJECT_ALLOC_MEM_UNUSED_BIT_29 */
	{ 1, 35 } /* CSG_CS_USER_PAGE_ALLOCATION */
};

#if (KERNEL_VERSION(5, 3, 0) <= LINUX_VERSION_CODE)
/* Mutex to synchronize the probe of multiple kbase instances */
static struct mutex kbase_probe_mutex;
#endif

/**
 * mali_kbase_supports_cap - Query whether a kbase capability is supported
 *
 * @api_version: API version to convert
 * @cap:         Capability to query for - see mali_kbase_caps.h. Shouldn't be negative.
 *
 * Return: true if the capability is supported
 */
bool mali_kbase_supports_cap(unsigned long api_version, enum mali_kbase_cap cap)
{
	bool supported = false;
	unsigned long required_ver;

	struct mali_kbase_capability_def const *cap_def;

	if (WARN_ON(cap >= MALI_KBASE_NUM_CAPS))
		return false;

	cap_def = &kbase_caps_table[cap];
	required_ver = KBASE_API_VERSION(cap_def->required_major, cap_def->required_minor);
	supported = (api_version >= required_ver);

	return supported;
}

/**
 * kbase_file_new - Create an object representing a device file
 *
 * @kbdev:  An instance of the GPU platform device, allocated from the probe
 *          method of the driver.
 * @filp:   Pointer to the struct file corresponding to device file
 *          /dev/malixx instance, passed to the file's open method.
 *
 * In its initial state, the device file has no context (i.e. no GPU
 * address space) and no API version number. Both must be assigned before
 * kbase_file_get_kctx_if_setup_complete() can be used successfully.
 *
 * Return: Address of an object representing a simulated device file, or NULL
 *         on failure.
 *
 * Note: This function shall always be called in Userspace context.
 */
static struct kbase_file *kbase_file_new(struct kbase_device *const kbdev, struct file *const filp)
{
	struct kbase_file *const kfile = kmalloc(sizeof(*kfile), GFP_KERNEL);

	if (kfile) {
		kfile->kbdev = kbdev;
		kfile->filp = filp;
		kfile->kctx = NULL;
		kfile->api_version = 0;
		atomic_set(&kfile->setup_state, KBASE_FILE_NEED_VSN);
	}
	return kfile;
}

/**
 * kbase_file_set_api_version - Set the application programmer interface version
 *
 * @kfile:  A device file created by kbase_file_new()
 * @major:  Major version number (must not exceed 12 bits)
 * @minor:  Major version number (must not exceed 12 bits)
 *
 * An application programmer interface (API) version must be specified
 * before calling kbase_file_create_kctx(), otherwise an error is returned.
 *
 * If a version number was already set for the given @kfile (or is in the
 * process of being set by another thread) then an error is returned.
 *
 * Return: 0 if successful, otherwise a negative error code.
 */
static int kbase_file_set_api_version(struct kbase_file *const kfile, u16 const major,
				      u16 const minor)
{
	if (WARN_ON(!kfile))
		return -EINVAL;

	/* setup pending, try to signal that we'll do the setup,
	 * if setup was already in progress, err this call
	 */
	if (atomic_cmpxchg(&kfile->setup_state, KBASE_FILE_NEED_VSN, KBASE_FILE_VSN_IN_PROGRESS) !=
	    KBASE_FILE_NEED_VSN)
		return -EPERM;

	/* save the proposed version number for later use */
	kfile->api_version = KBASE_API_VERSION(major, minor);

	atomic_set(&kfile->setup_state, KBASE_FILE_NEED_CTX);
	return 0;
}

/**
 * kbase_file_get_api_version - Get the application programmer interface version
 *
 * @kfile:  A device file created by kbase_file_new()
 *
 * Return: The version number (encoded with KBASE_API_VERSION) or 0 if none has
 *         been set.
 */
static unsigned long kbase_file_get_api_version(struct kbase_file *const kfile)
{
	if (WARN_ON(!kfile))
		return 0;

	if (atomic_read(&kfile->setup_state) < KBASE_FILE_NEED_CTX)
		return 0;

	return kfile->api_version;
}

/**
 * kbase_file_create_kctx - Create a kernel base context
 *
 * @kfile:  A device file created by kbase_file_new()
 * @flags:  Flags to set, which can be any combination of
 *          BASEP_CONTEXT_CREATE_KERNEL_FLAGS.
 *
 * This creates a new context for the GPU platform device instance that was
 * specified when kbase_file_new() was called. Each context has its own GPU
 * address space. If a context was already created for the given @kfile (or is
 * in the process of being created for it by another thread) then an error is
 * returned.
 *
 * An API version number must have been set by kbase_file_set_api_version()
 * before calling this function, otherwise an error is returned.
 *
 * Return: 0 if a new context was created, otherwise a negative error code.
 */
static int kbase_file_create_kctx(struct kbase_file *kfile, base_context_create_flags flags);
static ssize_t kbase_sysfs_ctx_thread_ids_show(struct kobject *kobj,
					       struct kobj_attribute *attr,
					       char *buf);

/**
 * kbase_file_get_kctx_if_setup_complete - Get a kernel base context
 *                                         pointer from a device file
 *
 * @kfile: A device file created by kbase_file_new()
 *
 * This function returns NULL if no context has been created for the given @kfile.
 * This makes it safe to use in circumstances where the order of initialization
 * cannot be enforced, but only if the caller checks the return value.
 *
 * Return: Address of the kernel base context associated with the @kfile, or
 *         NULL if no context exists.
 */
static struct kbase_context *kbase_file_get_kctx_if_setup_complete(struct kbase_file *const kfile)
{
	if (WARN_ON(!kfile) || atomic_read(&kfile->setup_state) != KBASE_FILE_COMPLETE ||
	    WARN_ON(!kfile->kctx))
		return NULL;

	return kfile->kctx;
}

/**
 * kbase_file_delete - Destroy an object representing a device file
 *
 * @kfile: A device file created by kbase_file_new()
 *
 * If any context was created for the @kfile then it is destroyed.
 */
static void kbase_file_delete(struct kbase_file *const kfile)
{
	struct kbase_device *kbdev = NULL;

	if (WARN_ON(!kfile))
		return;

	kfile->filp->private_data = NULL;
	kbdev = kfile->kbdev;

	if (atomic_read(&kfile->setup_state) == KBASE_FILE_COMPLETE) {
		struct kbase_context *kctx = kfile->kctx;

		if (kctx->sysfs_tgid_kobj) {
			struct kbase_sysfs_tgid_node *node, *tmp;

			sysfs_remove_file(kctx->sysfs_tgid_kobj,
					  &kctx->sysfs_ctx_id_attr.attr);

			mutex_lock(&kbdev->sysfs_tgid_lock);
			list_for_each_entry_safe(node, tmp,
						 &kbdev->sysfs_tgid_list, link) {
				if (node->tgid == kctx->tgid) {
					node->refcount--;
					if (node->refcount == 0) {
						kobject_put(node->kobj);
						list_del(&node->link);
						kfree(node);
					}
					break;
				}
			}
			mutex_unlock(&kbdev->sysfs_tgid_lock);
			kctx->sysfs_tgid_kobj = NULL;
		}

#if IS_ENABLED(CONFIG_DEBUG_FS)
		kbasep_mem_profile_debugfs_remove(kctx);
#endif
		kbase_context_debugfs_term(kctx);

		kbase_destroy_context(kctx);

		dev_dbg(kbdev->dev, "deleted base context\n");
	}

	kbase_release_device(kbdev);

	kfree(kfile);
}

static int kbase_api_handshake(struct kbase_file *kfile, struct kbase_ioctl_version_check *version)
{
	int err = 0;

	switch (version->major) {
	case BASE_UK_VERSION_MAJOR:
		/* set minor to be the lowest common */
		version->minor = min_t(int, BASE_UK_VERSION_MINOR, (int)version->minor);
		break;
	default:
		/* We return our actual version regardless if it
		 * matches the version returned by userspace -
		 * userspace can bail if it can't handle this
		 * version
		 */
		version->major = BASE_UK_VERSION_MAJOR;
		version->minor = BASE_UK_VERSION_MINOR;
		break;
	}

	/* save the proposed version number for later use */
	err = kbase_file_set_api_version(kfile, version->major, version->minor);
	if (unlikely(err))
		return err;

	/* For backward compatibility, we may need to create the context before
	 * the flags have been set. Originally it was created on file open
	 * (with job submission disabled) but we don't support that usage.
	 */
	if (!mali_kbase_supports_system_monitor(kbase_file_get_api_version(kfile)))
		err = kbase_file_create_kctx(kfile, BASE_CONTEXT_SYSTEM_MONITOR_SUBMIT_DISABLED);

	return err;
}

static int kbase_api_handshake_dummy(struct kbase_file *kfile,
				     struct kbase_ioctl_version_check *version)
{
	CSTD_UNUSED(kfile);
	CSTD_UNUSED(version);

	return -EPERM;
}

static int
kbase_api_kinstr_prfcnt_enum_info(struct kbase_file *kfile,
				  struct kbase_ioctl_kinstr_prfcnt_enum_info *prfcnt_enum_info)
{
	return kbase_kinstr_prfcnt_enum_info(kfile->kbdev->kinstr_prfcnt_ctx, prfcnt_enum_info);
}

static int kbase_api_kinstr_prfcnt_setup(struct kbase_file *kfile,
					 union kbase_ioctl_kinstr_prfcnt_setup *prfcnt_setup)
{
	return kbase_kinstr_prfcnt_setup(kfile->kbdev->kinstr_prfcnt_ctx, prfcnt_setup);
}

static struct kbase_device *to_kbase_device(struct device *dev)
{
	return dev_get_drvdata(dev);
}

/**
 * get_irqs - Get interrupts information from the device tree.
 *
 * @kbdev: Kbase device.
 * @pdev:  Platform device of the kbase device
 *
 * Read interrupt number and flag for 'JOB', 'MMU' and 'GPU' interrupts
 * from the device tree and fill them into the struct of the kbase device.
 *
 * Return: 0 on successful reading of all the entries JOB, MMU and GPU interrupts.
 *         -EINVAL on failure for all other cases.
 *
 */
static int get_irqs(struct kbase_device *kbdev, struct platform_device *pdev)
{
	int i;
	static const char *const irq_names_caps[] = { "JOB", "MMU", "GPU" };

	for (i = 0; i < ARRAY_SIZE(irq_names_caps); i++) {
		struct irq_data *irqdata;
		int irq;
		/* We recommend using Upper case for the irq names in dts, but if
		* there are devices in the world using Lower case then we should
		* avoid breaking support for them. So try using names in Upper case
		* first then try using Lower case names. If both attempts fail then
		* we assume there is no IRQ resource specified for the GPU.
		*/
#if KERNEL_VERSION(5, 4, 0) <= LINUX_VERSION_CODE
		irq = platform_get_irq_byname_optional(pdev, irq_names_caps[i]);
#else
		irq = platform_get_irq_byname(pdev, irq_names_caps[i]);
#endif
		if (irq < 0) {
			static const char *const irq_names[] = { "job", "mmu", "gpu" };

			irq = platform_get_irq_byname(pdev, irq_names[i]);
		}

		if (irq < 0)
			return irq;
#if IS_ENABLED(CONFIG_MALI_XR_MDR)
		kbase_xr_mdr_system_error(kbdev, NULL, MODID_GPU_IRQ_FAULT, 0, 0);
#endif
		kbdev->irqs[i].irq = (u32)irq;
		irqdata = irq_get_irq_data((unsigned int)irq);
		if (likely(irqdata))
			kbdev->irqs[i].flags = irqd_get_trigger_type(irqdata);
		else
			return -EINVAL;

		kbdev->nr_irqs++;
	}

	return 0;
}

/**
 * get_irq_irqaw - Get interrupt information from the device tree.
 *
 * @kbdev: Kbase device.
 * @pdev:  Platform device of the kbase device
 *
 * Read interrupt number and flag for IRQAW interrupt from the device tree
 * and fill them into the struct of the kbase device.
 *
 * Return: 0 on success.
 */
static int get_irq_irqaw(struct kbase_device *kbdev, struct platform_device *pdev)
{
	int irq;
	struct irq_data *irqdata;

#if KERNEL_VERSION(5, 4, 0) <= LINUX_VERSION_CODE
	irq = platform_get_irq_byname_optional(pdev, "IRQAW");
#else
	irq = platform_get_irq_byname(pdev, "IRQAW");
#endif
	if (irq < 0) {
#if KERNEL_VERSION(5, 4, 0) <= LINUX_VERSION_CODE
		irq = platform_get_irq_byname_optional(pdev, "irqaw");
#else
		irq = platform_get_irq_byname(pdev, "irqaw");
#endif
	}

	if (irq < 0)
		return irq;

	kbdev->irqs[0].irq = (u32)irq;
	irqdata = irq_get_irq_data((unsigned int)irq);
	if (likely(irqdata)) {
		kbdev->irqs[0].flags = irqd_get_trigger_type(irqdata);
		kbdev->nr_irqs = 1;
	} else {
		return -EINVAL;
	}

	return 0;
}

int kbase_get_irqs(struct kbase_device *kbdev)
{
	int result;
	struct platform_device *pdev = to_platform_device(kbdev->dev);

	kbdev->nr_irqs = 0;

	/* First, check for IRQAW as an 'optional' IRQ (avoid kernel warnings
	 * if it doesn't exist)
	 */
	result = get_irq_irqaw(kbdev, pdev);
	if (!result)
		goto done;

	/* If IRQAW wasn't found, we must find GPU, JOB and MMU IRQ lines. */
	result = get_irqs(kbdev, pdev);
	if (!result)
		goto done;

	/* We didn't find GPU, JOB and IRQ lines either, so this is an error. */
	dev_err(kbdev->dev, "Failed to find interrupt resources");
	return result;
done:
	dev_dbg(kbdev->dev, "Successfully found %d interrupt resources\n", kbdev->nr_irqs);
	return 0;
}

/* Find a particular kbase device (as specified by minor number), or find the "first" device if -1 is specified */
struct kbase_device *kbase_find_device(int minor)
{
	struct kbase_device *kbdev = NULL;
	struct list_head *entry;
	const struct list_head *dev_list = kbase_device_get_list();

	list_for_each(entry, dev_list) {
		struct kbase_device *tmp;

		tmp = list_entry(entry, struct kbase_device, entry);
		if (tmp->mdev.minor == minor || minor == -1) {
			kbdev = tmp;
			get_device(kbdev->dev);
			break;
		}
	}
	kbase_device_put_list(dev_list);

	return kbdev;
}
EXPORT_SYMBOL(kbase_find_device);

void kbase_release_device(struct kbase_device *kbdev)
{
	put_device(kbdev->dev);
}
EXPORT_SYMBOL(kbase_release_device);

#if IS_ENABLED(CONFIG_DEBUG_FS)
static ssize_t write_ctx_infinite_cache(struct file *f, const char __user *ubuf, size_t size,
					loff_t *off)
{
	struct kbase_context *kctx = f->private_data;
	int err;
	bool value;

	CSTD_UNUSED(off);

	err = kstrtobool_from_user(ubuf, size, &value);
	if (err)
		return err;

	if (value)
		kbase_ctx_flag_set(kctx, KCTX_INFINITE_CACHE);
	else
		kbase_ctx_flag_clear(kctx, KCTX_INFINITE_CACHE);

	return (ssize_t)size;
}

static ssize_t read_ctx_infinite_cache(struct file *f, char __user *ubuf, size_t size, loff_t *off)
{
	struct kbase_context *kctx = f->private_data;
	char buf[32];
	size_t count;
	bool value;

	value = kbase_ctx_flag(kctx, KCTX_INFINITE_CACHE);

	count = (size_t)scnprintf(buf, sizeof(buf), "%s\n", value ? "Y" : "N");

	return simple_read_from_buffer(ubuf, size, off, buf, count);
}

static const struct file_operations kbase_infinite_cache_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.write = write_ctx_infinite_cache,
	.read = read_ctx_infinite_cache,
};

static ssize_t write_ctx_force_same_va(struct file *f, const char __user *ubuf, size_t size,
				       loff_t *off)
{
	struct kbase_context *kctx = f->private_data;
	int err;
	bool value;

	CSTD_UNUSED(off);

	err = kstrtobool_from_user(ubuf, size, &value);
	if (err)
		return err;

	if (value) {
#if defined(CONFIG_64BIT)
		/* 32-bit clients cannot force SAME_VA */
		if (kbase_ctx_flag(kctx, KCTX_COMPAT))
			return -EINVAL;
		kbase_ctx_flag_set(kctx, KCTX_FORCE_SAME_VA);
#else /* defined(CONFIG_64BIT) */
		/* 32-bit clients cannot force SAME_VA */
		return -EINVAL;
#endif /* defined(CONFIG_64BIT) */
	} else {
		kbase_ctx_flag_clear(kctx, KCTX_FORCE_SAME_VA);
	}

	return (ssize_t)size;
}

static ssize_t read_ctx_force_same_va(struct file *f, char __user *ubuf, size_t size, loff_t *off)
{
	struct kbase_context *kctx = f->private_data;
	char buf[32];
	size_t count;
	bool value;

	value = kbase_ctx_flag(kctx, KCTX_FORCE_SAME_VA);

	count = (size_t)scnprintf(buf, sizeof(buf), "%s\n", value ? "Y" : "N");

	return simple_read_from_buffer(ubuf, size, off, buf, count);
}

static const struct file_operations kbase_force_same_va_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.write = write_ctx_force_same_va,
	.read = read_ctx_force_same_va,
};
#endif /* CONFIG_DEBUG_FS */

static int kbase_file_create_kctx(struct kbase_file *const kfile,
				  base_context_create_flags const flags)
{
	struct kbase_device *kbdev = NULL;
	struct kbase_context *kctx = NULL;
#if IS_ENABLED(CONFIG_DEBUG_FS)
	char kctx_name[64];
#endif

	if (WARN_ON(!kfile))
		return -EINVAL;

	/* setup pending, try to signal that we'll do the setup,
	 * if setup was already in progress, err this call
	 */
	if (atomic_cmpxchg(&kfile->setup_state, KBASE_FILE_NEED_CTX, KBASE_FILE_CTX_IN_PROGRESS) !=
	    KBASE_FILE_NEED_CTX)
		return -EPERM;

	kbdev = kfile->kbdev;

	kctx = kbase_create_context(kbdev, in_compat_syscall(), flags, kfile->api_version,
				    kfile->filp);

	/* if bad flags, will stay stuck in setup mode */
	if (!kctx)
		return -ENOMEM;

	if (kbdev->infinite_cache_active_default)
		kbase_ctx_flag_set(kctx, KCTX_INFINITE_CACHE);

#if IS_ENABLED(CONFIG_DEBUG_FS)
	if (unlikely(!scnprintf(kctx_name, 64, "%d_%d", kctx->tgid, kctx->id)))
		return -ENOMEM;

	mutex_init(&kctx->mem_profile_lock);

	kctx->kctx_dentry = debugfs_create_dir(kctx_name, kbdev->debugfs_ctx_directory);

	if (IS_ERR_OR_NULL(kctx->kctx_dentry)) {
		/* we don't treat this as a fail - just warn about it */
		dev_warn(kbdev->dev, "couldn't create debugfs dir for kctx\n");
	} else {
		debugfs_create_file("infinite_cache", 0644, kctx->kctx_dentry, kctx,
				    &kbase_infinite_cache_fops);
		debugfs_create_file("force_same_va", 0600, kctx->kctx_dentry, kctx,
				    &kbase_force_same_va_fops);

		kbase_context_debugfs_init(kctx);
	}
#endif /* CONFIG_DEBUG_FS */

	mutex_init(&kctx->thread_ids_lock);
	kctx->nr_thread_ids = 0;
	kctx->sysfs_tgid_kobj = NULL;

	if (kbdev->sysfs_ctx_kobj) {
		struct kbase_sysfs_tgid_node *node = NULL, *tmp;
		char tgid_name[12];

		scnprintf(tgid_name, sizeof(tgid_name), "%d", kctx->tgid);

		mutex_lock(&kbdev->sysfs_tgid_lock);
		list_for_each_entry(tmp, &kbdev->sysfs_tgid_list, link) {
			if (tmp->tgid == kctx->tgid) {
				node = tmp;
				node->refcount++;
				break;
			}
		}
		if (!node) {
			node = kzalloc(sizeof(*node), GFP_KERNEL);
			if (node) {
				node->kobj = kobject_create_and_add(tgid_name,
								   kbdev->sysfs_ctx_kobj);
				if (node->kobj) {
					node->tgid = kctx->tgid;
					node->refcount = 1;
					list_add(&node->link, &kbdev->sysfs_tgid_list);
				} else {
					kfree(node);
					node = NULL;
				}
			}
		}
		mutex_unlock(&kbdev->sysfs_tgid_lock);

		if (node) {
			kctx->sysfs_tgid_kobj = node->kobj;

			scnprintf(kctx->sysfs_ctx_id_name,
				  sizeof(kctx->sysfs_ctx_id_name), "%d", kctx->id);
			sysfs_attr_init(&kctx->sysfs_ctx_id_attr.attr);
			kctx->sysfs_ctx_id_attr.attr.name = kctx->sysfs_ctx_id_name;
			kctx->sysfs_ctx_id_attr.attr.mode = 0444;
			kctx->sysfs_ctx_id_attr.show = kbase_sysfs_ctx_thread_ids_show;
			kctx->sysfs_ctx_id_attr.store = NULL;

			if (sysfs_create_file(kctx->sysfs_tgid_kobj,
					      &kctx->sysfs_ctx_id_attr.attr))
				dev_warn(kbdev->dev,
					 "couldn't create sysfs ctx id file\n");
		}
	}

	dev_dbg(kbdev->dev, "created base context\n");

	kfile->kctx = kctx;
	atomic_set(&kfile->setup_state, KBASE_FILE_COMPLETE);

	return 0;
}

static int kbase_open(struct inode *inode, struct file *filp)
{
	struct kbase_device *kbdev = NULL;
	struct kbase_file *kfile;
	int ret = 0;

	kbdev = kbase_find_device((int)iminor(inode));

	if (!kbdev)
		return -ENODEV;

#if (KERNEL_VERSION(6, 0, 0) > LINUX_VERSION_CODE)
	/* Set address space operations for page migration */
	kbase_mem_migrate_set_address_space_ops(kbdev, filp);
#endif

	/* Device-wide firmware load is moved here from probing to comply with
	 * Android GKI vendor guideline.
	 */
	ret = kbase_device_firmware_init_once(kbdev);
	if (ret)
		goto out;

	kfile = kbase_file_new(kbdev, filp);
	if (!kfile) {
		ret = -ENOMEM;
		goto out;
	}

	filp->private_data = kfile;
#if (KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE)
	filp->f_mode |= FMODE_UNSIGNED_OFFSET;
#endif

	return 0;

out:
	kbase_release_device(kbdev);
	return ret;
}

static int kbase_release(struct inode *inode, struct file *filp)
{
	struct kbase_file *const kfile = filp->private_data;

	CSTD_UNUSED(inode);

	kbase_file_delete(kfile);
	return 0;
}

static int kbase_api_set_flags(struct kbase_file *kfile, struct kbase_ioctl_set_flags *flags)
{
	int err = 0;
	unsigned long const api_version = kbase_file_get_api_version(kfile);
	struct kbase_context *kctx = NULL;

	/* Validate flags */
	if (flags->create_flags != (flags->create_flags & BASEP_CONTEXT_CREATE_KERNEL_FLAGS))
		return -EINVAL;

	/* For backward compatibility, the context may have been created before
	 * the flags were set.
	 */
	if (mali_kbase_supports_system_monitor(api_version)) {
		err = kbase_file_create_kctx(kfile, flags->create_flags);
	} else {
		/* If setup is incomplete (e.g. because the API version
		 * wasn't set) then we have to give up.
		 */
		kctx = kbase_file_get_kctx_if_setup_complete(kfile);
		if (unlikely(!kctx))
			return -EPERM;

		/* On CSF GPUs Job Manager interface isn't used to submit jobs
		 * (there are no job slots). So the legacy job manager path to
		 * submit jobs needs to remain disabled for CSF GPUs.
		 */
	}

	return err;
}

static int kbase_api_get_gpuprops(struct kbase_file *kfile,
				  struct kbase_ioctl_get_gpuprops *get_props)
{
	struct kbase_gpu_props *kprops = &kfile->kbdev->gpu_props;
	int err;

	if (get_props->flags != 0) {
		dev_err(kfile->kbdev->dev, "Unsupported flags to get_gpuprops");
		return -EINVAL;
	}

	if (get_props->size == 0)
		return (int)kprops->prop_buffer_size;
	if (get_props->size < kprops->prop_buffer_size)
		return -EINVAL;

	err = copy_to_user(u64_to_user_ptr(get_props->buffer), kprops->prop_buffer,
			   kprops->prop_buffer_size);
	if (err)
		return -EFAULT;
	return (int)kprops->prop_buffer_size;
}

static int kbase_api_mem_alloc_ex(struct kbase_context *kctx,
				  union kbase_ioctl_mem_alloc_ex *alloc_ex)
{
	struct kbase_va_region *reg;
	base_mem_alloc_flags flags = alloc_ex->in.flags;
	u64 gpu_va = 0;

	/* Calls to this function are inherently asynchronous, with respect to
	 * MMU operations.
	 */
	const enum kbase_caller_mmu_sync_info mmu_sync_info = CALLER_MMU_ASYNC;

	bool gpu_executable = (flags & BASE_MEM_PROT_GPU_EX) && kbase_has_exec_va_zone(kctx);
	bool fixed_or_fixable = (flags & (BASE_MEM_FIXED | BASE_MEM_FIXABLE));

	if (!kbase_mem_allow_alloc(kctx))
		return -EINVAL;

	if (!mali_kbase_supports_reject_alloc_mem_dont_need(kctx->api_version))
		flags &= ~BASE_MEM_DONT_NEED;

	if (flags & ~BASE_MEM_FLAGS_ALLOC_INPUT_MASK)
		return -EINVAL;

	if (flags & BASE_MEM_FLAGS_KERNEL_ONLY)
		return -ENOMEM;

	/* The fixed_address parameter must be either a non-zero, page-aligned
	 * value for FIXED allocations or zero for any other kind of allocation.
	 */
	if (flags & BASE_MEM_FIXED) {
		u64 aligned_fixed_address = alloc_ex->in.fixed_address & PAGE_MASK;

		if ((aligned_fixed_address == 0) ||
		    (aligned_fixed_address != alloc_ex->in.fixed_address))
			return -EINVAL;

		gpu_va = aligned_fixed_address;
	} else if (alloc_ex->in.fixed_address != 0) {
		return -EINVAL;
	}

	/* For 64-bit clients, force SAME_VA up to 2^(47)-1.
	 * For 32-bit clients, force SAME_VA up to 2^(32)-1.
	 *
	 * In both cases, the executable and fixed/fixable zones, and
	 * the executable+fixed/fixable zone, are all above this range.
	 */
	if ((!kbase_ctx_flag(kctx, KCTX_COMPAT)) && kbase_ctx_flag(kctx, KCTX_FORCE_SAME_VA)) {
		if (!gpu_executable && !fixed_or_fixable)
			flags |= BASE_MEM_SAME_VA;
	}

	/* If CSF event memory allocation, need to force certain flags.
	 * SAME_VA - GPU address needs to be used as a CPU address, explicit
	 * mmap has to be avoided.
	 * CACHED_CPU - Frequent access to the event memory by CPU.
	 * COHERENT_SYSTEM - No explicit cache maintenance around the access
	 * to event memory so need to leverage the coherency support.
	 */
	if (flags & BASE_MEM_CSF_EVENT) {
		/* We cannot honor this request */
		if (gpu_executable || fixed_or_fixable)
			return -ENOMEM;

		flags |= (BASE_MEM_SAME_VA | BASE_MEM_CACHED_CPU | BASE_MEM_COHERENT_SYSTEM);
	}

	reg = kbase_mem_alloc(kctx, alloc_ex->in.va_pages, alloc_ex->in.commit_pages,
			      alloc_ex->in.extension, &flags, &gpu_va, mmu_sync_info);

	if (!reg)
		return -ENOMEM;

	alloc_ex->out.flags = flags;
	alloc_ex->out.gpu_va = gpu_va;

	return 0;
}

static int kbase_api_mem_alloc(struct kbase_context *kctx, union kbase_ioctl_mem_alloc *alloc)
{
	int ret;
	union kbase_ioctl_mem_alloc_ex mem_alloc_ex = { { 0 } };

	mem_alloc_ex.in.va_pages = alloc->in.va_pages;
	mem_alloc_ex.in.commit_pages = alloc->in.commit_pages;
	mem_alloc_ex.in.extension = alloc->in.extension;
	mem_alloc_ex.in.flags = alloc->in.flags;
	mem_alloc_ex.in.fixed_address = 0;

	ret = kbase_api_mem_alloc_ex(kctx, &mem_alloc_ex);

	alloc->out.flags = mem_alloc_ex.out.flags;
	alloc->out.gpu_va = mem_alloc_ex.out.gpu_va;

	return ret;
}

static int kbase_api_mem_query(struct kbase_context *kctx, union kbase_ioctl_mem_query *query)
{
	return kbase_mem_query(kctx, query->in.gpu_addr, query->in.query, &query->out.value);
}

static int kbase_api_mem_free(struct kbase_context *kctx, struct kbase_ioctl_mem_free *free)
{
	return kbase_mem_free(kctx, free->gpu_addr);
}

static int kbase_api_get_cpu_gpu_timeinfo(struct kbase_context *kctx,
					  union kbase_ioctl_get_cpu_gpu_timeinfo *timeinfo)
{
	u32 flags = timeinfo->in.request_flags;
	struct timespec64 ts = { 0 };
	u64 timestamp = 0;
	u64 cycle_cnt = 0;

	kbase_pm_context_active(kctx->kbdev);

	kbase_backend_get_gpu_time(kctx->kbdev,
				   (flags & BASE_TIMEINFO_CYCLE_COUNTER_FLAG) ? &cycle_cnt : NULL,
				   (flags & BASE_TIMEINFO_TIMESTAMP_FLAG) ? &timestamp : NULL,
				   (flags & BASE_TIMEINFO_MONOTONIC_FLAG) ? &ts : NULL);

	if (flags & BASE_TIMEINFO_TIMESTAMP_FLAG)
		timeinfo->out.timestamp = timestamp;

	if (flags & BASE_TIMEINFO_CYCLE_COUNTER_FLAG)
		timeinfo->out.cycle_counter = cycle_cnt;

	if (flags & BASE_TIMEINFO_MONOTONIC_FLAG) {
		timeinfo->out.sec = (u64)ts.tv_sec;
		timeinfo->out.nsec = (u32)ts.tv_nsec;
	}

	kbase_pm_context_idle(kctx->kbdev);

	return 0;
}

static int kbase_api_get_ddk_version(struct kbase_context *kctx,
				     struct kbase_ioctl_get_ddk_version *version)
{
	int ret;
	int len = sizeof(KERNEL_SIDE_DDK_VERSION_STRING);

	CSTD_UNUSED(kctx);

	if (version->version_buffer == 0)
		return len;

	if (version->size < (u32)len)
		return -EOVERFLOW;

	ret = copy_to_user(u64_to_user_ptr(version->version_buffer), KERNEL_SIDE_DDK_VERSION_STRING,
			   sizeof(KERNEL_SIDE_DDK_VERSION_STRING));

	if (ret)
		return -EFAULT;

	return len;
}

static int kbase_api_mem_jit_init(struct kbase_context *kctx,
				  struct kbase_ioctl_mem_jit_init *jit_init)
{
	return kbase_region_tracker_init_jit(kctx, jit_init->va_pages, jit_init->max_allocations,
					     jit_init->trim_level, jit_init->group_id,
					     jit_init->phys_pages);
}

static int kbase_api_mem_exec_init(struct kbase_context *kctx,
				   struct kbase_ioctl_mem_exec_init *exec_init)
{
	return kbase_region_tracker_init_exec(kctx, exec_init->va_pages);
}

static int kbase_api_mem_sync(struct kbase_context *kctx, struct kbase_ioctl_mem_sync *sync)
{
	struct basep_syncset sset = { .gpu_va = sync->gpu_va,
				      .user_addr = sync->user_addr,
				      .size = sync->size,
				      .type = sync->type };

	return kbase_sync_now(kctx, &sset);
}

static int kbase_api_mem_find_cpu_offset(struct kbase_context *kctx,
					 union kbase_ioctl_mem_find_cpu_offset *find)
{
	return kbasep_find_enclosing_cpu_mapping_offset(kctx, find->in.cpu_addr, find->in.size,
							&find->out.offset);
}

static int
kbase_api_mem_find_gpu_start_and_offset(struct kbase_context *kctx,
					union kbase_ioctl_mem_find_gpu_start_and_offset *find)
{
	return kbasep_find_enclosing_gpu_mapping_start_and_offset(
		kctx, find->in.gpu_addr, find->in.size, &find->out.start, &find->out.offset);
}

static int kbase_api_get_context_id(struct kbase_context *kctx,
				    struct kbase_ioctl_get_context_id *info)
{
	info->id = kctx->id;

	return 0;
}

static int kbase_api_tlstream_acquire(struct kbase_context *kctx,
				      struct kbase_ioctl_tlstream_acquire *acquire)
{
	return kbase_timeline_io_acquire(kctx->kbdev, acquire->flags);
}

static int kbase_api_tlstream_flush(struct kbase_context *kctx)
{
	kbase_timeline_streams_flush(kctx->kbdev->timeline);

	return 0;
}

static int kbase_api_mem_commit(struct kbase_context *kctx, struct kbase_ioctl_mem_commit *commit)
{
	return kbase_mem_commit(kctx, commit->gpu_addr, commit->pages);
}

static int kbase_api_mem_alias(struct kbase_context *kctx, union kbase_ioctl_mem_alias *alias)
{
	struct base_mem_aliasing_info *ai;
	base_mem_alloc_flags flags;
	int err;
	size_t copy_size;

	if (alias->in.nents == 0 || alias->in.nents > BASE_MEM_ALIAS_MAX_ENTS) {
		err = -EINVAL;
		goto exit;
	}

	ai = vmalloc(sizeof(*ai) * alias->in.nents);
	if (!ai) {
		err = -ENOMEM;
		goto exit;
	}

	if (check_mul_overflow(sizeof(*ai), (size_t)alias->in.nents, &copy_size)) {
		err = -EINVAL;
		goto free_alloc;
	}

	err = copy_from_user(ai, u64_to_user_ptr(alias->in.aliasing_info), copy_size);
	if (err) {
		err = -EFAULT;
		goto free_alloc;
	}

	flags = alias->in.flags;
	if (flags & ~BASE_MEM_FLAGS_ALIAS_INPUT_MASK) {
		err = -EINVAL;
		goto free_alloc;
	}

	alias->out.gpu_va = kbase_mem_alias(kctx, &flags, alias->in.stride, alias->in.nents, ai,
					    &alias->out.va_pages);

	alias->out.flags = flags;
	if (alias->out.gpu_va == 0)
		err = -ENOMEM;
free_alloc:
	vfree(ai);
exit:
	return err;
}

static int kbase_api_mem_import(struct kbase_context *kctx, union kbase_ioctl_mem_import *import)
{
	int ret;
	base_mem_alloc_flags flags = import->in.flags;

	flags &= ~BASE_MEM_DONT_NEED;

	if (flags & ~BASE_MEM_FLAGS_IMPORT_INPUT_MASK)
		return -ENOMEM;

	ret = kbase_mem_import(kctx, import->in.type, u64_to_user_ptr(import->in.phandle),
			       import->in.padding, &import->out.gpu_va, &import->out.va_pages,
			       &flags);

	import->out.flags = flags;

	return ret;
}

static int kbase_api_mem_flags_change(struct kbase_context *kctx,
				      struct kbase_ioctl_mem_flags_change *change)
{
	if (change->flags & BASE_MEM_FLAGS_KERNEL_ONLY)
		return -ENOMEM;

	return kbase_mem_flags_change(kctx, change->gpu_va, change->flags, change->mask);
}

static int kbase_api_stream_create(struct kbase_context *kctx,
				   struct kbase_ioctl_stream_create *stream)
{
#if IS_ENABLED(CONFIG_SYNC_FILE)
	int fd, ret;

	CSTD_UNUSED(kctx);

	/* Name must be NULL-terminated and padded with NULLs, so check last
	 * character is NULL
	 */
	if (stream->name[sizeof(stream->name) - 1] != 0)
		return -EINVAL;

	ret = kbase_sync_fence_stream_create(stream->name, &fd);

	if (ret)
		return ret;
	return fd;
#else
	CSTD_UNUSED(kctx);
	CSTD_UNUSED(stream);

	return -ENOENT;
#endif
}

static int kbase_api_fence_validate(struct kbase_context *kctx,
				    struct kbase_ioctl_fence_validate *validate)
{
	CSTD_UNUSED(kctx);
#if IS_ENABLED(CONFIG_SYNC_FILE)
	return kbase_sync_fence_validate(validate->fd);
#else
	return -ENOENT;
#endif
}

static int kbase_api_mem_profile_add(struct kbase_context *kctx,
				     struct kbase_ioctl_mem_profile_add *data)
{
	char *buf;
	int err;

	if (data->len > KBASE_MEM_PROFILE_MAX_BUF_SIZE) {
		dev_err(kctx->kbdev->dev, "mem_profile_add: buffer too big");
		return -EINVAL;
	}

	if (!data->len) {
		dev_err(kctx->kbdev->dev, "mem_profile_add: buffer size is 0");
		/* Should return -EINVAL, but returning -ENOMEM for backwards compat */
		return -ENOMEM;
	}

	buf = kmalloc(data->len, GFP_KERNEL);
	if (!buf)
		return -ENOMEM;

	err = copy_from_user(buf, u64_to_user_ptr(data->buffer), data->len);
	if (err) {
		kfree(buf);
		return -EFAULT;
	}

	return kbasep_mem_profile_debugfs_insert(kctx, buf, data->len);
}

static int kbase_api_sticky_resource_map(struct kbase_context *kctx,
					 struct kbase_ioctl_sticky_resource_map *map)
{
	int ret;
	u64 i;
	u64 gpu_addr[BASE_EXT_RES_COUNT_MAX];
	size_t copy_size = 0;

	if (!map->count || map->count > BASE_EXT_RES_COUNT_MAX)
		return -EOVERFLOW;

	if (check_mul_overflow(sizeof(u64), (size_t)map->count, &copy_size))
		return -EINVAL;

	ret = copy_from_user(gpu_addr, u64_to_user_ptr(map->address), copy_size);

	if (ret != 0)
		return -EFAULT;

	down_read(kbase_mem_get_process_mmap_lock());
	kbase_gpu_vm_lock_with_pmode_sync(kctx);

	for (i = 0; i < map->count; i++) {
		if (!kbase_sticky_resource_acquire(kctx, gpu_addr[i], current->mm)) {
			/* Invalid resource */
			ret = -EINVAL;
			break;
		}
	}

	if (ret != 0) {
		while (i > 0) {
			i--;
			kbase_sticky_resource_release_force(kctx, NULL, gpu_addr[i]);
		}
	}

	kbase_gpu_vm_unlock_with_pmode_sync(kctx);
	up_read(kbase_mem_get_process_mmap_lock());

	return ret;
}

static int kbase_api_sticky_resource_unmap(struct kbase_context *kctx,
					   struct kbase_ioctl_sticky_resource_unmap *unmap)
{
	int ret;
	u64 i;
	u64 gpu_addr[BASE_EXT_RES_COUNT_MAX];
	size_t copy_size = 0;

	if (!unmap->count || unmap->count > BASE_EXT_RES_COUNT_MAX)
		return -EOVERFLOW;

	if (check_mul_overflow(sizeof(u64), (size_t)unmap->count, &copy_size))
		return -EINVAL;

	ret = copy_from_user(gpu_addr, u64_to_user_ptr(unmap->address), copy_size);

	if (ret != 0)
		return -EFAULT;

	kbase_gpu_vm_lock_with_pmode_sync(kctx);

	for (i = 0; i < unmap->count; i++) {
		if (!kbase_sticky_resource_release_force(kctx, NULL, gpu_addr[i])) {
			/* Invalid resource, but we keep going anyway */
			ret = -EINVAL;
		}
	}

	kbase_gpu_vm_unlock_with_pmode_sync(kctx);

	return ret;
}

#if MALI_UNIT_TEST

static int kbase_api_tlstream_stats(struct kbase_context *kctx,
				    struct kbase_ioctl_tlstream_stats *stats)
{
	kbase_timeline_stats(kctx->kbdev->timeline, &stats->bytes_collected,
			     &stats->bytes_generated);

	return 0;
}
#endif /* MALI_UNIT_TEST */

static int kbasep_cs_event_signal(struct kbase_context *kctx)
{
#if IS_ENABLED(CONFIG_MALI_XR_SHOW_TRACE)
	GPU_ATRACE_FUNC_BEGIN();
#endif
	kbase_csf_event_signal_notify_gpu(kctx);
#if IS_ENABLED(CONFIG_MALI_XR_SHOW_TRACE)
	GPU_ATRACE_FUNC_END();
#endif
	return 0;
}

static int kbasep_cs_queue_register(struct kbase_context *kctx,
				    struct kbase_ioctl_cs_queue_register *reg)
{
	kctx->jit_group_id = BASE_MEM_GROUP_DEFAULT;

	return kbase_csf_queue_register(kctx, reg);
}

static int kbasep_cs_queue_register_ex(struct kbase_context *kctx,
				       struct kbase_ioctl_cs_queue_register_ex *reg)
{
	kctx->jit_group_id = BASE_MEM_GROUP_DEFAULT;

	return kbase_csf_queue_register_ex(kctx, reg);
}

static int kbasep_cs_queue_terminate(struct kbase_context *kctx,
				     struct kbase_ioctl_cs_queue_terminate *term)
{
	kbase_csf_queue_terminate(kctx, term);

	return 0;
}

static int kbasep_cs_queue_bind(struct kbase_context *kctx, union kbase_ioctl_cs_queue_bind *bind)
{
	return kbase_csf_queue_bind(kctx, bind);
}

static int kbasep_cs_queue_kick(struct kbase_context *kctx, struct kbase_ioctl_cs_queue_kick *kick)
{
	return kbase_csf_queue_kick(kctx, kick);
}

static int kbasep_queue_group_clear_faults(struct kbase_context *kctx,
					   struct kbase_ioctl_queue_group_clear_faults *faults)
{
	return kbase_csf_queue_group_clear_faults(kctx, faults);
}

static int kbasep_cs_queue_group_create_1_6(struct kbase_context *kctx,
					    union kbase_ioctl_cs_queue_group_create_1_6 *create)
{
	int ret;
	union kbase_ioctl_cs_queue_group_create
		new_create = { .in = {
				       .tiler_mask = create->in.tiler_mask,
				       .fragment_mask = create->in.fragment_mask,
				       .compute_mask = create->in.compute_mask,
				       .cs_min = create->in.cs_min,
				       .priority = create->in.priority,
				       .tiler_max = create->in.tiler_max,
				       .fragment_max = create->in.fragment_max,
				       .compute_max = create->in.compute_max,
			       } };

	ret = kbase_csf_queue_group_create(kctx, &new_create);
	create->out.group_handle = new_create.out.group_handle;
	create->out.group_uid = new_create.out.group_uid;

	return ret;
}

static int kbasep_cs_queue_group_create_1_18(struct kbase_context *kctx,
					     union kbase_ioctl_cs_queue_group_create_1_18 *create)
{
	int ret;
	union kbase_ioctl_cs_queue_group_create
		new_create = { .in = {
				       .tiler_mask = create->in.tiler_mask,
				       .fragment_mask = create->in.fragment_mask,
				       .compute_mask = create->in.compute_mask,
				       .cs_min = create->in.cs_min,
				       .priority = create->in.priority,
				       .tiler_max = create->in.tiler_max,
				       .fragment_max = create->in.fragment_max,
				       .compute_max = create->in.compute_max,
				       .csi_handlers = create->in.csi_handlers,
				       .dvs_buf = create->in.dvs_buf,
			       } };

	ret = kbase_csf_queue_group_create(kctx, &new_create);
	create->out.group_handle = new_create.out.group_handle;
	create->out.group_uid = new_create.out.group_uid;

	return ret;
}

static int kbasep_cs_queue_group_create_1_35(struct kbase_context *kctx,
					     union kbase_ioctl_cs_queue_group_create_1_35 *create)
{
	int ret;
	union kbase_ioctl_cs_queue_group_create
		new_create = { .in = {
				       .tiler_mask = create->in.tiler_mask,
				       .fragment_mask = create->in.fragment_mask,
				       .compute_mask = create->in.compute_mask,
				       .cs_min = create->in.cs_min,
				       .priority = create->in.priority,
				       .tiler_max = create->in.tiler_max,
				       .fragment_max = create->in.fragment_max,
				       .compute_max = create->in.compute_max,
				       .csi_handlers = create->in.csi_handlers,
				       .dvs_buf = create->in.dvs_buf,
				       .neural_mask = create->in.neural_mask,
				       .comp_pri_threshold = create->in.comp_pri_threshold,
				       .comp_pri_ratio = create->in.comp_pri_ratio,
			       } };

	ret = kbase_csf_queue_group_create(kctx, &new_create);
	create->out.group_handle = new_create.out.group_handle;
	create->out.group_uid = new_create.out.group_uid;

	return ret;
}

static int kbasep_cs_queue_group_create(struct kbase_context *kctx,
					union kbase_ioctl_cs_queue_group_create *create)
{
	return kbase_csf_queue_group_create(kctx, create);
}

static int kbasep_cs_queue_group_terminate(struct kbase_context *kctx,
					   struct kbase_ioctl_cs_queue_group_term *term)
{
	kbase_csf_queue_group_terminate(kctx, term->group_handle);

	return 0;
}

static int kbasep_kcpu_queue_new(struct kbase_context *kctx, struct kbase_ioctl_kcpu_queue_new *new)
{
	return kbase_csf_kcpu_queue_new(kctx, new);
}

static int kbasep_kcpu_queue_delete(struct kbase_context *kctx,
				    struct kbase_ioctl_kcpu_queue_delete *delete)
{
	return kbase_csf_kcpu_queue_delete(kctx, delete);
}

static int kbasep_kcpu_queue_enqueue(struct kbase_context *kctx,
				     struct kbase_ioctl_kcpu_queue_enqueue *enqueue)
{
	return kbase_csf_kcpu_queue_enqueue(kctx, enqueue);
}

static int kbasep_cs_tiler_heap_init(struct kbase_context *kctx,
				     union kbase_ioctl_cs_tiler_heap_init *heap_init)
{
	if (heap_init->in.group_id >= MEMORY_GROUP_MANAGER_NR_GROUPS)
		return -EINVAL;

	kctx->jit_group_id = heap_init->in.group_id;

	return kbase_csf_tiler_heap_init(kctx, heap_init->in.chunk_size,
					 heap_init->in.initial_chunks, heap_init->in.max_chunks,
					 heap_init->in.target_in_flight, heap_init->in.buf_desc_va,
					 &heap_init->out.gpu_heap_va,
					 &heap_init->out.first_chunk_va);
}

static int kbasep_cs_tiler_heap_init_1_13(struct kbase_context *kctx,
					  union kbase_ioctl_cs_tiler_heap_init_1_13 *heap_init)
{
	if (heap_init->in.group_id >= MEMORY_GROUP_MANAGER_NR_GROUPS)
		return -EINVAL;

	kctx->jit_group_id = heap_init->in.group_id;

	return kbase_csf_tiler_heap_init(kctx, heap_init->in.chunk_size,
					 heap_init->in.initial_chunks, heap_init->in.max_chunks,
					 heap_init->in.target_in_flight, 0,
					 &heap_init->out.gpu_heap_va,
					 &heap_init->out.first_chunk_va);
}

static int kbasep_cs_tiler_heap_term(struct kbase_context *kctx,
				     struct kbase_ioctl_cs_tiler_heap_term *heap_term)
{
	return kbase_csf_tiler_heap_term(kctx, heap_term->gpu_heap_va);
}

static int kbasep_cs_tiler_heap_size(struct kbase_context *kctx,
				     union kbase_ioctl_cs_tiler_heap_size *heap_size)
{
	return kbase_csf_tiler_heap_size(kctx, heap_size->in.heap_ptr, &heap_size->out.size,
					 &heap_size->out.peak_size);
}

static int kbase_ioctl_cs_get_glb_iface(struct kbase_context *kctx,
					union kbase_ioctl_cs_get_glb_iface *param)
{
	struct basep_cs_stream_control *stream_data = NULL;
	struct basep_cs_group_control *group_data = NULL;
	void __user *user_groups, *user_streams;
	int err = 0;
	u32 const max_group_num = param->in.max_group_num;
	u32 const max_total_stream_num = param->in.max_total_stream_num;
	size_t copy_size;

	if (max_group_num > BASEP_QUEUE_GROUP_MAX)
		return -EINVAL;

	if (max_total_stream_num > BASEP_QUEUE_GROUP_MAX * BASEP_GPU_QUEUE_PER_QUEUE_GROUP_MAX)
		return -EINVAL;

	user_groups = u64_to_user_ptr(param->in.groups_ptr);
	user_streams = u64_to_user_ptr(param->in.streams_ptr);

	if (max_group_num > 0) {
		if (!user_groups)
			err = -EINVAL;
		else {
			group_data = kcalloc(max_group_num, sizeof(*group_data), GFP_KERNEL);
			if (!group_data)
				err = -ENOMEM;
		}
	}

	if (max_total_stream_num > 0) {
		if (!user_streams)
			err = -EINVAL;
		else {
			stream_data =
				kcalloc(max_total_stream_num, sizeof(*stream_data), GFP_KERNEL);
			if (!stream_data)
				err = -ENOMEM;
		}
	}

	if (!err) {
		param->out.total_stream_num = kbase_csf_firmware_get_glb_iface(
			kctx->kbdev, group_data, max_group_num, stream_data, max_total_stream_num,
			&param->out.glb_version, &param->out.features, &param->out.group_num,
			&param->out.prfcnt_size, &param->out.instr_features);
	}

	if (!err && group_data) {
		if (check_mul_overflow((size_t)(MIN(max_group_num, param->out.group_num)),
				       sizeof(*group_data), &copy_size))
			err = -EINVAL;

		if (copy_to_user(user_groups, group_data, copy_size))
			err = -EFAULT;
	}

	kfree(group_data);

	if (!err && stream_data) {
		if (check_mul_overflow(
			    (size_t)(MIN(max_total_stream_num, param->out.total_stream_num)),
			    sizeof(*stream_data), &copy_size))
			err = -EINVAL;

		if (copy_to_user(user_streams, stream_data, copy_size))
			err = -EFAULT;
	}

	kfree(stream_data);

	return err;
}

static int kbasep_ioctl_cs_cpu_queue_dump(struct kbase_context *kctx,
					  struct kbase_ioctl_cs_cpu_queue_info *cpu_queue_info)
{
	return kbase_csf_cpu_queue_dump_buffer(kctx, cpu_queue_info->buffer, cpu_queue_info->size);
}

static int kbase_ioctl_read_user_page(struct kbase_context *kctx,
				      union kbase_ioctl_read_user_page *user_page)
{
	struct kbase_device *kbdev = kctx->kbdev;
	unsigned long flags;

	/* As of now, only LATEST_FLUSH is supported */
	if (unlikely(user_page->in.offset != LATEST_FLUSH))
		return -EINVAL;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);
	if (!kbase_io_has_gpu(kbdev))
		user_page->out.val_lo = POWER_DOWN_LATEST_FLUSH_VALUE;
	else
		user_page->out.val_lo = kbase_reg_read32(kbdev, USER_ENUM(LATEST_FLUSH));
	user_page->out.val_hi = 0;
	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	return 0;
}

static int
kbasep_ioctl_context_priority_check(struct kbase_context *kctx,
				    struct kbase_ioctl_context_priority_check *priority_check)
{
	priority_check->priority = kbase_csf_priority_check(kctx->kbdev, priority_check->priority);
	return 0;
}

static ssize_t kbase_sysfs_ctx_thread_ids_show(struct kobject *kobj,
					       struct kobj_attribute *attr,
					       char *buf)
{
	struct kbase_context *kctx = container_of(attr, struct kbase_context,
						  sysfs_ctx_id_attr);
	ssize_t len = 0;
	u8 i;

	mutex_lock(&kctx->thread_ids_lock);
	for (i = 0; i < kctx->nr_thread_ids; i++)
		len += scnprintf(buf + len, PAGE_SIZE - len, "%d\n",
				 kctx->thread_ids[i]);
	mutex_unlock(&kctx->thread_ids_lock);

	return len;
}

static int kbase_api_set_thread_id(struct kbase_context *kctx,
				   struct kbase_ioctl_set_thread_id *param)
{
	int ret = 0;

	mutex_lock(&kctx->thread_ids_lock);
	if (kctx->nr_thread_ids >= KCTX_MAX_THREAD_IDS) {
		ret = -ENOSPC;
	} else {
		kctx->thread_ids[kctx->nr_thread_ids] = (pid_t)param->thread_id;
		kctx->nr_thread_ids++;
	}
	mutex_unlock(&kctx->thread_ids_lock);

	return ret;
}

#define check_padding_KBASE_IOCTL_SET_THREAD_ID(p) \
	(((p)->padding != 0) ? -EINVAL : 0)

static long kbase_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	struct kbase_file *const kfile = filp->private_data;
	struct kbase_context *kctx = NULL;
	struct kbase_device *kbdev = kfile->kbdev;
	void __user *uarg = (void __user *)arg;

	/* Only these ioctls are available until setup is complete */
	switch (cmd) {
	case KBASE_IOCTL_VERSION_CHECK:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_VERSION_CHECK, kbase_api_handshake,
					 struct kbase_ioctl_version_check, kfile);
		break;

	case KBASE_IOCTL_VERSION_CHECK_RESERVED:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_VERSION_CHECK_RESERVED,
					 kbase_api_handshake_dummy,
					 struct kbase_ioctl_version_check, kfile);
		break;

	case KBASE_IOCTL_SET_FLAGS:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_SET_FLAGS, kbase_api_set_flags,
				      struct kbase_ioctl_set_flags, kfile);
		break;

	case KBASE_IOCTL_KINSTR_PRFCNT_ENUM_INFO:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_KINSTR_PRFCNT_ENUM_INFO,
					 kbase_api_kinstr_prfcnt_enum_info,
					 struct kbase_ioctl_kinstr_prfcnt_enum_info, kfile);
		break;

	case KBASE_IOCTL_KINSTR_PRFCNT_SETUP:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_KINSTR_PRFCNT_SETUP,
					 kbase_api_kinstr_prfcnt_setup,
					 union kbase_ioctl_kinstr_prfcnt_setup, kfile);
		break;
	case KBASE_IOCTL_GET_GPUPROPS:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_GET_GPUPROPS, kbase_api_get_gpuprops,
				      struct kbase_ioctl_get_gpuprops, kfile);
		break;
	}

	kctx = kbase_file_get_kctx_if_setup_complete(kfile);
	if (unlikely(!kctx))
		return -EPERM;

	/* Normal ioctls */
	switch (cmd) {
	case KBASE_IOCTL_MEM_ALLOC:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_MEM_ALLOC, kbase_api_mem_alloc,
					 union kbase_ioctl_mem_alloc, kctx);
		break;
	case KBASE_IOCTL_MEM_ALLOC_EX:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_MEM_ALLOC_EX, kbase_api_mem_alloc_ex,
					 union kbase_ioctl_mem_alloc_ex, kctx);
		break;
	case KBASE_IOCTL_MEM_QUERY:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_MEM_QUERY, kbase_api_mem_query,
					 union kbase_ioctl_mem_query, kctx);
		break;
	case KBASE_IOCTL_MEM_FREE:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_MEM_FREE, kbase_api_mem_free,
				      struct kbase_ioctl_mem_free, kctx);
		break;
	case KBASE_IOCTL_GET_DDK_VERSION:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_GET_DDK_VERSION, kbase_api_get_ddk_version,
				      struct kbase_ioctl_get_ddk_version, kctx);
		break;
	case KBASE_IOCTL_MEM_JIT_INIT:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_MEM_JIT_INIT, kbase_api_mem_jit_init,
				      struct kbase_ioctl_mem_jit_init, kctx);
		break;
	case KBASE_IOCTL_MEM_EXEC_INIT:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_MEM_EXEC_INIT, kbase_api_mem_exec_init,
				      struct kbase_ioctl_mem_exec_init, kctx);
		break;
	case KBASE_IOCTL_MEM_SYNC:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_MEM_SYNC, kbase_api_mem_sync,
				      struct kbase_ioctl_mem_sync, kctx);
		break;
	case KBASE_IOCTL_MEM_FIND_CPU_OFFSET:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_MEM_FIND_CPU_OFFSET,
					 kbase_api_mem_find_cpu_offset,
					 union kbase_ioctl_mem_find_cpu_offset, kctx);
		break;
	case KBASE_IOCTL_MEM_FIND_GPU_START_AND_OFFSET:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_MEM_FIND_GPU_START_AND_OFFSET,
					 kbase_api_mem_find_gpu_start_and_offset,
					 union kbase_ioctl_mem_find_gpu_start_and_offset, kctx);
		break;
	case KBASE_IOCTL_GET_CONTEXT_ID:
		KBASE_HANDLE_IOCTL_OUT(KBASE_IOCTL_GET_CONTEXT_ID, kbase_api_get_context_id,
				       struct kbase_ioctl_get_context_id, kctx);
		break;
	case KBASE_IOCTL_TLSTREAM_ACQUIRE:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_TLSTREAM_ACQUIRE, kbase_api_tlstream_acquire,
				      struct kbase_ioctl_tlstream_acquire, kctx);
		break;
	case KBASE_IOCTL_TLSTREAM_FLUSH:
		KBASE_HANDLE_IOCTL(KBASE_IOCTL_TLSTREAM_FLUSH, kbase_api_tlstream_flush, kctx);
		break;
	case KBASE_IOCTL_MEM_COMMIT:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_MEM_COMMIT, kbase_api_mem_commit,
				      struct kbase_ioctl_mem_commit, kctx);
		break;
	case KBASE_IOCTL_MEM_ALIAS:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_MEM_ALIAS, kbase_api_mem_alias,
					 union kbase_ioctl_mem_alias, kctx);
		break;
	case KBASE_IOCTL_MEM_IMPORT:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_MEM_IMPORT, kbase_api_mem_import,
					 union kbase_ioctl_mem_import, kctx);
		break;
	case KBASE_IOCTL_MEM_FLAGS_CHANGE:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_MEM_FLAGS_CHANGE, kbase_api_mem_flags_change,
				      struct kbase_ioctl_mem_flags_change, kctx);
		break;
	case KBASE_IOCTL_STREAM_CREATE:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_STREAM_CREATE, kbase_api_stream_create,
				      struct kbase_ioctl_stream_create, kctx);
		break;
	case KBASE_IOCTL_FENCE_VALIDATE:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_FENCE_VALIDATE, kbase_api_fence_validate,
				      struct kbase_ioctl_fence_validate, kctx);
		break;
	case KBASE_IOCTL_MEM_PROFILE_ADD:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_MEM_PROFILE_ADD, kbase_api_mem_profile_add,
				      struct kbase_ioctl_mem_profile_add, kctx);
		break;

	case KBASE_IOCTL_STICKY_RESOURCE_MAP:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_STICKY_RESOURCE_MAP,
				      kbase_api_sticky_resource_map,
				      struct kbase_ioctl_sticky_resource_map, kctx);
		break;
	case KBASE_IOCTL_STICKY_RESOURCE_UNMAP:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_STICKY_RESOURCE_UNMAP,
				      kbase_api_sticky_resource_unmap,
				      struct kbase_ioctl_sticky_resource_unmap, kctx);
		break;

		/* Instrumentation. */
	case KBASE_IOCTL_GET_CPU_GPU_TIMEINFO:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_GET_CPU_GPU_TIMEINFO,
					 kbase_api_get_cpu_gpu_timeinfo,
					 union kbase_ioctl_get_cpu_gpu_timeinfo, kctx);
		break;
	case KBASE_IOCTL_CS_EVENT_SIGNAL:
		KBASE_HANDLE_IOCTL(KBASE_IOCTL_CS_EVENT_SIGNAL, kbasep_cs_event_signal, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_REGISTER:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_CS_QUEUE_REGISTER, kbasep_cs_queue_register,
				      struct kbase_ioctl_cs_queue_register, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_REGISTER_EX:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_CS_QUEUE_REGISTER_EX, kbasep_cs_queue_register_ex,
				      struct kbase_ioctl_cs_queue_register_ex, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_TERMINATE:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_CS_QUEUE_TERMINATE, kbasep_cs_queue_terminate,
				      struct kbase_ioctl_cs_queue_terminate, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_BIND:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CS_QUEUE_BIND, kbasep_cs_queue_bind,
					 union kbase_ioctl_cs_queue_bind, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_KICK:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_CS_QUEUE_KICK, kbasep_cs_queue_kick,
				      struct kbase_ioctl_cs_queue_kick, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_GROUP_CREATE_1_6:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CS_QUEUE_GROUP_CREATE_1_6,
					 kbasep_cs_queue_group_create_1_6,
					 union kbase_ioctl_cs_queue_group_create_1_6, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_GROUP_CREATE_1_18:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CS_QUEUE_GROUP_CREATE_1_18,
					 kbasep_cs_queue_group_create_1_18,
					 union kbase_ioctl_cs_queue_group_create_1_18, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_GROUP_CREATE_1_35:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CS_QUEUE_GROUP_CREATE_1_35,
					 kbasep_cs_queue_group_create_1_35,
					 union kbase_ioctl_cs_queue_group_create_1_35, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_GROUP_CREATE:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CS_QUEUE_GROUP_CREATE,
					 kbasep_cs_queue_group_create,
					 union kbase_ioctl_cs_queue_group_create, kctx);
		break;
	case KBASE_IOCTL_CS_QUEUE_GROUP_TERMINATE:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_CS_QUEUE_GROUP_TERMINATE,
				      kbasep_cs_queue_group_terminate,
				      struct kbase_ioctl_cs_queue_group_term, kctx);
		break;
	case KBASE_IOCTL_KCPU_QUEUE_CREATE:
		KBASE_HANDLE_IOCTL_OUT(KBASE_IOCTL_KCPU_QUEUE_CREATE, kbasep_kcpu_queue_new,
				       struct kbase_ioctl_kcpu_queue_new, kctx);
		break;
	case KBASE_IOCTL_KCPU_QUEUE_DELETE:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_KCPU_QUEUE_DELETE, kbasep_kcpu_queue_delete,
				      struct kbase_ioctl_kcpu_queue_delete, kctx);
		break;
	case KBASE_IOCTL_KCPU_QUEUE_ENQUEUE:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_KCPU_QUEUE_ENQUEUE, kbasep_kcpu_queue_enqueue,
				      struct kbase_ioctl_kcpu_queue_enqueue, kctx);
		break;
	case KBASE_IOCTL_QUEUE_GROUP_CLEAR_FAULTS:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_QUEUE_GROUP_CLEAR_FAULTS,
				      kbasep_queue_group_clear_faults,
				      struct kbase_ioctl_queue_group_clear_faults, kctx);
		break;
	case KBASE_IOCTL_CS_TILER_HEAP_INIT:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CS_TILER_HEAP_INIT, kbasep_cs_tiler_heap_init,
					 union kbase_ioctl_cs_tiler_heap_init, kctx);
		break;
	case KBASE_IOCTL_CS_TILER_HEAP_INIT_1_13:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CS_TILER_HEAP_INIT_1_13,
					 kbasep_cs_tiler_heap_init_1_13,
					 union kbase_ioctl_cs_tiler_heap_init_1_13, kctx);
		break;
	case KBASE_IOCTL_CS_TILER_HEAP_SIZE:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CS_TILER_HEAP_SIZE, kbasep_cs_tiler_heap_size,
					 union kbase_ioctl_cs_tiler_heap_size, kctx);
		break;
	case KBASE_IOCTL_CS_TILER_HEAP_TERM:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_CS_TILER_HEAP_TERM, kbasep_cs_tiler_heap_term,
				      struct kbase_ioctl_cs_tiler_heap_term, kctx);
		break;
	case KBASE_IOCTL_CS_GET_GLB_IFACE:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CS_GET_GLB_IFACE, kbase_ioctl_cs_get_glb_iface,
					 union kbase_ioctl_cs_get_glb_iface, kctx);
		break;
	case KBASE_IOCTL_CS_CPU_QUEUE_DUMP:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_CS_CPU_QUEUE_DUMP, kbasep_ioctl_cs_cpu_queue_dump,
				      struct kbase_ioctl_cs_cpu_queue_info, kctx);
		break;
	/* This IOCTL will be kept for backward compatibility */
	case KBASE_IOCTL_READ_USER_PAGE:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_READ_USER_PAGE, kbase_ioctl_read_user_page,
					 union kbase_ioctl_read_user_page, kctx);
		break;
#if MALI_UNIT_TEST
	case KBASE_IOCTL_TLSTREAM_STATS:
		KBASE_HANDLE_IOCTL_OUT(KBASE_IOCTL_TLSTREAM_STATS, kbase_api_tlstream_stats,
				       struct kbase_ioctl_tlstream_stats, kctx);
		break;
#endif /* MALI_UNIT_TEST */
	case KBASE_IOCTL_CONTEXT_PRIORITY_CHECK:
		KBASE_HANDLE_IOCTL_INOUT(KBASE_IOCTL_CONTEXT_PRIORITY_CHECK,
					 kbasep_ioctl_context_priority_check,
					 struct kbase_ioctl_context_priority_check, kctx);
		break;
	case KBASE_IOCTL_SET_THREAD_ID:
		KBASE_HANDLE_IOCTL_IN(KBASE_IOCTL_SET_THREAD_ID, kbase_api_set_thread_id,
				      struct kbase_ioctl_set_thread_id, kctx);
		break;
	}

	dev_warn(kbdev->dev, "Unknown ioctl 0x%x nr:%d", cmd, _IOC_NR(cmd));

	return -ENOIOCTLCMD;
}

static ssize_t kbase_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	struct kbase_file *const kfile = filp->private_data;
	struct kbase_context *const kctx = kbase_file_get_kctx_if_setup_complete(kfile);
	struct base_csf_notification event_data = { .type = BASE_CSF_NOTIFICATION_EVENT };
	const size_t data_size = sizeof(event_data);
	bool read_event = false, read_error = false;

	CSTD_UNUSED(f_pos);

	if (unlikely(!kctx))
		return -EPERM;

	if (count < data_size)
		return -ENOBUFS;

	if (atomic_read(&kctx->event_count))
		read_event = true;
	else
		read_error = kbase_csf_event_read_error(kctx, &event_data);

	if (!read_event && !read_error) {
		bool dump = kbase_csf_cpu_queue_read_dump_req(kctx, &event_data);
		/* This condition is not treated as an error.
		 * It is possible that event handling thread was woken up due
		 * to a fault/error that occurred for a queue group, but before
		 * the corresponding fault data was read by the thread the
		 * queue group was already terminated by the userspace.
		 */
		if (!dump)
			dev_dbg(kctx->kbdev->dev, "Neither event nor error signaled");
	}

	if (copy_to_user(buf, &event_data, data_size) != 0) {
		dev_warn(kctx->kbdev->dev, "Failed to copy data\n");
		return -EFAULT;
	}

	if (read_event)
		atomic_set(&kctx->event_count, 0);

	return data_size;
}

static __poll_t kbase_poll(struct file *filp, poll_table *wait)
{
	struct kbase_file *const kfile = filp->private_data;
	struct kbase_context *const kctx = kbase_file_get_kctx_if_setup_complete(kfile);

	if (unlikely(!kctx)) {
#if (KERNEL_VERSION(4, 19, 0) > LINUX_VERSION_CODE)
		return POLLERR;
#else
		return EPOLLERR;
#endif
	}

	poll_wait(filp, &kctx->event_queue, wait);
	if (kbase_event_pending(kctx)) {
#if (KERNEL_VERSION(4, 19, 0) > LINUX_VERSION_CODE)
		return POLLIN | POLLRDNORM;
#else
		return EPOLLIN | EPOLLRDNORM;
#endif
	}

	return 0;
}

void kbase_event_wakeup(struct kbase_context *kctx)
{
	KBASE_DEBUG_ASSERT(kctx);
	dev_dbg(kctx->kbdev->dev, "Waking event queue for context %pK\n", (void *)kctx);
	wake_up_interruptible(&kctx->event_queue);
}

KBASE_EXPORT_TEST_API(kbase_event_wakeup);

int kbase_event_pending(struct kbase_context *kctx)
{
	KBASE_DEBUG_ASSERT(kctx);

	if (unlikely(!kctx))
		return -EPERM;

	return (atomic_read(&kctx->event_count) != 0) || kbase_csf_event_error_pending(kctx) ||
	       kbase_csf_cpu_queue_dump_needed(kctx);
}

KBASE_EXPORT_TEST_API(kbase_event_pending);

static int kbase_mmap(struct file *const filp, struct vm_area_struct *const vma)
{
	struct kbase_file *const kfile = filp->private_data;
	struct kbase_context *const kctx = kbase_file_get_kctx_if_setup_complete(kfile);

	if (unlikely(!kctx))
		return -EPERM;

	return kbase_context_mmap(kctx, vma);
}

static int kbase_check_flags(int flags)
{
	/* Enforce that the driver keeps the O_CLOEXEC flag so that execve() always
	 * closes the file descriptor in a child process.
	 */
	if (0 == (flags & O_CLOEXEC))
		return -EINVAL;

	return 0;
}

static unsigned long kbase_get_unmapped_area(struct file *const filp, const unsigned long addr,
					     const unsigned long len, const unsigned long pgoff,
					     const unsigned long flags)
{
	struct kbase_file *const kfile = filp->private_data;
	struct kbase_context *const kctx = kbase_file_get_kctx_if_setup_complete(kfile);

	if (unlikely(!kctx))
		return -EPERM;

	return kbase_context_get_unmapped_area(kctx, addr, len, pgoff, flags);
}

static const struct file_operations kbase_fops = {
	.owner = THIS_MODULE,
	.open = kbase_open,
	.release = kbase_release,
	.read = kbase_read,
	.poll = kbase_poll,
	.unlocked_ioctl = kbase_ioctl,
	.compat_ioctl = kbase_ioctl,
	.mmap = kbase_mmap,
	.check_flags = kbase_check_flags,
	.get_unmapped_area = kbase_get_unmapped_area,
#if (KERNEL_VERSION(6, 12, 0) <= LINUX_VERSION_CODE)
	.fop_flags = FOP_UNSIGNED_OFFSET,
#endif
};

/**
 * power_policy_show - Show callback for the power_policy sysfs file.
 *
 * @dev:	The device this sysfs file is for
 * @attr:	The attributes of the sysfs file
 * @buf:	The output buffer for the sysfs file contents
 *
 * This function is called to get the contents of the power_policy sysfs
 * file. This is a list of the available policies with the currently active one
 * surrounded by square brackets.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t power_policy_show(struct device *dev, struct device_attribute *attr, char *const buf)
{
	struct kbase_device *kbdev;
	const struct kbase_pm_policy *current_policy;
	const struct kbase_pm_policy *const *policy_list;
	uint policy_count;
	uint i;
	ssize_t ret = 0;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);

	if (!kbdev)
		return -ENODEV;

	current_policy = kbase_pm_get_policy(kbdev);

	policy_count = (uint)kbase_pm_list_policies(kbdev, &policy_list);

	for (i = 0; i < policy_count && ret < (ssize_t)PAGE_SIZE; i++) {
		if (policy_list[i] == current_policy)
			ret += scnprintf(buf + ret, (size_t)(PAGE_SIZE - ret), "[%s] ",
					 policy_list[i]->name);
		else
			ret += scnprintf(buf + ret, (size_t)(PAGE_SIZE - ret), "%s ",
					 policy_list[i]->name);
	}

	if (ret < (ssize_t)PAGE_SIZE - 1) {
		ret += scnprintf(buf + ret, (size_t)(PAGE_SIZE - ret), "\n");
	} else {
		buf[PAGE_SIZE - 2] = '\n';
		buf[PAGE_SIZE - 1] = '\0';
		ret = PAGE_SIZE - 1;
	}

	return ret;
}

/**
 * power_policy_store - Store callback for the power_policy sysfs file.
 *
 * @dev:	The device with sysfs file is for
 * @attr:	The attributes of the sysfs file
 * @buf:	The value written to the sysfs file
 * @count:	The number of bytes to write to the sysfs file
 *
 * This function is called when the power_policy sysfs file is written to.
 * It matches the requested policy against the available policies and if a
 * matching policy is found calls kbase_pm_set_policy() to change the
 * policy.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t power_policy_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t count)
{
	struct kbase_device *kbdev;
	const struct kbase_pm_policy *new_policy = NULL;
	const struct kbase_pm_policy *const *policy_list;
	uint policy_count;
	uint i;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);

	if (!kbdev)
		return -ENODEV;

	policy_count = (uint)kbase_pm_list_policies(kbdev, &policy_list);

	for (i = 0; i < policy_count; i++) {
		if (sysfs_streq(policy_list[i]->name, buf)) {
			new_policy = policy_list[i];
			break;
		}
	}

	if (!new_policy) {
		dev_err(dev, "power_policy: policy not found\n");
		return -EINVAL;
	}

	/* Ensure CSF scheduler to be initialized and ready for changing power policy
	 * in case user space hasn't yet created a base context.
	 */
	if (unlikely(kbase_device_firmware_init_once(kbdev)))
		return -ENODEV;

	kbase_pm_set_policy(kbdev, new_policy);

	return (ssize_t)count;
}

/*
 * The sysfs file power_policy.
 *
 * This is used for obtaining information about the available policies,
 * determining which policy is currently active, and changing the active
 * policy.
 */
static DEVICE_ATTR_RW(power_policy);

/*
 * core_mask_show - Show callback for the core_mask sysfs file.
 *
 * @dev:	The device this sysfs file is for
 * @attr:	The attributes of the sysfs file
 * @buf:	The output buffer for the sysfs file contents
 *
 * This function is called to get the contents of the core_mask sysfs file.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t core_mask_show(struct device *dev, struct device_attribute *attr, char *const buf)
{
	struct kbase_device *kbdev;
	unsigned long flags;
	u64 debug_mask;
	u64 desired_mask;
	ssize_t ret = 0;
	struct kbase_pm_core_masks all_core_masks;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);

	if (!kbdev)
		return -ENODEV;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);

	all_core_masks = kbase_pm_ca_get_core_masks(kbdev);
	debug_mask = all_core_masks.pm_core_mask_debug;
	desired_mask = all_core_masks.pm_core_mask_desired;

	ret += scnprintf(buf + ret, (size_t)(PAGE_SIZE - ret), "Current debug core mask : 0x%llX\n",
			 debug_mask);
	ret += scnprintf(buf + ret, (size_t)(PAGE_SIZE - ret),
			 "Current desired core mask : 0x%llX\n", desired_mask);
	if (!kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_GOV_CORE_MASK_SUPPORT))
		ret += scnprintf(buf + ret, (size_t)(PAGE_SIZE - ret),
				 "Current in use core mask : 0x%llX\n",
				 kbdev->pm.backend.shaders_avail);
	ret += scnprintf(buf + ret, (size_t)(PAGE_SIZE - ret), "Available core mask : 0x%llX\n",
			 kbdev->gpu_props.shader_present);

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	return ret;
}

struct kbase_core_mask {
	u64 new_core_mask;
};

static int core_mask_parse(struct kbase_device *const kbdev, const char *const buf,
			   struct kbase_core_mask *const mask)
{
	int err = kstrtou64(buf, 0, &mask->new_core_mask);

	if (err)
		dev_err(kbdev->dev, "Couldn't process core mask write operation.\n");

	return err;
}

#if !IS_ENABLED(CONFIG_MALI_XR_CORE_HOTPLUG)
static int core_mask_set(struct kbase_device *kbdev, struct kbase_core_mask *const new_mask)
{
	u64 new_core_mask = new_mask->new_core_mask;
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
				"No shader cores with NX cores present in configuration with NX!");
			ret = -EINVAL;
			goto exit;
		}

		if (!(new_core_mask & sc_with_nx)) {
			dev_err(kbdev->dev,
				"Invalid requested core mask 0x%llX: need to keep 1 core enabled for NX workloads!",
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
#endif

/**
 * core_mask_store - Store callback for the core_mask sysfs file.
 *
 * @dev:	The device with sysfs file is for
 * @attr:	The attributes of the sysfs file
 * @buf:	The value written to the sysfs file
 * @count:	The number of bytes to write to the sysfs file
 *
 * This function is called when the core_mask sysfs file is written to.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t core_mask_store(struct device *dev, struct device_attribute *attr, const char *buf,
			       size_t count)
{
	struct kbase_device *kbdev;
	struct kbase_core_mask core_mask = {};

	int err;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);

	if (!kbdev)
		return -ENODEV;

	err = core_mask_parse(kbdev, buf, &core_mask);
	if (err)
		return err;

#if IS_ENABLED(CONFIG_MALI_XR_CORE_HOTPLUG)
	err = kbase_xr_hotplug_core_set_mask(kbdev, HOTPLUG_POLICY_MANUAL_CONTROL, core_mask.new_core_mask);
#else
	err = core_mask_set(kbdev, &core_mask);
#endif

	if (err)
		return err;

	return count;
}

/*
 * The sysfs file core_mask.
 *
 * This is used to restrict shader core availability for debugging purposes.
 * Reading it will show the current core mask and the mask of cores available.
 * Writing to it will set the current core mask.
 */
static DEVICE_ATTR_RW(core_mask);

#if IS_ENABLED(CONFIG_MALI_XR_VIRTUAL_DEVFREQ)
/*
 * vfreq_status_show - Shown callback for the vfreq_status sysfs file.
 *
 * @dev:	The device this sysfs file is for
 * @attr:	The attributes of the sysfs file
 * @buf:	The output buffer for the sysfs file contents
 *
 * This function is called to get the contents of the vfreq_status sysfs file.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t vfreq_status_show(struct device *dev, struct device_attribute *attr, char *const buf)
{
	struct kbase_device *kbdev;
	ssize_t ret = 0;
	bool vfreq_status;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);

	if (!kbdev)
		return -ENODEV;

	vfreq_status = (atomic_read(&kbdev->gpu_dev_data.vfreq_status) == 1);
	ret = scnprintf(buf, (size_t)(PAGE_SIZE), "vfreq status: %s\n",
			vfreq_status ? "enable" : "disable");

	return ret;
}

/**
 * vfreq_status_store - Store callback for the vfreq_status sysfs file.
 *
 * @dev:	The device with sysfs file is for
 * @attr:	The attributes of the sysfs file
 * @buf:	The value written to the sysfs file
 * @count:	The number of bytes to write to the sysfs file
 *
 * This function is called when the vfreq_status sysfs file is written to.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t vfreq_status_store(struct device *dev, struct device_attribute *attr, const char *buf,
				  size_t count)
{
	struct kbase_device *kbdev;
	int flag;
	ssize_t ret;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);

	if (!kbdev)
		return -ENODEV;

	ret = kstrtoint(buf, 10, &flag);

	if (ret || ((flag != 0) && (flag != 1))) {
		dev_err(kbdev->dev, "Couldn't process virtual devfreq state write operation.\n"
				    "Use 0 disable, 1 enable.\n");
		return -EINVAL;
	}
	if (flag == 1) {
		atomic_set(&kbdev->gpu_dev_data.vfreq_status, 1);
	} else if (flag == 0) {
		atomic_set(&kbdev->gpu_dev_data.vfreq_status, 0);
		kbase_xr_vfreq_core_set(kbdev->dev, hweight64(kbdev->gpu_props.shader_present));
	}
	return count;
}

/*
 * The sysfs file vfreq_status.
 *
 * This is used to set disable virtual freq for debugging purposes.
 * The set coremask via core_mask sysfile would be useless when virtual
 * devfreq is enabled.
 *
 */
static DEVICE_ATTR_RW(vfreq_status);
#endif /* CONFIG_MALI_XR_VIRTUAL_DEVFREQ */

#ifdef CONFIG_MALI_DEBUG
typedef void kbasep_debug_command_func(struct kbase_device *);

enum kbasep_debug_command_code {
	KBASEP_DEBUG_COMMAND_DUMPTRACE,

	/* This must be the last enum */
	KBASEP_DEBUG_COMMAND_COUNT
};

struct kbasep_debug_command {
	char *str;
	kbasep_debug_command_func *func;
};

static void kbasep_ktrace_dump_wrapper(struct kbase_device *kbdev)
{
	KBASE_KTRACE_DUMP(kbdev);
}

/* Debug commands supported by the driver */
static const struct kbasep_debug_command debug_commands[] = { {
	.str = "dumptrace",
	.func = &kbasep_ktrace_dump_wrapper,
} };

/**
 * debug_command_show - Show callback for the debug_command sysfs file.
 *
 * @dev:	The device this sysfs file is for
 * @attr:	The attributes of the sysfs file
 * @buf:	The output buffer for the sysfs file contents
 *
 * This function is called to get the contents of the debug_command sysfs
 * file. This is a list of the available debug commands, separated by newlines.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t debug_command_show(struct device *dev, struct device_attribute *attr,
				  char *const buf)
{
	struct kbase_device *kbdev;
	size_t i;
	ssize_t ret = 0;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);

	if (!kbdev)
		return -ENODEV;

	for (i = 0; i < KBASEP_DEBUG_COMMAND_COUNT && ret < (ssize_t)PAGE_SIZE; i++)
		ret += scnprintf(buf + ret, (size_t)(PAGE_SIZE - ret), "%s\n",
				 debug_commands[i].str);

	if (ret >= (ssize_t)PAGE_SIZE) {
		buf[PAGE_SIZE - 2] = '\n';
		buf[PAGE_SIZE - 1] = '\0';
		ret = PAGE_SIZE - 1;
	}

	return ret;
}

/**
 * debug_command_store - Store callback for the debug_command sysfs file.
 *
 * @dev:	The device with sysfs file is for
 * @attr:	The attributes of the sysfs file
 * @buf:	The value written to the sysfs file
 * @count:	The number of bytes written to the sysfs file
 *
 * This function is called when the debug_command sysfs file is written to.
 * It matches the requested command against the available commands, and if
 * a matching command is found calls the associated function from
 * @debug_commands to issue the command.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t debug_command_store(struct device *dev, struct device_attribute *attr,
				   const char *buf, size_t count)
{
	struct kbase_device *kbdev;
	int i;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);

	if (!kbdev)
		return -ENODEV;

	for (i = 0; i < KBASEP_DEBUG_COMMAND_COUNT; i++) {
		if (sysfs_streq(debug_commands[i].str, buf)) {
			debug_commands[i].func(kbdev);
			return (ssize_t)count;
		}
	}

	/* Debug Command not found */
	dev_err(dev, "debug_command: command not known\n");
	return -EINVAL;
}

/* The sysfs file debug_command.
 *
 * This is used to issue general debug commands to the device driver.
 * Reading it will produce a list of debug commands, separated by newlines.
 * Writing to it with one of those commands will issue said command.
 */
static DEVICE_ATTR_RW(debug_command);
#endif /* CONFIG_MALI_DEBUG */

/**
 * gpuinfo_show - Show callback for the gpuinfo sysfs entry.
 * @dev: The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf: The output buffer to receive the GPU information.
 *
 * This function is called to get a description of the present Mali
 * GPU via the gpuinfo sysfs entry.  This includes the GPU family, the
 * number of cores, the hardware version and the raw product id.  For
 * example
 *
 *    Mali-T60x MP4 r0p0 0x6956
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t gpuinfo_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	static const struct gpu_product_id_name {
		unsigned int id;
		char *name;
	} gpu_product_id_names[] = {
		{ .id = GPU_ID_PRODUCT_TMIX, .name = "Mali-G71" },
		{ .id = GPU_ID_PRODUCT_THEX, .name = "Mali-G72" },
		{ .id = GPU_ID_PRODUCT_TSIX, .name = "Mali-G51" },
		{ .id = GPU_ID_PRODUCT_TNOX, .name = "Mali-G76" },
		{ .id = GPU_ID_PRODUCT_TDVX, .name = "Mali-G31" },
		{ .id = GPU_ID_PRODUCT_TGOX, .name = "Mali-G52" },
		{ .id = GPU_ID_PRODUCT_TTRX, .name = "Mali-G77" },
		{ .id = GPU_ID_PRODUCT_TBEX, .name = "Mali-G78" },
		{ .id = GPU_ID_PRODUCT_TBAX, .name = "Mali-G78AE" },
		{ .id = GPU_ID_PRODUCT_LBEX, .name = "Mali-G68" },
		{ .id = GPU_ID_PRODUCT_TNAX, .name = "Mali-G57" },
		{ .id = GPU_ID_PRODUCT_TODX, .name = "Mali-G710" },
		{ .id = GPU_ID_PRODUCT_LODX, .name = "Mali-G610" },
		{ .id = GPU_ID_PRODUCT_TGRX, .name = "Mali-G510" },
		{ .id = GPU_ID_PRODUCT_TVAX, .name = "Mali-G310" },
		{ .id = GPU_ID_PRODUCT_LTUX, .name = "Mali-G615" },
		{ .id = GPU_ID_PRODUCT_LTIX, .name = "Mali-G620" },
		{ .id = GPU_ID_PRODUCT_TKRX, .name = "Mali-G725" },
		{ .id = GPU_ID_PRODUCT_LKRX, .name = "Mali-G625" },
		{ .id = GPU_ID_PRODUCT_IDRX, .name = "Mali-G1-Ultra" },
		{ .id = GPU_ID_PRODUCT_TDRX, .name = "Mali-G1-Premium" },
		{ .id = GPU_ID_PRODUCT_LDRX, .name = "Mali-G1-Pro" },
		{ .id = GPU_ID_PRODUCT_IMAX, .name = "Mali-G2-Ultra-NX" },
		{ .id = GPU_ID_PRODUCT_TMAX, .name = "Mali-G2-Premium" },
		{ .id = GPU_ID_PRODUCT_LMAX, .name = "Mali-G2-Pro" },
	};
	const char *product_name = "(Unknown Mali GPU)";
	struct kbase_device *kbdev;
	u32 product_id;
	u32 product_model;
	unsigned int i;
	struct kbase_gpu_props *gpu_props;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	gpu_props = &kbdev->gpu_props;
	product_id = gpu_props->gpu_id.product_id;
	product_model = gpu_props->gpu_id.product_model;

	for (i = 0; i < ARRAY_SIZE(gpu_product_id_names); ++i) {
		const struct gpu_product_id_name *p = &gpu_product_id_names[i];

		if (p->id == product_model) {
			product_name = p->name;
			break;
		}
	}

	if (product_model == GPU_ID_PRODUCT_TTUX) {
		const bool rt_supported = gpu_props->gpu_features.ray_intersection;
		const u8 nr_cores = gpu_props->num_cores;

		/* Mali-G715-Immortalis if 10 < number of cores with ray tracing supproted.
		 * Mali-G715 if 10 < number of cores without ray tracing supported.
		 * Mali-G715 if 7 <= number of cores <= 10 regardless ray tracing.
		 * Mali-G615 if number of cores < 7.
		 */
		if ((nr_cores > 10) && rt_supported)
			product_name = "Mali-G715-Immortalis";
		else if (nr_cores >= 7)
			product_name = "Mali-G715";

		if (nr_cores < 7) {
			dev_warn(kbdev->dev, "nr_cores(%u) GPU ID must be G615", nr_cores);
			product_name = "Mali-G615";
		} else
			dev_dbg(kbdev->dev, "GPU ID_Name: %s, nr_cores(%u)\n", product_name,
				nr_cores);
	}

	if (product_model == GPU_ID_PRODUCT_TTIX) {
		const bool rt_supported = gpu_props->gpu_features.ray_intersection;
		const u8 nr_cores = gpu_props->num_cores;

		if ((nr_cores >= 10) && rt_supported)
			product_name = "Mali-G720-Immortalis";
		else
			product_name = (nr_cores >= 6) ? "Mali-G720" : "Mali-G620";

		dev_dbg(kbdev->dev, "GPU ID_Name: %s (ID: 0x%x), nr_cores(%u)\n", product_name,
			product_id, nr_cores);
	}

	if (product_model == GPU_ID_PRODUCT_TKRX) {
		const bool rt_supported = gpu_props->gpu_features.ray_intersection;
		const u8 nr_cores = gpu_props->num_cores;

		if ((nr_cores >= 10) && rt_supported)
			product_name = "Mali-G925-Immortalis";
		else
			product_name = (nr_cores >= 6) ? "Mali-G725" : "Mali-G625";

		dev_dbg(kbdev->dev, "GPU ID_Name: %s (ID: 0x%x), nr_cores(%u)\n", product_name,
			product_id, nr_cores);
	}

	if (product_model == GPU_ID_PRODUCT_IDRX) {
		const bool has_rt = gpu_props->gpu_features.ray_traversal;
		const bool has_nx = gpu_props->gpu_features.neural_accelerator;
		const u8 nr_cores = gpu_props->num_cores;
		bool conformant = (nr_cores >= 10) && has_rt && has_nx;

		WARN_ONCE(
			!conformant,
			"Nonconforming TDRX-Immortalis: (ID: 0x%x), nr_cores(%u), has_rt(%d), has_nx(%d)\n",
			product_id, nr_cores, has_rt, has_nx);
		dev_dbg(kbdev->dev, "GPU ID_Name: %s (ID: 0x%x), nr_cores(%u)\n", product_name,
			product_id, nr_cores);

	} else if (product_model == GPU_ID_PRODUCT_TDRX) {
		const u8 nr_cores = gpu_props->num_cores;
		bool conformant = (nr_cores <= 9) && (nr_cores >= 6);

		WARN_ONCE(!conformant, "Nonconforming TDRX: (ID: 0x%x), nr_cores(%u)\n", product_id,
			  nr_cores);
		dev_dbg(kbdev->dev, "GPU ID_Name: %s (ID: 0x%x), nr_cores(%u)\n", product_name,
			product_id, nr_cores);
	} else if (product_model == GPU_ID_PRODUCT_LDRX) {
		const u8 nr_cores = gpu_props->num_cores;
		bool conformant = nr_cores && (nr_cores <= 6);

		WARN_ONCE(!conformant, "Nonconforming LDRX: (ID: 0x%x), nr_cores(%u)\n", product_id,
			  nr_cores);
		dev_dbg(kbdev->dev, "GPU ID_Name: %s (ID: 0x%x), nr_cores(%u)\n", product_name,
			product_id, nr_cores);
	}

	if (product_model == GPU_ID_PRODUCT_IMAX) {
		const bool has_rt = gpu_props->gpu_features.ray_traversal;
		const bool has_nx = gpu_props->gpu_features.neural_accelerator;
		const u8 nr_cores = gpu_props->num_cores;
		bool conformant = (nr_cores >= 10) && has_rt && has_nx;


		WARN_ONCE(!conformant,
			  "Nonconforming %s: (ID: 0x%x), nr_cores(%u), has_rt(%d), has_nx(%d)\n",
			  product_name, product_id, nr_cores, has_rt, has_nx);
		dev_dbg(kbdev->dev, "GPU ID_Name: %s (ID: 0x%x), nr_cores(%u)\n", product_name,
			product_id, nr_cores);

	} else if (product_model == GPU_ID_PRODUCT_TMAX) {
		const bool has_nx = gpu_props->gpu_features.neural_accelerator;
		const u8 nr_cores = gpu_props->num_cores;
		bool conformant = (nr_cores <= 9) && (nr_cores >= 6);

		if (has_nx)
			product_name = "Mali-G2-Premium-NX";

		WARN_ONCE(!conformant, "Nonconforming %s: (ID: 0x%x), nr_cores(%u)\n", product_name,
			  product_id, nr_cores);
		dev_dbg(kbdev->dev, "GPU ID_Name: %s (ID: 0x%x), nr_cores(%u)\n", product_name,
			product_id, nr_cores);
	} else if (product_model == GPU_ID_PRODUCT_LMAX) {
		const bool has_nx = gpu_props->gpu_features.neural_accelerator;
		const u8 nr_cores = gpu_props->num_cores;
		bool conformant = nr_cores && (nr_cores <= 6);

		if (has_nx)
			product_name = "Mali-G2-Pro-NX";

		WARN_ONCE(!conformant, "Nonconforming %s: (ID: 0x%x), nr_cores(%u)\n", product_name,
			  product_id, nr_cores);
		dev_dbg(kbdev->dev, "GPU ID_Name: %s (ID: 0x%x), nr_cores(%u)\n", product_name,
			product_id, nr_cores);
	}

	return scnprintf(buf, PAGE_SIZE, "%s %d cores r%dp%d 0x%08X\n", product_name,
			 kbdev->gpu_props.num_cores, gpu_props->gpu_id.version_major,
			 gpu_props->gpu_id.version_minor, product_id);
}
static DEVICE_ATTR_RO(gpuinfo);

/**
 * dvfs_period_store - Store callback for the dvfs_period sysfs file.
 * @dev:   The device with sysfs file is for
 * @attr:  The attributes of the sysfs file
 * @buf:   The value written to the sysfs file
 * @count: The number of bytes written to the sysfs file
 *
 * This function is called when the dvfs_period sysfs file is written to. It
 * checks the data written, and if valid updates the DVFS period variable,
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t dvfs_period_store(struct device *dev, struct device_attribute *attr, const char *buf,
				 size_t count)
{
	struct kbase_device *kbdev;
	int ret;
	int dvfs_period;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = kstrtoint(buf, 0, &dvfs_period);
	if (ret || dvfs_period <= 0) {
		dev_err(kbdev->dev, "Couldn't process dvfs_period write operation.\n"
				    "Use format <dvfs_period_ms>\n");
		return -EINVAL;
	}

	kbdev->pm.dvfs_period = (u32)dvfs_period;
	dev_dbg(kbdev->dev, "DVFS period: %dms\n", dvfs_period);

	return (ssize_t)count;
}

/**
 * dvfs_period_show - Show callback for the dvfs_period sysfs entry.
 * @dev:  The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf:  The output buffer to receive the GPU information.
 *
 * This function is called to get the current period used for the DVFS sample
 * timer.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t dvfs_period_show(struct device *dev, struct device_attribute *attr, char *const buf)
{
	struct kbase_device *kbdev;
	ssize_t ret;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = scnprintf(buf, PAGE_SIZE, "%d\n", kbdev->pm.dvfs_period);

	return ret;
}

static DEVICE_ATTR_RW(dvfs_period);

int kbase_pm_gpu_freq_init(struct kbase_device *kbdev)
{
	int err;
	/* Uses default reference frequency defined in below macro */
	u64 lowest_freq_khz = DEFAULT_REF_TIMEOUT_FREQ_KHZ;

	/* Only check lowest frequency in cases when OPPs are used and
	 * present in the device tree.
	 */
#ifdef CONFIG_PM_OPP
	struct dev_pm_opp *opp_ptr;
	unsigned long found_freq = 0;

	/* find lowest frequency OPP */
	opp_ptr = dev_pm_opp_find_freq_ceil(kbdev->dev, &found_freq);
	if (IS_ERR(opp_ptr)) {
		dev_err(kbdev->dev, "No OPPs found in device tree! Scaling timeouts using %llu kHz",
			(unsigned long long)lowest_freq_khz);
	} else {
#if KERNEL_VERSION(4, 11, 0) <= LINUX_VERSION_CODE
		dev_pm_opp_put(opp_ptr); /* decrease OPP refcount */
#endif
		/* convert found frequency to KHz */
		found_freq /= 1000;

		/* always use the lowest freqency from opp table */
		lowest_freq_khz = found_freq;

#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
	kbdev->gpu_dev_data.opp_lowest_freq_khz = found_freq;
#endif
	dev_info(kbdev->dev, "dts lowest %lu khz, lowest %llu khz",
		found_freq, lowest_freq_khz);
	}
#else
	dev_err(kbdev->dev, "No operating-points-v2 node or operating-points property in DT");
#endif

	kbdev->lowest_gpu_freq_khz = lowest_freq_khz;

	err = kbase_device_populate_max_freq(kbdev);
	if (unlikely(err < 0))
		return -1;

	dev_dbg(kbdev->dev, "Lowest frequency identified is %llu kHz", kbdev->lowest_gpu_freq_khz);
	dev_dbg(kbdev->dev,
		"Setting default highest frequency to %u kHz (pending devfreq initialization",
		kbdev->gpu_props.gpu_freq_khz_max);

	return 0;
}

/**
 * pm_poweroff_store - Store callback for the pm_poweroff sysfs file.
 * @dev:   The device with sysfs file is for
 * @attr:  The attributes of the sysfs file
 * @buf:   The value written to the sysfs file
 * @count: The number of bytes written to the sysfs file
 *
 * This function is called when the pm_poweroff sysfs file is written to.
 *
 * This file contains three values separated by whitespace. The values
 * are gpu_poweroff_time (the period of the poweroff timer, in ns),
 * poweroff_shader_ticks (the number of poweroff timer ticks before an idle
 * shader is powered off), and poweroff_gpu_ticks (the number of poweroff timer
 * ticks before the GPU is powered off), in that order.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t pm_poweroff_store(struct device *dev, struct device_attribute *attr, const char *buf,
				 size_t count)
{
	struct kbase_device *kbdev;
	struct kbasep_pm_tick_timer_state *stt;
	u64 gpu_poweroff_time;
	unsigned int poweroff_shader_ticks, poweroff_gpu_ticks;
	unsigned long flags;
	char *buf_tmp;
	char *token;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	buf_tmp = kstrdup(buf, GFP_KERNEL);
	if (buf_tmp == NULL)
		goto error;

	token = strsep(&buf_tmp, " ");
	if (token == NULL || kstrtoull(token, 10, &gpu_poweroff_time) < 0)
		goto error;

	token = strsep(&buf_tmp, " ");
	if (token == NULL || kstrtou32(token, 10, &poweroff_shader_ticks) < 0)
		goto error;

	token = strsep(&buf_tmp, " ");
	if (token == NULL || kstrtou32(token, 10, &poweroff_gpu_ticks) < 0)
		goto error;
	kfree(buf_tmp);
	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);

	stt = &kbdev->pm.backend.shader_tick_timer;
	stt->configured_interval = HR_TIMER_DELAY_NSEC(gpu_poweroff_time);
	stt->default_ticks = poweroff_shader_ticks;
	stt->configured_ticks = stt->default_ticks;

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	if (poweroff_gpu_ticks != 0)
		dev_warn(kbdev->dev, "Separate GPU poweroff delay no longer supported.\n");

	return (ssize_t)count;
error:
	kfree(buf_tmp);
	dev_err(kbdev->dev,
		"Couldn't process pm_poweroff write operation.\n"
		"Use format <gpu_poweroff_time_ns> <poweroff_shader_ticks> <poweroff_gpu_ticks>\n");
	return -EINVAL;
}

/**
 * pm_poweroff_show - Show callback for the pm_poweroff sysfs entry.
 * @dev:  The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf:  The output buffer to receive the GPU information.
 *
 * This function is called to get the current period used for the DVFS sample
 * timer.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t pm_poweroff_show(struct device *dev, struct device_attribute *attr, char *const buf)
{
	struct kbase_device *kbdev;
	struct kbasep_pm_tick_timer_state *stt;
	ssize_t ret;
	unsigned long flags;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	spin_lock_irqsave(&kbdev->hwaccess_lock, flags);

	stt = &kbdev->pm.backend.shader_tick_timer;
	ret = scnprintf(buf, PAGE_SIZE, "%llu %u 0\n", ktime_to_ns(stt->configured_interval),
			stt->default_ticks);

	spin_unlock_irqrestore(&kbdev->hwaccess_lock, flags);

	return ret;
}

static DEVICE_ATTR_RW(pm_poweroff);

/**
 * reset_timeout_store - Store callback for the reset_timeout sysfs file.
 * @dev:   The device with sysfs file is for
 * @attr:  The attributes of the sysfs file
 * @buf:   The value written to the sysfs file
 * @count: The number of bytes written to the sysfs file
 *
 * This function is called when the reset_timeout sysfs file is written to. It
 * checks the data written, and if valid updates the reset timeout.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t reset_timeout_store(struct device *dev, struct device_attribute *attr,
				   const char *buf, size_t count)
{
	struct kbase_device *kbdev;
	int ret;
	u32 reset_timeout;
	u32 default_reset_timeout;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = kstrtou32(buf, 0, &reset_timeout);
	if (ret || reset_timeout == 0) {
		dev_err(kbdev->dev, "Couldn't process reset_timeout write operation.\n"
				    "Use format <reset_timeout_ms>\n");
		return -EINVAL;
	}

	default_reset_timeout = kbase_get_timeout_ms(kbdev, CSF_GPU_RESET_TIMEOUT);

	if (reset_timeout < default_reset_timeout)
		dev_warn(kbdev->dev, "requested reset_timeout(%u) is smaller than default(%u)",
			 reset_timeout, default_reset_timeout);

	kbdev->reset_timeout_ms = reset_timeout;
	dev_dbg(kbdev->dev, "Reset timeout: %ums\n", reset_timeout);

	return (ssize_t)count;
}

/**
 * reset_timeout_show - Show callback for the reset_timeout sysfs entry.
 * @dev:  The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf:  The output buffer to receive the GPU information.
 *
 * This function is called to get the current reset timeout.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t reset_timeout_show(struct device *dev, struct device_attribute *attr,
				  char *const buf)
{
	struct kbase_device *kbdev;
	ssize_t ret;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = scnprintf(buf, PAGE_SIZE, "%d\n", kbdev->reset_timeout_ms);

	return ret;
}

static DEVICE_ATTR_RW(reset_timeout);

static void kbasep_protected_mode_hwcnt_disable_worker(struct work_struct *data)
{
	struct kbase_device *kbdev =
		container_of(data, struct kbase_device, protected_mode_hwcnt_disable_work);
	spinlock_t *backend_lock;
	unsigned long flags;

	bool do_disable;

	backend_lock = &kbdev->csf.scheduler.interrupt_lock;

	spin_lock_irqsave(backend_lock, flags);
	do_disable = !kbdev->protected_mode_hwcnt_desired && !kbdev->protected_mode_hwcnt_disabled;
	spin_unlock_irqrestore(backend_lock, flags);

	if (!do_disable)
		return;

	kbase_hwcnt_context_disable(kbdev->hwcnt_gpu_ctx);

	spin_lock_irqsave(backend_lock, flags);
	do_disable = !kbdev->protected_mode_hwcnt_desired && !kbdev->protected_mode_hwcnt_disabled;

	if (do_disable) {
		/* Protected mode state did not change while we were doing the
		 * disable, so commit the work we just performed and continue
		 * the state machine.
		 */
		kbdev->protected_mode_hwcnt_disabled = true;
	} else {
		/* Protected mode state was updated while we were doing the
		 * disable, so we need to undo the disable we just performed.
		 */
		kbase_hwcnt_context_enable(kbdev->hwcnt_gpu_ctx);
	}

	spin_unlock_irqrestore(backend_lock, flags);
}

#ifndef PLATFORM_PROTECTED_CALLBACKS
static int kbasep_protected_mode_enable(struct protected_mode_device *pdev)
{
	struct kbase_device *kbdev = pdev->data;

	return kbase_pm_protected_mode_enable(kbdev);
}

static int kbasep_protected_mode_disable(struct protected_mode_device *pdev)
{
	struct kbase_device *kbdev = pdev->data;

	return kbase_pm_protected_mode_disable(kbdev);
}

static const struct protected_mode_ops kbasep_native_protected_ops = {
	.protected_mode_enable = kbasep_protected_mode_enable,
	.protected_mode_disable = kbasep_protected_mode_disable
};

#define PLATFORM_PROTECTED_CALLBACKS (&kbasep_native_protected_ops)
#endif /* PLATFORM_PROTECTED_CALLBACKS */

int kbase_protected_mode_init(struct kbase_device *kbdev)
{
	/* Use native protected ops */
	kbdev->protected_dev = kzalloc(sizeof(*kbdev->protected_dev), GFP_KERNEL);
	if (!kbdev->protected_dev)
		return -ENOMEM;
	kbdev->protected_dev->data = kbdev;
	kbdev->protected_ops = PLATFORM_PROTECTED_CALLBACKS;
	INIT_WORK(&kbdev->protected_mode_hwcnt_disable_work,
		  kbasep_protected_mode_hwcnt_disable_worker);
	kbdev->protected_mode_hwcnt_desired = true;
	return 0;
}

void kbase_protected_mode_term(struct kbase_device *kbdev)
{
	cancel_work_sync(&kbdev->protected_mode_hwcnt_disable_work);
	kfree(kbdev->protected_dev);
}

#if IS_ENABLED(CONFIG_MALI_NO_MALI)
static int kbase_common_reg_map(struct kbase_device *kbdev)
{
	return 0;
}
static void kbase_common_reg_unmap(struct kbase_device *const kbdev)
{
}
#else /* !IS_ENABLED(CONFIG_MALI_NO_MALI) */
/**
 * kbase_common_reg_iounmap - Unmap all GPU iomem regions.
 * @kbdev: An instance of the GPU platform device, allocated from the probe method of the driver.
 * Return: return true when there is any mapped iomem region.
 */
static bool kbase_common_reg_iounmap(struct kbase_device *kbdev)
{
	bool ret = false;
	int i;

	for (i = 0; i < KBASE_REG_EXT_MAX; i++) {
		if (kbdev->reg_ext[i]) {
			mali_iounmap((void __force __iomem *)kbdev->reg_ext[i]);
			kbdev->reg_ext[i] = NULL;
			kbdev->reg_start_ext[i] = 0;
			kbdev->reg_size_ext[i] = 0;

			ret = true;
		}
	}

	if (kbdev->reg) {
		mali_iounmap((void __force __iomem *)kbdev->reg);
		kbdev->reg = NULL;
		kbdev->reg_start = 0;
		kbdev->reg_size = 0;

		ret = true;
	}

	return ret;
}

static int kbase_common_reg_map(struct kbase_device *kbdev)
{
	int err = 0;

	if (!request_mem_region(kbdev->reg_start_full, kbdev->reg_size_full,
				dev_name(kbdev->dev))) {
		dev_err(kbdev->dev, "Register window unavailable\n");
		err = -EIO;
		goto out_region;
	}

	kbdev->reg = mali_ioremap(kbdev->reg_start, kbdev->reg_size);
	if (kbdev->am_standalone) {
		int i;

		for (i = 0; i < KBASE_REG_EXT_MAX; i++) {
			kbdev->reg_ext[i] =
				mali_ioremap(kbdev->reg_start_ext[i], kbdev->reg_size_ext[i]);

			if (!kbdev->reg_ext[i]) {
				dev_err(kbdev->dev, "Can't remap register window ext-%d\n", i);
				err = -EINVAL;
				goto out_ioremap;
			}
		}
	}

	if (!kbdev->reg) {
		dev_err(kbdev->dev, "Can't remap register window\n");
		err = -EINVAL;
		goto out_ioremap;
	}

	return err;

out_ioremap:
	kbase_common_reg_iounmap(kbdev);
	release_mem_region(kbdev->reg_start_full, kbdev->reg_size_full);
out_region:
	return err;
}

static void kbase_common_reg_unmap(struct kbase_device *const kbdev)
{
	if (kbase_common_reg_iounmap(kbdev))
			release_mem_region(kbdev->reg_start_full, kbdev->reg_size_full);
}
#endif /* !IS_ENABLED(CONFIG_MALI_NO_MALI) */

int registers_map(struct kbase_device *const kbdev)
{
	/* the first memory resource is the physical address of the GPU
	 * registers.
	 */
	struct platform_device *pdev = to_platform_device(kbdev->dev);
	struct resource *reg_res;
	int err;

	reg_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (!reg_res) {
		dev_err(kbdev->dev, "Invalid register resource\n");
		return -ENOENT;
	}

	kbdev->reg_start_full = reg_res->start;
	kbdev->reg_size_full = resource_size(reg_res);

	dev_dbg(kbdev->dev, "Reg-start = %llx Size = %zx\n", kbdev->reg_start_full,
		kbdev->reg_size_full);
	if (kbdev->reg_size_full > KBASE_AM_REG_SIZE_AW0) {
		int i;
		struct reg_offset_size {
			u64 offset;
			size_t size;
		} reg_offset_size_arr[KBASE_REG_EXT_MAX] = {
			{ KBASE_AM_REG_OFFSET_SYS, KBASE_AM_REG_SIZE_SYS },
			{ KBASE_AM_REG_OFFSET_GOV, KBASE_AM_REG_SIZE_GOV },
			{ KBASE_AM_REG_OFFSET_PTC, KBASE_AM_REG_SIZE_PTC },
		};

		if (kbdev->reg_size_full < KBASE_AM_REG_OFFSET_AW0 + KBASE_AM_REG_SIZE_AW0) {
			dev_err(kbdev->dev, "Invalid register resource size (size = %zx)\n",
				kbdev->reg_size_full);
			return -ENOENT;
		}

		kbdev->reg_start = kbdev->reg_start_full + KBASE_AM_REG_OFFSET_AW0;
		kbdev->reg_size = KBASE_AM_REG_SIZE_AW0;

		for (i = 0; i < KBASE_REG_EXT_MAX; i++) {
			kbdev->reg_start_ext[i] =
				kbdev->reg_start_full + reg_offset_size_arr[i].offset;
			kbdev->reg_size_ext[i] = reg_offset_size_arr[i].size;
		}
		kbdev->am_standalone = true;
	} else {
		kbdev->reg_start = kbdev->reg_start_full;
		kbdev->reg_size = kbdev->reg_size_full;
		kbdev->am_standalone = false;
	}
	kbdev->am_reset_done = false;

	err = kbase_common_reg_map(kbdev);
	if (err) {
		dev_err(kbdev->dev, "Failed to map registers\n");
		return err;
	}

	return 0;
}

void registers_unmap(struct kbase_device *kbdev)
{
	kbase_common_reg_unmap(kbdev);
}

#if defined(CONFIG_OF)

static bool kbase_is_pm_enabled(const struct device_node *gpu_node)
{
	const struct device_node *power_model_node;
	const void *cooling_cells_node;
	const void *operating_point_node;
	bool is_pm_enable = false;

	power_model_node = of_get_child_by_name(gpu_node, "power-model");
	if (!power_model_node)
		power_model_node = of_get_child_by_name(gpu_node, "power_model");

	if (power_model_node)
		is_pm_enable = true;

	cooling_cells_node = of_get_property(gpu_node, "#cooling-cells", NULL);
	if (cooling_cells_node)
		is_pm_enable = true;

	operating_point_node = of_get_property(gpu_node, "operating-points", NULL);
	if (operating_point_node)
		is_pm_enable = true;

	return is_pm_enable;
}

static bool kbase_is_full_coherency_enabled(const struct device_node *gpu_node)
{
	const void *coherency_dts;
	u32 coherency;

	coherency_dts = of_get_property(gpu_node, "system-coherency", NULL);
	if (coherency_dts) {
		coherency = be32_to_cpup(coherency_dts);
		if (coherency == COHERENCY_ACE)
			return true;
	}
	return false;
}
#endif /* defined(CONFIG_OF) */

int kbase_device_backend_init(struct kbase_device *kbdev)
{
	int err = 0;

#if defined(CONFIG_OF)
	/*
	 * Attempt to initialize arbitration.
	 * If the platform is not suitable for arbitration, return -EPERM.
	 * The device initialization should not fail but kbase will
	 * not support arbitration.
	 */
	if (kbase_is_pm_enabled(kbdev->dev->of_node)) {
		/* Arbitration AND power management invalid */
		dev_dbg(kbdev->dev, "Arbitration not supported with power management");
		return -EPERM;
	}

	if (kbase_is_full_coherency_enabled(kbdev->dev->of_node)) {
		/* Arbitration AND full coherency invalid */
		dev_dbg(kbdev->dev, "Arbitration not supported with full coherency");
		return -EPERM;
	}

#endif /* defined(CONFIG_OF) */
	return err;
}

void kbase_device_backend_term(struct kbase_device *kbdev)
{
	/* Nothing to do here */
}

int power_control_init(struct kbase_device *kbdev)
{
#ifndef CONFIG_OF
	/* Power control initialization requires at least the capability to get
	 * regulators and clocks from the device tree, as well as parsing
	 * arrays of unsigned integer values.
	 *
	 * The whole initialization process shall simply be skipped if the
	 * minimum capability is not available.
	 */
	return 0;
#else
	struct platform_device *pdev;
	int err = 0;
	unsigned int i, k;
#if defined(CONFIG_REGULATOR)
	/* Regulator array must be terminated with a NULL pointer, because of how the
	 * Linux kernel iterates through them.
	 */
	static const char *const regulator_names[] = { "mali", "coregroup", "shadercores",
						       "neuralaccelerators", NULL };
	static const char *avail_regulator_names[BASE_MAX_NR_CLOCKS_REGULATORS + 1];
	/* Usually, clocks and regulators go in pairs.
	 * It is possible for a clock domain to exist without a regulator, but not vice versa.
	 * The reduction of 1 is to account for the NULL pointer that ends the list.
	 */
	BUILD_BUG_ON(ARRAY_SIZE(regulator_names) - 1 > BASE_MAX_NR_CLOCKS_REGULATORS);
#endif /* CONFIG_REGULATOR */

	if (!kbdev)
		return -ENODEV;

	pdev = to_platform_device(kbdev->dev);

#if defined(CONFIG_REGULATOR)
	/* Since the error code EPROBE_DEFER causes the entire probing
	 * procedure to be restarted from scratch at a later time,
	 * all regulators will be released before returning.
	 *
	 * Any other error is ignored and the driver will continue
	 * operating with a partial initialization of regulators.
	 */
	k = 0;
	for (i = 0; i < BASE_MAX_NR_CLOCKS_REGULATORS; i++) {
		const char *id = (i < ARRAY_SIZE(regulator_names)) ? regulator_names[i] : NULL;

		kbdev->regulators[k] = regulator_get_optional(kbdev->dev, id);
		if (IS_ERR(kbdev->regulators[k])) {
			if (err != -EPROBE_DEFER)
				err = PTR_ERR(kbdev->regulators[k]);
			kbdev->regulators[k] = NULL;
		} else {
			avail_regulator_names[k] = regulator_names[i];
			/* Inc k, and init the next pointer to NULL */
			avail_regulator_names[++k] = NULL;
		}
	}
	if (err == -EPROBE_DEFER) {
		while (k > 0)
			regulator_put(kbdev->regulators[--k]);
		return err;
	}

	kbdev->nr_regulators = k;
	dev_dbg(&pdev->dev, "Regulators probed: %u\n", kbdev->nr_regulators);
#endif

	/* Having more clocks than regulators is acceptable, while the
	 * opposite shall not happen.
	 *
	 * Since the error code EPROBE_DEFER causes the entire probing
	 * procedure to be restarted from scratch at a later time,
	 * all clocks and regulators will be released before returning.
	 *
	 * Any other error is ignored and the driver will continue
	 * operating with a partial initialization of clocks.
	 */
#if defined(CONFIG_OF)
	for (i = 0; i < BASE_MAX_NR_CLOCKS_REGULATORS; i++) {
		kbdev->clocks[i] = of_clk_get(kbdev->dev->of_node, (int)i);
		if (IS_ERR(kbdev->clocks[i])) {
			err = PTR_ERR(kbdev->clocks[i]);
			kbdev->clocks[i] = NULL;
			break;
		}

		err = clk_prepare_enable(kbdev->clocks[i]);
		if (err) {
			dev_err(kbdev->dev, "Failed to prepare and enable clock (%d)\n", err);
			clk_put(kbdev->clocks[i]);
			break;
		}
	}
#endif
	if (err == -EPROBE_DEFER) {
		while (i > 0) {
			clk_disable_unprepare(kbdev->clocks[--i]);
			clk_put(kbdev->clocks[i]);
		}
		goto clocks_probe_defer;
	}

	kbdev->nr_clocks = i;
	dev_dbg(&pdev->dev, "Clocks probed: %u\n", kbdev->nr_clocks);

	/* Any error in parsing the OPP table from the device file
	 * shall be ignored. The fact that the table may be absent or wrong
	 * on the device tree of the platform shouldn't prevent the driver
	 * from completing its initialization.
	 */
#if defined(CONFIG_PM_OPP)
#if defined(CONFIG_REGULATOR)
#if (KERNEL_VERSION(6, 0, 0) <= LINUX_VERSION_CODE)
	if (kbdev->nr_regulators > 0) {
		kbdev->token = dev_pm_opp_set_regulators(kbdev->dev, avail_regulator_names);

		if (kbdev->token < 0) {
			err = kbdev->token;
			goto regulators_probe_defer;
		}
	}
#elif (KERNEL_VERSION(4, 10, 0) <= LINUX_VERSION_CODE)
	if (kbdev->nr_regulators > 0) {
		kbdev->opp_table = dev_pm_opp_set_regulators(kbdev->dev, avail_regulator_names,
							     BASE_MAX_NR_CLOCKS_REGULATORS);

		if (IS_ERR(kbdev->opp_table)) {
			err = PTR_ERR(kbdev->opp_table);
			goto regulators_probe_defer;
		}
	}
#endif /* (KERNEL_VERSION(6, 0, 0) <= LINUX_VERSION_CODE) */
#endif /* CONFIG_REGULATOR */
	err = dev_pm_opp_of_add_table(kbdev->dev);
	CSTD_UNUSED(err);
#endif /* CONFIG_PM_OPP */
	return 0;

#if defined(CONFIG_PM_OPP) && \
	((KERNEL_VERSION(4, 10, 0) <= LINUX_VERSION_CODE) && defined(CONFIG_REGULATOR))
regulators_probe_defer:
	for (i = 0; i < BASE_MAX_NR_CLOCKS_REGULATORS; i++) {
		if (kbdev->clocks[i]) {
			if (__clk_is_enabled(kbdev->clocks[i]))
				clk_disable_unprepare(kbdev->clocks[i]);
			clk_put(kbdev->clocks[i]);
			kbdev->clocks[i] = NULL;
		} else
			break;
	}
#endif

clocks_probe_defer:
#if defined(CONFIG_REGULATOR)
	for (i = 0; i < BASE_MAX_NR_CLOCKS_REGULATORS; i++)
		regulator_put(kbdev->regulators[i]);
#endif
	return err;
#endif /* CONFIG_OF */
}

void power_control_term(struct kbase_device *kbdev)
{
	unsigned int i;

#if defined(CONFIG_PM_OPP)
	dev_pm_opp_of_remove_table(kbdev->dev);
#if defined(CONFIG_REGULATOR)
#if (KERNEL_VERSION(6, 0, 0) <= LINUX_VERSION_CODE)
	if (kbdev->token > -EPERM)
		dev_pm_opp_put_regulators(kbdev->token);
#elif (KERNEL_VERSION(4, 10, 0) <= LINUX_VERSION_CODE)
	if (!IS_ERR_OR_NULL(kbdev->opp_table))
		dev_pm_opp_put_regulators(kbdev->opp_table);
#endif /* (KERNEL_VERSION(6, 0, 0) <= LINUX_VERSION_CODE) */
#endif /* CONFIG_REGULATOR */
#endif /* CONFIG_PM_OPP */

	for (i = 0; i < BASE_MAX_NR_CLOCKS_REGULATORS; i++) {
		if (kbdev->clocks[i]) {
			if (__clk_is_enabled(kbdev->clocks[i]))
				clk_disable_unprepare(kbdev->clocks[i]);
			clk_put(kbdev->clocks[i]);
			kbdev->clocks[i] = NULL;
		} else
			break;
	}

#if defined(CONFIG_OF) && defined(CONFIG_REGULATOR)
	for (i = 0; i < BASE_MAX_NR_CLOCKS_REGULATORS; i++) {
		if (kbdev->regulators[i]) {
			regulator_put(kbdev->regulators[i]);
			kbdev->regulators[i] = NULL;
		}
	}
#endif
}

#if IS_ENABLED(CONFIG_DEBUG_FS)

static void trigger_reset(struct kbase_device *kbdev)
{
	kbase_pm_context_active(kbdev);
	if (kbase_prepare_to_reset_gpu(kbdev, RESET_FLAGS_NONE))
		kbase_reset_gpu(kbdev);
	kbase_pm_context_idle(kbdev);
}

#define MAKE_QUIRK_ACCESSORS(type)                                                           \
	static int type##_quirks_set(void *data, u64 val)                                    \
	{                                                                                    \
		struct kbase_device *kbdev;                                                  \
		kbdev = (struct kbase_device *)data;                                         \
		kbdev->hw_quirks_##type[0] = (u32)(val & UINT32_MAX);                        \
		if (kbdev->hw_quirks_reg_size > 1)                                           \
			kbdev->hw_quirks_##type[1] = (u32)(val >> 32);                       \
		trigger_reset(kbdev);                                                        \
		return 0;                                                                    \
	}                                                                                    \
                                                                                             \
	static int type##_quirks_get(void *data, u64 *val)                                   \
	{                                                                                    \
		struct kbase_device *kbdev;                                                  \
		kbdev = (struct kbase_device *)data;                                         \
		*val = (u64)kbdev->hw_quirks_##type[0];                                      \
		if (kbdev->hw_quirks_reg_size > 1)                                           \
			*val += ((u64)kbdev->hw_quirks_##type[1]) << 32;                     \
		return 0;                                                                    \
	}                                                                                    \
	DEFINE_DEBUGFS_ATTRIBUTE(fops_##type##_quirks, type##_quirks_get, type##_quirks_set, \
				 "%llu\n")

MAKE_QUIRK_ACCESSORS(sc);
MAKE_QUIRK_ACCESSORS(tiler);
MAKE_QUIRK_ACCESSORS(mmu);
MAKE_QUIRK_ACCESSORS(gpu);
MAKE_QUIRK_ACCESSORS(nx);

/**
 * kbase_device_debugfs_reset_write() - Reset the GPU
 *
 * @data:           Pointer to the Kbase device.
 * @wait_for_reset: Value written to the file.
 *
 * This function will perform the GPU reset, and if the value written to
 * the file is 1 it will also wait for the reset to complete.
 *
 * Return: 0 in case of no error otherwise a negative value.
 */
static int kbase_device_debugfs_reset_write(void *data, u64 wait_for_reset)
{
	struct kbase_device *kbdev = data;

	trigger_reset(kbdev);

	if (wait_for_reset == 1)
		return kbase_reset_gpu_wait(kbdev);

	return 0;
}

DEFINE_DEBUGFS_ATTRIBUTE(fops_trigger_reset, NULL, &kbase_device_debugfs_reset_write, "%llu\n");

/**
 * debugfs_protected_debug_mode_read - "protected_debug_mode" debugfs read
 * @file: File object to read is for
 * @buf:  User buffer to populate with data
 * @len:  Length of user buffer
 * @ppos: Offset within file object
 *
 * Retrieves the current status of protected debug mode
 * (0 = disabled, 1 = enabled)
 *
 * Return: Number of bytes added to user buffer
 */
static ssize_t debugfs_protected_debug_mode_read(struct file *file, char __user *buf, size_t len,
						 loff_t *ppos)
{
	struct kbase_device *kbdev = (struct kbase_device *)file->private_data;
	u32 gpu_status;
	ssize_t ret_val;

	kbase_pm_context_active(kbdev);
	gpu_status = kbase_reg_read32(kbdev, GPU_CONTROL_ENUM(GPU_STATUS));
	kbase_pm_context_idle(kbdev);

	if (gpu_status & GPU_STATUS_GPU_DBG_ENABLED)
		ret_val = simple_read_from_buffer(buf, len, ppos, "1\n", 2);
	else
		ret_val = simple_read_from_buffer(buf, len, ppos, "0\n", 2);

	return ret_val;
}

/*
 * struct fops_protected_debug_mode - "protected_debug_mode" debugfs fops
 *
 * Contains the file operations for the "protected_debug_mode" debugfs file
 */
static const struct file_operations fops_protected_debug_mode = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = debugfs_protected_debug_mode_read,
	.llseek = default_llseek,
};

static int kbase_device_debugfs_heap_reclaim_offslot_show(struct seq_file *sfile, void *data)
{
	struct kbase_csf_heap_reclaim_offslot *const setting = sfile->private;

	CSTD_UNUSED(data);

	seq_printf(sfile, "%u %u\n", setting->timeout_ms, setting->pages);

	return 0;
}

static ssize_t kbase_device_debugfs_heap_reclaim_offslot_write(struct file *file,
							       const char __user *ubuf,
							       size_t count, loff_t *ppos)
{
	const struct seq_file *const sfile = (struct seq_file *)file->private_data;
	struct kbase_csf_heap_reclaim_offslot *const setting = sfile->private;
	u32 read_len, timeout_ms, pages;
	char kbuf[32];
	char *kbuf_ptr;
	char *token;

	CSTD_UNUSED(ppos);

	read_len = count < (sizeof(kbuf) - 1) ? count : (sizeof(kbuf) - 1);
	if (copy_from_user(kbuf, ubuf, read_len))
		return -EFAULT;
	kbuf[read_len] = '\0';

	kbuf_ptr = kbuf;
	token = strsep(&kbuf_ptr, " ");
	if (token == NULL || kstrtou32(token, 10, &timeout_ms) < 0)
		return -EINVAL;
	token = strsep(&kbuf_ptr, " ");
	if (token == NULL || kstrtou32(token, 10, &pages) < 0)
		return -EINVAL;

	setting->timeout_ms = timeout_ms;
	setting->pages = pages;

	return count;
}

static int kbase_device_debugfs_heap_reclaim_offslot_open(struct inode *in, struct file *file)
{
	return single_open(file, kbase_device_debugfs_heap_reclaim_offslot_show, in->i_private);
}

static const struct file_operations kbase_device_debugfs_heap_reclaim_offslot_fops = {
	.owner = THIS_MODULE,
	.open = kbase_device_debugfs_heap_reclaim_offslot_open,
	.read = seq_read,
	.write = kbase_device_debugfs_heap_reclaim_offslot_write,
	.llseek = seq_lseek,
	.release = single_release,
};

/**
 * debugfs_ctx_defaults_init - Create the default configuration of new contexts in debugfs
 * @kbdev: An instance of the GPU platform device, allocated from the probe method of the driver.
 * Return: A pointer to the last dentry that it tried to create, whether successful or not.
 *         Could be NULL or encode another error value.
 */
static struct dentry *debugfs_ctx_defaults_init(struct kbase_device *const kbdev)
{
	/* prevent unprivileged use of debug file system
	 * in old kernel version
	 */
	const mode_t mode = 0644;
	struct dentry *dentry = debugfs_create_dir("defaults", kbdev->debugfs_ctx_directory);
	struct dentry *debugfs_ctx_defaults_directory = dentry;

	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Couldn't create mali debugfs ctx defaults directory\n");
		return dentry;
	}

	debugfs_create_bool("infinite_cache", mode, debugfs_ctx_defaults_directory,
			    &kbdev->infinite_cache_active_default);

	return dentry;
}

/**
 * init_debugfs - Create device-wide debugfs directories and files for the Mali driver
 * @kbdev: An instance of the GPU platform device, allocated from the probe method of the driver.
 * Return: A pointer to the last dentry that it tried to create, whether successful or not.
 *         Could be NULL or encode another error value.
 */
static struct dentry *init_debugfs(struct kbase_device *kbdev)
{
	struct dentry *dentry = debugfs_create_dir(kbdev->devname, NULL);

	kbdev->mali_debugfs_directory = dentry;
	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Couldn't create mali debugfs directory: %s\n", kbdev->devname);
		return dentry;
	}

	dentry = debugfs_create_dir("ctx", kbdev->mali_debugfs_directory);
	kbdev->debugfs_ctx_directory = dentry;
	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Couldn't create mali debugfs ctx directory\n");
		return dentry;
	}

	dentry = debugfs_create_dir("instrumentation", kbdev->mali_debugfs_directory);
	kbdev->debugfs_instr_directory = dentry;
	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Couldn't create mali debugfs instrumentation directory\n");
		return dentry;
	}

	kbasep_regs_history_debugfs_init(kbdev);

	kbase_debug_csf_fault_debugfs_init(kbdev);

	kbasep_gpu_memory_debugfs_init(kbdev);
	kbase_as_fault_debugfs_init(kbdev);
#ifdef CONFIG_MALI_PRFCNT_SET_SELECT_VIA_DEBUG_FS
	kbase_instr_backend_debugfs_init(kbdev);
#endif
	kbase_pbha_debugfs_init(kbdev);
	kbase_gpu_timestamp_offset_debugfs_init(kbdev);
	kbase_dev_mem_pool_debugfs_init(kbdev->mali_debugfs_directory, kbdev);

	/* fops_* variables created by invocations of macro
	 * MAKE_QUIRK_ACCESSORS() above.
	 */
	dentry = debugfs_create_file("quirks_sc", 0644, kbdev->mali_debugfs_directory, kbdev,
				     &fops_sc_quirks);
	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Unable to create quirks_sc debugfs entry\n");
		return dentry;
	}

	dentry = debugfs_create_file("quirks_tiler", 0644, kbdev->mali_debugfs_directory, kbdev,
				     &fops_tiler_quirks);
	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Unable to create quirks_tiler debugfs entry\n");
		return dentry;
	}

	dentry = debugfs_create_file("quirks_mmu", 0644, kbdev->mali_debugfs_directory, kbdev,
				     &fops_mmu_quirks);
	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Unable to create quirks_mmu debugfs entry\n");
		return dentry;
	}

	dentry = debugfs_create_file("quirks_gpu", 0644, kbdev->mali_debugfs_directory, kbdev,
				     &fops_gpu_quirks);
	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Unable to create quirks_gpu debugfs entry\n");
		return dentry;
	}

	if (kbase_csf_dev_has_nx(kbdev)) {
		dentry = debugfs_create_file("quirks_nx", 0644, kbdev->mali_debugfs_directory,
					     kbdev, &fops_nx_quirks);
		if (IS_ERR_OR_NULL(dentry)) {
			dev_err(kbdev->dev, "Unable to create quirks_nx debugfs entry\n");
			return dentry;
		}

		if (kbase_csf_nx_control_debugfs_init(kbdev))
			return NULL;
	}

	dentry = debugfs_ctx_defaults_init(kbdev);
	if (IS_ERR_OR_NULL(dentry))
		return dentry;

	if (kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_PROTECTED_DEBUG_MODE)) {
		dentry = debugfs_create_file("protected_debug_mode", 0444,
					     kbdev->mali_debugfs_directory, kbdev,
					     &fops_protected_debug_mode);
		if (IS_ERR_OR_NULL(dentry)) {
			dev_err(kbdev->dev,
				"Unable to create protected_debug_mode debugfs entry\n");
			return dentry;
		}
	}

	dentry = debugfs_create_file("reset", 0644, kbdev->mali_debugfs_directory, kbdev,
				     &fops_trigger_reset);
	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Unable to create reset debugfs entry\n");
		return dentry;
	}

	{
		struct kbase_csf_scheduler *const scheduler = &kbdev->csf.scheduler;
		struct kbase_csf_sched_heap_reclaim_mgr *const mgr = &scheduler->reclaim_mgr;

		dentry = debugfs_create_file("heap_reclaim_offslot", 0644,
					     kbdev->mali_debugfs_directory, &mgr->offslot_setting,
					     &kbase_device_debugfs_heap_reclaim_offslot_fops);
		if (IS_ERR_OR_NULL(dentry)) {
			dev_err(kbdev->dev,
				"Unable to create heap_reclaim_offslot debugfs entry\n");
			return dentry;
		}
	}

	kbase_ktrace_debugfs_init(kbdev);

#ifdef CONFIG_MALI_DEVFREQ
#if IS_ENABLED(CONFIG_DEVFREQ_THERMAL)
	if (kbdev->devfreq)
		kbase_ipa_debugfs_init(kbdev);
#endif /* CONFIG_DEVFREQ_THERMAL */
#endif /* CONFIG_MALI_DEVFREQ */

	kbase_dvfs_status_debugfs_init(kbdev);
	kbasep_xr_debugfs_init(kbdev);

	return dentry;
}

int kbase_device_debugfs_init(struct kbase_device *kbdev)
{
	struct dentry *dentry = init_debugfs(kbdev);

	if (IS_ERR_OR_NULL(dentry)) {
		debugfs_remove_recursive(kbdev->mali_debugfs_directory);
		return IS_ERR(dentry) ? PTR_ERR(dentry) : -ENOMEM;
	}
	return 0;
}

void kbase_device_debugfs_term(struct kbase_device *kbdev)
{
	debugfs_remove_recursive(kbdev->mali_debugfs_directory);
}
#endif /* CONFIG_DEBUG_FS */

#if IS_ENABLED(CONFIG_PROC_FS)
int kbase_device_procfs_init(struct kbase_device *kbdev)
{
	struct proc_dir_entry *entry = kbasep_gpu_memory_procfs_init(kbdev);

	if (IS_ERR_OR_NULL(entry)) {
		dev_err(kbdev->dev, "Unable to create proc gpu_memory entry\n");
		return IS_ERR(entry) ? PTR_ERR(entry) : -ENOMEM;
	}
	return 0;
}

void kbase_device_procfs_term(struct kbase_device *kbdev)
{
	CSTD_UNUSED(kbdev);
	kbasep_gpu_memory_procfs_exit();
}
#endif /* CONFIG_DEBUG_FS */

/**
 * kbase_device_normalize_coherency_bitmap - Update the supported coherency
 * bitmap for devices where the flags were incorrectly documented.
 *
 * @kbdev: Kbase device
 *
 * (COHERENCY_ACE_LITE | COHERENCY_ACE) was incorrectly documented for tMIx,
 * so force the correct value here.
 *
 * Return: u32 bitmap of the supported coherency modes.
 */
static u32 kbase_device_normalize_coherency_bitmap(struct kbase_device *kbdev)
{
	u32 supported_coherency_bitmap = kbdev->gpu_props.coherency_mode;

	if ((kbdev->gpu_props.gpu_id.product_model == GPU_ID_PRODUCT_TMIX) &&
	    (supported_coherency_bitmap == COHERENCY_FEATURE_BIT(COHERENCY_ACE)))
		supported_coherency_bitmap |= COHERENCY_FEATURE_BIT(COHERENCY_ACE_LITE);

	return supported_coherency_bitmap;
}

/**
 * kbase_device_supports_coherency_mode - Check if the GPU supports a coherency mode.
 *
 * @kbdev:          Kbase device instance.
 * @coherency_mode: Bitmask of requested coherency modes.
 *
 * The coherency interfaces supported by the individual GPU vary based on the
 * hardware revision and architecture. For instance:
 * * JM supports both ACE and ACE-lite.
 * * CSF supports ACE-lite only.
 * * Some GPUs explicitly don't support it
 *
 * Return: boolean indicating whether the current GPU supports the
 * coherency mode.
 */
static bool kbase_device_supports_coherency_mode(struct kbase_device *kbdev, u32 coherency_mode)
{
	u32 supported_coherency_bitmap = kbase_device_normalize_coherency_bitmap(kbdev);

	/* In the case of invalid flags specified from the DT node, we want to exit
	 * early.
	 */
	if (coherency_mode > COHERENCY_NONE) {
		dev_warn(kbdev->dev, "Ignoring unsupported coherency mode %u set from dtb",
			 coherency_mode);
		return false;
	}

	/* ACE coherency is a little different, since it is explicitly not supported
	 * on CSF GPUs.
	 */
	if (coherency_mode == COHERENCY_ACE) {
		if (!IS_ENABLED(CONFIG_MALI_NO_MALI)) {
			dev_err(kbdev->dev,
				"ACE coherency not supported on CSF, wrong DT configuration");
			return false;
		}
	}

	/* Finally, we need to know if the hardware supports it at all. */
	if (!(supported_coherency_bitmap & COHERENCY_FEATURE_BIT(coherency_mode))) {
		dev_warn(kbdev->dev, "Device does not support coherency mode %u set from dtb",
			 coherency_mode);
		return false;
	}

	return true;
}

int kbase_device_coherency_init(struct kbase_device *kbdev)
{
	int err = 0;

	kbdev->system_coherency = COHERENCY_NONE;

	/* device tree may override the coherency */
	if (IS_ENABLED(CONFIG_OF)) {
		u32 override_coherency;
		const void *coherency_override_dts;
		bool dma_coherent;

		/* treat "dma-coherency" as a synonym for ACE-lite */
		dma_coherent = of_dma_is_coherent(kbdev->dev->of_node);
		coherency_override_dts =
			of_get_property(kbdev->dev->of_node, "system-coherency", NULL);

		/* If there's no override, then we can skip the rest of the checks, and
		 * keep the default value of no coherency.
		 */
		if (!coherency_override_dts && !dma_coherent)
			goto early_exit;

		if (coherency_override_dts)
			override_coherency = be32_to_cpup(coherency_override_dts);
		else
			override_coherency = COHERENCY_ACE_LITE;

		if (dma_coherent && override_coherency != COHERENCY_ACE_LITE) {
			dev_err(kbdev->dev,
				"system-coherency needs to be 0 when dma-coherent is set!");
			err = -EINVAL;
			goto early_exit;
		}

		if (!kbase_device_supports_coherency_mode(kbdev, override_coherency)) {
			err = -EINVAL;
			goto early_exit;
		}

		kbdev->system_coherency = override_coherency;

		dev_info(kbdev->dev, "Using coherency mode %u set from dtb", override_coherency);
	}
early_exit:
	kbdev->gpu_props.coherency_mode = kbdev->system_coherency;

	return err;
}

int kbase_nx_ee_pwr_allow_masks_init(struct kbase_device *const kbdev)
{
	const u64 default_mask = GENMASK_ULL(63, 0);

	u64 nx_pwr_allow_mask;
	u64 ee_pwr_allow_mask;

	if (!kbase_csf_dev_has_nx(kbdev))
		dev_dbg(kbdev->dev, "Skipping read of pwr-allow-masks: GPU has no nx\n");

	if (kbase_csf_dev_has_nx(kbdev) && !IS_ENABLED(CONFIG_MALI_NO_MALI)) {
		if (IS_ENABLED(CONFIG_OF)) {
			const int err_read_nx = of_property_read_u64(
				kbdev->dev->of_node, "nx-pwr-allow-mask", &nx_pwr_allow_mask);
			const int err_read_ee = of_property_read_u64(
				kbdev->dev->of_node, "ee-pwr-allow-mask", &ee_pwr_allow_mask);

			if (err_read_nx && err_read_ee) {
				kbdev->csf.nx_pwr_allow_mask = default_mask;
				kbdev->csf.ee_pwr_allow_mask = default_mask;
				dev_info(
					kbdev->dev,
					"No DTB entries provided for 'nx-pwr-allow-mask' and 'ee-pwr-allow-mask'. Using defaults.");
				return 0;
			}

			if (err_read_nx) {
				dev_err(kbdev->dev, "DTB entry 'nx-pwr-allow-mask' not provided.");
				return -EINVAL;
			}
			if (err_read_ee) {
				dev_err(kbdev->dev, "DTB entry 'ee-pwr-allow-mask' not provided.");
				return -EINVAL;
			}

			if (nx_pwr_allow_mask == default_mask &&
			    ee_pwr_allow_mask != default_mask) {
				dev_err(kbdev->dev,
					"DTB entry 'nx-pwr-allow-mask' cannot be default when 'ee-pwr-allow-mask' is non-default.");
				return -EINVAL;
			}
			if (ee_pwr_allow_mask == default_mask &&
			    nx_pwr_allow_mask != default_mask) {
				dev_err(kbdev->dev,
					"DTB entry 'ee-pwr-allow-mask' cannot be default when 'nx-pwr-allow-mask' is non-default.");
				return -EINVAL;
			}

			if (nx_pwr_allow_mask & ~kbdev->gpu_props.neural_present &&
			    nx_pwr_allow_mask != default_mask) {
				dev_err(kbdev->dev,
					"DTB entry 'nx-pwr-allow-mask' is 0x%016llx. It is not a subset of NEURAL_PRESENT (0x%016llx), and is non-default.",
					nx_pwr_allow_mask, kbdev->gpu_props.neural_present);
				return -EINVAL;
			}

			if (ee_pwr_allow_mask & ~kbdev->gpu_props.shader_present &&
			    ee_pwr_allow_mask != default_mask) {
				dev_err(kbdev->dev,
					"DTB entry 'ee-pwr-allow-mask' is 0x%016llx. It is not a subset of SHADER_PRESENT (0x%016llx), and is non-default.",
					ee_pwr_allow_mask, kbdev->gpu_props.shader_present);
				return -EINVAL;
			}
		} else {
			kbdev->csf.nx_pwr_allow_mask = default_mask;
			kbdev->csf.ee_pwr_allow_mask = default_mask;
			dev_info(
				kbdev->dev,
				"CONFIG_OF disabled. Cannot read DTB entries for 'nx-pwr-allow-mask' and 'ee-pwr-allow-mask'. Using defaults.");
			return 0;
		}

		kbdev->csf.nx_pwr_allow_mask = nx_pwr_allow_mask;
		kbdev->csf.ee_pwr_allow_mask = ee_pwr_allow_mask;
		dev_info(kbdev->dev, "Using 'nx-pwr-allow-mask' 0x%016llx set from DTB.",
			 kbdev->csf.nx_pwr_allow_mask);
		dev_info(kbdev->dev, "Using 'ee-pwr-allow-mask' 0x%016llx set from DTB.",
			 kbdev->csf.ee_pwr_allow_mask);
	}

	return 0;
}


bool kbasep_adjust_prioritized_process(struct kbase_device *kbdev, bool add, uint32_t tgid)
{
	struct kbase_context *kctx;
	bool found_contexts = false;

	mutex_lock(&kbdev->kctx_list_lock);
	list_for_each_entry(kctx, &kbdev->kctx_list, kctx_list_link) {
		if (kctx->tgid == tgid) {
			if (add)
				dev_dbg(kbdev->dev,
					"Adding context %pK of process %u to prioritized list\n",
					(void *)kctx, tgid);
			else
				dev_dbg(kbdev->dev,
					"Removing context %pK of process %u from prioritized list\n",
					(void *)kctx, tgid);
			atomic_set(&kctx->prioritized, add);
			found_contexts = true;
		}
	}
	mutex_unlock(&kbdev->kctx_list_lock);

	if (found_contexts)
		kbase_csf_scheduler_kick(kbdev);

	return found_contexts;
}

static ssize_t add_prioritized_process_store(struct device *dev, struct device_attribute *attr,
					     const char *buf, size_t count)
{
	struct kbase_device *kbdev;
	int ret;
	unsigned int tgid;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = kstrtouint(buf, 0, &tgid);
	if (ret || tgid == 0) {
		dev_err(kbdev->dev, "Invalid PID specified\n");
		return -EINVAL;
	}

	if (unlikely(!kbasep_adjust_prioritized_process(kbdev, true, tgid))) {
		dev_err(kbdev->dev, "Non-existent PID specified\n");
		return -EINVAL;
	}

	return count;
}

static DEVICE_ATTR_WO(add_prioritized_process);

static ssize_t remove_prioritized_process_store(struct device *dev, struct device_attribute *attr,
						const char *buf, size_t count)
{
	struct kbase_device *kbdev;
	int ret;
	unsigned int tgid;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = kstrtouint(buf, 0, &tgid);
	if (ret || tgid == 0) {
		dev_err(kbdev->dev, "Invalid PID specified\n");
		return -EINVAL;
	}

	if (unlikely(!kbasep_adjust_prioritized_process(kbdev, false, tgid))) {
		dev_err(kbdev->dev, "Non-existent PID specified\n");
		return -EINVAL;
	}

	return count;
}

static DEVICE_ATTR_WO(remove_prioritized_process);

/**
 * csg_scheduling_period_store - Store callback for the csg_scheduling_period
 * sysfs file.
 * @dev:   The device with sysfs file is for
 * @attr:  The attributes of the sysfs file
 * @buf:   The value written to the sysfs file
 * @count: The number of bytes written to the sysfs file
 *
 * This function is called when the csg_scheduling_period sysfs file is written
 * to. It checks the data written, and if valid updates the reset timeout.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t csg_scheduling_period_store(struct device *dev, struct device_attribute *attr,
					   const char *buf, size_t count)
{
	struct kbase_device *kbdev;
	int ret;
	unsigned int csg_scheduling_period;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = kstrtouint(buf, 0, &csg_scheduling_period);
	if (ret || csg_scheduling_period == 0) {
		dev_err(kbdev->dev,
			"Couldn't process csg_scheduling_period write operation.\n"
			"Use format 'csg_scheduling_period_ms', and csg_scheduling_period_ms > 0\n");
		return -EINVAL;
	}

	kbase_csf_scheduler_lock(kbdev);
	kbdev->csf.scheduler.csg_scheduling_period_ms = csg_scheduling_period;
	dev_dbg(kbdev->dev, "CSG scheduling period: %ums\n", csg_scheduling_period);
	kbase_csf_scheduler_unlock(kbdev);

	return (ssize_t)count;
}

/**
 * csg_scheduling_period_show - Show callback for the csg_scheduling_period
 * sysfs entry.
 * @dev:  The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf:  The output buffer to receive the GPU information.
 *
 * This function is called to get the current reset timeout.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t csg_scheduling_period_show(struct device *dev, struct device_attribute *attr,
					  char *const buf)
{
	struct kbase_device *kbdev;
	ssize_t ret;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = scnprintf(buf, PAGE_SIZE, "%u\n", kbdev->csf.scheduler.csg_scheduling_period_ms);

	return ret;
}

static DEVICE_ATTR_RW(csg_scheduling_period);

/**
 * fw_timeout_store - Store callback for the fw_timeout sysfs file.
 * @dev:   The device with sysfs file is for
 * @attr:  The attributes of the sysfs file
 * @buf:   The value written to the sysfs file
 * @count: The number of bytes written to the sysfs file
 *
 * This function is called when the fw_timeout sysfs file is written to. It
 * checks the data written, and if valid updates the reset timeout.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t fw_timeout_store(struct device *dev, struct device_attribute *attr, const char *buf,
				size_t count)
{
	struct kbase_device *kbdev;
	int ret;
	unsigned int fw_timeout;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = kstrtouint(buf, 0, &fw_timeout);
	if (ret || fw_timeout == 0) {
		dev_err(kbdev->dev,
			"Couldn't process fw_timeout write operation.\n"
			"Use format 'fw_timeout_ms', and fw_timeout_ms > 0\n"
			"Default fw_timeout: %u",
			kbase_get_timeout_ms(kbdev, CSF_FIRMWARE_TIMEOUT));
		return -EINVAL;
	}

	kbase_csf_scheduler_lock(kbdev);
	kbase_device_set_timeout_ms(kbdev, CSF_FIRMWARE_TIMEOUT, fw_timeout);
	kbase_csf_scheduler_unlock(kbdev);
	dev_dbg(kbdev->dev, "Firmware timeout: %ums\n", fw_timeout);

	return (ssize_t)count;
}

/**
 * fw_timeout_show - Show callback for the firmware timeout sysfs entry.
 * @dev:  The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf:  The output buffer to receive the GPU information.
 *
 * This function is called to get the current reset timeout.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t fw_timeout_show(struct device *dev, struct device_attribute *attr, char *const buf)
{
	struct kbase_device *kbdev;
	ssize_t ret;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	ret = scnprintf(buf, PAGE_SIZE, "%u\n", kbase_get_timeout_ms(kbdev, CSF_FIRMWARE_TIMEOUT));

	return ret;
}

static DEVICE_ATTR_RW(fw_timeout);

/**
 * idle_hysteresis_time_store - Store callback for CSF idle_hysteresis_time
 *                            sysfs file.
 * @dev:   The device with sysfs file is for
 * @attr:  The attributes of the sysfs file
 * @buf:   The value written to the sysfs file
 * @count: The number of bytes written to the sysfs file
 *
 * This function is called when the idle_hysteresis_time sysfs file is
 * written to.
 *
 * This file contains values of the idle hysteresis duration.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t idle_hysteresis_time_store(struct device *dev, struct device_attribute *attr,
					  const char *buf, size_t count)
{
	struct kbase_device *kbdev;
	u32 dur_us = 0;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	if (kstrtou32(buf, 0, &dur_us)) {
		dev_err(kbdev->dev, "Couldn't process idle_hysteresis_time write operation.\n"
				    "Use format <idle_hysteresis_time>\n");
		return -EINVAL;
	}

	/* In sysFs, The unit of the input value of idle_hysteresis_time is us.
	 * But the unit of the input parameter of this function is ns, so multiply by 1000
	 */
	kbase_csf_firmware_set_gpu_idle_hysteresis_time(kbdev, (u64)dur_us * NSEC_PER_USEC);

	return (ssize_t)count;
}

/**
 * idle_hysteresis_time_show - Show callback for CSF idle_hysteresis_time
 *                             sysfs entry.
 * @dev:  The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf:  The output buffer to receive the GPU information.
 *
 * This function is called to get the current idle hysteresis duration in us.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t idle_hysteresis_time_show(struct device *dev, struct device_attribute *attr,
					 char *const buf)
{
	struct kbase_device *kbdev;
	ssize_t ret;
	u64 dur_us;

	CSTD_UNUSED(attr);

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	/* The unit of return value of idle_hysteresis_time_show is us, So divide by 1000 */
	dur_us = div_u64(kbase_csf_firmware_get_gpu_idle_hysteresis_time(kbdev), NSEC_PER_USEC);
	ret = scnprintf(buf, PAGE_SIZE, "%u\n", (u32)dur_us);

	return ret;
}

static DEVICE_ATTR_RW(idle_hysteresis_time);

/**
 * idle_hysteresis_time_ns_store - Store callback for CSF
 *                     idle_hysteresis_time_ns sysfs file.
 *
 * @dev:   The device with sysfs file is for
 * @attr:  The attributes of the sysfs file
 * @buf:   The value written to the sysfs file
 * @count: The number of bytes written to the sysfs file
 *
 * This function is called when the idle_hysteresis_time_ns sysfs
 * file is written to.
 *
 * This file contains values of the idle hysteresis duration in ns.
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t idle_hysteresis_time_ns_store(struct device *dev, struct device_attribute *attr,
					     const char *buf, size_t count)
{
	struct kbase_device *kbdev;
	u64 dur_ns = 0;

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	if (kstrtou64(buf, 0, &dur_ns)) {
		dev_err(kbdev->dev, "Couldn't process idle_hysteresis_time_ns write operation.\n"
				    "Use format <idle_hysteresis_time_ns>\n");
		return -EINVAL;
	}

	kbase_csf_firmware_set_gpu_idle_hysteresis_time(kbdev, dur_ns);

	return count;
}

/**
 * idle_hysteresis_time_ns_show - Show callback for CSF
 *                  idle_hysteresis_time_ns sysfs entry.
 *
 * @dev:  The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf:  The output buffer to receive the GPU information.
 *
 * This function is called to get the current idle hysteresis duration in ns.
 *
 * Return: The number of bytes output to @buf.
 */
static ssize_t idle_hysteresis_time_ns_show(struct device *dev, struct device_attribute *attr,
					    char *const buf)
{
	struct kbase_device *kbdev;
	ssize_t ret;
	u64 dur_ns;

	kbdev = to_kbase_device(dev);
	if (!kbdev)
		return -ENODEV;

	dur_ns = kbase_csf_firmware_get_gpu_idle_hysteresis_time(kbdev);
	ret = scnprintf(buf, PAGE_SIZE, "%llu\n", dur_ns);

	return ret;
}

static DEVICE_ATTR_RW(idle_hysteresis_time_ns);

/**
 * mcu_shader_pwroff_timeout_show - Get the MCU shader Core power-off time value.
 *
 * @dev:  The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf:  The output buffer for the sysfs file contents
 *
 * Get the internally recorded MCU shader Core power-off (nominal) timeout value.
 * The unit of the value is in micro-seconds.
 *
 * Return: The number of bytes output to @buf if the
 *         function succeeded. A Negative value on failure.
 */
static ssize_t mcu_shader_pwroff_timeout_show(struct device *dev, struct device_attribute *attr,
					      char *const buf)
{
	struct kbase_device *kbdev = dev_get_drvdata(dev);
	u64 pwroff_us;

	CSTD_UNUSED(attr);

	if (!kbdev)
		return -ENODEV;

	/* The unit of return value of the function is us, So divide by 1000 */
	pwroff_us = div_u64(kbase_csf_firmware_get_mcu_core_pwroff_time(kbdev), NSEC_PER_USEC);
	return scnprintf(buf, PAGE_SIZE, "%u\n", (u32)pwroff_us);
}

/**
 * mcu_shader_pwroff_timeout_store - Set the MCU shader core power-off time value.
 *
 * @dev:   The device with sysfs file is for
 * @attr:  The attributes of the sysfs file
 * @buf:   The value written to the sysfs file
 * @count: The number of bytes to write to the sysfs file
 *
 * The duration value (unit: micro-seconds) for configuring MCU Shader Core
 * timer, when the shader cores' power transitions are delegated to the
 * MCU (normal operational mode)
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t mcu_shader_pwroff_timeout_store(struct device *dev, struct device_attribute *attr,
					       const char *buf, size_t count)
{
	struct kbase_device *kbdev = dev_get_drvdata(dev);
	u32 dur_us;

	const struct kbase_pm_policy *current_policy;
	bool always_on;

	CSTD_UNUSED(attr);

	if (!kbdev)
		return -ENODEV;

	if (kstrtou32(buf, 0, &dur_us))
		return -EINVAL;

	current_policy = kbase_pm_get_policy(kbdev);
	always_on = current_policy == &kbase_pm_always_on_policy_ops;
	if (dur_us == 0 && !always_on)
		return -EINVAL;

	/* In sysFs, The unit of the input value of mcu_shader_pwroff_timeout is us.
	 * But the unit of the input parameter of this function is ns, so multiply by 1000
	 */
	kbase_csf_firmware_set_mcu_core_pwroff_time(kbdev, (u64)dur_us * NSEC_PER_USEC);

	return (ssize_t)count;
}

static DEVICE_ATTR_RW(mcu_shader_pwroff_timeout);

/**
 * mcu_shader_pwroff_timeout_ns_show - Get the MCU shader Core power-off time value.
 *
 * @dev:  The device this sysfs file is for.
 * @attr: The attributes of the sysfs file.
 * @buf:  The output buffer for the sysfs file contents
 *
 * Get the internally recorded MCU shader Core power-off (nominal) timeout value.
 * The unit of the value is in nanoseconds.
 *
 * Return: The number of bytes output to @buf if the
 *         function succeeded. A Negative value on failure.
 */
static ssize_t mcu_shader_pwroff_timeout_ns_show(struct device *dev, struct device_attribute *attr,
						 char *const buf)
{
	struct kbase_device *kbdev = dev_get_drvdata(dev);
	u64 pwroff_ns;

	if (!kbdev)
		return -ENODEV;

	pwroff_ns = kbase_csf_firmware_get_mcu_core_pwroff_time(kbdev);
	return scnprintf(buf, PAGE_SIZE, "%llu\n", pwroff_ns);
}

/**
 * mcu_shader_pwroff_timeout_ns_store - Set the MCU shader core power-off time value.
 *
 * @dev:   The device with sysfs file is for
 * @attr:  The attributes of the sysfs file
 * @buf:   The value written to the sysfs file
 * @count: The number of bytes to write to the sysfs file
 *
 * The duration value (unit: nanoseconds) for configuring MCU Shader Core
 * timer, when the shader cores' power transitions are delegated to the
 * MCU (normal operational mode)
 *
 * Return: @count if the function succeeded. An error code on failure.
 */
static ssize_t mcu_shader_pwroff_timeout_ns_store(struct device *dev, struct device_attribute *attr,
						  const char *buf, size_t count)
{
	struct kbase_device *kbdev = dev_get_drvdata(dev);
	u64 dur_ns;

	const struct kbase_pm_policy *current_policy;
	bool always_on;

	if (!kbdev)
		return -ENODEV;

	if (kstrtou64(buf, 0, &dur_ns))
		return -EINVAL;

	current_policy = kbase_pm_get_policy(kbdev);
	always_on = current_policy == &kbase_pm_always_on_policy_ops;
	if (dur_ns == 0 && !always_on)
		return -EINVAL;

	kbase_csf_firmware_set_mcu_core_pwroff_time(kbdev, dur_ns);

	return count;
}

static DEVICE_ATTR_RW(mcu_shader_pwroff_timeout_ns);

static struct attribute *kbase_scheduling_attrs[] = { NULL };
static struct attribute *kbase_core_mask_attrs[] = { &dev_attr_core_mask.attr, NULL };

static struct attribute *kbase_attrs[] = {
#ifdef CONFIG_MALI_DEBUG
	&dev_attr_debug_command.attr,
#endif
	&dev_attr_gpuinfo.attr,
	&dev_attr_dvfs_period.attr,
	&dev_attr_pm_poweroff.attr,
	&dev_attr_reset_timeout.attr,
	&dev_attr_csg_scheduling_period.attr,
	&dev_attr_add_prioritized_process.attr,
	&dev_attr_remove_prioritized_process.attr,
	&dev_attr_fw_timeout.attr,
	&dev_attr_idle_hysteresis_time.attr,
	&dev_attr_idle_hysteresis_time_ns.attr,
	&dev_attr_mcu_shader_pwroff_timeout.attr,
	&dev_attr_mcu_shader_pwroff_timeout_ns.attr,
	&dev_attr_power_policy.attr,
#if IS_ENABLED(CONFIG_MALI_XR_VIRTUAL_DEVFREQ)
	&dev_attr_vfreq_status.attr,
#endif
	NULL
};

static const struct attribute_group kbase_core_mask_attr_group = {
	.attrs = kbase_core_mask_attrs,
};

#define SYSFS_SCHEDULING_GROUP "scheduling"
static const struct attribute_group kbase_scheduling_attr_group = {
	.name = SYSFS_SCHEDULING_GROUP,
	.attrs = kbase_scheduling_attrs,
};

static const struct attribute_group kbase_attr_group = {
	.attrs = kbase_attrs,
};

int kbase_sysfs_init(struct kbase_device *kbdev)
{
	int err = 0;

	kbdev->mdev.minor = MISC_DYNAMIC_MINOR;
	kbdev->mdev.name = kbdev->devname;
	kbdev->mdev.fops = &kbase_fops;
	kbdev->mdev.parent = get_device(kbdev->dev);
	kbdev->mdev.mode = 0666;

	err = sysfs_create_group(&kbdev->dev->kobj, &kbase_attr_group);
	if (err)
		return err;

	err = sysfs_create_group(&kbdev->dev->kobj, &kbase_scheduling_attr_group);
	if (err) {
		dev_err(kbdev->dev, "Creation of %s sysfs group failed", SYSFS_SCHEDULING_GROUP);
		sysfs_remove_group(&kbdev->dev->kobj, &kbase_attr_group);
		return err;
	}

	if (!kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_EXTERNAL_IPA_DEVFREQ)) {
		/* kbase controls the core mask. For later archs, it's done by the governor. */
		err = sysfs_create_group(&kbdev->dev->kobj, &kbase_core_mask_attr_group);
		if (err) {
			dev_err(kbdev->dev, "Creation of core_mask sysfs group failed");
			sysfs_remove_group(&kbdev->dev->kobj, &kbase_scheduling_attr_group);
			sysfs_remove_group(&kbdev->dev->kobj, &kbase_attr_group);
			return err;
		}
	}

	INIT_LIST_HEAD(&kbdev->sysfs_tgid_list);
	mutex_init(&kbdev->sysfs_tgid_lock);

	kbdev->sysfs_ctx_kobj = kobject_create_and_add("ctx", &kbdev->dev->kobj);
	if (!kbdev->sysfs_ctx_kobj)
		dev_warn(kbdev->dev, "Creation of ctx sysfs directory failed");

	return err;
}

void kbase_sysfs_term(struct kbase_device *kbdev)
{
	if (kbdev->sysfs_ctx_kobj)
		kobject_put(kbdev->sysfs_ctx_kobj);

	sysfs_remove_group(&kbdev->dev->kobj, &kbase_scheduling_attr_group);
	sysfs_remove_group(&kbdev->dev->kobj, &kbase_attr_group);

	if (!kbase_hw_has_feature(kbdev, KBASE_HW_FEATURE_EXTERNAL_IPA_DEVFREQ))
		sysfs_remove_group(&kbdev->dev->kobj, &kbase_core_mask_attr_group);

	put_device(kbdev->dev);
}

#if (KERNEL_VERSION(6, 11, 0) > LINUX_VERSION_CODE)
static int kbase_platform_device_remove(struct platform_device *pdev)
#else
static void kbase_platform_device_remove(struct platform_device *pdev)
#endif
{
	struct kbase_device *kbdev = to_kbase_device(&pdev->dev);

	if (likely(kbdev)) {
		kbase_device_term(kbdev);
		dev_set_drvdata(kbdev->dev, NULL);
		kbase_device_free(kbdev);
	}

#if (KERNEL_VERSION(6, 11, 0) > LINUX_VERSION_CODE)
	return 0;
#endif
}

void kbase_backend_devfreq_term(struct kbase_device *kbdev)
{
#ifdef CONFIG_MALI_DEVFREQ
	if (kbdev->devfreq)
		kbase_devfreq_term(kbdev);
#endif
}

int kbase_backend_devfreq_init(struct kbase_device *kbdev)
{
#ifdef CONFIG_MALI_DEVFREQ
	/* Devfreq uses hardware counters, so must be initialized after it. */
	int err = kbase_devfreq_init(kbdev);

	if (err)
		dev_err(kbdev->dev, "Continuing without devfreq\n");
#endif /* CONFIG_MALI_DEVFREQ */
	return 0;
}

static int kbase_platform_device_probe(struct platform_device *pdev)
{
	struct kbase_device *kbdev;
	int err = 0;

	mali_kbase_print_cs_experimental();

	kbdev = kbase_device_alloc();
	if (!kbdev) {
		dev_err(&pdev->dev, "Allocate device failed\n");
		return -ENOMEM;
	}

	kbdev->dev = &pdev->dev;

#if IS_ENABLED(CONFIG_REGULATOR)
#if (KERNEL_VERSION(6, 0, 0) <= LINUX_VERSION_CODE)
	kbdev->token = -EPERM;
#endif /* (KERNEL_VERSION(6, 0, 0) <= LINUX_VERSION_CODE) */
#endif /* IS_ENABLED(CONFIG_REGULATOR) */

	dev_set_drvdata(kbdev->dev, kbdev);
#if (KERNEL_VERSION(5, 3, 0) <= LINUX_VERSION_CODE)
	mutex_lock(&kbase_probe_mutex);
#endif
	err = kbase_device_init(kbdev);

	if (err) {
		if (err == -EPROBE_DEFER)
			dev_info(kbdev->dev, "Device initialization Deferred\n");
		else
			dev_err(kbdev->dev, "Device initialization failed\n");

		dev_set_drvdata(kbdev->dev, NULL);
		kbase_device_free(kbdev);
#if (KERNEL_VERSION(5, 3, 0) <= LINUX_VERSION_CODE)
		mutex_unlock(&kbase_probe_mutex);
#endif
	} else {
#if (KERNEL_VERSION(6, 1, 0) <= LINUX_VERSION_CODE)
		/* Since upstream is not exporting mmap_min_addr, kbase at the
		 * moment is unable to track possible kernel changes via sysfs.
		 * Flag this out in a device info message.
		 */
		dev_info(kbdev->dev, KBASE_COMPILED_MMAP_MIN_ADDR_MSG);
#endif

		dev_info(kbdev->dev, "Probed as %s\n", dev_name(kbdev->mdev.this_device));
		if (PAGE_SHIFT != 12)
			dev_warn(kbdev->dev, "Experimental feature: %s with Page Size of %luKiB",
				 dev_name(kbdev->mdev.this_device), PAGE_SIZE / 1024);

		kbase_increment_device_id();
#if (KERNEL_VERSION(5, 3, 0) <= LINUX_VERSION_CODE)
		mutex_unlock(&kbase_probe_mutex);
#endif
	}

	return err;
}

#undef KBASEP_DEFAULT_REGISTER_HISTORY_SIZE

/**
 * kbase_device_suspend - Suspend callback from the OS.
 *
 * @dev:  The device to suspend
 *
 * This is called by Linux when the device should suspend.
 *
 * Return: A standard Linux error code on failure, 0 otherwise.
 */
static int kbase_device_suspend(struct device *dev)
{
	struct kbase_device *kbdev = to_kbase_device(dev);
	dev_info(dev, "%s +\n", __func__);
	if (!kbdev)
		return -ENODEV;

	if (kbase_pm_suspend(kbdev)) {
		dev_warn(kbdev->dev, "Abort suspend as GPU suspension failed");
		return -EBUSY;
	}

#ifdef CONFIG_MALI_MIDGARD_DVFS
	kbase_pm_metrics_stop(kbdev);
#endif

#ifdef CONFIG_MALI_DEVFREQ
	dev_dbg(dev, "Callback %s\n", __func__);
	if (kbdev->devfreq) {
		kbase_devfreq_enqueue_work(kbdev, DEVFREQ_WORK_SUSPEND);
		flush_workqueue(kbdev->devfreq_queue.workq);
	}
#endif
	return 0;
}

/**
 * kbase_device_resume - Resume callback from the OS.
 *
 * @dev:  The device to resume
 *
 * This is called by Linux when the device should resume from suspension.
 *
 * Return: A standard Linux error code
 */
static int kbase_device_resume(struct device *dev)
{
	struct kbase_device *kbdev = to_kbase_device(dev);
	dev_info(dev, "%s -\n", __func__);
	if (!kbdev)
		return -ENODEV;

	kbase_pm_resume(kbdev);

#ifdef CONFIG_MALI_MIDGARD_DVFS
	kbase_pm_metrics_start(kbdev);
#endif

#ifdef CONFIG_MALI_DEVFREQ
	dev_dbg(dev, "Callback %s\n", __func__);
	if (kbdev->devfreq)
		kbase_devfreq_enqueue_work(kbdev, DEVFREQ_WORK_RESUME);
#endif
	return 0;
}

/**
 * kbase_device_runtime_suspend - Runtime suspend callback from the OS.
 *
 * @dev:  The device to suspend
 *
 * This is called by Linux when the device should prepare for a condition in
 * which it will not be able to communicate with the CPU(s) and RAM due to
 * power management.
 *
 * Return: A standard Linux error code
 */
static int kbase_device_runtime_suspend(struct device *dev)
{
	struct kbase_device *kbdev = to_kbase_device(dev);

	if (!IS_ENABLED(CONFIG_PM))
		return 0;

	if (!kbdev)
		return -ENODEV;

	dev_dbg(dev, "Callback %s\n", __func__);
	KBASE_KTRACE_ADD(kbdev, PM_RUNTIME_SUSPEND_CALLBACK, NULL, 0);

	if (likely(kbdev->csf.scheduler.kthread_running)) {
		atomic_set(&kbdev->csf.scheduler.pending_runtime_suspend_work, true);
		/* The PM active condition is assessed after the pending runtime
		 * suspend work had been flagged. This is to plug a potential race
		 * window, where another requesting PM run thread, after having set
		 * PM active state, but unable to cancel the to be flagged suspend
		 * work from this thread. The arrangement here is to ensure the work
		 * item is cancelled on PM active, either by this thread itself, or
		 * by the other PM active request thread.
		 */
		if (kbase_pm_is_active(kbdev)) {
			atomic_set(&kbdev->csf.scheduler.pending_runtime_suspend_work, false);
			dev_dbg(kbdev->dev,
				"Ignoring RT suspend callback as the device is still active");
			return -EBUSY;
		}
		kbase_csf_scheduler_wait_for_kthread_pending_work(
			kbdev, &kbdev->csf.scheduler.pending_runtime_suspend_work);

		if (kbdev->pm.runtime_suspend_result)
			return kbdev->pm.runtime_suspend_result;
	} else if (!kbase_pm_is_active(kbdev)) {
		int const ret = kbase_pm_handle_runtime_suspend(kbdev);

		if (ret)
			return ret;
	} else
		return -EBUSY;

#ifdef CONFIG_MALI_MIDGARD_DVFS
	kbase_pm_metrics_stop(kbdev);
#endif

#ifdef CONFIG_MALI_DEVFREQ
	if (kbdev->devfreq)
		kbase_devfreq_enqueue_work(kbdev, DEVFREQ_WORK_SUSPEND);
#endif

	if (kbdev->pm.backend.callback_power_runtime_off) {
		kbdev->pm.backend.callback_power_runtime_off(kbdev);
		dev_dbg(dev, "runtime suspend\n");
	}
	return 0;
}

/**
 * kbase_device_runtime_resume - Runtime resume callback from the OS.
 *
 * @dev:  The device to suspend
 *
 * This is called by Linux when the device should go into a fully active state.
 *
 * Return: A standard Linux error code
 */

static int kbase_device_runtime_resume(struct device *dev)
{
	int ret = 0;
	struct kbase_device *kbdev = to_kbase_device(dev);

	if (!IS_ENABLED(CONFIG_PM))
		return 0;

	if (!kbdev)
		return -ENODEV;

	dev_dbg(dev, "Callback %s\n", __func__);
	KBASE_KTRACE_ADD(kbdev, PM_RUNTIME_RESUME_CALLBACK, NULL, 0);
	if (kbdev->pm.backend.callback_power_runtime_on) {
		ret = kbdev->pm.backend.callback_power_runtime_on(kbdev);
		dev_dbg(dev, "runtime resume\n");
	}

#ifdef CONFIG_MALI_MIDGARD_DVFS
	kbase_pm_metrics_start(kbdev);
#endif

#ifdef CONFIG_MALI_DEVFREQ
	if (kbdev->devfreq)
		kbase_devfreq_enqueue_work(kbdev, DEVFREQ_WORK_RESUME);
#endif

	return ret;
}

/**
 * kbase_device_runtime_idle - Runtime idle callback from the OS.
 * @dev: The device to suspend
 *
 * This is called by Linux when the device appears to be inactive and it might
 * be placed into a low power state.
 *
 * Return: 0 if device can be suspended, non-zero to avoid runtime autosuspend,
 * otherwise a standard Linux error code
 */
static int kbase_device_runtime_idle(struct device *dev)
{
	struct kbase_device *kbdev = to_kbase_device(dev);

	if (!IS_ENABLED(CONFIG_PM))
		return 0;

	if (!kbdev)
		return -ENODEV;

	dev_dbg(dev, "Callback %s\n", __func__);
	/* Use platform specific implementation if it exists. */
	if (kbdev->pm.backend.callback_power_runtime_idle)
		return kbdev->pm.backend.callback_power_runtime_idle(kbdev);

	/* Just need to update the device's last busy mark. Kernel will respect
	 * the autosuspend delay and so won't suspend the device immediately.
	 */
	pm_runtime_mark_last_busy(kbdev->dev);
	return 0;
}

/* The power management operations for the platform driver.
 */
static const struct dev_pm_ops kbase_pm_ops = {
	.suspend = kbase_device_suspend,
	.resume = kbase_device_resume,
	.runtime_suspend = kbase_device_runtime_suspend,
	.runtime_resume = kbase_device_runtime_resume,
	.runtime_idle = kbase_device_runtime_idle,
};

#if IS_ENABLED(CONFIG_OF)
static const struct of_device_id kbase_dt_ids[] = { { .compatible = "arm,malit6xx" },
						    { .compatible = "arm,mali-midgard" },
						    { .compatible = "arm,mali-bifrost" },
						    { .compatible = "arm,mali-valhall" },
						    { /* sentinel */ } };
MODULE_DEVICE_TABLE(of, kbase_dt_ids);
#endif


static struct platform_driver kbase_platform_driver = {
	.probe = kbase_platform_device_probe,
	.remove = kbase_platform_device_remove,
	.driver = {
		   .name = KBASE_DRV_NAME,
		   .pm = &kbase_pm_ops,
#if IS_ENABLED(CONFIG_OF)
		   .of_match_table = of_match_ptr(kbase_dt_ids),
#endif
		   .probe_type = PROBE_PREFER_ASYNCHRONOUS,
	},
};

#if (KERNEL_VERSION(5, 3, 0) > LINUX_VERSION_CODE) && IS_ENABLED(CONFIG_OF)
module_platform_driver(kbase_platform_driver);
#else
static int __init kbase_driver_init(void)
{
	int ret;

#if (KERNEL_VERSION(5, 3, 0) <= LINUX_VERSION_CODE)
	mutex_init(&kbase_probe_mutex);
#endif

#ifndef CONFIG_OF
	ret = kbase_platform_register();
	if (ret)
		return ret;
#endif
	ret = platform_driver_register(&kbase_platform_driver);
#ifndef CONFIG_OF
	if (ret) {
		kbase_platform_unregister();
		return ret;
	}
#endif

	return ret;
}

static void __exit kbase_driver_exit(void)
{
	platform_driver_unregister(&kbase_platform_driver);
#ifndef CONFIG_OF
	kbase_platform_unregister();
#endif
}

module_init(kbase_driver_init);
module_exit(kbase_driver_exit);
#endif
MODULE_LICENSE("GPL");
MODULE_VERSION(MALI_RELEASE_NAME " (UK version " __stringify(BASE_UK_VERSION_MAJOR) "." __stringify(
	BASE_UK_VERSION_MINOR) ")");
MODULE_SOFTDEP("pre: memory_group_manager");
MODULE_INFO(import_ns, "DMA_BUF");

#define CREATE_TRACE_POINTS
/* Create the trace points (otherwise we just get code to call a tracepoint) */
#include "mali_linux_trace.h"

#ifdef CONFIG_MALI_GATOR_SUPPORT
EXPORT_TRACEPOINT_SYMBOL_GPL(mali_job_slots_event);
EXPORT_TRACEPOINT_SYMBOL_GPL(mali_pm_status);
EXPORT_TRACEPOINT_SYMBOL_GPL(mali_page_fault_insert_pages);
EXPORT_TRACEPOINT_SYMBOL_GPL(mali_total_alloc_pages_change);

void kbase_trace_mali_pm_status(u32 dev_id, u32 event, u64 value)
{
	trace_mali_pm_status(dev_id, event, value);
}

void kbase_trace_mali_job_slots_event(u32 dev_id, u32 event, const struct kbase_context *kctx,
				      u8 atom_id)
{
	trace_mali_job_slots_event(dev_id, event, (kctx != NULL ? (u32)kctx->tgid : 0U),
				   (kctx != NULL ? (u32)kctx->pid : 0U), atom_id);
}

void kbase_trace_mali_page_fault_insert_pages(u32 dev_id, int event, u32 value)
{
	trace_mali_page_fault_insert_pages(dev_id, event, value);
}

void kbase_trace_mali_total_alloc_pages_change(u32 dev_id, long long event)
{
	trace_mali_total_alloc_pages_change(dev_id, event);
}
#endif /* CONFIG_MALI_GATOR_SUPPORT */
