/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for dcc
 *
 */

#ifndef __DCC_REGIF_H__
#define __DCC_REGIF_H__

#define DCC_COMM_CFG                     0x0000
#define DCC_COMM_CFG_DCFG_TRANS_EN_SHIFT                              0
#define DCC_COMM_CFG_DCFG_TRANS_EN_MASK                               0x00000001
#define DCC_COMM_CFG_SCFG_LINK_MODE_SHIFT                             1
#define DCC_COMM_CFG_SCFG_LINK_MODE_MASK                              0x00000002
#define DCC_COMM_CFG_SCFG_PC_SIZE_SHIFT                               2
#define DCC_COMM_CFG_SCFG_PC_SIZE_MASK                                0x00000ffc
#define DCC_DDR_HD_ADDR_H                0x0004
#define DCC_DDR_HD_ADDR_L                0x0008
#define DCC_DDR_WRAP_ADDR_H              0x000c
#define DCC_DDR_WRAP_ADDR_L              0x0010
#define DCC_SRAM_ZOOM_ALLC               0x0014
#define DCC_SRAM_ZOOM_ALLC_DCFG_ALLC_PULSE_SHIFT                      0
#define DCC_MEM_PMHUB_DCC                0x0024
#define DCC_MEM_PMHUB_DCC_SC_PMHUB_MEM_DS_SHIFT                       0
#define DCC_MEM_PMHUB_DCC_SC_PMHUB_MEM_DS_MASK                        0x00000001
#define DCC_MEM_PMHUB_DCC_SC_PMHUB_MEM_SD_SHIFT                       1
#define DCC_MEM_PMHUB_DCC_SC_PMHUB_MEM_SD_MASK                        0x00000002
#define DCC_CHANNEL_ENABLE_L_CONTROL     0x0030
#define DCC_CHANNEL_ENABLE_H_CONTROL     0x0034
#define DCC_CHANNEL_ENABLE_H_CONTROL_SCFG_CH_EN_H_BUS_SHIFT           0
#define DCC_CHANNEL_ENABLE_H_CONTROL_SCFG_CH_EN_H_BUS_MASK            0x0000001f
#define DCC_DBG_PKG_RR_L_LOG             0x0038
#define DCC_DBG_PKG_RR_H_LOG             0x003c
#define DCC_DBG_PKG_RR_H_LOG_DBG_PKG_ARB_H_LOG_SHIFT                  0
#define DCC_DBG_PKG_RR_H_LOG_DBG_PKG_ARB_H_LOG_MASK                   0x0000001f
#define DCC_DBG_TRANS_RR_L_LOG           0x0040
#define DCC_DBG_TRANS_RR_H_LOG           0x0044
#define DCC_DBG_TRANS_RR_H_LOG_DBG_TRANS_ARB_H_LOG_SHIFT              0
#define DCC_DBG_TRANS_RR_H_LOG_DBG_TRANS_ARB_H_LOG_MASK               0x0000001f
#define DCC_DBG_COMMON_INFO              0x0048
#define DCC_DBG_COMMON_INFO_DBG_TRANS_CUR_ST_SHIFT                    0
#define DCC_DBG_COMMON_INFO_DBG_TRANS_CUR_ST_MASK                     0x00000007
#define DCC_DBG_COMMON_INFO_DBG_TRANS_NXT_ST_SHIFT                    3
#define DCC_DBG_COMMON_INFO_DBG_TRANS_NXT_ST_MASK                     0x00000038
#define DCC_DBG_COMMON_INFO_DBG_MREAD_WAIT_SHIFT                      6
#define DCC_DBG_COMMON_INFO_DBG_MREAD_WAIT_MASK                       0x00000040
#define DCC_DBG_COMMON_INFO_DBG_MWRITE_WAIT_SHIFT                     7
#define DCC_DBG_COMMON_INFO_DBG_MWRITE_WAIT_MASK                      0x00000080
#define DCC_CH_L_STATUS                  0x0400
#define DCC_CH_H_STATUS                  0x0404
#define DCC_CH_H_STATUS_RO_CH_H_BUSY_SHIFT                            0
#define DCC_CH_H_STATUS_RO_CH_H_BUSY_MASK                             0x0000001f
#define DCC_DBG_MADDR_H                  0x0a00
#define DCC_DBG_MADDR_L                  0x0a04
#define DCC_AXI_GM_CFG                   0x0a08
#define DCC_AXI_GM_CFG_MQOS_SHIFT                                     0
#define DCC_AXI_GM_CFG_MQOS_MASK                                      0x0000000f
#define DCC_AXI_GM_CFG_MCACHE_SHIFT                                   4
#define DCC_AXI_GM_CFG_MCACHE_MASK                                    0x000000f0
#define DCC_INTR_CONV_INT_RAW            0x0b00
#define DCC_INTR_CONV_INT_RAW_INTR_RLINK_INVLD_ERR_RAW_SHIFT          0
#define DCC_INTR_CONV_INT_RAW_INTR_NLINK_IS_LAST_RAW_SHIFT            1
#define DCC_INTR_CONV_INT_RAW_INTR_WRAP_UPDT_RAW_SHIFT                2
#define DCC_INTR_CONV_INT_RAW_INTR_AXI_WR_ERR_RAW_SHIFT               3
#define DCC_INTR_CONV_INT_RAW_INTR_AXI_RD_ERR_RAW_SHIFT               4
#define DCC_INTR_CONV_INT_RAW_INTR_SFIFO_OVFLW_RAW_SHIFT              5
#define DCC_INTR_CONV_INT_FORCE          0x0b04
#define DCC_INTR_CONV_INT_FORCE_INTR_RLINK_INVLD_ERR_RAW_SHIFT        0
#define DCC_INTR_CONV_INT_FORCE_INTR_NLINK_IS_LAST_RAW_SHIFT          1
#define DCC_INTR_CONV_INT_FORCE_INTR_WRAP_UPDT_RAW_SHIFT              2
#define DCC_INTR_CONV_INT_FORCE_INTR_AXI_WR_ERR_RAW_SHIFT             3
#define DCC_INTR_CONV_INT_FORCE_INTR_AXI_RD_ERR_RAW_SHIFT             4
#define DCC_INTR_CONV_INT_FORCE_INTR_SFIFO_OVFLW_RAW_SHIFT            5
#define DCC_INTR_CONV_INT_MASK           0x0b08
#define DCC_INTR_CONV_INT_MASK_INTR_RLINK_INVLD_ERR_MASK_SHIFT        0
#define DCC_INTR_CONV_INT_MASK_INTR_RLINK_INVLD_ERR_MASK_MASK         0x00000001
#define DCC_INTR_CONV_INT_MASK_INTR_NLINK_IS_LAST_MASK_SHIFT          1
#define DCC_INTR_CONV_INT_MASK_INTR_NLINK_IS_LAST_MASK_MASK           0x00000002
#define DCC_INTR_CONV_INT_MASK_INTR_WRAP_UPDT_MASK_SHIFT              2
#define DCC_INTR_CONV_INT_MASK_INTR_WRAP_UPDT_MASK_MASK               0x00000004
#define DCC_INTR_CONV_INT_MASK_INTR_AXI_WR_ERR_MASK_SHIFT             3
#define DCC_INTR_CONV_INT_MASK_INTR_AXI_WR_ERR_MASK_MASK              0x00000008
#define DCC_INTR_CONV_INT_MASK_INTR_AXI_RD_ERR_MASK_SHIFT             4
#define DCC_INTR_CONV_INT_MASK_INTR_AXI_RD_ERR_MASK_MASK              0x00000010
#define DCC_INTR_CONV_INT_MASK_INTR_SFIFO_OVFLW_MASK_SHIFT            5
#define DCC_INTR_CONV_INT_MASK_INTR_SFIFO_OVFLW_MASK_MASK             0x00000020
#define DCC_INTR_CONV_INT_STATUS         0x0b0c
#define DCC_INTR_CONV_INT_STATUS_INTR_RLINK_INVLD_ERR_STATUS_SHIFT    0
#define DCC_INTR_CONV_INT_STATUS_INTR_RLINK_INVLD_ERR_STATUS_MASK     0x00000001
#define DCC_INTR_CONV_INT_STATUS_INTR_NLINK_IS_LAST_STATUS_SHIFT      1
#define DCC_INTR_CONV_INT_STATUS_INTR_NLINK_IS_LAST_STATUS_MASK       0x00000002
#define DCC_INTR_CONV_INT_STATUS_INTR_WRAP_UPDT_STATUS_SHIFT          2
#define DCC_INTR_CONV_INT_STATUS_INTR_WRAP_UPDT_STATUS_MASK           0x00000004
#define DCC_INTR_CONV_INT_STATUS_INTR_AXI_WR_ERR_STATUS_SHIFT         3
#define DCC_INTR_CONV_INT_STATUS_INTR_AXI_WR_ERR_STATUS_MASK          0x00000008
#define DCC_INTR_CONV_INT_STATUS_INTR_AXI_RD_ERR_STATUS_SHIFT         4
#define DCC_INTR_CONV_INT_STATUS_INTR_AXI_RD_ERR_STATUS_MASK          0x00000010
#define DCC_INTR_CONV_INT_STATUS_INTR_SFIFO_OVFLW_STATUS_SHIFT        5
#define DCC_INTR_CONV_INT_STATUS_INTR_SFIFO_OVFLW_STATUS_MASK         0x00000020
#define DCC_RSV_DCC                      0x0f00
#define DCC_IP_VERSION                   0x3ffc

