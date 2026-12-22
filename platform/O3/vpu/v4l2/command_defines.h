/*
*
*    Copyright 2019 - 2020 VeriSilicon Inc. All Rights Reserved.
*
*
*
*
 */

#ifndef COMMAND_DEFINES_H
#define COMMAND_DEFINES_H

#include "object_heap.h"
#include "v4l2_base_type.h"
#include "hantro_vpu.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_PLANENO  8
#define MAX_INTRA_PIC_RATE 0x7fffffff
#define NO_RESPONSE_SEQID 0xFFFFFFFE
#define SEQID_UPLIMT 0x7FFFFFFE

#define VSI_DAEMON_DEVMAJOR 320

#define VSI_DAEMON_FNAME "xring_vpu_daemon"
#define VSI_DAEMON_PATH "/usr/bin/vendor.xring.vpu.service"
#define PIPE_DEVICE "/dev/xring_vpu_daemon"
#define MMAP_DEVICE "/dev/xring_vpu_daemon"

#define MEM_PAGE_SIZE (4096)

#define DEFAULTLEVEL 0

#define FRAMETYPE_I (1 << 1)
#define FRAMETYPE_P (1 << 2)
#define FRAMETYPE_B (1 << 3)
#define LAST_BUFFER_FLAG (1 << 4)
#define FORCE_IDR (1 << 5)
#define FRAME_ERROR (1 << 6)
#define NOFEEDBACK_FLAG		(1 << 7)

#define VSI_V4L2_MAX_ROI_REGIONS 8
#define VSI_V4L2_MAX_ROI_REGIONS_H1 2
#define VSI_V4L2_MAX_IPCM_REGIONS 8

#define INVALID_IOBUFF_IDX (-1)

#define MAX_LAYER_V4L2 8

enum vsi_v4l2enc_pixel_fmt {
	VSI_V4L2ENC_PIX_FMT_NV12 = 0,
	VSI_V4L2ENC_PIX_FMT_NV12M,
	VSI_V4L2ENC_PIX_FMT_GREY,
	VSI_V4L2ENC_PIX_FMT_Y10L,
	VSI_V4L2ENC_PIX_FMT_Y10H,
	VSI_V4L2ENC_PIX_FMT_411SP,
	VSI_V4L2ENC_PIX_FMT_NV16,
	VSI_V4L2ENC_PIX_FMT_NV16M,
	VSI_V4L2ENC_PIX_FMT_NV61,
	VSI_V4L2ENC_PIX_FMT_NV61M,
	VSI_V4L2ENC_PIX_FMT_NV24,
	VSI_V4L2ENC_PIX_FMT_YUV420,
	VSI_V4L2ENC_PIX_FMT_YUV420M,
	VSI_V4L2ENC_PIX_FMT_YVU420,
	VSI_V4L2ENC_PIX_FMT_YVU420M,
	VSI_V4L2ENC_PIX_FMT_YUV422M,
	VSI_V4L2ENC_PIX_FMT_YVU422M,
	VSI_V4L2ENC_PIX_FMT_YUV444M,
	VSI_V4L2ENC_PIX_FMT_YVU444M,
	VSI_V4L2ENC_PIX_FMT_NV21,
	VSI_V4L2ENC_PIX_FMT_NV21M,
	VSI_V4L2ENC_PIX_FMT_YUYV,
	VSI_V4L2ENC_PIX_FMT_UYVY,
	VSI_V4L2ENC_PIX_FMT_RGB565,
	VSI_V4L2ENC_PIX_FMT_BGR565,
	VSI_V4L2ENC_PIX_FMT_RGB555,
	VSI_V4L2ENC_PIX_FMT_ABGR555,
	VSI_V4L2ENC_PIX_FMT_RGB444,
	VSI_V4L2ENC_PIX_FMT_BGR444,
	VSI_V4L2ENC_PIX_FMT_BGR24,
	VSI_V4L2ENC_PIX_FMT_RGB24,
	VSI_V4L2ENC_PIX_FMT_RGB32,
	VSI_V4L2ENC_PIX_FMT_RGBA32,
	VSI_V4L2ENC_PIX_FMT_ARGB32,
	VSI_V4L2ENC_PIX_FMT_RGBX32,
	VSI_V4L2ENC_PIX_FMT_XRGB32,
	VSI_V4L2ENC_PIX_FMT_BGR32,
	VSI_V4L2ENC_PIX_FMT_BGRA32,
	VSI_V4L2ENC_PIX_FMT_ABGR32,
	VSI_V4L2ENC_PIX_FMT_XBGR32,
	VSI_V4L2ENC_PIX_FMT_BGRX32,
	VSI_V4L2ENC_PIX_FMT_RGBA1010102,
	VSI_V4L2ENC_PIX_FMT_ARGB2101010,
	VSI_V4L2ENC_PIX_FMT_ABGR2101010,
	VSI_V4L2ENC_PIX_FMT_BGRA1010102,
	VSI_V4L2ENC_PIX_FMT_P010,
	VSI_V4L2ENC_PIX_FMT_P010M,
	VSI_V4L2ENC_PIX_FMT_I010,
	VSI_V4L2ENC_PIX_FMT_NV12_4L4,
	VSI_V4L2ENC_PIX_FMT_P010_4L4,
	VSI_V4L2ENC_PIX_FMT_DTRC,
	VSI_V4L2ENC_PIX_FMT_NV12X,
	VSI_V4L2ENC_PIX_FMT_TILEX,
	VSI_V4L2ENC_PIX_FMT_RFC,
	VSI_V4L2ENC_PIX_FMT_RFCX,

	VSI_V4L2ENC_PIX_FMT_MAX
};

enum vsi_v4l2enc_h264_profile {
	VSI_V4L2ENC_H264_PROFILE_BASELINE				= 0,
	VSI_V4L2ENC_H264_PROFILE_CONSTRAINED_BASELINE	= 1,
	VSI_V4L2ENC_H264_PROFILE_MAIN					= 2,
	VSI_V4L2ENC_H264_PROFILE_EXTENDED				= 3,
	VSI_V4L2ENC_H264_PROFILE_HIGH					= 4,
	VSI_V4L2ENC_H264_PROFILE_HIGH_10				= 5,
	VSI_V4L2ENC_H264_PROFILE_HIGH_422				= 6,
	VSI_V4L2ENC_H264_PROFILE_HIGH_444_PREDICTIVE	= 7,
	VSI_V4L2ENC_H264_PROFILE_HIGH_10_INTRA			= 8,
	VSI_V4L2ENC_H264_PROFILE_HIGH_422_INTRA			= 9,
	VSI_V4L2ENC_H264_PROFILE_HIGH_444_INTRA			= 10,
	VSI_V4L2ENC_H264_PROFILE_CAVLC_444_INTRA		= 11,
	VSI_V4L2ENC_H264_PROFILE_SCALABLE_BASELINE		= 12,
	VSI_V4L2ENC_H264_PROFILE_SCALABLE_HIGH			= 13,
	VSI_V4L2ENC_H264_PROFILE_SCALABLE_HIGH_INTRA	= 14,
	VSI_V4L2ENC_H264_PROFILE_STEREO_HIGH			= 15,
	VSI_V4L2ENC_H264_PROFILE_MULTIVIEW_HIGH			= 16,
	VSI_V4L2ENC_H264_PROFILE_CONSTRAINED_HIGH		= 17,
};

enum vsi_v4l2enc_hevc_profile {
	VSI_V4L2ENC_HEVC_PROFILE_MAIN 					= 0,
	VSI_V4L2ENC_HEVC_PROFILE_MAIN_STILL_PICTURE 	= 1,
	VSI_V4L2ENC_HEVC_PROFILE_MAIN_10 				= 2,
};

enum vsi_v4l2enc_vp9_profile {
	VSI_V4L2ENC_VP9_PROFILE_0		= 0,
	VSI_V4L2ENC_VP9_PROFILE_1		= 1,
	VSI_V4L2ENC_VP9_PROFILE_2		= 2,
	VSI_V4L2ENC_VP9_PROFILE_3		= 3,
};

enum vsi_v4l2enc_vp8_profile {
	VSI_V4L2ENC_VP8_PROFILE_0		= 0,
	VSI_V4L2ENC_VP8_PROFILE_1		= 1,
	VSI_V4L2ENC_VP8_PROFILE_2		= 2,
	VSI_V4L2ENC_VP8_PROFILE_3		= 3,
};

enum vsi_v4l2enc_av1_profile {
	VSI_V4L2ENC_AV1_MAIN_PROFILE			= 0,
	VSI_V4L2ENC_AV1_HIGH_PROFILE			= 1,
	VSI_V4L2ENC_AV1_PROFESSIONAL_PROFILE	= 2,
};

