// SPDX-License-Identifier: GPL-2.0
/*
 * ADV4101 I2C configuration
 *
 * Copyright (c) 2025 Analog Devices Inc.
 */

#include <linux/completion.h>
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/errno.h>
#include <linux/i2c.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/string.h>
#include <linux/units.h>
#include <linux/gpio.h>
#include <linux/mutex.h>
#include <linux/pm.h>
#include <soc/xring/sensorhub/ipc/shub_ipc_drv.h>
#include <dt-bindings/xring/platform-specific/sh_ipc_resource.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_sh_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_protocol_sh.h>
#include "adv4101_reset_api.h"
#include "et5907mv-regulator.h"
#include "mqs_event.h"

/* ========= Omnibus Top page ========= */
#define ADV4101_REG_DEV_CFG_2			0x0005
#define ADV4101_REG_DEV_CFG_3			0x0006
#define ADV4101_REG_DEV_CFG_4			0x0007
#define ADV4101_REG_DEV_STAT1			0x0014
#define ADV4101_REG_BOOT_STRAP_STAT1	0x001C
#define ADV4101_REG_BOOT_STRAP_STAT2	0x001D
#define ADV4101_REG_OSC_CAL_STATUS		0x0028
#define ADV4101_REG_ENT_P0GPIO_CNT0		0x0030
#define ADV4101_REG_ENT_P0GPIO_CNT1		0x0031
#define ADV4101_REG_ENT_P1_CNT0			0x0032
#define ADV4101_REG_ENT_P1_CNT1			0x0033
#define ADV4101_REG_FUNC_CTRL1			0x003E
#define ADV4101_REG_FUNC_CTRL2			0x003F

#define ADV4101_REG_INTR_STATUS0		0x0050
#define ADV4101_REG_INTR_STATUS1		0x0051
#define ADV4101_REG_INTR_STATUS2		0x0052
#define ADV4101_REG_INTR_MASK0			0x0058
#define ADV4101_REG_INTR_MASK1			0x0059
#define ADV4101_REG_INTR_MASK2			0x005A
#define ADV4101_REG_INTR_MASK6			0x005E
#define ADV4101_REG_INTR_MASK7			0x005F
#define ADV4101_REG_OSC_CAL_4M_STATUS	0x0068

/* ========= PHY/PLL page ========= */
#define ADV4101_REG_PLL_GEN_CTRL2		0x0091
#define ADV4101_REG_PLL_CFG_0			0x0093
#define ADV4101_REG_PHY_GEN_CTRL1		0x0082
#define ADV4101_REG_PHY_GEN_CTRL2		0x0083
#define ADV4101_REG_PHY_GEN_CTRL5		0x008B
#define ADV4101_REG_PHY_GEN_CTRL6		0x008C

/* ========= I2S page ========= */
#define ADV4101_REG_I2S_CTRL1			0x00E0
#define ADV4101_REG_I2S_CTRL2			0x00E1
#define ADV4101_REG_I2S_CTRL3			0x00E2

/* ========= GPIO OD groups ========= */
#define ADV4101_REG_GPIO_BITS_FOR_OD_P0	0x00F0
#define ADV4101_REG_GPIO_BITS_FOR_OD_P1	0x00F1
#define ADV4101_REG_GPIO_BITS_FOR_OD_P2	0x00F2
#define ADV4101_REG_GPIO_BITS_BY_FRAME_P2	0x00F5
#define ADV4101_REG_LL_GPIO_BITS_FOR_OD_P0	0x00F6
#define ADV4101_REG_LL_GPIO_BITS_FOR_OD_P1	0x00F7
#define ADV4101_REG_LL_GPIO_BITS_FOR_OD_P2	0x00F8
#define ADV4101_REG_POWER_FSM_STATUS1	0x00FD
#define ADV4101_REG_POWER_FSM_STATUS3	0x00FF

#define ADV4101_REG_GPIO_BITS_FOR_OD_D0	0x0100
#define ADV4101_REG_GPIO_BITS_FOR_OD_D1	0x0101
#define ADV4101_REG_GPIO_BITS_FOR_OD_D2	0x0102
#define ADV4101_REG_LL_GPIO_BITS_FOR_OD_D0	0x0103
#define ADV4101_REG_LL_GPIO_BITS_FOR_OD_D1	0x0104
#define ADV4101_REG_LL_GPIO_BITS_FOR_OD_D2	0x0105

/* ========= Packetizer Registers ========= */
#define ADV4101_REG_EN_INTR				0x0334

/* ========= Pinmux FMUX sets ========= */
#define ADV4101_REG_FMUX_SET(n)			(0x1000 + (n)) /* n: 0..37+ */
#define ADV4101_REG_FMUX_SET20			0x1014
#define ADV4101_REG_FMUX_SET23			0x1017

#define ADV4101_REG_PULL_ENABLE4		0x1292
#define ADV4101_REG_PULL_ENABLE5		0x1293
#define ADV4101_REG_PULL_ENABLE6		0x1294

/* ========= OD PMSK ========= */
#define ADV4101_REG_OD_PMSK(off)		(0x135E + (off)) /* 0x135E .. 0x167D */

/* ========= I2C page ========= */
#define ADV4101_REG_I2C_CFG_REG1		0x0407
#define ADV4101_REG_LI2C_SLV_ADDR		0x0409
#define ADV4101_REG_RI2C_SLV_ADDR		0x040D
#define ADV4101_REG_I2C_STATUS_REG0(n)	(0x0411 + (n))    /* n: 0..6 */
#define ADV4101_REG_I2C_MST_TIMEOUT_THRSH0(n)	(0x041F + (n)) /* n: 0..6 */
#define ADV4101_REG_I2C_INTR_MASK_REG0(n)	(0x045F + (n))    /* n: 0..6 */
#define ADV4101_REG_I2C_DATA_RATE0_L(n)		(0x0426 + (n))    /* n: 0..6 */
#define ADV4101_REG_I2C_DATA_RATE1_L(n)		(0x0466 + (n))    /* n: 0..6 */
#define ADV4101_REG_I2C_DATA_RATE2_L(n)		(0x0474 + (n))    /* n: 0..6 */

/* ========= Clock/reset page ========= */
#define ADV4101_REG_LINKCLKDIV				0x0A00
#define ADV4101_REG_LINKCLKSEL				0x0A04
#define ADV4101_REG_LI2CCLKDIV				0x0A08
#define ADV4101_REG_P2_I2C_SYSCLK_DIV(n)	(0x0A0C + 4 * (n))
#define ADV4101_REG_SPICLK					0x0A2C
#define ADV4101_REG_I2SCLK					0x0A34
#define ADV4101_REG_SOFTRESETREG			0x0A38
#define ADV4101_REG_I2CSPIPLLCLK			0x0A60
#define ADV4101_REG_CHIP_SW_RST				0x0A64
#define ADV4101_REG_SOFTRESETREG2			0x0A68
#define ADV4101_REG_SPICLK2					0x0A6C
#define ADV4101_REG_SPICLK3					0x0A70

/* ========= SPI instance pages ========= */
#define ADV4101_REG_SPI_CFG_3(i)			((i) ? 0x0704 : 0x0604)
#define ADV4101_REG_SPI_CFG_2(i)			((i) ? 0x070C : 0x060C)
#define ADV4101_REG_SPI_CFG_1(i)			((i) ? 0x070A : 0x060A)
#define ADV4101_REG_SPI_STAT(i)				((i) ? 0x070E : 0x060E)
#define ADV4101_REG_SPI_MASK(i)				((i) ? 0x0716 : 0x0616)

/* ========= GPIO OD enable/dir block ========= */
#define ADV4101_REG_OD_EN(n)				(0x1301 + (n))    /* n: 0..8 */
#define ADV4101_REG_OD_DIR(n)				(0x130A + (n))    /* n: 0..2 */

/* ========= Common values (avoid magic) ========= */
#define ADV4101_MASK_ALL_8BIT				0xFF
#define ADV4101_MASK_ALL_12BIT				0x0FFF

/* FMUX helpers used in tuning sequence */
#define ADV4101_FMUX20_CLR_MASK				GENMASK(5, 3)     /* 0x38 */
#define ADV4101_FMUX23_CLR_MASK				GENMASK(2, 0)     /* 0x07 */
#define ADV4101_OSC_CAL_LOCKED_MASK			BIT(6)

/* default I2C addresses */
#define DEFAULT_LOCAL_I2C_ADDR		0x23
#define DEFAULT_REMOTE_I2C_ADDR		0x20

#define P2_INITIAL_CLK_HZ			19200000
#define I2C_INTERFACE_COUNT			7
#define SPI_INTERFACE_COUNT			2

#define ADV4101_RESUME_DBG			1

struct adv4101_config {
	struct {
		bool enable;
		u32 frequency;
		bool bit_stretch;
		bool early_ack;
		bool read_prefetch;
		u32 prefetch_length;
	} i2c[7];

	struct {
		bool enable;
		u32 cs_frequencies[4];
	} spi[2];

	bool audio_enable;
	u32 pinmux_options[51];
	u32 gpio_config[51];
	u32 gpio_enable[51];
	u32 local_i2c_addr;
	u32 remote_i2c_addr;
	u32 link_frequency;
	u32 p2_link_clk_hz;
	u32 p0_link_clk_hz;
	u8  p2_link_clk_mult;
	u8 audio_mode;
	u32 p1_p2_i2c_sys_clk_hz;
	u32 p1_i2c_clk_hz;
	u32 p2_i2c_clk_hz;
};

struct adv4101_data {
	struct i2c_client *local;
	struct i2c_client *remote;
	struct device *dev;
	struct adv4101_config config;
	struct mutex xfer_lock;
	struct completion link_rcvry_comp;
	unsigned long hw_reset_val;
	struct class *adv4101_class;
	struct device *adv4101_class_dev;
	/* IPC work for deferred execution in bottom half */
	struct workqueue_struct *ipc_wq;
	struct work_struct ipc_work;
	int ipc_cmd;
	/* Full reset work for deferred execution */
	struct workqueue_struct *reset_wq;
	struct work_struct reset_work;
#ifdef ADV4101_RESUME_DBG
	struct work_struct resume_work;
#endif
};

static const int k_spi_lut[][3] = {
	{5 * MEGA, 17, 16},	/* 0–<5 MHz */
	{10 * MEGA, 22, 21}, /* 5–<10 MHz */
	{15 * MEGA, 28, 25}, /* 10–<15 MHz */
	{19 * MEGA, 30, 30}, /* 15–<=20 MHz */
};

static bool adv4101_use_i2s = false;
static struct adv4101_data *data;
static struct gpio_desc *reset_gpio;
static int hw_reset_count = 0;
module_param(hw_reset_count, int, 0644);

static int (*g_tp_spi_enable_cb)(bool enable);
static DEFINE_SPINLOCK(g_tp_spi_enable_cb_lock);
static void adv4101_ipc_work_handler(struct work_struct *work);
static void adv4101_send_ipc_async(struct adv4101_data *data, int cmd);
static void adv4101_full_reset_work_handler(struct work_struct *work);
#ifdef ADV4101_RESUME_DBG
static void adv4101_resume_work_handler(struct work_struct *work);
#endif

