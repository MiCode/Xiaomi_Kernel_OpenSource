// SPDX-License-Identifier: GPL-2.0-only

/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 */

#define pr_fmt(fmt) "qcom_sdei: " fmt

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/arm_sdei.h>
#include <linux/sched/debug.h>
#include <linux/arm-smccc.h>
#include <linux/delay.h>
#include <linux/mm.h>
#include <linux/vmalloc.h>
#include <linux/panic_notifier.h>
#include <uapi/linux/psci.h>
#include <soc/qcom/minidump.h>
#include <trace/hooks/debug.h>
#include "debug_symbol.h"

#define SDEI_EVENT_STANDARD		0x0
#define SDEI_EVENT_WDG_BITE		0x40000000

#define SDEI_1_0_FN_SDEI_EVENT_SIGNAL	0xC400002F

static DEFINE_PER_CPU(u64, cpu_mpidr);
static DEFINE_PER_CPU(struct pt_regs, regs_before_stop);
static DEFINE_PER_CPU(struct task_struct *, current_before_stop);

static bool stack_dump;
module_param(stack_dump, bool, 0644);

static int sdei_standard_cb(u32 event, struct pt_regs *regs, void *arg)
{
	per_cpu(regs_before_stop, smp_processor_id()) = *regs;
	per_cpu(current_before_stop, smp_processor_id()) = current;

	return 0;
}

#ifdef CONFIG_ANDROID_VENDOR_HOOKS
static void qcom_sdei_ipi_stop(void *unused, struct pt_regs *regs)
{
	per_cpu(regs_before_stop, smp_processor_id()) = *regs;
	per_cpu(current_before_stop, smp_processor_id()) = current;
}

static void qcom_sdei_register_hooks(void)
{
	register_trace_android_vh_ipi_stop(qcom_sdei_ipi_stop, NULL);
}
#else
	static void qcom_sdei_register_hooks(void) {}
#endif

static int psci_system_reset(void)
{
	struct arm_smccc_res res = { 0 };

	arm_smccc_1_1_hvc(PSCI_0_2_FN_SYSTEM_RESET, &res);

	return res.a0;
}

static int sdei_shared_reset(void)
{
	struct arm_smccc_res res = { 0 };

	arm_smccc_1_1_hvc(SDEI_1_0_FN_SDEI_SHARED_RESET, &res);

	return res.a0;
}

static int sdei_event_signal(u64 target_pe)
{
	struct arm_smccc_res res = { 0 };

	arm_smccc_1_1_hvc(SDEI_1_0_FN_SDEI_EVENT_SIGNAL, 0, target_pe, &res);

	return res.a0;
}

int qcom_sdei_shared_reset(void)
{
	sdei_shared_reset();

	return 0;
}
EXPORT_SYMBOL_GPL(qcom_sdei_shared_reset);

static int register_stack_entry(struct md_region *ksp_entry, u64 sp, u64 size)
{
	struct page *sp_page;
	int entry;

	ksp_entry->virt_addr = sp;
	ksp_entry->size = size;
	sp_page = vmalloc_to_page((const void *) sp);
	ksp_entry->phys_addr = page_to_phys(sp_page);

	entry = msm_minidump_add_region(ksp_entry);
	if (entry < 0)
		printk_deferred("Failed to add stack of entry %s in Minidump\n",
				ksp_entry->name);
	return entry;
}

void qcom_sdei_stack_dump(void)
{
	int i, cpu, copy_pages;
	u64 sp, irq_stack_base;
	struct md_region ksp_entry;
	struct vm_struct *stack_vm_area;
	struct task_struct *current_tsk;
	struct pt_regs **ppt_regs;
	u64 stack_top, stack_bottom, curr_addr;
	u64 *irq_stack_ptr = DEBUG_SYMBOL_LOOKUP(irq_stack_ptr);
	struct pt_regs *irq_regs_ptr = DEBUG_SYMBOL_LOOKUP(__irq_regs);

	for_each_online_cpu(cpu) {
		if (cpu == smp_processor_id())
			continue;
		sdei_event_signal(per_cpu(cpu_mpidr, cpu));
	}

	for_each_possible_cpu(cpu) {
		if (cpu == smp_processor_id())
			sp = current_stack_pointer;
		else
			sp = per_cpu(regs_before_stop, cpu).sp;
		if (!sp) {
			pr_err("CPU%d SP not recorded, skip dump...\n", cpu);
			continue;
		}

		irq_stack_base = *(u64 *)(per_cpu_ptr((void *)irq_stack_ptr, cpu));
		if ((sp >= irq_stack_base) && (sp < irq_stack_base + IRQ_STACK_SIZE)) {
			pr_err("CPU%d SP %llx is in IRQ stack @ %llx\n", cpu, sp, irq_stack_base);
			ppt_regs = (struct pt_regs **)per_cpu_ptr(irq_regs_ptr, cpu);
			if (!ppt_regs || !*ppt_regs || !(*ppt_regs)->sp)
				continue;
			sp = (*ppt_regs)->sp;
			pr_err("CPU%d switch to task SP %llx\n", cpu, sp);
		}

		if (cpu == smp_processor_id())
			current_tsk = current;
		else
			current_tsk = per_cpu(current_before_stop, cpu);
		if (is_idle_task(current_tsk)) {
			pr_err("CPU%d is running idle task, skip dump...\n", cpu);
			continue;
		}

		stack_vm_area = task_stack_vm_area(current_tsk);
		if (!stack_vm_area) {
			pr_err("CPU%d cannot get stack_vm_area, skip dump...\n", cpu);
			continue;
		}

		stack_top = (u64)stack_vm_area->addr + get_vm_area_size(stack_vm_area);
		stack_bottom = (u64)stack_vm_area->addr;
		curr_addr = sp & PAGE_MASK;

		if (curr_addr < stack_bottom || curr_addr >= stack_top) {
			pr_err("CPU%d invalid page %llx (stack: %llx-%llx), skip dump...\n",
					cpu, curr_addr, stack_bottom, stack_top);
			continue;
		}

		copy_pages = (stack_top - curr_addr) / PAGE_SIZE;

		for (i = 0; i < copy_pages; i++) {
			scnprintf(ksp_entry.name, sizeof(ksp_entry.name), "KSTK%d_%d", cpu, i);
			if (register_stack_entry(&ksp_entry, curr_addr, PAGE_SIZE) < 0) {
				pr_err("CPU%d failed to register page %llx\n", cpu, curr_addr);
				break;
			}
			curr_addr += PAGE_SIZE;
		}

		pr_err("CPU%d SP %llx dumped %d pages\n", cpu, sp, copy_pages);
	}
}
EXPORT_SYMBOL_GPL(qcom_sdei_stack_dump);

