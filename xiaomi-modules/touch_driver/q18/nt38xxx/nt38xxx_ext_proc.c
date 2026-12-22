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

#include "nt38xxx.h"

#if NVT_TOUCH_EXT_PROC
#define NVT_FW_VERSION "nvt_fw_version"
#define NVT_BASELINE "nvt_baseline"
#define NVT_RAW "nvt_raw"
#define NVT_DIFF "nvt_diff"
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#define NVT_XIAOMI_LOCKDOWN_INFO "tp_lockdown_info"
#endif	/* #ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */


//thp start 6.9
#if TOUCH_THP_SUPPORT
#define NVT_EVENTBUF_DEBUG "nvt_eventbuf_debug"
#define NVT_FW_DEBUG_FRAME_DATA_SWITCH "nvt_fw_debug_frame_data_switch"
#define XM_HTC_OP_MODE "xm_htc_op_mode"
#define XM_HTC_IDLE_WAKE_TH "xm_htc_idle_wake_th"
#define XM_HTC_STYLUS_ENABLE "xm_htc_stylus_enable"
#define XM_HTC_STYLUS_ONLY "xm_htc_stylus_only"
#define XM_HTC_RAW_DATA_TYPE "xm_htc_raw_data_type"
#define XM_HTC_GESTURE_SWITCH "xm_htc_gesture_switch"
#define XM_HTC_SW_RESET "xm_htc_sw_reset"
#define XM_HTC_FH_ENABLE "xm_htc_fh_enable" /* frequency hopping enable */
#define XM_HTC_SCAN_FREQ_NO "xm_htc_scan_freq_no"
#define XM_HTC_SCAN_FREQ "xm_htc_scan_freq"
#define XM_HTC_REPORT_RATE "xm_htc_report_rate"
#define XM_HTC_PEN_SCAN_RATE "xm_htc_pen_scan_rate"
#define XM_HTC_MC_CALIBRATION_EN "xm_htc_mc_calibration_en"
#define XM_HTC_INT_STATE "xm_htc_int_state"
#define XM_HTC_SINGLE_STEP "xm_htc_single_step"
#define XM_HTC_GAME_MODE "xm_htc_game_mode"
#define XM_HTC_CHARGER "xm_htc_charger"
#define XM_HTC_GESTURE_DBCLK "xm_htc_gesture_dbclk"
#define XM_HTC_FLG_BUF "xm_htc_flg_buf"
#define XM_HTC_IC_LOG_LEVEL "xm_htc_ic_log_level"
#define XM_HTC_FILTER_LEVEL "xm_htc_filter_level"
#define XM_HTC_REPORT_COORDINATE "xm_htc_report_coordinate"
#define XM_HTC_IDLE_BASELINE_UPDATE "xm_htc_idle_baseline_update"
#define XM_HTC_FOD_ENABLE "xm_htc_fod_enable"
#define XM_HTC_CLICK_GESTURE_ENABLE "xm_htc_click_gesture_enable"
#define XM_HTC_BASE_REFRESH_ENABLE "xm_htc_base_refresh_enable"
#define XM_HTC_THP_BASE_TRACE_FLAG "xm_htc_thp_base_trace_flag"
#define XM_HTC_IDLE_HIGH_BASE_EN "xm_htc_idle_high_base_en"
#define XM_HTC_MC_SCAN_EN "xm_htc_mc_scan_en"
#define XM_HTC_SC_SCAN_EN "xm_htc_sc_scan_en"
#define XM_HTC_NONUI_TP_ON_OFF "xm_htc_nonui_tp_on_off"
#define XM_HTC_TEMPERATURE "xm_htc_temperature"
#define XM_HTC_FOD_ATTN_STATUS "xm_htc_fod_attn_status"
#endif /* #if TOUCH_THP_SUPPORT */
//thp end 6.9

#define NORMAL_MODE 0x00
#define TEST_MODE_2 0x22
#define HANDSHAKING_HOST_READY 0xBB

#define XDATA_SECTOR_SIZE   256

static uint8_t xdata_tmp[8192] = {0};
static int32_t xdata[4096] = {0};

static struct proc_dir_entry *NVT_proc_fw_version_entry;
static struct proc_dir_entry *NVT_proc_baseline_entry;
static struct proc_dir_entry *NVT_proc_raw_entry;
static struct proc_dir_entry *NVT_proc_diff_entry;

//thp start 6.9
#if TOUCH_THP_SUPPORT
static struct proc_dir_entry *NVT_proc_eventbuf_debug_entry;
static struct proc_dir_entry *NVT_proc_fw_debug_frame_data_switch_entry;
static struct proc_dir_entry *XM_HTC_proc_op_mode_entry;
static struct proc_dir_entry *XM_HTC_proc_idle_wake_th_entry;
static struct proc_dir_entry *XM_HTC_proc_stylus_enable_entry;
static struct proc_dir_entry *XM_HTC_proc_stylus_only_entry;
static struct proc_dir_entry *XM_HTC_proc_raw_data_type_entry;
static struct proc_dir_entry *XM_HTC_proc_gesture_switch_entry;
static struct proc_dir_entry *XM_HTC_proc_sw_reset_entry;
static struct proc_dir_entry *XM_HTC_proc_fh_enable_entry;
static struct proc_dir_entry *XM_HTC_proc_scan_freq_no_entry;
static struct proc_dir_entry *XM_HTC_proc_scan_freq_entry;
static struct proc_dir_entry *XM_HTC_proc_report_rate_entry;
static struct proc_dir_entry *XM_HTC_proc_pen_scan_rate_entry;
static struct proc_dir_entry *XM_HTC_proc_mc_calibration_en_entry;
static struct proc_dir_entry *XM_HTC_proc_int_state_entry;
static struct proc_dir_entry *XM_HTC_proc_single_step_entry;
static struct proc_dir_entry *XM_HTC_proc_game_mode_entry;
static struct proc_dir_entry *XM_HTC_proc_charger_entry;
static struct proc_dir_entry *XM_HTC_proc_gesture_dbclk_entry;
static struct proc_dir_entry *XM_HTC_proc_flg_buf_entry;
static struct proc_dir_entry *XM_HTC_proc_ic_log_level_entry;
static struct proc_dir_entry *XM_HTC_proc_filter_level_entry;
static struct proc_dir_entry *XM_HTC_proc_report_coordinate_entry;
static struct proc_dir_entry *XM_HTC_proc_idle_baseline_update_entry;
static struct proc_dir_entry *XM_HTC_proc_fod_enable_entry;
static struct proc_dir_entry *XM_HTC_proc_click_gesture_enable_entry;
static struct proc_dir_entry *XM_HTC_proc_base_refresh_enable_entry;
static struct proc_dir_entry *XM_HTC_proc_thp_base_trace_flag_entry;
static struct proc_dir_entry *XM_HTC_proc_idle_high_base_en_entry;
static struct proc_dir_entry *XM_HTC_proc_mc_scan_en_entry;
static struct proc_dir_entry *XM_HTC_proc_sc_scan_en_entry;
static struct proc_dir_entry *XM_HTC_proc_nonui_tp_on_off_entry;
static struct proc_dir_entry *XM_HTC_proc_temperature_entry;
static struct proc_dir_entry *XM_HTC_proc_fod_attn_status_entry;
#endif /* #if TOUCH_THP_SUPPORT */
//thp end 6.9

/*******************************************************
Description:
	Novatek touchscreen change mode function.

return:
	n.a.
*******************************************************/
void nvt_change_mode(uint8_t mode)
{
	uint8_t buf[8] = {0};

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);

	//---set mode---
	buf[0] = EVENT_MAP_HOST_CMD;
	buf[1] = mode;
	CTP_SPI_WRITE(ts->client, buf, 2);

	if (mode == NORMAL_MODE) {
		usleep_range(20000, 20000);
		buf[0] = EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE;
		buf[1] = HANDSHAKING_HOST_READY;
		CTP_SPI_WRITE(ts->client, buf, 2);
		usleep_range(20000, 20000);
	}
}

/*******************************************************
Description:
	Novatek touchscreen get firmware pipe function.

return:
	Executive outcomes. 0---pipe 0. 1---pipe 1.
*******************************************************/
uint8_t nvt_get_fw_pipe(void)
{
	uint8_t buf[8]= {0};

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE);

	//---read fw status---
	buf[0] = EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE;
	buf[1] = 0x00;
	CTP_SPI_READ(ts->client, buf, 2);

	//NVT_LOG("FW pipe=%d, buf[1]=0x%02X\n", (buf[1]&0x01), buf[1]);

	return (buf[1] & 0x01);
}

/*******************************************************
Description:
	Novatek touchscreen read meta data function.

return:
	n.a.
*******************************************************/
void nvt_read_mdata(uint32_t xdata_addr)
{
	int32_t transfer_len = 0;
	int32_t i = 0;
	int32_t j = 0;
	int32_t k = 0;
	uint8_t buf[BUS_TRANSFER_LENGTH + 2] = {0};
	uint32_t head_addr = 0;
	int32_t dummy_len = 0;
	int32_t data_len = 0;
	int32_t residual_len = 0;

	if (BUS_TRANSFER_LENGTH <= XDATA_SECTOR_SIZE)
		transfer_len = BUS_TRANSFER_LENGTH;
	else
		transfer_len = XDATA_SECTOR_SIZE;

	//---set xdata sector address & length---
	head_addr = xdata_addr - (xdata_addr % XDATA_SECTOR_SIZE);
	dummy_len = xdata_addr - head_addr;
	data_len = ts->x_num * ts->y_num * 2;
	residual_len = (head_addr + dummy_len + data_len) % XDATA_SECTOR_SIZE;

	//printk("head_addr=0x%05X, dummy_len=0x%05X, data_len=0x%05X, residual_len=0x%05X\n", head_addr, dummy_len, data_len, residual_len);

	//read xdata : step 1
	for (i = 0; i < ((dummy_len + data_len) / XDATA_SECTOR_SIZE); i++) {
		//---change xdata index---
		nvt_set_page(head_addr + XDATA_SECTOR_SIZE * i);

		//---read xdata by transfer_len
		for (j = 0; j < (XDATA_SECTOR_SIZE / transfer_len); j++) {
			//---read data---
			buf[0] = transfer_len * j;
			CTP_SPI_READ(ts->client, buf, transfer_len + 1);

			//---copy buf to xdata_tmp---
			for (k = 0; k < transfer_len; k++) {
				xdata_tmp[XDATA_SECTOR_SIZE * i + transfer_len * j + k] = buf[k + 1];
				//printk("0x%02X, 0x%04X\n", buf[k+1], (XDATA_SECTOR_SIZE*i + transfer_len*j + k));
			}
		}
		//printk("addr=0x%05X\n", (head_addr+XDATA_SECTOR_SIZE*i));
	}

	//read xdata : step2
	if (residual_len != 0) {
		//---change xdata index---
		nvt_set_page(xdata_addr + data_len - residual_len);

		//---read xdata by transfer_len
		for (j = 0; j < (residual_len / transfer_len + 1); j++) {
			//---read data---
			buf[0] = transfer_len * j;
			CTP_SPI_READ(ts->client, buf, transfer_len + 1);

			//---copy buf to xdata_tmp---
			for (k = 0; k < transfer_len; k++) {
				xdata_tmp[(dummy_len + data_len - residual_len) + transfer_len * j + k] = buf[k + 1];
				//printk("0x%02X, 0x%04x\n", buf[k+1], ((dummy_len+data_len-residual_len) + transfer_len*j + k));
			}
		}
		//printk("addr=0x%05X\n", (xdata_addr+data_len-residual_len));
	}

	//---remove dummy data and 2bytes-to-1data---
	for (i = 0; i < (data_len / 2); i++) {
		xdata[i] = (int16_t)(xdata_tmp[dummy_len + i * 2] + 256 * xdata_tmp[dummy_len + i * 2 + 1]);
	}

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR);
}

