/*
 * Copyright (C) 2010 - 2022 Novatek, Inc.
 *
 * $Revision: 103375 $
 * $Date: 2022-07-29 10:34:16 +0800 (週五, 29 七月 2022) $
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

#include <linux/delay.h>
#include <linux/input.h>
#include <linux/of.h>
#include <linux/spi/spi.h>
#include <linux/uaccess.h>
#include <linux/version.h>

#define CONFIG_TOUCHSCREEN_NT36xxx_HOSTDL_SPI 1
#define CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#define CONFIG_TOUCHSCREEN_NVT_DEBUG_FS
#define CONFIG_TOUCHSCREEN_SUPPORT_NEW_GAME_MODE
#define CONFIG_TOUCHSCREEN_NEW_PEN_CONNECT_STRATEGY


#ifdef CONFIG_HAS_EARLYSUSPEND
#include <linux/earlysuspend.h>
#endif

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#include "xiaomi_touch.h"
#include <linux/power_supply.h>
#endif

#include "nt36xxx_mem_map.h"

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 6, 0)
#define HAVE_PROC_OPS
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
#define CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE

//---INT trigger mode---
//#define IRQ_TYPE_EDGE_RISING 1
//#define IRQ_TYPE_EDGE_FALLING 2
#define INT_TRIGGER_TYPE IRQ_TYPE_EDGE_RISING

//---bus transfer length---
#define BUS_TRANSFER_LENGTH  256

//---SPI driver info.---
#define NVT_SPI_NAME "NVT-ts"

#if NVT_DEBUG
#define NVT_LOG(fmt, args...)										\
do {                                        						\
	pr_err("[%s] %s %d: " fmt, NVT_SPI_NAME, __func__, __LINE__, ##args);	\
} while (0)
#else
#define NVT_LOG(fmt, args...)										\
do {                                        						\
	pr_info("[%s] %s %d: " fmt, NVT_SPI_NAME, __func__, __LINE__, ##args);	\
} while (0)
#endif
#define NVT_ERR(fmt, args...)										\
do {                                        						\
	pr_err("[%s] %s %d: " fmt, NVT_SPI_NAME, __func__, __LINE__, ##args);	\
} while (0)

//---Input device info.---
#define NVT_TS_NAME "NVTCapacitiveTouchScreen"
#define NVT_PEN_NAME "NVTCapacitivePen"

#if IS_ENABLED(CONFIG_XRING_NT36536)
#define TOUCH_MAX_WIDTH 3200
#define TOUCH_MAX_HEIGHT 2136
#elif IS_ENABLED(CONFIG_XRING_NT36532)
#define NVT_SUPER_RESOLUTION_N 10
#define TOUCH_MAX_WIDTH 1800
#define TOUCH_MAX_HEIGHT 2880
#else
#endif

#define PEN_MAX_WIDTH 4272
#define PEN_MAX_HEIGHT 6400

#define TOUCH_MAX_FINGER_NUM 10
#define TOUCH_KEY_NUM 0
#if TOUCH_KEY_NUM > 0
extern const uint16_t touch_key_array[TOUCH_KEY_NUM];
#endif
#define TOUCH_FORCE_NUM 1000
//---for Pen---
#define PEN_PRESSURE_MAX (4095)
#define PEN_DISTANCE_MAX (1)
#define PEN_TILT_MIN (-60)
#define PEN_TILT_MAX (60)

/* Enable only when module have tp reset pin and connected to host */
#define NVT_TOUCH_SUPPORT_HW_RST 0

//---Customerized func.---
#define NVT_TOUCH_PROC 1
#define NVT_TOUCH_EXT_PROC 1
#define NVT_TOUCH_MP 1
#define NVT_SAVE_TEST_DATA_IN_FILE 0
#define MT_PROTOCOL_B 1
#define WAKEUP_GESTURE 1
#if WAKEUP_GESTURE
extern const uint16_t gesture_key_array[];
#endif
#define BOOT_UPDATE_FIRMWARE 1

#define BOOT_UPDATE_FIRMWARE_NAME		"novatek_ts_fw.bin"
#define MP_UPDATE_FIRMWARE_NAME			"novatek_ts_mp.bin"

