/* SPDX-License-Identifier: GPL-2.0  WITH Linux-syscall-note OR BSD-3-Clause */

#ifndef HANTRODEC_DEFS_H_
#define HANTRODEC_DEFS_H_

#define DWL_MPEG2_E      31
#define DWL_VC1_E        29
#define DWL_JPEG_E       21
#define DWL_HJPEG_E      22
#define DWL_VVC_E        17
#define DWL_AV1_E        16
#define DWL_MPEG4_E      26
#define DWL_H264_E       24
#define DWL_H264HIGH10_E 20
#define DWL_AVS2_E       18
#define DWL_AVS3_E       25
#define DWL_VP6_E        23
#define DWL_RV_E         26
#define DWL_VP8_E        23
#define DWL_VP7_E        24
#define DWL_WEBP_E       19
#define DWL_AVS_E        22
#define DWL_PP_E         31
#define DWL_HEVC_E       26
#define DWL_VP9_E        29

#define HANTRODEC_IRQ_STAT_DEC       1
#define HANTRODEC_IRQ_STAT_DEC_OFF   (HANTRODEC_IRQ_STAT_DEC * 4)
#define HANTRODEC_DEC_MODE           3
#define HANTRODEC_DEC_MODE_OFF       (HANTRODEC_DEC_MODE * 4)
#define BIGOCEAN_IRQ_STAT_DEC        2
#define BIGOCEAN_IRQ_STAT_DEC_OFF    (HANTRODEC_IRQ_STAT_DEC * 4)

#define HANTRODEC_SYNTH_CFG          50
#define HANTRODEC_SYNTH_CFG_OFF      (HANTRODEC_SYNTH_CFG * 4)
#define HANTRODEC_SYNTH_CFG_2        54
#define HANTRODEC_SYNTH_CFG_2_OFF    (HANTRODEC_SYNTH_CFG_2 * 4)
#define HANTRODEC_SYNTH_CFG_3        56
#define HANTRODEC_SYNTH_CFG_3_OFF    (HANTRODEC_SYNTH_CFG_3 * 4)
#define HANTRODECPP_CFG_STAT         260
#define HANTRODECPP_CFG_STAT_OFF     (HANTRODECPP_CFG_STAT * 4)

#define HANTRODEC_DEC_E              0x01
#define HANTRODEC_DEC_ABORT          0x20
#define HANTRODEC_DEC_IRQ_DISABLE    0x10
#define HANTRODEC_DEC_IRQ            0x100
#define HANTRODEC_DEC_TIMEOUT        0x40000

#define HANTRO_IRQ_STAT_DEC          1
#define HANTRO_IRQ_STAT_DEC_OFF      (HANTRO_IRQ_STAT_DEC * 4)

#define HANTRODEC_HW_BUILD_ID        309
#define HANTRODEC_HW_BUILD_ID_OFF    (HANTRODEC_HW_BUILD_ID * 4)

#endif
