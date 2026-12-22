// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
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

#include <linux/errno.h>
#include <linux/module.h>
#include "hpc_partid.h"

struct reg_info {
	struct list_head list;
	void __iomem *reg;
	uint32_t orig_value;
};

struct npu_registers {
	void __iomem *sysctrl_ns_base;
	void __iomem *smmu_base;
	struct list_head reg_hist_list;
};

struct type_mapping {
	int partid_type;
	int pbha_sw_en_type;
	int va_sel_type;
};

static struct type_mapping g_type_map[] = {
	{PARTID_TYPE_BELL_DDR, INVALID_SEL_TYPE, BELL_VA_BYPASS_SEL},
	{PARTID_TYPE_BELL_SLC, INVALID_SEL_TYPE, BELL_VA_BYPASS_SEL},
	{PARTID_TYPE_M85_DDR, M85_PBHA_SW_EN_SEL, M85_VA_BYPASS_SEL},
	{PARTID_TYPE_M85_SLC, M85_PBHA_SW_EN_SEL, M85_VA_BYPASS_SEL},
	{PARTID_TYPE_CP_DDR, CP_PBHA_SW_EN_SEL, CP_VA_BYPASS_SEL},
	{PARTID_TYPE_CP_SLC, CP_PBHA_SW_EN_SEL, CP_VA_BYPASS_SEL},
	{PARTID_TYPE_VDSP_SLC, VDSP_PBHA_SW_EN_SEL, INVALID_SEL_TYPE},
};

static struct npu_registers *regs;

static int reg_write_rollback(void __iomem *base, u32 offset, u32 value)
{
	struct reg_info *rh;
	void __iomem *reg_addr = (void __iomem *)(base + offset);

	rh = kmalloc(sizeof(*rh), GFP_KERNEL);
	if (!rh)
		return -ENOMEM;

	rh->reg = reg_addr;
	rh->orig_value = ioread32(reg_addr);
	list_add(&rh->list, &regs->reg_hist_list);

	iowrite32(value, reg_addr);
	return 0;
}

static void rollback_all_registers(void)
{
	struct reg_info *rh, *tmp;

	list_for_each_entry_safe_reverse(rh, tmp, &regs->reg_hist_list, list) {
		iowrite32(rh->orig_value, rh->reg);
		list_del(&rh->list);
		kfree(rh);
	}
}

static int configure_partid_registers(void)
{
	void __iomem *base = regs->sysctrl_ns_base;
	int ret;

	ret = reg_write_rollback(base, 0x0044, 0x00888888);
	ret |= reg_write_rollback(base, 0x0048, 0x00888888);
	ret |= reg_write_rollback(base, 0x004c, 0x0);
	ret |= reg_write_rollback(base, 0x0034, 0x0000);
	if (ret) {
		hpcerr("reg_write_rollback failed, ret = %d!\n", ret);
		return ret;
	}
	return 0;
}

static int configure_tbu_registers(int tbu_count)
{
	for (int i = 0; i < tbu_count; i++) {
		u32 pd_offset = 0x100C + (0x1C * i);
		u32 cg_offset = pd_offset - 0x8;

		if (reg_write_rollback(regs->smmu_base, pd_offset, 1) ||
			reg_write_rollback(regs->smmu_base, cg_offset, 0x30064)) {
			hpcerr("configure tbu registers[%d] failed\n", i);
			return -ENOMEM;
		}
	}
	return 0;
}

static int configure_bell_tbu_registers(int tbu_count)
{
	for (int i = 0; i < tbu_count; i++) {
		u32 cg_offset = 0x1208 + (0x18 * i);
		u32 pd_offset = cg_offset - 0x8;

		if (reg_write_rollback(regs->smmu_base, pd_offset, 1) ||
			reg_write_rollback(regs->smmu_base, cg_offset, 0x03)) {
			hpcerr("configure bell tbu registers [%d] failed\n", i);
			return -ENOMEM;
		}
	}
	return 0;
}

static int configure_tcu_power_on(void)
{
	if (reg_write_rollback(regs->smmu_base, 0x0000, 0x30064)) {
		hpcerr("configure 0x0000 failed\n");
		return -ENOMEM;
	}

	if (reg_write_rollback(regs->smmu_base, 0x0008, 1)) {
		hpcerr("configure 0x0008 failed\n");
		return -ENOMEM;
	}

	if (reg_write_rollback(regs->smmu_base, 0x0080, 0x30064)) {
		hpcerr("configure 0x0080 failed\n");
		return -ENOMEM;
	}

	if (reg_write_rollback(regs->smmu_base, 0x0088, 1)) {
		hpcerr("configure 0x0088 failed\n");
		return -ENOMEM;
	}
	return 0;
}

