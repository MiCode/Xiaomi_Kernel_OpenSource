/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef _PMODEL_TYPE_H_
#define _PMODEL_TYPE_H_

enum pmodel_dpm_type {
	PMODEL_DPM_TYPE_CPU,
	PMODEL_DPM_TYPE_GPU,
	PMODEL_DPM_TYPE_NPU,
	PMODEL_DPM_TYPE_DDR,
	PMODEL_DPM_TYPE_MAX,
};

enum pmodel_dpm_status {
	PMODEL_DPM_STATUS_POWEROFF,
	PMODEL_DPM_STATUS_POWERON,
};

enum pmodel_dpm_mode {
	PMODEL_DPM_MODE_POWER,
	PMODEL_DPM_MODE_ENERGY,
};

#define for_each_dpm_type(_type) for (_type = 0; _type < PMODEL_DPM_TYPE_MAX; _type++)
#endif
