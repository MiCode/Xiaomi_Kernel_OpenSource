// MIUI ADD: Performance_TurboSched
#define pr_fmt(fmt) "MI-GOV: " fmt


#include <linux/cpufreq.h>
#include <linux/sched/cpufreq.h>
#include "../../../kernel/sched/walt/walt.h"
#include "../include/mi_module.h"
#include "cpugov_mi.h"

#define DEFAULT_FREQ_SHIFT	2
#define DEFAULT_TARGET_LOAD_THRESH 1024
#define DEFAULT_HISPEED_LOAD 90
#define DEFAULT_AVG_LOAD 100
#define DEFAULT_HISPEED_FREQ	1800000 /* 1800MHz */
#define TARGET_LOAD 80


struct migov_tunables {
	struct gov_attr_set	attr_set;
	unsigned int		up_rate_limit_us;
	unsigned int		down_rate_limit_us;
	unsigned int		freq_shift;
	unsigned int		hispeed_load;   //%
	unsigned int		hispeed_freq;
	unsigned int		hispeed_cond_freq;

	unsigned int		avg_load;	//%
	unsigned int		target_load_thresh;
	unsigned int		adaptive_level_1;
	unsigned int		adaptive_low_freq;
	unsigned int		adaptive_high_freq;
	unsigned int		adaptive_level_1_kernel;
	unsigned int		adaptive_low_freq_kernel;
	unsigned int		adaptive_high_freq_kernel;
};

struct migov_policy {
	struct cpufreq_policy   *policy;
	struct migov_tunables	*tunables;
	struct list_head	tunables_hook;
	unsigned int			avg_freq;
	u32		avg_cap;
	unsigned long		max;

	raw_spinlock_t          update_lock;
	s64                     min_rate_limit_ns;
	s64                     up_rate_delay_ns;
	s64                     down_rate_delay_ns;
	unsigned long		hispeed_util;
	unsigned long		hispeed_cond_util;
	u64                     last_freq_update_time;
	unsigned int            next_freq;
	unsigned int            cached_raw_freq;
	unsigned int            driving_cpu;

	bool                    limits_changed;
	bool                    need_freq_update;
};

struct migov_cpu {
	struct migov_callback	cb;
	struct migov_policy	*migov_policy;
	unsigned long		util;
	unsigned long		max;
	unsigned int            cpu;
	unsigned int		flags;
	unsigned int		reasons;
};

DEFINE_PER_CPU(struct migov_callback *, migov_cb_data);
static DEFINE_PER_CPU(struct migov_cpu, mi_gov_cpu);
static DEFINE_PER_CPU(struct migov_tunables *, migov_cached_tunables);

enum CPUFREQ_POLICY {
	CPUFREQ_PREV_INFLENCE,
	CPUFREQ_TRANDITIONAL,
	CPUFREQ_POLICY_NUMS,
};

enum FREQ_MODE {
	FREQ_NONE,
	FREQ_CONSERVATION,
	FREQ_BOOST,
};

unsigned int mi_maxfreq[NUM_SCHED_CLUSTERS];
module_param_array(mi_maxfreq, uint, NULL, 0644);
unsigned int mi_minfreq[NUM_SCHED_CLUSTERS];
module_param_array(mi_minfreq, uint, NULL, 0644);
static unsigned int cal_cpufreq_policy;
module_param(cal_cpufreq_policy, uint, 0644);
static unsigned int migov_debug;
module_param(migov_debug, uint, 0644);
static unsigned int in_perf_mod;
module_param(in_perf_mod, uint, 0644);
static unsigned int freq_mode = FREQ_NONE;
module_param(freq_mode, uint, 0644);
static unsigned int out_capacity_thresh;
module_param(out_capacity_thresh, uint, 0644);
static unsigned int big_maxfreq_limit;
module_param(big_maxfreq_limit, uint, 0644);

extern u64 get_group_util(struct cpufreq_policy *, unsigned int *, unsigned int, u64 *, u64 *, bool*, bool*);
extern enum cluster_type get_cluster_type(int cpu);
extern unsigned int skip_walt_result[NUM_SCHED_CLUSTERS];
extern void register_mi_run_frequpdate_hooks(mi_run_frequpdate_f f);
extern void unregister_mi_run_frequpdate_hooks(void);
extern enum cluster_type get_cluster_type(int cpu);
extern unsigned int perf_min_freq[CLUSTER_TYPES];

