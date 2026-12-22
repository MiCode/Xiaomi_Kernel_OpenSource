/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_lpus
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 32KiB
 * GenerateDate : 2024-12-19 19:25:20
 * author/date  : 2024.8.27/haoxiaofei
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_LPUS_REGIF_H__
#define __DPU_LPUS_REGIF_H__

#define DPU_LPUS_REG_DEFAULT_NS         0x0000
#define DPU_LPUS_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT       0 /* reg_default_ns, W1P, 1 bit */
#define DPU_LPUS_REG_DEFAULT_SE         0x0004
#define DPU_LPUS_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT       0 /* reg_default_se, W1P, 1 bit */
#define DPU_LPUS_RELOAD_EN_NS           0x000c
#define DPU_LPUS_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT        0
#define DPU_LPUS_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK         0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_LPUS_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT        1
#define DPU_LPUS_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK         0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_LPUS_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT         2
#define DPU_LPUS_RELOAD_EN_NS_SHADOW_READ_EN_MASK          0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_LPUS_RELOAD_EN_SE           0x0010
#define DPU_LPUS_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT     0
#define DPU_LPUS_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK      0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_LPUS_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT     1
#define DPU_LPUS_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK      0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_LPUS_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT      2
#define DPU_LPUS_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK       0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_LPUS_FORCE_PULSE            0x0014
#define DPU_LPUS_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT      0 /* force_update_pulse, W1P, 1 bit */
#define DPU_LPUS_FORCE_PULSE_SE         0x0018
#define DPU_LPUS_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT 0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_LPUS_SECU_EN                0x001c
#define DPU_LPUS_SECU_EN_SECU_EN_SHIFT                     0
#define DPU_LPUS_SECU_EN_SECU_EN_MASK                      0x00000001 /* secu_en, RW, 1 bit */
#define DPU_LPUS_EN                     0x0040
#define DPU_LPUS_EN_ENABLE_SHIFT                           0
#define DPU_LPUS_EN_ENABLE_MASK                            0x00000001 /* enable, RW, 1 bit */
#define DPU_LPUS_CENTER_COOR            0x0044
#define DPU_LPUS_CENTER_COOR_X_CENTER_SHIFT                0
#define DPU_LPUS_CENTER_COOR_X_CENTER_MASK                 0x00001fff /* x_center, RW, 13 bit */
#define DPU_LPUS_CENTER_COOR_Y_CENTER_SHIFT                13
#define DPU_LPUS_CENTER_COOR_Y_CENTER_MASK                 0x03ffe000 /* y_center, RW, 13 bit */
#define DPU_LPUS_MAX_LEN                0x0048
#define DPU_LPUS_MAX_LEN_MAX_LEN_SHIFT                     0
#define DPU_LPUS_MAX_LEN_MAX_LEN_MASK                      0x0000003f /* max_len, RW, 6 bit */
#define DPU_LPUS_LFT_RADIUS             0x004c
#define DPU_LPUS_LFT_RADIUS_MAX_LFT_RADIUS_SHIFT           0
#define DPU_LPUS_LFT_RADIUS_MAX_LFT_RADIUS_MASK            0x000000ff /* max_lft_radius, RW, 8 bit */
#define DPU_LPUS_LFT_RADIUS_MID_LFT_RADIUS_SHIFT           8
#define DPU_LPUS_LFT_RADIUS_MID_LFT_RADIUS_MASK            0x00007f00 /* mid_lft_radius, RW, 7 bit */
#define DPU_LPUS_LFT_RADIUS_MIN_LFT_RADIUS_SHIFT           16
#define DPU_LPUS_LFT_RADIUS_MIN_LFT_RADIUS_MASK            0x003f0000 /* min_lft_radius, RW, 6 bit */
#define DPU_LPUS_RGT_RADIUS             0x0050
#define DPU_LPUS_RGT_RADIUS_MAX_RGT_RADIUS_SHIFT           0
#define DPU_LPUS_RGT_RADIUS_MAX_RGT_RADIUS_MASK            0x000000ff /* max_rgt_radius, RW, 8 bit */
#define DPU_LPUS_RGT_RADIUS_MID_RGT_RADIUS_SHIFT           8
#define DPU_LPUS_RGT_RADIUS_MID_RGT_RADIUS_MASK            0x00007f00 /* mid_rgt_radius, RW, 7 bit */
#define DPU_LPUS_RGT_RADIUS_MIN_RGT_RADIUS_SHIFT           16
#define DPU_LPUS_RGT_RADIUS_MIN_RGT_RADIUS_MASK            0x003f0000 /* min_rgt_radius, RW, 6 bit */
#define DPU_LPUS_TOP_RADIUS             0x0054
#define DPU_LPUS_TOP_RADIUS_MAX_TOP_RADIUS_SHIFT           0
#define DPU_LPUS_TOP_RADIUS_MAX_TOP_RADIUS_MASK            0x000000ff /* max_top_radius, RW, 8 bit */
#define DPU_LPUS_TOP_RADIUS_MID_TOP_RADIUS_SHIFT           8
#define DPU_LPUS_TOP_RADIUS_MID_TOP_RADIUS_MASK            0x00007f00 /* mid_top_radius, RW, 7 bit */
#define DPU_LPUS_TOP_RADIUS_MIN_TOP_RADIUS_SHIFT           16
#define DPU_LPUS_TOP_RADIUS_MIN_TOP_RADIUS_MASK            0x003f0000 /* min_top_radius, RW, 6 bit */
#define DPU_LPUS_BOT_RADIUS             0x0058
#define DPU_LPUS_BOT_RADIUS_MAX_BOT_RADIUS_SHIFT           0
#define DPU_LPUS_BOT_RADIUS_MAX_BOT_RADIUS_MASK            0x000000ff /* max_bot_radius, RW, 8 bit */
#define DPU_LPUS_BOT_RADIUS_MID_BOT_RADIUS_SHIFT           8
#define DPU_LPUS_BOT_RADIUS_MID_BOT_RADIUS_MASK            0x00007f00 /* mid_bot_radius, RW, 7 bit */
#define DPU_LPUS_BOT_RADIUS_MIN_BOT_RADIUS_SHIFT           16
#define DPU_LPUS_BOT_RADIUS_MIN_BOT_RADIUS_MASK            0x003f0000 /* min_bot_radius, RW, 6 bit */
#define DPU_LPUS_CNT_PARA               0x005c
#define DPU_LPUS_CNT_PARA_OUTER_TOP_CNT_SHIFT              0
#define DPU_LPUS_CNT_PARA_OUTER_TOP_CNT_MASK               0x0000007f /* outer_top_cnt, RW, 7 bit */
#define DPU_LPUS_CNT_PARA_MID_TOP_CNT_SHIFT                7
#define DPU_LPUS_CNT_PARA_MID_TOP_CNT_MASK                 0x00003f80 /* mid_top_cnt, RW, 7 bit */
#define DPU_LPUS_CNT_PARA_MID_CNT_SHIFT                    14
#define DPU_LPUS_CNT_PARA_MID_CNT_MASK                     0x001fc000 /* mid_cnt, RW, 7 bit */
#define DPU_LPUS_CNT_PARA_INNER_CNT_SHIFT                  21
#define DPU_LPUS_CNT_PARA_INNER_CNT_MASK                   0x3fe00000 /* inner_cnt, RW, 9 bit */
#define DPU_LPUS_LINE_CNT_PARA          0x0060
#define DPU_LPUS_LINE_CNT_PARA_OUTER_TOP_LINE_CNT_SHIFT    0
#define DPU_LPUS_LINE_CNT_PARA_OUTER_TOP_LINE_CNT_MASK     0x0000001f /* outer_top_line_cnt, RW, 5 bit */
#define DPU_LPUS_LINE_CNT_PARA_OUTER_MID_LINE_CNT_SHIFT    5
#define DPU_LPUS_LINE_CNT_PARA_OUTER_MID_LINE_CNT_MASK     0x000003e0 /* outer_mid_line_cnt, RW, 5 bit */
#define DPU_LPUS_LINE_CNT_PARA_MID_TOP_LINE_CNT_SHIFT      10
#define DPU_LPUS_LINE_CNT_PARA_MID_TOP_LINE_CNT_MASK       0x00007c00 /* mid_top_line_cnt, RW, 5 bit */
#define DPU_LPUS_LINE_CNT_PARA_MID_MID_LINE_CNT_SHIFT      15
#define DPU_LPUS_LINE_CNT_PARA_MID_MID_LINE_CNT_MASK       0x000f8000 /* mid_mid_line_cnt, RW, 5 bit */
#define DPU_LPUS_LINE_CNT_PARA_INNER_LINE_CNT_SHIFT        20
#define DPU_LPUS_LINE_CNT_PARA_INNER_LINE_CNT_MASK         0x01f00000 /* inner_line_cnt, RW, 5 bit */
#define DPU_LPUS_RED_CNT_1_L            0x0464
#define DPU_LPUS_RED_CNT_1_H            0x0468
#define DPU_LPUS_RED_CNT_1_H_RED_CNT_1_H_SHIFT             0
#define DPU_LPUS_RED_CNT_1_H_RED_CNT_1_H_MASK              0x001fffff /* red_cnt_1_h, RO, 21 bit */
#define DPU_LPUS_RED_CNT_2_L            0x046c
#define DPU_LPUS_RED_CNT_2_H            0x0470
#define DPU_LPUS_RED_CNT_2_H_RED_CNT_2_H_SHIFT             0
#define DPU_LPUS_RED_CNT_2_H_RED_CNT_2_H_MASK              0x001fffff /* red_cnt_2_h, RO, 21 bit */
#define DPU_LPUS_RED_CNT_3_L            0x0474
#define DPU_LPUS_RED_CNT_3_H            0x0478
#define DPU_LPUS_RED_CNT_3_H_RED_CNT_3_H_SHIFT             0
#define DPU_LPUS_RED_CNT_3_H_RED_CNT_3_H_MASK              0x001fffff /* red_cnt_3_h, RO, 21 bit */
#define DPU_LPUS_RED_CNT_4_L            0x047c
#define DPU_LPUS_RED_CNT_4_H            0x0480
#define DPU_LPUS_RED_CNT_4_H_RED_CNT_4_H_SHIFT             0
#define DPU_LPUS_RED_CNT_4_H_RED_CNT_4_H_MASK              0x001fffff /* red_cnt_4_h, RO, 21 bit */
#define DPU_LPUS_GREEN_CNT_1_L          0x0484
#define DPU_LPUS_GREEN_CNT_1_H          0x0488
#define DPU_LPUS_GREEN_CNT_1_H_GREEN_CNT_1_H_SHIFT         0
#define DPU_LPUS_GREEN_CNT_1_H_GREEN_CNT_1_H_MASK          0x001fffff /* green_cnt_1_h, RO, 21 bit */
#define DPU_LPUS_GREEN_CNT_2_L          0x048c
#define DPU_LPUS_GREEN_CNT_2_H          0x0490
#define DPU_LPUS_GREEN_CNT_2_H_GREEN_CNT_2_H_SHIFT         0
#define DPU_LPUS_GREEN_CNT_2_H_GREEN_CNT_2_H_MASK          0x001fffff /* green_cnt_2_h, RO, 21 bit */
#define DPU_LPUS_GREEN_CNT_3_L          0x0494
#define DPU_LPUS_GREEN_CNT_3_H          0x0498
#define DPU_LPUS_GREEN_CNT_3_H_GREEN_CNT_3_H_SHIFT         0
#define DPU_LPUS_GREEN_CNT_3_H_GREEN_CNT_3_H_MASK          0x001fffff /* green_cnt_3_h, RO, 21 bit */
#define DPU_LPUS_GREEN_CNT_4_L          0x049c
#define DPU_LPUS_GREEN_CNT_4_H          0x04a0
#define DPU_LPUS_GREEN_CNT_4_H_GREEN_CNT_4_H_SHIFT         0
#define DPU_LPUS_GREEN_CNT_4_H_GREEN_CNT_4_H_MASK          0x001fffff /* green_cnt_4_h, RO, 21 bit */
#define DPU_LPUS_BLUE_CNT_1_L           0x04a4
#define DPU_LPUS_BLUE_CNT_1_H           0x04a8
#define DPU_LPUS_BLUE_CNT_1_H_BLUE_CNT_1_H_SHIFT           0
#define DPU_LPUS_BLUE_CNT_1_H_BLUE_CNT_1_H_MASK            0x001fffff /* blue_cnt_1_h, RO, 21 bit */
#define DPU_LPUS_BLUE_CNT_2_L           0x04ac
#define DPU_LPUS_BLUE_CNT_2_H           0x04b0
#define DPU_LPUS_BLUE_CNT_2_H_BLUE_CNT_2_H_SHIFT           0
#define DPU_LPUS_BLUE_CNT_2_H_BLUE_CNT_2_H_MASK            0x001fffff /* blue_cnt_2_h, RO, 21 bit */
#define DPU_LPUS_BLUE_CNT_3_L           0x04b4
#define DPU_LPUS_BLUE_CNT_3_H           0x04b8
#define DPU_LPUS_BLUE_CNT_3_H_BLUE_CNT_3_H_SHIFT           0
#define DPU_LPUS_BLUE_CNT_3_H_BLUE_CNT_3_H_MASK            0x001fffff /* blue_cnt_3_h, RO, 21 bit */
#define DPU_LPUS_BLUE_CNT_4_L           0x04bc
#define DPU_LPUS_BLUE_CNT_4_H           0x04c0
#define DPU_LPUS_BLUE_CNT_4_H_BLUE_CNT_4_H_SHIFT           0
#define DPU_LPUS_BLUE_CNT_4_H_BLUE_CNT_4_H_MASK            0x001fffff /* blue_cnt_4_h, RO, 21 bit */
#define DPU_LPUS_PARA_CNT               0x04c4
#define DPU_LPUS_PARA_CNT_OUTER_PARA_CNT_SHIFT             0
#define DPU_LPUS_PARA_CNT_OUTER_PARA_CNT_MASK              0x000001ff /* outer_para_cnt, RW, 9 bit */
#define DPU_LPUS_PARA_CNT_MID_PARA_CNT_SHIFT               9
#define DPU_LPUS_PARA_CNT_MID_PARA_CNT_MASK                0x0003fe00 /* mid_para_cnt, RW, 9 bit */
#define DPU_LPUS_CFG_DONE_SRAM          0x04c8
#define DPU_LPUS_CFG_DONE_SRAM_CFG_DONE_SRAM_SHIFT         0
#define DPU_LPUS_CFG_DONE_SRAM_CFG_DONE_SRAM_MASK          0x00000001 /* cfg_done_sram, RWHS, 1 bit */


