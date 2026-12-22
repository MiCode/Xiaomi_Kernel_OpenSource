// SPDX-License-Identifier: GPL-2.0  OR BSD-3-Clause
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

#include <linux/kernel.h>
#include <linux/module.h>
/* needed for __init,__exit directives */
#include <linux/init.h>
/* needed for remap_page_range
 * SetPageReserved
 * ClearPageReserved
 */
#include <linux/mm.h>
/* obviously, for kmalloc */
#include <linux/slab.h>
/* for struct file_operations, register_chrdev() */
#include <linux/fs.h>
/* standard error codes */
#include <linux/errno.h>

#include <linux/moduleparam.h>
/* request_irq(), free_irq() */
#include <linux/interrupt.h>
#include <linux/sched.h>

#include <linux/semaphore.h>
#include <linux/spinlock.h>
/* needed for virt_to_phys() */
#include <asm/io.h>
#ifdef PCIE_EN
#include <linux/pci.h>
#endif
#include <linux/uaccess.h>
#include <linux/ioport.h>

#include <asm/irq.h>

#include <linux/version.h>
#include <linux/vmalloc.h>
#include <linux/timer.h>
#include <linux/delay.h>
#include <linux/dma-mapping.h>
#include <linux/of_device.h>
#include <linux/kthread.h>
#include <linux/workqueue.h>
#include <linux/atomic.h>
#include <linux/platform_device.h>

/* our own stuff */
#include "subsys.h"
#include <dt-bindings/xring/platform-specific/vpu/vdec/hantrovcmd.h>
#include <dt-bindings/xring/platform-specific/vpu/vdec/hantrodec_defs.h>
#include "hantrovcmd_priv.h"
#ifdef SUPPORT_AXIFE
#include "hantroaxife.h"
#endif
#ifdef SUPPORT_DBGFS
#include "hantrodbgfs.h"
#endif
#include "hantroabnormalirq.h"
#include "subsys_cfg.h"
#ifdef AXI2TO1_SUPPORT
#include "hantroaxi2to1.h"
#endif
#include "klog.h"

#ifdef CONFIG_XRING_VPU
#include "xring/xring_vdec_dev.h"
#else
#include "hantrodec_device.h"
#endif
#define CREATE_TRACE_POINTS
#include "xring/xring_vdec_trace.h"
#undef CREATE_TRACE_POINTS
#include "plat/include/xring_vdec_platform_wrapper.h"

#ifdef CONFIG_SLC_ENABLE
#include "xring_memmap.h"
#include "soc/xring/xring_slc_helper.h"
#endif
/****************************************************************
 * Macro definitions
 ***************************************************************/
#ifndef CONFIG_XRING_VPU
#define TIMEOUT_IRQ_TIMER
#endif

/*---------------------------------------------------------------
 * Macros related to sub-system config
 *---------------------------------------------------------------
 */
/* VCMD master_out_clk mode */
#define APB_CLK_ON	(1)
#define APB_CLK_OFF	(0)
#define APB_CLK_MODE	APB_CLK_ON

/*---------------------------------------------------------------
 * Macros related to debug
 *---------------------------------------------------------------
 */

//#define VCMD_DEBUG_INTERNAL

/*---------------------------------------------------------------
 * Macros related to dev/process workload management
 *---------------------------------------------------------------
 */
#define VCMD_WORKLOAD_UNIT   (8192L * 4096L)
#define VCMD_INTR_INTERVAL   (VCMD_WORKLOAD_UNIT * 8)
#define PROCESS_MAX_WORKLOAD (VCMD_WORKLOAD_UNIT * 64)

#ifdef CONFIG_XRING_VPU
#ifdef CONFIG_XRING_VIDEO_VPU_O3
#define CMDBUF_POOL_TOTAL_SIZE             PAGE_ALIGN(1 * 1024 * 1024 - 8 * 1024)
#else
#define CMDBUF_POOL_TOTAL_SIZE             (1 * 1024 * 1024 - 8 * 1024)
#endif
#define CMDBUF_VCMD_REGISTER_TOTAL_SIZE    (16 * 1024)

#define THRESHOLD_US                        (100000ULL)
#define VCMD_ABORT_THRESHOLD_US             (500000ULL)
#define MAX_CMDBUF_SIZE                     (127UL)

// CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
#define VCD_ASIC_ID  0
#define VCD_BUILD_ID 309
#endif // CONFIG_XRING_VPU

#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)
extern int vdec_slice_test;
#endif

/****************************************************************
 * local functions declarations
 ***************************************************************/
static struct cmd_jmp_t *_get_jmp_cmd(struct cmdbuf_obj *obj);
static struct cmd_end_t *_get_end_cmd(struct cmdbuf_obj *obj);

#if (KERNEL_VERSION(2, 6, 18) > LINUX_VERSION_CODE)
static irqreturn_t hantrovcmd_isr(int irq, void *dev_id, struct pt_regs *regs);
#else
static irqreturn_t hantrovcmd_isr(int irq, void *dev_id);
#endif
static void _vcmd_irq_bottom_half(struct work_struct *work);
static void vcmd_start(struct hantrovcmd_dev *dev);
static void vcmd_start2(struct hantrovcmd_dev *dev, u32 reset);
static u32 dev_get_job_num(struct hantrovcmd_dev *dev);
static bi_list_node *vcmd_get_exec_node(struct hantrovcmd_dev *dev,
										u32 irq_status);
static int isr_process_node(vcmd_mgr_t *vcmd_mgr,
								bi_list_node *node,
								u32 exe_status);

static void _vcmd_del_timer(struct hantrovcmd_dev *dev, enum vcmd_timer_id id);
static void _vcmd_mod_timer(struct hantrovcmd_dev *dev, enum vcmd_timer_id id);

#ifdef CONFIG_XRING_VPU
static u32 dev_wait_job_num(struct hantrovcmd_dev *dev);
static int _wait_vcmd_abort(struct hantrovcmd_dev *dev, u32 *aborted_id);

#ifdef CONFIG_XRING_VCMD_USE_DMA_MEM
static int xring_vcmd_alloc_dma_mem(vcmd_mgr_t *vcmd_mgr);
static void xring_vcmd_free_dma_mem(vcmd_mgr_t *vcmd_mgr);
#endif // CONFIG_XRING_VCMD_USE_DMA_MEM

#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
static void xring_vdec_read_registers(vcmd_mgr_t *vcmd_mgr);
static int xring_vdec_set_ref(vcmd_mgr_t *vcmd_mgr);
static int xring_vdec_inc_ref(vcmd_mgr_t *vcmd_mgr);
static int xring_vdec_dec_ref(vcmd_mgr_t *vcmd_mgr);
#endif // CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
#endif // CONFIG_XRING_VPU

/****************************************************************
 * watchdog, kernel thread and debug functions
 ***************************************************************/
#ifdef SUPPORT_WATCHDOG
#define VDEC_MAX_OBJ_WDT_COUNT 1

static void _vcmd_watchdog_stop(struct hantrovcmd_dev *dev);

/**
 * @brief hook function for system-driver to do further process
 *  for triggered watchdog.
 */
static void hook_vcmd_watchdog(struct hantrovcmd_dev *dev, int succeed)
{
#ifdef CONFIG_XRING_VPU
	vcmd_mgr_t *vcmd_mgr = NULL;
	struct xring_vdec_dev *dec_dev = NULL;
	u8 report_mdr = 0;
	u32 modid = 0;

	if (!dev || !dev->handler) {
		vcmd_klog(LOGLVL_ERROR, "dev or dev->handler is NULL! dev=%p\n", dev);
		return;
	}

	vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	dec_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}

	if (succeed) {
		vcmd_klog(LOGLVL_WARNING, "axife flush and vcmd Abort succeed, wdt_trigger_count %d!\n",
			dec_dev->wdt_trigger_count);
		/*
		 * The watchdog process exceeds the maximum number of consecutive
		 * successful processes and requires a subsystem reset
		 */
		if (dec_dev->wdt_trigger_count >= VDEC_MAX_WDT_COUNT) {
			dec_dev->wdt_trigger_count = 0;
			report_mdr = 1;
		} else {
			dec_dev->wdt_trigger_count++;
			report_mdr = 0;
		}
	} else {
		vcmd_klog(LOGLVL_ERROR, "axife flush or vcmd abort failed, need to re-power subsys!\n");
		dump_brief_regs(dev);
		dec_dev->wdt_trigger_count = 0;
		report_mdr = 1;
	}

	// need to do sub-system reset
#ifdef CONFIG_XRING_DEC_MDR_ENABLE
	modid = MODID_VPU_DEC_WDT_EXCEPTION;
#endif
	xring_hook_subsys_reset(dec_dev, modid, report_mdr);
	vcmd_klog(LOGLVL_WARNING, "dev state %d\n", dev->state);
#else

	if (succeed) {
		/*watchdog process successful*/
		vcmd_klog(LOGLVL_ERROR, "flush succeed!!");
	} else {
		/*watchdog process failed*/
		vcmd_klog(LOGLVL_ERROR, "flush failed, need to re-power sub-system");
		dev->state = VCMD_STATE_POWER_ON;
	}
#endif
}

/**
 * @brief reset vcmd arbiter when VCARB hang
 */
static void watchdog_reset_vcmd_arbiter(struct hantrovcmd_dev *dev)
{
	u32 arb = 0;
	int loop_cnt = 0;

	if (dev->hw_version_id == HW_ID_1_5_0)
		return;

	arb = vcmd_read_reg((const void *)dev->hwregs,
						VCMD_REGISTER_ARB_OFFSET);
	arb &= 0xfffffff8;
	vcmd_write_reg((const void *)dev->hwregs, VCMD_REGISTER_ARB_OFFSET, arb);

	do {
		if (dev->arb_reset_irq == 1) {
			dev->arb_reset_irq = 0;
			vcmd_klog(LOGLVL_BRIEF, "VCARB is hang, reset it!\n");
			return;
		}
		mdelay(10); // wait 10ms
	} while (++loop_cnt < 100);

	vcmd_klog(LOGLVL_ERROR, "Reseted VCARB, but failed!\n");
}

/**
 * @brief watchdog wait vcmd abort done
 */
static int watchdog_wait_vcmd_aborted(struct hantrovcmd_dev *dev)
{
	int loop_cnt = 0;
	u32 state;

	do {
		state = vcmd_get_register_value((const void *)dev->hwregs,
									dev->reg_mirror, HWIF_VCMD_WORK_STATE);
		if (state == HW_WORK_STATE_IDLE) {
			//aborted
			// dev->state = VCMD_STATE_IDLE;
			return 0;
		}
		mdelay(10); // wait 10ms
	} while (++loop_cnt < 100);

	vcmd_klog(LOGLVL_ERROR, "%s, can't go to IDLE, need to re-power sub-system!\n",
			  __func__);

	return -1;
}

/**
 * @brief stop vcmd when watchdog triggered
 */
static int watchdog_stop_vcmd(struct hantrovcmd_dev *dev)
{
	u32 state;

	vcmd_klog(LOGLVL_WARNING, "enter into %s\n", __func__);

	state = vcmd_get_register_value((const void *)dev->hwregs,
				dev->reg_mirror, HWIF_VCMD_WORK_STATE);

	if (state == HW_WORK_STATE_IDLE) {
		dev->state = VCMD_STATE_IDLE;
		return 0;
	}

	//if state is not in IDLE/PEND, abort VCMD by sw.
	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0) {
		vcmd_set_reg_mirror(dev->reg_mirror, HWIF_VCMD_ABORT_MODE, 0x0);
	} else {
		dev->abort_mode = 0x1;
		vcmd_set_reg_mirror(dev->reg_mirror, HWIF_VCMD_ABORT_MODE, 0x1);
	}
	vcmd_write_register_value((const void *)dev->hwregs,
					dev->reg_mirror,
					HWIF_VCMD_START_TRIGGER, 0);

	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0)
		return 0;

	//wait vcmd core aborted and vcmd enters IDLE mode.
	if (watchdog_wait_vcmd_aborted(dev) == 0)
		return 0;

	return -1;
}

/**
 * @brief process when watchdog triggered.
 */
static void _vcmd_watchdog_process(struct hantrovcmd_dev *dev)
{
	struct vcmd_subsys_info *subsys = dev->subsys_info;
	int succeed = 1, ret = 0;
	unsigned long flags;
	u32 m_type = subsys->sub_module_type;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	u32 curr_id = -1;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = NULL;
	struct cmdbuf_obj *obj;
	u32 aborted_id;

	dec_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}

	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return;
	}

	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev) || XRING_POWER_IS_SUSPENDING(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
		return;
	}
	vcmd_klog(LOGLVL_WARNING, "trigger watchdog, stop vcmd, wait job num = %u, sw cmdbuf rdy num = %u\n",
			dev_get_job_num(dev), dev->sw_cmdbuf_rdy_num);
	dump_brief_regs(dev);
#else
	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return;
	}
#endif

	if (dev->hw_feature.vcarb_ver <= VCARB_VERSION_2_0) {
		XRING_REGBUF_LOCK(vcmd_mgr);
		spin_lock_irqsave(dev->spinlock, flags);
		if (dev->reg_mem_va)
			curr_id = *(dev->reg_mem_va + REG_ID2_CMDBUF_EXE_ID);
		ret = watchdog_stop_vcmd(dev);
		watchdog_stop_vcd(subsys->hwregs[SUB_MOD_MAIN]);
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_REGBUF_UNLOCK(vcmd_mgr);
	}
	XRING_PM_UNLOCK(dec_dev);

#ifdef CONFIG_XRING_VPU
	if (!wait_event_timeout(*dev->abort_waitq, _wait_vcmd_abort(dev, &aborted_id),
			msecs_to_jiffies(2000))) {
		vcmd_klog(LOGLVL_ERROR, "[dec] watchdog abort_waitq is timeout!!!\n");
	}
	spin_lock_irqsave(dev->spinlock, flags);
	if (dev->state == VCMD_STATE_WORKING)
		dev->state = VCMD_STATE_IDLE;
	spin_unlock_irqrestore(dev->spinlock, flags);
#endif
	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0) {
		mdelay(10); // wait 10ms
		/* if not own arbier, it will receive arberr interrupt */
		if (dev->arb_err_irq) {
			dev->arb_err_irq = 0;
			up(&vcmd_mgr->module_mgr[m_type].sem);
			return;
		}
		XRING_PM_LOCK(dec_dev);
		if (!XRING_POWER_IS_DESIRED(dec_dev) || XRING_POWER_IS_SUSPENDING(dec_dev)) {
			XRING_PM_UNLOCK(dec_dev);
			up(&vcmd_mgr->module_mgr[m_type].sem);
			return;
		}
		spin_lock_irqsave(dev->spinlock, flags);
		ret = watchdog_wait_vcmd_aborted(dev);
		if (ret == 0)
			watchdog_reset_vcmd_arbiter(dev);
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(dec_dev);
	} else if (dev->hw_feature.vcarb_ver == VCARB_VERSION_3_0) {
		XRING_PM_LOCK(dec_dev);
		vcmd_start2(dev, 0);
		XRING_PM_UNLOCK(dec_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
		return;
	}
	if (ret < 0)
		succeed = 0;

	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev) || XRING_POWER_IS_SUSPENDING(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
		return;
	}

#ifdef SUPPORT_AXIFE
	spin_lock_irqsave(dev->spinlock, flags);
	if (succeed && AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE]) == -1)
		succeed = 0;
	spin_unlock_irqrestore(dev->spinlock, flags);
#else
	succeed = 0;
#endif

	hook_vcmd_watchdog(dev, succeed);

	if (CMDBUF_ID_CHECK(curr_id) < 0) {
		vcmd_klog(LOGLVL_ERROR, "%s: current cmdbuf id %u error\n", __func__, curr_id);
	} else {
		struct cmdbuf_obj *obj = &vcmd_mgr->objs[curr_id];

		vcmd_klog(LOGLVL_WARNING, "the current obj[%d] workload is %llu, watchdog_triggered is %d, dev->state %d\n",
			curr_id, obj->workload, obj->watchdog_triggered, dev->state);

		obj->watchdog_triggered++;
		if (obj->watchdog_triggered > VDEC_MAX_OBJ_WDT_COUNT) {
			u32 *status_va = obj->status_va +
				dev->subsys_info->reg_off[SUB_MOD_MAIN] / 2 / 4 + 1;

			/* drop this frame and set aisc status as HW timeout */
			*status_va = HANTRODEC_DEC_TIMEOUT;

			vcmd_klog(LOGLVL_WARNING, "dec: cmdbuf_id %d set hw timeout, status_va=%x\n",
					curr_id, *status_va);
			isr_process_node(vcmd_mgr, &vcmd_mgr->nodes[curr_id],
					CMDBUF_EXE_STATUS_ABORTED);
		}
	}

	mdelay(10); // wait 10ms
	vcmd_klog(LOGLVL_WARNING, "dev->state %d\n", dev->state);
	spin_lock_irqsave(dev->spinlock, flags);
	if (dev->abort_mode == 1)
		dev->abort_mode = 0;
	if (dev->state != VCMD_STATE_WORKING)
		vcmd_start(dev);
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_PM_UNLOCK(dec_dev);
	up(&vcmd_mgr->module_mgr[m_type].sem);
}
#endif //SUPPORT_WATCHDOG

/**
 * @brief sw process flow for v1.6.x bus err.
 */
static void _vcmd_bus_err_process(struct hantrovcmd_dev *dev)
{
	struct vcmd_subsys_info *subsys = dev->subsys_info;
	unsigned long flags;
	u32 m_type = subsys->sub_module_type;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;

#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif

	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_3_0) {
		if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
			vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
			return;
		}
		// PF do vcd/vce abort and AXIFE flush
		XRING_PM_LOCK(dec_dev);
		vcmd_start2(dev, 0);
		XRING_PM_UNLOCK(dec_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
		return;
	}

	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		return;
	}
	spin_lock_irqsave(dev->spinlock, flags);
	abort_vcd(subsys->hwregs[SUB_MOD_MAIN]);
#ifdef SUPPORT_AXIFE
	if (AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE]) == -1)
		vcmd_klog(LOGLVL_ERROR, "%s: AXIFE flush failed!", __func__);
#else
	vcmd_klog(LOGLVL_ERROR, "%s: cannot flush AXI bus!\n", __func__);
#endif
	spin_unlock_irqrestore(dev->spinlock, flags);
	xring_hook_subsys_reset(dec_dev, 0, 0);
	XRING_PM_UNLOCK(dec_dev);

	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return;
	}
	XRING_PM_LOCK(dec_dev);
	vcmd_start2(dev, 0);
	XRING_PM_UNLOCK(dec_dev);
	up(&vcmd_mgr->module_mgr[m_type].sem);
}

/**
 * @brief process subsystem exceptions
 */
static int process_subsystem_exceptions(struct hantrovcmd_dev *dev)
{
	int ret = -1;

	unsigned long flags;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct vcmd_subsys_info *subsys = dev->subsys_info;
	u32 m_type = subsys->sub_module_type;
	u32 val;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
	vcmd_klog(LOGLVL_WARNING, "%s process.\n", __func__);
#endif

	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		return -EBUSY;
	}

	spin_lock_irqsave(dev->spinlock, flags);
#ifdef SUPPORT_AXIFE
	ret = AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE]);
#elif defined(AXI2TO1_SUPPORT)
	ret = AXI2TO1_flush(subsys->hwregs[SUB_MOD_AXI2TO1]);
#else
	vcmd_klog(LOGLVL_ERROR, "%s: cannot flush AXI bus!\n", __func__);
#endif
	spin_unlock_irqrestore(dev->spinlock, flags);

	if (ret < 0)
		vcmd_klog(LOGLVL_ERROR, "%s: AXIFE flush failed!", __func__);
#ifdef CONFIG_XRING_PM_RESET_AXIFE
	xring_hook_subsys_reset(dec_dev, 0, 0);
#else
	spin_lock_irqsave(dev->spinlock, flags);
	if (dev->hw_version_id < HW_ID_1_6_0) {
		// VCMD reset
		val = vcmd_read_reg((const void *)dev->hwregs, 0x40);
		val |= (0x1 << 1);
		vcmd_write_reg((const void *)dev->hwregs, 0x40, val);

		// IP core and AXI2TO1 reset
		val = SUBSYSTEM_RESET(IP_RESET_CORE);
		val |= SUBSYSTEM_RESET(IP_RESET_AXI2TO1);
		val |= SUBSYSTEM_RESET(IP_RESET_DEC400);
		val |= SUBSYSTEM_RESET(IP_RESET_AXIF);
		val |= SUBSYSTEM_RESET(IP_RESET_MMU);
		vcmd_write_reg((const void *)dev->hwregs, 0x40, val);

		// release IP core and AXI2TO1 reset
		vcmd_write_reg((const void *)dev->hwregs, 0x40, 0);
	} else {
		// IP core and AXI2TO1 reset
		val = vcmd_read_reg((const void *)dev->hwregs, 0x40);
		val |= SUBSYSTEM_RESET(IP_RESET_CORE);
		val |= SUBSYSTEM_RESET(IP_RESET_AXI2TO1);
		val |= SUBSYSTEM_RESET(IP_RESET_DEC400);
		val |= SUBSYSTEM_RESET(IP_RESET_AXIF);
		val |= SUBSYSTEM_RESET(IP_RESET_MMU);
		vcmd_write_reg((const void *)dev->hwregs, 0x40, val);
		// VCMD reset
		val = (0x1 << 1);
		vcmd_write_reg((const void *)dev->hwregs, 0x40, val);
		// after vcmd reset, need not to release ip reset
	}
	spin_unlock_irqrestore(dev->spinlock, flags);
#endif

	/* recover vcmd registers and continue to encode/decode */
	XRING_PM_UNLOCK(dec_dev);

	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return -EINTR;
	}
	XRING_PM_LOCK(dec_dev);
	vcmd_start2(dev, 0);
	XRING_PM_UNLOCK(dec_dev);
	up(&vcmd_mgr->module_mgr[m_type].sem);
	return 0;
}

/**
 * @brief process vcmd timeout.
 */
static void vcmd_timeout_process(struct hantrovcmd_dev *dev)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct vcmd_subsys_info *subsys = dev->subsys_info;
	u32 m_type = subsys->sub_module_type;
	unsigned long flags;
	int ret = -1;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);
	u32 modid = 0;

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}

	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		return;
	}

	vcmd_klog(LOGLVL_ERROR, "vcmd abort is not waited, timeout is from external system!\n");
	dump_brief_regs(dev);
#endif

	spin_lock_irqsave(dev->spinlock, flags);
#ifdef SUPPORT_AXIFE
	ret = AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE]);
#endif
	spin_unlock_irqrestore(dev->spinlock, flags);

	if (ret < 0)
		vcmd_klog(LOGLVL_ERROR, "%s: AXIFE flush failed!", __func__);

	//need to do sub-system reset
#ifdef CONFIG_XRING_VPU
#ifdef CONFIG_XRING_DEC_MDR_ENABLE
	modid = MODID_VPU_DEC_EXTERNAL_TIMEOUT_EXCEPTION;
#endif
	xring_hook_subsys_reset(dec_dev, modid, 1);
	vcmd_klog(LOGLVL_WARNING, "dev state %d\n", dev->state);
#endif
	XRING_PM_UNLOCK(dec_dev);

	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return;
	}
	XRING_PM_LOCK(dec_dev);
	vcmd_start2(dev, 0);
	XRING_PM_UNLOCK(dec_dev);
	up(&vcmd_mgr->module_mgr[m_type].sem);
}

/**
 * @brief when buffer empty timer timeout, abort slice decoding
 */
static int _vcmd_slice_decoding_abort(struct hantrovcmd_dev *dev)
{
	bi_list_node *node = NULL, *curr_node;
	struct cmdbuf_obj *obj, *curr_obj;
	unsigned long flags;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct vcmd_timer *tm = &dev->vcmd_timer[VCMD_TIMER_BUFFER_EMPTY];
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	if (down_killable(&dev->work_sem)) {
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return -EINTR;
	}
	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		up(&dev->work_sem);
		return -EBUSY;
	}

	XRING_REGBUF_LOCK(vcmd_mgr);
	spin_lock_irqsave(dev->spinlock, flags);
	curr_node = vcmd_get_exec_node(dev, 0);
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_REGBUF_UNLOCK(vcmd_mgr);
	XRING_PM_UNLOCK(dec_dev);
	if (!curr_node) {
		//should not happen
		vcmd_klog(LOGLVL_ERROR, "%s failed to get executing node!!\n",
				__func__);
		up(&dev->work_sem);
		return -1;
	}
	curr_obj = (struct cmdbuf_obj *)curr_node->data;

	node = dev->work_list.head;
	while (node) {
		if (node == curr_node && node->next) {
			obj = (struct cmdbuf_obj *)node->next->data;
			if (obj->po == curr_obj->po && obj->owner == curr_obj->owner) {
				vcmd_klog(LOGLVL_WARNING, "%s: work_list has same owner job!\n",
					 __func__);
			}
			break;
		}
		node = node->next;
	}

	if (!node) {
		vcmd_klog(LOGLVL_BRIEF,
			"%s buffer empty timer timeout, but work_list has no other job!!\n",
			__func__);
		spin_lock_irqsave(dev->spinlock, flags);
		_vcmd_mod_timer(dev, VCMD_TIMER_BUFFER_EMPTY);
		spin_unlock_irqrestore(dev->spinlock, flags);

		up(&dev->work_sem);
		return 1;
	}

	if (tm->active) {
		XRING_PM_LOCK(dec_dev);
		if (!XRING_POWER_IS_DESIRED(dec_dev)) {
			XRING_PM_UNLOCK(dec_dev);
			up(&dev->work_sem);
			return -EBUSY;
		}
		spin_lock_irqsave(dev->spinlock, flags);
#ifdef SUPPORT_WATCHDOG
		_vcmd_watchdog_stop(dev);
#endif
		curr_obj->executing_status = CMDBUF_EXE_STATUS_SLICE_DECODING_ABORTED;
		abort_vcd(dev->subsys_info->hwregs[SUB_MOD_MAIN]);
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(dec_dev);
		isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_SLICE_DECODING_ABORTED);
	}

	up(&dev->work_sem);

	return 0;
}

/**
 * @brief To check vcmd_mgr/dev's actions which need kthread to process
 * @return int: 0: no actions; 1: have actions
 */
static int _vcmd_kthread_actions(vcmd_mgr_t *vcmd_mgr,
			struct hantrovcmd_dev **dev)
{
	int i;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	if (vcmd_mgr->stop_kthread == 1)
		return 1;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		*dev = &vcmd_mgr->dev_ctx[i];
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)
		if (dec_dev->wfd_ops && dec_dev->wm->xring_wfd_send_outbuf_flag == 1)
			return 1;
#endif
		if ((*dev)->kthread_actions)
			return 1;
	}

	return 0;
}

/**
 * @brief vcmd kernel thread main function
 */
static int _vcmd_kthread_fn(void *data)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)data;
	struct hantrovcmd_dev *dev = NULL;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	while (!kthread_should_stop()) {
		if (wait_event_interruptible(vcmd_mgr->kthread_waitq,
				_vcmd_kthread_actions(vcmd_mgr, &dev))) {
			vcmd_klog(LOGLVL_ERROR, "%s: signaled!!!\n", __func__);
			return -ERESTARTSYS;
		}

		if (dev == NULL)
			continue;

#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)
		if (dec_dev->wfd_ops && dec_dev->wm->xring_wfd_send_outbuf_flag == 1) {
			dec_dev->wm->xring_wfd_send_outbuf_flag = 0;
			if (dec_dev->wfd_ops)
				dec_dev->wfd_ops->send_slice_outbuf(dec_dev->wm);
			vcmd_klog(LOGLVL_INFO, "WFD_VCMD: send output buffer to xplayer\n");
		}
#endif

		if (dev->kthread_actions & KT_ACT_HW_TIMEOUT) {
			dev->kthread_actions = 0;
			/* if external timeout, will do system reset */
			vcmd_timeout_process(dev);
			continue;
		}
		if (dev->kthread_actions & KT_ACT_HW_BUS_ERR) {
			dev->kthread_actions = 0;
			_vcmd_bus_err_process(dev);
			continue;
		}
		if (dev->kthread_actions & KT_ACT_SLICE_DECODING_ABORTED) {
			dev->kthread_actions = 0;
#ifdef CONFIG_XRING_VPU
			vcmd_klog(LOGLVL_WARNING, "WFD_VCMD: slice timeout!\n");
#endif
			_vcmd_slice_decoding_abort(dev);
			continue;
		}
		if (dev->kthread_actions &
			(KT_ACT_CMDBUF_TIMEOUT | KT_ACT_AXI2TO1_EXCEPTION)) {
			dev->kthread_actions = 0;
			/* if has exceptions, will reset subsystem */
			process_subsystem_exceptions(dev);
			continue;
		}
#ifdef SUPPORT_WATCHDOG
		if (dev->kthread_actions & KT_ACT_WATCHDOG) {
			dev->kthread_actions = 0;
			_vcmd_watchdog_process(dev);
			continue;
		}
#endif
	}

	return 0;
}

/**
 * @brief wake up vcmd kernel thread
 */
void _vcmd_kthread_wakeup(vcmd_mgr_t *vcmd_mgr)
{

	if (!vcmd_mgr->kthread)
		return;

	wake_up_interruptible_all(&vcmd_mgr->kthread_waitq);
}

/**
 * @brief create kernel thread for vcmd driver
 */
static void _vcmd_kthread_create(vcmd_mgr_t *vcmd_mgr)
{
	vcmd_mgr->stop_kthread = 0;
	init_waitqueue_head(&vcmd_mgr->kthread_waitq);
	vcmd_mgr->kthread =
		kthread_run(_vcmd_kthread_fn, (void *)vcmd_mgr, "vcmd_kthread");
	if (IS_ERR(vcmd_mgr->kthread)) {
		vcmd_klog(LOGLVL_ERROR, "create vcmd kthread failed\n");
		return;
	}
}

/**
 * @brief stop kernel thread vcmd driver
 */
static void _vcmd_kthread_stop(vcmd_mgr_t *vcmd_mgr)
{
	if (vcmd_mgr->kthread) {
		vcmd_mgr->stop_kthread = 1;
		kthread_stop(vcmd_mgr->kthread);
		vcmd_mgr->kthread = NULL;
	}
}

#ifdef SUPPORT_WATCHDOG
/**
 * @brief wait jobs count that need to be finished from dev work_list
 */
static u32 dev_wait_job_num(struct hantrovcmd_dev *dev)
{
	struct cmdbuf_obj *obj;
	bi_list_node *node = dev->work_list.head;
	u32 num = 0;

	while (node) {
		obj = (struct cmdbuf_obj *)node->data;
		if (obj->cmdbuf_run_done == 0) {
			num++;
			if (obj->has_jmp_cmd == 0 || obj->jmp_ie)
				return num;
		}
		node = node->next;
	}

	return num;
}

