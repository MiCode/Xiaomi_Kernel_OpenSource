// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "sensor_group", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "sensor_group", __func__, __LINE__
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/debugfs.h>
#include <linux/sysfs.h>
#include <linux/kobject.h>
#include <linux/version.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/init.h>
#include <linux/uaccess.h>
#include <linux/types.h>
#include <linux/err.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/gpio.h>
#include <linux/of_platform.h>
#include <linux/pinctrl/consumer.h>
#include "xrisp_sensorgroup.h"
#include "xrisp_com_top.h"
#include "xrisp_log.h"
#include <dt-bindings/xring/platform-specific/xrisp_sensorgroup_def.h>

#define WRITE_MASK_ENABLE  16
#define MASK(width)     ((1U << (width)) - 1)
#define FIELD_MASK(pos, width) (MASK(width) << (pos))

#define SET_FIELD(reg_val, pos, width, val) \
	(((reg_val) & ~FIELD_MASK(pos, width)) | (((val) & MASK(width)) << (pos)) | \
		(MASK(width) << (pos + WRITE_MASK_ENABLE)))

static struct sensor_group sensor_g;

static ssize_t type_show(struct kobject *kobj,
			struct kobj_attribute *attr, char *buf)
{
	return sprintf(buf, "%d\n", sensor_g.type);
}

static struct kobj_attribute sensorgroup_type = __ATTR_RO(type);

static struct attribute *sensorgroup_attrs[] = {
	&sensorgroup_type.attr,
	NULL,
};

static struct attribute_group sensorgroup_attr_group = {
	.attrs = sensorgroup_attrs,
};

static int xrisp_sensorgroup_sysfs_init(struct sensor_group *arg)
{
	int ret = 0;
	struct kobject *kobj;

	kobj = xrisp_get_isp_kobj();
	if (!kobj) {
		XRISP_PR_ERROR("get xrisp kobj fail");
		return -ENODEV;
	}

	arg->kobj = kobject_create_and_add("xrisp_sensorgroup", kobj);
	if (!arg->kobj) {
		XRISP_PR_ERROR("create xrisp_sensorgroup kobj fail");
		ret = -ENODEV;
		goto fail_addkobj;
	}

	ret = sysfs_create_group(arg->kobj, &sensorgroup_attr_group);
	if (ret)
		goto fail_creategroup;

	return 0;

fail_creategroup:
	kobject_put(arg->kobj);
fail_addkobj:
	xrisp_put_isp_kobj();
	return ret;
}

static void xrisp_sensorgroup_sysfs_exit(struct sensor_group *arg)
{
	if (arg->kobj) {
		sysfs_remove_group(arg->kobj, &sensorgroup_attr_group);
		kobject_put(arg->kobj);
	}
	xrisp_put_isp_kobj();
}

static int xrisp_sensorgroup_pin_get(void *data, uint64_t *val)
{
	struct sensor_group *sensorg = (struct sensor_group *)data;
	int value;

	value = gpio_get_value(sensorg->gpio_num);
	XRISP_PR_INFO("value = %d", value);

	*val = value;

	return 0;
}

static int xrisp_sensorgroup_pin_set(void *data, uint64_t val)
{
	int ret = 0;
	struct sensor_group *sensorg = (struct sensor_group *)data;
	struct pinctrl_info *info = sensorg->pinctrl_info;

	if (!info)
		return -EINVAL;

	if (val < PINCTRL_STATE_NUM) {
		ret = pinctrl_select_state(info->pinctrl, info->states[val]);
		if (ret < 0) {
			XRISP_PR_ERROR("Failed to select pinctrl state: %d for index %llu\n",
					ret, val);
		}
		XRISP_PR_INFO("select pinctrl state: %s for index %llu\n",
				info->state_names[val], val);
	} else {
		XRISP_PR_ERROR("Not select pinctrl state\n");
	}

	return ret;
}
DEFINE_DEBUGFS_ATTRIBUTE(xrisp_sensorgroup_fops, xrisp_sensorgroup_pin_get,
			xrisp_sensorgroup_pin_set, "%llu\n");

