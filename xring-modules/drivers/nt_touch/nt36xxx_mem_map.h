/*
 * Copyright (C) 2024 Novatek, Inc.
 *
 * $Revision: 170507 $
 * $Date: 2025-06-24 14:07:03 +0800 (週二, 24 六月 2025) $
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 */


typedef struct nvt_ts_reg {
	uint32_t addr; /* byte in which address */
	uint8_t mask; /* in which bits of that byte */
} nvt_ts_reg_t;

struct nvt_ts_mem_map {
	uint32_t EVENT_BUF_ADDR;
	uint32_t RAW_PIPE0_ADDR;
	uint32_t RAW_PIPE1_ADDR;
	uint32_t BASELINE_ADDR;
	uint32_t BASELINE_BTN_ADDR;
	uint32_t DIFF_PIPE0_ADDR;
	uint32_t DIFF_PIPE1_ADDR;
	uint32_t RAW_BTN_PIPE0_ADDR;
	uint32_t RAW_BTN_PIPE1_ADDR;
	uint32_t DIFF_BTN_PIPE0_ADDR;
	uint32_t DIFF_BTN_PIPE1_ADDR;
	uint32_t PEN_2D_BL_TIP_X_ADDR;
	uint32_t PEN_2D_BL_TIP_Y_ADDR;
	uint32_t PEN_2D_BL_RING_X_ADDR;
	uint32_t PEN_2D_BL_RING_Y_ADDR;
	uint32_t PEN_2D_DIFF_TIP_X_ADDR;
	uint32_t PEN_2D_DIFF_TIP_Y_ADDR;
	uint32_t PEN_2D_DIFF_RING_X_ADDR;
	uint32_t PEN_2D_DIFF_RING_Y_ADDR;
	uint32_t PEN_2D_RAW_TIP_X_ADDR;
	uint32_t PEN_2D_RAW_TIP_Y_ADDR;
	uint32_t PEN_2D_RAW_RING_X_ADDR;
	uint32_t PEN_2D_RAW_RING_Y_ADDR;
	uint32_t PEN_1D_DIFF_TIP_X_ADDR;
	uint32_t PEN_1D_DIFF_TIP_Y_ADDR;
	uint32_t PEN_1D_DIFF_RING_X_ADDR;
	uint32_t PEN_1D_DIFF_RING_Y_ADDR;
	nvt_ts_reg_t ENB_CASC_REG;
	/* FW History */
	uint32_t MMAP_HISTORY_EVENT0;
	uint32_t MMAP_HISTORY_EVENT1;
	uint32_t MMAP_HISTORY_EVENT0_ICS;
	uint32_t MMAP_HISTORY_EVENT1_ICS;
	/* START for flash FW update */
	uint32_t READ_FLASH_CHECKSUM_ADDR;
	uint32_t RW_FLASH_DATA_ADDR;
	/* END for FW Update Use */
	/* Phase 2 Host Download */
	uint32_t BOOT_RDY_ADDR;
	uint32_t ACI_ERR_CLR_ADDR;
	uint32_t POR_CD_ADDR;
	uint32_t TX_AUTO_COPY_EN;
	uint32_t SPI_DMA_TX_INFO;
	/* BLD CRC */
	uint32_t BLD_LENGTH_ADDR;
	uint32_t ILM_LENGTH_ADDR;
	uint32_t DLM_LENGTH_ADDR;
	uint32_t BLD_DES_ADDR;
	uint32_t ILM_DES_ADDR;
	uint32_t DLM_DES_ADDR;
	uint32_t G_ILM_CHECKSUM_ADDR;
	uint32_t G_DLM_CHECKSUM_ADDR;
	uint32_t R_ILM_CHECKSUM_ADDR;
	uint32_t R_DLM_CHECKSUM_ADDR;
	uint32_t DMA_CRC_EN_ADDR;
	uint32_t BLD_ILM_DLM_CRC_ADDR;
	uint32_t DMA_CRC_FLAG_ADDR;
	uint32_t SPI_DMA_VAL_ADDR;
};

struct nvt_ts_hw_info {
	uint8_t hw_crc;
	uint8_t auto_copy;
	uint8_t bld_multi_header;
	bool use_gcm;
	const struct nvt_ts_hw_reg_addr_info *hw_regs;
};

typedef enum {
	HWCRC_NOSUPPORT  = 0x00,
	HWCRC_LEN_2Bytes = 0x01,
	HWCRC_LEN_3Bytes = 0x02,
} HWCRCBankConfig;

typedef enum {
	AUTOCOPY_NOSUPPORT    = 0x00,
	CHECK_SPI_DMA_TX_INFO = 0x01,
	CHECK_TX_AUTO_COPY_EN = 0x02,
} AUTOCOPYCheck;

typedef enum {
	BLDMHEADER_NOSUPPORT           = 0x00,
	BLDMHEADER_SUPPORT             = 0x01,
	BLDMHEADER_PH2FLASH_HEADER_ONE = 0x02,
	BLDMHEADER_PH2FLASH_MULTI      = 0x03,
} BLDMultiHeader;

/* hw info reg*/
struct nvt_ts_hw_reg_addr_info {
	uint32_t chip_ver_trim_addr;
	uint32_t swrst_sif_addr;
	uint32_t bld_spe_pups_addr;
};

static const struct nvt_ts_hw_reg_addr_info hw_reg_addr_info = {
	.chip_ver_trim_addr = 0x1FB104,
	.swrst_sif_addr = 0x1FB43E,
	.bld_spe_pups_addr = 0x1FB535,
};

static const struct nvt_ts_hw_reg_addr_info hw_reg_addr_info_old_w_isp = {
	.chip_ver_trim_addr = 0x3F004,
	.swrst_sif_addr = 0x3F0FE,
	.bld_spe_pups_addr = 0x3F135,
};

static const struct nvt_ts_hw_reg_addr_info hw_reg_addr_info_legacy_w_isp = {
	.chip_ver_trim_addr = 0x1F64E,
	.swrst_sif_addr = 0x1F01A,
	.bld_spe_pups_addr = 0,
};

