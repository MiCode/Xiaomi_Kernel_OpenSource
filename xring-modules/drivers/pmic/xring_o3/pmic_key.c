// SPDX-License-Identifier: GPL-2.0-only
/*
 * XRing PMIC key driver.
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/kernel.h>
#include <linux/pm_wakeirq.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/regmap.h>
#include <linux/completion.h>
#include <linux/version.h>
#include "soc/xring/trace_hook_set.h"
#include "soc/xring/xr_pmic_key_event.h"
#include "soc/xring/xr-pmic-spmi.h"
#include "dt-bindings/xring/common/mntn/mdr_pub.h"
#include "dt-bindings/xring/platform-specific/pmic/pmic_ctrl.h"
#include "dt-bindings/xring/platform-specific/pmic/pmic_key_def.h"
#include "../xr_pmic_inner.h"

#define PMIC_KEY_RELEASE 0
#define PMIC_KEY_PRESS 1
#define KEY_PRESS_IRQ_INDEX 0

#define PMIC_CLEAR_INT1LVL_1_INT 0xcf
#define PMIC_CLEAR_INT1LVL_2_INT 0x1f

static struct completion pwrkey_press_complete;
static struct completion voldown_press_complete;
static struct completion volup_press_complete;
#define WAIT_KEY_PRESS_TIMEOUT_MS  100

struct pmic_key_irq_map {
	char *event_name;
	int irq_suspend_cfg;
	irqreturn_t (*irq_handler)(int irq, void *data);
};

struct pmic_key_info;
struct pmic_key_data {
	const char	*name;
	const char	*phys;
	struct pmic_key_irq_map *key_irq_cfg;
	int (*dt_parse)(struct platform_device *dev, struct pmic_key_info *info);
};

struct pmic_key_longpress_param {
	bool en;
	u32  work_mode_sel;
	u32  effective_time_sel;
	int  longpress_secs;
};

struct pmic_key_info {
	struct device *dev;
	struct regmap *regmap;
	struct input_dev *input;
	u32 code;
	const struct pmic_key_data *data;
	int irq;
	int irq_count;
	int wake_irq;
	struct pmic_key_longpress_param longpress_param;
};

static int of_parse_longpress_param(struct platform_device *pdev,
		struct pmic_key_longpress_param *param)
{
	struct device_node *np = pdev->dev.of_node;
	u32 longpress_en;
	u32 mode_sel;
	u32 effective_time_sel;
	int ret;

	ret = of_property_read_u32(np, "long_press_enable", &longpress_en);
	if (ret < 0) {
		dev_err(&pdev->dev, "parse long_press_enable fail, ret=%d\n", ret);
		return ret;
	}
	if (longpress_en != 0 && longpress_en != 1) {
		dev_err(&pdev->dev, "Invalid long_press_enable %d\n", longpress_en);
		return -EINVAL;
	}

	ret = of_property_read_u32(np, "long_press_work_mode", &mode_sel);
	if (ret < 0) {
		dev_err(&pdev->dev, "parse long_press_work_mode fail, ret=%d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(np, "long_press_effective_time", &effective_time_sel);
	if (ret < 0) {
		dev_err(&pdev->dev, "parse long_press_effective_time fail, ret=%d\n", ret);
		return ret;
	}

	dev_dbg(&pdev->dev, "longpress_en=%d, mode_sel=%d, effective_time_sel=%d\n",
			longpress_en, mode_sel, effective_time_sel);
	param->en = !!longpress_en;
	param->work_mode_sel = mode_sel;
	param->effective_time_sel = effective_time_sel;

	return 0;
}

static int combokey_dt_parse(struct platform_device *pdev, struct pmic_key_info *info)
{
	struct pmic_key_longpress_param *longpress_param = &info->longpress_param;
	const char *str_workmode = "Unknown";
	u8 reg_val;
	int ret;

	ret = of_parse_longpress_param(pdev, longpress_param);
	if (ret) {
		dev_err(&pdev->dev, "parse combokey longpress param fail, ret=%d\n", ret);
		return ret;
	}

	switch (longpress_param->work_mode_sel) {
	case PMIC_COMBOKEY_LONGPRESS_COLD_RESET:
		str_workmode = "cold_reset";
		break;
	case PMIC_COMBOKEY_LONGPRESS_WARM_RESET:
		str_workmode = "warm_reset";
		break;
	default:
		dev_err(&pdev->dev, "invalid combokey longpress work mode %d\n",
				longpress_param->work_mode_sel);
		return -EINVAL;
	}

	switch (longpress_param->effective_time_sel) {
	case PMIC_COMBOKEY_LONGPRESS_5S:
		longpress_param->longpress_secs = 5;
		break;
	case PMIC_COMBOKEY_LONGPRESS_8S:
		longpress_param->longpress_secs = 8;
		break;
	case PMIC_COMBOKEY_LONGPRESS_10S:
		longpress_param->longpress_secs = 10;
		break;
	case PMIC_COMBOKEY_LONGPRESS_12S:
		longpress_param->longpress_secs = 12;
		break;
	default:
		dev_err(&pdev->dev, "invalid combokey longpress effective time %d\n",
				longpress_param->effective_time_sel);
		return -EINVAL;
	}

	dev_dbg(&pdev->dev, "combokey param: en:%d, work_mode:%s, longpress %d s\n",
			longpress_param->en, str_workmode, longpress_param->longpress_secs);

	reg_val = ((longpress_param->en << PMIC_CTRL_PCTRL_CONFIG7_SW_PWKEY_VOL_M_RST_EN_SHIFT) &
				PMIC_CTRL_PCTRL_CONFIG7_SW_PWKEY_VOL_M_RST_EN_MASK) |
			((longpress_param->work_mode_sel << PMIC_CTRL_PCTRL_CONFIG7_SW_PWKEY_VOL_M_RST_MOD_SHIFT) &
				PMIC_CTRL_PCTRL_CONFIG7_SW_PWKEY_VOL_M_RST_MOD_MASK);
	ret = xr_pmic_reg_write(PMIC_CTRL_PCTRL_CONFIG7, reg_val);
	if (ret) {
		dev_err(&pdev->dev, "set combokey en and work_mode fail, ret=%d\n", ret);
		return ret;
	}

	reg_val = (longpress_param->effective_time_sel << PMIC_CTRL_PCTRL_CONFIG8_SW_PWKEY_VOL_M_RST_TH_SHIFT) &
		PMIC_CTRL_PCTRL_CONFIG8_SW_PWKEY_VOL_M_RST_TH_MASK;
	ret = xr_pmic_reg_write(PMIC_CTRL_PCTRL_CONFIG8, reg_val);
	if (ret) {
		dev_err(&pdev->dev, "set combokey effective_time fail, ret=%d\n", ret);
		return ret;
	}

	return 0;
}

static irqreturn_t combokey_longpress_handle(int irq, void *data)
{
#if IS_ENABLED(CONFIG_XRING_PMIC_COMBOKEY_LONGPRESS)
	pr_info("longpress pmic combokey warm restart!\n");

#if IS_ENABLED(CONFIG_XRING_MDR)
	mdr_syserr_process_for_ap(MODID_XR_AP_COMBINATIONKEY, 0, 0);
#endif
#endif

	return IRQ_HANDLED;
}

static int powerkey_dt_parse(struct platform_device *pdev, struct pmic_key_info *info)
{
	struct pmic_key_longpress_param *longpress_param = &info->longpress_param;
	const char *str_workmode = "Unknown";
	unsigned int reg_val = 0;
	int ret;

	ret = of_parse_longpress_param(pdev, longpress_param);
	if (ret) {
		dev_err(&pdev->dev, "parse pwrkey longpress param fail, ret=%d\n", ret);
		return ret;
	}

	switch (longpress_param->work_mode_sel) {
	case PMIC_PWRKEY_LONGPRESS_COLD_RESET:
		str_workmode = "cold_reset";
		break;
	case PMIC_PWRKEY_LONGPRESS_WARM_RESET:
		str_workmode = "warm_reset";
		break;
	case PMIC_PWRKEY_LONGPRESS_SHUTDOWN:
		str_workmode = "shutdown";
		break;
	default:
		dev_err(&pdev->dev, "invalid pwrkey longpress work mode %d\n",
				longpress_param->work_mode_sel);
		return -EINVAL;
	}

	switch (longpress_param->effective_time_sel) {
	case PMIC_PWRKEY_LONGPRESS_8S:
		longpress_param->longpress_secs = 8;
		break;
	case PMIC_PWRKEY_LONGPRESS_10S:
		longpress_param->longpress_secs = 10;
		break;
	case PMIC_PWRKEY_LONGPRESS_12S:
		longpress_param->longpress_secs = 12;
		break;
	case PMIC_PWRKEY_LONGPRESS_16S:
		longpress_param->longpress_secs = 16;
		break;
	default:
		dev_err(&pdev->dev, "invalid pwrkey longpress effective time %d\n",
				longpress_param->effective_time_sel);
		return -EINVAL;
	}

	dev_dbg(&pdev->dev, "pwrkey param: en:%d, work_mode:%s, longpress %d s\n",
			longpress_param->en, str_workmode, longpress_param->longpress_secs);

	ret = xr_pmic_reg_read(PMIC_CTRL_PCTRL_CONFIG6, &reg_val);
	if (ret) {
		dev_err(&pdev->dev, "read pctrl_config6 fail, ret=%d\n", ret);
		return ret;
	}
	reg_val &= ~PMIC_CTRL_PCTRL_CONFIG6_SW_PWKEY_LGPRES_MOD_MASK;
	reg_val &= ~PMIC_CTRL_PCTRL_CONFIG6_SW_PWKEY_LGPRES_EN_MASK;
	reg_val |= ((longpress_param->en << PMIC_CTRL_PCTRL_CONFIG6_SW_PWKEY_LGPRES_EN_SHIFT) &
				PMIC_CTRL_PCTRL_CONFIG6_SW_PWKEY_LGPRES_EN_MASK) |
				((longpress_param->work_mode_sel << PMIC_CTRL_PCTRL_CONFIG6_SW_PWKEY_LGPRES_MOD_SHIFT) &
				PMIC_CTRL_PCTRL_CONFIG6_SW_PWKEY_LGPRES_MOD_MASK);
	ret = xr_pmic_reg_write(PMIC_CTRL_PCTRL_CONFIG6, reg_val);
	if (ret) {
		dev_err(&pdev->dev, "write pctrl_config6 fail, ret=%d\n", ret);
		return ret;
	}

	reg_val = (longpress_param->effective_time_sel << PMIC_CTRL_PCTRL_CONFIG10_SW_PWKEY_POFF_TH_SHIFT) &
		PMIC_CTRL_PCTRL_CONFIG10_SW_PWKEY_POFF_TH_MASK;
	ret = xr_pmic_reg_write(PMIC_CTRL_PCTRL_CONFIG10, reg_val);
	if (ret) {
		dev_err(&pdev->dev, "set pwrkey effective_time fail, ret=%d\n", ret);
		return ret;
	}

	return 0;
}

static irqreturn_t powerkey_press_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	set_sr_keypoint(SR_KEYPOINT_POWERKEY_PRESS);
	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s] power key press interrupt!\n", __func__);
	xr_call_pmic_key_notifiers(XR_POWERKEY_PRESS, &notifier_data);

	input_report_key(info->input, info->code, PMIC_KEY_PRESS);
	input_sync(info->input);

	reinit_completion(&pwrkey_press_complete);
	complete(&pwrkey_press_complete);

	return IRQ_HANDLED;
}

static irqreturn_t powerkey_release_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};
	int ret;

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	ret = wait_for_completion_timeout(&pwrkey_press_complete,
			msecs_to_jiffies(WAIT_KEY_PRESS_TIMEOUT_MS));
	if (ret <= 0)
		pr_warn("wait pwrkey press timeout\n");

	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s] power key release interrupt!\n", __func__);
	xr_call_pmic_key_notifiers(XR_POWERKEY_RELEASE, &notifier_data);

	input_report_key(info->input, info->code, PMIC_KEY_RELEASE);
	input_sync(info->input);

	return IRQ_HANDLED;
}

static irqreturn_t powerkey_press_hold_1s_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s]response long press 1s interrupt!\n", __func__);
	xr_call_pmic_key_notifiers(XR_POWERKEY_PRESS_HOLD_1S, &notifier_data);

	return IRQ_HANDLED;
}

static irqreturn_t powerkey_press_hold_6s_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s]response long press 6s interrupt!\n", __func__);
	notifier_data.pwrkey_longpress_reset_secs = info->longpress_param.longpress_secs;
	xr_call_pmic_key_notifiers(XR_POWERKEY_PRESS_HOLD_6S, &notifier_data);

	return IRQ_HANDLED;
}

static irqreturn_t volumedown_press_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s]volumedown key press interrupt!\n", __func__);
	xr_call_pmic_key_notifiers(XR_VOLUMEDOWN_PRESS, &notifier_data);

	input_report_key(info->input, info->code, PMIC_KEY_PRESS);
	input_sync(info->input);

	reinit_completion(&voldown_press_complete);
	complete(&voldown_press_complete);

	return IRQ_HANDLED;
}

static irqreturn_t volumedown_release_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};
	int ret;

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	ret = wait_for_completion_timeout(&voldown_press_complete,
			msecs_to_jiffies(WAIT_KEY_PRESS_TIMEOUT_MS));
	if (ret <= 0)
		pr_warn("wait voldown press timeout\n");

	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s]volumedown key release interrupt!\n", __func__);
	xr_call_pmic_key_notifiers(XR_VOLUMEDOWN_RELEASE, &notifier_data);

	input_report_key(info->input, KEY_VOLUMEDOWN, PMIC_KEY_RELEASE);
	input_sync(info->input);

	return IRQ_HANDLED;
}

static irqreturn_t volumedown_press_hold_1s_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s]response volumedown long press 1s interrupt!\n", __func__);
	xr_call_pmic_key_notifiers(XR_VOLUMEDOWN_PRESS_HOLD_1S, &notifier_data);

	return IRQ_HANDLED;
}

static irqreturn_t volumeup_press_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s]volumeup key press interrupt!\n", __func__);
	xr_call_pmic_key_notifiers(XR_VOLUMEUP_PRESS, &notifier_data);

	input_report_key(info->input, info->code, PMIC_KEY_PRESS);
	input_sync(info->input);

	reinit_completion(&volup_press_complete);
	complete(&volup_press_complete);

	return IRQ_HANDLED;
}

static irqreturn_t volumeup_release_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};
	int ret;

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	ret = wait_for_completion_timeout(&volup_press_complete,
			msecs_to_jiffies(WAIT_KEY_PRESS_TIMEOUT_MS));
	if (ret <= 0)
		pr_warn("wait volup press timeout\n");

	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s]volumeup key release interrupt!\n", __func__);
	xr_call_pmic_key_notifiers(XR_VOLUMEUP_RELEASE, &notifier_data);

	input_report_key(info->input, info->code, PMIC_KEY_RELEASE);
	input_sync(info->input);

	return IRQ_HANDLED;
}

static irqreturn_t volumeup_press_hold_1s_handle(int irq, void *data)
{
	struct pmic_key_info *info = NULL;
	struct xr_pmic_key_notifier_data notifier_data = {0};

	if (!data) {
		pr_err("%s data null\n", __func__);
		return IRQ_NONE;
	}
	info = (struct pmic_key_info *)data;

	pm_wakeup_event(info->dev, jiffies_to_msecs(HZ));

	pr_debug("[%s]response volumeup long press 1s interrupt!\n", __func__);
	xr_call_pmic_key_notifiers(XR_VOLUMEUP_PRESS_HOLD_1S, &notifier_data);

	return IRQ_HANDLED;
}


static int pmic_key_probe(struct platform_device *pdev)
{
	struct pmic_key_info *info = NULL;
	struct device *dev = &pdev->dev;
	int i;
	int ret = 0;

	info = devm_kzalloc(dev, sizeof(*info), GFP_KERNEL);
	if (info == NULL)
		return -ENOMEM;

	info->dev = dev;
	info->data = of_device_get_match_data(dev);

	info->regmap = dev_get_regmap(dev->parent, NULL);
	if (!info->regmap) {
		dev_err(dev, "get regmap fail\n");
		return -ENODEV;
	}
	if (info->data->dt_parse) {
		ret = info->data->dt_parse(pdev, info);
		if (ret) {
			dev_err(dev, "dt_parse fail, ret=%d\n", ret);
			return -EINVAL;
		}
	}

	platform_set_drvdata(pdev, info);

	device_init_wakeup(dev, true);

	/* alloc input device */
	if (info->data->phys) {
		ret = of_property_read_u32(dev->of_node, "linux,code", &info->code);
		if (ret) {
			dev_err(dev, "get key code fail, ret=%d\n", ret);
			return ret;
		}

		info->input = devm_input_allocate_device(dev);
		if (!info->input) {
			dev_err(dev, "allocate input device fail\n");
			return -ENOMEM;
		}
		input_set_capability(info->input, EV_KEY, info->code);

		info->input->name = info->data->name;
		info->input->phys = info->data->phys;
	}

	/* clear key irq status */
	ret = regmap_write(info->regmap, PMIC_CTRL_PCTRL_INT1LVL_1_INT_RAW, PMIC_CLEAR_INT1LVL_1_INT);
	if (ret)
		dev_err(dev, "clear int1lvl_1 int status fail, ret=%d\n", ret);

	ret = regmap_write(info->regmap, PMIC_CTRL_PCTRL_INT1LVL_2_INT_RAW, PMIC_CLEAR_INT1LVL_2_INT);
	if (ret)
		dev_err(dev, "clear int1lvl_2 int status fail, ret=%d\n", ret);

	/* register irq */
	info->irq_count = platform_irq_count(pdev);
	if (info->irq_count < 0) {
		dev_err(&pdev->dev, "get irq_count fail, ret=%d\n", ret);
		return info->irq_count;
	}
	for (i = 0; i < info->irq_count; i++) {
		info->irq = platform_get_irq_byname(pdev, info->data->key_irq_cfg[i].event_name);
		if (info->irq < 0) {
			dev_err(dev, "get %s irq id fail, ret=%d\n",
				info->data->key_irq_cfg[i].event_name, info->irq);
			return info->irq;
		}

		if (info->input && (i == KEY_PRESS_IRQ_INDEX))
			info->wake_irq = info->irq;

		if (!strcmp(info->data->key_irq_cfg[i].event_name, "powerkey_release") ||
			!strcmp(info->data->key_irq_cfg[i].event_name, "volumedown_release") ||
			!strcmp(info->data->key_irq_cfg[i].event_name, "volumeup_release") ||
			!strcmp(info->data->key_irq_cfg[i].event_name, "combokey_longpress")) {
			ret = devm_request_threaded_irq(dev, info->irq, NULL,
					info->data->key_irq_cfg[i].irq_handler,
					info->data->key_irq_cfg[i].irq_suspend_cfg,
					info->data->key_irq_cfg[i].event_name, info);
			if (ret < 0) {
				dev_err(dev, "request %s irq fail, ret=%d\n",
					info->data->key_irq_cfg[i].event_name, ret);
				return ret;
			}
		} else {
			ret = devm_request_irq(dev, info->irq,
					info->data->key_irq_cfg[i].irq_handler,
					info->data->key_irq_cfg[i].irq_suspend_cfg,
					info->data->key_irq_cfg[i].event_name, info);
			if (ret) {
				dev_err(dev, "request %s irq fail, ret=%d\n",
					info->data->key_irq_cfg[i].event_name, ret);
				return ret;
			}
		}
	}

	if (info->input) {
		ret = input_register_device(info->input);
		if (ret) {
			dev_err(dev, "register input device fail, ret=%d\n", ret);
			return ret;
		}
	}

	return 0;
}

