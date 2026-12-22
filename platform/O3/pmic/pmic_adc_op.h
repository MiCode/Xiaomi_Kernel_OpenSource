/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */

#ifndef __PMIC_ADC_OP_H__
#define __PMIC_ADC_OP_H__

#include "adc_resource.h"
#include "auxadc_ctrl.h"
#include "vr_ctrl.h"

#ifndef BIT
#define BIT(x) (1UL << (x))
#endif

#ifndef NULL
#define NULL 0
#endif

#define XR_ADC_OK                 0
#define XR_ADC_SPMI_FAIL          (-1)
#define XR_ADC_WAIT_COUL_TIMEOUT  (-2)
#define XR_ADC_SAMPLING_TIMEOUT   (-3)
#define XR_ADC_SAMPLING_VAL_ERR   (-4)
#define XR_ADC_ERR_INVALID        (-5)

#define ADC_CONV_TIMEOUT_CNT      26
#define ADC_CONV_TIMEOUT_DELAY_US 10
#define ADC_LDO_TO_EN_TIME_US     320
#define ADC_EN_TO_START_TIME_US   1000

#define ADC_COUL_WAIT_IDLE_DELAY_NUM 8
#define ADC_COUL_WAIT_IDLE_DELAY_US  2000
#define ADC_QUERY_COUL_MASK       AUXADC_CTRL_AUXADC_TRANS_DONE_REG_AUXADC_COUL_SAMPLE_FLAG_MASK
#define ADC_TRANS_DONE_STAT       AUXADC_CTRL_AUXADC_TRANS_DONE_REG_AUXADC_TRANS_DONE_MASK

#define OFF_SET_VAL               0x200
#define ADC_MEASURE_NUM           4096
#define BIT_PER_BYTE              8

#define MV_30   30
#define MV_90   90
#define MV_150  150
#define MV_230  230
#define MV_310  310
#define MV_400  400
#define MV_500  500
#define MV_620  620
#define MV_740  740
#define MV_870  870
#define MV_1000 1000
#define MV_1150 1150
#define MV_1320 1320
#define MV_1480 1480
#define MV_1680 1680
#define MV_1800 1800

enum BoardIdV {
	BOARD_ID_0 = 0,
	BOARD_ID_1,
	BOARD_ID_2,
	BOARD_ID_3,
	BOARD_ID_4,
	BOARD_ID_5,
	BOARD_ID_6,
	BOARD_ID_7,
	BOARD_ID_8,
	BOARD_ID_9,
	BOARD_ID_10,
	BOARD_ID_11,
	BOARD_ID_12,
	BOARD_ID_13,
	BOARD_ID_14,
	BOARD_ID_15,
	BOARD_ID_NUMS,
	BOARD_ID_ERR = 0xff,
};

struct board_id {
	unsigned int voltage;
	unsigned int id;
};

static struct board_id xring_o3_board_id[BOARD_ID_NUMS] = {

	{MV_30,   BOARD_ID_0},
	{MV_90,   BOARD_ID_1},
	{MV_150,  BOARD_ID_2},
	{MV_230,  BOARD_ID_3},
	{MV_310,  BOARD_ID_4},
	{MV_400,  BOARD_ID_5},
	{MV_500,  BOARD_ID_6},
	{MV_620,  BOARD_ID_7},
	{MV_740,  BOARD_ID_8},
	{MV_870,  BOARD_ID_9},
	{MV_1000, BOARD_ID_10},
	{MV_1150, BOARD_ID_11},
	{MV_1320, BOARD_ID_12},
	{MV_1480, BOARD_ID_13},
	{MV_1680, BOARD_ID_14},
	{MV_1800, BOARD_ID_15},
};

static inline bool xr_pmic_adc_check_ch(enum adc_ch_type ch)
{
	return (ch >= ADC_CH_0) && (ch <= ADC_CH_MAX);
}

static inline bool xr_pmic_adc_check_mode(enum adc_ctrl_mode mode)
{
	return (mode >= ADC_MODE_NORMAL) && (mode <= ADC_MODE_CHOPPE);
}

static int xr_pmic_adc_wait_coul_idle(void)
{
	int ret;
	bool adc_busy = 0;
	u8 reg_buf = 0;

	for (int i = 0; i < ADC_COUL_WAIT_IDLE_DELAY_NUM; i++) {
		ret = XR_SPMI_READ(AUXADC_CTRL_AUXADC_TRANS_DONE_REG, &reg_buf);
		if (ret != XR_ADC_OK)
			return XR_ADC_SPMI_FAIL;

		adc_busy = (reg_buf & ADC_QUERY_COUL_MASK) != 0;
		if (!adc_busy)
			break;

		UDELAY(ADC_COUL_WAIT_IDLE_DELAY_US);
	}

	if (adc_busy)
		return XR_ADC_WAIT_COUL_TIMEOUT;

	return XR_ADC_OK;
}

