/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __NPU_PROFILE_INFO__
#define __NPU_PROFILE_INFO__

struct npu_profile_info {
	unsigned int npu_freq_khz;
	unsigned int vdsp_freq_khz;
	unsigned int logic_volt_mv;
	unsigned int mem_volt_mv;
};

#endif
