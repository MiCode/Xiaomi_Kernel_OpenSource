// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "io_manager", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "io_manager", __func__, __LINE__

#include <linux/device.h>
#include <linux/of.h>
#include <linux/string.h>
#include <linux/of_device.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include <linux/pinctrl/consumer.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/clk.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include <linux/module.h>
#include <linux/of_platform.h>
#include <linux/version.h>
#include "xrisp_com_top.h"
#include "xrisp_io_mgr.h"
#include "xrisp_log.h"

static struct io_mgr_dev *g_io_mgr;

static struct io_mgr_dev *xrisp_io_mgr_get_context(void)
{
	return g_io_mgr;
}

static int xrisp_io_mgr_pinctrl_select_state(struct io_mgr_dev *io_mgr, int idx, bool active)
{
	int ret = 0;
	struct cam_io_dt *dt_info = NULL;
	struct cam_pin_state *pin_stat = NULL;

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return -EINVAL;
	}

	if (io_mgr->pinctrl == NULL) {
		XRISP_PR_ERROR("Not support pinctrl");
		return 0;
	}
	dt_info = &io_mgr->dt_info;

	if (idx >= dt_info->pin_share_tab_num) {
		XRISP_PR_ERROR("Invalid idx:%d pin_share_tab_num:%d.",
			idx, dt_info->pin_share_tab_num);
		return -EINVAL;
	}

	pin_stat = &(io_mgr->pin_stat[idx]);
	if (pin_stat->state == PIN_STATE_PUT) {
		XRISP_PR_ERROR("pinctrl:%s already been put.", dt_info->pin_share_tab_names[idx]);
		return -EINVAL;
	}

	if (active && (pin_stat->state != PIN_STATE_ACTIVE)) {
		ret = pinctrl_select_state(io_mgr->pinctrl, pin_stat->active);
		if (ret) {
			XRISP_PR_ERROR("pinctrl:%s select to active failure.",
				dt_info->pin_share_tab_names[idx]);
			return ret;
		}
		pin_stat->state = PIN_STATE_ACTIVE;
	} else if (!active && (pin_stat->state == PIN_STATE_ACTIVE)) {
		ret = pinctrl_select_state(io_mgr->pinctrl, pin_stat->suspend);
		if (ret) {
			XRISP_PR_ERROR("pinctrl:%s select to suspend failure.",
				dt_info->pin_share_tab_names[idx]);
			return ret;
		}
		pin_stat->state = PIN_STATE_SUSPEND;
	} else {
		XRISP_PR_INFO("state is %d, active:%d", pin_stat->state, active);
	}

	return ret;
}

static bool xrisp_io_mgr_find_if_in_pin_share_tab(uint32_t gpio_num)
{
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	struct cam_io_dt *dt_info = NULL;
	bool found = false;
	int i = 0;

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return false;
	}
	dt_info = &io_mgr->dt_info;
	for (i = 0; i < dt_info->pin_share_tab_num; i++) {
		if (gpio_num == dt_info->pin_share_tab[i]) {
			found = true;
			break;
		}
	}

	return found;
}

static struct cam_pin_desc *xrisp_io_mgr_find_if_in_pin_share_list(uint32_t gpio_num)
{
	struct cam_pin_desc *pin_desc = NULL;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return NULL;
	}
	list_for_each_entry(pin_desc, &io_mgr->pin_share_list, list) {
		if (gpio_num == pin_desc->gpio_num)
			return pin_desc;
	}
	return NULL;
}

static int xrisp_io_mgr_get_idx_from_pin_share_table(uint32_t gpio_num)
{
	int    idx = 0;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	struct cam_io_dt *dt_info = NULL;

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return -EINVAL;
	}
	dt_info = &io_mgr->dt_info;

	for (idx = 0; idx < dt_info->pin_share_tab_num; idx++) {
		if (gpio_num == dt_info->pin_share_tab[idx])
			break;
	}

	if (idx >= dt_info->pin_share_tab_num)
		return -EINVAL;

	return idx;
}

