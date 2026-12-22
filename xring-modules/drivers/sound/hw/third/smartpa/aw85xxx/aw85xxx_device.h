/* SPDX-License-Identifier: GPL-2.0
 * aw85xxx_device.h   aw85xxx codec driver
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
#ifndef __AW85XXX_DEVICE_H__
#define __AW85XXX_DEVICE_H__

#include "aw85xxx_data_type.h"
#include "aw85xxx_monitor.h"
#include "aw85xxx_calib.h"

//#define AW85XXX_WITHOUT_DEBUG
//#define AW85XXX_WITH_DEBUG

#define AW85XXX_CHIP_ID_REG (0x00)
#define AW85XXX_SYSST_REG (0x01)
#define AW85XXX_PLLS_START (0)
#define AW85XXX_PLLS_LEN (1)
#define AW85XXX_PLLS_MASK (~(((1 << AW85XXX_PLLS_LEN) - 1) << AW85XXX_PLLS_START))
#define AW85XXX_PLLS_DISABLE (0)
#define AW85XXX_PLLS_DISABLE_VALUE (AW85XXX_PLLS_DISABLE << AW85XXX_PLLS_START)
#define AW85XXX_PLLS_ENABLE (1)
#define AW85XXX_PLLS_ENABLE_VALUE (AW85XXX_PLLS_ENABLE << AW85XXX_PLLS_START)
#define AW85XXX_OTHS_START (1)
#define AW85XXX_OTHS_LEN (1)
#define AW85XXX_OTHS_MASK (~(((1 << AW85XXX_OTHS_LEN) - 1) << AW85XXX_OTHS_START))
#define AW85XXX_OTHS_DISABLE (0)
#define AW85XXX_OTHS_DISABLE_VALUE (AW85XXX_OTHS_DISABLE << AW85XXX_OTHS_START)
#define AW85XXX_OTHS_ENABLE (1)
#define AW85XXX_OTHS_ENABLE_VALUE (AW85XXX_OTHS_ENABLE << AW85XXX_OTHS_START)
#define AW85XXX_CLKS_START (4)
#define AW85XXX_CLKS_LEN (1)
#define AW85XXX_CLKS_MASK (~(((1 << AW85XXX_CLKS_LEN) - 1) << AW85XXX_CLKS_START))
#define AW85XXX_CLKS_DISABLE (0)
#define AW85XXX_CLKS_DISABLE_VALUE (AW85XXX_CLKS_DISABLE << AW85XXX_CLKS_START)
#define AW85XXX_CLKS_ENABLE (1)
#define AW85XXX_CLKS_ENABLE_VALUE (AW85XXX_CLKS_ENABLE << AW85XXX_CLKS_START)
#define AW85XXX_NOCLKS_START (5)
#define AW85XXX_NOCLKS_LEN (1)
#define AW85XXX_NOCLKS_MASK (~(((1 << AW85XXX_NOCLKS_LEN) - 1) << AW85XXX_NOCLKS_START))
#define AW85XXX_NOCLKS_DISABLE (0)
#define AW85XXX_NOCLKS_DISABLE_VALUE (AW85XXX_NOCLKS_DISABLE << AW85XXX_NOCLKS_START)
#define AW85XXX_NOCLKS_ENABLE (1)
#define AW85XXX_NOCLKS_ENABLE_VALUE (AW85XXX_NOCLKS_ENABLE << AW85XXX_NOCLKS_START)
#define AW85XXX_DSPS_START (12)
#define AW85XXX_DSPS_LEN (1)
#define AW85XXX_DSPS_MASK (~(((1 << AW85XXX_DSPS_LEN) - 1) << AW85XXX_DSPS_START))
#define AW85XXX_DSPS_DISABLE (0)
#define AW85XXX_DSPS_DISABLE_VALUE (AW85XXX_DSPS_DISABLE << AW85XXX_DSPS_START)
#define AW85XXX_DSPS_ENABLE (1)
#define AW85XXX_DSPS_ENABLE_VALUE (AW85XXX_DSPS_ENABLE << AW85XXX_DSPS_START)
#define AW85XXX_CRCS_START (13)
#define AW85XXX_CRCS_LEN (1)
#define AW85XXX_CRCS_MASK (~(((1 << AW85XXX_CRCS_LEN) - 1) << AW85XXX_CRCS_START))
#define AW85XXX_CRCS_DISABLE (0)
#define AW85XXX_CRCS_DISABLE_VALUE (AW85XXX_CRCS_DISABLE << AW85XXX_CRCS_START)
#define AW85XXX_CRCS_ENABLE (1)
#define AW85XXX_CRCS_ENABLE_VALUE (AW85XXX_CRCS_ENABLE << AW85XXX_CRCS_START)
#define AW85XXX_UVLS_START (14)
#define AW85XXX_UVLS_LEN (1)
#define AW85XXX_UVLS_MASK (~(((1 << AW85XXX_UVLS_LEN) - 1) << AW85XXX_UVLS_START))
#define AW85XXX_UVLS_DISABLE (0)
#define AW85XXX_UVLS_DISABLE_VALUE (AW85XXX_UVLS_DISABLE << AW85XXX_UVLS_START)
#define AW85XXX_UVLS_ENABLE (1)
#define AW85XXX_UVLS_ENABLE_VALUE (AW85XXX_UVLS_ENABLE << AW85XXX_UVLS_START)
#define AW85XXX_ST_CHECK_VALUE \
	(AW85XXX_CLKS_ENABLE_VALUE | \
	AW85XXX_PLLS_ENABLE_VALUE)
#define AW85XXX_PLL_CHECK_VALUE \
	(AW85XXX_CLKS_ENABLE_VALUE | \
	AW85XXX_PLLS_ENABLE_VALUE)
#define AW85XXX_SYSINT_REG (0x02)
#define AW85XXX_PLLI_START (0)
#define AW85XXX_PLLI_LEN (1)
#define AW85XXX_PLLI_MASK (~(((1 << AW85XXX_PLLI_LEN) - 1) << AW85XXX_PLLI_START))
#define AW85XXX_PLLI_DISABLE (0)
#define AW85XXX_PLLI_DISABLE_VALUE (AW85XXX_PLLI_DISABLE << AW85XXX_PLLI_START)
#define AW85XXX_PLLI_ENABLE (1)
#define AW85XXX_PLLI_ENABLE_VALUE (AW85XXX_PLLI_ENABLE << AW85XXX_PLLI_START)
#define AW85XXX_CLKI_START (4)
#define AW85XXX_CLKI_LEN (1)
#define AW85XXX_CLKI_MASK (~(((1 << AW85XXX_CLKI_LEN) - 1) << AW85XXX_CLKI_START))
#define AW85XXX_CLKI_DISABLE (0)
#define AW85XXX_CLKI_DISABLE_VALUE (AW85XXX_CLKI_DISABLE << AW85XXX_CLKI_START)
#define AW85XXX_CLKI_ENABLE (1)
#define AW85XXX_CLKI_ENABLE_VALUE (AW85XXX_CLKI_ENABLE << AW85XXX_CLKI_START)
#define AW85XXX_NOCLKI_START (5)
#define AW85XXX_NOCLKI_LEN (1)
#define AW85XXX_NOCLKI_MASK (~(((1 << AW85XXX_NOCLKI_LEN) - 1) << AW85XXX_NOCLKI_START))
#define AW85XXX_NOCLKI_DISABLE (0)
#define AW85XXX_NOCLKI_DISABLE_VALUE (AW85XXX_NOCLKI_DISABLE << AW85XXX_NOCLKI_START)
#define AW85XXX_NOCLKI_ENABLE (1)
#define AW85XXX_NOCLKI_ENABLE_VALUE (AW85XXX_NOCLKI_ENABLE << AW85XXX_NOCLKI_START)
#define AW85XXX_WDI_START (6)
#define AW85XXX_WDI_LEN (1)
#define AW85XXX_WDI_MASK (~(((1 << AW85XXX_BSTS_LEN) - 1) << AW85XXX_BSTS_START))
#define AW85XXX_WDI_DISABLE (0)
#define AW85XXX_WDI_DISABLE_VALUE (AW85XXX_BSTS_DISABLE << AW85XXX_BSTS_START)
#define AW85XXX_WDI_ENABLE (1)
#define AW85XXX_WDI_ENABLE_VALUE (AW85XXX_BSTS_ENABLE << AW85XXX_BSTS_START)
#define AW85XXX_SYSINT_CHECK_MASK \
	(AW85XXX_PLLI_ENABLE_VALUE | \
	AW85XXX_CLKI_ENABLE_VALUE | \
	AW85XXX_NOCLKI_ENABLE_VALUE)
#define AW85XXX_SYSINT_INPUT_CHECK_MASK (0)
#define AW85XXX_SYSINT_INPUT_CHECK_VALUE (0)
#define AW85XXX_SYSINTM_REG (0x03)
#define AW85XXX_SYSINTM_DEFAULT (0xFFFF)
#define AW85XXX_SYSCTRL_REG (0x04)
#define AW85XXX_PWDN_START (0)
#define AW85XXX_PWDN_LEN (1)
#define AW85XXX_PWDN_DISABLE (0)
#define AW85XXX_PWDN_ENABLE (1)
#define AW85XXX_AMPPD_START (1)
#define AW85XXX_AMPPD_LEN (1)
#define AW85XXX_AMPPD_DISABLE (0)
#define AW85XXX_AMPPD_ENABLE (1)
#define AW85XXX_DSPBY_START (2)
#define AW85XXX_DSPBY_LEN (1)
#define AW85XXX_DSPBY_DISABLE (0)
#define AW85XXX_DSPBY_ENABLE (1)
#define AW85XXX_MEM_CLKSEL_START (3)
#define AW85XXX_MEM_CLKSEL_LEN (1)
#define AW85XXX_MEM_CLKSEL_OSC (0)
#define AW85XXX_MEM_CLKSEL_DAP (1)
#define AW85XXX_HMUTE_LEN (1)
#define AW85XXX_HMUTE_DISABLE (0)
#define AW85XXX_HMUTE_ENABLE (1)
#define AW85XXX_SYSCTRL2_REG (0x05)
#define AW85XXX_VOL_START (0)
#define AW85XXX_VOL_LEN (10)
#define AW85XXX_VOL_MASK (~(((1 << AW85XXX_VOL_LEN) - 1) << AW85XXX_VOL_START))
#define AW85XXX_VOL_STEP_DB (64)
#define AW85XXX_VOL_MUTE_VALUE (1023)
#define AW85XXX_VOL_DEFAULT_VALUE (0)
#define AW85XXX_DSPMADD_REG (0x40)
#define AW85XXX_DSPMDAT_REG (0x41)
#define AW85XXX_WDT_REG (0x42)
#define AW85XXX_WDT_CNT_START (0)
#define AW85XXX_WDT_CNT_LEN (8)
#define AW85XXX_DSPCFG_REG (0x47)
#define AW85XXX_DSP_VOL_START (8)
#define AW85XXX_DSP_VOL_LEN (8)
#define AW85XXX_DSP_VOL_MASK (~(((1 << AW85XXX_DSP_VOL_LEN) - 1) << AW85XXX_DSP_VOL_START))
#define AW85XXX_DSP_VOL_MUTE (0x00FF)
#define AW85XXX_DSP_VOL_MUTE_VALUE (AW85XXX_DSP_VOL_MUTE << AW85XXX_DSP_VOL_START)
#define AW85XXX_DSP_VOL_NOISE (0x000C)
#define AW85XXX_DSP_VOL_NOISE_VALUE (AW85XXX_DSP_VOL_NOISE << AW85XXX_DSP_VOL_START)
#define AW85XXX_CRCCTRL_REG (0x4B)
#define AW85XXX_RECAL_FLAG_START (14)
#define AW85XXX_RECAL_FLAG_LEN (1)
#define AW85XXX_RECAL_FLAG_DISABLE (0)
#define AW85XXX_RECAL_FLAG_ENABLE (1)
#define AW85XXX_F0CAL_FLAG_START (15)
#define AW85XXX_F0CAL_FLAG_LEN (1)
#define AW85XXX_F0CAL_FLAG_DISABLE (0)
#define AW85XXX_F0CAL_FLAG_ENABLE (1)
#define AW85XXX_DITHER_EN_START (15)
#define AW85XXX_DITHER_EN_LEN (1)
#define AW85XXX_DITHER_EN_DISABLE (0)
#define AW85XXX_DITHER_EN_ENABLE (1)

#define AW_PID_21139_REG_MAX (0x7D)
#define AW_PID_21139_OTHI_START_BIT		(1)
#define AW_PID_21139_OTHI_DISABLE (0)
#define AW_PID_21139_OTHI_DISABLE_VALUE (AW_PID_21139_OTHI_DISABLE << AW_PID_21139_OTHI_START_BIT)
#define AW_PID_21139_OTHI_ENABLE (1)
#define AW_PID_21139_OTHI_ENABLE_VALUE (AW_PID_21139_OTHI_ENABLE << AW_PID_21139_OTHI_START_BIT)
#define AW_PID_21139_OCD_BI_START_BIT	(2)
#define AW_PID_21139_OCD_BI_DISABLE (0)
#define AW_PID_21139_OCD_BI_DISABLE_VALUE (AW_PID_21139_OCD_BI_DISABLE << AW_PID_21139_OCD_BI_START_BIT)
#define AW_PID_21139_OCD_BI_ENABLE (1)
#define AW_PID_21139_OCD_BI_ENABLE_VALUE (AW_PID_21139_OCD_BI_ENABLE << AW_PID_21139_OCD_BI_START_BIT)
#define AW_PID_21139_OCD_AI_START_BIT	(3)
#define AW_PID_21139_OCD_AI_DISABLE (0)
#define AW_PID_21139_OCD_AI_DISABLE_VALUE (AW_PID_21139_OCD_AI_DISABLE << AW_PID_21139_OCD_AI_START_BIT)
#define AW_PID_21139_OCD_AI_ENABLE (1)
#define AW_PID_21139_OCD_AI_ENABLE_VALUE (AW_PID_21139_OCD_AI_ENABLE << AW_PID_21139_OCD_AI_START_BIT)
#define AW_PID_21139_INPUT_CHK_MASK \
	(AW_PID_21139_OTHI_ENABLE_VALUE | AW_PID_21139_OCD_BI_ENABLE_VALUE | AW_PID_21139_OCD_AI_ENABLE_VALUE)
#define AW_PID_21139_INPUT_CHK_VALUE \
	(AW_PID_21139_OTHI_DISABLE_VALUE | AW_PID_21139_OCD_BI_DISABLE_VALUE | AW_PID_21139_OCD_AI_DISABLE_VALUE)
#define AW_PID_21139_HMUTEB_START (7)
#define AW_PID_21139_HMUTEA_START (8)
#define AW_PID_21139_ANA_READYS_START_BIT	(8)
#define AW_PID_21139_ANA_READYS_BITS_LEN	(1)
#define AW_PID_21139_ANA_READYS_MASK	\
	(~(((1<<AW_PID_21139_ANA_READYS_BITS_LEN)-1) << AW_PID_21139_ANA_READYS_START_BIT))
#define AW_PID_21139_ANA_READYS_ANAREADY	(1)
#define AW_PID_21139_ANA_READYS_ANAREADY_VALUE	\
	(AW_PID_21139_ANA_READYS_ANAREADY << AW_PID_21139_ANA_READYS_START_BIT)
#define AW_PID_21139_DBGCTRL_REG (0x15)
#define AW_PID_21139_CRRADR_REG (0x3f)
#define AW_PID_21139_HAGCST_REG (0x20)
#define AW_PID_21139_CRC_CHECK_START (13)
#define AW_PID_21139_CRC_CHECK_SLEN (2)
#define AW_PID_21139_CRC_CHECK_PASS (2)
#define AW_PID_21139_TESTDET_REG (0x2A)
#define AW_PID_21139_VERISION_STA_START_BIT	(11)
#define AW_PID_21139_VERISION_STA_BITS_LEN	(5)
#define AW_PID_21139_VERISION_STA_MASK		\
	(~(((1<<AW_PID_21139_VERISION_STA_BITS_LEN)-1) << AW_PID_21139_VERISION_STA_START_BIT))
#define AW_PID_21139_CRC_EN_START_BIT	(0)
#define AW_PID_21139_CRC_EN_BITS_LEN	(1)
#define AW_PID_21139_CRC_EN_DISABLE		(0)
#define AW_PID_21139_CRC_EN_ENABLE		(1)
#define AW_PID_21139_GPIO_REG			(0x5C)
#define AW_PID_21139_PR_ADR_FAULT_START_BIT	(4)
#define AW_PID_21139_PR_ADR_FAULT_LEN		(1)
#define AW_PID_21139_PR_ADR_FAULT_MASK		\
	(~(((1<<AW_PID_21139_PR_ADR_FAULT_LEN)-1) << AW_PID_21139_PR_ADR_FAULT_START_BIT))
#define AW_PID_21139_PR_ADR_FAULT_I2C		(0)
#define AW_PID_21139_PR_ADR_FAULT_I2C_VALUE	\
	(AW_PID_21139_PR_ADR_FAULT_I2C << AW_PID_21139_PR_ADR_FAULT_START_BIT)
#define AW_PID_21139_PR_ADR_FAULT_FAULT		(1)
#define AW_PID_21139_PR_ADR_FAULT_FAULT_VALUE	\
	(AW_PID_21139_PR_ADR_FAULT_FAULT << AW_PID_21139_PR_ADR_FAULT_START_BIT)
#define AW_PID_21139_BIASVDD1_REG		(0x5D)
#define AW_PID_21139_PR_TRIM_LDO_GVDD_START_BIT	(4)
#define AW_PID_21139_PR_TRIM_LDO_GVDD_LEN	(3)
#define AW_PID_21139_PR_TRIM_LDO_GVDD_MASK	\
	(~(((1<<AW_PID_21139_PR_TRIM_LDO_GVDD_LEN)-1) << AW_PID_21139_PR_TRIM_LDO_GVDD_START_BIT))
#define AW_PID_21139_PR_TRIM_LDO_GVDD_INIT (0)
#define AW_PID_21139_PR_TRIM_LDO_GVDD_SET (48)
#define AW_PID_21139_BIASVDD2_REG		(0x5E)
#define AW_PID_21139_PR_TRIM_LDO_AVDD_START_BIT	(7)
#define AW_PID_21139_PR_TRIM_LDO_AVDD_LEN	(3)
#define AW_PID_21139_PR_TRIM_LDO_AVDD_MASK	\
	(~(((1<<AW_PID_21139_PR_TRIM_LDO_AVDD_LEN)-1) << AW_PID_21139_PR_TRIM_LDO_AVDD_START_BIT))
#define AW_PID_21139_PR_TRIM_LDO_AVDD_INIT (0)
#define AW_PID_21139_PR_TRIM_LDO_AVDD_SET (384)
#define AW_PID_21139_DC_DRIVER_REG		(0x63)
#define AW_PID_21139_PR_OC_SLOW_PULL_START_BIT	(3)
#define AW_PID_21139_PR_OC_SLOW_PULL_BITS_LEN	(1)
#define AW_PID_21139_PR_OC_SLOW_PULL_MASK	\
	(~(((1<<AW_PID_21139_PR_OC_SLOW_PULL_BITS_LEN)-1) << AW_PID_21139_PR_OC_SLOW_PULL_START_BIT))
#define AW_PID_21139_PR_OC_SLOW_PULL_DEFAULT_VALUE	(1)
#define AW_PID_21139_PR_OC_SLOW_PULL_NORMAL_VALUE	(0)
#define AW_PID_21139_PROTECT_LOG1_REG		(0x67)
#define AW_PID_21139_PR_PRT_RESET_START_BIT	(3)
#define AW_PID_21139_PR_PRT_RESET_BITS_LEN	(1)
#define AW_PID_21139_PR_PRT_RESET_NORMAL (0)
#define AW_PID_21139_PR_PRT_RESET_RESET	(1)
#define AW_PID_21139_PR_PD_PA_START_BIT	(6)
#define AW_PID_21139_PR_PD_PA_BITS_LEN	(1)
#define AW_PID_21139_PR_PD_PA_NORMAL_OPERATION_VALUE	(0)
#define AW_PID_21139_PR_PD_PA_CLOSE_VALUE	(1)
#define AW_PID_21139_DSP_ROM_CHECK_ADDR (0x1000)
#define AW_PID_21139_DSP_ROM_CHECK_DATA (0x5555AAAA)
#define AW_PID_21139_DSP_CRC_ENABLE_ADDR (0x9325)
#define AW_PID_21139_DSP_CRC_ENABLE_START_BIT	(15)
#define AW_PID_21139_DSP_CRC_ENABLE		(1)
#define AW_PID_21139_DSP_CRC_DISABLE		(0)
#define AW_PID_21139_DSP_CRC_ENABLE_LEN			(1)
#define AW_PID_21139_DSP_ST_S1   (0xB200)
#define AW_PID_21139_CRC_REALTIME_CHECK_ADDR (0xBB2D)
#define AW_PID_21139_CRC_REALTIME_CHECK_START_BIT	(0)
#define AW_PID_21139_CRC_REALTIME_CHECK_LEN	(1)
#define AW_PID_21139_CRC_REALTIME_CHECK_NORMAL		(0)
#define AW_PID_21139_CRC_REALTIME_CHECK_ABNORMAL	(1)
#define AW_PID_21139_DSP_ST_E1   (0xBBC0)
#define AW_PID_21139_CRC_FW_VERSION_REG	(0x9a58)

#define AW_PID_2321_REG_MAX (0x7E)
#define AW_PID_2321_VERSION_MARK_1 (0x1395)
#define AW_PID_2321_VERSION_MARK_2 (0x225A)
#define AW_PID_2321_CRCS_START (13)
#define AW_PID_2321_CRCS_LEN (1)
#define AW_PID_2321_CRCS_DISABLE (0)
#define AW_PID_2321_CRCS_ENABLE (1)
#define AW_PID_2321_HMUTE_START (4)
#define AW_PID_2321_I2C_EN_START (14)
#define AW_PID_2321_I2C_EN_LEN (2)
#define AW_PID_2321_I2C_EN_DISABLE (0)
#define AW_PID_2321_I2C_EN_ENABLE (2)
#define AW_PID_2321_DACCFG7_REG (0x12)
#define AW_PID_2321_DSMZTH_START (0)
#define AW_PID_2321_DSMZTH_LEN (4)
#define AW_PID_2321_DSMZTH_MASK (~(((1 << AW_PID_2321_DSMZTH_LEN) - 1) << AW_PID_2321_DSMZTH_START))
#define AW_PID_2321_DSMZTH_RESET (0)
#define AW_PID_2321_DSMZTH_RESET_VALUE (AW_PID_2321_DSMZTH_RESET << AW_PID_2321_DSMZTH_START)
#define AW_PID_2321_DBGCTRL1_REG (0x1D)
#define AW_PID_2321_DSP_NG_EN_START (13)
#define AW_PID_2321_DSP_NG_EN_LEN (1)
#define AW_PID_2321_DSP_NG_EN_DISABLE (0)
#define AW_PID_2321_DSP_NG_EN_ENABLE (1)
#define AW_PID_2321_MEMTEST_REG (0x3A)
#define AW_PID_2321_SCRC_CHECK_START (14)
#define AW_PID_2321_SCRC_CHECK_LEN (2)
#define AW_PID_2321_SCRC_CHECK_PASS (1)
#define AW_PID_2321_ACR1_REG (0x43)
#define AW_PID_2321_ACR2_REG (0x44)
#define AW_PID_2321_DSP_RE_SHIFT (12)
#define AW_PID_2321_ASR1_REG (0x45)
#define AW_PID_2321_REABS_START (4)
#define AW_PID_2321_REABS_LEN (1)
#define AW_PID_2321_REABS_DISABLE (0)
#define AW_PID_2321_REABS_ENABLE (1)
#define AW_PID_2321_ASR2_REG (0x46)
#define AW_PID_2321_CRCCTRL_REG (0x4B)
#define AW_PID_2321_SRAM_WP_BYP_START (1)
#define AW_PID_2321_SRAM_WP_BYP_LEN (1)
#define AW_PID_2321_SRAM_WP_BYP_PROTECT (0)
#define AW_PID_2321_SRAM_WP_BYP_BYPASS (1)
#define AW_PID_2321_SCRC_EN_START (2)
#define AW_PID_2321_SCRC_EN_LEN (1)
#define AW_PID_2321_SCRC_EN_DISABLE (0)
#define AW_PID_2321_SCRC_EN_ENABLE (1)
#define AW_PID_2321_EFRH1_REG (0x75)
#define AW_PID_2321_VERSION_START (3)
#define AW_PID_2321_VERSION_LEN (3)
#define AW_PID_2321_EFRL1_REG (0x7B)
#define AW_PID_2321_DSP_ROM_CHECK_ADDR (0x1000)
#define AW_PID_2321_DSP_ROM_CHECK_DATA (0x5555AAAA)
#define AW_PID_2321_DSP_MARK (0x3580)
#define AW_PID_2321_DSP_ST_S1 (0x827C)
#define AW_PID_2321_DSP_ST_E1 (0x8800)
#define AW_PID_2321_DSP_ST_S2 (0x9100)
#define AW_PID_2321_DSP_ST_E2 (0xA000)
#define AW_PID_2321_PTC_DSP (0x87DE)
#define AW_PID_2321_PTC_START (24)
#define AW_PID_2321_PTC_LEN (1)
#define AW_PID_2321_PTC_DISABLE (0)
#define AW_PID_2321_PTC_ENABLE (1)
#define AW_PID_2321_GLBCFG3_DSP (0x87E3)
#define AW_PID_2321_WHITE_NOISE_START (2)
#define AW_PID_2321_WHITE_NOISE_LEN (1)
#define AW_PID_2321_WHITE_NOISE_DISABLE (0)
#define AW_PID_2321_WHITE_NOISE_ENABLE (1)
#define AW_PID_2321_MONITOR_VOLT_DSP (0x87DE)
#define AW_PID_2321_MONITOR_VOLT_EN_MASK (~(1 << 0))
#define AW_PID_2321_MONITOR_TEMP_DSP (0x87DF)
#define AW_PID_2321_MONITOR_TEMP_EN_MASK (~(1 << 1))
#define AW_PID_2321_MONITOR_EXTERN_TEMP_EN_MASK (~(1 << 4))
#define AW_PID_2321_NONPTC_DSP (0x87E6)
#define AW_PID_2321_NONPTC_START (0)
#define AW_PID_2321_NONPTC_LEN (1)
#define AW_PID_2321_NONPTC_DISABLE (0)
#define AW_PID_2321_NONPTC_ENABLE (1)
#define AW_PID_2321_EXTERN_TEMP_DSP (0x9441)
#define AW_PID_2321_F0_DSP (0x9443)
#define AW_PID_2321_F0_START (1)
#define AW_PID_2321_Q_DSP (0x9444)
#define AW_PID_2321_Q_START (11)
#define AW_PID_2321_RE_DSP (0x9446)
#define AW_PID_2321_RE_START (10)
#define AW_PID_2321_R0_DSP (0x956F)
#define AW_PID_2321_R0_START (10)


#define AW_PID_2322_REG_MAX (0x7D)

#define AW_PID_2322_SYSCTRL3 (0x06)

#define AW_PID_2322_HMUTEB_START (7)
#define AW_PID_2322_HMUTEA_START (8)

#define AW_PID_2322_DBGCTRL_REG (0x18)
#define AW_PID_2322_HAGCST_REG (0x20)
#define AW_PID_2322_CRC_CHECK_START (13)
#define AW_PID_2322_CRC_CHECK_SLEN (2)
#define AW_PID_2322_CRC_CHECK_PASS (2)

#define AW_PID_2322_CRC_EN_START_BIT	(0)
#define AW_PID_2322_CRC_EN_BITS_LEN	(1)
#define AW_PID_2322_CRC_EN_DISABLE		(0)
#define AW_PID_2322_CRC_EN_ENABLE		(1)

#define AW_PID_2322_BIASVDD1_REG		(0x5D)
#define AW_PID_2322_PR_TRIM_LDO_GVDD_START_BIT	(3)
#define AW_PID_2322_PR_TRIM_LDO_GVDD_LEN	(3)
#define AW_PID_2322_PR_TRIM_LDO_GVDD_MASK	\
	(~(((1<<AW_PID_2322_PR_TRIM_LDO_GVDD_LEN)-1) << AW_PID_2322_PR_TRIM_LDO_GVDD_START_BIT))
#define AW_PID_2322_PR_TRIM_LDO_GVDD_INIT (0)
#define AW_PID_2322_PR_TRIM_LDO_GVDD_SET (24)

#define AW_PID_2322_ANASTA2_REG		(0x27)
#define AW_PID_2322_PR_PRT_RESET_START_BIT	(8)
#define AW_PID_2322_PR_PRT_RESET_BITS_LEN	(1)
#define AW_PID_2322_PR_PRT_RESET_NORMAL (0)
#define AW_PID_2322_PR_PRT_RESET_RESET	(1)
#define AW_PID_2322_CRRADR2_REG (0x3f)
#define AW_PID_2322_PROTECT_LOG1_REG	(0x65)
#define AW_PID_2322_PR_PD_PA_START_BIT	(4)
#define AW_PID_2322_PR_PD_PA_BITS_LEN	(1)
#define AW_PID_2322_PR_PD_PA_NORMAL_OPERATION_VALUE	(0)
#define AW_PID_2322_PR_PD_PA_CLOSE_VALUE		(1)
#define AW_PID_2322_DSP_ROM_CHECK_ADDR (0x1180)
#define AW_PID_2322_DSP_ROM_CHECK_DATA (0x5555AAAA)
#define AW_PID_2322_DSP_CRC_ENABLE_ADDR (0x8649)
#define AW_PID_2322_DSP_CRC_ENABLE_START_BIT	(15)
#define AW_PID_2322_DSP_CRC_ENABLE		(1)
#define AW_PID_2322_DSP_CRC_DISABLE		(0)
#define AW_PID_2322_DSP_CRC_ENABLE_LEN			(1)
#define AW_PID_2322_DSP_ST_S1   (0x8D38)
#define AW_PID_2322_CRC_REALTIME_CHECK_ADDR (0x8ff7)
#define AW_PID_2322_CRC_REALTIME_CHECK_START_BIT	(0)
#define AW_PID_2322_CRC_REALTIME_CHECK_LEN	(1)
#define AW_PID_2322_CRC_REALTIME_CHECK_NORMAL		(0)
#define AW_PID_2322_CRC_REALTIME_CHECK_ABNORMAL	(1)
#define AW_PID_2322_DSP_ST_E1   (0x9BD6)
#define AW_PID_2322_CRC_FW_VERSION_REG	(0x8852)

#define AW_PID_2321_DSP_REG_VMAX (0x943c)

#define AW_PID_2321_PVDDL_REG (0x22)
#define AW_PID_2321_PVDDL_REG_MASK (0x03FF)
#define AW_PID_2321_PVDDL_RANGE (12400)
#define AW_PID_2321_PVDDL_INT_10BIT (1023)

#define AW_PID_2321_PVDDH_REG (0x23)
#define AW_PID_2321_PVDDH_REG_MASK (0x03FF)
#define AW_PID_2321_PVDDH_RANGE (31000)
#define AW_PID_2321_PVDDH_INT_10BIT (1023)

#define AW_PID_2321_TEMP_REG (0x24)
#define AW_PID_2321_SIGN_MASK (~(1 << 9))
#define AW_PID_2321_NEG_MASK (0x03FF)

#define AW_PID_2321_SYSCFG2_REG (0x1B)
#define AW_PID_2321_PWM_CTRL_OEN_START (8)
#define AW_PID_2321_PWM_CTRL_OEN_LEN (1)
#define AW_PID_2321_PWM_CTRL_OEN_DISABLE (1)
#define AW_PID_2321_PWM_CTRL_OEN_ENABLE (0)

#define AW_PID_2321_DSP_MONITOR_REG (0x928A)
#define AW_PID_2321_DSP_MONITOR_EN_START_BIT (11)
#define AW_PID_2321_DSP_MONITOR_EN_BITS_LEN (2)
#define AW_PID_2321_DSP_MONITOR_EN_MASK	\
	(~(((1<<AW_PID_2321_DSP_MONITOR_EN_BITS_LEN)-1) << AW_PID_2321_DSP_MONITOR_EN_START_BIT))
#define AW_PID_2321_DSP_MONITOR_DISABLE  (0)

#define AW85XXX_PID_21139 (0x21D9)
#define AW85XXX_PID_2321 (0x2321)
#define AW85XXX_PID_2322 (0x2322)

enum {
	AW_HW_CRC_CHECK,
	AW_SCRC_CHECK,
	AW_MAX_CRC_CHECK
};

enum {
	AW_DEV_HMUTE_DISABLE = 0,
	AW_DEV_HMUTE_ENABLE,
};

enum {
	CHANNEL_NONE,
	CHANNEL_A,
	CHANNEL_B
};
struct aw_device;

typedef int (*aw_dev_init_func)(struct aw_device *aw_dev, uint16_t model);

struct aw_dsp_mem_desc {
	unsigned int madd_reg;
	unsigned int mdat_reg;
	unsigned int fw_base_addr;
	unsigned int cfg_base_addr;
	unsigned int rom_check_addr;
	unsigned int rom_check_data;
	unsigned int rom_data_type;
};

struct aw_dsp_st {
	unsigned int reg_s1;
	unsigned int reg_e1;
	unsigned int reg_s2;
	unsigned int reg_e2;
};

struct aw_sysst_desc {
	unsigned int reg;
	unsigned int st_check;
	unsigned int pll_check;
	unsigned int dsp_check;
	unsigned int dsp_mask;
	unsigned int ana_check;
	unsigned int ana_mask;
};

struct aw_int_desc {
	unsigned int mask_reg;			/* interrupt mask reg */
	unsigned int st_reg;			/* interrupt status reg */
	unsigned int mask_default;		/* default mask close all */
	unsigned int int_mask;			/* set mask */
	unsigned int intst_mask;		/* interrupt check mask */
	unsigned int input_chk_mask;
	unsigned int input_chk_val;
};

