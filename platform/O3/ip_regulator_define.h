/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for ip regulator
 *
 */

#ifndef IP_REGULATOR_DEFINE_H
#define IP_REGULATOR_DEFINE_H

#define MEDIA1_SUBSYS_ID                0
#define DPU0_ID                         1
#define VEU_TOP_SUBSYS_ID               2
#define VDEC_SUBSYS_ID                  3
#define DPU1_ID                         4
#define DPU2_ID                         5
#define DPU3_ID                         6
#define MEDIA2_SUBSYS_ID                7
#define ISP_SUBSYS_ID                   8
#define VENC_SUBSYS_ID                  9
#define ISP_FE_HDR_ID                   10
#define ISP_FE_HRES0_ID                 11
#define ISP_FE_HRES1_ID                 12
#define ISP_PE_ID                       13
#define ISP_CVE_ID                      14
#define ISP_MCU_ID                      15
#define GPU_SUBCHIP_ID                  16
#define GPU_TOP_ID                      17
#define VDSP_CORE_ID                    18
#define NPU_SUBSYS_ID                   19
#define ASP_ID                          20
#define GPU_CORE_ID                     21
#define HSS2_SUBSYS_ID                  22
#define PCIE_ETH_ID                     23
#define RELULATOR_MAX_COUNT             24

#define UNUSED_IP_REGULATOR_ID          0xff
#define VDD_MEDIA_ID                    UNUSED_IP_REGULATOR_ID

#define SHUB_PWR_ID_OFFSET              (0x1000)
#define SHUB_CSI_PWR_ID                 (SHUB_PWR_ID_OFFSET +1)
#define SHUB_CAMERA_PWR_LLDO3           (SHUB_PWR_ID_OFFSET +2)
#define SHUB_CAMERA_PWR_LLDO4           (SHUB_PWR_ID_OFFSET +3)
#define SHUB_CAMERA_PWR_LLDO5           (SHUB_PWR_ID_OFFSET +4)

#define GPC_ENABLE                      0x00010001
#define GPC_DISABLE                     0x00010000
#define GPC_TIMEOUT                     500
#define GPC_REG_LENGTH                  4

#define GPU_AUTOFS_ENABLE               0
#define GPU_AUTOFS_ENABLE_MASK          16
#define ADB_PWR_SLV3_CLK                21
#define ADB_PWR_SLV2_CLK                20
#define ADB_PWR_SLV1_CLK                19
#define ADB_PWR_SLV0_CLK                18
#define GPU_ADB_PWR_SLV_STATE_ON        0x249
#define GPU_ADB_PWR_SLV_STATE_OFF       0xFFF

#define DPU1_GPC_MEMORY_ON              0x0FFF0000
#define DPU1_GPC_MEMORY_OFF             0x0FFF0EBA
#define DPU1_GPC_P1H0                   5
#define DPU1_GPC_P1H2                   7
#define DPU_GLB_GRP_DS                  0x28

#define VDEC_GPC_M1_BISR                0x1

#define MEDIA_POWER_OFF                 0
#define MEDIA_POWER_ON                  1
#define MEDIA_POWER_GET_STATE           2
#define MEDIA_POWER_VOLT_SET            3
#define MEDIA_POWER_VOLT_GET            4
#define MEDIA_POWER_DVS_SET             5
#define GPC_POWER_ON_SUCESS             0x4
#define GPC_POWER_OFF_SUCESS            0x8

#define GPU_POWER_OFF                   0
#define GPU_POWER_ON                    1

#define CSI_PWR_OFF                     0
#define CSI_PWR_ON                      1
#define CSI_PWR_GET_STATE               2

#define CAMERA_PWR_OFF                  0
#define CAMERA_PWR_ON                   1
#define CAMERA_PWR_GET_STATE            2
#define CAMERA_PWR_VOLT_SET             3
#define CAMERA_PWR_VOLT_GET             4

#define REGULATOR_PWR_OFF               0
#define REGULATOR_PWR_ON                1
#define REGULATOR_PWR_GET_STATE         2
#define REGULATOR_PWR_VOLT_SET          3
#define REGULATOR_PWR_VOLT_GET          4

#define RG_BIT(nr)                      (1UL << (nr))
#define CLR(nr)                         (~(1UL << (nr)))
#define ALL_MASK                        0xFFFFFFFF
#define BMRW_MASK(nr)           ((unsigned int)(nr) << 16)

#endif
