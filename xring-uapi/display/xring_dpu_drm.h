/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef __XRING_DPU_DRM_H__
#define __XRING_DPU_DRM_H__

#include <linux/types.h>
#include <drm/drm.h>

/* the maximum number of supported solid layer */
#define MAX_DPU_SOLID_LAYER_COUNT 16

/**
 * @SOLID_MODE_INSIDE: dpu solid mode inside
 * @SOLID_MODE_OUTSIDE: dpu solid mode outside
 */
#define SOLID_MODE_INSIDE 0
#define SOLID_MODE_OUTSIDE 1

/**
 * @DPU_BLEND_MODE_PREMULTI: This Layer has already been pre multiplied
 * @DPU_BLEND_MODE_COVERAGE: This layer is not pre multiplied
 * @DPU_BLEND_MODE_NONE: Do not mix, directly cover
 */
#define SOLID_BLEND_MODE_INVALID -1
#define SOLID_BLEND_MODE_PREMULTI 0
#define SOLID_BLEND_MODE_COVERAGE 1
#define SOLID_BLEND_MODE_NONE 2

/* the maximum number of supported roi in one layer */
#define MAX_ROI_COUNT 2
#define SIDE_NUM 2

/**
 * dpu_general_color - dpu general color config structure
 * @r: color red
 * @g: color green
 * @b: color blue
 * @a: color alpha
 */
struct dpu_general_color {
	__u16 r;
	__u16 g;
	__u16 b;
	__u16 a;
};

/**
 * dpu_general_rect - dpu general rectangle structure
 * @x: the x coordinate of rectangle
 * @y: the y coordinate of rectangle
 * @w: the width of rectangle
 * @h: the height of rectangle
 */
struct dpu_general_rect {
	__u16 x;
	__u16 y;
	__u16 w;
	__u16 h;
};

/**
 * struct dpu_pu_cfg - the config for partial update
 * @height: the height of partial update
 * @panel_y: the y coordinate of partial update on panel
 * @crop_y: the y coordinate of post crop
 * @crop_en: enable crop or not
 * @value: the value of dpu_pu_cfg
 */
struct dpu_pu_cfg {
	union {
		struct {
			__u16 height;
			__u16 panel_y;
			__u16 crop_y;
			__u16 crop_en;
		};
		__u64 value;
	};
};

/**
 * struct dpu_solid_layer_cfg - the config for one solid layer
 * @zpos: the zorder of solid layer
 * @blend_mode: the blend mode of solid layer, available values:
 *              SOLID_BLEND_MODE_PREMULTI
 *              SOLID_BLEND_MODE_COVERAGE
 *              SOLID_BLEND_MODE_NONE
 * @solid_mode: solid_mode to represent，available values:
 *              SOLID_MODE_INSIDE
 *              SOLID_MODE_OUTSIDE
 * @plane_alpha: Opacity of the plane with 0 as completely transparent and 0xffff as completely opaque.
 * @color: dpu general color config structure for solid
 * @rect: the general rectangle structure for solid
 */
struct dpu_solid_layer_cfg {
	__u16 zpos;
	__u16 blend_mode;
	__u16 solid_mode;
	__u16 plane_alpha;
	struct dpu_general_color color;
	struct dpu_general_rect rect;
	__u32 layer_side;
	__u32 rsv;
};

/**
 * struct dpu_solid_layer - the all solid layer configs for one committing
 * @count: the total solid layer count
 * @cfg: the detailed solid layer config
 */
struct dpu_solid_layer {
	__u32 count;
	__u32 reserve;
	struct dpu_solid_layer_cfg cfg[MAX_DPU_SOLID_LAYER_COUNT];
};

/**
 * struct dpu_plane_roi - the all roi configs for one layer
 * @count: the total roi rect count
 * @roi: the detailed roi config
 */
struct dpu_plane_roi {
	__u32 count;
	__u32 reserve;
	struct dpu_general_rect roi[MAX_ROI_COUNT];
};

