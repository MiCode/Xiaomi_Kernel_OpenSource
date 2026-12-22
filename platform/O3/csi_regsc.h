/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#ifndef CSI_REGSC_REGIF_H
#define CSI_REGSC_REGIF_H

#define CSI_REGSC_RSC_BOOT_MODE                        0x0000
#define CSI_REGSC_RSC_BOOT_MODE_SEL_SHIFT                     0
#define CSI_REGSC_RSC_BOOT_MODE_SEL_MASK                      0x00000007
#define CSI_REGSC_RSC_BOOT_MODE_SL_SHIFT                      4
#define CSI_REGSC_RSC_BOOT_MODE_SL_MASK                       0x00000010
#define CSI_REGSC_RSC_BOOT_MODE_ST_SHIFT                      5
#define CSI_REGSC_RSC_BOOT_MODE_ST_MASK                       0x00000020
#define CSI_REGSC_RSC_BOOT_MODE_PD_SHIFT                      6
#define CSI_REGSC_RSC_BOOT_MODE_PD_MASK                       0x00000040
#define CSI_REGSC_RSC_BOOT_MODE_PU_SHIFT                      7
#define CSI_REGSC_RSC_BOOT_MODE_PU_MASK                       0x00000080
#define CSI_REGSC_RSC_BOOT_MODE_DS0_SHIFT                     8
#define CSI_REGSC_RSC_BOOT_MODE_DS0_MASK                      0x00000100
#define CSI_REGSC_RSC_BOOT_MODE_DS1_SHIFT                     9
#define CSI_REGSC_RSC_BOOT_MODE_DS1_MASK                      0x00000200
#define CSI_REGSC_RSC_BOOT_MODE_DS2_SHIFT                     10
#define CSI_REGSC_RSC_BOOT_MODE_DS2_MASK                      0x00000400
#define CSI_REGSC_RSC_BOOT_MODE_DS3_SHIFT                     11
#define CSI_REGSC_RSC_BOOT_MODE_DS3_MASK                      0x00000800
#define CSI_REGSC_RSC_BOOT_MODE_RES_SHIFT                     12
#define CSI_REGSC_RSC_BOOT_MODE_RES_MASK                      0x0000f000
#define CSI_REGSC_RSC_XRSE_BOOT_MEM                    0x0004
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_SEL_SHIFT                 0
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_SEL_MASK                  0x00000007
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_SL_SHIFT                  4
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_SL_MASK                   0x00000010
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_ST_SHIFT                  5
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_ST_MASK                   0x00000020
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_PD_SHIFT                  6
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_PD_MASK                   0x00000040
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_PU_SHIFT                  7
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_PU_MASK                   0x00000080
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_DS0_SHIFT                 8
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_DS0_MASK                  0x00000100
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_DS1_SHIFT                 9
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_DS1_MASK                  0x00000200
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_DS2_SHIFT                 10
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_DS2_MASK                  0x00000400
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_DS3_SHIFT                 11
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_DS3_MASK                  0x00000800
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_RES_SHIFT                 12
#define CSI_REGSC_RSC_XRSE_BOOT_MEM_RES_MASK                  0x0000f000
#define CSI_REGSC_RSC_TEST_MODE                        0x0008
#define CSI_REGSC_RSC_TEST_MODE_SEL_SHIFT                     0
#define CSI_REGSC_RSC_TEST_MODE_SEL_MASK                      0x00000007
#define CSI_REGSC_RSC_TEST_MODE_SL_SHIFT                      4
#define CSI_REGSC_RSC_TEST_MODE_SL_MASK                       0x00000010
#define CSI_REGSC_RSC_TEST_MODE_ST_SHIFT                      5
#define CSI_REGSC_RSC_TEST_MODE_ST_MASK                       0x00000020
#define CSI_REGSC_RSC_TEST_MODE_PD_SHIFT                      6
#define CSI_REGSC_RSC_TEST_MODE_PD_MASK                       0x00000040
#define CSI_REGSC_RSC_TEST_MODE_PU_SHIFT                      7
#define CSI_REGSC_RSC_TEST_MODE_PU_MASK                       0x00000080
#define CSI_REGSC_RSC_TEST_MODE_DS0_SHIFT                     8
#define CSI_REGSC_RSC_TEST_MODE_DS0_MASK                      0x00000100
#define CSI_REGSC_RSC_TEST_MODE_DS1_SHIFT                     9
#define CSI_REGSC_RSC_TEST_MODE_DS1_MASK                      0x00000200
#define CSI_REGSC_RSC_TEST_MODE_DS2_SHIFT                     10
#define CSI_REGSC_RSC_TEST_MODE_DS2_MASK                      0x00000400
#define CSI_REGSC_RSC_TEST_MODE_DS3_SHIFT                     11
#define CSI_REGSC_RSC_TEST_MODE_DS3_MASK                      0x00000800
#define CSI_REGSC_RSC_TEST_MODE_RES_SHIFT                     12
#define CSI_REGSC_RSC_TEST_MODE_RES_MASK                      0x0000f000
#define CSI_REGSC_RSC_GPIO_210                         0x000c
#define CSI_REGSC_RSC_GPIO_210_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_210_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_210_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_210_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_210_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_210_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_210_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_210_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_210_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_210_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_210_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_210_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_210_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_210_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_210_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_210_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_210_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_210_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_210_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_210_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_211                         0x0010
#define CSI_REGSC_RSC_GPIO_211_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_211_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_211_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_211_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_211_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_211_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_211_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_211_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_211_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_211_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_211_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_211_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_211_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_211_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_211_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_211_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_211_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_211_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_211_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_211_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_212                         0x0014
#define CSI_REGSC_RSC_GPIO_212_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_212_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_212_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_212_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_212_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_212_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_212_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_212_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_212_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_212_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_212_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_212_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_212_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_212_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_212_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_212_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_212_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_212_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_212_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_212_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_213                         0x1000
#define CSI_REGSC_RSC_GPIO_213_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_213_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_213_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_213_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_213_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_213_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_213_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_213_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_213_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_213_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_213_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_213_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_213_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_213_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_213_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_213_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_213_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_213_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_213_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_213_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_214                         0x1004
#define CSI_REGSC_RSC_GPIO_214_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_214_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_214_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_214_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_214_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_214_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_214_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_214_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_214_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_214_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_214_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_214_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_214_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_214_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_214_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_214_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_214_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_214_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_214_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_214_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_215                         0x0018
#define CSI_REGSC_RSC_GPIO_215_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_215_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_215_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_215_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_215_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_215_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_215_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_215_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_215_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_215_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_215_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_215_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_215_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_215_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_215_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_215_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_215_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_215_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_215_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_215_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_216                         0x001c
#define CSI_REGSC_RSC_GPIO_216_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_216_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_216_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_216_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_216_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_216_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_216_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_216_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_216_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_216_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_216_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_216_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_216_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_216_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_216_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_216_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_216_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_216_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_216_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_216_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_217                         0x0020
#define CSI_REGSC_RSC_GPIO_217_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_217_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_217_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_217_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_217_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_217_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_217_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_217_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_217_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_217_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_217_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_217_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_217_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_217_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_217_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_217_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_217_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_217_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_217_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_217_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_218                         0x0024
#define CSI_REGSC_RSC_GPIO_218_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_218_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_218_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_218_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_218_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_218_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_218_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_218_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_218_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_218_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_218_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_218_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_218_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_218_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_218_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_218_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_218_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_218_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_218_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_218_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_219                         0x0028
#define CSI_REGSC_RSC_GPIO_219_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_219_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_219_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_219_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_219_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_219_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_219_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_219_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_219_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_219_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_219_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_219_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_219_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_219_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_219_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_219_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_219_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_219_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_219_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_219_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_220                         0x002c
#define CSI_REGSC_RSC_GPIO_220_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_220_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_220_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_220_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_220_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_220_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_220_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_220_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_220_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_220_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_220_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_220_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_220_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_220_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_220_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_220_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_220_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_220_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_220_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_220_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_221                         0x0030
#define CSI_REGSC_RSC_GPIO_221_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_221_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_221_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_221_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_221_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_221_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_221_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_221_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_221_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_221_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_221_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_221_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_221_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_221_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_221_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_221_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_221_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_221_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_221_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_221_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_222                         0x0034
#define CSI_REGSC_RSC_GPIO_222_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_222_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_222_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_222_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_222_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_222_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_222_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_222_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_222_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_222_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_222_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_222_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_222_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_222_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_222_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_222_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_222_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_222_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_222_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_222_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_223                         0x0038
#define CSI_REGSC_RSC_GPIO_223_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_223_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_223_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_223_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_223_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_223_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_223_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_223_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_223_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_223_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_223_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_223_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_223_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_223_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_223_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_223_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_223_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_223_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_223_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_223_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_224                         0x003c
#define CSI_REGSC_RSC_GPIO_224_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_224_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_224_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_224_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_224_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_224_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_224_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_224_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_224_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_224_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_224_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_224_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_224_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_224_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_224_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_224_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_224_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_224_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_224_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_224_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_225                         0x0040
#define CSI_REGSC_RSC_GPIO_225_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_225_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_225_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_225_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_225_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_225_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_225_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_225_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_225_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_225_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_225_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_225_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_225_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_225_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_225_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_225_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_225_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_225_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_225_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_225_RES_MASK                       0x0000f000
#define CSI_REGSC_RSC_GPIO_226                         0x0044
#define CSI_REGSC_RSC_GPIO_226_SEL_SHIFT                      0
#define CSI_REGSC_RSC_GPIO_226_SEL_MASK                       0x00000007
#define CSI_REGSC_RSC_GPIO_226_SL_SHIFT                       4
#define CSI_REGSC_RSC_GPIO_226_SL_MASK                        0x00000010
#define CSI_REGSC_RSC_GPIO_226_ST_SHIFT                       5
#define CSI_REGSC_RSC_GPIO_226_ST_MASK                        0x00000020
#define CSI_REGSC_RSC_GPIO_226_PD_SHIFT                       6
#define CSI_REGSC_RSC_GPIO_226_PD_MASK                        0x00000040
#define CSI_REGSC_RSC_GPIO_226_PU_SHIFT                       7
#define CSI_REGSC_RSC_GPIO_226_PU_MASK                        0x00000080
#define CSI_REGSC_RSC_GPIO_226_DS0_SHIFT                      8
#define CSI_REGSC_RSC_GPIO_226_DS0_MASK                       0x00000100
#define CSI_REGSC_RSC_GPIO_226_DS1_SHIFT                      9
#define CSI_REGSC_RSC_GPIO_226_DS1_MASK                       0x00000200
#define CSI_REGSC_RSC_GPIO_226_DS2_SHIFT                      10
#define CSI_REGSC_RSC_GPIO_226_DS2_MASK                       0x00000400
#define CSI_REGSC_RSC_GPIO_226_DS3_SHIFT                      11
#define CSI_REGSC_RSC_GPIO_226_DS3_MASK                       0x00000800
#define CSI_REGSC_RSC_GPIO_226_RES_SHIFT                      12
#define CSI_REGSC_RSC_GPIO_226_RES_MASK                       0x0000f000

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_boot_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_xrse_boot_mem_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_test_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_210_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_211_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_212_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_213_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_214_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_215_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_216_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_217_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_218_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_219_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_220_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_221_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_222_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_223_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_224_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_225_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sel        :  3;
        unsigned int reserved_0 :  1;
        unsigned int sl         :  1;
        unsigned int st         :  1;
        unsigned int pd         :  1;
        unsigned int pu         :  1;
        unsigned int ds0        :  1;
        unsigned int ds1        :  1;
        unsigned int ds2        :  1;
        unsigned int ds3        :  1;
        unsigned int res        :  4;
        unsigned int _bm_       : 16;
    } reg;
} csi_regsc_rsc_gpio_226_t;

#endif
