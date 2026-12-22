/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef __SHUB_CONN_IPC_IF_H__
#define __SHUB_CONN_IPC_IF_H__

#include <dt-bindings/xring/platform-specific/sensorhub_connap.h>
#include <dt-bindings/xring/platform-specific/sensorhub_ddr_layout.h>

#define CONN_IPC_DATA_MAX_SIZE 32

struct conn_to_shub_msg {
	enum shub_conn_module_e module;
	enum shub_conn_driver_state_e state;
};

struct shub_conn_to_ap_msg {
	uint8_t data[CONN_IPC_DATA_MAX_SIZE];
	uint16_t len;
	enum shub_conn_module_e module;
	enum shub_conn_request_cmd_e request_cmd;
};

typedef void (*shub_conn_ipc_cb)(struct shub_conn_to_ap_msg *shub_request_msg);

void shub_conn_notify_state(struct conn_to_shub_msg *to_shub_msg);

void shub_conn_regist_callback(enum shub_conn_module_e module, shub_conn_ipc_cb cb_for_shub);

#endif /* __SHUB_CONN_IPC_IF_H__ */
