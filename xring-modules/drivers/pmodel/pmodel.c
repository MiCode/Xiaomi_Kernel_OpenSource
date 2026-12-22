// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/pm.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/delay.h>
#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/version.h>
#include <pmodel_priv.h>
#include <pmodel_sysfs.h>

struct pmodel_data g_xr_pmodel;

struct pmodel_dpm_dev *pmodel_get_dpm_dev(struct pmodel_data *data, const char *name)
{
	int i;

	for (i = 0; i < data->dpm_num; i++) {
		if (strcmp(data->dpm_devices[i].name, name) == 0)
			return &data->dpm_devices[i];
	}
	return NULL;
}

static int _of_parse_rpc_dev(struct pmodel_data *data, struct device_node *np, struct pmodel_rpc_dev *rpc)
{
	uint32_t vmng_id;

	if (of_property_read_u32(np, "dst_vmng", &vmng_id) != 0)
		return -EINVAL;

	if (of_property_read_u32(np, "dst_id", &rpc->dst_id) != 0)
		return -EINVAL;

	rpc->vmng = data->vmngs[vmng_id];
	return 0;
}

static int _of_parse_dpm_dev(struct pmodel_data *data, struct device_node *np, struct pmodel_dpm_dev *dpm)
{
	int i, j;
	int ch_num;
	const char *ch_name;

	dpm->name = np->name;
	dpm->pmodel = data;

	if (_of_parse_rpc_dev(data, np, &dpm->rpc_dev) != 0) {
		dev_err(data->plat_dev, "dpm %s parse rpc dev err\n", dpm->name);
		return -EINVAL;
	}

	ch_num = of_property_count_strings(np, "dpm-ch");
	if (ch_num <= 0)
		goto pcd_parse;

	dpm->chan_num = ch_num;
	dpm->chan_ids = devm_kzalloc(data->plat_dev, ch_num * sizeof(*dpm->chan_ids), GFP_KERNEL);
	if (!dpm->chan_ids)
		return -ENOMEM;
	for (i = 0; i < ch_num; i++) {
		dpm->chan_ids[i] = INVALID_DPM_CH;
		if (of_property_read_string_index(np, "dpm-ch", i, &ch_name) != 0) {
			dev_err(data->plat_dev, "failed get dpm ch %d\n", i);
			continue;
		}

		for (j = 0; j < data->pmhub.chan_num; j++) {
			if (strcmp(ch_name, data->pmhub.chans[j].name) == 0) {
				data->pmhub.chans[j].parent = dpm;
				data->pmhub.chans[j].dpm_ch = i;
				dpm->chan_ids[i] = j;
				break;
			}
		}
	}

pcd_parse:
	ch_num = of_property_count_u32_elems(np, "pcd-inst");
	if (ch_num > 0) {
		dpm->pcd_num = ch_num;
		dpm->pcd_devs = devm_kzalloc(data->plat_dev, dpm->pcd_num * sizeof(*dpm->pcd_devs), GFP_KERNEL);
		if (!dpm->pcd_devs)
			return -ENOMEM;
		for (i = 0; i < dpm->pcd_num; i++) {
			if (of_property_read_u32_index(np, "pcd-inst", i, &dpm->pcd_devs[i].pcd_id) != 0) {
				dev_err(data->plat_dev, "failed get pcd inst %d\n", i);
				continue;
			}
			snprintf(dpm->pcd_devs[i].name, PMODEL_DESC_MAX_LEN, "%s-pcd%d", dpm->name, i);
			dpm->pcd_devs[i].parent = dpm;
		}
	}
	return 0;
}

