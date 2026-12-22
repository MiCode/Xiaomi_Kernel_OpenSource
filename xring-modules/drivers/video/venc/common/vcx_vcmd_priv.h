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

#ifndef _VCX_VCMD_PRIV_H_
#define _VCX_VCMD_PRIV_H_
#ifdef __cplusplus
extern "C" {
#endif

#ifdef __FREERTOS__
#include "basetype.h"
#include "osal.h"
#include "dev_common_freertos.h"
#elif defined(__linux__)
#include <linux/ioctl.h> /* needed for the _IOW etc stuff used later */
#include <linux/types.h>
#include <linux/version.h>
#include <linux/semaphore.h>
#endif

#include "bidirect_list.h"
#include "vcmdswhwregisters.h"
#include <dt-bindings/xring/platform-specific/vpu/venc/vcx_driver.h>
#include "klog.h"

#define MAX_VCMD_NUM			(MAX_VCMD_CORE_NUM)

/* VCMD memory pool layout as:
 *	0: CMDBUF memory, size is SLOT_NUM_CMDBUF * SLOT_SIZE_CMDBUF
 *	1: STATUSBUF memory, size is SLOT_NUM_CMDBUF * SLOT_SIZE_STATUSBUF
 *	2: REGBUF memory, size is MAX_VCMD_NUM * SLOT_SIZE_REGBUF
 */
#define VCMD_POOL_TOTAL_SIZE	(5 * 1024 * 1024)	/* match with vcmd_size which is module param of memalloc */

#define SLOT_SIZE_CMDBUF		(512 * 4 * 4)
#define SLOT_SIZE_STATUSBUF		(512 * 4 * 4)
#ifdef CONFIG_XRING_VPU
#define SLOT_SIZE_REGBUF		(4 * 1024)
#else
#define SLOT_SIZE_REGBUF		(64 * 1024)
#endif

#define MIN_SIZE_CMDBUF         (32)
#define MAX_SIZE_CMDBUF         SLOT_SIZE_CMDBUF

#define REG_ID_CMDBUF_EXE_CNT	(3)
#define REG_ID_CMDBUF_EXE_ID	(26)
/* read vcmd swreg26 (CMDBUF_EXE_ID) to reg-buf[REG_ID2_CMDBUF_EXE_ID] at
 * beginning of each cmdbuf to indicate which cmdbuf is executing in reg-buf
 */
#define REG_ID2_CMDBUF_EXE_ID	(REG_ID_CMDBUF_EXE_ID + 1)

#define VCMD_REG_NUM_READ			(27)
#define ANY_CMDBUF_ID				0xFFFF

#define _ALIGN(X, Factor) ((((X) + ((Factor)-1)) / (Factor)) * (Factor))
#define ALIGN_4K(X) _ALIGN(X, 4096)
#define ALIGN_64(X) _ALIGN(X, 64)

#define VCMD_STATE_POWER_OFF    0
#define VCMD_STATE_POWER_ON     1
#define VCMD_STATE_IDLE         2
#define VCMD_STATE_WORKING      3

#define HW_WORK_STATE_IDLE		0
#define HW_WORK_STATE_WORK		1
#define HW_WORK_STATE_STALL		2
#define HW_WORK_STATE_PEND		3
#define HW_WORK_STATE_ABORT		4

#define CMDBUF_EXE_STATUS_OK             0
#define CMDBUF_EXE_STATUS_CMDERR         1
#define CMDBUF_EXE_STATUS_BUSERR         2
#define CMDBUF_EXE_STATUS_ABORTED        3
#define CMDBUF_EXE_STATUS_CMDBUF_TIMEOUT 4
#define CMDBUF_EXE_STATUS_LAST_CMDERR    5

#define _GET_PO(filp)	((struct proc_obj *)((struct vcmd_priv_ctx *)filp->private_data)->po)

#define CMDBUF_OFF(id)		((id) * SLOT_SIZE_CMDBUF)
#define STATUSBUF_OFF(id)	((id) * SLOT_SIZE_STATUSBUF)
#define CMDBUF_OFF_32(id)		(((id) * SLOT_SIZE_CMDBUF) / sizeof(u32))
#define STATUSBUF_OFF_32(id)	(((id) * SLOT_SIZE_STATUSBUF) / sizeof(u32))

/*these size need to be modified according to hw config.*/
#define VCMD_ENCODER_REGISTER_SIZE              (ENCODER_REGISTER_SIZE * 4)
#define VCMD_DECODER_REGISTER_SIZE              (DECODER_REGISTER_SIZE * 4)
#define VCMD_IM_REGISTER_SIZE                   (IM_REGISTER_SIZE * 4)
#define VCMD_JPEG_ENCODER_REGISTER_SIZE         (JPEG_ENCODER_REGISTER_SIZE * 4)
#define VCMD_JPEG_DECODER_REGISTER_SIZE         (JPEG_DECODER_REGISTER_SIZE * 4)

/* VCE: 0; AXI2TO1: 3; VCD: 8 */
#define ENC_INTR_SRC_BIT                         0
#define DEC400_INTR_SRC_BIT                      2
/* bit3 previous for L2cache, v1.5.10 define as axi2to1 */
#define AXI2TO1_INTR_SRC_BIT                     3 // v1.5.10
#define DEC_INTR_SRC_BIT                         8 // v1.5.10 define as 0
#define UFBC_INTR_SRC_BIT                        12 // < v1.5.10
#define ABN_IRQ_BIT_MASK(A)                      ((A)+16)
#define ENC_ABN_IRQ_MASK                                      \
	(1 << ABN_IRQ_BIT_MASK(ENC_INTR_SRC_BIT))
#define AXI2TO1_ABN_IRQ_MASK                                  \
	(1 << ABN_IRQ_BIT_MASK(AXI2TO1_INTR_SRC_BIT))
#define DEC400_ABN_IRQ_MASK                                   \
	(1 << ABN_IRQ_BIT_MASK(DEC400_INTR_SRC_BIT))
#define UFBC_ABN_IRQ_MASK                                     \
	(1 << ABN_IRQ_BIT_MASK(UFBC_INTR_SRC_BIT))

/* external sw reset corresponding ip in the subsystem */
enum ext_sw_reset {
	IP_RESET_CORE = 0, //VCE/IM/VCD/VCDJ
	IP_RESET_AXIF,
	IP_RESET_DEC400,
	IP_RESET_AXI2TO1,
	IP_RESET_MMU,
};
#define SUBSYSTEM_RESET(RST)            ((u32)(1 << ((RST)+16)))

/* device actions for vcmd driver kthread wake up */
#define KT_ACT_WATCHDOG                 ((u32)(0x1 << 0))
#define KT_ACT_HW_TIMEOUT               ((u32)(0x1 << 1))
#define KT_ACT_CMDBUF_TIMEOUT           ((u32)(0x1 << 2))
#define KT_ACT_AXI2TO1_EXCEPTION        ((u32)(0x1 << 3))
#define KT_ACT_HW_BUS_ERR               ((u32)(0x1 << 4))
#define KT_ACT_UFBC_DECODER_ERR         ((u32)(0x1 << 5))
#define KT_ACT_SEGMENT_POLLING_TIMEOUT  ((u32)(0x1 << 6))

/* some specify hw build id for hw bug workaround process */
#define WA_BUILD_ID_2_1_1_5                 (0x2115)

#define ABN_IRQ_SCHEDULE_SLICE_RDY               0x1
#define ABN_IRQ_SCHEDULE_LINE_BUFFER_DONE        0x2
#define ABN_IRQ_SCHEDULE_BURST_CNT_UNDERFLOW     0x3

/* declarations */
#ifdef CONFIG_XRING_VPU
#define vcmd_klog(lvl, fmt, ...) xring_vcmd_klog(convert_log_level(lvl), fmt, ##__VA_ARGS__)
#else
#define vcmd_klog(lvl, fmt, ...) klog("hantro_vcmd", lvl, fmt,  ##__VA_ARGS__)
#endif

#define CMDBUF_ID_CHECK(id)                      \
	({                                           \
		int valid = 0;                           \
		if ((id) >= SLOT_NUM_CMDBUF || (id) < 0) {                       \
			vcmd_klog(LOGLVL_ERROR, "%s: error cmdbuf id!\n", __func__); \
			valid = -1;                                                  \
		}                                                                \
		valid;                                                           \
	})

/* ------------------------------------------------------
 * watch-dog state and feed mode definition
 *-------------------------------------------------------
 */
#ifdef SUPPORT_WATCHDOG
enum WD_STATE {
	WD_STATE_NONE,   // a init state
	WD_STATE_ACTIVE, // the watch-dog has been activated
	WD_STATE_PAUSE,  // the watch-dog has been paused
	WD_STATE_STOPPED // the watch-dog has been stopped
};

enum WD_FEED_MODE {
	WD_FEED_ACTIVE, // feed watch-dog
	WD_FEED_APPEND, // feed a active or stopped state watch-dog
	WD_FEED_RESUME  // feed a pause state watch-dog
};
#endif

/* ------------------------------------------------------
 * vcmd timer definition
 *-------------------------------------------------------
 */
enum vcmd_timer_id {
	VCMD_TIMER_TIMEOUT = 0x0,
	VCMD_TIMER_WATCHDOG,
	VCMD_TIMER_POLLING,

	VCMD_TIMER_MAX
};

struct vcmd_timer {
	struct timer_list timer;
	enum vcmd_timer_id id;
	u8 active;
	u8 expired;
	void *owner;

	unsigned long period;

#if (KERNEL_VERSION(4, 14, 0) > LINUX_VERSION_CODE)
	void (*func)(unsigned long);
#else
	void (*func)(struct timer_list *);
#endif
};

/* ------------------------------------------------------
 *  single linked list
 *-------------------------------------------------------
 */
typedef struct si_linked_node {
	struct si_linked_node *next;
	void *data;
} si_linked_node;

struct si_linked_list {
	spinlock_t spinlock;
	struct si_linked_node *head;
	struct si_linked_node *tail;
	struct si_linked_node nodes[SLOT_NUM_CMDBUF];
};

struct proc_obj {
	u32 total_workload;
	spinlock_t spinlock;
	wait_queue_head_t resource_waitq;
	wait_queue_head_t job_waitq;
	u32 module_type;	/* correspond to filp, indicates subsys type */

	spinlock_t job_lock;
	struct file *filp;
	struct bi_list job_done_list;
	u32 in_wait;		/* user is waiting for a specified cmdbuf run done */
};

struct noncache_mem {
	u32 *va;
	u32 size;
	ptr_t pa;		/* buffer physical address */
	ptr_t mmu_ba;	/* buffer bus address in MMU*/
	phys_addr_t mmap_pa; /* XRING self-developed code */
};

struct cmdbuf_obj {
	/* current CMDBUF type: input vce=0,
	 * IM=1,vcd=2, pege=3, jpegd=4
	 */
	u32 module_type;
	/* current CMDBUFpriority: normal=0, high=1 */
	u32 priority;
	/* workload = encoded_image_size*(rdoLevel+1)*(rdoq+1);*/
	u32 workload;
	/* current CMDBUF size, change to payload after linked  */
	u64 interrupt_ctrl;
	u32 cmdbuf_size;
	/* current CMDBUF virtual address.*/
	u32 *cmd_va;
	/*current status CMDBUF virtual address.*/
	u32 *status_va;
	/*current status CMDBUF size*/
	u32 status_size;
	/*current CMDBUF executing status.*/
	u32 executing_status;
	/* which vcmd core is assigned to.*/
	u16 core_id;
	/* used to manage CMDBUF in driver.It is a handle
	 * to identify cmdbuf.also is an interrupt vector.
	 * position in pool,same as status position.
	 */
	u16 cmdbuf_id;
	/* cmdbuf node is in dev->work_list (1) or not (0) */
	u8 cmdbuf_linked;
	/* if 0,waiting for CMDBUF finish; if 1,
	 * op code in CMDBUF has finished one by one.
	 * HANTRO_VCMD_IOCH_WAIT_CMDBUF will check this variable.
	 */
	u8 cmdbuf_run_done;
	/* if 0, wait slice ready
	 * if 1, slice has ready
	 */
	u8 slice_run_done;
	/* if 0, wait input line buffer done
	 * if 1, input line buffer has done
	 */
	u8 line_buffer_run_done;
	/* if 0, not need to remove CMDBUF;
	 * if 1, CMDBUF can be removed if it is not used by vcmd hw;
	 */
	u8 cmdbuf_need_remove;
	/* The last command is JMP (1) or END (0). */
	u8 has_jmp_cmd;
	/* JMP command will trigger JMP interrupt (1) or not. */
	u8 jmp_ie;
	/* the cmdbuf is occupied (1) or not (in free_obj_list). */
	u8 is_occupied;
	/* current CMDBUF physical address. */
	ptr_t cmd_pa;
	/*current status CMDBUF physical address.*/
	ptr_t status_pa;

	/* which cores can be uesd.*/
	u32 core_mask;
	/*file pointer occupying this obj.*/
	struct file *filp;
	/* pointer of process object occupying this obj*/
	struct proc_obj *po;
	//current status CMDBUF mmu mapping address.
	ptr_t mmu_status_ba;
	//current CMDBUF mmu mapping address.
	ptr_t mmu_cmd_ba;
	/* ufbc decoder err occured in this CMDBUF
	 *   0: not occured
	 *   1: decoder err
	 */
	u8 ufbc_decoder_err;
	/* input segment polling timeout err occured in this CMDBUF
	 *   0: not occured
	 *   1: segment polling timeout err
	 */
	u8 segment_polling_timeout;
	/* vce burst cnt underflow occured in this CMDBUF
	 *   0: not occured
	 *   1: vce burst cnt underflow err
	 */
	u8 burst_cnt_underflow;
	/*
	 * XRING self-developed code, clock management function obtains frequency
	 * value set for each frame from cmdbuf. The following macro definition is used,
	 * #if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_CM_RUNTIME)
	 */
	u64 clk_rate;
	/*
	 * XRING self-developed code, timestamp for this cmdbuf， used for slice encode.
	 * The following macro definition is used,
	 * #if defined(CONFIG_XRING_VPU) && defined(CONFIG_XRING_ENC_WFD_ENABLE)
	 */
	u64 timestamp;
};

enum subsys_module_id {
	SUB_MOD_VCMD = 0,
	SUB_MOD_MAIN,
	SUB_MOD_L2CACHE,
	SUB_MOD_MMU0,
	SUB_MOD_MMU1,
	SUB_MOD_DEC400,
	SUB_MOD_AXIFE0,
	SUB_MOD_AXIFE1,
	SUB_MOD_UFBC,
	SUB_MOD_AXI2TO1,

	SUB_MOD_MAX
};

#define CORE_TYPE_TO_SUB_MODULE(core_type)     \
({                                             \
	int ret;                                   \
	switch (core_type) {                       \
	case CORE_VCE:                             \
	case CORE_VCEJ:                            \
	case CORE_CUTREE:                          \
		ret = SUB_MOD_MAIN;                    \
		break;                                 \
	case CORE_DEC400:                          \
		ret = SUB_MOD_DEC400;                  \
		break;                                 \
	case CORE_MMU:                             \
		ret = SUB_MOD_MMU0;                    \
		break;                                 \
	case CORE_AXIFE:                           \
		ret = SUB_MOD_AXIFE0;                  \
		break;                                 \
	case CORE_UFBC:                            \
		ret = SUB_MOD_UFBC;                    \
		break;                                 \
	case CORE_VCMD:                            \
		ret = SUB_MOD_VCMD;                    \
		break;                                 \
	default:                                   \
		ret = SUB_MOD_MAX;                     \
	}; ret; })                                 \

enum vcmd_sw_init_mode {
	VCMD_INIT_NORMAL = 0,		//Not run init commands
	VCMD_INIT_TRIGGER = 1,		//Run init commands only when it is triggered
	VCMD_INIT_EXE_CMDBUF = 2,	//Run init commands before execution of each CMDBUF
};

#define DEFAULT_VCMD_INIT_MODE VCMD_INIT_TRIGGER

struct vcmd_subsys_info {
	ptr_t reg_base;		/* physical reg base addr of subsys */
	int irq;				/* irq of vcmd */

	/*input vce=0,IM=1,vcd=2,jpege=3, jpegd=4*/
	u32 sub_module_type;	/* type of main module */

	u16 reg_off[SUB_MOD_MAX];	/* reg offset of each module */
	u16 io_size[SUB_MOD_MAX]; /* reg size of each module, in bytes*/
	u32 vcmd_priority;

	u16 rreg_id[SUB_MOD_MAX];  /* start reg-id to read out when init driver */
	u16 rreg_num[SUB_MOD_MAX]; /* num of regs to read out when init driver */

	u8 *hwregs[SUB_MOD_MAX];
};

struct slice_stream_info {
	u32 output_strm_base_lsb;
	u32 output_strm_base_msb;
	u32 slice_rdy_num;
	u32 size_tbl_base_lsb;
	u32 size_tbl_base_msb;
};

struct vcmd_hw_features {
	u8 vcarb_ver; //hw support arbiter (vcarb version) or not (0)
	u8 has_init_mode;	//hw support init-mode (1) or not (0)
	u8 has_cmdbuf_timeout; //hw support cmdbuf execution timeout (1) or not (0)
	u8 has_last_cmderr_bug; //hw has last_cmderr bug (1) (v1.5.6 - v1.5.7) or not (0)
	u8 has_bus_err_bug; // hw has bus err bug (1) (v1.6.0 - v1.6.1) or not (0)
};

struct hantrovcmd_dev {
	//config of each core,such as base addr, irq,etc
	struct vcmd_subsys_info *subsys_info;
	u32 hw_version_id;
	/* main module hw build id */
	u32 hw_build_id;
	//vcmd core id for driver and sw internal use
	u32 core_id;
	u32 id_in_type;
	struct vcmd_hw_features hw_feature;

	u8 *hwregs; /* registers IO mem base */
	u32 reg_mirror[ASIC_VCMD_SWREG_AMOUNT];

	spinlock_t owner_lock_vcmd;     // mainly for HW related operation
	spinlock_t *spinlock;           //point to owner_lock_vcmd

	/* Xring-Add: repaire po deadlock */
	spinlock_t owner_po_lock;       //protect po release
	spinlock_t *po_spinlock;        //point to owner_po_lock

	struct semaphore work_sem;
	bi_list work_list;

	u32 sw_cmdbuf_rdy_num;

	//number of cmdbufs without interrupt.
	u32 duration;
	u32 state;
	u32 total_workload;

	//vcmd registers memory
	u32 *reg_mem_va;
	u32 reg_mem_sz;
	ptr_t reg_mem_ba;
	ptr_t mmu_reg_mem_ba;

	//translation offset from bus addr (ba) to physical addr (pa).
	ptr_t pa_trans_offset;
	wait_queue_head_t abort_queue_vcmd;

	wait_queue_head_t *abort_waitq;	//point to abort_queue_vcmd

	u32 abort_mode;		//0: stop when JMP/END; 1: stop curr-cmd (imediately);
	enum vcmd_sw_init_mode init_mode;

	u32 init_cmd_idx;	//for setting init cmd

	u32 aborted_cmdbuf_id;

	u8 mmu_enable;

	void *handler;		// point to vcmd_mgr
	u32 abn_irq_mask; // abnormal irq mask
	u32 intr_gate_mask;
	spinlock_t abn_irq_lock;
	u8 abn_irq_schedule;

	// vcmd timer[VCMD_TIMER_xxx]: use it by vcmd_timer_id
	struct vcmd_timer vcmd_timer[VCMD_TIMER_MAX];

#ifdef SUPPORT_WATCHDOG
	enum WD_STATE watchdog_state;
#endif

	/* device actions for wake up vcmd driver kthread
	 * refer to KT_ACT_xxx
	 */
	u32 kthread_actions;

	// a flag to indicate arbiter reset irq received
	u32 arb_reset_irq;
	// a flag to indicate arbiter err irq received
	u32 arb_err_irq;

	// workqueue: work item for interrupt bottom half
	struct work_struct _irq_work;

	struct slice_stream_info slice_strm_info;

#ifdef SUPPORT_DBGFS
	void *dbgfs_info;
#endif
	/* XRING self-developed code */
	struct workqueue_struct *wq;
	// Statistics of top and bottom half execution time
	ktime_t top_half_start, bottom_half_start;
	ktime_t bottom_half_end;
};

struct vcmd_module_mgr {
	u32 num;
	struct hantrovcmd_dev *dev[MAX_VCMD_NUM];
	struct semaphore sem; //for reserve cmdbuf
};

typedef struct {
	/* input configuration to vcmd manager */
	int subsys_num;
	struct vcmd_subsys_info core_array[MAX_VCMD_NUM];

	/* three linear buffers: vcmd buffer / status / registers */
	struct noncache_mem mem_vcmd;
	struct noncache_mem mem_status;
	struct noncache_mem mem_regs;

	//translation offset from bus addr (ba) to physical addr (pa).
	ptr_t pa_trans_offset;
	ptr_t pci_ddr_base;
	ptr_t pci_reg_base;

	struct vcmd_module_mgr module_mgr[MAX_VCMD_TYPE];

	/* cmdbuf/obj/node management*/
	struct cmdbuf_obj objs[SLOT_NUM_CMDBUF];

	struct bi_list_node nodes[SLOT_NUM_CMDBUF];		//nodes for dev work-list
	struct bi_list_node po_jobs[SLOT_NUM_CMDBUF];	//node for po job-list

	struct semaphore free_obj_sema;
	struct si_linked_list free_obj_list;

	struct hantrovcmd_dev *dev_ctx;

	u8 mmu_enable;
	u8 vcmd_irq_enabled;

	//PCIE_EN defined
	struct noncache_mem pcie_pool;	//pool for mem_vcmd, mem_status and mem_regs
	struct pci_dev *pcie_dev;

	struct proc_obj *init_po;

	struct task_struct *kthread;
	u8 stop_kthread;
	wait_queue_head_t kthread_waitq;

	struct device *dev; /* pdev->dev */

#ifdef SUPPORT_MMU
	void *g_mmu; /* pointer to MMU manager*/
#endif

#ifdef SUPPORT_DBGFS
	void *dbgfs_ctx;
#endif
	/*
	 * XRING self-developed code
	 * The following macro definition is used,
	 * #if defined CONFIG_XRING_VPU && defined CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	 */
	atomic_t ref_count; // instance num
	u32 *vcmd_reg_buf; // vcmd register buffer
	struct mutex reg_buf_lock; // vcmd register buffer lock
} vcmd_mgr_t;


struct vcmd_priv_ctx {
	void *vcmd_mgr;
	/* process object */
	void *po;
};

#define RREG_ADDR_INC			(0)
#define RREG_ADDR_FIX			(1)
#define RREG_MODE(A)			(((A) & 1) << 26)
#define RREG_G_MODE(A)			(((A) >> 26) & 1)
#define RREG_LEN(A)				(((A) & 0x3FF) << 16)
#define RREG_G_LEN(A)			((((((A) >> 16) & 0x3FF) - 1) & 0x3FF) + 1)
#define RREG_START_ADDR(A)		((A) & 0xFFFF)
struct cmd_rreg_t {
	u32 opcode;					//refer to register spec.
	u32 lsb;					//reg value buf addr [31..0]
	u32 msb;					//reg value buf addr [63..32]
	u32 padding;
};

#define JMP_RDY(A)			(((A) & 1) << 26)
#define JMP_G_RDY(A)		(((A) >> 26) & 1)
#define JMP_IE(A)			(((A) & 1) << 25)
#define JMP_G_IE(A)			(((A) >> 25) & 1)
#define JMP_NEXT_LEN(A)		((A) & 0xFFFF)
struct cmd_jmp_t {
	u32 opcode;					//refer to register spec.
	u32 lsb;					//next cmd-buf addr [31..0]
	u32 msb;					//next cmd-buf addr [63..32]
	u32 id;						//next cmd-buf id
};

#define WREG_ADDR_INC			(0)
#define WREG_ADDR_FIX			(1)
#define WREG_MODE(A)			(((A) & 1) << 26)
#define WREG_G_MODE(A)			(((A) >> 26) & 1)
#define WREG_LEN(A)				(((A) & 0x3FF) << 16)
#define WREG_G_LEN(A)			((((((A) >> 16) & 0x3FF) - 1) & 0x3FF) + 1)
#define WREG_START_ADDR(A)		((A) & 0xFFFF)
struct cmd_wreg_t {
	u32 opcode;					//refer to register spec.
	u32 data[0];
};

struct cmd_end_t {
	u32 opcode;					//refer to register spec.
	u32 padding;
};

#define CMD_SET_ADDR(cmd, ba) do { \
	(cmd)->lsb = (u32)(ba); \
	(cmd)->msb = (sizeof(ptr_t) == 4) ? 0 : ((u32)((u64)(ba) >> 32)); \
} while (0)

#ifdef CONFIG_XRING_VPU
void vcmd_reset_asic(vcmd_mgr_t *vcmd_mgr);
int vcmd_config_modules(vcmd_mgr_t *vcmd_mgr);

void xring_vce_reset_asic(void *_vcmd_mgr);
bool xring_venc_runtime_context_idled(vcmd_mgr_t *vcmd_mgr);
#else
extern int abort_vce(u8 *reg_base);

#ifdef SUPPORT_WATCHDOG
extern int watchdog_stop_vce(u8 *reg_base);
#endif
#endif

void vcmd_start(struct hantrovcmd_dev *dev);
int vcmd_abort(vcmd_mgr_t *vcmd_mgr, struct hantrovcmd_dev *dev,
					u32 *aborted_id);
void _vcmd_kthread_wakeup(vcmd_mgr_t *vcmd_mgr);
int vcmd_pm_resume(void *handler);
int vcmd_pm_suspend(void *handler);
void _dbg_log_instr(u32 offset, u32 instr, u32 *size, char *str);

#ifdef __cplusplus
}
#endif
#endif
