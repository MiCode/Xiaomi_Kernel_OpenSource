// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <linux/of.h>
#include <linux/slab.h>
#include <linux/list_sort.h>
#include "bcl_internal.h"


static int bcl_read_u32_array(struct device *dev, struct device_node *np,
			const char *propname, u32 **out, int *count)
{
	int len, ret;

	if (!of_find_property(np, propname, &len))
		return -ENODATA;

	*count = len / sizeof(u32);
	if (*count == 0)
		return -ENODATA;

	*out = devm_kmalloc_array(dev, *count, sizeof(u32), GFP_KERNEL);
	if (!*out)
		return -ENOMEM;

	ret = of_property_read_u32_array(np, propname, *out, *count);
	if (ret) {
		devm_kfree(dev, *out);
		*out = NULL;
		return ret;
	}

	return 0;
}

static int bcl_parse_soc_pcd_table(struct device_node *np, struct bcl_drv *bcl)
{
	struct device_node *soc_pcd_np;
	int ret;
	int count;

	soc_pcd_np = of_get_child_by_name(np, "soc-pcd-table");
	if (!soc_pcd_np) {
		dev_warn(bcl->dev, "soc-pcd-table not found\n");
		return 0;
	}

	ret = of_property_read_u32(soc_pcd_np, "power-cap-num", &bcl->soc_pcd_num_pairs);
	if (ret) {
		dev_err(bcl->dev, "failed to read power-cap-num\n");
		return ret;
	}

	ret = bcl_read_u32_array(bcl->dev, soc_pcd_np, "power-cap-thresholds",
				 &bcl->soc_pcd_capacities, &count);
	if (ret) {
		dev_err(bcl->dev, "failed to read power-cap-thresholds\n");
		return ret;
	}

	if (count != bcl->soc_pcd_num_pairs) {
		dev_err(bcl->dev, "power-cap-thresholds count mismatch\n");
		return -EINVAL;
	}

	ret = bcl_read_u32_array(bcl->dev, soc_pcd_np, "soc-pcd-thresholds",
				 &bcl->soc_pcd_thresholds, &count);
	if (ret) {
		dev_err(bcl->dev, "failed to read soc-pcd-thresholds\n");
		return ret;
	}

	if (count != bcl->soc_pcd_num_pairs) {
		dev_err(bcl->dev, "soc-pcd-thresholds count mismatch\n");
		return -EINVAL;
	}

	bcl->current_soc_pcd_th = bcl->soc_pcd_thresholds[0];

	dev_info(bcl->dev, "soc-pcd-table parsed: %d pairs\n", bcl->soc_pcd_num_pairs);

	return 0;
}

static int bcl_parse_capacity_table(struct device_node *np, struct bcl_drv *bcl)
{
	struct device_node *cap_np;
	struct bcl_temp_soc_table *tbl = &bcl->temp_soc_table;
	u32 *temp_buf = NULL, *soc_buf = NULL;
	int ret, total_cells;

	cap_np = of_get_child_by_name(np, "capacity-table");
	if (!cap_np) {
		dev_warn(bcl->dev, "capacity-table not found\n");
		return -ENODATA;
	}

	ret = bcl_read_u32_array(bcl->dev, cap_np, "temperatures", &temp_buf, &tbl->num_temps);
	if (ret) {
		dev_err(bcl->dev, "failed to read temperatures: %d\n", ret);
		goto out;
	}
	tbl->temp_c = (int *)temp_buf;

	ret = bcl_read_u32_array(bcl->dev, cap_np, "soc-levels", &soc_buf, &tbl->num_socs);
	if (ret) {
		dev_err(bcl->dev, "failed to read soc-levels: %d\n", ret);
		goto out_free_temp;
	}
	tbl->soc_pct = (unsigned int *)soc_buf;

	total_cells = tbl->num_temps * tbl->num_socs;
	ret = bcl_read_u32_array(bcl->dev, cap_np, "capacity", &tbl->capacity_flat, &total_cells);
	if (ret) {
		dev_err(bcl->dev, "failed to read capacity: %d\n", ret);
		goto out_free_soc;
	}

	of_node_put(cap_np);
	return 0;

out_free_soc:
out_free_temp:
out:
	of_node_put(cap_np);
	return ret;
}

