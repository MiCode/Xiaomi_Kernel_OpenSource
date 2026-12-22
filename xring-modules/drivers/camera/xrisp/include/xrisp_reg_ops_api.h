/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_REG_OPS_API_H
#define XRISP_REG_OPS_API_H

#include <linux/io.h>
#include <linux/types.h>
#include <linux/delay.h>
#include <linux/iopoll.h>
#include <asm-generic/io.h>
#include <linux/arm-smccc.h>
#include <asm-generic/delay.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>

static __always_inline
int xrisp_reg_read_smc(uint32_t addr)
{
	struct arm_smccc_res res = {0xff};

	arm_smccc_smc(FID_BL31_ISP_READ_REG, addr, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0) {
		pr_info("arm_smccc_smc error %lu!", res.a0);
		return -ENODEV;
	}

	return res.a1;
}

static __always_inline
int xrisp_reg_write_smc(uint32_t val, uint32_t addr)
{
	struct arm_smccc_res res = {0xff};

	arm_smccc_smc(FID_BL31_ISP_WRITE_REG, addr, val, 0, 0, 0, 0, 0, &res);
	if (res.a0) {
		pr_info("arm_smccc_smc error %lu!", res.a0);
		return -ENODEV;
	}

	return 0;
}

struct reg_addr_map {
	uint32_t base;
	uint32_t size;
	void __iomem *va;
	bool is_atf_ctl;
	char name[32];
};

enum reg_op {
	REG_READ,
	REG_WRITE,
	REG_UPDATE_BITS,
	REG_POLL,
};

struct xrisp_reg_seq {
	struct reg_addr_map *reg_map;
	uint32_t offset;
	uint32_t val;
	uint32_t mask;
	uint32_t regval;
	uint32_t delay_us;
	uint32_t timeout_us;
	enum reg_op op;
	char name[32];
};

#define XRISP_REG_SEQ(_reg_map, _offset, _val, _mask, _regval, _delay_us, _timeout_us, _op, _name) {	\
									.reg_map = &(_reg_map),	\
									.offset = _offset,	\
									.val = _val,		\
									.mask = _mask,		\
									.regval = _regval,	\
									.delay_us = _delay_us,	\
									.timeout_us = _timeout_us,\
									.op = _op,		\
									.name = _name,		\
									}

#define REG_SEQ_READ(_reg_map, _offset, _delay_us, _name) \
		XRISP_REG_SEQ(_reg_map, _offset, 0, 0, 0, _delay_us, 0, REG_READ, _name)

#define REG_SEQ_WRITE(_reg_map, _offset, _val, _delay_us, _name) \
		XRISP_REG_SEQ(_reg_map, _offset, _val, 0, 0, _delay_us, 0, REG_WRITE, _name)

#define REG_SEQ_UPDATE_BITS(_reg_map, _offset, _val, _mask, _delay_us, _name) \
		XRISP_REG_SEQ(_reg_map, _offset, _val, _mask, 0, _delay_us, 0,     \
			 REG_UPDATE_BITS, _name)

#define REG_SEQ_POLL(_reg_map, _offset, _val, _mask, _delay_us, _timeout_us, _name) \
		XRISP_REG_SEQ(_reg_map, _offset, _val, _mask, 0, _delay_us, _timeout_us, \
			 REG_POLL, _name)

static __always_inline
int xrisp_reg_addr_ioremap(struct reg_addr_map *reg_map, uint32_t num)
{
	int i;

	for (i = 0; i < num; i++) {
		reg_map[i].va = ioremap(reg_map[i].base, reg_map[i].size);
		if (reg_map[i].va == NULL) {
			pr_err("reg %s ioreamp failed", reg_map[i].name);
			goto iomap_err;
		}
		// pr_debug("reg %s base 0x%x, size 0x%x, ioreamp success", reg_map[i].name, reg_map[i].base, reg_map[i].size);
	}

	return 0;
iomap_err:
	for (i = i - 1; i >= 0; i--) {
		if (reg_map[i].va != NULL)
			iounmap(reg_map[i].va);
		reg_map[i].va = NULL;
	}
	return -ENOMEM;
}

