// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/debugfs.h>
#include <linux/io.h>
#include <linux/vmalloc.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/of_irq.h>
#include <linux/irq.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/poll.h>
#include <linux/spinlock.h>
#include <linux/device.h>
#include <linux/errno.h>
#include <linux/ioctl.h>
#include <linux/ktime.h>
#include <linux/sched/clock.h>
#include <linux/delay.h>

#include "xrisp_edr_common.h"

atomic_t sync_done = ATOMIC_INIT(0);
EXPORT_SYMBOL(sync_done);


static bool local_log_info = true;

static get_log_info_t get_log_info_cb;

void register_log_info_callback(get_log_info_t cb)
{
	get_log_info_cb = cb;
}
EXPORT_SYMBOL_GPL(register_log_info_callback);


int edr_drv_submit_api_sync(uint16_t type, uint16_t subtype, uint16_t loginfo, char *path)
{
	struct edr_msg data = { 0 };
	char sub_path[256] = { 0 };

	data.opcode = EDR_MSG_OPCODE_EXCEPTION_EVENT;
	data.mdr_needed = 1;
	data.reserved = 0;
	data.msg_id = 0;
	data.timestamp = 0;
	data.exception_event.need_callback = 0;
	data.exception_event.dev_id = -1;
	data.exception_event.main_type = type;
	data.exception_event.sub_type = subtype;
	data.exception_event.log_dump_mask = loginfo;
	data.exception_event.frame_id = 0;

	if (path == NULL)
		return -1;

	strscpy(sub_path, path, sizeof(sub_path) - 1);
	int len = strlen(path);

	if (path[len - 1] == '/')
		path[len - 1] = '\0';

	char *last_slash = strrchr(path, '/');

	if (last_slash != NULL) {
		strscpy(data.exception_event.mdr_path, last_slash + 1, sizeof(data.exception_event.mdr_path) - 1);
		data.exception_event.mdr_path[sizeof(data.exception_event.mdr_path) - 1] = '\0';
	} else {
		strscpy(data.exception_event.mdr_path, path, sizeof(data.exception_event.mdr_path) - 1);
		data.exception_event.mdr_path[sizeof(data.exception_event.mdr_path) - 1] = '\0';
	}

	submit_api_sync(&data);
	// wait_event_interruptible_timeout wait for ack
	// if timeout continue, no block
	if (wait_event_interruptible_timeout(sync_wq, atomic_read(&sync_done) == 1,
					     msecs_to_jiffies(2000)) > 0)
		edr_info("log catch complete");
	else {
		//timeout
		edr_info("Timeout waiting for log catch");
		return -1;
	}
	atomic_set(&sync_done, 0);
	return 0;
}
EXPORT_SYMBOL_GPL(edr_drv_submit_api_sync);

//for camera modules use
void edr_drv_submit_api(uint16_t type, uint16_t subtype, uint16_t loginfo, uint8_t reset, uint8_t domain, uint64_t frameid)
{
	struct edr_exception_msg notify_data = { 0 };

	if (get_log_info_cb) {
		local_log_info = get_log_info_cb();
		if (local_log_info)
			notify_data.log_dump_mask    = loginfo;
		else
			notify_data.log_dump_mask    = 0;
	} else
		notify_data.log_dump_mask    = loginfo;

	notify_data.need_callback        = reset;
	notify_data.dev_id               = -1;
	notify_data.main_type            = type;
	notify_data.sub_type             = subtype;
	notify_data.frame_id             = frameid;
	submit_api(&notify_data);
}
EXPORT_SYMBOL_GPL(edr_drv_submit_api);

//for fw->drv ipc use
void edr_fw_submit_api(struct edr_msg *ipc_edr_msg)
{
	struct edr_msg notify_data = { 0 };

	if (get_log_info_cb) {
		local_log_info = get_log_info_cb();
		if (local_log_info)
			notify_data.exception_event.log_dump_mask  = ipc_edr_msg->exception_event.log_dump_mask;
		else
			notify_data.exception_event.log_dump_mask  = 0;
	} else
		notify_data.exception_event.log_dump_mask  = ipc_edr_msg->exception_event.log_dump_mask;

	notify_data.opcode                             = ipc_edr_msg->opcode;
	notify_data.mdr_needed                         = ipc_edr_msg->mdr_needed;
	notify_data.reserved                           = ipc_edr_msg->reserved;
	notify_data.msg_id                             = ipc_edr_msg->msg_id;
	notify_data.timestamp                          = ipc_edr_msg->timestamp;
	notify_data.exception_event.need_callback      = ipc_edr_msg->exception_event.need_callback;
	notify_data.exception_event.dev_id             = ipc_edr_msg->exception_event.dev_id;
	notify_data.exception_event.main_type          = ipc_edr_msg->exception_event.main_type;
	notify_data.exception_event.sub_type           = ipc_edr_msg->exception_event.sub_type;
	notify_data.exception_event.frame_id           = ipc_edr_msg->exception_event.frame_id;

	submit_fw_api(&notify_data);
}
EXPORT_SYMBOL_GPL(edr_fw_submit_api);

int edr_dump_log_complete(void)
{
	int timeout = 2000;

	while (timeout > 0 && (atomic_read(&sync_done) != 1)) {
		timeout -= 1;
		usleep_range(1000, 1001);
	}

	if (atomic_read(&sync_done) == 0) {
		edr_err("wait ramlog catch timeout");
		return -ETIMEDOUT;
	}

	atomic_set(&sync_done, 0);
	edr_info("wait ramlog catch complete");
	return 0;
}
EXPORT_SYMBOL_GPL(edr_dump_log_complete);

MODULE_AUTHOR("fang jun<fangjun3@xiaomi.com>");
MODULE_DESCRIPTION("x-ring edr submit");
MODULE_LICENSE("GPL v2");
