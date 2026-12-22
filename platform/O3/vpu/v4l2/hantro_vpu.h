/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */

#ifndef _UAPI__LINUX_IMX_VPU_H
#define _UAPI__LINUX_IMX_VPU_H

#include <linux/videodev2.h>
#include <linux/v4l2-controls.h>

#define MAX_VIDEODEV_NO	16
#define INSTID_BITS		10
#define BUFID_BITS		6
#define MAX_INSTNUM		(1<<INSTID_BITS)
#define MAX_BUFNUM		(1<<BUFID_BITS)

#define VSI_V4L2_CID_NORMAL_BASE			(V4L2_CID_USER_BASE + 0x1080)
#define V4L2_CID_NON_FRAME			(VSI_V4L2_CID_NORMAL_BASE + 0)
#define V4L2_CID_DIS_REORDER		(VSI_V4L2_CID_NORMAL_BASE + 1)
#define V4L2_CID_ROI_COUNT			(VSI_V4L2_CID_NORMAL_BASE + 2)
#define V4L2_CID_ROI				(VSI_V4L2_CID_NORMAL_BASE + 3)
#define V4L2_CID_IPCM_COUNT			(VSI_V4L2_CID_NORMAL_BASE + 4)
#define V4L2_CID_IPCM				(VSI_V4L2_CID_NORMAL_BASE + 5)
#define V4L2_CID_HDR10META			(VSI_V4L2_CID_NORMAL_BASE + 6)
#define V4L2_CID_SECUREMODE			(VSI_V4L2_CID_NORMAL_BASE + 7)
#define V4L2_CID_COMPRESSOR_CAPS	(VSI_V4L2_CID_NORMAL_BASE + 8)
#define V4L2_CID_COMPRESSOR_MODE	(VSI_V4L2_CID_NORMAL_BASE + 9)
#define V4L2_CID_DIVX_VERSION		(VSI_V4L2_CID_NORMAL_BASE + 10)
#define V4L2_CID_ADDR_OFFSET		(VSI_V4L2_CID_NORMAL_BASE + 11)
#define V4L2_CID_ENC_SCALE_INFO	(VSI_V4L2_CID_NORMAL_BASE + 12)
#define V4L2_CID_EXT_SLICE_ENCODE	(VSI_V4L2_CID_NORMAL_BASE + 13)

#define V4L2_MPEG_VIDEO_BITRATE_MODE_CVBR		3
#define V4L2_MPEG_VIDEO_BITRATE_MODE_ABR		4
#define V4L2_MPEG_VIDEO_BITRATE_MODE_CRF		5

#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_1_0
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_1_0			0
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_1_1
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_1_1			1
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_2_0
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_2_0			2
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_2_1
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_2_1			3
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_3_0
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_3_0			4
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_3_1
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_3_1			5
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_4_0
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_4_0			6
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_4_1
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_4_1			7
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_5_0
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_5_0			8
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_5_1
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_5_1			9
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_5_2
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_5_2			10
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_6_0
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_6_0			11
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_6_1
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_6_1			12
#endif
#ifndef V4L2_MPEG_VIDEO_VP9_LEVEL_6_2
#define  V4L2_MPEG_VIDEO_VP9_LEVEL_6_2			13
#endif

#ifndef V4L2_MPEG_VIDEO_H264_LEVEL_5_2
#define V4L2_MPEG_VIDEO_H264_LEVEL_5_2	16
#endif
#ifndef V4L2_MPEG_VIDEO_H264_LEVEL_6_0
#define V4L2_MPEG_VIDEO_H264_LEVEL_6_0	17
#endif
#ifndef V4L2_MPEG_VIDEO_H264_LEVEL_6_1
#define V4L2_MPEG_VIDEO_H264_LEVEL_6_1	18
#endif
#ifndef V4L2_MPEG_VIDEO_H264_LEVEL_6_2
#define V4L2_MPEG_VIDEO_H264_LEVEL_6_2	19
#endif

#define VSI_V4L2_CID_MISSING_BASE			(V4L2_CID_USER_BASE + 0x1000)
#ifndef V4L2_CID_MPEG_VIDEO_VP9_LEVEL
#define V4L2_CID_MPEG_VIDEO_VP9_LEVEL			(VSI_V4L2_CID_MISSING_BASE + 11)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_CONSTANT_QUALITY
#define V4L2_CID_MPEG_VIDEO_CONSTANT_QUALITY		(VSI_V4L2_CID_MISSING_BASE + 12)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_FRAME_SKIP_MODE
#define V4L2_CID_MPEG_VIDEO_FRAME_SKIP_MODE		(VSI_V4L2_CID_MISSING_BASE + 13)
#endif