static int xr_pmic_adc_poll_wait_done(u32 timeout_us)
{
	int ret;
	u8 count;
	u8 status = 0;

	for (count = 0; count < ADC_CONV_TIMEOUT_CNT; count++) {
		ret = XR_SPMI_READ(AUXADC_CTRL_AUXADC_TRANS_DONE_REG, &status);
		if (ret)
			return XR_ADC_SPMI_FAIL;

		status &= AUXADC_CTRL_AUXADC_TRANS_DONE_REG_AUXADC_TRANS_DONE_MASK;
		if (status == ADC_TRANS_DONE_STAT)
			return 0;

		UDELAY(timeout_us);
	}

	return XR_ADC_SAMPLING_TIMEOUT;
}

static int xr_pmic_adc_check_err_event(void)
{
	int ret;
	u8 reg_buf = 0;

	ret = XR_SPMI_READ(AUXADC_CTRL_AUXADC_TRANS_DONE_REG, &reg_buf);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	if (reg_buf & BIT(AUXADC_CTRL_AUXADC_TRANS_DONE_REG_TIMEOUT_SHIFT)){

		reg_buf = BIT(AUXADC_CTRL_AUXADC_TRANS_DONE_REG_TIMEOUT_SHIFT);
		ret = XR_SPMI_WRITE(AUXADC_CTRL_AUXADC_TRANS_DONE_REG, reg_buf);
		if (ret != XR_ADC_OK)
			return XR_ADC_SPMI_FAIL;
		return XR_ADC_SAMPLING_TIMEOUT;
	}

	return XR_ADC_OK;
}

static int xr_pmic_adc_read_reg_code(u16 offset_code, u16 *reg_code)
{
	int ret;
	u16 reg_val;
	u8 trans_data_l = 0, trans_data_h = 0;

	ret = XR_SPMI_READ(AUXADC_CTRL_AUXADC_TRANS_DATAL_REG, &trans_data_l);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	ret = XR_SPMI_READ(AUXADC_CTRL_AUXADC_TRANS_DATAH_REG, &trans_data_h);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	reg_val = (u16)((trans_data_h << BIT_PER_BYTE) | trans_data_l);
	reg_val -= offset_code;

	if (reg_val > ADC_MEASURE_NUM) {
		return XR_ADC_SAMPLING_VAL_ERR;
	}

	*reg_code = reg_val;

	return 0;
}

static int xr_pmic_adc_power_en(bool enable)
{
	int ret = 0;
	u8 reg_buf = 0;

	if (enable) {

		reg_buf |= BIT(VR_CTRL_LDO_ADC_PWR_REG_SW_LDO_ADC_PWR_EN_SHIFT);
	} else {

		reg_buf &= (~BIT(VR_CTRL_LDO_ADC_PWR_REG_SW_LDO_ADC_PWR_EN_SHIFT));
	}

	ret = XR_SPMI_WRITE(VR_CTRL_LDO_ADC_PWR_REG, reg_buf);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	return ret;
}

static int xr_pmic_adc_enable(bool enable)
{
	int ret = 0;
	u8 reg_buf = 0;

	ret = XR_SPMI_READ(AUXADC_CTRL_SETUP_REG, &reg_buf);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	if (enable) {

		reg_buf |= BIT(AUXADC_CTRL_SETUP_REG_SW_AUXADC_EN_SHIFT);
	} else {

		reg_buf &= (~BIT(AUXADC_CTRL_SETUP_REG_SW_AUXADC_EN_SHIFT));
	}

	ret = XR_SPMI_WRITE(AUXADC_CTRL_SETUP_REG, reg_buf);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	return ret;
}