enum v4l2_mpeg_video_vvc_profile {
	VSI_V4L2ENC_VVC_PROFILE_MAIN = 0,
	VSI_V4L2ENC_VVC_PROFILE_MAIN_STILL_PICTURE = 1,
	VSI_V4L2ENC_VVC_PROFILE_MAIN_10 = 2,
};

enum vsi_v4l2enc_h264_level {
	VSI_V4L2ENC_H264_LEVEL_1_0	= 0,
	VSI_V4L2ENC_H264_LEVEL_1B	= 1,
	VSI_V4L2ENC_H264_LEVEL_1_1	= 2,
	VSI_V4L2ENC_H264_LEVEL_1_2	= 3,
	VSI_V4L2ENC_H264_LEVEL_1_3	= 4,
	VSI_V4L2ENC_H264_LEVEL_2_0	= 5,
	VSI_V4L2ENC_H264_LEVEL_2_1	= 6,
	VSI_V4L2ENC_H264_LEVEL_2_2	= 7,
	VSI_V4L2ENC_H264_LEVEL_3_0	= 8,
	VSI_V4L2ENC_H264_LEVEL_3_1	= 9,
	VSI_V4L2ENC_H264_LEVEL_3_2	= 10,
	VSI_V4L2ENC_H264_LEVEL_4_0	= 11,
	VSI_V4L2ENC_H264_LEVEL_4_1	= 12,
	VSI_V4L2ENC_H264_LEVEL_4_2	= 13,
	VSI_V4L2ENC_H264_LEVEL_5_0	= 14,
	VSI_V4L2ENC_H264_LEVEL_5_1	= 15,
	VSI_V4L2ENC_H264_LEVEL_5_2	= 16,
	VSI_V4L2ENC_H264_LEVEL_6_0	= 17,
	VSI_V4L2ENC_H264_LEVEL_6_1	= 18,
	VSI_V4L2ENC_H264_LEVEL_6_2	= 19,
};

enum vsi_v4l2enc_hevc_level {
	VSI_V4L2ENC_HEVC_LEVEL_1		= 0,
	VSI_V4L2ENC_HEVC_LEVEL_2		= 1,
	VSI_V4L2ENC_HEVC_LEVEL_2_1		= 2,
	VSI_V4L2ENC_HEVC_LEVEL_3		= 3,
	VSI_V4L2ENC_HEVC_LEVEL_3_1		= 4,
	VSI_V4L2ENC_HEVC_LEVEL_4		= 5,
	VSI_V4L2ENC_HEVC_LEVEL_4_1		= 6,
	VSI_V4L2ENC_HEVC_LEVEL_5		= 7,
	VSI_V4L2ENC_HEVC_LEVEL_5_1		= 8,
	VSI_V4L2ENC_HEVC_LEVEL_5_2		= 9,
	VSI_V4L2ENC_HEVC_LEVEL_6		= 10,
	VSI_V4L2ENC_HEVC_LEVEL_6_1		= 11,
	VSI_V4L2ENC_HEVC_LEVEL_6_2		= 12,
};

enum vsi_v4l2enc_vp9_level {
	VSI_V4L2ENC_VP9_LEVEL_1_0	= 0,
	VSI_V4L2ENC_VP9_LEVEL_1_1	= 1,
	VSI_V4L2ENC_VP9_LEVEL_2_0	= 2,
	VSI_V4L2ENC_VP9_LEVEL_2_1	= 3,
	VSI_V4L2ENC_VP9_LEVEL_3_0	= 4,
	VSI_V4L2ENC_VP9_LEVEL_3_1	= 5,
	VSI_V4L2ENC_VP9_LEVEL_4_0	= 6,
	VSI_V4L2ENC_VP9_LEVEL_4_1	= 7,
	VSI_V4L2ENC_VP9_LEVEL_5_0	= 8,
	VSI_V4L2ENC_VP9_LEVEL_5_1	= 9,
	VSI_V4L2ENC_VP9_LEVEL_5_2	= 10,
	VSI_V4L2ENC_VP9_LEVEL_6_0	= 11,
	VSI_V4L2ENC_VP9_LEVEL_6_1	= 12,
	VSI_V4L2ENC_VP9_LEVEL_6_2	= 13,
};

enum vsi_v4l2enc_av1_level {
	VSI_V4L2ENC_AV1_LEVEL_2_0	= 0,
	VSI_V4L2ENC_AV1_LEVEL_2_1	= 1,
	VSI_V4L2ENC_AV1_LEVEL_2_2	= 2,
	VSI_V4L2ENC_AV1_LEVEL_2_3	= 3,
	VSI_V4L2ENC_AV1_LEVEL_3_0	= 4,
	VSI_V4L2ENC_AV1_LEVEL_3_1	= 5,
	VSI_V4L2ENC_AV1_LEVEL_3_2	= 6,
	VSI_V4L2ENC_AV1_LEVEL_3_3	= 7,
	VSI_V4L2ENC_AV1_LEVEL_4_0	= 8,
	VSI_V4L2ENC_AV1_LEVEL_4_1	= 9,
	VSI_V4L2ENC_AV1_LEVEL_4_2	= 10,
	VSI_V4L2ENC_AV1_LEVEL_4_3	= 11,
	VSI_V4L2ENC_AV1_LEVEL_5_0	= 12,
	VSI_V4L2ENC_AV1_LEVEL_5_1	= 13,
	VSI_V4L2ENC_AV1_LEVEL_5_2	= 14,
	VSI_V4L2ENC_AV1_LEVEL_5_3	= 15,
	VSI_V4L2ENC_AV1_LEVEL_6_0	= 16,
	VSI_V4L2ENC_AV1_LEVEL_6_1	= 17,
	VSI_V4L2ENC_AV1_LEVEL_6_2	= 18,
	VSI_V4L2ENC_AV1_LEVEL_6_3	= 19,
	VSI_V4L2ENC_AV1_LEVEL_7_0	= 20,
	VSI_V4L2ENC_AV1_LEVEL_7_1	= 21,
	VSI_V4L2ENC_AV1_LEVEL_7_2	= 22,
	VSI_V4L2ENC_AV1_LEVEL_7_3	= 23,
};

enum vsi_v4l2enc_vvc_level {
	VSI_V4L2ENC_VVC_LEVEL_1     = 0,
	VSI_V4L2ENC_VVC_LEVEL_2     = 1,
	VSI_V4L2ENC_VVC_LEVEL_2_1   = 2,
	VSI_V4L2ENC_VVC_LEVEL_3	    = 3,
	VSI_V4L2ENC_VVC_LEVEL_3_1   = 4,
	VSI_V4L2ENC_VVC_LEVEL_4	    = 5,
	VSI_V4L2ENC_VVC_LEVEL_4_1   = 6,
	VSI_V4L2ENC_VVC_LEVEL_5	    = 7,
	VSI_V4L2ENC_VVC_LEVEL_5_1   = 8,
	VSI_V4L2ENC_VVC_LEVEL_5_2   = 9,
	VSI_V4L2ENC_VVC_LEVEL_6	    = 10,
	VSI_V4L2ENC_VVC_LEVEL_6_1   = 11,
	VSI_V4L2ENC_VVC_LEVEL_6_2   = 12,
};

enum vsi_v4l2enc_color_space {
	VSI_V4L2_COLORSPACE_REC709	= 0,
	VSI_V4L2_COLORSPACE_REC601	= 1,
	VSI_V4L2_COLORSPACE_BT2020	= 2,
	VSI_V4L2_COLORSPACE_P3		= 3,
};

enum vsi_v4l2enc_csc_range {
	VSI_V4L2ENC_CSC_DEFAULT		= 0,
	VSI_V4L2ENC_CSC_FULL_RANGE	= 1,
	VSI_V4L2ENC_CSC_LIM_RANGE	= 2,
};

enum vsi_v4l2_vui_aspect {
	VSI_V4L2_VUI_ASPECT_1x1     = 0,
	VSI_V4L2_VUI_ASPECT_4x3,
	VSI_V4L2_VUI_ASPECT_16x9,
	VSI_V4L2_VUI_ASPECT_221x100,
};

enum vsi_v4l2_bitrate_mode {
	VSI_V4L2_BITRATE_MODE_VBR = 0,
	VSI_V4L2_BITRATE_MODE_CBR,
	VSI_V4L2_BITRATE_MODE_CQ,
	VSI_V4L2_BITRATE_MODE_CVBR,
	VSI_V4L2_BITRATE_MODE_ABR,
	VSI_V4L2_BITRATE_MODE_CRF,
};