#if IS_ENABLED(CONFIG_XRING_NT36536)
#define BOOT_UPDATE_FIRMWARE_NAME_FIRST "novatek_nt36536_upd_pad_fw_tm.bin"
#define MP_UPDATE_FIRMWARE_NAME_FIRST   "novatek_nt36536_upd_pad_mp_tm.bin"
#define BOOT_UPDATE_FIRMWARE_NAME_SECOND "novatek_nt36536_upd_pad_fw_csot.bin"
#define MP_UPDATE_FIRMWARE_NAME_SECOND   "novatek_nt36536_upd_pad_mp_csot.bin"
#elif IS_ENABLED(CONFIG_XRING_NT36532)
#define BOOT_UPDATE_FIRMWARE_NAME_FIRST "novatek_nt36532_m81_fw_tm.bin"
#define MP_UPDATE_FIRMWARE_NAME_FIRST   "novatek_nt36532_m81_mp_tm.bin"
#define BOOT_UPDATE_FIRMWARE_NAME_SECOND "novatek_nt36532_m81_fw_csot.bin"
#define MP_UPDATE_FIRMWARE_NAME_SECOND   "novatek_nt36532_m81_mp_csot.bin"
#else
#endif

#ifdef NVT_SUPER_RESOLUTION_N
#define POINT_DATA_LEN 108
#else
#define POINT_DATA_LEN 65
#endif


#define POINT_DATA_CHECKSUM 1
#define POINT_DATA_CHECKSUM_LEN 65

//---ESD Protect.---
#define NVT_TOUCH_ESD_PROTECT 0
#define NVT_TOUCH_ESD_CHECK_PERIOD 1500	/* ms */
#define NVT_TOUCH_WDT_RECOVERY 1

#define CHECK_PEN_DATA_CHECKSUM 0

#if BOOT_UPDATE_FIRMWARE
#define SIZE_4KB 4096
#define FLASH_SECTOR_SIZE SIZE_4KB
#define FW_BIN_VER_OFFSET (fw_need_write_size - SIZE_4KB)
#define FW_BIN_VER_BAR_OFFSET (FW_BIN_VER_OFFSET + 1)
#define NVT_FLASH_END_FLAG_LEN 3
#define NVT_FLASH_END_FLAG_ADDR (fw_need_write_size - NVT_FLASH_END_FLAG_LEN)
#endif

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
enum nvt_ic_state {
	NVT_IC_SUSPEND_IN 	= 0,
	NVT_IC_SUSPEND_OUT 	= 1,
	NVT_IC_RESUME_IN 	= 2,
	NVT_IC_RESUME_OUT 	= 3,
	NVT_IC_INIT 		= 4,
};
#endif /* CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

