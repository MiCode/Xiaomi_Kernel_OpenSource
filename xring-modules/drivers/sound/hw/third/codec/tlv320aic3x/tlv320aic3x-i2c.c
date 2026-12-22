/* SPDX-License-Identifier: GPL-2.0-only
 *
 * ALSA SoC TLV320AIC3x codec driver I2C interface
 *
 * Author:      Arun KS, <arunks@mistralsolutions.com>
 * Copyright:   (C) 2008 Mistral Solutions Pvt Ltd.,
 *
 * Based on sound/soc/codecs/wm8731.c by Richard Purdie
 *
 */
#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/regmap.h>
#include <sound/soc.h>
#include "tlv320aic3x.h"
#include "tlv320aic3x-i2c.h"
/* aic3x driver start*/
int aic3x_i2c_probe(struct i2c_client *i2c,const struct i2c_device_id *id)
{
	struct regmap *regmap;
	struct regmap_config config;
	dev_info(&i2c->dev, "%s: aic3x i2c probe, addr = %x\n", __func__, i2c->addr);
	config = aic3x_regmap;
	config.reg_bits = 8;
	config.val_bits = 8;
	regmap = devm_regmap_init_i2c(i2c, &config);
	return aic3x_probe(&i2c->dev, regmap, id->driver_data);
}
EXPORT_SYMBOL_GPL(aic3x_i2c_probe);
void aic3x_i2c_remove(struct i2c_client *i2c)
{
	aic3x_remove(&i2c->dev);
	return;
}
EXPORT_SYMBOL_GPL(aic3x_i2c_remove);
MODULE_DESCRIPTION("ASoC TLV320AIC3x codec driver I2C");
MODULE_AUTHOR("Arun KS <arunks@mistralsolutions.com>");
MODULE_LICENSE("GPL");