/*******************************************************
Description:
	Novatek touchscreen get meta data function.

return:
	n.a.
*******************************************************/
void nvt_get_mdata(int32_t *buf, uint8_t *m_x_num, uint8_t *m_y_num)
{
	*m_x_num = ts->x_num;
	*m_y_num = ts->y_num;
	memcpy(buf, xdata, ((ts->x_num * ts->y_num) * sizeof(int32_t)));
}

/*******************************************************
Description:
	Novatek touchscreen read and get number of meta data function.

return:
	n.a.
*******************************************************/
void nvt_read_get_num_mdata(uint32_t xdata_addr, int32_t *buffer, uint32_t num)
{
	int32_t transfer_len = 0;
	int32_t i = 0;
	int32_t j = 0;
	int32_t k = 0;
	uint8_t buf[BUS_TRANSFER_LENGTH + 2] = {0};
	uint32_t head_addr = 0;
	int32_t dummy_len = 0;
	int32_t data_len = 0;
	int32_t residual_len = 0;

	if (BUS_TRANSFER_LENGTH <= XDATA_SECTOR_SIZE)
		transfer_len = BUS_TRANSFER_LENGTH;
	else
		transfer_len = XDATA_SECTOR_SIZE;

	//---set xdata sector address & length---
	head_addr = xdata_addr - (xdata_addr % XDATA_SECTOR_SIZE);
	dummy_len = xdata_addr - head_addr;
	data_len = num * 2;
	residual_len = (head_addr + dummy_len + data_len) % XDATA_SECTOR_SIZE;

	//printk("head_addr=0x%05X, dummy_len=0x%05X, data_len=0x%05X, residual_len=0x%05X\n", head_addr, dummy_len, data_len, residual_len);

	//read xdata : step 1
	for (i = 0; i < ((dummy_len + data_len) / XDATA_SECTOR_SIZE); i++) {
		//---change xdata index---
		nvt_set_page(head_addr + XDATA_SECTOR_SIZE * i);

		//---read xdata by transfer_len
		for (j = 0; j < (XDATA_SECTOR_SIZE / transfer_len); j++) {
			//---read data---
			buf[0] = transfer_len * j;
			CTP_SPI_READ(ts->client, buf, transfer_len + 1);

			//---copy buf to xdata_tmp---
			for (k = 0; k < transfer_len; k++) {
				xdata_tmp[XDATA_SECTOR_SIZE * i + transfer_len * j + k] = buf[k + 1];
				//printk("0x%02X, 0x%04X\n", buf[k+1], (XDATA_SECTOR_SIZE*i + transfer_len*j + k));
			}
		}
		//printk("addr=0x%05X\n", (head_addr+XDATA_SECTOR_SIZE*i));
	}

	//read xdata : step2
	if (residual_len != 0) {
		//---change xdata index---
		nvt_set_page(xdata_addr + data_len - residual_len);

		//---read xdata by transfer_len
		for (j = 0; j < (residual_len / transfer_len + 1); j++) {
			//---read data---
			buf[0] = transfer_len * j;
			CTP_SPI_READ(ts->client, buf, transfer_len + 1);

			//---copy buf to xdata_tmp---
			for (k = 0; k < transfer_len; k++) {
				xdata_tmp[(dummy_len + data_len - residual_len) + transfer_len * j + k] = buf[k + 1];
				//printk("0x%02X, 0x%04x\n", buf[k+1], ((dummy_len+data_len-residual_len) + transfer_len*j + k));
			}
		}
		//printk("addr=0x%05X\n", (xdata_addr+data_len-residual_len));
	}

	//---remove dummy data and 2bytes-to-1data---
	for (i = 0; i < (data_len / 2); i++) {
		buffer[i] = (int16_t)(xdata_tmp[dummy_len + i * 2] + 256 * xdata_tmp[dummy_len + i * 2 + 1]);
	}

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR);
}

/*******************************************************
Description:
	Novatek touchscreen firmware version show function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
static int32_t c_fw_version_show(struct seq_file *m, void *v)
{
	seq_printf(m, "fw_ver=%d, x_num=%d, y_num=%d\n", ts->fw_ver, ts->x_num, ts->y_num);
	return 0;
}

/*******************************************************
Description:
	Novatek touchscreen xdata sequence print show
	function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
static int32_t c_show(struct seq_file *m, void *v)
{
	int32_t i = 0;
	int32_t j = 0;

	for (i = 0; i < ts->y_num; i++) {
		for (j = 0; j < ts->x_num; j++) {
			seq_printf(m, "%6d,", xdata[i * ts->x_num + j]);
		}
		seq_puts(m, "\n");
	}

	seq_printf(m, "\n\n");
	return 0;
}

/*******************************************************
Description:
	Novatek touchscreen xdata sequence print start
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
	Novatek touchscreen xdata sequence print next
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
	Novatek touchscreen xdata sequence print stop
	function.

return:
	n.a.
*******************************************************/
static void c_stop(struct seq_file *m, void *v)
{
	return;
}

const struct seq_operations nvt_fw_version_seq_ops = {
	.start  = c_start,
	.next   = c_next,
	.stop   = c_stop,
	.show   = c_fw_version_show
};

const struct seq_operations nvt_seq_ops = {
	.start  = c_start,
	.next   = c_next,
	.stop   = c_stop,
	.show   = c_show
};

