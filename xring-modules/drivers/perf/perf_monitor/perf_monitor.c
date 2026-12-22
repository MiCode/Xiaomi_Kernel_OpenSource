// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: perf monitor driver
 */

#include <linux/arm-smccc.h>
#include <linux/dev_printk.h>
#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/dma-mapping.h>
#include <linux/dma-heap.h>
#include <linux/dma-buf.h>
#include <linux/err.h>
#include <linux/fs.h>
#include <linux/gfp.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/ioport.h>
#include <linux/kernel.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/mount.h>
#include <linux/moduleparam.h>
#include <linux/namei.h>
#include <linux/dcache.h>
#include <linux/stat.h>
#include <linux/string.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/syscalls.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/of_address.h>
#include <linux/wait.h>
#include <linux/of_reserved_mem.h>
#include <linux/notifier.h>
#include <linux/regulator/consumer.h>
#include <soc/xring/xr_timestamp.h>
#include <linux/time.h>
#include <linux/ioctl.h>
#include <linux/ktime.h>
#include <linux/version.h>
#include <dt-bindings/xring/platform-specific/perf_monitor.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <dt-bindings/xring/platform-specific/lpis_actrl.h>
#include <dt-bindings/xring/platform-specific/pctrl.h>
#include <dt-bindings/xring/platform-specific/peri_crg.h>
#include <soc/xring/xring_smmu_wrapper.h>

#include "perf_monitor.h"

#undef pr_fmt
#define pr_fmt(fmt) "[perf_monitor]:%s:%d " fmt, __func__, __LINE__

static struct perf_mon *g_perf_mon_dev;
static int g_startflag;
static int g_initflag;
static char fpath[100];

enum choose_save_type {
	SMMU_DISABLE = 0,
	SMMU_ENABLE
};

#ifdef CONFIG_XRING_PERF_MONITOR_V2
struct iosys_map perf_kmap;
static struct dma_heap *system_heap;
static struct dma_buf *dmabuf;
static struct dma_buf_attachment *attach;
static struct sg_table *sgt;
static struct regulator *master_regulator;
#endif

struct perf_regulator_notifier {
	struct regulator *my_regulator;
	struct notifier_block my_notifier;
};

struct perf_regulator_func_s {
	char subsys_name[20];
	int (*notifier_callback)(struct notifier_block *nb, unsigned long event, void *data);
};

enum {
	PERF_REGULAOTOR_DPU0,
	PERF_REGULAOTOR_M1,
	PERF_REGULAOTOR_VEDC,
	PERF_REGULAOTOR_ISP,
	PERF_REGULAOTOR_VENC,
	PERF_REGULAOTOR_M2,
	PERF_REGULAOTOR_NPU,
	PERF_REGULAOTOR_GPU,
	REGULATOR_MAX
};

#ifndef CONFIG_XRING_PERF_MONITOR_V2
static struct perf_regulator_notifier perf_regulator_cb[REGULATOR_MAX];

enum {
	ACPU_M1_CRG_ID,
	ACPU_M2_CRG_ID,
	ACPU_GPU_CRG_ID,
	ACPU_CRG_ID_MAX
};

static u32 g_acpu_base_addr[ACPU_CRG_ID_MAX];

static int ddr_channel_set(void);
#endif

#ifdef CONFIG_XRING_PERF_MONITOR_V2
enum urgg_wrap_by_user {
	USER_WRAP0 = 0,
	USER_WRAP1,
	USER_WRAP2,
	USER_WRAP3,
	USER_WRAP_MAX
};

enum urgg_reg_id {
	REG_LVL_VOTE_BASE_0 = 0,
	REG_LVL_VOTE_BASE_1,
	REG_LVL_VOTE_BASE_2,
	REG_LVL_VOTE_BASE_3,
	REG_LVL_VOTE_BASE_4,
	REG_LVL_VOTE_BASE_5,
	REG_LVL_VOTE_BASE_6,
	REG_LVL_VOTE_BASE_7,
	REG_LVL_VOTE_BASE_8,
	REG_LVL_VOTE_BASE_9,
	REG_LVL_VOTE_BASE_10,
	REG_LVL_VOTE_BASE_11,
	REG_LVL_VOTE_BASE_12,
	REG_LVL_VOTE_BASE_13,
	REG_LVL_VOTE_BASE_14,
	REG_LVL_VOTE_BASE_15,
	REG_LVL_VOTE_BASE_16,
	REG_LVL_VOTE_BASE_17,
	REG_LVL_VOTE_BASE_18,
	REG_LVL_VOTE_BASE_19,
	REG_LVL_VOTE_BASE_20,
	REG_LVL_VOTE_BASE_21,
	REG_LVL_VOTE_BASE_22,
	REG_LVL_VOTE_BASE_MAX
};

struct urgg_reg_map {
	enum urgg_reg_id id;
	unsigned int offset;
};

static const struct urgg_reg_map g_urgg_reg_addr_table[REG_LVL_VOTE_BASE_MAX] = {
	{REG_LVL_VOTE_BASE_0, 0x400},
	{REG_LVL_VOTE_BASE_1, 0x404},
	{REG_LVL_VOTE_BASE_2, 0x408},
	{REG_LVL_VOTE_BASE_3, 0x40C},
	{REG_LVL_VOTE_BASE_4, 0x410},
	{REG_LVL_VOTE_BASE_5, 0x414},
	{REG_LVL_VOTE_BASE_6, 0x418},
	{REG_LVL_VOTE_BASE_7, 0x41C},
	{REG_LVL_VOTE_BASE_8, 0x420},
	{REG_LVL_VOTE_BASE_9, 0x424},
	{REG_LVL_VOTE_BASE_10, 0x428},
	{REG_LVL_VOTE_BASE_11, 0x42C},
	{REG_LVL_VOTE_BASE_12, 0x430},
	{REG_LVL_VOTE_BASE_13, 0x434},
	{REG_LVL_VOTE_BASE_14, 0x438},
	{REG_LVL_VOTE_BASE_15, 0x43C},
	{REG_LVL_VOTE_BASE_16, 0x440},
	{REG_LVL_VOTE_BASE_17, 0x444},
	{REG_LVL_VOTE_BASE_18, 0x448},
	{REG_LVL_VOTE_BASE_19, 0x44C},
	{REG_LVL_VOTE_BASE_20, 0x450},
	{REG_LVL_VOTE_BASE_21, 0x454},
	{REG_LVL_VOTE_BASE_22, 0x458},
};
#endif

static struct perf_mon *get_perf_monitor(void)
{
	return g_perf_mon_dev;
}

static void set_perf_monitor(struct perf_mon *perf_struct)
{
	if (perf_struct != NULL)
		g_perf_mon_dev = perf_struct;
}

#ifndef CONFIG_XRING_PERF_MONITOR_V2
static void perf_crg(u32 reset_addr, u32 clk_addr, u32 reset_val, u32 clk_val)
{
	struct perf_mon *perf_mon_dev = get_perf_monitor();
	void __iomem *perf_reset_addr;
	void __iomem *perf_clk_addr;

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return;
	}

	perf_reset_addr = devm_ioremap(perf_mon_dev->dev, reset_addr, CRG_LONGTH);
	perf_clk_addr = devm_ioremap(perf_mon_dev->dev, clk_addr, CRG_LONGTH);

	writel(reset_val, perf_reset_addr + CRG_SHIFT);
	writel(reset_val, perf_reset_addr);
	writel(clk_val, perf_clk_addr + CRG_SHIFT);
	writel(clk_val, perf_clk_addr);
}

static int dpu0_notifier_callback(struct notifier_block *nb, unsigned long event, void *data)
{
	struct perf_mon *perf_mon_dev = get_perf_monitor();
	void __iomem *dpu_reset;
	void __iomem *dpu_clk;

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}

	dpu_reset = devm_ioremap(perf_mon_dev->dev,
		g_acpu_base_addr[ACPU_M1_CRG_ID] + Media1_CRG_SOFT_RESETS, CRG_LONGTH);
	dpu_clk = devm_ioremap(perf_mon_dev->dev,
		g_acpu_base_addr[ACPU_M1_CRG_ID] + Media1_CRG_CLK_OFFSET, CRG_LONGTH);

	pr_info("Dpu0 notifier callback\n");
	if (event == REGULATOR_EVENT_ENABLE) {
		writel(Media1_CRG_RESET_VALUE, dpu_reset);
		writel(Media1_CRG_CLK_VALUE, dpu_clk);
	}
	return 0;
}

static int vdec_subsys_notifier_callback(struct notifier_block *nb, unsigned long event, void *data)
{
	if (event == REGULATOR_EVENT_ENABLE)
		perf_crg(g_acpu_base_addr[ACPU_M1_CRG_ID] + Media1_CRG_SOFT_RESETS, g_acpu_base_addr[ACPU_M1_CRG_ID] +
			Media1_VCRG_CLK_OFFSET, VDEC_TBU_RESET_VALUE, VDEC_TBU_CLK_VALUE);
	return 0;
}

