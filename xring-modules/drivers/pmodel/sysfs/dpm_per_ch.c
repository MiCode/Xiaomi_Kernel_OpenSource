// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <pmodel_sysfs.h>
#include <pmodel_priv.h>
#include <pmodel_rpc.h>

struct dpm_per_chan_attr {
	struct attribute attr;
	ssize_t (*show)(struct pmodel_chan_data *data, char *buf);
	ssize_t (*store)(struct pmodel_chan_data *data, const char *buf, size_t count);
};

#define to_dpm_ch(per_ch_kobj)			container_of(per_ch_kobj, struct pmodel_chan_data, kobj)
#define to_dpm_ch_attr(val)			container_of(val, struct dpm_per_chan_attr, attr)

#define PMHUB_CH_ATTR_RO(_name)											\
	static ssize_t _name##_show(struct pmodel_chan_data *ch, char *buf)					\
	{													\
		int ret;											\
		struct pmodel_msg msg;										\
		struct pmhub_per_ch_cfg *cfg = (struct pmhub_per_ch_cfg *)(msg.params);				\
		struct pmodel_dpm_dev *dpm_dev = ch->parent;							\
														\
		ret = pmodel_rpc_dpm_per_ch_cfg_get(dpm_dev, ch->pmhub_ch, &msg);				\
		if (ret)											\
			return sprintf(buf, "ERR %u\n", msg.ecode);						\
		return sprintf(buf, "%d\n", cfg->_name);							\
	}													\
	static struct dpm_per_chan_attr ctrl_attr_##_name = __ATTR(_name, 0444, _name##_show, NULL)		\

PMHUB_CH_ATTR_RO(samp_mode);
PMHUB_CH_ATTR_RO(samp_times);
PMHUB_CH_ATTR_RO(samp_duty);

/* dpm attrs */
#define DPM_CH_ATTR_RO(_name)											\
	static ssize_t _name##_show(struct pmodel_chan_data *ch, char *buf)					\
	{													\
		int ret;											\
		struct pmodel_msg msg;										\
		struct dpm_trans_mode *mode = (struct dpm_trans_mode *)(msg.params);				\
		struct pmodel_dpm_dev *dpm_dev = ch->parent;							\
														\
		ret = pmodel_rpc_dpm_trans_mode_get(dpm_dev, ch->dpm_ch, &msg);					\
		if (ret)											\
			return sprintf(buf, "ERR %u\n", msg.ecode);						\
		return sprintf(buf, "%d\n", mode->_name);							\
	}													\
	static struct dpm_per_chan_attr ctrl_attr_##_name = __ATTR(_name, 0444, _name##_show, NULL)		\

DPM_CH_ATTR_RO(power_mode);
DPM_CH_ATTR_RO(acc_mode);

#define DPM_POWER_ATTR_RO(_name)										\
	static ssize_t _name##_show(struct pmodel_chan_data *ch, char *buf)					\
	{													\
		int ret;											\
		struct pmodel_msg msg;										\
		struct dpm_power *power = (struct dpm_power *)(msg.params);					\
		struct pmodel_dpm_dev *dpm_dev = ch->parent;							\
														\
		ret = pmodel_rpc_dpm_power_get(dpm_dev, ch->dpm_ch, &msg);					\
		if (ret)											\
			return sprintf(buf, "ERR %u\n", msg.ecode);						\
		return sprintf(buf, "%d\n", power->_name##_power_mw);							\
	}													\
	static struct dpm_per_chan_attr power_attr_##_name = __ATTR(_name##_power, 0444, _name##_show, NULL)		\

DPM_POWER_ATTR_RO(total);
DPM_POWER_ATTR_RO(leak);

static ssize_t total_energy_show(struct pmodel_chan_data *ch, char *buf)
{
	int ret;
	uint64_t energy_nj;
	struct pmodel_dpm_dev *dpm_dev = ch->parent;

	ret = pmodel_rpc_dpm_total_energy_get(dpm_dev, ch->dpm_ch, &energy_nj);
	if (ret)
		return sprintf(buf, "ERR %d\n", ret);
	return sprintf(buf, "%llu nj\n", energy_nj);
}
static struct dpm_per_chan_attr energy_attr_total = __ATTR(total_energy, 0444, total_energy_show, NULL);

static ssize_t leak_energy_show(struct pmodel_chan_data *ch, char *buf)
{
	int ret;
	uint64_t energy_nj;
	struct pmodel_dpm_dev *dpm_dev = ch->parent;

	ret = pmodel_rpc_dpm_leak_energy_get(dpm_dev, ch->dpm_ch, &energy_nj);
	if (ret)
		return sprintf(buf, "ERR %d\n", ret);
	return sprintf(buf, "%llu nj\n", energy_nj);
}
static struct dpm_per_chan_attr energy_attr_leak = __ATTR(leak_energy, 0444, leak_energy_show, NULL);

static struct attribute *dpm_per_ch_attrs[] = {
	&ctrl_attr_samp_mode.attr,
	&ctrl_attr_samp_times.attr,
	&ctrl_attr_samp_duty.attr,
	&ctrl_attr_power_mode.attr,
	&ctrl_attr_acc_mode.attr,
	&power_attr_total.attr,
	&power_attr_leak.attr,
	&energy_attr_total.attr,
	&energy_attr_leak.attr,
	NULL,
};
ATTRIBUTE_GROUPS(dpm_per_ch);


static ssize_t _dpm_per_ch_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct pmodel_chan_data *dpm_ch = to_dpm_ch(kobj);
	struct dpm_per_chan_attr *ch_attr = to_dpm_ch_attr(attr);
	ssize_t ret = -EIO;

	if (ch_attr->show)
		ret = ch_attr->show(dpm_ch, buf);

	return ret;
}

static ssize_t _dpm_per_ch_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct pmodel_chan_data *dpm_ch = to_dpm_ch(kobj);
	struct dpm_per_chan_attr *ch_attr = to_dpm_ch_attr(attr);
	ssize_t ret = -EIO;

	if (ch_attr->store)
		ret = ch_attr->store(dpm_ch, buf, count);

	return ret;
}

static const struct sysfs_ops dpm_per_ch_sysfs_ops = {
	.show	= _dpm_per_ch_show,
	.store	= _dpm_per_ch_store,
};

static struct kobj_type dpm_per_ch_ktype = {
	.sysfs_ops = &dpm_per_ch_sysfs_ops,
	.default_groups = dpm_per_ch_groups,
};

void __pmodel_sysfs_dpm_per_ch_init(struct pmodel_chan_data *dpm_ch)
{
	struct pmodel_dpm_dev *dpm = dpm_ch->parent;
	struct device *dev = &dpm->dev;

	if (kobject_init_and_add(&dpm_ch->kobj, &dpm_per_ch_ktype, &dpm->dpm_kset->kobj, dpm_ch->name))
		dev_err(dev, "failed to init sysfs for dpm-ch %s\n", dpm_ch->name);
}
