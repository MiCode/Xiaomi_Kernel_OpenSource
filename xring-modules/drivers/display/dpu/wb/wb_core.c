// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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
#include <linux/module.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/interrupt.h>
#include <linux/pm_runtime.h>
#include <linux/pm_domain.h>

#include "display/xring_wb.h"
#include "dksm_chrdev.h"
#include "wb_log.h"
#include "wb_core.h"
#include "dpu_cmdlist_common.h"

/* Global device registry */
static int g_num_registered_devices;
static struct wb_device *g_registered_devices[WB_BACKEND_MAX];

///////////////////////////////////////////////////////////////////////////////
/* Device tree parsing function utils */
///////////////////////////////////////////////////////////////////////////////
/**
 * wb_iomem_remap - Remap device memory region
 * @pdev: Platform device pointer
 * @name: Name of the memory region in device tree
 * @out_info: Output structure to store memory information
 *
 * This function remaps the physical memory region of a device into kernel
 * virtual address space and stores the mapping information.
 *
 * Returns: 0 on success, negative error code on failure
 */
int wb_iomem_remap(struct platform_device *pdev, const char *name, struct wb_mem_info *out_info)
{
	void __iomem *iomem_ptr = devm_platform_ioremap_resource_byname(pdev, name);

	if (IS_ERR(iomem_ptr)) {
		WB_ERROR("Failed to ioremap: %s (err %ld)", name, PTR_ERR(iomem_ptr));
		return PTR_ERR(iomem_ptr);
	}

	const struct resource *res = platform_get_resource_byname(pdev, IORESOURCE_MEM, name);
	resource_size_t phys_addr = res->start;
	size_t mem_size = resource_size(res);

	out_info->base = iomem_ptr;
	out_info->addr = phys_addr;
	out_info->iomem_len = mem_size;
	out_info->name = name;
	WB_DEBUG("Physical base = 0x%pa, size = 0x%zx", &phys_addr, mem_size);

	return 0;
}

/**
 * wb_parse_irq_from_dt - Parse IRQ information from device tree
 * @pdev: Platform device pointer
 * @name: Name of the IRQ in device tree
 * @out_info: Output structure to store IRQ information
 *
 * This function parses IRQ information from the device tree and stores
 * it in the output structure. The ISR function pointer is initialized to NULL
 * and should be set by the caller.
 *
 * Returns: 0 on success, negative error code on failure
 */
int wb_parse_irq_from_dt(struct platform_device *pdev, const char *name, struct wb_irq_info *out_info)
{
	int ret;
	int irq_id;
	struct device_node *np = pdev->dev.of_node;

	irq_id = of_irq_get_byname(np, name);
	wb_check_and_return(irq_id <= 0, -1, "Failed to get irq-id");
	WB_INFO("get irq-id: %d", irq_id);

	ret = of_property_read_u32(np, "timeout_threshold", &out_info->timeout_threshold);
	if (ret)
		out_info->timeout_threshold = 5000;

	out_info->irq_id = irq_id;
	out_info->name = name;
	out_info->isr_fnc = NULL;  /* Will be set by caller */

	return 0;
}

/**
 * parse_clock_rates_from_dt - Parse clock rates from device tree
 * @np: Device node pointer
 * @clock: Pointer to clock_info structure to populate
 * @clock_name: Name of the clock to parse
 *
 * This function parses clock rates from the device tree in the format:
 * clocks-info {
 *     clock_name {
 *         rates = <rate1 rate2 rate3 ...>;
 *     };
 * };
 *
 * Returns: 0 on success, negative error code on failure
 */
