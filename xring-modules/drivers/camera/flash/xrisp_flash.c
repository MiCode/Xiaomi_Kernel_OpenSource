// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "xrisp_flash", __func__, __LINE__
#define dev_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "xrisp_flash", __func__, __LINE__

#include <linux/of.h>
#include <linux/slab.h>
#include <linux/leds.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/miscdevice.h>
#include <linux/led-class-flash.h>
#include <soc/xring/xrisp/xrisp_flash.h>
#include <dt-bindings/xring/platform-specific/xrisp_flash.h>

/* Check if flash operation is available */
#define has_flash_op(xrisp_flash, op)					\
	((xrisp_flash) && (xrisp_flash)->ops && (xrisp_flash)->ops->op)

/* Call flash operation with validation */
#define call_flash_op(xrisp_flash, op, ...)				\
		(has_flash_op(xrisp_flash, op) ?			\
			((xrisp_flash)->ops->op(xrisp_flash, __VA_ARGS__)) :	\
			(-EINVAL))

static DEFINE_MUTEX(xrisp_flash_lock);
static LIST_HEAD(xrisp_flash_list);

/* Internal helper to find flash device by ID - caller must hold lock */
static struct xrisp_flash *xrisp_flash_get(uint32_t flash_id)
{
	struct xrisp_flash *flash, *tmp;
	bool found = false;

	list_for_each_entry_safe((flash), (tmp), (&xrisp_flash_list), list) {
		if (flash->flash_id == flash_id) {
			found = true;
			break;
		}
	}

	return found ? flash : NULL;
}

int xrisp_flash_register(struct device *parent,
			 struct xrisp_flash *xrisp_flash,
			 struct xrisp_flash_init_data *init_data)
{
	struct xrisp_flash *existing_flash;
	int ret;

	if (!parent) {
		pr_err("parent device is NULL");
		return -EINVAL;
	}

	if (!xrisp_flash) {
		dev_err(parent, "flash device is NULL");
		return -EINVAL;
	}

	if (!init_data) {
		dev_err(parent, "init data is NULL");
		return -EINVAL;
	}

	if (!init_data->fwnode) {
		dev_err(parent, "fwnode is NULL");
		return -EINVAL;
	}

	if (!has_flash_op(xrisp_flash, intensity_to_led_brightness) ||
	    !has_flash_op(xrisp_flash, led_brightness_to_intensity)) {
		dev_err(parent, "invalid flash operations");
		return -EINVAL;
	}

	if (!fwnode_property_present(init_data->fwnode, "xring,function-enumerator")) {
		dev_err(parent, "%pfwP: missing xring,function-enumerator", init_data->fwnode);
		return -EINVAL;
	}

	ret = fwnode_property_read_u32(init_data->fwnode, "xring,function-enumerator",
				       &xrisp_flash->flash_id);
	if (ret) {
		dev_err(parent, "%pfwP: failed to read xring,function-enumerator: %d",
			init_data->fwnode, ret);
		return ret;
	}

	mutex_lock(&xrisp_flash_lock);
	existing_flash = xrisp_flash_get(xrisp_flash->flash_id);
	if (existing_flash) {
		mutex_unlock(&xrisp_flash_lock);
		dev_err(parent, "%pfwP: flash ID %u already registered",
			init_data->fwnode, xrisp_flash->flash_id);
		return -EEXIST;
	}

	xrisp_flash->parent = parent;
	INIT_LIST_HEAD(&xrisp_flash->list);
	list_add_tail(&xrisp_flash->list, &xrisp_flash_list);
	mutex_unlock(&xrisp_flash_lock);

	dev_dbg(parent, "registered flash device with ID %u", xrisp_flash->flash_id);
	return 0;
}
EXPORT_SYMBOL_GPL(xrisp_flash_register);

/**
 * xrisp_flash_unregister - Unregister a flash device
 * @xrisp_flash: Flash device to unregister
 *
 * This function removes a flash device from the global list. The device
 * can no longer be accessed through the flash framework after unregistration.
 */