#define INTR_PER_CH_BASE_0   0xc00
#define INTR_PER_CH_BASE_1   0xc10
#define INTR_PER_CH_BASE_2   0xc20
#define INTR_PER_CH_BASE_3   0xc30
#define INTR_PER_CH_BASE_4   0xc40
#define INTR_PER_CH_BASE_5   0xc50
#define INTR_PER_CH_BASE_6   0xc60
#define INTR_PER_CH_BASE_7   0xc70
#define INTR_PER_CH_BASE_8   0xc80
#define INTR_PER_CH_BASE_9   0xc90
#define INTR_PER_CH_BASE_10  0xca0
#define INTR_PER_CH_BASE_11  0xcb0
#define INTR_PER_CH_BASE_12  0xcc0
#define INTR_PER_CH_BASE_13  0xcd0
#define INTR_PER_CH_BASE_14  0xce0
#define INTR_PER_CH_BASE_15  0xcf0
#define INTR_PER_CH_BASE_16  0xd00
#define INTR_PER_CH_BASE_17  0xd10
#define INTR_PER_CH_BASE_18  0xd20
#define INTR_PER_CH_BASE_19  0xd30
#define INTR_PER_CH_BASE_20  0xd40
#define INTR_PER_CH_BASE_21  0xd50
#define INTR_PER_CH_BASE_22  0xd60
#define INTR_PER_CH_BASE_23  0xd70
#define INTR_PER_CH_BASE_24  0xd80
#define INTR_PER_CH_BASE_25  0xd90
#define INTR_PER_CH_BASE_26  0xda0
#define INTR_PER_CH_BASE_27  0xdb0
#define INTR_PER_CH_BASE_28  0xdc0
#define INTR_PER_CH_BASE_29  0xdd0
#define INTR_PER_CH_BASE_30  0xde0
#define INTR_PER_CH_BASE_31  0xdf0
#define INTR_PER_CH_BASE_32  0xe00
#define INTR_PER_CH_BASE_33  0xe10
#define INTR_PER_CH_BASE_34  0xe20
#define INTR_PER_CH_BASE_35  0xe30
#define INTR_PER_CH_BASE_36  0xe40