static int bcl_parse_vbd_table(struct device_node *np, struct bcl_drv *bcl)
{
	struct device_node *vbd_np;
	struct bcl_vbd_soc_table *vbl = &bcl->vbd_soc_table;
	u32 *temp_buf = NULL, *vbd_enter_buf = NULL, *vbd_exit_buf = NULL;
	int ret;

	vbd_np = of_get_child_by_name(np, "soc-vbd-table");
	if (!vbd_np) {
		dev_warn(bcl->dev, "soc-vbd-table not found\n");
		return -ENODATA;
	}

	ret = bcl_read_u32_array(bcl->dev, vbd_np, "temperatures", &temp_buf, &vbl->num_temps);
	if (ret) {
		dev_err(bcl->dev, "failed to read temperatures: %d\n", ret);
		goto out;
	}
	vbl->temp_c = (int *)temp_buf;

	ret = bcl_read_u32_array(bcl->dev, vbd_np, "vbd-enter-thresholds", &vbd_enter_buf, &vbl->num_vbd);
	if (ret) {
		dev_err(bcl->dev, "failed to read vbd-thresholds: %d\n", ret);
		goto out_free_temp;
	}
	vbl->vbd_enter_t = (unsigned int *)vbd_enter_buf;

	ret = bcl_read_u32_array(bcl->dev, vbd_np, "vbd-exit-thresholds", &vbd_exit_buf, &vbl->num_vbd);
	if (ret) {
		dev_err(bcl->dev, "failed to read vbd-thresholds: %d\n", ret);
		goto out_free_temp;
	}
	vbl->vbd_exit_t = (unsigned int *)vbd_exit_buf;

	of_node_put(vbd_np);
	return 0;

out_free_temp:
out:
	of_node_put(vbd_np);
	return ret;
}

static int bcl_parse_cycle_ratio_map(struct device_node *np, struct bcl_drv *bcl)
{
	struct device_node *map_np;
	int len, count, i;

	map_np = of_get_child_by_name(np, "cycle-ratio-map");
	if (!map_np) {
		bcl->num_cycle_ratios = 0;
		bcl->cycle_ratio_maps = NULL;
		return 0;
	}

	if (!of_find_property(map_np, "cycle-ratio", &len)) {
		of_node_put(map_np);
		return -EINVAL;
	}

	count = len / sizeof(u32);
	if (count % 2) {
		dev_err(bcl->dev, "cycle-ratio length must be even\n");
		of_node_put(map_np);
		return -EINVAL;
	}

	bcl->num_cycle_ratios = count / 2;
	bcl->cycle_ratio_maps = devm_kcalloc(bcl->dev, bcl->num_cycle_ratios,
					sizeof(struct bcl_cycle_ratio_map), GFP_KERNEL);
	if (!bcl->cycle_ratio_maps) {
		of_node_put(map_np);
		return -ENOMEM;
	}

	for (i = 0; i < bcl->num_cycle_ratios; i++) {
		u32 cycle, ratio;

		of_property_read_u32_index(map_np, "cycle-ratio", i*2, &cycle);
		of_property_read_u32_index(map_np, "cycle-ratio", i*2+1, &ratio);
		bcl->cycle_ratio_maps[i].cycle_threshold = cycle;
		bcl->cycle_ratio_maps[i].ratio = ratio;
	}

	of_node_put(map_np);
	return 0;
}