static int xrisp_sensorgroup_debugfs_init(struct sensor_group *arg)
{
	arg->dentry = debugfs_create_dir("xrisp_sensorgroup", NULL);
	if (IS_ERR_OR_NULL(arg->dentry)) {
		XRISP_PR_ERROR("create debugfs fail");
		return -EINVAL;
	}
	debugfs_create_file("set_pin", 0660, arg->dentry, arg, &xrisp_sensorgroup_fops);
	return 0;
}

static void xrisp_sensorgroup_debugfs_exit(struct sensor_group *arg)
{
	debugfs_remove(arg->dentry);
}

int xrisp_sensor_group_get(void)
{
	return sensor_g.type;
}
EXPORT_SYMBOL_GPL(xrisp_sensor_group_get);

static int sensorgroup_get_node(struct sensor_group *arg)
{
	struct device_node *np;

	np = of_find_node_by_name(NULL, "sensor_group");
	if (np == NULL) {
		XRISP_PR_INFO("No sensor group supported");
		arg->group_supported = false;
		return 0;
	}

	arg->group_supported = true;
	arg->np = np;

	XRISP_PR_DEBUG("sensor group node found");

	return 0;
}

static int sensorgroup_init_pinctrl_info(struct pinctrl_info *info, struct device *dev)
{
	struct device_node *np = NULL;
	const char *state_name;
	int i, ret = 0;

	if (!info || !dev || dev->of_node == NULL)
		return -EINVAL;

	np = dev->of_node;
	info->pinctrl = devm_pinctrl_get(dev);
	if (IS_ERR_OR_NULL(info->pinctrl)) {
		ret = -EINVAL;
		XRISP_PR_ERROR("Failed to get pinctrl: %d\n", ret);
		return ret;
	}

	for (i = 0; i < PINCTRL_STATE_NUM; i++) {
		ret = of_property_read_string_index(np, "pinctrl-names", i, &state_name);
		if (ret < 0)
			break;
		info->states[i] = pinctrl_lookup_state(info->pinctrl, state_name);
		if (IS_ERR(info->states[i])) {
			XRISP_PR_ERROR("State '%s' lookup failed: %ld\n",
					state_name, PTR_ERR(info->states[i]));
			return PTR_ERR(info->states[i]);
		}
		XRISP_PR_DEBUG("Pre-loaded state: '%s'\n", state_name);
		strncpy(info->state_names[i], state_name, PINCTRL_STATE_NAMELEN-1);
	}

	return ret;
}

static int sensorgroup_init_gpio_info(struct sensor_group *arg, struct device *dev)
{
	int ret;
	int gpio_num;

	gpio_num = of_get_named_gpio(arg->np, "group_gpio", 0);
	if (gpio_num < 0) {
		XRISP_PR_ERROR("Failed to find gpio info: %d\n", gpio_num);
		return gpio_num;
	}
	arg->gpio_num = gpio_num;

	#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
	ret = devm_gpio_request_one(dev, gpio_num, GPIOF_IN, "group_gpio");
	#else
	ret = devm_gpio_request(dev, gpio_num, "group_gpio");
	#endif
	if (ret) {
		XRISP_PR_ERROR("request gpio fail\n");
		return ret;
	}
	gpio_direction_input(gpio_num);

	return 0;
}