void xrisp_flash_unregister(struct xrisp_flash *xrisp_flash)
{
	if (!xrisp_flash)
		return;
	mutex_lock(&xrisp_flash_lock);
	list_del_init(&xrisp_flash->list);
	mutex_unlock(&xrisp_flash_lock);

	if (xrisp_flash->parent) {
		dev_dbg(xrisp_flash->parent, "unregistered flash device with ID %u",
			 xrisp_flash->flash_id);
	} else {
		pr_debug("unregistered flash device with ID %u", xrisp_flash->flash_id);
	}
}
EXPORT_SYMBOL_GPL(xrisp_flash_unregister);

/* Devres release function for flash devices */
static void xrisp_devm_flash_release(struct device *dev, void *res)
{
	struct xrisp_flash **flash_ptr = res;

	if (flash_ptr && *flash_ptr)
		xrisp_flash_unregister(*flash_ptr);
}

/**
 * xrisp_devm_flash_register - Managed version of flash device registration
 * @parent: Parent device
 * @xrisp_flash: Flash device structure to register
 * @init_data: Initialization data
 *
 * This function provides a managed version of flash registration that
 * automatically handles cleanup when the parent device is removed.
 * It uses device resources to ensure proper unregistration.
 *
 * Return: 0 on success, negative error code on failure
 */
int xrisp_devm_flash_register(struct device *parent,
			      struct xrisp_flash *xrisp_flash,
			      struct xrisp_flash_init_data *init_data)
{
	struct xrisp_flash **dr;
	int ret;

	if (!parent)
		return -EINVAL;
	dr = devres_alloc(xrisp_devm_flash_release, sizeof(*dr), GFP_KERNEL);
	if (!dr)
		return -ENOMEM;
	ret = xrisp_flash_register(parent, xrisp_flash, init_data);
	if (ret) {
		devres_free(dr);
		return ret;
	}

	*dr = xrisp_flash;
	devres_add(parent, dr);

	return 0;
}
EXPORT_SYMBOL_GPL(xrisp_devm_flash_register);

/* Devres match function for flash devices */
static int xrisp_devm_flash_match(struct device *dev,
				  void *res, void *data)
{
	struct xrisp_flash **p = res;

	if (WARN_ON(!p || !*p))
		return 0;

	return *p == data;
}

/**
 * xrisp_devm_flash_unregister - Managed flash device unregistration
 * @dev: Parent device
 * @xrisp_flash: Flash device to unregister
 *
 * This function manually unregisters a managed flash device before
 * the parent device is removed. It releases the device resource
 * associated with the flash device.
 */
void xrisp_devm_flash_unregister(struct device *dev,
				 struct xrisp_flash *xrisp_flash)
{
	if (!dev || !xrisp_flash)
		return;
	WARN_ON(devres_release(dev,
			       xrisp_devm_flash_release,
			       xrisp_devm_flash_match, xrisp_flash));
}
EXPORT_SYMBOL_GPL(xrisp_devm_flash_unregister);

/* File operations for misc device */
static int xrisp_flash_open(struct inode *inode, struct file *file)
{
	pr_debug("opened by %s pid %d", current->comm, current->pid);
	return 0;
}

static int xrisp_flash_release(struct inode *inode, struct file *file)
{
	int ret = 0;
	struct xrisp_flash *flash, *tmp;
	bool strobe_state;

	pr_debug("released by %s pid %d", current->comm, current->pid);

	if (strcmp(current->comm, "flash_test") == 0)
		return 0;

	mutex_lock(&xrisp_flash_lock);
	list_for_each_entry_safe((flash), (tmp), (&xrisp_flash_list), list) {
		ret = led_get_flash_strobe(flash->fled_cdev, &strobe_state);
		if (ret) {
			pr_err("get strobe state failed for ID %u: %d",
				flash->flash_id, ret);
		} else if (strobe_state) {
			led_set_flash_strobe(flash->fled_cdev, false);
		} else if (flash->led_cdev->brightness) {
			led_set_brightness(flash->led_cdev, LED_OFF);
		} else {
			/* No action needed */
		}
	}
	mutex_unlock(&xrisp_flash_lock);
	return 0;
}