static int parse_clock_rates_from_dt(struct device_node *np, struct clock_info *clock, const char *clock_name)
{
	struct device_node *clocks_info, *clk_np;
	int ret;
	u32 *rates_array;
	int num_rates;

	clocks_info = of_get_child_by_name(np, "clocks-info");
	if (!clocks_info) {
		WB_DEBUG("No clocks-info node found, using default rates");
		return 0;
	}

	clk_np = of_get_child_by_name(clocks_info, clock_name);
	if (!clk_np) {
		WB_DEBUG("No clock node '%s' found in clocks-info", clock_name);
		of_node_put(clocks_info);
		return 0;
	}

	/* Count the number of rates */
	num_rates = of_property_count_u32_elems(clk_np, "rates");
	if (num_rates <= 0) {
		WB_ERROR("Failed to parse rates for %s: %d", clock_name, num_rates);
		ret = num_rates ? num_rates : -EINVAL;
		goto out;
	}

	/* Allocate memory for rates array */
	rates_array = kcalloc(num_rates, sizeof(u32), GFP_KERNEL);
	if (!rates_array) {
		ret = -ENOMEM;
		goto out;
	}

	/* Read the rates */
	ret = of_property_read_u32_array(clk_np, "rates", rates_array, num_rates);
	if (ret) {
		WB_ERROR("Failed to read rates for %s: %d", clock_name, ret);
		kfree(rates_array);
		goto out;
	}

	/* Update clock structure */
	clock->rates = rates_array;
	clock->num_rates = num_rates;

	WB_DEBUG("Parsed %d rates for clock %s\n", num_rates, clock_name);
	ret = 0;

out:
	of_node_put(clk_np);
	of_node_put(clocks_info);
	return ret;
}

/**
 * wb_parse_clocks_from_dt - Parse all clocks from device tree
 * @pdev: Platform device pointer
 * @clk_mgr: Clock manager structure to populate
 *
 * This function parses clock information from device tree including clock names
 * and their available rates. It allocates memory for clock structures and
 * retrieves clock handles.
 *
 * Returns: 0 on success, negative error code on failure
 */
int wb_parse_clocks_from_dt(struct platform_device *pdev, struct wb_clk_mgr *clk_mgr)
{
	struct clock_info *clocks;
	struct device_node *np;
	int i, ret;

	if (!pdev || !pdev->dev.of_node) {
		WB_ERROR("Invalid device or device node");
		return -EINVAL;
	}
	np = pdev->dev.of_node;
	wb_check_and_return(!clk_mgr, -EINVAL, "Invalid clk manager");

	clk_mgr->num_clocks = of_property_count_strings(np, "clock-names");
	if (clk_mgr->num_clocks <= 0) {
		WB_WARN("No clocks found in device tree");
		clk_mgr->num_clocks = 0;
		clk_mgr->clocks = NULL;
	} else {
		/* Allocate clocks array */
		clocks = devm_kcalloc(&pdev->dev, clk_mgr->num_clocks, sizeof(*clk_mgr->clocks), GFP_KERNEL);
		if (!clocks) {
			WB_ERROR("Failed to allocate clocks array");
			return -ENOMEM;
		}

		/* Parse each clock */
		for (i = 0; i < clk_mgr->num_clocks; i++) {
			ret = of_property_read_string_index(np, "clock-names", i, &clocks[i].name);
			if (ret) {
				WB_ERROR("Failed to read clock name at index %d: %d", i, ret);
				continue;
			}
			WB_INFO("get clock-name: %s", clocks[i].name);

			/* Get clock handle */
			clocks[i].clk = devm_clk_get(&pdev->dev, clocks[i].name);
			if (IS_ERR(clocks[i].clk)) {
				WB_WARN("Clock %s not found: %ld", clocks[i].name, PTR_ERR(clocks[i].clk));
				clocks[i].clk = NULL;
				continue;
			}

			/* Parse clock rates from device tree */
			ret = parse_clock_rates_from_dt(np, &clocks[i], clocks[i].name);
			if (ret) {
				WB_WARN("Failed to parse rates for clock %s: %d", clocks[i].name, ret);
				/* Continue with other clocks even if one fails */
			}
		}

		clk_mgr->clocks = clocks;
	}

	return 0;
}

/**
 * wb_parse_regulator_from_dt - Parse regulator information from device tree
 * @pdev: Platform device pointer
 * @power_mgr: Power manager structure to populate
 *
 * This function parses regulator information from device tree and retrieves
 * regulator handles. It allocates memory for regulator structures and
 * initializes all power supplies.
 *
 * Returns: 0 on success, negative error code on failure
 */