static int sdei_wdg_bite_cb(u32 event, struct pt_regs *regs, void *arg)
{
	pr_crit("SDEI event 0x%x triggered on cpu %d\n", event, smp_processor_id());

	show_regs(regs);

	if (stack_dump)
		qcom_sdei_stack_dump();

	psci_system_reset();

	return 0;
}

static void register_cpu_mpidr(void *info)
{
	per_cpu(cpu_mpidr, smp_processor_id()) = read_cpuid_mpidr();
}

static int qcom_sdei_panic_handler(struct notifier_block *this,
			    unsigned long event, void *ptr)
{
	if (stack_dump)
		qcom_sdei_stack_dump();

	return NOTIFY_DONE;
}

static struct notifier_block qcom_sdei_panic_blk = {
	.notifier_call = qcom_sdei_panic_handler,
	.priority = INT_MAX - 4,
};

static int qcom_sdei_driver_probe(struct platform_device *pdev)
{
	int ret;

	on_each_cpu(register_cpu_mpidr, NULL, 1);

	ret = sdei_event_register(SDEI_EVENT_STANDARD, sdei_standard_cb, NULL);
	if (ret) {
		pr_err("Failed to register SDEI event 0x%x\n", SDEI_EVENT_STANDARD);
		return ret;
	}

	ret = sdei_event_enable(SDEI_EVENT_STANDARD);
	if (ret) {
		sdei_event_unregister(SDEI_EVENT_STANDARD);
		pr_err("Failed to enable SDEI event 0x%x\n", SDEI_EVENT_STANDARD);
		return ret;
	}

	ret = sdei_event_register(SDEI_EVENT_WDG_BITE, sdei_wdg_bite_cb, NULL);
	if (ret) {
		sdei_event_disable(SDEI_EVENT_STANDARD);
		sdei_event_unregister(SDEI_EVENT_STANDARD);
		pr_err("Failed to register SDEI event 0x%x\n", SDEI_EVENT_WDG_BITE);
		return ret;
	}

	ret |= sdei_event_enable(SDEI_EVENT_WDG_BITE);
	if (ret) {
		sdei_event_unregister(SDEI_EVENT_WDG_BITE);
		sdei_event_disable(SDEI_EVENT_STANDARD);
		sdei_event_unregister(SDEI_EVENT_STANDARD);
		pr_err("Failed to enable SDEI event 0x%x\n", SDEI_EVENT_WDG_BITE);
		return ret;
	}

	qcom_sdei_register_hooks();

	atomic_notifier_chain_register(&panic_notifier_list, &qcom_sdei_panic_blk);

	return 0;
}

static void qcom_sdei_driver_remove(struct platform_device *pdev)
{
	sdei_event_disable(SDEI_EVENT_STANDARD);
	sdei_event_unregister(SDEI_EVENT_STANDARD);

	sdei_event_disable(SDEI_EVENT_WDG_BITE);
	sdei_event_unregister(SDEI_EVENT_WDG_BITE);
}

static const struct of_device_id qcom_sdei_of_match[] = {
	{ .compatible = "qcom,sdei" },
	{ }
};
MODULE_DEVICE_TABLE(of, qcom_sdei_of_match);

static struct platform_driver qcom_sdei_driver = {
	.driver = {
		.name = "qcom_sdei",
		.of_match_table = qcom_sdei_of_match,
	},
	.probe = qcom_sdei_driver_probe,
	.remove = qcom_sdei_driver_remove,
};
module_platform_driver(qcom_sdei_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Qualcomm Technologies, Inc. SDEI driver");