struct aw_crc_desc {
	unsigned int type;
	struct aw_reg_fld en_switch;
	struct aw_reg_fld chk_status;
	unsigned int fw_version_reg;
	unsigned int dsp_crc_reg;
};

struct aw_volume_desc {
	unsigned int reg;
	unsigned int mask;
	unsigned int shift;
	unsigned int init_val;
	unsigned int mute_val;
	unsigned int ctl_val;
	unsigned int max_val;
	unsigned int monitor_val;
};

struct aw_rt_crc_desc {
	struct aw_reg_fld en_switch;
	struct aw_reg_fld chk_switch;
};

struct aw_gvdd_desc {
	unsigned int reg;
	unsigned int mask;
	unsigned int init_value;
	unsigned int set_value;
};

struct aw_avdd_desc {
	unsigned int reg;
	unsigned int mask;
	unsigned int init_value;
	unsigned int set_value;
};

struct aw_adr_fault_desc {
	unsigned int reg;
	unsigned int mask;
	unsigned int i2c_enable;
	unsigned int fault_enable;
	unsigned int init_value;
	unsigned int shift;
};

struct aw_device_ops {
	int (*aw_reg_read)(struct aw_device *aw_dev, uint8_t reg_addr, uint16_t *reg_data);
	int (*aw_reg_write)(struct aw_device *aw_dev, uint8_t reg_addr, uint16_t reg_data);
	int (*aw_reg_write_bits)(struct aw_device *aw_dev, uint8_t reg_addr, uint16_t mask, uint16_t reg_data);

