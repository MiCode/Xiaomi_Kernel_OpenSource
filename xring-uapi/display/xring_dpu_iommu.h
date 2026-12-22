/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2025 XiaoMi, Inc.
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

#ifndef _XRING_DPU_IOMMU_H_
#define _XRING_DPU_IOMMU_H_

#define DISPLAY_IOMMU_PLANE_MAX    3

/**
 * struct iommu_format_info - plane format info used by iommu
 *
 * @offsets: Offset from buffer start in bytes
 * @is_afbc: is afbc mode or not
 * @is_wfd: is wfd mode or not
 */
struct iommu_format_info {
	__u32 offsets[DISPLAY_IOMMU_PLANE_MAX];
	__u16 is_afbc;
	__u16 is_wfd;
};

struct dmabuf_map_data {
	/* input info */
	int share_fd;
	struct iommu_format_info format_info;

	/* output info */
	__u32 plane_num;
	__u32 iova_offsets[DISPLAY_IOMMU_PLANE_MAX];
	__u32 tlb_offsets[DISPLAY_IOMMU_PLANE_MAX];
	__u64 tlb_pa;
	__u64 iova;
	__u64 paddr;
	__u64 wfd_info_addr;
	__u32 reserved[2];
};

#define IOMMU_MAGIC 'I'
#define IOMMU_MAP_IOVA       _IOWR(IOMMU_MAGIC, 0x01, struct dmabuf_map_data)
#define IOMMU_GET_IOVA       _IOWR(IOMMU_MAGIC, 0x02, struct dmabuf_map_data)
#define IOMMU_SYNC_CACHE_FOR_CPU _IOWR(IOMMU_MAGIC, 0x04, struct dmabuf_map_data)
#endif /* _XRING_DPU_IOMMU_H_ */
