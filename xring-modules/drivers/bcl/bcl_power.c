// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <linux/power_supply.h>
#include "inc/mca/strategy/strategy_fg_class.h"
#include "bcl_trace.h"
#include "bcl_internal.h"

/* Linear interpolation aid */
static u32 interpolate(u32 x, u32 x1, u32 x2, u32 y1, u32 y2)
{
	if (x2 == x1)
		return y1;

	return y1 + ((y2 - y1) * (x - x1)) / (x2 - x1);
}

static int find_interval(int x, const int *arr, int len, int *low_idx, int *high_idx)
{
	if (x <= arr[0]) {
		*low_idx = *high_idx = 0;
		return 0;
	}
	if (x >= arr[len-1]) {
		*low_idx = *high_idx = len-1;
		return 0;
	}
	for (int i = 0; i < len - 1; i++) {
		if (x >= arr[i] && x <= arr[i+1]) {
			*low_idx = i;
			*high_idx = i + 1;
			return 0;
		}
	}

	return -EINVAL;
}

static u32 bcl_calc_base_capacity(struct bcl_drv *bcl, int temp_c, int soc_pct)
{
	struct bcl_temp_soc_table *tbl = &bcl->temp_soc_table;
	int ti_low, ti_high, si_low, si_high;
	u32 cap_ll, cap_lh, cap_hl, cap_hh;
	u32 cap_lowtemp, cap_hightemp;

	if (find_interval(temp_c, tbl->temp_c, tbl->num_temps, &ti_low, &ti_high) < 0)
		return 0;

	if (find_interval(soc_pct, tbl->soc_pct, tbl->num_socs, &si_low, &si_high) < 0)
		return 0;

	cap_ll = tbl->capacity_flat[ti_low * tbl->num_socs + si_low];
	cap_lh = tbl->capacity_flat[ti_low * tbl->num_socs + si_high];
	cap_hl = tbl->capacity_flat[ti_high * tbl->num_socs + si_low];
	cap_hh = tbl->capacity_flat[ti_high * tbl->num_socs + si_high];

	/* Interpolation of electrical quantity on low-temperature lines */
	if (si_low == si_high)
		cap_lowtemp = cap_ll;
	else
		cap_lowtemp = interpolate(soc_pct, tbl->soc_pct[si_low], tbl->soc_pct[si_high],
					cap_ll, cap_lh);

	/* Interpolation of electrical quantity on high-temperature lines */
	if (si_low == si_high)
		cap_hightemp = cap_hl;
	else
		cap_hightemp = interpolate(soc_pct, tbl->soc_pct[si_low], tbl->soc_pct[si_high],
					cap_hl, cap_hh);

	/* Temperature interpolation */
	if (ti_low == ti_high)
		return cap_lowtemp;
	else
		return interpolate(temp_c, tbl->temp_c[ti_low], tbl->temp_c[ti_high],
				cap_lowtemp, cap_hightemp);
}

static u32 bcl_get_aging_ratio(struct bcl_drv *bcl, u32 cycles)
{
	int i;
	u32 ratio = 1000;

	if (!bcl->cycle_ratio_maps || bcl->num_cycle_ratios == 0)
		return ratio;

	/* Find the mapping for the last lap threshold <= cycles */
	for (i = bcl->num_cycle_ratios - 1; i >= 0; i--) {
		if (cycles >= bcl->cycle_ratio_maps[i].cycle_threshold) {
			ratio = bcl->cycle_ratio_maps[i].ratio;
			break;
		}
	}

	return ratio;
}

/**
 * bcl_get_battery_power - Get the current battery power capacity (mW)
 * @bcl: BCL drive structure
 * @power: Output power value
 *
 * If simulation debugging is enabled, the simulation value is returned directly;
 * otherwise, it is read from the battery power supply.
 * A return value of 0 indicates success, while a negative value indicates failure.
 */
