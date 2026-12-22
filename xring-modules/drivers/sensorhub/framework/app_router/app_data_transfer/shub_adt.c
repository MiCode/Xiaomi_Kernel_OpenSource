// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include "inc/shub_adt.h"
#include <dt-bindings/xring/common/sensorhub/sensor_framework/app_router_protocol.h>
#include <linux/align.h>
#include <linux/errno.h>
#include <linux/kthread.h>
#include <linux/printk.h>
#include <linux/sched/signal.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <linux/delay.h>
#include <linux/ktime.h>
#include <linux/time64.h>
#include <linux/rtc.h>
#include <linux/time.h>
#include <linux/fs.h>
#include <linux/version.h>
#include <soc/xring/xr_timestamp.h>
#include "../app_dfx/inc/shub_app_dfx.h"
#include "inc/shub_shm_manager.h"
#define MAGIC 0x5
#define LPIS_ALIGN 4
#define ADT_SEND_RETRY_COUNT 5
#define SHM_MAX_PACKET_SIZE  (0x8000)

struct msg_warpper {
	void *msg;
	uint16_t msg_len;
};

static bool data_droped;
static bool need_print;
static void *g_shm_pkt_buf;

int adt_write_block(struct buffer_state const *const state,
		    void const *const msg, const uint32_t msg_len)
{
	if (!state || !msg)
		return -EINVAL;
	if (!state->first_clip || !state->second_clip)
		return -EFAULT;

	if (msg_len <= state->first_len) {
		memcpy(state->first_clip, msg, msg_len);
		return msg_len;
	}
	if (msg_len > state->second_len) {
		data_droped = true;
		need_print = true;
		return 0;
	}
	if (state->first_len) {
		struct xrs_ipc_adt_packet *packet =
			(struct xrs_ipc_adt_packet *)state->first_clip;
		packet->type = DISCARD_PACKET;
	}
	memcpy(state->second_clip, msg, msg_len);
	return state->first_len + msg_len;
}

static uint32_t write_rx(uint8_t *first_clip, uint32_t first_len,
			 uint8_t *second_clip, uint32_t second_len, void *arg)
{
	struct msg_warpper *msg = (struct msg_warpper *)arg;
	struct buffer_state state = { .first_clip = first_clip,
				      .first_len = first_len,
				      .second_clip = second_clip,
				      .second_len = second_len };
	if (!msg->msg_len)
		return 0;
	return adt_write_block(&state, msg->msg, msg->msg_len);
}

static int ap_recv_data(void *msg, uint16_t msg_len, void *arg)
{
	struct ap_adt_instance *adt = (struct ap_adt_instance *)arg;
	struct msg_warpper warpper = { .msg = msg, .msg_len = 0 };
	struct xrs_ipc_adt_packet *packet;
	void *r_current = msg;
	int left = buffer_left(adt->rx);
	int payload_len = 0;
	int i;
	int tmp;

	for (i = 0; i < msg_len;) {
		packet = (struct xrs_ipc_adt_packet *)r_current;
		if (packet->magic != MAGIC)
			break;
		tmp = sizeof(struct xrs_ipc_adt_packet) + packet->data_len;
		if (i + tmp > msg_len)
			break;
		i += tmp;
		r_current += tmp;
		payload_len += tmp;
	}
	warpper.msg_len = payload_len;
	if (left < payload_len) {
		adt->data_missed_num++;
		if (!data_droped) {
			need_print = true;
			data_droped = true;
		}
		return true;
	}
	data_droped = false;
	buffer_write_with_lock(adt->rx, write_rx, (void *)&warpper);
	complete(&adt->rx->ready);
	return true;
}

static void handle_ipc_packet_entry(struct ap_adt_instance *adt, struct xrs_ipc_adt_packet *packet,
			 uint16_t packet_size, int src)
{
	int packet_type = packet->type;

	if (!packet_size)
		return;

	switch (packet_type) {
	case DISCONNECT_PACKET:
	case NORMAL_PACKET:
	case REQUEST_PACKET:
	case CONNECT_PACKET:
		if (adt->ops.adt_handle_packet)
			adt->ops.adt_handle_packet(packet, packet_size, adt->arg);
		break;
	case RSP_PACKET:
		if (adt->ops.adt_response)
			adt->ops.adt_response(packet, packet_size, adt->arg);
		break;
	default:
		break;
	}

	xrs_dfx_sh2ap_trace(TRACE_TYPE_SH2AP, packet);
}