enum vsi_v4l2_hevctier {
	VSI_V4L2_HEVC_TIER_MAIN = 0,
	VSI_V4L2_HEVC_TIER_HIGH,
};

enum vsi_v4l2_hevc_refreshtype {
	VSI_V4L2_HEVC_REFRESH_NONE		= 0,
	VSI_V4L2_HEVC_REFRESH_CRA,
	VSI_V4L2_HEVC_REFRESH_IDR,
};

enum vsi_v4l2enc_jpeg_coding_mode {
	VSI_V4L2ENC_CHROMA_SUBSAMPLING_444	= 0,
	VSI_V4L2ENC_CHROMA_SUBSAMPLING_422	= 1,
	VSI_V4L2ENC_CHROMA_SUBSAMPLING_420	= 2,
	VSI_V4L2ENC_CHROMA_SUBSAMPLING_411	= 3,
	VSI_V4L2ENC_CHROMA_SUBSAMPLING_410	= 4,
	VSI_V4L2ENC_CHROMA_SUBSAMPLING_GRAY	= 5,
};

enum vsi_v4l2enc_vpx_dct_partition {
	VSI_V4L2ENC_1_PARTITION	= 0,
	VSI_V4L2ENC_2_PARTITION	= 1,
	VSI_V4L2ENC_4_PARTITION	= 2,
	VSI_V4L2ENC_8_PARTITION	= 3,
};

#define SLICEMODE_SINGLE		0
#define SLICEMODE_MAXMB		1
#define SLICEMODE_MAXSIZE		2

#define JPG_SUBSAMPLING_444	0
#define JPG_SUBSAMPLING_422	1
#define JPG_SUBSAMPLING_420	2
#define JPG_SUBSAMPLING_411	3
#define JPG_SUBSAMPLING_410	4
#define JPG_SUBSAMPLING_GRAY	5

#define BITDEPTH_8		0
#define BITDEPTH_10		1
#define BITDEPTH_12		2
#define BITDEPTH_14		3
#define BITDEPTH_16		4
#define BITDEPTH_24		5
#define BITDEPTH_32		6

#define MESEARCH_24	0
#define MESEARCH_40	1
#define MESEARCH_48	2
#define MESEARCH_64	3

#define LOOPFILTER_DISABLE		0
#define LOOPFILTER_ENABLE		1
#define LOOPFILTER_DIS_ATSLICE	2

#define MESARCH_RANGE24	0
#define MESARCH_RANGE40	1
#define MESARCH_RANGE48	2
#define MESARCH_RANGE64	3

#define HEADERMODE_SEPARATE	0
#define HEADERMODE_JOINED	1

#define PIX_FMT_BIT_VIDEO	0
#define PIX_FMT_BIT_IMAGE	1

#define ENC_SCALEDOUT_YUV422 0
#define ENC_SCALEDOUT_NV12   1
struct vsi_v4l2_codedfmt_common {
	int32_t valid;
	int32_t min_IQP;
	int32_t max_IQP;
	uint32_t map_bitdepth;

	int32_t min_width;
	int32_t min_height;
	int32_t max_width;
	int32_t max_height;

	int32_t width_align;
	int32_t height_align;
	int32_t crop_align;

	uint32_t map_profile;
	uint32_t map_level;
};

struct vsi_v4l2_codedfmt_HEVC {
	struct vsi_v4l2_codedfmt_common common;
	int32_t min_PBQP;
	int32_t max_PBQP;
	int32_t map_meVertSearchRange;
	int32_t max_refno;
	int32_t max_codinglayer;
	int32_t max_codinglayerQP;
	int32_t max_level;
	int32_t max_profile;
	int32_t max_tier;
	int32_t has_strong_intra_smoothing;
	int32_t has_Bframe;
	uint32_t map_multislicemode;
	uint32_t map_loopfilter;
};

struct vsi_v4l2_codedfmt_H264 {
	struct vsi_v4l2_codedfmt_common common;
	int32_t min_PBQP;
	int32_t max_PBQP;
	int32_t map_meVertSearchRange;
	int32_t max_codinglayer;
	int32_t max_codinglayerQP;
	int32_t max_level;
	int32_t max_profile;
	int32_t has_transform8x8;
	int32_t has_constrained_intra_pred;
	uint32_t map_loopfilter;
	int32_t has_Bframe;
	uint32_t map_multislicemode;
	int32_t min_chromaqpoffset;
	int32_t max_chromaqpoffset;
};

struct vsi_v4l2_codedfmt_JPEG {
	struct vsi_v4l2_codedfmt_common common;
	uint32_t map_jpgcodingmode;
	uint32_t max_restartinterval;
};

struct vsi_v4l2_codedfmt_VP8 {
	struct vsi_v4l2_codedfmt_common common;
	int32_t min_PBQP;
	int32_t max_PBQP;
	int32_t max_refno;
	int32_t max_profile;
	int32_t max_vpxdctPartitions;
	int32_t max_vpxfilterLevel;
	int32_t max_vpxfilterSharpness;
	int32_t max_vpxgoldenPictureRate;
	int32_t has_Bframe;
};

struct vsi_v4l2_codedfmt_WEBP {
	struct vsi_v4l2_codedfmt_common common;

	int32_t max_vpxdctPartitions;
	int32_t max_vpxfilterLevel;
	int32_t max_vpxfilterSharpness;
};

struct vsi_v4l2_codedfmt_VP9 {
	struct vsi_v4l2_codedfmt_common common;
	int32_t min_PBQP;
	int32_t max_PBQP;
	int32_t max_level;
	int32_t max_profile;
	int32_t max_vpxfilterLevel;
	int32_t max_vpxfilterSharpness;
	int32_t max_vpxgoldenPictureRate;
	int32_t has_Bframe;
};

struct vsi_v4l2_codedfmt_AV1 {
	struct vsi_v4l2_codedfmt_common common;
	int32_t min_PBQP;
	int32_t max_PBQP;
	int32_t max_level;
	int32_t max_profile;
	int32_t has_Bframe;
};

struct vsi_v4l2_default_ctrlval {
	int32_t intraPicRate;
	uint32_t bitPerSecond;
	int32_t gopSize;
	int32_t bitratemode;
	int32_t tolMovingBitRate;
	int32_t enable_picRc;
	int32_t enable_ctbRc;
	int32_t enable_idrHdr;
	int32_t multislice_mode;
	int32_t multislice_maxsliceMB;
	int32_t gdrDuration;
	int32_t enable_pictureSkip;
	int32_t enable_sendAud;
	int32_t vui_aspect;
	int32_t tc_Offset;
	int32_t beta_Offset;
	int32_t meVertSearchRange;
	int32_t resendSPSPPS;
	int32_t enable_hierarchy;
	int32_t codinglayerNumber;
	int32_t codinglayerqp;
	int32_t headermode;

	int32_t profile_h264;
	int32_t profile_hevc;
	int32_t profile_vp8;
	int32_t profile_vp9;
	int32_t profile_av1;

	int32_t avclevel;
	int32_t hevclevel;
	int32_t vp9level;
	int32_t av1level;

	int32_t qpMinI;
	int32_t qpMaxI;
	int32_t qpMinPB;
	int32_t qpMaxPB;
	int32_t qpMax_h26x;
	int32_t qpMin_h26x;
	int32_t qpMin_vpx;
	int32_t qpMax_vpx;

	int32_t qpHdr;
	int32_t qpHdrB;
	int32_t qpHdrI_h26x;
	int32_t qpHdrP_h26x;
	int32_t qpHdrI_vpx;
	int32_t qpHdrP_vpx;

	int32_t jpeg_quality;
	int32_t jpg_restartInterval;
	int32_t jpg_codingMode;

	int32_t hevc_PRefN;
	int32_t hevc_tier;
	int32_t hevc_refreshtype;
	int32_t hevc_temporalId;
	int32_t hevc_enableTMVP;
	int32_t hevc_withoutStartcode;
	int32_t hevc_enableStrongsmoothing;
	int32_t hevc_disableDeblockingFilter;

	int32_t h264_enableCabac;
	int32_t h264_cpbSize;
	int32_t h264_8x8transform;
	int32_t h264_chroma_qp_offset;
	int32_t h264_disableDeblockingFilter;
	int32_t h264_enableConstrainedIntraPred;
	int32_t h264_vui_sar_enable;

	int32_t vpx_dctPartitions;
	int32_t vpx_PRefN;
	int32_t vpx_filterLevel;
	int32_t vpx_filterSharpness;
	int32_t vpx_goldenPictureRate;
};

