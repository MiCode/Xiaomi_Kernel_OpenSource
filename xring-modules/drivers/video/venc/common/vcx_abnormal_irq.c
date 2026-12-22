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

#include <linux/ioctl.h>
#include <linux/types.h>
#include <asm/io.h>
#include "vcx_abnormal_irq.h"
#ifdef AXI2TO1_SUPPORT
#include "vcx_axi2to1.h"
#endif
#include "../xring/xring_venc_dev.h"
#include "../xring/xring_venc_trace.h"

/**
 * @brief check if has abnormal run done
 * @return int 0: not run done; > 0: run done
 */
int _is_abnormal_run_done(struct cmdbuf_obj *obj)
{
	if ((obj->slice_run_done && obj->line_buffer_run_done) == 1)
		return 3;
	else if (obj->slice_run_done == 1)
		return 1;
	else if (obj->line_buffer_run_done == 1)
		return 2;
	else if (obj->burst_cnt_underflow)
		return 4;

	return 0;
}

/**
 * @brief clear abnormal run done flag
 */
void _abnormal_run_done_clear(struct cmdbuf_obj *obj)
{
	if (obj->slice_run_done && obj->line_buffer_run_done) {
		obj->slice_run_done = 0;
		obj->line_buffer_run_done = 0;
	} else if (obj->slice_run_done == 1) {
		obj->slice_run_done = 0;
	} else if (obj->line_buffer_run_done == 1) {
		obj->line_buffer_run_done = 0;
	} else if (obj->burst_cnt_underflow == 1) {
		obj->burst_cnt_underflow = 0;
	}
}

/**
 * @brief read vce slice info for outputing encoded slice stream
 */
static void read_vce_slice_info(struct hantrovcmd_dev *dev, void *hwregs)
{
	u32 reg_val;
	struct slice_stream_info *info = &dev->slice_strm_info;

	/* output stream base lsb: reg8 */
	info->output_strm_base_lsb = (u32)ioread32((void __iomem *)(hwregs + 8 * 4));
	/* output stream base msb: reg59 */
	info->output_strm_base_msb = (u32)ioread32((void __iomem *)(hwregs + 59 * 4));
	/* read out slice ready num: reg7 */
	reg_val = (u32)ioread32((void __iomem *)(hwregs + 7 * 4));
	info->slice_rdy_num = (reg_val >> 17) & 0xFF;
	/* size tbl base lsb, which is used for storing slice size: reg10 */
	info->size_tbl_base_lsb = (u32)ioread32((void __iomem *)(hwregs + 10 * 4));
	/* size tbl base msb, which is used for storing slice size: reg58 */
	info->size_tbl_base_msb = (u32)ioread32((void __iomem *)(hwregs + 58 * 4));
}

/**
 * @brief used in interrupt bottom half if need process slice info further
 */
void hook_process_vce_slice_info(struct hantrovcmd_dev *dev)
{
	// customer to do further process if needed.
	// dev->slice_strm_info;
}

/**
 * @brief vce multi-slice abnormal irq
 */
static void process_vce_slice_irq(struct hantrovcmd_dev *dev, void *hwregs,
								  struct cmdbuf_obj *obj, u32 irq)
{
	u32 slice_rdy_num;
	u32 *status_va;

