// SPDX-License-Identifier: GPL-2.0-only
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

#include "dpu_osal.h"
#include "dsi_hw_phy.h"
#include "dsi_hw_phy_ops.h"
#include "dsi_phy_n3p_reg.h"


#define DIV_ROUND(a, b)        (((a) + ((b) / 2)) / (b))

#define PHY_T_DCO_MAX_100X         (477)    /* 4.77 * 100 */
#define PHY_LPTX_EN_DLY            (5)      /* 5 */
#define PHY_MULT_10X               (11)     /* 1.1 * 10 */
#define PHY_TLPX_MIN_1000X         (50000)  /* 50 * 1000 */
#define PHY_LPTX_IO_SR0_FAIL_DELAY_10X (125)    /* 12.5 * 10 */
#define PHY_T_ESC_100X             (5743)   /* 57.43ns, lptx 17.4M */
#define PHY_THS_EXIT               (100)
#define PHY_T3_PREAPRE_MIN         (38)
#define PHY_T3_PREAPRE_MAX         (95)
#define PHY_LP_FREQ_100X           (5743)   /* 57.43ns, lptx 17.4M */
#define PHY_T_DCO_CUSTOM_100X      (502)    /* 5.02ns */

struct phy_parameter {
	uint64_t t_dco_max_100x;
	uint64_t t_dco_custom_100x;
	uint64_t ui_10000x;
	uint64_t mult_10x;
	uint64_t tlpx_1000x;
	uint64_t wordclk_period_10000x;
	uint64_t cfgclk_period_1000x;
	uint64_t lptx_en_dly;
	uint64_t lptx_io_sr0_fall_dly_10x;
	uint64_t d2a_hstx_dly;
	uint64_t hs_exit;
	uint64_t t3_prepare_dco;
	uint64_t tlptxoverlap_reg;
	uint64_t tlp11init_dco_reg;
	uint64_t tlp11init_end_reg;
	uint64_t tlpx_dco_reg;
	uint64_t tclk_pre_reg;
	uint64_t hs_exit_reg;
	uint64_t t3prpr_dco_reg;

	uint64_t t_esc_100x;
	uint64_t hs_tx_nextgen_low_rate;
	uint64_t hs_tx_legacy_mode;
	uint64_t bus_width;
	uint64_t clk_lane;
	uint64_t loopback;

	bool hibernate_mode_en;
	bool deep_lp11_mode_en;
	uint8_t preamble_configuration;
};

static bool g_mipi_freq_hopping_switch = false;

static uint32_t eq_parm[16][4] = {
/* setr 00 */{2, 2, 2, 1},
/* setr 01 */{3, 2, 2, 1},
/* setr 02 */{3, 2, 2, 1},
/* setr 03 */{3, 2, 2, 1},
/* setr 04 */{3, 3, 2, 1},
/* setr 05 */{3, 3, 2, 1},
/* setr 06 */{3, 3, 2, 2},
/* setr 07 */{3, 3, 2, 2},
/* setr 08 */{4, 3, 2, 2},
/* setr 09 */{4, 3, 2, 2},
/* setr 10 */{4, 3, 2, 2},
/* setr 11 */{4, 3, 2, 2},
/* setr 12 */{4, 4, 3, 2},
/* setr 13 */{4, 4, 3, 2},
/* setr 14 */{4, 4, 3, 2},
/* setr 15 */{4, 4, 3, 2},
};

static void phy_parameter_asic(uint64_t lanerate, uint8_t phy_type, struct phy_parameter *phy)
{
	/* macro param */
	phy->t_dco_max_100x = PHY_T_DCO_MAX_100X;
	phy->t_esc_100x = PHY_T_ESC_100X;
	phy->t_dco_custom_100x = PHY_T_DCO_CUSTOM_100X;
	phy->mult_10x = PHY_MULT_10X;
	phy->lptx_en_dly = PHY_LPTX_EN_DLY;

	/* calc param */
	/* ui(ns) = 1000000000(ns) / lanerate(hz) */
	phy->ui_10000x = 10000LL * 1000000000LL / lanerate;

	phy->tlpx_1000x = PHY_TLPX_MIN_1000X;

	phy->wordclk_period_10000x =
			(phy_type == DSI_PHY_TYPE_CPHY) ? (phy->ui_10000x * 7) : (phy->ui_10000x * 8);

	/* cfg_clk is clk_ref_cdphy, 38.4Mhz */
	phy->cfgclk_period_1000x = 1000LL * 1000000000LL / 38400000;

	phy->lptx_io_sr0_fall_dly_10x = PHY_LPTX_IO_SR0_FAIL_DELAY_10X;

	phy->d2a_hstx_dly = (phy_type == DSI_PHY_TYPE_CPHY) ? 4 : 3;

	phy->hs_exit = PHY_THS_EXIT * phy->mult_10x / 10;

	phy->t3_prepare_dco =
			(PHY_T3_PREAPRE_MIN * 10 + ((PHY_T3_PREAPRE_MAX - PHY_T3_PREAPRE_MIN) * 10 / 2)) * phy->mult_10x / 100;

	phy->tlptxoverlap_reg = DIV_ROUND_UP((phy->lptx_en_dly * 100), phy->t_dco_max_100x);

	phy->tlp11init_dco_reg = DIV_ROUND_UP((5 * PHY_LP_FREQ_100X), PHY_T_DCO_MAX_100X) - 1;

	phy->tlp11init_end_reg = DIV_ROUND_UP((5 * PHY_LP_FREQ_100X), PHY_T_DCO_MAX_100X) - 1;

	phy->tlpx_dco_reg = DIV_ROUND_UP(phy->tlpx_1000x, (phy->t_dco_max_100x * 10)) - 1;

	phy->tclk_pre_reg = phy->d2a_hstx_dly;

	phy->hs_exit_reg = DIV_ROUND_UP((phy->hs_exit * 100), phy->t_dco_max_100x) - 1;

	phy->t3prpr_dco_reg =
			DIV_ROUND_UP((phy->t3_prepare_dco * 100 + phy->lptx_io_sr0_fall_dly_10x * 10),
			phy->t_dco_max_100x) - 1;

	phy->hs_tx_nextgen_low_rate = (lanerate <= PHY_DATA_RATE_200M) ? 1 : 0;

	phy->hs_tx_legacy_mode = 0;

	phy->bus_width = 1;  // ppi bus width, 0 means 8bit, 1 means 16bit

	phy->clk_lane = 2;

	phy->loopback = 0;

	phy->hibernate_mode_en = true;  // phy hibernate enable, not ctrl hibernate

	phy->deep_lp11_mode_en = true;

	phy->preamble_configuration = 0;

	DSI_DEBUG("lanerate = %llu\n", lanerate);
	DSI_DEBUG("phy_type = %d\n", phy_type);
	DSI_DEBUG("t_dco_max_100x = %llu\n", phy->t_dco_max_100x);
	DSI_DEBUG("t_dco_custom_100x = %llu\n", phy->t_dco_custom_100x);
	DSI_DEBUG("ui_10000x = %llu\n", phy->ui_10000x);
	DSI_DEBUG("mult_10x = %llu\n", phy->mult_10x);
	DSI_DEBUG("tlpx_1000x = %llu\n", phy->tlpx_1000x);
	DSI_DEBUG("wordclk_period_10000x = %llu\n", phy->wordclk_period_10000x);
	DSI_DEBUG("cfgclk_period_1000x = %llu\n", phy->cfgclk_period_1000x);
	DSI_DEBUG("lptx_en_dly = %llu\n", phy->lptx_en_dly);
	DSI_DEBUG("lptx_io_sr0_fall_dly_10x = %llu\n", phy->lptx_io_sr0_fall_dly_10x);
	DSI_DEBUG("d2a_hstx_dly = %llu\n", phy->d2a_hstx_dly);
	DSI_DEBUG("hs_exit = %llu\n", phy->hs_exit);
	DSI_DEBUG("t3_prepare_dco = %llu\n", phy->t3_prepare_dco);
	DSI_DEBUG("tlptxoverlap_reg = %llu\n", phy->tlptxoverlap_reg);
	DSI_DEBUG("tlp11init_dco_reg = %llu\n", phy->tlp11init_dco_reg);
	DSI_DEBUG("tlp11init_end_reg = %llu\n", phy->tlp11init_end_reg);
	DSI_DEBUG("tlpx_dco_reg = %llu\n", phy->tlpx_dco_reg);
	DSI_DEBUG("tclk_pre_reg = %llu\n", phy->tclk_pre_reg);
	DSI_DEBUG("hs_exit_reg = %llu\n", phy->hs_exit_reg);
	DSI_DEBUG("t3prpr_dco_reg = %llu\n", phy->t3prpr_dco_reg);
	DSI_DEBUG("t_esc_100x = %llu\n", phy->t_esc_100x);
	DSI_DEBUG("hs_tx_nextgen_low_rate = %llu\n", phy->hs_tx_nextgen_low_rate);
	DSI_DEBUG("hs_tx_legacy_mode = %llu\n", phy->hs_tx_legacy_mode);
	DSI_DEBUG("bus_width = %llu\n", phy->bus_width);
	DSI_DEBUG("clk_lane = %llu\n", phy->clk_lane);
	DSI_DEBUG("loopback = %llu\n", phy->loopback);
	DSI_DEBUG("hibernate_mode_en = %d\n", phy->hibernate_mode_en);
	DSI_DEBUG("deep_lp11_mode_en = %d\n", phy->deep_lp11_mode_en);
	DSI_DEBUG("preamble_configuration = %u\n", phy->preamble_configuration);
}

