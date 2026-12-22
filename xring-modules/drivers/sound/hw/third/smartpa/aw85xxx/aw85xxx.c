// SPDX-License-Identifier: GPL-2.0
/* aw85xxx.c -- aw85xxx codec support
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
#include <linux/i2c.h>
#include <linux/firmware.h>
#include <linux/of_gpio.h>
#include <linux/regmap.h>
#include <linux/workqueue.h>
#include <sound/soc.h>
#include <sound/pcm_params.h>
#include <linux/delay.h>
#include <linux/vmalloc.h>
#include <linux/regulator/consumer.h>
#include "aw85xxx.h"
#include "aw85xxx_device.h"
#include "aw85xxx_data_type.h"
#include "aw85xxx_log.h"
#include "aw85xxx_bin_parse.h"
#include "aw85xxx_api.h"

#define AW85XXX_I2C_NAME "aw85xxx_smartpa"
#define AW85XXX_DAI_NAME "xring-spk"
#define AW85XXX_DRIVER_VERSION "v2.0.5.3"
#define AW85XXX_ACF_FILE "aw85xxx_acf.bin"
#define AW85XXX_RATES (SNDRV_PCM_RATE_8000_48000 | SNDRV_PCM_RATE_96000)
#define AW85XXX_FORMATS (SNDRV_PCM_FMTBIT_S16_LE | SNDRV_PCM_FMTBIT_S24_LE | SNDRV_PCM_FMTBIT_S32_LE)

static int g_aw85xxx_dev_cnt;
int aw85xxx_pvdd_flag = 0;
static struct aw_container *g_awinic_cfg;
static const char *const aw85xxx_switch[] = {"PW_ENABLE_NONE", "PW_ENABLE_A", "PW_ENABLE_B", "PW_ENABLE_A_B"};
static const char *const aw85xxx_monitor_switch[] = {"Disable", "Enable"};
static DEFINE_MUTEX(g_aw85xxx_lock);
static int g_reset_reuse = 0;
static int g_i2s2_en_reuse = 0;
static int g_i2c0_en_reuse = 0;
static int g_ext_boost_reuse = 0;
#ifdef AW_DYNAMIC_REG_CODEC_TEST
static unsigned int g_codecs_num = 0;
struct snd_soc_dai_link_component g_aw_codecs[AW_CODEC_MAX_NUM];
#endif
/******************************************************
 *
 * aw85xxx reg write/read
 *
 ******************************************************/
static int aw85xxx_i2c_writes(struct aw85xxx *aw85xxx,
	uint8_t reg_addr, uint8_t *buf, uint16_t len)
{
	int ret = -1;
	uint8_t *data = NULL;

	data = kmalloc(len + 1, GFP_KERNEL);
	if (data == NULL)
		return -ENOMEM;

	data[0] = reg_addr;
	memcpy(&data[1], buf, len);

	ret = i2c_master_send(aw85xxx->i2c, data, len + 1);
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "i2c master send error");
		goto i2c_master_error;
	} else if (ret != (len + 1)) {
		aw_dev_err(aw85xxx->dev, "i2c master send error(size error)");
		ret = -ENXIO;
		goto i2c_master_error;
	}

	kfree(data);
	data = NULL;
	return 0;

i2c_master_error:
	kfree(data);
	data = NULL;
	return ret;
}

static int aw85xxx_i2c_reads(struct aw85xxx *aw85xxx,
		uint8_t reg_addr, uint8_t *data_buf,
		uint16_t data_len)
{
	int ret = -1;
	struct i2c_msg msg[] = {
		[0] = {
				.addr = aw85xxx->i2c->addr,
				.flags = 0,
				.len = sizeof(uint8_t),
				.buf = &reg_addr,
				},
		[1] = {
				.addr = aw85xxx->i2c->addr,
				.flags = I2C_M_RD,
				.len = data_len,
				.buf = data_buf,
				},
	};

	ret = i2c_transfer(aw85xxx->i2c->adapter, msg, ARRAY_SIZE(msg));
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "i2c_transfer failed");
		return ret;
	} else if (ret != aw85xxx_READ_MSG_NUM) {
		aw_dev_err(aw85xxx->dev, "transfer failed(size error)");
		return -ENXIO;
	}

	return 0;
}

static int aw85xxx_i2c_write(struct aw85xxx *aw85xxx,
	uint8_t reg_addr, uint16_t reg_data)
{
	int ret = -1;
	uint8_t cnt = 0;
	uint8_t buf[2] = {0};

	buf[0] = (reg_data & 0xff00) >> 8;
	buf[1] = (reg_data & 0x00ff) >> 0;

	while (cnt < AW_I2C_RETRIES) {
		ret = aw85xxx_i2c_writes(aw85xxx, reg_addr, buf, 2);
		if (ret < 0)
			aw_dev_err(aw85xxx->dev, "i2c_write cnt=%d error=%d",
				cnt, ret);
		else
			break;
		cnt++;
	}

	if (aw85xxx->i2c_log_en)
		aw_dev_info(aw85xxx->dev, "write: reg = 0x%02x, val = 0x%04x",
			reg_addr, reg_data);

	return ret;
}

int aw85xxx_get_version(char *buf, int size)
{
	if (size > strlen(AW85XXX_DRIVER_VERSION)) {
		memcpy(buf, AW85XXX_DRIVER_VERSION, strlen(AW85XXX_DRIVER_VERSION));
		return strlen(AW85XXX_DRIVER_VERSION);
	} else {
		return -ENOMEM;
	}
}

int aw85xxx_get_dev_num(void)
{
	return g_aw85xxx_dev_cnt;
}

static const struct regmap_config aw85xxx_remap_config = {
	.val_bits = 16,
	.reg_bits = 8,
	.reg_format_endian = REGMAP_ENDIAN_LITTLE,
	.val_format_endian = REGMAP_ENDIAN_BIG,
};

static int aw85xxx_regmap_read(struct aw85xxx *aw85xxx,
			uint8_t reg_addr, uint16_t *reg_data)
{
	uint32_t data = 0;
	int ret = -1;

	ret = regmap_read(aw85xxx->regmap, (uint32_t)reg_addr, &data);
	if (ret)
		return ret;

	*reg_data = (uint16_t)data;

	if (aw85xxx->i2c_log_en)
		aw_dev_info(aw85xxx->dev, "read: reg = 0x%02x, val = 0x%04x",
			reg_addr, *reg_data);

	return 0;
}

static int aw85xxx_regmap_write(struct aw85xxx *aw85xxx,
			uint8_t reg_addr, uint16_t reg_data)
{
	int ret = -1;

	ret = regmap_write(aw85xxx->regmap, (uint32_t)reg_addr, (uint32_t)reg_data);
	if (ret)
		return ret;

	if (aw85xxx->i2c_log_en)
		aw_dev_info(aw85xxx->dev, "write: reg = 0x%02x, val = 0x%04x",
			reg_addr, reg_data);

	return 0;
}

static int aw85xxx_regmap_update_bits(struct aw85xxx *aw85xxx,
			uint8_t reg_addr, uint16_t mask, uint16_t reg_data)
{
	int ret = -1;

	ret = regmap_update_bits(aw85xxx->regmap, (uint32_t)reg_addr,
			(~(uint32_t)mask), (uint32_t)reg_data);
	if (ret)
		return ret;

	if (aw85xxx->i2c_log_en)
		aw_dev_info(aw85xxx->dev, "write bits: reg = 0x%02x, val = 0x%04x, mask = 0x%04x",
			reg_addr, reg_data, mask);

	return 0;
}

static int aw85xxx_raw_write(struct aw85xxx *aw85xxx,
			uint8_t reg_addr, uint8_t *data, uint32_t data_len)
{
	int ret = -1;

	ret = regmap_raw_write(aw85xxx->regmap, (uint32_t)reg_addr, data, data_len);
	if (ret)
		return ret;

	if (aw85xxx->i2c_log_en)
		aw_dev_info(aw85xxx->dev, "raw_write: reg = 0x%02x, data_len = %d",
			reg_addr, data_len);

	return 0;
}

int aw85xxx_reg_read(struct aw85xxx *aw85xxx,
			uint8_t reg_addr, uint16_t *reg_data)
{
	int ret = -1;

	mutex_lock(&aw85xxx->i2c_lock);
	ret = aw85xxx_regmap_read(aw85xxx, reg_addr, reg_data);
	if (ret < 0)
		aw_dev_err(aw85xxx->dev,
			"read fail: reg = 0x%02x, val = 0x%04x, ret=%d",
			reg_addr, *reg_data, ret);
	mutex_unlock(&aw85xxx->i2c_lock);

	return ret;
}

int aw85xxx_reg_write(struct aw85xxx *aw85xxx,
			uint8_t reg_addr, uint16_t reg_data)
{
	int ret = -1;

	mutex_lock(&aw85xxx->i2c_lock);
	ret = aw85xxx_regmap_write(aw85xxx, reg_addr, reg_data);
	if (ret < 0)
		aw_dev_err(aw85xxx->dev,
			"write fail: reg = 0x%02x, val = 0x%04x, ret=%d",
			reg_addr, reg_data, ret);
	mutex_unlock(&aw85xxx->i2c_lock);

	return ret;
}

int aw85xxx_reg_write_bits(struct aw85xxx *aw85xxx,
			uint8_t reg_addr, uint16_t mask, uint16_t reg_data)
{
	int ret = -1;

	mutex_lock(&aw85xxx->i2c_lock);
	ret = aw85xxx_regmap_update_bits(aw85xxx, reg_addr, mask, reg_data);
	if (ret < 0)
		aw_dev_err(aw85xxx->dev,
			"update fail:reg=0x%02x, mask=0x%04x, val=0x%04x, ret=%d",
			reg_addr, mask, reg_data, ret);
	mutex_unlock(&aw85xxx->i2c_lock);

	return ret;
}

static int aw85xxx_dsp_write_16bit(struct aw85xxx *aw85xxx,
		uint16_t dsp_addr, uint32_t dsp_data)
{
	struct aw_dsp_mem_desc *desc = &aw85xxx->aw_pa->dsp_mem_desc;
	int ret = -1;

	ret = regmap_write(aw85xxx->regmap, desc->madd_reg, dsp_addr);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "write addr error, ret=%d", ret);
		return ret;
	}

	ret = regmap_write(aw85xxx->regmap, desc->mdat_reg, dsp_data);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "write data error, ret=%d", ret);
		return ret;
	}

	return 0;
}

static int aw85xxx_dsp_write_32bit(struct aw85xxx *aw85xxx,
		uint16_t dsp_addr, uint32_t dsp_data)
{
	struct aw_dsp_mem_desc *desc = &aw85xxx->aw_pa->dsp_mem_desc;
	uint32_t temp_data = 0;
	int ret = -1;

	ret = regmap_write(aw85xxx->regmap, desc->madd_reg, dsp_addr);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "write addr error, ret=%d", ret);
		return ret;
	}

	temp_data = dsp_data & 0x0000FFFF;
	ret = regmap_write(aw85xxx->regmap, desc->mdat_reg, temp_data);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "write datal error, ret=%d", ret);
		return ret;
	}

	temp_data = dsp_data >> 16;
	ret = regmap_write(aw85xxx->regmap, desc->mdat_reg, temp_data);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "write datah error, ret=%d", ret);
		return ret;
	}

	return 0;
}

int aw85xxx_dsp_write(struct aw85xxx *aw85xxx,
		uint16_t dsp_addr, uint32_t dsp_data, unsigned char data_type)
{
	int ret = -1;

	mutex_lock(&aw85xxx->i2c_lock);
	switch (data_type) {
	case AW_DSP_16_DATA:
		ret = aw85xxx_dsp_write_16bit(aw85xxx, dsp_addr, dsp_data);
		if (ret)
			aw_dev_err(aw85xxx->dev, "write dsp_addr[0x%x] 16-bit dsp_data[0x%x] failed",
					dsp_addr, dsp_data);
		break;
	case AW_DSP_32_DATA:
		ret = aw85xxx_dsp_write_32bit(aw85xxx, dsp_addr, dsp_data);
		if (ret)
			aw_dev_err(aw85xxx->dev, "write dsp_addr[0x%x] 32-bit dsp_data[0x%x] failed",
					dsp_addr, dsp_data);
		break;
	default:
		aw_dev_err(aw85xxx->dev, "data type[%d] unsupported", data_type);
		ret = -EINVAL;
		break;
	}

	if (aw85xxx->i2c_log_en)
		aw_dev_info(aw85xxx->dev, "write: reg = 0x%04x, val = 0x%x, type:%d",
			dsp_addr, dsp_data, data_type);

	mutex_unlock(&aw85xxx->i2c_lock);

	return ret;
}

static int aw85xxx_dsp_read_16bit(struct aw85xxx *aw85xxx,
		uint16_t dsp_addr, uint32_t *dsp_data)
{
	struct aw_dsp_mem_desc *desc = &aw85xxx->aw_pa->dsp_mem_desc;
	unsigned int temp_data = 0;
	int ret = -1;

	ret = regmap_write(aw85xxx->regmap, desc->madd_reg, dsp_addr);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "write error, ret=%d", ret);
		return ret;
	}

	ret = regmap_read(aw85xxx->regmap, desc->mdat_reg, &temp_data);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "read error, ret=%d", ret);
		return ret;
	}
	*dsp_data = temp_data;

	return 0;
}