int bcl_get_battery_power(struct bcl_drv *bcl, unsigned int *power)
{
	unsigned int base_cap, aging_ratio;
	int ret;

	if (!bcl || !power)
		return -EINVAL;

	/* Simulation mode preferred */
	if (bcl->power_sim_enabled) {
		*power = bcl->power_sim_val;
		return 0;
	}

	if (!bcl->temp_sim_enabled) {
		ret = strategy_class_fg_ops_get_temperature(&bcl->battery_temp);
		if (ret || bcl->battery_temp == BCL_MAGIC_FAULT_VAL)
			return -1;
	} else {
		bcl->battery_temp = bcl->battery_sim_temp;
	}

	if (!bcl->cycles_sim_enabled) {
		ret = strategy_class_fg_ops_get_cyclecount(&bcl->battery_cycles);
		if (ret || bcl->battery_cycles < 0)
			return -1;
	} else {
		bcl->battery_cycles = bcl->battery_sim_cycles;
	}

	if (!bcl->soc_sim_enabled) {
		bcl->battery_soc = strategy_class_fg_ops_get_soc();
		if (bcl->battery_soc < 0)
			return -1;
	} else {
		bcl->battery_soc = bcl->battery_sim_soc;
	}

	if (bcl->battery_soc == 0 && bcl->battery_temp == 0 && bcl->battery_cycles == 0)
		return -1;

	base_cap = bcl_calc_base_capacity(bcl, bcl->battery_temp, bcl->battery_soc);
	aging_ratio = bcl_get_aging_ratio(bcl, bcl->battery_cycles);
	*power = base_cap * aging_ratio / 1000;

	trace_bcl_power_calc(bcl->battery_soc, bcl->battery_temp, bcl->battery_cycles, base_cap, aging_ratio);
	return 0;
}

/**
 * bcl_set_sim_power - Configure simulated power supply capability
 * @bcl: BCL drive structure
 * @power: Analog power value (mW)
 * @enable: IS Enable simulation
 */
int bcl_set_sim_power(struct bcl_drv *bcl, unsigned int power, bool enable)
{
	unsigned long flags;

	if (!bcl)
		return -EINVAL;

	spin_lock_irqsave(&bcl->lock, flags);
	bcl->power_sim_val = power;
	bcl->power_sim_enabled = enable;
	spin_unlock_irqrestore(&bcl->lock, flags);

	/* Immediately trigger a policy reassessment */
	schedule_delayed_work(&bcl->work, 0);

	dev_info(bcl->dev, "sim power %s: %u mW\n",
		 enable ? "enabled" : "disabled", power);
	return 0;
}

int bcl_set_sim_soc(struct bcl_drv *bcl, unsigned int soc, bool enable)
{
	unsigned long flags;

	if (!bcl)
		return -EINVAL;

	spin_lock_irqsave(&bcl->lock, flags);
	bcl->battery_sim_soc = soc;
	bcl->soc_sim_enabled = enable;
	spin_unlock_irqrestore(&bcl->lock, flags);

	/* Immediately trigger a policy reassessment */
	schedule_delayed_work(&bcl->work, 0);

	dev_info(bcl->dev, "sim soc %s: %u\n",
		 enable ? "enabled" : "disabled", soc);
	return 0;
}

int bcl_set_sim_temp(struct bcl_drv *bcl, int temp, bool enable)
{
	unsigned long flags;

	if (!bcl)
		return -EINVAL;

	spin_lock_irqsave(&bcl->lock, flags);
	bcl->battery_sim_temp = temp;
	bcl->temp_sim_enabled = enable;
	spin_unlock_irqrestore(&bcl->lock, flags);

	/* Immediately trigger a policy reassessment */
	schedule_delayed_work(&bcl->work, 0);

	dev_info(bcl->dev, "sim temp %s: %d\n",
		 enable ? "enabled" : "disabled", temp);
	return 0;
}

int bcl_set_sim_cycles(struct bcl_drv *bcl, unsigned int cycles, bool enable)
{
	unsigned long flags;

	if (!bcl)
		return -EINVAL;

	spin_lock_irqsave(&bcl->lock, flags);
	bcl->battery_sim_cycles = cycles;
	bcl->cycles_sim_enabled = enable;
	spin_unlock_irqrestore(&bcl->lock, flags);

	/* Immediately trigger a policy reassessment */
	schedule_delayed_work(&bcl->work, 0);

	dev_info(bcl->dev, "sim cycles %s: %u\n",
		 enable ? "enabled" : "disabled", cycles);
	return 0;
}
