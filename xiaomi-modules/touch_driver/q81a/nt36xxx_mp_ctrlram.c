/*
 * Copyright (C) 2024 Novatek, Inc.
 *
 * $Revision: 153729 $
 * $Date: 2024-11-21 10:57:08 +0800 (週四, 21 十一月 2024) $
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 */

#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/slab.h>
#include <linux/firmware.h>
#include <linux/vmalloc.h>
#include <linux/string.h>

#include "nt36xxx.h"
#include "nt36xxx_mp_ctrlram.h"

#if NVT_TOUCH_MP

#define NORMAL_MODE 0x00
#define TEST_MODE_2 0x22
#define MP_MODE_CC 0x41
#define FREQ_HOP_DISABLE 0x66
#define FREQ_HOP_ENABLE 0x65

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#define NVT_RESULT_INVALID 0
#define NVT_RESULT_PASS 2
#define NVT_RESULT_FAIL 1
#endif /* CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

#define MP_LIMIT_CSV_FILE "MP_Setting_Criteria" /* Ex. MP_Setting_Criteria_5F86.csv*/

#define SHORT_TEST_CSV_FILE "/data/local/tmp/ShortTest.csv"
#define OPEN_TEST_CSV_FILE "/data/local/tmp/OpenTest.csv"
#define FW_RAWDATA_CSV_FILE "/data/local/tmp/FWRawdataTest.csv"
#define FW_CC_CSV_FILE "/data/local/tmp/FWCCTest.csv"
#define NOISE_TEST_CSV_FILE "/data/local/tmp/NoiseTest.csv"
#define PEN_FW_RAW_TEST_CSV_FILE "/data/local/tmp/PenFWRawTest.csv"
#define PEN_NOISE_TEST_CSV_FILE "/data/local/tmp/PenNoiseTest.csv"

#define nvt_mp_seq_printf(m, fmt, args...) do {	\
	seq_printf(m, fmt, ##args);	\
	if (!nvt_mp_test_result_printed)	\
		printk(fmt, ##args);	\
} while (0)

static uint8_t *RecordResult_Short = NULL;
static uint8_t *RecordResult_Open = NULL;
static uint8_t *RecordResult_FW_Rawdata = NULL;
static uint8_t *RecordResult_FW_CC = NULL;
static uint8_t *RecordResult_FW_DiffMax = NULL;
static uint8_t *RecordResult_FW_DiffMin = NULL;
static uint8_t *RecordResult_PenTipX_Raw = NULL;
static uint8_t *RecordResult_PenTipY_Raw = NULL;
static uint8_t *RecordResult_PenRingX_Raw = NULL;
static uint8_t *RecordResult_PenRingY_Raw = NULL;
static uint8_t *RecordResult_PenTipX_DiffMax = NULL;
static uint8_t *RecordResult_PenTipX_DiffMin = NULL;
static uint8_t *RecordResult_PenTipY_DiffMax = NULL;
static uint8_t *RecordResult_PenTipY_DiffMin = NULL;
static uint8_t *RecordResult_PenRingX_DiffMax = NULL;
static uint8_t *RecordResult_PenRingX_DiffMin = NULL;
static uint8_t *RecordResult_PenRingY_DiffMax = NULL;
static uint8_t *RecordResult_PenRingY_DiffMin = NULL;

static int32_t TestResult_Short = 0;
static int32_t TestResult_Open = 0;
static int32_t TestResult_FW_Rawdata = 0;
static int32_t TestResult_FW_CC = 0;
static int32_t TestResult_Noise = 0;
static int32_t TestResult_FW_DiffMax = 0;
static int32_t TestResult_FW_DiffMin = 0;
static int32_t TestResult_Pen_FW_Raw = 0;
static int32_t TestResult_PenTipX_Raw = 0;
static int32_t TestResult_PenTipY_Raw = 0;
static int32_t TestResult_PenRingX_Raw = 0;
static int32_t TestResult_PenRingY_Raw = 0;
static int32_t TestResult_Pen_Noise = 0;
static int32_t TestResult_PenTipX_DiffMax = 0;
static int32_t TestResult_PenTipX_DiffMin = 0;
static int32_t TestResult_PenTipY_DiffMax = 0;
static int32_t TestResult_PenTipY_DiffMin = 0;
static int32_t TestResult_PenRingX_DiffMax = 0;
static int32_t TestResult_PenRingX_DiffMin = 0;
static int32_t TestResult_PenRingY_DiffMax = 0;
static int32_t TestResult_PenRingY_DiffMin = 0;

static int32_t *RawData_Short = NULL;
static int32_t *RawData_Open = NULL;
static int32_t *RawData_Diff = NULL;
static int32_t *RawData_Diff_Min = NULL;
static int32_t *RawData_Diff_Max = NULL;
static int32_t *RawData_FW_Rawdata = NULL;
static int32_t *RawData_FW_CC = NULL;
static int32_t *RawData_PenTipX_Raw = NULL;
static int32_t *RawData_PenTipY_Raw = NULL;
static int32_t *RawData_PenRingX_Raw = NULL;
static int32_t *RawData_PenRingY_Raw = NULL;
static int32_t *RawData_PenTipX_DiffMin = NULL;
static int32_t *RawData_PenTipX_DiffMax = NULL;
static int32_t *RawData_PenTipY_DiffMin = NULL;
static int32_t *RawData_PenTipY_DiffMax = NULL;
static int32_t *RawData_PenRingX_DiffMin = NULL;
static int32_t *RawData_PenRingX_DiffMax = NULL;
static int32_t *RawData_PenRingY_DiffMin = NULL;
static int32_t *RawData_PenRingY_DiffMax = NULL;

static struct proc_dir_entry *NVT_proc_selftest_entry = NULL;
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
static struct proc_dir_entry *NVT_proc_aftersales_test_entry;
#endif /* #ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

static int8_t nvt_mp_test_result_printed = 0;
static uint8_t fw_ver = 0;
static uint16_t nvt_pid = 0;

extern void nvt_change_mode(uint8_t mode);
extern uint8_t nvt_get_fw_pipe(void);
extern void nvt_read_mdata(uint32_t xdata_addr, uint32_t xdata_btn_addr);
extern void nvt_get_mdata(int32_t *buf, uint8_t *m_x_num, uint8_t *m_y_num);
extern void nvt_read_get_num_mdata(uint32_t xdata_addr, int32_t *buffer, uint32_t num);
extern int32_t nvt_set_extend_custom_cmd(uint8_t sub_cmd, int16_t value);
int32_t nvt_load_mp_setting_criteria_from_csv(void);

enum mp_criteria_type {
	TYPE_STRING,
	TYPE_ITEM,
	TYPE_AIN,
	TYPE_ARRAY,
	TYPE_ARRAY_PEN_X,
	TYPE_ARRAY_PEN_Y
};

struct mp_criteria_item {
	const char *name;
	void *data;
	uint8_t type;
};

struct mp_criteria_item mp_criteria_item_table[] = {
	{"Limit_Version:", Limit_Version, TYPE_STRING},
	{"IC_X_CFG_SIZE:", &IC_X_CFG_SIZE, TYPE_ITEM},
	{"IC_Y_CFG_SIZE:", &IC_Y_CFG_SIZE, TYPE_ITEM},
	{"X_Channel:", &X_Channel, TYPE_ITEM},
	{"Y_Channel:", &Y_Channel, TYPE_ITEM},
	{"AIN_X:", &AIN_X, TYPE_AIN},
	{"AIN_Y:", &AIN_Y, TYPE_AIN},
#if TOUCH_KEY_NUM > 0
	{"IC_KEY_CFG_SIZE:", &IC_KEY_CFG_SIZE, TYPE_ITEM},
	{"Key_Channel:", &Key_Channel, TYPE_ITEM},
	{"AIN_KEY:", &AIN_KEY, TYPE_AIN},
#endif
	{"PS_Config_Lmt_Short_Rawdata_P:", &PS_Config_Lmt_Short_Rawdata_P, TYPE_ARRAY},
	{"PS_Config_Lmt_Short_Rawdata_N:", &PS_Config_Lmt_Short_Rawdata_N, TYPE_ARRAY},
	{"PS_Config_Lmt_Open_Rawdata_P:", &PS_Config_Lmt_Open_Rawdata_P, TYPE_ARRAY},
	{"PS_Config_Lmt_Open_Rawdata_N:", &PS_Config_Lmt_Open_Rawdata_N, TYPE_ARRAY},
	{"PS_Config_Lmt_FW_Rawdata_P:", &PS_Config_Lmt_FW_Rawdata_P, TYPE_ARRAY},
	{"PS_Config_Lmt_FW_Rawdata_N:", &PS_Config_Lmt_FW_Rawdata_N, TYPE_ARRAY},
	{"PS_Config_Lmt_FW_CC_P:", &PS_Config_Lmt_FW_CC_P, TYPE_ARRAY},
	{"PS_Config_Lmt_FW_CC_N:", &PS_Config_Lmt_FW_CC_N, TYPE_ARRAY},
	{"PS_Config_Lmt_FW_Diff_P:", &PS_Config_Lmt_FW_Diff_P, TYPE_ARRAY},
	{"PS_Config_Lmt_FW_Diff_N:", &PS_Config_Lmt_FW_Diff_N, TYPE_ARRAY},
	{"PS_Config_Lmt_PenTipX_FW_Raw_P:", &PS_Config_Lmt_PenTipX_FW_Raw_P, TYPE_ARRAY_PEN_X},
	{"PS_Config_Lmt_PenTipX_FW_Raw_N:", &PS_Config_Lmt_PenTipX_FW_Raw_N, TYPE_ARRAY_PEN_X},
	{"PS_Config_Lmt_PenTipY_FW_Raw_P:", &PS_Config_Lmt_PenTipY_FW_Raw_P, TYPE_ARRAY_PEN_Y},
	{"PS_Config_Lmt_PenTipY_FW_Raw_N:", &PS_Config_Lmt_PenTipY_FW_Raw_N, TYPE_ARRAY_PEN_Y},
	{"PS_Config_Lmt_PenRingX_FW_Raw_P:", &PS_Config_Lmt_PenRingX_FW_Raw_P, TYPE_ARRAY_PEN_X},
	{"PS_Config_Lmt_PenRingX_FW_Raw_N:", &PS_Config_Lmt_PenRingX_FW_Raw_N, TYPE_ARRAY_PEN_X},
	{"PS_Config_Lmt_PenRingY_FW_Raw_P:", &PS_Config_Lmt_PenRingY_FW_Raw_P, TYPE_ARRAY_PEN_Y},
	{"PS_Config_Lmt_PenRingY_FW_Raw_N:", &PS_Config_Lmt_PenRingY_FW_Raw_N, TYPE_ARRAY_PEN_Y},
	{"PS_Config_Lmt_PenTipX_FW_Diff_P:", &PS_Config_Lmt_PenTipX_FW_Diff_P, TYPE_ARRAY_PEN_X},
	{"PS_Config_Lmt_PenTipX_FW_Diff_N:", &PS_Config_Lmt_PenTipX_FW_Diff_N, TYPE_ARRAY_PEN_X},
	{"PS_Config_Lmt_PenTipY_FW_Diff_P:", &PS_Config_Lmt_PenTipY_FW_Diff_P, TYPE_ARRAY_PEN_Y},
	{"PS_Config_Lmt_PenTipY_FW_Diff_N:", &PS_Config_Lmt_PenTipY_FW_Diff_N, TYPE_ARRAY_PEN_Y},
	{"PS_Config_Lmt_PenRingX_FW_Diff_P:", &PS_Config_Lmt_PenRingX_FW_Diff_P, TYPE_ARRAY_PEN_X},
	{"PS_Config_Lmt_PenRingX_FW_Diff_N:", &PS_Config_Lmt_PenRingX_FW_Diff_N, TYPE_ARRAY_PEN_X},
	{"PS_Config_Lmt_PenRingY_FW_Diff_P:", &PS_Config_Lmt_PenRingY_FW_Diff_P, TYPE_ARRAY_PEN_Y},
	{"PS_Config_Lmt_PenRingY_FW_Diff_N:", &PS_Config_Lmt_PenRingY_FW_Diff_N, TYPE_ARRAY_PEN_Y},
	{"PS_Config_Diff_Test_Frame:", &PS_Config_Diff_Test_Frame, TYPE_ITEM},
};

/*******************************************************
Description:
	Novatek touchscreen allocate buffer for mp selftest.

return:
	Executive outcomes. 0---succeed. -12---Out of memory
*******************************************************/
static int nvt_mp_buffer_init(void)
{
	size_t RecordResult_BufSize = X_Y_DIMENSION_MAX + IC_KEY_CFG_SIZE;
	size_t RawData_BufSize = (X_Y_DIMENSION_MAX + IC_KEY_CFG_SIZE) * sizeof(int32_t);
	size_t Pen_RecordResult_BufSize = PEN_X_Y_DIMENSION_MAX;
	size_t Pen_RawData_BufSize = PEN_X_Y_DIMENSION_MAX * sizeof(int32_t);

	RecordResult_Short = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
	if (!RecordResult_Short) {
		NVT_ERR("kzalloc for RecordResult_Short failed!\n");
		return -ENOMEM;
	}

	RecordResult_Open = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
	if (!RecordResult_Open) {
		NVT_ERR("kzalloc for RecordResult_Open failed!\n");
		return -ENOMEM;
	}

	RecordResult_FW_Rawdata = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
	if (!RecordResult_FW_Rawdata) {
		NVT_ERR("kzalloc for RecordResult_FW_Rawdata failed!\n");
		return -ENOMEM;
	}

	RecordResult_FW_CC = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
	if (!RecordResult_FW_CC) {
		NVT_ERR("kzalloc for RecordResult_FW_CC failed!\n");
		return -ENOMEM;
	}

	RecordResult_FW_DiffMax = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
	if (!RecordResult_FW_DiffMax) {
		NVT_ERR("kzalloc for RecordResult_FW_DiffMax failed!\n");
		return -ENOMEM;
	}

	RecordResult_FW_DiffMin = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
	if (!RecordResult_FW_DiffMin) {
		NVT_ERR("kzalloc for RecordResult_FW_DiffMin failed!\n");
		return -ENOMEM;
	}

	if (ts->pen_support) {
		RecordResult_PenTipX_Raw = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenTipX_Raw) {
			NVT_ERR("kzalloc for RecordResult_PenTipX_Raw failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenTipY_Raw = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenTipY_Raw) {
			NVT_ERR("kzalloc for RecordResult_PenTipY_Raw failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenRingX_Raw = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenRingX_Raw) {
			NVT_ERR("kzalloc for RecordResult_PenRingX_Raw failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenRingY_Raw = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenRingY_Raw) {
			NVT_ERR("kzalloc for RecordResult_PenRingY_Raw failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenTipX_DiffMax = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenTipX_DiffMax) {
			NVT_ERR("kzalloc for RecordResult_PenTipX_DiffMax failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenTipX_DiffMin = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenTipX_DiffMin) {
			NVT_ERR("kzalloc for RecordResult_PenTipX_DiffMin failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenTipY_DiffMax = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenTipY_DiffMax) {
			NVT_ERR("kzalloc for RecordResult_PenTipY_DiffMax failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenTipY_DiffMin = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenTipY_DiffMin) {
			NVT_ERR("kzalloc for RecordResult_PenTipY_DiffMin failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenRingX_DiffMax = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenRingX_DiffMax) {
			NVT_ERR("kzalloc for RecordResult_PenRingX_DiffMax failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenRingX_DiffMin = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenRingX_DiffMin) {
			NVT_ERR("kzalloc for RecordResult_PenRingX_DiffMin failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenRingY_DiffMax = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenRingY_DiffMax) {
			NVT_ERR("kzalloc for RecordResult_PenRingY_DiffMax failed!\n");
			return -ENOMEM;
		}

		RecordResult_PenRingY_DiffMin = (uint8_t *)kzalloc(Pen_RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_PenRingY_DiffMin) {
			NVT_ERR("kzalloc for RecordResult_PenRingY_DiffMin failed!\n");
			return -ENOMEM;
		}
	} /* if (ts->pen_support) */

	RawData_Short = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_Short) {
		NVT_ERR("kzalloc for RawData_Short failed!\n");
		return -ENOMEM;
	}

	RawData_Open = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_Open) {
		NVT_ERR("kzalloc for RawData_Open failed!\n");
		return -ENOMEM;
	}

	RawData_Diff = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_Diff) {
		NVT_ERR("kzalloc for RawData_Diff failed!\n");
		return -ENOMEM;
	}

	RawData_Diff_Min = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_Diff_Min) {
		NVT_ERR("kzalloc for RawData_Diff_Min failed!\n");
		return -ENOMEM;
	}

	RawData_Diff_Max = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_Diff_Max) {
		NVT_ERR("kzalloc for RawData_Diff_Max failed!\n");
		return -ENOMEM;
	}

	RawData_FW_Rawdata = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_FW_Rawdata) {
		NVT_ERR("kzalloc for RawData_FW_Rawdata failed!\n");
		return -ENOMEM;
	}

	RawData_FW_CC = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_FW_CC) {
		NVT_ERR("kzalloc for RawData_FW_CC failed!\n");
		return -ENOMEM;
	}

	if (ts->pen_support) {
		RawData_PenTipX_Raw = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenTipX_Raw) {
			NVT_ERR("kzalloc for RawData_PenTipX_Raw failed!\n");
			return -ENOMEM;
		}

		RawData_PenTipY_Raw = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenTipY_Raw) {
			NVT_ERR("kzalloc for RawData_PenTipY_Raw failed!\n");
			return -ENOMEM;
		}

		RawData_PenRingX_Raw = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenRingX_Raw) {
			NVT_ERR("kzalloc for RawData_PenRingX_Raw failed!\n");
			return -ENOMEM;
		}

		RawData_PenRingY_Raw = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenRingY_Raw) {
			NVT_ERR("kzalloc for RawData_PenRingY_Raw failed!\n");
			return -ENOMEM;
		}

		RawData_PenTipX_DiffMax = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenTipX_DiffMax) {
			NVT_ERR("kzalloc for RawData_PenTipX_DiffMax failed!\n");
			return -ENOMEM;
		}

		RawData_PenTipX_DiffMin = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenTipX_DiffMin) {
			NVT_ERR("kzalloc for RawData_PenTipX_DiffMin failed!\n");
			return -ENOMEM;
		}

		RawData_PenTipY_DiffMax = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenTipY_DiffMax) {
			NVT_ERR("kzalloc for RawData_PenTipY_DiffMax failed!\n");
			return -ENOMEM;
		}

		RawData_PenTipY_DiffMin = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenTipY_DiffMin) {
			NVT_ERR("kzalloc for RawData_PenTipY_DiffMin failed!\n");
			return -ENOMEM;
		}

		RawData_PenRingX_DiffMax = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenRingX_DiffMax) {
			NVT_ERR("kzalloc for RawData_PenRingX_DiffMax failed!\n");
			return -ENOMEM;
		}

		RawData_PenRingX_DiffMin = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenRingX_DiffMin) {
			NVT_ERR("kzalloc for RawData_PenRingX_DiffMin failed!\n");
			return -ENOMEM;
		}

		RawData_PenRingY_DiffMax = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenRingY_DiffMax) {
			NVT_ERR("kzalloc for RawData_PenRingY_DiffMax failed!\n");
			return -ENOMEM;
		}

		RawData_PenRingY_DiffMin = (int32_t *)kzalloc(Pen_RawData_BufSize, GFP_KERNEL);
		if (!RawData_PenRingY_DiffMin) {
			NVT_ERR("kzalloc for RawData_PenRingY_DiffMin failed!\n");
			return -ENOMEM;
		}
	} /* if (ts->pen_support) */

	return 0;
}

