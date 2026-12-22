/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __LPDC_NPU_DEF_H__
#define __LPDC_NPU_DEF_H__

#include "lpdc/lpdc_def.h"

#define LPDC_NPU_DVFS_CNT		2
#define LPDC_NPU_MAX_VOLT_CNT		9

#define LPDC_NPU_DVFS_MASK_ADDR		LPDC_NPU_DVFS_BASE_ADDR
#define LPDC_NPU_DVFS_MASK_SIZE		(LPDC_NPU_DVFS_CNT * sizeof(int))
#define LPDC_NPU_LOGIC_VOLT_ADDR	(LPDC_NPU_DVFS_MASK_ADDR + LPDC_NPU_DVFS_MASK_SIZE)
#define LPDC_NPU_LOGIC_VOLT_SIZE	(LPDC_NPU_MAX_VOLT_CNT * sizeof(int))
#define LPDC_NPU_MEMORY_VOLT_ADDR	(LPDC_NPU_LOGIC_VOLT_ADDR + LPDC_NPU_LOGIC_VOLT_SIZE)
#define LPDC_NPU_MEMORY_VOLT_SIZE	(LPDC_NPU_MAX_VOLT_CNT * sizeof(int))

#define LPDC_NPU_LOWTEMP_OFFSET		7
#define LPDC_NPU_LOW_TEMP_ADDR		(LPDC_NPU_MEMORY_VOLT_ADDR + (LPDC_NPU_LOWTEMP_OFFSET * sizeof(int)))

struct npu_lpdc_data {
	int fea_valid;
	int data[];
};

#endif
