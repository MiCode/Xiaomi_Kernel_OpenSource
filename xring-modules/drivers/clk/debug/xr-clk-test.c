// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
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

#include "xr-clk-test.h"
#include "xr-clk-debug.h"
#include "../xr-clk-common.h"
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/peri_crg.h>
#include <dt-bindings/xring/platform-specific/ip_regulator_define.h>
#include <linux/clk.h>
#include <linux/math.h>
#include <linux/minmax.h>
#include <linux/types.h>
#include <linux/smp.h>
#include <linux/string.h>
#include <linux/slab.h>
#include <linux/spmi.h>
#include <linux/regulator/consumer.h>
#include <soc/xring/xr-pmic-spmi.h>
#include <soc/xring/xr_timestamp.h>
#include "spmi_soft_ch.h"
#include "../clk.h"
#include "xsp_ffa.h"
#include "clk_resource.h"
#include "dvs_resource.h"
#include "clk-xring-cfg.h"
#include <soc/xring/xr-clk-provider.h>

/******************* clock leaf start **********************/
#define REG_DES_NUM                  3
#define CRG_NAME_LEN                 16
#define CLK_TYPE_NAME_LEN            32
#define CLOCK_TYPE_ALIAS_LEN         16

#if IS_ENABLED(CONFIG_XRING_CLK_O1)
#define CRG_REGISTER_LEN_MAX         0x1000
#else
#define CRG_REGISTER_LEN_MAX         0x4000
#endif

/* check kernel data state matched to register */
#define MATCH                        0
#define PARTIAL_MATCH                (-2)
#define MISMATCH                     (-1)

#define POWER_ON                     1
#define POWER_OFF                    0

#define CLK_NO_PARENT                0xf
#define CLK_PARENT_IDX_CUR_OFFSET    0x0000ffff
#define CLK_PARENT_IDX_GREY_OFFSET   0x000000ff
#define SAFE_ADDR_MASK               0x4AFE4AFE
#define SAFE_CLK_COMM_NAME           "a_safe_clock"

#define CLK_SHORT_PRINT              pr_info

struct clock_info {
	const char *clk_name;
	const char *clk_type;
	unsigned long rate;
	const char *region_name;              /* crg region name */
	int region_stat;                      /* crg region is power on or down */
	unsigned int reg[REG_DES_NUM];        /* reg address */
	unsigned int h_bit[REG_DES_NUM];      /* the high bit idx*/
	unsigned int l_bit[REG_DES_NUM];      /* the low bit idx */
	unsigned int reg_val[REG_DES_NUM];    /* reg val*/
	unsigned int enable_cnt;
	int check_state;
	unsigned int parent_idx;
};

struct clk_check_param {
	struct clk_hw *hw;
	struct clk_type_info *clk_type;
	int level;
	unsigned int parent_idx;
};

struct clk_check_func {
	char type_name[CLK_TYPE_NAME_LEN];
	int (*check_func)(struct clk_check_param *param);
	char alias[CLOCK_TYPE_ALIAS_LEN];
};

static struct clk_type_info *g_clk_type_list[XR_CLK_END];
static int g_type_num;

void xr_clock_type_record(const char *name, unsigned int clk_type)
{
	struct clk_type_info *type_s;

	type_s = kzalloc(sizeof(struct clk_type_info), GFP_KERNEL);
	if (!type_s) {
		clkerr("%s init type failed,type=%d\n", name, clk_type);
		g_clk_type_list[g_type_num] = NULL;
		return;
	}
	type_s->name = name;
	type_s->type = clk_type;
	g_clk_type_list[g_type_num] = type_s;

	type_s->name = name;
	type_s->type = clk_type;
	g_clk_type_list[g_type_num] = type_s;

	if (g_type_num < XR_CLK_END)
		g_type_num++;
}
EXPORT_SYMBOL_GPL(xr_clock_type_record);


void xr_clock_type_free(void)
{
	struct clk_type_info *type = NULL;
	int i;

	for (i = 0; i < g_type_num; i++) {
		type = g_clk_type_list[i];
		if (!IS_ERR_OR_NULL(type)) {
			kfree(type);
			g_clk_type_list[i] = NULL;
		}
	}
}
EXPORT_SYMBOL_GPL(xr_clock_type_free);


static void print_clock_info(const struct clock_info *info, int level)
{
	const char *show_region = NULL;
	const char *show_state = NULL;
	const char *check_state = NULL;
	unsigned int offset;
	unsigned int name_len;

	/*if regionname is null, show "NA" in position region&state of region&state.*/
	show_region = (info->region_name ? info->region_name : "NA");
	if (info->region_name)
		show_state = (info->region_stat ? "ON" : "OFF");
	else
		show_state = "NA";

	if (info->check_state == MATCH)
		check_state = "[Y]";
	else if (info->check_state == PARTIAL_MATCH)
		check_state = "[P]";
	else
		check_state = "[N]";

	/* prit all info here */
	CLK_SHORT_PRINT("%*s%-*s%s %15s %11lu %3d %12s %4s 0x%08x 0x%08x %d:%d %3s\n",
			level * 2 + 1, "",
			24 - level * 2, info->clk_name,
			(info->parent_idx >= CLK_PARENT_IDX_CUR_OFFSET) ? "*" : "",
			info->clk_type, info->rate, info->enable_cnt,
			show_region, show_state,
			info->reg[0], info->reg_val[0],
			(info->reg[0] ? info->h_bit[0] : 0),
			(info->reg[0] ? info->l_bit[0] : 0),
			check_state);

	/*  reg[1] info need a newline if exist */
	if (info->reg[1]) {
		name_len = (unsigned int)(strlen(info->clk_name) + level * 2 + 1);
		offset = max(name_len, 30U) + 45;
		CLK_SHORT_PRINT("%*s 0x%08x 0x%08x %d:%d\n", offset, "",
				info->reg[1], info->reg_val[1],
				info->h_bit[1], info->l_bit[1]);
	}

	/*  reg[2] info need a newline if exist */
	if (info->reg[2]) {
		name_len = (unsigned int)(strlen(info->clk_name) + level * 2 + 1);
		offset = max(name_len, 30U) + 45;
		CLK_SHORT_PRINT("%*s 0x%08x 0x%08x %d:%d\n", offset, "",
				info->reg[2], info->reg_val[2],
				info->h_bit[2], info->l_bit[2]);
	}
}

static int get_clk_crg_idx(void *base)
{
	int i;
	int offset;

	if (base == NULL)
		return XR_CLK_MAX_BASECRG;

	for (i = 0; i < XR_CLK_MAX_BASECRG; i++) {
		offset = (int)(base - get_xr_clk_base(i));
		if ((offset >= 0) && (offset < CRG_REGISTER_LEN_MAX))
			return i;
	}

	return XR_CLK_MAX_BASECRG;
}

struct crg_region {
	unsigned int base_addr;
	int (*region_ok)(void);
	char region_name[CRG_NAME_LEN];
};

static int peri_power_ok(void)
{
	/* Peri should be considered always on */
	return POWER_ON;
}

static int lpis_power_ok(void)
{
	/* lpis is always on */
	return POWER_ON;
}

