// SPDX-License-Identifier: GPL-2.0
/* aw85xxx_monitor.c
 *
 * Copyright (c) 2025 AWINIC Technology CO., LTD
 *
 * Author: Bruce zhao <zhaolei@awinic.com>
 *
 * This program is free software; you can redistribute  it and/or modify it
 * under  the terms of  the GNU General  Public License as published by the
 * Free Software Foundation;  either version 2 of the  License, or (at your
 * option) any later version.
 */
#include <linux/module.h>
#include <linux/i2c.h>
#include <sound/core.h>
#include <sound/pcm.h>
#include <sound/pcm_params.h>
#include <sound/soc.h>
#include <linux/of_gpio.h>
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/firmware.h>
#include <linux/of.h>
#include <linux/version.h>
#include <linux/input.h>
#include <linux/timer.h>
#include <linux/hrtimer.h>
#include <linux/power_supply.h>
#include "aw85xxx_monitor.h"
#include "aw85xxx_log.h"
#include "aw85xxx_device.h"
#include "aw85xxx.h"
#include "aw85xxx_monitor.h"

static int monitor_capacity_flag = 0;
static int aw_monitor_get_battery_state(struct aw_device *aw_dev,
			int *data, int data_type)
{
	char name[] = "battery";
	int ret = -1;
	union power_supply_propval prop = { 0 };
	struct power_supply *psy = NULL;

	psy = power_supply_get_by_name(name);
	if (psy) {
		ret = power_supply_get_property(psy, data_type, &prop);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "get data failed");
			return -EINVAL;
		}
		*data = prop.intval;
		aw_dev_dbg(aw_dev->dev, "get system data: %d", *data);
	} else {
		aw_dev_err(aw_dev->dev, "no struct power supply name : %s", name);
		return -EINVAL;
	}

	return 0;
}

static int aw_monitor_get_chip_temperature(struct aw_device *aw_dev, int *temp)
{
	int ret = -1;
	uint16_t reg_val = 0;
	uint16_t local_temp = 0;
	int temp_reg = 0;
	struct aw_temperature_desc *desc = &aw_dev->monitor_desc.temp_desc;

	ret = aw_dev->ops.aw_reg_read(aw_dev, desc->reg, &reg_val);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "get temperature failed!");
		return ret;
	}

	local_temp = reg_val;
	aw_dev_info(aw_dev->dev, "chip temperature = 0x%x", local_temp);

	local_temp = local_temp & desc->neg_mask;
	if (local_temp & (~desc->sign_mask)) {
		temp_reg = (1023 - local_temp) * (-1);
		*temp = ((int)temp_reg / 2) - 15;
	} else {
		*temp = ((int) local_temp / 2) - 15;
	}

	aw_dev_info(aw_dev->dev, "chip temperature = %d", *temp);
	return 0;
}

static int aw_monitor_get_chip_voltage(struct aw_device *aw_dev,
			unsigned int *vol)
{
	int ret = -1;
	uint16_t local_vol = 0;
	struct aw_voltage_desc *desc = &aw_dev->monitor_desc.voltage_desc;

	ret = aw_dev->ops.aw_reg_read(aw_dev, desc->reg, (uint16_t *)vol);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read voltage failed!");
		return ret;
	}

	if (desc->int_bit == 0) {
		aw_dev_err(aw_dev->dev, "desc->int_bit:%d unsupported", desc->int_bit);
		return -EINVAL;
	}

	local_vol = *vol;
	aw_dev_info(aw_dev->dev, "chip voltage is 0x%x", local_vol);

	local_vol = local_vol | desc->mask;
	local_vol = ((*vol) * desc->vbat_range) / desc->int_bit;
	*vol = local_vol;

	aw_dev_info(aw_dev->dev, "chip voltage is %d", *vol);
	return 0;
}

static int aw_monitor_get_system_temperature(struct aw_device *aw_dev, int *temp)
{
	int ret = -1;
	int sys_temp = 0;

	ret = aw_monitor_get_battery_state(aw_dev, &sys_temp, POWER_SUPPLY_PROP_TEMP);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "get system temperature failed!");
		return ret;
	}

	*temp = sys_temp / 10;
	aw_dev_dbg(aw_dev->dev, "system temperature = %d", *temp);

	return ret;
}

static int aw_monitor_set_system_temperature(struct aw_device *aw_dev, int sys_temp)
{
	int ret = 0;
	struct aw_dsp_monitor_desc *dsp_monitor_desc = &aw_dev->monitor_desc.dsp_monitor_desc;

	ret = aw_dev->ops.aw_dsp_write(aw_dev, dsp_monitor_desc->ex_temp_reg,
				sys_temp, dsp_monitor_desc->ex_temp_reg_type);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "set system temperature failed!");
	}

	return ret;
}
#ifdef AW_SYS_BATTERY_ST
static int aw_monitor_get_system_voltage(struct aw_device *aw_dev, unsigned int *vol)
{
	int ret = -1;
	unsigned int sys_vol = 0;

	ret = aw_monitor_get_battery_state(aw_dev, &sys_vol, POWER_SUPPLY_PROP_VOLTAGE_NOW);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "get system voltage failed!");
		return ret;
	}

	*vol = sys_vol / 1000;
	aw_dev_dbg(aw_dev->dev, "system voltage = %d", *vol);

	return ret;
}

static int aw_monitor_get_system_capacity(struct aw_device *aw_dev, unsigned int *vol)
{
	int ret = 0;
	unsigned int sys_vol = 0;

	ret = aw_monitor_get_battery_state(aw_dev, &sys_vol, POWER_SUPPLY_PROP_CAPACITY);
	if (ret < 0)
		return ret;

	*vol = sys_vol * 10;
	aw_dev_dbg(aw_dev->dev, "system capacity: %d", *vol);

	return ret;
}
#endif

static int aw_monitor_get_temperature(struct aw_device *aw_dev, int *temp)
{
#ifdef AW_SYS_BATTERY_ST
	return aw_monitor_get_system_temperature(aw_dev, temp);
#else
	return aw_monitor_get_chip_temperature(aw_dev, temp);
#endif
}

