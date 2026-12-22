/* SPDX-License-Identifier: GPL-2.0  WITH Linux-syscall-note OR BSD-3-Clause */
/*
 * SPDX_license-Identifier: GPL-2.0  WITH Linux-syscall-note OR BSD-3-Clause
 * Copyright (c) 2015, Verisilicon Inc. - All Rights Reserved
 *
 ********************************************************************************
 *
 * GPL-2.0
 *
 ********************************************************************************
 *
 * This program is free software; you can redistribute it and/or modify it under
 * the terms of the GNU General Public License as published by the Free Software
 * Foundation; version 2.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program; if not, write to the Free Software Foundation, Inc., 51 Franklin
 * Street, Fifth Floor, Boston, MA 02110-1301, USA.
 *
 ********************************************************************************
 *
 * Alternatively, This software may be distributed under the terms of
 * BSD-3-Clause, in which case the following provisions apply instead of the ones
 * mentioned above :
 *
 ********************************************************************************
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 * list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its contributors
 * may be used to endorse or promote products derived from this software without
 * specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 ********************************************************************************
 */

#ifndef __HANTRO_AXI2TO1_H__
#define __HANTRO_AXI2TO1_H__

#ifdef __cplusplus
extern "C" {
#endif
#include <linux/ioctl.h>
#include <linux/types.h>
#include "xring/xring_vdec_log.h"

#define AXI2TO1_HW_ID                      0x4158

/* AXI2TO1 IRQ status */
#define AXI2TO1_IRQ_FLUSH_DONE             (1 << 0)
#define AXI2TO1_IRQ_FLUSH_TIMEOUT          (1 << 1)

#define AXI2TO1_REG0_SW_HWID              (0 * 4) //0x0
#define AXI2TO1_REG4_SW_FLUSH_EN          (4 * 4) //0x10
#define AXI2TO1_REG5_SW_IRQ               (5 * 4) //0x14
#define AXI2TO1_REG6_SW_IRQ_EN            (6 * 4) //0x18
#define AXI2TO1_REG7_SW_TIMEOUT_CYCLES    (7 * 4) // 0x1C
#define AXI2TO1_REG8_SW_MST_OT_CNT        (8 * 4) //0x20, master outsatnding counter

#ifdef CONFIG_XRING_VPU
#define vdec_axi2to1_klog(lvl, fmt, ...) xring_vdec_axi2to1_klog(convert_log_level(lvl), fmt, ##__VA_ARGS__)
#endif

int AXI2TO1_bus_clean_check(u8 *hwregs);
int AXI2TO1_init(u8 *hwregs);
int AXI2TO1_flush(u8 *hwregs);

#ifdef __cplusplus
}
#endif

#endif