/*******************************************************
Description:
	Novatek touchscreen /proc/nvt_fw_version open
	function.

return:
	n.a.
*******************************************************/
static int32_t nvt_fw_version_open(struct inode *inode, struct file *file)
{
	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

	NVT_LOG("++\n");

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	if (nvt_get_fw_info()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");

	return seq_open(file, &nvt_fw_version_seq_ops);
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_fw_version_fops = {
	.proc_open = nvt_fw_version_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = seq_release,
};
#else
static const struct file_operations nvt_fw_version_fops = {
	.owner = THIS_MODULE,
	.open = nvt_fw_version_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = seq_release,
};
#endif

/*******************************************************
Description:
	Novatek touchscreen /proc/nvt_baseline open function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
static int32_t nvt_baseline_open(struct inode *inode, struct file *file)
{
	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

	NVT_LOG("++\n");

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	if (nvt_clear_fw_status()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	nvt_change_mode(TEST_MODE_2);

	if (nvt_check_fw_status()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	if (nvt_get_fw_info()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	nvt_read_mdata(ts->mmap->BASELINE_ADDR);

	nvt_change_mode(NORMAL_MODE);

	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");

	return seq_open(file, &nvt_seq_ops);
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_baseline_fops = {
	.proc_open = nvt_baseline_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = seq_release,
};
#else
static const struct file_operations nvt_baseline_fops = {
	.owner = THIS_MODULE,
	.open = nvt_baseline_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = seq_release,
};
#endif

/*******************************************************
Description:
	Novatek touchscreen /proc/nvt_raw open function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
static int32_t nvt_raw_open(struct inode *inode, struct file *file)
{
	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

	NVT_LOG("++\n");

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	if (nvt_clear_fw_status()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	nvt_change_mode(TEST_MODE_2);

	if (nvt_check_fw_status()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	if (nvt_get_fw_info()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	if (nvt_get_fw_pipe() == 0)
		nvt_read_mdata(ts->mmap->RAW_PIPE0_ADDR);
	else
		nvt_read_mdata(ts->mmap->RAW_PIPE1_ADDR);

	nvt_change_mode(NORMAL_MODE);

	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");

	return seq_open(file, &nvt_seq_ops);
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_raw_fops = {
	.proc_open = nvt_raw_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = seq_release,
};
#else
static const struct file_operations nvt_raw_fops = {
	.owner = THIS_MODULE,
	.open = nvt_raw_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = seq_release,
};
#endif

/*******************************************************
Description:
	Novatek touchscreen /proc/nvt_diff open function.

return:
	Executive outcomes. 0---succeed. negative---failed.
*******************************************************/
static int32_t nvt_diff_open(struct inode *inode, struct file *file)
{
	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

	NVT_LOG("++\n");

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	if (nvt_clear_fw_status()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	nvt_change_mode(TEST_MODE_2);

	if (nvt_check_fw_status()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	if (nvt_get_fw_info()) {
		mutex_unlock(&ts->lock);
		return -EAGAIN;
	}

	if (nvt_get_fw_pipe() == 0)
		nvt_read_mdata(ts->mmap->DIFF_PIPE0_ADDR);
	else
		nvt_read_mdata(ts->mmap->DIFF_PIPE1_ADDR);

	nvt_change_mode(NORMAL_MODE);

	mutex_unlock(&ts->lock);

	NVT_LOG("--\n");

	return seq_open(file, &nvt_seq_ops);
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_diff_fops = {
	.proc_open = nvt_diff_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = seq_release,
};
#else
static const struct file_operations nvt_diff_fops = {
	.owner = THIS_MODULE,
	.open = nvt_diff_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = seq_release,
};
#endif

//thp start 6.9
#if TOUCH_THP_SUPPORT
static ssize_t nvt_eventbuf_debug_read(struct file *file, char __user *buff, size_t count, loff_t *offp)
{
	int32_t ret = 0;

	if (copy_to_user(buff, ts->eventbuf_debug, EVENTBUF_DEBUG_LEN)) {
		NVT_ERR("copy to user error\n");
		ret = -EFAULT;
		goto out;
	}
	ret = 0;

out:
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_eventbuf_debug_fops = {
	.proc_read = nvt_eventbuf_debug_read,
};
#else
static const struct file_operations nvt_eventbuf_debug_fops = {
	.owner = THIS_MODULE,
	.read = nvt_eventbuf_debug_read,
};
#endif

static ssize_t nvt_fw_debug_frame_data_switch_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	NVT_LOG("fw_debug_frame_data_switch: %d\n", ts->fw_debug_frame_data_switch);
	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "fw_debug_frame_data_switch: %d\n", ts->fw_debug_frame_data_switch);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t nvt_fw_debug_frame_data_switch_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	char *tmp_buf = NULL;
	int32_t i;
	struct tp_frame_drive_nova *tp_frame_drive_nova;
	struct ST_RepotDbgBufThp *pRepotDbgBufThp;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	ts->fw_debug_frame_data_switch = !!tmp;
	NVT_LOG("fw_debug_frame_data_switch = %d\n", ts->fw_debug_frame_data_switch);

	if (!ts->fw_debug_frame_data_switch) {
		// clear all debug buffers when switch off
		for (i = 0; i < 10; i++) {
			tp_frame_drive_nova = (struct tp_frame_drive_nova *)get_raw_data_base(0);
			if (tp_frame_drive_nova) {
				pRepotDbgBufThp = (struct ST_RepotDbgBufThp *)(tp_frame_drive_nova->thp_dbg_buf);
				pRepotDbgBufThp->frame_no = 0;
				tp_frame_drive_nova->dump_type = 0;
				memset(pRepotDbgBufThp->frame_data, 0, NOVA_THP_FRAME_SIZE);
			}
			notify_raw_data_update(0);
		}
	}

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_fw_debug_frame_data_switch_fops = {
    .proc_read = nvt_fw_debug_frame_data_switch_proc_read,
    .proc_write = nvt_fw_debug_frame_data_switch_proc_write,
};
#else
static const struct file_operations nvt_fw_debug_frame_data_switch_fops = {
	.owner = THIS_MODULE,
	.read  = nvt_fw_debug_frame_data_switch_proc_read,
	.write = nvt_fw_debug_frame_data_switch_proc_write,
};
#endif

int32_t nvt_set_extend_custom_cmd(uint8_t sub_cmd, int16_t value)
{
	int32_t ret = 0;
	uint8_t buf[8] = {0};
	int32_t i = 0;
	int32_t retry = 200;

	if (ts->xm_htc_firmware_updating) {
		NVT_ERR("ts->xm_htc_firmware_updating=%d\n", ts->xm_htc_firmware_updating);
		return -EBUSY;
	}

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++, cmd: 0xBF, sub_cmd: 0x%02X, value: %d\n", sub_cmd, value);
	//---set xdata index to EVENT BUF ADDR---
	ret = nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);
	if (ret < 0) {
		NVT_ERR("--, nvt_set_page fail! ret=%d\n", ret);
		goto out;
	}

	for (i = 0; i < retry; i++) {
		if (buf[1] != 0xBF) {
			buf[0] = EVENT_MAP_HOST_CMD;
			buf[1] = 0xBF;
			buf[2] = sub_cmd;
			buf[3] = 0x00; // W
			buf[4] = value & 0xFF;
			buf[5] = (value >> 8) & 0xFF;
			ret = CTP_SPI_WRITE(ts->client, buf, 6);
			if (ret < 0) {
				NVT_ERR("--, CTP_SPI_WRITE fail! ret=%d\n", ret);
				goto out;
			}
		}

		usleep_range(500, 600);

		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0xFF;
		ret = CTP_SPI_READ(ts->client, buf, 2);
		if (ret < 0) {
			NVT_ERR("--, CTP_SPI_READ fail! ret=%d\n", ret);
			goto out;
		}
		if (buf[1] == 0x00)
			break;
	}

	if (unlikely(i >= retry)) {
		NVT_ERR("--, send cmd failed, buf[1] = 0x%02X\n", buf[1]);
		ret = -1;
		nvt_read_fw_history_all();
	} else {
		ret = 0;
	}

out:
	return ret;
}

static int32_t nvt_get_extend_custom_cmd(uint8_t sub_cmd, int16_t *value)
{
	int32_t ret = 0;
	uint8_t buf[8] = {0};
	int32_t i = 0;
	int32_t retry = 200;

	if (ts->xm_htc_firmware_updating) {
		NVT_ERR("ts->xm_htc_firmware_updating=%d\n", ts->xm_htc_firmware_updating);
		return -EBUSY;
	}

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++, cmd: 0xBF, sub_cmd: 0x%02X\n", sub_cmd);
	//---set xdata index to EVENT BUF ADDR---
	ret = nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);
	if (ret < 0) {
		NVT_ERR("nvt_set_page fail! ret=%d\n", ret);
		goto out;
	}

	for (i = 0; i < retry; i++) {
		if (buf[1] != 0xBF) {
			buf[0] = EVENT_MAP_HOST_CMD;
			buf[1] = 0xBF;
			buf[2] = sub_cmd;
			buf[3] = 0x01; // R
			ret = CTP_SPI_WRITE(ts->client, buf, 4);
			if (ret < 0) {
				NVT_ERR("CTP_SPI_WRITE fail! ret=%d\n", ret);
				goto out;
			}
		}

		usleep_range(500, 600);

		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0xFF;
		buf[2] = 0x00;
		buf[3] = 0x00;
		buf[4] = 0x00;
		buf[5] = 0x00;
		ret = CTP_SPI_READ(ts->client, buf, 6);
		if (ret < 0) {
			NVT_ERR("CTP_SPI_READ fail! ret=%d\n", ret);
			goto out;
		}
		if (buf[1] == 0x00)
			break;
	}

	if (unlikely(i >= retry)) {
		NVT_ERR("send cmd failed, buf[1] = 0x%02X\n", buf[1]);
		ret = -1;
		nvt_read_fw_history_all();
	} else {
		NVT_LOG("send cmd success, tried %d times\n", i);
		*value = (int16_t)((buf[5] << 8) | buf[4]);
		NVT_LOG("get value: %d\n", *value);
		ret = 0;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

int32_t nvt_xm_htc_set_op_mode(int16_t op_mode)
{
	int32_t ret = 0;

	ret = nvt_set_extend_custom_cmd(0x01, op_mode);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	return ret;
}

static int32_t nvt_xm_htc_get_op_mode(int16_t *op_mode)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x01, op_mode);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get op_mode: %d\n", *op_mode);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_op_mode_proc_read(struct file *filp, char __user *buf,
					size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t op_mode;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_op_mode(&op_mode);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "op_mode: %d\n", op_mode);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_op_mode_proc_write(struct file *filp,
					const char __user *buf, size_t count,
					loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t op_mode;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 1 || count == 2) {
		tmp_buf = kzalloc(count + 1, GFP_KERNEL);
		if (!tmp_buf) {
			NVT_ERR("Allocate tmp_buf fail!\n");
			ret = -ENOMEM;
			goto out;
		}
		if (copy_from_user(tmp_buf, buf, count)) {
			NVT_ERR("copy_from_user() error!\n");
			ret = -EFAULT;
			goto out;
		}

		ret = sscanf(tmp_buf, "%d", &tmp);
		if (ret != 1) {
			NVT_ERR("Invalid value! ret = %d\n", ret);
			ret = -EINVAL;
			goto out;
		}
		op_mode = (int16_t)tmp;
		NVT_LOG("op_mode = %d\n", op_mode);

		if (mutex_lock_interruptible(&ts->lock)) {
			ret = -ERESTARTSYS;
			goto out;
		}

	#if NVT_TOUCH_ESD_PROTECT
		nvt_esd_check_enable(false);
	#endif /* #if NVT_TOUCH_ESD_PROTECT */

		nvt_xm_htc_set_op_mode(op_mode);

		mutex_unlock(&ts->lock);

		ret = count;
	} else {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
	}
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops xm_htc_op_mode_fops = {
	.proc_read = xm_htc_op_mode_proc_read,
	.proc_write = xm_htc_op_mode_proc_write,
};
#else
static const struct file_operations xm_htc_op_mode_fops = {
	.owner = THIS_MODULE,
	.read = xm_htc_op_mode_proc_read,
	.write = xm_htc_op_mode_proc_write,
};
#endif

int32_t nvt_xm_htc_set_idle_wake_th(int16_t idle_wake_th)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set idle_wake_th: %d\n", idle_wake_th);
	ret = nvt_set_extend_custom_cmd(0x02, idle_wake_th);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_idle_wake_th(int16_t *idle_wake_th)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x02, idle_wake_th);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get idle_wake_th: %d\n", *idle_wake_th);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_idle_wake_th_proc_read(struct file *filp,
						char __user *buf, size_t count,
						loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t idle_wake_th;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_idle_wake_th(&idle_wake_th);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "idle_wake_th: %d\n",
				idle_wake_th);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_idle_wake_th_proc_write(struct file *filp,
						const char __user *buf,
						size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t idle_wake_th;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 6) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	idle_wake_th = (int16_t)tmp;
	NVT_LOG("idle_wake_th = %d\n", idle_wake_th);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_idle_wake_th(idle_wake_th);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops xm_htc_idle_wake_th_fops = {
	.proc_read = xm_htc_idle_wake_th_proc_read,
	.proc_write = xm_htc_idle_wake_th_proc_write,
};
#else
static const struct file_operations xm_htc_idle_wake_th_fops = {
	.owner = THIS_MODULE,
	.read = xm_htc_idle_wake_th_proc_read,
	.write = xm_htc_idle_wake_th_proc_write,
};
#endif

int32_t nvt_xm_htc_set_stylus_enable(int16_t stylus_enable)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set stylus_enable: %d\n", stylus_enable);
	ret = nvt_set_extend_custom_cmd(0x04, stylus_enable);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_stylus_enable(int16_t *stylus_enable)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x04, stylus_enable);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get stylus_enable: %d\n", *stylus_enable);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_stylus_enable_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t stylus_enable;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_stylus_enable(&stylus_enable);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "stylus_enable: %d\n", stylus_enable);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_stylus_enable_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t stylus_enable;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	stylus_enable = (int16_t)tmp;
	NVT_LOG("stylus_enable = %d\n", stylus_enable);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_stylus_enable(stylus_enable);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_stylus_enable_fops = {
	.proc_read = xm_htc_stylus_enable_proc_read,
	.proc_write = xm_htc_stylus_enable_proc_write,
};
#else
static const struct file_operations xm_htc_stylus_enable_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_stylus_enable_proc_read,
	.write = xm_htc_stylus_enable_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_stylus_only(int16_t stylus_only)
{
	int32_t ret = 0;

	NVT_LOG("++\n");
	NVT_LOG("set stylus_only: %d\n", stylus_only);

	ret = nvt_set_extend_custom_cmd(0x05, stylus_only);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_stylus_only(int16_t *stylus_only)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x05, stylus_only);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get stylus_only: %d\n", *stylus_only);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_stylus_only_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t stylus_only;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_stylus_only(&stylus_only);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "stylus_only: %d\n", stylus_only);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_stylus_only_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t stylus_only;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	stylus_only = (int16_t)tmp;
	NVT_LOG("stylus_only = %d\n", stylus_only);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_stylus_only(stylus_only);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_stylus_only_fops = {
	.proc_read = xm_htc_stylus_only_proc_read,
	.proc_write = xm_htc_stylus_only_proc_write,
};
#else
static const struct file_operations xm_htc_stylus_only_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_stylus_only_proc_read,
	.write = xm_htc_stylus_only_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_raw_data_type(int16_t raw_data_type)
{
	int32_t ret = 0;

	NVT_LOG("++\n");
	NVT_LOG("set raw_data_type: %d\n", raw_data_type);

	ret = nvt_set_extend_custom_cmd(0x06, raw_data_type);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_raw_data_type(int16_t *raw_data_type)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x06, raw_data_type);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get raw_data_type: %d\n", *raw_data_type);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_raw_data_type_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t raw_data_type;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_raw_data_type(&raw_data_type);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "raw_data_type: %d\n", raw_data_type);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_raw_data_type_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t raw_data_type;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	raw_data_type = (int16_t)tmp;
	NVT_LOG("raw_data_type = %d\n", raw_data_type);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_raw_data_type(raw_data_type);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_raw_data_type_fops = {
	.proc_read = xm_htc_raw_data_type_proc_read,
	.proc_write = xm_htc_raw_data_type_proc_write,
};
#else
static const struct file_operations xm_htc_raw_data_type_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_raw_data_type_proc_read,
	.write = xm_htc_raw_data_type_proc_write,
};
#endif