void adv4101_register_tp_spi_enable_cb(int (*cb)(bool enable))
{
	unsigned long flags;

	spin_lock_irqsave(&g_tp_spi_enable_cb_lock, flags);
	g_tp_spi_enable_cb = cb;
	spin_unlock_irqrestore(&g_tp_spi_enable_cb_lock, flags);
}
EXPORT_SYMBOL(adv4101_register_tp_spi_enable_cb);

static inline void adv4101_tp_spi_enable(bool enable)
{
	int (*cb)(bool enable);
	unsigned long flags;

	spin_lock_irqsave(&g_tp_spi_enable_cb_lock, flags);
	cb = g_tp_spi_enable_cb;
	spin_unlock_irqrestore(&g_tp_spi_enable_cb_lock, flags);

	if (cb)
		cb(enable);
}

static irqreturn_t adv4101_irq_handler(int irq, void *dev_id);
static irqreturn_t adv4101_irq_thread(int irq, void *dev_id);
static void adv4101_hardware_reset(struct device *dev);

extern int business_charger_aggregatedIC_reset_notify(bool enable);
extern char *get_hw_version(void);

static int adv4101_i2c_write(struct i2c_client *client, u16 reg_addr, u32 data, size_t len)
{
	u8 buf[6];
	int ret, i = 0;
	u32 tmp;

	if (!len || len > BIT(2))
		return -EINVAL;

	buf[0] = (u8)(reg_addr >> 8);	/* MSB of the address */
	buf[1] = (u8)reg_addr;			/* LSB of the address */
	tmp = data;

	for (i = 0; i < len; i++) {
		buf[2 + i] = (u8)(tmp & 0xFF);
		tmp >>= 8;
	}

	ret = i2c_master_send(client, buf, len + 2);
	if (ret < 0) {
		dev_err(&client->dev, "%s: write failed: %d\n", __func__, ret);
		return ret;
	}

	if (ret != len + 2) {
		dev_err(&client->dev, "%s: short write (%d/%zu)\n", __func__, ret, len + 2);
		return -EIO;
	}

	dev_dbg(&client->dev, "%s: slave_addr(0x%x) reg_addr(0x%x) data(0x%x)\n", __func__,
		client->addr, reg_addr, data);

	return 0;
}

static int adv4101_i2c_read(struct i2c_client *client, u16 reg_addr, u8 *data, size_t len)
{
	u8 buf[2];
	int ret;

	if (!len || len > BIT(2))
		return -EINVAL;

	buf[0] = (u8)(reg_addr >> 8);	/* MSB of the address */
	buf[1] = (u8)reg_addr;			/* LSB of the address */

	ret = i2c_master_send(client, buf, 2);
	if (ret < 0) {
		dev_err(&client->dev, "%s: Failed to write register address: 0x%x\n", __func__,
			reg_addr);
		return ret;
	}
	if (ret != 2) {
		dev_err(&client->dev, "%s: short write (%d/2)\n", __func__, ret);
		return -EIO;
	}

	ret = i2c_master_recv(client, data, len); /* read the data (len bytes) */
	if (ret < 0) {
		dev_err(&client->dev, "%s: Failed to read data: %d\n", __func__, ret);
		return ret;
	}
	if (ret != len) {
		dev_err(&client->dev, "%s: short read (%d/%zu)\n", __func__, ret, len);
		return -EIO;
	}

	dev_dbg(&client->dev, "%s: slave_addr(0x%x) reg_addr(0x%x) data(0x%x)\n", __func__,
		client->addr, reg_addr, data[0]);

	return 0;
}

static int adv4101_parse_dt_i2c_interfaces(struct device *dev, struct adv4101_config *config)
{
	struct device_node *child;
	char node_name[20];
	int i, ret;

	for (i = 0; i < 7; i++) {
		snprintf(node_name, sizeof(node_name), "adi,i2c-tunnel-%d", i);
		child = of_get_child_by_name(dev->of_node, node_name);
		if (!child) {
			config->i2c[i].enable = false; /* node absent, disabled */
			continue;
		}

		config->i2c[i].enable = true; /* node present, enabled */

		ret = of_property_read_u32(child, "adi,frequency", &config->i2c[i].frequency);
		if (ret)
			config->i2c[i].frequency = 400 * KILO; /* default 400kHz */

		config->i2c[i].bit_stretch = of_property_read_bool(child, "adi,bit-stretch");
		config->i2c[i].early_ack = of_property_read_bool(child, "adi,early-ack");
		config->i2c[i].read_prefetch = of_property_read_bool(child, "adi,read-prefetch");

		ret = of_property_read_u32(child, "adi,prefetch-length",
					   &config->i2c[i].prefetch_length);
		if (ret)
			config->i2c[i].prefetch_length = 0;

		of_node_put(child);
	}

	return 0;
}

static int adv4101_parse_dt_spi_interfaces(struct device *dev, struct adv4101_config *config)
{
	struct device_node *child;
	char node_name[20];
	int i, ret;

	for (i = 0; i < 2; i++) {
		snprintf(node_name, sizeof(node_name), "adi,spi-tunnel-%d", i);
		child = of_get_child_by_name(dev->of_node, node_name);
		if (!child) {
			config->spi[i].enable = false; /* node absent, disabled */
			continue;
		}

		config->spi[i].enable = true; /* node present, enabled */

		ret = of_property_read_u32_array(child, "adi,cs-frequencies",
						 config->spi[i].cs_frequencies, 4);
		if (ret) {
			/* default: all CS disabled */
			memset(config->spi[i].cs_frequencies, 0,
			       sizeof(config->spi[i].cs_frequencies));
		}

		of_node_put(child);
	}

	return 0;
}

static int of_adv4101_dt(struct adv4101_data *data, struct device *dev)
{
	struct device_node *np = dev->of_node;
	struct adv4101_config *config = &data->config;
	int ret;

	if (!np)
		return -EINVAL;

	/* parse pinmux options */
	ret = of_property_read_u32_array(np, "adi,pinmux-options", config->pinmux_options, 51);
	if (ret) {
		/* by default all pins are in 0 configuration */
		memset(config->pinmux_options, 0, sizeof(config->pinmux_options));
	}

	/* parse basic properties */
	ret = of_property_read_u32(np, "adi,local-i2c-addr", &config->local_i2c_addr);
	if (ret)
		config->local_i2c_addr = DEFAULT_LOCAL_I2C_ADDR; /* default */

	ret = of_property_read_u32(np, "adi,remote-i2c-addr", &config->remote_i2c_addr);
	if (ret)
		config->remote_i2c_addr = DEFAULT_REMOTE_I2C_ADDR; /* default */

	ret = of_property_read_u32(np, "adi,link-frequency", &config->link_frequency);
	if (ret)
		config->link_frequency = 115 * MEGA + 200 * KILO; /* default 115.2MHz */

	ret = of_property_read_u32(np, "adi,p2-link-clk-hz", &config->p2_link_clk_hz);
	if (ret)
		config->p2_link_clk_hz = 115 * MEGA + 200 * KILO; /* default 115.2MHz */

	ret = of_property_read_u32(np, "adi,p0-link-clk-hz", &config->p0_link_clk_hz);
	if (ret)
		config->p0_link_clk_hz = 4 * MEGA; /* default 4MHz */

	ret = of_property_read_u8(np, "adi,p2-link-clk-mult", &config->p2_link_clk_mult);
	if (ret)
		config->p2_link_clk_mult = 6; /* default 19.2MHz * 6 */

	ret = of_property_read_u32(np, "adi,p1-p2-i2c-sys-clk-hz", &config->p1_p2_i2c_sys_clk_hz);
	if (ret)
		config->p1_p2_i2c_sys_clk_hz = 9 * MEGA + 600 * KILO; /* default 9.6MHz */

	ret = of_property_read_u32(np, "adi,p1-i2c-clk-hz", &config->p1_i2c_clk_hz);
	if (ret)
		config->p1_i2c_clk_hz = 10 * MEGA; /* default 10MHz */

	ret = of_property_read_u32(np, "adi,p2-i2c-clk-hz", &config->p2_i2c_clk_hz);
	if (ret)
		config->p2_i2c_clk_hz = 10 * MEGA; /* default 10MHz */

	config->audio_enable = of_property_read_bool(np, "adi,audio-enable");

	ret = of_property_read_u8(np, "adi,audio-mode", &config->audio_mode);
	if (ret)
		config->audio_mode = 0; /* default Biderectional I2S */

	/* parse GPIO configuration */
	ret = of_property_read_u32_array(np, "adi,gpio-direction", config->gpio_config, 51);
	if (ret) {
		/* set default GPIO configuration (all as local input, remote output) */
		memset(config->gpio_config, 0, sizeof(config->gpio_config));
	}
	/* parse GPIO enable */
	ret = of_property_read_u32_array(np, "adi,gpio-enable", config->gpio_enable, 51);
	if (ret) {
		/* by default all gpios are enabled */
		memset(config->gpio_enable, 1, sizeof(config->gpio_enable));
	}

	/* parse interface configurations */
	ret = adv4101_parse_dt_i2c_interfaces(dev, config);
	if (ret)
		return ret;

	ret = adv4101_parse_dt_spi_interfaces(dev, config);
	if (ret)
		return ret;

	return 0;
}

static int adv4101_parse_set_pinmux(struct i2c_client *client, struct adv4101_data *data)
{
	int ret, mux_reg = ADV4101_REG_FMUX_SET(0);

	/* apply pinmux configuration in pairs */
	for (int j = 0; j < 50; j += 2, mux_reg++) {
		int set_val;

		set_val =
		    (data->config.pinmux_options[j + 1] << 3) | data->config.pinmux_options[j];
		ret = adv4101_i2c_write(client, mux_reg, set_val, 1);
		if (ret)
			return ret;
	}

	/* handle the last pin (index 50) separately */
	ret =
	    adv4101_i2c_write(client, ADV4101_REG_FMUX_SET(25), data->config.pinmux_options[50], 1);
	if (ret)
		return ret;

	return 0;
}

static int adv4101_enable_gpio(struct i2c_client *client, int gpio_reg, struct adv4101_data *data)
{
	int i, j, ret, en_gpio = 0;

	for (j = 0; j < 6; j++) {
		int val = 0;

		for (i = 7; i >= 0; i--)
			val |= (int)(data->config.gpio_enable[i + j * 8]) << i;
		ret = adv4101_i2c_write(client, gpio_reg, val, 1);
		if (ret)
			return ret;
		gpio_reg++;
	}
	en_gpio |= (int)(data->config.gpio_enable[50]) << 2 |
		   (int)(data->config.gpio_enable[49]) << 1 | (int)(data->config.gpio_enable[48]);
	ret = adv4101_i2c_write(client, ADV4101_REG_OD_EN(6), en_gpio, 1); /* last 3 GPIO */
	if (ret)
		return ret;
	return 0;
}

