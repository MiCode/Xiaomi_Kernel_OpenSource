/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for aud_if
 *
 */

#ifndef __AUD_IF_REGIF_H__
#define __AUD_IF_REGIF_H__

#define AUD_IF_AUDIF_DAC_FORMAT_CFG                 0x0000
#define AUD_IF_AUDIF_DAC_FORMAT_CFG_DAC0_FORMAT_SHIFT                                 0
#define AUD_IF_AUDIF_DAC_FORMAT_CFG_DAC0_FORMAT_MASK                                  0x00000003
#define AUD_IF_AUDIF_DAC_FORMAT_CFG_DAC1_FORMAT_SHIFT                                 4
#define AUD_IF_AUDIF_DAC_FORMAT_CFG_DAC1_FORMAT_MASK                                  0x00000030
#define AUD_IF_AUDIF_DAC_FORMAT_CFG_AP_DAC_FORMAT_SHIFT                               8
#define AUD_IF_AUDIF_DAC_FORMAT_CFG_AP_DAC_FORMAT_MASK                                0x00000300
#define AUD_IF_AUDIF_FS_MODE_CFG                    0x0004
#define AUD_IF_AUDIF_FS_MODE_CFG_AUDIF_WORKING_FS_MODE_SHIFT                          0
#define AUD_IF_AUDIF_FS_MODE_CFG_AUDIF_WORKING_FS_MODE_MASK                           0x00000001
#define AUD_IF_AUDIF_DAC_SRC_CFG                    0x0008
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC0_SRC_SW_SHIFT                                    0
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC0_SRC_SW_MASK                                     0x00000001
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC0_SRC_MODE_SHIFT                                  4
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC0_SRC_MODE_MASK                                   0x000000f0
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC1_SRC_SW_SHIFT                                    8
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC1_SRC_SW_MASK                                     0x00000100
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC1_SRC_MODE_SHIFT                                  12
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC1_SRC_MODE_MASK                                   0x0000f000
#define AUD_IF_AUDIF_DAC_SRC_CFG_AP_DAC_SRC_SW_SHIFT                                  16
#define AUD_IF_AUDIF_DAC_SRC_CFG_AP_DAC_SRC_SW_MASK                                   0x00010000
#define AUD_IF_AUDIF_DAC_SRC_CFG_AP_DAC_SRC_MODE_SHIFT                                20
#define AUD_IF_AUDIF_DAC_SRC_CFG_AP_DAC_SRC_MODE_MASK                                 0x00f00000
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC1_BT_SRC_SW_SHIFT                                 24
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC1_BT_SRC_SW_MASK                                  0x01000000
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC1_BT_SRC_MODE_SHIFT                               28
#define AUD_IF_AUDIF_DAC_SRC_CFG_DAC1_BT_SRC_MODE_MASK                                0x30000000
#define AUD_IF_AUDIF_DAC0_DG0_CFG                   0x000c
#define AUD_IF_AUDIF_DAC0_DG0_CFG_DAC0_DG_EN_SHIFT                                    0
#define AUD_IF_AUDIF_DAC0_DG0_CFG_DAC0_DG_EN_MASK                                     0x00000001
#define AUD_IF_AUDIF_DAC0_DG0_CFG_DAC0_DG_L_SHIFT                                     16
#define AUD_IF_AUDIF_DAC0_DG0_CFG_DAC0_DG_L_MASK                                      0x00ff0000
#define AUD_IF_AUDIF_DAC0_DG0_CFG_DAC0_DG_R_SHIFT                                     24
#define AUD_IF_AUDIF_DAC0_DG0_CFG_DAC0_DG_R_MASK                                      0xff000000
#define AUD_IF_AUDIF_DAC1_DG0_CFG                   0x0010
#define AUD_IF_AUDIF_DAC1_DG0_CFG_DAC1_DG_EN_SHIFT                                    0
#define AUD_IF_AUDIF_DAC1_DG0_CFG_DAC1_DG_EN_MASK                                     0x00000001
#define AUD_IF_AUDIF_DAC1_DG0_CFG_DAC1_DG_L_SHIFT                                     16
#define AUD_IF_AUDIF_DAC1_DG0_CFG_DAC1_DG_L_MASK                                      0x00ff0000
#define AUD_IF_AUDIF_DAC1_DG0_CFG_DAC1_DG_R_SHIFT                                     24
#define AUD_IF_AUDIF_DAC1_DG0_CFG_DAC1_DG_R_MASK                                      0xff000000
#define AUD_IF_AUDIF_DAC_DG0_STP                    0x0014
#define AUD_IF_AUDIF_DAC_DG0_STP_DAC_DG_STP_SHIFT                                     0
#define AUD_IF_AUDIF_DAC_DG0_STP_DAC_DG_STP_MASK                                      0x000001ff
#define AUD_IF_AUDIF_AP_DG_CFG                      0x0018
#define AUD_IF_AUDIF_AP_DG_CFG_DAC_AP_DG_EN_SHIFT                                     0
#define AUD_IF_AUDIF_AP_DG_CFG_DAC_AP_DG_EN_MASK                                      0x00000001
#define AUD_IF_AUDIF_AP_DG_CFG_DAC_AP_DG_L_SHIFT                                      16
#define AUD_IF_AUDIF_AP_DG_CFG_DAC_AP_DG_L_MASK                                       0x00ff0000
#define AUD_IF_AUDIF_AP_DG_CFG_DAC_AP_DG_R_SHIFT                                      24
#define AUD_IF_AUDIF_AP_DG_CFG_DAC_AP_DG_R_MASK                                       0xff000000
#define AUD_IF_AUDIF_AP_DG_STP                      0x001c
#define AUD_IF_AUDIF_AP_DG_STP_DAC_AP_DG_STP_SHIFT                                    0
#define AUD_IF_AUDIF_AP_DG_STP_DAC_AP_DG_STP_MASK                                     0x000001ff
#define AUD_IF_AUDIF_DAC_MIX0_CFG                   0x0020
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC0_MIXER0_SW_SHIFT                                0
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC0_MIXER0_SW_MASK                                 0x00000001
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC0_MIXER0_SEL_L_SHIFT                             4
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC0_MIXER0_SEL_L_MASK                              0x00000030
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC0_MIXER0_SEL_R_SHIFT                             8
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC0_MIXER0_SEL_R_MASK                              0x00000300
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC1_MIXER0_SW_SHIFT                                16
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC1_MIXER0_SW_MASK                                 0x00010000
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC1_MIXER0_SEL_L_SHIFT                             20
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC1_MIXER0_SEL_L_MASK                              0x00300000
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC1_MIXER0_SEL_R_SHIFT                             24
#define AUD_IF_AUDIF_DAC_MIX0_CFG_DAC1_MIXER0_SEL_R_MASK                              0x03000000
#define AUD_IF_AUDIF_DAC_MIX2_CFG                   0x0024
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC0_MIXER2_SW_SHIFT                                0
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC0_MIXER2_SW_MASK                                 0x00000001
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC0_MIXER2_SEL_L_SHIFT                             4
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC0_MIXER2_SEL_L_MASK                              0x00000030
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC0_MIXER2_SEL_R_SHIFT                             8
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC0_MIXER2_SEL_R_MASK                              0x00000300
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC1_MIXER2_SW_SHIFT                                16
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC1_MIXER2_SW_MASK                                 0x00010000
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC1_MIXER2_SEL_L_SHIFT                             20
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC1_MIXER2_SEL_L_MASK                              0x00300000
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC1_MIXER2_SEL_R_SHIFT                             24
#define AUD_IF_AUDIF_DAC_MIX2_CFG_DAC1_MIXER2_SEL_R_MASK                              0x03000000
#define AUD_IF_AUDIF_DAC_MIX1_CFG                   0x0028
#define AUD_IF_AUDIF_DAC_MIX1_CFG_DAC0_MIXER1_SW_SHIFT                                0
#define AUD_IF_AUDIF_DAC_MIX1_CFG_DAC0_MIXER1_SW_MASK                                 0x00000001
#define AUD_IF_AUDIF_DAC_MIX1_CFG_DAC1_MIXER1_SW_SHIFT                                4
#define AUD_IF_AUDIF_DAC_MIX1_CFG_DAC1_MIXER1_SW_MASK                                 0x00000010
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG0              0x002c
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG0_AUDIO0_SPK_VOL_L_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG0_AUDIO0_SPK_VOL_L_MASK                          0x00003fff
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG0_AUDIO0_SPK_VOL_R_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG0_AUDIO0_SPK_VOL_R_MASK                          0x3fff0000
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG1              0x0030
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG1_VOICE0_SPK_VOL_L_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG1_VOICE0_SPK_VOL_L_MASK                          0x00003fff
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG1_VOICE0_SPK_VOL_R_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_MIX1_DG_CFG1_VOICE0_SPK_VOL_R_MASK                          0x3fff0000
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG0              0x0034
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG0_AUDIO1_SPK_VOL_L_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG0_AUDIO1_SPK_VOL_L_MASK                          0x00003fff
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG0_AUDIO1_SPK_VOL_R_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG0_AUDIO1_SPK_VOL_R_MASK                          0x3fff0000
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG1              0x0038
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG1_VOICE1_SPK_VOL_L_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG1_VOICE1_SPK_VOL_L_MASK                          0x00003fff
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG1_VOICE1_SPK_VOL_R_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_MIX1_DG_CFG1_VOICE1_SPK_VOL_R_MASK                          0x3fff0000
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH              0x003c
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_AUDIO_SW_SHIFT                                 0
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_AUDIO_SW_MASK                                  0x00000001
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC0_ADDAP_SW_SHIFT                            4
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC0_ADDAP_SW_MASK                             0x00000010
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC0_EQ4_DG1_EQ2_DG2_SW_SHIFT                  16
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC0_EQ4_DG1_EQ2_DG2_SW_MASK                   0x000f0000
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC1_EQ4_DG1_EQ2_DG2_SW_SHIFT                  20
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC1_EQ4_DG1_EQ2_DG2_SW_MASK                   0x00f00000
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC0_EQ6_SW_SHIFT                              24
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC0_EQ6_SW_MASK                               0x01000000
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC1_EQ6_SW_SHIFT                              28
#define AUD_IF_AUDIF_DAC_MODULE_SWITCH_DAC1_EQ6_SW_MASK                               0x10000000
#define AUD_IF_AUDIF_DAC_EQ_DG_STP                  0x0040
#define AUD_IF_AUDIF_DAC_EQ_DG_STP_DAC_EQ_DG_STP_SHIFT                                0
#define AUD_IF_AUDIF_DAC_EQ_DG_STP_DAC_EQ_DG_STP_MASK                                 0x000001ff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF0                 0x0044
#define AUD_IF_AUDIF_DAC0_EQ6_COEF0_DAC0_EQ6_H_CFIX1_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF0_DAC0_EQ6_H_CFIX1_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF1                 0x0048
#define AUD_IF_AUDIF_DAC0_EQ6_COEF1_DAC0_EQ6_H_CFIX1_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF1_DAC0_EQ6_H_CFIX1_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF1_DAC0_EQ6_H_CFIX1_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF1_DAC0_EQ6_H_CFIX1_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF2                 0x004c
#define AUD_IF_AUDIF_DAC0_EQ6_COEF2_DAC0_EQ6_H_CFIX1_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF2_DAC0_EQ6_H_CFIX1_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF2_DAC0_EQ6_H_CFIX1_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF2_DAC0_EQ6_H_CFIX1_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF3                 0x0050
#define AUD_IF_AUDIF_DAC0_EQ6_COEF3_DAC0_EQ6_H_CFIX1_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF3_DAC0_EQ6_H_CFIX1_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF3_DAC0_EQ6_H_CFIX1_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF3_DAC0_EQ6_H_CFIX1_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF4                 0x0054
#define AUD_IF_AUDIF_DAC0_EQ6_COEF4_DAC0_EQ6_H_CFIX2_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF4_DAC0_EQ6_H_CFIX2_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF5                 0x0058
#define AUD_IF_AUDIF_DAC0_EQ6_COEF5_DAC0_EQ6_H_CFIX2_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF5_DAC0_EQ6_H_CFIX2_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF5_DAC0_EQ6_H_CFIX2_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF5_DAC0_EQ6_H_CFIX2_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF6                 0x005c
#define AUD_IF_AUDIF_DAC0_EQ6_COEF6_DAC0_EQ6_H_CFIX2_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF6_DAC0_EQ6_H_CFIX2_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF6_DAC0_EQ6_H_CFIX2_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF6_DAC0_EQ6_H_CFIX2_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF7                 0x0060
#define AUD_IF_AUDIF_DAC0_EQ6_COEF7_DAC0_EQ6_H_CFIX2_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF7_DAC0_EQ6_H_CFIX2_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF7_DAC0_EQ6_H_CFIX2_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF7_DAC0_EQ6_H_CFIX2_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF8                 0x0064
#define AUD_IF_AUDIF_DAC0_EQ6_COEF8_DAC0_EQ6_H_CFIX3_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF8_DAC0_EQ6_H_CFIX3_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF9                 0x0068
#define AUD_IF_AUDIF_DAC0_EQ6_COEF9_DAC0_EQ6_H_CFIX3_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF9_DAC0_EQ6_H_CFIX3_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF9_DAC0_EQ6_H_CFIX3_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF9_DAC0_EQ6_H_CFIX3_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF10                0x006c
#define AUD_IF_AUDIF_DAC0_EQ6_COEF10_DAC0_EQ6_H_CFIX3_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF10_DAC0_EQ6_H_CFIX3_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF10_DAC0_EQ6_H_CFIX3_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF10_DAC0_EQ6_H_CFIX3_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF11                0x0070
#define AUD_IF_AUDIF_DAC0_EQ6_COEF11_DAC0_EQ6_H_CFIX3_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF11_DAC0_EQ6_H_CFIX3_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF11_DAC0_EQ6_H_CFIX3_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF11_DAC0_EQ6_H_CFIX3_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF12                0x0074
#define AUD_IF_AUDIF_DAC0_EQ6_COEF12_DAC0_EQ6_H_CFIX4_1_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF12_DAC0_EQ6_H_CFIX4_1_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF13                0x0078
#define AUD_IF_AUDIF_DAC0_EQ6_COEF13_DAC0_EQ6_H_CFIX4_2_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF13_DAC0_EQ6_H_CFIX4_2_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF13_DAC0_EQ6_H_CFIX4_3_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF13_DAC0_EQ6_H_CFIX4_3_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF14                0x007c
#define AUD_IF_AUDIF_DAC0_EQ6_COEF14_DAC0_EQ6_H_CFIX4_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF14_DAC0_EQ6_H_CFIX4_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF14_DAC0_EQ6_H_CFIX4_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF14_DAC0_EQ6_H_CFIX4_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF15                0x0080
#define AUD_IF_AUDIF_DAC0_EQ6_COEF15_DAC0_EQ6_H_CFIX4_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF15_DAC0_EQ6_H_CFIX4_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF15_DAC0_EQ6_H_CFIX4_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF15_DAC0_EQ6_H_CFIX4_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF16                0x0084
#define AUD_IF_AUDIF_DAC0_EQ6_COEF16_DAC0_EQ6_H_CFIX5_1_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF16_DAC0_EQ6_H_CFIX5_1_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF17                0x0088
#define AUD_IF_AUDIF_DAC0_EQ6_COEF17_DAC0_EQ6_H_CFIX5_2_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF17_DAC0_EQ6_H_CFIX5_2_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF17_DAC0_EQ6_H_CFIX5_3_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF17_DAC0_EQ6_H_CFIX5_3_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF18                0x008c
#define AUD_IF_AUDIF_DAC0_EQ6_COEF18_DAC0_EQ6_H_CFIX5_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF18_DAC0_EQ6_H_CFIX5_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF18_DAC0_EQ6_H_CFIX5_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF18_DAC0_EQ6_H_CFIX5_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF19                0x0090
#define AUD_IF_AUDIF_DAC0_EQ6_COEF19_DAC0_EQ6_H_CFIX5_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF19_DAC0_EQ6_H_CFIX5_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF19_DAC0_EQ6_H_CFIX5_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF19_DAC0_EQ6_H_CFIX5_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF20                0x0094
#define AUD_IF_AUDIF_DAC0_EQ6_COEF20_DAC0_EQ6_H_CFIX6_1_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF20_DAC0_EQ6_H_CFIX6_1_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF21                0x0098
#define AUD_IF_AUDIF_DAC0_EQ6_COEF21_DAC0_EQ6_H_CFIX6_2_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF21_DAC0_EQ6_H_CFIX6_2_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF21_DAC0_EQ6_H_CFIX6_3_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF21_DAC0_EQ6_H_CFIX6_3_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF22                0x009c
#define AUD_IF_AUDIF_DAC0_EQ6_COEF22_DAC0_EQ6_H_CFIX6_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF22_DAC0_EQ6_H_CFIX6_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF22_DAC0_EQ6_H_CFIX6_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF22_DAC0_EQ6_H_CFIX6_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF23                0x00a0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF23_DAC0_EQ6_H_CFIX6_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF23_DAC0_EQ6_H_CFIX6_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ6_COEF23_DAC0_EQ6_H_CFIX6_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ6_COEF23_DAC0_EQ6_H_CFIX6_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ6_COEF24                0x00a4
#define AUD_IF_AUDIF_DAC0_EQ6_COEF24_DAC0_EQ6_H_CFIX7_SHIFT                           0
#define AUD_IF_AUDIF_DAC0_EQ6_COEF24_DAC0_EQ6_H_CFIX7_MASK                            0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF0                 0x00a8
#define AUD_IF_AUDIF_DAC1_EQ6_COEF0_DAC1_EQ6_H_CFIX1_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF0_DAC1_EQ6_H_CFIX1_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF1                 0x00ac
#define AUD_IF_AUDIF_DAC1_EQ6_COEF1_DAC1_EQ6_H_CFIX1_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF1_DAC1_EQ6_H_CFIX1_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF1_DAC1_EQ6_H_CFIX1_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF1_DAC1_EQ6_H_CFIX1_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF2                 0x00b0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF2_DAC1_EQ6_H_CFIX1_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF2_DAC1_EQ6_H_CFIX1_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF2_DAC1_EQ6_H_CFIX1_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF2_DAC1_EQ6_H_CFIX1_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF3                 0x00b4
#define AUD_IF_AUDIF_DAC1_EQ6_COEF3_DAC1_EQ6_H_CFIX1_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF3_DAC1_EQ6_H_CFIX1_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF3_DAC1_EQ6_H_CFIX1_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF3_DAC1_EQ6_H_CFIX1_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF4                 0x00b8
#define AUD_IF_AUDIF_DAC1_EQ6_COEF4_DAC1_EQ6_H_CFIX2_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF4_DAC1_EQ6_H_CFIX2_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF5                 0x00bc
#define AUD_IF_AUDIF_DAC1_EQ6_COEF5_DAC1_EQ6_H_CFIX2_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF5_DAC1_EQ6_H_CFIX2_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF5_DAC1_EQ6_H_CFIX2_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF5_DAC1_EQ6_H_CFIX2_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF6                 0x00c0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF6_DAC1_EQ6_H_CFIX2_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF6_DAC1_EQ6_H_CFIX2_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF6_DAC1_EQ6_H_CFIX2_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF6_DAC1_EQ6_H_CFIX2_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF7                 0x00c4
#define AUD_IF_AUDIF_DAC1_EQ6_COEF7_DAC1_EQ6_H_CFIX2_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF7_DAC1_EQ6_H_CFIX2_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF7_DAC1_EQ6_H_CFIX2_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF7_DAC1_EQ6_H_CFIX2_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF8                 0x00c8
#define AUD_IF_AUDIF_DAC1_EQ6_COEF8_DAC1_EQ6_H_CFIX3_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF8_DAC1_EQ6_H_CFIX3_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF9                 0x00cc
#define AUD_IF_AUDIF_DAC1_EQ6_COEF9_DAC1_EQ6_H_CFIX3_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF9_DAC1_EQ6_H_CFIX3_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF9_DAC1_EQ6_H_CFIX3_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF9_DAC1_EQ6_H_CFIX3_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF10                0x00d0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF10_DAC1_EQ6_H_CFIX3_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF10_DAC1_EQ6_H_CFIX3_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF10_DAC1_EQ6_H_CFIX3_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF10_DAC1_EQ6_H_CFIX3_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF11                0x00d4
#define AUD_IF_AUDIF_DAC1_EQ6_COEF11_DAC1_EQ6_H_CFIX3_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF11_DAC1_EQ6_H_CFIX3_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF11_DAC1_EQ6_H_CFIX3_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF11_DAC1_EQ6_H_CFIX3_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF12                0x00d8
#define AUD_IF_AUDIF_DAC1_EQ6_COEF12_DAC1_EQ6_H_CFIX4_1_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF12_DAC1_EQ6_H_CFIX4_1_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF13                0x00dc
#define AUD_IF_AUDIF_DAC1_EQ6_COEF13_DAC1_EQ6_H_CFIX4_2_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF13_DAC1_EQ6_H_CFIX4_2_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF13_DAC1_EQ6_H_CFIX4_3_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF13_DAC1_EQ6_H_CFIX4_3_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF14                0x00e0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF14_DAC1_EQ6_H_CFIX4_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF14_DAC1_EQ6_H_CFIX4_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF14_DAC1_EQ6_H_CFIX4_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF14_DAC1_EQ6_H_CFIX4_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF15                0x00e4
#define AUD_IF_AUDIF_DAC1_EQ6_COEF15_DAC1_EQ6_H_CFIX4_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF15_DAC1_EQ6_H_CFIX4_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF15_DAC1_EQ6_H_CFIX4_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF15_DAC1_EQ6_H_CFIX4_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF16                0x00e8
#define AUD_IF_AUDIF_DAC1_EQ6_COEF16_DAC1_EQ6_H_CFIX5_1_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF16_DAC1_EQ6_H_CFIX5_1_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF17                0x00ec
#define AUD_IF_AUDIF_DAC1_EQ6_COEF17_DAC1_EQ6_H_CFIX5_2_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF17_DAC1_EQ6_H_CFIX5_2_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF17_DAC1_EQ6_H_CFIX5_3_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF17_DAC1_EQ6_H_CFIX5_3_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF18                0x00f0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF18_DAC1_EQ6_H_CFIX5_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF18_DAC1_EQ6_H_CFIX5_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF18_DAC1_EQ6_H_CFIX5_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF18_DAC1_EQ6_H_CFIX5_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF19                0x00f4
#define AUD_IF_AUDIF_DAC1_EQ6_COEF19_DAC1_EQ6_H_CFIX5_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF19_DAC1_EQ6_H_CFIX5_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF19_DAC1_EQ6_H_CFIX5_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF19_DAC1_EQ6_H_CFIX5_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF20                0x00f8
#define AUD_IF_AUDIF_DAC1_EQ6_COEF20_DAC1_EQ6_H_CFIX6_1_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF20_DAC1_EQ6_H_CFIX6_1_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF21                0x00fc
#define AUD_IF_AUDIF_DAC1_EQ6_COEF21_DAC1_EQ6_H_CFIX6_2_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF21_DAC1_EQ6_H_CFIX6_2_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF21_DAC1_EQ6_H_CFIX6_3_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF21_DAC1_EQ6_H_CFIX6_3_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF22                0x0100
#define AUD_IF_AUDIF_DAC1_EQ6_COEF22_DAC1_EQ6_H_CFIX6_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF22_DAC1_EQ6_H_CFIX6_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF22_DAC1_EQ6_H_CFIX6_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF22_DAC1_EQ6_H_CFIX6_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF23                0x0104
#define AUD_IF_AUDIF_DAC1_EQ6_COEF23_DAC1_EQ6_H_CFIX6_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF23_DAC1_EQ6_H_CFIX6_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ6_COEF23_DAC1_EQ6_H_CFIX6_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ6_COEF23_DAC1_EQ6_H_CFIX6_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ6_COEF24                0x0108
#define AUD_IF_AUDIF_DAC1_EQ6_COEF24_DAC1_EQ6_H_CFIX7_SHIFT                           0
#define AUD_IF_AUDIF_DAC1_EQ6_COEF24_DAC1_EQ6_H_CFIX7_MASK                            0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF0                 0x010c
#define AUD_IF_AUDIF_DAC0_EQ4_COEF0_DAC0_EQ4_H_CFIX1_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF0_DAC0_EQ4_H_CFIX1_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF1                 0x0110
#define AUD_IF_AUDIF_DAC0_EQ4_COEF1_DAC0_EQ4_H_CFIX1_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF1_DAC0_EQ4_H_CFIX1_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF1_DAC0_EQ4_H_CFIX1_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF1_DAC0_EQ4_H_CFIX1_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF2                 0x0114
#define AUD_IF_AUDIF_DAC0_EQ4_COEF2_DAC0_EQ4_H_CFIX1_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF2_DAC0_EQ4_H_CFIX1_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF2_DAC0_EQ4_H_CFIX1_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF2_DAC0_EQ4_H_CFIX1_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF3                 0x0118
#define AUD_IF_AUDIF_DAC0_EQ4_COEF3_DAC0_EQ4_H_CFIX1_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF3_DAC0_EQ4_H_CFIX1_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF3_DAC0_EQ4_H_CFIX1_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF3_DAC0_EQ4_H_CFIX1_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF4                 0x011c
#define AUD_IF_AUDIF_DAC0_EQ4_COEF4_DAC0_EQ4_H_CFIX2_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF4_DAC0_EQ4_H_CFIX2_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF5                 0x0120
#define AUD_IF_AUDIF_DAC0_EQ4_COEF5_DAC0_EQ4_H_CFIX2_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF5_DAC0_EQ4_H_CFIX2_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF5_DAC0_EQ4_H_CFIX2_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF5_DAC0_EQ4_H_CFIX2_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF6                 0x0124
#define AUD_IF_AUDIF_DAC0_EQ4_COEF6_DAC0_EQ4_H_CFIX2_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF6_DAC0_EQ4_H_CFIX2_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF6_DAC0_EQ4_H_CFIX2_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF6_DAC0_EQ4_H_CFIX2_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF7                 0x0128
#define AUD_IF_AUDIF_DAC0_EQ4_COEF7_DAC0_EQ4_H_CFIX2_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF7_DAC0_EQ4_H_CFIX2_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF7_DAC0_EQ4_H_CFIX2_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF7_DAC0_EQ4_H_CFIX2_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF8                 0x012c
#define AUD_IF_AUDIF_DAC0_EQ4_COEF8_DAC0_EQ4_H_CFIX3_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF8_DAC0_EQ4_H_CFIX3_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF9                 0x0130
#define AUD_IF_AUDIF_DAC0_EQ4_COEF9_DAC0_EQ4_H_CFIX3_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF9_DAC0_EQ4_H_CFIX3_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF9_DAC0_EQ4_H_CFIX3_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF9_DAC0_EQ4_H_CFIX3_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF10                0x0134
#define AUD_IF_AUDIF_DAC0_EQ4_COEF10_DAC0_EQ4_H_CFIX3_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF10_DAC0_EQ4_H_CFIX3_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF10_DAC0_EQ4_H_CFIX3_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF10_DAC0_EQ4_H_CFIX3_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF11                0x0138
#define AUD_IF_AUDIF_DAC0_EQ4_COEF11_DAC0_EQ4_H_CFIX3_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF11_DAC0_EQ4_H_CFIX3_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF11_DAC0_EQ4_H_CFIX3_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF11_DAC0_EQ4_H_CFIX3_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF12                0x013c
#define AUD_IF_AUDIF_DAC0_EQ4_COEF12_DAC0_EQ4_H_CFIX4_1_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF12_DAC0_EQ4_H_CFIX4_1_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF13                0x0140
#define AUD_IF_AUDIF_DAC0_EQ4_COEF13_DAC0_EQ4_H_CFIX4_2_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF13_DAC0_EQ4_H_CFIX4_2_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF13_DAC0_EQ4_H_CFIX4_3_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF13_DAC0_EQ4_H_CFIX4_3_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF14                0x0144
#define AUD_IF_AUDIF_DAC0_EQ4_COEF14_DAC0_EQ4_H_CFIX4_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF14_DAC0_EQ4_H_CFIX4_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF14_DAC0_EQ4_H_CFIX4_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF14_DAC0_EQ4_H_CFIX4_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ4_COEF15                0x0148
#define AUD_IF_AUDIF_DAC0_EQ4_COEF15_DAC0_EQ4_H_CFIX4_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC0_EQ4_COEF15_DAC0_EQ4_H_CFIX4_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ4_COEF15_DAC0_EQ4_H_CFIX4_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC0_EQ4_COEF15_DAC0_EQ4_H_CFIX4_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ2_COEF0                 0x014c
#define AUD_IF_AUDIF_DAC0_EQ2_COEF0_DAC0_EQ2_H_CFIX1_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ2_COEF0_DAC0_EQ2_H_CFIX1_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ2_COEF1                 0x0150
#define AUD_IF_AUDIF_DAC0_EQ2_COEF1_DAC0_EQ2_H_CFIX1_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ2_COEF1_DAC0_EQ2_H_CFIX1_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ2_COEF1_DAC0_EQ2_H_CFIX1_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ2_COEF1_DAC0_EQ2_H_CFIX1_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ2_COEF2                 0x0154
#define AUD_IF_AUDIF_DAC0_EQ2_COEF2_DAC0_EQ2_H_CFIX1_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ2_COEF2_DAC0_EQ2_H_CFIX1_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ2_COEF2_DAC0_EQ2_H_CFIX1_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ2_COEF2_DAC0_EQ2_H_CFIX1_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ2_COEF3                 0x0158
#define AUD_IF_AUDIF_DAC0_EQ2_COEF3_DAC0_EQ2_H_CFIX1_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ2_COEF3_DAC0_EQ2_H_CFIX1_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ2_COEF3_DAC0_EQ2_H_CFIX1_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ2_COEF3_DAC0_EQ2_H_CFIX1_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ2_COEF4                 0x015c
#define AUD_IF_AUDIF_DAC0_EQ2_COEF4_DAC0_EQ2_H_CFIX2_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ2_COEF4_DAC0_EQ2_H_CFIX2_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ2_COEF5                 0x0160
#define AUD_IF_AUDIF_DAC0_EQ2_COEF5_DAC0_EQ2_H_CFIX2_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ2_COEF5_DAC0_EQ2_H_CFIX2_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ2_COEF5_DAC0_EQ2_H_CFIX2_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ2_COEF5_DAC0_EQ2_H_CFIX2_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ2_COEF6                 0x0164
#define AUD_IF_AUDIF_DAC0_EQ2_COEF6_DAC0_EQ2_H_CFIX2_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ2_COEF6_DAC0_EQ2_H_CFIX2_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ2_COEF6_DAC0_EQ2_H_CFIX2_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ2_COEF6_DAC0_EQ2_H_CFIX2_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_EQ2_COEF7                 0x0168
#define AUD_IF_AUDIF_DAC0_EQ2_COEF7_DAC0_EQ2_H_CFIX2_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC0_EQ2_COEF7_DAC0_EQ2_H_CFIX2_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC0_EQ2_COEF7_DAC0_EQ2_H_CFIX2_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC0_EQ2_COEF7_DAC0_EQ2_H_CFIX2_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC0_DG1_DG2_L_COEF            0x016c
#define AUD_IF_AUDIF_DAC0_DG1_DG2_L_COEF_DAC0_DG1_H_CFIX_L_SHIFT                      0
#define AUD_IF_AUDIF_DAC0_DG1_DG2_L_COEF_DAC0_DG1_H_CFIX_L_MASK                       0x0000ffff
#define AUD_IF_AUDIF_DAC0_DG1_DG2_L_COEF_DAC0_DG2_H_CFIX_L_SHIFT                      16
#define AUD_IF_AUDIF_DAC0_DG1_DG2_L_COEF_DAC0_DG2_H_CFIX_L_MASK                       0xffff0000
#define AUD_IF_AUDIF_DAC0_DG1_DG2_R_COEF            0x0170
#define AUD_IF_AUDIF_DAC0_DG1_DG2_R_COEF_DAC0_DG1_H_CFIX_R_SHIFT                      0
#define AUD_IF_AUDIF_DAC0_DG1_DG2_R_COEF_DAC0_DG1_H_CFIX_R_MASK                       0x0000ffff
#define AUD_IF_AUDIF_DAC0_DG1_DG2_R_COEF_DAC0_DG2_H_CFIX_R_SHIFT                      16
#define AUD_IF_AUDIF_DAC0_DG1_DG2_R_COEF_DAC0_DG2_H_CFIX_R_MASK                       0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF0                 0x0174
#define AUD_IF_AUDIF_DAC1_EQ4_COEF0_DAC1_EQ4_H_CFIX1_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF0_DAC1_EQ4_H_CFIX1_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF1                 0x0178
#define AUD_IF_AUDIF_DAC1_EQ4_COEF1_DAC1_EQ4_H_CFIX1_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF1_DAC1_EQ4_H_CFIX1_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF1_DAC1_EQ4_H_CFIX1_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF1_DAC1_EQ4_H_CFIX1_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF2                 0x017c
#define AUD_IF_AUDIF_DAC1_EQ4_COEF2_DAC1_EQ4_H_CFIX1_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF2_DAC1_EQ4_H_CFIX1_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF2_DAC1_EQ4_H_CFIX1_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF2_DAC1_EQ4_H_CFIX1_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF3                 0x0180
#define AUD_IF_AUDIF_DAC1_EQ4_COEF3_DAC1_EQ4_H_CFIX1_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF3_DAC1_EQ4_H_CFIX1_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF3_DAC1_EQ4_H_CFIX1_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF3_DAC1_EQ4_H_CFIX1_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF4                 0x0184
#define AUD_IF_AUDIF_DAC1_EQ4_COEF4_DAC1_EQ4_H_CFIX2_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF4_DAC1_EQ4_H_CFIX2_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF5                 0x0188
#define AUD_IF_AUDIF_DAC1_EQ4_COEF5_DAC1_EQ4_H_CFIX2_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF5_DAC1_EQ4_H_CFIX2_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF5_DAC1_EQ4_H_CFIX2_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF5_DAC1_EQ4_H_CFIX2_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF6                 0x018c
#define AUD_IF_AUDIF_DAC1_EQ4_COEF6_DAC1_EQ4_H_CFIX2_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF6_DAC1_EQ4_H_CFIX2_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF6_DAC1_EQ4_H_CFIX2_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF6_DAC1_EQ4_H_CFIX2_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF7                 0x0190
#define AUD_IF_AUDIF_DAC1_EQ4_COEF7_DAC1_EQ4_H_CFIX2_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF7_DAC1_EQ4_H_CFIX2_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF7_DAC1_EQ4_H_CFIX2_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF7_DAC1_EQ4_H_CFIX2_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF8                 0x0194
#define AUD_IF_AUDIF_DAC1_EQ4_COEF8_DAC1_EQ4_H_CFIX3_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF8_DAC1_EQ4_H_CFIX3_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF9                 0x0198
#define AUD_IF_AUDIF_DAC1_EQ4_COEF9_DAC1_EQ4_H_CFIX3_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF9_DAC1_EQ4_H_CFIX3_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF9_DAC1_EQ4_H_CFIX3_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF9_DAC1_EQ4_H_CFIX3_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF10                0x019c
#define AUD_IF_AUDIF_DAC1_EQ4_COEF10_DAC1_EQ4_H_CFIX3_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF10_DAC1_EQ4_H_CFIX3_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF10_DAC1_EQ4_H_CFIX3_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF10_DAC1_EQ4_H_CFIX3_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF11                0x01a0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF11_DAC1_EQ4_H_CFIX3_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF11_DAC1_EQ4_H_CFIX3_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF11_DAC1_EQ4_H_CFIX3_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF11_DAC1_EQ4_H_CFIX3_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF12                0x01a4
#define AUD_IF_AUDIF_DAC1_EQ4_COEF12_DAC1_EQ4_H_CFIX4_1_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF12_DAC1_EQ4_H_CFIX4_1_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF13                0x01a8
#define AUD_IF_AUDIF_DAC1_EQ4_COEF13_DAC1_EQ4_H_CFIX4_2_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF13_DAC1_EQ4_H_CFIX4_2_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF13_DAC1_EQ4_H_CFIX4_3_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF13_DAC1_EQ4_H_CFIX4_3_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF14                0x01ac
#define AUD_IF_AUDIF_DAC1_EQ4_COEF14_DAC1_EQ4_H_CFIX4_4_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF14_DAC1_EQ4_H_CFIX4_4_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF14_DAC1_EQ4_H_CFIX4_5_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF14_DAC1_EQ4_H_CFIX4_5_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ4_COEF15                0x01b0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF15_DAC1_EQ4_H_CFIX4_6_SHIFT                         0
#define AUD_IF_AUDIF_DAC1_EQ4_COEF15_DAC1_EQ4_H_CFIX4_6_MASK                          0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ4_COEF15_DAC1_EQ4_H_CFIX4_7_SHIFT                         16
#define AUD_IF_AUDIF_DAC1_EQ4_COEF15_DAC1_EQ4_H_CFIX4_7_MASK                          0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ2_COEF0                 0x01b4
#define AUD_IF_AUDIF_DAC1_EQ2_COEF0_DAC1_EQ2_H_CFIX1_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF0_DAC1_EQ2_H_CFIX1_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ2_COEF1                 0x01b8
#define AUD_IF_AUDIF_DAC1_EQ2_COEF1_DAC1_EQ2_H_CFIX1_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF1_DAC1_EQ2_H_CFIX1_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ2_COEF1_DAC1_EQ2_H_CFIX1_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ2_COEF1_DAC1_EQ2_H_CFIX1_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ2_COEF2                 0x01bc
#define AUD_IF_AUDIF_DAC1_EQ2_COEF2_DAC1_EQ2_H_CFIX1_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF2_DAC1_EQ2_H_CFIX1_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ2_COEF2_DAC1_EQ2_H_CFIX1_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ2_COEF2_DAC1_EQ2_H_CFIX1_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ2_COEF3                 0x01c0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF3_DAC1_EQ2_H_CFIX1_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF3_DAC1_EQ2_H_CFIX1_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ2_COEF3_DAC1_EQ2_H_CFIX1_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ2_COEF3_DAC1_EQ2_H_CFIX1_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ2_COEF4                 0x01c4
#define AUD_IF_AUDIF_DAC1_EQ2_COEF4_DAC1_EQ2_H_CFIX2_1_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF4_DAC1_EQ2_H_CFIX2_1_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ2_COEF5                 0x01c8
#define AUD_IF_AUDIF_DAC1_EQ2_COEF5_DAC1_EQ2_H_CFIX2_2_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF5_DAC1_EQ2_H_CFIX2_2_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ2_COEF5_DAC1_EQ2_H_CFIX2_3_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ2_COEF5_DAC1_EQ2_H_CFIX2_3_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ2_COEF6                 0x01cc
#define AUD_IF_AUDIF_DAC1_EQ2_COEF6_DAC1_EQ2_H_CFIX2_4_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF6_DAC1_EQ2_H_CFIX2_4_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ2_COEF6_DAC1_EQ2_H_CFIX2_5_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ2_COEF6_DAC1_EQ2_H_CFIX2_5_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_EQ2_COEF7                 0x01d0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF7_DAC1_EQ2_H_CFIX2_6_SHIFT                          0
#define AUD_IF_AUDIF_DAC1_EQ2_COEF7_DAC1_EQ2_H_CFIX2_6_MASK                           0x0000ffff
#define AUD_IF_AUDIF_DAC1_EQ2_COEF7_DAC1_EQ2_H_CFIX2_7_SHIFT                          16
#define AUD_IF_AUDIF_DAC1_EQ2_COEF7_DAC1_EQ2_H_CFIX2_7_MASK                           0xffff0000
#define AUD_IF_AUDIF_DAC1_DG1_DG2_L_COEF            0x01d4
#define AUD_IF_AUDIF_DAC1_DG1_DG2_L_COEF_DAC1_DG1_H_CFIX_L_SHIFT                      0
#define AUD_IF_AUDIF_DAC1_DG1_DG2_L_COEF_DAC1_DG1_H_CFIX_L_MASK                       0x0000ffff
#define AUD_IF_AUDIF_DAC1_DG1_DG2_L_COEF_DAC1_DG2_H_CFIX_L_SHIFT                      16
#define AUD_IF_AUDIF_DAC1_DG1_DG2_L_COEF_DAC1_DG2_H_CFIX_L_MASK                       0xffff0000
#define AUD_IF_AUDIF_DAC1_DG1_DG2_R_COEF            0x01d8
#define AUD_IF_AUDIF_DAC1_DG1_DG2_R_COEF_DAC1_DG1_H_CFIX_R_SHIFT                      0
#define AUD_IF_AUDIF_DAC1_DG1_DG2_R_COEF_DAC1_DG1_H_CFIX_R_MASK                       0x0000ffff
#define AUD_IF_AUDIF_DAC1_DG1_DG2_R_COEF_DAC1_DG2_H_CFIX_R_SHIFT                      16
#define AUD_IF_AUDIF_DAC1_DG1_DG2_R_COEF_DAC1_DG2_H_CFIX_R_MASK                       0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG0                0x01dc
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG0_DAC0_MBDRC_SW_SHIFT                              0
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG0_DAC0_MBDRC_SW_MASK                               0x00000001
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG0_DAC0_MBDRC_MULTI_BANDS_SW_SHIFT                  4
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG0_DAC0_MBDRC_MULTI_BANDS_SW_MASK                   0x00000010
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG0_DAC0_MBDRC_LOW_PRE_GAIN_SHIFT                    16
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG0_DAC0_MBDRC_LOW_PRE_GAIN_MASK                     0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG1                0x01e0
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG1_DAC0_MBDRC_MID_PRE_GAIN_SHIFT                    0
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG1_DAC0_MBDRC_MID_PRE_GAIN_MASK                     0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG1_DAC0_MBDRC_HIGH_PRE_GAIN_SHIFT                   16
#define AUD_IF_AUDIF_DAC0_MBDRC_CFG1_DAC0_MBDRC_HIGH_PRE_GAIN_MASK                    0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF0        0x01e4
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF0_DAC0_MBDRC_LOW_LP_COEF1_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF0_DAC0_MBDRC_LOW_LP_COEF1_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF1        0x01e8
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF1_DAC0_MBDRC_LOW_LP_COEF2_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF1_DAC0_MBDRC_LOW_LP_COEF2_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF2        0x01ec
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF2_DAC0_MBDRC_LOW_LP_COEF3_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF2_DAC0_MBDRC_LOW_LP_COEF3_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF3        0x01f0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF3_DAC0_MBDRC_LOW_LP_COEF4_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF3_DAC0_MBDRC_LOW_LP_COEF4_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF4        0x01f4
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF4_DAC0_MBDRC_LOW_LP_COEF5_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_LP_COEF4_DAC0_MBDRC_LOW_LP_COEF5_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF0        0x01f8
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF0_DAC0_MBDRC_LOW_HP_COEF1_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF0_DAC0_MBDRC_LOW_HP_COEF1_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF1        0x01fc
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF1_DAC0_MBDRC_LOW_HP_COEF2_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF1_DAC0_MBDRC_LOW_HP_COEF2_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF2        0x0200
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF2_DAC0_MBDRC_LOW_HP_COEF3_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF2_DAC0_MBDRC_LOW_HP_COEF3_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF3        0x0204
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF3_DAC0_MBDRC_LOW_HP_COEF4_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF3_DAC0_MBDRC_LOW_HP_COEF4_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF4        0x0208
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF4_DAC0_MBDRC_LOW_HP_COEF5_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOW_HP_COEF4_DAC0_MBDRC_LOW_HP_COEF5_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF0        0x020c
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF0_DAC0_MBDRC_MID_LP_COEF1_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF0_DAC0_MBDRC_MID_LP_COEF1_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF1        0x0210
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF1_DAC0_MBDRC_MID_LP_COEF2_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF1_DAC0_MBDRC_MID_LP_COEF2_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF2        0x0214
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF2_DAC0_MBDRC_MID_LP_COEF3_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF2_DAC0_MBDRC_MID_LP_COEF3_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF3        0x0218
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF3_DAC0_MBDRC_MID_LP_COEF4_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF3_DAC0_MBDRC_MID_LP_COEF4_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF4        0x021c
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF4_DAC0_MBDRC_MID_LP_COEF5_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_LP_COEF4_DAC0_MBDRC_MID_LP_COEF5_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF0        0x0220
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF0_DAC0_MBDRC_MID_HP_COEF1_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF0_DAC0_MBDRC_MID_HP_COEF1_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF1        0x0224
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF1_DAC0_MBDRC_MID_HP_COEF2_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF1_DAC0_MBDRC_MID_HP_COEF2_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF2        0x0228
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF2_DAC0_MBDRC_MID_HP_COEF3_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF2_DAC0_MBDRC_MID_HP_COEF3_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF3        0x022c
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF3_DAC0_MBDRC_MID_HP_COEF4_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF3_DAC0_MBDRC_MID_HP_COEF4_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF4        0x0230
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF4_DAC0_MBDRC_MID_HP_COEF5_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MID_HP_COEF4_DAC0_MBDRC_MID_HP_COEF5_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF0        0x0234
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF0_DAC0_LOWDRC_DP_T_MODE_SHIFT              4
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF0_DAC0_LOWDRC_DP_T_MODE_MASK               0x00000010
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF0_DAC0_LOWDRC_DP_T_RISE_SHIFT              16
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF0_DAC0_LOWDRC_DP_T_RISE_MASK               0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF1        0x0238
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF1_DAC0_LOWDRC_DP_T_FALL_SHIFT              0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF1_DAC0_LOWDRC_DP_T_FALL_MASK               0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF1_DAC0_LOWDRC_COMPRESS_LIMIT_SHIFT         16
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF1_DAC0_LOWDRC_COMPRESS_LIMIT_MASK          0x0fff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF2        0x023c
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF2_DAC0_LOWDRC_COMPRESS_THRESHOLD_SHIFT     0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF2_DAC0_LOWDRC_COMPRESS_THRESHOLD_MASK      0x00000fff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF2_DAC0_LOWDRC_COMPRESS_RATIO_SHIFT         16
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF2_DAC0_LOWDRC_COMPRESS_RATIO_MASK          0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF3        0x0240
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF3_DAC0_LOWDRC_COMPRESS_HOLD_SHIFT          0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF3_DAC0_LOWDRC_COMPRESS_HOLD_MASK           0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF3_DAC0_LOWDRC_COMPRESS_ATTACK_RATE_SHIFT   16
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF3_DAC0_LOWDRC_COMPRESS_ATTACK_RATE_MASK    0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF4        0x0244
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF4_DAC0_LOWDRC_COMPRESS_RELEASE_RATE_SHIFT  0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF4_DAC0_LOWDRC_COMPRESS_RELEASE_RATE_MASK   0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF4_DAC0_LOWDRC_EXPAND_LIMIT_SHIFT           16
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF4_DAC0_LOWDRC_EXPAND_LIMIT_MASK            0x0fff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF5        0x0248
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF5_DAC0_LOWDRC_EXPAND_THRESHOLD_SHIFT       0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF5_DAC0_LOWDRC_EXPAND_THRESHOLD_MASK        0x00000fff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF5_DAC0_LOWDRC_EXPAND_RATIO_SHIFT           16
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF5_DAC0_LOWDRC_EXPAND_RATIO_MASK            0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF6        0x024c
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF6_DAC0_LOWDRC_EXPAND_HOLD_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF6_DAC0_LOWDRC_EXPAND_HOLD_MASK             0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF6_DAC0_LOWDRC_EXPAND_RELEASE_HOLD_SHIFT    16
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF6_DAC0_LOWDRC_EXPAND_RELEASE_HOLD_MASK     0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF7        0x0250
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF7_DAC0_LOWDRC_EXPAND_ATTACK_RATE_SHIFT     0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF7_DAC0_LOWDRC_EXPAND_ATTACK_RATE_MASK      0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF7_DAC0_LOWDRC_EXPAND_RELEASE_RATE_SHIFT    16
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF7_DAC0_LOWDRC_EXPAND_RELEASE_RATE_MASK     0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF8        0x0254
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF8_DAC0_LOWDRC_LIMITER_SHIFT                0
#define AUD_IF_AUDIF_DAC0_MBDRC_LOWDRC_COEF8_DAC0_LOWDRC_LIMITER_MASK                 0x3fffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF0        0x0258
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF0_DAC0_MIDDRC_DP_T_MODE_SHIFT              4
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF0_DAC0_MIDDRC_DP_T_MODE_MASK               0x00000010
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF0_DAC0_MIDDRC_DP_T_RISE_SHIFT              16
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF0_DAC0_MIDDRC_DP_T_RISE_MASK               0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF1        0x025c
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF1_DAC0_MIDDRC_DP_T_FALL_SHIFT              0
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF1_DAC0_MIDDRC_DP_T_FALL_MASK               0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF1_DAC0_MIDDRC_COMPRESS_LIMIT_SHIFT         16
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF1_DAC0_MIDDRC_COMPRESS_LIMIT_MASK          0x0fff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF2        0x0260
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF2_DAC0_MIDDRC_COMPRESS_THRESHOLD_SHIFT     0
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF2_DAC0_MIDDRC_COMPRESS_THRESHOLD_MASK      0x00000fff
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF2_DAC0_MIDDRC_COMPRESS_RATIO_SHIFT         16
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF2_DAC0_MIDDRC_COMPRESS_RATIO_MASK          0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF3        0x0264
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF3_DAC0_MIDDRC_COMPRESS_HOLD_SHIFT          0
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF3_DAC0_MIDDRC_COMPRESS_HOLD_MASK           0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF3_DAC0_MIDDRC_COMPRESS_ATTACK_RATE_SHIFT   16
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF3_DAC0_MIDDRC_COMPRESS_ATTACK_RATE_MASK    0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF4        0x0268
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF4_DAC0_MIDDRC_COMPRESS_RELEASE_RATE_SHIFT  0
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF4_DAC0_MIDDRC_COMPRESS_RELEASE_RATE_MASK   0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF4_DAC0_MIDDRC_EXPAND_LIMIT_SHIFT           16
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF4_DAC0_MIDDRC_EXPAND_LIMIT_MASK            0x0fff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF5        0x026c
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF5_DAC0_MIDDRC_EXPAND_THRESHOLD_SHIFT       0
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF5_DAC0_MIDDRC_EXPAND_THRESHOLD_MASK        0x00000fff
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF5_DAC0_MIDDRC_EXPAND_RATIO_SHIFT           16
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF5_DAC0_MIDDRC_EXPAND_RATIO_MASK            0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF6        0x0270
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF6_DAC0_MIDDRC_EXPAND_HOLD_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF6_DAC0_MIDDRC_EXPAND_HOLD_MASK             0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF6_DAC0_MIDDRC_EXPAND_RELEASE_HOLD_SHIFT    16
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF6_DAC0_MIDDRC_EXPAND_RELEASE_HOLD_MASK     0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF7        0x0274
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF7_DAC0_MIDDRC_EXPAND_ATTACK_RATE_SHIFT     0
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF7_DAC0_MIDDRC_EXPAND_ATTACK_RATE_MASK      0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF7_DAC0_MIDDRC_EXPAND_RELEASE_RATE_SHIFT    16
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF7_DAC0_MIDDRC_EXPAND_RELEASE_RATE_MASK     0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF8        0x0278
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF8_DAC0_MIDDRC_LIMITER_SHIFT                0
#define AUD_IF_AUDIF_DAC0_MBDRC_MIDDRC_COEF8_DAC0_MIDDRC_LIMITER_MASK                 0x3fffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF0       0x027c
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF0_DAC0_HIGHDRC_DP_T_MODE_SHIFT            4
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF0_DAC0_HIGHDRC_DP_T_MODE_MASK             0x00000010
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF0_DAC0_HIGHDRC_DP_T_RISE_SHIFT            16
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF0_DAC0_HIGHDRC_DP_T_RISE_MASK             0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF1       0x0280
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF1_DAC0_HIGHDRC_DP_T_FALL_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF1_DAC0_HIGHDRC_DP_T_FALL_MASK             0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF1_DAC0_HIGHDRC_COMPRESS_LIMIT_SHIFT       16
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF1_DAC0_HIGHDRC_COMPRESS_LIMIT_MASK        0x0fff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF2       0x0284
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF2_DAC0_HIGHDRC_COMPRESS_THRESHOLD_SHIFT   0
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF2_DAC0_HIGHDRC_COMPRESS_THRESHOLD_MASK    0x00000fff
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF2_DAC0_HIGHDRC_COMPRESS_RATIO_SHIFT       16
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF2_DAC0_HIGHDRC_COMPRESS_RATIO_MASK        0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF3       0x0288
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF3_DAC0_HIGHDRC_COMPRESS_HOLD_SHIFT        0
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF3_DAC0_HIGHDRC_COMPRESS_HOLD_MASK         0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF3_DAC0_HIGHDRC_COMPRESS_ATTACK_RATE_SHIFT 16
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF3_DAC0_HIGHDRC_COMPRESS_ATTACK_RATE_MASK  0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF4       0x028c
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF4_DAC0_HIGHDRC_COMPRESS_RELEASE_RATE_SHIFT 0
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF4_DAC0_HIGHDRC_COMPRESS_RELEASE_RATE_MASK  0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF4_DAC0_HIGHDRC_EXPAND_LIMIT_SHIFT         16
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF4_DAC0_HIGHDRC_EXPAND_LIMIT_MASK          0x0fff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF5       0x0290
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF5_DAC0_HIGHDRC_EXPAND_THRESHOLD_SHIFT     0
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF5_DAC0_HIGHDRC_EXPAND_THRESHOLD_MASK      0x00000fff
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF5_DAC0_HIGHDRC_EXPAND_RATIO_SHIFT         16
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF5_DAC0_HIGHDRC_EXPAND_RATIO_MASK          0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF6       0x0294
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF6_DAC0_HIGHDRC_EXPAND_HOLD_SHIFT          0
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF6_DAC0_HIGHDRC_EXPAND_HOLD_MASK           0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF6_DAC0_HIGHDRC_EXPAND_RELEASE_HOLD_SHIFT  16
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF6_DAC0_HIGHDRC_EXPAND_RELEASE_HOLD_MASK   0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF7       0x0298
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF7_DAC0_HIGHDRC_EXPAND_ATTACK_RATE_SHIFT   0
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF7_DAC0_HIGHDRC_EXPAND_ATTACK_RATE_MASK    0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF7_DAC0_HIGHDRC_EXPAND_RELEASE_RATE_SHIFT  16
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF7_DAC0_HIGHDRC_EXPAND_RELEASE_RATE_MASK   0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF8       0x029c
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF8_DAC0_HIGHDRC_LIMITER_SHIFT              0
#define AUD_IF_AUDIF_DAC0_MBDRC_HIGHDRC_COEF8_DAC0_HIGHDRC_LIMITER_MASK               0x3fffffff
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF0       0x02a0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF0_DAC0_POSTDRC_DP_T_MODE_SHIFT            4
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF0_DAC0_POSTDRC_DP_T_MODE_MASK             0x00000010
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF0_DAC0_POSTDRC_DP_T_RISE_SHIFT            16
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF0_DAC0_POSTDRC_DP_T_RISE_MASK             0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF1       0x02a4
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF1_DAC0_POSTDRC_DP_T_FALL_SHIFT            0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF1_DAC0_POSTDRC_DP_T_FALL_MASK             0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF1_DAC0_POSTDRC_COMPRESS_LIMIT_SHIFT       16
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF1_DAC0_POSTDRC_COMPRESS_LIMIT_MASK        0x0fff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF2       0x02a8
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF2_DAC0_POSTDRC_COMPRESS_THRESHOLD_SHIFT   0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF2_DAC0_POSTDRC_COMPRESS_THRESHOLD_MASK    0x00000fff
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF2_DAC0_POSTDRC_COMPRESS_RATIO_SHIFT       16
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF2_DAC0_POSTDRC_COMPRESS_RATIO_MASK        0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF3       0x02ac
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF3_DAC0_POSTDRC_COMPRESS_HOLD_SHIFT        0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF3_DAC0_POSTDRC_COMPRESS_HOLD_MASK         0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF3_DAC0_POSTDRC_COMPRESS_ATTACK_RATE_SHIFT 16
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF3_DAC0_POSTDRC_COMPRESS_ATTACK_RATE_MASK  0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF4       0x02b0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF4_DAC0_POSTDRC_COMPRESS_RELEASE_RATE_SHIFT 0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF4_DAC0_POSTDRC_COMPRESS_RELEASE_RATE_MASK  0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF4_DAC0_POSTDRC_EXPAND_LIMIT_SHIFT         16
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF4_DAC0_POSTDRC_EXPAND_LIMIT_MASK          0x0fff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF5       0x02b4
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF5_DAC0_POSTDRC_EXPAND_THRESHOLD_SHIFT     0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF5_DAC0_POSTDRC_EXPAND_THRESHOLD_MASK      0x00000fff
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF5_DAC0_POSTDRC_EXPAND_RATIO_SHIFT         16
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF5_DAC0_POSTDRC_EXPAND_RATIO_MASK          0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF6       0x02b8
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF6_DAC0_POSTDRC_EXPAND_HOLD_SHIFT          0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF6_DAC0_POSTDRC_EXPAND_HOLD_MASK           0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF6_DAC0_POSTDRC_EXPAND_RELEASE_HOLD_SHIFT  16
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF6_DAC0_POSTDRC_EXPAND_RELEASE_HOLD_MASK   0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF7       0x02bc
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF7_DAC0_POSTDRC_EXPAND_ATTACK_RATE_SHIFT   0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF7_DAC0_POSTDRC_EXPAND_ATTACK_RATE_MASK    0x0000ffff
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF7_DAC0_POSTDRC_EXPAND_RELEASE_RATE_SHIFT  16
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF7_DAC0_POSTDRC_EXPAND_RELEASE_RATE_MASK   0xffff0000
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF8       0x02c0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF8_DAC0_POSTDRC_LIMITER_SHIFT              0
#define AUD_IF_AUDIF_DAC0_MBDRC_POSTDRC_COEF8_DAC0_POSTDRC_LIMITER_MASK               0x03ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG0                0x02c4
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG0_DAC1_MBDRC_SW_SHIFT                              0
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG0_DAC1_MBDRC_SW_MASK                               0x00000001
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG0_DAC1_MBDRC_MULTI_BANDS_SW_SHIFT                  4
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG0_DAC1_MBDRC_MULTI_BANDS_SW_MASK                   0x00000010
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG0_DAC1_MBDRC_LOW_PRE_GAIN_SHIFT                    16
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG0_DAC1_MBDRC_LOW_PRE_GAIN_MASK                     0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG1                0x02c8
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG1_DAC1_MBDRC_MID_PRE_GAIN_SHIFT                    0
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG1_DAC1_MBDRC_MID_PRE_GAIN_MASK                     0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG1_DAC1_MBDRC_HIGH_PRE_GAIN_SHIFT                   16
#define AUD_IF_AUDIF_DAC1_MBDRC_CFG1_DAC1_MBDRC_HIGH_PRE_GAIN_MASK                    0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF0        0x02cc
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF0_DAC1_MBDRC_LOW_LP_COEF1_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF0_DAC1_MBDRC_LOW_LP_COEF1_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF1        0x02d0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF1_DAC1_MBDRC_LOW_LP_COEF2_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF1_DAC1_MBDRC_LOW_LP_COEF2_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF2        0x02d4
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF2_DAC1_MBDRC_LOW_LP_COEF3_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF2_DAC1_MBDRC_LOW_LP_COEF3_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF3        0x02d8
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF3_DAC1_MBDRC_LOW_LP_COEF4_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF3_DAC1_MBDRC_LOW_LP_COEF4_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF4        0x02dc
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF4_DAC1_MBDRC_LOW_LP_COEF5_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_LP_COEF4_DAC1_MBDRC_LOW_LP_COEF5_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF0        0x02e0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF0_DAC1_MBDRC_LOW_HP_COEF1_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF0_DAC1_MBDRC_LOW_HP_COEF1_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF1        0x02e4
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF1_DAC1_MBDRC_LOW_HP_COEF2_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF1_DAC1_MBDRC_LOW_HP_COEF2_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF2        0x02e8
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF2_DAC1_MBDRC_LOW_HP_COEF3_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF2_DAC1_MBDRC_LOW_HP_COEF3_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF3        0x02ec
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF3_DAC1_MBDRC_LOW_HP_COEF4_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF3_DAC1_MBDRC_LOW_HP_COEF4_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF4        0x02f0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF4_DAC1_MBDRC_LOW_HP_COEF5_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOW_HP_COEF4_DAC1_MBDRC_LOW_HP_COEF5_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF0        0x02f4
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF0_DAC1_MBDRC_MID_LP_COEF1_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF0_DAC1_MBDRC_MID_LP_COEF1_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF1        0x02f8
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF1_DAC1_MBDRC_MID_LP_COEF2_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF1_DAC1_MBDRC_MID_LP_COEF2_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF2        0x02fc
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF2_DAC1_MBDRC_MID_LP_COEF3_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF2_DAC1_MBDRC_MID_LP_COEF3_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF3        0x0300
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF3_DAC1_MBDRC_MID_LP_COEF4_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF3_DAC1_MBDRC_MID_LP_COEF4_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF4        0x0304
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF4_DAC1_MBDRC_MID_LP_COEF5_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_LP_COEF4_DAC1_MBDRC_MID_LP_COEF5_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF0        0x0308
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF0_DAC1_MBDRC_MID_HP_COEF1_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF0_DAC1_MBDRC_MID_HP_COEF1_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF1        0x030c
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF1_DAC1_MBDRC_MID_HP_COEF2_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF1_DAC1_MBDRC_MID_HP_COEF2_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF2        0x0310
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF2_DAC1_MBDRC_MID_HP_COEF3_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF2_DAC1_MBDRC_MID_HP_COEF3_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF3        0x0314
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF3_DAC1_MBDRC_MID_HP_COEF4_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF3_DAC1_MBDRC_MID_HP_COEF4_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF4        0x0318
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF4_DAC1_MBDRC_MID_HP_COEF5_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MID_HP_COEF4_DAC1_MBDRC_MID_HP_COEF5_MASK             0x00ffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF0        0x031c
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF0_DAC1_LOWDRC_DP_T_MODE_SHIFT              4
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF0_DAC1_LOWDRC_DP_T_MODE_MASK               0x00000010
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF0_DAC1_LOWDRC_DP_T_RISE_SHIFT              16
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF0_DAC1_LOWDRC_DP_T_RISE_MASK               0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF1        0x0320
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF1_DAC1_LOWDRC_DP_T_FALL_SHIFT              0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF1_DAC1_LOWDRC_DP_T_FALL_MASK               0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF1_DAC1_LOWDRC_COMPRESS_LIMIT_SHIFT         16
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF1_DAC1_LOWDRC_COMPRESS_LIMIT_MASK          0x0fff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF2        0x0324
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF2_DAC1_LOWDRC_COMPRESS_THRESHOLD_SHIFT     0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF2_DAC1_LOWDRC_COMPRESS_THRESHOLD_MASK      0x00000fff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF2_DAC1_LOWDRC_COMPRESS_RATIO_SHIFT         16
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF2_DAC1_LOWDRC_COMPRESS_RATIO_MASK          0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF3        0x0328
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF3_DAC1_LOWDRC_COMPRESS_HOLD_SHIFT          0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF3_DAC1_LOWDRC_COMPRESS_HOLD_MASK           0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF3_DAC1_LOWDRC_COMPRESS_ATTACK_RATE_SHIFT   16
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF3_DAC1_LOWDRC_COMPRESS_ATTACK_RATE_MASK    0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF4        0x032c
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF4_DAC1_LOWDRC_COMPRESS_RELEASE_RATE_SHIFT  0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF4_DAC1_LOWDRC_COMPRESS_RELEASE_RATE_MASK   0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF4_DAC1_LOWDRC_EXPAND_LIMIT_SHIFT           16
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF4_DAC1_LOWDRC_EXPAND_LIMIT_MASK            0x0fff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF5        0x0330
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF5_DAC1_LOWDRC_EXPAND_THRESHOLD_SHIFT       0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF5_DAC1_LOWDRC_EXPAND_THRESHOLD_MASK        0x00000fff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF5_DAC1_LOWDRC_EXPAND_RATIO_SHIFT           16
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF5_DAC1_LOWDRC_EXPAND_RATIO_MASK            0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF6        0x0334
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF6_DAC1_LOWDRC_EXPAND_HOLD_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF6_DAC1_LOWDRC_EXPAND_HOLD_MASK             0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF6_DAC1_LOWDRC_EXPAND_RELEASE_HOLD_SHIFT    16
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF6_DAC1_LOWDRC_EXPAND_RELEASE_HOLD_MASK     0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF7        0x0338
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF7_DAC1_LOWDRC_EXPAND_ATTACK_RATE_SHIFT     0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF7_DAC1_LOWDRC_EXPAND_ATTACK_RATE_MASK      0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF7_DAC1_LOWDRC_EXPAND_RELEASE_RATE_SHIFT    16
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF7_DAC1_LOWDRC_EXPAND_RELEASE_RATE_MASK     0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF8        0x033c
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF8_DAC1_LOWDRC_LIMITER_SHIFT                0
#define AUD_IF_AUDIF_DAC1_MBDRC_LOWDRC_COEF8_DAC1_LOWDRC_LIMITER_MASK                 0x3fffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF0        0x0340
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF0_DAC1_MIDDRC_DP_T_MODE_SHIFT              4
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF0_DAC1_MIDDRC_DP_T_MODE_MASK               0x00000010
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF0_DAC1_MIDDRC_DP_T_RISE_SHIFT              16
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF0_DAC1_MIDDRC_DP_T_RISE_MASK               0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF1        0x0344
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF1_DAC1_MIDDRC_DP_T_FALL_SHIFT              0
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF1_DAC1_MIDDRC_DP_T_FALL_MASK               0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF1_DAC1_MIDDRC_COMPRESS_LIMIT_SHIFT         16
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF1_DAC1_MIDDRC_COMPRESS_LIMIT_MASK          0x0fff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF2        0x0348
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF2_DAC1_MIDDRC_COMPRESS_THRESHOLD_SHIFT     0
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF2_DAC1_MIDDRC_COMPRESS_THRESHOLD_MASK      0x00000fff
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF2_DAC1_MIDDRC_COMPRESS_RATIO_SHIFT         16
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF2_DAC1_MIDDRC_COMPRESS_RATIO_MASK          0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF3        0x034c
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF3_DAC1_MIDDRC_COMPRESS_HOLD_SHIFT          0
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF3_DAC1_MIDDRC_COMPRESS_HOLD_MASK           0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF3_DAC1_MIDDRC_COMPRESS_ATTACK_RATE_SHIFT   16
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF3_DAC1_MIDDRC_COMPRESS_ATTACK_RATE_MASK    0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF4        0x0350
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF4_DAC1_MIDDRC_COMPRESS_RELEASE_RATE_SHIFT  0
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF4_DAC1_MIDDRC_COMPRESS_RELEASE_RATE_MASK   0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF4_DAC1_MIDDRC_EXPAND_LIMIT_SHIFT           16
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF4_DAC1_MIDDRC_EXPAND_LIMIT_MASK            0x0fff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF5        0x0354
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF5_DAC1_MIDDRC_EXPAND_THRESHOLD_SHIFT       0
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF5_DAC1_MIDDRC_EXPAND_THRESHOLD_MASK        0x00000fff
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF5_DAC1_MIDDRC_EXPAND_RATIO_SHIFT           16
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF5_DAC1_MIDDRC_EXPAND_RATIO_MASK            0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF6        0x0358
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF6_DAC1_MIDDRC_EXPAND_HOLD_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF6_DAC1_MIDDRC_EXPAND_HOLD_MASK             0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF6_DAC1_MIDDRC_EXPAND_RELEASE_HOLD_SHIFT    16
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF6_DAC1_MIDDRC_EXPAND_RELEASE_HOLD_MASK     0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF7        0x035c
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF7_DAC1_MIDDRC_EXPAND_ATTACK_RATE_SHIFT     0
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF7_DAC1_MIDDRC_EXPAND_ATTACK_RATE_MASK      0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF7_DAC1_MIDDRC_EXPAND_RELEASE_RATE_SHIFT    16
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF7_DAC1_MIDDRC_EXPAND_RELEASE_RATE_MASK     0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF8        0x0360
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF8_DAC1_MIDDRC_LIMITER_SHIFT                0
#define AUD_IF_AUDIF_DAC1_MBDRC_MIDDRC_COEF8_DAC1_MIDDRC_LIMITER_MASK                 0x3fffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF0       0x0364
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF0_DAC1_HIGHDRC_DP_T_MODE_SHIFT            4
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF0_DAC1_HIGHDRC_DP_T_MODE_MASK             0x00000010
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF0_DAC1_HIGHDRC_DP_T_RISE_SHIFT            16
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF0_DAC1_HIGHDRC_DP_T_RISE_MASK             0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF1       0x0368
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF1_DAC1_HIGHDRC_DP_T_FALL_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF1_DAC1_HIGHDRC_DP_T_FALL_MASK             0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF1_DAC1_HIGHDRC_COMPRESS_LIMIT_SHIFT       16
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF1_DAC1_HIGHDRC_COMPRESS_LIMIT_MASK        0x0fff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF2       0x036c
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF2_DAC1_HIGHDRC_COMPRESS_THRESHOLD_SHIFT   0
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF2_DAC1_HIGHDRC_COMPRESS_THRESHOLD_MASK    0x00000fff
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF2_DAC1_HIGHDRC_COMPRESS_RATIO_SHIFT       16
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF2_DAC1_HIGHDRC_COMPRESS_RATIO_MASK        0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF3       0x0370
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF3_DAC1_HIGHDRC_COMPRESS_HOLD_SHIFT        0
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF3_DAC1_HIGHDRC_COMPRESS_HOLD_MASK         0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF3_DAC1_HIGHDRC_COMPRESS_ATTACK_RATE_SHIFT 16
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF3_DAC1_HIGHDRC_COMPRESS_ATTACK_RATE_MASK  0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF4       0x0374
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF4_DAC1_HIGHDRC_COMPRESS_RELEASE_RATE_SHIFT 0
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF4_DAC1_HIGHDRC_COMPRESS_RELEASE_RATE_MASK  0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF4_DAC1_HIGHDRC_EXPAND_LIMIT_SHIFT         16
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF4_DAC1_HIGHDRC_EXPAND_LIMIT_MASK          0x0fff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF5       0x0378
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF5_DAC1_HIGHDRC_EXPAND_THRESHOLD_SHIFT     0
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF5_DAC1_HIGHDRC_EXPAND_THRESHOLD_MASK      0x00000fff
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF5_DAC1_HIGHDRC_EXPAND_RATIO_SHIFT         16
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF5_DAC1_HIGHDRC_EXPAND_RATIO_MASK          0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF6       0x037c
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF6_DAC1_HIGHDRC_EXPAND_HOLD_SHIFT          0
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF6_DAC1_HIGHDRC_EXPAND_HOLD_MASK           0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF6_DAC1_HIGHDRC_EXPAND_RELEASE_HOLD_SHIFT  16
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF6_DAC1_HIGHDRC_EXPAND_RELEASE_HOLD_MASK   0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF7       0x0380
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF7_DAC1_HIGHDRC_EXPAND_ATTACK_RATE_SHIFT   0
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF7_DAC1_HIGHDRC_EXPAND_ATTACK_RATE_MASK    0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF7_DAC1_HIGHDRC_EXPAND_RELEASE_RATE_SHIFT  16
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF7_DAC1_HIGHDRC_EXPAND_RELEASE_RATE_MASK   0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF8       0x0384
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF8_DAC1_HIGHDRC_LIMITER_SHIFT              0
#define AUD_IF_AUDIF_DAC1_MBDRC_HIGHDRC_COEF8_DAC1_HIGHDRC_LIMITER_MASK               0x3fffffff
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF0       0x0388
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF0_DAC1_POSTDRC_DP_T_MODE_SHIFT            4
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF0_DAC1_POSTDRC_DP_T_MODE_MASK             0x00000010
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF0_DAC1_POSTDRC_DP_T_RISE_SHIFT            16
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF0_DAC1_POSTDRC_DP_T_RISE_MASK             0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF1       0x038c
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF1_DAC1_POSTDRC_DP_T_FALL_SHIFT            0
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF1_DAC1_POSTDRC_DP_T_FALL_MASK             0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF1_DAC1_POSTDRC_COMPRESS_LIMIT_SHIFT       16
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF1_DAC1_POSTDRC_COMPRESS_LIMIT_MASK        0x0fff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF2       0x0390
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF2_DAC1_POSTDRC_COMPRESS_THRESHOLD_SHIFT   0
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF2_DAC1_POSTDRC_COMPRESS_THRESHOLD_MASK    0x00000fff
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF2_DAC1_POSTDRC_COMPRESS_RATIO_SHIFT       16
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF2_DAC1_POSTDRC_COMPRESS_RATIO_MASK        0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF3       0x0394
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF3_DAC1_POSTDRC_COMPRESS_HOLD_SHIFT        0
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF3_DAC1_POSTDRC_COMPRESS_HOLD_MASK         0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF3_DAC1_POSTDRC_COMPRESS_ATTACK_RATE_SHIFT 16
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF3_DAC1_POSTDRC_COMPRESS_ATTACK_RATE_MASK  0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF4       0x0398
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF4_DAC1_POSTDRC_COMPRESS_RELEASE_RATE_SHIFT 0
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF4_DAC1_POSTDRC_COMPRESS_RELEASE_RATE_MASK  0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF4_DAC1_POSTDRC_EXPAND_LIMIT_SHIFT         16
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF4_DAC1_POSTDRC_EXPAND_LIMIT_MASK          0x0fff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF5       0x039c
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF5_DAC1_POSTDRC_EXPAND_THRESHOLD_SHIFT     0
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF5_DAC1_POSTDRC_EXPAND_THRESHOLD_MASK      0x00000fff
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF5_DAC1_POSTDRC_EXPAND_RATIO_SHIFT         16
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF5_DAC1_POSTDRC_EXPAND_RATIO_MASK          0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF6       0x03a0
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF6_DAC1_POSTDRC_EXPAND_HOLD_SHIFT          0
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF6_DAC1_POSTDRC_EXPAND_HOLD_MASK           0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF6_DAC1_POSTDRC_EXPAND_RELEASE_HOLD_SHIFT  16
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF6_DAC1_POSTDRC_EXPAND_RELEASE_HOLD_MASK   0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF7       0x03a4
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF7_DAC1_POSTDRC_EXPAND_ATTACK_RATE_SHIFT   0
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF7_DAC1_POSTDRC_EXPAND_ATTACK_RATE_MASK    0x0000ffff
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF7_DAC1_POSTDRC_EXPAND_RELEASE_RATE_SHIFT  16
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF7_DAC1_POSTDRC_EXPAND_RELEASE_RATE_MASK   0xffff0000
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF8       0x03a8
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF8_DAC1_POSTDRC_LIMITER_SHIFT              0
#define AUD_IF_AUDIF_DAC1_MBDRC_POSTDRC_COEF8_DAC1_POSTDRC_LIMITER_MASK               0x03ffffff
#define AUD_IF_AUDIF_DAC_LIMITER_THD                0x03ac
#define AUD_IF_AUDIF_DAC_LIMITER_THD_LIMITER0_TH_SET_SHIFT                            0
#define AUD_IF_AUDIF_DAC_LIMITER_THD_LIMITER0_TH_SET_MASK                             0x000000ff
#define AUD_IF_AUDIF_DAC_LIMITER_THD_LIMITER1_TH_SET_SHIFT                            8
#define AUD_IF_AUDIF_DAC_LIMITER_THD_LIMITER1_TH_SET_MASK                             0x0000ff00
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG                 0x03b0
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC0_MUX_L_SHIFT                                  0
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC0_MUX_L_MASK                                   0x00000003
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC0_MUX_R_SHIFT                                  4
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC0_MUX_R_MASK                                   0x00000030
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC1_MUX_L_SHIFT                                  8
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC1_MUX_L_MASK                                   0x00000300
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC1_MUX_R_SHIFT                                  12
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC1_MUX_R_MASK                                   0x00003000
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC0_L_ADDST_SEL_SHIFT                            16
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC0_L_ADDST_SEL_MASK                             0x00030000
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC0_R_ADDST_SEL_SHIFT                            20
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC0_R_ADDST_SEL_MASK                             0x00300000
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC1_L_ADDST_SEL_SHIFT                            24
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC1_L_ADDST_SEL_MASK                             0x03000000
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC1_R_ADDST_SEL_SHIFT                            28
#define AUD_IF_AUDIF_DAC_OUTPUT_CFG_DAC1_R_ADDST_SEL_MASK                             0x30000000
#define AUD_IF_AUDIF_IIS_TX_CFG0                    0x03b4
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S0_SLOT01_TX_SEL_SHIFT                             0
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S0_SLOT01_TX_SEL_MASK                              0x00000007
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S1_SLOT01_TX_SEL_SHIFT                             4
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S1_SLOT01_TX_SEL_MASK                              0x00000070
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S2_SLOT01_TX_SEL_SHIFT                             8
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S2_SLOT01_TX_SEL_MASK                              0x00000700
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S3_SLOT01_TX_SEL_SHIFT                             12
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S3_SLOT01_TX_SEL_MASK                              0x00007000
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S4_SLOT01_TX_SEL_SHIFT                             16
#define AUD_IF_AUDIF_IIS_TX_CFG0_I2S4_SLOT01_TX_SEL_MASK                              0x00070000
#define AUD_IF_AUDIF_IIS_TX_CFG1                    0x03b8
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S0_SLOT23_TX_SEL_SHIFT                             0
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S0_SLOT23_TX_SEL_MASK                              0x00000007
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S1_SLOT23_TX_SEL_SHIFT                             4
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S1_SLOT23_TX_SEL_MASK                              0x00000070
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S2_SLOT23_TX_SEL_SHIFT                             8
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S2_SLOT23_TX_SEL_MASK                              0x00000700
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S3_SLOT23_TX_SEL_SHIFT                             12
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S3_SLOT23_TX_SEL_MASK                              0x00007000
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S4_SLOT23_TX_SEL_SHIFT                             16
#define AUD_IF_AUDIF_IIS_TX_CFG1_I2S4_SLOT23_TX_SEL_MASK                              0x00070000
#define AUD_IF_AUDIF_IIS_SLOT_EN0                   0x03bc
#define AUD_IF_AUDIF_IIS_SLOT_EN0_I2S0_SLOT_EN_SHIFT                                  0
#define AUD_IF_AUDIF_IIS_SLOT_EN0_I2S0_SLOT_EN_MASK                                   0x0000000f
#define AUD_IF_AUDIF_IIS_SLOT_EN0_I2S1_SLOT_EN_SHIFT                                  8
#define AUD_IF_AUDIF_IIS_SLOT_EN0_I2S1_SLOT_EN_MASK                                   0x00000f00
#define AUD_IF_AUDIF_IIS_SLOT_EN0_I2S2_SLOT_EN_SHIFT                                  16
#define AUD_IF_AUDIF_IIS_SLOT_EN0_I2S2_SLOT_EN_MASK                                   0x000f0000
#define AUD_IF_AUDIF_IIS_SLOT_EN0_I2S3_SLOT_EN_SHIFT                                  24
#define AUD_IF_AUDIF_IIS_SLOT_EN0_I2S3_SLOT_EN_MASK                                   0x0f000000
#define AUD_IF_AUDIF_IIS_SLOT_EN1                   0x03c0
#define AUD_IF_AUDIF_IIS_SLOT_EN1_I2S4_SLOT_EN_SHIFT                                  0
#define AUD_IF_AUDIF_IIS_SLOT_EN1_I2S4_SLOT_EN_MASK                                   0x0000000f
#define AUD_IF_AUDIF_IIS_FORMAT_CFG                 0x03c4
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S0_FORMAT_SHIFT                                 0
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S0_FORMAT_MASK                                  0x00000001
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S1_FORMAT_SHIFT                                 4
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S1_FORMAT_MASK                                  0x00000010
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S2_FORMAT_SHIFT                                 8
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S2_FORMAT_MASK                                  0x00000100
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S3_FORMAT_SHIFT                                 12
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S3_FORMAT_MASK                                  0x00001000
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S4_FORMAT_SHIFT                                 16
#define AUD_IF_AUDIF_IIS_FORMAT_CFG_I2S4_FORMAT_MASK                                  0x00010000
#define AUD_IF_AUDIF_ADC_IIS_CFG0                   0x03c8
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC0_L_I2S_IDX_SEL_SHIFT                            0
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC0_L_I2S_IDX_SEL_MASK                             0x00000007
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC0_L_I2S_CHN_SEL_SHIFT                            4
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC0_L_I2S_CHN_SEL_MASK                             0x00000070
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC0_R_I2S_IDX_SEL_SHIFT                            8
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC0_R_I2S_IDX_SEL_MASK                             0x00000700
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC0_R_I2S_CHN_SEL_SHIFT                            12
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC0_R_I2S_CHN_SEL_MASK                             0x00007000
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC1_L_I2S_IDX_SEL_SHIFT                            16
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC1_L_I2S_IDX_SEL_MASK                             0x00070000
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC1_L_I2S_CHN_SEL_SHIFT                            20
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC1_L_I2S_CHN_SEL_MASK                             0x00700000
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC1_R_I2S_IDX_SEL_SHIFT                            24
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC1_R_I2S_IDX_SEL_MASK                             0x07000000
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC1_R_I2S_CHN_SEL_SHIFT                            28
#define AUD_IF_AUDIF_ADC_IIS_CFG0_ADC1_R_I2S_CHN_SEL_MASK                             0x70000000
#define AUD_IF_AUDIF_ADC_IIS_CFG1                   0x03cc
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC2_L_I2S_IDX_SEL_SHIFT                            0
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC2_L_I2S_IDX_SEL_MASK                             0x00000007
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC2_L_I2S_CHN_SEL_SHIFT                            4
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC2_L_I2S_CHN_SEL_MASK                             0x00000070
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC2_R_I2S_IDX_SEL_SHIFT                            8
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC2_R_I2S_IDX_SEL_MASK                             0x00000700
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC2_R_I2S_CHN_SEL_SHIFT                            12
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC2_R_I2S_CHN_SEL_MASK                             0x00007000
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC3_L_I2S_IDX_SEL_SHIFT                            16
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC3_L_I2S_IDX_SEL_MASK                             0x00070000
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC3_L_I2S_CHN_SEL_SHIFT                            20
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC3_L_I2S_CHN_SEL_MASK                             0x00700000
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC3_R_I2S_IDX_SEL_SHIFT                            24
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC3_R_I2S_IDX_SEL_MASK                             0x07000000
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC3_R_I2S_CHN_SEL_SHIFT                            28
#define AUD_IF_AUDIF_ADC_IIS_CFG1_ADC3_R_I2S_CHN_SEL_MASK                             0x70000000
#define AUD_IF_AUDIF_ADC_IIS_CFG2                   0x03d0
#define AUD_IF_AUDIF_ADC_IIS_CFG2_ADC4_I2S_IDX_SEL_SHIFT                              0
#define AUD_IF_AUDIF_ADC_IIS_CFG2_ADC4_I2S_IDX_SEL_MASK                               0x00000007
#define AUD_IF_AUDIF_ADC_IIS_CFG2_ADC4_I2S_CHN_SEL_SHIFT                              4
#define AUD_IF_AUDIF_ADC_IIS_CFG2_ADC4_I2S_CHN_SEL_MASK                               0x00000070
#define AUD_IF_AUDIF_ADC_MUX_CFG                    0x03d4
#define AUD_IF_AUDIF_ADC_MUX_CFG_ADC0_DATA_SEL_SHIFT                                  0
#define AUD_IF_AUDIF_ADC_MUX_CFG_ADC0_DATA_SEL_MASK                                   0x00000007
#define AUD_IF_AUDIF_ADC_MUX_CFG_ADC1_DATA_SEL_SHIFT                                  4
#define AUD_IF_AUDIF_ADC_MUX_CFG_ADC1_DATA_SEL_MASK                                   0x00000070
#define AUD_IF_AUDIF_ADC_MUX_CFG_ADC2_DATA_SEL_SHIFT                                  8
#define AUD_IF_AUDIF_ADC_MUX_CFG_ADC2_DATA_SEL_MASK                                   0x00000700
#define AUD_IF_AUDIF_ADC_MUX_CFG_ADC3_DATA_SEL_SHIFT                                  12
#define AUD_IF_AUDIF_ADC_MUX_CFG_ADC3_DATA_SEL_MASK                                   0x00007000
#define AUD_IF_AUDIF_ST0_CFG0                       0x03d8
#define AUD_IF_AUDIF_ST0_CFG0_ST0_EN_SHIFT                                            0
#define AUD_IF_AUDIF_ST0_CFG0_ST0_EN_MASK                                             0x00000001
#define AUD_IF_AUDIF_ST0_CFG0_ST0_MUX_AD_SEL_SHIFT                                    4
#define AUD_IF_AUDIF_ST0_CFG0_ST0_MUX_AD_SEL_MASK                                     0x00000030
#define AUD_IF_AUDIF_ST0_CFG0_ST0_MUX_CHN_SEL_SHIFT                                   8
#define AUD_IF_AUDIF_ST0_CFG0_ST0_MUX_CHN_SEL_MASK                                    0x00000300
#define AUD_IF_AUDIF_ST0_CFG0_ST0_HPF_EN_SHIFT                                        12
#define AUD_IF_AUDIF_ST0_CFG0_ST0_HPF_EN_MASK                                         0x00001000
#define AUD_IF_AUDIF_ST0_CFG0_ST0_HPF_N_SHIFT                                         16
#define AUD_IF_AUDIF_ST0_CFG0_ST0_HPF_N_MASK                                          0x000f0000
#define AUD_IF_AUDIF_ST0_CFG0_ST0_NG_EN_SHIFT                                         24
#define AUD_IF_AUDIF_ST0_CFG0_ST0_NG_EN_MASK                                          0x01000000
#define AUD_IF_AUDIF_ST0_CFG1                       0x03dc
#define AUD_IF_AUDIF_ST0_CFG1_ST0_NG_OPEN_T_SHIFT                                     0
#define AUD_IF_AUDIF_ST0_CFG1_ST0_NG_OPEN_T_MASK                                      0x00ffffff
#define AUD_IF_AUDIF_ST0_CFG2                       0x03e0
#define AUD_IF_AUDIF_ST0_CFG2_ST0_NG_CLOSE_T_SHIFT                                    0
#define AUD_IF_AUDIF_ST0_CFG2_ST0_NG_CLOSE_T_MASK                                     0x00ffffff
#define AUD_IF_AUDIF_ST0_CFG3                       0x03e4
#define AUD_IF_AUDIF_ST0_CFG3_ST0_NG_RATIO_CUT_SHIFT                                  0
#define AUD_IF_AUDIF_ST0_CFG3_ST0_NG_RATIO_CUT_MASK                                   0x00ffffff
#define AUD_IF_AUDIF_ST0_CFG3_ST0_DG_SHIFT                                            24
#define AUD_IF_AUDIF_ST0_CFG3_ST0_DG_MASK                                             0xff000000
#define AUD_IF_AUDIF_ST1_CFG0                       0x03e8
#define AUD_IF_AUDIF_ST1_CFG0_ST1_EN_SHIFT                                            0
#define AUD_IF_AUDIF_ST1_CFG0_ST1_EN_MASK                                             0x00000001
#define AUD_IF_AUDIF_ST1_CFG0_ST1_MUX_AD_SEL_SHIFT                                    4
#define AUD_IF_AUDIF_ST1_CFG0_ST1_MUX_AD_SEL_MASK                                     0x00000030
#define AUD_IF_AUDIF_ST1_CFG0_ST1_MUX_CHN_SEL_SHIFT                                   8
#define AUD_IF_AUDIF_ST1_CFG0_ST1_MUX_CHN_SEL_MASK                                    0x00000300
#define AUD_IF_AUDIF_ST1_CFG0_ST1_HPF_EN_SHIFT                                        12
#define AUD_IF_AUDIF_ST1_CFG0_ST1_HPF_EN_MASK                                         0x00001000
#define AUD_IF_AUDIF_ST1_CFG0_ST1_HPF_N_SHIFT                                         16
#define AUD_IF_AUDIF_ST1_CFG0_ST1_HPF_N_MASK                                          0x000f0000
#define AUD_IF_AUDIF_ST1_CFG0_ST1_NG_EN_SHIFT                                         24
#define AUD_IF_AUDIF_ST1_CFG0_ST1_NG_EN_MASK                                          0x01000000
#define AUD_IF_AUDIF_ST1_CFG1                       0x03ec
#define AUD_IF_AUDIF_ST1_CFG1_ST1_NG_OPEN_T_SHIFT                                     0
#define AUD_IF_AUDIF_ST1_CFG1_ST1_NG_OPEN_T_MASK                                      0x00ffffff
#define AUD_IF_AUDIF_ST1_CFG2                       0x03f0
#define AUD_IF_AUDIF_ST1_CFG2_ST1_NG_CLOSE_T_SHIFT                                    0
#define AUD_IF_AUDIF_ST1_CFG2_ST1_NG_CLOSE_T_MASK                                     0x00ffffff
#define AUD_IF_AUDIF_ST1_CFG3                       0x03f4
#define AUD_IF_AUDIF_ST1_CFG3_ST1_NG_RATIO_CUT_SHIFT                                  0
#define AUD_IF_AUDIF_ST1_CFG3_ST1_NG_RATIO_CUT_MASK                                   0x00ffffff
#define AUD_IF_AUDIF_ST1_CFG3_ST1_DG_SHIFT                                            24
#define AUD_IF_AUDIF_ST1_CFG3_ST1_DG_MASK                                             0xff000000
#define AUD_IF_AUDIF_ST_DG_STP                      0x03f8
#define AUD_IF_AUDIF_ST_DG_STP_ST_DG_STP_SHIFT                                        0
#define AUD_IF_AUDIF_ST_DG_STP_ST_DG_STP_MASK                                         0x000001ff
#define AUD_IF_AUDIF_ADC_SRC_CFG0                   0x03fc
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC0_SRC_SW_SHIFT                                   0
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC0_SRC_SW_MASK                                    0x00000001
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC0_SRC_MODE_SHIFT                                 4
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC0_SRC_MODE_MASK                                  0x000000f0
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC1_SRC_SW_SHIFT                                   8
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC1_SRC_SW_MASK                                    0x00000100
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC1_SRC_MODE_SHIFT                                 12
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC1_SRC_MODE_MASK                                  0x0000f000
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC1_BT_SRC_SW_SHIFT                                16
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC1_BT_SRC_SW_MASK                                 0x00010000
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC1_BT_SRC_MODE_SHIFT                              20
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC1_BT_SRC_MODE_MASK                               0x00300000
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC2_SRC_SW_SHIFT                                   24
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC2_SRC_SW_MASK                                    0x01000000
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC2_SRC_MODE_SHIFT                                 28
#define AUD_IF_AUDIF_ADC_SRC_CFG0_ADC2_SRC_MODE_MASK                                  0xf0000000
#define AUD_IF_AUDIF_ADC_SRC_CFG1                   0x0400
#define AUD_IF_AUDIF_ADC_SRC_CFG1_ADC3_SRC_SW_SHIFT                                   0
#define AUD_IF_AUDIF_ADC_SRC_CFG1_ADC3_SRC_SW_MASK                                    0x00000001
#define AUD_IF_AUDIF_ADC_SRC_CFG1_ADC3_SRC_MODE_SHIFT                                 4
#define AUD_IF_AUDIF_ADC_SRC_CFG1_ADC3_SRC_MODE_MASK                                  0x000000f0
#define AUD_IF_AUDIF_ADC_DG_STP                     0x0404
#define AUD_IF_AUDIF_ADC_DG_STP_ADC_DG_STP_SHIFT                                      0
#define AUD_IF_AUDIF_ADC_DG_STP_ADC_DG_STP_MASK                                       0x000001ff
#define AUD_IF_AUDIF_ADC0_HPF_CFG                   0x0408
#define AUD_IF_AUDIF_ADC0_HPF_CFG_ADC0_HPF_EN_SHIFT                                   0
#define AUD_IF_AUDIF_ADC0_HPF_CFG_ADC0_HPF_EN_MASK                                    0x00000001
#define AUD_IF_AUDIF_ADC0_HPF_CFG_ADC0_L_HPF_N_SHIFT                                  16
#define AUD_IF_AUDIF_ADC0_HPF_CFG_ADC0_L_HPF_N_MASK                                   0x000f0000
#define AUD_IF_AUDIF_ADC0_HPF_CFG_ADC0_R_HPF_N_SHIFT                                  24
#define AUD_IF_AUDIF_ADC0_HPF_CFG_ADC0_R_HPF_N_MASK                                   0x0f000000
#define AUD_IF_AUDIF_ADC0_DG_CFG                    0x040c
#define AUD_IF_AUDIF_ADC0_DG_CFG_ADC0_DG_EN_SHIFT                                     0
#define AUD_IF_AUDIF_ADC0_DG_CFG_ADC0_DG_EN_MASK                                      0x00000001
#define AUD_IF_AUDIF_ADC0_DG_CFG_ADC0_L_DG_SHIFT                                      16
#define AUD_IF_AUDIF_ADC0_DG_CFG_ADC0_L_DG_MASK                                       0x00ff0000
#define AUD_IF_AUDIF_ADC0_DG_CFG_ADC0_R_DG_SHIFT                                      24
#define AUD_IF_AUDIF_ADC0_DG_CFG_ADC0_R_DG_MASK                                       0xff000000
#define AUD_IF_AUDIF_ADC1_HPF_CFG                   0x0410
#define AUD_IF_AUDIF_ADC1_HPF_CFG_ADC1_HPF_EN_SHIFT                                   0
#define AUD_IF_AUDIF_ADC1_HPF_CFG_ADC1_HPF_EN_MASK                                    0x00000001
#define AUD_IF_AUDIF_ADC1_HPF_CFG_ADC1_L_HPF_N_SHIFT                                  16
#define AUD_IF_AUDIF_ADC1_HPF_CFG_ADC1_L_HPF_N_MASK                                   0x000f0000
#define AUD_IF_AUDIF_ADC1_HPF_CFG_ADC1_R_HPF_N_SHIFT                                  24
#define AUD_IF_AUDIF_ADC1_HPF_CFG_ADC1_R_HPF_N_MASK                                   0x0f000000
#define AUD_IF_AUDIF_ADC1_DG_CFG                    0x0414
#define AUD_IF_AUDIF_ADC1_DG_CFG_ADC1_DG_EN_SHIFT                                     0
#define AUD_IF_AUDIF_ADC1_DG_CFG_ADC1_DG_EN_MASK                                      0x00000001
#define AUD_IF_AUDIF_ADC1_DG_CFG_ADC1_L_DG_SHIFT                                      16
#define AUD_IF_AUDIF_ADC1_DG_CFG_ADC1_L_DG_MASK                                       0x00ff0000
#define AUD_IF_AUDIF_ADC1_DG_CFG_ADC1_R_DG_SHIFT                                      24
#define AUD_IF_AUDIF_ADC1_DG_CFG_ADC1_R_DG_MASK                                       0xff000000
#define AUD_IF_AUDIF_ADC2_HPF_CFG                   0x0418
#define AUD_IF_AUDIF_ADC2_HPF_CFG_ADC2_HPF_EN_SHIFT                                   0
#define AUD_IF_AUDIF_ADC2_HPF_CFG_ADC2_HPF_EN_MASK                                    0x00000001
#define AUD_IF_AUDIF_ADC2_HPF_CFG_ADC2_L_HPF_N_SHIFT                                  16
#define AUD_IF_AUDIF_ADC2_HPF_CFG_ADC2_L_HPF_N_MASK                                   0x000f0000
#define AUD_IF_AUDIF_ADC2_HPF_CFG_ADC2_R_HPF_N_SHIFT                                  24
#define AUD_IF_AUDIF_ADC2_HPF_CFG_ADC2_R_HPF_N_MASK                                   0x0f000000
#define AUD_IF_AUDIF_ADC2_DG_CFG                    0x041c
#define AUD_IF_AUDIF_ADC2_DG_CFG_ADC2_DG_EN_SHIFT                                     0
#define AUD_IF_AUDIF_ADC2_DG_CFG_ADC2_DG_EN_MASK                                      0x00000001
#define AUD_IF_AUDIF_ADC2_DG_CFG_ADC2_L_DG_SHIFT                                      16
#define AUD_IF_AUDIF_ADC2_DG_CFG_ADC2_L_DG_MASK                                       0x00ff0000
#define AUD_IF_AUDIF_ADC2_DG_CFG_ADC2_R_DG_SHIFT                                      24
#define AUD_IF_AUDIF_ADC2_DG_CFG_ADC2_R_DG_MASK                                       0xff000000
#define AUD_IF_AUDIF_ADC3_HPF_CFG                   0x0420
#define AUD_IF_AUDIF_ADC3_HPF_CFG_ADC3_HPF_EN_SHIFT                                   0
#define AUD_IF_AUDIF_ADC3_HPF_CFG_ADC3_HPF_EN_MASK                                    0x00000001
#define AUD_IF_AUDIF_ADC3_HPF_CFG_ADC3_L_HPF_N_SHIFT                                  16
#define AUD_IF_AUDIF_ADC3_HPF_CFG_ADC3_L_HPF_N_MASK                                   0x000f0000
#define AUD_IF_AUDIF_ADC3_HPF_CFG_ADC3_R_HPF_N_SHIFT                                  24
#define AUD_IF_AUDIF_ADC3_HPF_CFG_ADC3_R_HPF_N_MASK                                   0x0f000000
#define AUD_IF_AUDIF_ADC3_DG_CFG                    0x0424
#define AUD_IF_AUDIF_ADC3_DG_CFG_ADC3_DG_EN_SHIFT                                     0
#define AUD_IF_AUDIF_ADC3_DG_CFG_ADC3_DG_EN_MASK                                      0x00000001
#define AUD_IF_AUDIF_ADC3_DG_CFG_ADC3_L_DG_SHIFT                                      16
#define AUD_IF_AUDIF_ADC3_DG_CFG_ADC3_L_DG_MASK                                       0x00ff0000
#define AUD_IF_AUDIF_ADC3_DG_CFG_ADC3_R_DG_SHIFT                                      24
#define AUD_IF_AUDIF_ADC3_DG_CFG_ADC3_R_DG_MASK                                       0xff000000
#define AUD_IF_AUDIF_AR_CFG                         0x0428
#define AUD_IF_AUDIF_AR_CFG_AR_MUX_L_SHIFT                                            0
#define AUD_IF_AUDIF_AR_CFG_AR_MUX_L_MASK                                             0x00000007
#define AUD_IF_AUDIF_AR_CFG_AR_MUX_R_SHIFT                                            4
#define AUD_IF_AUDIF_AR_CFG_AR_MUX_R_MASK                                             0x00000070
#define AUD_IF_AUDIF_AR_CFG_AR_SRC_SW_SHIFT                                           8
#define AUD_IF_AUDIF_AR_CFG_AR_SRC_SW_MASK                                            0x00000100
#define AUD_IF_AUDIF_AR_CFG_AR_SRC_MODE_SHIFT                                         12
#define AUD_IF_AUDIF_AR_CFG_AR_SRC_MODE_MASK                                          0x0000f000
#define AUD_IF_FULL_EMPTY_INTR_MASK                 0x042c
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_AP_L_MASK_SHIFT                              0
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_AP_L_MASK_MASK                               0x00000001
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_AP_R_MASK_SHIFT                              1
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_AP_R_MASK_MASK                               0x00000002
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA0_L_MASK_SHIFT                             4
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA0_L_MASK_MASK                              0x00000010
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA0_R_MASK_SHIFT                             5
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA0_R_MASK_MASK                              0x00000020
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA1_L_MASK_SHIFT                             6
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA1_L_MASK_MASK                              0x00000040
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA1_R_MASK_SHIFT                             7
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA1_R_MASK_MASK                              0x00000080
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA2_MASK_SHIFT                               8
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA2_MASK_MASK                                0x00000100
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA3_MASK_SHIFT                               9
#define AUD_IF_FULL_EMPTY_INTR_MASK_FULL_DA3_MASK_MASK                                0x00000200
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AR_L_MASK_SHIFT                             12
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AR_L_MASK_MASK                              0x00001000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AR_R_MASK_SHIFT                             13
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AR_R_MASK_MASK                              0x00002000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD0_L_MASK_SHIFT                            16
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD0_L_MASK_MASK                             0x00010000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD0_R_MASK_SHIFT                            17
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD0_R_MASK_MASK                             0x00020000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD1_L_MASK_SHIFT                            18
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD1_L_MASK_MASK                             0x00040000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD1_R_MASK_SHIFT                            19
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD1_R_MASK_MASK                             0x00080000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD2_L_MASK_SHIFT                            20
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD2_L_MASK_MASK                             0x00100000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD2_R_MASK_SHIFT                            21
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD2_R_MASK_MASK                             0x00200000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD3_L_MASK_SHIFT                            22
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD3_L_MASK_MASK                             0x00400000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD3_R_MASK_SHIFT                            23
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD3_R_MASK_MASK                             0x00800000
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD4_MASK_SHIFT                              24
#define AUD_IF_FULL_EMPTY_INTR_MASK_EMPTY_AD4_MASK_MASK                               0x01000000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK               0x0430
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_AP_L_MASK_SHIFT                          0
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_AP_L_MASK_MASK                           0x00000001
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_AP_R_MASK_SHIFT                          1
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_AP_R_MASK_MASK                           0x00000002
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA0_L_MASK_SHIFT                         4
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA0_L_MASK_MASK                          0x00000010
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA0_R_MASK_SHIFT                         5
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA0_R_MASK_MASK                          0x00000020
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA1_L_MASK_SHIFT                         6
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA1_L_MASK_MASK                          0x00000040
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA1_R_MASK_SHIFT                         7
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA1_R_MASK_MASK                          0x00000080
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA2_MASK_SHIFT                           8
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA2_MASK_MASK                            0x00000100
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA3_MASK_SHIFT                           9
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AEMPTY_DA3_MASK_MASK                            0x00000200
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AR_L_MASK_SHIFT                           12
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AR_L_MASK_MASK                            0x00001000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AR_R_MASK_SHIFT                           13
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AR_R_MASK_MASK                            0x00002000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD0_L_MASK_SHIFT                          16
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD0_L_MASK_MASK                           0x00010000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD0_R_MASK_SHIFT                          17
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD0_R_MASK_MASK                           0x00020000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD1_L_MASK_SHIFT                          18
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD1_L_MASK_MASK                           0x00040000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD1_R_MASK_SHIFT                          19
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD1_R_MASK_MASK                           0x00080000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD2_L_MASK_SHIFT                          20
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD2_L_MASK_MASK                           0x00100000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD2_R_MASK_SHIFT                          21
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD2_R_MASK_MASK                           0x00200000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD3_L_MASK_SHIFT                          22
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD3_L_MASK_MASK                           0x00400000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD3_R_MASK_SHIFT                          23
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD3_R_MASK_MASK                           0x00800000
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD4_MASK_SHIFT                            24
#define AUD_IF_AFULL_AEMPTY_INTR_MASK_AFULL_AD4_MASK_MASK                             0x01000000
#define AUD_IF_AD_FIFO_ENABLE                       0x0434
#define AUD_IF_AD_FIFO_ENABLE_AR_FIFO_ENABLE_SHIFT                                    0
#define AUD_IF_AD_FIFO_ENABLE_AR_FIFO_ENABLE_MASK                                     0x00000001
#define AUD_IF_AD_FIFO_ENABLE_AD0_FIFO_ENABLE_SHIFT                                   4
#define AUD_IF_AD_FIFO_ENABLE_AD0_FIFO_ENABLE_MASK                                    0x00000010
#define AUD_IF_AD_FIFO_ENABLE_AD1_FIFO_ENABLE_SHIFT                                   5
#define AUD_IF_AD_FIFO_ENABLE_AD1_FIFO_ENABLE_MASK                                    0x00000020
#define AUD_IF_AD_FIFO_ENABLE_AD2_FIFO_ENABLE_SHIFT                                   6
#define AUD_IF_AD_FIFO_ENABLE_AD2_FIFO_ENABLE_MASK                                    0x00000040
#define AUD_IF_AD_FIFO_ENABLE_AD3_FIFO_ENABLE_SHIFT                                   7
#define AUD_IF_AD_FIFO_ENABLE_AD3_FIFO_ENABLE_MASK                                    0x00000080
#define AUD_IF_AD_FIFO_ENABLE_AD4_FIFO_ENABLE_SHIFT                                   8
#define AUD_IF_AD_FIFO_ENABLE_AD4_FIFO_ENABLE_MASK                                    0x00000100
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AP            0x0438
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AP_AF_LEVEL_AFIFO_WRAP_AP_SHIFT                 0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AP_AF_LEVEL_AFIFO_WRAP_AP_MASK                  0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AP_AE_LEVEL_AFIFO_WRAP_AP_SHIFT                 16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AP_AE_LEVEL_AFIFO_WRAP_AP_MASK                  0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA0           0x043c
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA0_AF_LEVEL_AFIFO_WRAP_DA0_SHIFT               0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA0_AF_LEVEL_AFIFO_WRAP_DA0_MASK                0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA0_AE_LEVEL_AFIFO_WRAP_DA0_SHIFT               16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA0_AE_LEVEL_AFIFO_WRAP_DA0_MASK                0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA1           0x0440
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA1_AF_LEVEL_AFIFO_WRAP_DA1_SHIFT               0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA1_AF_LEVEL_AFIFO_WRAP_DA1_MASK                0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA1_AE_LEVEL_AFIFO_WRAP_DA1_SHIFT               16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA1_AE_LEVEL_AFIFO_WRAP_DA1_MASK                0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA2           0x0444
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA2_AF_LEVEL_AFIFO_WRAP_DA2_SHIFT               0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA2_AF_LEVEL_AFIFO_WRAP_DA2_MASK                0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA2_AE_LEVEL_AFIFO_WRAP_DA2_SHIFT               16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA2_AE_LEVEL_AFIFO_WRAP_DA2_MASK                0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA3           0x0448
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA3_AF_LEVEL_AFIFO_WRAP_DA3_SHIFT               0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA3_AF_LEVEL_AFIFO_WRAP_DA3_MASK                0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA3_AE_LEVEL_AFIFO_WRAP_DA3_SHIFT               16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_DA3_AE_LEVEL_AFIFO_WRAP_DA3_MASK                0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AR            0x044c
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AR_AF_LEVEL_AFIFO_WRAP_AR_SHIFT                 0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AR_AF_LEVEL_AFIFO_WRAP_AR_MASK                  0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AR_AE_LEVEL_AFIFO_WRAP_AR_SHIFT                 16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AR_AE_LEVEL_AFIFO_WRAP_AR_MASK                  0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD0           0x0450
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD0_AF_LEVEL_AFIFO_WRAP_AD0_SHIFT               0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD0_AF_LEVEL_AFIFO_WRAP_AD0_MASK                0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD0_AE_LEVEL_AFIFO_WRAP_AD0_SHIFT               16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD0_AE_LEVEL_AFIFO_WRAP_AD0_MASK                0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD1           0x0454
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD1_AF_LEVEL_AFIFO_WRAP_AD1_SHIFT               0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD1_AF_LEVEL_AFIFO_WRAP_AD1_MASK                0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD1_AE_LEVEL_AFIFO_WRAP_AD1_SHIFT               16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD1_AE_LEVEL_AFIFO_WRAP_AD1_MASK                0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD2           0x0458
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD2_AF_LEVEL_AFIFO_WRAP_AD2_SHIFT               0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD2_AF_LEVEL_AFIFO_WRAP_AD2_MASK                0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD2_AE_LEVEL_AFIFO_WRAP_AD2_SHIFT               16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD2_AE_LEVEL_AFIFO_WRAP_AD2_MASK                0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD3           0x045c
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD3_AF_LEVEL_AFIFO_WRAP_AD3_SHIFT               0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD3_AF_LEVEL_AFIFO_WRAP_AD3_MASK                0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD3_AE_LEVEL_AFIFO_WRAP_AD3_SHIFT               16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD3_AE_LEVEL_AFIFO_WRAP_AD3_MASK                0x03ff0000
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD4           0x0460
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD4_AF_LEVEL_AFIFO_WRAP_AD4_SHIFT               0
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD4_AF_LEVEL_AFIFO_WRAP_AD4_MASK                0x000003ff
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD4_AE_LEVEL_AFIFO_WRAP_AD4_SHIFT               16
#define AUD_IF_AF_AE_LEVEL_AFIFO_WRAP_AD4_AE_LEVEL_AFIFO_WRAP_AD4_MASK                0x03ff0000
#define AUD_IF_CLKGATE_CTRL                         0x0464
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AP_SHIFT                                     0
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AP_MASK                                      0x00000001
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_DA0_SHIFT                                    4
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_DA0_MASK                                     0x00000010
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_DA1_SHIFT                                    5
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_DA1_MASK                                     0x00000020
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_DA2_SHIFT                                    6
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_DA2_MASK                                     0x00000040
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_DA3_SHIFT                                    7
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_DA3_MASK                                     0x00000080
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AR_SHIFT                                     8
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AR_MASK                                      0x00000100
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD0_SHIFT                                    12
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD0_MASK                                     0x00001000
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD1_SHIFT                                    13
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD1_MASK                                     0x00002000
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD2_SHIFT                                    14
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD2_MASK                                     0x00004000
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD3_SHIFT                                    15
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD3_MASK                                     0x00008000
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD4_SHIFT                                    16
#define AUD_IF_CLKGATE_CTRL_CLKGATE_CTRL_AD4_MASK                                     0x00010000
#define AUD_IF_CFG_FORCE_CLK_EN                     0x0468
#define AUD_IF_CFG_FORCE_CLK_EN_CFG_FORCE_CLK_EN_SHIFT                                0
#define AUD_IF_CFG_FORCE_CLK_EN_CFG_FORCE_CLK_EN_MASK                                 0x00000001
#define AUD_IF_DMA_REQ_EN                           0x046c
#define AUD_IF_DMA_REQ_EN_DMA_REQ_EN_SHIFT                                            0
#define AUD_IF_DMA_REQ_EN_DMA_REQ_EN_MASK                                             0x00000001
#define AUD_IF_EQ_CLR_UPDATE                        0x0470
#define AUD_IF_EQ_CLR_UPDATE_EQ4_CLR_DA0_SHIFT                                        0
#define AUD_IF_EQ_CLR_UPDATE_EQ4_CLR_DA1_SHIFT                                        1
#define AUD_IF_EQ_CLR_UPDATE_EQ4_REG_UPDATE_DA0_SHIFT                                 4
#define AUD_IF_EQ_CLR_UPDATE_EQ4_REG_UPDATE_DA1_SHIFT                                 5
#define AUD_IF_EQ_CLR_UPDATE_EQ2_CLR_DA0_SHIFT                                        8
#define AUD_IF_EQ_CLR_UPDATE_EQ2_CLR_DA1_SHIFT                                        9
#define AUD_IF_EQ_CLR_UPDATE_EQ2_REG_UPDATE_DA0_SHIFT                                 12
#define AUD_IF_EQ_CLR_UPDATE_EQ2_REG_UPDATE_DA1_SHIFT                                 13
#define AUD_IF_EQ_CLR_UPDATE_EQ6_CLR_DA0_SHIFT                                        16
#define AUD_IF_EQ_CLR_UPDATE_EQ6_CLR_DA1_SHIFT                                        17
#define AUD_IF_EQ_CLR_UPDATE_EQ6_REG_UPDATE_DA0_SHIFT                                 20
#define AUD_IF_EQ_CLR_UPDATE_EQ6_REG_UPDATE_DA1_SHIFT                                 21
#define AUD_IF_PATH_I2S_CLR                         0x0474
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_AP_SHIFT                                         0
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_DA0_SHIFT                                        4
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_DA1_SHIFT                                        5
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_DA2_SHIFT                                        6
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_DA3_SHIFT                                        7
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_AR_SHIFT                                         8
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_AD0_SHIFT                                        12
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_AD1_SHIFT                                        13
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_AD2_SHIFT                                        14
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_AD3_SHIFT                                        15
#define AUD_IF_PATH_I2S_CLR_PATH_CLR_AD4_SHIFT                                        16
#define AUD_IF_PATH_I2S_CLR_I2S10_CLR_SHIFT                                           20
#define AUD_IF_PATH_I2S_CLR_I2S11_CLR_SHIFT                                           21
#define AUD_IF_PATH_I2S_CLR_I2S12_CLR_SHIFT                                           22
#define AUD_IF_PATH_I2S_CLR_I2S13_CLR_SHIFT                                           23
#define AUD_IF_PATH_I2S_CLR_I2S14_CLR_SHIFT                                           24
#define AUD_IF_PATH_I2S_CLR_DA_BTSRC_CLR_SHIFT                                        28
#define AUD_IF_PATH_I2S_CLR_AD_BTSRC_CLR_SHIFT                                        29
#define AUD_IF_AFIFO_STATUS_AP_L                    0x0478
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_WADDR_AP_L_SHIFT                                 0
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_WADDR_AP_L_MASK                                  0x000001ff
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_RADDR_AP_L_SHIFT                                 9
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_RADDR_AP_L_MASK                                  0x0003fe00
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_WATER_LINE_AP_L_SHIFT                            18
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_WATER_LINE_AP_L_MASK                             0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AP_L_AFIFO_EMPTY_AP_L_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AP_L_AFIFO_EMPTY_AP_L_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_AE_AP_L_SHIFT                                    29
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_AE_AP_L_MASK                                     0x20000000
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_AF_AP_L_SHIFT                                    30
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_AF_AP_L_MASK                                     0x40000000
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_FULL_AP_L_SHIFT                                  31
#define AUD_IF_AFIFO_STATUS_AP_L_RAM_FULL_AP_L_MASK                                   0x80000000
#define AUD_IF_AFIFO_STATUS_AP_R                    0x047c
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_WADDR_AP_R_SHIFT                                 0
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_WADDR_AP_R_MASK                                  0x000001ff
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_RADDR_AP_R_SHIFT                                 9
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_RADDR_AP_R_MASK                                  0x0003fe00
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_WATER_LINE_AP_R_SHIFT                            18
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_WATER_LINE_AP_R_MASK                             0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AP_R_AFIFO_EMPTY_AP_R_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AP_R_AFIFO_EMPTY_AP_R_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_AE_AP_R_SHIFT                                    29
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_AE_AP_R_MASK                                     0x20000000
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_AF_AP_R_SHIFT                                    30
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_AF_AP_R_MASK                                     0x40000000
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_FULL_AP_R_SHIFT                                  31
#define AUD_IF_AFIFO_STATUS_AP_R_RAM_FULL_AP_R_MASK                                   0x80000000
#define AUD_IF_AFIFO_STATUS_DA0_L                   0x0480
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_WADDR_DA0_L_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_WADDR_DA0_L_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_RADDR_DA0_L_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_RADDR_DA0_L_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_WATER_LINE_DA0_L_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_WATER_LINE_DA0_L_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_DA0_L_AFIFO_EMPTY_DA0_L_SHIFT                             28
#define AUD_IF_AFIFO_STATUS_DA0_L_AFIFO_EMPTY_DA0_L_MASK                              0x10000000
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_AE_DA0_L_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_AE_DA0_L_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_AF_DA0_L_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_AF_DA0_L_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_FULL_DA0_L_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_DA0_L_RAM_FULL_DA0_L_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_DA0_R                   0x0484
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_WADDR_DA0_R_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_WADDR_DA0_R_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_RADDR_DA0_R_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_RADDR_DA0_R_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_WATER_LINE_DA0_R_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_WATER_LINE_DA0_R_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_DA0_R_AFIFO_EMPTY_DA0_R_SHIFT                             28
#define AUD_IF_AFIFO_STATUS_DA0_R_AFIFO_EMPTY_DA0_R_MASK                              0x10000000
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_AE_DA0_R_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_AE_DA0_R_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_AF_DA0_R_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_AF_DA0_R_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_FULL_DA0_R_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_DA0_R_RAM_FULL_DA0_R_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_DA1_L                   0x0488
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_WADDR_DA1_L_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_WADDR_DA1_L_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_RADDR_DA1_L_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_RADDR_DA1_L_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_WATER_LINE_DA1_L_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_WATER_LINE_DA1_L_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_DA1_L_AFIFO_EMPTY_DA1_L_SHIFT                             28
#define AUD_IF_AFIFO_STATUS_DA1_L_AFIFO_EMPTY_DA1_L_MASK                              0x10000000
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_AE_DA1_L_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_AE_DA1_L_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_AF_DA1_L_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_AF_DA1_L_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_FULL_DA1_L_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_DA1_L_RAM_FULL_DA1_L_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_DA1_R                   0x048c
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_WADDR_DA1_R_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_WADDR_DA1_R_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_RADDR_DA1_R_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_RADDR_DA1_R_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_WATER_LINE_DA1_R_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_WATER_LINE_DA1_R_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_DA1_R_AFIFO_EMPTY_DA1_R_SHIFT                             28
#define AUD_IF_AFIFO_STATUS_DA1_R_AFIFO_EMPTY_DA1_R_MASK                              0x10000000
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_AE_DA1_R_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_AE_DA1_R_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_AF_DA1_R_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_AF_DA1_R_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_FULL_DA1_R_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_DA1_R_RAM_FULL_DA1_R_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_DA2                     0x0490
#define AUD_IF_AFIFO_STATUS_DA2_RAM_WADDR_DA2_SHIFT                                   0
#define AUD_IF_AFIFO_STATUS_DA2_RAM_WADDR_DA2_MASK                                    0x000001ff
#define AUD_IF_AFIFO_STATUS_DA2_RAM_RADDR_DA2_SHIFT                                   9
#define AUD_IF_AFIFO_STATUS_DA2_RAM_RADDR_DA2_MASK                                    0x0003fe00
#define AUD_IF_AFIFO_STATUS_DA2_RAM_WATER_LINE_DA2_SHIFT                              18
#define AUD_IF_AFIFO_STATUS_DA2_RAM_WATER_LINE_DA2_MASK                               0x0ffc0000
#define AUD_IF_AFIFO_STATUS_DA2_AFIFO_EMPTY_DA2_SHIFT                                 28
#define AUD_IF_AFIFO_STATUS_DA2_AFIFO_EMPTY_DA2_MASK                                  0x10000000
#define AUD_IF_AFIFO_STATUS_DA2_RAM_AE_DA2_SHIFT                                      29
#define AUD_IF_AFIFO_STATUS_DA2_RAM_AE_DA2_MASK                                       0x20000000
#define AUD_IF_AFIFO_STATUS_DA2_RAM_AF_DA2_SHIFT                                      30
#define AUD_IF_AFIFO_STATUS_DA2_RAM_AF_DA2_MASK                                       0x40000000
#define AUD_IF_AFIFO_STATUS_DA2_RAM_FULL_DA2_SHIFT                                    31
#define AUD_IF_AFIFO_STATUS_DA2_RAM_FULL_DA2_MASK                                     0x80000000
#define AUD_IF_AFIFO_STATUS_DA3                     0x0494
#define AUD_IF_AFIFO_STATUS_DA3_RAM_WADDR_DA3_SHIFT                                   0
#define AUD_IF_AFIFO_STATUS_DA3_RAM_WADDR_DA3_MASK                                    0x000001ff
#define AUD_IF_AFIFO_STATUS_DA3_RAM_RADDR_DA3_SHIFT                                   9
#define AUD_IF_AFIFO_STATUS_DA3_RAM_RADDR_DA3_MASK                                    0x0003fe00
#define AUD_IF_AFIFO_STATUS_DA3_RAM_WATER_LINE_DA3_SHIFT                              18
#define AUD_IF_AFIFO_STATUS_DA3_RAM_WATER_LINE_DA3_MASK                               0x0ffc0000
#define AUD_IF_AFIFO_STATUS_DA3_AFIFO_EMPTY_DA3_SHIFT                                 28
#define AUD_IF_AFIFO_STATUS_DA3_AFIFO_EMPTY_DA3_MASK                                  0x10000000
#define AUD_IF_AFIFO_STATUS_DA3_RAM_AE_DA3_SHIFT                                      29
#define AUD_IF_AFIFO_STATUS_DA3_RAM_AE_DA3_MASK                                       0x20000000
#define AUD_IF_AFIFO_STATUS_DA3_RAM_AF_DA3_SHIFT                                      30
#define AUD_IF_AFIFO_STATUS_DA3_RAM_AF_DA3_MASK                                       0x40000000
#define AUD_IF_AFIFO_STATUS_DA3_RAM_FULL_DA3_SHIFT                                    31
#define AUD_IF_AFIFO_STATUS_DA3_RAM_FULL_DA3_MASK                                     0x80000000
#define AUD_IF_AFIFO_STATUS_AR_L                    0x0498
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_WADDR_AR_L_SHIFT                                 0
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_WADDR_AR_L_MASK                                  0x000001ff
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_RADDR_AR_L_SHIFT                                 9
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_RADDR_AR_L_MASK                                  0x0003fe00
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_WATER_LINE_AR_L_SHIFT                            18
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_WATER_LINE_AR_L_MASK                             0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_EMPTY_AR_L_SHIFT                                 28
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_EMPTY_AR_L_MASK                                  0x10000000
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_AE_AR_L_SHIFT                                    29
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_AE_AR_L_MASK                                     0x20000000
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_AF_AR_L_SHIFT                                    30
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_AF_AR_L_MASK                                     0x40000000
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_FULL_AR_L_SHIFT                                  31
#define AUD_IF_AFIFO_STATUS_AR_L_RAM_FULL_AR_L_MASK                                   0x80000000
#define AUD_IF_AFIFO_STATUS_AR_R                    0x049c
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_WADDR_AR_R_SHIFT                                 0
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_WADDR_AR_R_MASK                                  0x000001ff
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_RADDR_AR_R_SHIFT                                 9
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_RADDR_AR_R_MASK                                  0x0003fe00
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_WATER_LINE_AR_R_SHIFT                            18
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_WATER_LINE_AR_R_MASK                             0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_EMPTY_AR_R_SHIFT                                 28
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_EMPTY_AR_R_MASK                                  0x10000000
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_AE_AR_R_SHIFT                                    29
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_AE_AR_R_MASK                                     0x20000000
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_AF_AR_R_SHIFT                                    30
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_AF_AR_R_MASK                                     0x40000000
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_FULL_AR_R_SHIFT                                  31
#define AUD_IF_AFIFO_STATUS_AR_R_RAM_FULL_AR_R_MASK                                   0x80000000
#define AUD_IF_AFIFO_STATUS_AD0_L                   0x04a0
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_WADDR_AD0_L_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_WADDR_AD0_L_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_RADDR_AD0_L_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_RADDR_AD0_L_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_WATER_LINE_AD0_L_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_WATER_LINE_AD0_L_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_EMPTY_AD0_L_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_EMPTY_AD0_L_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_AE_AD0_L_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_AE_AD0_L_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_AF_AD0_L_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_AF_AD0_L_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_FULL_AD0_L_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_AD0_L_RAM_FULL_AD0_L_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_AD0_R                   0x04a4
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_WADDR_AD0_R_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_WADDR_AD0_R_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_RADDR_AD0_R_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_RADDR_AD0_R_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_WATER_LINE_AD0_R_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_WATER_LINE_AD0_R_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_EMPTY_AD0_R_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_EMPTY_AD0_R_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_AE_AD0_R_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_AE_AD0_R_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_AF_AD0_R_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_AF_AD0_R_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_FULL_AD0_R_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_AD0_R_RAM_FULL_AD0_R_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_AD1_L                   0x04a8
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_WADDR_AD1_L_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_WADDR_AD1_L_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_RADDR_AD1_L_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_RADDR_AD1_L_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_WATER_LINE_AD1_L_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_WATER_LINE_AD1_L_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_EMPTY_AD1_L_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_EMPTY_AD1_L_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_AE_AD1_L_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_AE_AD1_L_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_AF_AD1_L_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_AF_AD1_L_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_FULL_AD1_L_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_AD1_L_RAM_FULL_AD1_L_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_AD1_R                   0x04ac
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_WADDR_AD1_R_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_WADDR_AD1_R_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_RADDR_AD1_R_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_RADDR_AD1_R_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_WATER_LINE_AD1_R_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_WATER_LINE_AD1_R_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_EMPTY_AD1_R_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_EMPTY_AD1_R_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_AE_AD1_R_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_AE_AD1_R_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_AF_AD1_R_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_AF_AD1_R_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_FULL_AD1_R_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_AD1_R_RAM_FULL_AD1_R_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_AD2_L                   0x04b0
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_WADDR_AD2_L_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_WADDR_AD2_L_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_RADDR_AD2_L_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_RADDR_AD2_L_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_WATER_LINE_AD2_L_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_WATER_LINE_AD2_L_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_EMPTY_AD2_L_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_EMPTY_AD2_L_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_AE_AD2_L_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_AE_AD2_L_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_AF_AD2_L_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_AF_AD2_L_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_FULL_AD2_L_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_AD2_L_RAM_FULL_AD2_L_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_AD2_R                   0x04b4
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_WADDR_AD2_R_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_WADDR_AD2_R_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_RADDR_AD2_R_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_RADDR_AD2_R_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_WATER_LINE_AD2_R_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_WATER_LINE_AD2_R_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_EMPTY_AD2_R_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_EMPTY_AD2_R_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_AE_AD2_R_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_AE_AD2_R_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_AF_AD2_R_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_AF_AD2_R_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_FULL_AD2_R_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_AD2_R_RAM_FULL_AD2_R_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_AD3_L                   0x04b8
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_WADDR_AD3_L_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_WADDR_AD3_L_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_RADDR_AD3_L_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_RADDR_AD3_L_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_WATER_LINE_AD3_L_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_WATER_LINE_AD3_L_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_EMPTY_AD3_L_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_EMPTY_AD3_L_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_AE_AD3_L_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_AE_AD3_L_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_AF_AD3_L_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_AF_AD3_L_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_FULL_AD3_L_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_AD3_L_RAM_FULL_AD3_L_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_AD3_R                   0x04bc
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_WADDR_AD3_R_SHIFT                               0
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_WADDR_AD3_R_MASK                                0x000001ff
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_RADDR_AD3_R_SHIFT                               9
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_RADDR_AD3_R_MASK                                0x0003fe00
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_WATER_LINE_AD3_R_SHIFT                          18
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_WATER_LINE_AD3_R_MASK                           0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_EMPTY_AD3_R_SHIFT                               28
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_EMPTY_AD3_R_MASK                                0x10000000
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_AE_AD3_R_SHIFT                                  29
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_AE_AD3_R_MASK                                   0x20000000
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_AF_AD3_R_SHIFT                                  30
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_AF_AD3_R_MASK                                   0x40000000
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_FULL_AD3_R_SHIFT                                31
#define AUD_IF_AFIFO_STATUS_AD3_R_RAM_FULL_AD3_R_MASK                                 0x80000000
#define AUD_IF_AFIFO_STATUS_AD4                     0x04c0
#define AUD_IF_AFIFO_STATUS_AD4_RAM_WADDR_AD4_SHIFT                                   0
#define AUD_IF_AFIFO_STATUS_AD4_RAM_WADDR_AD4_MASK                                    0x000001ff
#define AUD_IF_AFIFO_STATUS_AD4_RAM_RADDR_AD4_SHIFT                                   9
#define AUD_IF_AFIFO_STATUS_AD4_RAM_RADDR_AD4_MASK                                    0x0003fe00
#define AUD_IF_AFIFO_STATUS_AD4_RAM_WATER_LINE_AD4_SHIFT                              18
#define AUD_IF_AFIFO_STATUS_AD4_RAM_WATER_LINE_AD4_MASK                               0x0ffc0000
#define AUD_IF_AFIFO_STATUS_AD4_RAM_EMPTY_AD4_SHIFT                                   28
#define AUD_IF_AFIFO_STATUS_AD4_RAM_EMPTY_AD4_MASK                                    0x10000000
#define AUD_IF_AFIFO_STATUS_AD4_RAM_AE_AD4_SHIFT                                      29
#define AUD_IF_AFIFO_STATUS_AD4_RAM_AE_AD4_MASK                                       0x20000000
#define AUD_IF_AFIFO_STATUS_AD4_RAM_AF_AD4_SHIFT                                      30
#define AUD_IF_AFIFO_STATUS_AD4_RAM_AF_AD4_MASK                                       0x40000000
#define AUD_IF_AFIFO_STATUS_AD4_RAM_FULL_AD4_SHIFT                                    31
#define AUD_IF_AFIFO_STATUS_AD4_RAM_FULL_AD4_MASK                                     0x80000000
#define AUD_IF_DEBUG_FLAG                           0x04c4
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AR_L_SHIFT                             0
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AR_L_MASK                              0x00000001
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AR_R_SHIFT                             1
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AR_R_MASK                              0x00000002
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD0_L_SHIFT                            4
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD0_L_MASK                             0x00000010
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD0_R_SHIFT                            5
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD0_R_MASK                             0x00000020
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD1_L_SHIFT                            8
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD1_L_MASK                             0x00000100
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD1_R_SHIFT                            9
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD1_R_MASK                             0x00000200
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD2_L_SHIFT                            12
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD2_L_MASK                             0x00001000
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD2_R_SHIFT                            13
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD2_R_MASK                             0x00002000
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD3_L_SHIFT                            16
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD3_L_MASK                             0x00010000
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD3_R_SHIFT                            17
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD3_R_MASK                             0x00020000
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD4_SHIFT                              20
#define AUD_IF_DEBUG_FLAG_RING_BUFFER_OVERFLOW_AD4_MASK                               0x00100000
#define AUD_IF_DEBUG_COUNTER_APDA0                  0x04c8
#define AUD_IF_DEBUG_COUNTER_APDA0_APDA0_DA0_FAST_NUM_SHIFT                           0
#define AUD_IF_DEBUG_COUNTER_APDA0_APDA0_DA0_FAST_NUM_MASK                            0x0000ffff
#define AUD_IF_DEBUG_COUNTER_APDA0_APDA0_AP_FAST_NUM_SHIFT                            16
#define AUD_IF_DEBUG_COUNTER_APDA0_APDA0_AP_FAST_NUM_MASK                             0xffff0000
#define AUD_IF_DEBUG_COUNTER_MIXERDA                0x04cc
#define AUD_IF_DEBUG_COUNTER_MIXERDA_MIXDA_DA0_FAST_NUM_SHIFT                         0
#define AUD_IF_DEBUG_COUNTER_MIXERDA_MIXDA_DA0_FAST_NUM_MASK                          0x0000ffff
#define AUD_IF_DEBUG_COUNTER_MIXERDA_MIXDA_DA1_FAST_NUM_SHIFT                         16
#define AUD_IF_DEBUG_COUNTER_MIXERDA_MIXDA_DA1_FAST_NUM_MASK                          0xffff0000
#define AUD_IF_DEBUG_COUNTER_ST_DA0                 0x04d0
#define AUD_IF_DEBUG_COUNTER_ST_DA0_ST_LOST_DATA_NUM_DA0_SHIFT                        0
#define AUD_IF_DEBUG_COUNTER_ST_DA0_ST_LOST_DATA_NUM_DA0_MASK                         0x0000ffff
#define AUD_IF_DEBUG_COUNTER_ST_DA0_ST_DATA_DLY_NUM_DA0_SHIFT                         16
#define AUD_IF_DEBUG_COUNTER_ST_DA0_ST_DATA_DLY_NUM_DA0_MASK                          0xffff0000
#define AUD_IF_DEBUG_COUNTER_ST_DA1                 0x04d4
#define AUD_IF_DEBUG_COUNTER_ST_DA1_ST_LOST_DATA_NUM_DA1_SHIFT                        0
#define AUD_IF_DEBUG_COUNTER_ST_DA1_ST_LOST_DATA_NUM_DA1_MASK                         0x0000ffff
#define AUD_IF_DEBUG_COUNTER_ST_DA1_ST_DATA_DLY_NUM_DA1_SHIFT                         16
#define AUD_IF_DEBUG_COUNTER_ST_DA1_ST_DATA_DLY_NUM_DA1_MASK                          0xffff0000

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_format   :  2;
        unsigned int reserved_0    :  2;
        unsigned int dac1_format   :  2;
        unsigned int reserved_1    :  2;
        unsigned int ap_dac_format :  2;
        unsigned int reserved_2    : 22;
    } reg;
} aud_if_audif_dac_format_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audif_working_fs_mode :  1;
        unsigned int reserved_0            : 31;
    } reg;
} aud_if_audif_fs_mode_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_src_sw      :  1;
        unsigned int reserved_0       :  3;
        unsigned int dac0_src_mode    :  4;
        unsigned int dac1_src_sw      :  1;
        unsigned int reserved_1       :  3;
        unsigned int dac1_src_mode    :  4;
        unsigned int ap_dac_src_sw    :  1;
        unsigned int reserved_2       :  3;
        unsigned int ap_dac_src_mode  :  4;
        unsigned int dac1_bt_src_sw   :  1;
        unsigned int reserved_3       :  3;
        unsigned int dac1_bt_src_mode :  2;
        unsigned int reserved_4       :  2;
    } reg;
} aud_if_audif_dac_src_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_dg_en :  1;
        unsigned int reserved_0 : 15;
        unsigned int dac0_dg_l  :  8;
        unsigned int dac0_dg_r  :  8;
    } reg;
} aud_if_audif_dac0_dg0_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_dg_en :  1;
        unsigned int reserved_0 : 15;
        unsigned int dac1_dg_l  :  8;
        unsigned int dac1_dg_r  :  8;
    } reg;
} aud_if_audif_dac1_dg0_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac_dg_stp :  9;
        unsigned int reserved_0 : 23;
    } reg;
} aud_if_audif_dac_dg0_stp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac_ap_dg_en :  1;
        unsigned int reserved_0   : 15;
        unsigned int dac_ap_dg_l  :  8;
        unsigned int dac_ap_dg_r  :  8;
    } reg;
} aud_if_audif_ap_dg_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac_ap_dg_stp :  9;
        unsigned int reserved_0    : 23;
    } reg;
} aud_if_audif_ap_dg_stp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mixer0_sw    :  1;
        unsigned int reserved_0        :  3;
        unsigned int dac0_mixer0_sel_l :  2;
        unsigned int reserved_1        :  2;
        unsigned int dac0_mixer0_sel_r :  2;
        unsigned int reserved_2        :  6;
        unsigned int dac1_mixer0_sw    :  1;
        unsigned int reserved_3        :  3;
        unsigned int dac1_mixer0_sel_l :  2;
        unsigned int reserved_4        :  2;
        unsigned int dac1_mixer0_sel_r :  2;
        unsigned int reserved_5        :  6;
    } reg;
} aud_if_audif_dac_mix0_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mixer2_sw    :  1;
        unsigned int reserved_0        :  3;
        unsigned int dac0_mixer2_sel_l :  2;
        unsigned int reserved_1        :  2;
        unsigned int dac0_mixer2_sel_r :  2;
        unsigned int reserved_2        :  6;
        unsigned int dac1_mixer2_sw    :  1;
        unsigned int reserved_3        :  3;
        unsigned int dac1_mixer2_sel_l :  2;
        unsigned int reserved_4        :  2;
        unsigned int dac1_mixer2_sel_r :  2;
        unsigned int reserved_5        :  6;
    } reg;
} aud_if_audif_dac_mix2_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mixer1_sw :  1;
        unsigned int reserved_0     :  3;
        unsigned int dac1_mixer1_sw :  1;
        unsigned int reserved_1     : 27;
    } reg;
} aud_if_audif_dac_mix1_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audio0_spk_vol_l : 14;
        unsigned int reserved_0       :  2;
        unsigned int audio0_spk_vol_r : 14;
        unsigned int reserved_1       :  2;
    } reg;
} aud_if_audif_dac0_mix1_dg_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int voice0_spk_vol_l : 14;
        unsigned int reserved_0       :  2;
        unsigned int voice0_spk_vol_r : 14;
        unsigned int reserved_1       :  2;
    } reg;
} aud_if_audif_dac0_mix1_dg_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audio1_spk_vol_l : 14;
        unsigned int reserved_0       :  2;
        unsigned int audio1_spk_vol_r : 14;
        unsigned int reserved_1       :  2;
    } reg;
} aud_if_audif_dac1_mix1_dg_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int voice1_spk_vol_l : 14;
        unsigned int reserved_0       :  2;
        unsigned int voice1_spk_vol_r : 14;
        unsigned int reserved_1       :  2;
    } reg;
} aud_if_audif_dac1_mix1_dg_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int audio_sw                :  1;
        unsigned int reserved_0              :  3;
        unsigned int dac0_addap_sw           :  1;
        unsigned int reserved_1              : 11;
        unsigned int dac0_eq4_dg1_eq2_dg2_sw :  4;
        unsigned int dac1_eq4_dg1_eq2_dg2_sw :  4;
        unsigned int dac0_eq6_sw             :  1;
        unsigned int reserved_2              :  3;
        unsigned int dac1_eq6_sw             :  1;
        unsigned int reserved_3              :  3;
    } reg;
} aud_if_audif_dac_module_switch_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac_eq_dg_stp :  9;
        unsigned int reserved_0    : 23;
    } reg;
} aud_if_audif_dac_eq_dg_stp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix1_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix1_2 : 16;
        unsigned int dac0_eq6_h_cfix1_3 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix1_4 : 16;
        unsigned int dac0_eq6_h_cfix1_5 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix1_6 : 16;
        unsigned int dac0_eq6_h_cfix1_7 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix2_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix2_2 : 16;
        unsigned int dac0_eq6_h_cfix2_3 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix2_4 : 16;
        unsigned int dac0_eq6_h_cfix2_5 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix2_6 : 16;
        unsigned int dac0_eq6_h_cfix2_7 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix3_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix3_2 : 16;
        unsigned int dac0_eq6_h_cfix3_3 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix3_4 : 16;
        unsigned int dac0_eq6_h_cfix3_5 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix3_6 : 16;
        unsigned int dac0_eq6_h_cfix3_7 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix4_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix4_2 : 16;
        unsigned int dac0_eq6_h_cfix4_3 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix4_4 : 16;
        unsigned int dac0_eq6_h_cfix4_5 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix4_6 : 16;
        unsigned int dac0_eq6_h_cfix4_7 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix5_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix5_2 : 16;
        unsigned int dac0_eq6_h_cfix5_3 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix5_4 : 16;
        unsigned int dac0_eq6_h_cfix5_5 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix5_6 : 16;
        unsigned int dac0_eq6_h_cfix5_7 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix6_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix6_2 : 16;
        unsigned int dac0_eq6_h_cfix6_3 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix6_4 : 16;
        unsigned int dac0_eq6_h_cfix6_5 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix6_6 : 16;
        unsigned int dac0_eq6_h_cfix6_7 : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq6_h_cfix7 : 16;
        unsigned int reserved_0       : 16;
    } reg;
} aud_if_audif_dac0_eq6_coef24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix1_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix1_2 : 16;
        unsigned int dac1_eq6_h_cfix1_3 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix1_4 : 16;
        unsigned int dac1_eq6_h_cfix1_5 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix1_6 : 16;
        unsigned int dac1_eq6_h_cfix1_7 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix2_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix2_2 : 16;
        unsigned int dac1_eq6_h_cfix2_3 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix2_4 : 16;
        unsigned int dac1_eq6_h_cfix2_5 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix2_6 : 16;
        unsigned int dac1_eq6_h_cfix2_7 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix3_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix3_2 : 16;
        unsigned int dac1_eq6_h_cfix3_3 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix3_4 : 16;
        unsigned int dac1_eq6_h_cfix3_5 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix3_6 : 16;
        unsigned int dac1_eq6_h_cfix3_7 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix4_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix4_2 : 16;
        unsigned int dac1_eq6_h_cfix4_3 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix4_4 : 16;
        unsigned int dac1_eq6_h_cfix4_5 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix4_6 : 16;
        unsigned int dac1_eq6_h_cfix4_7 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix5_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix5_2 : 16;
        unsigned int dac1_eq6_h_cfix5_3 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix5_4 : 16;
        unsigned int dac1_eq6_h_cfix5_5 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix5_6 : 16;
        unsigned int dac1_eq6_h_cfix5_7 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix6_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix6_2 : 16;
        unsigned int dac1_eq6_h_cfix6_3 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix6_4 : 16;
        unsigned int dac1_eq6_h_cfix6_5 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix6_6 : 16;
        unsigned int dac1_eq6_h_cfix6_7 : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq6_h_cfix7 : 16;
        unsigned int reserved_0       : 16;
    } reg;
} aud_if_audif_dac1_eq6_coef24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix1_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix1_2 : 16;
        unsigned int dac0_eq4_h_cfix1_3 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix1_4 : 16;
        unsigned int dac0_eq4_h_cfix1_5 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix1_6 : 16;
        unsigned int dac0_eq4_h_cfix1_7 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix2_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix2_2 : 16;
        unsigned int dac0_eq4_h_cfix2_3 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix2_4 : 16;
        unsigned int dac0_eq4_h_cfix2_5 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix2_6 : 16;
        unsigned int dac0_eq4_h_cfix2_7 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix3_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix3_2 : 16;
        unsigned int dac0_eq4_h_cfix3_3 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix3_4 : 16;
        unsigned int dac0_eq4_h_cfix3_5 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix3_6 : 16;
        unsigned int dac0_eq4_h_cfix3_7 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix4_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix4_2 : 16;
        unsigned int dac0_eq4_h_cfix4_3 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix4_4 : 16;
        unsigned int dac0_eq4_h_cfix4_5 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq4_h_cfix4_6 : 16;
        unsigned int dac0_eq4_h_cfix4_7 : 16;
    } reg;
} aud_if_audif_dac0_eq4_coef15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq2_h_cfix1_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq2_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq2_h_cfix1_2 : 16;
        unsigned int dac0_eq2_h_cfix1_3 : 16;
    } reg;
} aud_if_audif_dac0_eq2_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq2_h_cfix1_4 : 16;
        unsigned int dac0_eq2_h_cfix1_5 : 16;
    } reg;
} aud_if_audif_dac0_eq2_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq2_h_cfix1_6 : 16;
        unsigned int dac0_eq2_h_cfix1_7 : 16;
    } reg;
} aud_if_audif_dac0_eq2_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq2_h_cfix2_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac0_eq2_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq2_h_cfix2_2 : 16;
        unsigned int dac0_eq2_h_cfix2_3 : 16;
    } reg;
} aud_if_audif_dac0_eq2_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq2_h_cfix2_4 : 16;
        unsigned int dac0_eq2_h_cfix2_5 : 16;
    } reg;
} aud_if_audif_dac0_eq2_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_eq2_h_cfix2_6 : 16;
        unsigned int dac0_eq2_h_cfix2_7 : 16;
    } reg;
} aud_if_audif_dac0_eq2_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_dg1_h_cfix_l : 16;
        unsigned int dac0_dg2_h_cfix_l : 16;
    } reg;
} aud_if_audif_dac0_dg1_dg2_l_coef_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_dg1_h_cfix_r : 16;
        unsigned int dac0_dg2_h_cfix_r : 16;
    } reg;
} aud_if_audif_dac0_dg1_dg2_r_coef_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix1_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix1_2 : 16;
        unsigned int dac1_eq4_h_cfix1_3 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix1_4 : 16;
        unsigned int dac1_eq4_h_cfix1_5 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix1_6 : 16;
        unsigned int dac1_eq4_h_cfix1_7 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix2_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix2_2 : 16;
        unsigned int dac1_eq4_h_cfix2_3 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix2_4 : 16;
        unsigned int dac1_eq4_h_cfix2_5 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix2_6 : 16;
        unsigned int dac1_eq4_h_cfix2_7 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix3_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix3_2 : 16;
        unsigned int dac1_eq4_h_cfix3_3 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix3_4 : 16;
        unsigned int dac1_eq4_h_cfix3_5 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix3_6 : 16;
        unsigned int dac1_eq4_h_cfix3_7 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix4_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix4_2 : 16;
        unsigned int dac1_eq4_h_cfix4_3 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix4_4 : 16;
        unsigned int dac1_eq4_h_cfix4_5 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq4_h_cfix4_6 : 16;
        unsigned int dac1_eq4_h_cfix4_7 : 16;
    } reg;
} aud_if_audif_dac1_eq4_coef15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq2_h_cfix1_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq2_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq2_h_cfix1_2 : 16;
        unsigned int dac1_eq2_h_cfix1_3 : 16;
    } reg;
} aud_if_audif_dac1_eq2_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq2_h_cfix1_4 : 16;
        unsigned int dac1_eq2_h_cfix1_5 : 16;
    } reg;
} aud_if_audif_dac1_eq2_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq2_h_cfix1_6 : 16;
        unsigned int dac1_eq2_h_cfix1_7 : 16;
    } reg;
} aud_if_audif_dac1_eq2_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq2_h_cfix2_1 : 16;
        unsigned int reserved_0         : 16;
    } reg;
} aud_if_audif_dac1_eq2_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq2_h_cfix2_2 : 16;
        unsigned int dac1_eq2_h_cfix2_3 : 16;
    } reg;
} aud_if_audif_dac1_eq2_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq2_h_cfix2_4 : 16;
        unsigned int dac1_eq2_h_cfix2_5 : 16;
    } reg;
} aud_if_audif_dac1_eq2_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_eq2_h_cfix2_6 : 16;
        unsigned int dac1_eq2_h_cfix2_7 : 16;
    } reg;
} aud_if_audif_dac1_eq2_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_dg1_h_cfix_l : 16;
        unsigned int dac1_dg2_h_cfix_l : 16;
    } reg;
} aud_if_audif_dac1_dg1_dg2_l_coef_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_dg1_h_cfix_r : 16;
        unsigned int dac1_dg2_h_cfix_r : 16;
    } reg;
} aud_if_audif_dac1_dg1_dg2_r_coef_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_sw             :  1;
        unsigned int reserved_0                :  3;
        unsigned int dac0_mbdrc_multi_bands_sw :  1;
        unsigned int reserved_1                : 11;
        unsigned int dac0_mbdrc_low_pre_gain   : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_pre_gain  : 16;
        unsigned int dac0_mbdrc_high_pre_gain : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_lp_coef1 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_lp_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_lp_coef2 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_lp_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_lp_coef3 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_lp_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_lp_coef4 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_lp_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_lp_coef5 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_lp_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_hp_coef1 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_hp_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_hp_coef2 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_hp_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_hp_coef3 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_hp_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_hp_coef4 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_hp_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_low_hp_coef5 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_low_hp_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_lp_coef1 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_lp_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_lp_coef2 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_lp_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_lp_coef3 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_lp_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_lp_coef4 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_lp_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_lp_coef5 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_lp_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_hp_coef1 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_hp_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_hp_coef2 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_hp_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_hp_coef3 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_hp_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_hp_coef4 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_hp_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mbdrc_mid_hp_coef5 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac0_mbdrc_mid_hp_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int dac0_lowdrc_dp_t_mode :  1;
        unsigned int reserved_1            : 11;
        unsigned int dac0_lowdrc_dp_t_rise : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_lowdrc_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_lowdrc_dp_t_fall      : 16;
        unsigned int dac0_lowdrc_compress_limit : 12;
        unsigned int reserved_0                 :  4;
    } reg;
} aud_if_audif_dac0_mbdrc_lowdrc_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_lowdrc_compress_threshold : 12;
        unsigned int reserved_0                     :  4;
        unsigned int dac0_lowdrc_compress_ratio     : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_lowdrc_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_lowdrc_compress_hold        : 16;
        unsigned int dac0_lowdrc_compress_attack_rate : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_lowdrc_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_lowdrc_compress_release_rate : 16;
        unsigned int dac0_lowdrc_expand_limit          : 12;
        unsigned int reserved_0                        :  4;
    } reg;
} aud_if_audif_dac0_mbdrc_lowdrc_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_lowdrc_expand_threshold : 12;
        unsigned int reserved_0                   :  4;
        unsigned int dac0_lowdrc_expand_ratio     : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_lowdrc_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_lowdrc_expand_hold         : 16;
        unsigned int dac0_lowdrc_expand_release_hold : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_lowdrc_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_lowdrc_expand_attack_rate  : 16;
        unsigned int dac0_lowdrc_expand_release_rate : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_lowdrc_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_lowdrc_limiter : 30;
        unsigned int reserved_0          :  2;
    } reg;
} aud_if_audif_dac0_mbdrc_lowdrc_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int dac0_middrc_dp_t_mode :  1;
        unsigned int reserved_1            : 11;
        unsigned int dac0_middrc_dp_t_rise : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_middrc_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_middrc_dp_t_fall      : 16;
        unsigned int dac0_middrc_compress_limit : 12;
        unsigned int reserved_0                 :  4;
    } reg;
} aud_if_audif_dac0_mbdrc_middrc_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_middrc_compress_threshold : 12;
        unsigned int reserved_0                     :  4;
        unsigned int dac0_middrc_compress_ratio     : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_middrc_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_middrc_compress_hold        : 16;
        unsigned int dac0_middrc_compress_attack_rate : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_middrc_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_middrc_compress_release_rate : 16;
        unsigned int dac0_middrc_expand_limit          : 12;
        unsigned int reserved_0                        :  4;
    } reg;
} aud_if_audif_dac0_mbdrc_middrc_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_middrc_expand_threshold : 12;
        unsigned int reserved_0                   :  4;
        unsigned int dac0_middrc_expand_ratio     : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_middrc_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_middrc_expand_hold         : 16;
        unsigned int dac0_middrc_expand_release_hold : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_middrc_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_middrc_expand_attack_rate  : 16;
        unsigned int dac0_middrc_expand_release_rate : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_middrc_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_middrc_limiter : 30;
        unsigned int reserved_0          :  2;
    } reg;
} aud_if_audif_dac0_mbdrc_middrc_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  4;
        unsigned int dac0_highdrc_dp_t_mode :  1;
        unsigned int reserved_1             : 11;
        unsigned int dac0_highdrc_dp_t_rise : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_highdrc_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_highdrc_dp_t_fall      : 16;
        unsigned int dac0_highdrc_compress_limit : 12;
        unsigned int reserved_0                  :  4;
    } reg;
} aud_if_audif_dac0_mbdrc_highdrc_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_highdrc_compress_threshold : 12;
        unsigned int reserved_0                      :  4;
        unsigned int dac0_highdrc_compress_ratio     : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_highdrc_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_highdrc_compress_hold        : 16;
        unsigned int dac0_highdrc_compress_attack_rate : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_highdrc_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_highdrc_compress_release_rate : 16;
        unsigned int dac0_highdrc_expand_limit          : 12;
        unsigned int reserved_0                         :  4;
    } reg;
} aud_if_audif_dac0_mbdrc_highdrc_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_highdrc_expand_threshold : 12;
        unsigned int reserved_0                    :  4;
        unsigned int dac0_highdrc_expand_ratio     : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_highdrc_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_highdrc_expand_hold         : 16;
        unsigned int dac0_highdrc_expand_release_hold : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_highdrc_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_highdrc_expand_attack_rate  : 16;
        unsigned int dac0_highdrc_expand_release_rate : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_highdrc_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_highdrc_limiter : 30;
        unsigned int reserved_0           :  2;
    } reg;
} aud_if_audif_dac0_mbdrc_highdrc_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  4;
        unsigned int dac0_postdrc_dp_t_mode :  1;
        unsigned int reserved_1             : 11;
        unsigned int dac0_postdrc_dp_t_rise : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_postdrc_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_postdrc_dp_t_fall      : 16;
        unsigned int dac0_postdrc_compress_limit : 12;
        unsigned int reserved_0                  :  4;
    } reg;
} aud_if_audif_dac0_mbdrc_postdrc_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_postdrc_compress_threshold : 12;
        unsigned int reserved_0                      :  4;
        unsigned int dac0_postdrc_compress_ratio     : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_postdrc_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_postdrc_compress_hold        : 16;
        unsigned int dac0_postdrc_compress_attack_rate : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_postdrc_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_postdrc_compress_release_rate : 16;
        unsigned int dac0_postdrc_expand_limit          : 12;
        unsigned int reserved_0                         :  4;
    } reg;
} aud_if_audif_dac0_mbdrc_postdrc_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_postdrc_expand_threshold : 12;
        unsigned int reserved_0                    :  4;
        unsigned int dac0_postdrc_expand_ratio     : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_postdrc_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_postdrc_expand_hold         : 16;
        unsigned int dac0_postdrc_expand_release_hold : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_postdrc_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_postdrc_expand_attack_rate  : 16;
        unsigned int dac0_postdrc_expand_release_rate : 16;
    } reg;
} aud_if_audif_dac0_mbdrc_postdrc_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_postdrc_limiter : 26;
        unsigned int reserved_0           :  6;
    } reg;
} aud_if_audif_dac0_mbdrc_postdrc_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_sw             :  1;
        unsigned int reserved_0                :  3;
        unsigned int dac1_mbdrc_multi_bands_sw :  1;
        unsigned int reserved_1                : 11;
        unsigned int dac1_mbdrc_low_pre_gain   : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_pre_gain  : 16;
        unsigned int dac1_mbdrc_high_pre_gain : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_lp_coef1 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_lp_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_lp_coef2 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_lp_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_lp_coef3 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_lp_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_lp_coef4 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_lp_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_lp_coef5 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_lp_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_hp_coef1 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_hp_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_hp_coef2 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_hp_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_hp_coef3 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_hp_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_hp_coef4 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_hp_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_low_hp_coef5 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_low_hp_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_lp_coef1 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_lp_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_lp_coef2 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_lp_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_lp_coef3 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_lp_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_lp_coef4 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_lp_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_lp_coef5 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_lp_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_hp_coef1 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_hp_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_hp_coef2 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_hp_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_hp_coef3 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_hp_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_hp_coef4 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_hp_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_mbdrc_mid_hp_coef5 : 24;
        unsigned int reserved_0              :  8;
    } reg;
} aud_if_audif_dac1_mbdrc_mid_hp_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int dac1_lowdrc_dp_t_mode :  1;
        unsigned int reserved_1            : 11;
        unsigned int dac1_lowdrc_dp_t_rise : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_lowdrc_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_lowdrc_dp_t_fall      : 16;
        unsigned int dac1_lowdrc_compress_limit : 12;
        unsigned int reserved_0                 :  4;
    } reg;
} aud_if_audif_dac1_mbdrc_lowdrc_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_lowdrc_compress_threshold : 12;
        unsigned int reserved_0                     :  4;
        unsigned int dac1_lowdrc_compress_ratio     : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_lowdrc_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_lowdrc_compress_hold        : 16;
        unsigned int dac1_lowdrc_compress_attack_rate : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_lowdrc_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_lowdrc_compress_release_rate : 16;
        unsigned int dac1_lowdrc_expand_limit          : 12;
        unsigned int reserved_0                        :  4;
    } reg;
} aud_if_audif_dac1_mbdrc_lowdrc_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_lowdrc_expand_threshold : 12;
        unsigned int reserved_0                   :  4;
        unsigned int dac1_lowdrc_expand_ratio     : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_lowdrc_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_lowdrc_expand_hold         : 16;
        unsigned int dac1_lowdrc_expand_release_hold : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_lowdrc_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_lowdrc_expand_attack_rate  : 16;
        unsigned int dac1_lowdrc_expand_release_rate : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_lowdrc_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_lowdrc_limiter : 30;
        unsigned int reserved_0          :  2;
    } reg;
} aud_if_audif_dac1_mbdrc_lowdrc_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0            :  4;
        unsigned int dac1_middrc_dp_t_mode :  1;
        unsigned int reserved_1            : 11;
        unsigned int dac1_middrc_dp_t_rise : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_middrc_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_middrc_dp_t_fall      : 16;
        unsigned int dac1_middrc_compress_limit : 12;
        unsigned int reserved_0                 :  4;
    } reg;
} aud_if_audif_dac1_mbdrc_middrc_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_middrc_compress_threshold : 12;
        unsigned int reserved_0                     :  4;
        unsigned int dac1_middrc_compress_ratio     : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_middrc_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_middrc_compress_hold        : 16;
        unsigned int dac1_middrc_compress_attack_rate : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_middrc_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_middrc_compress_release_rate : 16;
        unsigned int dac1_middrc_expand_limit          : 12;
        unsigned int reserved_0                        :  4;
    } reg;
} aud_if_audif_dac1_mbdrc_middrc_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_middrc_expand_threshold : 12;
        unsigned int reserved_0                   :  4;
        unsigned int dac1_middrc_expand_ratio     : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_middrc_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_middrc_expand_hold         : 16;
        unsigned int dac1_middrc_expand_release_hold : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_middrc_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_middrc_expand_attack_rate  : 16;
        unsigned int dac1_middrc_expand_release_rate : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_middrc_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_middrc_limiter : 30;
        unsigned int reserved_0          :  2;
    } reg;
} aud_if_audif_dac1_mbdrc_middrc_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  4;
        unsigned int dac1_highdrc_dp_t_mode :  1;
        unsigned int reserved_1             : 11;
        unsigned int dac1_highdrc_dp_t_rise : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_highdrc_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_highdrc_dp_t_fall      : 16;
        unsigned int dac1_highdrc_compress_limit : 12;
        unsigned int reserved_0                  :  4;
    } reg;
} aud_if_audif_dac1_mbdrc_highdrc_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_highdrc_compress_threshold : 12;
        unsigned int reserved_0                      :  4;
        unsigned int dac1_highdrc_compress_ratio     : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_highdrc_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_highdrc_compress_hold        : 16;
        unsigned int dac1_highdrc_compress_attack_rate : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_highdrc_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_highdrc_compress_release_rate : 16;
        unsigned int dac1_highdrc_expand_limit          : 12;
        unsigned int reserved_0                         :  4;
    } reg;
} aud_if_audif_dac1_mbdrc_highdrc_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_highdrc_expand_threshold : 12;
        unsigned int reserved_0                    :  4;
        unsigned int dac1_highdrc_expand_ratio     : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_highdrc_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_highdrc_expand_hold         : 16;
        unsigned int dac1_highdrc_expand_release_hold : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_highdrc_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_highdrc_expand_attack_rate  : 16;
        unsigned int dac1_highdrc_expand_release_rate : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_highdrc_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_highdrc_limiter : 30;
        unsigned int reserved_0           :  2;
    } reg;
} aud_if_audif_dac1_mbdrc_highdrc_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0             :  4;
        unsigned int dac1_postdrc_dp_t_mode :  1;
        unsigned int reserved_1             : 11;
        unsigned int dac1_postdrc_dp_t_rise : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_postdrc_coef0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_postdrc_dp_t_fall      : 16;
        unsigned int dac1_postdrc_compress_limit : 12;
        unsigned int reserved_0                  :  4;
    } reg;
} aud_if_audif_dac1_mbdrc_postdrc_coef1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_postdrc_compress_threshold : 12;
        unsigned int reserved_0                      :  4;
        unsigned int dac1_postdrc_compress_ratio     : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_postdrc_coef2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_postdrc_compress_hold        : 16;
        unsigned int dac1_postdrc_compress_attack_rate : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_postdrc_coef3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_postdrc_compress_release_rate : 16;
        unsigned int dac1_postdrc_expand_limit          : 12;
        unsigned int reserved_0                         :  4;
    } reg;
} aud_if_audif_dac1_mbdrc_postdrc_coef4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_postdrc_expand_threshold : 12;
        unsigned int reserved_0                    :  4;
        unsigned int dac1_postdrc_expand_ratio     : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_postdrc_coef5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_postdrc_expand_hold         : 16;
        unsigned int dac1_postdrc_expand_release_hold : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_postdrc_coef6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_postdrc_expand_attack_rate  : 16;
        unsigned int dac1_postdrc_expand_release_rate : 16;
    } reg;
} aud_if_audif_dac1_mbdrc_postdrc_coef7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac1_postdrc_limiter : 26;
        unsigned int reserved_0           :  6;
    } reg;
} aud_if_audif_dac1_mbdrc_postdrc_coef8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int limiter0_th_set :  8;
        unsigned int limiter1_th_set :  8;
        unsigned int reserved_0      : 16;
    } reg;
} aud_if_audif_dac_limiter_thd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dac0_mux_l       :  2;
        unsigned int reserved_0       :  2;
        unsigned int dac0_mux_r       :  2;
        unsigned int reserved_1       :  2;
        unsigned int dac1_mux_l       :  2;
        unsigned int reserved_2       :  2;
        unsigned int dac1_mux_r       :  2;
        unsigned int reserved_3       :  2;
        unsigned int dac0_l_addst_sel :  2;
        unsigned int reserved_4       :  2;
        unsigned int dac0_r_addst_sel :  2;
        unsigned int reserved_5       :  2;
        unsigned int dac1_l_addst_sel :  2;
        unsigned int reserved_6       :  2;
        unsigned int dac1_r_addst_sel :  2;
        unsigned int reserved_7       :  2;
    } reg;
} aud_if_audif_dac_output_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2s0_slot01_tx_sel :  3;
        unsigned int reserved_0         :  1;
        unsigned int i2s1_slot01_tx_sel :  3;
        unsigned int reserved_1         :  1;
        unsigned int i2s2_slot01_tx_sel :  3;
        unsigned int reserved_2         :  1;
        unsigned int i2s3_slot01_tx_sel :  3;
        unsigned int reserved_3         :  1;
        unsigned int i2s4_slot01_tx_sel :  3;
        unsigned int reserved_4         : 13;
    } reg;
} aud_if_audif_iis_tx_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2s0_slot23_tx_sel :  3;
        unsigned int reserved_0         :  1;
        unsigned int i2s1_slot23_tx_sel :  3;
        unsigned int reserved_1         :  1;
        unsigned int i2s2_slot23_tx_sel :  3;
        unsigned int reserved_2         :  1;
        unsigned int i2s3_slot23_tx_sel :  3;
        unsigned int reserved_3         :  1;
        unsigned int i2s4_slot23_tx_sel :  3;
        unsigned int reserved_4         : 13;
    } reg;
} aud_if_audif_iis_tx_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2s0_slot_en :  4;
        unsigned int reserved_0   :  4;
        unsigned int i2s1_slot_en :  4;
        unsigned int reserved_1   :  4;
        unsigned int i2s2_slot_en :  4;
        unsigned int reserved_2   :  4;
        unsigned int i2s3_slot_en :  4;
        unsigned int reserved_3   :  4;
    } reg;
} aud_if_audif_iis_slot_en0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2s4_slot_en :  4;
        unsigned int reserved_0   : 28;
    } reg;
} aud_if_audif_iis_slot_en1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2s0_format :  1;
        unsigned int reserved_0  :  3;
        unsigned int i2s1_format :  1;
        unsigned int reserved_1  :  3;
        unsigned int i2s2_format :  1;
        unsigned int reserved_2  :  3;
        unsigned int i2s3_format :  1;
        unsigned int reserved_3  :  3;
        unsigned int i2s4_format :  1;
        unsigned int reserved_4  : 15;
    } reg;
} aud_if_audif_iis_format_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc0_l_i2s_idx_sel :  3;
        unsigned int reserved_0         :  1;
        unsigned int adc0_l_i2s_chn_sel :  3;
        unsigned int reserved_1         :  1;
        unsigned int adc0_r_i2s_idx_sel :  3;
        unsigned int reserved_2         :  1;
        unsigned int adc0_r_i2s_chn_sel :  3;
        unsigned int reserved_3         :  1;
        unsigned int adc1_l_i2s_idx_sel :  3;
        unsigned int reserved_4         :  1;
        unsigned int adc1_l_i2s_chn_sel :  3;
        unsigned int reserved_5         :  1;
        unsigned int adc1_r_i2s_idx_sel :  3;
        unsigned int reserved_6         :  1;
        unsigned int adc1_r_i2s_chn_sel :  3;
        unsigned int reserved_7         :  1;
    } reg;
} aud_if_audif_adc_iis_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc2_l_i2s_idx_sel :  3;
        unsigned int reserved_0         :  1;
        unsigned int adc2_l_i2s_chn_sel :  3;
        unsigned int reserved_1         :  1;
        unsigned int adc2_r_i2s_idx_sel :  3;
        unsigned int reserved_2         :  1;
        unsigned int adc2_r_i2s_chn_sel :  3;
        unsigned int reserved_3         :  1;
        unsigned int adc3_l_i2s_idx_sel :  3;
        unsigned int reserved_4         :  1;
        unsigned int adc3_l_i2s_chn_sel :  3;
        unsigned int reserved_5         :  1;
        unsigned int adc3_r_i2s_idx_sel :  3;
        unsigned int reserved_6         :  1;
        unsigned int adc3_r_i2s_chn_sel :  3;
        unsigned int reserved_7         :  1;
    } reg;
} aud_if_audif_adc_iis_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc4_i2s_idx_sel :  3;
        unsigned int reserved_0       :  1;
        unsigned int adc4_i2s_chn_sel :  3;
        unsigned int reserved_1       : 25;
    } reg;
} aud_if_audif_adc_iis_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc0_data_sel :  3;
        unsigned int reserved_0    :  1;
        unsigned int adc1_data_sel :  3;
        unsigned int reserved_1    :  1;
        unsigned int adc2_data_sel :  3;
        unsigned int reserved_2    :  1;
        unsigned int adc3_data_sel :  3;
        unsigned int reserved_3    : 17;
    } reg;
} aud_if_audif_adc_mux_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st0_en          :  1;
        unsigned int reserved_0      :  3;
        unsigned int st0_mux_ad_sel  :  2;
        unsigned int reserved_1      :  2;
        unsigned int st0_mux_chn_sel :  2;
        unsigned int reserved_2      :  2;
        unsigned int st0_hpf_en      :  1;
        unsigned int reserved_3      :  3;
        unsigned int st0_hpf_n       :  4;
        unsigned int reserved_4      :  4;
        unsigned int st0_ng_en       :  1;
        unsigned int reserved_5      :  7;
    } reg;
} aud_if_audif_st0_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st0_ng_open_t : 24;
        unsigned int reserved_0    :  8;
    } reg;
} aud_if_audif_st0_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st0_ng_close_t : 24;
        unsigned int reserved_0     :  8;
    } reg;
} aud_if_audif_st0_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st0_ng_ratio_cut : 24;
        unsigned int st0_dg           :  8;
    } reg;
} aud_if_audif_st0_cfg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st1_en          :  1;
        unsigned int reserved_0      :  3;
        unsigned int st1_mux_ad_sel  :  2;
        unsigned int reserved_1      :  2;
        unsigned int st1_mux_chn_sel :  2;
        unsigned int reserved_2      :  2;
        unsigned int st1_hpf_en      :  1;
        unsigned int reserved_3      :  3;
        unsigned int st1_hpf_n       :  4;
        unsigned int reserved_4      :  4;
        unsigned int st1_ng_en       :  1;
        unsigned int reserved_5      :  7;
    } reg;
} aud_if_audif_st1_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st1_ng_open_t : 24;
        unsigned int reserved_0    :  8;
    } reg;
} aud_if_audif_st1_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st1_ng_close_t : 24;
        unsigned int reserved_0     :  8;
    } reg;
} aud_if_audif_st1_cfg2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st1_ng_ratio_cut : 24;
        unsigned int st1_dg           :  8;
    } reg;
} aud_if_audif_st1_cfg3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_dg_stp  :  9;
        unsigned int reserved_0 : 23;
    } reg;
} aud_if_audif_st_dg_stp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc0_src_sw      :  1;
        unsigned int reserved_0       :  3;
        unsigned int adc0_src_mode    :  4;
        unsigned int adc1_src_sw      :  1;
        unsigned int reserved_1       :  3;
        unsigned int adc1_src_mode    :  4;
        unsigned int adc1_bt_src_sw   :  1;
        unsigned int reserved_2       :  3;
        unsigned int adc1_bt_src_mode :  2;
        unsigned int reserved_3       :  2;
        unsigned int adc2_src_sw      :  1;
        unsigned int reserved_4       :  3;
        unsigned int adc2_src_mode    :  4;
    } reg;
} aud_if_audif_adc_src_cfg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc3_src_sw   :  1;
        unsigned int reserved_0    :  3;
        unsigned int adc3_src_mode :  4;
        unsigned int reserved_1    : 24;
    } reg;
} aud_if_audif_adc_src_cfg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc_dg_stp :  9;
        unsigned int reserved_0 : 23;
    } reg;
} aud_if_audif_adc_dg_stp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc0_hpf_en  :  1;
        unsigned int reserved_0   : 15;
        unsigned int adc0_l_hpf_n :  4;
        unsigned int reserved_1   :  4;
        unsigned int adc0_r_hpf_n :  4;
        unsigned int reserved_2   :  4;
    } reg;
} aud_if_audif_adc0_hpf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc0_dg_en :  1;
        unsigned int reserved_0 : 15;
        unsigned int adc0_l_dg  :  8;
        unsigned int adc0_r_dg  :  8;
    } reg;
} aud_if_audif_adc0_dg_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc1_hpf_en  :  1;
        unsigned int reserved_0   : 15;
        unsigned int adc1_l_hpf_n :  4;
        unsigned int reserved_1   :  4;
        unsigned int adc1_r_hpf_n :  4;
        unsigned int reserved_2   :  4;
    } reg;
} aud_if_audif_adc1_hpf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc1_dg_en :  1;
        unsigned int reserved_0 : 15;
        unsigned int adc1_l_dg  :  8;
        unsigned int adc1_r_dg  :  8;
    } reg;
} aud_if_audif_adc1_dg_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc2_hpf_en  :  1;
        unsigned int reserved_0   : 15;
        unsigned int adc2_l_hpf_n :  4;
        unsigned int reserved_1   :  4;
        unsigned int adc2_r_hpf_n :  4;
        unsigned int reserved_2   :  4;
    } reg;
} aud_if_audif_adc2_hpf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc2_dg_en :  1;
        unsigned int reserved_0 : 15;
        unsigned int adc2_l_dg  :  8;
        unsigned int adc2_r_dg  :  8;
    } reg;
} aud_if_audif_adc2_dg_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc3_hpf_en  :  1;
        unsigned int reserved_0   : 15;
        unsigned int adc3_l_hpf_n :  4;
        unsigned int reserved_1   :  4;
        unsigned int adc3_r_hpf_n :  4;
        unsigned int reserved_2   :  4;
    } reg;
} aud_if_audif_adc3_hpf_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int adc3_dg_en :  1;
        unsigned int reserved_0 : 15;
        unsigned int adc3_l_dg  :  8;
        unsigned int adc3_r_dg  :  8;
    } reg;
} aud_if_audif_adc3_dg_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ar_mux_l    :  3;
        unsigned int reserved_0  :  1;
        unsigned int ar_mux_r    :  3;
        unsigned int reserved_1  :  1;
        unsigned int ar_src_sw   :  1;
        unsigned int reserved_2  :  3;
        unsigned int ar_src_mode :  4;
        unsigned int reserved_3  : 16;
    } reg;
} aud_if_audif_ar_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int full_ap_l_mask   :  1;
        unsigned int full_ap_r_mask   :  1;
        unsigned int reserved_0       :  2;
        unsigned int full_da0_l_mask  :  1;
        unsigned int full_da0_r_mask  :  1;
        unsigned int full_da1_l_mask  :  1;
        unsigned int full_da1_r_mask  :  1;
        unsigned int full_da2_mask    :  1;
        unsigned int full_da3_mask    :  1;
        unsigned int reserved_1       :  2;
        unsigned int empty_ar_l_mask  :  1;
        unsigned int empty_ar_r_mask  :  1;
        unsigned int reserved_2       :  2;
        unsigned int empty_ad0_l_mask :  1;
        unsigned int empty_ad0_r_mask :  1;
        unsigned int empty_ad1_l_mask :  1;
        unsigned int empty_ad1_r_mask :  1;
        unsigned int empty_ad2_l_mask :  1;
        unsigned int empty_ad2_r_mask :  1;
        unsigned int empty_ad3_l_mask :  1;
        unsigned int empty_ad3_r_mask :  1;
        unsigned int empty_ad4_mask   :  1;
        unsigned int reserved_3       :  7;
    } reg;
} aud_if_full_empty_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int aempty_ap_l_mask  :  1;
        unsigned int aempty_ap_r_mask  :  1;
        unsigned int reserved_0        :  2;
        unsigned int aempty_da0_l_mask :  1;
        unsigned int aempty_da0_r_mask :  1;
        unsigned int aempty_da1_l_mask :  1;
        unsigned int aempty_da1_r_mask :  1;
        unsigned int aempty_da2_mask   :  1;
        unsigned int aempty_da3_mask   :  1;
        unsigned int reserved_1        :  2;
        unsigned int afull_ar_l_mask   :  1;
        unsigned int afull_ar_r_mask   :  1;
        unsigned int reserved_2        :  2;
        unsigned int afull_ad0_l_mask  :  1;
        unsigned int afull_ad0_r_mask  :  1;
        unsigned int afull_ad1_l_mask  :  1;
        unsigned int afull_ad1_r_mask  :  1;
        unsigned int afull_ad2_l_mask  :  1;
        unsigned int afull_ad2_r_mask  :  1;
        unsigned int afull_ad3_l_mask  :  1;
        unsigned int afull_ad3_r_mask  :  1;
        unsigned int afull_ad4_mask    :  1;
        unsigned int reserved_3        :  7;
    } reg;
} aud_if_afull_aempty_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ar_fifo_enable  :  1;
        unsigned int reserved_0      :  3;
        unsigned int ad0_fifo_enable :  1;
        unsigned int ad1_fifo_enable :  1;
        unsigned int ad2_fifo_enable :  1;
        unsigned int ad3_fifo_enable :  1;
        unsigned int ad4_fifo_enable :  1;
        unsigned int reserved_1      : 23;
    } reg;
} aud_if_ad_fifo_enable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_ap : 10;
        unsigned int reserved_0             :  6;
        unsigned int ae_level_afifo_wrap_ap : 10;
        unsigned int reserved_1             :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_ap_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_da0 : 10;
        unsigned int reserved_0              :  6;
        unsigned int ae_level_afifo_wrap_da0 : 10;
        unsigned int reserved_1              :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_da0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_da1 : 10;
        unsigned int reserved_0              :  6;
        unsigned int ae_level_afifo_wrap_da1 : 10;
        unsigned int reserved_1              :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_da1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_da2 : 10;
        unsigned int reserved_0              :  6;
        unsigned int ae_level_afifo_wrap_da2 : 10;
        unsigned int reserved_1              :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_da2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_da3 : 10;
        unsigned int reserved_0              :  6;
        unsigned int ae_level_afifo_wrap_da3 : 10;
        unsigned int reserved_1              :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_da3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_ar : 10;
        unsigned int reserved_0             :  6;
        unsigned int ae_level_afifo_wrap_ar : 10;
        unsigned int reserved_1             :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_ar_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_ad0 : 10;
        unsigned int reserved_0              :  6;
        unsigned int ae_level_afifo_wrap_ad0 : 10;
        unsigned int reserved_1              :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_ad0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_ad1 : 10;
        unsigned int reserved_0              :  6;
        unsigned int ae_level_afifo_wrap_ad1 : 10;
        unsigned int reserved_1              :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_ad1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_ad2 : 10;
        unsigned int reserved_0              :  6;
        unsigned int ae_level_afifo_wrap_ad2 : 10;
        unsigned int reserved_1              :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_ad2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_ad3 : 10;
        unsigned int reserved_0              :  6;
        unsigned int ae_level_afifo_wrap_ad3 : 10;
        unsigned int reserved_1              :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_ad3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int af_level_afifo_wrap_ad4 : 10;
        unsigned int reserved_0              :  6;
        unsigned int ae_level_afifo_wrap_ad4 : 10;
        unsigned int reserved_1              :  6;
    } reg;
} aud_if_af_ae_level_afifo_wrap_ad4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clkgate_ctrl_ap  :  1;
        unsigned int reserved_0       :  3;
        unsigned int clkgate_ctrl_da0 :  1;
        unsigned int clkgate_ctrl_da1 :  1;
        unsigned int clkgate_ctrl_da2 :  1;
        unsigned int clkgate_ctrl_da3 :  1;
        unsigned int clkgate_ctrl_ar  :  1;
        unsigned int reserved_1       :  3;
        unsigned int clkgate_ctrl_ad0 :  1;
        unsigned int clkgate_ctrl_ad1 :  1;
        unsigned int clkgate_ctrl_ad2 :  1;
        unsigned int clkgate_ctrl_ad3 :  1;
        unsigned int clkgate_ctrl_ad4 :  1;
        unsigned int reserved_2       : 15;
    } reg;
} aud_if_clkgate_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg_force_clk_en :  1;
        unsigned int reserved_0       : 31;
    } reg;
} aud_if_cfg_force_clk_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_req_en :  1;
        unsigned int reserved_0 : 31;
    } reg;
} aud_if_dma_req_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int eq4_clr_da0        :  1;
        unsigned int eq4_clr_da1        :  1;
        unsigned int reserved_0         :  2;
        unsigned int eq4_reg_update_da0 :  1;
        unsigned int eq4_reg_update_da1 :  1;
        unsigned int reserved_1         :  2;
        unsigned int eq2_clr_da0        :  1;
        unsigned int eq2_clr_da1        :  1;
        unsigned int reserved_2         :  2;
        unsigned int eq2_reg_update_da0 :  1;
        unsigned int eq2_reg_update_da1 :  1;
        unsigned int reserved_3         :  2;
        unsigned int eq6_clr_da0        :  1;
        unsigned int eq6_clr_da1        :  1;
        unsigned int reserved_4         :  2;
        unsigned int eq6_reg_update_da0 :  1;
        unsigned int eq6_reg_update_da1 :  1;
        unsigned int reserved_5         : 10;
    } reg;
} aud_if_eq_clr_update_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int path_clr_ap  :  1;
        unsigned int reserved_0   :  3;
        unsigned int path_clr_da0 :  1;
        unsigned int path_clr_da1 :  1;
        unsigned int path_clr_da2 :  1;
        unsigned int path_clr_da3 :  1;
        unsigned int path_clr_ar  :  1;
        unsigned int reserved_1   :  3;
        unsigned int path_clr_ad0 :  1;
        unsigned int path_clr_ad1 :  1;
        unsigned int path_clr_ad2 :  1;
        unsigned int path_clr_ad3 :  1;
        unsigned int path_clr_ad4 :  1;
        unsigned int reserved_2   :  3;
        unsigned int i2s10_clr    :  1;
        unsigned int i2s11_clr    :  1;
        unsigned int i2s12_clr    :  1;
        unsigned int i2s13_clr    :  1;
        unsigned int i2s14_clr    :  1;
        unsigned int reserved_3   :  3;
        unsigned int da_btsrc_clr :  1;
        unsigned int ad_btsrc_clr :  1;
        unsigned int reserved_4   :  2;
    } reg;
} aud_if_path_i2s_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ap_l      :  9;
        unsigned int ram_raddr_ap_l      :  9;
        unsigned int ram_water_line_ap_l : 10;
        unsigned int afifo_empty_ap_l    :  1;
        unsigned int ram_ae_ap_l         :  1;
        unsigned int ram_af_ap_l         :  1;
        unsigned int ram_full_ap_l       :  1;
    } reg;
} aud_if_afifo_status_ap_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ap_r      :  9;
        unsigned int ram_raddr_ap_r      :  9;
        unsigned int ram_water_line_ap_r : 10;
        unsigned int afifo_empty_ap_r    :  1;
        unsigned int ram_ae_ap_r         :  1;
        unsigned int ram_af_ap_r         :  1;
        unsigned int ram_full_ap_r       :  1;
    } reg;
} aud_if_afifo_status_ap_r_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_da0_l      :  9;
        unsigned int ram_raddr_da0_l      :  9;
        unsigned int ram_water_line_da0_l : 10;
        unsigned int afifo_empty_da0_l    :  1;
        unsigned int ram_ae_da0_l         :  1;
        unsigned int ram_af_da0_l         :  1;
        unsigned int ram_full_da0_l       :  1;
    } reg;
} aud_if_afifo_status_da0_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_da0_r      :  9;
        unsigned int ram_raddr_da0_r      :  9;
        unsigned int ram_water_line_da0_r : 10;
        unsigned int afifo_empty_da0_r    :  1;
        unsigned int ram_ae_da0_r         :  1;
        unsigned int ram_af_da0_r         :  1;
        unsigned int ram_full_da0_r       :  1;
    } reg;
} aud_if_afifo_status_da0_r_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_da1_l      :  9;
        unsigned int ram_raddr_da1_l      :  9;
        unsigned int ram_water_line_da1_l : 10;
        unsigned int afifo_empty_da1_l    :  1;
        unsigned int ram_ae_da1_l         :  1;
        unsigned int ram_af_da1_l         :  1;
        unsigned int ram_full_da1_l       :  1;
    } reg;
} aud_if_afifo_status_da1_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_da1_r      :  9;
        unsigned int ram_raddr_da1_r      :  9;
        unsigned int ram_water_line_da1_r : 10;
        unsigned int afifo_empty_da1_r    :  1;
        unsigned int ram_ae_da1_r         :  1;
        unsigned int ram_af_da1_r         :  1;
        unsigned int ram_full_da1_r       :  1;
    } reg;
} aud_if_afifo_status_da1_r_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_da2      :  9;
        unsigned int ram_raddr_da2      :  9;
        unsigned int ram_water_line_da2 : 10;
        unsigned int afifo_empty_da2    :  1;
        unsigned int ram_ae_da2         :  1;
        unsigned int ram_af_da2         :  1;
        unsigned int ram_full_da2       :  1;
    } reg;
} aud_if_afifo_status_da2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_da3      :  9;
        unsigned int ram_raddr_da3      :  9;
        unsigned int ram_water_line_da3 : 10;
        unsigned int afifo_empty_da3    :  1;
        unsigned int ram_ae_da3         :  1;
        unsigned int ram_af_da3         :  1;
        unsigned int ram_full_da3       :  1;
    } reg;
} aud_if_afifo_status_da3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ar_l      :  9;
        unsigned int ram_raddr_ar_l      :  9;
        unsigned int ram_water_line_ar_l : 10;
        unsigned int ram_empty_ar_l      :  1;
        unsigned int ram_ae_ar_l         :  1;
        unsigned int ram_af_ar_l         :  1;
        unsigned int ram_full_ar_l       :  1;
    } reg;
} aud_if_afifo_status_ar_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ar_r      :  9;
        unsigned int ram_raddr_ar_r      :  9;
        unsigned int ram_water_line_ar_r : 10;
        unsigned int ram_empty_ar_r      :  1;
        unsigned int ram_ae_ar_r         :  1;
        unsigned int ram_af_ar_r         :  1;
        unsigned int ram_full_ar_r       :  1;
    } reg;
} aud_if_afifo_status_ar_r_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ad0_l      :  9;
        unsigned int ram_raddr_ad0_l      :  9;
        unsigned int ram_water_line_ad0_l : 10;
        unsigned int ram_empty_ad0_l      :  1;
        unsigned int ram_ae_ad0_l         :  1;
        unsigned int ram_af_ad0_l         :  1;
        unsigned int ram_full_ad0_l       :  1;
    } reg;
} aud_if_afifo_status_ad0_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ad0_r      :  9;
        unsigned int ram_raddr_ad0_r      :  9;
        unsigned int ram_water_line_ad0_r : 10;
        unsigned int ram_empty_ad0_r      :  1;
        unsigned int ram_ae_ad0_r         :  1;
        unsigned int ram_af_ad0_r         :  1;
        unsigned int ram_full_ad0_r       :  1;
    } reg;
} aud_if_afifo_status_ad0_r_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ad1_l      :  9;
        unsigned int ram_raddr_ad1_l      :  9;
        unsigned int ram_water_line_ad1_l : 10;
        unsigned int ram_empty_ad1_l      :  1;
        unsigned int ram_ae_ad1_l         :  1;
        unsigned int ram_af_ad1_l         :  1;
        unsigned int ram_full_ad1_l       :  1;
    } reg;
} aud_if_afifo_status_ad1_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ad1_r      :  9;
        unsigned int ram_raddr_ad1_r      :  9;
        unsigned int ram_water_line_ad1_r : 10;
        unsigned int ram_empty_ad1_r      :  1;
        unsigned int ram_ae_ad1_r         :  1;
        unsigned int ram_af_ad1_r         :  1;
        unsigned int ram_full_ad1_r       :  1;
    } reg;
} aud_if_afifo_status_ad1_r_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ad2_l      :  9;
        unsigned int ram_raddr_ad2_l      :  9;
        unsigned int ram_water_line_ad2_l : 10;
        unsigned int ram_empty_ad2_l      :  1;
        unsigned int ram_ae_ad2_l         :  1;
        unsigned int ram_af_ad2_l         :  1;
        unsigned int ram_full_ad2_l       :  1;
    } reg;
} aud_if_afifo_status_ad2_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ad2_r      :  9;
        unsigned int ram_raddr_ad2_r      :  9;
        unsigned int ram_water_line_ad2_r : 10;
        unsigned int ram_empty_ad2_r      :  1;
        unsigned int ram_ae_ad2_r         :  1;
        unsigned int ram_af_ad2_r         :  1;
        unsigned int ram_full_ad2_r       :  1;
    } reg;
} aud_if_afifo_status_ad2_r_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ad3_l      :  9;
        unsigned int ram_raddr_ad3_l      :  9;
        unsigned int ram_water_line_ad3_l : 10;
        unsigned int ram_empty_ad3_l      :  1;
        unsigned int ram_ae_ad3_l         :  1;
        unsigned int ram_af_ad3_l         :  1;
        unsigned int ram_full_ad3_l       :  1;
    } reg;
} aud_if_afifo_status_ad3_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ad3_r      :  9;
        unsigned int ram_raddr_ad3_r      :  9;
        unsigned int ram_water_line_ad3_r : 10;
        unsigned int ram_empty_ad3_r      :  1;
        unsigned int ram_ae_ad3_r         :  1;
        unsigned int ram_af_ad3_r         :  1;
        unsigned int ram_full_ad3_r       :  1;
    } reg;
} aud_if_afifo_status_ad3_r_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_waddr_ad4      :  9;
        unsigned int ram_raddr_ad4      :  9;
        unsigned int ram_water_line_ad4 : 10;
        unsigned int ram_empty_ad4      :  1;
        unsigned int ram_ae_ad4         :  1;
        unsigned int ram_af_ad4         :  1;
        unsigned int ram_full_ad4       :  1;
    } reg;
} aud_if_afifo_status_ad4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ring_buffer_overflow_ar_l  :  1;
        unsigned int ring_buffer_overflow_ar_r  :  1;
        unsigned int reserved_0                 :  2;
        unsigned int ring_buffer_overflow_ad0_l :  1;
        unsigned int ring_buffer_overflow_ad0_r :  1;
        unsigned int reserved_1                 :  2;
        unsigned int ring_buffer_overflow_ad1_l :  1;
        unsigned int ring_buffer_overflow_ad1_r :  1;
        unsigned int reserved_2                 :  2;
        unsigned int ring_buffer_overflow_ad2_l :  1;
        unsigned int ring_buffer_overflow_ad2_r :  1;
        unsigned int reserved_3                 :  2;
        unsigned int ring_buffer_overflow_ad3_l :  1;
        unsigned int ring_buffer_overflow_ad3_r :  1;
        unsigned int reserved_4                 :  2;
        unsigned int ring_buffer_overflow_ad4   :  1;
        unsigned int reserved_5                 : 11;
    } reg;
} aud_if_debug_flag_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int apda0_da0_fast_num : 16;
        unsigned int apda0_ap_fast_num  : 16;
    } reg;
} aud_if_debug_counter_apda0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mixda_da0_fast_num : 16;
        unsigned int mixda_da1_fast_num : 16;
    } reg;
} aud_if_debug_counter_mixerda_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_lost_data_num_da0 : 16;
        unsigned int st_data_dly_num_da0  : 16;
    } reg;
} aud_if_debug_counter_st_da0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int st_lost_data_num_da1 : 16;
        unsigned int st_data_dly_num_da1  : 16;
    } reg;
} aud_if_debug_counter_st_da1_t;

#endif
