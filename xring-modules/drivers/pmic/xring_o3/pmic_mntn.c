// SPDX-License-Identifier: GPL-2.0-only
/*
 * Maintenance MPMIC exceptions
 * Record and process the exception info.
 *
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 */
#define pr_fmt(fmt)     "PMIC_MNTN: " fmt
#define dev_fmt(fmt)    pr_fmt(fmt)

#include <linux/platform_device.h>
#include <linux/of_platform.h>
#include <linux/regmap.h>
#include <linux/interrupt.h>
#include <linux/pm.h>
#include <linux/version.h>
#include <linux/of.h>
#include <linux/workqueue.h>
#include <linux/proc_fs.h>
#include <linux/wait.h>
#include <linux/sched.h>
#include <linux/ktime.h>
#include <linux/rtc.h>
#include <linux/uaccess.h>
#include <linux/kfifo.h>
#include "soc/xring/dfx_switch.h"
#include "soc/xring/dmd.h"
#include "soc/xring/xr_pmic.h"
#include "soc/xring/xr-pmic-spmi.h"
#include "soc/xring/xr_timestamp.h"
#include "dt-bindings/xring/common/mntn/mdr_pub.h"
#include "dt-bindings/xring/platform-specific/pmic/pmic_vbd_def.h"
#include "dt-bindings/xring/platform-specific/pmic/pmic_ctrl.h"
#include "dt-bindings/xring/platform-specific/pmic/intf_proc.h"
#include "dt-bindings/xring/platform-specific/pmic/coul1_ctrl.h"
#include "dt-bindings/xring/platform-specific/pmic/coul2_ctrl.h"
#include "dt-bindings/xring/platform-specific/pmic/rtc_ctrl.h"
#include "../xr_pmic_inner.h"

#define OCP_SCP_IRQ_NAME_SIZE 32
#define OCP_SCP_IRQ_NUM_MAX   32
#define LMS_CFG_VBD_FLG_INT_RAW_ADDR  0x330c
#define LMS_CFG_VBD_FLG_INT_MASK_ADDR 0x3310
#define LMS_CFG_PMU_INT_INT_MASK_ADDR 0x113c
#define LMS_CFG_SF_IRQ_INT_MASK_ADDR  0x331c
#define SPMI_PER_VBD_FLG_FORCE_ADDR   0x2808

#define MPMIC_EXCEPTION_INFO(_irq_name, _e_type) \
{\
	.irq_name = _irq_name,                                      \
	.info = {                                                   \
		.e_modid            = (u32)MODID_XR_AP_MPMIC_##_e_type, \
		.e_modid_end        = (u32)MODID_XR_AP_MPMIC_##_e_type, \
		.e_process_priority = MDR_OTHER,                        \
		.e_reboot_priority  = MDR_REBOOT_NO,                    \
		.e_notify_core_mask = MDR_AP,                           \
		.e_reset_core_mask  = 0,                                \
		.e_from_core        = MDR_AP,                           \
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,      \
		.e_exce_type        = XR_AP_PMU,                        \
		.e_exce_subtype     = XR_AP_PMU_MPMIC_##_e_type,        \
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,              \
		.e_from_module      = "XR_MPMIC",                       \
		.e_desc             = #_e_type,                         \
	},                                                          \
}

struct pmic_mdr_exception_info_s {
	const char *irq_name;
	struct mdr_exception_info_s info;
};

struct pmic_mntn_device;
struct ocp_scp_irq_info {
	int  irq;
	char name[OCP_SCP_IRQ_NAME_SIZE];
	struct pmic_mntn_device *mntn_dev;
	u32 mdr_modid;
};

struct pmic_mntn_device {
	struct device *dev;
	void __iomem *lms_cfg_regbase;
	void __iomem *spmi_per_regbase;
	struct regmap *spmi_reg;
	struct workqueue_struct *wq;

	int otmp_irq; /* over temp irq id */
	int vbd_irq;  /* vbat drop irq id */
	int mldo2_pon_timeout_irq; /* mldo2 pon timeout irq id */
	struct ocp_scp_irq_info ocp_scp_irqs[OCP_SCP_IRQ_NUM_MAX];
	int    ocp_scp_irq_num;
	bool   ocp_reset_system;
	struct dmd_client *ocp_dmd_client;
	struct dmd_client *otmp_dmd_client;

	/* vbd param */
	bool vbd2soc_enable;
	bool vbd2bw_enable;
	int vbd_enter_voltage; /* unit: mv */
	int vbd_exit_voltage;  /* unit: mv */
	u32 vbd_filter_time_sel;
	struct delayed_work vbd_work;
};

struct pmic_vbd_vol_reg_map {
	int voltage;
	int reg_sel;
};

static struct pmic_vbd_vol_reg_map pmic_vbd_enter_voltage_table[] = {
	{2500, PMIC_VBD_ENTER_VOLTAGE_2V5},
	{2600, PMIC_VBD_ENTER_VOLTAGE_2V6},
	{2700, PMIC_VBD_ENTER_VOLTAGE_2V7},
	{2800, PMIC_VBD_ENTER_VOLTAGE_2V8},
	{2900, PMIC_VBD_ENTER_VOLTAGE_2V9},
	{3000, PMIC_VBD_ENTER_VOLTAGE_3V0},
	{3200, PMIC_VBD_ENTER_VOLTAGE_3V2},
	{3300, PMIC_VBD_ENTER_VOLTAGE_3V3},
};

static struct pmic_vbd_vol_reg_map pmic_vbd_exit_voltage_table[] = {
	{2700, PMIC_VBD_EXIT_VOLTAGE_2V7},
	{2800, PMIC_VBD_EXIT_VOLTAGE_2V8},
	{2900, PMIC_VBD_EXIT_VOLTAGE_2V9},
	{3000, PMIC_VBD_EXIT_VOLTAGE_3V0},
	{3100, PMIC_VBD_EXIT_VOLTAGE_3V1},
	{3200, PMIC_VBD_EXIT_VOLTAGE_3V2},
	{3300, PMIC_VBD_EXIT_VOLTAGE_3V3},
	{3400, PMIC_VBD_EXIT_VOLTAGE_3V4},
};

