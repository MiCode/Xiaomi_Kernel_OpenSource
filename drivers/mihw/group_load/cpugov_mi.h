// MIUI ADD: Performance_TurboSched
#ifndef _LINUX_MI_GOV_H
#define _LINUX_MI_GOV_H

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif
#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#define MI_CPUFREQ_PERIOD	BIT(0)
#define MI_CPUFREQ_CONTINUE	BIT(1)
#define MI_CPUFREQ_IC_MIGRATION	BIT(2)
#define MI_APP_STATUS_CHANGE	BIT(3)
#define MI_CPUFREQ_PERIOD_ASYNC BIT(4)
#define MI_CPUFREQ_ASYM_FIXUP	BIT(5)
#define MI_CPUFREQ_SHARED_RAIL	BIT(6)
#define MI_CPUFREQ_UTIL_BOOST BIT(7)
#define MI_CPUFREQ_UTIL_DECEL BIT(8)


#define CPUFREQ_REASON_HISPEED_BIT		BIT(4)
#define CPUFREQ_REASON_AVG_BIT			BIT(5)
#define CPUFREQ_REASON_ADAPTIVE_LOW_BIT		BIT(10)
#define CPUFREQ_REASON_ADAPTIVE_HIGH_BIT	BIT(11)
#define CPUFREQ_REASON_ADAPTIVE_LVL_1_BIT	BIT(17)
#define CPUFREQ_REASON_PERIOD_LONG_BIT		BIT(18)


struct migov_callback {
  	void (*func)(struct migov_callback *cb, u64 time, int flags);
};
DECLARE_PER_CPU(struct migov_callback *, migov_cb_data);

static inline void migov_add_callback(int cpu, struct migov_callback *cb,
                        void (*func)(struct migov_callback *cb, u64 time,
                        int flags))
{
	if (WARN_ON(!cb || !func))
		return;

	if (WARN_ON(per_cpu(migov_cb_data, cpu)))
		return;
	
	cb->func = func;
	rcu_assign_pointer(per_cpu(migov_cb_data, cpu), cb);
}

static inline void migov_remove_callback(int cpu)
{
	rcu_assign_pointer(per_cpu(migov_cb_data, cpu), NULL);
}

static inline void migov_run_callback(struct rq *rq, int flags)
{
	struct migov_callback *cb;

	cb = rcu_dereference_sched(*per_cpu_ptr(&migov_cb_data, cpu_of(rq)));
	if (cb)
		cb->func(cb, walt_sched_clock(), flags);
}

#endif
// END Performance_TurboSched