// SPDX-License-Identifier: GPL-2.0
/* aw85xxx_device.c -- aw85xxx codec support
 *
 * Copyright (c) 2025 AWINIC Technology CO., LTD
 *
 * Author: Zhouhuidong <zhouhuidong@awinic.com>
 *
 * This program is free software; you can redistribute  it and/or modify it
 * under  the terms of  the GNU General  Public License as published by the
 * Free Software Foundation;  either version 2 of the  License, or (at your
 * option) any later version.
 */
#include <linux/delay.h>
#include <linux/list.h>
#include <linux/device.h>
#include <linux/of.h>
#include "aw85xxx_device.h"
#include "aw85xxx_log.h"
#include "aw85xxx_bin_parse.h"

static LIST_HEAD(g_dev_list);

static int aw_dev_reg_dump(struct aw_device *aw_dev)
{
	int reg_num = aw_dev->reg_max;
	uint16_t reg_val = 0;
	int i = 0;

	for (i = 0; i <= reg_num; i++) {
		aw_dev->ops.aw_reg_read(aw_dev, i, &reg_val);
		aw_dev_info(aw_dev->dev, "read: 0x%02x = 0x%04x", i, reg_val);
	}

	return 0;
}

static int aw_dev_sysst_check(struct aw_device *aw_dev, int flag)
{
	struct aw_sysst_desc *desc = &aw_dev->sysst_desc;
	uint16_t reg_val = 0;
	bool status = false;
	int ret = -1;

	ret = aw_dev->ops.aw_reg_read(aw_dev, desc->reg, &reg_val);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read sysst failed");
		return false;
	}

	switch (flag) {
		case AW_DEV_SYSST_PLL_CHECK: {
			/* pll check */
			if ((reg_val & desc->pll_check) == desc->pll_check) {
				status = true;
			} else {
				status = false;
				aw_dev_err(aw_dev->dev, "pll lock fail,reg_val:0x%04x", reg_val);
			}
		} break;
		case AW_DEV_SYSST_ST_CHECK: {
			/* st check */
			if ((reg_val & desc->st_check) == desc->st_check) {
				status = true;
			} else {
				status = false;
				aw_dev_err(aw_dev->dev, "st fail,reg_val:0x%04x", reg_val);
			}
		} break;
		case AW_DEV_SYSST_ANA_CHECK: {
			/* ana check */
			if ((reg_val & (~desc->ana_mask)) == desc->ana_check) {
				status = true;
			} else {
				status = false;
				aw_dev_err(aw_dev->dev, "ana check fail,reg_val:0x%04x", reg_val);
			}
		} break;
		default: {
			status = false;
			aw_dev_err(aw_dev->dev, "flag:%d unsupport", flag);
		} break;
	}

	return status;
}


static int aw_dev_syspll_check(struct aw_device *aw_dev)
{
	uint16_t i = 0;
	int ret = -1;

	for (i = 0; i < AW_DEV_CHECK_MAX; i++) {
		if (!aw_dev_sysst_check(aw_dev, AW_DEV_SYSST_PLL_CHECK)) {
			aw_dev_err(aw_dev->dev, "PLL error, ret:%d", ret);
			usleep_range(AW_2000_US, AW_2000_US + 10);
		} else {
			return 0;
		}
	}

	return ret;
}

static int aw_dev_st_check(struct aw_device *aw_dev)
{
	unsigned char i = 0;
	int ret = -1;

	for (i = 0; i < AW_DEV_CHECK_MAX; i++) {
		if (!aw_dev_sysst_check(aw_dev, AW_DEV_SYSST_ST_CHECK)) {
			aw_dev_dbg(aw_dev->dev, "check fail, cnt=%d ", i);
			usleep_range(AW_2000_US, AW_2000_US + 10);
		} else {
			ret = 0;
			break;
		}
	}

	if (ret < 0)
		aw_dev_err(aw_dev->dev, "check fail");

	return ret;
}

static int aw_dev_ana_check(struct aw_device *aw_dev)
{
	int ret = -1;
	int i = 0;
	struct aw_reg_fld *prot_rst_switch = &aw_dev->prot_rst_switch;

	for (i = 0; i < AW_DEV_CHECK_MAX; i++) {
		if (aw_dev_sysst_check(aw_dev, AW_DEV_SYSST_ANA_CHECK)) {
			ret = 0;
			break;
		}

		aw_dev_err(aw_dev->dev, "ana status error");
		usleep_range(AW_5000_US, AW_5000_US + 10);

		if ((i == AW_RETRIES) && (prot_rst_switch->reg != AW_REG_NONE)) {
			aw85xxx_dev_switch_ctl(aw_dev, prot_rst_switch, true);
			msleep(2);
			aw85xxx_dev_switch_ctl(aw_dev, prot_rst_switch, false);
		}
	}

	aw_dev_dbg(aw_dev->dev, "done");
	return ret;
}

static int aw_dev_crc_check(struct aw_device *aw_dev, bool recover)
{
	struct aw_crc_desc *crc_desc = &aw_dev->crc_desc;
	uint16_t value = 0;
	int ret = 0;
	int i = 0;

	aw85xxx_dev_switch_ctl(aw_dev, &crc_desc->en_switch, true);
	usleep_range(AW_2000_US, AW_2000_US + 10);

	for (i = 0; i < AW_DEV_CHECK_MAX; i++) {
		ret = aw_dev->ops.aw_reg_read(aw_dev, crc_desc->chk_status.reg, &value);
		if (ret < 0)
			continue;

		value = (value & AW_GET_MASK(crc_desc->chk_status.start, crc_desc->chk_status.len)) >>
			crc_desc->chk_status.start;
		if (value == crc_desc->chk_status.enable) {
			break;
		}

		aw_dev_err(aw_dev->dev, "crc check result:0x%02x", value);
		usleep_range(AW_1000_US, AW_1000_US + 10);
		ret = -EINVAL;
		continue;
	}

	if (ret < 0)
		aw_dev_err(aw_dev->dev, "crc check failed");
	else
		aw_dev_dbg(aw_dev->dev, "done");

	if (recover)
		aw85xxx_dev_switch_ctl(aw_dev, &crc_desc->en_switch, false);

	return ret;
}

static void aw_dev_set_adr_fault(struct aw_device *aw_dev, uint32_t adr_fault_value)
{
	struct aw_adr_fault_desc *adr_fault_desc = &aw_dev->adr_fault_desc;

	if (adr_fault_desc->reg == AW_REG_NONE)
		return;

	aw_dev->ops.aw_reg_write_bits(aw_dev, adr_fault_desc->reg,
		adr_fault_desc->mask, adr_fault_value);
}

static void aw_dev_set_avdd(struct aw_device *aw_dev, uint32_t avdd_value)
{
	struct aw_avdd_desc *avdd_desc = &aw_dev->avdd_desc;

	if (avdd_desc->reg == AW_REG_NONE)
		return;

	aw_dev->ops.aw_reg_write_bits(aw_dev, avdd_desc->reg, avdd_desc->mask, avdd_value);
}