/* tddi */
static const struct nvt_ts_mem_map NT36538_cascade_memory_map = {
	.EVENT_BUF_ADDR 		  = 0x125700,
	.RAW_PIPE0_ADDR		      = 0x10A3F8,
	.RAW_PIPE1_ADDR		      = 0x10A3F8,
	.BASELINE_ADDR 		      = 0x108FF8,
	.BASELINE_BTN_ADDR 	      = 0,
	.DIFF_PIPE0_ADDR		  = 0x127E50,
	.DIFF_PIPE1_ADDR		  = 0x129250,
	.RAW_BTN_PIPE0_ADDR	      = 0,
	.RAW_BTN_PIPE1_ADDR	      = 0,
	.DIFF_BTN_PIPE0_ADDR	  = 0,
	.DIFF_BTN_PIPE1_ADDR	  = 0,
	.PEN_2D_BL_TIP_X_ADDR	  = 0x10EF48,
	.PEN_2D_BL_TIP_Y_ADDR	  = 0x10F2C8,
	.PEN_2D_BL_RING_X_ADDR    = 0x10F648,
	.PEN_2D_BL_RING_Y_ADDR    = 0x10F9C8,
	.PEN_2D_DIFF_TIP_X_ADDR   = 0x110448,
	.PEN_2D_DIFF_TIP_Y_ADDR   = 0x1107C8,
	.PEN_2D_DIFF_RING_X_ADDR  = 0x110B48 ,
	.PEN_2D_DIFF_RING_Y_ADDR  = 0x110EC8,
	.PEN_2D_RAW_TIP_X_ADDR    = 0x127010,
	.PEN_2D_RAW_TIP_Y_ADDR    = 0x1273A0,
	.PEN_2D_RAW_RING_X_ADDR   = 0x127730,
	.PEN_2D_RAW_RING_Y_ADDR   = 0x127AC0,
	.PEN_1D_DIFF_TIP_X_ADDR   = 0x126D10,
	.PEN_1D_DIFF_TIP_Y_ADDR   = 0x126D90,
	.PEN_1D_DIFF_RING_X_ADDR  = 0x126E10,
	.PEN_1D_DIFF_RING_Y_ADDR  = 0x126E90,
	.ENB_CASC_REG             = {.addr = 0x1FB12C, .mask = 0x01},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x121EB0,
	.MMAP_HISTORY_EVENT1      = 0x121EF0,
	.MMAP_HISTORY_EVENT0_ICS  = 0x121F34,
	.MMAP_HISTORY_EVENT1_ICS  = 0x121F74,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x1FB50D,
	.ACI_ERR_CLR_ADDR         = 0x1FB605,
	.TX_AUTO_COPY_EN          = 0x1FC825,
	.SPI_DMA_TX_INFO          = 0x1FC814,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x1FB518,	//0x1FB518 ~ 0x1FB51A (3 bytes)
	.ILM_LENGTH_ADDR          = 0x1FCC34,	//0x1FCC34 ~ 0x1FCC36 (3 bytes)
	.DLM_LENGTH_ADDR          = 0x1FCC44,	//0x1FCC44 ~ 0x1FCC46 (3 bytes)
	.BLD_DES_ADDR             = 0x1FB514,	//0x1FB514 ~ 0x1FB516 (3 bytes)
	.ILM_DES_ADDR             = 0x1FCC30,	//0x1FCC30 ~ 0x1FCC32 (3 bytes)
	.DLM_DES_ADDR             = 0x1FCC40,	//0x1FCC40 ~ 0x1FCC42 (3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x1FCC38,   //0x1FCC38 ~ 0x1FCC3B (4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x1FCC48,	//0x1FCC48 ~ 0x1FCC4B (4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x1FCC7C,	//0x1FCC7C ~ 0x1FCC7F (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x1FCC80,	//0x1FCC80 ~ 0x1FCC83 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x1FB51B,
	.BLD_ILM_DLM_CRC_ADDR     = 0x1FB532,
	.DMA_CRC_FLAG_ADDR        = 0x1FB534,
};

static const struct nvt_ts_mem_map NT36538_single_memory_map = {
	.EVENT_BUF_ADDR 		  = 0x125700,
	.RAW_PIPE0_ADDR 		  = 0x10BE60,
	.RAW_PIPE1_ADDR 		  = 0x10BE60,
	.BASELINE_ADDR			  = 0x10AE60,
	.BASELINE_BTN_ADDR		  = 0,
	.DIFF_PIPE0_ADDR		  = 0x11C158,
	.DIFF_PIPE1_ADDR		  = 0x11D158,
	.RAW_BTN_PIPE0_ADDR 	  = 0,
	.RAW_BTN_PIPE1_ADDR 	  = 0,
	.DIFF_BTN_PIPE0_ADDR	  = 0,
	.DIFF_BTN_PIPE1_ADDR	  = 0,
	.PEN_2D_BL_TIP_X_ADDR	  = 0x11E3A8,
	.PEN_2D_BL_TIP_Y_ADDR	  = 0x11E568,
	.PEN_2D_BL_RING_X_ADDR	  = 0x11E8E8,
	.PEN_2D_BL_RING_Y_ADDR	  = 0x11EAA8,
	.PEN_2D_DIFF_TIP_X_ADDR   = 0x10EA30,
	.PEN_2D_DIFF_TIP_Y_ADDR   = 0x10EBF0,
	.PEN_2D_DIFF_RING_X_ADDR  = 0x10EF70,
	.PEN_2D_DIFF_RING_Y_ADDR  = 0x10F130,
	.PEN_2D_RAW_TIP_X_ADDR	  = 0x10F670,
	.PEN_2D_RAW_TIP_Y_ADDR	  = 0x10F830,
	.PEN_2D_RAW_RING_X_ADDR   = 0x10FBB0,
	.PEN_2D_RAW_RING_Y_ADDR   = 0x10FD70,
	.PEN_1D_DIFF_TIP_X_ADDR   = 0x125910,
	.PEN_1D_DIFF_TIP_Y_ADDR   = 0x125990,
	.PEN_1D_DIFF_RING_X_ADDR  = 0x125A10,
	.PEN_1D_DIFF_RING_Y_ADDR  = 0x125A90,
	.ENB_CASC_REG             = {.addr = 0x1FB12C, .mask = 0x01},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x122404,
	.MMAP_HISTORY_EVENT1      = 0x122444,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x1FB50D,
	.ACI_ERR_CLR_ADDR         = 0x1FB605,
	.TX_AUTO_COPY_EN          = 0x1FC825,
	.SPI_DMA_TX_INFO          = 0x1FC814,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x1FB518,	//0x1FB518 ~ 0x1FB51A (3 bytes)
	.ILM_LENGTH_ADDR          = 0x1FCC34,	//0x1FCC34 ~ 0x1FCC36 (3 bytes)
	.DLM_LENGTH_ADDR          = 0x1FCC44,	//0x1FCC44 ~ 0x1FCC46 (3 bytes)
	.BLD_DES_ADDR             = 0x1FB514,	//0x1FB514 ~ 0x1FB516 (3 bytes)
	.ILM_DES_ADDR             = 0x1FCC30,	//0x1FCC30 ~ 0x1FCC32 (3 bytes)
	.DLM_DES_ADDR             = 0x1FCC40,	//0x1FCC40 ~ 0x1FCC42 (3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x1FCC38,   //0x1FCC38 ~ 0x1FCC3B (4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x1FCC48,	//0x1FCC48 ~ 0x1FCC4B (4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x1FCC7C,	//0x1FCC7C ~ 0x1FCC7F (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x1FCC80,	//0x1FCC80 ~ 0x1FCC83 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x1FB51B,
	.BLD_ILM_DLM_CRC_ADDR     = 0x1FB532,
	.DMA_CRC_FLAG_ADDR        = 0x1FB534,
};

