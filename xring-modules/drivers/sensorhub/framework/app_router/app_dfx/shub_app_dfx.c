// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/debugfs.h>
#include <linux/types.h>
#include <linux/string.h>
#include <linux/printk.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/fs.h>
#include <linux/proc_fs.h>
#include <linux/ctype.h>
#include <linux/uaccess.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/time64.h>
#include <linux/rtc.h>
#include <linux/time.h>
#include <soc/xring/xr_timestamp.h>
#include "inc/shub_app_dfx.h"

#if IS_ENABLED(CONFIG_XRING_SH_APP_DFX)
static struct dentry *g_app_router_debugfs_dir;
static atomic64_t g_trace_enabled = ATOMIC64_INIT(0);

void xrs_dfx_sh2ap_trace(uint64_t trace_mask, struct xrs_ipc_adt_packet *packet)
{
	uint64_t trace_val = atomic64_read(&g_trace_enabled);
	uint32_t trace_id = (uint32_t)(trace_val & TRACE_ID_MASK);
	uint64_t trace_type = (uint64_t)(trace_val & trace_mask);

	if (trace_type == 0 && trace_id == 0)
		return;

	switch (packet->type) {
	case RSP_PACKET: {
		struct app_router_rsp *rsp = (struct app_router_rsp *)packet->data;

		if (trace_type != 0 || trace_id == rsp->xrs_id.val)
			pr_info("xrs_dfx sh2ap rsp:%d hal:%d id:%u rsp_type:%d\n", packet->type, packet->bit_flag, rsp->xrs_id.val, rsp->type);
		break;
	}
	case NORMAL_PACKET:
	case REQUEST_PACKET: {
		struct xrs_event *event = (struct xrs_event *)packet->data;

		if (trace_type != 0 || trace_id == event->id.val)
			pr_info("xrs_dfx sh2ap event:%d hal:%d id:%u event_type:%d\n", packet->type, packet->bit_flag, event->id.val, event->event_type);
		break;
	}
	default:
		if (trace_type != 0)
			pr_info("xrs_dfx sh2ap type:%d hal:%d\n", packet->type, packet->bit_flag);
		break;
	}
}

void xrs_dfx_ap2sh_trace(uint64_t trace_mask, struct xrs_ipc_adt_packet *packet)
{
	uint64_t trace_val = atomic64_read(&g_trace_enabled);
	uint32_t trace_id = (uint32_t)(trace_val & TRACE_ID_MASK);
	uint64_t trace_type = (uint64_t)(trace_val & trace_mask);

	if (trace_type == 0 && trace_id == 0)
		return;

	struct app_router_msg *msg = (struct app_router_msg *)packet->data;

	if (trace_type != 0 || trace_id == msg->xrs_id.val)
		pr_info("xrs_dfx ap2sh type:%d hal:%d id:%u msg_type:%d\n", packet->type, packet->bit_flag, msg->xrs_id.val, msg->type);
}

static int trace_get(void *data, u64 *val)
{
	*val = atomic64_read(&g_trace_enabled);
	pr_info("xrs_dfx enable is:0x%llx\n", *val);
	pr_info("--heap--\n"
		"0x0 : disable all trace\n"
		"0x100000000 : enable ap2sh trace\n"
		"0x200000000 : enable sh2ap trace\n"
		"0x800000000 : enable ap2hal trace\n"
		"0xC00000000 : enable hal2ap trace\n"
		"0xF00000000 : enable all trace\n"
		"id : enable id trace\n");
	return 0;
}

static int trace_set(void *data, u64 val)
{
	if (val <= TRACE_TYPE_MASK) {
		atomic64_set(&g_trace_enabled, val);
		pr_info("xrs_dfx set:0x%llx\n", val);
	} else {
		pr_err("Invalid trace value: %llu\n", val);
		return -EINVAL;
	}
	return 0;
}

DEFINE_DEBUGFS_ATTRIBUTE(trace_fops, trace_get, trace_set, "%llu\n");

int shub_app_dfx_init(void)
{
	g_app_router_debugfs_dir = debugfs_create_dir("xrs_dfx", NULL);
	if (!g_app_router_debugfs_dir) {
		pr_err("Failed to create debugfs dir for xrs_dfx\n");
		return -ENOMEM;
	}

	if (!debugfs_create_file("trace", 0644, g_app_router_debugfs_dir, NULL, &trace_fops)) {
		pr_err("Failed to create debugfs trace file\n");
		debugfs_remove_recursive(g_app_router_debugfs_dir);
		return -ENOMEM;
	}

	return 0;
}
#else

int shub_app_dfx_init(void)
{
	return 0;
}
void xrs_dfx_sh2ap_trace(uint64_t trace_mask, struct xrs_ipc_adt_packet *packet)
{
}

void xrs_dfx_ap2sh_trace(uint64_t trace_mask, struct xrs_ipc_adt_packet *packet)
{
}

#endif