static void aw_dev_set_gvdd(struct aw_device *aw_dev, uint32_t pvdd_value)
{
	struct aw_gvdd_desc *gvdd_desc = &aw_dev->gvdd_desc;

	if (gvdd_desc->reg == AW_REG_NONE)
		return;

	aw_dev->ops.aw_reg_write_bits(aw_dev, gvdd_desc->reg, gvdd_desc->mask, pvdd_value);
	aw_dev_dbg(aw_dev->dev, "set pvdd_value = 0x%x done", pvdd_value);
}

static int aw_dev_get_int_status(struct aw_device *aw_dev, uint32_t *int_val)
{
	uint16_t reg_val = 0;
	int ret = -1;

	ret = aw_dev->ops.aw_reg_read(aw_dev, aw_dev->int_desc.st_reg, &reg_val);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read interrupt reg fail, ret=%d", ret);
		return ret;
	}

	*int_val = reg_val;
	aw_dev_dbg(aw_dev->dev, "read interrupt reg = 0x%04x", reg_val);

	return 0;
}

static int aw_dev_clear_int_status(struct aw_device *aw_dev)
{
	uint32_t reg_val = 0;

	/*read int status and clear*/
	aw_dev_get_int_status(aw_dev, &reg_val);
	/*make sure int status is clear*/
	aw_dev_get_int_status(aw_dev, &reg_val);
	aw_dev_dbg(aw_dev->dev, "done");

	return 0;
}

static int aw_dev_get_wdt_st(struct aw_device *aw_dev)
{
	struct aw_reg_fld *desc = &aw_dev->watch_dog_desc;
	uint16_t reg_val = 0;
	int ret = -1;

	ret = aw_dev->ops.aw_reg_read(aw_dev, desc->reg, &reg_val);
	if (ret < 0)
		return ret;

	if (reg_val & AW_GET_MASK(desc->start, desc->len))
		ret = 0;

	return ret;
}

static int aw_dev_dsp_check(struct aw_device *aw_dev)
{
	uint16_t i = 0;
	int ret = -1;

	for (i = 0; i < AW_DEV_CHECK_MAX; i++) {
		ret = aw_dev_get_wdt_st(aw_dev);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "dsp wdt status error=%d", ret);
			usleep_range(AW_1000_US, AW_1000_US + 10);
		} else {
			ret = 0;
			break;
		}
	}

	return ret;
}

static int aw_dev_intpt_en(struct aw_device *aw_dev, bool flag)
{
	int ret = -1;
	struct aw_int_desc *desc = &aw_dev->int_desc;

	/* enable interrupt following reg config */
	if (flag == AW_DEV_ENABLE) {
		ret = aw_dev->ops.aw_reg_write(aw_dev, desc->mask_reg, desc->int_mask);
	/* disable interrupt */
	} else if (flag == AW_DEV_DISABLE) {
		ret = aw_dev->ops.aw_reg_write(aw_dev, desc->mask_reg, desc->mask_default);
	} else {
		aw_dev_err(aw_dev->dev, "unsupported flag : %d", flag);
		return -EINVAL;
	}

	return ret;
}

static int aw_dev_sysint_check(struct aw_device *aw_dev)
{
	struct aw_int_desc *desc = &aw_dev->int_desc;
	uint32_t reg_val = 0;
	int ret = 0;

	ret = aw_dev_get_int_status(aw_dev, &reg_val);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "get int status fail ret:%d", ret);
		return ret;
	}

	if (reg_val & (desc->intst_mask)) {
		aw_dev_err(aw_dev->dev, "int check fail:0x%04x", reg_val);
		ret = -EINVAL;
	}

	return ret;
}

static bool aw_dev_pll_wdt_check(struct aw_device *aw_dev)
{
	int ret = -1;

	ret = aw_dev_syspll_check(aw_dev);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "pll abnormal");
		return false;
	}

	ret = aw_dev_dsp_check(aw_dev);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "dsp not work");
		return false;
	}

	return true;
}

static int aw_dev_set_volume(struct aw_device *aw_dev, uint32_t set_val, int channel)
{
	struct aw_volume_desc *vol_desc;
	uint16_t volume = 0;
	int ret = -1;

	if (channel == CHANNEL_A) {
		vol_desc = &aw_dev->volume_desc;
	} else if (channel == CHANNEL_B) {
		if (aw_dev->volume_b_desc.reg == AW_REG_NONE)
			return 0;
		vol_desc = &aw_dev->volume_b_desc;
	} else {
		vol_desc = &aw_dev->volume_desc;
	}

	volume = AW_GET_MIN_VALUE(set_val + vol_desc->init_val, vol_desc->mute_val);
	volume = aw_dev->ops.aw_db_val_to_reg(volume);

	ret = aw_dev->ops.aw_reg_write_bits(aw_dev, vol_desc->reg, vol_desc->mask, volume << vol_desc->shift);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "set volume failed");
		return ret;
	}

	return 0;
}

static void aw_dev_get_volume(struct aw_device *aw_dev, uint32_t *get_vol, int channel)
{
	struct aw_volume_desc *vol_desc;
	uint16_t volume = 0;
	int ret = -1;

	if (channel == CHANNEL_A) {
		vol_desc = &aw_dev->volume_desc;
	} else if (channel == CHANNEL_B) {
		vol_desc = &aw_dev->volume_b_desc;
	} else {
		vol_desc = &aw_dev->volume_desc;
	}

	ret = aw_dev->ops.aw_reg_read(aw_dev, vol_desc->reg, &volume);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read volume failed");
		return;
	}

	volume = aw_dev->ops.aw_reg_val_to_db((volume & (~vol_desc->mask)) >> vol_desc->shift);
	*get_vol = (uint32_t)(volume - vol_desc->init_val);
}

static void aw_dev_get_mute_volume(struct aw_device *aw_dev, uint32_t *volume, int channel)
{
	struct aw_volume_desc *vol_desc;

	if (channel == CHANNEL_A) {
		vol_desc = &aw_dev->volume_desc;
	} else if (channel == CHANNEL_B) {
		vol_desc = &aw_dev->volume_b_desc;
	} else {
		vol_desc = &aw_dev->volume_desc;
	}

	*volume = vol_desc->mute_val;
}

static int aw_dev_set_dsp_crc_switch(struct aw_device *aw_dev, uint32_t status)
{
	aw_dev->dsp_crc_st = status;
	return 0;
}

