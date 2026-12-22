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

#include <soc/xring/xr-clk-provider.h>
#include "../clk.h"
#include "xr-clk-debug.h"
#include "xr-clk-test.h"
#include "trace/trace.h"

#define PRIV_MODE		0220
#define PRIV_AUTH		0640
#define CLK_INPUT_MAX_NUM	100
#define GET_PATH_STRING_ALL_LEN	3

struct hw_debug_clk {
	struct list_head	list;
	struct clk_hw		*clk_hw;
	struct notifier_block *cnb;
};

static LIST_HEAD(clk_hw_debug_list);
static DEFINE_MUTEX(clk_debug_lock);

static void clk_hw_debug_remove(struct hw_debug_clk *dclk)
{
	if (dclk)
		list_del(&dclk->list);
}

void xr_debug_clk_unregister(void)
{
	struct hw_debug_clk *dclk = NULL;
	struct hw_debug_clk *temp = NULL;

	mutex_lock(&clk_debug_lock);
	list_for_each_entry_safe(dclk, temp, &clk_hw_debug_list, list) {
		clk_rate_trace_unregister(dclk->clk_hw->clk, dclk->cnb);
		clk_hw_debug_remove(dclk);
	}

	xr_clock_type_free();
	mutex_unlock(&clk_debug_lock);
}
EXPORT_SYMBOL(xr_debug_clk_unregister);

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
	struct clk_type_info *ctype = NULL;
	int ret;

	if (!clk_hw) {
		clkerr("clk_hw is NULL\n");
		return -EINVAL;
	}

	dclk = devm_kzalloc(dev, sizeof(*dclk), GFP_KERNEL);
	if (!dclk) {
		clkerr("debug clk kzalloc fail!\n");
		return -ENOMEM;
	}

	dclk->clk_hw = clk_hw;

	/* we get rate trace only for the clock that can influence rate[mux/div/fastdfs] */
	ctype = clk_get_type(clk_hw);
	if ((ctype != NULL) && ((ctype->type == CLOCK_FASTDFS) ||
		(ctype->type == CLOCK_MUX) || ((ctype->type == CLOCK_DIV)))) {
		ret = clk_rate_trace_register(clk_hw->clk, dclk->cnb);
		if (ret) {
			clkerr("clk rate trace register fail!,ret=%d\n", ret);
			return ret;
		}
	}

	mutex_lock(&clk_debug_lock);
	list_add(&dclk->list, &clk_hw_debug_list);
	mutex_unlock(&clk_debug_lock);

	return 0;
}

int xr_debug_clk_register(struct device *dev, struct clk_hw *clks[], unsigned int count)
{
	int ret = 0;
	unsigned int i;

	for (i = 0; i < count; i++) {
		/* media clock won't be registered in common */
		if (!clks[i])
			continue;
		ret = clk_hw_debug_register(dev, clks[i]);
		if (ret) {
			clkerr("debug clk[%u] register fail, %d\n", i, ret);
			goto out;
		}
	}

out:
	return ret;
}
EXPORT_SYMBOL_GPL(xr_debug_clk_register);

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
	if (byte_writen != cnt) {
		clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	/*
	 * Check if we have such a clock in the clk_hw_debug_list list.
	 * if exist, prepare and enable it.
	 */
	mutex_lock(&clk_debug_lock);
	list_for_each_entry(dclk, &clk_hw_debug_list, list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			ret = clk_prepare_enable(chw->clk);
			clkinfo("[RetValue] clk_prepare_enable ret = %d\n", ret);
			goto out;
		}
	}

	clkerr("clk name error!\n");
	ret = -EINVAL;
out:
	mutex_unlock(&clk_debug_lock);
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
	if (byte_writen != cnt) {
		clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	/*
	 * Check if we have such a clock in the clk_hw_debug_list list.
	 * if exist, disable and unprepare it.
	 */
	mutex_lock(&clk_debug_lock);
	list_for_each_entry(dclk, &clk_hw_debug_list, list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			if (!clk_hw_is_enabled(chw)) {
				clkinfo("clk is disabled !\n");
				goto out;
			}
			clk_disable_unprepare(chw->clk);
			goto out;
		}
	}
	clkerr("clk name error!\n");
	ret = -EINVAL;

