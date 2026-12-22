// SPDX-License-Identifier: GPL-2.0-or-later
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

#include <linux/err.h>
#include <linux/module.h>
#include <linux/arm-smccc.h>
#include <linux/io.h>
#include <linux/delay.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include "xrp_hw.h"
#include "xrp_kernel_defs.h"

#define XRP_BOOT_FROM_ATF                     1
#ifndef XRP_BOOT_FROM_ATF
#define NPU_SYSCTRL_FUN_NS_BASE               0xD6B38000
#define NPU_CRG_BASE                          0xD6B00000
#define NPU_WDT1                              0xD6D0C000
#define VDSP_IDMA_STE_BASE                    0xD6B70000
#define VDSP_SID_S_BASE                       0xD6B54000
#define VDSP_SSID_S_BASE                      0xD6B58000
#define VDSP_SID_NS_BASE                      0xD6B78000
#define VDSP_SSID_NS_BASE                     0xD6B7C000
#define VDSP_REG_CONFIG_LEN                   0x4000
#define VDSP_ID_SID_OFFSET                    0x0004
#define VDSP_IDMA_SID_OFFSET                  0x0008
#define VDSP_ID_SSID_OFFSET                   0x0004
#define VDSP_IDMA_SSID_OFFSET                 0x0008
#define VDSP_SMMU_SID_VALUE                   0xd
#define VDSP_SMMU_SSID_VALUE                  0x13
#define VDSP_STASH_ENGINE_CFG0                0x20FE7F02
#define VDSP_STASH_ENGINE_CFG1                0x00022220
#define HPC_VDSP_WAIT_IDLE_TIMEOUT            100000
#define HPC_VDSP_WAIT_IDLE_DELAY_US           1

static uint32_t xrp_read_reg(void *base, u32 reg)
{
	return readl(base + reg);
}

static void xrp_write_reg(void *base, u32 reg, u32 val)
{
	xrp_print(LOG_LEVEL_INFO, "write reg = 0x%x, val = 0x%x\n", reg, val);

	writel(val, base + reg);
}

static void xrp_write_mask_reg(void *base, u32 reg, u32 val, u32 mask)
{
	u32 rdata;

	rdata = xrp_read_reg(base, reg);
	xrp_print(LOG_LEVEL_INFO, "write mask reg = 0x%x, val = 0x%x rdata = 0x%x mask = 0x%x\n",
				reg, val, rdata, mask);
	writel((rdata & (~mask)) | (val & mask), (base + reg));
}

static int polling(uint32_t base, uint32_t reg, uint32_t value, uint32_t mask)
{
	uint32_t i;
	uint32_t data;
	void __iomem *va;

	va = ioremap(base, VDSP_REG_CONFIG_LEN);
	if (va == NULL) {
		xrp_print(LOG_LEVEL_ERROR, "va mem map failed\n");
		return -1;
	}

	for (i = 0; i < HPC_VDSP_WAIT_IDLE_TIMEOUT; i++) {
		data = xrp_read_reg(va, reg);
		if ((data & mask) == value) {
			xrp_print(LOG_LEVEL_INFO, "check 0x%x success:0x%x 0x%x\n", base + reg, data, value);
			iounmap(va);
			return 0;
		}
		udelay(HPC_VDSP_WAIT_IDLE_DELAY_US);
	}

	xrp_print(LOG_LEVEL_INFO, "check 0x%x failed:0x%x 0x%x\n", base + reg, data, value);
	iounmap(va);

	return -1;
}

static int hpc_wait_vdsp_idle(void)
{
	int ret = 0;

	ret |= polling(0xD6B30000, 0x0014, (0x1 << 0), 0x00000001);

	ret |= polling(0xD6B00000, 0x3350, (0x1 << 12), 0x00001000);

	ret |= polling(0xD6B30000, + 0x0020, (0x1 << 5) | (0x1 << 6), 0x20 | 0x40);

	ret |= polling(0xD6B30000, + 0x0028, (0x1 << 4) | (0x1 << 2), 0x10 | 0x4);

	ret |= polling(0xD7F00000, 0x2004,
					((0x1 << 0) | (0x1 << 13) | (0x1 << 14) | (0x1 << 15) | (0x1 << 16)),
					((0x1 << 0) | (0x1 << 13) | (0x1 << 14) | (0x1 << 15) | (0x1 << 16)));

	return ret;
}