static int aw_dev_reg_container_update(struct aw_device *aw_dev,
				uint8_t *data, uint32_t len)
{
	struct aw_volume_desc *vol_desc = &aw_dev->volume_desc;
	struct aw_int_desc *int_desc = &aw_dev->int_desc;
	uint16_t *reg_data = NULL;
	uint16_t read_vol = 0;
	uint8_t reg_addr = 0;
	uint16_t reg_val = 0;
	int data_len = 0;
	int i, j, ret = -1;

	reg_data = (uint16_t *)data;
	data_len = len >> 1;
	if (data_len % 2 != 0) {
		aw_dev_err(aw_dev->dev, "data len:%d unsupported", data_len);
		return -EINVAL;
	}

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->i2c_switch, true);

	for (i = 0; i < data_len; i += 2) {
		reg_addr = reg_data[i];
		reg_val = reg_data[i + 1];
		aw_dev_dbg(aw_dev->dev, "reg = 0x%02x, val = 0x%04x", reg_addr, reg_val);

		if (reg_addr == int_desc->mask_reg) {
			int_desc->int_mask = reg_val;
			reg_val = int_desc->mask_default;
		}

		if (reg_addr == aw_dev->i2c_switch.reg)
			reg_val = aw85xxx_dev_switch_set(&aw_dev->i2c_switch, reg_val, true);

		if (reg_addr == aw_dev->power_switch.reg)
			reg_val = aw85xxx_dev_switch_set(&aw_dev->power_switch, reg_val, false);

		if (reg_addr == aw_dev->amp_power_switch.reg)
			reg_val = aw85xxx_dev_switch_set(&aw_dev->amp_power_switch, reg_val, false);

		if (reg_addr == aw_dev->dsp_switch.reg) {
			aw85xxx_dev_switch_check(&aw_dev->dsp_switch, reg_val, &aw_dev->dsp_enabled);
			reg_val = aw85xxx_dev_switch_set(&aw_dev->dsp_switch, reg_val, false);
		}

		for (j = 0; j < aw_dev->channel; j++) {
			if (reg_addr == aw_dev->mute_switch[j].reg)
				reg_val = aw85xxx_dev_switch_set(&aw_dev->mute_switch[j], reg_val, true);
		}

		if (reg_addr == aw_dev->volume_desc.reg) {
			read_vol = (reg_val & (~aw_dev->volume_desc.mask)) >> aw_dev->volume_desc.shift;
			aw_dev->volume_desc.init_val = aw_dev->ops.aw_reg_val_to_db(read_vol);
		}

		if (reg_addr == aw_dev->volume_b_desc.reg) {
			read_vol = (reg_val & (~aw_dev->volume_b_desc.mask)) >> aw_dev->volume_b_desc.shift;
			aw_dev->volume_b_desc.init_val = aw_dev->ops.aw_reg_val_to_db(read_vol);
		}

		if (reg_addr == aw_dev->ocslow_switch.reg)
			reg_val = aw85xxx_dev_switch_set(&aw_dev->ocslow_switch, reg_val, true);

		if (reg_addr == aw_dev->adr_fault_desc.reg) {
			aw_dev->adr_fault_desc.init_value = reg_val & (~aw_dev->adr_fault_desc.mask);
			reg_val = (reg_val & aw_dev->adr_fault_desc.mask) | aw_dev->adr_fault_desc.i2c_enable;
		}

		if (reg_addr == aw_dev->gvdd_desc.reg)
			aw_dev->gvdd_desc.init_value = reg_val & (~aw_dev->gvdd_desc.mask);

		if (reg_addr == aw_dev->avdd_desc.reg)
			aw_dev->avdd_desc.init_value = reg_val & (~aw_dev->avdd_desc.mask);

		if (reg_addr == aw_dev->dither_switch.reg)
			aw85xxx_dev_switch_check(&aw_dev->dither_switch, reg_val, &aw_dev->dither_enabled);

		ret = aw_dev->ops.aw_reg_write(aw_dev, reg_addr, reg_val);
		if (ret < 0)
			break;
	}

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->power_switch, true);
	usleep_range(AW_1000_US, AW_1000_US + 10);

	if (aw_dev->cur_prof != aw_dev->set_prof) {
		/* clear control volume when PA change profile */
		vol_desc->ctl_val = 0;
	} else {
		/* keep control volume when PA start with sync mode */
		aw_dev_set_volume(aw_dev, vol_desc->ctl_val, CHANNEL_A);
		aw_dev_set_volume(aw_dev, vol_desc->ctl_val, CHANNEL_B);
	}

	return 0;
}

static int aw_dev_reg_update(struct aw_device *aw_dev, uint8_t *data, uint32_t len)
{
	if (len && (data != NULL)) {
		aw_dev_reg_container_update(aw_dev, data, len);
	} else {
		aw_dev_err(aw_dev->dev, "reg data is null or len is 0");
		return -EPERM;
	}

	aw_dev_info(aw_dev->dev, "reg update done, len:%d", len);

	return 0;
}

void aw_dev_init_vmax_update(struct aw_device *aw_dev, backup_sec_t flag)
{
	if (flag == AW_RECOVERY_SEC_DATA) {
		aw_monitor_set_init_vmax(&aw_dev->monitor_desc);
	} else if (flag == AW_RECORD_SEC_DATA) {
		aw_monitor_get_init_vmax(&aw_dev->monitor_desc);
	} else {
		aw_dev_err(aw_dev->dev, "unsupported type:%d", flag);
		return;
	}
}
static int aw_dev_dsp_fw_update(struct aw_device *aw_dev,
			uint8_t *data, uint32_t len)
{
	struct aw_dsp_mem_desc *dsp_mem_desc = &aw_dev->dsp_mem_desc;
	int ret = -1;

	if (len && (data != NULL)) {
		ret = aw_dev->ops.aw_dsp_writes(aw_dev, dsp_mem_desc->madd_reg,
			dsp_mem_desc->mdat_reg, data, len, dsp_mem_desc->fw_base_addr);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "dsp fw update failed");
			return -EPERM;
		}
		aw_dev->dsp_fw_len = len;
	} else {
		aw_dev_err(aw_dev->dev, "dsp firmware data is null or len is 0");
		return -EPERM;
	}

	aw_dev_dbg(aw_dev->dev, "dsp firmware update done, len:%d", len);

	return 0;
}

static int aw_dev_check_ptc(struct aw_device *aw_dev)
{
	struct aw_reg_fld *desc = &aw_dev->ptc_switch;
	uint32_t reg_val = 0;

	aw_dev->ops.aw_dsp_read(aw_dev, desc->reg, &reg_val, desc->data_type);
	desc->invalid = !(((reg_val & AW_GET_MASK(desc->start, desc->len)) >> desc->start) == desc->enable);

	if (!aw_dev->ptc_switch.invalid && aw_dev->pwm_enabled)
		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->pwm_ctrl_oen, false);

	return 0;
}

