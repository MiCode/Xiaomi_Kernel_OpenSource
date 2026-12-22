/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef __SHUB_SHM_TX_H__
#define __SHUB_SHM_TX_H__
#include <linux/types.h>
#include <dt-bindings/xring/common/sensorhub/sensor_framework/direct_channel_protocol.h>
#include <dt-bindings/xring/platform-specific/sensorhub_ddr_layout.h>

int shm_manager_init(void);
int shub_shm_read_packet(void *out_buf, uint32_t out_buf_len, uint32_t *real_out_size);
bool shub_shm_has_packet(void);
int shub_shm_get_manager_info(struct xrs_shm_manager *info);
void shm_manager_uninit(void);
#endif /* __SHUB_SHM_TX_H__ */
