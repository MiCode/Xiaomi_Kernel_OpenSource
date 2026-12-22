/*
 * Copyright (C) 2024 Novatek, Inc.
 *
 * $Revision: 69288 $
 * $Date: 2020-09-23 18:44:22 +0800 (週三, 23 九月 2020) $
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
#ifndef 	_LINUX_NVT_TOUCH_H
#define		_LINUX_NVT_TOUCH_H

#include <linux/rtc.h>
#include <linux/time.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/input.h>
#include <linux/of.h>
#include <linux/spi/spi.h>
#include <linux/uaccess.h>
#include <linux/version.h>
#include <linux/debugfs.h>
#include <linux/pm_qos.h>
#ifdef CONFIG_OF
#include <linux/of_gpio.h>
#include <linux/regulator/consumer.h>
#endif


#ifdef CONFIG_HAS_EARLYSUSPEND
#include <linux/earlysuspend.h>
#endif

#define CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#include "../xiaomi/xiaomi_touch.h"
#include <linux/power_supply.h>
#endif

//#ifdef CONFIG_DRM_PANEL
//#include <linux/soc/qcom/panel_event_notifier.h>
//#endif

#include "nt38xxx_mem_map.h"

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 1, 0)
#define BUS_DRIVER_REMOVE_VOID_RETURN
#endif
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 15, 0)
#define SPI_CS_DELAY
#endif
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 6, 0)
#define HAVE_PROC_OPS
#endif
#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 14, 0)
#define HAVE_VFS_WRITE
#endif
#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 13, 0)
#define reinit_completion(x) INIT_COMPLETION(*(x))
#endif

#ifdef CONFIG_MTK_SPI
/* Please copy mt_spi.h file under mtk spi driver folder */
#include "mt_spi.h"
#endif

#ifdef CONFIG_SPI_MT65XX
#include <linux/platform_data/spi-mt65xx.h>
#endif

#define NVT_DEBUG 1

/* SPI Pinctrl setup */
#define PINCTRL_STATE_ACTIVE		"pmx_ts_active"
#define PINCTRL_STATE_SUSPEND		"pmx_ts_suspend"
/* SPI Pinctrl setup end */

//---GPIO number---
#define NVTTOUCH_RST_PIN 980
#define NVTTOUCH_INT_PIN 943


//---INT trigger mode---
//#define IRQ_TYPE_EDGE_RISING 1
//#define IRQ_TYPE_EDGE_FALLING 2
#define INT_TRIGGER_TYPE IRQ_TYPE_EDGE_RISING

//---bus transfer length---
#define BUS_TRANSFER_LENGTH 256

//---SPI driver info.---
#define NVT_SPI_NAME "NVT-lhasa"

