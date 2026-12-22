// SPDX-License-Identifier: GPL-2.0-only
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
#include "xr-common-hw-dvs.h"
#include "xr-dvs-cfg.h"
#include "clk.h"
#include "xr-clk-common.h"
#include "xr-dvfs-private.h"
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <soc/xring/xr-clk-provider.h>
#include <dt-bindings/xring/xr-clock-base.h>
#include <dt-bindings/xring/xr-clk-vote.h>
#include <dt-bindings/xring/platform-specific/dvs.h>

int dvs_is_low_temperature(const struct dvs_config *const dvs_cfg)
{
	unsigned int temperature;
	int ret = 0;

	if (unlikely(!dvs_cfg))
		return 0;

	temperature = readl(dvs_cfg->lowtemp_offset + dvs_cfg->reg_base);
	temperature &= dvs_cfg->lowtemp_mask;
	temperature >>= dvs_cfg->lowtemp_shift;
	if (temperature != NORMAL_TEMPRATURE)
		ret = LOW_TEMPRATURE;

	return ret;
}
EXPORT_SYMBOL_GPL(dvs_is_low_temperature);

void dvs_per_vote_record(const struct dvs_channel *const dvs_channel,
			 const struct dvs_config *const dvs_cfg)
{
	unsigned int reg_value;
	unsigned int record_mask, record_shift;

	if (unlikely(!dvs_channel) || unlikely(!dvs_cfg))
		return;

	record_mask = dvs_channel->record_mask;
	if (unlikely(!record_mask))
		return;
	record_shift = dvs_channel->record_shift;

	reg_value = ((dvs_channel->volt_level << record_shift) & record_mask);
	reg_value |= (record_mask << HIMASK_OFFSET);
	writel(reg_value, dvs_cfg->reg_base + dvs_channel->record_reg_offset);
}
EXPORT_SYMBOL_GPL(dvs_per_vote_record);

int dvs_get_base(const struct device_node *const np, void __iomem **base)
{
	unsigned int clk_base_id;

	if (unlikely(!np) || unlikely(!base))
		return -EINVAL;

	if (of_property_read_u32(np, "xring,base-addr", &clk_base_id)) {
		clkerr("%s node doesn't have %s\n", np->name, "xring,base-addr");
		return -EINVAL;
	}
	if (clk_base_id >= XR_CLK_MAX_BASECRG) {
		clkerr("%s clk base id illegal %u\n", np->name, clk_base_id);
		return -EINVAL;
	}
	*base = get_xr_clk_base(clk_base_id);

	return 0;
}
EXPORT_SYMBOL_GPL(dvs_get_base);

static void dvs_excep_info_update(void __iomem *base)
{
	int i;
	struct dvs_cfg_info *cfg = get_dvs_cfg();
	struct dvs_dump_info *dump_info = cfg->dump_info;

	for (i = 0; i < cfg->dvs_dump_size; i++)
		dump_info[i].data = clkread(base + dump_info[i].offset);
}

static void dvs_excep_dump_print(void)
{
	int i;
	struct dvs_cfg_info *cfg = get_dvs_cfg();
	struct dvs_dump_info *dump_info = cfg->dump_info;

	for (i = 0; i < cfg->dvs_dump_size; i++)
		clkerr("%s\t : \t0x%x\n", dump_info[i].info_name, dump_info[i].data);
}

void dvs_excep_dump(void __iomem *base)
{
	dvs_excep_info_update(base);
	dvs_excep_dump_print();
}

void clr_dvs_intr(void __iomem *base)
{
	struct dvs_cfg_info *cfg = get_dvs_cfg();

	clkwrite(cfg->dvs_intr_raw_clr, base + cfg->dvs_intr_raw);
}

void unmask_dvs_intr(void __iomem *base)
{
	struct dvs_cfg_info *cfg = get_dvs_cfg();

	if (cfg->dvs_intr_timeout_unmask == 0)
		return;

	clkwrite(cfg->dvs_intr_timeout_unmask, base + cfg->dvs_intr_raw);
}

static int __dvs_check_intr(void __iomem *base)
{
	void __iomem *timeout_intr_addr = NULL;
	struct dvs_cfg_info *cfg = get_dvs_cfg();
	unsigned int data;

	timeout_intr_addr = base + cfg->dvs_intr;
	data = clkread(timeout_intr_addr);
	if (data & (cfg->dvs_intr_mask)) {
		clkerr("dvs timeout happened, 0x%p, data 0x%x!\n", timeout_intr_addr, data);
		return -EDVS_TMOT_IRQ;
	}

	return 0;
}

static int __dvs_wait_ack(void __iomem *base, uint8_t ch)
{
	void __iomem *ack_addr = NULL;
	unsigned int data, ack_bit;
	int timeout = DVS_VLD_TIMEOUT;
	struct dvs_cfg_info *cfg = get_dvs_cfg();

	ack_addr = base + cfg->dvs_ack_1;
	ack_bit = ch;
	/*
	 * In order to prevent dvs ack from not having time to pull down
	 * after voting and read false ack=1
	 */
	udelay(1);

	do {
		data = clkread(ack_addr);
		if ((data & BIT(ack_bit)) != 0)
			return 0;
		udelay(1);
		timeout--;
	} while (timeout >= 0);

	clkerr("dvs wait ack fail, data 0x%x!\n", data);
	return -EDVS_TMOT;
}

static int dvs_prepare(void __iomem *base, uint8_t ch)
{
	int ret;

	ret = __dvs_wait_ack(base, ch);
	if (ret)
		goto excep_out;

	ret = __dvs_check_intr(base);
	if (ret)
		goto excep_out;

	return 0;
excep_out:
	dvs_excep_dump(base);
	return ret;
}