static void pmic_key_remove(struct platform_device *pdev)
{
	struct pmic_key_info *info = platform_get_drvdata(pdev);

	if (info && info->input)
		input_unregister_device(info->input);
}

static int pmic_key_suspend(struct device *dev)
{
	struct pmic_key_info *info = dev_get_drvdata(dev);

	dev_info(dev, "%s ++\n", __func__);

	if (device_may_wakeup(dev) && info->wake_irq != 0)
		enable_irq_wake(info->wake_irq);

	dev_info(dev, "%s --\n", __func__);

	return 0;
}

static int pmic_key_resume(struct device *dev)
{
	struct pmic_key_info *info = dev_get_drvdata(dev);

	dev_info(dev, "%s ++\n", __func__);

	if (device_may_wakeup(dev) && info->wake_irq != 0)
		disable_irq_wake(info->wake_irq);

	dev_info(dev, "%s --\n", __func__);

	return 0;
}

static struct pmic_key_irq_map g_event_powerkey_cfg[] = {
	{
		.event_name = "powerkey_press",
		.irq_suspend_cfg = 0,
		.irq_handler = powerkey_press_handle
	},
	{
		.event_name = "powerkey_release",
		.irq_suspend_cfg = IRQF_ONESHOT,
		.irq_handler = powerkey_release_handle
	},
	{
		.event_name = "powerkey_press_hold_1s",
		.irq_suspend_cfg = 0,
		.irq_handler = powerkey_press_hold_1s_handle
	},
	{
		.event_name = "powerkey_press_hold_6s",
		.irq_suspend_cfg = 0,
		.irq_handler = powerkey_press_hold_6s_handle
	},
};