static int adv4101_set_gpio_dir(struct i2c_client *client, int gpio_reg,
				struct adv4101_data *data)
{
	int i, j, cnt = 0, ret, dir_gpio = 0;

	for (j = 0; j < 6; j++) {
		int val = 0;

		for (i = 7; i >= 0; i--) {
			if (data->config.gpio_enable[i + j * 8]) {
				cnt++;
				val |= data->config.gpio_config[i + j * 8] << i;
			}
		}
		if (cnt > 0) {
			ret = adv4101_i2c_write(client, gpio_reg, val, 1);
			if (ret)
				return ret;
		}
		gpio_reg++;
		cnt = 0;
	}
	for (i = 0; i < 3; i++) {
		if (data->config.gpio_enable[48 + i])
			dir_gpio |= (int)(data->config.gpio_config[48 + i]) << i;
	}
	ret = adv4101_i2c_write(client, ADV4101_REG_OD_DIR(6), dir_gpio, 1); /* last 3 GPIO */
	if (ret)
		return ret;
	return 0;
}

static int adv4101_config_i2c_freq(struct i2c_client *client, int i2c_reg, int clk_val,
				   struct adv4101_data *data)
{
	int i, set_val = 0, ret;

	if (!client)
		return -EINVAL;
	if (clk_val <= 0)
		return -EINVAL;

	for (i = 0; i < 7; i++) {
		if (data->config.i2c[i].enable && data->config.i2c[i].frequency != 400 * KILO) {
			if (data->config.i2c[i].frequency <= 0)
				return -EINVAL;
			set_val = (clk_val / (data->config.i2c[i].frequency * 5)) - 1;
			ret = adv4101_i2c_write(client, i2c_reg, set_val, 1);
			if (ret)
				return ret;
		}
		i2c_reg++;
	}
	return 0;
}
#if 0
static int adv4101_find_max_spi_freq_hz(const int freq_hz[4])
{
	int max_hz = -1;

	for (int i = 0; i < 4; ++i) {
		const int f = freq_hz[i];

		if (f > 0 && f > max_hz)
			max_hz = f;
	}
	return max_hz;
}

static u8 adv4101_get_dummy_byte_cnt(u32 *cs_frequencies, u32 p2_link_clk_hz)
{
	int max_spi_hz = adv4101_find_max_spi_freq_hz(cs_frequencies);

	if (max_spi_hz < 0)
		return 0;

	if (p2_link_clk_hz == 19 * MEGA + 200 * KILO)
		return 33;
	if (p2_link_clk_hz < (19 * MEGA + 200 * KILO) * 5)
		return 28;
	/* determine column: 1 for 96 MHz, 2 for 115.2 MHz */
	int col = (p2_link_clk_hz == 115 * MEGA + 200 * KILO) ? 2 : 1;

	/* find band */
	size_t rows = ARRAY_SIZE(k_spi_lut);

	for (size_t i = 0; i < rows; ++i) {
		if (max_spi_hz <= k_spi_lut[i][0])
			return k_spi_lut[i][col];
	}

	/* optional clamp above 20 MHz */
	return k_spi_lut[rows - 1][col];
}
#endif
static int adv4101_config_spi_freq(struct i2c_client *client, int spi_reg,
				   unsigned int spi0_cs_freq, unsigned int spi1_cs_freq,
				   unsigned int link_freq)
{
	int set_val = 0;

	if (!client)
		return -EINVAL;

	if (link_freq == 0)
		return -EINVAL;

	if (spi0_cs_freq > 0) {
		if (spi0_cs_freq > link_freq)
			return -EINVAL;
		set_val = ((link_freq / spi0_cs_freq) - 1);
	}

	if (spi1_cs_freq > 0) {
		if (spi1_cs_freq > link_freq)
			return -EINVAL;
		set_val |= ((link_freq / spi1_cs_freq) - 1) << 8;
	}

	return adv4101_i2c_write(client, spi_reg, set_val, 2);
}

static int adv4101_p2_link_clk_cfg(struct adv4101_data *data)
{
	int lnk_clk_div, i, ret;
	u8 pll_cfg;

	/* use the configured pll clk multiplier to program the link clk divider */
	if (data->config.p2_link_clk_mult < 3)
		pll_cfg = 6;
	else if (data->config.p2_link_clk_mult < 6)
		pll_cfg = data->config.p2_link_clk_mult * 2;
	else
		pll_cfg = data->config.p2_link_clk_mult;

	lnk_clk_div = ((data->config.p0_link_clk_hz == 4 * MEGA) ? 0 : 1) << 24 |
		      ((pll_cfg * P2_INITIAL_CLK_HZ) / data->config.p2_link_clk_hz - 1) << 8;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_LINKCLKDIV, lnk_clk_div, 4);

	if (ret)
		return ret;

	for (i = 0; i < I2C_INTERFACE_COUNT; i++) {
		if (data->config.i2c[i].enable == 1) {
			u32 val;

			val = data->config.p2_link_clk_hz / data->config.p1_p2_i2c_sys_clk_hz;
			val = (val - 1) << 16;
			ret = adv4101_i2c_write(data->remote,
						ADV4101_REG_P2_I2C_SYSCLK_DIV(i), val, 3);
			if (ret)
				return ret;
		}
	}
	if (data->config.spi[0].cs_frequencies[0] > 0 ||
	    data->config.spi[1].cs_frequencies[0] > 0) {
		ret = adv4101_config_spi_freq(data->remote, ADV4101_REG_SPICLK,
					      data->config.spi[0].cs_frequencies[0],
					      data->config.spi[1].cs_frequencies[0],
					      data->config.p2_link_clk_hz);

		if (ret)
			return ret;
	}
	for (i = 1; i < 4; i++) {
		if (data->config.spi[0].cs_frequencies[i] > 0 ||
		    data->config.spi[1].cs_frequencies[i] > 0) {
			ret = adv4101_config_spi_freq(data->remote,
						      (ADV4101_REG_SPICLK2 + 4 * (i - 1)),
						      data->config.spi[0].cs_frequencies[i],
						      data->config.spi[1].cs_frequencies[i],
						      data->config.p2_link_clk_hz);
			if (ret)
				return ret;
		}
	}
	return 0;
}