typedef enum {
	VSI_V4L2_DEC_PIX_FMT_NV12 = 0,
	VSI_V4L2_DEC_PIX_FMT_400,
	VSI_V4L2_DEC_PIX_FMT_Y10L,
	VSI_V4L2_DEC_PIX_FMT_Y10H,
	VSI_V4L2_DEC_PIX_FMT_411SP,
	VSI_V4L2_DEC_PIX_FMT_444SP,
	VSI_V4L2_DEC_PIX_FMT_YUV420,
	VSI_V4L2_DEC_PIX_FMT_YUV420M,
	VSI_V4L2_DEC_PIX_FMT_YUV422M,
	VSI_V4L2_DEC_PIX_FMT_YVU422M,
	VSI_V4L2_DEC_PIX_FMT_YUV444M,
	VSI_V4L2_DEC_PIX_FMT_YVU444M,
	VSI_V4L2_DEC_PIX_FMT_NV21,
	VSI_V4L2_DEC_PIX_FMT_YUYV,
	VSI_V4L2_DEC_PIX_FMT_422SP,
	VSI_V4L2_DEC_PIX_FMT_NV16M,
	VSI_V4L2_DEC_PIX_FMT_NV61,
	VSI_V4L2_DEC_PIX_FMT_NV61M,
	VSI_V4L2_DEC_PIX_FMT_YVU420,
	VSI_V4L2_DEC_PIX_FMT_YVU420M,
	VSI_V4L2_DEC_PIX_FMT_NV21M,
	VSI_V4L2_DEC_PIX_FMT_NV12M,
	VSI_V4L2_DEC_PIX_FMT_UYVY,
	VSI_V4L2_DEC_PIX_FMT_RGB565,
	VSI_V4L2_DEC_PIX_FMT_BGR565,
	VSI_V4L2_DEC_PIX_FMT_RGB555,
	VSI_V4L2_DEC_PIX_FMT_RGBA32,
	VSI_V4L2_DEC_PIX_FMT_BGR32,
	VSI_V4L2_DEC_PIX_FMT_ABGR32,
	VSI_V4L2_DEC_PIX_FMT_RGBX32,
	VSI_V4L2_DEC_PIX_FMT_ABGR555,
	VSI_V4L2_DEC_PIX_FMT_RGB444,
	VSI_V4L2_DEC_PIX_FMT_ABGR444,
	VSI_V4L2_DEC_PIX_FMT_XBGR444,
	VSI_V4L2_DEC_PIX_FMT_BGR24,
	VSI_V4L2_DEC_PIX_FMT_RGB24,
	VSI_V4L2_DEC_PIX_FMT_RGB32,
	VSI_V4L2_DEC_PIX_FMT_ARGB32,
	VSI_V4L2_DEC_PIX_FMT_XRGB32,
	VSI_V4L2_DEC_PIX_FMT_BGRA32,
	VSI_V4L2_DEC_PIX_FMT_XBGR32,
	VSI_V4L2_DEC_PIX_FMT_BGRX32,
	VSI_V4L2_DEC_PIX_FMT_RGBA1010102,
	VSI_V4L2_DEC_PIX_FMT_ARGB2101010,
	VSI_V4L2_DEC_PIX_FMT_ABGR2101010,
	VSI_V4L2_DEC_PIX_FMT_BGRA1010102,
	VSI_V4L2_DECOUT_DTRC,
	VSI_V4L2_DECOUT_P010,
	VSI_V4L2_DECOUT_P010M,
	VSI_V4L2_DECOUT_NV12_10BIT,
	VSI_V4L2_DECOUT_DTRC_10BIT,
	VSI_V4L2_DECOUT_RFC,
	VSI_V4L2_DECOUT_RFC_10BIT,
	VSI_V4L2_DEC_PIX_FMT_NV12_4L4,
	VSI_V4L2_DEC_PIX_FMT_P010_4L4,
	VSI_V4L2_DEC_PIX_FMT_MAX,
} vsi_v4l2dec_pixfmt;

enum vsi_v4l2dec_h264_level {
	VSI_V4L2DEC_H264_LEVEL_1_0	= 0,
	VSI_V4L2DEC_H264_LEVEL_5_1	= 15,
	VSI_V4L2DEC_H264_LEVEL_5_2	= 16,
	VSI_V4L2DEC_H264_LEVEL_6_0	= 17,
	VSI_V4L2DEC_H264_LEVEL_6_1	= 18,
	VSI_V4L2DEC_H264_LEVEL_6_2	= 19,
};

enum vsi_v4l2dec_hevc_level {
	VSI_V4L2DEC_HEVC_LEVEL_1	= 0,
	VSI_V4L2DEC_HEVC_LEVEL_5_1	= 8,
	VSI_V4L2DEC_HEVC_LEVEL_5_2	= 9,
	VSI_V4L2DEC_HEVC_LEVEL_6	= 10,
	VSI_V4L2DEC_HEVC_LEVEL_6_1	= 11,
	VSI_V4L2DEC_HEVC_LEVEL_6_2	= 12,
};

enum vsi_v4l2dec_vp9_level {
	VSI_V4L2DEC_VP9_LEVEL_1_0	= 0,
	VSI_V4L2DEC_VP9_LEVEL_1_1	= 1,
	VSI_V4L2DEC_VP9_LEVEL_2_0	= 2,
	VSI_V4L2DEC_VP9_LEVEL_2_1	= 3,
	VSI_V4L2DEC_VP9_LEVEL_3_0	= 4,
	VSI_V4L2DEC_VP9_LEVEL_3_1	= 5,
	VSI_V4L2DEC_VP9_LEVEL_4_0	= 6,
	VSI_V4L2DEC_VP9_LEVEL_4_1	= 7,
	VSI_V4L2DEC_VP9_LEVEL_5_0	= 8,
	VSI_V4L2DEC_VP9_LEVEL_5_1	= 9,
	VSI_V4L2DEC_VP9_LEVEL_5_2	= 10,
	VSI_V4L2DEC_VP9_LEVEL_6_0	= 11,
	VSI_V4L2DEC_VP9_LEVEL_6_1	= 12,
	VSI_V4L2DEC_VP9_LEVEL_6_2	= 13,
};

typedef enum {
	VSI_DEC_ALIGN_1B = 0,
	VSI_DEC_ALIGN_8B = 3,
	VSI_DEC_ALIGN_16B,
	VSI_DEC_ALIGN_32B,
	VSI_DEC_ALIGN_64B,
	VSI_DEC_ALIGN_128B,
	VSI_DEC_ALIGN_256B,
	VSI_DEC_ALIGN_512B,
	VSI_DEC_ALIGN_1024B,
	VSI_DEC_ALIGN_2048B,
} vsi_v4l2dec_pic_align;

struct vsi_v4l2_decfmt_common {
	int32_t valid;

	int32_t min_width;
	int32_t min_height;
	int32_t max_width;
	int32_t max_height;

	int32_t width_align;
	int32_t height_align;
};

struct vsi_v4l2_decfmt_HEVC {
	struct vsi_v4l2_decfmt_common common;
	int32_t max_level;
};

struct vsi_v4l2_decfmt_H264 {
	struct vsi_v4l2_decfmt_common common;
	int32_t max_level;
};

struct vsi_v4l2_decfmt_MVC {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_JPEG {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_VP6 {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_VP7 {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_WEBP {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_VP8 {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_VP9 {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_AV1 {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_MPEG2 {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_SORENSON {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_DIVX {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_XVID {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_MPEG4 {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_H263 {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_VC1G {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_VC1L {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_RV {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_AVS {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_AVS2 {
	struct vsi_v4l2_decfmt_common common;
};

struct vsi_v4l2_decfmt_VVC {
	struct vsi_v4l2_decfmt_common common;
};

#define DEC_FMT		(1u<<0)
#define VPP_SRC	(1u<<7)
#define VPP_DST	(1u<<6)
struct vsi_v4l2_dev_info {
	int32_t dec_corenum;
	int32_t enc_corenum;
	int32_t vpp_corenum;

	uint32_t enc_video_stride_align;
	uint32_t enc_image_stride_align;
	int32_t b_pixelAlign;
	uint64_t max_bitrate;
	int32_t has_framerc;
	int32_t has_ctbrc;
	int32_t has_rotation;
	int32_t has_mirror;
	int32_t has_enc_securemode;
	int32_t max_ROIregion;
	int32_t max_IPCMregion;
	int32_t max_gdrDuration;
	uint32_t map_headerMode;
	uint32_t map_scaledOutput;
	uint32_t outputRateNumer;
	uint32_t outputRateDenom;
	uint32_t inputRateNumer;
	uint32_t inputRateDenom;
	struct vsi_v4l2_codedfmt_HEVC hevcinfo;
	struct vsi_v4l2_codedfmt_H264 h264info;
	struct vsi_v4l2_codedfmt_JPEG jpeginfo;
	struct vsi_v4l2_codedfmt_VP8 vp8info;
	struct vsi_v4l2_codedfmt_VP9 vp9info;
	struct vsi_v4l2_codedfmt_AV1 av1info;
	struct vsi_v4l2_codedfmt_WEBP webpinfo;
	uint8_t has_pix_fmt[VSI_V4L2ENC_PIX_FMT_MAX];
	struct vsi_v4l2_default_ctrlval def_ctrlval;

