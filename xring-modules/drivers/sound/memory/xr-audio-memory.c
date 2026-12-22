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

#include "xr-audio-cma.h"
#include "xr-audio-memory.h"

struct xr_audio_memlayout g_audio_memlayout;

struct xr_audio_memlayout *xr_audio_memory_pdata_get(void)
{
	struct xr_audio_memlayout *pdata;

	pdata = &g_audio_memlayout;
	return pdata;
}

void xr_free_audio_static_mem(int mem_id, void *vaddr, size_t size)
{
	if (vaddr != NULL) {
		switch (mem_id) {
		case HIFIPLAYBACK_MEM:
		case IOPERFECT_MEM:
			iounmap(vaddr - SMEM_HEAD_SIZE);
			break;
		default:
			iounmap(vaddr);
			break;
		}
		AUD_LOG_INFO(AUD_COMM, "mem_id=%d: vaddr=%p", mem_id, vaddr);
	}
}

void *xr_get_audio_static_mem(int mem_id, uint32_t *phy_addr, size_t size)
{
	uint8_t id = mem_id;
	uint32_t mem_addr = 0;
	void *vir_addr = NULL;
	struct xr_audio_memlayout *pdata = xr_audio_memory_pdata_get();
	int __maybe_unused dev_type = get_device_snd_type();
	uint64_t base = pdata->base_addr;
	size_t real_size = 0;

	switch (id) {
	case MBX_MEM:
		mem_addr = AUDIO_MBX_MEM(base);
		if (mem_addr != 0 && size <= MBH_MAX_SIZE) {
			vir_addr = ioremap_wc(mem_addr, size);
			if (IS_ERR_OR_NULL(vir_addr)) {
				AUD_LOG_ERR(AUD_COMM, "ioremap failed, id: %d.", id);
				return NULL;
			}
			memset(vir_addr, 0x0, size);
		} else
			AUD_LOG_ERR(AUD_COMM, "MBX_MEM ERR: addr=0x%x, size=%zu", mem_addr, size);
		break;
	case CAL_STATIC_MEM:
		mem_addr = AUDIO_CAL_MEM(base, dev_type);
		if (mem_addr != 0 && size <= CAL_LEN(dev_type)) {
			vir_addr = ioremap_wc(mem_addr, size);
			if (IS_ERR_OR_NULL(vir_addr)) {
				AUD_LOG_ERR(AUD_COMM, "ioremap failed, id: %d.", id);
				return NULL;
			}
			memset(vir_addr, 0x0, size);
		} else
			AUD_LOG_ERR(AUD_COMM, "CAL_STATIC_MEM ERR: addr=0x%x, size=%zu", mem_addr, size);
		break;
	case USB_AUD_MEM:
		mem_addr = AUDIO_USB_MEM(base, dev_type);
		if (mem_addr != 0 && size <= USB_MAX_SIZE) {
			vir_addr = ioremap_wc(mem_addr, size);
			if (IS_ERR_OR_NULL(vir_addr)) {
				AUD_LOG_ERR(AUD_COMM, "ioremap failed, id: %d.", id);
				return NULL;
			}
			memset(vir_addr, 0x0, size);
		} else
			AUD_LOG_ERR(AUD_COMM, "USB_AUD_MEM ERR: addr=0x%x, size=%zu", mem_addr, size);
		break;
	case KWS_MEM:
		mem_addr = AUDIO_KWS_MEM(base, dev_type);
		if (mem_addr != 0 && size <= KWS_LEN(dev_type)) {
			vir_addr = ioremap_wc(mem_addr, size);
			if (IS_ERR_OR_NULL(vir_addr)) {
				AUD_LOG_ERR(AUD_COMM, "ioremap failed, id: %d.", id);
				return NULL;
			}
			memset(vir_addr, 0x0, size);
		} else
			AUD_LOG_ERR(AUD_COMM, "KWS_MEM ERR: addr=0x%x, size=%zu", mem_addr, size);
		break;
	case LOG_DUMP_MEM:
		mem_addr = AUDIO_DSP_LOG_MEM(base, dev_type);
		if (mem_addr != 0 && size <= LOG_LEN(dev_type)) {
			vir_addr = ioremap_wc(mem_addr, size);
			if (IS_ERR_OR_NULL(vir_addr)) {
				AUD_LOG_ERR(AUD_COMM, "ioremap failed, id: %d.", id);
				return NULL;
			}
			memset(vir_addr, 0x0, size);
		} else
			AUD_LOG_ERR(AUD_COMM, "LOG_DUMP_MEM ERR: addr=0x%x, size=%zu", mem_addr, size);
		break;
	case MMAP_OFFSET_MEM:
		mem_addr = AUDIO_MMAP_OFFSET_MEM(base, dev_type);
		if (mem_addr != 0 && size <= MMAP_OFFSET_SIZE) {
			vir_addr = ioremap_wc(mem_addr, size);
			if (IS_ERR_OR_NULL(vir_addr)) {
				AUD_LOG_ERR(AUD_COMM, "ioremap failed, id: %d.", id);
				return NULL;
			}
		} else
			AUD_LOG_ERR(AUD_COMM, "MMAP_OFFSET_MEM ERR: addr=0x%x, size=%zu", mem_addr, size);
		break;
	case IOPERFECT_MEM:
		real_size = size + SMEM_HEAD_SIZE;
		mem_addr = AUDIO_IOPERFECT_MEM(base, dev_type);
		if (mem_addr != 0 && real_size <= IOPERFECT_MAX_SIZE) {
			vir_addr = ioremap_wc(mem_addr, real_size);
			if (IS_ERR_OR_NULL(vir_addr)) {
				AUD_LOG_ERR(AUD_COMM, "ioremap failed, id: %d.", id);
				return NULL;
			}
			mem_addr += SMEM_HEAD_SIZE;
			vir_addr += SMEM_HEAD_SIZE;
		} else
			AUD_LOG_ERR(AUD_COMM, "IOPERFECT_MAX_SIZE ERR: addr=0x%x, real_size=%zu", mem_addr, real_size);
		break;
	case HIFIPLAYBACK_MEM:
		real_size = size + SMEM_HEAD_SIZE;
		mem_addr = AUDIO_HIFIPLAYBACK_MEM(base, dev_type);
		if (mem_addr != 0 && real_size <= HIFIPLAYBACK_MAX_SIZE) {
			vir_addr = ioremap_wc(mem_addr, real_size);
			if (IS_ERR_OR_NULL(vir_addr)) {
				AUD_LOG_ERR(AUD_COMM, "ioremap failed, id: %d.", id);
				return NULL;
			}
			mem_addr += SMEM_HEAD_SIZE;
			vir_addr += SMEM_HEAD_SIZE;
		} else
			AUD_LOG_ERR(AUD_COMM, "HIFIPLAYBACK_MAX_SIZE ERR: addr=0x%x, real_size=%zu", mem_addr, real_size);
		break;
	case REG_DUMP_MEM:
		mem_addr = AUDIO_REG_DUMP_MEM(base, dev_type);
		if (mem_addr != 0 && size <= REGDUMP_MAX_SIZE) {
			vir_addr = ioremap_wc(mem_addr, size);
			if (IS_ERR_OR_NULL(vir_addr)) {
				AUD_LOG_ERR(AUD_COMM, "ioremap failed, id: %d.", id);
				return NULL;
			}
		} else
			AUD_LOG_ERR(AUD_COMM, "HIFIPLAYBACK_MAX_SIZE ERR: addr=0x%x, size=%zu", mem_addr, size);
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "unexpect mem_id=%d", mem_id);
		break;
	}
	*phy_addr = mem_addr;

	if (vir_addr)
		AUD_LOG_INFO(AUD_COMM, "mem_id=%d, vir=%p, mem= 0x%x success",
			mem_id, vir_addr, mem_addr);

	return vir_addr;
}

int xr_audio_reserved_mem_init(void)
{
	int ret = 0;
	struct device_node *node;
	u64 reg[2];
	int dev_type = get_device_snd_type();
	u64 used_mem = 0;

	node = of_find_node_by_path("/reserved-memory/rsv_mem_adsp_share");
	if (!node) {
		pr_err("Failed to find reserve memory node for rsv_mem_adsp_share!\n");
		return -ENODEV;
	}

	ret = of_property_read_u64_array(node, "reg", reg, 2);
	if (ret) {
		pr_err("Failed to get reserve memory reg!\n");
		return ret;
	}

	g_audio_memlayout.base_addr = reg[0];
	g_audio_memlayout.end_addr = reg[0] + reg[1];
	used_mem = AUDIO_RESERVEMEM_USED_MEM(g_audio_memlayout.base_addr, dev_type) - g_audio_memlayout.base_addr;
	AUD_LOG_INFO(AUD_COMM, "base: 0x%llx, end: 0x%llx, len:0x%llx, type=%d, used mem=0x%llx",
				g_audio_memlayout.base_addr, g_audio_memlayout.end_addr, reg[1], dev_type, used_mem);

	if (used_mem > reg[1])
		return -1;

	return 0;
}

