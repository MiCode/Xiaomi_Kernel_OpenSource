/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __HPM_COMMON_H__
#define __HPM_COMMON_H__

enum hpm_type {
	HPM_TYPE_HPM = 0,
	HPM_TYPE_HPMFG,
};

enum hpm_id {
	HPM_ID_PERI = 0,
	HPM_ID_DDR,
	HPM_ID_CPUB,
	HPM_ID_CPUM,
	HPM_ID_CPUM_LP,
	HPM_ID_CPUL,
	HPM_ID_DSU,
	HPM_ID_GPU,
	HPM_ID_NPU,
	HPM_ID_MEDIA1,
	HPM_ID_MEDIA2,
	HPM_ID_MAX,
};

enum procm_type {
	PROCM_TYPE_H169_SINGLE_CHAIN = 0,
	PROCM_TYPE_M143_SINGLE_CHAIN,
};

enum procm_id {
	PROCM_ID_CPUB = 0,
	PROCM_ID_GPU,
	PROCM_ID_NPU,
};

#endif