static int isp_subsys_notifier_callback(struct notifier_block *nb, unsigned long event, void *data)
{
	if (event == REGULATOR_EVENT_ENABLE)
		perf_crg(g_acpu_base_addr[ACPU_M2_CRG_ID] + ISP_CRG_SOFT_RESETS, g_acpu_base_addr[ACPU_M2_CRG_ID] + ISP_CRG_CLK_OFFSET,
			ISP_CRG_RESET_VALUE, ISP_CRG_CLK_VALUE);
	return 0;
}

static int media1_notifier_callback(struct notifier_block *nb, unsigned long event, void *data)
{
	if (event == REGULATOR_EVENT_ENABLE)
		perf_crg(g_acpu_base_addr[ACPU_M1_CRG_ID] + Media1_CRG_SOFT_RESETS, g_acpu_base_addr[ACPU_M1_CRG_ID] +
			VDEC_TCU_CLK_OFFSET, VDEC_TCU_RESET_VALUE, VDEC_TCU_CLK_VALUE);
	return 0;
}

static int venc_subsys_notifier_callback(struct notifier_block *nb, unsigned long event, void *data)
{
	if (event == REGULATOR_EVENT_ENABLE)
		perf_crg(g_acpu_base_addr[ACPU_M2_CRG_ID] + VENC_CRG_SOFT_RESETS, g_acpu_base_addr[ACPU_M2_CRG_ID] + VENC_CRG_CLK_OFFSET,
			VENC_CRG_RESET_VALUE, VENC_CRG_CLK_VALUE);
	return 0;
}

static int media2_notifier_callback(struct notifier_block *nb, unsigned long event, void *data)
{
	if (event == REGULATOR_EVENT_ENABLE)
		perf_crg(g_acpu_base_addr[ACPU_M2_CRG_ID] + VENC_CRG_SOFT_RESETS, g_acpu_base_addr[ACPU_M2_CRG_ID] + VENC_CRG_CLK_OFFSET,
			Media2_CRG_RESET_VALUE, Media2_CRG_CLK_VALUE);
	return 0;
}

static int npu_subsys_notifier_callback(struct notifier_block *nb, unsigned long event, void *data)
{
	struct arm_smccc_res res;

	if (event == REGULATOR_EVENT_ENABLE)
		arm_smccc_smc(FID_BL31_PERF_MONITOR_CFG, X1_NPU, 0, 0, 0, 0, 0, 0, &res);
	return 0;
}

static int gpu_subsys_notifier_callback(struct notifier_block *nb, unsigned long event, void *data)
{
	if (event == REGULATOR_EVENT_ENABLE)
		perf_crg(g_acpu_base_addr[ACPU_GPU_CRG_ID] + GPU_CRG_CLK_OFFSETS, g_acpu_base_addr[ACPU_GPU_CRG_ID] + GPU_CRG_SOFT_RESETS,
			GPU_CRG_RESET_VALUE, GPU_CRG_CLK_VALUE);
	return 0;
}

static int perf_regulator(struct device *dev)
{
	int ret = 0;
	int i;
	struct device_node *np = dev->of_node;
	static struct perf_regulator_func_s perf_regulator_funcs[REGULATOR_MAX] = {
		{"dpu0", dpu0_notifier_callback},
		{"media1_subsys", media1_notifier_callback},
		{"vdec_subsys", vdec_subsys_notifier_callback},
		{"isp_subsys", isp_subsys_notifier_callback},
		{"venc_subsys", venc_subsys_notifier_callback},
		{"media2_subsys", media2_notifier_callback},
		{"npu_subsys", npu_subsys_notifier_callback},
		{"gpu_subsys", gpu_subsys_notifier_callback},
	};

	ret = of_property_read_u32_index(np, "acpu_media1_crg", 0, &g_acpu_base_addr[ACPU_M1_CRG_ID]);
	ret += of_property_read_u32_index(np, "acpu_m2_crg", 0, &g_acpu_base_addr[ACPU_M2_CRG_ID]);
	ret += of_property_read_u32_index(np, "acpu_gpu_crg", 0, &g_acpu_base_addr[ACPU_GPU_CRG_ID]);
	if (ret) {
		pr_err("Failed to get acpu_base_addr from dts!\n");
		return ret;
	}

	for (i = 0; i < REGULATOR_MAX; ++i) {
		perf_regulator_cb[i].my_regulator = regulator_get(dev,
			perf_regulator_funcs[i].subsys_name);
		if (IS_ERR(perf_regulator_cb[i].my_regulator)) {
			ret = PTR_ERR(perf_regulator_cb[i].my_regulator);
			pr_err("Failed to get regulator: %d\n", ret);
			return ret;
		}
		perf_regulator_cb[i].my_notifier.notifier_call =
			perf_regulator_funcs[i].notifier_callback;
		ret = regulator_register_notifier(perf_regulator_cb[i].my_regulator,
			&(perf_regulator_cb[i].my_notifier));
		if (ret) {
			pr_err("Failed to register notifier: %d\n", ret);
			regulator_put(perf_regulator_cb[i].my_regulator);
			return ret;
		}
	}

	return ret;
}
#endif

static int args_judgment(u32 accuracy, enum pattern_type pattern, u32 time)
{
	struct perf_mon *perf_mon_dev = get_perf_monitor();

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}

	if (accuracy > MAX_ACCU || accuracy < MIN_ACCU) {
		dev_err(perf_mon_dev->dev, "Perf start failed because of wrong accuracy!\n");
		return -EINVAL;
	}

	if (pattern == LOOP_MODE) {
		if (time != 0) {
			dev_err(perf_mon_dev->dev, "Time should be 0 in LOOP mode!\n");
			return -EINVAL;
		}
	}

	if (pattern == ONE_SHOT_MODE) {
		if (time <= 0 || time > MAX_TIME) {
			dev_err(perf_mon_dev->dev, "The value of time is out of range!\n");
			return -EINVAL;
		}
	}

	if (pattern != LOOP_MODE && pattern != ONE_SHOT_MODE) {
		dev_err(perf_mon_dev->dev, "Perf start failed because of wrong pattern!\n");
		return -EINVAL;
	}

	return 0;
}

