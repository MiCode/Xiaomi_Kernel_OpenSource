/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: head file for Sensorhub <-> AP ipc tags.
 *
 */

#ifndef __IPC_TAGS_SH_AP_H__
#define __IPC_TAGS_SH_AP_H__

enum ipc_tags_sh_ap_e
{
    TAG_SH_RESERVED = 0,

    TAG_SH_PM_AP_SR,

    TAG_SH_DFX,

    TAG_SH_PM_WKUP_AP_TEST,
    TAG_SH_WKUP_SH_TEST,

    TAG_SH_SENSOR_FRAMEWORK,

    TAG_SH_REGULATOR,

    TAG_SH_CONNECTIVITY,

    TAG_SH_TIME_SYNC,

    TAG_SH_OIS,

    TAG_SH_USER_RESET,

    TAG_SH_AOC_REE,

    TAG_SH_AOC_CAM,

    TAG_SH_HALL,

    TAG_SH_CHRE,

    TAG_SH_LOG_LEVEL_PRINT_MODULES,

    TAG_SH_MEMDUMP,

    TAG_SH_MM_INFO,

    TAG_SH_IRQLOCK_SW,

    TAG_SH_PM_SCREEN_EVENT,

    TAG_SH_DL,

    TAG_SH_SENSORINFO,

    TAG_SH_THP,

    TAG_SH_CMD_TRANS,

    TAG_SH_RPROC,

    TAG_SH_SR_DFX,

    TAG_SH_PM_AP_POWER,

    TAG_SH_ADV4101,

    TAG_SH_MAX_NUM,
};

enum ipc_tags_sh_ap_secure
{

    TAG_SH_TUI_TEE = 0,

    TAG_SH_TEE_GNSS_TIME_LOCATION,

    TAG_SH_MAX_SECURE_NUM,
};

#endif
