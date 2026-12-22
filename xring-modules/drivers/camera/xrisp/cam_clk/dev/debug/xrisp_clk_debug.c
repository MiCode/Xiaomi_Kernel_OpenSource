// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include <linux/clk-provider.h>
#include <linux/clk.h>
#include <linux/debugfs.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/seq_file.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/string.h>

#include "../xrisp_clk.h"
#include "xrisp_clk_debug.h"

#define PRIV_MODE		(0220)
#define CLK_INPUT_MAX_NUM	100
#define GET_PATH_STRING_ALL_LEN	3

struct hw_debug_clk {
	struct list_head	list;
	struct clk_hw		*clk_hw;
	struct notifier_block *cnb;
};

static LIST_HEAD(xrisp_clk_hw_debug_list);
static DEFINE_MUTEX(xrisp_clk_debug_lock);

static struct dentry *clock_debug;
static struct dentry *test_one_clock;

static void clk_hw_debug_remove(struct hw_debug_clk *dclk)
{
	if (dclk)
		list_del(&dclk->list);
}

void xrisp_debug_clk_unregister(void)
{
	struct hw_debug_clk *dclk = NULL;
	struct hw_debug_clk *temp = NULL;

	mutex_lock(&xrisp_clk_debug_lock);
	list_for_each_entry_safe((dclk), (temp), (&xrisp_clk_hw_debug_list), list) {
		clk_hw_debug_remove(dclk);
	}

	mutex_unlock(&xrisp_clk_debug_lock);
}
EXPORT_SYMBOL(xrisp_debug_clk_unregister);

/**
 * clk_hw_debug_register - add a clk node to the debugfs clk directory
 * @clk_hw: the clk being added to the debugfs clk directory
 *
 * Dynamically adds a clk to the debugfs clk directory if debugfs has been
 * initialized.  Otherwise it bails out early since the debugfs clk directory
 * will be created lazily by clk_debug_init as part of a late_initcall.
 */
static int clk_hw_debug_register(struct device *dev, struct clk_hw *clk_hw)
{
	struct hw_debug_clk *dclk = NULL;

	if (!clk_hw) {
		xrisp_clkerr("clk_hw is NULL\n");
		return -EINVAL;
	}

	dclk = devm_kzalloc(dev, sizeof(*dclk), GFP_KERNEL);
	if (!dclk) {
		xrisp_clkerr("debug clk kzalloc fail!\n");
		return -ENOMEM;
	}

	dclk->clk_hw = clk_hw;

	mutex_lock(&xrisp_clk_debug_lock);
	list_add(&dclk->list, &xrisp_clk_hw_debug_list);
	mutex_unlock(&xrisp_clk_debug_lock);

	return 0;
}

int xrisp_debug_clk_register(struct device *dev, struct clk_hw *clks[], unsigned int count)
{
	int ret = 0;
	unsigned int i;

	if (dev == NULL || clks == NULL) {
		xrisp_clkerr("invalid parameters: dev=0x%p, clks=0x%p\n", dev, clks);
		return -EINVAL;
	}

	for (i = 0; i < count; i++) {
		/* media clock won't be registered in common */
		if (!clks[i])
			continue;
		ret = clk_hw_debug_register(dev, clks[i]);
		if (ret) {
			xrisp_clkerr("debug clk[%u] register fail, %d\n", i, ret);
			return ret;
		}
	}

	return ret;
}
EXPORT_SYMBOL_GPL(xrisp_debug_clk_register);

static ssize_t clock_enable_store(struct file *filp, const char __user *ubuf,
	size_t cnt, loff_t *ppos)
{
	struct hw_debug_clk *dclk = NULL;
	struct clk_hw *chw = NULL;
	char clk_name[CLK_INPUT_MAX_NUM] = { 0 };
	loff_t buff_pos = 0;
	ssize_t byte_writen;
	int ret;

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt || byte_writen - 1 < 0) {
		xrisp_clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	/*
	 * Check if we have such a clock in the xrisp_clk_hw_debug_list list.
	 * if exist, prepare and enable it.
	 */
	mutex_lock(&xrisp_clk_debug_lock);
	list_for_each_entry((dclk), (&xrisp_clk_hw_debug_list), list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			ret = clk_prepare_enable(chw->clk);
			xrisp_clkinfo("[RetValue] clk_prepare_enable ret = %d\n", ret);
			goto out;
		}
	}

	xrisp_clkerr("clk name error!\n");
	ret = -EINVAL;
