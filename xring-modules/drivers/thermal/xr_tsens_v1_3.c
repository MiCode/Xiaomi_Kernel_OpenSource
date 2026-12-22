// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#include <linux/io.h>
#include <linux/version.h>
#include <dt-bindings/xring/platform-specific/tsensorc.h>
#include <dt-bindings/xring/platform-specific/tsens/tsens_id.h>
#include "xr_soc_tm.h"

#define DTS_TEMP_MSG_ADDR(ch)             ((((unsigned int)(ch) >> 1) << 2) + TSENSORC_DTS_TEMP_MSG1)
#define DTS_TEMP_MSG_SHFT(ch)             (((ch) & 0x1) ? 16 : 0)
#define DTS_TEMP_MSG_MASK                 (0xFFFFU)
#define DTS_FAULT(val)                   ((val & BIT(15)) == 0)

#define TSENS_HUB_NUM			2	// do not use npu hub

#define TSENS_SENSOR_MSG_DECIMAL_SHIFT   (0U)
#define TSENS_SENSOR_MSG_INTEGER_SHIFT   (6U)

#define TSENS_HUB_MONITOR_MSG_NBIT       (9U)

/* 6 DECIMA  + 8 INTEGER + 1 SIGN */
#define DTS_TEMP_MSG_BITS                (15U)


static int __read_hub_temp(struct xr_thermal_data *data, uint8_t id, int *temp)
{
	uint32_t val;

	if (id >= 2 * TSENS_HUB_NUM)
		return -EINVAL;

	val = (readl(data->regs + TSENSORC_HUB0_MONITOR_MSG0 + id * 4) &
		((1 << TSENS_HUB_MONITOR_MSG_NBIT) - 1));
	*temp = sign_extend(val, 0, TSENS_HUB_MONITOR_MSG_NBIT);
	*temp = (*temp * 1000);

	return 0;
}

static int _read_temp_chann_minmax(struct xr_thermal_data *data, int chann, int *o_temp)
{
	int i, temp;

	if (chann == TSENS_ID_MIN) {
		*o_temp = INT_MAX;
		for (i = 0; i < TSENS_HUB_NUM; i++) {
			__read_hub_temp(data, 2 * i + 1, &temp);
			if (temp < *o_temp)
				*o_temp = temp;
		}
		return 0;
	} else if (chann == TSENS_ID_MAX) {
		*o_temp = INT_MIN;
		for (i = 0; i < TSENS_HUB_NUM; i++) {
			__read_hub_temp(data, 2 * i, &temp);
			if (temp > *o_temp)
				*o_temp = temp;
		}
		return 0;
	}

	return -EINVAL;
}

static int _read_temp_chann_real(struct xr_thermal_data *data, int chann,
				 int *o_temp)
{
	uint32_t offset;
	unsigned int shift;
	unsigned int val;

	if ((chann > TSENS_ID_MIN) && (chann < TSENS_ID_MAX))
		offset = DTS_TEMP_MSG_ADDR(chann);
	else
		return -EINVAL;

	shift = DTS_TEMP_MSG_SHFT(chann);
	val = (readl(data->regs + offset) >> shift) & DTS_TEMP_MSG_MASK;

	if (DTS_FAULT(val)) {
		if ((chann >= TSENS_ID_NPU_1) && (chann <= TSENS_ID_NPU_6)) {
			*o_temp = 0;
			return 0;
		}
		return -EINVAL;
	}

	*o_temp = sign_extend(val, TSENS_SENSOR_MSG_DECIMAL_SHIFT, DTS_TEMP_MSG_BITS);
	*o_temp = (*o_temp * 1000) >> TSENS_SENSOR_MSG_INTEGER_SHIFT;
	return 0;
}

static int tsens_probe(struct xr_thermal_data *data)
{
	return 0;
}

static int tsens_read_temp_v1_3(struct xr_thermal_data *data,
				int chann, int *temp)
{
	/* FIXME: need adapt min/max temp */
	if ((chann > TSENS_ID_MIN) && (chann < TSENS_ID_MAX))
		return _read_temp_chann_real(data, chann, temp);
	else
		return _read_temp_chann_minmax(data, chann, temp);
}

struct xr_thermal_tsens_ops tsens_data = {
	.read_temp	= tsens_read_temp_v1_3,
	.probe		= tsens_probe
};

