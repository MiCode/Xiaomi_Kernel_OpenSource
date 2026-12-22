// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#include <linux/io.h>
#include "pmodel_priv.h"

#define REG_DPWR_HI(ch) (0x500 + ((ch << 2)))
#define REG_DPWR_LO(ch) (0x600 + ((ch << 2)))
#define REG_SPWR_HI(ch) (0x700 + ((ch << 2)))
#define REG_SPWR_LO(ch) (0x800 + ((ch << 2)))

#define REG_DDR_DPM_FRAME_DATA 0x030

/*
 * pmhub uses two registers to store power consumption information,
 * which theoretically may cause register overflow and asynchronous reading of high and low registers,
 * resulting in error returns.
 */

static int _pmhub_read_dpwr_sum(void __iomem *base, int chann, uint64_t *dpwr_sum)
{
	uint32_t val[3];

	val[0] = readl(base + REG_DPWR_HI(chann));
	val[1] = readl(base + REG_DPWR_LO(chann));
	val[2] = readl(base + REG_DPWR_HI(chann));

	/* low register overflow */
	if (unlikely(val[0] != val[2]))
		val[1] = readl(base + REG_DPWR_LO(chann));
	*dpwr_sum = (((uint64_t)val[2]) << 32UL) + (uint64_t)val[1];
	return 0;
}

static int _pmhub_read_spwr_sum(void __iomem *base, int chann, uint64_t *spwr_sum)
{
	uint32_t val[3];

	val[0] = readl(base + REG_SPWR_HI(chann));
	val[1] = readl(base + REG_SPWR_LO(chann));
	val[2] = readl(base + REG_SPWR_HI(chann));

	/* low register overflow */
	if (unlikely(val[0] != val[2]))
		val[1] = readl(base + REG_SPWR_LO(chann));
	*spwr_sum = (((uint64_t)val[2]) << 32UL) + (uint64_t)val[1];
	return 0;
}

static int _pmhub_read_pwr_sum(void __iomem *base, int chann, uint64_t *dpwr_sum, uint64_t *spwr_sum)
{
	int ret = 0;

	if (dpwr_sum)
		ret += _pmhub_read_dpwr_sum(base, chann, dpwr_sum);

	if (spwr_sum)
		ret += _pmhub_read_spwr_sum(base, chann, spwr_sum);
	return ret;
}

static int _pmhub_read_maddr(void __iomem *base, uint64_t *maddr)
{
	uint32_t hi;
	uint32_t lo;

	hi = readl(base + 0xa00);
	lo = readl(base + 0xa04);
	*maddr = (((uint64_t)hi) << 32UL) + (uint64_t)lo;
	return 0;
}

static int _ddr_read_frame_data(void __iomem *base, uint32_t *buff, int i_sz, int *o_sz)
{
	int i;
	int size = 3 * 1;

	if (i_sz < size)
		size = i_sz;

	for (i = 0; i < size; i++)
		buff[i] = readl(base + (i << 2));
	writel(1, base + 0x198);
	*o_sz = size;
	return 0;
}

static int _ddr_read_power(void __iomem *base, uint32_t *power)
{
	*power = readl(base + 0x1a0);
	return 0;
}

struct plat_ops plat_ops_v1_0 = {
	.pmhub_read_pwr_sum = _pmhub_read_pwr_sum,
	.pmhub_read_maddr = _pmhub_read_maddr,
	.ddr_read_frame_data = _ddr_read_frame_data,
	.ddr_read_power = _ddr_read_power,

};