// Continue with the kernel driver implementation...

/* Verify user space pointer validity */
static int xrisp_check_user_ptr(void __user *ptr, size_t size)
{
	if (!access_ok(ptr, size))
		return -EFAULT;
	return 0;
}

/* Get number of LEDs from batch operation header */
static int xrisp_get_batch_led_num(void __user *user_ptr, __u32 *led_num)
{
	if (copy_from_user(led_num, user_ptr, sizeof(__u32)))
		return -EFAULT;

	/* Validate LED count range */
	if (*led_num == 0 || *led_num > 32) {  /* Assume maximum 32 flash LEDs */
		pr_err("invalid led_num: %u", *led_num);
		return -EINVAL;
	}
	pr_debug("led_num: %u", *led_num);
	return 0;
}

/* Handle flash probe batch operation */
static int xrisp_handle_flash_batch_probe(void __user *user_ptr)
{
	struct xrisp_flash *flash;
	struct _led_info *infos;
	__u32 led_num;
	size_t copy_size;
	int ret;
	int i;

	/* 1. Get LED count from batch header */
	ret = xrisp_get_batch_led_num(user_ptr, &led_num);
	if (ret)
		return ret;
	/* 2. Validate and allocate kernel buffer */
	if (led_num == 0 || led_num > 32)
		return -EINVAL;
	infos = kmalloc_array(led_num, sizeof(struct _led_info), GFP_KERNEL);
	if (!infos)
		return -ENOMEM;
	/* 3. Copy LED IDs from user space */
	copy_size = led_num * sizeof(struct _led_info);
	if (copy_from_user(infos, user_ptr + sizeof(__u32), copy_size)) {
		kfree(infos);
		return -EFAULT;
	}

	/* 4. Get capability information for each LED */
	mutex_lock(&xrisp_flash_lock);

	for (i = 0; i < led_num; i++) {

		flash = xrisp_flash_get(infos[i].id);
		if (!flash) {
			pr_debug("flash ID %u not found", infos[i].id);
			/* Keep zero values for non-existent LEDs */
			continue;
		}

		/* Fill torch capability if available */
		if (flash->led_cdev && flash->led_cdev->max_brightness > 0) {
			if (has_flash_op(flash, led_brightness_to_intensity)) {
				infos[i].max_torch_current_ma = call_flash_op(flash,
					led_brightness_to_intensity,
					flash->led_cdev->max_brightness) / 1000;
			} else {
				pr_err("flash ID %u get max torch current fail", infos[i].id);
				ret = -ENODEV;
				break;
			}
		}

		/* Fill flash capability if available */
		if (flash->fled_cdev) {

			/* Get maximum flash current */
			infos[i].max_flash_current_ma = flash->fled_cdev->brightness.max / 1000;

			/* Get maximum flash timeout */
			infos[i].max_flash_timeout_ms = flash->fled_cdev->timeout.max / 1000;
		}

		pr_debug("probed flash ID %u: torch=%umA, flash=%umA, timeout=%ums",
			 infos[i].id,
			 infos[i].max_torch_current_ma,
			 infos[i].max_flash_current_ma,
			 infos[i].max_flash_timeout_ms);
	}

	mutex_unlock(&xrisp_flash_lock);

	/* 5. Copy results back to user space */
	if (copy_to_user(user_ptr + sizeof(__u32), infos, copy_size)) {
		kfree(infos);
		return -EFAULT;
	}

	kfree(infos);
	return ret;
}