static struct pmic_mdr_exception_info_s s_mpmic_mdr_tbl[] = {
	MPMIC_EXCEPTION_INFO("scp-buck8",    SCP_BUCK8),
	MPMIC_EXCEPTION_INFO("ocp-ldo_adc",  OCP_LDOADC),
	MPMIC_EXCEPTION_INFO("ocp-ldo_coul", OCP_LDOCOUL),
	MPMIC_EXCEPTION_INFO("ocp-buck8",    OCP_BUCK8),
	MPMIC_EXCEPTION_INFO("ocp-ulldo5",   OCP_ULLDO5),
	MPMIC_EXCEPTION_INFO("ocp-lldo3",    OCP_LLDO3),
	MPMIC_EXCEPTION_INFO("ocp-lldo4",    OCP_LLDO4),
	MPMIC_EXCEPTION_INFO("ocp-lldo5",    OCP_LLDO5),
	MPMIC_EXCEPTION_INFO("ocp-lldo6",    OCP_LLDO6),
	MPMIC_EXCEPTION_INFO("ocp-mldo1",    OCP_MLDO1),
	MPMIC_EXCEPTION_INFO("ocp-mldo2",    OCP_MLDO2),
	MPMIC_EXCEPTION_INFO("ocp-mldo4",    OCP_MLDO4),
	MPMIC_EXCEPTION_INFO("ocp-mldo5",    OCP_MLDO5),
	MPMIC_EXCEPTION_INFO("ocp-mldo6",    OCP_MLDO6),
	MPMIC_EXCEPTION_INFO("ocp-mldo7",    OCP_MLDO7),
	MPMIC_EXCEPTION_INFO("ocp-mldo9",    OCP_MLDO9),
	MPMIC_EXCEPTION_INFO("ocp-hldo2",    OCP_HLDO2),
	MPMIC_EXCEPTION_INFO("ocp-hldo3",    OCP_HLDO3),
	MPMIC_EXCEPTION_INFO("ocp-hldo4",    OCP_HLDO4),
	MPMIC_EXCEPTION_INFO("ocp-hldo5",    OCP_HLDO5),
	MPMIC_EXCEPTION_INFO("ocp-hldo6",    OCP_HLDO6),
	MPMIC_EXCEPTION_INFO("ocp-hldo7",    OCP_HLDO7),
};
#define MPMIC_MDR_EXCEPTION_NUM ARRAY_SIZE(s_mpmic_mdr_tbl)

/* proc log kfifo ring buffer */
#define MPMIC_LOG_BUF_SIZE 8192
#define MPMIC_LOG_PROC_NAME "mpmic_log"

static DEFINE_KFIFO(mpmic_log_fifo, char, MPMIC_LOG_BUF_SIZE);
static DEFINE_SPINLOCK(mpmic_log_lock);
static DECLARE_WAIT_QUEUE_HEAD(mpmic_log_waitq);
static struct proc_dir_entry *mpmic_log_proc_entry;

static __printf(1, 2) void mpmic_log_to_buffer(const char *fmt, ...)
{
	char buf[256];
	int len;
	ktime_t now;
	u64 sec;
	u32 nsec;
	u32 usec;
	u32 rtc_cnt = 0;
	struct rtc_time tm;
	unsigned long flags;
	int discard;
	va_list args;

	xr_pmic_reg_bulk_read(RTC_CTRL_RTC_TIME_0, &rtc_cnt, sizeof(rtc_cnt));
	now = xr_timestamp_gettime();
	sec = div_u64_rem(ktime_to_ns(now), NSEC_PER_SEC, &nsec);
	usec = nsec / USEC_PER_MSEC;
	rtc_time64_to_tm(rtc_cnt, &tm);

	len = snprintf(buf, sizeof(buf),
			"[%llu.%06u] %04d-%02d-%02d %02d:%02d:%02d ",
			sec, usec,
			tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
			tm.tm_hour, tm.tm_min, tm.tm_sec);
	if (len >= sizeof(buf))
		len = sizeof(buf) - 1;

	va_start(args, fmt);
	len += vsnprintf(buf + len, sizeof(buf) - len, fmt, args);
	va_end(args);
	if (len >= sizeof(buf))
		len = sizeof(buf) - 1;

	spin_lock_irqsave(&mpmic_log_lock, flags);
	/* Drop oldest data if not enough space */
	discard = len - kfifo_avail(&mpmic_log_fifo);
	if (discard > 0)
		kfifo_skip_count(&mpmic_log_fifo, discard);

	kfifo_in(&mpmic_log_fifo, buf, len);
	spin_unlock_irqrestore(&mpmic_log_lock, flags);

	wake_up_interruptible(&mpmic_log_waitq);
}

static ssize_t mpmic_log_proc_read(struct file *file, char __user *u_buf,
			     size_t count, loff_t *ppos)
{
	char tmp_buf[256];
	unsigned long flags;
	unsigned int out_len;
	size_t total = 0;
	int ret;

	ret = wait_event_interruptible(mpmic_log_waitq,
				       !kfifo_is_empty(&mpmic_log_fifo));
	if (ret)
		return ret;

	while (total < count) {
		spin_lock_irqsave(&mpmic_log_lock, flags);
		out_len = kfifo_out(&mpmic_log_fifo, tmp_buf,
				    min(sizeof(tmp_buf), count - total));
		spin_unlock_irqrestore(&mpmic_log_lock, flags);

		if (out_len == 0)
			break;

		if (copy_to_user(u_buf + total, tmp_buf, out_len)) {
			if (total == 0)
				return -EFAULT;
			break;
		}
		total += out_len;
	}

	return total;
}

static int mpmic_log_proc_open(struct inode *inode, struct file *file)
{
	return 0;
}

static int mpmic_log_proc_release(struct inode *inode, struct file *file)
{
	return 0;
}

static const struct proc_ops mpmic_log_proc_ops = {
	.proc_open = mpmic_log_proc_open,
	.proc_read = mpmic_log_proc_read,
	.proc_release = mpmic_log_proc_release,
};

/*
 * return 0 on fail
 * return the MDR modid on success
 */
static u32 get_mpmic_mdr_modid_by_irq_name(const char *irq_name)
{
	int i;

	for (i = 0; i < MPMIC_MDR_EXCEPTION_NUM; i++) {
		struct pmic_mdr_exception_info_s *mdr_info = &s_mpmic_mdr_tbl[i];

		if (strcmp(mdr_info->irq_name, irq_name) == 0)
			return mdr_info->info.e_modid;
	}

	return 0;
}