static int lms_power_ok(void)
{
	/* lpis is always on */
	return POWER_ON;
}

static int lpisactrl_power_ok(void)
{
	/* lpisactrl is always on */
	return POWER_ON;
}

static int pmuctrl_power_ok(void)
{
	/* pmuctrl is always on */
	return POWER_ON;
}

static int media1_power_ok(void)
{
	int ret;

	ret = get_media_power_status(XR_CLK_MEDIA1CRG);
	if (ret == MEDIA_POWER_ON)
		return POWER_ON;

	return POWER_OFF;
}

static int media2_power_ok(void)
{
	int ret;

	ret = get_media_power_status(XR_CLK_MEDIA2CRG);
	if (ret == MEDIA_POWER_ON)
		return POWER_ON;

	return POWER_OFF;
}

static int hss1_power_ok(void)
{
	return POWER_ON;
}

static int hss2_power_ok(void)
{
	return POWER_ON;
}

#define ACPU_PMU_CTRL 0
struct crg_region g_crg_regions[] = {
	[XR_CLK_CRGCTRL]      = {BASE_ACPU_PERI_CRG,     peri_power_ok,       "PERI"},
	[XR_CLK_MEDIA1CRG]    = {BASE_ACPU_MEDIA1_CRG,   media1_power_ok,     "MEDIA1"},
	[XR_CLK_MEDIA2CRG]    = {BASE_ACPU_M2_CRG,       media2_power_ok,     "MEDIA2"},
	[XR_CLK_HSIF1CRG]     = {BASE_ACPU_HSS1_CRG,     hss1_power_ok,       "HSS1"},
	[XR_CLK_HSIF2CRG]     = {BASE_ACPU_HSS2_CRG,     hss2_power_ok,       "HSS2"},
	[XR_CLK_HSIF2SUBCRG]  = {BASE_ACPU_HSS2SUB_CRG,  hss2_power_ok,       "HSS2SUB"},
	[XR_CLK_LPISCRG]      = {BASE_ACPU_LPIS_CRG,     lpis_power_ok,       "LPIS"},
	[XR_CLK_LMSCRG]       = {BASE_ACPU_LMS_CRG,      lms_power_ok,        "LMS"},
	[XR_CLK_LPISACTRLCRG] = {BASE_ACPU_LPIS_ACTRL,   lpisactrl_power_ok,  "LPISACTRL"},
	[XR_CLK_PMUCTRL]      = {ACPU_PMU_CTRL,          pmuctrl_power_ok,    "PMUCTRL"},
	/* reserved,to make g_crg_regions[] elements number equal XR_CLK_MAX_BASECRG */
	[XR_CLK_MAX_BASECRG]  = {0, NULL, "reserved"},
};

/* collection of clk check functions */
static int check_clk_fixed(struct clk_check_param *param);
static int check_clk_fixed_factor(struct clk_check_param *param);
static int check_clk_pll(struct clk_check_param *param);
static int check_clk_mux(struct clk_check_param *param);
static int check_clk_div(struct clk_check_param *param);
static int check_clk_gate(struct clk_check_param *param);
static int check_clk_scgate(struct clk_check_param *param);
static int check_clk_pmu(struct clk_check_param *param);
static int check_clk_dvfs(struct clk_check_param *param);
static int check_clk_dvfs_gt(struct clk_check_param *param);
static int check_clk_fastdfs(struct clk_check_param *param);

const struct clk_check_func g_clk_check_funcs[] = {
	[CLOCK_FIXED] = {"xring,clk-fixed-rate",          check_clk_fixed,        "fixed-rate"},
	[CLOCK_FIXED_FACTOR] = {"xring,clk-fixed-factor", check_clk_fixed_factor, "fixed-factor"},
	[CLOCK_PLL] = {"xring,clk-pll",                   check_clk_pll,          "pll"},
	[CLOCK_MUX] = {"xring,clk-mux",                   check_clk_mux,          "mux/sw"},
	[CLOCK_DIV] = {"xring,clk-div",                   check_clk_div,          "divider"},
	[CLOCK_GATE] = {"xring,clk-gate",                 check_clk_gate,         "gate"},
	[CLOCK_SCGATE] = {"xring,clk-scgt",               check_clk_scgate,       "scgt"},
	[CLOCK_PMU] = {"xring,clk-pmu",                   check_clk_pmu,          "pmuclk"},
	[CLOCK_DVFS] = {"xring,clk-dvfs",                 check_clk_dvfs,         "dvfsclk"},
	[CLOCK_DVFS_GT] = {"xring,clk-dvfs_gate",         check_clk_dvfs_gt,      "dvfs-gate"},
	[CLOCK_FASTDFS] = {"xring,clk-fastdfs",           check_clk_fastdfs,      "fastdfs"},
};

#define IS_GREY_NODE(parent_idx)	\
	(((parent_idx >= CLK_PARENT_IDX_GREY_OFFSET) &&	\
		(parent_idx < CLK_PARENT_IDX_CUR_OFFSET)) ? true : false)

/* list all clock type check functions */
static int check_clk_fixed(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_hw *chw = param->hw;
	struct clk_type_info *clk_type = param->clk_type;
	struct clk_fixed_rate *fixed_clk = NULL;
	unsigned long fixed_rate = 0;
	unsigned long rate;
	int ret = MISMATCH;

	fixed_clk = container_of(chw, struct clk_fixed_rate, hw);
	fixed_rate = fixed_clk->fixed_rate;

	rate = clk_hw_get_rate(param->hw);
	if (rate == fixed_rate)
		ret = MATCH;

	pinfo.clk_name           = clk_type->name;
	pinfo.clk_type           = g_clk_check_funcs[clk_type->type].alias;
	pinfo.rate               = rate;
	pinfo.enable_cnt         = clk_hw_is_enabled(param->hw);
	pinfo.check_state        = ret;
	pinfo.parent_idx         = param->parent_idx;
	print_clock_info(&pinfo, param->level);
	return ret;
}

static int check_clk_fixed_factor(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_hw *chw = param->hw;
	struct clk_hw *phw = NULL;
	struct clk_type_info *clk_type = param->clk_type;
	struct clk_fixed_factor *clk_fixfactor = NULL;
	unsigned long prate;
	unsigned long rate;
	int ret = MISMATCH;

	clk_fixfactor = container_of(chw, struct clk_fixed_factor, hw);

	phw = clk_hw_get_parent(param->hw);
	if (IS_ERR_OR_NULL(phw)) {
		clkerr("cannot get clk[%s] parent clock!\n", clk_type->name);
		return -EINVAL;
	}
	prate = clk_hw_get_rate(phw);
	rate = clk_hw_get_rate(chw);

	if ((clk_fixfactor->div != 0) &&
		(rate == (prate * clk_fixfactor->mult / clk_fixfactor->div)))
		ret = MATCH;

	/* if node is not been used now, we consider it "MATCH" */
	if (IS_GREY_NODE(param->parent_idx))
		ret = MATCH;

	pinfo.clk_name           = clk_type->name;
	pinfo.clk_type           = g_clk_check_funcs[clk_type->type].alias;
	pinfo.rate               = rate;
	pinfo.enable_cnt         = clk_hw_is_enabled(param->hw);
	pinfo.check_state        = ret;
	pinfo.parent_idx         = param->parent_idx;
	print_clock_info(&pinfo, param->level);
	return ret;
}

