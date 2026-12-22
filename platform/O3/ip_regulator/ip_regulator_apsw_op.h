/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 */

#ifndef __IP_REGULATOR_APSW_OP__
#define __IP_REGULATOR_APSW_OP__

#include "../soc_addr_base.h"
#include "../pctrl.h"
#include "../hss2_crg.h"
#include "../hss2_sub_crg.h"
#include "../hss2_sctrl.h"
#include "../lpis_actrl.h"

#include "hss2_subsys.h"
#include "pcie_pma_diffbuf.h"

static int xr_regl_hss2_subsys_pwron(struct xr_regl_param *param)
{
	hss2_subsys_pwron();

	return 0;
}

static int xr_regl_hss2_subsys_pwroff(struct xr_regl_param *param)
{
	hss2_subsys_pwroff();

	return 0;
}

static int xr_regl_pcie_eth_sys_top_poweron(struct xr_regl_param *param)
{
	pcie_eth_sys_top_poweron();
	pcie_pma_diffbuf_powerdown();

	return 0;
}

static int xr_regl_pcie_eth_sys_top_poweroff(struct xr_regl_param *param)
{
	pcie_eth_sys_top_poweroff();

	return 0;
}

static struct xr_regl_desc xr_regl_apsw_desc_tbl[] = {
	{HSS2_SUBSYS_ID, xr_regl_hss2_subsys_pwron,        xr_regl_hss2_subsys_pwroff},
	{PCIE_ETH_ID,    xr_regl_pcie_eth_sys_top_poweron, xr_regl_pcie_eth_sys_top_poweroff},
};
#define XR_REGL_APSW_DESC_CNT (sizeof(xr_regl_apsw_desc_tbl) / sizeof(struct xr_regl_desc))

static int xr_regl_apsw_enable(int id, int en, struct xr_regl_param *param)
{
	struct xr_regl_desc *desc;
	int i;
	int ret;

	for (i = 0; i < XR_REGL_APSW_DESC_CNT; i++) {
		desc = &xr_regl_apsw_desc_tbl[i];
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