static int bcl_parse_cpu_policy(struct device_node *np,
				struct bcl_policy *policy,
				unsigned int nr_cpu)
{
	int i, ret, count;
	u32 *buf, *ops, *freqs;
	int len;

	if (!of_find_property(np, "cpu-policy", &len)) {
		pr_err("BCL: missing cpu-policy property\n");
		return -EINVAL;
	}

	count = len / sizeof(u32);
	if (count % 2) {
		pr_err("BCL: cpu-policy length must be even\n");
		return -EINVAL;
	}

	buf = kcalloc(count, sizeof(u32), GFP_KERNEL);
	if (!buf)
		return -ENOMEM;

	ret = of_property_read_u32_array(np, "cpu-policy", buf, count);
	if (ret) {
		kfree(buf);
		return ret;
	}

	ops = kcalloc(nr_cpu, sizeof(u32), GFP_KERNEL);
	freqs = kcalloc(nr_cpu, sizeof(u32), GFP_KERNEL);
	if (!ops || !freqs) {
		kfree(buf);
		kfree(ops);
		kfree(freqs);
		return -ENOMEM;
	}

	for (i = 0; i < nr_cpu; i++) {
		u32 action, freq;

		if (i * 2 + 1 < count) {
			action = buf[i * 2];
			freq   = buf[i * 2 + 1];
		} else {
			/* Remaining cores are unlimited by default. */
			action = CPU_ACTION_UNLIMITED;
			freq = 0;
		}

		switch (action) {
		case CPU_ACTION_UNLIMITED:
			ops[i] = CPU_ACTION_UNLIMITED;
			freqs[i] = 0;
			break;
		case CPU_ACTION_FREQ_LIMIT:
			ops[i] = CPU_ACTION_FREQ_LIMIT;
			freqs[i] = freq;
			break;
		case CPU_ACTION_HOTPLUG:
			ops[i] = CPU_ACTION_HOTPLUG;
			freqs[i] = 0;
			break;
		default:
			pr_warn("BCL: invalid cpu action %u, use UNLIMITED\n", action);
			ops[i] = CPU_ACTION_UNLIMITED;
			freqs[i] = 0;
			break;
		}
	}

	policy->cpu_ops = ops;
	policy->cpu_freq_limits = freqs;

	kfree(buf);
	return 0;
}

static int bcl_policy_cmp(void *priv, const struct list_head *a,
			  const struct list_head *b)
{
	struct bcl_policy *pa = container_of(a, struct bcl_policy, node);
	struct bcl_policy *pb = container_of(b, struct bcl_policy, node);

	return pa->power_limit - pb->power_limit;
}

int bcl_parse_dt(struct bcl_drv *bcl, struct device_node *np)
{
	struct device_node *child;
	struct bcl_policy *policy;
	u32 val;
	int ret;

	INIT_LIST_HEAD(&bcl->policies);

	ret = bcl_parse_capacity_table(np, bcl);
	if (ret) {
		dev_err(bcl->dev, "failed to parse capacity table\n");
		return ret;
	}

	ret = bcl_parse_vbd_table(np, bcl);
	if (ret) {
		dev_err(bcl->dev, "failed to parse vbd table\n");
		return ret;
	}

	ret = bcl_parse_cycle_ratio_map(np, bcl);
	if (ret)
		dev_err(bcl->dev, "failed to parse cycle ratio map, use default ratio\n");

	ret = bcl_parse_soc_pcd_table(np, bcl);
	if (ret) {
		dev_err(bcl->dev, "failed to parse soc-pcd-table\n");
		return ret;
	}

	for_each_child_of_node(np, child) {
		if (of_property_read_u32(child, "power-cap", &val))
			continue;

		policy = kzalloc(sizeof(*policy), GFP_KERNEL);
		if (!policy) {
			ret = -ENOMEM;
			goto err;
		}

		policy->power_limit = val;

		if (of_property_read_u32(child, "hysteresis", &val))
			policy->hysteresis = 0;
		else
			policy->hysteresis = val;

		ret = bcl_parse_cpu_policy(child, policy, bcl->nr_cpu_cores);
		if (ret) {
			dev_err(bcl->dev, "parse cpu policy failed\n");
			goto free_policy;
		}

		if (!of_property_read_u32(child, "gpu-freq-limit", &val))
			policy->gpu_freq_limit = val;
		else
			policy->gpu_freq_limit = 0; /* default no limit */

		if (!of_property_read_u32(child, "gpu-core-reserved", &val))
			policy->gpu_core_reserved = val;
		else
			policy->gpu_core_reserved = bcl->nr_gpu_cores; /* default no hotplug */

		if (!of_property_read_u32(child, "npu-freq-limit", &val))
			policy->npu_freq_limit = val;
		else
			policy->npu_freq_limit = 0; /* default no limit */

		list_add_tail(&policy->node, &bcl->policies);
	}

	/* Sort by power_limit in ascending order */
	list_sort(NULL, &bcl->policies, bcl_policy_cmp);

	return 0;

free_policy:
	kfree(policy->cpu_ops);
	kfree(policy->cpu_freq_limits);
	kfree(policy);
err:
	of_node_put(child);
	return ret;
}