static int of_parse_pmodel(struct platform_device *pdev, struct pmodel_data *data)
{
	int i;
	uint32_t ch_num;
	const char *votemng_name;
	struct device_node *child;
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;

	data->plat_dev = dev;
	data->hub_regs = devm_platform_ioremap_resource_byname(pdev, "pmhub");
	if (data->hub_regs == NULL)
		return -EINVAL;

	data->ddr_regs = devm_platform_ioremap_resource_byname(pdev, "ddr-dpm");
	if (data->ddr_regs == NULL)
		return -EINVAL;

	/* parse rpc vmngs */
	ch_num = of_property_count_strings(np, "vote-mng-names");
	if (ch_num > 0) {
		data->vmng_num = ch_num;
		data->vmngs = devm_kzalloc(dev, ch_num * sizeof(*data->vmngs), GFP_KERNEL);
		if (!data->vmngs)
			return -ENOMEM;
		for (i = 0; i < ch_num; i++) {
			if (of_property_read_string_index(np, "vote-mng-names", i, &votemng_name) != 0) {
				dev_err(dev, "Failed get vote-mngs index %d\n", i);
				continue;
			}

			data->vmngs[i] = vote_mng_get(dev, votemng_name);
			if (IS_ERR_OR_NULL(data->vmngs[i])) {
				dev_err(dev, "Failed get vote-mng %s\n", votemng_name);
				continue;
			}
		}
	}

	/* parse pmhub */
	ch_num = of_property_count_strings(np, "dpm-channels");
	if (ch_num > 0) {
		data->pmhub.chan_num = ch_num;
		data->pmhub.chans = devm_kzalloc(dev, ch_num * sizeof(struct pmodel_chan_data), GFP_KERNEL);
		for (i = 0; i < ch_num; i++) {
			if (of_property_read_string_index(np, "dpm-channels", i, &data->pmhub.chans[i].name) != 0) {
				dev_err(dev, "Failed get vote-mngs index %d\n", i);
				continue;
			}
			data->pmhub.chans[i].pmhub_ch = i;
		}
	}
	if (_of_parse_rpc_dev(data, np, &data->pmhub.rpc_dev) != 0) {
		dev_err(dev, "pmhub parse rpc dev err\n");
		goto vote_mng_put;
	}

	/* parse dpm wrapper */
	data->dpm_num = of_get_child_count(np);
	if (data->dpm_num > 0)
		data->dpm_devices = devm_kzalloc(dev, data->dpm_num * sizeof(*data->dpm_devices), GFP_KERNEL);

	i = 0;
	for_each_child_of_node(np, child) {
		if (_of_parse_dpm_dev(data, child, &data->dpm_devices[i]))
			dev_err(dev, "dpm %i parse err\n", i);
		i++;
	}
	return 0;

vote_mng_put:
	for (i = 0; i < data->vmng_num; i++)
		vote_mng_put(dev, data->vmngs[i]);
	return -EINVAL;
}

static int xr_pmodel_probe(struct platform_device *pdev)
{
	int ret = 0;
	struct class *class = NULL;

	platform_set_drvdata(pdev, &g_xr_pmodel);

	/* create thermal class */
	class = class_create("xr_pmodel");
	if (IS_ERR(class)) {
		pr_err("sysfs class create error\n");
		return (int)PTR_ERR(class);
	}
	g_xr_pmodel.class = class;

	//g_xr_pmodel.plat = of_device_get_match_data(dev);

	if (of_parse_pmodel(pdev, &g_xr_pmodel)) {
		ret = -EINVAL;
		goto class_destroy;
	}

	/* create pmodel_ctrl device */
	pmodel_ctrl_device_register(&g_xr_pmodel);

	pmodel_setup_sysfs(&g_xr_pmodel);

	g_xr_pmodel.inited = true;
	return 0;

class_destroy:
	g_xr_pmodel.class = NULL;
	class_destroy(class);
	return ret;
}

static void xr_pmodel_remove(struct platform_device *pdev)
{
	int i;
	struct pmodel_data *data;
	struct class *class = NULL;

	data = platform_get_drvdata(pdev);

	data->inited = false;

	pmodel_destory_sysfs(data);

	pmodel_ctrl_device_unregister(data);

	for (i = 0; i < data->vmng_num; i++)
		vote_mng_put(&pdev->dev, data->vmngs[i]);

	class = data->class;
	data->class = NULL;
	class_destroy(class);
}

static const struct of_device_id of_xr_pmodel_match[] = {
	{
		.compatible = "xring,pmodel",
		.data = &plat_ops_v1_0,
	},
	{ /* end */ }
};

MODULE_DEVICE_TABLE(of, of_xr_pmodel_match);

static struct platform_driver xr_pmodel_driver = {
	.driver = {
		.name = "xr_pmodel",
		.of_match_table = of_xr_pmodel_match,
		.owner = THIS_MODULE,
		.pm = NULL,
	},
	.probe = xr_pmodel_probe,
	.remove = xr_pmodel_remove,
};

static int __init xr_pmodel_init(void)
{
	platform_driver_register(&xr_pmodel_driver);
	return 0;
}

static void __exit xr_pmodel_exit(void)
{
	platform_driver_unregister(&xr_pmodel_driver);
}

module_init(xr_pmodel_init);
module_exit(xr_pmodel_exit);

MODULE_AUTHOR("Chongchong Ding <dingchongchong@xiaomi.com>");
MODULE_DESCRIPTION("XRing pmodel driver");
MODULE_LICENSE("GPL v2");
