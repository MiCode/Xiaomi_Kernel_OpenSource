// SPDX-License-Identifier: GPL-2.0-only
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
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/timer.h>
#include <linux/jiffies.h>
#include <linux/module.h>
#include <linux/debugfs.h>
#include <linux/miscdevice.h>
#include <linux/dma-mapping.h>
#include <linux/of_device.h>
#include <linux/of_address.h>
#include <linux/bitops.h>
#include <dt-bindings/xring/platform-specific/memory_layout.h>
#include "xr-audio-cma.h"
#include "xr-audio-memory.h"


/************************************************************************
 * function: xr_audio_smem_alloc
 * description: alloc share memory between ap and adsp
 * parameter:
 *		phy_addr : physical address of share memory
 * return:
 *		char * : virtual address of share memory
 ************************************************************************/
char *xr_audio_smem_alloc(int mem_id, struct device *dev, dma_addr_t *phy_addr, size_t size)
{
	void *vir_addr = NULL;

	/*data buffer virtual address*/
	vir_addr = xr_audio_buffer_alloc(mem_id, dev, size + SMEM_HEAD_SIZE, phy_addr);

	if (!vir_addr)
		return NULL;

	AUD_LOG_DBG(AUD_CORE, "mem_id:%d v_addr:%p p_addr=0x%llx size = %zu success",
			mem_id, vir_addr, (uint64_t)*phy_addr, size);

	*phy_addr += SMEM_HEAD_SIZE;
	vir_addr += SMEM_HEAD_SIZE;

	return vir_addr;
}


/************************************************************************
 * function: xr_audio_smem_free
 * description: free share memory between ap and adsp
 * parameter:
 *		phy_addr : physical address of share memory
 *		vaddr : virtual address of share memory
 * return:
 *		0 : success
 *		other : failure
 ************************************************************************/
void xr_audio_smem_free(int mem_id, struct device *dev, size_t size, void *vaddr, dma_addr_t phy_addr)
{
	void *vir_addr = vaddr;
	dma_addr_t pa = phy_addr;

	if (pa) {
		vir_addr = vaddr - SMEM_HEAD_SIZE;
		pa = phy_addr - SMEM_HEAD_SIZE;
		AUD_LOG_DBG(AUD_CORE, "mem_id:%d v_addr:%p p_addr=0x%llx size = %zu",
			mem_id, vir_addr, pa, size);

		if (vir_addr == NULL || pa == 0)
			return;

		xr_audio_buffer_free(mem_id, dev, size + SMEM_HEAD_SIZE, vir_addr, pa);
	}
}

void *xr_audio_memory_alloc(int mem_id, struct device *dev, void *phy_addr, size_t size)
{
	void *ret_ptr = NULL;

	switch (mem_id) {
	case MBX_MEM:
	case CAL_STATIC_MEM:
	case USB_AUD_MEM:
	case KWS_MEM:
	case LOG_DUMP_MEM:
	case MMAP_OFFSET_MEM:
	case IOPERFECT_MEM:
	case HIFIPLAYBACK_MEM:
	case REG_DUMP_MEM:
		ret_ptr = xr_get_audio_static_mem(mem_id, (uint32_t *)phy_addr, size);
		break;
	case NNE_MEM:
	case CAL_DYNAMIC_MEM:
		ret_ptr = xr_audio_buffer_alloc(mem_id, dev, size, (dma_addr_t *)phy_addr);
		break;
	case MMAP_PLAY_MEM:
	case MMAP_REC_MEM:
	case PCM_DUMP_MEM:
	case CAR_RECORD_MEM:
	case DIRECT_MEM:
	case OFFLOAD_MEM:
	case KWSPCM_MEM:
	case CAR_WAV_MEM:
	case PCM_MEM:
		ret_ptr = xr_audio_smem_alloc(mem_id, dev, (dma_addr_t *)phy_addr, size);
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "mem_id=%d is undefined alloc Error", mem_id);
		break;
	}
	return ret_ptr;
}
EXPORT_SYMBOL(xr_audio_memory_alloc);

void xr_audio_memory_free(int mem_id, struct device *dev, size_t size, void *vaddr, dma_addr_t paddr)
{
	switch (mem_id) {
	case MBX_MEM:
	case CAL_STATIC_MEM:
	case USB_AUD_MEM:
	case KWS_MEM:
	case LOG_DUMP_MEM:
	case MMAP_OFFSET_MEM:
	case IOPERFECT_MEM:
	case HIFIPLAYBACK_MEM:
	case REG_DUMP_MEM:
		xr_free_audio_static_mem(mem_id, vaddr, size);
		break;
	case NNE_MEM:
	case CAL_DYNAMIC_MEM:
		xr_audio_buffer_free(mem_id, dev, size, vaddr, paddr);
		break;
	case MMAP_PLAY_MEM:
	case MMAP_REC_MEM:
	case PCM_DUMP_MEM:
	case CAR_RECORD_MEM:
	case DIRECT_MEM:
	case OFFLOAD_MEM:
	case KWSPCM_MEM:
	case CAR_WAV_MEM:
	case PCM_MEM:
		xr_audio_smem_free(mem_id, dev, size, vaddr, paddr);
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "mem_id =%d alloc error", mem_id);
		break;
	}
}
EXPORT_SYMBOL(xr_audio_memory_free);
