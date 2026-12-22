// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/flowctrl_cfg_define.h>
#include <dt-bindings/xring/platform-specific/ip_regulator_define.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/of_address.h>
#include <linux/platform_device.h>
#include <linux/arm-smccc.h>
#include <linux/regulator/consumer.h>
#include <linux/kobject.h>
#include <linux/kstrtox.h>
#include <soc/xring/flowctrl.h>
#include "../flowctrl_internal.h"

#undef pr_fmt
#define pr_fmt(fmt) "[flowctrl]:%s:%d " fmt, __func__, __LINE__

enum base_reg_id {
	ACPU_URGG_ID = 0,
	ACPU_UB_PAXC_SYS_ID,
	ACPU_UB_PAXC_M1_ID,
	ACPU_UB_PAXC_M2_0_ID,
	ACPU_UB_PAXC_M2_1_ID,
	ACPU_USA0_ID, // 5
	ACPU_USA1_ID,
	ACPU_USA2_ID,
	ACPU_USA3_ID,
	ACPU_UHA0_ID, // 9
	ACPU_UHA1_ID,
	ACPU_UHA2_ID,
	ACPU_UHA3_ID,
	ACPU_CPU0_ID, // 13
	ACPU_CPU1_ID,
	ACPU_CPU2_ID,
	ACPU_CPU3_ID,
	BASE_REG_NUM // 17
};

static u32 base_reg_arr[BASE_REG_NUM][2]; // 2: addr and size

struct reg_addr_ioremap {
	u32 pa;
	void __iomem *va;
};
struct reg_addr_ioremap g_pa_va_remap[BASE_REG_NUM];

enum flowctlr_regulator_subsys_id {
	M1_SUBSYS_ID = 0,
	M2_SUBSYS_ID,
	SUBSYS_NUM // 2
};

struct perf_regulator_notifier {
	struct regulator *my_regulator;
	struct notifier_block my_notifier;
};
static struct perf_regulator_notifier g_perf_regulator_notifier[SUBSYS_NUM];

enum flowctlr_status {
	FLOWCTRL_DISABLE = 0,
	FLOWCTRL_ENABLE
};

static bool g_flowctrl_enable = FLOWCTRL_ENABLE;

static void flowctrl_regulator_register(struct device *dev);

static ssize_t xr_flowctrl_enable_store(struct kobject *kobj,
				    struct kobj_attribute *attr,
				    const char *buf, size_t count)
{
	unsigned long value;

	if (kstrtoul(buf, 0, &value)) {
		pr_err("parse enable failed\n");
		return -EINVAL;
	}

	g_flowctrl_enable = !!value;
	xring_flowctrl_switch(SYS_FLOW_CTRL_EN, g_flowctrl_enable);
	return count;
}

static ssize_t xr_flowctrl_enable_show(struct kobject *kobj,
				   struct kobj_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "enable:\t%d\n", g_flowctrl_enable);
}

struct kobject *xr_kobj;
#define SYS_MODE	0640
static struct kobj_attribute xr_flowctrl_enable_attr = __ATTR(enable,
							  SYS_MODE,
							  xr_flowctrl_enable_show,
							  xr_flowctrl_enable_store);

static struct attribute *xr_flowctrl_attrs[] = {
	&xr_flowctrl_enable_attr.attr,
	NULL,
};

static struct attribute_group xr_flowctrl_attr_group = {
	.attrs = xr_flowctrl_attrs,
};

