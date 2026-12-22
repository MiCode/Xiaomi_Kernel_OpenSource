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
 ********************************************************************************
 */

#include <linux/kernel.h>
#include <linux/module.h>
/* needed for __init,__exit directives */
#include <linux/init.h>
/* needed for remap_page_range
 *   SetPageReserved
 *   ClearPageReserved
 */
#include <linux/mm.h>
/* obviously, for kmalloc */
#include <linux/slab.h>
/* for struct file_operations, register_chrdev() */
#include <linux/fs.h>
/* standard error codes */
#include <linux/errno.h>

#include <linux/version.h>
#include <linux/ioctl.h>
#include <linux/kernel.h>
#include <linux/module.h>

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
#else
#if (KERNEL_VERSION(5, 10, 0) > LINUX_VERSION_CODE)
#include <linux/dma-contiguous.h>
#else
#include <linux/dma-map-ops.h>
#endif
#include <linux/mod_devicetable.h>
#include <linux/dma-buf.h>
#endif
#include <linux/uaccess.h>
#include <linux/ioport.h>

#include <asm/irq.h>

#include <linux/vmalloc.h>
#include <linux/timer.h>
#include <linux/delay.h>
#include <linux/kthread.h>
#include <linux/workqueue.h>

#ifdef DTB_SUPPORT
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#endif

/* our own stuff */
#include <linux/platform_device.h>
#include "vcmdswhwregisters.h"
#include "bidirect_list.h"
#include <dt-bindings/xring/platform-specific/vpu/venc/vcx_driver.h>
#include "vcx_vcmd_priv.h"
#include "vcx_abnormal_irq.h"
#include "vcx_vcmd_cfg.h"
#ifndef CONFIG_XRING_VPU
#include "vcx_device.h"
#endif
#ifdef SUPPORT_DBGFS
#include "vcx_vcmd_dbgfs.h"
#endif
#ifdef AXI2TO1_SUPPORT
#include "vcx_axi2to1.h"
#endif

/* xring head file */
#include "xring/xring_venc_dev.h"
#include "xring/xring_venc_dbgfs.h"
#define CREATE_TRACE_POINTS
#include "xring/xring_venc_trace.h"
#undef CREATE_TRACE_POINTS
#include "plat/include/xring_venc_platform_wrapper.h"

#ifdef CONFIG_SLC_ENABLE
#include "xring_memmap.h"
#include "soc/xring/xring_slc_helper.h"
#endif
/****************************************************************
 * Macro definitions
 ***************************************************************/
#ifndef CONFIG_XRING_VPU
/* Xring does not need to define this macro */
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
 * Macros related to DTB support
 *---------------------------------------------------------------
 *//**
 * Add function get_of_property() to get data from DTB,
 * it's added to match Qemu implementition
 * (node & irq string are hard-coded in Qemu model).
 */
#ifdef DTB_SUPPORT
#define VCX_DTB_NODE_NAME "vpu,vcx"
#define VCX_DTB_IRQ_NAME  "vcx_irq"
#define VCMD_DTB_NODE_NAME "vpu,vcx_vcmd"
#define VCMD_DTB_IRQ_NAME  "vcx_vcmd_irq"
#define DEC400_DTB_NODE_NAME "vpu,vcx_dec400"

#define IM_DTB_NODE_NAME "vpu,im"
#define IM_DTB_IRQ_NAME  "im_irq"
#define IM_VCMD_DTB_NODE_NAME "vpu,im_vcmd"
#define IM_VCMD_DTB_IRQ_NAME  "im_vcmd_irq"
#endif

#ifdef CONFIG_XRING_VIDEO_VPU_O3
#define CMDBUF_POOL_TOTAL_SIZE    PAGE_ALIGN(1 * 1024 * 1024 - 8 * 1024)
#else
#define CMDBUF_POOL_TOTAL_SIZE    (1 * 1024 * 1024 - 8 * 1024)
#endif

#define CMDBUF_VCMD_REGISTER_TOTAL_SIZE   (16 * 1024)

/*---------------------------------------------------------------
 * Macros related to dev/process workload management
 *---------------------------------------------------------------
 */
#define VCMD_WORKLOAD_UNIT   (8192L * 4096L)
#define VCMD_INTR_INTERVAL   (VCMD_WORKLOAD_UNIT * 1)
#define PROCESS_MAX_WORKLOAD (VCMD_WORKLOAD_UNIT * 32)

#ifdef CONFIG_XRING_VPU
#define THRESHOLD_US                (100000ULL)
#define VCMD_ABORT_THRESHOLD_US     (500000ULL)
#define MAX_CMDBUF_SIZE             (127UL)

/* Information that matches dts configuration */
#define REG_IOMEM_NAME   "vpu_enc0"
#define IRQ_GET_NAME     "venc_irq"
#endif // CONFIG_XRING_VPU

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
static void vcmd_start2(struct hantrovcmd_dev *dev, u32 reset);
#ifdef SUPPORT_TIMER_POLLING_ISR
static void vcmd_polling_isr(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev);
#endif

#ifdef CONFIG_XRING_VPU
#define XRING_SIGNAL_DEBUGGER 35

static int xring_check_vcmdbuf_in_worklist(struct cmdbuf_obj *obj,
				vcmd_mgr_t *vcmd_mgr);
static u32 dev_wait_job_num(struct hantrovcmd_dev *dev);

#ifdef CONFIG_XRING_VCMD_USE_DMA_MEM
static int xring_vcmd_alloc_dma_mem(vcmd_mgr_t *vcmd_mgr);
static void xring_vcmd_free_dma_mem(vcmd_mgr_t *vcmd_mgr);
#endif // CONFIG_XRING_VCMD_USE_DMA_MEM

#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
static int xring_venc_set_ref(vcmd_mgr_t *vcmd_mgr);
static int xring_venc_inc_ref(vcmd_mgr_t *vcmd_mgr);
static int xring_venc_dec_ref(vcmd_mgr_t *vcmd_mgr);
#endif // CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
#endif // CONFIG_XRING_VPU

static int _vcmd_add_timer(struct hantrovcmd_dev *dev, enum vcmd_timer_id id);
static void _vcmd_del_timer(struct hantrovcmd_dev *dev, enum vcmd_timer_id id);
static void _vcmd_mod_timer(struct hantrovcmd_dev *dev, enum vcmd_timer_id id);

#ifdef CONFIG_XRING_VPU
/**
 * @brief abort vce when needed
 */
static int abort_vce(u8 *reg_base)
{
	u32 status;

	status = (u32)ioread32((void __iomem *)(reg_base + 0x14));
	if (status & 0x1) {
		//Stop VCE by setting reg5 bit0 to 0.
		status &= (~0x01);
		iowrite32(status, (void __iomem *)(reg_base + 0x14));
		return 1;
	}
	return 0;
}
#endif

/****************************************************************
 * watchdog and debug functions
 ***************************************************************/
#ifdef SUPPORT_WATCHDOG
#ifdef CONFIG_XRING_VPU
/**
 * @brief stop vce when watchdog triggered
 */
static int watchdog_stop_vce(u8 *reg_base)
{
	u32 loop_count = 20;
	u32 irq;

	if (abort_vce(reg_base)) {
		// wait vce core disable.
		do {
			if (((u32)ioread32((void __iomem *)(reg_base + 0x14)) & 0x1) == 0) {
				/* clear reg1 by writing 1 */
				irq = (u32)ioread32((void __iomem *)(reg_base + 0x4));
				iowrite32(irq, (void __iomem *)(reg_base + 0x4));
				return 0;
			}
			mdelay(10); // wait 10ms
		} while (loop_count--);
		venc_klog(LOGLVL_ERROR, "hantroenc: too long before vce core disable\n");
		return -1;
	}
	return 0;
}
#endif
/**
 * @brief hook function for system-driver to do further process
 *  for triggered watchdog.
 */
static void hook_vcmd_watchdog(struct hantrovcmd_dev *dev, int succeed)
{
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = NULL;
	u8 report_mdr = 0;
	u32 modid = 0;

	if (!dev || !dev->handler) {
		vcmd_klog(LOGLVL_ERROR, "dev or dev->handler is NULL! dev=%p\n", dev);
		return;
	}

	vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}

	if (succeed) {
		vcmd_klog(LOGLVL_WARNING, "axife flush and vcmd Abort succeed, wdt_trigger_count %d!\n",
			enc_dev->wdt_trigger_count);
		/*
		 * The watchdog process exceeds the maximum number of consecutive
		 * successful processes and requires a subsystem reset
		 */
		if (enc_dev->wdt_trigger_count >= VENC_MAX_WDT_COUNT) {
			enc_dev->wdt_trigger_count = 0;
			report_mdr = 1;
		} else {
			enc_dev->wdt_trigger_count++;
			report_mdr = 0;
		}
	} else {
		vcmd_klog(LOGLVL_ERROR, "axife flush or vcmd abort failed, need to re-power subsys!\n");
		dump_brief_regs(dev);
		enc_dev->wdt_trigger_count = 0;
		report_mdr = 1;
	}

	// need to do sub-system reset
#ifdef CONFIG_XRING_ENC_MDR_ENABLE
	modid = MODID_VPU_ENC_WDT_EXCEPTION;
#endif
	xring_hook_subsys_reset(enc_dev, modid, report_mdr);
	vcmd_klog(LOGLVL_WARNING, "dev state %d, report_mdr %d\n", dev->state, report_mdr);
#else
	if (succeed) {
		vcmd_klog(LOGLVL_ERROR, "axife flush succeed!!\n");
	} else {
		/*TODO*/
		vcmd_klog(LOGLVL_ERROR, "axife flush failed, need to re-power sub-system!\n");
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

	vcmd_klog(LOGLVL_ERROR, "%s, can't go to IDLE!\n", __func__);

	return -1;
}

/**
 * @brief stop vcmd when watchdog triggered
 */
static int watchdog_stop_vcmd(struct hantrovcmd_dev *dev)
{
	u32 state;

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
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;
	struct cmdbuf_obj *obj;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}

	vcmd_klog(LOGLVL_WARNING, "trigger watchdog, stop vcmd, wait job num = %u, sw cmdbuf rdy num = %u\n",
				dev_wait_job_num(dev), dev->sw_cmdbuf_rdy_num);

	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return;
	}

	XRING_PM_LOCK(enc_dev);
	dump_brief_regs(dev);
	XRING_PM_UNLOCK(enc_dev);
#else

	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return;
	}
#endif

	if (dev->hw_feature.vcarb_ver <= VCARB_VERSION_2_0) {
		XRING_PM_LOCK(enc_dev);
		if (!XRING_POWER_IS_DESIRED(enc_dev) || XRING_POWER_IS_SUSPENDING(enc_dev)) {
			XRING_PM_UNLOCK(enc_dev);
			up(&vcmd_mgr->module_mgr[m_type].sem);
			return;
		}
		spin_lock_irqsave(dev->spinlock, flags);
		ret = watchdog_stop_vcmd(dev);
		watchdog_stop_vce(subsys->hwregs[SUB_MOD_MAIN]);
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(enc_dev);
	}

#ifdef CONFIG_XRING_VPU
	if (!wait_event_timeout(*dev->abort_waitq,
				(dev->state == VCMD_STATE_IDLE) ||
				(dev->state == VCMD_STATE_POWER_OFF),
				msecs_to_jiffies(2000))) {
		vcmd_klog(LOGLVL_ERROR, "[enc] abort_waitq timeout.\n");
	}
	spin_lock_irqsave(dev->spinlock, flags);
	if (dev->state == VCMD_STATE_WORKING)
		dev->state = VCMD_STATE_IDLE;
	spin_unlock_irqrestore(dev->spinlock, flags);
#endif

	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0) {
		mdelay(10); // wait 10ms
		/* if not own arbiter, it will receive arberr interrupt */
		if (dev->arb_err_irq) {
			dev->arb_err_irq = 0;
			up(&vcmd_mgr->module_mgr[m_type].sem);
			return;
		}
		XRING_PM_LOCK(enc_dev);
		if (!XRING_POWER_IS_DESIRED(enc_dev) || XRING_POWER_IS_SUSPENDING(enc_dev)) {
			XRING_PM_UNLOCK(enc_dev);
			up(&vcmd_mgr->module_mgr[m_type].sem);
			return;
		}
		spin_lock_irqsave(dev->spinlock, flags);
		ret = watchdog_wait_vcmd_aborted(dev);
		if (ret == 0)
			watchdog_reset_vcmd_arbiter(dev);
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(enc_dev);
	} else if (dev->hw_feature.vcarb_ver == VCARB_VERSION_3_0) {
		XRING_PM_LOCK(enc_dev);
		vcmd_start2(dev, 0);
		XRING_PM_UNLOCK(enc_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
		return;
	}
	if (ret < 0)
		succeed = 0;

	XRING_PM_LOCK(enc_dev);
	if (!XRING_POWER_IS_DESIRED(enc_dev) || XRING_POWER_IS_SUSPENDING(enc_dev)) {
		XRING_PM_UNLOCK(enc_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
		return;
	}

#ifdef SUPPORT_AXIFE
	spin_lock_irqsave(dev->spinlock, flags);
	if (succeed)
		succeed = (AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE0]) != -1);
	if (succeed && subsys->reg_off[SUB_MOD_AXIFE1] != 0xffff)
		succeed = (AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE1]) != -1);
	spin_unlock_irqrestore(dev->spinlock, flags);
#else
	succeed = 0;
#endif
	hook_vcmd_watchdog(dev, succeed);

	if (CMDBUF_ID_CHECK(dev->aborted_cmdbuf_id) < 0) {
		vcmd_klog(LOGLVL_ERROR, "%s aborted cmdbuf id error\n", __func__);
	} else {
		struct cmdbuf_obj *obj = &vcmd_mgr->objs[dev->aborted_cmdbuf_id];

		vcmd_klog(LOGLVL_WARNING, "the current obj workload is %u\n",
				obj->workload);
	}

	mdelay(10); // wait 10ms
	vcmd_klog(LOGLVL_WARNING, "dev state %d\n", dev->state);
	spin_lock_irqsave(dev->spinlock, flags);
	if (dev->abort_mode == 1)
		dev->abort_mode = 0;
	if (dev->state != VCMD_STATE_WORKING)
		vcmd_start(dev);
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_PM_UNLOCK(enc_dev);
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
	int ret = -1;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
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
		XRING_PM_LOCK(enc_dev);
		vcmd_start2(dev, 0);
		XRING_PM_UNLOCK(enc_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
		return;
	}
	XRING_PM_LOCK(enc_dev);
	if (!XRING_POWER_IS_DESIRED(enc_dev)) {
		XRING_PM_UNLOCK(enc_dev);
		return;
	}
	spin_lock_irqsave(dev->spinlock, flags);
	abort_vce(subsys->hwregs[SUB_MOD_MAIN]);
#ifdef SUPPORT_AXIFE
	ret = AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE0]);
	if (ret == 0 && subsys->reg_off[SUB_MOD_AXIFE1] != 0xffff)
		ret = AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE1]);
#else
	vcmd_klog(LOGLVL_ERROR, "%s: cannot flush AXI bus!\n", __func__);
#endif
	spin_unlock_irqrestore(dev->spinlock, flags);

	if (ret < 0)
		vcmd_klog(LOGLVL_ERROR, "%s: AXIFE flush failed!", __func__);

	xring_hook_subsys_reset(enc_dev, 0, 0);
	XRING_PM_UNLOCK(enc_dev);
	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return;
	}
	XRING_PM_LOCK(enc_dev);
	vcmd_start2(dev, 0);
	XRING_PM_UNLOCK(enc_dev);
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
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
	vcmd_klog(LOGLVL_WARNING, "%s process.\n", __func__);
#endif
	XRING_PM_LOCK(enc_dev);
	if (!XRING_POWER_IS_DESIRED(enc_dev)) {
		XRING_PM_UNLOCK(enc_dev);
		return -EBUSY;
	}

	spin_lock_irqsave(dev->spinlock, flags);
#ifdef SUPPORT_AXIFE
	ret = AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE0]);
	if (ret == 0 && subsys->reg_off[SUB_MOD_AXIFE1] != 0xffff)
		ret = AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE1]);
#elif defined(AXI2TO1_SUPPORT)
	ret = AXI2TO1_flush(subsys->hwregs[SUB_MOD_AXI2TO1]);
#else
	vcmd_klog(LOGLVL_ERROR, "%s: cannot flush AXI bus!\n", __func__);
#endif
	spin_unlock_irqrestore(dev->spinlock, flags);

	if (ret < 0)
		vcmd_klog(LOGLVL_ERROR, "%s: AXIFE flush failed!", __func__);
#ifdef CONFIG_XRING_PM_RESET_AXIFE
	xring_hook_subsys_reset(enc_dev, 0, 0);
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
	XRING_PM_UNLOCK(enc_dev);
	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return -EINTR;
	}
	XRING_PM_LOCK(enc_dev);
	vcmd_start2(dev, 0);
	XRING_PM_UNLOCK(enc_dev);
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
	struct xring_venc_dev *enc_dev = NULL;
	u32 modid = 0;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}

	XRING_PM_LOCK(enc_dev);
	if (!XRING_POWER_IS_DESIRED(enc_dev)) {
		XRING_PM_UNLOCK(enc_dev);
		return;
	}

	vcmd_klog(LOGLVL_ERROR, "vcmd abort is not waited, the timeout is from external system!\n");
	dump_brief_regs(dev);
#endif
	spin_lock_irqsave(dev->spinlock, flags);
#ifdef SUPPORT_AXIFE
	ret = AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE0]);
	if (ret == 0 && subsys->reg_off[SUB_MOD_AXIFE1] != 0xffff)
		ret = AXIFEFlush(subsys->hwregs[SUB_MOD_AXIFE1]);
#endif
	spin_unlock_irqrestore(dev->spinlock, flags);

	if (ret < 0)
		vcmd_klog(LOGLVL_ERROR, "%s: AXIFE flush failed!", __func__);

	//need to do sub-system reset
#ifdef CONFIG_XRING_VPU
#ifdef CONFIG_XRING_ENC_MDR_ENABLE
	modid = MODID_VPU_ENC_EXTERNAL_TIMEOUT_EXCEPTION;
#endif
	xring_hook_subsys_reset(enc_dev, modid, 1);
	vcmd_klog(LOGLVL_WARNING, "dev state %d\n", dev->state);
#endif
	XRING_PM_UNLOCK(enc_dev);

	if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
		return;
	}
	XRING_PM_LOCK(enc_dev);
	vcmd_start2(dev, 0);
	XRING_PM_UNLOCK(enc_dev);
	up(&vcmd_mgr->module_mgr[m_type].sem);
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
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return 0;
	}
#endif

	if (vcmd_mgr->stop_kthread == 1)
		return 1;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		*dev = &vcmd_mgr->dev_ctx[i];
		if ((*dev)->kthread_actions)
			return 1;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
		if (enc_dev->wfd_ops && enc_dev->wm->slice_to_send)
			return 1;
