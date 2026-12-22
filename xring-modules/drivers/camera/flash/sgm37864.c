// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "sgm37864", __func__, __LINE__
#define dev_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "sgm37864", __func__, __LINE__

#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/of_device.h>
#include <linux/i2c.h>
#include <linux/gpio.h>
#include <linux/ktime.h>
#include <linux/errno.h>
#include <linux/device.h>
#include <linux/string.h>
#include <linux/module.h>
#include <linux/regmap.h>
#include <linux/debugfs.h>
#include <linux/uaccess.h>
#include <linux/hrtimer.h>
#include <linux/version.h>
#include <linux/completion.h>
#include <linux/platform_device.h>
#include <linux/led-class-flash.h>
#include <soc/xring/xr_timestamp.h>
#include <linux/pinctrl/consumer.h>
#include <dt-bindings/leds/common.h>
#if IS_ENABLED(CONFIG_XRING_ISP_FLASH)
#include <soc/xring/xrisp/xrisp_flash.h>
#endif

#define SGM37864_MAX_LEDS		2	/* Maximum number of LEDs supported by chip */

/* Current parameters from datasheet */
#define TORCH_MIN_CURRENT0		2350    /* Torch mode min current 2.35mA (ILED_TOR_SEL=0) */
#define TORCH_MAX_CURRENT0		510000  /* Torch mode max current 510mA (ILED_TOR_SEL=0) */
#define TORCH_MIN_CURRENT1		2000    /* Torch mode min current 2mA (ILED_TOR_SEL=1) */
#define TORCH_MAX_CURRENT1		360000  /* Torch mode max current 360mA (ILED_TOR_SEL=1) */

#define TORCH_SLOPE1			2110    /* Torch segment 1 slope 2.11mA/step */
#define TORCH_SLOPE2			1970    /* Torch segment 2 slope 1.97mA/step */
#define TORCH_BASE2			7330    /* Torch segment 2 base current 7.33mA */
#define TORCH_SEG1_MAX_CODE		30      /* Torch segment 1 maximum code value */

#define FLASH_MIN_CURRENT		9450    /* Flash mode min current 9.45mA */
#define FLASH_MAX_CURRENT		2000000 /* Flash mode max current 2A */
#define FLASH_SLOPE1			8040    /* Flash segment 1 slope 8.04mA/step */
#define FLASH_SLOPE2			7510    /* Flash segment 2 slope 7.51mA/step */
#define FLASH_BASE2			28340   /* Flash segment 2 base current 28.34mA */
#define FLASH_SEG1_MAX_CODE		30      /* Flash segment 1 maximum code value */
#define FLASH_MAX_TIMEOUT		1600000 /* Flash mode max timeout 1600ms */

/* LED operation modes */
enum sgm37864_led_mode {
	SGM37864_MODE_STANDBY = 0,	/* Standby mode */
	SGM37864_MODE_IR = 1,		/* IR mode */
	SGM37864_MODE_TORCH = 2,	/* Torch mode */
	SGM37864_MODE_FLASH = 3,	/* Flash mode */
};

/* SGM37864 register field definitions */
enum sgm37864_reg_fields {
	/* REG0x01: Enable Register */
	REG_TX_EN,
	REG_STROBE_TYPE,
	REG_STROBE_EN,
	REG_TORCH_TEMP_EN,
	REG_LED_MODE,
	REG_LED2_EN,
	REG_LED1_EN,

	/* REG0x02: IVFM Register */
	REG_ILED_TOR_SEL,
	REG_UVLO_EN,
	REG_IVFM_VOL,
	REG_IVFM_HYS,
	REG_IVFM_MODE,

	/* Brightness Registers */
	REG_LED1_FLASH,
	REG_LED2_FLASH,
	REG_LED1_TORCH,
	REG_LED2_TORCH,

	/* REG0x07: Boost Configuration */
	REG_SOFT_RST,
	REG_LED_SHORT_DET,
	REG_BOOST_MODE,
	REG_BOOST_FREQ,
	REG_BOOST_ILIM,

	/* REG0x08: Timing Configuration */
	REG_TORCH_TIMER,
	REG_FLASH_TIMEOUT,

	/* REG0x09: TEMP Register */
	REG_TORCH_POL,
	REG_NTC_OPEN_EN,
	REG_NTC_SHORT_EN,
	REG_TEMP_VDET,
	REG_TORCH_TEMP_SEL,

	/* Flags Registers */
	REG_FLAGS1,
	REG_FLAGS2,

	SGM37864_FIELD_MAX_COUNT
};

/* SGM37864 register field configuration */
static const struct reg_field sgm37864_reg_fields[SGM37864_FIELD_MAX_COUNT] = {
	[REG_TX_EN]         = REG_FIELD((0x01), (7), (7)),
	[REG_STROBE_TYPE]   = REG_FIELD((0x01), (6), (6)),
	[REG_STROBE_EN]     = REG_FIELD((0x01), (5), (5)),
	[REG_TORCH_TEMP_EN] = REG_FIELD((0x01), (4), (4)),
	[REG_LED_MODE]      = REG_FIELD((0x01), (2), (3)),
	[REG_LED2_EN]       = REG_FIELD((0x01), (1), (1)),
	[REG_LED1_EN]       = REG_FIELD((0x01), (0), (0)),
	[REG_ILED_TOR_SEL]  = REG_FIELD((0x02), (7), (7)),
	[REG_UVLO_EN]       = REG_FIELD((0x02), (6), (6)),
	[REG_IVFM_VOL]      = REG_FIELD((0x02), (3), (5)),
	[REG_IVFM_HYS]      = REG_FIELD((0x02), (2), (2)),
	[REG_IVFM_MODE]     = REG_FIELD((0x02), (0), (1)),
	[REG_LED1_FLASH]    = REG_FIELD((0x03), (0), (7)),
	[REG_LED2_FLASH]    = REG_FIELD((0x04), (0), (7)),
	[REG_LED1_TORCH]    = REG_FIELD((0x05), (0), (7)),
	[REG_LED2_TORCH]    = REG_FIELD((0x06), (0), (7)),
	[REG_SOFT_RST]      = REG_FIELD((0x07), (7), (7)),
	[REG_LED_SHORT_DET] = REG_FIELD((0x07), (3), (3)),
	[REG_BOOST_MODE]    = REG_FIELD((0x07), (2), (2)),
	[REG_BOOST_FREQ]    = REG_FIELD((0x07), (1), (1)),
	[REG_BOOST_ILIM]    = REG_FIELD((0x07), (0), (0)),
	[REG_TORCH_TIMER]   = REG_FIELD((0x08), (4), (6)),
	[REG_FLASH_TIMEOUT] = REG_FIELD((0x08), (0), (3)),
	[REG_TORCH_POL]     = REG_FIELD((0x09), (6), (6)),
	[REG_NTC_OPEN_EN]   = REG_FIELD((0x09), (5), (5)),
	[REG_NTC_SHORT_EN]  = REG_FIELD((0x09), (4), (4)),
	[REG_TEMP_VDET]     = REG_FIELD((0x09), (1), (3)),
	[REG_TORCH_TEMP_SEL]    = REG_FIELD((0x09), (0), (0)),
	/* Flags Register Fields */
	[REG_FLAGS1]        = REG_FIELD((0x0A), (0), (7)),  /* Complete Flags1 register */
	[REG_FLAGS2]        = REG_FIELD((0x0B), (0), (7)),  /* Complete Flags2 register */
};