	uint64_t compressor_fmt;
	int32_t has_DTRC;
	int32_t has_RFC;
	uint32_t dec_size_align;
	uint32_t shaper_alignment;
	struct vsi_v4l2_decfmt_HEVC decinfo_HEVC;
	struct vsi_v4l2_decfmt_H264 decinfo_H264;
	struct vsi_v4l2_decfmt_MVC decinfo_H264_MVC;
	struct vsi_v4l2_decfmt_JPEG decinfo_JPEG;
	struct vsi_v4l2_decfmt_VP6 decinfo_VP6;
	struct vsi_v4l2_decfmt_VP7 decinfo_VP7;
	struct vsi_v4l2_decfmt_WEBP decinfo_WEBP;
	struct vsi_v4l2_decfmt_VP8 decinfo_VP8;
	struct vsi_v4l2_decfmt_VP9 decinfo_VP9;
	struct vsi_v4l2_decfmt_AV1 decinfo_AV1;
	struct vsi_v4l2_decfmt_MPEG2 decinfo_MPEG2;
	struct vsi_v4l2_decfmt_SORENSON decinfo_SORENSON;
	struct vsi_v4l2_decfmt_DIVX decinfo_DIVX;
	struct vsi_v4l2_decfmt_XVID decinfo_XVID;
	struct vsi_v4l2_decfmt_MPEG4 decinfo_MPEG4;
	struct vsi_v4l2_decfmt_H263 decinfo_H263;
	struct vsi_v4l2_decfmt_VC1G decinfo_VC1_G;
	struct vsi_v4l2_decfmt_VC1L decinfo_VC1_L;
	struct vsi_v4l2_decfmt_RV decinfo_RV;
	struct vsi_v4l2_decfmt_AVS decinfo_AVS;
	struct vsi_v4l2_decfmt_AVS2 decinfo_AVS2;
	struct vsi_v4l2_decfmt_VVC decinfo_VVC;
	uint8_t dec_has_pix_fmt[VSI_V4L2_DEC_PIX_FMT_MAX];

	int32_t vpp_min_width;
	int32_t vpp_min_height;
	int32_t vpp_max_width;
	int32_t vpp_max_height;
	int32_t vpp_width_align;
	int32_t vpp_height_align;
	int32_t vpp_stride_align;
	int32_t vpp_crop_align;
};

typedef enum {
    VALID_CAP_CODEC = 0,
    INVALID_CAP_ENC = 1,
    INVALID_CAP_DEC = 1 << 1,
    INVALID_CAP_VPP = 1 << 2,
} vsi_cap_codec_type;

struct xring_v4l2_plane_info
{
  int32_t fd;
  uint32_t offset;
  uint32_t length;
  uint32_t bytes_used;
};

typedef enum {
  XRING_V4L2_BUFFER_TYPE_INPUT,
  XRING_V4L2_BUFFER_TYPE_OUTPUT,
  XRING_V4L2_BUFFER_TYPE_META,
  XRING_V4L2_BUFFER_TYPE_PP,
} xring_v4l2_dma_buffer_info_type;

struct xring_v4l2_dma_buffers_info
{
  unsigned long instance_id;
  xring_v4l2_dma_buffer_info_type type;
  uint32_t index;
  uint32_t plane_count;
  struct xring_v4l2_plane_info plane_infos[4];
  unsigned long dma_buf;
};

#define VSIV4L2_IOCTL_BASE 'd'
#define VSI_IOCTL_CMD_BASE _IO(VSIV4L2_IOCTL_BASE, 0x44)

#define VSI_IOCTL_CMD_INITDEV \
  _IOW(VSIV4L2_IOCTL_BASE, 0x45, struct vsi_v4l2_dev_info)

#define VSI_IOCTL_CMD_CONNECTCTX		_IOW(VSIV4L2_IOCTL_BASE, 0x46, uint64_t *)

#define XRING_IOCTL_CMD_START_TIMER      _IOW(VSIV4L2_IOCTL_BASE, 0x47, struct xring_timer_cfg)
#define XRING_IOCTL_CMD_DEL_TIMER        _IOW(VSIV4L2_IOCTL_BASE, 0x48, struct xring_timer_cfg)
#define XRING_IOCTL_CMD_DESTROY_TIMER    _IOW(VSIV4L2_IOCTL_BASE, 0x49, struct xring_timer_cfg)

#define XRING_IOCTL_CMD_DMA_BUFFER_INFO  _IOW(VSIV4L2_IOCTL_BASE, 0x50, struct xring_v4l2_dma_buffers_info)

#define DAEMON_BUFOFFSET(instid, bufidx, planeidx, buftype)	 	\
	(((buftype)&0x3) | (((planeidx)&0x3)<<2) | (((bufidx)&0x3f)<<4) | (((instid)&0x3ff)<<10))

enum vsi_v4l2_buf_type {
	VSI_V4L2_INPUT_BUF = 0,
	VSI_V4L2_OUTPUT_BUF,
	VSI_V4L2_META_BUF,
};
typedef enum {

  V4L2_DAEMON_VIDIOC_STREAMON = 0,
  V4L2_DAEMON_VIDIOC_BUF_RDY,
  V4L2_DAEMON_VIDIOC_CMD_STOP,
  V4L2_DAEMON_VIDIOC_DESTROY_ENC,

  V4L2_DAEMON_VIDIOC_FAKE,

  V4L2_DAEMON_VIDIOC_CHANGE_RES,
  V4L2_DAEMON_VIDIOC_VP9_CHANGE_RES,
  V4L2_DAEMON_VIDIOC_STREAMON_CAPTURE,
  V4L2_DAEMON_VIDIOC_STREAMON_OUTPUT,
  V4L2_DAEMON_VIDIOC_STREAMOFF_CAPTURE,
  V4L2_DAEMON_VIDIOC_STREAMOFF_OUTPUT,
  V4L2_DAEMON_VIDIOC_CMD_START,
  V4L2_DAEMON_VIDIOC_DESTROY_DEC,

  V4L2_DAEMON_VIDIOC_DESTROY_VPP,

  V4L2_DAEMON_VIDIOC_EXIT,
  V4L2_DAEMON_VIDIOC_PICCONSUMED,
  V4L2_DAEMON_VIDIOC_CROPCHANGE,
  V4L2_DAEMON_VIDIOC_WARNONOPTION,
  V4L2_DAEMON_VIDIOC_STREAMOFF_CAPTURE_DONE,
  V4L2_DAEMON_VIDIOC_STREAMOFF_OUTPUT_DONE,
  V4L2_DAEMON_VIDIOC_THREAD_EXIT,
  V4L2_DAEMON_VIDIOC_TOTAL_AMOUNT,
} v4l2_daemon_cmd_id;

typedef enum {

  V4L2_DAEMON_CODEC_ENC_BASE_ID = 0,
  V4L2_DAEMON_CODEC_ENC_HEVC = V4L2_DAEMON_CODEC_ENC_BASE_ID,
  V4L2_DAEMON_CODEC_ENC_H264,
  V4L2_DAEMON_CODEC_ENC_AV1,
  V4L2_DAEMON_CODEC_ENC_VP8,
  V4L2_DAEMON_CODEC_ENC_VP9,
  V4L2_DAEMON_CODEC_ENC_JPEG,
  V4L2_DAEMON_CODEC_ENC_WEBP,

  V4L2_DAEMON_CODEC_DEC_BASE_ID,
  V4L2_DAEMON_CODEC_DEC_HEVC = V4L2_DAEMON_CODEC_DEC_BASE_ID,
  V4L2_DAEMON_CODEC_DEC_H264,
  V4L2_DAEMON_CODEC_DEC_H264_MVC,
  V4L2_DAEMON_CODEC_DEC_JPEG,
  V4L2_DAEMON_CODEC_DEC_VP9,
  V4L2_DAEMON_CODEC_DEC_MPEG2,
  V4L2_DAEMON_CODEC_DEC_MPEG4,
  V4L2_DAEMON_CODEC_DEC_SORENSON,
  V4L2_DAEMON_CODEC_DEC_VP6,
  V4L2_DAEMON_CODEC_DEC_VP7,
  V4L2_DAEMON_CODEC_DEC_VP8,
  V4L2_DAEMON_CODEC_DEC_WEBP,
  V4L2_DAEMON_CODEC_DEC_H263,
  V4L2_DAEMON_CODEC_DEC_VC1_G,
  V4L2_DAEMON_CODEC_DEC_VC1_L,
  V4L2_DAEMON_CODEC_DEC_RV,
  V4L2_DAEMON_CODEC_DEC_AVS,
  V4L2_DAEMON_CODEC_DEC_AVS2,
  V4L2_DAEMON_CODEC_DEC_DIVX,
  V4L2_DAEMON_CODEC_DEC_XVID,
  V4L2_DAEMON_CODEC_DEC_AV1,
  V4L2_DAEMON_CODEC_DEC_VVC,

  V4L2_DAEMON_CODEC_VPP,

  V4L2_DAEMON_CODEC_UNKNOWN_TYPE,
} v4l2_daemon_codec_fmt;

#define DEC_FMT_BIT(codec) (1 << ((codec) - V4L2_DAEMON_CODEC_DEC_BASE_ID))

typedef enum {
  DAEMON_OK = 0,
  DAEMON_ENC_FRAME_READY = 1,
  DAEMON_ENC_FRAME_ENQUEUE = 2,

  DAEMON_ERR_INST_CREATE = -1,
  DAEMON_ERR_SIGNAL_CONFIG = -2,
  DAEMON_ERR_DAEMON_MISSING = -3,
  DAEMON_ERR_NO_MEM = -4,

  DAEMON_ERR_ENC_PARA = -100,
  DAEMON_ERR_ENC_NOT_SUPPORT = -101,
  DAEMON_ERR_ENC_INTERNAL = -102,
  DAEMON_ERR_ENC_BUF_MISSED = -103,
  DAEMON_ERR_ENC_FATAL_ERROR = -104,

  DAEMON_ERR_DEC_FATAL_ERROR = -200,
  DAEMON_ERR_DEC_METADATA_ONLY = -201,

  DAEMON_ERR_VPP_FATAL_ERROR = -300,
}vsi_v4l2daemon_err;

enum {
	UNKONW_WARNTYPE = -1,
	WARN_ROIREGION,
	WARN_IPCMREGION,
	WARN_LEVEL,