static struct pmic_key_irq_map g_event_volumedown_cfg[] = {
	{
		.event_name = "volumedown_press",
		.irq_suspend_cfg = 0,
		.irq_handler = volumedown_press_handle
	},
	{
		.event_name = "volumedown_release",
		.irq_suspend_cfg = 0 | IRQF_ONESHOT,
		.irq_handler = volumedown_release_handle
	},
	{
		.event_name = "volumedown_press_hold_1s",
		.irq_suspend_cfg = 0,
		.irq_handler = volumedown_press_hold_1s_handle
	},
};

static struct pmic_key_irq_map g_event_volumeup_cfg[] = {
	{
		.event_name = "volumeup_press",
		.irq_suspend_cfg = 0,
		.irq_handler = volumeup_press_handle
	},
	{
		.event_name = "volumeup_release",
		.irq_suspend_cfg = 0 | IRQF_ONESHOT,
		.irq_handler = volumeup_release_handle
	},
	{
		.event_name = "volumeup_press_hold_1s",
		.irq_suspend_cfg = 0,
		.irq_handler = volumeup_press_hold_1s_handle
	},
};

static struct pmic_key_irq_map g_event_combokey_cfg[] = {
	{
		.event_name = "combokey_longpress",
		.irq_suspend_cfg = IRQF_ONESHOT,
		.irq_handler = combokey_longpress_handle
	},
};