/* Regmap configuration */
static const struct regmap_config sgm37864_regmap_cfg = {
	.reg_bits = 8,
	.val_bits = 8,
	.max_register = 0xFF,
};

/* LED device structure - Using Linux framework standard structures */
struct sgm37864_led {
	struct led_classdev_flash fled_cdev;	/* Flash LED device */
	struct led_init_data init_data;		/* Flash LED device init data */
#if IS_ENABLED(CONFIG_XRING_ISP_FLASH)
	struct xrisp_flash xflash;
	struct xrisp_flash_init_data xflash_init_data;
#endif
	u32 channel;				/* LED channel number (0 or 1) */
	char *name;				/* LED name */
	bool present;				/* Whether LED is present */
	bool enabled;				/* LED enabled status */
	bool flash_active;			/* Flash active status */
	bool torch_active;			/* Torch active status */

	/* Device tree configuration values */
	u32 max_torch_current;			/* Maximum torch current from DT */
	u32 max_flash_current;			/* Maximum flash current from DT */
	u32 max_timeout;			/* Maximum timeout from DT */

};

/* Main device structure */
struct sgm37864 {
	struct device *dev;			/* Device pointer */
	struct i2c_client *client;		/* I2C client */
	struct regmap *regmap;			/* Regmap pointer */
	struct regmap_field *fields[SGM37864_FIELD_MAX_COUNT]; /* Register fields */
	struct pinctrl *pinctrl;		/* Pinctrl control */
	struct pinctrl_state *state_default;	/* Default state */
	struct pinctrl_state *state_sleep;	/* Sleep state */
	struct sgm37864_led leds[SGM37864_MAX_LEDS]; /* LED device array */
	struct mutex lock;			/* Mutex lock */
	atomic_t power_count;			/* Power reference count */
	struct work_struct powerdown_work;	/* Power down work queue */
	struct timer_list powerdown_timer;	/* Power down timer */
	u8 reg_addr;				/* Debug register address */
	struct dentry *debugfs_dir;		/* Debug directory */
	u32 num_leds;				/* Actual number of LEDs */
	struct class *probe_status_class;	/* Probe status device class */
	struct device *probe_status_dev;	/* Probe status device */
};

/* Helper function: Get LED pointer from flash device */
static struct sgm37864_led *flcdev_to_sgm37864_led(struct led_classdev_flash *flcdev)
{
	return container_of(flcdev, struct sgm37864_led, fled_cdev);
}

/* Helper function: Get main device pointer from flash device */
static struct sgm37864 *flcdev_to_sgm37864(struct led_classdev_flash *flcdev)
{
	struct sgm37864_led *led = flcdev_to_sgm37864_led(flcdev);

	return container_of(led, struct sgm37864, leds[led->channel]);
}

/**
 * sgm37864_init_reg_fields - Initialize register fields
 * @priv: Device private data
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_init_reg_fields(struct sgm37864 *priv)
{
	struct device *dev = priv->dev;
	int i;

	for (i = 0; i < ARRAY_SIZE(priv->fields) && i < ARRAY_SIZE(sgm37864_reg_fields); i++) {
		priv->fields[i] = devm_regmap_field_alloc(dev, priv->regmap,
							  sgm37864_reg_fields[i]);
		if (IS_ERR(priv->fields[i])) {
			dev_err(dev, "Failed to allocate reg field %d: %ld",
				     i, PTR_ERR(priv->fields[i]));
			return PTR_ERR(priv->fields[i]);
		}
	}

	return 0;
}

/* Register field read/write helper functions */
static inline int sgm37864_read_field(struct sgm37864 *priv, int field_id, unsigned int *val)
{
	return regmap_field_read(priv->fields[field_id], val);
}

static inline int sgm37864_write_field(struct sgm37864 *priv, int field_id, unsigned int val)
{
	return regmap_field_write(priv->fields[field_id], val);
}

/**
 * sgm37864_enable_led - Enable/disable LED
 * @priv: Device private data
 * @led_id: LED ID (0 or 1)
 * @enable: true to enable, false to disable
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_enable_led(struct sgm37864 *priv, int led_id, bool enable)
{
	int field_id = (led_id == 0) ? REG_LED1_EN : REG_LED2_EN;

	return sgm37864_write_field(priv, field_id, enable ? 1 : 0);
}

/**
 * sgm37864_set_led_mode - Set LED operation mode
 * @priv: Device private data
 * @mode: Operation mode to set
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_set_led_mode(struct sgm37864 *priv, u8 mode)
{
	return sgm37864_write_field(priv, REG_LED_MODE, mode & 0x3);
}

/**
 * sgm37864_set_flash_brightness - Set flash brightness level
 * @priv: Device private data
 * @led_id: LED ID (0 or 1)
 * @brightness: Brightness code (0-255)
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_set_flash_brightness(struct sgm37864 *priv, int led_id, u8 brightness)
{
	int field_id = (led_id == 0) ? REG_LED1_FLASH : REG_LED2_FLASH;

	return sgm37864_write_field(priv, field_id, brightness);
}

/**
 * sgm37864_set_torch_brightness - Set torch brightness level
 * @priv: Device private data
 * @led_id: LED ID (0 or 1)
 * @brightness: Brightness code (0-255)
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_set_torch_brightness(struct sgm37864 *priv, int led_id, u8 brightness)
{
	int field_id = (led_id == 0) ? REG_LED1_TORCH : REG_LED2_TORCH;

	return sgm37864_write_field(priv, field_id, brightness);
}

/**
 * sgm37864_check_faults - Check device fault status
 * @priv: Device private data
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_check_faults(struct sgm37864 *priv)
{
	unsigned int flags1, flags2;
	int ret;

	/* Read complete flags registers first for debugging */
	ret = sgm37864_read_field(priv, REG_FLAGS1, &flags1);
	if (ret) {
		dev_err(priv->dev, "Read flags1 register failed: %d", ret);
		return ret;
	}

	ret = sgm37864_read_field(priv, REG_FLAGS2, &flags2);
	if (ret) {
		dev_err(priv->dev, "Read flags2 register failed: %d", ret);
		return ret;
	}

	/* Check for critical faults */
	if (flags1 & 0x04) { /* TSD_FLAG */
		dev_err(priv->dev, "Thermal shutdown detected");
	}

	if (flags1 & 0x02) { /* UVLO_FLAG */
		dev_warn(priv->dev, "Under voltage lockout detected");
	}

	if (flags2 & 0x02) { /* OVP_FLAG */
		dev_warn(priv->dev, "Over voltage protection triggered");
	}

	/* Log other faults if any */
	if (flags1 || flags2) {
		dev_dbg(priv->dev, "Fault status: flags1=0x%02x, flags2=0x%02x",
			flags1, flags2);
	}

	return 0;
}