#define DCC_INTR_PER_CH_36_INT_RAW(base)        base + 0x00
#define DCC_INTR_PER_CH_36_INT_RAW_INTR_SAMP_OT_ERR_36_RAW_SHIFT      0
#define DCC_INTR_PER_CH_36_INT_RAW_INTR_ABN_PKT_ERR_36_RAW_SHIFT      1
#define DCC_INTR_PER_CH_36_INT_RAW_INTR_AFIFO_OVFLW_36_RAW_SHIFT      2
#define DCC_INTR_PER_CH_36_INT_FORCE(base)      base + 0x04
#define DCC_INTR_PER_CH_36_INT_FORCE_INTR_SAMP_OT_ERR_36_RAW_SHIFT    0
#define DCC_INTR_PER_CH_36_INT_FORCE_INTR_ABN_PKT_ERR_36_RAW_SHIFT    1
#define DCC_INTR_PER_CH_36_INT_FORCE_INTR_AFIFO_OVFLW_36_RAW_SHIFT    2
#define DCC_INTR_PER_CH_36_INT_MASK(base)       base + 0x08
#define DCC_INTR_PER_CH_36_INT_MASK_INTR_SAMP_OT_ERR_36_MASK_SHIFT    0
#define DCC_INTR_PER_CH_36_INT_MASK_INTR_SAMP_OT_ERR_36_MASK_MASK     0x00000001
#define DCC_INTR_PER_CH_36_INT_MASK_INTR_ABN_PKT_ERR_36_MASK_SHIFT    1
#define DCC_INTR_PER_CH_36_INT_MASK_INTR_ABN_PKT_ERR_36_MASK_MASK     0x00000002
#define DCC_INTR_PER_CH_36_INT_MASK_INTR_AFIFO_OVFLW_36_MASK_SHIFT    2
#define DCC_INTR_PER_CH_36_INT_MASK_INTR_AFIFO_OVFLW_36_MASK_MASK     0x00000004
#define DCC_INTR_PER_CH_36_INT_STATUS(base)     base + 0x0c
#define DCC_INTR_PER_CH_36_INT_STATUS_INTR_SAMP_OT_ERR_36_STATUS_SHIFT 0
#define DCC_INTR_PER_CH_36_INT_STATUS_INTR_SAMP_OT_ERR_36_STATUS_MASK  0x00000001
#define DCC_INTR_PER_CH_36_INT_STATUS_INTR_ABN_PKT_ERR_36_STATUS_SHIFT 1
#define DCC_INTR_PER_CH_36_INT_STATUS_INTR_ABN_PKT_ERR_36_STATUS_MASK  0x00000002
#define DCC_INTR_PER_CH_36_INT_STATUS_INTR_AFIFO_OVFLW_36_STATUS_SHIFT 2
#define DCC_INTR_PER_CH_36_INT_STATUS_INTR_AFIFO_OVFLW_36_STATUS_MASK  0x00000004

#define PC_DYN_L_INFO_BASE_0   0x600
#define PC_DYN_L_INFO_BASE_1   0x604
#define PC_DYN_L_INFO_BASE_2   0x608
#define PC_DYN_L_INFO_BASE_3   0x60c
#define PC_DYN_L_INFO_BASE_4   0x610
#define PC_DYN_L_INFO_BASE_5   0x614
#define PC_DYN_L_INFO_BASE_6   0x618
#define PC_DYN_L_INFO_BASE_7   0x61c
#define PC_DYN_L_INFO_BASE_8   0x620
#define PC_DYN_L_INFO_BASE_9   0x624
#define PC_DYN_L_INFO_BASE_10  0x628
#define PC_DYN_L_INFO_BASE_11  0x62c
#define PC_DYN_L_INFO_BASE_12  0x630
#define PC_DYN_L_INFO_BASE_13  0x634
#define PC_DYN_L_INFO_BASE_14  0x638
#define PC_DYN_L_INFO_BASE_15  0x63c
#define PC_DYN_L_INFO_BASE_16  0x640
#define PC_DYN_L_INFO_BASE_17  0x644
#define PC_DYN_L_INFO_BASE_18  0x648
#define PC_DYN_L_INFO_BASE_19  0x64c
#define PC_DYN_L_INFO_BASE_20  0x650
#define PC_DYN_L_INFO_BASE_21  0x654
#define PC_DYN_L_INFO_BASE_22  0x658
#define PC_DYN_L_INFO_BASE_23  0x65c
#define PC_DYN_L_INFO_BASE_24  0x660
#define PC_DYN_L_INFO_BASE_25  0x664
#define PC_DYN_L_INFO_BASE_26  0x668
#define PC_DYN_L_INFO_BASE_27  0x66c
#define PC_DYN_L_INFO_BASE_28  0x670
#define PC_DYN_L_INFO_BASE_29  0x674
#define PC_DYN_L_INFO_BASE_30  0x678
#define PC_DYN_L_INFO_BASE_31  0x67c
#define PC_DYN_L_INFO_BASE_32  0x680
#define PC_DYN_L_INFO_BASE_33  0x684
#define PC_DYN_L_INFO_BASE_34  0x688
#define PC_DYN_L_INFO_BASE_35  0x68c
#define PC_DYN_L_INFO_BASE_36  0x690

