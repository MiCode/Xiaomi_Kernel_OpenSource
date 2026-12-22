// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)     "[xr_dfx][noc]:%s:%d " fmt, __func__, __LINE__

#include <linux/module.h>
#include <linux/io.h>
#include <linux/list.h>
#include <linux/platform_device.h>
#include <linux/err.h>
#include <linux/delay.h>

/* platform include */
#include "dt-bindings/xring/platform-specific/isp_bus.h"
#include "dt-bindings/xring/platform-specific/venc_bus.h"
#include "dt-bindings/xring/platform-specific/media1_bus.h"

/* public include */

/* internel include */
#include "noc.h"
#include "noc_statistic.h"

void noc_bw(void)
{
	int i = 0;
	struct noc_dev *noc_dev = get_noc();

	void *isp_bus_base = get_isp_bus_base();

	if (!isp_bus_base) {
		dev_err(noc_dev->dev, "isp_bus_base is null\n");
		return;
	}

	pr_info("noc bw start\n");

	/*
	 * open 4 observation channels
	 */
	for (i = 0; i < ISP_COUNTER_MAX; ++i) {
		writel(i, isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_0_PORTSEL +
			2*i*COUNTER_SHIFT);
		writel(ISP_COUNTERS_0_SRC_VAL, isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_0_SRC +
			2*i*COUNTER_SHIFT);
		writel(ISP_COUNTERS_1_SRC_VAL, isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_1_SRC +
			2*i*COUNTER_SHIFT);
	}

	/*
	 * 0x1f = log2(2,147,483,648)
	 * 2,147,483,648 = 10M*214,748,365us
	 * 214,748,365us = 215s
	 */
	writel(0x1f, isp_bus_base + ISP_BUS_PACKET_PROBE_STATPERIOD);

	/*
	 * after the counting cycle, if the bandwidth exceeds 0, an alarm will be triggered
	 */
	writel(STATALARMMAX_VAL, isp_bus_base + ISP_BUS_PACKET_PROBE_STATALARMMAX);

	/*
	 * alarm mode selection, triggered when exceeding the set maximum
	 */
	for (i = 0; i < ISP_ALARMMODE_MAX; ++i)
		writel(ALARMMODE_VAL, isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_0_ALARMMODE +
			i*COUNTER_SHIFT);

	/*
	 * enable interrupt signal
	 */
	writel(STATALARM_EN, isp_bus_base + ISP_BUS_PACKET_PROBE_STATALARMEN);

	/*
	 * enable statistics and alarms
	 */
	writel(STATEN | ALARMEN, isp_bus_base + ISP_BUS_PACKET_PROBE_MAINCTL);

	writel(CFGCTL_EN, isp_bus_base + ISP_BUS_PACKET_PROBE_CFGCTL);

	for (i = 0; i < ISP_ALARMMODE_MAX; ++i)
		pr_info("ISP_%d_ALARMMODE: 0x%x\n", i, readl(isp_bus_base +
			ISP_BUS_PACKET_PROBE_COUNTERS_0_ALARMMODE + i*COUNTER_SHIFT));
	pr_info("ISP_STATPERIOD: 0x%x\n", readl(isp_bus_base + ISP_BUS_PACKET_PROBE_STATPERIOD));
	pr_info("ISP_STATALARMMAX: 0x%x\n", readl(isp_bus_base +
		ISP_BUS_PACKET_PROBE_STATALARMMAX));
	pr_info("ISP_STATALARMEN: 0x%x\n", readl(isp_bus_base + ISP_BUS_PACKET_PROBE_STATALARMEN));
	pr_info("ISP_BUS_MAINCTL: 0x%x\n", readl(isp_bus_base + ISP_BUS_PACKET_PROBE_MAINCTL));
	pr_info("CFGCTL: 0x%x\n", readl(isp_bus_base + ISP_BUS_PACKET_PROBE_CFGCTL));

	pr_info("noc bw end\n");
}

