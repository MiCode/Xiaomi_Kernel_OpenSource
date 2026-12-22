/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#ifndef _MALI_KBASE_CONFIG_PLATFORM_H_
#define _MALI_KBASE_CONFIG_PLATFORM_H_
#define POWER_MANAGEMENT_CALLBACKS (&pm_callbacks)
#define KBASE_PLATFORM_CALLBACKS ((uintptr_t)&platform_funcs)
#define PLATFORM_FUNCS (KBASE_PLATFORM_CALLBACKS)

/*
 * AUTO_SUSPEND_DELAY - Autosuspend delay
 * The delay time (in milliseconds) to be used for autosuspend
 */
#define AUTO_SUSPEND_DELAY (0)
#define MAX_LOOP                  3
#define DELAY_STEP                5
#define RETRY_MAX_COUNT          20

#define SYS_REG_GPU_SMMU_BASE_ADDR           0xEB200000
#define SYS_REG_GPU_SMMU_SIZE                0x4000
#define SYS_REG_XCTRL_CPU_CFG_BASE_ADDR      0xDC00C000
#define SYS_REG_XCTRL_CPU_CFG_SIZE           0x4000
#define SYS_REG_LPIS_ACTRL_BASE_ADDR         0xCF200000
#define SYS_REG_LPIS_ACTRL_SIZE              0x4000

#define SYS_REG_GPU_SUBCHIP_CFG              0xEB000000
#define SYS_REG_SYS_CUB_PERI                 0xDFD00000
#define SYS_REG_PERI_CFG                     0xDE000000

#define GPU_SUBCHIP_CTRL_OFFSET              0x344000
#define GPU_SUBCHIP_CTRL_SIZE                0x4000
#define GPU_SUBCHIP_CRG_OFFSET               0x368000
#define SYS_REG_GPU_SUBCHIP_CRG_SIZE         0x4000

#define PERI_CRG_OFFSET                      0x850000
#define SYS_REG_PERI_CRG_SIZE                0x4000
#define PERI_PCTRL_OFFSET                    0x840000
#define SYS_REG_PERI_PCTRL_SIZE              0xC000

#define UB_AA_GPU0_WRAP_OFFSET               0x310000
#define UB_AA_GPU1_WRAP_OFFSET               0x314000
#define UB_AA_GPU2_WRAP_OFFSET               0x318000
#define UB_AA_GPU3_WRAP_OFFSET               0x31C000
#define UB_AA_GPU_TCU_WRAP_OFFSET            0x320000
#define UB_AA_GPU_WRAP_SIZE                  0x4000
#define UB_AA_GPU_WRAP_NUM                   4

#define SYS_REG_PERI_CRG_BASE_ADDR           SYS_REG_PERI_CFG + PERI_CRG_OFFSET
#define SYS_REG_PERI_PCTRL_BASE_ADDR         SYS_REG_PERI_CFG + PERI_PCTRL_OFFSET

#define SYS_REG_GPU_SUBCHIP_CTRL             SYS_REG_GPU_SUBCHIP_CFG + GPU_SUBCHIP_CTRL_OFFSET
#define SYS_REG_GPU_SUBCHIP_CRG              SYS_REG_GPU_SUBCHIP_CFG + GPU_SUBCHIP_CRG_OFFSET
#define SYS_REG_UB_AA_GPU_TCU_BASE           SYS_REG_GPU_SUBCHIP_CFG + UB_AA_GPU_TCU_WRAP_OFFSET
#define SYS_REG_UB_AA_GPU_BASE               SYS_REG_GPU_SUBCHIP_CFG + UB_AA_GPU0_WRAP_OFFSET
#define SYS_REG_UB_AA_M_GPU2SYS_BASE         SYS_REG_SYS_CUB_PERI + UB_AA_M_GPU2SYS0_WRAP_OFFSET
#define SYS_REG_UB_AA_GPU(n)                 (SYS_REG_UB_AA_GPU_BASE + (n)*UB_AA_GPU_WRAP_SIZE)

#define GPU_CTRL_AXCACHE_SEL                 0x158
#define UB_AA_GPU_PARTID_BYPASS              0x8
#define UB_AA_GPU_REMAP_PARTID0              0x74 /* remap partid register for vpartid 0~4 */
#define UB_AA_GPU_REMAP_PARTID(n)            (UB_AA_GPU_REMAP_PARTID0 + (n)*4)
#define UB_AA_GPU_REMAP_PARTID_CNT           13
#define UB_AA_GPU_REMAP_ALLOC_POLICY0        0xA8 /* remap alloc policy register for allocidx 0~7 */
#define UB_AA_GPU_REMAP_ALLOC_POLICY(n)      (UB_AA_GPU_REMAP_ALLOC_POLICY0 + (n)*4)
#define UB_AA_GPU_REMAP_ALLOC_POLICY_CNT     8

#define SYS_REG_GPU_CRG_BASE_ADDR           0xEB364000
#define SYS_REG_POWER_SIZE                  0x4000
#define GPU_CRG_CLKGT0_OFFSET       0x100
#define GPU_CRG_CLKST0_OFFSET       0x10C
#define GPU_CRG_RST0_OFFSET         0x110

#define MAGNI_AW_QOS_LOW        0x0170
#define MAGNI_AW_QOS_HIGH       0x0174
#define MAGNI_AR_QOS_LOW        0x0178
#define MAGNI_AR_QOS_HIGH       0x017C

extern struct kbase_pm_callback_conf pm_callbacks;
extern struct kbase_platform_funcs_conf platform_funcs;
#endif /* MALI_KBASE_CONFIG_PLATFORM_H */