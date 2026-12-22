/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * Description: noc exception header
 */

#ifndef __UB_H__
#define __UB_H__

#define UB_INTR_MERGE_UNMASK			0xffffffff
#define UB_INTR_ST		0x4
#define IRQ_VALID		1
#define UB_BUS_NUM		9
#define UB_BUS_REG_NUM		50

/* In scrambling mode, USA real address calculation */
#define ADDR_SCRB_MASK		0x3000000000
#define ADDR_SUB_SCRB_MASK	0xFFFFFFFFF
#define USA_ST_FAIL_0		3
#define USA_ST_FAIL_1		4
#define USA_ST_FAIL_2		5
#define UB_DDR_TYPE_LP6		1

#define UB_MID_MAX		0xFF
#define UB_ID_MAX		0x80
#define INTRCLR			1

#define TMO_ENT_MASK		0xff
#define TMO_SC_MASK		0x100
#define TMO_SC_SHIFT		8
#define TMO_PCT_SC_SHIFT	6
#define TMO_ENT_MIN_VALUE	0
#define ENT_EN_MASK		1
#define TMO_ENT_IDX_SHIFT	8
#define USA_ERRCODE_MAX		6
#define USA_OPC_NAME_MAX	0x3b
#define USA_NO_ERR		0
#define USA_TMO_EN_CLR		0
#define TMO_ENT_MAX		95
#define ENT_VLD_VALUE		1
#define ENT_TMO_LOCK_VALUE	1
#define USA_TMO_CLOSE		0
#define USA_TMO_OPEN		1
#define BIT_SHIFT		1
#define ADDR_MASK_SHIFT		9
#define DMC_ITLV_SHIFT		7
#define ADDR_MAX_BIT		37
#define ADDR_MAX_VTM_BIT	35
#define SUBCHN_MASKH_SHIFT	6
#define SUBCHN_MASKL_BIT	7
#define DDR_VTM_START		0xa0000000
#define DDR_VTM_END		0x100000000
#define DDR_VTM_OFFSET		0xF60000000

enum ub_paxc_num {
	PCT_TMO_STATUS = 0,
	PCT_TMO_CLR = 1,
	NUP_ERR_TGTID = 2,
	NUP_ERR_SRCID = 3,
	NUP_ERR_TXNID = 4,
	NUP_ERR_OPC = 5,
	NUP_ERR_STS = 6,
	NUP_ERR_TSIZE = 7,
	NUP_ERR_ADDRL = 8,
	NUP_ERR_ADDRH = 9,
	NUP_ERR_MMIDX = 10,
	NUP_ERR_SF = 11,
	NUP_ERR_MATTR = 12,
	NUP_ERR_EXCL = 13,
	NUP_ERR_EXCLID = 14,
	NUP_ERR_USER = 15,
	NUP_ERR_USER_H = 16,
	CUP_ERR_TGTID = 17,
	CUP_ERR_SRCID = 18,
	CUP_ERR_TXNID = 19,
	CUP_ERR_OPC = 20,
	CUP_ERR_RESPERR = 21,
	CUP_ERR_RSVDC = 22,
	CUP_ERR_RSVDC_H = 23,
	VCC_REQ_DFX0 = 24,
	VCC_REQ_DFX1 = 25,
	PCQ_DFX0 = 26,
	PCQ_DFX1 = 27,
	PCQ_DFX2 = 28,
	PCQ_DFX3 = 29,
	PCQ_DFX4 = 30,
	PCQ_DFX5 = 31,
	PCQ_DFX6 = 32,
	PCQ_DFX7 = 33,
	PCQ_DFX8 = 34,
	PCQ_DFX9 = 35,
	PCQ_DFX10 = 36,
	PCQ_DFX11 = 37,
	PCQ_DFX12 = 38,
	PCT_DFX0 = 39,
	PCT_DFX1 = 40,
	PCT_DFX2 = 41,
	PCT_DFX3 = 42,
	PCT_DFX4 = 43,
	PCT_DFX5 = 44,
	PCT_DFX6 = 45,
	PCT_DFX7 = 46,
	PCT_DFX8 = 47,
	PCT_DFX9 = 48,
	PCT_DFX10 = 49,
	PCT_DFX11 = 50,
	PCT_DFX12 = 51,
	WDB_DFX0 = 52,
	WDB_DFX1 = 53,
	WDB_DFX2 = 54,
	RSP_DFX0 = 55,
	RSP_DFX1 = 56,
	RSP_DFX2 = 57,
	RSP_DFX3 = 58,
	RSP_DFX4 = 59,
	RSP_DFX5 = 60,
	RSP_DFX6 = 61,
	RSP_DFX7 = 62,
	RSP_DFX8 = 63,
	RSP_DFX9 = 64,
	RSP_DFX10 = 65,
	RSP_DFX11 = 66,
	RSP_DFX12 = 67,
	RSP_DFX13 = 68,
	RSP_DFX14 = 69,
	RSP_DFX15 = 70,
	RSP_DFX20 = 71,
	RSP_DFX21 = 72,
	RSP_DFX22 = 73,
	RSP_DFX23 = 74,
	UB_PAXC_NUM_MAX = 75
};

