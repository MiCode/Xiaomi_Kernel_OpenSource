// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "xr_idle_wa: " fmt

#include <linux/cpu.h>
#include <linux/of.h>
#include <linux/io.h>
#include <linux/cpuhotplug.h>
#include <linux/cpumask.h>
#include <linux/idle_inject.h>
#include <linux/wait.h>
#include <linux/workqueue.h>

#include "cpu_hotplug_vote.h"
#include "cpu_hotplug_vote_trace.h"

#define II_THRES	(10)
#define II_RUN_US	(50)
#define II_IDLE_US	(1000)
#define II_STOP_RUN_US	(100000)
#define II_STOP_IDLE_US	(100)

enum {
	NONE = 0,
	IN_HALT,
	IN_UNHALT,
};

enum {
	NOT_READY = 0,
	READY = 1,
};

static struct idle_workaround {
	struct idle_inject_device *ii_dev;
	atomic_t ii_flag;
	atomic_t cnt;
	/* master and slave cpu id */
	int master;
	int slave;
	/* idle_wa_flag in actrl reg */
	void __iomem *reg;
	u32 set_val;
	u32 clr_val;
	/* slave_state bit */
	u32 ss_bit;
	struct wait_queue_head wq;
	struct work_struct reset_work;
} iw_data;

bool is_idle_wa_triggered(cpumask_t *mask)
{
	if (iw_data.slave < 0)
		return false;

	if (atomic_read(&iw_data.ii_flag) == 0)
		return false;

	return cpumask_test_cpu(iw_data.slave, mask);
}
EXPORT_SYMBOL_GPL(is_idle_wa_triggered);

/* idle_wa_flag=1 indicates slave_cpu bypass */
static inline void __maybe_unused set_idle_wa_flag(void)
{
	writel(iw_data.set_val, iw_data.reg);
}

static inline void __maybe_unused clear_idle_wa_flag(void)
{
	writel(iw_data.clr_val, iw_data.reg);
}

static inline unsigned int get_slave_state(void)
{
	u32 shift = iw_data.ss_bit;

	return (readl(iw_data.reg) & BIT(shift)) >> shift;
}

static void idle_wa_reset(struct work_struct *work)
{
	idle_inject_stop(iw_data.ii_dev);
	atomic_set(&iw_data.ii_flag, 0);
	atomic_set(&iw_data.cnt, 0);
	idle_inject_set_duration(iw_data.ii_dev, II_RUN_US, II_IDLE_US);
}

void idle_wa_sync_work(int cpu)
{
	if (cpu != iw_data.slave)
		return;

	flush_work(&iw_data.reset_work);
}

void idle_wa_trigger(int cpu, bool halt)
{
	if (cpu != iw_data.slave)
		return;

	if (halt)
		cpu_hotplug_vote(VOTER_IDLE_WA, iw_data.slave, VOTE_OFFLINE);
	else
		cpu_hotplug_vote(VOTER_IDLE_WA, iw_data.slave, VOTE_ONLINE);
}
EXPORT_SYMBOL_GPL(idle_wa_trigger);

static int idle_wa_cpu_pre_up(unsigned int cpu)
{
	int ret = 0;

	if (cpu != iw_data.slave)
		return 0;

	if (work_busy(&iw_data.reset_work))
		return -EAGAIN;

	clear_idle_wa_flag();
	if (!cpu_online(iw_data.master) || get_slave_state() == READY)
		return 0;

	atomic_set(&iw_data.ii_flag, IN_UNHALT);
	idle_inject_start(iw_data.ii_dev);

	/* Wait for completion timeout of 5 jiffy */
	wait_event_timeout(iw_data.wq, atomic_read(&iw_data.ii_flag) == 0, 5);
	ret = atomic_read(&iw_data.cnt) < II_THRES ? 0 : -EPERM;

	queue_work(system_unbound_wq, &iw_data.reset_work);

	return ret;
}

static int idle_wa_cpu_post_down(unsigned int cpu)
{
	if (cpu != iw_data.slave)
		return 0;

	if (work_busy(&iw_data.reset_work))
		return 0;

	atomic_set(&iw_data.ii_flag, IN_HALT);
	set_idle_wa_flag();
	idle_inject_start(iw_data.ii_dev);

	/* Wait for completion timeout of 5 jiffy */
	wait_event_timeout(iw_data.wq, atomic_read(&iw_data.ii_flag) == 0, 5);

	queue_work(system_unbound_wq, &iw_data.reset_work);

	return 0;
}

