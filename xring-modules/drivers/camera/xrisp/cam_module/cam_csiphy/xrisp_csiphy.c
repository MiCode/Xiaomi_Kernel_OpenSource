// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "sensor_csiphy", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "sensor_csiphy", __func__, __LINE__

#include <linux/device.h>
#include <linux/of.h>
#include <linux/string.h>
#include <linux/of_device.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/clk.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include <linux/module.h>
#include <linux/of_platform.h>
#include <linux/debugfs.h>
#include <soc/xring/vote_mng.h>
#include "xrisp_csiphy.h"
#include "xrisp_csiphy_ctrl.h"
#include "xrisp_debug.h"
#include "xrisp_log.h"

static struct csiphy_dev *g_csiphy;

static void xrisp_wakeup_lock_acquire(struct wakeup_source *wakelock)
{
	if (wakelock == NULL)
		return;

	__pm_stay_awake(wakelock);
	XRISP_PR_DEBUG("csi wakeup lock acquire success");
}

static void xrisp_wakeup_lock_release(struct wakeup_source *wakelock)
{
	if (wakelock == NULL)
		return;

	if (wakelock->active) {
		__pm_relax(wakelock);
		XRISP_PR_DEBUG("csi wakeup lock release success");
	} else {
		XRISP_PR_INFO("csi wakeup lock is not taken");
	}
}

static struct csiphy_dev *xrisp_csiphy_get_context(void)
{
	return g_csiphy;
}

#ifdef XRISP_CSIPHY_DEBUG
static int xrisp_csiphy_power_get(void *data, u64 *val)
{
	struct csiphy_dev *csiphy;

	csiphy = xrisp_csiphy_get_context();
	if (!csiphy) {
		XRISP_PR_ERROR("csiphy is NULL.");
		return -EINVAL;
	}

	mutex_lock(&csiphy->mlock);
	*val = atomic_read(&csiphy->power_cnt);
	mutex_unlock(&csiphy->mlock);

	XRISP_PR_INFO("csi power_cnt:%llu.", *val);
	return 0;
}

static int xrisp_csiphy_power_set(void *data, u64 val)
{
	int ret;

	XRISP_PR_INFO("csiphy power %s", ((!!val) ? "on" : "off"));
	if (val) {
		ret = xrisp_csiphy_enable();
		if (ret)
			XRISP_PR_ERROR("csiphy power on failure.");
	} else {
		ret = xrisp_csiphy_disable();
		if (ret)
			XRISP_PR_ERROR("csiphy power off failure.");
	}

	return 0;
}

DEFINE_DEBUGFS_ATTRIBUTE(xrisp_csiphy_power_fops, xrisp_csiphy_power_get,
		xrisp_csiphy_power_set, "%llu\n");

static int xrisp_csiphy_debugfs_init(struct csiphy_dev *csiphy)
{
	struct dentry *root;

	root = xrisp_debugfs_get_root();

	csiphy->dentry = debugfs_create_dir("cam_csiphy", root);
	if (IS_ERR_OR_NULL(csiphy->dentry))
		return -EINVAL;

	debugfs_create_u32("power_bypass", 0600, csiphy->dentry, &csiphy->bypass);
	debugfs_create_file("power", 0600, csiphy->dentry, csiphy, &xrisp_csiphy_power_fops);

	return 0;
}

static void xrisp_csiphy_debugfs_exit(struct csiphy_dev *csiphy)
{
	debugfs_remove(csiphy->dentry);
}
#else
static int xrisp_csiphy_debugfs_init(struct csiphy_dev *csiphy)
{
	return 0;
}

static void xrisp_csiphy_debugfs_exit(struct csiphy_dev *csiphy)
{}
#endif