static __always_inline
void xrisp_reg_addr_iounmap(struct reg_addr_map *reg_map, uint32_t num)
{
	int i;

	for (i = 0; i < num; i++) {

		if (reg_map[i].va != NULL)
			iounmap(reg_map[i].va);

		reg_map[i].va = NULL;
	}

	pr_info("all reg iounmap success");
}

static __always_inline
void write_reg(struct reg_addr_map *reg_map, uint32_t offset, uint32_t value, const char *name)
{
	writel(value, reg_map->va + offset);
	// pr_debug("%s: 0x%x write 0x%x %s", reg_map->name, reg_map->base + offset, value, name);
}

static __always_inline
uint32_t read_reg(struct reg_addr_map *reg_map, uint32_t offset, const char *name)
{
	uint32_t value = 0;

	value = readl(reg_map->va + offset);
	// pr_debug("%s: 0x%x read 0x%x %s", reg_map->name, reg_map->base + offset, value, name);
	return value;
}

static __always_inline
void write_after_read_reg(struct reg_addr_map *reg_map, uint32_t offset, uint32_t value,
			  uint32_t mask, const char *name)
{
	uint32_t data = 0;

	data = readl(reg_map->va + offset);
	data &= ~mask;
	data |= (value & mask);
	writel(data, reg_map->va + offset);
	pr_err("%s: 0x%x read  0x0 write 0x%x mask 0x%x %s",
		reg_map->name, reg_map->base + offset, value, mask, name);
}

static __always_inline
int polling_reg(struct reg_addr_map *reg_map, uint32_t offset, uint32_t value, uint32_t mask,
		 uint32_t delay_us, uint32_t timeout_us, const char *name)
{
	uint32_t i = 0;
	uint32_t data = 0;

	if (delay_us == 0) {
		pr_err("cycle_us is 0");
		return -EINVAL;
	}

	for (i = 0; i < timeout_us / delay_us; i++) {
		udelay(delay_us);
		data = readl(reg_map->va + offset);
		if ((data & mask) == value) {
			// pr_debug("%s: 0x%x polled regval 0x%x mask 0x%x targetval 0x%x %s", reg_map->name, reg_map->base + offset, data, mask, value, name);
			return 0;
		}
	}

	pr_err("%s: 0x%x polled timeout regval 0x%x mask 0x%x targetval 0x%x %s",
		reg_map->name, reg_map->base + offset, data, mask, value, name);

	return -ETIMEDOUT;
}

static __always_inline
int xrisp_reg_seq_ops(struct xrisp_reg_seq *reg_seqs, uint32_t num)
{
	int ret = 0;
	int i = 0;
	struct xrisp_reg_seq *reg;

	if (!reg_seqs || num == 0)
		return -EINVAL;

	for (i = 0; i < num; i++) {
		reg = &reg_seqs[i];

		if (reg->delay_us)
			udelay(reg->delay_us);

		switch (reg->op) {
		case REG_READ:
			read_reg(reg->reg_map, reg->offset, reg->name);
			break;
		case REG_WRITE:
			write_reg(reg->reg_map, reg->offset, reg->val, reg->name);
			break;
		case REG_UPDATE_BITS:
			write_after_read_reg(reg->reg_map, reg->offset,
					     reg->val, reg->mask, reg->name);
			break;
		case REG_POLL:
			ret = polling_reg(reg->reg_map, reg->offset, reg->val, reg->mask,
					  reg->delay_us, reg->timeout_us, reg->name);
			break;
		default:
			ret = -EINVAL;
			break;
		}

		if (ret)
			break;
	}

	return ret;
}

#endif /* XRISP_REG_OPS_API_H */