#ifndef V4L2_CID_MPEG_VIDEO_H264_B_FRAME_MAX_QP
#define V4L2_CID_MPEG_VIDEO_H264_B_FRAME_MAX_QP	(VSI_V4L2_CID_MISSING_BASE + 14)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_HEVC_I_FRAME_MIN_QP
#define V4L2_CID_MPEG_VIDEO_HEVC_I_FRAME_MIN_QP        (VSI_V4L2_CID_MISSING_BASE + 15)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_HEVC_I_FRAME_MAX_QP
#define V4L2_CID_MPEG_VIDEO_HEVC_I_FRAME_MAX_QP        (VSI_V4L2_CID_MISSING_BASE + 16)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_HEVC_P_FRAME_MIN_QP
#define V4L2_CID_MPEG_VIDEO_HEVC_P_FRAME_MIN_QP        (VSI_V4L2_CID_MISSING_BASE + 17)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_HEVC_P_FRAME_MAX_QP
#define V4L2_CID_MPEG_VIDEO_HEVC_P_FRAME_MAX_QP        (VSI_V4L2_CID_MISSING_BASE + 18)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_HEVC_B_FRAME_MIN_QP
#define V4L2_CID_MPEG_VIDEO_HEVC_B_FRAME_MIN_QP        (VSI_V4L2_CID_MISSING_BASE + 19)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_HEVC_B_FRAME_MAX_QP
#define V4L2_CID_MPEG_VIDEO_HEVC_B_FRAME_MAX_QP        (VSI_V4L2_CID_MISSING_BASE + 20)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_AU_DELIMITER
#define V4L2_CID_MPEG_VIDEO_AU_DELIMITER				(VSI_V4L2_CID_MISSING_BASE + 21)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_H264_B_FRAME_MIN_QP
#define V4L2_CID_MPEG_VIDEO_H264_B_FRAME_MIN_QP	(VSI_V4L2_CID_MISSING_BASE + 22)
#endif

#ifndef V4L2_CID_MPEG_VIDEO_INTRA_REFRESH_PERIOD
#define V4L2_CID_MPEG_VIDEO_INTRA_REFRESH_PERIOD	(VSI_V4L2_CID_MISSING_BASE + 23)
#endif

#ifndef V4L2_CID_MPEG_VIDEO_AV1_PROFILE
#define V4L2_CID_MPEG_VIDEO_AV1_PROFILE (VSI_V4L2_CID_MISSING_BASE + 24)
#endif
#ifndef V4L2_CID_MPEG_VIDEO_AV1_LEVEL
#define V4L2_CID_MPEG_VIDEO_AV1_LEVEL (VSI_V4L2_CID_MISSING_BASE + 25)
#endif

#ifndef V4L2_MPEG_VIDEO_AV1_PROFILE_MAIN
#define V4L2_MPEG_VIDEO_AV1_PROFILE_MAIN                   0
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_PROFILE_HIGH
#define V4L2_MPEG_VIDEO_AV1_PROFILE_HIGH                   1
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_PROFILE_PROFESSIONAL
#define V4L2_MPEG_VIDEO_AV1_PROFILE_PROFESSIONAL           2
#endif

#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_2_0
#define V4L2_MPEG_VIDEO_AV1_LEVEL_2_0                      0
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_2_1
#define V4L2_MPEG_VIDEO_AV1_LEVEL_2_1                      1
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_2_2
#define V4L2_MPEG_VIDEO_AV1_LEVEL_2_2                      2
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_2_3
#define V4L2_MPEG_VIDEO_AV1_LEVEL_2_3                      3
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_3_0
#define V4L2_MPEG_VIDEO_AV1_LEVEL_3_0                      4
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_3_1
#define V4L2_MPEG_VIDEO_AV1_LEVEL_3_1                      5
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_3_2
#define V4L2_MPEG_VIDEO_AV1_LEVEL_3_2                      6
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_3_3
#define V4L2_MPEG_VIDEO_AV1_LEVEL_3_3                      7
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_4_0
#define V4L2_MPEG_VIDEO_AV1_LEVEL_4_0                      8
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_4_1
#define V4L2_MPEG_VIDEO_AV1_LEVEL_4_1                      9
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_4_2
#define V4L2_MPEG_VIDEO_AV1_LEVEL_4_2                      10
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_4_3
#define V4L2_MPEG_VIDEO_AV1_LEVEL_4_3                      11
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_5_0
#define V4L2_MPEG_VIDEO_AV1_LEVEL_5_0                      12
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_5_1
#define V4L2_MPEG_VIDEO_AV1_LEVEL_5_1                      13
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_5_2
#define V4L2_MPEG_VIDEO_AV1_LEVEL_5_2                      14
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_5_3
#define V4L2_MPEG_VIDEO_AV1_LEVEL_5_3                      15
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_6_0
#define V4L2_MPEG_VIDEO_AV1_LEVEL_6_0                      16
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_6_1
#define V4L2_MPEG_VIDEO_AV1_LEVEL_6_1                      17
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_6_2
#define V4L2_MPEG_VIDEO_AV1_LEVEL_6_2                      18
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_6_3
#define V4L2_MPEG_VIDEO_AV1_LEVEL_6_3                      19
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_7_0
#define V4L2_MPEG_VIDEO_AV1_LEVEL_7_0                      20
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_7_1
#define V4L2_MPEG_VIDEO_AV1_LEVEL_7_1                      21
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_7_2
#define V4L2_MPEG_VIDEO_AV1_LEVEL_7_2                      22
#endif
#ifndef V4L2_MPEG_VIDEO_AV1_LEVEL_7_3
#define V4L2_MPEG_VIDEO_AV1_LEVEL_7_3                      23
#endif

#define V4L2_COLORSPACE_GENERIC_FILM  (V4L2_COLORSPACE_DCI_P3 + 1)
#define V4L2_COLORSPACE_ST428			(V4L2_COLORSPACE_DCI_P3 + 2)

