// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "lbmnt: " fmt

#include <linux/device.h>
#include <linux/kstrtox.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/sysfs.h>
#include <linux/arm-smccc.h>
#include <linux/types.h>
#include <linux/hrtimer.h>
#include <linux/version.h>
#include <bl31_smc_id.h>

#define CREATE_TRACE_POINTS
#include "trace_lbmnt.h"

#define PARTID_MAX		7
#define PARTID_NUM		(PARTID_MAX + 1)
#define LAT_INTVL_MAX		20 //ms
#define BW_INTVL_MAX		31 //ms
#define BW_HIST_WIN_MAX		BW_INTVL_MAX
#define BW_HIST_WIN_DEFAULT	2 //ms
#define MBW_INTVL_MAX		1003 //ms
#define CPU_CNT_PER_NODE	2

#define BW_NODE_CNT	2
#define BW_CNT_NUM	4
#define HIST_GRP_NUM	4

struct lbmnt_info {
	struct mutex lock;
	struct hrtimer lat_timer;
	struct hrtimer bw_timer;
	struct hrtimer mbw_timer;
	int enable;
	u32 lat_timer_enable;
	u32 lat_intvl;
	u32 bw_timer_enable;
	u32 bw_intvl;
	u32 bw_hist_win;
	u32 mbw_timer_enable;
	u32 mbw_intvl;
	u32 cores;
	u32 partids;
	u32 evict;
	u32 cpu_cnt;
	u32 cme_cnt;
};

struct lat_node {
	u32 base;
	void __iomem *base_addr;
	u32 cores[CPU_CNT_PER_NODE];
};

struct lat_attrs {
	struct lat_node *node;
	u32 node_len;
	u32 mem_len;
	u32 data_clr_off;
	u32 lat_sum_off;
	u32 req_sum_off;
	u32 hist_grpA_num_off;
	u32 hist_grpB_num_off;
	u32 hist_grpC_num_off;
	u32 hist_grpD_num_off;
};

struct bw_attrs {
	u32 base[BW_NODE_CNT];
	void __iomem *base_addr[BW_NODE_CNT];
	u32 mem_len;
	u32 data_clr_off;
	u32 hist_grp_off[HIST_GRP_NUM];
	u32 bw_sum_byte_off[BW_CNT_NUM];
};

struct mbw_attrs {
	u32 base;
	void __iomem *base_addr;
	u32 mem_len;
	u32 data_clr_off;
	u32 wait_cycle_sum_off[PARTID_NUM];
	u32 req_gnt_sum_off[PARTID_NUM];
};

struct lbmnt_attrs {
	struct lat_attrs lat;
	struct bw_attrs bw;
	struct mbw_attrs mbw;
};

static struct lbmnt_info g_lbmnt_info = {
	.lat_intvl = LAT_INTVL_MAX,
	.bw_intvl = BW_INTVL_MAX,
	.mbw_intvl = MBW_INTVL_MAX,
	.bw_hist_win = BW_HIST_WIN_DEFAULT,
	.partids = (1 << PARTID_NUM) - 1,
};
static struct lbmnt_attrs g_lbmnt_attrs;

static int lbmnt_config_reset(void)
{
	struct arm_smccc_res res = {0};
	struct lbmnt_info *info = &g_lbmnt_info;
	struct hrtimer *lat_timer = &info->lat_timer;
	struct hrtimer *bw_timer = &info->bw_timer;
	struct hrtimer *mbw_timer = &info->mbw_timer;
	ktime_t intvl;
	int ret = 0;

	/* stop lat timer first*/
	if (info->lat_timer_enable) {
		ret = hrtimer_cancel(lat_timer);
		if (ret < 0) {
			pr_err("hrtimer cancel failed, ret: %d\n", ret);
			goto out;
		}
	}
	/* stop bw timer first*/
	if (info->bw_timer_enable) {
		ret = hrtimer_cancel(bw_timer);
		if (ret < 0) {
			pr_err("hrtimer cancel failed, ret: %d\n", ret);
			goto out;
		}
	}
	/* stop mbw timer first*/
	if (info->mbw_timer_enable) {
		ret = hrtimer_cancel(mbw_timer);
		if (ret < 0) {
			pr_err("hrtimer cancel failed, ret: %d\n", ret);
			goto out;
		}
	}

	arm_smccc_smc(FID_BL31_LBMNT_CONFIG, info->enable, info->cores,
		      info->partids, ((info->bw_hist_win << 1) & info->evict),
		      0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_err("lbmnt config reset failed, ret=0x%lx!\n", res.a0);
		ret = -EINVAL;
		goto out;
	}

	if (info->enable) {
		/* lat timer start */
		intvl = ms_to_ktime(info->lat_intvl);
		hrtimer_start(lat_timer, intvl, HRTIMER_MODE_REL);
		info->lat_timer_enable = true;
		/* bw timer start */
		intvl = ms_to_ktime(info->bw_intvl);
		hrtimer_start(bw_timer, intvl, HRTIMER_MODE_REL);
		info->bw_timer_enable = true;
		/* mbw timer start */
		intvl = ms_to_ktime(info->mbw_intvl);
		hrtimer_start(mbw_timer, intvl, HRTIMER_MODE_REL);
		info->mbw_timer_enable = true;
	}
out:
	return ret;
}

