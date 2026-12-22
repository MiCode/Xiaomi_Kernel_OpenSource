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

#ifndef __VCX_VCMD_CFG_H__
#define __VCX_VCMD_CFG_H__

#include <linux/platform_device.h>
#include <dt-bindings/xring/platform-specific/vpu/venc/vcx_cfg.h>

/* submodule config */
struct sub_mod_cfg {
	enum subsys_module_id sub_mod_id;

	u16 io_off; // submodule reg base (offset to vcmd reg-base)
	u16 io_size;   // submodule io size

	u16 rreg_id;  // start reg-id to read out when init driver,
					// 0xffff means not need to read.
	u16 rreg_num;  // number of registers to read out when init driver
};
/*for all vcmds, the config info should be listed here for subsequent use*/
struct vcmd_config {
	unsigned long vcmd_base_addr;	//vcmd reg_base (bus address)
	int vcmd_irq;
	u32 sub_module_type; /*input vce=0,IM=1,vcd=2，jpege=3, jpegd=4*/
	u32 priority; //the priority of vcmd
	struct sub_mod_cfg submodule_cfg[SUB_MOD_MAX];
};

static struct vcmd_config vcmd_core_array[] = {

/* Sub-System 0 */
	{SUBSYS_0_IO_ADDR, VCMD0_IRQ, 0, 0,
		{{SUB_MOD_VCMD, SUBSYS0_VCMD_OFFSET, VCMD_REGISTER_SIZE * 4, 0xffff, 0},
		{SUB_MOD_MAIN, SUBSYS0_VCE_OFFSET, VCE_REGISTER_SIZE * 4, 0, ASIC_SWREG_AMOUNT},
		{SUB_MOD_L2CACHE, SUBSYS0_L2CACHE_OFFSET, L2CACHE_REGISTER_SIZE * 4,  0, 1 },
		{SUB_MOD_MMU0, SUBSYS0_MMU_OFFSET, MMU_REGISTER_SIZE * 4, 0xffff, 0},
		{SUB_MOD_MMU1, SUBSYS0_MMU_1_OFFSET, MMU_REGISTER_SIZE * 4, 0xffff, 0},
		{SUB_MOD_DEC400, SUBSYS0_DEC400_OFFSET, DEC400_REGISTER_SIZE * 4, 0, 0x2b},
		{SUB_MOD_AXIFE0, SUBSYS0_AXIFE_OFFSET, AXIFE_REGISTER_SIZE * 4, 0, 1},
		{SUB_MOD_AXIFE1, SUBSYS0_AXIFE_1_OFFSET, AXIFE_REGISTER_SIZE * 4, 0, 1},
		{SUB_MOD_UFBC, SUBSYS0_UFBC_OFFSET, UFBC_REGISTER_SIZE * 4, 0, 10},
		{SUB_MOD_AXI2TO1, SUBSYS0_AXI2TO1_OFFSET, AXI2TO1_REGISTER_SIZE * 4, 0xffff, 0}	},
	},
/* subsystem 0 end */
};

#ifdef CONFIG_XRING_VPU
/* Xring-add: Read configuration in dts to overwrite configuration in vcmd_core_array */
int xring_venc_parse_dts(struct platform_device *pdev);
#endif
#endif  /* VCX_VCMD_CFG_H */