static int adv4101_hw_init(struct adv4101_data *data)
{
	int ret, i = 0;
	u8 reg_data[4], spi_en = 0, i2c_en = 0, pll_cfg;
	u32 reg_val = 0;
	u8 dummy_byte_cnt_spi0 = 45, dummy_byte_cnt_spi1 = 45, temp_val_1, temp_val_2;
	u8 os_cal_10m, os_cal_4m;

	/* calculate SPI enable bits */
	if (data->config.spi[0].enable)
		spi_en |= BIT(0);
	if (data->config.spi[1].enable)
		spi_en |= BIT(1);

	/* calculate I2C, I2S enable bits */
	for (i = 6; i >= 0; i--)
		i2c_en |= (data->config.i2c[i].enable << i);

	i2c_en |= data->config.audio_enable << 7;

	/* ring_pll_config */
	pll_cfg = (data->config.p2_link_clk_mult < 4) ? 6 : data->config.p2_link_clk_mult;
	if (data->config.p2_link_clk_mult == 4)
		pll_cfg = 8;

	/* initialize local device */
	ret = adv4101_i2c_write(data->local, ADV4101_REG_LI2C_SLV_ADDR,
				BIT(7) | data->config.local_i2c_addr, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_RI2C_SLV_ADDR,
				BIT(7) | data->config.remote_i2c_addr, 1);
	if (ret)
		return ret;

	/* initialize remote device */
	ret = adv4101_i2c_write(data->remote, ADV4101_REG_LI2C_SLV_ADDR,
				BIT(7) | data->config.remote_i2c_addr, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_STATUS0, ADV4101_MASK_ALL_8BIT, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_FUNC_CTRL1, i2c_en, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_FUNC_CTRL2, spi_en, 1);
	if (ret)
		return ret;

	/* configure local device registers */
	ret = adv4101_i2c_write(data->local, ADV4101_REG_PLL_CFG_0, pll_cfg, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_ENT_P0GPIO_CNT0, 0xFA, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_ENT_P0GPIO_CNT1, 0x07, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_ENT_P1_CNT0, 0xFA, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_ENT_P1_CNT1, 0x07, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, 0x012A, ADV4101_MASK_ALL_8BIT, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_DEV_CFG_2, 0x04, 1);
	if (ret)
		return ret;
	ret = adv4101_i2c_write(data->local, ADV4101_REG_DEV_CFG_3, 0x04, 1);
	if (ret)
		return ret;

	ret = adv4101_p2_link_clk_cfg(data);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_EN_INTR, GENMASK(4, 3), 4);
	if (ret)
		return ret;

	for (int r = 0; r <= 6; r++) {
		ret = adv4101_i2c_write(data->local, ADV4101_REG_I2C_MST_TIMEOUT_THRSH0(r),
					ADV4101_MASK_ALL_8BIT, 1);
		if (ret)
			return ret;
	}

	ret = adv4101_parse_set_pinmux(data->local, data);
	if (ret) {
		dev_err(&data->local->dev, "Failed to configure local pinmux: %d\n", ret);
		return ret;
	}

	ret = adv4101_i2c_write(data->local, ADV4101_REG_GPIO_BITS_FOR_OD_P0,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_GPIO_BITS_FOR_OD_D0,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_LL_GPIO_BITS_FOR_OD_P0, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_LL_GPIO_BITS_FOR_OD_D0, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_GPIO_BITS_FOR_OD_P1,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_GPIO_BITS_FOR_OD_D1,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_LL_GPIO_BITS_FOR_OD_P1, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_LL_GPIO_BITS_FOR_OD_D1, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_GPIO_BITS_FOR_OD_P2,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_GPIO_BITS_FOR_OD_D2,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_LL_GPIO_BITS_FOR_OD_P2, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_LL_GPIO_BITS_FOR_OD_D2, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x00), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x09), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x12), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x1B), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x24), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x2D), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x36), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x3F), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x49), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x52), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x5B), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x64), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x91), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x9A), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0xA3), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0xAC), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0xB6), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0xE3), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0xEC), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0xF5), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x0FE), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x107), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x110), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x119), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x123), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x13E), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x147), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x150), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x159), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x162), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x16B), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x1BC), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x1C6), 0x00, 1);
	if (ret)
		return ret;

	/* final set */
	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x00), BIT(0), 1); /* 0x135E */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x09), BIT(1), 1); /* 0x1367 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x12), BIT(2), 1); /* 0x1370 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x1B), BIT(3), 1); /* 0x1379 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x24), BIT(4), 1); /* 0x1382 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x2D), BIT(5), 1); /* 0x138B */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x36), BIT(6), 1); /* 0x1394 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x3F), BIT(7), 1); /* 0x139D */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x49), BIT(0), 1); /* 0x13A7 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0xB5), BIT(1), 1); /* 0x1413 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x121), BIT(2), 1); /* 0x147F */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x12A), BIT(3), 1); /* 0x1488 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x133), BIT(4), 1); /* 0x1491 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x13C), BIT(5), 1); /* 0x149A */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x145), BIT(6), 1); /* 0x14A3 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x14E), BIT(7), 1); /* 0x14AC */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x158), BIT(0), 1); /* 0x14B6 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x161), BIT(1), 1); /* 0x14BF */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x16A), BIT(2), 1); /* 0x14C8 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x1A9), BIT(3), 1); /* 0x1507 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x1B2), BIT(4), 1); /* 0x1510 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x1BB), BIT(5), 1); /* 0x1519 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_OD_PMSK(0x1C4), BIT(6), 1); /* 0x1522 */
	if (ret)
		return ret;

	ret = adv4101_enable_gpio(data->local, ADV4101_REG_OD_EN(0), data);
	if (ret)
		return ret;
	ret = adv4101_set_gpio_dir(data->local, ADV4101_REG_OD_DIR(0), data);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_I2S_CTRL3, data->config.audio_mode, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_FUNC_CTRL1, i2c_en,
				1); /* I2C and I2S enable register */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_FUNC_CTRL2, spi_en, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_EN_INTR, GENMASK(4, 3),
				4); /* enable crc intr */
	if (ret)
		return ret;

	for (int r = 0; r <= 6; r++) {
		ret = adv4101_i2c_write(data->remote, ADV4101_REG_I2C_MST_TIMEOUT_THRSH0(r),
					ADV4101_MASK_ALL_8BIT, 1);
		if (ret)
			return ret;
	}

	/* I2C Clk frequency in P0 Mode */
	ret = adv4101_config_i2c_freq(data->remote, ADV4101_REG_I2C_DATA_RATE0_L(0),
				data->config.p0_link_clk_hz, data);
	if (ret)
		return ret;
	/* I2C Clk frequency in P1 Mode */
	ret = adv4101_config_i2c_freq(data->remote, ADV4101_REG_I2C_DATA_RATE1_L(0),
				data->config.p1_i2c_clk_hz, data);
	if (ret)
		return ret;
	/* I2C Clk frequency in P2 Mode */
	ret = adv4101_config_i2c_freq(data->remote, ADV4101_REG_I2C_DATA_RATE2_L(0),
				data->config.p2_i2c_clk_hz, data);
	if (ret)
		return ret;
	ret = adv4101_parse_set_pinmux(data->remote, data);
	if (ret) {
		dev_err(&data->remote->dev, "Failed to configure remote pinmux: %d\n", ret);
		return ret;
	}

	/* GPIO OD configuration for REMOTE */
	ret = adv4101_i2c_write(data->remote, ADV4101_REG_GPIO_BITS_FOR_OD_P0,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_GPIO_BITS_FOR_OD_D0,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_LL_GPIO_BITS_FOR_OD_P0, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_LL_GPIO_BITS_FOR_OD_D0, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_GPIO_BITS_FOR_OD_P1,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_GPIO_BITS_FOR_OD_D1,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_LL_GPIO_BITS_FOR_OD_P1, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_LL_GPIO_BITS_FOR_OD_D1, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_GPIO_BITS_FOR_OD_P2,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_GPIO_BITS_FOR_OD_D2,
				BIT(4) | GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_LL_GPIO_BITS_FOR_OD_P2, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_LL_GPIO_BITS_FOR_OD_D2, 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x00), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x09), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x12), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x1B), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x24), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x2D), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x36), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x3F), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x49), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x52), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x5B), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x64), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x91), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x9A), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0xA3), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0xAC), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0xB6), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0xE3), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0xEC), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0xF5), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x0FE), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x107), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x110), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x119), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x123), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x13E), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x147), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x150), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x159), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x162), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x16B), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x1BC), 0x00, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x1C6), 0x00, 1);
	if (ret)
		return ret;

	/* enable specific OD_PMSK bits */
	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x00), BIT(0), 1); /* 0x135E */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x09), BIT(1), 1); /* 0x1367 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x12), BIT(2), 1); /* 0x1370 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x1B), BIT(3), 1); /* 0x1379 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x24), BIT(4), 1); /* 0x1382 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x2D), BIT(5), 1); /* 0x138B */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x36), BIT(6), 1); /* 0x1394 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x3F), BIT(7), 1); /* 0x139D */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x49), BIT(0), 1); /* 0x13A7 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0xB5), BIT(1), 1); /* 0x1413 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x121), BIT(2), 1); /* 0x147F */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x12A), BIT(3), 1); /* 0x1488 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x133), BIT(4), 1); /* 0x1491 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x13C), BIT(5), 1); /* 0x149A */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x145), BIT(6), 1); /* 0x14A3 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x14E), BIT(7), 1); /* 0x14AC */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x158), BIT(0), 1); /* 0x14B6 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x161), BIT(1), 1); /* 0x14BF */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x16a), BIT(2), 1); /* 0x14C8 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x1A9), BIT(3), 1); /* 0x1507 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x1B2), BIT(4), 1); /* 0x1510 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x1BB), BIT(5), 1); /* 0x1519 */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_OD_PMSK(0x1C4), BIT(6), 1); /* 0x1522 */
	if (ret)
		return ret;

	ret = adv4101_enable_gpio(data->remote, 0x1301, data);
	if (ret)
		return ret;
	ret = adv4101_set_gpio_dir(data->remote, 0x130a, data);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_I2S_CTRL3, data->config.audio_mode, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_I2S_CTRL1, 0x5D, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_I2S_CTRL2, 0x15, 1);
	if (ret)
		return ret;

	/* enable Interrupts */

	/* enable Link errors (only on local) */
	ret = adv4101_i2c_write(data->remote, ADV4101_REG_GPIO_BITS_BY_FRAME_P2, 0x0E, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_DEV_CFG_4, BIT(4), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_I2C_CFG_REG1, GENMASK(2, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_I2S_CTRL1, 0x5D, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_I2S_CTRL2, 0x15, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_GPIO_BITS_BY_FRAME_P2, 0x0E, 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_MASK0, 0xF8, 1);
	if (ret)
		return ret;

	if (adv4101_use_i2s) {
		ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_MASK1, 0x87, 1);
		if (ret)
			return ret;
		ret = adv4101_i2c_write(data->remote, ADV4101_REG_INTR_MASK1, 0x3, 1);
		if (ret)
			return ret;
	} else {
		ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_MASK1, 0x84, 1);
		if (ret)
			return ret;
	}

	ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_MASK2, GENMASK(1, 0), 1);
	if (ret)
		return ret;

	/* enable I2C interrupts */
	reg_val = 0;
	for (i = 0; i < I2C_INTERFACE_COUNT; i++) {
		if (data->config.i2c[i].enable)
			reg_val |= (1 << i);
	}
	/* local ADV4101 Interrupts */
	ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_MASK7, reg_val, 1);
	if (ret)
		return ret;
	/* remote ADV4101 Interrupts */
	ret = adv4101_i2c_write(data->remote, ADV4101_REG_INTR_MASK7, reg_val, 1);
	if (ret)
		return ret;

	/* enable SPI interrupts */
	for (i = 0; i < SPI_INTERFACE_COUNT; i++) {
		reg_val = 0;
		if (data->config.spi[i].enable) {
			ret =
			    adv4101_i2c_read(data->local, ADV4101_REG_INTR_MASK6, &reg_data[0], 1);
			if (ret)
				return ret;

			ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_MASK6,
						(reg_data[0] | (BIT(0) << i)), 1);
			if (ret)
				return ret;

			ret =
			    adv4101_i2c_read(data->remote, ADV4101_REG_INTR_MASK6, &reg_data[0], 1);
			if (ret)
				return ret;

			ret = adv4101_i2c_write(data->remote, ADV4101_REG_INTR_MASK6,
						(reg_data[0] | (BIT(0) << i)), 1);
			if (ret)
				return ret;

			reg_val = 0x0B95;
		}

		ret = adv4101_i2c_write(data->local, ADV4101_REG_SPI_MASK(i), reg_val, 2);
		if (ret)
			return ret;

		ret = adv4101_i2c_write(data->remote, ADV4101_REG_SPI_MASK(i), reg_val, 2);
		if (ret)
			return ret;
	}

	ret = adv4101_i2c_write(data->local, ADV4101_REG_PULL_ENABLE4, GENMASK(2, 1), 1);
	if (ret)
		return ret;
	ret = adv4101_i2c_write(data->local, ADV4101_REG_PULL_ENABLE5, BIT(7), 1);
	if (ret)
		return ret;
	ret = adv4101_i2c_write(data->local, ADV4101_REG_PULL_ENABLE6, BIT(0), 1);
	if (ret)
		return ret;
	ret = adv4101_i2c_write(data->remote, ADV4101_REG_PULL_ENABLE4, GENMASK(2, 1), 1);
	if (ret)
		return ret;
	ret = adv4101_i2c_write(data->remote, ADV4101_REG_PULL_ENABLE5, BIT(7), 1);
	if (ret)
		return ret;
	ret = adv4101_i2c_write(data->remote, ADV4101_REG_PULL_ENABLE6, BIT(0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_read(data->local, ADV4101_REG_FMUX_SET20, &reg_data[0], 1);
	if (ret)
		return ret;
	temp_val_1 = reg_data[0];

	ret = adv4101_i2c_write(data->local, ADV4101_REG_FMUX_SET20,
				(reg_data[0] & ~ADV4101_FMUX20_CLR_MASK) | BIT(4), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_read(data->local, ADV4101_REG_FMUX_SET23, &reg_data[0], 1);
	if (ret)
		return ret;
	temp_val_2 = reg_data[0];

	ret = adv4101_i2c_write(data->local, ADV4101_REG_FMUX_SET23,
				(reg_data[0] & ~ADV4101_FMUX23_CLR_MASK) | BIT(1), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_I2C_CFG_REG1, GENMASK(1, 0), 1);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_FMUX_SET20, temp_val_1, 1);
	if (ret)
		return ret;
	ret = adv4101_i2c_write(data->local, ADV4101_REG_FMUX_SET23, temp_val_2, 1);
	if (ret)
		return ret;
#if 0
	if (data->config.spi[0].enable)
		dummy_byte_cnt_spi0 = adv4101_get_dummy_byte_cnt(data->config.spi[0].cs_frequencies,
								 data->config.p2_link_clk_hz);
	if (data->config.spi[1].enable)
		dummy_byte_cnt_spi1 = adv4101_get_dummy_byte_cnt(data->config.spi[1].cs_frequencies,
								 data->config.p2_link_clk_hz);
#endif
	ret = adv4101_i2c_write(data->local, ADV4101_REG_SPI_CFG_2(0),
				((dummy_byte_cnt_spi0 << 8) | ADV4101_MASK_ALL_8BIT), 2);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_SPI_CFG_2(1),
				((dummy_byte_cnt_spi1 << 8) | ADV4101_MASK_ALL_8BIT), 2);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_SPI_CFG_3(0), 0x3F04, 2);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->local, ADV4101_REG_SPI_CFG_3(1), 0x3F04, 2);
	if (ret)
		return ret;

	/* remote configuration */
	ret = adv4101_i2c_write(data->remote, ADV4101_REG_SPI_CFG_2(0),
				((dummy_byte_cnt_spi0 << 8) | ADV4101_MASK_ALL_8BIT),
				2); /* dummy byte */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_SPI_CFG_2(1),
				((dummy_byte_cnt_spi1 << 8) | ADV4101_MASK_ALL_8BIT),
				2); /* dummy byte */
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_SPI_CFG_3(0), 0x3F04, 2);
	if (ret)
		return ret;

	ret = adv4101_i2c_write(data->remote, ADV4101_REG_SPI_CFG_3(1), 0x3F04, 2);
	if (ret)
		return ret;

	/* status reg logs */
	ret = adv4101_i2c_read(data->local, ADV4101_REG_DEV_STAT1, reg_data, 1);
	if (ret)
		return ret;

	if (!(reg_data[0] & BIT(1))) {
		dev_err(data->dev, "Link not active (status=0x%02x)\n", reg_data[0]);
		return -ETIMEDOUT;
	}

	dev_info(data->dev, "Link is ACTIVE\n");

	if ((reg_data[0] & BIT(3))) {
		dev_info(data->dev, "Device Configuration Done\n");
		if (adv4101_use_i2s) {
			/* Soft reset for I2S */
			ret = adv4101_i2c_write(data->local, ADV4101_REG_SOFTRESETREG + 2, 0x08, 1);
			if (ret)
				return ret;
			ret = adv4101_i2c_write(data->remote, ADV4101_REG_SOFTRESETREG + 2, 0x08, 1);
			if (ret)
				return ret;
		}
	}

	if (((reg_data[0] & GENMASK(6, 5)) >> 5) == BIT(0))
		dev_info(data->dev, "P0 Power Mode\n");
	if (((reg_data[0] & GENMASK(6, 5)) >> 5) == BIT(1))
		dev_info(data->dev, "P1 Power Mode\n");
	if (((reg_data[0] & GENMASK(6, 5)) >> 5) == GENMASK(1, 0))
		dev_info(data->dev, "P2 Power Mode\n");

	ret = adv4101_i2c_read(data->local, ADV4101_REG_BOOT_STRAP_STAT1, &reg_data[0], 1);
	if (ret)
		return ret;
	dev_info(data->dev, "Local - OSC_CLK_SEL Boot Strap Status: 0x%x\n",
		 (unsigned int)(reg_data[0] & BIT(0)));
	dev_info(data->dev, "Local - SYS_CLK_AON Boot Strap Status: 0x%x\n",
		 (unsigned int)((reg_data[0] >> 1) & BIT(0)));

	ret = adv4101_i2c_read(data->local, ADV4101_REG_BOOT_STRAP_STAT2, &reg_data[0], 1);
	if (ret)
		return ret;
	dev_info(data->dev, "Local - PINMUX_CONFIG Boot Strap Status: 0x%x\n",
		 (unsigned int)((reg_data[0] >> 2) & BIT(0)));

	/* status reg logs */
	ret = adv4101_i2c_read(data->remote, ADV4101_REG_BOOT_STRAP_STAT1, &reg_data[0], 1);
	if (ret)
		return ret;
	dev_info(data->dev, "Remote - OSC_CLK_SEL Boot Strap Status: 0x%x\n",
		 (unsigned int)(reg_data[0] & BIT(0)));
	dev_info(data->dev, "Remote - SYS_CLK_AON Boot Strap Status: 0x%x\n",
		 (unsigned int)((reg_data[0] >> 1) & BIT(0)));

	ret = adv4101_i2c_read(data->remote, ADV4101_REG_BOOT_STRAP_STAT2, &reg_data[0], 1);
	if (ret)
		return ret;
	dev_info(data->dev, "Remote - PINMUX_CONFIG Boot Strap Status: 0x%x\n",
		 (unsigned int)((reg_data[0] >> 2) & BIT(0)));

	ret = adv4101_i2c_read(data->local, ADV4101_REG_OSC_CAL_STATUS, &reg_data[0], 1);
	if (ret)
		return ret;
	os_cal_10m = reg_data[0];

	ret = adv4101_i2c_read(data->local, ADV4101_REG_OSC_CAL_4M_STATUS, &reg_data[0], 1);
	if (ret)
		return ret;
	os_cal_4m = reg_data[0];

	if (!(os_cal_10m & ADV4101_OSC_CAL_LOCKED_MASK) &&
	    !(os_cal_4m & ADV4101_OSC_CAL_LOCKED_MASK)) {
		dev_err(data->dev, "OSC_CAL not locked. 10M : 0x%x, 4M : 0x%x\n", os_cal_10m,
			os_cal_4m);
		return -ETIMEDOUT;
	}

	return 0;
}