static bool cpu_gov_up_down_rate_limit(struct migov_policy *mi_policy,
					u64 time, unsigned int next_freq)
{
	s64 delta_ns;
	delta_ns = time - mi_policy->last_freq_update_time;

	if (next_freq > mi_policy->next_freq &&
	    delta_ns < mi_policy->up_rate_delay_ns)
		return true;

	if (next_freq < mi_policy->next_freq &&
	    delta_ns < mi_policy->down_rate_delay_ns)
		return true;

	return false;
}

static void __cpu_gov_update_next_freq(struct migov_policy *mi_policy,
				u64 time, unsigned int next_freq,
				unsigned int raw_freq)
{
	mi_policy->cached_raw_freq = raw_freq;
	mi_policy->next_freq = next_freq;
	mi_policy->last_freq_update_time = time;
}

static bool cpu_gov_update_next_freq(struct migov_policy *mi_policy,
					u64 time, unsigned int next_freq,
					unsigned int raw_freq)
{
	if (mi_policy->next_freq == next_freq)
		return false;

	if (cpu_gov_up_down_rate_limit(mi_policy, time, next_freq)) {
		mi_policy->cached_raw_freq = 0;
		return false;
	}

	__cpu_gov_update_next_freq(mi_policy, time, next_freq, raw_freq);

	return true;
}

static void cpu_gov_fast_switch(struct migov_policy *mi_policy,
				u64 time, unsigned int next_freq)
{
	struct cpufreq_policy *policy = mi_policy->policy;

	cpufreq_driver_fast_switch(policy, next_freq);
}

static inline unsigned int get_adaptive_level_1(struct migov_policy *mi_policy)
{
	return(max(mi_policy->tunables->adaptive_level_1,
		mi_policy->tunables->adaptive_level_1_kernel));
}


static inline unsigned int get_adaptive_low_freq(struct migov_policy *mi_policy)
{
	return(max(mi_policy->tunables->adaptive_low_freq,
		mi_policy->tunables->adaptive_low_freq_kernel));
}

static inline unsigned int get_adaptive_high_freq(struct migov_policy *mi_policy)
{
	return(max(mi_policy->tunables->adaptive_high_freq,
		mi_policy->tunables->adaptive_high_freq_kernel));
}

static inline unsigned int mi_map_util_freq(u32 util, struct migov_policy *mi_policy,
						unsigned long max)
{
	unsigned long fmax = mi_policy->policy->cpuinfo.max_freq;
	unsigned int shift = mi_policy->tunables->freq_shift;

	if (shift)
		return (fmax + (fmax >> shift)) * util / max;
	else
		return fmax * util / max;
}

#define DIV64_U64_ROUNDUP(X, Y) div64_u64((X) + (Y - 1), Y)

static unsigned int mi_map_expect_util_freq(u32 util, struct migov_policy *mi_policy,
						unsigned long max, u64 target_delta)
{
	u64 temp;
	unsigned int shift = mi_policy->tunables->freq_shift;
	unsigned int target_freq;
	unsigned int fmax = mi_policy->policy->cpuinfo.max_freq;

	temp = DIV64_U64_ROUNDUP(util * fmax,
			max);
	target_freq = DIV64_U64_ROUNDUP(temp << SCHED_CAPACITY_SHIFT,
					target_delta);

	if (shift)
		return target_freq + (target_freq >> shift);
	else
		return target_freq;
}

static unsigned long perf_get_min_freq_limit(unsigned int soft_minfreq, int cid)
{
	if (in_perf_mod)
		return max(soft_minfreq, perf_min_freq[cid]);

	return soft_minfreq;
}