static int aw85xxx_dsp_read_32bit(struct aw85xxx *aw85xxx,
		uint16_t dsp_addr, uint32_t *dsp_data)
{
	struct aw_dsp_mem_desc *desc = &aw85xxx->aw_pa->dsp_mem_desc;
	unsigned int temp_data = 0;
	int ret = -1;

	ret = regmap_write(aw85xxx->regmap, desc->madd_reg, dsp_addr);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "write error, ret=%d", ret);
		return ret;
	}

	ret = regmap_read(aw85xxx->regmap, desc->mdat_reg, &temp_data);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "read error, ret=%d", ret);
		return ret;
	}
	*dsp_data = temp_data;

	ret = regmap_read(aw85xxx->regmap, desc->mdat_reg, &temp_data);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "read error, ret=%d", ret);
		return ret;
	}
	*dsp_data |= (temp_data << 16);

	return 0;
}

int aw85xxx_dsp_read(struct aw85xxx *aw85xxx,
		uint16_t dsp_addr, uint32_t *dsp_data, unsigned char data_type)
{
	int ret = -1;

	mutex_lock(&aw85xxx->i2c_lock);
	switch (data_type) {
	case AW_DSP_16_DATA:
		ret = aw85xxx_dsp_read_16bit(aw85xxx, dsp_addr, dsp_data);
		if (ret)
			aw_dev_err(aw85xxx->dev, "read dsp_addr[0x%x] 16-bit dsp_data[0x%x] failed",
					dsp_addr, *dsp_data);
		break;
	case AW_DSP_32_DATA:
		ret = aw85xxx_dsp_read_32bit(aw85xxx, dsp_addr, dsp_data);
		if (ret)
			aw_dev_err(aw85xxx->dev, "read dsp_addr[0x%x] 32r-bit dsp_data[0x%x] failed",
					dsp_addr, *dsp_data);
		break;
	default:
		aw_dev_err(aw85xxx->dev, "data type[%d] unsupported", data_type);
		ret = -EINVAL;
		break;
	}

	if (aw85xxx->i2c_log_en)
		aw_dev_info(aw85xxx->dev, "read: reg = 0x%04x, val = 0x%x, type:%d",
			dsp_addr, *dsp_data, data_type);

	mutex_unlock(&aw85xxx->i2c_lock);

	return ret;
}

int aw85xxx_dsp_write_bits(struct aw85xxx *aw85xxx, uint16_t dsp_addr,
		uint32_t dsp_mask, uint32_t dsp_data, uint8_t data_type)
{
	uint32_t write_val = 0;
	uint32_t read_val = 0;
	int ret = -1;

	mutex_lock(&aw85xxx->i2c_lock);
	if (data_type == AW_DSP_16_DATA) {
		ret = aw85xxx_dsp_read_16bit(aw85xxx, dsp_addr, &read_val);
		if (ret < 0) {
			aw_dev_err(aw85xxx->dev, "read dsp_addr[0x%04x] 16 bit dsp_data[%04x] failed",
					(uint32_t)dsp_addr, read_val);
			goto exit;
		}
	} else if (data_type == AW_DSP_32_DATA) {
		ret = aw85xxx_dsp_read_32bit(aw85xxx, dsp_addr, &read_val);
		if (ret < 0) {
			aw_dev_err(aw85xxx->dev, "read dsp_addr[0x%04x] 32 bit dsp_data[%08x] failed",
					(uint32_t)dsp_addr, read_val);
			goto exit;
		}
	}

	write_val = read_val & dsp_mask;
	write_val |= dsp_data & (~dsp_mask);

	if (data_type == AW_DSP_16_DATA) {
		ret = aw85xxx_dsp_write_16bit(aw85xxx, dsp_addr, write_val);
		if (ret < 0) {
			aw_dev_err(aw85xxx->dev, "write dsp_addr[0x%04x] 16 bit dsp_data[%04x] failed",
					(uint32_t)dsp_addr, write_val);
			goto exit;
		}
	} else if (data_type == AW_DSP_32_DATA) {
		ret =  aw85xxx_dsp_write_32bit(aw85xxx, dsp_addr, write_val);
		if (ret < 0) {
			aw_dev_err(aw85xxx->dev, "write dsp_addr[0x%04x] 32 bit dsp_data[%08x] failed",
					(uint32_t)dsp_addr, write_val);
			goto exit;
		}
	}

	if (aw85xxx->i2c_log_en)
		aw_dev_info(aw85xxx->dev, "write bits: reg = 0x%04x, val = 0x%x, type:%d, mask:%d",
			dsp_addr, dsp_data, data_type, dsp_mask);
exit:
	mutex_unlock(&aw85xxx->i2c_lock);
	return ret;
}

int aw85xxx_dsp_dump(struct aw85xxx *aw85xxx, unsigned int dsp_madd_reg, unsigned int dsp_mdat_reg,
	unsigned int base_addr,	uint32_t data_len, char *head_name)
{
	char dsp_reg_info[AW_NAME_BUF_MAX] = {0};
	uint16_t reg_val = 0;
	int i = 0;

	mutex_lock(&aw85xxx->i2c_lock);
	aw85xxx_regmap_write(aw85xxx, dsp_madd_reg, base_addr);

	for (i = 0; i < data_len; i += 2) {
		aw85xxx_regmap_read(aw85xxx, dsp_mdat_reg, &reg_val);
		snprintf(dsp_reg_info, AW_NAME_BUF_MAX, "%02x,%02x,", (reg_val >> 0) & 0xff,
					(reg_val >> 8) & 0xff);

		if ((i / 2 + 1) % 8 == 0) {
			aw_dev_info(aw85xxx->dev, "%s: %s", head_name, dsp_reg_info);
			memset(dsp_reg_info, 0, AW_NAME_BUF_MAX);
		}

		if (((data_len) % 8 != 0) &&
			(i == (data_len - 2))) {
			aw_dev_info(aw85xxx->dev, "%s: %s", head_name, dsp_reg_info);
			memset(dsp_reg_info, 0, AW_NAME_BUF_MAX);
		}
	}

	mutex_unlock(&aw85xxx->i2c_lock);

	return 0;
}

int aw85xxx_dsp_writes(struct aw85xxx *aw85xxx, unsigned int dsp_madd_reg, unsigned int dsp_mdat_reg,
			uint8_t *data, uint32_t len, uint16_t base)
{
	int i = 0;
#ifdef AW_DSP_I2C_WRITES
	uint32_t tmp_len = 0;
	uint32_t data_len = 0;
#else
	uint16_t reg_val = 0;
#endif

	mutex_lock(&aw85xxx->i2c_lock);
#ifdef AW_DSP_I2C_WRITES
	/* i2c writes */
	aw85xxx_regmap_write(aw85xxx, dsp_madd_reg, base);

	for (i = 0; i < len; i += AW_MAX_RAM_WRITE_BYTE_SIZE) {
		data_len = (uint32_t)(len - i);
		if (data_len < AW_MAX_RAM_WRITE_BYTE_SIZE)
			tmp_len = data_len;
		else
			tmp_len = AW_MAX_RAM_WRITE_BYTE_SIZE;
		aw85xxx_raw_write(aw85xxx, dsp_mdat_reg, &data[i], tmp_len);
	}
#else
	/* i2c write */
	aw85xxx_regmap_write(aw85xxx, dsp_madd_reg, base);
	for (i = 0; i < len; i += 2) {
		reg_val = (data[i] << 8) + data[i + 1];
		aw85xxx_regmap_write(aw85xxx, dsp_mdat_reg, reg_val);
	}
#endif
	mutex_unlock(&aw85xxx->i2c_lock);

	return 0;
}
#if 0
/**
 * aw85xxx append suffix sound channel information
 */
static void *aw85xxx_devm_kstrdup(struct device *dev, char *buf)
{
	char *str = NULL;

	str = devm_kzalloc(dev, strlen(buf) + 1, GFP_KERNEL);
	if (!str)
		return str;

	memcpy(str, buf, strlen(buf));
	return str;
}

static int aw85xxx_append_i2c_suffix(char *format,
		const char **change_name, struct aw85xxx *aw85xxx)
{
	int i2cbus = aw85xxx->i2c->adapter->nr;
	int addr = aw85xxx->i2c->addr;
	char buf[64] = { 0 };

	snprintf(buf, sizeof(buf), format, *change_name, i2cbus, addr);
	*change_name = aw85xxx_devm_kstrdup(aw85xxx->dev, buf);
	if (!(*change_name))
		return -ENOMEM;

	aw_dev_info(aw85xxx->dev, "change name :%s", *change_name);
	return 0;
}

static int aw85xxx_append_ch_suffix(char *format,
		const char **change_name, struct aw85xxx *aw85xxx)
{
	int dev_num = aw85xxx->aw_pa->dev_num;
	char buf[64] = { 0 };

	snprintf(buf, sizeof(buf), format, *change_name, dev_num);
	*change_name = aw85xxx_devm_kstrdup(aw85xxx->dev, buf);
	if (!(*change_name))
		return -ENOMEM;

	aw_dev_info(aw85xxx->dev, "change name :%s", *change_name);
	return 0;
}
#endif
/**
 * aw85xxx distinguish between codecs and components by version
 */
#ifdef AW_KERNEL_VER_OVER_4_19_1
static struct aw85xxx_componet_codec_ops aw_componet_codec_ops = {
	.kcontrol_codec = snd_soc_kcontrol_component,
	.codec_get_drvdata = snd_soc_component_get_drvdata,
	.add_codec_controls = snd_soc_add_component_controls,
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
	.unregister_codec = snd_soc_unregister_component,
	.register_codec = snd_soc_register_component,
#else
	.register_codec = devm_snd_soc_register_component,
#endif
};
#else
static struct aw85xxx_componet_codec_ops aw_componet_codec_ops = {
	.kcontrol_codec = snd_soc_kcontrol_codec,
	.codec_get_drvdata = snd_soc_codec_get_drvdata,
	.add_codec_controls = snd_soc_add_codec_controls,
	.unregister_codec = snd_soc_unregister_codec,
	.register_codec = snd_soc_register_codec,
};
#endif

static aw_snd_soc_codec_t *aw85xxx_get_codec(struct snd_soc_dai *dai)
{
#ifdef AW_KERNEL_VER_OVER_4_19_1
	return dai->component;
#else
	return dai->codec;
#endif
}

void aw85xxx_irq_en(struct aw85xxx *aw85xxx, bool irq_en)
{
	aw_dev_dbg(aw85xxx->dev, "enter, %s irq", irq_en ? "enable":"disable");

	if (irq_en) {
		if (gpio_is_valid(aw85xxx->irq_gpio))
			enable_irq(gpio_to_irq(aw85xxx->irq_gpio));
	} else {
		if (gpio_is_valid(aw85xxx->irq_gpio))
			disable_irq_nosync(gpio_to_irq(aw85xxx->irq_gpio));
	}
}

static void aw85xxx_start_pa(struct aw85xxx *aw85xxx)
{
	int update_en_flag = AW_UPDATA_EN_DSP_FW;
	int ret = 0;
	int i = 0;

	aw_dev_info(aw85xxx->dev, "enter");

	/* reg/cfg update */
	if (aw85xxx->force_update)
		update_en_flag |= AW_UPDATA_EN_FORCE;

	if (aw85xxx->allow_pw == false) {
		aw_dev_info(aw85xxx->dev, "dev can not allow power");
		return;
	}

	if (aw85xxx->pstream == AW_STREAM_CLOSE) {
		aw_dev_info(aw85xxx->dev, "pstream is close");
		return;
	}

	for (i = 0; i < AW_START_RETRIES; i++) {
		ret = aw85xxx_dev_fw_update(aw85xxx->aw_pa, update_en_flag);
		if (ret < 0) {
			aw_dev_err(aw85xxx->dev, "fw update failed");
			continue;
		}

		ret = aw85xxx_dev_start(aw85xxx->aw_pa);
		if (ret) {
			aw_dev_err(aw85xxx->aw_pa->dev, "aw85xxx device start failed. retry = %d", i);
			/* enable frimware update */
			update_en_flag = (AW_UPDATA_EN_DSP_FW|AW_UPDATA_EN_FORCE);
			continue;
		} else {
			aw_dev_info(aw85xxx->dev, "start success");
			break;
		}
	}
}

static void aw85xxx_startup_work(struct work_struct *work)
{
	struct aw85xxx *aw85xxx =
		container_of(work, struct aw85xxx, start_work.work);

	mutex_lock(&aw85xxx->lock);
	aw85xxx_start_pa(aw85xxx);
	mutex_unlock(&aw85xxx->lock);
}

static void aw85xxx_start(struct aw85xxx *aw85xxx, bool sync_start)
{
	/* sync start */
	if (sync_start == AW_SYNC_START)
		aw85xxx_start_pa(aw85xxx);
	else
		/* async start */
		queue_delayed_work(aw85xxx->work_queue, &aw85xxx->start_work, AW_START_WORK_DELAY_MS);
}