out:
	mutex_unlock(&xrisp_clk_debug_lock);
	return ret < 0 ? (-EINVAL) : cnt;
}

static ssize_t clock_disable_store(struct file *filp, const char __user *ubuf,
	size_t cnt, loff_t *ppos)
{
	struct hw_debug_clk *dclk = NULL;
	struct clk_hw *chw = NULL;
	char clk_name[CLK_INPUT_MAX_NUM] = { 0 };
	loff_t buff_pos = 0;
	ssize_t byte_writen;
	int ret = 0;

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt || byte_writen - 1 < 0) {
		xrisp_clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	/*
	 * Check if we have such a clock in the xrisp_clk_hw_debug_list list.
	 * if exist, disable and unprepare it.
	 */
	mutex_lock(&xrisp_clk_debug_lock);
	list_for_each_entry((dclk), (&xrisp_clk_hw_debug_list), list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			if (!clk_hw_is_enabled(chw)) {
				xrisp_clkinfo("clk is disabled !\n");
				goto out;
			}
			clk_disable_unprepare(chw->clk);
			goto out;
		}
	}
	xrisp_clkerr("clk name error!\n");
	ret = -EINVAL;

out:
	mutex_unlock(&xrisp_clk_debug_lock);
	return ret < 0 ? (-EINVAL) : cnt;
}

static ssize_t clock_getrate_store(struct file *filp, const char __user *ubuf,
	size_t cnt, loff_t *ppos)
{
	struct hw_debug_clk *dclk = NULL;
	struct clk_hw *chw = NULL;
	char clk_name[CLK_INPUT_MAX_NUM] = { 0 };
	loff_t buff_pos = 0;
	ssize_t byte_writen;
	int ret = 0;

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt || byte_writen - 1 < 0) {
		xrisp_clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	/*
	 * Check if we have such a clock in the xrisp_clk_hw_debug_list list.
	 * if exist, get rate of this clock.
	 */
	mutex_lock(&xrisp_clk_debug_lock);
	list_for_each_entry((dclk), (&xrisp_clk_hw_debug_list), list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			xrisp_clkinfo("\n[%s]  %lu\n\n\n", clk_hw_get_name(chw), clk_hw_get_rate(chw));
			goto out;
		}
	}

	xrisp_clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&xrisp_clk_debug_lock);
	return ret < 0 ? (-EINVAL) : cnt;
}

static unsigned long second_param_parse(char *clk_name)
{
	char *str = NULL;
	unsigned long rate;
	int ret;

	/* get clock rate */
	str = clk_name;
	str = strchr(str, ' ');
	if (!str)
		return 0;

	*str = '\0';
	str++;

	ret = kstrtoul(str, 0, &rate);
	if (ret) {
		xrisp_clkerr("please input clk rate!\n");
		return 0;
	}
	xrisp_clkinfo("rate = %lu\n\n", rate);

	return rate;
}

static int third_param_parse(char *clk_name, unsigned long *req_rate)
{
	char *str = NULL;
	char *str1 = NULL;
	int ret;

	/* get clock rate */
	str = clk_name;
	str = strchr(str, ' ');
	if (!str)
		return -EINVAL;

	*str = '\0';
	str++;

	/* str->min_rate,str1->max_rate */
	str1 = strchr(str, ' ');
	if (!str1) {
		xrisp_clkerr("Input invalid!\n");
		return -EINVAL;
	}
	*str1 = '\0';
	str1++;

	ret = kstrtoul(str, 0, &req_rate[0]);
	if (ret) {
		xrisp_clkerr("please input min clk rate!\n");
		return -EINVAL;
	}

	ret = kstrtoul(str1, 0, &req_rate[1]);
	if (ret) {
		xrisp_clkerr("please input max clk rate!\n");
		return -EINVAL;
	}

	return 0;
}