static const struct nvt_ts_mem_map NT36536_cascade_memory_map = {
	.EVENT_BUF_ADDR           = 0x130900,
	.RAW_PIPE0_ADDR           = 0x10BAA0,
	.RAW_PIPE1_ADDR           = 0x10BAA0,
	.BASELINE_ADDR            = 0x109FA0,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x127E70,
	.DIFF_PIPE1_ADDR          = 0x129970,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.PEN_2D_BL_TIP_X_ADDR     = 0x110BA0,
	.PEN_2D_BL_TIP_Y_ADDR     = 0x111020,
	.PEN_2D_BL_RING_X_ADDR    = 0x1114A0,
	.PEN_2D_BL_RING_Y_ADDR    = 0x111920,
	.PEN_2D_DIFF_TIP_X_ADDR   = 0x1126A0,
	.PEN_2D_DIFF_TIP_Y_ADDR   = 0x112B20,
	.PEN_2D_DIFF_RING_X_ADDR  = 0x112FA0,
	.PEN_2D_DIFF_RING_Y_ADDR  = 0x113420,
	.PEN_2D_RAW_TIP_X_ADDR    = 0x130B00,
	.PEN_2D_RAW_TIP_Y_ADDR    = 0x130F90,
	.PEN_2D_RAW_RING_X_ADDR   = 0x131420,
	.PEN_2D_RAW_RING_Y_ADDR   = 0x1318B0,
	.PEN_1D_DIFF_TIP_X_ADDR   = 0x131D40,
	.PEN_1D_DIFF_TIP_Y_ADDR   = 0x131DD0,
	.PEN_1D_DIFF_RING_X_ADDR  = 0x131E60,
	.PEN_1D_DIFF_RING_Y_ADDR  = 0x131EF0,
	.ENB_CASC_REG             = {.addr = 0x1FB12C, .mask = 0x01},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x124D7C,
	.MMAP_HISTORY_EVENT1      = 0x124DBC,
	.MMAP_HISTORY_EVENT0_ICS  = 0x124E00,
	.MMAP_HISTORY_EVENT1_ICS  = 0x124E40,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x1FB50D,
	.ACI_ERR_CLR_ADDR         = 0x1FB605,
	.TX_AUTO_COPY_EN          = 0x1FC825,
	.SPI_DMA_TX_INFO          = 0x1FC814,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x1FB518,	//0x1FB518 ~ 0x1FB51A (3 bytes)
	.ILM_LENGTH_ADDR          = 0x1FCC34,	//0x1FCC34 ~ 0x1FCC36 (3 bytes)
	.DLM_LENGTH_ADDR          = 0x1FCC44,	//0x1FCC44 ~ 0x1FCC46 (3 bytes)
	.BLD_DES_ADDR             = 0x1FB514,	//0x1FB514 ~ 0x1FB516 (3 bytes)
	.ILM_DES_ADDR             = 0x1FCC30,	//0x1FCC30 ~ 0x1FCC32 (3 bytes)
	.DLM_DES_ADDR             = 0x1FCC40,	//0x1FCC40 ~ 0x1FCC42 (3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x1FCC38,   //0x1FCC38 ~ 0x1FCC3B (4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x1FCC48,	//0x1FCC48 ~ 0x1FCC4B (4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x1FCC7C,	//0x1FCC7C ~ 0x1FCC7F (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x1FCC80,	//0x1FCC80 ~ 0x1FCC83 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x1FB51B,
	.BLD_ILM_DLM_CRC_ADDR     = 0x1FB532,
	.DMA_CRC_FLAG_ADDR        = 0x1FB534,
};

static const struct nvt_ts_mem_map NT36536_single_memory_map = {
	.EVENT_BUF_ADDR           = 0x130900,
	.RAW_PIPE0_ADDR           = 0x10D748,
	.RAW_PIPE1_ADDR           = 0x10D748,
	.BASELINE_ADDR            = 0x10C348,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x11DB50,
	.DIFF_PIPE1_ADDR          = 0x11EF50,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.PEN_2D_BL_TIP_X_ADDR     = 0x121750,
	.PEN_2D_BL_TIP_Y_ADDR     = 0x121990,
	.PEN_2D_BL_RING_X_ADDR    = 0x121E10,
	.PEN_2D_BL_RING_Y_ADDR    = 0x122050,
	.PEN_2D_DIFF_TIP_X_ADDR   = 0x110B14,
	.PEN_2D_DIFF_TIP_Y_ADDR   = 0x110D54,
	.PEN_2D_DIFF_RING_X_ADDR  = 0x1111D4,
	.PEN_2D_DIFF_RING_Y_ADDR  = 0x111414,
	.PEN_2D_RAW_TIP_X_ADDR    = 0x111AD4,
	.PEN_2D_RAW_TIP_Y_ADDR    = 0x111D14,
	.PEN_2D_RAW_RING_X_ADDR   = 0x112194,
	.PEN_2D_RAW_RING_Y_ADDR   = 0x1123D4,
	.PEN_1D_DIFF_TIP_X_ADDR   = 0x130B00,
	.PEN_1D_DIFF_TIP_Y_ADDR   = 0x130B90,
	.PEN_1D_DIFF_RING_X_ADDR  = 0x130C20,
	.PEN_1D_DIFF_RING_Y_ADDR  = 0x130CB0,
	.ENB_CASC_REG             = {.addr = 0x1FB12C, .mask = 0x01},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x12CB2C,
	.MMAP_HISTORY_EVENT1      = 0x12CB6C,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x1FB50D,
	.ACI_ERR_CLR_ADDR         = 0x1FB605,
	.TX_AUTO_COPY_EN          = 0x1FC825,
	.SPI_DMA_TX_INFO          = 0x1FC814,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x1FB518,	//0x1FB518 ~ 0x1FB51A (3 bytes)
	.ILM_LENGTH_ADDR          = 0x1FCC34,	//0x1FCC34 ~ 0x1FCC36 (3 bytes)
	.DLM_LENGTH_ADDR          = 0x1FCC44,	//0x1FCC44 ~ 0x1FCC46 (3 bytes)
	.BLD_DES_ADDR             = 0x1FB514,	//0x1FB514 ~ 0x1FB516 (3 bytes)
	.ILM_DES_ADDR             = 0x1FCC30,	//0x1FCC30 ~ 0x1FCC32 (3 bytes)
	.DLM_DES_ADDR             = 0x1FCC40,	//0x1FCC40 ~ 0x1FCC42 (3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x1FCC38,   //0x1FCC38 ~ 0x1FCC3B (4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x1FCC48,	//0x1FCC48 ~ 0x1FCC4B (4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x1FCC7C,	//0x1FCC7C ~ 0x1FCC7F (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x1FCC80,	//0x1FCC80 ~ 0x1FCC83 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x1FB51B,
	.BLD_ILM_DLM_CRC_ADDR     = 0x1FB532,
	.DMA_CRC_FLAG_ADDR        = 0x1FB534,
};

