// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/version.h>
#include <linux/limits.h>
#include <dt-bindings/xring/platform-specific/xctrl_cpu_rpc/xctrlcpu_rpc_def.h>
#include <dt-bindings/xring/common/tsens/tsens_comm.h>
#include <soc/xring/dse.h>
#include "../xr_soc_tm.h"


/* bcl device attribute */
#define MMPM_CFG_MASK	0x7
#define NCPUM	4
#define NCPUB	2
#define CPUM_IDX	4
#define CPUB_IDX	8
#define MPMM_EN_TD0	(47000)
#define MPMM_EN_TD1	(30000)

static s32 bcl_soc_power;
static s32 bcl_total_power;
static s32 bcl_audio_power;
static s32 bcl_base_power;
static s32 bcl_display_power;
static s32 bcl_camera_power;
static s32 bcl_gpu_prof_limit;
static s32 bcl_npu_prof_limit;
static bool bcl_mpmm_en;

static void bcl_params_init(void)
{
	bcl_total_power = 100000;
	bcl_audio_power = 0;
	bcl_base_power = 12500;
	bcl_display_power = 0;
	bcl_camera_power = 0;
	bcl_gpu_prof_limit = 556;
	bcl_npu_prof_limit = 537;
	bcl_mpmm_en = true;
}

static s32 bcl_power_reallocate(void)
{
	/* calc peri base power */
	if (bcl_total_power >= 24000)
		bcl_base_power = 12500;
	else
		bcl_base_power = 8500;
	bcl_soc_power = bcl_total_power - bcl_audio_power - bcl_display_power - bcl_camera_power - bcl_base_power;

	return bcl_soc_power;
}

static s32 bcl_mpmm_reconfig(void)
{
	int i;
	u64 val;
	bool mpmm_nxt_state;
	bool mpmm_cur_state;
	static bool mpmm_state_synced;
	static u64 mpmm_cpum_tune_bkup;
	static u64 mpmm_cpub_tune_bkup;

	/* sync mpmm status */
	if (!mpmm_state_synced) {
		mpmm_cpum_tune_bkup = read_dse_sysreg(CPUM_IDX, SYSREG_ID(CPUMPMMTUNE));
		mpmm_cpub_tune_bkup = read_dse_sysreg(CPUB_IDX, SYSREG_ID(CPUMPMMTUNE));
		mpmm_state_synced = true;
	}

	/* reconfig next mpmm status */
	mpmm_nxt_state = bcl_mpmm_en && (bcl_total_power <= MPMM_EN_TD0);
	for_each_possible_cpu(i) {
		val = read_dse_sysreg(i, SYSREG_ID(CPUMPMMCR));
		mpmm_cur_state = (val & 0x1) ? true : false;
		if (mpmm_nxt_state != mpmm_cur_state) {
			val &= ~MMPM_CFG_MASK;
			val |= mpmm_nxt_state ? 0x1 : 0x0;
			write_dse_sysreg(i, SYSREG_ID(CPUMPMMCR), val);
		}
	}

	/* mpmm offline, we just return */
	if (!mpmm_nxt_state)
		return 0;

	/* reconfig athr and tp */
	val = (bcl_total_power < MPMM_EN_TD1) ? 0 : mpmm_cpum_tune_bkup;
	for (i = 0; i < NCPUM; i++)
		write_dse_sysreg(CPUM_IDX + i, SYSREG_ID(CPUMPMMTUNE), val);
	val = (bcl_total_power < MPMM_EN_TD1) ? 0 : mpmm_cpub_tune_bkup;
	for (i = 0; i < NCPUB; i++)
		write_dse_sysreg(CPUB_IDX + i, SYSREG_ID(CPUMPMMTUNE), val);

	return 0;
}