int32_t nvt_xm_htc_set_gesture_switch(int16_t gesture_switch)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set gesture_switch: 0x%04X\n", gesture_switch);
	ret = nvt_set_extend_custom_cmd(0x1E, gesture_switch);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

int32_t nvt_xm_htc_get_gesture_switch(int16_t *gesture_switch)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x1E, gesture_switch);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get gesture_switch: %d\n", *gesture_switch);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_gesture_switch_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t gesture_switch;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_gesture_switch(&gesture_switch);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "gesture_switch: %d\n", gesture_switch);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_gesture_switch_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t gesture_switch;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	gesture_switch = (int16_t)tmp;
	NVT_LOG("gesture_switch = %d\n", gesture_switch);
	
	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_gesture_switch(gesture_switch);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_gesture_switch_fops = {
	.proc_read = xm_htc_gesture_switch_proc_read,
	.proc_write = xm_htc_gesture_switch_proc_write,
};
#else
static const struct file_operations xm_htc_gesture_switch_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_gesture_switch_proc_read,
	.write = xm_htc_gesture_switch_proc_write,
};
#endif

int32_t nvt_xm_htc_set_sw_reset(int16_t sw_reset)
{
	int32_t ret = 0;

	NVT_LOG("++\n");
	NVT_LOG("set sw_reset: %d\n", sw_reset);

	NVT_LOG("set sw_reset: 0x%04X\n", sw_reset);
	ret = nvt_set_extend_custom_cmd(0x2A, sw_reset);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_sw_reset(int16_t *sw_reset)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x2A, sw_reset);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get sw_reset: %d\n", *sw_reset);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_sw_reset_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t sw_reset;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_sw_reset(&sw_reset);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "sw_reset: %d\n", sw_reset);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_sw_reset_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t sw_reset;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	sw_reset = (int16_t)tmp;
	NVT_LOG("sw_reset = %d\n", sw_reset);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_sw_reset(sw_reset);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_sw_reset_fops = {
	.proc_read = xm_htc_sw_reset_proc_read,
	.proc_write = xm_htc_sw_reset_proc_write,
};
#else
static const struct file_operations xm_htc_sw_reset_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_sw_reset_proc_read,
	.write = xm_htc_sw_reset_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_fh_enable(int16_t fh_enable)
{
	int32_t ret = 0;

	NVT_LOG("++, set fh_enable: %d\n", fh_enable);
	ret = nvt_set_extend_custom_cmd(0x07, fh_enable);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_fh_enable(int16_t *fh_enable)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x07, fh_enable);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get fh_enable: %d\n", *fh_enable);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_fh_enable_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t fh_enable;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_fh_enable(&fh_enable);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "fh_enable: %d\n", fh_enable);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_fh_enable_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t fh_enable;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	fh_enable = (int16_t)tmp;
	NVT_LOG("fh_enable = %d\n", fh_enable);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_fh_enable(fh_enable);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_fh_enable_fops = {
	.proc_read = xm_htc_fh_enable_proc_read,
	.proc_write = xm_htc_fh_enable_proc_write,
};
#else
static const struct file_operations xm_htc_fh_enable_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_fh_enable_proc_read,
	.write = xm_htc_fh_enable_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_scan_freq_no(int16_t scan_freq_no)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set scan_freq_no: %d\n", scan_freq_no);
	ret = nvt_set_extend_custom_cmd(0x08, scan_freq_no);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_scan_freq_no(int16_t *scan_freq_no)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x08, scan_freq_no);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get scan_freq_no: %d\n", *scan_freq_no);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_scan_freq_no_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t scan_freq_no;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_scan_freq_no(&scan_freq_no);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "scan_freq_no: %d\n", scan_freq_no);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_scan_freq_no_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t scan_freq_no;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	scan_freq_no = (int16_t)tmp;
	NVT_LOG("scan_freq_no = %d\n", scan_freq_no);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_scan_freq_no(scan_freq_no);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_scan_freq_no_fops = {
	.proc_read = xm_htc_scan_freq_no_proc_read,
	.proc_write = xm_htc_scan_freq_no_proc_write,
};
#else
static const struct file_operations xm_htc_scan_freq_no_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_scan_freq_no_proc_read,
	.write = xm_htc_scan_freq_no_proc_write,
};
#endif

static int32_t nvt_xm_htc_get_scan_freq(int16_t *scan_freq)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x09, scan_freq);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get scan_freq: %d\n", *scan_freq);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_scan_freq_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t scan_freq;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_scan_freq(&scan_freq);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "scan_freq: %d\n", scan_freq);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_scan_freq_fops = {
	.proc_read = xm_htc_scan_freq_proc_read,
};
#else
static const struct file_operations xm_htc_scan_freq_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_scan_freq_proc_read,
};
#endif

int32_t nvt_xm_htc_set_report_rate(int16_t report_rate)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set report_rate: %d\n", report_rate);
	ret = nvt_set_extend_custom_cmd(0x0A, report_rate);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_report_rate(int16_t *report_rate)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x0A, report_rate);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get report_rate: %d\n", *report_rate);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_report_rate_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t report_rate;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_report_rate(&report_rate);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "report_rate: %d\n", report_rate);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_report_rate_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t report_rate;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 6) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	report_rate = (int16_t)tmp;
	NVT_LOG("report_rate = %d\n", report_rate);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_report_rate(report_rate);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_report_rate_fops = {
	.proc_read = xm_htc_report_rate_proc_read,
	.proc_write = xm_htc_report_rate_proc_write,
};
#else
static const struct file_operations xm_htc_report_rate_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_report_rate_proc_read,
	.write = xm_htc_report_rate_proc_write,
};
#endif

static int32_t nvt_xm_htc_get_pen_scan_rate(int16_t *pen_scan_rate)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x0B, pen_scan_rate);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get pen_scan_rate: %d\n", *pen_scan_rate);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_pen_scan_rate_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t pen_scan_rate;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_pen_scan_rate(&pen_scan_rate);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "pen_scan_rate: %d\n", pen_scan_rate);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_pen_scan_rate_fops = {
	.proc_read = xm_htc_pen_scan_rate_proc_read,
};
#else
static const struct file_operations xm_htc_pen_scan_rate_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_pen_scan_rate_proc_read,
};
#endif

static int32_t nvt_xm_htc_set_mc_calibration_en(int16_t mc_calibration_en)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set mc_calibration_en %d\n", mc_calibration_en);
	ret = nvt_set_extend_custom_cmd(0x0C, mc_calibration_en);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_mc_calibration_en(int16_t *mc_calibration_en)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x0C, mc_calibration_en);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get mc_calibration_en: %d\n", *mc_calibration_en);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_mc_calibration_en_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t mc_calibration_en;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_mc_calibration_en(&mc_calibration_en);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "mc_calibration_en: %d\n", mc_calibration_en);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_mc_calibration_en_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t mc_calibration_en;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	mc_calibration_en = (int16_t)tmp;
	NVT_LOG("mc_calibration_en = %d\n", mc_calibration_en);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_mc_calibration_en(mc_calibration_en);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_mc_calibration_en_fops = {
	.proc_read = xm_htc_mc_calibration_en_proc_read,
	.proc_write = xm_htc_mc_calibration_en_proc_write,
};
#else
static const struct file_operations xm_htc_mc_calibration_en_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_mc_calibration_en_proc_read,
	.write = xm_htc_mc_calibration_en_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_int_state(int16_t int_state)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set int_state %d\n", int_state);
	ret = nvt_set_extend_custom_cmd(0x0D, int_state);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_int_state(int16_t *int_state)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x0D, int_state);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get int_state: %d\n", *int_state);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_int_state_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t int_state;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_int_state(&int_state);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "int_state: %d\n", int_state);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_int_state_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t int_state;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	int_state = (int16_t)tmp;
	NVT_LOG("int_state = %d\n", int_state);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_int_state(int_state);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_int_state_fops = {
	.proc_read = xm_htc_int_state_proc_read,
	.proc_write = xm_htc_int_state_proc_write,
};
#else
static const struct file_operations xm_htc_int_state_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_int_state_proc_read,
	.write = xm_htc_int_state_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_single_step(int16_t single_step)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set single_step %d\n", single_step);
	ret = nvt_set_extend_custom_cmd(0x0E, single_step);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_single_step(int16_t *single_step)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x0E, single_step);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get single_step: %d\n", *single_step);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_single_step_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t single_step;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_single_step(&single_step);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "single_step: %d\n", single_step);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_single_step_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t single_step;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	single_step = (int16_t)tmp;
	NVT_LOG("single_step = %d\n", single_step);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_single_step(single_step);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_single_step_fops = {
	.proc_read = xm_htc_single_step_proc_read,
	.proc_write = xm_htc_single_step_proc_write,
};
#else
static const struct file_operations xm_htc_single_step_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_single_step_proc_read,
	.write = xm_htc_single_step_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_game_mode(int16_t game_mode)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set game_mode %d\n", game_mode);
	ret = nvt_set_extend_custom_cmd(0x0F, game_mode);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_game_mode(int16_t *game_mode)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x0F, game_mode);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get game_mode: %d\n", *game_mode);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_game_mode_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t game_mode;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_game_mode(&game_mode);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "game_mode: %d\n", game_mode);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_game_mode_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t game_mode;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	game_mode = (int16_t)tmp;
	NVT_LOG("game_mode = %d\n", game_mode);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_game_mode(game_mode);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_game_mode_fops = {
	.proc_read = xm_htc_game_mode_proc_read,
	.proc_write = xm_htc_game_mode_proc_write,
};
#else
static const struct file_operations xm_htc_game_mode_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_game_mode_proc_read,
	.write = xm_htc_game_mode_proc_write,
};
#endif