/**
 * sgm37864_chip_init - Initialize chip settings
 * @priv: Device private data
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_chip_init(struct sgm37864 *priv)
{
	int ret;

	ret = sgm37864_write_field(priv, REG_UVLO_EN, 0x1);
	if (ret)
		goto out;
	dev_dbg(priv->dev, "Chip initialization completed");
	return 0;

out:
	dev_err(priv->dev, "Chip initialization failed: %d", ret);
	return ret;
}

/**
 * sgm37864_power_up - Power up the device
 * @priv: Device private data
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_power_up(struct sgm37864 *priv)
{
	int ret = 0;

	if (atomic_inc_return(&priv->power_count) > 1)
		return 0;

	ret = pinctrl_select_state(priv->pinctrl, priv->state_default);
	if (ret) {
		dev_err(priv->dev, "pinctrl hwen set default fail %d", ret);
		return ret;
	}

	/* Wait for power stabilization */
	usleep_range(1000, 1100);

	/* Initialize chip to known state */
	ret = sgm37864_chip_init(priv);
	if (ret) {
		int pinctrl_ret;

		dev_err(priv->dev, "Chip initialization failed: %d", ret);
		pinctrl_ret = pinctrl_select_state(priv->pinctrl, priv->state_sleep);
		if (pinctrl_ret)
			dev_err(priv->dev, "pinctrl hwen set sleep fail %d", ret);
		return ret;
	}

	return 0;
}

/**
 * sgm37864_power_down - Power down the device
 * @priv: Device private data
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_power_down(struct sgm37864 *priv)
{
	int ret = 0;

	if (!atomic_dec_and_test(&priv->power_count))
		return 0;

	/* Check for any existing faults */
	ret = sgm37864_check_faults(priv);
	if (ret)
		dev_warn(priv->dev, "Fault check failed: %d", ret);
	ret = pinctrl_select_state(priv->pinctrl, priv->state_sleep);
	if (ret)
		dev_err(priv->dev, "pinctrl hwen set sleep fail %d", ret);
	return ret;
}

/**
 * sgm37864_current_to_torch_code - Convert current to torch brightness code
 * @current_ua: Current in microamperes
 * @iled_tor_sel: Torch current range selection
 *
 * Return: Brightness code (0-255)
 */
static u8 sgm37864_current_to_torch_code(u32 current_ua, bool iled_tor_sel)
{
	u8 code;
	u32 min_current, max_current, seg1_max_current, seg2_current;

	if (iled_tor_sel) {
		min_current = TORCH_MIN_CURRENT1;
		max_current = TORCH_MAX_CURRENT1;
	} else {
		min_current = TORCH_MIN_CURRENT0;
		max_current = TORCH_MAX_CURRENT0;
	}

	/* Check current range */
	if (current_ua < min_current)
		return 0;
	if (current_ua - min_current < TORCH_SLOPE1)
		return 1;
	if (current_ua > max_current)
		return 0xFF;

	/* Segment 1: Code 0-30 */
	seg1_max_current = TORCH_SEG1_MAX_CODE * TORCH_SLOPE1 + min_current;

	if (current_ua <= seg1_max_current) {
		/* Manual rounding: (x + divisor/2) / divisor */
		code = (current_ua - min_current + TORCH_SLOPE1 / 2) / TORCH_SLOPE1;
		return code;
	}

	seg2_current = current_ua - TORCH_BASE2;
	code = min(((seg2_current + TORCH_SLOPE2 / 2) / TORCH_SLOPE2), (0xFF));

	return code;
}

/**
 * sgm37864_torch_code_to_current - Convert torch brightness code to current
 * @code: Brightness code (0-255)
 * @iled_tor_sel: Torch current range selection
 *
 * Return: Current in microamperes
 */
static u32 sgm37864_torch_code_to_current(u8 code, bool iled_tor_sel)
{
	u32 min_current, max_current;
	u32 current_ua;

	if (iled_tor_sel) {
		min_current = TORCH_MIN_CURRENT1;
		max_current = TORCH_MAX_CURRENT1;
	} else {
		min_current = TORCH_MIN_CURRENT0;
		max_current = TORCH_MAX_CURRENT0;
	}

	/* Handle boundary cases */
	if (code == 0)
		return 0;
	if (code == 0xFF)
		return max_current;
	/* Segment 1: Code 0-30 */
	if (code <= TORCH_SEG1_MAX_CODE) {
		current_ua = min_current + code * TORCH_SLOPE1;
		return current_ua;
	}

	/* Segment 2: Code 31-255 */
	current_ua = TORCH_BASE2 + (code * TORCH_SLOPE2);

	/* Clamp to maximum current */
	if (current_ua > max_current)
		return max_current;
	return current_ua;
}

/**
 * sgm37864_current_to_flash_code - Convert current to flash brightness code
 * @current_ua: Current in microamperes
 *
 * Return: Brightness code (0-255)
 */
static u8 sgm37864_current_to_flash_code(u32 current_ua)
{
	u8 code;
	u32 seg1_max_current, seg2_current;

	/* Check current range */
	if (current_ua < FLASH_MIN_CURRENT)
		return 0;
	if (current_ua > FLASH_MAX_CURRENT)
		return 0xFF;
	/* Segment 1: Code 0-30 */
	seg1_max_current = FLASH_SEG1_MAX_CODE * FLASH_SLOPE1 + FLASH_MIN_CURRENT;

	if (current_ua <= seg1_max_current) {
		/* Manual rounding: (x + divisor/2) / divisor */
		code = (current_ua - FLASH_MIN_CURRENT + FLASH_SLOPE1 / 2) / FLASH_SLOPE1;
		return code;
	}

	seg2_current = current_ua - FLASH_BASE2;
	code = min(((seg2_current + FLASH_SLOPE2 / 2) / FLASH_SLOPE2), (0xFF));

	return code;
}

