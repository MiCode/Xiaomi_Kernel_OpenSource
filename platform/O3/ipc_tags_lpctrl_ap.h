/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: head file for Lpctrl <-> AP ipc tags.
 *
 */

#ifndef __IPC_TAGS_LPCTRL_AP_H__
#define __IPC_TAGS_LPCTRL_AP_H__

enum ipc_tags_lpctrl_ap_e
{
    TAG_LP_RESERVED = 0,

    TAG_LP_SH_RST,
    TAG_LP_AP_DFX_VOTE,

    TAG_LP_MDR,

    TAG_LP_AUDIO_RST,

    TAG_LP_VOTE_GPU_POWER,

    TAG_LP_PM_DATA,

    TAG_LP_DMD,

    TAG_LP_SAT,

    TAG_LP_HPM,

    TAG_LP_MAX_NUM
};

#endif
