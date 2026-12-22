// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright 2010-2011 Picochip Ltd., Jamie Iles
 * https://www.picochip.com
 *
 * This file implements a driver for the Synopsys DesignWare watchdog device
 * in the many subsystems. The watchdog has 16 different timeout periods
 * and these are a function of the input clock frequency.
 *
 * The DesignWare watchdog cannot be stopped once it has been started so we
 * do not implement a stop function. The watchdog core will continue to send
 * heartbeat requests after the watchdog device has been closed.
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of_irq.h>
#include <linux/vmalloc.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/of_device.h>
#include <linux/of.h>
#include <linux/delay.h>
#include <linux/stat.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include "xr-acore-define.h"
#include "adsp_boot_driver.h"
#include "adsp_ssr_driver.h"
#include "xr-audio-log.h"
#include "xr-audio-memory.h"

unsigned int get_audsys_power_off_flow_done(void)
{
	unsigned int audsys_power_off_flow_done;
	struct adsp_boot_dev *adsp_boot_device = NULL;

	adsp_boot_device = get_adsp_boot_dev();
	if (adsp_boot_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp boot device is null");
		return -EINVAL;
	}

	if (!adsp_boot_device->audsys_poweroff_flow_down) {
		AUD_LOG_ERR(AUD_DSP, "audsys power state not iomap");
		return -EINVAL;
	}

	audsys_power_off_flow_done = adsp_reg_read32(adsp_boot_device->audsys_poweroff_flow_down);
	audsys_power_off_flow_done &= LPIS_ACTRL_ASP_POWER_STATUS_AUDSYS_POWERONOFF_FLOW_DONE_MASK;
	return audsys_power_off_flow_done;
}

unsigned int get_audsys_power_status(void)
{
	unsigned int adsp_power_status;
	struct adsp_boot_dev *adsp_boot_device = NULL;

	adsp_boot_device = get_adsp_boot_dev();
	if (adsp_boot_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp boot device is null");
		return -EINVAL;
	}

	if (!adsp_boot_device->audsys_power_state) {
		AUD_LOG_ERR(AUD_DSP, "audsys power state not iomap");
		return -EINVAL;
	}

	adsp_power_status = adsp_reg_read32(adsp_boot_device->audsys_power_state);
	adsp_power_status &= AUDSYS_POWER_STATE_MASK;
	return adsp_power_status;
}

static int reload_adsp_img_from_file(void *arg)
{
	int ret;
	char __user *buf = (char __user *)arg;
	struct adsp_boot_dev *adsp_boot_device = NULL;

	adsp_boot_device = get_adsp_boot_dev();
	if (adsp_boot_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp boot device is null");
		return -EINVAL;
	}

	AUD_LOG_INFO(AUD_DSP, "start reload adsp img running memory from file 0x%llx",
		(uint64_t)buf);

	if (copy_from_user(adsp_boot_device->adsp_run_addr, buf, ADSP_IMAGE_SIZE)) {
		ret = -EFAULT;
		AUD_LOG_ERR(AUD_DSP, "copy_from_user failed");
		return ret;
	}

	AUD_LOG_INFO(AUD_DSP, "reload adsp img running memory from file end");
	return 0;
}

static long audio_boot_dev_ioctrl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int ret = 0;

	switch (cmd) {
	case ADSP_IOC_WR_COPY_ADSP_IMG:
		AUD_LOG_INFO(AUD_DSP, "load adsp img");
		ret = reload_adsp_img_from_file((void *)arg);
		break;
	case ADSP_IOC_WR_ADSP_POWERON:
		AUD_LOG_INFO(AUD_DSP, "adsp poweron");
		ret = adsp_poweron();
		break;
	case ADSP_IOC_WR_ADSP_POWEROFF:
		AUD_LOG_INFO(AUD_DSP, "adsp poweroff");
		ret = adsp_poweroff();
		break;
	default:
		ret = -EINVAL;
		break;
	}

	return ret;
}

static int audio_boot_dev_open(struct inode *inode, struct file *file)
{
	AUD_LOG_INFO(AUD_DSP, "open");
	return 0;
}

static int audio_boot_dev_release(struct inode *inode, struct file *file)
{
	AUD_LOG_INFO(AUD_DSP, "release");
	return 0;
}

static const struct file_operations audio_boot_fops = {
	.owner = THIS_MODULE,
	.open = audio_boot_dev_open,
	.release = audio_boot_dev_release,
	.unlocked_ioctl = audio_boot_dev_ioctrl,
};

