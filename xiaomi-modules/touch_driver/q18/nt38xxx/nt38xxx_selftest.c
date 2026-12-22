/*
 * Copyright (C) 2025 Novatek, Inc.
 *
 * $Revision: 67976 $
 * $Date: 2020-08-27 16:49:50 +0800 (週四, 27 八月 2020) $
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
#include <linux/vmalloc.h>
#include <linux/string.h>
#include <linux/firmware.h>

#include "nt38xxx.h"
#include "nt38xxx_selftest.h"

#if NVT_TOUCH_MP

#define NORMAL_MODE 0x00
#define TEST_MODE_1 0x21
#define MP_MODE_CC 0x41
#define FREQ_HOP_DISABLE 0x66

#define MP_LIMIT_CSV_FILE "MP_Setting_Criteria" /* Ex. MP_Setting_Criteria_5F86.csv*/

#define nvt_mp_seq_printf(m, fmt, args...) do {	\
	seq_printf(m, fmt, ##args);	\
	if (!nvt_mp_test_result_printed)	\
		printk(fmt, ##args);	\
} while (0)

static uint8_t *RecordResult_Short_TXRX = NULL;
static uint8_t *RecordResult_Short_TXTX = NULL;
static uint8_t *RecordResult_Short_RXRX = NULL;
static uint8_t *RecordResult_Open_Mutual = NULL;
static uint8_t *RecordResult_Open_SelfTX = NULL;
static uint8_t *RecordResult_Open_SelfRX = NULL;
static uint8_t *RecordResult_FW_Rawdata = NULL;
static uint8_t *RecordResult_FW_CC = NULL;
static uint8_t *RecordResult_FW_DiffMax[5] = {NULL, NULL, NULL, NULL, NULL};
static uint8_t *RecordResult_FW_DiffMin[5] = {NULL, NULL, NULL, NULL, NULL};
static uint8_t *RecordResult_Flatness_Oper1MaskSum[5] = {NULL, NULL, NULL, NULL, NULL};

static int32_t TestResult_Short = 0;
static int32_t TestResult_Short_TXRX = 0;
static int32_t TestResult_Short_TXTX = 0;
static int32_t TestResult_Short_RXRX = 0;
static int32_t TestResult_Open = 0;
static int32_t TestResult_Open_Mutual = 0;
static int32_t TestResult_Open_SelfTX = 0;
static int32_t TestResult_Open_SelfRX = 0;
static int32_t TestResult_FW_Rawdata = 0;
static int32_t TestResult_FW_CC = 0;
static int32_t TestResult_Noise = 0;
static int32_t TestResult_FW_DiffMax[5] = {0};
static int32_t TestResult_FW_DiffMin[5] = {0};
static int32_t TestResult_Rawdata_Flatness = 0;
static int32_t TestResult_Flatness_Oper1MaskSum[5] = {0};

static int32_t *RawData_Short_TXRX = NULL;
static int32_t *RawData_Short_TXTX = NULL;
static int32_t *RawData_Short_RXRX = NULL;
static int32_t *RawData_Open_Mutual = NULL;
static int32_t *RawData_Open_SelfTX = NULL;
static int32_t *RawData_Open_SelfRX = NULL;
static int32_t *RawData_Diff = NULL;
static int32_t *RawData_Diff_Min[5] = {NULL, NULL, NULL, NULL, NULL};
static int32_t *RawData_Diff_Max[5] = {NULL, NULL, NULL, NULL, NULL};
static int32_t *RawData_FW_Rawdata[5] = {NULL, NULL, NULL, NULL, NULL};
static int32_t *RawData_FW_CC = NULL;
static int32_t *RawData_FW_Rawdata_White = NULL;
static int32_t Rawdata_Flatness_Info[5][16] = {{0}, {0}, {0}, {0}, {0}};
static int32_t *RawData_Flatness_Oper1[5] = {NULL, NULL, NULL, NULL, NULL};
static int32_t *RawData_Flatness_Oper1MaskSum[5] = {NULL, NULL, NULL, NULL, NULL};

static struct proc_dir_entry *NVT_proc_selftest_white_prepare_entry = NULL;
static struct proc_dir_entry *NVT_proc_selftest_entry = NULL;

static int8_t nvt_mp_test_result_printed = 0;
static uint8_t fw_ver = 0;
static uint16_t nvt_pid = 0;

int32_t nvt_load_mp_setting_criteria_from_csv(void);

enum mp_criteria_type {
	TYPE_ITEM,
	TYPE_ARRAY,
	TYPE_ARRAY_TX,
	TYPE_ARRAY_RX,
	TYPE_ARRAY_SHORT_TX,
	TYPE_ARRAY_SHORT_RX,
	TYPE_ARRAY_FLATNESS,
};

struct mp_criteria_item {
	const char *name;
	void *data;
	uint8_t type;
};

struct mp_criteria_item mp_criteria_item_table[] = {
	{"Limit_Version:", &Limit_Version, TYPE_ITEM},
	{"PS_Config_Lmt_Short_TXRX_P:", &PS_Config_Lmt_Short_TXRX_P, TYPE_ARRAY},
	{"PS_Config_Lmt_Short_TXRX_N:", &PS_Config_Lmt_Short_TXRX_N, TYPE_ARRAY},
	{"PS_Config_Lmt_Short_TXTX_P:", &PS_Config_Lmt_Short_TXTX_P, TYPE_ARRAY_SHORT_TX},
	{"PS_Config_Lmt_Short_TXTX_N:", &PS_Config_Lmt_Short_TXTX_N, TYPE_ARRAY_SHORT_TX},
	{"PS_Config_Lmt_Short_RXRX_P:", &PS_Config_Lmt_Short_RXRX_P, TYPE_ARRAY_SHORT_RX},
	{"PS_Config_Lmt_Short_RXRX_N:", &PS_Config_Lmt_Short_RXRX_N, TYPE_ARRAY_SHORT_RX},
	{"PS_Config_Lmt_Open_Mutual_P:", &PS_Config_Lmt_Open_Mutual_P, TYPE_ARRAY},
	{"PS_Config_Lmt_Open_Mutual_N:", &PS_Config_Lmt_Open_Mutual_N, TYPE_ARRAY},
	{"PS_Config_Lmt_Open_SelfTX_P:", &PS_Config_Lmt_Open_SelfTX_P, TYPE_ARRAY_TX},
	{"PS_Config_Lmt_Open_SelfTX_N:", &PS_Config_Lmt_Open_SelfTX_N, TYPE_ARRAY_TX},
	{"PS_Config_Lmt_Open_SelfRX_P:", &PS_Config_Lmt_Open_SelfRX_P, TYPE_ARRAY_RX},
	{"PS_Config_Lmt_Open_SelfRX_N:", &PS_Config_Lmt_Open_SelfRX_N, TYPE_ARRAY_RX},
	{"PS_Config_Lmt_FW_Rawdata_P:", &PS_Config_Lmt_FW_Rawdata_P, TYPE_ARRAY},
	{"PS_Config_Lmt_FW_Rawdata_N:", &PS_Config_Lmt_FW_Rawdata_N, TYPE_ARRAY},
	{"PS_Config_Lmt_F1_Flatness_Oper1MaskSum_P:", &PS_Config_Lmt_F1_Flatness_Oper1MaskSum_P, TYPE_ARRAY_FLATNESS},
	{"PS_Config_Lmt_F2_Flatness_Oper1MaskSum_P:", &PS_Config_Lmt_F2_Flatness_Oper1MaskSum_P, TYPE_ARRAY_FLATNESS},
	{"PS_Config_Lmt_F3_Flatness_Oper1MaskSum_P:", &PS_Config_Lmt_F3_Flatness_Oper1MaskSum_P, TYPE_ARRAY_FLATNESS},
	{"PS_Config_Lmt_F4_Flatness_Oper1MaskSum_P:", &PS_Config_Lmt_F4_Flatness_Oper1MaskSum_P, TYPE_ARRAY_FLATNESS},
	{"PS_Config_Lmt_FW_Diff_P:", &PS_Config_Lmt_FW_Diff_P, TYPE_ARRAY},
	{"PS_Config_Lmt_FW_Diff_N:", &PS_Config_Lmt_FW_Diff_N, TYPE_ARRAY},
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
	int32_t i;
	size_t RecordResult_BufSize = X_Y_DIMENSION_MAX;
	size_t RawData_BufSize = X_Y_DIMENSION_MAX * sizeof(int32_t);

	RecordResult_Short_TXRX = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
	if (!RecordResult_Short_TXRX) {
		NVT_ERR("kzalloc for RecordResult_Short_TXRX failed!\n");
		return -ENOMEM;
	}

	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		RecordResult_Short_TXTX = (uint8_t *)kzalloc(X_Y_DIMENSION_MAX, GFP_KERNEL);
	else
		RecordResult_Short_TXTX = (uint8_t *)kzalloc(X_Y_MAX, GFP_KERNEL);
	if (!RecordResult_Short_TXTX) {
		NVT_ERR("kzalloc for RecordResult_Short_TXTX failed!\n");
		return -ENOMEM;
	}

	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		RecordResult_Short_RXRX = (uint8_t *)kzalloc(X_Y_DIMENSION_MAX, GFP_KERNEL);
	else
		RecordResult_Short_RXRX = (uint8_t *)kzalloc(X_Y_MAX, GFP_KERNEL);
	if (!RecordResult_Short_RXRX) {
		NVT_ERR("kzalloc for RecordResult_Short_RXRX failed!\n");
		return -ENOMEM;
	}

	RecordResult_Open_Mutual = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
	if (!RecordResult_Open_Mutual) {
		NVT_ERR("kzalloc for RecordResult_Open_Mutual failed!\n");
		return -ENOMEM;
	}

	RecordResult_Open_SelfTX = (uint8_t *)kzalloc(X_Y_MAX, GFP_KERNEL);
	if (!RecordResult_Open_SelfTX) {
		NVT_ERR("kzalloc for RecordResult_Open_SelfTX failed!\n");
		return -ENOMEM;
	}

	RecordResult_Open_SelfRX = (uint8_t *)kzalloc(X_Y_MAX, GFP_KERNEL);
	if (!RecordResult_Open_SelfRX) {
		NVT_ERR("kzalloc for RecordResult_Open_SelfRX failed!\n");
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

	for (i = 0; i < sizeof(RecordResult_FW_DiffMax)/sizeof(RecordResult_FW_DiffMax[0]); i++) {
		RecordResult_FW_DiffMax[i] = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_FW_DiffMax[i]) {
			NVT_ERR("kzalloc for RecordResult_FW_DiffMax[%d] failed!\n", i);
			return -ENOMEM;
		}
	}

	for (i = 0; i < sizeof(RecordResult_FW_DiffMin)/sizeof(RecordResult_FW_DiffMin[0]); i++) {
		RecordResult_FW_DiffMin[i] = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_FW_DiffMin[i]) {
			NVT_ERR("kzalloc for RecordResult_FW_DiffMin[%d] failed!\n", i);
			return -ENOMEM;
		}
	}

	for (i = 0; i < sizeof(RecordResult_Flatness_Oper1MaskSum)/sizeof(RecordResult_Flatness_Oper1MaskSum[0]); i++) {
		RecordResult_Flatness_Oper1MaskSum[i] = (uint8_t *)kzalloc(RecordResult_BufSize, GFP_KERNEL);
		if (!RecordResult_Flatness_Oper1MaskSum[i]) {
			NVT_ERR("kzalloc for RecordResult_Flatness_Oper1MaskSum[%d] failed!\n", i);
			return -ENOMEM;
		}
	}

	RawData_Short_TXRX = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_Short_TXRX) {
		NVT_ERR("kzalloc for RawData_Short_TXRX failed!\n");
		return -ENOMEM;
	}

	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		RawData_Short_TXTX = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	else
		RawData_Short_TXTX = (int32_t *)kzalloc(X_Y_MAX * sizeof(int32_t), GFP_KERNEL);
	if (!RawData_Short_TXTX) {
		NVT_ERR("kzalloc for RawData_Short_TXTX failed!\n");
		return -ENOMEM;
	}

	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		RawData_Short_RXRX = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	else
		RawData_Short_RXRX = (int32_t *)kzalloc(X_Y_MAX * sizeof(int32_t), GFP_KERNEL);
	if (!RawData_Short_RXRX) {
		NVT_ERR("kzalloc for RawData_Short_RXRX failed!\n");
		return -ENOMEM;
	}

	RawData_Open_Mutual = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_Open_Mutual) {
		NVT_ERR("kzalloc for RawData_Open_Mutual failed!\n");
		return -ENOMEM;
	}

	RawData_Open_SelfTX = (int32_t *)kzalloc(X_Y_MAX * sizeof(int32_t), GFP_KERNEL);
	if (!RawData_Open_SelfTX) {
		NVT_ERR("kzalloc for RawData_Open_SelfTX failed!\n");
		return -ENOMEM;
	}

	RawData_Open_SelfRX = (int32_t *)kzalloc(X_Y_MAX * sizeof(int32_t), GFP_KERNEL);
	if (!RawData_Open_SelfRX) {
		NVT_ERR("kzalloc for RawData_Open_SelfRX failed!\n");
		return -ENOMEM;
	}

	RawData_Diff = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_Diff) {
		NVT_ERR("kzalloc for RawData_Diff failed!\n");
		return -ENOMEM;
	}

	for (i = 0; i < sizeof(RawData_Diff_Min)/sizeof(RawData_Diff_Min[0]); i++) {
		RawData_Diff_Min[i] = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
		if (!RawData_Diff_Min[i]) {
			NVT_ERR("kzalloc for RawData_Diff_Min[%d] failed!\n", i);
			return -ENOMEM;
		}
	}

	for (i = 0; i < sizeof(RawData_Diff_Max)/sizeof(RawData_Diff_Max[0]); i++) {
		RawData_Diff_Max[i] = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
		if (!RawData_Diff_Max[i]) {
			NVT_ERR("kzalloc for RawData_Diff_Max[%d] failed!\n", i);
			return -ENOMEM;
		}
	}

	for (i = 0; i < sizeof(RawData_FW_Rawdata)/sizeof(RawData_FW_Rawdata[0]); i++) {
		RawData_FW_Rawdata[i] = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
		if (!RawData_FW_Rawdata[i]) {
			NVT_ERR("kzalloc for RawData_FW_Rawdata[%d] failed!\n", i);
			return -ENOMEM;
		}
	}

	RawData_FW_CC = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_FW_CC) {
		NVT_ERR("kzalloc for RawData_FW_CC failed!\n");
		return -ENOMEM;
	}

	for (i = 0; i < sizeof(RawData_Flatness_Oper1)/sizeof(RawData_Flatness_Oper1[0]); i++) {
		RawData_Flatness_Oper1[i] = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
		if (!RawData_Flatness_Oper1[i]) {
			NVT_ERR("kzalloc for RawData_Flatness_Oper1[%d] failed!\n", i);
			return -ENOMEM;
		}
	}

	for (i = 0; i < sizeof(RawData_Flatness_Oper1MaskSum)/sizeof(RawData_Flatness_Oper1MaskSum[0]); i++) {
		RawData_Flatness_Oper1MaskSum[i] = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
		if (!RawData_Flatness_Oper1MaskSum[i]) {
			NVT_ERR("kzalloc for RawData_Flatness_Oper1MaskSum[%d] failed!\n", i);
			return -ENOMEM;
		}
	}
	RawData_FW_Rawdata_White = (int32_t *)kzalloc(RawData_BufSize, GFP_KERNEL);
	if (!RawData_FW_Rawdata_White) {
		NVT_ERR("kzalloc for RawData_FW_Rawdata_White failed!\n");
		return -ENOMEM;
	}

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
	int32_t i;

	if (RecordResult_Short_TXRX) {
		kfree(RecordResult_Short_TXRX);
		RecordResult_Short_TXRX = NULL;
	}

	if (RecordResult_Short_TXTX) {
		kfree(RecordResult_Short_TXTX);
		RecordResult_Short_TXTX = NULL;
	}

	if (RecordResult_Short_RXRX) {
		kfree(RecordResult_Short_RXRX);
		RecordResult_Short_RXRX = NULL;
	}

	if (RecordResult_Open_Mutual) {
		kfree(RecordResult_Open_Mutual);
		RecordResult_Open_Mutual = NULL;
	}

	if (RecordResult_Open_SelfTX) {
		kfree(RecordResult_Open_SelfTX);
		RecordResult_Open_SelfTX = NULL;
	}

	if (RecordResult_Open_SelfRX) {
		kfree(RecordResult_Open_SelfRX);
		RecordResult_Open_SelfRX = NULL;
	}

	if (RecordResult_FW_Rawdata) {
		kfree(RecordResult_FW_Rawdata);
		RecordResult_FW_Rawdata = NULL;
	}

	if (RecordResult_FW_CC) {
		kfree(RecordResult_FW_CC);
		RecordResult_FW_CC = NULL;
	}

	for (i = 0; i < sizeof(RecordResult_FW_DiffMax)/sizeof(RecordResult_FW_DiffMax[0]); i++) {
		if (RecordResult_FW_DiffMax[i]) {
			kfree(RecordResult_FW_DiffMax[i]);
			RecordResult_FW_DiffMax[i] = NULL;
		}
	}

	for (i = 0; i < sizeof(RecordResult_FW_DiffMin)/sizeof(RecordResult_FW_DiffMin[0]); i++) {
		if (RecordResult_FW_DiffMin[i]) {
			kfree(RecordResult_FW_DiffMin[i]);
			RecordResult_FW_DiffMin[i] = NULL;
		}
	}

	for (i = 0; i < sizeof(RecordResult_Flatness_Oper1MaskSum)/sizeof(RecordResult_Flatness_Oper1MaskSum[0]); i++) {
		if (RecordResult_Flatness_Oper1MaskSum[i]) {
			kfree(RecordResult_Flatness_Oper1MaskSum[i]);
			RecordResult_Flatness_Oper1MaskSum[i] = NULL;
		}
	}

	if (RawData_Short_TXRX) {
		kfree(RawData_Short_TXRX);
		RawData_Short_TXRX = NULL;
	}

	if (RawData_Short_TXTX) {
		kfree(RawData_Short_TXTX);
		RawData_Short_TXTX = NULL;
	}

	if (RawData_Short_RXRX) {
		kfree(RawData_Short_RXRX);
		RawData_Short_RXRX = NULL;
	}

	if (RawData_Open_Mutual) {
		kfree(RawData_Open_Mutual);
		RawData_Open_Mutual = NULL;
	}

	if (RawData_Open_SelfTX) {
		kfree(RawData_Open_SelfTX);
		RawData_Open_SelfTX = NULL;
	}

	if (RawData_Open_SelfRX) {
		kfree(RawData_Open_SelfRX);
		RawData_Open_SelfRX = NULL;
	}

	if (RawData_Diff) {
		kfree(RawData_Diff);
		RawData_Diff = NULL;
	}

	for (i = 0; i < sizeof(RawData_Diff_Min)/sizeof(RawData_Diff_Min[0]); i++) {
		if (RawData_Diff_Min[i]) {
			kfree(RawData_Diff_Min[i]);
			RawData_Diff_Min[i] = NULL;
		}
	}

	for (i = 0; i < sizeof(RawData_Diff_Max)/sizeof(RawData_Diff_Max[0]); i++) {
		if (RawData_Diff_Max[i]) {
			kfree(RawData_Diff_Max[i]);
			RawData_Diff_Max[i] = NULL;
		}
	}

	for (i = 0; i < sizeof(RawData_FW_Rawdata)/sizeof(RawData_FW_Rawdata[0]); i++) {
		if (RawData_FW_Rawdata[i]) {
			kfree(RawData_FW_Rawdata[i]);
			RawData_FW_Rawdata[i] = NULL;
		}
	}

	if (RawData_FW_CC) {
		kfree(RawData_FW_CC);
		RawData_FW_CC = NULL;
	}

	for (i = 0; i < sizeof(RawData_Flatness_Oper1)/sizeof(RawData_Flatness_Oper1[0]); i++) {
		if (RawData_Flatness_Oper1[i]) {
			kfree(RawData_Flatness_Oper1[i]);
			RawData_Flatness_Oper1[i] = NULL;
		}
	}

	for (i = 0; i < sizeof(RawData_Flatness_Oper1MaskSum)/sizeof(RawData_Flatness_Oper1MaskSum[0]); i++) {
		if (RawData_Flatness_Oper1MaskSum[i]) {
			kfree(RawData_Flatness_Oper1MaskSum[i]);
			RawData_Flatness_Oper1MaskSum[i] = NULL;
		}
	}

	if (RawData_FW_Rawdata_White) {
		kfree(RawData_FW_Rawdata_White);
		RawData_FW_Rawdata_White = NULL;
	}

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
}