/**
 * @brief init vcmd watchdog
 */
static void _vcmd_watchdog_start(struct hantrovcmd_dev *dev)
{
	if (_vcmd_add_timer(dev, VCMD_TIMER_WATCHDOG) < 0)
		return;

	dev->watchdog_state = WD_STATE_ACTIVE;
}

/**
 * @brief stop vcmd watchdog
 */
static void _vcmd_watchdog_stop(struct hantrovcmd_dev *dev)
{
	if (dev->watchdog_state == WD_STATE_ACTIVE)
		_vcmd_del_timer(dev, VCMD_TIMER_WATCHDOG);

	dev->watchdog_state = WD_STATE_STOPPED;
}

/**
 * @brief pause vcmd watchdog
 */
void _vcmd_watchdog_pause(struct hantrovcmd_dev *dev)
{
	if (dev->watchdog_state == WD_STATE_ACTIVE) {
		_vcmd_del_timer(dev, VCMD_TIMER_WATCHDOG);
		dev->watchdog_state = WD_STATE_PAUSE;
	} else if (dev->watchdog_state == WD_STATE_STOPPED) {
		vcmd_klog(LOGLVL_BRIEF, "%s: watch-dog pause, but is has been STOPPED!\n",
			__func__);
	} else {
		vcmd_klog(LOGLVL_ERROR, "%s: watch-dog pause at invalid state %d!\n",
			__func__, dev->watchdog_state);
	}
}

/**
 * @brief feed and start vcmd watchdog
 * @param enum WD_FEED_MODE mode: watch-dog feed mode
 */
static void _vcmd_watchdog_feed(struct hantrovcmd_dev *dev,
								enum WD_FEED_MODE mode)
{
	u32 num = 0;
	struct vcmd_timer *tm = &dev->vcmd_timer[VCMD_TIMER_WATCHDOG];

	num = dev_wait_job_num(dev);
	if (num == 0) {
		_vcmd_watchdog_stop(dev);
		return;
	}

	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0)
		tm->period = VCMD_ARBITER_RESET_TIME;
	else if (dev->hw_feature.vcarb_ver == VCARB_VERSION_3_0)
		tm->period = sw_timeout_time;
	else
		tm->period = num * ONE_JOB_WAIT_TIME;

	switch (mode) {
		case WD_FEED_ACTIVE: {
			if (dev->watchdog_state != WD_STATE_ACTIVE) {
				_vcmd_watchdog_start(dev);
				return;
			}
			break;
		}
		case WD_FEED_APPEND: {
			if (dev->watchdog_state == WD_STATE_PAUSE)
				return;

			if (dev->watchdog_state == WD_STATE_STOPPED) {
				_vcmd_watchdog_start(dev);
				return;
			}
			break;
		}
		case WD_FEED_RESUME: {
			if (dev->watchdog_state == WD_STATE_ACTIVE ||
				dev->watchdog_state == WD_STATE_STOPPED) {
				vcmd_klog(LOGLVL_ERROR,
				  "%s: when need to resume watch-dog, but state is ACTIVE or STOPPED!",
				  __func__);
				return;
			}
			if (dev->watchdog_state == WD_STATE_PAUSE) {
				_vcmd_watchdog_start(dev);
				return;
			}
			break;
		}
		default: {
			vcmd_klog(LOGLVL_ERROR, "%s: watch-dog feed mode error!\n",
						__func__);
			return;
		}
	}

	_vcmd_mod_timer(dev, VCMD_TIMER_WATCHDOG);
}
#endif //SUPPORT_WATCHDOG

/********************************************************************
 * timer polling ISR functions
 ********************************************************************/
#ifdef SUPPORT_TIMER_POLLING_ISR
/**
 *  @brief start the polling isr timer
 */
static void polling_isr_timer_start(vcmd_mgr_t *vcmd_mgr)
{
	int i;

	if (use_timer_polling_isr == 0)
		return;

	for (i = 0; i < vcmd_mgr->subsys_num; i++)
		_vcmd_add_timer(&vcmd_mgr->dev_ctx[i], VCMD_TIMER_POLLING);
}

/**
 *  @brief stop the polling isr timer
 */
static void polling_isr_timer_stop(vcmd_mgr_t *vcmd_mgr)
{
	int i;

	if (use_timer_polling_isr == 0)
		return;
	for (i = 0; i < vcmd_mgr->subsys_num; i++)
		_vcmd_del_timer(&vcmd_mgr->dev_ctx[i], VCMD_TIMER_POLLING);
}

/**
 * @brief polling isr when timer timeout
 */
static void vcmd_polling_isr(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev)
{
		int irq;

	if (dev->state == VCMD_STATE_WORKING) {
		vcmd_klog(LOGLVL_FLOW, "polling isr for core[%d]\n", dev->core_id);
		irq = (vcmd_mgr->vcmd_irq_enabled == 0) ?
				dev->core_id : dev->subsys_info->irq;
		hantrovcmd_isr(irq, vcmd_mgr);
	}
	_vcmd_mod_timer(dev, VCMD_TIMER_POLLING);
}
#else
#define polling_isr_timer_start(vcmd_mgr)
#define polling_isr_timer_stop(vcmd_mgr)
#endif

/*******************************************************************
 *  vcmd timer related functions
 *******************************************************************/
/**
 * @brief timer callback of vcmd timer
 */
#if (KERNEL_VERSION(4, 14, 0) > LINUX_VERSION_CODE)
static void _vcmd_timer_cb(unsigned long arg)
#else
static void _vcmd_timer_cb(struct timer_list *timer)
#endif
{
#if (KERNEL_VERSION(4, 14, 0) > LINUX_VERSION_CODE)
	struct timer_list *timer = (struct timer_list *)arg;
#endif
	vcmd_mgr_t *vcmd_mgr;
	struct hantrovcmd_dev *dev;
	struct vcmd_timer *this_timer;
	unsigned long flags;

	this_timer = container_of(timer, struct vcmd_timer, timer);
	dev = (struct hantrovcmd_dev *)this_timer->owner;

	spin_lock_irqsave(dev->spinlock, flags);
	vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	//this_timer->expired = 1;
	switch (this_timer->id) {
	case VCMD_TIMER_TIMEOUT: {
		dev->kthread_actions = KT_ACT_HW_TIMEOUT;
		break;
	}
	case VCMD_TIMER_WATCHDOG: {
		dev->kthread_actions = KT_ACT_WATCHDOG;
		break;
	}
	case VCMD_TIMER_BUFFER_EMPTY: {
		dev->kthread_actions = KT_ACT_SLICE_DECODING_ABORTED;
		break;
	}
#ifdef SUPPORT_TIMER_POLLING_ISR
	case VCMD_TIMER_POLLING: {
		spin_unlock_irqrestore(dev->spinlock, flags);
		vcmd_polling_isr(vcmd_mgr, dev);
		return;
	}
#endif
	default:
		break;
	}
	spin_unlock_irqrestore(dev->spinlock, flags);

	_vcmd_kthread_wakeup(vcmd_mgr);
}

/**
 * @brief init vcmd timer
 */
static void _vcmd_init_timer(struct hantrovcmd_dev *dev)
{
	struct vcmd_timer *tm;
	struct timer_list *timer;
	int i;

	for (i = 0; i < VCMD_TIMER_MAX; i++) {
		tm = &dev->vcmd_timer[i];
		tm->id = i;
		tm->active = 0;
		tm->expired = 0;
		tm->period = 0;
		tm->owner = (void *)dev;
		tm->func = _vcmd_timer_cb;
		timer = &tm->timer;
#if (KERNEL_VERSION(4, 14, 0) > LINUX_VERSION_CODE)
		init_timer(timer);
		timer->function = tm->func;
		timer->data = (unsigned long)timer;
#else
		timer_setup(timer, tm->func, 0);
#endif
		//the expires time (ms)
		timer->expires = 0;
	}

#ifdef TIMEOUT_IRQ_TIMER
	tm = &dev->vcmd_timer[VCMD_TIMER_TIMEOUT];
	tm->period = VCMD_TIMER_TIMEOUT_INTERVAL;
#endif

#ifdef SUPPORT_TIMER_POLLING_ISR
	tm = &dev->vcmd_timer[VCMD_TIMER_POLLING];
	tm->period = VCMD_TIMER_POLLING_INTERVAL;
#endif

	tm = &dev->vcmd_timer[VCMD_TIMER_BUFFER_EMPTY];
	tm->period = VCMD_TIMER_BUFFER_EMPTY_INTERVAL;
}

/**
 * @brief modify vcmd timer by the specific vcmd timer id
 */
static void _vcmd_mod_timer(struct hantrovcmd_dev *dev, enum vcmd_timer_id id)
{
	struct vcmd_timer *tm;

	if (id >= VCMD_TIMER_MAX) {
		vcmd_klog(LOGLVL_ERROR, "%s: use error id to delete vcmd timer!\n",
				__func__);
		return;
	}

	tm = &dev->vcmd_timer[id];

	if (tm->active)
		mod_timer(&tm->timer, (jiffies + tm->period * HZ / 1000));
}

/**
 * @brief add vcmd timer by the specific vcmd timer id
 * @return 0: added a timer; < 0: add failed
 */
int _vcmd_add_timer(struct hantrovcmd_dev *dev, enum vcmd_timer_id id)
{
	struct vcmd_timer *tm;
	struct timer_list *timer;

	if (id >= VCMD_TIMER_MAX) {
		vcmd_klog(LOGLVL_ERROR, "%s: use error id to add vcmd timer!\n",
				__func__);
		return -1;
	}

	tm = &dev->vcmd_timer[id];

	if (tm->period == 0) {
		vcmd_klog(LOGLVL_WARNING, "%s: period of timer %d is zero!\n",
				__func__, id);
		return -2;
	}

	if (tm->active) {
		_vcmd_mod_timer(dev, id);
		return 0;
	}

	tm->active = 1;

	timer = &tm->timer;
	timer->expires = jiffies + tm->period * HZ / 1000;

	add_timer(timer);

	return 0;
}

/**
 * @brief delete vcmd timer by the specific vcmd timer id
 */
static void _vcmd_del_timer(struct hantrovcmd_dev *dev, enum vcmd_timer_id id)
{
	struct vcmd_timer *tm;

	if (id >= VCMD_TIMER_MAX) {
		vcmd_klog(LOGLVL_ERROR, "%s: use error id to delete vcmd timer!\n",
				__func__);
		return;
	}

	tm = &dev->vcmd_timer[id];

	if (tm->active) {
#if (KERNEL_VERSION(6, 15, 0) > LINUX_VERSION_CODE)
		del_timer(&tm->timer);
#else
		timer_delete(&tm->timer);
#endif
		tm->active = 0;
	}
}

void _dbg_log_instr(u32 offset, u32 instr, u32 *size, char *str)
{
	u32 opcode = instr & OPCODE_MASK;

	if (opcode == OPCODE_WREG) {
		int length = ((instr >> 16) & 0x3FF);

		snprintf(str, 512, "current cmdbuf data %d = 0x%08x => [%s %s %d 0x%x]\n",
			offset, instr, "WREG", ((instr >> 26) & 0x1) ? "FIX" : "",
			   length, (instr & 0xFFFF));
		*size = ((length + 2) >> 1) << 1;
	} else if (opcode == OPCODE_END) {
		snprintf(str, 512, "current cmdbuf data %d = 0x%08x => [%s]\n", offset,
			instr, "END");
		*size = 2;
	} else if (opcode == OPCODE_NOP) {
		snprintf(str, 512, "current cmdbuf data %d = 0x%08x => [%s]\n", offset,
			instr, "NOP");
		*size = 2;
	} else if (opcode == OPCODE_RREG) {
		int length = ((instr >> 16) & 0x3FF);

		snprintf(str, 512, "current cmdbuf data %d = 0x%08x => [%s %s %d 0x%x]\n",
			offset, instr, "RREG", ((instr >> 26) & 0x1) ? "FIX" : "",
			   length, (instr & 0xFFFF));
		*size = 4;
	} else if (opcode == OPCODE_JMP) {
		snprintf(str, 512, "current cmdbuf data %d = 0x%08x => [%s %s %s]\n",
			offset, instr, "JMP", ((instr >> 26) & 0x1) ? "RDY" : "",
			   ((instr >> 25) & 0x1) ? "IE" : "");
		*size = 4;
	} else if (opcode == OPCODE_STALL) {
		snprintf(str, 512, "current cmdbuf data %d = 0x%08x => [%s %s 0x%x]\n",
			offset, instr, "STALL", ((instr >> 26) & 0x1) ? "IM" : "",
			   (instr & 0xFFFF));
		*size = 2;
	} else if (opcode == OPCODE_CLRINT) {
		snprintf(str, 512, "current cmdbuf data %d = 0x%08x => [%s %d 0x%x]\n",
			offset, instr, "CLRINT", (instr >> 25) & 0x3,
			   (instr & 0xFFFF));
		*size = 2;
	} else if (opcode == OPCODE_M2M) {
		snprintf(str, 512, "current cmdbuf data %d = 0x%08x => [%s]\n",
			offset, instr, "M2M");
		*size = 6;
	} else if (opcode == OPCODE_MSET) {
		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s]\n",
			offset, instr, "MSET");
		*size = 4;
	} else if (opcode == OPCODE_M2MP) {
		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s]\n",
			offset, instr, "M2MP");
		*size = 6;
	} else {
		snprintf(str, 512, "current cmdbuf data %d = 0x%08x => [%s]\n",
			offset, instr, "UNKNOWN CMD");
		*size = 1;
	}
}

#ifdef DUMP_VCMDBUF
static void _dbg_log_cmdbuf(struct cmdbuf_obj *obj)
{
	u32 i, instr = 0, size = 0;
	char log_buf[512];

	vcmd_klog(LOGLVL_FLOW, "vcmd link, current cmdbuf content\n");
	for (i = 0; i < obj->cmdbuf_size / 4; i++) {
		if (i == instr) {
			//memset(log_buf, 0, sizeof(log_buf));
			_dbg_log_instr(i, *(obj->cmd_va + i), &size, log_buf);
			vcmd_klog(LOGLVL_FLOW, "%s", log_buf);
			instr += size;
		} else {
			vcmd_klog(LOGLVL_FLOW, "current cmdbuf data %d = 0x%x\n",
					i, *(obj->cmd_va + i));
		}
	}
}
#endif

#ifdef VCMD_DEBUG_INTERNAL
static void _dbg_log_last_cmd(struct cmdbuf_obj *obj)
{
	u32 *p, len, offset, size;
	char log_buf[512];

	vcmd_klog(LOGLVL_FLOW, "last cmdbuf content:\n");
	if (obj->has_jmp_cmd) {
		p = (void *)_get_jmp_cmd(obj);
		len = sizeof(struct cmd_jmp_t) / sizeof(u32);
	} else {
		p = (void *)_get_end_cmd(obj);
		len = sizeof(struct cmd_end_t) / sizeof(u32);
	}

	offset = p - obj->cmd_va;
	_dbg_log_instr(offset, *p, &size, log_buf);
	vcmd_klog(LOGLVL_FLOW, "%s", log_buf);
	len--;
	offset++;

	while (len--) {
		vcmd_klog(LOGLVL_FLOW, "current cmdbuf data %d = 0x%x\n",
						offset, *(obj->cmd_va + offset));
		offset++;
	}
}

static void _dbg_log_dev_regs(struct hantrovcmd_dev *dev, u32 dump)
{
	u32 i, reg_val;

	if (dump) {
		for (i = 0; i < ASIC_VCMD_SWREG_AMOUNT; i++) {
			reg_val = vcmd_read_reg((const void *)dev->hwregs, i * 4);
			vcmd_klog(LOGLVL_FLOW, "vcmd swreg%d: 0x%x\n", i, reg_val);
		}
	} else {
		for (i = 0; i < ASIC_VCMD_SWREG_AMOUNT; i++) {
			reg_val = *(dev->reg_mem_va + i);
			vcmd_klog(LOGLVL_FLOW, "ddr vcmd swreg%d: 0x%x\n", i, reg_val);
		}
	}
}
#endif

static void printk_vcmd_register_debug(const void *hwregs, char *info)
{
#ifdef VCMD_DEBUG_INTERNAL
	u32 i, fordebug;

	for (i = 0; i < ASIC_VCMD_SWREG_AMOUNT; i++) {
		fordebug = vcmd_read_reg((const void *)hwregs, i * 4);
		vcmd_klog(LOGLVL_FLOW, "%s vcmd register %d:0x%x\n", info, i,
			fordebug);
	}
#endif
}

static void _log_ioctl_cmd(unsigned int cmd)
{
#ifdef CONFIG_XRING_VPU
	vcmd_klog(LOGLVL_FLOW, "dec: ioctl cmd 0x%08x dir:%u type:%c nr:%u size:%d\n",
		cmd, _IOC_DIR(cmd), _IOC_TYPE(cmd), _IOC_NR(cmd), _IOC_SIZE(cmd));
#else
	vcmd_klog(LOGLVL_FLOW, "ioctl cmd 0x%08x\n", cmd);
#endif
}

/*======================= cmdbuf object management ================*/

/**
 * @brief initialize all of cmdbuf objs of vcmd driver handler.
 */
static void vcmd_init_objs(vcmd_mgr_t *vcmd_mgr)
{
	u32 i;
	struct cmdbuf_obj *obj;
	struct noncache_mem *m0, *m1;

	m0 = &vcmd_mgr->mem_vcmd;
	m1 = &vcmd_mgr->mem_status;
	for (i = 0; i < SLOT_NUM_CMDBUF; i++) {
		obj = &vcmd_mgr->objs[i];
		obj->cmdbuf_id = i;
		obj->cmdbuf_size = SLOT_SIZE_CMDBUF;
		obj->cmd_va = m0->va + CMDBUF_OFF_32(i);
		obj->cmd_pa = m0->pa + CMDBUF_OFF(i);
		obj->mmu_cmd_ba = m0->mmu_ba + CMDBUF_OFF(i);
#ifdef CONFIG_XRING_VPU
		obj->po = NULL;
#endif
		obj->status_size = SLOT_SIZE_STATUSBUF;
		obj->status_va = m1->va + STATUSBUF_OFF_32(i);
		obj->status_pa = m1->pa + STATUSBUF_OFF(i);
		obj->mmu_status_ba = m1->mmu_ba + STATUSBUF_OFF(i);
	}
}

/**
 * @brief initialize all of cmdbuf nodes of vcmd driver handler.
 */
static void vcmd_init_nodes(vcmd_mgr_t *vcmd_mgr)
{
	u32 i;

	for (i = 0; i < SLOT_NUM_CMDBUF; i++)
		vcmd_mgr->nodes[i].data = (void *)&vcmd_mgr->objs[i];

}

/**
 * @brief reset flag/status of cmdbuf obj specified by id.
 */
static void reset_cmdbuf_obj(vcmd_mgr_t *vcmd_mgr, u32 id)
{
	struct cmdbuf_obj *obj = &vcmd_mgr->objs[id];
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif

	obj->executing_status = CMDBUF_EXE_STATUS_OK;
	obj->cmdbuf_run_done = 0;
	obj->slice_run_done = 0;
	obj->cmdbuf_linked = 0;
	obj->cmdbuf_need_remove = 0;
	obj->core_id = 0xFFFF;
	obj->cmdbuf_size = SLOT_SIZE_CMDBUF;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)
	if (dec_dev->wfd_ops) {
		dec_dev->wm->slice_outbuf[id].xring_slice_mode = 0;
		dec_dev->wm->self_test.slice_cnt[id] = 0;
	}
#endif

	obj->has_jmp_cmd = 1;
	obj->jmp_ie = 0;
#ifdef SUPPORT_WATCHDOG
	obj->watchdog_triggered = 0;
#endif
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_CM_RUNTIME)
	obj->clk_rate = 0;
#endif

	atomic_set(&obj->need_restart, 0);
}

/**
 * @brief reset pointer of cmdbuf node specified by id.
 */
static void reset_cmdbuf_node(vcmd_mgr_t *vcmd_mgr, u32 id)
{
	struct bi_list_node  *node;

	node = &vcmd_mgr->nodes[id];
	node->next = NULL;
	node->prev = NULL;

	node = &vcmd_mgr->po_jobs[id];
	node->next = NULL;
	node->prev = NULL;
	node->data = NULL;
}

/**
 * @brief put a node to tail of si-list.
 */
static void _si_list_put(struct si_linked_list *list,
							struct si_linked_node *node)
{
	if (list->head == NULL) {
		list->head = list->tail = node;
	} else {
		list->tail->next = node;
		list->tail = node;
	}
	node->next = NULL;
}

/**
 * @brief get & remove a node from head of si-list.
 * @return struct si_linked_node *: NULL: no node got; other: the node.
 */
static struct si_linked_node *_si_list_get(struct si_linked_list *list)
{
	struct si_linked_node *node = list->head;

	if (list->head) {
		list->head = node->next;
		if (list->head == NULL)
			list->tail = NULL;
	}

	return node;
}

/**
 * @brief init a si-list.
 */
static void vcmd_init_si_list(struct si_linked_list *list)
{

	spin_lock_init(&list->spinlock);
	list->head = NULL;
	list->tail = NULL;
}

/**
 * @brief init free obj (cmdbuf) list of vcmd driver handler.
 */
static void vcmd_init_free_obj_list(vcmd_mgr_t *vcmd_mgr)
{
	u32 i;
	struct si_linked_list *list = &vcmd_mgr->free_obj_list;

	vcmd_init_si_list(list);
	sema_init(&vcmd_mgr->free_obj_sema, SLOT_NUM_CMDBUF);

	for (i = 0; i < SLOT_NUM_CMDBUF; i++) {
		list->nodes[i].data = (void *)&vcmd_mgr->objs[i];
		_si_list_put(list, &list->nodes[i]);
	}
}

/**
 * @brief acquire a free cmdbuf.
 * @param u32 *id: to store acquired free cmdbuf id.
 * @return int: 0: succeed; otherwise: failed.
 */
static int acquire_cmdbuf(vcmd_mgr_t *vcmd_mgr, u32 *id)
{
	struct si_linked_list *list = &vcmd_mgr->free_obj_list;
	struct si_linked_node *node;
	struct cmdbuf_obj *obj;

	if (down_killable(&vcmd_mgr->free_obj_sema)) {
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return -1;
	}

	spin_lock(&list->spinlock);
	node = _si_list_get(list);
	spin_unlock(&list->spinlock);

	if (node == NULL) {
		vcmd_klog(LOGLVL_ERROR, "%s: get NULL node!", __func__);
		return -1;
	}

	obj = (struct cmdbuf_obj *)node->data;
	obj->is_occupied = 1;
	*id = obj->cmdbuf_id;
	return 0;
}

/**
 * @brief return (release) a cmdbuf specified by id.
 */
static void return_cmdbuf(vcmd_mgr_t *vcmd_mgr, u32 id)
{
	struct si_linked_list *list = &vcmd_mgr->free_obj_list;
	struct si_linked_node *node = &list->nodes[id];
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)node->data;
	u32 is_free = 0;

	obj->po = NULL;

	spin_lock(&list->spinlock);
	if (obj->is_occupied == 0) {
		is_free = 1;
	} else {
		_si_list_put(list, node);
		obj->is_occupied = 0;
	}
	spin_unlock(&list->spinlock);
	if (is_free == 0)
		up(&vcmd_mgr->free_obj_sema);
}

/**
 * @brief get cmdbuf node by cmd physical addr.
 * @param addr_t pa: the cmd physical addr.
 * @return bi_list_node *: NULL: no cmdbuf found; otherwise: cmdbuf node.
 */
static bi_list_node *get_cmdbuf_node_by_addr(vcmd_mgr_t *vcmd_mgr,
									struct hantrovcmd_dev *dev, addr_t pa)
{
	bi_list_node *node;
	struct cmdbuf_obj *obj;

	u32 id;
	addr_t pa_base = vcmd_mgr->mem_vcmd.pa - vcmd_mgr->pa_trans_offset;

	id = (pa - pa_base) / SLOT_SIZE_CMDBUF;
	if (CMDBUF_ID_CHECK(id) < 0)
		return NULL;

	obj = &vcmd_mgr->objs[id];
	node = &vcmd_mgr->nodes[id];

	if (obj->core_id != dev->core_id) {
		vcmd_klog(LOGLVL_ERROR, "cmdbuf is not in dev[%d] list !!\n", dev->core_id);
		return NULL;
	}

	return node;
}

/**
 * @brief get the va of vcmdbuf obj's JMP cmd.
 */
static struct cmd_jmp_t *_get_jmp_cmd(struct cmdbuf_obj *obj)
{
	u8 *p = (u8 *)obj->cmd_va;

	p += obj->cmdbuf_size - sizeof(struct cmd_jmp_t);
	return (struct cmd_jmp_t *)p;
}

/**
 * @brief get the va of vcmdbuf obj's END cmd.
 */
static struct cmd_end_t *_get_end_cmd(struct cmdbuf_obj *obj)
{
	u8 *p = (u8 *)obj->cmd_va;

	p += obj->cmdbuf_size - sizeof(struct cmd_end_t);
	return (struct cmd_end_t *)p;
}

/**
 * @brief set jmp cmd in the cmdbuf header,
 * the jmp cmd is the 1st cmd of specified cmdbuf.
 */
static void _set_jmp_cmd(struct hantrovcmd_dev *dev, struct cmdbuf_obj *obj)
{
	addr_t cmd_mem_ba;
	struct cmd_jmp_t *cmd_jmp;
	u16 jmp_len = 0;

	cmd_mem_ba = obj->cmd_pa - dev->pa_trans_offset;
	if (dev->mmu_enable)
		cmd_mem_ba = (addr_t)obj->mmu_cmd_ba;

	/* config first jmp cmd:
	 *    JMP_RDY
	 *    next cmdbuf addr
	 *    next cmdbuf id
	 */
	jmp_len = sizeof(struct cmd_jmp_t);
	cmd_mem_ba += jmp_len;
	cmd_jmp = (struct cmd_jmp_t *)obj->cmd_va;
	CMD_SET_ADDR(cmd_jmp, cmd_mem_ba);
	cmd_jmp->opcode = OPCODE_JMP | JMP_RDY(1) |
		JMP_NEXT_LEN((obj->cmdbuf_size + 7) / 8 - jmp_len / 8);
	cmd_jmp->id = obj->cmdbuf_id;
}

/**
 * @brief set rreg cmd in the cmdbuf header ,
 * the rreg cmd is the 1st/2nd cmd of specified cmdbuf.
 */
static void _set_rreg_cmd(struct hantrovcmd_dev *dev, struct cmdbuf_obj *obj)
{
	addr_t reg_mem_ba;
	struct cmd_rreg_t *cmd_rreg;
	u8 *p;
	u16 jmp_len = 0;

	if (dev->hw_version_id <= HW_ID_1_0_C)
		return;

	reg_mem_ba = dev->reg_mem_ba;
	if (dev->mmu_enable)
		reg_mem_ba = (addr_t)dev->mmu_reg_mem_ba;

	/* first jmp cmd length */
	if (dev->hw_version_id <= HW_ID_1_5_4 && obj->has_jmp_cmd)
		jmp_len = sizeof(struct cmd_jmp_t);
	//read vcmd executing ID register into ddr memory.
	p = (u8 *)obj->cmd_va;
	cmd_rreg = (struct cmd_rreg_t *)(p + jmp_len);
	cmd_rreg->opcode = OPCODE_RREG | RREG_MODE(RREG_ADDR_INC) |
						RREG_LEN(1) |
						RREG_START_ADDR(REG_ID_CMDBUF_EXE_ID * 4);
	CMD_SET_ADDR(cmd_rreg, reg_mem_ba + REG_ID2_CMDBUF_EXE_ID * 4);
	cmd_rreg->padding = 0;
}

/**
 * @brief set bus-address to rreg cmd with dev reg mem ba,
 * the rreg cmd is the last one cmd of specified cmdbuf.
 */
static void _set_rreg_addr(struct hantrovcmd_dev *dev, struct cmdbuf_obj *obj)
{
	addr_t reg_mem_ba;
	struct cmd_rreg_t *cmd_rreg;
	u8 *p;

	if (dev->hw_version_id <= HW_ID_1_0_C)
		return;

	reg_mem_ba = dev->reg_mem_ba;
	if (dev->mmu_enable)
		reg_mem_ba = (addr_t)dev->mmu_reg_mem_ba;

	//read vcmd all registers into ddr memory.
	if (obj->has_jmp_cmd)
		p = (u8 *)_get_jmp_cmd(obj);
	else
		p = (u8 *)_get_end_cmd(obj);
	cmd_rreg = (struct cmd_rreg_t *)(p - sizeof(struct cmd_rreg_t));
	CMD_SET_ADDR(cmd_rreg, reg_mem_ba);
}

/**
 * @brief set cmds of specified cmdbuf.
 */
static void _set_cmds(struct hantrovcmd_dev *dev, struct cmdbuf_obj *obj)
{
	/* set first jmp cmd */
	if (dev->hw_version_id <= HW_ID_1_5_4 && obj->has_jmp_cmd)
		_set_jmp_cmd(dev, obj);
	/* set 1st/2nd rreg cmd */
	_set_rreg_cmd(dev, obj);
	/* set last cmd bus address */
	_set_rreg_addr(dev, obj);
}

/**
 * @brief set intr-enable bit of JMP cmd in specified cmdbuf.
 */
static void _set_jmp_ie(struct cmdbuf_obj *obj)
{
	struct cmd_jmp_t *cmd_jmp;

	cmd_jmp = _get_jmp_cmd(obj);
	obj->jmp_ie = 1;
	cmd_jmp->opcode |= JMP_IE(1);
}

/**
 * @brief update intr-enable bit of JMP cmd in specified cmdbuf.
 */
static void _update_jmp_ie(struct hantrovcmd_dev *dev, struct cmdbuf_obj *obj)
{
	struct cmd_jmp_t *cmd_jmp;

	if (obj->has_jmp_cmd) {
		//update dev->duration and adjust JMP_IE accordingly
		if (obj->jmp_ie) {
			dev->duration = 0;
		} else {
			dev->duration += obj->workload;
			if (dev->duration >= VCMD_INTR_INTERVAL ||
				obj->priority == CMDBUF_PRIORITY_HIGH) {
				_set_jmp_ie(obj);
				dev->duration = 0;
			}
		}
	}
}

/**
 * @brief link 2 specified cmdbufs' data by JMP cmd of prev comdbuf.
 */
