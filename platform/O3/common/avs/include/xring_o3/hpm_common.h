/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __HPM_COMMON_H__
#define __HPM_COMMON_H__

#define HPM_CODES_NUM			20
#define HPM_CODE_START			(HPM_CODES_NUM - 2)
#define HPM_DIFF_THRESHOLD		500

#define HPM_CFG0_OFFSET(base)		((base) + 0x0)
#define HPM_DOUT_OFFSET(base)		((base) + 0x4)

#define HPM_CFG0_RO_EN_SHIFT		0
#define HPM_CFG0_RO_EN_MASK		0x00000001
#define HPM_CFG0_RO_SEL_SHIFT		1
#define HPM_CFG0_RO_SEL_MASK		0x0000001e
#define HPM_CFG0_RO_CLK_DIV_SHIFT	5
#define HPM_CFG0_RO_CLK_DIV_MASK	0x000000e0
#define HPM_CFG0_AGING_EN_SHIFT		8
#define HPM_CFG0_AGING_EN_MASK		0x00000100

#define HPM_DOUT_DOUT_SHIFT		0
#define HPM_DOUT_DOUT_MASK		0x0000ffff
#define HPM_DOUT_DATA_VLD_SHIFT		16
#define HPM_DOUT_DATA_VLD_MASK		0x00010000

typedef union {
	unsigned int val;
	struct {
		unsigned int ro_en      :  1;
		unsigned int ro_sel     :  4;
		unsigned int ro_clk_div :  3;
		unsigned int aging_en   :  1;
		unsigned int reserved_0 :  7;
		unsigned int _bm_       : 16;
	} reg;
} hpm_cfg0_t;

typedef union {
	unsigned int val;
	struct {
		unsigned int dout       : 16;
		unsigned int data_vld   :  1;
		unsigned int reserved_0 : 15;
	} reg;
} hpm_dout_t;

enum hpm_type {
	HPM_TYPE_HPMFG = 0,
};

enum hpm_id {
	HPM_ID_PERI = 0,
	HPM_ID_DDR,
	HPM_ID_CPUB,
	HPM_ID_CPUM,
	HPM_ID_CPUL,
	HPM_ID_DSU,
	HPM_ID_GPU_TOP,
	HPM_ID_GPU,
	HPM_ID_NPU,
	HPM_ID_MEDIA1,
	HPM_ID_MEDIA1_DPU,
	HPM_ID_MEDIA2,
	HPM_ID_LPIS,
	HPM_ID_MAX,
};

enum procm_type {
	PROCM_TYPE_NONE = 0,
};

enum procm_id {
	PROCM_ID_CPUB = 0,
	PROCM_ID_CPUM,
	PROCM_ID_SATELLITE,
};

struct hpm_res_header_t {
	unsigned char ret_code;
	unsigned char _resv0;
	unsigned char _resv1;
	unsigned char _resv2;
};

enum hpm_msg_errno {
	HPM_MSG_OK = 0,
	HPM_MSG_ERR,
	HPM_MSG_FUNC,
};

enum hpm_cmd {
	HPM_CMD_POWER_ON = 0,
	HPM_CMD_POWER_OFF,
	HPM_CMD_SET_VOLTAGE,
	HPM_CMD_CODE,
	HPM_CMD_TRIM,
};

#endif