static void xring_flowctrl_get_dts_info(struct device_node *np)
{
	int ret = 0;
	int i = 0;

	ret = of_property_read_u32_index(np, "urgg", 0, &base_reg_arr[ACPU_URGG_ID][0]);
	ret += of_property_read_u32_index(np, "urgg", 1, &base_reg_arr[ACPU_URGG_ID][1]);
	ret += of_property_read_u32_index(np, "ub_paxc_sys", 0, &base_reg_arr[ACPU_UB_PAXC_SYS_ID][0]);
	ret += of_property_read_u32_index(np, "ub_paxc_sys", 1, &base_reg_arr[ACPU_UB_PAXC_SYS_ID][1]);
	ret += of_property_read_u32_index(np, "ub_paxc_m1", 0, &base_reg_arr[ACPU_UB_PAXC_M1_ID][0]);
	ret += of_property_read_u32_index(np, "ub_paxc_m1", 1, &base_reg_arr[ACPU_UB_PAXC_M1_ID][1]);
	ret += of_property_read_u32_index(np, "ub_paxc_m2_0", 0, &base_reg_arr[ACPU_UB_PAXC_M2_0_ID][0]);
	ret += of_property_read_u32_index(np, "ub_paxc_m2_0", 1, &base_reg_arr[ACPU_UB_PAXC_M2_0_ID][1]);
	ret += of_property_read_u32_index(np, "ub_paxc_m2_1", 0, &base_reg_arr[ACPU_UB_PAXC_M2_1_ID][0]);
	ret += of_property_read_u32_index(np, "ub_paxc_m2_1", 1, &base_reg_arr[ACPU_UB_PAXC_M2_1_ID][1]);
	for (i = 0; i < 4; i++) {
		ret += of_property_read_u32_index(np, "usa_base", i, &base_reg_arr[ACPU_USA0_ID + i][0]);
		base_reg_arr[ACPU_USA0_ID + i][1] = 0x4000;
	}
	for (i = 0; i < 4; i++) {
		ret += of_property_read_u32_index(np, "uha_base", i, &base_reg_arr[ACPU_UHA0_ID + i][0]);
		base_reg_arr[ACPU_UHA0_ID + i][1] = 0x4000;
	}
	for (i = 0; i < 4; i++) {
		ret += of_property_read_u32_index(np, "cpu_base", i, &base_reg_arr[ACPU_CPU0_ID + i][0]);
		base_reg_arr[ACPU_CPU0_ID + i][1] = 0x4000;
	}
	if (ret)
		pr_err("read dts failed\n");
}

static int flowctrl_m1_subsys_notifier_callback(struct notifier_block *nb, unsigned long event, void *v)
{
	if (event == REGULATOR_EVENT_ENABLE) {
		for (int i = UB_PAXC_M1_CTRL0_QOS_ID; i <= UB_PAXC_M1_LUT5_QOS_ID; i++)
			FLOWCTRL_REG_WRITE(g_pa_va_remap[ACPU_UB_PAXC_M1_ID].va,
				g_ub_qos_table[i].offset, g_ub_qos_table[i].val);
	}

	return 0;
}

static int flowctrl_m2_subsys_notifier_callback(struct notifier_block *nb, unsigned long event, void *v)
{
	if (event == REGULATOR_EVENT_ENABLE) {
		for (int i = UB_PAXC_M2_CTRL0_QOS_ID; i <= UB_PAXC_M2_LUT5_QOS_ID; i++) {
			FLOWCTRL_REG_WRITE(g_pa_va_remap[ACPU_UB_PAXC_M2_0_ID].va,
				g_ub_qos_table[i].offset, g_ub_qos_table[i].val);
			FLOWCTRL_REG_WRITE(g_pa_va_remap[ACPU_UB_PAXC_M2_1_ID].va,
				g_ub_qos_table[i].offset, g_ub_qos_table[i].val);
		}
	}

	return 0;
}

