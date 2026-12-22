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

#ifndef XR_AUDIO_MEMORY_
#define XR_AUDIO_MEMORY_

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/sizes.h>

#include "xr-audio-log.h"
#include "xr-acore-api.h"
#include "xr-acore-define.h"
#include "xr-audio-memlayout.h"
#include "adsp_boot_driver.h"

enum mem_id {
	MBX_MEM = 0x0, //ipc mailbox
	CAL_STATIC_MEM, //calibration static
	USB_AUD_MEM,
	KWS_MEM,   //KWS MODEL
	LOG_DUMP_MEM,
	PCM_DUMP_MEM, //5
	REG_DUMP_MEM,
	CAL_DYNAMIC_MEM, //calibration dyncmic
	DIRECT_MEM, //direct usecase
	OFFLOAD_MEM, //pcm offload + compress offload usecase
	PCM_MEM, //10 other pcm
	MMAP_OFFSET_MEM, //mmap smem head
	MMAP_PLAY_MEM, //mmap playback usecase
	MMAP_REC_MEM, //mmap record usecase
	CAR_RECORD_MEM, //CAR record usecase
	CAR_WAV_MEM, //15 CAR,wav...
	NNE_MEM,
	KWSPCM_MEM,
	IOPERFECT_MEM,
	HIFIPLAYBACK_MEM,
	MEM_MAX,
};

//reserved memory
#define NNE_LEN(type) (NNE_MAX_SIZE)
#define CAL_LEN(type) (CAL_MAX_SIZE)
#define KWS_LEN(type) (KWS_MAX_SIZE)
#define LOG_LEN(type) (LOG_MAX_SIZE)
#define PCMDUMP_LEN(type) (PCM_DUMP_MAX_SIZE)

#define AUDIO_NNE_MEM(base)   (base)
#define AUDIO_MMAP_PLAY_MEM(base, type) (AUDIO_NNE_MEM(base) + NNE_LEN(type) / PAGE_SIZE)
#define AUDIO_MMAP_REC_MEM(base, type) (AUDIO_MMAP_PLAY_MEM(base, type) + MMAP_PLAY_MAX_SIZE / PAGE_SIZE)
#define AUDIO_PCM_DUMP_MEM(base, type) (AUDIO_MMAP_REC_MEM(base, type) + MMAP_REC_MAX_SIZE / PAGE_SIZE)
#define AUDIO_DIRECT_MEM(base, type) (AUDIO_PCM_DUMP_MEM(base, type) + PCMDUMP_LEN(type) / PAGE_SIZE)
#define AUDIO_KWSPCM_MEM(base, type) (AUDIO_DIRECT_MEM(base, type) + DIRECT_MAX_SIZE / PAGE_SIZE)
#define AUDIO_OFFLOAD_MEM(base, type) (AUDIO_KWSPCM_MEM(base, type) + KWSPCM_MAX_SIZE / PAGE_SIZE)
#define AUDIO_GENPOOL_MEM(base, type) (AUDIO_OFFLOAD_MEM(base, type) + OFFLOAD_MAX_SIZE / PAGE_SIZE)

#define AUDIO_PFN_USED_MEM(base, type)  (AUDIO_GENPOOL_MEM(base, type) + GENPOOL_MAX_SIZE  / PAGE_SIZE)

struct xr_audio_memlayout {
	uint64_t base_addr;
	uint64_t end_addr;

	struct cma *cma_area;
	struct cma *huge_cma_area;
};

struct xr_audio_memlayout *xr_audio_memory_pdata_get(void);
int xr_audio_reserved_mem_init(void);
void xr_free_audio_static_mem(int mem_id, void *vaddr, size_t size);
void *xr_get_audio_static_mem(int mem_id, uint32_t *phy_addr, size_t size);

void *xr_audio_memory_alloc(int mem_id, struct device *dev, void *phy_addr, size_t size);
void xr_audio_memory_free(int mem_id, struct device *dev, size_t size,  void *vaddr, dma_addr_t paddr);

#endif //_XR_AUDIO_MEMORY_