	WARN_INTRA_AREA,
	WARN_GOP_SIZE,

};

struct v4l2_daemon_meta_params {
	vpu_addr_t busMetaBuf;
	uint32_t	metabufsize;
};

typedef struct v4l2_daemon_enc_buffers {

  int32_t inbufidx;
  int32_t outbufidx;
  int32_t usevb2mmap;

  vpu_addr_t busLuma;
  int32_t busLumaSize;
  vpu_addr_t busChromaU;
  int32_t busChromaUSize;
  vpu_addr_t busChromaV;
  int32_t busChromaVSize;

  vpu_addr_t busOutBuf;
  uint32_t outBufSize;

  vpu_addr_t busScaleOutBuf;
  uint32_t scaleoutBufSize;

  struct v4l2_daemon_meta_params metabufinfo;

  uint32_t bytesused;
  uint32_t scale_bytesout;
  uint64_t timestamp;

  long addr_offset;

  uint32_t inBufOffset[MAX_PLANENO];
} v4l2_daemon_enc_buffers;

enum {
	V4L2_ENCCFG_UNKNOWN = 0,

	V4L2_ENCCFG_FRAMERATE,
	V4L2_ENCCFG_CROPINFO,
	V4L2_ENCCFG_INTRAPICRATE,
	V4L2_ENCCFG_GOPSIZE,
	V4L2_ENCCFG_PROFILE,
	V4L2_ENCCFG_LEVEL,
	V4L2_ENCCFG_BITRATE,
	V4L2_ENCCFG_QPRANGE,
	V4L2_ENCCFG_BITRATEMODE,
	V4L2_ENCCFG_SLICEINFO,
	V4L2_ENCCFG_RCMODE,
	V4L2_ENCCFG_QPHDR,
	V4L2_ENCCFG_QPHDRIP,
	V4L2_ENCCFG_ROTATION,
	V4L2_ENCCFG_GDRDURATION,
	V4L2_ENCCFG_IDRHDR,
	V4L2_ENCCFG_ENTROYPMODE,
	V4L2_ENCCFG_CPBSIZE,
	V4L2_ENCCFG_TRANS8X8,
	V4L2_ENCCFG_CTRINTRAPRED,
	V4L2_ENCCFG_FORCEIDR,
	V4L2_ENCCFG_ROIINFO,
	V4L2_ENCCFG_IPCMINFO,
	V4L2_ENCCFG_ASPECT,
	V4L2_ENCCFG_SRCINFO,
	V4L2_ENCCFG_CODECFMT,
	V4L2_ENCCFG_VUIINFO,
	V4L2_ENCCFG_JPGQUALITY,
	V4L2_ENCCFG_RESTARTINTERVAL,
	V4L2_ENCCFG_SKIPMODE,
	V4L2_ENCCFG_AUD,
	V4L2_ENCCFG_LOOPFILTER,
	V4L2_ENCCFG_CHROMAQPOFFSET,
	V4L2_ENCCFG_IQPRANGE,
	V4L2_ENCCFG_PQPRANGE,
	V4L2_ENCCFG_MVRANGE,
	V4L2_ENCCFG_HEADERMODE,
	V4L2_ENCCFG_GOPCFG,
	V4L2_ENCCFG_VPXPARTITIONS,
	V4L2_ENCCFG_REFNO,
	V4L2_ENCCFG_VPXFILTERLVL,
	V4L2_ENCCFG_VPXFILTERSHARP,
	V4L2_ENCCFG_GOLDENPERIOD,
	V4L2_ENCCFG_TIER,
	V4L2_ENCCFG_REFRESH,
	V4L2_ENCCFG_TEMPORALID,
	V4L2_ENCCFG_STRONGSMOOTH,
	V4L2_ENCCFG_TMVP,
	V4L2_ENCCFG_STARTCODE,
	V4L2_ENCCFG_RESENDSPSPPS,
	V4L2_ENCCFG_JPGCODINGMODE,
	V4L2_ENCCFG_SECUREMODE,
	V4L2_ENCCFG_SCALEOUTPUT,
	V4L2_ENCCFG_SLICEENCODING,
	V4L2_ENCCFG_NO,
};

#define PARAM_UPDATE_BIT	31
#define PARAM_CHECK_BIT	30
#define GET_ENC_CFG_ID(head) ((head) & 0x0000000000000FFFLL)
#define GET_ENC_CFG_SZ(head) (((head) & 0x0000000000FFF000LL) >> 12)

struct v4l2_enccfg_framerate {
	uint64_t head;
	int32_t outputRateNumer;
	int32_t outputRateDenom;
	int32_t inputRateNumer;
	int32_t inputRateDenom;
};

struct v4l2_enccfg_cropinfo {
	uint64_t head;
	int32_t horOffsetSrc;
	int32_t verOffsetSrc;
	int32_t width;
	int32_t height;
};

struct v4l2_enccfg_intrapicrate {
	uint64_t head;
	int32_t intraPicRate;
};

struct v4l2_enccfg_gopsize {
	uint64_t head;
	uint32_t gopSize;
	uint32_t gopMaxBSize;
};

struct v4l2_enccfg_profile {
	uint64_t head;
	int32_t profile;
};

struct v4l2_enccfg_level {
	uint64_t head;
	int32_t level;
};

struct v4l2_enccfg_bitrate {
	uint64_t head;
	uint32_t bitPerSecond;
};

struct v4l2_enccfg_qprange {
	uint64_t head;
	int32_t qpMin;
	int32_t qpMax;
};

struct v4l2_enccfg_bitratemode {
	uint64_t head;
	int32_t bitrateMode;