static void mpmic_mdr_unregister_exception(struct pmic_mntn_device *mntn_dev)
{
#if IS_ENABLED(CONFIG_XRING_MDR)
	int i;

	for (i = 0; i < MPMIC_MDR_EXCEPTION_NUM; i++) {
		struct mdr_exception_info_s *exception_info = &s_mpmic_mdr_tbl[i].info;

		mdr_unregister_exception(exception_info->e_modid);
	}
#endif
}

/*
 * return 0 on fail
 * return the MDR modid on success
 */
static int mpmic_mdr_register_exception(struct pmic_mntn_device *mntn_dev)
{
#if IS_ENABLED(CONFIG_XRING_MDR)
	u32 mdr_ocp_registered_id[MPMIC_MDR_EXCEPTION_NUM] = {0};
	size_t mdr_ocp_registered_cnt = 0;
	bool ocp_reset_system;
	int i;
	int ret;

	ocp_reset_system = is_switch_on(SWITCH_PMIC_OCP_SYS_RESET);

	for (i = 0; i < MPMIC_MDR_EXCEPTION_NUM; i++) {
		struct mdr_exception_info_s *exception_info = &s_mpmic_mdr_tbl[i].info;

		if (ocp_reset_system) {
			exception_info->e_reset_core_mask = MDR_AP;
			exception_info->e_reboot_priority = MDR_REBOOT_NOW;
		}
		ret = mdr_register_exception(exception_info);
		if (ret == 0) {
			dev_err(mntn_dev->dev, "register exception %s failed\n",
					exception_info->e_desc);
			ret = -EINVAL;
			goto err_mdr_register;
		}
		mdr_ocp_registered_id[mdr_ocp_registered_cnt] = exception_info->e_modid;
		mdr_ocp_registered_cnt++;
	}
	mntn_dev->ocp_reset_system = ocp_reset_system;
	pr_info("ocp_reset_system=%d\n", ocp_reset_system);

	return 0;

err_mdr_register:
	for (i = 0; i < mdr_ocp_registered_cnt; i++) {
		if (mdr_ocp_registered_id[i])
			mdr_unregister_exception(mdr_ocp_registered_id[i]);
	}
	return ret;
#else
	return 0;
#endif
}

#if IS_ENABLED(CONFIG_XRING_DMD)
static struct dmd_dev s_ocp_dmd_dev = {
	.name = "OCP",
	.module_name = "PMIC",
	.buff_size = DMD_MAX_LOG_SIZE,
	.fault_level = "CRITICAL",
};

static struct dmd_dev s_otmp_dmd_dev = {
	.name = "OTMP",
	.module_name = "PMIC",
	.buff_size = DMD_MAX_LOG_SIZE,
	.fault_level = "WARNING",
};
#endif

static void mpmic_dmd_unregister_client(struct pmic_mntn_device *mntn_dev)
{
#if IS_ENABLED(CONFIG_XRING_DMD)
	if (mntn_dev->ocp_dmd_client) {
		dmd_unregister_client(mntn_dev->ocp_dmd_client, &s_ocp_dmd_dev);
		mntn_dev->ocp_dmd_client = NULL;
	}

	if (mntn_dev->otmp_dmd_client) {
		dmd_unregister_client(mntn_dev->otmp_dmd_client, &s_otmp_dmd_dev);
		mntn_dev->otmp_dmd_client = NULL;
	}
#endif
}

static int mpmic_dmd_register_client(struct pmic_mntn_device *mntn_dev)
{
#if IS_ENABLED(CONFIG_XRING_DMD)
	struct dmd_client *client;

	client = dmd_register_client(&s_ocp_dmd_dev);
	if (!client) {
		dev_err(mntn_dev->dev, "ocp dmd client register fail\n");
		return -EIO;
	}
	mntn_dev->ocp_dmd_client = client;

	client = dmd_register_client(&s_otmp_dmd_dev);
	if (!client) {
		dev_err(mntn_dev->dev, "otmp dmd client register fail\n");
		mpmic_dmd_unregister_client(mntn_dev);
		return -EIO;
	}
	mntn_dev->otmp_dmd_client = client;
#endif
	return 0;
}

static int vbd_enter_voltage_to_reg_sel(u32 voltage)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(pmic_vbd_enter_voltage_table); i++) {
		if (voltage == pmic_vbd_enter_voltage_table[i].voltage)
			return pmic_vbd_enter_voltage_table[i].reg_sel;
	}

	pr_err("invalid vbd_enter_voltage %d\n", voltage);
	return -EINVAL;
}

static int vbd_reg_sel_to_enter_voltage(u32 reg_sel)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(pmic_vbd_enter_voltage_table); i++) {
		if (reg_sel == pmic_vbd_enter_voltage_table[i].reg_sel)
			return pmic_vbd_enter_voltage_table[i].voltage;
	}

	pr_err("invalid vbd_enter_voltage reg_sel %d\n", reg_sel);
	return -EINVAL;
}

static int vbd_exit_voltage_to_reg_sel(u32 voltage)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(pmic_vbd_exit_voltage_table); i++) {
		if (voltage == pmic_vbd_exit_voltage_table[i].voltage)
			return pmic_vbd_exit_voltage_table[i].reg_sel;
	}

	pr_err("invalid vbd_exit_voltage %d\n", voltage);
	return -EINVAL;
}

static int vbd_reg_sel_to_exit_voltage(int reg_sel)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(pmic_vbd_exit_voltage_table); i++) {
		if (reg_sel == pmic_vbd_exit_voltage_table[i].reg_sel)
			return pmic_vbd_exit_voltage_table[i].voltage;
	}

	pr_err("invalid vbd_exit_voltage reg_sel %d\n", reg_sel);
	return -EINVAL;
}

static int vbd_reg_to_filter_time_ns(int reg_val)
{
	int filter_time_ns = 0;

	switch (reg_val) {
	case PMIC_VBD_FILTER_TIME_500NS:
		filter_time_ns = 500;
		break;
	case PMIC_VBD_FILTER_TIME_5US:
		filter_time_ns = 5000;
		break;
	case PMIC_VBD_FILTER_TIME_10US:
		filter_time_ns = 10000;
		break;
	case PMIC_VBD_FILTER_TIME_500US:
		filter_time_ns = 500000;
		break;
	case PMIC_VBD_FILTER_TIME_1MS:
		filter_time_ns = 1000000;
		break;
	case PMIC_VBD_FILTER_TIME_2MS:
		filter_time_ns = 2000000;
		break;
	case PMIC_VBD_FILTER_TIME_3MS:
		filter_time_ns = 3000000;
		break;
	default:
		pr_err("invalid vbd_filter_time reg val %d\n", reg_val);
		return -EINVAL;
	}

	return filter_time_ns;
}