static ssize_t hw_reset_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	return sprintf(buf, "%d\n", hw_reset_count);
}
static ssize_t hw_reset_store(struct device *dev, struct device_attribute *attr,
			      const char *buf, size_t count)
{
	unsigned long val;
	int ret;
	struct adv4101_data *data = dev_get_drvdata(dev);
	ret = kstrtoul(buf, 10, &val);
	if (ret)
		return ret;
	data->hw_reset_val = val;
	if (val == 1) {
		adv4101_send_ipc_async(data, 0x11);
		adv4101_hardware_reset(data->dev);
		msleep(100);
		adv4101_irq_thread(0, data);
		adv4101_send_ipc_async(data, 0x12);
		dev_err(data->dev, "ADV4101 hw reset + irq thread triggered via sysfs\n");
	} else if (val == 2) {
		adv4101_irq_thread(0, data);
		dev_err(data->dev, "ADV4101 irq thread triggered via sysfs\n");
	}
	return count;
}
static DEVICE_ATTR_RW(hw_reset);

/* ========= SPI1 reset (core logic) ========= */
/*
 * adv4101_spi1_reset - Triggers a soft reset of SPI1 on local ADV4101.
 * Returns 0 on success, negative errno on failure.
 */
int adv4101_spi1_reset(void)
{
	int ret;

	if (!data || !data->local || !data->dev) {
		pr_err("adv4101: SPI1 reset: device not initialized\n");
		return -ENODEV;
	}

	if (!mutex_trylock(&data->xfer_lock)) {
		dev_info(data->dev, "SPI1 reset: skipped, xfer_lock held\n");
		return -EBUSY;
	}

	dev_info(data->dev, "SPI1 reset requested\n");

	/* Assert SPI1 reset: set bit 2 of 0x0A39 (SOFTRESETREG+1) */
	ret = adv4101_i2c_write(data->local, ADV4101_REG_SOFTRESETREG + 1, BIT(2), 1);
	if (ret) {
		dev_err(data->dev, "SPI1 reset: failed to assert local reset: %d\n", ret);
		goto exit;
	}

	/* Bit auto-clears; wait for reset to complete */
	usleep_range(1000, 2000);

	/* Explicit de-assert */
	ret = adv4101_i2c_write(data->local, ADV4101_REG_SOFTRESETREG + 1, 0x00, 1);
	if (ret) {
		dev_err(data->dev, "SPI1 reset: failed to de-assert local reset: %d\n", ret);
		goto exit;
	}

exit:
	mutex_unlock(&data->xfer_lock);
	return ret;
}
EXPORT_SYMBOL(adv4101_spi1_reset);

/* ========= Full reset (work handler) ========= */
static void adv4101_full_reset_work_handler(struct work_struct *work)
{
	struct adv4101_data *data = container_of(work, struct adv4101_data, reset_work);

	dev_info(data->dev, "full reset: starting irq_thread re-init\n");

	adv4101_irq_thread(0, data);

	dev_info(data->dev, "full reset: irq_thread re-init completed\n");
}

/* ========= Full reset (core logic) ========= */
/*
 * adv4101_full_reset - Queues a full reset of ADV4101 by running irq_thread
 *                      asynchronously via workqueue.
 * Returns 0 on success, negative errno on failure.
 */
int adv4101_full_reset(void)
{
	if (!data || !data->local || !data->dev) {
		pr_err("adv4101: full reset: device not initialized\n");
		return -ENODEV;
	}

	dev_info(data->dev, "full reset: queued\n");

	if (!queue_work(data->reset_wq, &data->reset_work)) {
		dev_err(data->dev, "full reset: already pending\n");
		return -EALREADY;
	}

	return 0;
}
EXPORT_SYMBOL(adv4101_full_reset);

/* ========= P2->P0/1 entry delay constants ========= */
#define ADV4101_P2_ENTRY_CNT0_SHORT	0xFA
#define ADV4101_P2_ENTRY_CNT1_SHORT	0x07
#define ADV4101_P2_ENTRY_CNT0_LONG	0xF4
#define ADV4101_P2_ENTRY_CNT1_LONG	0x95

/* ========= P2->P0/1 entry delay (core logic) ========= */
/*
 * adv4101_p2_entry_delay - Controls P2->P0/P1 entry delay for TP SPI operation.
 * @use_long: true for long delay (40ms), false for short delay (2ms).
 *
 * Modifies registers 0x0030/0x0031 (ENT_P0GPIO_CNT0/1) and
 * 0x0032/0x0033 (ENT_P1_CNT0/1) on the local device.
 * Returns 0 on success, negative errno on failure.
 */
int adv4101_p2_entry_delay(bool use_long)
{
	u8 cnt0, cnt1;
	int ret;

	if (!data || !data->local || !data->dev) {
		pr_err("adv4101: P2 entry delay: device not initialized\n");
		return -ENODEV;
	}

	if (!mutex_trylock(&data->xfer_lock)) {
		dev_info(data->dev, "P2 entry delay: skipped, xfer_lock held\n");
		return -EBUSY;
	}

	if (use_long) {
		cnt0 = ADV4101_P2_ENTRY_CNT0_LONG;
		cnt1 = ADV4101_P2_ENTRY_CNT1_LONG;
		dev_info(data->dev, "P2 entry delay: setting to long (40ms)\n");
	} else {
		cnt0 = ADV4101_P2_ENTRY_CNT0_SHORT;
		cnt1 = ADV4101_P2_ENTRY_CNT1_SHORT;
		dev_info(data->dev, "P2 entry delay: setting to short (2ms)\n");
	}

	ret = adv4101_i2c_write(data->local, ADV4101_REG_ENT_P0GPIO_CNT0, cnt0, 1);
	if (ret)
		goto err;
	ret = adv4101_i2c_write(data->local, ADV4101_REG_ENT_P0GPIO_CNT1, cnt1, 1);
	if (ret)
		goto err;
	ret = adv4101_i2c_write(data->local, ADV4101_REG_ENT_P1_CNT0, cnt0, 1);
	if (ret)
		goto err;
	ret = adv4101_i2c_write(data->local, ADV4101_REG_ENT_P1_CNT1, cnt1, 1);
	if (ret)
		goto err;
	mutex_unlock(&data->xfer_lock);
	return 0;

err:
	dev_err(data->dev, "P2 entry delay: register write failed: %d\n", ret);
	mutex_unlock(&data->xfer_lock);
	return ret;
}
EXPORT_SYMBOL(adv4101_p2_entry_delay);