static int aw_dev_dsp_cfg_update(struct aw_device *aw_dev, uint8_t *data, uint32_t len)
{
	struct aw_dsp_mem_desc *dsp_mem_desc = &aw_dev->dsp_mem_desc;
	struct aw_reg_fld *sram_wp_switch =  &aw_dev->sram_wp_switch;
	int ret = -1;

	if (len && (data != NULL)) {
		if (sram_wp_switch->reg != AW_REG_NONE)
			aw85xxx_dev_switch_ctl(aw_dev, sram_wp_switch, false);

		ret = aw_dev->ops.aw_dsp_writes(aw_dev, dsp_mem_desc->madd_reg,
			dsp_mem_desc->mdat_reg, data, len, dsp_mem_desc->cfg_base_addr);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "dsp update failed");
			return -EPERM;
		}
		aw_dev->dsp_cfg_len = len;

		if (sram_wp_switch->reg != AW_REG_NONE) {
			aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dsp_switch, true);
			usleep_range(AW_2000_US, AW_2000_US + 10);
			aw85xxx_dev_switch_ctl(aw_dev, sram_wp_switch, true);
			aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dsp_switch, false);
		}
		aw_dev_init_vmax_update(aw_dev, AW_RECORD_SEC_DATA);
		aw_dev_check_ptc(aw_dev);
	} else {
		aw_dev_err(aw_dev->dev, "dsp config data is null or len is 0");
		return -EPERM;
	}

	aw_dev_dbg(aw_dev->dev, "dsp config update done, len:%d", len);

	return 0;
}

static int aw_dev_dsp_cfg_update_v2(struct aw_device *aw_dev, struct aw_sec_data_desc *sec_desc)
{
	struct aw_dsp_mem_desc *dsp_mem_desc = &aw_dev->dsp_mem_desc;
	struct dsp_reg_header *dsp_reg_header = sec_desc->dsp_reg_header;
	int ret = -1;
	int i;

	for (i = 0; i < sec_desc->dsp_reg_ddr_num; i++) {
		ret = aw_dev->ops.aw_dsp_writes(aw_dev, dsp_mem_desc->madd_reg,
			dsp_mem_desc->mdat_reg, sec_desc->data,
			dsp_reg_header[i].dsp_reg_addr_num,
			sec_desc->dsp_start_addr + dsp_reg_header[i].dsp_addr_offset);

		sec_desc->data += dsp_reg_header[i].dsp_reg_addr_num;
	}

	return 0;
}

static int aw_dev_sram_check(struct aw_device *aw_dev)
{
	struct aw_dsp_mem_desc *dsp_mem_desc = &aw_dev->dsp_mem_desc;
	uint32_t reg_val = 0;
	int ret = 0;

	/* check_reg1 */
	aw_dev->ops.aw_dsp_read(aw_dev, dsp_mem_desc->rom_check_addr, &reg_val, dsp_mem_desc->rom_data_type);
	if (dsp_mem_desc->rom_check_data != reg_val) {
		ret = -1;
		aw_dev_err(aw_dev->dev, "check rom failed: 0x%x", reg_val);
		goto EXIT;
	}

	/*write cfg_base_addr*/
	aw_dev->ops.aw_dsp_write(aw_dev, dsp_mem_desc->cfg_base_addr, AW_DSP_ODD_NUM_BIT_TEST, AW_DSP_16_DATA);
	/*read cfg_base_addr*/
	aw_dev->ops.aw_dsp_read(aw_dev, dsp_mem_desc->cfg_base_addr, &reg_val, AW_DSP_16_DATA);
	if (reg_val != AW_DSP_ODD_NUM_BIT_TEST) {
		ret = -1;
		aw_dev_err(aw_dev->dev, "check dsp cfg failed, read[0x%x] does not match write[0x%x]",
						reg_val, AW_DSP_ODD_NUM_BIT_TEST);
		goto EXIT;
	}

EXIT:
	return ret;
}

static int aw_dev_dsp_mem_check(struct aw_device *aw_dev)
{
	int ret = -1;
	int i = 0;

	for (i = 0; i <= AW_START_RETRIES; i++) {
		ret = aw_dev_sram_check(aw_dev);
		if (ret < 0)
			continue;
		else
			break;
	}

	return ret;
}

static int aw85xxx_dev_get_prof_fw_version(struct aw_device *aw_dev, int index)
{
	struct aw_prof_desc *prof_desc = NULL;

	if ((index >= aw_dev->prof_info.count) || (index < 0)) {
		aw_dev_err(aw_dev->dev, "index[%d] overflow count[%d]",
			index, aw_dev->prof_info.count);
		return -EINVAL;
	}

	prof_desc = &aw_dev->prof_info.prof_desc[index];

	return prof_desc->fw_ver;
}

static void aw_dev_update_flag_verify(struct aw_device *aw_dev, int *update_flag)
{
	int ret;
	unsigned int version_cur;
	unsigned int version_set;

	if (aw_dev->crc_desc.fw_version_reg == AW_REG_NONE)
		return;
	ret = aw_dev->ops.aw_dsp_read(aw_dev, aw_dev->crc_desc.fw_version_reg, &version_cur, AW_DSP_32_DATA);
	version_set = aw85xxx_dev_get_prof_fw_version(aw_dev, aw_dev->set_prof);

	if (version_cur != version_set)
		(*update_flag) |= AW_UPDATA_EN_DSP_FW;

	if (aw_dev->crc_desc.dsp_crc_reg == AW_REG_NONE)
		(*update_flag) |= AW_UPDATA_EN_DSP_FW;
}

static int aw_dev_dsp_update(struct aw_device *aw_dev, struct aw_sec_data_desc *sec_desc, int update_flag)
{
	struct aw_dsp_mem_desc *dsp_mem_desc = &aw_dev->dsp_mem_desc;
	uint16_t reg_data;
	uint16_t dsp_reg;
	int ret = 0;

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->pll_switch, false);

	ret = aw_dev_dsp_mem_check(aw_dev);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "check sram failed");
		aw_dev_reg_dump(aw_dev);
		goto error;
	}
	aw_dev_update_flag_verify(aw_dev, &update_flag);

	if ((update_flag & AW_UPDATA_EN_DSP_FW) &&
		aw_dev->dsp_mem_desc.fw_base_addr && (sec_desc[AW_DATA_TYPE_DSP_FW].data != NULL)) {
		/* update dsp firmware */
		ret = aw_dev_dsp_fw_update(aw_dev, sec_desc[AW_DATA_TYPE_DSP_FW].data, sec_desc[AW_DATA_TYPE_DSP_FW].len);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "update dsp fw failed");
			goto error;
		}
	} else {
		if (aw_dev->crc_desc.dsp_crc_reg != AW_REG_NONE) {
			aw_dev->ops.aw_reg_read(aw_dev, aw_dev->crc_desc.dsp_crc_reg, &reg_data);
			dsp_reg = reg_data * 4 / 2 + 0x8000;

			ret = aw_dev->ops.aw_dsp_writes(aw_dev, dsp_mem_desc->madd_reg,
						dsp_mem_desc->mdat_reg, sec_desc[AW_DATA_TYPE_DSP_FW].crc_value, 6, dsp_reg);
		}
	}

	/* update dsp config */
	if (sec_desc[AW_DATA_TYPE_DSP_CFG].cfg_type == DATA_TYPE_DSP_REG) {
		ret = aw_dev_dsp_cfg_update(aw_dev, sec_desc[AW_DATA_TYPE_DSP_CFG].data,
						sec_desc[AW_DATA_TYPE_DSP_CFG].len);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "update dsp cfg failed");
			goto error;
		}

	} else if (sec_desc[AW_DATA_TYPE_DSP_CFG].cfg_type == DATA_TYPE_DSP_REG_V2) {
		ret = aw_dev_dsp_cfg_update_v2(aw_dev, &sec_desc[AW_DATA_TYPE_DSP_CFG]);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "update dsp cfg failed");
			goto error;
		}
	}