/* part 'POW_LUT' declare --> */
#define POW_LUT_BASE_0    0x64
#define POW_LUT_BASE_1    0x68
#define POW_LUT_BASE_2    0x6c
#define POW_LUT_BASE_3    0x70
#define POW_LUT_BASE_4    0x74
#define POW_LUT_BASE_5    0x78
#define POW_LUT_BASE_6    0x7c
#define POW_LUT_BASE_7    0x80
#define POW_LUT_BASE_8    0x84
#define POW_LUT_BASE_9    0x88
#define POW_LUT_BASE_10   0x8c
#define POW_LUT_BASE_11   0x90
#define POW_LUT_BASE_12   0x94
#define POW_LUT_BASE_13   0x98
#define POW_LUT_BASE_14   0x9c
#define POW_LUT_BASE_15   0xa0
#define POW_LUT_BASE_16   0xa4
#define POW_LUT_BASE_17   0xa8
#define POW_LUT_BASE_18   0xac
#define POW_LUT_BASE_19   0xb0
#define POW_LUT_BASE_20   0xb4
#define POW_LUT_BASE_21   0xb8
#define POW_LUT_BASE_22   0xbc
#define POW_LUT_BASE_23   0xc0
#define POW_LUT_BASE_24   0xc4
#define POW_LUT_BASE_25   0xc8
#define POW_LUT_BASE_26   0xcc
#define POW_LUT_BASE_27   0xd0
#define POW_LUT_BASE_28   0xd4
#define POW_LUT_BASE_29   0xd8
#define POW_LUT_BASE_30   0xdc
#define POW_LUT_BASE_31   0xe0
#define POW_LUT_BASE_32   0xe4
#define POW_LUT_BASE_33   0xe8
#define POW_LUT_BASE_34   0xec
#define POW_LUT_BASE_35   0xf0
#define POW_LUT_BASE_36   0xf4
#define POW_LUT_BASE_37   0xf8
#define POW_LUT_BASE_38   0xfc
#define POW_LUT_BASE_39   0x100
#define POW_LUT_BASE_40   0x104
#define POW_LUT_BASE_41   0x108
#define POW_LUT_BASE_42   0x10c
#define POW_LUT_BASE_43   0x110
#define POW_LUT_BASE_44   0x114
#define POW_LUT_BASE_45   0x118
#define POW_LUT_BASE_46   0x11c
#define POW_LUT_BASE_47   0x120
#define POW_LUT_BASE_48   0x124
#define POW_LUT_BASE_49   0x128
#define POW_LUT_BASE_50   0x12c
#define POW_LUT_BASE_51   0x130
#define POW_LUT_BASE_52   0x134
#define POW_LUT_BASE_53   0x138
#define POW_LUT_BASE_54   0x13c
#define POW_LUT_BASE_55   0x140
#define POW_LUT_BASE_56   0x144
#define POW_LUT_BASE_57   0x148
#define POW_LUT_BASE_58   0x14c
#define POW_LUT_BASE_59   0x150
#define POW_LUT_BASE_60   0x154
#define POW_LUT_BASE_61   0x158
#define POW_LUT_BASE_62   0x15c
#define POW_LUT_BASE_63   0x160
#define POW_LUT_BASE_64   0x164
#define POW_LUT_BASE_65   0x168
#define POW_LUT_BASE_66   0x16c
#define POW_LUT_BASE_67   0x170
#define POW_LUT_BASE_68   0x174
#define POW_LUT_BASE_69   0x178
#define POW_LUT_BASE_70   0x17c
#define POW_LUT_BASE_71   0x180
#define POW_LUT_BASE_72   0x184
#define POW_LUT_BASE_73   0x188
#define POW_LUT_BASE_74   0x18c
#define POW_LUT_BASE_75   0x190
#define POW_LUT_BASE_76   0x194
#define POW_LUT_BASE_77   0x198
#define POW_LUT_BASE_78   0x19c
#define POW_LUT_BASE_79   0x1a0
#define POW_LUT_BASE_80   0x1a4
#define POW_LUT_BASE_81   0x1a8
#define POW_LUT_BASE_82   0x1ac
#define POW_LUT_BASE_83   0x1b0
#define POW_LUT_BASE_84   0x1b4
#define POW_LUT_BASE_85   0x1b8
#define POW_LUT_BASE_86   0x1bc
#define POW_LUT_BASE_87   0x1c0
#define POW_LUT_BASE_88   0x1c4
#define POW_LUT_BASE_89   0x1c8
#define POW_LUT_BASE_90   0x1cc
#define POW_LUT_BASE_91   0x1d0
#define POW_LUT_BASE_92   0x1d4
#define POW_LUT_BASE_93   0x1d8
#define POW_LUT_BASE_94   0x1dc
#define POW_LUT_BASE_95   0x1e0
#define POW_LUT_BASE_96   0x1e4
#define POW_LUT_BASE_97   0x1e8
#define POW_LUT_BASE_98   0x1ec
#define POW_LUT_BASE_99   0x1f0
#define POW_LUT_BASE_100  0x1f4
#define POW_LUT_BASE_101  0x1f8
#define POW_LUT_BASE_102  0x1fc
#define POW_LUT_BASE_103  0x200
#define POW_LUT_BASE_104  0x204
#define POW_LUT_BASE_105  0x208
#define POW_LUT_BASE_106  0x20c
#define POW_LUT_BASE_107  0x210
#define POW_LUT_BASE_108  0x214
#define POW_LUT_BASE_109  0x218
#define POW_LUT_BASE_110  0x21c
#define POW_LUT_BASE_111  0x220
#define POW_LUT_BASE_112  0x224
#define POW_LUT_BASE_113  0x228
#define POW_LUT_BASE_114  0x22c
#define POW_LUT_BASE_115  0x230
#define POW_LUT_BASE_116  0x234
#define POW_LUT_BASE_117  0x238
#define POW_LUT_BASE_118  0x23c
#define POW_LUT_BASE_119  0x240
#define POW_LUT_BASE_120  0x244
#define POW_LUT_BASE_121  0x248
#define POW_LUT_BASE_122  0x24c
#define POW_LUT_BASE_123  0x250
#define POW_LUT_BASE_124  0x254
#define POW_LUT_BASE_125  0x258
#define POW_LUT_BASE_126  0x25c
#define POW_LUT_BASE_127  0x260
#define POW_LUT_BASE_128  0x264
#define POW_LUT_BASE_129  0x268
#define POW_LUT_BASE_130  0x26c
#define POW_LUT_BASE_131  0x270
#define POW_LUT_BASE_132  0x274
#define POW_LUT_BASE_133  0x278
#define POW_LUT_BASE_134  0x27c
#define POW_LUT_BASE_135  0x280
#define POW_LUT_BASE_136  0x284
#define POW_LUT_BASE_137  0x288
#define POW_LUT_BASE_138  0x28c
#define POW_LUT_BASE_139  0x290
#define POW_LUT_BASE_140  0x294
#define POW_LUT_BASE_141  0x298
#define POW_LUT_BASE_142  0x29c
#define POW_LUT_BASE_143  0x2a0
#define POW_LUT_BASE_144  0x2a4
#define POW_LUT_BASE_145  0x2a8
#define POW_LUT_BASE_146  0x2ac
#define POW_LUT_BASE_147  0x2b0
#define POW_LUT_BASE_148  0x2b4
#define POW_LUT_BASE_149  0x2b8
#define POW_LUT_BASE_150  0x2bc
#define POW_LUT_BASE_151  0x2c0
#define POW_LUT_BASE_152  0x2c4
#define POW_LUT_BASE_153  0x2c8
#define POW_LUT_BASE_154  0x2cc
#define POW_LUT_BASE_155  0x2d0
#define POW_LUT_BASE_156  0x2d4
#define POW_LUT_BASE_157  0x2d8
#define POW_LUT_BASE_158  0x2dc
#define POW_LUT_BASE_159  0x2e0
#define POW_LUT_BASE_160  0x2e4
#define POW_LUT_BASE_161  0x2e8
#define POW_LUT_BASE_162  0x2ec
#define POW_LUT_BASE_163  0x2f0
#define POW_LUT_BASE_164  0x2f4
#define POW_LUT_BASE_165  0x2f8
#define POW_LUT_BASE_166  0x2fc
#define POW_LUT_BASE_167  0x300
#define POW_LUT_BASE_168  0x304
#define POW_LUT_BASE_169  0x308
#define POW_LUT_BASE_170  0x30c
#define POW_LUT_BASE_171  0x310
#define POW_LUT_BASE_172  0x314
#define POW_LUT_BASE_173  0x318
#define POW_LUT_BASE_174  0x31c
#define POW_LUT_BASE_175  0x320
#define POW_LUT_BASE_176  0x324
#define POW_LUT_BASE_177  0x328
#define POW_LUT_BASE_178  0x32c
#define POW_LUT_BASE_179  0x330
#define POW_LUT_BASE_180  0x334
#define POW_LUT_BASE_181  0x338
#define POW_LUT_BASE_182  0x33c
#define POW_LUT_BASE_183  0x340
#define POW_LUT_BASE_184  0x344
#define POW_LUT_BASE_185  0x348
#define POW_LUT_BASE_186  0x34c
#define POW_LUT_BASE_187  0x350
#define POW_LUT_BASE_188  0x354
#define POW_LUT_BASE_189  0x358
#define POW_LUT_BASE_190  0x35c
#define POW_LUT_BASE_191  0x360
#define POW_LUT_BASE_192  0x364
#define POW_LUT_BASE_193  0x368
#define POW_LUT_BASE_194  0x36c
#define POW_LUT_BASE_195  0x370
#define POW_LUT_BASE_196  0x374
#define POW_LUT_BASE_197  0x378
#define POW_LUT_BASE_198  0x37c
#define POW_LUT_BASE_199  0x380
#define POW_LUT_BASE_200  0x384
#define POW_LUT_BASE_201  0x388
#define POW_LUT_BASE_202  0x38c
#define POW_LUT_BASE_203  0x390
#define POW_LUT_BASE_204  0x394
#define POW_LUT_BASE_205  0x398
#define POW_LUT_BASE_206  0x39c
#define POW_LUT_BASE_207  0x3a0
#define POW_LUT_BASE_208  0x3a4
#define POW_LUT_BASE_209  0x3a8
#define POW_LUT_BASE_210  0x3ac
#define POW_LUT_BASE_211  0x3b0
#define POW_LUT_BASE_212  0x3b4
#define POW_LUT_BASE_213  0x3b8
#define POW_LUT_BASE_214  0x3bc
#define POW_LUT_BASE_215  0x3c0
#define POW_LUT_BASE_216  0x3c4
#define POW_LUT_BASE_217  0x3c8
#define POW_LUT_BASE_218  0x3cc
#define POW_LUT_BASE_219  0x3d0
#define POW_LUT_BASE_220  0x3d4
#define POW_LUT_BASE_221  0x3d8
#define POW_LUT_BASE_222  0x3dc
#define POW_LUT_BASE_223  0x3e0
#define POW_LUT_BASE_224  0x3e4
#define POW_LUT_BASE_225  0x3e8
#define POW_LUT_BASE_226  0x3ec
#define POW_LUT_BASE_227  0x3f0
#define POW_LUT_BASE_228  0x3f4
#define POW_LUT_BASE_229  0x3f8
#define POW_LUT_BASE_230  0x3fc
#define POW_LUT_BASE_231  0x400
#define POW_LUT_BASE_232  0x404
#define POW_LUT_BASE_233  0x408
#define POW_LUT_BASE_234  0x40c
#define POW_LUT_BASE_235  0x410
#define POW_LUT_BASE_236  0x414
#define POW_LUT_BASE_237  0x418
#define POW_LUT_BASE_238  0x41c
#define POW_LUT_BASE_239  0x420
#define POW_LUT_BASE_240  0x424
#define POW_LUT_BASE_241  0x428
#define POW_LUT_BASE_242  0x42c
#define POW_LUT_BASE_243  0x430
#define POW_LUT_BASE_244  0x434
#define POW_LUT_BASE_245  0x438
#define POW_LUT_BASE_246  0x43c
#define POW_LUT_BASE_247  0x440
#define POW_LUT_BASE_248  0x444
#define POW_LUT_BASE_249  0x448
#define POW_LUT_BASE_250  0x44c
#define POW_LUT_BASE_251  0x450
#define POW_LUT_BASE_252  0x454
#define POW_LUT_BASE_253  0x458
#define POW_LUT_BASE_254  0x45c
#define POW_LUT_BASE_255  0x460
/* part 'POW_LUT' defines */
#define DPU_LPUS_POW_LUT_68(base)          base + 0x00
#define DPU_LPUS_POW_LUT_68_POW_LUT_68_SHIFT 0
#define DPU_LPUS_POW_LUT_68_POW_LUT_68_MASK  0x000fffff /* pow_lut_68, RW, 20 bit */
/* <--- part 'POW_LUT' declare */