static void dev_link_cmdbuf(struct hantrovcmd_dev *dev,
								bi_list_node *prev_node,
								bi_list_node *next_node)
{
	struct cmdbuf_obj *next_obj, *prev_obj;
	struct cmd_jmp_t *cmd_jmp;
	addr_t next_ba;
	u32 op, next_len;

	if (!prev_node)
		return;

	prev_obj = (struct cmdbuf_obj *)prev_node->data;

	if (prev_obj->has_jmp_cmd) {
		cmd_jmp = _get_jmp_cmd(prev_obj);
		if (!next_node) {
			// If next cmdbuf is not available, set the RDY to 0.
			op = cmd_jmp->opcode;
			cmd_jmp->opcode = OPCODE_JMP |
								JMP_RDY(0) | JMP_IE(JMP_G_IE(op)) |
								JMP_NEXT_LEN(0);
		} else {
			next_obj = (struct cmdbuf_obj *)next_node->data;
			if (dev->hw_version_id > HW_ID_1_0_C) {
				//set next cmdbuf id
				cmd_jmp->id = next_obj->cmdbuf_id;
			}
			next_ba = next_obj->cmd_pa - dev->pa_trans_offset;
			if (dev->mmu_enable)
				next_ba = (addr_t)next_obj->mmu_cmd_ba;

			CMD_SET_ADDR(cmd_jmp, next_ba);
			op = cmd_jmp->opcode;
			if (dev->hw_version_id <= HW_ID_1_5_4)
				next_len = JMP_NEXT_LEN(sizeof(struct cmd_jmp_t) / 8);
			else
				next_len = JMP_NEXT_LEN((next_obj->cmdbuf_size + 7) / 8);
			cmd_jmp->opcode = OPCODE_JMP |
								JMP_RDY(1) | JMP_IE(JMP_G_IE(op)) |
								next_len;
		}
	}

#ifdef VCMD_DEBUG_INTERNAL
	_dbg_log_last_cmd(prev_obj);
#endif
}

/**
 * @brief create a process object
 */
static struct proc_obj *create_process_object(void)
{
	struct proc_obj *po;

	po = vmalloc(sizeof(struct proc_obj));
	if (!po) {
		vcmd_klog(LOGLVL_ERROR, "%s: vmalloc failed!\n", __func__);
		return NULL;
	}

	memset(po, 0, sizeof(struct proc_obj));
	spin_lock_init(&po->spinlock);
	init_waitqueue_head(&po->resource_waitq);
	init_waitqueue_head(&po->job_waitq);

	spin_lock_init(&po->job_lock);
	init_bi_list(&po->job_done_list);
	return po;
}

/**
 * @brief free a process object
 */
static void free_process_object(struct proc_obj *po)
{
	if (!po) {
		vcmd_klog(LOGLVL_ERROR, "%s: po is NULL!\n", __func__);
		return;
	}
	vfree(po);
}

/**
 * @brief add done obj to job_done_list of its po, wake-up job_waitq if needed.
 */
static void proc_add_done_job(vcmd_mgr_t *vcmd_mgr, struct cmdbuf_obj *obj)
{
	u16 id = obj->cmdbuf_id;
	struct proc_obj *po;
	struct bi_list *list;
	u32 is_empty, is_wait;
	struct hantrovcmd_dev *dev;

	if (!obj->po) {
		vcmd_klog(LOGLVL_BRIEF, "%s: the po and cmdbufs of this po has been released!\n",
						__func__);
		return;
	}

	po = obj->po;
	list = &po->job_done_list;
#ifdef CONFIG_XRING_VPU
	if (obj->core_id > 0) {
		/* should not happen */
		vcmd_klog(LOGLVL_ERROR, "%s:obj->core_id(%d) > 0!\n",
		    __func__, obj->core_id);
		return;
	}
#endif
	dev = &vcmd_mgr->dev_ctx[obj->core_id];

	spin_lock(&po->job_lock);

	if (vcmd_mgr->po_jobs[id].data) {
		//already in job-done list, do nothing
		spin_unlock(&po->job_lock);
		return;
	}

	vcmd_mgr->po_jobs[id].data = (void *)&vcmd_mgr->objs[id];
	is_empty = (list->head == NULL);
	is_wait = po->in_wait;
	po->in_wait = 0;
	bi_list_insert_node_tail(list, &vcmd_mgr->po_jobs[id]);

	spin_unlock(&po->job_lock);

	if (is_empty || is_wait)
		wake_up_interruptible_all(&po->job_waitq);
}

/**
 * @brief get & remove a done obj from po's job_done_list.
 * @param struct cmdbuf_obj **pobj: *pobj==NULL: get head node from list.
 *									otherwise, get specified node from list.
 * @return int: 0: no done obj; 1: obj is done.
 */
static int proc_get_done_job(vcmd_mgr_t *vcmd_mgr, struct proc_obj *po,
									struct cmdbuf_obj **pobj)
{

	struct bi_list *list = &po->job_done_list;
	bi_list_node *node;
	struct cmdbuf_obj *obj = NULL;
	int is_done = 0;

	spin_lock(&po->job_lock);
	node = list->head;

	if (po->need_to_released) {
		spin_unlock(&po->job_lock);
		return 1;
	}

	if (node == NULL) {
		// job done list is empty
		po->in_wait = 1;
		spin_unlock(&po->job_lock);
		return 0;
	}

	if (*pobj == NULL) {
		//any po's cmdbuf ready, return head of job_done_list
		*pobj = (struct cmdbuf_obj *)node->data;
		is_done = 1;
	} else {
		//specified cmdbuf ready?
		obj = *pobj;
		if (obj->cmdbuf_run_done || (obj->slice_run_done == 2)) {
			// check if the obj is in job done list
			while (node && node->data != (void *)obj)
				node = node->next;

			if (node == NULL) {
				vcmd_klog(LOGLVL_BRIEF, "%s: cmdbuf[%d] is done, but not in done-list!\n",
						__func__, obj->cmdbuf_id);
			} else {
				vcmd_klog(LOGLVL_BRIEF, "%s: cmdbuf[%d] is done!\n", __func__, obj->cmdbuf_id);
				is_done = 1;
			}
		}
	}

	if (is_done) {
		bi_list_remove_node(list, &vcmd_mgr->po_jobs[(*pobj)->cmdbuf_id]);
		vcmd_mgr->po_jobs[(*pobj)->cmdbuf_id].data = NULL;
	} else {
		po->in_wait = 1;
	}

	spin_unlock(&po->job_lock);

	return is_done;
}

/**
 * @brief remove a job (cmdbuf node) from device work_list,
 * and de-link from cmdbuf jmp list
 * @return int: 1: succeed; 0: failed, the node's JMP cmd is still used by hw.
 */
static int dev_delink_job(struct hantrovcmd_dev *dev,
											bi_list_node *node)
{
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)node->data;
	unsigned long flags;
#ifdef CONFIG_XRING_VPU
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);
#endif

	if (obj->cmdbuf_linked == 0) {
		//already de-linked or not link into work list yet
		return 1;
	}

	spin_lock_irqsave(dev->spinlock, flags);
	if (dev->state != VCMD_STATE_WORKING ||
		obj->has_jmp_cmd == 0 || node->next) {
		spin_unlock_irqrestore(dev->spinlock, flags);
		//delink cmdbuf, and remove node from work list.
		dev_link_cmdbuf(dev, node->prev, node->next);
		bi_list_remove_node(&dev->work_list, node);
		obj->cmdbuf_linked = 0;
#ifdef CONFIG_XRING_VPU
		if (!dec_dev) {
			vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
			return -EINVAL;
		}
		if (dec_dev->clk_ops)
			dec_dev->clk_ops->clk_mgr_update((void *)vcmd_mgr, (void *)obj, CLK_MGR_POP);
#endif
		return 1;
	}
	spin_unlock_irqrestore(dev->spinlock, flags);
	// Not remove the last node, its JMP cmd is needed to link new cmd.
	return 0;
}

/**
 * @brief remove a job (cmdbuf node) from device work_list,
 *  and de-link from cmdbuf jmp list
 * used for cleanup the work_list.
 */
static int dev_delink_job2(struct hantrovcmd_dev *dev,
											bi_list_node *node)
{
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)node->data;
#ifdef CONFIG_XRING_VPU
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);
#endif

	if (obj->cmdbuf_linked == 0) {
		//already de-linked or not link into work list yet
		return 0;
	}

	//delink cmdbuf, and remove node from work list.
	dev_link_cmdbuf(dev, node->prev, node->next);
	bi_list_remove_node(&dev->work_list, node);
	obj->cmdbuf_linked = 0;
#ifdef CONFIG_XRING_VPU
	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
	if (dec_dev->clk_ops)
		dec_dev->clk_ops->clk_mgr_update((void *)vcmd_mgr, (void *)obj, CLK_MGR_POP);
#endif

	return 0;
}

/**
 * @brief add a job to tail of device work_list,
 *  and link to cmdbuf jmp list if needed.
 */
static int dev_add_job(struct hantrovcmd_dev *dev, bi_list_node *job_node)
{

	struct cmdbuf_obj *obj;

	obj = (struct cmdbuf_obj *)job_node->data;
	_set_cmds(dev, obj);

	bi_list_insert_node_tail(&dev->work_list, job_node);
	_update_jmp_ie(dev, obj);

#ifdef SUPPORT_DBGFS
	_dbgfs_record_active_start_time(dev->dbgfs_info);
#endif

	dev_link_cmdbuf(dev, job_node->prev, job_node);
	obj->core_id = dev->core_id;
	obj->cmdbuf_linked = 1;
#ifdef CONFIG_XRING_VPU
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
	if (dec_dev->clk_ops)
		dec_dev->clk_ops->clk_mgr_update((void *)vcmd_mgr, (void *)obj, CLK_MGR_PUSH);
#endif
	return 0;
}

/**
 * @brief insert job_node prior to base_node of dev work_list,
 *  and insert to cmdbuf jmp list accordingly if needed.
 */
static int dev_insert_job(struct hantrovcmd_dev *dev,
							bi_list_node *base_node,
							bi_list_node *job_node)
{
	struct cmdbuf_obj *obj;

	obj = (struct cmdbuf_obj *)job_node->data;
	_set_cmds(dev, obj);

	bi_list_insert_node_before(&dev->work_list, base_node, job_node);
	if (obj->has_jmp_cmd && obj->priority == CMDBUF_PRIORITY_HIGH)
		_set_jmp_ie(obj);

#ifdef SUPPORT_DBGFS
	_dbgfs_record_active_start_time(dev->dbgfs_info);
#endif

	dev_link_cmdbuf(dev, job_node->prev, job_node);
	dev_link_cmdbuf(dev, job_node, job_node->next);
	obj->core_id = dev->core_id;
	obj->cmdbuf_linked = 1;
#ifdef CONFIG_XRING_VPU
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
	if (dec_dev->clk_ops)
		dec_dev->clk_ops->clk_mgr_update((void *)vcmd_mgr, (void *)obj, CLK_MGR_PUSH);
#endif
	return 0;
}

/**
 * @brief remove a job from dev work_list,
 *  de-link it from cmdbuf jmp list if needed, and return the cmdbuf.
 */
static int dev_remove_job(vcmd_mgr_t *vcmd_mgr,
							struct hantrovcmd_dev *dev, bi_list_node *node)
{
	struct cmdbuf_obj *obj;

	obj = (struct cmdbuf_obj *)node->data;

	vcmd_klog(LOGLVL_FLOW, "Delink and remove cmdbuf [%d] from dev [%d].\n",
			obj->cmdbuf_id, dev->core_id);
	if (node->prev) {
		vcmd_klog(LOGLVL_BRIEF, "prev cmdbuf [%d].\n",
			((struct cmdbuf_obj *)node->prev->data)->cmdbuf_id);
	} else {
		vcmd_klog(LOGLVL_BRIEF, "NO prev cmdbuf.\n");
	}

	if (node->next) {
		vcmd_klog(LOGLVL_BRIEF, "next cmdbuf [%d].\n",
			   ((struct cmdbuf_obj *)node->next->data)->cmdbuf_id);
	} else {
		vcmd_klog(LOGLVL_BRIEF, "NO next cmdbuf.\n");
	}

	if (dev_delink_job(dev, node))
		return_cmdbuf(vcmd_mgr, obj->cmdbuf_id);

	return 0;
}

#ifdef CONFIG_XRING_VPU
static int xring_dev_remove_job(vcmd_mgr_t *vcmd_mgr,
					struct hantrovcmd_dev *dev, bi_list_node *node, const char *caller)
{
	struct cmdbuf_obj *obj;

	obj = (struct cmdbuf_obj *)node->data;

	vcmd_klog(LOGLVL_FLOW, "Delink and remove cmdbuf [%d] from dev [%d].\n",
			obj->cmdbuf_id, dev->core_id);
	if (node->prev) {
		vcmd_klog(LOGLVL_BRIEF, "caller(%s) curr cmdbuf[%d], prev cmdbuf [%d].\n",
			caller, obj->cmdbuf_id,
			((struct cmdbuf_obj *)node->prev->data)->cmdbuf_id);
	} else {
		vcmd_klog(LOGLVL_BRIEF, "caller(%s) curr cmdbuf[%d], NO prev cmdbuf.\n",
				caller, obj->cmdbuf_id);
	}

	if (node->next) {
		vcmd_klog(LOGLVL_BRIEF, "caller(%s) curr cmdbuf[%d], next cmdbuf [%d].\n",
			   caller, obj->cmdbuf_id,
			   ((struct cmdbuf_obj *)node->next->data)->cmdbuf_id);
	} else {
		vcmd_klog(LOGLVL_BRIEF, "caller(%s) curr cmdbuf[%d], NO next cmdbuf.\n",
			caller, obj->cmdbuf_id);
	}

	if (dev_delink_job(dev, node))
		return_cmdbuf(vcmd_mgr, obj->cmdbuf_id);

	return 0;
}
#endif

/**
 * @brief remove a job from dev work_list,
 *  de-link it from cmdbuf jmp list, and return the cmdbuf.
 * used for cleanup jobs from work_list.
 */
static int dev_remove_job2(vcmd_mgr_t *vcmd_mgr,
							struct hantrovcmd_dev *dev, bi_list_node *node)
{
	struct cmdbuf_obj *obj;

	obj = (struct cmdbuf_obj *)node->data;

	vcmd_klog(LOGLVL_FLOW, "Delink and remove cmdbuf [%d] from dev [%d].\n",
			obj->cmdbuf_id, dev->core_id);
	if (node->prev) {
		vcmd_klog(LOGLVL_BRIEF, "prev cmdbuf [%d].\n",
			   ((struct cmdbuf_obj *)node->prev->data)->cmdbuf_id);
	} else {
		vcmd_klog(LOGLVL_BRIEF, "NO prev cmdbuf.\n");
	}
	if (node->next) {
		vcmd_klog(LOGLVL_BRIEF, "next cmdbuf [%d].\n",
			   ((struct cmdbuf_obj *)node->next->data)->cmdbuf_id);
	} else {
		vcmd_klog(LOGLVL_BRIEF, "NO next cmdbuf.\n");
	}

	dev_delink_job2(dev, node);

	return_cmdbuf(vcmd_mgr, obj->cmdbuf_id);

	return 0;
}

/**
 * @brief get remain (un-do) jobs count from dev work_list,
 */
static u32 dev_get_job_num(struct hantrovcmd_dev *dev)
{
	struct cmdbuf_obj *obj;
	bi_list_node *node = dev->work_list.head;
	u32 num = 0;

	while (node) {
		obj = (struct cmdbuf_obj *)node->data;
		if (obj->cmdbuf_run_done == 0)
			num++;
		node = node->next;
	}
	return num;
}

/**
 * @brief calculate workload after specified node in dev work_list.
 */
static u64 calc_workload_after_node(bi_list_node *node)
{
	u64 sum = 0;
	struct cmdbuf_obj *obj;

	while (node) {
		obj = (struct cmdbuf_obj *)node->data;
		sum += obj->workload;
		node = node->next;
	}
	return sum;
}

/**
 * @brief check if specified device is in core_mask
 * @return int: 1: device is in core_mask; 0: not in core_mask.
 */
static int is_supported_core(u32 core_mask, u16 dev_id)
{
	if (core_mask && ((core_mask >> dev_id) & 0x1))
		return 1; //found one supported core

	return 0; //not found the supported core
}

struct sub_ip_init_cfg {
	u32 reg_id;
	u32 reg_val;
};

#ifdef SUPPORT_AXIFE
struct sub_ip_init_cfg axife_init_cfg[] = {
	{AXI_REG10_SW_FRONTEND_EN, 0x02},
	{AXI_REG11_SW_WORK_MODE, 0x00},
	{0xffff, }	//end guard
};
#endif

#ifdef SUPPORT_MMU
struct sub_ip_init_cfg mmu_init_cfg[] = {
	{MMU_REG_ADDRESS, 0x0000},		//not move, sw will update mmu addr LSB to index0
	{MMU_REG_ADDRESS_MSB, 0x0000},	//not move, sw will update mmu addr MSB to index1
#ifdef SUPPORT_48PA_MMU
	{MMU_REG_ARRAY_SIZE, 0x0001},
#endif
	{MMU_REG_PAGE_TABLE_ID, 0x10000},
	{MMU_REG_PAGE_TABLE_ID, 0x00000},
	{MMU_REG_CONTROL, 0x0001},
	{0xffff, }	//end guard
};
#endif

#ifdef AXI2TO1_SUPPORT
struct sub_ip_init_cfg axi2to1_init_cfg[] = {
	{AXI2TO1_REG6_SW_IRQ_EN, 0xffffffff}, // axi2to1 irq enable
	{AXI2TO1_REG7_SW_TIMEOUT_CYCLES, 0x40000000} // axife flush timeout cycles
};
#endif

#ifdef HANTROVCMD_ENABLE_IP_SUPPORT
/**
 * @brief set reg id/val of specified sub-ip to init-cmd regs.
 */
static void _set_module_init_cmds(struct hantrovcmd_dev *dev, u32 module_id,
									struct sub_ip_init_cfg *module_cfg)
{
	u16 reg_off = dev->subsys_info->reg_off[module_id];
	u32 opcode = OPCODE_WREG | WREG_MODE(WREG_ADDR_FIX) | WREG_LEN(1);

	if (reg_off == 0xffff)
		return;

	while (module_cfg->reg_id != 0xffff) {
		dev->reg_mirror[dev->init_cmd_idx++] = opcode |
												(reg_off + module_cfg->reg_id);
		dev->reg_mirror[dev->init_cmd_idx++] = module_cfg->reg_val;
		module_cfg++;
	}
}
#endif

/**
 * @brief set init-cmd regs to init sub-ips if necessary.
 */
static void vcmd_set_init_cmds(struct hantrovcmd_dev *dev)
{
#ifdef HANTROVCMD_ENABLE_IP_SUPPORT
	u32 i;

	dev->init_cmd_idx = VCMD_REG_ID_SW_INIT_CMD0;

#ifdef SUPPORT_AXIFE
	//enable AXIFE by VCMD
	_set_module_init_cmds(dev, SUB_MOD_AXIFE, axife_init_cfg);
#endif

#ifdef AXI2TO1_SUPPORT
	_set_module_init_cmds(dev, SUB_MOD_AXI2TO1, axi2to1_init_cfg);
#endif

#ifdef SUPPORT_MMU
	//enable MMU by VCMD
	if (dev->mmu_enable) {
		u64 mmu_addr = GetMMUAddress(((vcmd_mgr_t *)dev->handler)->g_mmu);

		vcmd_klog(LOGLVL_FLOW, "%s: mmu address = 0x%llx", __func__, mmu_addr);
		mmu_init_cfg[0].reg_val = (u32)mmu_addr;
		mmu_init_cfg[1].reg_val = (u32)(mmu_addr >> 32);
#ifdef SUPPORT_48PA_MMU
		mmu_init_cfg[2].reg_val = GetMMUPageTableArraySize(((vcmd_mgr_t *)dev->handler)->g_mmu);
#endif
		_set_module_init_cmds(dev, SUB_MOD_MMU, mmu_init_cfg);
		_set_module_init_cmds(dev, SUB_MOD_MMU_WR, mmu_init_cfg);
	}
#endif //SUPPORT_MMU

	//finished with END command
	dev->reg_mirror[dev->init_cmd_idx++] = OPCODE_END;
	dev->reg_mirror[dev->init_cmd_idx++] = 0x00;

	for (i = VCMD_REG_ID_SW_INIT_CMD0; i < dev->init_cmd_idx; i++)
		vcmd_write_reg((const void *)dev->hwregs, i*4, dev->reg_mirror[i]);
#endif //HANTROVCMD_ENABLE_IP_SUPPORT
}

/**
 * @brief reset all vcmd hw devices.
 */
#ifdef CONFIG_XRING_VPU
void vcmd_reset_asic(vcmd_mgr_t *vcmd_mgr)
#else
static void vcmd_reset_asic(vcmd_mgr_t *vcmd_mgr)
#endif
{
	int n;
	u32 status;
	struct hantrovcmd_dev *dev = vcmd_mgr->dev_ctx;

	for (n = 0; n < vcmd_mgr->subsys_num; n++) {
		if (dev[n].hwregs) {
			//disable interrupt at first
			vcmd_write_reg((const void *)dev[n].hwregs,
					   VCMD_REGISTER_INT_CTL_OFFSET, 0x0000);
			//reset core
			vcmd_write_reg((const void *)dev[n].hwregs,
					   VCMD_REGISTER_CONTROL_OFFSET, 0x0004);
			//read status register
			status = vcmd_read_reg((const void *)dev[n].hwregs,
						   VCMD_REGISTER_INT_STATUS_OFFSET);
			//clean status register
			vcmd_write_reg((const void *)dev[n].hwregs,
					   VCMD_REGISTER_INT_STATUS_OFFSET, status);
			//when reset core need clear reg[3]
			vcmd_write_reg((const void *)dev[n].hwregs,
							VCMD_REGISTER_EXE_CMDBUF_COUNT_OFFSET, 0x0000);
		}
	}
}

/**
 * @brief reset core to the specified vcmd hw device.
 */
static void vcmd_reset_current_asic(struct hantrovcmd_dev *dev)
{
	u32 status;

	u8 *hwregs = dev->hwregs;

	if (hwregs) {
		//disable interrupt at first
		vcmd_write_reg((const void *)hwregs,
				   VCMD_REGISTER_INT_CTL_OFFSET, 0x0000);
		//reset core
		vcmd_write_reg((const void *)hwregs,
				   VCMD_REGISTER_CONTROL_OFFSET, 0x0004);
		//read status register
		status = vcmd_read_reg((const void *)hwregs,
					   VCMD_REGISTER_INT_STATUS_OFFSET);
		//clean status register
		vcmd_write_reg((const void *)hwregs,
				   VCMD_REGISTER_INT_STATUS_OFFSET, status);
		//when reset core need clear reg[3]
		vcmd_write_reg((const void *)hwregs,
						VCMD_REGISTER_EXE_CMDBUF_COUNT_OFFSET, 0x0000);
	}
}

#ifdef VCARB_REQUEST
/**
 * @brief vcmd get online for arbiter
 */
void vcmd_online_for_arbiter(const u8 *hwregs)
{
	u32 arbiter_cfg;

	arbiter_cfg = ioread32((void __iomem *)(hwregs +
							VCMD_REGISTER_ARBITER_CONFIG_OFFSET));
	iowrite32((arbiter_cfg | VCMD_ARBITER_ENABLE),
			(void __iomem *)(hwregs +
			VCMD_REGISTER_ARBITER_CONFIG_OFFSET));
}

/**
 * @brief vcmd get offline for arbiter
 */
void vcmd_offline_for_arbiter(const u8 *hwregs)
{
	// vcmd offline
	iowrite32(0, (void __iomem *)(hwregs +
			VCMD_REGISTER_ARBITER_CONFIG_OFFSET));
}

/**
 * @brief vcmd request arbiter manully
 */
void vcmd_request_arbiter(void *_vcmd_mgr, u32 subsys_id)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)_vcmd_mgr;
	struct hantrovcmd_dev *dev = &vcmd_mgr->dev_ctx[subsys_id];
	u8 *hwregs = dev->hwregs;

	if (dev->hw_feature.vcarb_ver == 0)
		return;
	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0)
		vcmd_online_for_arbiter(hwregs);

	iowrite32(0x0, (void __iomem *)(hwregs +
			VCMD_REGISTER_ARB_OFFSET));
	iowrite32(0x1, (void __iomem *)(hwregs +
			VCMD_REGISTER_ARB_OFFSET));
	while ((ioread32((void __iomem *)(hwregs +
		VCMD_REGISTER_ARB_OFFSET)) & 0x4) == 0)
		schedule();
}

/**
 * @brief release arbiter from keep serving vcmd
 */
void vcmd_release_arbiter(void *_vcmd_mgr, u32 subsys_id)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)_vcmd_mgr;
	struct hantrovcmd_dev *dev = &vcmd_mgr->dev_ctx[subsys_id];
	u8 *hwregs = dev->hwregs;

	if (dev->hw_feature.vcarb_ver == 0)
		return;
	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0)
		vcmd_offline_for_arbiter(hwregs);

	// write arb_fe to clear arb_req
	iowrite32(0x2, (void __iomem *)(hwregs +
			VCMD_REGISTER_ARB_OFFSET));
}
#endif // VCARB_REQUEST

/**
 * @brief start a vcmd hw device to run the 1st not-done job in its work list.
 */
static void vcmd_start(struct hantrovcmd_dev *dev)
{
	struct cmdbuf_obj *obj = NULL;
	const void *hwregs = (const void *)dev->hwregs;
	bi_list_node *node;
	u32 *reg_mirror = dev->reg_mirror;
	addr_t cmd_ba;
	u32 ba_msb = 0;
#ifdef CONFIG_XRING_VPU
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif
	if (!XRING_POWER_IS_DESIRED(dec_dev))
		return;

	if (dev->state == VCMD_STATE_POWER_OFF) {
		vcmd_klog(LOGLVL_BRIEF, "%s: vcmd is in power off state!\n", __func__);
		return;
	}

	if (dev->state == VCMD_STATE_WORKING) {
		vcmd_klog(LOGLVL_BRIEF, "%s: vcmd is already in working state!\n", __func__);
		return;
	}

	dev->sw_cmdbuf_rdy_num = dev_get_job_num(dev);
	node = dev->work_list.head;
	while (node && ((struct cmdbuf_obj *)node->data)->cmdbuf_run_done)
		node = node->next;

	if (dev->sw_cmdbuf_rdy_num == 0 || node == NULL) {
		vcmd_klog(LOGLVL_BRIEF, "%s: no cmdbuf to start yet!\n", __func__);
#ifdef SUPPORT_WATCHDOG
		_vcmd_watchdog_stop(dev);
#endif
		return;
	}

	obj = (struct cmdbuf_obj *)node->data;

	printk_vcmd_register_debug(hwregs, "vcmd start enters");
	vcmd_klog(LOGLVL_FLOW, "vcmd start for cmdbuf id %d, cmdbuf_run_done = %d, dev->state = %d\n",
							obj->cmdbuf_id, obj->cmdbuf_run_done, dev->state);

	//init HWIF_VCMD_EXE_CMDBUF_COUNT
	vcmd_write_register_value(hwregs, reg_mirror, HWIF_VCMD_EXE_CMDBUF_COUNT, 0);

	vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_RDY_CMDBUF_COUNT,
							dev->sw_cmdbuf_rdy_num);

	if (dev->state == VCMD_STATE_POWER_ON) {
		//0x40
	#ifdef HANTROVCMD_ENABLE_IP_SUPPORT
		//when start vcmd, first vcmd is init mode
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_INIT_ENABLE, dev->init_mode);
	#endif
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_AXI_CLK_GATE_DISABLE, 0);
		vcmd_set_reg_mirror(reg_mirror,
						HWIF_VCMD_MASTER_OUT_CLK_GATE_DISABLE, APB_CLK_MODE);
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_CORE_CLK_GATE_DISABLE, 0);
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_ABORT_MODE, dev->abort_mode);
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_RESET_CORE, 0);
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_RESET_ALL, 0);
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_START_TRIGGER, 0);
		//0x48
		if (dev->hw_feature.vcarb_ver) {
			if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0)
				vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_IRQ_ARBRST_EN, 1);
			vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_IRQ_ARBERR_EN, 0);
		}
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_IRQ_JMP_EN, 1);

		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_IRQ_ABORT_EN, 1);
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_IRQ_CMDERR_EN, 1);
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_IRQ_TIMEOUT_EN, 1);
		if (dev->hw_version_id >= HW_ID_1_6_0) {
			vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_IRQ_BUSERR_EN, 1);
		} else {
			/* not report bus err interrup before v1.6.0*/
			vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_IRQ_BUSERR_EN, 0);
		}
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_IRQ_ENDCMD_EN, 1);
		//0x4c
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_TIMEOUT_ENABLE, 1);
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_TIMEOUT_CYCLES, 50000000);

		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_MAX_BURST_LEN, 0x10);

		//0x64
		reg_mirror[VCMD_REGISTER_EXT_INT_GATE_OFFSET / 4] = dev->intr_gate_mask;

		if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0) {
			//0x70
			reg_mirror[VCMD_REGISTER_ARBITER_CONFIG_OFFSET / 4] =
					VCMD_ARBITER_PARAMS(arbiter_weight, arbiter_urgent, arbiter_bw_overflow,
										arbiter_timewindow);

		} else if (dev->hw_feature.has_cmdbuf_timeout) {
			u32 max_cycles = 0x7FFFFFFF;

			// 0x70
			/* set cmdbuf_timeout_enable */
			reg_mirror[VCMD_REGISTER_CMDBUF_TIMEOUT_OFFSET / 4] |= 0x80000000;
			/* need set one frame time, the value is multiple 256 cycles:
			 *  default: 0x40000000
			 *  according one frame time to set: frequency * ms / 1000 / 256
			 */
			if ((PLATFORM_FREQUENCY * one_job_wait_time / 1000 / 256) < max_cycles)
				max_cycles = PLATFORM_FREQUENCY * one_job_wait_time / 1000 / 256;
			else
				vcmd_klog(LOGLVL_ERROR, "cmdbuf timeout value exceeded max cycles. value = 0x%lx\n",
					PLATFORM_FREQUENCY * one_job_wait_time / 1000 / 256);

			reg_mirror[VCMD_REGISTER_CMDBUF_TIMEOUT_OFFSET / 4] |= max_cycles;
			// 0x48
			reg_mirror[VCMD_REGISTER_INT_CTL_OFFSET / 4] |= (0x1 << 9);
		}
	}

	cmd_ba = obj->cmd_pa - dev->pa_trans_offset;
	if (dev->mmu_enable)
		cmd_ba = (addr_t)obj->mmu_cmd_ba;
	if (sizeof(addr_t) == 8)
		ba_msb = (u32)(cmd_ba >> 32);


	vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_CMDBUF_EXE_ADDR, (u32)cmd_ba);
	vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_CMDBUF_EXE_ADDR_MSB, ba_msb);
	if (dev->hw_version_id <= HW_ID_1_5_4 && obj->has_jmp_cmd)
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_CMDBUF_EXE_LENGTH,
							sizeof(struct cmd_jmp_t) / 8);
	else
		vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_CMDBUF_EXE_LENGTH,
							(obj->cmdbuf_size + 7) / 8);

	if (dev->hw_version_id > HW_ID_1_0_C)
		vcmd_write_register_value(hwregs, reg_mirror,
									HWIF_VCMD_CMDBUF_EXE_ID,
									(u32)obj->cmdbuf_id);

	if (dev->state == VCMD_STATE_POWER_ON) {
		//0x44
		vcmd_write_reg(hwregs, VCMD_REGISTER_INT_STATUS_OFFSET,
			vcmd_read_reg(hwregs, VCMD_REGISTER_INT_STATUS_OFFSET));
		//0x40
		vcmd_write_reg(hwregs, VCMD_REGISTER_CONTROL_OFFSET,
			reg_mirror[VCMD_REGISTER_CONTROL_OFFSET / 4]);
		//0x48
		vcmd_write_reg(hwregs, VCMD_REGISTER_INT_CTL_OFFSET,
			reg_mirror[VCMD_REGISTER_INT_CTL_OFFSET / 4]);
		//0x4c
		vcmd_write_reg(hwregs, VCMD_REGISTER_TIMEOUT_OFFSET,
			reg_mirror[VCMD_REGISTER_TIMEOUT_OFFSET / 4]);
		//0x5c
		vcmd_write_reg(hwregs, VCMD_REGISTER_SWAP_OFFSET,
			reg_mirror[VCMD_REGISTER_SWAP_OFFSET / 4]);
		//0x64
		vcmd_write_reg(hwregs, VCMD_REGISTER_EXT_INT_GATE_OFFSET,
			reg_mirror[VCMD_REGISTER_EXT_INT_GATE_OFFSET / 4]);
		//0x70
		if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0)
			vcmd_write_reg(hwregs, VCMD_REGISTER_ARBITER_CONFIG_OFFSET,
				reg_mirror[VCMD_REGISTER_ARBITER_CONFIG_OFFSET / 4]);
		else if (dev->hw_feature.has_cmdbuf_timeout)
			vcmd_write_reg(hwregs, VCMD_REGISTER_CMDBUF_TIMEOUT_OFFSET,
				reg_mirror[VCMD_REGISTER_CMDBUF_TIMEOUT_OFFSET / 4]);
		if (dev->hw_version_id >= HW_ID_1_2_1)
			vcmd_set_init_cmds(dev);
	}

	//0x50
	vcmd_write_reg(hwregs, VCMD_REGISTER_CMDBUF_EXE_ADDR_LSB_OFFSET,
		reg_mirror[VCMD_REGISTER_CMDBUF_EXE_ADDR_LSB_OFFSET / 4]);
	//0x54
	vcmd_write_reg(hwregs, VCMD_REGISTER_CMDBUF_EXE_ADDR_MSB_OFFSET,
		reg_mirror[VCMD_REGISTER_CMDBUF_EXE_ADDR_MSB_OFFSET / 4]);
	//0x58
	vcmd_write_reg(hwregs, VCMD_REGISTER_CMDBUF_EXE_LEN_OFFSET,
		reg_mirror[VCMD_REGISTER_CMDBUF_EXE_LEN_OFFSET / 4]);
	//0x60
	vcmd_write_reg(hwregs, VCMD_REGISTER_RDY_CMDBUF_COUNT_OFFSET,
		reg_mirror[VCMD_REGISTER_RDY_CMDBUF_COUNT_OFFSET / 4]);
	dev->state = VCMD_STATE_WORKING;

	//start
	vcmd_set_reg_mirror(reg_mirror, HWIF_VCMD_START_TRIGGER, 1);
	vcmd_write_reg(hwregs, VCMD_REGISTER_CONTROL_OFFSET,
		reg_mirror[VCMD_REGISTER_CONTROL_OFFSET / 4]);