static int configure_smmu_tbu_bypass(void)
{
	const u32 bypass_offsets[] = {0x3000, 0x3008, 0x3010, 0x3018,
								  0x3020, 0x3028, 0x3030, 0x3038};

	for (int i = 0; i < ARRAY_SIZE(bypass_offsets); i++) {
		if (i < 4) {
			if (reg_write_rollback(regs->smmu_base, bypass_offsets[i], 0)) {
				hpcerr("reg write[%d] failed\n", i);
				return -ENOMEM;
			}
		} else {
			if (reg_write_rollback(regs->smmu_base, bypass_offsets[i], 1)) {
				hpcerr("reg write[%d] failed\n", i);
				return -ENOMEM;
			}
		}
	}

	if (reg_write_rollback(regs->sysctrl_ns_base, 0x0050, 1)) {
		hpcerr("configure sysctrl_ns_base+0x50 failed\n");
		return -ENOMEM;
	}
	return 0;
}

static inline int get_pbha_sw_en_type(int partid_type)
{
	for (int i = 0; i < ARRAY_SIZE(g_type_map); i++) {
		if (g_type_map[i].partid_type == partid_type)
			return g_type_map[i].pbha_sw_en_type;
	}
	return INVALID_SEL_TYPE;
}

static inline int get_va_sel_type(int partid_type)
{
	for (int i = 0; i < ARRAY_SIZE(g_type_map); i++) {
		if (g_type_map[i].partid_type == partid_type)
			return g_type_map[i].va_sel_type;
	}
	return INVALID_SEL_TYPE;
}

int npu_slc_config_with_smmu(enum partid_type_w_r_e type)
{
	uint32_t bit_shift, mask, reg_val, sel_value;
	void __iomem *base = ioremap(0xD6B38000, 0x100);

	if (!base) {
		hpcerr("unable to map registers\n");
		return -ENOMEM;
	}

	if (type > PARTID_TYPE_VDSP_SLC) {
		hpcerr("partid type is invalid:%d\n", type);
		goto failed;
	}
	enum pbha_va_bypass_sel_type_e sel_type = get_pbha_sw_en_type(type);

	if (sel_type != INVALID_SEL_TYPE) {
		bit_shift = sel_type;
		mask = 0x1 << bit_shift;

		reg_val = ioread32(base + 0x004c);
		reg_val &= ~mask;

		sel_value = 0x0;

		reg_val |= (sel_value << bit_shift) & mask;
		iowrite32(reg_val, base + 0x004c);
	}
	sel_type = get_va_sel_type(type);
	if (sel_type != INVALID_SEL_TYPE) {
		bit_shift = sel_type;
		mask = 0x1 << bit_shift;

		reg_val = ioread32(base + 0x004c);
		reg_val &= ~mask;

		if (sel_type == M85_VA_BYPASS_SEL ||
			sel_type == CP_VA_BYPASS_SEL ||
			sel_type == BELL_VA_BYPASS_SEL) {
			sel_value = 0x1;
		} else {
			sel_value = 0x0;
		}

		reg_val |= (sel_value << bit_shift) & mask;
		iowrite32(reg_val, base + 0x004c);
	}

	if (type == PARTID_TYPE_BELL_DDR ||
		type == PARTID_TYPE_BELL_SLC) {
		bit_shift = 12;
		mask = 0xFFFF;

		reg_val = ioread32(base + 0x0034);
		reg_val &= ~mask;

		reg_val |= (0xF << bit_shift) & mask;
		iowrite32(reg_val, base + 0x0034);
	}
	iounmap(base);
	return 0;
failed:
	iounmap(base);
	return -1;
}
EXPORT_SYMBOL(npu_slc_config_with_smmu);

