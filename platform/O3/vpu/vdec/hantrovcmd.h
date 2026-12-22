/* SPDX-License-Identifier: GPL-2.0  WITH Linux-syscall-note OR BSD-3-Clause */

#ifndef _VC8000_VCMD_DRIVER_H_
#define _VC8000_VCMD_DRIVER_H_
#ifdef __FREERTOS__
#include "basetype.h"
#include "dev_common_freertos.h"
#elif defined(__linux__)
#include <linux/ioctl.h>
#endif
#include "xring_dec_dvfs.h"

#ifdef __FREERTOS__
typedef u64 ptr_t;
#elif defined(__linux__)
#undef addr_t
#define addr_t ADDR_T_VCMD
typedef u64 addr_t;
#undef mmu_iova
#define mmu_iova MMU_IOVA_VCMD
#ifdef SUPPORT_48PA_MMU
typedef u64 mmu_iova;
#else
typedef u32 mmu_iova;
#endif
#endif

#define HANTRO_VCMD_IOC_MAGIC  'v'

#define HANTRO_VCMD_IOCH_GET_CMDBUF_PARAMETER                                  \
	_IOWR(HANTRO_VCMD_IOC_MAGIC, 20, struct cmdbuf_mem_parameter *)
#define HANTRO_VCMD_IOCH_GET_CMDBUF_POOL_SIZE                                  \
	_IOWR(HANTRO_VCMD_IOC_MAGIC, 21, unsigned long)
#define HANTRO_VCMD_IOCH_SET_CMDBUF_POOL_BASE                                  \
	_IOWR(HANTRO_VCMD_IOC_MAGIC, 22, unsigned long)

#define HANTRO_VCMD_IOCH_GET_VCMD_PARAMETER                                    \
	_IOWR(HANTRO_VCMD_IOC_MAGIC, 24, struct config_parameter *)

#define HANTRO_VCMD_IOCH_RESERVE_CMDBUF                                        \
	_IOWR(HANTRO_VCMD_IOC_MAGIC, 25, struct exchange_parameter *)

#define HANTRO_VCMD_IOCH_LINK_RUN_CMDBUF _IOWR(HANTRO_VCMD_IOC_MAGIC, 26, u16 *)
#define HANTRO_VCMD_IOCH_WAIT_CMDBUF _IOWR(HANTRO_VCMD_IOC_MAGIC, 27, struct wait_cmdbuf)
#define HANTRO_VCMD_IOCH_RELEASE_CMDBUF _IOR(HANTRO_VCMD_IOC_MAGIC, 28, u16 *)

#define HANTRO_VCMD_IOCH_PUSH_SLICE_REG _IOR(HANTRO_VCMD_IOC_MAGIC, 41, void *)
#define HANTRO_VCMD_IOCH_ABORT_CMDBUF _IOR(HANTRO_VCMD_IOC_MAGIC, 42, u16 *)
#define HANTRO_VCMD_IOCH_DROP_OWNER   _IOWR(HANTRO_VCMD_IOC_MAGIC, 43, void *)
#define HANTRO_VCMD_IOCH_WAIT_OWNER_DONE                                       \
	_IOR(HANTRO_VCMD_IOC_MAGIC, 44, void *)
#define HANTRO_VCMD_TOCH_GET_CMDBUF_STATUS                                     \
	_IOWR(HANTRO_VCMD_IOC_MAGIC, 45, struct wait_cmdbuf)
#define HANTRO_VCMD_IOCH_RELEASE_OWNERS   _IOWR(HANTRO_VCMD_IOC_MAGIC, 46, void *)
#define HANTRO_VCMD_IOCH_RELEASE_OWNER   _IOWR(HANTRO_VCMD_IOC_MAGIC, 47, void *)

#define HANTRO_VCMD_IOC_MAXNR 50

#define MAX_CMDBUF_PRIORITY_TYPE          2

#define CMDBUF_PRIORITY_NORMAL            0
#define CMDBUF_PRIORITY_HIGH              1

#define EXCH_PRIO_BIT                    0
#define EXCH_END_CMD_BIT                 1

#define EXCH_BIT_MASK(bit)               (1 << (bit))
#define EXCH_S_BIT(param, bit)           ((param) |= EXCH_BIT_MASK(bit))
#define EXCH_G_BIT(param, bit)           (((param) & EXCH_BIT_MASK(bit)) >> (bit))

#define SLOT_NUM_CMDBUF						(127)

#define VCMD_POOL_TOTAL_SIZE	(5 * 1024 * 1024)

#define SLOT_SIZE_CMDBUF		(512 * 4 * 4)
#define SLOT_SIZE_STATUSBUF		(512 * 4 * 4)

#define SLOT_SIZE_REGBUF		(4 * 1024)