#define V4L2_XFER_FUNC_LINEAR			(V4L2_XFER_FUNC_SMPTE2084 + 1)
#define V4L2_XFER_FUNC_GAMMA22		(V4L2_XFER_FUNC_SMPTE2084 + 2)
#define V4L2_XFER_FUNC_GAMMA28		(V4L2_XFER_FUNC_SMPTE2084 + 3)
#define V4L2_XFER_FUNC_HLG				(V4L2_XFER_FUNC_SMPTE2084 + 4)
#define V4L2_XFER_FUNC_XVYCC			(V4L2_XFER_FUNC_SMPTE2084 + 5)
#define V4L2_XFER_FUNC_BT1361			(V4L2_XFER_FUNC_SMPTE2084 + 6)
#define V4L2_XFER_FUNC_ST428			(V4L2_XFER_FUNC_SMPTE2084 + 7)

#define V4L2_YCBCR_ENC_BT470_6M		(V4L2_YCBCR_ENC_SMPTE240M + 1)

#define V4L2_MAX_GRID_NUM      (4096)
#define V4L2_MAX_ROI_REGIONS		(8)
struct v4l2_enc_roi_param {
	struct v4l2_rect rect;
	__u32 enable;
	__u32 qp_mode;
	__s32 qp;
	__u32 reserved[2];
};

struct v4l2_enc_roi_params {
	__u32 num_roi_regions;
	struct v4l2_enc_roi_param roi_params[V4L2_MAX_ROI_REGIONS];
	__u32 config_store;
	__u32 reserved[2];
};

#define V4L2_MAX_IPCM_REGIONS		8
struct v4l2_enc_ipcm_param {
	struct v4l2_rect rect;
	__u32 enable;
	__u32 reserved[2];
};

struct v4l2_enc_ipcm_params {
	__u32 num_ipcm_regions;
	struct v4l2_enc_ipcm_param ipcm_params[V4L2_MAX_IPCM_REGIONS];
	__u32 config_store;
	__u32 reserved[2];
};

struct v4l2_hdr10_meta {
	__u32 hasHdr10Meta;
	__u32 redPrimary[2];
	__u32 greenPrimary[2];
	__u32 bluePrimary[2];
	__u32 whitePoint[2];
	__u32 maxMasteringLuminance;
	__u32 minMasteringLuminance;
	__u32 maxContentLightLevel;
	__u32 maxFrameAverageLightLevel;
};

struct v4l2_enc_scaleinfo {
	__u32 scaleWidth;
	__u32 scaleHeight;
	__u32 scaleOutput;
	__u32 scaleOutputFormat;
};

#define MAX_PP_CHANNELS	6
#define MAX_OUTPUT_PLANE 3
#define MAX_ENC_BATCH_TIMESTAMP 16

enum v4l2_dec_pp_filter {
	VSI_LINEAR = 0,
	LANCZOS,
	NEAREST,
	BILINEAR,
	BICUBIC,
	SPLINE,
	BOX,
	FAST_LINEAR,
	FAST_BICUBIC,
	AREA,
};

enum v4l2_dec_tile_mode {
	TILE4x4 = 1,
	TILE8x8,
	TILE16x16,
	TILE32x8,
	TILE128x2,
};

enum v4l2_enc_ufbc_mode {
	VSI_UFBC_DISABLE = 0,
	VSI_AFBC = 1,
	VSI_DEC400 = 2,
	VSI_PVRIC = 3,
};

enum v4l2_afbc_comp_mode {

	AFBC_COMP_OFF = 1,

	AFBC_COMP_OFF_CR_FIRST = 2,

	AFBC_COMP_TILE16x16 = 3,

	AFBC_COMP_TILE32x8 = 4,
};

struct hist_cfg {

	__u32 luma_sum_enable;

	__u32 luma_sum_shift;

	__u32 global_enable;

	__u32 local_enable;

	__u32 hsv_enable;
};

struct scene_change_info {

	__u32 luma_sum;

	__u32 is_intra;

	__u32 intra_area;

	__u32 skip_hist_local;
};

struct PpUnitConfig {

	__u32 enabled;

	__u32 pix_fmt;

	__u32 compress_mode;

	__u32 afbc_tile_header;

	__u32 tile_mode;

	__u32 ystride;

	__u64 chroma_offset;
	struct {

		__u32 enabled;

		__u32 x;

		__u32 y;

		__u32 width;

		__u32 height;
	} crop;
	struct {

		__u32 enabled;

		__u32 x;

		__u32 y;

		__u32 width;

		__u32 height;
	} crop2;
	struct {

		__u32 enabled;

		__u32 scale_by_ratio;

		__u32 ratio_x;

		__u32 ratio_y;

		__u32 width;

		__u32 height;
	} scale;

	__u32 src_sel_mode;

	__u32 monochrome;

	enum v4l2_quantization quantization;

	__u32 rgb_stan;

	__u32 rgb_alpha;

	enum v4l2_dec_pp_filter pp_filter;

	__u32 x_filter_param;

	__u32 y_filter_param;

	__u32 antialias;

	__u32 pad_sel;

	__u32 pad_Y;

	__u32 pad_U;

	__u32 pad_V;

	__u32 lc_stripe;
	__u32 header_size;
	__u32 payload_size;

	struct hist_cfg hist;
};

struct v4l2_pp_channel_cfg {

	__u32 chn_id;

	struct PpUnitConfig cfg;
};

struct v4l2_pp_cfg {

	__u32 cfg_num;