	int (*aw_dsp_read)(struct aw_device *aw_dev, uint16_t dsp_addr, uint32_t *dsp_data, uint8_t data_type);
	int (*aw_dsp_write)(struct aw_device *aw_dev, uint16_t dsp_addr, uint32_t reg_data, uint8_t data_type);
	int (*aw_dsp_write_bits)(struct aw_device *aw_dev, uint16_t dsp_addr,
				uint32_t dsp_mask, uint32_t dsp_data, uint8_t data_type);
	int (*aw_dsp_dump)(struct aw_device *aw_dev, unsigned int dsp_madd_reg, unsigned int dsp_mdat_reg,
				unsigned int base_addr,	uint32_t data_len, char *head_name);
	int (*aw_dsp_writes)(struct aw_device *aw_dev, unsigned int dsp_madd_reg, unsigned int dsp_mdat_reg,
				uint8_t *data, uint32_t len, uint16_t base);

	unsigned int (*aw_reg_val_to_db)(unsigned int value);
	uint16_t (*aw_db_val_to_reg)(uint16_t value);

	int (*aw_get_dev_num)(void);
	int (*aw_get_version)(char *buf, int size);
	int (*aw_read_dsp_pid)(struct aw_device *aw_dev);

	void (*aw_irq_en)(struct aw_device *aw_dev, bool irq_en);
};