static int aw_monitor_get_voltage(struct aw_device *aw_dev, unsigned int *vol)
{
#ifdef AW_SYS_BATTERY_ST
if(monitor_capacity_flag == 0)
	return aw_monitor_get_system_voltage(aw_dev, vol);
else
	return aw_monitor_get_system_capacity(aw_dev, vol);
#else
	return aw_monitor_get_chip_voltage(aw_dev, vol);
#endif
}


static int aw_monitor_get_temp_and_vol(struct aw_device *aw_dev)
{
	struct aw_monitor_desc *monitor = &aw_dev->monitor_desc;
	unsigned int voltage = 0;
	int current_temp = 0;
	int ret = -1;

#ifdef AW_DEBUG
	if (monitor->test_vol == 0) {
		ret = aw_monitor_get_voltage(aw_dev, &voltage);
		if (ret < 0)
			return ret;
	} else {
		voltage = monitor->test_vol;
	}

	if (monitor->test_temp == 0) {
		ret = aw_monitor_get_temperature(aw_dev, &current_temp);
		if (ret < 0)
			return ret;
	} else {
		current_temp = monitor->test_temp;
	}
#else
	ret = aw_monitor_get_voltage(aw_dev, &voltage);
	if (ret < 0)
		return ret;

	ret = aw_monitor_get_temperature(aw_dev, &current_temp);
	if (ret < 0)
		return ret;
#endif

	monitor->vol_trace.sum_val += voltage;
	monitor->temp_trace.sum_val += current_temp;
	monitor->samp_count++;

	return 0;
}

static int aw_monitor_first_get_data_form_table(struct aw_device *aw_dev,
	struct aw_table_info table_info, struct aw_monitor_trace *data_trace)
{
	int i = 0;

	if (table_info.aw_table == NULL) {
		aw_dev_err(aw_dev->dev, "table_info.aw_table is null");
		return -EINVAL;
	}

	for (i = 0; i < table_info.table_num; i++) {
		if (data_trace->sum_val >= table_info.aw_table[i].min_val) {
			memcpy(&data_trace->aw_table, &table_info.aw_table[i],
					sizeof(struct aw_table));
			break;
		}
	}

	return 0;
}

static int aw_monitor_trace_data_from_table(struct aw_device *aw_dev,
	struct aw_table_info table_info, struct aw_monitor_trace *data_trace)
{
	int i = 0;

	if (table_info.aw_table == NULL) {
		aw_dev_err(aw_dev->dev, "table_info.aw_table is null");
		return -EINVAL;
	}

	for (i = 0; i < table_info.table_num; i++) {
		if (data_trace->sum_val >= table_info.aw_table[i].min_val &&
			data_trace->sum_val <= table_info.aw_table[i].max_val) {
			memcpy(&data_trace->aw_table, &table_info.aw_table[i],
					sizeof(struct aw_table));
			break;
		}
	}

	return 0;
}

static int aw_monitor_get_data_from_table(struct aw_device *aw_dev,
		struct aw_table_info table_info,
		struct aw_monitor_trace *data_trace,
		uint32_t aplha)
{
	struct aw_monitor_desc *monitor = &aw_dev->monitor_desc;

	if (monitor->first_entry == AW_FIRST_ENTRY) {
		return aw_monitor_first_get_data_form_table(aw_dev,
					table_info, data_trace);
	} else {
		if (monitor->samp_count == 0) {
			aw_dev_err(aw_dev->dev, "monitor->samp_count:%d unsupported", monitor->samp_count);
			return -EINVAL;
		}

		data_trace->sum_val = data_trace->sum_val / monitor->samp_count;
		data_trace->sum_val = ((int32_t)aplha * data_trace->sum_val +
						(1000 - (int32_t)aplha) * data_trace->pre_val) / 1000;
		return aw_monitor_trace_data_from_table(aw_dev,
					table_info, data_trace);
	}

	return 0;
}

static int aw_monitor_get_data(struct aw_device *aw_dev)
{
	struct aw_monitor_desc *monitor = &aw_dev->monitor_desc;
	struct aw_monitor_cfg *monitor_cfg = &monitor->monitor_cfg;
	struct aw_monitor_trace *vol_trace = &monitor->vol_trace;
	struct aw_monitor_trace *temp_trace = &monitor->temp_trace;
	int ret = -1;

	if (monitor_cfg->vol_switch) {
		ret = aw_monitor_get_data_from_table(aw_dev,
							monitor_cfg->vol_info, vol_trace,
							monitor_cfg->vol_aplha);
		if (ret < 0)
			return ret;
	} else {
		vol_trace->aw_table.ipeak = IPEAK_NONE;
		vol_trace->aw_table.gain = GAIN_NONE;
		vol_trace->aw_table.vmax = VMAX_NONE;
	}

	if (monitor_cfg->temp_switch) {
		ret = aw_monitor_get_data_from_table(aw_dev,
							monitor_cfg->temp_info, temp_trace,
							monitor_cfg->temp_aplha);
		if (ret < 0)
			return ret;
	} else {
		temp_trace->aw_table.ipeak = IPEAK_NONE;
		temp_trace->aw_table.gain = GAIN_NONE;
		temp_trace->aw_table.vmax = VMAX_NONE;
	}

	aw_dev_dbg(aw_dev->dev,
		"filter_vol:%d, vol: ipeak = 0x%x, gain = 0x%x, vmax = 0x%x",
		monitor->vol_trace.sum_val, vol_trace->aw_table.ipeak,
		vol_trace->aw_table.gain, vol_trace->aw_table.vmax);

	aw_dev_dbg(aw_dev->dev,
		"filter_temp:%d, temp: ipeak = 0x%x, gain = 0x%x, vmax = 0x%x",
		monitor->temp_trace.sum_val, temp_trace->aw_table.ipeak,
		temp_trace->aw_table.gain, temp_trace->aw_table.vmax);

	return 0;
}

static void aw_monitor_get_cfg(struct aw_device *aw_dev,
	struct aw_table *set_table)
{
	struct aw_monitor_desc *monitor = &aw_dev->monitor_desc;
	struct aw_table *temp_data = &monitor->temp_trace.aw_table;
	struct aw_table *vol_data = &monitor->vol_trace.aw_table;

