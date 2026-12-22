// SPDX-License-Identifier: GPL-2.0-only

#include <linux/types.h>
#include <linux/errno.h>
#include <linux/module.h>
#include <linux/sched.h>
#include <linux/workqueue.h>
#include <linux/atomic.h>
#include <linux/jiffies.h>
#include <linux/arm-smccc.h>
#include <soc/xring/securelib/securec.h>
#include <soc/xring/atf_shmem.h>
#include <soc/xring/xr_tsens.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <dt-bindings/xring/common/profile_monitor/include/pmonitor_typedef.h>
#include <dt-bindings/xring/platform-specific/profile_monitor/pmonitor_plat_def.h>
#include <linux/miscdevice.h>

#include <trace/hooks/sched.h>
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
#include <trace/events/power.h>
#else
#include <clock_trace.h>
#endif

#define DEV_BUF_LEN			20
#define TRACE_POLLING_MS		20
#define FREQ_TRACE_SIZE			100

struct xr_freq_trace_dev {
	bool trace_work_active;
	uint64_t trace_polling_ms;
	unsigned char name[DEV_BUF_LEN];
	struct miscdevice m_dev;
	struct delayed_work trace_work;
};

static struct xr_freq_trace_dev freq_trace_dev = {
	.trace_work_active = false,
	.trace_polling_ms = TRACE_POLLING_MS,
	.name = "xr_freq_trace",
};

static int freq_trace_info_get(struct freq_trace_info *info)
{
	int ret;
	char tmp_buf[FREQ_TRACE_SIZE];
	u64 size = 0;

	ret = get_atf_shm_size(&size);
	if (ret != 0)
		return ret;

	size = size > FREQ_TRACE_SIZE ? FREQ_TRACE_SIZE : size;

	ret = smc_shm_mode(FID_BL31_IP_FREQ_TRACE_DUMP, (char *)tmp_buf, size, TYPE_INOUT, 0);
	if (ret != 0)
		return ret;

	ret = memcpy_s((void *)info, sizeof(struct freq_trace_info), tmp_buf, sizeof(struct freq_trace_info));
	if (ret != 0)
		return -ENOMEM;

	return 0;
}

static void _ddr_trace(struct freq_trace_info *info)
{
	trace_clock_set_rate("ddr cur", info->ddr.ddr_freq_mhz, 0);
}

static void _gpu_trace(struct freq_trace_info *info)
{
	uint32_t i;
	char tmp_buf[DEV_BUF_LEN];

	for (i = 0; i < PMONITOR_GPU_NUM; i++) {
		snprintf(tmp_buf, sizeof(tmp_buf), "gpu%u %s", i, "cur");
		trace_clock_set_rate(tmp_buf, info->gpu.gpu_freq_mhz[i], 0);
		snprintf(tmp_buf, sizeof(tmp_buf), "gpu%u %s", i, "t-limit");
		trace_clock_set_rate(tmp_buf, info->gpu.gpu_thermal_limit_mhz[i], 0);
	}
}

static void _npu_trace(struct freq_trace_info *info)
{
	trace_clock_set_rate("npu_vdsp cur", info->npu.npu_vdsp_freq_mhz, 0);
	trace_clock_set_rate("npu_core cur", info->npu.npu_core_freq_mhz, 0);
	trace_clock_set_rate("npu t-limit", info->npu.npu_thermal_limit_mhz, 0);
}

static void _cpu_trace(struct freq_trace_info *info)
{
	uint32_t i;
	char tmp_buf[DEV_BUF_LEN];

	for (i = 0; i < L3_CLUSTER; i++) {
		snprintf(tmp_buf, sizeof(tmp_buf), "cluster%u %s", i, "cur");
		trace_clock_set_rate(tmp_buf, info->cpu.cpu_freq_mhz[i], 0);
		snprintf(tmp_buf, sizeof(tmp_buf), "cluster%u %s", i, "t-limit");
		trace_clock_set_rate(tmp_buf, info->cpu.cpu_thermal_limit_mhz[i], 0);
	}
	snprintf(tmp_buf, sizeof(tmp_buf), "dsu %s", "cur");
	trace_clock_set_rate(tmp_buf, info->cpu.cpu_freq_mhz[L3_CLUSTER], 0);
	snprintf(tmp_buf, sizeof(tmp_buf), "dsu %s", "t-limit");
	trace_clock_set_rate(tmp_buf, info->cpu.cpu_thermal_limit_mhz[L3_CLUSTER], 0);
}