static const struct nvt_ts_mem_map NT36523D_memory_map = {
	.EVENT_BUF_ADDR           = 0x2A600,
	.RAW_PIPE0_ADDR           = 0x2AF80,
	.RAW_PIPE1_ADDR           = 0x2AF80,
	.BASELINE_ADDR            = 0x2D890,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x2EC18,
	.DIFF_PIPE1_ADDR          = 0x2F258,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.PEN_2D_BL_TIP_X_ADDR     = 0x31FF0,
	.PEN_2D_BL_TIP_Y_ADDR     = 0x32090,
	.PEN_2D_BL_RING_X_ADDR    = 0x32130,
	.PEN_2D_BL_RING_Y_ADDR    = 0x321D0,
	.PEN_2D_DIFF_TIP_X_ADDR   = 0x32270,
	.PEN_2D_DIFF_TIP_Y_ADDR   = 0x32310,
	.PEN_2D_DIFF_RING_X_ADDR  = 0x323B0,
	.PEN_2D_DIFF_RING_Y_ADDR  = 0x32450,
	.PEN_2D_RAW_TIP_X_ADDR    = 0x328B0,
	.PEN_2D_RAW_TIP_Y_ADDR    = 0x32950,
	.PEN_2D_RAW_RING_X_ADDR   = 0x329F0,
	.PEN_2D_RAW_RING_Y_ADDR   = 0x32A90,
	.PEN_1D_DIFF_TIP_X_ADDR   = 0x32770,
	.PEN_1D_DIFF_TIP_Y_ADDR   = 0x327C0,
	.PEN_1D_DIFF_RING_X_ADDR  = 0x32810,
	.PEN_1D_DIFF_RING_Y_ADDR  = 0x32860,
	.ENB_CASC_REG             = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x31874,
	.MMAP_HISTORY_EVENT1      = 0x318B4,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x3F10D,
	.ACI_ERR_CLR_ADDR         = 0x3F705,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x3F138,	//0x3F138 ~ 0x3F13A	(3 bytes)
	.ILM_LENGTH_ADDR          = 0x3F118,	//0x3F118 ~ 0x3F11A	(3 bytes)
	.DLM_LENGTH_ADDR          = 0x3F130,	//0x3F130 ~ 0x3F132	(3 bytes)
	.BLD_DES_ADDR             = 0x3F114,	//0x3F114 ~ 0x3F116	(3 bytes)
	.ILM_DES_ADDR             = 0x3F128,	//0x3F128 ~ 0x3F12A	(3 bytes)
	.DLM_DES_ADDR             = 0x3F12C,	//0x3F12C ~ 0x3F12E	(3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x3F100,	//0x3F100 ~ 0x3F103	(4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x3F104,	//0x3F104 ~ 0x3F107	(4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x3F120,	//0x3F120 ~ 0x3F123 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x3F124,	//0x3F124 ~ 0x3F127 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x3F136,
	.BLD_ILM_DLM_CRC_ADDR     = 0x3F133,
	.DMA_CRC_FLAG_ADDR        = 0x3F134,
};

static const struct nvt_ts_mem_map NT36528A_memory_map = {
	.EVENT_BUF_ADDR           = 0x22D00,
	.RAW_PIPE0_ADDR           = 0x24000,
	.RAW_PIPE1_ADDR           = 0x24000,
	.BASELINE_ADDR            = 0x20980,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x20480,
	.DIFF_PIPE1_ADDR          = 0x24480,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.ENB_CASC_REG             = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x22100,
	.MMAP_HISTORY_EVENT1      = 0x22140,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x3F10D,
	.ACI_ERR_CLR_ADDR         = 0x3F6C5,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x3F138,	//0x3F138 ~ 0x3F13A	(3 bytes)
	.ILM_LENGTH_ADDR          = 0x3F118,	//0x3F118 ~ 0x3F11A	(3 bytes)
	.DLM_LENGTH_ADDR          = 0x3F130,	//0x3F130 ~ 0x3F132	(3 bytes)
	.BLD_DES_ADDR             = 0x3F114,	//0x3F114 ~ 0x3F116	(3 bytes)
	.ILM_DES_ADDR             = 0x3F128,	//0x3F128 ~ 0x3F12A	(3 bytes)
	.DLM_DES_ADDR             = 0x3F12C,	//0x3F12C ~ 0x3F12E	(3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x3F100,	//0x3F100 ~ 0x3F103	(4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x3F104,	//0x3F104 ~ 0x3F107	(4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x3F120,	//0x3F120 ~ 0x3F123 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x3F124,	//0x3F124 ~ 0x3F127 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x3F136,
	.BLD_ILM_DLM_CRC_ADDR     = 0x3F133,
	.DMA_CRC_FLAG_ADDR        = 0x3F134,
};

static const struct nvt_ts_mem_map NT36532_cascade_memory_map = {
	.EVENT_BUF_ADDR           = 0x125800,
	.RAW_PIPE0_ADDR           = 0x10B200,
	.RAW_PIPE1_ADDR           = 0x10B200,
	.BASELINE_ADDR            = 0x109E00,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x128140,
	.DIFF_PIPE1_ADDR          = 0x129540,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.PEN_2D_BL_TIP_X_ADDR     = 0x10F940,
	.PEN_2D_BL_TIP_Y_ADDR     = 0x10FD40,
	.PEN_2D_BL_RING_X_ADDR    = 0x110140,
	.PEN_2D_BL_RING_Y_ADDR    = 0x110540,
	.PEN_2D_DIFF_TIP_X_ADDR   = 0x111140,
	.PEN_2D_DIFF_TIP_Y_ADDR   = 0x111540,
	.PEN_2D_DIFF_RING_X_ADDR  = 0x111940,
	.PEN_2D_DIFF_RING_Y_ADDR  = 0x111D40,
	.PEN_2D_RAW_TIP_X_ADDR    = 0x126E00,
	.PEN_2D_RAW_TIP_Y_ADDR    = 0x127210,
	.PEN_2D_RAW_RING_X_ADDR   = 0x127620,
	.PEN_2D_RAW_RING_Y_ADDR   = 0x127A30,
	.PEN_1D_DIFF_TIP_X_ADDR   = 0x127E40,
	.PEN_1D_DIFF_TIP_Y_ADDR   = 0x127EC0,
	.PEN_1D_DIFF_RING_X_ADDR  = 0x127F40,
	.PEN_1D_DIFF_RING_Y_ADDR  = 0x127FC0,
	.ENB_CASC_REG             = {.addr = 0x1FB12C, .mask = 0x01},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x121AFC,
	.MMAP_HISTORY_EVENT1      = 0x121B3C,
	.MMAP_HISTORY_EVENT0_ICS  = 0x121B80,
	.MMAP_HISTORY_EVENT1_ICS  = 0x121BC0,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x1FB50D,
	.ACI_ERR_CLR_ADDR         = 0x1FB605,
	.TX_AUTO_COPY_EN          = 0x1FC925,
	.SPI_DMA_TX_INFO          = 0x1FC914,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x1FB538,	//0x1FB538 ~ 0x1FB53A (3 bytes)
	.ILM_LENGTH_ADDR          = 0x1FB518,	//0x1FB518 ~ 0x1FB51A (3 bytes)
	.DLM_LENGTH_ADDR          = 0x1FB530,	//0x1FB530 ~ 0x1FB532 (3 bytes)
	.BLD_DES_ADDR             = 0x1FB514,	//0x1FB514 ~ 0x1FB516 (3 bytes)
	.ILM_DES_ADDR             = 0x1FB528,	//0x1FB528 ~ 0x1FB52A (3 bytes)
	.DLM_DES_ADDR             = 0x1FB52C,	//0x1FB52C ~ 0x1FB52E (3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x1FB500,   //0x1FB500 ~ 0x1FB503 (4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x1FB504,	//0x1FB504 ~ 0x1FB507 (4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x1FB520,	//0x1FB520 ~ 0x1FB523 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x1FB524,	//0x1FB524 ~ 0x1FB527 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x1FB536,
	.BLD_ILM_DLM_CRC_ADDR     = 0x1FB533,
	.DMA_CRC_FLAG_ADDR        = 0x1FB534,
};

