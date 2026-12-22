// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <linux/of.h>
#include <linux/io.h>
#include <dt-bindings/xring/platform-specific/venc_noc.h>
#include "dt-bindings/xring/platform-specific/mntn/mdr_public_if.h"
#include "plat/include/xring_venc_noc_plat.h"
#include "xring/xring_venc_log.h"
#include "xr_noc.h"

/*logging register val*/
#define ERRCLR		0x1

static int venc_noc_dts_parse_o3(void __iomem **regs, u32 *bus_num)
{
	struct device_node *venc_node = NULL;
	u32 noc_base_vaddr, noc_size;
	int ret;

	if (!regs || !bus_num) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "regs or bus_num is NULL! regs=%p, bus_num=%p.\n",
				regs, bus_num);
		return -EINVAL;
	}

	venc_node = of_find_compatible_node(NULL, NULL, "xring,vpu-enc");
	if (!venc_node) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "venc node is NULL!\n");
		return -EINVAL;
	}
	ret = of_property_read_u32(venc_node, "noc-base", &noc_base_vaddr);
	if (ret) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "noc-base failed, ret: %d\n", ret);
		return -EINVAL;
	}

	ret = of_property_read_u32(venc_node, "noc-size", &noc_size);
	if (ret) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "noc_size failed, ret: %d\n", ret);
		return -EINVAL;
	}

	xring_venc_init_klog(XRING_LOGLVL_DEBUG, "noc_base_vaddr=0x%x, noc_size=0x%x\n",
			noc_base_vaddr, noc_size);

	*regs = ioremap(noc_base_vaddr, noc_size);
	if (!*regs) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "noc_base_vaddr ioremap failed\n");
		return -EINVAL;
	}
	*bus_num = NOC_VENC;
	xring_venc_init_klog(XRING_LOGLVL_DEBUG, "regs=%p\n", *regs);
	return 0;
}

static void venc_noc_errlog_regs_get_o3(struct xring_venc_noc_parse *parse_data)
{
	if (!parse_data) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "parse data is NULL\n");
		return;
	}

	if (!parse_data->regs) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "regs is NULL\n");
		return;
	}

	parse_data->errlog.errvld = readl(parse_data->regs + SERVICE_ERR_0_ERRVLD);
	parse_data->errlog.errlog0 = readl(parse_data->regs + SERVICE_ERR_0_ERRLOG0);
	parse_data->errlog.errlog1 = readl(parse_data->regs + SERVICE_ERR_0_ERRLOG1);
	parse_data->errlog.errlog3 = readl(parse_data->regs + SERVICE_ERR_0_ERRLOG3);
	parse_data->errlog.errlog4 = readl(parse_data->regs + SERVICE_ERR_0_ERRLOG4);
	parse_data->errlog.errlog5 = readl(parse_data->regs + SERVICE_ERR_0_ERRLOG5);
	parse_data->errlog.errlog7 = readl(parse_data->regs + SERVICE_ERR_0_ERRLOG7);

	xring_venc_klog(XRING_LOGLVL_INFO, "vld : 0x%x, log0 : 0x%x, log1 : %x, log3 : 0x%x\n",
			parse_data->errlog.errvld,
			parse_data->errlog.errlog0,
			parse_data->errlog.errlog1,
			parse_data->errlog.errlog3);
	xring_venc_klog(XRING_LOGLVL_INFO, "log4 : 0x%x, log5 : 0x%x, log7 : 0x%x\n",
			parse_data->errlog.errlog4,
			parse_data->errlog.errlog5,
			parse_data->errlog.errlog7);
}

static void venc_noc_err_clr_o3(struct xring_venc_noc_parse *parse_data)
{
	if (!parse_data) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "parse data is NULL\n");
		return;
	}

	if (!parse_data->regs) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "regs is NULL\n");
		return;
	}

	writel(ERRCLR, parse_data->regs + SERVICE_ERR_0_ERRCLR);
}

static char *get_noc_errcode_str_o3(int errcode)
{
	switch (errcode) {
	case NOC_CB_FAIL:
		return "PARSE_FAIL";
	case NOC_CB_SLV:
		return "SLV";
	case NOC_CB_DEC:
		return "DEC";
	case NOC_CB_UNS:
		return "UNS";
	case NOC_CB_DISC:
		return "DISC";
	case NOC_CB_SEC:
		return "SEC";
	case NOC_CB_HIDE:
		return "HIDE";
	case NOC_CB_TMO:
		return "TMO";
	default:
		break;
	}
	return "UNKNOWN";
}

static void venc_noc_errcode_get_o3(struct xring_venc_noc_parse *parse_data)
{
	if (!parse_data) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "parse data is NULL\n");
		return;
	}

	/* parsing errcode and r/w from errlog0 */
	parse_data->errcode = (parse_data->errlog.errlog0 & SERVICE_ERR_0_ERRLOG0_ERRCODE_MASK) >>
					SERVICE_ERR_0_ERRLOG0_ERRCODE_SHIFT;
	if (parse_data->errcode > NOC_CB_TMO) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "[xr_noc] errcode %d is error\n",
				parse_data->errcode);
		parse_data->errcode = NOC_CB_FAIL;
		return;
	}
	xring_venc_klog(XRING_LOGLVL_ERROR, "[xr_noc] Venc Noc Errcode : %s\n",
			get_noc_errcode_str_o3(parse_data->errcode));
}

static void venc_noc_errlog_print_o3(struct xring_venc_noc_parse *parse_data)
{
	if (!parse_data) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "parse data is NULL\n");
		return;
	}

	xring_venc_klog(XRING_LOGLVL_ERROR, "[xr_noc] bus_name : venc, vld : 0x%x, log0 : 0x%x, log1 : %x, log3 : 0x%x\n",
					parse_data->errlog.errvld,
					parse_data->errlog.errlog0,
					parse_data->errlog.errlog1,
					parse_data->errlog.errlog3);
	xring_venc_klog(XRING_LOGLVL_ERROR, "[xr_noc] log4 : 0x%x, log5 : 0x%x, log6 : 0x0, log7 : 0x%x\n",
					parse_data->errlog.errlog4,
					parse_data->errlog.errlog5,
					parse_data->errlog.errlog7);
}

struct xring_venc_noc_parse_ops g_venc_noc_parse_ops = {
	.parse_noc_dts = venc_noc_dts_parse_o3,
	.get_errlog_regs = venc_noc_errlog_regs_get_o3,
	.get_errcode = venc_noc_errcode_get_o3,
	.clr_err_reg = venc_noc_err_clr_o3,
	.print_errlog = venc_noc_errlog_print_o3
};