#ifdef SUPPORT_WATCHDOG
	_vcmd_watchdog_feed(dev, WD_FEED_ACTIVE);
#endif

	printk_vcmd_register_debug(hwregs, "vcmd start exits");
}

/**
 * @brief start a vcmd hw device with spinlock.
 * @param u32 reset: whether to reset asic before start
 */
static void vcmd_start2(struct hantrovcmd_dev *dev, u32 reset)
{
	unsigned long flags;
#ifdef CONFIG_XRING_VPU
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif
	if (!XRING_POWER_IS_DESIRED(dec_dev))
		return;

	spin_lock_irqsave(dev->spinlock, flags);

	if (dev->state == VCMD_STATE_POWER_OFF) {
		spin_unlock_irqrestore(dev->spinlock, flags);
		return;
	}

	if (dev->state == VCMD_STATE_WORKING)
		dev->state = VCMD_STATE_IDLE;

	if (reset)
		vcmd_reset_current_asic(dev);

	vcmd_start(dev);
	spin_unlock_irqrestore(dev->spinlock, flags);
}

/**
 * @brief get current executing cmdbuf by vcmd register
 * @param u32 irq_status irq status
 */
static bi_list_node *vcmd_get_exec_node(struct hantrovcmd_dev *dev,
										u32 irq_status)
{
	u32 curr_id;
	addr_t exe_cmdbuf_ba;
	bi_list_node *curr_node = NULL;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;

	if (dev->hw_version_id < HW_ID_1_0_C) {
		exe_cmdbuf_ba = VCMDGetAddrRegisterValue((const void *)dev->hwregs,
												dev->reg_mirror,
												HWIF_VCMD_CMDBUF_EXE_ADDR);
		//get the executing cmdbuf node.
		curr_node = get_cmdbuf_node_by_addr(vcmd_mgr, dev, exe_cmdbuf_ba);
		if (curr_node == NULL)
			vcmd_klog(LOGLVL_ERROR, "%s no node bind to executing cmd ba 0x%llx!!\n",
											__func__, exe_cmdbuf_ba);
	} else {
		if ((irq_status == 0) || (irq_status & VCMD_IRQ_ERR_MASK)) {
			//if error irq, read curr_id from register directly.
			curr_id = vcmd_get_register_value((const void *)dev->hwregs,
									dev->reg_mirror,
									HWIF_VCMD_CMDBUF_EXE_ID);

		} else {
			//otherwise, read curr_id from vcmd reg_mem
			if (!dev->reg_mem_va) {
				vcmd_klog(LOGLVL_WARNING, "reg_mem_va is NULL!\n");
				return NULL;
			}
			curr_id = *(dev->reg_mem_va + REG_ID_CMDBUF_EXE_ID);
		}

		if (CMDBUF_ID_CHECK(curr_id) < 0)
			return NULL;

		curr_node = &vcmd_mgr->nodes[curr_id];
	}

	return curr_node;
}

/**
 * @brief wait vcmd abort, if aborted or buffer empty, it stop waiting
 * @return 0: continue to wait; 1: aborted; 2: slice decoding; < 0: failed
 */
static int _wait_vcmd_abort(struct hantrovcmd_dev *dev, u32 *aborted_id)
{
	bi_list_node *curr_node;
	struct cmdbuf_obj *obj;
#ifdef CONFIG_XRING_VPU
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif
	if ((dev->state == VCMD_STATE_IDLE) ||
		  (dev->state == VCMD_STATE_POWER_OFF)) {
		*aborted_id = dev->aborted_cmdbuf_id;
		return 1;
	}

	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		*aborted_id = dev->aborted_cmdbuf_id;
		XRING_PM_UNLOCK(dec_dev);
		return 1;
	}
	XRING_REGBUF_LOCK(vcmd_mgr);
	curr_node = vcmd_get_exec_node(dev, 0);
	XRING_REGBUF_UNLOCK(vcmd_mgr);
	if (!curr_node) {
		vcmd_klog(LOGLVL_ERROR, "%s failed to get executing node!!\n",
				  __func__);
		return -1;
	}
	XRING_PM_UNLOCK(dec_dev);

	obj = (struct cmdbuf_obj *)curr_node->data;
	if (obj->cmdbuf_run_done == 0 && obj->slice_run_done == 2) {
		*aborted_id = obj->cmdbuf_id;
		dev->aborted_cmdbuf_id = obj->cmdbuf_id;
		return 2;
	}

	return 0;
}

/**
 * @brief abort a specified vcmd hw device.
 * @param u32 *aborted_id: the id of aborted cmdbuf.
 * @param u32 vcmd_isr_polling: the mode to wait for device being aborted.
 * @return int: 0: succeed; 1: slice decoding aborted; < 0: failed.
 */
static int vcmd_abort(struct hantrovcmd_dev *dev, u32 *aborted_id)
{
	unsigned long flags = 0;
	u32 cnt = 100000, irq;
	int ret = 0, rv = 0;
#ifdef CONFIG_XRING_VPU
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	*aborted_id = -1;

	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		return 0;
	}

	XRING_PM_SET_ABORT(dec_dev, 1);
	spin_lock_irqsave(dev->spinlock, flags);
	if (dev->abort_mode == 1) {
		_vcmd_del_timer(dev, VCMD_TIMER_BUFFER_EMPTY);
#ifdef SUPPORT_WATCHDOG
		_vcmd_watchdog_stop(dev);
#endif
	}
	vcmd_write_register_value((const void *)dev->hwregs,
								dev->reg_mirror,
								HWIF_VCMD_START_TRIGGER, 0);
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_PM_UNLOCK(dec_dev);

#ifdef CONFIG_XRING_VPU
	if (!wait_event_timeout(*dev->abort_waitq,
				(rv = _wait_vcmd_abort(dev, aborted_id)),
				msecs_to_jiffies(500))) {
		vcmd_klog(LOGLVL_ERROR, "[dec] abort_waitq is timeout!!!\n");
		XRING_PM_LOCK(dec_dev);
		dump_brief_regs(dev);
		XRING_PM_UNLOCK(dec_dev);
		ret = -ERESTARTSYS;
		goto abort_exit;
	}
#else
	ret = wait_event_interruptible(*dev->abort_waitq,
					(rv = _wait_vcmd_abort(dev, aborted_id)));
	if (ret != 0) {
		vcmd_klog(LOGLVL_ERROR, "%s: abort_waitq is signaled!!!\n", __func__);
		vcmd_klog(LOGLVL_BRIEF, "%s: continue to wait vcmd aborted!!!\n", __func__);
		goto isr_polling;
	} else {
		goto out;
	}

isr_polling:
	ret = 0;
	irq = (dev->subsys_info->irq == -1) ?
			dev->core_id : dev->subsys_info->irq;

	while (cnt--) {
		usleep_range(100, 120);
		hantrovcmd_isr(irq, dev->handler);
		rv = _wait_vcmd_abort(dev, aborted_id);
		if (rv != 0)
			break;
	}

out:
	if (rv <= 0) {
		vcmd_klog(LOGLVL_ERROR, "%s: can't wait aborted!!!\n", __func__);
		ret = -ERESTARTSYS;
		goto abort_exit;
	}
#endif // CONFIG_XRING_VPU

	vcmd_klog(LOGLVL_BRIEF, "%s: vcmd aborted cmdbuf[%u].\n", __func__, *aborted_id);
	if (rv == 2)
		return 1;

abort_exit:
	// non slice decoding abort done or error path
#ifdef CONFIG_XRING_VPU
	/*
	 * Because power-down process might be interrupted by vcmdabort,
	 * pm_runtime_get needs to be executed again to reset the idle and power.
	 * usage_count counts, ensuring that no power leakage occurs when all instances exit.
	 */
	if (dec_dev->pm->runtime.enable && dec_dev->pm_ops) {
		dec_dev->pm_ops->pm_runtime_get_noresume(dec_dev->pm);
		XRING_PM_LOCK(dec_dev);
		XRING_PM_SET_ABORT(dec_dev, 0);
		XRING_PM_UNLOCK(dec_dev);
	}
#endif
	return ret;
}

/**
 * @brief select a suitable device, and add/insert a job node to its work_list.
 */
static int select_vcmd(vcmd_mgr_t *vcmd_mgr, bi_list_node *new_node)
{
	struct hantrovcmd_dev *dev, *smallest_dev;
	struct vcmd_module_mgr *module;
	struct cmdbuf_obj *obj, *tmp_obj;
	bi_list_node *curr_node;
	bi_list *list;
	u64 least_workload;
	u32 reg_id_exe;

	u32 cmdbuf_id = -1, i;
	addr_t curr_exe_addr;
	int ret, rv;

	obj = (struct cmdbuf_obj *)new_node->data;
	module = &vcmd_mgr->module_mgr[obj->module_type];

	/* To check if there is free dev, or dev which tail node is run-done. */
	for (i = 0; i < module->num; i++) {
		dev = module->dev[i];
		ret = is_supported_core(obj->core_mask, dev->core_id);
		if (ret == 0)
			continue;

		list = &dev->work_list;
		if (down_killable(&dev->work_sem)) {
			vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
			return -EINTR;
		}
		if (!list->tail ||
			((struct cmdbuf_obj *)list->tail->data)->cmdbuf_run_done) {
			dev_add_job(dev, new_node);
			up(&dev->work_sem);
			return 0;
		}
		up(&dev->work_sem);
	}

	// There is no vcmd in free, calculate each workload, select the least one.
	// If low priority, insert to tail.
	// If high priority, abort the dev, and insert to "head".
	reg_id_exe = REG_ID_CMDBUF_EXE_ID;
	if (obj->priority == CMDBUF_PRIORITY_NORMAL)
		reg_id_exe = REG_ID2_CMDBUF_EXE_ID;

	least_workload = 0xffffffffffffffff;
	smallest_dev = NULL;
	//calculate remain workload of all dev, find the least one
	for (i = 0; i < module->num; i++) {
		dev = module->dev[i];
		ret = is_supported_core(obj->core_mask, dev->core_id);
		if (ret == 0)
			continue;

		list = &dev->work_list;

		//get the executing cmdbuf node.
		if (dev->hw_version_id <= HW_ID_1_0_C) {
			curr_exe_addr = VCMDGetAddrRegisterValue((const void *)dev->hwregs,
												dev->reg_mirror,
												HWIF_VCMD_CMDBUF_EXE_ADDR);

			curr_node = get_cmdbuf_node_by_addr(vcmd_mgr, dev, curr_exe_addr);

		} else {
			//cmdbuf_id = vcmd_get_register_value((const void *)dev->hwregs,
			//dev->reg_mirror,HWIF_VCMD_CMDBUF_EXE_ID);
			XRING_REGBUF_LOCK(vcmd_mgr);
			if (dev->reg_mem_va)
				cmdbuf_id = *(dev->reg_mem_va + reg_id_exe);
			XRING_REGBUF_UNLOCK(vcmd_mgr);
			if (CMDBUF_ID_CHECK(cmdbuf_id) < 0)
				return -1;

			curr_node = &vcmd_mgr->nodes[cmdbuf_id];
		}

		if (down_killable(&dev->work_sem)) {
			vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
			return -EINTR;
		}
		if (!curr_node)
			curr_node = list->head;
		//calculate total workload of this device
		dev->total_workload = calc_workload_after_node(curr_node);
		up(&dev->work_sem);

		if (dev->total_workload <= least_workload) {
			least_workload = dev->total_workload;
			smallest_dev = dev;
		}
	}

	if (smallest_dev == NULL) {
		vcmd_klog(LOGLVL_ERROR, "%s: no dev is available to cmdbuf [%d] with core_mask 0x%x\n",
					__func__, obj->cmdbuf_id, obj->core_mask);
		return -EINVAL;
	}

	list = &smallest_dev->work_list;
	if (obj->priority == CMDBUF_PRIORITY_NORMAL) {
		//insert to tail
		if (down_killable(&smallest_dev->work_sem)) {
			vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
			return -EINTR;
		}
		dev_add_job(smallest_dev, new_node);
		up(&smallest_dev->work_sem);
		return 0;
	}

	//CMDBUF_PRIORITY_HIGH
	//abort the vcmd and wait
	rv = vcmd_abort(smallest_dev, &cmdbuf_id);
	if (rv < 0) {
		//abort failed
		return -ERESTARTSYS;
	}
	// need to select inserting position again
	// because hw maybe have run to the next node.
	// CMDBUF_PRIORITY_HIGH
	if (down_killable(&smallest_dev->work_sem)) {
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return -EINTR;
	}

	if (!rv && cmdbuf_id == -1) { // Xring-add: Power off
		curr_node = list->head;
	} else {
		if (CMDBUF_ID_CHECK(cmdbuf_id) < 0) {
			up(&smallest_dev->work_sem);
			return -1;
		}

		curr_node = &vcmd_mgr->nodes[cmdbuf_id];
		if (smallest_dev->abort_mode == 0 || rv == 1)
			curr_node = curr_node->next;
	}
	while (curr_node) {
		tmp_obj = (struct cmdbuf_obj *)curr_node->data;
		//find the 1st node with normal priority, and insert node prior to it
		if (tmp_obj->priority == CMDBUF_PRIORITY_NORMAL)
			break;
		curr_node = curr_node->next;
	}

	//insert to "head" of normal priority nodes
	dev_insert_job(smallest_dev, curr_node, new_node);
	up(&smallest_dev->work_sem);
	return 0;
}

/**
 * @brief acquire workload from process object.
 * @return int: 0: succeed; Others: failed.
 */
static int wait_process_resource_rdy(struct proc_obj *po)
{
	return po->total_workload <= PROCESS_MAX_WORKLOAD;
}

static int acquire_process_resource(struct proc_obj *po, u64 workload)
{
	spin_lock(&po->spinlock);
	po->total_workload += workload;
	spin_unlock(&po->spinlock);
	if (wait_event_interruptible(po->resource_waitq,
									wait_process_resource_rdy(po))) {
		vcmd_klog(LOGLVL_ERROR, "%s: wait event is interrupted!", __func__);
		return -1;
	}

	return 0;
}

/**
 * @brief return cmdbuf obj's workload to process object.
 */
static void return_process_resource(struct proc_obj *po,
									struct cmdbuf_obj *obj)
{
	if (po && obj->workload) {
		spin_lock(&po->spinlock);
		po->total_workload -= obj->workload;
		spin_unlock(&po->spinlock);
		obj->workload = 0;
		wake_up_interruptible_all(&po->resource_waitq);
	}
}

/**
 * @brief reserve a cmdbuf for specified process object.
 * @param struct exchange_parameter *param: the param of cmdbuf to reserve.
 * @return long: 0: succeed; oters: failed.
 */
static long reserve_cmdbuf(vcmd_mgr_t *vcmd_mgr, struct proc_obj *po,
			   struct exchange_parameter *param)
{
	struct cmdbuf_obj *obj;
	u32 cmdbuf_id = 0;
	u32 workload;

	if (param->cmdbuf_size > SLOT_SIZE_CMDBUF) {
		vcmd_klog(LOGLVL_ERROR, "%s size is larger than slot size !!\n", __func__);
		return -1;
	}

	if (!po) {
		vcmd_klog(LOGLVL_ERROR, "%s: not find process obj!\n", __func__);
		return -1;
	}
	vcmd_klog(LOGLVL_FLOW, "reserve cmdbuf by filp %p\n", (void *)po->filp);

	workload = (param->interrupt_ctrl) & 0x7fffffff; //bit31 for interrupt
	if (acquire_process_resource(po, workload))
		return -1;

	if (acquire_cmdbuf(vcmd_mgr, &cmdbuf_id))
		return -ERESTARTSYS;

	if (CMDBUF_ID_CHECK(cmdbuf_id) < 0)
		return -1;

	reset_cmdbuf_obj(vcmd_mgr, cmdbuf_id);
	reset_cmdbuf_node(vcmd_mgr, cmdbuf_id);

	obj = &vcmd_mgr->objs[cmdbuf_id];
	obj->module_type = param->module_type;
	obj->priority = EXCH_G_BIT(param->input_mask, EXCH_PRIO_BIT);
	obj->workload = workload;
	// obj->interrupt_ctrl = param->interrupt_ctrl;
	obj->filp = po->filp;
	obj->po = po;
	obj->owner = param->owner;
	obj->core_mask = param->core_mask;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_CM_RUNTIME)
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (dec_dev && dec_dev->clk_ops) {
		obj->clk_rate = dec_dev->clk_ops->clk_mgr_update_owner((void *)vcmd_mgr, obj->owner, &param->xring_freq);
	} else {
		obj->clk_rate = 0;
		vcmd_klog(LOGLVL_WARNING, "dev or clk_ops is null");
	}
#endif
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEBUG_VCMDBUF_CHECK)
	memset(obj->cmd_va, 0xa5, obj->cmdbuf_size);
	memset(obj->status_va, 0xa5, obj->status_size);
#endif

	/* reserve cmdbuf size for usr space to config other cmds,
	 * because the first or first two cmd will be config in kernel driver
	 */
	/* the first rreg cmd size: executing cmdbuf id */
	param->cmdbuf_size = sizeof(struct cmd_rreg_t) / 4;
	/* workaround: add jmp cmd in the cmdbuf header */
	// cmdbuf: jmp + rreg + ...
	if (vcmd_mgr->dev_ctx[0].hw_version_id <= HW_ID_1_5_4)
		param->cmdbuf_size = sizeof(struct cmd_jmp_t) / 4 +
							 sizeof(struct cmd_rreg_t) / 4;


	param->cmdbuf_id = cmdbuf_id;
#if CONFIG_XRING_VPU
	vcmd_klog(LOGLVL_BRIEF, "%s, filp[%p] reserved cmdbuf[%d]: obj %p, node %p of owner %p\n",
			__func__, (void *)obj->filp, cmdbuf_id, (void *)obj,
			(void *)&vcmd_mgr->nodes[cmdbuf_id], obj->owner);
#else
	vcmd_klog(LOGLVL_FLOW, "%s, filp[%p] reserved cmdbuf[%d]: obj %p, node %p of owner %p\n",
			__func__, (void *)obj->filp, cmdbuf_id, (void *)obj,
			(void *)&vcmd_mgr->nodes[cmdbuf_id], obj->owner);
#endif

#ifdef SUPPORT_DBGFS
	_dbgfs_record_reserved_time(vcmd_mgr->dev_ctx[0].dbgfs_info,
								param->cmdbuf_id);
#endif

	return 0;
}

/**
 * @brief release a specified cmdbuf.
 * @return long: 0: succeed; oters: failed.
 */
static long release_cmdbuf(vcmd_mgr_t *vcmd_mgr,
							struct proc_obj *po, u16 cmdbuf_id)
{
	struct cmdbuf_obj *obj = NULL;
	bi_list_node *curr_node = NULL;
	struct hantrovcmd_dev *dev = NULL;

	if (CMDBUF_ID_CHECK(cmdbuf_id) < 0) {
		//should not happen
		return -1;
	}

	curr_node = &vcmd_mgr->nodes[cmdbuf_id];
	obj = (struct cmdbuf_obj *)curr_node->data;
	if (obj->po != po) {
		//should not happen
		vcmd_klog(LOGLVL_ERROR, "%s: cmdbuf[%d] po not match: owned by %p, released by %p!!\n",
						__func__, cmdbuf_id, obj->po, po);
		return -1;
	}
#ifdef CONFIG_XRING_VPU
	if (obj->core_id > 0) {
		/* should not happen */
		vcmd_klog(LOGLVL_ERROR, "%s:obj->core_id(%d) > 0!\n",
			__func__, obj->core_id);
		return -EINVAL;
	}
	vcmd_klog(LOGLVL_BRIEF, "obj->cmdbuf_linked(%d) cmdbuf[%d]\n", obj->cmdbuf_linked, cmdbuf_id);
#endif

	obj->owner = NULL;
	if (obj->cmdbuf_linked == 0) {
		//not link_and_run yet
		obj = (struct cmdbuf_obj *)curr_node->data;
		return_process_resource(obj->po, obj);
		return_cmdbuf(vcmd_mgr, cmdbuf_id);
	} else {
		obj->cmdbuf_need_remove = 1;
		dev = &vcmd_mgr->dev_ctx[obj->core_id];

		return_process_resource(obj->po, obj);
		if (down_killable(&dev->work_sem)) {
			vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
			return -EINTR;
		}
#ifdef CONFIG_XRING_VPU
		xring_dev_remove_job(vcmd_mgr, dev, curr_node, __func__);
		up(&dev->work_sem);
#else
		dev_remove_job(vcmd_mgr, dev, curr_node);
		up(&dev->work_sem);
#endif
	}

	return 0;
}

/**
 * @brief add/insert a cmdbuf (job) to suitable device,
 *  and start the device hw if it is not working.
 * @param struct exchange_parameter *param: the param of cmdbuf to link & run.
 * @return long: 0: succeed; oters: failed.
 */
static long link_and_run_cmdbuf(vcmd_mgr_t *vcmd_mgr, struct proc_obj *po,
				struct exchange_parameter *param)
{
	struct cmdbuf_obj *obj;
	bi_list_node *curr_node;

	struct hantrovcmd_dev *dev = NULL;
	unsigned long flags;
	int ret;
	u16 cmdbuf_id = param->cmdbuf_id;
	u16 batchcount = ((param->interrupt_ctrl >> 32) & 0xff);
	u32 module_type_tmp;
	struct cmd_jmp_t *cmd_jmp;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	if (CMDBUF_ID_CHECK(cmdbuf_id) < 0) {
		//should not happen
		return -1;
	}

	/* fuzz test: the cmdbuf size may be a random value and need to ensure
	 * cmdbuf_size - JMP - RREG > 0 in _set_rreg_addr.
	 */
	if (param->cmdbuf_size > MAX_SIZE_CMDBUF || param->cmdbuf_size < MIN_SIZE_CMDBUF) {
		vcmd_klog(LOGLVL_ERROR, "%s size is not available!!\n", __func__);
		return -1;
	}

	curr_node = &vcmd_mgr->nodes[cmdbuf_id];
	obj = (struct cmdbuf_obj *)curr_node->data;
	module_type_tmp = obj->module_type;

	if (obj->po != po) {
		//should not happen
		vcmd_klog(LOGLVL_ERROR, "%s: cmdbuf[%d] po not match: owned by %p, released by %p!!\n",
						__func__, cmdbuf_id, obj->po, po);
		return -1;
	}

	if (obj->module_type >= MAX_VCMD_TYPE) {
		vcmd_klog(LOGLVL_ERROR, "%s obj's module type is not supported!!\n", __func__);
		return -1;
	}

	obj->cmdbuf_size = param->cmdbuf_size;
	obj->interrupt_ctrl = param->interrupt_ctrl;

#ifdef CONFIG_XRING_VPU
	if (dec_dev->wfd_ops) {
		ret = dec_dev->wfd_ops->set_slice_param(dec_dev->wm, vcmd_mgr->dev, obj->cmd_va, cmdbuf_id, obj->owner);
		if (ret) {
			vcmd_klog(LOGLVL_ERROR, "ERROR xring vcmd set slice param fail!");
			return ret;
		}
	}
#endif

#ifdef DUMP_VCMDBUF
	_dbg_log_cmdbuf(obj);
#endif
	//0: has jmp opcode,1 has end code
	obj->has_jmp_cmd = (EXCH_G_BIT(param->input_mask, EXCH_END_CMD_BIT)) ? 0 : 1;

	if (obj->has_jmp_cmd) {
		//last command is JMP, get its IE value.
		cmd_jmp = _get_jmp_cmd(obj);
		vcmd_klog(LOGLVL_FLOW, "has jmp cmd and the last cmd is JMP!\n");

		if ((cmd_jmp->opcode & OPCODE_MASK) != OPCODE_JMP) {
			vcmd_klog(LOGLVL_ERROR,
				"%s: cmdbuf[%d] is not terminated by JMP, not match with its flag!",
				__func__, obj->cmdbuf_id);
			return -1;
		}
		obj->jmp_ie = 0;
		if (obj->interrupt_ctrl >> 31) {
			obj->jmp_ie = obj->interrupt_ctrl & 1; //force jmp_ie to be 1 or 0
			cmd_jmp->opcode |= JMP_IE(obj->jmp_ie);
		} else if (JMP_G_IE(cmd_jmp->opcode)) {
			obj->jmp_ie = 1;
		}
	}

#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (obj->module_type >= MAX_VCMD_TYPE
		|| (!vcmd_mgr->module_mgr[obj->module_type].sem.wait_list.prev
			&& !vcmd_mgr->module_mgr[obj->module_type].sem.wait_list.next)) {
		vcmd_klog(LOGLVL_ERROR, "semaphore has not been initialized\n");
		return -EINVAL;
	}
#endif // CONFIG_XRING_VPU

	if (down_killable(&vcmd_mgr->module_mgr[obj->module_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return -ERESTARTSYS;
	}

	ret = select_vcmd(vcmd_mgr, curr_node);
	if (ret) {
		up(&vcmd_mgr->module_mgr[obj->module_type].sem);
		return ret;
	}

#ifdef CONFIG_XRING_VPU
	if (obj->core_id > 0) {
		/* should not happen */
		vcmd_klog(LOGLVL_ERROR, "%s:obj->core_id(%d) > 0!\n",
		    __func__, obj->core_id);
		up(&vcmd_mgr->module_mgr[obj->module_type].sem);
		return -EINVAL;
	}
#endif
	dev = &vcmd_mgr->dev_ctx[obj->core_id];
	param->core_id = obj->core_id;
	vcmd_klog(LOGLVL_FLOW, "Assign cmdbuf[%d] to core[%d], state[%u]\n",
			  cmdbuf_id, param->core_id, dev->state);

	//start to run
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)

	TRACE_VDEC_EVENT(FTRACEMASK_COMMON, link_and_run_cmdbuf, "[dec] start", cmdbuf_id);

	/* fuzz report */
	if (!dev->work_sem.wait_list.prev && !dev->work_sem.wait_list.next) {
		vcmd_klog(LOGLVL_ERROR, "semaphore has not been initialized\n");
		return -EINVAL;
	}
	if (dec_dev->wfd_ops) {
		/* wfd trace */
		if (dec_dev->wm->slice_outbuf[obj->cmdbuf_id].xring_slice_mode)
			xring_wfd_trace("start frame: cmdbuf[%d]\n", obj->cmdbuf_id);
	}
#endif // CONFIG_XRING_VPU

	if (down_killable(&dev->work_sem)) {
		up(&vcmd_mgr->module_mgr[obj->module_type].sem);
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return -EINTR;
	}

#ifdef CONFIG_XRING_VPU
	if (dec_dev->pm_ops && dec_dev->priv_data && dec_dev->pm->runtime.enable) {
		ret = dec_dev->pm_ops->pm_runtime_get(dec_dev->pm);
		if (ret < 0) {
			vcmd_klog(LOGLVL_ERROR, "Fail to get pm runtime, ret %d!\n", ret);
			return -EINVAL;
		}
	}
	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		up(&dev->work_sem);
		vcmd_klog(LOGLVL_ERROR, "ERROR: It should not be in power-off state!\n");
		vcmd_klog(LOGLVL_ERROR, "usage_count %d, runtime_status %d, level-0 power_count %d, runtime idle %d\n",
				atomic_read(&dec_dev->pm->dev->power.usage_count),
				dec_dev->pm->dev->power.runtime_status,
				atomic_read(&dec_dev->pm->power[PD_LEVEL_0].power_count),
				dec_dev->pm->runtime.idled);
		WARN_ON(1);
		return -EBUSY;
	}
	if (dec_dev->clk_ops) {
		ret = dec_dev->clk_ops->clk_rate_config((void *)dev, (void *)vcmd_mgr, (void *)obj);
		if (ret) {
			XRING_PM_UNLOCK(dec_dev);
			up(&dev->work_sem);
			vcmd_klog(LOGLVL_ERROR, "Fail to config clk rate, ret %d!\n", ret);
			return ret;
		}
	}