static void nvt_print_criteria(void)
{
	NVT_LOG("++\n");

	//---Limit_Version---
	printk("Limit_Version: %d\n", ts->limit_version);

	//---PS_Config_Lmt_Short_TXRX---
	printk("PS_Config_Lmt_Short_TXRX_P:\n");
	nvt_print_data_array(PS_Config_Lmt_Short_TXRX_P, ts->x_num, ts->y_num);
	printk("PS_Config_Lmt_Short_TXRX_N:\n");
	nvt_print_data_array(PS_Config_Lmt_Short_TXRX_N, ts->x_num, ts->y_num);

	//---PS_Config_Lmt_Short_TXTX---
	printk("PS_Config_Lmt_Short_TXTX_P:\n");
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		nvt_print_data_array(PS_Config_Lmt_Short_TXTX_P, ts->x_num, ts->x_num);
	else
		nvt_print_data_array(PS_Config_Lmt_Short_TXTX_P, ts->x_num, 1);
	printk("PS_Config_Lmt_Short_TXTX_N:\n");
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		nvt_print_data_array(PS_Config_Lmt_Short_TXTX_N, ts->x_num, ts->x_num);
	else
		nvt_print_data_array(PS_Config_Lmt_Short_TXTX_N, ts->x_num, 1);

	//---PS_Config_Lmt_Short_RXRX---
	printk("PS_Config_Lmt_Short_RXRX_P:\n");
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		nvt_print_data_array(PS_Config_Lmt_Short_RXRX_P, ts->y_num, ts->y_num);
	else
		nvt_print_data_array(PS_Config_Lmt_Short_RXRX_P, 1, ts->y_num);
	printk("PS_Config_Lmt_Short_RXRX_N:\n");
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		nvt_print_data_array(PS_Config_Lmt_Short_RXRX_N, ts->y_num, ts->y_num);
	else
		nvt_print_data_array(PS_Config_Lmt_Short_RXRX_N, 1, ts->y_num);

	//---PS_Config_Lmt_Open_Mutual---
	printk("PS_Config_Lmt_Open_Mutual_P:\n");
	nvt_print_data_array(PS_Config_Lmt_Open_Mutual_P, ts->x_num, ts->y_num);
	printk("PS_Config_Lmt_Open_Mutual_N:\n");
	nvt_print_data_array(PS_Config_Lmt_Open_Mutual_N, ts->x_num, ts->y_num);

	//---PS_Config_Lmt_Open_SelfTX---
	printk("PS_Config_Lmt_Open_SelfTX_P:\n");
	nvt_print_data_array(PS_Config_Lmt_Open_SelfTX_P, ts->x_num, 1);
	printk("PS_Config_Lmt_Open_SelfTX_N:\n");
	nvt_print_data_array(PS_Config_Lmt_Open_SelfTX_N, ts->x_num, 1);

	//---PS_Config_Lmt_Open_SelfRX---
	printk("PS_Config_Lmt_Open_SelfRX_P:\n");
	nvt_print_data_array(PS_Config_Lmt_Open_SelfRX_P, 1, ts->y_num);
	printk("PS_Config_Lmt_Open_SelfRX_N:\n");
	nvt_print_data_array(PS_Config_Lmt_Open_SelfRX_N, 1, ts->y_num);

	//---PS_Config_Lmt_FW_Rawdata---
	printk("PS_Config_Lmt_FW_Rawdata_P:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_Rawdata_P, ts->x_num, ts->y_num);
	printk("PS_Config_Lmt_FW_Rawdata_N:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_Rawdata_N, ts->x_num, ts->y_num);

	//---PS_Config_Lmt_Flatness_Oper1MaskSum---
	printk("PS_Config_Lmt_F1_Flatness_Oper1MaskSum_P:\n");
	nvt_print_data_array(PS_Config_Lmt_F1_Flatness_Oper1MaskSum_P, ts->oper1masksum_x_size, ts->oper1masksum_y_size);

	printk("PS_Config_Lmt_F2_Flatness_Oper1MaskSum_P:\n");
	nvt_print_data_array(PS_Config_Lmt_F2_Flatness_Oper1MaskSum_P, ts->oper1masksum_x_size, ts->oper1masksum_y_size);

	printk("PS_Config_Lmt_F3_Flatness_Oper1MaskSum_P:\n");
	nvt_print_data_array(PS_Config_Lmt_F3_Flatness_Oper1MaskSum_P, ts->oper1masksum_x_size, ts->oper1masksum_y_size);

	printk("PS_Config_Lmt_F4_Flatness_Oper1MaskSum_P:\n");
	nvt_print_data_array(PS_Config_Lmt_F4_Flatness_Oper1MaskSum_P, ts->oper1masksum_x_size, ts->oper1masksum_y_size);

	if (ts->sensing_mode == SENSE_MODE_14) {
		printk("PS_Config_Lmt_Main_Flatness_Oper1MaskSum_P:\n");
		nvt_print_data_array(PS_Config_Lmt_Main_Flatness_Oper1MaskSum_P, ts->oper1masksum_x_size, ts->oper1masksum_y_size);
	}

	if ((ts->sensing_mode == SENSE_MODE_40) || (ts->sensing_mode == SENSE_MODE_14)) {
		//---PS_Config_Lmt_FW_CC---
		printk("PS_Config_Lmt_FW_CC_P:\n");
		nvt_print_data_array(PS_Config_Lmt_FW_CC_P, ts->x_num, ts->y_num);
		printk("PS_Config_Lmt_FW_CC_N:\n");
		nvt_print_data_array(PS_Config_Lmt_FW_CC_N, ts->x_num, ts->y_num);
	}

	//---PS_Config_Lmt_FW_Diff---
	printk("PS_Config_Lmt_FW_Diff_P:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_Diff_P, ts->x_num, ts->y_num);
	printk("PS_Config_Lmt_FW_Diff_N:\n");
	nvt_print_data_array(PS_Config_Lmt_FW_Diff_N, ts->x_num, ts->y_num);

	NVT_LOG("--\n");
}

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

static int8_t nvt_switch_FreqHopEnDis(uint8_t FreqHopEnDis)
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

static int32_t nvt_set_mp_start(void)
{
	int32_t ret = 0;
	int32_t i;
	const int32_t retry = 50;
	uint8_t buf[8] = {0};

	NVT_LOG("++\n");

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);

	for (i = 0; i < retry; i++) {
		if ((buf[1] != 0x46) && (buf[1] != 0xFA)) {
			buf[0] = EVENT_MAP_HOST_CMD;
			buf[1] = 0x46;
			buf[2] = 0x00;
			buf[3] = 0x01;
			buf[4] = 0x01;
			CTP_SPI_WRITE(ts->client, buf, 5);
		}

		usleep_range(2000, 3000);

		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0xFF;
		CTP_SPI_READ(ts->client, buf, 2);

		if (buf[1] == 0x00)
			break;
	}

	if (unlikely(i >= retry)) {
		NVT_ERR("set MP Start CMD failed, buf[1]=0x%02X\n", buf[1]);
		ret = -1;
	}

	NVT_LOG("--\n");

	return ret;
}

static int32_t nvt_set_hopping_switch(uint8_t seed)
{
	int32_t ret;
	uint8_t buf[8] = {0};
	int32_t i = 0;
	const int32_t retry = 70;

	NVT_LOG("++, seed=%d\n", seed);

	/*---set xdata index to EVENT BUF ADDR---*/
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);

	/*---set mode---*/
	if (seed) { // hopping switch seed
		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0x32;
		buf[2] = 0x01;
		buf[3] = 0x08;
		buf[4] = seed;
		CTP_SPI_WRITE(ts->client, buf, 5);
	} else { // hopping back to main seed
		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0x32;
		buf[2] = 0x00;
		buf[3] = 0x07;
		CTP_SPI_WRITE(ts->client, buf, 4);
	}

	msleep(20);

	/*---polling fw handshake---*/
	for (i = 0; i < retry; i++) {
		/*---set xdata index to EVENT BUF ADDR---*/
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE);
		/*---read fw status---*/
		buf[0] = EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE;
		buf[1] = 0x00;
		CTP_SPI_READ(ts->client, buf, 2);
		if (buf[1] == 0xAA) {
			break;
		}
		msleep(20);
	}

	if (i >= retry) {
		NVT_ERR("polling hand shake status failed, buf[1]=0x%02X\n", buf[1]);
		/* Read back 5 bytes from offset EVENT_MAP_HOST_CMD for debug check*/
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);
		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0x00;
		buf[2] = 0x00;
		buf[3] = 0x00;
		buf[4] = 0x00;
		buf[5] = 0x00;
		CTP_SPI_READ(ts->client, buf, 6);
		NVT_ERR("Read back 5 bytes from offset EVENT_MAP_HOST_CMD: 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X\n",
			 buf[1], buf[2], buf[3], buf[4], buf[5]);
		ret = -1;
		goto out;
	} else {
		buf[0] = EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE;
		buf[1] = 0xCC;
		CTP_SPI_WRITE(ts->client, buf, 2);
		ret = 0;
	}

	msleep(20);
