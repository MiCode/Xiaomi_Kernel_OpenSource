// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "sensor_dev", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "sensor_dev", __func__, __LINE__

#include <linux/device.h>
#include <linux/of.h>
#include <linux/string.h>
#include <linux/version.h>
#include <linux/of_device.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include <linux/regulator/consumer.h>
#include <linux/slab.h>
#include <linux/clk.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include <linux/module.h>
#include <linux/of_platform.h>
#include "xrisp_sensor_dev.h"
#include "xrisp_aoc_api.h"
#include "xrisp_log.h"
#include <soc/xring/sensorhub/ipc/shub_ipc_drv.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_sh_ap.h>
#include <dt-bindings/xring/platform-specific/sh_ipc_resource.h>

static struct cam_pm_dev *g_cam_sensor_tab[CAM_SENSOR_NUM_MAX];

struct cam_pm_dev *xrisp_sensor_get_context(uint32_t idx)
{
	if (idx < CAM_SENSOR_NUM_MAX)
		return g_cam_sensor_tab[idx];

	XRISP_PR_ERROR("Invalid idx:%d max:%d", idx, CAM_SENSOR_NUM_MAX);
	return NULL;
}

static int xrisp_sensor_gpio_pin_init_one(struct device *dev,
	const char *name, enum xr_camera_power_seq_type type,
	struct cam_gpio_info *gpio_info, struct cam_power_ctrl_gpio *gpio_seq)
{
	int32_t  ret;
	int32_t  val;
	struct device_node *of_node;
	uint32_t gpio_array_size;
	struct gpio  *gpio_tbl;