void noc_bw_stop(void)
{
	void *isp_bus_base = get_isp_bus_base();

	if (!isp_bus_base) {
		pr_err("isp_bus_base is null\n");
		return;
	}

	/*
	 * read bandwidth value
	 */
	if (readl(isp_bus_base + ISP_BUS_PACKET_PROBE_STATALARMSTATUS) == 1) {
		pr_info(" noc bw STATALARMSTATUS OK\n");
		pr_info("counter_0_val: 0x%x counter_1_val: 0x%x\n",
			readl(isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_0_VAL),
			readl(isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_1_VAL));
		pr_info("counter_2_val: 0x%x counter_3_val: 0x%x\n",
			readl(isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_2_VAL),
			readl(isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_3_VAL));
		pr_info("counter_4_val: 0x%x counter_5_val: 0x%x\n",
			readl(isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_4_VAL),
			readl(isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_5_VAL));
		pr_info("counter_6_val: 0x%x counter_7_val: 0x%x\n",
			readl(isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_6_VAL),
			readl(isp_bus_base + ISP_BUS_PACKET_PROBE_COUNTERS_7_VAL));
	}

	/*
	 * reset the counter and start a new counting cycle
	 */
	writel(ALARMCLR, isp_bus_base + ISP_BUS_PACKET_PROBE_STATALARMCLR);

	/*
	 * stop interrupt signal, statistics and alarms
	 */
	writel(STATALARM_STOP, isp_bus_base + ISP_BUS_PACKET_PROBE_STATALARMEN);
	writel(CFGCTL_STOP, isp_bus_base + ISP_BUS_PACKET_PROBE_CFGCTL);
	writel(MAINCTL_STOP, isp_bus_base + ISP_BUS_PACKET_PROBE_MAINCTL);
}

