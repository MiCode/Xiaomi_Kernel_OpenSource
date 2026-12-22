/* SPDX-License-Identifier: GPL-2.0 */
#ifndef __XR_POWERINSIGHT_H__
#define __XR_POWERINSIGHT_H__

#include <linux/types.h>

struct powerinsight_gpu_opp_stats {
	unsigned long long freq;
	unsigned long long active;
	unsigned long long idle;
};

#if IS_ENABLED(CONFIG_POWERINSIGHT_GPU_OPP)
void powerinsight_gpu_update_opp_cost(unsigned long total_time,
	unsigned long busy_time, unsigned int idx);
int powerinsight_gpu_init_opp_cost(unsigned long *freq_table, int max_state);
void powerinsight_gpu_close_opp_cost(void);
unsigned int powerinsight_gpu_get_opp_cnt(void);
int powerinsight_gpu_query_opp_cost(struct powerinsight_gpu_opp_stats *report, int opp_num);
#else
static inline void powerinsight_gpu_update_opp_cost(unsigned long total_time,
	unsigned long busy_time, unsigned int idx) {}
static inline int powerinsight_gpu_init_opp_cost(unsigned long *freq_table, int max_state)
{
	return 0;
}
static inline void powerinsight_gpu_close_opp_cost(void) {}
static inline unsigned int powerinsight_gpu_get_opp_cnt(void) { return 0; }
static inline int powerinsight_gpu_query_opp_cost(struct powerinsight_gpu_opp_stats *report, int opp_num)
{ return -ENOTSUPP; }
#endif

#endif /* __XR_POWERINSIGHT_H__ */