#define DCC_PC_DYN_L_INFO_21(base)     base + 0x00

#define PC_STAT_H_INFO_BASE_0   0x700
#define PC_STAT_H_INFO_BASE_1   0x704
#define PC_STAT_H_INFO_BASE_2   0x708
#define PC_STAT_H_INFO_BASE_3   0x70c
#define PC_STAT_H_INFO_BASE_4   0x710
#define PC_STAT_H_INFO_BASE_5   0x714
#define PC_STAT_H_INFO_BASE_6   0x718
#define PC_STAT_H_INFO_BASE_7   0x71c
#define PC_STAT_H_INFO_BASE_8   0x720
#define PC_STAT_H_INFO_BASE_9   0x724
#define PC_STAT_H_INFO_BASE_10  0x728
#define PC_STAT_H_INFO_BASE_11  0x72c
#define PC_STAT_H_INFO_BASE_12  0x730
#define PC_STAT_H_INFO_BASE_13  0x734
#define PC_STAT_H_INFO_BASE_14  0x738
#define PC_STAT_H_INFO_BASE_15  0x73c
#define PC_STAT_H_INFO_BASE_16  0x740
#define PC_STAT_H_INFO_BASE_17  0x744
#define PC_STAT_H_INFO_BASE_18  0x748
#define PC_STAT_H_INFO_BASE_19  0x74c
#define PC_STAT_H_INFO_BASE_20  0x750
#define PC_STAT_H_INFO_BASE_21  0x754
#define PC_STAT_H_INFO_BASE_22  0x758
#define PC_STAT_H_INFO_BASE_23  0x75c
#define PC_STAT_H_INFO_BASE_24  0x760
#define PC_STAT_H_INFO_BASE_25  0x764
#define PC_STAT_H_INFO_BASE_26  0x768
#define PC_STAT_H_INFO_BASE_27  0x76c
#define PC_STAT_H_INFO_BASE_28  0x770
#define PC_STAT_H_INFO_BASE_29  0x774
#define PC_STAT_H_INFO_BASE_30  0x778
#define PC_STAT_H_INFO_BASE_31  0x77c
#define PC_STAT_H_INFO_BASE_32  0x780
#define PC_STAT_H_INFO_BASE_33  0x784
#define PC_STAT_H_INFO_BASE_34  0x788
#define PC_STAT_H_INFO_BASE_35  0x78c
#define PC_STAT_H_INFO_BASE_36  0x790

#define DCC_PC_STAT_H_INFO_31(base)     base + 0x00

#define PC_STAT_L_INFO_BASE_0   0x800
#define PC_STAT_L_INFO_BASE_1   0x804
#define PC_STAT_L_INFO_BASE_2   0x808
#define PC_STAT_L_INFO_BASE_3   0x80c
#define PC_STAT_L_INFO_BASE_4   0x810
#define PC_STAT_L_INFO_BASE_5   0x814
#define PC_STAT_L_INFO_BASE_6   0x818
#define PC_STAT_L_INFO_BASE_7   0x81c
#define PC_STAT_L_INFO_BASE_8   0x820
#define PC_STAT_L_INFO_BASE_9   0x824
#define PC_STAT_L_INFO_BASE_10  0x828
#define PC_STAT_L_INFO_BASE_11  0x82c
#define PC_STAT_L_INFO_BASE_12  0x830
#define PC_STAT_L_INFO_BASE_13  0x834
#define PC_STAT_L_INFO_BASE_14  0x838
#define PC_STAT_L_INFO_BASE_15  0x83c
#define PC_STAT_L_INFO_BASE_16  0x840
#define PC_STAT_L_INFO_BASE_17  0x844
#define PC_STAT_L_INFO_BASE_18  0x848
#define PC_STAT_L_INFO_BASE_19  0x84c
#define PC_STAT_L_INFO_BASE_20  0x850
#define PC_STAT_L_INFO_BASE_21  0x854
#define PC_STAT_L_INFO_BASE_22  0x858
#define PC_STAT_L_INFO_BASE_23  0x85c
#define PC_STAT_L_INFO_BASE_24  0x860
#define PC_STAT_L_INFO_BASE_25  0x864
#define PC_STAT_L_INFO_BASE_26  0x868
#define PC_STAT_L_INFO_BASE_27  0x86c
#define PC_STAT_L_INFO_BASE_28  0x870
#define PC_STAT_L_INFO_BASE_29  0x874
#define PC_STAT_L_INFO_BASE_30  0x878
#define PC_STAT_L_INFO_BASE_31  0x87c
#define PC_STAT_L_INFO_BASE_32  0x880
#define PC_STAT_L_INFO_BASE_33  0x884
#define PC_STAT_L_INFO_BASE_34  0x888
#define PC_STAT_L_INFO_BASE_35  0x88c
#define PC_STAT_L_INFO_BASE_36  0x890

#define DCC_PC_STAT_L_INFO_26(base)     base + 0x00