out:

	NVT_LOG("--\n");

	return ret;
}

#define RAWDATA_FLATNESS_INFO_ITEM_NUM 16
static int32_t nvt_get_rawdata_flatness_info(int32_t *rawdata_flatness_info)
{
	int32_t ret = 0;
	uint8_t buf[64] = {0};
	int32_t i;
	int16_t *pinfo;

	NVT_LOG("++\n");

	pinfo = (int16_t *)(buf + 1);
	nvt_set_page(ts->mmap->DIFF_PIPE1_ADDR);
	buf[0] = ts->mmap->DIFF_PIPE1_ADDR & 0xFF;
	CTP_SPI_READ(ts->client, buf, RAWDATA_FLATNESS_INFO_ITEM_NUM * 2 + 1);
	if ((buf[1] + buf[2]) == 0xFF) {
		printk("rawdata flatness info from 0x%X: ", ts->mmap->DIFF_PIPE1_ADDR);
		for (i = 0; i < RAWDATA_FLATNESS_INFO_ITEM_NUM; i++) {
			if (i == 0) {
				// only keep 1st byte version info
				rawdata_flatness_info[0] = (pinfo[0] & 0xFF);
			} else {
				rawdata_flatness_info[i] = pinfo[i];
			}
			printk("%d, ", rawdata_flatness_info[i]);
		}
		printk("\n");

		ts->oper1_x_size = (uint8_t)rawdata_flatness_info[1];
		ts->oper1_y_size = (uint8_t)rawdata_flatness_info[2];
		ts->mask_size = (uint8_t)rawdata_flatness_info[3];
		ts->oper1masksum_x_size = ts->oper1_x_size - ts->mask_size + 1;
		ts->oper1masksum_y_size = ts->oper1_y_size - ts->mask_size + 1;
		NVT_LOG("oper1_x_size=%d, oper1_y_size=%d, mask_size=%d, oper1masksum_x_size=%d, oper1masksum_y_size=%d\n",
				ts->oper1_x_size, ts->oper1_y_size, ts->mask_size, ts->oper1masksum_x_size, ts->oper1masksum_y_size);
		ret = 0;
	} else {
		NVT_ERR("rawdata flatness info not support. Version=0x%02X, VerBar=0x%02X\n", buf[1], buf[2]);
		ret = -1;
	}

	NVT_LOG("--\n");

	return ret;
}

static int32_t nvt_read_rawdata_flatness_info(int32_t *rawdata_flatness_info)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	//---Enter Test Mode---
	if (nvt_clear_fw_status()) {
		NVT_ERR("clear fw status failed!\n");
		return -EAGAIN;
	}

	nvt_change_mode(TEST_MODE_1);

	if (nvt_check_fw_status()) {
		NVT_ERR("check fw status failed!\n");
		return -EAGAIN;
	}

	ret = nvt_get_rawdata_flatness_info(rawdata_flatness_info);

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);

	NVT_LOG("--\n");

	return ret;
}