static int vbd_config_init_param(struct pmic_mntn_device *mntn_dev)
{
	struct xr_pmic_threshold_param threshold_param = {0};
	unsigned int reg_val = 0;
	int ret;

	/* config vbd en */
	ret = xr_pmic_reg_read(PMIC_CTRL_PCTRL_CONFIG30, &reg_val);
	if (ret) {
		pr_err("vbd_init: read pctrl_config30 reg failed(%d)\n", ret);
		return -EIO;
	}
	pr_debug("%s rd pctrl_config30 val=0x%x\n", __func__, reg_val);

	if (mntn_dev->vbd2soc_enable)
		reg_val &= ~BIT(PMIC_CTRL_PCTRL_CONFIG30_SW_SYS_VBD2SOC_MASK_SHIFT);
	else
		reg_val |= BIT(PMIC_CTRL_PCTRL_CONFIG30_SW_SYS_VBD2SOC_MASK_SHIFT);

	if (mntn_dev->vbd2bw_enable)
		reg_val &= ~BIT(PMIC_CTRL_PCTRL_CONFIG30_SW_SYS_VBD2BW_MASK_SHIFT);
	else
		reg_val |= BIT(PMIC_CTRL_PCTRL_CONFIG30_SW_SYS_VBD2BW_MASK_SHIFT);

	ret = xr_pmic_reg_write(PMIC_CTRL_PCTRL_CONFIG30, reg_val);
	if (ret) {
		pr_err("vbd_init: write pctrl_config30 reg failed(%d)\n", ret);
		return -EIO;
	}
	pr_debug("%s set pctrl_config30 val=0x%x\n", __func__, reg_val);

	/* config vbd filter_time */
	ret = xr_pmic_reg_read(INTF_PROC_INTF_CONFIG1, &reg_val);
	if (ret) {
		pr_err("vbd_init: read intf_config1 reg failed(%d)\n", ret);
		return -EIO;
	}
	pr_debug("%s rd intf_config1 val=0x%x\n", __func__, reg_val);
	reg_val &= ~INTF_PROC_INTF_CONFIG1_SW_SYS_UV_WARNING_FLTH_MASK;
	reg_val |= (mntn_dev->vbd_filter_time_sel << INTF_PROC_INTF_CONFIG1_SW_SYS_UV_WARNING_FLTH_SHIFT) &
		INTF_PROC_INTF_CONFIG1_SW_SYS_UV_WARNING_FLTH_MASK;
	ret = xr_pmic_reg_write(INTF_PROC_INTF_CONFIG1, reg_val);
	if (ret) {
		pr_err("vbd_init: write intf_config1 reg failed(%d)\n", ret);
		return -EIO;
	}
	pr_debug("%s set intf_config1 val=0x%x\n", __func__, reg_val);

	/* config vbd threshold */
	threshold_param.l1_enter_voltage = mntn_dev->vbd_enter_voltage;
	threshold_param.l1_exit_voltage = mntn_dev->vbd_exit_voltage;
	ret = xr_pmic_set_vbd_threshold(&threshold_param);
	if (ret) {
		pr_err("set vbd init threshold failed, ret=%d\n", ret);
		return ret;
	}

	return 0;
}

static int get_vbd_event(struct pmic_mntn_device *mntn_dev,
		unsigned int *vsys_vbd_evt,
		unsigned int *coul1_ocd_vbd_evt, unsigned int *coul2_ocd_vbd_evt)
{
	int ret;

	ret = regmap_read(mntn_dev->spmi_reg, PMIC_CTRL_PCTRL_EVENT_RECORD15,
			vsys_vbd_evt);
	if (ret) {
		pr_err("read vsys vbd event failed, ret=%d\n", ret);
		return ret;
	}

	ret = regmap_read(mntn_dev->spmi_reg, COUL1_CTRL_COUL1_OCD2VBD_EVT,
			coul1_ocd_vbd_evt);
	if (ret) {
		pr_err("read coul1_ocd vbd event failed, ret=%d\n", ret);
		return ret;
	}

	ret = regmap_read(mntn_dev->spmi_reg, COUL2_CTRL_COUL2_OCD2VBD_EVT,
			coul2_ocd_vbd_evt);
	if (ret) {
		pr_err("read coul2_ocd vbd event failed, ret=%d\n", ret);
		return ret;
	}

	/* clear event */
	if (*vsys_vbd_evt) {
		ret = regmap_write(mntn_dev->spmi_reg, PMIC_CTRL_PCTRL_EVENT_RECORD15,
				*vsys_vbd_evt);
		if (ret) {
			pr_err("clear vsys vbd event failed");
			return ret;
		}
	}
	if (*coul1_ocd_vbd_evt) {
		ret = regmap_write(mntn_dev->spmi_reg, COUL1_CTRL_COUL1_OCD2VBD_EVT,
				*coul1_ocd_vbd_evt);
		if (ret) {
			pr_err("clear coul1_ocd vbd event failed");
			return ret;
		}
	}
	if (*coul2_ocd_vbd_evt) {
		ret = regmap_write(mntn_dev->spmi_reg, COUL2_CTRL_COUL2_OCD2VBD_EVT,
				*coul2_ocd_vbd_evt);
		if (ret) {
			pr_err("clear coul2_ocd vbd event failed");
			return ret;
		}
	}

	return 0;
}

static void vbd_work_fn(struct work_struct *work)
{
	struct pmic_mntn_device *mntn_dev;
	u32 vbd_flg_raw;

	mntn_dev = container_of(work, struct pmic_mntn_device, vbd_work.work);

	/* wait vbd int_status cleared, then unmask vbd irq */
	vbd_flg_raw = readl(mntn_dev->lms_cfg_regbase + LMS_CFG_VBD_FLG_INT_RAW_ADDR);

	pr_debug("vbd_flg_raw=0x%x\n", vbd_flg_raw);
	mpmic_log_to_buffer("vbd_flg_raw=0x%x\n", vbd_flg_raw);

	if (!vbd_flg_raw) {
		/* unmask irq */
		writel(0x0, mntn_dev->lms_cfg_regbase + LMS_CFG_VBD_FLG_INT_MASK_ADDR);
		return;
	}

	/* delay 1s, then check the vbd_flg_raw again */
	queue_delayed_work(mntn_dev->wq, &mntn_dev->vbd_work,
			msecs_to_jiffies(1000));
}

