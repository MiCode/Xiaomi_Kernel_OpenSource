// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#define pr_fmt(fmt)     "[xr_dfx][noc]:%s:%d " fmt, __func__, __LINE__

#include <linux/module.h>
#include <linux/io.h>
#include <linux/platform_device.h>
#include <linux/err.h>
#include <linux/debugfs.h>
#include <linux/log2.h>
#include <linux/of.h>

/* platform include */

/* public include */

/* internel include */
#include "noc.h"
#include "noc_plat.h"
#include "noc_trace.h"

enum {
	NOC_BUS_INIT_ID = 0,
	NOC_BUS_TARG_ID,
	NOC_BUS_SUB_ID,
};

static struct dentry *g_nocdebug_dir;

static int noc_trace_get_index(enum noc_trace_id trace_id)
{
	int i;
	struct noc_dev *noc_dev = get_noc();

	for (i = 0; i < noc_dev->noc_trace_bus_count; i++) {
		if (trace_id == noc_dev->noc_trace_bus[i].noc_trace_id)
			return i;
	}

	return -EINVAL;
}

int noc_trace(enum noc_trace_id trace_id, u32 port_id, bool payload_flags, bool traceen)
{
	int index;
	u32 val;
	struct noc_dev *noc_dev = get_noc();
	struct noc_tracer *noc_trace_bus = NULL;
	void __iomem *trace_port_regs = NULL;

	if (!noc_dev)
		return -ENODEV;

	if (!noc_dev->noc_trace_bus_count || !noc_dev->noc_trace_bus)
		return -ENODEV;

	index = noc_trace_get_index(trace_id);
	if (index < 0) {
		pr_err("un-support noc trace-id %d\n", trace_id);
		return -EINVAL;
	}
	noc_trace_bus = &noc_dev->noc_trace_bus[index];

	if (port_id >= noc_trace_bus->noc_bus_ports) {
		pr_err("noc trace-id %d un-support port %d\n", trace_id, port_id);
		return -EINVAL;
	}

	trace_port_regs = noc_trace_bus->regs;
	trace_port_regs += noc_trace_bus->ports_phys_offset;
	trace_port_regs += noc_trace_bus->ports_phys_size * port_id;

	pr_info("noc trace-id 0x%x, port offset 0x%x\n", trace_id,
				noc_trace_bus->ports_phys_offset +
				noc_trace_bus->ports_phys_size * port_id);

	/* set -1 to filterlut */
	writel(FILTERLUT_VAL, trace_port_regs + NOC_FILTERLUT);

	/* set 1 to globalen */
	val = readl(trace_port_regs + NOC_CFGCTL);
	val |= GLOBALEN;
	writel(val, trace_port_regs + NOC_CFGCTL);

	/* set 0 to routeidmask */
	writel(ROUTEIDMASK_VAL, trace_port_regs + ROUTEIDMASK);

	/* set 0x3f to windowsize */
	writel(WINDOWSIZE_VAL, trace_port_regs + WINDOWSIZE);

	/* set 0xf to opc */
	writel(OPC_VAL, trace_port_regs + OPC);

	/* set 0x3 to status */
	writel(STATUS_VAL, trace_port_regs + STATUS);

	/* set 0xf to length */
	writel(LENGTH_VAL, trace_port_regs + LENGTH);

	/* set 0x0 to urgecy */
	writel(URGENCY_VAL, trace_port_regs + URGENCY);

	/* set 0x0 to usermid */
	writel(USERMID_VAL, trace_port_regs + USERMID);

	/* set 0x0 to usermask */
	writel(USERMASK_VAL, trace_port_regs + USERMASK);

	if (payload_flags) {
		val = readl(trace_port_regs + NOC_MAINCTL);
		val |= PAYLOADEN;
		writel(val, trace_port_regs + NOC_MAINCTL);
	}

	if (traceen) {
		val = readl(trace_port_regs + NOC_MAINCTL);
		val |= TRACEEN;
		writel(val, trace_port_regs + NOC_MAINCTL);
	} else {
		writel(TRACE_DISABLE, trace_port_regs + NOC_MAINCTL);
	}

	return 0;
}