	struct v4l2_pp_channel_cfg pp_cfg[MAX_PP_CHANNELS];
};

#define V4L2_DEC_CMD_IMX_BASE		(0x08000000)
#define V4L2_DEC_CMD_RESET			(V4L2_DEC_CMD_IMX_BASE + 1)

#define V4L2_EVENT_CODEC_ERROR		(V4L2_EVENT_PRIVATE_START + 1)

#define V4L2_EVENT_SKIP				(V4L2_EVENT_PRIVATE_START + 2)

#define V4L2_EVENT_CROPCHANGE		(V4L2_EVENT_PRIVATE_START + 3)

#define V4L2_EVENT_INVALID_OPTION	(V4L2_EVENT_PRIVATE_START + 4)

#define V4L2_EVENT_VP9_SOURCE_CHANGE	(V4L2_EVENT_PRIVATE_START + 5)

enum {
	UNKONW_WARNING = -1,
	ROIREGION_NOTALLOW,
	IPCMREGION_NOTALLOW,
	LEVEL_UPDATED,

	INTRAREGION_NOTALLOW,
	GOPSIZE_NOTALLOW,
};

struct v4l2_extra_info {
	__u32 offset[3];
	__u8 bit_depth;
	__u8 is_interlaced;
	__u8 fields_in_picture;
	__u8 top_field_first;
	__u8 height_align_factor;
	__u8 compressed;
	__u8 dec400_tile_mode[3];
};

struct v4l2_pic_consumed_info {
	__u32 inbufidx;
	__u64 timestamp;
};

enum hw_compressor_format {
	COMPRESSOR_NONE = 0,
	COMPRESSOR_DEC400 = 1,
};

enum dec400_mode {
	DEC400_MODE_STREAM_BYPASS = (0 << 8),
	DEC400_MODE_WORKING = (1 << 8),
};

#define META_VALID_MASK_HDR                      (1UL << 0)
#define META_VALID_MASK_SLICE_TEXT_INFO          (1UL << 1)
#define META_VALID_MASK_GRID_IDX                 (1UL << 2)

#define META_VALID_MASK_PPOUT_LAYOUT             (1UL << 3)
#define META_VALID_MASK_CROP                     (1UL << 4)
#define META_VALID_MASK_PP_BUF                   (1UL << 5)
#define META_VALID_MASK_BUF_LAYOUT_INFO          (1UL << 6)
#define META_VALID_MASK_DYN_AFBC_COMP            (1UL << 10)
#define META_VALID_MASK_BUF_INFO_CHANGE          (1UL << 13)
#define META_VALID_MASK_SCENE_CHANGE_INFO        (1UL << 15)
#define META_VALID_MASK_VP9_START                (1UL << 16)

#define META_VALID_MASK_FRAME_RATE               (1UL << 7)
#define META_VALID_MASK_LAST_BUF                 (1UL << 8)
#define META_VALID_MASK_SVCT_CFG                 (1UL << 9)
#define META_VALID_MASK_HEIF_GRID_LAYOUT         (1UL << 11)
#define META_VALID_MASK_NALU_INFO                (1UL << 12)
#define META_VALID_MASK_MEAN_QP                  (1UL << 14)

#define META_VALID_MASK_Y_HISTOGRAM              (1UL << 31)
#define META_VALID_MASK_BUF_BATCH_TIMESTAMP      (1UL << 30)
#define META_VALID_MASK_OPERATING_RATE           (1UL << 29)
#define META_VALID_MASK_THUMBNAIL                (1UL << 28)

#define META_DEC_VALID_MASK_PPCFG                (1UL << 0)
#define META_DEC_VALID_MASK_BATCH_CFG            (1UL << 1)
#define META_DEC_VALID_MASK_HEIF_CFG             (1UL << 2)
#define META_DEC_VALID_MASK_SVCT_CFG             (1UL << 3)
#define META_DEC_VALID_MASK_PP_BUF_INFO          (1UL << 4)
#define META_DEC_VALID_MASK_LEVEL_CFG            (1UL << 5)
#define META_DEC_VALID_MASK_RES_CFG              (1UL << 6)
#define META_DEC_VALID_MASK_BITSTREAM_FMT        (1UL << 7)
#define META_DEC_VALID_MASK_SLICE_CFG            (1UL << 8)
#define META_DEC_VALID_MASK_ERR_HANDLING         (1UL << 9)
#define META_DEC_VALID_MASK_IDR_CFG              (1UL << 10)

#define META_DEC_VALID_MASK_HEIF_ENABLE          (1UL << 31)
#define META_DEC_VALID_MASK_LOW_LATENCY_SLICE_DISABLE (1UL << 30)
#define META_DEC_VALID_MASK_VCMD_HIGH_PRIORITY    (1UL << 29)

#define META_ENC_VALID_MASK_EOS_CFG             (1UL << 0)
#define META_ENC_VALID_MASK_BATCH_CFG           (1UL << 1)
#define META_ENC_VALID_MASK_HEIF_CFG            (1UL << 2)
#define META_ENC_VALID_MASK_Q_TABLE             (1UL << 3)
#define META_ENC_VALID_MASK_UFBC_CFG            (1UL << 4)
#define META_ENC_VALID_MASK_RDO_CFG             (1UL << 5)
#define META_ENC_VALID_MASK_THUMBNAIL_CFG       (1UL << 6)
#define META_ENC_VALID_MASK_BIT_DEPTH           (1UL << 7)
#define META_ENC_VALID_MASK_CHROMA_FORMAT_IDC   (1UL << 8)
#define META_ENC_VALID_MASK_SLICE_IRQ           (1UL << 9)
#define META_ENC_VALID_MASK_PRIORITY            (1UL << 10)
#define META_ENC_VALID_MASK_FPS_ADJUST_CFG      (1UL << 11)
#define META_ENC_VALID_MASK_INTRA_ONLY          (1UL << 12)
#define META_ENC_VALID_MASK_POC_CFG             (1UL << 13)