int32_t nvt_xm_htc_set_charger(int16_t charger)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set charger %d\n", charger);
	ret = nvt_set_extend_custom_cmd(0x10, charger);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_charger(int16_t *charger)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x10, charger);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get charger: %d\n", *charger);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_charger_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t charger;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_charger(&charger);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "charger: %d\n", charger);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_charger_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t charger;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	charger = (int16_t)tmp;
	NVT_LOG("charger = %d\n", charger);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_charger(charger);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_charger_fops = {
	.proc_read = xm_htc_charger_proc_read,
	.proc_write = xm_htc_charger_proc_write,
};
#else
static const struct file_operations xm_htc_charger_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_charger_proc_read,
	.write = xm_htc_charger_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_gesture_dbclk(int16_t gesture_dbclk)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set gesture_dbclk %d\n", gesture_dbclk);
	ret = nvt_set_extend_custom_cmd(0x11, gesture_dbclk);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_gesture_dbclk(int16_t *gesture_dbclk)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x11, gesture_dbclk);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get gesture_dbclk: %d\n", *gesture_dbclk);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_gesture_dbclk_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t gesture_dbclk;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_gesture_dbclk(&gesture_dbclk);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "gesture_dbclk: %d\n", gesture_dbclk);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_gesture_dbclk_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t gesture_dbclk;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	gesture_dbclk = (int16_t)tmp;
	NVT_LOG("gesture_dbclk = %d\n", gesture_dbclk);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_gesture_dbclk(gesture_dbclk);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_gesture_dbclk_fops = {
	.proc_read = xm_htc_gesture_dbclk_proc_read,
	.proc_write = xm_htc_gesture_dbclk_proc_write,
};
#else
static const struct file_operations xm_htc_gesture_dbclk_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_gesture_dbclk_proc_read,
	.write = xm_htc_gesture_dbclk_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_flg_buf(int16_t flg_buf)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set flg_buf %d\n", flg_buf);
	ret = nvt_set_extend_custom_cmd(0x12, flg_buf);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_flg_buf(int16_t *flg_buf)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x12, flg_buf);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get flg_buf: %d\n", *flg_buf);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_flg_buf_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t flg_buf;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_flg_buf(&flg_buf);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "flg_buf: %d\n", flg_buf);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_flg_buf_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t flg_buf;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 6) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	flg_buf = (int16_t)tmp;
	NVT_LOG("flg_buf = %d\n", flg_buf);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_flg_buf(flg_buf);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_flg_buf_fops = {
	.proc_read = xm_htc_flg_buf_proc_read,
	.proc_write = xm_htc_flg_buf_proc_write,
};
#else
static const struct file_operations xm_htc_flg_buf_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_flg_buf_proc_read,
	.write = xm_htc_flg_buf_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_ic_log_level(int16_t ic_log_level)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set ic_log_level %d\n", ic_log_level);
	ret = nvt_set_extend_custom_cmd(0x13, ic_log_level);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_ic_log_level(int16_t *ic_log_level)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x13, ic_log_level);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get ic_log_level: %d\n", *ic_log_level);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_ic_log_level_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t ic_log_level;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_ic_log_level(&ic_log_level);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "ic_log_level: %d\n", ic_log_level);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_ic_log_level_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t ic_log_level;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	ic_log_level = (int16_t)tmp;
	NVT_LOG("ic_log_level = %d\n", ic_log_level);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_ic_log_level(ic_log_level);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_ic_log_level_fops = {
	.proc_read = xm_htc_ic_log_level_proc_read,
	.proc_write = xm_htc_ic_log_level_proc_write,
};
#else
static const struct file_operations xm_htc_ic_log_level_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_ic_log_level_proc_read,
	.write = xm_htc_ic_log_level_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_filter_level(int16_t filter_level)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set filter_level %d\n", filter_level);
	ret = nvt_set_extend_custom_cmd(0x14, filter_level);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_filter_level(int16_t *filter_level)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x14, filter_level);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get filter_level: %d\n", *filter_level);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_filter_level_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t filter_level;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_filter_level(&filter_level);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "filter_level: %d\n", filter_level);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_filter_level_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t filter_level;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	filter_level = (int16_t)tmp;
	NVT_LOG("filter_level = %d\n", filter_level);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_filter_level(filter_level);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_filter_level_fops = {
	.proc_read = xm_htc_filter_level_proc_read,
	.proc_write = xm_htc_filter_level_proc_write,
};
#else
static const struct file_operations xm_htc_filter_level_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_filter_level_proc_read,
	.write = xm_htc_filter_level_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_report_coordinate(int16_t report_coordinate)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set report_coordinate %d\n", report_coordinate);
	ts->xm_htc_report_coordinate = !!report_coordinate;
	ret = nvt_set_extend_custom_cmd(0x15, report_coordinate);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_report_coordinate(int16_t *report_coordinate)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x15, report_coordinate);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get report_coordinate: %d\n", *report_coordinate);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_report_coordinate_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t report_coordinate;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_report_coordinate(&report_coordinate);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "report_coordinate: %d\n", report_coordinate);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_report_coordinate_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t report_coordinate;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	report_coordinate = (int16_t)tmp;
	NVT_LOG("report_coordinate = %d\n", report_coordinate);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_report_coordinate(report_coordinate);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_report_coordinate_fops = {
	.proc_read = xm_htc_report_coordinate_proc_read,
	.proc_write = xm_htc_report_coordinate_proc_write,
};
#else
static const struct file_operations xm_htc_report_coordinate_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_report_coordinate_proc_read,
	.write = xm_htc_report_coordinate_proc_write,
};
#endif

int32_t nvt_xm_htc_set_idle_baseline_update(void)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set idle baseline update\n");
	ret = nvt_set_extend_custom_cmd(0x19, 0x01);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_idle_baseline_update(int16_t *idle_baseline_update)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x19, idle_baseline_update);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get idle baseline update: %d\n", *idle_baseline_update);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_idle_baseline_update_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t idle_baseline_update;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_idle_baseline_update(&idle_baseline_update);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "idle baseline update: %d\n", idle_baseline_update);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_idle_baseline_update_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t idle_baseline_update;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	idle_baseline_update = (int16_t)tmp;
	NVT_LOG("idle_baseline_update = %d\n", idle_baseline_update);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_idle_baseline_update();

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_idle_baseline_update_fops = {
	.proc_read = xm_htc_idle_baseline_update_proc_read,
	.proc_write = xm_htc_idle_baseline_update_proc_write,
};
#else
static const struct file_operations xm_htc_idle_baseline_update_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_idle_baseline_update_proc_read,
	.write = xm_htc_idle_baseline_update_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_fod_enable(int16_t fod_enable)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set fod_enable: %d\n", fod_enable);
	ret = nvt_set_extend_custom_cmd(0x1A, fod_enable);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_fod_enable(int16_t *fod_enable)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x1A, fod_enable);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get fod_enable: %d\n", *fod_enable);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_fod_enable_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t fod_enable;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_fod_enable(&fod_enable);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "fod_enable: %d\n", fod_enable);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_fod_enable_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t fod_enable;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	fod_enable = (int16_t)tmp;
	NVT_LOG("fod_enable = %d\n", fod_enable);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_fod_enable(fod_enable);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_fod_enable_fops = {
	.proc_read = xm_htc_fod_enable_proc_read,
	.proc_write = xm_htc_fod_enable_proc_write,
};
#else
static const struct file_operations xm_htc_fod_enable_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_fod_enable_proc_read,
	.write = xm_htc_fod_enable_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_click_gesture_enable(int16_t click_gesture_enable)
{
	int32_t ret = 0;

	ret = nvt_set_extend_custom_cmd(0x1B, click_gesture_enable);

	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	return ret;
}

static int32_t nvt_xm_htc_get_click_gesture_enable(int16_t *click_gesture_enable)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x1B, click_gesture_enable);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get click_gesture_enable: %d\n", *click_gesture_enable);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_click_gesture_enable_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t click_gesture_enable;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_click_gesture_enable(&click_gesture_enable);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "click_gesture_enable: %d\n", click_gesture_enable);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_click_gesture_enable_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t click_gesture_enable;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	click_gesture_enable = (int16_t)tmp;
	NVT_LOG("click_gesture_enable = %d\n", click_gesture_enable);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_click_gesture_enable(click_gesture_enable);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_click_gesture_enable_fops = {
	.proc_read = xm_htc_click_gesture_enable_proc_read,
	.proc_write = xm_htc_click_gesture_enable_proc_write,
};
#else
static const struct file_operations xm_htc_click_gesture_enable_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_click_gesture_enable_proc_read,
	.write = xm_htc_click_gesture_enable_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_base_refresh_enable(int16_t base_refresh_enable)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set base_refresh_enable: %d\n", base_refresh_enable);
	ret = nvt_set_extend_custom_cmd(0x1C, base_refresh_enable);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_base_refresh_enable(int16_t *base_refresh_enable)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x1C, base_refresh_enable);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get base_refresh_enable: %d\n", *base_refresh_enable);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_base_refresh_enable_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t base_refresh_enable;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_base_refresh_enable(&base_refresh_enable);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "base_refresh_enable: %d\n", base_refresh_enable);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_base_refresh_enable_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t base_refresh_enable;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	base_refresh_enable = (int16_t)tmp;
	NVT_LOG("base_refresh_enable = %d\n", base_refresh_enable);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_base_refresh_enable(base_refresh_enable);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_base_refresh_enable_fops = {
	.proc_read = xm_htc_base_refresh_enable_proc_read,
	.proc_write = xm_htc_base_refresh_enable_proc_write,
};
#else
static const struct file_operations xm_htc_base_refresh_enable_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_base_refresh_enable_proc_read,
	.write = xm_htc_base_refresh_enable_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_thp_base_trace_flag(int16_t thp_base_trace_flag)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set thp_base_trace_flag: %d\n", thp_base_trace_flag);
	ret = nvt_set_extend_custom_cmd(0x1D, thp_base_trace_flag);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_thp_base_trace_flag(int16_t *thp_base_trace_flag)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x1D, thp_base_trace_flag);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get thp_base_trace_flag: %d\n", *thp_base_trace_flag);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_thp_base_trace_flag_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t thp_base_trace_flag;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_thp_base_trace_flag(&thp_base_trace_flag);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "thp_base_trace_flag: %d\n", thp_base_trace_flag);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_thp_base_trace_flag_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t thp_base_trace_flag;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	thp_base_trace_flag = (int16_t)tmp;
	NVT_LOG("thp_base_trace_flag = %d\n", thp_base_trace_flag);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_thp_base_trace_flag(thp_base_trace_flag);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_thp_base_trace_flag_fops = {
	.proc_read = xm_htc_thp_base_trace_flag_proc_read,
	.proc_write = xm_htc_thp_base_trace_flag_proc_write,
};
#else
static const struct file_operations xm_htc_thp_base_trace_flag_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_thp_base_trace_flag_proc_read,
	.write = xm_htc_thp_base_trace_flag_proc_write,
};
#endif

