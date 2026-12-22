/*
 * fts.c
 *
 * FTS Capacitive touch screen controller (FingerTipS)
 *
 * Copyright (C) 2017, STMicroelectronics
 * Authors: AMG(Analog Mems Group)
 *
 * 		marco.cali@st.com
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * THE PRESENT SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES
 * OR CONDITIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED, FOR THE SOLE
 * PURPOSE TO SUPPORT YOUR APPLICATION DEVELOPMENT.
 * AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY DIRECT,
 * INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING FROM THE
 * CONTENT OF SUCH SOFTWARE AND/OR THE USE MADE BY CUSTOMERS OF THE CODING
 * INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
 *
 * THIS SOFTWARE IS SPECIFICALLY DESIGNED FOR EXCLUSIVE USE WITH ST PARTS.
 */

/*!
* \file fts.h
* \brief Contains all the definitions and structs used generally by the driver
*/

#ifndef _LINUX_FTS_I2C_H_
#define _LINUX_FTS_I2C_H_

#include <linux/workqueue.h>
#include <linux/sysfs.h>
#include <linux/notifier.h>
#include <linux/mutex.h>
#include "fts_lib/ftsSoftware.h"
#include "fts_lib/ftsHardware.h"
#include <linux/completion.h>
#include <linux/power_supply.h>
#include <linux/pm_qos.h>
#include <linux/sched.h>
#include <uapi/linux/sched/types.h>

/****************** CONFIGURATION SECTION ******************/
/** @defgroup conf_section	 Driver Configuration Section
* Settings of the driver code in order to suit the HW set up and the application behavior
* @{
*/

/**** CODE CONFIGURATION ****/
#define FTS_TS_DRV_NAME                     "st,spi"			/*driver name*/
#define FTS_TS_DRV_VERSION					"5.2.22" /* /< driver version string format */
#define FTS_TS_DRV_VER						0x05021600	/* driver version u32 format */

#define PINCTRL_STATE_ACTIVE		"pmx_ts_active"
#define PINCTRL_STATE_SUSPEND		"pmx_ts_suspend"
#define PINCTRL_STATE_RELEASE		"pmx_ts_release"
#define PINCTRL_STATE_ACTIVE_NEW	"pmx_ts_active_new"
#define PINCTRL_STATE_SUSPEND_NEW	"pmx_ts_suspend_new"

/*** save power mode ***/
#define FTS_POWER_SAVE_MODE

#define DRIVER_TEST

#define PRE_SAVED_METHOD

/*#define FW_H_FILE*/
#if IS_ENABLED(CONFIG_SPI_DW_APB)
#define FTS_FW_UPDATE
#endif
#define FW_UPDATE_ON_PROBE
#ifdef FW_H_FILE
#define FW_SIZE_NAME myArray_size
#define FW_ARRAY_NAME myArray
#endif

/*#define LIMITS_H_FILE*/
#ifdef LIMITS_H_FILE
#define LIMITS_SIZE_NAME myArray2_size
#define LIMITS_ARRAY_NAME myArray2
#endif

//#define DEBUG

/*#define USE_ONE_FILE_NODE*/

#ifndef FW_UPDATE_ON_PROBE
#define EXP_FN_WORK_DELAY_MS				1000
#endif


#define GESTURE_MODE
#ifdef GESTURE_MODE
#define USE_GESTURE_MASK
#endif


#define GRIP_MODE
#define GLOVE_MODE
#define COVER_MODE

/**** END ****/

/**** PANEL SPECIFICATION ****/
#define X_AXIS_MAX                          1080
#define X_AXIS_MIN                          0
#define Y_AXIS_MAX                          2340
#define Y_AXIS_MIN                          0

#define PRESSURE_MIN                        0
#ifdef CONFIG_INPUT_PRESS_NDT
#define PRESSURE_MAX                        2048
#else
#define PRESSURE_MAX                        127
#endif

#define DISTANCE_MIN						0
#define DISTANCE_MAX						127

#define TOUCH_ID_MAX                        10

#define AREA_MIN                            PRESSURE_MIN
#define AREA_MAX                            PRESSURE_MAX
#define TXNODE_MAX							40
#define RXNODE_MAX							40
/**** END ****/
/**@}*/
/*********************************************************/

/*
 * Configuration mode
 *
 * bitmask which can assume the value defined as features in ftsSoftware.h or the following values
 */

/** @defgroup mode_section	 IC Status Mode
* Bitmask which keeps track of the features and working mode enabled in the IC.
* The meaning of the the LSB of the bitmask must be interpreted considering that the value defined in @link feat_opt Feature Selection Option @endlink correspond to the position of the corresponding bit in the mask
* @{
*/
#define MODE_NOTHING						0x00000000
#define MODE_ACTIVE(_mask, _sett)\
do {\
	_mask |= (SCAN_MODE_ACTIVE << 24)|(_sett << 16);\
} while (0)
#define MODE_LOW_POWER(_mask, _sett)\
do {\
	_mask |= (SCAN_MODE_LOW_POWER << 24)|(_sett << 16);\
} while (0)
/** @}*/

#define CMD_STR_LEN							32

#define TSP_BUF_SIZE						PAGE_SIZE


/**
 * Struct which contains information about the HW platform and set up
 */
#define FTS_LOCKDOWN_SIZE 8
#define FTS_RESULT_INVALID 0
#define FTS_RESULT_PASS 2
#define FTS_RESULT_FAIL 1
#define FTS_SELFTEST_FORCE_CAL