static const struct nvt_ts_mem_map NT36532_single_memory_map = {
	.EVENT_BUF_ADDR           = 0x125800,
	.RAW_PIPE0_ADDR           = 0x10C1EC,
	.RAW_PIPE1_ADDR           = 0x10C1EC,
	.BASELINE_ADDR            = 0x10B1EC,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x11BFC4,
	.DIFF_PIPE1_ADDR          = 0x11CFC4,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.PEN_2D_BL_TIP_X_ADDR     = 0x11E5EC,
	.PEN_2D_BL_TIP_Y_ADDR     = 0x126C00,
	.PEN_2D_BL_RING_X_ADDR    = 0x11E7EC,
	.PEN_2D_BL_RING_Y_ADDR    = 0x126E00,
	.PEN_2D_DIFF_TIP_X_ADDR   = 0x11E1EC,
	.PEN_2D_DIFF_TIP_Y_ADDR   = 0x11E9EC,
	.PEN_2D_DIFF_RING_X_ADDR  = 0x11E3EC,
	.PEN_2D_DIFF_RING_Y_ADDR  = 0x11EBEC,
	.PEN_2D_RAW_TIP_X_ADDR    = 0x120CEC,
	.PEN_2D_RAW_TIP_Y_ADDR    = 0x120EFC,
	.PEN_2D_RAW_RING_X_ADDR   = 0x12110C,
	.PEN_2D_RAW_RING_Y_ADDR   = 0x12131C,
	.PEN_1D_DIFF_TIP_X_ADDR   = 0x126A00,
	.PEN_1D_DIFF_TIP_Y_ADDR   = 0x126A80,
	.PEN_1D_DIFF_RING_X_ADDR  = 0x126B00,
	.PEN_1D_DIFF_RING_Y_ADDR  = 0x126B80,
	.ENB_CASC_REG             = {.addr = 0x1FB12C, .mask = 0x01},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x122930,
	.MMAP_HISTORY_EVENT1      = 0x122970,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x1FB50D,
	.ACI_ERR_CLR_ADDR         = 0x1FB605,
	.TX_AUTO_COPY_EN          = 0x1FC925,
	.SPI_DMA_TX_INFO          = 0x1FC914,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x1FB538,	//0x1FB538 ~ 0x1FB53A (3 bytes)
	.ILM_LENGTH_ADDR          = 0x1FB518,	//0x1FB518 ~ 0x1FB51A (3 bytes)
	.DLM_LENGTH_ADDR          = 0x1FB530,	//0x1FB530 ~ 0x1FB532 (3 bytes)
	.BLD_DES_ADDR             = 0x1FB514,	//0x1FB514 ~ 0x1FB516 (3 bytes)
	.ILM_DES_ADDR             = 0x1FB528,	//0x1FB528 ~ 0x1FB52A (3 bytes)
	.DLM_DES_ADDR             = 0x1FB52C,	//0x1FB52C ~ 0x1FB52E (3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x1FB500,   //0x1FB500 ~ 0x1FB503 (4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x1FB504,	//0x1FB504 ~ 0x1FB507 (4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x1FB520,	//0x1FB520 ~ 0x1FB523 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x1FB524,	//0x1FB524 ~ 0x1FB527 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x1FB536,
	.BLD_ILM_DLM_CRC_ADDR     = 0x1FB533,
	.DMA_CRC_FLAG_ADDR        = 0x1FB534,
};

static const struct nvt_ts_mem_map NT36523N_memory_map = {
	.EVENT_BUF_ADDR           = 0x2FD00,
	.RAW_PIPE0_ADDR           = 0x30FA0,
	.RAW_PIPE1_ADDR           = 0x30FA0,
	.BASELINE_ADDR            = 0x36510,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x373E8,
	.DIFF_PIPE1_ADDR          = 0x38068,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.PEN_2D_BL_TIP_X_ADDR     = 0x2988A,
	.PEN_2D_BL_TIP_Y_ADDR     = 0x29A1A,
	.PEN_2D_BL_RING_X_ADDR    = 0x29BAA,
	.PEN_2D_BL_RING_Y_ADDR    = 0x29D3A,
	.PEN_2D_DIFF_TIP_X_ADDR   = 0x29ECA,
	.PEN_2D_DIFF_TIP_Y_ADDR   = 0x2A05A,
	.PEN_2D_DIFF_RING_X_ADDR  = 0x2A1EA,
	.PEN_2D_DIFF_RING_Y_ADDR  = 0x2A37A,
	.PEN_2D_RAW_TIP_X_ADDR    = 0x2A50A,
	.PEN_2D_RAW_TIP_Y_ADDR    = 0x2A69A,
	.PEN_2D_RAW_RING_X_ADDR   = 0x2A82A,
	.PEN_2D_RAW_RING_Y_ADDR   = 0x2A9BA,
	.PEN_1D_DIFF_TIP_X_ADDR   = 0x2AB4A,
	.PEN_1D_DIFF_TIP_Y_ADDR   = 0x2ABAE,
	.PEN_1D_DIFF_RING_X_ADDR  = 0x2AC12,
	.PEN_1D_DIFF_RING_Y_ADDR  = 0x2AC76,
	.ENB_CASC_REG             = {.addr = 0x3F02C, .mask = 0x01},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x38D54,
	.MMAP_HISTORY_EVENT1      = 0x38D94,
	.MMAP_HISTORY_EVENT0_ICS  = 0x39700,
	.MMAP_HISTORY_EVENT1_ICS  = 0x39740,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x3F10D,
	.ACI_ERR_CLR_ADDR         = 0x3F705,
	.TX_AUTO_COPY_EN          = 0x3F7E8,
	.SPI_DMA_TX_INFO          = 0x3F7F1,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x3F138,	//0x3F138 ~ 0x3F13A	(3 bytes)
	.ILM_LENGTH_ADDR          = 0x3F118,	//0x3F118 ~ 0x3F11A	(3 bytes)
	.DLM_LENGTH_ADDR          = 0x3F130,	//0x3F130 ~ 0x3F132	(3 bytes)
	.BLD_DES_ADDR             = 0x3F114,	//0x3F114 ~ 0x3F116	(3 bytes)
	.ILM_DES_ADDR             = 0x3F128,	//0x3F128 ~ 0x3F12A	(3 bytes)
	.DLM_DES_ADDR             = 0x3F12C,	//0x3F12C ~ 0x3F12E	(3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x3F100,	//0x3F100 ~ 0x3F103	(4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x3F104,	//0x3F104 ~ 0x3F107	(4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x3F120,	//0x3F120 ~ 0x3F123 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x3F124,	//0x3F124 ~ 0x3F127 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x3F136,
	.BLD_ILM_DLM_CRC_ADDR     = 0x3F133,
	.DMA_CRC_FLAG_ADDR        = 0x3F134,
	.SPI_DMA_VAL_ADDR         = 0x3F7D0,
};

static const struct nvt_ts_mem_map NT36528_memory_map = {
	.EVENT_BUF_ADDR           = 0x22D00,
	.RAW_PIPE0_ADDR           = 0x24000,
	.RAW_PIPE1_ADDR           = 0x24000,
	.BASELINE_ADDR            = 0x21880,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x20B00,
	.DIFF_PIPE1_ADDR          = 0x24B00,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.ENB_CASC_REG             = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x23768,
	.MMAP_HISTORY_EVENT1      = 0x237A8,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x3F10D,
	.ACI_ERR_CLR_ADDR         = 0x3F705,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x3F138,	//0x3F138 ~ 0x3F13A	(3 bytes)
	.ILM_LENGTH_ADDR          = 0x3F118,	//0x3F118 ~ 0x3F11A	(3 bytes)
	.DLM_LENGTH_ADDR          = 0x3F130,	//0x3F130 ~ 0x3F132	(3 bytes)
	.BLD_DES_ADDR             = 0x3F114,	//0x3F114 ~ 0x3F116	(3 bytes)
	.ILM_DES_ADDR             = 0x3F128,	//0x3F128 ~ 0x3F12A	(3 bytes)
	.DLM_DES_ADDR             = 0x3F12C,	//0x3F12C ~ 0x3F12E	(3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x3F100,	//0x3F100 ~ 0x3F103	(4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x3F104,	//0x3F104 ~ 0x3F107	(4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x3F120,	//0x3F120 ~ 0x3F123 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x3F124,	//0x3F124 ~ 0x3F127 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x3F136,
	.BLD_ILM_DLM_CRC_ADDR     = 0x3F133,
	.DMA_CRC_FLAG_ADDR        = 0x3F134,
};

