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

#ifndef XR_AUDIO_TOOL_CORE_H_
#define XR_AUDIO_TOOL_CORE_H_

#include <linux/miscdevice.h>
#include <linux/atomic.h>

#include "xr-acore.h"
#include "xr-audio-tool-user.h"

//#define AUDIO_TOOL_DEBUG

#define DSP_UNCACHE_LOG_ENABLE  1
#define DSP_UNCACHE_LOG_PONINT_LEN  8
#define DSP_LOG_LEVEL_MAX  6
#define DSP_LOG_PORT_MAX   7

#ifdef CONFIG_XRING_SND_SOC_V3_0
#define ADSP_CORE_CNT 2
#define ADSP_SYS_MEM_START_0    0x611c0000
#define ADSP_SYS_MEM_END_0      0x611e0000
#endif

#define CAL_WAIT_TIMEOUT		(50)

struct dsp_log_dump_param_info {
	struct dsp_log_dump_param_user param;
	uint16_t blk_num;
	uint16_t blk_size;
	dma_addr_t phy_addr;
} __packed;

struct dsp_pcm_dump_param_info {
	struct dsp_pcm_dump_param_user param;
	uint16_t blk_num;
	uint32_t blk_size;
	dma_addr_t phy_addr;
} __packed;

enum log_type {
	LOG_DISABLE = 0,
	LOG_UART = 1,
	LOG_USB_P = 2,
	LOG_USB_C = 4,
	LOG_YYPE_MAX,
};

struct uncache_log_param {
	uint32_t log_type;
	/* point uncache log phy addr */
	uint32_t point_phy_addr;
	/* point log size */
	uint32_t point_len;
	/* char uncache log phy addr */
	uint32_t char_phy_addr;
	/* char log size */
	uint32_t char_len;
} __packed;

struct uncache_log_info {
	uint16_t value;
	uint16_t index;
	uint32_t id;
};

struct log_node {
	struct uncache_log_info info;
	struct log_node *next;
};

struct packetheader {
	uint16_t flag;
	uint16_t packet_type;
	uint32_t packet_len;
	uint32_t packet_wr_num;
	uint32_t packet_send_num;
	uint8_t core_id;
};

struct dump_info {
	/* payload save phy addr */
	uint32_t phy_addr;
	/* payload size */
	uint32_t len;
	uint32_t reserve;
} __packed;

struct dump_blk {
	/* data buffer virtual address */
	void *vir_addr;
	/* data buffer physic address */
	dma_addr_t phy_addr;
	/* valid data size */
	uint32_t size;
	/* data transfer blk count*/
	uint8_t count;

	/* data buffer user virtual address */
	uint64_t user_vir_addr;
};

struct dsp_log_dump_addr_info {
	/* physical address of log share memory */
	uint32_t p_addr;
	/* size one block buffer, unit byte */
	uint32_t blk_buf_size;
	/* block buffer number */
	uint8_t blk_buf_num;
} __packed;

enum dsp_reg_value_debug_type {
	DSP_REG_VALUE_READ = 0x0,
	DSP_REG_VALUE_WRITE,
};

struct dsp_reg_value_info {
	uint8_t type;
	uint32_t reg_addr;
	uint16_t num;
	uint32_t value;
	dma_addr_t phy_addr;
} __packed;

/* dump data node structure */
struct dump_data_list_node {
	struct list_head data_list;
	struct dump_blk p_buf;
};

struct tool_pdata {
	struct list_head dump_data_list;
};

struct audio_tool_pdata {
	struct list_head dump_data_list;
	struct mutex dump_list_lock;

	struct dsp_log_dump_param_info log_param[ADSP_CORE_CNT];
	struct dsp_pcm_dump_param_info pcm_param[ADSP_CORE_CNT];

	struct dump_blk log_blk_info[ADSP_CORE_CNT];
	struct dump_blk pcm_blk_info[ADSP_CORE_CNT];
	struct dump_blk reg_blk_info;
	atomic_t regread_wait;
	wait_queue_head_t reg_wait_que;

	struct mutex log_mem_lock[ADSP_CORE_CNT];
	struct mutex mem_lock; //pcm dump

	char __user *user_buf;

	struct uncache_log_param uncache_log_p;
	uint8_t uncache_log_en_flag;
	int uncache_log_dumped_flag;
};

struct tool_drvdata {
	struct device *dev;
	struct miscdevice miscdev;
	struct fasync_struct *async_queue;

	/* tool ipc driver priv */
	struct audio_ipc_drv_priv *tool_ipc;

	struct mutex power_lock;
	int poweron_cnt;

	int smartpai2s;
};

struct audio_tool_pdata *xr_audio_tool_pdata_get(void);
void xr_audio_tool_del_dump_by_type(uint16_t packet_type);
int xr_audio_tool_set_log_param(int32_t tool_type,
	size_t data_size, void *data);
int xr_audio_tool_set_pcm_param(int32_t tool_type,
	size_t data_size, void *data);
int xr_audio_tool_get_cal_type(struct aud_tool_data *data);
int xr_audio_tool_dump_read(char __user *buf, size_t len);
void xr_audio_tool_dump_copy_put(struct dump_blk p_buf);
void xr_audio_tool_msg_handle(void *msg, int len, void *priv);
void xr_audio_init_tool_dump_data(void);
int xr_audio_init_tool_pdata(void);
int xr_audio_tool_close_msg_send(void);
int xr_audio_tool_reg_value_read(int32_t tool_type,
	size_t data_size, void *data);
int xr_audio_tool_reg_value_write(int32_t tool_type,
	size_t data_size, void *data);
int xr_audio_tool_uncache_log_enable(uint8_t en);
void xr_audio_adsp_uncache_log_dump(void);
int xr_audio_tool_dsp_uncache_log(int32_t tool_type,
	size_t data_size, void *data);
struct tool_drvdata *xr_audio_tool_drvdata_get(void);
extern struct miscdevice audio_tool_misc;

#endif //_XR_AUDIO_TOOL_CORE_H_