struct nvt_ts_data {
	struct spi_device *client;
	struct input_dev *input_dev;
	struct delayed_work nvt_fwu_work;
	uint16_t addr;
	int8_t phys[32];
#if defined(CONFIG_DRM_PANEL)
	void *notifier_cookie;
#elif defined(_MSM_DRM_NOTIFY_H_)
	struct notifier_block drm_notif;
#elif defined(CONFIG_FB)
	struct notifier_block fb_notif;
#elif defined(CONFIG_HAS_EARLYSUSPEND)
	struct early_suspend early_suspend;
#endif
	uint8_t fw_ver;
	uint8_t x_num;
	uint8_t y_num;
	uint8_t max_touch_num;
	uint8_t max_button_num;
	uint32_t int_trigger_type;
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	/* lockdown */
	struct workqueue_struct *nvt_lockdown_wq;
	struct delayed_work nvt_lockdown_work;
	bool lkdown_readed;
	u8 lockdown_info[8];
	/* lockdown end */
	/* power supply */
	struct mutex power_supply_lock;
	struct workqueue_struct *event_wq;
	struct work_struct power_supply_work;
	struct notifier_block power_supply_notifier;
	int is_usb_exist;
	/* power supply end*/
	/* Mmi tp selftest */
	int result_type;
	/* Mmi tp selftest end */
	/* gamemode setup */
	u32 gamemode_config[3][5];
	struct workqueue_struct *set_touchfeature_wq;
	struct work_struct set_touchfeature_work;
	/* gamemode setup end */
	/* pen_connect_strategy setup */
	struct work_struct pen_charge_state_change_work;
	struct notifier_block pen_charge_state_notifier;
	bool pen_bluetooth_connect;
	bool game_mode_enable;
	bool pen_charge_connect;
	struct device *dev;
	int pen_count;
	bool pen_shield_flag;
	struct mutex pen_switch_lock;
	/* pen_connect_strategy setup end */
	/* gesture mode setup */
	int gesture_command; /* bit0:db_wakeup bit1:off-screen shorthand */
	int ic_state;
	int gesture_command_delayed;
	bool dev_pm_suspend;
	struct completion dev_pm_suspend_completion;
	/* gesture mode setup end */
	/* resume use work queue setup */
	struct work_struct resume_work;
	/* resume use work queue setup end */
	/* SPI Pinctrl set up */
	struct pinctrl *ts_pinctrl;
	struct pinctrl_state *pinctrl_state_active;
	struct pinctrl_state *pinctrl_state_suspend;
	/* SPI Pinctrl setup end */
#endif
#ifdef CONFIG_TOUCHSCREEN_NVT_DEBUG_FS
	struct dentry *debugfs;
	uint8_t debug_flag;
	bool fw_debug;
#endif
	int32_t lcd_id_gpio;
	int32_t lcd_id_value;
	int32_t irq_gpio;
	int32_t reset_gpio;
	struct mutex lock;
	const struct nvt_ts_mem_map *mmap;
	uint8_t hw_crc;
	uint8_t auto_copy;
	uint8_t bld_multi_header;
	uint16_t nvt_pid;
	uint8_t *rbuf;
	uint8_t *xbuf;
	struct mutex xbuf_lock;
	bool irq_enabled;
	bool pen_support;
	bool is_cascade;
	uint8_t x_gang_num;
	uint8_t y_gang_num;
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
};

#if NVT_TOUCH_PROC
struct nvt_flash_data{
	rwlock_t lock;
};
#endif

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
#define NVT_READ_LEN		(2*1024)
#define NVT_XBUF_LEN		(NVT_TRANSFER_LEN+1+DUMMY_BYTES)

typedef enum {
	NVTWRITE = 0,
	NVTREAD  = 1
} NVT_SPI_RW;

//---extern structures---
extern struct nvt_ts_data *ts;

//---extern functions---
int32_t CTP_SPI_READ(struct spi_device *client, uint8_t *buf, uint16_t len);
int32_t CTP_SPI_WRITE(struct spi_device *client, uint8_t *buf, uint16_t len);
void nvt_bootloader_reset(void);
void nvt_eng_reset(void);
void nvt_sw_reset(void);
void nvt_sw_reset_idle(void);
void nvt_boot_ready(void);
void nvt_fw_crc_enable(void);
void nvt_tx_auto_copy_mode(void);
void nvt_read_fw_history(uint32_t fw_history_addr);
int32_t nvt_update_firmware(char *firmware_name);
int32_t nvt_check_fw_reset_state(RST_COMPLETE_STATE check_reset_state);
int32_t nvt_get_fw_info(void);
int32_t nvt_clear_fw_status(void);
int32_t nvt_check_fw_status(void);
int32_t nvt_set_page(uint32_t addr);
int32_t nvt_wait_auto_copy(void);
int32_t nvt_write_addr(uint32_t addr, uint8_t data);
#if NVT_TOUCH_ESD_PROTECT
extern void nvt_esd_check_enable(uint8_t enable);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

void nvt_change_mode(uint8_t mode);
uint8_t nvt_get_fw_pipe(void);
void nvt_read_mdata(uint32_t xdata_addr, uint32_t xdata_btn_addr);
void nvt_get_mdata(int32_t *buf, uint8_t *m_x_num, uint8_t *m_y_num);
void nvt_read_get_num_mdata(uint32_t xdata_addr, int32_t *buffer, uint32_t num);

#if NVT_TOUCH_EXT_PROC
int32_t nvt_extra_proc_init(void);
void nvt_extra_proc_deinit(void);
#endif

#if NVT_TOUCH_MP
int32_t nvt_mp_proc_init(void);
void nvt_mp_proc_deinit(void);
#endif

#if BOOT_UPDATE_FIRMWARE
void Boot_Update_Firmware(struct work_struct *work);
#endif

int update_pen_status(bool enforce_send_cmd);

#endif /* _LINUX_NVT_TOUCH_H */
