// SPDX-License-Identifier: GPL-2.0-only
/*
 * MPMIC MDR(Maintenance Data Record)
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */
#ifndef _XRING_COMMON_H_
#define _XRING_COMMON_H_

#include "mt66xx_reg.h"

#if (CFG_BYPASS_PMIC == 1)
#define PROJECT_O2S  "dijun"
#define PROJECT_O80  "jinghu"
#define PROJECT_O81A "violin"
#define SET_MT6376_REG90 "set_chip pmic 0x00 0x90 "
#define SET_MT6376_REG51 "set_chip pmic 0x00 0x51 "
#define GET_MT6376_REG90 "get_chip pmic 0x00 0x90"
#define GET_MT6376_REG51 "get_chip pmic 0x00 0x51"
#define GET_REG_SIZE 50
#define NORMAL_MODE_BIT  0x7f
#define UDS_MODE_BIT     0xfd

uint32_t get_pmic_reg(struct GLUE_INFO *prGlueInfo, char *pcCommand, int i4TotalLen);
uint32_t set_pmic_reg(struct GLUE_INFO *prGlueInfo, char *pcCommand, int i4TotalLen);
uint32_t pmic_reg_off_pswvb(char *result, uint32_t clear_bit);
void pmic_bypass(struct GLUE_INFO *prGlueInfo);
#endif

#if (CFG_XRING_EAP_IDC3 == 1)
void GetIDCConfig(struct platform_device *pdev, struct mt66xx_chip_info *chip_info);
#endif

uint32_t kalGetCpuBoostThreshold(struct mt66xx_chip_info *chip_info);
#endif