static const struct pmic_key_data powerkey_data = {
	.name = "pmic_pwrkey",
	.phys = "pmic_pwrkey/input0",
	.key_irq_cfg = g_event_powerkey_cfg,
	.dt_parse = powerkey_dt_parse,
};

static const struct pmic_key_data volumedown_data = {
	.name = "volumedown",
	.phys = "pmic_volumedown/input0",
	.key_irq_cfg = g_event_volumedown_cfg,
};

static const struct pmic_key_data volumeup_data = {
	.name = "volumeup",
	.phys = "pmic_volumeup/input0",
	.key_irq_cfg = g_event_volumeup_cfg,
};

static const struct pmic_key_data combokey_data = {
	.name = "pmic_combokey",
	.phys = NULL,
	.key_irq_cfg = g_event_combokey_cfg,
	.dt_parse = combokey_dt_parse,
};

static SIMPLE_DEV_PM_OPS(pmic_key_pm_ops, pmic_key_suspend, pmic_key_resume);

static const struct of_device_id pmic_key_id_table[] = {
	{ .compatible = "xring,pmic-pwrkey",     .data = &powerkey_data },
	{ .compatible = "xring,pmic-volumedown", .data = &volumedown_data },
	{ .compatible = "xring,pmic-volumeup",   .data = &volumeup_data },
	{ .compatible = "xring,pmic-combo_key",  .data = &combokey_data },
	{ }
};
MODULE_DEVICE_TABLE(of, pmic_key_id_table);

static struct platform_driver pmic_key_driver = {
	.probe = pmic_key_probe,
	.remove = pmic_key_remove,
	.driver = {
		.name = "xr-pmic-key",
		.pm = &pmic_key_pm_ops,
		.of_match_table = of_match_ptr(pmic_key_id_table),
	},
};

int xr_pmic_key_init(void)
{
	init_completion(&pwrkey_press_complete);
	init_completion(&voldown_press_complete);
	init_completion(&volup_press_complete);
	return platform_driver_register(&pmic_key_driver);
}

void xr_pmic_key_exit(void)
{
	platform_driver_unregister(&pmic_key_driver);
}