static int aw85xxx_startup(struct snd_pcm_substream *substream, struct snd_soc_dai *dai)
{
	int ret = 0;
	uint32_t re = 0;
	aw_snd_soc_codec_t *codec = aw85xxx_get_codec(dai);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
		aw_dev_info(aw85xxx->dev, "playback enter");

		if (aw85xxx->aw_pa->cali_desc.cali_re == AW_ERRO_CALI_RE_VALUE) {
			ret = aw85xxx_device_params(
				aw85xxx->aw_pa, AW_DEV_BIN_RE_PARAMS, (void *)&re, sizeof(re), AW_GET_DEV_PARAMS);
			if (ret < 0)
				aw_dev_err(aw85xxx->dev, "get cali re failed");
			else
				aw85xxx->aw_pa->cali_desc.cali_re = re;

		}
	} else {
		aw_dev_info(aw85xxx->dev, "capture enter");
	}

	return 0;
}

static int aw85xxx_set_fmt(struct snd_soc_dai *dai, unsigned int fmt)
{
	aw_snd_soc_codec_t *codec = aw85xxx_get_codec(dai);

	aw_dev_info(codec->dev, "fmt=0x%x", fmt);

	return 0;
}

static int aw85xxx_set_dai_sysclk(struct snd_soc_dai *dai,
				int clk_id, unsigned int freq, int dir)
{
	aw_snd_soc_codec_t *codec = aw85xxx_get_codec(dai);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);

	aw_dev_info(aw85xxx->dev, "freq=%d", freq);

	return 0;
}

static int aw85xxx_hw_params(struct snd_pcm_substream *substream,
				struct snd_pcm_hw_params *params,
				struct snd_soc_dai *dai)
{
	aw_snd_soc_codec_t *codec = aw85xxx_get_codec(dai);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);

	/* get CAPTURE rate param  bit width*/
	if (substream->stream == SNDRV_PCM_STREAM_CAPTURE) {
		aw_dev_info(aw85xxx->dev,
			"STREAM_CAPTURE requested rate: %d, width = %d",
			params_rate(params), params_width(params));
	}

	/* get PLAYBACK rate param  bit width*/
	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
		aw_dev_info(aw85xxx->dev,
			"STREAM_PLAYBACK requested rate: %d, width = %d",
			params_rate(params), params_width(params));
	}

	return 0;
}


static int aw85xxx_mute(struct snd_soc_dai *dai, int mute, int stream)
{
	aw_snd_soc_codec_t *codec = aw85xxx_get_codec(dai);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);

	aw_dev_info(aw85xxx->dev, "mute state=%d", mute);

	if (stream != SNDRV_PCM_STREAM_PLAYBACK) {
		aw_dev_info(aw85xxx->dev, "capture");
		return 0;
	}

	if (mute) {
		aw85xxx->pstream = AW_STREAM_CLOSE;
		cancel_delayed_work_sync(&aw85xxx->start_work);
		mutex_lock(&aw85xxx->lock);
		aw85xxx_dev_stop(aw85xxx->aw_pa);
		mutex_unlock(&aw85xxx->lock);
	} else {
		aw85xxx->pstream = AW_STREAM_OPEN;
		mutex_lock(&aw85xxx->lock);
		aw85xxx_start(aw85xxx, aw85xxx->start_type);
		mutex_unlock(&aw85xxx->lock);
	}

	return 0;
}

static void aw85xxx_shutdown(struct snd_pcm_substream *substream,
				struct snd_soc_dai *dai)
{
	aw_snd_soc_codec_t *codec = aw85xxx_get_codec(dai);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);

	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
		aw_dev_info(aw85xxx->dev, "stream playback");
		aw85xxx_dev_stop(aw85xxx->aw_pa);
	} else {
		aw_dev_info(aw85xxx->dev, "stream capture");
	}
}


static const struct snd_soc_dai_ops aw85xxx_dai_ops = {
	.startup = aw85xxx_startup,
	.set_fmt = aw85xxx_set_fmt,
	.set_sysclk = aw85xxx_set_dai_sysclk,
	.hw_params = aw85xxx_hw_params,
	.mute_stream = aw85xxx_mute,
	.shutdown = aw85xxx_shutdown,
};

static struct snd_soc_dai_driver aw85xxx_dai[] = {
	{
		.name = AW85XXX_DAI_NAME,
		.id = 1,
		.playback = {
			.stream_name = "Speaker_Playback",
			.channels_min = 1,
			.channels_max = 2,
			.rates = AW85XXX_RATES,
			.formats = AW85XXX_FORMATS,
		},
		.capture = {
			.stream_name = "Speaker_Capture",
			.channels_min = 1,
			.channels_max = 2,
			.rates = AW85XXX_RATES,
			.formats = AW85XXX_FORMATS,
		},
		.ops = &aw85xxx_dai_ops,

	},
};

#if 0
static int aw85xxx_dai_drv_name(struct aw85xxx *aw85xxx,
				struct snd_soc_dai_driver *dai_drv,
				int num_dai)
{
	int ret = -1;
	int i = 0;

	if ((dai_drv != NULL) && (num_dai > 0)) {
		for (i = 0; i < num_dai; i++) {
			if (aw85xxx->rename_flag == AW_RENAME_ENABLE) {
				ret = aw85xxx_append_ch_suffix("%s-%d",
						&dai_drv->name, aw85xxx);
				if (ret < 0)
					return ret;
				ret = aw85xxx_append_ch_suffix("%s_%d",
						&dai_drv->playback.stream_name, aw85xxx);
				if (ret < 0)
					return ret;
				ret = aw85xxx_append_ch_suffix("%s_%d",
						&dai_drv->capture.stream_name, aw85xxx);
				if (ret < 0)
					return ret;

				dev_set_name(aw85xxx->dev, "%s_%d",
					"aw85xxx_smartpa", aw85xxx->aw_pa->dev_num);
				aw_dev_info(aw85xxx->dev, "change dev_name:%s",
					dev_name(aw85xxx->dev));

			} else {
				ret = aw85xxx_append_i2c_suffix("%s-%d-%x",
						&dai_drv->name, aw85xxx);
				if (ret < 0)
					return ret;
				ret = aw85xxx_append_i2c_suffix("%s_%d_%x",
						&dai_drv->playback.stream_name, aw85xxx);
				if (ret < 0)
					return ret;
				ret = aw85xxx_append_i2c_suffix("%s_%d_%x",
						&dai_drv->capture.stream_name, aw85xxx);
				if (ret < 0)
					return ret;
			}

			aw_dev_info(aw85xxx->dev, "dai name [%s]", dai_drv[i].name);
			aw_dev_info(aw85xxx->dev, "pstream_name [%s]",
						dai_drv[i].playback.stream_name);
			aw_dev_info(aw85xxx->dev, "cstream_name [%s]",
						dai_drv[i].capture.stream_name);
		}
	}

	return 0;
}
#endif

static struct aw85xxx *aw85xxx_malloc_init(struct i2c_client *i2c)
{
	struct aw85xxx *aw85xxx = devm_kzalloc(&i2c->dev,
			sizeof(struct aw85xxx), GFP_KERNEL);
	if (!aw85xxx)
		return NULL;

	mutex_init(&aw85xxx->lock);
	mutex_init(&aw85xxx->i2c_lock);
	aw85xxx->codec_ops = &aw_componet_codec_ops;
	aw85xxx->dbg_en_prof = true;
	aw85xxx->allow_pw = true;
	aw85xxx->dev = &i2c->dev;
	aw85xxx->i2c = i2c;
	aw85xxx->pw_status = AW_PW_ENABLE_A_B;
	aw85xxx->i2c_log_en = 0;
	aw85xxx->start_type = AW_ASYNC_START;

	return aw85xxx;
}

static int aw85xxx_ext_boost_power(struct aw85xxx* aw85xxx, int onoff)
{
	if (gpio_is_valid(aw85xxx->ext_boost_gpio)) {
		gpio_set_value_cansleep(aw85xxx->ext_boost_gpio, onoff);
		usleep_range(AW_1000_US, AW_1000_US + 10);
	}
	else {
		aw_dev_err(aw85xxx->dev, "ext boost gpio failed");
	}

	aw_dev_info(aw85xxx->dev, "enter");

	return 0;
}

static int aw85xxx_i2s2_en_power(struct aw85xxx* aw85xxx, int onoff)
{
	if (gpio_is_valid(aw85xxx->i2s2_en_gpio)) {
		gpio_set_value_cansleep(aw85xxx->i2s2_en_gpio, onoff);
	}
	else {
		aw_dev_err(aw85xxx->dev, "i2s2 en gpio power failed");
	}

	aw_dev_info(aw85xxx->dev, "enter");

	return 0;
}

static int aw85xxx_i2c0_en_power(struct aw85xxx* aw85xxx, int onoff)
{
	if (gpio_is_valid(aw85xxx->i2c0_en_gpio)) {
		gpio_set_value_cansleep(aw85xxx->i2c0_en_gpio, onoff);
	}
	else {
		aw_dev_err(aw85xxx->dev, "i2c0 en gpio power failed");
	}

	aw_dev_info(aw85xxx->dev, "enter");

	return 0;
}

static struct regulator_bulk_data aw85xxx_supplies[] = {
	{.supply = "VA"  },  // 1.8V
	{.supply = "VP" },
};

static int aw85xxx_vdd_power(struct aw85xxx* aw85xxx)
{
	int ret = -1;
	ret = devm_regulator_bulk_get(aw85xxx->dev, ARRAY_SIZE(aw85xxx_supplies), aw85xxx_supplies);
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "supplies ldo gpio failed");
		return ret;
	}
		
	ret = regulator_bulk_enable(ARRAY_SIZE(aw85xxx_supplies), aw85xxx_supplies);
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "failed enable supplies ldo");
		return ret;
	}
	usleep_range(AW_2000_US, AW_2000_US + 10);
	return ret;
}

static int aw85xxx_hw_reset(struct aw85xxx *aw85xxx)
{
	if (gpio_is_valid(aw85xxx->reset_gpio)) {
		gpio_set_value_cansleep(aw85xxx->reset_gpio, 0);
		usleep_range(AW_1000_US, AW_1000_US + 10);
		gpio_set_value_cansleep(aw85xxx->reset_gpio, 1);
		usleep_range(AW_5000_US, AW_5000_US + 10);
	} else {
		aw_dev_err(aw85xxx->dev, "reset gpio failed");
	}

	aw_dev_info(aw85xxx->dev, "enter");

	return 0;
}

static int aw85xxx_profile_info(struct snd_kcontrol *kcontrol,
			 struct snd_ctl_elem_info *uinfo)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);
	const char *prof_name = NULL;
	char *name = NULL;
	int count = 0;
	int ret = 0;

	uinfo->type = SNDRV_CTL_ELEM_TYPE_ENUMERATED;
	uinfo->count = 1;

	count = aw85xxx_dev_get_profile_count(aw85xxx->aw_pa);
	if (count <= 0) {
		uinfo->value.enumerated.items = 0;
		aw_pr_err("get count[%d] failed", count);
		return 0;
	}

	uinfo->value.enumerated.items = count;

	if (uinfo->value.enumerated.item >= count)
		uinfo->value.enumerated.item = count - 1;

	name = uinfo->value.enumerated.name;
	count = uinfo->value.enumerated.item;

	prof_name = aw85xxx_dev_get_prof_name(aw85xxx->aw_pa, count);
	if (prof_name == NULL) {
		ret = strscpy(uinfo->value.enumerated.name, "null",
						strlen("null") + 1);
		if (ret < 0)
			aw_pr_err("copy profile name [null] failed");
		return 0;
	}

	ret = strscpy(name, prof_name, sizeof(uinfo->value.enumerated.name));
	if (ret < 0)
		aw_pr_err("copy profile name failed");

	return 0;
}

static int aw85xxx_profile_get(struct snd_kcontrol *kcontrol,
			struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);

	ucontrol->value.integer.value[0] = aw85xxx_dev_get_profile_index(aw85xxx->aw_pa);
	aw_dev_dbg(codec->dev, "profile index [%d]",
			aw85xxx_dev_get_profile_index(aw85xxx->aw_pa));

	return 0;
}

static int aw85xxx_profile_set(struct snd_kcontrol *kcontrol,
		struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);
	int cur_index = 0;
	int ret = -1;

	if (aw85xxx->dbg_en_prof == false) {
		aw_dev_info(codec->dev, "profile close");
		return 0;
	}

	/* check value valid */
	ret = aw85xxx_dev_check_profile_index(aw85xxx->aw_pa, ucontrol->value.integer.value[0]);
	if (ret) {
		aw_dev_info(codec->dev, "unsupported index %ld",
					ucontrol->value.integer.value[0]);
		return -EINVAL;
	}

	/* check cur_index == set value */
	cur_index = aw85xxx_dev_get_profile_index(aw85xxx->aw_pa);
	if (cur_index == ucontrol->value.integer.value[0]) {
		aw_dev_info(codec->dev, "index no change");
		return 0;
	}

	/* pa stop or stopping just set profile */
	mutex_lock(&aw85xxx->lock);
	aw85xxx_dev_set_profile_index(aw85xxx->aw_pa, ucontrol->value.integer.value[0]);

	if (aw85xxx->pstream) {
		aw85xxx_dev_stop(aw85xxx->aw_pa);
		aw85xxx_start(aw85xxx, AW_SYNC_START);
	}

	mutex_unlock(&aw85xxx->lock);

	aw_dev_info(codec->dev, "profile id %ld", ucontrol->value.integer.value[0]);
	return 1;
}