static inline uint8_t core_dig_anactrl_rw_common_anactrl_3__hibernate_dly(struct phy_parameter *phy)
{
	uint32_t value = 0, tmp = 0;

	if (phy->hibernate_mode_en || phy->deep_lp11_mode_en) {
		if (85 * phy->wordclk_period_10000x <= 6 * phy->cfgclk_period_1000x * 100) {
			value = 1;
		} else {
			tmp = DIV_ROUND_UP((85 * phy->wordclk_period_10000x - 6 * phy->cfgclk_period_1000x * 100), phy->cfgclk_period_1000x * 100);
			value = tmp > 1 ? tmp : 1;
		}
	} else {
		value =  4;
	}

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_anactrl_rw_common_anactrl_4__lptx_pullup_en_cntr_dly(struct phy_parameter *phy)
{
	uint32_t value = 0;

	if (phy->deep_lp11_mode_en)
		value = DIV_ROUND_UP(2000 * 1000, phy->cfgclk_period_1000x) + 4;
	else
		value = 110;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint8_t core_dig_anactrl_rw_common_anactrl_3__hstx_div_en_cntr_dly(struct phy_parameter *phy)
{
	uint32_t value = 0;

	if (phy->deep_lp11_mode_en)
		value = DIV_ROUND_UP(100 * 1000, phy->cfgclk_period_1000x) + 1;
	else
		value = 4;

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}


static inline uint8_t core_dig_dlane_clk_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	value = DIV_ROUND_UP(phy->lptx_en_dly * 100, phy->t_dco_max_100x);

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	value = DIV_ROUND_UP(5 * phy->t_esc_100x, phy->t_dco_max_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	if (phy->hs_tx_nextgen_low_rate == 0)
		value = DIV_ROUND_UP((phy->tlpx_1000x * phy->mult_10x),  (phy->t_dco_max_100x * 100)) - 1;
	else
		value = DIV_ROUND_UP(
				(DIV_ROUND_UP(phy->tlpx_1000x * phy->mult_10x, phy->wordclk_period_10000x) + 1) * phy->wordclk_period_10000x,
				phy->t_dco_max_100x * 100) + 26;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;
	uint32_t clk_prepare = DIV_ROUND((38 * 10 + ((95 - 38) * 10 / 2)) * phy->mult_10x, 100);

	DSI_DEBUG("clk_prepare = %u, %llu, %llu\n",
		clk_prepare,
		clk_prepare * 100 + phy->lptx_io_sr0_fall_dly_10x * 10,
		DIV_ROUND_UP((clk_prepare * 100 + phy->lptx_io_sr0_fall_dly_10x * 10), phy->t_dco_custom_100x)
		);

	if (phy->hs_tx_nextgen_low_rate == 0)
		value = DIV_ROUND_UP((clk_prepare * 100 + phy->lptx_io_sr0_fall_dly_10x * 10), phy->t_dco_custom_100x) - 1;
	else
		value = DIV_ROUND_UP(((clk_prepare * 10 + phy->lptx_io_sr0_fall_dly_10x) * 10), phy->t_dco_custom_100x) - 2;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_1__hs_tx_1_thszero_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;
	uint32_t clk_prepare = DIV_ROUND((38 * 10 + ((95 - 38) * 10 / 2)) * phy->mult_10x, 100);
	uint32_t clk_zero = DIV_ROUND((300 - clk_prepare) * phy->mult_10x, 10);

	if (phy->hs_tx_legacy_mode == 0)
		value = DIV_ROUND_UP(clk_zero * 10000, phy->wordclk_period_10000x) - 1;
	else
		value = DIV_ROUND_UP(
				phy->tlpx_1000x * phy->mult_10x + clk_prepare * 10000 + clk_zero * 10000 + 5 * phy->t_dco_max_100x * 100 - 3 * phy->wordclk_period_10000x,
				phy->wordclk_period_10000x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_2__hs_tx_2_tclkpre_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	if (phy->hs_tx_nextgen_low_rate == 1)
		/* in COSIM the propagation to ana cuts the tclkpre too short in comparison with clkpredone signal that triggers data lines */
		value = phy->d2a_hstx_dly + 1;
	else
		value = phy->d2a_hstx_dly;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_0__hs_tx_0_thstrail_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;
	uint32_t clk_trail = DIV_ROUND(60 * 10000 + (105 * 10000 + 12 * phy->ui_10000x - 60 * 10000) / 2, 10000);

	/* Removing 1 cycle of HS-Trail to solve EOT extra time when in low datarates (wclk resolution is worse) */
	value = DIV_ROUND_UP(clk_trail * 10000, phy->wordclk_period_10000x) - 1 + phy->d2a_hstx_dly - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;
	uint32_t clk_trail = DIV_ROUND(60 * 10000 + (105 * 10000 + 12 * phy->ui_10000x - 60 * 10000) / 2, 10000);

	DSI_DEBUG("clk_trail = %u\n", clk_trail);

	if (phy->hs_tx_nextgen_low_rate == 0)
		value = DIV_ROUND((phy->d2a_hstx_dly * phy->wordclk_period_10000x + clk_trail * 10000 -
			phy->wordclk_period_10000x - 4 * phy->t_dco_max_100x * 100) /
			phy->t_dco_max_100x, 100) - 1;
	else
		value = DIV_ROUND_UP(
				(clk_trail * 10000 / phy->wordclk_period_10000x + phy->d2a_hstx_dly - 2) *
					phy->wordclk_period_10000x,
				phy->t_dco_max_100x * 100) + 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_8__hs_tx_8_tclkpost_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;
	uint32_t clk_post = DIV_ROUND((60 * 10000 + 52 * phy->ui_10000x) * phy->mult_10x, 100000);

	value =  DIV_ROUND_UP(clk_post * 10000, phy->wordclk_period_10000x) - 3;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	value = DIV_ROUND_UP(5 * phy->t_esc_100x, phy->t_dco_max_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;
	uint32_t hs_exit = DIV_ROUND(100 * phy->mult_10x, 10);

	value = DIV_ROUND_UP(hs_exit * 100, phy->t_dco_max_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t ppi_rw_txhs_cfg_2__txreadyhs_counter_val_dphy(struct phy_parameter *phy)
{
	uint32_t value = 0;
	uint32_t t_symbolclkhs_10000x;
	uint32_t t_lpx_symclk;
	uint32_t t_hs_prepare_int;
	uint32_t t_hs_prepare;
	uint32_t t_hs_zero_int;
	uint32_t t_hs_zero;
	uint32_t t_cycle_wc;

	switch (phy->bus_width) {
	case 0:
		t_symbolclkhs_10000x = phy->wordclk_period_10000x;
		break;
	case 1:
		t_symbolclkhs_10000x = phy->wordclk_period_10000x * 2;
		break;
	case 2:
		t_symbolclkhs_10000x = phy->wordclk_period_10000x * 4;
		break;
	default:
		t_symbolclkhs_10000x = phy->wordclk_period_10000x;
	}

	if (phy->bus_width == 0)
		t_cycle_wc = 1;
	else
		t_cycle_wc = 0;

	t_lpx_symclk = DIV_ROUND_UP(phy->tlpx_1000x * phy->mult_10x, t_symbolclkhs_10000x);

	t_hs_prepare_int = DIV_ROUND((40 * 100000 + 4 * phy->ui_10000x * 10) +
			(((85 * 10000 + 6 * phy->ui_10000x) - (40 * 10000 + 4 * phy->ui_10000x))
			/ 2) * phy->mult_10x, 100000);
	t_hs_prepare = DIV_ROUND_UP((t_hs_prepare_int * 10000 + phy->lptx_io_sr0_fall_dly_10x * 1000), t_symbolclkhs_10000x);

	t_hs_zero_int = DIV_ROUND(
			145 * 10000 + 10 * phy->ui_10000x - t_hs_prepare_int * 10000 + 125000,
			10000); // Adding delay
	t_hs_zero = DIV_ROUND_UP(t_hs_zero_int * 10000, t_symbolclkhs_10000x);

	DSI_DEBUG("t_symbolclkhs_10000x %u, t_cycle_wc %u, t_lpx_symclk %u, "
			"t_hs_prepare_int %u, t_hs_prepare %u, t_hs_zero_int %u, t_hs_zero %u\n",
			t_symbolclkhs_10000x, t_cycle_wc, t_lpx_symclk, t_hs_prepare_int, t_hs_prepare,
			t_hs_zero_int, t_hs_zero);

	/* 1 cycle to account for skew + 1 cycle to account for HM FSM state transition */
	value = 1 + t_cycle_wc + t_lpx_symclk + t_hs_prepare + t_hs_zero;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t ppi_rw_txhs_cfg_3__txreadyhs_counter_dphy_clklane_predone(struct phy_parameter *phy)
{
	uint32_t value;
	uint64_t t_symbolclkhs_10000x;
	uint64_t t_lpx_symclk;
	uint64_t t_clk_prepare_int;
	uint64_t t_clk_prepare;
	uint64_t t_clk_zero_int;
	uint64_t t_clk_zero;
	uint64_t t_cycle_wc;
	uint64_t t_clk_zero_sync_delay;

	switch (phy->bus_width) {
	case 0:
		t_symbolclkhs_10000x = phy->wordclk_period_10000x;
		break;
	case 1:
		t_symbolclkhs_10000x = phy->wordclk_period_10000x * 2;
		break;
	case 2:
		t_symbolclkhs_10000x = phy->wordclk_period_10000x * 4;
		break;
	default:
		t_symbolclkhs_10000x = phy->wordclk_period_10000x;
	}

	if (phy->bus_width == 0)
		t_cycle_wc = 1;
	else
		t_cycle_wc = 0;

	t_lpx_symclk = DIV_ROUND_UP((phy->tlpx_1000x * phy->mult_10x), (t_symbolclkhs_10000x));

	t_clk_prepare_int = DIV_ROUND((38 * 10 + ((95 - 38) * 10 / 2)) * phy->mult_10x, 100);
	t_clk_prepare = DIV_ROUND_UP((t_clk_prepare_int * 10000 + phy->lptx_io_sr0_fall_dly_10x * 1000), t_symbolclkhs_10000x);

	t_clk_zero_int = DIV_ROUND((300 - t_clk_prepare_int) * phy->mult_10x, 10);
	t_clk_zero = DIV_ROUND_UP(t_clk_zero_int * 10000, t_symbolclkhs_10000x) + 1;
	t_clk_zero_sync_delay = DIV_ROUND_UP(3 * phy->wordclk_period_10000x, t_symbolclkhs_10000x);

	DSI_DEBUG("t_symbolclkhs_10000x %llu, t_cycle_wc %llu, t_lpx_symclk %llu, t_clk_prepare_int %llu, "
			"t_clk_prepare %llu, t_clk_zero_int %llu, t_clk_zero %llu, t_clk_zero_sync_delay %llu\n",
			t_symbolclkhs_10000x, t_cycle_wc, t_lpx_symclk, t_clk_prepare_int,
			t_clk_prepare, t_clk_zero_int, t_clk_zero, t_clk_zero_sync_delay);

	value = t_cycle_wc + t_lpx_symclk + t_clk_prepare + t_clk_zero + t_clk_zero_sync_delay + phy->d2a_hstx_dly;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_14__hs_tx_14_thsprepare_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;
	uint32_t clk_prepare = DIV_ROUND((38 * 10 + (95 - 38) * 10 / 2) * phy->mult_10x, 100);

	value = DIV_ROUND_UP((clk_prepare * 10 + phy->lptx_io_sr0_fall_dly_10x) * 1000,
			phy->wordclk_period_10000x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_15__hs_tx_15_tlpx_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	value = DIV_ROUND_UP(phy->tlpx_1000x * phy->mult_10x, phy->wordclk_period_10000x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint8_t core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	value = DIV_ROUND_UP(40 * 10000, phy->wordclk_period_10000x) + 1;

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint8_t core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	value = DIV_ROUND_UP(phy->lptx_en_dly * 10000, phy->wordclk_period_10000x);

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_clk_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	if (DIV_ROUND_UP(phy->lptx_io_sr0_fall_dly_10x * 1000, phy->wordclk_period_10000x) >
			DIV_ROUND_UP(3 * phy->t_esc_100x * 100, phy->wordclk_period_10000x))
		value = DIV_ROUND_UP(phy->lptx_io_sr0_fall_dly_10x * 1000, phy->wordclk_period_10000x);
	else
		value = DIV_ROUND_UP(3 * phy->t_esc_100x * 100, phy->wordclk_period_10000x);

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint8_t core_dig_ioctrl_rw_afe_lane1_ctrl_2_3__oa_lane1_hstx_sel_phase0(struct phy_parameter *phy)
{
	return phy->clk_lane == 1 ? 0 : 1;
}

static inline uint8_t core_dig_ioctrl_rw_afe_lane2_ctrl_2_3__oa_lane2_hstx_sel_phase0(struct phy_parameter *phy)
{
	return phy->clk_lane == 2 ? 0 : 1;
}

static inline uint8_t core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	value = DIV_ROUND_UP(phy->lptx_en_dly * 100, phy->t_dco_max_100x);

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	value = DIV_ROUND_UP(5 * phy->t_esc_100x, phy->t_dco_max_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	if (phy->hs_tx_nextgen_low_rate == 0)
		value = DIV_ROUND_UP(phy->tlpx_1000x * phy->mult_10x, phy->t_dco_max_100x * 100) - 1;
	else
		value = DIV_ROUND_UP(
				((DIV_ROUND_UP(phy->tlpx_1000x * phy->mult_10x, phy->wordclk_period_10000x) + 1) * phy->wordclk_period_10000x),
				phy->t_dco_max_100x * 100) + 13;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(struct phy_parameter *phy)
{
	uint32_t value = 0;

	uint32_t hs_prepare_dco = DIV_ROUND((40 * 10000 + 4 * phy->ui_10000x) * 10 +
			(((85 * 10000 + 6 * phy->ui_10000x) - (40 * 10000 + 4 * phy->ui_10000x)) / 2)
			* phy->mult_10x, 100000);

	DSI_DEBUG("hs_prepare_dco = %u\n", hs_prepare_dco);

	if (phy->hs_tx_nextgen_low_rate == 0)
		value = DIV_ROUND_UP(
				DIV_ROUND_UP((hs_prepare_dco * 10000 + phy->lptx_io_sr0_fall_dly_10x * 1000),
				phy->wordclk_period_10000x) * phy->wordclk_period_10000x,
				phy->t_dco_custom_100x * 100) - 2;
	else
		value = DIV_ROUND_UP((hs_prepare_dco * 100 + phy->lptx_io_sr0_fall_dly_10x * 10),
				phy->t_dco_custom_100x) - 2;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(struct phy_parameter *phy)
{
	uint32_t hs_prepare_dco = DIV_ROUND((40 * 100000 + 4 * phy->ui_10000x * 10) +
			(((85 * 10000 + 6 * phy->ui_10000x) - (40 * 10000 + 4 * phy->ui_10000x)) / 2) * phy->mult_10x, 100000);
	uint32_t hs_zero = DIV_ROUND((145 * 10000 + 10 * phy->ui_10000x) - hs_prepare_dco * 10000 + 125000, 10000); // Adding delay
	uint32_t loopback_delay_10000x;
	uint16_t hs_zero_int;

	if (phy->loopback == 0)
		loopback_delay_10000x = 0;
	else
		loopback_delay_10000x = 6 * phy->t_dco_max_100x * 100 - 3 * phy->wordclk_period_10000x;

	DSI_DEBUG("hs_prepare_dco %u, hs_zero %u, loopback_delay_10000x %u\n",
			hs_prepare_dco, hs_zero, loopback_delay_10000x);

	if (phy->hs_tx_legacy_mode == 0)
		if (phy->loopback == 1)
			if (phy->hs_tx_nextgen_low_rate == 0)
				/* extra dco cycle for higher datarates due to possible metastability delay (hsactiverx) */
				hs_zero_int = DIV_ROUND_UP((hs_zero * 10000 + phy->t_dco_max_100x * 100), phy->wordclk_period_10000x);
			else
				/* no "- 1" to include possible metastability cycle */
				hs_zero_int = DIV_ROUND_UP(hs_zero * 10000, phy->wordclk_period_10000x);
		else
			hs_zero_int = DIV_ROUND_UP(hs_zero * 10000, phy->wordclk_period_10000x) - 1;
	else
		hs_zero_int = DIV_ROUND_UP((hs_zero * 10000 + phy->tlpx_1000x * phy->mult_10x +
				hs_prepare_dco * 10000 + 5 * phy->t_dco_max_100x * 100 -
				3 * phy->wordclk_period_10000x + loopback_delay_10000x),
				phy->wordclk_period_10000x) - 1;

	if (hs_zero_int > 0xffff)
		DSI_ERROR("cal error, hs_zero_int 0x%x\n", hs_zero_int);

	return hs_zero_int;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_0__hs_tx_0_thstrail_reg(struct phy_parameter *phy)
{
	uint64_t t_hs_trail_10000x = (8 * phy->ui_10000x > 60 * 10000 + 4 * phy->ui_10000x) ?
			8 * phy->ui_10000x : 60 * 10000 + 4 * phy->ui_10000x;
	uint64_t t_eot_10000x = 105 * 10000 + 12 * phy->ui_10000x;
	uint64_t hs_trail = DIV_ROUND(t_hs_trail_10000x + (t_eot_10000x - t_hs_trail_10000x) / 2, 10000) - 10;
	uint32_t value = 0;

	DSI_DEBUG("t_hs_trail_10000x %llu, t_eot_10000x %llu, hs_trail %llu\n",
			t_hs_trail_10000x, t_eot_10000x, hs_trail);

	value = DIV_ROUND_UP(hs_trail * 10000, phy->wordclk_period_10000x) - 1 + phy->d2a_hstx_dly;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(struct phy_parameter *phy)
{
	uint64_t t_hs_trail_10000x = (8 * phy->ui_10000x > 60 * 10000 + 4 * phy->ui_10000x) ?
			8 * phy->ui_10000x : 60 * 10000 + 4 * phy->ui_10000x;
	uint64_t t_eot_10000x = 105 * 10000 + 12 * phy->ui_10000x;
	uint64_t hs_trail = DIV_ROUND(t_hs_trail_10000x + (t_eot_10000x - t_hs_trail_10000x) / 2, 10000) - 10;
	uint32_t hs_trail_reg;

	DSI_DEBUG("t_hs_trail_10000x %llu, t_eot_10000x %llu, hs_trail %llu\n",
			t_hs_trail_10000x, t_eot_10000x, hs_trail);

	if (phy->hs_tx_nextgen_low_rate == 0)
		hs_trail_reg = DIV_ROUND((phy->d2a_hstx_dly * phy->wordclk_period_10000x +
				hs_trail * 10000 - phy->wordclk_period_10000x - 4 * phy->t_dco_max_100x * 100)
				/ phy->t_dco_max_100x, 100) - 1;
	else
		hs_trail_reg = DIV_ROUND_UP(
				(DIV_ROUND_UP(hs_trail * 10000, phy->wordclk_period_10000x) + phy->d2a_hstx_dly) * phy->wordclk_period_10000x,
				phy->t_dco_max_100x * 100) - 10;

	if (hs_trail_reg > 0xffff)
		DSI_ERROR("cal error, hs_trail_reg 0x%x\n", hs_trail_reg);

	return hs_trail_reg;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(5 * phy->t_esc_100x, phy->t_dco_max_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(struct phy_parameter *phy)
{
	uint32_t value;

	uint32_t hs_exit = DIV_ROUND(100 * phy->mult_10x, 10);

	value = DIV_ROUND_UP(hs_exit * 100, phy->t_dco_max_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(struct phy_parameter *phy)
{
	uint32_t value;

	uint32_t hs_prepare = DIV_ROUND((40 * 10000 + 4 * phy->ui_10000x) * 10 +
			(((85 * 10000 + 6 * phy->ui_10000x) - (40 * 10000 + 4 * phy->ui_10000x)) / 2)
			* phy->mult_10x, 100000);

	value = DIV_ROUND_UP(hs_prepare * 10000 + phy->lptx_io_sr0_fall_dly_10x * 1000, phy->wordclk_period_10000x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(phy->tlpx_1000x * phy->mult_10x, phy->wordclk_period_10000x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint8_t core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(40 * 10000, phy->wordclk_period_10000x) + 1;

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint8_t core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(phy->lptx_en_dly * 10000, phy->wordclk_period_10000x);

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_dlane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(struct phy_parameter *phy)
{
	uint32_t value;

	if (DIV_ROUND_UP(phy->lptx_io_sr0_fall_dly_10x * 1000, phy->wordclk_period_10000x) >
			DIV_ROUND_UP(3 * phy->t_esc_100x * 100, phy->wordclk_period_10000x))
		value = DIV_ROUND_UP(phy->lptx_io_sr0_fall_dly_10x * 1000, phy->wordclk_period_10000x);
	else
		value = DIV_ROUND_UP(3 * phy->t_esc_100x * 100, phy->wordclk_period_10000x);

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_0__hs_tx_0_thsexit_dco_reg(struct phy_parameter *phy)
{
	uint32_t value;
	uint32_t hs_exit = DIV_ROUND(100 * phy->mult_10x, 10);

	value = DIV_ROUND_UP(hs_exit * 100, phy->t_dco_max_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint8_t core_dig_clane_X_rw_hs_tx_13__hs_tx_13_tlptxoverlap_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(phy->lptx_en_dly * 100, phy->t_dco_max_100x);

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_12__hs_tx_12_tlp11init_dco_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(5 * phy->t_esc_100x, phy->t_dco_max_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_11__hs_tx_11_tlpx_dco_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(phy->tlpx_1000x * phy->mult_10x, phy->t_dco_max_100x * 100) + 60;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_7__hs_tx_7_t3prpr_dco_reg(struct phy_parameter *phy)
{
	uint32_t value;
	uint32_t t3_prepare_dco = DIV_ROUND((38 * 10 + ((95 - 38) * 10 / 2)) * phy->mult_10x, 100);

	value = DIV_ROUND_UP(t3_prepare_dco * 100 + phy->lptx_io_sr0_fall_dly_10x * 10, phy->t_dco_custom_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_10__hs_tx_10_tprebegin_reg(struct phy_parameter *phy)
{
	uint32_t t3_prepare_dco = DIV_ROUND((38 * 10 + ((95 - 38) * 10 / 2)) * phy->mult_10x, 100);
	uint32_t t3_prebegin = DIV_ROUND((7 * 10 + ((448 - 7) * 10 / 2)) * phy->ui_10000x, 100000);
	uint32_t t3_prebegin_int;

	if (phy->hs_tx_legacy_mode == 0)
		t3_prebegin_int = DIV_ROUND_UP(t3_prebegin * 10000, phy->wordclk_period_10000x) - 1;
	else
		t3_prebegin_int = DIV_ROUND_UP((phy->tlpx_1000x * phy->mult_10x +
				t3_prepare_dco * 10000 + t3_prebegin * 10000 +
				5 * phy->t_dco_max_100x * 100 - 3 * phy->wordclk_period_10000x),
				phy->wordclk_period_10000x) - 1;

	if (t3_prebegin_int > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", t3_prebegin_int);

	return t3_prebegin_int;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_1__hs_tx_1_tpost_reg(struct phy_parameter *phy)
{
	uint32_t t3_post;
	uint32_t value;

	if (phy->loopback == 0)
		t3_post = DIV_ROUND((7 * 10 + (224 - 7) * 10 / 2) * phy->ui_10000x, 100000);
	else
		t3_post = DIV_ROUND((7 + 224) * phy->ui_10000x, 10000);

	value = DIV_ROUND_UP(t3_post * 10000, phy->wordclk_period_10000x) - 1 + phy->d2a_hstx_dly;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_2__hs_tx_2_tcalpreamble_reg(struct phy_parameter *phy)
{
	uint32_t t3_calpreamble = DIV_ROUND((7 * 10 + (256 * 7 - 7) * 10 / 2) * phy->ui_10000x, 100000);
	uint32_t t3_calpreamble_int;

	if (phy->hs_tx_legacy_mode == 0)
		t3_calpreamble_int = DIV_ROUND_UP(t3_calpreamble * 10000, phy->wordclk_period_10000x) - 1;
	else
		t3_calpreamble_int = DIV_ROUND_UP((phy->tlpx_1000x * phy->mult_10x +
				phy->t3_prepare_dco * 10000 + t3_calpreamble * 10000 +
				5 * phy->t_dco_max_100x * 100 - 3 * phy->wordclk_period_10000x),
				phy->wordclk_period_10000x) - 1;

	if (t3_calpreamble_int > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", t3_calpreamble_int);

	return t3_calpreamble_int;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_8__hs_tx_8_tlp11end_dco_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(5 * phy->t_esc_100x, phy->t_dco_max_100x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_9__hs_tx_9_t3post_dco_reg(struct phy_parameter *phy)
{
	uint32_t value;
	uint32_t t3_post;
	uint32_t t3_post_reg;

	if (phy->loopback == 0)
		t3_post = DIV_ROUND((7 * 10 + (224 - 7) * 10 / 2) * phy->ui_10000x, 100000);
	else
		t3_post = DIV_ROUND((7 + 224) * phy->ui_10000x, 10000);

	t3_post_reg = DIV_ROUND_UP(t3_post * 10000, phy->wordclk_period_10000x) - 1 + phy->d2a_hstx_dly;

	if ((DIV_ROUND(((t3_post_reg + 1) * phy->wordclk_period_10000x -
				phy->wordclk_period_10000x - 3 * phy->t_dco_max_100x * 100),
				phy->t_dco_max_100x * 100) - 1) < 8)
		value = 8;
	else
		value = DIV_ROUND(((t3_post_reg + 1) * phy->wordclk_period_10000x -
				phy->wordclk_period_10000x - 3 * phy->t_dco_max_100x * 100),
				phy->t_dco_max_100x * 100) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_14__hs_tx_14_tlpx_wck_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(phy->tlpx_1000x * phy->mult_10x, phy->wordclk_period_10000x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_15__hs_tx_15_t3prpr_wck_reg(struct phy_parameter *phy)
{
	uint32_t value;
	uint32_t t3_prepare = DIV_ROUND((38 * 10 + ((95 - 38) * 10 / 2)) * phy->mult_10x, 100);

	value = DIV_ROUND_UP(t3_prepare * 10000 + phy->lptx_io_sr0_fall_dly_10x * 1000,
			phy->wordclk_period_10000x) - 1;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint8_t core_dig_clane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(struct phy_parameter *phy)
{
	uint32_t value;

	/* Adding 1 cycle to cause difference between lptx_en and lptx_din on low datarates */
	value = DIV_ROUND_UP(40 * 10000, phy->wordclk_period_10000x) + 1;

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(struct phy_parameter *phy)
{
	uint32_t value;

	value = DIV_ROUND_UP(phy->lptx_en_dly * 10000, phy->wordclk_period_10000x);

	if (value > 0xff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t core_dig_clane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(struct phy_parameter *phy)
{
	uint32_t value;

	if(DIV_ROUND_UP(phy->lptx_io_sr0_fall_dly_10x * 1000, phy->wordclk_period_10000x) >
			DIV_ROUND_UP(3 * phy->t_esc_100x * 100, phy->wordclk_period_10000x))
		value = DIV_ROUND_UP(phy->lptx_io_sr0_fall_dly_10x * 1000, phy->wordclk_period_10000x);
	else
		value = DIV_ROUND_UP(3 * phy->t_esc_100x * 100, phy->wordclk_period_10000x);

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static inline uint16_t ppi_rw_txhs_cfg_1__txreadyhs_counter_val_cphy(struct phy_parameter *phy)
{
	uint32_t txpreamble;
	uint32_t txpreamble_symclk;
	uint32_t t3_prepare_symclk;
	uint32_t t3_prepare;
	uint32_t t_lpx_symclk;
	uint32_t t_symbolclkhs_10000x;
	uint32_t preamble_configuration = 0;
	uint32_t value;

	switch (phy->bus_width) {
		case 1:
			t_symbolclkhs_10000x = phy->wordclk_period_10000x;
			break;
		case 2:
			t_symbolclkhs_10000x = phy->wordclk_period_10000x * 2;
			break;
		default:
			t_symbolclkhs_10000x = phy->wordclk_period_10000x;
			break;
	}

	t3_prepare = DIV_ROUND((38 * 10 + ((95 - 38) * 10 / 2)) * phy->mult_10x, 100);
	t3_prepare_symclk = DIV_ROUND_UP(t3_prepare * 10000 + phy->lptx_io_sr0_fall_dly_10x * 1000,
			t_symbolclkhs_10000x);

	t_lpx_symclk = DIV_ROUND_UP(phy->tlpx_1000x * phy->mult_10x, t_symbolclkhs_10000x);

	switch (preamble_configuration) {
		case 0:
			txpreamble = DIV_ROUND((7 * 10 + ((448 - 7) * 10 / 2)) * phy->ui_10000x, 100000);
			break;
		case 1:
			txpreamble = DIV_ROUND((7 * 10 + ((448 - 7) * 10 / 2)) * phy->ui_10000x, 100000);
			break;
		case 2:
			txpreamble = DIV_ROUND((7 * 10 + ((256 * 7 - 7) * 10 / 2)) * phy->ui_10000x, 100000);
			break;
		default:
			txpreamble = 0;
			break;
	}

	txpreamble_symclk = DIV_ROUND_UP(txpreamble * 10000, t_symbolclkhs_10000x);

	value = 1 + t3_prepare_symclk + t_lpx_symclk + txpreamble_symclk;

	if (value > 0xffff)
		DSI_ERROR("cal error, value 0x%x\n", value);

	return value;
}

static void dsi_hw_phy_set_eq(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	uint8_t hstx_eqa, hstx_eqb, setr;
	uint64_t hs_speed;
	uint32_t value;

	setr = cfg->phy_parms.phy_oa_setr;
	hs_speed = cfg->phy_parms.phy_hs_speed;

	if (setr != 0) {
		if (hs_speed >= 3500000000) {
			hstx_eqa = eq_parm[setr][0];
			hstx_eqb = eq_parm[setr][1];
		} else if (hs_speed >= 2500000000) {
			hstx_eqa = eq_parm[setr][2];
			hstx_eqb = eq_parm[setr][3];
		} else {
			hstx_eqa = 0;
			hstx_eqb = 0;
		}
	} else {
		hstx_eqa = cfg->phy_parms.phy_eqa;
		hstx_eqb = cfg->phy_parms.phy_eqb;
	}

	DSI_DEBUG("oa_setr %d, eqa %d, eqb %d\n", setr, hstx_eqa, hstx_eqb);

	value = DPU_REG_READ(hw, PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3);
	value = MERGE_MASK_BITS(value, hstx_eqa,
			PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3_OA_LANE0_HSTX_EQA_SHIFT,
			PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3_OA_LANE0_HSTX_EQA_MASK);
	DPU_REG_WRITE(hw, PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1024_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_4);
	value = MERGE_MASK_BITS(value, hstx_eqb,
			PHY_0X1024_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_4_OA_LANE0_HSTX_EQB_SHIFT,
			PHY_0X1024_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_4_OA_LANE0_HSTX_EQB_MASK);
	DPU_REG_WRITE(hw, PHY_0X1024_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_4, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3);
	value = MERGE_MASK_BITS(value, hstx_eqa,
			PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3_OA_LANE1_HSTX_EQA_SHIFT,
			PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3_OA_LANE1_HSTX_EQA_MASK);
	DPU_REG_WRITE(hw, PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1224_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_4);
	value = MERGE_MASK_BITS(value, hstx_eqb,
			PHY_0X1224_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_4_OA_LANE1_HSTX_EQB_SHIFT,
			PHY_0X1224_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_4_OA_LANE1_HSTX_EQB_MASK);
	DPU_REG_WRITE(hw, PHY_0X1224_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_4, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3);
	value = MERGE_MASK_BITS(value, hstx_eqa,
			PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3_OA_LANE2_HSTX_EQA_SHIFT,
			PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3_OA_LANE2_HSTX_EQA_MASK);
	DPU_REG_WRITE(hw, PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1424_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_4);
	value = MERGE_MASK_BITS(value, hstx_eqb,
			PHY_0X1424_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_4_OA_LANE2_HSTX_EQB_SHIFT,
			PHY_0X1424_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_4_OA_LANE2_HSTX_EQB_MASK);
	DPU_REG_WRITE(hw, PHY_0X1424_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_4, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3);
	value = MERGE_MASK_BITS(value, hstx_eqa,
			PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3_OA_LANE3_HSTX_EQA_SHIFT,
			PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3_OA_LANE3_HSTX_EQA_MASK);
	DPU_REG_WRITE(hw, PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1624_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_4);
	value = MERGE_MASK_BITS(value, hstx_eqb,
			PHY_0X1624_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_4_OA_LANE3_HSTX_EQB_SHIFT,
			PHY_0X1624_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_4_OA_LANE3_HSTX_EQB_MASK);
	DPU_REG_WRITE(hw, PHY_0X1624_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_4, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3);
	value = MERGE_MASK_BITS(value, hstx_eqa,
			PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3_OA_LANE4_HSTX_EQA_SHIFT,
			PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3_OA_LANE4_HSTX_EQA_MASK);
	DPU_REG_WRITE(hw, PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1824_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_4);
	value = MERGE_MASK_BITS(value, hstx_eqb,
			PHY_0X1824_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_4_OA_LANE4_HSTX_EQB_SHIFT,
			PHY_0X1824_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_4_OA_LANE4_HSTX_EQB_MASK);
	DPU_REG_WRITE(hw, PHY_0X1824_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_4, value, DIRECT_WRITE);
}

static void dsi_hw_boost_cfg(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	uint32_t value;

	value = DPU_REG_READ(hw, PHY_0X1C23_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_3);
	value = MERGE_MASK_BITS(value, cfg->phy_parms.phy_boost,
		PHY_0X1C23_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_3_OA_CB_HSTX_BOOST_PROG_SHIFT,
		PHY_0X1C23_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_3_OA_CB_HSTX_BOOST_PROG_MASK);
	DPU_REG_WRITE(hw, PHY_0X1C23_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_3, value, DIRECT_WRITE);
}

static void dsi_hw_phy_amplitude_cfg(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg)
{
	uint32_t value;
	uint8_t phy_amplitude = cfg->phy_parms.phy_amplitude;

	switch (cfg->phy_parms.phy_amplitude) {
	case PHY_AMPLITUDE_100MV:
		phy_amplitude = AMPLITUDE_100MV;
		break;
	case PHY_AMPLITUDE_175MV:
		phy_amplitude = AMPLITUDE_175MV;
		break;
	case PHY_AMPLITUDE_225MV:
		phy_amplitude = AMPLITUDE_225MV;
		break;
	case PHY_AMPLITUDE_200MV:
		phy_amplitude = AMPLITUDE_200MV;
		break;
	case PHY_AMPLITUDE_188MV:
		phy_amplitude = AMPLITUDE_188MV;
		break;
	case PHY_AMPLITUDE_213MV:
		phy_amplitude = AMPLITUDE_213MV;
		break;
	case PHY_AMPLITUDE_237MV:
		phy_amplitude = AMPLITUDE_237MV;
		break;
	default:
		DSI_ERROR("invalid amplitude %d\n", phy_amplitude);
		phy_amplitude = AMPLITUDE_200MV;
		break;
	}

	DSI_DEBUG("amplitude cfg %d, reg %d\n",
		cfg->phy_parms.phy_amplitude, phy_amplitude);

	value = DPU_REG_READ(hw, PHY_0X1C24_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_4);
	value = MERGE_MASK_BITS(value, phy_amplitude,
		PHY_0X1C24_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_4_OA_CB_SEL_VCOMM_PROG_SHIFT,
		PHY_0X1C24_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_4_OA_CB_SEL_VCOMM_PROG_MASK);
	DPU_REG_WRITE(hw, PHY_0X1C24_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_4, value, DIRECT_WRITE);
}

static void dsi_hw_phy_tx_common_cfg1(struct dpu_hw_blk *hw, uint64_t lanerate)
{
	DPU_REG_WRITE(hw, PHY_0X0C10_PPI_STARTUP_RW_COMMON_DPHY_10, 0x2f, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0C0A_PPI_STARTUP_RW_COMMON_DPHY_A, 0x21, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1CF2_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_2, 0x444, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1CF0_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_0, 0x1bfd, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C26_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_6, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C27_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_7, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E00_PPI_RW_LPDCOCAL_TOP_OVERRIDE, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0C11_PPI_STARTUP_RW_COMMON_STARTUP_1_1, 0x233, DIRECT_WRITE);

	/* cfg clk 38.4M */
	DPU_REG_WRITE(hw, PHY_0X0C26_PPI_CALIBCTRL_RW_COMMON_BG_0, 0xc1, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E02_PPI_RW_LPDCOCAL_NREF, 0x320, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E03_PPI_RW_LPDCOCAL_NREF_RANGE, 0x1b, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E05_PPI_RW_LPDCOCAL_TWAIT_CONFIG, 0xfec8, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E06_PPI_RW_LPDCOCAL_VT_CONFIG, 0x646e, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E08_PPI_RW_LPDCOCAL_COARSE_CFG, 0x305, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E36_PPI_RW_COMMON_CFG, 0x3, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C21_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_1, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C23_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_3, 0x41f6, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C23_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_3, 0x43f6, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C20_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_0, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C27_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_7, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C26_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_6, 0x2000, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C27_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_7, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C26_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_6, 0x3000, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C27_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_7, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C26_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_6, 0x7000, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C27_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_7, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C25_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_5, 0x4000, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E06_PPI_RW_LPDCOCAL_VT_CONFIG, 0x646e, DIRECT_WRITE);

	/* cfg clk 38.4M */
	DPU_REG_WRITE(hw, PHY_0X0E40_PPI_RW_TERMCAL_CFG_0, 0x26, DIRECT_WRITE);

	/* cfg clk 38.4M */
	DPU_REG_WRITE(hw, PHY_0X0E01_PPI_RW_LPDCOCAL_TIMEBASE, 0x99, DIRECT_WRITE);

	/* cfg clk 38.4M */
	DPU_REG_WRITE(hw, PHY_0X0E05_PPI_RW_LPDCOCAL_TWAIT_CONFIG, 0xfe2f, DIRECT_WRITE);

	/* cfg clk 38.4M */
	DPU_REG_WRITE(hw, PHY_0X0E06_PPI_RW_LPDCOCAL_VT_CONFIG, 0x17ee, DIRECT_WRITE);

	/* cfg clk 38.4M */
	DPU_REG_WRITE(hw, PHY_0X0C29_PPI_CALIBCTRL_RW_ADC_CFG_1, 0x1214, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C23_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_3, 0x4396, DIRECT_WRITE);
}

static void dphy_hw_tx_cfg1(struct dpu_hw_blk *hw, uint64_t lanerate)
{
	DPU_REG_WRITE(hw, PHY_0X3800_CORE_DIG_DLANE_CLK_RW_CFG_0, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3842_CORE_DIG_DLANE_CLK_RW_LP_2, 0x2, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3840_CORE_DIG_DLANE_CLK_RW_LP_0, 0x163c, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1022_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_2, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1222_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_2, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1422_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_2, 0x1, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1622_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_2, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1822_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_2, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3000_CORE_DIG_DLANE_0_RW_CFG_0, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3200_CORE_DIG_DLANE_1_RW_CFG_0, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3400_CORE_DIG_DLANE_2_RW_CFG_0, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3600_CORE_DIG_DLANE_3_RW_CFG_0, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3040_CORE_DIG_DLANE_0_RW_LP_0, 0x473c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3240_CORE_DIG_DLANE_1_RW_LP_0, 0x473c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3440_CORE_DIG_DLANE_2_RW_LP_0, 0x473c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3640_CORE_DIG_DLANE_3_RW_LP_0, 0x473c, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3042_CORE_DIG_DLANE_0_RW_LP_2, 0x2, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3242_CORE_DIG_DLANE_1_RW_LP_2, 0x2, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3442_CORE_DIG_DLANE_2_RW_LP_2, 0x2, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3642_CORE_DIG_DLANE_3_RW_LP_2, 0x2, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3040_CORE_DIG_DLANE_0_RW_LP_0, 0x173c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3240_CORE_DIG_DLANE_1_RW_LP_0, 0x173c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3440_CORE_DIG_DLANE_2_RW_LP_0, 0x173c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3640_CORE_DIG_DLANE_3_RW_LP_0, 0x173c, DIRECT_WRITE);

	if (lanerate < PHY_DATA_RATE_2_5G) {
		DPU_REG_WRITE(hw, PHY_0X1029_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9, 0xae0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1229_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_9, 0xae0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1429_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9, 0xae0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1629_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_9, 0xae0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1829_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_9, 0xae0, DIRECT_WRITE);
	} else {
		DPU_REG_WRITE(hw, PHY_0X1029_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9, 0xaf0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1229_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_9, 0xaf0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1429_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9, 0xaf0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1629_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_9, 0xaf0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1829_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_9, 0xaf0, DIRECT_WRITE);
	}
}

void cphy_hw_tx_cfg1(struct dpu_hw_blk *hw, uint32_t lanerate)
{
	if (lanerate < PHY_DATA_RATE_200M) {
		DPU_REG_WRITE(hw, PHY_0X5103_CORE_DIG_CLANE_0_RW_HS_TX_3, 0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X5303_CORE_DIG_CLANE_1_RW_HS_TX_3, 0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X5503_CORE_DIG_CLANE_2_RW_HS_TX_3, 0, DIRECT_WRITE);
	} else {
		DPU_REG_WRITE(hw, PHY_0X5103_CORE_DIG_CLANE_0_RW_HS_TX_3, 0x8000, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X5303_CORE_DIG_CLANE_1_RW_HS_TX_3, 0x8000, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X5503_CORE_DIG_CLANE_2_RW_HS_TX_3, 0x8000, DIRECT_WRITE);
	}

	DPU_REG_WRITE(hw, PHY_0X1022_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_2, 0x1, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1222_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_2, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1422_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_2, 0x1, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1622_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_2, 0x1, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1822_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_2, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X5000_CORE_DIG_CLANE_0_RW_CFG_0, 0xf0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5200_CORE_DIG_CLANE_1_RW_CFG_0, 0xf0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5400_CORE_DIG_CLANE_2_RW_CFG_0, 0xf0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X5040_CORE_DIG_CLANE_0_RW_LP_0, 0x473c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5240_CORE_DIG_CLANE_1_RW_LP_0, 0x473c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5440_CORE_DIG_CLANE_2_RW_LP_0, 0x473c, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X5042_CORE_DIG_CLANE_0_RW_LP_2, 0x2, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5242_CORE_DIG_CLANE_1_RW_LP_2, 0x2, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5442_CORE_DIG_CLANE_2_RW_LP_2, 0x2, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X5040_CORE_DIG_CLANE_0_RW_LP_0, 0x173c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5240_CORE_DIG_CLANE_1_RW_LP_0, 0x173c, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5440_CORE_DIG_CLANE_2_RW_LP_0, 0x173c, DIRECT_WRITE);

	if (lanerate < PHY_DATA_RATE_1_5G) {
		DPU_REG_WRITE(hw, PHY_0X1029_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9, 0xae0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1229_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_9, 0xae0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1429_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9, 0xae0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1629_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_9, 0xae0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1829_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_9, 0xae0, DIRECT_WRITE);
	} else {
		DPU_REG_WRITE(hw, PHY_0X1029_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9, 0xaf0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1029_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_9, 0xaf0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1229_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_9, 0xaf0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1429_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_9, 0xaf0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1629_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_9, 0xaf0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X1829_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_9, 0xaf0, DIRECT_WRITE);
	}
}

static void dsi_hw_phy_tx_common_cfg2(struct dpu_hw_blk *hw, uint64_t lanerate, uint8_t phy_type)
{
	uint32_t value;
	struct phy_parameter phy = {0};

	phy_parameter_asic(lanerate, phy_type, &phy);

	DPU_REG_WRITE(hw, PHY_0X0C02_PPI_STARTUP_RW_COMMON_DPHY_2, 0x3, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0C03_PPI_STARTUP_RW_COMMON_DPHY_3, 0x26, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0C06_PPI_STARTUP_RW_COMMON_DPHY_6, 0x10, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C22_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_2, 0x8000, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E62_PPI_RW_PLL_STARTUP_CFG_2, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E34_PPI_RW_HSTX_FIFO_CFG, 0x6, DIRECT_WRITE);

	/* cfg clk 38.4M */
	DPU_REG_WRITE(hw, PHY_0X0E60_PPI_RW_PLL_STARTUP_CFG_0, 0x17f, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X0E61_PPI_RW_PLL_STARTUP_CFG_1, 0xbf, DIRECT_WRITE);

	DSI_DEBUG("caclculate param begin\n");
	value = DPU_REG_READ(hw, PHY_0X1CF3_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_3);
	value = MERGE_MASK_BITS(value,
		core_dig_anactrl_rw_common_anactrl_3__hibernate_dly(&phy),
		PHY_0X1CF3_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_3_HIBERNATE_DLY_SHIFT,
		PHY_0X1CF3_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_3_HIBERNATE_DLY_MASK);
	DPU_REG_WRITE(hw, PHY_0X1CF3_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_3, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1CF4_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_4);
	value = MERGE_MASK_BITS(value,
		core_dig_anactrl_rw_common_anactrl_4__lptx_pullup_en_cntr_dly(&phy),
		PHY_0X1CF4_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_4_LPTX_PULLUP_EN_CNTR_DLY_SHIFT,
		PHY_0X1CF4_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_4_LPTX_PULLUP_EN_CNTR_DLY_MASK);
	DPU_REG_WRITE(hw, PHY_0X1CF4_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_4, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1CF3_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_3);
	value = MERGE_MASK_BITS(value,
		core_dig_anactrl_rw_common_anactrl_3__hstx_div_en_cntr_dly(&phy),
		PHY_0X1CF3_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_3_HSTX_DIV_EN_CNTR_DLY_SHIFT,
		PHY_0X1CF3_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_3_HSTX_DIV_EN_CNTR_DLY_MASK);
	DPU_REG_WRITE(hw, PHY_0X1CF3_CORE_DIG_ANACTRL_RW_COMMON_ANACTRL_3, value, DIRECT_WRITE);
	DSI_DEBUG("caclculate param end\n");

	DPU_REG_WRITE(hw, PHY_0X1C20_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_0, 0x1cf8, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E63_PPI_RW_PLL_STARTUP_CFG_3, 0x105, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C49_CORE_DIG_RW_COMMON_9, 0x3b8, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3, 0x10, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3, 0x10, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3, 0x10, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3, 0x10, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3, 0x10, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1027_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_7, 0x1c00, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1227_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_7, 0x1c00, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1427_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_7, 0x1c00, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1627_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_7, 0x1c00, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1827_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_7, 0x1c00, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1028_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_8, 0x1000, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1228_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_8, 0x1000, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1428_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_8, 0x1000, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1628_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_8, 0x1000, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1828_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_8, 0x1000, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1027_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_7);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1027_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_7_OA_LANE0_LPTX_EN_OVR_VAL_SHIFT,
		PHY_0X1027_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_7_OA_LANE0_LPTX_EN_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1027_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_7, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1227_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_7);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1227_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_7_OA_LANE1_LPTX_EN_OVR_VAL_SHIFT,
		PHY_0X1227_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_7_OA_LANE1_LPTX_EN_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1227_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_7, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1427_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_7);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1427_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_7_OA_LANE2_LPTX_EN_OVR_VAL_SHIFT,
		PHY_0X1427_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_7_OA_LANE2_LPTX_EN_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1427_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_7, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1627_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_7);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1627_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_7_OA_LANE3_LPTX_EN_OVR_VAL_SHIFT,
		PHY_0X1627_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_7_OA_LANE3_LPTX_EN_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1627_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_7, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1827_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_7);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1827_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_7_OA_LANE4_LPTX_EN_OVR_VAL_SHIFT,
		PHY_0X1827_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_7_OA_LANE4_LPTX_EN_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1827_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_7, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1028_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_8);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1028_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_8_OA_LANE0_LPRX_LP_PON_OVR_VAL_SHIFT,
		PHY_0X1028_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_8_OA_LANE0_LPRX_LP_PON_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1028_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_8, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1228_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_8);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1228_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_8_OA_LANE1_LPRX_LP_PON_OVR_VAL_SHIFT,
		PHY_0X1228_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_8_OA_LANE1_LPRX_LP_PON_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1228_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_8, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1428_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_8);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1428_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_8_OA_LANE2_LPRX_LP_PON_OVR_VAL_SHIFT,
		PHY_0X1428_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_8_OA_LANE2_LPRX_LP_PON_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1428_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_8, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1628_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_8);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1628_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_8_OA_LANE3_LPRX_LP_PON_OVR_VAL_SHIFT,
		PHY_0X1628_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_8_OA_LANE3_LPRX_LP_PON_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1628_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_8, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X1828_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_8);
	value = MERGE_MASK_BITS(value, 0,
		PHY_0X1828_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_8_OA_LANE4_LPRX_LP_PON_OVR_VAL_SHIFT,
		PHY_0X1828_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_8_OA_LANE4_LPRX_LP_PON_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X1828_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_8, value, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E3A_PPI_RW_TXHS_CFG_0, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E36_PPI_RW_COMMON_CFG, 0xb, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X1C40_CORE_DIG_RW_COMMON_0, 0x0, DIRECT_WRITE);

	if (lanerate <= PHY_DATA_RATE_200M)
		DPU_REG_WRITE(hw, PHY_0X1C49_CORE_DIG_RW_COMMON_9, 0x3b9, DIRECT_WRITE);
	else
		DPU_REG_WRITE(hw, PHY_0X1C49_CORE_DIG_RW_COMMON_9, 0x3b8, DIRECT_WRITE);
}

void dphy_hw_tx_cfg2(struct dpu_hw_blk *hw, uint32_t lanerate)
{
	uint32_t value;
	struct phy_parameter phy = {0};

	phy_parameter_asic(lanerate, DSI_PHY_TYPE_DPHY, &phy);

	DPU_REG_WRITE(hw, PHY_0X1C24_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_4, 0x2292, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3903_CORE_DIG_DLANE_CLK_RW_HS_TX_3, 0x6, DIRECT_WRITE);

	DSI_DEBUG("caclculate param begin\n");
	value = DPU_REG_READ(hw, PHY_0X3903_CORE_DIG_DLANE_CLK_RW_HS_TX_3);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
		PHY_0X3903_CORE_DIG_DLANE_CLK_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
		PHY_0X3903_CORE_DIG_DLANE_CLK_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3903_CORE_DIG_DLANE_CLK_RW_HS_TX_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X390A_CORE_DIG_DLANE_CLK_RW_HS_TX_10);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
		PHY_0X390A_CORE_DIG_DLANE_CLK_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
		PHY_0X390A_CORE_DIG_DLANE_CLK_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X390A_CORE_DIG_DLANE_CLK_RW_HS_TX_10, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3904_CORE_DIG_DLANE_CLK_RW_HS_TX_4);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
		PHY_0X3904_CORE_DIG_DLANE_CLK_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
		PHY_0X3904_CORE_DIG_DLANE_CLK_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3904_CORE_DIG_DLANE_CLK_RW_HS_TX_4, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3909_CORE_DIG_DLANE_CLK_RW_HS_TX_9);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
		PHY_0X3909_CORE_DIG_DLANE_CLK_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
		PHY_0X3909_CORE_DIG_DLANE_CLK_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3909_CORE_DIG_DLANE_CLK_RW_HS_TX_9, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3901_CORE_DIG_DLANE_CLK_RW_HS_TX_1);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
		PHY_0X3901_CORE_DIG_DLANE_CLK_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
		PHY_0X3901_CORE_DIG_DLANE_CLK_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3901_CORE_DIG_DLANE_CLK_RW_HS_TX_1, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3902_CORE_DIG_DLANE_CLK_RW_HS_TX_2);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_2__hs_tx_2_tclkpre_reg(&phy),
		PHY_0X3902_CORE_DIG_DLANE_CLK_RW_HS_TX_2_HS_TX_2_TCLKPRE_REG_SHIFT,
		PHY_0X3902_CORE_DIG_DLANE_CLK_RW_HS_TX_2_HS_TX_2_TCLKPRE_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3902_CORE_DIG_DLANE_CLK_RW_HS_TX_2, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3900_CORE_DIG_DLANE_CLK_RW_HS_TX_0);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
		PHY_0X3900_CORE_DIG_DLANE_CLK_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
		PHY_0X3900_CORE_DIG_DLANE_CLK_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3900_CORE_DIG_DLANE_CLK_RW_HS_TX_0, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3905_CORE_DIG_DLANE_CLK_RW_HS_TX_5);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
		PHY_0X3905_CORE_DIG_DLANE_CLK_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
		PHY_0X3905_CORE_DIG_DLANE_CLK_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3905_CORE_DIG_DLANE_CLK_RW_HS_TX_5, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3908_CORE_DIG_DLANE_CLK_RW_HS_TX_8);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_8__hs_tx_8_tclkpost_reg(&phy),
		PHY_0X3908_CORE_DIG_DLANE_CLK_RW_HS_TX_8_HS_TX_8_TCLKPOST_REG_SHIFT,
		PHY_0X3908_CORE_DIG_DLANE_CLK_RW_HS_TX_8_HS_TX_8_TCLKPOST_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3908_CORE_DIG_DLANE_CLK_RW_HS_TX_8, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3906_CORE_DIG_DLANE_CLK_RW_HS_TX_6);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
		PHY_0X3906_CORE_DIG_DLANE_CLK_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
		PHY_0X3906_CORE_DIG_DLANE_CLK_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3906_CORE_DIG_DLANE_CLK_RW_HS_TX_6, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X390C_CORE_DIG_DLANE_CLK_RW_HS_TX_12);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
		PHY_0X390C_CORE_DIG_DLANE_CLK_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
		PHY_0X390C_CORE_DIG_DLANE_CLK_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X390C_CORE_DIG_DLANE_CLK_RW_HS_TX_12, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X0E3C_PPI_RW_TXHS_CFG_2);
	value = MERGE_MASK_BITS(value,
		ppi_rw_txhs_cfg_2__txreadyhs_counter_val_dphy(&phy),
		PHY_0X0E3C_PPI_RW_TXHS_CFG_2_TXREADYHS_COUNTER_VAL_DPHY_SHIFT,
		PHY_0X0E3C_PPI_RW_TXHS_CFG_2_TXREADYHS_COUNTER_VAL_DPHY_MASK);
	DPU_REG_WRITE(hw, PHY_0X0E3C_PPI_RW_TXHS_CFG_2, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X0E3D_PPI_RW_TXHS_CFG_3);
	value = MERGE_MASK_BITS(value,
		ppi_rw_txhs_cfg_3__txreadyhs_counter_dphy_clklane_predone(&phy),
		PHY_0X0E3D_PPI_RW_TXHS_CFG_3_TXREADYHS_COUNTER_DPHY_CLKLANE_PREDONE_SHIFT,
		PHY_0X0E3D_PPI_RW_TXHS_CFG_3_TXREADYHS_COUNTER_DPHY_CLKLANE_PREDONE_MASK);
	DPU_REG_WRITE(hw, PHY_0X0E3D_PPI_RW_TXHS_CFG_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X390E_CORE_DIG_DLANE_CLK_RW_HS_TX_14);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
		PHY_0X390E_CORE_DIG_DLANE_CLK_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
		PHY_0X390E_CORE_DIG_DLANE_CLK_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X390E_CORE_DIG_DLANE_CLK_RW_HS_TX_14, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X390F_CORE_DIG_DLANE_CLK_RW_HS_TX_15);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
		PHY_0X390F_CORE_DIG_DLANE_CLK_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
		PHY_0X390F_CORE_DIG_DLANE_CLK_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X390F_CORE_DIG_DLANE_CLK_RW_HS_TX_15, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
		PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
		PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
		PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
		PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3872_CORE_DIG_DLANE_CLK_RW_HS_TX_17);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_clk_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
		PHY_0X3872_CORE_DIG_DLANE_CLK_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
		PHY_0X3872_CORE_DIG_DLANE_CLK_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3872_CORE_DIG_DLANE_CLK_RW_HS_TX_17, value, DIRECT_WRITE);
	DSI_DEBUG("caclculate param end\n");

	DPU_REG_WRITE(hw, PHY_0X3843_CORE_DIG_DLANE_CLK_RW_LP_3, 0x1e, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E36_PPI_RW_COMMON_CFG, 0xb, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X0E39_PPI_RW_DPHY_TPREAMBLE, 0x3, DIRECT_WRITE);

	DSI_DEBUG("caclculate param begin\n");
	value = DPU_REG_READ(hw, PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3);
	value = MERGE_MASK_BITS(value, 1,
		PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3_OA_LANE0_HSTX_SEL_PHASE0_SHIFT,
		PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3_OA_LANE0_HSTX_SEL_PHASE0_MASK);
	DPU_REG_WRITE(hw, PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3);
	value = MERGE_MASK_BITS(value,
		core_dig_ioctrl_rw_afe_lane1_ctrl_2_3__oa_lane1_hstx_sel_phase0(&phy),
		PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3_OA_LANE1_HSTX_SEL_PHASE0_SHIFT,
		PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3_OA_LANE1_HSTX_SEL_PHASE0_MASK);
	DPU_REG_WRITE(hw, PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3);
	value = MERGE_MASK_BITS(value,
		core_dig_ioctrl_rw_afe_lane2_ctrl_2_3__oa_lane2_hstx_sel_phase0(&phy),
		PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3_OA_LANE2_HSTX_SEL_PHASE0_SHIFT,
		PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3_OA_LANE2_HSTX_SEL_PHASE0_MASK);
	DPU_REG_WRITE(hw, PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3);
	value = MERGE_MASK_BITS(value, 1,
		PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3_OA_LANE3_HSTX_SEL_PHASE0_SHIFT,
		PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3_OA_LANE3_HSTX_SEL_PHASE0_MASK);
	DPU_REG_WRITE(hw, PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3);
	value = MERGE_MASK_BITS(value, 1,
		PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3_OA_LANE4_HSTX_SEL_PHASE0_SHIFT,
		PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3_OA_LANE4_HSTX_SEL_PHASE0_MASK);
	DPU_REG_WRITE(hw, PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3, value, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3103_CORE_DIG_DLANE_0_RW_HS_TX_3, 6, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3303_CORE_DIG_DLANE_1_RW_HS_TX_3, 6, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3503_CORE_DIG_DLANE_2_RW_HS_TX_3, 6, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X3703_CORE_DIG_DLANE_3_RW_HS_TX_3, 6, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3103_CORE_DIG_DLANE_0_RW_HS_TX_3);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
		PHY_0X3103_CORE_DIG_DLANE_0_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
		PHY_0X3103_CORE_DIG_DLANE_0_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3103_CORE_DIG_DLANE_0_RW_HS_TX_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3303_CORE_DIG_DLANE_1_RW_HS_TX_3);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
		PHY_0X3303_CORE_DIG_DLANE_1_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
		PHY_0X3303_CORE_DIG_DLANE_1_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3303_CORE_DIG_DLANE_1_RW_HS_TX_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3503_CORE_DIG_DLANE_2_RW_HS_TX_3);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
		PHY_0X3503_CORE_DIG_DLANE_2_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
		PHY_0X3503_CORE_DIG_DLANE_2_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3503_CORE_DIG_DLANE_2_RW_HS_TX_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3703_CORE_DIG_DLANE_3_RW_HS_TX_3);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
		PHY_0X3703_CORE_DIG_DLANE_3_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
		PHY_0X3703_CORE_DIG_DLANE_3_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3703_CORE_DIG_DLANE_3_RW_HS_TX_3, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X310A_CORE_DIG_DLANE_0_RW_HS_TX_10);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
		PHY_0X310A_CORE_DIG_DLANE_0_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
		PHY_0X310A_CORE_DIG_DLANE_0_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X310A_CORE_DIG_DLANE_0_RW_HS_TX_10, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X330A_CORE_DIG_DLANE_1_RW_HS_TX_10);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
		PHY_0X330A_CORE_DIG_DLANE_1_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
		PHY_0X330A_CORE_DIG_DLANE_1_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X330A_CORE_DIG_DLANE_1_RW_HS_TX_10, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X350A_CORE_DIG_DLANE_2_RW_HS_TX_10);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
		PHY_0X350A_CORE_DIG_DLANE_2_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
		PHY_0X350A_CORE_DIG_DLANE_2_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X350A_CORE_DIG_DLANE_2_RW_HS_TX_10, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X370A_CORE_DIG_DLANE_3_RW_HS_TX_10);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
		PHY_0X370A_CORE_DIG_DLANE_3_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
		PHY_0X370A_CORE_DIG_DLANE_3_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X370A_CORE_DIG_DLANE_3_RW_HS_TX_10, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3104_CORE_DIG_DLANE_0_RW_HS_TX_4);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
		PHY_0X3104_CORE_DIG_DLANE_0_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
		PHY_0X3104_CORE_DIG_DLANE_0_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3104_CORE_DIG_DLANE_0_RW_HS_TX_4, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3304_CORE_DIG_DLANE_1_RW_HS_TX_4);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
		PHY_0X3304_CORE_DIG_DLANE_1_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
		PHY_0X3304_CORE_DIG_DLANE_1_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3304_CORE_DIG_DLANE_1_RW_HS_TX_4, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3504_CORE_DIG_DLANE_2_RW_HS_TX_4);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
		PHY_0X3504_CORE_DIG_DLANE_2_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
		PHY_0X3504_CORE_DIG_DLANE_2_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3504_CORE_DIG_DLANE_2_RW_HS_TX_4, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3704_CORE_DIG_DLANE_3_RW_HS_TX_4);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
		PHY_0X3704_CORE_DIG_DLANE_3_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
		PHY_0X3704_CORE_DIG_DLANE_3_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3704_CORE_DIG_DLANE_3_RW_HS_TX_4, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3109_CORE_DIG_DLANE_0_RW_HS_TX_9);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
		PHY_0X3109_CORE_DIG_DLANE_0_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
		PHY_0X3109_CORE_DIG_DLANE_0_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3109_CORE_DIG_DLANE_0_RW_HS_TX_9, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3309_CORE_DIG_DLANE_1_RW_HS_TX_9);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
		PHY_0X3309_CORE_DIG_DLANE_1_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
		PHY_0X3309_CORE_DIG_DLANE_1_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3309_CORE_DIG_DLANE_1_RW_HS_TX_9, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3509_CORE_DIG_DLANE_2_RW_HS_TX_9);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
		PHY_0X3509_CORE_DIG_DLANE_2_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
		PHY_0X3509_CORE_DIG_DLANE_2_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3509_CORE_DIG_DLANE_2_RW_HS_TX_9, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3709_CORE_DIG_DLANE_3_RW_HS_TX_9);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
		PHY_0X3709_CORE_DIG_DLANE_3_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
		PHY_0X3709_CORE_DIG_DLANE_3_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3709_CORE_DIG_DLANE_3_RW_HS_TX_9, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3101_CORE_DIG_DLANE_0_RW_HS_TX_1);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
		PHY_0X3101_CORE_DIG_DLANE_0_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
		PHY_0X3101_CORE_DIG_DLANE_0_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3101_CORE_DIG_DLANE_0_RW_HS_TX_1, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3301_CORE_DIG_DLANE_1_RW_HS_TX_1);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
		PHY_0X3301_CORE_DIG_DLANE_1_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
		PHY_0X3301_CORE_DIG_DLANE_1_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3301_CORE_DIG_DLANE_1_RW_HS_TX_1, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3501_CORE_DIG_DLANE_2_RW_HS_TX_1);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
		PHY_0X3501_CORE_DIG_DLANE_2_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
		PHY_0X3501_CORE_DIG_DLANE_2_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3501_CORE_DIG_DLANE_2_RW_HS_TX_1, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3701_CORE_DIG_DLANE_3_RW_HS_TX_1);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
		PHY_0X3701_CORE_DIG_DLANE_3_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
		PHY_0X3701_CORE_DIG_DLANE_3_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3701_CORE_DIG_DLANE_3_RW_HS_TX_1, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3100_CORE_DIG_DLANE_0_RW_HS_TX_0);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
		PHY_0X3100_CORE_DIG_DLANE_0_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
		PHY_0X3100_CORE_DIG_DLANE_0_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3100_CORE_DIG_DLANE_0_RW_HS_TX_0, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3300_CORE_DIG_DLANE_1_RW_HS_TX_0);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
		PHY_0X3300_CORE_DIG_DLANE_1_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
		PHY_0X3300_CORE_DIG_DLANE_1_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3300_CORE_DIG_DLANE_1_RW_HS_TX_0, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3500_CORE_DIG_DLANE_2_RW_HS_TX_0);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
		PHY_0X3500_CORE_DIG_DLANE_2_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
		PHY_0X3500_CORE_DIG_DLANE_2_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3500_CORE_DIG_DLANE_2_RW_HS_TX_0, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3700_CORE_DIG_DLANE_3_RW_HS_TX_0);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
		PHY_0X3700_CORE_DIG_DLANE_3_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
		PHY_0X3700_CORE_DIG_DLANE_3_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3700_CORE_DIG_DLANE_3_RW_HS_TX_0, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3105_CORE_DIG_DLANE_0_RW_HS_TX_5);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
		PHY_0X3105_CORE_DIG_DLANE_0_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
		PHY_0X3105_CORE_DIG_DLANE_0_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3105_CORE_DIG_DLANE_0_RW_HS_TX_5, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3305_CORE_DIG_DLANE_1_RW_HS_TX_5);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
		PHY_0X3305_CORE_DIG_DLANE_1_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
		PHY_0X3305_CORE_DIG_DLANE_1_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3305_CORE_DIG_DLANE_1_RW_HS_TX_5, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3505_CORE_DIG_DLANE_2_RW_HS_TX_5);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
		PHY_0X3505_CORE_DIG_DLANE_2_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
		PHY_0X3505_CORE_DIG_DLANE_2_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3505_CORE_DIG_DLANE_2_RW_HS_TX_5, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3705_CORE_DIG_DLANE_3_RW_HS_TX_5);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
		PHY_0X3705_CORE_DIG_DLANE_3_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
		PHY_0X3705_CORE_DIG_DLANE_3_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3705_CORE_DIG_DLANE_3_RW_HS_TX_5, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3106_CORE_DIG_DLANE_0_RW_HS_TX_6);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
		PHY_0X3106_CORE_DIG_DLANE_0_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
		PHY_0X3106_CORE_DIG_DLANE_0_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3106_CORE_DIG_DLANE_0_RW_HS_TX_6, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3306_CORE_DIG_DLANE_1_RW_HS_TX_6);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
		PHY_0X3306_CORE_DIG_DLANE_1_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
		PHY_0X3306_CORE_DIG_DLANE_1_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3306_CORE_DIG_DLANE_1_RW_HS_TX_6, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3506_CORE_DIG_DLANE_2_RW_HS_TX_6);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
		PHY_0X3506_CORE_DIG_DLANE_2_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
		PHY_0X3506_CORE_DIG_DLANE_2_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3506_CORE_DIG_DLANE_2_RW_HS_TX_6, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3706_CORE_DIG_DLANE_3_RW_HS_TX_6);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
		PHY_0X3706_CORE_DIG_DLANE_3_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
		PHY_0X3706_CORE_DIG_DLANE_3_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3706_CORE_DIG_DLANE_3_RW_HS_TX_6, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X310C_CORE_DIG_DLANE_0_RW_HS_TX_12);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
		PHY_0X310C_CORE_DIG_DLANE_0_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
		PHY_0X310C_CORE_DIG_DLANE_0_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X310C_CORE_DIG_DLANE_0_RW_HS_TX_12, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X330C_CORE_DIG_DLANE_1_RW_HS_TX_12);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
		PHY_0X330C_CORE_DIG_DLANE_1_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
		PHY_0X330C_CORE_DIG_DLANE_1_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X330C_CORE_DIG_DLANE_1_RW_HS_TX_12, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X350C_CORE_DIG_DLANE_2_RW_HS_TX_12);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
		PHY_0X350C_CORE_DIG_DLANE_2_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
		PHY_0X350C_CORE_DIG_DLANE_2_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X350C_CORE_DIG_DLANE_2_RW_HS_TX_12, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X370C_CORE_DIG_DLANE_3_RW_HS_TX_12);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
		PHY_0X370C_CORE_DIG_DLANE_3_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
		PHY_0X370C_CORE_DIG_DLANE_3_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X370C_CORE_DIG_DLANE_3_RW_HS_TX_12, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X310E_CORE_DIG_DLANE_0_RW_HS_TX_14);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
		PHY_0X310E_CORE_DIG_DLANE_0_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
		PHY_0X310E_CORE_DIG_DLANE_0_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X310E_CORE_DIG_DLANE_0_RW_HS_TX_14, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X330E_CORE_DIG_DLANE_1_RW_HS_TX_14);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
		PHY_0X330E_CORE_DIG_DLANE_1_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
		PHY_0X330E_CORE_DIG_DLANE_1_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X330E_CORE_DIG_DLANE_1_RW_HS_TX_14, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X350E_CORE_DIG_DLANE_2_RW_HS_TX_14);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
		PHY_0X350E_CORE_DIG_DLANE_2_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
		PHY_0X350E_CORE_DIG_DLANE_2_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X350E_CORE_DIG_DLANE_2_RW_HS_TX_14, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X370E_CORE_DIG_DLANE_3_RW_HS_TX_14);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
		PHY_0X370E_CORE_DIG_DLANE_3_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
		PHY_0X370E_CORE_DIG_DLANE_3_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X370E_CORE_DIG_DLANE_3_RW_HS_TX_14, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X310F_CORE_DIG_DLANE_0_RW_HS_TX_15);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
		PHY_0X310F_CORE_DIG_DLANE_0_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
		PHY_0X310F_CORE_DIG_DLANE_0_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X310F_CORE_DIG_DLANE_0_RW_HS_TX_15, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X330F_CORE_DIG_DLANE_1_RW_HS_TX_15);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
		PHY_0X330F_CORE_DIG_DLANE_1_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
		PHY_0X330F_CORE_DIG_DLANE_1_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X330F_CORE_DIG_DLANE_1_RW_HS_TX_15, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X350F_CORE_DIG_DLANE_2_RW_HS_TX_15);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
		PHY_0X350F_CORE_DIG_DLANE_2_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
		PHY_0X350F_CORE_DIG_DLANE_2_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X350F_CORE_DIG_DLANE_2_RW_HS_TX_15, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X370F_CORE_DIG_DLANE_3_RW_HS_TX_15);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
		PHY_0X370F_CORE_DIG_DLANE_3_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
		PHY_0X370F_CORE_DIG_DLANE_3_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X370F_CORE_DIG_DLANE_3_RW_HS_TX_15, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
		PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
		PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
		PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
		PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
		PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
		PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
		PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
		PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
		PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
		PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
		PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
		PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
		PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
		PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
		PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
		PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3072_CORE_DIG_DLANE_0_RW_HS_TX_17);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
		PHY_0X3072_CORE_DIG_DLANE_0_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
		PHY_0X3072_CORE_DIG_DLANE_0_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3072_CORE_DIG_DLANE_0_RW_HS_TX_17, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3272_CORE_DIG_DLANE_1_RW_HS_TX_17);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
		PHY_0X3272_CORE_DIG_DLANE_1_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
		PHY_0X3272_CORE_DIG_DLANE_1_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3272_CORE_DIG_DLANE_1_RW_HS_TX_17, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3472_CORE_DIG_DLANE_2_RW_HS_TX_17);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
		PHY_0X3472_CORE_DIG_DLANE_2_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
		PHY_0X3472_CORE_DIG_DLANE_2_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3472_CORE_DIG_DLANE_2_RW_HS_TX_17, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X3672_CORE_DIG_DLANE_3_RW_HS_TX_17);
	value = MERGE_MASK_BITS(value,
		core_dig_dlane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
		PHY_0X3672_CORE_DIG_DLANE_3_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
		PHY_0X3672_CORE_DIG_DLANE_3_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X3672_CORE_DIG_DLANE_3_RW_HS_TX_17, value, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3043_CORE_DIG_DLANE_0_RW_LP_3, 0x1e, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3243_CORE_DIG_DLANE_1_RW_LP_3, 0x1e, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3443_CORE_DIG_DLANE_2_RW_LP_3, 0x1e, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3643_CORE_DIG_DLANE_3_RW_LP_3, 0x1e, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3001_CORE_DIG_DLANE_0_RW_CFG_1, 0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3201_CORE_DIG_DLANE_1_RW_CFG_1, 0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3401_CORE_DIG_DLANE_2_RW_CFG_1, 0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X3601_CORE_DIG_DLANE_3_RW_CFG_1, 0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X310B_CORE_DIG_DLANE_0_RW_HS_TX_11, 3, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X330B_CORE_DIG_DLANE_1_RW_HS_TX_11, 3, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X350B_CORE_DIG_DLANE_2_RW_HS_TX_11, 3, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X370B_CORE_DIG_DLANE_3_RW_HS_TX_11, 3, DIRECT_WRITE);
	DSI_DEBUG("caclculate param end\n");
}