#endif // CONFIG_XRING_VPU

	spin_lock_irqsave(dev->spinlock, flags);
	if (dev->state != VCMD_STATE_WORKING) {
		//start vcmd
		vcmd_start(dev);
	} else {
		dev->sw_cmdbuf_rdy_num++;
		if ((batchcount > 0 && obj->jmp_ie == 1 && vcmd_mgr->module_mgr[VCMD_TYPE_DECODER].num == 1) ||
			batchcount == 0 || vcmd_mgr->module_mgr[VCMD_TYPE_DECODER].num > 1) {
			//just update cmdbuf ready number
			vcmd_write_register_value((const void *)dev->hwregs,
										dev->reg_mirror,
										HWIF_VCMD_RDY_CMDBUF_COUNT,
										dev->sw_cmdbuf_rdy_num);
#ifdef SUPPORT_DBGFS
			_dbgfs_record_link_time(dev->dbgfs_info, cmdbuf_id,
									dev->sw_cmdbuf_rdy_num,
									obj->workload);
#endif
#ifdef SUPPORT_WATCHDOG
			_vcmd_watchdog_feed(dev, WD_FEED_APPEND);
#endif
		}
	}
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_PM_UNLOCK(dec_dev);

	//new cmdbuf linked, and free the removeable cmdbuf.
	if (curr_node->prev) {
		obj = (struct cmdbuf_obj *)curr_node->prev->data;
		if (obj->cmdbuf_need_remove) {
			//free the job
#ifdef CONFIG_XRING_VPU
			xring_dev_remove_job(vcmd_mgr, dev, curr_node->prev, __func__);
#else
			dev_remove_job(vcmd_mgr, dev, curr_node->prev);
#endif
		}
	}
	up(&dev->work_sem);
	/* fuzz report */
	if (module_type_tmp != obj->module_type) {
		vcmd_klog(LOGLVL_WARNING, "module_type_tmp(%u) != obj->module_type(%u)\n", module_type_tmp, obj->module_type);
		up(&vcmd_mgr->module_mgr[module_type_tmp].sem);
		return -EINVAL;
	}
	up(&vcmd_mgr->module_mgr[obj->module_type].sem);

	return 0;
}

/**
 * @brief wait a cmdbuf runs done.
 * @param u16 cmdbuf_id: the id of cmdbuf to wait.
 * @param struct wait_cmdbuf *cmdbuf: point to the done cmdbuf.
 * @return long: 0: succeed; oters: failed.
 */
static long wait_cmdbuf_ready(vcmd_mgr_t *vcmd_mgr, struct proc_obj *po,
								u16 cmdbuf_id, struct wait_cmdbuf *cmdbuf)
{
	struct cmdbuf_obj *obj = NULL;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	if (!po) {
		vcmd_klog(LOGLVL_ERROR, "%s: not find process obj!\n", __func__);
		return -ERESTARTSYS;
	}

	vcmd_klog(LOGLVL_FLOW, "%s wait cmdbuf %u\n", __func__, cmdbuf_id);

#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (cmdbuf_id >= SLOT_NUM_CMDBUF
		&& cmdbuf_id != ANY_CMDBUF_ID)
		return -EINVAL;
#endif

	if (cmdbuf_id != ANY_CMDBUF_ID) {
		vcmd_klog(LOGLVL_FLOW, "%s\n", __func__);
		obj = &vcmd_mgr->objs[cmdbuf_id];
		if (obj->po != po) {
			//should not happen
			vcmd_klog(LOGLVL_ERROR, "ERROR cmdbuf[%d] filp not match! obj->po=%p, po=%p\n",
					cmdbuf_id, obj->po, po);
			return -1;
		}
	}
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)
	if (dec_dev->wfd_ops && obj != NULL && dec_dev->wm->slice_outbuf[obj->cmdbuf_id].xring_slice_mode)
		xring_wfd_trace("wait cmdbuf ready: cmdbuf[%d]\n", obj->cmdbuf_id);
#endif
	if (wait_event_interruptible(po->job_waitq,
						proc_get_done_job(vcmd_mgr, po, &obj))) {
#ifdef CONFIG_XRING_VPU
		vcmd_klog(LOGLVL_WARNING, "vcmd_wait_queue_0 interrupted, cmdbuf_id %d\n", cmdbuf_id);
#else
		vcmd_klog(LOGLVL_ERROR, "vcmd_wait_queue_0 interrupted\n");
#endif
		return -ERESTARTSYS;
	}

	if (obj == NULL) {
		cmdbuf->id = ANY_CMDBUF_ID;
	} else {
		cmdbuf->id = obj->cmdbuf_id;
		cmdbuf->exe_status = obj->executing_status;
	}
	TRACE_VDEC_EVENT(FTRACEMASK_COMMON, wait_cmdbuf_ready, "[dec] wait cmdbuf ready", cmdbuf->id);

	return 0;
}

#ifndef PCIE_EN
/**
 * @brief allocate a memory pool, for non-PCIe platform.
 */
static int _vcmd_alloc_mem(vcmd_mgr_t *vcmd_mgr, struct noncache_mem *mem)
{
	dma_addr_t dma_handle = 0;

	/* command buffer */
	mem->va = dma_alloc_coherent(vcmd_mgr->dev,
							mem->size, &dma_handle,
							GFP_KERNEL | __GFP_DMA32);
	mem->pa = (unsigned long long)dma_handle;

	vcmd_klog(LOGLVL_FLOW, "Init[%s]: mem pa=0x%llx, va=0x%llx.\n", __func__,
			(unsigned long long)mem->pa, (unsigned long long)mem->va);
#ifdef SUPPORT_MMU
	if (vcmd_mgr->mmu_enable) {
		struct kernel_addr_desc mmu_addr;

		mmu_addr.bus_address = mem->pa;
		mmu_addr.size = mem->size;
		if (MMUKernelMemNodeMap(vcmd_mgr->g_mmu, &mmu_addr, NULL) != MMU_STATUS_OK) {
			vcmd_klog(LOGLVL_ERROR, "Init[%s] mmu map mem failed\n", __func__);
			return -1;
		}
		mem->mmu_ba = mmu_addr.mmu_bus_address;
		vcmd_klog(LOGLVL_FLOW, "Init[%s]: mem->mmu_ba=0x%llx.\n", __func__,
				(unsigned long long)mem->mmu_ba);
	}
#endif
	return 0;
}

/**
 * @brief free the specified memory pool, for non-PCIe platform.
 */
static void _vcmd_free_mem(vcmd_mgr_t *vcmd_mgr, struct noncache_mem *mem)
{
	if (mem->va) {
#ifdef SUPPORT_MMU
		struct kernel_addr_desc mmu_addr;

		if (vcmd_mgr->mmu_enable && mem->mmu_ba) {
			mmu_addr.bus_address = mem->pa;
			mmu_addr.size = mem->size;
			MMUKernelMemNodeUnmap(vcmd_mgr->g_mmu, &mmu_addr);
			mem->mmu_ba = 0;
		}
#endif
		dma_free_coherent(vcmd_mgr->dev,
							mem->size, mem->va, (dma_addr_t)mem->pa);
		mem->va = NULL;
	}
}
#endif

#ifdef PCIE_EN
/**
 * @brief clean-up reserved PCIe resources.
 */
static void _vcmd_pcie_cleanup(vcmd_mgr_t *vcmd_mgr)
{
#ifdef SUPPORT_MMU
	struct kernel_addr_desc mmu_addr;

	if (vcmd_mgr->mmu_enable && vcmd_mgr->pcie_pool.mmu_ba) {
		mmu_addr.bus_address = vcmd_mgr->pcie_pool.pa - vcmd_mgr->pa_trans_offset;
		mmu_addr.size = vcmd_mgr->pcie_pool.size;
		MMUKernelMemNodeUnmap(vcmd_mgr->g_mmu, &mmu_addr);
		vcmd_mgr->pcie_pool.mmu_ba = 0;
	}
#endif
	if (vcmd_mgr->pcie_pool.va) {
		iounmap((void __iomem *)vcmd_mgr->pcie_pool.va);
		release_mem_region(vcmd_mgr->pcie_pool.pa, vcmd_mgr->pcie_pool.size);
		vcmd_mgr->pcie_pool.va = NULL;
	}
}
#endif

/**
 * @brief allocate memory pools.
 * @return int: 0: succeed; other: failed.
 */
static int vcmd_init(vcmd_mgr_t *vcmd_mgr, struct subsys_config *subsys)
{
#ifdef PCIE_EN
	u8 *va;
	struct noncache_mem *mem_pcie = &vcmd_mgr->pcie_pool;
	u32 offset;
	unsigned long pci_ddr_base = subsys[0].pci_ddr_base;
#endif
#ifdef SUPPORT_MMU
	struct kernel_addr_desc mmu_addr;

	vcmd_mgr->mmu_enable = subsys[0].mmu_enable;
	vcmd_mgr->g_mmu = subsys[0].g_mmu;
#endif
	vcmd_klog(LOGLVL_CONFIG, "MMU %s.\n", vcmd_mgr->mmu_enable ? "ENABLE" : "DISABLE");

#ifdef PCIE_EN
	mem_pcie->size = vcmd_mgr->mem_vcmd.size +
						vcmd_mgr->mem_status.size +
						vcmd_mgr->mem_regs.size;

	vcmd_mgr->pa_trans_offset = subsys[0].pa_trans_offset;

	/* allocate a single pool for all noncache_mems*/
	mem_pcie->pa = pci_ddr_base + ddr_offset + VCMD_BUF_POOL_OFFSET;
	if (!request_mem_region(mem_pcie->pa,
							mem_pcie->size,
							"vcx_vcmd_driver")) {
		vcmd_klog(LOGLVL_ERROR, "%s: failed to request vcmd pool memory region .\n", __func__);
		return -1;
	}
	vcmd_klog(LOGLVL_CONFIG, "Init: pcie pool pa=0x%llx.\n", (unsigned long long)mem_pcie->pa);
#if (KERNEL_VERSION(4, 17, 0) > LINUX_VERSION_CODE)
	mem_pcie->va = (void __force *)ioremap_nocache(mem_pcie->pa, mem_pcie->size);
#else
	mem_pcie->va = (void __force *)ioremap(mem_pcie->pa, mem_pcie->size);
#endif

	if (!mem_pcie->va) {
		vcmd_klog(LOGLVL_ERROR, "Init: failed to ioremap.\n");
		return -1;
	}
	vcmd_klog(LOGLVL_CONFIG, "%s: pcie pool va=0x%p.\n", __func__, mem_pcie->va);
#ifdef SUPPORT_MMU
	if (vcmd_mgr->mmu_enable) {
		mmu_addr.bus_address = mem_pcie->pa - vcmd_mgr->pa_trans_offset;
		mmu_addr.size = mem_pcie->size;
		if (MMUKernelMemNodeMap(vcmd_mgr->g_mmu, &mmu_addr, NULL) != MMU_STATUS_OK)
			return -1;
		mem_pcie->mmu_ba = mmu_addr.mmu_bus_address;
		vcmd_klog(LOGLVL_CONFIG, "%s: pool mmu_ba=0x%llx.\n", __func__,
			(unsigned long long)mem_pcie->mmu_ba);
	}
#endif

	/* layout this pool to noncache_mems*/
	offset = 0;
	va = (u8 *)mem_pcie->va;

	vcmd_mgr->mem_vcmd.pa = mem_pcie->pa + offset;
	vcmd_mgr->mem_vcmd.va = (u32 *)(va + offset);
	vcmd_mgr->mem_vcmd.mmu_ba = mem_pcie->mmu_ba + offset;
	offset += vcmd_mgr->mem_vcmd.size;

	vcmd_mgr->mem_status.pa = mem_pcie->pa + offset;
	vcmd_mgr->mem_status.va = (u32 *)(va + offset);
	vcmd_mgr->mem_status.mmu_ba = mem_pcie->mmu_ba + offset;
	offset += vcmd_mgr->mem_status.size;

	vcmd_mgr->mem_regs.pa = mem_pcie->pa + offset;
	vcmd_mgr->mem_regs.va = (u32 *)(va + offset);
	vcmd_mgr->mem_regs.mmu_ba = mem_pcie->mmu_ba + offset;


#else //PCIE_EN
	/* use dma_alloc_coherent for non-pcie env */
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_VCMD_USE_DMA_MEM)
	if (xring_vcmd_alloc_dma_mem(vcmd_mgr))
		return -1;
#else // CONFIG_XRING_VPU && CONFIG_XRING_VCMD_USE_DMA_MEM
	if (_vcmd_alloc_mem(vcmd_mgr, &vcmd_mgr->mem_vcmd))
		return -1;
	if (_vcmd_alloc_mem(vcmd_mgr, &vcmd_mgr->mem_status))
		return -1;
	if (_vcmd_alloc_mem(vcmd_mgr, &vcmd_mgr->mem_regs))
		return -1;
#endif // CONFIG_XRING_VPU && CONFIG_XRING_VCMD_USE_DMA_MEM
#endif //PCIE_EN

	return 0;
}

/**
 * @brief initialize context of all vcmd dev
 */
static void dev_ctx_init(vcmd_mgr_t *vcmd_mgr)
{
	u32 i;
	struct hantrovcmd_dev *dev;
	u32 m_type;
	struct vcmd_module_mgr *module;

	memset(vcmd_mgr->dev_ctx,
			0, sizeof(struct hantrovcmd_dev) * vcmd_mgr->subsys_num);
	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];

		dev->handler = (void *)vcmd_mgr;
		dev->subsys_info = &vcmd_mgr->core_array[i];
		m_type = dev->subsys_info->sub_module_type;

		dev->core_id = i;
		dev->state = VCMD_STATE_POWER_ON;
		dev->sw_cmdbuf_rdy_num = 0;
		/* the abnormal interrupts source from VCD */
		dev->abn_irq_mask = DEC_ABN_IRQ_MASK;
		dev->vcd_abn_irq_mask = DEC_ABN_IRQ_MASK;
#ifdef AXI2TO1_SUPPORT
		/* the abnormal interrupts source from AXI2TO1.
		 * currently, the axi2to1 interrupt has been connect to abnormal by HW,
		 * SW does't need to set the interrupt type as abnormal
		 */
		dev->abn_irq_mask |= AXI2TO1_ABN_IRQ_MASK;
#endif
		dev->intr_gate_mask = 0xFFFFFFFF & (~dev->abn_irq_mask);
		dev->abn_irq_schedule = 0;

		_vcmd_init_timer(dev);

#ifdef SUPPORT_WATCHDOG
		dev->watchdog_state = WD_STATE_NONE;
#endif
		dev->arb_reset_irq = 0;
		dev->arb_err_irq = 0;
		dev->mmu_enable = vcmd_mgr->mmu_enable;
		dev->abort_mode = 0;
		dev->init_mode = VCMD_INIT_NORMAL;

		dev->spinlock = &dev->owner_lock_vcmd;
		spin_lock_init(dev->spinlock);
		spin_lock_init(&dev->abn_irq_lock);
		dev->abort_waitq = &dev->abort_queue_vcmd;
		init_waitqueue_head(dev->abort_waitq);

		sema_init(&dev->work_sem, 1);
		init_bi_list(&dev->work_list);
#ifdef CONFIG_XRING_VPU
		dev->po_spinlock = &dev->owner_po_lock;
		spin_lock_init(dev->po_spinlock);

		dev->wq = alloc_workqueue("vdec_worker", WQ_HIGHPRI | WQ_UNBOUND, 1);
		if (!dev->wq) {
			vcmd_klog(LOGLVL_ERROR, "alloc_workqueue fail.\n");
		}

		dev->error_mask = 0;
#endif
		/* init work: work & work_func */
		INIT_WORK(&dev->_irq_work, _vcmd_irq_bottom_half);
#if !defined CONFIG_XRING_VPU || !defined CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
		dev->reg_mem_ba = vcmd_mgr->mem_regs.pa +
							i * SLOT_SIZE_REGBUF - vcmd_mgr->pa_trans_offset;
		dev->mmu_reg_mem_ba = vcmd_mgr->mem_regs.mmu_ba +
								i * SLOT_SIZE_REGBUF;
		dev->reg_mem_va = vcmd_mgr->mem_regs.va + i * SLOT_SIZE_REGBUF / 4;
		dev->reg_mem_sz = SLOT_SIZE_REGBUF;
#if defined(CONFIG_XRING_VPU) && defined(PCIE_EN)
		for (j = 0; j < dev->reg_mem_sz / 0x100; ++j)
			memset((u8 *)(((u64)dev->reg_mem_va) + j * 0x100), 0, 0x100);
#else // CONFIG_XRING_VPU && PCIE_EN
		memset(dev->reg_mem_va, 0, dev->reg_mem_sz);
#endif // CONFIG_XRING_VPU && PCIE_EN
#endif
		dev->pa_trans_offset = vcmd_mgr->pa_trans_offset;

		module = &vcmd_mgr->module_mgr[m_type];
		if (module->num == 0)
			sema_init(&module->sem, 1);
		module->dev[module->num++] = dev;

		vcmd_klog(LOGLVL_CONFIG, "module init - vcmdcore[%d] addr =0x%llx\n",
			i, (unsigned long long)dev->subsys_info->reg_base);
	}
}

/**
 * @brief fill cmdbuf to read main module's all regs.
 */
#define VCMD_READ_CMD(cmd, n, off, addr) \
	do { \
		(cmd)->opcode = OPCODE_RREG | RREG_MODE(RREG_ADDR_INC) | \
						RREG_LEN(n) | \
						RREG_START_ADDR(off); \
		CMD_SET_ADDR(cmd, (addr)+(off)); \
		(cmd)->padding = 0; \
		cmd++; \
	} while (0)

static void create_read_all_registers_cmdbuf(vcmd_mgr_t *vcmd_mgr,
											struct exchange_parameter *param)
{
	struct hantrovcmd_dev *dev;
	struct vcmd_subsys_info *subsys;
	struct cmd_rreg_t *cmd_rreg;
	struct cmd_end_t *cmd_end;
	u8 *p_cmdbuf;
	addr_t reg_ba;

	dev = &vcmd_mgr->dev_ctx[param->core_id];
	subsys = dev->subsys_info;

	reg_ba = dev->reg_mem_ba;
	if (dev->mmu_enable)
		reg_ba = (addr_t)dev->mmu_reg_mem_ba;

	p_cmdbuf = (u8 *)vcmd_mgr->mem_vcmd.va + CMDBUF_OFF(param->cmdbuf_id);

	cmd_rreg = (struct cmd_rreg_t *)(p_cmdbuf + 0);
	if (dev->hw_version_id > HW_ID_1_0_C) {
		//read vcmd executing cmdbuf id registers to ddr for balancing core load.
		VCMD_READ_CMD(cmd_rreg, 1, REG_ID_CMDBUF_EXE_ID * 4, 0);
	}
	//read main IP all registers
	VCMD_READ_CMD(cmd_rreg,
				subsys->io_size[SUB_MOD_MAIN] / 4,
				subsys->reg_off[SUB_MOD_MAIN] + 0,
				reg_ba);

#ifdef SUPPORT_AXIFE
	if (subsys->io_size[SUB_MOD_AXIFE])
		VCMD_READ_CMD(cmd_rreg, 1,
					subsys->reg_off[SUB_MOD_AXIFE] + 0,
					reg_ba);
#endif

	if (dev->hw_version_id > HW_ID_1_0_C) {
		//read vcmd registers to ddr, to compliant with user cmdbuf
		VCMD_READ_CMD(cmd_rreg, VCMD_REG_NUM_READ, 0, 0);
	}
	//end cmd
	cmd_end = (struct cmd_end_t *)cmd_rreg;
	cmd_end->opcode = OPCODE_END;
	cmd_end->padding = 0;
	cmd_end++;

	param->cmdbuf_size = (u8 *)cmd_end - p_cmdbuf;
}

/**
 * @brief release submodule IO resource for vcmd driver
 */
static void vcmd_release_submodule_IO(struct vcmd_subsys_info *subsys, u32 sub_mod_id)
{
	if (subsys->hwregs[sub_mod_id]) {
		iounmap((u8 __iomem *)subsys->hwregs[sub_mod_id]);
		release_mem_region(subsys->reg_base + subsys->reg_off[sub_mod_id],
			subsys->io_size[sub_mod_id]);
		subsys->hwregs[sub_mod_id] = NULL;
	}
}

/**
 * @brief reserve submodule IO resource for vcmd driver
 */
static u32 vcmd_reserve_submodule_IO(struct vcmd_subsys_info *subsys, u32 sub_mod_id)
{
	addr_t pa = subsys->reg_base + subsys->reg_off[sub_mod_id];
	size_t sz = subsys->io_size[sub_mod_id];

	if (!request_mem_region(pa, sz, "vcx_vcmd_driver"))
		return -EBUSY;

#if (KERNEL_VERSION(4, 17, 0) > LINUX_VERSION_CODE)
	subsys->hwregs[sub_mod_id] = (u8 __force *)ioremap_nocache(pa, sz);
#else
	subsys->hwregs[sub_mod_id] = (u8 __force *)ioremap(pa, sz);
#endif

	return 0;
}

/**
 * @brief reserve IO resources for vcmd driver.
 */
static int vcmd_reserve_IO(vcmd_mgr_t *vcmd_mgr)
{
	u32 hwid;
	int i;
	u32 found_hw = 0;
	struct hantrovcmd_dev *dev;
	struct vcmd_subsys_info *subsys;
	u32 reg_val;
	int ret, has_arbiter;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		subsys = dev->subsys_info;
		dev->hwregs = NULL;

		ret = vcmd_reserve_submodule_IO(subsys, SUB_MOD_VCMD);
		if (ret < 0) {
			vcmd_klog(LOGLVL_ERROR, "failed to reserve HW regs for vcmd[%d]\n",
						i);
			vcmd_klog(LOGLVL_ERROR,
						"vcmd_base_addr = %llx, iosize = %d\n",
						subsys->reg_base, subsys->io_size[SUB_MOD_VCMD]);
			continue;
		}
		if (!subsys->hwregs[SUB_MOD_VCMD]) {
			vcmd_klog(LOGLVL_ERROR, "failed to ioremap HW regs\n");
			release_mem_region(
				subsys->reg_base, subsys->io_size[SUB_MOD_VCMD]);
			continue;
		}
		dev->hwregs = subsys->hwregs[SUB_MOD_VCMD];

		/*read hwid and check validness and store it*/
		hwid = (u32)ioread32((void __iomem *)dev->hwregs);
		vcmd_klog(LOGLVL_CONFIG, "hantrovcmd: vcmd[%d] hwid=0x%08x\n", i, hwid);
		dev->hw_version_id = hwid;

		/* check for vcmd HW ID */
		if (((hwid >> 16) & 0xFFFF) != VCMD_HW_ID) {
			vcmd_klog(LOGLVL_WARNING, "HW not found at 0x%llx\n",
				(unsigned long long)subsys->reg_base);
			iounmap((void __iomem *)dev->hwregs);
			release_mem_region(subsys->reg_base,
								subsys->io_size[SUB_MOD_VCMD]);
			dev->hwregs = NULL;
			continue;
		}

		reg_val = (u32)ioread32((void __iomem *)dev->hwregs +
				   VCMD_REGISTER_HW_APB_ARBITER_MODE_OFFSET);
#ifdef CONFIG_XRING_VPU
		/*
		 * xring_vdec does not need to support arbiter,
		 * but decoder hardware is enabled by default and
		 * needs to be forcibly disabled by software.
		 */
		has_arbiter = 0;
#else
		has_arbiter = (u8)((reg_val >> HW_APB_ARBITER_MODE_BIT) & 0x01);
#endif
		dev->hw_feature.vcarb_ver = 0;
		if (has_arbiter)
			dev->hw_feature.vcarb_ver = hwid < HW_ID_1_5_9 ? VCARB_VERSION_2_0 :
										VCARB_VERSION_3_0;

		reg_val = (u32)ioread32((void __iomem *)dev->hwregs +
				   VCMD_REGISTER_HW_INIT_MODE_OFFSET);
		dev->hw_feature.has_init_mode = (u8)((reg_val >> HW_INIT_MODE_BIT) &
										0x01);
		dev->hw_feature.has_cmdbuf_timeout = hwid < HW_ID_1_5_10 ? 0 : 1;
		dev->hw_feature.has_last_cmderr_bug =
				(hwid >= HW_ID_1_5_7 && hwid <= HW_ID_1_5_9) ? 1 : 0;
		if (hwid > HW_ID_1_5_10) {
			dev->abn_irq_mask &= ~DEC_ABN_IRQ_MASK;
			dev->abn_irq_mask |= CORE_IP_ABN_IRQ_MASK;
			dev->vcd_abn_irq_mask = CORE_IP_ABN_IRQ_MASK;
			dev->intr_gate_mask = 0xFFFFFFFF & (~dev->abn_irq_mask);
		}
#ifdef HANTROVCMD_ENABLE_IP_SUPPORT
		if (dev->hw_feature.has_init_mode)
			dev->init_mode = DEFAULT_VCMD_INIT_MODE;
#endif

		found_hw = 1;
		vcmd_klog(LOGLVL_CONFIG, "HW at base <0x%llx> with ID <0x%08x>\n",
					(unsigned long long)subsys->reg_base, hwid);
	}

	if (found_hw == 0) {
		vcmd_klog(LOGLVL_ERROR, "NO ANY HW found!!\n");
		return -1;
	}

	return 0;
}

/**
 * @brief release IO resources of vcmd driver.
 */
static void vcmd_release_IO(vcmd_mgr_t *vcmd_mgr)
{
	u32 i;
	struct vcmd_subsys_info *subsys;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		subsys = &vcmd_mgr->core_array[i];
		vcmd_release_submodule_IO(subsys, SUB_MOD_VCMD);
		vcmd_mgr->dev_ctx[i].hwregs = NULL;
	}
}

/**
 * @brief reserve irq for vcmd driver.
 */
static int vcmd_reserve_irq(vcmd_mgr_t *vcmd_mgr)
{
	u32 i;
	int result;
	struct hantrovcmd_dev *dev;
	struct vcmd_subsys_info *subsys;


	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		subsys = dev->subsys_info;

		if (!dev->hwregs)
			continue;

		if (subsys->irq == -1) {
			vcmd_klog(LOGLVL_CONFIG, "vcmd[%d]: IRQ not in use!\n", i);
			if (use_timer_polling_isr == 0) {
				vcmd_klog(LOGLVL_ERROR, "please use polling mode!\n");
				return -1;
			}
			return 0;
		}

		if (use_timer_polling_isr == 1) {
			vcmd_klog(LOGLVL_CONFIG,
				"vcmd[%d] irq number is %d, but used polling ISR mode.\n",
				i, subsys->irq);
			return 0;
		}

#if defined(CONFIG_XRING_VPU) && defined(PCIE_EN)
	result = devm_request_threaded_irq(&gDev->dev, subsys->irq, NULL,
#else
		result = request_irq(subsys->irq,
#endif  // CONFIG_XRING_VPU && PCIE_EN
							hantrovcmd_isr,
#if (KERNEL_VERSION(2, 6, 18) > LINUX_VERSION_CODE)
							SA_INTERRUPT | SA_SHIRQ,
#else
							IRQF_SHARED,
#endif
#ifdef CONFIG_XRING_VPU
							"xring_vdec",
#else
							"vc8000_vcmd_driver",
#endif
							(void *)vcmd_mgr);

		if (result == -EINVAL) {
			vcmd_klog(LOGLVL_ERROR, "vcmd[%d]: Bad vcmd_irq number or handler.\n", i);
			return -1;
		} else if (result == -EBUSY) {
			vcmd_klog(LOGLVL_ERROR, "vcmd[%d]: IRQ <%d> is occupied!!!\n", i, subsys->irq);
			return -1;
		}
		vcmd_klog(LOGLVL_CONFIG, "vcmd[%d]: request IRQ <%d> succeed\n", i, subsys->irq);
		vcmd_mgr->vcmd_irq_enabled = 1;
	}
	return 0;
}

/**
 * @brief get a device submodule regs virtual address
 */
u32 *get_submodule_regs_va(void *_vcmd_mgr, u32 subsys_id, u32 sub_mod_id)
{
	u32 *regs_va;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)_vcmd_mgr;
	struct hantrovcmd_dev *dev = &vcmd_mgr->dev_ctx[subsys_id];

	regs_va = dev->reg_mem_va +
				dev->subsys_info->reg_off[sub_mod_id] / 4 + 0;

	return regs_va;
}

/**
 * @brief read main module's all regs for all vcmd hw devices.
 */
static void read_main_module_all_registers(vcmd_mgr_t *vcmd_mgr)
{
	int ret;
	struct exchange_parameter param[MAX_SUBSYS_NUM];
	struct wait_cmdbuf cmdbuf;
	struct proc_obj *po;
	u32 i;
	struct hantrovcmd_dev *dev;
	struct vcmd_module_mgr *module;
	u32 *main_regs_va;

	po = vcmd_mgr->init_po;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		param[i].interrupt_ctrl = 0;
		param[i].input_mask = 0;
		param[i].cmdbuf_size = 0;
		param[i].module_type = dev->subsys_info->sub_module_type;
		param[i].core_mask = 1 << dev->core_id;
		param[i].core_id = dev->core_id;
#ifdef CONFIG_XRING_VPU
		memset(&param[i].xring_freq, 0, sizeof(struct XRingDecFreq));
		param[i].owner = NULL;
#endif
		/* normal priority and last cmd is end */
		EXCH_S_BIT(param[i].input_mask, EXCH_END_CMD_BIT);
		module = &vcmd_mgr->module_mgr[param[i].module_type];

		ret = reserve_cmdbuf(vcmd_mgr, po, &param[i]);
		create_read_all_registers_cmdbuf(vcmd_mgr, &param[i]);
		link_and_run_cmdbuf(vcmd_mgr, po, &param[i]);
	}

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];

		wait_cmdbuf_ready(vcmd_mgr, po, param[i].cmdbuf_id, &cmdbuf);
		main_regs_va = dev->reg_mem_va +
				dev->subsys_info->reg_off[SUB_MOD_MAIN] / 4 + 0;
		vcmd_klog(LOGLVL_CONFIG, "main module register 0:0x%x\n",
			*main_regs_va);
		vcmd_klog(LOGLVL_CONFIG, "main module register 50:0x%08x\n",
			*(main_regs_va + 50));
		vcmd_klog(LOGLVL_CONFIG, "main module register 54:0x%08x\n",
			*(main_regs_va + 54));
		vcmd_klog(LOGLVL_CONFIG, "main module register 56:0x%08x\n",
			*(main_regs_va + 56));
		vcmd_klog(LOGLVL_CONFIG, "main module register 309:0x%x\n",
			*(main_regs_va + 309));

		release_cmdbuf(vcmd_mgr, po, param[i].cmdbuf_id);

	}
}

