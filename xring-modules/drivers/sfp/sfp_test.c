// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "sfp: " fmt
#include <linux/delay.h>
#include <linux/ip.h>
#include <linux/kthread.h>
#include <linux/major.h>
#include <linux/netfilter/nf_conntrack_common.h>
#include <linux/skbuff.h>
#include <linux/timer.h>
#include <net/netfilter/nf_conntrack.h>
#include <net/netfilter/nf_conntrack_tuple.h>
#include <net/netfilter/nf_nat.h>

#include "sfp.h"

static struct task_struct *snfp_test_taskn;

int test_count;
int test_result;

enum {
	SFP_TEST_PASS,
	SFP_TEST_FAIL,
	SFP_TEST_INPROGRESS,
};

static int start_insert_and_print_thread(void)
{
	/* Test code placeholder - IPA tests removed */
	return 0;
}

static int snfp_test_thread_1(void *arg)
{
	start_insert_and_print_thread();
	return 0;
}

int sfp_test_init(int count)
{
	test_count = count;
	test_result = SFP_TEST_INPROGRESS;

	pr_info("sfp test init count=%d\n", count);

	snfp_test_taskn = kthread_run(snfp_test_thread_1, NULL, "sfp_test");
	if (IS_ERR(snfp_test_taskn)) {
		pr_err("Failed to create sfp test thread\n");
		return -ENOMEM;
	}

	return 0;
}
EXPORT_SYMBOL(sfp_test_init);