#define MIN_SIZE_CMDBUF         (32)
#define MAX_SIZE_CMDBUF         SLOT_SIZE_CMDBUF

#define VCMD_HW_ID                  0x4342
#define HW_ID_1_0_C                 0x43421001
#define HW_ID_1_1_1                 0x43421101
#define HW_ID_1_1_2                 0x43421102
#define HW_ID_1_1_3                 0x43421103
#define HW_ID_1_2_1                 0x43421201
#define HW_ID_1_5_0                 0x43421500
#define HW_ID_1_5_4                 0x43421504
#define HW_ID_1_5_7                 0x43421507
#define HW_ID_1_5_9                 0x43421509
#define HW_ID_1_5_10                0x4342150A
#define HW_ID_1_6_0                 0x43421600
#define HW_ID_1_6_1                 0x43421601

#define VCD_HW_ID                  0x9001

#define VCARB_VERSION_2_0         0x2
#define VCARB_VERSION_3_0         0x3

#define CMDBUF_EXE_STATUS_OK                     0
#define CMDBUF_EXE_STATUS_CMDERR                 1
#define CMDBUF_EXE_STATUS_BUSERR                 2
#define CMDBUF_EXE_STATUS_ABORTED                3
#define CMDBUF_EXE_STATUS_CMDBUF_TIMEOUT         4
#define CMDBUF_EXE_STATUS_SLICE_DECODING_SUSPEND 5
#define CMDBUF_EXE_STATUS_SLICE_DECODING_ABORTED 6
#define CMDBUF_EXE_STATUS_LAST_CMDERR            7

#define ANY_CMDBUF_ID 0xFFFF

#define PLATFORM_FREQUENCY                        (960000000L)

#define CYCLE_TO_CPU_TIME                     (1000000000L / PLATFORM_FREQUENCY)

extern u32 arbiter_timewindow;
#define VCMD_ARBITER_RESET_TIME ((1 << arbiter_timewindow) * \
								  CYCLE_TO_CPU_TIME / 1000000)

#define ONE_JOB_WAIT_TIME                        (1100)

#define ONE_SLICE_WAIT_TIME                      (500)

#define SW_TIMEOUT_TIME_FOR_ARBITER              (ONE_JOB_WAIT_TIME * 10)

#define VCMD_TIMER_POLLING_INTERVAL              (20)
#define VCMD_TIMER_TIMEOUT_INTERVAL              (350)
#define VCMD_TIMER_BUFFER_EMPTY_INTERVAL         (ONE_SLICE_WAIT_TIME * 10)

#define TIMER_POLLING_ISR_INTERVAL         VCMD_TIMER_POLLING_INTERVAL

#define STATUS_BUF_OFF_VCD_BUS_ERR        1

enum vcmd_module_type {
	VCMD_TYPE_ENCODER = 0,
	VCMD_TYPE_CUTREE,
	VCMD_TYPE_DECODER,
	VCMD_TYPE_JPEG_ENCODER,
	VCMD_TYPE_JPEG_DECODER,
	MAX_VCMD_TYPE
};

struct cmdbuf_mem_parameter {
	u32 *virt_cmdbuf_addr;

	addr_t phy_cmdbuf_addr;

	mmu_iova mmu_phy_cmdbuf_addr;

	u32 cmdbuf_total_size;

	u16 cmdbuf_unit_size;
	u32 *virt_status_cmdbuf_addr;

	addr_t phy_status_cmdbuf_addr;

	mmu_iova mmu_phy_status_cmdbuf_addr;

	u32 status_cmdbuf_total_size;

	u16 status_cmdbuf_unit_size;

	u32 *virt_vcmd_regbuf_addr;

	addr_t phy_vcmd_regbuf_addr;

	mmu_iova mmu_phy_vcmd_regbuf_addr;

	u32 vcmd_regbuf_total_size;

	u32 vcmd_regbuf_unit_size;

	addr_t base_ddr_addr;
};

struct config_parameter {

	u16 module_type;

	u16 vcmd_core_num;

	u16 submodule_main_addr;

	u16 submodule_dec400_addr;

	u16 submodule_MMU_addr;

	u16 submodule_MMUWrite_addr;

	u16 submodule_axife_addr;
	u32 vcmd_hw_version_id;
};

struct exchange_parameter {

	void *owner;

	u64 interrupt_ctrl;

	u16 module_type;

	u16 cmdbuf_size;

	u16 cmdbuf_id;

	u16 core_id;

	u16 core_mask;

	u16 input_mask;

	struct XRingDecFreq xring_freq;
};

struct wait_cmdbuf {
	u32 exe_status;
	u16 id;
};

struct vcmd_priv_ctx {
	void *vcmd_mgr;

	void *po;
};

#endif
