// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#define pr_fmt(fmt)            "[shub_sensor]:" fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/io.h>
#include <soc/xring/sensorhub/shub_boot_prepare.h>
#include <dt-bindings/xring/platform-specific/sensorhub_dts.h>
#include <dt-bindings/xring/platform-specific/sensorhub_ddr_layout.h>
#include <dt-bindings/xring/platform-specific/ipc_resource.h>
#include <dt-bindings/xring/platform-specific/sh_ipc_resource.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_sh_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_cmds_sh_ap.h>
#include <soc/xring/sensorhub/ipc/shub_ipc_drv.h>

uint64_t g_sensor_dts_addr_offset;

typedef int (*function_pointer)(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size);
static int parse_common_info(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size);
static int parse_amg_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size);
static int parse_als_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size);
static int parse_mag_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size);
static int parse_ois_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size);
static int parse_hall_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size);
static int parse_touch_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size);
static int get_func_idx_by_index(int index);


struct parse_func_map {
	enum sensor_index index;
	const char *name;
	function_pointer parse_function;
	unsigned long size;
	uint64_t head_offset;
	bool need_update;
	int loaded_idx;
};

struct parse_func_map functionMap[] = {
	{SH_SENSOR_FLICKER_INDEX, "flicker", parse_common_info, sizeof(struct sh_dts_sensor_common_info), 0, false, 0},
	{SH_SENSOR_AMG_INDEX, "amg", parse_amg_sensor, sizeof(struct sh_dts_amg_info), 0, false, 0},
	{SH_SENSOR_MAG_INDEX, "mag", parse_mag_sensor, sizeof(struct sh_dts_mag_info), 0, false, 0},
	{SH_SENSOR_ALS_INDEX, "als", parse_als_sensor, sizeof(struct sh_dts_als_info), 0, false, 0},
	{SH_SENSOR_BAR_INDEX, "bar", parse_common_info, sizeof(struct sh_dts_sensor_common_info), 0, false, 0},
	{SH_SENSOR_SAR_INDEX, "sar", parse_common_info, sizeof(struct sh_dts_sensor_common_info), 0, false, 0},
	{SH_SENSOR_TOF_INDEX, "tof", parse_common_info, sizeof(struct sh_dts_sensor_common_info), 0, false, 0},
	{SH_SENSOR_OIS_INDEX, "ois", parse_ois_sensor, sizeof(struct sh_dts_ois_info), 0, false, 0},
	{SH_SENSOR_HALL_INDEX, "hall", parse_hall_sensor, sizeof(struct sh_dts_hall_info), 0, false, 0},
	{SH_SENSOR_TOUCH_INDEX, "touch", parse_touch_sensor, sizeof(struct sh_dts_touch_info), 0, false, 0},
	{SH_SENSOR_AMG_FLIP_INDEX, "amg_flip", parse_amg_sensor, sizeof(struct sh_dts_amg_info), 0, false, 0},
	{SH_SENSOR_DIGHALL_INDEX, "dighall", parse_mag_sensor, sizeof(struct sh_dts_mag_info), 0, false, 0},
	{SH_SENSOR_MAG_KEYBOARD_INDEX, "mag_keyboard", parse_mag_sensor, sizeof(struct sh_dts_mag_info), 0, false, 0},
	{SH_SENSOR_ALS_FLIP_INDEX, "als_flip", parse_als_sensor, sizeof(struct sh_dts_als_info), 0, false, 0}};

static void save_loaded_idx_to_ddr(struct sh_app_dts *dts_head)
{
	int numFunctions = sizeof(functionMap) / sizeof(struct parse_func_map);

	for (int i = 0; i < numFunctions; i++) {
		if (functionMap[i].need_update) {
			uint64_t addr = (uint64_t)dts_head + functionMap[i].head_offset;
			struct sh_dts_sensor_type_info *type_info = (struct sh_dts_sensor_type_info *)addr;
			uint32_t val = functionMap[i].loaded_idx;

			writeb((uint8_t)val, &type_info->loaded_idx);
		}
	}
}

