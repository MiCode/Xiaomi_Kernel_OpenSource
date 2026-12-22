/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 */

#ifndef __IP_REGULATOR_GPC_OP__
#define __IP_REGULATOR_GPC_OP__

#include "../soc_addr_base.h"
#include "../media1_ctrl.h"
#include "../media2_lpctrl.h"
#include "disp_subsys_gpc.h"
#include "vdec_subsys_gpc_tb.h"
#include "veu_subsys_gpc.h"
#include "isp_gpc_tb.h"
#include "venc_subsys_gpc_tb.h"

static int xr_regl_gpc_is_pwr_on_done(int regl_id)
{
	u32 m1_ctrl_base_addr = F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE;
	u32 m2_ctrl_base_addr = F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE;
	u32 pwr_stat_addr;
	u32 val;
	int pwr_on_done = 0;

	switch (regl_id) {
	case ISP_FE_HDR_ID:
		pwr_stat_addr = m2_ctrl_base_addr + MEDIA2_LPCTRL_SC_GPC_FE_HDR_INTR_PU(SC_GPC_FE_HDR_BASE_0);
		break;
	case ISP_FE_HRES0_ID:
		pwr_stat_addr = m2_ctrl_base_addr + MEDIA2_LPCTRL_SC_GPC_FE_HRES0_INTR_PU(SC_GPC_FE_HRES0_BASE_0);
		break;
	case ISP_FE_HRES1_ID:
		pwr_stat_addr = m2_ctrl_base_addr + MEDIA2_LPCTRL_SC_GPC_FE_HRES1_INTR_PU(SC_GPC_FE_HRES1_BASE_0);
		break;
	case ISP_PE_ID:
		pwr_stat_addr = m2_ctrl_base_addr + MEDIA2_LPCTRL_SC_GPC_PE_INTR_PU(SC_GPC_PE_BASE_0);
		break;
	case ISP_CVE_ID:
		pwr_stat_addr = m2_ctrl_base_addr + MEDIA2_LPCTRL_SC_GPC_CVE_LA_INTR_PU(SC_GPC_CVE_LA_BASE_0);
		break;
	case VENC_SUBSYS_ID:
		pwr_stat_addr = m2_ctrl_base_addr + MEDIA2_LPCTRL_SC_GPC_VENC_INTR_PU(SC_GPC_VENC_BASE_0);
		break;
	case DPU0_ID:
		pwr_stat_addr = m1_ctrl_base_addr + MEDIA1_CTRL_DISP_SUBSYS_GPC_INTR_PU(DISP_SUBSYS_GPC_BASE_0);
		break;
	case DPU1_ID:
		pwr_stat_addr = m1_ctrl_base_addr + MEDIA1_CTRL_DPU_PART1_GPC_INTR_PU(DPU_PART1_GPC_BASE_0);
		break;
	case DPU2_ID:
		pwr_stat_addr = m1_ctrl_base_addr + MEDIA1_CTRL_DPU_PART2_GPC_INTR_PU(DPU_PART2_GPC_BASE_0);
		break;
	case DPU3_ID:
		pwr_stat_addr = m1_ctrl_base_addr + MEDIA1_CTRL_DPU_PART3_GPC_INTR_PU(DPU_PART3_GPC_BASE_0);
		break;
	case VEU_TOP_SUBSYS_ID:
		pwr_stat_addr = m1_ctrl_base_addr + MEDIA1_CTRL_VEU_SUBSYS_GPC_INTR_PU(VEU_SUBSYS_GPC_BASE_0);
		break;
	case VDEC_SUBSYS_ID:
		pwr_stat_addr = m1_ctrl_base_addr + MEDIA1_CTRL_VDEC_SUBSYS_GPC_INTR_PU(VDEC_SUBSYS_GPC_BASE_0);
		break;
	default:
		XR_REGL_LOG_ERR("is_pwr_on_done invalid id %d\n", regl_id);
		return 0;
	}

	val = read_reg(pwr_stat_addr, "");
	if (val & GPC_POWER_ON_SUCESS)
		pwr_on_done = 1;

	return pwr_on_done;
}

static int xr_regl_gpc_isp_fe_hdr_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(ISP_FE_HDR_ID)) {
		XR_REGL_LOG_INFO("isp_fe_hdr gpc is already power on\n");
		return 0;
	}

	isp_fe_hdr_gpc_pre_setting();
	isp_fe_hdr_vote_pwrup();
	isp_fe_hdr_gpc_clr_pu_intr();

	return 0;
}