#define PC_WORK_SAMP_CTRL1_BASE_0   0x200
#define PC_WORK_SAMP_CTRL1_BASE_1   0x204
#define PC_WORK_SAMP_CTRL1_BASE_2   0x208
#define PC_WORK_SAMP_CTRL1_BASE_3   0x20c
#define PC_WORK_SAMP_CTRL1_BASE_4   0x210
#define PC_WORK_SAMP_CTRL1_BASE_5   0x214
#define PC_WORK_SAMP_CTRL1_BASE_6   0x218
#define PC_WORK_SAMP_CTRL1_BASE_7   0x21c
#define PC_WORK_SAMP_CTRL1_BASE_8   0x220
#define PC_WORK_SAMP_CTRL1_BASE_9   0x224
#define PC_WORK_SAMP_CTRL1_BASE_10  0x228
#define PC_WORK_SAMP_CTRL1_BASE_11  0x22c
#define PC_WORK_SAMP_CTRL1_BASE_12  0x230
#define PC_WORK_SAMP_CTRL1_BASE_13  0x234
#define PC_WORK_SAMP_CTRL1_BASE_14  0x238
#define PC_WORK_SAMP_CTRL1_BASE_15  0x23c
#define PC_WORK_SAMP_CTRL1_BASE_16  0x240
#define PC_WORK_SAMP_CTRL1_BASE_17  0x244
#define PC_WORK_SAMP_CTRL1_BASE_18  0x248
#define PC_WORK_SAMP_CTRL1_BASE_19  0x24c
#define PC_WORK_SAMP_CTRL1_BASE_20  0x250
#define PC_WORK_SAMP_CTRL1_BASE_21  0x254
#define PC_WORK_SAMP_CTRL1_BASE_22  0x258
#define PC_WORK_SAMP_CTRL1_BASE_23  0x25c
#define PC_WORK_SAMP_CTRL1_BASE_24  0x260
#define PC_WORK_SAMP_CTRL1_BASE_25  0x264
#define PC_WORK_SAMP_CTRL1_BASE_26  0x268
#define PC_WORK_SAMP_CTRL1_BASE_27  0x26c
#define PC_WORK_SAMP_CTRL1_BASE_28  0x270
#define PC_WORK_SAMP_CTRL1_BASE_29  0x274
#define PC_WORK_SAMP_CTRL1_BASE_30  0x278
#define PC_WORK_SAMP_CTRL1_BASE_31  0x27c
#define PC_WORK_SAMP_CTRL1_BASE_32  0x280
#define PC_WORK_SAMP_CTRL1_BASE_33  0x284
#define PC_WORK_SAMP_CTRL1_BASE_34  0x288
#define PC_WORK_SAMP_CTRL1_BASE_35  0x28c
#define PC_WORK_SAMP_CTRL1_BASE_36  0x290

#define DCC_PC_WORK_SAMP_CTRL1_31(base)     base + 0x00
#define DCC_PC_WORK_SAMP_CTRL1_31_SCFG_SAMP_TIMES_31_SHIFT    0
#define DCC_PC_WORK_SAMP_CTRL1_31_SCFG_SAMP_TIMES_31_MASK     0x00003fff
#define DCC_PC_WORK_SAMP_CTRL1_31_SCFG_SAMP_ITVL_TRSH_31_SHIFT 14
#define DCC_PC_WORK_SAMP_CTRL1_31_SCFG_SAMP_ITVL_TRSH_31_MASK  0x03ffc000

#define PC_DYN_H_INFO_BASE_0   0x500
#define PC_DYN_H_INFO_BASE_1   0x504
#define PC_DYN_H_INFO_BASE_2   0x508
#define PC_DYN_H_INFO_BASE_3   0x50c
#define PC_DYN_H_INFO_BASE_4   0x510
#define PC_DYN_H_INFO_BASE_5   0x514
#define PC_DYN_H_INFO_BASE_6   0x518
#define PC_DYN_H_INFO_BASE_7   0x51c
#define PC_DYN_H_INFO_BASE_8   0x520
#define PC_DYN_H_INFO_BASE_9   0x524
#define PC_DYN_H_INFO_BASE_10  0x528
#define PC_DYN_H_INFO_BASE_11  0x52c
#define PC_DYN_H_INFO_BASE_12  0x530
#define PC_DYN_H_INFO_BASE_13  0x534
#define PC_DYN_H_INFO_BASE_14  0x538
#define PC_DYN_H_INFO_BASE_15  0x53c
#define PC_DYN_H_INFO_BASE_16  0x540
#define PC_DYN_H_INFO_BASE_17  0x544
#define PC_DYN_H_INFO_BASE_18  0x548
#define PC_DYN_H_INFO_BASE_19  0x54c
#define PC_DYN_H_INFO_BASE_20  0x550
#define PC_DYN_H_INFO_BASE_21  0x554
#define PC_DYN_H_INFO_BASE_22  0x558
#define PC_DYN_H_INFO_BASE_23  0x55c
#define PC_DYN_H_INFO_BASE_24  0x560
#define PC_DYN_H_INFO_BASE_25  0x564
#define PC_DYN_H_INFO_BASE_26  0x568
#define PC_DYN_H_INFO_BASE_27  0x56c
#define PC_DYN_H_INFO_BASE_28  0x570
#define PC_DYN_H_INFO_BASE_29  0x574
#define PC_DYN_H_INFO_BASE_30  0x578
#define PC_DYN_H_INFO_BASE_31  0x57c
#define PC_DYN_H_INFO_BASE_32  0x580
#define PC_DYN_H_INFO_BASE_33  0x584
#define PC_DYN_H_INFO_BASE_34  0x588
#define PC_DYN_H_INFO_BASE_35  0x58c
#define PC_DYN_H_INFO_BASE_36  0x590

#define DCC_PC_DYN_H_INFO_26(base)     base + 0x00