static ssize_t clock_setrate_store(struct file *filp, const char __user *ubuf,
	size_t cnt, loff_t *ppos)
{
	struct hw_debug_clk *dclk = NULL;
	struct clk_hw *chw = NULL;
	char clk_name[CLK_INPUT_MAX_NUM] = { 0 };
	loff_t buff_pos = 0;
	ssize_t byte_writen;
	unsigned long rate;
	int ret;

	if (cnt == 0 || cnt >= CLK_INPUT_MAX_NUM) {
		xrisp_clkerr("invalid input length: %zu\n", cnt);
		return -EINVAL;
	}

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt || byte_writen - 1 < 0) {
		xrisp_clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	rate = second_param_parse(clk_name);
	if (!rate) {
		xrisp_clkerr("input string err, rate is zero!\n");
		ret = -EINVAL;
		goto err_rate;
	}
	/*
	 * Check if we have such a clock in the xrisp_clk_hw_debug_list list.
	 * if exist, set rate of this clock.
	 */
	mutex_lock(&xrisp_clk_debug_lock);
	list_for_each_entry((dclk), (&xrisp_clk_hw_debug_list), list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			ret = clk_set_rate(chw->clk, rate);
			xrisp_clkinfo("[RetValue] clk_set_rate ret = %d\n", ret);
			xrisp_clkinfo("[%s]  %lu\n\n", clk_hw_get_name(chw), clk_hw_get_rate(chw));
			goto out;
		}
	}
	/* if clk not in the xrisp_clk_hw_debug_list list, clock name is error. */
	xrisp_clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&xrisp_clk_debug_lock);
err_rate:
	return ret < 0 ? (-EINVAL) : cnt;
}

static ssize_t clock_set_max_rate_store(struct file *filp, const char __user *ubuf,
	size_t cnt, loff_t *ppos)
{
	struct hw_debug_clk *dclk = NULL;
	struct clk_hw *chw = NULL;
	char clk_name[CLK_INPUT_MAX_NUM] = { 0 };
	loff_t buff_pos = 0;
	ssize_t byte_writen;
	unsigned long rate, req_rate;
	int ret;

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt || byte_writen - 1 < 0) {
		xrisp_clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	rate = second_param_parse(clk_name);
	if (!rate) {
		xrisp_clkerr("input rate err, max_rate must not be zero!\n");
		ret = -EINVAL;
		goto err_rate;
	}
	/*
	 * Check if we have such a clock in the xrisp_clk_hw_debug_list list.
	 * if exist, set max_rate=min_rate=req_rate to lock this clock rate.
	 */
	mutex_lock(&xrisp_clk_debug_lock);
	list_for_each_entry((dclk), (&xrisp_clk_hw_debug_list), list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			req_rate = clk_round_rate(chw->clk, rate);
			ret = clk_set_max_rate(chw->clk, req_rate);
			if (ret) {
				xrisp_clkerr("%s set max_rate fail,ret=%d\n", clk_name, ret);
				goto out;
			}
			xrisp_clkinfo("[%s] set max rate to [%lu]\n", clk_name, req_rate);
			goto out;
		}
	}
	/* if clk not in the xrisp_clk_hw_debug_list list, clock name is error. */
	xrisp_clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&xrisp_clk_debug_lock);
err_rate:
	return ret < 0 ? (-EINVAL) : cnt;
}

static ssize_t clock_set_min_rate_store(struct file *filp, const char __user *ubuf,
	size_t cnt, loff_t *ppos)
{
	struct hw_debug_clk *dclk = NULL;
	struct clk_hw *chw = NULL;
	char clk_name[CLK_INPUT_MAX_NUM] = { 0 };
	loff_t buff_pos = 0;
	ssize_t byte_writen;
	unsigned long rate, req_rate;
	int ret;

	if (cnt == 0 || cnt >= CLK_INPUT_MAX_NUM) {
		xrisp_clkerr("invalid input length: %zu\n", cnt);
		return -EINVAL;
	}

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt || byte_writen - 1 < 0) {
		xrisp_clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	rate = second_param_parse(clk_name);

	/*
	 * Check if we have such a clock in the xrisp_clk_hw_debug_list list.
	 * if exist, set min_rate=req_rate.
	 */
	mutex_lock(&xrisp_clk_debug_lock);
	list_for_each_entry((dclk), (&xrisp_clk_hw_debug_list), list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			req_rate = clk_round_rate(chw->clk, rate);
			ret = clk_set_min_rate(chw->clk, req_rate);
			if (ret) {
				xrisp_clkerr("%s set min_rate fail,ret=%d\n", clk_name, ret);
				goto out;
			}
			xrisp_clkinfo("[%s] set min_rate to [%lu]\n", clk_name, rate);
			goto out;
		}
	}
	/* if clk not in the xrisp_clk_hw_debug_list list, clock name is error. */
	xrisp_clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&xrisp_clk_debug_lock);

	return ret < 0 ? (-EINVAL) : cnt;
}

