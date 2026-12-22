// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include <linux/device.h>
#include <linux/err.h>
#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/regmap.h>
#include <linux/version.h>
#include <sound/pcm.h>
#include <sound/soc.h>

#include "xring-haptic.h"

#define XRING_HAPTIC_DRV_NAME "xring-haptic"

static struct xring_haptic_priv xring_haptic_pdata;

#define XRING_HAPTIC_FORMATS (SNDRV_PCM_FMTBIT_S16_LE |\
		SNDRV_PCM_FMTBIT_S24_LE |\
		SNDRV_PCM_FMTBIT_S24_3LE | SNDRV_PCM_FMTBIT_S32_LE)

static struct snd_soc_dai_driver xring_haptic_dai[] = {
	{
		.name = "xring-spk",
		.id = 1,
		.playback = {
			.stream_name = "PA Playback",
			.channels_min = 1,
			.channels_max = 8,
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = XRING_HAPTIC_FORMATS,
		},
		.capture = {
			.stream_name = "PA Capture",
			.channels_min = 1,
			.channels_max = 8,
			.rates = (SNDRV_PCM_RATE_8000_384000|
					SNDRV_PCM_RATE_KNOT),
			.formats = XRING_HAPTIC_FORMATS,
		},
	},
};

static const struct snd_soc_component_driver soc_haptic_dev_xring = {
	.name = XRING_HAPTIC_DRV_NAME,
};

static const struct of_device_id xring_haptic_of_match[] = {
	{ .compatible = "cirrus,cs40l26a",   .data = (void *)XR_CS40L26  },
	{ .compatible = "foursemi,fshaptic",   .data = (void *)XR_FS3001  },
	{ .compatible = "awinic,haptic_hv",   .data = (void *)XR_AW86938  },
	{}
};