struct dpu_source_split_param {
	__u8 rch_id_bind;
	__u8 prepq_crop_en;
	__u8 bind_extend_mode;
	__u8 rsv;
	__u32 split_overlap;
	struct dpu_general_rect left_split_src;
	struct dpu_general_rect right_split_src;
};

/**
 * struct dpu_sram_param - the sram param of dpu rdma
 * @total_sram_size: rdma path used total sram size
 * @left_sram_size: rdma path left/signal planar image used sram size
 * @right_sram_size: rdma path right planar image used sram size
 * @sram_base_addr: rdma path used sram base addr
 * @sram_mem_map: rdma path sram sw flag
 */
struct dpu_sram_param {
	__u16 total_sram_size;
	__u16 left_sram_size;
	__u16 right_sram_size;
	__u16 sram_base_addr;
	__u16 sram_mem_map;
};

struct dpu_sram_info {
	__u32 count;
	__u32 reserve;
	struct dpu_sram_param param[SIDE_NUM];
};

/* dpu drm events */
enum dpu_drm_event_type {
	DRM_PRIVATE_EVENT_TYPE_MIN = 0xE0000000,
	DRM_PRIVATE_EVENT_POST_HISTOGRAM,
	DRM_PRIVATE_EVENT_VCHN0_HISTOGRAM,
	DRM_PRIVATE_EVENT_VCHN1_HISTOGRAM,
	DRM_PRIVATE_EVENT_VCHN2_HISTOGRAM,
	DRM_PRIVATE_EVENT_VCHN3_HISTOGRAM,
	DRM_PRIVATE_EVENT_VSYNC,
	DRM_PRIVATE_EVENT_IDLE,
	DRM_PRIVATE_EVENT_TUI,
	DRM_PRIVATE_EVENT_FORCE_REFRESH,
	DRM_PRIVATE_EVENT_PANEL_DEAD,
	DRM_PRIVATE_EVENT_PRE_LTM,
	DRM_PRIVATE_EVENT_POST_LPUS,
	DRM_PRIVATE_EVENT_POST_LPUS_V1,
	DRM_PRIVATE_EVENT_POST_LM_HISTOGRAM,
	DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM,
	DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM_V1,
	DRM_PRIVATE_EVENT_DSCW,
	DRM_PRIVATE_EVENT_POST_INSPECT,
	DRM_PRIVATE_EVENT_LOW_TEMP,
	DRM_PRIVATE_EVENT_DEBURNIN_TIMEOUT,
	DRM_PRIVATE_EVENT_TYPE_MAX,
};

/**
 * struct dpu_drm_event_req - event request
 * @object_id: drm object that event belongs to, eg: CRTC, CONNECTOR
 * @object_type: drm object type
 * @event_type: which event is to be enabled or disabled
 */
struct dpu_drm_event_req {
	__u32 object_id;
	__u32 object_type;
	enum dpu_drm_event_type event_type;
};

/**
 * struct dpu_drm_event_res - event result
 * @base: base of the event result
 *        base.type indicates event in dpu_drm_event_type
 *        base.length = sizeof(dpu_drm_event_res) + payload.length
 *
 * @data: payload of event result
 */
struct dpu_drm_event_res {
	struct drm_event base;
	__u8 data[];
};

/**
 * struct dpu_prepq_writeback - the specially configured values of prepq wb position
 * @prepq_id: prepq id
 * @prepq_dst_width: prepq dst width, be used to configure wb input width
 * @prepq_dst_height: prepq dst height, be used to configure wb input height
 */
struct dpu_prepq_writeback {
	__u8 prepq_id;
	__u16 prepq_dst_width;
	__u16 prepq_dst_height;
};

struct dpu_connector_timestamp {
	__s64 timestamp;
	__s32 connector_id;
};

enum idle_type {
	CMD_IDLE = 0,
	VIDEO_GPU_IDLE,
	VIDEO_DSC_IDLE,
};

