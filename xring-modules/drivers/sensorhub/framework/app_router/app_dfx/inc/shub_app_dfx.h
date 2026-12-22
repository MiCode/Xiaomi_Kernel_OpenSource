/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef __APP_DFX_H__
#define __APP_DFX_H__
#include <dt-bindings/xring/common/sensorhub/sensor_framework/app_router_protocol.h>
#include <dt-bindings/xring/common/sensorhub/sensor_framework/xr_sensor_protocol.h>
#include <dt-bindings/xring/common/sensorhub/sensor_framework/xrs_dfx_common.h>

int shub_app_dfx_init(void);
void xrs_dfx_sh2ap_trace(uint64_t trace_mask, struct xrs_ipc_adt_packet *packet);
void xrs_dfx_ap2sh_trace(uint64_t trace_mask, struct xrs_ipc_adt_packet *packet);


#endif  /* __APP_DFX_H__ */