int dvs_write(struct dvs_hw *hw, uint8_t data)
{
	void __iomem *dvs_base = NULL;
	void __iomem *req_addr = NULL;
	union dvs_sw_reg reg_data1 = { 0 };
	struct dvs_cfg_info *cfg = get_dvs_cfg();
	int ret;

	dvs_base = get_xr_clk_base(hw->base);
	if (!dvs_base)
		return -EINVAL;

	ret = dvs_prepare(dvs_base, hw->ch);
	if (ret != 0) {
		clkerr("dvs prepare fail, base %u, ch %u, data 0x%x, ret %d!\n",
			hw->base, hw->ch, data, ret);
		return ret;
	}
	req_addr = dvs_base + DVS_SOFT_VOTE_OFFSET(hw->ch);

	reg_data1.mem.volt_req = data;
	reg_data1.mem.req_valid = 1;
	reg_data1.mem.volt_req_mask = cfg->dvs_req_mask;
	reg_data1.mem.req_valid_mask = cfg->dvs_req_vld_mask;
	clkwrite(reg_data1.data, req_addr);

	ret = dvs_prepare(dvs_base, hw->ch);
	if (ret != 0) {
		clkerr("dvs prepare fail, base %u, ch %u, data 0x%x, ret %d!\n",
			hw->base, hw->ch, data, ret);
		return ret;
	}

	if (cfg->is_vld_need_clr) {
		union dvs_sw_reg reg_data2 = { 0 };

		reg_data2.mem.req_valid_mask = cfg->dvs_req_vld_mask;
		reg_data2.mem.req_valid = 0;
		clkwrite(reg_data2.data, req_addr);
	}

	return 0;
}

int dvs_wait_ack(struct dvs_hw *hw)
{
	void __iomem *dvs_base = NULL;
	int ret;

	if (hw == NULL || hw->ch >= DVS_UNSEC_CH_NUM) {
		clkerr("hw is null or hw channel invalid!\n");
		return -EINVAL;
	}

	dvs_base = get_xr_clk_base(hw->base);
	if (!dvs_base)
		return -EINVAL;

	ret = dvs_prepare(dvs_base, hw->ch);
	if (ret != 0) {
		clkerr("dvs prepare fail, base %u, ch %u, ret %d!\n",
			hw->base, hw->ch, ret);
		return ret;
	}

	return 0;
}
EXPORT_SYMBOL_GPL(dvs_wait_ack);


int dvs_get_cur_state(struct dvs_hw *hw, uint32_t *data)
{
	void __iomem *dvs_base = NULL;
	struct dvs_cfg_info *cfg = get_dvs_cfg();

	if (hw == NULL || hw->ch >= DVS_UNSEC_CH_NUM) {
		clkerr("hw is null or hw channel invalid!\n");
		return -EINVAL;
	}

	dvs_base = get_xr_clk_base(hw->base);
	if (!dvs_base)
		return -EINVAL;

	*data = clkread(dvs_base + cfg->dvs_cur_state);

	return 0;
}

unsigned int get_volt_by_volt_level(unsigned int dev_id,
					   unsigned int level)
{
	if (dev_id >= CLK_MAX_VOTE_ID || level >= DVFS_MAX_VOLT_NUM) {
		clkerr("devid %u and level %u illegal\n", dev_id, level);
		return 0;
	}

	return get_pmd_volt_code(dev_id, level);
}
EXPORT_SYMBOL_GPL(get_volt_by_volt_level);

#if IS_ENABLED(CONFIG_XRING_CLK_MEDIADVFS)
int get_dpu_avs_volt(unsigned int volt_level, uint8_t *dac_code)
{
	unsigned int voltage;
	struct dvs_cfg_info *cfg = get_dvs_cfg();

	if (volt_level >= MEDIA_AVS_VOLT_NUM) {
		clkerr("dpu input level %u err!\n", volt_level);
		return -EINVAL;
	}

	if (!dac_code) {
		clkerr("dpu input dac code null!\n");
		return -EINVAL;
	}

	/* volt level to voltage value */
	voltage = get_volt_by_volt_level(CLK_DPUCORE0_VOTE_ID, volt_level);

	*dac_code = (uint8_t)DIV_ROUND_UP(voltage - cfg->cpmic_dac_base,
					cfg->cpmic_dac_step);

	return 0;
}
EXPORT_SYMBOL_GPL(get_dpu_avs_volt);
#endif

int dvs_set_volt_hw_cfg(unsigned int base, struct dvfs_volt_vote *vote_inst,
	unsigned int volt_level)
{
	struct dvs_hw hw = { 0 };
	unsigned int voltage = 0;
	uint8_t data = volt_level;
	struct dvs_cfg_info *cfg = get_dvs_cfg();
	int ret;

	if (cfg->is_vld_dac_code) {
		/* volt level to voltage value */
		voltage = get_volt_by_volt_level(vote_inst->dev_id, volt_level);

		if (base == XR_CLK_DVSPERI)
			data = (uint8_t)DIV_ROUND_UP(voltage - cfg->mpmic_dac_base,
				cfg->mpmic_dac_step);
		else
			data = (uint8_t)DIV_ROUND_UP(voltage - cfg->cpmic_dac_base,
				cfg->cpmic_dac_step);
	}


	hw.base = base;
	hw.ch = vote_inst->channel_id;

	/*
	 * When the system enters doze, the dvs will not have a clock, causing it
	 * to work abnormally. Therefore, it is necessary to ensure that
	 * the system has a chance to enter doze after the dvs execution is completed.
	 */
	ret = dvs_write(&hw, data);
	if (ret) {
		clkerr("dvs write sync fail %d\n", ret);
		return ret;
	}

	return 0;
}
EXPORT_SYMBOL_GPL(dvs_set_volt_hw_cfg);