static irqreturn_t vbd_irq_thread(int irq, void *data)
{
	struct pmic_mntn_device *mntn_dev = data;
	unsigned int vsys_vbd_evt = 0;
	unsigned int coul0_ocd_vbd_evt = 0;
	unsigned int coul1_ocd_vbd_evt = 0;
	int ret;

	ret = get_vbd_event(mntn_dev, &vsys_vbd_evt,
			&coul0_ocd_vbd_evt, &coul1_ocd_vbd_evt);
	if (ret) {
		pr_err("read vbd event failed, ret=%d\n", ret);
		return IRQ_HANDLED;
	}
	pr_debug("VBD intr: vsys_uv=%d, coul0_oc=%d, coul1_oc=%d\n",
			vsys_vbd_evt, coul0_ocd_vbd_evt, coul1_ocd_vbd_evt);

	/* append to proc ring buffer */
	mpmic_log_to_buffer("VBD intr: vsys_uv=%u, coul0_oc=%u, coul1_oc=%u\n",
			vsys_vbd_evt, coul0_ocd_vbd_evt, coul1_ocd_vbd_evt);

	/* mask irq */
	writel(0x1, mntn_dev->lms_cfg_regbase + LMS_CFG_VBD_FLG_INT_MASK_ADDR);

	queue_delayed_work(mntn_dev->wq, &mntn_dev->vbd_work, 0);

	return IRQ_HANDLED;
}

static int mpmic_vbd_init(struct pmic_mntn_device *mntn_dev)
{
	int ret;

	ret = vbd_config_init_param(mntn_dev);
	if (ret)
		return ret;

	INIT_DELAYED_WORK(&mntn_dev->vbd_work, vbd_work_fn);

	return 0;
}

static void mpmic_vbd_deinit(struct pmic_mntn_device *mntn_dev)
{
	cancel_delayed_work_sync(&mntn_dev->vbd_work);
}

static irqreturn_t otmp_irq_thread(int irq, void *data)
{
#if IS_ENABLED(CONFIG_XRING_DMD)
	struct pmic_mntn_device *mntn_dev = data;
#endif

	pr_err("over temp exception\n");

#if IS_ENABLED(CONFIG_XRING_DMD)
	dmd_client_record(mntn_dev->otmp_dmd_client,
			DMD_MPMIC_OTMP_ERROR_NO, "pmic over temp");
#endif

	return IRQ_HANDLED;
}

static irqreturn_t mldo2_pon_timeout_irq_thread(int irq, void *data)
{
	pr_err("MLDO2 power-on timeout! auto shutdown\n");
	return IRQ_HANDLED;
}

static irqreturn_t ocp_scp_irq_thread(int irq, void *data)
{
	struct ocp_scp_irq_info *irq_info = data;
	struct pmic_mntn_device *mntn_dev = irq_info->mntn_dev;

	pr_err("%s exception\n", irq_info->name);

	if (mntn_dev->ocp_reset_system) {
#if IS_ENABLED(CONFIG_XRING_MDR)
		mdr_syserr_process_for_ap(irq_info->mdr_modid, 0, 0);
#else
		pr_err("%s, mdr not support.\n", __func__);
#endif
	} else {
#if IS_ENABLED(CONFIG_XRING_DMD)
		dmd_client_record(mntn_dev->ocp_dmd_client, DMD_MPMIC_OCP_ERROR_NO,
				"%s", irq_info->name);
#else
		pr_err("%s, dmd not support.\n", __func__);
#endif
	}

	return IRQ_HANDLED;
}

static int of_parse_ocp_scp_info(struct platform_device *pdev,
		struct pmic_mntn_device *mntn_dev)
{
	struct device_node *np = pdev->dev.of_node;
	struct property *prop;
	const char *irq_name;
	int irq_num = 0;
	int ret;

	of_property_for_each_string(np, "interrupt-names", prop, irq_name) {
		if (!strncmp(irq_name, "ocp-", 4) || !strncmp(irq_name, "scp-", 4)) {
			struct ocp_scp_irq_info *irq_info;

			ret = platform_get_irq_byname(pdev, irq_name);
			if (ret < 0)
				return ret;

			irq_info = &mntn_dev->ocp_scp_irqs[irq_num];
			irq_info->mntn_dev = mntn_dev;
			irq_info->irq = ret;
			snprintf(irq_info->name, OCP_SCP_IRQ_NAME_SIZE, "mpmic_%s", irq_name);
			irq_info->mdr_modid = get_mpmic_mdr_modid_by_irq_name(irq_name);
			if (irq_info->mdr_modid == 0) {
				dev_err(&pdev->dev, "Fail to get %s MDR MODID\n", irq_name);
				return -EINVAL;
			}

			irq_num++;
			if (irq_num >= OCP_SCP_IRQ_NUM_MAX) {
				dev_err(&pdev->dev, "ocp_scp irq num %d >= %d\n",
						irq_num, OCP_SCP_IRQ_NUM_MAX);
				return -EINVAL;
			}
		}
	}
	mntn_dev->ocp_scp_irq_num = irq_num;

	return 0;
}

static int of_parse_vbd_param(struct platform_device *pdev,
		struct pmic_mntn_device *mntn_dev)
{
	struct device_node *np = pdev->dev.of_node;
	u32 u32_value = 0;
	int vbd_enter_voltage_sel;
	int vbd_exit_voltage_sel;
	int filter_time_ns;
	int ret;