void cphy_hw_tx_cfg2(struct dpu_hw_blk *hw, uint32_t lanerate)
{
	uint32_t value;
	struct phy_parameter phy = {0};

	phy_parameter_asic(lanerate, DSI_PHY_TYPE_CPHY, &phy);

	DPU_REG_WRITE(hw, PHY_0X1C24_CORE_DIG_IOCTRL_RW_AFE_CB_CTRL_2_4, 0x1a92, DIRECT_WRITE);

	DSI_DEBUG("caclculate param beg\n");
	value = DPU_REG_READ(hw, PHY_0X0E3B_PPI_RW_TXHS_CFG_1);
	value = MERGE_MASK_BITS(value,
		ppi_rw_txhs_cfg_1__txreadyhs_counter_val_cphy(&phy),
		PHY_0X0E3B_PPI_RW_TXHS_CFG_1_TXREADYHS_COUNTER_VAL_CPHY_SHIFT,
		PHY_0X0E3B_PPI_RW_TXHS_CFG_1_TXREADYHS_COUNTER_VAL_CPHY_MASK);
	DPU_REG_WRITE(hw, PHY_0X0E3B_PPI_RW_TXHS_CFG_1, value, DIRECT_WRITE);
	DSI_DEBUG("caclculate param end\n");

	DPU_REG_WRITE(hw, PHY_0X1023_CORE_DIG_IOCTRL_RW_AFE_LANE0_CTRL_2_3, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1223_CORE_DIG_IOCTRL_RW_AFE_LANE1_CTRL_2_3, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1423_CORE_DIG_IOCTRL_RW_AFE_LANE2_CTRL_2_3, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1623_CORE_DIG_IOCTRL_RW_AFE_LANE3_CTRL_2_3, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X1823_CORE_DIG_IOCTRL_RW_AFE_LANE4_CTRL_2_3, 0x0, DIRECT_WRITE);

	DPU_REG_WRITE(hw, PHY_0X5106_CORE_DIG_CLANE_0_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5306_CORE_DIG_CLANE_1_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5506_CORE_DIG_CLANE_2_RW_HS_TX_6, 0x0, DIRECT_WRITE);

	DSI_DEBUG("caclculate param beg\n");
	value = DPU_REG_READ(hw, PHY_0X5100_CORE_DIG_CLANE_0_RW_HS_TX_0);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_0__hs_tx_0_thsexit_dco_reg(&phy),
		PHY_0X5100_CORE_DIG_CLANE_0_RW_HS_TX_0_HS_TX_0_THSEXIT_DCO_REG_SHIFT,
		PHY_0X5100_CORE_DIG_CLANE_0_RW_HS_TX_0_HS_TX_0_THSEXIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5100_CORE_DIG_CLANE_0_RW_HS_TX_0, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5300_CORE_DIG_CLANE_1_RW_HS_TX_0);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_0__hs_tx_0_thsexit_dco_reg(&phy),
		PHY_0X5300_CORE_DIG_CLANE_1_RW_HS_TX_0_HS_TX_0_THSEXIT_DCO_REG_SHIFT,
		PHY_0X5300_CORE_DIG_CLANE_1_RW_HS_TX_0_HS_TX_0_THSEXIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5300_CORE_DIG_CLANE_1_RW_HS_TX_0, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5500_CORE_DIG_CLANE_2_RW_HS_TX_0);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_0__hs_tx_0_thsexit_dco_reg(&phy),
		PHY_0X5500_CORE_DIG_CLANE_2_RW_HS_TX_0_HS_TX_0_THSEXIT_DCO_REG_SHIFT,
		PHY_0X5500_CORE_DIG_CLANE_2_RW_HS_TX_0_HS_TX_0_THSEXIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5500_CORE_DIG_CLANE_2_RW_HS_TX_0, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X510D_CORE_DIG_CLANE_0_RW_HS_TX_13);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_13__hs_tx_13_tlptxoverlap_reg(&phy),
		PHY_0X510D_CORE_DIG_CLANE_0_RW_HS_TX_13_HS_TX_13_TLPTXOVERLAP_REG_SHIFT,
		PHY_0X510D_CORE_DIG_CLANE_0_RW_HS_TX_13_HS_TX_13_TLPTXOVERLAP_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X510D_CORE_DIG_CLANE_0_RW_HS_TX_13, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X530D_CORE_DIG_CLANE_1_RW_HS_TX_13);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_13__hs_tx_13_tlptxoverlap_reg(&phy),
		PHY_0X530D_CORE_DIG_CLANE_1_RW_HS_TX_13_HS_TX_13_TLPTXOVERLAP_REG_SHIFT,
		PHY_0X530D_CORE_DIG_CLANE_1_RW_HS_TX_13_HS_TX_13_TLPTXOVERLAP_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X530D_CORE_DIG_CLANE_1_RW_HS_TX_13, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X550D_CORE_DIG_CLANE_2_RW_HS_TX_13);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_13__hs_tx_13_tlptxoverlap_reg(&phy),
		PHY_0X550D_CORE_DIG_CLANE_2_RW_HS_TX_13_HS_TX_13_TLPTXOVERLAP_REG_SHIFT,
		PHY_0X550D_CORE_DIG_CLANE_2_RW_HS_TX_13_HS_TX_13_TLPTXOVERLAP_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X550D_CORE_DIG_CLANE_2_RW_HS_TX_13, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X510C_CORE_DIG_CLANE_0_RW_HS_TX_12);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_12__hs_tx_12_tlp11init_dco_reg(&phy),
		PHY_0X510C_CORE_DIG_CLANE_0_RW_HS_TX_12_HS_TX_12_TLP11INIT_DCO_REG_SHIFT,
		PHY_0X510C_CORE_DIG_CLANE_0_RW_HS_TX_12_HS_TX_12_TLP11INIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X510C_CORE_DIG_CLANE_0_RW_HS_TX_12, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X530C_CORE_DIG_CLANE_1_RW_HS_TX_12);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_12__hs_tx_12_tlp11init_dco_reg(&phy),
		PHY_0X530C_CORE_DIG_CLANE_1_RW_HS_TX_12_HS_TX_12_TLP11INIT_DCO_REG_SHIFT,
		PHY_0X530C_CORE_DIG_CLANE_1_RW_HS_TX_12_HS_TX_12_TLP11INIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X530C_CORE_DIG_CLANE_1_RW_HS_TX_12, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X550C_CORE_DIG_CLANE_2_RW_HS_TX_12);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_12__hs_tx_12_tlp11init_dco_reg(&phy),
		PHY_0X550C_CORE_DIG_CLANE_2_RW_HS_TX_12_HS_TX_12_TLP11INIT_DCO_REG_SHIFT,
		PHY_0X550C_CORE_DIG_CLANE_2_RW_HS_TX_12_HS_TX_12_TLP11INIT_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X550C_CORE_DIG_CLANE_2_RW_HS_TX_12, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X510B_CORE_DIG_CLANE_0_RW_HS_TX_11);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_11__hs_tx_11_tlpx_dco_reg(&phy),
		PHY_0X510B_CORE_DIG_CLANE_0_RW_HS_TX_11_HS_TX_11_TLPX_DCO_REG_SHIFT,
		PHY_0X510B_CORE_DIG_CLANE_0_RW_HS_TX_11_HS_TX_11_TLPX_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X510B_CORE_DIG_CLANE_0_RW_HS_TX_11, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X530B_CORE_DIG_CLANE_1_RW_HS_TX_11);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_11__hs_tx_11_tlpx_dco_reg(&phy),
		PHY_0X530B_CORE_DIG_CLANE_1_RW_HS_TX_11_HS_TX_11_TLPX_DCO_REG_SHIFT,
		PHY_0X530B_CORE_DIG_CLANE_1_RW_HS_TX_11_HS_TX_11_TLPX_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X530B_CORE_DIG_CLANE_1_RW_HS_TX_11, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X550B_CORE_DIG_CLANE_2_RW_HS_TX_11);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_11__hs_tx_11_tlpx_dco_reg(&phy),
		PHY_0X550B_CORE_DIG_CLANE_2_RW_HS_TX_11_HS_TX_11_TLPX_DCO_REG_SHIFT,
		PHY_0X550B_CORE_DIG_CLANE_2_RW_HS_TX_11_HS_TX_11_TLPX_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X550B_CORE_DIG_CLANE_2_RW_HS_TX_11, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X5107_CORE_DIG_CLANE_0_RW_HS_TX_7);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_7__hs_tx_7_t3prpr_dco_reg(&phy),
		PHY_0X5107_CORE_DIG_CLANE_0_RW_HS_TX_7_HS_TX_7_T3PRPR_DCO_REG_SHIFT,
		PHY_0X5107_CORE_DIG_CLANE_0_RW_HS_TX_7_HS_TX_7_T3PRPR_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5107_CORE_DIG_CLANE_0_RW_HS_TX_7, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5307_CORE_DIG_CLANE_1_RW_HS_TX_7);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_7__hs_tx_7_t3prpr_dco_reg(&phy),
		PHY_0X5307_CORE_DIG_CLANE_1_RW_HS_TX_7_HS_TX_7_T3PRPR_DCO_REG_SHIFT,
		PHY_0X5307_CORE_DIG_CLANE_1_RW_HS_TX_7_HS_TX_7_T3PRPR_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5307_CORE_DIG_CLANE_1_RW_HS_TX_7, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5507_CORE_DIG_CLANE_2_RW_HS_TX_7);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_7__hs_tx_7_t3prpr_dco_reg(&phy),
		PHY_0X5507_CORE_DIG_CLANE_2_RW_HS_TX_7_HS_TX_7_T3PRPR_DCO_REG_SHIFT,
		PHY_0X5507_CORE_DIG_CLANE_2_RW_HS_TX_7_HS_TX_7_T3PRPR_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5507_CORE_DIG_CLANE_2_RW_HS_TX_7, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X510A_CORE_DIG_CLANE_0_RW_HS_TX_10);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_10__hs_tx_10_tprebegin_reg(&phy),
		PHY_0X510A_CORE_DIG_CLANE_0_RW_HS_TX_10_HS_TX_10_TPREBEGIN_REG_SHIFT,
		PHY_0X510A_CORE_DIG_CLANE_0_RW_HS_TX_10_HS_TX_10_TPREBEGIN_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X510A_CORE_DIG_CLANE_0_RW_HS_TX_10, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X530A_CORE_DIG_CLANE_1_RW_HS_TX_10);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_10__hs_tx_10_tprebegin_reg(&phy),
		PHY_0X530A_CORE_DIG_CLANE_1_RW_HS_TX_10_HS_TX_10_TPREBEGIN_REG_SHIFT,
		PHY_0X530A_CORE_DIG_CLANE_1_RW_HS_TX_10_HS_TX_10_TPREBEGIN_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X530A_CORE_DIG_CLANE_1_RW_HS_TX_10, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X550A_CORE_DIG_CLANE_2_RW_HS_TX_10);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_10__hs_tx_10_tprebegin_reg(&phy),
		PHY_0X550A_CORE_DIG_CLANE_2_RW_HS_TX_10_HS_TX_10_TPREBEGIN_REG_SHIFT,
		PHY_0X550A_CORE_DIG_CLANE_2_RW_HS_TX_10_HS_TX_10_TPREBEGIN_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X550A_CORE_DIG_CLANE_2_RW_HS_TX_10, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X5101_CORE_DIG_CLANE_0_RW_HS_TX_1);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_1__hs_tx_1_tpost_reg(&phy),
		PHY_0X5101_CORE_DIG_CLANE_0_RW_HS_TX_1_HS_TX_1_TPOST_REG_SHIFT,
		PHY_0X5101_CORE_DIG_CLANE_0_RW_HS_TX_1_HS_TX_1_TPOST_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5101_CORE_DIG_CLANE_0_RW_HS_TX_1, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5301_CORE_DIG_CLANE_1_RW_HS_TX_1);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_1__hs_tx_1_tpost_reg(&phy),
		PHY_0X5301_CORE_DIG_CLANE_1_RW_HS_TX_1_HS_TX_1_TPOST_REG_SHIFT,
		PHY_0X5301_CORE_DIG_CLANE_1_RW_HS_TX_1_HS_TX_1_TPOST_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5301_CORE_DIG_CLANE_1_RW_HS_TX_1, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5501_CORE_DIG_CLANE_2_RW_HS_TX_1);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_1__hs_tx_1_tpost_reg(&phy),
		PHY_0X5501_CORE_DIG_CLANE_2_RW_HS_TX_1_HS_TX_1_TPOST_REG_SHIFT,
		PHY_0X5501_CORE_DIG_CLANE_2_RW_HS_TX_1_HS_TX_1_TPOST_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5501_CORE_DIG_CLANE_2_RW_HS_TX_1, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X5102_CORE_DIG_CLANE_0_RW_HS_TX_2);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_2__hs_tx_2_tcalpreamble_reg(&phy),
		PHY_0X5102_CORE_DIG_CLANE_0_RW_HS_TX_2_HS_TX_2_TCALPREAMBLE_REG_SHIFT,
		PHY_0X5102_CORE_DIG_CLANE_0_RW_HS_TX_2_HS_TX_2_TCALPREAMBLE_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5102_CORE_DIG_CLANE_0_RW_HS_TX_2, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5302_CORE_DIG_CLANE_1_RW_HS_TX_2);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_2__hs_tx_2_tcalpreamble_reg(&phy),
		PHY_0X5302_CORE_DIG_CLANE_1_RW_HS_TX_2_HS_TX_2_TCALPREAMBLE_REG_SHIFT,
		PHY_0X5302_CORE_DIG_CLANE_1_RW_HS_TX_2_HS_TX_2_TCALPREAMBLE_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5302_CORE_DIG_CLANE_1_RW_HS_TX_2, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5502_CORE_DIG_CLANE_2_RW_HS_TX_2);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_2__hs_tx_2_tcalpreamble_reg(&phy),
		PHY_0X5502_CORE_DIG_CLANE_2_RW_HS_TX_2_HS_TX_2_TCALPREAMBLE_REG_SHIFT,
		PHY_0X5502_CORE_DIG_CLANE_2_RW_HS_TX_2_HS_TX_2_TCALPREAMBLE_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5502_CORE_DIG_CLANE_2_RW_HS_TX_2, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X5108_CORE_DIG_CLANE_0_RW_HS_TX_8);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_8__hs_tx_8_tlp11end_dco_reg(&phy),
		PHY_0X5108_CORE_DIG_CLANE_0_RW_HS_TX_8_HS_TX_8_TLP11END_DCO_REG_SHIFT,
		PHY_0X5108_CORE_DIG_CLANE_0_RW_HS_TX_8_HS_TX_8_TLP11END_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5108_CORE_DIG_CLANE_0_RW_HS_TX_8, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5308_CORE_DIG_CLANE_1_RW_HS_TX_8);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_8__hs_tx_8_tlp11end_dco_reg(&phy),
		PHY_0X5308_CORE_DIG_CLANE_1_RW_HS_TX_8_HS_TX_8_TLP11END_DCO_REG_SHIFT,
		PHY_0X5308_CORE_DIG_CLANE_1_RW_HS_TX_8_HS_TX_8_TLP11END_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5308_CORE_DIG_CLANE_1_RW_HS_TX_8, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5508_CORE_DIG_CLANE_2_RW_HS_TX_8);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_8__hs_tx_8_tlp11end_dco_reg(&phy),
		PHY_0X5508_CORE_DIG_CLANE_2_RW_HS_TX_8_HS_TX_8_TLP11END_DCO_REG_SHIFT,
		PHY_0X5508_CORE_DIG_CLANE_2_RW_HS_TX_8_HS_TX_8_TLP11END_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5508_CORE_DIG_CLANE_2_RW_HS_TX_8, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X5109_CORE_DIG_CLANE_0_RW_HS_TX_9);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_9__hs_tx_9_t3post_dco_reg(&phy),
		PHY_0X5109_CORE_DIG_CLANE_0_RW_HS_TX_9_HS_TX_9_T3POST_DCO_REG_SHIFT,
		PHY_0X5109_CORE_DIG_CLANE_0_RW_HS_TX_9_HS_TX_9_T3POST_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5109_CORE_DIG_CLANE_0_RW_HS_TX_9, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5309_CORE_DIG_CLANE_1_RW_HS_TX_9);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_9__hs_tx_9_t3post_dco_reg(&phy),
		PHY_0X5309_CORE_DIG_CLANE_1_RW_HS_TX_9_HS_TX_9_T3POST_DCO_REG_SHIFT,
		PHY_0X5309_CORE_DIG_CLANE_1_RW_HS_TX_9_HS_TX_9_T3POST_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5309_CORE_DIG_CLANE_1_RW_HS_TX_9, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X5509_CORE_DIG_CLANE_2_RW_HS_TX_9);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_9__hs_tx_9_t3post_dco_reg(&phy),
		PHY_0X5509_CORE_DIG_CLANE_2_RW_HS_TX_9_HS_TX_9_T3POST_DCO_REG_SHIFT,
		PHY_0X5509_CORE_DIG_CLANE_2_RW_HS_TX_9_HS_TX_9_T3POST_DCO_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X5509_CORE_DIG_CLANE_2_RW_HS_TX_9, value, DIRECT_WRITE);
	DSI_DEBUG("caclculate param end\n");

	DPU_REG_WRITE(hw, PHY_0X5103_CORE_DIG_CLANE_0_RW_HS_TX_3, 0x8000, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5303_CORE_DIG_CLANE_1_RW_HS_TX_3, 0x8000, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5503_CORE_DIG_CLANE_2_RW_HS_TX_3, 0x8000, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5104_CORE_DIG_CLANE_0_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5304_CORE_DIG_CLANE_1_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5504_CORE_DIG_CLANE_2_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5104_CORE_DIG_CLANE_0_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5304_CORE_DIG_CLANE_1_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5504_CORE_DIG_CLANE_2_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5104_CORE_DIG_CLANE_0_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5304_CORE_DIG_CLANE_1_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5504_CORE_DIG_CLANE_2_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5104_CORE_DIG_CLANE_0_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5304_CORE_DIG_CLANE_1_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5504_CORE_DIG_CLANE_2_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5104_CORE_DIG_CLANE_0_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5304_CORE_DIG_CLANE_1_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5504_CORE_DIG_CLANE_2_RW_HS_TX_4, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5105_CORE_DIG_CLANE_0_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5305_CORE_DIG_CLANE_1_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5505_CORE_DIG_CLANE_2_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5105_CORE_DIG_CLANE_0_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5305_CORE_DIG_CLANE_1_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5505_CORE_DIG_CLANE_2_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5105_CORE_DIG_CLANE_0_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5305_CORE_DIG_CLANE_1_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5505_CORE_DIG_CLANE_2_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5105_CORE_DIG_CLANE_0_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5305_CORE_DIG_CLANE_1_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5505_CORE_DIG_CLANE_2_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5105_CORE_DIG_CLANE_0_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5305_CORE_DIG_CLANE_1_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5505_CORE_DIG_CLANE_2_RW_HS_TX_5, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5106_CORE_DIG_CLANE_0_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5306_CORE_DIG_CLANE_1_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5506_CORE_DIG_CLANE_2_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5106_CORE_DIG_CLANE_0_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5306_CORE_DIG_CLANE_1_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5506_CORE_DIG_CLANE_2_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5106_CORE_DIG_CLANE_0_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5306_CORE_DIG_CLANE_1_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5506_CORE_DIG_CLANE_2_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5106_CORE_DIG_CLANE_0_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5306_CORE_DIG_CLANE_1_RW_HS_TX_6, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5506_CORE_DIG_CLANE_2_RW_HS_TX_6, 0x0, DIRECT_WRITE);

	DSI_DEBUG("caclculate param beg\n");
	value = DPU_REG_READ(hw, PHY_0X510E_CORE_DIG_CLANE_0_RW_HS_TX_14);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_14__hs_tx_14_tlpx_wck_reg(&phy),
		PHY_0X510E_CORE_DIG_CLANE_0_RW_HS_TX_14_HS_TX_14_TLPX_WCK_REG_SHIFT,
		PHY_0X510E_CORE_DIG_CLANE_0_RW_HS_TX_14_HS_TX_14_TLPX_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X510E_CORE_DIG_CLANE_0_RW_HS_TX_14, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X530E_CORE_DIG_CLANE_1_RW_HS_TX_14);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_14__hs_tx_14_tlpx_wck_reg(&phy),
		PHY_0X530E_CORE_DIG_CLANE_1_RW_HS_TX_14_HS_TX_14_TLPX_WCK_REG_SHIFT,
		PHY_0X530E_CORE_DIG_CLANE_1_RW_HS_TX_14_HS_TX_14_TLPX_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X530E_CORE_DIG_CLANE_1_RW_HS_TX_14, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X550E_CORE_DIG_CLANE_2_RW_HS_TX_14);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_14__hs_tx_14_tlpx_wck_reg(&phy),
		PHY_0X550E_CORE_DIG_CLANE_2_RW_HS_TX_14_HS_TX_14_TLPX_WCK_REG_SHIFT,
		PHY_0X550E_CORE_DIG_CLANE_2_RW_HS_TX_14_HS_TX_14_TLPX_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X550E_CORE_DIG_CLANE_2_RW_HS_TX_14, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X510F_CORE_DIG_CLANE_0_RW_HS_TX_15);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_15__hs_tx_15_t3prpr_wck_reg(&phy),
		PHY_0X510F_CORE_DIG_CLANE_0_RW_HS_TX_15_HS_TX_15_T3PRPR_WCK_REG_SHIFT,
		PHY_0X510F_CORE_DIG_CLANE_0_RW_HS_TX_15_HS_TX_15_T3PRPR_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X510F_CORE_DIG_CLANE_0_RW_HS_TX_15, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X530F_CORE_DIG_CLANE_1_RW_HS_TX_15);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_15__hs_tx_15_t3prpr_wck_reg(&phy),
		PHY_0X530F_CORE_DIG_CLANE_1_RW_HS_TX_15_HS_TX_15_T3PRPR_WCK_REG_SHIFT,
		PHY_0X530F_CORE_DIG_CLANE_1_RW_HS_TX_15_HS_TX_15_T3PRPR_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X530F_CORE_DIG_CLANE_1_RW_HS_TX_15, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X550F_CORE_DIG_CLANE_2_RW_HS_TX_15);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_15__hs_tx_15_t3prpr_wck_reg(&phy),
		PHY_0X550F_CORE_DIG_CLANE_2_RW_HS_TX_15_HS_TX_15_T3PRPR_WCK_REG_SHIFT,
		PHY_0X550F_CORE_DIG_CLANE_2_RW_HS_TX_15_HS_TX_15_T3PRPR_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X550F_CORE_DIG_CLANE_2_RW_HS_TX_15, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X511B_CORE_DIG_CLANE_0_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
		PHY_0X511B_CORE_DIG_CLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
		PHY_0X511B_CORE_DIG_CLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X511B_CORE_DIG_CLANE_0_RW_HS_TX_16, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X531B_CORE_DIG_CLANE_1_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
		PHY_0X531B_CORE_DIG_CLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
		PHY_0X531B_CORE_DIG_CLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X531B_CORE_DIG_CLANE_1_RW_HS_TX_16, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X551B_CORE_DIG_CLANE_2_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
		PHY_0X551B_CORE_DIG_CLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
		PHY_0X551B_CORE_DIG_CLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X551B_CORE_DIG_CLANE_2_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X511B_CORE_DIG_CLANE_0_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
		PHY_0X511B_CORE_DIG_CLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
		PHY_0X511B_CORE_DIG_CLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X511B_CORE_DIG_CLANE_0_RW_HS_TX_16, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X531B_CORE_DIG_CLANE_1_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
		PHY_0X531B_CORE_DIG_CLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
		PHY_0X531B_CORE_DIG_CLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X531B_CORE_DIG_CLANE_1_RW_HS_TX_16, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X551B_CORE_DIG_CLANE_2_RW_HS_TX_16);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
		PHY_0X551B_CORE_DIG_CLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
		PHY_0X551B_CORE_DIG_CLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X551B_CORE_DIG_CLANE_2_RW_HS_TX_16, value, DIRECT_WRITE);

	value = DPU_REG_READ(hw, PHY_0X511F_CORE_DIG_CLANE_0_RW_HS_TX_17);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
		PHY_0X511F_CORE_DIG_CLANE_0_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
		PHY_0X511F_CORE_DIG_CLANE_0_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X511F_CORE_DIG_CLANE_0_RW_HS_TX_17, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X531F_CORE_DIG_CLANE_1_RW_HS_TX_17);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
		PHY_0X531F_CORE_DIG_CLANE_1_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
		PHY_0X531F_CORE_DIG_CLANE_1_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X531F_CORE_DIG_CLANE_1_RW_HS_TX_17, value, DIRECT_WRITE);
	value = DPU_REG_READ(hw, PHY_0X551F_CORE_DIG_CLANE_2_RW_HS_TX_17);
	value = MERGE_MASK_BITS(value,
		core_dig_clane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
		PHY_0X551F_CORE_DIG_CLANE_2_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
		PHY_0X551F_CORE_DIG_CLANE_2_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK);
	DPU_REG_WRITE(hw, PHY_0X551F_CORE_DIG_CLANE_2_RW_HS_TX_17, value, DIRECT_WRITE);
	DSI_DEBUG("caclculate param end\n");

	DPU_REG_WRITE(hw, PHY_0X5043_CORE_DIG_CLANE_0_RW_LP_3, 0x1e, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5243_CORE_DIG_CLANE_1_RW_LP_3, 0x1e, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X5443_CORE_DIG_CLANE_2_RW_LP_3, 0x1e, DIRECT_WRITE);
}

