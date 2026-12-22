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

#include <linux/of.h>
#include <linux/device.h>
#include <linux/stddef.h>
#include <linux/types.h>
#include <linux/of_device.h>
#include <linux/kernel.h>
#include <linux/atomic.h>
#include <linux/module.h>
#include <linux/regmap.h>
#include <linux/debugfs.h>
#include <linux/platform_device.h>
#include <linux/version.h>

#include "xr-audio-pinctrl.h"
#include "xr-audio-log.h"
#include "xr-dai-be.h"

struct audio_pinctrl_pdata *audio_pinctrl_p;

struct audio_pinctrl_pdata *xr_audio_pinctrl_pdata_get(void)
{
	return audio_pinctrl_p;
}

int xr_audio_pinctrl_func_set(struct audio_pinctrl_pdata *pinctrl_p,
	char *pinctrl_state)
{
	struct pinctrl_state *pinctrl_st = NULL;
	int ret = 0;

	pinctrl_st =
		pinctrl_lookup_state(pinctrl_p->pinctrl_t, pinctrl_state);
	if (IS_ERR_OR_NULL(pinctrl_st)) {
		AUD_LOG_ERR(AUD_COMM, "find state: %s failed", pinctrl_state);
		return PTR_ERR(pinctrl_st);
	}
	mutex_lock(&pinctrl_p->pinctrl_lock);

	ret = pinctrl_select_state(pinctrl_p->pinctrl_t, pinctrl_st);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "select state: %s switch failed",
			pinctrl_state);
		mutex_unlock(&pinctrl_p->pinctrl_lock);
		return ret;
	}
	mutex_unlock(&pinctrl_p->pinctrl_lock);
	AUD_LOG_DBG(AUD_COMM, "pin state %s audio pin set succes",
		pinctrl_state);
	return ret;
}

static int xr_audio_pinctrl_probe(struct platform_device *pdev)
{
	int rc = 0;

	audio_pinctrl_p =
		devm_kmalloc(&pdev->dev, sizeof(struct audio_pinctrl_pdata), GFP_KERNEL);
	if (audio_pinctrl_p == NULL) {
		AUD_LOG_ERR(AUD_COMM, "alloc audio_pinctrl_p failed, out of memory");
		return -ENOMEM;
	}
	memset(audio_pinctrl_p, 0, sizeof(struct audio_pinctrl_pdata));
	mutex_init(&audio_pinctrl_p->pinctrl_lock);
	audio_pinctrl_set_param_init();
	audio_pinctrl_p->dev = &pdev->dev;

	/* get pinctrl handle */
	audio_pinctrl_p->pinctrl_t = devm_pinctrl_get(&pdev->dev);
	if (IS_ERR_OR_NULL(audio_pinctrl_p->pinctrl_t)) {
		rc = PTR_ERR(audio_pinctrl_p->pinctrl_t);
		AUD_LOG_ERR(AUD_COMM, "get audio pinctrl fail, ret = %d.", rc);
	}

	if (audio_pinctrl_p->dev->of_node) {
		if (!of_property_read_string(audio_pinctrl_p->dev->of_node,
				"bind-product", &audio_pinctrl_p->bind_product)) {
			AUD_LOG_INFO(AUD_COMM, "it is %s product.",
				audio_pinctrl_p->bind_product);
		}
	}

	return rc;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_audio_pinctrl_remove(struct platform_device *pdev)
{
	AUD_LOG_INFO(AUD_COMM, "audio_pinctrl_p remove finish.");
}
#else
static int xr_audio_pinctrl_remove(struct platform_device *pdev)
{
	AUD_LOG_INFO(AUD_COMM, "audio_pinctrl_p remove finish.");

	return 0;
}
#endif

static const struct of_device_id xr_audio_pinctrl_dt_match[] = {
	{.compatible = "xring,xr-audio-pinctrl"},
	{}
};

static struct platform_driver xr_audio_pinctrl_driver = {
	.probe  = xr_audio_pinctrl_probe,
	.remove = xr_audio_pinctrl_remove,
	.driver = {
		.name = "xr-audio-pinctrl",
		.owner = THIS_MODULE,
		.of_match_table = xr_audio_pinctrl_dt_match,
		.suppress_bind_attrs = true,
	},
};

int __init xr_audio_pinctrl_init(void)
{
	return platform_driver_register(&xr_audio_pinctrl_driver);
}

void xr_audio_pinctrl_exit(void)
{
	platform_driver_unregister(&xr_audio_pinctrl_driver);
}

/* Module information */
MODULE_DESCRIPTION("XRING AUDIO COMMON PINCTRL");
MODULE_LICENSE("Dual BSD/GPL");
