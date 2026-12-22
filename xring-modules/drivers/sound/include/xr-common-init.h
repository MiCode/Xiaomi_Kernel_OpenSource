/* SPDX-License-Identifier: GPL-2.0-only
 *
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
#ifndef XR_COMMON_INIT_H_
#define XR_COMMON_INIT_H_

int xr_audio_cma_init(void);
int xr_audif_init(void);
int xr_audio_mbx_init(void);
int xr_audio_ipc_init(void);
int audio_common_init(void);
int xr_audio_pinctrl_init(void);
int xr_audio_tool_init(void);

void xr_audio_cma_exit(void);
void xr_audif_exit(void);
void xr_audio_mbx_exit(void);
void xr_audio_ipc_exit(void);
void audio_common_exit(void);
void xr_audio_pinctrl_exit(void);
void xr_audio_tool_exit(void);

int xr_audio_nne_init(void);

void xr_audio_nne_exit(void);
#endif //_XR_COMMON_INIT_H_