/* Handle torch mode batch set operation */
static int xrisp_handle_torch_batch_set(void __user *user_ptr)
{
	struct xrisp_flash *flash;
	enum led_brightness brightness;
	struct _led_torch *torches;
	__u32 led_num;
	size_t copy_size;
	int ret;
	int i;

	/* 1. Get LED count from batch header */
	ret = xrisp_get_batch_led_num(user_ptr, &led_num);
	if (ret)
		return ret;
	/* 2. Validate and allocate kernel buffer */
	if (led_num == 0 || led_num > 32)
		return -EINVAL;
	torches = kmalloc_array(led_num, sizeof(struct _led_torch), GFP_KERNEL);
	if (!torches)
		return -ENOMEM;
	/* 3. Calculate total data size to copy */
	copy_size = led_num * sizeof(struct _led_torch);

	/* 4. Copy torch settings from user space, Skip led_num field */
	if (copy_from_user(torches, user_ptr + sizeof(__u32), copy_size)) {
		kfree(torches);
		return -EFAULT;
	}

	/* 5. Process each flash LED */
	mutex_lock(&xrisp_flash_lock);

	for (i = 0; i < led_num; i++) {

		/* Find flash device by ID */
		flash = xrisp_flash_get(torches[i].id);
		if (!flash) {
			ret = -EINVAL;
			pr_err("flash ID %u not found", torches[i].id);
			break;
		}

		/* Check if flash device supports torch mode */
		if (!flash->led_cdev) {
			ret = -EINVAL;
			pr_err("flash ID %u doesn't support torch mode", torches[i].id);
			break;
		}

		/*
		 * Convert current_mA to LED brightness value.
		 * This may use the intensity_to_led_brightness callback.
		 */
		if (has_flash_op(flash, intensity_to_led_brightness)) {
			brightness = call_flash_op(flash, intensity_to_led_brightness,
							torches[i].current_ma * 1000);
		} else {
			brightness = LED_OFF;
		}

		/* Set torch brightness through LED class */
		ret = led_set_brightness_sync(flash->led_cdev, brightness);
		if (ret) {
			pr_err("set torch failed for ID %u: %d",
				torches[i].id, ret);
		}
	}

	mutex_unlock(&xrisp_flash_lock);
	kfree(torches);
	return ret;
}

/* Handle torch mode batch get operation */
static int xrisp_handle_torch_batch_get(void __user *user_ptr)
{
	struct xrisp_flash *flash;
	enum led_brightness brightness;
	u32 current_ua;
	struct _led_torch *torches;
	__u32 led_num;
	size_t copy_size;
	int ret;
	int i;

	/* 1. Get LED count from batch header */
	ret = xrisp_get_batch_led_num(user_ptr, &led_num);
	if (ret)
		return ret;
	/* 2. Validate and allocate kernel buffer */
	if (led_num == 0 || led_num > 32)
		return -EINVAL;
	torches = kmalloc_array(led_num, sizeof(struct _led_torch), GFP_KERNEL);
	if (!torches)
		return -ENOMEM;
	/* 3. Copy LED IDs from user space */
	copy_size = led_num * sizeof(struct _led_torch);
	if (copy_from_user(torches, user_ptr + sizeof(__u32), copy_size)) {
		kfree(torches);
		return -EFAULT;
	}

	/* 4. Get current settings for each LED */
	mutex_lock(&xrisp_flash_lock);

	for (i = 0; i < led_num; i++) {
		current_ua = 0;

		flash = xrisp_flash_get(torches[i].id);
		if (!flash) {
			ret = -EINVAL;
			pr_err("flash ID %u not found", torches[i].id);
			break;
		}

		/* Get current torch setting */
		if (!flash->led_cdev) {
			ret = -EINVAL;
			pr_err("flash ID %u led_cdev is NULL", torches[i].id);
			break;
		}
		brightness = flash->led_cdev->brightness;
		if (has_flash_op(flash, led_brightness_to_intensity)) {
			current_ua = call_flash_op(flash, led_brightness_to_intensity, brightness);
		} else {
			pr_warn("led_brightness_to_intensity failed for ID %u\n", torches[i].id);
			current_ua = 0;
		}
		torches[i].current_ma = current_ua / 1000;
	}

	mutex_unlock(&xrisp_flash_lock);

	/* 5. Copy results back to user space */
	if (copy_to_user(user_ptr + sizeof(__u32), torches, copy_size)) {
		kfree(torches);
		return -EFAULT;
	}

	kfree(torches);
	return ret;
}