int noc_atb(enum noc_trace_id trace_id, bool en)
{
	int index;
	u32 atb_offset;
	void __iomem *regs;
	struct noc_dev *noc_dev = get_noc();

	index = noc_trace_get_index(trace_id);
	if (index < 0) {
		pr_err("un-support noc trace-id %d\n", trace_id);
		return -EINVAL;
	}

	regs = noc_dev->noc_trace_bus[index].regs;
	atb_offset = noc_dev->noc_trace_bus[index].atb_phys_offset;

	writel(en, regs + atb_offset);

	return 0;
}

static inline u32 noc_get_bus_info_id(struct noc_dev *noc_dev, u32 route, u32 bus_id, u8 type)
{
	u32 id = 0;

	const struct noc_bus_info *noc_info;
	struct init_info_s *init_info = NULL;
	struct target_info_s *target_info = NULL;
	struct sub_info_s *sub_info = NULL;

	noc_info = get_bus_info(noc_dev->pdata);

	switch (type) {
	case NOC_BUS_INIT_ID:
		init_info = noc_info->init_info;
		id = (route & init_info[bus_id].init_mask)
					>> init_info[bus_id].init_shift;
		break;
	case NOC_BUS_TARG_ID:
		target_info = noc_info->target_info;
		id = (route & target_info[bus_id].target_mask)
					>> target_info[bus_id].target_shift;
		break;
	case NOC_BUS_SUB_ID:
		sub_info = noc_info->sub_info;
		id = (route & sub_info[bus_id].sub_mask)
					>> sub_info[bus_id].sub_shift;
		break;
	default:
		break;
	}

	return id;
}

static int noc_trace_filter(struct noc_dev *noc_dev,
				struct trace_filter_s *trace_filter,
				struct noc_tracer *noc_trace_bus)
{
	int val;
	long targ_addr = 0;
	u32 start_addr_l = 0;
	u32 start_addr_h = 0;
	u32 windows_size = 0;
	u32 bus_info_index = 0;

	struct routeid_s routeid = {0};

	const struct noc_bus_info *noc_info = get_bus_info(noc_dev->pdata);
	u32 bus_id_max = noc_info->max_info_size;

	void __iomem *trace_port_regs;
	u32 bus_id = noc_trace_bus->noc_bus_id;
	u32 routid_mask = noc_trace_bus->routeidmask;

	u32 port_id = trace_filter->port_id;
	u32 payload_flags = trace_filter->payload_flags;
	u32 routeid_base = trace_filter->routeid_base;

	if (bus_id >= bus_id_max) {
		dev_err(noc_dev->dev, "bus_id is out of range.\n");
		return -EINVAL;
	}

	if (port_id > noc_trace_bus->noc_bus_ports) {
		dev_err(noc_dev->dev, "bus trace %d port %d is out of range.\n",
						bus_id, port_id);
		return -EINVAL;
	}

	trace_port_regs = noc_trace_bus->regs;
	trace_port_regs += noc_trace_bus->ports_phys_offset;
	trace_port_regs += noc_trace_bus->ports_phys_size * port_id;

	/* parsing init_flow、targ_flow、targ_sub from routeid */
	routeid.init_id = noc_get_bus_info_id(noc_dev, routeid_base, bus_id, NOC_BUS_INIT_ID);
	routeid.target_id = noc_get_bus_info_id(noc_dev, routeid_base, bus_id, NOC_BUS_TARG_ID);
	routeid.sub_id = noc_get_bus_info_id(noc_dev, routeid_base, bus_id, NOC_BUS_SUB_ID);
	routeid.bus_info_max = noc_dev->bus_info_max;

	targ_addr = get_targ_addr(noc_dev, bus_id, &routeid, &bus_info_index);
	if (targ_addr < 0) {
		dev_err(noc_dev->dev, "get targ addr failed\n");
		return -EINVAL;
	}

	start_addr_l = trace_filter->start_addr - targ_addr;
	start_addr_h = trace_filter->start_addr >> ADDR_SHIFT;
	windows_size = ilog2(trace_filter->end_addr - trace_filter->start_addr);

	/* set 1 to globalen */
	val = readl(trace_port_regs + NOC_CFGCTL);
	val |= GLOBALEN;
	writel(val, trace_port_regs + NOC_CFGCTL);