uint32_t dsi_hw_phy_get_eq_parms(struct dpu_hw_blk *hw)
{
	uint32_t setr;

	setr = DPU_REG_READ(hw, PHY_0X1C2F_CORE_DIG_IOCTRL_R_AFE_CB_CTRL_2_15);

	// setr = setr & PHY_0X1C2F_OA_SETR_MASK >> PHY_0X1C2F_OA_SETR_SHIFT;

	return setr;

}

void dsi_hw_phy_hibernate_exit(struct dpu_hw_blk *hw)
{
	/* for ulps exit */
	DPU_REG_WRITE(hw, PHY_0X0E70_PPI_RW_TX_HIBERNATE_CFG_0, 1, DIRECT_WRITE);
	DPU_REG_WRITE(hw, PHY_0X0E70_PPI_RW_TX_HIBERNATE_CFG_0, 0, DIRECT_WRITE);
}

void dsi_hw_phy_hibernate_exit_with_cmdlist(struct dpu_hw_blk *hw, int64_t node_id)
{
	DPU_REG_WRITE_WITH_NODE_ID(hw, node_id, PHY_0X0E70_PPI_RW_TX_HIBERNATE_CFG_0, 1);
	DPU_REG_WRITE_WITH_NODE_ID(hw, node_id, PHY_0X0E70_PPI_RW_TX_HIBERNATE_CFG_0, 0);
}