	if (temp_data->ipeak == IPEAK_NONE && vol_data->ipeak == IPEAK_NONE) {
		memcpy(set_table, temp_data, sizeof(struct aw_table));
	} else if (temp_data->ipeak == IPEAK_NONE) {
		memcpy(set_table, vol_data, sizeof(struct aw_table));
	} else if (vol_data->ipeak == IPEAK_NONE) {
		memcpy(set_table, temp_data, sizeof(struct aw_table));
	} else {
		if (monitor->monitor_cfg.logic_switch == AW_MON_LOGIC_OR) {
			set_table->ipeak = (temp_data->ipeak < vol_data->ipeak ?
							temp_data->ipeak : vol_data->ipeak);
			set_table->gain = (temp_data->gain < vol_data->gain ?
							vol_data->gain : temp_data->gain);
			set_table->vmax = (temp_data->vmax < vol_data->vmax ?
							vol_data->vmax : temp_data->vmax);
		} else {
			set_table->ipeak = (temp_data->ipeak < vol_data->ipeak ?
							vol_data->ipeak : temp_data->ipeak);
			set_table->gain = (temp_data->gain < vol_data->gain ?
							temp_data->gain : vol_data->gain);
			set_table->vmax = (temp_data->vmax < vol_data->vmax ?
							temp_data->vmax : vol_data->vmax);
		}
	}
}

static void aw_monitor_set_gain(struct aw_device *aw_dev, uint16_t gain)
{
	uint32_t monitor_vol = 0;
	uint32_t compared_vol = 0;
	int ret = -1;
	struct aw_monitor_cfg *monitor_cfg = &aw_dev->monitor_desc.monitor_cfg;
	struct aw_volume_desc *vol_desc = &aw_dev->volume_desc;

	if (gain == GAIN_NONE || (!monitor_cfg->gain_switch))
		return;

	monitor_vol = aw_dev->ops.aw_reg_val_to_db(gain);
	vol_desc->monitor_val = monitor_vol;

	/*get smaller dB*/
	compared_vol = AW_GET_MAX_VALUE(vol_desc->ctl_val,
		vol_desc->monitor_val);

	ret = aw85xxx_device_params(aw_dev, AW_DEV_VOLUME_PARAMS,
				(void *)&compared_vol, sizeof(compared_vol), AW_SET_DEV_PARAMS);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "write_params failed");
		return;
	}
	aw_dev_info(aw_dev->dev, "set gain: 0x%x", compared_vol);
}

static void aw_monitor_set_vmax(struct aw_device *aw_dev,
	uint32_t vmax)
{
	struct aw_monitor_cfg *monitor_cfg = &aw_dev->monitor_desc.monitor_cfg;
	struct aw_vmax_desc *desc = &aw_dev->monitor_desc.vmax_desc;
	uint16_t vmax_set = 0;
	int ret = -1;

	if ((vmax == VMAX_NONE) || (!monitor_cfg->vmax_switch))
		return;

	if ((vmax == aw_dev->monitor_desc.pre_vmax) &&
		(aw_dev->monitor_desc.first_entry != AW_FIRST_ENTRY)) {
		aw_dev_dbg(aw_dev->dev, "vmax = 0x%x, no change", vmax);
	}

	aw_dev->monitor_desc.pre_vmax = vmax;

	vmax_set = (uint16_t)((int16_t)vmax +
	(int16_t)desc->init_vmax);

	ret = aw_dev->ops.aw_dsp_write(aw_dev,
		desc->dsp_reg, vmax_set, desc->data_type);
	if (ret < 0)
		return;

	aw_dev_info(aw_dev->dev, "get monitor vmax = 0x%x, set vmax = 0x%x",
		vmax, vmax_set);

	return;
}

static int aw_monitor_work(struct aw_device *aw_dev)
{
	struct aw_monitor_desc *monitor = &aw_dev->monitor_desc;
	struct aw_monitor_cfg *monitor_cfg = &monitor->monitor_cfg;
	struct aw_table set_table;
	int ret = -1;

	if (aw85xxx_cali_get_cali_status(&aw_dev->cali_desc)) {
		aw_dev_info(aw_dev->dev, "done nothing during calibration");
		return 0;
	}

	ret = aw_monitor_get_temp_and_vol(aw_dev);
	if (ret < 0)
		return ret;

	if (monitor->samp_count < monitor_cfg->monitor_count &&
		(monitor->first_entry == AW_NOT_FIRST_ENTRY))
		return 0;

	ret = aw_monitor_get_data(aw_dev);
	if (ret < 0)
		return ret;

	aw_monitor_get_cfg(aw_dev, &set_table);

	aw_dev_dbg(aw_dev->dev,
		"set_ipeak = 0x%x, set_gain = 0x%x, set_vmax = 0x%x",
		set_table.ipeak, set_table.gain, set_table.vmax);

	aw_monitor_set_gain(aw_dev, set_table.gain);
	if(aw_dev->dsp_enabled){
		aw_monitor_set_vmax(aw_dev, set_table.vmax);
	}
/*	aw_monitor_set_ipeak(aw_dev, set_table.ipeak);

	aw_monitor_set_gain(aw_dev, set_table.gain);

	aw_monitor_set_vmax(aw_dev, set_table.vmax);

	aw_monitor_check_sysint(aw_dev);
*/
	monitor->samp_count = 0;
	monitor->temp_trace.pre_val = monitor->temp_trace.sum_val;
	monitor->temp_trace.sum_val = 0;

	monitor->vol_trace.pre_val = monitor->vol_trace.sum_val;
	monitor->vol_trace.sum_val = 0;

	if (monitor->first_entry == AW_FIRST_ENTRY)
		monitor->first_entry = AW_NOT_FIRST_ENTRY;

	return 0;
}
static void aw_sw_monitor_work_func(struct work_struct *work)
{
	uint32_t hmute_st = 0;
	int ret = -1;
	struct aw_device *aw_dev  = container_of(work,
		struct aw_device, monitor_desc.delay_work.work);
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;
	struct device *dev = aw85xxx->dev;
	struct aw_monitor_cfg *monitor_cfg = &aw_dev->monitor_desc.monitor_cfg;
	struct aw_monitor_desc *monitor = &aw_dev->monitor_desc;

	aw_dev_dbg(aw_dev->dev, "scene_mode %d,monitor_status:%d, monitor_switch:%d",
		aw_dev->cur_prof, monitor_cfg->monitor_status,
		monitor_cfg->monitor_switch);

	pm_stay_awake(dev);


	if ((monitor_cfg->monitor_status == AW_MON_CFG_OK) &&
		monitor_cfg->monitor_switch) {

		ret = aw85xxx_device_params(aw_dev, AW_DEV_HMUTE_PARAMS,
			(void *)&hmute_st, sizeof(hmute_st), AW_GET_DEV_PARAMS);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "get_hmute_status failed");
			return;
		}
		if (hmute_st == AW_DEV_HMUTE_DISABLE) {
			aw_monitor_work(aw_dev);
			queue_delayed_work(aw85xxx->work_queue,
				&monitor->delay_work,
				msecs_to_jiffies(monitor_cfg->monitor_time));
		}

	}
	pm_relax(dev);
}

