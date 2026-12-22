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
 */

#ifndef _HANTRO_DEC_PRIV_H
#define _HANTRO_DEC_PRIV_H
#ifdef __cplusplus
extern "C" {
#endif

#include "subsys.h"

/* hantro VCD reg config */
#define HANTRO_VCD_REGS                 MAX_REG_COUNT /*VCD total regs*/
#define HANTRODEC_HWBUILD_ID_OFF        (309 * 4)
#define DEC_IO_SIZE_MAX                 (HANTRO_VCD_REGS * 4)

/* a watchdog which belongs to each device */
typedef struct {
	struct timer_list timer; //a timer to check if there is no response from hardware.
	u8 active; // 1: watchdog is start
	u8 triggered; // 1: watchdog is triggered
	void *owner; // corresponding to which device
} watchdog_t;

typedef struct {
	u32 core_id;
	unsigned long multicorebase;
	int hw_id[HW_CORE_MAX];
	struct subsys_config vpu_subsys;

	unsigned int iosize;
	/* mapped address to different HW cores regs*/
	u8 *hwregs[HW_CORE_MAX];

	/* mapped address to different HW cores regs*/
	u8 *apbfilter_hwregs[HW_CORE_MAX];
	int irq;
	struct apbfilter_cfg apbfilter_cfg[HW_CORE_MAX];
	struct axife_cfg axife_cfg;
	u32 core_cfg; /* indicate the supported format */
	u32 dec_regs[DEC_IO_SIZE_MAX / 4];
	u32 apbfilter_regs[DEC_IO_SIZE_MAX / 4 + 1];
	/* shadow_regs used to compare whether it's necessary to write to registers */
	u32 shadow_dec_regs[DEC_IO_SIZE_MAX / 4];
	struct file *dec_owner;
	void *handler; /** pointer to subsys mgr */
#ifdef SUPPORT_WATCHDOG
	watchdog_t watchdog;
#endif

#ifdef SUPPORT_DBGFS
	/* for debugfs */
	void *dbgfs_info;
#endif

#ifdef CONFIG_DEC_PM
	int hw_active;
#endif
} hantrodec_t;

struct SubsysMgr {
	struct device *dev;
	/* for non-vcmd */
	hantrodec_t *hantrodec_data; /* dynamic allocation */
	int cores;

	struct semaphore dec_core_sem;

	int dec_irq;
	int pp_irq;

	atomic_t irq_rx;
	atomic_t irq_tx;

	spinlock_t owner_lock;
	u32 need_to_released;

	wait_queue_head_t dec_wait_queue;
	wait_queue_head_t pp_wait_queue;
	wait_queue_head_t hw_queue;

	struct task_struct *kthread;
	u8 stop_kthread;
	wait_queue_head_t kthread_waitq;

	/* If HW support VCMD, user must define HW_VCMD in core_array and
	 * the variable vcmd will be set as 1. Then user could use the
	 * following module paramter use_vcmd to choose vcmd mode or normal mode.
	 */
	u32 vcmd;
	/* for VCMD */
	void *vcmd_mgr;   /* allocated in hantro_vcmd.c */

	// use timer to polling ISR
	struct timer_list polling_isr_timer;
#ifdef PCIE_EN
	struct pci_dev *pcie_dev; /* PCI device structure. */
	addr_t pci_reg_base;
	addr_t pci_ddr_base;
#endif
	addr_t pa_trans_offset;
#ifdef SUPPORT_MMU
	void *g_mmu;  /* pointer to MMU manager*/
#endif
#ifdef SUPPORT_DBGFS
	/* for debugfs */
	/*debugfs for performance statistics*/
	void *dbgfs_ctx;
#endif
#ifdef CLK_CFG
	spinlock_t clk_lock;
	struct clk *clk_cfg;
	int is_clk_on;
	struct timer_list clk_timer;
#endif
#ifdef HANTRODEC_DEBUG
	u32 flush_count; /* times of calling of DecFlushRegs */
	u32 flush_regs; /* total number of registers flushed */
#endif
};

#ifdef __cplusplus
}
#endif
#endif
