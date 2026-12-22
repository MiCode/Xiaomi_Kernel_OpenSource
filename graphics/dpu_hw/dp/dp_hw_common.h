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

#ifndef _DP_HW_COMMON_H_
#define _DP_HW_COMMON_H_

#include "dpu_osal.h"

#ifdef __KERNEL__

#include <soc/xring/xr_usbdp_event.h>
#include <soc/xring/display/dp_audio_interface.h>

#else

struct dp_audio_fmt_info {
	uint32_t samp_rate;
	uint16_t bit_width;
	uint16_t ch_num;
};

enum dp_hpd_event {
	DP_HPD_EVENT_PLUG_OUT = 0,
	DP_HPD_EVENT_PLUG_IN,
	DP_HPD_EVENT_IRQ,
	DP_HPD_EVENT_MAX,
};

enum dp_orientation {
	DP_ORIENTATION_OBSERVE = 0,
	DP_ORIENTATION_RESERVE = 1,
	DP_ORIENTATION_MAX,
};

enum dp_combo_mode {
	DP_COMBO_MODE_DP2,
	DP_COMBO_MODE_DP4,
	DP_COMBO_MODE_MAX,
};

#endif

#define DP_MAX_STREAM_COUNT 4

/**
 * hardware restriction, max ipi clock is 208Mhz.
 * we use 4 pixel mode default, so max pixel clock of hardware restriction
 * is 208Mhz * 4 = 832Mhz
 *
 * DP specification designed restriction, max resolution is 4k@60hz.
 * max pixel clock for 4k@60hz in CTA-861-G is 594Mhz.
 *
 * here we use 594Mhz to limit DP video stream pixel clock.
 */
#define DP_MAX_IPI_CLK_KHZ                                  594000

#define BITS_MASK(bit_start, bit_num) \
	((BIT((bit_num)) - 1) << (bit_start))

#define MERGE_16(byte0, byte1) \
	((((uint32_t)(byte0) << 8) & 0xFF00) | ((uint32_t)(byte1) & 0xFF))

#define MERGE_32(byte0, byte1, byte2, byte3) \
	((((uint32_t)(byte0) << 24) & 0xFF000000) | \
	(((uint32_t)(byte1) << 16) & 0xFF0000) | \
	(((uint32_t)(byte2) << 8) & 0xFF00) | \
	((uint32_t)(byte3) & 0xFF))

#define DP_REG_READ DPU_REG_READ
#define DP_REG_WRITE(hw, offset, val) \
	DPU_REG_WRITE(hw, offset, val, true)
#define DP_BIT_WRITE(hw, offset, val, shift, len) \
	DPU_BIT_WRITE(hw, offset, val, shift, len, true)
#define DP_READ_POLL_TIMEOUT DPU_READ_POLL_TIMEOUT

enum dp_bpc {
	DP_BPC_6                       = 6,
	DP_BPC_8                       = 8,
	DP_BPC_10                      = 10,
	DP_BPC_12                      = 12,
	DP_BPC_16                      = 16,
};

#define DP_TIMING_POLARITY_ACTIVE_HIGH                  1
#define DP_TIMING_POLARITY_ACTIVE_LOW                   0
#define DP_TIMING_INTERLACED                            1
#define DP_TIMING_PROGRESSIVE                           0

#define SINK_DSC_CAP_SIZE                               0x10
#define SINK_IDENTITY_OFFSET                            0x8
#define SINK_BRAND_SIZE                                 4

#define edid_size(edid) ((edid->extensions + 1) * EDID_LENGTH)

struct dp_display_timing {
	uint8_t interlaced;
	uint8_t h_sync_polarity;
	uint16_t h_active;
	uint16_t h_front_porch;
	uint16_t h_sync_width;
	uint16_t h_back_porch;
	uint16_t h_blank;
	uint16_t h_total;
	uint8_t v_sync_polarity;
	uint16_t v_active;
	uint16_t v_front_porch;
	uint16_t v_sync_width;
	uint16_t v_back_porch;
	uint16_t v_blank;
	uint16_t v_total;
	uint32_t pixel_clock_khz;
	uint32_t fps_thousand;
	uint32_t color_depth;
	uint8_t bpc;
};

enum dp_video_stream_id {
	DP_VIDEO_STREAM_ID_0 = 0,
	DP_VIDEO_STREAM_ID_1 = 1,
	DP_VIDEO_STREAM_ID_2 = 2,
	DP_VIDEO_STREAM_ID_3 = 3,
};

enum dp_link_rate {
	DP_LINK_RATE_RBR          = 0,
	DP_LINK_RATE_HBR          = 1,
	DP_LINK_RATE_HBR2         = 2,
	DP_LINK_RATE_HBR3         = 3,
	DP_LINK_RATE_MAX          = 3,
};

enum dp_lane_count {
	DP_LANE_COUNT_1           = 1,
	DP_LANE_COUNT_2           = 2,
	DP_LANE_COUNT_4           = 4,
	DP_LANE_COUNT_MAX         = 4,
};

enum dp_custom_pattern {
	DP_CUSTOM_PATTERN_CUS,
	DP_CUSTOM_PATTERN_PLTPAT,
};

enum dp_test_tmg_mode {
	DP_TEST_TMG_RED = 1,
	DP_TEST_TMG_GREEN,
	DP_TEST_TMG_BLUE,
	DP_TEST_TMG_CUSTOM,
	DP_TEST_TMG_MAX
};

enum dp_test_vg_mode {
	DP_TEST_VG_COLOR_BAR = 1,
	DP_TEST_VG_RED,
	DP_TEST_VG_GREEN,
	DP_TEST_VG_BLUE,
	DP_TEST_VG_CHECKERBOARD,
	DP_TEST_VG_MAX
};

struct dp_tmg_debug_state {
	bool tmg_en;
	uint32_t underflow_frame_cnt;
	uint32_t underflow_cnt_per_frame;

	uint32_t raw;

	bool underflow_process_not_do;
	bool afifo_full;
	bool buf_memory_empty;
	bool obuf_shutdown;
	bool core_fm_timing_en;

	bool underflow_dbg_en;
	uint32_t v_state;
	uint32_t v_cnt;
	uint32_t h_state;
	uint32_t h_cnt;

	bool crc_dbg_en;
	uint64_t ipi_crc;

	bool obuf_en;
	bool obuf_empty;
	bool obuf_full;
	uint32_t obuf_sram;
};

#define DP_MAX_EXT_SDP_COUNT                  4
#define DP_SDP_PAYLOAD32_SIZE                 8

struct dp_sdp_packet {
	uint32_t line_number;
	uint32_t header;
	uint32_t payload[DP_SDP_PAYLOAD32_SIZE];
};

enum dp_sec_base {
	HSS1_CRG,
	HSS1_BUS,
	DP_SCTRL,
	LPIS_ACTRL
};

const static char *link_rate_str_table[] = {"1.62Gbps", "2.7Gbps", "5.4Gbps", "8.1Gbps"};

static inline const char *to_link_rate_str(enum dp_link_rate rate)
{
	if (rate >= DP_LINK_RATE_RBR && rate <= DP_LINK_RATE_HBR3)
		return link_rate_str_table[rate];
	else
		return "unknown rate";
}

#endif