	if (obj->slice_run_done == 0) {
		/* status_main_addr is 0 */
		status_va = obj->status_va + 0;
		// clear VCE slice_rdy irq (bit 8 of reg1)
		irq &= 0xffff903;
		iowrite32(irq, (void __iomem *)(hwregs + 0x4));

		// read out & backup slice irq related info
		slice_rdy_num = (u32)ioread32((void __iomem *)(hwregs + 0x1C));

		*(status_va + obj->status_size / 4 - VCMD_SLICE_RDY_INTERRUPT) = irq & 0x100;
		*(status_va + obj->status_size / 4 - VCMD_SLICE_RDY_NUM) = slice_rdy_num;

		dev->abn_irq_schedule |= ABN_IRQ_SCHEDULE_SLICE_RDY;
		/* if need not notify usr the slice run done, comment out these codes;
		 * process the output slice stream in read_vce_slice_info
		 */
	}
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev || !enc_dev->wfd_ops) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev or wfd_ops\n");
		return;
	}
	enc_dev->wfd_ops->process_slice_size(enc_dev->wm, obj->cmdbuf_id,
			SEND_SLICE_SLICE_READY, dev->subsys_info->hwregs[SUB_MOD_MAIN]);

	TRACE_VENC_EVENT(FTRACEMASK_WFD, process_vce_slice_irq, "[enc] slice ready", obj->cmdbuf_id);
	xring_wfd_trace("slice ready: cmdbuf[%d]\n", obj->cmdbuf_id);
#endif
}

static void process_vce_line_buffer_irq(struct hantrovcmd_dev *dev,
				void *hwregs, struct cmdbuf_obj *obj, u32 irq)
{
	u32 *status_va;
	u32 ctb_row;

	if (obj->line_buffer_run_done == 0) {
		/* status_main_addr is 0 */
		status_va = obj->status_va + 0;
		// clear VCE input line buffer irq (bit 7 of reg1)
		irq &= 0xffff883;
		iowrite32(irq, (void __iomem *)(hwregs + 0x4));
		*(status_va + obj->status_size / 4 - VCMD_LINE_BUFFER_INTERRUPT) = irq & 0x80;
		/* low-latency control reg: 196*/
		ctb_row = (u32)ioread32((void __iomem *)(hwregs + 196 * 4));
		*(status_va + 196) = ctb_row;
		/* jpeg ctb_row_rd_ptr&ctb_row_wr_ptr : reg197[0-9]*/
		ctb_row = (u32)ioread32((void __iomem *)(hwregs + 197 * 4));
		*(status_va + 197) = ctb_row & 0x3ff;

		dev->abn_irq_schedule |= ABN_IRQ_SCHEDULE_LINE_BUFFER_DONE;
	}
}

static void process_vce_burst_cnt_underflow_irq(struct hantrovcmd_dev *dev,
				void *hwregs, struct cmdbuf_obj *obj, u32 irq)
{
	u32 *status_va;

	if (obj->burst_cnt_underflow == 0) {
		/* status_main_addr is 0 */
		status_va = obj->status_va + 0;
		iowrite32(irq, (void __iomem *)(hwregs + 0x4));
		*(status_va + 1) = irq & ASIC_STATUS_BURST_CNT_UNDERFLOW;

		dev->abn_irq_schedule |= ABN_IRQ_SCHEDULE_BURST_CNT_UNDERFLOW;
		vcmd_klog(LOGLVL_ERROR, "%s Just a debug irq, need user to reset subsystem!\n",
				__func__);
	}
}

/**
 * @brief proccess vce input segment polling timeout irq
 */
static void proccess_vce_segment_polling_timeout_irq(vcmd_mgr_t *vcmd_mgr,
					struct hantrovcmd_dev *dev, void *hwregs,
					struct cmdbuf_obj *obj, u32 irq)
{
#if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
	TRACE_VENC_EVENT(FTRACEMASK_WFD, proccess_vce_segment_polling_timeout_irq, "[enc] slice info poll timeout", obj->cmdbuf_id);
	xring_wfd_trace("slice info poll timeout: cmdbuf[%d]\n", obj->cmdbuf_id);
#endif
	/* clear segment polling timeout err irq */
	iowrite32(irq & 0x1, (void __iomem *)(hwregs + 118 * 4));
	/* mark this cmdbuf as input segment polling timeout err */
	obj->segment_polling_timeout = 1;
	dev->kthread_actions = KT_ACT_SEGMENT_POLLING_TIMEOUT;
	_vcmd_kthread_wakeup(vcmd_mgr);
}