#define META_ENC_VALID_MASK_HIGHRECORD          (1UL << 31)
#define META_ENC_VALID_MASK_FRAME_RATE          (1UL << 30)
#define META_ENC_VALID_MASK_LTR_CFG             (1UL << 28)
#define META_ENC_VALID_MASK_INPUTSURFACE        (1UL << 27)
#define META_ENC_VALID_MASK_BANKLOAN_ENABLE     (1UL << 26)
#define META_ENC_VALID_MASK_SCENEDETECTION_ENABLE (1UL << 25)
#define META_ENC_VALID_MASK_STRICT_RC_ENABLE    (1UL << 24)
#define META_ENC_VALID_MASK_EXTAPP_SCENEDETECTION (1UL << 23)
#define META_ENC_VALID_MASK_DOLBY               (1UL << 22)

enum v4l2_hdr_info_mask {
	META_HDR_VALID_MASK_VUI = (1 << 0),
	META_HDR_VALID_MASK_MASTER = (1 << 1),
	META_HDR_VALID_MASK_LIGHT = (1 << 2),
	META_HDR_VALID_MASK_T35 = (1 << 3),
};

#define V4L2_META_FMT_VSIENC		v4l2_fourcc('V', 'S', 'M', 'E')
#define V4L2_META_FMT_VSIDEC		v4l2_fourcc('V', 'S', 'M', 'D')
#define MAX_BLOCK_LEVEL 254
#define MAX_T35_PAYLOAD_NUM 64
#define MAX_T35_PAYLOAD_SIZE (9 * 1024)
#define MAX_NALU_NUM    (4100)

struct err_pic_info_params {

	__u32 err_pic_id[10];

	__u32 err_pic_cnt;
};

struct random_err_params {

	__u32 seed;

	__u8 truncate_stream;

	char truncate_stream_odds[24];

	__u8 swap_bits_in_stream;

	char swap_bit_odds[24];

	__u8 lose_packets;

	char packet_loss_odds[24];

	__u32 random_error_enabled;

	struct err_pic_info_params err_pic_info;
};

struct bezier_dict {

	__u32 tone_mapping_flag[3];

	__u32 knee_point_x[3];

	__u32 knee_point_y[3];

	__u32 num_bezier_curve_anchors[3];

	__u32 bezier_curve_anchors[3 * 15];

	__u32 color_saturation_mapping_flag[3];

	__u32 color_saturation_weight[3];
};

struct mastering_dict {

	__u32 mastering_display_actual_peak_luminance_flag;

	__u32 num_rows_mastering_display_actual_peak_luminance;

	__u32 num_cols_mastering_display_actual_peak_luminance;

	__u32 mastering_display_actual_peak_luminance[31 * 31];
};

struct dist_dict {

	__u32 maxscl[3 * 3];

	__u32 average_maxrgb[3];

	__u32 num_distribution_maxrgb_percentiles[3];

	__u32 distribution_maxrgb_percentages[3 * 15];

	__u32 distribution_maxrgb_percentiles[3 * 15];

	__u32 fraction_bright_pixels[3];
};

struct peak_lum {

	__u32 num_rows_targeted_system_display_actual_peak_luminance;

	__u32 num_cols_targeted_system_display_actual_peak_luminance;

	__u32 targeted_system_display_actual_peak_luminance[31 * 31];
};

struct proc_windows {

	__u32 window_upper_left_corner_x;

	__u32 window_upper_left_corner_y;

	__u32 window_lower_left_corner_x;

	__u32 window_lower_left_corner_y;

	__u32 center_of_elipse_x;

	__u32 center_of_elipse_y;

	__u32 rotation_angle;

	__u32 semimajor_axis_internal_elipse;

	__u32 semimajor_axis_external_elipse;

	__u32 semiminor_axis_external_elipse;

	__u32 overlap_process_option;
};

struct ext_block {

	__u32 ext_block_length;

	__u32 ext_block_level;

	__u32 min_PQ;

	__u32 max_PQ;

	__u32 avg_PQ;

	__u32 target_max_PQ;

	__u32 trim_slope;

	__u32 trim_offset;

	__u32 trim_power;

	__u32 trim_chroma_weight;

	__u32 trim_saturation_gain;

	__u32 ms_weight;

	__u32 active_area_left_offset;

	__u32 active_area_right_offset;

	__u32 active_area_top_offset;

	__u32 active_area_bottom_offset;
};

struct meta_data {

	__u32 num_ext_blocks;

	struct ext_block ext_dm_data_block[100];
};

struct t35_hdr10_plus {

	__u32 itu_t_t35_country_code;

	__u32 itu_t_t35_terminal_provider_code;

	__u32 itu_t_t35_terminal_provider_oriented_code;

	__u32 application_identifier;

	__u32 application_version;

	__u32 num_windows;