static struct cam_pin_desc *xrisp_io_mgr_pin_active_add_list(uint32_t gpio_num)
{
	int ret = 0;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	struct cam_pin_desc *pin_desc = NULL;
	struct cam_io_dt *dt_info = NULL;
	int idx = 0;

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL.");
		return NULL;
	}
	dt_info = &io_mgr->dt_info;
	idx = xrisp_io_mgr_get_idx_from_pin_share_table(gpio_num);
	if (idx < 0) {
		XRISP_PR_ERROR("Get gpio_num:%d idx:%d failure from pin_share_tab.",
			gpio_num, idx);
		return NULL;
	}
	ret = xrisp_io_mgr_pinctrl_select_state(io_mgr, idx, true);
	if (ret) {
		XRISP_PR_ERROR("gpio_num:%d select to active failure.", gpio_num);
		return NULL;
	}

	pin_desc = devm_kzalloc(g_io_mgr->dev, sizeof(struct cam_pin_desc), GFP_KERNEL);
	if (pin_desc == NULL) {
		XRISP_PR_ERROR("alloc pin_desc failure for gpio_num:%d.", gpio_num);
		goto pin_suspend;
	}
	if (strlen(dt_info->pin_share_tab_names[idx]) >= MAX_PIN_NAME_BYTE_SIZE) {
		strncpy(pin_desc->gpio_name, dt_info->pin_share_tab_names[idx],
			MAX_PIN_NAME_BYTE_SIZE);
	} else {
		strncpy(pin_desc->gpio_name, dt_info->pin_share_tab_names[idx],
			strlen(dt_info->pin_share_tab_names[idx]));
	}
	pin_desc->gpio_num = gpio_num;
	pin_desc->active_cnt = 1;
	pin_desc->request_cnt = 0;
	pin_desc->pwr_cnt = 0;
	INIT_LIST_HEAD(&pin_desc->list);
	list_add_tail(&pin_desc->list, &io_mgr->pin_share_list);
	XRISP_PR_INFO("pin:%d set to active.", gpio_num);

	return pin_desc;

pin_suspend:
	xrisp_io_mgr_pinctrl_select_state(io_mgr, idx, false);
	return NULL;
}

static int xrisp_io_mgr_pin_suspend_del_list(struct cam_pin_desc *pin_desc, uint32_t gpio_num)
{
	int ret = 0;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	int idx = 0;

	if ((io_mgr == NULL) || (pin_desc == NULL)) {
		XRISP_PR_ERROR("Invalid param.");
		return -EINVAL;
	}

	if (pin_desc->gpio_num != gpio_num) {
		XRISP_PR_ERROR("Mismatch gpio_num:%d pin_desc->gpio_num:%d.",
			gpio_num, pin_desc->gpio_num);
		return -EINVAL;
	}

	idx = xrisp_io_mgr_get_idx_from_pin_share_table(gpio_num);
	if (idx < 0) {
		XRISP_PR_ERROR("Get gpio_num:%d idx:%d failure from pin_share_tab.",
			gpio_num, idx);
		return -EINVAL;
	}
	XRISP_PR_INFO("pin:%d set to suspend.", gpio_num);
	ret = xrisp_io_mgr_pinctrl_select_state(io_mgr, idx, false);
	if (ret)
		XRISP_PR_ERROR("gpio_num:%d select to suspend failure.", gpio_num);

	list_del_init(&pin_desc->list);
	devm_kfree(g_io_mgr->dev, pin_desc);

	return ret;
}

int xrisp_io_mgr_pin_active(struct device *dev, uint32_t gpio_num)
{
	int ret = 0;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	bool is_share_pin = false;
	struct cam_pin_desc *pin_desc = NULL;

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return -EINVAL;
	}

	mutex_lock(&io_mgr->pin_mlock);
	is_share_pin = xrisp_io_mgr_find_if_in_pin_share_tab(gpio_num);
	if (!is_share_pin) {
		XRISP_PR_ERROR("gpio_num:%d is not share pin.", gpio_num);
		ret = -EINVAL;
		goto free_lock;
	}

	pin_desc = xrisp_io_mgr_find_if_in_pin_share_list(gpio_num);
	if (pin_desc) {
		pin_desc->active_cnt++;
		XRISP_PR_INFO("gpio_num:%d active_cnt:%d.", gpio_num, pin_desc->active_cnt);
	} else {
		pin_desc = xrisp_io_mgr_pin_active_add_list(gpio_num);
		if (pin_desc == NULL) {
			XRISP_PR_ERROR("Add pin:%d to pin_share_list failure.", gpio_num);
			ret = -EINVAL;
			goto free_lock;
		}
	}

