/*
 * Copyright (C) 2025 XiaoMi, Inc.
 * Description: ffa direct req fid definitions in xsp
 *
 *
 *
 *
 *
 */

#ifndef __XRSP_FID_H__
#define __XRSP_FID_H__

#define xsp_fid_use(x)                      (((x) & 0xff00) >> 8)

#define OEM_BASE                             0xc3U

#define XRSP_BASE_GROUP                       0x00
#define XRSP_IP_REGULATOR_GROUP               0x05
#define XRSP_SPMI_GROUP                       0x13
#define XRSP_IP_RESET_GROUP                   0x14
#define XRSP_MNTN_GROUP                       0x15
#define XRSP_PMIC_REGULATOR_GROUP             0x1c
#define XRSP_IOC_GROUP                        0x1d
#define XRSP_SPM_ST_GROUP                     0x25
#define XRSP_TEST_GROUP                       0x26
#define XRSP_RIP_SVC_GROUP                    0x27
#define XRSP_CLK_GROUP                        0x28
#define XRSP_XRSE_GROUP                       0x29
#define XRSP_DFX_REPORTER_GROUP               0x2a
#define XRSP_SLC_GROUP                        0x2e
#define XRSP_MITEE_GROUP                      0x30
#define XRSP_AOC_GROUP                        0x31
#define XRSP_REG_RW_GROUP                     0x32
#define XRSP_UART_SWITCH_GROUP                0x34
#define XRSP_BOOTSTAGE_GROUP                  0x3a
#define XRSP_EFUSE_GROUP                      0x3b
#define XRSP_TZPC_GROUP                       0x3c
#define XRSP_MREGION_GROUP                    0x3d
#define XRSP_SECBOOT_GROUP                    0x3e
#define XRSP_NPU_GROUP                        0x3f
#define XRSP_DPU_GROUP                        0x43
#define XRSP_DICE_GROUP                       0x44

#define FID_XRSP_MAXGROUP                     0x7f

#define make_fid(group, id)                  ((((OEM_BASE << 16) + group) << 8) + id)

#define FID_XRSP_MNTN_RESET_REG_CRG           make_fid(XRSP_MNTN_GROUP, 0x00)
#define FID_XRSP_WDT_RESET_MASK_REG_CRG       make_fid(XRSP_MNTN_GROUP, 0x01)

#define FID_XRSP_FFA_FRAGMENT_MTD            make_fid(XRSP_TEST_GROUP, 0xa0)
#define FID_XRSP_SEL2_HVC                    make_fid(XRSP_TEST_GROUP, 0xa1)

#define FID_XSP_UEFI_TRNG                    make_fid(XRSP_XRSE_GROUP, 0x02)

#define FID_SLC_SETUHAIRQ                     make_fid(XRSP_SLC_GROUP, 0x00)
#define FID_SLC_POWERON                       make_fid(XRSP_SLC_GROUP, 0x01)
#define FID_SLC_POWEROFF                      make_fid(XRSP_SLC_GROUP, 0x02)
#define FID_SLC_DSUSET                        make_fid(XRSP_SLC_GROUP, 0x03)
#define FID_SLC_SETBROADCAST                  make_fid(XRSP_SLC_GROUP, 0x04)
#define FID_SLC_CFGCMO_FLUSH                  make_fid(XRSP_SLC_GROUP, 0x05)
#define FID_SLC_READ_REG                      make_fid(XRSP_SLC_GROUP, 0x06)
#define FID_SLC_WRITE_REG                     make_fid(XRSP_SLC_GROUP, 0x07)
#define FID_SLC_ADDR_HASH                     make_fid(XRSP_SLC_GROUP, 0x08)
#define FID_SLC_SEC_MEM_TEST                  make_fid(XRSP_SLC_GROUP, 0x09)
#define FID_SLC_SEC_MEM_MAPPING               make_fid(XRSP_SLC_GROUP, 0x0A)
#define FID_SLC_GET_PG_STATUS                 make_fid(XRSP_SLC_GROUP, 0x0B)
#define FID_SLC_SEC_MEM_ECC_TEST              make_fid(XRSP_SLC_GROUP, 0x0C)
#define FID_SLC_SET_REG                       make_fid(XRSP_SLC_GROUP, 0x0D)

#define FID_XRSP_AOC_SLC_CFG                  make_fid(XRSP_AOC_GROUP, 0x00)
#define FID_XRSP_AOC_SLC_SYNC                 make_fid(XRSP_AOC_GROUP, 0x01)

#define FID_XRSP_BOOTSTAGE_SET                make_fid(XRSP_BOOTSTAGE_GROUP, 0x00)

#define FID_XRSP_REG_READ                     make_fid(XRSP_REG_RW_GROUP, 0x00)
#define FID_XRSP_REG_WRITE                    make_fid(XRSP_REG_RW_GROUP, 0x01)

#define FID_XRSP_UART_SWITCH                  make_fid(XRSP_UART_SWITCH_GROUP, 0x00)

#define FID_XRSP_EFUSE_RD                     make_fid(XRSP_EFUSE_GROUP, 0x00)
#define FID_XRSP_EFUSE_WR                     make_fid(XRSP_EFUSE_GROUP, 0x01)
#define FID_XRSP_EFUSE_RD_DEBUG               make_fid(XRSP_EFUSE_GROUP, 0x02)
#define FID_XRSP_EFUSE_WR_DEBUG               make_fid(XRSP_EFUSE_GROUP, 0x03)

#define FID_XRSP_TZPC_SET                     make_fid(XRSP_TZPC_GROUP, 0x00)

#define FID_XRSP_MREGION_SET                  make_fid(XRSP_MREGION_GROUP, 0x00)

#define FID_XRSP_SECBOOT_ISP_PREPROCESS       make_fid(XRSP_SECBOOT_GROUP, 0x00)

#define FID_XSP_NPU_BOOT                      make_fid(XRSP_NPU_GROUP, 0x00)
#define FID_XSP_NPU_SHUTDOWN                  make_fid(XRSP_NPU_GROUP, 0x01)
#define FID_XSP_VDSP_DISRESET                 make_fid(XRSP_NPU_GROUP, 0x02)
#define FID_XSP_VDSP_RESET                    make_fid(XRSP_NPU_GROUP, 0x03)
#define FID_XSP_MCU_VDSP_DISRESET             make_fid(XRSP_NPU_GROUP, 0x04)
#define FID_XSP_MCU_VDSP_RESET                make_fid(XRSP_NPU_GROUP, 0x05)
#define FID_XSP_VDSP_RELEASE                  make_fid(XRSP_NPU_GROUP, 0x06)
#define FID_XSP_VDSP_HALT                     make_fid(XRSP_NPU_GROUP, 0x07)
#define FID_XSP_VDSP_BOOT_ADDR                make_fid(XRSP_NPU_GROUP, 0x08)

#define FID_DPU_WRITE_SECU_REG                make_fid(XRSP_DPU_GROUP, 0x00)
#define FID_DPU_READ_SECU_REG                 make_fid(XRSP_DPU_GROUP, 0x01)
#define FID_DPU_DP_POWER_ON                   make_fid(XRSP_DPU_GROUP, 0x02)

#define FID_DICE_SIGN_GBL                     make_fid(XRSP_DICE_GROUP, 0x00)
#define FID_DICE_GET_HANDOVER                 make_fid(XRSP_DICE_GROUP, 0x01)

#endif