error:
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->pll_switch, true);
	return ret;
}

void aw85xxx_dev_update_hmute_flag(struct aw_device *aw_dev, uint8_t pw_status)
{
	uint8_t i = 0;

	for (i = 0; i < aw_dev->channel; i++) {
		if (pw_status & (1 << i))
			aw_dev->mute_switch[i].invalid = false;
		else
			aw_dev->mute_switch[i].invalid = true;
	}
}

int aw85xxx_dev_dsp_mem_dump(struct aw_device *aw_dev)
{
	struct aw_dsp_mem_desc *mem_dsp_desc = &aw_dev->dsp_mem_desc;
	unsigned int dsp_madd_reg = mem_dsp_desc->madd_reg;
	unsigned int dsp_mdat_reg = mem_dsp_desc->mdat_reg;
	struct aw_dsp_st *dsp_st = &aw_dev->dsp_st_desc;
	uint32_t data_len = 0;
	ssize_t len = 0;
	int ret = -1;

	/* dump dsp fw memory */
	aw_dev_info(aw_dev->dev, "dsp_firmware_len:%d", aw_dev->dsp_fw_len);
	ret = aw_dev->ops.aw_dsp_dump(aw_dev, dsp_madd_reg, dsp_mdat_reg, mem_dsp_desc->fw_base_addr,
		aw_dev->dsp_fw_len, "dsp_fw");
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "dsp_fw display failed");
		return len;
	}

	/* dump dsp config memory */
	aw_dev_info(aw_dev->dev, "dsp_config_len:%d", aw_dev->dsp_cfg_len);
	ret = aw_dev->ops.aw_dsp_dump(aw_dev, dsp_madd_reg, dsp_mdat_reg, mem_dsp_desc->cfg_base_addr,
		aw_dev->dsp_fw_len, "dsp_config");
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "dsp_config display failed");
		return len;
	}

	/* dump dsp status memory */
	if (dsp_st->reg_s1 != dsp_st->reg_e1) {
		aw_dev_info(aw_dev->dev, "dsp_config:0x%04x-0x%04x", dsp_st->reg_s1, dsp_st->reg_e1);
		data_len = (uint32_t)(2 * (uint32_t)(dsp_st->reg_e1 - dsp_st->reg_s1));
		ret = aw_dev->ops.aw_dsp_dump(aw_dev, dsp_madd_reg, dsp_mdat_reg, dsp_st->reg_s1, data_len, "dsp_st");
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "dsp_config:0x%04x-0x%04x failed",
				dsp_st->reg_s1, dsp_st->reg_e1);
			return len;
		}
	}

	/* dump dsp status memory */
	if (dsp_st->reg_s2 != dsp_st->reg_e2) {
		aw_dev_info(aw_dev->dev, "dsp_config:0x%04x-0x%04x",
			dsp_st->reg_s2, dsp_st->reg_e2);
		data_len = (uint32_t)(2 * (uint32_t)(dsp_st->reg_e2 - dsp_st->reg_s2));
		ret = aw_dev->ops.aw_dsp_dump(aw_dev, dsp_madd_reg, dsp_mdat_reg, dsp_st->reg_s2, data_len, "dsp_st");
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "dsp_config:0x%04x-0x%04x failed",
				dsp_st->reg_s2, dsp_st->reg_e2);
			return len;
		}
	}

	return len;
}


bool aw85xxx_dev_dsp_en_status(struct aw_device *aw_dev)
{
	return aw_dev->dsp_enabled;
}

int aw85xxx_dev_fw_update(struct aw_device *aw_dev, int update_flag)
{
	struct aw_prof_desc *set_prof_desc = NULL;
	struct aw_sec_data_desc *sec_desc = NULL;
	char *prof_name = NULL;
	int ret = -1;

	if ((aw_dev->cur_prof == aw_dev->set_prof) && ((update_flag & AW_UPDATA_EN_FORCE) == 0)) {
		aw_dev_info(aw_dev->dev, "scene no change, not update");
		return 0;
	}

	if (aw_dev->fw_status == AW_DEV_FW_LOAD_FAILED) {
		aw_dev_err(aw_dev->dev, "fw status[%d] error", aw_dev->fw_status);
		return -EPERM;
	}

	prof_name = aw85xxx_dev_get_prof_name(aw_dev, aw_dev->set_prof);
	if (prof_name == NULL)
		return -ENOMEM;

	aw_dev_info(aw_dev->dev, "start update %s", prof_name);

	ret = aw85xxx_dev_get_prof_data(aw_dev, aw_dev->set_prof, &set_prof_desc);
	if (ret < 0)
		return ret;

	aw_dev->dsp_mem_desc.cfg_base_addr = set_prof_desc->sec_desc[AW_DATA_TYPE_DSP_CFG].addr;
	aw_dev->dsp_mem_desc.fw_base_addr = set_prof_desc->sec_desc[AW_DATA_TYPE_DSP_FW].addr;

	/* update reg */
	sec_desc = set_prof_desc->sec_desc;
	ret = aw_dev_reg_update(aw_dev, sec_desc[AW_DATA_TYPE_REG].data, sec_desc[AW_DATA_TYPE_REG].len);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "update reg failed");
		return ret;
	}

	aw_dev_init_vmax_update(aw_dev, AW_RECOVERY_SEC_DATA);
	if (aw_dev->dsp_enabled) {
		ret = aw_dev_dsp_update(aw_dev, sec_desc, update_flag);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "update dsp failed");
			return ret;
		}
	}

	aw_dev->cur_prof = aw_dev->set_prof;

	aw_dev_info(aw_dev->dev, "load %s done", prof_name);
	return 0;
}

int aw85xxx_dev_dsp_crc_switch(struct aw_device *aw_dev, uint32_t intpt_en)
{
	return aw_dev_set_dsp_crc_switch(aw_dev, intpt_en);
}

int aw85xxx_dev_st_check(struct aw_device *aw_dev)
{
	return aw_dev_pll_wdt_check(aw_dev);
}