int32_t nvt_xm_htc_set_idle_high_base_en(int16_t idle_high_base_en)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set idle_high_base_en: %d\n", idle_high_base_en);
	ret = nvt_set_extend_custom_cmd(0x1F, idle_high_base_en);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_idle_high_base_en(int16_t *idle_high_base_en)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x1F, idle_high_base_en);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get idle_high_base_en: %d\n", *idle_high_base_en);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_idle_high_base_en_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t idle_high_base_en;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_idle_high_base_en(&idle_high_base_en);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "idle_high_base_en: %d\n", idle_high_base_en);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_idle_high_base_en_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t idle_high_base_en;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	idle_high_base_en = (int16_t)tmp;
	NVT_LOG("idle_high_base_en = %d\n", idle_high_base_en);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_idle_high_base_en(idle_high_base_en);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_idle_high_base_en_fops = {
	.proc_read = xm_htc_idle_high_base_en_proc_read,
	.proc_write = xm_htc_idle_high_base_en_proc_write,
};
#else
static const struct file_operations xm_htc_idle_high_base_en_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_idle_high_base_en_proc_read,
	.write = xm_htc_idle_high_base_en_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_mc_scan_en(int16_t mc_scan_en)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set mc_scan_en: %d\n", mc_scan_en);
	ret = nvt_set_extend_custom_cmd(0x23, mc_scan_en);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_mc_scan_en(int16_t *mc_scan_en)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x23, mc_scan_en);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get mc_scan_en: %d\n", *mc_scan_en);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_mc_scan_en_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t mc_scan_en;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_mc_scan_en(&mc_scan_en);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "mc_scan_en: %d\n", mc_scan_en);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_mc_scan_en_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t mc_scan_en;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	mc_scan_en = (int16_t)tmp;
	NVT_LOG("mc_scan_en = %d\n", mc_scan_en);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_mc_scan_en(mc_scan_en);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_mc_scan_en_fops = {
	.proc_read = xm_htc_mc_scan_en_proc_read,
	.proc_write = xm_htc_mc_scan_en_proc_write,
};
#else
static const struct file_operations xm_htc_mc_scan_en_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_mc_scan_en_proc_read,
	.write = xm_htc_mc_scan_en_proc_write,
};
#endif

static int32_t nvt_xm_htc_set_sc_scan_en(int16_t sc_scan_en)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set sc_scan_en: %d\n", sc_scan_en);
	ret = nvt_set_extend_custom_cmd(0x24, sc_scan_en);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static int32_t nvt_xm_htc_get_sc_scan_en(int16_t *sc_scan_en)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x24, sc_scan_en);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get sc_scan_en: %d\n", *sc_scan_en);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_sc_scan_en_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t sc_scan_en;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_sc_scan_en(&sc_scan_en);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "sc_scan_en: %d\n", sc_scan_en);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_sc_scan_en_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t sc_scan_en;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	sc_scan_en = (int16_t)tmp;
	NVT_LOG("sc_scan_en = %d\n", sc_scan_en);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_sc_scan_en(sc_scan_en);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_sc_scan_en_fops = {
	.proc_read = xm_htc_sc_scan_en_proc_read,
	.proc_write = xm_htc_sc_scan_en_proc_write,
};
#else
static const struct file_operations xm_htc_sc_scan_en_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_sc_scan_en_proc_read,
	.write = xm_htc_sc_scan_en_proc_write,
};
#endif

int32_t nvt_xm_htc_set_nonui_tp_on_off(int16_t mode)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	//mode 0 : leave nonui/pocket, tp on, support both gesture and fod
	//mode 1 : enter nonui/pocket, tp on, disable gesture and support fod
	//mode 2 : device upside down few seconds, tp off
	NVT_LOG("set nonui_tp_on_off mode: %d\n", mode);
	pm_stay_awake(&ts->client->dev);
	ret = nvt_set_extend_custom_cmd(0x25, mode);
	pm_relax(&ts->client->dev);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_nonui_tp_on_off_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t mode;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	mode = (int16_t)tmp;
	NVT_LOG("nonui_tp_on_off mode = %d\n", mode);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_nonui_tp_on_off(mode);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_nonui_tp_on_off_fops = {
	.proc_write = xm_htc_nonui_tp_on_off_proc_write,
};
#else
static const struct file_operations xm_htc_nonui_tp_on_off_fops = {
	.owner = THIS_MODULE,
	.write = xm_htc_nonui_tp_on_off_proc_write,
};
#endif

int32_t nvt_xm_htc_set_temperature(int16_t temperature)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set temperature: %d\n", temperature);
	ret = nvt_set_extend_custom_cmd(0x29, temperature);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_temperature_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t temperature;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 7) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	temperature = (int16_t)tmp;
	NVT_LOG("temperature = %d\n", temperature);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_temperature(temperature);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_temperature_fops = {
	.proc_write = xm_htc_temperature_proc_write,
};
#else
static const struct file_operations xm_htc_temperature_fops = {
	.owner = THIS_MODULE,
	.write = xm_htc_temperature_proc_write,
};
#endif

int32_t nvt_xm_htc_set_fod_attn_status(int16_t fod_attn_status)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	NVT_LOG("set fod_attn_status: %d\n", fod_attn_status);
	ret = nvt_set_extend_custom_cmd(0x28, fod_attn_status);
	if (ret < 0) {
		NVT_ERR("nvt_set_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

int32_t nvt_xm_htc_get_fod_attn_status(int16_t *fod_attn_status)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	ret = nvt_get_extend_custom_cmd(0x28, fod_attn_status);
	if (ret < 0) {
		NVT_ERR("nvt_get_extend_custom_cmd fail! ret=%d\n", ret);
		goto out;
	}
	NVT_LOG("get fod_attn_status: %d\n", *fod_attn_status);

out:
	NVT_LOG("--\n");
	return ret;
}

static ssize_t xm_htc_fod_attn_status_proc_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	static int finished = 0;
	int32_t cnt = 0;
	int32_t len = 0;
	int16_t fod_attn_status;
	char tmp_buf[64];

	NVT_LOG("++\n");

	/*
	* We return 0 to indicate end of file, that we have
	* no more information. Otherwise, processes will
	* continue to read from us in an endless loop.
	*/
	if (finished) {
		NVT_LOG("read END\n");
		finished = 0;
		return 0;
	}
	finished = 1;

	if (mutex_lock_interruptible(&ts->lock)) {
		return -ERESTARTSYS;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_get_fod_attn_status(&fod_attn_status);

	mutex_unlock(&ts->lock);

	cnt = snprintf(tmp_buf, sizeof(tmp_buf), "fod_attn_status: %d\n", fod_attn_status);
	if (copy_to_user(buf, tmp_buf, sizeof(tmp_buf))) {
		NVT_ERR("copy_to_user() error!\n");
		return -EFAULT;
	}
	buf += cnt;
	len += cnt;

	NVT_LOG("--\n");
	return len;
}

static ssize_t xm_htc_fod_attn_status_proc_write(struct file *filp,const char __user *buf, size_t count, loff_t *f_pos)
{
	int32_t ret;
	int32_t tmp;
	int16_t fod_attn_status;
	char *tmp_buf = NULL;

	NVT_LOG("++\n");

	if (count == 0 || count > 2) {
		NVT_ERR("Invalid value! count = %zu\n", count);
		ret = -EINVAL;
		goto out;
	}

	tmp_buf = kzalloc(count + 1, GFP_KERNEL);
	if (!tmp_buf) {
		NVT_ERR("Allocate tmp_buf fail!\n");
		ret = -ENOMEM;
		goto out;
	}
	if (copy_from_user(tmp_buf, buf, count)) {
		NVT_ERR("copy_from_user() error!\n");
		ret = -EFAULT;
		goto out;
	}

	ret = sscanf(tmp_buf, "%d", &tmp);
	if (ret != 1) {
		NVT_ERR("Invalid value! ret = %d\n", ret);
		ret = -EINVAL;
		goto out;
	}
	fod_attn_status = (int16_t)tmp;
	NVT_LOG("fod_attn_status = %d\n", fod_attn_status);

	if (mutex_lock_interruptible(&ts->lock)) {
		ret = -ERESTARTSYS;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	nvt_xm_htc_set_fod_attn_status(fod_attn_status);

	mutex_unlock(&ts->lock);

	ret = count;
out:
	if (tmp_buf)
		kfree(tmp_buf);
	NVT_LOG("--\n");
	return ret;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops  xm_htc_fod_attn_status_fops = {
	.proc_read = xm_htc_fod_attn_status_proc_read,
	.proc_write = xm_htc_fod_attn_status_proc_write,
};
#else
static const struct file_operations xm_htc_fod_attn_status_fops = {
	.owner = THIS_MODULE,
	.read  = xm_htc_fod_attn_status_proc_read,
	.write = xm_htc_fod_attn_status_proc_write,
};
#endif

#endif /* #if TOUCH_THP_SUPPORT */

/*******************************************************
Description:
	Novatek touchscreen extra function proc. file node
	initial function.

return:
	Executive outcomes. 0---succeed. -12---failed.
*******************************************************/
int32_t nvt_extra_proc_init(void)
{
	NVT_proc_fw_version_entry = proc_create(NVT_FW_VERSION, 0444, NULL,&nvt_fw_version_fops);
	if (NVT_proc_fw_version_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", NVT_FW_VERSION);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", NVT_FW_VERSION);
	}

	NVT_proc_baseline_entry = proc_create(NVT_BASELINE, 0444, NULL,&nvt_baseline_fops);
	if (NVT_proc_baseline_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", NVT_BASELINE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", NVT_BASELINE);
	}

	NVT_proc_raw_entry = proc_create(NVT_RAW, 0444, NULL,&nvt_raw_fops);
	if (NVT_proc_raw_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", NVT_RAW);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", NVT_RAW);
	}

	NVT_proc_diff_entry = proc_create(NVT_DIFF, 0444, NULL,&nvt_diff_fops);
	if (NVT_proc_diff_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", NVT_DIFF);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", NVT_DIFF);
	}

	//thp start 6.9
