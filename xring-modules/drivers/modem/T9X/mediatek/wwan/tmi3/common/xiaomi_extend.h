/* SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 * Copyright (c) 2022, MediaTek Inc.
 */

#ifndef __XIAOMI_EXTEND_PCIE__
#define __XIAOMI_EXTEND_PCIE__
#include "mtk_dev.h"
#include <linux/tcp.h>
/*****************xiaomi macro*****************************/
#define CONFIG_SOCKET_INFOR_LOOKUP
#define CONFIG_PM_XM_OPTIMIZE
#define CONFIG_TPUT_XM_OPTIMIZE
#define CONFIG_LINKERR_RECOVERY
//#define CONFIG_RPM_POWER_OFF
#define CONFIG_XIAOMI_MD_PARA
#define XIAOMI_DPMAIF_MEMORY_OPTI
//#define CONFIG_TPUT_XM_LATENCY_OPTIMIZE
#define CONFIG_XIAOMI_STABILITY
#define CONFIG_XIAOMI_USE_XIAOMI_POWERONOFF
#define CONFIG_XIAOMI_REMOVE_ADDR

#define CONFIG_XIAOMI_VQ_FULL_RECOVERY //depend on CONFIG_TPUT_XM_OPTIMIZE
#define NET_NUM_MAX  (4)
/***********************************xiaomi modem recovery start***/
//MTK_UEVENT_MODEM_MONITOR
enum modem_monitor_subid_type {
	MODEM_MONITOR_START = 0,
	MODEM_MONITOR_RECOVERY_FAIL,//discard
	MODEM_MONITOR_TPUT_SPEED,
	MODEM_MONITOR_CRASH,
	MODEM_MONITOR_REBOOT,
	MODEM_MONITOR_PCIE_ERR,
	MODEM_MONITOR_DRV_FATAL,
	MODEM_MONITOR_FAULTB = 7,
	MODEM_MONITOR_865CREASON = 8,
	MODEM_MONITOR_TEST = 9,
	MODEM_MONITOR_VQ_FULL = 10,
	MODEM_MONITOR_TRB_SRV = 11,
	MODEM_MONITOR_DATA_TRANS = 12,
	MODEM_MONITOR_CTL_CH_FAIL = 13,
	MODEM_MONITOR_RGU = 14,
	MODEM_MONITOR_MMOP_FAIL = 15,
	MODEM_MONITOR_FATAL = 16,
	MODEM_MONITOR_MAX
};

//MTK_UEVENT_RECOVERY
enum modem_recovery_subid_type {
	MODEM_RECOVERY_START = 0,
	MODEM_RECOVERY_DPMAIF_FAIL,
	MODEM_RECOVERY_TX_MEMORY,
	MODEM_RECOVERY_NODUMP_CRASH,
	MODEM_RECOVERY_LINKERR,
	MODEM_RECOVERY_LINKERR2,
	MODEM_RECOVERY_PROBE_FAIL
};

//MODEM_PARA_ID_FEATURE_SWITCH  feature id
#define MEFEATURE_TYPE_ID_PM_OPTI 59
#define MEFEATURE_TYPE_ID_PCIE_LATENCY 60


/*****************global variable*****************************/
extern struct mtk_md_dev *g_t800_mdev;
extern bool g_t800_recovery_ongoing_flag;
extern bool g_t800_recovery_nodump_flag;
extern int g_xiaomi_debug_level;
#ifdef CONFIG_LINKERR_RECOVERY
extern int g_channel_error_times_thresh;
#endif
/*****************global function*****************************/
#ifdef CONFIG_TPUT_XM_OPTIMIZE
extern void xiaomi_modem_cpu_set(int level);
extern void xiaomi_dltput_calc(int ms);
extern __u64 g_dl_total;
extern __u64 g_ul_total;
extern __u64 g_ul_nack_total;
extern unsigned int xiaomi_get_dcb_activecnt(struct net_device *dev);
extern void *xiaomi_get_dcb(struct net_device *dev);
extern struct net_device *xiaomi_modem_net_st[];
extern void xiaomi_modem_budget_reload(int budget);
extern void xiaomi_modem_ddr_set(unsigned int freq);
extern unsigned int xiaomi_get_dcb_activecnt(struct net_device *dev);
extern void *xiaomi_get_dcb(struct net_device *dev);
extern void xiaomi_napi_affinity(struct net_device *dev);
#ifdef CONFIG_TPUT_XM_LATENCY_OPTIMIZE
extern void xiaomi_modem_latency_set(bool flag);
#endif
#ifdef CONFIG_XIAOMI_VQ_FULL_RECOVERY
extern void xiaomi_vq_full_recovery(void);
#endif
#endif
#ifdef CONFIG_PM_XM_OPTIMIZE
extern void test_pm_suspend(void);
extern void test_pm_resume(void);
extern bool g_pm_optimize_flag;
#endif
#ifdef XIAOMI_DPMAIF_MEMORY_OPTI
void *xiaomi_kcalloc_dpmaif_memory(size_t cout, size_t size);
void xiaomi_free_dpmaif_memory(void *ptr);
#endif
#ifdef CONFIG_SOCKET_INFOR_LOOKUP
extern int xiaomi_modem_get_socket_tcpv4(__be32 saddr, __be16 sport, __be32 daddr, __be16 dport, struct tcp_info *info);
#endif
extern void t800_send_monitor_to_fsm(int id, int value1, int value2, int value3);
extern void t800_send_monitor_uevent(int id, int value1, int value2, int value3);
extern void t800_send_platform_uevent(int id, int sub_id, int value1, int value2, int value3);
extern void t800_send_platform_uevent_flag(bool async, int id, int sub_id, int value1, int value2, int value3);
extern void t800_send_uevent(int id, int sub_id, int value1, int value2, int value3);
extern void t800_send_recovery_uevent(int value1, int value2);
extern void xiaomi_modem_vq_status(int status, int tx);
extern int mtk_pwrctl_trigger_MDEE(void);
#endif /* __XIAOMI_EXTEND_PCIE__ */