#endif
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
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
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
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
		if (enc_dev->wfd_ops && enc_dev->wm->slice_to_send) {
			enc_dev->wm->slice_to_send = 0;
			enc_dev->wfd_ops->send_slice_msg(enc_dev->wm);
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
			/* will flush and restart encoding next frame */
			_vcmd_bus_err_process(dev);
			continue;
		}
		/* workaround of hw bug*/
		if ((dev->hw_build_id == WA_BUILD_ID_2_1_1_5) &&
			(dev->kthread_actions &
			(KT_ACT_UFBC_DECODER_ERR | KT_ACT_SEGMENT_POLLING_TIMEOUT))) {
			/* cleared the kthread_actions in process_abnormal_err_irq */
			/* restart encoding current frame*/
			process_abnormal_err_irq(vcmd_mgr, dev);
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
 * stop vcmd watchdog
 */
static void _vcmd_watchdog_stop(struct hantrovcmd_dev *dev)
{
	if (dev->watchdog_state == WD_STATE_ACTIVE)
		_vcmd_del_timer(dev, VCMD_TIMER_WATCHDOG);

	dev->watchdog_state = WD_STATE_STOPPED;
}

//#if 0
/**
 * @brief pause vcmd watchdog
 */
//void _vcmd_watchdog_pause(struct hantrovcmd_dev *dev)
//{
//	if (dev->watchdog_state == WD_STATE_ACTIVE) {
//		_vcmd_del_timer(dev, VCMD_TIMER_WATCHDOG);
//		dev->watchdog_state = WD_STATE_PAUSE;
//	} else if (dev->watchdog_state == WD_STATE_STOPPED) {
//		vcmd_klog(LOGLVL_BRIEF, "%s: watch-dog pause, but is has been STOPPED!\n",
//			__func__);
//	} else {
//		vcmd_klog(LOGLVL_ERROR, "%s: watch-dog pause at invalid state %d!\n",
//			__func__, dev->watchdog_state);
//	}
//}
//#endif

/**
 * feed and start vcmd watchdog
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
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif
	XRING_PM_LOCK(enc_dev);
	if (!XRING_POWER_IS_DESIRED(enc_dev)) {
		XRING_PM_UNLOCK(enc_dev);
		return;
	}

	if (dev->state == VCMD_STATE_WORKING) {
		vcmd_klog(LOGLVL_FLOW, "polling isr for core[%d]\n", dev->core_id);
		irq = (vcmd_mgr->vcmd_irq_enabled == 0) ?
				dev->core_id : dev->subsys_info->irq;
		hantrovcmd_isr(irq, vcmd_mgr);
	}
	XRING_PM_UNLOCK(enc_dev);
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
 * @brief timer callback function of vcmd timer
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

	tm = &dev->vcmd_timer[VCMD_TIMER_POLLING];
	tm->period = VCMD_TIMER_POLLING_INTERVAL;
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
static int _vcmd_add_timer(struct hantrovcmd_dev *dev, enum vcmd_timer_id id)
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

		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s %s %d 0x%x]\n",
			offset, instr, "WREG", ((instr >> 26) & 0x1) ? "FIX" : "",
			   length, (instr & 0xFFFF));
		*size = ((length + 2) >> 1) << 1;
	} else if (opcode == OPCODE_END) {
		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s]\n", offset,
			instr, "END");
		*size = 2;
	} else if (opcode == OPCODE_NOP) {
		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s]\n", offset,
			instr, "NOP");
		*size = 2;
	} else if (opcode == OPCODE_RREG) {
		int length = ((instr >> 16) & 0x3FF);

		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s %s %d 0x%x]\n",
			offset, instr, "RREG", ((instr >> 26) & 0x1) ? "FIX" : "",
			   length, (instr & 0xFFFF));
		*size = 4;
	} else if (opcode == OPCODE_JMP) {
		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s %s %s]\n",
			offset, instr, "JMP", ((instr >> 26) & 0x1) ? "RDY" : "",
			   ((instr >> 25) & 0x1) ? "IE" : "");
		*size = 4;
	} else if (opcode == OPCODE_STALL) {
		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s %s 0x%x]\n",
			offset, instr, "STALL", ((instr >> 26) & 0x1) ? "IM" : "",
			   (instr & 0xFFFF));
		*size = 2;
	} else if (opcode == OPCODE_CLRINT) {
		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s %u 0x%x]\n",
			offset, instr, "CLRINT", (instr >> 25) & 0x3,
			   (instr & 0xFFFF));
		*size = 2;
	} else if (opcode == OPCODE_M2M) {
		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s]\n",
			offset, instr, "M2M");
		*size = 6;
	} else {
		snprintf(str, 512, "current cmdbuf data %u = 0x%08x => [%s]\n",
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
	vcmd_klog(LOGLVL_FLOW, "enc: ioctl cmd 0x%08x dir:%u type:%c nr:%u size:%d\n",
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
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif
	obj->executing_status = CMDBUF_EXE_STATUS_OK;
	obj->cmdbuf_run_done = 0;
	obj->slice_run_done = 0;
	obj->line_buffer_run_done = 0;
	obj->cmdbuf_linked = 0;
	obj->cmdbuf_need_remove = 0;
	obj->core_id = 0xFFFF;
	obj->cmdbuf_size = SLOT_SIZE_CMDBUF;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
	if (enc_dev->wfd_ops) {
		enc_dev->wm->slice_info[id].slice_rdy_num = 0;
		enc_dev->wm->slice_info[id].slice_send_num = 0;
		enc_dev->wm->slice_info[id].frame_rdy = 0;
		enc_dev->wm->slice_info[id].slice_mode = 0;
		enc_dev->wm->slice_info[id].frame_error = 0;
		enc_dev->wm->slice_info[id].out_buf.iova = 0;
		enc_dev->wm->slice_info[id].sizeTbl_buf.iova = 0;
		enc_dev->wm->slice_info[id].sizeTbl_buf.va = NULL;
	}
#endif
	obj->has_jmp_cmd = 1;
	obj->jmp_ie = 0;

	obj->ufbc_decoder_err = 0;
	obj->segment_polling_timeout = 0;
	obj->burst_cnt_underflow = 0;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_CM_RUNTIME)
	obj->clk_rate = 0;
#endif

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
 * @param ptr_t pa: the cmd physical addr.
 * @return bi_list_node *: NULL: no cmdbuf found; otherwise: cmdbuf node.
 */
static bi_list_node *get_cmdbuf_node_by_addr(vcmd_mgr_t *vcmd_mgr,
					struct hantrovcmd_dev *dev, ptr_t pa)
{
	bi_list_node *node;
	struct cmdbuf_obj *obj;

	u32 id;
	ptr_t pa_base = vcmd_mgr->mem_vcmd.pa - vcmd_mgr->pa_trans_offset;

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
	ptr_t cmd_mem_ba;
	struct cmd_jmp_t *cmd_jmp;
	u16 jmp_len = 0;

	cmd_mem_ba = obj->cmd_pa - dev->pa_trans_offset;
	if (dev->mmu_enable)
		cmd_mem_ba = (ptr_t)obj->mmu_cmd_ba;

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
	ptr_t reg_mem_ba;
	struct cmd_rreg_t *cmd_rreg;
	u8 *p;
	u16 jmp_len = 0;

	if (dev->hw_version_id <= HW_ID_1_0_C)
		return;

	reg_mem_ba = dev->reg_mem_ba;
	if (dev->mmu_enable)
		reg_mem_ba = (ptr_t)dev->mmu_reg_mem_ba;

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
	ptr_t reg_mem_ba;
	struct cmd_rreg_t *cmd_rreg;
	u8 *p;

	if (dev->hw_version_id <= HW_ID_1_0_C)
		return;

	reg_mem_ba = dev->reg_mem_ba;
	if (dev->mmu_enable)
		reg_mem_ba = (ptr_t)dev->mmu_reg_mem_ba;

	//read vcmd all registers into ddr memory.
	if (obj->has_jmp_cmd)
		p = (u8 *)_get_jmp_cmd(obj);
	else
		p = (u8 *)_get_end_cmd(obj);
	cmd_rreg = (struct cmd_rreg_t *)(p - sizeof(struct cmd_rreg_t));
#ifdef CONFIG_XRING_VPU
	/* fuzz: check heap overflow */
	if ((void *)cmd_rreg < (void *)obj->cmd_va)
		vcmd_klog(LOGLVL_ERROR, "obj->cmd_va=%#llx cmd_rreg=%#llx\n", (u64)obj->cmd_va,
			(u64)cmd_rreg);
#endif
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
	ptr_t next_ba;
	u32 op, next_len;

	if (!prev_node)
		return;

	prev_obj = (struct cmdbuf_obj *)prev_node->data;

	if (prev_obj->has_jmp_cmd) {
		cmd_jmp = _get_jmp_cmd(prev_obj);
		if (!next_node) {
			// If next cmdbuf is not available, set the RDY to 0.
			u32 op = cmd_jmp->opcode;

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
				next_ba = (ptr_t)next_obj->mmu_cmd_ba;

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

	if (!obj->po) {
		vcmd_klog(LOGLVL_BRIEF, "%s: the po and cmdbufs of this po has been released!\n",
						__func__);
		return;
	}

	po = obj->po;
	list = &po->job_done_list;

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
		if (obj->cmdbuf_run_done || _is_abnormal_run_done(obj)) {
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
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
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
		enc_dev = dev_get_drvdata(vcmd_mgr->dev);
		if (!enc_dev) {
			vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
			return -EINVAL;
		}
		if (enc_dev->clk_ops)
			enc_dev->clk_ops->clk_mgr_update((void *)enc_dev, (void *)obj, CLK_MGR_POP);
#endif
		return 1;
	}
	spin_unlock_irqrestore(dev->spinlock, flags);
	// Not remove the last node, its JMP cmd is needed to link new cmd.
	return 0;
}

/**
 * @brief remove a job (cmdbuf node) from device work_list,
 *  and de-link from cmdbuf jmp list.
 * used for cleanup the work_list.
 */
static int dev_delink_job2(struct hantrovcmd_dev *dev,
											bi_list_node *node)
{
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)node->data;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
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
	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
	if (enc_dev->clk_ops)
		enc_dev->clk_ops->clk_mgr_update((void *)enc_dev, (void *)obj, CLK_MGR_POP);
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
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
#endif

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
	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
	if (enc_dev->clk_ops)
		enc_dev->clk_ops->clk_mgr_update((void *)enc_dev, (void *)obj, CLK_MGR_PUSH);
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
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
#endif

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
	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
	if (enc_dev->clk_ops)
		enc_dev->clk_ops->clk_mgr_update((void *)enc_dev, (void *)obj, CLK_MGR_PUSH);
#endif
	return 0;
}

/**
 * @brief remove a job from dev work_list,
 *  de-link it from cmdbuf jmp list if needed, and return the cmdbuf.
 */
static int dev_remove_job(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev,
						bi_list_node *node)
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
static int dev_remove_job2(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev,
						bi_list_node *node)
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
static u32 calc_workload_after_node(bi_list_node *node)
{
	u32 sum = 0;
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

#ifdef AXI2TO1_SUPPORT
struct sub_ip_init_cfg axi2to1_init_cfg[] = {
	{AXI2TO1_REG6_SW_IRQ_EN, 0xffffffff}, // axi2to1 irq enable
	{AXI2TO1_REG7_SW_TIMEOUT_CYCLES, 0x40000000} // axife flush timeout cycles
};
#endif

#ifdef SUPPORT_MMU
struct sub_ip_init_cfg mmu_init_cfg[] = {
	{MMU_REG_ADDRESS, 0x0000},		//not move, sw will update mmu addr LSB to index0
	{MMU_REG_ADDRESS_MSB, 0x0000},	//not move, sw will update mmu addr MSB to index1
#ifdef SUPPORT_48PA_MMU
	{MMU_REG_ARRAY_SIZE, 0x0001},
#endif
	{MMU_REG_CONTROL, 0x0001},
	{MMU_REG_PAGE_TABLE_ID, 0x10000},
	{MMU_REG_PAGE_TABLE_ID, 0x00000},
	//{MMU_REG_CONTROL, 0x0001},
	{0xffff, }	//end guard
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
	_set_module_init_cmds(dev, SUB_MOD_AXIFE0, axife_init_cfg);
	_set_module_init_cmds(dev, SUB_MOD_AXIFE1, axife_init_cfg);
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
#if defined(SUPPORT_48PA_MMU) && defined(MMU_PAGE_TABLE_SWITCH)
		mmu_init_cfg[2].reg_val = GetMMUPageTableArraySize(((vcmd_mgr_t *)dev->handler)->g_mmu);
#endif

		_set_module_init_cmds(dev, SUB_MOD_MMU0, mmu_init_cfg);
		_set_module_init_cmds(dev, SUB_MOD_MMU1, mmu_init_cfg);
	}
#endif

	//finished with END command
	dev->reg_mirror[dev->init_cmd_idx++] = OPCODE_END;
	dev->reg_mirror[dev->init_cmd_idx++] = 0x00;

	for (i = VCMD_REG_ID_SW_INIT_CMD0; i < dev->init_cmd_idx; i++)
		vcmd_write_reg((const void *)dev->hwregs, i*4, dev->reg_mirror[i]);
#endif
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
static void vcmd_online_for_arbiter(const u8 *hwregs)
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
static void vcmd_offline_for_arbiter(const u8 *hwregs)
{
	// vcmd offline
	iowrite32(0, (void __iomem *)(hwregs +
			VCMD_REGISTER_ARBITER_CONFIG_OFFSET));
}

/**
 * @brief vcmd request arbiter manully
 */
static void vcmd_request_arbiter(void *_vcmd_mgr, u32 subsys_id)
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
static void vcmd_release_arbiter(void *_vcmd_mgr, u32 subsys_id)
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
#endif //VCARB_REQUEST

/**
 * @brief start a vcmd hw device to run the 1st not-done job in its work list.
 */
void vcmd_start(struct hantrovcmd_dev *dev)
{
	struct cmdbuf_obj *obj = NULL;
	const void *hwregs = (const void *)dev->hwregs;
	bi_list_node *node;
	u32 *reg_mirror = dev->reg_mirror;
	ptr_t cmd_ba;
	u32 ba_msb = 0;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif
	if (!XRING_POWER_IS_DESIRED(enc_dev))
		return;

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
	vcmd_klog(LOGLVL_FLOW, "vcmd start for cmdbuf id %d, cmdbuf_run_done = %d\n",
							obj->cmdbuf_id, obj->cmdbuf_run_done);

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
		cmd_ba = (ptr_t)obj->mmu_cmd_ba;
	if (sizeof(ptr_t) == 8)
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
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif
	if (!XRING_POWER_IS_DESIRED(enc_dev))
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
	ptr_t exe_cmdbuf_ba;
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
 * @brief abort a specified vcmd hw device.
 * @param u32 *aborted_id: the id of aborted cmdbuf.
 */
int vcmd_abort(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev,
					u32 *aborted_id)
{
	u32 cnt = 100000, irq;
	int ret = 0;
	unsigned long flags;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;//mnm   0

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif
	XRING_PM_LOCK(enc_dev);
	if (!XRING_POWER_IS_DESIRED(enc_dev)) {
		XRING_PM_UNLOCK(enc_dev);
		return 0;
	}
	XRING_PM_SET_ABORT(enc_dev, 1);
	spin_lock_irqsave(dev->spinlock, flags);
#ifdef SUPPORT_WATCHDOG
	if (dev->abort_mode == 1)
		_vcmd_watchdog_stop(dev);
#endif
	vcmd_write_register_value((const void *)dev->hwregs,
								dev->reg_mirror,
								HWIF_VCMD_START_TRIGGER, 0);
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_PM_UNLOCK(enc_dev);


#ifdef CONFIG_XRING_VPU
	if (!wait_event_timeout(*dev->abort_waitq,
						(dev->state == VCMD_STATE_IDLE) ||
						(dev->state == VCMD_STATE_POWER_OFF),
						msecs_to_jiffies(500))) {
		vcmd_klog(LOGLVL_ERROR, "[enc] abort_waitq timeout.\n");
		XRING_PM_LOCK(enc_dev);
		dump_brief_regs(dev);
		XRING_PM_UNLOCK(enc_dev);
		ret = -ERESTARTSYS;
		goto abort_exit;
	}
#else
	if (wait_event_interruptible(*dev->abort_waitq,
						((dev->state == VCMD_STATE_IDLE) ||
						(dev->state == VCMD_STATE_POWER_OFF)))) {
		vcmd_klog(LOGLVL_ERROR, "%s: abort_waitq is signaled!!!\n", __func__);
		vcmd_klog(LOGLVL_BRIEF, "%s: continue to wait vcmd aborted!!!\n", __func__);
		goto isr_polling;
	} else {
		goto out;
	}


isr_polling:
	irq = (dev->subsys_info->irq == -1) ?
			dev->core_id : dev->subsys_info->irq;

	while (cnt--) {
		usleep_range(100, 120);
		hantrovcmd_isr(irq, vcmd_mgr);
		spin_lock_irqsave(dev->spinlock, flags);
		if (dev->state == VCMD_STATE_IDLE ||
			dev->state == VCMD_STATE_POWER_OFF) {
			spin_unlock_irqrestore(dev->spinlock, flags);
			cnt += 1;
			break;
		}
		spin_unlock_irqrestore(dev->spinlock, flags);
	}
	if (cnt == 0) {
		vcmd_klog(LOGLVL_ERROR, "%s: can't wait aborted!!!\n", __func__);
		ret = -ERESTARTSYS;
		goto abort_exit;
	}

out:
#endif
	if (aborted_id)
		*aborted_id = dev->aborted_cmdbuf_id;

	vcmd_klog(LOGLVL_BRIEF, "%s: vcmd aborted cmdbuf[%u].\n", __func__, dev->aborted_cmdbuf_id);

abort_exit:
#ifdef CONFIG_XRING_VPU
	/*
	 * Because power-down process might be interrupted by vcmdabort,
	 * pm_runtime_get needs to be executed again to reset the idle and power.
	 * usage_count counts, ensuring that no power leakage occurs when all instances exit.
	 */
	if (enc_dev->pm->runtime.enable && enc_dev->pm_ops) {
		enc_dev->pm_ops->pm_runtime_get_noresume(enc_dev->pm);
		XRING_PM_LOCK(enc_dev);
		XRING_PM_SET_ABORT(enc_dev, 0);
		XRING_PM_UNLOCK(enc_dev);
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
	u32 least_workload;
	u32 reg_id_exe;
	unsigned long flags;
	u32 cmdbuf_id = -1, i;
	ptr_t curr_exe_addr;
	int ret;

	obj = (struct cmdbuf_obj *)new_node->data;
	module = &vcmd_mgr->module_mgr[obj->module_type];

	/* To check if there is free dev, or dev which tail node is run-done. */
	for (i = 0; i < module->num; i++) {
		dev = module->dev[i];
		ret = is_supported_core(obj->core_mask, dev->id_in_type);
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

	least_workload = 0xffffffff;
	smallest_dev = NULL;

	//calculate remain workload of all dev, find the least one
	for (i = 0; i < module->num; i++) {
		dev = module->dev[i];
		ret = is_supported_core(obj->core_mask, dev->id_in_type);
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
	if (vcmd_abort(vcmd_mgr, smallest_dev, &cmdbuf_id))
		return -ERESTARTSYS; //abort failed

	// need to select inserting position again
	// because hw maybe have run to the next node.
	// CMDBUF_PRIORITY_HIGH
	if (down_killable(&smallest_dev->work_sem)) {
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return -EINTR;
	}

	spin_lock_irqsave(smallest_dev->spinlock, flags);
	/* Xring-Add: Power off */
	if (smallest_dev->state == VCMD_STATE_POWER_OFF) {
		curr_node = list->head;
	} else {
		if (CMDBUF_ID_CHECK(cmdbuf_id) < 0) {
			spin_unlock_irqrestore(smallest_dev->spinlock, flags);
			up(&smallest_dev->work_sem);
			return -1;
		}

		curr_node = &vcmd_mgr->nodes[cmdbuf_id];
		if (smallest_dev->abort_mode == 0)
			curr_node = curr_node->next;
	}
	spin_unlock_irqrestore(smallest_dev->spinlock, flags);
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

static int acquire_process_resource(struct proc_obj *po, u32 workload)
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
	obj->interrupt_ctrl = param->interrupt_ctrl;
	obj->filp = po->filp;
	obj->po = po;
	obj->core_mask = param->core_mask;
	obj->timestamp = param->timestamp;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_CM_RUNTIME)
	struct xring_venc_dev *enc_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (enc_dev && enc_dev->clk_ops && po != vcmd_mgr->init_po) {
		obj->clk_rate = enc_dev->clk_ops->clk_mgr_update_owner((void *)vcmd_mgr, obj->po, &param->xring_freq);
	} else {
		obj->clk_rate = 0;
		vcmd_klog(LOGLVL_WARNING, "dev or clk_ops is null");
	}
#endif

	/* reserve cmdbuf size for usr space to config other cmds,
	 * because the first or first two cmd will be config in kernel driver
	 */
	/* the first rreg cmd size: executing cmdbuf id */
	param->cmdbuf_size = sizeof(struct cmd_rreg_t) / 4;
	/* workaround: add jmp cmd in the cmdbuf header */
	// cmdbuf: jmp + rreg + ...
	if (vcmd_mgr->dev_ctx[0].hw_version_id <= HW_ID_1_5_4)
		param->cmdbuf_size += sizeof(struct cmd_jmp_t) / 4;

	param->cmdbuf_id = cmdbuf_id;
#if CONFIG_XRING_VPU
	vcmd_klog(LOGLVL_BRIEF, "%s, filp[%p] reserved cmdbuf[%d]: obj %p, node %p\n",
			__func__, (void *)obj->filp, cmdbuf_id, (void *)obj,
			(void *)&vcmd_mgr->nodes[cmdbuf_id]);
#else
	vcmd_klog(LOGLVL_FLOW, "%s, filp[%p] reserved cmdbuf[%d]: obj %p, node %p\n",
			__func__, (void *)obj->filp, cmdbuf_id, (void *)obj,
			(void *)&vcmd_mgr->nodes[cmdbuf_id]);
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
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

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
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
	if (enc_dev->wfd_ops &&
		enc_dev->wm->slice_info[cmdbuf_id].slice_mode) {
		enc_dev->wfd_ops->release_slice_table(enc_dev->wm, cmdbuf_id);
	}
#endif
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
	unsigned long flags;

	struct hantrovcmd_dev *dev = NULL;
	int ret;
	u16 cmdbuf_id = param->cmdbuf_id;
	u16 batchcount = ((param->interrupt_ctrl >> 32) & 0xff);
	u32 module_type_tmp;
	struct cmd_jmp_t *cmd_jmp;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	if (CMDBUF_ID_CHECK(cmdbuf_id) < 0) {
		//should not happen
		vcmd_klog(LOGLVL_ERROR, "cmdbuf_id(%u) is not available!!\n", cmdbuf_id);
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

	obj->cmdbuf_size = param->cmdbuf_size;
	obj->interrupt_ctrl = param->interrupt_ctrl;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
	if (enc_dev->wfd_ops) {
		enc_dev->wm->slice_info[cmdbuf_id].timestamp = obj->timestamp;
		//enable slice polling timeout -- bit 3 of swreg 118 of vc9000e
		enc_dev->wm->slice_info[cmdbuf_id].slice_mode = param->slice_en;
		if (enc_dev->wm->slice_info[cmdbuf_id].slice_mode) {
			enc_dev->wm->slice_info[cmdbuf_id].slice_num = param->slice_num;
			enc_dev->wfd_ops->process_slice_buffer(enc_dev->wm, obj->cmd_va, cmdbuf_id);
		}
	}
#endif

	//0: has jmp opcode,1 has end code
	obj->has_jmp_cmd = (EXCH_G_BIT(param->input_mask, EXCH_END_CMD_BIT)) ? 0 : 1;

	if (obj->has_jmp_cmd) {
		//last command is JMP, get its IE value.
#ifdef CONFIG_XRING_VPU
		/* fuzz report */
		if (obj->cmdbuf_size < sizeof(struct cmd_jmp_t)) {
			vcmd_klog(LOGLVL_ERROR, "cmdbuf size is not enough for JMP cmd !!\n");
			return -EINVAL;
		}
#endif
		cmd_jmp = _get_jmp_cmd(obj);
		vcmd_klog(LOGLVL_FLOW, "has jmp cmd and the last cmd is JMP!\n");

		if ((cmd_jmp->opcode & OPCODE_MASK) != OPCODE_JMP) {
			vcmd_klog(LOGLVL_ERROR, "%s: cmdbuf[%d] is not terminated by JMP, not match with its flag!",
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
#endif
	if (obj->module_type >= MAX_VCMD_TYPE) {
		vcmd_klog(LOGLVL_ERROR, "%s obj's module type is not supported!!\n", __func__);
		return -1;
	}

	if (down_killable(&vcmd_mgr->module_mgr[obj->module_type].sem)) {
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return -ERESTARTSYS;
	}

	ret = select_vcmd(vcmd_mgr, curr_node);
	if (ret) {
		up(&vcmd_mgr->module_mgr[obj->module_type].sem);
		return ret;
	}

	dev = &vcmd_mgr->dev_ctx[obj->core_id];
	param->core_id = obj->core_id;
	vcmd_klog(LOGLVL_FLOW, "Assign cmdbuf[%d] to core[%d], state[%u]\n",
			  cmdbuf_id, param->core_id, dev->state);

#ifdef DUMP_VCMDBUF
	_dbg_log_cmdbuf(obj);
#endif

	//start to run
	TRACE_VENC_EVENT(FTRACEMASK_COMMON, link_and_run_cmdbuf, "[enc] start frame", cmdbuf_id);

#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (!dev->work_sem.wait_list.prev && !dev->work_sem.wait_list.next) {
		vcmd_klog(LOGLVL_ERROR, "semaphore has not been initialized\n");
		up(&vcmd_mgr->module_mgr[obj->module_type].sem);
		return -EINVAL;
	}
#endif

	if (down_killable(&dev->work_sem)) {
		up(&vcmd_mgr->module_mgr[obj->module_type].sem);
		vcmd_klog(LOGLVL_ERROR, "%s: sema-down is killable!", __func__);
		return -EINTR;
	}

#ifdef CONFIG_XRING_VPU
	if (enc_dev->priv_data && enc_dev->pm->runtime.enable && enc_dev->pm_ops) {
		ret = enc_dev->pm_ops->pm_runtime_get(enc_dev->pm);
		if (ret < 0) {
			vcmd_klog(LOGLVL_ERROR, "Fail to get pm runtime, ret %d!\n", ret);
			return -EINVAL;
		}
	}
	XRING_PM_LOCK(enc_dev);
	if (!XRING_POWER_IS_DESIRED(enc_dev)) {
		XRING_PM_UNLOCK(enc_dev);
		up(&dev->work_sem);
		vcmd_klog(LOGLVL_ERROR, "ERROR: It should not be in power-off state!\n");
		vcmd_klog(LOGLVL_ERROR, "usage_count %d, runtime_status %d, level-0 power_count %d, runtime idle %d\n",
				atomic_read(&enc_dev->pm->dev->power.usage_count),
				enc_dev->pm->dev->power.runtime_status,
				atomic_read(&enc_dev->pm->power[PD_LEVEL_0].power_count),
				enc_dev->pm->runtime.idled);
		WARN_ON(1);
		return -EBUSY;
	}
	if (enc_dev->clk_ops) {
		ret = enc_dev->clk_ops->clk_rate_config((void *)obj, (void *)dev);
		if (ret) {
			XRING_PM_UNLOCK(enc_dev);
			up(&dev->work_sem);
			vcmd_klog(LOGLVL_ERROR, "Fail to config clk rate, ret %d!\n", ret);
			return ret;
		}
	}
#if defined(CONFIG_XRING_ENC_WFD_ENABLE)
	if (enc_dev->wfd_ops && enc_dev->wm->slice_info[cmdbuf_id].slice_mode)
		xring_wfd_trace("start frame: cmdbuf[%d]\n", cmdbuf_id);
#endif
#endif
	spin_lock_irqsave(dev->spinlock, flags);
	if (dev->state != VCMD_STATE_WORKING) {
		//start vcmd
		/* workaround:
		 * if occured ufbc_decoder_err or segment_polling_timeout,
		 * vcmd start after cmdbuf changed in kthread, but not here.
		 */
		if (dev->hw_build_id == WA_BUILD_ID_2_1_1_5) {
			if (!(dev->kthread_actions &
				(KT_ACT_UFBC_DECODER_ERR | KT_ACT_SEGMENT_POLLING_TIMEOUT)))
				vcmd_start(dev);
		} else {
			vcmd_start(dev);
		}
	} else {
		dev->sw_cmdbuf_rdy_num++;
		if ((batchcount > 0 && obj->jmp_ie == 1 && vcmd_mgr->module_mgr[VCMD_TYPE_ENCODER].num == 1) ||
			batchcount == 0 || vcmd_mgr->module_mgr[VCMD_TYPE_ENCODER].num > 1) {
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
	XRING_PM_UNLOCK(enc_dev);

	//new cmdbuf linked, and free the removeable cmdbuf.
	if (curr_node->prev) {
		obj = (struct cmdbuf_obj *)curr_node->prev->data;
		if (obj->cmdbuf_need_remove) {
			//free the job
#if CONFIG_XRING_VPU
			vcmd_klog(LOGLVL_BRIEF, "ready to del curr(%d)->prev(%d)\n",
				((struct cmdbuf_obj *)(curr_node->data))->cmdbuf_id,
				obj->cmdbuf_id);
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
 * @param u16 *done_id: point to the id of done cmdbuf.
 * @return long: 0: succeed; oters: failed.
 */
static long wait_cmdbuf_ready(vcmd_mgr_t *vcmd_mgr, struct proc_obj *po,
								u16 cmdbuf_id, u16 *done_id)
{
	struct cmdbuf_obj *obj = NULL;
	long ret;
#ifdef CONFIG_XRING_VPU
	sigset_t old_mask, block_mask;
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return -EINVAL;
	}
#endif

	if (!po) {
		vcmd_klog(LOGLVL_ERROR, "%s: not find process obj!\n", __func__);
		return -ERESTARTSYS;
	}

#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (cmdbuf_id >= SLOT_NUM_CMDBUF
		&& cmdbuf_id != ANY_CMDBUF_ID)
		return -EINVAL;
#endif

	vcmd_klog(LOGLVL_FLOW, "%s wait cmdbuf %u\n", __func__, cmdbuf_id);
	if (cmdbuf_id != ANY_CMDBUF_ID) {
		obj = &vcmd_mgr->objs[cmdbuf_id];
		if (obj->po != po) {
			//should not happen
			vcmd_klog(LOGLVL_ERROR, "ERROR cmdbuf[%d] filp not match! obj->po=%p, po=%p\n",
					cmdbuf_id, obj->po, po);
			return -1;
		}
	}
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
	if (enc_dev->wfd_ops &&
			cmdbuf_id != ANY_CMDBUF_ID &&
			enc_dev->wm->slice_info[cmdbuf_id].slice_mode)
		xring_wfd_trace("wait cmdbuf ready: cmdbuf[%d]\n", cmdbuf_id);
#endif


#ifdef CONFIG_XRING_VPU
	/*
	 * Block signal 35 to prevent spurious wakeup of wait_event_interruptible.
	 * Ref: FRAN3J-9424
	 */
	sigemptyset(&block_mask);
	sigaddset(&block_mask, XRING_SIGNAL_DEBUGGER);
	sigprocmask(SIG_BLOCK, &block_mask, &old_mask);
	ret = wait_event_interruptible(po->job_waitq, proc_get_done_job(vcmd_mgr, po, &obj));
	sigprocmask(SIG_SETMASK, &old_mask, NULL);
	if (ret) {
		if (ret == -ERESTARTSYS && freezing(current)) {
			vcmd_klog(LOGLVL_WARNING, "Maybe suspend to signal, try again cmdbuf[%d]\n",
					cmdbuf_id);
			return XRING_IOCH_TRY_AGAIN;
		}
		vcmd_klog(LOGLVL_WARNING, "vcmd_wait_queue_0 interrupted, cmdbuf_id %d\n", cmdbuf_id);
		return -ERESTARTSYS;
	}
#else
	if (wait_event_interruptible(po->job_waitq,
						proc_get_done_job(vcmd_mgr, po, &obj))) {
		vcmd_klog(LOGLVL_ERROR, "vcmd_wait_queue_0 interrupted\n");
		return -ERESTARTSYS;
	}
#endif

	TRACE_VENC_EVENT(FTRACEMASK_COMMON, wait_cmdbuf_ready, "[enc] wait cmdbuf ready", cmdbuf_id);
	*done_id = obj->cmdbuf_id;
	if (obj->cmdbuf_run_done == 1)
		return 0;
	ret = _is_abnormal_run_done(obj);
	if (ret)
		_abnormal_run_done_clear(obj);
	else
		ret = -1;
	return ret;
}

#ifndef PCIE_EN
/**
 * @brief allocate a memory pool, for non-PCIe platform.
 */
static int _vcmd_alloc_mem(vcmd_mgr_t *vcmd_mgr, struct noncache_mem *mem)
{
	// struct kernel_addr_desc mmu_addr;
	dma_addr_t dma_handle = 0;

	/* command buffer */
	mem->va = dma_alloc_coherent(vcmd_mgr->dev,
							mem->size, &dma_handle,
							GFP_KERNEL | __GFP_DMA32);
	mem->pa = (unsigned long long)dma_handle;

	if (!mem->va || !mem->pa)
		return -1;
	vcmd_klog(LOGLVL_FLOW, "Init[%s]: mem pa=0x%llx, va=0x%llx.\n", __func__,
			(unsigned long long)mem->pa, (unsigned long long)mem->va);
	return 0;
}

/**
 * @brief free the specified memory pool, for non-PCIe platform.
 */
static void _vcmd_free_mem(vcmd_mgr_t *vcmd_mgr, struct noncache_mem *mem)
{
#ifdef SUPPORT_MMU
	struct kernel_addr_desc mmu_addr;
#endif

	if (mem->va) {
#ifdef SUPPORT_MMU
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

#else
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
	if (vcmd_mgr->pcie_dev) {
		pci_disable_device(vcmd_mgr->pcie_dev);
		vcmd_mgr->pcie_dev = NULL;
	}
}
#endif

/**
 * @brief allocate memory pools, and init PCIe access if it is PCIe device.
 * @return int: 0: succeed; other: failed.
 */
static int vcmd_init(vcmd_mgr_t *vcmd_mgr)
{
#ifdef PCIE_EN
	/* PCI device structure. */
	struct pci_dev *pci_handler = NULL;
	/* PCI base register address (Hardware address) */
	unsigned long pci_reg_base;
	/* PCI base register address (memalloc) */
	unsigned long pci_ddr_base;
	/* Base register address Length */
	u32 pci_reg_len, pci_ddr_len;
	u8 *va;
	struct noncache_mem *mem_pcie = &vcmd_mgr->pcie_pool;
	u32 offset;
#endif

#ifdef PCIE_EN
	mem_pcie->size = vcmd_mgr->mem_vcmd.size +
						vcmd_mgr->mem_status.size +
						vcmd_mgr->mem_regs.size;

	pci_handler = pci_get_device(PCI_VENDOR_ID_HANTRO,
								PCI_DEVICE_ID_HANTRO, pci_handler);
	if (!pci_handler) {
		vcmd_klog(LOGLVL_ERROR, "Init: Hardware not found.\n");
		return -1;
	}

	if (pci_enable_device(pci_handler) < 0) {
		vcmd_klog(LOGLVL_ERROR, "Init: Device not enabled.\n");
		return -1;
	}
	vcmd_mgr->pcie_dev = pci_handler;

	pci_reg_base = pci_resource_start(pci_handler, PCI_H2_BAR);
	if (pci_reg_base < 0) {
		vcmd_klog(LOGLVL_ERROR, "Init: Base Address not set.\n");
		return -1;
	}
	vcmd_klog(LOGLVL_CONFIG, "Base hw val 0x%lx\n", pci_reg_base);

	pci_reg_len = pci_resource_len(pci_handler, PCI_H2_BAR);
	vcmd_klog(LOGLVL_CONFIG, "Base hw len 0x%x\n", pci_reg_len);

	pci_ddr_base = pci_resource_start(pci_handler, PCI_DDR_BAR);

	if (pci_ddr_base == 0) {
		vcmd_klog(LOGLVL_ERROR, "PcieInit: Base Address not set.\n");
		return -1;
	}
	pci_ddr_len = pci_resource_len(pci_handler, PCI_DDR_BAR);

	vcmd_klog(LOGLVL_CONFIG, "Base memory val 0x%lx\n", pci_ddr_base);
	vcmd_klog(LOGLVL_CONFIG, "Base memory len 0x%x\n", pci_ddr_len);

#ifndef DDR_ADDR_TRANS
	vcmd_mgr->pa_trans_offset = pci_ddr_base;
#else
	vcmd_mgr->pa_trans_offset = DDR_ADDR_TRANS;
#endif
	vcmd_mgr->pci_ddr_base = pci_ddr_base;
	vcmd_mgr->pci_reg_base = pci_reg_base;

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

	/* layout this pool to noncache_mems*/
	offset = 0;
	va = (u8 *)mem_pcie->va;

	vcmd_mgr->mem_vcmd.pa = mem_pcie->pa + offset;
	vcmd_mgr->mem_vcmd.va = (u32 *)(va + offset);
	offset += vcmd_mgr->mem_vcmd.size;

	vcmd_mgr->mem_status.pa = mem_pcie->pa + offset;
	vcmd_mgr->mem_status.va = (u32 *)(va + offset);
	offset += vcmd_mgr->mem_status.size;

	vcmd_mgr->mem_regs.pa = mem_pcie->pa + offset;
	vcmd_mgr->mem_regs.va = (u32 *)(va + offset);
#else // PCIE_EN
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_VCMD_USE_DMA_MEM)
	if (xring_vcmd_alloc_dma_mem(vcmd_mgr))
		return -1;
#else
	if (_vcmd_alloc_mem(vcmd_mgr, &vcmd_mgr->mem_vcmd))
		return -1;
	if (_vcmd_alloc_mem(vcmd_mgr, &vcmd_mgr->mem_status))
		return -1;
	if (_vcmd_alloc_mem(vcmd_mgr, &vcmd_mgr->mem_regs))
		return -1;
#endif
#endif // PCIE_EN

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
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif

	memset(vcmd_mgr->dev_ctx,
			0, sizeof(struct hantrovcmd_dev) * vcmd_mgr->subsys_num);
	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];

		dev->handler = (void *)vcmd_mgr;
		dev->subsys_info = &vcmd_mgr->core_array[i];
		/* previously, reg_base not add pci_reg_base */
		dev->subsys_info->reg_base += vcmd_mgr->pci_reg_base;
		m_type = dev->subsys_info->sub_module_type;

		dev->core_id = i;
		dev->state = VCMD_STATE_POWER_ON;
		dev->sw_cmdbuf_rdy_num = 0;
		/* the abnormal interrupts source from VCE */
		dev->abn_irq_mask = ENC_ABN_IRQ_MASK;
		/* the abnormal interrupts source from UFBC */
#ifdef AXI2TO1_SUPPORT
		/* the abnormal interrupts source from AXI2TO1.
		 * currently, the axi2to1 interrupt has been connect to abnormal by HW,
		 * SW does't need to set the interrupt type as abnormal
		 */
		dev->abn_irq_mask |= AXI2TO1_ABN_IRQ_MASK;
#endif
		dev->intr_gate_mask = 0xFFFFFFFF & (~dev->abn_irq_mask);

		dev->kthread_actions = 0;

		dev->arb_reset_irq = 0;
		dev->arb_err_irq = 0;
		dev->abn_irq_schedule = 0;

		dev->abort_mode = 0;
		dev->init_mode = VCMD_INIT_NORMAL;

		dev->spinlock = &dev->owner_lock_vcmd;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
		if (enc_dev->wfd_ops)
			enc_dev->wm->slice_to_send = 0;
#endif
		spin_lock_init(dev->spinlock);
		spin_lock_init(&dev->abn_irq_lock);
		dev->abort_waitq = &dev->abort_queue_vcmd;
		init_waitqueue_head(dev->abort_waitq);

		sema_init(&dev->work_sem, 1);

		init_bi_list(&dev->work_list);

		_vcmd_init_timer(dev);
#ifdef CONFIG_XRING_VPU
		dev->po_spinlock = &dev->owner_po_lock;
		spin_lock_init(dev->po_spinlock);

		/* init work: work & work_func */
		dev->wq = alloc_workqueue("venc_worker", WQ_HIGHPRI | WQ_UNBOUND, 1);
		if (!dev->wq) {
			vcmd_klog(LOGLVL_ERROR, "alloc_workqueue fail.\n");
		}
#endif

		/* init work: work & work_func */
		INIT_WORK(&dev->_irq_work, _vcmd_irq_bottom_half);
#if !defined CONFIG_XRING_VPU || !defined CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
		dev->reg_mem_ba = vcmd_mgr->mem_regs.pa +
							i * SLOT_SIZE_REGBUF - vcmd_mgr->pa_trans_offset;

		dev->reg_mem_va = vcmd_mgr->mem_regs.va + i * SLOT_SIZE_REGBUF / 4;
		dev->reg_mem_sz = SLOT_SIZE_REGBUF;
		memset(dev->reg_mem_va, 0, dev->reg_mem_sz);
#endif
		dev->pa_trans_offset = vcmd_mgr->pa_trans_offset;

		module = &vcmd_mgr->module_mgr[m_type];
		if (module->num == 0)
			sema_init(&module->sem, 1);
		dev->id_in_type = module->num;
		module->dev[module->num++] = dev;

		vcmd_klog(LOGLVL_CONFIG, "module init - vcmdcore[%d] addr =0x%llx\n",
			i, (unsigned long long)dev->subsys_info->reg_base);
	}
}

/**
 * @brief fill cmdbuf to read sub-module's all regs.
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
	ptr_t reg_ba;
	int i;
	u16 reg_off;

	dev = &vcmd_mgr->dev_ctx[param->core_id];
	subsys = dev->subsys_info;

	reg_ba = dev->reg_mem_ba;
	if (dev->mmu_enable)
		reg_ba = (ptr_t)dev->mmu_reg_mem_ba;

	p_cmdbuf = (u8 *)vcmd_mgr->mem_vcmd.va + CMDBUF_OFF(param->cmdbuf_id);

	cmd_rreg = (struct cmd_rreg_t *)(p_cmdbuf + 0);
	if (dev->hw_version_id > HW_ID_1_0_C) {
		//read vcmd executing cmdbuf id registers to ddr for balancing core load.
		VCMD_READ_CMD(cmd_rreg, 1, REG_ID_CMDBUF_EXE_ID * 4, 0);
	}

	/* read submodule register to ddr */
	for (i = 0; i < SUB_MOD_MAX; i++) {
		if (subsys->reg_off[i] != 0xffff && subsys->rreg_id[i] != 0xffff) {
			reg_off = subsys->reg_off[i] + subsys->rreg_id[i] * 4;
			VCMD_READ_CMD(cmd_rreg,
							subsys->rreg_num[i],
							reg_off,
							reg_ba);
		}
	}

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
static void vcmd_release_submodule_IO(struct vcmd_subsys_info *subsys,
										u32 sub_mod_id)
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
static u32 vcmd_reserve_submodule_IO(struct vcmd_subsys_info *subsys,
										u32 sub_mod_id)
{
	ptr_t pa = subsys->reg_base + subsys->reg_off[sub_mod_id];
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

#ifdef SUPPORT_MMU
/**
 * @brief MMU kernel map for vcmd driver
 */
static int vcmd_mmu_kernel_map(vcmd_mgr_t *vcmd_mgr, struct file *filp)
{
	struct kernel_addr_desc mmu_addr;

#ifdef PCIE_EN
	struct noncache_mem *mem_pcie = &vcmd_mgr->pcie_pool;
	u32 offset = 0;

	mmu_addr.bus_address = mem_pcie->pa - vcmd_mgr->pa_trans_offset;
	mmu_addr.size = mem_pcie->size;
	if (MMUKernelMemNodeMap(vcmd_mgr->g_mmu, &mmu_addr, filp) != MMU_STATUS_OK)
		return -1;
	mem_pcie->mmu_ba = mmu_addr.mmu_bus_address;
	vcmd_klog(LOGLVL_CONFIG, "%s: pool mmu_ba=0x%llx.\n", __func__,
		(unsigned long long)mem_pcie->mmu_ba);

	vcmd_mgr->mem_vcmd.mmu_ba = mem_pcie->mmu_ba + offset;
	offset += vcmd_mgr->mem_vcmd.size;
	vcmd_mgr->mem_status.mmu_ba = mem_pcie->mmu_ba + offset;
	offset += vcmd_mgr->mem_status.size;
	vcmd_mgr->mem_regs.mmu_ba = mem_pcie->mmu_ba + offset;
#else
	struct noncache_mem mem[3];
	int i;

	mem[0] = vcmd_mgr->mem_vcmd;
	mem[1] = vcmd_mgr->mem_status;
	mem[2] = vcmd_mgr->mem_regs;

	for (i = 0; i < 3; i++) {
		mmu_addr.bus_address = mem[i].pa;
		mmu_addr.size = mem[i].size;
		if (MMUKernelMemNodeMap(vcmd_mgr->g_mmu, &mmu_addr, filp) != MMU_STATUS_OK) {
			vcmd_klog(LOGLVL_ERROR, "Init[%s] mmu map mem failed\n", __func__);
			return -1;
		}
		mem[i].mmu_ba = mmu_addr.mmu_bus_address;
		vcmd_klog(LOGLVL_FLOW, "Init[%s]: mem->mmu_ba=0x%llx.\n", __func__,
				(unsigned long long)mem[i].mmu_ba);
	}
	vcmd_mgr->mem_vcmd.mmu_ba = mem[0].mmu_ba;
	vcmd_mgr->mem_status.mmu_ba = mem[1].mmu_ba;
	vcmd_mgr->mem_regs.mmu_ba = mem[2].mmu_ba;
#endif

	return 0;
}
#endif

/**
 * @brief config modules for vcmd driver
 */
#ifdef CONFIG_XRING_VPU
int vcmd_config_modules(vcmd_mgr_t *vcmd_mgr)
#else
static int vcmd_config_modules(vcmd_mgr_t *vcmd_mgr)
#endif
{
	int i;
	struct vcmd_subsys_info *subsys;
#ifdef SUPPORT_MMU
	enum MMUStatus mmu_status = MMU_STATUS_FALSE;
	int ret = 0;
	struct mmu_ctx mmu_ctx;

	memset(&mmu_ctx, 0, sizeof(struct mmu_ctx));
#endif

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		subsys = &vcmd_mgr->core_array[i];
		/* config AXIFE*/
#ifdef SUPPORT_AXIFE
		if (subsys->hwregs[SUB_MOD_AXIFE0])
			AXIFEEnable(subsys->hwregs[SUB_MOD_AXIFE0], 1);
		if (subsys->hwregs[SUB_MOD_AXIFE1])
			AXIFEEnable(subsys->hwregs[SUB_MOD_AXIFE1], 1);
#endif
		/* config MMU */
#ifdef SUPPORT_MMU
		mmu_ctx.hwregs[i][0] = subsys->hwregs[SUB_MOD_MMU0];
		mmu_ctx.hwregs[i][1] = subsys->hwregs[SUB_MOD_MMU1];
#endif

		/* config AXI2TO1 */
#ifdef AXI2TO1_SUPPORT
		if (subsys->hwregs[SUB_MOD_AXI2TO1]) {
			if (AXI2TO1_init(subsys->hwregs[SUB_MOD_AXI2TO1]) < 0)
				return -5;
		}
#endif
	}
	/* config MMU*/
#ifdef SUPPORT_MMU
	mmu_ctx.dev = vcmd_mgr->dev;
#ifdef PCIE_EN
	mmu_ctx.pci_ddr_base = vcmd_mgr->pci_ddr_base;
	mmu_ctx.pa_trans_offset = vcmd_mgr->pa_trans_offset;
#endif
	mmu_status = MMUInit(&vcmd_mgr->g_mmu, (void *)(&mmu_ctx));
	if (mmu_status == MMU_STATUS_NOT_FOUND) {
		vcmd_klog(LOGLVL_ERROR, "MMU does not exist!\n");
		return -1;
	} else if (mmu_status != MMU_STATUS_OK) {
		return -2;
	}

	vcmd_klog(LOGLVL_BRIEF, "MMU detected!\n");

	mmu_status = MMUEnable(vcmd_mgr->g_mmu);
	if (mmu_status != MMU_STATUS_OK) {
		vcmd_klog(LOGLVL_ERROR, "MMUEnable: MMU enable failed\n");
		return -3;
	}
	vcmd_mgr->mmu_enable = 1;
	vcmd_klog(LOGLVL_CONFIG, "MMU %s.\n", vcmd_mgr->mmu_enable ? "ENABLE" : "DISABLE");

	if (vcmd_mgr->mmu_enable) {
		ret = vcmd_mmu_kernel_map(vcmd_mgr, NULL);
		if (ret < 0)
			return -4;
	}
	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		vcmd_mgr->dev_ctx[i].mmu_enable = vcmd_mgr->mmu_enable;
		vcmd_mgr->dev_ctx[i].mmu_reg_mem_ba = vcmd_mgr->mem_regs.mmu_ba +
							i * SLOT_SIZE_REGBUF;
	}
#endif

	return 0;
}

/**
 * @brief reserve IO resources for vcmd driver.
 */
static int vcmd_reserve_IO(vcmd_mgr_t *vcmd_mgr)
{
	u32 hwid;
	int i, j;
	u32 found_hw = 0;
	struct hantrovcmd_dev *dev;
	struct vcmd_subsys_info *subsys;
	u32 reg_val;
	int ret, has_arbiter;

	vcmd_klog(LOGLVL_CONFIG, "%s: total_vcmd_core_num is %d\n", __func__,
		vcmd_mgr->subsys_num);
	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		subsys = dev->subsys_info;
		dev->hwregs = NULL;

		for (j = SUB_MOD_VCMD; j < SUB_MOD_MAX; j++) {
			if (subsys->reg_off[j] == 0xffff)
				continue;
			ret = vcmd_reserve_submodule_IO(subsys, j);
			if (ret < 0) {
				vcmd_klog(LOGLVL_ERROR,
						  "failed to reserve submodule[%d] HW regs for vcmd %d\n",
						  j, i);
				vcmd_klog(LOGLVL_ERROR,
							"vcmd_base_addr = 0x%llx, iosize = %d\n",
							subsys->reg_base, subsys->io_size[j]);
				continue;
			}
			if (!subsys->hwregs[j]) {
				vcmd_klog(LOGLVL_ERROR,
							"failed to ioremap submodule[%d] HW regs\n",
							j);
				release_mem_region(
					subsys->reg_base, subsys->io_size[j]);
				continue;
			}
		}

		dev->hwregs = subsys->hwregs[SUB_MOD_VCMD];

		/*read hwid and check validness and store it*/
		hwid = (u32)ioread32((void __iomem *)dev->hwregs + 0x0);
		vcmd_klog(LOGLVL_CONFIG, "%s: hantrovcmd_data[%d].hwregs=0x%p\n",
					__func__, i, dev->hwregs);
		vcmd_klog(LOGLVL_CONFIG, "hwid=0x%08x\n", hwid);
		/* check for vcmd HW ID */
		if (((hwid >> 16) & 0xFFFF) != VCMD_HW_ID) {
			vcmd_klog(LOGLVL_ERROR, "HW not found at 0x%llx\n",
						subsys->reg_base);
			iounmap((void __iomem *)dev->hwregs);
			release_mem_region(
				subsys->reg_base, subsys->io_size[SUB_MOD_VCMD]);
			dev->hwregs = NULL;
			continue;
		}

		dev->hw_version_id = hwid;
		reg_val = (u32)ioread32((void __iomem *)dev->hwregs +
									VCMD_REGISTER_HW_APB_ARBITER_MODE_OFFSET);
		has_arbiter = (u8)((reg_val >> HW_APB_ARBITER_MODE_BIT) & 0x01);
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
		dev->hw_feature.has_bus_err_bug =
				(hwid >= HW_ID_1_6_0 && hwid <= HW_ID_1_6_1) ? 1 : 0;
#ifdef HANTROVCMD_ENABLE_IP_SUPPORT
		if (dev->hw_feature.has_init_mode)
			dev->init_mode = DEFAULT_VCMD_INIT_MODE;
#endif //HANTROVCMD_ENABLE_IP_SUPPORT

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
	u32 i, j;
	struct vcmd_subsys_info *subsys;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		subsys = &vcmd_mgr->core_array[i];
		for (j = SUB_MOD_VCMD; j < SUB_MOD_MAX; j++)
			vcmd_release_submodule_IO(subsys, j);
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

		result = request_irq(subsys->irq,
							hantrovcmd_isr,
#if (KERNEL_VERSION(2, 6, 18) > LINUX_VERSION_CODE)
							SA_INTERRUPT | SA_SHIRQ,
#else
							IRQF_SHARED,
#endif
#ifdef CONFIG_XRING_VPU
							"xring_venc",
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
 * @brief check the vcmd and vce hwid from the vcmd reg buffer
 * @return 0: check success, -1: check failed
 */
static int _check_hwid(vcmd_mgr_t *vcmd_mgr)
{
	int i;
	u32 *regs_va;
	u32 vcmd_hwid, vce_hwid;
	struct hantrovcmd_dev *dev;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		regs_va = dev->reg_mem_va;
		vcmd_hwid = *(regs_va + dev->subsys_info->reg_off[SUB_MOD_VCMD] / 4 + 0);
		vce_hwid = *(regs_va + dev->subsys_info->reg_off[SUB_MOD_MAIN] / 4 + 0);

		if ((((vcmd_hwid >> 16) & 0xFFFF) != VCMD_HW_ID) ||
			(((vce_hwid >> 16) & 0xFFFF) != ((ENC_HW_ID1 >> 16) & 0xFFFF) &&
			 ((vce_hwid >> 16) & 0xFFFF) != ((ENC_HW_ID2 >> 16) & 0xFFFF)))
			return -1;
	}
	return 0;
}

/**
 * @brief read main module's all regs for all vcmd hw devices.
 */
static void read_main_module_all_registers(vcmd_mgr_t *vcmd_mgr)
{
	int ret;
	struct exchange_parameter param[MAX_SUBSYS_NUM] = {0};
	u16 done_id = 0;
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
		param[i].core_mask = 1 << dev->id_in_type;
		param[i].core_id = dev->core_id;
#ifdef CONFIG_XRING_VPU
		param[i].slice_num = 1;
		memset(&param[i].xring_freq, 0, sizeof(struct XRingEncFreq));
#endif
		/* normal priority and last cmd is end */
		EXCH_S_BIT(param[i].input_mask, EXCH_END_CMD_BIT);
		module = &vcmd_mgr->module_mgr[param[i].module_type];

		ret = reserve_cmdbuf(vcmd_mgr, po, &param[i]);
		create_read_all_registers_cmdbuf(vcmd_mgr, &param[i]);
		link_and_run_cmdbuf(vcmd_mgr, po, &param[i]);
	}

	/* make sure vcmd can complete job, and clear irq
	 */
	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];

		wait_cmdbuf_ready(vcmd_mgr, po, param[i].cmdbuf_id, &done_id);
		main_regs_va = dev->reg_mem_va +
					dev->subsys_info->reg_off[SUB_MOD_MAIN] / 4;
		dev->hw_build_id = *(main_regs_va + 509);

		vcmd_klog(LOGLVL_CONFIG, "main module register 0:0x%x\n",
			*main_regs_va + 0);
		vcmd_klog(LOGLVL_CONFIG, "main module register 80:0x%08x\n",
			*(main_regs_va + 80));
		vcmd_klog(LOGLVL_CONFIG, "main module register 214:0x%08x\n",
			*(main_regs_va + 214));
		vcmd_klog(LOGLVL_CONFIG, "main module register 226:0x%08x\n",
			*(main_regs_va + 226));
		vcmd_klog(LOGLVL_CONFIG, "main module register 287:0x%x\n",
			*(main_regs_va + 287));

		release_cmdbuf(vcmd_mgr, po, param[i].cmdbuf_id);
	}
}

/**
 * @brief convert subsys info to core array info of vcmd driver context.
 */
static void SubsysToVcmdCoreCfg(vcmd_mgr_t *vcmd_mgr)
{
	int i, k, array_sz;
	struct vcmd_subsys_info *subsys;
	struct sub_mod_cfg *mod_cfg;
	enum subsys_module_id mod_id;

	array_sz = ARRAY_SIZE(vcmd_core_array);

	/* To plug into vcmd core_array */
	for (i = 0; i < array_sz; i++) {
		if (vcmd_core_array[i].vcmd_base_addr) {
			subsys = &vcmd_mgr->core_array[vcmd_mgr->subsys_num];
			subsys->irq = vcmd_core_array[i].vcmd_irq;
			/* reg_base = vcmd_base_addr + pci_reg_base,
			 * but now pci_reg_base is 0, will be added later
			 */
			subsys->reg_base = vcmd_core_array[i].vcmd_base_addr +
							   /* vcmd_mgr->pci_reg_base */ 0;
			subsys->sub_module_type = vcmd_core_array[i].sub_module_type;
			subsys->vcmd_priority = vcmd_core_array[i].priority;

			for (k = 0; k < SUB_MOD_MAX; k++) {
				mod_cfg = &vcmd_core_array[i].submodule_cfg[k];
				mod_id = mod_cfg->sub_mod_id;
				if (mod_id < SUB_MOD_MAX) {
					subsys->reg_off[mod_id] = mod_cfg->io_off;
					if (mod_cfg->io_off != 0xffff) {
						subsys->io_size[mod_id] = mod_cfg->io_size;
						subsys->rreg_id[mod_id] = mod_cfg->rreg_id;
						subsys->rreg_num[mod_id] = mod_cfg->rreg_num;
					}
				} else {
					vcmd_klog(LOGLVL_ERROR, "wrong sub-module id in vcmd_core_array[%d].submodule_cfg[%d]\n",
							  i, k);
				}
			}

			vcmd_mgr->subsys_num++;
		}
	}
	vcmd_klog(LOGLVL_CONFIG, "%d VCMD cores found\n", vcmd_mgr->subsys_num);
}

/**
 * @brief get submodule offset in status buffer
 */
static void get_submodule_offset_in_status_buf(struct vcmd_subsys_info *subsys,
			struct config_parameter *param)
{
	u16 offset;
	u32 size;

	param->status_main_addr = 0;
	size = ALIGN_64(subsys->io_size[SUB_MOD_MAIN]);
	offset = param->status_main_addr + size;

	if (subsys->reg_off[SUB_MOD_L2CACHE] != 0xffff) {
		param->status_L2Cache_addr = offset;
		size = ALIGN_64(subsys->io_size[SUB_MOD_L2CACHE]);
		offset += size;
	}
	if (subsys->reg_off[SUB_MOD_DEC400] != 0xffff) {
		param->status_dec400_addr = offset;
		size = ALIGN_64(subsys->io_size[SUB_MOD_DEC400]);
		offset += size;
	}
	if (subsys->reg_off[SUB_MOD_MMU0] != 0xffff) {
		param->status_MMU_addr[0] = offset;
		size = ALIGN_64(subsys->io_size[SUB_MOD_MMU0]);
		offset += size;
	}
	if (subsys->reg_off[SUB_MOD_MMU1] != 0xffff) {
		param->status_MMU_addr[1] = offset;
		size = ALIGN_64(subsys->io_size[SUB_MOD_MMU1]);
		offset += size;
	}
	if (subsys->reg_off[SUB_MOD_AXIFE0] != 0xffff) {
		param->status_axife_addr[0] = offset;
		size = ALIGN_64(subsys->io_size[SUB_MOD_AXIFE0]);
		offset += size;
	}
	if (subsys->reg_off[SUB_MOD_AXIFE1] != 0xffff) {
		param->status_axife_addr[1] = offset;
		size = ALIGN_64(subsys->io_size[SUB_MOD_AXIFE1]);
		offset += size;
	}
	if (subsys->reg_off[SUB_MOD_UFBC] != 0xffff) {
		param->status_ufbc_addr = offset;
		size = ALIGN_64(subsys->io_size[SUB_MOD_UFBC]);
		offset += size;
	}

}

/**
 * @brief store the abnormal err irq status to status buf when
 * this cmdbuf is marked as abnormal err irq
 */
static void store_abnormal_err_irq(vcmd_mgr_t *vcmd_mgr, struct cmdbuf_obj *obj)
{
	u32 *status_va = obj->status_va;
	struct vcmd_subsys_info *info;
	struct config_parameter param;
#ifdef CONFIG_XRING_VPU
	struct hantrovcmd_dev *dev;

	if (obj->core_id > 0) {
		/* should not happen */
		vcmd_klog(LOGLVL_ERROR, "%s: cmdbuf[%d] obj->core_id(%d) > 0!\n",
			__func__, obj->cmdbuf_id, obj->core_id);
		return;
	}
	dev = &vcmd_mgr->dev_ctx[obj->core_id];
	/* fuzz report */
	memset(&param, 0, sizeof(struct config_parameter));
#else
	struct hantrovcmd_dev *dev = &vcmd_mgr->dev_ctx[obj->core_id];
#endif

	info = dev->subsys_info;
	get_submodule_offset_in_status_buf(info, &param);

	if (obj->segment_polling_timeout) {
		/* store input segment polling timeout err irq */
		*(status_va + 118) |= 0x1;
		obj->segment_polling_timeout = 0;
	}

	if (obj->ufbc_decoder_err) {
		status_va += param.status_ufbc_addr / 4;
		/* store ufbc decoder err irq */
		*(status_va + 9) |= 0x1;
		obj->ufbc_decoder_err = 0;
	}
}

/**
 * @brief write core regs
 */
static void vcmd_write_core_regs(vcmd_mgr_t *vcmd_mgr, struct core_regs_wr *core)
{
	int i;
	u8 *hwregs = NULL;
	u32 sub_mod = CORE_TYPE_TO_SUB_MODULE(core->type);
	u32 offset, io_size;
	u64 tmp_reg_id;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;
	unsigned long flags;

#endif
	if (sub_mod == SUB_MOD_MAX) {
		vcmd_klog(LOGLVL_ERROR, "the sub module is not exist, please check the core type\n");
		return;
	}
#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (core->id >= MAX_VCMD_NUM) {
		vcmd_klog(LOGLVL_ERROR, "core id is %u, out of bounds", core->id);
		return;
	}
	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
#endif
	XRING_PM_LOCK(enc_dev);
	if (!XRING_POWER_IS_DESIRED(enc_dev)) {
		XRING_PM_UNLOCK(enc_dev);
		return;
	}

	hwregs = vcmd_mgr->core_array[core->id].hwregs[sub_mod];
	io_size = vcmd_mgr->core_array[core->id].io_size[sub_mod];
	/* fuzz report */
	if (!hwregs) {
		vcmd_klog(LOGLVL_ERROR, "hwregs is NULL, sub_mod=%u core_id=%u\n",
				sub_mod, core->id);
		XRING_PM_UNLOCK(enc_dev);
		return;
	}

	tmp_reg_id = core->reg_id;
	for (i = 0; i < core->reg_num; i++) {
		if (tmp_reg_id + i >= io_size / 4) {
			vcmd_klog(LOGLVL_ERROR, "reg access out of range: tmp_reg_id + i = %llu, io_size=%u\n",
					tmp_reg_id + i, io_size);
			break;
		}
		offset = (tmp_reg_id + i) * 4;
		iowrite32(core->reg_val[i], (void __iomem *)(hwregs + offset));
	}
	XRING_PM_UNLOCK(enc_dev);
}

/**
 * @brief ioctl function of vcmd driver.
 */
static long hantrovcmd_ioctl(struct file *filp, unsigned int cmd,
				 unsigned long arg)
{
	int err = 0, tmp;
	struct vcmd_priv_ctx *ctx = (struct vcmd_priv_ctx *)filp->private_data;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)ctx->vcmd_mgr;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
#endif

	_log_ioctl_cmd(cmd);

	/*
	 * extract the type and number bitfields, and don't encode
	 * wrong cmds: return ENOTTY (inappropriate ioctl) before access_ok()
	 */
	if (_IOC_TYPE(cmd) != HANTRO_IOC_MAGIC
#ifdef SUPPORT_MMU
		&& _IOC_TYPE(cmd) != HANTRO_IOC_MMU
#endif
	)
		return -ENOTTY;
	if ((_IOC_TYPE(cmd) == HANTRO_IOC_MAGIC &&
		 _IOC_NR(cmd) > HANTRO_IOC_MAXNR)
#ifdef SUPPORT_MMU
		|| (_IOC_TYPE(cmd) == HANTRO_IOC_MMU &&
		_IOC_NR(cmd) > HANTRO_IOC_MMU_MAXNR)
#endif
	)
		return -ENOTTY;

	/*
	 * the direction is a bitmask, and VERIFY_WRITE catches R/W
	 * transfers. `Type' is user-oriented, while
	 * access_ok is kernel-oriented, so the concept of "read" and
	 * "write" is reversed
	 */
	if (_IOC_DIR(cmd) & _IOC_READ)
#if KERNEL_VERSION(5, 0, 0) <= LINUX_VERSION_CODE
		err = !access_ok((void *)arg, _IOC_SIZE(cmd));
#else
		err = !access_ok(VERIFY_WRITE, (void __user *)arg, _IOC_SIZE(cmd));
#endif
	else if (_IOC_DIR(cmd) & _IOC_WRITE)
#if KERNEL_VERSION(5, 0, 0) <= LINUX_VERSION_CODE
		err = !access_ok((void *)arg, _IOC_SIZE(cmd));
#else
		err = !access_ok(VERIFY_READ, (void __user *)arg, _IOC_SIZE(cmd));
#endif
	if (err)
		return -EFAULT;

	switch (cmd) {
	case HANTRO_IOCH_GET_VCMD_ENABLE: {
		__put_user(1, (unsigned long __user *)arg);
		break;
	}

	case HANTRO_IOCH_GET_MMU_ENABLE: {
		__put_user(vcmd_mgr->mmu_enable, (unsigned int __user  *)arg);
		break;
	}

	case HANTRO_IOCH_WRITE_CORE_REGS: {
		struct core_regs_wr core;

		tmp = copy_from_user(&core, (struct core_regs_wr __user *)arg,
					 sizeof(struct core_regs_wr));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %i\n", tmp);
			return -EFAULT;
		}
#ifdef CONFIG_XRING_VPU
		/* fuzz report */
		if (core.type >= CORE_MAX) {
			vcmd_klog(LOGLVL_ERROR, "core.type(%u) >= CORE_MAX(%u)\n", core.type, CORE_MAX);
			return -EINVAL;
		}
		/* fuzz report */
		if (core.reg_num >= CORE_REGS_WR_NUM) {
			vcmd_klog(LOGLVL_ERROR, "core.reg_num(%u) >= CORE_REGS_WR_NUM(%u)\n", core.reg_num, CORE_REGS_WR_NUM);
			return -EINVAL;
		}
		/* fuzz report */
		if (core.id >= MAX_VCMD_NUM) {
			vcmd_klog(LOGLVL_ERROR, "core.id(%u) >= MAX_VCMD_NUM(%u)\n", core.id, MAX_VCMD_NUM);
			return -EINVAL;
		}
#endif
		vcmd_write_core_regs(vcmd_mgr, &core);
		break;
	}

	case HANTRO_IOCH_GET_CMDBUF_PARAMETER: {
		struct cmdbuf_mem_parameter mem;
#ifdef CONFIG_XRING_VPU
		/* fuzz report */
		memset(&mem, 0, sizeof(struct cmdbuf_mem_parameter));
#endif

		vcmd_klog(LOGLVL_FLOW, " VCMD GET_CMDBUF_PARAMETER\n");
		mem.cmd_unit_size = SLOT_SIZE_CMDBUF;
		mem.status_unit_size = SLOT_SIZE_STATUSBUF;
		mem.reg_unit_size = SLOT_SIZE_REGBUF;
		mem.cmd_total_size = vcmd_mgr->mem_vcmd.size;
		mem.reg_total_size = vcmd_mgr->mem_regs.size;
		mem.status_total_size = vcmd_mgr->mem_status.size;
		mem.status_phy_addr = vcmd_mgr->mem_status.pa;
		mem.cmd_phy_addr = vcmd_mgr->mem_vcmd.pa;
		mem.reg_phy_addr = vcmd_mgr->mem_regs.pa;
#ifdef CONFIG_XRING_VPU
		mem.cmd_virt_addr = NULL;
#endif
		if (vcmd_mgr->mmu_enable) {
			mem.status_hw_addr = vcmd_mgr->mem_status.mmu_ba;
			mem.cmd_hw_addr = vcmd_mgr->mem_vcmd.mmu_ba;
			mem.reg_hw_addr = vcmd_mgr->mem_regs.mmu_ba;
		} else {
			mem.status_hw_addr = vcmd_mgr->mem_status.pa - vcmd_mgr->pa_trans_offset;
			mem.cmd_hw_addr = vcmd_mgr->mem_vcmd.pa - vcmd_mgr->pa_trans_offset;
			mem.reg_hw_addr = vcmd_mgr->mem_regs.pa - vcmd_mgr->pa_trans_offset;
		}
		mem.base_ddr_addr = vcmd_mgr->pa_trans_offset;
		tmp = copy_to_user((struct cmdbuf_mem_parameter __user *)arg, &mem,
				 sizeof(struct cmdbuf_mem_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %i\n", tmp);
			return -EFAULT;
		}
		break;
	}
	case HANTRO_IOCH_GET_VCMD_PARAMETER: {
		int i;
		struct config_parameter param;
		struct proc_obj *po = NULL;
		u16 m_type;
		struct hantrovcmd_dev *dev;
		struct vcmd_subsys_info *info = NULL;

		vcmd_klog(LOGLVL_FLOW, " VCMD get vcmd config parameter\n");
		tmp = copy_from_user(&param, (struct config_parameter __user *)arg,
					 sizeof(struct config_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %i\n", tmp);
			return -EFAULT;
		}
#ifdef CONFIG_XRING_VPU
		/* fuzz report */
		if (param.module_type >= MAX_VCMD_TYPE) {
			vcmd_klog(LOGLVL_ERROR, "param.module_type(%u) > MAX_VCMD_TYPE(%u)\n", param.module_type, MAX_VCMD_TYPE);
			return -EINVAL;
		}
#endif
		po = (struct proc_obj *)ctx->po;
		if (!po) {
			vcmd_klog(LOGLVL_ERROR, "%s: not find process obj!\n", __func__);
			return -1;
		}
		//spin_lock(&po->spinlock);
		po->module_type = param.module_type;
		m_type = param.module_type;
		//spin_unlock(&po->spinlock);
		if (vcmd_mgr->module_mgr[m_type].num) {
			dev = vcmd_mgr->module_mgr[m_type].dev[0];
			info = dev->subsys_info;
			param.submodule_main_addr = info->reg_off[SUB_MOD_MAIN];
			param.submodule_L2Cache_addr = info->reg_off[SUB_MOD_L2CACHE];
			param.submodule_dec400_addr = info->reg_off[SUB_MOD_DEC400];
			param.submodule_MMU_addr[0] = info->reg_off[SUB_MOD_MMU0];
			param.submodule_MMU_addr[1] = info->reg_off[SUB_MOD_MMU1];
			param.submodule_axife_addr[0] = info->reg_off[SUB_MOD_AXIFE0];
			param.submodule_axife_addr[1] = info->reg_off[SUB_MOD_AXIFE1];
			param.submodule_ufbc_addr = info->reg_off[SUB_MOD_UFBC];
			param.vcmd_hw_version_id = dev->hw_version_id;
			param.vcmd_core_num = vcmd_mgr->module_mgr[m_type].num;
			//get priority of vcmd
			for (i = 0; i < vcmd_mgr->module_mgr[m_type].num; i++)
				param.vcmd_priority[i] =
					vcmd_mgr->module_mgr[m_type].dev[i]->subsys_info->vcmd_priority;
			get_submodule_offset_in_status_buf(info, &param);
		} else {
			param.submodule_main_addr = 0xffff;
			param.submodule_dec400_addr = 0xffff;
			param.submodule_L2Cache_addr = 0xffff;
			param.submodule_MMU_addr[0] = 0xffff;
			param.submodule_MMU_addr[1] = 0xffff;
			param.submodule_axife_addr[0] = 0xffff;
			param.submodule_axife_addr[1] = 0xffff;
			param.submodule_ufbc_addr = 0xffff;
			param.vcmd_core_num = 0;
			param.vcmd_hw_version_id = HW_ID_1_0_C;
			for (i = 0; i < vcmd_mgr->subsys_num; i++)
				param.vcmd_priority[i] = 0;
		}


		tmp = copy_to_user((struct config_parameter __user *)arg, &param,
				 sizeof(struct config_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %i\n", tmp);
			return -EFAULT;
		}
		break;
	}
	case HANTRO_IOCH_RESERVE_CMDBUF: {
		long ret;
		struct exchange_parameter param;
		struct proc_obj *po = _GET_PO(filp);

		tmp = copy_from_user(&param, (struct exchange_parameter __user *)arg,
					 sizeof(struct exchange_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %i\n", tmp);
			return -EFAULT;
		}
		ret = reserve_cmdbuf(vcmd_mgr, po, &param);
		if (ret == 0) {
#ifdef CONFIG_XRING_VPU
			vcmd_klog(LOGLVL_FLOW, " VCMD Reserve CMDBUF %d\n", param.cmdbuf_id);
#endif
			tmp = copy_to_user((struct exchange_parameter __user *)arg,
					 &param,
					 sizeof(struct exchange_parameter));
			if (tmp) {
				vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %i\n", tmp);
				return -EFAULT;
			}
#ifdef CONFIG_XRING_VPU
		} else
			vcmd_klog(LOGLVL_FLOW, " VCMD Reserve CMDBUF failed.\n");
		vcmd_klog(LOGLVL_FLOW, " VCMD Reserve CMDBUF %d sizeof(xxx)%lu\n", param.cmdbuf_id, sizeof(struct exchange_parameter));
#else
		}
		vcmd_klog(LOGLVL_FLOW, " VCMD Reserve CMDBUF %d\n", param.cmdbuf_id);
#endif
		return ret;
	}

	case HANTRO_IOCH_LINK_RUN_CMDBUF: {
		struct exchange_parameter param;
		long retVal;
		struct proc_obj *po = _GET_PO(filp);

		tmp = copy_from_user(&param, (struct exchange_parameter __user *)arg,
					 sizeof(struct exchange_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_from_user failed, returned %i\n", tmp);
			return -EFAULT;
		}

		vcmd_klog(LOGLVL_CONFIG, "VCMD link and run CMDBUF %d\n", param.cmdbuf_id);
		retVal = link_and_run_cmdbuf(vcmd_mgr, po, &param);
		tmp = copy_to_user((struct exchange_parameter __user *)arg, &param,
				 sizeof(struct exchange_parameter));
		if (tmp) {
			vcmd_klog(LOGLVL_ERROR, "copy_to_user failed, returned %i\n", tmp);
			return -EFAULT;
		}
		return retVal;
	}

	case HANTRO_IOCH_WAIT_CMDBUF: {
		u16 cmdbuf_id;
		long tmp;
		struct proc_obj *po = _GET_PO(filp);
		struct cmdbuf_obj *obj;


		__get_user(cmdbuf_id, (u16 __user *)arg);
		/*high 16 bits are core id, low 16 bits are cmdbuf_id*/

		vcmd_klog(LOGLVL_FLOW, "VCMD wait for CMDBUF %d start.\n", cmdbuf_id);

		//TODO
		tmp = wait_cmdbuf_ready(vcmd_mgr, po, cmdbuf_id, &cmdbuf_id);
		if (tmp >= 0) {
			/* workaround:
			 * if occured abnormal err irq, store the irq status to status buf
			 */
			obj = &vcmd_mgr->objs[cmdbuf_id];
			if (vcmd_mgr->dev_ctx[obj->core_id].hw_build_id == WA_BUILD_ID_2_1_1_5)
				store_abnormal_err_irq(vcmd_mgr, obj);

			__put_user(cmdbuf_id, (u16 __user *)arg);

#ifdef CONFIG_XRING_VPU
			if (enc_dev->pm_ops && enc_dev->pm->runtime.enable)
				enc_dev->pm_ops->pm_runtime_put(vcmd_mgr);
			vcmd_klog(LOGLVL_INFO, "VCMD wait for CMDBUF %d finishing.\n", cmdbuf_id);
#endif
			return tmp; //return core_id
		} else {
			return -1;
		}

		break;
	}
	case HANTRO_IOCH_RELEASE_CMDBUF: {
		u16 cmdbuf_id;
		struct proc_obj *po = _GET_PO(filp);

		__get_user(cmdbuf_id, (u16 __user *)arg);
		/*16 bits are cmdbuf_id*/

		vcmd_klog(LOGLVL_FLOW, "VCMD release CMDBUF\n");

		release_cmdbuf(vcmd_mgr, po, cmdbuf_id);
		return 0;
	}

	default: {
#ifdef SUPPORT_MMU
		if (_IOC_TYPE(cmd) == HANTRO_IOC_MMU)
			return MMUIoctl(cmd, filp, arg, vcmd_mgr->g_mmu);
#endif
	}
	}
	return 0;
}

/**
 * @brief open hantro vcmd device.
 */
static int hantrovcmd_open(struct inode *inode, struct file *filp)
{
	vcmd_mgr_t *vcmd_mgr;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev;
	int ret = 0;
#else
	struct hantroenc_dev *enc_dev;
#endif
	struct proc_obj *po = NULL;

	struct vcmd_priv_ctx *ctx = NULL;

#ifdef CONFIG_XRING_VPU
	enc_dev = container_of(inode->i_cdev, struct xring_venc_dev, cdev);
#else
	enc_dev = container_of(inode->i_cdev, struct hantroenc_dev, cdev);
#endif
	if (!enc_dev || !enc_dev->priv_data) {
		vcmd_klog(LOGLVL_ERROR, "Get enc_dev failed, enc_dev %p!\n", enc_dev);
		return -EINVAL;
	}

	ctx = vmalloc(sizeof(struct vcmd_priv_ctx));
	if (!ctx) {
		vcmd_klog(LOGLVL_ERROR, "Create vcmd private context failed!\n");
		return -EINVAL;
	}
	memset(ctx, 0, sizeof(struct vcmd_priv_ctx));

	filp->private_data = (void *)ctx;
	ctx->vcmd_mgr = (void *)enc_dev->priv_data;
	vcmd_mgr = (vcmd_mgr_t *)ctx->vcmd_mgr;
#if defined CONFIG_XRING_VPU && defined CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	if (xring_venc_inc_ref(ctx->vcmd_mgr)) {
		vfree(ctx);
		return -ENOMEM;
	}
#endif
#ifdef CONFIG_SLC_ENABLE
	slc_enable(ENC_PART_ID);
#endif
#ifdef SUPPORT_DBGFS
	/* for debugfs */
	_dbgfs_init_ctx(ctx->vcmd_mgr, 1);
#endif

	po = create_process_object();
	if (!po) {
		vcmd_klog(LOGLVL_ERROR, "Create process object failed!\n");
		vfree(ctx);
		return -EINVAL;
	}
	po->filp = filp;
	po->module_type = vcmd_mgr->core_array[0].sub_module_type;
	ctx->po = (void *)po;

#ifdef SUPPORT_48PA_MMU
	if (vcmd_mgr->mmu_enable) {
		int ret = MMUCreatePageTable(vcmd_mgr->g_mmu, filp);

		if (ret < 0) {
			vcmd_klog(LOGLVL_ERROR, "MMU Create page table failed!\n");
			return -EINVAL;
		}
#ifdef MMU_PAGE_TABLE_SWITCH
		if (ret != MMU_STATUS_PT_EXIST)
			vcmd_mmu_kernel_map(vcmd_mgr, filp);
#endif
	}
#endif

#ifdef CONFIG_XRING_VPU
	if (enc_dev->pm_ops) {
		ret = enc_dev->pm_ops->pm_inst_get(enc_dev->pm);
		if (ret) {
			vcmd_klog(LOGLVL_ERROR, "instance power get failed, ret %d!\n", ret);
			return ret;
		}
	}
#else
#ifdef CONFIG_ENC_PM
	hantroenc_pm_runtime_get(vcmd_mgr->dev);
#endif
#endif // CONFIG_XRING_VPU
	vcmd_klog(LOGLVL_FLOW, "dev opened\n");
	vcmd_klog(LOGLVL_FLOW, "process obj %p for filp opened %p\n", (void *)po, (void *)filp);
	return 0;
}

/**
 * @brief release hantro vcmd device.
 */
static int hantrovcmd_release(struct inode *inode, struct file *filp)
{
	struct vcmd_priv_ctx *ctx = (struct vcmd_priv_ctx *)filp->private_data;
	vcmd_mgr_t *vcmd_mgr = NULL;
	struct proc_obj *po;
	struct hantrovcmd_dev *dev = NULL;
	bi_list *list;
	bi_list_node *node;
	struct cmdbuf_obj *obj;

	u32 module_type;
	u32 i;
	int module_sem_ret = -1, work_sem_ret = -1;
	u32 has_work_node;
	int vcmd_aborted;
	u32 abort_cmdbuf_id;
	unsigned long flags;
#ifdef CONFIG_XRING_VPU
	int ret = 0;
	int find;
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = container_of(inode->i_cdev, struct xring_venc_dev, cdev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}

	vcmd_mgr = (vcmd_mgr_t *)ctx->vcmd_mgr;
	if (!vcmd_mgr) {
		vcmd_klog(LOGLVL_ERROR, "invalid vcmd_mgr:%p\n", vcmd_mgr);
		return -EINVAL;
	}
#endif

	vcmd_klog(LOGLVL_FLOW, "%s process %p start release\n", __func__, (void *)filp);
	po = (struct proc_obj *)ctx->po;
	if (!po) {
		vcmd_klog(LOGLVL_ERROR, "%s: not find process obj!\n", __func__);
		vfree(ctx);
		return -1;
	}

	module_type = po->module_type;

#ifdef CONFIG_XRING_VPU
	/* fuzz report */
	if (module_type >= MAX_VCMD_TYPE) {
		vcmd_klog(LOGLVL_ERROR, "m_type(%u) > MAX_VCMD_TYPE(%u)\n", module_type, MAX_VCMD_TYPE);
		goto out;
	}

	if (!vcmd_mgr->module_mgr[module_type].sem.wait_list.prev &&
		!vcmd_mgr->module_mgr[module_type].sem.wait_list.next) {
		vcmd_klog(LOGLVL_ERROR, "semaphore has not been initialized\n");
		goto out;
	}
#endif

	module_sem_ret = down_killable(&vcmd_mgr->module_mgr[module_type].sem);
	if (module_sem_ret)
		goto out;

	//remove nodes in dev->work_list
	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		if (dev == NULL || dev->hwregs == NULL)
			continue;

		list = &dev->work_list;

		has_work_node = 0;
		vcmd_aborted = 0;
		work_sem_ret = down_killable(&dev->work_sem);
		if (work_sem_ret)
			goto out;
		node = list->head;
		while (node) {
			obj = (struct cmdbuf_obj *)node->data;
			if (obj->po == po) {
				has_work_node = 1;
				break;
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
#ifdef CONFIG_XRING_VPU
			ret = vcmd_abort(vcmd_mgr, dev, &abort_cmdbuf_id);
			spin_lock_irqsave(dev->spinlock, flags);
			if (ret == -ERESTARTSYS) {
				vcmd_klog(LOGLVL_ERROR, "vcmd abort timeout, dev->state %d\n", dev->state);
				vcmd_aborted = -1;
			} else if (dev->state != VCMD_STATE_IDLE &&
				dev->state != VCMD_STATE_POWER_OFF) {
				/* vcmd abort failed, then will continue to process the nodes in work_list
				 * and do re-power sub-system
				 */
				vcmd_klog(LOGLVL_ERROR, "dev [%d] is not aborted as expected.", dev->core_id);
				vcmd_aborted = -1;
			} else {
				vcmd_aborted = 1;
			}
#else
			vcmd_abort(vcmd_mgr, dev, &abort_cmdbuf_id);
			spin_lock_irqsave(dev->spinlock, flags);
			if (dev->state != VCMD_STATE_IDLE &&
				dev->state != VCMD_STATE_POWER_OFF) {
				/* vcmd abort failed, then will continue to process the nodes in work_list
				 * and do re-power sub-system
				 */
				vcmd_klog(LOGLVL_ERROR, "dev [%d] is not aborted as expected.", dev->core_id);
				vcmd_aborted = -1;
			} else {
				vcmd_aborted = 1;
			}
#endif
		}
		spin_unlock_irqrestore(dev->spinlock, flags);

		work_sem_ret = down_killable(&dev->work_sem);
		if (work_sem_ret)
			goto out;
		node = list->head;
		while (node) {
			obj = (struct cmdbuf_obj *)node->data;
			vcmd_klog(LOGLVL_FLOW, "Process %p release: checking cmdbuf %d of process %p\n",
				filp, obj->cmdbuf_id, obj->filp);
			if (obj->po == po || obj->cmdbuf_need_remove) {
				return_process_resource(obj->po, obj);
				dev_remove_job2(vcmd_mgr, dev, node);
			}
			node = node->next;
		}
		up(&dev->work_sem);

		vcmd_klog(LOGLVL_FLOW, "Restart dev[%d].\n", dev->core_id);
		if (vcmd_aborted == 1) {
			vcmd_start2(dev, 0);
		} else if (vcmd_aborted == -1) {
			vcmd_klog(LOGLVL_ERROR, "vcmd abort failed, please re-power sub-system\n");
			/*re-power sub-system*/
#ifdef CONFIG_XRING_VPU
			XRING_PM_LOCK(enc_dev);
			if (enc_dev->pm_ops && enc_dev->pm_ops->pm_hw_reset) {
				ret = enc_dev->pm_ops->pm_hw_reset(enc_dev->dev);
				if (ret)
					vcmd_klog(LOGLVL_ERROR, "Fail to reset venc, ret %d, dev->state %d\n",
							ret, dev->state);
			}
			vcmd_start2(dev, 0);
			XRING_PM_UNLOCK(enc_dev);
			vcmd_klog(LOGLVL_WARNING, "reset hardware success, ret %d, dev->state %d\n",
					ret, dev->state);
#endif
		}
	}

#ifdef CONFIG_XRING_VPU
	/* fuzz report */
out:
	// remove cmdbuf reserved but not in work_list
	for (i = 0; i < SLOT_NUM_CMDBUF; i++) {
		obj = &vcmd_mgr->objs[i];
		if (obj->po != po)
			continue;
		if (obj->core_id == 0) {
			find = xring_check_vcmdbuf_in_worklist(obj, vcmd_mgr);
			if (find) {
				vcmd_klog(LOGLVL_WARNING, "cmdbuf %d maybe in worklist or encountering a problem(%d).\n",
					obj->cmdbuf_id, find);
				continue;
			}
		}
		/*
		 * The fuzz test dev may be NULL.
		 * O1 and O3 platforms only have Core ID 0.
		 */
		if (!dev)
			dev = &vcmd_mgr->dev_ctx[0];
		return_process_resource(obj->po, obj);
		spin_lock(dev->po_spinlock);
		return_cmdbuf(vcmd_mgr, i);
		spin_unlock(dev->po_spinlock);
	}

	if (enc_dev->clk_ops)
		enc_dev->clk_ops->clk_mgr_remove_owner((void *)vcmd_mgr, (void *)po);

#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	xring_venc_dec_ref(vcmd_mgr);
#endif // CONFIG_XRING_VCMD_BUFFER_OPTIMIZE

#ifdef CONFIG_SLC_ENABLE
	mutex_lock(&vcmd_mgr->reg_buf_lock);
	if (atomic_read(&vcmd_mgr->ref_count) == 0)
		slc_bypass(ENC_PART_ID);
	mutex_unlock(&vcmd_mgr->reg_buf_lock);
#endif
#else
	// remove cmdbuf reserved but not in work_list
	for (i = 0; i < SLOT_NUM_CMDBUF; i++) {
		obj = &vcmd_mgr->objs[i];
		if (obj->po == po) {
#ifdef CONFIG_XRING_ENC_WFD_ENABLE
			// when abnormal exit, check and release slice table
			if (enc_dev->wfd_ops && enc_dev->wm->slice_info[i].slice_mode)
				enc_dev->wfd_ops->release_slice_table(enc_dev->wm, i);
#endif
			return_process_resource(obj->po, obj);
			return_cmdbuf(vcmd_mgr, i);
		}
	}

out:
#endif // CONFIG_XRING_VPU


	vcmd_klog(LOGLVL_FLOW, "process obj %p for filp to be removed: %p\n",
			(void *)po, (void *)po->filp);
#ifdef SUPPORT_MMU
	MMURelease(vcmd_mgr->g_mmu, filp);
#endif
	free_process_object(ctx->po);
	ctx->po = NULL;
	vfree(ctx);
	if (module_sem_ret == 0)
		up(&vcmd_mgr->module_mgr[module_type].sem);

#ifdef CONFIG_XRING_VPU
	/*
	 * if daemon exit by signal abnormally, state of core maybe power_on,
	 * in this situation, we must power off venc core to avoid leakage after
	 * release last one encoder instance.
	 */
	if (enc_dev->pm_ops) {
		if (enc_dev->pm->runtime.enable)
			enc_dev->pm_ops->pm_runtime_put(vcmd_mgr);
		enc_dev->pm_ops->pm_inst_put(enc_dev->pm);
	}
#else
#ifdef CONFIG_ENC_PM
	hantroenc_pm_runtime_put(vcmd_mgr->dev);
#endif
#endif // CONFIG_XRING_VPU

	if (work_sem_ret == 0)
		return 0;
	else
		return -ERESTARTSYS;
}

/**
 * vm_ops
 */
static const struct vm_operations_struct hantrovcmd_vm_ops = {
#ifdef CONFIG_HAVE_IOREMAP_PROT
	.access = generic_access_phys
#endif
};

/**
 * @brief mmap to mem-pool of vcmd device.
 */
#define IN_MEM_RANGE(mem, s, e) ((s) >= (mem).pa && \
								 (e) <= ((mem).pa + (mem).size))

#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_SUPPORT_SMMU)
static int xring_venc_vcmd_mmap(struct file *filp, struct vm_area_struct *vma)
{
	size_t size = vma->vm_end - vma->vm_start;
	int ret = 0;
	unsigned long offset = vma->vm_pgoff << PAGE_SHIFT;
	struct vcmd_priv_ctx *ctx = (struct vcmd_priv_ctx *)filp->private_data;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)ctx->vcmd_mgr;

	vcmd_klog(LOGLVL_VERBOSE, "%08lx-%08lx -> %08lx, %s\n",
		   (long)(vma->vm_pgoff << PAGE_SHIFT),
		   (long)(vma->vm_pgoff << PAGE_SHIFT) + (int)(size),
		   (long)vma->vm_start,
		   (filp->f_flags & O_SYNC) ? "uncached" : "cached");

		/* check if offset validity */
#ifdef CONFIG_XRING_VPU
	if (offset + size < offset ||
		offset + size < size ||
		offset + size > VCMDBUF_TOTAL_SIZE) {
#else
	if (offset + size > VCMDBUF_TOTAL_SIZE) {
#endif
		vcmd_klog(LOGLVL_ERROR, "invalid offset or size parameters.\n");
		return -EINVAL;
	}

	// support only uncached mode
	vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);

	ret = remap_pfn_range(vma, vma->vm_start,
		(vcmd_mgr->mem_vcmd.mmap_pa >> PAGE_SHIFT) + vma->vm_pgoff,
		size, vma->vm_page_prot);
	if (ret != 0) {
		vcmd_klog(LOGLVL_ERROR, "remap_pfn_range() failed.\n");
		goto err_out;
	}

	return 0;

err_out:
	return ret;
}
#endif // CONFIG_XRING_VPU && CONFIG_XRING_SUPPORT_SMMU

static int hantrovcmd_mmap(struct file *filp, struct vm_area_struct *vma)
{
	struct vcmd_priv_ctx *ctx = (struct vcmd_priv_ctx *)filp->private_data;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)ctx->vcmd_mgr;
	size_t size = vma->vm_end - vma->vm_start;
	int ret = 0;
	unsigned long start = 0, end = 0;
	int matched = 0;

	vcmd_klog(LOGLVL_FLOW, "%s %08lx-%08lx -> %08lx, %s\n", __func__,
		   (long)(vma->vm_pgoff << PAGE_SHIFT),
		   (long)(vma->vm_pgoff << PAGE_SHIFT) + (int)(size),
		   (long)vma->vm_start,
		   (filp->f_flags & O_SYNC) ? "uncached" : "cached");

	start = vma->vm_pgoff << PAGE_SHIFT;
	end = start + size;

	matched |= IN_MEM_RANGE(vcmd_mgr->mem_status, start, end);
	matched |= IN_MEM_RANGE(vcmd_mgr->mem_vcmd, start, end);
	matched |= IN_MEM_RANGE(vcmd_mgr->mem_regs, start, end);

	if (matched == 0) {
		vcmd_klog(LOGLVL_ERROR, "Invalid adress %08lx-%08lx\n", start, end);
		return -EINVAL;
	}

	// support only uncached mode
	vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);
	/* if the noncached page attribute does not work(bus error) on your env,
	 * please set it as writecombine.
	 */
	//vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);

	vma->vm_ops = &hantrovcmd_vm_ops;

	ret = remap_pfn_range(vma, vma->vm_start, vma->vm_pgoff, size,
		  vma->vm_page_prot);
	if (ret != 0) {
		vcmd_klog(LOGLVL_ERROR, "remap_pfn_range() failed.\n");
		goto err_out;
	}

	return 0;

err_out:
	return ret;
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
	/* abnormal interrupt source from VCE */
	if (intr_src & ENC_ABN_IRQ_MASK)
		process_vce_abn_irq(vcmd_mgr, dev, obj);
	/* workaround:
	 * abnormal interrupt source from UFBC
	 */
	if (dev->hw_build_id == WA_BUILD_ID_2_1_1_5 && (intr_src & UFBC_ABN_IRQ_MASK))
		process_ufbc_abn_irq(vcmd_mgr, dev, obj);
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
static int isr_process_node(vcmd_mgr_t *vcmd_mgr, bi_list_node *node,
							u32 exe_status)
{
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)node->data;
#ifdef CONFIG_XRING_VPU
	struct hantrovcmd_dev *dev;
	int loglvl = LOGLVL_DEBUG;
	u64 ns, us;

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
#else
		proc_add_done_job(vcmd_mgr, obj);
#endif
#ifdef SUPPORT_DBGFS
		if (exe_status == CMDBUF_EXE_STATUS_OK) {
			_dbgfs_remove_cmdbuf(dev->dbgfs_info, obj->cmdbuf_id);
			_dbgfs_record_vce_cycles(dev->dbgfs_info, obj->cmdbuf_id,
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
 * @brief continue to process finished cmdbuf nodes, avoid the cmdbuf finished but won't trigeger ISR
 */
static int _has_finished_node(struct hantrovcmd_dev *dev, u16 prev_id)
{
	u16 id;

	if (!dev->reg_mem_va)
		return SLOT_NUM_CMDBUF;

	id = *(dev->reg_mem_va + REG_ID_CMDBUF_EXE_ID);
	if (id == prev_id)
		return SLOT_NUM_CMDBUF;

	return id;
}

static int isr_process_finished_nodes(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev,
					u16 prev_id)
{
	u16 curr_id;
	bi_list_node *node, *curr_node;
	struct cmdbuf_obj *curr_obj;
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
	struct xring_venc_dev *enc_dev = dev_get_drvdata(vcmd_mgr->dev);
#endif

	XRING_REGBUF_LOCK(vcmd_mgr);
	curr_id = _has_finished_node(dev, prev_id);
	XRING_REGBUF_UNLOCK(vcmd_mgr);
	if (curr_id >= SLOT_NUM_CMDBUF)
		return -1;

	vcmd_klog(LOGLVL_BRIEF, "%s current cmdbuf id is %u.\n", __func__, curr_id);
	curr_node = &vcmd_mgr->nodes[curr_id];
	curr_obj = &vcmd_mgr->objs[curr_id];

	if (curr_obj->cmdbuf_run_done == 0) {
		node = dev->work_list.head;
		while (node) {
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
			curr_obj = (struct cmdbuf_obj *)node->data;
			if (curr_obj && enc_dev->wfd_ops) {
				enc_dev->wfd_ops->process_slice_size(enc_dev->wm, curr_obj->cmdbuf_id,
						SEND_SLICE_FRAME_READY, dev->subsys_info->hwregs[SUB_MOD_MAIN]);
				_vcmd_kthread_wakeup(vcmd_mgr);
			}
#endif
			isr_process_node(vcmd_mgr, node, CMDBUF_EXE_STATUS_OK);
			if (node == curr_node)
				break;
			node = node->next;
		}
	}
	return 0;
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
	struct xring_venc_dev *enc_dev = NULL;
	int loglvl = LOGLVL_DEBUG;
	u64 ns, us;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return;
	}
	/* Check the time taken from the top half to the bottom half */
	dev->bottom_half_start = ktime_get();
	ns = ktime_to_ns(ktime_sub(dev->bottom_half_start, dev->top_half_start));
	us = ns / NSEC_PER_USEC;
	if (us >= THRESHOLD_US)
		loglvl = LOGLVL_WARNING;
	vcmd_klog(loglvl, "venc th->bh take (%llu)us.\n", us);

	XRING_PM_LOCK(enc_dev);
#endif
	XRING_REGBUF_LOCK(vcmd_mgr);
	spin_lock_irqsave(dev->spinlock, flags);

	irq_status = dev->reg_mirror[VCMD_REGISTER_INT_STATUS_OFFSET / 4];
	dev->reg_mirror[VCMD_REGISTER_INT_STATUS_OFFSET / 4] = 0;

	if (!(irq_status & VCMD_IRQ_ABORT))
		enc_dev->wdt_trigger_count = 0;

	if (!XRING_POWER_IS_DESIRED(enc_dev)) {
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_REGBUF_UNLOCK(vcmd_mgr);
		XRING_PM_UNLOCK(enc_dev);
		return;
	}
	// get current node/obj/id
	curr_node = vcmd_get_exec_node(dev, irq_status);
	if (!curr_node) {
		vcmd_klog(LOGLVL_ERROR, "%s failed to get executing node!!\n",
				  __func__);
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_REGBUF_UNLOCK(vcmd_mgr);
		XRING_PM_UNLOCK(enc_dev);
		return;
	}
	curr_obj = (struct cmdbuf_obj *)curr_node->data;
	curr_id = curr_obj->cmdbuf_id;

	if (dev->abn_irq_schedule) {
		if (dev->abn_irq_schedule & ABN_IRQ_SCHEDULE_SLICE_RDY) {
			dev->abn_irq_schedule &= (~ABN_IRQ_SCHEDULE_SLICE_RDY);
			/* intenal testing can open the comment */
			//curr_obj->slice_run_done = 1;
			hook_process_vce_slice_info(dev);
		}
		if (dev->abn_irq_schedule & ABN_IRQ_SCHEDULE_LINE_BUFFER_DONE) {
			dev->abn_irq_schedule &= (~ABN_IRQ_SCHEDULE_LINE_BUFFER_DONE);
			curr_obj->line_buffer_run_done = 1;
		}
		if (dev->abn_irq_schedule & ABN_IRQ_SCHEDULE_BURST_CNT_UNDERFLOW) {
			dev->abn_irq_schedule &= (~ABN_IRQ_SCHEDULE_BURST_CNT_UNDERFLOW);
			curr_obj->burst_cnt_underflow = 1;
		}
		/* intenal testing need add curr_obj->slice_run_done */
		if (curr_obj->line_buffer_run_done || curr_obj->burst_cnt_underflow)
			proc_add_done_job(vcmd_mgr, curr_obj);
	}
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_REGBUF_UNLOCK(vcmd_mgr);
	XRING_PM_UNLOCK(enc_dev);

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
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
			if (enc_dev->wfd_ops) {
				enc_dev->wfd_ops->process_slice_size(enc_dev->wm, obj->cmdbuf_id,
						SEND_SLICE_FRAME_READY, dev->subsys_info->hwregs[SUB_MOD_MAIN]);
				_vcmd_kthread_wakeup(vcmd_mgr);
			}
#endif
			isr_process_node(vcmd_mgr, node, CMDBUF_EXE_STATUS_OK);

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

	if (dev->hw_feature.vcarb_ver == VCARB_VERSION_2_0 &&
		(irq_status & VCMD_IRQ_ARBITER_RESET)) {
		// vcmd arbiter reset err
		dev->arb_reset_irq = 1;
		up(&dev->work_sem);
		return;
	}

	if (dev->hw_feature.vcarb_ver &&
		(irq_status & VCMD_IRQ_ARBITER_ERR)) {
		// vcmd arbiter err if not own arbiter
		dev->arb_err_irq = 1;
		up(&dev->work_sem);
		return;
	}

	if (dev->hw_feature.has_cmdbuf_timeout &&
			irq_status & VCMD_IRQ_CMDBUF_TIMEOUT) {
		// cmdbuf execution timeout, need do subsystem reset process
		vcmd_klog(LOGLVL_ERROR, "cmdbuf timeout, cmdbuf(%d) ", curr_id);
		dev->state = VCMD_STATE_IDLE;
		isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_CMDBUF_TIMEOUT);
		dev->kthread_actions |= KT_ACT_CMDBUF_TIMEOUT;
		up(&dev->work_sem);
		_vcmd_kthread_wakeup(vcmd_mgr);
		return;
	}

	if (irq_status & VCMD_IRQ_LASTCMD_ERR) {
		vcmd_klog(LOGLVL_ERROR, "last cmderr occured, please config last cmd as JMP or END!\n");
		// SW workaround: write bit7 to clear last cmderr(bit 8)
		XRING_PM_LOCK(enc_dev);
		if (!XRING_POWER_IS_DESIRED(enc_dev)) {
			XRING_PM_UNLOCK(enc_dev);
			return;
		}
		spin_lock_irqsave(dev->spinlock, flags);
		dev->state = VCMD_STATE_IDLE;
		if (dev->hw_feature.has_last_cmderr_bug)
			vcmd_write_reg((const void *)dev->hwregs, VCMD_REGISTER_INT_STATUS_OFFSET, 0x80);
		else
			vcmd_write_reg((const void *)dev->hwregs, VCMD_REGISTER_INT_STATUS_OFFSET, 0x100);
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(enc_dev);
		isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_LAST_CMDERR);
		up(&dev->work_sem);
		if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
			vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
			return;
		}
		//reset dev and re-start from curr node
		XRING_PM_LOCK(enc_dev);
		vcmd_start2(dev, 1);
		XRING_PM_UNLOCK(enc_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
		return;
	}

	//curr_node process
	if (irq_status & VCMD_IRQ_ABORT) {
		vcmd_klog(LOGLVL_INFO, "irq abort, curr_id %d\n", curr_id);
		TRACE_VENC_EVENT(FTRACEMASK_VCMD, hantrovcmd_isr_hw_abort, "[enc] finish frame(hw abort)", curr_id);
		//abort error
		spin_lock_irqsave(dev->spinlock, flags);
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
			isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_OK);
		} else {
			// curr node is aborted
			curr_obj->executing_status = CMDBUF_EXE_STATUS_ABORTED;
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
		dev->state = VCMD_STATE_IDLE;
		isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_BUSERR);

		/* sw workaround for AXI last transaction occured bus err, but busif
		 * module clock is closed and caused bus err signal is gated.
		 */
		if (dev->hw_feature.has_bus_err_bug) {
			u32 reg16_val;

			XRING_PM_LOCK(enc_dev);
			if (!XRING_POWER_IS_DESIRED(enc_dev)) {
				XRING_PM_UNLOCK(enc_dev);
				return;
			}
			spin_lock_irqsave(dev->spinlock, flags);
			reg16_val = vcmd_read_reg((const void *)dev->hwregs,
					VCMD_REGISTER_CONTROL_OFFSET);
			reg16_val |= (1 << 6);
			vcmd_write_reg((const void *)dev->hwregs,
					VCMD_REGISTER_CONTROL_OFFSET, reg16_val);
			reg16_val &= ~(1 << 6);
			vcmd_write_reg((const void *)dev->hwregs,
					VCMD_REGISTER_CONTROL_OFFSET, reg16_val);
			spin_unlock_irqrestore(dev->spinlock, flags);
			XRING_PM_UNLOCK(enc_dev);
		}

		/* will do futher process in kernel thread*/
		dev->kthread_actions |= KT_ACT_HW_BUS_ERR;
		//vcmd_start(dev);
		up(&dev->work_sem);
		_vcmd_kthread_wakeup(vcmd_mgr);

		return;
	}

	if (irq_status & VCMD_IRQ_TIMEOUT) {
		vcmd_klog(LOGLVL_ERROR, "irq timeout, cmdbuf(%d) ", curr_id);
		TRACE_VENC_EVENT(FTRACEMASK_VCMD, hantrovcmd_isr_hw_timeout, "[enc] hw timeout", curr_id);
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
		XRING_PM_LOCK(enc_dev);
		vcmd_start2(dev, 1);
		XRING_PM_UNLOCK(enc_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
#endif //TIMEOUT_IRQ_TIMER

		return;
	}
	if (irq_status & VCMD_IRQ_CMD_ERR) {
		vcmd_klog(LOGLVL_ERROR, "finish frame(cmd error): cmdbuf(%d) ", curr_id);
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
		XRING_PM_LOCK(enc_dev);
		vcmd_start2(dev, 0);
		XRING_PM_UNLOCK(enc_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);

		return;
	}

#ifdef SUPPORT_DBGFS
	_dbgfs_update_index(dev->dbgfs_info);
#endif

	//JMP or END interrupt
	TRACE_VENC_EVENT(FTRACEMASK_VCMD, hantrovcmd_isr_finish_success, "[enc] finish frame(success)", curr_id);
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
	if (enc_dev->wfd_ops &&
		(irq_status & VCMD_IRQ_ERR_MASK) == 0 &&
		(irq_status & VCMD_IRQ_JMP || irq_status & VCMD_IRQ_END)) {
		enc_dev->wfd_ops->process_slice_size(enc_dev->wm, curr_id,
			SEND_SLICE_FRAME_READY, dev->subsys_info->hwregs[SUB_MOD_MAIN]);
		_vcmd_kthread_wakeup(vcmd_mgr);
	}
#endif
	isr_process_node(vcmd_mgr, curr_node, CMDBUF_EXE_STATUS_OK);
	{
		/* if has finished cmdbuf nodes, continue to process them */
		isr_process_finished_nodes(vcmd_mgr, dev, curr_id);
	}

	if (irq_status & VCMD_IRQ_END) {
#ifdef TIMEOUT_IRQ_TIMER
		spin_lock_irqsave(dev->spinlock, flags);
		/* if vcmd end waited, del vcmd timeout timer */
		_vcmd_del_timer(dev, VCMD_TIMER_TIMEOUT);
		spin_unlock_irqrestore(dev->spinlock, flags);
#endif
		up(&dev->work_sem);
		if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
			vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
			return;
		}
		//end command interrupt, start next node
		XRING_PM_LOCK(enc_dev);
		vcmd_start2(dev, 0);
		XRING_PM_UNLOCK(enc_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
	} else {
#ifdef SUPPORT_WATCHDOG
		spin_lock_irqsave(dev->spinlock, flags);
		_vcmd_watchdog_feed(dev, WD_FEED_ACTIVE);
		spin_unlock_irqrestore(dev->spinlock, flags);
#endif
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
#ifdef CONFIG_XRING_VPU
	bool ret;
#endif
	u32 i;
	u8 *hwregs;
#ifdef CONFIG_XRING_VPU
	u16 curr_id;
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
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

#ifndef CONFIG_XRING_VPU
	vcmd_klog(LOGLVL_FLOW, "%s: received IRQ!\n", __func__);
	vcmd_klog(LOGLVL_FLOW, "irq_status of core[%u] is: 0x%x\n", dev->core_id, irq_status);
#endif

	vcmd_write_reg((const void *)hwregs,
						VCMD_REGISTER_INT_STATUS_OFFSET, irq_status);
	dev->reg_mirror[VCMD_REGISTER_INT_STATUS_OFFSET / 4] = irq_status;
	/* when receive irq, stop watchdog to avoid slow bottom-half scheduling
	 * triggering the watchdog, then it will be feed at bottom-half.
	 */
	_vcmd_watchdog_stop(dev);

	spin_unlock_irqrestore(dev->spinlock, flags);

#ifdef CONFIG_XRING_VPU
	vcmd_klog(LOGLVL_DEBUG, "%s: received IRQ!\n", __func__);
	vcmd_klog(LOGLVL_DEBUG, "irq_status of core[%u] is: 0x%x\n", dev->core_id, irq_status);

	/* schedule work to workqueue */
	ret = queue_work(dev->wq, &dev->_irq_work);
	if (ret)
		dev->top_half_start = ktime_get();
#else
	/* schedule work to workqueu */
	schedule_work(&dev->_irq_work);
#endif

	return IRQ_HANDLED;
}

// #ifdef CONFIG_ENC_PM
/**
 * @brief suspend for vcmd driver power management
 */
int vcmd_pm_suspend(void *handler)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)handler;
	struct hantrovcmd_dev *dev;
	u32 aborted_id;
	int i;
	unsigned long flags;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
#endif

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];

		XRING_PM_LOCK(enc_dev);
		spin_lock_irqsave(dev->spinlock, flags);
		if (dev->state == VCMD_STATE_WORKING) {
			spin_unlock_irqrestore(dev->spinlock, flags);
			XRING_PM_UNLOCK(enc_dev);

			vcmd_abort(vcmd_mgr, dev, &aborted_id);

			XRING_PM_LOCK(enc_dev);
			spin_lock_irqsave(dev->spinlock, flags);
#ifdef CONFIG_XRING_VPU
			if (dev->state != VCMD_STATE_IDLE && dev->state != VCMD_STATE_POWER_OFF) {
#else
			if (dev->state != VCMD_STATE_IDLE) {
#endif
				vcmd_klog(LOGLVL_ERROR, "suspend failed for dev [%d]. dev->state %d",
						dev->core_id, dev->state);
				spin_unlock_irqrestore(dev->spinlock, flags);
				XRING_PM_UNLOCK(enc_dev);
				return -EBUSY;
			}
		}
#ifndef CONFIG_XRING_VPU
		dev->state = VCMD_STATE_POWER_OFF;
#endif
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(enc_dev);
	}

	return 0;
}