	int32_t tolMovingBitRate;
};

struct v4l2_enccfg_sliceinfo {
	uint64_t head;
	int32_t multislice_mode;
	int32_t sliceSize;
};

struct v4l2_enccfg_rcmode {
	uint64_t head;
	int32_t picRc;
	int32_t ctbRc;
};

struct v4l2_enccfg_qphdr {
	uint64_t head;
	int32_t qpHdr;
};

struct v4l2_enccfg_qphdrip {
	uint64_t head;
	int32_t qpHdrI;
	int32_t qpHdrP;
	int32_t qpHdrB;
};

struct v4l2_enccfg_rotation {
	uint64_t head;
	int32_t rotation;
};

struct v4l2_enccfg_gdrduration {
	uint64_t head;
	int32_t gdrDuration;
};

struct v4l2_enccfg_idrhdr {
	uint64_t head;
	uint32_t idrHdr;
};

struct v4l2_enccfg_entroypmode {
	uint64_t head;
	int32_t enableCabac;
};

struct v4l2_enccfg_cpbsize {
	uint64_t head;
	int32_t cpbSize;
};

struct v4l2_enccfg_trans8x8 {
	uint64_t head;
	uint32_t transform8x8Enable;
};

struct v4l2_enccfg_ctrintrapred {
	uint64_t head;
	uint32_t constrained_intra_pred_flag;
};

struct v4l2_enccfg_forceidr {
	uint64_t head;

};

struct v4l2_enccfg_roiinfo {
	uint64_t head;
	int32_t roiAreaEnable[VSI_V4L2_MAX_ROI_REGIONS];
	int32_t roiAreaTop[VSI_V4L2_MAX_ROI_REGIONS];
	int32_t roiAreaLeft[VSI_V4L2_MAX_ROI_REGIONS];
	int32_t roiAreaBottom[VSI_V4L2_MAX_ROI_REGIONS];
	int32_t roiAreaRight[VSI_V4L2_MAX_ROI_REGIONS];
	int32_t roiDeltaQp[VSI_V4L2_MAX_ROI_REGIONS];
	int32_t roiQp[VSI_V4L2_MAX_ROI_REGIONS];
};

struct v4l2_enccfg_ipcminfo {
	uint64_t head;
	int32_t pcm_loop_filter_disabled_flag;
	int32_t ipcmAreaEnable[VSI_V4L2_MAX_IPCM_REGIONS];
	int32_t ipcmAreaTop[VSI_V4L2_MAX_IPCM_REGIONS];
	int32_t ipcmAreaLeft[VSI_V4L2_MAX_IPCM_REGIONS];
	int32_t ipcmAreaBottom[VSI_V4L2_MAX_IPCM_REGIONS];
	int32_t ipcmAreaRight[VSI_V4L2_MAX_IPCM_REGIONS];
};

struct v4l2_enccfg_aspect {
	uint64_t head;
	int32_t enable;
	uint32_t sarWidth;
	uint32_t sarHeight;
};

struct v4l2_enccfg_srcinfo {
	uint64_t head;
	int32_t lumWidthSrc;
	int32_t lumHeightSrc;
	int32_t inputFormat;
};

struct v4l2_enccfg_codecfmt {
	uint64_t head;
	int32_t codecFormat;
};

struct v4l2_enccfg_vuiinfo {
	uint64_t head;
	uint32_t vuiVideoSignalTypePresentFlag;
	uint32_t vuiVideoFormat;
	int32_t videoRange;
	uint32_t vuiColorDescripPresentFlag;
	uint32_t vuiColorPrimaries;
	uint32_t vuiTransferCharacteristics;
	uint32_t vuiMatrixCoefficients;
	int32_t colorSpace;
};

struct v4l2_enccfg_jpgquality {
	uint64_t head;
	int32_t quality;
};

struct v4l2_enccfg_restartinterval {
	uint64_t head;
	int32_t restartInterval;
};

struct  v4l2_enccfg_skipmode {
	uint64_t head;
	int32_t pictureSkip;
};

struct  v4l2_enccfg_aud {
	uint64_t head;
	int32_t sendAud;
};

struct  v4l2_enccfg_loopfilter {
	uint64_t head;
	int32_t disableDeblockingFilter;
	int32_t tc_Offset;
	int32_t beta_Offset;
};

struct v4l2_enccfg_chromaqpoffset {
	uint64_t head;
	int32_t chroma_qp_offset;
};

struct v4l2_enccfg_Iqprange {
	uint64_t head;
	int32_t qpMinI;
	int32_t qpMaxI;
};

struct v4l2_enccfg_Pqprange {
	uint64_t head;
	int32_t qpMinPB;
	int32_t qpMaxPB;
};

struct v4l2_enccfg_MVrange {
	uint64_t head;
	int32_t meVertSearchRange;
};

struct v4l2_enccfg_headermode {
	uint64_t head;
	int32_t headermode;
};

struct v4l2_enccfg_gopcfg {
	uint64_t head;
	int32_t hierarchy_enable;
	int32_t hierarchy_codingtype;
	int32_t codinglayer;
	int32_t codinglayerqp[MAX_LAYER_V4L2];
};

struct v4l2_enccfg_vpxpartitions {
	uint64_t head;
	int32_t dctPartitions;
};

struct v4l2_enccfg_refno {
	uint64_t head;
	int32_t refFrameAmount;
};

struct v4l2_enccfg_vpxfilterlvl {
	uint64_t head;
	int32_t filterLevel;
};

struct v4l2_enccfg_vpxfiltersharp {
	uint64_t head;
	int32_t filterSharpness;
};

struct v4l2_enccfg_goldenperiod {
	uint64_t head;
	int32_t goldenPictureRate;
};

struct v4l2_enccfg_tier {
	uint64_t head;
	int32_t tier;
};

struct v4l2_enccfg_refresh {
	uint64_t head;
	int32_t refreshtype;
	int32_t intra_period;
};

struct v4l2_enccfg_temporalid {
	uint64_t head;
	int32_t temporalId;
};

struct v4l2_enccfg_strongsmooth {
	uint64_t head;
	uint32_t strong_intra_smoothing_enabled_flag;
};

struct v4l2_enccfg_tmvp {
	uint64_t head;
	int32_t enableTMVP;
};

struct v4l2_enccfg_startcode {
	uint64_t head;
	int32_t streamType;
};

struct v4l2_enccfg_resendSPSPPS {
	uint64_t head;
	int32_t resendSPSPPS;
};

struct v4l2_enccfg_jpgcodingmode {
	uint64_t head;
	int32_t codingMode;
};

struct v4l2_enccfg_securemode {
	uint64_t head;
	int32_t secureModeOn;
};

struct v4l2_enccfg_scaleoutput {
	uint64_t head;
	uint32_t scaleWidth;
	uint32_t scaleHeight;
	uint32_t scaleOutput;
	uint32_t scaleOutputFormat;
};

struct v4l2_enccfg_sliceencoding {
	uint64_t head;
	int32_t ctu_rows;
};

#define MAX_ENC_PARAM_SIZE	\
	sizeof(struct v4l2_enccfg_framerate) \
	+ sizeof(struct v4l2_enccfg_cropinfo) \
	+ sizeof(struct v4l2_enccfg_intrapicrate)\
	+ sizeof(struct v4l2_enccfg_gopsize) \
	+ sizeof(struct v4l2_enccfg_profile) \
	+ sizeof(struct v4l2_enccfg_level) \
	+ sizeof(struct v4l2_enccfg_bitrate) \
	+ sizeof(struct v4l2_enccfg_qprange) \
	+ sizeof(struct v4l2_enccfg_bitratemode) \
	+ sizeof(struct v4l2_enccfg_sliceinfo) \
	+ sizeof(struct v4l2_enccfg_rcmode) \
	+ sizeof(struct v4l2_enccfg_qphdr) \
	+ sizeof(struct v4l2_enccfg_qphdrip) \
	+ sizeof(struct v4l2_enccfg_rotation) \
	+ sizeof(struct v4l2_enccfg_gdrduration) \
	+ sizeof(struct v4l2_enccfg_idrhdr) \
	+ sizeof(struct v4l2_enccfg_entroypmode) \
	+ sizeof(struct v4l2_enccfg_cpbsize) \
	+ sizeof(struct v4l2_enccfg_trans8x8) \
	+ sizeof(struct v4l2_enccfg_ctrintrapred) \
	+ sizeof(struct v4l2_enccfg_forceidr) \
	+ sizeof(struct v4l2_enccfg_roiinfo) \
	+ sizeof(struct v4l2_enccfg_ipcminfo) \
	+ sizeof(struct v4l2_enccfg_aspect) \
	+ sizeof(struct v4l2_enccfg_srcinfo) \
	+ sizeof(struct v4l2_enccfg_codecfmt) \
	+ sizeof(struct v4l2_enccfg_vuiinfo) \
	+ sizeof(struct v4l2_enccfg_skipmode)	\
	+ sizeof(struct  v4l2_enccfg_aud)	\
	+ sizeof(struct v4l2_enccfg_loopfilter)		\
	+ sizeof(struct  v4l2_enccfg_chromaqpoffset)	\
	+ sizeof(struct v4l2_enccfg_Iqprange)	\
	+ sizeof(struct v4l2_enccfg_Pqprange)	\
	+ sizeof(struct v4l2_enccfg_MVrange)	\
	+ sizeof (struct v4l2_enccfg_headermode)	\
	+ sizeof (struct v4l2_enccfg_gopcfg)	\
	+ sizeof(struct v4l2_enccfg_vpxpartitions)	\
	+ sizeof(struct v4l2_enccfg_refno)	\
	+ sizeof(struct v4l2_enccfg_vpxfilterlvl)	\
	+ sizeof(struct v4l2_enccfg_vpxfiltersharp)	\
	+ sizeof(struct v4l2_enccfg_goldenperiod)	\
	+ sizeof(struct v4l2_enccfg_tier)	\
	+ sizeof(struct v4l2_enccfg_refresh)	\
	+ sizeof(struct v4l2_enccfg_temporalid)	\
	+ sizeof(struct v4l2_enccfg_strongsmooth)	\
	+ sizeof(struct v4l2_enccfg_tmvp)	\
	+ sizeof (struct v4l2_enccfg_startcode)	\
	+ sizeof(struct v4l2_enccfg_resendSPSPPS)	\
	+ sizeof(struct v4l2_enccfg_securemode)	\
	+ sizeof(struct v4l2_enccfg_scaleoutput)	\
	+ sizeof(struct v4l2_enccfg_sliceencoding)

typedef struct v4l2_daemon_enc_params {
	v4l2_daemon_enc_buffers io_buffer;
	uint32_t param_num;
	uint8_t paramlist[MAX_ENC_PARAM_SIZE];
}v4l2_daemon_enc_params;

struct v4l2_dec_sel_params {
  struct {
    uint32_t enabled;
    uint32_t set_by_user;
    uint32_t x;
    uint32_t y;
    uint32_t width;
    uint32_t height;
  } crop;
  struct {
    uint32_t enabled;
    uint32_t set_by_user;
    uint32_t width;
    uint32_t height;
  } scale;
};

struct v4l2_daemon_dec_framerate_params {
	uint64_t head;
	int32_t output_rate_numer;
	int32_t output_rate_denom;
	int32_t input_rate_numer;
	int32_t input_rate_denom;
};

typedef struct v4l2_daemon_dec_buffers {

  int32_t inbufidx;
  int32_t outbufidx;

  vpu_addr_t busInBuf;
  uint32_t inBufSize;
  int32_t inputFormat;
  int32_t srcwidth;
  int32_t srcheight;

  vpu_addr_t busOutBuf[MAX_PLANENO];
  int32_t OutBufSize[MAX_PLANENO];
  int32_t outBufFormat;
  int32_t output_width;
  int32_t output_height;
  int32_t output_wstride;
  int32_t output_hstride;
  int32_t outputPixelDepth;

  vpu_addr_t rfc_luma_offset;
  vpu_addr_t rfc_chroma_offset;

  struct v4l2_daemon_meta_params metabufinfo;
  uint32_t bytesused[MAX_PLANENO];
  uint64_t timestamp;

  int32_t no_reordering_decoding;
  int32_t securemode_on;
  int32_t usevb2mmap;
  uint32_t compressor_mode;
  uint32_t divx_version;

  int64_t addr_offset;
  struct v4l2_dec_sel_params sel_cfgs;
  struct v4l2_daemon_dec_framerate_params framerate_info;

  uint32_t outBufOffset[MAX_PLANENO];
} v4l2_daemon_dec_buffers;

typedef struct v4l2_daemon_dec_pp_cfg {
  uint32_t x;
  uint32_t y;
  uint32_t width;
  uint32_t height;
} v4l2_daemon_dec_pp_cfg;

typedef struct v4l2_vpu_hdr10_meta {
  unsigned int hasHdr10Meta;
  unsigned int redPrimary[2];
  unsigned int greenPrimary[2];
  unsigned int bluePrimary[2];
  unsigned int whitePoint[2];
  unsigned int maxMasteringLuminance;
  unsigned int minMasteringLuminance;
  unsigned int maxContentLightLevel;
  unsigned int maxFrameAverageLightLevel;
} v4l2_vpu_hdr10_meta;

typedef struct v4l2_daemon_dec_info {
  uint32_t frame_width;
  uint32_t frame_height;
  uint32_t bit_depth;
  struct {
    uint32_t left;
    uint32_t top;
    uint32_t width;
    uint32_t height;
  } visible_rect;
  uint32_t needed_dpb_nums;
  uint32_t pic_wstride;
  v4l2_daemon_dec_pp_cfg pp_params;
  uint32_t colour_description_present_flag;
  uint32_t matrix_coefficients;
  uint32_t colour_primaries;
  uint32_t transfer_characteristics;
  uint32_t video_range;
  vsi_v4l2dec_pixfmt src_pix_fmt;
  v4l2_vpu_hdr10_meta vpu_hdr10_meta;
  uint32_t sar_width;
  uint32_t sar_height;
} v4l2_daemon_dec_info;

typedef struct v4l2_daemon_extra_info {
  uint32_t offset[3];
  uint8_t bit_depth ;
  uint8_t is_interlaced;
  uint8_t fields_in_picture;
  uint8_t top_field_first;
  uint8_t height_align_factor;
  uint8_t compressed;
  uint8_t dec400_tile_mode[3];
} v4l2_daemon_extra_info;

typedef struct v4l2_daemon_pic_info {
  uint32_t width;
  uint32_t height;
  uint32_t crop_left;
  uint32_t crop_top;
  uint32_t crop_width;
  uint32_t crop_height;
  uint32_t pic_wstride;
  v4l2_daemon_extra_info extra_info;
} v4l2_daemon_pic_info;

struct v4l2_daemon_dec_resochange_params {
  v4l2_daemon_dec_buffers io_buffer;
  v4l2_daemon_dec_info dec_info;
};

struct v4l2_daemon_dec_pictureinfo_params {