int wb_parse_regulator_from_dt(struct platform_device *pdev, struct wb_power_mgr *power_mgr)
{
	struct regulator_info *wb_supplies;
	struct device_node *np;
	int i, ret;

	if (!pdev || !pdev->dev.of_node) {
		WB_ERROR("Invalid device or device node");
		return -EINVAL;
	}
	np = pdev->dev.of_node;

	wb_check_and_return(!power_mgr, -EINVAL, "Invalid power manager");

	power_mgr->num_supplies = of_property_count_strings(np, "regulator-names");
	if (power_mgr->num_supplies <= 0) {
		WB_ERROR("No regulator names defined");
		return power_mgr->num_supplies ? power_mgr->num_supplies : -EINVAL;
	}

	/* Allocate clocks array */
	wb_supplies = devm_kcalloc(&pdev->dev, power_mgr->num_supplies, sizeof(*power_mgr->wb_supplies), GFP_KERNEL);
	if (!wb_supplies) {
		WB_ERROR("Failed to allocate power array");
		return -ENOMEM;
	}

	for (i = 0; i < power_mgr->num_supplies; i++) {
		ret = of_property_read_string_index(np, "regulator-names", i, &wb_supplies[i].name);
		if (ret) {
			WB_ERROR("Failed to read regulator name at index %d", i);
			return ret;
		}

		wb_supplies[i].handler = devm_regulator_get_optional(&pdev->dev, wb_supplies[i].name);
		if (IS_ERR(wb_supplies[i].handler)) {
			WB_ERROR("Failed to get regulator: %s", wb_supplies[i].name);
			return PTR_ERR(wb_supplies[i].handler);
		}

		WB_DEBUG("Regulator %s initialized", wb_supplies[i].name);
	}
	power_mgr->wb_supplies = wb_supplies;

	WB_INFO("Power manager initialized successfully");
	return 0;
}

int wb_init_isr(struct platform_device *pdev, struct wb_irq_info *irq_info)
{
	int ret = 0;

	WB_DEBUG("ISR initialization started");
	wb_check_and_return(!pdev, -EINVAL, "Platform device is null");
	wb_check_and_return(irq_info->irq_id <= 0, -EINVAL, "Invalid IRQ number: %d", irq_info->irq_id);

	/* Use devm_request_irq for automatic resource management */
	ret = devm_request_irq(&pdev->dev, irq_info->irq_id, irq_info->isr_fnc, 0, irq_info->name, irq_info);
	wb_check_and_return(ret, ret, "Request IRQ failed, IRQ=%d, error=%d", irq_info->irq_id, ret);

	/* Initially disable interrupt - will be enabled in Runtime PM resume */
	disable_irq(irq_info->irq_id);

	init_waitqueue_head(&irq_info->frm_done_wq);
	irq_info->frm_done_flag = 0;

	WB_INFO("ISR initialized successfully, IRQ=%d", irq_info->irq_id);
	return ret;
}

/**
 * wb_free_isr - Free WB interrupt resources
 * @priv: WB private data
 *
 * Note: With devm_request_irq, this is typically not needed as resources
 * are automatically freed on device removal. However, we keep it for completeness.
 */
void wb_free_isr(struct wb_irq_info *irq_info)
{
	WB_DEBUG("Freeing ISR resources");
	wb_check_and_no_retval(!irq_info, "irq info is null");

	/* With devm_request_irq, the IRQ is automatically freed */
	disable_irq(irq_info->irq_id);

	WB_INFO("ISR resources freed");
}

/**
 * wb_power_mgr_on - Enable all regulators in power manager
 * @power_mgr: Power manager structure
 *
 * This function enables all regulators managed by the power manager.
 * It iterates through all regulator supplies and enables them one by one.
 * If any regulator fails to enable, it disables all previously enabled
 * regulators and returns an error.
 *
 * Returns: 0 on success, negative error code on failure
 */