	writel(FILTERLUT_FILTER_VAL, trace_port_regs + NOC_FILTERLUT);
	writel(routeid_base, trace_port_regs + ROUTEIDBASE);
	writel(routid_mask, trace_port_regs + ROUTEIDMASK);
	writel(start_addr_l, trace_port_regs + ADDRBASE_LOW);
	writel(windows_size, trace_port_regs + WINDOWSIZE);
	writel(start_addr_h, trace_port_regs + ADDRBASE_HIGH);
	writel(SE_BASE_VALUE, trace_port_regs + SE_BASE);
	writel(SE_MASK_VALUE, trace_port_regs + SE_MASK);
	writel(OPC_VAL, trace_port_regs + OPC);
	writel(STATUS_VAL, trace_port_regs + STATUS);
	writel(LENGTH_VAL, trace_port_regs + LENGTH);
	writel(URGENCY_VAL, trace_port_regs + URGENCY);
	writel(USERMID_VAL, trace_port_regs + USERMID);
	writel(USERMASK_VAL, trace_port_regs + USERMASK);

	if (payload_flags) {
		val = readl(trace_port_regs + NOC_MAINCTL);
		val |= PAYLOADEN;
		writel(val, trace_port_regs + NOC_MAINCTL);
	}

	val = readl(trace_port_regs + NOC_MAINCTL);
	val |= TRACEEN;
	writel(val, trace_port_regs + NOC_MAINCTL);

	pr_info("FILTERLUT_FILTER_VAL = 0x%x\n", readl(trace_port_regs + NOC_FILTERLUT));
	pr_info("routeid_base = 0x%x\n", readl(trace_port_regs + ROUTEIDBASE));
	pr_info("routeid_mask = 0x%x\n", readl(trace_port_regs + ROUTEIDMASK));
	pr_info("start_addr_l = 0x%x\n", readl(trace_port_regs + ADDRBASE_LOW));
	pr_info("windows_size = 0x%x\n", readl(trace_port_regs + WINDOWSIZE));
	pr_info("start_addr_h = 0x%x\n", readl(trace_port_regs + ADDRBASE_HIGH));
	pr_info("SE_BASE_VALUE = 0x%x\n", readl(trace_port_regs + SE_BASE));
	pr_info("SE_MASK_VALUE = 0x%x\n", readl(trace_port_regs + SE_MASK));
	pr_info("OPC_VAL = 0x%x\n", readl(trace_port_regs + OPC));
	pr_info("STATUS_VAL = 0x%x\n", readl(trace_port_regs + STATUS));
	pr_info("LENGTH_VAL = 0x%x\n", readl(trace_port_regs + LENGTH));
	pr_info("URGENCY_VAL = 0x%x\n", readl(trace_port_regs + URGENCY));
	pr_info("USERMID_VAL = 0x%x\n", readl(trace_port_regs + USERMID));
	pr_info("USERMASK_VAL = 0x%x\n", readl(trace_port_regs + USERMASK));

	return 0;
}

static ssize_t nocdata_write(struct file *file, const char __user *buf,
				size_t count, loff_t *ppos)
{
	int ret, index;
	struct noc_dev *noc_dev = get_noc();
	char kbuf[FILTER_LEN] = {0};
	struct trace_filter_s trace_filter = {0};
	u32 trace_id, port_id, payload_flags, routeid_base;
	u64 start_addr, end_addr;

	pr_info("[%s] ==> start, count = %d\n",  __func__, (u32)count);

	if (count > FILTER_LEN) {
		pr_err("count param is %d out of range\n", (u32)count);
		return -EINVAL;
	}

	ret = copy_from_user(kbuf, buf, count);
	if (ret) {
		pr_err("%s: writer error\n", __func__);
		return -EIO;
	}

	ret = sscanf(kbuf, "%x %x %x %x %llx %llx", &trace_id, &port_id,
			&payload_flags, &routeid_base, &start_addr, &end_addr);
	if (ret != TRACE_ARG_NUM) {
		pr_err("noc trace sscanf error\n");
		return -EINVAL;
	}

	pr_info("noc_filter : 0x%x 0x%x 0x%x 0x%x 0x%llx 0x%llx\n", trace_id, port_id,
		payload_flags, routeid_base, start_addr, end_addr);

	if (start_addr > end_addr) {
		pr_err("start_addr can't > end_addr\n");
		return -EINVAL;
	}

	if (end_addr > noc_dev->ddr_max) {
		pr_err("addr can't over DDR_MAX\n");
		return -EINVAL;
	}

	index = noc_trace_get_index(trace_id);
	if (index < 0) {
		pr_err("un-support noc trace-id %d\n", trace_id);
		return -EINVAL;
	}

	trace_filter.trace_id = trace_id;
	trace_filter.port_id = port_id;
	trace_filter.payload_flags = payload_flags;
	trace_filter.routeid_base = routeid_base;
	trace_filter.start_addr = start_addr;
	trace_filter.end_addr = end_addr;

	noc_trace_filter(noc_dev,
			&trace_filter, &noc_dev->noc_trace_bus[index]);

	return count;
}