static int aw85xxx_monitor_switch_info(struct snd_kcontrol *kcontrol,
	struct snd_ctl_elem_info *uinfo)
{
	int count = 0;
	int ret = -1;

	uinfo->type = SNDRV_CTL_ELEM_TYPE_ENUMERATED;
	uinfo->count = 1;
	count = 2;

	uinfo->value.enumerated.items = count;

	if (uinfo->value.enumerated.item >= count)
		uinfo->value.enumerated.item = count - 1;

	ret = strscpy(uinfo->value.enumerated.name,
	aw85xxx_monitor_switch[uinfo->value.enumerated.item],
	strlen(aw85xxx_monitor_switch[uinfo->value.enumerated.item]) + 1);
	if (ret < 0)
		aw_pr_err("copy monitor switch name failed");

	return 0;
}

static int aw85xxx_monitor_switch_get(struct snd_kcontrol *kcontrol,
	struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec =
	aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx =
	aw_componet_codec_ops.codec_get_drvdata(codec);
	struct aw_monitor_desc *monitor_desc = &aw85xxx->aw_pa->monitor_desc;

	ucontrol->value.integer.value[0] = monitor_desc->monitor_cfg.monitor_switch;

	return 0;
}

static int aw85xxx_monitor_switch_set(struct snd_kcontrol *kcontrol,
					struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec =
	aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx =
	aw_componet_codec_ops.codec_get_drvdata(codec);
	struct aw_monitor_desc *monitor_desc = &aw85xxx->aw_pa->monitor_desc;
	uint32_t enable = 0;

	aw_dev_info(codec->dev, "set monitor_switch:%ld", ucontrol->value.integer.value[0]);

	enable = ucontrol->value.integer.value[0];

	if (monitor_desc->monitor_cfg.monitor_switch == enable) {
		aw_dev_info(aw85xxx->dev, "monitor_switch not change");
		return 0;
	}
	monitor_desc->monitor_cfg.monitor_switch = enable;
	if (enable)
	aw85xxx_monitor_start(monitor_desc);

	return 1;
}

static int aw85xxx_switch_info(struct snd_kcontrol *kcontrol,
			struct snd_ctl_elem_info *uinfo)
{
	int count = 0;
	int ret = -1;

	uinfo->type = SNDRV_CTL_ELEM_TYPE_ENUMERATED;
	uinfo->count = 1;
	count = 4;

	uinfo->value.enumerated.items = count;

	if (uinfo->value.enumerated.item >= count)
		uinfo->value.enumerated.item = count - 1;

	ret = strscpy(uinfo->value.enumerated.name,
		aw85xxx_switch[uinfo->value.enumerated.item],
		strlen(aw85xxx_switch[uinfo->value.enumerated.item]) + 1);
	if (ret < 0)
		aw_pr_err("copy switch name failed");

	return 0;
}

static int aw85xxx_switch_get(struct snd_kcontrol *kcontrol,
			struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);

	ucontrol->value.integer.value[0] = aw85xxx->pw_status;

	return 0;
}

static int aw85xxx_switch_set(struct snd_kcontrol *kcontrol,
		struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);

	aw_dev_info(codec->dev, "set value:%ld", ucontrol->value.integer.value[0]);

	if ((ucontrol->value.integer.value[0] > AW_PW_ENABLE_A_B) ||
		(ucontrol->value.integer.value[0] < AW_PW_ENABLE_NONE)) {
		aw_dev_info(aw85xxx->dev, "illegal value %ld", ucontrol->value.integer.value[0]);
		return 0;
	}

	if (ucontrol->value.integer.value[0] == aw85xxx->pw_status) {
		aw_dev_info(aw85xxx->dev, "PA switch not change");
		return 0;
	}

	aw85xxx->pw_status = ucontrol->value.integer.value[0];
	aw85xxx_dev_update_hmute_flag(aw85xxx->aw_pa, aw85xxx->pw_status);

	if (aw85xxx->pstream) {
		if (ucontrol->value.integer.value[0] == AW_PW_ENABLE_NONE) {
			cancel_delayed_work_sync(&aw85xxx->start_work);
			mutex_lock(&aw85xxx->lock);
			aw85xxx_dev_stop(aw85xxx->aw_pa);
			aw85xxx->allow_pw = false;
			mutex_unlock(&aw85xxx->lock);
		} else {
			cancel_delayed_work_sync(&aw85xxx->start_work);
			mutex_lock(&aw85xxx->lock);
			aw85xxx->allow_pw = true;
			aw85xxx_start(aw85xxx, AW_SYNC_START);
			mutex_unlock(&aw85xxx->lock);
		}
	} else {
		mutex_lock(&aw85xxx->lock);
		if (ucontrol->value.integer.value[0] == AW_PW_ENABLE_NONE)
			aw85xxx->allow_pw = false;
		else
			aw85xxx->allow_pw = true;

		mutex_unlock(&aw85xxx->lock);
	}

	return 1;
}

static int aw85xxx_volume_info(struct snd_kcontrol *kcontrol,
					struct snd_ctl_elem_info *uinfo)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);
	uint32_t value = 0;

	aw85xxx_dev_get_mute_volume(aw85xxx->aw_pa, &value, CHANNEL_A);

	/* set kcontrol info */
	uinfo->type = SNDRV_CTL_ELEM_TYPE_INTEGER;
	uinfo->count = 1;
	uinfo->value.integer.min = 0;
	uinfo->value.integer.max = value;

	return 0;
}

static int aw85xxx_volume_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);
	uint32_t value = 0;

	aw85xxx_dev_get_volume(aw85xxx->aw_pa, &value, CHANNEL_A);
	ucontrol->value.integer.value[0] = value;
	aw_dev_info(aw85xxx->dev, "value[0]=%d", value);

	return 0;
}

static int aw85xxx_volume_set(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	uint32_t value = 0;
	int ret = -1;

	value = ucontrol->value.integer.value[0];
	ret = aw85xxx_dev_set_volume(aw_dev, value, CHANNEL_A);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "set volume failed");
		return -EINVAL;
	}
	aw_dev_info(aw85xxx->dev, "value[0]=%d", value);

	return 1;
}

static int aw85xxx_right_volume_info(struct snd_kcontrol *kcontrol,
					struct snd_ctl_elem_info *uinfo)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);
	uint32_t value = 0;

	aw85xxx_dev_get_mute_volume(aw85xxx->aw_pa, &value, CHANNEL_B);

	/* set kcontrol info */
	uinfo->type = SNDRV_CTL_ELEM_TYPE_INTEGER;
	uinfo->count = 1;
	uinfo->value.integer.min = 0;
	uinfo->value.integer.max = value;

	return 0;
}

static int aw85xxx_right_volume_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);
	uint32_t value = 0;

	aw85xxx_dev_get_volume(aw85xxx->aw_pa, &value, CHANNEL_B);
	ucontrol->value.integer.value[0] = value;
	aw_dev_info(aw85xxx->dev, "value[0]=%d", value);

	return 0;
}

static int aw85xxx_right_volume_set(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	uint32_t value = 0;
	int ret = -1;

	value = ucontrol->value.integer.value[0];
	ret = aw85xxx_dev_set_volume(aw_dev, value, CHANNEL_B);
	if (ret < 0) {
		aw_dev_err(aw_dev->dev, "set volume failed");
		return -EINVAL;
	}
	aw_dev_info(aw85xxx->dev, "value[0]=%d", value);

	return 1;
}

static int aw85xxx_add_dynamic_ctl(struct aw85xxx *aw85xxx)
{
	struct snd_kcontrol_new *aw85xxx_dev_control = NULL;
	char *kctl_name = NULL;

	aw85xxx_dev_control = devm_kzalloc(aw85xxx->codec->dev, sizeof(struct snd_kcontrol_new) * 2, GFP_KERNEL);
	if (aw85xxx_dev_control == NULL)
		return -ENOMEM;

	kctl_name = devm_kzalloc(aw85xxx->codec->dev, AW_NAME_BUF_MAX, GFP_KERNEL);
	if (kctl_name == NULL)
		return -ENOMEM;

	snprintf(kctl_name, AW_NAME_BUF_MAX, "aw85xxx_dev_%u_prof", aw85xxx->aw_pa->dev_num);

	aw85xxx_dev_control[0].name = kctl_name;
	aw85xxx_dev_control[0].iface = SNDRV_CTL_ELEM_IFACE_MIXER;
	aw85xxx_dev_control[0].info = aw85xxx_profile_info;
	aw85xxx_dev_control[0].get = aw85xxx_profile_get;
	aw85xxx_dev_control[0].put = aw85xxx_profile_set;

	kctl_name = devm_kzalloc(aw85xxx->codec->dev, AW_NAME_BUF_MAX, GFP_KERNEL);
	if (!kctl_name)
		return -ENOMEM;

	snprintf(kctl_name, AW_NAME_BUF_MAX, "aw85xxx_dev_%u_monitor_switch", aw85xxx->aw_pa->dev_num);

	aw85xxx_dev_control[1].name = kctl_name;
	aw85xxx_dev_control[1].iface = SNDRV_CTL_ELEM_IFACE_MIXER;
	aw85xxx_dev_control[1].info = aw85xxx_monitor_switch_info;
	aw85xxx_dev_control[1].get = aw85xxx_monitor_switch_get;
	aw85xxx_dev_control[1].put = aw85xxx_monitor_switch_set;

	aw_componet_codec_ops.add_codec_controls(aw85xxx->codec, aw85xxx_dev_control, 2);

	return 0;
}

static struct snd_kcontrol_new aw85xxx_static_controls[] = {
	{
		.iface = SNDRV_CTL_ELEM_IFACE_MIXER,
		.info = aw85xxx_switch_info,
		.get = aw85xxx_switch_get,
		.put = aw85xxx_switch_set,
	},
	{
		.iface = SNDRV_CTL_ELEM_IFACE_MIXER,
		.info = aw85xxx_volume_info,
		.get = aw85xxx_volume_get,
		.put = aw85xxx_volume_set,
	},
	{
		.iface = SNDRV_CTL_ELEM_IFACE_MIXER,
		.info = aw85xxx_right_volume_info,
		.get = aw85xxx_right_volume_get,
		.put = aw85xxx_right_volume_set,
	},
};

static void aw85xxx_add_static_ctl(struct aw85xxx *aw85xxx)
{
	char *volume_right_kctl_name = NULL;
	char *switch_kctl_name = NULL;
	char *volume_kctl_name = NULL;
	int last = 0;

	switch_kctl_name = devm_kzalloc(aw85xxx->codec->dev, AW_NAME_BUF_MAX, GFP_KERNEL);
	if (!switch_kctl_name)
		return;

	snprintf(switch_kctl_name, AW_NAME_BUF_MAX, "aw85xxx_dev_%u_switch", aw85xxx->aw_pa->dev_num);
	aw85xxx_static_controls[0].name = switch_kctl_name;

	if (aw85xxx->aw_pa->chip_id != AW85XXX_PID_2322) {
		volume_kctl_name = devm_kzalloc(aw85xxx->codec->dev, AW_NAME_BUF_MAX, GFP_KERNEL);
		if (!volume_kctl_name)
			return;
		snprintf(volume_kctl_name, AW_NAME_BUF_MAX, "aw85xxx_dev_%u_volume", aw85xxx->aw_pa->dev_num);
		aw85xxx_static_controls[1].name = volume_kctl_name;
		last++;
	} else {
		volume_kctl_name = devm_kzalloc(aw85xxx->codec->dev, AW_NAME_BUF_MAX, GFP_KERNEL);
		if (!volume_kctl_name)
			return;
		snprintf(volume_kctl_name, AW_NAME_BUF_MAX, "aw85xxx_dev_left_%u_volume", aw85xxx->aw_pa->dev_num);
		aw85xxx_static_controls[1].name = volume_kctl_name;

		volume_right_kctl_name = devm_kzalloc(aw85xxx->codec->dev, AW_NAME_BUF_MAX, GFP_KERNEL);
		if (!volume_right_kctl_name) {
			aw_dev_err(aw85xxx->dev, "kzalloc volume_right_kctl_name failed!");
			return;
		}
		snprintf(volume_right_kctl_name, AW_NAME_BUF_MAX, "aw85xxx_dev_right_%u_volume", aw85xxx->aw_pa->dev_num);
		aw85xxx_static_controls[2].name = volume_right_kctl_name;
	}

	aw_componet_codec_ops.add_codec_controls(
		aw85xxx->codec, &aw85xxx_static_controls[0], ARRAY_SIZE(aw85xxx_static_controls) - last);
}

static int aw85xxx_mute_gpio_info(struct snd_kcontrol *kcontrol,
	struct snd_ctl_elem_info *uinfo)
{
	/* set kcontrol info */
	uinfo->type = SNDRV_CTL_ELEM_TYPE_INTEGER;
	uinfo->count = 1;
	uinfo->value.integer.min = 0;
	uinfo->value.integer.max = 1;