bool aw85xxx_dev_rt_crc_check(struct aw_device *aw_dev)
{
	struct aw_rt_crc_desc *desc = &aw_dev->rt_crc_desc;
	struct aw_sysst_desc *st_desc = &aw_dev->sysst_desc;
	uint32_t read_val = 0;
	int ret = -1;
	bool checked = true;

	if (aw_dev->dsp_crc_st == AW_DSP_CRC_BYPASS) {
		aw_dev_info(aw_dev->dev, "CRC Bypass in driver debug process");
		goto EXIT;
	}

	if (desc->en_switch.data_type == 0)
		ret = aw_dev->ops.aw_reg_read(aw_dev, desc->en_switch.reg, (uint16_t *)&read_val);
	else
		ret = aw_dev->ops.aw_dsp_read(aw_dev, desc->en_switch.reg, &read_val, desc->en_switch.data_type);

	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read dsp_crc_en failed");
		goto EXIT;
	}

	if ((read_val & AW_GET_MASK(desc->en_switch.start, desc->en_switch.len)) == desc->en_switch.disable) {
		goto EXIT;
	}

	ret = aw_dev->ops.aw_reg_read(aw_dev, st_desc->reg, (uint16_t *)&read_val);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read reg0x%x failed", st_desc->reg);
		goto EXIT;
	}

	if ((read_val & (~st_desc->dsp_mask)) != st_desc->dsp_check) {
		aw_dev_err(aw_dev->dev, "dsp st abnormal :0x%04x", read_val);
		checked = false;
		goto EXIT;
	}

	if (desc->chk_switch.data_type == 0)
		ret = aw_dev->ops.aw_reg_read(aw_dev, desc->chk_switch.reg, (uint16_t *)&read_val);
	else
		ret = aw_dev->ops.aw_dsp_read(aw_dev, desc->chk_switch.reg, &read_val, desc->chk_switch.data_type);

	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "get crc_check_val failed");
		goto EXIT;
	}

	if ((read_val & AW_GET_MASK(desc->chk_switch.start, desc->chk_switch.len)) == desc->chk_switch.enable) {
		aw_dev_err(aw_dev->dev, "crc check failed :0x%x", read_val);
		checked = false;
	}

EXIT:
	return checked;
}

int aw85xxx_dev_clear_int_st(struct aw_device *aw_dev)
{
	return aw_dev_clear_int_status(aw_dev);
}

int aw85xxx_dev_intpt_proc(struct aw_device *aw_dev)
{
	int ret = 0;
	struct aw_reg_fld *prot_rst_switch = &aw_dev->prot_rst_switch;

	if (prot_rst_switch->reg == AW_REG_NONE)
		goto EXIT;

	aw85xxx_dev_switch_ctl(aw_dev, prot_rst_switch, true);
	msleep(2);
	aw85xxx_dev_switch_ctl(aw_dev, prot_rst_switch, false);

	aw_dev_info(aw_dev->dev, "ignore intpt proc");

EXIT:
	return ret;
}

bool aw85xxx_dev_intpt_check(struct aw_device *aw_dev)
{
	uint32_t value = 0;
	int ret = 0;

	ret =  aw_dev_get_int_status(aw_dev, &value);
	if (ret < 0)
		return false;

	aw_dev_info(aw_dev->dev, "ints: 0x%04x", value);

	return (value & aw_dev->int_desc.input_chk_mask) != aw_dev->int_desc.input_chk_val;
}

int aw85xxx_dev_intpt_en(struct aw_device *aw_dev, bool intpt_en)
{
	return aw_dev_intpt_en(aw_dev, intpt_en);
}

int aw85xxx_dev_set_volume(struct aw_device *aw_dev, uint32_t volume, int channel)
{
	return aw_dev_set_volume(aw_dev, volume, channel);
}

void aw85xxx_dev_get_volume(struct aw_device *aw_dev, uint32_t *volume, int channel)
{
	aw_dev_get_volume(aw_dev, volume, channel);
}

void aw85xxx_dev_get_mute_volume(struct aw_device *aw_dev, uint32_t *volume, int channel)
{
	aw_dev_get_mute_volume(aw_dev, volume, channel);
}

int aw85xxx_dev_start(struct aw_device* aw_dev)
{
	int ret = 0;
	int i = 0;

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->i2c_switch, true);

	if (aw_dev->pa_status == AW_DEV_PW_ON) {
		for (i = 0; i < aw_dev->channel; i++) {
			aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->mute_switch[i], aw_dev->mute_switch[i].invalid);
		}
		aw_dev_info(aw_dev->dev, "All devs already start");
		return 0;
	}

	if (aw_dev->dither_enabled)
		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dither_switch, false);

	aw_dev_set_avdd(aw_dev, aw_dev->avdd_desc.set_value);

	/* set GVDD 4.25v */
	aw_dev_set_gvdd(aw_dev, aw_dev->gvdd_desc.set_value);

	/* Power Up */
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->power_switch, true);

	/* delay 2ms */
	usleep_range(AW_2000_US, AW_2000_US + 10);

	/* pll  check */
	if (!aw_dev->pll_check_disable) {
		ret = aw_dev_syspll_check(aw_dev);
		if (ret < 0) {
			aw_dev_err(aw_dev->dev, "pll check failed");
			aw_dev_reg_dump(aw_dev);
			goto syspll_check_fail;
		}
		usleep_range(AW_2000_US, AW_2000_US + 10);
	}
	/* amp power Up */
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->amp_power_switch, true);

	aw_dev_set_adr_fault(aw_dev, aw_dev->adr_fault_desc.init_value);

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->pdpa_switch, true);

	/* delay 10ms */
	usleep_range(AW_10000_US, AW_10000_US + 10);

	/* status chcck */
	if (!aw_dev->pll_check_disable) {
		ret = aw_dev_st_check(aw_dev);
		if (ret < 0) {
			aw_dev_reg_dump(aw_dev);
			goto sysst_check_fail;
		}
	}
	if (aw_dev->dsp_enabled) {
		/* crc check */
		if (aw_dev->crc_desc.type == AW_HW_CRC_CHECK) {
			ret = aw_dev_crc_check(aw_dev, true);
			if (ret < 0) {
				aw_dev_reg_dump(aw_dev);
				goto sysst_check_fail;
			}
		}
		aw_dev_init_vmax_update(aw_dev, AW_RECOVERY_SEC_DATA);

		aw85xxx_cali_set_cali_re(&aw_dev->cali_desc);

		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->sram_wp_switch, false);

		/* dsp enable */
		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dsp_switch, true);

		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->sram_wp_switch, true);

		/* dsp status check */
		if (!aw_dev->pll_check_disable) {
			ret = aw_dev_dsp_check(aw_dev);
			if (ret < 0) {
				aw_dev_reg_dump(aw_dev);
				goto dsp_check_fail;
			}
			if (aw_dev->crc_desc.type == AW_SCRC_CHECK) {
				ret = aw_dev_crc_check(aw_dev, false);
				if (ret < 0) {
					aw_dev_reg_dump(aw_dev);
					goto sysst_check_fail;
				}
			}
		}
	}

	/* ANA check */
	ret = aw_dev_ana_check(aw_dev);
	if (ret < 0) {
		aw_dev_reg_dump(aw_dev);
		goto start_error;
	}

	aw_dev_set_avdd(aw_dev, aw_dev->avdd_desc.init_value);

	/* set GVDD 5v */
	aw_dev_set_gvdd(aw_dev, aw_dev->gvdd_desc.init_value);

	if (aw_dev->dither_enabled)
		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dither_switch, true);

	if (!aw_dev->ptc_switch.invalid && aw_dev->pwm_enabled)
		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->pwm_ctrl_oen, true);

	for (i = 0; i < aw_dev->channel; i++) {
		if (aw_dev->mute_switch[i].invalid) {
			continue;
		}

		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->mute_switch[i], false);
	}

	aw_dev_clear_int_status(aw_dev);

	aw_dev_intpt_en(aw_dev, AW_DEV_ENABLE);

	aw_dev->ops.aw_irq_en(aw_dev, AW_DEV_ENABLE);

	aw85xxx_monitor_start(&aw_dev->monitor_desc);

	aw_dev->pa_status = AW_DEV_PW_ON;

	aw_dev_info(aw_dev->dev, "dev start done");

	return 0;

