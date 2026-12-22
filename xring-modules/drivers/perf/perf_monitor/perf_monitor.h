/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef __LINUX_PERF_MONITOR_H__
#define __LINUX_PERF_MONITOR_H__

#define DEV_NAME "perf_monitor"

/* IOCTL magic number */
#define PERF_MONITOR_IOC_MAGIC		'P'
#define PERF_MONITOR_IOC_START		_IOW(PERF_MONITOR_IOC_MAGIC, 0x01, struct perf_ioctl_start_args)
#define PERF_MONITOR_IOC_STOP		_IO(PERF_MONITOR_IOC_MAGIC, 0x02)

#define MIN_ACCU		0x3
#define MAX_ACCU		0x1f4
#define MAX_TIME		1000
#define BIT_NUM			32
#define DATA_SIZE		32
#define P_DATA_SIZE		64
#define CHANNEL_SHIFT		63
#define ALL_CHANNEL		96
#define ACCU_CONVERT		209
#define CHANNEL_OPEN		0
#define MARK_ONE		1
#define MID_CNT			1010101
#define FILTER_MAINBUS		0x10000
#define FILTER_NPU		0x1E00000
#define FILTER_DMC		0x1E000000
#define FILTER_CPU		0x20000000
#define REG_SHIFT_8		8
#define REG_WIN_EN		(0x1 << 0)
#define REG_CFG_STOP		(0x1 << 1)
#define P_CFG_STOP		(0x1 << 0)
#define REG_COMMON		0x3
#define MASK_FF			0xFF00000000
#define MSK_L			0xFFFFFFFF
#define MSK_H			0xFFFFFFFF00000000
#define CONVERSION		0xF4240
#define CLEAR_INT		0xF
#define DERESET			1
#define PCLK			5
#define NSTOUS			0x3E8

#define DATA_IRQ		0xB
#define DATA_ERR_IRQ		0x2
#define PD_IRQ			0x4

#define CRG_SHIFT		0x4
#define MID_CLEAR		0

#define CRG_LONGTH		0x10
#define CRG_SHIFT		0x4
#define SIMPLE_RANGE		0xFFF
#define AFBC_RANGE		0x1000
#define AFBC_SHIFT		12
#define DDR_RANGE		0x2000
#define DDR_SHIFT		13
#define PATTERN_RANGE		0x4000
#define PATTERN_SHIFT		14
#define TIME_RANGE		0xFFFFFFFFFFFF8000
#define TIME_SHIFT		15
#define TIME_RANGE_TEMP		0xFFFF8000
#define PD_TIMEOUT_TEMP		0xFFFF00000000
#define PD_TIMEOUT_SHIFT		32
#define GATE_TIMEOUT_TEMP		0xFFFF000000000000
#define GATE_TIMEOUT_SHIFT		48
#define TIME_SWITCH		1000000 //s->us

#define URGG_WRAP1_RANGE	0x1F
#define URGG_WRAP2_RANGE	0x3E0
#define URGG_WRAP2_SHIFT	5
#define URGG_WRAP3_RANGE	0x7C00
#define URGG_WRAP3_SHIFT	10
#define URGG_WRAP4_RANGE	0xF8000
#define URGG_WRAP4_SHIFT	15

#define Media1_CRG_CLK_OFFSET  0x0040
#define Media1_VCRG_CLK_OFFSET 0x0060
#define Media1_CRG_SOFT_RESETS 0x0090
#define Media1_CRG_RESET_VALUE 0x07c0
#define Media1_CRG_CLK_VALUE   0x3e07c000
#define VDEC_TBU_RESET_VALUE   0x0020
#define VDEC_TBU_CLK_VALUE     0x0048
#define VDEC_TCU_CLK_OFFSET    0x0020
#define VDEC_TCU_CLK_VALUE     0x50000
#define VDEC_TCU_RESET_VALUE   0x0800

