/* SPDX-License-Identifier: GPL-2.0  WITH Linux-syscall-note OR BSD-3-Clause */

#ifndef _HANTRODEC_H_
#define _HANTRODEC_H_
#ifdef __FREERTOS__
#include "basetype.h"
#include "dev_common_freertos.h"
#elif defined(__linux__)
#include <linux/ioctl.h>
#include <linux/types.h>
#ifdef SUPPORT_MMU
#include "common/hantrommu.h"
#endif
#else

#endif
#include "hantrovcmd.h"

enum CoreType {

	HW_VCD = 0,
	HW_VCDJ,
	HW_BIGOCEAN,
	HW_VCMD,
	HW_MMU,
	HW_MMU_WR,
	HW_DEC400,

	HW_AXIFE,
	HW_AFBC,
	HW_ARB,
	HW_AXI2TO1,
	HW_CORE_MAX
};

struct core_desc {
	__u32 id;
	__u32 type;
	__u32 *regs;
	__u32 size;
	__u32 reg_id;
};

struct regsize_desc {
	__u32 slice;
	__u32 id;
	__u32 type;
	__u32 size;
};

struct core_param {
	__u32 slice;
	__u32 id;
	__u32 type;
	__u32 size;
	__u32 asic_id;
};

struct subsys_desc {
	__u32 subsys_num;
	__u32 subsys_vcmd_num;
};

struct axife_cfg {
	__u8 axi_rd_chn_num;
	__u8 axi_wr_chn_num;
	__u8 axi_rd_burst_length;
	__u8 axi_wr_burst_length;
	__u8 fe_mode;
	__u32 id;
};

struct apbfilter_cfg {
	__u32 nbr_mask_regs;
	__u32 mask_reg_offset;
	__u32 page_sel_addr;
	__u8 num_mode;
	__u8 mask_bits_per_reg;
	__u32 id;
	__u32 type;
	__u32 has_apbfilter;
};

#define ANY_ID ANY_CMDBUF_ID

struct reg_desc {
	__u32 reg_id;
	__u32 reg_data;
};

#define STORE_REGS_NUM     16
struct subsys_regs_desc {
	__u32 id;
	__u32 reg_num;

	struct reg_desc regs[STORE_REGS_NUM];
};

#define HANTRODEC_IOC_MAGIC 'k'

#define HANTRODEC_HW_PERFORMANCE    _IO(HANTRODEC_IOC_MAGIC, 2)
#define HANTRODEC_IOCGHWOFFSET _IOR(HANTRODEC_IOC_MAGIC, 3, unsigned long *)
#define HANTRODEC_IOCGHWIOSIZE                                                 \
	_IOR(HANTRODEC_IOC_MAGIC, 4, struct regsize_desc *)

#define HANTRODEC_IOC_CLI _IO(HANTRODEC_IOC_MAGIC, 5)
#define HANTRODEC_IOC_STI _IO(HANTRODEC_IOC_MAGIC, 6)
#define HANTRODEC_IOC_MC_OFFSETS _IOR(HANTRODEC_IOC_MAGIC, 7, unsigned long *)
#define HANTRODEC_IOC_MC_CORES _IOR(HANTRODEC_IOC_MAGIC, 8, unsigned int *)

#define HANTRODEC_IOCS_DEC_PUSH_REG                                            \
	_IOW(HANTRODEC_IOC_MAGIC, 9, struct core_desc *)

#define HANTRODEC_IOCH_DEC_RESERVE _IO(HANTRODEC_IOC_MAGIC, 11)
#define HANTRODEC_IOCT_DEC_RELEASE _IO(HANTRODEC_IOC_MAGIC, 12)
#define HANTRODEC_IOCT_DEC_RELEASE_OWNERS _IO(HANTRODEC_IOC_MAGIC, 13)

#define HANTRODEC_IOCX_DEC_WAIT                                                \
	_IOWR(HANTRODEC_IOC_MAGIC, 15, struct core_desc *)

#define HANTRODEC_IOCS_DEC_PULL_REG                                            \
	_IOWR(HANTRODEC_IOC_MAGIC, 17, struct core_desc *)

#define HANTRODEC_IOCG_CORE_WAIT _IOR(HANTRODEC_IOC_MAGIC, 19, int *)

#define HANTRODEC_IOX_ASIC_ID                                                  \
	_IOWR(HANTRODEC_IOC_MAGIC, 20, struct core_param *)

#define HANTRODEC_IOCG_CORE_ID _IOR(HANTRODEC_IOC_MAGIC, 21, unsigned long)

#define HANTRODEC_IOCS_DEC_WRITE_REG                                           \
	_IOW(HANTRODEC_IOC_MAGIC, 22, struct core_desc *)

#define HANTRODEC_IOCS_DEC_READ_REG                                            \
	_IOWR(HANTRODEC_IOC_MAGIC, 23, struct core_desc *)

#define HANTRODEC_IOX_ASIC_BUILD_ID _IOWR(HANTRODEC_IOC_MAGIC, 24, __u32 *)

#define HANTRODEC_IOX_SUBSYS                                                   \
	_IOWR(HANTRODEC_IOC_MAGIC, 25, struct subsys_desc *)

#define HANTRODEC_DEBUG_STATUS _IO(HANTRODEC_IOC_MAGIC, 29)

#define HANTRODEC_IOCS_DEC_WRITE_APBFILTER_REG                                 \
	_IOW(HANTRODEC_IOC_MAGIC, 30, struct core_desc *)

#define HANTRODEC_IOC_APBFILTER_CONFIG                                         \
	_IOR(HANTRODEC_IOC_MAGIC, 31, struct apbfilter_cfg *)

#define HANTRODEC_IOC_AXIFE_CONFIG                                             \
	_IOR(HANTRODEC_IOC_MAGIC, 32, struct axife_cfg *)

#define HANTRODEC_IOC_MAXNR 32

#endif