#define PLL_VOTE_HIGH_BIT 7
#define PLL_VOTE_LOW_BIT 0
static int __check_pll_and_fill_reginfo(struct clock_info *pinfo, struct xr_clk_pll *pll,
		int region_idx, int en_cnt)
{
	int always_on = 0;
	int en_val, lock_val;
	int en, lock;
	int ret;

	if (IS_ENABLED(CONFIG_XRING_CLK_ALWAYS_ON))
		always_on = 1;

	en_val = readl(pll->cfg->base + pll->cfg->vote_en[0]);
	lock_val = readl(pll->cfg->base + pll->cfg->lock_ctrl[0]);
	en = en_val & BIT(pll->cfg->vote_en[1]);
	lock = lock_val & BIT(pll->cfg->lock_ctrl[1]);

	if (!always_on) {
		/* pll could be voted by multi-core, here we check ACPU->bit[0] only */
		if (en && lock)
			ret = ((en_cnt) ? MATCH : MISMATCH);
		else
			ret = ((en_cnt) ? MISMATCH : MATCH);
	} else {
		if (en && lock)
			ret = MATCH;
		else
			ret = MISMATCH;
	}

	/* the first group regs: vote_en[] */
	pinfo->reg[0]     = g_crg_regions[region_idx].base_addr + pll->cfg->vote_en[0];
	pinfo->reg_val[0] = en_val;
	pinfo->h_bit[0]   = PLL_VOTE_HIGH_BIT;
	pinfo->l_bit[0]   = PLL_VOTE_LOW_BIT;

	/* the second group regs: lock_status */
	pinfo->reg[1]     = g_crg_regions[region_idx].base_addr + pll->cfg->lock_ctrl[0];
	pinfo->reg_val[1] = lock_val;
	pinfo->h_bit[1]   = pll->cfg->lock_ctrl[1];
	pinfo->l_bit[1]   = pll->cfg->lock_ctrl[1];
	return ret;
}

static int check_clk_pll(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_type_info *clk_type = param->clk_type;
	struct xr_clk_pll *pll = NULL;
	int ret = MISMATCH;
	int region_idx, region_state;
	int en_cnt;

	pll = container_of(param->hw, struct xr_clk_pll, hw);

	region_idx = get_clk_crg_idx(pll->cfg->base);
	if (region_idx >= XR_CLK_MAX_BASECRG) {
		clkerr("Failed to get clk[%s] base addr!", clk_type->name);
		return -EINVAL;
	}
	en_cnt = clk_hw_is_enabled(param->hw);
	region_state = g_crg_regions[region_idx].region_ok();
	if (region_state)
		ret = __check_pll_and_fill_reginfo(&pinfo, pll, region_idx, en_cnt);
	else
		ret = MATCH;

	pinfo.region_stat = region_state;
	pinfo.region_name  = g_crg_regions[region_idx].region_name;
	pinfo.clk_name    = clk_type->name;
	pinfo.clk_type    = g_clk_check_funcs[clk_type->type].alias;
	pinfo.rate        = clk_hw_get_rate(param->hw);
	pinfo.enable_cnt  = en_cnt;
	pinfo.check_state = ret;
	pinfo.parent_idx  = param->parent_idx;
	print_clock_info(&pinfo, param->level);
	return ret;
}

#define WIDTH_TO_MASK(width) ((1 << (width)) - 1)
static int __check_mux_and_fill_reginfo(struct clock_info *pinfo,
		struct xr_clk_mux *mux, unsigned int parent_idx, int region_idx)
{
	int ack_val;
	int ack_val_raw;
	int reg_val;
	int ret = MISMATCH;
	unsigned long ack_offset;
	unsigned long reg_offset;
	unsigned long pindex;

	if (parent_idx >= CLK_PARENT_IDX_CUR_OFFSET)
		pindex = parent_idx - CLK_PARENT_IDX_CUR_OFFSET;
	else
		pindex = parent_idx;

	reg_val = readl(mux->reg);
	if (((reg_val >> mux->shift) & mux->mask) == pindex)
		ret = MATCH;

	if (mux->ack_reg && (!is_fpga())) {
		ack_val_raw = readl(mux->ack_reg);
		ack_val = (ack_val_raw >> mux->ack_shift) & WIDTH_TO_MASK(mux->ack_width);
		if ((ffs(ack_val)-1) == pindex)
			ret = MATCH;
		else if (ret == MATCH)
			ret = PARTIAL_MATCH;
	}

	/* fill mux print info */
	reg_offset = (unsigned int)(mux->reg - get_xr_clk_base(region_idx));
	/* software write register */
	pinfo->reg[0]     = g_crg_regions[region_idx].base_addr + reg_offset;
	pinfo->reg_val[0] = reg_val;
	pinfo->h_bit[0]   = fls(mux->mask << mux->shift) - 1;
	pinfo->l_bit[0]   = mux->shift;

	/* sw exists ack register */
	if (mux->ack_reg && (!is_fpga())) {
		ack_offset = (unsigned int)(mux->ack_reg - get_xr_clk_base(region_idx));
		pinfo->reg[1]     = g_crg_regions[region_idx].base_addr + ack_offset;
		pinfo->reg_val[1] = ack_val_raw;
		pinfo->h_bit[1]   = mux->ack_shift + mux->ack_width - 1;
		pinfo->l_bit[1]   = mux->ack_shift;
	}

	return ret;
}

static int check_clk_mux(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_type_info *clk_type = param->clk_type;
	struct xr_clk_mux *mux = NULL;
	int ret = MISMATCH;
	int region_idx, region_state;

	mux = container_of(param->hw, struct xr_clk_mux, hw);

	region_idx = get_clk_crg_idx(mux->reg);
	if (region_idx >= XR_CLK_MAX_BASECRG) {
		clkerr("Failed to get clk[%s] base addr!", clk_type->name);
		return -EINVAL;
	}
	region_state = g_crg_regions[region_idx].region_ok();

	if (IS_GREY_NODE(param->parent_idx))
		param->parent_idx = param->parent_idx - CLK_PARENT_IDX_GREY_OFFSET;

	if (region_state)
		ret = __check_mux_and_fill_reginfo(&pinfo, mux, param->parent_idx, region_idx);
	else
		ret = MATCH;

	pinfo.region_stat = region_state;
	pinfo.region_name = g_crg_regions[region_idx].region_name;
	pinfo.clk_name    = clk_type->name;
	pinfo.clk_type    = g_clk_check_funcs[clk_type->type].alias;
	pinfo.enable_cnt  = clk_hw_is_enabled(param->hw);
	pinfo.rate        = clk_hw_get_rate(param->hw);
	pinfo.check_state = ret;
	pinfo.parent_idx  = param->parent_idx;
	print_clock_info(&pinfo, param->level);
	return ret;
}