#ifdef CONFIG_XRING_PERF_MONITOR_V2
static int perf_smmu_release(struct device *dev)
{
	int ret;

	ret = xring_smmu_tbu_ctrl(dev, "peri_smmu_tbu1", XRING_SMMU_TBU_POWER_OFF);
	if (ret < 0) {
		pr_err("peri_smmu_tbu1 power off failed!\n");
		return ret;
	}

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret < 0) {
		pr_err("peri_smmu_tcu power off failed!\n");
		return ret;
	}

	regulator_disable(master_regulator);

	dma_buf_vunmap(dmabuf, &perf_kmap);

	dma_buf_unmap_attachment(attach, sgt, DMA_BIDIRECTIONAL);

	dma_buf_detach(dmabuf, attach);

	dma_heap_buffer_free(dmabuf);

	dma_heap_put(system_heap);

	pr_info("perf smmu release success!\n");

	return 0;
}
static void xr_perf_urgg_process(struct device_node *np, u64 cfg_urgg)
{
	u32 reg_id = 0;
	u32 user_num[USER_WRAP_MAX] = {0};
	u32 urgg_lvl_perf_cfg_arr[USER_WRAP_MAX] = {0};
	u32 reg_val = 0;
	void __iomem *urgg_base_va;
	u8 set_bit;
	int ret = 0;
	u32 urgg_base_addr;
	u32 size;

	user_num[0] = cfg_urgg & URGG_WRAP1_RANGE;
	user_num[1] = (cfg_urgg & URGG_WRAP2_RANGE) >> URGG_WRAP2_SHIFT;
	user_num[2] = (cfg_urgg & URGG_WRAP3_RANGE) >> URGG_WRAP3_SHIFT;
	user_num[3] = (cfg_urgg & URGG_WRAP4_RANGE) >> URGG_WRAP4_SHIFT;

	ret = of_property_read_u32_index(np, "urgg", 0, &urgg_base_addr);
	ret += of_property_read_u32_index(np, "urgg", 1, &size);
	if (ret) {
		pr_err("read dts failed\n");
		return;
	}

	urgg_base_va = ioremap(urgg_base_addr, size);
	for (int i = 0; i < USER_WRAP_MAX; i++) {
		reg_id = user_num[i];
		if (reg_id >= REG_LVL_VOTE_BASE_MAX) {
			pr_err("invalid reg_id %d\n", reg_id);
			continue;
		}
		urgg_lvl_perf_cfg_arr[i] = g_urgg_reg_addr_table[reg_id].offset;

		reg_val = readl(urgg_base_va + urgg_lvl_perf_cfg_arr[i]);
		set_bit = i + 6;
		reg_val = reg_val | (1 << set_bit);
		writel(reg_val, urgg_base_va + urgg_lvl_perf_cfg_arr[i]);
		pr_info("inut_urgg_val = 0x%llx, cfg_reg offset 0x%08x, val 0x%08x\n",
			 cfg_urgg, urgg_lvl_perf_cfg_arr[i], readl(urgg_base_va + urgg_lvl_perf_cfg_arr[i]));
	}
}
static int perf_monitor_cfg_sed(struct perf_mon *perf_struct, u64 num_chan_l, u64 num_chan_h, u64 addr_start,
			u64 addr_end, u64 cfg_perf, u64 cfg_urgg)
{
	int args_ret = 0;
	u32 val = 0;
	u32 chn_l = 0;
	u32 chn_m = 0;
	u32 chn_h = 0;
	u32 accuracy = 0;
	u32 pattern = 0;
	u32 time = 0;
	u32 addr_l = 0;
	u32 addr_h = 0;
	u32 ddr_en = 0;
	u32 afbc_en = 0;
	u32 chn_number = 0;
	u32 datacount = 0;
	u32 datasize = 0;
	u32 time_cnt = 0;
	u64 num_chan_la = 0;
	u64 num_chan_ha = 0;
	u32 pd_timeout_cfg = 0;
	u32 gate_timeout_cfg = 0;
	u64 base_addr = perf_struct->base_addr;
	u64 mem_size = perf_struct->mem_size;
	struct perf_mon *perf_mon_dev = get_perf_monitor();

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}

	accuracy = cfg_perf & SIMPLE_RANGE;
	afbc_en = (cfg_perf & AFBC_RANGE) >> AFBC_SHIFT;
	ddr_en = (cfg_perf & DDR_RANGE) >> DDR_SHIFT;
	pattern = (cfg_perf & PATTERN_RANGE) >> PATTERN_SHIFT;
	time = (cfg_perf & TIME_RANGE_TEMP) >> TIME_SHIFT;
	pd_timeout_cfg = (cfg_perf & PD_TIMEOUT_TEMP) >> PD_TIMEOUT_SHIFT;
	gate_timeout_cfg = (cfg_perf & GATE_TIMEOUT_TEMP) >> GATE_TIMEOUT_SHIFT;

	pr_info("accuracy = 0x%x, afbc_en = 0x%x, ddr_en = 0x%x, pattern = 0x%x, time = 0x%x， cfg_urgg = 0x%llx\n",
		accuracy, afbc_en, ddr_en, pattern, time, cfg_urgg);

	if (cfg_urgg != 0)
		xr_perf_urgg_process(perf_struct->np, cfg_urgg);

	args_ret = args_judgment(accuracy, pattern, time);
	if (args_ret) {
		dev_err(perf_struct->dev, "args are wrong!\n");
		goto release_smmu_heap;
	}

	/* ----------cfg channels---------- */
	num_chan_la = num_chan_l | (num_chan_h << CHANNEL_SHIFT);
	num_chan_ha = num_chan_h >> MARK_ONE;
	pr_info("num_chan_la = 0x%llx, num_chan_ha = 0x%llx\n", num_chan_la, num_chan_ha);
	chn_l = (num_chan_la & MSK_L);
	chn_m = ((num_chan_la & MSK_H) >> BIT_NUM);
	chn_h = (num_chan_ha & MSK_L);

	writel(chn_l, perf_struct->regs + PERF_MONITOR_P_MASK1);
	writel(chn_m, perf_struct->regs + PERF_MONITOR_P_MASK2);
	writel(chn_h, perf_struct->regs + PERF_MONITOR_P_MASK3);

	/* ----------cal channel numbers---------- */
	while (num_chan_l != 0) {
		num_chan_l = num_chan_l & (num_chan_l - 1);
		chn_number++;
	}

	while (num_chan_h != 0) {
		num_chan_h = num_chan_h & (num_chan_h - 1);
		chn_number++;
	}
	chn_number = ALL_CHANNEL - chn_number;

	time_cnt = accuracy * perf_mon_dev->accu_convert;

	/* ----------times of looping, only in one-shot mode---------- */
	if (pattern == ONE_SHOT_MODE) {
		datacount = time * TIME_SWITCH / accuracy;
		writel(datacount, perf_struct->regs + PERF_MONITOR_WIN_LEN);
	}
	/* ----------pattern cfg---------- */
	writel(0, perf_struct->regs + PERF_MONITOR_P_MODE);
	val = readl(perf_struct->regs + PERF_MONITOR_P_MODE);
	val |= (pattern << PERF_MONITOR_P_MODE_REG_MODE_SEL_SHIFT);
	writel(val, perf_struct->regs + PERF_MONITOR_P_MODE);

	if (afbc_en == 1) {
		writel(P_FILTER_EN_CLEAR, perf_struct->regs + PERF_MONITOR_P_FILTER_EN);
		val = readl(perf_struct->regs + PERF_MONITOR_P_FILTER_EN);
		val |= (afbc_en << PERF_MONITOR_P_FILTER_EN_FILTER_AFBC_EN_GPU_SHIFT);
		val |= (afbc_en << AFBC_HIGH_BIT_SHIFT);
		writel(val, perf_struct->regs + PERF_MONITOR_P_FILTER_EN);
	}

	if (ddr_en == 1) {
		writel(P_FILTER_EN_CLEAR, perf_struct->regs + PERF_MONITOR_P_FILTER_EN);
		val = readl(perf_struct->regs + PERF_MONITOR_P_FILTER_EN);
		val |= (ddr_en << PERF_MONITOR_P_FILTER_EN_FILTER_ADDR_EN_DDR_SHIFT);
		val |= (ddr_en << DDR_EN_HIGH_BIT_SHIFT);
		writel(val, perf_struct->regs + PERF_MONITOR_P_FILTER_EN);
		writel(addr_start, perf_struct->regs + PERF_MONITOR_P_FILTER_ADDR_START);
		writel(addr_end, perf_struct->regs + PERF_MONITOR_P_FILTER_ADDR_END);
	}

	// fpga need, emu and asic don't need
	/* ----------timeout cfg---------- */
	val = pd_timeout_cfg | (gate_timeout_cfg << PERF_MONITOR_P_TIMEOUT_CFG_GATE_TIMEOUT_CFG_SHIFT);
	writel(val, perf_struct->regs + PERF_MONITOR_P_TIMEOUT_CFG);
	pr_info("pd_timeout_val = 0x%x, gate_timeout_val = 0x%x\n", pd_timeout_cfg, gate_timeout_cfg);

	/* ----------accuracy cfg---------- */
	writel(0, perf_struct->regs + PERF_MONITOR_P_WIN_LEN);
	val = readl(perf_struct->regs + PERF_MONITOR_P_WIN_LEN);
	val |= (time_cnt << PERF_MONITOR_P_WIN_LEN_REG_WIN_LEN_SHIFT);
	writel(val, perf_struct->regs + PERF_MONITOR_P_WIN_LEN);
	memset(perf_struct->mem, 0, RESERVE_MEM_SIZE);
	writel(time_cnt, perf_struct->mem);
	pr_info("wr p_win_len = 0x%x to mem, flush cache; win_len = 0x%x for oneshot:%d\n",
		time_cnt, datacount, pattern);

	/* ----------mem addr & size cfg---------- */
	addr_l = (base_addr & MSK_L) + RESERVE_MEM_SIZE; // reserve pre 32B for saving timecnt
	addr_h = ((base_addr & MSK_H) >> BIT_NUM);

	writel(addr_l, perf_struct->regs + PERF_MONITOR_P_BASE_ADDR_L);
	writel(addr_h, perf_struct->regs + PERF_MONITOR_P_BASE_ADDR_H);
	writel(mem_size, perf_struct->regs + PERF_MONITOR_P_ADDR_SIZE);
	pr_info("P_COMMON = 0x%x, addr_h = 0x%x, addr_l = 0x%x, mem_size = 0x%llx\n",
		readl(perf_struct->regs + PERF_MONITOR_P_COMMON), addr_h, addr_l, mem_size);

	datasize = datacount * chn_number * P_DATA_SIZE;
	perf_struct->datasize = datasize;
	perf_struct->pat = pattern;

	return 0;

release_smmu_heap:
#ifdef CONFIG_XRING_PERF_MONITOR_V2
	if (perf_struct->save_type == SMMU_ENABLE)
		perf_smmu_release(perf_mon_dev->dev);
#endif
	return -ENOMEM;
}
#endif