static int32_t nvt_read_fw_rawdata_and_flatness(int32_t *xdata, int32_t *Rawdata_Flatness_Info, int32_t *RawData_Flatness_Oper1, int32_t *RawData_Flatness_Oper1MaskSum)
{
	uint8_t x_num = 0;
	uint8_t y_num = 0;
	uint32_t x = 0;
	uint32_t y = 0;
	int32_t iArrayIndex = 0;

	NVT_LOG("++\n");

	//---Enter Test Mode---
	if (nvt_clear_fw_status()) {
		NVT_ERR("clear fw status failed!\n");
		return -EAGAIN;
	}

	nvt_change_mode(TEST_MODE_1);

	if (nvt_check_fw_status()) {
		NVT_ERR("check fw status failed!\n");
		return -EAGAIN;
	}

	// get fw ratdata
	if (nvt_get_fw_pipe() == 0)
		nvt_read_mdata(ts->mmap->RAW_PIPE0_ADDR);
	else
		nvt_read_mdata(ts->mmap->RAW_PIPE1_ADDR);

	nvt_get_mdata(xdata, &x_num, &y_num);

	for (y = 0; y < y_num; y++) {
		for (x = 0; x < x_num; x++) {
			iArrayIndex = y * x_num + x;
			xdata[iArrayIndex] = (int16_t)xdata[iArrayIndex];
		}
	}

	// get flatness info and data
	nvt_get_rawdata_flatness_info(Rawdata_Flatness_Info);
	nvt_read_get_num_mdata(ts->mmap->DIFF_PIPE0_ADDR, RawData_Flatness_Oper1, ts->oper1_x_size * ts->oper1_y_size);
	nvt_read_get_num_mdata(ts->mmap->DIFF_PIPE1_ADDR + RAWDATA_FLATNESS_INFO_ITEM_NUM * 2, RawData_Flatness_Oper1MaskSum,
			ts->oper1masksum_x_size * ts->oper1masksum_y_size);

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);

	printk("%s:\n", __func__);
	nvt_print_data_array(xdata, ts->x_num, ts->y_num);
	printk("%s:RawData_Flatness_Oper1:\n", __func__);
	nvt_print_data_array(RawData_Flatness_Oper1, ts->oper1_x_size, ts->oper1_y_size);
	printk("%s:RawData_Flatness_Oper1MaskSum:\n", __func__);
	nvt_print_data_array(RawData_Flatness_Oper1MaskSum, ts->oper1masksum_x_size, ts->oper1masksum_y_size);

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

	NVT_LOG("++\n");

	//---Enter Test Mode---
	if (nvt_clear_fw_status()) {
		NVT_ERR("clear fw status failed!\n");
		return -EAGAIN;
	}

	nvt_change_mode(MP_MODE_CC);

	if (nvt_check_fw_status()) {
		NVT_ERR("check fw status failed!\n");
		return -EAGAIN;
	}

	if (nvt_get_fw_pipe() == 0)
		nvt_read_mdata(ts->mmap->DIFF_PIPE1_ADDR);
	else
		nvt_read_mdata(ts->mmap->DIFF_PIPE0_ADDR);

	nvt_get_mdata(xdata, &x_num, &y_num);

	for (y = 0; y < y_num; y++) {
		for (x = 0; x < x_num; x++) {
			iArrayIndex = y * x_num + x;
			xdata[iArrayIndex] = (int16_t)xdata[iArrayIndex];
		}
	}

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);

	printk("%s:\n", __func__);
	nvt_print_data_array(xdata, ts->x_num, ts->y_num);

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

static int32_t nvt_read_fw_noise(int32_t *xdata, int32_t *RawData_Diff_Max, int32_t *RawData_Diff_Min)
{
	uint8_t x_num = 0;
	uint8_t y_num = 0;
#if !TOUCH_THP_SUPPORT
	uint32_t x = 0;
	uint32_t y = 0;
	int32_t iArrayIndex = 0;
#endif /* #if !TOUCH_THP_SUPPORT */
	int32_t frame_num = 0;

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
	nvt_read_mdata(ts->mmap->DIFF_PIPE1_ADDR);
	nvt_get_mdata(RawData_Diff_Max, &x_num, &y_num);
	nvt_read_mdata(ts->mmap->DIFF_PIPE0_ADDR);
	nvt_get_mdata(RawData_Diff_Min, &x_num, &y_num);
#else /* #if TOUCH_THP_SUPPORT */
	if (nvt_get_fw_pipe() == 0)
		nvt_read_mdata(ts->mmap->DIFF_PIPE0_ADDR);
	else
		nvt_read_mdata(ts->mmap->DIFF_PIPE1_ADDR);

	nvt_get_mdata(xdata, &x_num, &y_num);

	for (y = 0; y < y_num; y++) {
		for (x = 0; x < x_num; x++) {
			iArrayIndex = y * x_num + x;
			RawData_Diff_Max[iArrayIndex] = (int8_t)((xdata[iArrayIndex] >> 8) & 0xFF);
			RawData_Diff_Min[iArrayIndex] = (int8_t)(xdata[iArrayIndex] & 0xFF);
		}
	}
#endif /* #if TOUCH_THP_SUPPORT */

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);

	printk("%s:RawData_Diff_Max:\n", __func__);
	nvt_print_data_array(RawData_Diff_Max, ts->x_num, ts->y_num);

	printk("%s:RawData_Diff_Min:\n", __func__);
	nvt_print_data_array(RawData_Diff_Min, ts->x_num, ts->y_num);

	NVT_LOG("--\n");

	return 0;
}

static void nvt_init_rawdata_array(int32_t *RawData, uint8_t x_ch, uint8_t y_ch)
{
	int32_t i = 0;
	int32_t j = 0;
	int32_t iArrayIndex = 0;

	for (j = 0; j < y_ch; j++) {
		for (i = 0; i < x_ch; i++) {
			iArrayIndex = j * x_ch + i;
			RawData[iArrayIndex] = 0;
		}
	}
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

static int32_t nvt_read_fw_open(int32_t *xdata, int32_t *RawData_Open_SelfTX, int32_t *RawData_Open_SelfRX)
{
	uint8_t x_num = 0;
	uint8_t y_num = 0;
	uint32_t x = 0;
	uint32_t y = 0;
	int32_t iArrayIndex = 0;

	NVT_LOG("++\n");

	//---Enter Test Mode---
	if (nvt_clear_fw_status()) {
		return -EAGAIN;
	}

	nvt_enable_open_test();

	if (nvt_polling_hand_shake_status()) {
		return -EAGAIN;
	}

	if (nvt_get_fw_pipe() == 0)
		nvt_read_mdata(ts->mmap->RAW_PIPE0_ADDR);
	else
		nvt_read_mdata(ts->mmap->RAW_PIPE1_ADDR);

	nvt_get_mdata(xdata, &x_num, &y_num);

	for (y = 0; y < y_num; y++) {
		for (x = 0; x < x_num; x++) {
			iArrayIndex = y * x_num + x;
			xdata[iArrayIndex] = (int16_t)xdata[iArrayIndex];
		}
	}

	nvt_read_get_num_mdata(ts->mmap->TX_SELF_RAWIIR_ADDR, RawData_Open_SelfTX, ts->x_num * 1);
	nvt_read_get_num_mdata(ts->mmap->RX_SELF_RAWIIR_ADDR, RawData_Open_SelfRX, 1 * ts->y_num);

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);

	printk("%s:RawData_Open_Mutual\n", __func__);
	nvt_print_data_array(xdata, ts->x_num, ts->y_num);

	printk("%s:RawData_Open_SelfTX\n", __func__);
	nvt_print_data_array(RawData_Open_SelfTX, ts->x_num, 1);

	printk("%s:RawData_Open_SelfRX\n", __func__);
	nvt_print_data_array(RawData_Open_SelfRX, 1, ts->y_num);

	NVT_LOG("--\n");

	return 0;
}

static int32_t nvt_read_fw_short(int32_t *xdata, int32_t *RawData_Short_TXTX, int32_t *RawData_Short_RXRX)
{
	uint8_t x_num = 0;
	uint8_t y_num = 0;
	uint32_t x = 0;
	uint32_t y = 0;
	int32_t iArrayIndex = 0;

	NVT_LOG("++\n");

	//---Enter Test Mode---
	if (nvt_clear_fw_status()) {
		return -EAGAIN;
	}

	nvt_enable_short_test();

	if (nvt_polling_hand_shake_status()) {
		return -EAGAIN;
	}

	if (nvt_get_fw_pipe() == 0)
		nvt_read_mdata(ts->mmap->RAW_PIPE0_ADDR);
	else
		nvt_read_mdata(ts->mmap->RAW_PIPE1_ADDR);

	nvt_get_mdata(xdata, &x_num, &y_num);

	for (y = 0; y < y_num; y++) {
		for (x = 0; x < x_num; x++) {
			iArrayIndex = y * x_num + x;
			xdata[iArrayIndex] = (int16_t)xdata[iArrayIndex];
		}
	}

	if (ts->mmap->TX_SHORT_RESULTS_ADDR) {
		nvt_read_get_num_mdata(ts->mmap->TX_SHORT_RESULTS_ADDR, RawData_Short_TXTX, ts->x_num * ts->x_num);
		nvt_read_get_num_mdata(ts->mmap->RX_SHORT_RESULTS_ADDR, RawData_Short_RXRX, ts->y_num * ts->y_num);
	} else {
		nvt_read_get_num_mdata(ts->mmap->TX_SELF_RAWIIR_ADDR, RawData_Short_TXTX, ts->x_num * 1);
		nvt_read_get_num_mdata(ts->mmap->RX_SELF_RAWIIR_ADDR, RawData_Short_RXRX, 1 * ts->y_num);
	}

	//---Leave Test Mode---
	nvt_change_mode(NORMAL_MODE);

	printk("%s:RawData_Short_TXRX\n", __func__);
	nvt_print_data_array(xdata, ts->x_num, ts->y_num);

	printk("%s:RawData_Short_TXTX\n", __func__);
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		nvt_print_data_array(RawData_Short_TXTX, ts->x_num, ts->x_num);
	else
		nvt_print_data_array(RawData_Short_TXTX, ts->x_num, 1);

	printk("%s:RawData_Short_RXRX\n", __func__);
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		nvt_print_data_array(RawData_Short_RXRX, ts->y_num, ts->y_num);
	else
		nvt_print_data_array(RawData_Short_RXRX, 1, ts->y_num);

	NVT_LOG("--\n");

	return 0;
}