static unsigned int get_next_mi_freq(struct migov_policy *mi_policy,
					u32 util, unsigned long max,
					u64 target_delta, u64 real_target)
{
	unsigned int target_freq;
	unsigned int soft_minfreq, soft_maxfreq;
	struct cpufreq_policy *policy = mi_policy->policy;
	int cid = get_cluster_type(policy->cpu);
	unsigned long cur_capacity = capacity_of(policy->cpu);

	switch (cal_cpufreq_policy) {
	case CPUFREQ_PREV_INFLENCE:
		target_freq = mi_map_expect_util_freq(util, mi_policy, max, target_delta);
		break;
	case CPUFREQ_TRANDITIONAL:
		fallthrough;
	default:
		target_freq = mi_map_util_freq(util, mi_policy, max);
		break;
	}

	if (unlikely(big_maxfreq_limit && ((cur_capacity * (100 + out_capacity_thresh) / 100) < util))) {
		soft_maxfreq = policy->max;
		if (unlikely(migov_debug))
			pr_info("out_capacity-freq%d soft-max%d cur_capacity%lu util%u\n", 
				target_freq, soft_maxfreq, cur_capacity, util);
	} else {
		soft_maxfreq = mi_maxfreq[cid] ? mi_maxfreq[cid] : policy->max;
	}
	soft_minfreq = mi_minfreq[cid] ? mi_minfreq[cid] : policy->min;

	soft_minfreq = perf_get_min_freq_limit(soft_minfreq, cid);
	if (unlikely(real_target > (target_delta << 1))) {
		if (in_perf_mod && (target_freq > soft_maxfreq))
			soft_maxfreq = policy->max;
	}

	target_freq = min(soft_maxfreq, max(target_freq, soft_minfreq));

	if (unlikely(migov_debug))
		pr_info("%d-freq%d soft-max%d soft-min%d",
				policy->cpu, target_freq, soft_maxfreq, soft_minfreq);

	return target_freq;
}

static unsigned long freq_to_util(struct migov_policy *mi_policy,
				  unsigned int freq)
{
	return mult_frac(mi_policy->max, freq,
		mi_policy->policy->cpuinfo.max_freq);
}

static inline unsigned long target_util(struct migov_policy *mi_policy,
				  unsigned int freq)
{
	unsigned long util;

	util = freq_to_util(mi_policy, freq);

// 94% of target load in small cluster
	if (get_cluster_type(mi_policy->policy->cpu) == 0 &&
		util >= mi_policy->tunables->target_load_thresh)
		util = mult_frac(util, 94, 100);
	else
		util = mult_frac(util, TARGET_LOAD, 100);  //TARGET_LOAD=80

	return util;
}

static inline void max_and_reason(u32 *cur_util, u32 boost_util,
			struct migov_cpu *mi_cpu, unsigned int reason)
{
	if (boost_util && boost_util >= *cur_util) {
		*cur_util = boost_util;
		mi_cpu->reasons = reason;
	}
}

static u32 update_adjust_util(struct migov_cpu *mi_cpu,
			struct migov_policy *mi_policy,
			u32 cur_util, u32 max)
{
	bool is_hiload;
	bool is_migration = mi_cpu->flags & WALT_CPUFREQ_IC_MIGRATION_BIT;


	mi_policy->avg_cap = freq_to_util(mi_policy, mi_policy->avg_freq);
	is_hiload = (cur_util >= mult_frac(mi_policy->avg_cap,
				 mi_policy->tunables->hispeed_load,
				 100));
	if (cpumask_test_cpu(mi_cpu->cpu, cpu_partial_halt_mask) &&
  			is_state1())
 		is_hiload = false;

	if (mi_policy->avg_cap < mi_policy->hispeed_cond_util)
 		is_hiload = false;
	
	if (is_hiload && !is_migration)
		max_and_reason(&cur_util, mi_policy->hispeed_util, mi_cpu, CPUFREQ_REASON_HISPEED_BIT);

	is_hiload = (cur_util >= mult_frac(mi_policy->avg_cap,
				 mi_policy->tunables->avg_load,
				 100));
	if (is_hiload)
		max_and_reason(&cur_util, mi_policy->avg_cap, mi_cpu, CPUFREQ_REASON_AVG_BIT);

	if (unlikely(migov_debug))
		pr_info("avg_cap%d hispeed_util%lu cur_util%d cpu-max%u policy-max%lu",
			mi_policy->avg_cap,
			mi_policy->hispeed_util, cur_util,
			max, mi_policy->max);
	return cur_util;
}