/**
 * sgm37864_torch_brightness_set - Set torch brightness
 * @led_cdev: LED class device
 * @brightness: Brightness level (0-255)
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_torch_brightness_set(struct led_classdev *led_cdev,
					 enum led_brightness brightness)
{
	struct led_classdev_flash *fled_cdev = lcdev_to_flcdev(led_cdev);
	struct sgm37864_led *led = flcdev_to_sgm37864_led(fled_cdev);
	struct sgm37864 *priv = flcdev_to_sgm37864(fled_cdev);
	//u8 brightness_code;
	u32 iled_tor_sel;
	//u32 target_current_ua;
	int ret = 0;

	mutex_lock(&priv->lock);

	dev_dbg(priv->dev, "LED%d Torch: %s, brightness: %u",
			    led->channel, brightness > LED_OFF ? "Enable" : "Disable",
			    brightness);

	if (brightness > 0) {
		if (!led->enabled) {
			ret = sgm37864_power_up(priv);
			if (ret) {
				dev_err(priv->dev, "LED%d Torch: Power up failed: %d",
						    led->channel, ret);
				goto out_unlock;
			}
		}

		/* Convert LED brightness (0-255) to target current */
		//target_current_ua = (brightness * led->max_torch_current) / LED_FULL;
		ret = sgm37864_read_field(priv, REG_ILED_TOR_SEL, &iled_tor_sel);
		if (ret) {
			dev_err(priv->dev, "LED%d Torch: Read ILED_TOR_SEL failed: %d",
					    led->channel, ret);
			goto out_power_down;
		}

		//brightness_code = sgm37864_current_to_torch_code(target_current_ua, iled_tor_sel);

		//dev_dbg(priv->dev, "LED%d Torch: brightness %d -> current %duA, code %d",
		//		    led->channel, brightness, target_current_ua, brightness_code);

		ret = sgm37864_set_torch_brightness(priv, led->channel, brightness);
		if (ret) {
			dev_err(priv->dev, "LED%d Torch: Set torch brightness failed: %d",
					    led->channel, ret);
			goto out_power_down;
		}

		ret = sgm37864_set_led_mode(priv, SGM37864_MODE_TORCH);
		if (ret) {
			dev_err(priv->dev, "LED%d Torch: Set torch mode failed: %d",
					    led->channel, ret);
			goto out_disable_led;
		}

		ret = sgm37864_enable_led(priv, led->channel, true);
		if (ret) {
			dev_err(priv->dev, "LED%d Torch: Enable failed: %d",
					    led->channel, ret);
			goto out_set_standby;
		}

		led->torch_active = true;
		led->enabled = true;

		dev_dbg(priv->dev, "LED%d Torch: Enabled", led->channel);

	} else {
		if (!led->enabled) {
			dev_warn(priv->dev, "LED%d Torch: Not enable", led->channel);
			goto out_unlock;
		}

		/* Turn off torch */
		ret = sgm37864_set_led_mode(priv, SGM37864_MODE_STANDBY);
		if (ret) {
			dev_err(priv->dev, "LED%d Torch: Set standby mode failed: %d",
					    led->channel, ret);
			goto out_unlock;
		}

		ret = sgm37864_enable_led(priv, led->channel, false);
		if (ret) {
			dev_err(priv->dev, "LED%d Torch: Disable failed: %d",
					    led->channel, ret);
			goto out_unlock;
		}

		led->torch_active = false;
		led->enabled = false;

		sgm37864_power_down(priv);

		dev_dbg(priv->dev, "LED%d Torch: Disabled", led->channel);
	}

	goto out_unlock;

/* Error handling paths for torch enable */
out_set_standby:
	sgm37864_set_led_mode(priv, SGM37864_MODE_STANDBY);
out_disable_led:
	sgm37864_enable_led(priv, led->channel, false);
out_power_down:
	sgm37864_power_down(priv);
out_unlock:
	mutex_unlock(&priv->lock);
	return ret;
}

/**
 * sgm37864_flash_brightness_set - Set flash brightness using framework structure
 * @fled_cdev: Flash LED class device
 * @brightness: Brightness in microamperes from framework
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_flash_brightness_set(struct led_classdev_flash *fled_cdev, u32 brightness)
{
	struct sgm37864_led *led = flcdev_to_sgm37864_led(fled_cdev);
	struct sgm37864 *priv = flcdev_to_sgm37864(fled_cdev);
	u8 brightness_code;
	int ret = 0;

	mutex_lock(&priv->lock);

	/* brightness parameter is current in microamperes from framework */
	//dev_dbg(priv->dev, "LED%d: Set flash current %d uA", led->channel, brightness);

	/* Framework already validates against min/max, but we ensure consistency */
	if (brightness > fled_cdev->brightness.max)
		brightness = fled_cdev->brightness.max;
	if (brightness < fled_cdev->brightness.min)
		brightness = fled_cdev->brightness.min;
	/* Update framework structure value */
	fled_cdev->brightness.val = brightness;

	/* If flash is active, update hardware immediately */
	if (led->flash_active) {
		brightness_code = sgm37864_current_to_flash_code(brightness);

		ret = sgm37864_set_flash_brightness(priv, led->channel, brightness_code);
		if (ret) {
			dev_err(priv->dev, "LED%d: Set flash brightness failed: %d",
					    led->channel, ret);
			goto out;
		}

		dev_dbg(priv->dev, "LED%d: Update active flash: current %duA, code %d",
				    led->channel, brightness, brightness_code);
	} else {
		dev_dbg(priv->dev, "LED%d: Cache flash current %duA (hardware update deferred)",
				    led->channel, brightness);
	}

out:
	mutex_unlock(&priv->lock);
	return ret;
}

/**
 * sgm37864_flash_brightness_get - Get flash brightness from framework structure
 * @fled_cdev: Flash LED class device
 * @brightness: Pointer to store brightness value
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_flash_brightness_get(struct led_classdev_flash *fled_cdev, u32 *brightness)
{
	struct sgm37864_led *led = flcdev_to_sgm37864_led(fled_cdev);
	struct sgm37864 *priv = flcdev_to_sgm37864(fled_cdev);
	unsigned int flash_code;
	u32 actual_current;
	int ret = 0;

	mutex_lock(&priv->lock);

	/* If flash not active, return value from framework structure */
	if (!led->flash_active) {
		*brightness = fled_cdev->brightness.val;
		dev_dbg(priv->dev, "LED%d: Get cached flash current %duA",
				    led->channel, *brightness);
		goto out;
	}

	/* Read current flash code from hardware */
	ret = sgm37864_read_field(priv,
		(led->channel == 0) ? REG_LED1_FLASH : REG_LED2_FLASH,
		&flash_code);
	if (ret) {
		dev_err(priv->dev, "LED%d: Read flash brightness failed: %d", led->channel, ret);
		*brightness = fled_cdev->brightness.val;
		goto out;
	}

	/* Convert code to actual current */
	actual_current = (flash_code <= FLASH_SEG1_MAX_CODE) ?
		(flash_code * FLASH_SLOPE1 + FLASH_MIN_CURRENT) :
		(flash_code * FLASH_SLOPE2 + FLASH_BASE2);

	/* Clamp to valid current range */
	if (actual_current > FLASH_MAX_CURRENT)
		actual_current = FLASH_MAX_CURRENT;
	if (actual_current < FLASH_MIN_CURRENT)
		actual_current = FLASH_MIN_CURRENT;
	*brightness = actual_current;

	/* Update framework structure value */
	fled_cdev->brightness.val = actual_current;

	dev_dbg(priv->dev, "LED%d: Get actual flash current %duA (code %d)",
			    led->channel, *brightness, flash_code);