#ifndef CONFIG_XRING_PERF_MONITOR_V2
static void mid_set(struct perf_mon *perf_struct)
{
	uint32_t filter_mid_en;
	uint32_t cpu_l_mid_num = CPU_L_MID_NUM  << PERF_MONITOR_P_MID_CPU_REG_CHN41_MID_SHIFT;
	uint32_t cpu_m0_mid_num = CPU_M0_MID_NUM << PERF_MONITOR_P_MID_CPU_REG_CHN40_MID_SHIFT;
	uint32_t cpu_m1_mid_num = CPU_M1_MID_NUM  << PERF_MONITOR_P_MID_CPU_REG_CHN39_MID_SHIFT;
	uint32_t cpu_b_mid_num  = CPU_B_MID_NUM << PERF_MONITOR_P_MID_CPU_REG_CHN38_MID_SHIFT;
	uint32_t cpu_mid = cpu_l_mid_num | cpu_m0_mid_num | cpu_m1_mid_num | cpu_b_mid_num;

	writel(cpu_mid, perf_struct->regs + PERF_MONITOR_P_MID_CPU);

	//mid cfg
	writel(CPU_WB_MID, perf_struct->regs + PERF_MONITOR_P_MID_MAINBUS);

	//filter cfg
	filter_mid_en = readl(perf_struct->regs + PERF_MONITOR_P_MID_MAINBUS);
	writel((filter_mid_en | FILTER_CPU), perf_struct->regs + PERF_MONITOR_P_MID_MAINBUS);

	pr_info("REG_MID_CPU = 0x%x, REG_MAINBUS_MID = 0x%x\n",
		readl(perf_struct->regs + PERF_MONITOR_P_MID_CPU),
		readl(perf_struct->regs + PERF_MONITOR_P_MID_MAINBUS));
}

static int ddr_channel_set(void)
{
	struct arm_smccc_res res;

	arm_smccc_smc(FID_BL31_PERF_MONITOR_CFG, X1_DDR, 0, 0, 0, 0, 0, 0, &res);

	return 0;
}
#endif

static void perf_monitor_enable(struct perf_mon *perf_struct)
{
	u32 val;

	val = readl(perf_struct->regs + PERF_MONITOR_P_COMMON);
	val |= REG_WIN_EN;  // cfg reg_win_en
	writel(val, perf_struct->regs + PERF_MONITOR_P_COMMON);
	pr_info("PERF_MONITOR_P_COMMON = 0x%x\n", readl(perf_struct->regs + PERF_MONITOR_P_COMMON));
}

static void perf_monitor_disable(struct perf_mon *perf_struct)
{
	u32 val;

#ifndef CONFIG_XRING_PERF_MONITOR_V2
		val = readl(perf_struct->regs + PERF_MONITOR_P_COMMON);
		val |= REG_CFG_STOP;  // cfg stop
		writel(val, perf_struct->regs + PERF_MONITOR_P_COMMON);
#else
		val = readl(perf_struct->regs + PERF_MONITOR_P_STOP);
		val |= P_CFG_STOP;  // cfg stop
		writel(val, perf_struct->regs + PERF_MONITOR_P_STOP);
#endif
}

static int perf_save_file_cfg(void)
{
	struct perf_save_file *pfile;
	u64 size = 0;
	int pattern;
	loff_t pos = 0;
	u64 mem_size;
	u64 loop_no_cover_size;
	u64 loop_cover_size;
	u64 loop_bottom_size;
	int cover_flag;
	u64 sw_time;
	struct timespec64 ts;
	struct tm tm;
	struct file *file = NULL;
	struct perf_mon *perf_mon_dev = get_perf_monitor();

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}
	pfile = perf_mon_dev->pfile;
	pattern = perf_mon_dev->pat;
	mem_size = perf_mon_dev->mem_size;
	loop_no_cover_size = readl(perf_mon_dev->regs + PERF_MONITOR_LOOP_RD_BACK_END_ADDR);
	loop_cover_size = readl(perf_mon_dev->regs + PERF_MONITOR_LOOP_RD_BACK_ADDR);
	loop_bottom_size = mem_size - loop_cover_size;
	cover_flag = readl(perf_mon_dev->regs + PERF_MONITOR_LOOP_RD_BACK_ADDR_VALID);

	ktime_get_real_ts64(&ts);
	time64_to_tm(ts.tv_sec, 0, &tm);

	sw_time = ktime_to_ns(ktime_get());

	snprintf(fpath, sizeof(fpath), "%s/perf_%02d_%02d_%02d_%02d_%02d_%06lu_%llu.bin",
					SAVE_FILE_PATH,
					tm.tm_mon + 1, tm.tm_mday,
					tm.tm_hour, tm.tm_min,
					tm.tm_sec, ts.tv_nsec/1000,
					sw_time);

	pfile->fpath = fpath;
	dev_info(perf_mon_dev->dev, "path is %s\n", fpath);

	if (pattern == ONE_SHOT_MODE && perf_mon_dev->datasize != 0) {
		size = perf_mon_dev->datasize;
		dev_info(perf_mon_dev->dev, "pattern is %d, address is 0x%llx, size is 0x%llx\n",
				pattern, perf_mon_dev->base_addr, size);
	}
	if (pattern == LOOP_MODE) {
#ifndef CONFIG_XRING_PERF_MONITOR_V2
		if (!cover_flag)
			size = loop_no_cover_size;
		else
			size = loop_cover_size;
#else
		if (!cover_flag)
			size = loop_no_cover_size + S_ONE_FRAME_SIZE;
		else
			size = loop_cover_size + S_ONE_FRAME_SIZE;
#endif

		dev_info(perf_mon_dev->dev, "pattern is %d, size is 0x%llx, cover_flag is %d\n",
				pattern, size, cover_flag);
	}

	file = filp_open(pfile->fpath, O_RDWR | O_CREAT, 0644);
	if (IS_ERR(file)) {
		dev_err(perf_mon_dev->dev, "Create file error!\n");
#ifdef CONFIG_XRING_PERF_MONITOR_V2
		if (perf_mon_dev->save_type == SMMU_ENABLE)
			perf_smmu_release(perf_mon_dev->dev);
#endif
		return PTR_ERR(file);
	}

	pos = file->f_pos;
	filp_close(file, NULL);

	pfile->size = size;
	pfile->loop_cover_offset = loop_cover_size;
	pfile->loop_bottom_size = loop_bottom_size;
	pfile->pos = pos;
	pfile->cover_flag = cover_flag;

	return 0;
}

/* Write data from base address */
static int file_create(void *buf, u64 size, loff_t pos)
{
	struct perf_mon *perf_mon_dev = get_perf_monitor();
	struct perf_save_file *pfile;
	struct file *file = NULL;
	const char *path;
	ssize_t ret;

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}
	pfile = perf_mon_dev->pfile;
	path = pfile->fpath;

	pr_info("size = 0x%llx", size);

	file = filp_open(path, O_RDWR | O_CREAT, 0644);
	if (IS_ERR(file)) {
		dev_err(perf_mon_dev->dev, "Create file top error!\n");
		return PTR_ERR(file);
	}

	ret = __kernel_write(file, buf, size, &pos);
	if (ret != (ssize_t)size) {
		dev_err(perf_mon_dev->dev, "Failed to write to file!\n");
		filp_close(file, NULL);
		return -EINVAL;
	}

	filp_close(file, NULL);
	dev_info(perf_mon_dev->dev, "Data file has been created!\n");

	return 0;
}

static int perf_monitor_save_to_file(void *buf)
{
	struct perf_save_file *pfile;
	loff_t pos;
	int pattern;
	int filetop;
	int filebottom;
	int fileheader;
	int cover_flag;
	u64 loop_cover_addr;
	u64 loop_bottom_size;
	u64 loop_bottom_offset;
	u64 size;
	struct perf_mon *perf_mon_dev = get_perf_monitor();

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}
	pfile = perf_mon_dev->pfile;
	pos = pfile->pos;
	size = pfile->size;
	cover_flag = pfile->cover_flag;
	loop_cover_addr = pfile->loop_cover_offset;
	loop_bottom_offset = pfile->loop_bottom_size;
	pattern = perf_mon_dev->pat;

	pr_info("buf = %p, size = 0x%llx, loop_cover_addr = 0x%llx, loop_bottom_offset = 0x%llx",
			buf, size, loop_cover_addr, loop_bottom_offset);

	// before cpu read, invalid cacheline range data
#ifndef CONFIG_XRING_PERF_MONITOR_V2
	dma_sync_single_for_cpu(perf_mon_dev->dev, perf_mon_dev->base_addr,
		size, DMA_FROM_DEVICE);