out:
	mutex_unlock(&clk_debug_lock);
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
	if (byte_writen != cnt) {
		clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	/*
	 * Check if we have such a clock in the clk_hw_debug_list list.
	 * if exist, get rate of this clock.
	 */
	mutex_lock(&clk_debug_lock);
	list_for_each_entry(dclk, &clk_hw_debug_list, list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			clkinfo("\n[%s]  %lu\n\n\n", clk_hw_get_name(chw), clk_hw_get_rate(chw));
			goto out;
		}
	}

	clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&clk_debug_lock);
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
		clkerr("please input clk rate!\n");
		return 0;
	}
	clkinfo("rate = %lu\n\n", rate);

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
		clkerr("Input invalid!\n");
		return -EINVAL;
	}
	*str1 = '\0';
	str1++;

	ret = kstrtoul(str, 0, &req_rate[0]);
	if (ret) {
		clkerr("please input min clk rate!\n");
		return -EINVAL;
	}

	ret = kstrtoul(str1, 0, &req_rate[1]);
	if (ret) {
		clkerr("please input max clk rate!\n");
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

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt) {
		clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	rate = second_param_parse(clk_name);
	if (!rate) {
		clkerr("input string err, rate is zero!\n");
		ret = -EINVAL;
		goto err_rate;
	}
	/*
	 * Check if we have such a clock in the clk_hw_debug_list list.
	 * if exist, set rate of this clock.
	 */
	mutex_lock(&clk_debug_lock);
	list_for_each_entry(dclk, &clk_hw_debug_list, list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			ret = clk_set_rate(chw->clk, rate);
			clkinfo("[RetValue] clk_set_rate ret = %d\n", ret);
			clkinfo("[%s]  %lu\n\n", clk_hw_get_name(chw), clk_hw_get_rate(chw));
			goto out;
		}
	}
	/* if clk not in the clk_hw_debug_list list, clock name is error. */
	clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&clk_debug_lock);
err_rate:
	return ret < 0 ? (-EINVAL) : cnt;
}

static ssize_t clock_leaf_store(struct file *filp, const char __user *ubuf,
	size_t cnt, loff_t *ppos)
{
	struct hw_debug_clk *dclk = NULL;
	struct clk_hw *chw = NULL;
	char clk_name[CLK_INPUT_MAX_NUM] = { 0 };
	loff_t buff_pos = 0;
	ssize_t byte_writen;
	int all_source = SHOW_CURRENT_SOURCE;
	char *str = NULL;
	int ret;

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt) {
		clkerr("copy from user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';

	/* "clk_name + all" means show all possible parents
	 * or show current link parent info.
	 */
	str = strchr(clk_name, ' ');
	if (str && (strlen(str) >= GET_PATH_STRING_ALL_LEN)) {
		*str = '\0';
		str++;
		if (!strncmp(str, "all", GET_PATH_STRING_ALL_LEN))
			all_source = SHOW_ALL_SOURCE;
	}

	/* Check if we have such a clock in the clk_hw_debug_list list */
	mutex_lock(&clk_debug_lock);

	list_for_each_entry(dclk, &clk_hw_debug_list, list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			ret = clk_find_path(chw, all_source);
			goto out;
		}
	}
	/* if clk not in the clk_hw_debug_list list, clock name is error. */
	clkerr("clk name error!\n");
	ret = -EINVAL;
out:
	mutex_unlock(&clk_debug_lock);
	return ret < 0 ? (-EINVAL) : cnt;

}

struct clk_hw *find_clk_hw_by_name(const char *clk_name)
{
	struct hw_debug_clk *dclk = NULL;

	list_for_each_entry(dclk, &clk_hw_debug_list, list) {
		if (strcmp(clk_hw_get_name(dclk->clk_hw), clk_name) == 0)
			return dclk->clk_hw;
	}
	return NULL;
}
EXPORT_SYMBOL_GPL(find_clk_hw_by_name);

static ssize_t clk_traverse_store(struct file *file, char __user *unused,
	size_t num, loff_t *pos)
{
	unsigned int fail_num = 0;

	clkinfo("clk_traverse test start!\n");
	fail_num = xr_clk_traverse_test();
	clkinfo("clk traverse test end, fail_num=%u!\n", fail_num);

	return 0;
}