out:
	mutex_unlock(&priv->lock);
	return ret;
}

/**
 * sgm37864_flash_strobe_set - Set flash strobe state
 * @fled_cdev: Flash LED class device
 * @state: true to enable strobe, false to disable
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_flash_strobe_set(struct led_classdev_flash *fled_cdev, bool state)
{
	struct sgm37864_led *led = flcdev_to_sgm37864_led(fled_cdev);
	struct sgm37864 *priv = flcdev_to_sgm37864(fled_cdev);
	int ret = 0;
	u8 brightness_code;
	u8 timeout_code;

	mutex_lock(&priv->lock);

	if (state) {
		if (led->enabled) {
			dev_err(priv->dev, "LED%d has enabled %s mode", led->channel,
			led->torch_active ? "torch" :
			(led->flash_active ? "flash" : "unkonwn"));
			ret = -ENODEV;
			goto out_unlock;
		}

		ret = sgm37864_power_up(priv);
		if (ret) {
			dev_err(priv->dev, "LED%d Flash: Power up failed: %d", led->channel, ret);
			goto out_unlock;
		}

		/* Convert current from framework structure to flash code */
		brightness_code = sgm37864_current_to_flash_code(fled_cdev->brightness.val);
		//dev_dbg(priv->dev, "LED%d Flash: brightness %duA -> code %d",
		//		    led->channel, fled_cdev->brightness.val, brightness_code);
		ret = sgm37864_set_flash_brightness(priv, led->channel, brightness_code);
		if (ret)
			goto out_power_down;
		/* Use timeout from framework structure */
		timeout_code = (fled_cdev->timeout.val <= 40) ? 0 :
			      (fled_cdev->timeout.val >= 1600) ? 15 :
			      (fled_cdev->timeout.val - 40) / 100;
		ret = sgm37864_write_field(priv, REG_FLASH_TIMEOUT, timeout_code);
		if (ret)
			goto out_disable_led;
		ret = sgm37864_set_led_mode(priv, SGM37864_MODE_FLASH);
		if (ret)
			goto out_disable_led;
		ret = sgm37864_enable_led(priv, led->channel, true);
		if (ret)
			goto out_set_standby;
		led->flash_active = true;
		led->enabled = true;

		mod_timer(&priv->powerdown_timer,
			   jiffies + usecs_to_jiffies(fled_cdev->timeout.val));

		dev_dbg(priv->dev, "LED%d Flash: Enabled: current %duA, code %d, timeout %dms",
				    led->channel, fled_cdev->brightness.val, brightness_code,
				    fled_cdev->timeout.val / 1000);

	} else {
		if (!led->enabled) {
			dev_err(priv->dev, "LED%d Flash: Not enable, in %s mode",
					    led->channel, led->torch_active ? "torch" :
					    (led->flash_active ? "flash" : "unkonwn"));
			ret = -EINVAL;
			goto out_unlock;
		}

		ret = sgm37864_set_led_mode(priv, SGM37864_MODE_STANDBY);
		if (ret) {
			dev_err(priv->dev, "LED%d Flash: Set standby mode failed: %d",
					    led->channel, ret);
			goto out_unlock;
		}

		ret = sgm37864_enable_led(priv, led->channel, false);
		if (ret) {
			dev_err(priv->dev, "LED%d Flash: Disable LED failed: %d",
					    led->channel, ret);
			goto out_unlock;
		}

		led->flash_active = false;
		led->enabled = false;

		#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
		timer_delete_sync(&priv->powerdown_timer);
		#else
		del_timer_sync(&priv->powerdown_timer);
		#endif

		sgm37864_power_down(priv);

		dev_dbg(priv->dev, "LED%d Flash: Disabled", led->channel);
	}

	goto out_unlock;

/* Error handling paths for flash enable */
out_set_standby:
	sgm37864_set_led_mode(priv, SGM37864_MODE_STANDBY);
out_disable_led:
	sgm37864_enable_led(priv, led->channel, false);
out_power_down:
	sgm37864_power_down(priv);
out_unlock:
	mutex_unlock(&priv->lock);
	return ret;
}

/**
 * sgm37864_flash_strobe_get - Get flash strobe state
 * @fled_cdev: Flash LED class device
 * @state: Pointer to store strobe state
 *
 * Return: 0 on success
 */
static int sgm37864_flash_strobe_get(struct led_classdev_flash *fled_cdev, bool *state)
{
	struct sgm37864_led *led = flcdev_to_sgm37864_led(fled_cdev);
	*state = led->flash_active;
	return 0;
}

/**
 * sgm37864_flash_timeout_set - Set flash timeout using framework structure
 * @fled_cdev: Flash LED class device
 * @timeout: Timeout in microseconds from framework
 *
 * Return: 0 on success
 */
static int sgm37864_flash_timeout_set(struct led_classdev_flash *fled_cdev, u32 timeout)
{
	struct sgm37864_led *led = flcdev_to_sgm37864_led(fled_cdev);
	struct sgm37864 *priv = flcdev_to_sgm37864(fled_cdev);
	int ret = 0;
	u8 timeout_code;

	/* Framework already validates against min/max, but we ensure consistency */
	if (timeout > fled_cdev->timeout.max)
		timeout = fled_cdev->timeout.max;
	if (timeout < fled_cdev->timeout.min)
		timeout = fled_cdev->timeout.min;
	timeout_code = (timeout <= 40) ? 0 :
		      (timeout >= 1600) ? 15 :
		      (timeout - 40) / 100;

	mutex_lock(&priv->lock);
	/* Update framework structure value */
	fled_cdev->timeout.val = timeout;
	if (led->flash_active) {
		ret = sgm37864_write_field(priv, REG_FLASH_TIMEOUT, timeout_code);
		if (ret)
			dev_err(priv->dev, "LED%d: Set flash timeout failed: %d",
					    led->channel, ret);
		else
			dev_dbg(priv->dev, "LED%d: Update active flash: timeout %dms, code %d",
					    led->channel, timeout, timeout_code);
	} else {
		dev_dbg(priv->dev, "LED%d: Cache flash timeout %dms (hardware update deferred)",
				    led->channel, timeout);
	}

	mutex_unlock(&priv->lock);

	return ret;
}

/**
 * sgm37864_flash_fault_get - Get flash fault status
 * @fled_cdev: Flash LED class device
 * @fault: Pointer to store fault status
 *
 * Return: 0 on success
 */
static int sgm37864_flash_fault_get(struct led_classdev_flash *fled_cdev, u32 *fault)
{
	*fault = 0;
	return 0;
}

