// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#define pr_fmt(fmt)            "[shub_core]:" fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/debugfs.h>
#include <linux/io.h>
#include <soc/xring/sensorhub/shub_boot_prepare.h>
#include <soc/xring/sensorhub/shub_notifier.h>
#include <soc/xring/securelib/securec.h>
#include <dt-bindings/xring/platform-specific/sensorhub_ddr_layout.h>
#include <dt-bindings/xring/platform-specific/sensorhub_dfx.h>
#include <dt-bindings/xring/platform-specific/sensorhub_dts.h>
#include "shub_private_dts.h"
#include "soc/xring/sensorhub/sensor_power/shub_sensor_power.h"
#include <linux/delay.h>

#define SH_SHM_PRINTF_NUM       0x36
#define SH_SWITCH_ON            0xAB34
#define SH_SYS_STATUS_BIT       29
#define SH_USED_ADDR_NODE_NAME  ("xring,sh_used_regs")
#define SH_CHIP_NAME_O1         ("xring_o1")
#define SH_CHIP_NAME_O3         ("xring_o3")

enum {
	GET_BSP_DTS_ADDR = 1,
	GET_APP_DTS_ADDR,
	GET_DTS_INFO,
	GET_SHUB_BOOT_STATE,
	GET_SHUB_SWITCH_STATE
};

static atomic_t g_shub_boot_state = ATOMIC_INIT(0);
static atomic_t g_shub_dts_bringup_state = ATOMIC_INIT(0);
static struct device_node *g_sh_reg_node;
static enum sh_chip_index g_shub_chip_index = SHUB_CHIP_INDEX_NONE;

uint32_t get_shub_regs_addr(const char *propname)
{
	int ret;
	uint32_t out_value = 0;

	ret = of_property_read_u32(g_sh_reg_node, propname, &out_value);
	if (ret) {
		pr_err("not find reg(prop name=%s) err:%d\n", propname, ret);
		return 0;
	}

	pr_debug("get sh_regs addr:%#x\n", out_value);
	return out_value;
}
EXPORT_SYMBOL(get_shub_regs_addr);

enum sh_chip_index shub_get_chip_index(void)
{
	return g_shub_chip_index;
}
EXPORT_SYMBOL(shub_get_chip_index);

bool is_shub_boot_done(void)
{
	uint32_t sh_sys_status_val1;
	uint32_t sh_sys_status_val2;
	bool sh_sys_status;
	uint32_t *shmem_sh_sys_status_addr = NULL;
	uint32_t addr;
	bool ret;

	if (!is_shub_dts_enable()) {
		pr_err("%s shub dts disable\n", __func__);
		return false;
	}

	addr = get_shub_regs_addr(SH_REGS_NAME_DFX_DOT);
	if (addr == 0) {
		pr_err("get null addr reg name=%s\n", SH_REGS_NAME_DFX_DOT);
		return false;
	}

	shmem_sh_sys_status_addr = (uint32_t *)ioremap(addr, 4);
	if (shmem_sh_sys_status_addr == NULL) {
		pr_err("ioremap shub mem failed\n");
		return false;
	}

	sh_sys_status_val1 = readl(shmem_sh_sys_status_addr) & (1 << SH_SYS_STATUS_BIT);
	udelay(3);
	sh_sys_status_val2 = readl(shmem_sh_sys_status_addr) & (1 << SH_SYS_STATUS_BIT);
	sh_sys_status = sh_sys_status_val1 & sh_sys_status_val2 ? true : false;

	iounmap(shmem_sh_sys_status_addr);

	atomic_read(&g_shub_boot_state);
	ret = ((g_shub_boot_state.counter == MSG_SH_BOOT_READY_FLAG) && sh_sys_status) ? true : false;
#ifndef CONFIG_XR_VERSION_SLT
	if (!ret) {
		pr_err("shub is not boot done. g_shub_boot_state=0x%x, sh_sys_status:%d, sh_sys_status_val1:%u, sh_sys_status_val2:%u\n",
				g_shub_boot_state.counter, (int)sh_sys_status, sh_sys_status_val1, sh_sys_status_val2);
	}
#endif
	return ret;
}
EXPORT_SYMBOL(is_shub_boot_done);

bool is_shub_dts_enable(void)
{
	atomic_read(&g_shub_dts_bringup_state);

	return (g_shub_dts_bringup_state.counter == SH_SWITCH_ON) ? true : false;
}
EXPORT_SYMBOL(is_shub_dts_enable);

static int shub_boot_atomic_cb(struct notifier_block *nb, unsigned long action, void *data)
{
	pr_warn("boot_state_cb action=%#lx\n", action);
	atomic_set(&g_shub_boot_state, (int)action);
	return 0;
}

static struct notifier_block g_boot_state_notifier = {
	.notifier_call = shub_boot_atomic_cb,
	.priority = 1,
};