static int xr_regl_gpc_isp_fe_hdr_power_off(struct xr_regl_param *param)
{
	isp_fe_hdr_vote_pwrdwn();
	isp_fe_hdr_gpc_clr_pd_intr();

	return 0;
}

static int xr_regl_gpc_isp_fe_res0_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(ISP_FE_HRES0_ID)) {
		XR_REGL_LOG_INFO("isp_fe_hres0 gpc is already power on\n");
		return 0;
	}

	isp_fe_hres0_gpc_pre_setting();
	isp_fe_hres0_vote_pwrup();
	isp_fe_hres0_gpc_clr_pu_intr();

	return 0;
}

static int xr_regl_gpc_isp_fe_res0_power_off(struct xr_regl_param *param)
{
	isp_fe_hres0_vote_pwrdwn();
	isp_fe_hres0_gpc_clr_pd_intr();

	return 0;
}

static int xr_regl_gpc_isp_fe_res1_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(ISP_FE_HRES1_ID)) {
		XR_REGL_LOG_INFO("isp_fe_hres1 gpc is already power on\n");
		return 0;
	}

	isp_fe_hres1_gpc_pre_setting();
	isp_fe_hres1_vote_pwrup();
	isp_fe_hres1_gpc_clr_pu_intr();

	return 0;
}

static int xr_regl_gpc_isp_fe_res1_power_off(struct xr_regl_param *param)
{
	isp_fe_hres1_vote_pwrdwn();
	isp_fe_hres1_gpc_clr_pd_intr();

	return 0;
}

static int xr_regl_gpc_isp_pe_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(ISP_PE_ID)) {
		XR_REGL_LOG_INFO("isp_pe gpc is already power on\n");
		return 0;
	}

	isp_pe_gpc_pre_setting();
	isp_pe_vote_pwrup();
	isp_pe_gpc_clr_pu_intr();

	return 0;
}

static int xr_regl_gpc_isp_pe_power_off(struct xr_regl_param *param)
{
	isp_pe_vote_pwrdwn();
	isp_pe_gpc_clr_pd_intr();

	return 0;
}

static int xr_regl_gpc_isp_cve_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(ISP_CVE_ID)) {
		XR_REGL_LOG_INFO("isp_cve gpc is already power on\n");
		return 0;
	}

	isp_cve_la_gpc_pre_setting();
	isp_cve_la_vote_pwrup();
	isp_cve_la_gpc_clr_pu_intr();

	return 0;
}

static int xr_regl_gpc_isp_cve_power_off(struct xr_regl_param *param)
{
	isp_cve_la_vote_pwrdwn();
	isp_cve_la_gpc_clr_pd_intr();

	return 0;
}

static int xr_regl_gpc_dpu0_power_on(struct xr_regl_param *param)
{
	int sel_ipi1_clk_from_ipi1 = 0;
	int sel_ipi_clk_from_cdphy = 0;

	if (xr_regl_gpc_is_pwr_on_done(DPU0_ID)) {
		XR_REGL_LOG_INFO("dpu0 is already power on\n");
		return 0;
	}

	dpu_top_gpc_pwron(sel_ipi1_clk_from_ipi1, sel_ipi_clk_from_cdphy);
	dpu_top_pwron_gpc_pwrup();

	return 0;
}

static int xr_regl_gpc_dpu0_power_off(struct xr_regl_param *param)
{
	dpu_top_gpc_pwron_gpc_pwrdn();

	return 0;
}

static int xr_regl_gpc_dpu1_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(DPU1_ID)) {
		XR_REGL_LOG_INFO("dpu1 is already power on\n");
		return 0;
	}

	dpu_p1_gpc_pwron();
	dpu_p1_pwron_gpc_pwrup();

	return 0;
}

static int xr_gpc_dpu1_power_off(int last_p1_g1_mem_sd)
{

	dpu_p1_gpc_clr_pd_intr();
	dpu_p1_gpc_pwron_gpc_pwrdn(last_p1_g1_mem_sd);

	return 0;
}

static int xr_regl_gpc_dpu1_power_off(struct xr_regl_param *param)
{

	return xr_gpc_dpu1_power_off(0);
}

static int xr_regl_gpc_dpu2_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(DPU2_ID)) {
		XR_REGL_LOG_INFO("dpu2 is already power on\n");
		return 0;
	}

	dpu_p2_gpc_pwron();
	dpu_p2_pwron_gpc_pwrup();

	return 0;
}