#define SYS_SHOW(name)	\
static ssize_t name##_show(struct device *dev,\
			   struct device_attribute *attr,\
			   char *buf)\
{\
	return scnprintf(buf, PAGE_SIZE, "%s:\t0x%x\n", #name, g_lbmnt_info.name);\
}

SYS_SHOW(enable)
SYS_SHOW(evict)
SYS_SHOW(lat_intvl)
SYS_SHOW(bw_intvl)
SYS_SHOW(bw_hist_win)
SYS_SHOW(mbw_intvl)
SYS_SHOW(cores)
SYS_SHOW(partids)

static bool do_paras_check(char *name, u32 value)
{
	u32 max_val;

	if (strcmp(name, "cores") == 0) {
		max_val = ((1 << (g_lbmnt_info.cpu_cnt + g_lbmnt_info.cme_cnt)) - 1);
	} else if (strcmp(name, "lat_intvl") == 0) {
		max_val = LAT_INTVL_MAX;
	} else if (strcmp(name, "bw_intvl") == 0) {
		max_val = BW_INTVL_MAX;
	} else if (strcmp(name, "bw_hist_win") == 0) {
		max_val = BW_HIST_WIN_MAX;
	} else if (strcmp(name, "mbw_intvl") == 0) {
		max_val = MBW_INTVL_MAX;
	} else if (strcmp(name, "partids") == 0) {
		max_val = (1 << PARTID_NUM) - 1;
	} else if (strcmp(name, "enable") == 0) {
		max_val = 1;
	} else if (strcmp(name, "evict") == 0) {
		max_val = 1;
	} else {
		pr_err("invalid sys name:%s\n", name);
		return false;
	}

	if (value > max_val) {
		pr_err("invalid value[%u] for %s, shoud be in the range (0, %d]\n",
			value, name, max_val);
		return false;
	}

	return true;
}

#define SYS_STORE(name) \
static ssize_t name##_store(struct device *dev,\
			    struct device_attribute *attr,\
			    const char *buf,\
			    size_t count)\
{\
	unsigned int value;\
	unsigned int old_value;\
	int ret = 0;\
	if (kstrtouint(buf, 0, &value) != 0) {\
		dev_err(dev, "parse %s failed\n", #name);\
		return -EINVAL;\
	} \
	if (!do_paras_check(#name, value))\
		return -EINVAL;\
	mutex_lock(&g_lbmnt_info.lock);\
	if (g_lbmnt_info.name != value) {\
		old_value = g_lbmnt_info.name;\
		g_lbmnt_info.name = value;\
		ret = lbmnt_config_reset();\
		if (ret < 0)\
			g_lbmnt_info.name = old_value;\
	} \
	mutex_unlock(&g_lbmnt_info.lock);\
	return ret < 0 ? ret : count;\
}

SYS_STORE(enable)
SYS_STORE(evict)
SYS_STORE(lat_intvl)
SYS_STORE(bw_intvl)
SYS_STORE(bw_hist_win)
SYS_STORE(mbw_intvl)
SYS_STORE(cores)
SYS_STORE(partids)

#define NODE_MODE_RW	0640
static DEVICE_ATTR(enable, NODE_MODE_RW,
		   enable_show, enable_store);
static DEVICE_ATTR(evict, NODE_MODE_RW,
		   evict_show, evict_store);
static DEVICE_ATTR(lat_intvl, NODE_MODE_RW,
		   lat_intvl_show, lat_intvl_store);
static DEVICE_ATTR(bw_intvl, NODE_MODE_RW,
		   bw_intvl_show, bw_intvl_store);
static DEVICE_ATTR(bw_hist_win, NODE_MODE_RW,
		   bw_hist_win_show, bw_hist_win_store);
static DEVICE_ATTR(mbw_intvl, NODE_MODE_RW,
		   mbw_intvl_show, mbw_intvl_store);
static DEVICE_ATTR(cores, NODE_MODE_RW, cores_show, cores_store);
static DEVICE_ATTR(partids, NODE_MODE_RW, partids_show, partids_store);

static struct attribute *lbmnt_attrs[] = {
	&dev_attr_enable.attr,
	&dev_attr_evict.attr,
	&dev_attr_lat_intvl.attr,
	&dev_attr_bw_intvl.attr,
	&dev_attr_bw_hist_win.attr,
	&dev_attr_mbw_intvl.attr,
	&dev_attr_cores.attr,
	&dev_attr_partids.attr,
	NULL,
};

static struct attribute_group lbmnt_attr_group = {
	.attrs = lbmnt_attrs,
};

#define LAT_MAX		0x800000
static void read_lat_stats(void)
{
	struct lat_attrs *lat = &g_lbmnt_attrs.lat;
	struct lbmnt_info *info = &g_lbmnt_info;
	u32 lat_sum, tx_sum, lat_avg;
	u32 hist_grpA_num, hist_grpB_num;
	u32 hist_grpC_num, hist_grpD_num;
	u32 valid_cnt = 0;

	for (u32 i = 0; i < lat->node_len; i++) {
		u32 core_bits = 0;

		for (u32 j = 0; j < CPU_CNT_PER_NODE; j++) {
			if (info->cores & (1 << lat->node[i].cores[j])) {
				if (core_bits != 0) {
					core_bits |= (1 << lat->node[i].cores[j]);
					continue;
				}
				core_bits |= (1 << lat->node[i].cores[j]);
				lat_sum = readl(lat->node[i].base_addr + lat->lat_sum_off);
				tx_sum = readl(lat->node[i].base_addr + lat->req_sum_off);
				hist_grpA_num = readl(lat->node[i].base_addr + lat->hist_grpA_num_off);
				hist_grpB_num = readl(lat->node[i].base_addr + lat->hist_grpB_num_off);
				hist_grpC_num = readl(lat->node[i].base_addr + lat->hist_grpC_num_off);
				hist_grpD_num = readl(lat->node[i].base_addr + lat->hist_grpD_num_off);
				/* handle the latency potential overflow */
				valid_cnt = tx_sum - 2 * hist_grpD_num;
				if (valid_cnt != 0)
					lat_avg = (lat_sum - hist_grpD_num * LAT_MAX) / (tx_sum - 2 * hist_grpD_num);
				else
					lat_avg = 0;
			}
		}
		/* do lat stats clear */
		writel(0x3, lat->node[i].base_addr + lat->data_clr_off);
		if (core_bits)
			trace_lbmnt_lat_stats(core_bits, lat_sum, tx_sum,
					      lat_avg, hist_grpA_num,
					      hist_grpB_num, hist_grpC_num,
					      hist_grpD_num);
	}
}

static void read_bw_stats(void)
{
	struct bw_attrs *bw = &g_lbmnt_attrs.bw;
	u32 bw_cnt = 0;
	u32 hist_grp_cnt[HIST_GRP_NUM] = {0};
	u32 i, j;

	for (i = 0; i < BW_NODE_CNT; i++) {
		void __iomem *addr = bw->base_addr[i];

		for (j = 0; j < BW_CNT_NUM; j++)
			bw_cnt += readl(addr + bw->bw_sum_byte_off[j]);
		for (j = 0; j < HIST_GRP_NUM; j++)
			hist_grp_cnt[j] += readl(addr + bw->hist_grp_off[j]);
		/* do bw stats clear */
		writel(0x1, addr + bw->data_clr_off);
		trace_lbmnt_bw_stats(i, bw_cnt, hist_grp_cnt[0], hist_grp_cnt[1],
				     hist_grp_cnt[2], hist_grp_cnt[3]);
		bw_cnt = 0;
		memset(hist_grp_cnt, 0, sizeof(hist_grp_cnt));
	}
}

static void read_mbw_stats(void)
{
	struct mbw_attrs *mbw = &g_lbmnt_attrs.mbw;
	u32 wait_cycle_sum_cnt[PARTID_NUM] = {0};
	u32 req_gnt_sum_cnt[PARTID_NUM] = {0};
	u32 idx;

	for (idx = 0; idx < PARTID_NUM; idx++)
		wait_cycle_sum_cnt[idx] = readl(mbw->base_addr + mbw->wait_cycle_sum_off[idx]);
	for (idx = 0; idx < PARTID_NUM; idx++)
		req_gnt_sum_cnt[idx] = readl(mbw->base_addr + mbw->req_gnt_sum_off[idx]);

	/* do mbw stats clear */
	writel(0x1, mbw->base_addr + mbw->data_clr_off);
	for (idx = 0; idx < PARTID_NUM; idx++) {
		if (g_lbmnt_info.partids & (1 << idx))
			trace_lbmnt_mbw_stats(idx, wait_cycle_sum_cnt[idx], req_gnt_sum_cnt[idx]);
	}
}

static enum hrtimer_restart lat_hrtimer_callback(struct hrtimer *timer)
{
	ktime_t intvl;
	struct lbmnt_info *info = &g_lbmnt_info;

	if (!g_lbmnt_info.enable)
		return HRTIMER_NORESTART;

	read_lat_stats();
	intvl = ms_to_ktime(info->lat_intvl);
	hrtimer_forward_now(timer, intvl);

	return HRTIMER_RESTART;
}

static enum hrtimer_restart bw_hrtimer_callback(struct hrtimer *timer)
{
	ktime_t intvl;
	struct lbmnt_info *info = &g_lbmnt_info;

	if (!g_lbmnt_info.enable)
		return HRTIMER_NORESTART;

	read_bw_stats();
	intvl = ms_to_ktime(info->bw_intvl);
	hrtimer_forward_now(timer, intvl);

	return HRTIMER_RESTART;
}

static enum hrtimer_restart mbw_hrtimer_callback(struct hrtimer *timer)
{
	ktime_t intvl;
	struct lbmnt_info *info = &g_lbmnt_info;

	if (!g_lbmnt_info.enable)
		return HRTIMER_NORESTART;

	read_mbw_stats();
	intvl = ms_to_ktime(info->mbw_intvl);
	hrtimer_forward_now(timer, intvl);

	return HRTIMER_RESTART;
}

static int lat_dst_parse(struct device_node *np)
{
	struct device_node *node_map_np;
	struct device_node *child_np;
	struct lat_attrs *lat = &g_lbmnt_attrs.lat;
	struct lat_node *addr = NULL;
	u32 node_cnt;
	int ret = 0;

	node_map_np = of_find_node_by_name(np, "node-map");
	if (node_map_np == NULL) {
		pr_err("failed to get node-map node\n");
		return -EINVAL;
	}

	node_cnt = of_get_available_child_count(node_map_np);
	if (node_cnt == 0) {
		pr_err("node-map node is empty\n");
		return -EINVAL;
	}
	addr = kzalloc(sizeof(struct lat_node) * node_cnt, GFP_KERNEL);
	if (addr == NULL)
		return -ENOMEM;

	lat->node = addr;
	lat->node_len = node_cnt;
	for_each_child_of_node(node_map_np, child_np) {
		ret = of_property_read_u32(child_np, "base", &addr->base);
		if (ret) {
			pr_err("read node base failed\n");
			of_node_put(child_np);
			goto out;
		}
		ret = of_property_read_u32_array(child_np, "cpus",
						 addr->cores, CPU_CNT_PER_NODE);
		if (ret) {
			pr_err("read node cpus failed\n");
			of_node_put(child_np);
			goto out;
		}
		addr++;
	}
	of_node_put(child_np);

	ret = of_property_read_u32(np, "mem_len", &lat->mem_len);
	if (ret) {
		pr_err("read node mem len failed\n");
		goto out;
	}
	ret = of_property_read_u32(np, "data_clr_off", &lat->data_clr_off);
	if (ret) {
		pr_err("read lat data clr off failed\n");
		goto out;
	}
	ret = of_property_read_u32(np, "lat_sum_off", &lat->lat_sum_off);
	if (ret) {
		pr_err("read lat sum off failed\n");
		goto out;
	}
	ret = of_property_read_u32(np, "tx_sum_off", &lat->req_sum_off);
	if (ret) {
		pr_err("read tx sum off failed\n");
		goto out;
	}
	ret = of_property_read_u32(np, "hist_grpA_num_off", &lat->hist_grpA_num_off);
	if (ret) {
		pr_err("read hist grpA num off failed\n");
		goto out;
	}
	ret = of_property_read_u32(np, "hist_grpB_num_off", &lat->hist_grpB_num_off);
	if (ret) {
		pr_err("read hist grpB num off failed\n");
		goto out;
	}
	ret = of_property_read_u32(np, "hist_grpC_num_off", &lat->hist_grpC_num_off);
	if (ret) {
		pr_err("read hist grpC num off failed\n");
		goto out;
	}
	ret = of_property_read_u32(np, "hist_grpD_num_off", &lat->hist_grpD_num_off);
	if (ret) {
		pr_err("read hist grpD num off failed\n");
		goto out;
	}

	return 0;
out:
	kfree(lat->node);
	lat->node = NULL;
	lat->node_len = 0;
	return ret;
}

static int bw_dst_parse(struct device_node *np)
{
	struct bw_attrs *bw = &g_lbmnt_attrs.bw;
	int ret = 0;

	ret = of_property_read_u32_array(np, "base", bw->base, BW_NODE_CNT);
	if (ret) {
		pr_err("read bw base failed\n");
		return -EINVAL;
	}
	ret = of_property_read_u32(np, "mem_len", &bw->mem_len);
	if (ret) {
		pr_err("read bw mem len failed\n");
		return -EINVAL;
	}
	ret = of_property_read_u32(np, "data_clr_off", &bw->data_clr_off);
	if (ret) {
		pr_err("read bw data clr off failed\n");
		return -EINVAL;
	}
	ret = of_property_read_u32_array(np, "hist_grp_off", bw->hist_grp_off, HIST_GRP_NUM);
	if (ret) {
		pr_err("read bw hist grp off failed\n");
		return -EINVAL;
	}
	ret = of_property_read_u32_array(np, "bw_cnt_off", bw->bw_sum_byte_off, BW_CNT_NUM);
	if (ret) {
		pr_err("read bw cnt off failed\n");
		return -EINVAL;
	}

	return 0;
}

static int mbw_dst_parse(struct device_node *np)
{
	struct mbw_attrs *mbw = &g_lbmnt_attrs.mbw;
	int ret = 0;

	ret = of_property_read_u32(np, "base", &mbw->base);
	if (ret) {
		pr_err("read mbw base failed\n");
		return -EINVAL;
	}
	ret = of_property_read_u32(np, "mem_len", &mbw->mem_len);
	if (ret) {
		pr_err("read mbw mem len failed\n");
		return -EINVAL;
	}
	ret = of_property_read_u32(np, "data_clr_off", &mbw->data_clr_off);
	if (ret) {
		pr_err("read mbw data clr off failed\n");
		return -EINVAL;
	}
	ret = of_property_read_u32_array(np, "req_cnt_off",
					 mbw->wait_cycle_sum_off, PARTID_NUM);
	if (ret) {
		pr_err("read mbw req cnt off failed\n");
		return -EINVAL;
	}
	ret = of_property_read_u32_array(np, "gnt_cnt_off",
					 mbw->req_gnt_sum_off, PARTID_NUM);
	if (ret) {
		pr_err("read bw cnt off failed\n");
		return -EINVAL;
	}

	return 0;
}

static int lbmnt_dts_parse(struct device_node *np)
{
	struct device_node *child_np;
	int ret;

	child_np = of_find_node_by_name(np, "lat");
	if (child_np == NULL) {
		pr_err("failed to get latency node\n");
		return -EINVAL;
	}
	ret = lat_dst_parse(child_np);
	if (ret < 0) {
		pr_err("failed to parse lat node\n");
		return -EINVAL;
	}
	of_node_put(child_np);

	child_np = of_find_node_by_name(np, "bw");
	if (child_np == NULL) {
		pr_err("failed to get bandwidth node\n");
		return -EINVAL;
	}
	ret = bw_dst_parse(child_np);
	if (ret < 0) {
		pr_err("failed to parse bw node\n");
		return -EINVAL;
	}
	of_node_put(child_np);

	child_np = of_find_node_by_name(np, "mbw");
	if (child_np == NULL) {
		pr_err("failed to get bandwidth node\n");
		return -EINVAL;
	}
	ret = mbw_dst_parse(child_np);
	if (ret < 0) {
		pr_err("failed to parse mbw node\n");
		return -EINVAL;
	}
	of_node_put(child_np);

	return 0;
}

static int lbmnt_mem_ioremap(void)
{
	struct lat_attrs *lat = &g_lbmnt_attrs.lat;
	struct bw_attrs *bw = &g_lbmnt_attrs.bw;
	struct mbw_attrs *mbw = &g_lbmnt_attrs.mbw;
	u32 idx;

	for (idx = 0; idx < lat->node_len; idx++) {
		lat->node[idx].base_addr = ioremap(lat->node[idx].base, lat->mem_len);
		if (lat->node[idx].base_addr == NULL) {
			pr_err("lat ioremap failed\n");
			return -EINVAL;
		}
	}

	for (idx = 0; idx < BW_NODE_CNT; idx++) {
		bw->base_addr[idx] = ioremap(bw->base[idx], bw->mem_len);
		if (bw->base_addr[idx] == NULL) {
			pr_err("bw ioremap failed\n");
			return -EINVAL;
		}
	}

	mbw->base_addr = ioremap(mbw->base, mbw->mem_len);
	return 0;
}

static int lbmnt_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct device_node *root_node, *child;
	struct lbmnt_info *info = &g_lbmnt_info;
	u32 cnt = 0;
	int ret;

	mutex_init(&info->lock);
	root_node = of_find_node_by_path("/");
	if (!root_node)
		return -EINVAL;

	for_each_child_of_node(root_node, child) {
		if (strcmp(child->name, "cme") == 0)
			cnt++;
	}
	of_node_put(root_node);
	info->cme_cnt = cnt;
	info->cpu_cnt = num_possible_cpus();

	ret = lbmnt_dts_parse(dev->of_node);
	if (ret < 0)
		return -EINVAL;

	ret = lbmnt_mem_ioremap();
	if (ret < 0)
		return -EINVAL;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	hrtimer_init(&info->lat_timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	info->lat_timer.function = lat_hrtimer_callback;
	info->lat_timer_enable = false;

	hrtimer_init(&info->bw_timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	info->bw_timer.function = bw_hrtimer_callback;
	info->bw_timer_enable = false;

	hrtimer_init(&info->mbw_timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	info->mbw_timer.function = mbw_hrtimer_callback;
	info->mbw_timer_enable = false;
#else
	hrtimer_setup(&info->lat_timer, lat_hrtimer_callback, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	hrtimer_setup(&info->bw_timer, bw_hrtimer_callback, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	hrtimer_setup(&info->mbw_timer, mbw_hrtimer_callback, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
#endif

	(void)sysfs_create_group(&dev->kobj, &lbmnt_attr_group);
	return 0;
}

static const struct of_device_id match_table[] = {
	{
		.compatible = "xring,lbmnt",
	},
	{},
};

static struct platform_driver g_lbmnt_driver = {
	.probe = lbmnt_probe,
	.driver = {
		.name = "lbmnt",
		.owner = THIS_MODULE,
		.of_match_table = match_table,
	},
};

static int __init lbmnt_init(void)
{
	return platform_driver_register(&g_lbmnt_driver);
}
module_init(lbmnt_init);

MODULE_AUTHOR("Shaohua Fan <fanshaohua@xiaomi.com>");
MODULE_DESCRIPTION("XRing Lbmnt Driver");
MODULE_LICENSE("GPL v2");
