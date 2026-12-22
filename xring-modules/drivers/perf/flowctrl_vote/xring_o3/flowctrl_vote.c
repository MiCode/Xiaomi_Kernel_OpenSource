// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#include <linux/io.h>
#include <linux/of.h>
#include <ddr_spec_define.h>
#include <soc/xring/ddr_info.h>
#include "../flowctrl_vote_internal.h"
#include <dt-bindings/xring/platform-specific/flowctrl_header.h>

#undef pr_fmt
#define pr_fmt(fmt) "[flowctrl_vote]:%s:%d " fmt, __func__, __LINE__

#define UHA_REG_SIZE                            0x4000
#define LP5_VOTE_UHA_ECFM_FC_MODE_CFG_OFFSET    0x085C

enum uha_base_id {
	UHA0_BASE_ID = 0,
	UHA1_BASE_ID,
	UHA2_BASE_ID,
	UHA3_BASE_ID,
	UHA_BASE_NUM
};

struct uha_reg_info {
	u32 pa;
	void __iomem *va;
};

static struct uha_reg_info g_uha_regs[UHA_BASE_NUM];
static bool g_is_ddr5;

static int xring_get_ddr_type(void)
{
	struct ddr_info info;
	int ret;

	ret = get_ddr_info(&info);
	if (ret) {
		pr_err("get_ddr_info failed, ret=%d\n", ret);
		return -EINVAL;
	}

	return info.dram_type;
}

static int xring_flowctrl_vote_get_dts_info(struct device_node *np)
{
	int ret = 0;
	int i;
	u32 uha_base[UHA_BASE_NUM];

	for (i = 0; i < UHA_BASE_NUM; i++) {
		ret = of_property_read_u32_index(np, "uha_base", i, &uha_base[i]);
		if (ret) {
			pr_err("failed to read uha_base[%d] from dts, ret=%d\n", i, ret);
			return ret;
		}
		g_uha_regs[i].pa = uha_base[i];
	}

	return 0;
}

static int xring_flowctrl_vote_ioremap(void)
{
	int i, j;

	for (i = 0; i < UHA_BASE_NUM; i++) {
		g_uha_regs[i].va = ioremap(g_uha_regs[i].pa, UHA_REG_SIZE);
		if (!g_uha_regs[i].va) {
			pr_err("failed to ioremap uha[%d]\n", i);
			for (j = i - 1; j >= 0; j--)
				iounmap(g_uha_regs[j].va);
			return -ENOMEM;
		}
		pr_info("uha[%d] mapped\n", i);
	}

	return 0;
}

static void xring_flowctrl_vote_iounmap(void)
{
	int i;

	for (i = 0; i < UHA_BASE_NUM; i++) {
		if (g_uha_regs[i].va) {
			iounmap(g_uha_regs[i].va);
			g_uha_regs[i].va = NULL;
		}
	}
}

int xring_flowctrl_vote_platform_init(struct platform_device *pdev)
{
	struct device_node *np = pdev->dev.of_node;
	int ret;

	ret = xring_flowctrl_vote_get_dts_info(np);
	if (ret) {
		pr_err("failed to get dts info\n");
		return ret;
	}

	ret = xring_flowctrl_vote_ioremap();
	if (ret) {
		pr_err("failed to ioremap\n");
		return ret;
	}

	ret = xring_get_ddr_type();
	if (ret < 0) {
		pr_err("failed to get ddr type\n");
		return ret;
	}
	g_is_ddr5 = (ret == LPDDR5X);

	pr_info("O3 platform init done\n");

	return 0;
}

void xring_flowctrl_vote_platform_exit(void)
{
	pr_info("O3 platform exit\n");
	xring_flowctrl_vote_iounmap();
}

int xring_flowctrl_vote_process(unsigned int vote_id)
{
	int i;

	if (!g_is_ddr5)
		return 0;

	for (i = UHA0_BASE_ID; i < UHA_BASE_NUM; i++) {
		if (!g_uha_regs[i].va) {
			pr_err("uha[%d] not mapped\n", i);
			return -ENOMEM;
		}

		if (vote_id == VOTE_DEFAULT) {
			writel(UHA_ECFM_FC_MODE_CFG_VAL, g_uha_regs[i].va + LP5_VOTE_UHA_ECFM_FC_MODE_CFG_OFFSET);
		} else if (vote_id == VOTE_BENCHMARK) {
			writel(BENCHMARK_UHA_ECFM_FC_MODE_CFG_VAL, g_uha_regs[i].va + LP5_VOTE_UHA_ECFM_FC_MODE_CFG_OFFSET);
		} else {
			pr_err("invalid vote_id=%d\n", vote_id);
			return -EINVAL;
		}
	}

	pr_debug("LPDDR5X: applied %s config\n",
		vote_id == VOTE_DEFAULT ? "default" : "benchmark");

	return 0;
}