start_error:
dsp_check_fail:
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dsp_switch, false);
sysst_check_fail:
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->pdpa_switch, false);
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dsp_switch, false);
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->amp_power_switch, false);
syspll_check_fail:
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->power_switch, false);
	aw_dev->pa_status = AW_DEV_PW_OFF;

	return -EINVAL;
}

int aw85xxx_dev_stop(struct aw_device *aw_dev)
{
	struct aw_prof_desc *prof_desc = NULL;
	int int_st = 0, ret;
	uint16_t reg_data = 0;
	uint8_t i = 0;

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->i2c_switch, true);

	/* flag and hw reg all power of */
	aw_dev->ops.aw_reg_read(aw_dev, aw_dev->power_switch.reg, &reg_data);
	if ((aw_dev->pa_status == AW_DEV_PW_OFF) &&
		((reg_data & AW_GET_MASK(aw_dev->power_switch.start, aw_dev->power_switch.len)) ==
		 (aw_dev->power_switch.disable << aw_dev->power_switch.start))) {
		aw_dev_info(aw_dev->dev, "already power off");
		return 0;
	}

	aw_dev->pa_status = AW_DEV_PW_OFF;

	aw85xxx_monitor_stop(&aw_dev->monitor_desc);

	aw_dev->ops.aw_irq_en(aw_dev, AW_DEV_DISABLE);

	/* close interrupt */
	aw_dev_intpt_en(aw_dev, AW_DEV_DISABLE);

	for (i = 0; i < aw_dev->channel; i++)
		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->mute_switch[i], true);

	/* disable dsp */
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dsp_switch, false);

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->pdpa_switch, false);

	aw_dev_set_adr_fault(aw_dev, aw_dev->adr_fault_desc.i2c_enable);

	/* dsiable amppd */
	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->amp_power_switch, false);

	/*check interrupt*/
	int_st = aw_dev_sysint_check(aw_dev);
	if (int_st < 0) {
		/* system status unomaly */
		ret = aw85xxx_dev_get_prof_data(aw_dev, aw_dev->cur_prof, &prof_desc);
		if (ret == 0 && aw_dev->dsp_enabled)
			aw_dev_dsp_update(aw_dev, prof_desc->sec_desc, AW_UPDATA_EN_DSP_FW);
	}

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->power_switch, false);

	aw_dev_info(aw_dev->dev, "dev stop done");

	return 0;
}

int aw85xxx_dev_init(struct aw_device *aw_dev, struct aw_container *aw_cfg)
{
	int ret = -1;
	int i = 0;

	if (aw_dev == NULL || aw_cfg == NULL) {
		aw_pr_err("aw_dev is NULL or aw_cfg is NULL");
		return -ENOMEM;
	}

	ret = aw85xxx_dev_cfg_load(aw_dev, aw_cfg);
	if (ret < 0) {
		aw85xxx_dev_deinit(aw_dev);
		aw_dev_err(aw_dev->dev, "aw_dev acf parse failed");
		return -EINVAL;
	}

	aw_dev->cur_prof = aw_dev->prof_info.prof_desc[0].id;
	aw_dev->set_prof = aw_dev->prof_info.prof_desc[0].id;

	/* update fw /cfg / reg */
	ret = aw85xxx_dev_fw_update(aw_dev, AW_UPDATA_EN_DSP_FW | AW_UPDATA_EN_FORCE);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "fw update failed");
		return ret;
	}

	aw_dev_intpt_en(aw_dev, AW_DEV_DISABLE);

	for (i = 0; i < aw_dev->channel; i++)
		aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->mute_switch[i], true);

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dsp_switch, false);

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->pdpa_switch, false);

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->amp_power_switch, false);

	aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->power_switch, false);

	aw_dev_info(aw_dev->dev, "init done");

	return 0;
}

int aw85xxx_dev_deinit(struct aw_device *aw_dev)
{
	if (aw_dev == NULL)
		return -EINVAL;

	if (aw_dev->prof_info.prof_desc != NULL) {
		devm_kfree(aw_dev->dev, aw_dev->prof_info.prof_desc);
		aw_dev->prof_info.prof_desc = NULL;
	}
	aw_dev->prof_info.count = 0;
	return 0;
}

static int aw_dev_parse_ch_dt(struct aw_device *aw_dev)
{
	struct device_node *np = aw_dev->dev->of_node;
	struct aw_device *local_dev = NULL;
	struct list_head *dev_list = NULL;
	struct list_head *pos = NULL;
	uint32_t dev_num = 0;
	int ret = -1;

	ret = of_property_read_u32(np, "dev-num", &dev_num);
	if (ret < 0) {
		aw_dev_info(aw_dev->dev,
			"read dev-num failed,use default 0");
		dev_num = AW_DEV_DEFAULT_NUM;
	}

	/* when dev_num > 0, get dev list to compare */
	if (aw_dev->ops.aw_get_dev_num() > 0) {
		ret = aw85xxx_dev_get_list_head(&dev_list);
		if (ret) {
			aw_dev_err(aw_dev->dev, "get dev list failed");
			return -EINVAL;
		}
		list_for_each(pos, dev_list) {
			local_dev = container_of(pos, struct aw_device, list_node);
			if (local_dev->dev_num == dev_num) {
				aw_dev_err(local_dev->dev, "dev_num:%d already exists",
					dev_num);
				return -EINVAL;
			}
		}
	}

	aw_dev->dev_num = dev_num;

	aw_dev_dbg(aw_dev->dev, "read dev_num value is: %d",
			aw_dev->dev_num);

	return 0;
}