#define ISP_CRG_CLK_OFFSET     0x0250
#define ISP_CRG_SOFT_RESETS    0x0270
#define ISP_CRG_CLK_VALUE      0x8080
#define ISP_CRG_RESET_VALUE    0x800000
#define VENC_CRG_CLK_OFFSET    0x0010
#define VENC_CRG_SOFT_RESETS   0x0090
#define VENC_CRG_CLK_VALUE     0x0820
#define VENC_CRG_RESET_VALUE   0x0010
#define Media2_CRG_CLK_VALUE   0x2400
#define Media2_CRG_RESET_VALUE 0x0100

#define NPU_CRG_CLK_OFFSETS    0x0820
#define NPU_CRG_SOFT_RESETS    0x0908
#define NPU_CRG_CLK_VALUE      0x7FF80000
#define NPU_CRG_RESET_VALUE    0x03F0

#define GPU_CRG_CLK_OFFSETS    0x0024
#define GPU_CRG_SOFT_RESETS    0x0010
#define GPU_CRG_CLK_VALUE      0x0c00
#define GPU_CRG_RESET_VALUE    0x1000

#define CPU_L_MID_NUM          0x4e
#define CPU_M0_MID_NUM         0x4f
#define CPU_M1_MID_NUM         0x50
#define CPU_B_MID_NUM          0x51
#define CPU_WB_MID             0x52

#define RESERVE_MEM_SIZE       0x40
#define S_ONE_FRAME_SIZE       0x40
#define F_ONE_FRAME_SIZE       0x20
#define LOOP_MODE_BIT          0x4
#define P_LOOP_MODE_BIT        (0x1 << 0)
#define ACC_L_NORMAL           40
#define ACC_R_NORMAL           60
#define TIME_CNT_L_NORMAL      400
#define TIME_CNT_R_NORMAL      600
#define CHANNEL_NORMAL         18
#define AFBC_HIGH_BIT_SHIFT    20
#define DDR_EN_HIGH_BIT_SHIFT  19
#define P_FILTER_EN_CLEAR      0x1B0000
#define PERF_SMMU_MEM          0x20002000
#define PERF_SMMU_MEM_SUPER    0x2000

#define LPIS_ACTRL_PERFMONITOR_REG_PERFMONITOR_DIS_MASK 0x1

#define FLUSH_CACHE_SIZE       (3 * RESERVE_MEM_SIZE)

#define SAVE_FILE_PATH		"/data/vendor/perf_monitor"

enum pattern_type {
	LOOP_MODE = 0,
	ONE_SHOT_MODE
};

enum x1_id {
	X1_NPU = 0,
	X1_DDR
};

/* IOCTL data structures */
struct perf_ioctl_start_args {
	u64 num_chan_l;		/* channel mask low 64 bits */
	u64 num_chan_h;		/* channel mask high 64 bits */
	u64 addr_start;		/* filter address start */
	u64 addr_end;		/* filter address end */
	u64 cfg_perf;		/* performance config */
	u64 cfg_urgg;		/* urgg config */
};

struct perf_mon {
	void __iomem		*regs;
	void			*mem;
	int			datasize;
	int			pat;
	u64			base_addr;
	u64			mem_size;
	struct device		*dev;
	struct device_node	*np;
	struct work_struct	work;
	struct perf_save_file	*pfile;
	void __iomem		*perf_reset_reg;
	u32			perf_reset_value;
	void __iomem		*perf_clk_reg;
	u32			perf_clk_value;
	u32			time_shift;
	u32			version;
	u32			pd_timeout;
	u32			gate_timeout;
	u32			accu_convert;
	u32			save_type;
	u32			smmu_sid;
	u32			smmu_ssid;
};

struct perf_save_file {
	u64			size;
	loff_t			pos;
	const char		*fpath;
	u64			loop_cover_offset;
	u64			loop_bottom_size;
	u32			cover_flag;
};

int perf_start(u64 arg1, u64 arg2, u64 arg3, u64 arg4, u64 arg5, u64 arg6);
int perf_stop(void);

#endif /* __LINUX_PERF_MONITOR_H__ */