static void dsi_hw_phy_prbs_init(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	/* set PG_MODE to PRBS9 */
	if (cfg->phy_parms.phy_type == DSI_PHY_TYPE_DPHY) {
		DPU_REG_WRITE(hw, PHY_0X2000_PPI_RW_DPHY_LANE0_LBERT_0, 0x700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X2200_PPI_RW_DPHY_LANE1_LBERT_0, 0x700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X2400_PPI_RW_DPHY_LANE2_LBERT_0, 0x700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X2600_PPI_RW_DPHY_LANE3_LBERT_0, 0x700, DIRECT_WRITE);
	} else { /* DSI_PHY_TYPE_CPHY */
		DPU_REG_WRITE(hw, PHY_0X4000_PPI_RW_CPHY_TRIO0_LBERT_0, 0x700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X4200_PPI_RW_CPHY_TRIO1_LBERT_0, 0x700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X4400_PPI_RW_CPHY_TRIO2_LBERT_0, 0x700, DIRECT_WRITE);
	}
}

int dsi_hw_phy_init(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	struct dsi_phy_cfg *phy;

	phy = &cfg->phy_parms;

	DSI_DEBUG("+\n");

	if (phy->phy_sel == SNPS_CDPHY_ASIC) {
		DSI_DEBUG("Select ASIC CDPHY!\n");

		dsi_hw_phy_tx_common_cfg1(hw, phy->phy_hs_speed);

		if (phy->phy_type == DSI_PHY_TYPE_DPHY)
			dphy_hw_tx_cfg1(hw, phy->phy_hs_speed);
		else if (phy->phy_type == DSI_PHY_TYPE_CPHY)
			cphy_hw_tx_cfg1(hw, phy->phy_hs_speed);

		dsi_hw_phy_tx_common_cfg2(hw, phy->phy_hs_speed, phy->phy_type);

		if (phy->phy_type == DSI_PHY_TYPE_DPHY)
			dphy_hw_tx_cfg2(hw, phy->phy_hs_speed);
		else if (phy->phy_type == DSI_PHY_TYPE_CPHY)
			cphy_hw_tx_cfg2(hw, phy->phy_hs_speed);

		dsi_hw_phy_amplitude_cfg(hw, cfg);
		dsi_hw_phy_set_eq(hw, cfg);
		dsi_hw_boost_cfg(hw, cfg);

		if (cfg->prbs_en)
			dsi_hw_phy_prbs_init(hw, cfg);

		DSI_DEBUG("ASIC CDPHY init done!\n");

	}

	DSI_DEBUG("-\n");

	return 0;
}