static int xr_pmic_adc_sample_trigger(enum adc_ch_type ch, enum adc_ctrl_mode mode)
{
	int ret = 0;
	u8 reg_val;

	reg_val = (u8)(ch << AUXADC_CTRL_SETUP_REG_SW_AUXADC_CHANNEL_SEL_SHIFT) |
		  (u8)(mode << AUXADC_CTRL_SETUP_REG_SW_MODE_SHIFT) |
		  BIT(AUXADC_CTRL_SETUP_REG_SW_AUXADC_EN_SHIFT);
	ret = XR_SPMI_WRITE(AUXADC_CTRL_SETUP_REG, reg_val);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	reg_val = BIT(AUXADC_CTRL_AUXADC_START_REG_SW_AUXADC_START_SHIFT);
	ret = XR_SPMI_WRITE(AUXADC_CTRL_AUXADC_START_REG, reg_val);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	return XR_ADC_OK;
}

static int xr_pmic_adc_get_offset(u16 *offset_code)
{
	int ret = XR_ADC_OK;
	u32 trans_data;
	u8 trans_data_l = 0, trans_data_h = 0;
	u8 reg_val;

	reg_val = BIT(AUXADC_CTRL_CAL_SETUP_SW_AUXADC_CAL_EN_SHIFT);
	ret = XR_SPMI_WRITE(AUXADC_CTRL_CAL_SETUP, reg_val);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	ret = xr_pmic_adc_enable(true);
	if (ret != XR_ADC_OK)
		return ret;

	UDELAY(ADC_EN_TO_START_TIME_US);
	reg_val = BIT(AUXADC_CTRL_AUXADC_START_REG_SW_AUXADC_START_SHIFT);
	ret = XR_SPMI_WRITE(AUXADC_CTRL_AUXADC_START_REG, reg_val);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	ret = xr_pmic_adc_poll_wait_done(ADC_CONV_TIMEOUT_DELAY_US);
	if (ret != XR_ADC_OK)
		return ret;

	ret = xr_pmic_adc_check_err_event();
	if (ret != XR_ADC_OK)
		return ret;

	ret = XR_SPMI_READ(AUXADC_CTRL_AUXADC_CAL_DATAL_REG, &trans_data_l);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;
	ret = XR_SPMI_READ(AUXADC_CTRL_AUXADC_CAL_DATAH_REG, &trans_data_h);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;
	trans_data = (u16)((trans_data_h << BIT_PER_BYTE) | trans_data_l);

	*offset_code = (u16)(trans_data - OFF_SET_VAL);

	return ret;
}

static int xr_pmic_adc_configure(void)
{
	int ret;

	ret = xr_pmic_adc_wait_coul_idle();
	if (ret != XR_ADC_OK)
		return ret;

	ret = xr_pmic_adc_power_en(true);
	if (ret != XR_ADC_OK)
		return XR_ADC_SPMI_FAIL;

	UDELAY(ADC_LDO_TO_EN_TIME_US);

	return ret;
}

static inline int xr_pmic_adc_get_reg_code(u8 ch, u8 mode, u16 *reg_code)
{
	int ret;
	u16 offset_code = 0;

	if ((!xr_pmic_adc_check_ch(ch)) || (!xr_pmic_adc_check_mode(mode))) {
		return XR_ADC_ERR_INVALID;
	}

	ret = xr_pmic_adc_configure();
	if (ret != XR_ADC_OK)
		return ret;

	if (mode == ADC_MODE_NORMAL) {
		ret = xr_pmic_adc_get_offset(&offset_code);
		if (ret != XR_ADC_OK)
			return ret;
	}

	ret = xr_pmic_adc_sample_trigger(ch, mode);
	if (ret != XR_ADC_OK)
		return ret;

	ret = xr_pmic_adc_poll_wait_done(ADC_CONV_TIMEOUT_DELAY_US);
	if (ret != XR_ADC_OK)
		return ret;

	ret = xr_pmic_adc_check_err_event();
	if (ret != XR_ADC_OK)
		return ret;

	ret = xr_pmic_adc_read_reg_code(offset_code, reg_code);
	if (ret != XR_ADC_OK)
		return ret;

	ret = xr_pmic_adc_enable(false);
	if (ret != XR_ADC_OK)
		return ret;

	ret = xr_pmic_adc_power_en(false);
	if (ret != XR_ADC_OK)
		return ret;

	return XR_ADC_OK;
}

static inline u16 xr_pmic_adc_reg_code_to_mv(u16 reg_code)
{
	return (reg_code * MV_1800) / ADC_MEASURE_NUM;
}

static inline u8 xr_pmic_adc_mv_to_board_id(u16 mv)
{
	u8 index;

	for (index = 0; index < BOARD_ID_NUMS; index++) {
		if (mv < xring_o3_board_id[index].voltage) {
			return (u8)xring_o3_board_id[index].id;
		}
	}

	return BOARD_ID_ERR;
}

#endif
