/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#ifndef _DPU_HW_DSC_OPS_H_
#define _DPU_HW_DSC_OPS_H_

#include "dpu_hw_common.h"
#include "dpu_hw_dsc_cfg.h"

#define DSC_VERSION_V11                0x11
#define DSC_VERSION_V12A               0x12
#define DSC_VERSION_MAJOR_V1           0x1
#define DSC_VERSION_MINOR_V1           0x1
#define DSC_VERSION_MINOR_V2A          0x2

/* bits per component */
enum dsc_bpc {
	DSC_INPUT_8BPC  = 8,
	DSC_INPUT_10BPC = 10,
	DSC_INPUT_12BPC = 12,
	DSC_INPUT_14BPC = 14, /* Valid MNR_VRE = 2 */
	DSC_INPUT_16BPC = 16, /* Valid MNR_VRE = 2 */
	DSC_INPUT_MAX
};

enum dsc_ack_trigger_mode {
	DSC_ACK_TRIG_BY_ECW = 0,
	DSC_ACK_TRIG_BY_INIT,
};

/**
 * dsc_parms - dsc parameters
 * @dsc_en: is dsc enable
 * @dsc_version_major: the dsc version info
 * @dsc_version_minor: the dsc version info
 * @pic_height: picture height
 * @pic_width: picture width
 * @slice_height: slice height
 * @slice_width: slice width
 * @bits_per_component: bits per component
 * @bits_per_pixel: bpp after dsc compression
 * @customized_pps_table: the customized pps table. pps table calculation will be by passed
 * if this customized pps table is setted.
 */
struct dsc_parms_priv {
	bool dsc_en;
	bool native_422_en;
	bool block_predication_en;

	uint8_t dsc_version_major;
	uint8_t dsc_version_minor;

	uint32_t pic_height;
	uint32_t pic_width;

	uint32_t slice_height;
	uint32_t slice_width;

	uint8_t bits_per_component;
	uint8_t bits_per_pixel;

	uint8_t line_buffer_depth;
	uint8_t slice_count;

	uint8_t *customized_pps_table;
};

#define SINK_DSC_CAP_BPCS_SIZE                     3
#define SINK_DSC_CAP_SLICE_COUNT_SIZE              10

/* the dsc parameters of sink device */
struct dsc_caps_sink {
	bool dsc_supported;
	uint16_t rate_buffer_size_kbytes;

	uint8_t dsc_version_minor;
	uint8_t dsc_version_major;

	uint32_t max_slice_width;
	/* supported slice_count is stored in @slice_counts in descending order */
	uint8_t slice_counts[SINK_DSC_CAP_SLICE_COUNT_SIZE];
	uint8_t slice_counts_size;

	uint8_t max_line_buffer_depth;
	bool block_predication_supported;

	uint8_t rgb_supported;

	/* supported bpc is stored in @bpcs in descending order */
	uint8_t bpcs[SINK_DSC_CAP_BPCS_SIZE];
	uint8_t bpcs_size;

	/* max decoding pixel rate per second for 4:4:4, in unit of MP/s */
	uint32_t throughput_0_MP;
};

#define SRC_DSC_CAP_BPCS_SIZE                     5

/**
 * source dsc parameters provide DSC module
 * it is the hardware restrictions and required to compared with dsc_params
 */
struct dsc_caps_src {
	uint8_t dsc_version_minor;
	uint8_t dsc_version_major;

	uint32_t max_line_buffer_depth;
	uint32_t max_pic_height;
	uint32_t max_pic_width;
	uint32_t max_slice_height;
	uint32_t max_slice_width;
	uint8_t max_slice_cnt;

	uint8_t native_422_supported;
	uint8_t native_420_supported;
	/* supported bpc is stored in @bpcs in descending order */
	uint8_t bpcs[SRC_DSC_CAP_BPCS_SIZE];
	uint8_t bpcs_size;
	uint8_t var_bit_rate_supported;
	uint8_t block_predication_supported;

	uint16_t rate_buffer_size_bytes;
};

void dpu_hw_dsc_enable(struct dpu_hw_blk *hw, struct dpu_dsc_config *dsc_config, bool dual_port);
void dpu_hw_dsc_disable(struct dpu_hw_blk *hw);
void dpu_hw_dsc_get_caps(struct dpu_hw_blk *hw, struct dsc_caps_src *caps_src);
void dpu_hw_dsc_height_set(struct dpu_hw_blk *hw, uint16_t height, bool dual_port);

void dpu_hw_dsc_convert_to_pps(struct dpu_dsc_config *dsc_cfg,
		uint8_t pps[DSC_PPS_TABLE_BYTES_SIZE]);

/**
 * trigger dsc ack during recovery
 * @param hw: dpu_hw_blk handle to the DPU HW
 * @param dual_port: true if dual port mode is enabled
 * @param trig_mode: trigger mode for dsc ack
 */
void dpu_hw_dsc_ack_trigger(struct dpu_hw_blk *hw, bool dual_port,
			enum dsc_ack_trigger_mode trig_mode);

#endif /* _DPU_HW_DSC_OPS_H_ */