static int vdsp_stash_engine_enable(void)
{
	void __iomem *ste_va;

	ste_va = ioremap(VDSP_IDMA_STE_BASE, VDSP_REG_CONFIG_LEN);
	if (ste_va == NULL) {
		xrp_print(LOG_LEVEL_ERROR, "ste_va mem map failed\n");
		return -1;
	}

	writel(VDSP_STASH_ENGINE_CFG0, ste_va + 0x04);
	writel(VDSP_STASH_ENGINE_CFG1, ste_va + 0x08);

	xrp_print(LOG_LEVEL_INFO, "IDMA STE cfg0 = 0x%x\n", readl(ste_va + 0x04));
	xrp_print(LOG_LEVEL_INFO, "IDMA STE cfg1 = 0x%x\n", readl(ste_va + 0x08));

	iounmap(ste_va);

	return 0;
}

static int vdsp_axi_mux_set(void)
{
	uint32_t cfg;
	void __iomem *sysctrl_ns;

	sysctrl_ns = ioremap(NPU_SYSCTRL_FUN_NS_BASE, VDSP_REG_CONFIG_LEN);
	if (sysctrl_ns == NULL) {
		xrp_print(LOG_LEVEL_ERROR, "sysctrl_ns mem map failed\n");
		return -1;
	}

	cfg = readl(sysctrl_ns + 0x30);
	cfg &= ~(0x1 << 0);
	writel(cfg, sysctrl_ns + 0x30);

	xrp_print(LOG_LEVEL_INFO, "AXI MUX cfg: 0x%x = 0x%x\n", NPU_SYSCTRL_FUN_NS_BASE + 0x30,
				readl(sysctrl_ns + 0x30));

	iounmap(sysctrl_ns);

	return 0;
}

static int vdsp_sid_ssid_set(bool ns, uint8_t sid, uint8_t ssid)
{
	uint32_t val;
	void __iomem *sid_va;
	void __iomem *ssid_va;

	if (ns) {
		sid_va = ioremap(VDSP_SID_NS_BASE, VDSP_REG_CONFIG_LEN);
		ssid_va = ioremap(VDSP_SSID_NS_BASE, VDSP_REG_CONFIG_LEN);
	} else {
		sid_va = ioremap(VDSP_SID_S_BASE, VDSP_REG_CONFIG_LEN);
		ssid_va = ioremap(VDSP_SSID_S_BASE, VDSP_REG_CONFIG_LEN);
	}
	if (sid_va == NULL || ssid_va == NULL) {
		xrp_print(LOG_LEVEL_ERROR, "sid_va|ssid_va mem map failed\n");
		return -1;
	}

	val = sid | (sid << 8);
	writel(val, sid_va + VDSP_ID_SID_OFFSET);
	writel(val, sid_va + VDSP_IDMA_SID_OFFSET);
	xrp_print(LOG_LEVEL_INFO, "ID sid_va read 0x%x\n", readl(sid_va + VDSP_ID_SID_OFFSET));
	xrp_print(LOG_LEVEL_INFO, "IDMA sid_va read 0x%x\n", readl(sid_va + VDSP_IDMA_SID_OFFSET));

	val = ((ssid << 1) | 0x1) | (((ssid << 1) | 0x1) << 9);
	writel(val, ssid_va + VDSP_ID_SSID_OFFSET);
	writel(val, ssid_va + VDSP_IDMA_SSID_OFFSET);
	xrp_print(LOG_LEVEL_INFO, "ID ssid_va read 0x%x\n", readl(ssid_va + VDSP_ID_SSID_OFFSET));
	xrp_print(LOG_LEVEL_INFO, "IDMA ssid_va read 0x%x\n", readl(ssid_va + VDSP_IDMA_SSID_OFFSET));

	iounmap(sid_va);
	iounmap(ssid_va);

	return 0;
}
#endif

int hpc_smc_xrp0_pwon(void)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_XRP_PWON, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("hpc xrp0 power on failed: %ld\n", res.a0);

	return res.a0;
}