int32_t wb_power_mgr_on(struct wb_power_mgr *power_mgr)
{
	int i, ret = 0;

	if (!power_mgr || !power_mgr->wb_supplies) {
		WB_WARN("Power manager not available");
		return 0;
	}

	for (i = 0; i < power_mgr->num_supplies; i++) {
		if (power_mgr->wb_supplies[i].handler) {
			ret = regulator_enable(power_mgr->wb_supplies[i].handler);
			if (ret) {
				WB_ERROR("Failed to enable regulator %s: %d",
						power_mgr->wb_supplies[i].name, ret);
				/* Disable already enabled regulators on error */
				while (--i >= 0) {
					if (power_mgr->wb_supplies[i].handler)
						regulator_disable(power_mgr->wb_supplies[i].handler);
				}
				return ret;
			}
			WB_DEBUG("Regulator %s enabled", power_mgr->wb_supplies[i].name);
		}
	}

	return 0;
}

/**
 * wb_power_mgr_off - Disable all regulators in power manager
 * @power_mgr: Power manager structure
 *
 * This function disables all regulators managed by the power manager.
 * It iterates through all regulator supplies and disables them.
 * Errors during disabling are logged but don't prevent other regulators
 * from being disabled.
 *
 * Returns: 0 on success, negative error code on failure
 */
int32_t wb_power_mgr_off(struct wb_power_mgr *power_mgr)
{
	int i, ret = 0;

	if (!power_mgr || !power_mgr->wb_supplies) {
		WB_WARN("Power manager not available");
		return 0;
	}

	/* Disable regulators in reverse order */
	for (i = power_mgr->num_supplies - 1; i >= 0; i--) {
		if (power_mgr->wb_supplies[i].handler) {
			int err = regulator_disable(power_mgr->wb_supplies[i].handler);

			if (err) {
				WB_ERROR("Failed to disable regulator %s: %d",
						power_mgr->wb_supplies[i].name, err);
				ret = err;
			} else {
				WB_DEBUG("Regulator %s disabled", power_mgr->wb_supplies[i].name);
			}
		}
	}

	return ret;
}

///////////////////////////////////////////////////////////////////////////////
/* Wb device opt function utils */
///////////////////////////////////////////////////////////////////////////////
/**
 * wb_device_open - Open writeback device file
 * @inode: Inode structure
 * @filp: File structure
 *
 * This function is called when the device file is opened. It increments
 * the reference count and uses Runtime PM to power on the device if this
 * is the first reference.
 *
 * Returns: 0 on success, negative error code on failure
 */
static int wb_device_open(struct inode *inode, struct file *filp)
{
	struct dksm_chrdev *chrdev = NULL;
	struct wb_device *wb_dev = NULL;
	int ret;

	wb_check_and_return((!inode || !filp), -EINVAL, "input is invalid");
	chrdev = to_dksm_chrdev(inode->i_cdev);
	wb_check_and_return(!chrdev, -EINVAL, "chrdev is nullptr");
	wb_dev = chrdev->drv_data;

	mutex_lock(&wb_dev->lock);

	filp->private_data = wb_dev;

	/* Use Runtime PM to power on the device */
	if (atomic_read(&wb_dev->ref_cnt) == 0) {
		wb_check_and_return(!wb_dev->pm_dev, -EINVAL, "PM device is null");

		ret = pm_runtime_get_sync(wb_dev->pm_dev);
		if (ret < 0) {
			WB_ERROR("pm_runtime_get_sync failed: %d\n", ret);
			mutex_unlock(&wb_dev->lock);
			return ret;
		}
		wb_dev->is_powered_on = true;
		WB_DEBUG("Runtime PM resumed for device open");
	}

	atomic_inc(&wb_dev->ref_cnt);
	WB_DEBUG("wb_dev: %pK, ref_cnt = %d, backend_type = %d",
			wb_dev, atomic_read(&wb_dev->ref_cnt), wb_dev->backend_type);

	mutex_unlock(&wb_dev->lock);
	return 0;
}

/**
 * wb_device_release - Release writeback device file
 * @inode: Inode structure
 * @filp: File structure
 *
 * This function is called when the device file is closed. It decrements
 * the reference count and uses Runtime PM to power off the device if this
 * is the last reference.
 *
 * Returns: 0 on success, negative error code on failure
 */
