/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRING_CBM_API_H
#define XRING_CBM_API_H
#include <linux/types.h>
#include <linux/dma-buf.h>

extern struct cam_buf_manager g_cam_buf_mgr;

struct cam_buf_request {
	size_t size;
	uint32_t region_handle;
	unsigned int flags;
	int ctx_id;
};

struct cam_buf_map {
	int fd;
	uint32_t region_handle;
	unsigned int flags;
	int ctx_id;
};

struct cam_buf_desc {
	uint64_t buf_handle;
	uintptr_t kvaddr;
	dma_addr_t iovaddr;
};

enum cam_buf_cache_ops {
	CAM_BUF_CPU_ACCESS_BEGIN,
	CAM_BUF_CPU_ACCESS_END
};

struct cam_buf_cache {
	uint64_t buf_handle;
	uint32_t is_partial;
	uint32_t offset;
	uint32_t size;
	enum cam_buf_cache_ops ops;
};

size_t sg_table_len(struct sg_table *sg_tlb);

int cbm_buf_get(struct cam_buf_request *req, struct cam_buf_desc *desc);
int cbm_buf_put(struct cam_buf_desc *desc);

int cbm_buf_map(struct cam_buf_map *map_info, struct cam_buf_desc *desc);

int cbm_dma_buf_cache_ops(struct cam_buf_cache *cache);

int cbm_buf_get_by_handle(uint64_t buf_handle, struct cam_buf_desc *desc, size_t *size);

int cbm_iova_region_alloc(uint32_t region_id, int ctx_id);
int cbm_iova_region_free(uint32_t region_handle);
int cbm_iova_region_size(uint32_t region_handle);

int xrisp_cbm_ioctl(void *cmd, int ctx_id);
void cbm_buf_release_all(void);
void cbm_buf_release_ctx(int ctx_id);
#endif