union idle_res_info {
	struct {
		unsigned int idle_type : 2;
		unsigned int need_dvfs : 1;
		unsigned int need_gpu_comp : 1;
		unsigned int rsv : 28;
	} bits;
	unsigned int value;
};

/* dpu dscw type */
enum dpu_dscw_type {
	DPU_DSCW_TYPE_NONE,
	DPU_DSCW_TYPE_DSC,
	DPU_DSCW_TYPE_DEBURNIN,
};

/* dpu dscw deburnin format type */
enum dpu_dscw_dd_format {
	DPU_DSCW_DD_FMT_NONE = -1,
	DPU_DSCW_DD_FMT_ABGR2101010,
	DPU_DSCW_DD_FMT_BGR888,
	DPU_DSCW_DD_FMT_YUV422_10BIT,
	DPU_DSCW_DD_FMT_YUV422_8BIT,
};

/**
 * struct dpu_dscw_prop_cfg - the dpu dscw blob property configure message
 * @sel: dscw type select
 * @stride: actual size in bytes of one line in the buffer
 * @hsize: write-back width in bytes
 * @vszie: write-back height in lines
 * @base_addr_offset: write-back buffer base address offset
 * @sharefd: write-back buffer sharefd
 * @dd_format: deburnin format
 * @dd_slice_id: deburnin slice id, begin from 0
 * @dd_crop_left: deburnin crop left
 * @dd_crop_right: deburnin crop right
 * @dd_crop_top: deburnin crop top
 * @dd_crop_bottom: deburnin crop bottom
 */
struct dpu_dscw_prop_cfg {
	enum dpu_dscw_type sel;
	__u16 stride;
	__u16 hsize;
	__u16 vsize;
	__u64 base_addr_offset;
	__s64 sharefd;

	enum dpu_dscw_dd_format  dd_format;
	__u8  dd_slice_id;
	__u16 dd_crop_left;
	__u16 dd_crop_right;
	__u16 dd_crop_top;
	__u16 dd_crop_bottom;
};

/* dpu dscr hw type */
enum dpu_dscr_hw_type {
	DPU_DSCR_HW_TYPE_DEMURA,
	DPU_DSCR_HW_TYPE_DD,
	DPU_DSCR_HW_TYPE_MAX,
};

/* dpu dscr type */
enum dpu_dscr_type {
	DPU_DSCR_TYPE_NONE,
	DPU_DSCR_TYPE_DSC,
	DPU_DSCR_TYPE_DEBURNIN,
	DPU_DSCR_TYPE_DEMURA,
};

/**
 * struct dpu_dscr_prop_cfg - the dpu dscr blob property configure message
 * @sel: dscr type select
 * @stride: actual size in bytes of one line in the buffer
 * @width: write-back width in bytes
 * @height: write-back height in lines
 * @base_addr_offset: write-back buffer base address offset
 * @sharefd: write-back buffer sharefd
 */
struct dpu_dscr_prop_cfg {
	enum dpu_dscr_type sel;
	__u16 stride;
	__u16 width;
	__u16 height;
	__u64 base_addr_offset;
	__s64 sharefd;
};

struct dpu_fence_create_req {
	__u32 crtc_id;
	__u64 frame_no;
	__u64 release_fence_fd_addr;
	__u64 present_fence_fd_addr;
};

struct dpu_fence_signal_req {
	__u32 crtc_id;
	__u64 frame_no;
	int release_fence_fd;
	int present_fence_fd;
};