/**
 * @brief resume for vcmd driver power management
 */
int vcmd_pm_resume(void *handler)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)handler;
	struct hantrovcmd_dev *dev;
	int i;
	unsigned long flags;
	u32 m_type;

#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;

	if (!vcmd_mgr) {
		vcmd_klog(LOGLVL_ERROR, "invalid vcmd_mgr:%p\n", vcmd_mgr);
		return -EINVAL;
	}

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
#endif

/* Xring does not need to be executed */
#ifndef CONFIG_XRING_VPU
#ifdef SUPPORT_AXIFE
	struct vcmd_subsys_info *subsys;

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		subsys = &vcmd_mgr->core_array[i];
		if (subsys->hwregs[SUB_MOD_AXIFE0])
			AXIFEEnable(subsys->hwregs[SUB_MOD_AXIFE0], 1);
		if (subsys->hwregs[SUB_MOD_AXIFE1])
			AXIFEEnable(subsys->hwregs[SUB_MOD_AXIFE1], 1);
	}
#endif
#ifdef SUPPORT_MMU
	MMUSetup(vcmd_mgr->g_mmu);
#endif
	vcmd_reset_asic(vcmd_mgr);
#endif // NOT CONFIG_XRING_VPU

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev = &vcmd_mgr->dev_ctx[i];
		m_type = dev->subsys_info->sub_module_type;
		if (down_killable(&vcmd_mgr->module_mgr[m_type].sem)) {
			vcmd_klog(LOGLVL_ERROR, "sema-down is killable!");
			return -EINTR;
		}
		XRING_PM_LOCK(enc_dev);
		spin_lock_irqsave(dev->spinlock, flags);