int npu_set_partid_value(enum partid_type_w_r_e type, uint8_t value)
{
	void __iomem *base = ioremap(0xD6B38000, 0x100);
	enum pbha_va_bypass_sel_type_e sel_type;
	int ret;
	uint8_t sel_value;

	if (!base) {
		hpcerr("unable to map registers\n");
		return -ENOMEM;
	}

	if (type > PARTID_TYPE_M85_SLC || value > 0x0F) {
		hpcerr("partid type is invalid:%d, or value is %d\n", type, value);
		ret = -1;
		goto failed;
	}

	uint32_t bit_shift = type * 4;
	uint32_t mask = 0x0F << bit_shift;

	uint32_t reg_val = ioread32(base + 0x0044);

	reg_val &= ~mask;
	reg_val |= (value << bit_shift) & mask;
	iowrite32(reg_val, base + 0x0044);

	reg_val = ioread32(base + 0x0048);
	reg_val &= ~mask;
	reg_val |= (value << bit_shift) & mask;
	iowrite32(reg_val, base + 0x0048);

	sel_type = get_pbha_sw_en_type(type);
	if (sel_type != INVALID_SEL_TYPE) {
		bit_shift = sel_type;
		mask = 0x1 << bit_shift;

		reg_val = ioread32(base + 0x004c);
		reg_val &= ~mask;
		if (sel_type == M85_PBHA_SW_EN_SEL ||
			sel_type == CP_PBHA_SW_EN_SEL) {
			sel_value = 0x1;
		} else {
			sel_value = 0x0;
		}
		reg_val |= (sel_value << bit_shift) & mask;
		iowrite32(reg_val, base + 0x004c);
	}
	sel_type = get_va_sel_type(type);
	if (sel_type != INVALID_SEL_TYPE) {
		bit_shift = sel_type;
		mask = 0x1 << bit_shift;

		reg_val = ioread32(base + 0x004c);
		reg_val &= ~mask;
		sel_value = 0x0;
		reg_val |= (sel_value << bit_shift) & mask;
		iowrite32(reg_val, base + 0x004c);
	}

	if (type == PARTID_TYPE_BELL_DDR ||
		type == PARTID_TYPE_BELL_SLC) {
		iowrite32(0x0000, base + 0x0034);
	}

	iounmap(base);
	return 0;

failed:
	iounmap(base);
	return ret;
}
EXPORT_SYMBOL(npu_set_partid_value);

int npu_set_partid_batch(uint32_t value)
{
	void __iomem *base = ioremap(0xD6B38000, 0x100);
	int ret;
	uint32_t bit_shift, mask, reg_val;

	if (!base) {
		hpcerr("unable to map registers\n");
		return -ENOMEM;
	}
	if (value > 0x0F) {
		hpcerr("value %d is oversize!\n", value);
		ret = -1;
		goto failed;
	}
	for (int i = 0; i < PARTID_TYPE_MAX; i++) {

		bit_shift = i * 4;
		mask = 0x0F << bit_shift;
		reg_val = ioread32(base + 0x0044);
		reg_val &= ~mask;
		reg_val |= (value << bit_shift) & mask;
		iowrite32(reg_val, base + 0x0044);
		reg_val = ioread32(base + 0x0048);
		reg_val &= ~mask;
		reg_val |= (value << bit_shift) & mask;
		iowrite32(reg_val, base + 0x0048);
	}

	iowrite32(0x14, base + 0x004c);

	iowrite32(0x0000, base + 0x0034);

	iounmap(base);
	return 0;

failed:
	iounmap(base);
	return ret;
}
EXPORT_SYMBOL(npu_set_partid_batch);

struct npu_registers *npu_slc_bypass_smmu_init(void)
{
	int ret;
	struct npu_registers *nr = kmalloc(sizeof(struct npu_registers), GFP_KERNEL);

	if (!nr)
		return NULL;

	INIT_LIST_HEAD(&nr->reg_hist_list);
	regs = nr;
	regs->smmu_base = ioremap(0xD6A00000, 0x4000);
	regs->sysctrl_ns_base = ioremap(0xD6B38000, 0x100);

	if (!regs->smmu_base || !regs->sysctrl_ns_base)
		goto free;

	ret = configure_partid_registers();
	ret |= configure_tcu_power_on();
	ret |= configure_bell_tbu_registers(4);
	ret |= configure_tbu_registers(8);
	ret |= configure_smmu_tbu_bypass();
	if (ret) {
		hpcerr("npu bypass smmu slc init failed, ret %d\n", ret);
		goto ioremap_fail;
	}
	return nr;

ioremap_fail:
	iounmap(regs->smmu_base);
	iounmap(regs->sysctrl_ns_base);
free:
	kfree(nr);
	regs = NULL;
	return NULL;
}
EXPORT_SYMBOL(npu_slc_bypass_smmu_init);

void npu_slc_bypass_smmu_cleanup(struct npu_registers *nr)
{

	rollback_all_registers();

	iounmap(regs->smmu_base);
	iounmap(regs->sysctrl_ns_base);
	INIT_LIST_HEAD(&regs->reg_hist_list);
	kfree(nr);
	regs = NULL;
}
EXPORT_SYMBOL(npu_slc_bypass_smmu_cleanup);

MODULE_LICENSE("GPL v2");