static int xrisp_csiphy_enable_impl(struct csiphy_dev *csiphy, struct cam_hw_info *hw_info)
{
	int ret = 0;
	struct cam_power_ctrl_tab *power_tab;
	struct cam_power_ctrl *power_info;
	struct cam_hw_power_setting *power_settings;
	struct cam_hw_power_setting *power_setting;
	int idx;

	if ((csiphy == NULL) || (hw_info == NULL) || (hw_info->power_tab == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -EINVAL;
	}
	power_tab = hw_info->power_tab;
	power_info = &power_tab->pu_settings[0];
	power_settings = power_info->power_settings;
	if (power_settings == NULL) {
		XRISP_PR_ERROR("power_settings is NULL.");
		return -EINVAL;
	}

	XRISP_PR_DEBUG("csi power up count:%d.", power_info->count);
	for (idx = 0; idx < power_info->count; idx++) {
		power_setting = &power_settings[idx];
		if (!power_setting) {
			XRISP_PR_ERROR("Invalid power setting.");
			ret = -EINVAL;
			break;
		}

		XRISP_PR_DEBUG("power up idx:%d seq_type:%d seq_val:0x%x.",
			idx, power_setting->seq_type, power_setting->seq_val);
		switch (power_setting->seq_type) {
		case CSI_SYS_CLK:
			ret = vote_mng_vote_min(csiphy->clk_vote,
				CSI_SYS_CLK_VOTE_SUB_CHANNEL, CSI_SYS_CLK_TARGET_FREQ_MHZ);
			if (ret) {
				XRISP_PR_ERROR("csiphy enable clock failed, ret:%d", ret);
				break;
			}
			break;
		case CSI_VDD_FIXVP:
			ret = xrisp_sensor_util_regulator_set_by_name(hw_info, "csi-fixvp", 1);
			if (ret) {
				XRISP_PR_ERROR("csiphy enable regulator failed, ret:%d", ret);
				break;
			}
			break;
		case CSI_VIP:
			ret = xrisp_sensor_util_regulator_set_by_name(hw_info, "csi-vip", 1);
			if (ret) {
				XRISP_PR_ERROR("csi enable regulator failed, ret:%d", ret);
				break;
			}
			break;
		default:
			XRISP_PR_ERROR("invalid power seq type:%d.",
				power_setting->seq_type);
			ret = -EINVAL;
			break;
		}
		if (ret) {
			XRISP_PR_ERROR("csi power up failed, ret:%d", ret);
			break;
		}
		xrisp_sensor_util_msleep(power_setting->seq_delay);
	}

	if (ret == 0) {
		XRISP_PR_DEBUG("csi power up success.\n");
	} else {
		XRISP_PR_ERROR("csi power up failed.\n");
		for (idx--; idx >= 0; idx--) {
			power_setting = &power_settings[idx];

			XRISP_PR_INFO("power_setting free resource idx:%d seq_type:%d seq_val:0x%x.",
				idx, power_setting->seq_type, power_setting->seq_val);
			switch (power_setting->seq_type) {
			case CSI_SYS_CLK:
				ret = vote_mng_vote_min(csiphy->clk_vote, CSI_SYS_CLK_VOTE_SUB_CHANNEL, 0);
				if (ret)
					XRISP_PR_ERROR("csiphy disable clock failed, ret:%d", ret);
				break;
			case CSI_VDD_FIXVP:
				ret = xrisp_sensor_util_regulator_set_by_name(hw_info, "csi-fixvp", 0);
				if (ret)
					XRISP_PR_ERROR("csiphy disable regulator failed, ret:%d", ret);
				break;
			case CSI_VIP:
				ret = xrisp_sensor_util_regulator_set_by_name(hw_info, "csi-vip", 0);
				if (ret)
					XRISP_PR_ERROR("csi disable regulator failed, ret:%d", ret);
				break;
			default:
				XRISP_PR_ERROR("free resource invalid power seq type:%d.",
					power_setting->seq_type);
				break;
			}

			xrisp_sensor_util_msleep(power_setting->seq_delay);
		}
	}
	return ret;
}

static int xrisp_csiphy_disable_impl(struct csiphy_dev *csiphy, struct cam_hw_info *hw_info)
{
	int ret = 0;
	struct cam_power_ctrl_tab *power_tab;
	struct cam_power_ctrl *power_info;
	struct cam_hw_power_setting *power_settings;
	struct cam_hw_power_setting *power_setting;
	int idx;

	if ((csiphy == NULL) || (hw_info == NULL) || (hw_info->power_tab == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -EINVAL;
	}
	power_tab = hw_info->power_tab;
	power_info = &power_tab->pd_settings[0];
	power_settings = power_info->power_settings;
	if (power_settings == NULL) {
		XRISP_PR_ERROR("power_settings is NULL.");
		return -EINVAL;
	}

	XRISP_PR_DEBUG("csi power down count:%d.", power_info->count);
	for (idx = 0; idx < power_info->count; idx++) {
		power_setting = &power_settings[idx];
		if (!power_setting) {
			XRISP_PR_ERROR("Invalid power setting.");
			return -EINVAL;
		}

		XRISP_PR_DEBUG("power down idx:%d seq_type:%d seq_val:0x%x.",
			idx, power_setting->seq_type, power_setting->seq_val);
		switch (power_setting->seq_type) {
		case CSI_SYS_CLK:
			ret = vote_mng_vote_min(csiphy->clk_vote, CSI_SYS_CLK_VOTE_SUB_CHANNEL, 0);
			if (ret)
				XRISP_PR_ERROR("csiphy disable clock failed, ret:%d", ret);
			break;
		case CSI_VDD_FIXVP:
			ret = xrisp_sensor_util_regulator_set_by_name(hw_info, "csi-fixvp", 0);
			if (ret)
				XRISP_PR_ERROR("csiphy disable regulator failed, ret:%d", ret);
			break;
		case CSI_VIP:
			ret = xrisp_sensor_util_regulator_set_by_name(hw_info, "csi-vip", 0);
			if (ret)
				XRISP_PR_ERROR("csi disable regulator failed, ret:%d", ret);
			break;
		default:
			XRISP_PR_ERROR("invalid power seq type:%d.",
				power_setting->seq_type);
			break;
		}
		xrisp_sensor_util_msleep(power_setting->seq_delay);
	}

	XRISP_PR_DEBUG("csi power down finish.\n");
	return ret;
}

int xrisp_csiphy_enable(void)
{
	int ret = 0;
	struct csiphy_dev *csiphy;
	struct cam_hw_info *hw_info;

	csiphy = xrisp_csiphy_get_context();
	if (csiphy == NULL) {
		XRISP_PR_ERROR("csiphy is NULL");
		return -ENOMEM;
	}

	if (csiphy->bypass) {
		XRISP_PR_ERROR("csi bypass enable");
		return 0;
	}

	hw_info = csiphy->hw_info;
	if (hw_info == NULL) {
		XRISP_PR_ERROR("hw_info is NULL");
		return -ENOMEM;
	}

	mutex_lock(&csiphy->mlock);
	if (atomic_read(&csiphy->power_cnt)) {
		atomic_inc(&csiphy->power_cnt);
		XRISP_PR_INFO("csiphy already powerup count:%d.", atomic_read(&csiphy->power_cnt));
		mutex_unlock(&csiphy->mlock);
		return 0;
	}

	xrisp_wakeup_lock_acquire(csiphy->xrispcsi_wakelock);
	ret = xrisp_csiphy_enable_impl(csiphy, hw_info);
	if (ret) {
		XRISP_PR_ERROR("csiphy enable failed, ret:%d", ret);
		goto csiphy_unlock;
	}

	atomic_inc(&csiphy->power_cnt);
	mutex_unlock(&csiphy->mlock);

	XRISP_PR_DEBUG("csi power up success.\n");
	return ret;

csiphy_unlock:
	xrisp_wakeup_lock_release(csiphy->xrispcsi_wakelock);
	mutex_unlock(&csiphy->mlock);

	return ret;
}

int xrisp_csiphy_disable(void)
{
	int ret = 0;
	struct csiphy_dev *csiphy;
	struct cam_hw_info *hw_info;

	csiphy = xrisp_csiphy_get_context();
	if (csiphy == NULL) {
		XRISP_PR_ERROR("csiphy is NULL");
		return -ENOMEM;
	}

	if (csiphy->bypass) {
		XRISP_PR_ERROR("csi bypass enable");
		return 0;
	}

	hw_info = csiphy->hw_info;
	if (hw_info == NULL) {
		XRISP_PR_ERROR("hw_info is NULL");
		return -ENOMEM;
	}

	mutex_lock(&csiphy->mlock);
	if (atomic_dec_return(&csiphy->power_cnt)) {
		if (atomic_read(&csiphy->power_cnt) < 0)
			atomic_set(&csiphy->power_cnt, 0);

		XRISP_PR_INFO("csiphy power count:%d.", atomic_read(&csiphy->power_cnt));
		mutex_unlock(&csiphy->mlock);
		return 0;
	}

	ret = xrisp_csiphy_disable_impl(csiphy, hw_info);
	if (ret)
		XRISP_PR_ERROR("csiphy disable failed, ret:%d", ret);

	xrisp_wakeup_lock_release(csiphy->xrispcsi_wakelock);

	mutex_unlock(&csiphy->mlock);
	XRISP_PR_INFO("csi power down.\n");
	return ret;
}

int xrisp_csiphy_disable_force(void)
{
	int ret = 0;
	struct csiphy_dev *csiphy;
	struct cam_hw_info *hw_info;

	csiphy = xrisp_csiphy_get_context();
	if (csiphy == NULL) {
		XRISP_PR_ERROR("csiphy is NULL");
		return -ENOMEM;
	}

	if (csiphy->bypass) {
		XRISP_PR_ERROR("csi bypass enable");
		return 0;
	}

	hw_info = csiphy->hw_info;
	if (hw_info == NULL) {
		XRISP_PR_ERROR("hw_info is NULL");
		return -ENOMEM;
	}

	mutex_lock(&csiphy->mlock);
	if (atomic_read(&csiphy->power_cnt) > 0) {
		ret = xrisp_csiphy_disable_impl(csiphy, hw_info);
		if (ret)
			XRISP_PR_ERROR("csiphy force disable failed, ret:%d", ret);

		xrisp_wakeup_lock_release(csiphy->xrispcsi_wakelock);
		XRISP_PR_INFO("csi force power down count:%d.", atomic_read(&csiphy->power_cnt));
		atomic_set(&csiphy->power_cnt, 0);
	}
	mutex_unlock(&csiphy->mlock);
	return 0;
}

static int xrisp_csiphy_fill_power_tab(struct device *dev, struct cam_hw_info *hw_info)
{
	int ret = 0;
	int i;
	struct device_node *of_node;
	struct device_node *power_node;
	struct cam_power_ctrl_tab *power_tab;
	struct cam_power_ctrl *power_info;
	struct cam_power_name power_type_tab[] = {
			{"csi-pu", 0, 1},
			{"csi-pd", 0, 0},
		};

	if ((dev == NULL) || (dev->of_node == NULL) || (hw_info == NULL)) {
		XRISP_PR_ERROR("Invalid params.");
		return -EINVAL;
	}

	of_node = dev->of_node;
	power_tab = devm_kzalloc(dev, sizeof(struct cam_power_ctrl_tab), GFP_KERNEL);
	if (power_tab == NULL) {
		XRISP_PR_ERROR("alloc power_tab failed.");
		return -ENOMEM;
	}
	hw_info->power_tab = power_tab;

	for (i = 0; i < ARRAY_SIZE(power_type_tab); i++) {
		power_node = of_parse_phandle(of_node, power_type_tab[i].name, 0);
		if (!power_node) {
			XRISP_PR_DEBUG("no find %s node", power_type_tab[i].name);
			continue;
		}
		if (power_type_tab[i].type)
			power_info = &power_tab->pu_settings[0];
		else
			power_info = &power_tab->pd_settings[0];

		ret = xrisp_sensor_util_get_dt_power_settings(dev,
			power_node, power_info);
		of_node_put(power_node);
		if (ret) {
			XRISP_PR_ERROR("parse %s failed.", power_type_tab[i].name);
			power_info->count = 0;
			continue;
		}
	}

	return ret;
}

static int xrisp_csiphy_dts_parse(struct csiphy_dev *csiphy)
{
	int ret;
	struct device         *dev;

	if (csiphy == NULL) {
		XRISP_PR_ERROR("csiphy is NULL");
		return -ENOMEM;
	}

	dev = csiphy->dev;
	if (dev == NULL) {
		XRISP_PR_ERROR("dev is NULL");
		return -ENOMEM;
	}

	csiphy->hw_info = devm_kzalloc(dev, sizeof(struct cam_hw_info), GFP_KERNEL);
	if (csiphy->hw_info == NULL) {
		XRISP_PR_ERROR("csiphy->hw_info is NULL");
		return -ENOMEM;
	}

	ret = xrisp_sensor_util_get_dt_regulator_info(dev, csiphy->hw_info);
	if (ret) {
		XRISP_PR_ERROR("csiphy get regulator info failed.");
		return ret;
	}

	ret = xrisp_sensor_util_get_dt_clk_info(dev, csiphy->hw_info);
	if (ret) {
		XRISP_PR_ERROR("csiphy get clock info failed.");
		return ret;
	}

	ret = xrisp_csiphy_fill_power_tab(dev, csiphy->hw_info);
	if (ret) {
		XRISP_PR_ERROR("csiphy get power table failed.");
		return ret;
	}

	return ret;

}

static int xrisp_csiphy_probe(struct platform_device *pdev)
{
	int ret;
	struct csiphy_dev *csiphy;

	csiphy = devm_kzalloc(&pdev->dev, sizeof(struct csiphy_dev), GFP_KERNEL);
	if (csiphy == NULL) {
		XRISP_PR_ERROR("csiphy is NULL");
		return -ENOMEM;
	}

	csiphy->dev = &pdev->dev;

	ret = xrisp_csiphy_dts_parse(csiphy);
	if (ret) {
		XRISP_PR_ERROR("csiphy dts parse failed!");
		return -EINVAL;
	}

	ret = xrisp_sensor_util_get_clk_resource(&pdev->dev, csiphy->hw_info);
	if (ret) {
		XRISP_PR_ERROR("csiphy get clk resource failed!");
		return -EINVAL;
	}

	ret = xrisp_sensor_util_get_regulator_resource(&pdev->dev, csiphy->hw_info);
	if (ret) {
		XRISP_PR_ERROR("csiphy get regulator resource failed!");
		return -EINVAL;
	}

	csiphy->clk_vote = vote_mng_get(&pdev->dev, "csi_clk_vote");
	if (IS_ERR_OR_NULL(csiphy->clk_vote)) {
		XRISP_PR_ERROR("get csi_csi_clk vote_mng failed.");
		return -EINVAL;
	}

	xrisp_csiphy_debugfs_init(csiphy);
	mutex_init(&csiphy->mlock);
	atomic_set(&csiphy->power_cnt, 0);

	csiphy->xrispcsi_wakelock = wakeup_source_register(NULL, "xrispcsi_wakelock");
	if (!csiphy->xrispcsi_wakelock) {
		pr_err("csi wakelock register fail");
		return -EINVAL;
	}

	platform_set_drvdata(pdev, csiphy);
	g_csiphy = csiphy;

	XRISP_PR_DEBUG("csiphy probe success!");
	return ret;
}

static void xrisp_csiphy_remove(struct platform_device *pdev)
{
	struct csiphy_dev *csiphy;

	csiphy = platform_get_drvdata(pdev);
	if (csiphy == NULL) {
		XRISP_PR_ERROR("csiphy is NULL");
		return;
	}

	wakeup_source_unregister(csiphy->xrispcsi_wakelock);
	vote_mng_put(csiphy->dev, csiphy->clk_vote);
	xrisp_csiphy_debugfs_exit(csiphy);
	g_csiphy = NULL;
	XRISP_PR_INFO("xrisp csiphy remove success!\n");
}

static const struct of_device_id xrisp_csiphy_dt_match[] = {
	{.compatible = "xring,csi-phy"},
	{ }
};

MODULE_DEVICE_TABLE(of, xrisp_csiphy_dt_match);

static struct platform_driver xrisp_csiphy_driver = {
	.probe = xrisp_csiphy_probe,
	.remove = xrisp_csiphy_remove,
	.driver = {
		.name = "xring,csi-phy",
		.owner = THIS_MODULE,
		.of_match_table = xrisp_csiphy_dt_match,
	},
};

int xrisp_csiphy_init(void)
{
	int32_t ret = 0;

	ret = platform_driver_register(&xrisp_csiphy_driver);
	if (ret < 0)
		XRISP_PR_ERROR("platform_driver_register failed, ret =%d", ret);
	return ret;
}

void xrisp_csiphy_exit(void)
{
	platform_driver_unregister(&xrisp_csiphy_driver);
}

MODULE_DESCRIPTION("xrisp csiphy driver");
MODULE_LICENSE("GPL");