#ifdef CONFIG_XRING_VPU
		if (dev->state == VCMD_STATE_POWER_ON &&
				atomic_read(&enc_dev->pm->power[PD_LEVEL_0].power_count)) {
#else
		if (dev->state == VCMD_STATE_POWER_OFF) {
			dev->state = VCMD_STATE_POWER_ON;
#endif
			vcmd_start(dev);
		}
		spin_unlock_irqrestore(dev->spinlock, flags);
		XRING_PM_UNLOCK(enc_dev);
		up(&vcmd_mgr->module_mgr[m_type].sem);
	}
	return 0;
}
// #endif

/**
 * @brief VFS methods and VM operations
 */
static const struct file_operations hantrovcmd_fops = {
	.owner = THIS_MODULE,
	.open = hantrovcmd_open,
#ifdef CONFIG_XRING_VPU
	.mmap = xring_venc_vcmd_mmap,
#else
	.mmap = hantrovcmd_mmap,
#endif
	.release = hantrovcmd_release,
	.unlocked_ioctl = hantrovcmd_ioctl,
	.fasync = NULL,
};

#ifdef DTB_SUPPORT

/**
 * @brief Get device info from DTB, support 2 sub system (subsys0 = 1VCMD + 1VCX, subsys1 = 1VCMD + 1IM) only
 */