	return 0;
}

static int aw85xxx_get_mute_gpio(struct snd_kcontrol *kcontrol,
	struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);
	int val = gpio_get_value_cansleep(aw85xxx->mute_gpio);

	ucontrol->value.integer.value[0] = val;

	return 0;
}

static int aw85xxx_set_mute_gpio(struct snd_kcontrol *kcontrol,
	struct snd_ctl_elem_value *ucontrol)
{
	aw_snd_soc_codec_t *codec = aw_componet_codec_ops.kcontrol_codec(kcontrol);
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(codec);

	gpio_set_value_cansleep(aw85xxx->mute_gpio, ucontrol->value.integer.value[0]);

	return 0;
}

static struct snd_kcontrol_new aw85xxx_mute_gpio_controls[] = {
	{
		.iface = SNDRV_CTL_ELEM_IFACE_MIXER,
		.info = aw85xxx_mute_gpio_info,
		.get = aw85xxx_get_mute_gpio,
		.put = aw85xxx_set_mute_gpio,
	},
};

static void aw85xxx_add_mute_gpio_controls(struct aw85xxx *aw85xxx)
{
	char *mute_gpio_kctl_name = NULL;

	mute_gpio_kctl_name = devm_kzalloc(aw85xxx->codec->dev, AW_NAME_BUF_MAX, GFP_KERNEL);
	if (!mute_gpio_kctl_name) {
		aw_dev_err(aw85xxx->dev, "kzalloc mute_gpio_kctl_name failed!");
		return ;
	}
	snprintf(mute_gpio_kctl_name, AW_NAME_BUF_MAX, "aw85xxx_dev_%u_mute_gpio", aw85xxx->aw_pa->dev_num);
	aw85xxx_mute_gpio_controls[0].name = mute_gpio_kctl_name;

	aw_componet_codec_ops.add_codec_controls(aw85xxx->codec,
					&aw85xxx_mute_gpio_controls[0], ARRAY_SIZE(aw85xxx_mute_gpio_controls));
}

static int aw85xxx_request_fw_file(struct aw85xxx *aw85xxx)
{
	const struct firmware *cont = NULL;
	struct aw_container *aw_cfg = NULL;
	int ret = -1;
	int i = 0;

	for (i = 0; i < AW_START_RETRIES; i++) {
		ret = request_firmware(&cont, AW85XXX_ACF_FILE, aw85xxx->dev);
		if ((ret < 0) || (!cont)) {
			aw85xxx->fw_retry_cnt++;
			aw_dev_err(aw85xxx->dev, "load [%s] try [%d]!",
						AW85XXX_ACF_FILE, aw85xxx->fw_retry_cnt);

			if (aw85xxx->fw_retry_cnt == AW_START_RETRIES) {
				aw85xxx->fw_retry_cnt = 0;
				return ret;
			}
			msleep(1000);
		} else {
			break;
		}
	}

	aw_dev_info(aw85xxx->dev, "loaded %s - size: %zu",
		AW85XXX_ACF_FILE, cont ? cont->size : 0);

	mutex_lock(&g_aw85xxx_lock);
	if (g_awinic_cfg == NULL) {
		aw_cfg = vzalloc(cont->size + sizeof(int));
		if (aw_cfg == NULL) {
			release_firmware(cont);
			mutex_unlock(&g_aw85xxx_lock);
			return -ENOMEM;
		}
		aw_cfg->len = (int)cont->size;
		memcpy(aw_cfg->data, cont->data, cont->size);
		ret = aw85xxx_dev_load_acf_check(aw_cfg);
		if (ret < 0) {
			aw_dev_err(aw85xxx->dev, "Load [%s] failed ....!", AW85XXX_ACF_FILE);
			vfree(aw_cfg);
			aw_cfg = NULL;
			release_firmware(cont);
			mutex_unlock(&g_aw85xxx_lock);
			return ret;
		}
		g_awinic_cfg = aw_cfg;
	} else {
		aw_cfg = g_awinic_cfg;
		aw_dev_info(aw85xxx->dev, "[%s] already loaded...", AW85XXX_ACF_FILE);
	}
	release_firmware(cont);
	mutex_unlock(&g_aw85xxx_lock);

	mutex_lock(&aw85xxx->lock);

	ret = aw85xxx_dev_init(aw85xxx->aw_pa, aw_cfg);
	if (ret < 0) {
		mutex_unlock(&aw85xxx->lock);
		return ret;
	}

	ret = aw85xxx_add_dynamic_ctl(aw85xxx);
	if (ret < 0)
		aw_dev_err(aw85xxx->dev, "create control failed");

	mutex_unlock(&aw85xxx->lock);

	return 0;
}

static void aw85xxx_interrupt_work(struct work_struct *work)
{
	struct aw85xxx *aw85xxx = container_of(work, struct aw85xxx, interrupt_work.work);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	int ret = -1, i;

	aw_dev_info(aw85xxx->dev, "enter");

	mutex_lock(&aw85xxx->lock);

	aw85xxx_irq_en(aw85xxx, false);

	/* check interrupt reg */
	ret = aw85xxx_dev_intpt_check(aw_dev);
	if (ret) {
		aw85xxx_dev_clear_int_st(aw_dev);

		/* restore PA and check intpt ,over 5 stop pa */
		for (i = 0; i < 5; i++) {
			aw85xxx_dev_intpt_proc(aw_dev);
			mdelay(1000);
			if (!aw85xxx_dev_intpt_check(aw_dev))
				break;
		}
		if (i == 5) {
			aw85xxx_dev_stop(aw_dev);
			goto intpt_restore;
		}
	}

	if (!aw85xxx_dev_rt_crc_check(aw_dev)) {
		aw_dev_err(aw85xxx->dev, "crc_dsp_check failed");

		/* pa stop or stopping just set profile */
		if (aw85xxx->pstream) {
			/* stop dev */
			aw85xxx_dev_stop(aw85xxx->aw_pa);
			/* update all fw */
			aw85xxx_dev_fw_update(aw_dev, AW_UPDATA_EN_DSP_FW|AW_UPDATA_EN_FORCE);
			/* start dev */
			aw85xxx_start(aw85xxx, AW_SYNC_START);
		}
	}

intpt_restore:
	/* clear int reg */
	aw85xxx_dev_clear_int_st(aw_dev);

	/* unmask interrupt */
	ret = aw85xxx_dev_intpt_en(aw_dev, AW_DEV_ENABLE);
	if (ret < 0)
		aw_dev_err(aw_dev->dev, "enable interrupt failed");

	aw85xxx_irq_en(aw85xxx, true);

	mutex_unlock(&aw85xxx->lock);
}

static void aw85xxx_fw_work(struct work_struct *work)
{
	struct aw85xxx *aw85xxx = container_of(work,
				struct aw85xxx, acf_work.work);
	int ret = -1;

	ret = aw85xxx_request_fw_file(aw85xxx);
	if (ret < 0)
		aw_dev_err(aw85xxx->dev, "load profile failed");

}

static void aw85xxx_load_fw(struct aw85xxx *aw85xxx)
{
	int ret = -1;

	if (aw85xxx->sync_load) {
		/* sync loading */
		ret = aw85xxx_request_fw_file(aw85xxx);
		if (ret < 0)
			aw_dev_err(aw85xxx->dev, "load profile failed");
	} else {
		/* async loading */
		queue_delayed_work(aw85xxx->work_queue, &aw85xxx->acf_work, msecs_to_jiffies(AW_LOAD_FW_DELAY_TIME));
	}
}

static int aw85xxx_codec_probe(aw_snd_soc_codec_t *aw_codec)
{
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(aw_codec);

	aw_dev_info(aw85xxx->dev, "enter");

	/* destroy_workqueue(struct workqueue_struct *wq) */
	aw85xxx->work_queue = create_singlethread_workqueue("aw85xxx");
	if (!aw85xxx->work_queue) {
		aw_dev_err(aw85xxx->dev, "create workqueue failed !");
		return -EINVAL;
	}

	INIT_DELAYED_WORK(&aw85xxx->interrupt_work, aw85xxx_interrupt_work);
	INIT_DELAYED_WORK(&aw85xxx->start_work, aw85xxx_startup_work);
	INIT_DELAYED_WORK(&aw85xxx->acf_work, aw85xxx_fw_work);

	aw85xxx->codec = aw_codec;

	aw85xxx_add_static_ctl(aw85xxx);

	if (gpio_is_valid(aw85xxx->mute_gpio))
		aw85xxx_add_mute_gpio_controls(aw85xxx);
	aw85xxx_load_fw(aw85xxx);

	return 0;
}

#ifdef AW_KERNEL_VER_OVER_4_19_1
static void aw85xxx_codec_remove(aw_snd_soc_codec_t *aw_codec)
{
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(aw_codec);

	aw_dev_info(aw85xxx->dev, "enter");

	cancel_delayed_work_sync(&aw85xxx->interrupt_work);
	cancel_delayed_work_sync(&aw85xxx->acf_work);
	cancel_delayed_work_sync(&aw85xxx->start_work);

	if (aw85xxx->work_queue)
		destroy_workqueue(aw85xxx->work_queue);

	aw85xxx_dev_deinit(aw85xxx->aw_pa);
}
#else
static int aw85xxx_codec_remove(aw_snd_soc_codec_t *aw_codec)
{
	struct aw85xxx *aw85xxx = aw_componet_codec_ops.codec_get_drvdata(aw_codec);

	aw_dev_info(aw85xxx->dev, "enter");

	cancel_delayed_work_sync(&aw85xxx->interrupt_work);
	cancel_delayed_work_sync(&aw85xxx->acf_work);
	cancel_delayed_work_sync(&aw85xxx->start_work);

	if (aw85xxx->work_queue)
		destroy_workqueue(aw85xxx->work_queue);

	aw85xxx_dev_deinit(aw85xxx->aw_pa);

	return 0;
}
#endif

#ifdef AW_KERNEL_VER_OVER_4_19_1
static const struct snd_soc_component_driver soc_codec_dev_aw85xxx = {
	.probe = aw85xxx_codec_probe,
	.remove = aw85xxx_codec_remove,
};
#else
static const struct snd_soc_codec_driver soc_codec_dev_aw85xxx = {
	.probe = aw85xxx_codec_probe,
	.remove = aw85xxx_codec_remove,
};
#endif

#ifdef AW_DYNAMIC_REG_CODEC_TEST
static void aw_set_dai_name(const char* drvdainame, const char* drvname)
{
	mutex_lock(&g_aw85xxx_lock);
	if (g_codecs_num < AW_CODEC_MAX_NUM) {
		g_aw_codecs[g_codecs_num].dai_name = drvdainame;
		g_aw_codecs[g_codecs_num].name = drvname;
		g_codecs_num++;
		
	}
	mutex_unlock(&g_aw85xxx_lock);
}

int aw85xxx_update_dai_link_name(struct snd_soc_card* card, const char* rx_stream_name, const char* tx_stream_name)
{
	int i;
	if (g_codecs_num != 0) {
		for (i = 0; i < card->num_links; i++) {
			if ((!strcmp(card->dai_link[i].stream_name, rx_stream_name)) ||
				(!strcmp(card->dai_link[i].stream_name, tx_stream_name))) {
				card->dai_link[i].num_codecs = g_codecs_num;
				card->dai_link[i].codecs = g_aw_codecs;
			}
		}
	}
	else {
		for (i = 0; i < card->num_links; i++) {
			if ((!strcmp(card->dai_link[i].stream_name, rx_stream_name)) ||
				(!strcmp(card->dai_link[i].stream_name, tx_stream_name))) {
				card->dai_link[i].num_codecs = 1;
				card->dai_link[i].codecs->name = "snd-soc-dummy";
				card->dai_link[i].codecs->dai_name = "snd-soc-dummy-dai";	
			}
		}
		aw_pr_err("aw_codecs is empty\n");
	}
	return 0;
}
EXPORT_SYMBOL_GPL(aw85xxx_update_dai_link_name);
#endif

static int aw85xxx_componet_codec_register(struct aw85xxx *aw85xxx)
{
	struct snd_soc_dai_driver *dai_drv = NULL;
	int ret = -1;
#ifdef AW_DYNAMIC_REG_CODEC_TEST
	struct device_node* np = aw85xxx->dev->of_node;
#endif

	dai_drv = devm_kzalloc(aw85xxx->dev, sizeof(aw85xxx_dai), GFP_KERNEL);
	if (dai_drv == NULL)
		return -ENOMEM;

	memcpy(dai_drv, aw85xxx_dai, sizeof(aw85xxx_dai));

#if 0
	ret = aw85xxx_dai_drv_name(aw85xxx, dai_drv, 1);
	if (ret < 0)
		return ret;
#endif

	ret = aw85xxx->codec_ops->register_codec(aw85xxx->dev,
			&soc_codec_dev_aw85xxx,
			dai_drv, ARRAY_SIZE(aw85xxx_dai));
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "failed to register aw85xxx: %d", ret);
		return ret;
	}

	if (aw85xxx->rename_flag == AW_RENAME_ENABLE) {
		dev_set_name(aw85xxx->dev, "%d-00%x",
			aw85xxx->i2c->adapter->nr, aw85xxx->i2c->addr);
		aw_dev_info(aw85xxx->dev, "reset dev_name:%s",
			dev_name(aw85xxx->dev));
	}