/**
  * @union       dpu_lpus_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_lpus_reg_default_ns_t;
/**
  * @union       dpu_lpus_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_lpus_reg_default_se_t;
/**
  * @union       dpu_lpus_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, 1：电平，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, 1：每一帧reload一次非安全寄存器 */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, 0：读非安全的preload寄存器；\n1：读非安全的shadow寄存器 */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_lpus_reload_en_ns_t;
/**
  * @union       dpu_lpus_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, 1：电平，立即更新安全寄存器，debug使用 */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, 1:每一帧reload一次安全寄存器 */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, 0：读安全的preload寄存器；\n1：读安全的shadow寄存器 */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_lpus_reload_en_se_t;
/**
  * @union       dpu_lpus_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_lpus_force_pulse_t;
/**
  * @union       dpu_lpus_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_lpus_force_pulse_se_t;
/**
  * @union       dpu_lpus_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, 0：所有CS寄存器配置为非安全寄存器；\n1：所有CS寄存器配置为安全寄存器 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_lpus_secu_en_t;
/**
  * @union       dpu_lpus_en_t
  * @address     0x0040
  * @brief       lpus enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int enable     :  1; /* RW, reset: 0x0, lpus enable signal */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_lpus_en_t;
/**
  * @union       dpu_lpus_center_coor_t
  * @address     0x0044
  * @brief       lpus center coordinate
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int x_center   : 13; /* RW, reset: 0x02bc, lpus x center coordinate */
        unsigned int y_center   : 13; /* RW, reset: 0x014e, lpus y center coordinate */
        unsigned int reserved_0 :  6; /* NA, reserved */
    } reg;
} dpu_lpus_center_coor_t;
/**
  * @union       dpu_lpus_max_len_t
  * @address     0x0048
  * @brief       lpus max len
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int max_len    :  6; /* RW, reset: 0x1e, lpus outer param change step */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} dpu_lpus_max_len_t;
/**
  * @union       dpu_lpus_lft_radius_t
  * @address     0x004c
  * @brief       lpus left radius
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int max_lft_radius :  8; /* RW, reset: 0x78, lpus outer region left radius */
        unsigned int mid_lft_radius :  7; /* RW, reset: 0x3c, lpus middle region left radius */
        unsigned int reserved_0     :  1; /* NA, Reserved */
        unsigned int min_lft_radius :  6; /* RW, reset: 0x1e, lpus inner region left radius */
        unsigned int reserved_1     : 10; /* NA, reserved */
    } reg;
} dpu_lpus_lft_radius_t;
/**
  * @union       dpu_lpus_rgt_radius_t
  * @address     0x0050
  * @brief       lpus right radius
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int max_rgt_radius :  8; /* RW, reset: 0x78, lpus outer region right radius */
        unsigned int mid_rgt_radius :  7; /* RW, reset: 0x3c, lpus middle region right radius */
        unsigned int reserved_0     :  1; /* NA, Reserved */
        unsigned int min_rgt_radius :  6; /* RW, reset: 0x1e, lpus inner region right radius */
        unsigned int reserved_1     : 10; /* NA, reserved */
    } reg;
} dpu_lpus_rgt_radius_t;
/**
  * @union       dpu_lpus_top_radius_t
  * @address     0x0054
  * @brief       lpus top radius
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int max_top_radius :  8; /* RW, reset: 0x78, lpus outer region top radius */
        unsigned int mid_top_radius :  7; /* RW, reset: 0x3c, lpus middle region top radius */
        unsigned int reserved_0     :  1; /* NA, Reserved */
        unsigned int min_top_radius :  6; /* RW, reset: 0x1e, lpus inner region top radius */
        unsigned int reserved_1     : 10; /* NA, reserved */
    } reg;
} dpu_lpus_top_radius_t;
/**
  * @union       dpu_lpus_bot_radius_t
  * @address     0x0058
  * @brief       lpus bottom radius
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int max_bot_radius :  8; /* RW, reset: 0x78, lpus outer region bottom radius */
        unsigned int mid_bot_radius :  7; /* RW, reset: 0x3c, lpus middle region bottom radius */
        unsigned int reserved_0     :  1; /* NA, Reserved */
        unsigned int min_bot_radius :  6; /* RW, reset: 0x1e, lpus inner region bottom radius */
        unsigned int reserved_1     : 10; /* NA, reserved */
    } reg;
} dpu_lpus_bot_radius_t;
/**
  * @union       dpu_lpus_cnt_para_t
  * @address     0x005c
  * @brief       lpus parameter count
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int outer_top_cnt :  7; /* RW, reset: 0x00, the number of squares in outer top region(max_len) */
        unsigned int mid_top_cnt   :  7; /* RW, reset: 0x00, the number of squares in middle top region(mid_len) */
        unsigned int mid_cnt       :  7; /* RW, reset: 0x00, the number of squares in middle region(max_len) */
        unsigned int inner_cnt     :  9; /* RW, reset: 0x000, the number of squares in inner region(min_len) */
        unsigned int reserved_0    :  2; /* NA, reserved */
    } reg;
} dpu_lpus_cnt_para_t;
/**
  * @union       dpu_lpus_line_cnt_para_t
  * @address     0x0060
  * @brief       lpus parameter row count
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int outer_top_line_cnt :  5; /* RW, reset: 0x00, the number of squares in each outer top row(max_len) */
        unsigned int outer_mid_line_cnt :  5; /* RW, reset: 0x00, the number of squares in each outer middle row(max_len) */
        unsigned int mid_top_line_cnt   :  5; /* RW, reset: 0x00, the number of squares in each middle top row(mid_len) */
        unsigned int mid_mid_line_cnt   :  5; /* RW, reset: 0x00, the number of squares in each middle middle row(mid_len) */
        unsigned int inner_line_cnt     :  5; /* RW, reset: 0x00, the number of squares in each inner row(min_len) */
        unsigned int reserved_0         :  7; /* NA, reserved */
    } reg;
} dpu_lpus_line_cnt_para_t;
/**
  * @union       dpu_lpus_red_cnt_1_l_t
  * @address     0x0464
  * @brief       lpus red_ch1 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int red_cnt_1_l : 32; /* RO, reset: 0x00000000, red_cnt[0][31:0]\nred_cnt, grn_cnt, and blu_cnt are the results of the calculation of the light compensation value, which is passed to the regbank and passed to the software through Lbus */
    } reg;
} dpu_lpus_red_cnt_1_l_t;
/**
  * @union       dpu_lpus_red_cnt_1_h_t
  * @address     0x0468
  * @brief       lpus red_ch1 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int red_cnt_1_h : 21; /* RO, reset: 0x000000, red_cnt[0][52:32] */
        unsigned int reserved_0  : 11; /* NA, reserved */
    } reg;
} dpu_lpus_red_cnt_1_h_t;
/**
  * @union       dpu_lpus_red_cnt_2_l_t
  * @address     0x046c
  * @brief       lpus red_ch2 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int red_cnt_2_l : 32; /* RO, reset: 0x00000000, red_cnt[1][31:0] */
    } reg;
} dpu_lpus_red_cnt_2_l_t;
/**
  * @union       dpu_lpus_red_cnt_2_h_t
  * @address     0x0470
  * @brief       lpus red_ch2 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int red_cnt_2_h : 21; /* RO, reset: 0x000000, red_cnt[1][52:32] */
        unsigned int reserved_0  : 11; /* NA, reserved */
    } reg;
} dpu_lpus_red_cnt_2_h_t;
/**
  * @union       dpu_lpus_red_cnt_3_l_t
  * @address     0x0474
  * @brief       lpus red_ch3 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int red_cnt_3_l : 32; /* RO, reset: 0x00000000, red_cnt[2][31:0] */
    } reg;
} dpu_lpus_red_cnt_3_l_t;
/**
  * @union       dpu_lpus_red_cnt_3_h_t
  * @address     0x0478
  * @brief       lpus red_ch3 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int red_cnt_3_h : 21; /* RO, reset: 0x000000, red_cnt[2][52:32] */
        unsigned int reserved_0  : 11; /* NA, reserved */
    } reg;
} dpu_lpus_red_cnt_3_h_t;
/**
  * @union       dpu_lpus_red_cnt_4_l_t
  * @address     0x047c
  * @brief       lpus red_ch4 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int red_cnt_4_l : 32; /* RO, reset: 0x00000000, red_cnt[3][31:0] */
    } reg;
} dpu_lpus_red_cnt_4_l_t;
/**
  * @union       dpu_lpus_red_cnt_4_h_t
  * @address     0x0480
  * @brief       lpus red_ch4 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int red_cnt_4_h : 21; /* RO, reset: 0x000000, red_cnt[3][52:32] */
        unsigned int reserved_0  : 11; /* NA, reserved */
    } reg;
} dpu_lpus_red_cnt_4_h_t;
/**
  * @union       dpu_lpus_green_cnt_1_l_t
  * @address     0x0484
  * @brief       lpus green_ch1 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int green_cnt_1_l : 32; /* RO, reset: 0x00000000, grn_cnt[0][31:0] */
    } reg;
} dpu_lpus_green_cnt_1_l_t;
/**
  * @union       dpu_lpus_green_cnt_1_h_t
  * @address     0x0488
  * @brief       lpus green_ch1 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int green_cnt_1_h : 21; /* RO, reset: 0x000000, grn_cnt[0][52:32] */
        unsigned int reserved_0    : 11; /* NA, reserved */
    } reg;
} dpu_lpus_green_cnt_1_h_t;
/**
  * @union       dpu_lpus_green_cnt_2_l_t
  * @address     0x048c
  * @brief       lpus green_ch2 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int green_cnt_2_l : 32; /* RO, reset: 0x00000000, grn_cnt[1][31:0] */
    } reg;
} dpu_lpus_green_cnt_2_l_t;
/**
  * @union       dpu_lpus_green_cnt_2_h_t
  * @address     0x0490
  * @brief       lpus green_ch2 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int green_cnt_2_h : 21; /* RO, reset: 0x000000, grn_cnt[1][52:32] */
        unsigned int reserved_0    : 11; /* NA, reserved */
    } reg;
} dpu_lpus_green_cnt_2_h_t;
/**
  * @union       dpu_lpus_green_cnt_3_l_t
  * @address     0x0494
  * @brief       lpus green_ch3 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int green_cnt_3_l : 32; /* RO, reset: 0x00000000, grn_cnt[2][31:0] */
    } reg;
} dpu_lpus_green_cnt_3_l_t;
/**
  * @union       dpu_lpus_green_cnt_3_h_t
  * @address     0x0498
  * @brief       lpus green_ch3 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int green_cnt_3_h : 21; /* RO, reset: 0x000000, grn_cnt[2][52:32] */
        unsigned int reserved_0    : 11; /* NA, reserved */
    } reg;
} dpu_lpus_green_cnt_3_h_t;
/**
  * @union       dpu_lpus_green_cnt_4_l_t
  * @address     0x049c
  * @brief       lpus green_ch4 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int green_cnt_4_l : 32; /* RO, reset: 0x00000000, grn_cnt[3][31:0] */
    } reg;
} dpu_lpus_green_cnt_4_l_t;
/**
  * @union       dpu_lpus_green_cnt_4_h_t
  * @address     0x04a0
  * @brief       lpus green_ch4 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int green_cnt_4_h : 21; /* RO, reset: 0x000000, grn_cnt[3][52:32] */
        unsigned int reserved_0    : 11; /* NA, reserved */
    } reg;
} dpu_lpus_green_cnt_4_h_t;
/**
  * @union       dpu_lpus_blue_cnt_1_l_t
  * @address     0x04a4
  * @brief       lpus blue_ch1 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blue_cnt_1_l : 32; /* RO, reset: 0x00000000, blu_cnt[0][31:0] */
    } reg;
} dpu_lpus_blue_cnt_1_l_t;
/**
  * @union       dpu_lpus_blue_cnt_1_h_t
  * @address     0x04a8
  * @brief       lpus blue_ch1 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blue_cnt_1_h : 21; /* RO, reset: 0x000000, blu_cnt[0][52:32] */
        unsigned int reserved_0   : 11; /* NA, reserved */
    } reg;
} dpu_lpus_blue_cnt_1_h_t;
/**
  * @union       dpu_lpus_blue_cnt_2_l_t
  * @address     0x04ac
  * @brief       lpus blue_ch2 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blue_cnt_2_l : 32; /* RO, reset: 0x00000000, blu_cnt[1][31:0] */
    } reg;
} dpu_lpus_blue_cnt_2_l_t;
/**
  * @union       dpu_lpus_blue_cnt_2_h_t
  * @address     0x04b0
  * @brief       lpus blue_ch2 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blue_cnt_2_h : 21; /* RO, reset: 0x000000, blu_cnt[1][52:32] */
        unsigned int reserved_0   : 11; /* NA, reserved */
    } reg;
} dpu_lpus_blue_cnt_2_h_t;
/**
  * @union       dpu_lpus_blue_cnt_3_l_t
  * @address     0x04b4
  * @brief       lpus blue_ch3 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blue_cnt_3_l : 32; /* RO, reset: 0x00000000, blu_cnt[2][31:0] */
    } reg;
} dpu_lpus_blue_cnt_3_l_t;
/**
  * @union       dpu_lpus_blue_cnt_3_h_t
  * @address     0x04b8
  * @brief       lpus blue_ch3 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blue_cnt_3_h : 21; /* RO, reset: 0x000000, blu_cnt[2][52:32] */
        unsigned int reserved_0   : 11; /* NA, reserved */
    } reg;
} dpu_lpus_blue_cnt_3_h_t;
/**
  * @union       dpu_lpus_blue_cnt_4_l_t
  * @address     0x04bc
  * @brief       lpus blue_ch4 acc results1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blue_cnt_4_l : 32; /* RO, reset: 0x00000000, blu_cnt[3][31:0] */
    } reg;
} dpu_lpus_blue_cnt_4_l_t;
/**
  * @union       dpu_lpus_blue_cnt_4_h_t
  * @address     0x04c0
  * @brief       lpus blue_ch4 acc results2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int blue_cnt_4_h : 21; /* RO, reset: 0x000000, blu_cnt[3][52:32] */
        unsigned int reserved_0   : 11; /* NA, reserved */
    } reg;
} dpu_lpus_blue_cnt_4_h_t;
/**
  * @union       dpu_lpus_para_cnt_t
  * @address     0x04c4
  * @brief       lpus outer and middle para cnt
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int outer_para_cnt :  9; /* RW, reset: 0x000, the number of squares in middle region(mid_len) */
        unsigned int mid_para_cnt   :  9; /* RW, reset: 0x000, the number of squares in outer region(max_len) */
        unsigned int reserved_0     : 14; /* NA, reserved */
    } reg;
} dpu_lpus_para_cnt_t;
/**
  * @union       dpu_lpus_cfg_done_sram_t
  * @address     0x04c8
  * @brief       sram write has completed
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_done_sram :  1; /* RWHS, reset: 0x0, After the SRAM is written once, this signal needs to be pulled high once */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_lpus_cfg_done_sram_t;

/*part 'POW_LUT' start --> */
/**
  * @union       dpu_lpus_pow_lut_0_t
  * @address     0x0064
  * @brief       lpus pow lut in RegBank
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pow_lut_0  : 20; /* RW, reset: 0x00000, Power conversion LUT, used for RGB format conversion, specification is 20bits*256 */
        unsigned int reserved_0 : 12; /* NA, reserved */
    } reg;
} dpu_lpus_pow_lut_0_t;
/*<-- part 'POW_LUT' end*/

#endif /* __DPU_LPUS_REGIF_H__ */