int dsi_hw_phy_wait_ready(struct dpu_hw_blk *hw, struct dsi_phy_cfg *cfg)
{
	int ret = 0;

	DSI_ERROR("not support for phy %d", cfg->phy_sel);
	ret = -1;

	return ret;
}

void dsi_hw_phy_deinit(struct dpu_hw_blk *hw, struct dsi_phy_cfg *cfg)
{
	if (cfg->phy_sel == SNPS_CDPHY_ASIC)
		DSI_DEBUG("DSI phy hw deinit\n");

}

void dsi_hw_phy_deep_lp11_ctrl(struct dpu_hw_blk *hw, bool enter)
{
	uint32_t value;
	uint32_t enable = enter ? 1 : 0;

	value = DPU_REG_READ(hw, PHY_0X0E71_PPI_RW_TX_HIBERNATE_CFG_1);
	value = MERGE_MASK_BITS(value, enable,
		PHY_0X0E71_PPI_RW_TX_HIBERNATE_CFG_1_DEEP_LP11_EN_OVR_VAL_SHIFT,
		PHY_0X0E71_PPI_RW_TX_HIBERNATE_CFG_1_DEEP_LP11_EN_OVR_VAL_MASK);
	DPU_REG_WRITE(hw, PHY_0X0E71_PPI_RW_TX_HIBERNATE_CFG_1, value, DIRECT_WRITE);
	value = MERGE_MASK_BITS(value, enable,
		PHY_0X0E71_PPI_RW_TX_HIBERNATE_CFG_1_DEEP_LP11_EN_OVR_EN_SHIFT,
		PHY_0X0E71_PPI_RW_TX_HIBERNATE_CFG_1_DEEP_LP11_EN_OVR_EN_MASK);
	DPU_REG_WRITE(hw, PHY_0X0E71_PPI_RW_TX_HIBERNATE_CFG_1, value, DIRECT_WRITE);
}