/* Flash operations structure */
static const struct led_flash_ops sgm37864_flash_ops = {
	.flash_brightness_set = sgm37864_flash_brightness_set,
	.flash_brightness_get = sgm37864_flash_brightness_get,
	.strobe_set = sgm37864_flash_strobe_set,
	.strobe_get = sgm37864_flash_strobe_get,
	.timeout_set = sgm37864_flash_timeout_set,
	.fault_get = sgm37864_flash_fault_get,
};

#if IS_ENABLED(CONFIG_XRING_ISP_FLASH)
static enum led_brightness sgm37864_xflash_intensity_to_led_brightness(
					struct xrisp_flash *xrisp_flash, s32 intensity)
{
	struct led_classdev_flash *fled_cdev = xrisp_flash->fled_cdev;
	struct sgm37864_led *led = flcdev_to_sgm37864_led(fled_cdev);
	struct sgm37864 *priv = flcdev_to_sgm37864(fled_cdev);
	u32 iled_tor_sel = 0;
	u8 brightness_code;
	int ret;

	if (led->enabled) {
		ret = sgm37864_read_field(priv, REG_ILED_TOR_SEL, &iled_tor_sel);
		if (ret)
			dev_err(priv->dev, "Read ILED_TOR_SEL failed: %d", ret);
	}

	brightness_code = sgm37864_current_to_torch_code(intensity, iled_tor_sel);

	dev_dbg(priv->dev, "LED%d Torch: current %duA -> brightness code %d",
			    led->channel, intensity, brightness_code);

	return brightness_code;
}

static s32 sgm37864_xflash_led_brightness_to_intensity(struct xrisp_flash *xrisp_flash,
						enum led_brightness brightness)
{
	struct led_classdev_flash *fled_cdev = xrisp_flash->fled_cdev;
	struct sgm37864_led *led = flcdev_to_sgm37864_led(fled_cdev);
	struct sgm37864 *priv = flcdev_to_sgm37864(fled_cdev);
	u32 iled_tor_sel = 0;
	s32 intensity;
	int ret;

	if (led->enabled) {
		ret = sgm37864_read_field(priv, REG_ILED_TOR_SEL, &iled_tor_sel);
		if (ret)
			dev_err(priv->dev, "Read ILED_TOR_SEL failed: %d", ret);
	}

	intensity = sgm37864_torch_code_to_current(brightness, iled_tor_sel);

	dev_dbg(priv->dev, "LED%d Torch: brightness code %d -> current %duA",
			    led->channel, brightness, intensity);

	return intensity;
}

static const struct xrisp_flash_ops sgm37864_xflash_ops = {
	.intensity_to_led_brightness = sgm37864_xflash_intensity_to_led_brightness,
	.led_brightness_to_intensity = sgm37864_xflash_led_brightness_to_intensity,
};
#endif

/**
 * sgm37864_powerdown_timer - Power down timer callback
 * @t: Timer structure
 */
static void sgm37864_powerdown_timer(struct timer_list *t)
{
#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
	struct sgm37864 *priv = timer_container_of((priv), (t), powerdown_timer);
#else
	struct sgm37864 *priv = from_timer((priv), (t), powerdown_timer);
#endif

	schedule_work(&priv->powerdown_work);
}

/**
 * sgm37864_powerdown_work_handler - Power down work handler
 * @work: Work structure
 */
static void sgm37864_powerdown_work_handler(struct work_struct *work)
{
	struct sgm37864 *priv = container_of(work, struct sgm37864, powerdown_work);
	int i;

	mutex_lock(&priv->lock);

	for (i = 0; i < SGM37864_MAX_LEDS; i++) {
		if (priv->leds[i].present && priv->leds[i].flash_active) {
			sgm37864_set_led_mode(priv, SGM37864_MODE_STANDBY);
			sgm37864_enable_led(priv, i, false);
			priv->leds[i].flash_active = false;
			priv->leds[i].enabled = false;
			sgm37864_power_down(priv);
			dev_dbg(priv->dev, "LED%d Flash: Timeout", i);
		}
	}

	mutex_unlock(&priv->lock);
}

/**
 * sgm37864_parse_dt - Parse device tree configuration into Linux framework structures
 * @priv: Device private data
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_parse_dt(struct sgm37864 *priv)
{
	struct device *dev = priv->dev;
	struct device_node *node = dev->of_node;
	struct device_node *child;
	int ret = 0;
	u32 reg;
	u32 max_torch_current, max_flash_current, max_timeout;

	dev_dbg(dev, "Parsing device tree configuration into framework structures");

	/* Initialize all LEDs as not present */
	for (reg = 0; reg < SGM37864_MAX_LEDS; reg++)
		priv->leds[reg].present = false;

	priv->num_leds = 0;

	/* Parse each LED child node */
	for_each_child_of_node(node, child) {
		ret = of_property_read_u32(child, "reg", &reg);
		if (ret) {
			dev_err(dev, "Failed to get reg property");
			continue;
		}

		if (reg >= SGM37864_MAX_LEDS) {
			dev_err(dev, "Invalid reg value: %u", reg);
			continue;
		}

		priv->leds[reg].channel = reg;
		priv->leds[reg].present = true;
		priv->leds[reg].init_data.fwnode = of_fwnode_handle(child);
		priv->num_leds++;
#if IS_ENABLED(CONFIG_XRING_ISP_FLASH)
		priv->leds[reg].xflash_init_data.fwnode = of_fwnode_handle(child);
#endif

		/* Read configuration directly into framework structures */

		/* Read torch current limit */
		ret = of_property_read_u32(child, "led-max-microamp", &max_torch_current);
		if (ret) {
			dev_warn(dev, "No led-max-microamp for LED%d, using default", reg);
			max_torch_current = TORCH_MAX_CURRENT0; /* Default 510mA */
		}

		/* Read flash current limit */
		ret = of_property_read_u32(child, "flash-max-microamp", &max_flash_current);
		if (ret) {
			dev_warn(dev, "No flash-max-microamp for LED%d, using default", reg);
			max_flash_current = FLASH_MAX_CURRENT; /* Default 2A */
		}

		/* Read timeout setting */
		ret = of_property_read_u32(child, "flash-max-timeout-us", &max_timeout);
		if (ret) {
			dev_warn(dev, "No flash-max-timeout-us for LED%d, using default", reg);
			max_timeout = FLASH_MAX_TIMEOUT; /* Default 1600ms */
		}

		/* Store the values for later use in register_leds */
		priv->leds[reg].max_torch_current = max_torch_current;
		priv->leds[reg].max_flash_current = max_flash_current;
		priv->leds[reg].max_timeout = max_timeout;

		dev_dbg(dev, "LED%d: torch=%duA, flash=%duA, timeout=%dus",
			      reg, max_torch_current, max_flash_current, max_timeout);
	}

	if (priv->num_leds == 0)
		dev_warn(dev, "No LEDs defined in device tree");
	dev_dbg(dev, "Found %d LED(s) in device tree", priv->num_leds);

	return 0;
}