/**
 * @brief check the vcmd and vcd hwid from the vcmd reg buffer
 * @return 0: check success, -1: check failed
 */
static int _check_hwid(vcmd_mgr_t *vcmd_mgr)
{
	int i;
	u32 *regs_va;
	u32 vcmd_hwid, vcd_hwid;
	struct hantrovcmd_dev *dev;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		regs_va = dev->reg_mem_va;
		vcmd_hwid = *(regs_va + dev->subsys_info->reg_off[SUB_MOD_VCMD] / 4 + 0);
		vcd_hwid = *(regs_va + dev->subsys_info->reg_off[SUB_MOD_MAIN] / 4 + 0);

		if ((((vcmd_hwid >> 16) & 0xFFFF) != VCMD_HW_ID) ||
			(((vcd_hwid >> 16) & 0xFFFF) != VCD_HW_ID))
			return -1;
	}
	return 0;
}

/**
 * @brief convert subsys info to core array info of vcmd driver context.
 */
static void SubsysToVcmdCoreCfg(struct subsys_config *subsys,
								int subsys_num, vcmd_mgr_t *vcmd_mgr)
{
	int i, j = 0;
	struct vcmd_subsys_info *core_array;

	/* To plug into vcmd core_array */
	for (i = 0; i < subsys_num; i++) {
		if (subsys[i].submodule_iosize[HW_VCMD]) {
			core_array = &vcmd_mgr->core_array[j];
			core_array->irq = subsys[i].irq;
			core_array->reg_base = subsys[i].base_addr;
			core_array->sub_module_type = subsys[i].subsys_type;

			core_array->reg_off[SUB_MOD_VCMD] = 0;
			core_array->reg_off[SUB_MOD_MAIN] = subsys[i].submodule_offset[HW_VCD];
			core_array->reg_off[SUB_MOD_DEC400] = subsys[i].submodule_offset[HW_DEC400];
			core_array->reg_off[SUB_MOD_MMU] = subsys[i].submodule_offset[HW_MMU];
			core_array->reg_off[SUB_MOD_MMU_WR] = subsys[i].submodule_offset[HW_MMU_WR];
			core_array->reg_off[SUB_MOD_AXIFE] = subsys[i].submodule_offset[HW_AXIFE];
			core_array->reg_off[SUB_MOD_UFBC] = subsys[i].submodule_offset[HW_AFBC];
			core_array->reg_off[SUB_MOD_AXI2TO1] = subsys[i].submodule_offset[HW_AXI2TO1];

			core_array->io_size[SUB_MOD_VCMD] = subsys[i].submodule_iosize[HW_VCMD];
			core_array->io_size[SUB_MOD_MAIN] = subsys[i].submodule_iosize[HW_VCD];
			core_array->io_size[SUB_MOD_DEC400] = subsys[i].submodule_iosize[HW_DEC400];
			core_array->io_size[SUB_MOD_MMU] = subsys[i].submodule_iosize[HW_MMU];
			core_array->io_size[SUB_MOD_MMU_WR] = subsys[i].submodule_iosize[HW_MMU_WR];
			core_array->io_size[SUB_MOD_AXIFE] = subsys[i].submodule_iosize[HW_AXIFE];
			core_array->io_size[SUB_MOD_UFBC] = subsys[i].submodule_iosize[HW_AFBC];
			core_array->io_size[SUB_MOD_AXI2TO1] = subsys[i].submodule_iosize[HW_AXI2TO1];

			core_array->hwregs[SUB_MOD_MAIN] = subsys[i].submodule_hwregs[HW_VCD];
			core_array->hwregs[SUB_MOD_DEC400] = subsys[i].submodule_hwregs[HW_DEC400];
			core_array->hwregs[SUB_MOD_MMU] = subsys[i].submodule_hwregs[HW_MMU];
			core_array->hwregs[SUB_MOD_MMU_WR] = subsys[i].submodule_hwregs[HW_MMU_WR];
			core_array->hwregs[SUB_MOD_AXIFE] = subsys[i].submodule_hwregs[HW_AXIFE];
			core_array->hwregs[SUB_MOD_AXI2TO1] = subsys[i].submodule_hwregs[HW_AXI2TO1];

			j++;
		}
	}
	vcmd_mgr->subsys_num = j;
	vcmd_klog(LOGLVL_CONFIG, "%d VCMD cores found\n", j);
}

/**
 * @brief vcmd driver initialization
 * @param struct subsys_config *subsys: info of sub-systems.
 * @param int subsys_num: number of sub-systems.
 * @param void *dev: device handler
 * @return void *: NULL: failed; other: vcmd driver handler.
 */
void *hantrovcmd_init(struct subsys_config *subsys,
						int subsys_num, void *dev)
{
	int result;
	struct hantrovcmd_dev *dev_ctx;
	vcmd_mgr_t *vcmd_mgr;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev;
#endif

	vcmd_mgr = vmalloc(sizeof(vcmd_mgr_t));
	if (!vcmd_mgr)
		return NULL;

	memset(vcmd_mgr, 0, sizeof(vcmd_mgr_t));
	SubsysToVcmdCoreCfg(subsys, subsys_num, vcmd_mgr);

	if (!vcmd_mgr->subsys_num)
		goto err;

	subsys_num = vcmd_mgr->subsys_num;
	vcmd_mgr->dev = (struct device *)dev;

	vcmd_mgr->mem_vcmd.size = ALIGN_4K(SLOT_NUM_CMDBUF * SLOT_SIZE_CMDBUF);
	vcmd_mgr->mem_status.size = ALIGN_4K(SLOT_NUM_CMDBUF * SLOT_SIZE_STATUSBUF);
	vcmd_mgr->mem_regs.size = ALIGN_4K(subsys_num * SLOT_SIZE_REGBUF);
#if defined CONFIG_XRING_VPU && defined CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	mutex_init(&vcmd_mgr->reg_buf_lock);
	result = xring_vdec_set_ref(vcmd_mgr);
	if (result)
		goto reg_buf_fail;
#else
	result = vcmd_init(vcmd_mgr, subsys);
	if (result)
		goto err;
#endif

	dev_ctx = vmalloc(sizeof(struct hantrovcmd_dev) * subsys_num);
	if (!dev_ctx)
		goto err;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEBUG_VCMDBUF_CHECK)
	atomic_set(&dev_ctx->print_error_reg, 0);
#endif
	vcmd_mgr->dev_ctx = dev_ctx;
	dev_ctx_init(vcmd_mgr);

	vcmd_mgr->init_po = create_process_object();
	if (!vcmd_mgr->init_po)
		goto err;

	result = vcmd_reserve_IO(vcmd_mgr);
	if (result < 0)
		goto err0;
	vcmd_reset_asic(vcmd_mgr);

#ifdef SUPPORT_DBGFS
	/* for debugfs */
	if (_dbgfs_init((void *)vcmd_mgr))
		goto err0;
	_dbgfs_init_ctx((void *)vcmd_mgr, 0);
#endif
	/* get the IRQ line */
	result = vcmd_reserve_irq(vcmd_mgr);
	if (result < 0)
		goto err0;
#if !defined CONFIG_XRING_VPU || !defined CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	vcmd_init_objs(vcmd_mgr);
#endif
	vcmd_init_nodes(vcmd_mgr);
	vcmd_init_free_obj_list(vcmd_mgr);

	/* create vcmd kthread, which need to be woken up */
	_vcmd_kthread_create(vcmd_mgr);

	/* add timer to polling ISR when need */
	polling_isr_timer_start(vcmd_mgr);

#if defined CONFIG_XRING_VPU && defined CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	xring_vdec_read_registers(vcmd_mgr);
#else
	/* read all registers of main-module for each dev
	 * for analyzing configuration in cwl
	 */
	read_main_module_all_registers(vcmd_mgr);
	if (_check_hwid(vcmd_mgr)) {
		vcmd_klog(LOGLVL_ERROR, "check hwid from vcmd reg buffer failed!\n");
		msleep(1000);
		read_main_module_all_registers(vcmd_mgr);
	}
#endif

	return vcmd_mgr;

err0:
	vcmd_release_IO(vcmd_mgr);

err:
#ifdef PCIE_EN
	_vcmd_pcie_cleanup(vcmd_mgr);
#else
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_vcmd);
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_status);
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_regs);
#endif

	free_process_object(vcmd_mgr->init_po);

	if (vcmd_mgr->dev_ctx)
		vfree(vcmd_mgr->dev_ctx);
#ifdef CONFIG_XRING_VPU
#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	if (vcmd_mgr->vcmd_reg_buf)
		vfree(vcmd_mgr->vcmd_reg_buf);
reg_buf_fail:
	mutex_destroy(&vcmd_mgr->reg_buf_lock);

#elif defined(CONFIG_XRING_VCMD_USE_DMA_MEM)
	xring_vcmd_free_dma_mem(vcmd_mgr);
#endif
#endif // CONFIG_XRING_VPU

	if (vcmd_mgr)
		vfree(vcmd_mgr);
	vcmd_klog(LOGLVL_ERROR, "module not inserted!\n");
	return NULL;
}

/**
 * @brief de-init vcmd driver.
 */
void hantrovcmd_cleanup(void *_vcmd_mgr)
{
	int i = 0;
	vcmd_mgr_t *vcmd_mgr;
	struct hantrovcmd_dev *dev_ctx;
#ifdef CONFIG_XRING_VPU
	int j;
#endif

	if (!_vcmd_mgr)
		goto out;

	vcmd_mgr = (vcmd_mgr_t *)_vcmd_mgr;
	dev_ctx = vcmd_mgr->dev_ctx;

	_vcmd_kthread_stop(vcmd_mgr);

	polling_isr_timer_stop(vcmd_mgr);

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		if (!dev_ctx[i].hwregs)
			continue;

		/* free the vcmd IRQ */
		if (dev_ctx[i].subsys_info->irq != -1)
			free_irq(dev_ctx[i].subsys_info->irq, (void *)vcmd_mgr);
#ifdef CONFIG_XRING_VPU
		for (j = 0; j < VCMD_TIMER_MAX; j++) {
#if (KERNEL_VERSION(6, 15, 0) > LINUX_VERSION_CODE)
			del_timer_sync(&dev_ctx[i].vcmd_timer[j].timer);
#else
			timer_delete_sync(&dev_ctx[i].vcmd_timer[j].timer);
#endif
	}
		if (dev_ctx[i].wq)
			destroy_workqueue(dev_ctx[i].wq);
#endif
	}

#ifdef SUPPORT_DBGFS
	_dbgfs_cleanup((void *)vcmd_mgr);
#endif
	vcmd_release_IO(vcmd_mgr);
	vfree(dev_ctx);

	//release_vcmd_non_cachable_memory();
#ifdef PCIE_EN
	_vcmd_pcie_cleanup(vcmd_mgr);
#else
#ifdef HANTROMMU_SUPPORT
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_vcmd);
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_status);
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_regs);
#else
#ifdef CONFIG_XRING_VPU
#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	mutex_destroy(&vcmd_mgr->reg_buf_lock);
	if (vcmd_mgr->vcmd_reg_buf)
		vfree(vcmd_mgr->vcmd_reg_buf);
#elif defined(CONFIG_XRING_VCMD_USE_DMA_MEM)
	xring_vcmd_free_dma_mem(vcmd_mgr);
#endif
#endif // CONFIG_XRING_VPU
#endif // HANTROMMU_SUPPORT
#endif // PCIE_EN
	free_process_object(vcmd_mgr->init_po);
	vfree(vcmd_mgr);
out:
	vcmd_klog(LOGLVL_FLOW, "module removed\n");
}

/**
 * @brief flush slice regs in vcmd driver
 */
static long flush_slice_regs(vcmd_mgr_t *vcmd_mgr,
			struct subsys_regs_desc *slice_regs)
{
	u32 cmdbuf_id = slice_regs->id;
	struct hantrovcmd_dev *dev = NULL;
	struct cmdbuf_obj *obj = NULL;
	bi_list_node *node = NULL;
	u8 *hwregs;
	unsigned long flags, flags2;
	u32 reg_id;
	int i;
	u32 timeout_val;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif
	if (CMDBUF_ID_CHECK(cmdbuf_id) < 0)
		return 0;

	node = &vcmd_mgr->nodes[cmdbuf_id];
	obj = (struct cmdbuf_obj *)node->data;

	if (obj->owner == NULL) {
		vcmd_klog(LOGLVL_ERROR, "%s: cmdbuf owner is NONE !!!\n", __func__);
		return 0;
	}

	if (obj->slice_run_done != 2) {
		vcmd_klog(LOGLVL_ERROR, "%s: cmdbuf is not in slice decoding !!!\n",
								__func__);
		return 0;
	}

	if (obj->core_id >= vcmd_mgr->subsys_num) {
		vcmd_klog(LOGLVL_ERROR, "%s: NOT a valid core for current obj!\n", __func__);
		return 0;
	}

	dev = &vcmd_mgr->dev_ctx[obj->core_id];
	hwregs = dev->subsys_info->hwregs[SUB_MOD_MAIN];

	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		return -EBUSY;
	}

#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)
	TRACE_VDEC_EVENT(FTRACEMASK_WFD, flush_slice_regs, "[dec] flush slice regs", obj->cmdbuf_id);
	if (dec_dev->wfd_ops && dec_dev->wm->slice_outbuf[obj->cmdbuf_id].xring_slice_mode)
		xring_wfd_trace("flush slice regs: cmdbuf[%d]\n", obj->cmdbuf_id);
#endif

	spin_lock_irqsave(dev->spinlock, flags);
	_vcmd_del_timer(dev, VCMD_TIMER_BUFFER_EMPTY);

	if (obj->executing_status == CMDBUF_EXE_STATUS_SLICE_DECODING_ABORTED) {
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(dec_dev);
		return 0;
	}

	if (dev->state == VCMD_STATE_POWER_OFF) {
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(dec_dev);
		return -EBUSY;
	}

	spin_lock_irqsave(&dev->abn_irq_lock, flags2);
	for (i = 0; i < slice_regs->reg_num - 1; i++) {
		reg_id = slice_regs->regs[i].reg_id;
		iowrite32(slice_regs->regs[i].reg_data, (void __iomem *)(hwregs + 4 * reg_id));
	}

	iowrite32(slice_regs->regs[i].reg_data, (void __iomem *)(hwregs + 0x4));
	//enable sw_timeout_override_e (bit 31 of reg319), to start decoder timer
	timeout_val = (u32)ioread32((void __iomem *)(hwregs + 0x4 * 319));
	iowrite32((timeout_val | (0x80000000)), (void __iomem *)(hwregs + 0x4 * 319));
	obj->slice_run_done = 0;
	vcmd_write_reg((const void *)dev->hwregs,
		VCMD_REGISTER_EXT_INT_GATE_OFFSET,
		dev->intr_gate_mask);

	spin_unlock_irqrestore(&dev->abn_irq_lock, flags2);

#ifdef SUPPORT_WATCHDOG
	_vcmd_watchdog_feed(dev, WD_FEED_RESUME);
#endif
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_PM_UNLOCK(dec_dev);

	return 0;
}

/**
 * @brief abort the decoder of the cmdbuf_id which is waiting more slice.
 */
static long abort_cmdbuf(vcmd_mgr_t *vcmd_mgr, u16 cmdbuf_id)
{
	struct hantrovcmd_dev *dev = NULL;
	struct cmdbuf_obj *obj = NULL;
	bi_list_node *node = NULL;
	u8 *hwregs;
	u16 reg_id_exe = -1;
	unsigned long flags;

#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (CMDBUF_ID_CHECK(cmdbuf_id) < 0)
		return -EINVAL;
#endif

	node = &vcmd_mgr->nodes[cmdbuf_id];
	obj = (struct cmdbuf_obj *)node->data;

	if (obj->core_id >= vcmd_mgr->subsys_num) {
		vcmd_klog(LOGLVL_ERROR, "%s: NOT a valid core for current obj!\n", __func__);
		return -1;
	}

	dev = &vcmd_mgr->dev_ctx[obj->core_id];
	hwregs = dev->subsys_info->hwregs[SUB_MOD_MAIN];
	XRING_REGBUF_LOCK(vcmd_mgr);
	if (dev->reg_mem_va)
		reg_id_exe = (u16)(*(dev->reg_mem_va + REG_ID2_CMDBUF_EXE_ID));
	XRING_REGBUF_UNLOCK(vcmd_mgr);
	if (cmdbuf_id == reg_id_exe) {
		spin_lock_irqsave(dev->spinlock, flags);
		abort_vcd(hwregs);
		spin_unlock_irqrestore(dev->spinlock, flags);
	} else {
		//should not happen
		vcmd_klog(LOGLVL_ERROR, "ERROR cmdbuf id %u not match with current dev %u!\n",
				cmdbuf_id, reg_id_exe);
		return -1;
	}

	return 0;
}

/**
 * @brief drop cmdbufs_id or releae cmd from this po
 */
static long drop_release_cmdbufs(vcmd_mgr_t *vcmd_mgr,
								struct proc_obj *po, void *owner)
{
	struct hantrovcmd_dev *dev;
	bi_list *list;
	bi_list_node *node;
	struct cmdbuf_obj *obj, *curr_obj;

	u32 i, handled, to_drop;
	u32 has_work_node;
	unsigned long flags;
	int aborted_cmdbuf_id;
	long dropped_cmdbuf_num = 0;
	int ret = -1, abort_failed = -2;

	handled = 0;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -1;
	}
#endif

	//remove nodes in dev->work_list
	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		if (dev == NULL || dev->hwregs == NULL)
			continue;

		list = &dev->work_list;

		has_work_node = 0;

		if (down_killable(&dev->work_sem)) {
			vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
			return -ERESTARTSYS;
		}
		node = list->head;
		while (node) {
			obj = (struct cmdbuf_obj *)node->data;
			if (obj->po == po) {
				if ((owner == NULL) || (owner == obj->owner)) {
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)
					if (dec_dev->wfd_ops &&
						dec_dev->wm->xring_wfd_get_slice_info_flags &&
						dec_dev->wm->slice_outbuf[obj->cmdbuf_id].xring_slice_mode &&
						dec_dev->wm->wfd_owner == owner) {
						/* release wfd buffer */
						dec_dev->wfd_ops->release_slice_text_buf(dec_dev->wm, vcmd_mgr->dev);
						dec_dev->wm->xring_wfd_get_slice_info_flags = 0;
						dec_dev->wm->wfd_owner = NULL;
					}
#endif
					has_work_node = 1;
					break;
				}
			}
			node = node->next;
		}
		up(&dev->work_sem);

		if (has_work_node == 0)
			continue;

		spin_lock_irqsave(dev->spinlock, flags);
		if (dev->state == VCMD_STATE_WORKING) {
			spin_unlock_irqrestore(dev->spinlock, flags);
			vcmd_klog(LOGLVL_FLOW, "Abort dev[%d].\n", dev->core_id);
			ret = vcmd_abort(dev, &aborted_cmdbuf_id);
#ifdef CONFIG_XRING_VPU
			if (ret < 0 || (ret && CMDBUF_ID_CHECK(aborted_cmdbuf_id) < 0))
				ret = abort_failed;
#else
			if (ret < 0 || CMDBUF_ID_CHECK(aborted_cmdbuf_id) < 0)
				ret = abort_failed;
#endif
			if (ret == 1) {
				vcmd_klog(LOGLVL_WARNING,
					"%s: Currently it is slice decoding, vcmd abort failed!\n.",
					__func__);
				curr_obj = &vcmd_mgr->objs[aborted_cmdbuf_id];
				if ((curr_obj->owner == owner) ||
					 (owner == NULL && curr_obj->po == po)) {
					XRING_PM_LOCK(dec_dev);
					if (XRING_POWER_IS_DESIRED(dec_dev)) {
						spin_lock_irqsave(dev->spinlock, flags);
						abort_vcd(dev->subsys_info->hwregs[SUB_MOD_MAIN]);
						spin_unlock_irqrestore(dev->spinlock, flags);
					}
					XRING_PM_UNLOCK(dec_dev);

					wait_event_timeout(*dev->abort_waitq,
						(dev->state == VCMD_STATE_IDLE || curr_obj->cmdbuf_run_done),
						msecs_to_jiffies(ONE_SLICE_WAIT_TIME));
					ret = 2;
#ifdef CONFIG_XRING_VPU
					/*
					 * here means slice decoding abort done.
					 * Because power-down process might be interrupted by vcmdabort,
					 * pm_runtime_get needs to be executed again to reset the idle and power.
					 * usage_count counts, ensuring that no power leakage occurs when all instances exit.
					 */
					if (dec_dev->pm->runtime.enable && dec_dev->pm_ops) {
						dec_dev->pm_ops->pm_runtime_get_noresume(dec_dev->pm);
						XRING_PM_LOCK(dec_dev);
						XRING_PM_SET_ABORT(dec_dev, 0);
						XRING_PM_UNLOCK(dec_dev);
					}
#endif
				} else {
					atomic_set(&curr_obj->need_restart, 0);
				}
			}

			spin_lock_irqsave(dev->spinlock, flags);
			if (ret == 0 || ret == 2) {
				if (dev->state != VCMD_STATE_IDLE &&
					dev->state != VCMD_STATE_POWER_OFF) {
					vcmd_klog(LOGLVL_ERROR, "dev [%d] is not aborted as expected, state %d.\n",
							dev->core_id, dev->state);
					ret = abort_failed;
				}
			}
		}
		spin_unlock_irqrestore(dev->spinlock, flags);

		if (down_killable(&dev->work_sem)) {
			vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
			return -ERESTARTSYS;
		}
		node = list->head;
		while (node) {
			obj = (struct cmdbuf_obj *)node->data;
			if (obj->po == po || obj->cmdbuf_need_remove) {
				to_drop = 0;
				if (owner && owner == obj->owner && !obj->cmdbuf_run_done) {
					to_drop = 1;
					handled++;
				}
				if (owner == NULL || to_drop == 1) {
					vcmd_klog(LOGLVL_FLOW, "cmdbuf %d of process %p is released or dropped\n",
											obj->cmdbuf_id, obj->filp);
					return_process_resource(obj->po, obj);
					dev_remove_job2(vcmd_mgr, dev, node);
				}
			}

			node = node->next;
		}
		if (ret == 1)
			atomic_set(&curr_obj->need_restart, 1);

		up(&dev->work_sem);

		vcmd_klog(LOGLVL_FLOW, "Restart dev[%d].\n", dev->core_id);
		if (ret >= 0) {
			if (ret == 1 && atomic_read(&curr_obj->need_restart) &&
				dev->state != VCMD_STATE_WORKING)
				atomic_set(&curr_obj->need_restart, 0);

			XRING_PM_LOCK(dec_dev);
			vcmd_start2(dev, 0);
			XRING_PM_UNLOCK(dec_dev);
		} else if (ret == abort_failed) {
			vcmd_klog(LOGLVL_ERROR, "vcmd abort failed, please re-power sub-system\n");
			/*re-power sub-system*/
#ifdef CONFIG_XRING_VPU
			XRING_PM_LOCK(dec_dev);
			if (dec_dev->pm_ops && dec_dev->pm_ops->pm_hw_reset) {
				ret = dec_dev->pm_ops->pm_hw_reset(dec_dev->dev);
				if (ret)
					vcmd_klog(LOGLVL_ERROR, "Fail to reset vdec, ret %d!\n", ret);
			}
			vcmd_start2(dev, 0);
			XRING_PM_UNLOCK(dec_dev);
			vcmd_klog(LOGLVL_WARNING, "reset hardware success, ret %d, dev->state %d\n",
					ret, dev->state);
#endif
		}
	}

	// remove cmdbuf reserved but not in work_list or has been dropped
	for (i = 0; i < SLOT_NUM_CMDBUF; i++) {
		obj = &vcmd_mgr->objs[i];
		if (obj->po == po) {
			if (owner == NULL ||
				(owner == obj->owner && !obj->cmdbuf_run_done)) {
				if (owner)
					return_process_resource(obj->po, obj);
#ifdef CONFIG_XRING_VPU
				spin_lock(dev->po_spinlock);
				return_cmdbuf(vcmd_mgr, i);
				spin_unlock(dev->po_spinlock);
#else
				return_cmdbuf(vcmd_mgr, i);
#endif
			}
		}
	}

	if (owner && handled) {
		dropped_cmdbuf_num = handled;
		wake_up_interruptible_all(&po->job_waitq);
	}

	vcmd_klog(LOGLVL_FLOW, "dropped_cmdbuf_num %ld, dev->state %u\n", dropped_cmdbuf_num, dev->state);
	return dropped_cmdbuf_num;
}

/**
 * @brief drop owner from current po
 */
static long drop_owner(vcmd_mgr_t *vcmd_mgr, struct proc_obj *po,
												void *owner)
{
	u32 module_type;
	long dropped_cmdbuf_num = 0;

	module_type = po->module_type;
#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (module_type >= MAX_VCMD_TYPE) {
		vcmd_klog(LOGLVL_WARNING, "module_type(%u) >= MAX_VCMD_TYPE(%u)\n", module_type, MAX_VCMD_TYPE);
		return -EINVAL;
	}
	if (!vcmd_mgr->module_mgr[module_type].sem.wait_list.prev
		&& !vcmd_mgr->module_mgr[module_type].sem.wait_list.next) {
		vcmd_klog(LOGLVL_ERROR, "semaphore has not been initialized\n");
		return -EINVAL;
	}
#endif

	if (down_killable(&vcmd_mgr->module_mgr[module_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return -ERESTARTSYS;
	}

	dropped_cmdbuf_num = drop_release_cmdbufs(vcmd_mgr, po, owner);

	up(&vcmd_mgr->module_mgr[module_type].sem);
	return dropped_cmdbuf_num;
}

/**
 * @brief release owner
 */
#ifdef CONFIG_XRING_VPU
static int release_owner(vcmd_mgr_t *vcmd_mgr, void *owner)
{
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
	if (dec_dev->clk_ops)
		return dec_dev->clk_ops->clk_mgr_remove_owner((void *)vcmd_mgr, owner);

	return 0;
}
#endif

/**
 * @brief release all owners from current po to end po
 */
static void release_owners(vcmd_mgr_t *vcmd_mgr, struct proc_obj *po)
{
	spin_lock(&po->job_lock);
	po->need_to_released = 1;
	spin_unlock(&po->job_lock);
	wake_up_interruptible_all(&po->job_waitq);
}

/**
 * @brief wait the cmdbuf with special owner done
 */
static long wait_owner_done(vcmd_mgr_t *vcmd_mgr, struct proc_obj *po, void *owner)
{
	struct cmdbuf_obj *obj = NULL;
	u32 module_type;
	u32 i, ret;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif
	ret = 0;
	module_type = po->module_type;
#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (module_type >= MAX_VCMD_TYPE) {
		vcmd_klog(LOGLVL_WARNING, "module_type(%u) >= MAX_VCMD_TYPE(%u)\n", module_type, MAX_VCMD_TYPE);
		return -EINVAL;
	}
	if (!vcmd_mgr->module_mgr[module_type].sem.wait_list.prev
		&& !vcmd_mgr->module_mgr[module_type].sem.wait_list.next) {
		vcmd_klog(LOGLVL_ERROR, "semaphore has not been initialized\n");
		return -EINVAL;
	}
#endif

	if (down_killable(&vcmd_mgr->module_mgr[module_type].sem)) {
		vcmd_klog(XRING_LOGLVL_WARNING, "down_interruptible is interrupted.\n");
		return -ERESTARTSYS;
	}

	for (i = 0; i < SLOT_NUM_CMDBUF; i++) {
		obj = &vcmd_mgr->objs[i];
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)
		if (dec_dev->wfd_ops &&
			dec_dev->wm->xring_wfd_get_slice_info_flags &&
			dec_dev->wm->slice_outbuf[i].xring_slice_mode &&
			dec_dev->wm->wfd_owner == owner) {
			/* release wfd buffer */
			dec_dev->wfd_ops->release_slice_text_buf(dec_dev->wm, vcmd_mgr->dev);
			dec_dev->wm->xring_wfd_get_slice_info_flags = 0;
			dec_dev->wm->wfd_owner = NULL;
		}
#endif
		if (obj->po == po && obj->owner == owner) {
			ret = 1;
			break;
		}
	}

	up(&vcmd_mgr->module_mgr[module_type].sem);
	return ret;
}

/**
 * @brief ioctl function of vcmd driver.
 */
long hantrovcmd_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	int err = 0;
	long tmp;
	struct vcmd_priv_ctx *ctx = (struct vcmd_priv_ctx *)filp->private_data;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)ctx->vcmd_mgr;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	_log_ioctl_cmd(cmd);
	/*
	 * extract the type and number bitfields, and don't encode
	 * wrong cmds: return ENOTTY (inappropriate ioctl)
	 * before access_ok()
	 */
	if (_IOC_TYPE(cmd) != HANTRO_VCMD_IOC_MAGIC)
		return -ENOTTY;
	if ((_IOC_TYPE(cmd) == HANTRO_VCMD_IOC_MAGIC &&
		 _IOC_NR(cmd) > HANTRO_VCMD_IOC_MAXNR))
		return -ENOTTY;

		/*
		 * the direction is a bitmask, and VERIFY_WRITE catches R/W
		 * transfers. `Type' is user-oriented, while
		 * access_ok is kernel-oriented, so the concept of "read" and
		 * "write" is reversed
		 */
#if (KERNEL_VERSION(5, 0, 0) > LINUX_VERSION_CODE)
	if (_IOC_DIR(cmd) & _IOC_READ)
		err = !access_ok(VERIFY_WRITE, (void __user *)arg,
				 _IOC_SIZE(cmd));
	else if (_IOC_DIR(cmd) & _IOC_WRITE)
		err = !access_ok(VERIFY_READ, (void __user *)arg,
				 _IOC_SIZE(cmd));