	ret = of_property_read_u32(np, "vbd2soc_enable", &u32_value);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to parse vbd2soc_enable, ret=%d\n", ret);
		return ret;
	}
	if (u32_value != 0 && u32_value != 1) {
		dev_err(&pdev->dev, "Invalid vbd2soc_enable %d\n", u32_value);
		return -EINVAL;
	}
	mntn_dev->vbd2soc_enable = !!u32_value;

	ret = of_property_read_u32(np, "vbd2bw_enable", &u32_value);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to parse vbd2bw_enable, ret=%d\n", ret);
		return ret;
	}
	if (u32_value != 0 && u32_value != 1) {
		dev_err(&pdev->dev, "Invalid vbd2bw_enable %d\n", u32_value);
		return -EINVAL;
	}
	mntn_dev->vbd2bw_enable = !!u32_value;

	ret = of_property_read_u32(np, "vbd_enter_voltage", &vbd_enter_voltage_sel);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to parse vbd_enter_voltage, ret=%d\n", ret);
		return ret;
	}
	mntn_dev->vbd_enter_voltage = vbd_reg_sel_to_enter_voltage(vbd_enter_voltage_sel);
	if (mntn_dev->vbd_enter_voltage < 0) {
		dev_err(&pdev->dev, "invalid vbd_enter_voltage_sel %d\n", vbd_enter_voltage_sel);
		return -EINVAL;
	}

	ret = of_property_read_u32(np, "vbd_exit_voltage", &vbd_exit_voltage_sel);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to parse vbd_exit_voltage, ret=%d\n", ret);
		return ret;
	}
	mntn_dev->vbd_exit_voltage = vbd_reg_sel_to_exit_voltage(vbd_exit_voltage_sel);
	if (mntn_dev->vbd_exit_voltage < 0) {
		dev_err(&pdev->dev, "invalid vbd_exit_voltage_sel %d\n", vbd_exit_voltage_sel);
		return -EINVAL;
	}

	if (mntn_dev->vbd_exit_voltage <= mntn_dev->vbd_enter_voltage) {
		dev_err(&pdev->dev, "vbd exit_voltage %d mv <= enter_voltage %d mv\n",
				mntn_dev->vbd_exit_voltage, mntn_dev->vbd_enter_voltage);
		return -EINVAL;
	}

	ret = of_property_read_u32(np, "vbd_filter_time", &mntn_dev->vbd_filter_time_sel);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to parse vbd_filter_time, ret=%d\n", ret);
		return ret;
	}
	filter_time_ns = vbd_reg_to_filter_time_ns(mntn_dev->vbd_filter_time_sel);
	if (filter_time_ns < 0)
		return -EINVAL;

	dev_dbg(&pdev->dev, "vbd2soc_en:%d, vbd2bw_en:%d  voltage[%d mv - %d mv] filter time %d ns\n",
			mntn_dev->vbd2soc_enable, mntn_dev->vbd2bw_enable,
			mntn_dev->vbd_enter_voltage, mntn_dev->vbd_exit_voltage, filter_time_ns);

	return 0;
}

static int mpmic_of_parse_dts(struct platform_device *pdev,
		struct pmic_mntn_device *mntn_dev)
{
	int ret;

	ret = platform_get_irq_byname(pdev, "vbat_drop");
	if (ret < 0) {
		dev_err(&pdev->dev, "get vbat_drop irq failed(%d)\n", ret);
		return ret;
	}
	mntn_dev->vbd_irq = ret;

	ret = platform_get_irq_byname(pdev, "over_temp");
	if (ret < 0) {
		dev_err(&pdev->dev, "get over_temp irq failed(%d)\n", ret);
		return ret;
	}
	mntn_dev->otmp_irq = ret;

	ret = platform_get_irq_byname(pdev, "mldo2_pon_timeout");
	if (ret < 0) {
		dev_err(&pdev->dev, "get mldo2_pon_timeout irq failed(%d)\n", ret);
		return ret;
	}
	mntn_dev->mldo2_pon_timeout_irq = ret;

	ret = of_parse_ocp_scp_info(pdev, mntn_dev);
	if (ret < 0)
		return ret;

	ret = of_parse_vbd_param(pdev, mntn_dev);
	if (ret < 0)
		return ret;

	return 0;
}

static int pmic_mntn_register_irq(struct pmic_mntn_device *mntn_dev)
{
	struct device *dev = mntn_dev->dev;
	int idx;
	int ret;

	ret = devm_request_threaded_irq(dev, mntn_dev->otmp_irq, NULL,
			otmp_irq_thread, IRQF_ONESHOT, "mpmic_otmp", mntn_dev);
	if (ret < 0) {
		dev_err(dev, "Fail to request mpmic_otmp irq %d\n", mntn_dev->otmp_irq);
		return ret;
	}

	ret = devm_request_threaded_irq(dev, mntn_dev->vbd_irq, NULL,
			vbd_irq_thread, IRQF_ONESHOT, "mpmic_vbd", mntn_dev);
	if (ret < 0) {
		dev_err(dev, "Fail to request mpmic_vbd irq %d\n", mntn_dev->vbd_irq);
		return ret;
	}

	for (idx = 0; idx < mntn_dev->ocp_scp_irq_num; idx++) {
		struct ocp_scp_irq_info *irq_info = &mntn_dev->ocp_scp_irqs[idx];

		ret = devm_request_threaded_irq(dev, irq_info->irq, NULL,
				ocp_scp_irq_thread, IRQF_ONESHOT, irq_info->name, irq_info);
		if (ret < 0) {
			dev_err(dev, "Fail to request %s irq %d\n",
					irq_info->name, irq_info->irq);
			return ret;
		}
	}

	ret = devm_request_threaded_irq(dev, mntn_dev->mldo2_pon_timeout_irq, NULL,
			mldo2_pon_timeout_irq_thread, IRQF_ONESHOT,
			"mpmic_mldo2_pon_timeout", mntn_dev);
	if (ret < 0) {
		dev_err(dev, "Fail to request mldo2_pon_timeout irq %d\n",
				mntn_dev->mldo2_pon_timeout_irq);
		return ret;
	}

	/* unmask irq mask in lms_cfg */
	writel(0x0, mntn_dev->lms_cfg_regbase + LMS_CFG_VBD_FLG_INT_MASK_ADDR);
	writel(0x0, mntn_dev->lms_cfg_regbase + LMS_CFG_PMU_INT_INT_MASK_ADDR);
	writel(0x0, mntn_dev->lms_cfg_regbase + LMS_CFG_SF_IRQ_INT_MASK_ADDR);
	pr_debug("irq registered!\n");

	return 0;
}