static const struct nvt_ts_mem_map NT36523_memory_map = {
	.EVENT_BUF_ADDR           = 0x2FE00,
	.RAW_PIPE0_ADDR           = 0x30FA0,
	.RAW_PIPE1_ADDR           = 0x30FA0,
	.BASELINE_ADDR            = 0x36510,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x373E8,
	.DIFF_PIPE1_ADDR          = 0x38068,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.PEN_2D_BL_TIP_X_ADDR     = 0x2988A,
	.PEN_2D_BL_TIP_Y_ADDR     = 0x29A1A,
	.PEN_2D_BL_RING_X_ADDR    = 0x29BAA,
	.PEN_2D_BL_RING_Y_ADDR    = 0x29D3A,
	.PEN_2D_DIFF_TIP_X_ADDR   = 0x29ECA,
	.PEN_2D_DIFF_TIP_Y_ADDR   = 0x2A05A,
	.PEN_2D_DIFF_RING_X_ADDR  = 0x2A1EA,
	.PEN_2D_DIFF_RING_Y_ADDR  = 0x2A37A,
	.PEN_2D_RAW_TIP_X_ADDR    = 0x2A50A,
	.PEN_2D_RAW_TIP_Y_ADDR    = 0x2A69A,
	.PEN_2D_RAW_RING_X_ADDR   = 0x2A82A,
	.PEN_2D_RAW_RING_Y_ADDR   = 0x2A9BA,
	.PEN_1D_DIFF_TIP_X_ADDR   = 0x2AB4A,
	.PEN_1D_DIFF_TIP_Y_ADDR   = 0x2ABAE,
	.PEN_1D_DIFF_RING_X_ADDR  = 0x2AC12,
	.PEN_1D_DIFF_RING_Y_ADDR  = 0x2AC76,
	.ENB_CASC_REG             = {.addr = 0x3F02C, .mask = 0x01},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x38D54,
	.MMAP_HISTORY_EVENT1      = 0x38D94,
	.MMAP_HISTORY_EVENT0_ICS  = 0x39700,
	.MMAP_HISTORY_EVENT1_ICS  = 0x39740,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x3F10D,
	.ACI_ERR_CLR_ADDR         = 0x3F705,
	.TX_AUTO_COPY_EN          = 0x3F7E8,
	.SPI_DMA_TX_INFO          = 0x3F7F1,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x3F138,	//0x3F138 ~ 0x3F13A	(3 bytes)
	.ILM_LENGTH_ADDR          = 0x3F118,	//0x3F118 ~ 0x3F11A	(3 bytes)
	.DLM_LENGTH_ADDR          = 0x3F130,	//0x3F130 ~ 0x3F132	(3 bytes)
	.BLD_DES_ADDR             = 0x3F114,	//0x3F114 ~ 0x3F116	(3 bytes)
	.ILM_DES_ADDR             = 0x3F128,	//0x3F128 ~ 0x3F12A	(3 bytes)
	.DLM_DES_ADDR             = 0x3F12C,	//0x3F12C ~ 0x3F12E	(3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x3F100,	//0x3F100 ~ 0x3F103	(4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x3F104,	//0x3F104 ~ 0x3F107	(4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x3F120,	//0x3F120 ~ 0x3F123 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x3F124,	//0x3F124 ~ 0x3F127 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x3F136,
	.BLD_ILM_DLM_CRC_ADDR     = 0x3F133,
	.DMA_CRC_FLAG_ADDR        = 0x3F134,
};

static const struct nvt_ts_mem_map NT36526_memory_map = {
	.EVENT_BUF_ADDR           = 0x22D00,
	.RAW_PIPE0_ADDR           = 0x24000,
	.RAW_PIPE1_ADDR           = 0x24000,
	.BASELINE_ADDR            = 0x21758,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x20AB0,
	.DIFF_PIPE1_ADDR          = 0x24AB0,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.ENB_CASC_REG             = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x23C38,
	.MMAP_HISTORY_EVENT1      = 0x23C78,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x3F10D,
	.ACI_ERR_CLR_ADDR         = 0x3F705,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x3F138,	//0x3F138 ~ 0x3F13A	(3 bytes)
	.ILM_LENGTH_ADDR          = 0x3F118,	//0x3F118 ~ 0x3F11A	(3 bytes)
	.DLM_LENGTH_ADDR          = 0x3F130,	//0x3F130 ~ 0x3F132	(3 bytes)
	.BLD_DES_ADDR             = 0x3F114,	//0x3F114 ~ 0x3F116	(3 bytes)
	.ILM_DES_ADDR             = 0x3F128,	//0x3F128 ~ 0x3F12A	(3 bytes)
	.DLM_DES_ADDR             = 0x3F12C,	//0x3F12C ~ 0x3F12E	(3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x3F100,	//0x3F100 ~ 0x3F103	(4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x3F104,	//0x3F104 ~ 0x3F107	(4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x3F120,	//0x3F120 ~ 0x3F123 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x3F124,	//0x3F124 ~ 0x3F127 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x3F136,
	.BLD_ILM_DLM_CRC_ADDR     = 0x3F133,
	.DMA_CRC_FLAG_ADDR        = 0x3F134,
};


static const struct nvt_ts_mem_map NT36675_memory_map = {
	.EVENT_BUF_ADDR           = 0x22D00,
	.RAW_PIPE0_ADDR           = 0x24000,
	.RAW_PIPE1_ADDR           = 0x24000,
	.BASELINE_ADDR            = 0x21B90,
	.BASELINE_BTN_ADDR        = 0,
	.DIFF_PIPE0_ADDR          = 0x20C60,
	.DIFF_PIPE1_ADDR          = 0x24C60,
	.RAW_BTN_PIPE0_ADDR       = 0,
	.RAW_BTN_PIPE1_ADDR       = 0,
	.DIFF_BTN_PIPE0_ADDR      = 0,
	.DIFF_BTN_PIPE1_ADDR      = 0,
	.ENB_CASC_REG             = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x23D10,
	.MMAP_HISTORY_EVENT1      = 0x23D50,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x3F10D,
	.ACI_ERR_CLR_ADDR         = 0x3F705,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x3F138,	//0x3F138 ~ 0x3F13A	(3 bytes)
	.ILM_LENGTH_ADDR          = 0x3F118,	//0x3F118 ~ 0x3F11A	(3 bytes)
	.DLM_LENGTH_ADDR          = 0x3F130,	//0x3F130 ~ 0x3F132	(3 bytes)
	.BLD_DES_ADDR             = 0x3F114,	//0x3F114 ~ 0x3F116	(3 bytes)
	.ILM_DES_ADDR             = 0x3F128,	//0x3F128 ~ 0x3F12A	(3 bytes)
	.DLM_DES_ADDR             = 0x3F12C,	//0x3F12C ~ 0x3F12E	(3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x3F100,	//0x3F100 ~ 0x3F103	(4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x3F104,	//0x3F104 ~ 0x3F107	(4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x3F120,	//0x3F120 ~ 0x3F123 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x3F124,	//0x3F124 ~ 0x3F127 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x3F136,
	.BLD_ILM_DLM_CRC_ADDR     = 0x3F133,
	.DMA_CRC_FLAG_ADDR        = 0x3F134,
};