#else
	if (_IOC_DIR(cmd) & _IOC_READ)
		err = !access_ok((void *)arg, _IOC_SIZE(cmd));
	else if (_IOC_DIR(cmd) & _IOC_WRITE)
		err = !access_ok((void *)arg, _IOC_SIZE(cmd));
#endif
	if (err)
		return -EFAULT;

	switch (cmd) {
	case HANTRO_VCMD_IOCH_GET_CMDBUF_PARAMETER: {
		struct cmdbuf_mem_parameter mem = {0};
#ifdef CONFIG_XRING_VPU
		/* fuzz report */
		memset(&mem, 0, sizeof(struct cmdbuf_mem_parameter));
#endif
		vcmd_klog(LOGLVL_CONFIG, "VCMD get cmdbuf parameter\n");
		mem.cmdbuf_unit_size = SLOT_SIZE_CMDBUF;
		mem.status_cmdbuf_unit_size = SLOT_SIZE_STATUSBUF;
		mem.vcmd_regbuf_unit_size = SLOT_SIZE_REGBUF;
		mem.cmdbuf_total_size = vcmd_mgr->mem_vcmd.size;
		mem.phy_cmdbuf_addr = vcmd_mgr->mem_vcmd.pa;
		mem.status_cmdbuf_total_size = vcmd_mgr->mem_status.size;
		mem.phy_status_cmdbuf_addr = vcmd_mgr->mem_status.pa;
		mem.vcmd_regbuf_total_size = vcmd_mgr->mem_regs.size;
		mem.phy_vcmd_regbuf_addr = vcmd_mgr->mem_regs.pa;
		mem.mmu_phy_status_cmdbuf_addr = vcmd_mgr->mem_status.mmu_ba;
		mem.mmu_phy_cmdbuf_addr = vcmd_mgr->mem_vcmd.mmu_ba;
		mem.mmu_phy_vcmd_regbuf_addr = vcmd_mgr->mem_regs.mmu_ba;
		mem.base_ddr_addr = vcmd_mgr->pa_trans_offset;
		tmp = copy_to_user((struct cmdbuf_mem_parameter __user *)arg,
				 &mem, sizeof(struct cmdbuf_mem_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %li\n", tmp);
			return -EFAULT;
		}
		break;
	}
	case HANTRO_VCMD_IOCH_GET_VCMD_PARAMETER: {
		struct config_parameter param;
		struct proc_obj *po = NULL;
		u16 m_type;
		struct hantrovcmd_dev *dev;
		struct vcmd_subsys_info *info;

		vcmd_klog(LOGLVL_CONFIG, "VCMD get vcmd config parameter\n");
		tmp = copy_from_user(&param,
				   (struct config_parameter __user *)arg,
				   sizeof(struct config_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %li\n", tmp);
			return -EFAULT;
		}
		po = (struct proc_obj *)ctx->po;
		if (!po) {
			vcmd_klog(LOGLVL_ERROR, "%s: not find process obj!\n", __func__);
			return -1;
		}
		//spin_lock(&po->spinlock);
		po->module_type = param.module_type;
		m_type = param.module_type;

#ifdef CONFIG_XRING_VPU
		if (m_type >= MAX_VCMD_TYPE) {
			vcmd_klog(LOGLVL_ERROR, "m_type(%u) >= MAX_VCMD_TYPE(%u)\n", m_type, MAX_VCMD_TYPE);
			return -EINVAL;
		}
#endif

		//spin_unlock(&po->spinlock);
		if (vcmd_mgr->module_mgr[m_type].num) {
			dev = vcmd_mgr->module_mgr[m_type].dev[0];
			info = dev->subsys_info;
			param.submodule_main_addr = info->reg_off[SUB_MOD_MAIN];
			param.submodule_dec400_addr = info->reg_off[SUB_MOD_DEC400];
			param.submodule_MMU_addr = info->reg_off[SUB_MOD_MMU];
			param.submodule_MMUWrite_addr = info->reg_off[SUB_MOD_MMU_WR];
			param.submodule_axife_addr = info->reg_off[SUB_MOD_AXIFE];
			param.vcmd_hw_version_id =	dev->hw_version_id;
			param.vcmd_core_num = vcmd_mgr->module_mgr[m_type].num;
		} else {
			param.submodule_main_addr = 0xffff;
			param.submodule_dec400_addr = 0xffff;
			param.submodule_MMU_addr = 0xffff;
			param.submodule_MMUWrite_addr = 0xffff;
			param.submodule_axife_addr = 0xffff;
			param.vcmd_core_num = 0;
			param.vcmd_hw_version_id = HW_ID_1_0_C;
		}
		tmp = copy_to_user((struct config_parameter __user *)arg, &param,
				 sizeof(struct config_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %li\n", tmp);
			return -EFAULT;
		}

		break;
	}
	case HANTRO_VCMD_IOCH_RESERVE_CMDBUF: {
		long ret;
		struct exchange_parameter param;
		struct proc_obj *po = _GET_PO(filp);

		tmp = copy_from_user(&param,
				   (struct exchange_parameter __user *)arg,
				   sizeof(struct exchange_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %li\n", tmp);
			return -EFAULT;
		}
		ret = reserve_cmdbuf(vcmd_mgr, po, &param);
		if (ret == 0) {
			tmp = copy_to_user((struct exchange_parameter __user *)arg,
					 &param,
					 sizeof(struct exchange_parameter));
			if (tmp) {
				vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %li\n", tmp);
				return -EFAULT;
			}
		}
		vcmd_klog(LOGLVL_CONFIG, "VCMD Reserve CMDBUF %d\n", param.cmdbuf_id);
		return ret;
	}

	case HANTRO_VCMD_IOCH_LINK_RUN_CMDBUF: {
		struct exchange_parameter param;
		long retVal;
		struct proc_obj *po = _GET_PO(filp);

		tmp = copy_from_user(&param,
				   (struct exchange_parameter __user *)arg,
				   sizeof(struct exchange_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %li\n", tmp);
			return -EFAULT;
		}

		vcmd_klog(LOGLVL_CONFIG, "VCMD link and run CMDBUF %d\n", param.cmdbuf_id);
		retVal = link_and_run_cmdbuf(vcmd_mgr, po, &param);
		tmp = copy_to_user((struct exchange_parameter __user *)arg,
				 &param, sizeof(struct exchange_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %li\n", tmp);
			return -EFAULT;
		}
		return retVal;
	}

	case HANTRO_VCMD_IOCH_WAIT_CMDBUF: {
		u16 cmdbuf_id;
		long ret, tmp;
		struct proc_obj *po = _GET_PO(filp);
		struct wait_cmdbuf cmdbuf;

		tmp = copy_from_user(&cmdbuf, (struct wait_cmdbuf __user *)arg,
				   sizeof(struct wait_cmdbuf));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %li\n", tmp);
			return -EFAULT;
		}
		cmdbuf_id = cmdbuf.id;
		/*high 16 bits are core id, low 16 bits are cmdbuf_id*/

		vcmd_klog(LOGLVL_FLOW, "VCMD wait for CMDBUF %d start.\n", cmdbuf_id);

		ret = wait_cmdbuf_ready(vcmd_mgr, po, cmdbuf_id, &cmdbuf);
		if (ret == 0) {
#ifdef CONFIG_XRING_VPU
			if (dec_dev->pm_ops && dec_dev->pm->runtime.enable)
				dec_dev->pm_ops->pm_runtime_put(vcmd_mgr);

			vcmd_klog(LOGLVL_INFO, "VCMD wait for CMDBUF %d finishing.\n", cmdbuf.id);
#endif
			tmp = copy_to_user((struct wait_cmdbuf __user *)arg,
					 &cmdbuf, sizeof(struct wait_cmdbuf));
			if (tmp) {
				vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %li\n", tmp);
				return -EFAULT;
			}
			return ret;
		}
		return -1;

		break;
	}

	case HANTRO_VCMD_TOCH_GET_CMDBUF_STATUS: {
		struct wait_cmdbuf cmdbuf;
		long tmp;

		vcmd_klog(LOGLVL_FLOW, "VCMD get cmdbuf execute status.\n");

		tmp = copy_from_user(&cmdbuf, (struct wait_cmdbuf __user *)arg,
				   sizeof(struct wait_cmdbuf));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %li\n", tmp);
			return -EFAULT;
		}
		if (CMDBUF_ID_CHECK(cmdbuf.id) < 0)
			return -1;

		cmdbuf.exe_status = vcmd_mgr->objs[cmdbuf.id].executing_status;
		tmp = copy_to_user((struct wait_cmdbuf __user *)arg,
					 &cmdbuf, sizeof(struct wait_cmdbuf));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %li\n", tmp);
			return -EFAULT;
		}

		return 0;
	}

	case HANTRO_VCMD_IOCH_PUSH_SLICE_REG: {
		struct subsys_regs_desc slice_regs;

		vcmd_klog(LOGLVL_FLOW, "VCMD push slice reg for buffer empty.\n");
		/* get registers from user space*/
		tmp = copy_from_user(&slice_regs, (void __user *)arg,
				     sizeof(struct subsys_regs_desc));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %li\n", tmp);
			return -EFAULT;
		}
#ifdef CONFIG_XRING_VPU
		/* fuzz report */
		if (slice_regs.reg_num >= STORE_REGS_NUM) {
			vcmd_klog(LOGLVL_ERROR, "slice_regs.reg_num(%u) >= STORE_REGS_NUM(%u)\n", slice_regs.reg_num, STORE_REGS_NUM);
			return -EFAULT;
		}
#endif
		return flush_slice_regs(vcmd_mgr, &slice_regs);
	}

	case HANTRO_VCMD_IOCH_ABORT_CMDBUF: {
		u16 cmdbuf_id;

		vcmd_klog(LOGLVL_FLOW, "VCMD abort slice for seek.\n");
		/* get registers from user space*/
		tmp = __get_user(cmdbuf_id, (u16 __user *)arg);
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %li\n", tmp);
			return -EFAULT;
		}

		if (CMDBUF_ID_CHECK(cmdbuf_id) < 0)
			return -1;

		XRING_PM_LOCK(dec_dev);
		if (!XRING_POWER_IS_DESIRED(dec_dev)) {
			XRING_PM_UNLOCK(dec_dev);
			return -EBUSY;
		}
		tmp = abort_cmdbuf(vcmd_mgr, cmdbuf_id);
		if (tmp) {
			XRING_PM_UNLOCK(dec_dev);
			vcmd_klog(LOGLVL_ERROR, "abort_cmdbuf failed, returned %li\n", tmp);
			return -EFAULT;
		}
		XRING_PM_UNLOCK(dec_dev);

		break;
	}

	case HANTRO_VCMD_IOCH_DROP_OWNER: {
		long dropped_cmdbuf_num = 0;
		struct proc_obj *po = _GET_PO(filp);

		vcmd_klog(LOGLVL_FLOW, "VCMD drop owner %p for seek.\n", (void *)arg);

		tmp = drop_owner(vcmd_mgr, po, (void *)arg);
		if (tmp < 0) {
			vcmd_klog(LOGLVL_ERROR, "drop_owner failed, returned %li\n", tmp);
			return -EFAULT;
		}
#ifdef CONFIG_XRING_VPU
		if (dec_dev->pm_ops && dec_dev->pm->runtime.enable)
			dec_dev->pm_ops->pm_runtime_put(vcmd_mgr);
#endif

		dropped_cmdbuf_num = tmp;

		return dropped_cmdbuf_num;
	}

#ifdef CONFIG_XRING_VPU
	case HANTRO_VCMD_IOCH_RELEASE_OWNER: {
		vcmd_klog(LOGLVL_FLOW, "VCMD release owner to end stream of the owner.\n");
		return release_owner(vcmd_mgr, (void *)arg);
	}
#endif

	case HANTRO_VCMD_IOCH_RELEASE_OWNERS: {
		struct proc_obj *po = _GET_PO(filp);

		vcmd_klog(LOGLVL_FLOW, "VCMD release owner to end all streams of the po.\n");

		release_owners(vcmd_mgr, po);

		return 0;
	}

	case HANTRO_VCMD_IOCH_WAIT_OWNER_DONE: {
		struct proc_obj *po = _GET_PO(filp);

		vcmd_klog(LOGLVL_FLOW, "VCMD wait owner %p done.\n", (void *)arg);

		tmp = wait_owner_done(vcmd_mgr, po, (void *)arg);
		if (tmp < 0) {
			vcmd_klog(LOGLVL_ERROR, "wait_cmdbuf_done failed, returned %li\n", tmp);
			return -EFAULT;
		}

		return tmp;
	}

	case HANTRO_VCMD_IOCH_RELEASE_CMDBUF: {
		u16 cmdbuf_id;
		struct proc_obj *po = _GET_PO(filp);

		__get_user(cmdbuf_id, (u16 __user *)arg);

		/*16 bits are cmdbuf_id*/
		vcmd_klog(LOGLVL_FLOW, "VCMD release CMDBUF %d\n", cmdbuf_id);

		release_cmdbuf(vcmd_mgr, po, cmdbuf_id);
		return 0;
		//break;
	}
	default:
		break;
	}
	return 0;
}

#if defined SUPPORT_MMU && defined SUPPORT_48PA_MMU
int _vcmd_memory_map(void *_vcmd_mgr, struct file *filp)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)_vcmd_mgr;
	struct kernel_addr_desc mmu_addr;

	if (vcmd_mgr->mmu_enable) {
#ifdef PCIE_EN
		mmu_addr.bus_address = vcmd_mgr->pcie_pool.pa - vcmd_mgr->pa_trans_offset;
		mmu_addr.size = vcmd_mgr->pcie_pool.size;
		if (MMUKernelMemNodeMap(vcmd_mgr->g_mmu, &mmu_addr, filp) != MMU_STATUS_OK)
			return -EINVAL;
#else
		mmu_addr.bus_address = vcmd_mgr->mem_vcmd.pa;
		mmu_addr.size = vcmd_mgr->mem_vcmd.size;
		if (MMUKernelMemNodeMap(vcmd_mgr->g_mmu, &mmu_addr, filp) != MMU_STATUS_OK)
			return -EINVAL;
		mmu_addr.bus_address = vcmd_mgr->mem_status.pa;
		mmu_addr.size = vcmd_mgr->mem_status.size;
		if (MMUKernelMemNodeMap(vcmd_mgr->g_mmu, &mmu_addr, filp) != MMU_STATUS_OK)
			return -EINVAL;
		mmu_addr.bus_address = vcmd_mgr->mem_regs.pa;
		mmu_addr.size = vcmd_mgr->mem_regs.size;
		if (MMUKernelMemNodeMap(vcmd_mgr->g_mmu, &mmu_addr, filp) != MMU_STATUS_OK)
			return -EINVAL;
#endif // PCIE_EN
	}
	return 0;
}
#endif // SUPPORT_MMU && SUPPORT_48PA_MMU

/**
 * @brief open hantro vcmd device.
 */
int hantrovcmd_open(struct inode *inode, struct file *filp)
{
	struct vcmd_priv_ctx *ctx = (struct vcmd_priv_ctx *)filp->private_data;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)ctx->vcmd_mgr;
	struct proc_obj *po;
#if defined CONFIG_XRING_VPU && defined CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	int result = 0;
#endif

#ifdef SUPPORT_DBGFS
	/* for debugfs */
	_dbgfs_init_ctx(vcmd_mgr, 1);
#endif
	po = create_process_object();
	if (!po) {
		vcmd_klog(LOGLVL_ERROR, "Create process object failed!\n");
		return -EINVAL;
	}
	po->filp = filp;
	po->module_type = vcmd_mgr->core_array[0].sub_module_type;
	ctx->po = (void *)po;
#if defined CONFIG_XRING_VPU && defined CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	result = xring_vdec_inc_ref(vcmd_mgr);
	if (result) {
		vcmd_klog(LOGLVL_ERROR, "xring_vdec_inc_ref failed!\n");
		return -EINVAL;
	}
#endif
#ifdef CONFIG_SLC_ENABLE
	slc_enable(DEC_PART_ID);
#endif
	vcmd_klog(LOGLVL_FLOW, "dev opened\n");
	vcmd_klog(LOGLVL_FLOW, "process obj %p for filp opened %p\n", (void *)po, (void *)filp);
	return 0;
}

/**
 * @brief release hantro vcmd device.
 */
int hantrovcmd_release(struct inode *inode, struct file *filp)
{
	struct vcmd_priv_ctx *ctx = (struct vcmd_priv_ctx *)filp->private_data;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)ctx->vcmd_mgr;
	struct proc_obj *po;
	int module_sem_ret = -1, ret = 0;

	u32 module_type;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	vcmd_klog(LOGLVL_FLOW, "%s process %p start release\n", __func__, (void *)filp);
	po = (struct proc_obj *)ctx->po;
	if (!po) {
		vcmd_klog(LOGLVL_ERROR, "%s: not find process obj!\n", __func__);
		return -1;
	}

	module_type = po->module_type;

#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (module_type >= MAX_VCMD_TYPE) {
		vcmd_klog(LOGLVL_WARNING, "module_type(%u) >= MAX_VCMD_TYPE(%u)\n", module_type, MAX_VCMD_TYPE);
		ret = -EINVAL;
		goto out;
	}
	if (!vcmd_mgr->module_mgr[module_type].sem.wait_list.prev
		&& !vcmd_mgr->module_mgr[module_type].sem.wait_list.next) {
		vcmd_klog(LOGLVL_ERROR, "semaphore has not been initialized\n");
		ret = -EINVAL;
		goto out;
	}
#endif // CONFIG_XRING_VPU

	module_sem_ret = down_killable(&vcmd_mgr->module_mgr[module_type].sem);
	if (module_sem_ret)
		goto out;

#ifdef CONFIG_XRING_VPU
	/* fuzz report */
out:
	if (drop_release_cmdbufs(vcmd_mgr, po, NULL) < 0)
		ret = -ERESTARTSYS;
#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	xring_vdec_dec_ref(vcmd_mgr);
#endif // CONFIG_XRING_VCMD_BUFFER_OPTIMIZE

#ifdef CONFIG_SLC_ENABLE
	mutex_lock(&vcmd_mgr->reg_buf_lock);
	if (atomic_read(&vcmd_mgr->ref_count) == 0)
		slc_bypass(DEC_PART_ID);
	mutex_unlock(&vcmd_mgr->reg_buf_lock);
#endif

#else
	drop_release_cmdbufs(vcmd_mgr, po, NULL);

out:
#endif // CONFIG_XRING_VPU

	vcmd_klog(LOGLVL_FLOW, "process obj %p for filp to be removed: %p\n",
			(void *)po, (void *)po->filp);
	free_process_object(ctx->po);
	ctx->po = NULL;
	vfree(ctx);
	if (module_sem_ret == 0)
		up(&vcmd_mgr->module_mgr[module_type].sem);
	if (ret >= 0)
		return 0;
	else
		return -ERESTARTSYS;
}

/**
 * @brief process abnormal interrupt
 */
static void process_abnormal_irq(vcmd_mgr_t *vcmd_mgr,
									struct hantrovcmd_dev *dev,
									struct cmdbuf_obj *obj)
{
	u32 intr_src;

	/* check vcmd interrupt source. */
	intr_src = vcmd_read_reg((const void *)dev->hwregs,
								VCMD_REGISTER_SW_EXT_INT_SRC_OFFSET);
	/* abnormal interrupts source from VCD */
	if (intr_src & dev->vcd_abn_irq_mask)
		process_vcd_abn_irq(vcmd_mgr, dev, obj);
#ifdef AXI2TO1_SUPPORT
	/* abnormal interrupt source from AXI2TO1 */
	if (intr_src & AXI2TO1_ABN_IRQ_MASK)
		process_axi2to1_abn_irq(vcmd_mgr, dev);
	/*TODO*/
	/* 1. set the IP core exceptions interrup type as abnormal
	 * 2. IP core checked the exceptoions, then need do process_subsystem_exceptions
	 */
#endif
}

/**
 * @brief mark cmdbuf obj as run_done with specified exe_status,
 * remove it from device work_list, and add it to owner po's job_done_list.
 */
static int isr_process_node(vcmd_mgr_t *vcmd_mgr,
								bi_list_node *node,
								u32 exe_status)
{
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)node->data;
	u32 *status_va;
#ifdef CONFIG_XRING_VPU
	struct hantrovcmd_dev *dev;
	int loglvl = LOGLVL_DEBUG;
	u32 *status_tmp;
	u64 ns, us;
	int i;

	if (obj->core_id > 0) {
		/* should not happen */
		vcmd_klog(LOGLVL_ERROR, "%s:obj->core_id(%d) > 0!\n",
			__func__, obj->core_id);
		return -EINVAL;
	}
	dev = &vcmd_mgr->dev_ctx[obj->core_id];
#else
	struct hantrovcmd_dev *dev = &vcmd_mgr->dev_ctx[obj->core_id];
#endif

	if (obj->cmdbuf_run_done == 0) {
		obj->cmdbuf_run_done = 1;
		obj->executing_status = exe_status;
		status_va = obj->status_va + dev->subsys_info->reg_off[SUB_MOD_MAIN] / 2 / 4 + 1;
		*status_va &= (~VCD_STATUS_SLICE_READY_INT);
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEBUG_VCMDBUF_CHECK)
		status_tmp = (u32 *)((u8 *)obj->status_va + (dev->subsys_info->reg_off[SUB_MOD_MAIN] / 2 + 0));
		if (*status_tmp == 0xA5A5A5A5
				&& atomic_read(&dev->print_error_reg)) {
			for (i = 0; i < 10; i++) {
				vcmd_klog(LOGLVL_ERROR, "cmdid[%d] status tmp[%d]: %x, exe_status: %d\n",
						obj->cmdbuf_id, i, status_tmp[i], exe_status);
			}
		}
#endif // CONFIG_XRING_VPU & CONFIG_XRING_DEBUG_VCMDBUF_CHECK
		dev_delink_job(dev, node);
#ifdef CONFIG_XRING_VPU
		spin_lock(dev->po_spinlock);
		proc_add_done_job(vcmd_mgr, obj);
		spin_unlock(dev->po_spinlock);

		/* Check the time taken from vcmd_irq_bottom_half */
		dev->bottom_half_end = ktime_get();
		ns = ktime_to_ns(ktime_sub(dev->bottom_half_end, dev->bottom_half_start));
		us = ns / NSEC_PER_USEC;
		if (us >= THRESHOLD_US)
			loglvl = LOGLVL_WARNING;
		vcmd_klog(loglvl, "vcmd[%d]: irq_bottom_half take (%llu)us, exe_status %d.\n",
			obj->cmdbuf_id, us, exe_status);
#else // CONFIG_XRING_VPU
		proc_add_done_job(vcmd_mgr, obj);
#endif // CONFIG_XRING_VPU
		if (obj->po && obj->po->in_wait)
			wake_up_interruptible_all(&obj->po->job_waitq);
#ifdef SUPPORT_DBGFS
		if (exe_status == CMDBUF_EXE_STATUS_OK) {
			_dbgfs_remove_cmdbuf(dev->dbgfs_info, obj->cmdbuf_id);
			_dbgfs_record_vcd_cycles(dev->dbgfs_info, obj->cmdbuf_id,
						obj->module_type, dev->hw_feature.vcarb_ver);
		}
#endif
		return 0;
	}
	vcmd_klog(LOGLVL_BRIEF, "%s cmdbuf[%d] is already done!!\n",
				__func__, obj->cmdbuf_id);
	return -1;
}

/**
 * @brief interrupt bottom half of vcmd driver, when a vcmd interrupt is reported,
 *   ISR will schedule the _irq_work, then the bottom half is excuted in a workqueue's
 *   worker thread.
 */
static void _vcmd_irq_bottom_half(struct work_struct *work)
{
	struct hantrovcmd_dev *dev = container_of(work, struct hantrovcmd_dev, _irq_work);
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	u32 irq_status;
	bi_list_node *curr_node, *node;
	struct cmdbuf_obj *curr_obj, *obj;
	u32 curr_id = 0;
	unsigned long flags;
	u32 m_type = dev->subsys_info->sub_module_type;
#ifdef CONFIG_XRING_VPU
	u64 ns, us;
	int loglvl = LOGLVL_DEBUG;
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
	/* Check the time taken from the top half to the bottom half */
	dev->bottom_half_start = ktime_get();
	ns = ktime_to_ns(ktime_sub(dev->bottom_half_start, dev->top_half_start));
	us = ns / NSEC_PER_USEC;
	if (us >= THRESHOLD_US)
		loglvl = LOGLVL_WARNING;
	vcmd_klog(loglvl, "vdec th->bh take (%llu)us.\n", us);
	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		return;
	}
#endif
	XRING_REGBUF_LOCK(vcmd_mgr);
	spin_lock_irqsave(dev->spinlock, flags);

	irq_status = dev->reg_mirror[VCMD_REGISTER_INT_STATUS_OFFSET / 4];
	dev->reg_mirror[VCMD_REGISTER_INT_STATUS_OFFSET / 4] = 0;

	if (!(irq_status & VCMD_IRQ_ABORT))
		dec_dev->wdt_trigger_count = 0;

	/* currently, abn_irq_schedule is just for slice abnormal irq */
	if (dev->abn_irq_schedule & ABN_IRQ_SCHEDULE_BUFFER_EMPTY) {
		dev->abn_irq_schedule &= (~ABN_IRQ_SCHEDULE_BUFFER_EMPTY);
		curr_node = vcmd_get_exec_node(dev, 0);
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_REGBUF_UNLOCK(vcmd_mgr);

		XRING_PM_UNLOCK(dec_dev);
		if (!curr_node) {
			vcmd_klog(LOGLVL_ERROR, "%s failed to get executing node!!\n",
					  __func__);
			return;
		}

		obj = (struct cmdbuf_obj *)curr_node->data;
		spin_lock_irqsave(&dev->abn_irq_lock, flags);
		obj->slice_run_done = 2;
		spin_unlock_irqrestore(&dev->abn_irq_lock, flags);
		proc_add_done_job(vcmd_mgr, obj);

		XRING_PM_LOCK(dec_dev);
		if (!XRING_POWER_IS_DESIRED(dec_dev)) {
			XRING_PM_UNLOCK(dec_dev);
			return;
		}
		XRING_REGBUF_LOCK(vcmd_mgr);
		spin_lock_irqsave(dev->spinlock, flags);
		if (vcmd_get_register_value((const void *)dev->hwregs,
									dev->reg_mirror,
									HWIF_VCMD_START_TRIGGER) == 0)
			wake_up_all(dev->abort_waitq);
	}
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_REGBUF_UNLOCK(vcmd_mgr);
	XRING_PM_UNLOCK(dec_dev);

	if (irq_status == 0)
		return;

	if (down_killable(&dev->work_sem)) {
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return;
	}

#ifdef SUPPORT_DBGFS
	_dbgfs_reset_exe_cmdbuf_num(dev->dbgfs_info);
	_dbgfs_record_cmdbuf_num(dev->dbgfs_info);
#endif

	node = dev->work_list.head;
	if (node == NULL) {
		//dev is not in use, should not run to here
		vcmd_klog(XRING_LOGLVL_WARNING, "received IRQ but core has nothing to do. irq_status=0x%x\n",
				irq_status);
		up(&dev->work_sem);
		return;
	}

	// get current node/obj/id
	XRING_PM_LOCK(dec_dev);
	if (!XRING_POWER_IS_DESIRED(dec_dev)) {
		XRING_PM_UNLOCK(dec_dev);
		up(&dev->work_sem);
		return;
	}
	XRING_REGBUF_LOCK(vcmd_mgr);
	spin_lock_irqsave(dev->spinlock, flags);
	curr_node = vcmd_get_exec_node(dev, irq_status);
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_REGBUF_UNLOCK(vcmd_mgr);
	XRING_PM_UNLOCK(dec_dev);
	if (!curr_node) {
		vcmd_klog(LOGLVL_ERROR, "%s failed to get executing node!!\n",
				  __func__);
		up(&dev->work_sem);
		return;
	}
	curr_obj = (struct cmdbuf_obj *)curr_node->data;
	curr_id = curr_obj->cmdbuf_id;

#ifdef VCMD_DEBUG_INTERNAL
	XRING_REGBUF_LOCK(vcmd_mgr);
	_dbg_log_dev_regs(dev, 0);
	XRING_REGBUF_UNLOCK(vcmd_mgr);
#endif

	if (curr_obj->core_id != dev->core_id) {
		vcmd_klog(LOGLVL_ERROR, "%s error cmdbuf_id, core_id[%d] is not dev id[%d] !!\n",
					  __func__, curr_id, dev->core_id);
		up(&dev->work_sem);
		return;
	}
	/* process nodes between head node and curr_node (exclusive):
	 * 1. mark run_done = 1 & executing status = OK,
	 * 2. remove from dev work list.
	 * 3. add to owner's job_done_list
	 */
	if (curr_obj->cmdbuf_run_done == 0) {
		node = dev->work_list.head;
		while (node && node != curr_node) {
			obj = (struct cmdbuf_obj *)node->data;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEBUG_VCMDBUF_CHECK)
			atomic_set(&dev->print_error_reg, 1);
#endif
			isr_process_node(vcmd_mgr, node, CMDBUF_EXE_STATUS_OK);
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEBUG_VCMDBUF_CHECK)
			atomic_set(&dev->print_error_reg, 0);