/*******************************************************
Description:
	Novatek touchscreen raw data test for each single point function.

return:
	Executive outcomes. 0---passed. negative---failed.
*******************************************************/
static int32_t RawDataTest_SinglePoint_Sub(int32_t *rawdata, uint8_t *RecordResult, uint8_t x_ch, uint8_t y_ch, int32_t *Rawdata_Limit_Postive, int32_t *Rawdata_Limit_Negative)
{
	int32_t i = 0;
	int32_t j = 0;
	int32_t iArrayIndex = 0;
	bool isPass = true;

	for (j = 0; j < y_ch; j++) {
		for (i = 0; i < x_ch; i++) {
			iArrayIndex = j * x_ch + i;

			RecordResult[iArrayIndex] = 0x00; // default value for PASS

			if (Rawdata_Limit_Postive) {
				if(rawdata[iArrayIndex] > Rawdata_Limit_Postive[iArrayIndex])
					RecordResult[iArrayIndex] |= 0x01;
			}

			if (Rawdata_Limit_Negative) {
				if(rawdata[iArrayIndex] < Rawdata_Limit_Negative[iArrayIndex])
					RecordResult[iArrayIndex] |= 0x02;
			}
		}
	}

	//---Check RecordResult---
	for (j = 0; j < y_ch; j++) {
		for (i = 0; i < x_ch; i++) {
			if (RecordResult[j * x_ch + i] != 0) {
				isPass = false;
				break;
			}
		}
	}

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
static void print_selftest_result(struct seq_file *m, int32_t TestResult, uint8_t RecordResult[], int32_t rawdata[], uint8_t x_len, uint8_t y_len)
{
	int32_t i = 0;
	int32_t j = 0;
	int32_t iArrayIndex = 0;

	switch (TestResult) {
		case 0xDCDCDCDC:
			nvt_mp_seq_printf(m, " DATA COLLECT.\n");
			goto print_test_data;
			break;
		case 0:
			nvt_mp_seq_printf(m, " PASS.\n");
			goto print_test_data;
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
print_test_data:
			nvt_mp_seq_printf(m, "ReadData:\n");
			for (i = 0; i < y_len; i++) {
				for (j = 0; j < x_len; j++) {
					iArrayIndex = i * x_len + j;
					seq_printf(m, "%6d,", rawdata[iArrayIndex]);
				}
				if (!nvt_mp_test_result_printed)
					nvt_print_data_log_in_one_line(rawdata + i * x_len, x_len);
				nvt_mp_seq_printf(m, "\n");
			}
			break;
	}
	nvt_mp_seq_printf(m, "\n");
}

static void nvt_print_selftest_result(int32_t TestResult, uint8_t RecordResult[], int32_t rawdata[], uint8_t x_len, uint8_t y_len)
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
	int32_t i;

	NVT_LOG("++\n");

	if ((TestResult_Short == 0) && (TestResult_Open == 0) &&
		(TestResult_FW_Rawdata == 0) && (TestResult_FW_CC == 0) &&
		(TestResult_Noise == 0) && (TestResult_Rawdata_Flatness == 0)) {
		nvt_mp_seq_printf(m, "Selftest PASS.\n\n");
	} else {
		nvt_mp_seq_printf(m, "Selftest FAIL!\n\n");
	}

	nvt_mp_seq_printf(m, "FW Version: %d, NVT PID: 0x%04X, Limit Version: %d\n\n", fw_ver, nvt_pid, ts->limit_version);

	nvt_mp_seq_printf(m, "Short Test");
	if (TestResult_Short == 0)
		nvt_mp_seq_printf(m, " PASS.\n");
	else if (TestResult_Short == 1)
		nvt_mp_seq_printf(m, " ERROR! Read Data FAIL!\n");
	else
		nvt_mp_seq_printf(m, " FAIL!\n");
	nvt_mp_seq_printf(m, "Short TXRX");
	print_selftest_result(m, TestResult_Short_TXRX, RecordResult_Short_TXRX, RawData_Short_TXRX, ts->x_num, ts->y_num);
	nvt_mp_seq_printf(m, "Short TXTX");
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		print_selftest_result(m, TestResult_Short_TXTX, RecordResult_Short_TXTX, RawData_Short_TXTX, ts->x_num, ts->x_num);
	else
		print_selftest_result(m, TestResult_Short_TXTX, RecordResult_Short_TXTX, RawData_Short_TXTX, ts->x_num, 1);
	nvt_mp_seq_printf(m, "Short RXRX");
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		print_selftest_result(m, TestResult_Short_RXRX, RecordResult_Short_RXRX, RawData_Short_RXRX, ts->y_num, ts->y_num);
	else
		print_selftest_result(m, TestResult_Short_RXRX, RecordResult_Short_RXRX, RawData_Short_RXRX, 1, ts->y_num);

	nvt_mp_seq_printf(m, "Open Test");
	if (TestResult_Open == 0)
		nvt_mp_seq_printf(m, " PASS.\n");
	else if (TestResult_Open == 1)
		nvt_mp_seq_printf(m, " ERROR! Read Data FAIL!\n");
	else
		nvt_mp_seq_printf(m, " FAIL!\n");
	nvt_mp_seq_printf(m, "Open Mutual");
	print_selftest_result(m, TestResult_Open_Mutual, RecordResult_Open_Mutual, RawData_Open_Mutual, ts->x_num, ts->y_num);
	nvt_mp_seq_printf(m, "Open SelfTX");
	print_selftest_result(m, TestResult_Open_SelfTX, RecordResult_Open_SelfTX, RawData_Open_SelfTX, ts->x_num, 1);
	nvt_mp_seq_printf(m, "Open SelfRX");
	print_selftest_result(m, TestResult_Open_SelfRX, RecordResult_Open_SelfRX, RawData_Open_SelfRX, 1, ts->y_num);

	nvt_mp_seq_printf(m, "FW Rawdata Test");
	if (TestResult_FW_Rawdata == 0)
		nvt_mp_seq_printf(m, " PASS.\n");
	else if (TestResult_FW_Rawdata == 1)
		nvt_mp_seq_printf(m, " ERROR! Read Data FAIL!\n");
	else
		nvt_mp_seq_printf(m, " FAIL!\n");
	for (i = 1; i <= 4; i++) {
		if ((i == 1) && ((ts->sensing_mode == SENSE_MODE_40) || (ts->sensing_mode == SENSE_MODE_04))) {
			nvt_mp_seq_printf(m, "F%d FW Rawdata Test", i);
			print_selftest_result(m, TestResult_FW_Rawdata, RecordResult_FW_Rawdata, RawData_FW_Rawdata[i-1], ts->x_num, ts->y_num);
		} else {
			nvt_mp_seq_printf(m, "F%d FW Rawdata", i);
			print_selftest_result(m, 0xDCDCDCDC, RecordResult_FW_Rawdata, RawData_FW_Rawdata[i-1], ts->x_num, ts->y_num);
		}
	}
	if (ts->sensing_mode == SENSE_MODE_14) {
		nvt_mp_seq_printf(m, "Main FW Rawdata Test");
		print_selftest_result(m, TestResult_FW_Rawdata, RecordResult_FW_Rawdata, RawData_FW_Rawdata[4], ts->x_num, ts->y_num);
	}
	nvt_mp_seq_printf(m, "Rawdata Flatness Test");
	if (TestResult_Rawdata_Flatness == 0)
		nvt_mp_seq_printf(m, " PASS.\n");
	else if (TestResult_Rawdata_Flatness == 1)
		nvt_mp_seq_printf(m, " ERROR! Read Data FAIL!\n");
	else
		nvt_mp_seq_printf(m, " FAIL!\n");
	for (i = 1; i <= 4; i++) {
		nvt_mp_seq_printf(m, "F%d Rawdata Flatness Test", i);
		print_selftest_result(m, TestResult_Flatness_Oper1MaskSum[i-1], RecordResult_Flatness_Oper1MaskSum[i-1], RawData_Flatness_Oper1MaskSum[i-1], ts->oper1masksum_x_size, ts->oper1masksum_y_size);
		nvt_mp_seq_printf(m, "F%d Rawdata Flatness Info", i);
		print_selftest_result(m, 0xDCDCDCDC, NULL, Rawdata_Flatness_Info[i-1], RAWDATA_FLATNESS_INFO_ITEM_NUM, 1);
		nvt_mp_seq_printf(m, "F%d Rawdata Flatness Oper1", i);
		print_selftest_result(m, 0xDCDCDCDC, NULL, RawData_Flatness_Oper1[i-1], ts->oper1_x_size, ts->oper1_y_size);
	}
	if (ts->sensing_mode == SENSE_MODE_14) {
		nvt_mp_seq_printf(m, "Main Rawdata Flatness Test");
		print_selftest_result(m, TestResult_Flatness_Oper1MaskSum[4], RecordResult_Flatness_Oper1MaskSum[4], RawData_Flatness_Oper1MaskSum[4], ts->oper1masksum_x_size, ts->oper1masksum_y_size);
		nvt_mp_seq_printf(m, "Main Rawdata Flatness Info");
		print_selftest_result(m, 0xDCDCDCDC, NULL, Rawdata_Flatness_Info[4], RAWDATA_FLATNESS_INFO_ITEM_NUM, 1);
		nvt_mp_seq_printf(m, "Main Rawdata Flatness Oper1");
		print_selftest_result(m, 0xDCDCDCDC, NULL, RawData_Flatness_Oper1[4], ts->oper1_x_size, ts->oper1_y_size);
	}

	if ((ts->sensing_mode == SENSE_MODE_40) || (ts->sensing_mode == SENSE_MODE_14)) {
		nvt_mp_seq_printf(m, "FW CC Test");
		print_selftest_result(m, TestResult_FW_CC, RecordResult_FW_CC, RawData_FW_CC, ts->x_num, ts->y_num);
	}

	nvt_mp_seq_printf(m, "Noise Test");
	if (TestResult_Noise == 0)
		nvt_mp_seq_printf(m, " PASS.\n");
	else if (TestResult_Noise == 1)
		nvt_mp_seq_printf(m, " ERROR! Read Data FAIL!\n");
	else
		nvt_mp_seq_printf(m, " FAIL!\n");
	for (i = 1; i <= 4; i++) {
		nvt_mp_seq_printf(m, "F%d FW Diff Max", i);
		print_selftest_result(m, TestResult_FW_DiffMax[i-1], RecordResult_FW_DiffMax[i-1], RawData_Diff_Max[i-1], ts->x_num, ts->y_num);
		nvt_mp_seq_printf(m, "F%d FW Diff Min", i);
		print_selftest_result(m, TestResult_FW_DiffMin[i-1], RecordResult_FW_DiffMin[i-1], RawData_Diff_Min[i-1], ts->x_num, ts->y_num);
	}
	if (ts->sensing_mode == SENSE_MODE_14) {
		nvt_mp_seq_printf(m, "Main FW Diff Max");
		print_selftest_result(m, TestResult_FW_DiffMax[4], RecordResult_FW_DiffMax[4], RawData_Diff_Max[4], ts->x_num, ts->y_num);
		nvt_mp_seq_printf(m, "Main FW Diff Min");
		print_selftest_result(m, TestResult_FW_DiffMin[4], RecordResult_FW_DiffMin[4], RawData_Diff_Min[4], ts->x_num, ts->y_num);
	}

	if (!nvt_mp_test_result_printed) {
		nvt_init_rawdata_array(RawData_FW_Rawdata_White, ts->x_num, ts->y_num);
	}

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

	nvt_mp_seq_printf(m, "Selftest FAIL!\n\n");
	nvt_mp_seq_printf(m, "FW Version: %d, NVT PID: 0x%04X, Limit Version: %d\n\n", fw_ver, nvt_pid, ts->limit_version);

	if (!nvt_mp_test_result_printed) {
		nvt_init_rawdata_array(RawData_FW_Rawdata_White, ts->x_num, ts->y_num);
	}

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
	uint32_t i;

	TestResult_Short = 0;
	TestResult_Short_TXRX = 0;
	TestResult_Short_TXTX = 0;
	TestResult_Short_RXRX = 0;
	TestResult_Open = 0;
	TestResult_Open_Mutual = 0;
	TestResult_Open_SelfTX = 0;
	TestResult_Open_SelfRX = 0;
	TestResult_FW_Rawdata = 0;
	TestResult_FW_CC = 0;
	TestResult_Rawdata_Flatness = 0;
	for (i = 0; i < sizeof(TestResult_Flatness_Oper1MaskSum)/sizeof(TestResult_Flatness_Oper1MaskSum[0]); i++) {
		TestResult_Flatness_Oper1MaskSum[i] = 0;
	}
	ts->oper1_x_size = 0;
	ts->oper1_y_size = 0;
	ts->mask_size = 0;
	ts->oper1masksum_x_size = 0;
	ts->oper1masksum_y_size = 0;

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++\n");

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

	if (TestResult_Noise == 1) {
		NVT_ERR("TestResult_Noise = %d!\n", TestResult_Noise);
		goto failed_out;
	}

	ts->ts_selftest_process = true;
#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	//---Download MP FW---
	if (nvt_update_firmware(MP_UPDATE_FIRMWARE_NAME, false) < 0) {
		NVT_ERR("update mp firmware failed!\n");
		goto failed_out;
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto failed_out;
	}

	if (nvt_get_fw_info()) {
		NVT_ERR("get fw info failed!\n");
		goto failed_out;
	}

	fw_ver = ts->fw_ver;
	nvt_pid = ts->nvt_pid;

	if (nvt_set_mp_start() < 0) {
		NVT_ERR("set mp start failed!\n");
		goto failed_out;
	}

	// to get flatness matrix dimension
	if (nvt_read_rawdata_flatness_info(Rawdata_Flatness_Info[0])) {
		NVT_ERR("read rawdata flatness info failed!\n");
		goto failed_out;
	}

	if (nvt_load_mp_setting_criteria_from_csv() < 0) {
		NVT_LOG("Fail load criteria from csv file, use default setting\n");
		//---Print Test Criteria---
		nvt_print_criteria();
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

	for (i = 1; i <= 4; i++) { // F1 ~ F4
		if (nvt_set_hopping_switch(i) < 0) {
			NVT_ERR("set hopping switch %u failed!\n", i);
			goto failed_out;
		}

		//---FW Rawdata Test, Rawdata Flatness Test---
		if (nvt_read_fw_rawdata_and_flatness(RawData_FW_Rawdata[i-1], Rawdata_Flatness_Info[i-1], RawData_Flatness_Oper1[i-1], RawData_Flatness_Oper1MaskSum[i-1]) != 0) {
			TestResult_FW_Rawdata = 1;
			TestResult_Rawdata_Flatness = 1;
			TestResult_Flatness_Oper1MaskSum[i-1] = 1;
			goto failed_out;
		} else {
			if (i == 1) {
				if ((ts->sensing_mode == SENSE_MODE_40) || (ts->sensing_mode == SENSE_MODE_04)) {
					TestResult_FW_Rawdata = RawDataTest_SinglePoint_Sub(RawData_FW_Rawdata[i-1], RecordResult_FW_Rawdata, ts->x_num, ts->y_num,
														PS_Config_Lmt_FW_Rawdata_P, PS_Config_Lmt_FW_Rawdata_N);
				}
				TestResult_Flatness_Oper1MaskSum[i-1] = RawDataTest_SinglePoint_Sub(RawData_Flatness_Oper1MaskSum[i-1], RecordResult_Flatness_Oper1MaskSum[i-1],
													ts->oper1masksum_x_size, ts->oper1masksum_y_size, PS_Config_Lmt_F1_Flatness_Oper1MaskSum_P, NULL);
			} else if (i == 2) {
				TestResult_Flatness_Oper1MaskSum[i-1] = RawDataTest_SinglePoint_Sub(RawData_Flatness_Oper1MaskSum[i-1], RecordResult_Flatness_Oper1MaskSum[i-1],
													ts->oper1masksum_x_size, ts->oper1masksum_y_size, PS_Config_Lmt_F2_Flatness_Oper1MaskSum_P, NULL);
			} else if (i == 3) {
				TestResult_Flatness_Oper1MaskSum[i-1] = RawDataTest_SinglePoint_Sub(RawData_Flatness_Oper1MaskSum[i-1], RecordResult_Flatness_Oper1MaskSum[i-1],
													ts->oper1masksum_x_size, ts->oper1masksum_y_size, PS_Config_Lmt_F3_Flatness_Oper1MaskSum_P, NULL);
			} else if (i == 4) {
				TestResult_Flatness_Oper1MaskSum[i-1] = RawDataTest_SinglePoint_Sub(RawData_Flatness_Oper1MaskSum[i-1], RecordResult_Flatness_Oper1MaskSum[i-1],
													ts->oper1masksum_x_size, ts->oper1masksum_y_size, PS_Config_Lmt_F4_Flatness_Oper1MaskSum_P, NULL);
			}
		}

	}

	if (nvt_set_hopping_switch(0) < 0) {
		NVT_ERR("restore hopping seed failed!\n");
		goto failed_out;
	}

	if (ts->sensing_mode == SENSE_MODE_14) {
		//---Main FW Rawdata Test---
		if (nvt_read_fw_rawdata_and_flatness(RawData_FW_Rawdata[4], Rawdata_Flatness_Info[4], RawData_Flatness_Oper1[4], RawData_Flatness_Oper1MaskSum[4]) != 0) {
			TestResult_FW_Rawdata = 1;
			TestResult_Rawdata_Flatness = 1;
			TestResult_Flatness_Oper1MaskSum[4] = 1;
			goto failed_out;
		} else {
			TestResult_FW_Rawdata = RawDataTest_SinglePoint_Sub(RawData_FW_Rawdata[4], RecordResult_FW_Rawdata, ts->x_num, ts->y_num,
													PS_Config_Lmt_FW_Rawdata_P, PS_Config_Lmt_FW_Rawdata_N);
			TestResult_Flatness_Oper1MaskSum[4] = RawDataTest_SinglePoint_Sub(RawData_Flatness_Oper1MaskSum[4], RecordResult_Flatness_Oper1MaskSum[4],
												ts->oper1masksum_x_size, ts->oper1masksum_y_size, PS_Config_Lmt_Main_Flatness_Oper1MaskSum_P, NULL);
		}

		if ((TestResult_Flatness_Oper1MaskSum[0] == -1) || (TestResult_Flatness_Oper1MaskSum[1] == -1) || (TestResult_Flatness_Oper1MaskSum[2] == -1) ||
				(TestResult_Flatness_Oper1MaskSum[3] == -1) || (TestResult_Flatness_Oper1MaskSum[4] == -1))
			TestResult_Rawdata_Flatness = -1;
		else
			TestResult_Rawdata_Flatness = 0;
	} else {
		if ((TestResult_Flatness_Oper1MaskSum[0] == -1) || (TestResult_Flatness_Oper1MaskSum[1] == -1) || (TestResult_Flatness_Oper1MaskSum[2] == -1) ||
				(TestResult_Flatness_Oper1MaskSum[3] == -1))
			TestResult_Rawdata_Flatness = -1;
		else
			TestResult_Rawdata_Flatness = 0;
	}

	if ((ts->sensing_mode == SENSE_MODE_40) || (ts->sensing_mode == SENSE_MODE_14)) {
		//---CC Test---
		if (nvt_read_CC(RawData_FW_CC) != 0) {
			TestResult_FW_CC = 1;
			goto failed_out;
		} else {
			TestResult_FW_CC = RawDataTest_SinglePoint_Sub(RawData_FW_CC, RecordResult_FW_CC, ts->x_num, ts->y_num,
												PS_Config_Lmt_FW_CC_P, PS_Config_Lmt_FW_CC_N);
		}
	}

	//--Short Test---
	if (nvt_read_fw_short(RawData_Short_TXRX, RawData_Short_TXTX, RawData_Short_RXRX) != 0) {
		TestResult_Short = 1; // 1:ERROR
		TestResult_Short_TXRX = 1;
		TestResult_Short_TXTX = 1;
		TestResult_Short_RXRX = 1;
		goto failed_out;
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Short_TXRX = RawDataTest_SinglePoint_Sub(RawData_Short_TXRX, RecordResult_Short_TXRX, ts->x_num, ts->y_num,
										PS_Config_Lmt_Short_TXRX_P, PS_Config_Lmt_Short_TXRX_N);

		if (ts->mmap->TX_SHORT_RESULTS_ADDR)
			TestResult_Short_TXTX = RawDataTest_SinglePoint_Sub(RawData_Short_TXTX, RecordResult_Short_TXTX, ts->x_num, ts->x_num,
											PS_Config_Lmt_Short_TXTX_P, PS_Config_Lmt_Short_TXTX_N);
		else
			TestResult_Short_TXTX = RawDataTest_SinglePoint_Sub(RawData_Short_TXTX, RecordResult_Short_TXTX, ts->x_num, 1,
											PS_Config_Lmt_Short_TXTX_P, PS_Config_Lmt_Short_TXTX_N);

		if (ts->mmap->TX_SHORT_RESULTS_ADDR)
			TestResult_Short_RXRX = RawDataTest_SinglePoint_Sub(RawData_Short_RXRX, RecordResult_Short_RXRX, ts->y_num, ts->y_num,
											PS_Config_Lmt_Short_RXRX_P, PS_Config_Lmt_Short_RXRX_N);
		else
			TestResult_Short_RXRX = RawDataTest_SinglePoint_Sub(RawData_Short_RXRX, RecordResult_Short_RXRX, 1, ts->y_num,
											PS_Config_Lmt_Short_RXRX_P, PS_Config_Lmt_Short_RXRX_N);

		if ((TestResult_Short_TXRX == -1) || (TestResult_Short_TXTX == -1) || (TestResult_Short_RXRX == -1))
			TestResult_Short = -1;
		else
			TestResult_Short = 0;
	}

	//---Open Test---
	if (nvt_read_fw_open(RawData_Open_Mutual, RawData_Open_SelfTX, RawData_Open_SelfRX) != 0) {
		TestResult_Open = 1;    // 1:ERROR
		TestResult_Open_Mutual = 1;
		TestResult_Open_SelfTX = 1;
		TestResult_Open_SelfRX = 1;
		goto failed_out;
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Open_Mutual = RawDataTest_SinglePoint_Sub(RawData_Open_Mutual, RecordResult_Open_Mutual, ts->x_num, ts->y_num,
											PS_Config_Lmt_Open_Mutual_P, PS_Config_Lmt_Open_Mutual_N);

		TestResult_Open_SelfTX = RawDataTest_SinglePoint_Sub(RawData_Open_SelfTX, RecordResult_Open_SelfTX, ts->x_num, 1,
											PS_Config_Lmt_Open_SelfTX_P, PS_Config_Lmt_Open_SelfTX_N);

		TestResult_Open_SelfRX = RawDataTest_SinglePoint_Sub(RawData_Open_SelfRX, RecordResult_Open_SelfRX, 1, ts->y_num,
											PS_Config_Lmt_Open_SelfRX_P, PS_Config_Lmt_Open_SelfRX_N);

		if ((TestResult_Open_Mutual == -1) || (TestResult_Open_SelfTX == -1) || (TestResult_Open_SelfRX == -1))
			TestResult_Open = -1;
		else
			TestResult_Open = 0;
	}

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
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

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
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

static int32_t c_show_selftest_white_prepare(struct seq_file *m, void *v)
{
	NVT_LOG("++\n");

	nvt_mp_seq_printf(m, "Selftest White Prepare Done.\n\n");
	nvt_mp_test_result_printed = 1;

	NVT_LOG("--\n");
	return 0;
}

const struct seq_operations nvt_selftest_white_prepare_seq_ops = {
	.start  = c_start,
	.next   = c_next,
	.stop   = c_stop,
	.show   = c_show_selftest_white_prepare
};

static int32_t c_show_selftest_white_prepare_fail(struct seq_file *m, void *v)
{
	NVT_LOG("++\n");

	nvt_mp_seq_printf(m, "Selftest White Prepare FAIL!\n\n");
	nvt_mp_seq_printf(m, "FW Version: %d, NVT PID: 0x%04X, Limit Version: %d\n\n", fw_ver, nvt_pid, ts->limit_version);
	nvt_mp_test_result_printed = 1;

	NVT_LOG("--\n");
	return 0;
}

const struct seq_operations nvt_selftest_white_prepare_fail_seq_ops = {
	.start  = c_start,
	.next   = c_next,
	.stop   = c_stop,
	.show   = c_show_selftest_white_prepare_fail
};

static int32_t nvt_selftest_white_prepare_open(struct inode *inode, struct file *file)
{
	uint32_t i;

	TestResult_Noise = 0;
	for (i = 0; i < sizeof(TestResult_FW_DiffMax)/sizeof(TestResult_FW_DiffMax[0]); i++) {
		TestResult_FW_DiffMax[i] = 0;
	}
	for (i = 0; i < sizeof(TestResult_FW_DiffMin)/sizeof(TestResult_FW_DiffMin[0]); i++) {
		TestResult_FW_DiffMin[i] = 0;
	}
	ts->oper1_x_size = 0;
	ts->oper1_y_size = 0;
	ts->mask_size = 0;
	ts->oper1masksum_x_size = 0;
	ts->oper1masksum_y_size = 0;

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
	if (nvt_update_firmware(MP_UPDATE_FIRMWARE_NAME, false) < 0) {
		NVT_ERR("update mp firmware failed!\n");
		goto failed_out;
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto failed_out;
	}

	if (nvt_get_fw_info()) {
		NVT_ERR("get fw info failed!\n");
		goto failed_out;
	}

	fw_ver = ts->fw_ver;
	nvt_pid = ts->nvt_pid;

	if (nvt_set_mp_start() < 0) {
		NVT_ERR("set mp start failed!\n");
		goto failed_out;
	}

	// to get flatness matrix dimension
	if (nvt_read_rawdata_flatness_info(Rawdata_Flatness_Info[0])) {
		NVT_ERR("read rawdata flatness info failed!\n");
		goto failed_out;
	}

	if (nvt_load_mp_setting_criteria_from_csv() < 0) {
		NVT_LOG("Fail load criteria from csv file, use default setting\n");
		//---Print Test Criteria---
		nvt_print_criteria();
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

	for (i = 1; i <= 4; i++) { // F1 ~ F4
		if (nvt_set_hopping_switch(i) < 0) {
			NVT_ERR("set hopping switch %d failed!\n", i);
			goto failed_out;
		}

		if ((i == 1) && ((ts->sensing_mode == SENSE_MODE_40) || (ts->sensing_mode == SENSE_MODE_04))) {
			//---Get F1 FW Rawdata and Flatness---
			if (nvt_read_fw_rawdata_and_flatness(RawData_FW_Rawdata_White, Rawdata_Flatness_Info[i-1], RawData_Flatness_Oper1[i-1], RawData_Flatness_Oper1MaskSum[i-1]) != 0) {
				goto failed_out;
			}
		}

		//---Noise Test---
		if (nvt_read_fw_noise(RawData_Diff, RawData_Diff_Max[i-1], RawData_Diff_Min[i-1]) != 0) {
			TestResult_Noise = 1;	// 1: ERROR
			TestResult_FW_DiffMax[i-1] = 1;
			TestResult_FW_DiffMin[i-1] = 1;
			goto failed_out;
		} else {
			TestResult_FW_DiffMax[i-1] = RawDataTest_SinglePoint_Sub(RawData_Diff_Max[i-1], RecordResult_FW_DiffMax[i-1], ts->x_num, ts->y_num,
												PS_Config_Lmt_FW_Diff_P, PS_Config_Lmt_FW_Diff_N);
			TestResult_FW_DiffMin[i-1] = RawDataTest_SinglePoint_Sub(RawData_Diff_Min[i-1], RecordResult_FW_DiffMin[i-1], ts->x_num, ts->y_num,
												PS_Config_Lmt_FW_Diff_P, PS_Config_Lmt_FW_Diff_N);
		}
	}

	if (nvt_set_hopping_switch(0) < 0) {
		NVT_ERR("restore hopping seed failed!\n");
		goto failed_out;
	}

	if (ts->sensing_mode == SENSE_MODE_14) {
		//---Get Main FW Rawdata and Flatness---
		if (nvt_read_fw_rawdata_and_flatness(RawData_FW_Rawdata_White, Rawdata_Flatness_Info[4], RawData_Flatness_Oper1[4], RawData_Flatness_Oper1MaskSum[4]) != 0) {
			goto failed_out;
		}
	}

	//---Noise Test---
	if (ts->sensing_mode == SENSE_MODE_14) {
		if (nvt_read_fw_noise(RawData_Diff, RawData_Diff_Max[4], RawData_Diff_Min[4]) != 0) {
			TestResult_Noise = 1;	// 1: ERROR
			TestResult_FW_DiffMax[4] = 1;
			TestResult_FW_DiffMin[4] = 1;
			goto failed_out;
		} else {
			TestResult_FW_DiffMax[4] = RawDataTest_SinglePoint_Sub(RawData_Diff_Max[4], RecordResult_FW_DiffMax[4], ts->x_num, ts->y_num,
												PS_Config_Lmt_FW_Diff_P, PS_Config_Lmt_FW_Diff_N);
			TestResult_FW_DiffMin[4] = RawDataTest_SinglePoint_Sub(RawData_Diff_Min[4], RecordResult_FW_DiffMin[4], ts->x_num, ts->y_num,
												PS_Config_Lmt_FW_Diff_P, PS_Config_Lmt_FW_Diff_N);
		}

		if ((TestResult_FW_DiffMax[0] == -1) || (TestResult_FW_DiffMin[0] == -1) || (TestResult_FW_DiffMax[1] == -1) || (TestResult_FW_DiffMin[1] == -1) ||
			(TestResult_FW_DiffMax[2] == -1) || (TestResult_FW_DiffMin[2] == -1) || (TestResult_FW_DiffMax[3] == -1) || (TestResult_FW_DiffMin[3] == -1) ||
			(TestResult_FW_DiffMax[4] == -1) || (TestResult_FW_DiffMin[4] == -1))
			TestResult_Noise = -1;
		else
			TestResult_Noise = 0;
	} else {
		if ((TestResult_FW_DiffMax[0] == -1) || (TestResult_FW_DiffMin[0] == -1) || (TestResult_FW_DiffMax[1] == -1) || (TestResult_FW_DiffMin[1] == -1) ||
			(TestResult_FW_DiffMax[2] == -1) || (TestResult_FW_DiffMin[2] == -1) || (TestResult_FW_DiffMax[3] == -1) || (TestResult_FW_DiffMin[3] == -1))
			TestResult_Noise = -1;
		else
			TestResult_Noise = 0;
	}

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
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
	return seq_open(file, &nvt_selftest_white_prepare_seq_ops);

failed_out:
	nvt_read_fw_history_all();

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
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
	return seq_open(file, &nvt_selftest_white_prepare_fail_seq_ops);
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_selftest_white_prepare_fops = {
	.proc_open = nvt_selftest_white_prepare_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = seq_release,
};
#else
static const struct file_operations nvt_selftest_white_prepare_fops = {
	.owner = THIS_MODULE,
	.open = nvt_selftest_white_prepare_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = seq_release,
};
#endif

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

static int32_t parse_mp_setting_criteria_item(char **ptr, const char *name, int32_t *item_value) {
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

static int32_t __maybe_unused parse_mp_setting_ain_array(char **ptr, const char *name,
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

static int32_t parse_mp_criteria_item_array(char **ptr, const char *name,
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
			//printk("%5d, ", item_array[i * tx->x_num + j]);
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
	const struct firmware *f_file = NULL;
	uint8_t lockdown_type = 0;

	NVT_LOG("++\n");

	if (ts->lkdown_readed && ts->lockdown_info[7] == 0x11)
		lockdown_type = 1;

	snprintf(mpcriteria, sizeof(mpcriteria), "%s_%04X_%d.csv", MP_LIMIT_CSV_FILE, ts->nvt_pid, lockdown_type);
	NVT_LOG("Parse mp criteria for file %s (lockdown[7]=0x%02x)\n", mpcriteria, ts->lockdown_info[7]);

	ret = request_firmware(&f_file, mpcriteria, &ts->client->dev);
	if (ret) {
		NVT_ERR("open %s failed, ret=%d\n", mpcriteria, ret);
		ret = -1;
		return ret;
	}

	fbufp = (char *)vmalloc(f_file->size + 2);
	if (!fbufp) {
		NVT_ERR("vmalloc %zu bytes failed.\n", f_file->size);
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
			case TYPE_ITEM:
				if (parse_mp_setting_criteria_item(&ptr, mp_criteria_item_table[item].name,
							(int32_t *) mp_criteria_item_table[item].data) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;

			case TYPE_ARRAY:
				if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
							mp_criteria_item_table[item].data,
							ts->x_num, ts->y_num) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;

			case TYPE_ARRAY_TX:
				if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
							mp_criteria_item_table[item].data,
							ts->x_num, 1) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;

			case TYPE_ARRAY_RX:
				if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
							mp_criteria_item_table[item].data,
							1, ts->y_num) < 0) {
					ret = -1;
					goto exit_free;
				}
				break;

			case TYPE_ARRAY_SHORT_TX:
				if (ts->mmap->TX_SHORT_RESULTS_ADDR) {
					if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
								mp_criteria_item_table[item].data,
								ts->x_num, ts->x_num) < 0) {
						ret = -1;
						goto exit_free;
					}
				} else {
					if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
								mp_criteria_item_table[item].data,
								ts->x_num, 1) < 0) {
						ret = -1;
						goto exit_free;
					}
				}
				break;

			case TYPE_ARRAY_SHORT_RX:
				if (ts->mmap->TX_SHORT_RESULTS_ADDR) {
					if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
								mp_criteria_item_table[item].data,
								ts->y_num, ts->y_num) < 0) {
						ret = -1;
						goto exit_free;
					}
				} else {
					if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
								mp_criteria_item_table[item].data,
								1, ts->y_num) < 0) {
						ret = -1;
						goto exit_free;
					}
				}
				break;

			case TYPE_ARRAY_FLATNESS:
				if (!ts->oper1masksum_x_size || !ts->oper1masksum_y_size) {
					NVT_ERR("invalid flatness dimensions: %u x %u\n",
						ts->oper1masksum_x_size, ts->oper1masksum_y_size);
					ret = -1;
					goto exit_free;
				}
				if (parse_mp_criteria_item_array(&ptr, mp_criteria_item_table[item].name,
							mp_criteria_item_table[item].data,
							ts->oper1masksum_x_size, ts->oper1masksum_y_size) < 0) {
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
			ts->limit_version = Limit_Version;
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

int32_t nvt_get_mp_limit_version_from_csv(void) {
	int32_t ret = 0;
	unsigned char mpcriteria[64] = {0};
	char *fbufp = NULL; // buffer for content of file
	char *ptr = NULL;
	const struct firmware *f_file = NULL;
	uint8_t lockdown_type = 0;

	NVT_LOG("++\n");

	if (ts->lkdown_readed && ts->lockdown_info[7] == 0x11)
		lockdown_type = 1;

	snprintf(mpcriteria, sizeof(mpcriteria), "%s_%04X_%d.csv", MP_LIMIT_CSV_FILE, ts->nvt_pid, lockdown_type);
	NVT_LOG("Parse mp criteria for file %s (lockdown[7]=0x%02x)\n", mpcriteria, ts->lockdown_info[7]);

	ret = request_firmware(&f_file, mpcriteria, &ts->client->dev);
	if (ret) {
		NVT_ERR("open %s failed, ret=%d\n", mpcriteria, ret);
		ret = -1;
		return ret;
	}

	fbufp = (char *)vmalloc(f_file->size + 2);
	if (!fbufp) {
		NVT_ERR("vmalloc %zu bytes failed.\n", f_file->size);
		ret = -2;
		goto exit_free;
	} else {
		memset(fbufp, 0, f_file->size + 2);
	}

	memcpy(fbufp, f_file->data, f_file->size);

	fbufp[f_file->size] = '\0';
	fbufp[f_file->size + 1] = '\n';
	ptr = fbufp;

	if (parse_mp_setting_criteria_item(&ptr, "Limit_Version:", (int32_t *) &Limit_Version) < 0) {
		ret = -1;
		goto exit_free;
	} else {
		ts->limit_version = Limit_Version;
		NVT_LOG("limit_version = %d\n", ts->limit_version);
		ret = 0;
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
	int32_t TestResult_Short_TXRX = 0;
	int32_t TestResult_Short_TXTX = 0;
	int32_t TestResult_Short_RXRX = 0;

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
	if (nvt_update_firmware(MP_UPDATE_FIRMWARE_NAME, false) < 0) {
		NVT_ERR("[DIS-TF-TOUCH] update mp firmware failed!\n");
		goto short_failed_out;
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto short_failed_out;
	}

	if (nvt_get_fw_info()) {
		NVT_ERR("get fw info failed!\n");
		goto short_failed_out;
	}

	if (nvt_set_mp_start() < 0) {
		NVT_ERR("set mp start failed!\n");
		goto short_failed_out;
	}

	// to get flatness matrix dimension
	if (nvt_read_rawdata_flatness_info(Rawdata_Flatness_Info[0])) {
		NVT_ERR("read rawdata flatness info failed!\n");
		goto short_failed_out;
	}

	if (nvt_load_mp_setting_criteria_from_csv() < 0) {
		NVT_LOG("Fail load criteria from csv file, use default setting\n");
		//---Print Test Criteria---
		nvt_print_criteria();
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
	if (nvt_read_fw_short(RawData_Short_TXRX, RawData_Short_TXTX, RawData_Short_RXRX) != 0) {
		TestResult_Short = 1; // 1:ERROR
		TestResult_Short_TXRX = 1;
		TestResult_Short_TXTX = 1;
		TestResult_Short_RXRX = 1;
		nvt_read_fw_history_all();
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Short_TXRX = RawDataTest_SinglePoint_Sub(RawData_Short_TXRX, RecordResult_Short_TXRX, ts->x_num, ts->y_num,
										PS_Config_Lmt_Short_TXRX_P, PS_Config_Lmt_Short_TXRX_N);

		if (ts->mmap->TX_SHORT_RESULTS_ADDR)
			TestResult_Short_TXTX = RawDataTest_SinglePoint_Sub(RawData_Short_TXTX, RecordResult_Short_TXTX, ts->x_num, ts->x_num,
											PS_Config_Lmt_Short_TXTX_P, PS_Config_Lmt_Short_TXTX_N);
		else
			TestResult_Short_TXTX = RawDataTest_SinglePoint_Sub(RawData_Short_TXTX, RecordResult_Short_TXTX, ts->x_num, 1,
											PS_Config_Lmt_Short_TXTX_P, PS_Config_Lmt_Short_TXTX_N);

		if (ts->mmap->TX_SHORT_RESULTS_ADDR)
			TestResult_Short_RXRX = RawDataTest_SinglePoint_Sub(RawData_Short_RXRX, RecordResult_Short_RXRX, ts->y_num, ts->y_num,
											PS_Config_Lmt_Short_RXRX_P, PS_Config_Lmt_Short_RXRX_N);
		else
			TestResult_Short_RXRX = RawDataTest_SinglePoint_Sub(RawData_Short_RXRX, RecordResult_Short_RXRX, 1, ts->y_num,
											PS_Config_Lmt_Short_RXRX_P, PS_Config_Lmt_Short_RXRX_N);

		if ((TestResult_Short_TXRX == -1) || (TestResult_Short_TXTX == -1) || (TestResult_Short_RXRX == -1))
			TestResult_Short = -1;
		else
			TestResult_Short = 0;
	}

	printk("TestResult_Short=%d, TestResult_Short_TXRX=%d, TestResult_Short_TXTX=%d, TestResult_Short_RXRX=%d\n",
			TestResult_Short, TestResult_Short_TXRX, TestResult_Short_TXTX, TestResult_Short_RXRX);
	printk("Short TXRX");
	nvt_print_selftest_result(TestResult_Short_TXRX, RecordResult_Short_TXRX, RawData_Short_TXRX, ts->x_num, ts->y_num);
	printk("Short TXTX");
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		nvt_print_selftest_result(TestResult_Short_TXTX, RecordResult_Short_TXTX, RawData_Short_TXTX, ts->x_num, ts->x_num);
	else
		nvt_print_selftest_result(TestResult_Short_TXTX, RecordResult_Short_TXTX, RawData_Short_TXTX, ts->x_num, 1);
	printk("Short RXRX");
	if (ts->mmap->TX_SHORT_RESULTS_ADDR)
		nvt_print_selftest_result(TestResult_Short_RXRX, RecordResult_Short_RXRX, RawData_Short_RXRX, ts->y_num, ts->y_num);
	else
		nvt_print_selftest_result(TestResult_Short_RXRX, RecordResult_Short_RXRX, RawData_Short_RXRX, 1, ts->y_num);

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
	ts->ts_selftest_process = false;
	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");
	return TestResult_Short;
short_failed_out:
	nvt_read_fw_history_all();
	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
	ts->ts_selftest_process = false;
	mutex_unlock(&ts->lock);
	NVT_LOG("--\n");
	return -EAGAIN;
}

int nvt_ic_self_test_open(void)
{
	int32_t TestResult_Open = 0;
	int32_t TestResult_Open_Mutual = 0;
	int32_t TestResult_Open_SelfTX = 0;
	int32_t TestResult_Open_SelfRX = 0;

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
	if (nvt_update_firmware(MP_UPDATE_FIRMWARE_NAME, false) < 0) {
		NVT_ERR("[DIS-TF-TOUCH] update mp firmware failed!\n");
		goto open_failed_out;
	}

	if (nvt_check_fw_reset_state(RESET_STATE_NORMAL_RUN)) {
		NVT_ERR("check fw reset state failed!\n");
		goto open_failed_out;
	}

	if (nvt_get_fw_info()) {
		NVT_ERR("get fw info failed!\n");
		goto open_failed_out;
	}

	if (nvt_set_mp_start() < 0) {
		NVT_ERR("set mp start failed!\n");
		goto open_failed_out;
	}

	// to get flatness matrix dimension
	if (nvt_read_rawdata_flatness_info(Rawdata_Flatness_Info[0])) {
		NVT_ERR("read rawdata flatness info failed!\n");
		goto open_failed_out;
	}

	if (nvt_load_mp_setting_criteria_from_csv() < 0) {
		NVT_LOG("Fail load criteria from csv file, use default setting\n");
		//---Print Test Criteria---
		nvt_print_criteria();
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
	if (nvt_read_fw_open(RawData_Open_Mutual, RawData_Open_SelfTX, RawData_Open_SelfRX) != 0) {
		TestResult_Open = 1;    // 1:ERROR
		TestResult_Open_Mutual = 1;
		TestResult_Open_SelfTX = 1;
		TestResult_Open_SelfRX = 1;
		nvt_read_fw_history_all();
	} else {
		//---Self Test Check --- // 0:PASS, -1:FAIL
		TestResult_Open_Mutual = RawDataTest_SinglePoint_Sub(RawData_Open_Mutual, RecordResult_Open_Mutual, ts->x_num, ts->y_num,
											PS_Config_Lmt_Open_Mutual_P, PS_Config_Lmt_Open_Mutual_N);

		TestResult_Open_SelfTX = RawDataTest_SinglePoint_Sub(RawData_Open_SelfTX, RecordResult_Open_SelfTX, ts->x_num, 1,
											PS_Config_Lmt_Open_SelfTX_P, PS_Config_Lmt_Open_SelfTX_N);

		TestResult_Open_SelfRX = RawDataTest_SinglePoint_Sub(RawData_Open_SelfRX, RecordResult_Open_SelfRX, 1, ts->y_num,
											PS_Config_Lmt_Open_SelfRX_P, PS_Config_Lmt_Open_SelfRX_N);

		if ((TestResult_Open_Mutual == -1) || (TestResult_Open_SelfTX == -1) || (TestResult_Open_SelfRX == -1))
			TestResult_Open = -1;
		else
			TestResult_Open = 0;
	}

	printk("TestResult_Open=%d, TestResult_Open_Mutual=%d, TestResult_Open_SelfTX=%d, TestResult_Open_SelfRX=%d\n",
			TestResult_Open, TestResult_Open_Mutual, TestResult_Open_SelfTX, TestResult_Open_SelfRX);
    printk("Open Mutual");
    nvt_print_selftest_result(TestResult_Open_Mutual, RecordResult_Open_Mutual, RawData_Open_Mutual, ts->x_num, ts->y_num);
    printk("Open SelfTX");
    nvt_print_selftest_result(TestResult_Open_SelfTX, RecordResult_Open_SelfTX, RawData_Open_SelfTX, ts->x_num, 1);
    printk("Open SelfRX");
    nvt_print_selftest_result(TestResult_Open_SelfRX, RecordResult_Open_SelfRX, RawData_Open_SelfRX, 1, ts->y_num);

	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
	ts->ts_selftest_process = false;
	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");
	return TestResult_Open;
open_failed_out:
	nvt_read_fw_history_all();
	//---Download Normal FW---
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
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
	NVT_proc_selftest_white_prepare_entry = proc_create("nvt_selftest_white_prepare", 0444, NULL, &nvt_selftest_white_prepare_fops);
	if (NVT_proc_selftest_white_prepare_entry == NULL) {
		NVT_ERR("create /proc/nvt_selftest_white_prepare Failed!\n");
		return -1;
	} else {
		NVT_LOG("create /proc/nvt_selftest_white_prepare Succeeded!\n");
	}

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

	if (NVT_proc_selftest_white_prepare_entry != NULL) {
		remove_proc_entry("nvt_selftest_white_prepare", NULL);
		NVT_proc_selftest_white_prepare_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", "nvt_selftest_white_prepare");
	}
}
#endif /* #if NVT_TOUCH_MP */
