/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef __APP_ROUTER_ADT__
#define __APP_ROUTER_ADT__
#include "../private_inc/shub_buffer.h"
#include "shub_port.h"
#include <dt-bindings/xring/common/sensorhub/sensor_framework/app_router_protocol.h>
#include <linux/timer.h>
#include <linux/types.h>

struct adt_ops {
	void (*adt_handle_packet)(struct xrs_ipc_adt_packet *packet, uint16_t packet_size,
			 void *arg);
	void (*adt_response)(struct xrs_ipc_adt_packet *packet, uint16_t packet_size,
		       void *arg);
};

struct channels {
	int id;
	struct list_head list;
};

struct ap_adt_instance {
	struct port_ops *port;
	struct adt_ops ops;
	struct list_head rx_ipc_channels_list;
	int tx_ipc_channel;
	void *arg;
	struct buffer_s *rx;
	struct buffer_s *tx;
	struct task_struct *read_thread;
	struct task_struct *send_thread;
	unsigned long time;
	struct timer_list timer;
	int data_missed_num;
};

struct buffer_state {
	uint8_t *first_clip;
	uint32_t first_len;
	uint8_t *second_clip;
	uint32_t second_len;
};

struct adt_config {
	struct adt_ops *ops;
	struct port_ops *port;
	uint32_t tx_buf_size;
	uint32_t rx_buf_size;
	int tx_ipc_channel;
};

int adt_lookup(struct ap_adt_instance *adt, const int channel_id);

int adt_write_block(struct buffer_state const *const state,
		    void const *const msg, const uint32_t msg_len);

int adt_add_monitor(struct ap_adt_instance *adt, const int channel_id);

int adt_del_monitor(struct ap_adt_instance *adt, const int channel_id);

int adt_send(struct ap_adt_instance *adt, struct xrs_ipc_packet_attr const *const attr);

int adt_create(struct ap_adt_instance **adt,
		struct adt_config const *const adt_cfg, void *arg);

int adt_release(struct ap_adt_instance *adt, void **arg);

int adt_flush_tx(struct ap_adt_instance *adt);
#endif /* __APP_ROUTER_ADT__ */
