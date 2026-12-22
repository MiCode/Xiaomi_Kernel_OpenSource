/*
 * Bluetooth Broadcom GPIO and Low Power Mode control
 *
 *  Copyright (C) 2011 Samsung Electronics Co., Ltd.
 *  Copyright (C) 2011 Google, Inc.
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 */

#define DEBUG

#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/gpio.h>
#include <linux/hrtimer.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of_gpio.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include <linux/of_irq.h>
#include <linux/slab.h>
#include <linux/pinctrl/consumer.h>
#include <linux/version.h>



struct bluetooth_silab_platform_data {
    /* Bluetooth enable gpio */
    int bt_gpio_en;
    /* Bluetooth reset gpio */
    int bt_gpio_rst;
};

static struct of_device_id bt_dt_match_table[] = {
    {    .compatible = "silab,btdriver" },
    {}
};

static struct bluetooth_silab_platform_data *bt_power_pdata;

static ssize_t ble_en_show(struct device *dev, struct device_attribute *attr, char *buf)
{
    int len = 0;
    return len;
}

static ssize_t ble_en_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t size)
{
    unsigned long state = simple_strtoul(buf, NULL, 10);

    if (state) {
        gpio_set_value(bt_power_pdata->bt_gpio_en, 1);
    } else {
        gpio_set_value(bt_power_pdata->bt_gpio_en, 0);
    }
    pr_err("[BT] ble enable set %lu\n", state);
    return size;
}

static ssize_t ble_reset_show(struct device *dev, struct device_attribute *attr, char *buf)
{
    int len = 0;
    return len;
}

static ssize_t ble_reset_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t size)
{

    unsigned long state = simple_strtoul(buf, NULL, 10);

    if (state) {
        gpio_set_value(bt_power_pdata->bt_gpio_rst, 1);
    } else {
        gpio_set_value(bt_power_pdata->bt_gpio_rst, 0);
    }
    pr_err("[BT] ble reset set %lu\n", state);
    return size;
}


static int bt_populate_dt_pinfo(struct platform_device *pdev)
{
    pr_err("[BT] efr32 dt_info\n");

    if (!bt_power_pdata)
        return -ENOMEM;

    if (pdev->dev.of_node) {
        bt_power_pdata->bt_gpio_en =
            of_get_named_gpio(pdev->dev.of_node,
                        "silab,ble-enable-gpio", 0);
        bt_power_pdata->bt_gpio_rst =
            of_get_named_gpio(pdev->dev.of_node,
                        "silab,ble-reset-gpio", 0);

        if (bt_power_pdata->bt_gpio_en < 0) {
            pr_err("bt-enable-gpio not provided in device tree");
            return bt_power_pdata->bt_gpio_en;
        }
        if (bt_power_pdata->bt_gpio_rst < 0) {
            pr_err("bt-reset-gpio not provided in device tree");
            return bt_power_pdata->bt_gpio_rst;
        }
        pr_err("[BT] bt_en pin is %d\n", bt_power_pdata->bt_gpio_en);
        pr_err("[BT] bt_rst pin is %d\n", bt_power_pdata->bt_gpio_rst);
    }
    return 0;
}

static DEVICE_ATTR(BLE_RST, 0644, ble_reset_show, ble_reset_store);
static DEVICE_ATTR(BLE_EN, 0644, ble_en_show, ble_en_store);

static int bluetooth_efr32_probe(struct platform_device *pdev)
{
    int rc = 0;
    int rc1 = 0;
    int ret;
    int ret1;

    pr_err("[BT] %s\n", __func__);

    if (!bt_power_pdata)
        bt_power_pdata =
                kzalloc(sizeof(struct bluetooth_silab_platform_data), GFP_KERNEL);

    if (!bt_power_pdata) {
        pr_err("Failed to allocate memory");
        return -ENOMEM;
    }

    if (pdev->dev.of_node) {
        ret = bt_populate_dt_pinfo(pdev);
        if (ret < 0) {
            pr_err("[BT] Failed to populate device tree info\n");
            return ret;
        }
        pdev->dev.platform_data = bt_power_pdata;
    }

    pr_err("[BT] %s gpio_request \n", __func__);

    rc = gpio_request(bt_power_pdata->bt_gpio_en, "bt_efr32_en_gpio");
    if (rc) {
        pr_err("[BT] %s: gpio_request for GPIO_BT_EN is failed", __func__);
        gpio_free(bt_power_pdata->bt_gpio_en);
    }

    rc1 = gpio_request(bt_power_pdata->bt_gpio_rst, "bt_efr32_rst_gpio");
    if (rc1) {
        pr_err("[BT] %s: gpio_request for GPIO_BT_RST is failed", __func__);
        gpio_free(bt_power_pdata->bt_gpio_rst);
    }

    pr_err("[BT] %s gpio_direction_output \n", __func__);

    gpio_direction_output(bt_power_pdata->bt_gpio_en, 0);
    gpio_direction_output(bt_power_pdata->bt_gpio_rst, 1);

    ret = device_create_file(&pdev->dev, &dev_attr_BLE_RST);
    if (ret) {
        pr_err("[BT] %s create BLE_RST failed \n", __func__);
    }
    ret1 = device_create_file(&pdev->dev, &dev_attr_BLE_EN);
        if (ret1) {
        pr_err("[BT] %s create BLE_EN failed \n", __func__);
    }
    return ret;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int bluetooth_efr32_remove(struct platform_device *pdev)
#else
static void bluetooth_efr32_remove(struct platform_device *pdev)
#endif
{
        pr_err("[BT] %s\n", __func__);
        gpio_set_value(bt_power_pdata->bt_gpio_en, 0);
        gpio_set_value(bt_power_pdata->bt_gpio_rst, 1);
        gpio_free(bt_power_pdata->bt_gpio_en);
        gpio_free(bt_power_pdata->bt_gpio_rst);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
        return 0;
#endif
}


static struct platform_driver bluetooth_efr32_platform_driver = {
        .probe = bluetooth_efr32_probe,
        .remove = bluetooth_efr32_remove,
        .driver = {
        .name = "bluetooth_efr32",
        .owner = THIS_MODULE,
        .of_match_table = of_match_ptr(bt_dt_match_table),
        },
};

static int __init bluetooth_efr32_init(void)
{
    int ret;

    pr_err("[BT] %s\n", __func__);
    pr_err("[BT] %s platform_driver_register123 \n", __func__);

    ret = platform_driver_register(&bluetooth_efr32_platform_driver);
    pr_err("[BT] %s platform_driver_register ret = %d \n", __func__, ret);
    if (ret) {
        pr_err("[BT] %s failed\n", __func__);
    }
    return ret;
}

static void __exit bluetooth_efr32_exit(void)
{
    platform_driver_unregister(&bluetooth_efr32_platform_driver);
}

module_init(bluetooth_efr32_init);
module_exit(bluetooth_efr32_exit);

MODULE_ALIAS("platform:efr32");
MODULE_DESCRIPTION("bluetooth_efr32");
MODULE_LICENSE("GPL");