/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __CPU_PROFILE_INFO__
#define __CPU_PROFILE_INFO__

#define CPU_THERMAL_VOTE_CH		0
#define CME_THERMAL_VOTE_CH		1

struct cpu_cur_prof {
        unsigned int freq_KHz;
        unsigned short logic_volt_mv;
        unsigned short mem_volt_mv;
};

struct cpu_cur_profs {
	unsigned char cluster_max;
	struct cpu_cur_prof prof[];
};

struct cpu_freq_prof_info {
	unsigned int prof_num;
	unsigned int *prof_freq_khz;
};

struct cpu_freq_prof_infos {
	unsigned char cluster_max;
	struct cpu_freq_prof_info prof[];
};

struct cpu_freq_usage_info {
        unsigned int prof_num;
        unsigned int prof_freq_list_p;
        unsigned int time_usage_list_p;
};

struct cpu_freq_usage_infos {
        unsigned int cluster_max;
        struct cpu_freq_usage_info prof[];
};

#endif
