/*
 * Copyright (C) 2025 Novatek, Inc.
 *
 * $Revision: 67976 $
 * $Date: 2020-08-27 16:49:50 +0800 (週四, 27 八月 2020) $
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
#define TOUCH_THP_SUPPORT 1
#define NVT_TOUCH_FREQ_HOP_NOTIFY 1

typedef struct nvt_ts_reg {
	uint32_t addr; /* byte in which address */
	uint8_t mask; /* in which bits of that byte */
} nvt_ts_reg_t;

struct nvt_ts_mem_map {
	uint32_t EVENT_BUF_ADDR;
	uint32_t ESD_SCAN_CNT_ADDR;
	uint32_t RAW_PIPE0_ADDR;
	uint32_t RAW_PIPE1_ADDR;
	uint32_t BASELINE_ADDR;
	uint32_t DIFF_PIPE0_ADDR;
	uint32_t DIFF_PIPE1_ADDR;
	uint32_t TX_SELF_RAWIIR_ADDR;
	uint32_t RX_SELF_RAWIIR_ADDR;
	uint32_t TX_SHORT_RESULTS_ADDR;
	uint32_t RX_SHORT_RESULTS_ADDR;
	uint32_t TX_SELF_DIFF_ADDR;
	uint32_t RX_SELF_DIFF_ADDR;
	uint32_t RAWDATA_FLATNESS_INFO_ADDR;
#if NVT_TOUCH_FREQ_HOP_NOTIFY
	/* FW ReK / scan frequency change notify */
	uint32_t FREQ_HOP_STATE_ADDR;
	uint32_t FLATNESS_INFO1_ADDR;
	uint32_t FLATNESS_INFO2_ADDR;
#endif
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
	nvt_ts_reg_t ENB_CASC_REG;
	/* FW History */
	uint32_t MMAP_HISTORY_EVENT0;
	uint32_t MMAP_HISTORY_EVENT1;
	uint32_t MMAP_HISTORY_EVENT0_ICS;
	uint32_t MMAP_HISTORY_EVENT1_ICS;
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
	uint32_t G_DMA_CHECKSUM_ADDR;
	uint32_t G_ILM_CHECKSUM_ADDR;
	uint32_t G_DLM_CHECKSUM_ADDR;
	uint32_t R_DMA_CHECKSUM_ADDR;
	uint32_t R_ILM_CHECKSUM_ADDR;
	uint32_t R_DLM_CHECKSUM_ADDR;
	uint32_t DMA_CRC_EN_ADDR;
	uint32_t BLD_ILM_DLM_CRC_ADDR;
	uint32_t DMA_CRC_FLAG_ADDR;
	uint32_t PH2_FLASH_EXIST_CODE_ADDR;
	uint32_t RESX_MASK_PSW_ADDR;
	nvt_ts_reg_t NORFW_HEADER_CRC_DONE_ADDR;
	nvt_ts_reg_t NORFW_FINAL_HEADER_DONE_ADDR;
#if TOUCH_THP_SUPPORT
	uint32_t XM_HTC_POLL_INFO_ADDR;
	uint32_t FW_DEBUG_FRAME_DATA_ADDR;
#endif
};

struct nvt_ts_hw_info {
	uint8_t hw_crc;
	uint8_t auto_copy;
	uint8_t bld_multi_header;
	uint8_t bld_ilm_dlm_crc_info_ver;
	bool use_gcm;
	const struct nvt_ts_hw_reg_addr_info *hw_regs;
	uint8_t sensing_mode;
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
	BLDMHEADER_NOSUPPORT      = 0x00,
	BLDMHEADER_SUPPORT        = 0x01,
	BLDMHEADER_PH2FLASH_ONE   = 0x02,
	BLDMHEADER_PH2FLASH_MULTI = 0x03,
} BLDMultiHeader;

enum {
	BLD_ILM_DLM_CRC_INFO_VER_0 = 0x00,
	BLD_ILM_DLM_CRC_INFO_VER_1 = 0x01,
	BLD_ILM_DLM_CRC_INFO_VER_2 = 0x02,
};

typedef enum {
	SENSE_MODE_40,
	SENSE_MODE_14,
	SENSE_MODE_04,
} SensingMode;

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

static const struct nvt_ts_hw_reg_addr_info hw_reg_addr_info_old_spe2 = {
	.chip_ver_trim_addr = 0x3F004,
	.swrst_sif_addr = 0x3F0FE,
	.bld_spe_pups_addr = 0x3F12A,
};

