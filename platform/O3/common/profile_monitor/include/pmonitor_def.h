/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __PMONITOR_DEF_H__
#define __PMONITOR_DEF_H__

enum {
	PMONITOR_OPS_CONFIG,
	PMONITOR_OPS_INIT,
	PMONITOR_OPS_MAX,
};

static inline void get_max_min(const int *data, unsigned int cnt, int *max, int *min)
{
	unsigned int i;

	*max = *data;
	*min = *data;
	for (i = 1; i < cnt; i++) {
		if (data[i] < *min)
			*min = data[i];

		if (data[i] > *max)
			*max = data[i];
	}
}

typedef enum {
	PMONITOR_GPU,
	PMONITOR_CLUSTER,
	PMONITOR_L3,
	PMONITOR_COUNTER,
	PMONITOR_NPU_VDSP,
	PMONITOR_DDR,
	PMONITOR_LPIS,
	PMONITOR_PERI,
	PMONITOR_MEDIA,
	PMONITOR_TSENSOR_TEMP,
	PMONITOR_MAX,
} pmonitor_module_t;

typedef int (*pmonitor_interface_t)(void *data, unsigned int size);

#endif