#ifdef AW_DYNAMIC_REG_CODEC_TEST
	aw_set_dai_name(dai_drv->name, np->name);
#endif
	return 0;
}

/**
 * aw85xxx interrupt
 */
static irqreturn_t aw85xxx_irq(int irq, void *data)
{
	struct aw85xxx *aw85xxx = data;
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	int ret = -1;

	if (aw85xxx == NULL) {
		aw_pr_err("pointer is NULL");
		return -EINVAL;
	}

	aw_dev_info(aw85xxx->dev, "enter");

	/* mask all irq */
	ret = aw85xxx_dev_intpt_en(aw_dev, AW_DEV_DISABLE);
	if (ret < 0)
		aw_dev_err(aw_dev->dev, "disable interrupt failed");

	/* upload workqueue */
	if (aw85xxx->work_queue)
		queue_delayed_work(aw85xxx->work_queue,
				&aw85xxx->interrupt_work, 0);

	return IRQ_HANDLED;
}

static int aw85xxx_interrupt_init(struct aw85xxx *aw85xxx)
{
	int irq_flags = 0;
	int ret = -1;

	if (gpio_is_valid(aw85xxx->irq_gpio)) {
		irq_flags = IRQF_TRIGGER_FALLING | IRQF_ONESHOT;
		ret = devm_request_threaded_irq(aw85xxx->dev,
					gpio_to_irq(aw85xxx->irq_gpio),
					NULL, aw85xxx_irq, irq_flags,
					"aw85xxx", aw85xxx);
		if (ret) {
			aw_dev_err(aw85xxx->dev, "Failed to request IRQ %d: %d",
					gpio_to_irq(aw85xxx->irq_gpio), ret);
			return ret;
		}
		aw85xxx_irq_en(aw85xxx, false);
	} else {
		aw_dev_info(aw85xxx->dev, "skipping IRQ registration");
	}

	return 0;
}

static void aw85xxx_parse_force_update_dt(struct aw85xxx *aw85xxx)
{
	struct device_node *np = aw85xxx->dev->of_node;
	int32_t force_update = 0;
	int ret = -1;

	ret = of_property_read_u32(np, "force-update", &force_update);
	if (ret < 0) {
		aw_dev_info(aw85xxx->dev,
			"read force-update failed,default force update off");
		force_update = AW_SYNC_DISABLE;
	} else {
		aw_dev_info(aw85xxx->dev,
			"force_update is %d", force_update);
	}

	aw85xxx->force_update = force_update;
}

static void aw85xxx_parse_rename_dt(struct aw85xxx *aw85xxx)
{
	struct device_node *np = aw85xxx->dev->of_node;
	uint32_t rename_enable = 0;
	int ret = -1;

	ret = of_property_read_u32(np, "rename-flag", &rename_enable);
	if (ret < 0) {
		aw_dev_info(aw85xxx->dev,
			"read rename flag failed,default rename off");
		rename_enable = AW_RENAME_DISABLE;
	} else {
		aw_dev_info(aw85xxx->dev,
			"rename flag is %d", rename_enable);
	}

	aw85xxx->rename_flag = rename_enable;
}

static void aw85xxx_parse_sync_load_dt(struct aw85xxx *aw85xxx)
{
	struct device_node *np = aw85xxx->dev->of_node;
	int32_t sync_load = 0;
	int ret = -1;

	ret = of_property_read_u32(np, "sync-load", &sync_load);
	if (ret < 0) {
		aw_dev_info(aw85xxx->dev,
			"read sync load failed,default async loading fw");
		sync_load = AW_SYNC_DISABLE;
	} else {
		aw_dev_info(aw85xxx->dev,
			"sync load is %d", sync_load);
	}

	aw85xxx->sync_load = sync_load;
}

static int aw85xxx_parse_gpio_dt(struct aw85xxx *aw85xxx)
{
	struct device_node *np = aw85xxx->dev->of_node;

	aw85xxx->reset_gpio = of_get_named_gpio(np, "reset-gpio", 0);
	if (aw85xxx->reset_gpio < 0)
		aw_dev_info(aw85xxx->dev, "no reset gpio provided, will not hw reset");
	else
		aw_dev_info(aw85xxx->dev, "reset gpio provied ok");

	aw85xxx->irq_gpio = of_get_named_gpio(np, "irq-gpio", 0);
	if (aw85xxx->irq_gpio < 0)
		aw_dev_info(aw85xxx->dev, "no irq gpio provided.");
	else
		aw_dev_info(aw85xxx->dev, "irq gpio provided ok.");

	aw85xxx->mute_gpio = of_get_named_gpio(np, "mute-gpio", 0);
	if (aw85xxx->mute_gpio < 0)
		aw_dev_info(aw85xxx->dev, "no mute gpio provided.");
	else
		aw_dev_info(aw85xxx->dev, "mute gpio provided ok.");

	aw85xxx->ext_boost_gpio = of_get_named_gpio(np, "ext-boost-gpio", 0);
	if (aw85xxx->ext_boost_gpio < 0)
		aw_dev_info(aw85xxx->dev, "no ext boost gpio provided");
	else
		aw_dev_info(aw85xxx->dev, "ext boost gpio provied ok");

	aw85xxx->i2s2_en_gpio = of_get_named_gpio(np, "i2s2-en-gpio", 0);
	if (aw85xxx->i2s2_en_gpio < 0)
		aw_dev_info(aw85xxx->dev, "no i2s2 en gpio provided");
	else
		aw_dev_info(aw85xxx->dev, "i2s2 en gpio provied ok");

	aw85xxx->i2c0_en_gpio = of_get_named_gpio(np, "i2c0-en-gpio", 0);
	if (aw85xxx->i2c0_en_gpio < 0)
		aw_dev_info(aw85xxx->dev, "no i2c0 en gpio provided");
	else
		aw_dev_info(aw85xxx->dev, "i2c0 en gpio provied ok");

	return 0;
}

static void aw85xxx_parse_monitor_capacity_dt(struct aw85xxx *aw85xxx)
{
	struct device_node *np = aw85xxx->dev->of_node;
	int32_t monitor_capacity = 0;
	int ret = -1;

	ret = of_property_read_u32(np, "monitor_capacity", &monitor_capacity);
	if (ret < 0) {
		aw_dev_info(aw85xxx->dev,
			"read monitor_capacity failed,default voltage");
		monitor_capacity = 0;
	} else {
		aw_dev_info(aw85xxx->dev,
			"monitor_capacity is %d", monitor_capacity);
	}

	aw85xxx->monitor_capacity = monitor_capacity;
}

static void aw85xxx_parse_monitor_pvdd_dt(struct aw85xxx *aw85xxx)
{
	struct device_node *np = aw85xxx->dev->of_node;
	int32_t pvdd_flag = 0;
	int ret = -1;

	ret = of_property_read_u32(np, "pvdd_flag", &pvdd_flag);
	if (ret < 0) {
		aw_dev_info(aw85xxx->dev,
			"read pvdd_flag failed,default L");
			pvdd_flag = 0;
	} else {
		aw_dev_info(aw85xxx->dev,
			"pvdd_flag is %d", pvdd_flag);
	}

	aw85xxx_pvdd_flag = pvdd_flag;
}

static int aw85xxx_parse_dt(struct aw85xxx *aw85xxx)
{
	aw85xxx_parse_force_update_dt(aw85xxx);
	aw85xxx_parse_rename_dt(aw85xxx);
	aw85xxx_parse_sync_load_dt(aw85xxx);
	aw85xxx_parse_monitor_capacity_dt(aw85xxx);
	aw85xxx_parse_monitor_pvdd_dt(aw85xxx);
	return aw85xxx_parse_gpio_dt(aw85xxx);
}

void aw_com_set_i2s2_en_reuse(int* params)
{
	g_i2s2_en_reuse = *params;
}
EXPORT_SYMBOL_GPL(aw_com_set_i2s2_en_reuse);

int aw_com_get_i2s2_en_reuse(void)
{
	return g_i2s2_en_reuse;
}
EXPORT_SYMBOL_GPL(aw_com_get_i2s2_en_reuse);

void aw85xxx_com_set_reset_reuse(int* params)
{
	g_reset_reuse = *params;
}
EXPORT_SYMBOL_GPL(aw85xxx_com_set_reset_reuse);

int aw85xxx_com_get_reset_reuse(void)
{
	return g_reset_reuse;
}
EXPORT_SYMBOL_GPL(aw85xxx_com_get_reset_reuse);

static void aw85xxx_com_set_boost_reuse(int* params)
{
	g_ext_boost_reuse = *params;
}

static int aw85xxx_com_get_boost_reuse(void)
{
	return g_ext_boost_reuse;
}

static void aw_com_set_i2c0_en_reuse(int* params)
{
	g_i2c0_en_reuse = *params;
}

static int aw_com_get_i2c0_en_reuse(void)
{
	return g_i2c0_en_reuse;
}

static int aw85xxx_gpio_request(struct aw85xxx *aw85xxx)
{
	int ret = -1;

	if (gpio_is_valid(aw85xxx->reset_gpio)) {
		if (aw85xxx_com_get_reset_reuse() != aw85xxx->reset_gpio) {
			ret = devm_gpio_request_one(aw85xxx->dev, aw85xxx->reset_gpio,
				GPIOF_OUT_INIT_LOW, "aw85xxx_rst");
			if (ret) {
				aw_dev_err(aw85xxx->dev, "rst request failed");
				return ret;
			}
			aw85xxx_com_set_reset_reuse(&aw85xxx->reset_gpio);
		}
		else
			aw_dev_err(aw85xxx->dev, "rst gpio_%d already request", aw85xxx->reset_gpio);
	}

	if (gpio_is_valid(aw85xxx->irq_gpio)) {
#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
		ret = devm_gpio_request_one(aw85xxx->dev, aw85xxx->irq_gpio,
			GPIOF_IN, "aw85xxx_int");
#else
		ret = devm_gpio_request_one(aw85xxx->dev, aw85xxx->irq_gpio,
			GPIOF_DIR_IN, "aw85xxx_int");
#endif
		if (ret) {
			aw_dev_err(aw85xxx->dev, "int request failed");
			return ret;
		}
	}

	if (gpio_is_valid(aw85xxx->mute_gpio)) {
		ret = devm_gpio_request_one(aw85xxx->dev, aw85xxx->mute_gpio,
			GPIOF_OUT_INIT_HIGH, "aw85xxx_mute");
		if (ret) {
			aw_dev_err(aw85xxx->dev, "mute request failed");
			return ret;
		}
	}

	if (gpio_is_valid(aw85xxx->ext_boost_gpio)) {
		if (aw85xxx_com_get_boost_reuse() != aw85xxx->ext_boost_gpio) {
			ret = devm_gpio_request_one(aw85xxx->dev, aw85xxx->ext_boost_gpio,
				GPIOF_OUT_INIT_LOW, "aw85xxx_ext_boost");
			if (ret) {
				aw_dev_err(aw85xxx->dev, "ext boost request failed");
				return ret;
			}
			aw85xxx_com_set_boost_reuse(&aw85xxx->ext_boost_gpio);
		}
		else
			aw_dev_err(aw85xxx->dev, "ext boost gpio_%d already request", aw85xxx->ext_boost_gpio);
		aw85xxx->highpower_valid = true;
	}

	if (gpio_is_valid(aw85xxx->i2s2_en_gpio)) {
		if (aw_com_get_i2s2_en_reuse() != aw85xxx->i2s2_en_gpio) {
			ret = devm_gpio_request_one(aw85xxx->dev, aw85xxx->i2s2_en_gpio,
				GPIOF_OUT_INIT_LOW, "aw85xxx_i2s2_en");
			if (ret) {
				aw_dev_err(aw85xxx->dev, "i2s2 en request failed");
				return ret;
			}
			aw_com_set_i2s2_en_reuse(&aw85xxx->i2s2_en_gpio);
		}
		else
			aw_dev_err(aw85xxx->dev, "i2s2 en gpio_%d already request", aw85xxx->i2s2_en_gpio);
	}

	if (gpio_is_valid(aw85xxx->i2c0_en_gpio)) {
		if (aw_com_get_i2c0_en_reuse() != aw85xxx->i2c0_en_gpio) {
			ret = devm_gpio_request_one(aw85xxx->dev, aw85xxx->i2c0_en_gpio,
				GPIOF_OUT_INIT_LOW, "aw85xxx_i2c0_en");
			if (ret) {
				aw_dev_err(aw85xxx->dev, "i2c0 en request failed");
				return ret;
			}
			aw_com_set_i2c0_en_reuse(&aw85xxx->i2c0_en_gpio);
		}
		else
			aw_dev_err(aw85xxx->dev, "i2c0 en gpio_%d already request", aw85xxx->i2c0_en_gpio);
	}

	return 0;
}