#endif

	/*For one-shot mode and loop mode when data is not covered*/
	if (pattern == ONE_SHOT_MODE || (pattern == LOOP_MODE && cover_flag == 0)) {
		filetop = file_create(buf, size + RESERVE_MEM_SIZE, pos);
		if (filetop) {
			dev_err(perf_mon_dev->dev, "failed to get top file!\n");
			goto file_reate_err;
		}
	}

	/*For loop mode when data is covered*/
	if (pattern == LOOP_MODE && cover_flag != 0) {
		fileheader = file_create(buf, RESERVE_MEM_SIZE, pos);
		if (fileheader) {
			dev_err(perf_mon_dev->dev, "failed to get header file!\n");
			goto file_reate_err;
		}

		pos += (loff_t)RESERVE_MEM_SIZE;
#ifndef CONFIG_XRING_PERF_MONITOR_V2
		loop_bottom_size = loop_bottom_offset + F_ONE_FRAME_SIZE;
#else
		loop_bottom_size = loop_bottom_offset + S_ONE_FRAME_SIZE;
#endif
		filebottom = file_create(buf + size + RESERVE_MEM_SIZE, loop_bottom_size, pos);
		if (filebottom) {
			dev_err(perf_mon_dev->dev, "failed to get bottom file!\n");
			goto file_reate_err;
		}

		pos += (loff_t)loop_bottom_size;
		filetop = file_create(buf + RESERVE_MEM_SIZE, size, pos);
		if (filetop) {
			dev_err(perf_mon_dev->dev, "failed to get top file!\n");
			goto file_reate_err;
		}
	}
	return 0;

file_reate_err:
#ifdef CONFIG_XRING_PERF_MONITOR_V2
	if (perf_mon_dev->save_type == SMMU_ENABLE)
		perf_smmu_release(perf_mon_dev->dev);
#endif
	return -EINVAL;
}

static int perf_save_file(void)
{
	struct perf_mon *perf_mon_dev = get_perf_monitor();
	char *mem;
	int file_cfg_ret = 0;
	int save_to_file_ret = 0;

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}
	mem = perf_mon_dev->mem;

	file_cfg_ret = perf_save_file_cfg();
	if (file_cfg_ret) {
		dev_err(perf_mon_dev->dev, "failed to finish save file config!\n");
		return file_cfg_ret;
	}
	pr_info("-----save file config finished-----\n");

	save_to_file_ret = perf_monitor_save_to_file(mem);
	if (save_to_file_ret) {
		dev_err(perf_mon_dev->dev, "failed to save data to file!\n");
		return save_to_file_ret;
	}

#ifdef CONFIG_XRING_PERF_MONITOR_V2
	if (perf_mon_dev->save_type == SMMU_ENABLE)
		perf_smmu_release(perf_mon_dev->dev);
#endif

	pr_info("Successfully save data file!\n");
	return 0;
}

static void perf_save_work(struct work_struct *work)
{
	perf_save_file();
}

static void interrupt_mask(void)
{
	u32 mask = 0;
	struct perf_mon *perf_mon_dev = get_perf_monitor();

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return;
	}

#ifndef CONFIG_XRING_PERF_MONITOR_V2
	mask = readl(perf_mon_dev->regs + PERF_MONITOR_IRQ_IRQ_INT_MASK);
	mask &= ~(DATA_IRQ);
	writel(mask, perf_mon_dev->regs + PERF_MONITOR_IRQ_IRQ_INT_MASK);
#else
	mask = readl(perf_mon_dev->regs + PERF_MONITOR_IRQ_INT_MASK);
	mask &= ~(DATA_IRQ);
	writel(mask, perf_mon_dev->regs + PERF_MONITOR_IRQ_INT_MASK);
#endif
}

static irqreturn_t perf_monitor_interrupt(int irq, void *dev_id)
{
#ifndef CONFIG_XRING_PERF_MONITOR_V2
	u32 common_val;
#endif
	u32 irq_val;
	struct perf_mon *perf_struct = dev_id;
	struct perf_mon *perf_mon_dev = get_perf_monitor();

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return 0;
	}

#ifndef CONFIG_XRING_PERF_MONITOR_V2
	irq_val = readl(perf_struct->regs + PERF_MONITOR_IRQ_IRQ_INT_STATUS);

	pr_info("intr start, irq_val = 0x%08x\n", irq_val);

	writel(CLEAR_INT, perf_struct->regs + PERF_MONITOR_IRQ_IRQ_INT_RAW);

	if (irq_val & PERF_MONITOR_IRQ_IRQ_INT_STATUS_PERF_DATA_ERROR_STATUS_MASK)
		dev_info(perf_mon_dev->dev, "Perf data error interrupt occurs\n");

	if (irq_val & PERF_MONITOR_IRQ_IRQ_INT_STATUS_STAT_PD_FLAG_STATUS_MASK)
		dev_info(perf_mon_dev->dev, "Perf pd flag interrupt occurs\n");

	if (irq_val & PERF_MONITOR_IRQ_IRQ_INT_STATUS_BRESP_PULSE_STATUS_MASK)
		dev_info(perf_mon_dev->dev, "Perf bresp pulse interrupt occurs\n");

	g_startflag = 0;

	if (irq_val & PERF_MONITOR_IRQ_IRQ_INT_STATUS_PERF_DATA_INT_STATUS_MASK) {
		common_val = readl(perf_struct->regs + PERF_MONITOR_P_COMMON);
		common_val &= ~REG_WIN_EN;  // clear reg_win_en
		writel(common_val, perf_struct->regs + PERF_MONITOR_P_COMMON);

		dev_info(perf_mon_dev->dev, "Perf data %d mode occurs.(0:loop,4:oneshot)\n",
				(readl(perf_struct->regs + PERF_MONITOR_P_COMMON) & LOOP_MODE_BIT));

		schedule_work(&perf_struct->work);
	}
#else
	irq_val = readl(perf_struct->regs + PERF_MONITOR_IRQ_INT_STATUS);

	pr_info("intr start, irq_val = 0x%08x\n", irq_val);

	writel(CLEAR_INT, perf_struct->regs + PERF_MONITOR_IRQ_INT_RAW);

	if (irq_val & PERF_MONITOR_IRQ_INT_STATUS_PERF_DATA_ERROR_STATUS_MASK)
		dev_info(perf_mon_dev->dev, "Perf data error interrupt occurs\n");

	if (irq_val & PERF_MONITOR_IRQ_INT_STATUS_STAT_PD_FLAG_STATUS_MASK)
		dev_info(perf_mon_dev->dev, "Perf pd flag interrupt occurs\n");

	if (irq_val & PERF_MONITOR_IRQ_INT_STATUS_BRESP_PULSE_STATUS_MASK)
		dev_info(perf_mon_dev->dev, "Perf bresp pulse interrupt occurs\n");

	g_startflag = 0;

	if (irq_val & PERF_MONITOR_IRQ_INT_STATUS_PERF_DATA_INT_STATUS_MASK) {
		dev_info(perf_mon_dev->dev, "Perf data %d mode occurs.(0:loop,1:oneshot)\n",
				(readl(perf_struct->regs + PERF_MONITOR_P_MODE) & P_LOOP_MODE_BIT));

		schedule_work(&perf_struct->work);
	}
#endif

	return IRQ_HANDLED;
}

#ifdef CONFIG_XRING_PERF_MONITOR_V2
static int perf_xring_smmu_sid_set(struct device *dev, struct perf_mon *perf_struct)
{
	void __iomem *pctrl_sid_addr;
	void __iomem *pctrl_ssid_addr;
	void __iomem *pctrl_ssidv_addr;

	pctrl_sid_addr = devm_ioremap(dev, ACPU_PERI_PCTRL + PCTRL_PERFCTRL_NS_SID0,
	PCTRL_PERFCTRL_NS_SID0_PERFCTRL_NS_SID0_MASK);
	writel(perf_struct->smmu_sid, pctrl_sid_addr);
	pctrl_ssid_addr = devm_ioremap(dev, ACPU_PERI_PCTRL + PCTRL_PERFCTRL_NS_SSID0,
	PCTRL_PERFCTRL_NS_SSID0_PERFCTRL_NS_SSID0_MASK);
	writel(perf_struct->smmu_ssid, pctrl_ssid_addr);
	pctrl_ssidv_addr = devm_ioremap(dev, ACPU_PERI_PCTRL + PCTRL_PERFCTRL_NS_SSIDV,
	PCTRL_PERFCTRL_NS_SSIDV_PERFCTRL_NS_SSIDV_MASK);
	writel(1, pctrl_ssidv_addr);

	return 0;
}