#define PC_SAMP_EN_BASE_0   0x300
#define PC_SAMP_EN_BASE_1   0x304
#define PC_SAMP_EN_BASE_2   0x308
#define PC_SAMP_EN_BASE_3   0x30c
#define PC_SAMP_EN_BASE_4   0x310
#define PC_SAMP_EN_BASE_5   0x314
#define PC_SAMP_EN_BASE_6   0x318
#define PC_SAMP_EN_BASE_7   0x31c
#define PC_SAMP_EN_BASE_8   0x320
#define PC_SAMP_EN_BASE_9   0x324
#define PC_SAMP_EN_BASE_10  0x328
#define PC_SAMP_EN_BASE_11  0x32c
#define PC_SAMP_EN_BASE_12  0x330
#define PC_SAMP_EN_BASE_13  0x334
#define PC_SAMP_EN_BASE_14  0x338
#define PC_SAMP_EN_BASE_15  0x33c
#define PC_SAMP_EN_BASE_16  0x340
#define PC_SAMP_EN_BASE_17  0x344
#define PC_SAMP_EN_BASE_18  0x348
#define PC_SAMP_EN_BASE_19  0x34c
#define PC_SAMP_EN_BASE_20  0x350
#define PC_SAMP_EN_BASE_21  0x354
#define PC_SAMP_EN_BASE_22  0x358
#define PC_SAMP_EN_BASE_23  0x35c
#define PC_SAMP_EN_BASE_24  0x360
#define PC_SAMP_EN_BASE_25  0x364
#define PC_SAMP_EN_BASE_26  0x368
#define PC_SAMP_EN_BASE_27  0x36c
#define PC_SAMP_EN_BASE_28  0x370
#define PC_SAMP_EN_BASE_29  0x374
#define PC_SAMP_EN_BASE_30  0x378
#define PC_SAMP_EN_BASE_31  0x37c
#define PC_SAMP_EN_BASE_32  0x380
#define PC_SAMP_EN_BASE_33  0x384
#define PC_SAMP_EN_BASE_34  0x388
#define PC_SAMP_EN_BASE_35  0x38c
#define PC_SAMP_EN_BASE_36  0x390

#define DCC_PC_SAMP_EN_26(base)     base + 0x00
#define DCC_PC_SAMP_EN_26_DCFG_SAMP_EN_26_SHIFT 0
#define DCC_PC_SAMP_EN_26_DCFG_SAMP_EN_26_MASK  0x00000001

#define PC_WORK_SAMP_CTRL0_BASE_0   0x100
#define PC_WORK_SAMP_CTRL0_BASE_1   0x104
#define PC_WORK_SAMP_CTRL0_BASE_2   0x108
#define PC_WORK_SAMP_CTRL0_BASE_3   0x10c
#define PC_WORK_SAMP_CTRL0_BASE_4   0x110
#define PC_WORK_SAMP_CTRL0_BASE_5   0x114
#define PC_WORK_SAMP_CTRL0_BASE_6   0x118
#define PC_WORK_SAMP_CTRL0_BASE_7   0x11c
#define PC_WORK_SAMP_CTRL0_BASE_8   0x120
#define PC_WORK_SAMP_CTRL0_BASE_9   0x124
#define PC_WORK_SAMP_CTRL0_BASE_10  0x128
#define PC_WORK_SAMP_CTRL0_BASE_11  0x12c
#define PC_WORK_SAMP_CTRL0_BASE_12  0x130
#define PC_WORK_SAMP_CTRL0_BASE_13  0x134
#define PC_WORK_SAMP_CTRL0_BASE_14  0x138
#define PC_WORK_SAMP_CTRL0_BASE_15  0x13c
#define PC_WORK_SAMP_CTRL0_BASE_16  0x140
#define PC_WORK_SAMP_CTRL0_BASE_17  0x144
#define PC_WORK_SAMP_CTRL0_BASE_18  0x148
#define PC_WORK_SAMP_CTRL0_BASE_19  0x14c
#define PC_WORK_SAMP_CTRL0_BASE_20  0x150
#define PC_WORK_SAMP_CTRL0_BASE_21  0x154
#define PC_WORK_SAMP_CTRL0_BASE_22  0x158
#define PC_WORK_SAMP_CTRL0_BASE_23  0x15c
#define PC_WORK_SAMP_CTRL0_BASE_24  0x160
#define PC_WORK_SAMP_CTRL0_BASE_25  0x164
#define PC_WORK_SAMP_CTRL0_BASE_26  0x168
#define PC_WORK_SAMP_CTRL0_BASE_27  0x16c
#define PC_WORK_SAMP_CTRL0_BASE_28  0x170
#define PC_WORK_SAMP_CTRL0_BASE_29  0x174
#define PC_WORK_SAMP_CTRL0_BASE_30  0x178
#define PC_WORK_SAMP_CTRL0_BASE_31  0x17c
#define PC_WORK_SAMP_CTRL0_BASE_32  0x180
#define PC_WORK_SAMP_CTRL0_BASE_33  0x184
#define PC_WORK_SAMP_CTRL0_BASE_34  0x188
#define PC_WORK_SAMP_CTRL0_BASE_35  0x18c
#define PC_WORK_SAMP_CTRL0_BASE_36  0x190

#define DCC_PC_WORK_SAMP_CTRL0_4(base)     base + 0x00
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_WORK_MODE_4_SHIFT   0
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_WORK_MODE_4_MASK    0x00000001
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_SAMP_MODE_4_SHIFT   1
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_SAMP_MODE_4_MASK    0x00000006
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_SAMP_OT_TRSH_4_SHIFT 3
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_SAMP_OT_TRSH_4_MASK  0x000007f8
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_M0_M1_SIZE_4_SHIFT  11
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_M0_M1_SIZE_4_MASK   0x00001800
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_CLR_BYPASS_4_SHIFT  13
#define DCC_PC_WORK_SAMP_CTRL0_4_SCFG_CLR_BYPASS_4_MASK   0x00002000