static ssize_t clock_autotest_dvfs_store(struct file *filp, const char __user *ubuf,
	size_t cnt, loff_t *ppos)
{
	clkinfo("autotest_dvfs test start!\n");
	(void)xr_autotest_dvfs_test();
	clkinfo("autotest_dvfs test end!\n");

	return 1;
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
	if (byte_writen != cnt) {
		clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	rate = second_param_parse(clk_name);
	if (!rate) {
		clkerr("input rate err, max_rate must not be zero!\n");
		ret = -EINVAL;
		goto err_rate;
	}
	/*
	 * Check if we have such a clock in the clk_hw_debug_list list.
	 * if exist, set max_rate=min_rate=req_rate to lock this clock rate.
	 */
	mutex_lock(&clk_debug_lock);
	list_for_each_entry(dclk, &clk_hw_debug_list, list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			req_rate = clk_round_rate(chw->clk, rate);
			ret = clk_set_max_rate(chw->clk, req_rate);
			if (ret) {
				clkerr("%s set max_rate fail,ret=%d\n", clk_name, ret);
				goto out;
			}
			clkinfo("[%s] set max rate to [%lu]\n", clk_name, req_rate);
			goto out;
		}
	}
	/* if clk not in the clk_hw_debug_list list, clock name is error. */
	clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&clk_debug_lock);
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

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt) {
		clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';
	rate = second_param_parse(clk_name);

	/*
	 * Check if we have such a clock in the clk_hw_debug_list list.
	 * if exist, set min_rate=req_rate.
	 */
	mutex_lock(&clk_debug_lock);
	list_for_each_entry(dclk, &clk_hw_debug_list, list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			req_rate = clk_round_rate(chw->clk, rate);
			ret = clk_set_min_rate(chw->clk, req_rate);
			if (ret) {
				clkerr("%s set min_rate fail,ret=%d\n", clk_name, ret);
				goto out;
			}
			clkinfo("[%s] set min_rate to [%lu]\n", clk_name, rate);
			goto out;
		}
	}
	/* if clk not in the clk_hw_debug_list list, clock name is error. */
	clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&clk_debug_lock);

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

	byte_writen = simple_write_to_buffer(clk_name, CLK_INPUT_MAX_NUM,
					&buff_pos, ubuf, cnt);
	if (byte_writen != cnt) {
		clkerr("copy frome user fail, byte_writen = %zd\n", byte_writen);
		return -ENOMEM;
	}
	clk_name[byte_writen - 1] = '\0';

	ret = third_param_parse(clk_name, req_rate);
	if (ret)
		return ret;

	if (req_rate[1] == 0) {
		clkerr("max_rate must not be zero!\n");
		return -EINVAL;
	}

	if (req_rate[0] > req_rate[1]) {
		clkerr("Input error,min_rate must be less than or equal to max_rate\n");
		return -EINVAL;
	}

	/*
	 * Check if we have such a clock in the clk_hw_debug_list list.
	 * if exist, set min and max rate,req[0]=min_rate,req[1]=max_rate.
	 */
	mutex_lock(&clk_debug_lock);
	list_for_each_entry(dclk, &clk_hw_debug_list, list) {
		chw = dclk->clk_hw;
		if (IS_ERR_OR_NULL(chw))
			continue;
		if (strncmp(clk_hw_get_name(chw), clk_name, byte_writen) == 0) {
			min_rate = clk_round_rate(chw->clk, req_rate[0]);
			max_rate = clk_round_rate(chw->clk, req_rate[1]);
			ret = clk_set_rate_range(chw->clk, min_rate, max_rate);
			if (ret) {
				clkerr("%s set rate range fail,ret=%d\n", clk_name, ret);
				goto out;
			}
			clkinfo("[%s] set rate range to [%lu, %lu]\n", clk_name, min_rate, max_rate);
			goto out;
		}
	}
	/* if clk not in the clk_hw_debug_list list, clock name is error. */
	clkerr("clk name error!\n\n");
	ret = -EINVAL;

out:
	mutex_unlock(&clk_debug_lock);

	return ret < 0 ? (-EINVAL) : cnt;
}


static int clock_store_open(struct inode *inode, struct file *filp)
{
	filp->private_data = inode->i_private;
	return 0;
}

static const struct file_operations clock_traverse_fops = {
	.open = clock_store_open,
	.read = clk_traverse_store,
};

#define MODULE_STORE_DEFINE(func_name)                                  \
	static const struct file_operations func_name##_fops = {        \
	.open           = clock_store_open,                             \
	.write          = func_name##_store,                            \
}

MODULE_STORE_DEFINE(clock_enable);
MODULE_STORE_DEFINE(clock_disable);
MODULE_STORE_DEFINE(clock_getrate);
MODULE_STORE_DEFINE(clock_setrate);
MODULE_STORE_DEFINE(clock_leaf);
MODULE_STORE_DEFINE(clock_set_max_rate);
MODULE_STORE_DEFINE(clock_set_min_rate);
MODULE_STORE_DEFINE(clock_set_rate_range);
MODULE_STORE_DEFINE(clock_autotest_dvfs);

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
	debugfs_create_file("get_path", PRIV_MODE, pdentry, NULL,
		&clock_leaf_fops);
	debugfs_create_file("traverse", PRIV_MODE, pdentry, NULL,
		&clock_traverse_fops);
	debugfs_create_file("autotest_dvfs", PRIV_MODE, pdentry, NULL,
		&clock_autotest_dvfs_fops);
	debugfs_create_file("min_rate", PRIV_MODE, pdentry, NULL,
		&clock_set_min_rate_fops);
	debugfs_create_file("max_rate", PRIV_MODE, pdentry, NULL,
		&clock_set_max_rate_fops);
	debugfs_create_file("rate_range", PRIV_MODE, pdentry, NULL,
		&clock_set_rate_range_fops);
}

static struct dentry *clock;
static struct dentry *test_one_clock;

int xring_clk_debug_init(void)
{
	struct dentry *pdentry = NULL;

	if (!IS_ENABLED(CONFIG_XRING_CLK_DEBUG))
		return 0;

	clk_trace_init();

	clock = debugfs_create_dir("clock", NULL);
	if (!clock)
		goto err_clk;

	test_one_clock = debugfs_create_dir("test_one_clock", clock);
	if (!test_one_clock)
		goto err_test_one_clk;

	pdentry = test_one_clock;
	create_test_one_clock_file(pdentry);

	return 0;
err_test_one_clk:
	debugfs_remove_recursive(clock);
err_clk:
	return -ENOENT;
}
EXPORT_SYMBOL_GPL(xring_clk_debug_init);

void xring_clk_debug_exit(void)
{
	debugfs_remove_recursive(clock);
}
EXPORT_SYMBOL_GPL(xring_clk_debug_exit);