	struct proc_windows processing_windows[3];

	__u32 targeted_system_display_maximum_luminance;

	__u32 targeted_system_display_actual_peak_luminance_flag;

	struct peak_lum targeted_system_display_actual_peak_luminance;

	struct dist_dict distribution;

	struct mastering_dict mastering;

	struct bezier_dict bezier_curve;
};

struct t35_dolby_vision {

	__u32 itu_t_t35_country_code;

	__u32 itu_t_t35_terminal_provider_code;

	__u32 itu_t_t35_terminal_provider_oriented_code;

	__u32 application_identifier;

	__u32 application_version;

	__u32 data_type_code;

	__u32 metadata_refrensh_flag;

	struct meta_data metadata;
};

struct t35_hdr_info {

	__u8 type;
	union {

		struct t35_hdr10_plus hdr10_plus;

		struct t35_dolby_vision dolby;
	} data;
};

struct master_display_params {

	__u32 mastering_display_present_flag;

	__u16 display_primaries_x[3];

	__u16 display_primaries_y[3];

	__u16 white_point_x;

	__u16 white_point_y;

	__u32 max_display_mastering_luminance;

	__u32 min_display_mastering_luminance;
};

struct light_level_params {

	__u32 lightlevel_present_flag;

	__u16 max_content_light_level;

	__u16 max_pic_average_light_level;
};

struct vui_color_description {

	__u32 colour_description_present_flag;

	__u32 colour_primaries;

	__u32 transfer_characteristics;

	__u32 matrix_coefficients;
};

struct vui_params {
	struct vui_color_description vui_color_param;

	__u32 video_full_range_flag;
};

struct t35_params {

	__u8 type;

	__u32 num;
	union {

		struct t35_hdr_info info;

		struct {

			__u32 size;

			__u8 data[MAX_T35_PAYLOAD_SIZE];
		} pack;
	} payload[MAX_T35_PAYLOAD_NUM];
};

struct v4l2_hdr_payload_info {

	__u32 mask;

	struct t35_params *t35_param;

	struct vui_params vui_param;

	struct master_display_params *master_display_param;

	struct light_level_params *light_level_param;

	__u8 t35_country_code;
};

struct v4l2_hdr_info {

	__u32 offset;
};

struct v4l2_pp_chn_layout {

	__u32 ppu_chn;

	__u32 offset[MAX_OUTPUT_PLANE];

	__u32 stride[MAX_OUTPUT_PLANE];

	__u32 bytesused[MAX_OUTPUT_PLANE];

	__u32 width;

	__u32 height;

	enum v4l2_afbc_comp_mode afbc_mode;
};

struct v4l2_pp_layout {

	__u32 num;

	struct v4l2_pp_chn_layout info[MAX_PP_CHANNELS];
};

struct v4l2_pp_chn_buf {

	__u32 ppu_chn;

	__u32 size[MAX_OUTPUT_PLANE];

	__u64 bus_addr[MAX_OUTPUT_PLANE];
};

struct v4l2_pp_buf {

	__u32 num;

	struct v4l2_pp_chn_buf info[MAX_PP_CHANNELS];
};

struct v4l2_buf_layout_info {

	__u32 num;
	struct {

		__u32 ppu_chn;

		__u32 scale_width;

		__u32 scale_height;

		__u32 stride;

		__u64 chroma_offset;
	} info[MAX_PP_CHANNELS];
};

struct v4l2_dyn_afbc_comp {

	enum v4l2_afbc_comp_mode mode;
};

struct v4l2_pp_buf_info {

	__u32 num;
	struct {

		__u32 ppu_chn;

		__u8 num_planes;

		__u8 is_pp_buffer_recycle;

		__u32 size[MAX_OUTPUT_PLANE];
	} info[MAX_PP_CHANNELS];
};

struct v4l2_cropping {

	__u32 pic_width;

	__u32 pic_height;

	__u32 crop_left;

	__u32 crop_top;

	__u32 crop_width;

	__u32 crop_height;
};

#ifdef PP2_ENABLE
struct v4l2_statistics_info {
	__u32 luma_sum;
	__u32 sc_intra_area;
	__u32 is_idr_picture;
};
#endif

struct v4l2_dec_slice_text_info {

	__u32 slice_txt_cnt;

	struct {

		__u32 lines;

		__u64 text_base;

		__u32 buf_size;

		__u32 text[4];

		__u32 offset[4];
	} slice_params[4];
};

struct v4l2_enc_slice_text_info {

	__u32 slice_info_en;

	__u64 slice_info_base;

	__u32 buf_size;
};

struct v4l2_frame_rate {

	__u32 numerator;

	__u32 denominator;
};

struct v4l2_enc_svct_cfg {

	__u32 max_temporal_id;

	__u32 layer_count;
};

struct v4l2_enc_fps_adjust_cfg {

	__u8 send_sps;

	__u8 insert_idr;
};

struct v4l2_enc_slice_irq {

	__u8 enable;
};

struct v4l2_enc_eos_cfg {

	__u8 enable;
};

struct v4l2_enc_priority {

	__u32 value;
};

struct v4l2_enc_high_record_cfg {

	__u8 is_high_record_mode;
	__u32 frame_size;
};

struct v4l2_batch_timestamp {
	__u32 count;
	__u64 timestamp[MAX_ENC_BATCH_TIMESTAMP];
};

struct v4l2_enc_batch_cfg {