static const struct file_operations nocdata_fops = {
	.write = nocdata_write,
};

static int noc_trace_parse_regs(struct noc_dev *noc_dev)
{
	int i;
	struct noc_tracer *trace_bus;

	if (!noc_dev || !noc_dev->noc_trace_bus_count)
		return -EINVAL;

	for (i = 0; i < noc_dev->noc_trace_bus_count; i++) {
		trace_bus = &noc_dev->noc_trace_bus[i];

		trace_bus->regs = devm_ioremap(noc_dev->dev,
						trace_bus->phys, trace_bus->phys_size);
		if (!trace_bus->regs) {
			dev_err(noc_dev->dev, "trace-id %d, bus-id %d regs ioremap fail\n",
						trace_bus->noc_trace_id, trace_bus->noc_bus_id);
			goto ioremap_fail;
		}

		pr_info("register new trace-id %d, bus-id %d\n", trace_bus->noc_trace_id, trace_bus->noc_bus_id);
	}

	return 0;

ioremap_fail:
	for (; i >= 0; i--) {
		trace_bus = &noc_dev->noc_trace_bus[i];
		if (trace_bus->regs) {
			devm_iounmap(noc_dev->dev, trace_bus->regs);
			trace_bus->regs = NULL;
		}
		dev_info(noc_dev->dev, "unregister trace-id %d, bus-id %d\n",
				trace_bus->noc_trace_id, trace_bus->noc_bus_id);
	}

	return -ENOMEM;
}

static int noc_trace_dt_parse_bus_cnt(struct noc_dev *noc_dev)
{
	int trace_bus_count;
	struct device_node *np = NULL;

	np = noc_dev->dev->of_node;
	if (!np) {
		pr_err("invalid device node\n");
		goto err;
	}

	trace_bus_count = of_property_count_u32_elems(np, "trace-bus-ids");
	if (trace_bus_count <= 0) {
		dev_err(noc_dev->dev, "no noc-bus support trace\n");
		goto err;
	}

	return trace_bus_count;

err:
	return -EINVAL;
}

static int noc_trace_parse_dt_bus_info(struct noc_dev *noc_dev,
				struct noc_tracer *noc_trace_bus, u32 bus_count)
{
	int ret = 0, i;
	struct device_node *np = NULL;

	u32 trace_id[MAX_TRACE_NUM] = {0};
	u32 trace_bus_id[MAX_TRACE_NUM] = {0};
	u32 trace_bus_routeidmask[MAX_TRACE_NUM] = {0};
	u32 trace_bus_phys[MAX_TRACE_NUM] = {0};
	u32 trace_bus_phys_size[MAX_TRACE_NUM] = {0};
	u32 atb_phys_offset[MAX_TRACE_NUM] = {0};
	u32 trace_bus_ports[MAX_TRACE_NUM] = {0};
	u32 ports_phys_offset[MAX_TRACE_NUM] = {0};
	u32 ports_phys_size[MAX_TRACE_NUM] = {0};

	np = noc_dev->dev->of_node;
	if (!np) {
		pr_err("invalid device node\n");
		return -EINVAL;
	}

	if (!noc_trace_bus || !bus_count)
		return -EINVAL;