static void check_dl_state(struct ipc_pkt *pkt, struct sh_app_dts *dts_head)
{
	uint8_t *msg = (uint8_t *)pkt->data;
	int func_idx;

	for (int i = 0; i < SH_SENSOR_MAX_INDEX; i++) {
		func_idx = get_func_idx_by_index(i);
		if (func_idx < 0)
			return;
		functionMap[func_idx].need_update = msg[i] > 0 ? true : false;
		functionMap[func_idx].loaded_idx = msg[i];
	}
	save_loaded_idx_to_ddr(dts_head);
}

static int dl_ipc_recv_cb(struct ipc_pkt *pkt, uint16_t tag, uint8_t cmd, void *arg)
{
	struct sh_app_dts *dts_head = (struct sh_app_dts *)arg;

	if (tag != TAG_SH_DL) {
		pr_err("tag err %d\n", tag);
		return 0;
	}

	if (cmd == CMD_SH_DL_EVENT)
		check_dl_state(pkt, dts_head);

	return 0;
}

static int dl_ipc_register(struct sh_app_dts *dts_head)
{
	int ret = 0;
	struct ipc_notifier_info dl_notifier_info;

	dl_notifier_info.callback = dl_ipc_recv_cb;
	dl_notifier_info.arg = dts_head;

	ret = sh_register_recv_notifier(SHUB_IPC_VC_LPIS_NS_AP_SH_DEFAULT, TAG_SH_DL, &dl_notifier_info);
	if (ret)
		pr_err("dl register recv fail, ret=%d", ret);

	return ret;
}

static void dl_ipc_unregister(void)
{
	int ret = 0;
	struct ipc_notifier_info dl_notifier_info;

	dl_notifier_info.callback = dl_ipc_recv_cb;
	dl_notifier_info.arg = NULL;

	ret = sh_unregister_recv_notifier(SHUB_IPC_VC_LPIS_NS_AP_SH_DEFAULT, TAG_SH_DL,
									  &dl_notifier_info);
	if (ret)
		pr_err("dl unregister recv fail, ret=%d", ret);
}

static int get_parse_func_num(const char *name)
{
	int numFunctions = sizeof(functionMap) / sizeof(struct parse_func_map);

	for (int i = 0; i < numFunctions; i++) {
		if (strcmp(name, functionMap[i].name) == 0)
			return i;
	}
	pr_err("Function not found: %s\n", name);
	return -1;
}

static int get_func_idx_by_index(int index)
{
	int numFunctions = sizeof(functionMap) / sizeof(struct parse_func_map);

	for (int i = 0; i < numFunctions; i++) {
		if (index == functionMap[i].index)
			return i;
	}
	pr_err("Function not found: %d\n", index);
	return -1;
}