/* Handle flash mode batch strobe set operation */
static int xrisp_handle_flash_batch_set(void __user *user_ptr)
{
	struct xrisp_flash *flash;
	struct _led_flash *flashes;
	__u32 led_num;
	size_t copy_size;
	int ret;
	int i;

	/* 1. Get LED count */
	ret = xrisp_get_batch_led_num(user_ptr, &led_num);
	if (ret)
		return ret;
	/* 2. Validate and allocate kernel buffer */
	if (led_num == 0 || led_num > 32)
		return -EINVAL;
	flashes = kmalloc_array(led_num, sizeof(struct _led_flash), GFP_KERNEL);
	if (!flashes)
		return -ENOMEM;
	/* 3. Copy flash settings from user space */
	copy_size = led_num * sizeof(struct _led_flash);
	if (copy_from_user(flashes, user_ptr + sizeof(__u32), copy_size)) {
		kfree(flashes);
		return -EFAULT;
	}

	/* 4. Process each flash LED */
	mutex_lock(&xrisp_flash_lock);

	for (i = 0; i < led_num; i++) {

		flash = xrisp_flash_get(flashes[i].id);
		if (!flash) {
			ret = -EINVAL;
			pr_err("flash ID %u not found", flashes[i].id);
			break;
		}

		/* Set flash parameters */
		ret = led_set_flash_timeout(flash->fled_cdev, flashes[i].timeout_ms * 1000);
		if (ret) {
			pr_err("set timeout failed for ID %u: %d",
				flashes[i].id, ret);
		}

		ret = led_set_flash_brightness(flash->fled_cdev, flashes[i].current_ma * 1000);
		if (ret) {
			pr_err("set flash brightness failed for ID %u: %d",
				flashes[i].id, ret);
		}
	}

	for (i = 0; i < led_num; i++) {

		flash = xrisp_flash_get(flashes[i].id);
		if (!flash) {
			ret = -EINVAL;
			pr_err("flash ID %u not found", flashes[i].id);
			break;
		}

		/* Control strobe (flash trigger) */
		if (flashes[i].strobe) {
			/* Activate flash */
			ret = led_set_flash_strobe(flash->fled_cdev, true);
			if (ret) {
				pr_err("activate strobe failed for ID %u: %d",
					flashes[i].id, ret);
			}
		} else {
			/* Deactivate flash */
			ret = led_set_flash_strobe(flash->fled_cdev, false);
			if (ret) {
				pr_err("deactivate strobe failed for ID %u: %d",
					flashes[i].id, ret);
			}
		}
	}

	mutex_unlock(&xrisp_flash_lock);
	kfree(flashes);
	return ret;
}

/* Handle flash status batch get operation - simplified version */
static int xrisp_handle_flash_batch_get(void __user *user_ptr)
{
	struct xrisp_flash *flash;
	struct _led_flash *flashes;
	__u32 led_num;
	size_t copy_size;
	unsigned int brightness;
	u32 timeout;
	bool strobe_state;
	int ret = 0;
	int i;

	/* 1. Get LED count from batch header */
	ret = xrisp_get_batch_led_num(user_ptr, &led_num);
	if (ret)
		return ret;
	/* 2. Validate and allocate kernel buffer */
	if (led_num == 0 || led_num > 32)
		return -EINVAL;
	flashes = kmalloc_array(led_num, sizeof(struct _led_flash), GFP_KERNEL);
	if (!flashes)
		return -ENOMEM;
	/* 3. Copy flash IDs from user space */
	copy_size = led_num * sizeof(struct _led_flash);
	if (copy_from_user(flashes, user_ptr + sizeof(__u32), copy_size)) {
		kfree(flashes);
		return -EFAULT;
	}

	/* 4. Get current status for each LED */
	mutex_lock(&xrisp_flash_lock);

	for (i = 0; i < led_num; i++) {
		/* Reset local variables */
		brightness = 0;
		timeout = 0;
		strobe_state = false;

		flash = xrisp_flash_get(flashes[i].id);
		if (!flash) {
			ret = -EINVAL;
			pr_err("flash ID %u not found", flashes[i].id);
			break;
		}

		/* Get flash timeout setting */
		if (!flash->fled_cdev) {
			ret = -EINVAL;
			pr_err("flash ID %u fled_cdev is NULL", flashes[i].id);
			break;
		}
		flashes[i].timeout_ms = flash->fled_cdev->timeout.val / 1000;

		/* Get flash current */
		led_update_flash_brightness(flash->fled_cdev);
		flashes[i].current_ma = flash->fled_cdev->brightness.val / 1000;

		/* Get strobe state */
		ret = led_get_flash_strobe(flash->fled_cdev, &strobe_state);
		if (ret) {
			flashes[i].strobe = 0;
			pr_err("get strobe state failed for ID %u: %d",
				flashes[i].id, ret);
		}
		flashes[i].strobe = strobe_state ? 1 : 0;
	}

	mutex_unlock(&xrisp_flash_lock);

	/* 5. Copy results back to user space */
	if (copy_to_user(user_ptr + sizeof(__u32), flashes, copy_size)) {
		kfree(flashes);
		return -EFAULT;
	}

	kfree(flashes);
	return ret;
}