static uint32_t read_rx(uint8_t *first_clip, uint32_t first_len,
			uint8_t *second_clip, uint32_t second_len, void *arg)
{
	struct ap_adt_instance *adt = (struct ap_adt_instance *)arg;
	uint8_t *r_current = first_clip;
	uint16_t packet_size;
	int len = first_len;
	int clip;
	int i;

	for (clip = 0; clip < 2; clip++) {
		for (i = 0; i < len;) {
			struct xrs_ipc_adt_packet *packet =
				(struct xrs_ipc_adt_packet *)r_current;
			if (packet->magic != MAGIC)
				break;
			if (packet->type == DISCARD_PACKET)
				break;
			packet_size =
				sizeof(struct xrs_ipc_adt_packet) + packet->data_len;

			if (i + packet_size > len)
				break;
			handle_ipc_packet_entry(adt, packet, packet_size, 0);
			i += packet_size;
			r_current += packet_size;
		}
		r_current = second_clip;
		len = second_len;
	}
	return first_len + second_len;
}

static int handle_rx_data_thread(void *arg)
{
	struct ap_adt_instance *adt = (struct ap_adt_instance *)arg;
	int res;

	allow_signal(SIGKILL);
	while (!kthread_should_stop()) {
		res = wait_for_completion_interruptible(&adt->rx->ready);
		if (res) {
			pr_info("rx sema %d", res);
			break;
		}
		if (need_print) {
			pr_err_ratelimited("rx overflow missed num:%d\n",
					   adt->data_missed_num);
			need_print = false;
		}

		buffer_read(adt->rx, read_rx, arg);
	}
	pr_info("rx thread exit\n");
	return 0;
}

static uint32_t read_tx(uint8_t *first_clip, uint32_t first_len,
			uint8_t *second_clip, uint32_t second_len, void *arg)
{
	struct ap_adt_instance *adt = (struct ap_adt_instance *)arg;
	int all_data = 0;
	int tmp;
	int clip;
	int i;
	int res;
	uint8_t *r_current = first_clip;
	int len = first_len;

	for (clip = 0; clip < 2; clip++) {
		if (len > 0) {
			struct xrs_ipc_adt_packet *packet = (struct xrs_ipc_adt_packet *)r_current;

			xrs_dfx_ap2sh_trace(TRACE_TYPE_AP2SH, packet);
		}
		for (i = 0; i < len;) {
			struct xrs_ipc_adt_packet *packet =
				(struct xrs_ipc_adt_packet *)r_current;
			if (packet->type == DISCARD_PACKET)
				break;
			tmp = sizeof(struct xrs_ipc_adt_packet) + packet->data_len;
			r_current += tmp;
			all_data += tmp;
			i += tmp;
		}
		res = 0;
		int retry_cnt = ADT_SEND_RETRY_COUNT;

		while (retry_cnt) {
			if (all_data)
				res = adt->port->send(adt->tx_ipc_channel,
							r_current - all_data, all_data);

			if (res == -EAGAIN || res == -EBUSY) {
				msleep(1);
				retry_cnt--;
				pr_err("send fail %d, retry:%d times left\n", res, retry_cnt);
			} else
				break;
		}
		all_data = 0;
		len = second_len;
		r_current = second_clip;
	}
	return first_len + second_len;
}

static int handle_tx_data_thread(void *arg)
{
	struct ap_adt_instance *adt = (struct ap_adt_instance *)arg;
	int res;

	allow_signal(SIGKILL);
	while (!kthread_should_stop()) {
		res = wait_for_completion_interruptible(&adt->tx->ready);
		if (res) {
			pr_info("tx sema %d", res);
			break;
		}
		buffer_read(adt->tx, read_tx, arg);
	}
	pr_info("tx thread exit\n");
	return 0;
}

int adt_lookup(struct ap_adt_instance *adt, const int channel_id)
{
	if (!adt)
		return -EINVAL;
	if (!adt->port || !adt->port->lookup)
		return -EFAULT;

	return adt->port->lookup(channel_id);
}
EXPORT_SYMBOL(adt_lookup);

static int reg_ipc_cb(struct ap_adt_instance *adt, const int channel_id)
{
	if (!adt)
		return -EINVAL;
	if (!adt->port || !adt->port->open)
		return -EFAULT;

	return adt->port->open(channel_id, ap_recv_data, (void *)adt);
}

static int close(struct ap_adt_instance *adt, const int channel_id, void **arg)
{
	int res;

	if (!adt || !channel_id)
		return -EINVAL;
	if (!adt->port || !adt->port->close)
		return -EFAULT;

	res = adt->port->close(channel_id, arg);
	if (res)
		return res;
	pr_info("adt clear: %d\n", channel_id);
	return 0;
}