static int get_of_property(void)
{
	struct resource res;
	// int vcx_irq_num = -1;
	int vcmd_irq_num;
	struct device_node *np;
	int ret, i;
	long vcx_base = 0, vcmd_base = 0, dec400_base = 0xffff;

	/* VCX */
	np = of_find_compatible_node(NULL, NULL, VCMD_DTB_NODE_NAME);
	if (np == NULL) {
		vcmd_klog(LOGLVL_ERROR, "no VCMD info in DTB!\n");
		return -EINVAL;
	}
	ret = of_address_to_resource(np, 0, &res);
	if (ret) {
		vcmd_klog(LOGLVL_ERROR, "can't get VCMD base address from DTB. ret=%d,\n", ret);
		return -EINVAL;
	}
	vcmd_base = res.start;
	vcmd_klog(LOGLVL_CONFIG, "get VCMD base address 0x%lx\n", vcmd_base);
	vcmd_irq_num = of_irq_get_byname(np, VCMD_DTB_IRQ_NAME);
	if (vcmd_irq_num > 0)
		vcmd_klog(LOGLVL_CONFIG, "get VCMD irq number %d\n", vcmd_irq_num);

	np = of_find_compatible_node(NULL, NULL, VCX_DTB_NODE_NAME);
	if (np == NULL) {
		vcmd_klog(LOGLVL_ERROR, "can't get VCX device from DTB. ret=%d,\n", ret);
		return -EINVAL;
	}
	ret = of_address_to_resource(np, 0, &res);
	if (ret) {
		vcmd_klog(LOGLVL_ERROR, "can't get VCX base address from DTB. ret=%d,\n", ret);
		return -EINVAL;
	}
	vcx_base = res.start;
	vcmd_klog(LOGLVL_CONFIG, "get VCX base address 0x%lx\n", vcx_base);

	np = of_find_compatible_node(NULL, NULL, DEC400_DTB_NODE_NAME);
	if (np) {
		ret = of_address_to_resource(np, 0, &res);
		if (ret) {
			vcmd_klog(LOGLVL_ERROR, "can't get VCX DEC400 base address from DTB. ret=%d,\n", ret);
			return -EINVAL;
		}
		dec400_base = res.start;
		vcmd_klog(LOGLVL_CONFIG, "get VCX DEC400 base address 0x%lx\n", dec400_base);
	}

	vcmd_core_array[0].vcmd_base_addr = vcmd_base;
	vcmd_core_array[0].vcmd_irq = vcmd_irq_num;
	vcmd_core_array[0].sub_module_type = 0; /* VCE */
	for (i = 0; i < SUB_MOD_MAX; i++) {
		if (vcmd_core_array[0].submodule_cfg[i].sub_mod_id == SUB_MOD_VCMD) {
			vcmd_core_array[0].submodule_cfg[i].io_off = 0;
			vcmd_klog(LOGLVL_FLOW, "VCMD: io_off 0x%x, io_size 0x%x",
						vcmd_core_array[0].submodule_cfg[i].io_off,
						vcmd_core_array[0].submodule_cfg[i].io_size);
		} else if (vcmd_core_array[0].submodule_cfg[i].sub_mod_id == SUB_MOD_MAIN) {
			vcmd_core_array[0].submodule_cfg[i].io_off = (vcx_base - vcmd_base);
			vcmd_klog(LOGLVL_FLOW, "VCE: io_off 0x%x, io_size 0x%x",
						vcmd_core_array[0].submodule_cfg[i].io_off,
						vcmd_core_array[0].submodule_cfg[i].io_size);
		} else if (vcmd_core_array[0].submodule_cfg[i].sub_mod_id == SUB_MOD_DEC400) {
			vcmd_core_array[0].submodule_cfg[i].io_off = (dec400_base == 0xffff ? 0xffff : (dec400_base - vcmd_base));
			vcmd_klog(LOGLVL_FLOW, "DEC400: io_off 0x%x, io_size 0x%x",
						vcmd_core_array[0].submodule_cfg[i].io_off,
						vcmd_core_array[0].submodule_cfg[i].io_size);
		}
	}

#if SUBSYSTEM1
#ifdef DTB_IM_SUPPORT
	/* IM */
	np = of_find_compatible_node(NULL, NULL, IM_VCMD_DTB_NODE_NAME);
	if (np == NULL) {
		vcmd_klog(LOGLVL_ERROR, "no IM VCMD info in DTB!\n");
		return -EINVAL;
	}
	ret = of_address_to_resource(np, 0, &res);
	if (ret) {
		vcmd_klog(LOGLVL_ERROR, "can't get IM VCMD base address from DTB. ret=%d,\n", ret);
		return -EINVAL;
	}
	vcmd_base = res.start;
	vcmd_klog(LOGLVL_CONFIG, "get IM VCMD base address 0x%lx\n", vcmd_base);
	vcmd_irq_num = of_irq_get_byname(np, IM_VCMD_DTB_IRQ_NAME);
	if (vcmd_irq_num > 0)
		vcmd_klog(LOGLVL_CONFIG, "get IM VCMD irq number %d\n", vcmd_irq_num);

	np = of_find_compatible_node(NULL, NULL, IM_DTB_NODE_NAME);
	if (np == NULL) {
		vcmd_klog(LOGLVL_ERROR, "can't get IM device from DTB. ret=%d,\n", ret);
		return -EINVAL;
	}
	ret = of_address_to_resource(np, 0, &res);
	if (ret) {
		vcmd_klog(LOGLVL_ERROR, "can't get im base address from DTB. ret=%d,\n", ret);
		return -EINVAL;
	}
	vcx_base = res.start;
	vcmd_klog(LOGLVL_CONFIG, "get IM base address 0x%lx\n", vcx_base);

	vcmd_core_array[1].vcmd_base_addr = vcmd_base;
	vcmd_core_array[1].vcmd_irq = vcmd_irq_num;
	vcmd_core_array[1].sub_module_type = 1; /* IM */
	for (i = 0; i < SUB_MOD_MAX; i++) {
		if (vcmd_core_array[1].submodule_cfg[i].sub_mod_id == SUB_MOD_VCMD) {
			vcmd_core_array[1].submodule_cfg[i].io_off = 0;
			vcmd_klog(LOGLVL_FLOW, "VCMD: io_off 0x%lx, io_size 0x%lx",
						vcmd_core_array[1].submodule_cfg[i].io_off,
						vcmd_core_array[1].submodule_cfg[i].io_size);
		} else if (vcmd_core_array[1].submodule_cfg[i].sub_mod_id == SUB_MOD_MAIN) {
			vcmd_core_array[1].submodule_cfg[i].io_off = (vcx_base - vcmd_base);
			vcmd_klog(LOGLVL_FLOW, "VCE: io_off 0x%lx, io_size 0x%lx",
						vcmd_core_array[1].submodule_cfg[i].io_off,
						vcmd_core_array[1].submodule_cfg[i].io_size);
		}
	}
#endif
#endif
	return 0;
}
#endif