	if ((dev == NULL) || (name == NULL) || (gpio_info == NULL) || (gpio_seq == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	of_node = dev->of_node;
	gpio_tbl = gpio_info->gpio_tbl;
	if ((of_node == NULL) || (gpio_tbl == NULL)) {
		XRISP_PR_ERROR("of_node or gpio_tbl are NULL.");
		return -ENOMEM;
	}

	if (type < SENSOR_DVDD || type >= SENSOR_SEQ_TYPE_MAX) {
		XRISP_PR_ERROR("Invalid seq type:%d.", type);
		return -EINVAL;
	}
	gpio_array_size = gpio_info->gpio_tbl_size;

	ret = of_property_read_s32(of_node, name, &val);
	if (ret != -EINVAL) {
		if (ret < 0) {
			XRISP_PR_ERROR("get %s failed ret:%d.", name, ret);
			return ret;
		}
		if (val >= gpio_array_size) {
			XRISP_PR_ERROR("%s invalid val:%d.", name, val);
			return -EINVAL;
		}
		gpio_seq->gpio_num[type] = gpio_tbl[val].gpio;
		gpio_seq->valid[type] = 1;
	}

	return 0;
}

static int xrisp_sensor_gpio_pin_init(struct cam_pm_dev *cam_pm)
{
	int32_t  ret = 0;
	int i;
	struct device         *dev;
	struct cam_hw_info    *hw_info;
	struct cam_gpio_info  *gpio_info;
	struct cam_power_ctrl_gpio *gpio_seq;
	uint32_t gpio_array_size;
	struct cam_seq_name gpio_tab[] = {
		{"gpio-dvdd", SENSOR_DVDD},
		{"gpio-vana", SENSOR_AVDD},
		{"gpio-bob1", SENSOR_BOB1},
		{"gpio-af", SENSOR_AF},
		{"gpio-vois", SENSOR_OIS},
		{"gpio-vio", SENSOR_CAMIO},
		{"gpio-bob2", SENSOR_BOB2},
		{"gpio-rst", SENSOR_RESET},
		{"gpio-mclk", SENSOR_MCLK},
		{"gpio-standby", SENSOR_STANDBY},
		{"gpio-apert", SENSOR_APERT},
		{"gpio_custom1", SENSOR_CUSTOM_GPIO1},
		{"gpio_custom2", SENSOR_CUSTOM_GPIO2},
	};

	if ((cam_pm == NULL) || (cam_pm->hw_info == NULL) || (cam_pm->dev == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	hw_info = cam_pm->hw_info;
	gpio_info = &hw_info->gpio_info;
	dev = cam_pm->dev;

	gpio_array_size = gpio_info->gpio_tbl_size;
	if (!gpio_array_size) {
		XRISP_PR_ERROR("Invalid size of gpio table");
		return -EINVAL;
	}

	gpio_seq = &cam_pm->power_info.gpio_seq;
	memset(gpio_seq, 0x0, sizeof(struct cam_power_ctrl_gpio));

	for (i = 0; i < ARRAY_SIZE(gpio_tab); i++) {
		ret = xrisp_sensor_gpio_pin_init_one(dev,
			gpio_tab[i].name, gpio_tab[i].seq_type,
			gpio_info, gpio_seq);
		if (ret) {
			memset(gpio_seq, 0x0, sizeof(struct cam_power_ctrl_gpio));
			return ret;
		}
	}

	return ret;
}

static int xrisp_parse_power_table(struct cam_pm_dev *cam_pm)
{
	struct device *dev;
	struct device_node *of_node;
	struct device_node *power_node;
	struct cam_hw_info *hw_info;
	struct cam_power_ctrl_tab *power_tab;
	struct cam_power_ctrl *power_info;
	int i, m;
	int ret;
	struct cam_power_name power_type_tab[] = {
			{"sensor-pu", POWER_TYPE_SENSOR, 1},
			{"af-pu", POWER_TYPE_AF, 1},
			{"ois-pu", POWER_TYPE_OIS, 1},
			{"eeprom-pu", POWER_TYPE_EEPROM, 1},
			{"sensor-pd", POWER_TYPE_SENSOR, 0},
			{"af-pd", POWER_TYPE_AF, 0},
			{"ois-pd", POWER_TYPE_OIS, 0},
			{"eeprom-pd", POWER_TYPE_EEPROM, 0},
		};

	if ((cam_pm == NULL) || (cam_pm->dev == NULL) || (cam_pm->hw_info == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	dev = cam_pm->dev;
	hw_info = cam_pm->hw_info;
	of_node = dev->of_node;
	if (of_node == NULL) {
		XRISP_PR_ERROR("of_node is null");
		return -ENOMEM;
	}

	power_tab = devm_kzalloc(dev, sizeof(struct cam_power_ctrl_tab), GFP_KERNEL);
	if (power_tab == NULL) {
		XRISP_PR_ERROR("power_tab is null");
		return -ENOMEM;
	}
	hw_info->power_tab = power_tab;

	for (i = 0; i < ARRAY_SIZE(power_type_tab); i++) {
		power_node = of_parse_phandle(of_node, power_type_tab[i].name, 0);
		if (!power_node) {
			XRISP_PR_DEBUG("no find %s node", power_type_tab[i].name);
			continue;
		}
		m = power_type_tab[i].id;
		if (m >= MAX_POWER_TYPE) {
			XRISP_PR_ERROR("Invalid power type:%d.", m);
			continue;
		}
		if (power_type_tab[i].type)
			power_info = &power_tab->pu_settings[m];
		else
			power_info = &power_tab->pd_settings[m];

		ret = xrisp_sensor_util_get_dt_power_settings(dev,
			power_node, power_info);
		if (ret) {
			XRISP_PR_ERROR("parse %s failed.", power_type_tab[i].name);
			power_info->count = 0;
			continue;
		}
	}

	return 0;
}

static int xrisp_sensor_dts_parse(struct cam_pm_dev *cam_pm)
{
	int ret;
	struct device         *dev;
	struct device_node    *of_node;
	struct cam_hw_info    *hw_info;

	if ((cam_pm == NULL) || (cam_pm->dev == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -ENOMEM;
	}
	dev = cam_pm->dev;
	of_node = dev->of_node;
	if (of_node == NULL) {
		XRISP_PR_ERROR("of_node is null");
		return -ENOMEM;
	}

	hw_info = devm_kzalloc(dev, sizeof(struct cam_hw_info), GFP_KERNEL);
	if (hw_info == NULL) {
		XRISP_PR_ERROR("hw_info zalloc failure");
		return -ENOMEM;
	}
	cam_pm->hw_info = hw_info;
	hw_info->dev = dev;

	ret = of_property_read_u32(of_node, "cell-index", &hw_info->cell_idx);
	if (ret) {
		XRISP_PR_ERROR("read cell-index failed");
		return ret;
	}

	if (hw_info->cell_idx >= CAM_SENSOR_NUM_MAX) {
		XRISP_PR_ERROR("Invalid cell_idx:%d max:%d.",
			hw_info->cell_idx, CAM_SENSOR_NUM_MAX);
		return -EINVAL;
	}
	cam_pm->id = hw_info->cell_idx;

	if (of_property_read_bool(of_node, "virtual-sensor")) {
		cam_pm->virtual = true;
		XRISP_PR_INFO("camid:%d virtual sensor, skip power parse.", cam_pm->id);
		return 0;
	}

	/* Parse power-retry-times, default 0 if not specified */
	ret = of_property_read_u32(of_node, "power-retry-times", &hw_info->power_retry_times);
	if (ret) {
		hw_info->power_retry_times = 0;
		XRISP_PR_DEBUG("power-retry-times not specified, using default: 0");
	}

	/* Parse power-retry-delay, default 1ms if not specified */
	ret = of_property_read_u32(of_node, "power-retry-delay", &hw_info->power_retry_delay);
	if (ret) {
		hw_info->power_retry_delay = 1;
		XRISP_PR_DEBUG("power-retry-delay not specified, using default: 1ms");
	}

	of_property_read_string(of_node, "rgltr-callback-name", &hw_info->rgltr_callback_name);


	ret = xrisp_sensor_util_get_dt_regulator_info(dev, hw_info);
	if (ret)
		return ret;

	ret = xrisp_sensor_util_get_dt_clk_info(dev, hw_info);
	if (ret)
		return ret;

	ret = xrisp_sensor_util_get_dt_gpio_info(dev, hw_info);
	if (ret)
		return ret;

	ret = xrisp_sensor_util_get_dt_share_gpio_info(dev, hw_info);
	if (ret)
		return ret;

	ret = xrisp_sensor_gpio_pin_init(cam_pm);
	if (ret)
		return ret;

	xrisp_parse_power_table(cam_pm);
	XRISP_PR_DEBUG("cam sensor pm dts parse ok!");
	return ret;
}

static int xrisp_sensor_probe(struct platform_device *pdev)
{
	int ret = 0;
	int i;
	struct cam_pm_dev *cam_pm;
	const char *node_name = (pdev->dev.of_node) ? (pdev->dev.of_node->name) : "no device";

	XRISP_PR_DEBUG("start %s probe!\n", node_name);

	if (xrisp_sensor_util_get_sensorgroup_info(&pdev->dev)) {
		XRISP_PR_INFO("No such sensor dev for %s", node_name);
		return -ENODEV;
	}

	cam_pm = devm_kzalloc(&pdev->dev, sizeof(struct cam_pm_dev), GFP_KERNEL);
	if (cam_pm == NULL) {
		XRISP_PR_ERROR("cam_pm zalloc failure");
		return -ENOMEM;
	}

	cam_pm->pdev = pdev;
	cam_pm->dev = &pdev->dev;

	ret = xrisp_sensor_dts_parse(cam_pm);
	if (ret) {
		XRISP_PR_ERROR("dts parse failed!");
		return -EINVAL;
	}

	if (!cam_pm->virtual) {
		ret = xrisp_sensor_util_get_clk_resource(&pdev->dev, cam_pm->hw_info);
		if (ret) {
			XRISP_PR_ERROR("get clk resource failed!");
			return -EINVAL;
		}
		ret = xrisp_sensor_util_get_regulator_resource(&pdev->dev, cam_pm->hw_info);
		if (ret) {
			XRISP_PR_ERROR("get regulator resource failed!");
			return -EINVAL;
		}
		ret = xrisp_sensor_util_get_pinctrl_resource(&pdev->dev, cam_pm->hw_info);
		if (ret) {
			XRISP_PR_ERROR("get pinctrl resource failed!");
			return -EINVAL;
		}
		xrisp_sensor_ois_init(cam_pm);
	}
	xrisp_sensor_debugfs_init(cam_pm);
	mutex_init(&cam_pm->mlock);
	atomic_set(&cam_pm->ap_ipc_pending, 0);
	platform_set_drvdata(pdev, cam_pm);
	g_cam_sensor_tab[cam_pm->id] = cam_pm;

	/* NEW: register regulator notifier for reset detection */
	if (cam_pm->hw_info->rgltr_callback_name) {
		for (i = 0; i < cam_pm->hw_info->num_rgltr; i++) {
			if (cam_pm->hw_info->rgltr[i] &&
				!strcmp(cam_pm->hw_info->rgltr_name[i],
				       cam_pm->hw_info->rgltr_callback_name)) {
				cam_pm->hw_info->rgltr_callback_nb.notifier_call =
					xrisp_rgltr_notifier_cb;
				regulator_register_notifier(cam_pm->hw_info->rgltr[i],
					&cam_pm->hw_info->rgltr_callback_nb);
				XRISP_PR_INFO("regulator notifier registered on %s",
					cam_pm->hw_info->rgltr_name[i]);
				break;
			}
		}
	}


	XRISP_PR_DEBUG("camid:%d (%s) xrisp sensor probe success!", cam_pm->id, node_name);

	return ret;
}

static void xrisp_sensor_remove(struct platform_device *pdev)
{
	struct cam_pm_dev *cam_pm;
	int i;

	cam_pm = platform_get_drvdata(pdev);
	if (cam_pm == NULL) {
		XRISP_PR_ERROR("cam_pm is NULL");
		return;
	}
	xrisp_sensor_debugfs_exit(cam_pm);

	for (i = 0; i < CAM_SENSOR_NUM_MAX; i++) {
		if (g_cam_sensor_tab[i] == cam_pm) {
			g_cam_sensor_tab[i] = NULL;
			break;
		}
	}

	/* NEW: explicitly unregister notifier before regulator handle is freed */
	if (cam_pm->hw_info && cam_pm->hw_info->rgltr_callback_name) {
		for (i = 0; i < cam_pm->hw_info->num_rgltr; i++) {
			if (cam_pm->hw_info->rgltr[i] &&
				!strcmp(cam_pm->hw_info->rgltr_name[i],
				       cam_pm->hw_info->rgltr_callback_name)) {
				regulator_unregister_notifier(cam_pm->hw_info->rgltr[i],
					&cam_pm->hw_info->rgltr_callback_nb);
				break;
			}
		}
	}

	XRISP_PR_INFO("camid:%d xrisp_sensor_pm_remove success!", cam_pm->id);
}

static const struct of_device_id xrisp_sensor_dt_match[] = {
	{.compatible = "xring,cam-sensor"},
	{ }
};

MODULE_DEVICE_TABLE(of, xrisp_sensor_dt_match);

static struct platform_driver xrisp_sensor_driver = {
	.probe = xrisp_sensor_probe,
	.remove = xrisp_sensor_remove,
	.driver = {
		.name = "xring,camera_sensor",
		.owner = THIS_MODULE,
		.of_match_table = xrisp_sensor_dt_match,
	},
};

static int ois_ipc_recv_callback(struct ipc_pkt *pkt, u16 tag, u8 cmd, void *arg)
{
	uint32_t sensor_id;
	uint16_t sensor_num;
	int i;

	if (IS_ERR_OR_NULL(pkt))
		return -EFAULT;

	if (tag != TAG_SH_OIS)
		return -EINVAL;

	sensor_num = pkt->header.data_len / 4;
	for (i = 0; i < sensor_num; i++) {
		sensor_id = *(uint32_t *)(void *)(pkt->data + 4 * i);
		xrisp_sensor_ois_complete(sensor_id);
	}

	return 0;
}

__maybe_unused
static struct ipc_notifier_info ois_notifier_block = {
	.callback = ois_ipc_recv_callback,
	.arg = NULL,
};

static int xrisp_ois_mbox_register(void)
{
	int ret = 0;

	ret = sh_register_recv_notifier(SHUB_IPC_VC_LPIS_NS_AP_SH_OIS, TAG_SH_OIS, &ois_notifier_block);
	if (ret)
		XRISP_PR_ERROR("ois mbox register fail ret:%d", ret);

	return ret;
}

static int xrisp_ois_mbox_unregister(void)
{
	int ret = 0;

	ret = sh_unregister_recv_notifier(SHUB_IPC_VC_LPIS_NS_AP_SH_OIS, TAG_SH_OIS, &ois_notifier_block);
	if (ret)
		XRISP_PR_ERROR("ois mbox unregister fail ret:%d", ret);

	return ret;
}

int xrisp_sensor_init(void)
{
	int32_t ret = 0;

	ret = xrisp_ois_mbox_register();
	if (ret) {
		XRISP_PR_ERROR("ois mbox register fail ret:%d", ret);
		return ret;
	}

	ret = platform_driver_register(&xrisp_sensor_driver);
	if (ret < 0) {
		XRISP_PR_ERROR("register platform failed, ret:%d", ret);
		xrisp_ois_mbox_unregister();
	}

	return ret;
}

void xrisp_sensor_exit(void)
{
	xrisp_aoc_power_status_cleanup();
	platform_driver_unregister(&xrisp_sensor_driver);
	xrisp_ois_mbox_unregister();
}

MODULE_DESCRIPTION("xrisp sensor driver");
MODULE_LICENSE("GPL");
MODULE_SOFTDEP("pre: xrisp_ldo");