static void aw_dev_parse_clk_check_dt(struct aw_device* aw_dev)
{
	struct device_node *np = aw_dev->dev->of_node;
	aw_dev->pll_check_disable = of_property_read_bool(np, "pll-check-disable");
	if (aw_dev->pll_check_disable) {
		aw_dev_info(aw_dev->dev, "pll check disable");
	}
}

static int aw_dev_parse_dt(struct aw_device *aw_dev)
{
	int ret = -1;

	ret = aw_dev_parse_ch_dt(aw_dev);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "parse channel failed");
		return ret;
	}
	aw_dev_parse_clk_check_dt(aw_dev);
	return 0;
}

int aw85xxx_dev_probe(struct aw_device *aw_dev)
{
	int ret = -1;

	INIT_LIST_HEAD(&aw_dev->list_node);

	ret = aw_dev_parse_dt(aw_dev);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "device parse failed");
		return ret;
	}

	aw85xxx_monitor_init(&aw_dev->monitor_desc);

	aw85xxx_cali_init(&aw_dev->cali_desc);

	return 0;
}

int aw85xxx_dev_remove(struct aw_device *aw_dev)
{
	if (aw_dev == NULL)
		return -EINVAL;

	if (aw_dev->prof_info.prof_desc != NULL) {
		devm_kfree(aw_dev->dev, aw_dev->prof_info.prof_desc);
		aw_dev->prof_info.prof_desc = NULL;
	}
	aw_dev->prof_info.count = 0;

	aw85xxx_monitor_deinit(&aw_dev->monitor_desc);

	aw85xxx_cali_deinit(&aw_dev->cali_desc);

	return 0;
}

int aw85xxx_dev_get_list_head(struct list_head **head)
{
	if (list_empty(&g_dev_list))
		return -EINVAL;

	*head = &g_dev_list;

	return 0;
}

void aw85xxx_dev_add_list(struct aw_device *aw_dev)
{
	list_add(&aw_dev->list_node, &g_dev_list);
}

int aw85xxx_dev_switch_ctl(struct aw_device *aw_dev, struct aw_reg_fld *fld, bool flag)
{
	int ret = 0;
	uint16_t value = 0;

	if (fld->reg == AW_REG_NONE)
		goto EXIT;

	value = flag ? fld->enable << fld->start : fld->disable << fld->start;
	ret = aw_dev->ops.aw_reg_write_bits(aw_dev, fld->reg, ~AW_GET_MASK(fld->start, fld->len), value);

EXIT:
	return ret;
}

int aw85xxx_dev_switch_query(struct aw_device *aw_dev, struct aw_reg_fld *fld, bool *flag)
{
	int ret = 0;
	uint16_t reg_val = 0;

	if (fld->reg == AW_REG_NONE) {
		ret = -EINVAL;
		goto EXIT;
	}

	ret = aw_dev->ops.aw_reg_read(aw_dev, fld->reg, &reg_val);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "read switch failed");
		goto EXIT;
	}

	*flag = (reg_val & AW_GET_MASK(fld->start, fld->len)) == (fld->enable << fld->start);

EXIT:
	return ret;
}

int aw85xxx_dev_switch_check(struct aw_reg_fld *fld, uint16_t reg_val, bool *flag)
{
	*flag = ((reg_val & AW_GET_MASK(fld->start, fld->len)) >> fld->start) == fld->enable;

	return 0;
}

uint16_t aw85xxx_dev_switch_set(struct aw_reg_fld *fld, uint16_t reg_val, bool flag)
{
	return (reg_val & (~AW_GET_MASK(fld->start, fld->len))) | ((flag ? fld->enable : fld->disable) << fld->start);
}

static int aw_dev_set_params(struct aw_device *aw_dev, dev_params_t type, uint32_t *params, uint32_t len)
{
	uint8_t i = 0;
	int ret = 0;

	if ((params == NULL) || (len == 0)) {
		aw_dev_err(aw_dev->dev, "input params error");
		return -EINVAL;
	}

	switch (type) {
	case AW_DEV_VOLUME_PARAMS:
		ret = aw_dev_set_volume(aw_dev, params[0],0);
		break;

	case AW_DEV_HMUTE_PARAMS:
		for (i = 0; i < aw_dev->channel; i++) {
			if (aw_dev->mute_switch[i].invalid) {
				continue;
			}

			ret = aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->mute_switch[i], params[0]);
		}
		break;

	case AW_DEV_REALTIME_CRC_SET_PARAMS:
		ret = aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->rt_crc_desc.en_switch, params[0]);
		break;

	case AW_DEV_DSP_PARAMS:
		ret = aw85xxx_dev_switch_ctl(aw_dev, &aw_dev->dsp_switch, params[0]);
		break;

	case AW_DEV_INT_STATUS_PARAMS:
		aw_dev_clear_int_status(aw_dev);
		break;

	default:
		aw_dev_err(aw_dev->dev, "unsupported type:%d", type);
		return -EINVAL;
	}

	return ret;
}

static int aw_dev_get_params(struct aw_device *aw_dev, dev_params_t type, uint32_t *params, uint32_t len)
{
	int ret = 0;

	if ((params == NULL) || (len == 0)) {
		aw_dev_err(aw_dev->dev, "input params error");
		return -EINVAL;
	}

	switch (type) {
	case AW_DEV_VOLUME_PARAMS:
		aw_dev_get_volume(aw_dev, params, 0);
		break;

	case AW_DEV_PLL_PARAMS:
		ret = aw_dev_syspll_check(aw_dev);
		*params = ret < 0 ? false : true;
		break;

	case AW_DEV_WDT_PARAMS:
		ret = aw_dev_dsp_check(aw_dev);
		*params = ret < 0 ? false : true;
		break;

	case AW_DEV_HMUTE_PARAMS:
		ret = aw85xxx_dev_switch_query(aw_dev, &aw_dev->mute_switch[0], (bool *)&params[0]);
		break;

	case AW_DEV_BIN_RE_PARAMS:
		ret = aw85xxx_cali_get_cali_re(&aw_dev->cali_desc, params, AW_GET_RE_FROM_BIN);
		break;

	default:
		aw_dev_err(aw_dev->dev, "unsupported type:%d", type);
		return -EINVAL;
	}

	return 0;
}

int aw85xxx_device_params(
	struct aw_device *aw_dev, dev_params_t params_type, void *data, uint32_t size, params_option_t params_ops)
{
	int ret = 0;

	if (params_ops == AW_SET_DEV_PARAMS) {
		ret = aw_dev_set_params(aw_dev, params_type, (uint32_t *)data, size);
	} else if (params_ops == AW_GET_DEV_PARAMS) {
		ret = aw_dev_get_params(aw_dev, params_type, (uint32_t *)data, size);
	} else {
		aw_dev_err(aw_dev->dev, "unsupported params_ops:%d", params_ops);
		ret = -EINVAL;
	}

	return ret;
}