static int perf_smmu_init(struct device *dev, struct perf_mon *perf_struct)
{
	int ret = 0;
	dma_addr_t iova;
	u64 iova_len;
	const char *regulator_name = "peri_subsys";
	unsigned long size = PERF_SMMU_MEM;

	system_heap = dma_heap_find("system-uncached");
	if (IS_ERR_OR_NULL(system_heap)) {
		pr_err("dma heap find failed!\n");
		goto nomem;
	}

	dmabuf = dma_heap_buffer_alloc(system_heap, size, O_RDWR, 0);
	if (IS_ERR(dmabuf)) {
		pr_err("dma heap buffer alloc failed!\n");
		goto free_dmabuf;
	}

	attach = dma_buf_attach(dmabuf, dev);
	if (IS_ERR_OR_NULL(attach)) {
		pr_err("dma buf attach failed!\n");
		goto dma_detach;
	}

	sgt = dma_buf_map_attachment(attach, DMA_BIDIRECTIONAL);
	if (IS_ERR_OR_NULL(sgt)) {
		pr_err("dma buf map attachment failed!\n");
		goto dma_buf_unmap;
	}

	iova = sg_dma_address(sgt->sgl);
	iova_len = sg_dma_len(sgt->sgl);

	ret = dma_buf_vmap(dmabuf, &perf_kmap);
	if (ret < 0) {
		pr_err("dma buf vmap failed!\n");
		return -EINVAL;
	}

	master_regulator = regulator_get(dev, regulator_name);
	if (IS_ERR_OR_NULL(master_regulator)) {
		pr_err("regulator get %s fail\n", regulator_name);
		return -EINVAL;
	}

	ret = regulator_enable(master_regulator);
	if (ret < 0) {
		pr_err("Failed to enable %s regulator\n", regulator_name);
		goto disable;
	}
	pr_info("%s %s enable!\n", __func__, regulator_name);

	ret = xring_smmu_tbu_bypass(dev, "peri_smmu_tbu1_bypass", XRING_SMMU_TBU_BYPASS_DISABLE);
	if (ret < 0) {
		pr_err("Failed to disable tbu1 bypass\n");
		return ret;
	}

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
	if (ret < 0) {
		pr_err("smmu tcu power on failed!\n");
		goto tcu_power_down;
	}

	ret = xring_smmu_tbu_ctrl(dev, "peri_smmu_tbu1", XRING_SMMU_TBU_POWER_ON);
	if (ret < 0) {
		pr_err("smmu tbu power on failed!\n");
		goto tbu_power_down;
	}

	perf_xring_smmu_sid_set(dev, perf_struct);

	perf_struct->mem = perf_kmap.vaddr;
	perf_struct->base_addr = iova;
	perf_struct->mem_size = size - PERF_SMMU_MEM_SUPER;
	dev_info(dev, "perf_struct->mem=0x%p, iova=0x%llx, perf_struct->mem_size=0x%llx\n",
		perf_kmap.vaddr, iova, perf_struct->mem_size);

	dev_info(dev, "success to allocate pages!\n");

	return 0;

tbu_power_down:
	ret = xring_smmu_tbu_ctrl(dev, "peri_smmu_tbu1", XRING_SMMU_TBU_POWER_OFF);
	if (ret < 0) {
		pr_err("peri_smmu_tbu1 power off failed!\n");
		return ret;
	}
tcu_power_down:
	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret < 0) {
		pr_err("peri_smmu_tcu power off failed!\n");
		return ret;
	}
disable:
	regulator_disable(master_regulator);
dma_buf_unmap:
	dma_buf_unmap_attachment(attach, sgt, DMA_BIDIRECTIONAL);
dma_detach:
	dma_buf_detach(dmabuf, attach);
free_dmabuf:
	dma_heap_buffer_free(dmabuf);
nomem:
	dma_heap_put(system_heap);

	return ret;
}
#endif

#ifndef CONFIG_XRING_PERF_MONITOR_V2
static int perf_monitor_cfg_fed(struct perf_mon *perf_struct, u64 num_of_chn, enum pattern_type pattern,
			u32 accuracy, u32 time)
{
	int args_ret = 0;
	u32 val = 0;
	u32 chn_l = 0;
	u32 chn_h = 0;
	u32 addr_l = 0;
	u32 addr_h = 0;
	u32 chn_number = 0;
	u32 datacount = 0;
	u32 datasize = 0;
	u64 base_addr = perf_struct->base_addr;
	u64 mem_size = perf_struct->mem_size;
	u32 time_cnt = accuracy * ACCU_CONVERT;
	struct perf_mon *perf_mon_dev = get_perf_monitor();

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}

	args_ret = args_judgment(accuracy, pattern, time);
	if (args_ret) {
		dev_err(perf_struct->dev, "args are wrong!\n");
		return -EINVAL;
	}

	/* ----------open channels cfg---------- */
	chn_l = (num_of_chn & MSK_L);
	chn_h = ((num_of_chn & MSK_H) >> BIT_NUM);

	writel(chn_l, perf_struct->regs + PERF_MONITOR_P_MASK1);
	writel(chn_h, perf_struct->regs + PERF_MONITOR_P_MASK2);

	while (num_of_chn != 0) {
		if ((num_of_chn & MARK_ONE) == CHANNEL_OPEN)
			chn_number += 1;
		num_of_chn >>= MARK_ONE;
	}

	/* ----------total number of open channels cfg---------- */
	val = readl(perf_struct->regs + PERF_MONITOR_P_COMMON);
	val |= (chn_number << PERF_MONITOR_P_COMMON_REG_CHN_NUM_SHIFT);
	writel(val, perf_struct->regs + PERF_MONITOR_P_COMMON);

	/* ----------times of looping, only in one-shot mode---------- */
	if (pattern == ONE_SHOT_MODE) {
		datacount = time * perf_mon_dev->time_shift / accuracy;
		writel(datacount, perf_struct->regs + PERF_MONITOR_WIN_LEN);
	}

	/* ----------pattern cfg---------- */
	val = readl(perf_struct->regs + PERF_MONITOR_P_COMMON);
	val |= (pattern << PERF_MONITOR_P_COMMON_REG_MODE_SEL_SHIFT);
	writel(val, perf_struct->regs + PERF_MONITOR_P_COMMON);

	/* ----------accuracy cfg---------- */
	val = readl(perf_struct->regs + PERF_MONITOR_P_COMMON);
	val |= (time_cnt << PERF_MONITOR_P_COMMON_REG_WIN_LEN_SHIFT);
	writel(val, perf_struct->regs + PERF_MONITOR_P_COMMON);
	memset(perf_struct->mem, 0, RESERVE_MEM_SIZE);
	writel(time_cnt, perf_struct->mem);
	// flush cache
	dma_sync_single_for_device(perf_struct->dev, base_addr,
		FLUSH_CACHE_SIZE, DMA_TO_DEVICE);
	pr_info("wr time_cnt = 0x%x to mem, flush cache; win_loop_num = 0x%x for oneshot:%d\n",
		time_cnt, datacount, pattern);

	/* ----------mem addr & size cfg---------- */
	addr_l = (base_addr & MSK_L) + RESERVE_MEM_SIZE; // reserve pre 32B for saving timecnt
	addr_h = ((base_addr & MSK_H) >> BIT_NUM);

	writel(addr_l, perf_struct->regs + PERF_MONITOR_P_BASE_ADDR_L);
	writel(addr_h, perf_struct->regs + PERF_MONITOR_P_BASE_ADDR_H);
	writel(mem_size, perf_struct->regs + PERF_MONITOR_P_ADDR_SIZE);
	pr_info("P_COMMON = 0x%x, addr_h = 0x%x, addr_l = 0x%x, mem_size = 0x%llx\n",
		readl(perf_struct->regs + PERF_MONITOR_P_COMMON), addr_h, addr_l, mem_size);

	datasize = datacount * chn_number * DATA_SIZE;
	perf_struct->datasize = datasize;
	perf_struct->pat = pattern;

	return 0;
}
#endif

/*******************************************************************************
 * Function:		perf_start
 * Description:		set perf monitor config and enable it
 * Input:		num_of_chn, pattern, accuracy, time
 * Output:		NA
 * Return:		0
 ********************************************************************************/
int perf_start(u64 arg1, u64 arg2, u64 arg3, u64 arg4, u64 arg5, u64 arg6)
{
#ifndef CONFIG_XRING_PERF_MONITOR_V2
	u64 num_of_chn;
	int set_ddr_channel = 0;
#endif

	struct perf_mon *perf_mon_dev = get_perf_monitor();

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}

	pr_info("perf start!\n");
#ifdef CONFIG_XRING_PERF_MONITOR_V2
	int ret = 0;
#endif

#ifndef CONFIG_XRING_PERF_MONITOR_V2
	num_of_chn = (arg2 << BIT_NUM) | arg1;

	pr_info("num_of_chn = %llx\n", num_of_chn);
#endif

	if (!g_initflag) {
		dev_err(perf_mon_dev->dev, "perf probe init failed!\n");
		return -EINVAL;
	}

	if (g_startflag == 1) {
		dev_err(perf_mon_dev->dev, "failed to start perf is running...\n");
		return -EINVAL;
	}

#ifdef CONFIG_XRING_PERF_MONITOR_V2
	if (perf_mon_dev->save_type == SMMU_ENABLE) {
		pr_info("perf smmu perf_smmu_init start!\n");
		ret = perf_smmu_init(perf_mon_dev->dev, perf_mon_dev);
		if (ret != 0) {
			pr_err("perf smmu perf_smmu_init error!\n");
			return ret;
		}
	}