#define DBG_PC_INFO_BASE_0   0x900
#define DBG_PC_INFO_BASE_1   0x904
#define DBG_PC_INFO_BASE_2   0x908
#define DBG_PC_INFO_BASE_3   0x90c
#define DBG_PC_INFO_BASE_4   0x910
#define DBG_PC_INFO_BASE_5   0x914
#define DBG_PC_INFO_BASE_6   0x918
#define DBG_PC_INFO_BASE_7   0x91c
#define DBG_PC_INFO_BASE_8   0x920
#define DBG_PC_INFO_BASE_9   0x924
#define DBG_PC_INFO_BASE_10  0x928
#define DBG_PC_INFO_BASE_11  0x92c
#define DBG_PC_INFO_BASE_12  0x930
#define DBG_PC_INFO_BASE_13  0x934
#define DBG_PC_INFO_BASE_14  0x938
#define DBG_PC_INFO_BASE_15  0x93c
#define DBG_PC_INFO_BASE_16  0x940
#define DBG_PC_INFO_BASE_17  0x944
#define DBG_PC_INFO_BASE_18  0x948
#define DBG_PC_INFO_BASE_19  0x94c
#define DBG_PC_INFO_BASE_20  0x950
#define DBG_PC_INFO_BASE_21  0x954
#define DBG_PC_INFO_BASE_22  0x958
#define DBG_PC_INFO_BASE_23  0x95c
#define DBG_PC_INFO_BASE_24  0x960
#define DBG_PC_INFO_BASE_25  0x964
#define DBG_PC_INFO_BASE_26  0x968
#define DBG_PC_INFO_BASE_27  0x96c
#define DBG_PC_INFO_BASE_28  0x970
#define DBG_PC_INFO_BASE_29  0x974
#define DBG_PC_INFO_BASE_30  0x978
#define DBG_PC_INFO_BASE_31  0x97c
#define DBG_PC_INFO_BASE_32  0x980
#define DBG_PC_INFO_BASE_33  0x984
#define DBG_PC_INFO_BASE_34  0x988
#define DBG_PC_INFO_BASE_35  0x98c
#define DBG_PC_INFO_BASE_36  0x990

#define DCC_DBG_PC_INFO_16(base)     base + 0x00
#define DCC_DBG_PC_INFO_16_DBG_SCTRL_CUR_ST_16_SHIFT 0
#define DCC_DBG_PC_INFO_16_DBG_SCTRL_CUR_ST_16_MASK  0x00000003
#define DCC_DBG_PC_INFO_16_DBG_SCTRL_NXT_ST_16_SHIFT 2
#define DCC_DBG_PC_INFO_16_DBG_SCTRL_NXT_ST_16_MASK  0x0000000c
#define DCC_DBG_PC_INFO_16_DBG_PKG_CUR_ST_16_SHIFT  4
#define DCC_DBG_PC_INFO_16_DBG_PKG_CUR_ST_16_MASK   0x00000030
#define DCC_DBG_PC_INFO_16_DBG_PKG_NXT_ST_16_SHIFT  6
#define DCC_DBG_PC_INFO_16_DBG_PKG_NXT_ST_16_MASK   0x000000c0
#define DCC_DBG_PC_INFO_16_DBG_AFIFO_EMPTY_16_SHIFT 8
#define DCC_DBG_PC_INFO_16_DBG_AFIFO_EMPTY_16_MASK  0x00000100
#define DCC_DBG_PC_INFO_16_DBG_AFIFO_FULL_16_SHIFT  9
#define DCC_DBG_PC_INFO_16_DBG_AFIFO_FULL_16_MASK   0x00000200
#define DCC_DBG_PC_INFO_16_DBG_SFIFO_FULL_16_SHIFT  10
#define DCC_DBG_PC_INFO_16_DBG_SFIFO_FULL_16_MASK   0x00000400
#define DCC_DBG_PC_INFO_16_DBG_SFIFO_EMPTY_16_SHIFT 11
#define DCC_DBG_PC_INFO_16_DBG_SFIFO_EMPTY_16_MASK  0x00000800