/**
 * sgm37864_register_leds - Register LED devices with framework structures
 * @priv: Device private data
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_register_leds(struct sgm37864 *priv)
{
	struct device *dev = priv->dev;
	struct led_classdev *led_cdev;
	struct led_classdev_flash *fled_cdev;
#if IS_ENABLED(CONFIG_XRING_ISP_FLASH)
	struct xrisp_flash *xflash;
#endif
	struct sgm37864_led *led;
	int i, ret;

	static const char * const led_names[] = {
		"flash_0",
		"flash_1",
	};

	for (i = 0; i < ARRAY_SIZE(priv->leds) && i < ARRAY_SIZE(led_names); i++) {
		led = &priv->leds[i];

		/* Skip if LED not present */
		if (!led->present)
			continue;
		fled_cdev = &led->fled_cdev;
		led_cdev = &fled_cdev->led_cdev;

		/* Basic LED configuration using framework structures */
		led_cdev->name = led_names[i];
		led_cdev->brightness_set_blocking = sgm37864_torch_brightness_set;
		led_cdev->max_brightness = LED_FULL; /* Torch uses 0-255 brightness scale */
		led_cdev->flags = LED_DEV_CAP_FLASH;

		/* Flash brightness settings in microamperes - using framework structure */
		/* Use values from device tree */
		fled_cdev->brightness.min = FLASH_MIN_CURRENT;      /* 9.45mA minimum */
		fled_cdev->brightness.max = led->max_flash_current; /* From device tree */
		fled_cdev->brightness.step = 1;                     /* 1uA step for fine control */
		fled_cdev->brightness.val = fled_cdev->brightness.max; /* Default to maximum */

		/* Timeout settings in microseconds - using framework structure */
		/* Use values from device tree */
		fled_cdev->timeout.min = 40;                        /* 40ms minimum */
		fled_cdev->timeout.max = led->max_timeout;          /* From device tree */
		fled_cdev->timeout.step = 1;                        /* 1us step */
		fled_cdev->timeout.val = fled_cdev->timeout.max;    /* Default to maximum */

		/* Set flash operations */
		fled_cdev->ops = &sgm37864_flash_ops;

		ret = devm_led_classdev_flash_register_ext(dev, fled_cdev, &led->init_data);
		if (ret) {
			dev_err(dev, "Failed to register flash LED %d: %d", i, ret);
			return ret;
		}
#if IS_ENABLED(CONFIG_XRING_ISP_FLASH)
		xflash = &led->xflash;
		xflash->fled_cdev = fled_cdev;
		xflash->led_cdev = led_cdev;
		xflash->ops = &sgm37864_xflash_ops;
		ret = xrisp_devm_flash_register(dev, xflash, &led->xflash_init_data);
		if (ret) {
			dev_err(dev, "Failed to register xrisp flash LED %d: %d", i, ret);
			return ret;
		}
#endif
		dev_dbg(dev, "Registered LED%d: %s (flash_max=%duA, timeout_max=%dus)",
			i, led_names[i], led->max_flash_current, led->max_timeout);
	}

	return 0;
}

/* Debugfs functions */
static ssize_t sgm37864_reg_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct sgm37864 *priv = file->private_data;
	unsigned int val;
	int ret;
	char tmp[32];
	int len;

	if (!priv)
		return -ENODEV;

	mutex_lock(&priv->lock);
	if (atomic_read(&priv->power_count) <= 0) {
		dev_err(priv->dev, "device not power on");
		mutex_unlock(&priv->lock);
		return -ENODEV;
	}

	ret = regmap_read(priv->regmap, priv->reg_addr, &val);
	if (ret) {
		dev_err(priv->dev, "read reg 0x%02x fail %d", priv->reg_addr, ret);
		mutex_unlock(&priv->lock);
		return ret;
	}

	len = snprintf(tmp, sizeof(tmp), "reg[0x%02x] = 0x%02x\n", priv->reg_addr, val & 0xFF);
	mutex_unlock(&priv->lock);
	return simple_read_from_buffer(buf, count, ppos, tmp, len);
}

static ssize_t sgm37864_reg_write(struct file *file, const char __user *buf,
				  size_t count, loff_t *ppos)
{
	struct sgm37864 *priv = file->private_data;
	char kbuf[32];
	unsigned int reg, val;
	int num, ret;

	if (!priv)
		return -ENODEV;

	if (count >= sizeof(kbuf))
		return -EINVAL;

	if (copy_from_user(kbuf, buf, count))
		return -EFAULT;
	kbuf[count] = '\0';

	num = sscanf(kbuf, "%x %x", &reg, &val);
	if (num != 1 && num != 2)
		return -EINVAL;

	mutex_lock(&priv->lock);
	if (atomic_read(&priv->power_count) <= 0) {
		dev_err(priv->dev, "device not power on");
		mutex_unlock(&priv->lock);
		return -ENODEV;
	}

	if (num == 1) {
		priv->reg_addr = reg & 0xFF;
		dev_info(priv->dev, "set read reg addr = 0x%02x", priv->reg_addr);
	} else {
		ret = regmap_write(priv->regmap, reg & 0xFF, val & 0xFF);
		if (ret) {
			dev_err(priv->dev, "write reg 0x%02x fail %d", reg, ret);
			mutex_unlock(&priv->lock);
			return ret;
		}
		dev_info(priv->dev, "write reg[0x%02x] = 0x%02x", reg, val);
	}
	mutex_unlock(&priv->lock);

	return count;
}

static const struct file_operations sgm37864_reg_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = sgm37864_reg_read,
	.write = sgm37864_reg_write,
	.llseek = noop_llseek,
};

static ssize_t sgm37864_hwen_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct sgm37864 *priv = file->private_data;
	char tmp[32];
	int len;

	if (!priv)
		return -ENODEV;
	len = snprintf(tmp, sizeof(tmp), "power count: %d\n", atomic_read(&priv->power_count));
	return simple_read_from_buffer(buf, count, ppos, tmp, len);
}

static ssize_t sgm37864_hwen_write(struct file *file, const char __user *buf,
				   size_t count, loff_t *ppos)
{
	struct sgm37864 *priv = NULL;
	char kbuf[8];
	int val;

	if (file == NULL || file->private_data == NULL)
		return -ENODEV;
	priv = file->private_data;
	if (count >= sizeof(kbuf))
		return -EINVAL;

	if (copy_from_user(kbuf, buf, count))
		return -EFAULT;

	kbuf[count] = '\0';

	if (kstrtoint(kbuf, 0, &val))
		return -EINVAL;

	if (val)
		sgm37864_power_up(priv);
	else
		sgm37864_power_down(priv);
	return count;
}

static const struct file_operations sgm37864_hwen_fops = {
	.owner = THIS_MODULE,
	.open  = simple_open,
	.read  = sgm37864_hwen_read,
	.write = sgm37864_hwen_write,
	.llseek = noop_llseek,
};

