/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: common head file for sensorhub dfx
 *
 */

#ifndef __SENSORHUB_DFX_H__
#define __SENSORHUB_DFX_H__

#include "ipc_resource.h"
#include "sensorhub_ddr_layout.h"
#include "sh_ipc_resource.h"
#include "mntn/mdr_subtype_exception.h"

#define SH_DFX_AP_LP_VC_ID     (IPC_VC_PERI_NS_AP_LP_COMMON_1)
#define SH_DFX_AP_SH_VC_ID     (SHUB_IPC_VC_LPIS_NS_AP_SH_DEFAULT)
#define SH_DFX_FIRQ_CHANNEL    (0)
#define SH_REG_DEFAULT_BYTES   (4)

#define SH_FLAG_LOGS_SHIFT      (29)
#define SH_FLAG_LOGS_MASK       (0xE0000000)
#define SH_RST_DONE_FLAG_VALUE  (0x1)
#define SH_LOGS_DONE_SH_VALUE   (0x2)
#define SH_LOGS_DONE_LP_VALUE   (0x4)

#define SH_LOGS_DONE_SH         (SH_LOGS_DONE_SH_VALUE << SH_FLAG_LOGS_SHIFT)
#define SH_LOGS_DONE_LP         (SH_LOGS_DONE_LP_VALUE << SH_FLAG_LOGS_SHIFT)
#define SH_RST_DONE_LP          (SH_RST_DONE_FLAG_VALUE << SH_FLAG_LOGS_SHIFT)

#define SH_MASK_IPC_RECV_TMO_MASK   (0x20000)

#define SH_FLAG_IRQ_NUM_SHIFT   (4)
#define SH_FLAG_IRQ_NUM_MASK    (0x1FF0)

#define FLAG_SH_RESET_POWER_DOWN    (0x10)

#define SH_LOG_HEAD_WR_OFFSET     (SHUB_NS_DDR_LOG_BUFFER_SIZE - 0x10)

#define SH_DFX_NETLINK_UNIT         (25)
#define SH_DFX_MSG_MAX_LEN          (60)
#define SH_DFX_MSG_HEAD_KERNEL_LOG  "SH_K:LOG"
#define SH_DFX_MSG_HEAD_KERNEL_ALL  "SH_K:ALL"

#define SH_DFX_NODE_DEV_NAME        "shub_log"

#define SH_DFX_MAP_MAX_SIZE         (SHUB_NS_DDR_LOG_BUFFER_SIZE + SHUB_NS_DDR_DUMP_SIZE + \
                                     SHUB_NS_DDR_SHM_DTS_SIZE + SHUB_NS_DDR_SHM_FIRQ_SIZE + \
                                     SHUB_NS_DDR_SHM_IPC_SIZE + SHUB_NS_DDR_CONN_DFD_SIZE)

#define MSG_SH_BOOT_READY_FLAG            (0x1)
#define MSG_SH_RECOVERY_OS_READY_FLAG     (0x2)
#define MSG_SH_RECOVERY_ALL_READY_FLAG    (0x4)

#define SH_XRISP_AP_CAM_POWER_STATUS_SIZE      (4)
#define SH_XRISP_AP_CAM_ACTRL_BMRW_SHIFT       (16)
#define SH_XRISP_SH_CAM_POWER_STATUS_MASK      BIT(1)
#define SH_XRISP_SH_CAM_CRASH_STATUS_MASK      BIT(2)
#define SH_XRISP_SH_CAM_POWER_STATUS_IDLE      (0)

enum SHUB_DFX_ALARM_FAULT_ID {
	SHUB_ID_DFX_TEST = 921003000,
};

#define SH_CFG_DFX_REGS_SIZE        (4)

#define WRAP_MODID_SHUB_AITP_ERR    (MODID_SHUB_AITP_ERR)
#define WRAP_SHUB_AITP_ERR          (SHUB_AITP_ERR)

struct shub_dfx_alarm_head {
	uint32_t fault_id;
	uint32_t time_low;
	uint32_t time_high;
};

#endif
