// SPDX-License-Identifier: GPL-2.0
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

#include <linux/slab.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/of.h>

#include "dp_display.h"
#include "dp_link.h"
#include "dp_parser.h"
#include "dpu_log.h"
#include "dpu_obuf.h"

#define DP_IOMEM_UNMAP(iomem) \
	do { \
		if (iomem) { \
			iounmap(iomem); \
			iomem = NULL; \
		} \
	} while (0)

static int dp_parser_blk_info_get(struct platform_device *pdev,
		const char *name, struct dpu_hw_blk *hw_blk)
{
	void __iomem *iomem_ptr = NULL;
	struct resource *res;
	unsigned long size;

	if (!pdev || !name || !hw_blk) {
		DP_ERROR("invalid parameters: %pK, %s, %pK\n", pdev, name, hw_blk);
		return -EINVAL;
	}

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, name);
	if (!res) {
		DP_ERROR("failed to get memory resource: %s\n", name);
		return -EINVAL;
	}

	size = resource_size(res);

	iomem_ptr = ioremap(res->start, size);
	if (!iomem_ptr) {
		DP_ERROR("failed to remap blk: %s\n", name);
		return -ENOMEM;
	}

	hw_blk->iomem_base = iomem_ptr;
	hw_blk->base_addr = res->start;
	hw_blk->blk_len = size;

	return 0;
}

static void dp_parser_blk_info_release(struct dp_parser *parser)
{
	u32 i;

	DP_IOMEM_UNMAP(parser->ctrl_hw.iomem_base);
	DP_IOMEM_UNMAP(parser->sctrl_hw.iomem_base);
	for (i = 0; i < parser->tmg_hw_len; i++)
		DP_IOMEM_UNMAP(parser->tmg_hw[i].iomem_base);

	DP_IOMEM_UNMAP(parser->msgbus_hw.iomem_base);
	DP_IOMEM_UNMAP(parser->hss1_hw.iomem_base);
	if (parser->obuf_exist)
		DP_IOMEM_UNMAP(parser->obuf_hw.iomem_base);
}

static int dp_parser_tmg_get(struct platform_device *pdev,
		struct dp_parser *parser)
{
	int ret = 0;
	u32 i = 0;

	if (parser->tmg_hw_len == 1) {
		ret = dp_parser_blk_info_get(pdev, "tmg", &parser->tmg_hw[0]);
		if (ret) {
			DP_ERROR("failed get tmg info\n");
			return ret;
		}

		return 0;
	}

	for (i = 0; i < parser->tmg_hw_len; i++) {
		char name[10];

		sprintf(name, "tmg_dp%1d", i);
		ret = dp_parser_blk_info_get(pdev, name, &parser->tmg_hw[i]);
		if (ret) {
			DP_ERROR("failed get tmg_dp%1d info\n", i);
			return ret;
		}
	}

	return 0;
}

static int dp_parser_blk_info_parse(struct platform_device *pdev,
		struct dp_parser *parser)
{
	int ret;

	ret = dp_parser_blk_info_get(pdev, "ctrl", &parser->ctrl_hw);
	if (ret) {
		DP_ERROR("failed get ctrl info\n");
		goto error;
	}

	ret = dp_parser_blk_info_get(pdev, "sctrl", &parser->sctrl_hw);
	if (ret) {
		DP_ERROR("failed get sctrl info\n");
		goto error;
	}

	ret = dp_parser_tmg_get(pdev, parser);
	if (ret) {
		DP_ERROR("failed get tmg info\n");
		goto error;
	}

	ret = dp_parser_blk_info_get(pdev, "msgbus", &parser->msgbus_hw);
	if (ret) {
		DP_ERROR("failed get msgbus info\n");
		goto error;
	}

	ret = dp_parser_blk_info_get(pdev, "hss1_crg", &parser->hss1_hw);
	if (ret) {
		DP_ERROR("failed get hss1 info\n");
		goto error;
	}

	if (parser->obuf_exist) {
		ret = dp_parser_blk_info_get(pdev, "obuf", &parser->obuf_hw);
		if (ret) {
			DP_ERROR("failed get obuf info\n");
			goto error;
		}
	}

	return 0;
error:
	dp_parser_blk_info_release(parser);
	return ret;
}