	__u32 mode;

	__u32 parallel_core_num;

	__u32 init_batch_count;

	__u32 batch_count;
};

struct v4l2_dec_svct_cfg {

	__s8 max_temporal_layer;
};

struct v4l2_dec_batch_cfg {

	__u32 init_batch_count;

	__u32 batch_enable;

	__u32 batch_size;
};

struct v4l2_enc_heif_cfg {

	__u32 input_mode;

	__u32 grid_width;

	__u32 grid_height;

	__u32 output_mode;

	__u64 grid_offset;

	__u32 prepend_size;

	__u32 header_offset;

	__u32 header_only_first_grid;
};

struct v4l2_enc_q_table {

	__u8 luma[64];

	__u8 chroma[64];
};

struct v4l2_enc_ufbc_cfg {

	enum v4l2_enc_ufbc_mode mode;

	__u8 yuv_trans;

	__u8 block_type;

	__u8 block_split;

	__u32 header_tile;

	__u32 payload_align;

	__u32 header_align;
};

struct v4l2_enc_rdo_cfg {

	__u8 rdo_level;

	__u8 dynamic_rdo_enable;

	__u8 dynamic_rdo_cu16_bias;

	__u8 dynamic_rdo_cu16_factor;

	__u8 dynamic_rdo_cu32_bias;

	__u8 dynamic_rdo_cu32_factor;

	__u8 rdoq_enable;

	__u8 rdoq_map_enable;
};

struct v4l2_enc_thumbnail_cfg {

	__u8 format;

	__u16 width;

	__u16 height;

	__u64 bus_addr;

	__u32 size;
};

struct v4l2_enc_bit_depth {

	__u8 luma;

	__u8 chroma;
};

struct v4l2_enc_chroma_format_idc {

	__u8 value;
};

struct v4l2_enc_poc_cfg {

	__u32 type;
};

struct v4l2_dec_heif_cfg {

	__u32 heif_img_type;

	__u32 has_grid;

	__u32 grid_rows;

	__u32 grid_columns;

	__u32 grid_width;

	__u32 grid_height;

    __u32 allow_right_grids_exceed;
};

struct v4l2_dec_heif_idx {

	__u32 grid_idx;
};

struct v4l2_dec_level_cfg {

	__u32 level;
};

struct v4l2_enc_yhistogram {
	int y_his[1024];
};

struct v4l2_enc_ltr_cfg {
	__u32 ltr_interval;
  __u32 ltr_offset;
	__u32 ltr_gap;
};

struct v4l2_dec_res_cfg {

	__u32 max_width;

	__u32 max_height;
};

struct v4l2_dec_bitstream_fmt {

	__u32 annexb;
};

struct v4l2_dec_slice_cfg {

	__u32 max_inbuf_num;
};

struct v4l2_dec_err_handling {

	__u32 error_handling;

	__u32 error_ratio;

	__u32 hw_conceal;

	struct random_err_params random_error;
};

struct v4l2_dec_idr_cfg {

	__u32 out_imd;
};

struct v4l2_vsi_stream_meta_info_dec {

	__u64 validmap;

	__u32 OUTPUT_num;

	__u32 CAPTURE_num;

	__u8  is_output_buffer_recycle;

	__u8  is_capture_buffer_recycle;

	struct v4l2_pp_cfg mutippcfg;

	struct v4l2_dec_batch_cfg batch_cfg;

	struct v4l2_dec_heif_cfg heif_cfg;

	struct v4l2_dec_svct_cfg svct_cfg;

	struct v4l2_pp_buf_info pp_buf_info;

	struct v4l2_dec_level_cfg level;

	struct v4l2_dec_res_cfg res_cfg;

	struct v4l2_dec_bitstream_fmt bitstream_fmt;

	struct v4l2_dec_slice_cfg slice_cfg;

	struct v4l2_dec_err_handling err_handling;

	struct v4l2_dec_idr_cfg idr_cfg;
};

struct v4l2_vsi_stream_meta_info_enc {

	__u64 validmap;

	__u32 OUTPUT_num;

	__u32 CAPTURE_num;

	__u8  is_output_buffer_recycle;

	__u8  is_capture_buffer_recycle;

    __u8  is_use_nal_len;

	struct v4l2_enc_batch_cfg batch_cfg;

	struct v4l2_enc_heif_cfg heif_cfg;

	struct v4l2_enc_q_table q_table;

	struct v4l2_enc_ufbc_cfg ufbc_cfg;

	struct v4l2_enc_rdo_cfg rdo_cfg;

	struct v4l2_enc_thumbnail_cfg thumbnail_cfg;

	struct v4l2_enc_bit_depth bit_depth;

	struct v4l2_enc_chroma_format_idc chroma_format_idc;

	struct v4l2_enc_slice_irq slice_irq;

	struct v4l2_enc_priority priority;

	struct v4l2_enc_fps_adjust_cfg fps_adjust_cfg;

	struct v4l2_enc_eos_cfg eos_cfg;

	struct v4l2_enc_poc_cfg poc_cfg;

	struct v4l2_enc_high_record_cfg hr_cfg;

	struct v4l2_enc_ltr_cfg ltr_cfg;
};

struct v4l2_vsi_dec_meta_info_OUTPUT {

	__u64 valid;

	struct v4l2_dec_slice_text_info slice_text;

	struct v4l2_dec_heif_idx grid_idx;