/* Xring override vcmd init and clean up interface set implementation */
#ifdef CONFIG_XRING_VPU
int xring_venc_parse_dts(struct platform_device *pdev)
{
#ifndef NO_DTS_TEST
	struct resource *res = NULL;
	struct device_node *np = pdev->dev.of_node;
	u32 io_size = 0;
	int vcmd_irq_flags;
	u16 axife0_size = 0;
	u16 sub_mmu_addr[2] = {0, 0};
	u16 sub_axife_addr[2] = {0, 0};

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, REG_IOMEM_NAME);
	if (!res) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "failed to get memory resource !\n");
		return -EINVAL;
	}

	vcmd_core_array[0].vcmd_base_addr = (unsigned long)res->start;
	xring_venc_klog(XRING_LOGLVL_INFO, "base addr is 0x%lx.\n", vcmd_core_array[0].vcmd_base_addr);

	vcmd_core_array[0].vcmd_irq = platform_get_irq_byname(pdev, IRQ_GET_NAME);
	if (vcmd_core_array[0].vcmd_irq < 0) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "venc vcmd_irq is %d !\n", vcmd_core_array[0].vcmd_irq);
		return -EINVAL;
	}
	xring_venc_klog(XRING_LOGLVL_INFO, "venc vcmd_irq is %d !\n", vcmd_core_array[0].vcmd_irq);

	vcmd_irq_flags = irqd_get_trigger_type(
				irq_get_irq_data(vcmd_core_array[0].vcmd_irq));

	if (of_property_read_u32(np, "io-size", &io_size)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "%s node doesn't have %s\n", np->name, "io-size");
		return -EINVAL;
	}

	vcmd_core_array[0].submodule_cfg[SUB_MOD_VCMD].io_size = io_size * ASIC_VCMD_SWREG_AMOUNT;

	if (of_property_read_u32(np, "moduletype-property", &vcmd_core_array[0].sub_module_type)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "%s node doesn't have %s\n", np->name, "moduletype-property");
		return -EINVAL;
	}
	if (of_property_read_u16(np, "main-offset", &vcmd_core_array[0].submodule_cfg[SUB_MOD_MAIN].io_off)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "%s node doesn't have %s\n", np->name, "main-offset");
		return -EINVAL;
	}
	if (of_property_read_u16(np, "dec400-offset", &vcmd_core_array[0].submodule_cfg[SUB_MOD_DEC400].io_off)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "%s node doesn't have %s\n", np->name, "dec400-offset");
		return -EINVAL;
	}
	if (of_property_read_u16(np, "l2cache-offset",
		&vcmd_core_array[0].submodule_cfg[SUB_MOD_L2CACHE].io_off)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "%s node doesn't have %s\n", np->name, "l2cache-offset");
		return -EINVAL;
	}
	if (of_property_read_u16_array(np, "mmu-offset", sub_mmu_addr, 2) == 0) {
		vcmd_core_array[0].submodule_cfg[SUB_MOD_MMU0].io_off = sub_mmu_addr[0];
		vcmd_core_array[0].submodule_cfg[SUB_MOD_MMU1].io_off = sub_mmu_addr[1];
	} else {
		xring_venc_klog(XRING_LOGLVL_ERROR, "%s node doesn't have %s\n", np->name, "mmu-offset");
		return -EINVAL;
	}
	if (of_property_read_u16_array(np, "axife-offset", sub_axife_addr, 2) == 0) {
		vcmd_core_array[0].submodule_cfg[SUB_MOD_AXIFE0].io_off = sub_axife_addr[0];
		vcmd_core_array[0].submodule_cfg[SUB_MOD_AXIFE1].io_off = sub_axife_addr[1];
	} else {
		xring_venc_klog(XRING_LOGLVL_ERROR, "%s node doesn't have %s\n", np->name, "axife-offset");
		return -EINVAL;
	}
	if (of_property_read_u16(np, "axife0-size", &axife0_size) == 0) {
		vcmd_core_array[0].submodule_cfg[SUB_MOD_AXIFE0].io_size = axife0_size;
		xring_venc_klog(XRING_LOGLVL_INFO, "%s get axife0-size %d\n", np->name, axife0_size);
	}
	if (of_property_read_u16(np, "efbc-offset", &vcmd_core_array[0].submodule_cfg[SUB_MOD_UFBC].io_off)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "%s node doesn't have %s\n", np->name, "efbc-offset");
		return -EINVAL;
	}