void process_vce_abn_irq(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev,
						struct cmdbuf_obj *obj)
{
	struct vcmd_subsys_info *subsys = dev->subsys_info;

	void *hwregs;
	unsigned long flags;
	u32 irq;

	hwregs = subsys->hwregs[SUB_MOD_MAIN];

	spin_lock_irqsave(&dev->abn_irq_lock, flags);
	// read VCE int_status
	irq = (u32)ioread32((void __iomem *)(hwregs + 0x04));
	if (irq & ASIC_STATUS_SLICE_READY) {
		/* slice rdy process*/
		process_vce_slice_irq(dev, hwregs, obj, irq);
	}
	if (irq & ASIC_STATUS_LINE_BUFFER_DONE) {
		/* input line buffer done process*/
		process_vce_line_buffer_irq(dev, hwregs, obj, irq);
	}
	if (irq & ASIC_STATUS_BURST_CNT_UNDERFLOW) {
		/* burst cnt underflow process*/
		process_vce_burst_cnt_underflow_irq(dev, hwregs, obj, irq);
	}
	// workaround: read VCE input segment poll timeout irq status
	if (dev->hw_build_id == WA_BUILD_ID_2_1_1_5) {
		irq = (u32)ioread32((void __iomem *)(hwregs + 118 * 4)); // vce reg118
		if (irq & 0x1)
			proccess_vce_segment_polling_timeout_irq(vcmd_mgr, dev, hwregs, obj, irq);
	}
	spin_unlock_irqrestore(&dev->abn_irq_lock, flags);

}

#define REGS_OFFSET_IN_CMDBUF         18
#define CMDBUF_DATA(va, off)          ((va) + (off) - REGS_OFFSET_IN_CMDBUF)

static void change_cmdbuf_for_ufbc_dec_err(struct cmdbuf_obj *obj)
{
	//change ufbcEnable to 0.
	*CMDBUF_DATA(obj->cmd_va, 31) = *CMDBUF_DATA(obj->cmd_va, 31) & 0xe;
	//change format to NV12.
	*CMDBUF_DATA(obj->cmd_va, 78) = *CMDBUF_DATA(obj->cmd_va, 78) & 0x1fffffff;
	//change input cb address to y address.
	*CMDBUF_DATA(obj->cmd_va, 53) = *CMDBUF_DATA(obj->cmd_va, 52);
	//change input cr address to y address.
	*CMDBUF_DATA(obj->cmd_va, 54) = *CMDBUF_DATA(obj->cmd_va, 52);
	//change input cb address to y address.(MSB)
	*CMDBUF_DATA(obj->cmd_va, 94) = *CMDBUF_DATA(obj->cmd_va, 93);
	//change input cr address to y address.(MSB)
	*CMDBUF_DATA(obj->cmd_va, 95) = *CMDBUF_DATA(obj->cmd_va, 93);
}

static void change_cmdbuf_for_segment_polling_timeout(struct cmdbuf_obj *obj)
{
	// disable input segment poll(bit3)
	/* if 30 is the position of vce reg1, 148 is vce reg118,
	 * should set it according to your cmdbuf WREG.
	 */
	*CMDBUF_DATA(obj->cmd_va, 158) = *CMDBUF_DATA(obj->cmd_va, 158) & (~0x8);
}

/**
 * @brief process flow of abnormal err irq
 *   when dev->ufbc_decoder_err = 1, process for ufbc decoder err
 *   when dev->segmen_polling_timeout = 1, process for vce input
 *      segmen polling timeout.
 */
void process_abnormal_err_irq(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev)
{
	u32 aborted_id;
	u32 mode;
	u32 curr_id;
	struct cmdbuf_obj *obj;
	unsigned long flags;
#ifdef CONFIG_XRING_VPU
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return;
	}