static int __check_divider_and_fill_reginfo(struct clock_info *pinfo, int region_idx,
		struct xr_clk_divider *divider, unsigned long p_rate, unsigned long rate)
{
	struct xsp_ffa_msg msg = { 0 };
	unsigned long ack_offset;
	unsigned long reg_offset;
	unsigned int val;
	int ret = MISMATCH;
	int reg_val = 0;

	/* get div val through smc call if div is security */
	if (divider->flags & CLK_DIVIDER_SAFE_SET) {
		msg.fid = FFA_MSG_CLK_SECDIV;
		msg.data0 = divider->safe_id;
		msg.data1 = FFA_CLK_OPS_READ;
		ret = xrsp_ffa_direct_message(&msg);
		if (ret != 0)
			clkerr("get secdiv failed,ret=%d, msg.ret=%lu\n", ret, msg.ret);
		val = (unsigned int)msg.ret;
		pinfo->reg[0] = SAFE_ADDR_MASK;
		pinfo->reg_val[0] = val;
		if (val == (p_rate / rate - 1))
			ret = MATCH;
		else
			ret = MISMATCH;
		goto div_out;
	}

	reg_val = readl(divider->reg);
	if (((reg_val >> divider->shift) & WIDTH_TO_MASK(divider->width)) == (p_rate / rate - 1))
		ret = MATCH;

	/* software set div reg */
	reg_offset = (unsigned int)(divider->reg - get_xr_clk_base(region_idx));
	pinfo->reg[0]     = g_crg_regions[region_idx].base_addr + reg_offset;
	pinfo->reg_val[0] = reg_val;
	pinfo->h_bit[0]   = divider->shift + divider->width - 1;
	pinfo->l_bit[0]   = divider->shift;
	/* div done */
	ack_offset        = (unsigned int)(divider->ack_reg - get_xr_clk_base(region_idx));
	pinfo->reg[1]     = g_crg_regions[region_idx].base_addr + ack_offset;
	pinfo->reg_val[1] = readl(divider->ack_reg);
	pinfo->h_bit[1]   = divider->ack_shift;
	pinfo->l_bit[1]   = divider->ack_shift;

div_out:
	return ret;
}

static int check_clk_div(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_type_info *clk_type = param->clk_type;
	struct clk_hw *phw = NULL;
	struct xr_clk_divider *divider = NULL;
	int ret = MISMATCH;
	int region_idx, region_state;
	unsigned long p_rate;
	unsigned long rate;

	divider = container_of(param->hw, struct xr_clk_divider, hw);

	rate = clk_hw_get_rate(&divider->hw);
	phw = clk_hw_get_parent(&divider->hw);
	if (!phw) {
		clkerr("failed to get clk[%s] parent clock\n", clk_type->name);
		return -EINVAL;
	}
	p_rate = clk_hw_get_rate(phw);

	if (divider->flags & CLK_DIVIDER_SAFE_SET) {
		ret = __check_divider_and_fill_reginfo(&pinfo, XR_CLK_MAX_BASECRG, divider, p_rate, rate);
		region_state = POWER_ON;
		region_idx = XR_CLK_MAX_BASECRG;
		pinfo.region_name = SAFE_CLK_COMM_NAME;
		goto prt;
	}

	region_idx = get_clk_crg_idx(divider->reg);
	if (region_idx >= XR_CLK_MAX_BASECRG) {
		clkerr("Failed to get clk[%s] base addr!", clk_type->name);
		return -EINVAL;
	}
	region_state = g_crg_regions[region_idx].region_ok();
	if (region_state)
		ret = __check_divider_and_fill_reginfo(&pinfo, region_idx, divider, p_rate, rate);
	else
		ret = MATCH;

	/* if node is not been used now, we consider it "MATCH" */
	if (IS_GREY_NODE(param->parent_idx))
		ret = MATCH;
	pinfo.region_name = g_crg_regions[region_idx].region_name;
prt:
	pinfo.region_stat = region_state;
	pinfo.clk_name    = clk_type->name;
	pinfo.clk_type    = g_clk_check_funcs[clk_type->type].alias;
	pinfo.rate        = rate;
	pinfo.enable_cnt  = clk_hw_is_enabled(param->hw);
	pinfo.check_state = ret;
	pinfo.parent_idx  = param->parent_idx;
	print_clock_info(&pinfo, param->level);
	return ret;
}

static int __check_gate_and_fill_reginfo(struct clock_info *pinfo,
	struct xr_clk_gate *gt, int region_idx, int en_cnt)
{
	int always_on = 0;
	int reg_val;
	int reg_offset;
	int ret;
	int gate_onoff;

	if (IS_ENABLED(CONFIG_XRING_CLK_ALWAYS_ON))
		always_on = 1;
	else
		always_on = gt->always_on;

	reg_val = readl(gt->enable);
	gate_onoff = reg_val & gt->ebits;
	if (!always_on) {
		if (gate_onoff)
			ret = (en_cnt ? MATCH : MISMATCH);
		else
			ret = (en_cnt ? MISMATCH : MATCH);
	} else {
		if (gate_onoff)
			ret = MATCH;
		else
			ret = MISMATCH;
	}

	reg_offset = (unsigned int)(gt->enable - get_xr_clk_base(region_idx));
	pinfo->reg[0]     = g_crg_regions[region_idx].base_addr + reg_offset;
	pinfo->reg_val[0] = reg_val;
	pinfo->h_bit[0]   = ffs(gt->ebits) - 1;
	pinfo->l_bit[0]   = ffs(gt->ebits) - 1;
	return ret;
}

static int check_clk_gate(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_type_info *clk_type = param->clk_type;
	struct xr_clk_gate *gt = NULL;
	int en_cnt;
	int ret = MISMATCH;
	int region_idx, region_state;
	const char *region_name;

	gt = container_of(param->hw, struct xr_clk_gate, hw);

	if (clk_type->type >= MAX_CLOCK_TYPE) {
		clkerr("clock type out of range!\n");
		return ret;
	}

	if (gt->flags & CLK_GATE_SAFE_SET) {
		region_name = SAFE_CLK_COMM_NAME;
		region_state = POWER_ON;
		ret = MATCH;
		en_cnt = clk_hw_is_enabled(param->hw);
		pinfo.reg[0] = SAFE_ADDR_MASK;
		goto prt;
	}

	region_idx = get_clk_crg_idx(gt->enable);
	if (region_idx >= XR_CLK_MAX_BASECRG) {
		clkerr("Failed to get clk[%s] base addr!", clk_type->name);
		return -EINVAL;
	}
	region_name = g_crg_regions[region_idx].region_name;
	region_state = g_crg_regions[region_idx].region_ok();
	en_cnt = clk_hw_is_enabled(param->hw);

	if (gt->friend_hw != NULL) {
		en_cnt = 1;
		ret = MATCH;
		goto prt;
	}

	if (region_state)
		ret = __check_gate_and_fill_reginfo(&pinfo, gt, region_idx, en_cnt);
	else
		ret = MATCH;

prt:
	pinfo.region_stat = region_state;
	pinfo.region_name = region_name;
	pinfo.clk_name    = clk_type->name;
	pinfo.clk_type    = g_clk_check_funcs[clk_type->type].alias;
	pinfo.enable_cnt  = en_cnt;
	pinfo.rate        = clk_hw_get_rate(&gt->hw);
	pinfo.check_state = ret;
	pinfo.parent_idx  = param->parent_idx;
	print_clock_info(&pinfo, param->level);
	return ret;
}