void venc_noc_latency(u32 cnt0, u32 cnt1, u32 cnt2, u32 cnt3)
{
	int src_val = 0x20;
	int i = 0;
	struct noc_dev *noc_dev = get_noc();

	void *venc_bus_base = get_venc_bus_base();

	if (!venc_bus_base) {
		dev_err(noc_dev->dev, "venc_bus_base is null\n");
		return;
	}

	pr_info("venc noc latency start\n");

	/*
	 * open 2 observation channels
	 */
	writel(0, venc_bus_base + VENC_BUS_TRANSPROFILER_OBSERVEDSEL_0);
	writel(1, venc_bus_base + VENC_BUS_TRANSPROFILER_OBSERVEDSEL_1);

	/*
	 * set the port to delay mode
	 */
	writel(MODE_VAL, venc_bus_base + VENC_BUS_TRANSPROFILER_MODE);

	/*
	 * specify the number of counter groups
	 */
	writel(NTENURELINES_VAL, venc_bus_base + VENC_BUS_TRANSPROFILER_NTENURELINES_0);

	/*
	 * set latency threshold
	 */
	writel(cnt0, venc_bus_base + VENC_BUS_TRANSPROFILER_THRESHOLDS_0_0);
	writel(cnt1, venc_bus_base + VENC_BUS_TRANSPROFILER_THRESHOLDS_0_1);
	writel(cnt2, venc_bus_base + VENC_BUS_TRANSPROFILER_THRESHOLDS_0_2);
	writel(cnt3, venc_bus_base + VENC_BUS_TRANSPROFILER_THRESHOLDS_0_3);
	writel(cnt0, venc_bus_base + VENC_BUS_TRANSPROFILER_THRESHOLDS_1_0);
	writel(cnt1, venc_bus_base + VENC_BUS_TRANSPROFILER_THRESHOLDS_1_1);
	writel(cnt2, venc_bus_base + VENC_BUS_TRANSPROFILER_THRESHOLDS_1_2);
	writel(cnt3, venc_bus_base + VENC_BUS_TRANSPROFILER_THRESHOLDS_1_3);

	/*
	 * set the value of COUNTERS_SRC, alarm mode selection, triggered when exceeding the set
	 * maximum
	 */
	for (i = 0; i < VENC_COUNT_MAX; ++i) {
		writel(src_val, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_COUNTERS_0_SRC +
			i*COUNTER_SHIFT);
		writel(ALARMMODE_VAL, venc_bus_base +
			VENC_BUS_TRANSACTION_PROBE_COUNTERS_0_ALARMMODE + i*COUNTER_SHIFT);
		src_val += 1;
	}

	/*
	 * 0x1f = log2(2,147,483,648)
	 * 2,147,483,648 = 10M*214,748,365us
	 * 214,748,365us = 215s
	 */
	writel(0x1f, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_STATPERIOD);

	/*
	 * enable statistics and alarms
	 */
	writel(STATEN | ALARMEN, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_MAINCTL);
	writel(CFGCTL_EN, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_CFGCTL);

	/*
	 * after the counting cycle, if the bandwidth exceeds 0, an alarm will be triggered
	 */
	writel(STATALARMMAX_VAL, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_STATALARMMAX);

	/*
	 * enable interrupt signal
	 */
	writel(STATALARM_EN, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_STATALARMEN);

	/*
	 * set filtering conditions
	 */
	writel(FILTER_MODE_VAL, venc_bus_base + VENC_BUS_VENC_DATA_R_FILTER_MODE);
	writel(FILTER_OPCODE_VAL, venc_bus_base + VENC_BUS_VENC_DATA_R_FILTER_OPCODE);
	writel(FILTER_ADDRWINDOWSIZE_VAL, venc_bus_base +
		VENC_BUS_VENC_DATA_R_FILTER_ADDRWINDOWSIZE);
	writel(FILTER_MODE_VAL, venc_bus_base + VENC_BUS_VENC_DATA_W_FILTER_MODE);
	writel(FILTER_OPCODE_VAL, venc_bus_base + VENC_BUS_VENC_DATA_W_FILTER_OPCODE);
	writel(FILTER_ADDRWINDOWSIZE_VAL, venc_bus_base +
		VENC_BUS_VENC_DATA_W_FILTER_ADDRWINDOWSIZE);

	writel(TRANSPROFILER_EN, venc_bus_base + VENC_BUS_TRANSPROFILER_EN);

	pr_info("venc noc latency end\n");
}

void venc_noc_latency_stop(void)
{
	int i = 0;
	void *venc_bus_base = get_venc_bus_base();

	if (!venc_bus_base) {
		pr_err("venc_bus_base is null\n");
		return;
	}

	if (readl(venc_bus_base + VENC_BUS_TRANSACTION_PROBE_STATALARMSTATUS) == 1) {
		pr_info("venc noc latency OK\n");
		for (i = 0; i < VENC_COUNT_MAX; ++i)
			pr_info("venc latency val %d : %d\n", i, readl(venc_bus_base +
				VENC_BUS_TRANSACTION_PROBE_COUNTERS_0_VAL + i*COUNTER_SHIFT));
	}

	writel(ALARMCLR, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_STATALARMCLR);
	writel(MAINCTL_STOP, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_MAINCTL);
	writel(STATALARM_STOP, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_STATALARMEN);
	writel(CFGCTL_STOP, venc_bus_base + VENC_BUS_TRANSACTION_PROBE_CFGCTL);
	writel(TRANSPROFILER_STOP, venc_bus_base + VENC_BUS_TRANSPROFILER_EN);
}

