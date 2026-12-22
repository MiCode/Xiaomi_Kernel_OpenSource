// SPDX-License-Identifier: GPL-2.0-or-later
//
// Copyright (c) 2025 Xring.

#define pr_fmt(fmt)     "XR_REGULATOR-POWERFLOW: " fmt

#include <linux/types.h>
#include <linux/io.h>
#include <linux/printk.h>
#include <linux/delay.h>
#include <dt-bindings/xring/platform-specific/ip_regulator/power_flow.h>
#include <dt-bindings/xring/platform-specific/soc_addr_base.h>
#include <dt-bindings/xring/platform-specific/hss2_sctrl.h>
#include <dt-bindings/xring/platform-specific/pcie_eth_sys_sctrl.h>
#include <dt-bindings/xring/platform-specific/pcie_phy.h>

#define REG_MAP_SIZE 0x2000
#define PCTRL_REG_MAP_SIZE 0x4000
#define PCIE_ETH_SCTRL_REG_MAP_SIZE 0x10000

struct regmap_info {
	const char *name;
	u32 pa;
	size_t size;
	void __iomem *va;
};

#define SCTRL_PERF_GATE_BYPASS (F3_ACPU_ADDRESS_MAP_HSS2_SCTRL_BASE + HSS2_SCTRL_PERF_GATE_BYPASS)
#define SCTRL_PERF_GATE_BYPASS_SIZE 0x4

static struct regmap_info s_regmap_tbl[] = {
	{"ISP_CRG",    F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE,        REG_MAP_SIZE, NULL},
	{"M2_LPCTRL",  F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE,      REG_MAP_SIZE, NULL},
	{"M2_SUBCHIP", F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE, REG_MAP_SIZE, NULL},
	{"MEDIA1_CRG", F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE, REG_MAP_SIZE, NULL},
	{"MEDIA1_CTRL", F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE,   REG_MAP_SIZE, NULL},
	{"M2_SUBSYS",  F3_ACPU_ADDRESS_MAP_M2_SUBSYS_CRG_BASE,  REG_MAP_SIZE, NULL},
	{"HSS1_CRG",   F3_ACPU_ADDRESS_MAP_HSS1_CRG_BASE,       REG_MAP_SIZE, NULL},
	{"PERI_CRG",   F3_ACPU_ADDRESS_MAP_PERI_CRG_BASE,       REG_MAP_SIZE, NULL},
	{"PERI_PCTRL", F3_ACPU_ADDRESS_MAP_PERI_PCTRL_BASE,     PCTRL_REG_MAP_SIZE, NULL},
	{"HSS2_CRG",   F3_ACPU_ADDRESS_MAP_HSS2_CRG_BASE,       REG_MAP_SIZE, NULL},
	{"HSS2_SUB_CRG", F3_ACPU_ADDRESS_MAP_HSS2_SUB_CRG_BASE, REG_MAP_SIZE, NULL},
	{"LPIS_ACTRL", F3_ACPU_ADDRESS_MAP_LPIS_ACTRL_BASE,     REG_MAP_SIZE, NULL},
	{"SCTRL_PERF_GATE", SCTRL_PERF_GATE_BYPASS, SCTRL_PERF_GATE_BYPASS_SIZE, NULL},
	{"PCIE_ETH_SCTRL", F3_ACPU_ADDRESS_MAP_PCIE_ETH_SYS_SCTRL_BASE, PCIE_ETH_SCTRL_REG_MAP_SIZE, NULL},
	{"PHY01_EXT",      F3_ACPU_ADDRESS_MAP_PHY01_EXT_BASE,           REG_MAP_SIZE, NULL},
	{"PHY23_EXT",      F3_ACPU_ADDRESS_MAP_PHY23_EXT_BASE,           REG_MAP_SIZE, NULL},
	{"PHY45_EXT",      F3_ACPU_ADDRESS_MAP_PHY45_EXT_BASE,           REG_MAP_SIZE, NULL},
};

void power_flow_deinit(void)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(s_regmap_tbl); i++) {
		if (s_regmap_tbl[i].va) {
			iounmap(s_regmap_tbl[i].va);
			s_regmap_tbl[i].va = NULL;
		}
	}
}

int power_flow_init(void)
{
	int i;
	void __iomem *va;

	for (i = 0; i < ARRAY_SIZE(s_regmap_tbl); i++) {
		va = ioremap(s_regmap_tbl[i].pa, s_regmap_tbl[i].size);
		if (!va) {
			pr_err("fail to map %s\n", s_regmap_tbl[i].name);
			power_flow_deinit();
			return -ENOMEM;
		}
		s_regmap_tbl[i].va = va;
		pr_debug("%s vaddr=0x%llx\n", s_regmap_tbl[i].name, (u64)s_regmap_tbl[i].va);
	}

	return 0;
}

static void __iomem *reg_pa_to_va(u32 pa)
{
	int i;
	void __iomem *va = NULL;

	for (i = 0; i < ARRAY_SIZE(s_regmap_tbl); i++) {
		if (pa >= s_regmap_tbl[i].pa && (pa < s_regmap_tbl[i].pa + s_regmap_tbl[i].size)) {
			va = s_regmap_tbl[i].va + (pa - s_regmap_tbl[i].pa);
			return va;
		}
	}

	return NULL;
}

u32 read_reg(u32 addr, char *info)
{
	void __iomem *va = NULL;

	va = reg_pa_to_va(addr);
	if (!va) {
		pr_err("fail to read addr 0x%x\n", addr);
		return 0;
	}

	pr_debug("%s 0x%x, va=0x%llx\n", __func__, addr, (u64)va);
	return readl(va);
}

void write_reg(u32 addr, u32 value, char *info)
{
	void __iomem *va = NULL;

	va = reg_pa_to_va(addr);
	if (!va) {
		pr_err("fail to write addr 0x%x\n", addr);
		return;
	}

	pr_debug("%s 0x%x, value=0x%x, va=0x%llx\n", __func__, addr, value, (u64)va);
	writel(value, va);
}

void write_after_read_reg(u32 addr, u32 value, u32 mask, char *info)
{
	void __iomem *va = NULL;
	u32 val_rd, val_wr;

	va = reg_pa_to_va(addr);
	if (!va) {
		pr_err("fail to write_after_read addr 0x0x%x\n", addr);
		return;
	}

	val_rd = readl(va);
	val_wr = val_rd & (~mask);
	val_wr |= (value & mask);
	writel(val_wr, va);

	pr_debug("%s 0x%x, value=0x%x, mask=0x%x, va=%llx, val_rd=0x%x, val_wr=0x%x\n",
			__func__, addr, value, mask, (u64)va, val_rd, val_wr);
}

void polling_reg(u32 addr, u32 value, u32 mask, u32 cycle_us, u32 timeout_us, char *info)
{
	void __iomem *va = NULL;
	uint32_t i = 0;
	uint32_t data = 0;

	va = reg_pa_to_va(addr);
	if (!va) {
		pr_err("fail to polling addr 0x0x%x\n", addr);
		return;
	}

	if (cycle_us == 0) {
		pr_err("%s 0x%x, cycle_us error!\n", __func__, addr);
		return;
	}

	pr_debug("%s 0x%x, value=0x%x, mask=0x%x\n", __func__, addr, value, mask);

	for (i = 0; i < timeout_us / cycle_us; i++) {
		data = readl(va);
		if ((data & mask) == value)
			return;
		udelay(cycle_us);
	}

	pr_err("%s 0x%x time out! reg_val=0x%x\n", __func__, addr, data);
}