static int __check_scgt_and_fill_reginfo(struct clock_info *pinfo,
		struct xr_clk_scgate *scgt, int region_idx, int en_cnt)
{
	int always_on = 0;
	int reg_val;
	int reg_offset;
	int ret;
	int scgt_onoff;

	if (IS_ENABLED(CONFIG_XRING_CLK_ALWAYS_ON))
		always_on = 1;
	else
		always_on = scgt->flags & CLK_SCGATE_ALWAYS_ON_MASK;

	reg_val = readl(scgt->reg);
	scgt_onoff = reg_val & BIT(scgt->bit_idx);
	if (!always_on) {
		if (scgt_onoff)
			ret = (en_cnt ? MATCH : MISMATCH);
		else
			ret = (en_cnt ? MISMATCH : MATCH);
	} else {
		if (scgt_onoff)
			ret = MATCH;
		else
			ret = MISMATCH;
	}

	reg_offset = (unsigned int)(scgt->reg - get_xr_clk_base(region_idx));
	pinfo->reg[0]     = g_crg_regions[region_idx].base_addr + reg_offset;
	pinfo->reg_val[0] = reg_val;
	pinfo->h_bit[0]   = scgt->bit_idx;
	pinfo->l_bit[0]   = scgt->bit_idx;
	return ret;
}

static int check_clk_scgate(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_type_info *clk_type = param->clk_type;
	struct xr_clk_scgate *scgt = NULL;
	int en_cnt;
	int ret = MISMATCH;
	int region_idx, region_state;

	scgt = container_of(param->hw, struct xr_clk_scgate, hw);

	region_idx = get_clk_crg_idx(scgt->reg);
	if (region_idx >= XR_CLK_MAX_BASECRG) {
		clkerr("Failed to get clk[%s] base addr!", clk_type->name);
		return -EINVAL;
	}
	region_state = g_crg_regions[region_idx].region_ok();
	en_cnt = clk_hw_is_enabled(param->hw);
	if (region_state)
		ret = __check_scgt_and_fill_reginfo(&pinfo, scgt, region_idx, en_cnt);
	else
		ret = MATCH;

	pinfo.region_stat = region_state;
	pinfo.region_name = g_crg_regions[region_idx].region_name;
	pinfo.clk_name    = clk_type->name;
	pinfo.clk_type    = g_clk_check_funcs[clk_type->type].alias;
	pinfo.enable_cnt  = en_cnt;
	pinfo.rate = clk_hw_get_rate(&scgt->hw);
	pinfo.check_state = ret;
	pinfo.parent_idx  = param->parent_idx;
	print_clock_info(&pinfo, param->level);
	return ret;
}

#define PMU_CLK_FAKE_VALUE 0xF
#define PMU_CLK_FAKE_ALWAYS_ON 0x1
static int check_clk_pmu(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_type_info *clk_type = param->clk_type;
	struct xr_clk_pmu *pmuclk = NULL;
	int always_on, en_cnt, pmuclk_onoff;
	int ret = MISMATCH;
	unsigned int reg_val = 0;

	pmuclk = container_of(param->hw, struct xr_clk_pmu, hw);

	en_cnt = clk_hw_is_enabled(param->hw);

	if (IS_ENABLED(CONFIG_XRING_CLK_ALWAYS_ON))
		always_on = 1;
	else
		always_on = pmuclk->always_on;

	ret = xr_pmic_reg_read(pmuclk->offset, &reg_val);
	if (ret) {
		clkerr("get pmu clk: %s enable status failed,ret=%d\n",
				clk_hw_get_name(param->hw), ret);
		pmuclk_onoff = en_cnt;
	} else {
		pmuclk_onoff = reg_val & pmuclk->bit_mask;
	}

	if (!always_on) {
		if (pmuclk_onoff)
			ret = (en_cnt ? MATCH : MISMATCH);
		else
			ret = (en_cnt ? MISMATCH : MATCH);
	} else {
		if (pmuclk_onoff)
			ret = MATCH;
		else
			ret = MISMATCH;
	}

	pinfo.region_stat = g_crg_regions[XR_CLK_PMUCTRL].region_ok();
	pinfo.region_name = g_crg_regions[XR_CLK_PMUCTRL].region_name;
	pinfo.clk_name    = clk_type->name;
	pinfo.clk_type    = g_clk_check_funcs[clk_type->type].alias;
	pinfo.reg[0]      = pmuclk->offset;
	pinfo.reg_val[0]  = reg_val;
	pinfo.h_bit[0]    = ffs(pmuclk->bit_mask) - 1;
	pinfo.l_bit[0]    = ffs(pmuclk->bit_mask) - 1;
	pinfo.enable_cnt  = en_cnt;
	pinfo.rate = clk_hw_get_rate(&pmuclk->hw);
	pinfo.check_state = ret;
	pinfo.parent_idx  = param->parent_idx;
	print_clock_info(&pinfo, param->level);
	return ret;
}

static int check_clk_dvfs(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_type_info *clk_type = param->clk_type;
	int ret = MATCH;

	pinfo.clk_name    = clk_type->name;
	pinfo.clk_type    = g_clk_check_funcs[clk_type->type].alias;
	pinfo.enable_cnt  = clk_hw_is_enabled(param->hw);
	pinfo.rate        = clk_hw_get_rate(param->hw);
	pinfo.check_state = ret;
	pinfo.parent_idx  = param->parent_idx;
	print_clock_info(&pinfo, param->level);

	return ret;
}

static int check_clk_dvfs_gt(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_type_info *clk_type = param->clk_type;
	struct xr_clk_gate *gt = NULL;
	int ret = MATCH;

	gt = container_of(param->hw, struct xr_clk_gate, hw);

	pinfo.clk_name    = clk_type->name;
	pinfo.clk_type    = g_clk_check_funcs[clk_type->type].alias;
	pinfo.enable_cnt  = clk_hw_is_enabled(param->hw);
	pinfo.rate        = clk_hw_get_rate(&gt->hw);
	pinfo.check_state = ret;
	pinfo.parent_idx  = param->parent_idx;
	print_clock_info(&pinfo, param->level);
	return ret;
}