/* Main ioctl handler */
static long xrisp_flash_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	void __user *user_ptr = u64_to_user_ptr((u64)arg);
	unsigned int nr = _IOC_NR(cmd);
	long ret = 0;

	/* Verify user pointer */
	if (xrisp_check_user_ptr(user_ptr, sizeof(__u32)))
		return -EFAULT;

	/* Dispatch to appropriate handler */
	switch (cmd) {
	case XRISP_FLASH_PROBE:
		ret = xrisp_handle_flash_batch_probe(user_ptr);
		break;
	case XRISP_TORCH_BATCH_CURRENT_SET:
		ret = xrisp_handle_torch_batch_set(user_ptr);
		break;
	case XRISP_TORCH_BATCH_CURRENT_GET:
		ret = xrisp_handle_torch_batch_get(user_ptr);
		break;
	case XRISP_FLASH_BATCH_STROBE_SET:
		ret = xrisp_handle_flash_batch_set(user_ptr);
		break;
	case XRISP_FLASH_BATCH_STATUS_GET:
		ret = xrisp_handle_flash_batch_get(user_ptr);
		break;
	default:
		pr_err_ratelimited("unhandled ioctl command: 0x%x (nr=%d)", cmd, nr);
		ret = -ENOTTY;
		break;
	}
	return ret;
}

/* Complete file operations structure */
static const struct file_operations xrisp_flash_fops = {
	.owner = THIS_MODULE,
	.open = xrisp_flash_open,
	.release = xrisp_flash_release,
	.llseek = noop_llseek,
	.unlocked_ioctl = xrisp_flash_ioctl,
#ifdef CONFIG_COMPAT
	.compat_ioctl = xrisp_flash_ioctl,
#endif
};

static struct miscdevice xrisp_flash_mdev = {
	.name = "xrisp-flash",
	.minor = MISC_DYNAMIC_MINOR,
	.fops = &xrisp_flash_fops,
};

static int __init xrisp_flash_init(void)
{
	int ret;

	pr_debug("initializing xrisp flash driver");

	ret = misc_register(&xrisp_flash_mdev);
	if (ret) {
		pr_err("failed to register misc device: %d", ret);
		return ret;
	}

	return 0;
}

static void __exit xrisp_flash_exit(void)
{
	struct xrisp_flash *flash, *tmp;

	mutex_lock(&xrisp_flash_lock);
	list_for_each_entry_safe(flash, tmp, &xrisp_flash_list, list) {
		pr_warn("flash device with ID %u still registered during module exit",
			flash->flash_id);
	}
	mutex_unlock(&xrisp_flash_lock);

	misc_deregister(&xrisp_flash_mdev);
	pr_debug("xrisp flash driver removed");
}

module_init(xrisp_flash_init);
module_exit(xrisp_flash_exit);

MODULE_AUTHOR("zhenbin <zhenbin@xiaomi.com>");
MODULE_DESCRIPTION("Xrisp Flash interface");
MODULE_LICENSE("GPL v2");
