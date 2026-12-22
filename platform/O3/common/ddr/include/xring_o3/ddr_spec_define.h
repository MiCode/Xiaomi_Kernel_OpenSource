/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __DDR_SPEC_DEFINE_H__
#define __DDR_SPEC_DEFINE_H__
enum phy_hw_pstate {
	PHY_HW_P0,
	PHY_HW_P1,
	PHY_HW_P2,
	PHY_HW_P3,
	PHY_HW_PSTATE_NUM,
};
enum ddr_mr_num {
	MR0,  MR1,  MR2,  MR3,  MR4,  MR5,  MR6,  MR7,  MR8,  MR9,
	MR10, MR11, MR12, MR13, MR14, MR15, MR16, MR17, MR18, MR19,
	MR20, MR21, MR22, MR23, MR24, MR25, MR26, MR27, MR28, MR29,
	MR30, MR31, MR32, MR33, MR34, MR35, MR36, MR37, MR38, MR39,
	MR40, MR41, MR42, MR44, MR43, MR45, MR46, MR47, MR48, MR49,
	MR50, MR51, MR52, MR53, MR54, MR55, MR56, MR57, MR58, MR59,
	MR60, MR61, MR62, MR63, MR64, MR65, MR66, MR67, MR68, MR69,
	MR70, MR71, MR72, MR73, MR74, MR75, MR_ID_MAX,
};
enum subchannel_id {
	SUBCHANNEL_0 = 0,
	SUBCHANNEL_1,
	SUBCHANNEL_NUM_MAX,
};
enum rank_id {
	RANK_0 = 0,
	RANK_1,
	RANK_NUM_MAX,
};
enum byte_id {
	BYTE_0 = 0,
	BYTE_1,
	BYTE_NUM_MAX,
};
enum sc_num {
	SINGLE_SC = 1,
	DOUBLE_SC
};
enum rank_num {
	SINGLE_RANK = 1,
	DOUBLE_RANK
};
enum dram_manufacturer {
	SAMSUNG			= 0x01,
	NANYA			= 0x05,
	HYNIX			= 0x06,
	WINBOND			= 0x08,
	ESMT			= 0x09,
	CXMT			= 0x8f,
	YMTC			= 0x9b,
	DOSILICON_CO_LTD	= 0xe5,
	MICRON			= 0xff,
	DRAM_MANUFACTURER_NUM_MAX,
};
enum ddr_io_width {
	X16	= 0,
	X8	= 1,
	X24	= 2,
	X12	= 3,
	DDR_IO_WIDTH_NUM_MAX,
};
enum ddr_type {
	LPDDR5X	= 0,
	LPDDR6	= 1,
	DDR_TYPE_MAX,
};
enum ddr_mode {
	DDR_MODE_NORMAL = 0,
	DDR_MODE_EFFICIENCY = 1,
	DDR_MODE_MAX,
};
enum ddr_total_size {
	TOTAL_SIZE_8GB = 8,
	TOTAL_SIZE_12GB = 12,
	TOTAL_SIZE_16GB = 16,
	TOTAL_SIZE_24GB = 24,
	TOTAL_SIZE_32GB = 32,
};
enum plat_product {
	PROD_MOBILE = 0,
	PROD_CABIN = 1,
	PLAT_PROD_MAX,
};
#endif