static int __check_fds_and_fill_reginfo(struct clk_check_param *param,
			int region_idx, unsigned long rate, struct clock_info *pinfo)
{
	unsigned int sw_val, div_val, scgt_val;
	unsigned long pll_rate;
	unsigned int base_addr;
	struct xr_clk_fast_dfs *fds;
	int ret = MATCH;

	fds = container_of(param->hw, struct xr_clk_fast_dfs, hw);

	base_addr = g_crg_regions[region_idx].base_addr;
	/* get real sw&div val */
	sw_val = readl(fds->base + fds->hw_cfg.sw_cfg[0]);
	pinfo->reg_val[0] = sw_val;
	div_val = readl(fds->base + fds->hw_cfg.div_cfg[0]);
	pinfo->reg_val[1] = div_val;
	/* get sw reg info */
	pinfo->reg[0] = base_addr + fds->hw_cfg.sw_cfg[0];
	pinfo->h_bit[0] = fds->hw_cfg.sw_cfg[1] + fds->hw_cfg.sw_cfg[2] - 1;
	pinfo->l_bit[0] = fds->hw_cfg.sw_cfg[1];
	/* div reg info */
	pinfo->reg[1] = base_addr + fds->hw_cfg.div_cfg[0];
	pinfo->h_bit[1] = fds->hw_cfg.div_cfg[1] + fds->hw_cfg.div_cfg[2] - 1;
	pinfo->l_bit[1] = fds->hw_cfg.div_cfg[1];

	/* calculate real rate and check if rate match or not */
	sw_val >>= fds->hw_cfg.sw_cfg[1];
	sw_val &= bitmask(fds->hw_cfg.sw_cfg[2]);
	pll_rate = fds->sw_freq[sw_val];
	div_val >>= fds->hw_cfg.div_cfg[1];
	div_val &= bitmask(fds->hw_cfg.div_cfg[2]);
	div_val++;
	if (rate != (pll_rate / div_val))
		ret += MISMATCH;

	/* check if enable_state match or not */
	if (fds->gate_flag == FAST_DFS_SCGT_GATE) {
		scgt_val = readl(fds->base + fds->hw_cfg.scgt_cfg[0]);
		/* record scgt reg info */
		pinfo->reg_val[2] = scgt_val;
		pinfo->reg[2] = base_addr + fds->hw_cfg.scgt_cfg[0];
		pinfo->h_bit[2] = fds->hw_cfg.scgt_cfg[1];
		pinfo->l_bit[2] = fds->hw_cfg.scgt_cfg[1];
		/* check scgt here */
		scgt_val &= BIT(fds->hw_cfg.scgt_cfg[1]);
		if (clk_hw_is_enabled(param->hw))
			ret += (scgt_val > 0 ? MATCH : MISMATCH);
		else
			ret += (scgt_val > 0 ? MISMATCH : MATCH);
	}

	return ret;
}

static int check_clk_fastdfs(struct clk_check_param *param)
{
	struct clock_info pinfo = { 0 };
	struct clk_type_info *clk_type = param->clk_type;
	struct xr_clk_fast_dfs *fds = NULL;
	unsigned long rate;
	int region_idx, region_state;
	int ret = MATCH;

	fds = container_of(param->hw, struct xr_clk_fast_dfs, hw);

	if (clk_type->type >= MAX_CLOCK_TYPE) {
		clkerr("clock type idx err!\n");
		return -EINVAL;
	}

	region_idx = get_clk_crg_idx(fds->base);
	if (region_idx >= XR_CLK_MAX_BASECRG) {
		clkerr("Failed to get clk[%s] base addr!", clk_type->name);
		return -EINVAL;
	}
	region_state = g_crg_regions[region_idx].region_ok();
	rate = clk_hw_get_rate(param->hw);

	if (region_state)
		ret = __check_fds_and_fill_reginfo(param, region_idx, rate, &pinfo);
	else
		ret = MATCH;

	pinfo.clk_name    = clk_type->name;
	pinfo.clk_type    = g_clk_check_funcs[clk_type->type].alias;
	pinfo.enable_cnt  = clk_hw_is_enabled(param->hw);
	pinfo.rate        = rate;
	pinfo.check_state = ret;
	pinfo.parent_idx  = param->parent_idx;

	print_clock_info(&pinfo, param->level);

	return ret;
}

/******************clk_check_function*********************************/
static int clk_get_parent_indx(struct clk_hw *hw)
{
	if (IS_ERR_OR_NULL(hw)) {
		clkerr("clk hw is NULL\n");
		return -EINVAL;
	}

	if (clk_hw_get_num_parents(hw))
		return clk_hw_get_parent_index(hw);
	else
		return CLK_NO_PARENT;
}

struct clk_type_info *clk_get_type(struct clk_hw *hw)
{
	int i;
	const char *clk_name;

	if (IS_ERR_OR_NULL(hw)) {
		clkerr("get clk type failed cause clk_hw is null\n");
		return NULL;
	}

	clk_name = clk_hw_get_name(hw);
	/* get clk really type */
	for (i = 0; i < XR_CLK_END; i++) {
		if (g_clk_type_list[i] && (!strcmp(clk_name, g_clk_type_list[i]->name)))
			return g_clk_type_list[i];
	}
	clkinfo("can't get %s type!\n", clk_name);
	return NULL;
}
EXPORT_SYMBOL_GPL(clk_get_type);

static int clock_check(struct clk_hw *hw, unsigned int level, unsigned int parent_idx)
{
	int ret = 0;
	struct clk_type_info *ctype;
	struct clk_check_param param;

	param.hw = hw;
	param.level = level;
	param.parent_idx = parent_idx;

	ctype = clk_get_type(hw);
	if (!ctype)
		return -ENODEV;

	param.clk_type = ctype;
	if (g_clk_check_funcs[ctype->type].check_func)
		ret = g_clk_check_funcs[ctype->type].check_func(&param);

	return ret;
}

static int __find_all_clock_sources(struct clk_hw *hw,
		unsigned int level, unsigned int parent_idx)
{
	struct clk_type_info *ctype;
	struct clk_hw *parent = NULL;
	struct xr_dvfs_clk *dclk = NULL;
	unsigned int temp_indx;
	unsigned int cur_pindx = parent_idx;
	int num_parent;
	int ret = 0;
	int i;

	if (IS_ERR_OR_NULL(hw))
		return -EINVAL;

	ret += clock_check(hw, level, parent_idx);

	ctype = clk_get_type(hw);
	if (IS_ERR_OR_NULL(ctype))
		return -EINVAL;

	if (ctype->type == CLOCK_DVFS) {
		dclk = container_of(hw, struct xr_dvfs_clk, hw);
		if (parent_idx >= CLK_PARENT_IDX_CUR_OFFSET)
			parent_idx = CLK_PARENT_IDX_CUR_OFFSET;
		else
			parent_idx = CLK_PARENT_IDX_GREY_OFFSET;
		parent_idx += clk_get_parent_indx(*dclk->friend_hw);
		ret += __find_all_clock_sources(*dclk->friend_hw, level + 1, parent_idx);
		return ret;
	}

	num_parent = clk_hw_get_num_parents(hw);
	for (i = 0; i < num_parent; i++) {
		parent = clk_hw_get_parent_by_index(hw, i);
		if (IS_ERR_OR_NULL(parent)) {
			clkerr("%s get parent err\n", clk_hw_get_name(hw));
			return -EINVAL;
		}

		temp_indx = clk_get_parent_indx(hw);
		if ((temp_indx == i) && (cur_pindx >= CLK_PARENT_IDX_CUR_OFFSET))
			parent_idx = clk_get_parent_indx(parent) + CLK_PARENT_IDX_CUR_OFFSET;
		else
			parent_idx = clk_get_parent_indx(parent) + CLK_PARENT_IDX_GREY_OFFSET;
		ret += __find_all_clock_sources(parent, level + 1, parent_idx);
	}

	return ret;
}

