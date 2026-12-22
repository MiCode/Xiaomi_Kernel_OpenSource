// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/module.h>
#include <linux/err.h>
#include <linux/cpu.h>
#include <trace/hooks/psci.h>

#include <soc/xring/sched_walt.h>
#include "walt.h"
#include "trace.h"

/*
 * prop[0] - Utility bus base adderss for core register,
 * prop[1] - Utility bus amu offset,
 * prop[2] - Utility bus percpu stride of core register.
 */
#define PROP_MAX_NUM			(3)
#define AMU_VAL_INVAL			((u64)(0xdeadbeafdeadbeaf))
#define AMU_VAL_INVAL_32		((u32)(0xdeadbeaf))

#define read_corecnt()		read_sysreg_s(SYS_AMEVCNTR0_CORE_EL0)
#define read_constcnt()		read_sysreg_s(SYS_AMEVCNTR0_CONST_EL0)

enum {
	REG_ORIG = 0,
	REG_BAK,
	REG_NUM,
};

struct cpu_counter {
#ifdef CONFIG_WALT_AMU_BACKUP
	void __iomem *reg[REG_NUM];
#else
	void __iomem *reg;
	u64 saved_cycle[MAXCNT];
#endif
	bool offline;
	spinlock_t lock;
	u64 total_cycle[MAXCNT];
	u64 prev_cycle[MAXCNT];
};
DEFINE_PER_CPU(struct cpu_counter, xr_cpu_counter);

static inline bool is_val_valid(u64 val)
{
	if (!val)
		return false;

	if (val == AMU_VAL_INVAL)
		return false;

	if ((u32)(val >> 32) == AMU_VAL_INVAL_32 ||
			(u32)(val & 0xffffffff) == AMU_VAL_INVAL_32)
		return false;

	return true;
}

u64 xr_get_cpu_cycle_counter(int cpu, int evt)
{
	struct cpu_counter *counter;
	u64 cycle_ret, val, prev, saved, val_orig;
	unsigned long flags;
	u32 offset = evt * 0x8;

	counter = &per_cpu(xr_cpu_counter, cpu);

	spin_lock_irqsave(&counter->lock, flags);

	prev = counter->prev_cycle[evt];
#ifdef CONFIG_WALT_AMU_BACKUP
	saved = readq_relaxed(counter->reg[REG_BAK] + offset);
	val = readq_relaxed(counter->reg[REG_ORIG] + offset);
#else
	saved = counter->saved_cycle[evt];
	val = readq_relaxed(counter->reg + offset);
#endif

	val_orig = val;
	if (!is_val_valid(val) || counter->offline)
		val = saved;

	val = max(val, prev);
	counter->total_cycle[evt] += val - prev;
	counter->prev_cycle[evt] = val;

	cycle_ret = counter->total_cycle[evt];

	spin_unlock_irqrestore(&counter->lock, flags);

	trace_xr_get_cpu_cycle(cpu, evt, val_orig, val, prev, saved, cycle_ret);

	return cycle_ret;
}

#ifdef CONFIG_WALT_AMU_BACKUP
static int walt_amu_register_hooks(void)
{
	return 0;
}
#else
static void xr_save_cpu_cycle_counter(int cpu, bool hp)
{
	struct cpu_counter *counter;
	unsigned long flags;

	counter = &per_cpu(xr_cpu_counter, cpu);

	spin_lock_irqsave(&counter->lock, flags);

	if (hp)
		counter->offline = true;

	counter->saved_cycle[CORECNT] = read_corecnt();
	counter->saved_cycle[CONSTCNT] = read_constcnt();

	spin_unlock_irqrestore(&counter->lock, flags);
}

static int cpuhp_walt_amu_offline(unsigned int cpu)
{
	xr_save_cpu_cycle_counter(cpu, true);

	return 0;
}

