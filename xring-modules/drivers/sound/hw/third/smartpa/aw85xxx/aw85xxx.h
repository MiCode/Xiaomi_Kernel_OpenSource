/* SPDX-License-Identifier: GPL-2.0
 * aw85xxx.h   aw85xxx codec driver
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
#ifndef __AW85XXX_H__
#define __AW85XXX_H__

#include <linux/version.h>
#include <linux/device.h>
#include <linux/workqueue.h>
#include <sound/control.h>
#include <sound/soc.h>
#include <linux/module.h>

//#define AW_DYNAMIC_REG_CODEC_TEST

#define aw85xxx_READ_MSG_NUM		(2)
#define AW_I2C_RETRIES			(5)

#define AW_DSP_I2C_WRITES
#define AW_MAX_RAM_WRITE_BYTE_SIZE (128)

#define AW_START_WORK_DELAY_MS (0)
#define AW_LOAD_FW_DELAY_TIME (0)
#define AW_CODEC_MAX_NUM		8


#if KERNEL_VERSION(4, 19, 1) <= LINUX_VERSION_CODE
#define AW_KERNEL_VER_OVER_4_19_1
#endif

#if KERNEL_VERSION(5, 4, 0) <= LINUX_VERSION_CODE
#define AW_KERNEL_VER_OVER_5_4_0

#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver);
#else
MODULE_IMPORT_NS("VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver");
#endif

#endif

#if KERNEL_VERSION(5, 10, 0) <= LINUX_VERSION_CODE
#define AW_KERNEL_VER_OVER_5_10_0
#endif

#if KERNEL_VERSION(6, 0, 0) <= LINUX_VERSION_CODE
#define AW_KERNEL_VER_OVER_6_0_0
#endif

#if KERNEL_VERSION(6, 1, 0) <= LINUX_VERSION_CODE
#define AW_KERNEL_VER_OVER_6_1_0
#endif

#if KERNEL_VERSION(6, 6, 0) <= LINUX_VERSION_CODE
#define AW_KERNEL_VER_OVER_6_6_0
#endif

#if KERNEL_VERSION(6, 3, 0) <= LINUX_VERSION_CODE
#define AW_KERNEL_VER_OVER_6_3_0
#endif

/**
 * Compatible with codec and component
 */
#ifdef AW_KERNEL_VER_OVER_4_19_1
typedef struct snd_soc_component aw_snd_soc_codec_t;
typedef const struct snd_soc_component_driver aw85xxx_snd_soc_codec_driver_t;
#else
typedef struct snd_soc_codec aw_snd_soc_codec_t;
typedef const struct snd_soc_codec_driver aw85xxx_snd_soc_codec_driver_t;
#endif

struct aw85xxx_componet_codec_ops {
	aw_snd_soc_codec_t *(*kcontrol_codec)(struct snd_kcontrol *kcontrol);
	void *(*codec_get_drvdata)(aw_snd_soc_codec_t *codec);
	int (*add_codec_controls)(
		aw_snd_soc_codec_t *codec, const struct snd_kcontrol_new *controls, unsigned int num_controls);
	void (*unregister_codec)(struct device *dev);
	int (*register_codec)(struct device *dev,
		const aw85xxx_snd_soc_codec_driver_t *codec_drv, struct snd_soc_dai_driver *dai_drv, int num_dai);
};

#define AWRW_ADDR_BYTES (1)
#define AWRW_DATA_BYTES (2)
#define AWRW_HDR_LEN (24)

enum {
	AWRW_I2C_ST_NONE = 0,
	AWRW_I2C_ST_READ,
	AWRW_I2C_ST_WRITE,
};

enum {
	AWRW_DSP_ST_NONE = 0,
	AWRW_DSP_READY,
};

enum {
	AWRW_FLAG_WRITE = 0,
	AWRW_FLAG_READ,
};

enum {
	AWRW_HDR_WR_FLAG = 0,
	AWRW_HDR_ADDR_BYTES,
	AWRW_HDR_DATA_BYTES,
	AWRW_HDR_REG_NUM,
	AWRW_HDR_REG_ADDR,
	AWRW_HDR_MAX,
};

struct aw85xxx_i2c_packet {
	unsigned char i2c_status;
	unsigned char dsp_status;
	unsigned int reg_num;
	unsigned int reg_addr;
	unsigned int dsp_addr;
	char *reg_data;
};

struct aw85xxx {
	struct aw_device *aw_pa;
	struct device *dev;
	bool highpower_valid;
	struct i2c_client *i2c;
	struct mutex i2c_lock;
	struct mutex lock;
	struct regmap *regmap;
	aw_snd_soc_codec_t *codec;
	struct aw85xxx_componet_codec_ops *codec_ops;
	struct aw_container *aw_cfg;

	int reset_gpio;
	int irq_gpio;
	int mute_gpio;
	int ext_boost_gpio;
	int i2s2_en_gpio;
	int i2c0_en_gpio;
	uint8_t pw_status;
	uint8_t rename_flag;
	uint8_t sync_load;
	uint8_t monitor_capacity;
	uint8_t pvdd_flag;
	uint8_t dbg_en_prof;
	uint8_t i2c_log_en;
	uint8_t force_update;
	uint8_t start_type;
	uint8_t fw_retry_cnt;
	uint8_t reg_addr;
	uint8_t pstream;
	uint8_t allow_pw;
	uint16_t dsp_addr;
	uint16_t chip_id;

	struct workqueue_struct *work_queue;
	struct delayed_work start_work;
	struct delayed_work interrupt_work;
	struct delayed_work acf_work;
	struct aw85xxx_i2c_packet i2c_packet;
};

int aw85xxx_get_dev_num(void);
int aw85xxx_get_version(char *buf, int size);
int aw85xxx_reg_read(struct aw85xxx *aw85xxx, uint8_t reg_addr, uint16_t *reg_data);
int aw85xxx_reg_write(struct aw85xxx *aw85xxx, uint8_t reg_addr, uint16_t reg_data);
int aw85xxx_reg_write_bits(struct aw85xxx *aw85xxx, uint8_t reg_addr, uint16_t mask, uint16_t reg_data);
int aw85xxx_dsp_read(struct aw85xxx *aw85xxx, uint16_t dsp_addr, uint32_t *dsp_data, unsigned char data_type);
int aw85xxx_dsp_write(struct aw85xxx *aw85xxx, uint16_t dsp_addr, uint32_t dsp_data, unsigned char data_type);
int aw85xxx_dsp_write_bits(
	struct aw85xxx *aw85xxx, uint16_t dsp_addr, uint32_t dsp_mask, uint32_t dsp_data, uint8_t data_type);
int aw85xxx_dsp_dump(struct aw85xxx *aw85xxx, unsigned int dsp_madd_reg, unsigned int dsp_mdat_reg,
	unsigned int base_addr,	uint32_t data_len, char *head_name);
int aw85xxx_dsp_writes(struct aw85xxx *aw85xxx, unsigned int dsp_madd_reg, unsigned int dsp_mdat_reg,
	uint8_t *data, uint32_t len, uint16_t base);
int aw85xxx_init(struct aw85xxx *aw85xxx);
int aw85xxx_init_check_chipid(struct aw85xxx *aw85xxx, uint16_t chipid);
void aw85xxx_irq_en(struct aw85xxx *aw85xxx, bool irq_en);

void aw85xxx_com_set_reset_reuse(int* params);
int aw85xxx_com_get_reset_reuse(void);
void aw_com_set_i2s2_en_reuse(int* params);
int aw_com_get_i2s2_en_reuse(void);

#endif