static int find_all_clock_sources(struct clk_hw *hw)
{
	unsigned int parent_idx;
	int ret = 0;

	if (clk_hw_get_num_parents(hw))
		parent_idx = clk_hw_get_parent_index(hw);
	else
		parent_idx = CLK_NO_PARENT;

	ret = __find_all_clock_sources(hw, 0, parent_idx + CLK_PARENT_IDX_CUR_OFFSET);

	return ret;
}

static int find_single_clock_source(struct clk_hw *hw)
{
	struct clk_type_info *ctype;
	struct clk_hw *chw = hw;
	struct xr_dvfs_clk *dclk = NULL;
	int level = 0;
	unsigned int parent_idx = 0;
	int ret = 0;

	while (!IS_ERR_OR_NULL(chw)) {
		if (clk_hw_get_num_parents(chw) > 0)
			parent_idx = clk_hw_get_parent_index(chw);
		else
			parent_idx = CLK_NO_PARENT;
		ret += clock_check(chw, level, parent_idx);

		/* dvfs clock get it's friend_clk instead of parent_clk */
		ctype = clk_get_type(chw);
		if (IS_ERR_OR_NULL(ctype))
			return -EINVAL;
		if (ctype->type == CLOCK_DVFS) {
			dclk = container_of(chw, struct xr_dvfs_clk, hw);
			chw = *dclk->friend_hw;
		} else {
			chw = clk_hw_get_parent(chw);
		}

		level++;
	}

	return ret;
}

int clk_find_path(struct clk_hw *hw, int show_source)
{
	int ret = 0;
	const char *space = "    ";
	const char *line = "-------------------------";

	CLK_SHORT_PRINT("%56senable%sregion%sregion\n", space, space, space);
	CLK_SHORT_PRINT("%s%s%22s%s%5s%s%5s%s%s%s%s%s%s%s%s%s%s%s%s%s\n",
				space, "clock", space, "clock_type", space, "rate",
				space, "count", space, "name", space, "state",
				space, "reg", space, "reg_val", space, "bit", space, "match");
	CLK_SHORT_PRINT("------%s%s%s%s------\n", line, line, line, line);

	if (show_source)
		ret = find_all_clock_sources(hw);
	else
		ret = find_single_clock_source(hw);

	CLK_SHORT_PRINT("[  CLK: %s ][ RET: %d ][ RESULT: %s ]\n",
			clk_hw_get_name(hw), ret, (ret == 0 ? "Success" : "Failure"));

	return ret;
}
EXPORT_SYMBOL_GPL(clk_find_path);

/******************* clock leaf end **********************/
/******************* clock traverse test start **********************/
static int __do_clk_traverse_test(struct clk_check *checklist,
	unsigned int case_count)
{
	struct clk_check *clk_check = NULL;
	struct clk_hw *hw = NULL;
	unsigned long rate;
	int str_num, r_num;
	unsigned int fail_count = 0;
	unsigned int fail_rate_cnt;
	int ret;

	clk_check = checklist;
	for (str_num = 0; str_num < case_count; str_num++) {
		hw = find_clk_hw_by_name(clk_check->clk_name);
		if (IS_ERR_OR_NULL(hw)) {
			clkerr("%s get clk_hw failed!!\n", clk_check->clk_name);
			fail_count++;
			clk_check++;
			continue;
		}

		ret = clk_prepare_enable(hw->clk);
		if (ret) {
			clkerr("%s clk_prepare_enable failed!!\n", clk_check->clk_name);
			fail_count++;
			clk_check++;
			continue;
		}

		fail_rate_cnt = 0;
		for (r_num = 0; r_num < clk_check->rate_num; r_num++) {
			ret = clk_set_rate(hw->clk, clk_check->rate[r_num]);
			if (ret)
				clkerr("%s set rate %lu failed!\n ", clk_check->clk_name,
						clk_check->rate[r_num]);
			rate = clk_get_rate(hw->clk);
			if (abs(rate - clk_check->exp_rate[r_num]) > 100) {
				clkerr("[%s] set:%lu exp:%lu actual:%lu!\n", clk_check->clk_name,
					clk_check->rate[r_num], clk_check->exp_rate[r_num], rate);
				fail_rate_cnt++;
			}
		}
		if (fail_rate_cnt > 0) {
			fail_count++;
			clkinfo("[%s] set_rate fail[%d]/total[%d]\n", clk_check->clk_name,
						fail_rate_cnt, clk_check->rate_num);
		}

		clk_disable_unprepare(hw->clk);
		clkinfo("%s check done\n", clk_check->clk_name);
		clk_check++;
	}

	return fail_count;
}

/* xr_clk_traverse_test: enable & set profile rate & disable leaf clock.
 * return: fail test number of clock.
 */
unsigned int xr_clk_traverse_test(void)
{
	struct clk_traverse *clk_tra = NULL;
	struct clk_traverse *clk_traverse_group = NULL;
	unsigned int crg_num;
	unsigned int fail_num = 0;
	unsigned int total_case = 0;
	unsigned int total_fail = 0;
	int i;

	clk_traverse_group = get_clk_traverse_group();
	crg_num = get_clk_traverse_group_num();

	if ((clk_traverse_group == NULL) || (crg_num == 0)) {
		clkerr("no traverse crg group info\n");
		return 0;
	}

	for (i = 0; i < crg_num; i++) {
		clk_tra = (clk_traverse_group + i);
		if (g_crg_regions[clk_tra->crg_id].region_ok()) {
			clkinfo("******%s_CRG traverse start******\n",
				g_crg_regions[clk_tra->crg_id].region_name);
			total_case += clk_tra->check_num;
			fail_num = __do_clk_traverse_test(clk_tra->check_list, clk_tra->check_num);
			clkinfo("******%s_CRG traverse finsh, case_num:%d, fail:%d******\n",
				g_crg_regions[clk_tra->crg_id].region_name,
				clk_tra->check_num, fail_num);
		}
		total_fail += fail_num;
	}

	clkinfo("[clk traverse test finsh,[total:%d] [pass: %d] [fail: %d]\n",
		total_case, total_case - total_fail, total_fail);
	return total_fail;
}
EXPORT_SYMBOL_GPL(xr_clk_traverse_test);
/******************* clock traverse test end **********************/