static void flowctrl_regulator_register(struct device *dev)
{
	int ret;

	g_perf_regulator_notifier[M1_SUBSYS_ID].my_regulator = regulator_get(dev, "m1");
	g_perf_regulator_notifier[M1_SUBSYS_ID].my_notifier.notifier_call = flowctrl_m1_subsys_notifier_callback;

	g_perf_regulator_notifier[M2_SUBSYS_ID].my_regulator = regulator_get(dev, "m2");
	g_perf_regulator_notifier[M2_SUBSYS_ID].my_notifier.notifier_call = flowctrl_m2_subsys_notifier_callback;

	if (IS_ERR(g_perf_regulator_notifier[M1_SUBSYS_ID].my_regulator) ||
		IS_ERR(g_perf_regulator_notifier[M2_SUBSYS_ID].my_regulator)) {
		pr_err("regulator_get failed\n");
		return;
	}

	for (int i = M1_SUBSYS_ID; i < SUBSYS_NUM; i++) {
		ret = regulator_register_notifier(g_perf_regulator_notifier[i].my_regulator,
			&g_perf_regulator_notifier[i].my_notifier);
		if (ret) {
			pr_err("regulator_register_notifier failed, subsys %d, ret %d\n", i, ret);
			regulator_put(g_perf_regulator_notifier[i].my_regulator);
		}
	}

}

static int xr_flowctrl_sysfs_init(void)
{
	int ret = 0;

	xr_kobj = kobject_create_and_add("xr_flowctrl", kernel_kobj);
	if (xr_kobj == NULL) {
		pr_err("failed to create sys node\n");
		return -ENOMEM;
	}
	ret = sysfs_create_group(xr_kobj, &xr_flowctrl_attr_group);
	if (ret) {
		kobject_put(xr_kobj);
		pr_err("failed to create sys node group\n");
	}
	pr_info("flowctrl sys node create success!\n");
	return ret;
}

static void xr_flowctrl_sysfs_exit(void)
{
	if (xr_kobj) {
		sysfs_remove_group(xr_kobj, &xr_flowctrl_attr_group);
		kobject_put(xr_kobj);
		xr_kobj = NULL;
	}
	pr_info("flowctrl sys node exit\n");
}

void xr_flowctrl_init(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;

	xring_flowctrl_get_dts_info(np);
	for (int i = ACPU_URGG_ID; i < BASE_REG_NUM; i++) {
		g_pa_va_remap[i].pa = base_reg_arr[i][0];
		g_pa_va_remap[i].va = ioremap(base_reg_arr[i][0], base_reg_arr[i][1]);
	}

	flowctrl_regulator_register(dev);
	xr_flowctrl_sysfs_init();

	pr_info("done\n");
}

void xr_flowctrl_uninit(void)
{
	for (int i = ACPU_URGG_ID; i < BASE_REG_NUM; i++)
		iounmap(g_pa_va_remap[i].va);

	for (int i = M1_SUBSYS_ID; i < SUBSYS_NUM; i++) {
		regulator_unregister_notifier(g_perf_regulator_notifier[i].my_regulator,
			&g_perf_regulator_notifier[i].my_notifier);
		regulator_put(g_perf_regulator_notifier[i].my_regulator);
	}

	xr_flowctrl_sysfs_exit();
}

void xring_flowctrl_center_cfg(void)
{
	int i = 0;
	int j = 0;

	for (i = URGG_ENABLE_QOS_ID; i <= URGG_FLOWCTRL4_QOS_ID; i++)
		FLOWCTRL_REG_WRITE(g_pa_va_remap[ACPU_URGG_ID].va,
			g_urgg_qos_table[i].offset, g_urgg_qos_table[i].val);

	for (i = UB_PAXC_SYS_LUT4_QOS_ID; i <= UB_PAXC_SYS_LUT5_QOS_ID; i++)
		FLOWCTRL_REG_WRITE(g_pa_va_remap[ACPU_UB_PAXC_SYS_ID].va,
			g_ub_qos_table[i].offset, g_ub_qos_table[i].val);

	for (i = ACPU_USA0_ID; i <= ACPU_USA3_ID; i++)
		FLOWCTRL_REG_WRITE(g_pa_va_remap[i].va,
			g_ub_qos_table[UB_USA_RTY_TH_4_QOS_ID].offset,
			g_ub_qos_table[UB_USA_RTY_TH_4_QOS_ID].val);

	for (i = ACPU_CPU0_ID; i <= ACPU_CPU3_ID; i++) {
		for (j = CPU_REQ_CBUSY_0_7_REMAP_URGLVL_ID; j <= CPU_REREQ_DYN_CFC_CTRL_ID; j++) {
			FLOWCTRL_REG_WRITE(g_pa_va_remap[i].va,
				g_cpu_qos_table[j].offset,
				g_cpu_qos_table[j].val);
		}
	}
}