void dsi_hw_phy_prbs_en(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	if (cfg->phy_parms.phy_type == DSI_PHY_TYPE_DPHY) {
		/* LBERT_PG_START_OVR_VAL */
		DPU_REG_WRITE(hw, PHY_0X2000_PPI_RW_DPHY_LANE0_LBERT_0, 0x1700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X2200_PPI_RW_DPHY_LANE1_LBERT_0, 0x1700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X2400_PPI_RW_DPHY_LANE2_LBERT_0, 0x1700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X2600_PPI_RW_DPHY_LANE3_LBERT_0, 0x1700, DIRECT_WRITE);

		/* LBERT_PG_START_OVR_EN */
		DPU_REG_WRITE(hw, PHY_0X2000_PPI_RW_DPHY_LANE0_LBERT_0, 0x3700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X2200_PPI_RW_DPHY_LANE1_LBERT_0, 0x3700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X2400_PPI_RW_DPHY_LANE2_LBERT_0, 0x3700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X2600_PPI_RW_DPHY_LANE3_LBERT_0, 0x3700, DIRECT_WRITE);

		/* LBERT_DPHY_TXDATATRANSFERENHS_DATA */
		DPU_REG_WRITE(hw, PHY_0X0E14_PPI_RW_LB_DPHY_BURST_START, 0x4, DIRECT_WRITE);

		/* transfer enable */
		DPU_REG_WRITE(hw, PHY_0X0E14_PPI_RW_LB_DPHY_BURST_START, 0x5, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X0E14_PPI_RW_LB_DPHY_BURST_START, 0x7, DIRECT_WRITE);
	} else { /* DSI_PHY_TYPE_CPHY */
		/* LBERT_PG_START_OVR_VAL */
		DPU_REG_WRITE(hw, PHY_0X4000_PPI_RW_CPHY_TRIO0_LBERT_0, 0x1700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X4200_PPI_RW_CPHY_TRIO1_LBERT_0, 0x1700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X4400_PPI_RW_CPHY_TRIO2_LBERT_0, 0x1700, DIRECT_WRITE);

		/* LBERT_PG_START_OVR_EN */
		DPU_REG_WRITE(hw, PHY_0X4000_PPI_RW_CPHY_TRIO0_LBERT_0, 0x3700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X4200_PPI_RW_CPHY_TRIO1_LBERT_0, 0x3700, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X4400_PPI_RW_CPHY_TRIO2_LBERT_0, 0x3700, DIRECT_WRITE);

		/* transfer enable */
		DPU_REG_WRITE(hw, PHY_0X0E15_PPI_RW_LB_CPHY_BURST_START, 0x2, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X0E15_PPI_RW_LB_CPHY_BURST_START, 0x3, DIRECT_WRITE);
	}
}

void dsi_hw_phy_dyn_freq_pll_disable(struct dpu_hw_blk *hw)
{
	/* disable lp-dco clock */
	// DPU_BITMASK_WRITE(hw, PHY_0X1C49_CORE_DIG_RW_COMMON_9, 0,
	// 	PHY_0X1C49_LP_DCO_CLK_DYN_GATING_SHIFT,
	// 	PHY_0X1C49_LP_DCO_CLK_DYN_GATING_MASK, DIRECT_WRITE);

	// /* clear entire ssc logic */
	// DPU_BITMASK_WRITE(hw, PHY_0X0E64_PPI_RW_PLL_STARTUP_CFG_4, 0,
	// 	PHY_0X0E64_SSC_RESET_N_SHIFT,
	// 	PHY_0X0E64_SSC_RESET_N_MASK, DIRECT_WRITE);
}

void dsi_hw_phy_dyn_freq_pll_enable(struct dpu_hw_blk *hw)
{
	/* enable lp-dco clock */
	// DPU_BITMASK_WRITE(hw, PHY_0X1C49_CORE_DIG_RW_COMMON_9, 1,
	// 	PHY_0X1C49_LP_DCO_CLK_DYN_GATING_SHIFT,
	// 	PHY_0X1C49_LP_DCO_CLK_DYN_GATING_MASK, DIRECT_WRITE);

	// /* enable ssc logic */
	// DPU_BITMASK_WRITE(hw, PHY_0X0E64_PPI_RW_PLL_STARTUP_CFG_4, 1,
	// 	PHY_0X0E64_SSC_RESET_N_SHIFT,
	// 	PHY_0X0E64_SSC_RESET_N_MASK, DIRECT_WRITE);
}

void dsi_hw_phy_mipi_dphy_init(struct dpu_hw_blk *hw, uint8_t value, bool is_switch)
{

	if (!is_switch) {
		DPU_REG_WRITE(hw, PHY_0X0E90_PPI_RW_TXHS_SHADOW_0, value, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X311B_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_11, value, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X331B_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_11, value, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X351B_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_11, value, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X371B_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_11, value, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X391B_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_11, value, DIRECT_WRITE);
		return;
	}

	if (g_mipi_freq_hopping_switch) {
		DPU_REG_WRITE(hw, PHY_0X0E90_PPI_RW_TXHS_SHADOW_0, 0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X311B_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_11, 0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X331B_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_11, 0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X351B_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_11, 0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X371B_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_11, 0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X391B_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_11, 0, DIRECT_WRITE);
	} else {
		DPU_REG_WRITE(hw, PHY_0X0E90_PPI_RW_TXHS_SHADOW_0, 0, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X311B_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_11, 1, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X331B_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_11, 1, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X351B_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_11, 1, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X371B_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_11, 1, DIRECT_WRITE);
		DPU_REG_WRITE(hw, PHY_0X391B_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_11, 1, DIRECT_WRITE);
	}
}