  v4l2_daemon_pic_info pic_info;
};

typedef struct v4l2_daemon_dec_params {
  union {
    v4l2_daemon_dec_buffers io_buffer;
    struct v4l2_daemon_dec_resochange_params dec_info;
    struct v4l2_daemon_dec_pictureinfo_params pic_info;
  };

} v4l2_daemon_dec_params;

struct v4l2_daemon_vpp_buffers {
	int32_t inbufidx;
	int32_t outbufidx;
	int32_t usevb2mmap;

	int32_t lumWidthSrc;
	int32_t lumHeightSrc;
	int32_t lumWidthDst;
	int32_t lumHeightDst;
	int32_t srcFormat;
	int32_t dstFormat;

	vpu_addr_t srcbusLuma;
	int32_t srcbusLumaSize;
	vpu_addr_t srcbusChromaU;
	int32_t srcbusChromaUSize;
	vpu_addr_t srcbusChromaV;
	int32_t srcbusChromaVSize;

	vpu_addr_t dstbusLuma;
	int32_t dstbusLumaSize;
	vpu_addr_t dstbusChromaU;
	int32_t dstbusChromaUSize;
	vpu_addr_t dstbusChromaV;
	int32_t dstbusChromaVSize;

	uint32_t srcStride[3];
	uint32_t dstStride[3];

	struct v4l2_daemon_meta_params metabufinfo;

	int64_t addr_offset;
};

typedef struct v4l2_daemon_vpp_params {
	struct v4l2_daemon_vpp_buffers io_buffer;
	uint32_t param_num;
	uint8_t paramlist[MAX_ENC_PARAM_SIZE];
} v4l2_daemon_vpp_params;

typedef struct vsi_v4l2_msg_hdr {
  uint32_t size;
  int32_t error;
  uint64_t seq_id;
  uint64_t inst_id;
  v4l2_daemon_cmd_id cmd_id;
  v4l2_daemon_codec_fmt codec_fmt;
  uint32_t param_type;
} vsi_v4l2_msg_hdr;

typedef struct vsi_v4l2_msg {
  uint32_t size;
  int32_t error;
  uint64_t seq_id;
  uint64_t inst_id;
  v4l2_daemon_cmd_id cmd_id;
  v4l2_daemon_codec_fmt codec_fmt;
  uint32_t param_type;

  union {
    v4l2_daemon_enc_params enc_params;
    v4l2_daemon_dec_params dec_params;
	v4l2_daemon_vpp_params vpp_params;
  } params;
} vsi_v4l2_msg;

typedef struct vsi_v4l2_cmd {
  struct object_base base;
  vsi_v4l2_msg msg;
} vsi_v4l2_cmd;

#define MAX_PLANE_COUNT 4
typedef struct vsi_map_result {
  int32_t buf_fd;
  uint32_t buf_size;
  uint8_t *va;
  vpu_addr_t iova;
  uint32_t plane_offset[MAX_PLANE_COUNT];
  uint32_t plane_size[MAX_PLANE_COUNT];
  char* memUsageStr;
} vsi_map_result;

typedef void (*daemon_report_msg)(vsi_v4l2_msg *pmsg, void* context);
#ifdef BUILD_SHARED_LIB
void *get_inst_hash_table();
#endif

#ifdef __cplusplus
}
#endif
#endif