/******************* clock dvfs test start **********************/
static int __do_dvfs_clk_test(struct dvfs_check *dvfs_list, unsigned int case_count)
{
	struct dvfs_check *clk_check = NULL;
	struct clk_hw *hw = NULL;
	unsigned long rate;
	int str_num, r_num;
	int ret;

	clk_check = dvfs_list;
	for (str_num = 0; str_num < case_count; str_num++) {
		hw = find_clk_hw_by_name(clk_check->clk_name);
		if (IS_ERR_OR_NULL(hw)) {
			clkerr("%s get clk_hw failed!!\n", clk_check->clk_name);
			continue;
		}

		ret = clk_prepare_enable(hw->clk);
		if (ret) {
			clkerr("%s clk_prepare_enable failed!!\n", clk_check->clk_name);
			continue;
		}

		for (r_num = 0; r_num < clk_check->rate_num; r_num++) {
			ret = clk_set_rate(hw->clk, clk_check->rate[r_num]);
			if (ret)
				clkerr("%s set rate %lu failed!\n ", clk_check->clk_name,
						clk_check->rate[r_num]);
			rate = clk_get_rate(hw->clk);
			if (abs(rate - clk_check->exp_rate[r_num]) > 100)
				clkerr("[%s] set:%lu exp:%lu actual:%lu!\n", clk_check->clk_name,
					clk_check->rate[r_num], clk_check->exp_rate[r_num], rate);
		}

		clk_disable_unprepare(hw->clk);
		clkinfo("%s check done\n", clk_check->clk_name);
		clk_check++;
	}

	return 0;
}

static int mediabus_freq_check(struct media_bus *mbus_inst, int bus_num, int r_num)
{
	unsigned int i;
	struct clk_hw *hw = NULL;
	unsigned long rate;

	for (i = 0; i < bus_num; i++) {
		hw = find_clk_hw_by_name(mbus_inst[i].clk_name);
		if (IS_ERR_OR_NULL(hw)) {
			clkerr("%s get clk_hw failed!!\n", mbus_inst[i].clk_name);
			continue;
		}
		rate = clk_get_rate(hw->clk);
		if (abs(rate - mbus_inst[i].rate[r_num]) > 100) {
			clkerr("[%s] exp:%lu actual:%lu!\n", mbus_inst[i].clk_name,
				mbus_inst[i].rate[r_num], rate);
			continue;
		}
	}
	return 0;
}

static int __do_dvfs_media_test(struct dvfs_check *dvfs_list,
	unsigned int case_count)
{
	struct dvfs_check *clk_check = NULL;
	struct clk_hw *hw = NULL;
	int str_num, r_num;
	int ret;

	clk_check = dvfs_list;
	for (str_num = 0; str_num < case_count; str_num++) {
		hw = find_clk_hw_by_name(clk_check->clk_name);
		if (IS_ERR_OR_NULL(hw)) {
			clkerr("%s get clk_hw failed!!\n", clk_check->clk_name);
			continue;
		}

		ret = clk_prepare_enable(hw->clk);
		if (ret) {
			clkerr("%s clk_prepare_enable failed!!\n", clk_check->clk_name);
			continue;
		}

		for (r_num = 0; r_num < clk_check->rate_num; r_num++) {
			ret = clk_set_rate(hw->clk, clk_check->rate[r_num]);
			if (ret)
				clkerr("%s set rate %lu failed!\n ", clk_check->clk_name,
						clk_check->rate[r_num]);
			(void)mediabus_freq_check(clk_check->bus_cfg, clk_check->bus_num, r_num);
		}

		clk_disable_unprepare(hw->clk);
		clkinfo("%s check media done\n", clk_check->clk_name);
		clk_check++;
	}

	return 0;
}

static int __do_dvfs_volt_test(struct dvfs_check *dvfs_list,
	unsigned int case_count)
{
	struct dvfs_check *clk_check = NULL;
	struct clk_hw *hw = NULL;
	int str_num, r_num;
	int ret;

	clk_check = dvfs_list;
	for (str_num = 0; str_num < case_count; str_num++) {
		hw = find_clk_hw_by_name(clk_check->clk_name);
		if (IS_ERR_OR_NULL(hw)) {
			clkerr("%s get clk_hw failed!!\n", clk_check->clk_name);
			continue;
		}

		ret = clk_prepare_enable(hw->clk);
		if (ret) {
			clkerr("%s clk_prepare_enable failed!!\n", clk_check->clk_name);
			continue;
		}

		for (r_num = 0; r_num < clk_check->rate_num; r_num++) {
			ret = clk_set_rate(hw->clk, clk_check->rate[r_num]);
			if (ret)
				clkerr("%s set rate %lu failed!\n ", clk_check->clk_name,
						clk_check->rate[r_num]);
			ret = dvs_vote_check(clk_check->dev_id, clk_check->exp_dvs_val[r_num],
				clk_check->exp_pmu_val[r_num]);
			if (ret) {
				clkerr("%s volt check fail, dev %u rate %lu, expt dvs %u\n",
					clk_check->clk_name, clk_check->dev_id,
					clk_check->rate[r_num], clk_check->exp_dvs_val[r_num]);
			}
		}

		clk_disable_unprepare(hw->clk);
		clkinfo("%s check volt done\n", clk_check->clk_name);
		clk_check++;
	}

	return 0;
}

unsigned int xr_autotest_dvfs_test(void)
{
	struct clk_traverse *clk_tra = NULL;
	struct clk_traverse *clk_traverse_group = NULL;
	unsigned int crg_num;
	int i;

	clk_traverse_group = get_clk_dvfs_group();
	crg_num = get_clk_dvfs_group_num();

	if ((clk_traverse_group == NULL) || (crg_num == 0)) {
		clkerr("no traverse crg group info\n");
		return 0;
	}

	/* fast dfs check */
	for (i = 0; i < crg_num; i++) {
		clk_tra = (clk_traverse_group + i);
		if (g_crg_regions[clk_tra->crg_id].region_ok()) {
			clkinfo("******%s_CRG dvfs freq check start******\n",
				g_crg_regions[clk_tra->crg_id].region_name);
			__do_dvfs_clk_test(clk_tra->dvfs_list, clk_tra->check_num);
			clkinfo("******%s_CRG dvfs freq check finsh, case_num:%d******\n",
				g_crg_regions[clk_tra->crg_id].region_name,
				clk_tra->check_num);
		}
	}

	/* media dfs check */
	for (i = 0; i < crg_num; i++) {
		clk_tra = (clk_traverse_group + i);
		if (g_crg_regions[clk_tra->crg_id].region_ok()) {
			clkinfo("******%s_CRG dvfs media check start******\n",
				g_crg_regions[clk_tra->crg_id].region_name);
			__do_dvfs_media_test(clk_tra->dvfs_list, clk_tra->check_num);
			clkinfo("******%s_CRG dvfs media check finsh, case_num:%d******\n",
				g_crg_regions[clk_tra->crg_id].region_name,
				clk_tra->check_num);
		}
	}

	/* volt check */
	for (i = 0; i < crg_num; i++) {
		clk_tra = (clk_traverse_group + i);
		if (g_crg_regions[clk_tra->crg_id].region_ok()) {
			clkinfo("******%s_CRG dvfs volt check start******\n",
				g_crg_regions[clk_tra->crg_id].region_name);
			__do_dvfs_volt_test(clk_tra->dvfs_list, clk_tra->check_num);
			clkinfo("******%s_CRG dvfs volt check finsh, case_num:%d******\n",
				g_crg_regions[clk_tra->crg_id].region_name,
				clk_tra->check_num);
		}
	}

	clkinfo("clk dvfs test finsh\n");
	return 0;
}
EXPORT_SYMBOL_GPL(xr_autotest_dvfs_test);
/******************* clock dvfs test end **********************/
