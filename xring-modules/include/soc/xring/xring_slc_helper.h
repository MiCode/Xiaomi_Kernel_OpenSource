/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __XRING_SLC_HELPER_H__
#define __XRING_SLC_HELPER_H__

#include <linux/dma-mapping.h>
#include <linux/dma-buf.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include <dt-bindings/xring/platform-specific/slc_common.h>

struct slc_pmu_para {
	struct { /* config */
		unsigned int evt_id;
		unsigned int partid_bitmap;
		unsigned int trans;
		unsigned int srcid;
		unsigned int burst;
		unsigned int full;
		unsigned int qos;
		unsigned int start_addr;
		unsigned int end_addr;
	};
	union { /* hardware */
		struct {
			u8 slice_id: 2;
			u8 counter_1: 4;
			u8 counter_2: 4;
			u8 filter_1: 3;
			u8 filter_2: 3;
			u8 evt_1: 4;
			u8 evt_2: 4;
		};
		u64	hw_config;
	};
};

struct slc_ioctl_param {
	u32 partid_bitmap; /* bitmap of target partids; GET returns value of lowest set bit */
	u32 quota_l;
	u32 quota_h;
	u32 prio;
};

#define SLC_IOCTL_MAGIC  'S'
#define SLC_IOC_GET_QUOTA  _IOWR(SLC_IOCTL_MAGIC, 1, struct slc_ioctl_param)
#define SLC_IOC_SET_QUOTA  _IOW(SLC_IOCTL_MAGIC,  2, struct slc_ioctl_param)
#define SLC_IOC_GET_PRIO   _IOWR(SLC_IOCTL_MAGIC, 3, struct slc_ioctl_param)
#define SLC_IOC_SET_PRIO   _IOW(SLC_IOCTL_MAGIC,  4, struct slc_ioctl_param)


#define MMU_PROT_PARTID_SHIFT  59
#define MMU_PROT_PARTID_BITS   0xFULL
#define MMU_PROT_PARTID_MASK   (MMU_PROT_PARTID_BITS << MMU_PROT_PARTID_SHIFT)
#define MMU_SET_PROT_PARTID(prot, partid) \
	__pgprot_modify(prot, MMU_PROT_PARTID_MASK, (((u64)partid << MMU_PROT_PARTID_SHIFT) & MMU_PROT_PARTID_MASK))

#define IOMMU_SET_PROT_PARTID(prot, partid) \
	((prot & ~IOMMU_PARTID) | ((partid << IOMMU_PROT_PARTID_SHIFT) & IOMMU_PARTID))
#define IOMMU_GET_PROT_PARTID(prot) \
	(((prot) & IOMMU_PARTID) >> IOMMU_PROT_PARTID_SHIFT)

#if defined(CONFIG_XRING_SLC_DEBUG)
	#define __deprecated_msg(m)
#else
	#define __deprecated_msg(m)	__attribute__((deprecated(m)))
#endif

#if IS_ENABLED(CONFIG_XRING_SLC)
int slc_enable(enum slc_partid id);
int slc_bypass(enum slc_partid id);
int slc_dma_buf_set_partid(struct dma_buf *buf, enum slc_partid id);
int slc_dma_buf_get_partid(struct dma_buf *buf);
struct page *slc_alloc_pages(gfp_t gfp_mask, unsigned int order);
int slc_free_pages(struct page *pages, unsigned int order);
int slc_dfx_dump_info(unsigned int bitmap);
int slc_set_partid_gpu_overwrite(enum slc_partid id, int overwrite);
int slc_set_partid_sticky(enum slc_partid id, u32 sticky);
int slc_set_partid_same_replace(enum slc_partid id, u32 replace);
int slc_set_partid_priority(enum slc_partid id, bool high_pri);
u32 slc_get_partid_quota_wmarks(enum slc_partid id);
int slc_set_partid_quota_wmarks(enum slc_partid id, u16 low, u16 high);
#else
static inline int slc_enable(enum slc_partid id) {return 0; }
static inline int slc_bypass(enum slc_partid id) {return 0; }
static inline int slc_dma_buf_set_partid(struct dma_buf *buf, enum slc_partid id) {return 0; }
static inline int slc_dma_buf_get_partid(struct dma_buf *buf) {return 0; }
static inline struct page *slc_alloc_pages(gfp_t gfp_mask, unsigned int order) {return alloc_pages(gfp_mask, order); }
static inline int slc_free_pages(struct page *pages, unsigned int order) {__free_pages(pages, order); return 0; }
static inline int slc_dfx_dump_info(unsigned int bitmap) {return 0; }
static inline int slc_set_partid_gpu_overwrite(enum slc_partid id, int overwrite) {return 0; }
static inline int slc_set_partid_sticky(enum slc_partid id, u32 sticky) {return 0; }
static inline int slc_set_partid_same_replace(enum slc_partid id, u32 replace) {return 0; }
static inline int slc_set_partid_priority(enum slc_partid id, bool high_pri) {return 0; }
static inline u32 slc_get_partid_quota_wmarks(enum slc_partid id) {return 0; }
static inline int slc_set_partid_quota_wmarks(enum slc_partid id, u16 low, u16 high) {return 0; }
#endif

#if IS_ENABLED(CONFIG_XRING_SLC_DEBUG)
int slc_raw_pmu_enable(struct slc_pmu_para *para);
u64 slc_raw_pmu_disable(struct slc_pmu_para *para);
int slc_set_partid_read_alloc_mode(enum slc_partid id, u32 mode);
int slc_set_partid_write_alloc_mode(enum slc_partid id, u32 mode);
#else
static inline int slc_raw_pmu_enable(struct slc_pmu_para *para) {return 0; }
static inline u64 slc_raw_pmu_disable(struct slc_pmu_para *para) {return 0; }
static inline int slc_set_partid_read_alloc_mode(enum slc_partid id, u32 mode) {return 0; }
static inline int slc_set_partid_write_alloc_mode(enum slc_partid id, u32 mode) {return 0; }
#endif

#endif /* __XRING_SLC_HELPER_H__ */
