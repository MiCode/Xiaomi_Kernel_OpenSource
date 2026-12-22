// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of_address.h>
#include <linux/slab.h>
#include <linux/debugfs.h>
#include <linux/string.h>
#include <linux/of_platform.h>
#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/kstrtox.h>
#include <linux/arm-smccc.h>
#include <linux/version.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <soc/xring/vote_mng.h>
#include <dt-bindings/xring/platform-specific/vote_mng_define.h>
#include <soc/xring/doze.h>
#include <soc/xring/pm_comm.h>
#include <soc/xring/xr_timestamp.h>
#include "doze_private.h"
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/sys_ctrl.h>
#include <dt-bindings/xring/common/pm/include/sys_doze.h>
#include <dt-bindings/xring/common/pm/include/sys_pm_comm.h>
#include <dt-bindings/xring/platform-specific/pm/include/sys_pm_comm_plat.h>
#include <dt-bindings/xring/platform-specific/pm/include/sys_doze_plat.h>
#if (KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE)
#ifdef CONFIG_XRING_DOZE_O1
#include "xring_o1/doze_cfg.c"
#endif
#ifdef CONFIG_XRING_DOZE_O3
#include "xring_o3/doze_cfg.c"
#endif
#endif

#ifdef CONFIG_DEBUG_FS
static struct dentry *g_doze_vote_debug_dir;

void __iomem *g_vote_info;

static uint32_t sys_doze_vote_val(void)
{
	unsigned int val;

	val = readl(g_vote_info);
	return val;
}

static void is_vote(unsigned int voter_bit,
		    uint32_t sec_vote,
		    uint32_t usec_vote,
		    struct seq_file *s)
{
	u64 val;

	val = sys_state_reg_read(ACPU_SYS_CTRL_BASE + NOR2DOZ_SOFT_MSK);
	if (val & BIT(voter_bit))
		return;
	if (sec_vote & BIT(voter_bit) || usec_vote & BIT(voter_bit))
		return;
	xr_doze_print(s, " %s is unvote\n", g_sys_doze_hw_voter_label[voter_bit]);
}

static void doze_info_print(struct seq_file *s)
{
	uint32_t sec_vote;
	uint32_t usec_vote;
	uint32_t hi, low;
	unsigned int i;
	u64 val;

	xr_doze_print(s, "======doze cnt show======\n");
	xr_doze_print(s, "doze1 enter cnt: %lu!\n",
			((sys_state_reg_read(ACPU_SYS_CTRL_BASE + DOZE1_CNT_REG)) &
			 DOZE1_CNT_MASK) >> DOZE1_CNT_SHIFT);
	xr_doze_print(s, "doze2 enter cnt: %lu!\n",
			((sys_state_reg_read(ACPU_SYS_CTRL_BASE + DOZE2_CNT_REG)) &
			 DOZE2_CNT_MASK) >> DOZE2_CNT_SHIFT);

	hi = low = 0;
#ifdef SYS_CTRL_DOZE_ENTR_SOFT_STAT
	//xr_doze_print(s, "====doze min soft stat===\n");
	xr_doze_print(s, "enter doze minimum soft vote stat: 0x%x!\n",
			((uint32_t)sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_CTRL_DOZE_ENTR_SOFT_STAT)));
#endif
#ifdef SYS_CTRL_DOZE_ENTR_HARD_STAT
	//xr_doze_print(s, "====doze min hard stat===\n");
	xr_doze_print(s, "enter doze minimum hard vote stat: 0x%x!\n",
			((uint32_t)sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_CTRL_DOZE_ENTR_HARD_STAT)));
#endif
#ifdef SYS_CTRL_DOZE_ENTR_HARD_STAT0
	//xr_doze_print(s, "====doze min hard stat===\n");
	xr_doze_print(s, "enter doze minimum hard vote stat0: 0x%x!\n",
			((uint32_t)sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_CTRL_DOZE_ENTR_HARD_STAT0)));
	xr_doze_print(s, "enter doze minimum hard vote stat1: 0x%x!\n",
			((uint32_t)sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_CTRL_DOZE_ENTR_HARD_STAT1)));
#endif