/* the hardware block type which supported by resource manager */
enum dpu_blk_type {
	BLK_NONE = 0x0,
	BLK_DPU_TOP,
	BLK_CTL_TOP,
	BLK_SCENE_CTL,
	BLK_DFX,
	BLK_RCH_TOP,
	BLK_RCH,
	BLK_PREPIPE_TOP,
	BLK_TM,
	BLK_PRE_SCALER,
	BLK_PRE_HIST,
	BLK_PRE_3DLUT,
	BLK_PRE_SCALER_1D,
	BLK_PRE_LTM,
	BLK_PRE_CMLITE,
	BLK_PRE_DE,
	BLK_PRE_HWBLUR,
	BLK_MIXER,
	BLK_POST_PIPE_TOP,
	BLK_POST_PQ_TOP,
	BLK_POST_PRE_PROC,
	BLK_ACAD,
	BLK_POST_3DLUT,
	BLK_POST_GAMMA,
	BLK_POST_HIST,
	BLK_POST_SCALER,
	BLK_POST_GCE,
	BLK_POST_LM,
	BLK_POST_CM,
	BLK_POST_LPUS,
	BLK_POST_COLOR_MATRIX,
	BLK_POST_DE,
	BLK_POST_SPR,
	BLK_POST_DEMURA,
	BLK_POST_DEMURA_DCMP,
	BLK_POST_DEBURIN,
	BLK_POST_DEBURIN_DCMP,
	BLK_DSC,
	BLK_DSC_WDMA,
	BLK_DSC_RDMA,
	BLK_DSC_RDMA_TOP,
	BLK_WB_TOP,
	BLK_WB,
	BLK_OUTCTRL_PRE_CMPS,
	BLK_OUTCTRL_PRE_CMPS_SPECIAL,
	BLK_WB_SCALER,
	BLK_DPU_INTR,
	BLK_DPU_GLB,
	BLK_LPCTRL,
	BLK_MAX
};

struct dpu_hw_blk_info {
	enum dpu_blk_type type;
	int id;
	int regOffset;
	int regNum;
};

struct dpu_hw_desc {
	__u32 hw_blk_num;
	__u32 copy_count;
	__u64 user_ptr;
};

struct dpu_writeback_reserve_info {
	union {
		__u64 value;
		struct {
			__u32 wb_id;
			__u16 is_policy_offline;
			__u16 is_hwblur_offline;
		};
	};
};

struct dpu_writeback_info {
	union {
		__u64 value;
		struct {
			__u16 position;
			__u16 prepq_id;
			__u16 protected_en;
			__u16 rsv;
		};
	};
};

/**
 * Define extended power modes supported by the DPU connectors.
 */
enum dpu_power_mode {
	DPU_POWER_MODE_ON = 0x00,
	DPU_POWER_MODE_DOZE,
	DPU_POWER_MODE_DOZE_SUSPEND,
	DPU_POWER_MODE_OFF,
};

/**
 * Define xring display drm driver ioctrl
 */
#define DRM_DPU_REGISTER_EVENT         0x00
#define DRM_DPU_UNREGISTER_EVENT       0x01
#define DRM_DPU_BANDWIDTH              0x02
#define DRM_DPU_CLK_LEVEL              0x03
#define DRM_DPU_HW_BLK_NUM             0x05
#define DRM_DPU_HW_BLK_INFO            0x06
#define DRM_DPU_FENCE_CREATE           0x07
#define DRM_DPU_FENCE_SIGNAL           0x08
#define DRM_DPU_RESET_CTRL             0x09

#define DRM_IOCTL_DPU_FENCE_CREATE     DRM_IOW((DRM_COMMAND_BASE + DRM_DPU_FENCE_CREATE), struct dpu_fence_create_req)
#define DRM_IOCTL_DPU_FENCE_SIGNAL     DRM_IOW((DRM_COMMAND_BASE + DRM_DPU_FENCE_SIGNAL), struct dpu_fence_signal_req)

#define DRM_IOCTL_DPU_REGISTER_EVENT   DRM_IOW((DRM_COMMAND_BASE + DRM_DPU_REGISTER_EVENT), struct dpu_drm_event_req)
#define DRM_IOCTL_DPU_UNREGISTER_EVENT DRM_IOW((DRM_COMMAND_BASE + DRM_DPU_UNREGISTER_EVENT), struct dpu_drm_event_req)

