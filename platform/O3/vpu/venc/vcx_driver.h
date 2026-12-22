/* SPDX-License-Identifier: GPL-2.0  WITH Linux-syscall-note OR BSD-3-Clause */

#ifndef _VCX_DRIVER_H_
#define _VCX_DRIVER_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __FREERTOS__

#include "base_type.h"
#include "osal.h"
#include "dev_common_freertos.h"
#elif defined(__linux__)
#include <linux/ioctl.h>
#else

#endif
#ifdef SUPPORT_MMU
#include "vcx_mmu.h"
#endif
#ifdef SUPPORT_AXIFE
#include "vcx_axife.h"
#endif
#include "xring_enc_dvfs.h"

#ifdef __FREERTOS__

#define BIT(a) (1 << (a))
#elif defined(__linux__)
#undef ptr_t
#define ptr_t PTR_T_KERNEL
typedef u64 ptr_t;
typedef size_t addr_t;
#endif

#define XRING_IOCH_TRY_AGAIN 256

#define ENC_HW_ID1                  0x90009100
#define ENC_HW_ID2                  0x90004000
#define CORE_INFO_MODE_OFFSET       31
#define CORE_INFO_AMOUNT_OFFSET     28

#define SLOT_NUM_CMDBUF    (127)

#define HANTRO_IOC_MAGIC 'k'

#define HANTRO_IOCG_HWOFFSET                           _IOR(HANTRO_IOC_MAGIC,  3, unsigned long *)
#define HANTRO_IOCG_HWIOSIZE                           _IOR(HANTRO_IOC_MAGIC,  4, unsigned int *)
#define HANTRO_IOC_CLI                                 _IO(HANTRO_IOC_MAGIC,  5)
#define HANTRO_IOC_STI                                 _IO(HANTRO_IOC_MAGIC,  6)
#define HANTRO_IOCX_VIRT2BUS                           _IOWR(HANTRO_IOC_MAGIC,  7, unsigned long *)
#define HANTRO_IOCH_ARDRESET                           _IO(HANTRO_IOC_MAGIC, 8)
#define HANTRO_IOCG_SRAMOFFSET                         _IOR(HANTRO_IOC_MAGIC,  9, unsigned long *)
#define HANTRO_IOCG_SRAMEIOSIZE                        _IOR(HANTRO_IOC_MAGIC,  10, unsigned int *)
#define HANTRO_IOCH_ENC_RESERVE                        _IOR(HANTRO_IOC_MAGIC, 11, unsigned int *)
#define HANTRO_IOCH_ENC_RELEASE                        _IOR(HANTRO_IOC_MAGIC, 12, unsigned int *)
#define HANTRO_IOCG_CORE_NUM                           _IOR(HANTRO_IOC_MAGIC, 13, unsigned int *)
#define HANTRO_IOCG_CORE_INFO                          _IOR(HANTRO_IOC_MAGIC, 14, SUBSYS_CORE_INFO *)
#define HANTRO_IOCG_CORE_WAIT                          _IOR(HANTRO_IOC_MAGIC, 15, unsigned int *)
#define HANTRO_IOCG_ANYCORE_WAIT                       _IOR(HANTRO_IOC_MAGIC, 16, CORE_WAIT_OUT *)
#define HANTRO_IOCG_ENABLE_CORE                        _IOR(HANTRO_IOC_MAGIC, 17, unsigned int *)

#define HANTRO_IOCH_GET_CMDBUF_PARAMETER               _IOWR(HANTRO_IOC_MAGIC, 25, struct cmdbuf_mem_parameter *)
#define HANTRO_IOCH_GET_CMDBUF_POOL_SIZE               _IOWR(HANTRO_IOC_MAGIC, 26, unsigned long)
#define HANTRO_IOCH_SET_CMDBUF_POOL_BASE               _IOWR(HANTRO_IOC_MAGIC, 27, unsigned long)
#define HANTRO_IOCH_GET_VCMD_PARAMETER                 _IOWR(HANTRO_IOC_MAGIC, 28, struct config_parameter *)
#define HANTRO_IOCH_RESERVE_CMDBUF                     _IOWR(HANTRO_IOC_MAGIC, 29, struct exchange_parameter *)
#define HANTRO_IOCH_LINK_RUN_CMDBUF                    _IOR(HANTRO_IOC_MAGIC, 30, u16 *)
#define HANTRO_IOCH_WAIT_CMDBUF                        _IOR(HANTRO_IOC_MAGIC, 31, u16 *)
#define HANTRO_IOCH_RELEASE_CMDBUF                     _IOR(HANTRO_IOC_MAGIC, 32, u16 *)