static unsigned int migov_next_freq_shared(struct migov_cpu *mi_cpu,
				struct migov_policy *mi_policy,
				u64 time, unsigned int flags)
{
	struct cpufreq_policy *policy = mi_policy->policy;
	u32 util = 0, max = arch_scale_cpu_capacity(mi_cpu->cpu);
	u64 target_delta, real_target;
	unsigned int freq, raw_freq, final_freq;
	unsigned long hs_util;
	bool fore_timeout = false;
	bool need_update = true;

	mi_cpu->max = max;
	mi_cpu->flags = flags;
	util = get_group_util(policy, &mi_policy->avg_freq,
		flags, &target_delta, &real_target,
		&fore_timeout, &need_update);

	if (!need_update) {
		final_freq = 0;
		goto out;
	}

	if (mi_policy->max != mi_cpu->max) {
		mi_policy->max = mi_cpu->max;
		hs_util = target_util(mi_policy,
						mi_policy->tunables->hispeed_freq);
		mi_policy->hispeed_util = hs_util;
	}
	util = update_adjust_util(mi_cpu, mi_policy, util, max);

	raw_freq = get_next_mi_freq(mi_policy, util, max, target_delta, real_target);
	if (!fore_timeout && (freq_mode == FREQ_CONSERVATION))
		raw_freq = MIN(raw_freq, mi_policy->avg_freq);
	freq = raw_freq;

	if (mi_policy->tunables->adaptive_high_freq) {
		if (raw_freq < get_adaptive_level_1(mi_policy)) {
			freq = get_adaptive_level_1(mi_policy);
			mi_cpu->reasons |= CPUFREQ_REASON_ADAPTIVE_LVL_1_BIT;
		} else if (raw_freq < get_adaptive_low_freq(mi_policy)) {
			freq = get_adaptive_low_freq(mi_policy);
			mi_cpu->reasons |= CPUFREQ_REASON_ADAPTIVE_LOW_BIT;
		} else if (raw_freq <= get_adaptive_high_freq(mi_policy)) {
			freq = get_adaptive_high_freq(mi_policy);
			mi_cpu->reasons |= CPUFREQ_REASON_ADAPTIVE_HIGH_BIT;
		}
	}

	if (unlikely(migov_debug))
		pr_info("%d-freq%d", policy->cpu, freq);

	if (mi_policy->cached_raw_freq && freq == mi_policy->cached_raw_freq &&
		!mi_policy->need_freq_update) {
		final_freq = 0;
		goto out;
	}

	mi_policy->need_freq_update = false;
	final_freq = cpufreq_driver_resolve_freq(policy, freq);

	if (!cpu_gov_update_next_freq(mi_policy, time, final_freq, freq))
		final_freq = 0;
out:
	return final_freq;
}

static bool cpu_gov_should_update_freq(struct migov_policy *mi_policy,
						u64 time)
{
	s64 delta_ns;

	if (unlikely(mi_policy->limits_changed)) {
		mi_policy->limits_changed = false;
		mi_policy->need_freq_update = true;
		return true;
	}

	delta_ns = time - mi_policy->last_freq_update_time;
	return delta_ns >= mi_policy->min_rate_limit_ns;
}

static void mi_gov_update_freq(struct migov_callback *hook, u64 time, int flags)
{
	struct migov_cpu *mi_cpu = container_of(hook, struct migov_cpu, cb);
	struct migov_policy *mi_policy = mi_cpu->migov_policy;
	unsigned int next_f;

	time = walt_sched_clock();//be same

	raw_spin_lock(&mi_policy->update_lock);

	if (cpu_gov_should_update_freq(mi_policy, time) &&
			!(flags & MI_CPUFREQ_CONTINUE)) {

		next_f = migov_next_freq_shared(mi_cpu, mi_policy, time, flags);

		if (!next_f)
			goto unlock;

		if (mi_policy->policy->fast_switch_enabled)
			cpu_gov_fast_switch(mi_policy, time, next_f);
	}
unlock:
	raw_spin_unlock(&mi_policy->update_lock);
}

/*****mi governor for sysfs*****/
/*******cpu******/
static struct cpufreq_governor mi_gov;

static inline struct migov_tunables *to_micpugov_tunables(struct gov_attr_set *attr_set)
{
	return container_of(attr_set, struct migov_tunables, attr_set);
}

