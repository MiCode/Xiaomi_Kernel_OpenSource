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
#include <linux/kernel.h>
#include <linux/module.h>
#include "xr-common-init.h"

int __init audio_common_init(void)
{
	xr_audio_cma_init();
	xr_audio_mbx_init();
	xr_audio_ipc_init();
	xr_audio_pinctrl_init();
	xr_audio_tool_init();
	xr_audio_nne_init();
	return 0;
}
void audio_common_exit(void)
{
	xr_audio_cma_exit();
	xr_audio_mbx_exit();
	xr_audio_ipc_exit();
	xr_audio_pinctrl_exit();
	xr_audio_tool_exit();
	xr_audio_nne_exit();
}

// module_init(audio_common_init);
// module_exit(audio_common_exit);