enum usa_tmo_num {
	DFX_PCT_TMO_INFO0_NUM = 0,
	DFX_PCT_TMO_INFO1_NUM = 1,
	DFX_PCT_TMO_INFO2_NUM = 2,
	DFX_PCT_TMO_INFO3_NUM = 3,
	USA_TMO_NUM_MAX = 4
};

enum ub_usa_num {
	DFX_PCT_ERR_INFO0 = 0,
	DFX_PCT_ERR_INFO1 = 1,
	DFX_PCT_ERR_INFO2 = 2,
	DFX_PCT_ERR_INFO3 = 3,
	USA_ERR_ST = 4,
	USA_DFX_PCT_ST = 5,
	USA_DFX_PCQ_ST = 6,
	USA_DFX_ST0 = 7,
	USA_DFX_ST1 = 8,
	USA_DFX_ST2 = 9,
	USA_DFX_ST3 = 10,
	USA_DFX_ST4 = 11,
	USA_DFX_ST5 = 12,
	USA_DFX_ST6 = 13,
	USA_DFX_ST7 = 14,
	USA_INTR_CLR = 15,
	DFX_PCT_ERR_CLR = 16,
	USA_MID_MASK = 17,
	USA_SRCATTRI_MASK = 18,
	USA_SRCATTRI_SHIFT = 19,
	USA_LPID_MASK = 20,
	USA_LPID_SHIFT = 21,
	USA_MEMATTR_MASK_L = 22,
	USA_MEMATTR_SHIFT_L = 23,
	USA_MEMATTR_MASK_H = 24,
	USA_MEMATTR_SHIFT_H = 25,
	USA_NS_MASK = 26,
	USA_NS_SHIFT = 27,
	USA_TSIZE_MASK = 28,
	USA_TSIZE_SHIFT = 29,
	USA_OPC_MASK = 30,
	USA_OPC_SHIFT = 31,
	USA_STATE_MASK = 32,
	USA_STATE_SHIFT = 33,
	USA_TGID_MASK_L = 34,
	USA_TGID_SHIFT_L = 35,
	USA_TGID_MASK_H = 36,
	USA_TGID_SHIFT_H = 37,
	USA_SRCID_MASK = 38,
	USA_SRCID_SHIFT = 39,
	USA_ADDR_MASK_L = 40,
	USA_ADDR_SHIFT_L = 41,
	USA_ADDR_MASK_H = 42,
	USA_ADDR_SHIFT_H = 43,
	DDR_TYPE = 44,
	SUB_SCRB_EN = 45,
	SUB_SCRB_MASK0 = 46,
	SUB_SCRB_MASK1 = 47,
	SUB_BIT_ID = 48,
	SCRB_EN = 49,
	ITLV_SIZE = 50,
	SCRB_MASK0 = 51,
	SCRB_MASK1 = 52,
	DFX_PCT_TMO_EN = 53,
	DFX_PCT_TMO_INFO0 = 54,
	DFX_PCT_TMO_INFO1 = 55,
	DFX_PCT_TMO_INFO2 = 56,
	DFX_PCT_TMO_INFO3 = 57,
	USA_ERRCODE_MASK = 58,
	ENT_VLD_MASK = 59,
	ENT_TMO_LOCK_MASK = 60,
	ENT_TMO_LOCK_SHIFT = 61,
	ENT_GEM_DONE_MASK = 62,
	ENT_GEM_DONE_SHIFT = 63,
	ENT_SEC_DONE_MASK = 64,
	ENT_SEC_DONE_SHIFT = 65,
	ENT_GEM_RLAST_MASK = 66,
	ENT_GEM_RLAST_SHIFT = 67,
	ENT_RSP_DONE_MASK = 68,
	ENT_RSP_DONE_SHIFT = 69,
	ENT_CPK_DONE_MASK = 70,
	ENT_CPK_DONE_SHIFT = 71,
	USA_TMO_MID_MASK = 72,
	USA_TMO_MID_SHIFT = 73,
	USA_TMO_SRCATTRIC_MASK = 74,
	USA_TMO_SRCATTRIC_SHIFT = 75,
	USA_TMO_LPID_MASK_L = 76,
	USA_TMO_LPID_SHIFT_L = 77,
	USA_TMO_LPID_MASK_H = 78,
	USA_TMO_LPID_SHIFT_H = 79,
	USA_TMO_MEMATTR_MASK = 80,
	USA_TMO_MEMATTR_SHIFT = 81,
	USA_TMO_NS_MASK = 82,
	USA_TMO_NS_SHIFT = 83,
	USA_TMO_TSIZE_MASK = 84,
	USA_TMO_TSIZE_SHIFT = 85,
	USA_TMO_OPC_MASK = 86,
	USA_TMO_OPC_SHIFT = 87,
	USA_TMO_STATE_MASK = 88,
	USA_TMO_STATE_SHIFT = 89,
	USA_TMO_TGTID_MASK_L = 90,
	USA_TMO_TGTID_SHIFT_L = 91,
	USA_TMO_TGTID_MASK_H = 92,
	USA_TMO_TGTID_SHIFT_H = 93,
	USA_TMO_SRCID_MASK = 94,
	USA_TMO_SRCID_SHIFT = 95,
	USA_TMO_ADDR_MASK_L = 96,
	USA_TMO_ADDR_SHIFT_L = 97,
	USA_TMO_ADDR_MASK_H = 98,
	USA_TMO_ADDR_SHIFT_H = 99,
	USA_NUM_MAX = 100
};

