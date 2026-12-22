/* SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 * Copyright (c) 2022, MediaTek Inc.
 */

#ifndef __MTK_DPMAIF_H__
#define __MTK_DPMAIF_H__

#include "mtk_dev.h"

int mtk_pcie_data_init(struct mtk_md_dev *mdev);
int mtk_pcie_data_exit(struct mtk_md_dev *mdev);
extern void xiaomi_release_dpmaif_memory(void);
extern void xiaomi_modem_cpu_cfg_set(int level);
void t800_send_set_CPU_freq_uevent(int id, int value1, int value2, int value3);

#endif /* __MTK_DPMAIF_H__ */