static int adt_create_head(struct xrs_ipc_packet_attr const *const attr, void *begin)
{
	struct xrs_ipc_adt_packet *packet = (struct xrs_ipc_adt_packet *)begin;

	packet->magic = MAGIC;
	packet->data_len = attr->msg_len;
	if (attr->need_rsp)
		packet->type = REQUEST_PACKET;
	else if (attr->is_response)
		packet->type = RSP_PACKET;
	else if (attr->disconnect)
		packet->type = DISCONNECT_PACKET;
	else
		packet->type = NORMAL_PACKET;
	packet->bit_flag = attr->bit_flag;

	return 0;
}

static uint32_t write_tx(uint8_t *first_clip, uint32_t first_len,
			 uint8_t *second_clip, uint32_t second_len, void *arg)
{
	struct xrs_ipc_packet_attr *attr = (struct xrs_ipc_packet_attr *)arg;
	int all_len = sizeof(struct xrs_ipc_adt_packet) + attr->msg_len;
	struct xrs_ipc_adt_packet *head;

	if (attr->disconnect)
		pr_info("ap2sh disconnect. bit_flag:%d", (int)attr->bit_flag);

	if (first_len >= all_len) {
		adt_create_head(attr, first_clip);
		memcpy(first_clip + sizeof(struct xrs_ipc_adt_packet), attr->msg,
		       attr->msg_len);
		return all_len;
	}
	if (second_len < all_len)
		return 0;
	if (first_len) {
		head = (struct xrs_ipc_adt_packet *)first_clip;
		head->type = DISCARD_PACKET;
	}
	adt_create_head(attr, second_clip);
	memcpy(second_clip + sizeof(struct xrs_ipc_adt_packet), attr->msg,
	       attr->msg_len);
	return all_len + first_len;
}

static void timer_callback(struct timer_list *timer)
{
#if KERNEL_VERSION(6, 16, 0) <= LINUX_VERSION_CODE
	struct ap_adt_instance *adt = timer_container_of(adt, timer, timer);
#else
	struct ap_adt_instance *adt = from_timer(adt, timer, timer);
#endif

	adt_flush_tx(adt);
}

int adt_send(struct ap_adt_instance *adt, struct xrs_ipc_packet_attr const *const attr)
{
	int res = 0;
	unsigned long tmp_time;

	if (!adt)
		return -EINVAL;
	if (attr->need_rsp && attr->is_response) {
		pr_err("%s invalid para. need_rsp:%d, is_res:%d\n", __func__, attr->need_rsp, attr->is_response);
		return -EINVAL;
	}
	if (attr->msg_len & (LPIS_ALIGN - 1)) {
		pr_err("%s invalid para. msg_len:%d\n", __func__, attr->msg_len);
		return -EINVAL;
	}
	res = buffer_write(adt->tx, write_tx, (void *)attr);
	if (res < 0) {
		pr_err("buffer_write fail. ret:%d\n", res);
		return res;
	}
	if (res == 0 || attr->max_latency == 0) {
		complete(&adt->tx->ready);
		return res;
	}

	tmp_time = jiffies + msecs_to_jiffies(attr->max_latency);
	if (timer_pending(&adt->timer) && time_after_eq(tmp_time, adt->time))
		return res;
	mod_timer(&adt->timer, tmp_time);
	adt->time = tmp_time;

	return res;
}
EXPORT_SYMBOL(adt_send);

int adt_flush_tx(struct ap_adt_instance *adt)
{
	complete(&adt->tx->ready);
	return 0;
}
EXPORT_SYMBOL(adt_flush_tx);

int adt_create(struct ap_adt_instance **adt,
		struct adt_config const *const adt_cfg, void *arg)
{
	struct ap_adt_instance *adt_tmp;
	int err = 0;

	if (!adt || !adt_cfg)
		return -EINVAL;
	if (!adt_cfg->ops || !adt_cfg->port)
		return -EINVAL;

	adt_tmp = kmalloc(sizeof(struct ap_adt_instance), GFP_KERNEL);
	if (!adt_tmp) {
		err = -ENOMEM;
		goto fail;
	}
	memset(adt_tmp, 0, sizeof(struct ap_adt_instance));

	err = buffer_init(&adt_tmp->rx, adt_cfg->rx_buf_size);
	if (err)
		goto fail;
	err = buffer_init(&adt_tmp->tx, adt_cfg->tx_buf_size);
	if (err)
		goto fail;

