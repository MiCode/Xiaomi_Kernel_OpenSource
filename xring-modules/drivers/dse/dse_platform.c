// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#define MODULE_NAME "dse"
#define pr_fmt(fmt) MODULE_NAME ": " fmt

#include "dse_platform.h"
#include <linux/cpu.h>

#define CPU_NUM  10

static u64 g_sysreg_backup[CPU_NUM][SYSREG_NUM];
static DECLARE_BITMAP(g_cpus_sysreg_has_backup[CPU_NUM], SYSREG_NUM);

static u64 read_sysreg64(enum sysreg_id id)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_READ_SYSREG, id, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_err("Failed to read from sysreg id %u.\n", id);
		return 0;
	}
	return (u64)res.a1;
}

static void write_sysreg64(enum sysreg_id id, u64 val)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_CPU_REG_WRITE_SYSREG, id, val, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("Failed to write to sysreg id %u, val 0x%llx\n", id, val);
}

struct func_args_t {
	enum sysreg_id id;
	u64 value;
};

static void read_sysreg_handle(void *info)
{
	struct func_args_t *args = (struct func_args_t *)info;

	args->value = read_sysreg64(args->id);
}

static void write_sysreg_handle(void *info)
{
	struct func_args_t *args = (struct func_args_t *)info;

	write_sysreg64(args->id, args->value);
}

u64 read_dse_sysreg(int cpu_id, enum sysreg_id id)
{
	int ret;
	struct func_args_t args = {id, 0};

	if (cpu_id < 0 || cpu_id >= CPU_NUM || id >= SYSREG_NUM)
		return 0;

	cpus_read_lock();
	ret = smp_call_function_single(cpu_id, read_sysreg_handle, (void *)&args, true);
	cpus_read_unlock();
	if (ret == 0)
		return args.value;

	return g_sysreg_backup[cpu_id][id];
}
EXPORT_SYMBOL(read_dse_sysreg);

void write_dse_sysreg(int cpu_id, enum sysreg_id id, u64 val)
{
	int ret;
	struct func_args_t args = {id, val};

	if (cpu_id < 0 || cpu_id >= CPU_NUM || id >= SYSREG_NUM)
		return;

	cpus_read_lock();
	ret = smp_call_function_single(cpu_id, write_sysreg_handle, (void *)&args, true);
	if (ret != 0) {
		g_sysreg_backup[cpu_id][id] = val;
		set_bit(id, g_cpus_sysreg_has_backup[cpu_id]);
	}
	cpus_read_unlock();
}
EXPORT_SYMBOL(write_dse_sysreg);

static int cpu_online_set_dse_sysreg(unsigned int cpu)
{
	enum sysreg_id id;

	for_each_set_bit(id, g_cpus_sysreg_has_backup[cpu], SYSREG_NUM) {
		write_sysreg64(id, g_sysreg_backup[cpu][id]);
		clear_bit(id, g_cpus_sysreg_has_backup[cpu]);
	}

	return 0;
}

static int cpu_offline_save_dse_sysreg(unsigned int cpu)
{
	enum sysreg_id id;

	id = SYSREG_ID(CPUMPMMCR);
	g_sysreg_backup[cpu][id] = read_sysreg64(id);

	id = SYSREG_ID(CPUMPMMTUNE);
	g_sysreg_backup[cpu][id] = read_sysreg64(id);

	return 0;
}

static u32 *parse_array(struct device *dev, const char *prop_name, int *len)
{
	struct device_node *np = dev->of_node;
	u32 *array;
	int ret;

	*len = of_property_count_elems_of_size(np, prop_name, sizeof(u32));
	if (*len < 0) {
		dev_warn(dev, "Failed to get array length: name %s ret %d\n", prop_name, *len);
		return NULL;
	}
	array = devm_kzalloc(dev, (*len) * sizeof(u32), GFP_KERNEL);
	if (!array)
		return NULL;
	ret = of_property_read_u32_array(np, prop_name, array, *len);
	if (ret) {
		dev_err(dev, "Failed to read array: name %s ret %d\n", prop_name, ret);
		return NULL;
	}

	return array;
}

static int parse_cpus(struct device *dev)
{
	struct device *cpu_dev;
	struct device_node *node;
	int cpu;
	u32 type;

	for_each_possible_cpu(cpu) {
		cpu_dev = get_cpu_device(cpu);
		if (!cpu_dev)
			continue;
		node = cpu_dev->of_node;
		if (!node)
			continue;
		cpu = of_cpu_node_to_id(node);
		if (cpu < 0 || of_property_read_u32(node, "xring,dse", &type) != 0)
			continue;

		if (cpu_add_group(dev, (u32)cpu, type) != 0) {
			dev_err(dev, "Failed to add cpu group %d %u\n", cpu, type);
			return -1;
		}
	}

	return 0;
}

static int parse_dts(struct device *dev)
{
	u32 *array;
	int len;

	if (!dev->of_node) {
		dev_err(dev, "Device tree node not found\n");
		return -1;
	}

	if (parse_cpus(dev) != 0) {
		dev_err(dev, "Failed to parse cpus proqerty\n");
		return -1;
	}

	array = parse_array(dev, "clusters", &len);
	if (array) {
		for (u32 i = 0; i < len; i++) {
			if (cluster_add_group(dev, i, array[i]) != 0) {
				dev_err(dev, "Failed to add cluster group %d %u\n", i, array[i]);
				return -1;
			}
		}
		devm_kfree(dev, array);
	}

	array = parse_array(dev, "cmes", &len);
	if (array) {
		for (u32 i = 0; i < len; i++) {
			if (cme_add_group(dev, i, array[i]) != 0) {
				dev_err(dev, "Failed to add cme group %d %u\n", i, array[i]);
				return -1;
			}
		}
		devm_kfree(dev, array);
	}

	return 0;
}

static int dse_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	int ret = 0;

	ret = parse_dts(dev);
	if (ret) {
		dev_err(dev, "Failed to parse dts\n");
		return ret;
	}

	ret = cpuhp_setup_state_nocalls(
		CPUHP_AP_ONLINE_DYN, "dse:online",
		cpu_online_set_dse_sysreg, cpu_offline_save_dse_sysreg);
	if (ret < 0) {
		dev_err(dev, "cpuhp_setup_state_nocalls failed\n");
		return ret;
	}

	return 0;
}

static const struct of_device_id g_dse_of_match[] = {
	{
		.compatible = "xring,dse",
	},
	{},
};
MODULE_DEVICE_TABLE(of, g_dse_of_match);

static struct platform_driver g_dse_driver = {
	.probe = dse_probe,
	.driver = {
		.name = "dse",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(g_dse_of_match),
	},
};

static int __init dse_init(void)
{
	return platform_driver_register(&g_dse_driver);
}
module_init(dse_init);

MODULE_AUTHOR("Aoyang Yan <yanaoyang@xiaomi.com>");
MODULE_DESCRIPTION("XRing DSE Driver");
MODULE_LICENSE("GPL v2");