static int adv4101_probe(struct i2c_client *client)
{
	struct i2c_adapter *adapter = client->adapter;
	int ret;
	char hwVersion[64] = {0};

	dev_err(&client->dev, "Probing ADV4101 device\n");

	strscpy(hwVersion, get_hw_version(), sizeof(hwVersion));

	if ((strcmp(hwVersion, "6.1.2") == 0) || (strcmp(hwVersion, "6.2.0") == 0) ||
			(strcmp(hwVersion, "6.9.0") == 0)) {
		dev_info(&client->dev, "ADV4101 get HW version: %s", hwVersion);
		adv4101_use_i2s = false;
	} else if ((strcmp(hwVersion, "6.0.0") == 0) || (strcmp(hwVersion, "6.0.1") == 0) ||
			(strcmp(hwVersion, "6.1.0") == 0) || (strcmp(hwVersion, "6.1.1") == 0)) {
		dev_info(&client->dev, "ADV4101 get HW version: %s", hwVersion);
		adv4101_use_i2s = true;
	} else {
		dev_info(&client->dev, "ADV4101 get HW version: %s", hwVersion);
		adv4101_use_i2s = false;
	}

	data = devm_kzalloc(&client->dev, sizeof(*data), GFP_KERNEL);
	if (!data)
		return -ENOMEM;

	data->dev = &client->dev;
	data->local = client;
	i2c_set_clientdata(client, data);
	mutex_init(&data->xfer_lock);
	init_completion(&data->link_rcvry_comp); /* create one-shot token */

	INIT_WORK(&data->ipc_work, adv4101_ipc_work_handler);
	INIT_WORK(&data->reset_work, adv4101_full_reset_work_handler);
#ifdef ADV4101_RESUME_DBG
	INIT_WORK(&data->resume_work, adv4101_resume_work_handler);
#endif
	/* create high priority workqueue for IPC */
	data->ipc_wq = alloc_workqueue("adv4101_ipc_wq",
					 WQ_HIGHPRI | WQ_MEM_RECLAIM, 0);
	if (!data->ipc_wq) {
		dev_err(&client->dev, "Failed to create IPC workqueue\n");
		ret = -ENOMEM;
		goto err_ipc_wq;
	}
	/* create dedicated workqueue for full reset */
	data->reset_wq = alloc_workqueue("adv4101_reset_wq",
					  WQ_HIGHPRI | WQ_MEM_RECLAIM, 0);
	if (!data->reset_wq) {
		dev_err(&client->dev, "Failed to create reset workqueue\n");
		ret = -ENOMEM;
		goto err_reset_wq;
	}
	/* parse device tree configuration first */
	ret = of_adv4101_dt(data, &client->dev);
	if (ret) {
		dev_err(&client->dev, "Failed to parse device tree: %d\n", ret);
		goto err_destroy_workqueue;
	}

	/* create secondary client - remote ADV4101 */
	data->remote = i2c_new_dummy_device(adapter, data->config.remote_i2c_addr);
	if (IS_ERR(data->remote)) {
		dev_err(&client->dev,
			"Failed to create dummy client for remote device at address 0x%x\n",
			data->config.remote_i2c_addr);
		ret = PTR_ERR(data->remote);
		goto err_destroy_workqueue;
	}
	strscpy(data->remote->name, "adv4101_remote", I2C_NAME_SIZE);
	i2c_set_clientdata(data->remote, data);

#if 0
    /* initialize hardware */
	ret = adv4101_hw_init(data);
	if (ret) {
		dev_err(&client->dev, "Failed to initialize hardware: %d\n", ret);
		goto err_unregister_remote;
	}
#endif

	/* request threaded IRQ if available */
	if (client->irq > 0) {
		ret = devm_request_threaded_irq(&client->dev, client->irq, adv4101_irq_handler,
						adv4101_irq_thread, IRQF_TRIGGER_LOW | IRQF_ONESHOT,
						"adv4101", data);
		if (ret) {
			dev_err(&client->dev, "IRQ request failed: %d\n", ret);
			goto err_unregister_remote;
		}
		enable_irq_wake(client->irq);
	} else {
		dev_warn(&client->dev, "No IRQ specified, running without interrupt support\n");
	}

	reset_gpio = devm_gpiod_get(&client->dev, "hw-reset", GPIOD_OUT_HIGH);
	if (IS_ERR(reset_gpio)) {
		ret = PTR_ERR(reset_gpio);
		dev_err(&client->dev, "ADV4101 failed to request GPIO: %d\n", ret);
		goto err_unregister_remote;
	}

	/* create /sys/class/adv4101/adv4101/hw_reset */
	data->adv4101_class = class_create("adv4101");
	if (IS_ERR(data->adv4101_class)) {
		ret = PTR_ERR(data->adv4101_class);
		dev_err(&client->dev, "Failed to create class: %d\n", ret);
		goto err_unregister_remote;
	}
	data->adv4101_class_dev = device_create(data->adv4101_class, &client->dev,
					  MKDEV(0, 0), data, "adv4101");
	if (IS_ERR(data->adv4101_class_dev)) {
		ret = PTR_ERR(data->adv4101_class_dev);
		dev_err(&client->dev, "Failed to create class device: %d\n", ret);
		goto err_destroy_class;
	}
	ret = device_create_file(data->adv4101_class_dev, &dev_attr_hw_reset);
	if (ret) {
		dev_err(&client->dev, "Failed to create hw_reset sysfs: %d\n", ret);
		goto err_destroy_device;
	}

	dev_err(&client->dev, "ADV4101 probe completed successfully\n");
	return 0;


err_destroy_device:
	device_remove_file(data->adv4101_class_dev, &dev_attr_hw_reset);
	device_destroy(data->adv4101_class, MKDEV(0, 0));
err_destroy_class:
	class_destroy(data->adv4101_class);
err_unregister_remote:
	i2c_unregister_device(data->remote);
err_destroy_workqueue:
	cancel_work_sync(&data->ipc_work);
	cancel_work_sync(&data->reset_work);
#ifdef ADV4101_RESUME_DBG
	cancel_work_sync(&data->resume_work);
#endif
	if (data->reset_wq) {
		destroy_workqueue(data->reset_wq);
		data->reset_wq = NULL;
	}
err_reset_wq:
	if (data->ipc_wq) {
		destroy_workqueue(data->ipc_wq);
		data->ipc_wq = NULL;
	}
err_ipc_wq:
	return ret;
}

static void adv4101_remove(struct i2c_client *client)
{
	struct adv4101_data *data = i2c_get_clientdata(client);

	if (data->reset_wq) {
		cancel_work_sync(&data->reset_work);
		destroy_workqueue(data->reset_wq);
		data->reset_wq = NULL;
	}
	if (data->ipc_wq) {
		cancel_work_sync(&data->ipc_work);
		destroy_workqueue(data->ipc_wq);
		data->ipc_wq = NULL;
	}
#ifdef ADV4101_RESUME_DBG
	cancel_work_sync(&data->resume_work);
#endif
	/* IRQ is freed automatically by devm */
	device_remove_file(data->adv4101_class_dev, &dev_attr_hw_reset);
	device_destroy(data->adv4101_class, MKDEV(0, 0));
	class_destroy(data->adv4101_class);

	if (data->remote) {
		i2c_unregister_device(data->remote);
		data->remote = NULL;
	}
}

#ifdef ADV4101_RESUME_DBG
static void adv4101_resume_work_handler(struct work_struct *work)
{
	struct adv4101_data *data = container_of(work, struct adv4101_data, resume_work);
	u8 stat, delay[4];
	const char *mode[5];
	const char *dly[5];
	bool abnormal;
	int i, ret;

	if (!mutex_trylock(&data->xfer_lock)) {
		dev_info(data->dev, "resume: skipped, xfer_lock held\n");
		return;
	}

	for (i = 0; i < 5; i++) {
		abnormal = false;

		ret = adv4101_i2c_read(data->local, ADV4101_REG_DEV_STAT1, &stat, 1);
		if (ret) {
			dev_err(data->dev, "resume[%d]: read DEV_STAT1 failed: %d\n", i, ret);
			goto out;
		}
		ret = adv4101_i2c_read(data->local, ADV4101_REG_ENT_P0GPIO_CNT0,
				       delay, 4);
		if (ret) {
			dev_err(data->dev, "resume[%d]: read delay failed: %d\n", i, ret);
			goto out;
		}

		if (((stat & GENMASK(6, 5)) >> 5) == BIT(0))
			mode[i] = "P0";
		else if (((stat & GENMASK(6, 5)) >> 5) == BIT(1))
			mode[i] = "P1";
		else if (((stat & GENMASK(6, 5)) >> 5) == GENMASK(1, 0))
			mode[i] = "P2";
		else {
			mode[i] = "??";
			abnormal = true;
		}

		if (delay[0] == ADV4101_P2_ENTRY_CNT0_LONG &&
		    delay[1] == ADV4101_P2_ENTRY_CNT1_LONG) {
			dly[i] = "long(40ms)";
		} else if (delay[0] == ADV4101_P2_ENTRY_CNT0_SHORT &&
			   delay[1] == ADV4101_P2_ENTRY_CNT1_SHORT) {
			dly[i] = "short(2ms)";
		} else {
			dly[i] = "??";
			abnormal = true;
		}

		if (abnormal)
			dev_warn(data->dev, "resume[%d]: abnormal mode=%s stat=0x%02x "
				 "delay=[0x%x 0x%x 0x%x 0x%x]\n",
				 i, mode[i], stat, delay[0], delay[1], delay[2], delay[3]);

		if (i < 4)
			usleep_range(1000, 1100);
	}

	dev_info(data->dev, "resume: "
		 "[%s %s] [%s %s] [%s %s] [%s %s] [%s %s]\n",
		 mode[0], dly[0], mode[1], dly[1], mode[2], dly[2],
		 mode[3], dly[3], mode[4], dly[4]);
out:
	mutex_unlock(&data->xfer_lock);
}

static int adv4101_suspend(struct device *dev)
{
	struct adv4101_data *data = dev_get_drvdata(dev);

	cancel_work_sync(&data->resume_work);
	dev_info(dev, "ADV4101 suspend\n");
	return 0;
}

static int adv4101_resume(struct device *dev)
{
	struct adv4101_data *data = dev_get_drvdata(dev);

	queue_work(system_wq, &data->resume_work);
	return 0;
}

static DEFINE_SIMPLE_DEV_PM_OPS(adv4101_pm_ops, adv4101_suspend, adv4101_resume);
#endif