static DEFINE_MUTEX(min_rate_lock);

static void update_min_rate_limit_ns(struct migov_policy *mi_gov_policy)
{
	mutex_lock(&min_rate_lock);
	mi_gov_policy->min_rate_limit_ns = min(mi_gov_policy->up_rate_delay_ns,
					mi_gov_policy->down_rate_delay_ns);
	mutex_unlock(&min_rate_lock);
}

static ssize_t up_rate_limit_us_show(struct gov_attr_set *attr_set, char *buf)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);

	return scnprintf(buf, PAGE_SIZE, "%u\n", tunables->up_rate_limit_us);
}

static ssize_t down_rate_limit_us_show(struct gov_attr_set *attr_set, char *buf)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);

	return scnprintf(buf, PAGE_SIZE, "%u\n", tunables->down_rate_limit_us);
}

static ssize_t up_rate_limit_us_store(struct gov_attr_set *attr_set,
                                      const char *buf, size_t count)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);
	struct migov_policy *mi_policy = NULL;
	unsigned int rate_limit_us;

	if (kstrtouint(buf, 10, &rate_limit_us))
		return -EINVAL;

	tunables->up_rate_limit_us = rate_limit_us;

	list_for_each_entry(mi_policy, &attr_set->policy_list, tunables_hook) {
		mi_policy->up_rate_delay_ns = rate_limit_us * NSEC_PER_USEC;
		update_min_rate_limit_ns(mi_policy);
	}
	return count;
}
static ssize_t down_rate_limit_us_store(struct gov_attr_set *attr_set,
                                        const char *buf, size_t count)
{
        struct migov_tunables *tunables = to_micpugov_tunables(attr_set);
        struct migov_policy *mi_policy = NULL;
        unsigned int rate_limit_us;

        if (kstrtouint(buf, 10, &rate_limit_us))
                return -EINVAL;

	tunables->down_rate_limit_us = rate_limit_us;

	list_for_each_entry(mi_policy, &attr_set->policy_list, tunables_hook) {
                mi_policy->down_rate_delay_ns = rate_limit_us * NSEC_PER_USEC;
                update_min_rate_limit_ns(mi_policy);
        }
        return count;
}
static struct governor_attr up_rate_limit_us = __ATTR_RW(up_rate_limit_us);
static struct governor_attr down_rate_limit_us = __ATTR_RW(down_rate_limit_us);

static ssize_t hispeed_load_show(struct gov_attr_set *attr_set, char *buf)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);

	return scnprintf(buf, PAGE_SIZE, "%u\n", tunables->hispeed_load);
}

static ssize_t hispeed_load_store(struct gov_attr_set *attr_set,
				  const char *buf, size_t count)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);

	if (kstrtouint(buf, 10, &tunables->hispeed_load))
		return -EINVAL;

	tunables->hispeed_load = min(100U, tunables->hispeed_load);

	return count;
}

static ssize_t hispeed_freq_show(struct gov_attr_set *attr_set, char *buf)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);

	return scnprintf(buf, PAGE_SIZE, "%u\n", tunables->hispeed_freq);
}

static ssize_t hispeed_freq_store(struct gov_attr_set *attr_set,
					const char *buf, size_t count)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);
	unsigned int val;
	struct migov_policy *mi_policy;
	unsigned long hs_util;
	unsigned long flags;

	if (kstrtouint(buf, 10, &val))
		return -EINVAL;

	tunables->hispeed_freq = val;
	list_for_each_entry(mi_policy, &attr_set->policy_list, tunables_hook) {
		raw_spin_lock_irqsave(&mi_policy->update_lock, flags);
		hs_util = target_util(mi_policy,
					mi_policy->tunables->hispeed_freq);
		mi_policy->hispeed_util = hs_util;
		raw_spin_unlock_irqrestore(&mi_policy->update_lock, flags);
	}

	return count;
}

static ssize_t avg_load_show(struct gov_attr_set *attr_set, char *buf)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);

	return scnprintf(buf, PAGE_SIZE, "%u\n", tunables->avg_load);
}