#if TOUCH_THP_SUPPORT
	NVT_proc_eventbuf_debug_entry = proc_create(NVT_EVENTBUF_DEBUG, 0444, NULL,&nvt_eventbuf_debug_fops);
	if (NVT_proc_eventbuf_debug_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", NVT_EVENTBUF_DEBUG);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", NVT_EVENTBUF_DEBUG);
	}

	NVT_proc_fw_debug_frame_data_switch_entry = proc_create(NVT_FW_DEBUG_FRAME_DATA_SWITCH, 0666, NULL, &nvt_fw_debug_frame_data_switch_fops);
	if ( NVT_proc_fw_debug_frame_data_switch_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", NVT_FW_DEBUG_FRAME_DATA_SWITCH);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", NVT_FW_DEBUG_FRAME_DATA_SWITCH);
	}

	XM_HTC_proc_op_mode_entry = proc_create(XM_HTC_OP_MODE, 0666, NULL, &xm_htc_op_mode_fops);
	if ( XM_HTC_proc_op_mode_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_OP_MODE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_OP_MODE);
	}

	XM_HTC_proc_idle_wake_th_entry = proc_create(XM_HTC_IDLE_WAKE_TH, 0666, NULL, &xm_htc_idle_wake_th_fops);
	if ( XM_HTC_proc_idle_wake_th_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_IDLE_WAKE_TH);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_IDLE_WAKE_TH);
	}

	XM_HTC_proc_stylus_enable_entry = proc_create(XM_HTC_STYLUS_ENABLE, 0666, NULL, &xm_htc_stylus_enable_fops);
	if ( XM_HTC_proc_stylus_enable_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_STYLUS_ENABLE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_STYLUS_ENABLE);
	}

	XM_HTC_proc_stylus_only_entry = proc_create(XM_HTC_STYLUS_ONLY, 0666, NULL, &xm_htc_stylus_only_fops);
	if ( XM_HTC_proc_stylus_only_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_STYLUS_ONLY);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_STYLUS_ONLY);
	}

	XM_HTC_proc_raw_data_type_entry = proc_create(XM_HTC_RAW_DATA_TYPE, 0666, NULL, &xm_htc_raw_data_type_fops);
	if ( XM_HTC_proc_raw_data_type_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_RAW_DATA_TYPE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_RAW_DATA_TYPE);
	}

	XM_HTC_proc_gesture_switch_entry = proc_create(XM_HTC_GESTURE_SWITCH, 0666, NULL, &xm_htc_gesture_switch_fops);
	if ( XM_HTC_proc_gesture_switch_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_GESTURE_SWITCH);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_GESTURE_SWITCH);
	}

	XM_HTC_proc_sw_reset_entry = proc_create(XM_HTC_SW_RESET, 0666, NULL, &xm_htc_sw_reset_fops);
	if ( XM_HTC_proc_sw_reset_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_SW_RESET);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_SW_RESET);
	}

	XM_HTC_proc_fh_enable_entry = proc_create(XM_HTC_FH_ENABLE, 0666, NULL, &xm_htc_fh_enable_fops);
	if ( XM_HTC_proc_fh_enable_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_FH_ENABLE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_FH_ENABLE);
	}

	XM_HTC_proc_scan_freq_no_entry = proc_create(XM_HTC_SCAN_FREQ_NO, 0666, NULL, &xm_htc_scan_freq_no_fops);
	if ( XM_HTC_proc_scan_freq_no_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_SCAN_FREQ_NO);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_SCAN_FREQ_NO);
	}

	XM_HTC_proc_scan_freq_entry = proc_create(XM_HTC_SCAN_FREQ, 0666, NULL, &xm_htc_scan_freq_fops);
	if ( XM_HTC_proc_scan_freq_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_SCAN_FREQ);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_SCAN_FREQ);
	}

	XM_HTC_proc_report_rate_entry = proc_create(XM_HTC_REPORT_RATE, 0666, NULL, &xm_htc_report_rate_fops);
	if ( XM_HTC_proc_report_rate_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_REPORT_RATE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_REPORT_RATE);
	}

	XM_HTC_proc_pen_scan_rate_entry = proc_create(XM_HTC_PEN_SCAN_RATE, 0666, NULL, &xm_htc_pen_scan_rate_fops);
	if ( XM_HTC_proc_pen_scan_rate_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_PEN_SCAN_RATE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_PEN_SCAN_RATE);
	}

	XM_HTC_proc_mc_calibration_en_entry = proc_create(XM_HTC_MC_CALIBRATION_EN, 0666, NULL, &xm_htc_mc_calibration_en_fops);
	if ( XM_HTC_proc_mc_calibration_en_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_MC_CALIBRATION_EN);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_MC_CALIBRATION_EN);
	}

	XM_HTC_proc_int_state_entry = proc_create(XM_HTC_INT_STATE, 0666, NULL, &xm_htc_int_state_fops);
	if ( XM_HTC_proc_int_state_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_INT_STATE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_INT_STATE);
	}

	XM_HTC_proc_single_step_entry = proc_create(XM_HTC_SINGLE_STEP, 0666, NULL, &xm_htc_single_step_fops);
	if ( XM_HTC_proc_single_step_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_SINGLE_STEP);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_SINGLE_STEP);
	}

	XM_HTC_proc_game_mode_entry = proc_create(XM_HTC_GAME_MODE, 0666, NULL, &xm_htc_game_mode_fops);
	if ( XM_HTC_proc_game_mode_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_GAME_MODE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_GAME_MODE);
	}

	XM_HTC_proc_charger_entry = proc_create(XM_HTC_CHARGER, 0666, NULL, &xm_htc_charger_fops);
	if ( XM_HTC_proc_charger_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_CHARGER);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_CHARGER);
	}

	XM_HTC_proc_gesture_dbclk_entry = proc_create(XM_HTC_GESTURE_DBCLK, 0666, NULL, &xm_htc_gesture_dbclk_fops);
	if ( XM_HTC_proc_gesture_dbclk_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_GESTURE_DBCLK);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_GESTURE_DBCLK);
	}

	XM_HTC_proc_flg_buf_entry = proc_create(XM_HTC_FLG_BUF, 0666, NULL, &xm_htc_flg_buf_fops);
	if ( XM_HTC_proc_flg_buf_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_FLG_BUF);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_FLG_BUF);
	}

	XM_HTC_proc_ic_log_level_entry = proc_create(XM_HTC_IC_LOG_LEVEL, 0666, NULL, &xm_htc_ic_log_level_fops);
	if ( XM_HTC_proc_ic_log_level_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_IC_LOG_LEVEL);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_IC_LOG_LEVEL);
	}

	XM_HTC_proc_filter_level_entry = proc_create(XM_HTC_FILTER_LEVEL, 0666, NULL, &xm_htc_filter_level_fops);
	if ( XM_HTC_proc_filter_level_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_FILTER_LEVEL);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_FILTER_LEVEL);
	}

	XM_HTC_proc_report_coordinate_entry = proc_create(XM_HTC_REPORT_COORDINATE, 0666, NULL, &xm_htc_report_coordinate_fops);
	if ( XM_HTC_proc_report_coordinate_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_REPORT_COORDINATE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_REPORT_COORDINATE);
	}

	XM_HTC_proc_idle_baseline_update_entry = proc_create(XM_HTC_IDLE_BASELINE_UPDATE, 0666, NULL, &xm_htc_idle_baseline_update_fops);
	if ( XM_HTC_proc_idle_baseline_update_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_IDLE_BASELINE_UPDATE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_IDLE_BASELINE_UPDATE);
	}

	XM_HTC_proc_fod_enable_entry = proc_create(XM_HTC_FOD_ENABLE, 0666, NULL, &xm_htc_fod_enable_fops);
	if ( XM_HTC_proc_fod_enable_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_FOD_ENABLE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_FOD_ENABLE);
	}

	XM_HTC_proc_click_gesture_enable_entry = proc_create(XM_HTC_CLICK_GESTURE_ENABLE, 0666, NULL, &xm_htc_click_gesture_enable_fops);
	if ( XM_HTC_proc_click_gesture_enable_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_CLICK_GESTURE_ENABLE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_CLICK_GESTURE_ENABLE);
	}

	XM_HTC_proc_base_refresh_enable_entry = proc_create(XM_HTC_BASE_REFRESH_ENABLE, 0666, NULL, &xm_htc_base_refresh_enable_fops);
	if ( XM_HTC_proc_base_refresh_enable_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_BASE_REFRESH_ENABLE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_BASE_REFRESH_ENABLE);
	}

	XM_HTC_proc_thp_base_trace_flag_entry = proc_create(XM_HTC_THP_BASE_TRACE_FLAG, 0666, NULL, &xm_htc_thp_base_trace_flag_fops);
	if ( XM_HTC_proc_thp_base_trace_flag_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_THP_BASE_TRACE_FLAG);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_THP_BASE_TRACE_FLAG);
	}

	XM_HTC_proc_idle_high_base_en_entry = proc_create(XM_HTC_IDLE_HIGH_BASE_EN, 0666, NULL, &xm_htc_idle_high_base_en_fops);
	if ( XM_HTC_proc_idle_high_base_en_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_IDLE_HIGH_BASE_EN);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_IDLE_HIGH_BASE_EN);
	}

	XM_HTC_proc_mc_scan_en_entry = proc_create(XM_HTC_MC_SCAN_EN, 0666, NULL, &xm_htc_mc_scan_en_fops);
	if ( XM_HTC_proc_mc_scan_en_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_MC_SCAN_EN);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_MC_SCAN_EN);
	}

	XM_HTC_proc_sc_scan_en_entry = proc_create(XM_HTC_SC_SCAN_EN, 0666, NULL, &xm_htc_sc_scan_en_fops);
	if ( XM_HTC_proc_sc_scan_en_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_SC_SCAN_EN);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_SC_SCAN_EN);
	}

	XM_HTC_proc_nonui_tp_on_off_entry = proc_create(XM_HTC_NONUI_TP_ON_OFF, 0666, NULL, &xm_htc_nonui_tp_on_off_fops);
	if ( XM_HTC_proc_nonui_tp_on_off_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_NONUI_TP_ON_OFF);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_NONUI_TP_ON_OFF);
	}

	XM_HTC_proc_temperature_entry = proc_create(XM_HTC_TEMPERATURE, 0666, NULL, &xm_htc_temperature_fops);
	if ( XM_HTC_proc_temperature_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_TEMPERATURE);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_TEMPERATURE);
	}

	XM_HTC_proc_fod_attn_status_entry = proc_create(XM_HTC_FOD_ATTN_STATUS, 0666, NULL, &xm_htc_fod_attn_status_fops);
	if ( XM_HTC_proc_fod_attn_status_entry == NULL) {
		NVT_ERR("create proc/%s Failed!\n", XM_HTC_FOD_ATTN_STATUS);
		return -ENOMEM;
	} else {
		NVT_LOG("create proc/%s Succeeded!\n", XM_HTC_FOD_ATTN_STATUS);
	}
