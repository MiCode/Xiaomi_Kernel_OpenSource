/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#ifndef _MALI_KBASE_XR_SLC_H_
#define _MALI_KBASE_XR_SLC_H_
#include "xring_slc_helper.h"
#include "mali_kbase_defs.h"

#define MAX_VPARTID_NUM                   MEMORY_GROUP_MANAGER_NR_GROUPS
#define MAX_PARTID_NUM                    16
#define MAX_ALLOC_IDX                     32
#define PER_PARTID_COUNT                  5
#define PER_ALLOC_POLICY_COUNT            8
#define PARTID_FIELD_WIDTH                6
#define PARTID_MASK                       0x3f
#define ALLOC_POLICY_FIELD_WIDTH          4
#define ALLOC_POLICY_MASK                 0xf

enum ACCESS_DIR {
	DIR_WRITE = 0,
	DIR_READ,
	DIR_MAX
};

/**
 * enum GPU_VPARTID - enumerate for GPU vpartid
 * @VPARTID_0:           default vpartid, remap to partid 0.
 * @VPARTID_SHARE:       vpartid for dmabuf.
 */
enum GPU_VPARTID {
	VPARTID_0 = 0,
	VPARTID_1 = 1,
	VPARTID_2 = 2,
	VPARTID_3 = 3,
	VPARTID_4 = 4,
	VPARTID_5 = 5,
	VPARTID_6 = 6,
	VPARTID_7 = 7,
	VPARTID_8 = 8,
	VPARTID_9 = 9,
	VPARTID_10 = 10,
	VPARTID_11 = 11,
	VPARTID_12 = 12,
	VPARTID_13 = 13,
	VPARTID_14 = 14,
	VPARTID_15 = 15,
	VPARTID_16 = 16,
	VPARTID_17 = 17,
	VPARTID_18 = 18,
	VPARTID_19 = 19,
	VPARTID_20 = 20,
	VPARTID_21 = 21,
	VPARTID_22 = 22,
	VPARTID_23 = 23,
	VPARTID_24 = 24,
	VPARTID_25 = 25,
	VPARTID_26 = 26,
	VPARTID_27 = 27,
	VPARTID_28 = 28,
	VPARTID_29 = 29,
	VPARTID_30 = 30,
	VPARTID_SHARE = 31,
};

enum GPU_PARTID {
	GPU_PARTID_4 = PARTID_GPU_1,
	GPU_PARTID_5 = PARTID_GPU_2,
	GPU_PARTID_6 = PARTID_GPU_3,
	GPU_PARTID_MAX,
};

enum ALLOC_POLICY_SEL {
	SEL_CFG_MODE = SW_CFG_SEL,
	SEL_GPU_MODE = HW_PORT_TRANS_SEL,
	SEL_MODE_MAX = ALLOC_POLICY_SEL_MAX,
};

enum READ_ALLOC_POLICY {
	READ_NO_ALLOC,
	READ_ALLOC,
	READ_CLEANINV,
	READ_POLICY_MAX,
};

enum WRITE_ALLOC_POLICY {
	WRITE_NO_ALLOC,
	WRITE_ALLOC,
	WRITE_POLICY_MAX,
};

enum AXCACHE_SEL {
	PBHA_MODE,
	AXCACHE_MODE,
	PBHA1_MODE,
	INTID_MODE,
	AXCACHE_SEL_MAX,
};

typedef union {
	struct vpartid_remap_partid {
		u32 vpart_0_remap_partid :6;
		u32 vpart_1_remap_partid :6;
		u32 vpart_2_remap_partid :6;
		u32 vpart_3_remap_partid :6;
		u32 vpart_4_remap_partid :6;
		u32 reserved :2;
	} field;
	u32 val;
} REG_REMAP_PARTID;

typedef union {
	struct allocidx_remap_allocpol {
		u32 allocidx_0_remap_allocpol :4;
		u32 allocidx_1_remap_allocpol :4;
		u32 allocidx_2_remap_allocpol :4;
		u32 allocidx_3_remap_allocpol :4;
		u32 allocidx_4_remap_allocpol :4;
		u32 allocidx_5_remap_allocpol :4;
		u32 allocidx_6_remap_allocpol :4;
		u32 allocidx_7_remap_allocpol :4;
	} field;
	u32 val;
} REG_REMAP_ALLOCPOL;

struct gpu_vpartid {
	u8 vpartid;
	u8 partid_map;
	u8 alloc_policy_read;
	u8 alloc_policy_write;
};

void kbase_xr_slc_init(struct kbase_device * const kbdev);
void kbase_xr_slc_term(struct kbase_device *kbdev);
void kbase_xr_slc_enable(struct kbase_device * const kbdev);
void kbase_xr_slc_disable(struct kbase_device *kbdev);
int kbase_xr_slc_select_axcache(
		    struct kbase_device * const kbdev, int axcache_sel);
int kbase_xr_slc_setup_partid_remap(struct kbase_device * const kbdev,
		    int vpartid, int partid);
int kbase_xr_slc_setup_alloc_policy_remap(struct kbase_device * const kbdev,
		    int dir, int allocidx, int alloc_mode);
int kbase_xr_slc_get_partid(struct kbase_device * const kbdev, int vpartid);

#endif /* _MALI_KBASE_XR_SLC_H */