static ssize_t avg_load_store(struct gov_attr_set *attr_set,
				  const char *buf, size_t count)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);

	if (kstrtouint(buf, 10, &tunables->avg_load))
		return -EINVAL;

	tunables->avg_load = min(100U, tunables->avg_load);

	return count;
}

static ssize_t hispeed_cond_freq_show(struct gov_attr_set *attr_set, char *buf)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);

	return scnprintf(buf, PAGE_SIZE, "%u\n", tunables->hispeed_cond_freq);
}

static ssize_t hispeed_cond_freq_store(struct gov_attr_set *attr_set,
				  const char *buf, size_t count)
{
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);
	struct migov_policy *mi_policy;
	unsigned long flags;

	if (kstrtouint(buf, 10, &tunables->hispeed_cond_freq))
		return -EINVAL;

	list_for_each_entry(mi_policy, &attr_set->policy_list, tunables_hook) {
		raw_spin_lock_irqsave(&mi_policy->update_lock, flags);
		mi_policy->hispeed_cond_util =  freq_to_util(mi_policy,
								tunables->hispeed_cond_freq);
		raw_spin_unlock_irqrestore(&mi_policy->update_lock, flags);
}
	 	return count;
}

#define MICPUGOV_ATTR_RW(_name)						\
static struct governor_attr _name =					\
__ATTR(_name, 0644, show_##_name, store_##_name)			\

#define show_attr(name)							\
static ssize_t show_##name(struct gov_attr_set *attr_set, char *buf)	\
{									\
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);	\
	return scnprintf(buf, PAGE_SIZE, "%u\n", tunables->name);	\
}									\

#define store_attr(name)						\
static ssize_t store_##name(struct gov_attr_set *attr_set,		\
				const char *buf, size_t count)		\
{									\
	struct migov_tunables *tunables = to_micpugov_tunables(attr_set);	\
										\
	if (kstrtouint(buf, 10, &tunables->name))			\
		return -EINVAL;						\
								\
	return count;							\
}

show_attr(adaptive_level_1);
store_attr(adaptive_level_1);
show_attr(adaptive_low_freq);
store_attr(adaptive_low_freq);
show_attr(adaptive_high_freq);
store_attr(adaptive_high_freq);
show_attr(freq_shift);
store_attr(freq_shift);
show_attr(target_load_thresh);
store_attr(target_load_thresh);
MICPUGOV_ATTR_RW(adaptive_level_1);
MICPUGOV_ATTR_RW(adaptive_low_freq);
MICPUGOV_ATTR_RW(adaptive_high_freq);
MICPUGOV_ATTR_RW(target_load_thresh);
MICPUGOV_ATTR_RW(freq_shift);

static struct governor_attr hispeed_load = __ATTR_RW(hispeed_load);
static struct governor_attr hispeed_freq = __ATTR_RW(hispeed_freq);
static struct governor_attr avg_load = __ATTR_RW(avg_load);
static struct governor_attr hispeed_cond_freq = __ATTR_RW(hispeed_cond_freq);

static struct attribute *migov_attrs[] = {
        &up_rate_limit_us.attr,
        &down_rate_limit_us.attr,
		&hispeed_load.attr,
		&hispeed_freq.attr,
		&hispeed_cond_freq.attr,
		&target_load_thresh.attr,
		&adaptive_level_1.attr,
		&adaptive_low_freq.attr,
		&adaptive_high_freq.attr,
		&freq_shift.attr,
		&avg_load.attr,
        NULL
};
ATTRIBUTE_GROUPS(migov);

static struct kobj_type mi_gov_tunables_ktype = {
        .default_groups = migov_groups,
        .sysfs_ops      = &governor_sysfs_ops,
};
/********************** cpufreq governor interface *********************/
static struct migov_policy *migov_policy_alloc(struct cpufreq_policy *policy)
{
	struct migov_policy *mi_gov_policy;

	mi_gov_policy = kzalloc(sizeof(struct migov_policy), GFP_KERNEL);
	if (!mi_gov_policy)
		return NULL;

	mi_gov_policy->policy = policy;
	raw_spin_lock_init(&mi_gov_policy->update_lock);
	return mi_gov_policy;
}

static void migov_policy_free(struct migov_policy *mi_gov_policy)
{
	kfree(mi_gov_policy);
}