static int wb_device_release(struct inode *inode, struct file *filp)
{
	struct wb_device *wb_dev = NULL;

	wb_check_and_return((!filp || !filp->private_data), -EINVAL, "input is invalid");
	wb_dev = (struct wb_device *)filp->private_data;
	mutex_lock(&wb_dev->lock);
	WB_DEBUG("wb_dev: %pK, ref_cnt = %d", wb_dev, atomic_read(&wb_dev->ref_cnt));

	if (unlikely(atomic_read(&wb_dev->ref_cnt) == 0)) {
		WB_WARN("wb_dev%u is not opened, cannot release", wb_dev->index);
		mutex_unlock(&wb_dev->lock);
		return -EINVAL;
	}

	if (!atomic_dec_and_test(&wb_dev->ref_cnt)) {
		WB_DEBUG("wb_dev%u not need release, ref_cnt = %d",
				wb_dev->index, atomic_read(&wb_dev->ref_cnt));
		mutex_unlock(&wb_dev->lock);
		return 0;
	}

	/* Use Runtime PM to power off the device */
	wb_check_and_return(!wb_dev->pm_dev, -EINVAL, "PM device is null");

	pm_runtime_put(wb_dev->pm_dev);
	wb_dev->is_powered_on = false;
	release_cmdlist_by_type(CMDLIST_TOP_VEU, "veu");
	WB_DEBUG("Runtime PM suspended for device release");

	mutex_unlock(&wb_dev->lock);
	return 0;
}

/**
 * wb_device_ioctl - IOCTL handler for writeback device
 * @filp: File structure
 * @cmd: IOCTL command
 * @arg: IOCTL argument
 *
 * This function handles IOCTL commands for the writeback device.
 * It dispatches commands to the appropriate backend operations.
 *
 * Returns: Command-specific value on success, negative error code on failure
 */
static long wb_device_ioctl(struct file *filp, uint32_t cmd, unsigned long arg)
{
	void __user *argp = (void __user *)arg;
	struct wb_device *wb_dev = NULL;
	int ret = -ENOTTY;

	wb_check_and_return(!filp, -1, "filp is null");

	wb_dev = (struct wb_device *)filp->private_data;
	wb_check_and_return(unlikely(!wb_dev), -EINVAL, "private_data is null");

	if (!mutex_trylock(&wb_dev->lock)) {
		WB_ERROR("wb device is occupied, return");
		return -RET_WB_OCCUPIED;
	}

	switch (cmd) {
	case WB_PROCESS:
		ret = wb_present(wb_dev, argp);
		if (ret)
			WB_ERROR("wb process fail");
		break;
	case WB_SET_PERF_LEVEL:
		ret = wb_set_perf_level(wb_dev, argp);
		if (ret)
			WB_ERROR("wb set core clk rate fail");
		break;
	default:
		WB_ERROR("Unknown ioctl (%u)!", cmd);
		break;
	}

	mutex_unlock(&wb_dev->lock);
	WB_DEBUG("-");
	return ret;
}

static const struct file_operations wb_device_fops = {
	.owner = THIS_MODULE,
	.unlocked_ioctl = wb_device_ioctl,
	.open = wb_device_open,
	.release = wb_device_release,
};

/**
 * It forwards the request to the backend-specific implementation.
 * The device must be powered on before calling this function.
 *
 * Returns: 0 on success, negative error code on failure
 */
int32_t wb_set_perf_level(struct wb_device *wb_dev, void __user *argp)
{
	int perf_level;
	int ret;

	wb_check_and_return(!wb_dev, -EINVAL, "wb_dev is null");
	wb_check_and_return(!wb_dev->backend_ops || !wb_dev->backend_ops->set_perf_level,
						-EINVAL, "backend ops not available");

	/* Check if device is powered via Runtime PM */
	if (!wb_dev->is_powered_on) {
		WB_ERROR("wb device not powered on");
		return -EAGAIN;
	}

	perf_level = 0;
	ret = copy_from_user(&perf_level, argp, sizeof(perf_level));
	if (ret) {
		WB_ERROR("Failed to copy perf_level from user space: %d", ret);
		return -EINVAL;
	}

	if (perf_level < 0) {
		WB_ERROR("invalid perf level: %d", perf_level);
		return -EINVAL;
	}

	return wb_dev->backend_ops->set_perf_level(wb_dev->backend_data, perf_level);
}

