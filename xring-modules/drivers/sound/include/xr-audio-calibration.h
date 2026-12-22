/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef AUDIO_CALIBRATION_H_
#define AUDIO_CALIBRATION_H_

#include <linux/miscdevice.h>
#include <linux/atomic.h>

#include "xr-audio-tool-user.h"
#include "xr-audio-log.h"
#include "xr-audio-ipc.h"
#include "xr-acore-define.h"
#include "xr-acore-api.h"
#include "xr-acore-utils.h"
#include "xr-acore-config.h"
#include "xr-acore.h"
#include "adsp_boot_driver.h"

extern void register_smartpa_algo_ops(
	int (*set_func)(char *buffer, int16_t size, bool isSetcal),
	int (*get_func)(char *buffer, int16_t buffer_size, int16_t *date_length)
);

extern void sipa_register_algo_ops(
	int (*set_func)(char *buffer, int16_t size, bool isSetcal),
	int (*get_func)(char *buffer, int16_t buffer_size, int16_t *date_length)
);

struct cal_dyn_para {
	uint16_t algmod;
	uint8_t ins;
	uint32_t size;
} __packed;

struct cal_param_info {
	uint32_t stream;
	uint32_t port;
	uint8_t update_flag;
	uint64_t vir_addr;
	uint32_t phy_addr;
	struct xml_info_t info;
} __packed;

/* cal data node structure */
struct cal_data_list_node {
	struct list_head data_list;
	struct cal_param_info cal_data[CALI_PARA_POS_MAX];
	uint32_t stream;		//stream  id
	uint32_t port;
	int tool_type;
	int send_flag;
};

struct cal_pdata {
	struct list_head cal_data_list;
};

struct cal_memory_list_node {
	struct list_head data_list;
	uint16_t size;
	dma_addr_t phy_addr;
	uint64_t vir_addr;
};

struct audio_calibration_pdata {

	struct list_head cal_memory_list;
	struct mutex memory_list_lock;

	struct list_head cal_data_list;
	struct mutex cal_list_lock;

	struct cal_param_info cal_param;

	wait_queue_head_t cal_wait_que;
	atomic_t cal_wait;

	struct adsp_ssr_action *ssr_action;

	uint64_t user_vaddr;
	uint32_t ker_paddr;

	struct mutex dyn_alog_lock;
	int32_t dyn_alog_size;
	/* audio ipc driver priv for core1 */
	struct audio_ipc_drv_priv *core1_ipc;

	wait_queue_head_t smartpa_wait_que;
	atomic_t smartpa_cal_wait;
};

void xr_audio_tool_smem_free(struct acore_stream *ac_strm, struct xring_aud_msg *sc_msg);
int xr_audio_calibration_stream_set_cal(struct acore_stream *ac_strm);
int xr_audio_calibration_set_cal(int32_t tool_type, size_t data_size, void *data, bool dyn_flag);
void xr_calibration_init_pdata(void);

int xr_audio_calibration_init(struct device *dev);
int xr_audio_calibration_exit(void);
#endif //_AUDIO_CALIBRATION_H_