free_lock:
	mutex_unlock(&io_mgr->pin_mlock);
	return ret;
}
EXPORT_SYMBOL_GPL(xrisp_io_mgr_pin_active);

int xrisp_io_mgr_pin_suspend(struct device *dev, uint32_t gpio_num)
{
	int ret = 0;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	bool is_share_pin = false;
	struct cam_pin_desc *pin_desc = NULL;

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return -EINVAL;
	}

	mutex_lock(&io_mgr->pin_mlock);
	is_share_pin = xrisp_io_mgr_find_if_in_pin_share_tab(gpio_num);
	if (!is_share_pin) {
		XRISP_PR_ERROR("gpio_num:%d is not share pin.", gpio_num);
		ret = -EINVAL;
		goto free_lock;
	}

	pin_desc = xrisp_io_mgr_find_if_in_pin_share_list(gpio_num);
	if (pin_desc) {
		XRISP_PR_INFO("gpio_num:%d active_cnt:%d.", gpio_num, pin_desc->active_cnt);
		if (pin_desc->active_cnt > 1) {
			pin_desc->active_cnt--;
		} else {
			ret = xrisp_io_mgr_pin_suspend_del_list(pin_desc, gpio_num);
			if (ret) {
				XRISP_PR_ERROR("pin:%d suspend failure.", gpio_num);
				goto free_lock;
			}
		}
	} else {
		XRISP_PR_ERROR("pin:%d is not in pin_share_list.", gpio_num);
		ret = -EINVAL;
		goto free_lock;
	}

free_lock:
	mutex_unlock(&io_mgr->pin_mlock);

	return ret;
}
EXPORT_SYMBOL_GPL(xrisp_io_mgr_pin_suspend);

int xrisp_io_mgr_pin_request(struct device *dev, uint32_t gpio_num)
{
	int ret = 0;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	struct cam_pin_desc *pin_desc = NULL;

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return -EINVAL;
	}

	ret = xrisp_io_mgr_pin_active(dev, gpio_num);
	if (ret) {
		XRISP_PR_ERROR("pin:%d active failure.", gpio_num);
		return ret;
	}

	mutex_lock(&io_mgr->pin_mlock);
	pin_desc = xrisp_io_mgr_find_if_in_pin_share_list(gpio_num);
	if (pin_desc == NULL) {
		XRISP_PR_ERROR("No find pin:%d in pin_share_list.", gpio_num);
		ret = -EINVAL;
		goto free_lock;
	}
	if (pin_desc->request_cnt == 0) {
		ret = gpio_request_one(gpio_num,
			GPIOF_OUT_INIT_LOW, (const char *)pin_desc->gpio_name);
		if (ret) {
			XRISP_PR_ERROR("gpio:%d name:%s request failure ret:%d.",
				gpio_num, pin_desc->gpio_name, ret);
			goto free_lock;
		}
		pin_desc->request_cnt++;
		XRISP_PR_INFO("gpio_num:%d active_cnt:%d request:%d.",
			gpio_num, pin_desc->active_cnt, pin_desc->request_cnt);
	} else {
		pin_desc->request_cnt++;
		XRISP_PR_INFO("gpio_num:%d active_cnt:%d request_cnt:%d.",
			gpio_num, pin_desc->active_cnt, pin_desc->request_cnt);
	}

	mutex_unlock(&io_mgr->pin_mlock);
	return ret;

