/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * Description: sensorhub ipc resource number
 *
 */
#ifndef __SH_IPC_RESOURCE__
#define __SH_IPC_RESOURCE__
#include "ipc_resource.h"

#define SHUB_IPC1_VC_PERI_NS_AP_SH                  IPC_VC_PERI_NS_AP_SH_RESV

#define SHUB_IPC0_VC_PERI_S_AP_SH                   IPC_VC_PERI_S_AP_SH_RESV

#define SHUB_IPC3_VC_PERI_NS_AP_SH                  IPC_VC_PERI_NS_AP_SH_RESV_VIRT

#define SHUB_IPC_VC_LPIS_NS_AP_SH_DATA              IPC_VC_LPIS_NS_AP_SH_DATA
#define SHUB_IPC_VC_LPIS_NS_AP_SH_TP                IPC_VC_LPIS_NS_AP_SH_TP
#define SHUB_IPC_VC_LPIS_NS_AP_SH_DEFAULT           IPC_VC_LPIS_NS_AP_SH_DEFAULT
#define SHUB_IPC_VC_LPIS_NS_AP_SH_AOD               IPC_VC_LPIS_NS_AP_SH_AOD
#define SHUB_IPC_VC_LPIS_NS_AP_SH_AOC               IPC_VC_LPIS_NS_AP_SH_AOC
#define SHUB_IPC_VC_LPIS_NS_AP_SH_OIS               IPC_VC_LPIS_NS_AP_SH_OIS
#define SHUB_IPC_VC_LPIS_NS_ISP_SH_BACKUP           IPC_VC_LPIS_NS_ISP_SH_BACKUP
#define SHUB_IPC_VC_LPIS_NS_SH_ADSP_TRACE           IPC_VC_LPIS_NS_SH_ADSP_TRACE
#define SHUB_IPC_VC_LPIS_NS_SH_ADSP_TA              IPC_VC_LPIS_NS_SH_ADSP_TA
#define SHUB_IPC_VC_LPIS_NS_AP_SH_CHRE              IPC_VC_LPIS_NS_AP_SH_AOD

#define SHUB_IPC_VC_LPIS_S_AP_SH_SEC                IPC_VC_LPIS_S_AP_SH_SEC
#define SHUB_IPC_VC_LPIS_S_LP_SH_PWR_CTRL           IPC_VC_LPIS_S_LP_SH_PWR_CTRL

#define SHUB_IPC_VC_XRSE0_SENSORHUB_XRSE            IPC_VC_XRSE0_SENSORHUB_XRSE

#define SH_FTEST_AP_SH_VC_ID                        SHUB_IPC_VC_LPIS_NS_AP_SH_DATA

#endif
