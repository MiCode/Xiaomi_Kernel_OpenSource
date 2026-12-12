#include <linux/slab.h>
#include "../common/powerinsight_plat.h"
#include "../common/powerinsight_gpu.h"
#include "../gpu_stats/gpu_stats.h"
#include <linux/module.h>

static atomic_t stats_enable = ATOMIC_INIT(0);
static int freq_num = -1;
static struct powerinsight_gpu_opp_stats *stat_data = NULL;

extern int powerinsight_gpu_query_opp_cost(struct powerinsight_gpu_opp_stats *report, int opp_num);
extern unsigned int powerinsight_gpu_get_opp_cnt(void);

static int powerinsight_set_gpu_enable(int enable)
{
    pr_info("powerinsight_set_gpu_enable: enable = %d\n", enable);
    atomic_set(&stats_enable, enable ? 1 : 0);
    pr_info("powerinsight_set_gpu_enable: Gpu stats enabled set to %d\n", 
            atomic_read(&stats_enable));

    return 0;
}

static int powerinsight_get_gpu_info(struct powerinsight_gpu_freq_info *data, int num)
{
    int ret, i;

    pr_info("powerinsight_get_gpu_info: called with num = %d\n", num);

    if (!atomic_read(&stats_enable)) {
        pr_info("powerinsight_get_gpu_info: Stats disabled, return -EPERM\n");
        return -EPERM;
    }

    if (!data) {
        pr_err("powerinsight_get_gpu_info: NULL data pointer\n");
        return -EINVAL;
    }

    if (num != freq_num) {
        pr_err("powerinsight_get_gpu_info: Invalid num %d != stored freq_num %d\n", 
               num, freq_num);
        return -EINVAL;
    }

    if (!stat_data) {
        pr_info("powerinsight_get_gpu_info: stat_data is NULL, allocating memory\n");
        stat_data = kzalloc(freq_num * sizeof(struct powerinsight_gpu_opp_stats), GFP_KERNEL);
        if (!stat_data) {
            pr_err("powerinsight_get_gpu_info: Failed to allocate %zu bytes for stat_data\n",
                   freq_num * sizeof(struct powerinsight_gpu_opp_stats));
            return -ENOMEM;
        }
        pr_info("powerinsight_get_gpu_info: Memory allocated for stat_data (%p, size: %zu bytes)\n",
               stat_data, freq_num * sizeof(struct powerinsight_gpu_opp_stats));
    }

    pr_info("powerinsight_get_gpu_info: Querying GPU stats with %d entries\n", freq_num);

	ret = powerinsight_gpu_query_opp_cost(stat_data, freq_num);

    if (!ret) {
        pr_info("powerinsight_get_gpu_info: Successfully retrieved GPU stats\n");
        for (i = 0; i < freq_num; i++) {
            data[i].freq = stat_data[i].freq;
            data[i].run_time = stat_data[i].active;
            data[i].idle_time = stat_data[i].idle;
        }
        pr_info("powerinsight_get_gpu_info: Copied stats for %d frequencies\n", freq_num);
    } else {
        pr_err("powerinsight_get_gpu_info: powerinsight_gpu_query_opp_cost failed with ret = %d\n", ret);
    }

    pr_info("powerinsight_get_gpu_info: Returning %d\n", ret);
    return ret;
}

static int powerinsight_get_gpu_freq_num(void)
{
    int num;

	num = (int)powerinsight_gpu_get_opp_cnt();

    pr_info("powerinsight_get_gpu_freq_num: Current opp count = %d\n", num);

    if (freq_num < 0) {
        freq_num = num;
        pr_info("powerinsight_get_gpu_freq_num: freq_num updated from %d to %d\n", 
                -1, freq_num);
    } else {
        pr_info("powerinsight_get_gpu_freq_num: Using stored freq_num = %d\n", freq_num);
    }

    pr_info("powerinsight_get_gpu_freq_num: Returning %d\n", num);

    return num;
}

static struct powerinsight_gpu_stats_ops gpu_ops = {
    .enable = powerinsight_set_gpu_enable,
    .get_stats = powerinsight_get_gpu_info,
    .get_num = powerinsight_get_gpu_freq_num,
};

int powerinsight_gpu_freq_stats_init(void)
{
    pr_info("powerinsight_gpu_freq_stats_init: Registering GPU stats operations\n");
    powerinsight_register_module_ops(POWERINSIGHT_MODULE_GPU, &gpu_ops);
    pr_info("powerinsight_gpu_freq_stats_init: Module registered successfully\n");

    return 0;
}

void powerinsight_gpu_freq_stats_exit(void)
{
    pr_info("powerinsight_gpu_freq_stats_exit: Starting module cleanup\n");
    powerinsight_unregister_module_ops(POWERINSIGHT_MODULE_GPU);
    pr_info("powerinsight_gpu_freq_stats_exit: Module unregistered\n");
    atomic_set(&stats_enable, 0);
    pr_info("powerinsight_gpu_freq_stats_exit: Stats enable set to 0\n");
    freq_num = -1;
    pr_info("powerinsight_gpu_freq_stats_exit: freq_num reset to %d\n", freq_num);

    if (stat_data) {
        pr_info("powerinsight_gpu_freq_stats_exit: Freeing stat_data memory (%p)\n", stat_data);
        kfree(stat_data);
        stat_data = NULL;
        pr_info("powerinsight_gpu_freq_stats_exit: Memory freed successfully\n");
    } else {
        pr_info("powerinsight_gpu_freq_stats_exit: stat_data already NULL, skipping free\n");
    }
}