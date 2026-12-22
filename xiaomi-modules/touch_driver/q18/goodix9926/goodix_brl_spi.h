/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Goodix Touchscreen Driver - SPI callback interface
 * Copyright (C) 2020 - 2021 Goodix, Inc.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef _GOODIX_BRL_SPI_H_
#define _GOODIX_BRL_SPI_H_

#include <linux/atomic.h>
#include <linux/types.h>

#define SPI_DISABLE_TIMEOUT_MS  2000

extern atomic_t goodix_spi_transfer_enabled;
int set_tp_spi_enable(bool enable);

#endif /* _GOODIX_BRL_SPI_H_ */