struct aw_dev_property {
	uint8_t channel;
	uint8_t max_addr;
	uint8_t model_reg_h;
	uint8_t model_reg_l;
	uint16_t id;
	aw_dev_init_func dev_init_func;
};

struct aw_device {
	void *private_data;
	bool dsp_enabled;
	bool dither_enabled;
	bool pwm_enabled;
	bool pll_check_disable;  /*disable pll*/
	uint8_t channel;
	uint8_t dev_num;
	uint8_t fw_status;
	uint8_t pa_status;
	uint8_t cur_prof;	/* current profile index */
	uint8_t set_prof;	/* set profile index */
	uint8_t dsp_crc_st;
	uint8_t mark;

	uint16_t chip_id;
	uint16_t reg_max;
	uint32_t dsp_fw_len;
	uint32_t dsp_cfg_len;

	struct device *dev;
	struct list_head list_node;
	struct i2c_client *i2c;

	struct aw_sysst_desc sysst_desc;
	struct aw_int_desc int_desc;
	struct aw_reg_fld i2c_switch;
	struct aw_reg_fld power_switch;
	struct aw_reg_fld amp_power_switch;
	struct aw_reg_fld dsp_switch;
	struct aw_reg_fld mute_switch[AW_MAX_CHANNEL];
	struct aw_reg_fld pll_switch;
	struct aw_reg_fld dither_switch;
	struct aw_reg_fld sram_wp_switch;
	struct aw_reg_fld prot_rst_switch;
	struct aw_reg_fld ocslow_switch;
	struct aw_reg_fld pdpa_switch;
	struct aw_reg_fld watch_dog_desc;
	struct aw_reg_fld pwm_ctrl_oen;
	struct aw_reg_fld ptc_switch;
	struct aw_dsp_mem_desc dsp_mem_desc;
	struct aw_dsp_st dsp_st_desc;
	struct aw_crc_desc crc_desc;
	struct aw_rt_crc_desc rt_crc_desc;
	struct aw_volume_desc volume_desc;
	struct aw_volume_desc volume_b_desc;
	struct aw_gvdd_desc gvdd_desc;
	struct aw_avdd_desc avdd_desc;
	struct aw_adr_fault_desc adr_fault_desc;
	struct aw_monitor_desc monitor_desc;
	struct aw_cali_desc cali_desc;