	ret = of_property_read_u32_array(np, "trace-ids",
					&trace_id[0], bus_count);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to get trace-bus-map\n");
		goto out;
	}

	ret = of_property_read_u32_array(np, "trace-bus-ids",
					&trace_bus_id[0], bus_count);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to get trace-bus-ids\n");
		goto out;
	}

	ret = of_property_read_u32_array(np, "trace-bus-routeidmask",
					&trace_bus_routeidmask[0], bus_count);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to get trace-bus-routeidmask\n");
		goto out;
	}

	ret = of_property_read_u32_array(np, "trace-bus-phys",
					&trace_bus_phys[0], bus_count);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to get trace-bus-phys\n");
		goto out;
	}

	ret = of_property_read_u32_array(np, "trace-bus-phys-size",
					&trace_bus_phys_size[0], bus_count);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to get trace-bus-phys-size\n");
		goto out;
	}

	ret = of_property_read_u32_array(np, "trace-bus-atb-phys-offset",
					&atb_phys_offset[0], bus_count);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to get trace-bus-atb-phys-offset\n");
		goto out;
	}

	ret = of_property_read_u32_array(np, "trace-bus-ports",
					&trace_bus_ports[0], bus_count);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to get trace-bus-ports\n");
		goto out;
	}

	ret = of_property_read_u32_array(np, "trace-bus-ports-phys-offset",
					&ports_phys_offset[0], bus_count);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to trace-bus-ports-phys-offset\n");
		goto out;
	}

	ret = of_property_read_u32_array(np, "trace-bus-ports-phys-size",
					&ports_phys_size[0], bus_count);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to get trace-bus-ports-phys-size\n");
		goto out;
	}

	for (i = 0; i < bus_count; i++) {
		noc_trace_bus[i].noc_trace_id = trace_id[i];
		noc_trace_bus[i].noc_bus_id = trace_bus_id[i];
		noc_trace_bus[i].noc_bus_ports = trace_bus_ports[i];
		noc_trace_bus[i].routeidmask = trace_bus_routeidmask[i];

		noc_trace_bus[i].phys = trace_bus_phys[i];
		noc_trace_bus[i].phys_size = trace_bus_phys_size[i];
		noc_trace_bus[i].atb_phys_offset = atb_phys_offset[i];
		noc_trace_bus[i].ports_phys_offset = ports_phys_offset[i];
		noc_trace_bus[i].ports_phys_size = ports_phys_size[i];

		pr_info("find new trace bus id%d (%d ports)\n", noc_trace_bus[i].noc_bus_id, noc_trace_bus[i].noc_bus_ports);
	}

	return 0;

out:
	return -EINVAL;
}

static int noc_trace_parse(struct noc_dev *noc_dev)
{
	int ret;

	ret = noc_trace_dt_parse_bus_cnt(noc_dev);
	if (ret < 0) {
		dev_err(noc_dev->dev, "failed to parse noc trace\n");
		goto out;
	}

	noc_dev->noc_trace_bus_count = (u32)ret;
	noc_dev->noc_trace_bus = devm_kzalloc(noc_dev->dev,
			noc_dev->noc_trace_bus_count * sizeof(*noc_dev->noc_trace_bus),
			GFP_KERNEL);
	if (!noc_dev->noc_trace_bus) {
		ret = -ENOMEM;
		goto out;
	}

	ret = noc_trace_parse_dt_bus_info(noc_dev,
					noc_dev->noc_trace_bus, noc_dev->noc_trace_bus_count);
	if (ret)
		goto free_noc_trace;

	ret = noc_trace_parse_regs(noc_dev);
	if (ret)
		goto free_noc_trace;

	return 0;

free_noc_trace:
	if (noc_dev->noc_trace_bus)
		devm_kfree(noc_dev->dev, noc_dev->noc_trace_bus);
	noc_dev->noc_trace_bus = NULL;

out:
	noc_dev->noc_trace_bus_count = 0;
	return ret;
}

int noc_trace_init(struct noc_dev *noc_dev)
{
	int ret;
	struct dentry *nocdata_file;

	pr_info("%s ==> start\n", __func__);

	ret = noc_trace_parse(noc_dev);
	if (ret) {
		dev_err(noc_dev->dev, "failed to parse noc trace\n");
		return ret;
	}

	g_nocdebug_dir = debugfs_create_dir("noc_debug", NULL);

	if (IS_ERR(g_nocdebug_dir)) {
		pr_err("create dir failed\n");
		return -ENOMEM;
	}

	nocdata_file = debugfs_create_file("nocdata", 0644, g_nocdebug_dir, NULL, &nocdata_fops);
	if (IS_ERR(nocdata_file)) {
		pr_err("create file failed\n");
		debugfs_remove(g_nocdebug_dir);
		g_nocdebug_dir = NULL;
		return -ENOMEM;
	}

	return 0;
}

void noc_trace_deinit(struct noc_dev *noc_dev)
{
	debugfs_remove(g_nocdebug_dir);
	g_nocdebug_dir = NULL;
}