static int aw85xxx_gpio_free(struct aw85xxx *aw85xxx)
{
	int ret = 0;
	int gpio_reuse = 0;
	if (aw85xxx == NULL) {
		ret = -1;
		goto EXIT;
	}

	if (gpio_is_valid(aw85xxx->reset_gpio)) {
		if (aw85xxx_com_get_reset_reuse()) {
	#ifdef AW_KERNEL_VER_OVER_6_0_0
		gpio_free(aw85xxx->reset_gpio);
	#else
		devm_gpio_free(aw85xxx->dev, aw85xxx->reset_gpio);
	#endif
			aw85xxx_com_set_reset_reuse(&gpio_reuse);
		}
	}

	if (gpio_is_valid(aw85xxx->irq_gpio)) {
	#ifdef AW_KERNEL_VER_OVER_6_0_0
		gpio_free(aw85xxx->irq_gpio);
	#else
		devm_gpio_free(aw85xxx->dev, aw85xxx->irq_gpio);
	#endif
	}

	if (gpio_is_valid(aw85xxx->mute_gpio)) {
	#ifdef AW_KERNEL_VER_OVER_6_0_0
		gpio_free(aw85xxx->mute_gpio);
	#else
		devm_gpio_free(aw85xxx->dev, aw85xxx->mute_gpio);
	#endif
	}

	if (gpio_is_valid(aw85xxx->ext_boost_gpio)) {
		if (aw85xxx_com_get_boost_reuse()) {
#ifdef AW_KERNEL_VER_OVER_6_0_0
			gpio_free(aw85xxx->ext_boost_gpio);
#else
			devm_gpio_free(aw85xxx->dev, aw85xxx->ext_boost_gpio);
#endif
			aw85xxx_com_set_boost_reuse(&gpio_reuse);
		}
		aw85xxx->highpower_valid = false;
	}

	if (gpio_is_valid(aw85xxx->i2s2_en_gpio)) {
		if (aw_com_get_i2s2_en_reuse()) {
#ifdef AW_KERNEL_VER_OVER_6_0_0
			gpio_free(aw85xxx->i2s2_en_gpio);
#else
			devm_gpio_free(aw85xxx->dev, aw85xxx->i2s2_en_gpio);
#endif
			aw_com_set_i2s2_en_reuse(&gpio_reuse);
		}
	}

	if (gpio_is_valid(aw85xxx->i2c0_en_gpio)) {
		if (aw_com_get_i2c0_en_reuse()) {
#ifdef AW_KERNEL_VER_OVER_6_0_0
			gpio_free(aw85xxx->i2c0_en_gpio);
#else
			devm_gpio_free(aw85xxx->dev, aw85xxx->i2c0_en_gpio);
#endif
			aw_com_set_i2c0_en_reuse(&gpio_reuse);
		}
	}

EXIT:
	return ret;
}

static int aw85xxx_match_chipid(struct aw85xxx *aw85xxx)
{
	uint16_t reg_val = 0;
	int ret = -1;
	int i;

	for (i = 0; i < AW_RETRIES; i++) {
		ret = aw85xxx_reg_read(aw85xxx, AW85XXX_CHIP_ID_REG, &reg_val);
		if (ret < 0)
			continue;
		else
			break;
	}

	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "failed to read chip id, ret=%d", ret);
		return -EIO;
	}

	aw_dev_info(aw85xxx->dev,
			"read chip id: 0x%x", reg_val);

	ret = aw85xxx_init_check_chipid(aw85xxx, reg_val);
	if (ret < 0)
		return ret;

	return 0;
}

/**
 * sys group attribute: reg
 */
static ssize_t reg_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	int reg_num = aw_dev->reg_max;
	uint16_t reg_val = 0;
	ssize_t len = 0;
	int i = 0;

	for (i = 0; i <= reg_num; i++) {
		aw_dev->ops.aw_reg_read(aw_dev, i, &reg_val);
		len += snprintf(buf + len, PAGE_SIZE - len, "reg:0x%02x=0x%04x\n", i, reg_val);
	}

	return len;
}

static ssize_t reg_store(struct device *dev,
				struct device_attribute *attr, const char *buf,
				size_t count)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	unsigned int databuf[2] = { 0 };

	if (sscanf(buf, "%x %x", &databuf[0], &databuf[1]) == 2)
		aw_dev->ops.aw_reg_write(aw_dev, databuf[0], databuf[1]);

	return count;
}

static ssize_t rw_store(struct device *dev,
				struct device_attribute *attr, const char *buf,
				size_t count)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	unsigned int databuf[2] = { 0 };

	if (sscanf(buf, "%x %x", &databuf[0], &databuf[1]) == 2) {
		aw85xxx->reg_addr = (uint8_t)databuf[0];
		aw_dev->ops.aw_reg_write(aw_dev, databuf[0], databuf[1]);
	} else if (kstrtouint(buf, 16, &databuf[0]) == 0) {
		aw85xxx->reg_addr = (uint8_t)databuf[0];
	}

	return count;
}

static ssize_t rw_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	uint16_t reg_val = 0;
	ssize_t len = 0;

	aw_dev->ops.aw_reg_read(aw_dev, aw85xxx->reg_addr, &reg_val);
	len += snprintf(buf + len, PAGE_SIZE - len, "reg:0x%02x=0x%04x\n", aw85xxx->reg_addr, reg_val);

	return len;
}

static ssize_t drv_ver_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	ssize_t len = 0;

	len += snprintf(buf+len, PAGE_SIZE-len,
		"driver_ver: %s\n", AW85XXX_DRIVER_VERSION);

	return len;
}

static ssize_t dsp_rw_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	uint32_t reg_val = 0;
	ssize_t len = 0;

	aw_dev->ops.aw_dsp_read(aw_dev, aw85xxx->dsp_addr, &reg_val, AW_DSP_16_DATA);
	len += snprintf(buf + len, PAGE_SIZE - len,
			"dsp:0x%04x=0x%04x\n", aw85xxx->dsp_addr, reg_val);

	aw_dev->ops.aw_dsp_read(aw_dev, aw85xxx->dsp_addr + 1, &reg_val, AW_DSP_16_DATA);
	len += snprintf(buf + len, PAGE_SIZE - len,
			"dsp:0x%04x=0x%04x\n", aw85xxx->dsp_addr + 1, reg_val);

	return len;
}

static ssize_t dsp_rw_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t count)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	struct aw_device *aw_dev = aw85xxx->aw_pa;
	unsigned int databuf[2] = { 0 };

	aw85xxx_dev_dsp_crc_switch(aw85xxx->aw_pa, AW_DSP_CRC_BYPASS);

	if (sscanf(buf, "%x %x", &databuf[0], &databuf[1]) == 2) {
		aw85xxx->dsp_addr = (unsigned int)databuf[0];
		aw_dev->ops.aw_dsp_write(aw_dev, databuf[0], databuf[1], AW_DSP_16_DATA);
		aw_dev_dbg(aw85xxx->dev, "get param: %x %x",
			databuf[0], databuf[1]);
	} else if (kstrtouint(buf, 16, &databuf[0]) == 0) {
		aw85xxx->dsp_addr = (unsigned int)databuf[0];
		aw_dev_dbg(aw85xxx->dev, "get param: %x",
			databuf[0]);
	}
	return count;
}

static int aw85xxx_awrw_write(struct aw85xxx *aw85xxx, const char *buf, size_t count)
{
	int i = 0;
	int ret = -1;
	char *data_buf = NULL;
	int str_len = 0;
	int data_len = 0;
	int temp_data = 0;
	struct aw85xxx_i2c_packet *packet = &aw85xxx->i2c_packet;
	uint32_t dsp_addr_h = 0, dsp_addr_l = 0;
	uint32_t crc_status = AW_DSP_CRC_BYPASS;

	if (buf == NULL) {
		aw_dev_err(aw85xxx->dev, "awrw buf is NULL");
		return -EINVAL;
	}

	data_len = AWRW_DATA_BYTES * packet->reg_num;

	str_len = count - AWRW_HDR_LEN - 1;
	if ((data_len * 5 - 1) > str_len) {
		aw_dev_err(aw85xxx->dev, "data_str_len [%d], requeset len [%d]",
					str_len, (data_len * 5 - 1));
		return -EINVAL;
	}

	if (packet->reg_addr == aw85xxx->aw_pa->dsp_mem_desc.madd_reg) {
		if (sscanf(buf + AWRW_HDR_LEN + 1, "0x%02x 0x%02x", &dsp_addr_h, &dsp_addr_l) == 2) {
			packet->dsp_addr = (dsp_addr_h << 8) | dsp_addr_l;
			      packet->dsp_status = AWRW_DSP_READY;

			aw85xxx_device_params(aw85xxx->aw_pa, AW_DEV_CRC_FLAG_PARAMS,
				(void *)&crc_status, sizeof(crc_status), AW_SET_DEV_PARAMS);

			aw_dev_dbg(aw85xxx->dev, "write:reg_addr[0x%02x], dsp_base_addr:[0x%02x]",
							packet->reg_addr, packet->dsp_addr);
			return 0;
		}
		aw_dev_err(aw85xxx->dev, "get reg 0x%x data failed", packet->reg_addr);
		return -EINVAL;

	}

	mutex_lock(&aw85xxx->i2c_lock);
	if (packet->reg_addr == aw85xxx->aw_pa->dsp_mem_desc.mdat_reg) {
		if (packet->dsp_status != AWRW_DSP_READY) {
			aw_dev_err(aw85xxx->dev, "please write reg[0x40] first");
			ret = -EINVAL;
			goto exit;
		}
		aw85xxx_i2c_write(aw85xxx, aw85xxx->aw_pa->dsp_mem_desc.madd_reg, packet->dsp_addr);
		packet->dsp_status = AWRW_DSP_ST_NONE;
	}

	aw_dev_info(aw85xxx->dev, "write:reg_addr[0x%02x], reg_num[%d]",
			packet->reg_addr, packet->reg_num);

	data_buf = devm_kzalloc(aw85xxx->dev, data_len, GFP_KERNEL);
	if (data_buf == NULL) {
		ret = -ENOMEM;
		goto exit;
	}

	for (i = 0; i < data_len; i++) {
		ret = sscanf(buf + AWRW_HDR_LEN + 1 + i * 5, "0x%02x", &temp_data);
		if (ret <= 0) {
			aw_pr_err("sscanf buf failed");
			return -EINVAL;
		}
		data_buf[i] = temp_data;

	}

	ret = aw85xxx_i2c_writes(aw85xxx, packet->reg_addr, data_buf, data_len);
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "write failed");
		devm_kfree(aw85xxx->dev, data_buf);
		data_buf = NULL;
		goto exit;
	}

	devm_kfree(aw85xxx->dev, data_buf);
	data_buf = NULL;
	aw_dev_info(aw85xxx->dev, "write success");
exit:
	mutex_unlock(&aw85xxx->i2c_lock);
	return ret;
}

static int aw85xxx_awrw_data_check(struct aw85xxx *aw85xxx, int *data)
{
	if ((data[AWRW_HDR_ADDR_BYTES] != AWRW_ADDR_BYTES) ||
			(data[AWRW_HDR_DATA_BYTES] != AWRW_DATA_BYTES)) {
		aw_dev_err(aw85xxx->dev, "addr_bytes [%d] or data_bytes [%d] unsupport",
				data[AWRW_HDR_ADDR_BYTES], data[AWRW_HDR_DATA_BYTES]);
		return -EINVAL;
	}

	return 0;
}

/* flag addr_bytes data_bytes reg_num reg_addr*/
static int aw85xxx_awrw_parse_buf(struct aw85xxx *aw85xxx, const char *buf, size_t count)
{
	int data[AWRW_HDR_MAX] = { 0 };
	struct aw85xxx_i2c_packet *packet = &aw85xxx->i2c_packet;
	int ret = -1;

	if (sscanf(buf, "0x%02x 0x%02x 0x%02x 0x%02x 0x%02x",
		&data[AWRW_HDR_WR_FLAG], &data[AWRW_HDR_ADDR_BYTES], &data[AWRW_HDR_DATA_BYTES],
		&data[AWRW_HDR_REG_NUM], &data[AWRW_HDR_REG_ADDR]) == 5) {

		ret = aw85xxx_awrw_data_check(aw85xxx, data);
		if (ret < 0)
			return ret;

		packet->reg_addr = data[AWRW_HDR_REG_ADDR];
		packet->reg_num = data[AWRW_HDR_REG_NUM];

		if (data[AWRW_HDR_WR_FLAG] == AWRW_FLAG_WRITE) {
			return aw85xxx_awrw_write(aw85xxx, buf, count);
		} else if (data[AWRW_HDR_WR_FLAG] == AWRW_FLAG_READ) {
			packet->i2c_status = AWRW_I2C_ST_READ;
			aw_dev_info(aw85xxx->dev, "read_cmd:reg_addr[0x%02x], reg_num[%d]",
					packet->reg_addr, packet->reg_num);

		} else {
			aw_dev_err(aw85xxx->dev, "please check str format, unsupport flag %d", data[AWRW_HDR_WR_FLAG]);
			return -EINVAL;
		}
	} else {
		aw_dev_err(aw85xxx->dev, "can not parse string");
		return -EINVAL;
	}

	return 0;
}

