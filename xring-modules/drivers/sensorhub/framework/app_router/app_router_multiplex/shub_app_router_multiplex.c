// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include "inc/shub_app_router_multiplex.h"
#include "../app_data_transfer/inc/shub_adt.h"
#include "../app_data_transfer/private_inc/shub_buffer.h"
#include "../app_dfx/inc/shub_app_dfx.h"
#include <linux/errno.h>
#include <linux/printk.h>
#include <linux/sched/signal.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <linux/wait.h>
#include <linux/pm.h>
#include <linux/device.h>
#include <linux/pm_wakeup.h>

#define WAKESOURCE_NAME_LEN 30
#define HAL_MAX_NOT_HANDLE_TIME (100)

static int g_hal_not_handle_data_times[MAX_MULTIPLEX_CLIENT] = {0};

struct packet_warpper {
	struct xrs_ipc_adt_packet *packet;
	uint32_t packet_size;
};

static uint32_t write_data(uint8_t *first_clip, uint32_t first_len,
			   uint8_t *second_clip, uint32_t second_len, void *arg)
{
	struct packet_warpper *warpper = (struct packet_warpper *)arg;
	struct buffer_state state = { .first_clip = first_clip,
				      .first_len = first_len,
				      .second_clip = second_clip,
				      .second_len = second_len };
	return adt_write_block(&state, warpper->packet, warpper->packet_size);
}

static void handle_packet_from_sh(struct xrs_ipc_adt_packet *packet, uint16_t packet_size,
			 void *arg)
{
	struct app_router_multiplex *router_mux = (struct app_router_multiplex *)arg;
	uint8_t index = 0;
	int res = 0;
	int i;
	int tmp_states;
	struct buffer_s *buffer;
	struct packet_warpper warpper = { .packet = packet,
					  .packet_size = packet_size };

	if (packet->type == CONNECT_PACKET) {
		tmp_states = atomic_read(&router_mux->sensor_framework_states);
		atomic_set(&router_mux->sensor_framework_states, STATES_READY);
		pr_info("%s get sh ok event and set sensor_fw ready. first_connect:%d",
			__func__, router_mux->first_flag);
		if (!router_mux->first_flag) {
			pr_err("shub reset report exception");
			app_router_multiplex_report_exception(router_mux);
		}
		router_mux->first_flag = false;

		return;
	}

	if (unlikely(router_mux->first_flag)) {
		pr_info("%s missed first connect packet, must set first_flag false\n", __func__);
		atomic_set(&router_mux->sensor_framework_states, STATES_READY);
		router_mux->first_flag = false;
	}

	mutex_lock(&router_mux->lock);
	for (i = 0; i < MAX_MULTIPLEX_CLIENT; i++) {
		index = 1u << i;

		if (packet->bit_flag & index) {
			buffer = router_mux->buffers[i];
			if (!buffer)
				continue;
			if (buffer_left(buffer) < packet_size) {
				if (++g_hal_not_handle_data_times[i] > HAL_MAX_NOT_HANDLE_TIME)
					pr_err("hal:%d not handle data time:%d over max:%d", i,
							g_hal_not_handle_data_times[i], (int)HAL_MAX_NOT_HANDLE_TIME);
				continue;
			}
			res = buffer_write(buffer, write_data,
					   (void *)&warpper);
			if (res > 0) {
				if (packet->wakeup) {
					if (atomic_read(&router_mux->wakeup[i]) == 0) {
						atomic_inc(&router_mux->wakeup[i]);
						__pm_stay_awake(router_mux->event_ws[i]);
					}
					atomic_inc(&router_mux->wakeup[i]);
					pr_debug("hal client %u wakeup %d awake cnt %lu relax cnt %lu!\n",
						i,
						atomic_read(&router_mux->wakeup[i]),
						router_mux->event_ws[i]->active_count,
						router_mux->event_ws[i]->relax_count);
				}
				wake_up_interruptible(
					&router_mux->private_datas[i]->ready);
			}
		}
	}
	mutex_unlock(&router_mux->lock);
}

