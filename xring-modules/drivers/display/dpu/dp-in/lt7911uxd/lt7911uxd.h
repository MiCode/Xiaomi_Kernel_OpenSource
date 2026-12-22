/* SPDX-License-Identifier: GPL-2.0 */
/*
 * LT7911UXD DisplayPort Input Driver
 * Lontium Semiconductor Co., Ltd.
 *
 * This driver supports LT7911UXD and related chips for DisplayPort input
 */

#ifndef _LT7911UXD_H_
#define _LT7911UXD_H_

#include <linux/module.h>
#include <linux/i2c.h>
#include <linux/regmap.h>
#include <linux/gpio.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/printk.h>
#include <linux/miscdevice.h>
#include <linux/kernel.h>
#include <linux/major.h>
#include <linux/mutex.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/stat.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/tty.h>
#include <linux/kmod.h>
#include <linux/gfp.h>
#include <linux/kthread.h>
#include <linux/firmware.h>
#include <linux/slab.h>
#include <linux/interrupt.h>
#include <linux/types.h>
#include <linux/notifier.h>
#include <linux/ioctl.h>
#include <linux/workqueue.h>
#include <linux/completion.h>
#include <linux/atomic.h>

#define FW_FILE "LT7911UXD.bin"
#define DTS_DP_IN_REGULATER_3V3 "dp_in_power_3v3"
#define LT2204_SRAM_PAGE_SIZE 256
#define FW_BUFF_SIZE (64 * 1024) // 64KB Firmware area size

#define UPGRADE 1
#define NOT_UPGRADE 0
#define MAX_RETRIES 3
#define BridgeIC_EVENT_INIT_COMPLETE 0x01

#define VIDEO_READY_TIMEOUT_MS      10000

#define PROBE_FW_RETRY_MAX          10
#define PROBE_FW_RETRY_INTERVAL_MS  500

enum bridge_status {
	BRIDGE_STATUS_NORMAL = 0,	/* timing updated (regardless of video_ready) */
	BRIDGE_STATUS_TIMEOUT,		/* link establishment timeout after power-on */
	BRIDGE_STATUS_SOURCE_SLEEP,	/* timing unchanged + video_ready 1->0 (source sleep) */
	BRIDGE_STATUS_SOURCE_WAKE,	/* timing unchanged + video_ready 0->1 (source wake) */
};

#define FW_VerAddr0 0x1000
#define FW_VerAddr1 (FW_VerAddr0 + 1)
#define FW_VerAddr2 (FW_VerAddr1 + 1)
#define FW_VerAddr3 (FW_VerAddr2 + 1)

#define LT7911_MAGIC 'L'
#define LT7911_POWER_ON _IO(LT7911_MAGIC, 0)
#define LT7911_POWER_OFF _IO(LT7911_MAGIC, 1)

struct crc_info_type_s {
	u8 Width;
	u32 Poly;
	u32 CrcInit;
	u32 XorOut;
	bool RefIn;
	bool RefOut;
};

struct video_timing {
	u16 width;
	u16 height;
	u8 framerate;
	u8 data_format;
	u8 color_depth;
	u8 status; /* enum bridge_status */
};

/* Supported source framerates (Hz) */
#define LT2204_FPS_LOW      60
#define LT2204_FPS_HIGH     120

/* Supported source resolution entry for LT7911UXD whitelist */
struct lt2204_resolution {
	u16 width;
	u16 height;
};

static const struct lt2204_resolution lt2204_supported_resolutions[] = {
	{ 3408, 2272 }, { 2560, 1920 }, { 2560, 1706 }, { 2560, 1440 },
	{ 1920, 1080 }, { 1680, 1050 }, { 1600, 1200 }, { 1600,  900 },
	{ 1440,  900 }, { 1400, 1050 }, { 1280, 1024 }, { 1280,  800 },
	{ 1280,  720 }, { 1024,  768 }, {  800,  600 },
};

struct lt2204_stu {
	struct device *dev;
	struct mutex ocm_lock;
	struct gpio_desc *reset_gpio; // GPIO_187
	struct gpio_desc *power_1v1_gpio; // GPIO_180
	struct regulator *power_3v3_supply; // hldo4
	struct gpio_desc *ls_en1_gpio; // GPIO_251
	struct gpio_desc *ls_en2_gpio; // GPIO_161
	struct gpio_desc *interrupt_gpio; // GPIO_95
	int irq;
	struct video_timing video_timing;
	struct i2c_client *trans_i2c;
	struct regmap *chip_regmap;
	struct work_struct fw_upgrade_work;
	struct completion probe_check_done;
	struct delayed_work video_ready_timeout_work;
	struct delayed_work probe_fw_retry_work;
	atomic_t video_ready;
	bool shutting_down;
	bool powered_on;
	int probe_fw_retry;
};

struct chip_control_args {
	u8 address;
	u8 value;
};

extern struct blocking_notifier_head dp_in_notifier_list;

int WriteI2C_Byte(u8 addr, u8 val);
int ReadI2C_Byte(u8 addr);

int LT2204_Reset(void);
int LT2204_I2C_Enable(void);
int LT2204_I2C_Disable(void);
int LT2204_Read_Version(u64 *version);

int LT2204_Config_Parameters(void);
int LT2204_Wren(void);
int LT2204_Wrdi(void);
int LT2204_I2C_To_Fifo(void);
int LT2204_I2C_To_Sram(void);
int LT2204_Sram_To_Flash(void);
int LT2204_Flash_To_Fifo(u64 addr);
int LT2204_Fifo_To_Flash(u64 addr);
int LT2204_Load_Fw_To_Sram(void);
int LT2204_Fifo_Reset(void);

int LT2204_Block_Erase(void);
int Flash_ReadFlashStatusReg(u8 *status);
int LT2204_Write_Data(const u8 *pfile, u64 filesize);
int LT2204_Write_CRC(u8 crc, u64 filesize, u64 addr);

int LT2204_Prepare_Firmware_Data(u64 *crc_val);
int LT2204_Firmware_Upgrade(const struct firmware *fw);
int LT2204_Upgrade_Result(u8 *crc_result);

u8 calculate_crc(const u8 *upgradeData, u64 len);
unsigned int GetCRC(struct crc_info_type_s type, const u8 *buf, u64 bufLen);
unsigned int BitsReverse(u32 inVal, u8 bits);

int LT2204_Deinit(void);
int LT2204_Init(void);

int enable_video_stream(bool enable);

int register_dp_in_notifier(struct notifier_block *nb);
int unregister_dp_in_notifier(struct notifier_block *nb);
void notify_dp_in_event(unsigned long event);

int LT2204_Check_Working_State(void);

int lt7911uxd_driver_init(void);
void lt7911uxd_driver_exit(void);

#endif /* _LT7911UXD_H_ */
