// MIUI ADD: Performance_TurboSched
#ifndef _LINUX_MI_PMU_H
#define _LINUX_MI_PMU_H

enum PMC_VALUE_TYPE {
	PMC_VALUE_IPC,	// instruction / cpu_cycle *100%
	PMC_VALUE_MAX,
};

struct pmc_event_info {
	uint64_t inst_last_update_value[CPU_NUMS];
	uint64_t cyc_last_update_value[CPU_NUMS];
	uint64_t last_inst_period_time[CPU_NUMS];
	uint64_t last_cyc_period_time[CPU_NUMS];
	uint64_t ipc_value[CPU_NUMS];
};

void get_percpu_pmu_value(enum PMC_VALUE_TYPE, struct pmc_event_info *);
int init_pmu_counter(void);

#endif
// END Performance_TurboSched