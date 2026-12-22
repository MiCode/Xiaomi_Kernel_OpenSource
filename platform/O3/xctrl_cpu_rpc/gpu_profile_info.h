/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __GPU_PROFILE_INFO__
#define __GPU_PROFILE_INFO__

#define GPU_EXIST		1
#define GPU_NOEXIST		0
#define GPU_SUBCHIP_ON		1
#define GPU_SUBCHIP_OFF		0
#define GPU_SUBSYS_ON		1
#define GPU_SUBSYS_OFF		0

#define GPU_THERMAL_VOTE_CH		0

struct gpu_profile_dev_info {
	unsigned int gpu_freq_khz;
	unsigned int gpu_max_freq_khz;
	unsigned int gpu_min_freq_khz;
	unsigned short gpu_logic_volt_mv;
	unsigned short gpu_mem_volt_mv;
};

struct gpu_profile_info {
	unsigned char gpu_exist;
	unsigned char gpu_subchip_on;
	unsigned char gpu_subsys_on;
	unsigned char gpu_dev_num;
	struct gpu_profile_dev_info dev_info[];
};

struct xctrlcpu_gpu_profile {
	unsigned int prof_num;
	unsigned int freq_khz[];
};

#endif