/* dphy program a is configured an odd number of times */
static void dsi_hw_dphy_mipi_freq_update(struct dpu_hw_blk *hw, uint32_t lanerate, bool is_odd)
{
	struct phy_parameter phy = {0};

	phy_parameter_asic(lanerate, DSI_PHY_TYPE_DPHY, &phy);

	if (is_odd) {
		/* update dphy lane thstrail */
		DPU_BITMASK_WRITE(hw, PHY_0X3110_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_0,
			core_dig_dlane_clk_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
			PHY_0X3110_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_SHIFT,
			PHY_0X3110_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3310_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_0,
			core_dig_dlane_clk_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
			PHY_0X3310_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_SHIFT,
			PHY_0X3310_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3510_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_0,
			core_dig_dlane_clk_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
			PHY_0X3510_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_SHIFT,
			PHY_0X3510_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3710_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_0,
			core_dig_dlane_clk_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
			PHY_0X3710_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_SHIFT,
			PHY_0X3710_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_MASK, DIRECT_WRITE);

		/* update dphy lane thszero */
		DPU_BITMASK_WRITE(hw, PHY_0X3111_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_1,
			core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3111_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_SHIFT,
			PHY_0X3111_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3311_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_1,
			core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3311_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_SHIFT,
			PHY_0X3311_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3511_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_1,
			core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3511_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_SHIFT,
			PHY_0X3511_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3711_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_1,
			core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3711_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_SHIFT,
			PHY_0X3711_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_MASK, DIRECT_WRITE);

		/* update dphy lane tlptxoverlap */
		DPU_BITMASK_WRITE(hw, PHY_0X3113_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_3,
			core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3113_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3113_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3313_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_3,
			core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3313_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3313_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3513_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_3,
			core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3513_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3513_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3713_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_3,
			core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3713_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3713_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		/* update dphy lane tlpx_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3114_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_4,
			core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3114_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_SHIFT,
			PHY_0X3114_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3314_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_4,
			core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3314_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_SHIFT,
			PHY_0X3314_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3514_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_4,
			core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3514_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_SHIFT,
			PHY_0X3514_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3714_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_4,
			core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3714_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_SHIFT,
			PHY_0X3714_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy lane thstrail_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3115_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_5,
			core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3115_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3115_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3315_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_5,
			core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3315_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3315_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3515_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_5,
			core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3515_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3515_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3715_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_5,
			core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3715_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3715_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy lane tlp11end_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3116_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_6,
			core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3116_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_SHIFT,
			PHY_0X3116_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3316_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_6,
			core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3316_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_SHIFT,
			PHY_0X3316_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3516_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_6,
			core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3516_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_SHIFT,
			PHY_0X3516_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3716_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_6,
			core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3716_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_SHIFT,
			PHY_0X3716_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy lane thsprpr_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3118_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_8,
			core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3118_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3118_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3318_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_8,
			core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3318_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3318_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3518_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_8,
			core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3518_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3518_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3718_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_8,
			core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3718_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3718_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy lane tlpt11init_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3119_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_9,
			core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X3119_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X3119_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3319_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_9,
			core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X3319_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X3319_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3519_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_9,
			core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X3519_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X3519_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3719_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_9,
			core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X3719_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X3719_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy lane thsexit_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X311A_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_10,
			core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X311A_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_SHIFT,
			PHY_0X311A_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X331A_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_10,
			core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X331A_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_SHIFT,
			PHY_0X331A_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X351A_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_10,
			core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X351A_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_SHIFT,
			PHY_0X351A_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X371A_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_10,
			core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X371A_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_SHIFT,
			PHY_0X371A_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy clk thstrail */
		DPU_BITMASK_WRITE(hw, PHY_0X3910_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_0,
			core_dig_dlane_clk_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3910_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_SHIFT,
			PHY_0X3910_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_0_HS_TX_SHADOW_THSTRAIL_REG_MASK, DIRECT_WRITE);

		/* update dphy clk thszero */
		DPU_BITMASK_WRITE(hw, PHY_0X3911_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_1,
			core_dig_dlane_clk_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3911_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_SHIFT,
			PHY_0X3911_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_1_HS_TX_SHADOW_THSZERO_REG_MASK, DIRECT_WRITE);

		/* update dphy clk tclkpre */
		DPU_BITMASK_WRITE(hw, PHY_0X3912_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_2,
			core_dig_dlane_clk_rw_hs_tx_2__hs_tx_2_tclkpre_reg(&phy),
			PHY_0X3912_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_2_HS_TX_SHADOW_TCLKPRE_REG_SHIFT,
			PHY_0X3912_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_2_HS_TX_SHADOW_TCLKPRE_REG_MASK, DIRECT_WRITE);

		/* update dphy clk tlptxoverlap */
		DPU_BITMASK_WRITE(hw, PHY_0X3913_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_3,
			core_dig_dlane_clk_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3913_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3913_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_3_HS_TX_SHADOW_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		/* update dphy clk tlpx_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3914_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_4,
			core_dig_dlane_clk_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3914_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_SHIFT,
			PHY_0X3914_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_4_HS_TX_SHADOW_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy clk thstrail_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3915_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_5,
			core_dig_dlane_clk_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3915_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3915_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_5_HS_TX_SHADOW_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy clk tlpt11end_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3916_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_6,
			core_dig_dlane_clk_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3916_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_SHIFT,
			PHY_0X3916_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_6_HS_TX_SHADOW_TLP11END_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy clk tlpt11init_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3919_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_9,
			core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X3919_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X3919_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_9_HS_TX_SHADOW_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy clk tclkpost */
		DPU_BITMASK_WRITE(hw, PHY_0X3917_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_7,
			core_dig_dlane_clk_rw_hs_tx_8__hs_tx_8_tclkpost_reg(&phy),
			PHY_0X3917_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_7_HS_TX_SHADOW_TCLKPOST_REG_SHIFT,
			PHY_0X3917_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_7_HS_TX_SHADOW_TCLKPOST_REG_MASK, DIRECT_WRITE);

		/* update dphy clk thsprpr_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X3918_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_8,
			core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3918_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3918_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_8_HS_TX_SHADOW_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		/* update dphy clk thsexit_dco */
		DPU_BITMASK_WRITE(hw, PHY_0X391A_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_10,
			core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X391A_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_SHIFT,
			PHY_0X391A_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_10_HS_TX_SHADOW_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		/* txreadyhs counter val dphy */
		DPU_BITMASK_WRITE(hw, PHY_0X0E92_PPI_RW_TXHS_SHADOW_2,
			ppi_rw_txhs_cfg_2__txreadyhs_counter_val_dphy(&phy),
			PHY_0X0E92_PPI_RW_TXHS_SHADOW_2_TXHS_SHADOW_TXREADYHS_COUNTER_VAL_DPHY_SHIFT,
			PHY_0X0E92_PPI_RW_TXHS_SHADOW_2_TXHS_SHADOW_TXREADYHS_COUNTER_VAL_DPHY_MASK, DIRECT_WRITE);

		/* txreadyhs counter val dphy clk lane pre done */
		DPU_BITMASK_WRITE(hw, PHY_0X0E93_PPI_RW_TXHS_SHADOW_3,
			ppi_rw_txhs_cfg_3__txreadyhs_counter_dphy_clklane_predone(&phy),
			PHY_0X0E93_PPI_RW_TXHS_SHADOW_3_TXHS_SHADOW_TXREADYHS_COUNTER_DPHY_CLKLANE_PREDONE_SHIFT,
			PHY_0X0E93_PPI_RW_TXHS_SHADOW_3_TXHS_SHADOW_TXREADYHS_COUNTER_DPHY_CLKLANE_PREDONE_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X391C_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_12,
			core_dig_dlane_clk_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X391C_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_SHIFT,
			PHY_0X391C_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X391D_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_13,
			core_dig_dlane_clk_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X391D_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_SHIFT,
			PHY_0X391D_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X391E_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X391E_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X391E_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X391E_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X391E_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X391E_CORE_DIG_DLANE_CLK_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		/* thsprpr wck */
		DPU_BITMASK_WRITE(hw, PHY_0X311C_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_12,
			core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X311C_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_SHIFT,
			PHY_0X311C_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X331C_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_12,
			core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X331C_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_SHIFT,
			PHY_0X331C_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X351C_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_12,
			core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X351C_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_SHIFT,
			PHY_0X351C_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X371C_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_12,
			core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X371C_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_SHIFT,
			PHY_0X371C_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_12_HS_TX_SHADOW_THSPRPR_WCK_REG_MASK, DIRECT_WRITE);

		/* tlpx wck */
		DPU_BITMASK_WRITE(hw, PHY_0X311D_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_13,
			core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X311D_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_SHIFT,
			PHY_0X311D_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X331D_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_13,
			core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X331D_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_SHIFT,
			PHY_0X331D_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X351D_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_13,
			core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X351D_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_SHIFT,
			PHY_0X351D_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X371D_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_13,
			core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X371D_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_SHIFT,
			PHY_0X371D_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_13_HS_TX_SHADOW_TLPX_WCK_REG_MASK, DIRECT_WRITE);

		/* tlptxoverlap wck */
		DPU_BITMASK_WRITE(hw, PHY_0X311E_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X311E_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X311E_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X331E_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X331E_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X331E_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X351E_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X351E_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X351E_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X371E_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X371E_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X371E_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		/* tlptxdinoverlap wck */
		DPU_BITMASK_WRITE(hw, PHY_0X311E_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X311E_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X311E_CORE_DIG_DLANE_0_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X331E_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X331E_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X331E_CORE_DIG_DLANE_1_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X351E_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X351E_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X351E_CORE_DIG_DLANE_2_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X371E_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_14,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X371E_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X371E_CORE_DIG_DLANE_3_RW_HS_TX_SHADOW_14_HS_TX_SHADOW_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);
	} else {
		DPU_BITMASK_WRITE(hw, PHY_0X3100_CORE_DIG_DLANE_0_RW_HS_TX_0,
			core_dig_dlane_X_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
			PHY_0X3100_CORE_DIG_DLANE_0_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
			PHY_0X3100_CORE_DIG_DLANE_0_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3300_CORE_DIG_DLANE_1_RW_HS_TX_0,
			core_dig_dlane_X_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
			PHY_0X3300_CORE_DIG_DLANE_1_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
			PHY_0X3300_CORE_DIG_DLANE_1_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3500_CORE_DIG_DLANE_2_RW_HS_TX_0,
			core_dig_dlane_X_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
			PHY_0X3500_CORE_DIG_DLANE_2_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
			PHY_0X3500_CORE_DIG_DLANE_2_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3700_CORE_DIG_DLANE_3_RW_HS_TX_0,
			core_dig_dlane_X_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
			PHY_0X3700_CORE_DIG_DLANE_3_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
			PHY_0X3700_CORE_DIG_DLANE_3_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3101_CORE_DIG_DLANE_0_RW_HS_TX_1,
			core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3101_CORE_DIG_DLANE_0_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
			PHY_0X3101_CORE_DIG_DLANE_0_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3301_CORE_DIG_DLANE_1_RW_HS_TX_1,
			core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3301_CORE_DIG_DLANE_1_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
			PHY_0X3301_CORE_DIG_DLANE_1_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3501_CORE_DIG_DLANE_2_RW_HS_TX_1,
			core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3501_CORE_DIG_DLANE_2_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
			PHY_0X3501_CORE_DIG_DLANE_2_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3701_CORE_DIG_DLANE_3_RW_HS_TX_1,
			core_dig_dlane_X_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3701_CORE_DIG_DLANE_3_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
			PHY_0X3701_CORE_DIG_DLANE_3_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3103_CORE_DIG_DLANE_0_RW_HS_TX_3,
			core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3103_CORE_DIG_DLANE_0_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3103_CORE_DIG_DLANE_0_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3303_CORE_DIG_DLANE_1_RW_HS_TX_3,
			core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3303_CORE_DIG_DLANE_1_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3303_CORE_DIG_DLANE_1_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3503_CORE_DIG_DLANE_2_RW_HS_TX_3,
			core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3503_CORE_DIG_DLANE_2_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3503_CORE_DIG_DLANE_2_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3703_CORE_DIG_DLANE_3_RW_HS_TX_3,
			core_dig_dlane_X_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3703_CORE_DIG_DLANE_3_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3703_CORE_DIG_DLANE_3_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3104_CORE_DIG_DLANE_0_RW_HS_TX_4,
			core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3104_CORE_DIG_DLANE_0_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
			PHY_0X3104_CORE_DIG_DLANE_0_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3304_CORE_DIG_DLANE_1_RW_HS_TX_4,
			core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3304_CORE_DIG_DLANE_1_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
			PHY_0X3304_CORE_DIG_DLANE_1_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3504_CORE_DIG_DLANE_2_RW_HS_TX_4,
			core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3504_CORE_DIG_DLANE_2_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
			PHY_0X3504_CORE_DIG_DLANE_2_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3704_CORE_DIG_DLANE_3_RW_HS_TX_4,
			core_dig_dlane_X_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3704_CORE_DIG_DLANE_3_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
			PHY_0X3704_CORE_DIG_DLANE_3_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3105_CORE_DIG_DLANE_0_RW_HS_TX_5,
			core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3105_CORE_DIG_DLANE_0_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3105_CORE_DIG_DLANE_0_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3305_CORE_DIG_DLANE_1_RW_HS_TX_5,
			core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3305_CORE_DIG_DLANE_1_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3305_CORE_DIG_DLANE_1_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3505_CORE_DIG_DLANE_2_RW_HS_TX_5,
			core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3505_CORE_DIG_DLANE_2_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3505_CORE_DIG_DLANE_2_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3705_CORE_DIG_DLANE_3_RW_HS_TX_5,
			core_dig_dlane_X_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3705_CORE_DIG_DLANE_3_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3705_CORE_DIG_DLANE_3_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3106_CORE_DIG_DLANE_0_RW_HS_TX_6,
			core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3106_CORE_DIG_DLANE_0_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
			PHY_0X3106_CORE_DIG_DLANE_0_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3306_CORE_DIG_DLANE_1_RW_HS_TX_6,
			core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3306_CORE_DIG_DLANE_1_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
			PHY_0X3306_CORE_DIG_DLANE_1_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3506_CORE_DIG_DLANE_2_RW_HS_TX_6,
			core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3506_CORE_DIG_DLANE_2_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
			PHY_0X3506_CORE_DIG_DLANE_2_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3706_CORE_DIG_DLANE_3_RW_HS_TX_6,
			core_dig_dlane_X_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3706_CORE_DIG_DLANE_3_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
			PHY_0X3706_CORE_DIG_DLANE_3_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK, DIRECT_WRITE);


		DPU_BITMASK_WRITE(hw, PHY_0X3109_CORE_DIG_DLANE_0_RW_HS_TX_9,
			core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3109_CORE_DIG_DLANE_0_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3109_CORE_DIG_DLANE_0_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3309_CORE_DIG_DLANE_1_RW_HS_TX_9,
			core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3309_CORE_DIG_DLANE_1_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3309_CORE_DIG_DLANE_1_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3509_CORE_DIG_DLANE_2_RW_HS_TX_9,
			core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3509_CORE_DIG_DLANE_2_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3509_CORE_DIG_DLANE_2_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3709_CORE_DIG_DLANE_3_RW_HS_TX_9,
			core_dig_dlane_X_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3709_CORE_DIG_DLANE_3_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3709_CORE_DIG_DLANE_3_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X310A_CORE_DIG_DLANE_0_RW_HS_TX_10,
			core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X310A_CORE_DIG_DLANE_0_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X310A_CORE_DIG_DLANE_0_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X330A_CORE_DIG_DLANE_1_RW_HS_TX_10,
			core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X330A_CORE_DIG_DLANE_1_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X330A_CORE_DIG_DLANE_1_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X350A_CORE_DIG_DLANE_2_RW_HS_TX_10,
			core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X350A_CORE_DIG_DLANE_2_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X350A_CORE_DIG_DLANE_2_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X370A_CORE_DIG_DLANE_3_RW_HS_TX_10,
			core_dig_dlane_X_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X370A_CORE_DIG_DLANE_3_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X370A_CORE_DIG_DLANE_3_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X310C_CORE_DIG_DLANE_0_RW_HS_TX_12,
			core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X310C_CORE_DIG_DLANE_0_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
			PHY_0X310C_CORE_DIG_DLANE_0_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X330C_CORE_DIG_DLANE_1_RW_HS_TX_12,
			core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X330C_CORE_DIG_DLANE_1_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
			PHY_0X330C_CORE_DIG_DLANE_1_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X350C_CORE_DIG_DLANE_2_RW_HS_TX_12,
			core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X350C_CORE_DIG_DLANE_2_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
			PHY_0X350C_CORE_DIG_DLANE_2_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X370C_CORE_DIG_DLANE_3_RW_HS_TX_12,
			core_dig_dlane_X_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X370C_CORE_DIG_DLANE_3_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
			PHY_0X370C_CORE_DIG_DLANE_3_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3900_CORE_DIG_DLANE_CLK_RW_HS_TX_0,
			core_dig_dlane_clk_rw_hs_tx_0__hs_tx_0_thstrail_reg(&phy),
			PHY_0X3900_CORE_DIG_DLANE_CLK_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_SHIFT,
			PHY_0X3900_CORE_DIG_DLANE_CLK_RW_HS_TX_0_HS_TX_0_THSTRAIL_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3901_CORE_DIG_DLANE_CLK_RW_HS_TX_1,
			core_dig_dlane_clk_rw_hs_tx_1__hs_tx_1_thszero_reg(&phy),
			PHY_0X3901_CORE_DIG_DLANE_CLK_RW_HS_TX_1_HS_TX_1_THSZERO_REG_SHIFT,
			PHY_0X3901_CORE_DIG_DLANE_CLK_RW_HS_TX_1_HS_TX_1_THSZERO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3902_CORE_DIG_DLANE_CLK_RW_HS_TX_2,
			core_dig_dlane_clk_rw_hs_tx_2__hs_tx_2_tclkpre_reg(&phy),
			PHY_0X3902_CORE_DIG_DLANE_CLK_RW_HS_TX_2_HS_TX_2_TCLKPRE_REG_SHIFT,
			PHY_0X3902_CORE_DIG_DLANE_CLK_RW_HS_TX_2_HS_TX_2_TCLKPRE_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3903_CORE_DIG_DLANE_CLK_RW_HS_TX_3,
			core_dig_dlane_clk_rw_hs_tx_3__hs_tx_3_tlptxoverlap_reg(&phy),
			PHY_0X3903_CORE_DIG_DLANE_CLK_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_SHIFT,
			PHY_0X3903_CORE_DIG_DLANE_CLK_RW_HS_TX_3_HS_TX_3_TLPTXOVERLAP_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3904_CORE_DIG_DLANE_CLK_RW_HS_TX_4,
			core_dig_dlane_clk_rw_hs_tx_4__hs_tx_4_tlpx_dco_reg(&phy),
			PHY_0X3904_CORE_DIG_DLANE_CLK_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_SHIFT,
			PHY_0X3904_CORE_DIG_DLANE_CLK_RW_HS_TX_4_HS_TX_4_TLPX_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3905_CORE_DIG_DLANE_CLK_RW_HS_TX_5,
			core_dig_dlane_clk_rw_hs_tx_5__hs_tx_5_thstrail_dco_reg(&phy),
			PHY_0X3905_CORE_DIG_DLANE_CLK_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_SHIFT,
			PHY_0X3905_CORE_DIG_DLANE_CLK_RW_HS_TX_5_HS_TX_5_THSTRAIL_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3906_CORE_DIG_DLANE_CLK_RW_HS_TX_6,
			core_dig_dlane_clk_rw_hs_tx_6__hs_tx_6_tlp11end_dco_reg(&phy),
			PHY_0X3906_CORE_DIG_DLANE_CLK_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_SHIFT,
			PHY_0X3906_CORE_DIG_DLANE_CLK_RW_HS_TX_6_HS_TX_6_TLP11END_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3908_CORE_DIG_DLANE_CLK_RW_HS_TX_8,
			core_dig_dlane_clk_rw_hs_tx_8__hs_tx_8_tclkpost_reg(&phy),
			PHY_0X3908_CORE_DIG_DLANE_CLK_RW_HS_TX_8_HS_TX_8_TCLKPOST_REG_SHIFT,
			PHY_0X3908_CORE_DIG_DLANE_CLK_RW_HS_TX_8_HS_TX_8_TCLKPOST_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3909_CORE_DIG_DLANE_CLK_RW_HS_TX_9,
			core_dig_dlane_clk_rw_hs_tx_9__hs_tx_9_thsprpr_dco_reg(&phy),
			PHY_0X3909_CORE_DIG_DLANE_CLK_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_SHIFT,
			PHY_0X3909_CORE_DIG_DLANE_CLK_RW_HS_TX_9_HS_TX_9_THSPRPR_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X390A_CORE_DIG_DLANE_CLK_RW_HS_TX_10,
			core_dig_dlane_clk_rw_hs_tx_10__hs_tx_10_tlp11init_dco_reg(&phy),
			PHY_0X390A_CORE_DIG_DLANE_CLK_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_SHIFT,
			PHY_0X390A_CORE_DIG_DLANE_CLK_RW_HS_TX_10_HS_TX_10_TLP11INIT_DCO_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X390C_CORE_DIG_DLANE_CLK_RW_HS_TX_12,
			core_dig_dlane_clk_rw_hs_tx_12__hs_tx_12_thsexit_dco_reg(&phy),
			PHY_0X390C_CORE_DIG_DLANE_CLK_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_SHIFT,
			PHY_0X390C_CORE_DIG_DLANE_CLK_RW_HS_TX_12_HS_TX_12_THSEXIT_DCO_REG_MASK, DIRECT_WRITE);

		/* dlane clk txreadyhs counter val dphy */
		DPU_BITMASK_WRITE(hw, PHY_0X0E3C_PPI_RW_TXHS_CFG_2,
			ppi_rw_txhs_cfg_2__txreadyhs_counter_val_dphy(&phy),
			PHY_0X0E3C_PPI_RW_TXHS_CFG_2_TXREADYHS_COUNTER_VAL_DPHY_SHIFT,
			PHY_0X0E3C_PPI_RW_TXHS_CFG_2_TXREADYHS_COUNTER_VAL_DPHY_MASK, DIRECT_WRITE);

		/* dlane clk txreadyhs counter dphy clklane predane */
		DPU_BITMASK_WRITE(hw, PHY_0X0E3D_PPI_RW_TXHS_CFG_3,
			ppi_rw_txhs_cfg_3__txreadyhs_counter_dphy_clklane_predone(&phy),
			PHY_0X0E3D_PPI_RW_TXHS_CFG_3_TXREADYHS_COUNTER_DPHY_CLKLANE_PREDONE_SHIFT,
			PHY_0X0E3D_PPI_RW_TXHS_CFG_3_TXREADYHS_COUNTER_DPHY_CLKLANE_PREDONE_MASK, DIRECT_WRITE);

		/* dlane clk thsprepare reg */
		DPU_BITMASK_WRITE(hw, PHY_0X390E_CORE_DIG_DLANE_CLK_RW_HS_TX_14,
			core_dig_dlane_clk_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X390E_CORE_DIG_DLANE_CLK_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
			PHY_0X390E_CORE_DIG_DLANE_CLK_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK, DIRECT_WRITE);

		/* dlane clk tlpx reg */
		DPU_BITMASK_WRITE(hw, PHY_0X390F_CORE_DIG_DLANE_CLK_RW_HS_TX_15,
			core_dig_dlane_clk_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X390F_CORE_DIG_DLANE_CLK_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
			PHY_0X390F_CORE_DIG_DLANE_CLK_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK, DIRECT_WRITE);

		/* dlane clk tlptxdinoverlap wck */
		DPU_BITMASK_WRITE(hw, PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		/* dlane clk tlptxoverlap wck */
		DPU_BITMASK_WRITE(hw, PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16,
			core_dig_dlane_clk_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X3871_CORE_DIG_DLANE_CLK_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		/* dlane clk stopstate next gen thresh */
		DPU_BITMASK_WRITE(hw, PHY_0X3872_CORE_DIG_DLANE_CLK_RW_HS_TX_17,
			core_dig_dlane_clk_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
			PHY_0X3872_CORE_DIG_DLANE_CLK_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
			PHY_0X3872_CORE_DIG_DLANE_CLK_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK, DIRECT_WRITE);

		/* dlane thsprepare reg */
		DPU_BITMASK_WRITE(hw, PHY_0X310E_CORE_DIG_DLANE_0_RW_HS_TX_14,
			core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X310E_CORE_DIG_DLANE_0_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
			PHY_0X310E_CORE_DIG_DLANE_0_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X330E_CORE_DIG_DLANE_1_RW_HS_TX_14,
			core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X330E_CORE_DIG_DLANE_1_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
			PHY_0X330E_CORE_DIG_DLANE_1_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X350E_CORE_DIG_DLANE_2_RW_HS_TX_14,
			core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X350E_CORE_DIG_DLANE_2_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
			PHY_0X350E_CORE_DIG_DLANE_2_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X370E_CORE_DIG_DLANE_3_RW_HS_TX_14,
			core_dig_dlane_X_rw_hs_tx_14__hs_tx_14_thsprepare_reg(&phy),
			PHY_0X370E_CORE_DIG_DLANE_3_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_SHIFT,
			PHY_0X370E_CORE_DIG_DLANE_3_RW_HS_TX_14_HS_TX_14_THSPREPARE_REG_MASK, DIRECT_WRITE);

		/* dlane tlpx */
		DPU_BITMASK_WRITE(hw, PHY_0X310F_CORE_DIG_DLANE_0_RW_HS_TX_15,
			core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X310F_CORE_DIG_DLANE_0_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
			PHY_0X310F_CORE_DIG_DLANE_0_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X330F_CORE_DIG_DLANE_1_RW_HS_TX_15,
			core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X330F_CORE_DIG_DLANE_1_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
			PHY_0X330F_CORE_DIG_DLANE_1_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X350F_CORE_DIG_DLANE_2_RW_HS_TX_15,
			core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X350F_CORE_DIG_DLANE_2_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
			PHY_0X350F_CORE_DIG_DLANE_2_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X370F_CORE_DIG_DLANE_3_RW_HS_TX_15,
			core_dig_dlane_X_rw_hs_tx_15__hs_tx_15_tlpx_reg(&phy),
			PHY_0X370F_CORE_DIG_DLANE_3_RW_HS_TX_15_HS_TX_15_TLPX_REG_SHIFT,
			PHY_0X370F_CORE_DIG_DLANE_3_RW_HS_TX_15_HS_TX_15_TLPX_REG_MASK, DIRECT_WRITE);

		/* dlane tlptxdinoverlap wck */
		DPU_BITMASK_WRITE(hw, PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16,
			core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16,
			core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16,
			core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16,
			core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxdinoverlap_wck_reg(&phy),
			PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_SHIFT,
			PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16_HS_TX_16_TLPTXDINOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		/* dlane tlptxoverlap wck */
		DPU_BITMASK_WRITE(hw, PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16,
			core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X3071_CORE_DIG_DLANE_0_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16,
			core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X3271_CORE_DIG_DLANE_1_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16,
			core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X3471_CORE_DIG_DLANE_2_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16,
			core_dig_dlane_X_rw_hs_tx_16__hs_tx_16_tlptxoverlap_wck_reg(&phy),
			PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_SHIFT,
			PHY_0X3671_CORE_DIG_DLANE_3_RW_HS_TX_16_HS_TX_16_TLPTXOVERLAP_WCK_REG_MASK, DIRECT_WRITE);

		/* stopstate next gen thresh */
		DPU_BITMASK_WRITE(hw, PHY_0X3072_CORE_DIG_DLANE_0_RW_HS_TX_17,
			core_dig_dlane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
			PHY_0X3072_CORE_DIG_DLANE_0_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
			PHY_0X3072_CORE_DIG_DLANE_0_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3272_CORE_DIG_DLANE_1_RW_HS_TX_17,
			core_dig_dlane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
			PHY_0X3272_CORE_DIG_DLANE_1_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
			PHY_0X3272_CORE_DIG_DLANE_1_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3472_CORE_DIG_DLANE_2_RW_HS_TX_17,
			core_dig_dlane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
			PHY_0X3472_CORE_DIG_DLANE_2_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
			PHY_0X3472_CORE_DIG_DLANE_2_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK, DIRECT_WRITE);

		DPU_BITMASK_WRITE(hw, PHY_0X3672_CORE_DIG_DLANE_3_RW_HS_TX_17,
			core_dig_dlane_X_rw_hs_tx_17__hs_tx_17_stopstate_next_gen_thresh_reg(&phy),
			PHY_0X3672_CORE_DIG_DLANE_3_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_SHIFT,
			PHY_0X3672_CORE_DIG_DLANE_3_RW_HS_TX_17_HS_TX_17_STOPSTATE_NEXT_GEN_THRESH_REG_MASK, DIRECT_WRITE);
	}
}

void dsi_hw_phy_lp_dco_clk_dyn_gating_enable(struct dpu_hw_blk *hw, bool enable)
{
	DPU_BITMASK_WRITE(hw, PHY_0X1C49_CORE_DIG_RW_COMMON_9,
			enable,
			PHY_0X1C49_CORE_DIG_RW_COMMON_9_LP_DCO_CLK_DYN_GATING_SHIFT,
			PHY_0X1C49_CORE_DIG_RW_COMMON_9_LP_DCO_CLK_DYN_GATING_MASK, DIRECT_WRITE);
}

void dsi_hw_phy_pll_enable(struct dpu_hw_blk *hw, bool enable)
{
	DPU_BITMASK_WRITE(hw, PHY_0X0E63_PPI_RW_PLL_STARTUP_CFG_3,
			0,
			PHY_0X0E63_PPI_RW_PLL_STARTUP_CFG_3_ONPLL_OVR_VAL_SHIFT,
			PHY_0X0E63_PPI_RW_PLL_STARTUP_CFG_3_ONPLL_OVR_VAL_MASK, DIRECT_WRITE);

	DPU_BITMASK_WRITE(hw, PHY_0X0E63_PPI_RW_PLL_STARTUP_CFG_3,
			!enable,
			PHY_0X0E63_PPI_RW_PLL_STARTUP_CFG_3_ONPLL_OVR_EN_SHIFT,
			PHY_0X0E63_PPI_RW_PLL_STARTUP_CFG_3_ONPLL_OVR_EN_MASK, DIRECT_WRITE);
}

void dsi_hw_phy_ssc_reset(struct dpu_hw_blk *hw, bool enable)
{
	DPU_BITMASK_WRITE(hw, PHY_0X0E64_PPI_RW_PLL_STARTUP_CFG_4,
			enable,
			PHY_0X0E64_PPI_RW_PLL_STARTUP_CFG_4_SSC_RESET_N_SHIFT,
			PHY_0X0E64_PPI_RW_PLL_STARTUP_CFG_4_SSC_RESET_N_MASK, DIRECT_WRITE);
}

int dsi_hw_phy_mipi_freq_update(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg)
{
	struct dsi_phy_cfg *phy;

	phy = &cfg->phy_parms;

	if (phy->phy_sel == SNPS_CDPHY_ASIC){
		DSI_DEBUG("Select ASIC CDPHY!\n");
		if (phy->phy_type == DSI_PHY_TYPE_DPHY)
			dsi_hw_dphy_mipi_freq_update(hw, phy->phy_hs_speed, g_mipi_freq_hopping_switch);
		// else if (phy->phy_type == DSI_PHY_TYPE_CPHY) /* CPHY */
			// cphy_hw_tx_cfg(hw, phy->phy_hs_speed);

		g_mipi_freq_hopping_switch = !g_mipi_freq_hopping_switch;
		DSI_DEBUG("ASIC CDPHY init done!\n");
	}

	return 0;
}