#define create_sysfs_bcl_var(_name, _var)						\
	static ssize_t									\
	_name##_show(struct device *dev, struct device_attribute *devattr, char *buf)	\
	{										\
		return sprintf(buf, "%d\n", _var);					\
	}										\
	static ssize_t									\
	_name##_store(struct device *dev, struct device_attribute *devattr,		\
		const char *buf, size_t count)						\
	{										\
		s32 val;								\
		int ret;								\
		uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];					\
		struct xr_thermal_data *data;						\
		uefi_rpc_frame_t *header = (uefi_rpc_frame_t *)&msg[0];			\
											\
		if (kstrtos32(buf, 10, &val) != 0)					\
			return -EINVAL;							\
		data = bcl_to_xr_thermal_data(dev);					\
		if (data == NULL || data->votemng_bcl == NULL)				\
			return -EINVAL;							\
		mutex_lock(&data->bcl_lock);						\
		_var = val;								\
		bcl_power_reallocate();							\
		bcl_mpmm_reconfig();							\
		header->size = 3;							\
		header->module_type = MOD_BCL;						\
		msg[1] = bcl_soc_power;							\
		msg[2] = bcl_gpu_prof_limit;						\
		msg[3] = bcl_npu_prof_limit;						\
		ret = vote_mng_msg_send(data->votemng_bcl,				\
					msg,						\
					THERMAL_VOTEMNG_MAX_WORD,			\
					VOTE_MNG_MSG_SYNC);				\
		mutex_unlock(&data->bcl_lock);						\
		dev_info(dev, "[bcl_power]total:%d base:%d soc:%d ad:%d dp:%d cm:%d\n",	\
			bcl_total_power, bcl_base_power, bcl_soc_power, bcl_audio_power,\
			bcl_display_power, bcl_camera_power);				\
		if (ret) {								\
			dev_err(dev, "votemng msg send error");				\
			return 0;							\
		}									\
		return count;								\
	}										\
	static DEVICE_ATTR(_name, 0644, _name##_show, _name##_store)

#define create_sysfs_bcl_var_ro(_name, _var)						\
	static ssize_t									\
	_name##_show(struct device *dev, struct device_attribute *devattr, char *buf)	\
	{										\
		return sprintf(buf, "%d\n", _var);					\
	}										\
	static DEVICE_ATTR(_name, 0644, _name##_show, NULL)

create_sysfs_bcl_var(total_power, bcl_total_power);
create_sysfs_bcl_var(audio_power, bcl_audio_power);
create_sysfs_bcl_var(display_power, bcl_display_power);
create_sysfs_bcl_var(camera_power, bcl_camera_power);
create_sysfs_bcl_var(soc_power, bcl_soc_power);
create_sysfs_bcl_var(gpu_prof_limit, bcl_gpu_prof_limit);
create_sysfs_bcl_var(npu_prof_limit, bcl_npu_prof_limit);
create_sysfs_bcl_var(base_power, bcl_base_power);

static ssize_t mpmm_en_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	return sprintf(buf, "%d\n", (int)bcl_mpmm_en);
}

static ssize_t mpmm_en_store(struct device *dev, struct device_attribute *devattr, const char *buf, size_t count)
{
	s32 val;
	struct xr_thermal_data *data;

	if (kstrtos32(buf, 10, &val) != 0)
		return -EINVAL;
	data = bcl_to_xr_thermal_data(dev);
	if (data == NULL || data->votemng_bcl == NULL)
		return -EINVAL;
	mutex_lock(&data->bcl_lock);
	bcl_mpmm_en = (val == 0) ? false : true;
	bcl_mpmm_reconfig();
	mutex_unlock(&data->bcl_lock);
	return count;
}
static DEVICE_ATTR_RW(mpmm_en);

static struct attribute *bcl_device_attrs[] = {
	&dev_attr_total_power.attr,
	&dev_attr_audio_power.attr,
	&dev_attr_display_power.attr,
	&dev_attr_camera_power.attr,
	&dev_attr_soc_power.attr,
	&dev_attr_gpu_prof_limit.attr,
	&dev_attr_npu_prof_limit.attr,
	&dev_attr_base_power.attr,
	&dev_attr_mpmm_en.attr,
	NULL,
};

static const struct attribute_group bcl_device_attr_group = {
	.attrs = bcl_device_attrs,
};

static const struct attribute_group *bcl_device_attr_groups[] = {
	&bcl_device_attr_group,
	NULL,
};

int xr_thermal_bcl_sysfs_setup(struct xr_thermal_data *data)
{
	int ret;

	/* create bcl device*/
	mutex_init(&data->bcl_lock);
	ret = dev_set_name(&data->bcl_dev, "bcl");
	if (ret)
		goto err;
	data->bcl_dev.class = data->class;
	data->bcl_dev.groups = bcl_device_attr_groups;

	ret = device_register(&data->bcl_dev);
	if (ret)
		goto err;
	bcl_params_init();
	bcl_power_reallocate();
	bcl_mpmm_reconfig();
	return 0;

err:
	return ret;
}

int xr_thermal_bcl_sysfs_teardown(struct xr_thermal_data *data)
{
	device_unregister(&data->bcl_dev);
	return 0;
}

u32 xr_thermal_bcl_soc_power_get(void)
{
	return bcl_soc_power;
}
EXPORT_SYMBOL(xr_thermal_bcl_soc_power_get);