static void migov_tunables_save(struct cpufreq_policy *policy,
			struct migov_tunables *tunables)
{
	int cpu;
	struct migov_tunables *cached = per_cpu(migov_cached_tunables, policy->cpu);

	if (!cached) {
		cached = kzalloc(sizeof(*tunables), GFP_KERNEL);
		if (!cached)
			return;

		for_each_cpu(cpu, policy->related_cpus)
			per_cpu(migov_cached_tunables, cpu) = cached;
}


	cached->hispeed_load = tunables->hispeed_load;
	cached->hispeed_freq = tunables->hispeed_freq;
	cached->hispeed_cond_freq = tunables->hispeed_cond_freq;
	cached->up_rate_limit_us = tunables->up_rate_limit_us;
	cached->down_rate_limit_us = tunables->down_rate_limit_us;
	cached->adaptive_level_1 = tunables->adaptive_level_1;
	cached->adaptive_low_freq = tunables->adaptive_low_freq;
	cached->adaptive_high_freq = tunables->adaptive_high_freq;
	cached->adaptive_level_1_kernel = tunables->adaptive_level_1_kernel;
	cached->adaptive_low_freq_kernel = tunables->adaptive_low_freq_kernel;
	cached->adaptive_high_freq_kernel = tunables->adaptive_high_freq_kernel;
	cached->target_load_thresh = tunables->target_load_thresh;
}

static void migov_tunables_restore(struct cpufreq_policy *policy)
{
	struct migov_policy *mi_policy = policy->governor_data;
	struct migov_tunables *tunables = mi_policy->tunables;
	struct migov_tunables *cached = per_cpu(migov_cached_tunables, policy->cpu);

	if (!cached)
		return;

	tunables->hispeed_load = cached->hispeed_load;
	tunables->hispeed_freq = cached->hispeed_freq;
	tunables->hispeed_cond_freq = cached->hispeed_cond_freq;
	tunables->up_rate_limit_us = cached->up_rate_limit_us;
	tunables->down_rate_limit_us = cached->down_rate_limit_us;

	tunables->adaptive_level_1 = cached->adaptive_level_1;
	tunables->adaptive_low_freq = cached->adaptive_low_freq;
	tunables->adaptive_high_freq = cached->adaptive_high_freq;
	tunables->adaptive_level_1_kernel = cached->adaptive_level_1_kernel;
	tunables->adaptive_low_freq_kernel = cached->adaptive_low_freq_kernel;
	tunables->adaptive_high_freq_kernel = cached->adaptive_high_freq_kernel;
	tunables->target_load_thresh = cached->target_load_thresh;

}

static int cpu_gov_init(struct cpufreq_policy *policy)
{
	struct migov_policy *mi_gov_policy;
	struct migov_tunables *tunables;
	int ret = 0;

	/* State should be equivalent to EXIT */
	if (policy->governor_data)
		return -EBUSY;

	cpufreq_enable_fast_switch(policy);

	if (policy->fast_switch_possible && !policy->fast_switch_enabled)
		BUG_ON(1);

	mi_gov_policy = migov_policy_alloc(policy);
	if (!mi_gov_policy) {
		ret = -ENOMEM;
		goto disable_fast_switch;
	}

	tunables = kzalloc(sizeof(*tunables), GFP_KERNEL);
	if (!tunables) {
		ret = -ENOMEM;
		goto free_mi_policy;
	}

	gov_attr_set_init(&tunables->attr_set, &mi_gov_policy->tunables_hook);
	policy->governor_data = mi_gov_policy;
	mi_gov_policy->tunables = tunables;
	tunables->freq_shift = DEFAULT_FREQ_SHIFT;
	tunables->hispeed_load = DEFAULT_HISPEED_LOAD;
	tunables->avg_load = DEFAULT_AVG_LOAD;
	tunables->target_load_thresh = DEFAULT_TARGET_LOAD_THRESH;
	migov_tunables_restore(policy);

	ret = kobject_init_and_add(&tunables->attr_set.kobj,
				&mi_gov_tunables_ktype,
				get_governor_parent_kobj(policy), "%s",
				mi_gov.name);
	if (ret)
		goto fail;

	return 0;
fail:
	kobject_put(&tunables->attr_set.kobj);
	policy->governor_data = NULL;
	kfree(&tunables);
free_mi_policy:
	migov_policy_free(mi_gov_policy);
disable_fast_switch:
	cpufreq_disable_fast_switch(policy);
	pr_err("initialization failed (error %d)\n", ret);
	return ret;
}