#define DRM_IOCTL_DPU_BANDWIDTH        DRM_IOW((DRM_COMMAND_BASE + DRM_DPU_BANDWIDTH), int)
#define DRM_IOCTL_DPU_CLK_LEVEL        DRM_IOW((DRM_COMMAND_BASE + DRM_DPU_CLK_LEVEL), int)

#define DRM_IOCTL_DPU_HW_BLK_NUM       DRM_IOWR((DRM_COMMAND_BASE + DRM_DPU_HW_BLK_NUM), int)
#define DRM_IOCTL_DPU_HW_BLK_INFO      DRM_IOWR((DRM_COMMAND_BASE + DRM_DPU_HW_BLK_INFO), struct dpu_hw_desc)

#define DRM_IOCTL_DPU_RESET_CTRL        DRM_IOW((DRM_COMMAND_BASE + DRM_DPU_RESET_CTRL), int)

/**
 * struct dpu_plane_ext_state - packed plane-scope scalar props
 *
 * Userspace (HWC) fills this struct once per frame and sets the plane
 * property "plane_ext_state" with a u64 user-space pointer. The kernel
 * copies the struct in via copy_from_user and fans the fields out to
 * the corresponding dpu_plane_state members. All commit-path code keeps
 * reading the original dpu_plane_state fields, so this change is
 * transparent to the downstream commit logic.
 *
 * This bundles the scalar props that were previously set individually:
 *   rch_id, axi_id, layer_side, extender_mode,
 *   wfd_sink_slice_num, rch_protected_buffer,
 *   plane_stripe_count.
 *
 * Layout note: fields are ordered by natural alignment (u32 first,
 * then u16, then u8 with explicit rsv) so that sizeof() matches on
 * both 32-bit and 64-bit userspace / kernel builds without implicit
 * compiler padding. rsv fields must be zeroed by userspace.
 *
 * @layer_side: left/right/both side for source-split panels
 * @extender_mode: rdma extender layer mode
 * @wfd_sink_slice_num: WFD sink slice count (0..MAX_WFD_SLICE_CNT)
 * @slice_cnt: reserved scalar placeholder (drives dpu_plane_state::slice_cnt)
 * @plane_stripe_count: WB stripe block count this frame; 0 means no stripe
 * @is_source_split_layer: 1 if layer uses source split
 * @is_protected_buffer: 1 if buffer is DRM-protected
 */
struct dpu_plane_ext_state {
	__u32 layer_side;
	__u32 extender_mode;

	__u16 wfd_sink_slice_num;
	__u16 slice_cnt;
	__u16 plane_stripe_count;

	__u8  is_source_split_layer;
	__u8  is_protected_buffer;
};


/**
 * struct dpu_plane_prepq_ext_state - packed prepq EN props
 *
 * 14 bool-type EN props are carried as dedicated __u8 fields (no bitmap,
 * so no bit-index coupling across HWC / KMD). The single non-bool EN
 * prop (hist_read_mode) is a __u32 value. Blob props stay independent
 * because they are variable-size payloads only sent when the IP is on.
 *
 * Layout note: fields ordered __u32 -> __u8 x 14 (explicit pad) -> __u32 rsv
 * so sizeof() matches on 32-bit and 64-bit builds without implicit padding.
 *
 * @hist_read_mode: PLANE_COLOR_HIST_READ_MODE value
 * @scaler_en ... @crc_check_en: per-IP enable flags (0 / 1)
 * @rsv_en: padding for natural alignment, must be 0
 * @rsv: reserved for future extension, must be 0
 */
struct dpu_plane_prepq_ext_state {
	__u32 hist_read_mode;

	__u8  scaler_en;
	__u8  scaler_1d_8x8_en;
	__u8  r2y_en;
	__u8  y2r_en;
	__u8  prealpha_en;
	__u8  non_prealpha_en;
	__u8  tm_en;
	__u8  lut3d_en;
	__u8  dither_lite_en;
	__u8  cm_lite_en;
	__u8  ltm_en;
	__u8  de_en;
	__u8  blur_en;
	__u8  crc_check_en;
	__u8  rsv_en[2];

