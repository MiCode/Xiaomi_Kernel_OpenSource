/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VENC_NOC_PLAT_H_
#define _XRING_VENC_NOC_PLAT_H_

#include <linux/device.h>

struct xring_venc_noc_errlog {
	u32 errvld;
	u32 errlog0;
	u32 errlog1;
	u32 errlog2;
	u32 errlog3;
	u32 errlog4;
	u32 errlog5;
	u32 errlog6;
	u32 errlog7;
};

enum xring_venc_noc_errcode {
	ERRCODE_SLV = 0,
	ERRCODE_DEC,
	ERRCODE_UNS,
	ERRCODE_DISC,
	ERRCODE_SEC,
	ERRCODE_HIDE,
	ERRCODE_TMO,
	ERRCODE_MAXNUM
};

struct xring_venc_noc_parse {
	void __iomem *regs;
	struct xring_venc_noc_errlog errlog;
	int errcode;
};

struct xring_venc_noc_parse_ops {
	int (*parse_noc_dts)(void __iomem **regs, u32 *noc_bus_num);
	void (*get_errlog_regs)(struct xring_venc_noc_parse *parse_data);
	void (*get_errcode)(struct xring_venc_noc_parse *parse_data);
	void (*clr_err_reg)(struct xring_venc_noc_parse *parse_data);
	void (*print_errlog)(struct xring_venc_noc_parse *parse_data);
};

struct xring_venc_noc_mgr {
	void __iomem *noc_reg_va;
	u32 noc_bus_num;
	void *noc_callback_ops;
	struct xring_venc_noc_parse_ops *noc_parse_ops;
};

extern struct xring_venc_noc_parse_ops g_venc_noc_parse_ops;

#endif /* _XRING_VENC_NOC_PLAT_H_ */