/**
 * wb_present - Present frame to writeback device
 * @wb_dev: Writeback device structure
 * @argp: User-space pointer to frame information
 *
 * This function presents a frame to the writeback device for processing.
 * It copies frame information from user space and forwards it to the
 * backend-specific presentation function. The device must be powered on
 * before calling this function.
 *
 * Returns: 0 on success, negative error code on failure
 */
int32_t wb_present(struct wb_device *wb_dev, void __user *argp)
{
	struct frame_info frame;
	int32_t ret;

	wb_check_and_return(!wb_dev || !argp, -EINVAL, "invalid parameters");
	wb_check_and_return(!wb_dev->backend_ops || !wb_dev->backend_ops->present,
						-EINVAL, "backend ops not available");

	/* Check if device is powered via Runtime PM */
	if (!wb_dev->is_powered_on) {
		WB_ERROR("wb device not powered on");
		return -EAGAIN;
	}

	if (copy_from_user(&frame, argp, sizeof(frame)) != 0) {
		WB_ERROR("copy from user frame info fail");
		return -EINVAL;
	}

	if (frame.perf_level < 0) {
		WB_ERROR("invalid perf level: %d", frame.perf_level);
		frame.perf_level = 0;
	}

	ret = wb_dev->backend_ops->present(wb_dev->backend_data, (void *)&frame);
	if (unlikely(ret))
		WB_ERROR("present failed!!\n");

	return ret;
}

/**
 * wb_device_create - Create writeback character device
 * @wb_dev: Writeback device structure
 *
 * This function creates and registers a character device for the writeback backend.
 * It initializes the device structure, sets up file operations, and registers
 * the device with the kernel. The device is initially powered off.
 *
 * Returns: 0 on success, negative error code on failure
 */
int wb_device_create(struct wb_device *wb_dev)
{
	int ret;
	int i;

	if (g_num_registered_devices == WB_BACKEND_MAX)
		return -ENXIO;

	for (i = 0; i < WB_BACKEND_MAX; i++)
		if (!g_registered_devices[i])
			break;

	if (i >= WB_BACKEND_MAX) {
		WB_ERROR("no free wb device");
		return -ENXIO;
	}

	wb_dev->chrdev.name = wb_dev->name == NULL ? "dummy_wb" : wb_dev->name;
	wb_dev->chrdev.fops = &wb_device_fops;
	wb_dev->chrdev.drv_data = wb_dev;
	wb_dev->index = i;

	mutex_init(&wb_dev->lock);
	atomic_set(&wb_dev->ref_cnt, 0);
	wb_dev->is_powered_on = false;

	ret = dksm_create_chrdev(&wb_dev->chrdev);
	if (unlikely(ret != 0)) {
		WB_ERROR("create wb dev failed\n");
		mutex_destroy(&wb_dev->lock);
		return ret;
	}

	g_registered_devices[i] = wb_dev;
	g_num_registered_devices++;

	WB_INFO("wb device %s created successfully", wb_dev->chrdev.name);
	return 0;
}

/**
 * wb_device_destroy - Destroy writeback character device
 * @wb_dev: Writeback device structure
 *
 * This function destroys and unregisters a writeback character device.
 * It removes the device from the kernel and cleans up associated resources.
 * The device should be powered off before calling this function.
 *
 * Returns: 0 on success, negative error code on failure
 */
int wb_device_destroy(struct wb_device *wb_dev)
{
	int i;

	wb_check_and_return(!wb_dev, -EINVAL, "wb_dev is null");

	for (i = 0; i < WB_BACKEND_MAX; i++) {
		if (g_registered_devices[i] == wb_dev) {
			g_registered_devices[i] = NULL;
			g_num_registered_devices--;
			break;
		}
	}

	dksm_destroy_chrdev(&wb_dev->chrdev);
	mutex_destroy(&wb_dev->lock);
	WB_INFO("wb device %s destroyed", wb_dev->chrdev.name);

	return 0;
}
