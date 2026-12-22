/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef _DP_PARSER_H_
#define _DP_PARSER_H_

#include <linux/types.h>
#include <linux/platform_device.h>
#include "dpu_hw_parser.h"

#define BLK_NAME_LEN 32

/**
 * dp_blk_cap - dp block cap structure
 * @name: the block name
 * @padd: the physical address
 * @len: the memory length
 * @vaddr: the virtual address
 */
struct dp_blk_cap {
	char name[BLK_NAME_LEN];
	u32 paddr;
	u32 len;

	void __iomem *vaddr;
};

struct dp_parser {
	int index;

	/* dptx irq number */
	int dptx_irq;
	/* length of @tmg_hw */
	int tmg_hw_len;
	/* obuf exist flag */
	int obuf_exist;
	/* if support mst */
	int mst_capable;
	/* max stream count in mst */
	int max_stream_count;
	/* if support hdcp */
	int hdcp_support;

	int stream_dsc_support[DP_MAX_STREAM_COUNT];

	/* hardware module address */
	struct dpu_hw_blk ctrl_hw;
	struct dpu_hw_blk sctrl_hw;
	struct dpu_hw_blk tmg_hw[DP_MAX_STREAM_COUNT];
	struct dpu_hw_blk msgbus_hw;
	struct dpu_hw_blk hss1_hw;
	struct dpu_hw_blk obuf_hw;
};

/**
 * dp_parser_init - init dp parser
 * @pdev: the platform device pointer
 * @parser: the returned pointer of dp parser
 *
 * Return: zero on success, -errno of failure
 */
int dp_parser_init(struct platform_device *pdev, struct dp_parser **parser);

/**
 * dp_parser_deinit - deinit dp parser
 * @parser: the pointer of dp parser
 */
void dp_parser_deinit(struct dp_parser *parser);

#endif /* _DP_PARSER_H_ */
