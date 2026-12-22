/* SPDX-License-Identifier: GPL-2.0 */

#ifndef __XRING_DEC_DVFS_H__
#define __XRING_DEC_DVFS_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __KERNEL__
#include <linux/types.h>
#else
#include <stdint.h>
#include <stdbool.h>
#endif

enum XRingDecFormat {
  DEC_FORMAT_INVALID = 0,
  DEC_FORMAT_JPEG = 1,
  DEC_FORMAT_HEIF,
  DEC_FORMAT_H264,
  DEC_FORMAT_H265,
  DEC_FORMAT_VP9,
  DEC_FORMAT_AV1,
  DEC_FORMAT_H266,
  DEC_FORMAT_MAX,
};

struct XRingDecPixelDensity {
  uint32_t width;
  uint32_t height;
  uint32_t frame_rate;
};

struct XRingDecFreq {
  u8 boost_state;
  u8 secure;
  enum XRingDecFormat format;
  struct XRingDecPixelDensity pixel_density;
  u32 bitrate;
};

#ifdef __cplusplus
}
#endif

#endif
