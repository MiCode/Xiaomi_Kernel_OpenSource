/* SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 * Copyright (c) 2022, MediaTek Inc.
 */

#ifndef __XIAOMI_EXTEND_PCIE__
#define __XIAOMI_EXTEND_PCIE__
#include "mtk_dev.h"
/*****************xiaomi macro*****************************/
#define CONFIG_PM_NO_XM_OPTIMIZE
#define CONFIG_TPUT_XM_OPTIMIZE

/*****************global variable*****************************/
extern struct mtk_md_dev *g_t800_mdev;
extern int g_channel_error_times_thresh;
/*****************global function*****************************/
extern void xiaomi_modem_cpu_set(int level);
extern void test_pm_suspend(void);
extern void test_pm_resume(void);
extern void t800_send_monitor_to_fsm(int id, int value1, int value2, int value3);
extern void xiaomi_modem_vq_status(int status, int tx);
extern void xiaomi_modem_tx_reload(void *p_dcb);
#endif /* __XIAOMI_EXTEND_PCIE__ */

