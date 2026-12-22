/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef __VPU_SDK_INTF_H__
#define __VPU_SDK_INTF_H__

#include "command_defines.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*daemon_report_msg)(vsi_v4l2_msg *pmsg, void* context);

int register_msg_callback(daemon_report_msg fn, void *inst, void *context);
void* create_new_inst(vsi_v4l2_msg *msg);
void destroy_inst(void *inst, vsi_v4l2_msg *msg);
int get_hw_codec_info(struct vsi_v4l2_dev_info *hwinfo);
void send_cmd_to_daemon(void *h, vsi_v4l2_msg *msg);
void init_codec_env();
void deinit_codec_env();
#ifdef __cplusplus
}
#endif
#endif