#define HANTRO_IOCH_GET_VCMD_ENABLE                    _IOWR(HANTRO_IOC_MAGIC, 50, unsigned long)
#define HANTRO_IOCH_GET_MMU_ENABLE                     _IOWR(HANTRO_IOC_MAGIC, 51, unsigned long)
#define HANTRO_IOCH_SET_FIXED_FREQ                     _IOWR(HANTRO_IOC_MAGIC, 52, u32)
#define HANTRO_IOCH_GET_PM_SUPPORT                     _IOWR(HANTRO_IOC_MAGIC, 52, unsigned long)
#define HANTRO_IOCH_WRITE_CORE_REGS                    _IOW(HANTRO_IOC_MAGIC, 53, struct core_regs_wr *)

#define GET_ENCODER_IDX(type_info)                    (CORE_VCE)
#define CORETYPE(core)                                (1 << (core))
#define HANTRO_IOC_MAXNR                              60

#define MAX_CMDBUF_PRIORITY_TYPE   2

#ifndef MAX_SUBSYS_NUM
#define MAX_SUBSYS_NUM     4
#endif
#ifndef HXDEC_MAX_CORES
#define HXDEC_MAX_CORES    MAX_SUBSYS_NUM
#endif
#define MAX_VCMD_CORE_NUM  MAX_SUBSYS_NUM

#define CMDBUF_PRIORITY_NORMAL     0
#define CMDBUF_PRIORITY_HIGH       1

#define EXCH_PRIO_BIT                    0
#define EXCH_END_CMD_BIT                 1

#define EXCH_BIT_MASK(bit)               (1 << (bit))
#define EXCH_S_BIT(param, bit)           ((param) |= EXCH_BIT_MASK(bit))
#define EXCH_G_BIT(param, bit)           (((param) & EXCH_BIT_MASK(bit)) >> (bit))

#define UNSIGNED_OPCODE(A)        ((u32)(A))
#define OPCODE_MASK               (UNSIGNED_OPCODE(0x1F) << 27)
#define OPCODE_WREG               (UNSIGNED_OPCODE(0x01) << 27)
#define OPCODE_END                (UNSIGNED_OPCODE(0x02) << 27)
#define OPCODE_NOP                (UNSIGNED_OPCODE(0x03) << 27)
#define OPCODE_RREG               (UNSIGNED_OPCODE(0x16) << 27)
#define OPCODE_INT                (UNSIGNED_OPCODE(0x18) << 27)
#define OPCODE_JMP                (UNSIGNED_OPCODE(0x19) << 27)
#define OPCODE_STALL              (UNSIGNED_OPCODE(0x09) << 27)
#define OPCODE_CLRINT             (UNSIGNED_OPCODE(0x1a) << 27)
#define OPCODE_JMP_RDY0           (UNSIGNED_OPCODE(0x19) << 27)
#define OPCODE_JMP_RDY1           ((UNSIGNED_OPCODE(0x19) << 27) | (1 << 26))
#define OPCODE_M2M                (UNSIGNED_OPCODE(0x1b) << 27)
#define OPCODE_MSET               (UNSIGNED_OPCODE(0x1c) << 27)
#define OPCODE_M2MP               (UNSIGNED_OPCODE(0x1d) << 27)
#define JMP_IE_1                  BIT(25)
#define JMP_RDY_1                 BIT(26)

#define CLRINT_OPTYPE_READ_WRITE_1_CLEAR         0
#define CLRINT_OPTYPE_READ_WRITE_0_CLEAR         1
#define CLRINT_OPTYPE_READ_CLEAR                 2

#define VCE_FRAME_RDY_INT_MASK                        0x0001
#define VCE_CUTREE_RDY_INT_MASK                       0x0002
#define VCE_DEC400_INT_MASK                           0x0004
#define VCE_L2CACHE_INT_MASK                          0x0008
#define VCE_MMU_INT_MASK                              0x0010
#define CUTREE_MMU_INT_MASK                               0x0020

#define VCD_FRAME_RDY_INT_MASK                        0x0100
#define VCD_DEC400_INT_MASK                           0x0400
#define VCD_L2CACHE_INT_MASK                          0x0800
#define VCD_MMU_INT_MASK                              0x1000

#define VCD_DEC400_INT_MASK_1_1_1                      0x0200
#define VCD_L2CACHE_INT_MASK_1_1_1                     0x0400
#define VCD_MMU_INT_MASK_1_1_1                         0x0800