static bool idle_inject_update(void)
{
	bool should_stop = false;
	unsigned int in_progress = atomic_read(&iw_data.ii_flag);
	unsigned int actual_state = get_slave_state();
	int cnt = atomic_read(&iw_data.cnt);

	if ((in_progress == IN_UNHALT && actual_state == READY) ||
	    (in_progress == IN_HALT && actual_state == NOT_READY) ||
	    in_progress == 0)
		should_stop = true;

	trace_idle_wa_update(in_progress, actual_state, should_stop,
		cnt, readl(iw_data.reg));

	if (should_stop || cnt >= II_THRES) {
		if (in_progress != 0) {
			atomic_set(&iw_data.ii_flag, 0);
			wake_up(&iw_data.wq);
			/*
			 * idle_inject_stop may be blocked by hotplug lock,
			 * switch to a longer duration to avoid frequent timer wakeups
			 */
			idle_inject_set_duration(iw_data.ii_dev, II_STOP_RUN_US, II_STOP_IDLE_US);
		}
		return false;
	}

	atomic_inc(&iw_data.cnt);

	return true;
}

#define MASK_SHIFT		(16)
static int idle_wa_of_init(void)
{
	struct device_node *np, *cpu_np;
	int ret, cnt, i, cpu;
	u32 addr = 0;
	u32 val[3] = {0};
	u32 bit[2] = {0};

	np = of_find_node_by_name(NULL, "idle_workaround");
	if (!np || !of_device_is_available(np)) {
		pr_err("idle_wa node not available!\n");
		of_node_put(np);
		return -ENODEV;
	}

	ret = of_property_read_u32_array(np, "reg", val, 3);
	if (ret) {
		pr_err("get dts prot:reg failed!\n");
		goto out;
	}

	addr = val[0];
	bit[0] = val[1];
	bit[1] = val[2];
	iw_data.reg = ioremap(addr, 8);
	if (!iw_data.reg) {
		ret = -ENOMEM;
		pr_err("ioremap failed!\n");
		goto out;
	}

	/* indicate no need for workaround */
	if (readl(iw_data.reg) & BIT(bit[0])) {
		ret = -ENODEV;
		goto out;
	}

	iw_data.set_val = BIT(bit[0]) | (BIT(bit[0]) << MASK_SHIFT);
	iw_data.clr_val = BIT(bit[0]) << MASK_SHIFT;
	iw_data.ss_bit = bit[1];

	cnt = of_count_phandle_with_args(np, "cpus", NULL);
	if (cnt != 2) {
		ret = -ENODEV;
		pr_err("get dts prot:cpus failed!\n");
		goto out;
	}

	for (i = 0; i < cnt; i++) {
		cpu_np = of_parse_phandle(np, "cpus", i);
		if (!cpu_np) {
			ret = -ENODEV;
			goto out;
		}

		cpu = of_cpu_node_to_id(cpu_np);
		of_node_put(cpu_np);

		if (cpu < 0) {
			ret = -EINVAL;
			goto out;
		}

		val[i] = cpu;
	}
	iw_data.master = val[0];
	iw_data.slave = val[1];

out:
	of_node_put(np);
	if (ret && iw_data.reg) {
		iounmap(iw_data.reg);
		iw_data.reg = NULL;
	}
	pr_info("addr=0x%x, bit=%d,%d, set_val=%x, clr_val=%x, master=%d, slave=%d\n",
		addr, bit[0], bit[1], iw_data.set_val, iw_data.clr_val, iw_data.master,
		iw_data.slave);

	return ret;
}

void idle_wa_init(void)
{
	cpumask_t mask;
	int ret;

	atomic_set(&iw_data.ii_flag, 0);
	atomic_set(&iw_data.cnt, 0);
	init_waitqueue_head(&iw_data.wq);
	INIT_WORK(&iw_data.reset_work, idle_wa_reset);

	ret = idle_wa_of_init();
	if (ret) {
		pr_err("idle workaround not enabled %d\n", ret);
		/* Disable idle workaround */
		iw_data.master = iw_data.slave = -1;
		return;
	}

	/* register idle_inject device for master cpu */
	cpumask_clear(&mask);
	cpumask_set_cpu(iw_data.master, &mask);
	iw_data.ii_dev = idle_inject_register_full(&mask, idle_inject_update);
	if (!iw_data.ii_dev) {
		pr_err("register idle_inject device failed!\n");
		iounmap(iw_data.reg);
		iw_data.reg = NULL;
		iw_data.master = iw_data.slave = -1;
		return;
	}
	idle_inject_set_duration(iw_data.ii_dev, II_RUN_US, II_IDLE_US);
	cpuhp_setup_state_nocalls(CPUHP_PERF_X86_PREPARE, "idle_wa:prepare",
				  idle_wa_cpu_pre_up, idle_wa_cpu_post_down);
}