	__u32 rsv[7];
};

/**
 * struct dpu_crtc_ext_state - packed crtc-scope scalar props
 *
 * Bundles 8 scalar props that were previously set independently:
 * bg_color / lm_width / lm_height / mixer_type / pu_cfg / keep_power_on /
 * wb_rv_info / expected_present_time.
 *
 * @bg_color: crtc background color, A[30:37]R[20:29]G[10:19]B[0:9]
 * @pu_cfg: partial update config value (see struct dpu_pu_cfg union)
 * @wb_rv_info: writeback reserve info value (see struct dpu_writeback_reserve_info union)
 * @expected_present_time: expected present time in ns, 64-bit
 * @mixer_type: enum dpu_crtc_type cast to u32
 * @keep_power_on: keep crtc power on across frames when non-zero
 * @lm_width: layer mixer output width
 * @lm_height: layer mixer output height
 * @rsv0: padding for natural alignment, must be 0
 * @rsv1: reserved for future extension, must be 0
 */
struct dpu_crtc_ext_state {
	__u64 bg_color;
	__u64 pu_cfg;
	__u64 wb_rv_info;
	__u64 expected_present_time;

	__u32 mixer_type;
	__u32 keep_power_on;

	__u16 lm_width;
	__u16 lm_height;
	__u32 rsv0;

	__u32 rsv1[6];
};


/**
 * enum dpu_uapi_mixer_type - crtc mixer type, matches KMD enum dpu_crtc_type
 *
 * Shared by HWC and KMD via dpu_crtc_ext_state::mixer_type.
 * Values are intentionally kept equal to the KMD-internal dpu_crtc_type so
 * that a direct cast is safe on both sides.
 */
enum dpu_uapi_mixer_type {
	DPU_MIXER_NONE      = 0,
	DPU_MIXER_PRIMARY   = 1,
	DPU_MIXER_SECONDARY = 2,
	DPU_MIXER_THIRD     = 3,
	DPU_MIXER_FOURTH    = 4,
	DPU_MIXER_FIFTH     = 5,
	DPU_MIXER_SIXTH     = 6,
	DPU_MIXER_MAX,
};

/**
 * enum dpu_uapi_extender_mode - RCH extender (split/extend) mode
 *
 * Shared by HWC and KMD via dpu_plane_ext_state::extender_mode.
 * Matches KMD-internal EXTENDER_MODE_* and HWC RdmaReuseType.
 */
enum dpu_uapi_extender_mode {
	DPU_EXTENDER_NONE  = 0,
	DPU_EXTENDER_V     = 1,
	DPU_EXTENDER_LEFT  = 2,
	DPU_EXTENDER_RIGHT = 3,
	DPU_EXTENDER_MAX,
};

/**
 * enum dpu_uapi_layer_side - source-split layer side
 *
 * Shared by HWC and KMD via dpu_plane_ext_state::layer_side.
 * Matches KMD-internal layer_side_type and HWC LayerSide.
 */
enum dpu_uapi_layer_side {
	DPU_LAYER_SIDE_LEFT  = 0,
	DPU_LAYER_SIDE_RIGHT = 1,
	DPU_LAYER_SIDE_BOTH  = 2,
	DPU_LAYER_SIDE_MAX,
};

/**
 * enum dpu_uapi_axi_id - AXI port selection for RCH
 *
 * Shared by HWC and KMD via dpu_plane_ext_state::axi_id.
 * Matches KMD RDMA_AXI_* and HWC AxiId.
 */
enum dpu_uapi_axi_id {
	DPU_AXI_0       = 0,
	DPU_AXI_1       = 1,
	DPU_AXI_2       = 2,
	DPU_AXI_3       = 3,
	DPU_AXI_4       = 4,
	DPU_AXI_DEFAULT = 5,
	DPU_AXI_MAX,
};

#endif /* __XRING_DPU_DRM_H__ */
