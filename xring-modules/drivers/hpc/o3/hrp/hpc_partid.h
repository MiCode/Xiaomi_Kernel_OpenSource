/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 */

#ifndef __HPC_PARTID_H__
#define __HPC_PARTID_H__

#include <linux/io.h>
#include <linux/slab.h>

#define hpcerr(fmt, ...) pr_err("HPC_DEV [E][%s:%d]" fmt, __func__, __LINE__, ##__VA_ARGS__)

enum partid_type_w_r_e {
	PARTID_TYPE_BELL_DDR = 0,
	PARTID_TYPE_BELL_SLC = 1,
	PARTID_TYPE_CP_DDR = 2,
	PARTID_TYPE_CP_SLC = 3,
	PARTID_TYPE_M85_DDR = 4,
	PARTID_TYPE_M85_SLC = 5,
	PARTID_TYPE_VDSP_SLC = 6,
	PARTID_TYPE_MAX,
};

enum pbha_va_bypass_sel_type_e {
	BELL_VA_BYPASS_SEL,
	CP_VA_BYPASS_SEL,
	CP_PBHA_SW_EN_SEL,
	M85_VA_BYPASS_SEL,
	M85_PBHA_SW_EN_SEL,
	VDSP_PBHA_SW_EN_SEL,

	INVALID_SEL_TYPE = -255
};

int npu_slc_config_with_smmu(enum partid_type_w_r_e type);

int npu_set_partid_value(enum partid_type_w_r_e type, uint8_t value);

int npu_set_partid_batch(uint32_t batch_value);

struct npu_registers *npu_slc_bypass_smmu_init(void);
void npu_slc_bypass_smmu_cleanup(struct npu_registers *nr);

#endif