static int xring_haptic_i2c_probe(struct i2c_client *i2c)
{
	struct xring_haptic_priv *xring_haptic = &xring_haptic_pdata;
	struct device *dev = &i2c->dev;
	const void *of_data;
	unsigned long type;
	static u32 init_count = 0;
	int ret = -1;
	const struct i2c_device_id *id = i2c_client_get_device_id(i2c);

	xring_haptic->dev = dev;
	if (xring_haptic->dev == NULL)
		return -ENOMEM;

	dev_set_drvdata(dev, xring_haptic);

	of_data = of_device_get_match_data(&i2c->dev);
	if (of_data)
		type = (unsigned long)of_data;
	else
		type = id->driver_data;

	switch (type) {
	case XR_CS40L26:
		dev_info(dev, "cs40l26 info filling\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_CS40L26))
			ret = cs40l26_i2c_probe(i2c, id);
		break;
	case XR_FS3001:
		dev_info(dev, "fs3001 info filling\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_FS3001))
			ret = foursemi_i2c_probe(i2c, id);
		break;
	case XR_AW86938:
		dev_info(dev, "aw86938 info filling\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_AW86938))
			ret = aw_i2c_probe(i2c);
		break;
	default:
		dev_info(dev, "none haptic info filling\n");
		ret = -1;
		break;
	}

	if (ret && (init_count < HAPTIC_INIT_MAX_COUNT)) {
		init_count++;
		ret = -EPROBE_DEFER;
		return ret;
	}

	dev_info(dev, "ret = %d\n", ret);
	if (ret) {
		dev_err(dev, "add dummy haptic\n");
		xring_haptic->component =
			(const struct snd_soc_component_driver *)&soc_haptic_dev_xring;
		xring_haptic->dai_driver = (struct snd_soc_dai_driver *)&xring_haptic_dai;
		xring_haptic->num_dai = ARRAY_SIZE(xring_haptic_dai);

		ret = snd_soc_register_component(xring_haptic->dev,
						xring_haptic->component,
						xring_haptic->dai_driver,
						xring_haptic->num_dai);

		if (ret < 0) {
			dev_err(dev, "Failed to register dummy haptic: %d\n", ret);
			return ret;
		}
	}

	return ret;
}

void xring_haptic_i2c_remove(struct i2c_client *i2c)
{
	struct device *dev = &i2c->dev;
	const void *of_data;
	unsigned long type;
	const struct i2c_device_id *id = i2c_client_get_device_id(i2c);

	of_data = of_device_get_match_data(&i2c->dev);
	if (of_data)
		type = (unsigned long)of_data;
	else
		type = id->driver_data;

	switch (type) {
	case XR_CS40L26:
		dev_info(dev, "cs40l26 remove\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_CS40L26))
			cs40l26_i2c_remove(i2c);
		break;
	case XR_FS3001:
		dev_info(dev, "fs3001 info filling\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_FS3001))
			foursemi_i2c_remove(i2c);
		break;
	case XR_AW86938:
		dev_info(dev, "aw86938 info filling\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_AW86938))
			aw_remove(i2c);
		break;
	default:
		dev_info(dev, "none haptic remove\n");
		}
}

static const struct i2c_device_id xring_haptic_i2c_id[] = {
	{ "cs40l26",  XR_CS40L26 },
	{ "fshaptic",  XR_FS3001 },
	{ "haptic_hv",  XR_AW86938 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, xring_haptic_i2c_id);

static int xring_haptic_suspend(struct device *dev)
{
	const void *of_data;
	unsigned long type;
	struct i2c_client *i2c = to_i2c_client(dev);
	const struct i2c_device_id *id = i2c_match_id(xring_haptic_i2c_id, i2c);

	of_data = of_device_get_match_data(dev);
	if (of_data)
		type = (unsigned long)of_data;
	else
		type = id->driver_data;

	switch (type) {
	case XR_CS40L26:
		dev_dbg(dev, "cs40l26 suspend\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_CS40L26))
			cs40l26_suspend(dev);
		break;
	case XR_AW86938:
		dev_dbg(dev, "aw86938 suspend\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_AW86938))
			aw_i2c_suspend(dev);
		break;
	default:
		dev_dbg(dev, "none haptic suspend\n");
		}
	return 0;
}

static int xring_haptic_resume(struct device *dev)
{
	const void *of_data;
	unsigned long type;
	struct i2c_client *i2c = to_i2c_client(dev);
	const struct i2c_device_id *id = i2c_match_id(xring_haptic_i2c_id, i2c);

	of_data = of_device_get_match_data(dev);
	if (of_data)
		type = (unsigned long)of_data;
	else
		type = id->driver_data;

	switch (type) {
	case XR_CS40L26:
		dev_dbg(dev, "cs40l26 resume\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_CS40L26))
			cs40l26_resume(dev);
		break;
	case XR_AW86938:
		dev_dbg(dev, "aw86938 resume\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_AW86938))
			aw_i2c_resume(dev);
		break;
	default:
		dev_dbg(dev, "none haptic resume\n");
		}

	return 0;
}

static int xring_haptic_sys_suspend(struct device *dev)
{
	const void *of_data;
	unsigned long type;
	struct i2c_client *i2c = to_i2c_client(dev);
	const struct i2c_device_id *id = i2c_match_id(xring_haptic_i2c_id, i2c);

	of_data = of_device_get_match_data(dev);
	if (of_data)
		type = (unsigned long)of_data;
	else
		type = id->driver_data;

	switch (type) {
	case XR_CS40L26:
		dev_dbg(dev, "cs40l26 sys_suspend\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_CS40L26))
			cs40l26_sys_suspend(dev);
		break;
	default:
		dev_dbg(dev, "none haptic sys_suspend\n");
		}

	return 0;
}

static int xring_haptic_sys_resume(struct device *dev)
{
	const void *of_data;
	unsigned long type;
	struct i2c_client *i2c = to_i2c_client(dev);
	const struct i2c_device_id *id = i2c_match_id(xring_haptic_i2c_id, i2c);

	of_data = of_device_get_match_data(dev);
	if (of_data)
		type = (unsigned long)of_data;
	else
		type = id->driver_data;

	switch (type) {
	case XR_CS40L26:
		dev_dbg(dev, "cs40l26 sys_resume\n");
		if (IS_ENABLED(CONFIG_XRING_HAPTIC_CS40L26))
			cs40l26_sys_resume(dev);
		break;
	default:
		dev_dbg(dev, "none haptic sys_resume\n");
		}

	return 0;
}

static int xring_haptic_sys_suspend_noirq(struct device *dev)
{
	const void *of_data;
	unsigned long type;
	struct i2c_client *i2c = to_i2c_client(dev);
	const struct i2c_device_id *id = i2c_match_id(xring_haptic_i2c_id, i2c);

	of_data = of_device_get_match_data(dev);
	if (of_data)
		type = (unsigned long)of_data;
	else
		type = id->driver_data;

	switch (type) {
	case XR_CS40L26:
		dev_dbg(dev, "cs40l26 sys_suspend_noirq\n");
		//cs40l26_sys_suspend_noirq(dev);
		break;
	default:
		dev_dbg(dev, "none haptic sys_suspend_noirq\n");
		}

	return 0;
}

static int xring_haptic_sys_resume_noirq(struct device *dev)
{
	const void *of_data;
	unsigned long type;
	struct i2c_client *i2c = to_i2c_client(dev);
	const struct i2c_device_id *id = i2c_match_id(xring_haptic_i2c_id, i2c);

	of_data = of_device_get_match_data(dev);
	if (of_data)
		type = (unsigned long)of_data;
	else
		type = id->driver_data;

	switch (type) {
	case XR_CS40L26:
		dev_dbg(dev, "cs40l26 sys_resume_noirq\n");
		//cs40l26_sys_resume_noirq(dev);
		break;
	default:
		dev_dbg(dev, "none haptic sys_resume_noirq\n");
		}

	return 0;
}

static const struct dev_pm_ops xring_haptic_pm_ops = {
	SET_RUNTIME_PM_OPS(xring_haptic_suspend, xring_haptic_resume, NULL)
	SET_SYSTEM_SLEEP_PM_OPS(xring_haptic_sys_suspend, xring_haptic_sys_resume)
	SET_NOIRQ_SYSTEM_SLEEP_PM_OPS(xring_haptic_sys_suspend_noirq, xring_haptic_sys_resume_noirq)
};

static struct i2c_driver xring_haptic = {
	.driver = {
		.name	= "xring-haptic",
		.of_match_table	= of_match_ptr(xring_haptic_of_match),
		.pm = &xring_haptic_pm_ops,
	},
	.probe		= xring_haptic_i2c_probe,
	.remove		= xring_haptic_i2c_remove,
	.id_table	= xring_haptic_i2c_id,
};

int xring_haptic_i2c_init(void)
{
	int ret;

	ret = i2c_register_driver(THIS_MODULE, &xring_haptic);
	if (IS_ENABLED(CONFIG_XRING_HAPTIC_CS40L26)) {
		cs40l26_codec_driver_init();
	} else if(IS_ENABLED(CONFIG_XRING_HAPTIC_AW86938)) {
		aw_i2c_init();
	}
	return ret;
}

void xring_haptic_i2c_exit(void)
{
	if (IS_ENABLED(CONFIG_XRING_HAPTIC_CS40L26)) {
		cs40l26_codec_driver_exit();
	} else if(IS_ENABLED(CONFIG_XRING_HAPTIC_AW86938)) {
		aw_i2c_exit();
	}
	i2c_del_driver(&xring_haptic);
}

MODULE_DESCRIPTION("Audio Third Haptic driver");
MODULE_LICENSE("GPL v2");
