// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#include <linux/cpu.h>
#include <linux/cpufreq.h>
#include <linux/cpu_cooling.h>
#include <linux/device.h>
#include <linux/energy_model.h>
#include <linux/err.h>
#include <linux/export.h>
#include <linux/pm_opp.h>
#include <linux/pm_qos.h>
#include <linux/slab.h>
#include <linux/thermal.h>
#include <linux/units.h>

struct pmodel_opp {
	unsigned int freq;
	unsigned int power;
};

struct pmodel_cooling_device {
	struct thermal_cooling_device_ops cooling_ops;
	struct freq_qos_request qos_req;
	struct pmodel_opp *opp;
	int nr_opp;
};

int pmodel_get_max_state(struct thermal_cooling_device *cdev, unsigned long *state)
{
	return 0;
}

int pmodel_get_cur_state(struct thermal_cooling_device *cdev, unsigned long *state)
{
	return 0;
}

int pmodel_set_cur_state(struct thermal_cooling_device *cdev, unsigned long state)
{
	return 0;
}

int pmodel_get_requested_power(struct thermal_cooling_device *cdev, u32 *mW)
{
	return 0;
}

int pmodel_state2power(struct thermal_cooling_device *cdev, unsigned long state, u32 *mW)
{
	return 0;
}

int pmodel_power2state(struct thermal_cooling_device *cdev, u32 mW, unsigned long *state)
{
	return 0;
}

int of_parse_pmodel_dt(struct platform_device *pdev, struct pmodel_data *data)
{
	int num;
	unsigned int power;
	unsigned long long freq;

	struct device_node *child;
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;

	struct device_node *opp_np;

	opp_np = of_parse_phandle(np, "operating-points-v2", 0);
	if (!opp_np)
		return -ENODEV;
	data->nr_opp = of_get_child_count(opp_np);
	if (!data->nr_opp) {
		of_node_put(opp_np);
		return -ENODEV;
	}
	data->opp = devm_kzalloc(dev, data->nr_opp * sizeof(struct pmodel_opp), GFP_KERNEL);
	if (!data->opp) {
		of_node_put(opp_np);
		return -ENOMEM;
	}
	num = 0;
	for_each_child_of_node(np, child) {
		of_property_read_u64(child, "opp-hz", &freq);
		of_property_read_u32(child, "opp-microvolt", &power);
		dev_info(dev, "[num%d] opp-hz = %u, opp-microvolt= %llu\n", num, freq, power);
		num++;
	}
out:
	of_node_put(opp_np);
	return 0;
}

static int pmodel_cooling_probe(struct platform_device *pdev)
{
	struct pmodel_cooling_device *data;

	data = devm_kzalloc(&pdev->dev, sizeof(*data), GFP_KERNEL);
	if (!data)
		return -ENOMEM;

	data->cooling_ops.get_max_state = pmodel_get_max_state;
	data->cooling_ops.get_cur_state = pmodel_get_cur_state;
	data->cooling_ops.set_cur_state = pmodel_set_cur_state;
	data->cooling_ops.get_requested_power = pmodel_get_requested_power;
	data->cooling_ops.state2power = pmodel_state2power;
	data->cooling_ops.power2state = pmodel_power2state;

	of_parse_pmodel_dt(pdev, data);
	platform_set_drvdata(pdev, data);
	return 0;
}

static int pmodel_cooling_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id of_pmodel_cooling_match[] = {
	{
		.compatible = "xring,pmodel-cooling",
		.data = NULL,
	},
	{ /* end */ }
};

MODULE_DEVICE_TABLE(of, of_pmodel_cooling_match);

static struct platform_driver pmode_cooling_driver = {
	.driver = {
		.name = "pmodel-cooling",
		.of_match_table = of_pmodel_cooling_match,
	},
	.probe	= pmodel_cooling_probe,
	.remove	= pmodel_cooling_remove,
};

int xr_pmodel_cooling_init(void)
{
	int ret;

	ret = platform_driver_register(&pmode_cooling_driver);
	if (ret)
		pr_err("%s fail\n", __func__);

	return ret;
}

void xr_pmodel_cooling_exit(void)
{
	platform_driver_unregister(&xr_soc_tm_driver);
}
