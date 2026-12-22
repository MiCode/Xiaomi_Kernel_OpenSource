/*
* Copyright (C) 2024 XiaoMi, Inc.
*/
#ifndef __PMONITOR_TYPEDEF_H__
#define __PMONITOR_TYPEDEF_H__

#pragma pack(push, 4)

#include "pmonitor_def.h"

#define MAX_NUMS_OF_DDR_VOLT		7
#define MAX_CPU_NUMS			10
#define MAX_CPU_NAME_LENGTH		8
#define MAX_GPU_NAME_LENGTH		8
#define MAX_DDR_NAME_LENGTH		8

#define CPU_CNT_OFFSET_IN_COREMAP	(MAX_CPU_NUMS * MAX_CPU_NAME_LENGTH / sizeof(unsigned int))

typedef struct {
	int value : 28;
	unsigned int point_place : 4;
} float_stru;

typedef struct {
	unsigned int freq;
	unsigned int min_freq;
	unsigned int max_freq;
	unsigned int volt1;
	unsigned int volt2;
	unsigned int util;
	unsigned int core_mask;
	float_stru temp_max;
	float_stru temp_min;
	char suffix[MAX_GPU_NAME_LENGTH];
	unsigned int gpu_addr;
} gpu_profile_stru;

typedef struct {
	unsigned int freq;
	unsigned int min_freq;
	unsigned int max_freq;
	unsigned int volt1;
	unsigned int volt2;
	float_stru temp_max;
	float_stru temp_min;

	char cpu_name[MAX_CPU_NUMS][MAX_CPU_NAME_LENGTH];
	unsigned int cpu_cnt;
	unsigned int util[MAX_CPU_NUMS];
} cluster_profile_stru;

typedef struct {
	unsigned int freq;
	unsigned int min_freq;
	unsigned int max_freq;
	unsigned int volt1;
	float_stru temp_max;
	float_stru temp_min;
} l3_profile_stru;

typedef struct {
	char mode[8];
	char n_or_time[4];
	unsigned long long int value;
} counter_profile_stru;

typedef struct {
	unsigned int core_freq;
	unsigned int min_freq;
	unsigned int max_freq;
	unsigned int vdsp_freq;
	unsigned int volt1;
	unsigned int volt2;
	float_stru temp_max;
	float_stru temp_min;
} npu_vdsp_profile_stru;

typedef struct {
	unsigned int freq;
	unsigned int volt[MAX_NUMS_OF_DDR_VOLT];
	unsigned int band;
	unsigned int rd_band;
	unsigned int wr_band;
	unsigned int mode;
	unsigned char type[MAX_DDR_NAME_LENGTH];
	float_stru temp_max;
	float_stru temp_min;
} ddr_profile_stru;

typedef struct {
	unsigned int volt;
	unsigned int lpctrl_freq;
	unsigned int sensorhub_freq;
	unsigned int adsp_freq;
} lpis_profile_stru;

typedef struct {
	unsigned int freq[5];
	unsigned int volt;
	char is_low_temp[4];
} peri_profile_stru;

enum {
	PMONITOR_MEDIA1_ACLK = 0,
	PMONITOR_MEDIA1_PCLK,
	PMONITOR_MEDIA2_NOC,
	PMONITOR_MEDIA2_ACLK,
	PMONITOR_MEDIA2_PCLK,
	PMONITOR_MEDIA1_DATA_CLK,
	PMONITOR_MEDIA2_DATA_CLK,
	PMONITOR_MEDIA_CLK_MAX,
};
typedef struct {
	unsigned int media_freq[PMONITOR_MEDIA_CLK_MAX];
	unsigned int volt;
	char is_low_temp[4];
} media_profile_stru;

#define TSENS_NAME_MAX		16
#define PMONITOR_TSENS_MAX	32
typedef struct {
	char tsens_name[PMONITOR_TSENS_MAX][TSENS_NAME_MAX];
	float_stru temp[PMONITOR_TSENS_MAX];
} tsensor_temp_profile_stru;

#define PMONITOR_GPU_MAX	3
#define PMONITOR_CLUSTER_MAX	5
#define PMONITOR_COUNTER_MAX	12
typedef struct {
	gpu_profile_stru gpu[PMONITOR_GPU_MAX];
	cluster_profile_stru cluster[PMONITOR_CLUSTER_MAX];
	l3_profile_stru l3;
	counter_profile_stru counter[PMONITOR_COUNTER_MAX];
	npu_vdsp_profile_stru npu_vdsp;
	ddr_profile_stru ddr;
	lpis_profile_stru lpis;
	peri_profile_stru peri;
	media_profile_stru media;
	tsensor_temp_profile_stru tsensor_temp;
	unsigned int attr_show_mask[PMONITOR_MAX];
} pmonitor_data_t;

struct ddr_trace_info {
	unsigned int ddr_freq_mhz;
};

struct gpu_trace_info {
	unsigned int gpu_thermal_limit_mhz[PMONITOR_GPU_MAX];
	unsigned int gpu_freq_mhz[PMONITOR_GPU_MAX];
};

struct npu_trace_info {
	unsigned int npu_thermal_limit_mhz;
	unsigned int npu_vdsp_freq_mhz;
	unsigned int npu_core_freq_mhz;
};

struct cpu_trace_info {
	unsigned int cpu_thermal_limit_mhz[PMONITOR_CLUSTER_MAX];
	unsigned int cpu_freq_mhz[PMONITOR_CLUSTER_MAX];
};

struct freq_trace_info {
	unsigned char bcl_limit;
	struct ddr_trace_info ddr;
	struct gpu_trace_info gpu;
	struct npu_trace_info npu;
	struct cpu_trace_info cpu;
};

#pragma pack(pop)
#endif