/* tddi */
static const struct nvt_ts_mem_map NT38900_memory_map = {
	.EVENT_BUF_ADDR               = 0x11BC00,
	.ESD_SCAN_CNT_ADDR            = 0x11BC62,
	.RAW_PIPE0_ADDR               = 0x1093F0,
	.RAW_PIPE1_ADDR               = 0x1093F0,
	.BASELINE_ADDR                = 0x117158,
	.DIFF_PIPE0_ADDR              = 0x117B30,
	.DIFF_PIPE1_ADDR              = 0x118508,
	.TX_SELF_RAWIIR_ADDR          = 0x119DC8,
	.RX_SELF_RAWIIR_ADDR          = 0x119C78,
	.TX_SHORT_RESULTS_ADDR        = 0x122400,
	.RX_SHORT_RESULTS_ADDR        = 0x122C00,
	.TX_SELF_DIFF_ADDR            = 0x119D68,
	.RX_SELF_DIFF_ADDR            = 0x119C18,
	.RAWDATA_FLATNESS_INFO_ADDR   = 0x11BCB0,
#if NVT_TOUCH_FREQ_HOP_NOTIFY
	/* FW ReK / scan frequency change notify */
	.FREQ_HOP_STATE_ADDR          = 0x11CA98,
	.FLATNESS_INFO1_ADDR          = 0x11C96C,
	.FLATNESS_INFO2_ADDR          = 0x11C9A8,
#endif
	.ENB_CASC_REG                 = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0          = 0x115D40,
	.MMAP_HISTORY_EVENT1          = 0x115D80,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR                = 0x1FB504,
	.ACI_ERR_CLR_ADDR             = 0x1FB605,
	/* BLD CRC */
	.BLD_LENGTH_ADDR              = 0x1FCF0C,
	.ILM_LENGTH_ADDR              = 0x1FB584,
	.DLM_LENGTH_ADDR              = 0x1FB590,
	.BLD_DES_ADDR                 = 0x1FCF08,
	.ILM_DES_ADDR                 = 0x1FB580,
	.DLM_DES_ADDR                 = 0x1FB58C,
	.G_DMA_CHECKSUM_ADDR          = 0x1FCF10,
	.G_ILM_CHECKSUM_ADDR          = 0x1FB588,
	.G_DLM_CHECKSUM_ADDR          = 0x1FB594,
	.R_DMA_CHECKSUM_ADDR          = 0x1FCF14,
	.R_ILM_CHECKSUM_ADDR          = 0x1FDC30,
	.R_DLM_CHECKSUM_ADDR          = 0x1FDC34,
	.DMA_CRC_EN_ADDR              = 0x1FCF02,
	.BLD_ILM_DLM_CRC_ADDR         = 0x1FDC00,
	.DMA_CRC_FLAG_ADDR            = 0x1FCF03,
	.PH2_FLASH_EXIST_CODE_ADDR    = 0x1FD0F2,
	.RESX_MASK_PSW_ADDR           = 0x1FC090,
	.NORFW_HEADER_CRC_DONE_ADDR   = {.addr = 0x1FDC01, .mask = 1},
	.NORFW_FINAL_HEADER_DONE_ADDR = {.addr = 0x1FDC01, .mask = 2},
#if TOUCH_THP_SUPPORT
	.XM_HTC_POLL_INFO_ADDR        = 0x10ABC0,
	.FW_DEBUG_FRAME_DATA_ADDR     = 0x11CAAA,
#endif
};

