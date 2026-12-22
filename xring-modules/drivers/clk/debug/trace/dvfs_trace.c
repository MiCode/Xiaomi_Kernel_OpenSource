// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include "dt-bindings/xring/platform-specific/lpis_actrl.h"
#include "dt-bindings/xring/platform-specific/fcm_acpu_address_map.h"
#include <soc/xring/hook_ringbuffer_api.h>
#include <soc/xring/securelib/securec.h>
#include <soc/xring/trace_hook_set.h>
#include <soc/xring/xr_timestamp.h>
#include "trace.h"

static int dvfs_trace_record_info_get(struct dvfs_hook_info *info, const char *voter_name,
				      bool is_low_temp, u32 cur_volt, u32 target_volt,
				      int16_t dvs_offset, u32 dvs_state)
{
	int ret = 0;

	if (IS_ERR_OR_NULL(info)) {
		pr_err("Error struct dvfs_hook_info\n");
		return -EINVAL;
	}

	if (IS_ERR_OR_NULL(voter_name)) {
		pr_err("Unknown dvfs voter_name\n");
		return -EINVAL;
	}

	info->is_low_temp = is_low_temp;
	info->cur_volt = cur_volt;
	info->target_volt = target_volt;
	info->dvs_state = dvs_state;
	info->dvs_offset = dvs_offset;
	info->cpu_id = smp_processor_id();
	info->local_time = xr_timestamp_gettime();

	/* copy dvfs voter name to recording buffer */
	ret = memset_s(info->voter_name, DVFS_VOTER_NAME_LEN_MAX, 0, sizeof(info->voter_name));
	if (ret) {
		pr_err("memset_s dvfs voter name failed!\n");
		return ret;
	}

	ret = strncpy_s(info->voter_name, DVFS_VOTER_NAME_LEN_MAX, voter_name, strlen(voter_name));
	if (ret) {
		pr_err("strncpy_s dvfs voter name failed!\n");
		return ret;
	}

	return ret;
}

void trace_record_dvfs_done(const char *voter_name, bool is_low_temp,
							u32 cur_volt, u32 target_volt,
							int16_t dvs_offset, u32 dvs_state)
{
	int ret = 0;
	struct dvfs_hook_info info;
	struct trace_hook_root *hook_root = NULL;

	if (IS_ERR_OR_NULL(voter_name)) {
		pr_err("Unknown dvfs voter_name\n");
		return;
	}

	hook_root = trace_hook_root_get();
	if (IS_ERR_OR_NULL(hook_root)) {
		pr_err("get hook root failed!\n");
		return;
	}

	ret = dvfs_trace_record_info_get(&info, voter_name, is_low_temp, cur_volt,
					 target_volt, dvs_offset, dvs_state);
	if (ret) {
		pr_err("get dvfs trace record info failed!\n");
		return;
	}

	ringbuffer_write((struct hook_ringbuffer *)hook_root->hook_buffer_addr[HOOK_DVFS],
			 (u8 *)&info);
}
EXPORT_SYMBOL_GPL(trace_record_dvfs_done);