/* Sysfs probe status attribute */
static ssize_t probe_status_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct sgm37864 *priv = dev_get_drvdata(dev->parent);

	if (!priv)
		return -ENODEV;

	return snprintf(buf, PAGE_SIZE, "probe_status: success\n"
						"device_name: sgm37864\n"
						"num_leds: %d\n"
						"driver_version: 1.0\n",
						priv->num_leds);
}

static DEVICE_ATTR_RO(probe_status);

/**
 * sgm37864_probe - Probe function
 * @client: I2C client
 *
 * Return: 0 on success, negative error code on failure
 */
static int sgm37864_probe(struct i2c_client *client)
{
	int ret = 0;
	struct sgm37864 *priv;

	priv = devm_kzalloc(&client->dev, sizeof(struct sgm37864), GFP_KERNEL);
	if (!priv)
		return -ENOMEM;
	dev_set_drvdata(&client->dev, priv);
	atomic_set(&priv->power_count, 0);
	mutex_init(&priv->lock);
	priv->client = client;
	priv->dev = &client->dev;

	/* Parse device tree configuration into framework structures */
	ret = sgm37864_parse_dt(priv);
	if (ret) {
		dev_err(&client->dev, "DT parsing failed: %d", ret);
		return ret;
	}

	priv->regmap = devm_regmap_init_i2c(client, &sgm37864_regmap_cfg);
	if (IS_ERR(priv->regmap)) {
		dev_err(&client->dev, "regmap init fail %ld", PTR_ERR(priv->regmap));
		return PTR_ERR(priv->regmap);
	}

	ret = sgm37864_init_reg_fields(priv);
	if (ret) {
		dev_err(&client->dev, "Failed to init register fields: %d", ret);
		return ret;
	}

	priv->pinctrl = devm_pinctrl_get(priv->dev);
	if (IS_ERR(priv->pinctrl)) {
		dev_err(&client->dev, "pinctrl get fail %ld", PTR_ERR(priv->pinctrl));
		return PTR_ERR(priv->pinctrl);
	}

	priv->state_default = pinctrl_lookup_state(priv->pinctrl, "default");
	if (IS_ERR(priv->state_default)) {
		dev_err(&client->dev, "pinctrl default get fail %ld", PTR_ERR(priv->state_default));
		return PTR_ERR(priv->state_default);
	}

	priv->state_sleep = pinctrl_lookup_state(priv->pinctrl, "sleep");
	if (IS_ERR(priv->state_sleep)) {
		dev_err(&client->dev, "pinctrl sleep get fail %ld", PTR_ERR(priv->state_sleep));
		return PTR_ERR(priv->state_sleep);
	}

	ret = pinctrl_select_state(priv->pinctrl, priv->state_sleep);
	if (ret < 0) {
		dev_err(&client->dev, "pinctrl set sleep state fail %d", ret);
		return ret;
	}

	timer_setup(&priv->powerdown_timer, sgm37864_powerdown_timer, 0);
	INIT_WORK(&priv->powerdown_work, sgm37864_powerdown_work_handler);

	priv->debugfs_dir = debugfs_create_dir("sgm37864", NULL);
	if (!priv->debugfs_dir) {
		dev_err(&client->dev, "create debugfs dir fail");
		return -ENOMEM;
	}
	debugfs_create_file("reg", 0644, priv->debugfs_dir, priv, &sgm37864_reg_fops);
	debugfs_create_file("hwen", 0644, priv->debugfs_dir, priv, &sgm37864_hwen_fops);

	ret = sgm37864_register_leds(priv);
	if (ret) {
		dev_err(&client->dev, "Failed to register LEDs: %d", ret);
		goto err_cleanup;
	}

	/* Create probe status device node */
	priv->probe_status_class = class_create("sgm37864");
	if (IS_ERR(priv->probe_status_class)) {
		dev_err(&client->dev, "Failed to create device class");
		goto err_cleanup;
	}

	priv->probe_status_dev = device_create(priv->probe_status_class, &client->dev, MKDEV(0, 0), priv, "probe_status");
	if (IS_ERR(priv->probe_status_dev)) {
		dev_err(&client->dev, "Failed to create probe_status device");
		goto err_class_destroy;
	}

	ret = device_create_file(priv->probe_status_dev, &dev_attr_probe_status);
	if (ret) {
		dev_err(&client->dev, "Failed to create probe_status attribute");
		goto err_device_destroy;
	}

	dev_info(&client->dev, "sgm37864 probe success");

	return 0;

err_device_destroy:
	device_destroy(priv->probe_status_class, MKDEV(0, 0));
err_class_destroy:
	class_destroy(priv->probe_status_class);

err_cleanup:
	debugfs_remove(priv->debugfs_dir);
	return ret;
}

/**
 * sgm37864_remove - Remove function
 * @client: I2C client
 */
static void sgm37864_remove(struct i2c_client *client)
{
	struct sgm37864 *priv;
	int ret = 0;

	dev_info(&client->dev, "sgm37864 remove");

	priv = dev_get_drvdata(&client->dev);
	if (!priv) {
		dev_warn(&client->dev, "drvdata is NULL");
		return;
	}

#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
	timer_delete_sync(&priv->powerdown_timer);
#else
	del_timer_sync(&priv->powerdown_timer);
#endif
	cancel_work_sync(&priv->powerdown_work);

	ret = pinctrl_select_state(priv->pinctrl, priv->state_sleep);
	if (ret)
		dev_warn(&client->dev, "pinctrl set sleep state fail %d", ret);

	/* Remove probe status device */
	if (priv->probe_status_dev)
		device_destroy(priv->probe_status_class, MKDEV(0, 0));

	if (priv->probe_status_class)
		class_destroy(priv->probe_status_class);

	debugfs_remove(priv->debugfs_dir);

	dev_info(&client->dev, "sgm37864 remove done");
}

/* Device ID table */
static const struct i2c_device_id sgm37864_id_table[] = {
	{"xring,sgm37864", 0},
	{ }
};
MODULE_DEVICE_TABLE(i2c, sgm37864_id_table);

/* Device tree match table */
static const struct of_device_id sgm37864_dt_match[] = {
	{ .compatible = "xring,sgm37864", },
	{ },
};
MODULE_DEVICE_TABLE(of, sgm37864_dt_match);

/* Driver definition */
static struct i2c_driver sgm37864_driver = {
	.id_table = sgm37864_id_table,
	.probe  = sgm37864_probe,
	.remove = sgm37864_remove,
	.driver = {
		.owner = THIS_MODULE,
		.name = "sgm37864",
		.of_match_table = sgm37864_dt_match,
	},
};

module_i2c_driver(sgm37864_driver);

MODULE_AUTHOR("zhenbin <zhenbin@xiaomi.com>");
MODULE_DESCRIPTION("sgm37864 led flash driver");
MODULE_LICENSE("GPL v2");