free_lock:
	mutex_unlock(&io_mgr->pin_mlock);
	xrisp_io_mgr_pin_suspend(dev, gpio_num);

	return ret;
}
EXPORT_SYMBOL_GPL(xrisp_io_mgr_pin_request);

int xrisp_io_mgr_pin_free(struct device *dev, uint32_t gpio_num)
{
	int ret = 0;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	bool is_share_pin = false;
	struct cam_pin_desc *pin_desc = NULL;

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return -EINVAL;
	}

	mutex_lock(&io_mgr->pin_mlock);
	is_share_pin = xrisp_io_mgr_find_if_in_pin_share_tab(gpio_num);
	if (!is_share_pin) {
		XRISP_PR_ERROR("gpio_num:%d is not share pin.", gpio_num);
		ret = -EINVAL;
		goto free_lock;
	}

	pin_desc = xrisp_io_mgr_find_if_in_pin_share_list(gpio_num);
	if (pin_desc == NULL) {
		XRISP_PR_ERROR("No find pin:%d in pin_share_list.", gpio_num);
		ret = -EINVAL;
		goto free_lock;
	}

	if (pin_desc->request_cnt == 1) {
		gpio_free(gpio_num);
		pin_desc->request_cnt = 0;
		XRISP_PR_INFO("gpio_num:%d free.", gpio_num);
	} else {
		pin_desc->request_cnt--;
		XRISP_PR_INFO("gpio_num:%d active_cnt:%d request_cnt:%d.",
			gpio_num, pin_desc->active_cnt, pin_desc->request_cnt);
	}

free_lock:
	mutex_unlock(&io_mgr->pin_mlock);
	if (ret == 0)
		xrisp_io_mgr_pin_suspend(dev, gpio_num);

	return ret;
}
EXPORT_SYMBOL_GPL(xrisp_io_mgr_pin_free);

int xrisp_io_mgr_pin_get_value(uint32_t gpio_num)
{
	int ret = 0;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	struct cam_pin_desc *pin_desc = NULL;

	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL.");
		return -EINVAL;
	}

	mutex_lock(&io_mgr->pin_mlock);
	pin_desc = xrisp_io_mgr_find_if_in_pin_share_list(gpio_num);
	if (pin_desc == NULL) {
		ret = -EINVAL;
		XRISP_PR_ERROR("No find pin:%d in pin_share_list.", gpio_num);
		goto free_lock;
	}
	if (pin_desc->request_cnt) {
		ret = gpio_get_value_cansleep(gpio_num);
	} else {
		ret = -EINVAL;
		XRISP_PR_ERROR("pin:%d is not request.", gpio_num);
		goto free_lock;
	}

free_lock:
	mutex_unlock(&io_mgr->pin_mlock);
	return ret;
}
EXPORT_SYMBOL_GPL(xrisp_io_mgr_pin_get_value);

int xrisp_io_mgr_pin_set_value(uint32_t gpio_num, int value)
{
	int ret = 0;
	struct io_mgr_dev *io_mgr = xrisp_io_mgr_get_context();
	bool is_share_pin = false;
	struct cam_pin_desc *pin_desc = NULL;

	if (!io_mgr) {
		XRISP_PR_ERROR("io_mgr is NULL.");
		return -EINVAL;
	}

	mutex_lock(&io_mgr->pin_mlock);
	is_share_pin = xrisp_io_mgr_find_if_in_pin_share_tab(gpio_num);
	if (!is_share_pin) {
		XRISP_PR_ERROR("gpio_num:%d is not share pin.", gpio_num);
		ret = -EINVAL;
		goto free_lock;
	}

	pin_desc = xrisp_io_mgr_find_if_in_pin_share_list(gpio_num);
	if (pin_desc == NULL) {
		XRISP_PR_ERROR("No find pin:%d in pin_share_list.", gpio_num);
		ret = -EINVAL;
		goto free_lock;
	}

	if (pin_desc->request_cnt < 1) {
		XRISP_PR_ERROR("gpio:%d is not request.", gpio_num);
		ret = -EINVAL;
		goto free_lock;

	}

	if (value) {
		pin_desc->pwr_cnt++;
		if (pin_desc->pwr_cnt < 2) {
			gpio_set_value_cansleep(gpio_num, value);
			XRISP_PR_INFO("gpio:%d set to HIGH.", gpio_num);
		}
	} else {
		if (pin_desc->pwr_cnt > 0)
			pin_desc->pwr_cnt--;
		if (pin_desc->pwr_cnt < 1) {
			gpio_set_value_cansleep(gpio_num, value);
			XRISP_PR_INFO("gpio:%d set to LOW.", gpio_num);
		}
	}

free_lock:
	mutex_unlock(&io_mgr->pin_mlock);
	return ret;
}
EXPORT_SYMBOL_GPL(xrisp_io_mgr_pin_set_value);