static ssize_t vbd_param_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct pmic_mntn_device *mntn_dev = dev_get_drvdata(dev);
	struct xr_pmic_threshold_param threshold_param = {0};
	unsigned int reg_val;
	bool vbd2soc_en;
	bool vbd2bw_en;
	int enter_voltage;
	int exit_voltage;
	u32 filter_time_sel;
	int filter_time_ns;
	int ret;

	ret = xr_pmic_reg_read(PMIC_CTRL_PCTRL_CONFIG30, &reg_val);
	if (ret) {
		dev_err(mntn_dev->dev, "read config30 failed, ret=%d\n", ret);
		return ret;
	}
	if (reg_val & PMIC_CTRL_PCTRL_CONFIG30_SW_SYS_VBD2SOC_MASK_MASK)
		vbd2soc_en = 0;
	else
		vbd2soc_en = 1;

	if (reg_val & PMIC_CTRL_PCTRL_CONFIG30_SW_SYS_VBD2BW_MASK_MASK)
		vbd2bw_en = 0;
	else
		vbd2bw_en = 1;

	ret = xr_pmic_get_vbd_threshold(&threshold_param);
	if (ret) {
		dev_err(mntn_dev->dev, "get vbd threshold fail, ret=%d\n", ret);
		return ret;
	}

	enter_voltage = threshold_param.l1_enter_voltage;
	exit_voltage = threshold_param.l1_exit_voltage;

	ret = xr_pmic_reg_read(INTF_PROC_INTF_CONFIG1, &reg_val);
	if (ret) {
		dev_err(mntn_dev->dev, "read intf_config1 failed, ret=%d\n", ret);
		return ret;
	}
	filter_time_sel = (reg_val & INTF_PROC_INTF_CONFIG1_SW_SYS_UV_WARNING_FLTH_MASK) >>
		INTF_PROC_INTF_CONFIG1_SW_SYS_UV_WARNING_FLTH_SHIFT;
	filter_time_ns = vbd_reg_to_filter_time_ns(filter_time_sel);
	if (filter_time_ns < 0) {
		dev_err(mntn_dev->dev, "invlaid vbd filter_time_sel val %d\n", filter_time_sel);
		return -EINVAL;
	}

	return sysfs_emit(buf, "vbd2soc_en=%d\n"
			"vbd2bw_en=%d\n"
			"voltage_thresh=[%dmv-%dmv]\n"
			"filter_time=%d ns\n",
			vbd2soc_en, vbd2bw_en, enter_voltage, exit_voltage, filter_time_ns);
}
static DEVICE_ATTR_RO(vbd_param);

static struct attribute *pmic_mntn_attrs[] =  {
	&dev_attr_vbd_param.attr,
	NULL,
};

static const struct attribute_group pmic_mntn_attr_group = {
	.attrs = pmic_mntn_attrs,
};

static int pmic_mntn_suspend(struct device *dev)
{
	dev_info(dev, "%s ++\n", __func__);
	dev_info(dev, "%s --\n", __func__);

	return 0;
}

static int pmic_mntn_resume(struct device *dev)
{
	dev_info(dev, "%s ++\n", __func__);
	dev_info(dev, "%s --\n", __func__);

	return 0;
}

static const struct dev_pm_ops pmic_mntn_pm_ops = {
	LATE_SYSTEM_SLEEP_PM_OPS(pmic_mntn_suspend, pmic_mntn_resume)
};

static const struct of_device_id pmic_mntn_match_table[] = {
	{ .compatible = "xring,mpmic_mntn", },
	{}
};
MODULE_DEVICE_TABLE(of, pmic_mntn_match_table);

static int pmic_mntn_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct pmic_mntn_device *mntn_dev;
	struct regmap *regmap;
	u32 lms_cfg[2];
	u32 spmi_per[2];
	int ret;

	mntn_dev = devm_kzalloc(dev, sizeof(*mntn_dev), GFP_KERNEL);
	if (!mntn_dev)
		return -ENOMEM;

	ret = of_property_read_u32_array(dev->of_node, "xring,lms-cfg-base", lms_cfg, 2);
	if (ret < 0) {
		dev_err(dev, "Fail to parse lms-cfg-base, ret=%d\n", ret);
		return ret;
	}
	mntn_dev->lms_cfg_regbase = devm_ioremap(dev, lms_cfg[0], lms_cfg[1]);
	if (!mntn_dev->lms_cfg_regbase) {
		dev_err(dev, "can not remap lms_cfg!\n");
		return -ENOMEM;
	}

	ret = of_property_read_u32_array(dev->of_node, "xring,spmi-per-base", spmi_per, 2);
	if (ret < 0) {
		dev_err(dev, "Fail to parse spmi-per-base, ret=%d\n", ret);
		return ret;
	}
	mntn_dev->spmi_per_regbase = devm_ioremap(dev, spmi_per[0], spmi_per[1]);
	if (!mntn_dev->spmi_per_regbase) {
		dev_err(dev, "can not remap spmi_per!\n");
		return -ENOMEM;
	}

	regmap = dev_get_regmap(dev->parent, NULL);
	if (!regmap) {
		dev_err(dev, "dev_get_regmap failed\n");
		return -ENODEV;
	}
	mntn_dev->spmi_reg = regmap;
	mntn_dev->dev = dev;
	platform_set_drvdata(pdev, mntn_dev);

	ret = mpmic_of_parse_dts(pdev, mntn_dev);
	if (ret < 0)
		return ret;

	mntn_dev->wq = create_freezable_workqueue("pmic_mntn_wq");
	if (!mntn_dev->wq) {
		dev_err(dev, "create wq failed\n");
		return -ENOMEM;
	}

	ret = mpmic_mdr_register_exception(mntn_dev);
	if (ret < 0) {
		dev_err(dev, "mpmic_mdr_register_exception failed, ret=%d\n", ret);
		goto err_free_wq;
	}

	ret = mpmic_dmd_register_client(mntn_dev);
	if (ret < 0) {
		dev_err(dev, "mpmic_dmd_register_client failed, ret=%d\n", ret);
		goto err_mdr_unregister;
	}

	ret = mpmic_vbd_init(mntn_dev);
	if (ret < 0) {
		dev_err(dev, "vbd_init failed, ret=%d\n", ret);
		goto err_dmd_unregister;
	}

	ret = pmic_mntn_register_irq(mntn_dev);
	if (ret < 0) {
		dev_err(dev, "register irq failed, ret=%d\n", ret);
		goto err_vbd_deinit;
	}

	ret = sysfs_create_group(&mntn_dev->dev->kobj, &pmic_mntn_attr_group);
	if (ret)
		pr_err("sysfs_create_group fail\n");
	ret = sysfs_create_link(&THIS_MODULE->mkobj.kobj, &mntn_dev->dev->kobj, "mntn");
	if (ret)
		pr_err("sysfs_create_link fail\n");

	dev_dbg(dev, "probe success!\n");
	return 0;