#endif
	XRING_PM_LOCK(enc_dev);
	if (!XRING_POWER_IS_DESIRED(enc_dev)) {
		XRING_PM_UNLOCK(enc_dev);
		return;
	}
	spin_lock_irqsave(dev->spinlock, flags);
	mode = dev->abort_mode;
	curr_id = vcmd_get_register_value((const void *)dev->hwregs,
							dev->reg_mirror,
							HWIF_VCMD_CMDBUF_EXE_ID);
	obj = &vcmd_mgr->objs[curr_id];
	/* abort vcmd by immediate mode */
	dev->abort_mode = 1;
	vcmd_set_reg_mirror(dev->reg_mirror, HWIF_VCMD_ABORT_MODE, 0x1);
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_PM_UNLOCK(enc_dev);
	vcmd_abort(vcmd_mgr, dev, &aborted_id);
	XRING_PM_LOCK(enc_dev);
	spin_lock_irqsave(dev->spinlock, flags);
	/* recover the abort mode */
	dev->abort_mode = mode;
	if (dev->state == VCMD_STATE_IDLE) {
		/* changing cmdbuf content and start this cmdbuf again */
		if (dev->kthread_actions & KT_ACT_UFBC_DECODER_ERR) {
			dev->kthread_actions &= (~KT_ACT_UFBC_DECODER_ERR);
			change_cmdbuf_for_ufbc_dec_err(obj);
		}

		if (dev->kthread_actions & KT_ACT_SEGMENT_POLLING_TIMEOUT) {
			dev->kthread_actions &= (~KT_ACT_SEGMENT_POLLING_TIMEOUT);
			change_cmdbuf_for_segment_polling_timeout(obj);
		}

		vcmd_start(dev);
	} else {
		vcmd_klog(LOGLVL_ERROR, "%s abort vcmd failed!\n", __func__);
	}
	spin_unlock_irqrestore(dev->spinlock, flags);
	XRING_PM_UNLOCK(enc_dev);
}

/**
 * @brief process ufbc abnormal irq
 */
void process_ufbc_abn_irq(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev,
						struct cmdbuf_obj *obj)
{
	struct vcmd_subsys_info *subsys = dev->subsys_info;

	void *hwregs;
	unsigned long flags;
	u32 irq;

	hwregs = subsys->hwregs[SUB_MOD_UFBC];

	spin_lock_irqsave(&dev->abn_irq_lock, flags);
	irq = (u32)ioread32((void __iomem *)(hwregs + 0x20)); //ufbc reg8
	/* clear ufbc decoder err irq */
	iowrite32(irq, (void __iomem *)(hwregs + 0x20));
	if (irq & 0x1) {
		/* mark this cmdbuf as ufbc decoder err */
		obj->ufbc_decoder_err = 1;
		dev->kthread_actions = KT_ACT_UFBC_DECODER_ERR;
		_vcmd_kthread_wakeup(vcmd_mgr);
	}
	spin_unlock_irqrestore(&dev->abn_irq_lock, flags);
}

#ifdef AXI2TO1_SUPPORT
void process_axi2to1_abn_irq(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev)
{
	struct vcmd_subsys_info *subsys = dev->subsys_info;
	void *hwregs;
	unsigned long flags;
	u32 irq;

	hwregs = subsys->hwregs[SUB_MOD_AXI2TO1];

	irq = (u32)ioread32((void __iomem *)(hwregs + AXI2TO1_REG5_SW_IRQ)); //axi2to irq status
	/* bit0: flush done and bit1: flush timeout will be triggerd by flush operation */
	if (irq & 0xFFFFFFFC) {
		spin_lock_irqsave(&dev->abn_irq_lock, flags);
		/* clear axi2to1 irq */
		iowrite32(irq, (void __iomem *)(hwregs + AXI2TO1_REG5_SW_IRQ));
		dev->kthread_actions |= KT_ACT_AXI2TO1_EXCEPTION;
		spin_unlock_irqrestore(&dev->abn_irq_lock, flags);
		_vcmd_kthread_wakeup(vcmd_mgr);
	}
}
#endif
