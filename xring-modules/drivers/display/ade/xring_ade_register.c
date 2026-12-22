// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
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

#include "xplayer/xring_xplayer_drv.h"

static int __init xring_ade_register(void)
{
	int ret;

	ret = xplayer_drv_register();
	xplayer_check_and_return(ret, -EINVAL, "xplayer register fail");

	return ret;
}

static void __exit xring_ade_unregister(void)
{
	xplayer_drv_unregister();
}

MODULE_LICENSE("GPL v2");
module_init(xring_ade_register);
module_exit(xring_ade_unregister);