	g_shm_pkt_buf = kmalloc(SHM_MAX_PACKET_SIZE, GFP_KERNEL);
	if (!g_shm_pkt_buf) {
		err = -ENOMEM;
		goto fail;
	}

	adt_tmp->arg = arg;
	adt_tmp->ops = *adt_cfg->ops;
	adt_tmp->port = adt_cfg->port;
	adt_tmp->tx_ipc_channel = adt_cfg->tx_ipc_channel;
	INIT_LIST_HEAD(&adt_tmp->rx_ipc_channels_list);
	*adt = adt_tmp;

	err = shm_manager_init();
	if (err) {
		pr_err("shm_manager_init ret: %d\n", err);
		goto fail;
	}

	adt_tmp->read_thread = kthread_run(handle_rx_data_thread, (void *)adt_tmp,
				       "xrs_rx_read_thread");
	if (!adt_tmp->read_thread) {
		err = -ECHILD;
		goto fail;
	}
	adt_tmp->send_thread = kthread_run(handle_tx_data_thread, (void *)adt_tmp,
				       "xrs_tx_read_thread");
	if (!adt_tmp->send_thread) {
		err = -ECHILD;
		goto fail;
	}
	timer_setup(&adt_tmp->timer, timer_callback, 0);

	return 0;

fail:
	if (!adt_tmp)
		return err;
	if (adt_tmp->send_thread) {
		kthread_stop(adt_tmp->send_thread);
		adt_tmp->send_thread = NULL;
	}
	if (adt_tmp->read_thread) {
		kthread_stop(adt_tmp->read_thread);
		adt_tmp->read_thread = NULL;
	}
	if (adt_tmp->tx)
		buffer_deinit(adt_tmp->tx);
	if (adt_tmp->rx)
		buffer_deinit(adt_tmp->rx);
	kfree(adt_tmp);
	*adt = NULL;
	return err;
}
EXPORT_SYMBOL(adt_create);

int adt_release(struct ap_adt_instance *adt, void **arg)
{
	int res = 0;
	struct list_head *cur, *cur_bak;
	struct channels *channel;

	if (!adt)
		return -EINVAL;
	if (arg)
		*arg = adt->arg;

	timer_delete(&adt->timer);
	list_for_each_safe(cur, cur_bak, &adt->rx_ipc_channels_list) {
		channel = list_entry(cur, struct channels, list);
		res |= close(adt, channel->id, NULL);
		list_del(cur);
		kfree(channel);
	}
	if (adt->send_thread) {
		kthread_stop(adt->send_thread);
		adt->send_thread = NULL;
	}
	if (adt->read_thread) {
		kthread_stop(adt->read_thread);
		adt->read_thread = NULL;
	}
	if (adt->tx)
		buffer_deinit(adt->tx);
	if (adt->rx)
		buffer_deinit(adt->rx);
	if (g_shm_pkt_buf)
		kfree(g_shm_pkt_buf);

	kfree(adt);

	return res;
}
EXPORT_SYMBOL(adt_release);

int adt_add_monitor(struct ap_adt_instance *adt, const int channel_id)
{
	int res;
	struct channels *channel = NULL;

	if (!adt || !channel_id)
		return -EINVAL;

	list_for_each_entry(channel, &adt->rx_ipc_channels_list, list) {
		if (channel->id == channel_id)
			return -EEXIST;
	}

	channel = kmalloc(sizeof(struct channels), GFP_KERNEL);
	if (!channel)
		return -ENOMEM;
	channel->id = channel_id;

	res = reg_ipc_cb(adt, channel_id);
	if (res) {
		kfree(channel);
		pr_err("reg_ipc_cb fail %d\n", channel_id);
		return res;
	}
	list_add(&channel->list, &adt->rx_ipc_channels_list);
	return 0;
}
EXPORT_SYMBOL(adt_add_monitor);

int adt_del_monitor(struct ap_adt_instance *adt, const int channel_id)
{
	struct list_head *cur, *bak;
	struct channels *channel;
	int res;

	if (!adt || !channel_id)
		return -EINVAL;

	list_for_each_safe(cur, bak, &adt->rx_ipc_channels_list) {
		channel = list_entry(cur, struct channels, list);
		if (channel->id == channel_id) {
			res = close(adt, channel_id, NULL);
			list_del(cur);
			kfree(channel);
			return res;
		}
	}
	return -ENXIO;
}
EXPORT_SYMBOL(adt_del_monitor);