static const struct nvt_ts_mem_map NT36672A_memory_map = {
	.EVENT_BUF_ADDR           = 0x21C00,
	.RAW_PIPE0_ADDR           = 0x20000,
	.RAW_PIPE1_ADDR           = 0x23000,
	.BASELINE_ADDR            = 0x20BFC,
	.BASELINE_BTN_ADDR        = 0x23BFC,
	.DIFF_PIPE0_ADDR          = 0x206DC,
	.DIFF_PIPE1_ADDR          = 0x236DC,
	.RAW_BTN_PIPE0_ADDR       = 0x20510,
	.RAW_BTN_PIPE1_ADDR       = 0x23510,
	.DIFF_BTN_PIPE0_ADDR      = 0x20BF0,
	.DIFF_BTN_PIPE1_ADDR      = 0x23BF0,
	.ENB_CASC_REG             = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0x218D6,
	.MMAP_HISTORY_EVENT1      = 0x24B2D,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x3F10D,
	.ACI_ERR_CLR_ADDR         = 0x3F705,
	/* BLD CRC */
	.BLD_LENGTH_ADDR          = 0x3F10E,	//0x3F10E ~ 0x3F10F	(2 bytes)
	.ILM_LENGTH_ADDR          = 0x3F118,	//0x3F118 ~ 0x3F119	(2 bytes)
	.DLM_LENGTH_ADDR          = 0x3F130,	//0x3F130 ~ 0x3F131	(2 bytes)
	.BLD_DES_ADDR             = 0x3F114,	//0x3F114 ~ 0x3F116	(3 bytes)
	.ILM_DES_ADDR             = 0x3F128,	//0x3F128 ~ 0x3F12A	(3 bytes)
	.DLM_DES_ADDR             = 0x3F12C,	//0x3F12C ~ 0x3F12E	(3 bytes)
	.G_ILM_CHECKSUM_ADDR      = 0x3F100,	//0x3F100 ~ 0x3F103	(4 bytes)
	.G_DLM_CHECKSUM_ADDR      = 0x3F104,	//0x3F104 ~ 0x3F107	(4 bytes)
	.R_ILM_CHECKSUM_ADDR      = 0x3F120,	//0x3F120 ~ 0x3F123 (4 bytes)
	.R_DLM_CHECKSUM_ADDR      = 0x3F124,	//0x3F124 ~ 0x3F127 (4 bytes)
	.DMA_CRC_EN_ADDR          = 0x3F132,
	.BLD_ILM_DLM_CRC_ADDR     = 0x3F133,
	.DMA_CRC_FLAG_ADDR        = 0x3F134,
};

static const struct nvt_ts_mem_map NT36772_memory_map = {
	.EVENT_BUF_ADDR           = 0x11E00,
	.RAW_PIPE0_ADDR           = 0x10000,
	.RAW_PIPE1_ADDR           = 0x12000,
	.BASELINE_ADDR            = 0x10E70,
	.BASELINE_BTN_ADDR        = 0x12E70,
	.DIFF_PIPE0_ADDR          = 0x10830,
	.DIFF_PIPE1_ADDR          = 0x12830,
	.RAW_BTN_PIPE0_ADDR       = 0x10E60,
	.RAW_BTN_PIPE1_ADDR       = 0x12E60,
	.DIFF_BTN_PIPE0_ADDR      = 0x10E68,
	.DIFF_BTN_PIPE1_ADDR      = 0x12E68,
	.ENB_CASC_REG             = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0,
	.MMAP_HISTORY_EVENT1      = 0,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x1F141,
	.ACI_ERR_CLR_ADDR         = 0,
	.POR_CD_ADDR              = 0x1F61C,
	/* BLD CRC */
	.R_ILM_CHECKSUM_ADDR      = 0x1BF00,
};

static const struct nvt_ts_mem_map NT36525_memory_map = {
	.EVENT_BUF_ADDR           = 0x11A00,
	.RAW_PIPE0_ADDR           = 0x10000,
	.RAW_PIPE1_ADDR           = 0x12000,
	.BASELINE_ADDR            = 0x10B08,
	.BASELINE_BTN_ADDR        = 0x12B08,
	.DIFF_PIPE0_ADDR          = 0x1064C,
	.DIFF_PIPE1_ADDR          = 0x1264C,
	.RAW_BTN_PIPE0_ADDR       = 0x10634,
	.RAW_BTN_PIPE1_ADDR       = 0x12634,
	.DIFF_BTN_PIPE0_ADDR      = 0x10AFC,
	.DIFF_BTN_PIPE1_ADDR      = 0x12AFC,
	.ENB_CASC_REG             = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0,
	.MMAP_HISTORY_EVENT1      = 0,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x1F141,
	.ACI_ERR_CLR_ADDR         = 0,
	.POR_CD_ADDR              = 0x1F61C,
	/* BLD CRC */
	.R_ILM_CHECKSUM_ADDR      = 0x1BF00,
};

static const struct nvt_ts_mem_map NT36676F_memory_map = {
	.EVENT_BUF_ADDR           = 0x11A00,
	.RAW_PIPE0_ADDR           = 0x10000,
	.RAW_PIPE1_ADDR           = 0x12000,
	.BASELINE_ADDR            = 0x10B08,
	.BASELINE_BTN_ADDR        = 0x12B08,
	.DIFF_PIPE0_ADDR          = 0x1064C,
	.DIFF_PIPE1_ADDR          = 0x1264C,
	.RAW_BTN_PIPE0_ADDR       = 0x10634,
	.RAW_BTN_PIPE1_ADDR       = 0x12634,
	.DIFF_BTN_PIPE0_ADDR      = 0x10AFC,
	.DIFF_BTN_PIPE1_ADDR      = 0x12AFC,
	.ENB_CASC_REG             = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0      = 0,
	.MMAP_HISTORY_EVENT1      = 0,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR            = 0x1F141,
	.ACI_ERR_CLR_ADDR         = 0,
	.POR_CD_ADDR              = 0x1F61C,
	/* BLD CRC */
	.R_ILM_CHECKSUM_ADDR      = 0x1BF00,
};

static struct nvt_ts_hw_info NT36538_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = CHECK_TX_AUTO_COPY_EN,
	.bld_multi_header = BLDMHEADER_SUPPORT,
	.use_gcm   = 1,
	.hw_regs   = &hw_reg_addr_info,
};

static struct nvt_ts_hw_info NT36536_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = CHECK_TX_AUTO_COPY_EN,
	.bld_multi_header = BLDMHEADER_SUPPORT,
	.use_gcm   = 1,
	.hw_regs   = &hw_reg_addr_info,
};

static struct nvt_ts_hw_info NT36523D_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_old_w_isp,
};

static struct nvt_ts_hw_info NT36528A_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_old_w_isp,
};

static struct nvt_ts_hw_info NT36532_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = CHECK_TX_AUTO_COPY_EN,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.use_gcm   = 1,
	.hw_regs   = &hw_reg_addr_info,
};