static int aw_dsp_monitor_work(struct aw_device *aw_dev)
{
	int32_t sys_temp = 0;

	aw_monitor_get_system_temperature(aw_dev, &sys_temp);
	aw_monitor_set_system_temperature(aw_dev, sys_temp);

	return 0;
}

static void aw_dsp_monitor_work_func(struct work_struct *work)
{
	struct aw_device *aw_dev  = container_of(work, struct aw_device, monitor_desc.monitor_work.work);
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;
	struct aw_monitor_desc *monitor = &aw_dev->monitor_desc;

	aw_dsp_monitor_work(aw_dev);
	queue_delayed_work(
		aw85xxx->work_queue, &monitor->monitor_work, msecs_to_jiffies(monitor->dsp_monitor_desc.delay));
}

static int aw_monitor_check_dsp_monitor(struct aw_monitor_desc *monitor_desc)
{
	int ret = -1;
	uint32_t temp_reg_value = 0;
	uint32_t volt_reg_value = 0;
	uint32_t dsp_volt_en = 0;
	uint32_t dsp_temp_en = 0;
	struct aw_device *aw_dev = container_of(monitor_desc, struct aw_device, monitor_desc);
	struct aw_dsp_monitor_desc *desc = &monitor_desc->dsp_monitor_desc;

	if ((desc->temp_reg == AW_REG_NONE) || (desc->volt_reg == AW_REG_NONE))
		goto EXIT;

	ret = aw_dev->ops.aw_dsp_read(aw_dev, desc->temp_reg, &temp_reg_value, desc->temp_reg_type);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read 0x%04x failed", desc->temp_reg);
		goto EXIT;
	}

	ret = aw_dev->ops.aw_dsp_read(aw_dev, desc->volt_reg, &volt_reg_value, desc->volt_reg_type);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read 0x%04x failed", desc->volt_reg);
		goto EXIT;
	}

	dsp_temp_en = temp_reg_value & (~desc->temp_en_mask);
	dsp_volt_en = volt_reg_value & (~desc->volt_en_mask);
	if (!dsp_temp_en && !dsp_volt_en)
		goto EXIT;

	desc->ex_temp_enabled = temp_reg_value & (~desc->ex_temp_en_mask);
	ret = 0;

EXIT:
	return ret;
}

static int aw_monitor_check_hw_monitor(struct aw_monitor_desc *monitor_desc)
{
	int ret = -1;
	uint16_t reg_data = 0;
	struct aw_device *aw_dev = container_of(monitor_desc, struct aw_device, monitor_desc);
	struct aw_hw_monitor_desc *desc = &monitor_desc->hw_monitor_desc;

	if (desc->reg == AW_REG_NONE)
		goto EXIT;

	ret = aw_dev->ops.aw_reg_read(aw_dev, desc->reg, &reg_data);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read 0x%02x failed", desc->reg);
		goto EXIT;
	}

	if ((reg_data & (~desc->bop_mask)) &&
		((reg_data & (~desc->vol_mask)) || (reg_data & (~desc->ipeak_mask))))
		ret = 0;

EXIT:
	return ret;
}

static void aw85xxx_check_monitor_type(struct aw_monitor_desc *monitor_desc)
{
	int ret = 0;
	struct aw_device *aw_dev = container_of(monitor_desc, struct aw_device, monitor_desc);

	ret = aw_monitor_check_hw_monitor(monitor_desc);
	if (ret == 0) {
		aw_dev_info(aw_dev->dev, "hw monitor valid");
	}

	ret = aw_monitor_check_dsp_monitor(monitor_desc);
	if (ret == 0) {
		aw_dev_info(aw_dev->dev, "dsp monitor valid");
		monitor_desc->type = AW_DSP_MONITOR;
		goto EXIT;
	}

	monitor_desc->type = AW_SW_MONITOR;
	aw_dev_info(aw_dev->dev, "sw monitor valid");

EXIT:
	return;
}

static void aw_dsp_monitor_start(struct aw_monitor_desc *monitor_desc)
{
	struct aw_device *aw_dev = container_of(monitor_desc, struct aw_device, monitor_desc);
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	if (!(monitor_desc->dsp_monitor_desc.ex_temp_enabled)) {
		aw_dev_dbg(aw_dev->dev, "Internal chip temperature used");
		goto EXIT;
	}

	queue_delayed_work(aw85xxx->work_queue, &monitor_desc->monitor_work, 0);

EXIT:
	return;
}

static void aw_sw_monitor_start(struct aw_monitor_desc *monitor_desc)
{
	struct aw_device *aw_dev = container_of(monitor_desc,
			struct aw_device, monitor_desc);
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	monitor_desc->first_entry = AW_FIRST_ENTRY;
	monitor_desc->samp_count = 0;
	monitor_desc->vol_trace.sum_val = 0;
	monitor_desc->temp_trace.sum_val = 0;
	monitor_capacity_flag = aw85xxx->monitor_capacity;
	queue_delayed_work(aw85xxx->work_queue,
				&monitor_desc->delay_work, 0);
}

void aw85xxx_monitor_start(struct aw_monitor_desc *monitor_desc)
{
	struct aw_device *aw_dev = container_of(monitor_desc, struct aw_device, monitor_desc);

	aw_dev_info(aw_dev->dev, "enter");

	aw85xxx_check_monitor_type(monitor_desc);

	monitor_desc->mon_start_flag = true;
	switch (monitor_desc->type) {
	case AW_DSP_MONITOR:
		aw_dev_info(aw_dev->dev, "dsp monitor enabled");
		aw_dsp_monitor_start(monitor_desc);
		break;

	case AW_SW_MONITOR:
		aw_dev_info(aw_dev->dev, "sortware monitor enabled");
		aw_sw_monitor_start(monitor_desc);
		break;

	default:
		aw_dev_err(aw_dev->dev, "invalid monitor type: %d", monitor_desc->type);
		break;
	}
}