static int sensorgroup_init_type_addr_info(struct sensor_group *arg, struct platform_device *pdev)
{
	int ret;
	struct resource *res;
	uint32_t sc_basesize;
	unsigned int bit_pos;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res != NULL) {
		sc_basesize = resource_size(res);
		arg->sc_baseaddr = devm_ioremap(&pdev->dev, res->start, sc_basesize);
		if (arg->sc_baseaddr != NULL) {
			// get bit pos
			ret = of_property_read_u32(pdev->dev.of_node, "bit-pos", &bit_pos);
			if (ret < 0) {
				XRISP_PR_ERROR("get bit_pos failure");
				return ret;
			}
			if (bit_pos + WRITE_MASK_ENABLE > 32) {
				XRISP_PR_ERROR("bit_pos %u out of range [0,15]", bit_pos);
				return -EINVAL;
			}
			arg->bit_pos = bit_pos;
		}
	}

	return 0;
}

static void sensorgroup_put_node(struct sensor_group *arg)
{
	if (arg->np)
		of_node_put(arg->np);
}

static int xrisp_sensorgroup_get_res(struct sensor_group *arg)
{
	int ret = 0;
	struct platform_device *pdev;
	struct device *dev;

	if (arg == NULL || arg->group_supported == false)
		return -EINVAL;
	pdev = arg->pdev;
	dev = arg->dev;

	ret = sensorgroup_init_pinctrl_info(arg->pinctrl_info, dev);
	if (ret) {
		XRISP_PR_ERROR("Failed to get pinctrl from node\n");
		return ret;
	}

	ret = sensorgroup_init_gpio_info(arg, dev);
	if (ret) {
		XRISP_PR_ERROR("Failed to init gpio\n");
		return ret;
	}

	ret = sensorgroup_init_type_addr_info(arg, pdev);
	if (ret) {
		XRISP_PR_ERROR("Failed to init type addr\n");
		return ret;
	}

	return 0;
}

static void xrisp_sensorgroup_put_res(struct sensor_group *arg)
{
	if (arg == NULL)
		return;
	if (arg->group_supported == false)
		return;

	sensorgroup_put_node(arg);
}

static int xrisp_sensorgroup_getconfig(struct sensor_group *arg, enum sensor_group_pin_value *pinvalue)
{
	int ret = 0;
	int orig_ret = 0;
	int value[3];
	struct pinctrl_info *info = arg->pinctrl_info;

	ret = pinctrl_select_state(info->pinctrl, info->states[1]);
	if (ret < 0) {
		XRISP_PR_ERROR("Failed to select pinctrl state: %d\n", ret);
		orig_ret = ret;
		goto rollback;
	}

	value[1] = gpio_get_value(arg->gpio_num);
	XRISP_PR_DEBUG("value down = %d", value[1]);
	ret = pinctrl_select_state(info->pinctrl, info->states[2]);
	if (ret < 0) {
		XRISP_PR_ERROR("Failed to select pinctrl state: %d\n", ret);
		orig_ret = ret;
		goto rollback;
	}

	value[2] = gpio_get_value(arg->gpio_num);
	XRISP_PR_DEBUG("value up = %d", value[2]);
	if ((value[1] == value[2]) && (value[1] == 0))
		*pinvalue = PULLDOWN_PIN;
	else if ((value[1] == value[2]) && (value[1] == 1))
		*pinvalue = PULLUP_PIN;
	else
		*pinvalue = FLOAT_PIN;

rollback:
	ret = pinctrl_select_state(info->pinctrl, info->states[0]);

	return orig_ret ? orig_ret : ret;
}

static void xrisp_sensorgroup_type_reg_set(struct sensor_group *arg)
{
	uint32_t new_val = 0;
	uint32_t reg_val = 0;
	uint32_t type_bit = (arg->type == SENSOR_GROUP_PLATE) ? 1 : 0;
	unsigned long flags;

	spin_lock_irqsave(&arg->reg_lock, flags);
	reg_val = readl(arg->sc_baseaddr);
	new_val = SET_FIELD((reg_val), (arg->bit_pos), (1), (type_bit));
	writel(new_val, arg->sc_baseaddr);
	spin_unlock_irqrestore(&arg->reg_lock, flags);
}