static int shub_get_reg_addr_from_dts(void)
{
	int ret = 0;

	g_sh_reg_node = of_find_compatible_node(NULL, NULL, SH_USED_ADDR_NODE_NAME);
	if (!g_sh_reg_node) {
		pr_err("sensorhub regs node is not found\n");
		ret = -ENOENT;
	}
	return ret;
}

static int shub_get_chip_name_from_dts(struct device_node *node)
{
	int ret;
	const char *name;
	int min_len = strlen("xring_xx");

	ret = of_property_read_string(node, "chip_name", &name);
	if (ret || (!name) || (strlen(name) < min_len)) {
		pr_err("shub parse chip name fail ret = %d\n", ret);
		return -ENODEV;
	}

	pr_err("shub get chip name = %s\n", name);
	if (!strncmp(name, SH_CHIP_NAME_O1, strlen(SH_CHIP_NAME_O1))) {
		g_shub_chip_index = SHUB_CHIP_INDEX_O1;
		ret = 0;
	} else if (!strncmp(name, SH_CHIP_NAME_O3, strlen(SH_CHIP_NAME_O3))) {
		g_shub_chip_index = SHUB_CHIP_INDEX_O3;
		ret = 0;
	} else {
		pr_err("shub find no related chip id\n");
		ret = -ENOENT;
	}
	return ret;
}

static int shub_parse_plat_info_dts(struct device_node *parent, struct sh_bsp_dts *dts_mem_block)
{
	struct sh_dts_platform_info *plat_info = &dts_mem_block->plat_info;
	struct device_node *plat_info_node = NULL;
	uint32_t val = 0;
	int ret = 0;

	plat_info_node = of_find_node_by_name(parent, "plat_info");
	if (plat_info_node == NULL) {
		ret = -ENODEV;
		pr_err("plat_info node not found!\n");
		goto _err_node;
	}

	if (!of_device_is_available(plat_info_node)) {
		ret = -EINVAL;
		pr_err("plat_info node not enabled!\n");
		goto _err_node;
	}

	ret = of_property_read_u32(plat_info_node, "sh_device_type", &val);
	if (ret < 0) {
		pr_err("read sh_device_type fail, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &plat_info->sh_device_type);

	pr_info("sh plat_info: sh_device_type=%u\n", plat_info->sh_device_type);

	ret = of_property_read_u32(plat_info_node, "sh_device_time", &val);
	if (ret < 0) {
		pr_err("read sh_device_time fail, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &plat_info->sh_device_time);

	pr_info("sh plat_info: sh_device_time=%u\n", plat_info->sh_device_time);

	ret = of_property_read_u32(plat_info_node, "sh_device_series", &val);
	if (ret < 0) {
		pr_err("read sh_device_series fail, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &plat_info->sh_device_series);

	pr_info("sh plat_info: sh_device_series=%u\n", plat_info->sh_device_series);

	return 0;

_err_node:
	return ret;
}

static int shub_boot_prepare_drv_init(void)
{
	int ret = 0;
	struct device_node *shub_node = NULL;

	shub_node = of_find_compatible_node(NULL, NULL, "xring,sensorhub");
	if (!shub_node) {
		pr_err("sensorhub node is not found\n");
		ret = -EOPNOTSUPP;
		goto _err_node;
	}

	if (!of_device_is_available(shub_node)) {
		pr_err("%s,status property is not okay\n", __func__);
		ret = -EOPNOTSUPP;
		goto _err_node;
	}

	ret = shub_get_chip_name_from_dts(shub_node);
	if (ret < 0) {
		pr_err("parse chip id node fail ret=%d\n", ret);
		goto _err_node;
	}

	ret = shub_get_reg_addr_from_dts();
	if (ret) {
		pr_err("parse reg addr node fail ret=%d\n", ret);
		goto _err_node;
	}

	atomic_set(&g_shub_dts_bringup_state, SH_SWITCH_ON);
	shub_shm_addr_map();
	ret = shub_parse_plat_info_dts(shub_node, shub_get_bsp_dts());
	if (ret < 0)
		pr_warn("parse plat_info dts failed, ret=0x%x!\n", ret);
	shub_run_bsp_dts_cb();
	sensor_power_init();
	sensor_power_on_all();
	ret = shub_boot_atomic_notifier_register(&g_boot_state_notifier);
	if (ret < 0)
		pr_err("notifier register failed,ret=0x%x!\n", ret);

	pr_info("%s end\n", __func__);

_err_node:
	return ret;
}

static void shub_boot_prepare_drv_exit(void)
{
	int ret = 0;

	sensor_power_off_all();
	sensor_power_deinit();
	shub_shm_addr_unmap();
	ret = shub_boot_atomic_notifier_unregister(&g_boot_state_notifier);
	if (ret < 0)
		pr_err("notifier unregister failed!,ret=0x%x\n", ret);

	pr_info("%s exit\n", __func__);
}

module_init(shub_boot_prepare_drv_init);
module_exit(shub_boot_prepare_drv_exit);

MODULE_AUTHOR("X-Ring technologies Inc");
MODULE_DESCRIPTION("XRing SHUB Boot Prepare");
MODULE_LICENSE("Dual BSD/GPL");