static int xrisp_io_mgr_pinctrl_init(struct io_mgr_dev *io_mgr)
{
	struct device *dev = NULL;
	struct cam_io_dt *dt_info = NULL;
	char pinctrl_active[64];
	char pinctrl_suspend[64];
	int i = 0;

	if ((io_mgr == NULL) || (io_mgr->dev == NULL)) {
		XRISP_PR_ERROR("io_mgr or dev are NULL");
		return -EINVAL;
	}

	dev = io_mgr->dev;
	dt_info = &io_mgr->dt_info;

	if (dt_info->pin_share_tab_num == 0) {
		XRISP_PR_DEBUG("No share pinctrl.");
		io_mgr->pinctrl = NULL;
		return 0;
	}

	io_mgr->pinctrl = devm_pinctrl_get(dev);
	if (IS_ERR_OR_NULL((void *)io_mgr->pinctrl)) {
		XRISP_PR_ERROR("Get pinctrl failure.");
		io_mgr->pinctrl = NULL;
		return 0;
	}

	for (i = 0; i < dt_info->pin_share_tab_num; i++) {
		snprintf(pinctrl_active, sizeof(pinctrl_active),
			"%s%s", dt_info->pin_share_tab_names[i], "_active");
		snprintf(pinctrl_suspend, sizeof(pinctrl_suspend),
			"%s%s", dt_info->pin_share_tab_names[i], "_suspend");
		io_mgr->pin_stat[i].active = pinctrl_lookup_state(io_mgr->pinctrl, pinctrl_active);
		if (IS_ERR_OR_NULL((void *)io_mgr->pin_stat[i].active)) {
			XRISP_PR_ERROR("Get %s failure.", pinctrl_active);
			return -EINVAL;
		}
		io_mgr->pin_stat[i].suspend = pinctrl_lookup_state(io_mgr->pinctrl, pinctrl_suspend);
		if (IS_ERR_OR_NULL((void *)io_mgr->pin_stat[i].suspend)) {
			XRISP_PR_ERROR("Get %s failure.", pinctrl_suspend);
			return -EINVAL;
		}
		io_mgr->pin_stat[i].state = PIN_STATE_GET;
	}

	return 0;
}

static int xrisp_io_mgr_dts_parse_pinctrl(struct io_mgr_dev *io_mgr)
{
	int ret = 0;
	struct device *dev = NULL;
	struct cam_io_dt *dt_info = NULL;
	struct device_node *of_node = NULL;
	int pin_names_num = 0;
	int i = 0;

	if ((io_mgr == NULL) || (io_mgr->dev == NULL)) {
		XRISP_PR_ERROR("io_mgr or dev are NULL");
		return -EINVAL;
	}
	dev = io_mgr->dev;
	dt_info = &io_mgr->dt_info;
	of_node = dev->of_node;
	if (of_node == NULL) {
		XRISP_PR_ERROR("of_node is NULL");
		return -EINVAL;
	}

	ret = of_count_phandle_with_args(of_node, "gpios", "#gpio-cells");
	if (ret <= 0) {
		XRISP_PR_DEBUG("no gpios found");
		dt_info->pin_share_tab_num = 0;
		return 0;
	}
	dt_info->pin_share_tab_num = ret;
	pin_names_num = of_property_count_strings(of_node, "pinctrl-share-names");
	if (pin_names_num != dt_info->pin_share_tab_num) {
		XRISP_PR_ERROR("Mismatch between pin_share_tab_num:%d and pin_names_num:%d.",
			dt_info->pin_share_tab_num, pin_names_num);
		return -EINVAL;
	}

	for (i = 0; i < pin_names_num; i++) {
		dt_info->pin_share_tab[i] = of_get_named_gpio(of_node, "gpios", i);
		ret = of_property_read_string_index(of_node, "pinctrl-share-names",
			i, &(dt_info->pin_share_tab_names[i]));
		if (ret) {
			XRISP_PR_ERROR("get pin_share_names[%d] num:%d failure.",
				i, pin_names_num);
			return ret;
		}
		XRISP_PR_INFO("get pin_share_names[%d]:%s gpio_num[%d]:%d.",
			i, dt_info->pin_share_tab_names[i], i, dt_info->pin_share_tab[i]);
	}

	return ret;
}