static const struct nvt_ts_mem_map NT38773_memory_map = {
	.EVENT_BUF_ADDR               = 0x33000,
	.ESD_SCAN_CNT_ADDR            = 0x0,
	.RAW_PIPE0_ADDR               = 0x2ECB8,
	.RAW_PIPE1_ADDR               = 0x2ECB8,
	.BASELINE_ADDR                = 0x2F9D8,
	.DIFF_PIPE0_ADDR              = 0x30068,
	.DIFF_PIPE1_ADDR              = 0x306F8,
	.TX_SELF_RAWIIR_ADDR          = 0x31A88,
	.RX_SELF_RAWIIR_ADDR          = 0x31970,
	.TX_SHORT_RESULTS_ADDR        = 0x36C00,
	.RX_SHORT_RESULTS_ADDR        = 0x37000,
	.TX_SELF_DIFF_ADDR            = 0x31A60,
	.RX_SELF_DIFF_ADDR            = 0x31910,
	.RAWDATA_FLATNESS_INFO_ADDR   = 0x330B0,
	.ENB_CASC_REG                 = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0          = 0x2DE00,
	.MMAP_HISTORY_EVENT1          = 0x2DE40,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR                = 0x3F102,
	.ACI_ERR_CLR_ADDR             = 0x3F705,
	/* BLD CRC */
	.BLD_LENGTH_ADDR              = 0x3F10C,	//0x3F10C ~ 0x3F10E	(3 bytes)
	.ILM_LENGTH_ADDR              = 0x3F7B8,	//0x3F7B8 ~ 0x3F7BA	(3 bytes)
	.DLM_LENGTH_ADDR              = 0x3FB88,	//0x3FB88 ~ 0x3FB8A	(3 bytes)
	.BLD_DES_ADDR                 = 0x3F108,	//0x3F108 ~ 0x3F10A	(3 bytes)
	.ILM_DES_ADDR                 = 0x3F7B4,	//0x3F7B4 ~ 0x3F7B6	(3 bytes)
	.DLM_DES_ADDR                 = 0x3FB84,	//0x3FB84 ~ 0x3FB86	(3 bytes)
	.G_DMA_CHECKSUM_ADDR          = 0x3F110,	//0x3F110 ~ 0x3F113	(4 bytes)
	.G_ILM_CHECKSUM_ADDR          = 0x3F7BC,	//0x3F7BC ~ 0x3F7BF	(4 bytes)
	.G_DLM_CHECKSUM_ADDR          = 0x3FB8C,	//0x3FB8C ~ 0x3FB8F	(4 bytes)
	.R_DMA_CHECKSUM_ADDR          = 0x3F114,	//0x3F114 ~ 0x3F117	(4 bytes)
	.R_ILM_CHECKSUM_ADDR          = 0x3FBBC,	//0x3FBBC ~ 0x3FBBF (4 bytes)
	.R_DLM_CHECKSUM_ADDR          = 0x3FBC0,	//0x3FBC0 ~ 0x3FBC3 (4 bytes)
	.DMA_CRC_EN_ADDR              = 0x3F10F,
	.BLD_ILM_DLM_CRC_ADDR         = 0x3F127,
	.DMA_CRC_FLAG_ADDR            = 0x3F129,
	.PH2_FLASH_EXIST_CODE_ADDR    = 0x3FAF2,
	.RESX_MASK_PSW_ADDR           = 0x3FED4,
	.NORFW_HEADER_CRC_DONE_ADDR   = {.addr = 0x3F128, .mask = 1},
	.NORFW_FINAL_HEADER_DONE_ADDR = {.addr = 0x3F128, .mask = 2},
#if TOUCH_THP_SUPPORT
	.XM_HTC_POLL_INFO_ADDR        = 0x26900,
	.FW_DEBUG_FRAME_DATA_ADDR     = 0x33A34,
#endif
};

