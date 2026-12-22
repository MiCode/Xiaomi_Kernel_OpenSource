// SPDX-License-Identifier: GPL-2.0
/* aw85xxx_init.c   aw85xxx codec driver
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
#include "aw85xxx_data_type.h"
#include "aw85xxx_device.h"
#include "aw85xxx.h"
#include "aw85xxx_log.h"
extern int aw85xxx_pvdd_flag;
static int aw85xxx_dev_reg_read(struct aw_device *aw_dev,
			uint8_t reg_addr, uint16_t *reg_data)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	return aw85xxx_reg_read(aw85xxx, reg_addr, reg_data);
}

static int aw85xxx_dev_reg_write(struct aw_device *aw_dev,
			uint8_t reg_addr, uint16_t reg_data)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	return aw85xxx_reg_write(aw85xxx, reg_addr, reg_data);
}

static int aw85xxx_dev_reg_write_bits(struct aw_device *aw_dev,
			uint8_t reg_addr, uint16_t mask, uint16_t reg_data)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	return aw85xxx_reg_write_bits(aw85xxx, reg_addr, mask, reg_data);
}

static int aw85xxx_dev_dsp_write_bits(struct aw_device *aw_dev,
	uint16_t dsp_addr, uint32_t dsp_mask, uint32_t dsp_data, uint8_t data_type)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	return aw85xxx_dsp_write_bits(aw85xxx, dsp_addr, dsp_mask, dsp_data, data_type);
}

static int aw85xxx_dev_dsp_write(struct aw_device *aw_dev,
		 uint16_t dsp_addr, uint32_t dsp_data, uint8_t data_type)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	return aw85xxx_dsp_write(aw85xxx, dsp_addr, dsp_data, data_type);
}

static int aw85xxx_dev_dsp_read(struct aw_device *aw_dev,
		 uint16_t dsp_addr, uint32_t *dsp_data, uint8_t data_type)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	return aw85xxx_dsp_read(aw85xxx, dsp_addr, dsp_data, data_type);
}

static int aw85xxx_dev_dsp_dump(struct aw_device *aw_dev, unsigned int dsp_madd_reg, unsigned int dsp_mdat_reg,
	unsigned int base_addr, uint32_t data_len, char *head_name)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	return aw85xxx_dsp_dump(aw85xxx, dsp_madd_reg, dsp_mdat_reg, base_addr, data_len, head_name);
}

static int aw85xxx_dev_dsp_writes(struct aw_device *aw_dev, unsigned int dsp_madd_reg, unsigned int dsp_mdat_reg,
		uint8_t *data, uint32_t len, uint16_t base)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	return aw85xxx_dsp_writes(aw85xxx, dsp_madd_reg, dsp_mdat_reg, data, len, base);
}

static void aw85xxx_dev_irq_en(struct aw_device *aw_dev, bool irq_en)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_dev->private_data;

	return aw85xxx_irq_en(aw85xxx, irq_en);
}

static unsigned int aw85xxx_dev_vol_reg_val_to_db(unsigned int value)
{
	return value;
}

static uint16_t aw85xxx_dev_vol_db_val_to_reg(uint16_t value)
{
	return value;
}

static int aw85xxx_dev_basic_init(struct aw_device *aw_pa)
{
	struct aw85xxx *aw85xxx = (struct aw85xxx *)aw_pa->private_data;
	uint8_t i = 0;

	aw_pa->prof_info.prof_desc = NULL;
	aw_pa->prof_info.count = 0;
	aw_pa->prof_info.prof_type = AW_DEV_NONE_TYPE_ID;
	aw_pa->dev_num = 0;
	aw_pa->i2c = aw85xxx->i2c;
	aw_pa->fw_status = AW_DEV_FW_LOAD_FAILED;

	aw_pa->mark = 0;
	aw_pa->chip_id = aw85xxx->chip_id;
	aw_pa->dev = aw85xxx->dev;
	aw_pa->ops.aw_get_version = aw85xxx_get_version;
	aw_pa->ops.aw_get_dev_num = aw85xxx_get_dev_num;

	aw_pa->ops.aw_reg_read = aw85xxx_dev_reg_read;
	aw_pa->ops.aw_reg_write = aw85xxx_dev_reg_write;
	aw_pa->ops.aw_reg_write_bits = aw85xxx_dev_reg_write_bits;

	aw_pa->ops.aw_dsp_read = aw85xxx_dev_dsp_read;
	aw_pa->ops.aw_dsp_write = aw85xxx_dev_dsp_write;
	aw_pa->ops.aw_dsp_write_bits = aw85xxx_dev_dsp_write_bits;
	aw_pa->ops.aw_dsp_dump = aw85xxx_dev_dsp_dump;
	aw_pa->ops.aw_dsp_writes = aw85xxx_dev_dsp_writes;

	aw_pa->ops.aw_irq_en = aw85xxx_dev_irq_en;

	aw_pa->ops.aw_reg_val_to_db = aw85xxx_dev_vol_reg_val_to_db;
	aw_pa->ops.aw_db_val_to_reg = aw85xxx_dev_vol_db_val_to_reg;

	aw_pa->dsp_mem_desc.madd_reg = AW85XXX_DSPMADD_REG;
	aw_pa->dsp_mem_desc.mdat_reg = AW85XXX_DSPMDAT_REG;

	aw_pa->sysst_desc.reg = AW85XXX_SYSST_REG;
	aw_pa->sysst_desc.st_check = AW85XXX_ST_CHECK_VALUE;
	aw_pa->sysst_desc.pll_check = AW85XXX_PLL_CHECK_VALUE;
	aw_pa->sysst_desc.dsp_check = AW85XXX_DSPS_DISABLE_VALUE;
	aw_pa->sysst_desc.dsp_mask = AW85XXX_DSPS_MASK;

	aw_pa->int_desc.mask_reg = AW85XXX_SYSINTM_REG;
	aw_pa->int_desc.mask_default = AW85XXX_SYSINTM_DEFAULT;
	aw_pa->int_desc.int_mask = AW85XXX_SYSINTM_DEFAULT;
	aw_pa->int_desc.st_reg = AW85XXX_SYSINT_REG;
	aw_pa->int_desc.intst_mask = AW85XXX_SYSINT_CHECK_MASK;
	aw_pa->int_desc.input_chk_mask = AW85XXX_SYSINT_INPUT_CHECK_MASK;
	aw_pa->int_desc.input_chk_val = AW85XXX_SYSINT_INPUT_CHECK_VALUE;

	aw_pa->power_switch.reg = AW85XXX_SYSCTRL_REG;
	aw_pa->power_switch.start = AW85XXX_PWDN_START;
	aw_pa->power_switch.len = AW85XXX_PWDN_LEN;
	aw_pa->power_switch.enable = AW85XXX_PWDN_DISABLE;
	aw_pa->power_switch.disable = AW85XXX_PWDN_ENABLE;

	aw_pa->amp_power_switch.reg = AW85XXX_SYSCTRL_REG;
	aw_pa->amp_power_switch.start = AW85XXX_AMPPD_START;
	aw_pa->amp_power_switch.len = AW85XXX_AMPPD_LEN;
	aw_pa->amp_power_switch.enable = AW85XXX_AMPPD_DISABLE;
	aw_pa->amp_power_switch.disable = AW85XXX_AMPPD_ENABLE;

	aw_pa->dsp_switch.reg = AW85XXX_SYSCTRL_REG;
	aw_pa->dsp_switch.start = AW85XXX_DSPBY_START;
	aw_pa->dsp_switch.len = AW85XXX_DSPBY_LEN;
	aw_pa->dsp_switch.enable = AW85XXX_DSPBY_DISABLE;
	aw_pa->dsp_switch.disable = AW85XXX_DSPBY_ENABLE;

	for (i = 0; i < AW_MAX_CHANNEL; i++) {
		aw_pa->mute_switch[i].reg = AW85XXX_SYSCTRL_REG;
		aw_pa->mute_switch[i].len = AW85XXX_HMUTE_LEN;
		aw_pa->mute_switch[i].enable = AW85XXX_HMUTE_ENABLE;
		aw_pa->mute_switch[i].disable = AW85XXX_HMUTE_DISABLE;
	}

	aw_pa->pll_switch.start = AW85XXX_MEM_CLKSEL_START;
	aw_pa->pll_switch.len = AW85XXX_MEM_CLKSEL_LEN;
	aw_pa->pll_switch.enable = AW85XXX_MEM_CLKSEL_DAP;
	aw_pa->pll_switch.disable = AW85XXX_MEM_CLKSEL_OSC;

	aw_pa->dither_switch.start = AW85XXX_DITHER_EN_START;
	aw_pa->dither_switch.len = AW85XXX_DITHER_EN_LEN;
	aw_pa->dither_switch.enable = AW85XXX_DITHER_EN_ENABLE;
	aw_pa->dither_switch.disable = AW85XXX_DITHER_EN_DISABLE;

	aw_pa->watch_dog_desc.reg = AW85XXX_WDT_REG;
	aw_pa->watch_dog_desc.start = AW85XXX_WDT_CNT_START;
	aw_pa->watch_dog_desc.len = AW85XXX_WDT_CNT_LEN;

	aw_pa->volume_desc.reg = AW85XXX_SYSCTRL2_REG;
	aw_pa->volume_desc.mask = AW85XXX_VOL_MASK;
	aw_pa->volume_desc.shift = AW85XXX_VOL_START;
	aw_pa->volume_desc.mute_val = AW85XXX_VOL_MUTE_VALUE;
	aw_pa->volume_desc.max_val = AW85XXX_VOL_DEFAULT_VALUE;
	aw_pa->volume_desc.ctl_val = AW85XXX_VOL_DEFAULT_VALUE;

	aw_pa->volume_b_desc.reg = AW_REG_NONE;

	aw_pa->pdpa_switch.reg = AW_REG_NONE;
	aw_pa->pdpa_switch.reg = AW_REG_NONE;
	aw_pa->adr_fault_desc.reg = AW_REG_NONE;
	aw_pa->gvdd_desc.reg = AW_REG_NONE;
	aw_pa->avdd_desc.reg = AW_REG_NONE;
	aw_pa->sram_wp_switch.reg = AW_REG_NONE;
	aw_pa->prot_rst_switch.reg = AW_REG_NONE;
	aw_pa->pwm_ctrl_oen.reg = AW_REG_NONE;
	aw_pa->ptc_switch.reg = AW_REG_NONE;
	aw_pa->crc_desc.fw_version_reg = AW_REG_NONE;
	aw_pa->crc_desc.dsp_crc_reg = AW_REG_NONE;

	aw_pa->cali_desc.enabled = false;
	aw_pa->cali_desc.re_switch.reg = AW85XXX_CRCCTRL_REG;
	aw_pa->cali_desc.re_switch.start = AW85XXX_RECAL_FLAG_START;
	aw_pa->cali_desc.re_switch.len = AW85XXX_RECAL_FLAG_LEN;
	aw_pa->cali_desc.re_switch.enable = AW85XXX_RECAL_FLAG_ENABLE;
	aw_pa->cali_desc.re_switch.disable = AW85XXX_RECAL_FLAG_DISABLE;
	aw_pa->cali_desc.f0_switch.reg = AW85XXX_CRCCTRL_REG;
	aw_pa->cali_desc.f0_switch.start = AW85XXX_F0CAL_FLAG_START;
	aw_pa->cali_desc.f0_switch.len = AW85XXX_F0CAL_FLAG_LEN;
	aw_pa->cali_desc.f0_switch.enable = AW85XXX_F0CAL_FLAG_ENABLE;
	aw_pa->cali_desc.f0_switch.disable = AW85XXX_F0CAL_FLAG_DISABLE;
	aw_pa->cali_desc.dsp_vol_desc.reg = AW85XXX_DSPCFG_REG;
	aw_pa->cali_desc.dsp_vol_desc.mask = AW85XXX_DSP_VOL_MASK;
	aw_pa->cali_desc.dsp_vol_desc.mute_st = AW85XXX_DSP_VOL_MUTE_VALUE;
	aw_pa->cali_desc.dsp_vol_desc.noise_st = AW85XXX_DSP_VOL_NOISE_VALUE;

	return 0;
}

static int aw85xxx_dev_common_init(struct aw_device *aw_pa, const struct aw_dev_property *property)
{
	return 0;
}

static int aw85xxx_pid_21139_init(struct aw_device *aw_pa, uint16_t model)
{
	bool with_f = false;

	model = (model & (~AW_PID_21139_VERISION_STA_MASK)) >> AW_PID_21139_VERISION_STA_START_BIT;
	with_f = model == 5;

	aw_pa->channel = 2;
	aw_pa->reg_max = AW_PID_21139_REG_MAX;

	aw_pa->i2c_switch.reg = AW_REG_NONE;

	aw_pa->dsp_mem_desc.rom_check_addr = AW_PID_21139_DSP_ROM_CHECK_ADDR;
	aw_pa->dsp_mem_desc.rom_check_data = AW_PID_21139_DSP_ROM_CHECK_DATA;
	aw_pa->dsp_mem_desc.rom_data_type = AW_DSP_32_DATA;

	aw_pa->sysst_desc.ana_check = AW_PID_21139_ANA_READYS_ANAREADY_VALUE;
	aw_pa->sysst_desc.ana_mask = AW_PID_21139_ANA_READYS_MASK;

	aw_pa->int_desc.input_chk_mask = AW_PID_21139_INPUT_CHK_MASK;
	aw_pa->int_desc.input_chk_val = AW_PID_21139_INPUT_CHK_VALUE;

	aw_pa->mute_switch[0].start = AW_PID_21139_HMUTEA_START;
	aw_pa->mute_switch[1].start = AW_PID_21139_HMUTEB_START;

	aw_pa->pll_switch.reg = AW_PID_21139_DBGCTRL_REG;

	aw_pa->dither_switch.reg = AW_PID_21139_DBGCTRL_REG;

	aw_pa->prot_rst_switch.reg = AW_PID_21139_PROTECT_LOG1_REG;
	aw_pa->prot_rst_switch.start = AW_PID_21139_PR_PRT_RESET_START_BIT;
	aw_pa->prot_rst_switch.len = AW_PID_21139_PR_PRT_RESET_BITS_LEN;
	aw_pa->prot_rst_switch.enable = AW_PID_21139_PR_PRT_RESET_RESET;
	aw_pa->prot_rst_switch.disable = AW_PID_21139_PR_PRT_RESET_NORMAL;

	aw_pa->ocslow_switch.reg = AW_PID_21139_DC_DRIVER_REG;
	aw_pa->ocslow_switch.start = AW_PID_21139_PR_OC_SLOW_PULL_START_BIT;
	aw_pa->ocslow_switch.len = AW_PID_21139_PR_OC_SLOW_PULL_BITS_LEN;
	aw_pa->ocslow_switch.enable = AW_PID_21139_PR_OC_SLOW_PULL_NORMAL_VALUE;
	aw_pa->ocslow_switch.disable = AW_PID_21139_PR_OC_SLOW_PULL_DEFAULT_VALUE;

	aw_pa->pdpa_switch.reg = AW_PID_21139_PROTECT_LOG1_REG;
	aw_pa->pdpa_switch.start = AW_PID_21139_PR_PD_PA_START_BIT;
	aw_pa->pdpa_switch.len = AW_PID_21139_PR_PD_PA_BITS_LEN;
	aw_pa->pdpa_switch.enable = AW_PID_21139_PR_PD_PA_NORMAL_OPERATION_VALUE;
	aw_pa->pdpa_switch.disable = AW_PID_21139_PR_PD_PA_CLOSE_VALUE;

	aw_pa->crc_desc.type = AW_HW_CRC_CHECK;
	aw_pa->crc_desc.en_switch.reg = AW85XXX_CRCCTRL_REG;
	aw_pa->crc_desc.en_switch.start = AW_PID_21139_CRC_EN_START_BIT;
	aw_pa->crc_desc.en_switch.len = AW_PID_21139_CRC_EN_BITS_LEN;
	aw_pa->crc_desc.en_switch.enable = AW_PID_21139_CRC_EN_ENABLE;
	aw_pa->crc_desc.en_switch.disable = AW_PID_21139_CRC_EN_DISABLE;
	aw_pa->crc_desc.chk_status.reg = AW_PID_21139_HAGCST_REG;
	aw_pa->crc_desc.chk_status.start = AW_PID_21139_CRC_CHECK_START;
	aw_pa->crc_desc.chk_status.len = AW_PID_21139_CRC_CHECK_SLEN;
	aw_pa->crc_desc.chk_status.enable = AW_PID_21139_CRC_CHECK_PASS;
	aw_pa->crc_desc.fw_version_reg = AW_PID_21139_CRC_FW_VERSION_REG;
	aw_pa->crc_desc.dsp_crc_reg = AW_PID_21139_CRRADR_REG;

	aw_pa->rt_crc_desc.en_switch.reg = AW_PID_21139_DSP_CRC_ENABLE_ADDR;
	aw_pa->rt_crc_desc.en_switch.data_type = AW_DSP_16_DATA;
	aw_pa->rt_crc_desc.en_switch.start = AW_PID_21139_DSP_CRC_ENABLE_START_BIT;
	aw_pa->rt_crc_desc.en_switch.len = AW_PID_21139_DSP_CRC_ENABLE_LEN;
	aw_pa->rt_crc_desc.en_switch.enable = AW_PID_21139_DSP_CRC_ENABLE;
	aw_pa->rt_crc_desc.en_switch.disable = AW_PID_21139_DSP_CRC_DISABLE;
	aw_pa->rt_crc_desc.chk_switch.reg = AW_PID_21139_CRC_REALTIME_CHECK_ADDR;
	aw_pa->rt_crc_desc.chk_switch.data_type = AW_DSP_16_DATA;
	aw_pa->rt_crc_desc.chk_switch.start = AW_PID_21139_CRC_REALTIME_CHECK_START_BIT;
	aw_pa->rt_crc_desc.chk_switch.len = AW_PID_21139_CRC_REALTIME_CHECK_LEN;
	aw_pa->rt_crc_desc.chk_switch.enable = AW_PID_21139_CRC_REALTIME_CHECK_ABNORMAL;
	aw_pa->rt_crc_desc.chk_switch.disable = AW_PID_21139_CRC_REALTIME_CHECK_NORMAL;

	aw_pa->gvdd_desc.reg = AW_PID_21139_BIASVDD1_REG;
	aw_pa->gvdd_desc.mask = AW_PID_21139_PR_TRIM_LDO_GVDD_MASK;
	aw_pa->gvdd_desc.init_value = AW_PID_21139_PR_TRIM_LDO_GVDD_INIT;
	aw_pa->gvdd_desc.set_value = AW_PID_21139_PR_TRIM_LDO_GVDD_SET;

	if (with_f) {
		aw_pa->adr_fault_desc.reg = AW_PID_21139_GPIO_REG;
		aw_pa->adr_fault_desc.mask = AW_PID_21139_PR_ADR_FAULT_MASK;
		aw_pa->adr_fault_desc.shift = AW_PID_21139_PR_ADR_FAULT_START_BIT;
		aw_pa->adr_fault_desc.i2c_enable = AW_PID_21139_PR_ADR_FAULT_I2C_VALUE;
		aw_pa->adr_fault_desc.fault_enable = AW_PID_21139_PR_ADR_FAULT_FAULT_VALUE;

		aw_pa->avdd_desc.reg = AW_PID_21139_BIASVDD2_REG;
		aw_pa->avdd_desc.mask = AW_PID_21139_PR_TRIM_LDO_AVDD_MASK;
		aw_pa->avdd_desc.init_value = AW_PID_21139_PR_TRIM_LDO_AVDD_INIT;
		aw_pa->avdd_desc.set_value = AW_PID_21139_PR_TRIM_LDO_AVDD_SET;
	}

	aw_pa->monitor_desc.dsp_monitor_desc.ex_temp_reg = AW_REG_NONE;
	aw_pa->monitor_desc.dsp_monitor_desc.ex_temp_en_reg = AW_REG_NONE;
	aw_pa->monitor_desc.dsp_monitor_desc.temp_reg = AW_REG_NONE;
	aw_pa->monitor_desc.dsp_monitor_desc.volt_reg = AW_REG_NONE;
	aw_pa->monitor_desc.hw_monitor_desc.reg = AW_REG_NONE;

	aw_pa->dsp_st_desc.reg_s1 = AW_PID_21139_DSP_ST_S1;
	aw_pa->dsp_st_desc.reg_e1 = AW_PID_21139_DSP_ST_E1;
	aw_pa->dsp_st_desc.reg_s2 = 0;
	aw_pa->dsp_st_desc.reg_e2 = 0;

	return 0;
}

static int aw85xxx_pid_2321_init(struct aw_device *aw_pa, uint16_t model)
{
	bool wp = false;

	model = (model & AW_GET_MASK(AW_PID_2321_VERSION_START, AW_PID_2321_VERSION_LEN)) >> AW_PID_2321_VERSION_START;
#ifdef AW85XXX_WITHOUT_DEBUG
	wp = true;
#elif defined(AW85XXX_WITH_DEBUG)
	wp = false;
#else
	wp = (model == 1) || (model == 3) || (model == 5) || (model == 6) || (model == 7);
#endif

	if (model == 3) {
		aw_pa->mark = AW_DEV_MARK_BASE;
	} else if (model == 5) {
		aw_pa->mark = AW_DEV_MARK_BASE + 1;
	} else if (model == 6) {
		aw_pa->mark = AW_DEV_MARK_BASE + 2;
	}

	aw_pa->channel = 1;
	aw_pa->reg_max = AW_PID_2321_REG_MAX;

	aw_pa->i2c_switch.reg = AW85XXX_SYSCTRL_REG;
	aw_pa->i2c_switch.start = AW_PID_2321_I2C_EN_START;
	aw_pa->i2c_switch.len = AW_PID_2321_I2C_EN_LEN;
	aw_pa->i2c_switch.enable = AW_PID_2321_I2C_EN_ENABLE;
	aw_pa->i2c_switch.disable = AW_PID_2321_I2C_EN_DISABLE;

	aw_pa->dsp_mem_desc.rom_check_addr = AW_PID_2321_DSP_ROM_CHECK_ADDR;
	aw_pa->dsp_mem_desc.rom_check_data = AW_PID_2321_DSP_ROM_CHECK_DATA;
	aw_pa->dsp_mem_desc.rom_data_type = AW_DSP_32_DATA;

	aw_pa->sysst_desc.ana_check = 0;
	aw_pa->sysst_desc.ana_mask = 0xFFFF;

	aw_pa->mute_switch[0].start = AW_PID_2321_HMUTE_START;

	aw_pa->pll_switch.reg = AW_PID_2321_DBGCTRL1_REG;

	aw_pa->dither_switch.reg = AW_PID_2321_DBGCTRL1_REG;

	aw_pa->crc_desc.type = AW_SCRC_CHECK;
	aw_pa->crc_desc.en_switch.reg = AW85XXX_CRCCTRL_REG;
	aw_pa->crc_desc.en_switch.start = AW_PID_2321_SCRC_EN_START;
	aw_pa->crc_desc.en_switch.len = AW_PID_2321_SCRC_EN_LEN;
	aw_pa->crc_desc.en_switch.enable = AW_PID_2321_SCRC_EN_ENABLE;
	aw_pa->crc_desc.en_switch.disable = AW_PID_2321_SCRC_EN_DISABLE;
	aw_pa->crc_desc.chk_status.reg = AW_PID_2321_MEMTEST_REG;
	aw_pa->crc_desc.chk_status.start = AW_PID_2321_SCRC_CHECK_START;
	aw_pa->crc_desc.chk_status.len = AW_PID_2321_SCRC_CHECK_LEN;
	aw_pa->crc_desc.chk_status.enable = AW_PID_2321_SCRC_CHECK_PASS;

	aw_pa->rt_crc_desc.en_switch.reg = AW_PID_2321_CRCCTRL_REG;
	aw_pa->rt_crc_desc.en_switch.start = AW_PID_2321_SCRC_EN_START;
	aw_pa->rt_crc_desc.en_switch.len = AW_PID_2321_SCRC_EN_LEN;
	aw_pa->rt_crc_desc.en_switch.enable = AW_PID_2321_SCRC_EN_ENABLE;
	aw_pa->rt_crc_desc.en_switch.disable = AW_PID_2321_SCRC_EN_DISABLE;
	aw_pa->rt_crc_desc.chk_switch.reg = AW85XXX_SYSST_REG;
	aw_pa->rt_crc_desc.chk_switch.start = AW_PID_2321_CRCS_START;
	aw_pa->rt_crc_desc.chk_switch.len = AW_PID_2321_CRCS_LEN;
	aw_pa->rt_crc_desc.chk_switch.enable = AW_PID_2321_CRCS_ENABLE;
	aw_pa->rt_crc_desc.chk_switch.disable = AW_PID_2321_CRCS_DISABLE;

	aw_pa->pwm_ctrl_oen.reg = AW_PID_2321_SYSCFG2_REG;
	aw_pa->pwm_ctrl_oen.start = AW_PID_2321_PWM_CTRL_OEN_START;
	aw_pa->pwm_ctrl_oen.len = AW_PID_2321_PWM_CTRL_OEN_LEN;
	aw_pa->pwm_ctrl_oen.enable = AW_PID_2321_PWM_CTRL_OEN_ENABLE;
	aw_pa->pwm_ctrl_oen.disable = AW_PID_2321_PWM_CTRL_OEN_DISABLE;

	if (aw85xxx_pvdd_flag == 0){
		aw_pa->monitor_desc.voltage_desc.reg = AW_PID_2321_PVDDL_REG;
		aw_pa->monitor_desc.voltage_desc.mask = AW_PID_2321_PVDDL_REG_MASK;
		aw_pa->monitor_desc.voltage_desc.vbat_range = AW_PID_2321_PVDDL_RANGE;
		aw_pa->monitor_desc.voltage_desc.int_bit = AW_PID_2321_PVDDL_INT_10BIT;	
	}
	else{
		aw_pa->monitor_desc.voltage_desc.reg = AW_PID_2321_PVDDH_REG;
		aw_pa->monitor_desc.voltage_desc.mask = AW_PID_2321_PVDDH_REG_MASK;
		aw_pa->monitor_desc.voltage_desc.vbat_range = AW_PID_2321_PVDDH_RANGE;
		aw_pa->monitor_desc.voltage_desc.int_bit = AW_PID_2321_PVDDH_INT_10BIT;
	}

	aw_pa->monitor_desc.temp_desc.reg = AW_PID_2321_TEMP_REG;
	aw_pa->monitor_desc.temp_desc.sign_mask = AW_PID_2321_SIGN_MASK;
	aw_pa->monitor_desc.temp_desc.neg_mask = AW_PID_2321_NEG_MASK;

	aw_pa->monitor_desc.vmax_desc.dsp_reg = AW_PID_2321_DSP_REG_VMAX;
	aw_pa->monitor_desc.vmax_desc.data_type = AW_DSP_16_DATA;

	aw_pa->monitor_desc.dsp_monitor_desc.ex_temp_reg = AW_PID_2321_EXTERN_TEMP_DSP;
	aw_pa->monitor_desc.dsp_monitor_desc.ex_temp_reg_type = AW_DSP_16_DATA;
	aw_pa->monitor_desc.dsp_monitor_desc.ex_temp_en_reg = AW_PID_2321_MONITOR_TEMP_DSP;
	aw_pa->monitor_desc.dsp_monitor_desc.ex_temp_en_mask = AW_PID_2321_MONITOR_EXTERN_TEMP_EN_MASK;
	aw_pa->monitor_desc.dsp_monitor_desc.ex_temp_en_reg_type = AW_DSP_16_DATA;
	aw_pa->monitor_desc.dsp_monitor_desc.temp_reg = AW_PID_2321_MONITOR_TEMP_DSP;
	aw_pa->monitor_desc.dsp_monitor_desc.temp_en_mask = AW_PID_2321_MONITOR_TEMP_EN_MASK;
	aw_pa->monitor_desc.dsp_monitor_desc.temp_reg_type = AW_DSP_16_DATA;
	aw_pa->monitor_desc.dsp_monitor_desc.volt_reg = AW_PID_2321_MONITOR_VOLT_DSP;
	aw_pa->monitor_desc.dsp_monitor_desc.volt_en_mask = AW_PID_2321_MONITOR_VOLT_EN_MASK;
	aw_pa->monitor_desc.dsp_monitor_desc.volt_reg_type = AW_DSP_16_DATA;
	aw_pa->monitor_desc.hw_monitor_desc.reg = AW_REG_NONE;

	if (wp) {
		aw_pa->ptc_switch.reg = AW_PID_2321_NONPTC_DSP;
		aw_pa->ptc_switch.data_type = AW_DSP_16_DATA;
		aw_pa->ptc_switch.start = AW_PID_2321_NONPTC_START;
		aw_pa->ptc_switch.len = AW_PID_2321_NONPTC_LEN;
		aw_pa->ptc_switch.enable = AW_PID_2321_NONPTC_ENABLE;
		aw_pa->ptc_switch.disable = AW_PID_2321_NONPTC_DISABLE;

		aw_pa->sram_wp_switch.reg = AW_PID_2321_CRCCTRL_REG;
		aw_pa->sram_wp_switch.start = AW_PID_2321_SRAM_WP_BYP_START;
		aw_pa->sram_wp_switch.len = AW_PID_2321_SRAM_WP_BYP_LEN;
		aw_pa->sram_wp_switch.enable = AW_PID_2321_SRAM_WP_BYP_PROTECT;
		aw_pa->sram_wp_switch.disable = AW_PID_2321_SRAM_WP_BYP_BYPASS;
	} else {
		aw_pa->ptc_switch.reg = AW_PID_2321_PTC_DSP;
		aw_pa->ptc_switch.data_type = AW_DSP_32_DATA;
		aw_pa->ptc_switch.start = AW_PID_2321_PTC_START;
		aw_pa->ptc_switch.len = AW_PID_2321_PTC_LEN;
		aw_pa->ptc_switch.enable = AW_PID_2321_PTC_ENABLE;
		aw_pa->ptc_switch.disable = AW_PID_2321_PTC_DISABLE;

		aw_pa->cali_desc.enabled = true;
		aw_pa->cali_desc.noise_switch.reg = AW_PID_2321_GLBCFG3_DSP;
		aw_pa->cali_desc.noise_switch.data_type = AW_DSP_16_DATA;
		aw_pa->cali_desc.noise_switch.start = AW_PID_2321_WHITE_NOISE_START;
		aw_pa->cali_desc.noise_switch.len = AW_PID_2321_WHITE_NOISE_LEN;
		aw_pa->cali_desc.noise_switch.enable = AW_PID_2321_WHITE_NOISE_ENABLE;
		aw_pa->cali_desc.noise_switch.disable = AW_PID_2321_WHITE_NOISE_DISABLE;
		aw_pa->cali_desc.iv_desc.reg = AW_PID_2321_ASR1_REG;
		aw_pa->cali_desc.iv_desc.start = AW_PID_2321_REABS_START;
		aw_pa->cali_desc.iv_desc.len = AW_PID_2321_REABS_LEN;
		aw_pa->cali_desc.iv_desc.enable = AW_PID_2321_REABS_ENABLE;
		aw_pa->cali_desc.iv_desc.disable = AW_PID_2321_REABS_DISABLE;
		aw_pa->cali_desc.f0_desc.reg = AW_PID_2321_F0_DSP;
		aw_pa->cali_desc.f0_desc.data_type = AW_DSP_16_DATA;
		aw_pa->cali_desc.f0_desc.start = AW_PID_2321_F0_START;
		aw_pa->cali_desc.q_desc.reg = AW_PID_2321_Q_DSP;
		aw_pa->cali_desc.q_desc.data_type = AW_DSP_16_DATA;
		aw_pa->cali_desc.q_desc.start = AW_PID_2321_Q_START;
		aw_pa->cali_desc.dsp_re_desc.reg = AW_PID_2321_RE_DSP;
		aw_pa->cali_desc.dsp_re_desc.data_type = AW_DSP_16_DATA;
		aw_pa->cali_desc.dsp_re_desc.start = AW_PID_2321_RE_START;
		aw_pa->cali_desc.r0_desc.reg = AW_PID_2321_R0_DSP;
		aw_pa->cali_desc.r0_desc.data_type = AW_DSP_16_DATA;
		aw_pa->cali_desc.r0_desc.start = AW_PID_2321_R0_START;
		aw_pa->cali_desc.spkr_temp_desc.reg = AW_PID_2321_ASR2_REG;
		aw_pa->cali_desc.re_desc.high_reg = AW_PID_2321_ACR1_REG;
		aw_pa->cali_desc.re_desc.low_reg = AW_PID_2321_ACR2_REG;
		aw_pa->cali_desc.re_desc.shift = AW_PID_2321_DSP_RE_SHIFT;
		aw_pa->cali_desc.dsm_zth_desc.reg = AW_PID_2321_DACCFG7_REG;
		aw_pa->cali_desc.dsm_zth_desc.mask = AW_PID_2321_DSMZTH_MASK;
		aw_pa->cali_desc.dsm_zth_desc.reset = AW_PID_2321_DSMZTH_RESET_VALUE;
	}

	aw_pa->dsp_st_desc.reg_s1 = AW_PID_2321_DSP_ST_S1;
	aw_pa->dsp_st_desc.reg_e1 = AW_PID_2321_DSP_ST_E1;
	aw_pa->dsp_st_desc.reg_s2 = AW_PID_2321_DSP_ST_S2;
	aw_pa->dsp_st_desc.reg_e2 = AW_PID_2321_DSP_ST_E2;

	if (model == 0 || model == 1 || model == 4 || model == 7) {
		uint16_t data = 0;

		aw85xxx_dev_switch_ctl(aw_pa, &aw_pa->i2c_switch, true);
		aw85xxx_dev_switch_ctl(aw_pa, &aw_pa->power_switch, true);
		aw85xxx_dev_switch_ctl(aw_pa, &aw_pa->pll_switch, false);
		aw85xxx_dev_reg_write(aw_pa, 0x40, AW_PID_2321_DSP_MARK);
		aw85xxx_dev_reg_read(aw_pa, 0x41, &data);
		if (data == AW_PID_2321_VERSION_MARK_1) {
			aw_pa->mark = AW_DEV_MARK_BASE + 1;
		} else if (data == AW_PID_2321_VERSION_MARK_2) {
			aw_pa->mark = AW_DEV_MARK_BASE + 2;
		}
		aw85xxx_dev_switch_ctl(aw_pa, &aw_pa->pll_switch, true);
		aw85xxx_dev_switch_ctl(aw_pa, &aw_pa->power_switch, false);
	}

	return 0;
}

static int aw85xxx_pid_2322_init(struct aw_device *aw_pa, uint16_t model)
{
	aw_pa->channel = 2;
	aw_pa->reg_max = AW_PID_2322_REG_MAX;

	aw_pa->i2c_switch.reg = AW_REG_NONE;

	aw_pa->dsp_mem_desc.rom_check_addr = AW_PID_2322_DSP_ROM_CHECK_ADDR;
	aw_pa->dsp_mem_desc.rom_check_data = AW_PID_2322_DSP_ROM_CHECK_DATA;
	aw_pa->dsp_mem_desc.rom_data_type = AW_DSP_32_DATA;

	aw_pa->sysst_desc.ana_check = 0;
	aw_pa->sysst_desc.ana_mask = 0xFFFF;

	aw_pa->mute_switch[0].start = AW_PID_2322_HMUTEA_START;
	aw_pa->mute_switch[1].start = AW_PID_2322_HMUTEB_START;

	aw_pa->pll_switch.reg = AW_PID_2322_DBGCTRL_REG;

	aw_pa->dither_switch.reg = AW_PID_2322_DBGCTRL_REG;

	aw_pa->ocslow_switch.reg = AW_REG_NONE;

	aw_pa->pdpa_switch.reg = AW_PID_2322_PROTECT_LOG1_REG;
	aw_pa->pdpa_switch.start = AW_PID_2322_PR_PD_PA_START_BIT;
	aw_pa->pdpa_switch.len = AW_PID_2322_PR_PD_PA_BITS_LEN;
	aw_pa->pdpa_switch.enable = AW_PID_2322_PR_PD_PA_NORMAL_OPERATION_VALUE;
	aw_pa->pdpa_switch.disable = AW_PID_2322_PR_PD_PA_CLOSE_VALUE;

	aw_pa->crc_desc.type = AW_HW_CRC_CHECK;
	aw_pa->crc_desc.en_switch.reg = AW85XXX_CRCCTRL_REG;
	aw_pa->crc_desc.en_switch.start = AW_PID_2322_CRC_EN_START_BIT;
	aw_pa->crc_desc.en_switch.len = AW_PID_2322_CRC_EN_BITS_LEN;
	aw_pa->crc_desc.en_switch.enable = AW_PID_2322_CRC_EN_ENABLE;
	aw_pa->crc_desc.en_switch.disable = AW_PID_2322_CRC_EN_DISABLE;
	aw_pa->crc_desc.chk_status.reg = AW_PID_2322_HAGCST_REG;
	aw_pa->crc_desc.chk_status.start = AW_PID_2322_CRC_CHECK_START;
	aw_pa->crc_desc.chk_status.len = AW_PID_2322_CRC_CHECK_SLEN;
	aw_pa->crc_desc.chk_status.enable = AW_PID_2322_CRC_CHECK_PASS;
	aw_pa->crc_desc.fw_version_reg = AW_PID_2322_CRC_FW_VERSION_REG;
	aw_pa->crc_desc.dsp_crc_reg = AW_PID_2322_CRRADR2_REG;

	aw_pa->rt_crc_desc.en_switch.reg = AW_PID_2322_DSP_CRC_ENABLE_ADDR;
	aw_pa->rt_crc_desc.en_switch.data_type = AW_DSP_16_DATA;
	aw_pa->rt_crc_desc.en_switch.start = AW_PID_2322_DSP_CRC_ENABLE_START_BIT;
	aw_pa->rt_crc_desc.en_switch.len = AW_PID_2322_DSP_CRC_ENABLE_LEN;
	aw_pa->rt_crc_desc.en_switch.enable = AW_PID_2322_DSP_CRC_ENABLE;
	aw_pa->rt_crc_desc.en_switch.disable = AW_PID_2322_DSP_CRC_DISABLE;

	aw_pa->rt_crc_desc.chk_switch.reg = AW_PID_2322_CRC_REALTIME_CHECK_ADDR;
	aw_pa->rt_crc_desc.chk_switch.data_type = AW_DSP_16_DATA;
	aw_pa->rt_crc_desc.chk_switch.start = AW_PID_2322_CRC_REALTIME_CHECK_START_BIT;
	aw_pa->rt_crc_desc.chk_switch.len = AW_PID_2322_CRC_REALTIME_CHECK_LEN;
	aw_pa->rt_crc_desc.chk_switch.enable = AW_PID_2322_CRC_REALTIME_CHECK_ABNORMAL;
	aw_pa->rt_crc_desc.chk_switch.disable = AW_PID_2322_CRC_REALTIME_CHECK_NORMAL;

	aw_pa->gvdd_desc.reg = AW_PID_2322_BIASVDD1_REG;
	aw_pa->gvdd_desc.mask = AW_PID_2322_PR_TRIM_LDO_GVDD_MASK;
	aw_pa->gvdd_desc.init_value = AW_PID_2322_PR_TRIM_LDO_GVDD_INIT;
	aw_pa->gvdd_desc.set_value = AW_PID_2322_PR_TRIM_LDO_GVDD_SET;

	aw_pa->monitor_desc.dsp_monitor_desc.ex_temp_reg = AW_REG_NONE;
	aw_pa->monitor_desc.dsp_monitor_desc.ex_temp_en_reg = AW_REG_NONE;
	aw_pa->monitor_desc.dsp_monitor_desc.temp_reg = AW_REG_NONE;
	aw_pa->monitor_desc.dsp_monitor_desc.volt_reg = AW_REG_NONE;
	aw_pa->monitor_desc.hw_monitor_desc.reg = AW_REG_NONE;

	aw_pa->dsp_st_desc.reg_s1 = AW_PID_2322_DSP_ST_S1;
	aw_pa->dsp_st_desc.reg_e1 = AW_PID_2322_DSP_ST_E1;
	aw_pa->dsp_st_desc.reg_s2 = 0;
	aw_pa->dsp_st_desc.reg_e2 = 0;

	aw_pa->volume_b_desc.reg = AW_PID_2322_SYSCTRL3;
	aw_pa->volume_b_desc.mask = AW85XXX_VOL_MASK;
	aw_pa->volume_b_desc.shift = AW85XXX_VOL_START;
	aw_pa->volume_b_desc.mute_val = AW85XXX_VOL_MUTE_VALUE;
	aw_pa->volume_b_desc.max_val = AW85XXX_VOL_DEFAULT_VALUE;
	aw_pa->volume_b_desc.ctl_val = AW85XXX_VOL_DEFAULT_VALUE;

	return 0;
}

const struct aw_dev_property g_aw_dev_property_registry[] = {
	{
		.channel = 2,
		.model_reg_h = AW_PID_21139_TESTDET_REG,
		.model_reg_l = AW_REG_NONE,
		.id = 0x21D9,
		.dev_init_func = aw85xxx_pid_21139_init,
	},
	{
		.channel = 1,
		.model_reg_h = AW_PID_2321_EFRH1_REG,
		.model_reg_l = AW_PID_2321_EFRL1_REG,
		.id = 0x2321,
		.dev_init_func = aw85xxx_pid_2321_init,
	},
	{
		.channel = 2,
		.model_reg_h = AW_REG_NONE,
		.model_reg_l = AW_REG_NONE,
		.id = 0x2322,
		.dev_init_func = aw85xxx_pid_2322_init,
	}
};

int aw85xxx_init_check_chipid(struct aw85xxx *aw85xxx, uint16_t chipid)
{
	int i = 0;

	for (i = 0; i < sizeof(g_aw_dev_property_registry) / sizeof(struct aw_dev_property); i++) {
		if (chipid == g_aw_dev_property_registry[i].id) {
			aw85xxx->chip_id = chipid;
			return 0;
		}
	}

	aw_dev_err(aw85xxx->dev, "unsupported chip_id 0x%04x", chipid);
	return -EINVAL;
}

int aw85xxx_init(struct aw85xxx *aw85xxx)
{
	struct aw_device *aw_pa = NULL;
	uint16_t model_h = 0xFFFF;
	uint16_t model_l = 0xFFFF;
	int i = 0;
	int ret = 0;

	aw_pa = devm_kzalloc(aw85xxx->dev, sizeof(struct aw_device), GFP_KERNEL);
	if (aw_pa == NULL)
		return -ENOMEM;

	aw_pa->private_data = (void *)aw85xxx;
	aw_pa->pwm_enabled = aw85xxx->highpower_valid;
	aw85xxx->aw_pa = aw_pa;

	aw85xxx_dev_basic_init(aw_pa);

	for (i = 0; i < sizeof(g_aw_dev_property_registry) / sizeof(struct aw_dev_property); i++) {
		if (aw85xxx->chip_id == g_aw_dev_property_registry[i].id) {
			if (g_aw_dev_property_registry[i].dev_init_func != NULL) {
				if (g_aw_dev_property_registry[i].model_reg_h != AW_REG_NONE)
					aw85xxx_dev_reg_read(aw_pa, g_aw_dev_property_registry[i].model_reg_h, &model_h);
				if (g_aw_dev_property_registry[i].model_reg_l != AW_REG_NONE)
					aw85xxx_dev_reg_read(aw_pa, g_aw_dev_property_registry[i].model_reg_l, &model_l);

				ret = g_aw_dev_property_registry[i].dev_init_func(aw_pa, model_h & model_l);
			} else {
				ret = aw85xxx_dev_common_init(aw_pa, &g_aw_dev_property_registry[i]);
			}

			break;
		}
	}
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "product pid_%x init failed", aw85xxx->chip_id);
		return -EINVAL;
	}

	return 0;
}