static int cpuhp_walt_amu_online(unsigned int cpu)
{
	struct cpu_counter *counter;
	unsigned long flags;

	counter = &per_cpu(xr_cpu_counter, cpu);

	spin_lock_irqsave(&counter->lock, flags);

	counter->offline = false;

	spin_unlock_irqrestore(&counter->lock, flags);

	return 0;
}

static void walt_amu_psci_cpu_suspend(void *unused, u32 state, bool *deny)
{
	int cpu = smp_processor_id();

	xr_save_cpu_cycle_counter(cpu, false);
}

int walt_amu_register_hooks(void)
{
	int ret;

	ret = cpuhp_setup_state_nocalls(CPUHP_AP_ONLINE_DYN, "walt_amu:online",
			cpuhp_walt_amu_online, cpuhp_walt_amu_offline);
	if (ret < 0)
		return ret;

	register_trace_android_rvh_psci_cpu_suspend(walt_amu_psci_cpu_suspend, NULL);

	return ret;
}
#endif

int walt_init_amu(void)
{
	struct cpu_counter *counter;
	struct device_node *cpu_np;
	int cpu = 0, ret;
#ifdef CONFIG_WALT_AMU_BACKUP
	u32 raddr[REG_NUM];
#else
	u32 raddr;
#endif

	for_each_possible_cpu(cpu) {
		cpu_np = of_cpu_device_node_get(cpu);
		if (cpu_np == NULL) {
			ret = -ENODEV;
			goto failed;
		}

#ifdef CONFIG_WALT_AMU_BACKUP
		ret = of_property_read_u32_array(cpu_np, "xring,amu", raddr, REG_NUM);
		of_node_put(cpu_np);
		if (ret != 0) {
			pr_err("cpu%d has no amu addr!", cpu);
			goto failed;
		}
		pr_info("cpu%d: amu %x, %x\n", cpu, raddr[REG_ORIG], raddr[REG_BAK]);
#else
		ret = of_property_read_u32(cpu_np, "xring,amu", &raddr);
		of_node_put(cpu_np);
		if (ret != 0) {
			pr_err("cpu%d has no amu addr!", cpu);
			goto failed;
		}
#endif

		counter = &per_cpu(xr_cpu_counter, cpu);

#ifdef CONFIG_WALT_AMU_BACKUP
		/* ioremap percpu amu cpu cycle register address */
		counter->reg[REG_ORIG] = ioremap(raddr[REG_ORIG], MAXCNT * sizeof(u64));
		counter->reg[REG_BAK] = ioremap(raddr[REG_BAK], MAXCNT * sizeof(u64));
		if (!counter->reg[REG_ORIG] || !counter->reg[REG_BAK]) {
			ret = -EIO;
			goto failed;
		}
#else
		/* ioremap percpu amu cpu cycle register address */
		counter->reg = ioremap(raddr, MAXCNT * sizeof(u64));
		if (!counter->reg) {
			ret = -EIO;
			goto failed;
		}

		memset(counter->saved_cycle, 0, MAXCNT * sizeof(u64));
#endif
		counter->offline = false;
		memset(counter->total_cycle, 0, MAXCNT * sizeof(u64));
		memset(counter->prev_cycle, 0, MAXCNT * sizeof(u64));
		spin_lock_init(&(counter->lock));
	}

	if (!xr_get_cpu_cycle_counter(smp_processor_id(), CORECNT)) {
		ret = -EINVAL;
		goto failed;
	}

	ret = walt_amu_register_hooks();
	if (ret < 0)
		goto failed;

	return 0;

failed:
	for_each_possible_cpu(cpu) {
		counter = &per_cpu(xr_cpu_counter, cpu);
#ifdef CONFIG_WALT_AMU_BACKUP
		if (counter->reg[REG_ORIG])
			iounmap(counter->reg[REG_ORIG]);
		if (counter->reg[REG_BAK])
			iounmap(counter->reg[REG_BAK]);
#else
		if (counter->reg)
			iounmap(counter->reg);
#endif
	}

	return ret;
}