#ifdef SYS_CTRL_DOZ1_STAT_CNT1
	hi = (uint32_t)sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_CTRL_DOZ1_STAT_CNT1)
		& SYS_CTRL_DOZ1_STAT_CNT1_DOZ1_STAT_CNT_1_MASK;
	low = (uint32_t)sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_CTRL_DOZ1_STAT_CNT0);
	xr_doze_print(s, "stay in doze1 duration: %llu us!\n",
		(((uint64_t)hi << 32)|low)*1000000/SYS_CTRL_CLK_FREQ);
#endif
#ifdef SYS_CTRL_DOZ2_STAT_CNT1
		hi = (uint32_t)sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_CTRL_DOZ2_STAT_CNT1)
			& SYS_CTRL_DOZ2_STAT_CNT1_DOZ2_STAT_CNT_1_MASK;
		low = (uint32_t)sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_CTRL_DOZ2_STAT_CNT0);
	xr_doze_print(s, "stay in doze2 duration: %llu us!\n",
		(((uint64_t)hi << 32)|low)*1000000/SYS_CTRL_CLK_FREQ);
#endif

	xr_doze_print(s, "=========================\n");
	xr_doze_print(s, "= state check           =\n");
	xr_doze_print(s, "= slow:   0x1a          =\n");
	xr_doze_print(s, "= normal: 0x10          =\n");
	xr_doze_print(s, "= suspend: 0x14         =\n");
	xr_doze_print(s, "= doze1:  0x11          =\n");
	xr_doze_print(s, "= doze2:  0x12          =\n");
	xr_doze_print(s, "=========================\n");
	val = sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_STAT_REG);
	xr_doze_print(s, "current state: 0x%llx!\n",
			((val) & SYS_STAT_CUR_MASK) >>
			SYS_STAT_CUR_SHIFT);
	xr_doze_print(s, "last state: 0x%llx!\n",
			((val) & SYS_STAT_LAST_MASK) >>
			SYS_STAT_LAST_SHIFT);

	xr_doze_print(s, "=======vote state========\n");
	val = sys_state_reg_read(ACPU_SYS_CTRL_BASE + DOZE_USEC_REG);
	usec_vote = val;
	xr_doze_print(s, "usec vote state: 0x%x!\n", usec_vote);
	val = sys_state_reg_read(ACPU_SYS_CTRL_BASE + DOZE_SEC_REG);
	sec_vote = val;
	xr_doze_print(s, "sec vote state: 0x%x!\n", sec_vote);

	for (i = DOZE_VOTER_MIN; i < DOZE_VOTER_MAX; i++)
		is_vote(i, sec_vote, usec_vote, s);
}

static ssize_t doze_all_vote_debug_file_read(struct file *file,
					     char __user *buf,
					     size_t size,
					     loff_t *offset)
{
	return 0;
}

static ssize_t doze_all_vote_debug_file_write(struct file *file,
					      const char __user *buf,
					      size_t size,
					      loff_t *offset)
{
	int val;
	unsigned int i;

	if (kstrtou32_from_user(buf, size, 0, &val))
		return -EINVAL;
	if (val == 1) {
		for (i = VOTER_DOZAP_AP_MIN; i < VOTER_DOZAP_AP_MAX; i++)
			sys_state_doz2nor_unvote(i);
		doze_info_print(NULL);
		xr_doze_print(NULL, " doze all vote success\n");
	} else {
		for (i = VOTER_DOZAP_AP_MIN; i < VOTER_DOZAP_AP_MAX; i++)
			sys_state_doz2nor_vote(i);
		doze_info_print(NULL);
		xr_doze_print(NULL, " doze all unvote success\n");
	}
	return size;
}

static const struct file_operations doze_all_vote_debug_fops = {
	.read = doze_all_vote_debug_file_read,
	.write = doze_all_vote_debug_file_write,
	.owner = THIS_MODULE,
};

static void doze_statistics_info_show(struct seq_file *s)
{
	unsigned int i;

	for (i = VOTER_DOZAP_AP_MIN; i < VOTER_DOZAP_AP_MAX; i++) {
		xr_doze_print(s, "master %s vote cnt %d\n",
				g_sys_doze_ap_voter_label[i],
				g_doze_ap_vote_info.vote_cnt[i]);
	}
	xr_doze_print(s, "%s vote cnt %d\n",
			g_sys_doze_hw_voter_label[DOZE_VOTER_AP],
			g_doze_ap_vote_info.vote_cnt[VOTER_DOZAP_AP_MAX]);

	for (i = 0; i < VOTER_DOZAP_AP_MAX; i++) {
		xr_doze_print(s, "%s vote stat %d\n",
				g_sys_doze_ap_voter_label[i],
				g_doze_ap_vote_info.cur_voter[i]);
	}
	xr_doze_print(s, "%s vote stat %d\n",
			g_sys_doze_hw_voter_label[DOZE_VOTER_AP],
			g_doze_ap_vote_info.ap_vote);
}