#define VCMD_HW_ID                 0x4342
#define HW_ID_1_0_C                0x43421001
#define HW_ID_1_1_1                0x43421101
#define HW_ID_1_1_2                0x43421102
#define HW_ID_1_1_3                0x43421103
#define HW_ID_1_2_1                0x43421201
#define HW_ID_1_5_0                0x43421500
#define HW_ID_1_5_2                0x43421502
#define HW_ID_1_5_3                0x43421503
#define HW_ID_1_5_4                0x43421504
#define HW_ID_1_5_7                0x43421507
#define HW_ID_1_5_9                0x43421509
#define HW_ID_1_5_10               0x4342150A
#define HW_ID_1_6_0                0x43421600
#define HW_ID_1_6_1                0x43421601

#define VCARB_VERSION_2_0         0x2
#define VCARB_VERSION_3_0         0x3

#define VCMD_LINE_BUFFER_INTERRUPT 3
#define VCMD_SLICE_RDY_INTERRUPT   2
#define VCMD_SLICE_RDY_NUM         1

#define PLATFORM_FREQUENCY                        (1190400000L)

#define ONE_JOB_WAIT_TIME                        (500)

#define CYCLE_TO_CPU_TIME                     (1000000000L / PLATFORM_FREQUENCY)

extern u32 arbiter_timewindow;
#define VCMD_ARBITER_RESET_TIME ((1 << arbiter_timewindow) * \
								  CYCLE_TO_CPU_TIME / 1000000)

#define SW_TIMEOUT_TIME_FOR_ARBITER        (ONE_JOB_WAIT_TIME * 10)

#define VCMD_TIMER_POLLING_INTERVAL              (20)
#define VCMD_TIMER_TIMEOUT_INTERVAL              (350)
#define TIMER_POLLING_ISR_INTERVAL               VCMD_TIMER_POLLING_INTERVAL

#ifndef ASIC_SWREG_AMOUNT
#define ASIC_SWREG_AMOUNT                  551
#endif

#ifdef HANTROVCMD_ENABLE_IP_SUPPORT
#define VCMD_REG_ID_SW_INIT_CMD0        32
#define ASIC_VCMD_SWREG_AMOUNT          64
#else
#define ASIC_VCMD_SWREG_AMOUNT          31
#endif

#define ENCODER_REGISTER_SIZE              ASIC_SWREG_AMOUNT
#define DECODER_REGISTER_SIZE              512
#define IM_REGISTER_SIZE                   ASIC_SWREG_AMOUNT
#define JPEG_ENCODER_REGISTER_SIZE         ASIC_SWREG_AMOUNT
#define JPEG_DECODER_REGISTER_SIZE         512
#define AXI2TO1_REGISTER_SIZE             11

#define VCMD_REGISTER_SIZE                 ASIC_VCMD_SWREG_AMOUNT

#define DEC400_REGISTER_SIZE               1600
#define MMU_REGISTER_SIZE                  500
#define L2CACHE_REGISTER_SIZE              500
#define AXIFE_REGISTER_SIZE                500
#define UFBC_REGISTER_SIZE                 32
#define SLCIE_ADDR_OFFSET                  0x100

#define ASIC_STATUS_SEGMENT_READY       0x1000
#define ASIC_STATUS_FUSE_ERROR          0x200
#define ASIC_STATUS_SLICE_READY         0x100
#define ASIC_STATUS_LINE_BUFFER_DONE    0x080
#define ASIC_STATUS_POLL_SLICEINFO_TIMEOUT 0x2000
#ifdef LOW_LATENCY_SLICEINFO_SUPPORT
#define SLICEINFO_ADDR_OFFSET              0x200
#endif

#define ASIC_STATUS_UFBC_DEC_ERR 0x4000
#define ASIC_STATUS_UFBC_CFG_ERR 0x8000

#define ASIC_STATUS_SBI_TIMEOUT 0x10000
#define ASIC_STATUS_SBI_OUT_OF_SYNC 0x20000
#define ASIC_STATUS_SBI_OUT_OF_SYNC_1 0x40000
#define ASIC_STATUS_SBI_OUT_OF_SYNC_2 0x80000

#define ASIC_STATUS_HW_TIMEOUT 0x040