static ssize_t clock_set_rate_range_store(struct file *filp, const char __user *ubuf,
	size_t cnt, loff_t *ppos)
{
	struct hw_debug_clk *dclk = NULL;
	struct clk_hw *chw = NULL;
	char clk_name[CLK_INPUT_MAX_NUM] = { 0 };
	loff_t buff_pos = 0;
	ssize_t byte_writen;
	unsigned long req_rate[2];
	unsigned long min_rate, max_rate;
	int ret;

	if (cnt == 0 || cnt >= CLK_INPUT_MAX_NUM) {
		xrisp_clkerr("invalid input length: %zu\n", cnt);
		return -EINVAL;
	}

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt || byte_writen - 1 < 0) {
		xrisp_clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';

	ret = third_param_parse(clk_name, req_rate);
	if (ret)
		return ret;

	if (req_rate[1] == 0) {
		xrisp_clkerr("max_rate must not be zero!\n");
		return -EINVAL;
	}

	if (req_rate[0] > req_rate[1]) {
		xrisp_clkerr("Input error,min_rate must be less than or equal to max_rate\n");
		return -EINVAL;
	}

	/*
	 * Check if we have such a clock in the xrisp_clk_hw_debug_list list.
	 * if exist, set min and max rate,req[0]=min_rate,req[1]=max_rate.
	 */
	mutex_lock(&xrisp_clk_debug_lock);
	list_for_each_entry((dclk), (&xrisp_clk_hw_debug_list), list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			min_rate = clk_round_rate(chw->clk, req_rate[0]);
			max_rate = clk_round_rate(chw->clk, req_rate[1]);
			ret = clk_set_rate_range(chw->clk, min_rate, max_rate);
			if (ret) {
				xrisp_clkerr("%s set rate range fail,ret=%d\n", clk_name, ret);
				goto out;
			}
			xrisp_clkinfo("[%s] set rate range to [%lu, %lu]\n", clk_name, min_rate, max_rate);
			goto out;
		}
	}
	/* if clk not in the xrisp_clk_hw_debug_list list, clock name is error. */
	xrisp_clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&xrisp_clk_debug_lock);

	return ret < 0 ? (-EINVAL) : cnt;
}


static int clock_store_open(struct inode *inode, struct file *filp)
{
	filp->private_data = inode->i_private;
	return 0;
}

#define MODULE_STORE_DEFINE(func_name)                                  \
	static const struct file_operations func_name##_fops = {        \
	.open           = clock_store_open,                             \
	.write          = func_name##_store,                            \
}

MODULE_STORE_DEFINE(clock_enable);
MODULE_STORE_DEFINE(clock_disable);
MODULE_STORE_DEFINE(clock_getrate);
MODULE_STORE_DEFINE(clock_setrate);
MODULE_STORE_DEFINE(clock_set_max_rate);
MODULE_STORE_DEFINE(clock_set_min_rate);
MODULE_STORE_DEFINE(clock_set_rate_range);

static void create_test_one_clock_file(struct dentry *pdentry)
{
	debugfs_create_file("enable", PRIV_MODE, pdentry, NULL,
		&clock_enable_fops);
	debugfs_create_file("disable", PRIV_MODE, pdentry, NULL,
		&clock_disable_fops);
	debugfs_create_file("get_rate", PRIV_MODE, pdentry, NULL,
		&clock_getrate_fops);
	debugfs_create_file("set_rate", PRIV_MODE, pdentry, NULL,
		&clock_setrate_fops);
	debugfs_create_file("min_rate", PRIV_MODE, pdentry, NULL,
		&clock_set_min_rate_fops);
	debugfs_create_file("max_rate", PRIV_MODE, pdentry, NULL,
		&clock_set_max_rate_fops);
	debugfs_create_file("rate_range", PRIV_MODE, pdentry, NULL,
		&clock_set_rate_range_fops);
}

int xrisp_clk_debug_init(void)
{
	struct dentry *pdentry = NULL;

	clock_debug = debugfs_create_dir("xrisp_clk", NULL);
	if (!clock_debug)
		goto err_clk;

	test_one_clock = debugfs_create_dir("test_one_clock", clock_debug);
	if (!test_one_clock)
		goto err_test_one_clk;

	pdentry = test_one_clock;
	create_test_one_clock_file(pdentry);

	return 0;
err_test_one_clk:
	debugfs_remove_recursive(clock_debug);
err_clk:
	return -ENOENT;
}
EXPORT_SYMBOL_GPL(xrisp_clk_debug_init);

void xrisp_clk_debug_exit(void)
{
	debugfs_remove_recursive(clock_debug);
}
EXPORT_SYMBOL_GPL(xrisp_clk_debug_exit);
