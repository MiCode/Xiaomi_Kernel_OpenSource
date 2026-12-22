/* SPDX-License-Identifier: GPL-2.0-only */
/*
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
#ifndef XR_ACD_H_
#define XR_ACD_H_

#include <linux/init.h>
#include <linux/err.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/time.h>
#include <linux/mutex.h>
#include <linux/wait.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <sound/core.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>
#include <sound/pcm.h>
#include <sound/initval.h>
#include <sound/control.h>
#include <sound/timer.h>
#include <asm/dma.h>
#include <linux/dma-mapping.h>
#include <linux/io.h>
#include <linux/of_device.h>
#include <sound/tlv.h>
#include <sound/pcm_params.h>

#include "xr-pcm.h"
#include "xr-acore-api.h"
#include "xr-acore.h"
#include "xr-acore-utils.h"
#include "xr-audio-memory.h"

#define LISTEN_MIN_NUM_PERIODS    1
#define LISTEN_MAX_NUM_PERIODS    8
#define LISTEN_MAX_PERIOD_SIZE    1228800
#define LISTEN_MIN_PERIOD_SIZE    128

#define SNDRV_ACD_LOAD_MODULE 0x1
#define SNDRV_ACD_START_RECOGNITION 0x3
#define SNDRV_ACD_STOP_RECOGNITION 0x4
#define SNDRV_ACD_UNLOAD_MODULE 0x5
#define SNDRV_ACD_WAIT_EVENT 0x6

enum {
	ACD_CMD_INVALID = 0,
	ACD_CMD_PORT_START,
	ACD_CMD_PORT_SUSPEND,
	ACD_CMD_PORT_RESUME,
	ACD_CMD_PORT_STOP,
};

struct xr_audio_acd {
	struct snd_pcm_substream *substream;
	unsigned int pcm_size;
	unsigned int pcm_count;
	unsigned int pcm_irq_pos;       /* IRQ position */
	uint16_t source; /* Encoding source bit mask */

//	uint8_t fe_dai_id;/*pcm fe dai id*/
//	uint8_t pcm_scene_type;/*scene type id*/
	uint16_t session_id;/*pcm session id*/
	uint32_t samp_rate;
	uint32_t channel_mode;
	struct audio_memory_dma_buf *memory_priv;
	phys_addr_t pa;
	uint32_t size;

	uint8_t acd_flag;
	uint8_t acd_event;
	bool start_flag;
	unsigned long count;
	struct mutex acd_lock;

	atomic_t acd_vote_num;
};

int xr_acore_acd_load_module(struct acore_stream *ac_strm, struct kws_module_info *module_info);
int xr_acore_acd_unload_module(struct acore_stream *ac_strm, struct kws_module_info *module_info);
int xr_acore_acd_event_status(struct acore_stream *ac_strm, uint32_t *event_data);
int xr_acore_acd_stop_rec(struct acore_stream *ac_strm, struct kws_module_info *module_info);
int xr_acore_acd_start_rec(struct acore_stream *ac_strm, struct kws_module_info *module_info);
void xr_acore_acd_ctrl_handle(struct xring_aud_msg *sc_msg, struct acore_stream *ac_strm);
int xr_acore_set_acd_flag(struct acore_stream *ac_strm);
int xr_acore_acd_vote(uint16_t sess_id, bool enable);
#endif //XR_ACD_H_