err_vbd_deinit:
	mpmic_vbd_deinit(mntn_dev);
err_dmd_unregister:
	mpmic_dmd_unregister_client(mntn_dev);
err_mdr_unregister:
	mpmic_mdr_unregister_exception(mntn_dev);
err_free_wq:
	destroy_workqueue(mntn_dev->wq);
	return ret;
}

static void pmic_mntn_remove(struct platform_device *pdev)
{
	struct pmic_mntn_device *mntn_dev;

	mntn_dev = platform_get_drvdata(pdev);

	sysfs_remove_link(&THIS_MODULE->mkobj.kobj, "mntn");
	mpmic_vbd_deinit(mntn_dev);

	mpmic_dmd_unregister_client(mntn_dev);
	mpmic_mdr_unregister_exception(mntn_dev);

	if (mntn_dev->wq) {
		destroy_workqueue(mntn_dev->wq);
		mntn_dev->wq = NULL;
	}

	dev_dbg(&pdev->dev, "removed!\n");
}

static struct platform_driver pmic_mntn_driver = {
	.driver = {
		.name = "mntn_mpmic",
		.of_match_table = pmic_mntn_match_table,
		.pm = &pmic_mntn_pm_ops,
	},
	.probe = pmic_mntn_probe,
	.remove = pmic_mntn_remove,
};

int xr_pmic_mntn_init(void)
{
	int ret;

	mpmic_log_proc_entry = proc_create(MPMIC_LOG_PROC_NAME, 0440, NULL, &mpmic_log_proc_ops);
	if (!mpmic_log_proc_entry)
		pr_err("failed to create /proc/%s\n", MPMIC_LOG_PROC_NAME);

	ret = platform_driver_register(&pmic_mntn_driver);
	if (ret && mpmic_log_proc_entry) {
		proc_remove(mpmic_log_proc_entry);
		mpmic_log_proc_entry = NULL;
	}

	return ret;
}

void xr_pmic_mntn_exit(void)
{
	platform_driver_unregister(&pmic_mntn_driver);

	if (mpmic_log_proc_entry) {
		proc_remove(mpmic_log_proc_entry);
		mpmic_log_proc_entry = NULL;
	}
}

int xr_pmic_get_vbd_threshold(struct xr_pmic_threshold_param *threshold)
{
	unsigned int reg_val = 0;
	int enter_voltage_sel;
	int exit_voltage_sel;
	int ret;

	ret = xr_pmic_reg_read(INTF_PROC_GROUP_SYS_RG1, &reg_val);
	if (ret) {
		pr_err("get vbd voltage threshold reg failed, ret=%d\n", ret);
		return ret;
	}
	enter_voltage_sel = (reg_val & INTF_PROC_GROUP_SYS_RG1_SYS_VBD_FALLING_SEL_RG_MASK) >>
		INTF_PROC_GROUP_SYS_RG1_SYS_VBD_FALLING_SEL_RG_SHIFT;
	exit_voltage_sel = (reg_val & INTF_PROC_GROUP_SYS_RG1_SYS_VBD_RISING_SEL_RG_MASK) >>
		INTF_PROC_GROUP_SYS_RG1_SYS_VBD_RISING_SEL_RG_SHIFT;

	threshold->l1_enter_voltage = vbd_reg_sel_to_enter_voltage(enter_voltage_sel);
	if (threshold->l1_enter_voltage < 0) {
		pr_err("convert L1 enter_voltage_sel %d to voltage fail\n", enter_voltage_sel);
		return -EINVAL;
	}
	threshold->l1_exit_voltage = vbd_reg_sel_to_exit_voltage(exit_voltage_sel);
	if (threshold->l1_exit_voltage < 0) {
		pr_err("convert L1 exit_voltage_sel %d to voltage fail\n", exit_voltage_sel);
		return -EINVAL;
	}
	threshold->l2_enter_voltage = 0;

	return 0;
}
EXPORT_SYMBOL(xr_pmic_get_vbd_threshold);

int xr_pmic_set_vbd_threshold(struct xr_pmic_threshold_param *threshold)
{
	unsigned int reg_val;
	int enter_voltage_sel;
	int exit_voltage_sel;
	int ret;

	if (threshold->l1_exit_voltage <= threshold->l1_enter_voltage) {
		pr_err("vbd l1_exit_voltage %d mv <= l1_enter_voltage %d mv\n",
				threshold->l1_exit_voltage, threshold->l1_enter_voltage);
		return -EINVAL;
	}

	enter_voltage_sel = vbd_enter_voltage_to_reg_sel(threshold->l1_enter_voltage);
	if (enter_voltage_sel < 0) {
		pr_err("invalid VBD L1 enter voltage %d\n", threshold->l1_enter_voltage);
		return -EINVAL;
	}

	exit_voltage_sel = vbd_exit_voltage_to_reg_sel(threshold->l1_exit_voltage);
	if (exit_voltage_sel < 0) {
		pr_err("invalid VBD L1 exit voltage %d\n", threshold->l1_exit_voltage);
		return -EINVAL;
	}

	pr_debug("set VBD L1 voltage threshold %d mv - %d mv\n",
			threshold->l1_enter_voltage, threshold->l1_exit_voltage);

	reg_val = (enter_voltage_sel << INTF_PROC_GROUP_SYS_RG1_SYS_VBD_FALLING_SEL_RG_SHIFT) &
		INTF_PROC_GROUP_SYS_RG1_SYS_VBD_FALLING_SEL_RG_MASK;
	reg_val |= (exit_voltage_sel << INTF_PROC_GROUP_SYS_RG1_SYS_VBD_RISING_SEL_RG_SHIFT) &
		INTF_PROC_GROUP_SYS_RG1_SYS_VBD_RISING_SEL_RG_MASK;

	ret = xr_pmic_reg_write(INTF_PROC_GROUP_SYS_RG1, reg_val);
	if (ret) {
		pr_err("set vbd voltage threshold reg failed, ret=%d\n", ret);
		return ret;
	}

	return 0;
}
EXPORT_SYMBOL(xr_pmic_set_vbd_threshold);