#endif /* #if TOUCH_THP_SUPPORT */

	return 0;
}

/*******************************************************
Description:
	Novatek touchscreen extra function proc. file node
	deinitial function.

return:
	n.a.
*******************************************************/
void nvt_extra_proc_deinit(void)
{
	if (NVT_proc_fw_version_entry != NULL) {
		remove_proc_entry(NVT_FW_VERSION, NULL);
		NVT_proc_fw_version_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", NVT_FW_VERSION);
	}

	if (NVT_proc_baseline_entry != NULL) {
		remove_proc_entry(NVT_BASELINE, NULL);
		NVT_proc_baseline_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", NVT_BASELINE);
	}

	if (NVT_proc_raw_entry != NULL) {
		remove_proc_entry(NVT_RAW, NULL);
		NVT_proc_raw_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", NVT_RAW);
	}

	if (NVT_proc_diff_entry != NULL) {
		remove_proc_entry(NVT_DIFF, NULL);
		NVT_proc_diff_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", NVT_DIFF);
	}

#if TOUCH_THP_SUPPORT
	if (NVT_proc_eventbuf_debug_entry != NULL) {
		remove_proc_entry(NVT_EVENTBUF_DEBUG, NULL);
		NVT_proc_eventbuf_debug_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", NVT_EVENTBUF_DEBUG);
	}

	if (NVT_proc_fw_debug_frame_data_switch_entry != NULL) {
		remove_proc_entry(NVT_FW_DEBUG_FRAME_DATA_SWITCH, NULL);
		NVT_proc_fw_debug_frame_data_switch_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", NVT_FW_DEBUG_FRAME_DATA_SWITCH);
	}

	if (XM_HTC_proc_op_mode_entry != NULL) {
		remove_proc_entry(XM_HTC_OP_MODE, NULL);
		XM_HTC_proc_op_mode_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_OP_MODE);
	}

	if (XM_HTC_proc_idle_wake_th_entry != NULL) {
		remove_proc_entry(XM_HTC_IDLE_WAKE_TH, NULL);
		XM_HTC_proc_idle_wake_th_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_IDLE_WAKE_TH);
	}

	if (XM_HTC_proc_stylus_enable_entry != NULL) {
		remove_proc_entry(XM_HTC_STYLUS_ENABLE, NULL);
		XM_HTC_proc_stylus_enable_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_STYLUS_ENABLE);
	}

	if (XM_HTC_proc_stylus_only_entry != NULL) {
		remove_proc_entry(XM_HTC_STYLUS_ONLY, NULL);
		XM_HTC_proc_stylus_only_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_STYLUS_ONLY);
	}

	if (XM_HTC_proc_raw_data_type_entry != NULL) {
		remove_proc_entry(XM_HTC_RAW_DATA_TYPE, NULL);
		XM_HTC_proc_raw_data_type_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_RAW_DATA_TYPE);
	}

	if (XM_HTC_proc_gesture_switch_entry != NULL) {
		remove_proc_entry(XM_HTC_GESTURE_SWITCH, NULL);
		XM_HTC_proc_gesture_switch_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_GESTURE_SWITCH);
	}

	if (XM_HTC_proc_sw_reset_entry != NULL) {
		remove_proc_entry(XM_HTC_SW_RESET, NULL);
		XM_HTC_proc_sw_reset_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_SW_RESET);
	}

	if (XM_HTC_proc_fh_enable_entry != NULL) {
		remove_proc_entry(XM_HTC_FH_ENABLE, NULL);
		XM_HTC_proc_fh_enable_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_FH_ENABLE);
	}

	if (XM_HTC_proc_scan_freq_no_entry != NULL) {
		remove_proc_entry(XM_HTC_SCAN_FREQ_NO, NULL);
		XM_HTC_proc_scan_freq_no_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_SCAN_FREQ_NO);
	}

	if (XM_HTC_proc_scan_freq_entry != NULL) {
		remove_proc_entry(XM_HTC_SCAN_FREQ, NULL);
		XM_HTC_proc_scan_freq_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_SCAN_FREQ);
	}

	if (XM_HTC_proc_report_rate_entry != NULL) {
		remove_proc_entry(XM_HTC_REPORT_RATE, NULL);
		XM_HTC_proc_report_rate_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_REPORT_RATE);
	}

	if (XM_HTC_proc_pen_scan_rate_entry != NULL) {
		remove_proc_entry(XM_HTC_PEN_SCAN_RATE, NULL);
		XM_HTC_proc_pen_scan_rate_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_PEN_SCAN_RATE);
	}

	if (XM_HTC_proc_mc_calibration_en_entry != NULL) {
		remove_proc_entry(XM_HTC_MC_CALIBRATION_EN, NULL);
		XM_HTC_proc_mc_calibration_en_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_MC_CALIBRATION_EN);
	}

	if (XM_HTC_proc_int_state_entry != NULL) {
		remove_proc_entry(XM_HTC_INT_STATE, NULL);
		XM_HTC_proc_int_state_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_INT_STATE);
	}

	if (XM_HTC_proc_single_step_entry != NULL) {
		remove_proc_entry(XM_HTC_SINGLE_STEP, NULL);
		XM_HTC_proc_single_step_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_SINGLE_STEP);
	}

	if (XM_HTC_proc_game_mode_entry != NULL) {
		remove_proc_entry(XM_HTC_GAME_MODE, NULL);
		XM_HTC_proc_game_mode_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_GAME_MODE);
	}

	if (XM_HTC_proc_charger_entry != NULL) {
		remove_proc_entry(XM_HTC_CHARGER, NULL);
		XM_HTC_proc_charger_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_CHARGER);
	}

	if (XM_HTC_proc_gesture_dbclk_entry != NULL) {
		remove_proc_entry(XM_HTC_GESTURE_DBCLK, NULL);
		XM_HTC_proc_gesture_dbclk_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_GESTURE_DBCLK);
	}

	if (XM_HTC_proc_flg_buf_entry != NULL) {
		remove_proc_entry(XM_HTC_FLG_BUF, NULL);
		XM_HTC_proc_flg_buf_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_FLG_BUF);
	}

	if (XM_HTC_proc_ic_log_level_entry != NULL) {
		remove_proc_entry(XM_HTC_IC_LOG_LEVEL, NULL);
		XM_HTC_proc_ic_log_level_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_IC_LOG_LEVEL);
	}

	if (XM_HTC_proc_filter_level_entry != NULL) {
		remove_proc_entry(XM_HTC_FILTER_LEVEL, NULL);
		XM_HTC_proc_filter_level_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_FILTER_LEVEL);
	}

	if (XM_HTC_proc_report_coordinate_entry != NULL) {
		remove_proc_entry(XM_HTC_REPORT_COORDINATE, NULL);
		XM_HTC_proc_report_coordinate_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_REPORT_COORDINATE);
	}

	if (XM_HTC_proc_idle_baseline_update_entry != NULL) {
		remove_proc_entry(XM_HTC_IDLE_BASELINE_UPDATE, NULL);
		XM_HTC_proc_idle_baseline_update_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_IDLE_BASELINE_UPDATE);
	}

	if (XM_HTC_proc_fod_enable_entry != NULL) {
		remove_proc_entry(XM_HTC_FOD_ENABLE, NULL);
		XM_HTC_proc_fod_enable_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_FOD_ENABLE);
	}

	if (XM_HTC_proc_click_gesture_enable_entry != NULL) {
		remove_proc_entry(XM_HTC_CLICK_GESTURE_ENABLE, NULL);
		XM_HTC_proc_click_gesture_enable_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_CLICK_GESTURE_ENABLE);
	}

	if (XM_HTC_proc_base_refresh_enable_entry != NULL) {
		remove_proc_entry(XM_HTC_BASE_REFRESH_ENABLE, NULL);
		XM_HTC_proc_base_refresh_enable_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_BASE_REFRESH_ENABLE);
	}

	if (XM_HTC_proc_thp_base_trace_flag_entry != NULL) {
		remove_proc_entry(XM_HTC_THP_BASE_TRACE_FLAG, NULL);
		XM_HTC_proc_thp_base_trace_flag_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_THP_BASE_TRACE_FLAG);
	}

	if (XM_HTC_proc_idle_high_base_en_entry != NULL) {
		remove_proc_entry(XM_HTC_IDLE_HIGH_BASE_EN, NULL);
		XM_HTC_proc_idle_high_base_en_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_IDLE_HIGH_BASE_EN);
	}

	if (XM_HTC_proc_mc_scan_en_entry != NULL) {
		remove_proc_entry(XM_HTC_MC_SCAN_EN, NULL);
		XM_HTC_proc_mc_scan_en_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_MC_SCAN_EN);
	}

	if (XM_HTC_proc_sc_scan_en_entry != NULL) {
		remove_proc_entry(XM_HTC_SC_SCAN_EN, NULL);
		XM_HTC_proc_sc_scan_en_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_SC_SCAN_EN);
	}

	if (XM_HTC_proc_nonui_tp_on_off_entry != NULL) {
		remove_proc_entry(XM_HTC_NONUI_TP_ON_OFF, NULL);
		XM_HTC_proc_nonui_tp_on_off_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_NONUI_TP_ON_OFF);
	}

	if (XM_HTC_proc_temperature_entry != NULL) {
		remove_proc_entry(XM_HTC_TEMPERATURE, NULL);
		XM_HTC_proc_temperature_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_TEMPERATURE);
	}

	if (XM_HTC_proc_fod_attn_status_entry != NULL) {
		remove_proc_entry(XM_HTC_FOD_ATTN_STATUS, NULL);
		XM_HTC_proc_fod_attn_status_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", XM_HTC_FOD_ATTN_STATUS);
	}
#endif /* #if TOUCH_THP_SUPPORT */
	//thp end 6.9
}
#endif