#else
	vcmd_core_array[0].vcmd_base_addr = 0xD5400000;
	vcmd_core_array[0].vcmd_irq = irq_of_parse_and_map(pdev, 280);
	xring_venc_klog(XRING_LOGLVL_ERROR, "venc vcmd_irq is %d !\n", vcmd_core_array[0].vcmd_irq);
	vcmd_core_array[0].submodule_cfg[SUB_MOD_VCMD].io_size = 4;
	vcmd_core_array[0].submodule_cfg[SUB_MOD_VCMD].io_size *= ASIC_VCMD_SWREG_AMOUNT;
	vcmd_core_array[0].sub_module_type = 0;
	vcmd_core_array[0].submodule_cfg[SUB_MOD_MAIN].io_off = 0x1000;
	vcmd_core_array[0].submodule_cfg[SUB_MOD_DEC400].io_off = 0xFFFF;
	vcmd_core_array[0].submodule_cfg[SUB_MOD_L2CACHE].io_off = 0xFFFF;
	vcmd_core_array[0].submodule_cfg[SUB_MOD_MMU0].io_off = 0xFFFF;
	vcmd_core_array[0].submodule_cfg[SUB_MOD_MMU1].io_off = 0xFFFF;
	vcmd_core_array[0].submodule_cfg[SUB_MOD_AXIFE0].io_off = 0x2000;
	vcmd_core_array[0].submodule_cfg[SUB_MOD_AXIFE1].io_off = 0xFFFF;
	vcmd_core_array[0].submodule_cfg[SUB_MOD_UFBC].io_off = 0x1c00;
#endif // NO_DTS_TEST

	xring_venc_klog(XRING_LOGLVL_INFO, "io-size: %d, moduletype-property: 0x%x, main-offset: 0x%x\n",
		vcmd_core_array[0].submodule_cfg[SUB_MOD_VCMD].io_size,
		vcmd_core_array[0].sub_module_type,
		vcmd_core_array[0].submodule_cfg[SUB_MOD_MAIN].io_off);
	xring_venc_klog(XRING_LOGLVL_INFO, "dec400-offset: 0x%x, l2cache-offset: 0x%x\n",
		vcmd_core_array[0].submodule_cfg[SUB_MOD_DEC400].io_off,
		vcmd_core_array[0].submodule_cfg[SUB_MOD_L2CACHE].io_off);
	xring_venc_klog(XRING_LOGLVL_INFO, "mmu-offset[0]: 0x%x, mmu-offset[1]: 0x%x\n",
		vcmd_core_array[0].submodule_cfg[SUB_MOD_MMU0].io_off,
		vcmd_core_array[0].submodule_cfg[SUB_MOD_MMU1].io_off);
	xring_venc_klog(XRING_LOGLVL_INFO, "axife-offset[0]: 0x%x, axife-offset[1]: 0x%x,\n",
		vcmd_core_array[0].submodule_cfg[SUB_MOD_AXIFE0].io_off,
		vcmd_core_array[0].submodule_cfg[SUB_MOD_AXIFE1].io_off);

	return 0;
}