void aw_monitor_set_init_vmax(struct aw_monitor_desc *monitor_desc)
{
	int ret = -1;
	struct aw_vmax_desc *desc = &monitor_desc->vmax_desc;
	struct aw_device *aw_dev = container_of(monitor_desc,
			struct aw_device, monitor_desc);

	ret = aw_dev->ops.aw_dsp_write(aw_dev, desc->dsp_reg, desc->init_vmax, desc->data_type);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "set vmax failed");
		return;
	}
	aw_dev_info(aw_dev->dev, "set_init_vmax 0x%x",desc->init_vmax);
}

void aw_monitor_get_init_vmax(struct aw_monitor_desc *monitor_desc)
{
	int ret = -1;
	unsigned int vmax = 0;
	struct aw_vmax_desc *desc = &monitor_desc->vmax_desc;
	struct aw_device *aw_dev = container_of(monitor_desc,
			struct aw_device, monitor_desc);

	ret = aw_dev->ops.aw_dsp_read(aw_dev, desc->dsp_reg, &vmax, desc->data_type);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "get vmax failed");
		return;
	}

	desc->init_vmax = vmax;
	aw_dev_info(aw_dev->dev, "get init vmax:0x%x",
			desc->init_vmax);
}

int aw85xxx_monitor_stop(struct aw_monitor_desc *monitor_desc)
{
	struct aw_device *aw_dev = container_of(monitor_desc, struct aw_device, monitor_desc);

	aw_dev_info(aw_dev->dev, "enter");

	monitor_desc->mon_start_flag = false;
	aw_dev->volume_desc.monitor_val = 0;
	cancel_delayed_work_sync(&monitor_desc->delay_work);
	cancel_delayed_work_sync(&monitor_desc->monitor_work);

	return 0;
}

/*****************************************************
 * load monitor config
 *****************************************************/
static int aw_monitor_param_check_sum(struct aw_device *aw_dev,
		uint8_t *data, uint32_t data_len)
{
	int i = 0, check_sum = 0;
	struct aw_monitor_hdr_v_0_1_1 *monitor_hdr =
				(struct aw_monitor_hdr_v_0_1_1 *)data;

	if (data_len < sizeof(struct aw_monitor_hdr_v_0_1_1)) {
		aw_dev_err(aw_dev->dev,
			"data size smaller than hdr , please check monitor bin");
		return -ENOMEM;
	}

	for (i = 4 ; i < data_len; i++)
		check_sum += (uint8_t)data[i];

	if (monitor_hdr->check_sum != check_sum) {
		aw_dev_err(aw_dev->dev,
			"check_sum[%d] is not equal to actual check_sum[%d]",
		monitor_hdr->check_sum, check_sum);
		return -ENOMEM;
	}

	return 0;
}

static void aw_monitor_write_data_to_table(struct aw_device *aw_dev,
			struct aw_table_info *table_info, const char *offset_ptr)
{
	int i = 0;
	int table_size = AW_TABLE_SIZE;

	for (i = 0; i < (int)(table_info->table_num * table_size); i += table_size) {
		table_info->aw_table[i / AW_TABLE_SIZE].min_val =
			AW_GET_16_DATA(offset_ptr[1 + i], offset_ptr[i]);
		table_info->aw_table[i / AW_TABLE_SIZE].max_val =
			AW_GET_16_DATA(offset_ptr[3 + i], offset_ptr[2 + i]);
		table_info->aw_table[i / AW_TABLE_SIZE].ipeak =
			AW_GET_16_DATA(offset_ptr[5 + i], offset_ptr[4 + i]);
		table_info->aw_table[i / AW_TABLE_SIZE].gain =
			AW_GET_16_DATA(offset_ptr[7 + i], offset_ptr[6 + i]);
		table_info->aw_table[i / AW_TABLE_SIZE].vmax =
			AW_GET_32_DATA(offset_ptr[11 + i], offset_ptr[10 + i],
				offset_ptr[9 + i], offset_ptr[8 + i]);
	}

	for (i = 0; i < table_info->table_num; i++)
		aw_dev_info(aw_dev->dev,
			"min_val:%d, max_val:%d, ipeak:0x%x, gain:0x%x, vmax:0x%x",
			table_info->aw_table[i].min_val,
			table_info->aw_table[i].max_val,
			table_info->aw_table[i].ipeak,
			table_info->aw_table[i].gain,
			table_info->aw_table[i].vmax);
}

static int aw_monitor_parse_vol_data_v_0_1_1(struct aw_device *aw_dev, uint8_t *data)
{
	struct aw_monitor_hdr_v_0_1_1 *monitor_hdr =
			(struct aw_monitor_hdr_v_0_1_1 *)data;
	struct aw_table_info *vol_info =
			&aw_dev->monitor_desc.monitor_cfg.vol_info;

	aw_dev_info(aw_dev->dev, "===parse vol start ===");
	if (vol_info->aw_table != NULL) {
		devm_kfree(aw_dev->dev, vol_info->aw_table);
		vol_info->aw_table = NULL;
	}

	vol_info->aw_table = devm_kzalloc(aw_dev->dev,
				(monitor_hdr->vol_num * AW_TABLE_SIZE),
				GFP_KERNEL);
	if (vol_info->aw_table == NULL)
		return -ENOMEM;

	vol_info->table_num = monitor_hdr->vol_num;
	aw_monitor_write_data_to_table(aw_dev, vol_info,
				&data[monitor_hdr->vol_offset]);
	aw_dev_info(aw_dev->dev, "===parse vol end ===");
	return 0;
}