static void _bcl_limit_trace(struct freq_trace_info *info)
{
	uint32_t i, bcl_state;
	char tmp_buf[DEV_BUF_LEN];
	char *bcl_name[5] = {
		[BCL_NPU_LIMIT_BIT] = "npu",
		[BCL_GPU_LIMIT_BIT] = "gpu",
		[BCL_CPUM_LIMIT_BIT] = "cpum",
		[BCL_CPUB_LIMIT_BIT] = "cpub",
	};

	for (i = BCL_NPU_LIMIT_BIT; i <= BCL_CPUB_LIMIT_BIT; i++) {
		bcl_state = (info->bcl_limit & (1 << i)) >> i;
		snprintf(tmp_buf, sizeof(tmp_buf), "%s %s", bcl_name[i], "bcl limited");
		trace_clock_set_rate(tmp_buf, bcl_state, 0);
	}
}

static void ip_freq_trace_dump(struct work_struct *work)
{
	int ret;
	u32 soc_power;
	struct freq_trace_info info;

	if (!freq_trace_dev.trace_work_active)
		return;

	ret = freq_trace_info_get(&info);
	if (ret < 0) {
		pr_err("freq trace err\n");
		return;
	}

	_ddr_trace(&info);
	_gpu_trace(&info);
	_npu_trace(&info);
	_cpu_trace(&info);

	_bcl_limit_trace(&info);

	//get bcl power supply
	soc_power = xr_thermal_bcl_soc_power_get();
	trace_clock_set_rate("power supply", soc_power, 0);

	mod_delayed_work(system_freezable_power_efficient_wq, &freq_trace_dev.trace_work,
		msecs_to_jiffies(freq_trace_dev.trace_polling_ms));
}

/* concurrency of multi-core scheduling delay work is ensured by mod_delayed_work */
static void android_vh_scheduler_tick(void *ununsed, struct rq *rq)
{
	if (trace_clock_set_rate_enabled()) {
		if (freq_trace_dev.trace_work_active)
			return;

		freq_trace_dev.trace_work_active = true;
		mod_delayed_work(system_freezable_power_efficient_wq, &freq_trace_dev.trace_work,
			msecs_to_jiffies(freq_trace_dev.trace_polling_ms));
	} else {
		freq_trace_dev.trace_work_active = false;
	}
}

static ssize_t xr_freq_trace_file_read(struct file *file,
					char __user *user_buf,
					size_t count,
					loff_t *ppos)
{
	unsigned char rd_buf[DEV_BUF_LEN];
	struct xr_freq_trace_dev *dev = &freq_trace_dev;

	if ((*ppos) >= DEV_BUF_LEN)
		return 0;

	*ppos = DEV_BUF_LEN;
	snprintf(rd_buf, DEV_BUF_LEN, "%llu ms\n", dev->trace_polling_ms);
	count = strlen(rd_buf);

	if (copy_to_user(user_buf, rd_buf, count))
		return -EFAULT;

	return count;
}

static ssize_t xr_freq_trace_file_write(struct file *file,
					  const char __user *user_buf,
					  size_t count, loff_t *ppos)
{
	int ret;
	struct xr_freq_trace_dev *dev = &freq_trace_dev;

	ret = kstrtoull_from_user(user_buf, count, 10, &dev->trace_polling_ms);
	if (ret < 0)
		return -EFAULT;
	return count;
}

static const struct file_operations xr_freq_trace_fops = {
	.open = simple_open,
	.read = xr_freq_trace_file_read,
	.write = xr_freq_trace_file_write,
	.owner = THIS_MODULE,
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0)
	.llseek = no_llseek,
#endif
};

static int __init ip_freq_trace_init(void)
{
	int ret;

	freq_trace_dev.m_dev.name = freq_trace_dev.name;
	freq_trace_dev.m_dev.minor = MISC_DYNAMIC_MINOR;
	freq_trace_dev.m_dev.fops = &xr_freq_trace_fops;

	ret = misc_register(&freq_trace_dev.m_dev);
	if (ret) {
		pr_err("failed to register misc device '%s': %d\n",
				freq_trace_dev.name, ret);
		return ret;
	}

	INIT_DELAYED_WORK(&freq_trace_dev.trace_work, ip_freq_trace_dump);

	ret = register_trace_android_vh_scheduler_tick(
		android_vh_scheduler_tick, NULL);
	if (ret < 0)
		pr_err("ip _freq_trace init failed\n");

	return ret;
}

static void __exit ip_freq_trace_exit(void)
{
	unregister_trace_android_vh_scheduler_tick(
		android_vh_scheduler_tick, NULL);

	freq_trace_dev.trace_work_active = false;
	cancel_delayed_work_sync(&freq_trace_dev.trace_work);

	misc_deregister(&freq_trace_dev.m_dev);
}

module_init(ip_freq_trace_init);
module_exit(ip_freq_trace_exit);

MODULE_LICENSE("GPL");