#endif

	g_startflag = 1;

#ifdef CONFIG_XRING_PERF_MONITOR_V2
	writel(BIT(PERI_CRG_CLKGT4_SET_GT_ACLK_PERFCTRL_SHIFT), perf_mon_dev->perf_clk_reg);
#else
	writel(perf_mon_dev->perf_reset_value, perf_mon_dev->perf_reset_reg);
	writel(perf_mon_dev->perf_clk_value, perf_mon_dev->perf_clk_reg);
#endif

	interrupt_mask();

#ifndef CONFIG_XRING_PERF_MONITOR_V2
	mid_set(perf_mon_dev);

	set_ddr_channel = ddr_channel_set();
	if (set_ddr_channel) {
		dev_err(perf_mon_dev->dev, "failed to set ddr channel!\n");
		return -EINVAL;
	}
#endif

	// first clear common cfg
	writel(0, perf_mon_dev->regs + PERF_MONITOR_P_COMMON);

#ifdef CONFIG_XRING_PERF_MONITOR_V2
	writel(0, perf_mon_dev->regs + PERF_MONITOR_P_STOP);
#endif

#ifndef CONFIG_XRING_PERF_MONITOR_V2
	perf_monitor_cfg_fed(perf_mon_dev, num_of_chn, (enum pattern_type)arg3, (u32)arg4, (u32)arg5);
#else
	perf_monitor_cfg_sed(perf_mon_dev, arg1, arg2, arg3, arg4, arg5, arg6);
#endif

	perf_monitor_enable(perf_mon_dev);

	return 0;
}

/*******************************************************************************
 * Function:		perf_stop
 * Description:		stop perf monitor, this is only used in loop mode
 * Input:		NA
 * Output:		NA
 * Return:		0
 ********************************************************************************/
int perf_stop(void)
{
	struct perf_mon *perf_mon_dev = get_perf_monitor();

	if (perf_mon_dev == NULL) {
		pr_err("failed to get perf_monitor!\n");
		return -ENOMEM;
	}

	perf_monitor_disable(perf_mon_dev);

	g_startflag = 0;

	dev_info(perf_mon_dev->dev, "Perf stop!\n");

	return 0;
}

static int dts_analy(struct device_node *np, struct perf_mon *perf_mon_dev)
{

#ifdef CONFIG_XRING_PERF_MONITOR_V2
	int i = 0;
	u32 val = 0;
	u32 reg_addr;
	u32 reg_val;
	u32 accu_convert;
	struct of_phandle_args iommu_spec;
	int crg_count_elems = 0;
	void __iomem *perfstat_crg_reg;
#endif
	int ret = 0;
	u32 perfctrl_reg_addr;
	u32 perfctrl_reg_value;
	void __iomem *perf_clk_reg;
	void __iomem *perf_reset_reg;

	perf_mon_dev->np = np;

#ifdef CONFIG_XRING_PERF_MONITOR_V2
	if (of_parse_phandle_with_args(np, "iommus", "#iommu-cells", 0, &iommu_spec)) {
		dev_err(perf_mon_dev->dev, "Failed to parse IOMMU specifier\n");
		return -EINVAL;
	}
	perf_mon_dev->smmu_sid = iommu_spec.args[0];
	perf_mon_dev->smmu_ssid = iommu_spec.args[1];

	dev_err(perf_mon_dev->dev, "smmu_sid = 0x%x smmu_ssid = 0x%x\n", perf_mon_dev->smmu_sid, perf_mon_dev->smmu_ssid);

	// perf cpu stat reset crg, fpga old version need, fpga new version not need
	crg_count_elems = of_property_count_u32_elems(np, "perfstat-reset-reg");
	if (crg_count_elems < 0) {
		dev_err(perf_mon_dev->dev, "No %s property found\n", "reset-reg");
		return -EINVAL;
	}

	for (i = 0; i < (crg_count_elems / 2); i++) {
		ret = of_property_read_u32_index(np, "perfstat-reset-reg", i * 2, &reg_addr);
		if (ret < 0) {
			dev_err(perf_mon_dev->dev, "failed to get reg address!\n");
			return ret;
		}

		ret = of_property_read_u32_index(np, "perfstat-reset-reg", i * 2 + 1, &reg_val);
		if (ret < 0) {
			dev_err(perf_mon_dev->dev, "failed to get reg value!\n");
			return ret;
		}

		dev_info(perf_mon_dev->dev, "i is %d, crg address is 0x%x, crg value is 0x%x\n",
			i, reg_addr, reg_val);

		perfstat_crg_reg = devm_ioremap(perf_mon_dev->dev, reg_addr, 0x100);
		if (!perfstat_crg_reg) {
			dev_err(perf_mon_dev->dev, "failed to map reset register\n");
			return -ENOMEM;
		}

		val = readl(perfstat_crg_reg);
		val |= reg_val;
		writel(val, perfstat_crg_reg);
	}
#endif

	ret = of_property_read_u32_index(np, "controller-reset", 0, &perfctrl_reg_addr);
	perf_reset_reg = devm_ioremap(perf_mon_dev->dev, perfctrl_reg_addr, 0x100);
	ret = of_property_read_u32_index(np, "controller-reset", 1, &perfctrl_reg_value);
	perf_mon_dev->perf_reset_reg = perf_reset_reg;
	perf_mon_dev->perf_reset_value = perfctrl_reg_value;
	dev_info(perf_mon_dev->dev, "perf_reset_reg is 0x%x, clk_reset_value is 0x%x\n",
	perfctrl_reg_addr, perfctrl_reg_value);

	ret = of_property_read_u32_index(np, "controller-clk", 0, &perfctrl_reg_addr);
	perf_clk_reg = devm_ioremap(perf_mon_dev->dev, perfctrl_reg_addr, 0x100);
	ret = of_property_read_u32_index(np, "controller-clk", 1, &perfctrl_reg_value);
	perf_mon_dev->perf_clk_reg = perf_clk_reg;
	perf_mon_dev->perf_clk_value = perfctrl_reg_value;
	dev_info(perf_mon_dev->dev, "perf_clk_reg is 0x%x, clk_reg_value is 0x%x\n",
	perfctrl_reg_addr, perfctrl_reg_value);

#ifdef CONFIG_XRING_PERF_MONITOR_V2
	ret = of_property_read_u32_index(np, "accu-convert", 0, &accu_convert);
	perf_mon_dev->accu_convert = accu_convert;
#endif

	dev_info(perf_mon_dev->dev, "success to analy dts file!\n");

	perf_mon_dev->save_type = SMMU_DISABLE;

#ifdef CONFIG_XRING_PERF_MONITOR_V2
	const char *model;
	struct device_node *root = of_find_node_by_path("/");

	if (!root) {
		pr_err("Failed to find root node\n");
		return -EINVAL;
	}

	ret = of_property_read_string(root, "model", &model);
	if (ret) {
		pr_err("Failed to read model property\n");
		of_node_put(root);
		return ret;
	}

	if (strstr(model, "EMU")) {
		perf_mon_dev->save_type = SMMU_DISABLE;
		pr_info("Model contains 'EMU': %s\n", model);
		pr_info("Data Saving via Reserved Memory Method\n");
	} else {
		perf_mon_dev->save_type = SMMU_ENABLE;
		pr_info("Model does not contain 'EMU': %s\n", model);
		pr_info("Data Saving via Smmu Method\n");
	}
	of_node_put(root);
#endif

	return 0;
}

static int perf_alloc_pages(struct device *dev, struct perf_mon *perf_struct)
{
	void *mem = NULL;
	struct device_node *node;
	phys_addr_t mem_phys;
	size_t mem_size;
	struct reserved_mem *rsv_mem = NULL;

	if (perf_struct->save_type == SMMU_ENABLE) {
		pr_err("perf smmu don't init here!\n");
		return 0;
	}

	node = of_parse_phandle(dev->of_node, "memory-region", 0);
	if (!node) {
		dev_err(dev, "no memory-region specified\n");
		return -EINVAL;
	}

	rsv_mem = of_reserved_mem_lookup(node);
	if (!rsv_mem) {
		pr_err("Xring heap: %s is not find in reserved memory list\n", node->name);
		return -ENOMEM;
	}

	mem_phys = rsv_mem->base;
	mem_size = rsv_mem->size;

	pr_info("start: 0x%llx, size: 0x%lx\n", mem_phys, mem_size);

	mem = memremap(mem_phys, mem_size, MEMREMAP_WB);
	if (!mem) {
		dev_err(dev, "failed to map device memory!\n");
		return -ENOMEM;
	}

	perf_struct->mem = mem;
	perf_struct->base_addr = mem_phys;
	perf_struct->mem_size = mem_size;

	dev_info(dev, "success to allocate pages!\n");

	return 0;
}