/*******************************************************
Description:
	Novatek touchscreen free buffer for mp selftest.

return:
	n.a.
*******************************************************/
static void nvt_mp_buffer_deinit(void)
{
	if (RecordResult_Short) {
		kfree(RecordResult_Short);
		RecordResult_Short = NULL;
	}

	if (RecordResult_Open) {
		kfree(RecordResult_Open);
		RecordResult_Open = NULL;
	}

	if (RecordResult_FW_Rawdata) {
		kfree(RecordResult_FW_Rawdata);
		RecordResult_FW_Rawdata = NULL;
	}

	if (RecordResult_FW_CC) {
		kfree(RecordResult_FW_CC);
		RecordResult_FW_CC = NULL;
	}

	if (RecordResult_FW_DiffMax) {
		kfree(RecordResult_FW_DiffMax);
		RecordResult_FW_DiffMax = NULL;
	}

	if (RecordResult_FW_DiffMin) {
		kfree(RecordResult_FW_DiffMin);
		RecordResult_FW_DiffMin = NULL;
	}

	if (ts->pen_support) {
		if (RecordResult_PenTipX_Raw) {
			kfree(RecordResult_PenTipX_Raw);
			RecordResult_PenTipX_Raw = NULL;
		}

		if (RecordResult_PenTipY_Raw) {
			kfree(RecordResult_PenTipY_Raw);
			RecordResult_PenTipY_Raw = NULL;
		}

		if (RecordResult_PenRingX_Raw) {
			kfree(RecordResult_PenRingX_Raw);
			RecordResult_PenRingX_Raw = NULL;
		}

		if (RecordResult_PenRingY_Raw) {
			kfree(RecordResult_PenRingY_Raw);
			RecordResult_PenRingY_Raw = NULL;
		}

		if (RecordResult_PenTipX_DiffMax) {
			kfree(RecordResult_PenTipX_DiffMax);
			RecordResult_PenTipX_DiffMax = NULL;
		}

		if (RecordResult_PenTipX_DiffMin) {
			kfree(RecordResult_PenTipX_DiffMin);
			RecordResult_PenTipX_DiffMin = NULL;
		}

		if (RecordResult_PenTipY_DiffMax) {
			kfree(RecordResult_PenTipY_DiffMax);
			RecordResult_PenTipY_DiffMax = NULL;
		}

		if (RecordResult_PenTipY_DiffMin) {
			kfree(RecordResult_PenTipY_DiffMin);
			RecordResult_PenTipY_DiffMin = NULL;
		}

		if (RecordResult_PenRingX_DiffMax) {
			kfree(RecordResult_PenRingX_DiffMax);
			RecordResult_PenRingX_DiffMax = NULL;
		}

		if (RecordResult_PenRingX_DiffMin) {
			kfree(RecordResult_PenRingX_DiffMin);
			RecordResult_PenRingX_DiffMin = NULL;
		}

		if (RecordResult_PenRingY_DiffMax) {
			kfree(RecordResult_PenRingY_DiffMax);
			RecordResult_PenRingY_DiffMax = NULL;
		}

		if (RecordResult_PenRingY_DiffMin) {
			kfree(RecordResult_PenRingY_DiffMin);
			RecordResult_PenRingY_DiffMin = NULL;
		}
	} /* if (ts->pen_support) */

	if (RawData_Short) {
		kfree(RawData_Short);
		RawData_Short = NULL;
	}

	if (RawData_Open) {
		kfree(RawData_Open);
		RawData_Open = NULL;
	}

	if (RawData_Diff) {
		kfree(RawData_Diff);
		RawData_Diff = NULL;
	}

	if (RawData_Diff_Min) {
		kfree(RawData_Diff_Min);
		RawData_Diff_Min = NULL;
	}

	if (RawData_Diff_Max) {
		kfree(RawData_Diff_Max);
		RawData_Diff_Max = NULL;
	}

	if (RawData_FW_Rawdata) {
		kfree(RawData_FW_Rawdata);
		RawData_FW_Rawdata = NULL;
	}

	if (RawData_FW_CC) {
		kfree(RawData_FW_CC);
		RawData_FW_CC = NULL;
	}

	if (ts->pen_support) {
		if (RawData_PenTipX_Raw) {
			kfree(RawData_PenTipX_Raw);
			RawData_PenTipX_Raw = NULL;
		}

		if (RawData_PenTipY_Raw) {
			kfree(RawData_PenTipY_Raw);
			RawData_PenTipY_Raw = NULL;
		}

		if (RawData_PenRingX_Raw) {
			kfree(RawData_PenRingX_Raw);
			RawData_PenRingX_Raw = NULL;
		}

		if (RawData_PenRingY_Raw) {
			kfree(RawData_PenRingY_Raw);
			RawData_PenRingY_Raw = NULL;
		}

		if (RawData_PenTipX_DiffMax) {
			kfree(RawData_PenTipX_DiffMax);
			RawData_PenTipX_DiffMax = NULL;
		}

		if (RawData_PenTipX_DiffMin) {
			kfree(RawData_PenTipX_DiffMin);
			RawData_PenTipX_DiffMin = NULL;
		}

		if (RawData_PenTipY_DiffMax) {
			kfree(RawData_PenTipY_DiffMax);
			RawData_PenTipY_DiffMax = NULL;
		}

		if (RawData_PenTipY_DiffMin) {
			kfree(RawData_PenTipY_DiffMin);
			RawData_PenTipY_DiffMin = NULL;
		}

		if (RawData_PenRingX_DiffMax) {
			kfree(RawData_PenRingX_DiffMax);
			RawData_PenRingX_DiffMax = NULL;
		}

		if (RawData_PenRingX_DiffMin) {
			kfree(RawData_PenRingX_DiffMin);
			RawData_PenRingX_DiffMin = NULL;
		}

		if (RawData_PenRingY_DiffMax) {
			kfree(RawData_PenRingY_DiffMax);
			RawData_PenRingY_DiffMax = NULL;
		}

		if (RawData_PenRingY_DiffMin) {
			kfree(RawData_PenRingY_DiffMin);
			RawData_PenRingY_DiffMin = NULL;
		}
	} /* if (ts->pen_support) */
}

static void nvt_print_data_log_in_one_line(int32_t *data, int32_t data_num)
{
	char *tmp_log = NULL;
	int32_t i = 0;

	tmp_log = (char *)kzalloc(data_num * 7 + 1, GFP_KERNEL);
	if (!tmp_log) {
		NVT_ERR("kzalloc for tmp_log failed!\n ");
		return;
	}

	for (i = 0; i < data_num; i++) {
		sprintf(tmp_log + i * 7, "%6d,", data[i]);
	}
	tmp_log[data_num * 7] = '\0';
	printk("%s", tmp_log);
	if (tmp_log) {
		kfree(tmp_log);
		tmp_log = NULL;
	}

	return;
}

static void nvt_print_result_log_in_one_line(uint8_t *result, int32_t result_num)
{
	char *tmp_log = NULL;
	int32_t i = 0;

	tmp_log = (char *)kzalloc(result_num * 6 + 1, GFP_KERNEL);
	if (!tmp_log) {
		NVT_ERR("kzalloc for tmp_log failed!\n ");
		return;
	}

	for (i = 0; i < result_num; i++) {
		sprintf(tmp_log + i * 6, "0x%02X, ", result[i]);
	}
	tmp_log[result_num * 6] = '\0';
	printk("%s", tmp_log);
	if (tmp_log) {
		kfree(tmp_log);
		tmp_log = NULL;
	}

	return;
}

/*******************************************************
Description:
	Novatek touchscreen self-test criteria print function.

return:
	n.a.
*******************************************************/
static void nvt_print_data_array(int32_t *array, int32_t x_ch, int32_t y_ch)
{
	int32_t j = 0;

	for (j = 0; j < y_ch; j++) {
		nvt_print_data_log_in_one_line(array + j * x_ch, x_ch);
		printk("\n");
	}
#if TOUCH_KEY_NUM > 0
	nvt_print_data_log_in_one_line(array + y_ch * x_ch, Key_Channel);
	printk("\n");
#endif /* #if TOUCH_KEY_NUM > 0 */
}

