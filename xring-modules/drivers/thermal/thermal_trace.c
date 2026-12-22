// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/version.h>
#include <linux/limits.h>
#include <linux/mutex.h>
#include <linux/arm-smccc.h>
#include <linux/miscdevice.h>
#include <soc/xring/securelib/securec.h>
#include <soc/xring/atf_shmem.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <dt-bindings/xring/common/tsens/tsens_comm.h>
#include <thermal_core.h>
#include "xr_soc_tm.h"

#if IS_ENABLED(CONFIG_XRING_TSENSOR_DISTRIBUTION)
static int __get_distribution_from_el3(char *buf, int id)
{
	int i, ret, count = 0;
	char tmp_buf[1024];
	uint64_t *res = (uint64_t *)tmp_buf;
	u64 size = 0;

	ret = get_atf_shm_size(&size);
	if (ret != 0)
		return ret;

	size = size > 1024 ? 1024 : size;

	ret = smc_shm_mode(FID_BL31_TSENSOR_STATISTIC, (char *)tmp_buf, size, TYPE_INOUT, id);
	if (ret != 0)
		return ret;

	for (i = 0; i < BIGDATA_LVL_NUM; i++)
		count += sprintf(buf + strlen(buf), "lvl %d: %llu ms\n", i, res[i]);

	return count;
}

static ssize_t temp_distribution_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	int i;
	struct xr_thermal_sensor *sensor = NULL;
	struct thermal_zone_device *tzd = to_thermal_zone(dev);
	struct xr_thermal_data *data = get_xr_thermal_data();

	for (i = 0; i < data->num_sensors; i++) {
		sensor = &data->sensor[i];
		if (sensor->tzd == tzd)
			break;
	}

	if (!sensor)
		return -ENODEV;

	/* get temp distribution, sensor id is assured to be sequential from 0 to n-1 in dts */
	return __get_distribution_from_el3(buf, sensor->id);
}
static DEVICE_ATTR_RO(temp_distribution);


static void temp_distribution_attr_init(void)
{
	int i;
	struct xr_thermal_sensor *sensor = NULL;
	struct xr_thermal_data *data = get_xr_thermal_data();

	for (i = 0; i < data->num_sensors; i++) {
		sensor = &data->sensor[i];

		if (IS_ERR_OR_NULL(sensor->tzd))
			continue;
		if (device_create_file(&sensor->tzd->device, &dev_attr_temp_distribution))
			pr_info("thermal create tz%d distribution node failed\n", sensor->id);
	}
}

static void temp_distribution_attr_deinit(void)
{
	int i;
	struct xr_thermal_sensor *sensor = NULL;
	struct xr_thermal_data *data = get_xr_thermal_data();

	for (i = 0; i < data->num_sensors; i++) {
		sensor = &data->sensor[i];

		if (IS_ERR_OR_NULL(sensor->tzd))
			continue;
		device_remove_file(&sensor->tzd->device, &dev_attr_temp_distribution);
	}
}
#endif /* CONFIG_XRING_TSENSOR_DISTRIBUTION */

/* -------------------------- dfx dev ------------------------------ */

#define DEV_BUF_LEN		(6 * 1024)

struct xctrl_thermal_dfx_dev {
	const char *name;
	char *buf;
	/* only one dfx comsumer is allowed at a time */
	struct mutex lock;
	struct miscdevice m_dev;
};

static struct xctrl_thermal_dfx_dev dfx_dev = {
	.name = "thermal_trace",
};

static int thermal_trace_open(struct inode *inode, struct file *file)
{
	file->private_data = &dfx_dev;
	return 0;
}

static int thermal_trace_release(struct inode *inode, struct file *file)
{
	return 0;
}

static ssize_t thermal_trace_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	int ret;
	u64 size = 0;
	struct xctrl_thermal_dfx_dev *dev = file->private_data;

	if ((*ppos) != 0)
		return 0;

	if (file->f_flags & O_NONBLOCK) {
		ret = mutex_trylock(&dev->lock);
		if (!ret)
			return -EBUSY;
	} else {
		ret = mutex_lock_interruptible(&dev->lock);
		if (ret)
			return ret;
	}

	ret = get_atf_shm_size(&size);
	if (ret != 0)
		goto unlock;
	size = size > DEV_BUF_LEN ? DEV_BUF_LEN : size;


	ret = smc_shm_mode(FID_BL31_THERMAL_TRACE, dfx_dev.buf, size, TYPE_INOUT, 0);
	if (ret != 0)
		goto unlock;

	/* first u32 store size of trace data */
	size = *((uint32_t *)dfx_dev.buf);
	ret = simple_read_from_buffer(buf, count, ppos, dfx_dev.buf + sizeof(uint32_t), size);
unlock:
	mutex_unlock(&dev->lock);
	return ret;
}

static const struct file_operations thermal_trace_fops = {
	.open = thermal_trace_open,
	.release = thermal_trace_release,
	.read = thermal_trace_read,
	.owner = THIS_MODULE,
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0)
	.llseek = no_llseek,
#endif
};

static int __init thermal_dfx_init(void)
{
	int ret;

	dfx_dev.m_dev.name = dfx_dev.name;
	dfx_dev.m_dev.minor = MISC_DYNAMIC_MINOR;
	dfx_dev.m_dev.fops = &thermal_trace_fops;

#if IS_ENABLED(CONFIG_XRING_TSENSOR_DISTRIBUTION)
	temp_distribution_attr_init();
#endif

	mutex_init(&dfx_dev.lock);

	dfx_dev.buf = kzalloc(DEV_BUF_LEN, GFP_KERNEL);
	if (!dfx_dev.buf)
		return -ENOMEM;

	ret = misc_register(&dfx_dev.m_dev);
	if (ret)
		pr_err("failed to register thermal_trace\n");
	return ret;
}

static void __exit thermal_dfx_exit(void)
{
#if IS_ENABLED(CONFIG_XRING_TSENSOR_DISTRIBUTION)
	temp_distribution_attr_deinit();
#endif
	misc_deregister(&dfx_dev.m_dev);
	kfree(dfx_dev.buf);
}

module_init(thermal_dfx_init);
module_exit(thermal_dfx_exit);

MODULE_LICENSE("GPL");
MODULE_SOFTDEP("pre: atf_shmem");