	struct v4l2_frame_rate operating_rate;
};

struct v4l2_vsi_dec_meta_info_CAPTURE {

	__u64 valid;

	union {
		struct v4l2_hdr_info hdr_info;
		struct v4l2_hdr_payload_info hdr_payload;
	};

	struct v4l2_pp_layout pp_layout;

	struct v4l2_cropping cropping;

	struct v4l2_pp_buf pp_buf;

	struct v4l2_buf_layout_info buf_layout;

	struct v4l2_dyn_afbc_comp dyn_afbc;

	struct scene_change_info sc_info;
};

struct XringEncThumbnailParam {
    __u32 width;
    __u32 height;
    __u32 size;
    __u32 stride;
    __u8* data;
};

struct v4l2_vsi_enc_meta_info_OUTPUT {

	__u64 valid;

	union {
		struct v4l2_hdr_info hdr_info;
		struct v4l2_hdr_payload_info hdr_payload;
	};

	struct v4l2_enc_slice_text_info slice_text;

	struct v4l2_frame_rate frame_rate;

	struct v4l2_enc_svct_cfg svct_cfg;

	struct v4l2_frame_rate operating_rate;

	struct v4l2_enc_yhistogram yhistogram;

	struct vui_params vui_color_aspect;

	struct v4l2_batch_timestamp batch_ts;

	struct XringEncThumbnailParam thumbnail_algo;
};

struct v4l2_heif_grid_info {

	__u64 offset;

	__u32 size;
};

struct v4l2_heif_grid_layout {

	__u32 num;

	__u32 header_nalu_num;

	struct v4l2_heif_grid_info *info;
};

struct v4l2_enc_nalu_info {

	__u32 num;

	__u32 capability;

	__u32 *size;
};

struct v4l2_enc_mean_qp {

	__u32 value;
};

struct v4l2_vsi_enc_meta_info_CAPTURE {

	__u64 valid;

	struct v4l2_enc_mean_qp mean_qp;

	struct v4l2_heif_grid_layout grid_layout;

	struct v4l2_enc_nalu_info nalu;
};

#define V4L2_PIX_FMT_Y010		v4l2_fourcc('Y', '0', '1', '0')

#define V4L2_PIX_FMT_BGR565		v4l2_fourcc('B', 'G', 'R', 'P')
#define V4L2_PIX_FMT_NV12X			v4l2_fourcc('N', 'V', 'X', '2')
#define V4L2_PIX_FMT_DTRC			v4l2_fourcc('D', 'T', 'R', 'C')
#define V4L2_PIX_FMT_P010			v4l2_fourcc('P', '0', '1', '0')
#define V4L2_PIX_FMT_TILEX			v4l2_fourcc('D', 'T', 'R', 'X')
#define V4L2_PIX_FMT_RFC			v4l2_fourcc('R', 'F', 'C', '0')
#define V4L2_PIX_FMT_RFCX			v4l2_fourcc('R', 'F', 'C', 'X')
#define V4L2_PIX_FMT_411SP			v4l2_fourcc('4', '1', 'S', 'P')
#define V4L2_PIX_FMT_P010M			v4l2_fourcc('P', 'M', '1', '0')
#ifndef	V4L2_PIX_FMT_NV12_4L4
#define V4L2_PIX_FMT_NV12_4L4		v4l2_fourcc('V', 'T', '1', '2')
#endif
#ifndef	V4L2_PIX_FMT_P010_4L4
#define V4L2_PIX_FMT_P010_4L4		v4l2_fourcc('T', '0', '1', '0')
#endif
#ifndef V4L2_PIX_FMT_RGBA1010102
#define V4L2_PIX_FMT_RGBA1010102 v4l2_fourcc('R', 'A', '3', '0')
#endif
#ifndef V4L2_PIX_FMT_ARGB2101010
#define V4L2_PIX_FMT_ARGB2101010 v4l2_fourcc('A', 'R', '3', '0')
#endif
#ifndef V4L2_PIX_FMT_ABGR2101010
#define V4L2_PIX_FMT_ABGR2101010 v4l2_fourcc('A', 'B', '3', '0')
#endif
#ifndef V4L2_PIX_FMT_BGRA1010102
#define V4L2_PIX_FMT_BGRA1010102 v4l2_fourcc('B', 'A', '3', '0')
#endif

#define V4L2_PIX_FMT_AV1			v4l2_fourcc('A', 'V', '1', '0')
#define V4L2_PIX_FMT_RV				v4l2_fourcc('R', 'V', '0', '0')
#define V4L2_PIX_FMT_AVS			v4l2_fourcc('A', 'V', 'S', '0')
#define V4L2_PIX_FMT_AVS2			v4l2_fourcc('A', 'V', 'S', '2')
#define V4L2_PIX_FMT_VP6			v4l2_fourcc('V', 'P', '6', '0')
#define V4L2_PIX_FMT_VP7			v4l2_fourcc('V', 'P', '7', '0')
#define V4L2_PIX_FMT_WEBP			v4l2_fourcc('W', 'E', 'B', 'P')
#define V4L2_PIX_FMT_DIVX			v4l2_fourcc('D', 'I', 'V', 'X')
#define V4L2_PIX_FMT_SORENSON		v4l2_fourcc('S', 'R', 'S', 'N')
#define V4L2_PIX_FMT_VVC			v4l2_fourcc('H', '2', '6', '6')

#endif