enum ub_aa_num {
	AA_ERR = 0,
	PD_REG_DFX0 = 1,
	PD_REG_DFX1 = 2,
	PD_REG_DFX2 = 3,
	PD_REG_DFX3 = 4,
	PD_REG_DFX4 = 5,
	PD_REG_DFX5 = 6,
	PD_REG_DFX6 = 7,
	PD_REG_DFX7 = 8,
	PD_CRSP_DFX0 = 9,
	PD_CRSP_DFX1 = 10,
	PD_CRSP_DFX2 = 11,
	PD_SRSP_DFX0 = 12,
	PD_SRSP_DFX1 = 13,
	PD_SRSP_DFX2 = 14,
	PD_WDAT_DFX0 = 15,
	PD_WDAT_DFX1 = 16,
	PD_WDAT_DFX2 = 17,
	PD_RDAT_DFX0 = 18,
	PD_RDAT_DFX1 = 19,
	PD_RDAT_DFX2 = 20,
	PD_SLV_PWR_DFX = 21,
	AA_INTR_STATUS = 22,
	AA_INTR_CLR = 23,
	AA_NUM_MAX = 24
};

enum ub_bustype {
	BUS_ERR_PAXC = 0,
	BUS_ERR_USA,
	BUS_ERR_AA,
	NUM_BUS_ERR
};

struct ub_platdata {
	const char *bus_name[UB_BUS_REG_NUM];
	u32 mid_num;
	const char *mid_name[UB_MID_MAX];
	const char *id_name[UB_ID_MAX];
	u32 id_arr[UB_ID_MAX];
	u32 id_cnt;
	u32 cpuid;
	u32 opc;

};

struct usa_platdata_str {
	const char *usa_errcode_name[USA_ERRCODE_MAX];
	const char *usa_opc_name[USA_OPC_NAME_MAX];
	u32 usa_errcode_max;
	u32 usa_opc_max;
};

struct usa_platdata {
	u32 usa_srcid;
	u32 usa_tgtid;
	u32 usa_lpid;
	u64 usa_addr_org;
	u64 usa_addr;
	u32 usa_ns;
	u64 usa_errcode;
	u32 usa_errcode_bit;
	u32 usa_opc;
	u32 usa_srcattri_max;
	u32 usa_memattr;
	u32 usa_tsize;
	u32 usa_srcattri;
	u8  ent_vld;
	u8  ent_tmo_lock;
	u8  ent_gem_done;
	u8  ent_sec_done;
	u8  ent_rlast_done;
	u8  ent_rsp_done;
	u8  ent_cpk_done;
};

struct ub_device {
	struct device	*dev;
	u32	paxc_addr[UB_PAXC_NUM_MAX];
	u32	usa_reg[USA_NUM_MAX];
	u32	aa_reg[AA_NUM_MAX];
	struct ub_platdata parseddata;
	struct usa_platdata usa_data;
	struct usa_platdata_str usa_data_str;
	u32	irq;
	void __iomem	*regs[UB_BUS_REG_NUM];
	void __iomem	*err_irq_reg;
	void __iomem	*usa_addr_reg;
	void __iomem	*usa_tmo_en;
	u32	bus_reg_num;
	u32	bus_num;
	u32	bus_info_max;
	u32	bus_intr_exc0;
	u64	bus_err_mask[NUM_BUS_ERR];
	u32	usa_state;
	u32	ddr_maxl;
	u32	ddr_maxh;
	u64	ddr_max;
	u32	mid_max;
	u32	usa_tmo_mask;
	u32	paxc_tmo_mask;
	u8	ddr_type;
	const struct huf_bus_ops *huf_bus_ops_info[HUF_NUM_MAX];
#if IS_ENABLED(CONFIG_XRING_UB_EXCEPTION_PROCESS)
	bool	is_tmo;
	struct workqueue_struct *ub_exception_wq;
	struct work_struct ub_exception_w;
#endif
};

#endif /*__UB_H__*/