struct miscdevice audio_boot_misc = {
	.minor	= MISC_DYNAMIC_MINOR,
	.name	= "xring_audio_boot",
	.fops	= &audio_boot_fops,
};

static int device_type_set(struct device *dev)
{
	int ret = 0;
	u32 device_type = 0;

	ret = of_property_read_u32(dev->of_node, "device-type", &device_type);
	if (ret)
		AUD_LOG_ERR(AUD_DSP, "No DT match device-type\n");

	if (device_type >= SND_TYPE_PHONE && device_type < SND_TYPE_MAX)
		return device_type;

	return SND_TYPE_PHONE;
}

int get_device_snd_type(void)
{
	struct adsp_boot_dev *adsp_boot_device = NULL;

	adsp_boot_device = get_adsp_boot_dev();
	if (adsp_boot_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp boot device is null");
		return -EINVAL;
	}

	return adsp_boot_device->dev_type;
}

int adsp_boot_driver_initialize(struct platform_device *pdev)
{
	int ret = 0;
	struct adsp_boot_dev *adsp_boot_device = NULL;
	struct resource *run_mem = NULL;

	ret = misc_register(&audio_boot_misc);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "audio boot: misc_register fail, ret=%d.", ret);
		return -1;
	}

	audio_boot_misc.parent = &pdev->dev;

	adsp_boot_device = get_adsp_boot_dev();
	if (adsp_boot_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp boot device is null");
		return -EINVAL;
	}

	adsp_boot_device->adsp_boot_reg = regulator_get(&pdev->dev, "regulator_asp");
	if (!adsp_boot_device->adsp_boot_reg) {
		AUD_LOG_ERR(AUD_DSP, "failed to get adsp-boot-reg");
		ret = -ENXIO;
		return ret;
	}

	adsp_boot_device->adsp_run_addr = devm_platform_get_and_ioremap_resource(pdev, 0, &run_mem);
	AUD_LOG_INFO(AUD_DSP, "adsp_run_addr reg = %p", adsp_boot_device->adsp_run_addr);

	adsp_boot_device->acpu2adsp_interupt_lock_reg = ioremap(ACPU2ADSP_INTERRPUT_LOCK,
		IOREMAP_REGISTER_SIZE);
	if (!adsp_boot_device->acpu2adsp_interupt_lock_reg) {
		AUD_LOG_ERR(AUD_DSP, "can't remap ACPU2ADSP_INTERRPUT_LOCK");
		ret = -EINVAL;
		return ret;
	}

	adsp_boot_device->audsys_power_state = ioremap(AUDSYS_POWER_STATE, IOREMAP_REGISTER_SIZE);
	if (!adsp_boot_device->audsys_power_state) {
		AUD_LOG_ERR(AUD_DSP, "can't remap AUDSYS_POWER_STATE");
		iounmap(adsp_boot_device->acpu2adsp_interupt_lock_reg);
		ret = -EINVAL;
		return ret;
	}

	adsp_boot_device->audsys_poweroff_flow_down = ioremap(AUDSYS_POWEROFF_FLOW_DOWN,
				IOREMAP_REGISTER_SIZE);
	if (!adsp_boot_device->audsys_poweroff_flow_down) {
		AUD_LOG_ERR(AUD_DSP, "can't remap AUDSYS_POWEROFF_FLOW_DOWN");
		iounmap(adsp_boot_device->acpu2adsp_interupt_lock_reg);
		iounmap(adsp_boot_device->audsys_power_state);
		ret = -EINVAL;
		return ret;
	}

	adsp_boot_device->dev_type = device_type_set(&pdev->dev);

	adsp_boot_device->vote_status = false;
	adsp_boot_device->power_status = false;

	return ret;
}

int adsp_boot_driver_uninitialize(void)
{
	struct adsp_boot_dev *adsp_boot_device = NULL;

	adsp_boot_device = get_adsp_boot_dev();
	if (adsp_boot_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp boot device is null");
		return -EINVAL;
	}

	if (adsp_boot_device->audsys_power_state)
		iounmap(adsp_boot_device->audsys_power_state);
	if (adsp_boot_device->acpu2adsp_interupt_lock_reg)
		iounmap(adsp_boot_device->acpu2adsp_interupt_lock_reg);
	if (adsp_boot_device->adsp_run_addr)
		iounmap(adsp_boot_device->adsp_run_addr);
	if (adsp_boot_device->audsys_poweroff_flow_down)
		iounmap(adsp_boot_device->audsys_poweroff_flow_down);

	misc_deregister(&audio_boot_misc);

	return 0;
}