#if NVT_DEBUG
#define NVT_LOG(fmt, args...) \
do { \
	struct rtc_time tm; \
	struct timespec64 tv; \
	unsigned long local_time; \
	ktime_get_real_ts64(&tv); \
	local_time = (u32)(tv.tv_sec - (sys_tz.tz_minuteswest * 60)); \
	rtc_time64_to_tm(local_time, &tm); \
	pr_err("[%02d:%02d:%02d.%03zu] [%s] %s %d: " fmt, tm.tm_hour, tm.tm_min, tm.tm_sec, tv.tv_nsec/1000000, NVT_SPI_NAME, __func__, __LINE__, ##args); \
} while(0)
#else
#define NVT_LOG(fmt, args...) \
do { \
	struct rtc_time tm; \
	struct timespec64 tv; \
	unsigned long local_time; \
	ktime_get_real_ts64(&tv); \
	local_time = (u32)(tv.tv_sec - (sys_tz.tz_minuteswest * 60)); \
	rtc_time64_to_tm(local_time, &tm); \
	pr_err("[%02d:%02d:%02d.%03zu] [%s] %s %d: " fmt, tm.tm_hour, tm.tm_min, tm.tm_sec, tv.tv_nsec/1000000, NVT_SPI_NAME, __func__, __LINE__, ##args); \
} while(0)
#endif
#define NVT_ERR(fmt, args...) \
do { \
	struct rtc_time tm; \
	struct timespec64 tv; \
	unsigned long local_time; \
	ktime_get_real_ts64(&tv); \
	local_time = (u32)(tv.tv_sec - (sys_tz.tz_minuteswest * 60)); \
	rtc_time64_to_tm(local_time, &tm); \
	pr_err("[%02d:%02d:%02d.%03zu] [%s] %s %d: " fmt, tm.tm_hour, tm.tm_min, tm.tm_sec, tv.tv_nsec/1000000, NVT_SPI_NAME, __func__, __LINE__, ##args); \
} while(0)

//---Input device info.---
#define NVT_TS_NAME "NVTCapacitiveTouchScreen"
#define NVT_PEN_NAME "NVTCapacitivePen"

//---Touch info.---
#define TOUCH_MAX_WIDTH 1672
#define TOUCH_MAX_HEIGHT 2364
#define PEN_MAX_WIDTH 2364
#define PEN_MAX_HEIGHT 1672
#define TOUCH_MAX_FINGER_NUM 10
#define TOUCH_FORCE_NUM 1000
#define TOUCH_RX_NUM 30
#define TOUCH_TX_NUM 42
//thp start 6.8
#define SUPER_RESOLUTION_FACOTR 100
//thp end 6.8
#define XM_HTC_DEFAULT_FINGER_PACKET_LEN   0x0365 // TBD
#define XM_HTC_DEFAULT_STYLUS_PACKET_LEN   0x0509 // TBD

#define FW_DEBUG_FRAME_OFFSET 3752
#define FW_DEBUG_FRAME_DATA_DUMP_TYPE_LEN 2
#define FW_DEBUG_FRAME_DATA_2D_LEN 2520
#define FW_DEBUG_FRAME_DATA_SELF_LEN 144
#define FW_DEBUG_FRAME_DATA_TOTAL_LEN (FW_DEBUG_FRAME_DATA_2D_LEN + FW_DEBUG_FRAME_DATA_SELF_LEN) // shoud not exceed NOVA_THP_FRAME_SIZE
#define FW_DEBUG_FRAME_DATA_PACKET_SIZE \
	(FW_DEBUG_FRAME_OFFSET + FW_DEBUG_FRAME_DATA_DUMP_TYPE_LEN + \
	 FW_DEBUG_FRAME_DATA_TOTAL_LEN - EVENTBUF_DEBUG_LEN)

//---for Pen---
#define PEN_PRESSURE_MAX (8191)
#define PEN_DISTANCE_MAX (1)
#define PEN_TILT_MIN (-60)
#define PEN_TILT_MAX (60)

/* Enable only when module have tp reset pin and connected to host */
#define NVT_TOUCH_SUPPORT_HW_RST 0

//---Customerized func.---
#define NVT_TOUCH_PROC 1
#define NVT_TOUCH_EXT_PROC 1
#define NVT_TOUCH_MP 1
#define MT_PROTOCOL_B 1
#define WAKEUP_GESTURE 1
#if WAKEUP_GESTURE
extern const uint16_t gesture_key_array[];
#endif
#define BOOT_UPDATE_FIRMWARE 1
#define BOOT_UPDATE_FIRMWARE_NAME "novatek_ts_fw.bin"
#define BOOT_UPDATE_FIRMWARE_NAME_VOX_0  "novatek_lhasa_fw_0.bin"
#define BOOT_UPDATE_FIRMWARE_NAME_VOX_1  "novatek_lhasa_fw_1.bin"
#define MP_UPDATE_FIRMWARE_NAME   "novatek_ts_mp.bin"
#define MP_UPDATE_FIRMWARE_NAME_VOX_0    "novatek_lhasa_mp_0.bin"
#define MP_UPDATE_FIRMWARE_NAME_VOX_1    "novatek_lhasa_mp_1.bin"
#define NVT38xxx_DRIVER_VERSION	"nvt_version_2026.01.19-001"

//thp start 6.8
#define BOOT_UPDATE_CONFIG_NAME_TM  "lhasa_nova_thp_config.ini"
//thp end 6.8

#define TOUCH_ID 0

#define REPORT_RATE_GAME (240)
#define REPORT_RATE_NORMAL (120)

#define POINT_DATA_CHECKSUM 1
#define POINT_DATA_CHECKSUM_LEN 65

//---Download firmware boost---
#define NVT_TRY_SKIP_UPDATE_ILM 1

//---ESD Protect.---
#define NVT_TOUCH_ESD_PROTECT 0
#define NVT_TOUCH_ESD_CHECK_PERIOD 1500	/* ms */
#define NVT_TOUCH_ESD_PROTECT_SCAN_CNT 1
#define NVT_TOUCH_ESD_SCAN_CNT_CHECK_PERIOD 1000 /* ms */
#define NVT_TOUCH_ESD_SCAN_CNT_MAX_SAME_CNT 3
#define NVT_TOUCH_WDT_RECOVERY 1

//---FW ReK / scan frequency change notify---
#if NVT_TOUCH_FREQ_HOP_NOTIFY
#define NVT_FLATNESS_INFO_ITEM_NUM 30
#endif

#define CHECK_PEN_DATA_CHECKSUM 0

#if BOOT_UPDATE_FIRMWARE
#define SIZE_4KB 4096
#define FLASH_SECTOR_SIZE SIZE_4KB
#define FW_BIN_VER_OFFSET (fw_need_write_size - SIZE_4KB)
#define FW_BIN_VER_BAR_OFFSET (FW_BIN_VER_OFFSET + 1)
#define NVT_FLASH_END_FLAG_LEN 3
#define NVT_FLASH_END_FLAG_ADDR (fw_need_write_size - NVT_FLASH_END_FLAG_LEN)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0)
#if IS_ENABLED(CONFIG_DRM_PANEL)
#define NVT_DRM_PANEL_NOTIFY 1
#elif IS_ENABLED(_MSM_DRM_NOTIFY_H_)
#define NVT_MSM_DRM_NOTIFY 1
#elif IS_ENABLED(CONFIG_FB)
#define NVT_FB_NOTIFY 1
#elif IS_ENABLED(CONFIG_HAS_EARLYSUSPEND)
#define NVT_EARLYSUSPEND_NOTIFY 1
#endif
#else /* LINUX_VERSION_CODE >= KERNEL_VERSION(5, 10, 0) */
#if IS_ENABLED(CONFIG_QCOM_PANEL_EVENT_NOTIFIER)
#define NVT_QCOM_PANEL_EVENT_NOTIFY 1
#elif IS_ENABLED(CONFIG_DRM_MEDIATEK) || IS_ENABLED(CONFIG_DRM_MEDIATEK_V2)
#define NVT_MTK_DRM_NOTIFY 0
#endif
#endif

/* MIPP Start */
#define MIPP_PEN_VOLTAGE 0x32
#define MIPP_PEN_FREQUENCY 0x31
#define MIPP_PEN_TIME_OFFSET 9
#define MIPP_PEN_TIME_LENGTH 6
#define MIPP_PEN_DATA_LENGTH 15
#define MIPP_MAX_BUFFER_LENGTH 8
#define MIPP_MAX_UEVENT_LENGTH 30
#define MIPP_PEN_HOPPING_OFFSET  20
#define MIPP_BOTH_HOPPING_OFFSET 10

#ifndef TOUCH_THP_SUPPORT
struct nvt_pen_press {
	long long time_stamp;
	unsigned int pressure;
};

struct nvt_pen_press_buff {
	int head;
	struct nvt_pen_press buff[MIPP_MAX_BUFFER_LENGTH];
};

struct nvt_pen_device {
	dev_t basedev;
	struct cdev cdev;
	struct class class;
	struct device* dev;
};

struct nvt_pen_pdata {
	uint8_t id_table[4];
	spinlock_t spinlock;
	struct nvt_pen_device* dev;
	struct nvt_pen_press_buff* buff;
};
#endif
/* MIPP End */

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
enum nvt_ic_state {
	NVT_IC_SUSPEND_IN,
	NVT_IC_SUSPEND_OUT,
	NVT_IC_RESUME_IN,
	NVT_IC_RESUME_OUT,
	NVT_IC_INIT,
};
#endif /* CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

typedef enum {
	FOD_ATTN_STATUS_FORCE_LOW = 0x00,
	FOD_ATTN_STATUS_FORCE_HIGH = 0x01,
	FOD_ATTN_STATUS_DEFAULT = 0x02,
	FOD_ATTN_STATUS_FOREVER_LOW = 0x03,
	FOD_ATTN_STATUS_USER_HIGH = 0x04,
	FOD_ATTN_STATUS_USER_LOW = 0x05,
} FOD_ATTN_STATUS_TYPE;

/*
 * struct ts_rawdata_info
 *
 */
#define TS_RAWDATA_BUFF_MAX             7000
#define TS_RAWDATA_RESULT_MAX           100
struct ts_rawdata_info {
	int used_size; /*fill in rawdata size*/
	s16 buff[TS_RAWDATA_BUFF_MAX];
	char result[TS_RAWDATA_RESULT_MAX];
};

#define EVENTBUF_DEBUG_LEN 256

struct nvt_ts_data {
	struct spi_device *client;
	struct input_dev *input_dev;
	struct delayed_work nvt_fwu_work;
	uint16_t addr;
	int8_t phys[32];
#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY)
	struct notifier_block drm_panel_notif;
#elif IS_ENABLED(NVT_MSM_DRM_NOTIFY)
	struct notifier_block drm_notif;
#elif IS_ENABLED(NVT_FB_NOTIFY)
	struct notifier_block fb_notif;
#elif IS_ENABLED(NVT_EARLYSUSPEND_NOTIFY)
	struct early_suspend early_suspend;
#elif IS_ENABLED(NVT_MTK_DRM_NOTIFY)
	struct notifier_block disp_notifier;
#endif
	uint8_t fw_ver;
	uint8_t fw_type;
	uint8_t x_num;
	uint8_t y_num;
	uint8_t max_touch_num;
	uint32_t int_trigger_type;
	#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	/* lockdown */
	bool lkdown_readed;
	u8 lockdown_info[8];
	/* lockdown end */
	struct dev_pm_qos_request dev_pm_qos_req_irq;
	bool probe_success;
	/* power supply */
	struct workqueue_struct *event_wq;
	struct work_struct power_supply_work;
	int is_usb_exist;
	/* power supply end*/
	/* Mmi tp selftest */
	int result_type;
	/* Mmi tp selftest end */
	/* gamemode setup */
	bool gamemode_enable;
	u32 gamemode_config[3][5];
	// struct workqueue_struct *set_touchfeature_wq;
	// struct work_struct set_touchfeature_work;
	/* gamemode setup end */
	/* pen_connect_strategy setup */
	struct work_struct pen_charge_state_change_work;
	struct notifier_block pen_charge_state_notifier;
	bool need_send_hopping_ack;
	bool pen_bluetooth_connect;
	bool pen_charge_connect;
	struct device *dev;
	int pen_count;
	bool pen_shield_flag;
	struct mutex pen_switch_lock;
	/* pen_connect_strategy setup end */
	/* gesture mode setup */
	int ic_state;
	int gesture_command;
	int gesture_command_delayed;
	bool dev_pm_suspend;
	struct completion dev_pm_resume_completion;
	/* gesture mode setup end */
	/* resume use work queue setup */
	struct work_struct resume_work;
	/* resume use work queue setup end */
	/* SPI Pinctrl set up */
	struct pinctrl *ts_pinctrl;
	struct pinctrl_state *pinctrl_state_active;
	struct pinctrl_state *pinctrl_state_suspend;
	/* SPI Pinctrl setup end */
	#endif /* CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */
	#ifdef CONFIG_TOUCHSCREEN_NVT_DEBUG_FS
	struct dentry *debugfs;
	uint8_t debug_flag;
	bool fw_debug;
	#endif
	int32_t lcd_id_gpio1;
	int32_t lcd_id_gpio2;
	int32_t lcd_id_value1;
	int32_t lcd_id_value2;
	int32_t irq_gpio;
	int32_t tp_reset_gpio;
	struct mutex lock;
	const struct nvt_ts_mem_map *mmap;
	uint8_t hw_crc;
	uint8_t auto_copy;
	uint8_t bld_multi_header;
	uint8_t bld_ilm_dlm_crc_info_ver;
	uint8_t sensing_mode;
	uint16_t query_config_ver;
	uint16_t nvt_pid;
	uint8_t *rbuf;
	uint8_t *xbuf;
	struct mutex xbuf_lock;
	bool irq_enabled;
	bool pen_support;
	bool is_cascade;
	uint8_t pen_x_num_x;
	uint8_t pen_x_num_y;
	uint8_t pen_y_num_x;
	uint8_t pen_y_num_y;
	struct input_dev *pen_input_dev;
	int8_t pen_phys[32];
	uint32_t chip_ver_trim_addr;
	uint32_t swrst_sif_addr;
	uint32_t bld_spe_pups_addr;
#ifdef CONFIG_MTK_SPI
	struct mt_chip_conf spi_ctrl;
#endif
#ifdef CONFIG_SPI_MT65XX
    struct mtk_chip_config spi_ctrl;
#endif
	uint8_t oper1_x_size;
	uint8_t oper1_y_size;
	uint8_t mask_size;
	uint8_t oper1masksum_x_size;
	uint8_t oper1masksum_y_size;
	#ifndef TOUCH_THP_SUPPORT
	struct nvt_pen_pdata* pen_pdata;
	#endif
	//thp start 6.8
#if TOUCH_THP_SUPPORT
	/* Xiaomi Host Touch Computing */
	uint16_t frame_len; // max frame length in bytes from polling info
	uint8_t *data_buf;
	bool xm_htc_sw_reset; // software reset is on going
	bool xm_htc_firmware_updating; // firmware update is on going
	bool xm_htc_report_coordinate;
	uint8_t *eventbuf_debug;
	bool enable_touch_raw;
	struct delayed_work thp_signal_work;
	bool fw_debug_frame_data_switch;
#endif /*TOUCH_THP_SUPPORT*/
	bool xm_htc_polled;
	bool ts_probe_start;
	bool ts_selftest_process;
	bool ts_selftest_process_cmd;
	//struct work_struct update_raw_work;
	//thp end 6.8
	bool doze_test;
	bool nvt_tool_in_use;
	int16_t report_rate_status;
	int16_t saved_report_rate;
	bool mic_lock_active;
	bool fod_finger;
	int nonui_status;
	bool display_suspend_ready;
	int fod_setting;
	int fod_attn_forever_low_status;
	int thp_fod_attn_status;
	uint32_t limit_version;
	bool display_esd_recovery;
	bool tddi_status;
	struct drm_panel *panel;
};

#if NVT_TOUCH_PROC
struct nvt_flash_data{
	rwlock_t lock;
};
#endif

//thp start 6.8
enum THP_IC_MODE__COMMADN_TYPE {
	SET_IDLE_THD_TYPE = 0x02,
	SET_IDLE_RATE_TYPE = 0x11,
	SET_ENTER_SLEEP_MODE_TYPE  = 0xFF,
	SET_VSYNC_EN_TYPE = 0xFF,
	SET_HSYNC_EN_TYPE = 0xFF,
	SET_FOD_EN_TYPE = 0x12,
	SET_REPORT_RATE_TYPE = 0x13,
	SET_SCAN_FREQ_TYPE = 0x14,
	SET_SCAN_FREQ_HOPPING_EN_TYPE = 0x15,
	SET_AFE_EN_TYPE = 0x16,
	SET_MC_SCAN_EN_TYPE = 0x17,
	SET_SC_SCAN_EN_TYPE = 0x18,
	SET_MC_CALIBRATION_EN_TYPE = 0x19,
	SET_SC_CALIBRATION_EN_TYPE = 0x1a,
	SET_LINE_SHIRT_EN_TYPE = 0xFF,
	SET_INT_STATE_TYPE = 0x1b,
	SET_BASE_REFRESH_EN_TYPE = 0x1c,
	SET_FRAME_DATA_TYPE_TYPE = 0x1d,
	SET_GAME_MODE_EN_TYPE = 0x1e,
	SET_CHARGING_STATUS_EN_TYPE = 0x1f,
	SET_TOUCH_IC_RESET_EN_TYPE = 0xFF,
	SET_GESTURE_EN_TYPE = 0x20,
	SET_CHLICK_GESTURE_EN_TYPE = 0x21,
	SET_DOUBLE_CHLICK_EN_TYPE = 0x22,
	SET_FLAG_BUF_TYPE = 0x23,
	SET_ACTIVE_STYLUS_PROTOCOL_TYPE = 0xFF,
	ACTIVE_STYLUS_EN_TYPE = 0xFF,
	ACTIVE_STYLUS_ONLY_EN_TYPE = 0xFF,
	ACTIVE_STYLUS_TOUCH_SIMULTANEOUSLY_TYPE = 0xFF,
	ACTIVE_STYLUS_SYNC_SUCESS_TYPE = 0xFF,
	ACTIVE_STYLUS_GESTURE_MODE_TYPE = 0xFF,
	SET_IC_RUN_STEP_TYPE = 0xFF,
	SET_NULL_MODE_TYPE = 0xFF,
	SET_IC_LOG_LEVEL_TYPE = 0x24,
	SET_IC_CALIBRATEION_TYPE = 0x25,
	SET_IC_SELF_TEST_TYPE = 0x26,
	SET_IC_SOFT_RETEST_TYPE = 0x27,
	SET_SCAN_SLOPE_TYPE = 0x28,
	SET_SCAN_VOLTAGE_TYPE = 0x29,
	SET_SCAN_NUM_TYPE = 0x2a,
	SET_SCAN_FREQ_NUM_TYPE = 0x2b,
	SET_IC_WORK_MODE_TYPE = 0x2c,
	SET_FILTER_LEVEL_TYPE = 0x2d,
	SET_RAW_TYPE_TYPE = 0xFF,
	SET_OPEN_TRANSPORT_MODE_TYPE = 0xFF,
};
//thp end 6.8

typedef enum {
	RESET_STATE_INIT = 0xA0,// IC reset
	RESET_STATE_REK,		// ReK baseline
	RESET_STATE_REK_FINISH,	// baseline is ready
	RESET_STATE_NORMAL_RUN,	// normal run
	RESET_STATE_MAX  = 0xAF
} RST_COMPLETE_STATE;

typedef enum {
	EVENT_MAP_HOST_CMD                      = 0x50,
	EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE   = 0x51,
	EVENT_MAP_RESET_COMPLETE                = 0x60,
	EVENT_MAP_FWINFO                        = 0x78,
	EVENT_MAP_PROJECTID                     = 0x9A,
} SPI_EVENT_MAP;

//---SPI READ/WRITE---
#define SPI_WRITE_MASK(a)	(a | 0x80)
#define SPI_READ_MASK(a)	(a & 0x7F)

#define DUMMY_BYTES (1)
#define NVT_TRANSFER_LEN	(15*1024)
#define NVT_READ_LEN		(8*1024)
#define NVT_XBUF_LEN		(NVT_TRANSFER_LEN+1+DUMMY_BYTES)

#if TOUCH_THP_SUPPORT
#define DATA_BUF_LEN (8*1024)
// max bytes one CTP_SPI_READ into data_buf can carry, leading byte included
#define XM_HTC_DATA_BUF_READ_MAX (DATA_BUF_LEN - DUMMY_BYTES)
#define XM_HTC_DEFAULT_FRAME_LEN (XM_HTC_DATA_BUF_READ_MAX - 256 - 1)

#define NOVA_THP_FRAME_SIZE 4096

struct ST_RepotDbgBufThp {
    uint16_t frame_no;
    uint8_t frame_data[NOVA_THP_FRAME_SIZE];
};

struct tp_frame_drive_nova {
	int64_t time_ns;
	uint64_t frame_cnt;
	int fod_pressed;
	int fod_trackingId;
	uint8_t thp_frame_buf[NOVA_THP_FRAME_SIZE];
    int dump_type;
    uint8_t thp_dbg_buf[sizeof(struct ST_RepotDbgBufThp)];
};
#endif	/*TOUCH_THP_SUPPORT*/
//thp end 6.8

typedef enum {
	NVTWRITE = 0,
	NVTREAD  = 1
} NVT_SPI_RW;

//---extern structures---
extern struct nvt_ts_data *ts;

static inline bool nvt_if_power_off_suspend_abort_fw_update_and_reload(void)
{
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	return ts && (ts->gesture_command == 0) &&
		(ts->ic_state == NVT_IC_SUSPEND_IN);
#else
	return false;
#endif
}

//---extern functions---
//extern int update_fod_press_status(int value);
/*extern int pinctrl_select_state(struct pinctrl *p, struct pinctrl_state *s);
extern struct pinctrl * __must_check devm_pinctrl_get(struct device *dev);
extern struct pinctrl_state * __must_check pinctrl_lookup_state(struct pinctrl *p, const char *name);
extern void devm_pinctrl_put(struct pinctrl *p);*/

void nvt_ts_fod_down_report(uint32_t fod_x, uint32_t fod_y);
void nvt_ts_fod_up_report(void);
int32_t CTP_SPI_READ(struct spi_device *client, uint8_t *buf, uint16_t len);
int32_t CTP_SPI_WRITE(struct spi_device *client, uint8_t *buf, uint16_t len);
void nvt_bootloader_reset(void);
void nvt_sw_reset_idle(void);
void nvt_boot_ready(void);
void nvt_fw_crc_enable(void);
void nvt_tx_auto_copy_mode(void);
void nvt_read_fw_history_all(void);
int32_t nvt_update_firmware(char *firmware_name, uint8_t skip_update_ilm);
#if BOOT_UPDATE_FIRMWARE
void Boot_Update_Firmware(struct work_struct *work);
#endif /* #if BOOT_UPDATE_FIRMWARE */
int32_t nvt_check_fw_reset_state(RST_COMPLETE_STATE check_reset_state);
int32_t nvt_get_fw_info(void);
int32_t nvt_clear_fw_status(void);
int32_t nvt_check_fw_status(void);
int32_t nvt_set_page(uint32_t addr);
int32_t nvt_wait_auto_copy(void);
int32_t nvt_write_addr(uint32_t addr, uint8_t data);
int32_t nvt_read_reg(nvt_ts_reg_t reg, uint8_t *val);
int32_t nvt_write_reg(nvt_ts_reg_t reg, uint8_t val);
#if NVT_TOUCH_ESD_PROTECT
void nvt_esd_check_enable(uint8_t enable);
#endif /* #if NVT_TOUCH_ESD_PROTECT */
void nvt_bootloader_reset_resx_decouple(void);

int update_pen_status(bool enforce_send_cmd);
int nvt_ic_self_test_short(void);
int nvt_ic_self_test_open(void);
int32_t nvt_get_mp_limit_version_from_csv(void);
#if NVT_TOUCH_EXT_PROC
void nvt_change_mode(uint8_t mode);
uint8_t nvt_get_fw_pipe(void);
void nvt_read_mdata(uint32_t xdata_addr);
void nvt_get_mdata(int32_t *buf, uint8_t *m_x_num, uint8_t *m_y_num);
void nvt_read_get_num_mdata(uint32_t xdata_addr, int32_t *buffer, uint32_t num);
int32_t nvt_set_extend_custom_cmd(uint8_t sub_cmd, int16_t value);
int32_t nvt_extra_proc_init(void);
void nvt_extra_proc_deinit(void);
#endif /* #if NVT_TOUCH_EXT_PROC */
#if NVT_TOUCH_MP
int32_t nvt_mp_proc_init(void);
void nvt_mp_proc_deinit(void);
#endif /* #if NVT_TOUCH_MP */

//thp start 6.8
#if TOUCH_THP_SUPPORT
int32_t nvt_get_xm_htc_poll_info(void);
int32_t nvt_xm_htc_set_op_mode(int16_t op_mode);
int32_t nvt_xm_htc_set_idle_wake_th(int16_t idle_wake_th);
int32_t nvt_xm_htc_set_stylus_enable(int16_t stylus_enable);
int32_t nvt_xm_htc_set_gesture_switch(int16_t gesture_switch);
int32_t nvt_xm_htc_get_gesture_switch(int16_t *gesture_switch);
int32_t nvt_xm_htc_set_report_rate(int16_t report_rate);
int32_t nvt_xm_htc_set_nonui_tp_on_off(int16_t mode);
int32_t nvt_xm_htc_set_idle_high_base_en(int16_t idle_high_base_en);
int32_t nvt_xm_htc_set_fod_attn_status(int16_t fod_attn_status);
int32_t nvt_xm_htc_set_idle_baseline_update(void);
int32_t nvt_xm_htc_get_fod_attn_status(int16_t *fod_attn_status);
int32_t nvt_xm_htc_set_temperature(int16_t temperature);
int32_t nvt_xm_htc_set_charger(int16_t charger);
int32_t nvt_xm_htc_set_sw_reset(int16_t sw_reset);
#if NVT_TOUCH_FREQ_HOP_NOTIFY
void nvt_clear_freq_hop_state(void);
#endif /* #if NVT_TOUCH_FREQ_HOP_NOTIFY */
#endif /* #if TOUCH_THP_SUPPORT */
//thp end 6.8

#endif /* _LINUX_NVT_TOUCH_H */