#define GRIP_MODE_DEBUG
#define GRIP_RECT_NUM 12
#define GRIP_PARAMETER_NUM 8
#define EXPERT_ARRAY_SIZE 3

#define CONFIG_FTS_POWERSUPPLY_CB
#define FPGA_PLATFORM  1

struct fts_config_info {
	u8 tp_vendor;
	u8 tp_color;
	u8 tp_hw_version;
	u8 tp_module;
	const char *fts_cfg_name;
	const char *fts_limit_name;
};

struct fts_hw_platform_data {
	int (*power) (bool on);
	int irq_gpio;
	int reset_gpio;
	int power_gpio;
	int avdd_gpio;
	int vdd_gpio;
	int platform_flag;
	unsigned long irq_flags;
	unsigned int x_max;
	unsigned int y_max;
	const char *vdd_reg_name;
	const char *avdd_reg_name;
	const char *default_fw_name;
	size_t config_array_size;
	struct fts_config_info *config_array;
	int current_index;
	size_t nbuttons;
	int *key_code;
	unsigned long keystates;
	bool swap_x;
	bool swap_y;
	u32 non_curved_display;
	u32 support_super_resolution;
};

/*
 * Forward declaration
 */
struct fts_ts_info;
extern char tag[8];

/*
 * Dispatch event handler
 */
typedef void (*event_dispatch_handler_t)
 (struct fts_ts_info *info, unsigned char *data);


#ifdef CONFIG_I2C_BY_DMA
struct fts_dma_buf {
	struct mutex dmaBufLock;
	u8 *rdBuf;
	u8 *wrBuf;
};
#endif


struct fts_ts_info {
	struct device *dev;
#ifdef I2C_INTERFACE
	struct i2c_client *client;
#else
	struct spi_device *client;
#endif
	struct input_dev *input_dev;

	struct work_struct work;
	struct work_struct suspend_work;
	struct work_struct resume_work;
	struct work_struct cmd_update_work;
	struct delayed_work thp_signal_work;
	struct workqueue_struct *event_wq;
	struct workqueue_struct *fps_wq;
	struct workqueue_struct *irq_wq;
	struct workqueue_struct *touch_feature_wq;
	struct pm_qos_request pm_qos_req_irq;

#ifndef FW_UPDATE_ON_PROBE
	struct delayed_work fwu_work;
	struct workqueue_struct *fwu_workqueue;
#endif
	event_dispatch_handler_t *event_dispatch_table;

	struct attribute_group attrs;

	unsigned int mode;
	unsigned long touch_id;
	unsigned long temp_touch_id;
	unsigned long sleep_finger;
	unsigned long touch_skip;
	struct fts_hw_platform_data *board;
	struct regulator *vdd_reg;
	struct regulator *avdd_reg;
	struct regulator *avddold_reg;

	int resume_bit;
	int fwupdate_stat;
	int glove_enabled;
	int gesture_enabled;
	int charger_enabled;
	int cover_enabled;

	struct notifier_block notifier;
	struct notifier_block bl_notifier;
	void *notifier_cookie;
	bool sensor_sleep;
	bool sensor_scan;
	struct pinctrl *ts_pinctrl;
	struct pinctrl_state *pinctrl_state_active;
	struct pinctrl_state *pinctrl_state_suspend;
	struct pinctrl_state *pinctrl_state_secure;
	u8 lockdown_info[FTS_LOCKDOWN_SIZE];
	int result_type;
	struct proc_dir_entry *tp_selftest_proc;
	struct proc_dir_entry *tp_data_dump_proc;
	struct proc_dir_entry *tp_fw_version_proc;
	struct proc_dir_entry *tp_lockdown_info_proc;

	/* input lock */
	struct mutex input_report_mutex;
	unsigned int grip_enabled;
	unsigned int grip_pixel;
	unsigned int doze_time;
	unsigned int grip_pixel_def;
	unsigned int doze_time_def;
	struct dentry *debugfs;
	struct class *fts_tp_class;
	struct device *fts_touch_dev;
	struct fts_secure_info *secure_info;
	struct fts_dma_buf *dma_buf;
	bool lockdown_is_ok;
	bool irq_status;
	bool doze_test;
	struct completion tp_reset_completion;
	atomic_t system_is_resetting;
	struct mutex fod_mutex;
	struct mutex cmd_update_mutex;
	int clicktouch_count;
	int clicktouch_num;
	short strength_buf[PAGE_SIZE];
	int aod_status;
	bool tp_pm_suspend;
	struct completion pm_resume_completion;
	bool gamemode_enable;
	int width_major;
	int width_minor;
	int orientation;
	int last_x[TOUCH_ID_MAX];
	int last_y[TOUCH_ID_MAX];
	struct delayed_work power_supply_work;
	int charging_status;
	struct notifier_block power_supply_notifier;
	struct delayed_work panel_notifier_register_work;
	bool probe_ok;
	struct mutex charge_lock;
	bool gpio_has_request;
};

extern int fts_chip_powercycle(struct fts_ts_info *info);
extern int input_register_notifier_client(struct notifier_block *nb);
extern int input_unregister_notifier_client(struct notifier_block *nb);
const char *fts_get_limit(struct fts_ts_info *info);
extern int fts_proc_init(void);
extern int fts_proc_remove(void);
#endif