	struct aw_prof_info prof_info;
	struct aw_device_ops ops;
};

int aw85xxx_dev_get_list_head(struct list_head **head);
void aw85xxx_dev_add_list(struct aw_device *aw_dev);
int aw85xxx_dev_switch_ctl(struct aw_device *aw_dev, struct aw_reg_fld *fld, bool flag);
int aw85xxx_dev_switch_query(struct aw_device *aw_dev, struct aw_reg_fld *fld, bool *flag);
int aw85xxx_dev_switch_check(struct aw_reg_fld *fld, uint16_t reg_val, bool *flag);
uint16_t aw85xxx_dev_switch_set(struct aw_reg_fld *fld, uint16_t reg_val, bool flag);
bool aw85xxx_dev_dsp_en_status(struct aw_device *aw_dev);
int aw85xxx_dev_dsp_mem_dump(struct aw_device *aw_dev);
int aw85xxx_dev_dsp_crc_switch(struct aw_device *aw_dev, uint32_t intpt_en);
int aw85xxx_dev_st_check(struct aw_device *aw_dev);
int aw85xxx_dev_intpt_en(struct aw_device *aw_dev, bool intpt_en);
bool aw85xxx_dev_intpt_check(struct aw_device *aw_dev);
int aw85xxx_dev_intpt_proc(struct aw_device *aw_dev);
int aw85xxx_dev_clear_int_st(struct aw_device *aw_dev);
bool aw85xxx_dev_rt_crc_check(struct aw_device *aw_dev);
int aw85xxx_dev_set_volume(struct aw_device *aw_dev, uint32_t volume, int channel);
void aw85xxx_dev_get_volume(struct aw_device *aw_dev, uint32_t *volume, int channel);
void aw85xxx_dev_get_mute_volume(struct aw_device *aw_dev, uint32_t *volume, int channel);
int aw85xxx_dev_probe(struct aw_device *aw_dev);
int aw85xxx_dev_remove(struct aw_device *aw_dev);
int aw85xxx_dev_init(struct aw_device *aw_dev, struct aw_container *aw_cfg);
int aw85xxx_dev_deinit(struct aw_device *aw_dev);
int aw85xxx_dev_start(struct aw_device *aw_dev);
int aw85xxx_dev_stop(struct aw_device *aw_dev);
int aw85xxx_dev_fw_update(struct aw_device *aw_dev, int up_dsp_fw_en);
void aw85xxx_dev_update_hmute_flag(struct aw_device *aw_dev, uint8_t pw_status);
int aw85xxx_device_params(
	struct aw_device *aw_dev, uint32_t params_type, void *data, uint32_t size, uint32_t params_ops);
void aw_dev_init_vmax_update(struct aw_device *aw_dev, backup_sec_t flag);
#endif