void nvt_print_criteria(void)
{
	NVT_LOG("++\n");

	//---Limit_Version---
	printk("Limit_Version: %s\n", ts->limit_version);

	//---PS_Config_Lmt_Short_Rawdata---
	printk("PS_Config_Lmt_Short_Rawdata_P:\n");
	nvt_print_data_array(PS_Config_Lmt_Short_Rawdata_P, X_Channel, Y_Channel);
	printk("PS_Config_Lmt_Short_Rawdata_N:\n");
	nvt_print_data_array(PS_Config_Lmt_Short_Rawdata_N, X_Channel, Y_Channel);

	//---PS_Config_Lmt_Open_Rawdata---
	printk("PS_Config_Lmt_Open_Rawdata_P:\n");
	nvt_print_data_array(PS_Config_Lmt_Open_Rawdata_P, X_Channel, Y_Channel);
	printk("PS_Config_Lmt_Open_Rawdata_N:\n");
	nvt_print_data_array(PS_Config_Lmt_Open_Rawdata_N, X_Channel, Y_Channel);

	//---PS_Config_Lmt_FW_Rawdata---
	printk("PS_Config_Lmt_FW_Rawdata_P:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_Rawdata_P, X_Channel, Y_Channel);
	printk("PS_Config_Lmt_FW_Rawdata_N:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_Rawdata_N, X_Channel, Y_Channel);

	//---PS_Config_Lmt_FW_CC---
	printk("PS_Config_Lmt_FW_CC_P:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_CC_P, X_Channel, Y_Channel);
	printk("PS_Config_Lmt_FW_CC_N:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_CC_N, X_Channel, Y_Channel);

	//---PS_Config_Lmt_FW_Diff---
	printk("PS_Config_Lmt_FW_Diff_P:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_Diff_P, X_Channel, Y_Channel);
	printk("PS_Config_Lmt_FW_Diff_N:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_Diff_N, X_Channel, Y_Channel);

	if (ts->pen_support) {
		//---PS_Config_Lmt_PenTipX_FW_Raw---
		printk("PS_Config_Lmt_PenTipX_FW_Raw_P:\n");
		nvt_print_data_array(PS_Config_Lmt_PenTipX_FW_Raw_P, ts->x_num, ts->y_gang_num);
		printk("PS_Config_Lmt_PenTipX_FW_Raw_N:\n");
		nvt_print_data_array(PS_Config_Lmt_PenTipX_FW_Raw_N, ts->x_num, ts->y_gang_num);

		//---PS_Config_Lmt_PenTipY_FW_Raw---
		printk("PS_Config_Lmt_PenTipY_FW_Raw_P:\n");
		nvt_print_data_array(PS_Config_Lmt_PenTipY_FW_Raw_P, ts->x_gang_num, ts->y_num);
		printk("PS_Config_Lmt_PenTipY_FW_Raw_N:\n");
		nvt_print_data_array(PS_Config_Lmt_PenTipY_FW_Raw_N, ts->x_gang_num, ts->y_num);

		//---PS_Config_Lmt_PenRingX_FW_Raw---
		printk("PS_Config_Lmt_PenRingX_FW_Raw_P:\n");
		nvt_print_data_array(PS_Config_Lmt_PenRingX_FW_Raw_P, ts->x_num, ts->y_gang_num);
		printk("PS_Config_Lmt_PenRingX_FW_Raw_N:\n");
		nvt_print_data_array(PS_Config_Lmt_PenRingX_FW_Raw_N, ts->x_num, ts->y_gang_num);

		//---PS_Config_Lmt_PenRingY_FW_Raw---
		printk("PS_Config_Lmt_PenRingY_FW_Raw_P:\n");
		nvt_print_data_array(PS_Config_Lmt_PenRingY_FW_Raw_P, ts->x_gang_num, ts->y_num);
		printk("PS_Config_Lmt_PenRingY_FW_Raw_N:\n");
		nvt_print_data_array(PS_Config_Lmt_PenRingY_FW_Raw_N, ts->x_gang_num, ts->y_num);

		//---PS_Config_Lmt_PenTipX_FW_Diff---
		printk("PS_Config_Lmt_PenTipX_FW_Diff_P:\n");
		nvt_print_data_array(PS_Config_Lmt_PenTipX_FW_Diff_P, ts->x_num, ts->y_gang_num);
		printk("PS_Config_Lmt_PenTipX_FW_Diff_N:\n");
		nvt_print_data_array(PS_Config_Lmt_PenTipX_FW_Diff_N, ts->x_num, ts->y_gang_num);

		//---PS_Config_Lmt_PenTipY_FW_Diff---
		printk("PS_Config_Lmt_PenTipY_FW_Diff_P:\n");
		nvt_print_data_array(PS_Config_Lmt_PenTipY_FW_Diff_P, ts->x_gang_num, ts->y_num);
		printk("PS_Config_Lmt_PenTipY_FW_Diff_N:\n");
		nvt_print_data_array(PS_Config_Lmt_PenTipY_FW_Diff_N, ts->x_gang_num, ts->y_num);

		//---PS_Config_Lmt_PenRingX_FW_Diff---
		printk("PS_Config_Lmt_PenRingX_FW_Diff_P:\n");
		nvt_print_data_array(PS_Config_Lmt_PenRingX_FW_Diff_P, ts->x_num, ts->y_gang_num);
		printk("PS_Config_Lmt_PenRingX_FW_Diff_N:\n");
		nvt_print_data_array(PS_Config_Lmt_PenRingX_FW_Diff_N, ts->x_num, ts->y_gang_num);

		//---PS_Config_Lmt_PenRingY_FW_Diff---
		printk("PS_Config_Lmt_PenRingY_FW_Diff_P:\n");
		nvt_print_data_array(PS_Config_Lmt_PenRingY_FW_Diff_P, ts->x_gang_num, ts->y_num);
		printk("PS_Config_Lmt_PenRingY_FW_Diff_N:\n");
		nvt_print_data_array(PS_Config_Lmt_PenRingY_FW_Diff_N, ts->x_gang_num, ts->y_num);
	} /* if (ts->pen_support) */

	NVT_LOG("--\n");
}

#if NVT_SAVE_TEST_DATA_IN_FILE
static int32_t nvt_save_rawdata_to_csv(int32_t *rawdata, uint8_t x_ch, uint8_t y_ch, const char *file_path, uint32_t offset)
{
	int32_t x = 0;
	int32_t y = 0;
	int32_t iArrayIndex = 0;
	struct file *fp = NULL;
	char *fbufp = NULL;
#ifdef HAVE_VFS_WRITE
	mm_segment_t org_fs;
#endif
	int32_t write_ret = 0;
	uint32_t output_len = 0;
	loff_t pos = 0;
#if TOUCH_KEY_NUM > 0
	int32_t k = 0;
	int32_t keydata_output_offset = 0;
#endif /* #if TOUCH_KEY_NUM > 0 */

	printk("%s:++, file_path=%s\n", __func__, file_path);
	fbufp = (char *)kzalloc(x_ch * y_ch * 7 + y_ch * 2 + Key_Channel * 7 + 1, GFP_KERNEL);
	if (!fbufp) {
		NVT_ERR("kzalloc for fbufp failed!\n");
		return -ENOMEM;
	}

	for (y = 0; y < y_ch; y++) {
		for (x = 0; x < x_ch; x++) {
			iArrayIndex = y * x_ch + x;
			sprintf(fbufp + iArrayIndex * 7 + y * 2, "%6d,", rawdata[iArrayIndex]);
		}
		nvt_print_data_log_in_one_line(rawdata + y * x_ch, x_ch);
		printk("\n");
		sprintf(fbufp + (iArrayIndex + 1) * 7 + y * 2,"\r\n");
	}
#if TOUCH_KEY_NUM > 0
	keydata_output_offset = y_ch * x_ch * 7 + y_ch * 2;
	for (k = 0; k < Key_Channel; k++) {
		iArrayIndex = y_ch * x_ch + k;
		sprintf(fbufp + keydata_output_offset + k * 7, "%6d,", rawdata[iArrayIndex]);
	}
	nvt_print_data_log_in_one_line(rawdata + y_ch * x_ch, Key_Channel);
	printk("\n");
	sprintf(fbufp + y_ch * x_ch * 7 + y_ch * 2 + Key_Channel * 7, "\r\n");
#endif /* #if TOUCH_KEY_NUM > 0 */

	if (offset == 0)
		fp = filp_open(file_path, O_RDWR | O_CREAT | O_TRUNC, 0666);
	else
		fp = filp_open(file_path, O_RDWR | O_CREAT, 0666);
	if (fp == NULL || IS_ERR(fp)) {
		NVT_ERR("open %s failed, errno=%ld\n", file_path, PTR_ERR(fp));
		if (fbufp) {
			kfree(fbufp);
			fbufp = NULL;
		}
		return -1;
	}

#if TOUCH_KEY_NUM > 0
	output_len = y_ch * x_ch * 7 + y_ch * 2 + Key_Channel * 7 + 2;
#else
	output_len = y_ch * x_ch * 7 + y_ch * 2;
#endif /* #if TOUCH_KEY_NUM > 0 */
	pos = offset;
#ifdef HAVE_VFS_WRITE
	org_fs = get_fs();
	set_fs(KERNEL_DS);
	write_ret = vfs_write(fp, (char __user *)fbufp, output_len, &pos);
	set_fs(org_fs);
#else
	write_ret = kernel_write(fp, fbufp, output_len, &pos);
#endif /* #ifdef HAVE_VFS_WRITE */
	if (write_ret <= 0) {
		NVT_ERR("write %s failed, output_len=%u, write_ret=%d\n", file_path, output_len, write_ret);
		if (fp) {
			filp_close(fp, NULL);
			fp = NULL;
		}
		if (fbufp) {
			kfree(fbufp);
			fbufp = NULL;
		}
		return -1;
	}

	if (fp) {
		filp_close(fp, NULL);
		fp = NULL;
	}
	if (fbufp) {
		kfree(fbufp);
		fbufp = NULL;
	}

	printk("%s:--\n", __func__);

	return 0;
}
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

static int32_t nvt_polling_hand_shake_status(void)
{
	uint8_t buf[8] = {0};
	int32_t i = 0;
	const int32_t retry = 250;

	usleep_range(20000, 20000);

	for (i = 0; i < retry; i++) {
		//---set xdata index to EVENT BUF ADDR---
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE);

		//---read fw status---
		buf[0] = EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE;
		buf[1] = 0x00;
		CTP_SPI_READ(ts->client, buf, 2);

		if ((buf[1] == 0xA0) || (buf[1] == 0xA1))
			break;

		usleep_range(20000, 20000);
	}

	if (i >= retry) {
		NVT_ERR("polling hand shake status failed, buf[1]=0x%02X\n", buf[1]);

		// Read back 5 bytes from offset EVENT_MAP_HOST_CMD for debug check
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);

		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0x00;
		buf[2] = 0x00;
		buf[3] = 0x00;
		buf[4] = 0x00;
		buf[5] = 0x00;
		CTP_SPI_READ(ts->client, buf, 6);
		NVT_ERR("Read back 5 bytes from offset EVENT_MAP_HOST_CMD: 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X\n", buf[1], buf[2], buf[3], buf[4], buf[5]);

		return -1;
	} else {
		return 0;
	}
}

int8_t nvt_switch_FreqHopEnDis(uint8_t FreqHopEnDis)
{
	uint8_t buf[8] = {0};
	uint8_t retry = 0;
	int8_t ret = 0;

	NVT_LOG("++\n");

	for (retry = 0; retry < 20; retry++) {
		//---set xdata index to EVENT BUF ADDR---
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);

		//---switch FreqHopEnDis---
		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = FreqHopEnDis;
		CTP_SPI_WRITE(ts->client, buf, 2);

		msleep(35);

		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0xFF;
		CTP_SPI_READ(ts->client, buf, 2);

		if (buf[1] == 0x00)
			break;
	}

	if (unlikely(retry == 20)) {
		NVT_ERR("switch FreqHopEnDis 0x%02X failed, buf[1]=0x%02X\n", FreqHopEnDis, buf[1]);
		ret = -1;
	}

	NVT_LOG("--\n");

	return ret;
}

static int32_t nvt_read_baseline(int32_t *xdata)
{
	uint8_t x_num = 0;
	uint8_t y_num = 0;
	uint32_t x = 0;
	uint32_t y = 0;
	int32_t iArrayIndex = 0;
#if TOUCH_KEY_NUM > 0
	int32_t k = 0;
#endif /* #if TOUCH_KEY_NUM > 0 */

	NVT_LOG("++\n");

	nvt_read_mdata(ts->mmap->BASELINE_ADDR, ts->mmap->BASELINE_BTN_ADDR);

	nvt_get_mdata(xdata, &x_num, &y_num);

	for (y = 0; y < y_num; y++) {
		for (x = 0; x < x_num; x++) {
			iArrayIndex = y * x_num + x;
			xdata[iArrayIndex] = (int16_t)xdata[iArrayIndex];
		}
	}
#if TOUCH_KEY_NUM > 0
	for (k = 0; k < Key_Channel; k++) {
		iArrayIndex = Y_Channel * X_Channel + k;
		xdata[iArrayIndex] = (int16_t)xdata[iArrayIndex];
	}
#endif /* #if TOUCH_KEY_NUM > 0 */

	printk("%s:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	// Save Rawdata to CSV file
	if (nvt_save_rawdata_to_csv(xdata, X_Channel, Y_Channel, FW_RAWDATA_CSV_FILE, 0) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(xdata, X_Channel, Y_Channel);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */


	NVT_LOG("--\n");

	return 0;
}

static int32_t nvt_read_CC(int32_t *xdata)
{
	uint8_t x_num = 0;
	uint8_t y_num = 0;
	uint32_t x = 0;
	uint32_t y = 0;
	int32_t iArrayIndex = 0;
#if TOUCH_KEY_NUM > 0
	int32_t k = 0;
#endif /* #if TOUCH_KEY_NUM > 0 */

	NVT_LOG("++\n");

	if (nvt_get_fw_pipe() == 0)
		nvt_read_mdata(ts->mmap->DIFF_PIPE1_ADDR, ts->mmap->DIFF_BTN_PIPE1_ADDR);
	else
		nvt_read_mdata(ts->mmap->DIFF_PIPE0_ADDR, ts->mmap->DIFF_BTN_PIPE0_ADDR);

	nvt_get_mdata(xdata, &x_num, &y_num);

	for (y = 0; y < y_num; y++) {
		for (x = 0; x < x_num; x++) {
			iArrayIndex = y * x_num + x;
			xdata[iArrayIndex] = (int16_t)xdata[iArrayIndex];
		}
	}
#if TOUCH_KEY_NUM > 0
	for (k = 0; k < Key_Channel; k++) {
		iArrayIndex = Y_Channel * X_Channel + k;
		xdata[iArrayIndex] = (int16_t)xdata[iArrayIndex];
	}
#endif /* #if TOUCH_KEY_NUM > 0 */

	printk("%s:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	// Save Rawdata to CSV file
	if (nvt_save_rawdata_to_csv(xdata, X_Channel, Y_Channel, FW_CC_CSV_FILE, 0) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(xdata, X_Channel, Y_Channel);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	NVT_LOG("--\n");

	return 0;
}

#if TOUCH_THP_SUPPORT
static int32_t nvt_read_pen_raw(void)
#else /* #if TOUCH_THP_SUPPORT */
static int32_t nvt_read_pen_baseline(void)
#endif /* #if TOUCH_THP_SUPPORT */
{
#if NVT_SAVE_TEST_DATA_IN_FILE
	uint32_t csv_output_offset = 0;
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	NVT_LOG("++\n");

#if TOUCH_THP_SUPPORT
	nvt_read_get_num_mdata(ts->mmap->PEN_2D_RAW_TIP_X_ADDR, RawData_PenTipX_Raw, ts->x_num * ts->y_gang_num);
	nvt_read_get_num_mdata(ts->mmap->PEN_2D_RAW_TIP_Y_ADDR, RawData_PenTipY_Raw, ts->x_gang_num * ts->y_num);
	nvt_read_get_num_mdata(ts->mmap->PEN_2D_RAW_RING_X_ADDR, RawData_PenRingX_Raw, ts->x_num * ts->y_gang_num);
	nvt_read_get_num_mdata(ts->mmap->PEN_2D_RAW_RING_Y_ADDR, RawData_PenRingY_Raw, ts->x_gang_num * ts->y_num);
#else /* #if TOUCH_THP_SUPPORT */
	nvt_read_get_num_mdata(ts->mmap->PEN_2D_BL_TIP_X_ADDR, RawData_PenTipX_Raw, ts->x_num * ts->y_gang_num);
	nvt_read_get_num_mdata(ts->mmap->PEN_2D_BL_TIP_Y_ADDR, RawData_PenTipY_Raw, ts->x_gang_num * ts->y_num);
	nvt_read_get_num_mdata(ts->mmap->PEN_2D_BL_RING_X_ADDR, RawData_PenRingX_Raw, ts->x_num * ts->y_gang_num);
	nvt_read_get_num_mdata(ts->mmap->PEN_2D_BL_RING_Y_ADDR, RawData_PenRingY_Raw, ts->x_gang_num * ts->y_num);
#endif /* #if TOUCH_THP_SUPPORT */
	// Save Rawdata to CSV file
	printk("%s:RawData_PenTipX_Raw\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	if (nvt_save_rawdata_to_csv(RawData_PenTipX_Raw, ts->x_num, ts->y_gang_num, PEN_FW_RAW_TEST_CSV_FILE, csv_output_offset) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
	csv_output_offset += ts->y_gang_num * ts->x_num * 7 + ts->y_gang_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(RawData_PenTipX_Raw, ts->x_num, ts->y_gang_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	printk("%s:RawData_PenTipY_Raw\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	if (nvt_save_rawdata_to_csv(RawData_PenTipY_Raw, ts->x_gang_num, ts->y_num, PEN_FW_RAW_TEST_CSV_FILE, csv_output_offset) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
	csv_output_offset += ts->y_num * ts->x_gang_num * 7 + ts->y_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(RawData_PenTipY_Raw, ts->x_gang_num, ts->y_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	printk("%s:RawData_PenRingX_Raw\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	if (nvt_save_rawdata_to_csv(RawData_PenRingX_Raw, ts->x_num, ts->y_gang_num, PEN_FW_RAW_TEST_CSV_FILE, csv_output_offset) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
	csv_output_offset += ts->y_gang_num * ts->x_num * 7 + ts->y_gang_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(RawData_PenRingX_Raw, ts->x_num, ts->y_gang_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	printk("%s:RawData_PenRingY_Raw\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	if (nvt_save_rawdata_to_csv(RawData_PenRingY_Raw, ts->x_gang_num, ts->y_num, PEN_FW_RAW_TEST_CSV_FILE, csv_output_offset) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(RawData_PenRingY_Raw, ts->x_gang_num, ts->y_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	NVT_LOG("--\n");

	return 0;
}

static void nvt_enable_noise_collect(int32_t frame_num)
{
	uint8_t buf[8] = {0};

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);

	//---enable noise collect---
	buf[0] = EVENT_MAP_HOST_CMD;
	buf[1] = 0x47;
	buf[2] = 0xAA;
	buf[3] = frame_num;
	buf[4] = 0x00;
	CTP_SPI_WRITE(ts->client, buf, 5);
}

static int32_t nvt_read_fw_noise(int32_t *xdata)
{
	uint8_t x_num = 0;
	uint8_t y_num = 0;
#if !TOUCH_THP_SUPPORT
	uint32_t x = 0;
	uint32_t y = 0;
	int32_t iArrayIndex = 0;
#endif //TOUCH_THP_SUPPORT
	int32_t frame_num = 0;
#if NVT_SAVE_TEST_DATA_IN_FILE
	uint32_t rawdata_diff_min_offset = 0;
	uint32_t csv_pen_noise_offset = 0;
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */
#if TOUCH_KEY_NUM > 0
	int32_t k = 0;
#endif /* #if TOUCH_KEY_NUM > 0 */

	NVT_LOG("++\n");

	//---Enter Test Mode---
	if (nvt_clear_fw_status()) {
		return -EAGAIN;
	}

	frame_num = PS_Config_Diff_Test_Frame / 10;
	if (frame_num <= 0)
		frame_num = 1;
	printk("%s: frame_num=%d\n", __func__, frame_num);
	nvt_enable_noise_collect(frame_num);
	// need wait PS_Config_Diff_Test_Frame * 8.3ms
	msleep(frame_num * 83);

	if (nvt_polling_hand_shake_status()) {
		return -EAGAIN;
	}

#if TOUCH_THP_SUPPORT
	nvt_read_mdata(ts->mmap->DIFF_PIPE1_ADDR, ts->mmap->DIFF_BTN_PIPE1_ADDR);
	nvt_get_mdata(RawData_Diff_Max, &x_num, &y_num);
	nvt_read_mdata(ts->mmap->DIFF_PIPE0_ADDR, ts->mmap->DIFF_BTN_PIPE0_ADDR);
	nvt_get_mdata(RawData_Diff_Min, &x_num, &y_num);
#else
	if (nvt_get_fw_pipe() == 0)
		nvt_read_mdata(ts->mmap->DIFF_PIPE0_ADDR, ts->mmap->DIFF_BTN_PIPE0_ADDR);
	else
		nvt_read_mdata(ts->mmap->DIFF_PIPE1_ADDR, ts->mmap->DIFF_BTN_PIPE1_ADDR);

	nvt_get_mdata(xdata, &x_num, &y_num);

	for (y = 0; y < y_num; y++) {
		for (x = 0; x < x_num; x++) {
			iArrayIndex = y * x_num + x;
			RawData_Diff_Max[iArrayIndex] = (int8_t)((xdata[iArrayIndex] >> 8) & 0xFF);
			RawData_Diff_Min[iArrayIndex] = (int8_t)(xdata[iArrayIndex] & 0xFF);
		}
	}
#if TOUCH_KEY_NUM > 0
	for (k = 0; k < Key_Channel; k++) {
		iArrayIndex = Y_Channel * X_Channel + k;
		RawData_Diff_Max[iArrayIndex] = (int8_t)((xdata[iArrayIndex] >> 8) & 0xFF);
		RawData_Diff_Min[iArrayIndex] = (int8_t)(xdata[iArrayIndex] & 0xFF);
	}
#endif /* #if TOUCH_KEY_NUM > 0 */
#endif //TOUCH_THP_SUPPORT

	if (ts->pen_support) {
		// get pen noise data
		nvt_read_get_num_mdata(ts->mmap->PEN_2D_DIFF_TIP_X_ADDR, RawData_PenTipX_DiffMax, ts->x_num * ts->y_gang_num);
		nvt_read_get_num_mdata(ts->mmap->PEN_2D_RAW_TIP_X_ADDR, RawData_PenTipX_DiffMin, ts->x_num * ts->y_gang_num);
		nvt_read_get_num_mdata(ts->mmap->PEN_2D_DIFF_TIP_Y_ADDR, RawData_PenTipY_DiffMax, ts->x_gang_num * ts->y_num);
		nvt_read_get_num_mdata(ts->mmap->PEN_2D_RAW_TIP_Y_ADDR, RawData_PenTipY_DiffMin, ts->x_gang_num * ts->y_num);
		nvt_read_get_num_mdata(ts->mmap->PEN_2D_DIFF_RING_X_ADDR, RawData_PenRingX_DiffMax, ts->x_num * ts->y_gang_num);
		nvt_read_get_num_mdata(ts->mmap->PEN_2D_RAW_RING_X_ADDR, RawData_PenRingX_DiffMin, ts->x_num * ts->y_gang_num);
		nvt_read_get_num_mdata(ts->mmap->PEN_2D_DIFF_RING_Y_ADDR, RawData_PenRingY_DiffMax, ts->x_gang_num * ts->y_num);
		nvt_read_get_num_mdata(ts->mmap->PEN_2D_RAW_RING_Y_ADDR, RawData_PenRingY_DiffMin, ts->x_gang_num * ts->y_num);
	} /* if (ts->pen_support) */

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);

	printk("%s:RawData_Diff_Max:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	// Save Rawdata to CSV file
	if (nvt_save_rawdata_to_csv(RawData_Diff_Max, X_Channel, Y_Channel, NOISE_TEST_CSV_FILE, 0) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
#if TOUCH_KEY_NUM > 0
	rawdata_diff_min_offset = Y_Channel * X_Channel * 7 + Y_Channel * 2 + Key_Channel * 7 + 2;
#else
	rawdata_diff_min_offset = Y_Channel * X_Channel * 7 + Y_Channel * 2;
#endif /* #if TOUCH_KEY_NUM > 0 */
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(RawData_Diff_Max, X_Channel, Y_Channel);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	printk("%s:RawData_Diff_Min:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	// Save Rawdata to CSV file
	if (nvt_save_rawdata_to_csv(RawData_Diff_Min, X_Channel, Y_Channel, NOISE_TEST_CSV_FILE, rawdata_diff_min_offset) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(RawData_Diff_Min, X_Channel, Y_Channel);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	if (ts->pen_support) {
		printk("%s:RawData_PenTipX_DiffMax:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
		if (nvt_save_rawdata_to_csv(RawData_PenTipX_DiffMax, ts->x_num, ts->y_gang_num, PEN_NOISE_TEST_CSV_FILE, csv_pen_noise_offset) < 0) {
			NVT_ERR("save rawdata to CSV file failed\n");
			return -EAGAIN;
		}
		csv_pen_noise_offset += ts->y_gang_num * ts->x_num * 7 + ts->y_gang_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		nvt_print_data_array(RawData_PenTipX_DiffMax, ts->x_num, ts->y_gang_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

		printk("%s:RawData_PenTipX_DiffMin:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
		if (nvt_save_rawdata_to_csv(RawData_PenTipX_DiffMin, ts->x_num, ts->y_gang_num, PEN_NOISE_TEST_CSV_FILE, csv_pen_noise_offset) < 0) {
			NVT_ERR("save rawdata to CSV file failed\n");
			return -EAGAIN;
		}
		csv_pen_noise_offset += ts->y_gang_num * ts->x_num * 7 + ts->y_gang_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		nvt_print_data_array(RawData_PenTipX_DiffMin, ts->x_num, ts->y_gang_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

		printk("%s:RawData_PenTipY_DiffMax:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
		if (nvt_save_rawdata_to_csv(RawData_PenTipY_DiffMax, ts->x_gang_num, ts->y_num, PEN_NOISE_TEST_CSV_FILE, csv_pen_noise_offset) < 0) {
			NVT_ERR("save rawdata to CSV file failed\n");
			return -EAGAIN;
		}
		csv_pen_noise_offset += ts->y_num * ts->x_gang_num * 7 + ts->y_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		nvt_print_data_array(RawData_PenTipY_DiffMax, ts->x_gang_num, ts->y_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

		printk("%s:RawData_PenTipY_DiffMin:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
		if (nvt_save_rawdata_to_csv(RawData_PenTipY_DiffMin, ts->x_gang_num, ts->y_num, PEN_NOISE_TEST_CSV_FILE, csv_pen_noise_offset) < 0) {
			NVT_ERR("save rawdata to CSV file failed\n");
			return -EAGAIN;
		}
		csv_pen_noise_offset += ts->y_num * ts->x_gang_num * 7 + ts->y_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		nvt_print_data_array(RawData_PenTipY_DiffMin, ts->x_gang_num, ts->y_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

		printk("%s:RawData_PenRingX_DiffMax:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
		if (nvt_save_rawdata_to_csv(RawData_PenRingX_DiffMax, ts->x_num, ts->y_gang_num, PEN_NOISE_TEST_CSV_FILE, csv_pen_noise_offset) < 0) {
			NVT_ERR("save rawdata to CSV file failed\n");
			return -EAGAIN;
		}
		csv_pen_noise_offset += ts->y_gang_num * ts->x_num * 7 + ts->y_gang_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		nvt_print_data_array(RawData_PenRingX_DiffMax, ts->x_num, ts->y_gang_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

		printk("%s:RawData_PenRingX_DiffMin:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
		if (nvt_save_rawdata_to_csv(RawData_PenRingX_DiffMin, ts->x_num, ts->y_gang_num, PEN_NOISE_TEST_CSV_FILE, csv_pen_noise_offset) < 0) {
			NVT_ERR("save rawdata to CSV file failed\n");
			return -EAGAIN;
		}
		csv_pen_noise_offset += ts->y_gang_num * ts->x_num * 7 + ts->y_gang_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		nvt_print_data_array(RawData_PenRingX_DiffMin, ts->x_num, ts->y_gang_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

		printk("%s:RawData_PenRingY_DiffMax:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
		if (nvt_save_rawdata_to_csv(RawData_PenRingY_DiffMax, ts->x_gang_num, ts->y_num, PEN_NOISE_TEST_CSV_FILE, csv_pen_noise_offset) < 0) {
			NVT_ERR("save rawdata to CSV file failed\n");
			return -EAGAIN;
		}
		csv_pen_noise_offset += ts->y_num * ts->x_gang_num * 7 + ts->y_num * 2;
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		nvt_print_data_array(RawData_PenRingY_DiffMax, ts->x_gang_num, ts->y_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

		printk("%s:RawData_PenRingY_DiffMin:\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
		if (nvt_save_rawdata_to_csv(RawData_PenRingY_DiffMin, ts->x_gang_num, ts->y_num, PEN_NOISE_TEST_CSV_FILE, csv_pen_noise_offset) < 0) {
			NVT_ERR("save rawdata to CSV file failed\n");
			return -EAGAIN;
		}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		nvt_print_data_array(RawData_PenRingY_DiffMin, ts->x_gang_num, ts->y_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	} /* if (ts->pen_support) */

	NVT_LOG("--\n");

	return 0;
}

static void nvt_enable_open_test(void)
{
	uint8_t buf[8] = {0};

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);

	//---enable open test---
	buf[0] = EVENT_MAP_HOST_CMD;
	buf[1] = 0x45;
	buf[2] = 0xAA;
	buf[3] = 0x02;
	buf[4] = 0x00;
	CTP_SPI_WRITE(ts->client, buf, 5);
}

static void nvt_enable_short_test(void)
{
	uint8_t buf[8] = {0};

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);

	//---enable short test---
	buf[0] = EVENT_MAP_HOST_CMD;
	buf[1] = 0x43;
	buf[2] = 0xAA;
	buf[3] = 0x02;
	buf[4] = 0x00;
	CTP_SPI_WRITE(ts->client, buf, 5);
}

int32_t nvt_read_fw_open(int32_t *xdata)
{
	uint32_t raw_pipe_addr = 0;
	uint8_t *rawdata_buf = NULL;
	uint32_t x = 0;
	uint32_t y = 0;
	uint8_t buf[256] = {0};
#if TOUCH_KEY_NUM > 0
	uint32_t raw_btn_pipe_addr = 0;
	int32_t k = 0;
#endif /* #if TOUCH_KEY_NUM > 0 */

	NVT_LOG("++\n");

	//---Enter Test Mode---
	if (nvt_clear_fw_status()) {
		return -EAGAIN;
	}

	nvt_enable_open_test();

	if (nvt_polling_hand_shake_status()) {
		return -EAGAIN;
	}

#if TOUCH_KEY_NUM > 0
	rawdata_buf = (uint8_t *)kzalloc((IC_X_CFG_SIZE * IC_Y_CFG_SIZE + IC_KEY_CFG_SIZE) * 2, GFP_KERNEL);
#else
	rawdata_buf = (uint8_t *)kzalloc(IC_X_CFG_SIZE * IC_Y_CFG_SIZE * 2, GFP_KERNEL);
#endif /* #if TOUCH_KEY_NUM > 0 */
	if (!rawdata_buf) {
		NVT_ERR("kzalloc for rawdata_buf failed!\n");
		return -ENOMEM;
	}

	if (nvt_get_fw_pipe() == 0)
		raw_pipe_addr = ts->mmap->RAW_PIPE0_ADDR;
	else
		raw_pipe_addr = ts->mmap->RAW_PIPE1_ADDR;

	for (y = 0; y < IC_Y_CFG_SIZE; y++) {
		//---change xdata index---
		nvt_set_page(raw_pipe_addr + y * IC_X_CFG_SIZE * 2);
		buf[0] = (uint8_t)((raw_pipe_addr + y * IC_X_CFG_SIZE * 2) & 0xFF);
		CTP_SPI_READ(ts->client, buf, IC_X_CFG_SIZE * 2 + 1);
		memcpy(rawdata_buf + y * IC_X_CFG_SIZE * 2, buf + 1, IC_X_CFG_SIZE * 2);
	}
#if TOUCH_KEY_NUM > 0
	if (nvt_get_fw_pipe() == 0)
		raw_btn_pipe_addr = ts->mmap->RAW_BTN_PIPE0_ADDR;
	else
		raw_btn_pipe_addr = ts->mmap->RAW_BTN_PIPE1_ADDR;

	//---change xdata index---
	nvt_set_page(raw_btn_pipe_addr);
	buf[0] = (uint8_t)(raw_btn_pipe_addr & 0xFF);
	CTP_SPI_READ(ts->client, buf, IC_KEY_CFG_SIZE * 2 + 1);
	memcpy(rawdata_buf + IC_Y_CFG_SIZE * IC_X_CFG_SIZE * 2, buf + 1, IC_KEY_CFG_SIZE * 2);
#endif /* #if TOUCH_KEY_NUM > 0 */

	for (y = 0; y < IC_Y_CFG_SIZE; y++) {
		for (x = 0; x < IC_X_CFG_SIZE; x++) {
			if ((AIN_Y[y] != 0xFF) && (AIN_X[x] != 0xFF)) {
				xdata[AIN_Y[y] * X_Channel + AIN_X[x]] = (int16_t)((rawdata_buf[(y * IC_X_CFG_SIZE + x) * 2] + 256 * rawdata_buf[(y * IC_X_CFG_SIZE + x) * 2 + 1]));
			}
		}
	}
#if TOUCH_KEY_NUM > 0
	for (k = 0; k < IC_KEY_CFG_SIZE; k++) {
		if (AIN_KEY[k] != 0xFF)
			xdata[Y_Channel * X_Channel + AIN_KEY[k]] = (int16_t)(rawdata_buf[(IC_Y_CFG_SIZE * IC_X_CFG_SIZE + k) * 2] + 256 * rawdata_buf[(IC_Y_CFG_SIZE * IC_X_CFG_SIZE + k) * 2 + 1]);
	}
#endif /* #if TOUCH_KEY_NUM > 0 */

	if (rawdata_buf) {
		kfree(rawdata_buf);
		rawdata_buf = NULL;
	}

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);


	printk("%s:RawData_Open\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	// Save RawData to CSV file
	if (nvt_save_rawdata_to_csv(xdata, X_Channel, Y_Channel, OPEN_TEST_CSV_FILE, 0) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(xdata, X_Channel, Y_Channel);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	NVT_LOG("--\n");

	return 0;
}

int32_t nvt_read_fw_short(int32_t *xdata)
{
	uint32_t raw_pipe_addr = 0;
	uint8_t *rawdata_buf = NULL;
	uint32_t x = 0;
	uint32_t y = 0;
	uint8_t buf[256] = {0};
	int32_t iArrayIndex = 0;
#if TOUCH_KEY_NUM > 0
	uint32_t raw_btn_pipe_addr = 0;
	int32_t k = 0;
#endif /* #if TOUCH_KEY_NUM > 0 */

	NVT_LOG("++\n");

	//---Enter Test Mode---
	if (nvt_clear_fw_status()) {
		return -EAGAIN;
	}

	nvt_enable_short_test();

	if (nvt_polling_hand_shake_status()) {
		return -EAGAIN;
	}

#if TOUCH_KEY_NUM > 0
    rawdata_buf = (uint8_t *)kzalloc((X_Channel * Y_Channel + Key_Channel) * 2, GFP_KERNEL);
#else
    rawdata_buf = (uint8_t *)kzalloc(X_Channel * Y_Channel * 2, GFP_KERNEL);
#endif /* #if TOUCH_KEY_NUM > 0 */
	if (!rawdata_buf) {
		NVT_ERR("kzalloc for rawdata_buf failed!\n");
		return -ENOMEM;
	}

	if (nvt_get_fw_pipe() == 0)
		raw_pipe_addr = ts->mmap->RAW_PIPE0_ADDR;
	else
		raw_pipe_addr = ts->mmap->RAW_PIPE1_ADDR;

	for (y = 0; y < Y_Channel; y++) {
		//---change xdata index---
		nvt_set_page(raw_pipe_addr + y * X_Channel * 2);
		buf[0] = (uint8_t)((raw_pipe_addr + y * X_Channel * 2) & 0xFF);
		CTP_SPI_READ(ts->client, buf, X_Channel * 2 + 1);
		memcpy(rawdata_buf + y * X_Channel * 2, buf + 1, X_Channel * 2);
	}
#if TOUCH_KEY_NUM > 0
	if (nvt_get_fw_pipe() == 0)
		raw_btn_pipe_addr = ts->mmap->RAW_BTN_PIPE0_ADDR;
	else
		raw_btn_pipe_addr = ts->mmap->RAW_BTN_PIPE1_ADDR;

    //---change xdata index---
	nvt_set_page(raw_btn_pipe_addr);
	buf[0] = (uint8_t)(raw_btn_pipe_addr & 0xFF);
	CTP_SPI_READ(ts->client, buf, Key_Channel * 2 + 1);
	memcpy(rawdata_buf + Y_Channel * X_Channel * 2, buf + 1, Key_Channel * 2);
#endif /* #if TOUCH_KEY_NUM > 0 */

	for (y = 0; y < Y_Channel; y++) {
		for (x = 0; x < X_Channel; x++) {
			iArrayIndex = y * X_Channel + x;
			xdata[iArrayIndex] = (int16_t)(rawdata_buf[iArrayIndex * 2] + 256 * rawdata_buf[iArrayIndex * 2 + 1]);
		}
	}
#if TOUCH_KEY_NUM > 0
	for (k = 0; k < Key_Channel; k++) {
		iArrayIndex = Y_Channel * X_Channel + k;
		xdata[iArrayIndex] = (int16_t)(rawdata_buf[iArrayIndex * 2] + 256 * rawdata_buf[iArrayIndex * 2 + 1]);
	}
#endif /* #if TOUCH_KEY_NUM > 0 */

	if (rawdata_buf) {
		kfree(rawdata_buf);
		rawdata_buf = NULL;
	}

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);

	printk("%s:RawData_Short\n", __func__);
#if NVT_SAVE_TEST_DATA_IN_FILE
	// Save Rawdata to CSV file
	if (nvt_save_rawdata_to_csv(xdata, X_Channel, Y_Channel, SHORT_TEST_CSV_FILE, 0) < 0) {
		NVT_ERR("save rawdata to CSV file failed\n");
		return -EAGAIN;
	}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	nvt_print_data_array(xdata, X_Channel, Y_Channel);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	NVT_LOG("--\n");

	return 0;
}

/*******************************************************
Description:
	Novatek touchscreen raw data test for each single point function.

return:
	Executive outcomes. 0---passed. negative---failed.
*******************************************************/
int32_t RawDataTest_SinglePoint_Sub(int32_t rawdata[], uint8_t RecordResult[], uint8_t x_ch, uint8_t y_ch, int32_t Rawdata_Limit_Postive[], int32_t Rawdata_Limit_Negative[])
{
	int32_t i = 0;
	int32_t j = 0;
#if TOUCH_KEY_NUM > 0
    int32_t k = 0;
#endif /* #if TOUCH_KEY_NUM > 0 */
	int32_t iArrayIndex = 0;
	bool isPass = true;

	for (j = 0; j < y_ch; j++) {
		for (i = 0; i < x_ch; i++) {
			iArrayIndex = j * x_ch + i;

			RecordResult[iArrayIndex] = 0x00; // default value for PASS

			if(rawdata[iArrayIndex] > Rawdata_Limit_Postive[iArrayIndex])
				RecordResult[iArrayIndex] |= 0x01;

			if(rawdata[iArrayIndex] < Rawdata_Limit_Negative[iArrayIndex])
				RecordResult[iArrayIndex] |= 0x02;
		}
	}
#if TOUCH_KEY_NUM > 0
	for (k = 0; k < Key_Channel; k++) {
		iArrayIndex = y_ch * x_ch + k;

		RecordResult[iArrayIndex] = 0x00; // default value for PASS

		if(rawdata[iArrayIndex] > Rawdata_Limit_Postive[iArrayIndex])
			RecordResult[iArrayIndex] |= 0x01;

		if(rawdata[iArrayIndex] < Rawdata_Limit_Negative[iArrayIndex])
			RecordResult[iArrayIndex] |= 0x02;
	}
#endif /* #if TOUCH_KEY_NUM > 0 */

	//---Check RecordResult---
	for (j = 0; j < y_ch; j++) {
		for (i = 0; i < x_ch; i++) {
			if (RecordResult[j * x_ch + i] != 0) {
				isPass = false;
				break;
			}
		}
	}
#if TOUCH_KEY_NUM > 0
	for (k = 0; k < Key_Channel; k++) {
		iArrayIndex = y_ch * x_ch + k;
		if (RecordResult[iArrayIndex] != 0) {
			isPass = false;
			break;
		}
	}
#endif /* #if TOUCH_KEY_NUM > 0 */

	if (isPass == false) {
		return -1; // FAIL
	} else {
		return 0; // PASS
	}
}

/*******************************************************
Description:
	Novatek touchscreen print self-test result function.

return:
	n.a.
*******************************************************/
void print_selftest_result(struct seq_file *m, int32_t TestResult, uint8_t RecordResult[], int32_t rawdata[], uint8_t x_len, uint8_t y_len)
{
	int32_t i = 0;
	int32_t j = 0;
	int32_t iArrayIndex = 0;
#if TOUCH_KEY_NUM > 0
	int32_t k = 0;
#endif /* #if TOUCH_KEY_NUM > 0 */

	switch (TestResult) {
		case 0:
			nvt_mp_seq_printf(m, " PASS.\n");
#if !NVT_SAVE_TEST_DATA_IN_FILE
			goto print_test_data;
#endif /* #if !NVT_SAVE_TEST_DATA_IN_FILE */
			break;

		case 1:
			nvt_mp_seq_printf(m, " ERROR! Read Data FAIL!\n");
			break;

		case -1:
			nvt_mp_seq_printf(m, " FAIL!\n");
			nvt_mp_seq_printf(m, "RecordResult:\n");
			for (i = 0; i < y_len; i++) {
				for (j = 0; j < x_len; j++) {
					iArrayIndex = i * x_len + j;
					seq_printf(m, "0x%02X, ", RecordResult[iArrayIndex]);
				}
				if (!nvt_mp_test_result_printed)
					nvt_print_result_log_in_one_line(RecordResult + i * x_len, x_len);
				nvt_mp_seq_printf(m, "\n");
			}
#if TOUCH_KEY_NUM > 0
			for (k = 0; k < Key_Channel; k++) {
				iArrayIndex = y_len * x_len + k;
				seq_printf(m, "0x%02X, ", RecordResult[iArrayIndex]);
			}
			if (!nvt_mp_test_result_printed)
				nvt_print_result_log_in_one_line(RecordResult + y_len * x_len, Key_Channel);
			nvt_mp_seq_printf(m, "\n");
#endif /* #if TOUCH_KEY_NUM > 0 */
#if !NVT_SAVE_TEST_DATA_IN_FILE
print_test_data:
#endif /* #if !NVT_SAVE_TEST_DATA_IN_FILE */
			nvt_mp_seq_printf(m, "ReadData:\n");
			for (i = 0; i < y_len; i++) {
				for (j = 0; j < x_len; j++) {
					iArrayIndex = i * x_len + j;
					seq_printf(m, "%6d,", rawdata[iArrayIndex]);
				}
				// if (!nvt_mp_test_result_printed)
				// 	nvt_print_data_log_in_one_line(rawdata + i * x_len, x_len);
				nvt_mp_seq_printf(m, "\n");
			}
#if TOUCH_KEY_NUM > 0
			for (k = 0; k < Key_Channel; k++) {
				iArrayIndex = y_len * x_len + k;
				seq_printf(m, "%6d,", rawdata[iArrayIndex]);
			}
			if (!nvt_mp_test_result_printed)
				nvt_print_data_log_in_one_line(rawdata + y_len * x_len, Key_Channel);
			nvt_mp_seq_printf(m, "\n");
#endif /* #if TOUCH_KEY_NUM > 0 */
			break;
	}
	nvt_mp_seq_printf(m, "\n");
}

void nvt_print_selftest_result(int32_t TestResult, uint8_t RecordResult[], int32_t rawdata[], uint8_t x_len, uint8_t y_len)
{
	int32_t i = 0;

	switch (TestResult) {
		case 0:
			printk(" PASS.\n");
			break;

		case 1:
			printk(" ERROR! Read Data FAIL!\n");
			break;

		case -1:
			printk(" FAIL!\n");
			printk("RecordResult:\n");
			for (i = 0; i < y_len; i++) {
				nvt_print_result_log_in_one_line(RecordResult + i * x_len, x_len);
				printk("\n");
			}
			printk("ReadData:\n");
			for (i = 0; i < y_len; i++) {
				nvt_print_data_log_in_one_line(rawdata + i * x_len, x_len);
				printk("\n");
			}
			break;
	}
	printk("\n");
}

/*******************************************************
Description:
	Novatek touchscreen self-test sequence print show
	function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
static int32_t c_show_selftest(struct seq_file *m, void *v)
{
	NVT_LOG("++\n");

	if (ts->pen_support) {
		if ((TestResult_Short == 0) && (TestResult_Open == 0) &&
			(TestResult_FW_Rawdata == 0) && (TestResult_FW_CC == 0) &&
			(TestResult_Noise == 0) &&
			(TestResult_Pen_FW_Raw == 0) && (TestResult_Pen_Noise == 0)) {
			nvt_mp_seq_printf(m, "Selftest PASS.\n");
		} else {
			nvt_mp_seq_printf(m, "Selftest FAIL!\n");
		}
	} else {
		if ((TestResult_Short == 0) && (TestResult_Open == 0) &&
			(TestResult_FW_Rawdata == 0) && (TestResult_FW_CC == 0) &&
			(TestResult_Noise == 0)) {
			nvt_mp_seq_printf(m, "Selftest PASS.\n");
		} else {
			nvt_mp_seq_printf(m, "Selftest FAIL!\n");
		}
	}

	nvt_mp_seq_printf(m, "FW Version: %d, NVT PID: 0x%04X, Limit Version: %s\n", fw_ver, nvt_pid, ts->limit_version);

	nvt_mp_seq_printf(m, "Short Test");
	print_selftest_result(m, TestResult_Short, RecordResult_Short, RawData_Short, X_Channel, Y_Channel);

	nvt_mp_seq_printf(m, "Open Test");
	print_selftest_result(m, TestResult_Open, RecordResult_Open, RawData_Open, X_Channel, Y_Channel);

	nvt_mp_seq_printf(m, "FW Rawdata Test");
	print_selftest_result(m, TestResult_FW_Rawdata, RecordResult_FW_Rawdata, RawData_FW_Rawdata, X_Channel, Y_Channel);

	nvt_mp_seq_printf(m, "FW CC Test");
	print_selftest_result(m, TestResult_FW_CC, RecordResult_FW_CC, RawData_FW_CC, X_Channel, Y_Channel);

	nvt_mp_seq_printf(m, "Noise Test");
#if NVT_SAVE_TEST_DATA_IN_FILE
	if ((TestResult_Noise == 0) || (TestResult_Noise == 1)) {
		print_selftest_result(m, TestResult_FW_DiffMax, RecordResult_FW_DiffMax, RawData_Diff_Max, X_Channel, Y_Channel);
	} else { // TestResult_Noise is -1
		nvt_mp_seq_printf(m, " FAIL!\n");
		if (TestResult_FW_DiffMax == -1) {
			nvt_mp_seq_printf(m, "FW Diff Max");
			print_selftest_result(m, TestResult_FW_DiffMax, RecordResult_FW_DiffMax, RawData_Diff_Max, X_Channel, Y_Channel);
		}
		if (TestResult_FW_DiffMin == -1) {
			nvt_mp_seq_printf(m, "FW Diff Min");
			print_selftest_result(m, TestResult_FW_DiffMin, RecordResult_FW_DiffMin, RawData_Diff_Min, X_Channel, Y_Channel);
		}
	}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	if (TestResult_Noise == 0)
		nvt_mp_seq_printf(m, " PASS.\n");
	else if (TestResult_Noise == 1)
		nvt_mp_seq_printf(m, " ERROR! Read Data FAIL!\n");
	else
		nvt_mp_seq_printf(m, " FAIL!\n");
	nvt_mp_seq_printf(m, "FW Diff Max");
	print_selftest_result(m, TestResult_FW_DiffMax, RecordResult_FW_DiffMax, RawData_Diff_Max, X_Channel, Y_Channel);
	nvt_mp_seq_printf(m, "FW Diff Min");
	print_selftest_result(m, TestResult_FW_DiffMin, RecordResult_FW_DiffMin, RawData_Diff_Min, X_Channel, Y_Channel);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

	if (ts->pen_support) {
		nvt_mp_seq_printf(m, "Pen FW Rawdata Test");
#if NVT_SAVE_TEST_DATA_IN_FILE
		if ((TestResult_Pen_FW_Raw == 0) || (TestResult_Pen_FW_Raw == 1)) {
			print_selftest_result(m, TestResult_Pen_FW_Raw, RecordResult_PenTipX_Raw, RawData_PenTipX_Raw, ts->x_num, ts->y_gang_num);
		} else { // TestResult_Pen_FW_Raw is -1
			nvt_mp_seq_printf(m, " FAIL!\n");
			if (TestResult_PenTipX_Raw == -1) {
				nvt_mp_seq_printf(m, "Pen Tip X Raw");
				print_selftest_result(m, TestResult_PenTipX_Raw, RecordResult_PenTipX_Raw, RawData_PenTipX_Raw, ts->x_num, ts->y_gang_num);
			}
			if (TestResult_PenTipY_Raw == -1) {
				nvt_mp_seq_printf(m, "Pen Tip Y Raw");
				print_selftest_result(m, TestResult_PenTipY_Raw, RecordResult_PenTipY_Raw, RawData_PenTipY_Raw, ts->x_gang_num, ts->y_num);
			}
			if (TestResult_PenRingX_Raw == -1) {
				nvt_mp_seq_printf(m, "Pen Ring X Raw");
				print_selftest_result(m, TestResult_PenRingX_Raw, RecordResult_PenRingX_Raw, RawData_PenRingX_Raw, ts->x_num, ts->y_gang_num);
			}
			if (TestResult_PenRingY_Raw == -1) {
				nvt_mp_seq_printf(m, "Pen Ring Y Raw");
				print_selftest_result(m, TestResult_PenRingY_Raw, RecordResult_PenRingY_Raw, RawData_PenRingY_Raw, ts->x_gang_num, ts->y_num);
			}
		}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		if (TestResult_Pen_FW_Raw == 0)
			nvt_mp_seq_printf(m, " PASS.\n");
		else if (TestResult_Pen_FW_Raw == 1)
			nvt_mp_seq_printf(m, " ERROR! Read Data FAIL!\n");
		else
			nvt_mp_seq_printf(m, " FAIL!\n");
		nvt_mp_seq_printf(m, "Pen Tip X Raw");
		print_selftest_result(m, TestResult_PenTipX_Raw, RecordResult_PenTipX_Raw, RawData_PenTipX_Raw, ts->x_num, ts->y_gang_num);
		nvt_mp_seq_printf(m, "Pen Tip Y Raw");
		print_selftest_result(m, TestResult_PenTipY_Raw, RecordResult_PenTipY_Raw, RawData_PenTipY_Raw, ts->x_gang_num, ts->y_num);
		nvt_mp_seq_printf(m, "Pen Ring X Raw");
		print_selftest_result(m, TestResult_PenRingX_Raw, RecordResult_PenRingX_Raw, RawData_PenRingX_Raw, ts->x_num, ts->y_gang_num);
		nvt_mp_seq_printf(m, "Pen Ring Y Raw");
		print_selftest_result(m, TestResult_PenRingY_Raw, RecordResult_PenRingY_Raw, RawData_PenRingY_Raw, ts->x_gang_num, ts->y_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */

		nvt_mp_seq_printf(m, "Pen Noise Test");
#if NVT_SAVE_TEST_DATA_IN_FILE
		if ((TestResult_Pen_Noise == 0) || (TestResult_Pen_Noise == 1)) {
			print_selftest_result(m, TestResult_Pen_Noise, RecordResult_PenTipX_DiffMax, RawData_PenTipX_DiffMax, ts->x_num, ts->y_gang_num);
		} else { // TestResult_Pen_Noise is -1
			nvt_mp_seq_printf(m, " FAIL!\n");
			if (TestResult_PenTipX_DiffMax == -1) {
				nvt_mp_seq_printf(m, "Pen Tip X Diff Max");
				print_selftest_result(m, TestResult_PenTipX_DiffMax, RecordResult_PenTipX_DiffMax, RawData_PenTipX_DiffMax, ts->x_num, ts->y_gang_num);
			}
			if (TestResult_PenTipX_DiffMin == -1) {
				nvt_mp_seq_printf(m, "Pen Tip X Diff Min");
				print_selftest_result(m, TestResult_PenTipX_DiffMin, RecordResult_PenTipX_DiffMin, RawData_PenTipX_DiffMin, ts->x_num, ts->y_gang_num);
			}
			if (TestResult_PenTipY_DiffMax == -1) {
				nvt_mp_seq_printf(m, "Pen Tip Y Diff Max");
				print_selftest_result(m, TestResult_PenTipY_DiffMax, RecordResult_PenTipY_DiffMax, RawData_PenTipY_DiffMax, ts->x_gang_num, ts->y_num);
			}
			if (TestResult_PenTipY_DiffMin == -1) {
				nvt_mp_seq_printf(m, "Pen Tip Y Diff Min");
				print_selftest_result(m, TestResult_PenTipY_DiffMin, RecordResult_PenTipY_DiffMin, RawData_PenTipY_DiffMin, ts->x_gang_num, ts->y_num);
			}
			if (TestResult_PenRingX_DiffMax == -1) {
				nvt_mp_seq_printf(m, "Pen Ring X Diff Max");
				print_selftest_result(m, TestResult_PenRingX_DiffMax, RecordResult_PenRingX_DiffMax, RawData_PenRingX_DiffMax, ts->x_num, ts->y_gang_num);
			}
			if (TestResult_PenRingX_DiffMin == -1) {
				nvt_mp_seq_printf(m, "Pen Ring X Diff Min");
				print_selftest_result(m, TestResult_PenRingX_DiffMin, RecordResult_PenRingX_DiffMin, RawData_PenRingX_DiffMin, ts->x_num, ts->y_gang_num);
			}
			if (TestResult_PenRingY_DiffMax == -1) {
				nvt_mp_seq_printf(m, "Pen Ring Y Diff Max");
				print_selftest_result(m, TestResult_PenRingY_DiffMax, RecordResult_PenRingY_DiffMax, RawData_PenRingY_DiffMax, ts->x_gang_num, ts->y_num);
			}
			if (TestResult_PenRingY_DiffMin == -1) {
				nvt_mp_seq_printf(m, "Pen Ring Y Diff Min");
				print_selftest_result(m, TestResult_PenRingY_DiffMin, RecordResult_PenRingY_DiffMin, RawData_PenRingY_DiffMin, ts->x_gang_num, ts->y_num);
			}
		}
#else /* #if NVT_SAVE_TEST_DATA_IN_FILE */
		if (TestResult_Pen_Noise == 0)
			nvt_mp_seq_printf(m, " PASS.\n");
		else if (TestResult_Pen_Noise == 1)
			nvt_mp_seq_printf(m, " ERROR! Read Data FAIL!\n");
		else
			nvt_mp_seq_printf(m, " FAIL!\n");
		nvt_mp_seq_printf(m, "Pen Tip X Diff Max");
		print_selftest_result(m, TestResult_PenTipX_DiffMax, RecordResult_PenTipX_DiffMax, RawData_PenTipX_DiffMax, ts->x_num, ts->y_gang_num);
		nvt_mp_seq_printf(m, "Pen Tip X Diff Min");
		print_selftest_result(m, TestResult_PenTipX_DiffMin, RecordResult_PenTipX_DiffMin, RawData_PenTipX_DiffMin, ts->x_num, ts->y_gang_num);
		nvt_mp_seq_printf(m, "Pen Tip Y Diff Max");
		print_selftest_result(m, TestResult_PenTipY_DiffMax, RecordResult_PenTipY_DiffMax, RawData_PenTipY_DiffMax, ts->x_gang_num, ts->y_num);
		nvt_mp_seq_printf(m, "Pen Tip Y Diff Min");
		print_selftest_result(m, TestResult_PenTipY_DiffMin, RecordResult_PenTipY_DiffMin, RawData_PenTipY_DiffMin, ts->x_gang_num, ts->y_num);
		nvt_mp_seq_printf(m, "Pen Ring X Diff Max");
		print_selftest_result(m, TestResult_PenRingX_DiffMax, RecordResult_PenRingX_DiffMax, RawData_PenRingX_DiffMax, ts->x_num, ts->y_gang_num);
		nvt_mp_seq_printf(m, "Pen Ring X Diff Min");
		print_selftest_result(m, TestResult_PenRingX_DiffMin, RecordResult_PenRingX_DiffMin, RawData_PenRingX_DiffMin, ts->x_num, ts->y_gang_num);
		nvt_mp_seq_printf(m, "Pen Ring Y Diff Max");
		print_selftest_result(m, TestResult_PenRingY_DiffMax, RecordResult_PenRingY_DiffMax, RawData_PenRingY_DiffMax, ts->x_gang_num, ts->y_num);
		nvt_mp_seq_printf(m, "Pen Ring Y Diff Min");
		print_selftest_result(m, TestResult_PenRingY_DiffMin, RecordResult_PenRingY_DiffMin, RawData_PenRingY_DiffMin, ts->x_gang_num, ts->y_num);
#endif /* #if NVT_SAVE_TEST_DATA_IN_FILE */
	} /* if (ts->pen_support) */

	nvt_mp_test_result_printed = 1;

	NVT_LOG("--\n");

    return 0;
}

/*******************************************************
Description:
	Novatek touchscreen self-test sequence print start
	function.

return:
	Executive outcomes. 1---call next function.
	NULL---not call next function and sequence loop
	stop.
*******************************************************/
static void *c_start(struct seq_file *m, loff_t *pos)
{
	return *pos < 1 ? (void *)1 : NULL;
}

/*******************************************************
Description:
	Novatek touchscreen self-test sequence print next
	function.

return:
	Executive outcomes. NULL---no next and call sequence
	stop function.
*******************************************************/
static void *c_next(struct seq_file *m, void *v, loff_t *pos)
{
	++*pos;
	return NULL;
}

/*******************************************************
Description:
	Novatek touchscreen self-test sequence print stop
	function.

return:
	n.a.
*******************************************************/
static void c_stop(struct seq_file *m, void *v)
{
	return;
}

const struct seq_operations nvt_selftest_seq_ops = {
	.start  = c_start,
	.next   = c_next,
	.stop   = c_stop,
	.show   = c_show_selftest
};

static int32_t c_show_selftest_fail(struct seq_file *m, void *v)
{
	NVT_LOG("++\n");

	nvt_mp_seq_printf(m, "Selftest FAIL!\n");
	nvt_mp_seq_printf(m, "FW Version: %d, NVT PID: 0x%04X, Limit Version: %s\n", fw_ver, nvt_pid, ts->limit_version);
	nvt_mp_test_result_printed = 1;

	NVT_LOG("--\n");
	return 0;
}

const struct seq_operations nvt_selftest_fail_seq_ops = {
	.start  = c_start,
	.next   = c_next,
	.stop   = c_stop,
	.show   = c_show_selftest_fail
};

/*******************************************************
Description:
	Novatek touchscreen /proc/nvt_selftest open function.

return:
	Executive outcomes. 0---succeed. negative---failed.
*******************************************************/
static int32_t nvt_selftest_open(struct inode *inode, struct file *file)
{
	TestResult_Short = 0;
	TestResult_Open = 0;
	TestResult_FW_Rawdata = 0;
	TestResult_FW_CC = 0;
	TestResult_Noise = 0;
	TestResult_FW_DiffMax = 0;
	TestResult_FW_DiffMin = 0;
	if (ts->pen_support) {
		TestResult_Pen_FW_Raw = 0;
		TestResult_PenTipX_Raw = 0;
		TestResult_PenTipY_Raw = 0;
		TestResult_PenRingX_Raw = 0;
		TestResult_PenRingY_Raw = 0;
		TestResult_Pen_Noise = 0;
		TestResult_PenTipX_DiffMax = 0;
		TestResult_PenTipX_DiffMin = 0;
		TestResult_PenTipY_DiffMax = 0;
		TestResult_PenTipY_DiffMin = 0;
		TestResult_PenRingX_DiffMax = 0;
		TestResult_PenRingX_DiffMin = 0;
		TestResult_PenRingY_DiffMax = 0;
		TestResult_PenRingY_DiffMin = 0;
	} /* if (ts->pen_support) */

	NVT_LOG("++\n");

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

	ts->ts_selftest_process = true;
#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	//---Download MP FW---
	if (nvt_update_firmware(MP_UPDATE_FIRMWARE_NAME) < 0) {
		NVT_ERR("update mp firmware failed!\n");
		goto failed_out;
	}

	if (nvt_get_fw_info()) {
		NVT_ERR("get fw info failed!\n");
		goto failed_out;
	}

	fw_ver = ts->fw_ver;
	nvt_pid = ts->nvt_pid;

	/* Parsing criteria from csv file */
	if (nvt_load_mp_setting_criteria_from_csv() < 0) {
		NVT_LOG("Fail load criteria from csv file, use default setting\n");
		//---Print Test Criteria---
		nvt_print_criteria();
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto failed_out;
	}

	if (nvt_switch_FreqHopEnDis(FREQ_HOP_DISABLE)) {
		NVT_ERR("switch frequency hopping disable failed!\n");
		goto failed_out;
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto failed_out;
	}

	msleep(100);

	//---Enter Test Mode---
	if (nvt_clear_fw_status()) {
		NVT_ERR("clear fw status failed!\n");
		goto failed_out;
	}

	nvt_change_mode(MP_MODE_CC);

	if (nvt_check_fw_status()) {
		NVT_ERR("check fw status failed!\n");
		goto failed_out;
	}

	//---FW Rawdata Test---
	if (nvt_read_baseline(RawData_FW_Rawdata) != 0) {
		TestResult_FW_Rawdata = 1;
		goto failed_out;
	} else {
		TestResult_FW_Rawdata = RawDataTest_SinglePoint_Sub(RawData_FW_Rawdata, RecordResult_FW_Rawdata, X_Channel, Y_Channel,
												PS_Config_Lmt_FW_Rawdata_P, PS_Config_Lmt_FW_Rawdata_N);
	}

	if (nvt_read_CC(RawData_FW_CC) != 0) {
		TestResult_FW_CC = 1;
		goto failed_out;
	} else {
		TestResult_FW_CC = RawDataTest_SinglePoint_Sub(RawData_FW_CC, RecordResult_FW_CC, X_Channel, Y_Channel,
											PS_Config_Lmt_FW_CC_P, PS_Config_Lmt_FW_CC_N);
	}

	if (ts->pen_support) {
		//---Pen FW Rawdata Test---
		#if TOUCH_THP_SUPPORT
		if (nvt_read_pen_raw() != 0) {
		#else
		if (nvt_read_pen_baseline() != 0) {
		#endif //TOUCH_THP_SUPPORT
			TestResult_Pen_FW_Raw = 1;
			goto failed_out;
		} else {
			TestResult_PenTipX_Raw = RawDataTest_SinglePoint_Sub(RawData_PenTipX_Raw, RecordResult_PenTipX_Raw, ts->x_num, ts->y_gang_num,
											PS_Config_Lmt_PenTipX_FW_Raw_P, PS_Config_Lmt_PenTipX_FW_Raw_N);
			TestResult_PenTipY_Raw = RawDataTest_SinglePoint_Sub(RawData_PenTipY_Raw, RecordResult_PenTipY_Raw, ts->x_gang_num, ts->y_num,
											PS_Config_Lmt_PenTipY_FW_Raw_P, PS_Config_Lmt_PenTipY_FW_Raw_N);
			TestResult_PenRingX_Raw = RawDataTest_SinglePoint_Sub(RawData_PenRingX_Raw, RecordResult_PenRingX_Raw, ts->x_num, ts->y_gang_num,
											PS_Config_Lmt_PenRingX_FW_Raw_P, PS_Config_Lmt_PenRingX_FW_Raw_N);
			TestResult_PenRingY_Raw = RawDataTest_SinglePoint_Sub(RawData_PenRingY_Raw, RecordResult_PenRingY_Raw, ts->x_gang_num, ts->y_num,
											PS_Config_Lmt_PenRingY_FW_Raw_P, PS_Config_Lmt_PenRingY_FW_Raw_N);

			if ((TestResult_PenTipX_Raw == -1) || (TestResult_PenTipY_Raw == -1) || (TestResult_PenRingX_Raw == -1) || (TestResult_PenRingY_Raw == -1))
				TestResult_Pen_FW_Raw = -1;
			else
				TestResult_Pen_FW_Raw = 0;
		}
	} /* if (ts->pen_support) */

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);

	//---Noise Test---
	if (nvt_read_fw_noise(RawData_Diff) != 0) {
		TestResult_Noise = 1;	// 1: ERROR
		TestResult_FW_DiffMax = 1;
		TestResult_FW_DiffMin = 1;
		if (ts->pen_support) {
			TestResult_Pen_Noise = 1;
			TestResult_PenTipX_DiffMax = 1;
			TestResult_PenTipX_DiffMin = 1;
			TestResult_PenTipY_DiffMax = 1;
			TestResult_PenTipY_DiffMin = 1;
			TestResult_PenRingX_DiffMax = 1;
			TestResult_PenRingX_DiffMin = 1;
			TestResult_PenRingY_DiffMax = 1;
			TestResult_PenRingY_DiffMin = 1;
		} /* if (ts->pen_support) */
		goto failed_out;
	} else {
		TestResult_FW_DiffMax = RawDataTest_SinglePoint_Sub(RawData_Diff_Max, RecordResult_FW_DiffMax, X_Channel, Y_Channel,
											PS_Config_Lmt_FW_Diff_P, PS_Config_Lmt_FW_Diff_N);

		TestResult_FW_DiffMin = RawDataTest_SinglePoint_Sub(RawData_Diff_Min, RecordResult_FW_DiffMin, X_Channel, Y_Channel,
											PS_Config_Lmt_FW_Diff_P, PS_Config_Lmt_FW_Diff_N);

		if ((TestResult_FW_DiffMax == -1) || (TestResult_FW_DiffMin == -1))
			TestResult_Noise = -1;
		else
			TestResult_Noise = 0;

		if (ts->pen_support) {
			TestResult_PenTipX_DiffMax = RawDataTest_SinglePoint_Sub(RawData_PenTipX_DiffMax, RecordResult_PenTipX_DiffMax, ts->x_num, ts->y_gang_num,
											PS_Config_Lmt_PenTipX_FW_Diff_P, PS_Config_Lmt_PenTipX_FW_Diff_N);

			TestResult_PenTipX_DiffMin = RawDataTest_SinglePoint_Sub(RawData_PenTipX_DiffMin, RecordResult_PenTipX_DiffMin, ts->x_num, ts->y_gang_num,
											PS_Config_Lmt_PenTipX_FW_Diff_P, PS_Config_Lmt_PenTipX_FW_Diff_N);

			TestResult_PenTipY_DiffMax = RawDataTest_SinglePoint_Sub(RawData_PenTipY_DiffMax, RecordResult_PenTipY_DiffMax, ts->x_gang_num, ts->y_num,
											PS_Config_Lmt_PenTipY_FW_Diff_P, PS_Config_Lmt_PenTipY_FW_Diff_N);

			TestResult_PenTipY_DiffMin = RawDataTest_SinglePoint_Sub(RawData_PenTipY_DiffMin, RecordResult_PenTipY_DiffMin, ts->x_gang_num, ts->y_num,
											PS_Config_Lmt_PenTipY_FW_Diff_P, PS_Config_Lmt_PenTipY_FW_Diff_N);

			TestResult_PenRingX_DiffMax = RawDataTest_SinglePoint_Sub(RawData_PenRingX_DiffMax, RecordResult_PenRingX_DiffMax, ts->x_num, ts->y_gang_num,
											PS_Config_Lmt_PenRingX_FW_Diff_P, PS_Config_Lmt_PenRingX_FW_Diff_N);

			TestResult_PenRingX_DiffMin = RawDataTest_SinglePoint_Sub(RawData_PenRingX_DiffMin, RecordResult_PenRingX_DiffMin, ts->x_num, ts->y_gang_num,
											PS_Config_Lmt_PenRingX_FW_Diff_P, PS_Config_Lmt_PenRingX_FW_Diff_N);

			TestResult_PenRingY_DiffMax = RawDataTest_SinglePoint_Sub(RawData_PenRingY_DiffMax, RecordResult_PenRingY_DiffMax, ts->x_gang_num, ts->y_num,
											PS_Config_Lmt_PenRingY_FW_Diff_P, PS_Config_Lmt_PenRingY_FW_Diff_N);

			TestResult_PenRingY_DiffMin = RawDataTest_SinglePoint_Sub(RawData_PenRingY_DiffMin, RecordResult_PenRingY_DiffMin, ts->x_gang_num, ts->y_num,
											PS_Config_Lmt_PenRingY_FW_Diff_P, PS_Config_Lmt_PenRingY_FW_Diff_N);

			if ((TestResult_PenTipX_DiffMax == -1) || (TestResult_PenTipX_DiffMin == -1) || (TestResult_PenTipY_DiffMax == -1) || (TestResult_PenTipY_DiffMin == -1) ||
				(TestResult_PenRingX_DiffMax == -1) || (TestResult_PenRingX_DiffMin == -1) || (TestResult_PenRingY_DiffMax == -1) || (TestResult_PenRingY_DiffMin == -1))
				TestResult_Pen_Noise = -1;
			else
				TestResult_Pen_Noise = 0;
		} /* if (ts->pen_support) */
	}

	//--Short Test---
	if (nvt_read_fw_short(RawData_Short) != 0) {
		TestResult_Short = 1; // 1:ERROR
		goto failed_out;
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Short = RawDataTest_SinglePoint_Sub(RawData_Short, RecordResult_Short, X_Channel, Y_Channel,
										PS_Config_Lmt_Short_Rawdata_P, PS_Config_Lmt_Short_Rawdata_N);
	}

	//---Open Test---
	if (nvt_read_fw_open(RawData_Open) != 0) {
		TestResult_Open = 1;    // 1:ERROR
		goto failed_out;
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Open = RawDataTest_SinglePoint_Sub(RawData_Open, RecordResult_Open, X_Channel, Y_Channel,
											PS_Config_Lmt_Open_Rawdata_P, PS_Config_Lmt_Open_Rawdata_N);
	}

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME);
	ts->ts_selftest_process = false;
	if (ts->ts_selftest_process_cmd) {
		if (nvt_set_extend_custom_cmd(0x19, 0x01) < 0) {
			NVT_ERR("nvt_set_extend_custom_cmd fail!");
		}
		if (nvt_set_extend_custom_cmd(0x01, 0x02) < 0) {
			NVT_ERR("nvt_set_extend_custom_cmd fail!");
		}
	}
	mutex_unlock(&ts->lock);
	NVT_LOG("--\n");

	nvt_mp_test_result_printed = 0;
	return seq_open(file, &nvt_selftest_seq_ops);

failed_out:
	nvt_read_fw_history_all();
	nvt_read_print_fw_flow_debug_message();

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME);
	ts->ts_selftest_process = false;

	if (ts->ts_selftest_process_cmd) {
		if (nvt_set_extend_custom_cmd(0x19, 0x01) < 0) {
			NVT_ERR("nvt_set_extend_custom_cmd fail!");
		}
		if (nvt_set_extend_custom_cmd(0x01, 0x02) < 0) {
			NVT_ERR("nvt_set_extend_custom_cmd fail!");
		}
	}
	mutex_unlock(&ts->lock);

	nvt_mp_test_result_printed = 0;
	return seq_open(file, &nvt_selftest_fail_seq_ops);
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_selftest_fops = {
	.proc_open = nvt_selftest_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = seq_release,
};
#else
static const struct file_operations nvt_selftest_fops = {
	.owner = THIS_MODULE,
	.open = nvt_selftest_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = seq_release,
};
#endif

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE

static int nvt_short_test(void)
{
	TestResult_Short = 0;
	TestResult_Open = 0;
	TestResult_FW_Rawdata = 0;
	TestResult_FW_CC = 0;
	TestResult_Noise = 0;
	TestResult_FW_DiffMax = 0;
	TestResult_FW_DiffMin = 0;
	if (ts->pen_support) {
		TestResult_Pen_FW_Raw = 0;
		TestResult_PenTipX_Raw = 0;
		TestResult_PenTipY_Raw = 0;
		TestResult_PenRingX_Raw = 0;
		TestResult_PenRingY_Raw = 0;
		TestResult_Pen_Noise = 0;
		TestResult_PenTipX_DiffMax = 0;
		TestResult_PenTipX_DiffMin = 0;
		TestResult_PenTipY_DiffMax = 0;
		TestResult_PenTipY_DiffMin = 0;
		TestResult_PenRingX_DiffMax = 0;
		TestResult_PenRingX_DiffMin = 0;
		TestResult_PenRingY_DiffMax = 0;
		TestResult_PenRingY_DiffMin = 0;
	} /* if (ts->pen_support) */

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++\n");

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	//---Download MP FW---
	if (nvt_update_firmware(MP_UPDATE_FIRMWARE_NAME) < 0) {
		mutex_unlock(&ts->lock);
		NVT_ERR("update mp firmware failed!\n");
		return -EAGAIN;
	}

	if (nvt_get_fw_info()) {
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
		mutex_unlock(&ts->lock);
		NVT_ERR("get fw info failed!\n");
		return -EAGAIN;
	}

	fw_ver = ts->fw_ver;
	nvt_pid = ts->nvt_pid;

	/* Parsing criteria from csv file */
	if (nvt_load_mp_setting_criteria_from_csv() < 0) {
		NVT_LOG("Fail load criteria from csv file, use default setting\n");
		//---Print Test Criteria---
		nvt_print_criteria();
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
		mutex_unlock(&ts->lock);
		NVT_ERR("check fw reset state failed!\n");
		return -EAGAIN;
	}

	if (nvt_switch_FreqHopEnDis(FREQ_HOP_DISABLE)) {
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
		mutex_unlock(&ts->lock);
		NVT_ERR("switch frequency hopping disable failed!\n");
		return -EAGAIN;
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
		mutex_unlock(&ts->lock);
		NVT_ERR("check fw reset state failed!\n");
		return -EAGAIN;
	}

	msleep(100);

	//--Short Test---
	if (nvt_read_fw_short(RawData_Short) != 0) {
		TestResult_Short = 1; // 1:ERROR
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Short = RawDataTest_SinglePoint_Sub(RawData_Short, RecordResult_Short, X_Channel, Y_Channel,
										PS_Config_Lmt_Short_Rawdata_P, PS_Config_Lmt_Short_Rawdata_N);
	}

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME);

	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");

	nvt_mp_test_result_printed = 0;

	return TestResult_Short;
}

static int nvt_open_test(void)
{
	TestResult_Short = 0;
	TestResult_Open = 0;
	TestResult_FW_Rawdata = 0;
	TestResult_FW_CC = 0;
	TestResult_Noise = 0;
	TestResult_FW_DiffMax = 0;
	TestResult_FW_DiffMin = 0;
	if (ts->pen_support) {
		TestResult_Pen_FW_Raw = 0;
		TestResult_PenTipX_Raw = 0;
		TestResult_PenTipY_Raw = 0;
		TestResult_PenRingX_Raw = 0;
		TestResult_PenRingY_Raw = 0;
		TestResult_Pen_Noise = 0;
		TestResult_PenTipX_DiffMax = 0;
		TestResult_PenTipX_DiffMin = 0;
		TestResult_PenTipY_DiffMax = 0;
		TestResult_PenTipY_DiffMin = 0;
		TestResult_PenRingX_DiffMax = 0;
		TestResult_PenRingX_DiffMin = 0;
		TestResult_PenRingY_DiffMax = 0;
		TestResult_PenRingY_DiffMin = 0;
	} /* if (ts->pen_support) */

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++\n");

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	//---Download MP FW---
	if (nvt_update_firmware(MP_UPDATE_FIRMWARE_NAME) < 0) {
		mutex_unlock(&ts->lock);
		NVT_ERR("update mp firmware failed!\n");
		return -EAGAIN;
	}

	if (nvt_get_fw_info()) {
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
		mutex_unlock(&ts->lock);
		NVT_ERR("get fw info failed!\n");
		return -EAGAIN;
	}

	fw_ver = ts->fw_ver;
	nvt_pid = ts->nvt_pid;

	/* Parsing criteria from csv file */
	if (nvt_load_mp_setting_criteria_from_csv() < 0) {
		NVT_LOG("Fail load criteria from csv file, use default setting\n");
		//---Print Test Criteria---
		nvt_print_criteria();
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
		mutex_unlock(&ts->lock);
		NVT_ERR("check fw reset state failed!\n");
		return -EAGAIN;
	}

	if (nvt_switch_FreqHopEnDis(FREQ_HOP_DISABLE)) {
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
		mutex_unlock(&ts->lock);
		NVT_ERR("switch frequency hopping disable failed!\n");
		return -EAGAIN;
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
		mutex_unlock(&ts->lock);
		NVT_ERR("check fw reset state failed!\n");
		return -EAGAIN;
	}

	msleep(100);

	//---Open Test---
	if (nvt_read_fw_open(RawData_Open) != 0) {
		TestResult_Open = 1;    // 1:ERROR
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Open = RawDataTest_SinglePoint_Sub(RawData_Open, RecordResult_Open, X_Channel, Y_Channel,
											PS_Config_Lmt_Open_Rawdata_P, PS_Config_Lmt_Open_Rawdata_N);
	}

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME);

	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");

	nvt_mp_test_result_printed = 0;

	return TestResult_Open;
}

static ssize_t tp_selftest_read(struct file *file, char __user *buf, size_t count, loff_t *pos)
{
	char tmp[5] = {0};
	int cnt;

	if (*pos != 0)
		return 0;
	cnt = snprintf(tmp, sizeof(tmp), "%d\n", ts->result_type);
	if (copy_to_user(buf, tmp, strlen(tmp))) {
		return -EFAULT;
	}

	*pos += cnt;
	return cnt;
}

static ssize_t tp_selftest_write(struct file *file, const char __user *buf, size_t count, loff_t *pos)
{
	int retval = 0;
	char tmp[6];

	if (copy_from_user(tmp, buf, count)) {
		retval = -EFAULT;
		goto out;
	}

	if (!strncmp("short", tmp, 5)) {
		retval = nvt_short_test();
	} else if (!strncmp("open", tmp, 4)) {
		retval = nvt_open_test();
	} else if (!strncmp("i2c", tmp, 3)) {
		retval = nvt_get_fw_info();
	} else {
		NVT_ERR("[%s] cmd not support", tmp);
		retval = -EINVAL;
	}

	switch (retval) {
	case 0:
	ts->result_type = NVT_RESULT_PASS;
	break;
	case -EINVAL:
	ts->result_type = NVT_RESULT_INVALID;
	break;
	default:
	ts->result_type = NVT_RESULT_FAIL;
	break;
	}

out:
	if (retval >= 0)
		retval = count;

	return retval;
}

static int32_t tp_selftest_open(struct inode *inode, struct file *file)
{
	NVT_LOG("open tp_selftest");

	return 0;
}

static int32_t tp_selftest_close(struct inode *inode, struct file *file)
{
	NVT_LOG("close tp_selftest");

	return 0;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_aftersales_test_ops = {
	.proc_open = tp_selftest_open,
	.proc_write = tp_selftest_write,
	.proc_read = tp_selftest_read,
	.proc_lseek = seq_lseek,
	.proc_release = tp_selftest_close,
};
#else
static const struct file_operations nvt_aftersales_test_ops = {
	.owner = THIS_MODULE,
	.open = tp_selftest_open,
	.read = tp_selftest_read,
	.write = tp_selftest_write
	.llseek = seq_lseek,
	.release = tp_selftest_close,
};
#endif

#endif /* #ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

/*******************************************************
Description:
	Novatek touchscreen load MP criteria and golden function.

return:
	Executive outcomes. 0---succeed. negative---failed.
*******************************************************/
static void goto_next_line(char **ptr) {
	if (**ptr == '\n')
		goto step_to_next_line;
	else {
		do {
			*ptr = *ptr + 1;
		} while (**ptr != '\n');
	}
	// **ptr is '\n' now
step_to_next_line:
	*ptr = *ptr + 1;
}

static void copy_this_line(char *dest, char *src)
{
	char *copy_from;
	char *copy_to;

	copy_from = src;
	copy_to = dest;
	do {
		*copy_to = *copy_from;
		copy_from++;
		copy_to++;
	} while((*copy_from != '\n') && (*copy_from != '\r'));
	*copy_to = '\0';
}

int32_t parse_mp_setting_criteria_string(char **ptr, const char *name, char *string_value) {
	char *tmp = NULL;
	char *p;
	size_t len;

	tmp = strstr(*ptr, name);
	if (tmp == NULL) {
		NVT_ERR("%s not found\n", name);
		return -1;
	}

	*ptr = tmp;
	goto_next_line(ptr);
	p = strchr(*ptr, ',');
	if (p) {
		len = p - *ptr;
		strncpy(string_value, *ptr, len);
		*(string_value + len) = '\0';
	} else {
		NVT_ERR("%s ',' not found!\n", name);
		return -1;
	}
	NVT_LOG("%s %s\n", name, string_value);

	return 0;
}

int32_t parse_mp_setting_criteria_item(char **ptr, const char *name, int32_t *item_value) {
    char *tmp = NULL;

    tmp = strstr(*ptr, name);
    if (tmp == NULL) {
        NVT_ERR("%s not found\n", name);
        return -1;
    }

    *ptr = tmp;
    goto_next_line(ptr);
    sscanf(*ptr, "%d,", item_value);
    NVT_LOG("%s %d\n", name, *item_value);

    return 0;
}

int32_t parse_mp_setting_ain_array(char **ptr, const char *name,
		uint8_t *array, uint32_t size) {
	char *tmp = NULL;
	int32_t i = 0;
	int32_t ret = 0;
	char *token = NULL;
	char *tok_ptr = NULL;
	size_t offset = 0;
	char *tmp_buf = NULL;

	tmp_buf = (char *)kzalloc(X_Y_MAX * 5 + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("kzalloc for tmp_buf failed!\n ");
		ret = -ENOMEM;
		goto failed;
	}

	tmp = strstr(*ptr, name);
	if (tmp == NULL) {
		NVT_ERR("%s not found!\n", name);
		ret = -EINVAL;
		goto failed;
	}
	*ptr = tmp;

	// walk thru this line
	goto_next_line(ptr);

	// copy this line to tmp_buf
	memset(tmp_buf, 0, (X_Y_MAX * 5 + 1) * sizeof(char));
	copy_this_line(tmp_buf, *ptr);
	offset = strlen(tmp_buf);
	tok_ptr = tmp_buf;
	i = 0;
	while ((token = strsep(&tok_ptr, ", \t\r\0"))) {
		if (strlen(token) == 0)
			continue;
		if (!strcmp(token, "0xFF") || !strcmp(token, "0xff"))
			array[i] = 255;
		else
			array[i] = (uint8_t) simple_strtol(token, NULL, 10);
		//printk("%3d, ", array[i]);

		i++;
	}
	//printk("\n");
	// check if number equals to size
	if (i != size) {
		NVT_ERR("%s: load AIN failed!, i=%d, size=%d\n", __func__, i, size);
		ret = -EINVAL;
		goto failed;
	}
	// go forward
	*ptr = *ptr + offset;

	NVT_LOG("%s\n", name);
	nvt_print_result_log_in_one_line(array, size);
	printk("\n");

failed:
	if (tmp_buf) {
		kfree(tmp_buf);
		tmp_buf = NULL;
	}

	return ret;
}

int32_t parse_mp_criteria_item_array(char **ptr, const char *name,
		int32_t *item_array, int32_t x_ch, int32_t y_ch) {
	char *tmp = NULL;
	int32_t i = 0;
	int32_t j = 0;
	int32_t ret = 0;
	char *token = NULL;
	char *tok_ptr = NULL;
	size_t offset = 0;
	char *tmp_buf = NULL;

	NVT_LOG("name=%s, x_ch=%d, y_ch=%d\n", name, x_ch, y_ch);
	if (x_ch==0 || y_ch==0) {
		return -EINVAL;
	}

	tmp_buf = (char *)kzalloc(X_Y_MAX * 7 + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("kzalloc for tmp_buf failed!\n ");
		ret = -ENOMEM;
		goto failed;
	}

	tmp = strstr(*ptr, name);
	if (tmp == NULL) {
		NVT_ERR("%s not found\n", name);
		ret = -EINVAL;
		goto failed;
	}
	*ptr = tmp;

	for (i = 0; i < y_ch; i++) {
		// walk thru this line
		goto_next_line(ptr);
		memset(tmp_buf, 0, (X_Y_MAX * 7 + 1) * sizeof(char));
		copy_this_line(tmp_buf, *ptr);
		offset = strlen(tmp_buf);
		tok_ptr = tmp_buf;
		j = 0;
		while ((token = strsep(&tok_ptr, ", \t\r\0"))) {
			if (strlen(token) == 0)
				continue;
			item_array[i * x_ch + j] = (int32_t) simple_strtol(token, NULL, 10);
			//printk("%5d, ", item_array[i * X_Channel + j]);
			j++;
		}
		//printk("\n");
		// check if j equals to x_ch
		if (j != x_ch) {
			NVT_ERR("%s: j not equal X size!, j=%d, x_ch=%d\n", __func__, j, x_ch);
			ret = -1;
			goto failed;
		}
		// go forward
		*ptr = *ptr + offset;
	}

#if TOUCH_KEY_NUM > 0
	// walk thru this line
	goto_next_line(ptr);
	memset(tmp_buf, 0, sizeof(tmp_buf));
	copy_this_line(tmp_buf, *ptr);
	offset = strlen(tmp_buf);
	tok_ptr = tmp_buf;
	i = 0;
	while ((token = strsep(&tok_ptr, ", \t\r\0"))) {
		if (strlen(token) == 0)
			continue;
		item_array[y_ch * x_ch + i] = (int32_t) simple_strtol(token, NULL, 10);
		//printk("%5d, ", item_array[y_ch * x_ch + i]);

		i++;
	}
	//printk("\n");
	// check if i equals to Key_Channel
	if (i != Key_Channel) {
		NVT_ERR("%s: i not equal Key_Channel!, i=%d, Key_Channel=%d\n", __func__, i, Key_Channel);
		return -EINVAL;
	}
	// go forward
	*ptr = *ptr + offset;
#endif

	NVT_LOG("%s\n", name);
	nvt_print_data_array(item_array, x_ch, y_ch);

failed:
	if (tmp_buf) {
		kfree(tmp_buf);
		tmp_buf = NULL;
	}

	return ret;
}

int32_t nvt_load_mp_setting_criteria_from_csv(void){
	int32_t ret = 0;
	unsigned char mpcriteria[64] = {0};
	char *fbufp = NULL; // buffer for content of file
	char *ptr = NULL;
	uint8_t item = 0;
	uint32_t len = 0;
	const struct firmware *f_file = NULL;

	NVT_LOG("++\n");

	snprintf(mpcriteria, sizeof(mpcriteria), "%s_%04X.csv", MP_LIMIT_CSV_FILE, ts->nvt_pid);
	NVT_LOG("Parse mp criteria for file %s\n", mpcriteria);

	ret = request_firmware(&f_file, mpcriteria, &ts->client->dev);
	if (ret) {
		NVT_ERR("open %s failed, ret=%d\n", mpcriteria, ret);
		ret = -1;
		return ret;
	}

	fbufp = (char *)vmalloc(f_file->size + 2);
	if (!fbufp) {
		NVT_ERR("kzalloc %zu bytes failed.\n", f_file->size);
		ret = -2;
		goto exit_free;
	} else {
		memset(fbufp, 0, f_file->size + 2);
	}

	memcpy(fbufp, f_file->data, f_file->size);

	fbufp[f_file->size] = '\0';
	fbufp[f_file->size + 1] = '\n';
	ptr = fbufp;
	while ( ptr && (ptr < (fbufp + f_file->size))) {
		ptr = fbufp;
		switch (mp_criteria_item_table[item].type) {
			case TYPE_STRING:
				if (parse_mp_setting_criteria_string(&ptr, mp_criteria_item_table[item].name,
							(char *) mp_criteria_item_table[item].data) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;
			
			case TYPE_ITEM:
				if (parse_mp_setting_criteria_item(&ptr, mp_criteria_item_table[item].name,
							(int32_t *) mp_criteria_item_table[item].data) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;

			case TYPE_AIN:
				if (!strcmp(mp_criteria_item_table[item].name, "AIN_X:"))
					len = IC_X_CFG_SIZE;
				else if (!strcmp(mp_criteria_item_table[item].name, "AIN_Y:"))
					len = IC_Y_CFG_SIZE;
				else if (!strcmp(mp_criteria_item_table[item].name, "AIN_KEY:"))
					len = IC_KEY_CFG_SIZE;

				if (parse_mp_setting_ain_array(&ptr, mp_criteria_item_table[item].name,
							mp_criteria_item_table[item].data, len) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;

			case TYPE_ARRAY:
				if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
							mp_criteria_item_table[item].data,
							X_Channel, Y_Channel) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;

			case TYPE_ARRAY_PEN_X:
				if (!ts->pen_support)
					break;
				if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
							mp_criteria_item_table[item].data,
							ts->x_num, ts->y_gang_num) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;

			case TYPE_ARRAY_PEN_Y:
				if (!ts->pen_support)
					break;
				if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
							mp_criteria_item_table[item].data,
							ts->x_gang_num, ts->y_num) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;

			default:
				break;
		}

		item++;

		if (item == sizeof(mp_criteria_item_table) / sizeof(struct mp_criteria_item)) {
			NVT_LOG("Load MP criteria and golden samples finished.\n");
			memcpy(ts->limit_version, Limit_Version, sizeof(ts->limit_version));
			break;
		}
	}

exit_free:

	if (f_file) {
		release_firmware(f_file);
		f_file = NULL;
	}

	if(fbufp) {
		vfree(fbufp);
		fbufp = NULL;
	}

	NVT_LOG("--\n");

	return ret;
}

int nvt_ic_self_test_short(void)
{
	int32_t TestResult_Short = 0;

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++\n");

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}
	ts->ts_selftest_process = true;
#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	//---Download MP FW---
	if (nvt_update_firmware(MP_UPDATE_FIRMWARE_NAME) < 0) {
		NVT_ERR("[DIS-TF-TOUCH] update mp firmware failed!\n");
		goto short_failed_out;
	}

	if (nvt_get_fw_info()) {
		NVT_ERR("get fw info failed!\n");
		goto short_failed_out;
	}

	/* Parsing criteria from csv file */
	if (nvt_load_mp_setting_criteria_from_csv() < 0) {
		NVT_LOG("Fail load criteria from csv file, use default setting\n");
		//---Print Test Criteria---
		nvt_print_criteria();
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto short_failed_out;
	}

	if (nvt_switch_FreqHopEnDis(FREQ_HOP_DISABLE)) {
		NVT_ERR("switch frequency hopping disable failed!\n");
		goto short_failed_out;
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto short_failed_out;
	}

	msleep(100);


	//--Short Test---
	if (nvt_read_fw_short(RawData_Short) != 0) {
		TestResult_Short = 1; // 1:ERROR
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Short = RawDataTest_SinglePoint_Sub(RawData_Short, RecordResult_Short, X_Channel, Y_Channel,
										PS_Config_Lmt_Short_Rawdata_P, PS_Config_Lmt_Short_Rawdata_N);
	}

	printk("TestResult_Short=%d\n", TestResult_Short);
	printk("Short Test");
	nvt_print_selftest_result(TestResult_Short, RecordResult_Short, RawData_Short, X_Channel, Y_Channel);

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME);
	ts->ts_selftest_process = false;
	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");
	return TestResult_Short;
short_failed_out:
	nvt_read_fw_history_all();
	nvt_read_print_fw_flow_debug_message();
	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME);
	ts->ts_selftest_process = false;
	mutex_unlock(&ts->lock);
	NVT_LOG("--\n");
	return -EAGAIN;
}

int nvt_ic_self_test_open(void)
{
	int32_t TestResult_Open = 0;

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++\n");

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}
	ts->ts_selftest_process = true;
#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	//---Download MP FW---
	if (nvt_update_firmware(MP_UPDATE_FIRMWARE_NAME) < 0) {
		NVT_ERR("[DIS-TF-TOUCH] update mp firmware failed!\n");
		goto open_failed_out;
	}

	if (nvt_get_fw_info()) {
		NVT_ERR("get fw info failed!\n");
		goto open_failed_out;
	}

	/* Parsing criteria from csv file */
	if (nvt_load_mp_setting_criteria_from_csv() < 0) {
		NVT_LOG("Fail load criteria from csv file, use default setting\n");
		//---Print Test Criteria---
		nvt_print_criteria();
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto open_failed_out;
	}

	if (nvt_switch_FreqHopEnDis(FREQ_HOP_DISABLE)) {
		NVT_ERR("switch frequency hopping disable failed!\n");
		goto open_failed_out;
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto open_failed_out;
	}

	msleep(100);

	//---Open Test---
	if (nvt_read_fw_open(RawData_Open) != 0) {
		TestResult_Open = 1;    // 1:ERROR
		nvt_read_fw_history_all();
		nvt_read_print_fw_flow_debug_message();
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Open = RawDataTest_SinglePoint_Sub(RawData_Open, RecordResult_Open, X_Channel, Y_Channel,
											PS_Config_Lmt_Open_Rawdata_P, PS_Config_Lmt_Open_Rawdata_N);
	}

	printk("TestResult_Open=%d\n", TestResult_Open);
	printk("Open Test");
	nvt_print_selftest_result(TestResult_Open, RecordResult_Open, RawData_Open, X_Channel, Y_Channel);

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME);
	ts->ts_selftest_process = false;
	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");
	return TestResult_Open;
open_failed_out:
	nvt_read_fw_history_all();
	nvt_read_print_fw_flow_debug_message();
	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME);
	ts->ts_selftest_process = false;
	mutex_unlock(&ts->lock);
	NVT_LOG("--\n");
	return -EAGAIN;
}

/*******************************************************
Description:
	Novatek touchscreen MP function proc. file node
	initial function.

return:
	Executive outcomes. 0---succeed. -1---failed.
*******************************************************/
int32_t nvt_mp_proc_init(void)
{
	NVT_proc_selftest_entry = proc_create("nvt_selftest", 0444, NULL, &nvt_selftest_fops);
	if (NVT_proc_selftest_entry == NULL) {
		NVT_ERR("create /proc/nvt_selftest Failed!\n");
		return -1;
	} else {
		if(nvt_mp_buffer_init()) {
			NVT_ERR("Allocate mp memory failed\n");
			return -1;
		}
		else {
			NVT_LOG("create /proc/nvt_selftest Succeeded!\n");
// #ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
// 			NVT_proc_aftersales_test_entry = proc_create("tp_selftest", 0644, NULL, &nvt_aftersales_test_ops);
// 			if (NVT_proc_aftersales_test_entry == NULL) {
// 				NVT_ERR("create /proc/tp_selftest Failed!\n");
// 				return -1;
// 			} else {
// 				NVT_LOG("create /proc/tp_selftest Succeeded!\n");
// 			}
// #endif /* #ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */
		}

		return 0;
	}



}

/*******************************************************
Description:
	Novatek touchscreen MP function proc. file node
	deinitial function.

return:
	n.a.
*******************************************************/
void nvt_mp_proc_deinit(void)
{
	nvt_mp_buffer_deinit();

	if (NVT_proc_selftest_entry != NULL) {
		remove_proc_entry("nvt_selftest", NULL);
		NVT_proc_selftest_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", "nvt_selftest");
	}

	if (NVT_proc_aftersales_test_entry != NULL) {
		remove_proc_entry("tp_selftest", NULL);
		NVT_proc_aftersales_test_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", "tp_selftest");
	}
}
#endif /* #if NVT_TOUCH_MP */