static int aw_monitor_parse_temp_data_v_0_1_1(struct aw_device *aw_dev, uint8_t *data)
{
	struct aw_monitor_hdr_v_0_1_1 *monitor_hdr =
			(struct aw_monitor_hdr_v_0_1_1 *)data;
	struct aw_table_info *temp_info =
			&aw_dev->monitor_desc.monitor_cfg.temp_info;

	aw_dev_info(aw_dev->dev, "===parse temp start ===");
	if (temp_info->aw_table != NULL) {
		devm_kfree(aw_dev->dev, temp_info->aw_table);
		temp_info->aw_table = NULL;
	}

	temp_info->aw_table = devm_kzalloc(aw_dev->dev,
				(monitor_hdr->temp_num * AW_TABLE_SIZE),
				GFP_KERNEL);
	if (temp_info->aw_table == NULL)
		return -ENOMEM;

	temp_info->table_num = monitor_hdr->temp_num;
	aw_monitor_write_data_to_table(aw_dev, temp_info,
				&data[monitor_hdr->temp_offset]);
	aw_dev_info(aw_dev->dev, "===parse temp end ===");
	return 0;
}

static void aw_monitor_parse_hdr_v_0_1_1(struct aw_device *aw_dev, uint8_t *data)
{
	struct aw_monitor_hdr_v_0_1_1 *monitor_hdr =
			(struct aw_monitor_hdr_v_0_1_1 *)data;
	struct aw_monitor_cfg *monitor_cfg = &aw_dev->monitor_desc.monitor_cfg;

	monitor_cfg->monitor_switch =
		(monitor_hdr->enable_flag >> MONITOR_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->monitor_time = monitor_hdr->monitor_time;
	monitor_cfg->monitor_count = monitor_hdr->monitor_count;
	monitor_cfg->ipeak_switch =
		(monitor_hdr->enable_flag >> MONITOR_IPEAK_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->logic_switch =
		(monitor_hdr->enable_flag >> MONITOR_LOGIC_BIT) & MONITOR_EN_MASK;
	monitor_cfg->gain_switch =
		(monitor_hdr->enable_flag >> MONITOR_GAIN_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->vmax_switch =
		(monitor_hdr->enable_flag >> MONITOR_VMAX_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->temp_switch =
		(monitor_hdr->enable_flag >> MONITOR_TEMP_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->temp_aplha = monitor_hdr->temp_aplha;
	monitor_cfg->vol_switch =
		(monitor_hdr->enable_flag >> MONITOR_VOL_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->vol_aplha = monitor_hdr->vol_aplha;

	aw_dev_info(aw_dev->dev, "chip name:%s", monitor_hdr->chip_type);
	aw_dev_info(aw_dev->dev, "ui ver:0x%x", monitor_hdr->ui_ver);

	aw_dev_info(aw_dev->dev,
		"monitor_switch:%d, monitor_time:%d (ms), monitor_count:%d",
		monitor_cfg->monitor_switch, monitor_cfg->monitor_time,
		monitor_cfg->monitor_count);

	aw_dev_info(aw_dev->dev,
		"logic_switch:%d, ipeak_switch:%d, gain_switch:%d, vmax_switch:%d",
		monitor_cfg->logic_switch, monitor_cfg->ipeak_switch,
		monitor_cfg->gain_switch, monitor_cfg->vmax_switch);

	aw_dev_info(aw_dev->dev,
		"temp_switch:%d, temp_aplha:%d, vol_switch:%d, vol_aplha:%d",
		monitor_cfg->temp_switch, monitor_cfg->temp_aplha,
		monitor_cfg->vol_switch, monitor_cfg->vol_aplha);
}

static int aw_monitor_check_fw_v_0_1_1(struct aw_device *aw_dev,
				uint8_t *data, uint32_t data_len)
{
	struct aw_monitor_hdr_v_0_1_1 *monitor_hdr =
					(struct aw_monitor_hdr_v_0_1_1 *)data;
	uint32_t temp_size = 0;
	uint32_t vol_size = 0;

	if (data_len < sizeof(struct aw_monitor_hdr_v_0_1_1)) {
		aw_dev_err(aw_dev->dev,
			"params size[%d] < struct aw_monitor_hdr size[%d]!",
			data_len, (int)sizeof(struct aw_monitor_hdr_v_0_1_1));
		return -ENOMEM;
	}

	if (monitor_hdr->temp_offset > data_len) {
		aw_dev_err(aw_dev->dev, "temp_offset[%d] overflow file size[%d]!",
			monitor_hdr->temp_offset, data_len);
		return -ENOMEM;
	}

	if (monitor_hdr->vol_offset > data_len) {
		aw_dev_err(aw_dev->dev, "vol_offset[%d] overflow file size[%d]!",
			monitor_hdr->vol_offset, data_len);
		return -ENOMEM;
	}

	temp_size = (uint32_t)(monitor_hdr->temp_num * monitor_hdr->single_temp_size);
	if (temp_size > data_len) {
		aw_dev_err(aw_dev->dev, "temp_size:[%d] overflow file size[%d]!",
			temp_size, data_len);
		return -ENOMEM;
	}

	vol_size = (uint32_t)(monitor_hdr->vol_num * monitor_hdr->single_vol_size);
	if (vol_size > data_len) {
		aw_dev_err(aw_dev->dev, "vol_size:[%d] overflow file size[%d]!",
			vol_size, data_len);
		return -ENOMEM;
	}

	return 0;
}

static int aw_monitor_check_fw_v_0_1_2(struct aw_device *aw_dev,
	uint8_t *data, uint32_t data_len)
{
	struct aw_monitor_hdr_v_0_1_2 *monitor_hdr =
					(struct aw_monitor_hdr_v_0_1_2 *)data;
	int temp_size, vol_size;

	if (data_len < sizeof(struct aw_monitor_hdr_v_0_1_2)) {
		aw_dev_err(aw_dev->dev, "params size[%d] < struct aw_monitor_hdr size[%d]!",
				data_len, (int)sizeof(struct aw_monitor_hdr_v_0_1_2));
		return -ENOMEM;
	}

	if (monitor_hdr->temp_offset > data_len) {
		aw_dev_err(aw_dev->dev, "temp_offset[%d] overflow file size[%d]!",
			monitor_hdr->temp_offset, data_len);
		return -ENOMEM;
	}

	if (monitor_hdr->vol_offset > data_len) {
		aw_dev_err(aw_dev->dev, "vol_offset[%d] overflow file size[%d]!",
			monitor_hdr->vol_offset, data_len);
		return -ENOMEM;
	}

	temp_size = monitor_hdr->temp_num * monitor_hdr->single_temp_size;
	if (temp_size > data_len) {
		aw_dev_err(aw_dev->dev, "temp_size:[%d] overflow file size[%d]!",
			temp_size, data_len);
		return -ENOMEM;
	}

	vol_size = monitor_hdr->vol_num * monitor_hdr->single_vol_size;
	if (vol_size > data_len) {
		aw_dev_err(aw_dev->dev, "vol_size:[%d] overflow file size[%d]!",
			vol_size, data_len);
		return -ENOMEM;
	}

	return 0;
}

static void aw_monitor_parse_hdr_v_0_1_2(struct aw_device *aw_dev, uint8_t *data)
{
	struct aw_monitor_hdr_v_0_1_2 *monitor_hdr =
			(struct aw_monitor_hdr_v_0_1_2 *)data;
	struct aw_monitor_cfg *monitor_cfg = &aw_dev->monitor_desc.monitor_cfg;

	monitor_cfg->monitor_switch = (monitor_hdr->enable_flag >> MONITOR_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->monitor_time = monitor_hdr->monitor_time;
	monitor_cfg->monitor_count = monitor_hdr->monitor_count;
	monitor_cfg->ipeak_switch = (monitor_hdr->enable_flag >> MONITOR_IPEAK_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->logic_switch = (monitor_hdr->enable_flag >> MONITOR_LOGIC_BIT) & MONITOR_EN_MASK;
	monitor_cfg->gain_switch = (monitor_hdr->enable_flag >> MONITOR_GAIN_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->vmax_switch = (monitor_hdr->enable_flag >> MONITOR_VMAX_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->temp_switch = (monitor_hdr->enable_flag >> MONITOR_TEMP_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->temp_aplha = monitor_hdr->temp_aplha;
	monitor_cfg->vol_switch = (monitor_hdr->enable_flag >> MONITOR_VOL_EN_BIT) & MONITOR_EN_MASK;
	monitor_cfg->vol_aplha = monitor_hdr->vol_aplha;
	monitor_cfg->temp_source =
		(monitor_hdr->enable_flag >> MONITOR_TEMPERATURE_SOURCE_BIT) & MONITOR_EN_MASK;
	monitor_cfg->vol_source =
		(monitor_hdr->enable_flag >> MONITOR_VOLTAGE_SOURCE_BIT) & MONITOR_EN_MASK;
	monitor_cfg->vol_mode =
		(monitor_hdr->enable_flag >> MONITOR_VOLTAGE_MODE_BIT) & MONITOR_EN_MASK;

	aw_dev_info(aw_dev->dev, "chip name:%s",
		monitor_hdr->chip_type);
	aw_dev_info(aw_dev->dev, "ui ver:0x%x",
		monitor_hdr->ui_ver);

	aw_dev_info(aw_dev->dev, "voltage mode:%d, voltage source:%d , temperature source:%d",
		monitor_cfg->vol_mode, monitor_cfg->vol_source,
		monitor_cfg->temp_source);

	aw_dev_info(aw_dev->dev, "monitor_switch:%d, monitor_time:%d (ms), monitor_count:%d",
		monitor_cfg->monitor_switch, monitor_cfg->monitor_time,
		monitor_cfg->monitor_count);

	aw_dev_info(aw_dev->dev, "logic_switch:%d, ipeak_switch:%d, gain_switch:%d, vmax_switch:%d",
		monitor_cfg->logic_switch, monitor_cfg->ipeak_switch,
		monitor_cfg->gain_switch, monitor_cfg->vmax_switch);

	aw_dev_info(aw_dev->dev, "temp_switch:%d, temp_aplha:%d, vol_switch:%d, vol_aplha:%d",
		monitor_cfg->temp_switch, monitor_cfg->temp_aplha,
		monitor_cfg->vol_switch, monitor_cfg->vol_aplha);
}

static int aw_monitor_parse_temp_data_v_0_1_2(struct aw_device *aw_dev, uint8_t *data)
{
	struct aw_monitor_hdr_v_0_1_2 *monitor_hdr =
			(struct aw_monitor_hdr_v_0_1_2 *)data;
	struct aw_table_info *temp_info =
		&aw_dev->monitor_desc.monitor_cfg.temp_info;

	aw_dev_info(aw_dev->dev, "===parse temp start ===");

	if (temp_info->aw_table != NULL) {
		devm_kfree(aw_dev->dev, temp_info->aw_table);
		temp_info->aw_table = NULL;
	}

	temp_info->aw_table = devm_kzalloc(aw_dev->dev,
					(monitor_hdr->temp_num * AW_TABLE_SIZE),
					GFP_KERNEL);
	if (temp_info->aw_table == NULL)
		return -ENOMEM;

	temp_info->table_num = monitor_hdr->temp_num;
	aw_monitor_write_data_to_table(aw_dev, temp_info,
		&data[monitor_hdr->temp_offset]);
	aw_dev_info(aw_dev->dev, "===parse temp end ===");
	return 0;
}

static int aw_monitor_parse_vol_data_v_0_1_2(struct aw_device *aw_dev, uint8_t *data)
{
	struct aw_monitor_hdr_v_0_1_2 *monitor_hdr =
			(struct aw_monitor_hdr_v_0_1_2 *)data;
	struct aw_table_info *vol_info =
		&aw_dev->monitor_desc.monitor_cfg.vol_info;

	aw_dev_info(aw_dev->dev, "===parse vol start ===");
	if (vol_info->aw_table != NULL) {
		devm_kfree(aw_dev->dev, vol_info->aw_table);
		vol_info->aw_table = NULL;
	}

	vol_info->aw_table = devm_kzalloc(aw_dev->dev,
					(monitor_hdr->vol_num * AW_TABLE_SIZE),
					GFP_KERNEL);
	if (vol_info->aw_table == NULL)
		return -ENOMEM;

	vol_info->table_num = monitor_hdr->vol_num;
	aw_monitor_write_data_to_table(aw_dev, vol_info,
		&data[monitor_hdr->vol_offset]);
	aw_dev_info(aw_dev->dev, "===parse vol end ===");
	return 0;
}

static int aw_monitor_parse_data_v_0_1_1(struct aw_device *aw_dev,
			uint8_t *data, uint32_t data_len)
{
	int ret = -1;
	struct aw_monitor_cfg *monitor_cfg = &aw_dev->monitor_desc.monitor_cfg;

	ret = aw_monitor_check_fw_v_0_1_1(aw_dev, data, data_len);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "check monitor failed");
		return ret;
	}

	aw_monitor_parse_hdr_v_0_1_1(aw_dev, data);

	ret = aw_monitor_parse_temp_data_v_0_1_1(aw_dev, data);
	if (ret < 0)
		return ret;

	ret = aw_monitor_parse_vol_data_v_0_1_1(aw_dev, data);
	if (ret < 0) {
		if (monitor_cfg->temp_info.aw_table != NULL) {
			devm_kfree(aw_dev->dev, monitor_cfg->temp_info.aw_table);
					monitor_cfg->temp_info.aw_table = NULL;
					monitor_cfg->temp_info.table_num = 0;
		}
		return ret;
	}

	monitor_cfg->monitor_status = AW_MON_CFG_OK;
	return 0;
}

static int aw_monitor_parse_data_v_0_1_2(struct aw_device *aw_dev,
	uint8_t *data, uint32_t data_len)
{
	int ret;
	struct aw_monitor_cfg *monitor_cfg = &aw_dev->monitor_desc.monitor_cfg;

	ret = aw_monitor_check_fw_v_0_1_2(aw_dev, data, data_len);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "check monitor failed");
		return ret;
	}

	aw_monitor_parse_hdr_v_0_1_2(aw_dev, data);

	ret = aw_monitor_parse_temp_data_v_0_1_2(aw_dev, data);
	if (ret < 0)
		return ret;

	ret = aw_monitor_parse_vol_data_v_0_1_2(aw_dev, data);
	if (ret < 0) {
		if (monitor_cfg->temp_info.aw_table != NULL) {
			devm_kfree(aw_dev->dev, monitor_cfg->temp_info.aw_table);
			monitor_cfg->temp_info.aw_table = NULL;
			monitor_cfg->temp_info.table_num = 0;
		}
		return ret;
	}

	monitor_cfg->monitor_status = AW_MON_CFG_OK;
	return 0;
}
int aw85xxx_monitor_parse_fw(struct aw_monitor_desc *monitor_desc,
	uint8_t *data, uint32_t data_len)
{
	struct aw_monitor_hdr_v_0_1_1 *monitor_hdr = NULL;
	struct aw_device *aw_dev = NULL;
	int ret = -1;

	if (monitor_desc == NULL || data == NULL) {
		pr_err("monitor_desc or data is NULL");
		return -EINVAL;
	}

	monitor_hdr = (struct aw_monitor_hdr_v_0_1_1 *)data;
	aw_dev = container_of(monitor_desc,
	struct aw_device, monitor_desc);

	ret = aw_monitor_param_check_sum(aw_dev, data, data_len);
	if (ret < 0)
		return ret;

	switch (monitor_hdr->monitor_ver) {
	case AW_MONITOR_HDR_VER_0_1_1:
		return aw_monitor_parse_data_v_0_1_1(aw_dev, data, data_len);
	case AW_MONITOR_HDR_VER_0_1_2:
		return aw_monitor_parse_data_v_0_1_2(aw_dev, data, data_len);
	default:
		aw_dev_err(aw_dev->dev, "cfg version:0x%x unsupported",
				monitor_hdr->monitor_ver);
		return -EINVAL;
	}
}

static ssize_t monitor_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	uint32_t enable = 0;
	int ret = -1;

	if (count == 0)
		return 0;

	ret = kstrtouint(buf, 0, &enable);
	if (ret < 0)
		return ret;

	aw_dev_info(aw_dev->dev, "monitor enable set =%d", enable);

	if (aw_dev->monitor_desc.monitor_cfg.monitor_switch != enable) {
		aw_dev->monitor_desc.monitor_cfg.monitor_switch = enable;
		if (enable)
			aw85xxx_monitor_start(&aw_dev->monitor_desc);
	}

	return count;
}

static ssize_t monitor_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	ssize_t len = 0;

	len += snprintf(buf + len, PAGE_SIZE - len,
		"aw85xxx monitor_flag=%u\n", aw_dev->monitor_desc.monitor_cfg.monitor_switch);

	return len;
}

static DEVICE_ATTR_RW(monitor);

static struct attribute *aw_monitor_attr[] = {
	&dev_attr_monitor.attr,
	NULL
};

static struct attribute_group aw_monitor_attr_group = {
	.attrs = aw_monitor_attr,
};

static void aw_monitor_parse_dt(struct aw_device *aw_dev)
{
	int ret = -1;
	uint32_t monitor_delay = 0;
	struct device_node *np = aw_dev->dev->of_node;

	ret = of_property_read_u32(np, "dsp_monitor_delay", &monitor_delay);
	if (ret < 0) {
		aw_dev_info(aw_dev->dev,
			"read hw-monitor-delay failed, set deafult value:[%d]ms", aw_dev->monitor_desc.dsp_monitor_desc.delay);
	} else {
		aw_dev_info(aw_dev->dev, "parse hw-monitor-delay:[%d]", monitor_delay);
		aw_dev->monitor_desc.dsp_monitor_desc.delay = monitor_delay;
	}
}

void aw85xxx_monitor_init(struct aw_monitor_desc *monitor_desc)
{
	int ret = -1;
	struct aw_device *aw_dev = container_of(monitor_desc, struct aw_device, monitor_desc);

	aw_dev_info(aw_dev->dev, "enter");

	aw_monitor_parse_dt(aw_dev);

	INIT_DELAYED_WORK(&monitor_desc->delay_work, aw_sw_monitor_work_func);
	INIT_DELAYED_WORK(&monitor_desc->monitor_work, aw_dsp_monitor_work_func);

	ret = sysfs_create_group(&aw_dev->dev->kobj, &aw_monitor_attr_group);
	if (ret < 0)
		aw_dev_err(aw_dev->dev, "error creating sysfs attr files");
}

void aw85xxx_monitor_deinit(struct aw_monitor_desc *monitor_desc)
{
	struct aw_device *aw_dev = container_of(monitor_desc, struct aw_device, monitor_desc);

	aw85xxx_monitor_stop(monitor_desc);

	sysfs_remove_group(&aw_dev->dev->kobj, &aw_monitor_attr_group);
}