static const struct nvt_ts_mem_map NT38771_memory_map = {
#if TOUCH_THP_SUPPORT
	.EVENT_BUF_ADDR               = 0x31400,
#else
	.EVENT_BUF_ADDR               = 0x2B400,
#endif
	.ESD_SCAN_CNT_ADDR            = 0x0,
	.RAW_PIPE0_ADDR               = 0x2EEC8,
	.RAW_PIPE1_ADDR               = 0x2EEC8,
	.BASELINE_ADDR                = 0x304A8,
	.DIFF_PIPE0_ADDR              = 0x2F828,
	.DIFF_PIPE1_ADDR              = 0x2FE68,
	.TX_SELF_RAWIIR_ADDR          = 0x313A8,
	.RX_SELF_RAWIIR_ADDR          = 0x312B8,
	.TX_SHORT_RESULTS_ADDR        = 0,
	.RX_SHORT_RESULTS_ADDR        = 0,
	.TX_SELF_DIFF_ADDR            = 0x31380,
	.RX_SELF_DIFF_ADDR            = 0x31268,
	.RAWDATA_FLATNESS_INFO_ADDR   = 0x314B0,
	.ENB_CASC_REG                 = {.addr = 0, .mask = 0},
	/* FW History */
	.MMAP_HISTORY_EVENT0          = 0x2B5C0,
	.MMAP_HISTORY_EVENT1          = 0x2B600,
	/* Phase 2 Host Download */
	.BOOT_RDY_ADDR                = 0x3F102,
	.ACI_ERR_CLR_ADDR             = 0x3F705,
	/* BLD CRC */
	.BLD_LENGTH_ADDR              = 0x3F10C,	//0x3F10C ~ 0x3F10E	(3 bytes)
	.ILM_LENGTH_ADDR              = 0x3F7B8,	//0x3F7B8 ~ 0x3F7BA	(3 bytes)
	.DLM_LENGTH_ADDR              = 0x3FB88,	//0x3FB88 ~ 0x3FB8A	(3 bytes)
	.BLD_DES_ADDR                 = 0x3F108,	//0x3F108 ~ 0x3F10A	(3 bytes)
	.ILM_DES_ADDR                 = 0x3F7B4,	//0x3F7B4 ~ 0x3F7B6	(3 bytes)
	.DLM_DES_ADDR                 = 0x3FB84,	//0x3FB84 ~ 0x3FB86	(3 bytes)
	.G_DMA_CHECKSUM_ADDR          = 0x3F110,	//0x3F110 ~ 0x3F113	(4 bytes)
	.G_ILM_CHECKSUM_ADDR          = 0x3F7BC,	//0x3F7BC ~ 0x3F7BF	(4 bytes)
	.G_DLM_CHECKSUM_ADDR          = 0x3FB8C,	//0x3FB8C ~ 0x3FB8F	(4 bytes)
	.R_DMA_CHECKSUM_ADDR          = 0x3F114,	//0x3F114 ~ 0x3F117	(4 bytes)
	.R_ILM_CHECKSUM_ADDR          = 0x3FBBC,	//0x3FBBC ~ 0x3FBBF (4 bytes)
	.R_DLM_CHECKSUM_ADDR          = 0x3FBC0,	//0x3FBC0 ~ 0x3FBC3 (4 bytes)
	.DMA_CRC_EN_ADDR              = 0x3F10F,
	.BLD_ILM_DLM_CRC_ADDR         = 0x3F127,
	.DMA_CRC_FLAG_ADDR            = 0x3F129,
	.PH2_FLASH_EXIST_CODE_ADDR    = 0x3FACB,
	.RESX_MASK_PSW_ADDR           = 0x3F8D4,
	.NORFW_HEADER_CRC_DONE_ADDR   = {.addr = 0x3F128, .mask = 1},
	.NORFW_FINAL_HEADER_DONE_ADDR = {.addr = 0x3F128, .mask = 2},
#if TOUCH_THP_SUPPORT
	.XM_HTC_POLL_INFO_ADDR        = 0x25B40,
#endif
};

static struct nvt_ts_hw_info NT38900_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_PH2FLASH_MULTI,
	.bld_ilm_dlm_crc_info_ver = BLD_ILM_DLM_CRC_INFO_VER_2,
	.use_gcm   = 1,
	.hw_regs   = &hw_reg_addr_info,
	.sensing_mode = SENSE_MODE_04,
};

static struct nvt_ts_hw_info NT38773_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_PH2FLASH_MULTI,
	.bld_ilm_dlm_crc_info_ver = BLD_ILM_DLM_CRC_INFO_VER_1,
	.use_gcm   = 1,
	.hw_regs   = &hw_reg_addr_info_old_spe2,
	.sensing_mode = SENSE_MODE_40,
};

static struct nvt_ts_hw_info NT38771_hw_info = {
	.hw_crc    = HWCRC_LEN_3Bytes,
	.auto_copy = AUTOCOPY_NOSUPPORT,
	.bld_multi_header = BLDMHEADER_PH2FLASH_ONE,
	.bld_ilm_dlm_crc_info_ver = BLD_ILM_DLM_CRC_INFO_VER_1,
	.use_gcm   = 1,
	.hw_regs   = &hw_reg_addr_info_old_spe2,
	.sensing_mode = SENSE_MODE_40,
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
	{.id = {0xFF, 0xFF, 0xFF, 0x00, 0x89, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT38900_memory_map, .hwinfo = &NT38900_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x73, 0x87, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT38773_memory_map, .hwinfo = &NT38773_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x72, 0x87, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT38771_memory_map, .hwinfo = &NT38771_hw_info},
	{.id = {0xFF, 0xFF, 0xFF, 0x71, 0x87, 0x03}, .mask = {0, 0, 0, 1, 1, 1},
		.mmap = &NT38771_memory_map, .hwinfo = &NT38771_hw_info},
};