static void log_i2c_errors(struct device *dev, u16 reg_val_local, u16 reg_val_remote)
{
	struct {
		u16 bit;
		const char *msg;
		bool is_local;
	} errors[] = {
	    {0x0001, "I2C_ARBLOST_ERROR", false},
	    {0x0002, "I2C_MST_TIMEOUT_ERROR", false},
	    {0x0004, "I2C_NACK_ERROR", false},
	    {0x0008, "I2C_SLV_TIMEOUT_ERROR", true},
	    {0x0010, "I2C_MST_ERR", true},
	    {0x0020, "I2C_SLV_RD_FIFO_OVRFLW", true},
	    {0x0040, "I2C_MST_WR_FIFO_OVRFLW", false},
	    {0x0080, "CRC_ERROR", true},
	    {0x0080, "CRC_ERROR", false},
	};

	if (reg_val_local == 0 && reg_val_remote == 0) {
		dev_info(dev, "\t\tNONE\n");
		return;
	}

	for (unsigned int i = 0; i < ARRAY_SIZE(errors); i++) {
		u16 reg_val = errors[i].is_local ? reg_val_local : reg_val_remote;

		if (reg_val & errors[i].bit)
			dev_err(dev, "\t\t%s : %s\n", errors[i].is_local ? "LOCAL" : "REMOTE",
				errors[i].msg);
	}
}

static void log_spi_errors(struct device *dev, u16 reg_val)
{
	static const struct {
		u16 bit;
		const char *msg;
	} errors[] = {
		{ 0x0002, "SPI_CSNERROR" },
		{ 0x0004, "SPI_SLAVE_CRC_ERROR" },
		{ 0x0010, "SPI_DTINVALID" },
		{ 0x0020, "SPI_DTABORT" },
		{ 0x0040, "SPI_DTBADPKT" },
		{ 0x0080, "SPI_FIFOUNF" },
		{ 0x0100, "SPI_FIFOOVF" },
		{ 0x0200, "SPI_BADCMD" },
		{ 0x0400, "SPI_SLV_LEN_ERR" },
		{ 0x0800, "SPI_SLV_BYTE_BOUNDARY_ERR" },
		{ 0x1000, "SPI_DTERR" },
		{ 0x2000, "SPI_DTTIMEOUT" },
		{ 0x4000, "SPI_DTFIFO_RD_ERR" },
	};

	if (reg_val == 0) {
		dev_info(dev, "\t\tNONE\n");
		return;
	}

	for (unsigned int i = 0; i < ARRAY_SIZE(errors); i++) {
		if (reg_val & errors[i].bit)
			dev_err(dev, "\t\t%s\n", errors[i].msg);
	}
}

static int adv4101_config_pre_init(struct adv4101_data *data)
{
	int ret;
	/* configure Local and Remote Slave Address */
	ret = adv4101_i2c_write(data->local, ADV4101_REG_LI2C_SLV_ADDR,
				BIT(7) | data->config.local_i2c_addr, 1);
	if (ret) {
		dev_err(data->dev, "Failed to Write the Local Slave Address: %d\n", ret);
		return ret;
	}
	ret = adv4101_i2c_write(data->local, ADV4101_REG_RI2C_SLV_ADDR,
				BIT(7) | data->config.remote_i2c_addr, 1);
	if (ret) {
		dev_err(data->dev, "Failed to Write the Remote Slave Address: %d\n", ret);
		return ret;
	}

	/* enable Link Training Mask Register */
	ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_MASK1, adv4101_use_i2s ? 0x87 : 0x84, 1);
	if (ret) {
		dev_err(data->dev, "Failed to Enable the Link Training Mask Register: %d\n",
			ret);
		return ret;
	}
	return 0;
}

/* IPC work handler - runs in high priority workqueue context */
static void adv4101_ipc_work_handler(struct work_struct *work)
{
	struct adv4101_data *data = container_of(work, struct adv4101_data, ipc_work);
	int ret;

	ret = sh_ipc_send_msg_sync(SHUB_IPC_VC_LPIS_NS_AP_SH_DATA, TAG_SH_ADV4101,
				   data->ipc_cmd, NULL, 0);
	if (ret < 0)
		dev_err(data->dev, "ADV4101 IPC send failed for cmd=0x%x, ret=%d\n",
			data->ipc_cmd, ret);
	else
		dev_info(data->dev, "ADV4101 IPC send success for cmd=0x%x\n", data->ipc_cmd);
}

/* Send IPC message asynchronously - can be called from interrupt context */
static void adv4101_send_ipc_async(struct adv4101_data *data, int cmd)
{
	/* Wait for previous work to complete before submitting new one */
	flush_work(&data->ipc_work);

	data->ipc_cmd = cmd;

	if (!queue_work(data->ipc_wq, &data->ipc_work)) {
		dev_err(data->dev, "ADV4101 failed to queue IPC work for cmd=0x%x\n", cmd);
	}
}

static void adv4101_hardware_reset(struct device *dev)
{
	msleep(50);
	dev_err(dev, "ADV4101 hardware reset starting.\n");
	gpiod_set_value(reset_gpio, 0);
	usleep_range(1800, 2200);
	gpiod_set_value(reset_gpio, 1);
	usleep_range(4500, 5500);
	dev_err(dev, "ADV4101 hardware reset complete.\n");
}