int hpc_smc_xrp0_halt(void)
{
#ifdef XRP_BOOT_FROM_ATF
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_XRP_HALT, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("hpc xrp0 halt failed: %ld\n", res.a0);

	return res.a0;
#else
	void __iomem *base_va = NULL;

	base_va = ioremap(NPU_SYSCTRL_FUN_NS_BASE, 0x4000);
	if (base_va == NULL) {
		xrp_print(LOG_LEVEL_ERROR, "base_va mem map failed\n");
		return -1;
	}

	xrp_write_mask_reg(base_va, 0x4, (1 << 1), 0x2);
	xrp_write_reg(base_va, 0x8, 0x50000000);

	iounmap(base_va);

	return 0;
#endif
}

int hpc_smc_xrp0_release(void)
{
#ifdef XRP_BOOT_FROM_ATF
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_XRP_RELEASE, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("hpc xrp0 release failed: %ld\n", res.a0);

	return res.a0;
#else
	void __iomem *base_va = NULL;

	base_va = ioremap(NPU_SYSCTRL_FUN_NS_BASE, 0x4000);
	if (base_va == NULL) {
		xrp_print(LOG_LEVEL_ERROR, "base_va mem map failed\n");
		return -1;
	}

	xrp_write_mask_reg(base_va, 0x4, (0 << 1), 0x2);

	iounmap(base_va);

	return 0;
#endif
}

int hpc_smc_xrp0_pwoff(void)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_XRP_PWOFF, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("hpc xrp0 power off failed: %ld\n", res.a0);

	return res.a0;
}

int hpc_smc_xrp0_disreset(void)
{
#ifdef XRP_BOOT_FROM_ATF
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_XRP_DISRESET, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("hpc xrp0 direset failed: %ld\n", res.a0);

	return res.a0;
#else
	int stat;
	void __iomem *base_va = NULL;

	base_va = ioremap(NPU_CRG_BASE, 0x4000);
	if (base_va == NULL) {
		xrp_print(LOG_LEVEL_ERROR, "base_va mem map failed\n");
		return -1;
	}

	stat = vdsp_sid_ssid_set(true, VDSP_SMMU_SID_VALUE, VDSP_SMMU_SSID_VALUE);
	if (stat != 0) {
		xrp_print(LOG_LEVEL_ERROR, "Failed to nsec set sid ssid\n");
		return stat;
	}
	stat = vdsp_sid_ssid_set(false, VDSP_SMMU_SID_VALUE, VDSP_SMMU_SSID_VALUE);
	if (stat != 0) {
		xrp_print(LOG_LEVEL_ERROR, "Failed to sec set sid ssid\n");
		return stat;
	}
	stat = vdsp_stash_engine_enable();
	if (stat != 0) {
		xrp_print(LOG_LEVEL_ERROR, "Failed to enable stash engine\n");
		return stat;
	}
	stat = vdsp_axi_mux_set();
	if (stat != 0) {
		xrp_print(LOG_LEVEL_ERROR, "Failed to set idma axi mux\n");
		return stat;
	}

	xrp_write_mask_reg(base_va, 0x3080, 0x260000, 0x260000);

	iounmap(base_va);

	return 0;
#endif
}

int hpc_smc_xrp0_reset(void)
{
#ifdef XRP_BOOT_FROM_ATF
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_HPC_XRP_RESET, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("hpc xrp0 reset failed: %ld\n", res.a0);

	return res.a0;
#else
	void __iomem *base_wdt1 = NULL;

	base_wdt1 = ioremap(NPU_WDT1, 0x4000);
	if (base_wdt1 == NULL) {
		xrp_print(LOG_LEVEL_ERROR, "base_va mem map failed\n");
		return -1;
	}

	xrp_read_reg(base_wdt1, 0x14);
	xrp_write_reg(base_wdt1, 0xC, 0x76);

	if (hpc_wait_vdsp_idle() != 0) {
		xrp_print(LOG_LEVEL_ERROR, "hpc_wait_vdsp_idle failed\n");
		return -1;
	}

	hpc_smc_xrp0_halt();

	iounmap(base_wdt1);

	return 0;
#endif
}

MODULE_AUTHOR("High Performance Computing Group");
MODULE_DESCRIPTION("XRP ATF Driver");
MODULE_LICENSE("GPL v2");