void dpu_noc_latency(u32 cnt0, u32 cnt1, u32 cnt2, u32 cnt3)
{
	int i = 0;
	u32 src_val = 0x20;
	struct noc_dev *noc_dev = get_noc();

	void *dpu_bus_base = get_dpu_bus_base();

	if (!dpu_bus_base) {
		dev_err(noc_dev->dev, "dpu_bus_base is null\n");
		return;
	}

	pr_info("dpu noc latency start\n");

	writel(MODE_VAL, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_MODE);
	writel(NTENURELINES_VAL, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_NTENURELINES_0);
	writel(NTENURELINES_VAL, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_NTENURELINES_1);
	writel(NTENURELINES_VAL, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_NTENURELINES_2);

	for (i = 0; i < DPU_PROFILER_MAX; ++i)
		writel(i, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_OBSERVEDSEL_0 +
			i*PROFILER_SHIFT);

	for (i = 0; i < DPU_THRESHOLDS_MAX; ++i) {
		writel(cnt0, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_THRESHOLDS_0_0 +
			i*COUNTER_SHIFT);
		writel(cnt1, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_THRESHOLDS_0_1 +
			i*COUNTER_SHIFT);
		writel(cnt2, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_THRESHOLDS_0_2 +
			i*COUNTER_SHIFT);
		writel(cnt3, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_THRESHOLDS_0_3 +
			i*COUNTER_SHIFT);
	}

	for (i = 0; i < DPU_COUNT_MAX; ++i) {
		writel(src_val, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_COUNTERS_0_SRC +
			i*COUNTER_SHIFT);
		writel(ALARMMODE_VAL, dpu_bus_base +
			MEDIA1_BUS_TRANSACTION_PROBE_COUNTERS_0_ALARMMODE + i*COUNTER_SHIFT);
		src_val += 1;
	}

	/*
	 * 0x1f = log2(2,147,483,648)
	 * 2,147,483,648 = 10M*214,748,365us
	 * 214,748,365us = 215s
	 */
	writel(0x1f, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_STATPERIOD);
	writel(STATEN | ALARMEN, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_MAINCTL);
	writel(CFGCTL_EN, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_CFGCTL);
	writel(STATALARMMAX_VAL, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_STATALARMMAX);

	writel(STATALARM_EN, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_STATALARMEN);

	for (i = 0; i < DPU_FILTER_MAX; ++i) {
		writel(FILTER_MODE_VAL, dpu_bus_base + MEDIA1_BUS_DISP_M1_DATA_P0_R_FILTER_MODE +
			i*FILTER_COUNTER_SHIFT);
		writel(FILTER_OPCODE_VAL, dpu_bus_base + MEDIA1_BUS_DISP_M1_DATA_P0_R_FILTER_OPCODE
			+ i*FILTER_COUNTER_SHIFT);
		writel(FILTER_ADDRWINDOWSIZE_VAL, dpu_bus_base +
			MEDIA1_BUS_DISP_M1_DATA_P0_R_FILTER_ADDRWINDOWSIZE + i*FILTER_COUNTER_SHIFT);
	}

	writel(TRANSPROFILER_EN, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_EN);

	pr_info("dpu noc latency end\n");
}

void dpu_noc_latency_stop(void)
{
	int i = 0;
	void *dpu_bus_base = get_dpu_bus_base();

	if (!dpu_bus_base) {
		pr_info("dpu_bus_base is null\n");
		return;
	}

	if (readl(dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_STATALARMSTATUS) == 1) {
		pr_info("dpu noc latency OK\n");
		for (i = 0; i < DPU_COUNT_MAX; ++i)
			pr_info("dpu latency val %d : %d\n", i, readl(dpu_bus_base +
				MEDIA1_BUS_TRANSACTION_PROBE_COUNTERS_0_VAL + i*COUNTER_SHIFT));
	}

	writel(ALARMCLR, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_STATALARMCLR);
	writel(MAINCTL_STOP, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_MAINCTL);
	writel(STATALARM_STOP, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_STATALARMEN);
	writel(CFGCTL_STOP, dpu_bus_base + MEDIA1_BUS_TRANSACTION_PROBE_CFGCTL);
	writel(TRANSPROFILER_STOP, dpu_bus_base + MEDIA1_BUS_TRANSPROFILER_EN);
}