/*******************************************************************************
 * IOCTL Implementation
 * These functions provide user-space interface via ioctl
 * 单向命令下发，仅支持 START 和 STOP 命令
 ******************************************************************************/
static long perf_monitor_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	struct perf_ioctl_start_args args;
	int ret;

	(void)file;  /* unused parameter */

	switch (cmd) {
	case PERF_MONITOR_IOC_START:
		if (copy_from_user(&args, (void __user *)arg, sizeof(args))) {
			pr_err("Failed to copy ioctl start args from user\n");
			return -EFAULT;
		}

		pr_info("ioctl start: num_chan_l=0x%llx, num_chan_h=0x%llx, cfg_perf=0x%llx\n",
			args.num_chan_l, args.num_chan_h, args.cfg_perf);

		ret = perf_start(args.num_chan_l, args.num_chan_h, args.addr_start,
				 args.addr_end, args.cfg_perf, args.cfg_urgg);
		return ret;

	case PERF_MONITOR_IOC_STOP:
		pr_info("ioctl stop called\n");
		return perf_stop();

	default:
		pr_err("Unknown ioctl command: 0x%x\n", cmd);
		return -ENOTTY;
	}
}

static int perf_monitor_open(struct inode *inode, struct file *file)
{
	pr_info("perf_monitor device opened\n");
	return 0;
}

static int perf_monitor_release(struct inode *inode, struct file *file)
{
	pr_info("perf_monitor device closed\n");
	return 0;
}

static const struct file_operations g_perf_monitor_fops = {
	.owner = THIS_MODULE,
	.open = perf_monitor_open,
	.release = perf_monitor_release,
	.unlocked_ioctl = perf_monitor_ioctl,
};

static struct miscdevice perf_monitor_miscdev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "xr_perf_monitor",
	.fops = &g_perf_monitor_fops,
};

static int perf_monitor_probe(struct platform_device *pdev)
{
	int ret = 0;

	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;
	struct perf_mon *perf_struct = NULL;
	void *actrl_perf_disable_addr = NULL;
	u32 actrl_rsv_ns_16_offset;
	u32 acpu_lpis_actrl;

	ret = of_property_read_u32_index(np, "acpu_lpis_actrl", 0, &acpu_lpis_actrl);
	if (ret) {
		dev_err(dev, "failed to get acpu_lpis_actrl from dts!\n");
		return ret;
	}

	#ifdef CONFIG_XRING_PERF_MONITOR_V2
		actrl_rsv_ns_16_offset = SC_RSV_NS_BASE_16;
	#else
		actrl_rsv_ns_16_offset = LPIS_ACTRL_SC_RSV_NS_16;
	#endif

	actrl_perf_disable_addr = ioremap((acpu_lpis_actrl + actrl_rsv_ns_16_offset), 0x100);
	if (readl(actrl_perf_disable_addr) &
		LPIS_ACTRL_PERFMONITOR_REG_PERFMONITOR_DIS_MASK) {
		dev_info(dev, "perf should close.\n");
		return -EINVAL;
	}

	dev_info(dev, "Perf monitor loaded!\n");

	perf_struct = devm_kzalloc(dev, sizeof(struct perf_mon), GFP_KERNEL);
	if (!perf_struct)
		return -ENOMEM;
	dev_info(dev, "success to allocate perf_struct memory!\n");

	perf_struct->dev = dev;

	ret = dts_analy(np, perf_struct);
	if (ret) {
		dev_err(perf_struct->dev, "failed to analysis kernel dts!\n");
		return -EINVAL;
	}

	ret = perf_alloc_pages(dev, perf_struct);
	if (ret) {
		dev_err(dev, "failed to alloc pages:%d!\n", ret);
		return ret;
	}

	perf_struct->regs = devm_platform_ioremap_resource(pdev, 0);
	if (perf_struct->regs == NULL) {
		dev_err(dev, "Failed to ioremap device!\n");
		return -ENOMEM;
	}

	perf_struct->pfile = devm_kzalloc(dev, sizeof(struct perf_save_file), GFP_KERNEL);

	set_perf_monitor(perf_struct);

#ifndef CONFIG_XRING_PERF_MONITOR_V2
	ret = perf_regulator(dev);
	if (ret) {
		dev_err(perf_struct->dev, "failed to register regulator!\n");
		return -EINVAL;
	}
#endif

	ret = platform_get_irq_optional(pdev, 0);
	if (!ret) {
		dev_err(perf_struct->dev, "failed to get irq!\n");
		return -EINVAL;
	}

	if (ret > 0) {
		ret = request_irq(ret, perf_monitor_interrupt, IRQF_SHARED, pdev->name,
				perf_struct);
		if (ret) {
			dev_err(perf_struct->dev, "failed to request irq!\n");
			return ret;
		}
	} else {
		dev_err(perf_struct->dev, "No IRQ for perf monitor!\n");
		return ret;
	}
	INIT_WORK(&perf_struct->work, perf_save_work);

	platform_set_drvdata(pdev, perf_struct);

	ret = misc_register(&perf_monitor_miscdev);
	if (ret) {
		dev_err(dev, "Failed to register misc device: %d\n", ret);
		return ret;
	}
	dev_info(dev, "xr_perf_monitor misc device registered with minor %d\n",
		perf_monitor_miscdev.minor);

	g_initflag = 1;
	dev_info(dev, "perf monitor driver init success!\n");

	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0)
static int perf_monitor_remove(struct platform_device *pdev)
{
	int ret = 0;
	struct perf_mon *perf_struct = platform_get_drvdata(pdev);

	misc_deregister(&perf_monitor_miscdev);
	dev_info(perf_struct->dev, "xr_perf_monitor misc device unregistered\n");

	ret = platform_get_irq_optional(pdev, 0);
	if (!ret) {
		dev_err(perf_struct->dev, "failed to get irq!\n");
		return -EINVAL;
	}

#ifndef CONFIG_XRING_PERF_MONITOR_V2
	for (int i = 0; i < REGULATOR_MAX; ++i) {
		ret = regulator_unregister_notifier(perf_regulator_cb[i].my_regulator,
			&(perf_regulator_cb[i].my_notifier));
		if (ret)
			pr_err("Failed to unregister notifier: %d\n", ret);

		regulator_put(perf_regulator_cb[i].my_regulator);
	}
#endif

	devm_kfree(&pdev->dev, perf_struct);
	free_irq(ret, perf_struct);
	dev_info(perf_struct->dev, "perf monitor removed!\n");

	return 0;
}
#else
static void perf_monitor_remove(struct platform_device *pdev)
{
	int ret = 0;
	struct perf_mon *perf_struct = platform_get_drvdata(pdev);

	misc_deregister(&perf_monitor_miscdev);
	dev_info(perf_struct->dev, "xr_perf_monitor misc device unregistered\n");

	ret = platform_get_irq_optional(pdev, 0);
	if (!ret)
		dev_err(perf_struct->dev, "failed to get irq!\n");

#ifndef CONFIG_XRING_PERF_MONITOR_V2
	for (int i = 0; i < REGULATOR_MAX; ++i) {
		ret = regulator_unregister_notifier(perf_regulator_cb[i].my_regulator,
			&(perf_regulator_cb[i].my_notifier));
		if (ret)
			pr_err("Failed to unregister notifier: %d\n", ret);

		regulator_put(perf_regulator_cb[i].my_regulator);
	}
#endif

	devm_kfree(&pdev->dev, perf_struct);
	free_irq(ret, perf_struct);
	dev_info(perf_struct->dev, "perf monitor removed!\n");
}
#endif

static int perf_runtime_suspend(struct device *dev)
{
	return 0;
}

static int perf_runtime_resume(struct device *dev)
{
	return 0;
}

static const struct dev_pm_ops perf_monitor_pm_ops = {
	SET_RUNTIME_PM_OPS(
		perf_runtime_suspend,
		perf_runtime_resume,
		NULL)
};

static const struct of_device_id perf_of_match[] = {
	{ .compatible = "xring,perf_monitor", },
	{ /* sentinel */ }
};

MODULE_DEVICE_TABLE(of, perf_of_match);

static struct platform_driver dts_perf_driver = {
	.probe = perf_monitor_probe,
	.remove = perf_monitor_remove,
	.driver = {
		.name = DEV_NAME,
		.of_match_table = of_match_ptr(perf_of_match),
		.pm = &perf_monitor_pm_ops,
	},
};

module_platform_driver(dts_perf_driver);

MODULE_SOFTDEP("pre: xr_regulator");
// MODULE_IMPORT_NS("DMA_BUF");
MODULE_INFO(import_ns, "DMA_BUF");
MODULE_AUTHOR("GE PENGHUI");
MODULE_DESCRIPTION("Perf driver");
MODULE_LICENSE("GPL");
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0)
MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver);
#else
MODULE_IMPORT_NS("ANDROID_GKI_VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver");
#endif
