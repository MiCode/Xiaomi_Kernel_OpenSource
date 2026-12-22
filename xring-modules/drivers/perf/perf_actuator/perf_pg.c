// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#include <linux/module.h>
#include <soc/xring/perf_actuator.h>
#include <linux/of.h>
#include <linux/cpu.h>
#include <dt-bindings/xring/platform-specific/cpu/partial_good.h>
#include "perf_pg.h"

static struct cpu_partial_good_info g_cpu_partial_good_data;

#define CMD_GET_CPU_PARTIAL_GOOD	PERF_R_CMD(GET_CPU_PARTIAL_GOOD, \
	struct cpu_partial_good_info)

#if IS_ENABLED(CONFIG_XRING_SET_SOFT_CPU_PG_ENG)
#define CMD_SET_CPU_PARTIAL_GOOD	PERF_W_CMD(SET_CPU_PARTIAL_GOOD, \
	struct cpu_partial_good_info)
#endif

static int perf_actuator_get_cpu_partial_good(void __user *uarg)
{
	if (uarg == NULL)
		return -EINVAL;

	if (copy_to_user(uarg, &g_cpu_partial_good_data, sizeof(struct cpu_partial_good_info)))
		return -EFAULT;

	return 0;
}

#if IS_ENABLED(CONFIG_XRING_SET_SOFT_CPU_PG_ENG)
static int perf_actuator_set_cpu_partial_good(void __user *uarg)
{
	if (uarg == NULL)
		return -EINVAL;

	if (copy_from_user(&g_cpu_partial_good_data, uarg, sizeof(struct cpu_partial_good_info)))
		return -EFAULT;

	return 0;
}
#endif

static int init_cpu_partial_good_info(void)
{
	struct device_node *cpu_node;
	struct device_node *cme_node;
	const char *status;
	u32 reg[2] = {0};

	g_cpu_partial_good_data.cpu_mask = 0;
	g_cpu_partial_good_data.cme_mask = 0;

	for_each_node_by_type(cpu_node, "cpu") {
		if (!of_property_read_string(cpu_node, "status", &status)) {
			of_property_read_u32_array(cpu_node, "reg", reg, 2);
			int cpu_id = reg[1] / 0x100;

			if (strcmp(status, "okay") == 0)
				g_cpu_partial_good_data.cpu_mask |= (1 << cpu_id);
		}
		of_node_put(cpu_node);
	}

	for_each_compatible_node(cme_node, NULL, "xring,cme") {
		int cme_id;

		if (!of_property_read_u32(cme_node, "phy-id", &cme_id)) {
			if (!of_property_read_string(cme_node, "status", &status)) {
				if (strcmp(status, "ok") == 0)
					g_cpu_partial_good_data.cme_mask |= (1 << cme_id);
			}
		}
		of_node_put(cme_node);
	}
	return 0;
}

int perf_pg_init(void)
{

	int ret = init_cpu_partial_good_info();

	if (ret == 0) {
		register_perf_actuator(CMD_GET_CPU_PARTIAL_GOOD, perf_actuator_get_cpu_partial_good);

#if IS_ENABLED(CONFIG_XRING_SET_SOFT_CPU_PG_ENG)
		register_perf_actuator(CMD_SET_CPU_PARTIAL_GOOD, perf_actuator_set_cpu_partial_good);
#endif
	}

	return ret;
}