int app_router_multiplex_client_left(struct app_router_multiplex *router_mux)
{
	int i;
	int all_num = 0;

	for (i = 0; i < MAX_MULTIPLEX_CLIENT; i++) {
		if (router_mux->buffers[i])
			all_num++;
	}
	return MAX_MULTIPLEX_CLIENT - all_num;
}

int app_router_multiplex_init(struct app_router_multiplex **router_mux,
			      struct port_ops *port, const uint32_t tx_buf_size,
			      const uint32_t rx_buf_size, const int ipc_channel)
{
	int ret = 0;
	int i;
	struct app_router_multiplex *router_mux_tmp;
	struct adt_config adt_cfg;
	struct adt_ops ops = {
		.adt_handle_packet = handle_packet_from_sh,
		.adt_response = handle_packet_from_sh,
	};

	if (!router_mux || !port || !ipc_channel) {
		pr_err("invalid paras.");
		return -EINVAL;
	}

	router_mux_tmp = kmalloc(sizeof(struct app_router_multiplex), GFP_KERNEL);
	if (!router_mux_tmp) {
		ret = -ENOMEM;
		goto fail;
	}
	memset(router_mux_tmp, 0, sizeof(struct app_router_multiplex));
	router_mux_tmp->first_flag = true;

	*router_mux = router_mux_tmp;
	adt_cfg.ops = &ops;
	adt_cfg.port = port;
	adt_cfg.tx_ipc_channel = ipc_channel;
	adt_cfg.tx_buf_size = tx_buf_size;
	adt_cfg.rx_buf_size = rx_buf_size;

	ret = adt_create(&router_mux_tmp->adt, &adt_cfg, (void *)*router_mux);
	if (ret) {
		pr_err("adt acquire fail. err:%d\n", ret);
		goto fail;
	}
	mutex_init(&router_mux_tmp->lock);
	atomic_set(&router_mux_tmp->sensor_framework_states, STATES_READY);
	for (i = 0; i < MAX_MULTIPLEX_CLIENT; i++) {
		char wakesource_name[WAKESOURCE_NAME_LEN];

		snprintf(wakesource_name, sizeof(wakesource_name), "approuter_event_wakeup%d", i);
		router_mux_tmp->event_ws[i] = wakeup_source_register(NULL, wakesource_name);
	}
	pr_info("%s succ.", __func__);
	return 0;

fail:
	kfree(router_mux_tmp);
	*router_mux = NULL;
	return ret;
}

static int init_private_data(struct app_router_multiplex *router_mux,
			     struct private_data_s **private_data)
{
	struct private_data_s *tmp =
		kmalloc(sizeof(struct private_data_s), GFP_KERNEL);
	if (!tmp)
		return -ENOMEM;
	tmp->buffer = kmalloc(router_mux->adt->tx->size, GFP_KERNEL);
	if (!tmp->buffer) {
		kfree(tmp);
		return -ENOMEM;
	}
	memset(tmp->buffer, 0, router_mux->adt->tx->size);
	tmp->sensor_reset = false;
	init_waitqueue_head(&tmp->ready);
	*private_data = tmp;
	return 0;
}

static int deinit_private_data(struct private_data_s *private_data)
{
	if (!private_data)
		return 0;
	kfree(private_data->buffer);
	kfree(private_data);
	return 0;
}

int app_router_multiplex_deinit(struct app_router_multiplex *router_mux)
{
	int i;

	mutex_destroy(&router_mux->lock);
	adt_release(router_mux->adt, NULL);
	for (i = 0; i < MAX_MULTIPLEX_CLIENT; i++) {
		buffer_deinit(router_mux->buffers[i]);
		deinit_private_data(router_mux->private_datas[i]);
		wakeup_source_unregister(router_mux->event_ws[i]);
	}
	kfree(router_mux);
	return 0;
}

int app_router_multiplex_add_monitor(struct app_router_multiplex *router_mux,
				     const int channel_id)
{
	if (!router_mux)
		return -EINVAL;
	return adt_add_monitor(router_mux->adt, channel_id);
}