static int xr_regl_gpc_dpu2_power_off(struct xr_regl_param *param)
{
	dpu_p2_gpc_pwron_gpc_pwrdn();

	return 0;
}

static int xr_regl_gpc_dpu3_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(DPU3_ID)) {
		XR_REGL_LOG_INFO("dpu3 is already power on\n");
		return 0;
	}

	dpu_p3_gpc_pwron();
	dpu_p3_pwron_gpc_pwrup();

	return 0;
}

static int xr_regl_gpc_dpu3_power_off(struct xr_regl_param *param)
{
	dpu_p3_gpc_pwron_gpc_pwrdn();

	return 0;
}

static int xr_regl_gpc_veu_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(VEU_TOP_SUBSYS_ID)) {
		XR_REGL_LOG_INFO("veu_subsys is already power on\n");
		return 0;
	}

	veu_subsys_gpc_pwron();
	veu_subsys_pwron_gpc_pwrup();

	return 0;
}

static int xr_regl_gpc_veu_power_off(struct xr_regl_param *param)
{
	veu_subsys_gpc_pwron_gpc_pwrdn();

	return 0;
}

static int xr_regl_gpc_vdec_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(VDEC_SUBSYS_ID)) {
		XR_REGL_LOG_INFO("vdec_subsys is already power on\n");
		return 0;
	}

	vdec_subsys_gpc_poweronoff_preparation();
	vdec_gpc_vote_pwrup();

	return 0;
}

static int xr_regl_gpc_vdec_power_off(struct xr_regl_param *param)
{
	vdec_gpc_vote_pwrdn();

	return 0;
}

static int xr_regl_gpc_venc_power_on(struct xr_regl_param *param)
{
	if (xr_regl_gpc_is_pwr_on_done(VENC_SUBSYS_ID)) {
		XR_REGL_LOG_INFO("venc_subsys is already power on\n");
		return 0;
	}

	venc_subsys_gpc_poweronoff_preparation();
	venc_gpc_vote_pwrup();

	return 0;
}

static int xr_regl_gpc_venc_power_off(struct xr_regl_param *param)
{
	venc_gpc_vote_pwrdn();

	return 0;
}

static struct xr_regl_desc xr_regl_desc_tbl[] = {
	{ISP_FE_HDR_ID,     xr_regl_gpc_isp_fe_hdr_power_on,  xr_regl_gpc_isp_fe_hdr_power_off},
	{ISP_FE_HRES0_ID,   xr_regl_gpc_isp_fe_res0_power_on, xr_regl_gpc_isp_fe_res0_power_off},
	{ISP_FE_HRES1_ID,   xr_regl_gpc_isp_fe_res1_power_on, xr_regl_gpc_isp_fe_res1_power_off},
	{ISP_PE_ID,         xr_regl_gpc_isp_pe_power_on,      xr_regl_gpc_isp_pe_power_off},
	{ISP_CVE_ID,        xr_regl_gpc_isp_cve_power_on,     xr_regl_gpc_isp_cve_power_off},
	{DPU0_ID,           xr_regl_gpc_dpu0_power_on,        xr_regl_gpc_dpu0_power_off},
	{DPU1_ID,           xr_regl_gpc_dpu1_power_on,        xr_regl_gpc_dpu1_power_off},
	{DPU2_ID,           xr_regl_gpc_dpu2_power_on,        xr_regl_gpc_dpu2_power_off},
	{DPU3_ID,           xr_regl_gpc_dpu3_power_on,        xr_regl_gpc_dpu3_power_off},
	{VEU_TOP_SUBSYS_ID, xr_regl_gpc_veu_power_on,         xr_regl_gpc_veu_power_off},
	{VENC_SUBSYS_ID,    xr_regl_gpc_venc_power_on,        xr_regl_gpc_venc_power_off},
	{VDEC_SUBSYS_ID,    xr_regl_gpc_vdec_power_on,        xr_regl_gpc_vdec_power_off},
};
#define XR_REGL_GPC_DESC_CNT (sizeof(xr_regl_desc_tbl) / sizeof(struct xr_regl_desc))

static int xr_regl_gpc_enable(int id, int en, struct xr_regl_param *param)
{
	struct xr_regl_desc *desc;
	int i;
	int ret;

	for (i = 0; i < XR_REGL_GPC_DESC_CNT; i++) {
		desc = &xr_regl_desc_tbl[i];
		if (desc->id == id) {
			if (en)
				ret = desc->on(param);
			else
				ret = desc->off(param);

			return ret;
		}
	}

	return XR_REGL_ERR_INVALID;
}

#endif