static void doze_dfx_reg_dump(struct seq_file *s)
{
	(void) s;
	// u64 val;

	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_ACC_CNT2);
	// xr_doze_print(s, "doze1 acc period :%#llx\n", val);
	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_ACC_CNT3);
	// xr_doze_print(s, "doze2 acc period :%#llx\n", val);
	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_SW_MIN2);
	// xr_doze_print(s, "nor 2 doz1 sw min :%#llx\n", val);
	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_SW_MAX2);
	// xr_doze_print(s, "nor 2 doz1 sw max :%#llx\n", val);
	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_SW_MIN3);
	// xr_doze_print(s, "doz1 2 nor sw min :%#llx\n", val);
	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_SW_MAX3);
	// xr_doze_print(s, "doz1 2 nor sw max :%#llx\n", val);
	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_SW_MIN4);
	// xr_doze_print(s, "nor 2 doz2 sw min :%#llx\n", val);
	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_SW_MAX4);
	// xr_doze_print(s, "nor 2 doz2 sw max :%#llx\n", val);
	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_SW_MIN5);
	// xr_doze_print(s, "doz2 2 nor sw min :%#llx\n", val);
	// val = sys_state_reg_read(ACPU_LMS_SYS_CTRL + SYS_CTRL_STAT_SW_MAX5);
	// xr_doze_print(s, "doz2 2 nor sw max :%#llx\n", val);
}