static int xrisp_sensorgroup_judge(struct sensor_group *arg)
{
	int ret = 0;
	enum sensor_group_pin_value value = PULLDOWN_PIN;

	ret = xrisp_sensorgroup_getconfig(arg, &value);
	if (ret)
		return -EINVAL;
	XRISP_PR_DEBUG("Got sensor group pin == %d", value);

	if (value == PULLDOWN_PIN)
		arg->type = SENSOR_GROUP_PLATE;
	else
		arg->type = SENSOR_GROUP_BASE;

	XRISP_PR_DEBUG("Sensor group type == %d", arg->type);

	if (arg->sc_baseaddr != NULL)
		xrisp_sensorgroup_type_reg_set(arg);
	return 0;
}

static int xrisp_sensorgroup_probe(struct platform_device *pdev)
{
	int ret = 0;

	sensor_g.pdev = pdev;
	sensor_g.dev = &pdev->dev;
	sensor_g.np = (sensor_g.dev)->of_node;
	spin_lock_init(&sensor_g.reg_lock);
	sensor_g.pinctrl_info = devm_kzalloc(&pdev->dev,
				sizeof(struct pinctrl_info), GFP_KERNEL);
	if (!sensor_g.pinctrl_info) {
		XRISP_PR_ERROR("alloc pinctrl_info fail.");
		return -ENOMEM;
	}

	ret = xrisp_sensorgroup_get_res(&sensor_g);
	if (ret) {
		XRISP_PR_ERROR("xrisp_sensorgroup_get_res fail, ret = %d", ret);
		return -EINVAL;
	}

	ret = xrisp_sensorgroup_judge(&sensor_g);
	if (ret) {
		XRISP_PR_ERROR("xrisp_sensorgroup_judge fail, ret = %d", ret);
		return -EINVAL;
	}

	xrisp_sensorgroup_debugfs_init(&sensor_g);

	return 0;
}

static void xrisp_sensorgroup_remove(struct platform_device *pdev)
{
	xrisp_sensorgroup_debugfs_exit(&sensor_g);
	xrisp_sensorgroup_put_res(&sensor_g);
}

static const struct of_device_id xrisp_sensorgroup_dt_match[] = {
	{.compatible = "xrisp,sensor_group"},
	{ }
};
MODULE_DEVICE_TABLE(of, xrisp_sensorgroup_dt_match);

static struct platform_driver xrisp_sensorgroup_driver = {
	.probe = xrisp_sensorgroup_probe,
	.remove = xrisp_sensorgroup_remove,
	.driver = {
		.name = "xrisp,sensor_group",
		.owner = THIS_MODULE,
		.of_match_table = xrisp_sensorgroup_dt_match,
	},
};

__maybe_unused int xrisp_sensor_group_init(void)
{
	int32_t ret = 0;

	memset(&sensor_g, 0, sizeof(sensor_g));

	ret = sensorgroup_get_node(&sensor_g);
	if (ret) {
		XRISP_PR_ERROR("sensorgroup_get_node failed, ret:%d", ret);
		return ret;
	}

	if (sensor_g.group_supported == false) {
		sensor_g.type = SENSOR_GROUP_BASE;
		XRISP_PR_INFO("Platform use BASE Plate for no support");
	} else {
		ret = platform_driver_register(&xrisp_sensorgroup_driver);
		if (ret < 0)
			XRISP_PR_ERROR("register platform failed, ret:%d", ret);
	}
	//sysfs
	xrisp_sensorgroup_sysfs_init(&sensor_g);
	return ret;
}

__maybe_unused void xrisp_sensor_group_exit(void)
{
	if (sensor_g.group_supported == true)
		platform_driver_unregister(&xrisp_sensorgroup_driver);
	//sysfs
	xrisp_sensorgroup_sysfs_exit(&sensor_g);
}

MODULE_DESCRIPTION("xrisp sensorgroup driver");
MODULE_LICENSE("GPL");
