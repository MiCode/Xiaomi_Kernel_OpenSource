/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DKSM_IOMMU_H_
#define _DKSM_IOMMU_H_

#include <linux/rbtree.h>
#include <linux/spinlock.h>
#include <linux/dma-buf.h>
#include <linux/scatterlist.h>
#include <linux/atomic.h>
#include <display/xring_dpu_iommu.h>

#include "dksm_chrdev.h"

// page size set 4K.
#define DPU_MMU_PAGE_SHIFT (12)
#define DPU_MMU_PAGE_SIZE (1UL << DPU_MMU_PAGE_SHIFT)

#define SIZE_16_BYTES 16
#define EXTRA_ENTRY 120
#define EXTRA_TLB_ALIGN_ENTRY 12
#define BUS_INTERLEAVE_FLAG_BIT (1 << 26)
#define GET_TLB_SIZE(buf_size) ((((buf_size) >> DPU_MMU_PAGE_SHIFT) + EXTRA_TLB_ALIGN_ENTRY + EXTRA_ENTRY) * 4)
#define IOVE_ALIGN	  (4 * DPU_MMU_PAGE_SIZE)

#define CACHE_SGL_MAX_ENTRIES (512)

/**
 * struct dksm_sgl_entry - simplified scatterlist entry for TLB repair
 * @addr_pfn: physical page frame number (addr >> PAGE_SHIFT), 28-bit covers 40-bit PA
 * @length: buffer length in bytes
 */
struct dksm_sgl_entry {
	u32 addr_pfn;
	u32 length;
};

/**
 * struct iova_domain - iova info
 *
 * @node: node of rb_node, store all iova domain
 *
 * @is_afbc: is afbc mode or not
 * @is_scramble_en: is scramble mode or not
 * @afbc_header_page_count: afbc header page count
 *
 * @size: buffer size in byte for mapping buffer
 * @plane_num: plane number of buffer
 * @iova_offsets: offset of plane from iova base addr
 * @iova: iova base addr
 *
 * @tlb_size: size of tlb
 * @tlb_pa: physical addr of tlb
 * @tlb_vaddr: virtual addr of tlb
 * @tlb_offsets: offset of plane tbu base addr, from tlb_pa or tlb_vaddr
 *
 * @ref: refcount of map
 * @key: key of rb_node, such as dma buf
 * @pid: process id (unused briefly)
 * @cache_sgl: simplified sgl entries (addr + length) for TLB repair.
 * @cache_nents: number of entries in cache_sgl.
 * @wfd_info_addr: wfc slice info paddr in dmabuffer
 */
struct iova_domain {
	struct rb_node node;

	bool is_afbc;
	bool is_scramble_en;
	long long afbc_header_page_count;

	u32 size;
	u8 plane_num;
	unsigned int iova_offsets[DISPLAY_IOMMU_PLANE_MAX];
	unsigned long iova;
	unsigned long paddr;

	u32 tlb_size;
	dma_addr_t tlb_pa;
	void *tlb_vaddr;
	unsigned int tlb_offsets[DISPLAY_IOMMU_PLANE_MAX];

	atomic_long_t ref;
	u64 key;
	pid_t pid;

	struct dma_buf *dmabuf;

	struct dksm_sgl_entry *cache_sgl;
	u32 cache_nents;

	u64 wfd_info_addr;
};

/**
 * struct dksm_iommu_context - iommu context
 *
 * @iova_lock: spin lock used to protect rb tree
 * @iova_root: root node of rb tree
 *
 * @iova_start: start addr of iova
 * @iova_size: total size of iova pool
 * @iova_align: PAGE_SIZE
 * @iova_pool: pointer of iova pool
 *
 * @dev: point of struct device, such as drm_device
 * @chrdev: chrdev of iommu
 * @is_inited: is iommu inited or not
 */
struct dksm_iommu_context {
	spinlock_t iova_lock;
	struct rb_root iova_root;

	unsigned long iova_start;
	unsigned long iova_size;
	unsigned long iova_align;

	struct gen_pool *iova_pool;

	struct device *dev;
	struct dksm_chrdev chrdev;
	bool is_inited;
};

/**
 * dksm_iommu_create_iova_domain - create iova domain
 *
 * @iova_dom: pointer of struct iova_domain
 * Return int -EINVAL if failed
 */
int dksm_iommu_create_iova_domain(struct iova_domain *iova_dom);

/**
 * dksm_iommu_fill_pt_entry - assemble tlb page table
 *
 * @iova_dom: iova_domain can't be NULL, must be valid for some plane
 * @sgt: pointer of struct sg_table, which is used to map iova to tlb
 */
void dksm_iommu_fill_pt_entry(struct iova_domain *iova_dom, struct sg_table *sgt);

/**
 * dksm_iommu_map_dmabuf - map iova by dmabuf
 *
 * @dmabuf: pointer of struct dma_buf
 * @sgt: pointer of struct sg_table. sgt is optional.
 * if sgt is null, this func will get sgt from dma buf
 * Return struct iova_domain*
 * @format_info: pointer of struct iommu_format_info, can't be NULL
 */
struct iova_domain *dksm_iommu_map_dmabuf(struct dma_buf *dmabuf, struct sg_table *sgt,
		struct iommu_format_info *format_info);
/**
 * dksm_iommu_unmap_dmabuf - unmap iova by dmabuf
 *
 * @dmabuf: pointer of struct dma_buf
 */
void dksm_iommu_unmap_dmabuf(struct dma_buf *dmabuf);

/**
 * dksm_iommu_context_init - init iommu ctx
 *
 * @dev: device of drm_dev
 * Return int
 */
int dksm_iommu_context_init(struct device *dev);

/**
 * dksm_iommu_context_deinit - deinit iommu ctx
 */
void dksm_iommu_context_deinit(void);

/**
 * dksm_iommu_destroy_iova_domain - destroy iova domain
 *
 * @iova_dom: pointer of struct iova_domain
 */
void dksm_iommu_destroy_iova_domain(struct iova_domain *iova_dom);

int dksm_iommu_cma_buffer_map(struct iova_domain *out_iova_dom, dma_addr_t paddr, u32 size);

void dksm_iommu_cma_buffer_unmap(struct iova_domain *iova_dom);

struct sg_table *dksm_iommu_dmabuf_get_sgtable(struct dma_buf *dmabuf,
		struct dma_buf_attachment **attach);

void dksm_iommu_dmabuf_put_sgtable(struct dma_buf *dmabuf,
		struct dma_buf_attachment *attach, struct sg_table *sgt);

/**
 * dksm_iommu_tlb_buffer_check_and_repair - check and repair one tlb buffer
 *
 * @tlb_pa: tlb physical address read from hardware register
 */
void dksm_iommu_tlb_buffer_check_and_repair(dma_addr_t tlb_pa);

void dksm_iommu_dump_tlb_buffer(phys_addr_t tlb_pa, u64 frame_no, u64 ts_top, u32 tbu_id);

void dksm_iommu_dump_iova_domain_by_dmabuf(struct dma_buf *dmabuf);
#endif