static int doze_info_show(struct seq_file *s, void *unused)
{
	seq_puts(s, "===============doze info===============\n");
	xr_doze_print(s, "doze print time %llu ns\n", (u64)xr_timestamp_gettime());//in ns
	doze_info_print(s);
	doze_statistics_info_show(s);
	doze_dfx_reg_dump(s);
	xr_doze_print(s, "doze info show success\n");
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(doze_info);

static ssize_t doze_bit_mask_read(struct file *file,
					 char __user *buf,
					 size_t size,
					 loff_t *offset)
{
	u64 val;

	val = sys_state_reg_read(ACPU_SYS_CTRL_BASE + NOR2DOZ_SOFT_MSK);
	xr_doze_print(NULL, "vote bit mask: 0x%llx success\n", val);
	return 0;
}

static ssize_t doze_bit_mask_write(struct file *file,
					  const char __user *buf,
					  size_t size,
					  loff_t *offset)
{
	u64 reg_val;
	int bit;
	int val;
	char args[MAX_ARGS_LEN + 1] = { 0 };
	char *arg1;
	char *arg2;
	int ret;
	char *buffer;
	char *delim = " ";

	ret = copy_from_user(args, buf, size);
	if (ret) {
		pr_err("copy args from user failed, ret = %d\n", ret);
		return -EFAULT;
	}
	buffer = (char *)args;
	arg1 = strsep(&buffer, delim);
	arg2 = strsep(&buffer, delim);

	if (kstrtou32(arg1, 10, &bit))
		return -EINVAL;
	if (kstrtou32(arg2, 10, &val))
		return -EINVAL;

	if (bit < 0 || bit >= 16) {
		pr_err("invalid mask bit %d\n", bit);
		return -EINVAL;
	}

	if (val != 0 && val != 1) {
		pr_err("invalid value %d\n", val);
		return -EINVAL;
	}
	reg_val = sys_state_reg_read(ACPU_SYS_CTRL_BASE + NOR2DOZ_SOFT_MSK);

	if (val == 0)
		val = ~BIT(bit) & reg_val;
	else
		val = BIT(bit) | reg_val;
	sys_state_reg_write(ACPU_SYS_CTRL_BASE + NOR2DOZ_SOFT_MSK, val);
	xr_doze_print(NULL, "vote bit %d mask add success\n", bit);
	return size;
}

static const struct file_operations doze_bit_mask_fops = {
	.read = doze_bit_mask_read,
	.write = doze_bit_mask_write,
	.owner = THIS_MODULE,
};

static ssize_t doze_single_vote_read(struct file *file,
					 char __user *buf,
					 size_t size,
					 loff_t *offset)
{
	u64 val;

	val = sys_state_reg_read(ACPU_SYS_CTRL_BASE + SYS_CTRL_NOR2DOZ_SOFT_VOTE_SEC);
	xr_doze_print(NULL, "sec vote : 0x%llx!\n", val);
	xr_doze_print(NULL, "usec vote : 0x%x!\n", sys_doze_vote_val());
	return 0;
}

static ssize_t doze_single_vote_write(struct file *file,
					  const char __user *buf,
					  size_t size,
					  loff_t *offset)
{
	unsigned int bit;
	int val;
	char args[MAX_ARGS_LEN + 1] = { 0 };
	char *arg1;
	char *arg2;
	int ret;
	char *buffer;
	char *delim = " ";

	ret = copy_from_user(args, buf, size);
	if (ret) {
		xr_doze_print(NULL, "copy args from user failed, ret = %d\n", ret);
		return -EFAULT;
	}
	buffer = (char *)args;
	arg1 = strsep(&buffer, delim);
	arg2 = strsep(&buffer, delim);

	if (kstrtou32(arg1, 10, &bit))
		return -EINVAL;
	if (kstrtou32(arg2, 10, &val))
		return -EINVAL;

	if (!is_valid_voter(bit)) {
		pr_err("invalid vote bit %d\n", bit);
		return -EINVAL;
	}

	if (val != 0 && val != 1) {
		pr_err("invalid value %d\n", val);
		return -EINVAL;
	}

	if (val == 0) {
		sys_state_doz2nor_unvote(bit);
		xr_doze_print(NULL, "unvote bit %d success\n", bit);
	} else {
		sys_state_doz2nor_vote(bit);
		xr_doze_print(NULL, "vote bit %d success\n", bit);
	}

	return size;
}

static const struct file_operations doze_single_vote_fops = {
	.read = doze_single_vote_read,
	.write = doze_single_vote_write,
	.owner = THIS_MODULE,
};

static void sys_state_shmem_info_print(struct seq_file *s)
{
	unsigned int i;
	unsigned int j;

	void __iomem *shmem_addr;
	struct doze_lpctrl_vote_info *lpctrl_addr;
	struct doze_xctrl_vote_info *xctrl_addr;
	struct doze_ap_vote_info *ap_addr = &g_doze_ap_vote_info;

	xr_doze_print(s, "struct lpctrl size %lu\n", sizeof(*lpctrl_addr));
	xr_doze_print(s, "struct xctrl size %lu\n", sizeof(*xctrl_addr));

	xr_doze_print(s, "get shmem addr\n");
	shmem_addr = ioremap_cache(SPM_SHMEM_ADDR, SPM_SHMEM_SIZE);
	xr_doze_print(s, "shmem addr %#llx\n", (unsigned long long) (shmem_addr));

	xr_doze_print(s, "set lpctrl struct addr\n");
	lpctrl_addr = (struct doze_lpctrl_vote_info *) (shmem_addr);
	xr_doze_print(s, "get lpctrl_addr %#llx\n", (unsigned long long) (lpctrl_addr));
	xr_doze_print(s, "set xctrl struct addr\n");
	xctrl_addr = (struct doze_xctrl_vote_info *) (shmem_addr +
			sizeof(struct doze_lpctrl_vote_info));
	xr_doze_print(s, "get xctrl_addr %#llx\n", (unsigned long long) (xctrl_addr));

	/* lpctrl info*/
	xr_doze_print(s, "===================\n");
	xr_doze_print(s, "here is lpctrl info\n");
	xr_doze_print(s, "===================\n");
	for (i = VOTER_DOZLP_LPCORE_MIN; i < VOTER_DOZLP_LPCORE_MAX; i++) {
		xr_doze_print(s, "master %s vote cnt %u\n", g_sys_doze_lp_voter_label[i],
			lpctrl_addr->vote_cnt[i]);
		xr_doze_print(s, "master %s in doze duration %llu us\n", g_sys_doze_lp_voter_label[i],
			lpctrl_addr->doze_dur[i]);//transit to us

		for (j = 0; j < SYS_DOZE_SAVE_CNT; j++)
			xr_doze_print(s, "vote time %d is %llu\n", j, lpctrl_addr->vote_time[i][j]);//transit to us
		xr_doze_print(s, "master %s vote stat is %u\n", g_sys_doze_lp_voter_label[i],
			(unsigned int)lpctrl_addr->cur_voter[i]);
	}

	xr_doze_print(s, "%s in doze duration %llu us\n", g_sys_doze_hw_voter_label[DOZE_VOTER_LPCORE],
		lpctrl_addr->doze_dur[VOTER_DOZLP_LPCORE_MAX]);//transit to us

	for (i = 0; i < SYS_DOZE_SAVE_CNT; i++) {
		xr_doze_print(s, "hwstat %u is %#x\n", i, lpctrl_addr->hw_state[i]);
		xr_doze_print(s, "softstat %u is %#x\n", i, lpctrl_addr->soft_state[i]);
		xr_doze_print(s, "enter cnt %u is %#x\n", i, lpctrl_addr->enter_cnt[i]);
	}

	xr_doze_print(s, "%s vote cnt %d\n", g_sys_doze_hw_voter_label[DOZE_VOTER_LPCORE],
		lpctrl_addr->vote_cnt[VOTER_DOZLP_LPCORE_MAX]);
	xr_doze_print(s, "%s vote stat is %u\n", g_sys_doze_hw_voter_label[DOZE_VOTER_LPCORE],
		(unsigned int)lpctrl_addr->lpctrl_vote);

	/* xctrl info */
	if (sizeof(g_sys_doze_xc_voter_label)) {
		xr_doze_print(s, "======================\n");
		xr_doze_print(s, "here is xctrl_cpu info\n");
		xr_doze_print(s, "======================\n");
		for (i = VOTER_DOZXC_XCTRL_MIN; i < VOTER_DOZXC_XCTRL_MAX; i++) {
			xr_doze_print(s, "master %s vote cnt %u\n", g_sys_doze_xc_voter_label[i],
				xctrl_addr->vote_cnt[i]);
			xr_doze_print(s, "master %s in doze duration %llu us\n", g_sys_doze_xc_voter_label[i],
				(xctrl_addr->doze_dur[i] * 1000000)/TIMESTAMP_FREQ);//transit to us

			for (j = 0; j < SYS_DOZE_SAVE_CNT; j++)
				xr_doze_print(s, "vote time %d is %llu\n",
					j, (xctrl_addr->vote_time[i][j] * 1000000)/TIMESTAMP_FREQ);//transit to us
			xr_doze_print(s, "master %s vote stat is %u\n", g_sys_doze_xc_voter_label[i],
				(unsigned int)xctrl_addr->cur_voter[i]);
		}

		xr_doze_print(s, "%s in doze duration %llu us\n", g_sys_doze_hw_voter_label[DOZE_VOTER_XCTRL_CPU],
			(xctrl_addr->doze_dur[VOTER_DOZXC_XCTRL_MAX] * 1000000)/TIMESTAMP_FREQ);//transit to us
	}

	for (i = 0; i < SYS_DOZE_SAVE_CNT; i++) {
		xr_doze_print(s, "hwstat %u is %#x\n", i, xctrl_addr->hw_state[i]);
		xr_doze_print(s, "softstat %u is %#x\n", i, xctrl_addr->soft_state[i]);
		xr_doze_print(s, "enter cnt %u is %d\n", i, xctrl_addr->enter_cnt[i]);
	}

	if (sizeof(g_sys_doze_xc_voter_label))
		xr_doze_print(s, "%s vote cnt %d\n", g_sys_doze_hw_voter_label[DOZE_VOTER_XCTRL_CPU],
			xctrl_addr->vote_cnt[VOTER_DOZXC_XCTRL_MAX]);

	xr_doze_print(s, "%s vote stat is %u\n", g_sys_doze_hw_voter_label[DOZE_VOTER_XCTRL_CPU],
		(unsigned int)xctrl_addr->xctrl_vote);

	/* ap info */
	xr_doze_print(s, "===================\n");
	xr_doze_print(s, "here is ap info\n");
	xr_doze_print(s, "===================\n");
	for (i = VOTER_DOZAP_AP_MIN; i < VOTER_DOZAP_AP_MAX; i++) {
		xr_doze_print(s, "master %s vote cnt %d\n", g_sys_doze_ap_voter_label[i],
			ap_addr->vote_cnt[i]);
		xr_doze_print(s, "master %s in doze duration %llu us\n", g_sys_doze_ap_voter_label[i],
			ap_addr->doze_dur[i]/1000);//transit to us

		for (j = 0; j < SYS_DOZE_SAVE_CNT; j++)
			xr_doze_print(s, "vote time %d is %llu\n", j, ap_addr->vote_time[i][j]/1000);//transit to us
		xr_doze_print(s, "master %s vote stat is %u\n", g_sys_doze_ap_voter_label[i],
			(unsigned int)ap_addr->cur_voter[i]);
	}

	xr_doze_print(s, "%s in doze duration %llu us\n", g_sys_doze_hw_voter_label[DOZE_VOTER_AP],
		ap_addr->doze_dur[VOTER_DOZAP_AP_MAX]/1000);//transit to us

	for (i = 0; i < SYS_DOZE_SAVE_CNT; i++) {
		xr_doze_print(s, "hwstat %u is %#x\n", i, ap_addr->hw_state[i]);
		xr_doze_print(s, "softstat %u is %#x\n", i, ap_addr->soft_state[i]);
		xr_doze_print(s, "enter cnt %u is %#x\n", i, ap_addr->enter_cnt[i]);
	}

	xr_doze_print(s, "%s vote cnt %d\n", g_sys_doze_hw_voter_label[DOZE_VOTER_AP],
		ap_addr->vote_cnt[VOTER_DOZAP_AP_MAX]);
	xr_doze_print(s, "%s vote stat is %u\n", g_sys_doze_hw_voter_label[DOZE_VOTER_AP],
		(unsigned int)ap_addr->ap_vote);
	iounmap(shmem_addr);
}

static int doze_vote_dump_show(struct seq_file *s, void *unused)
{
	seq_puts(s, "=========doze vote info=========\n");
	sys_state_votemng_lpctrl_shmem(PM_DOZE);
	sys_state_votemng_xctrl_shmem(PM_DOZE);
	sys_state_shmem_info_print(s);
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(doze_vote_dump);

void doze_vote_debugfs_init(void)
{
	struct dentry *debug_file = NULL;

	g_vote_info = ioremap(ACPU_SYS_CTRL_BASE + DOZE_USEC_REG, 4);
	g_doze_vote_debug_dir = debugfs_create_dir("doze_vote", NULL);
	if (IS_ERR_OR_NULL(g_doze_vote_debug_dir)) {
		pr_err("%s:%d doze_vote debug dir create err!\n", __func__, __LINE__);
		return;
	}
	/* vote/unvote test */
	debug_file = debugfs_create_file("doze_all_vote", 0644, g_doze_vote_debug_dir, NULL,
		&doze_all_vote_debug_fops);
	if (IS_ERR_OR_NULL(debug_file))
		pr_err("%s:%d doze_all_vote file create err!\n", __func__, __LINE__);

	/* show doze info */
	debug_file = debugfs_create_file("doze_info", 0444, g_doze_vote_debug_dir, NULL,
		&doze_info_fops);
	if (IS_ERR_OR_NULL(debug_file))
		pr_err("%s:%d doze_info file create err!\n", __func__, __LINE__);

	debug_file = debugfs_create_file("doze_bit_mask", 0644, g_doze_vote_debug_dir, NULL,
		&doze_bit_mask_fops);
	if (IS_ERR_OR_NULL(debug_file))
		pr_err("%s:%d doze_bit_mask file create err!\n", __func__, __LINE__);

	debug_file = debugfs_create_file("doze_single_vote", 0644, g_doze_vote_debug_dir, NULL,
		&doze_single_vote_fops);
	if (IS_ERR_OR_NULL(debug_file))
		pr_err("%s:%d doze_single_vote file create err!\n", __func__, __LINE__);

	debug_file = debugfs_create_file("doze_vote_dump", 0444, g_doze_vote_debug_dir, NULL,
		&doze_vote_dump_fops);
	if (IS_ERR_OR_NULL(debug_file))
		pr_err("%s:%d doze_vote_dump file create err!\n", __func__, __LINE__);
}

void doze_vote_debugfs_deinit(void)
{
	debugfs_remove_recursive(g_doze_vote_debug_dir);
	iounmap(g_vote_info);
	if (g_vote_info != NULL)
		g_vote_info = NULL;
}
#else

void doze_vote_debugfs_init(void)
{

}

void doze_vote_debugfs_deinit(void)
{

}

#endif /* CONFIG_DEBUG_FS */