typedef union {
    unsigned int val;
    struct {
        unsigned int dcfg_trans_en  :  1;
        unsigned int scfg_link_mode :  1;
        unsigned int scfg_pc_size   : 10;
        unsigned int reserved_0     :  4;
        unsigned int _bm_           : 16;
    } reg;
} dcc_comm_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scfg_hd_addr_h : 32;
    } reg;
} dcc_ddr_hd_addr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scfg_hd_addr_l : 32;
    } reg;
} dcc_ddr_hd_addr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scfg_wrap_addr_h : 32;
    } reg;
} dcc_ddr_wrap_addr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scfg_wrap_addr_l : 32;
    } reg;
} dcc_ddr_wrap_addr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dcfg_allc_pulse :  1;
        unsigned int reserved_0      : 31;
    } reg;
} dcc_sram_zoom_allc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_pmhub_dcc_mem_ds :  1;
        unsigned int sc_pmhub_dcc_mem_sd :  1;
        unsigned int reserved_0          : 14;
        unsigned int _bm_                : 16;
    } reg;
} dcc_mem_pmhub_dcc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scfg_ch_en_l_bus : 32;
    } reg;
} dcc_channel_enable_l_control_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scfg_ch_en_h_bus :  5;
        unsigned int reserved_0       : 27;
    } reg;
} dcc_channel_enable_h_control_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_pkg_arb_l_log : 32;
    } reg;
} dcc_dbg_pkg_rr_l_log_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_pkg_arb_h_log :  5;
        unsigned int reserved_0        : 27;
    } reg;
} dcc_dbg_pkg_rr_h_log_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_trans_arb_l_log : 32;
    } reg;
} dcc_dbg_trans_rr_l_log_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_trans_arb_h_log :  5;
        unsigned int reserved_0          : 27;
    } reg;
} dcc_dbg_trans_rr_h_log_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_trans_cur_st :  3;
        unsigned int dbg_trans_nxt_st :  3;
        unsigned int dbg_mread_wait   :  1;
        unsigned int dbg_mwrite_wait  :  1;
        unsigned int reserved_0       : 24;
    } reg;
} dcc_dbg_common_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_ch_l_busy : 32;
    } reg;
} dcc_ch_l_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_ch_h_busy :  5;
        unsigned int reserved_0   : 27;
    } reg;
} dcc_ch_h_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_maddr_h : 32;
    } reg;
} dcc_dbg_maddr_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_maddr_l : 32;
    } reg;
} dcc_dbg_maddr_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mqos       :  4;
        unsigned int mcache     :  4;
        unsigned int reserved_0 : 24;
    } reg;
} dcc_axi_gm_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_rlink_invld_err_raw :  1;
        unsigned int intr_nlink_is_last_raw   :  1;
        unsigned int intr_wrap_updt_raw       :  1;
        unsigned int intr_axi_wr_err_raw      :  1;
        unsigned int intr_axi_rd_err_raw      :  1;
        unsigned int intr_sfifo_ovflw_raw     :  1;
        unsigned int reserved_0               : 26;
    } reg;
} dcc_intr_conv_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_rlink_invld_err_raw :  1;
        unsigned int intr_nlink_is_last_raw   :  1;
        unsigned int intr_wrap_updt_raw       :  1;
        unsigned int intr_axi_wr_err_raw      :  1;
        unsigned int intr_axi_rd_err_raw      :  1;
        unsigned int intr_sfifo_ovflw_raw     :  1;
        unsigned int reserved_0               : 26;
    } reg;
} dcc_intr_conv_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_rlink_invld_err_mask :  1;
        unsigned int intr_nlink_is_last_mask   :  1;
        unsigned int intr_wrap_updt_mask       :  1;
        unsigned int intr_axi_wr_err_mask      :  1;
        unsigned int intr_axi_rd_err_mask      :  1;
        unsigned int intr_sfifo_ovflw_mask     :  1;
        unsigned int reserved_0                : 26;
    } reg;
} dcc_intr_conv_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_rlink_invld_err_status :  1;
        unsigned int intr_nlink_is_last_status   :  1;
        unsigned int intr_wrap_updt_status       :  1;
        unsigned int intr_axi_wr_err_status      :  1;
        unsigned int intr_axi_rd_err_status      :  1;
        unsigned int intr_sfifo_ovflw_status     :  1;
        unsigned int reserved_0                  : 26;
    } reg;
} dcc_intr_conv_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dcc_rsv    : 32;
    } reg;
} dcc_rsv_dcc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ip_version : 32;
    } reg;
} dcc_ip_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_samp_ot_err_raw :  1;
        unsigned int intr_abn_pkt_err_raw :  1;
        unsigned int intr_afifo_ovflw_raw :  1;
        unsigned int reserved_0           : 29;
    } reg;
} dcc_intr_per_ch_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_samp_ot_err_raw :  1;
        unsigned int intr_abn_pkt_err_raw :  1;
        unsigned int intr_afifo_ovflw_raw :  1;
        unsigned int reserved_0           : 29;
    } reg;
} dcc_intr_per_ch_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_samp_ot_err_mask :  1;
        unsigned int intr_abn_pkt_err_mask :  1;
        unsigned int intr_afifo_ovflw_mask :  1;
        unsigned int reserved_0            : 29;
    } reg;
} dcc_intr_per_ch_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_samp_ot_err_status :  1;
        unsigned int intr_abn_pkt_err_status :  1;
        unsigned int intr_afifo_ovflw_status :  1;
        unsigned int reserved_0              : 29;
    } reg;
} dcc_intr_per_ch_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_dyn_sum_l : 32;
    } reg;
} dcc_pc_dyn_l_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_stat_sum_h : 32;
    } reg;
} dcc_pc_stat_h_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_stat_sum_l : 32;
    } reg;
} dcc_pc_stat_l_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scfg_samp_times     : 14;
        unsigned int scfg_samp_itvl_trsh : 12;
        unsigned int reserved_0          :  6;
    } reg;
} dcc_pc_work_samp_ctrl1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ro_dyn_sum_h : 32;
    } reg;
} dcc_pc_dyn_h_info_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dcfg_samp_en :  1;
        unsigned int reserved_0   : 15;
        unsigned int _bm_         : 16;
    } reg;
} dcc_pc_samp_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int scfg_work_mode    :  1;
        unsigned int scfg_samp_mode    :  2;
        unsigned int scfg_samp_ot_trsh :  8;
        unsigned int scfg_m0_m1_size   :  2;
        unsigned int scfg_clr_bypass   :  1;
        unsigned int reserved_0        : 18;
    } reg;
} dcc_pc_work_samp_ctrl0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_sctrl_cur_st :  2;
        unsigned int dbg_sctrl_nxt_st :  2;
        unsigned int dbg_pkg_cur_st   :  2;
        unsigned int dbg_pkg_nxt_st   :  2;
        unsigned int dbg_afifo_empty  :  1;
        unsigned int dbg_afifo_full   :  1;
        unsigned int dbg_sfifo_full   :  1;
        unsigned int dbg_sfifo_empty  :  1;
        unsigned int reserved_0       : 20;
    } reg;
} dcc_dbg_pc_info_t;

#endif
