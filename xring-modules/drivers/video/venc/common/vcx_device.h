/* SPDX-License-Identifier: GPL-2.0  WITH Linux-syscall-note OR BSD-3-Clause */
/*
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

#ifndef _VCX_DEVICE_H_
#define _VCX_DEVICE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <linux/cdev.h>

struct enc_dev_ops {
	const struct file_operations *fops;
	int (*init)(void **handler, struct device *dev);
	void (*cleanup)(void *handler);
	int (*suspend)(void *handler);
	int (*resume)(void *handler);
};

struct hantroenc_dev {
	struct cdev cdev;
	dev_t major;
	struct device *dev;
	void *priv_data;
	struct enc_dev_ops *ops;
};

#ifdef SUPPORT_MMU
struct mmu_ctx {
	unsigned char *hwregs[MAX_SUBSYS_NUM][2];
	struct device *dev;
#ifdef PCIE_EN
	unsigned long pci_ddr_base;
	unsigned long pa_trans_offset;
#endif
};
#endif

extern char *enc_dev_n;
extern struct enc_dev_ops vcmd_ops;
extern struct enc_dev_ops normal_ops;

/****************************************************************
 * external/global variables declarations for module params
 ***************************************************************/
extern unsigned long ddr_offset;
extern u32 arbiter_weight;
extern u32 arbiter_urgent;
extern u32 arbiter_timewindow;
extern u32 arbiter_bw_overflow;
extern unsigned long sw_timeout_time;
extern u32 use_timer_polling_isr;
extern u32 one_job_wait_time;

/****************************************************************
 * extern functions declarations
 ***************************************************************/
#ifdef CONFIG_ENC_PM
extern void hantroenc_pm_runtime_get(struct device *dev);
extern void hantroenc_pm_runtime_put(struct device *dev);
#endif

#ifdef __cplusplus
}
#endif

#endif