static int xrisp_io_mgr_dts_parse(struct io_mgr_dev *io_mgr)
{
	int ret;
	struct device         *dev;

	if ((io_mgr == NULL) || (io_mgr->dev == NULL)) {
		XRISP_PR_ERROR("io_mgr or dev are NULL");
		return -EINVAL;
	}

	dev = io_mgr->dev;
	ret = xrisp_io_mgr_dts_parse_pinctrl(io_mgr);
	if (ret) {
		if (ret == -ENODEV) {
			XRISP_PR_DEBUG("No share pinctrl.");
			return 0;
		}
		XRISP_PR_ERROR("Share pin parsing failure.");
		return ret;
	}
	ret = xrisp_io_mgr_pinctrl_init(io_mgr);
	if (ret) {
		XRISP_PR_ERROR("Share pin sub_init failure.");
		return ret;
	}

	return ret;
}

static int xrisp_io_mgr_probe(struct platform_device *pdev)
{
	int ret;
	struct io_mgr_dev *io_mgr;

	io_mgr = devm_kzalloc(&pdev->dev, sizeof(struct io_mgr_dev), GFP_KERNEL);
	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return -EINVAL;
	}

	io_mgr->dev = &pdev->dev;

	ret = xrisp_io_mgr_dts_parse(io_mgr);
	if (ret) {
		XRISP_PR_ERROR("io_mgr dts parse failed!");
		return -EINVAL;
	}

	INIT_LIST_HEAD(&io_mgr->pin_share_list);
	mutex_init(&io_mgr->pin_mlock);

	platform_set_drvdata(pdev, io_mgr);
	g_io_mgr = io_mgr;

	return ret;
}

static void xrisp_io_mgr_remove(struct platform_device *pdev)
{
	struct io_mgr_dev *io_mgr;

	io_mgr = platform_get_drvdata(pdev);
	if (io_mgr == NULL) {
		XRISP_PR_ERROR("io_mgr is NULL");
		return;
	}

	g_io_mgr = NULL;
	XRISP_PR_INFO("xrisp io_mgr remove success!\n");
}

static const struct of_device_id xrisp_io_mgr_dt_match[] = {
	{.compatible = "xring,io-mgr"},
	{ }
};

MODULE_DEVICE_TABLE(of, xrisp_io_mgr_dt_match);

static struct platform_driver xrisp_io_mgr_driver = {
	.probe = xrisp_io_mgr_probe,
	.remove = xrisp_io_mgr_remove,
	.driver = {
		.name = "xring,io-mgr",
		.owner = THIS_MODULE,
		.of_match_table = xrisp_io_mgr_dt_match,
	},
};

int xrisp_io_mgr_init(void)
{
	int32_t ret = 0;

	ret = platform_driver_register(&xrisp_io_mgr_driver);
	if (ret < 0)
		XRISP_PR_ERROR("platform_driver_register failed, ret =%d", ret);
	return ret;
}

void xrisp_io_mgr_exit(void)
{
	platform_driver_unregister(&xrisp_io_mgr_driver);
}

MODULE_DESCRIPTION("xrisp io manager driver");
MODULE_LICENSE("GPL");
