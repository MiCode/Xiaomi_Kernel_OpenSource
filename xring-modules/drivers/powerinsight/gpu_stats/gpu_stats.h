/* SPDX-License-Identifier: GPL-2.0 */
#ifndef POWERINSIGHT_GPU_OPP_STATS_H
#define POWERINSIGHT_GPU_OPP_STATS_H

#include <linux/types.h>

struct powerinsight_gpu_opp_stats {
	unsigned long long freq;
	unsigned long long active;
	unsigned long long idle;
};

/* Function prototypes */
void powerinsight_gpu_update_opp_cost(unsigned long total_time,
	unsigned long busy_time, unsigned int idx);
int powerinsight_gpu_init_opp_cost(unsigned long *freq_table, int max_state);
void powerinsight_gpu_close_opp_cost(void);
unsigned int powerinsight_gpu_get_opp_cnt(void);
int powerinsight_gpu_query_opp_cost(struct powerinsight_gpu_opp_stats *report, int opp_num);

#endif /* POWERINSIGHT_GPU_OPP_STATS_H */