static irqreturn_t adv4101_irq_thread(int irq, void *dev_id)
{
	struct adv4101_data *data = dev_id;
	u8 reg_data[4] = {0}, reg_data_byte = 0;
	u32 reg_val_local, reg_val_remote, i;
	bool is_link_lost = false, is_crc_error = false, link_stat = false;
	bool is_link_timeout = false;
	u8 i2s_use = 0;
	irqreturn_t action = IRQ_HANDLED;

	int ret;

	mutex_lock(&data->xfer_lock);

	dev_dbg(data->dev, "ADV4101 interrupt handler\n");

	if (adv4101_use_i2s)
		i2s_use = 0xFF;
	else
		i2s_use = 0xFC;

	ret = adv4101_i2c_read(data->local, ADV4101_REG_DEV_STAT1, reg_data, 1);
	if (ret) {
		dev_err(data->dev, "ADV4101 Failed to read, link errors: %d.\n", ret);
		goto re_init;
	}

	if (ret == 0)
		link_stat = ((reg_data[0] & BIT(1)) == BIT(1));

	/* read the link errors*/
	ret = adv4101_i2c_read(data->local, ADV4101_REG_INTR_STATUS0, reg_data, 3);
	if (ret) {
		dev_err(data->dev, "Failed to read link errors: %d\n", ret);
		goto re_init;
	}
	reg_val_local = (u32)(reg_data[2] << 16 | reg_data[1] << 8 | reg_data[0]);

	/* clear the interrupts */
	ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_STATUS0, reg_val_local, 3);
	if (ret) {
		dev_err(data->dev, "Failed to clear interrupts: %d\n", ret);
		goto re_init;
	}

	/* log power mode / link exceptions */
	if ((reg_data[0] & 0xF8) || (reg_data[1] & i2s_use) || (reg_data[2] & 0x03)) {
		dev_info(data->dev, "LINK STATUS/ERRORS:\n");

		/* status bits */
		if (reg_data[1] & BIT(2)) {
			dev_info(data->dev, "\tLINK TRAINING DONE\n");
			if (completion_done(&data->link_rcvry_comp)) {
				reinit_completion(&data->link_rcvry_comp);
				ret = adv4101_hw_init(data);
				if (ret) {
					dev_err(data->dev, "Failed to Re-Initialize hardware: %d\n",
						ret);
					goto re_init;
				}
				mqs_report_event("ADV4101_LINK_LOST", "LINK_RECOVERY", "");
				hw_reset_count++;
				sysfs_notify(&THIS_MODULE->mkobj.kobj, "parameters", "hw_reset_count");
				et5907mv_reset();
				adv4101_tp_spi_enable(true);
				business_charger_aggregatedIC_reset_notify(false);
				action = IRQ_HANDLED;
				goto ret_out;
			}
		}

		/* error bits */
		if (reg_data[1] & BIT(7)) {
			dev_info(data->dev, "\tPGM+TUNNEL DEPACK CRC FAILURE\n");
			is_crc_error = true;
		}
		if (reg_data[0] & BIT(5)) {
			dev_info(data->dev, "\tPGM Depack CRC Fail\n");
			is_crc_error = true;
		}
		if (reg_data[0] & BIT(6)) {
			dev_info(data->dev, "\tPGM Remote CRC Fail\n");
			is_crc_error = true;
		}
		if (reg_data[0] & BIT(7)) {
			dev_info(data->dev, "\t(Tunnel) Depack CRC Fail\n");
			is_crc_error = true;
		}
		if (reg_data[2] & BIT(0)) {
			dev_info(data->dev, "\tLINK TRAINING TIMEOUT - FORWARD\n");
			is_link_timeout = true;
		}
		if (reg_data[2] & BIT(1)) {
			dev_info(data->dev, "\tLINK TRAINING TIMEOUT - BACKWARD\n");
			is_link_timeout = true;
		}
		if (is_crc_error || is_link_timeout) {
			ret =
			    adv4101_i2c_read(data->local, ADV4101_REG_DEV_STAT1, &reg_data_byte, 1);
			if (ret == 0) {
				link_stat = ((reg_data_byte & BIT(1)) == BIT(1));
				is_link_lost = !link_stat;
			} else {
				dev_err(data->dev, "Failed to read link status: %d\n", ret);
				goto re_init;
			}
		}
		if (reg_data[0] & BIT(3)) {
			dev_info(data->dev, "\t(TUNNEL) DEPACK LINK LOST\n");
			is_link_lost = true;
		}
		if (reg_data[0] & BIT(4)) {
			dev_info(data->dev, "\tPGM DEPACK LINK LOST\n");
			is_link_lost = true;
		}
		if (adv4101_use_i2s) {
			if (reg_data[1] & BIT(0)) {
				dev_info(data->dev, "\tLocal : I2S STABLE\n");
				ret = adv4101_i2c_read(data->local, 0x00E4, &reg_data_byte, 1);
				if (ret == 0) {
					dev_info(data->dev, "\tLocal 0x00E4 = 0x%x\n", reg_data_byte);
				} else {
					dev_err(data->dev, "Failed to read local 0x00E4 status: %d\n", ret);
					goto re_init;
				}

				ret = adv4101_i2c_read(data->local, 0x00E9, &reg_data_byte, 1);
				if (ret == 0) {
					dev_info(data->dev, "\tLocal 0x00E9 = 0x%x\n", reg_data_byte);
				} else {
					dev_err(data->dev, "Failed to read local 0x00E9 status: %d\n", ret);
					goto re_init;
				}

				dev_info(data->dev, "\tLocal : I2S SW Reset\n");
				/* Soft reset for I2S */
				ret = adv4101_i2c_write(data->local, ADV4101_REG_SOFTRESETREG + 2, 0x08, 1);
				if (ret) {
					dev_err(data->dev, "Failed to apply local I2S reset 1: %d\n", ret);
					goto re_init;
				}
				ret = adv4101_i2c_write(data->remote, ADV4101_REG_SOFTRESETREG + 2, 0x08, 1);
				if (ret) {
					dev_err(data->dev, "Failed to apply remote I2S reset 1: %d\n", ret);
					goto re_init;
				}

				usleep_range(100, 200);
				ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_STATUS1, 0x03, 1);
				if (ret) {
					dev_err(data->dev, "Failed to clear local I2S intr 1: %d\n", ret);
					goto re_init;
				}
				ret = adv4101_i2c_write(data->remote, ADV4101_REG_INTR_STATUS1, 0x03, 1);
				if (ret) {
					dev_err(data->dev, "Failed to clear remote I2S intr 1: %d\n", ret);
					goto re_init;
				}
			}
			if (reg_data[1] & BIT(1))
				dev_info(data->dev, "\tLocal : I2S FORWARD LR CLK STABLE\n");
		}

		if (!is_link_lost) {
			if (reg_data[1] & BIT(3))
				dev_info(data->dev, "\tPGM MODE CHANGE DONE\n");
			if (reg_data[1] & BIT(4))
				dev_info(data->dev, "\tPOWER MODE CHANGED TO P0\n");
			if (reg_data[1] & BIT(5))
				dev_info(data->dev, "\tPOWER MODE CHANGED TO P1\n");
			if (reg_data[1] & BIT(6))
				dev_info(data->dev, "\tPOWER MODE CHANGED TO P2\n");

			if (adv4101_use_i2s) {
				ret = adv4101_i2c_read(data->remote, ADV4101_REG_INTR_STATUS1, (u8 *)&reg_val_remote, 1);
				if (ret) {
					dev_err(data->dev, "Failed to read remote link errors: %d\n", ret);
					goto re_init;
				}

				/* clear the interrupts */
				ret = adv4101_i2c_write(data->remote, ADV4101_REG_INTR_STATUS1, reg_val_remote, 1);
				if (ret) {
					dev_err(data->dev, "Failed to clear remote interrupts: %d\n", ret);
					goto re_init;
				}
				if (reg_val_remote & BIT(0)) {
					dev_info(data->dev, "\tRemote : I2S STABLE\n");
					reg_data_byte = 0;
					ret = adv4101_i2c_read(data->remote, 0x00E4, &reg_data_byte, 1);
					if (ret == 0) {
						dev_info(data->dev, "\tRemote 0x00E4 = 0x%x\n", reg_data_byte);
					} else {
						dev_err(data->dev, "Failed to read remote 0x00E4 status: %d\n", ret);
						goto re_init;
					}
					/* Soft reset for I2S */
					dev_info(data->dev, "\tRemote : I2S SW Reset\n");
					ret = adv4101_i2c_write(data->local, ADV4101_REG_SOFTRESETREG + 2, 0x08, 1);
					if (ret) {
						dev_err(data->dev, "Failed to apply local I2S reset 2: %d\n", ret);
						goto re_init;
					}
					ret = adv4101_i2c_write(data->remote, ADV4101_REG_SOFTRESETREG + 2, 0x08, 1);
					if (ret) {
						dev_err(data->dev, "Failed to apply remote I2S reset 2: %d\n", ret);
						goto re_init;
					}

					usleep_range(100, 200);
					ret = adv4101_i2c_write(data->local, ADV4101_REG_INTR_STATUS1, 0x03, 1);
					if (ret) {
						dev_err(data->dev, "Failed to clear local I2S intr 2: %d\n", ret);
						goto re_init;
					}
					ret = adv4101_i2c_write(data->remote, ADV4101_REG_INTR_STATUS1, 0x03, 1);
					if (ret) {
						dev_err(data->dev, "Failed to clear remote I2S intr 2: %d\n", ret);
						goto re_init;
					}
				}
				if (reg_val_remote & BIT(1))
					dev_err(data->dev, "\tRemote : I2S FORWARD LR CLK STABLE\n");
			}
		}
	} else {
		dev_err(data->dev, "\tNONE\n");
	}

	/* list the active interfaces whenever there is a power mode switch */
	if (!is_link_lost && link_stat) {
		if (reg_data[1] & 0x70) {
			dev_info(data->dev, "Active Interfaces :\n");
			ret = adv4101_i2c_read(data->local, ADV4101_REG_POWER_FSM_STATUS1, reg_data,
					       1);
			if (ret) {
				dev_err(data->dev, "Failed to read active I2C interfaces: %d\n",
					ret);
				goto re_init;
			}
			for (i = 0; i < I2C_INTERFACE_COUNT; i++) {
				if ((reg_data[0] >> i) & BIT(0))
					dev_info(data->dev, "\tI2C%d ", i);
			}
			if ((reg_data[0] >> 7) & BIT(0))
				dev_info(data->dev, "\tI2S ");

			ret = adv4101_i2c_read(data->local, ADV4101_REG_POWER_FSM_STATUS3, reg_data,
					       1);
			if (ret) {
				dev_err(data->dev, "Failed to read active SPI interfaces: %d\n",
					ret);
				goto re_init;
			}
			for (i = 0; i < SPI_INTERFACE_COUNT; i++) {
				if ((reg_data[0] >> i) & BIT(0))
					dev_info(data->dev, "\tSPI%d ", i);
			}
		}

		/* log I2C exceptions */
		for (i = 0; i < I2C_INTERFACE_COUNT; i++) {
			if (data->config.i2c[i].enable) {
				ret = adv4101_i2c_read(data->local, ADV4101_REG_I2C_STATUS_REG0(i),
						       reg_data, 1);
				if (ret) {
					dev_err(data->dev,
						"Failed to read I2C%d local errors: %d\n", i, ret);
					goto re_init;
				}
				reg_val_local = reg_data[0];
				/* clear the interrupts */
				ret = adv4101_i2c_write(data->local, ADV4101_REG_I2C_STATUS_REG0(i),
						  reg_val_local, 1);

				if (ret) {
					dev_err(data->dev,
						"Failed to clear I2C%d local errors: %d\n", i, ret);
					goto re_init;
				}

				ret = adv4101_i2c_read(data->remote, ADV4101_REG_I2C_STATUS_REG0(i),
						       reg_data, 1);
				if (ret) {
					dev_err(data->dev,
						"Failed to read I2C%d remote errors: %d\n", i, ret);
					goto re_init;
				}
				reg_val_remote = reg_data[0];
				/* clear the interrupts */
				ret = adv4101_i2c_write(data->remote, ADV4101_REG_I2C_STATUS_REG0(i),
						  reg_val_remote, 1);
				if (ret) {
					dev_err(data->dev,
						"Failed to clear I2C%d remote errors: %d\n", i, ret);
					goto re_init;
				}
				if (reg_val_local != 0 || reg_val_remote != 0) {
					dev_info(data->dev, "\tI2C%d\n", i);
					log_i2c_errors(data->dev, reg_val_local, reg_val_remote);
				}
			}
		}

		/* log SPI exceptions */
		for (i = 0; i < SPI_INTERFACE_COUNT; i++) {
			if (data->config.spi[i].enable) {
				ret = adv4101_i2c_read(data->local, ADV4101_REG_SPI_STAT(i),
						       reg_data, 2);
				if (ret) {
					dev_err(data->dev, "Failed to read SPI%d errors: %d\n", i,
						ret);
					goto re_init;
				}
				reg_val_local = (u16)((reg_data[1] << 8) | (reg_data[0]));
				/* clear the interrupts */
				ret = adv4101_i2c_write(data->local, ADV4101_REG_SPI_STAT(i),
						  reg_val_local, 2);
				if (ret) {
					dev_err(data->dev,
						"Failed to clear SPI%d local errors: %d\n", i, ret);
					goto re_init;
				}
				if ((reg_val_local & GENMASK(14, 1) & ~BIT(3)) != 0) { /* 0x7FF6 */
					dev_info(data->dev, "\tSPI%d\n", i);
					log_spi_errors(data->dev, reg_val_local);
				}
			}
		}
	}

	ret = adv4101_i2c_read(data->local, ADV4101_REG_DEV_STAT1, reg_data, 1);
	if (ret == 0) {
		dev_info(data->dev, "\tLINK STATUS %s\n",
			 (reg_data[0] & BIT(1)) ? "ACTIVE" : "INACTIVE");
	} else {
		dev_err(data->dev, "Failed to read link status 2: %d\n", ret);
	}

re_init:
	if(ret) {
		dev_info(data->dev, "Trigger Hardware Recovery\n");
		complete(&data->link_rcvry_comp);
		et5907mv_reset_before();
		adv4101_tp_spi_enable(false);
		business_charger_aggregatedIC_reset_notify(true);
		adv4101_send_ipc_async(data, 0x11);
		/* start reset */
		adv4101_hardware_reset(data->dev);
		ret = adv4101_config_pre_init(data);
		if (ret) {
			dev_err(data->dev, "Failed the Pre-Initialization: %d\n", ret);
			goto ret_out;
		}
		adv4101_send_ipc_async(data, 0x12);
	} else if ((reg_data[0] & BIT(1)) == 0 || is_link_lost) {
		dev_info(data->dev, "Trigger Software Recovery\n");
		complete(&data->link_rcvry_comp);
		et5907mv_reset_before();
		adv4101_tp_spi_enable(false);
		business_charger_aggregatedIC_reset_notify(true);
		adv4101_send_ipc_async(data, 0x13);
		/* start reset */
		ret = adv4101_i2c_write(data->local, ADV4101_REG_CHIP_SW_RST, BIT(0), 4);
		if (ret) {
			dev_err(data->dev, "Failed to Apply the Reset: %d\n", ret);
			goto ret_out;
		}
		usleep_range(3000, 5000);
		ret = adv4101_i2c_write(data->local, ADV4101_REG_CHIP_SW_RST, 0x00, 4);
		if (ret) {
			dev_err(data->dev, "Failed to Apply the Reset: %d\n", ret);
			goto ret_out;
		}

		ret = adv4101_config_pre_init(data);
		if (ret) {
			dev_err(data->dev, "Failed the Pre-Initialization: %d\n", ret);
			goto ret_out;
		}
		adv4101_send_ipc_async(data, 0x14);
	}
	dev_err(data->dev, "ADV4101 interrupt successfully\n");

ret_out:
	mutex_unlock(&data->xfer_lock);
	return action;
}

static irqreturn_t adv4101_irq_handler(int irq, void *dev_id)
{
	/* return IRQ_WAKE_THREAD to run the thread handler */
	return IRQ_WAKE_THREAD;
}

static const struct of_device_id adv4101_config_of_match_table[] = {
	{ .compatible = "adi,adv4101" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, adv4101_config_of_match_table);

static struct i2c_driver adv4101_config = {
	.probe = adv4101_probe,
	.remove = adv4101_remove,
	.driver = {
		.name = "adv4101_config",
		.of_match_table = adv4101_config_of_match_table,
#ifdef ADV4101_RESUME_DBG
		.pm = pm_sleep_ptr(&adv4101_pm_ops),
#endif
	}
};

module_i2c_driver(adv4101_config);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Analog Devices Inc.");
MODULE_DESCRIPTION("ADV4101 I2C Device driver for register configuration");