#endif
			node = node->next;
		}

		if (node == NULL) {
			vcmd_klog(LOGLVL_ERROR, "%s not find node[%d] in dev work_list!!\n",
						__func__, curr_obj->cmdbuf_id);
			up(&dev->work_sem);
			return;
		}
	} else {
		// only occurs when for error irq
		if (!(irq_status & VCMD_IRQ_ERR_MASK)) {
			vcmd_klog(LOGLVL_INFO, "%s normal irq trigger to already done cmdbuf[%d]\n",
						__func__, curr_obj->cmdbuf_id);
		}
	}

	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0  &&
		(irq_status & VCMD_IRQ_ARBITER_RESET)) {
		// vcmd arbiter reset err
		spin_lock_irqsave(dev->spinlock, flags);
		dev->arb_reset_irq = 1;
		spin_unlock_irqrestore(dev->spinlock, flags);
		up(&dev->work_sem);
		return;
	}

	if (dev->hw_feature.vcarb_ver &&
		(irq_status & VCMD_IRQ_ARBITER_ERR)) {
		vcmd_klog(LOGLVL_ERROR, "arbiter error, curr_id %d!\n", curr_id);
		// vcmd arbiter err when access vpu core regs but not own arbiter
		spin_lock_irqsave(dev->spinlock, flags);
		dev->arb_err_irq = 1;
		spin_unlock_irqrestore(dev->spinlock, flags);
		up(&dev->work_sem);
		return;
	}

	if (dev->hw_feature.has_cmdbuf_timeout &&
		irq_status & VCMD_IRQ_CMDBUF_TIMEOUT) {
		// cmdbuf execution timeout, need do subsystem reset process
		vcmd_klog(LOGLVL_ERROR, "cmdbuf timeout, curr_id %d!\n", curr_id);
		spin_lock_irqsave(dev->spinlock, flags);
		dev->state = VCMD_STATE_IDLE;
		dev->kthread_actions |= KT_ACT_CMDBUF_TIMEOUT;
		spin_unlock_irqrestore(dev->spinlock, flags);
		isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_CMDBUF_TIMEOUT);
		up(&dev->work_sem);
		_vcmd_kthread_wakeup(vcmd_mgr);
		return;
	}

	if (irq_status & VCMD_IRQ_LASTCMD_ERR) {
		vcmd_klog(LOGLVL_ERROR, "last cmderr occured, please config last cmd as JMP or END!\n");
		spin_lock_irqsave(dev->spinlock, flags);
		dev->state = VCMD_STATE_IDLE;
		// SW workaround: write bit7 to clear last cmderr(bit 8)
		if (dev->hw_feature.has_last_cmderr_bug)
			vcmd_write_reg((const void *)dev->hwregs, VCMD_REGISTER_INT_STATUS_OFFSET, 0x80);
		else
			vcmd_write_reg((const void *)dev->hwregs, VCMD_REGISTER_INT_STATUS_OFFSET, 0x100);
		spin_unlock_irqrestore(dev->spinlock, flags);
		isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_LAST_CMDERR);
		up(&dev->work_sem);
		if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
			vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
			return;
		}
		//reset dev and re-start from curr node
		XRING_PM_LOCK(dec_dev);
		vcmd_start2(dev, 1);
		XRING_PM_UNLOCK(dec_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
		return;
	}

#ifdef CONFIG_XRING_VPU
	if (dev->error_mask) {
		vcmd_klog(LOGLVL_WARNING, "dev->error_mask = 0x%x\n", dev->error_mask);
		dev->error_mask = 0;
	}
#endif

	//curr_node process
	if (irq_status & VCMD_IRQ_ABORT) {
		TRACE_VDEC_EVENT(FTRACEMASK_VCMD, hantrovcmd_isr_finish_abort, "[dec] finish frame(hw abort)", curr_id);
		vcmd_klog(LOGLVL_INFO, "irq abort, curr_id %d\n", curr_id);
		//abort error
		spin_lock_irqsave(dev->spinlock, flags);
		_vcmd_del_timer(dev, VCMD_TIMER_BUFFER_EMPTY);
#ifdef TIMEOUT_IRQ_TIMER
		/* if vcmd abort waited, del vcmd timeout timer */
		_vcmd_del_timer(dev, VCMD_TIMER_TIMEOUT);
#endif
#ifdef SUPPORT_WATCHDOG
		_vcmd_watchdog_stop(dev);
#endif

		dev->state = VCMD_STATE_IDLE;
		spin_unlock_irqrestore(dev->spinlock, flags);
		dev->aborted_cmdbuf_id = curr_id;

		if (dev->abort_mode == 0) {
			// curr node is done
			vcmd_klog(LOGLVL_INFO, "irq status is vcmd_irq_abort\n");
			isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_OK);
		} else {
			// curr node is aborted
			curr_obj->executing_status = CMDBUF_EXE_STATUS_ABORTED;
		}

		if (atomic_read(&curr_obj->need_restart)) {
			atomic_set(&curr_obj->need_restart, 0);
			XRING_PM_LOCK(dec_dev);
			spin_lock_irqsave(dev->spinlock, flags);
			vcmd_start(dev);
			spin_unlock_irqrestore(dev->spinlock, flags);
			XRING_PM_UNLOCK(dec_dev);
		}

		up(&dev->work_sem);

		//to notify owner which triggered the abort
#ifdef CONFIG_XRING_VPU
		wake_up_all(dev->abort_waitq);
#else
		wake_up_interruptible_all(dev->abort_waitq);
#endif
		return;
	}

	/* before v1.6.0: not report bus err interrupt, because it will trigger abort
	 *                and ensure vcmd is idle.
	 * v1.6.0 - : when bus err, it will abort vcmd but not report abort interrupt,
	 *            and waiting bus clean, report bus err to CPU.
	 */
	if (dev->hw_version_id >= HW_ID_1_6_0 && (irq_status & VCMD_IRQ_BUS_ERR)) {
		//bus error, don't need to reset where to record status?
		isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_BUSERR);

		XRING_PM_LOCK(dec_dev);
		spin_lock_irqsave(dev->spinlock, flags);
		dev->state = VCMD_STATE_IDLE;
		/* sw workaround for AXI last transaction occured bus err, but busif
		 * module clock is closed and caused bus err signal is gated.
		 */
		if (dev->hw_version_id <= HW_ID_1_6_1) {
			u32 reg16_val;

			reg16_val = vcmd_read_reg((const void *)dev->hwregs,
					VCMD_REGISTER_CONTROL_OFFSET);
			reg16_val |= (1 << 6);
			vcmd_write_reg((const void *)dev->hwregs,
					VCMD_REGISTER_CONTROL_OFFSET, reg16_val);
			reg16_val &= ~(1 << 6);
			vcmd_write_reg((const void *)dev->hwregs,
					VCMD_REGISTER_CONTROL_OFFSET, reg16_val);
		}

		/* will do futher process in kernel thread*/
		dev->kthread_actions |= KT_ACT_HW_BUS_ERR;
		//vcmd_start(dev);
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(dec_dev);
		up(&dev->work_sem);
		_vcmd_kthread_wakeup(vcmd_mgr);

		return;
	}

	if (irq_status & VCMD_IRQ_TIMEOUT) {
		vcmd_klog(LOGLVL_ERROR, "irq hw timeout, curr_id %d!\n", curr_id);
		TRACE_VDEC_EVENT(FTRACEMASK_VCMD, hantrovcmd_isr_timeout, "[dec] hw timeout", curr_id);
		//time out
#ifdef TIMEOUT_IRQ_TIMER
		if ((irq_status & VCMD_IRQ_END) == 0) {
			// start a timer to wait abort irq
			spin_lock_irqsave(dev->spinlock, flags);
			_vcmd_add_timer(dev, VCMD_TIMER_TIMEOUT);
			spin_unlock_irqrestore(dev->spinlock, flags);
		}
		up(&dev->work_sem);
#else //TIMEOUT_IRQ_TIMER
		up(&dev->work_sem);
		if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
			vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
			return;
		}
		//reset dev and re-start from curr node
		XRING_PM_LOCK(dec_dev);
		vcmd_start2(dev, 1);
		XRING_PM_UNLOCK(dec_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
#endif //TIMEOUT_IRQ_TIMER

		return;
	}
	if (irq_status & VCMD_IRQ_CMD_ERR) {
		vcmd_klog(LOGLVL_ERROR, "cmd error, curr_id %d!\n", curr_id);
		TRACE_VDEC_EVENT(FTRACEMASK_VCMD, hantrovcmd_isr_err, "[dec] finish frame(cmd error)", curr_id);
#ifdef TIMEOUT_IRQ_TIMER
		/* if vcmd cmderr waited, del vcmd timeout timer */
		spin_lock_irqsave(dev->spinlock, flags);
		_vcmd_del_timer(dev, VCMD_TIMER_TIMEOUT);
		spin_unlock_irqrestore(dev->spinlock, flags);
#endif

		isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_CMDERR);
		up(&dev->work_sem);

		if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
			vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
			return;
		}
		//command error, re-start from next node
		XRING_PM_LOCK(dec_dev);
		vcmd_start2(dev, 0);
		XRING_PM_UNLOCK(dec_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);

		return;
	}

#ifdef SUPPORT_DBGFS
	_dbgfs_update_index(dev->dbgfs_info);
#endif

#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEC_WFD_ENABLE)
	if (dec_dev->wfd_ops && dec_dev->wm->slice_outbuf[curr_id].xring_slice_mode) {
		xring_wfd_trace("finish frame(success): cmdbuf[%u]\n", curr_id);
		if (vdec_slice_test)
			dec_dev->wfd_ops->text_prt(dec_dev->wm, curr_id);
	}
#endif

	//JMP or END interrupt
	TRACE_VDEC_EVENT(FTRACEMASK_VCMD, hantrovcmd_isr_finish_success, "[dec] finish frame(success)", curr_id);
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEBUG_VCMDBUF_CHECK)
	atomic_set(&dev->print_error_reg, 1);
#endif

	isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_OK);

#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_DEBUG_VCMDBUF_CHECK)
	atomic_set(&dev->print_error_reg, 0);
#endif

	spin_lock_irqsave(dev->spinlock, flags);
	_vcmd_del_timer(dev, VCMD_TIMER_BUFFER_EMPTY);
	if (irq_status & VCMD_IRQ_END) {
#ifdef TIMEOUT_IRQ_TIMER
		/* if vcmd end waited, del vcmd timeout timer */
		_vcmd_del_timer(dev, VCMD_TIMER_TIMEOUT);
#endif
		spin_unlock_irqrestore(dev->spinlock, flags);
		up(&dev->work_sem);
		//end command interrupt, start next node
		if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
			vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
			return;
		}
		XRING_PM_LOCK(dec_dev);
		vcmd_start2(dev, 0);
		XRING_PM_UNLOCK(dec_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
	} else {
#ifdef SUPPORT_WATCHDOG
		if (dev->watchdog_state != WD_STATE_PAUSE)
			_vcmd_watchdog_feed(dev, WD_FEED_ACTIVE);
#endif
		spin_unlock_irqrestore(dev->spinlock, flags);
		up(&dev->work_sem);
	}
}

/**
 * @brief interrupt service routine of vcmd driver.
 */
#if (KERNEL_VERSION(2, 6, 18) > LINUX_VERSION_CODE)
static irqreturn_t hantrovcmd_isr(int irq, void *dev_id, struct pt_regs *regs)
#else
static irqreturn_t hantrovcmd_isr(int irq, void *dev_id)
#endif
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev_id;
	struct hantrovcmd_dev *dev = NULL;
	u32 irq_status = 0;
	unsigned long flags;
	bi_list_node *curr_node;
	struct cmdbuf_obj *curr_obj;

	u32 i;
	u8 *hwregs;
#ifdef CONFIG_XRING_VPU
	int ret;
#endif

	if (vcmd_mgr->vcmd_irq_enabled == 0) {
		/* all vcmd_irq==-1, there is no IRQ, use irq as dev id */
		if (irq < vcmd_mgr->subsys_num)
			dev = &vcmd_mgr->dev_ctx[irq];
	} else { /* there is assigned IRQ */
		for (i = 0; i < vcmd_mgr->subsys_num; i++) {
			if (vcmd_mgr->dev_ctx[i].subsys_info->irq == irq) {
				dev = &vcmd_mgr->dev_ctx[i];
				break;
			}
		}
	}

	if (dev == NULL)
		return IRQ_HANDLED;

	hwregs = dev->hwregs;

	spin_lock_irqsave(dev->spinlock, flags);

	if (dev->state == VCMD_STATE_POWER_OFF) {
		spin_unlock_irqrestore(dev->spinlock, flags);
		return IRQ_HANDLED;
	}
	irq_status = vcmd_read_reg((const void *)hwregs,
				   VCMD_REGISTER_INT_STATUS_OFFSET);

	if (dev->hw_version_id >= HW_ID_1_5_0 && irq_status == 0) {
		curr_node = vcmd_get_exec_node(dev, 0);
		if (!curr_node) {
			vcmd_klog(LOGLVL_ERROR, "%s failed to get executing node!!\n",
					  __func__);
			spin_unlock_irqrestore(dev->spinlock, flags);
			return IRQ_HANDLED;
		}
		curr_obj = (struct cmdbuf_obj *)curr_node->data;

		process_abnormal_irq(vcmd_mgr, dev, curr_obj);

		irq_status = vcmd_read_reg((const void *)dev->hwregs,
									VCMD_REGISTER_INT_STATUS_OFFSET);
		if (!irq_status) {
			if (dev->abn_irq_schedule) {
				spin_unlock_irqrestore(dev->spinlock, flags);
#ifdef CONFIG_XRING_VPU
				if (queue_work(dev->wq, &dev->_irq_work))
					dev->top_half_start = ktime_get();
#else
				schedule_work(&dev->_irq_work);
#endif
			} else {
				spin_unlock_irqrestore(dev->spinlock, flags);
			}
			return IRQ_HANDLED;
		}
	}

#ifdef VCMD_DEBUG_INTERNAL
	_dbg_log_dev_regs(dev, 1);
#endif

	if (irq_status == 0) {
		//no interrupt source from dev
		//vcmd_klog(LOGLVL_BRIEF, "%s warning, irq_status is zero!\n", __func__);
		spin_unlock_irqrestore(dev->spinlock, flags);
		return IRQ_HANDLED;
	}

#ifdef CONFIG_XRING_VPU
	if (irq_status & VCMD_IRQ_CMD_ERR ||
			irq_status & VCMD_IRQ_TIMEOUT ||
			irq_status & VCMD_IRQ_BUS_ERR ||
			irq_status & VCMD_IRQ_CMDBUF_TIMEOUT ||
			irq_status & VCMD_IRQ_LASTCMD_ERR)
		dev->error_mask |= irq_status;
#endif

	vcmd_write_reg((const void *)hwregs,
						VCMD_REGISTER_INT_STATUS_OFFSET, irq_status);
	dev->reg_mirror[VCMD_REGISTER_INT_STATUS_OFFSET / 4] = irq_status;
	/* when receive irq, stop watchdog to avoid slow bottom-half scheduling
	 * triggering the watchdog, then it will be feed at bottom-half.
	 */
	_vcmd_watchdog_stop(dev);

	spin_unlock_irqrestore(dev->spinlock, flags);

	vcmd_klog(LOGLVL_FLOW, "%s: received IRQ!\n",  __func__);
	vcmd_klog(LOGLVL_FLOW, "irq_status of core[%d] is: 0x%x\n", dev->core_id, irq_status);

	/* schedule work to workqueu */
#ifdef CONFIG_XRING_VPU
	ret = queue_work(dev->wq, &dev->_irq_work);
	if (ret)
		dev->top_half_start = ktime_get();
#else
	schedule_work(&dev->_irq_work);
#endif

	return IRQ_HANDLED;
}

/**
 * @brief suspend for vcmd driver power management
 */
int vcmd_pm_suspend(void *_vcmd_mgr)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)_vcmd_mgr;
	struct hantrovcmd_dev *dev;
	u32 aborted_id;
	int i, ret;
	unsigned long flags;
	struct cmdbuf_obj *obj;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];

		XRING_PM_LOCK(dec_dev);
		spin_lock_irqsave(dev->spinlock, flags);
		if (dev->state == VCMD_STATE_WORKING) {
			spin_unlock_irqrestore(dev->spinlock, flags);
			XRING_PM_UNLOCK(dec_dev);

			ret = vcmd_abort(dev, &aborted_id);

			XRING_PM_LOCK(dec_dev);
			spin_lock_irqsave(dev->spinlock, flags);
			if (ret == 1) {
				vcmd_klog(LOGLVL_WARNING,
					"%s: Currently it is slice decoding, vcmd abort failed!\n",
					__func__);
				_vcmd_del_timer(dev, VCMD_TIMER_BUFFER_EMPTY);
				if (CMDBUF_ID_CHECK(aborted_id) < 0) {
					spin_unlock_irqrestore(dev->spinlock, flags);
					XRING_PM_UNLOCK(dec_dev);
					return -1;
				}
				obj = &vcmd_mgr->objs[aborted_id];
				obj->executing_status = CMDBUF_EXE_STATUS_SLICE_DECODING_SUSPEND;
			} else {
#ifdef CONFIG_XRING_VPU
				if (dev->state != VCMD_STATE_IDLE &&
					dev->state != VCMD_STATE_POWER_OFF) {
#else
				if (dev->state != VCMD_STATE_IDLE) {
#endif
					vcmd_klog(LOGLVL_ERROR, "suspend failed for dev [%d]. dev->state %d, ret %d!\n",
							dev->core_id, dev->state, ret);
					spin_unlock_irqrestore(dev->spinlock, flags);
					XRING_PM_UNLOCK(dec_dev);
					return -EBUSY;
				}
			}
		}
#ifndef CONFIG_XRING_VPU
		dev->state = VCMD_STATE_POWER_OFF;
#endif
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(dec_dev);
	}
	return 0;
}

/**
 * @brief resume for vcmd driver power management
 */
int vcmd_pm_resume(void *_vcmd_mgr)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)_vcmd_mgr;
	struct hantrovcmd_dev *dev;
	int i;
	unsigned long flags;
	struct cmdbuf_obj *obj;
	u32 m_type;
#ifdef CONFIG_XRING_VPU
	struct xring_vdec_dev *dec_dev = NULL;

	if (!vcmd_mgr) {
		vcmd_klog(LOGLVL_ERROR, "invalid vcmd_mgr:%p\n", vcmd_mgr);
		return -EINVAL;
	}

	dec_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid dec_dev:%p\n", dec_dev);
		return -EINVAL;
	}
#endif

#ifdef SUPPORT_MMU
	u8 *mmu_hwregs[MAX_SUBSYS_NUM][2];

	for (i = 0; i < MAX_SUBSYS_NUM; i++) {
		mmu_hwregs[i][0] = vcmd_mgr->core_array[i].hwregs[SUB_MOD_MMU];
		mmu_hwregs[i][1] = vcmd_mgr->core_array[i].hwregs[SUB_MOD_MMU_WR];
	}
	MMUSetup(vcmd_mgr->g_mmu);
#endif

#ifndef CONFIG_XRING_VPU
#ifdef SUPPORT_AXIFE
	for (i = 0; i < vcmd_mgr->subsys_num; i++)
		AXIFEEnable(vcmd_mgr->core_array[i].hwregs[SUB_MOD_AXIFE]);
#endif // SUPPORT_AXIFE
	vcmd_reset_asic(vcmd_mgr);
#endif // NOT CONFIG_XRING_VPU

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
#ifdef CONFIG_XRING_VPU
		vcmd_klog(LOGLVL_INFO, "dev state %d, level-0 power_count [%d], aborted_cmdbuf_id %d.\n",
					dev->state, atomic_read(&dec_dev->pm->power[PD_LEVEL_0].power_count),
					dev->aborted_cmdbuf_id);
#endif
		if (CMDBUF_ID_CHECK(dev->aborted_cmdbuf_id) < 0)
			return -1;
		obj = &vcmd_mgr->objs[dev->aborted_cmdbuf_id];
		m_type = dev->subsys_info->sub_module_type;
		if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
			vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
			return -EINTR;
		}
		XRING_PM_LOCK(dec_dev);
		spin_lock_irqsave(dev->spinlock, flags);
#ifdef CONFIG_XRING_VPU
		if (dev->state == VCMD_STATE_POWER_ON &&
			obj->executing_status != CMDBUF_EXE_STATUS_SLICE_DECODING_SUSPEND) {
#else
		if (dev->state == VCMD_STATE_POWER_OFF &&
			obj->executing_status != CMDBUF_EXE_STATUS_SLICE_DECODING_SUSPEND) {
			dev->state = VCMD_STATE_POWER_ON;
#endif
			vcmd_start(dev);
		}
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(dec_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
	}
	return 0;
}

/**
 * @brief check whether the mmap in vcmd memory pools region
 * @param unsigned long start: the start address of mmap
 * @param unsigned long end: (end - start) is the size of mmap
 * @return int: 0 - in vcmd buffer pool region, other - not in
 */
#define IN_MEM_RANGE(mem, s, e) ((s) >= (mem).pa && \
								 (e) <= ((mem).pa + (mem).size))
int in_vcmd_memory_region(void *_vcmd_mgr, unsigned long start, unsigned long end)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)_vcmd_mgr;
	int matched = 0;

	matched |= IN_MEM_RANGE(vcmd_mgr->mem_status, start, end);
	matched |= IN_MEM_RANGE(vcmd_mgr->mem_vcmd, start, end);
	matched |= IN_MEM_RANGE(vcmd_mgr->mem_regs, start, end);

	if (matched == 0)
		return -1;

	return 0;
}

#ifdef CONFIG_XRING_VPU
bool xring_vdec_runtime_context_idled(vcmd_mgr_t *vcmd_mgr)
{
	int i;
	bool is_empty = true;
	unsigned long flags;
	struct hantrovcmd_dev *dev;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		spin_lock_irqsave(dev->spinlock, flags);
		if (dev_wait_job_num(dev)) {
			is_empty = false;
			spin_unlock_irqrestore(dev->spinlock, flags);
			break;
		}
		spin_unlock_irqrestore(dev->spinlock, flags);
	}
	return is_empty;
}

#ifdef CONFIG_XRING_VCMD_USE_DMA_MEM
static int xring_vcmd_alloc_dma_mem(vcmd_mgr_t *vcmd_mgr)
{
	phys_addr_t phys_addr = 0;
	dma_addr_t dma_addr = 0;
	u32 *cpu_addr = NULL;

	cpu_addr = dma_alloc_attrs(
			vcmd_mgr->dev, VCMDBUF_TOTAL_SIZE,
			&phys_addr, GFP_KERNEL, DMA_ATTR_FORCE_CONTIGUOUS);
	if (!cpu_addr || !phys_addr) {
		vcmd_klog(LOGLVL_ERROR, "dma_alloc_coherent memory failed\n");
		return -ENOMEM;
	}

	 vcmd_klog(LOGLVL_INFO, "vdec alloc success, cpu_addr = 0x%llx, phys_addr = 0x%llx, size 0x%x\n",
		(unsigned long long)cpu_addr, (unsigned long long)phys_addr, VCMDBUF_TOTAL_SIZE);

#ifdef CONFIG_XRING_BYPASS_SMMU
	dma_addr = phys_addr;
#else
	dma_addr = dma_map_single_attrs(vcmd_mgr->dev,
				phys_to_virt(phys_addr), VCMDBUF_TOTAL_SIZE,
				DMA_BIDIRECTIONAL, DMA_ATTR_SKIP_CPU_SYNC);
#endif
	if (!dma_addr) {
		vcmd_klog(LOGLVL_ERROR, "no dma_addr, map failed, size= %d", VCMDBUF_TOTAL_SIZE);
		goto fail_map_pg;
	}

	 vcmd_klog(LOGLVL_INFO, "vdec map success dma_addr = 0x%llx, size 0x%x\n",
			(unsigned long long)dma_addr, VCMDBUF_TOTAL_SIZE);

	/* command buffer */
	vcmd_mgr->mem_vcmd.size = CMDBUF_POOL_TOTAL_SIZE;
	vcmd_mgr->mem_vcmd.va = cpu_addr;
	vcmd_mgr->mem_vcmd.pa = dma_addr;
	vcmd_mgr->mem_vcmd.mmap_pa = phys_addr;

	 vcmd_klog(LOGLVL_INFO, "Init: vcmd_mgr->mem_vcmd.iova=0x%llx.\n",
		(unsigned long long)vcmd_mgr->mem_vcmd.pa);
	 vcmd_klog(LOGLVL_INFO, "Init: vcmd_mgr->mem_vcmd.va=0x%llx.\n",
		(unsigned long long)vcmd_mgr->mem_vcmd.va);

	/* status buffer */
	vcmd_mgr->mem_status.size = CMDBUF_POOL_TOTAL_SIZE;
	vcmd_mgr->mem_status.va = cpu_addr +
			CMDBUF_POOL_TOTAL_SIZE / 4;
	vcmd_mgr->mem_status.pa = dma_addr +
			CMDBUF_POOL_TOTAL_SIZE;
	vcmd_mgr->mem_status.mmap_pa = phys_addr +
			CMDBUF_POOL_TOTAL_SIZE;

	 vcmd_klog(LOGLVL_INFO, "Init: vcmd_mgr->mem_status.iova=0x%llx.\n",
		(unsigned long long)vcmd_mgr->mem_status.pa);
	 vcmd_klog(LOGLVL_INFO, "Init: vcmd_mgr->mem_status.va=0x%llx.\n",
		(unsigned long long)vcmd_mgr->mem_status.va);

	/* register buffer */
	vcmd_mgr->mem_regs.size = CMDBUF_VCMD_REGISTER_TOTAL_SIZE;
	vcmd_mgr->mem_regs.va = cpu_addr +
			(2 * CMDBUF_POOL_TOTAL_SIZE) / 4;
	vcmd_mgr->mem_regs.pa = dma_addr +
			2 * CMDBUF_POOL_TOTAL_SIZE;
	vcmd_mgr->mem_regs.mmap_pa = phys_addr +
			2 * CMDBUF_POOL_TOTAL_SIZE;

	 vcmd_klog(LOGLVL_INFO, "Init: vcmd_mgr->mem_regs.iova=0x%llx.\n",
		(unsigned long long)vcmd_mgr->mem_regs.pa);
	 vcmd_klog(LOGLVL_INFO, "Init: vcmd_mgr->mem_regs.va=0x%llx.\n",
		(unsigned long long)vcmd_mgr->mem_regs.va);

	return 0;
fail_map_pg:
	dma_free_attrs(vcmd_mgr->dev, VCMDBUF_TOTAL_SIZE,
			cpu_addr, phys_addr, DMA_ATTR_FORCE_CONTIGUOUS);
	return -ENOMEM;
}

static void xring_vcmd_free_dma_mem(vcmd_mgr_t *vcmd_mgr)
{
	dma_unmap_single_attrs(vcmd_mgr->dev,
			(dma_addr_t)vcmd_mgr->mem_vcmd.pa, VCMDBUF_TOTAL_SIZE,
			DMA_BIDIRECTIONAL, DMA_ATTR_SKIP_CPU_SYNC);

	if (vcmd_mgr->mem_vcmd.va) {
		dma_free_attrs(
			vcmd_mgr->dev, VCMDBUF_TOTAL_SIZE,
			vcmd_mgr->mem_vcmd.va,
			(dma_addr_t)vcmd_mgr->mem_vcmd.mmap_pa,
			DMA_ATTR_FORCE_CONTIGUOUS);
		vcmd_mgr->mem_vcmd.va = NULL;
	}
}
#endif // CONFIG_XRING_VCMD_USE_DMA_MEM

#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
static void xring_vdec_read_registers(vcmd_mgr_t *vcmd_mgr)
{
	void __iomem *base;
	u32 reg_off;

	base = (void __iomem *)vcmd_mgr->core_array[0].hwregs[SUB_MOD_MAIN];
	reg_off = vcmd_mgr->core_array[0].reg_off[SUB_MOD_MAIN];

	vcmd_mgr->vcmd_reg_buf[VCD_ASIC_ID + reg_off / 4] = readl(base + VCD_ASIC_ID * 4);
	vcmd_mgr->vcmd_reg_buf[VCD_BUILD_ID + reg_off / 4] = readl(base + VCD_BUILD_ID * 4);

	vcmd_klog(LOGLVL_INFO, "vdec asic_id: %#x", vcmd_mgr->vcmd_reg_buf[reg_off / 4 + VCD_ASIC_ID]);
	vcmd_klog(LOGLVL_INFO, "vdec build_id: %#x", vcmd_mgr->vcmd_reg_buf[reg_off / 4 + VCD_BUILD_ID]);
}

static int xring_vdec_set_ref(vcmd_mgr_t *vcmd_mgr)
{
	atomic_set(&vcmd_mgr->ref_count, 0);
	vcmd_mgr->vcmd_reg_buf = vmalloc(CMDBUF_VCMD_REGISTER_TOTAL_SIZE);
	if (!vcmd_mgr->vcmd_reg_buf)
		return -ENOMEM;
	memset(vcmd_mgr->vcmd_reg_buf, 0, CMDBUF_VCMD_REGISTER_TOTAL_SIZE);
	return 0;
}

static int xring_vdec_inc_ref(vcmd_mgr_t *vcmd_mgr)
{
	struct hantrovcmd_dev *dev;
	int i;

	mutex_lock(&vcmd_mgr->reg_buf_lock);

	if (atomic_read(&vcmd_mgr->ref_count)) {
		atomic_inc(&vcmd_mgr->ref_count);
		mutex_unlock(&vcmd_mgr->reg_buf_lock);
		return 0;
	}
#ifdef CONFIG_XRING_VCMD_USE_DMA_MEM
	if (xring_vcmd_alloc_dma_mem(vcmd_mgr)) {
		mutex_unlock(&vcmd_mgr->reg_buf_lock);
		return -ENOMEM;
	}
#endif

	atomic_inc(&vcmd_mgr->ref_count);
	vcmd_init_objs(vcmd_mgr);

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		dev->reg_mem_ba = vcmd_mgr->mem_regs.pa +
						i * SLOT_SIZE_REGBUF - vcmd_mgr->pa_trans_offset;
		dev->mmu_reg_mem_ba = vcmd_mgr->mem_regs.mmu_ba +
							i * SLOT_SIZE_REGBUF;
		dev->reg_mem_va = vcmd_mgr->mem_regs.va + i * SLOT_SIZE_REGBUF / 4;
	}
	memcpy(vcmd_mgr->mem_regs.va, vcmd_mgr->vcmd_reg_buf, CMDBUF_VCMD_REGISTER_TOTAL_SIZE);
	mutex_unlock(&vcmd_mgr->reg_buf_lock);

	vcmd_klog(LOGLVL_DEBUG, "vdec first alloc cmdbuf\n");
	return 0;
}

static int xring_vdec_dec_ref(vcmd_mgr_t *vcmd_mgr)
{
	struct hantrovcmd_dev *dev;
	int i;

	mutex_lock(&vcmd_mgr->reg_buf_lock);
	if (atomic_read(&vcmd_mgr->ref_count)) {
		atomic_dec(&vcmd_mgr->ref_count);
		vcmd_klog(LOGLVL_DEBUG, "vdec ref_count has %d\n",
				atomic_read(&vcmd_mgr->ref_count));
	} else
		vcmd_klog(LOGLVL_WARNING, "vdec ref_count is %d.\n",
				atomic_read(&vcmd_mgr->ref_count));

	if (!atomic_read(&vcmd_mgr->ref_count)) {
#ifdef CONFIG_XRING_VCMD_USE_DMA_MEM
		xring_vcmd_free_dma_mem(vcmd_mgr);
#endif
		for (i = 0; i < vcmd_mgr->subsys_num; i++) {
			dev = &vcmd_mgr->dev_ctx[i];
			dev->reg_mem_ba = 0;
			dev->mmu_reg_mem_ba = 0;
			dev->reg_mem_va = NULL;
		}

		if (dev->state == VCMD_STATE_WORKING)
			vcmd_klog(LOGLVL_ERROR, "release vdec vcmd buffer when state is working\n");

		vcmd_klog(LOGLVL_DEBUG, "vdec ref_count is zero\n");
	}

	mutex_unlock(&vcmd_mgr->reg_buf_lock);

	return 0;
}
#endif // CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
#endif // CONFIG_XRING_VPU