static struct nvt_ts_hw_info NT36528_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_old_w_isp,
};

static struct nvt_ts_hw_info NT36523_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = CHECK_SPI_DMA_TX_INFO,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_old_w_isp,
};

static struct nvt_ts_hw_info NT36526_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_old_w_isp,
};

static struct nvt_ts_hw_info NT36675_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_old_w_isp,
};

static struct nvt_ts_hw_info NT36672A_hw_info = {
	.hw_crc    = HWCRC_LEN_2Bytes,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_old_w_isp,
};

static struct nvt_ts_hw_info NT36772_hw_info = {
	.hw_crc    = HWCRC_NOSUPPORT,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_legacy_w_isp,
};

static struct nvt_ts_hw_info NT36525_hw_info = {
	.hw_crc    = HWCRC_NOSUPPORT,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_legacy_w_isp,
};

static struct nvt_ts_hw_info NT36676F_hw_info = {
	.hw_crc    = HWCRC_NOSUPPORT,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_NOSUPPORT,
	.hw_regs   = &hw_reg_addr_info_legacy_w_isp,
};

#define NVT_ID_BYTE_MAX 6
struct nvt_ts_trim_id_table {
	uint8_t id[NVT_ID_BYTE_MAX];
	uint8_t mask[NVT_ID_BYTE_MAX];
	const struct nvt_ts_mem_map *mmap;
	const struct nvt_ts_mem_map *mmap_casc;
	const struct nvt_ts_hw_info *hwinfo;
};

static const struct nvt_ts_trim_id_table trim_id_table[] = {
/* tddi */
	{.id = {0xFF, 0xFF, 0xFF, 0x38, 0x65, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36538_single_memory_map, .mmap_casc = &NT36538_cascade_memory_map, .hwinfo = &NT36538_hw_info},
	{.id = {0x14, 0xFF, 0xFF, 0x23, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36536_single_memory_map, .mmap_casc = &NT36536_cascade_memory_map, .hwinfo = &NT36536_hw_info},
	{.id = {0x15, 0xFF, 0xFF, 0x23, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36536_single_memory_map, .mmap_casc = &NT36536_cascade_memory_map, .hwinfo = &NT36536_hw_info},
	{.id = {0x15, 0x0E, 0xFF, 0x23, 0x65, 0x03}, .mask = {1, 1, 0, 1, 1, 1},
		.mmap = &NT36536_single_memory_map, .mmap_casc = &NT36536_cascade_memory_map, .hwinfo = &NT36536_hw_info},
	{.id = {0x0D, 0xFF, 0xFF, 0x23, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36523D_memory_map, .hwinfo = &NT36523D_hw_info},
	{.id = {0x0A, 0xFF, 0xFF, 0x28, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36528A_memory_map, .hwinfo = &NT36528A_hw_info},
	{.id = {0x1C, 0xFF, 0xFF, 0x72, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36675_memory_map,  .hwinfo = &NT36675_hw_info},
	{.id = {0x17, 0xFF, 0xFF, 0x72, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36675_memory_map,  .hwinfo = &NT36675_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x32, 0x65, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36532_single_memory_map, .mmap_casc = &NT36532_cascade_memory_map, .hwinfo = &NT36532_hw_info},
	{.id = {0x17, 0xFF, 0xFF, 0x23, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36523N_memory_map, .mmap_casc = &NT36523N_memory_map, .hwinfo = &NT36523_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x28, 0x65, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36528_memory_map,  .hwinfo = &NT36528_hw_info},
	{.id = {0x0D, 0xFF, 0xFF, 0x72, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36675_memory_map,  .hwinfo = &NT36675_hw_info},
	{.id = {0x20, 0xFF, 0xFF, 0x72, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36675_memory_map,  .hwinfo = &NT36675_hw_info},
	{.id = {0x00, 0xFF, 0xFF, 0x80, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36675_memory_map,  .hwinfo = &NT36675_hw_info},
	{.id = {0x0C, 0xFF, 0xFF, 0x25, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x0E, 0xFF, 0xFF, 0x72, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36675_memory_map,  .hwinfo = &NT36675_hw_info},
	{.id = {0x20, 0xFF, 0xFF, 0x23, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36523_memory_map,  .mmap_casc = &NT36523_memory_map, .hwinfo = &NT36523_hw_info},
	{.id = {0x0C, 0xFF, 0xFF, 0x23, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36523_memory_map,  .mmap_casc = &NT36523_memory_map, .hwinfo = &NT36523_hw_info},
	{.id = {0x0B, 0xFF, 0xFF, 0x23, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36523_memory_map,  .mmap_casc = &NT36523_memory_map, .hwinfo = &NT36523_hw_info},
	{.id = {0x0A, 0xFF, 0xFF, 0x23, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36523_memory_map,  .mmap_casc = &NT36523_memory_map, .hwinfo = &NT36523_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x23, 0x65, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36523_memory_map,  .mmap_casc = &NT36523_memory_map, .hwinfo = &NT36523_hw_info},
	{.id = {0x0C, 0xFF, 0xFF, 0x72, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36675_memory_map,  .hwinfo = &NT36675_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x26, 0x65, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36526_memory_map,  .hwinfo = &NT36526_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x75, 0x66, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36675_memory_map,  .hwinfo = &NT36675_hw_info},
	{.id = {0x0B, 0xFF, 0xFF, 0x72, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x0B, 0xFF, 0xFF, 0x82, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x0B, 0xFF, 0xFF, 0x25, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x0A, 0xFF, 0xFF, 0x72, 0x65, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x0A, 0xFF, 0xFF, 0x72, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x0A, 0xFF, 0xFF, 0x82, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x0A, 0xFF, 0xFF, 0x70, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x0B, 0xFF, 0xFF, 0x70, 0x66, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x0A, 0xFF, 0xFF, 0x72, 0x67, 0x03}, .mask = {1, 0, 0, 1, 1, 1},
		.mmap = &NT36672A_memory_map, .hwinfo = &NT36672A_hw_info},
	{.id = {0x55, 0x00, 0xFF, 0x00, 0x00, 0x00}, .mask = {1, 1, 0, 1, 1, 1},
		.mmap = &NT36772_memory_map,  .hwinfo = &NT36772_hw_info},
	{.id = {0x55, 0x72, 0xFF, 0x00, 0x00, 0x00}, .mask = {1, 1, 0, 1, 1, 1},
		.mmap = &NT36772_memory_map,  .hwinfo = &NT36772_hw_info},
	{.id = {0xAA, 0x00, 0xFF, 0x00, 0x00, 0x00}, .mask = {1, 1, 0, 1, 1, 1},
		.mmap = &NT36772_memory_map,  .hwinfo = &NT36772_hw_info},
	{.id = {0xAA, 0x72, 0xFF, 0x00, 0x00, 0x00}, .mask = {1, 1, 0, 1, 1, 1},
		.mmap = &NT36772_memory_map,  .hwinfo = &NT36772_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x72, 0x67, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36772_memory_map,  .hwinfo = &NT36772_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x70, 0x66, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36772_memory_map,  .hwinfo = &NT36772_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x70, 0x67, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36772_memory_map,  .hwinfo = &NT36772_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x72, 0x66, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36772_memory_map,  .hwinfo = &NT36772_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x25, 0x65, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36525_memory_map,  .hwinfo = &NT36525_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x76, 0x66, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT36676F_memory_map, .hwinfo = &NT36676F_hw_info}
};