static void cpu_gov_exit(struct cpufreq_policy *policy)
{
	struct migov_policy *mi_gov_policy = policy->governor_data;
	struct migov_tunables *tunables = mi_gov_policy->tunables;
	unsigned int count;

	count = gov_attr_set_put(&tunables->attr_set, &mi_gov_policy->tunables_hook);
	policy->governor_data = NULL;
	if (!count) {
		migov_tunables_save(policy, tunables);
		kfree(tunables);
	}

	migov_policy_free(mi_gov_policy);
	cpufreq_disable_fast_switch(policy);
}

static int cpu_gov_start(struct cpufreq_policy *policy)
{
	struct migov_policy *mi_policy = policy->governor_data;
	unsigned int cpu = -1;
	int cid = get_cluster_type(policy->cpu);

	skip_walt_result[cid] = 1;
	update_min_rate_limit_ns(mi_policy);
	mi_policy->last_freq_update_time	= 0;
	mi_policy->next_freq			= 0;
	mi_policy->limits_changed		= false;
	mi_policy->need_freq_update		= false;
	mi_policy->cached_raw_freq		= 0;

	for_each_cpu(cpu, policy->cpus) {
  		struct migov_cpu *mi_cpu = &per_cpu(mi_gov_cpu, cpu);
		memset(mi_cpu, 0, sizeof(struct migov_cpu));
		mi_cpu->cpu			= cpu;
		mi_cpu->migov_policy		= mi_policy;
	}

	for_each_cpu(cpu, policy->cpus) {
		struct migov_cpu *mi_cpu = &per_cpu(mi_gov_cpu, cpu);
		migov_add_callback(cpu, &mi_cpu->cb, mi_gov_update_freq);
	}
	//walt_disabled = false;
	return 0;
}

static void cpu_gov_stop(struct cpufreq_policy *policy)
{
	unsigned int cpu;
	int cid = get_cluster_type(policy->cpu);

	//walt_disabled = true;
	skip_walt_result[cid] = 0;
	for_each_cpu(cpu, policy->cpus)
  		migov_remove_callback(cpu);

	synchronize_rcu();
}

static void cpu_gov_limits(struct cpufreq_policy *policy)
{
	struct migov_policy *mi_policy = policy->governor_data;
	unsigned long flags, now;
	unsigned int freq, final_freq;

	if (policy->fast_switch_enabled) {
		raw_spin_lock_irqsave(&mi_policy->update_lock, flags);
		freq = policy->cur;
		now = walt_sched_clock();

		/*
		 * cpufreq_driver_resolve_freq() has a clamp, so we do not need
	 	* to do any sort of additional validation here.
	 	*/
		final_freq = cpufreq_driver_resolve_freq(policy, freq);
		if (mi_policy->next_freq != final_freq) {
			__cpu_gov_update_next_freq(mi_policy, now, final_freq,
				final_freq);
			cpu_gov_fast_switch(mi_policy, now, final_freq);
		}

		raw_spin_unlock_irqrestore(&mi_policy->update_lock, flags);
		mi_policy->limits_changed = true;
	}
}

static struct cpufreq_governor mi_gov = {
	.name                   = "migov",
	.init                   = cpu_gov_init,
	.exit                   = cpu_gov_exit,
	.start                  = cpu_gov_start,
	.stop                   = cpu_gov_stop,
	.limits                 = cpu_gov_limits,
	.owner                  = THIS_MODULE,
};

int migtgov_register(void)
{
	int err;
	err = cpufreq_register_governor(&mi_gov);
	cal_cpufreq_policy = CPUFREQ_TRANDITIONAL;
	register_mi_run_frequpdate_hooks(migov_run_callback);
	pr_info("migt gov register!");
	return err;
}

void migtgov_unregister(void)
{
	unregister_mi_run_frequpdate_hooks();
	cpufreq_unregister_governor(&mi_gov);
	pr_info("migt gov unregister!");
}

// END Performance_TurboSched