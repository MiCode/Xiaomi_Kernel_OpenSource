/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef __PMIC_ADC_PRI_DEF_H__
#define __PMIC_ADC_PRI_DEF_H__

#include <linux/iio/iio.h>
#include <dt-bindings/xring/platform-specific/pmic/adc_resource.h>
#include <dt-bindings/xring/platform-specific/pmic/sys_crg.h>

#define COUL_BUSY_DELAY_NUM 3
#define ADC_DELAY_MS 5

struct xr_adc_channels {
	const char *datasheet_name;
	enum iio_chan_type type;
	long info_mask;
};

#define XR_ADC_CHAN(_dname, _type, _mask)			\
	{								\
		.datasheet_name = _dname,				\
		.type = _type,						\
		.info_mask = _mask,					\
	},								\

#define XR_ADC_CHAN_RAW(_dname)				\
	XR_ADC_CHAN(_dname, IIO_INDEX,			\
		BIT(IIO_CHAN_INFO_RAW))				\

#define ADC_CHANNEL_NUM 19
static const struct xr_adc_channels adc_chans_pmic[ADC_CHANNEL_NUM] = {
	[ADC_CH_0]		= XR_ADC_CHAN_RAW("channel_0")
	[ADC_CH_1]		= XR_ADC_CHAN_RAW("channel_1")
	[ADC_CH_2]		= XR_ADC_CHAN_RAW("channel_2")
	[ADC_CH_3]		= XR_ADC_CHAN_RAW("channel_3")
	[ADC_CH_4]		= XR_ADC_CHAN_RAW("channel_4")
	[ADC_CH_5]		= XR_ADC_CHAN_RAW("channel_5")
	[ADC_CH_6]		= XR_ADC_CHAN_RAW("board_id0")
	[ADC_CH_7]		= XR_ADC_CHAN_RAW("board_id1")
	[ADC_CH_8]		= XR_ADC_CHAN_RAW("board_id2")
	[ADC_CH_9]		= XR_ADC_CHAN_RAW("channel_9")
	[ADC_CH_10]		= XR_ADC_CHAN_RAW("channel_10")
	[ADC_CH_11]		= XR_ADC_CHAN_RAW("channel_11")
	[ADC_CH_12]		= XR_ADC_CHAN_RAW("channel_12")
	[ADC_CH_13]		= XR_ADC_CHAN_RAW("channel_13")
	[ADC_CH_14]		= XR_ADC_CHAN_RAW("channel_14")
	[ADC_CH_15]		= XR_ADC_CHAN_RAW("channel_15")
	[ADC_CH_16]		= XR_ADC_CHAN_RAW("channel_16")
	[ADC_CH_17]		= XR_ADC_CHAN_RAW("tbat1")
	[ADC_CH_18]		= XR_ADC_CHAN_RAW("tbat2")
};

#endif /* __PMIC_ADC_PRI_DEF_H__ */
