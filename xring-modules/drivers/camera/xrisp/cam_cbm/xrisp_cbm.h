/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRING_CBM_H
#define XRING_CBM_H

#include <linux/dcache.h>
#include <linux/types.h>
#include <linux/kobject.h>
#include <linux/debugfs.h>
#include <linux/completion.h>
#include <linux/dma-direction.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include "xrisp_cdm_api.h"

#define CBM_MAX_TABLE_LEN		(2048)
#define CBM_REGION_NAME_LEN		(32)
#define XRISP_CAM_BUF_MAX_SIZE		(1024 * 1024 * 1024) /* 512MB max single buffer allocation */

enum cam_buf_status {
	CAM_BUF_INVALID,
	CAM_BUF_RELEASE,
	CAM_BUF_DEFER_RELEASE,
	CAM_BUF_ALLOC,
	CAM_BUF_MAP
};

enum iomap_safe_map_type {
	BUF_NOT_SSMMU_MAPED = 0,
	CAMBUF_SSMMU_MAPED,
	SECBUF_SSMMU_MAPED,
};

#define BUF_ACTION_STR(action)	(action == CAM_BUF_ALLOC ? "alloc" :			\
				(action == CAM_BUF_MAP) ? "map" :			\
				(action == CAM_BUF_RELEASE) ? "release" :		\
				(action == CAM_BUF_DEFER_RELEASE) ? "defer release" :\
				 "invlid")

struct cam_buf_handle {
	uint64_t fd : 32;
	uint64_t idx : 16;
	uint64_t ctx_id : 8;
	uint64_t reserved0 : 8;
};

struct cam_buf_iomap {
	dma_addr_t iovaddr;
	dma_addr_t iommuaddr;
	struct cam_share_buf_region *region;
	int iommu_port;
	size_t size;
	ssize_t iommu_size;
	struct dma_buf *buf;
	struct sg_table *sgl;
	bool is_sec;
	struct dma_buf_attachment *attach;
	enum dma_data_direction direction;
};

struct cam_region_handle {
	uint32_t id : 8;
	uint32_t reserved0 : 8;
	uint32_t ctx_id    : 8;
	uint32_t reserved1 : 8;
};


union region_handle {
	uint32_t region_handle;
	struct cam_region_handle hdl;
};

struct region_info {
	uint8_t region_id;
	dma_addr_t addr_base;
	size_t size;
};

struct cam_share_buf_region {
	char name[CBM_REGION_NAME_LEN];
	union region_handle user[MAX_CTX_ID];
	uint8_t region_id;
	atomic_t user_count;
	dma_addr_t addr_base;
	size_t max_size;
	size_t cur_size;
	struct list_head buf_elem;
	struct mutex lock;
	struct kobj_attribute attr;
};

struct xrisp_set_mpu_region {
	uint32_t msg;
	uint32_t region_id;
	uint64_t base;
	uint32_t size;
};

struct cam_buf_element {
	union {
		uint64_t buf_handle;
		struct cam_buf_handle hdl;
	};

	struct list_head region_head;
	union {
		uint32_t region_handle;
		struct cam_region_handle region_hdl;
	};

	int32_t fd;
	unsigned long i_ino;
	size_t size;
	struct dma_buf *buf;
	bool mapio;
	dma_addr_t iova;
	bool mapk;
	uintptr_t kva;
	uint32_t sfd;

	struct cam_buf_iomap iomap;

	struct mutex lock;
	enum cam_buf_status status;
	bool is_internal;
	bool is_imported;
	struct timespec64 timestamp;
	bool uncached;

	struct dentry *entry;
};

struct cam_sec_buf_domain {
	struct device *dev;
	struct iommu_domain *domain;
	uint32_t sid_sel_bits;
	bool valid;
};

#define SID_SEL_SHIFT	36

struct cam_buf_manager {
	struct device *dev;
	struct dma_heap *system_heap;
	struct dma_heap *system_uncached_heap;
	struct dma_heap *sec_heap;
	struct iommu_domain *i_domain;
	struct iommu_group *i_group;
	struct iommu_device *i_dev;

	bool valid;

	struct cam_sec_buf_domain sec_domain;

	unsigned long *bitmap;
	size_t bits;
	struct cam_buf_element buf_tbl[CBM_MAX_TABLE_LEN];
	struct mutex lock_tbl;

	struct cam_share_buf_region sh_buf_region[XRISP_CAM_SHM_REGION_MAX];
	struct completion set_region_complete;

	struct dentry *debugfs;
	struct dentry *cbt_entry;
	struct kobject *kobj;
};

extern struct cam_buf_manager g_cam_buf_mgr;
extern atomic_t fw_panic_flag;

int cbm_cbt_init(void);
void cbm_cbt_exit(void);

int cbm_iova_region_init(void);
void cbm_iova_region_exit(void);

bool cbm_valid(void);

int cbm_buf_iovmap(struct cam_buf_iomap *iomap);
void cbm_buf_iovunmap(struct cam_buf_iomap *iomap);
int sec_buf_iovmap(struct cam_buf_iomap *iomap, uint32_t sfd, uint32_t flags);
void sec_buf_iovunmap(struct cam_buf_iomap *iomap, uint32_t sfd);

void cbm_buf_lock(struct cam_buf_element *cbm_buf);
void cbm_buf_unlock(struct cam_buf_element *cbm_buf);

void pr_cam_buf(struct cam_buf_element *cbm_buf);

int cbm_debugfs_init(void);
void cbm_debugfs_exit(void);
int cbt_debugfs_install(struct dentry *entry, struct cam_buf_element *cbm_buf);
void cbt_debugfs_uninstall(struct cam_buf_element *cbm_buf);
int cbm_sysfs_init(void);
void cbm_sysfs_exit(void);
int cbm_iova_region_sysfs_install(struct cam_share_buf_region *region);
void cbm_iova_region_sysfs_uninstall(struct cam_share_buf_region *region);

int cbm_iova_region_alloc(uint32_t region_id, int ctx_id);
int cbm_iova_region_free(uint32_t region_handle);
int cbm_iova_region_free_idx(uint32_t region_idx);
int cbm_iova_region_free_ctx(int ctx_id);

struct cam_share_buf_region *cbm_get_iova_region(uint32_t region_handle);
void cbm_buf_add_to_region(struct cam_share_buf_region *region, struct cam_buf_element *buf);
void cbm_buf_del_form_region(struct cam_buf_element *buf);
void cbm_iova_region_lock(struct cam_share_buf_region *region);
void cbm_iova_region_unlock(struct cam_share_buf_region *region);
struct cam_buf_element *cbm_iova_region_find_suitable_buf(struct cam_share_buf_region *region,
							  uint32_t size);

#endif
