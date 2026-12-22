/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for flowctrl
 *
 */

#ifndef __FLOWCTRL_HEADER_H__
#define __FLOWCTRL_HEADER_H__

#define AUDIO_DMA_CHX_AXI_VAL                0x00000032
#define SYS_LPIS_DMA_VAL                     0x00000010
#define SYS_SENSORHUB_DMA_VAL                0x00000010
#define SYS_XRSE_SCE_TOP_VAL                 0x00000208
#define SYS_XRSE_DMA_CH1_AXI_QOSREG_VAL      0x00000010
#define SYS_XRSE_DMA_CH2_AXI_QOSREG_VAL      0x00000010
#define SYS_XRSE_DMA_CH3_AXI_QOSREG_VAL      0x00000010
#define SYS_XRSE_DMA_CH4_AXI_QOSREG_VAL      0x00000010

#define UHA_ECFM_CBUSY1_URG_LVL_VAL          0x00000001
#define UHA_ECFM_CBUSY2_URG_LVL_VAL          0x00000002
#define UHA_ECFM_CBUSY3_URG_LVL_VAL          0x00000003
#define UHA_ECFM_CBUSY4_URG_LVL_VAL          0x00000004
#define UHA_ECFM_CBUSY5_URG_LVL_VAL          0x00000005
#define UHA_ECFM_CBUSY6_URG_LVL_VAL          0x00000006
#define UHA_ECFM_CBUSY7_URG_LVL_VAL          0x00000007
#define UHA_EVICT_QOS_VAL                    0x00000001

#define UHA_ECFM_FC_MODE_CFG_VAL             0x00000111
#define BENCHMARK_UHA_ECFM_FC_MODE_CFG_VAL   0x00000301

#define DMC_QOS_MAP_RD_VAL                   0x00FAC688
#define DMC_QOS_MAP_WR_VAL                   0x00000000
#define DMC_QOS_CFG_VAL                      0x00000001
#define DMC_QOS_CFG_SC1_VAL                  0x00000001
#define DMC_RD_QOS_CFG_TIME0_VAL             0x000C80C8
#define DMC_RD_QOS_CFG_TIME1_VAL             0x0008C08C
#define DMC_RD_QOS_CFG_TIME2_VAL             0x00FFF050
#define DMC_RD_QOS_CFG_TIME3_VAL             0x00000028
#define DMC_WR_QOS_CFG_TIME0_VAL             0x000ff0ff
#define DMC_WR_QOS_CFG_TIME1_VAL             0x000ff0ff
#define DMC_WR_QOS_CFG_TIME2_VAL             0x000ff0ff
#define DMC_WR_QOS_CFG_TIME3_VAL             0x00000028
#define DVFS_GOING_CFG_CSR_VAL               0x00F80000

#define DMC_VWDB_CFG_2_VAL                   0x232C0C90
#define DMC_VWDB_CFG_3_VAL                   0x42017098
#define BENCHMARK_DMC_VWDB_CFG_2_VAL         0x232C0C9E
#define BENCHMARK_DMC_VWDB_CFG_3_VAL         0xC080F098

#define TPC_VENC_VAL                         0x0000A044
#define TPC_HS2_ETH_CFG0_VAL                 0x00010085
#define TPC_HS2_ETH_CFG7_VAL                 0x66666666
#define TPC_HS2_ETH_CFG8_VAL                 0x66666666

#define ISP_GPDMA_VAL                        0x00000033

#endif