int app_router_multiplex_del_monitor(struct app_router_multiplex *router_mux,
				     const int channel_id)
{
	if (!router_mux)
		return -EINVAL;
	return adt_del_monitor(router_mux->adt, channel_id);
}

int app_router_multiplex_send(struct app_router_multiplex *router_mux,
			      struct xrs_ipc_packet_attr const *const attr)
{
	int ret;

	if (!router_mux || !attr) {
		pr_err("%s invalid paras.", __func__);
		return -EINVAL;
	}
	mutex_lock(&router_mux->lock);
	ret = adt_send(router_mux->adt, attr);
	mutex_unlock(&router_mux->lock);
	if (ret < 0)
		pr_err("adt_send fail. ret:%d\n", ret);

	return ret;
}

int app_router_multiplex_reg_hal(struct app_router_multiplex *router_mux,
				 uint32_t index)
{
	int err = 0;

	if (!router_mux)
		return -EINVAL;
	if (index >= MAX_MULTIPLEX_CLIENT)
		return -EINVAL;

	mutex_lock(&router_mux->lock);
	if (router_mux->buffers[index]) {
		err = -EEXIST;
		goto buffer_init_fail;
	}
	err = buffer_init(&router_mux->buffers[index], router_mux->adt->rx->size);
	if (err)
		goto buffer_init_fail;
	err = init_private_data(router_mux, &router_mux->private_datas[index]);
	if (err)
		goto fail;
	atomic_set(&router_mux->wakeup[index], 0);
	mutex_unlock(&router_mux->lock);
	return err;

fail:
	buffer_deinit(router_mux->buffers[index]);
buffer_init_fail:
	mutex_unlock(&router_mux->lock);
	return err;
}

int app_router_multiplex_unreg_hal(struct app_router_multiplex *router_mux,
				   uint32_t index)
{
	if (!router_mux)
		return -EINVAL;
	if (index >= MAX_MULTIPLEX_CLIENT)
		return -EINVAL;

	mutex_lock(&router_mux->lock);
	if (router_mux->private_datas[index]) {
		deinit_private_data(router_mux->private_datas[index]);
		router_mux->private_datas[index] = NULL;
	}
	if (router_mux->buffers[index])
		buffer_deinit(router_mux->buffers[index]);
	router_mux->buffers[index] = NULL;
	mutex_unlock(&router_mux->lock);
	return 0;
}

int app_router_multiplex_report_exception(struct app_router_multiplex *router_mux)
{
	int i;

	mutex_lock(&router_mux->lock);
	for (i = 0; i < MAX_MULTIPLEX_CLIENT; i++) {
		if (router_mux->private_datas[i]) {
			router_mux->private_datas[i]->sensor_reset = true;
			if (atomic_read(&router_mux->wakeup[i]) == 0) {
				atomic_inc(&router_mux->wakeup[i]);
				__pm_stay_awake(router_mux->event_ws[i]);
			}
			atomic_inc(&router_mux->wakeup[i]);
			pr_debug("hal client %u wakeup %d awake cnt %lu relax cnt %lu!\n",
				i,
				atomic_read(&router_mux->wakeup[i]),
				router_mux->event_ws[i]->active_count,
				router_mux->event_ws[i]->relax_count);
			wake_up_interruptible(&router_mux->private_datas[i]->ready);
		}
	}
	mutex_unlock(&router_mux->lock);
	return 0;
}

int app_router_multiplex_notify_exit(struct app_router_multiplex *router_mux,
				     uint32_t index)
{
	struct xrs_ipc_packet_attr attr = {
		.msg = NULL,
		.msg_len = 0,
		.need_rsp = false,
		.is_response = false,
		.bit_flag = (1 << index),
		.max_latency = 0,
		.disconnect = true,
	};

	if (!router_mux || index >= MAX_MULTIPLEX_CLIENT)
		return -EINVAL;

	pr_info("hal client %u exit!\n", index);
	return app_router_multiplex_send(router_mux, &attr);
}