static ssize_t awrw_store(struct device *dev,
	struct device_attribute *attr, const char *buf, size_t count)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	int ret = -1;

	if (count < AWRW_HDR_LEN) {
		aw_dev_err(dev, "data count too smaller, please check write format");
		aw_dev_err(dev, "string %s", buf);
		return -EINVAL;
	}

	ret = aw85xxx_awrw_parse_buf(aw85xxx, buf, count);
	if (ret)
		return -EINVAL;

	return count;
}

static ssize_t awrw_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	struct aw85xxx_i2c_packet *packet = &aw85xxx->i2c_packet;
	int data_len, len = 0;
	int ret = -1;
	int i = 0;
	char *reg_data = NULL;

	if (packet->i2c_status != AWRW_I2C_ST_READ) {
		aw_dev_err(aw85xxx->dev, "please write read cmd first");
		return -EINVAL;
	}

	mutex_lock(&aw85xxx->i2c_lock);
	if (packet->reg_addr == aw85xxx->aw_pa->dsp_mem_desc.mdat_reg) {
		if (packet->dsp_status != AWRW_DSP_READY) {
			aw_dev_err(aw85xxx->dev, "please write reg[0x40] first");
			mutex_unlock(&aw85xxx->i2c_lock);
			return -EINVAL;
		}
		ret = aw85xxx_i2c_write(aw85xxx, aw85xxx->aw_pa->dsp_mem_desc.madd_reg, packet->dsp_addr);
		if (ret < 0) {
			mutex_unlock(&aw85xxx->i2c_lock);
			return ret;
		}
		packet->dsp_status = AWRW_DSP_ST_NONE;
	}

	data_len = AWRW_DATA_BYTES * packet->reg_num;
	reg_data = devm_kzalloc(dev, data_len, GFP_KERNEL);
	if (reg_data == NULL) {
		aw_dev_err(aw85xxx->dev, "memory alloc failed");
		ret = -EINVAL;
		goto exit;
	}

	ret = aw85xxx_i2c_reads(aw85xxx, packet->reg_addr, (char *)reg_data, data_len);
	if (ret < 0) {
		ret = -EFAULT;
		goto exit;
	}

	aw_dev_info(aw85xxx->dev, "reg_addr 0x%02x, reg_num %d",
			packet->reg_addr, packet->reg_num);

	for (i = 0; i < data_len; i++) {
		len += snprintf(buf + len, PAGE_SIZE - len,
			"0x%02x,", reg_data[i]);

	}
	ret = len;

exit:
	if (reg_data) {
		devm_kfree(dev, reg_data);
		reg_data = NULL;
	}
	mutex_unlock(&aw85xxx->i2c_lock);
	packet->i2c_status = AWRW_I2C_ST_NONE;
	return ret;
}

static ssize_t dbg_prof_store(struct device *dev,
	struct device_attribute *attr, const char *buf, size_t count)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	int32_t databuf = 0;

	if (kstrtoint(buf, 10, &databuf) == 0) {
		if (databuf)
			aw85xxx->dbg_en_prof = true;
		else
			aw85xxx->dbg_en_prof = false;
	}
	aw_dev_info(aw85xxx->dev, "en_prof %d  Done", databuf);

	return count;
}

static ssize_t dbg_prof_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	ssize_t len = 0;

	len += snprintf(buf+len, PAGE_SIZE-len,
		" %d\n", aw85xxx->dbg_en_prof);

	return len;
}

static ssize_t force_update_en_store(struct device *dev,
	struct device_attribute *attr, const char *buf, size_t count)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	int32_t databuf = 0;

	if (kstrtoint(buf, 10, &databuf) == 0) {
		if (databuf)
			aw85xxx->force_update = true;
		else
			aw85xxx->force_update = false;
	}
	aw_dev_info(aw85xxx->dev, "en_prof %d  Done", databuf);

	return count;
}

static ssize_t force_update_en_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	ssize_t len = 0;

	len += snprintf(buf+len, PAGE_SIZE-len,
		" %d\n", aw85xxx->force_update);

	return len;
}

static ssize_t start_type_store(struct device *dev,
	struct device_attribute *attr, const char *buf, size_t count)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	int32_t databuf = 0;

	if (kstrtoint(buf, 10, &databuf) == 0) {
		if (databuf)
			aw85xxx->start_type = AW_ASYNC_START;
		else
			aw85xxx->start_type = AW_SYNC_START;
	}
	aw_dev_info(aw85xxx->dev, "en_prof %d  Done", databuf);

	return count;
}

static ssize_t start_type_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	ssize_t len = 0;

	len += snprintf(buf+len, PAGE_SIZE-len,
		" %d\n", aw85xxx->start_type);

	return len;
}

static ssize_t i2c_log_en_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	ssize_t len = 0;

	len += snprintf(buf + len, PAGE_SIZE - len, "i2c_log_en: %d\n",
		aw85xxx->i2c_log_en);

	return len;
}

static ssize_t i2c_log_en_store(struct device *dev,
	struct device_attribute *attr, const char *buf, size_t count)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	uint32_t log_en = 0;

	if (kstrtouint(buf, 10, &log_en) == 0)
		aw85xxx->i2c_log_en = log_en;

	aw_dev_info(aw85xxx->dev, "set i2c_log_en: %d",
		aw85xxx->i2c_log_en);

	return count;
}

static ssize_t dsp_show(struct device *dev,
	struct device_attribute *attr, char *buf)
{
	struct aw85xxx *aw85xxx = dev_get_drvdata(dev);
	ssize_t len = 0;

	if (!aw85xxx_dev_dsp_en_status(aw85xxx->aw_pa)) {
		len += snprintf((char *)(buf + len), PAGE_SIZE - len,
				"%s: dsp bypass\n", __func__);
	} else {
		len += snprintf((char *)(buf + len), PAGE_SIZE - len,
				"%s: dsp working\n", __func__);

		/* get pa status */
		if (!aw85xxx_dev_st_check(aw85xxx->aw_pa)) {
			len += snprintf((char *)(buf + len),
					PAGE_SIZE - len,
					"%s: PA status abnormal\n",
					__func__);
			aw_dev_err(aw85xxx->dev, "PA status abnormal, dsp show failed");
			return len;
		}

		len += snprintf(buf + len, PAGE_SIZE - len,
				"dsp firmware and config info is displayed in the kernel log\n");

		aw85xxx_dev_dsp_mem_dump(aw85xxx->aw_pa);
	}

	return len;
}

static DEVICE_ATTR_RW(reg);
static DEVICE_ATTR_RW(rw);
static DEVICE_ATTR_RO(drv_ver);
static DEVICE_ATTR_RW(dsp_rw);
static DEVICE_ATTR_RW(awrw);
static DEVICE_ATTR_RW(dbg_prof);
static DEVICE_ATTR_RW(start_type);
static DEVICE_ATTR_RW(force_update_en);
static DEVICE_ATTR_RW(i2c_log_en);
static DEVICE_ATTR_RO(dsp);

static struct attribute *aw85xxx_attributes[] = {
	&dev_attr_reg.attr,
	&dev_attr_rw.attr,
	&dev_attr_drv_ver.attr,
	&dev_attr_dsp_rw.attr,
	&dev_attr_awrw.attr,
	&dev_attr_dbg_prof.attr,
	&dev_attr_start_type.attr,
	&dev_attr_force_update_en.attr,
	&dev_attr_i2c_log_en.attr,
	&dev_attr_dsp.attr,
	NULL
};

static struct attribute_group aw85xxx_attribute_group = {
	.attrs = aw85xxx_attributes
};

int aw85xxx_i2c_probe(struct i2c_client *i2c)
{
	struct aw85xxx *aw85xxx = NULL;
	int ret = 0;

	aw_pr_info("aw85xxx driver version %s", AW85XXX_DRIVER_VERSION);

	if (!i2c_check_functionality(i2c->adapter, I2C_FUNC_I2C)) {
		aw_dev_err(&i2c->dev, "check_functionality failed");
		return -EIO;
	}

	aw85xxx = aw85xxx_malloc_init(i2c);
	if (!aw85xxx) {
		aw_dev_err(aw85xxx->dev, "malloc aw85xxx failed");
		return -ENOMEM;
	}
	i2c_set_clientdata(i2c, aw85xxx);

	ret = aw85xxx_parse_dt(aw85xxx);
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "parse dts failed");
		return ret;
	}

	/* get gpio resource */
	ret = aw85xxx_gpio_request(aw85xxx);
	if (ret)
		return ret;
	
	aw85xxx_i2c0_en_power(aw85xxx, true);

	aw85xxx_i2s2_en_power(aw85xxx, true);

	aw85xxx_vdd_power(aw85xxx);

	/* ext boost power on */
	aw85xxx_ext_boost_power(aw85xxx, true);

	/* hardware reset */
	aw85xxx_hw_reset(aw85xxx);

	aw85xxx->regmap = devm_regmap_init_i2c(i2c, &aw85xxx_remap_config);
	if (IS_ERR(aw85xxx->regmap)) {
		ret = PTR_ERR(aw85xxx->regmap);
		aw_dev_err(aw85xxx->dev, "Failed to init regmap: %d\n", ret);
		goto EXIT;
	}

	/* get chip id */
	ret = aw85xxx_match_chipid(aw85xxx);
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "aw85xxx_match_chipid failed ret=%d", ret);
		goto EXIT;
	}

	/* aw pa init */
	ret = aw85xxx_init(aw85xxx);
	if (ret < 0)
		goto EXIT;

	ret = aw85xxx_dev_probe(aw85xxx->aw_pa);
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "device_probe failed");
		goto EXIT;
	}

	ret = aw85xxx_interrupt_init(aw85xxx);
	if (ret < 0)
		goto EXIT;

	ret = aw85xxx_componet_codec_register(aw85xxx);
	if (ret) {
		aw_dev_err(aw85xxx->dev, "codec register failed");
		goto EXIT;
	}

	ret = sysfs_create_group(&i2c->dev.kobj, &aw85xxx_attribute_group);
	if (ret < 0) {
		aw_dev_err(aw85xxx->dev, "error creating sysfs attr files");
		aw_componet_codec_ops.unregister_codec(&i2c->dev);
		goto EXIT;
	}

	dev_set_drvdata(aw85xxx->dev, aw85xxx);

	/* add device to total list */
	mutex_lock(&g_aw85xxx_lock);
	g_aw85xxx_dev_cnt++;
	aw85xxx_dev_add_list(aw85xxx->aw_pa);
	mutex_unlock(&g_aw85xxx_lock);

	aw_dev_info(&i2c->dev, "dev_cnt %d probe completed successfully", g_aw85xxx_dev_cnt);
EXIT:
	if (ret < 0) {
		aw85xxx_gpio_free(aw85xxx);
		regulator_bulk_disable(ARRAY_SIZE(aw85xxx_supplies), aw85xxx_supplies);
        }
	return ret;
}
EXPORT_SYMBOL_GPL(aw85xxx_i2c_probe);

void aw85xxx_i2c_remove(struct i2c_client *i2c)
{
	struct aw85xxx *aw85xxx = i2c_get_clientdata(i2c);

	if (aw85xxx == NULL) {
		return;
	}

	aw_dev_info(aw85xxx->dev, "enter");

	aw85xxx_gpio_free(aw85xxx);

	sysfs_remove_group(&aw85xxx->dev->kobj,
			&aw85xxx_attribute_group);

	regulator_bulk_disable(ARRAY_SIZE(aw85xxx_supplies), aw85xxx_supplies);

	/* free device resource */
	aw85xxx_dev_remove(aw85xxx->aw_pa);

	aw_componet_codec_ops.unregister_codec(&i2c->dev);

	mutex_lock(&g_aw85xxx_lock);
	g_aw85xxx_dev_cnt--;
	if (g_aw85xxx_dev_cnt == 0) {
		if (g_awinic_cfg != NULL) {
			vfree(g_awinic_cfg);
			g_awinic_cfg = NULL;
		}
	}
	mutex_unlock(&g_aw85xxx_lock);
}
EXPORT_SYMBOL_GPL(aw85xxx_i2c_remove);

#if 0
static const struct i2c_device_id aw85xxx_i2c_id[] = {
	{ AW85XXX_I2C_NAME, 0 },
	{}
};

MODULE_DEVICE_TABLE(i2c, aw85xxx_i2c_id);

static const struct of_device_id aw85xxx_dt_match[] = {
	{.compatible = "awinic,aw85xxx_smartpa"},
	{},
};

static struct i2c_driver aw85xxx_i2c_driver = {
	.driver = {
		.name = AW85XXX_I2C_NAME,
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(aw85xxx_dt_match),
	},
	.probe = aw85xxx_i2c_probe,
	.remove = aw85xxx_i2c_remove,
	.id_table = aw85xxx_i2c_id,
};

static int __init aw85xxx_i2c_init(void)
{
	int ret = -1;

	aw_pr_info("aw85xxx driver version %s", AW85XXX_DRIVER_VERSION);

	ret = i2c_add_driver(&aw85xxx_i2c_driver);
	if (ret)
		aw_pr_err("fail to add aw85xxx device into i2c");

	return ret;
}

static void __exit aw85xxx_i2c_exit(void)
{
	i2c_del_driver(&aw85xxx_i2c_driver);
}
#endif
MODULE_DESCRIPTION("ASoC AW85XXX Smart PA Driver");
MODULE_LICENSE("GPL v2");
