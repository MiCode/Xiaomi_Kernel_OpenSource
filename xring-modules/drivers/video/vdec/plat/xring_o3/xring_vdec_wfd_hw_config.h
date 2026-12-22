/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */
#ifndef __XRING_VDEC_WFD_HW_CONFIG_H__
#define __XRING_VDEC_WFD_HW_CONFIG_H__

/* o3 slice config */
enum xring_wfd_slice_config_id {
	VCMD_PP0_OUTPUT_AFBC_ENABLE = 397,		/* bit 26 of swreg 384 */
	VCMD_PP0_OUTPUT_BUFFER_MSB = 398,		/* Base address MSB for output buffer */
	VCMD_PP0_OUTPUT_BUFFER_LSB = 399,		/* Base address LSB for output buffer */
	VCMD_PP0_OUTPUT_BUFFER_PLAN2_MSB = 400,	/* Base address MSB for chroma or G */
	VCMD_PP0_OUTPUT_BUFFER_PLAN2_LSB = 401,	/* Base address LSB for chroma or G chanl*/
	VCMD_PP0_OUTPUT_BUFFER_PLAN3_MSB = 402,	/* Base address MSB for B */
	VCMD_PP0_OUTPUT_BUFFER_PLAN3_LSB = 403,	/* Base address LSB for B */
	VCMD_SLICE_LINE_CNT_CTRL = 425,			/* PP0 output pixel line count control */
	VCMD_SLICE0_ADDR_MSB = 483,				/* Base address MSB for slice0 address (bit[31:16]) */
											/* and line cnt (bit[15:0]) */
	VCMD_SLICE0_ADDR_LSB = 484,				/* Base address LSB for slice0 address */
	VCMD_SLICE0_TEXT0 = 486,				/* Text0 of slice 0 to be written to external memory */
};

#endif /* __XRING_VDEC_WFD_HW_CONFIG_H__ */