#define ASIC_STATUS_BUFF_FULL           0x020
#define ASIC_STATUS_HW_RESET            0x010
#define ASIC_STATUS_ERROR               0x008
#define ASIC_STATUS_BURST0_ERROR        0x2000000
#define ASIC_STATUS_BURST_CNT_UNDERFLOW 0x4000000
#define ASIC_STATUS_FRAME_READY         0x004
#define ASIC_IRQ_LINE                   0x001
#define ASIC_STATUS_ALL       (ASIC_STATUS_SEGMENT_READY |\
			       ASIC_STATUS_FUSE_ERROR |\
			       ASIC_STATUS_SLICE_READY |\
			       ASIC_STATUS_LINE_BUFFER_DONE |\
			       ASIC_STATUS_HW_TIMEOUT |\
			       ASIC_STATUS_BUFF_FULL |\
			       ASIC_STATUS_HW_RESET |\
			       ASIC_STATUS_ERROR |\
			       ASIC_STATUS_BURST0_ERROR |\
				   ASIC_STATUS_BURST_CNT_UNDERFLOW |\
			       ASIC_STATUS_FRAME_READY |\
				   ASIC_STATUS_UFBC_DEC_ERR |\
			       ASIC_STATUS_SBI_OUT_OF_SYNC |\
			       ASIC_STATUS_SBI_TIMEOUT     |\
				   ASIC_STATUS_UFBC_CFG_ERR |\
				   ASIC_STATUS_POLL_SLICEINFO_TIMEOUT |\
				   ASIC_STATUS_SBI_OUT_OF_SYNC_1 |\
				   ASIC_STATUS_SBI_OUT_OF_SYNC_2)

enum {
	CORE_VCE = 0,
	CORE_VCEJ = 1,
	CORE_CUTREE = 2,
	CORE_DEC400 = 3,
	CORE_MMU = 4,
	CORE_L2CACHE = 5,
	CORE_AXIFE = 6,
	CORE_APBFT = 7,
	CORE_MMU_1 = 8,
	CORE_AXIFE_1 = 9,
	CORE_UFBC = 10,
	CORE_VCMD = 11,
	CORE_MAX
};

enum vcmd_module_type {
	VCMD_TYPE_ENCODER = 0,
	VCMD_TYPE_CUTREE,
	VCMD_TYPE_DECODER,
	VCMD_TYPE_JPEG_ENCODER,
	VCMD_TYPE_JPEG_DECODER,
	MAX_VCMD_TYPE
};

struct cmdbuf_mem_parameter {
	u32 *cmd_virt_addr;
	ptr_t cmd_phy_addr;
	ptr_t cmd_hw_addr;
	u32 cmd_total_size;
	u16 cmd_unit_size;
	u32 *status_virt_addr;
	ptr_t status_phy_addr;
	ptr_t status_hw_addr;
	u32 status_total_size;
	u16 status_unit_size;
	ptr_t base_ddr_addr;

	u32 *reg_virt_addr;
	ptr_t reg_phy_addr;
	ptr_t reg_hw_addr;
	u32 reg_total_size;
	u32 reg_unit_size;
};

struct config_parameter {
	u16 module_type;
	u16 vcmd_core_num;
	u16 submodule_main_addr;
	u16 status_main_addr;
	u16 submodule_dec400_addr;
	u16 status_dec400_addr;
	u16 submodule_L2Cache_addr;
	u16 status_L2Cache_addr;

	u16 submodule_MMU_addr[2];
	u16 status_MMU_addr[2];
	u16 submodule_axife_addr[2];
	u16 status_axife_addr[2];
	u16 submodule_ufbc_addr;
	u16 status_ufbc_addr;
	u32 vcmd_hw_version_id;
	u32 vcmd_priority[MAX_VCMD_CORE_NUM];
};

struct exchange_parameter {

	u64 interrupt_ctrl;
	u16 module_type;
	u16 cmdbuf_size;
	u16 cmdbuf_id;
	u16 core_id;
	u16 core_mask;

	u16 input_mask;

	u32 slice_num;
	u32 slice_en;

	struct XRingEncFreq xring_freq;
	u64 timestamp;
	u16 priority;

};

#define CORE_REGS_WR_NUM    16
struct core_regs_wr {
	u32 id;
	u32 type;
	u32 reg_num;
	u32 reg_id;
	u32 reg_val[CORE_REGS_WR_NUM];
};

typedef struct CoreWaitOut {
	u32 job_id[4];
	u32 irq_status[4];
	u32 irq_num;
} CORE_WAIT_OUT;

typedef struct {
	u32 subsys_idx;
	u32 core_type;
	unsigned long offset;
	u32 reg_size;
	int irq;
} CORE_CONFIG;

typedef struct {
	unsigned long base_addr;
	u32 iosize;
	u32 resource_shared;
	u32 asic_id;
} SUBSYS_CONFIG;

typedef struct {
	u32 type_info;
	unsigned long offset[CORE_MAX];
	unsigned long regSize[CORE_MAX];
	int irq[CORE_MAX];
} SUBSYS_CORE_INFO;

typedef struct {
	SUBSYS_CONFIG cfg;
	SUBSYS_CORE_INFO core_info;
} SUBSYS_DATA;

#ifdef __cplusplus
}
#endif

#endif