static void dp_parser_signal_table_parse(struct platform_device *pdev)
{
	u32 link_rate, swing_level, preemp_level, pre, main, post;
	const char *signal_table_name = "signal-table";
	int element_count = 0, tuple_count = 0;
	const u32 tuple_size = 6;
	int ret = 0;
	u32 i;

	element_count = of_property_count_u32_elems(pdev->dev.of_node, signal_table_name);
	if (element_count < 0 || element_count % tuple_size != 0) {
		DP_INFO("unspecified signal-table\n");
		return;
	}

	tuple_count = element_count / tuple_size;

	for (i = 0; i < tuple_count; i++) {
		ret = of_property_read_u32_index(pdev->dev.of_node,
				signal_table_name, i * tuple_size, &link_rate);
		if (ret) {
			DP_ERROR("failed to parse link_rate, index %d, ret %d\n", i * tuple_size, ret);
			return;
		}
		if (link_rate > DP_LINK_RATE_MAX) {
			DP_ERROR("invalid link_rate %d\n", link_rate);
			return;
		}

		ret = of_property_read_u32_index(pdev->dev.of_node,
				signal_table_name, i * tuple_size + 1, &swing_level);
		if (ret) {
			DP_ERROR("failed to parse swing_level, index %d, ret %d\n", i * tuple_size + 1, ret);
			return;
		}
		if (swing_level > MAX_VOLTAGE_SWING_LEVEL) {
			DP_ERROR("invalid swing_level %d\n", swing_level);
			return;
		}

		ret = of_property_read_u32_index(pdev->dev.of_node,
				signal_table_name, i * tuple_size + 2, &preemp_level);
		if (ret) {
			DP_ERROR("failed to parse preemp_level, index %d, ret %d\n", i * tuple_size + 2, ret);
			return;
		}
		if (preemp_level > MAX_PRE_EMPHASIS_LEVEL) {
			DP_ERROR("invalid preemp_level %d\n", preemp_level);
			return;
		}
		if (swing_level + preemp_level > MAX_VOLTAGE_SWING_LEVEL) {
			DP_ERROR("invalid swing_level %d and preemp_level %d combination\n",
					swing_level, preemp_level);
			return;
		}

		ret = of_property_read_u32_index(pdev->dev.of_node,
				signal_table_name, i * tuple_size + 3, &pre);
		if (ret) {
			DP_ERROR("failed to parse pre, index %d, ret %d\n", i * tuple_size + 3, ret);
			return;
		}

		ret = of_property_read_u32_index(pdev->dev.of_node,
				signal_table_name, i * tuple_size + 4, &main);
		if (ret) {
			DP_ERROR("failed to parse main, index %d, ret %d\n", i * tuple_size + 4, ret);
			return;
		}

		ret = of_property_read_u32_index(pdev->dev.of_node,
				signal_table_name, i * tuple_size + 5, &post);
		if (ret) {
			DP_ERROR("failed to parse post, index %d, ret %d\n", i * tuple_size + 5, ret);
			return;
		}

		dp_link_set_default_signal_table(link_rate, swing_level, preemp_level, pre, main, post);
	}
}

static void dp_parser_phy_param_parse(struct platform_device *pdev)
{
	u32 init_link_rate, init_swing_level, init_preemp_level;
	int ret = 0;

	ret = of_property_read_u32(pdev->dev.of_node, "max-link-rate", &init_link_rate);
	if (ret == 0)
		dp_link_set_default_param("init_link_rate", init_link_rate);
	else
		DP_DEBUG("unspecified max-link-rate\n");

	ret = of_property_read_u32(pdev->dev.of_node, "init-swing-level", &init_swing_level);
	if (ret == 0)
		dp_link_set_default_param("init_swing_level", init_swing_level);
	else
		DP_DEBUG("unspecified init-swing-level\n");

	ret = of_property_read_u32(pdev->dev.of_node, "init-preemp-level", &init_preemp_level);
	if (ret == 0)
		dp_link_set_default_param("init_preemp_level", init_preemp_level);
	else
		DP_DEBUG("unspecified init-preemp-level\n");

	dp_parser_signal_table_parse(pdev);
}

static void dp_parser_dsc_support_parser(struct platform_device *pdev, struct dp_parser *parser)
{
	const char *name = "stream-dsc-support";
	u32 element_count;
	int ret, i;

	if (parser->max_stream_count == 1) {
		ret = of_property_read_u32(pdev->dev.of_node,
				name, &parser->stream_dsc_support[0]);
		if (ret) {
			DP_ERROR("failed to parse stream_dsc_support[0], set to default 0\n");
			parser->stream_dsc_support[0] = 0;
		}

		return;
	}

	element_count = of_property_count_u32_elems(pdev->dev.of_node, name);
	if (element_count != parser->max_stream_count) {
		DP_INFO("format of stream-dsc-support is wrong, set to default 0\n");
		memset(parser->stream_dsc_support, 0, sizeof(parser->stream_dsc_support));
		return;
	}

	for (i = 0; i < parser->max_stream_count; i++) {
		ret = of_property_read_u32_index(pdev->dev.of_node,
				name, i, &parser->stream_dsc_support[i]);
		if (ret) {
			DP_ERROR("failed to parse stream_dsc_support, index %d, ret %d\n",
					i, ret);

			memset(parser->stream_dsc_support, 0, sizeof(parser->stream_dsc_support));
			return;
		}
	}
}

