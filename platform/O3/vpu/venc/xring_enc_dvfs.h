/* SPDX-License-Identifier: GPL-2.0 */

#ifndef __XRING_ENC_DVFS_H__
#define __XRING_ENC_DVFS_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __KERNEL__
#include <linux/types.h>
#else
#include <stdint.h>
#include <stdbool.h>
#endif

enum XRingEncFormat {
  ENC_FORMAT_INVALID = 0,
  ENC_FORMAT_JPEG = 1,
  ENC_FORMAT_HEIF,
  ENC_FORMAT_H264,
  ENC_FORMAT_H265,
};

struct XRingEncFreq {
  enum XRingEncFormat format;
  uint32_t width;
  uint32_t height;
  uint32_t frame_rate;
  u8 boost_state;
};

#ifdef __cplusplus
}
#endif

#endif
