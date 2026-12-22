/* SPDX-License-Identifier: GPL-2.0
 * aw882xx_api.h   aw882xx codec driver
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
#ifndef __AW882XX_API_H__
#define __AW882XX_API_H__
int aw882xx_i2c_probe(struct i2c_client* i2c);
void aw882xx_i2c_remove(struct i2c_client* i2c);

#endif