/**
 * @brief vcmd driver initialization
 * @return int __init: 0: successful; other: failed.
 */
static int xring_venc_vcmd_init(void **_vcmd_mgr, struct device *dev)
{
	int result = 0;
	vcmd_mgr_t *vcmd_mgr;
	struct hantrovcmd_dev *dev_ctx = NULL;
	int i = 0, j = 0;

	vcmd_mgr = vmalloc(sizeof(vcmd_mgr_t));
	if (!vcmd_mgr)
		return -1;
	memset(vcmd_mgr, 0, sizeof(vcmd_mgr_t));

	vcmd_mgr->dev = dev;

	SubsysToVcmdCoreCfg(vcmd_mgr);

	vcmd_mgr->mem_vcmd.size = PAGE_ALIGN(SLOT_NUM_CMDBUF * SLOT_SIZE_CMDBUF);
	vcmd_mgr->mem_status.size = PAGE_ALIGN(SLOT_NUM_CMDBUF * SLOT_SIZE_STATUSBUF);
	vcmd_mgr->mem_regs.size = PAGE_ALIGN(vcmd_mgr->subsys_num * SLOT_SIZE_REGBUF);

#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	mutex_init(&vcmd_mgr->reg_buf_lock);
	if (xring_venc_set_ref(vcmd_mgr)) {
		mutex_destroy(&vcmd_mgr->reg_buf_lock);
		vfree(vcmd_mgr);
		return -ENOMEM;
	}
#elif defined(CONFIG_XRING_VCMD_USE_DMA_MEM)
	if (xring_vcmd_alloc_dma_mem(vcmd_mgr))
		goto err;
#endif
	dev_ctx = vmalloc(sizeof(struct hantrovcmd_dev) * vcmd_mgr->subsys_num);
	if (!dev_ctx)
		goto err1;
	vcmd_klog(LOGLVL_DEBUG, "vcmd_mgr->subsys_num=%d\n", vcmd_mgr->subsys_num);
	memset(dev_ctx, 0, sizeof(struct hantrovcmd_dev) * vcmd_mgr->subsys_num);

	vcmd_mgr->dev_ctx = dev_ctx;
	dev_ctx_init(vcmd_mgr);

	vcmd_mgr->init_po = create_process_object();
	if (!vcmd_mgr->init_po)
		goto err1;

	result = vcmd_reserve_IO(vcmd_mgr);
	if (result < 0)
		goto err2;

	result = vcmd_config_modules(vcmd_mgr);
	if (result < 0)
		goto err3;

	xring_vce_reset_asic(vcmd_mgr);
	vcmd_reset_asic(vcmd_mgr);

#ifdef SUPPORT_DBGFS
	/* for debugfs */
	if (_dbgfs_init((void *)vcmd_mgr))
		goto err3;
	_dbgfs_init_ctx((void *)vcmd_mgr, 0);
#endif

	/* get the IRQ line */
	result = vcmd_reserve_irq(vcmd_mgr);
	if (result < 0)
		goto err3;

#ifndef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	vcmd_init_objs(vcmd_mgr);
#endif
	vcmd_init_nodes(vcmd_mgr);
	vcmd_init_free_obj_list(vcmd_mgr);

	/* create vcmd kthread, which need to be woken up */
	_vcmd_kthread_create(vcmd_mgr);
#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	xring_venc_read_registers(vcmd_mgr);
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
	vcmd_klog(LOGLVL_CONFIG, "vcx_vcmd_driver: module inserted.\n");

	*_vcmd_mgr = (void *)vcmd_mgr;
	return 0;

err3:
	vcmd_release_IO(vcmd_mgr);
err2:
	free_process_object(vcmd_mgr->init_po);
#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
err1:
	mutex_destroy(&vcmd_mgr->reg_buf_lock);
	if (vcmd_mgr->vcmd_reg_buf)
		vfree(vcmd_mgr->vcmd_reg_buf);
#elif defined(CONFIG_XRING_VCMD_USE_DMA_MEM)
err1:
	xring_vcmd_free_dma_mem(vcmd_mgr);
err:
#endif
	if (vcmd_mgr->dev_ctx) {
		vfree(vcmd_mgr->dev_ctx);
		vcmd_mgr->dev_ctx = NULL;
	}
	if (vcmd_mgr) {
		vfree(vcmd_mgr);
		vcmd_mgr = NULL;
	}
	vcmd_klog(LOGLVL_ERROR, "module not inserted!\n");
	return result;
}

/**
 * @brief de-init vcmd driver.
 */
static int xring_venc_vcmd_cleanup(void *handler)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)handler;
	struct hantrovcmd_dev *dev_ctx = NULL;
	int i, j;

	if (!vcmd_mgr) {
		vcmd_klog(LOGLVL_ERROR, "vcmd_mgr is NULL\n");
		return -EINVAL;
	}

	dev_ctx = vcmd_mgr->dev_ctx;

	_vcmd_kthread_stop(vcmd_mgr);

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		if (!dev_ctx[i].hwregs)
			continue;

		/* free the vcmd IRQ */
		if (dev_ctx[i].subsys_info->irq != -1)
			free_irq(dev_ctx[i].subsys_info->irq, (void *)vcmd_mgr);
#ifdef CONFIG_XRING_VPU
		for (j = 0; j < VCMD_TIMER_MAX; j++)
#if (KERNEL_VERSION(6, 15, 0) > LINUX_VERSION_CODE)
			del_timer_sync(&dev_ctx[i].vcmd_timer[j].timer);
#else
			timer_delete_sync(&dev_ctx[i].vcmd_timer[j].timer);
#endif
		if (dev_ctx[i].wq)
			destroy_workqueue(dev_ctx[i].wq);
#endif
	}
#ifdef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	mutex_destroy(&vcmd_mgr->reg_buf_lock);
	if (vcmd_mgr->vcmd_reg_buf)
		vfree(vcmd_mgr->vcmd_reg_buf);
#elif defined(CONFIG_XRING_VCMD_USE_DMA_MEM)
	xring_vcmd_free_dma_mem(vcmd_mgr);
#endif

	vcmd_release_IO(vcmd_mgr);
	vfree(dev_ctx);

	free_process_object(vcmd_mgr->init_po);
	vfree(vcmd_mgr);

	vcmd_klog(LOGLVL_FLOW, "module removed\n");
	return 0;
}

/**
 * @brief Xring set venc vcmd device ops
 */
struct xring_vcmd_dev_ops xring_venc_vcmd_ops = {
	.fops = &hantrovcmd_fops,
	.init = xring_venc_vcmd_init,
	.cleanup = xring_venc_vcmd_cleanup,
};

#else /* Init and cleanup interface set implementation of VSI original vcmd */
/**
 * @brief vcmd driver initialization
 * @return int __init: 0: successful; other: failed.
 */
int hantroenc_vcmd_init(void **_vcmd_mgr, struct device *dev)
{
	int result = 0;
	vcmd_mgr_t *vcmd_mgr;
	struct hantrovcmd_dev *dev_ctx;

	vcmd_mgr = vmalloc(sizeof(vcmd_mgr_t));
	if (!vcmd_mgr)
		return -1;
	memset(vcmd_mgr, 0, sizeof(vcmd_mgr_t));

	vcmd_mgr->dev = dev;

#ifdef DTB_SUPPORT
	result = get_of_property();
	if (result) {
		vcmd_klog(LOGLVL_ERROR, "get info from DTB failed!\n");
		return result;
	}
#endif
	SubsysToVcmdCoreCfg(vcmd_mgr);

	vcmd_mgr->mem_vcmd.size = ALIGN_4K(SLOT_NUM_CMDBUF * SLOT_SIZE_CMDBUF);
	vcmd_mgr->mem_status.size = ALIGN_4K(SLOT_NUM_CMDBUF * SLOT_SIZE_STATUSBUF);
	vcmd_mgr->mem_regs.size = ALIGN_4K(vcmd_mgr->subsys_num * SLOT_SIZE_REGBUF);
	result = vcmd_init(vcmd_mgr);
	if (result)
		goto err1;

	dev_ctx = vmalloc(sizeof(struct hantrovcmd_dev) * vcmd_mgr->subsys_num);
	if (!dev_ctx)
		goto err1;
	memset(dev_ctx, 0, sizeof(struct hantrovcmd_dev) * vcmd_mgr->subsys_num);

	vcmd_mgr->dev_ctx = dev_ctx;
	dev_ctx_init(vcmd_mgr);

	vcmd_mgr->init_po = create_process_object();
	if (!vcmd_mgr->init_po)
		goto err1;

	result = vcmd_reserve_IO(vcmd_mgr);
	if (result < 0)
		goto err;

	result = vcmd_config_modules(vcmd_mgr);
	if (result < 0)
		goto err;

	vcmd_reset_asic(vcmd_mgr);

#ifdef SUPPORT_DBGFS
	/* for debugfs */
	if (_dbgfs_init((void *)vcmd_mgr))
		goto err;
	_dbgfs_init_ctx((void *)vcmd_mgr, 0);
#endif

	/* get the IRQ line */
	result = vcmd_reserve_irq(vcmd_mgr);
	if (result < 0) {
		vcmd_release_IO(vcmd_mgr);
		goto err;
	}

	vcmd_init_objs(vcmd_mgr);
	vcmd_init_nodes(vcmd_mgr);
	vcmd_init_free_obj_list(vcmd_mgr);

	/* create vcmd kthread, which need to be woken up */
	_vcmd_kthread_create(vcmd_mgr);

	/* add timer to polling ISR when need */
	polling_isr_timer_start(vcmd_mgr);

	/* read all registers of main-module for each dev
	 * for analyzing configuration in cwl
	 */
	read_main_module_all_registers(vcmd_mgr);
	if (_check_hwid(vcmd_mgr)) {
		vcmd_klog(LOGLVL_ERROR, "check hwid from vcmd reg buffer failed!\n");
		msleep(1000);
		read_main_module_all_registers(vcmd_mgr);
	}

	vcmd_klog(LOGLVL_CONFIG, "vcx_vcmd_driver: module inserted.\n");

	*_vcmd_mgr = (void *)vcmd_mgr;

	return 0;

err:
	vcmd_release_IO(vcmd_mgr);
err1:
#ifdef PCIE_EN
	_vcmd_pcie_cleanup(vcmd_mgr);
#else
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_vcmd);
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_status);
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_regs);
#endif

	free_process_object(vcmd_mgr->init_po);

	if (vcmd_mgr->dev_ctx) {
		vfree(vcmd_mgr->dev_ctx);
		vcmd_mgr->dev_ctx = NULL;
	}
	if (vcmd_mgr) {
		vfree(vcmd_mgr);
		vcmd_mgr = NULL;
	}
	vcmd_klog(LOGLVL_ERROR, "module not inserted!\n");
	return result;
}

/**
 * @brief de-init vcmd driver.
 */
void hantroenc_vcmd_cleanup(void *_vcmd_mgr)
{
	int i = 0;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)_vcmd_mgr;
	struct hantrovcmd_dev *dev_ctx;

	if (!vcmd_mgr)
		goto out;

	dev_ctx = vcmd_mgr->dev_ctx;

	_vcmd_kthread_stop(vcmd_mgr);

	polling_isr_timer_stop(vcmd_mgr);

	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		if (!dev_ctx[i].hwregs)
			continue;

		/* free the vcmd IRQ */
		if (dev_ctx[i].subsys_info->irq != -1)
			free_irq(dev_ctx[i].subsys_info->irq, (void *)vcmd_mgr);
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
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_vcmd);
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_status);
	_vcmd_free_mem(vcmd_mgr, &vcmd_mgr->mem_regs);
#endif

#ifdef SUPPORT_MMU
	MMUCleanup(vcmd_mgr->g_mmu);
#endif

	free_process_object(vcmd_mgr->init_po);
	vfree(vcmd_mgr);
out:
	vcmd_klog(LOGLVL_FLOW, "module removed\n");
}

/**
 * @brief set enc device ops
 */
struct enc_dev_ops vcmd_ops = {
	.fops = &hantrovcmd_fops,
	.init = hantroenc_vcmd_init,
	.cleanup = hantroenc_vcmd_cleanup,
#ifdef CONFIG_ENC_PM
	.suspend = vcmd_pm_suspend,
	.resume = vcmd_pm_resume,
#endif
};
#endif

#ifdef CONFIG_XRING_VPU
void xring_vce_reset_asic(void *_vcmd_mgr)
{
}

bool xring_venc_runtime_context_idled(vcmd_mgr_t *vcmd_mgr)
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

static int xring_check_vcmdbuf_in_worklist(struct cmdbuf_obj *cur_obj, vcmd_mgr_t *vcmd_mgr)
{
	struct hantrovcmd_dev *dev;
	bi_list *list;
	bi_list_node *node;
	struct cmdbuf_obj *obj;
	unsigned long flags;

	if (cur_obj->core_id) {
		vcmd_klog(LOGLVL_ERROR, "cur_obj->core_id=%d\n", cur_obj->core_id);
		return -ENODEV;
	}
	dev = &vcmd_mgr->dev_ctx[cur_obj->core_id];

	list = &dev->work_list;

	spin_lock_irqsave(dev->spinlock, flags);
	node = list->head;
	while (node) {
		obj = (struct cmdbuf_obj *)node->data;
		if (obj == cur_obj)
			break;
		node = node->next;
	}
	spin_unlock_irqrestore(dev->spinlock, flags);
	if (node)
		return 1;

	return 0;
}

#ifdef CONFIG_XRING_VCMD_USE_DMA_MEM
static int xring_vcmd_alloc_dma_mem(vcmd_mgr_t *vcmd_mgr)
{
	phys_addr_t phys_addr = 0;
	dma_addr_t dma_addr = 0;
	u32 *cpu_addr = NULL;

	cpu_addr = dma_alloc_attrs(
		vcmd_mgr->dev, VCMDBUF_TOTAL_SIZE, &phys_addr,
		GFP_KERNEL, DMA_ATTR_FORCE_CONTIGUOUS);

	if (!cpu_addr || !phys_addr) {
		vcmd_klog(LOGLVL_ERROR, "venc dma_alloc_coherent memory failed\n");
		return -ENOMEM;
	}
	vcmd_klog(LOGLVL_BRIEF,
		"venc alloc success, cpu_addr = 0x%llx, phys_addr = 0x%llx, size 0x%x\n",
		(unsigned long long)cpu_addr, (unsigned long long)phys_addr, VCMDBUF_TOTAL_SIZE);

#ifdef CONFIG_XRING_BYPASS_SMMU
	dma_addr = phys_addr;
#else
	dma_addr = dma_map_page(vcmd_mgr->dev, phys_to_page(phys_addr), 0,
				VCMDBUF_TOTAL_SIZE, DMA_BIDIRECTIONAL);
#endif
	if (!dma_addr) {
		vcmd_klog(LOGLVL_ERROR, "no dma_addr, map failed, size= %d", VCMDBUF_TOTAL_SIZE);
		goto fail_map_pg;
	}

	vcmd_klog(LOGLVL_BRIEF, "venc map success dma_addr = 0x%llx, size 0x%x\n",
			(unsigned long long)dma_addr, VCMDBUF_TOTAL_SIZE);

	/* command buffer */
	vcmd_mgr->mem_vcmd.va = cpu_addr;
	vcmd_mgr->mem_vcmd.size = CMDBUF_POOL_TOTAL_SIZE;
	vcmd_mgr->mem_vcmd.pa = dma_addr;
	vcmd_mgr->mem_vcmd.mmap_pa = phys_addr;
	vcmd_klog(LOGLVL_BRIEF, "Init: vcmd_mgr->mem_vcmd.iova=0x%llx va=0x%llx.\n",
		(unsigned long long)vcmd_mgr->mem_vcmd.pa,
		(unsigned long long)vcmd_mgr->mem_vcmd.va);

	/* status buffer */
	vcmd_mgr->mem_status.size = CMDBUF_POOL_TOTAL_SIZE;
	vcmd_mgr->mem_status.va = cpu_addr +
							CMDBUF_POOL_TOTAL_SIZE / 4;
	vcmd_mgr->mem_status.pa = dma_addr +
							CMDBUF_POOL_TOTAL_SIZE;
	vcmd_mgr->mem_status.mmap_pa = phys_addr +
							CMDBUF_POOL_TOTAL_SIZE;

	vcmd_klog(LOGLVL_BRIEF, "Init: vcmd_mgr->mem_status.iova=0x%llx va=0x%llx.\n",
		(unsigned long long)vcmd_mgr->mem_status.pa,
		(unsigned long long)vcmd_mgr->mem_status.va);

	/* register buffer */
	vcmd_mgr->mem_regs.size = CMDBUF_VCMD_REGISTER_TOTAL_SIZE;
	vcmd_mgr->mem_regs.va = cpu_addr +
						(2 * CMDBUF_POOL_TOTAL_SIZE) / 4;
	vcmd_mgr->mem_regs.pa = dma_addr +
						2 * CMDBUF_POOL_TOTAL_SIZE;
	vcmd_mgr->mem_regs.mmap_pa = phys_addr +
						2 * CMDBUF_POOL_TOTAL_SIZE;

	vcmd_klog(LOGLVL_BRIEF, "Init: vcmd_mgr->mem_regs.iova=0x%llx va=0x%llx.\n",
		(unsigned long long)vcmd_mgr->mem_regs.pa,
		(unsigned long long)vcmd_mgr->mem_regs.va);
	return 0;

fail_map_pg:
	dma_free_attrs(vcmd_mgr->dev, VCMDBUF_TOTAL_SIZE, cpu_addr,
			phys_addr, DMA_ATTR_FORCE_CONTIGUOUS);
	return -ENOMEM;
}

static void xring_vcmd_free_dma_mem(vcmd_mgr_t *vcmd_mgr)
{
	dma_unmap_page(vcmd_mgr->dev, (dma_addr_t)vcmd_mgr->mem_vcmd.pa,
			VCMDBUF_TOTAL_SIZE, DMA_BIDIRECTIONAL);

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
static int xring_venc_set_ref(vcmd_mgr_t *vcmd_mgr)
{
	atomic_set(&vcmd_mgr->ref_count, 0);
	vcmd_mgr->vcmd_reg_buf = vmalloc(CMDBUF_VCMD_REGISTER_TOTAL_SIZE);
	if (!vcmd_mgr->vcmd_reg_buf)
		return -ENOMEM;
	memset(vcmd_mgr->vcmd_reg_buf, 0, CMDBUF_VCMD_REGISTER_TOTAL_SIZE);
	return 0;
}

static int xring_venc_inc_ref(vcmd_mgr_t *vcmd_mgr)
{
	struct hantrovcmd_dev *dev;
	int i;

	mutex_lock(&vcmd_mgr->reg_buf_lock);

	if (atomic_read(&vcmd_mgr->ref_count)) {
		atomic_inc(&vcmd_mgr->ref_count);
		vcmd_klog(LOGLVL_DEBUG, "venc already alloc cmdbuf, ref_count:%d\n",
				atomic_read(&vcmd_mgr->ref_count));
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

	vcmd_klog(LOGLVL_DEBUG, "venc first alloc cmdbuf\n");
	return 0;
}

static int xring_venc_dec_ref(vcmd_mgr_t *vcmd_mgr)
{
	struct hantrovcmd_dev *dev;
	int i;

	mutex_lock(&vcmd_mgr->reg_buf_lock);
	if (atomic_read(&vcmd_mgr->ref_count)) {
		atomic_dec(&vcmd_mgr->ref_count);
		vcmd_klog(LOGLVL_DEBUG, "venc ref_count has %d\n",
				atomic_read(&vcmd_mgr->ref_count));
	} else
		vcmd_klog(LOGLVL_WARNING, "venc ref_count is %d\n",
				atomic_read(&vcmd_mgr->ref_count));

	if (!atomic_read(&vcmd_mgr->ref_count)) {
		xring_vcmd_free_dma_mem(vcmd_mgr);
		for (i = 0; i < vcmd_mgr->subsys_num; i++) {
			dev = &vcmd_mgr->dev_ctx[i];
			dev->reg_mem_ba = 0;
			dev->mmu_reg_mem_ba = 0;
			dev->reg_mem_va = NULL;
		}

		if (dev->state == VCMD_STATE_WORKING)
			vcmd_klog(LOGLVL_ERROR, "release venc vcmd buffer when state is working\n");

		vcmd_klog(LOGLVL_DEBUG, "venc ref_count is zero\n");
	}

	mutex_unlock(&vcmd_mgr->reg_buf_lock);

	return 0;
}

#endif // CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
#endif // CONFIG_XRING_VPU