int xring_flowctrl_regulator_cfg(u32 power_id)
{
	return 0;
}
EXPORT_SYMBOL(xring_flowctrl_regulator_cfg);

int xring_flowctrl_usb_qos_cfg(bool usb_audio_mode)
{
	return 0;
}
EXPORT_SYMBOL(xring_flowctrl_usb_qos_cfg);

void xring_flowctrl_switch(enum flowctrl_switch_sel field_name, bool enable)
{
	int i, j;

	// urgg
	FLOWCTRL_REG_WRITE(g_pa_va_remap[ACPU_URGG_ID].va, 0, enable);

	// usa
	for (i = ACPU_USA0_ID; i <= ACPU_USA3_ID; i++) {
		FLOWCTRL_REG_WRITE(g_pa_va_remap[i].va,
			g_flowctrl_switch_qos_table[USA_RTY_CTRL_QOS_ID].offset,
			g_flowctrl_switch_qos_table[USA_RTY_CTRL_QOS_ID].mode_val[enable]);

		for (j = USA_URG_TH0_QOS_ID; j <= USA_URG_TH7_QOS_ID; j++) {
			FLOWCTRL_REG_WRITE(g_pa_va_remap[i].va,
				g_flowctrl_switch_qos_table[j].offset,
				g_flowctrl_switch_qos_table[j].mode_val[enable]);
		}

		FLOWCTRL_REG_WRITE(g_pa_va_remap[i].va,
			g_flowctrl_switch_qos_table[USA_URG_CTRL_QOS_ID].offset,
			g_flowctrl_switch_qos_table[USA_URG_CTRL_QOS_ID].mode_val[enable]);
	}
	// uha
	for (i = ACPU_UHA0_ID; i <= ACPU_UHA3_ID; i++) {
		FLOWCTRL_REG_WRITE(g_pa_va_remap[i].va,
			g_flowctrl_switch_qos_table[UHA_M_TRANSCLASS_ENABLE_QOS_ID].offset,
			g_flowctrl_switch_qos_table[UHA_M_TRANSCLASS_ENABLE_QOS_ID].mode_val[enable]);
		for (j = UHA_M_URGG_URGENCY_LEVEL0_THRD_QOS_ID; j <= UHA_M_URGG_URGENCY_LEVEL7_THRD_QOS_ID; j++) {
			FLOWCTRL_REG_WRITE(g_pa_va_remap[i].va,
				g_flowctrl_switch_qos_table[j].offset,
				g_flowctrl_switch_qos_table[j].mode_val[enable]);
		}
		FLOWCTRL_REG_WRITE(g_pa_va_remap[i].va,
			g_flowctrl_switch_qos_table[UHA_M_ERF_CBUSY_MODE_CFG_QOS_ID].offset,
			g_flowctrl_switch_qos_table[UHA_M_ERF_CBUSY_MODE_CFG_QOS_ID].mode_val[enable]);
	}

	pr_info("flowctrl_switch: %d\n", enable);
}
EXPORT_SYMBOL(xring_flowctrl_switch);

u32 xring_flowctrl_debug_query(enum flowctrl_debug_id id)
{
	return 0;
}
EXPORT_SYMBOL(xring_flowctrl_debug_query);

void xring_flowctrl_veu_top_subsys_cfg(void) {}
EXPORT_SYMBOL(xring_flowctrl_veu_top_subsys_cfg);

MODULE_DESCRIPTION("X-RingTek flowctrl_cfg driver");
MODULE_LICENSE("GPL v2");
