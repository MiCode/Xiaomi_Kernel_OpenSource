/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2026 XiaoMi, Inc.
 * DMD error-no for Kernel phone and cdc
 */

#ifndef __DMD_ERRNO_H__
#define __DMD_ERRNO_H__

#if IS_ENABLED(CONFIG_XRING_DMD_ERRNO_CDC)
/**
 * for cdc
 */
enum dmd_errno {
	DMD_TEST_1_ERROR_NO                = 921000001,
	DMD_TEST_2_ERROR_NO                = 921000002,
	DMD_TEST_3_ERROR_NO                = 921000003,

	DMD_PMD_DVS_ERROR_NO               = 921000101,    /* clk(dvfs)      TODO: this is for phone, remove */
	DMD_MPMIC_VBD_ERROR_NO             = 921001001,    /* pmic vbd       TODO: this is for phone, remove */
	DMD_MPMIC_OCP_ERROR_NO             = 921001002,    /* pmic ocp       TODO: this is for phone, remove */
	DMD_MPMIC_OTMP_ERROR_NO            = 921001003,    /* pmic otmp      TODO: this is for phone, remove */
	DMD_MPMIC_GPC_ERROR_NO             = 921001004,    /* pmic gpc       TODO: this is for phone, remove */
	DMD_LPCORE_ERROR_NO                = 921002000,    /* lpcore pll     TODO: this is for phone, remove */
	DMD_SENSORHUB_ERROR_NO             = 921003000,    /* sensorhub      TODO: this is for phone, remove */
	DMD_ACPU_AVS_HPM_NO                = 921003002,    /* acpu avs       TODO: this is for phone, remove */
	DMD_ACPU_UHA_ERROR_NO              = 921003003,    /* acpu uha       TODO: this is for phone, remove */
	DMD_XRSE_ERROR_NO                  = 921004000,    /* xrse           TODO: this is for phone, remove */
	DMD_XRSE_EFUSE_ERROR_NO            = 921004001,    /* xrse efuse     TODO: this is for phone, remove */
	DMD_NOC_DMA_ERROR_NO               = 921005000,    /* noc dma        TODO: this is for phone, remove */

	DMD_XRSE_RETRY_ERROR_NO            = 924403001,    /* xrse retry     */
	DMD_XRSE_ECC_ERROR_NO              = 924403002,    /* xrse ecc       */
	DMD_ACPU_XKIP_ERROR_NO             = 924404001,    /* sec xspm,      */
	DMD_ACPU_XRSP_ERROR_NO             = 924404002,    /* sec xkip,      */
	DMD_ERRNO_ACPU_ETH_XGMAC           = 924405001,    /* acpu eth_xgmac */
	DMD_ERRNO_ACPU_USB_RESET           = 924405002,    /* acpu usb reset */
	DMD_ACPU_RAS_1BIT_ECC_ERROR_NO     = 924405003,    /* acpu ras 1bit ecc */
};
#else
/**
 * for phone/pad
 */
enum dmd_errno {
	DMD_TEST_1_ERROR_NO                = 921000001,
	DMD_TEST_2_ERROR_NO                = 921000002,
	DMD_TEST_3_ERROR_NO                = 921000003,

	DMD_PMD_DVS_ERROR_NO               = 921000101,    /* clk(dvfs)      */
	DMD_MPMIC_VBD_ERROR_NO             = 921001001,    /* pmic vbd       */
	DMD_MPMIC_OCP_ERROR_NO             = 921001002,    /* pmic ocp       */
	DMD_MPMIC_OTMP_ERROR_NO            = 921001003,    /* pmic otmp      */
	DMD_MPMIC_GPC_ERROR_NO             = 921001004,    /* pmic gpc       */
	DMD_LPCORE_ERROR_NO                = 921002000,    /* lpcore pll     */
	DMD_SENSORHUB_ERROR_NO             = 921003000,    /* sensorhub      */
	DMD_ACPU_AVS_HPM_NO                = 921003002,    /* acpu avs       */
	DMD_ACPU_UHA_ERROR_NO              = 921003003,    /* acpu uha       */
	DMD_ACPU_RAS_1BIT_ECC_ERROR_NO     = 921003004,    /* acpu ras 1bit ecc */
	DMD_XRSE_ERROR_NO                  = 921004000,    /* xrse           */
	DMD_XRSE_EFUSE_ERROR_NO            = 921004001,    /* xrse efuse     */
	DMD_NOC_DMA_ERROR_NO               = 921005000,    /* noc dma        */

	DMD_XRSE_RETRY_ERROR_NO            = 924403001,    /* xrse retry     TODO: this is for cdc, remove */
	DMD_XRSE_ECC_ERROR_NO              = 924403002,    /* xrse ecc       TODO: this is for cdc, remove */
	DMD_ACPU_XKIP_ERROR_NO             = 924404001,    /* sec xspm       TODO: this is for cdc, remove */
	DMD_ACPU_XRSP_ERROR_NO             = 924404002,    /* sec xkip       TODO: this is for cdc, remove */
};
#endif

#endif /* __DMD_ERRNO_H__ */