static int parse_common_info(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size)
{
	int ret = 0;
	uint32_t val = 0;
	const char *strings[8];
	uint64_t addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_sensor_common_info *common_dts = (struct sh_dts_sensor_common_info *)addr;

	if (sizeof(struct sh_bsp_dts) + g_sensor_dts_addr_offset + size > SHUB_NS_DDR_SHM_DTS_SIZE) {
		pr_err("sensorhub dts size too big!\n");
		return -ENOMEM;
	}
	memset_io(common_dts, 0, size);

	ret = of_property_read_u32(node, "bus_type", &val);
	if (ret < 0) {
		pr_err("get bus_type failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &common_dts->bus_type);
	pr_debug("get bus_type %d!\n", val);

	ret = of_property_read_u32(node, "bus_num", &val);
	if (ret < 0) {
		pr_err("get bus_num failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &common_dts->bus_num);
	pr_debug("get bus_num %d!\n", val);

	ret = of_property_read_u32(node, "slave_address", &val);
	if (ret < 0) {
		pr_err("get slave_address failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &common_dts->slave_address);
	pr_debug("get slave_address %d!\n", val);

	ret = of_property_read_u32(node, "bus_speed_khz", &val);
	if (ret < 0) {
		pr_err("get bus_speed_khz failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writew((uint16_t)val, &common_dts->bus_speed_khz);
	pr_debug("get bus_speed_khz %d!\n", val);

	ret = of_property_read_string(node, "driver_id", &strings[0]);
	if (ret < 0) {
		pr_err("get driver_id failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	memcpy_toio(common_dts->driver_id, strings[0], strlen(strings[0]));
	pr_debug("get driver_id %s!\n", strings[0]);

	ret = of_property_read_u32(node, "chip_id_addr", &val);
	if (ret < 0) {
		pr_err("get chip_id_addr failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writew((uint16_t)val, &common_dts->chip_id_addr);
	pr_debug("get chip_id_addr %d!\n", val);

	ret = of_property_read_u32(node, "chip_id_value", &val);
	if (ret < 0) {
		pr_err("get chip_id_value failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &common_dts->chip_id_val);
	pr_debug("get chip_id_value %d!\n", val);

	ret = of_property_read_u32(node, "preset", &val);
	if (ret < 0) {
		pr_debug("preset not found, ret[%d], default to 0!\n", ret);
		val = 0;
		ret = 0;
	}
	writeb((uint8_t)val, &common_dts->preset);
	pr_debug("get preset %d!\n", val);

	val = index;
	writeb((uint8_t)val, &common_dts->index);
	pr_debug("sensor index %d!\n", val);

	g_sensor_dts_addr_offset += size;
	pr_info("line %d get g_sensor_dts_addr_offset %llu!\n", __LINE__, g_sensor_dts_addr_offset);

	if (ret >= 0)
		ret = 0;

_err_node:
	return ret;
}

static int parse_amg_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size)
{
	int ret = 0;
	uint32_t val = 0;
	uint64_t val_u64 = 0;
	uint8_t val_u8 = 0;
	uint8_t orientation[3] = {0};
	uint64_t addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_amg_info *amg_dts = (struct sh_dts_amg_info *)addr;

	pr_debug("begin parse amg info %llu\n", (uint64_t)amg_dts);
	ret = parse_common_info(node, dts_head, index, size);
	if (ret < 0) {
		pr_err("get common info failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	if (amg_dts->common_info.bus_type == SH_BUS_I3C) {
		ret = of_property_read_u32(node, "i3c_device_id_flags", &val);
		if (ret < 0) {
			pr_err("get i3c_device_id_flags failed, ret[%d]!\n", ret);
			goto _err_node;
		}
		writeb((uint8_t)val, &amg_dts->i3c_device_id_flags);
		pr_debug("get i3c_device_id_flags %d!\n", val);

		ret = of_property_read_u32(node, "i3c_device_id_dcr", &val);
		if (ret < 0) {
			pr_err("get i3c_device_id_dcr failed, ret[%d]!\n", ret);
			goto _err_node;
		}
		writeb((uint8_t)val, &amg_dts->i3c_device_id_dcr);
		pr_debug("get i3c_device_id_dcr %d!\n", val);

		ret = of_property_read_u64(node, "i3c_device_id_pid", &val_u64);
		if (ret < 0) {
			pr_err("get i3c_device_id_pid failed, ret[%d]!\n", ret);
			goto _err_node;
		}
		memcpy_toio(&amg_dts->i3c_device_id_pid, &val_u64, sizeof(amg_dts->i3c_device_id_pid));
		pr_debug("get i3c_device_id_pid %llu!\n", val_u64);
	}

	ret = of_property_read_u8_array(node, "orientation", orientation, 3);
	if (ret < 0) {
		pr_err("get orientation failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	for (int i = 0; i < 3; i++) {
		writeb(orientation[i], &amg_dts->orientation[i]);
		pr_debug("get orientation %d!\n", orientation[i]);
	}

	ret = of_property_read_u8(node, "irq_num", &val_u8);
	if (ret < 0) {
		pr_err("get irq_num failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb(val_u8, &amg_dts->irq_num);
	pr_debug("get irq_num %d!\n", val_u8);

	if (ret >= 0)
		ret = 0;

_err_node:
	pr_debug("end parse amg info\n");
	return ret;
}

static int parse_mag_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size)
{
	int ret = 0;
	uint8_t orientation[3] = {0};
	uint64_t addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_mag_info *mag_dts = (struct sh_dts_mag_info *)addr;

	pr_debug("begin parse mag info\n");
	ret = parse_common_info(node, dts_head, index, size);
	if (ret < 0) {
		pr_err("get common info failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	ret = of_property_read_u8_array(node, "orientation", orientation, 3);
	if (ret < 0) {
		pr_err("get orientation failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	for (int i = 0; i < 3; i++) {
		writeb(orientation[i], &mag_dts->orientation[i]);
		pr_debug("get orientation %d!\n", orientation[i]);
	}
	if (ret >= 0)
		ret = 0;

_err_node:
	pr_debug("end parse mag info\n");
	return ret;
}

static int parse_als_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size)
{
	int ret = 0;
	uint8_t val_u8 = 0;
	uint64_t addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_als_info *als_dts = (struct sh_dts_als_info *)addr;

	pr_debug("begin parse als info\n");
	ret = parse_common_info(node, dts_head, index, size);
	if (ret < 0) {
		pr_err("get common info failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	ret = of_property_read_u8(node, "irq_num", &val_u8);
	if (ret < 0) {
		pr_err("get irq_num failed, ret[%d]!\n", ret);
		val_u8 = 0;
	}
	writeb(val_u8, &als_dts->irq_num);
	pr_debug("get irq_num %d!\n", val_u8);

	ret = of_property_read_u8(node, "vsync_irq_num", &val_u8);
	if (ret < 0) {
		pr_err("get vsync_irq_num failed, ret[%d]!\n", ret);
		val_u8 = 0;
		ret = 0;
	}
	writeb(val_u8, &als_dts->vsync_irq_num);
	pr_debug("get vsync_irq_num %d!\n", val_u8);

	if (ret >= 0)
		ret = 0;

_err_node:
	pr_debug("end parse als info\n");
	return ret;
}

static int parse_ois_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size)
{
	int ret = 0;
	uint32_t val = 0;
	uint8_t orientation[3] = {0};
	uint64_t addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_ois_info *ois_dts = (struct sh_dts_ois_info *)addr;

	pr_debug("begin parse ois info\n");
	ret = parse_common_info(node, dts_head, index, size);
	if (ret < 0) {
		pr_err("get common info failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	ret = of_property_read_u32(node, "bus_type_x", &val);
	if (ret < 0) {
		pr_err("get bus_type_x failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &ois_dts->bus_type_x);
	pr_debug("get bus_type_x %d!\n", val);

	ret = of_property_read_u32(node, "bus_num_x", &val);
	if (ret < 0) {
		pr_err("get bus_num_x failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &ois_dts->bus_num_x);
	pr_debug("get bus_num_x %d!\n", val);

	ret = of_property_read_u32(node, "slave_address_x", &val);
	if (ret < 0) {
		pr_err("get slave_address_x failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &ois_dts->slave_address_x);
	pr_debug("get slave_address_x %d!\n", val);

	ret = of_property_read_u32(node, "bus_speed_khz_x", &val);
	if (ret < 0) {
		pr_err("get bus_speed_khz_x failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writew((uint16_t)val, &ois_dts->bus_speed_khz_x);
	pr_debug("get bus_speed_khz_x %d!\n", val);

	ret = of_property_read_u32(node, "bus_type_y", &val);
	if (ret < 0) {
		pr_err("get bus_type_y failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &ois_dts->bus_type_y);
	pr_debug("get bus_type_y %d!\n", val);

	ret = of_property_read_u32(node, "bus_num_y", &val);
	if (ret < 0) {
		pr_err("get bus_num_y failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &ois_dts->bus_num_y);
	pr_debug("get bus_num_y %d!\n", val);

	ret = of_property_read_u32(node, "slave_address_y", &val);
	if (ret < 0) {
		pr_err("get slave_address_y failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &ois_dts->slave_address_y);
	pr_debug("get slave_address_y %d!\n", val);

	ret = of_property_read_u32(node, "bus_speed_khz_y", &val);
	if (ret < 0) {
		pr_err("get bus_speed_khz_y failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writew((uint16_t)val, &ois_dts->bus_speed_khz_y);
	pr_debug("get bus_speed_khz_y %d!\n", val);
	ret = of_property_read_u8_array(node, "orientation", orientation, 3);
	if (ret < 0) {
		pr_err("get orientation failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	for (int i = 0; i < 3; i++) {
		writeb(orientation[i], &ois_dts->orientation[i]);
		pr_debug("get orientation %d!\n", orientation[i]);
	}

	if (ret >= 0)
		ret = 0;

_err_node:
	pr_debug("end parse ois info\n");
	return ret;
}

static int parse_hall_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size)
{
	int ret = 0;
	uint32_t val = 0;
	const char *strings[8];
	uint64_t addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_hall_info *hall_dts = (struct sh_dts_hall_info *)addr;

	if (sizeof(struct sh_bsp_dts) + g_sensor_dts_addr_offset + size > SHUB_NS_DDR_SHM_DTS_SIZE) {
		pr_err("sensorhub dts size too big!\n");
		return -ENOMEM;
	}
	memset_io(hall_dts, 0, size);

	pr_debug("begin parse hall info\n");
	val = index;
	writeb((uint8_t)val, &hall_dts->common_info.index);
	pr_debug("sensor index %d!\n", val);
	ret = of_property_read_string(node, "driver_id", &strings[0]);
	if (ret < 0) {
		pr_err("get driver_id failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	memcpy_toio(hall_dts->common_info.driver_id, strings[0], strlen(strings[0]));
	pr_debug("get driver_id %s!\n", strings[0]);
	ret = of_property_read_u32(node, "gpio_n", &val);
	if (ret < 0) {
		pr_err("get gpio_n failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &hall_dts->gpio_n);
	pr_debug("get gpio_n %d!\n", val);

	ret = of_property_read_u32(node, "gpio_s", &val);
	if (ret < 0) {
		pr_err("get gpio_s failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &hall_dts->gpio_s);
	pr_debug("get gpio_s %d!\n", val);
	g_sensor_dts_addr_offset += size;
	pr_debug("line %d get g_sensor_dts_addr_offset %llu!\n", __LINE__, g_sensor_dts_addr_offset);
	if (ret >= 0)
		ret = 0;

_err_node:
	pr_debug("end parse hall info\n");
	return ret;
}

static int parse_touch_sensor(struct device_node *node, struct sh_app_dts *dts_head, enum sensor_index index, unsigned long size)
{
	int ret = 0;
	uint32_t val = 0;
	uint64_t addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_touch_info *touch_dts = (struct sh_dts_touch_info *)addr;

	pr_debug("begin parse touch info\n");

	memset_io(touch_dts, 0, size);
	ret = parse_common_info(node, dts_head, index, size);
	if (ret < 0) {
		pr_err("get common info failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	ret = of_property_read_u32(node, "irq_gpio", &val);
	if (ret < 0) {
		pr_err("get gpio_n failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &touch_dts->irq_gpio);
	pr_debug("get gpio_n %d!\n", val);

	ret = of_property_read_u32(node, "cs_gpio", &val);
	if (ret < 0) {
		pr_err("get gpio_n failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &touch_dts->cs_gpio);
	pr_debug("get gpio_n %d!\n", val);

	ret = of_property_read_u32(node, "spi,mode", &val);
	if (ret < 0) {
		pr_err("get gpio_n failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &touch_dts->spi_mode);
	pr_debug("get gpio_n %d!\n", val);

	ret = of_property_read_u32(node, "spi,bits_per_word", &val);
	if (ret < 0) {
		pr_err("get gpio_n failed, ret[%d]!\n", ret);
		goto _err_node;
	}
	writeb((uint8_t)val, &touch_dts->spi_bits_per_word);
	pr_debug("get gpio_n %d!\n", val);
	if (ret >= 0)
		ret = 0;

_err_node:
	pr_debug("end parse touch info\n");
	return ret;
}

static void add_parse_end_info(struct sh_app_dts *dts_head)
{
	uint64_t addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_sensor_type_info *type_info = (struct sh_dts_sensor_type_info *)addr;
	uint32_t val;

	if (sizeof(struct sh_bsp_dts) + g_sensor_dts_addr_offset + sizeof(struct sh_dts_sensor_type_info) + sizeof(struct sh_dts_sensor_common_info) > SHUB_NS_DDR_SHM_DTS_SIZE) {
		pr_err("sensorhub dts size too big!\n");
		return;
	}
	memset_io(type_info, 0, sizeof(struct sh_dts_sensor_type_info));
	val = SH_SENSOR_MAX_INDEX;
	writeb((uint8_t)val, &type_info->index);
	g_sensor_dts_addr_offset += sizeof(struct sh_dts_sensor_type_info);

	addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_sensor_common_info *common_dts = (struct sh_dts_sensor_common_info *)addr;

	memset_io(common_dts, 0, sizeof(struct sh_dts_sensor_common_info));
	val = SH_SENSOR_MAX_INDEX;
	writeb((uint8_t)val, &common_dts->index);
	pr_info("sensor index %d!\n", val);
}

static void add_head_info(struct sh_app_dts *dts_head, struct device_node *node, enum sensor_index index)
{
	uint64_t addr = (uint64_t)dts_head + g_sensor_dts_addr_offset;
	struct sh_dts_sensor_type_info *type_info = (struct sh_dts_sensor_type_info *)addr;
	uint32_t val;

	if (sizeof(struct sh_bsp_dts) + g_sensor_dts_addr_offset + sizeof(struct sh_dts_sensor_type_info) > SHUB_NS_DDR_SHM_DTS_SIZE) {
		pr_err("sensorhub dts size too big!\n");
		return;
	}
	memset_io(type_info, 0, sizeof(struct sh_dts_sensor_type_info));
	val = index;
	writeb((uint8_t)val, &type_info->index);
	val = of_get_child_count(node);
	writeb((uint8_t)val, &type_info->child_num);
	g_sensor_dts_addr_offset += sizeof(struct sh_dts_sensor_type_info);
}

static int parse_sensor_info(struct device_node *parent, struct sh_app_dts *sensor_dts, const char *name)
{
	int ret = 0;
	struct device_node *node = NULL;
	int func_idx = get_parse_func_num(name);

	if (func_idx < 0) {
		pr_err("get parse function failed, ret[%d]!\n", func_idx);
		return -1;
	}
	functionMap[func_idx].head_offset = g_sensor_dts_addr_offset;
	enum sensor_index idx = functionMap[func_idx].index;
	unsigned long size = functionMap[func_idx].size;

	add_head_info(sensor_dts, parent, idx);
	while (1) {
		node = of_get_next_available_child(parent, node);
		if (node == NULL) {
			pr_info("l%d, this is last node\n", __LINE__);
			break;
		}
		functionMap[func_idx].parse_function(node, sensor_dts, idx, size);
	}
	if (ret >= 0)
		ret = 0;

	return ret;
}

static int parse_sensor_dts(void)
{
	int ret = 0;
	struct sh_app_dts *sensor_dts = shub_get_app_dts();
	struct device_node *root = NULL;
	struct device_node *sensor_node = NULL;
	struct device_node *node = NULL;
	int sensor_num = sizeof(functionMap) / sizeof(struct parse_func_map);

	g_sensor_dts_addr_offset += sizeof(struct sh_app_dts);

	pr_info("sensor_dts %llx %llx!\n", (uint64_t)sensor_dts, g_sensor_dts_addr_offset);
	pr_info("begin parse sensor info\n");
	root = of_find_node_by_name(NULL, "sensorhub");
	if (!root) {
		ret = -EOPNOTSUPP;
		pr_err("sensorhub root node is null!\n");
		goto _err_node;
	}

	if (!of_device_is_available(root)) {
		pr_err("%s,status property is not okay\n", __func__);
		ret = -EOPNOTSUPP;
		goto _err_node;
	}

	sensor_node = of_find_node_by_name(root, "sensordriver");
	if (!sensor_node) {
		ret = -EOPNOTSUPP;
		pr_err("sensordrvier is null!\n");
		goto _err_node;
	}

	if (!of_device_is_available(sensor_node)) {
		pr_err("%s,status property is not okay\n", __func__);
		ret = -EOPNOTSUPP;
		goto _err_node;
	}
	pr_info("support %d sensors!\n", sensor_num);
	for (int i = 0; i < sensor_num; i++) {
		node = of_find_node_by_name(sensor_node, functionMap[i].name);
		if (!node) {
			pr_info("l%d, no %s node\n", __LINE__, functionMap[i].name);
			continue;
		}

		if (!of_device_is_available(node)) {
			pr_err("%s,status property is not okay\n", __func__);
			continue;
		}
		ret = parse_sensor_info(node, sensor_dts, functionMap[i].name);
		if (ret < 0) {
			pr_err("parse sensor %s info failed!\n", functionMap[i].name);
			continue;
		}
	}
	add_parse_end_info(sensor_dts);

	ret = dl_ipc_register(sensor_dts);
	if (ret) {
		dl_ipc_unregister();
		return ret;
	}

_err_node:
	return ret;
}

static int parse_virtualsensor_dts(void)
{
	int ret = 0;
	struct sh_app_dts *sensor_dts = shub_get_app_dts();
	struct device_node *root = NULL;
	struct device_node *virtualsensor_node = NULL;

	memset_io(sensor_dts->virtualsensor_info.excluded_types, 0, sizeof(sensor_dts->virtualsensor_info.excluded_types));
	root = of_find_node_by_name(NULL, "sensorhub");
	if (!root) {
		ret = -EOPNOTSUPP;
		pr_err("sensorhub root node is null!\n");
		goto _err_node;
	}

	if (!of_device_is_available(root)) {
		pr_err("%s,status property is not okay\n", __func__);
		ret = -EOPNOTSUPP;
		goto _err_node;
	}

	virtualsensor_node = of_find_node_by_name(root, "virtualsensor");
	if (!virtualsensor_node) {
		ret = -EOPNOTSUPP;
		pr_err("virtualsensor is null!\n");
		goto _err_node;
	}

	if (!of_device_is_available(virtualsensor_node)) {
		pr_err("%s,status property is not okay\n", __func__);
		goto _err_node;
	}

	int num = 0;

	num = of_property_count_elems_of_size(virtualsensor_node, "excluded_types", sizeof(u32));
	if (num > 0 && num <= SH_EXCLUDED_TYPE_NUM) {
		uint32_t *excluded_types = kmalloc(sizeof(uint32_t) * num, GFP_KERNEL);

		if (!excluded_types) {
			ret = -ENOMEM;
			goto _err_node;
		}
		ret = of_property_read_u32_array(virtualsensor_node, "excluded_types", excluded_types, num);
		if (ret < 0) {
			pr_err("of_property_read_u32_array failed!\n");
			kfree(excluded_types);
			goto _err_node;
		}
		for (int i = 0; i < num; i++) {
			writel(excluded_types[i], &sensor_dts->virtualsensor_info.excluded_types[i]);
			pr_info("excluded_types %d!\n", excluded_types[i]);
		}
		kfree(excluded_types);
	} else {
		pr_err("excluded_types num(%d) is invalid!\n", num);
		ret = -1;
	}

_err_node:
	return ret;
}

static int shub_sensor_init(void)
{
	int ret = 0;

	g_sensor_dts_addr_offset = 0;
	ret = parse_sensor_dts();
	if (ret < 0) {
		pr_err("parse_sensor_dts fail,ret=%d!\n", ret);
		return ret;
	}

	ret = parse_virtualsensor_dts();
	if (ret < 0) {
		pr_err("parse_virtualsensor_dts fail,ret=%d!\n", ret);
		return ret;
	}

	pr_info("parse shub_sensor dts done!\n");

	return ret;
}

static void shub_sensor_exit(void)
{
	pr_info("shub_sensor exit\n");
	dl_ipc_unregister();
}

module_init(shub_sensor_init);
module_exit(shub_sensor_exit);
MODULE_LICENSE("Dual BSD/GPL");
MODULE_SOFTDEP("post: shub_boot");