static void dp_parser_dump(struct dp_parser *parser)
{
	int i;

	DP_DEBUG("index:%d\n", parser->index);
	DP_DEBUG("dptx_irq:%d\n", parser->dptx_irq);
	DP_DEBUG("tmg_hw_len:%d\n", parser->tmg_hw_len);
	DP_DEBUG("obuf_exist:%d\n", parser->obuf_exist);
	DP_DEBUG("mst_capable:%d\n", parser->mst_capable);
	DP_DEBUG("max_stream_count:%d\n", parser->max_stream_count);
	DP_DEBUG("stream_dsc_support:0x%*ph\n",
			parser->max_stream_count, parser->stream_dsc_support);

	/* hardware module address */
	DPU_DEBUG("ctrl_hw addr:0x%08x, size:0x%x",
			parser->ctrl_hw.base_addr, parser->ctrl_hw.blk_len);
	DPU_DEBUG("sctrl_hw addr:0x%08x, size:0x%x",
			parser->sctrl_hw.base_addr, parser->sctrl_hw.blk_len);
	for (i = 0; i < parser->max_stream_count; i++)
		DPU_DEBUG("tmg_hw[%d] addr:0x%08x, size:0x%x", i,
				parser->tmg_hw[i].base_addr, parser->tmg_hw[i].blk_len);
	DPU_DEBUG("msgbus_hw addr:0x%08x, size:0x%x",
			parser->msgbus_hw.base_addr, parser->msgbus_hw.blk_len);
	DPU_DEBUG("hss1_hw addr:0x%08x, size:0x%x",
			parser->hss1_hw.base_addr, parser->hss1_hw.blk_len);
	if (parser->obuf_exist)
		DPU_DEBUG("obuf_hw addr:0x%08x, size:0x%x",
				parser->obuf_hw.base_addr, parser->obuf_hw.blk_len);
}

int dp_parser_init(struct platform_device *pdev, struct dp_parser **parser)
{
	static u8 default_index;
	struct dp_parser *dp_parser;
	int ret;

	dp_parser = kzalloc(sizeof(*dp_parser), GFP_KERNEL);
	if (!dp_parser)
		return -ENOMEM;

	ret = of_property_read_u32(pdev->dev.of_node, "cell-index",
			&dp_parser->index);
	if (ret)
		dp_parser->index = default_index++;

	if (dp_parser->index >= DP_MAX_STREAM_COUNT) {
		DP_ERROR("wrong dp index %d\n", dp_parser->index);
		return -EINVAL;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "tmg-cap-len",
			&dp_parser->tmg_hw_len);
	if (ret) {
		DP_ERROR("failed get tmg-cap-len\n");
		return ret;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "obuf-exist",
			&dp_parser->obuf_exist);
	if (ret) {
		DP_ERROR("failed get tmg-cap-len\n");
		return ret;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "max-stream-count",
			&dp_parser->max_stream_count);
	if (ret) {
		DP_INFO("adopt default max_stream_count 1\n");
		dp_parser->max_stream_count = 1;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "mst-capable",
			&dp_parser->mst_capable);
	if (ret) {
		DP_INFO("adopt default mst_capable 0\n");
		dp_parser->mst_capable = 0;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "hdcp-support",
			&dp_parser->hdcp_support);
	if (ret) {
		DP_INFO("adopt default hdcp_support 0\n");
		dp_parser->hdcp_support = 0;
	}

	ret = of_irq_get_byname(pdev->dev.of_node, "dptx_irq");
	if (ret <= 0) {
		DP_ERROR("failed to get dptx irq, ret %d\n", ret);
		return ret;
	}

	dp_parser->dptx_irq = ret;

	ret = dp_parser_blk_info_parse(pdev, dp_parser);
	if (ret < 0) {
		DP_ERROR("failed to parse dp blk info, ret %d\n", ret);
		return ret;
	}

	dp_parser_dsc_support_parser(pdev, dp_parser);

	dp_parser_phy_param_parse(pdev);

	dp_parser_dump(dp_parser);

	*parser = dp_parser;

	return 0;
}

void dp_parser_deinit(struct dp_parser *parser)
{
	dp_parser_blk_info_release(parser);
	kfree(parser);
}
