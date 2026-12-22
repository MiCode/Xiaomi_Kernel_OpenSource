// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#include <linux/io.h>
#include "pmodel_priv.h"

/*
 * goto : wrap attributes
 * goto : dpm attributes
 * goto : pcd attributes
 * goto : pmhub attributes
 * goto : ddr attributes
 */

#define PMODEL_DEV_ATTR(_ns, _name, _mode, _show, _store) \
	struct device_attribute dev_attr_##_ns##_##_name = __ATTR(_name, _mode, _show, _store)

/* dpm attributes */
static ssize_t dpm_type_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int dpm_idx;
	struct wrap_data *wrap = to_wrap_data(dev);

	if (sscanf(devattr->attr.name, "dpm_%d_type", &dpm_idx) != 1)
		return -EINVAL;

	return snprintf(buf, PAGE_SIZE, "%s\n", wrap->dpm[dpm_idx].desc);
}

static PMODEL_DEV_ATTR(dpm, type, 0444, dpm_type_show, NULL);

static struct device_attribute *dpm_attrs[] = {
	&dev_attr_dpm_type,
};

/* pcd attributes */
static ssize_t pcd_type_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int pcd_idx;
	struct wrap_data *wrap = to_wrap_data(dev);

	if (sscanf(devattr->attr.name, "pcd_%d_type", &pcd_idx) != 1)
		return -EINVAL;

	return snprintf(buf, PAGE_SIZE, "%s\n", wrap->pcd[pcd_idx].desc);
}

static PMODEL_DEV_ATTR(pcd, type, 0444, pcd_type_show, NULL);

static struct device_attribute *pcd_attrs[] = {
	&dev_attr_pcd_type,
};

/* wrap attributes */
#define create_wrap_var(_name, _var)						\
static ssize_t									\
wrap##_name##_show(struct device *dev, struct device_attribute *devattr, char *buf) \
{										\
	int ret;								\
	uint32_t val;								\
	struct wrap_data *wrap = to_wrap_data(dev);				\
	struct pmodel_data *pmodel = wrap->pmodel;				\
										\
	ret = pmodel_rpc_get_var(pmodel->votemng, wrap->id, _var, &val);	\
	if (ret)								\
		return sprintf(buf, "invalid");					\
	return snprintf(buf, PAGE_SIZE, "%u\n", val);				\
}										\
static ssize_t									\
wrap##_name##_store(struct device *dev, struct device_attribute *devattr,	\
	const char *buf, size_t count)						\
{										\
	int ret;								\
	uint32_t val;								\
	struct wrap_data *wrap = to_wrap_data(dev);				\
	struct pmodel_data *pmodel = wrap->pmodel;				\
										\
	if (kstrtou32(buf, 10, &val) != 0)					\
		return -EINVAL;							\
										\
	ret = pmodel_rpc_set_var(pmodel->votemng, wrap->id, _var, val);		\
	return count;								\
}										\
static PMODEL_DEV_ATTR(wrap, _name, 0644, wrap##_name##_show, wrap##_name##_store)


create_wrap_var(state, PMODEL_MSG_VAR_STATE);
create_wrap_var(mode, PMODEL_MSG_VAR_MODE);
create_wrap_var(dpm_num, PMODEL_MSG_VAR_DPM_NUM);
create_wrap_var(pcd_num, PMODEL_MSG_VAR_PCD_NUM);

static struct device_attribute *wrap_attrs[] = {
	&dev_attr_wrap_state,
	&dev_attr_wrap_mode,
	&dev_attr_wrap_dpm_num,
	&dev_attr_wrap_pcd_num,
};

static struct attribute_group wrap_attribute_group = {
	.attrs = NULL, /* dynamic add all attrs in setup func */
};

static const struct attribute_group *wrap_attribute_groups[] = {
	&wrap_attribute_group,
	NULL
};

int pmodel_setup_wrap_sysfs(struct class *class, struct device *dev, struct wrap_data *wrap)
{
	int j;
	int k;
	int idx = 0;
	int total_attrs;
	struct dpm_data *dpm;
	struct pcd_data *pcd;
	struct pmodel_attribute *pmodel_attrs;

	total_attrs = wrap->dpm_num * ARRAY_SIZE(dpm_attrs) + wrap->pcd_num * ARRAY_SIZE(pcd_attrs) + ARRAY_SIZE(wrap_attrs);
	wrap->pmodel_attrs = devm_kzalloc(dev, total_attrs * sizeof(struct pmodel_attribute), GFP_KERNEL);
	wrap->attrs = devm_kzalloc(dev, (total_attrs + 1) * sizeof(struct attribute *), GFP_KERNEL);

	if (!wrap->attrs || !wrap->pmodel_attrs)
		return -ENOMEM;
	pmodel_attrs = wrap->pmodel_attrs;
	wrap_attribute_group.attrs = wrap->attrs;

	/* init wrap attrs */
	for (j = 0; j < ARRAY_SIZE(wrap_attrs); j++) {
		memcpy(&pmodel_attrs[idx].attr, wrap_attrs[j], sizeof(struct device_attribute));
		snprintf(pmodel_attrs[idx].name, PMODEL_DESC_MAX_LEN, "%s", wrap_attrs[j]->attr.name);
		pmodel_attrs[idx].attr.attr.name = pmodel_attrs[idx].name;
		wrap->attrs[idx] = &pmodel_attrs[idx].attr.attr;
		idx++;
	}

	/* init dpm attrs */
	for (j = 0; j < wrap->dpm_num; j++) {
		dpm = &wrap->dpm[j];
		for (k = 0; k < ARRAY_SIZE(dpm_attrs); k++) {
			memcpy(&pmodel_attrs[idx].attr, dpm_attrs[k], sizeof(struct device_attribute));
			snprintf(pmodel_attrs[idx].name, PMODEL_DESC_MAX_LEN, "dpm_%d_%s", j, dpm_attrs[k]->attr.name);
			pmodel_attrs[idx].attr.attr.name = pmodel_attrs[idx].name;
			wrap->attrs[idx] = &pmodel_attrs[idx].attr.attr;
			idx++;
		}
	}

	/* init pcd attrs */
	for (j = 0; j < wrap->pcd_num; j++) {
		pcd = &wrap->pcd[j];
		for (k = 0; k < ARRAY_SIZE(pcd_attrs); k++) {
			memcpy(&pmodel_attrs[idx].attr, pcd_attrs[k], sizeof(struct device_attribute));
			snprintf(pmodel_attrs[idx].name, PMODEL_DESC_MAX_LEN, "pcd_%d_%s", j, dpm_attrs[k]->attr.name);
			pmodel_attrs[idx].attr.attr.name = pmodel_attrs[idx].name;
			wrap->attrs[idx] = &pmodel_attrs[idx].attr.attr;
			idx++;
		}
	}

	dev_set_name(&wrap->dev, wrap->desc);
	wrap->dev.class = class;
	wrap->dev.groups = wrap_attribute_groups;
	return device_register(&wrap->dev);
}

/* pmhub attributes */
#define create_pmhub_var(_name, _var)							\
	static ssize_t									\
	pmhub##_name##_show(struct device *dev, struct device_attribute *devattr, char *buf) \
	{										\
		int ret;								\
		uint32_t val;								\
		struct pmodel_data *data = hub_dev_to_pmodel_data(dev);			\
											\
		ret = pmodel_rpc_get_var(data->votemng, PMODEL_DPM_TYPE_MAX, _var, &val); \
		if (ret)								\
			return sprintf(buf, "invalid");					\
		return snprintf(buf, PAGE_SIZE, "%u\n", val);				\
	}										\
	static ssize_t									\
	pmhub##_name##_store(struct device *dev, struct device_attribute *devattr,	\
		const char *buf, size_t count)						\
	{										\
		int ret;								\
		uint32_t val;								\
		struct pmodel_data *data = hub_dev_to_pmodel_data(dev);			\
											\
		if (kstrtou32(buf, 10, &val) != 0)					\
			return -EINVAL;							\
											\
		ret = pmodel_rpc_set_var(data->votemng, PMODEL_DPM_TYPE_MAX, _var, val); \
		return count;								\
	}										\
	static PMODEL_DEV_ATTR(pmhub, _name, 0644, pmhub##_name##_show, pmhub##_name##_store)

create_pmhub_var(state, PMODEL_MSG_VAR_PMHUB_STATE);
create_pmhub_var(mode, PMODEL_MSG_VAR_PMHUB_MODE);
create_pmhub_var(ioval, PMODEL_MSG_VAR_PMHUB_OFFLINE_IOVAL);
create_pmhub_var(iovah, PMODEL_MSG_VAR_PMHUB_OFFLINE_IOVAH);
create_pmhub_var(iosize, PMODEL_MSG_VAR_PMHUB_OFFLINE_IOSIZE);
create_pmhub_var(chenl, PMODEL_MSG_VAR_PMHUB_OFFLINE_CHENL);
create_pmhub_var(chenh, PMODEL_MSG_VAR_PMHUB_OFFLINE_CHENH);

static ssize_t pmhub_calc_en_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	return snprintf(buf, PAGE_SIZE, "%d\n", data->nr_wrap);
}

static ssize_t	pmhub_calc_en_store(struct device *dev, struct device_attribute *devattr,
				     const char *buf, size_t count)
{
	uint32_t val = 0;
	struct pmodel_data *pmodel = hub_dev_to_pmodel_data(dev);

	if (kstrtos32(buf, 10, &val) != 0)
		return -EINVAL;

	if (val != 0)
		pmodel_calc_start(pmodel);
	else
		pmodel_calc_stop(pmodel);
	return count;
}

static ssize_t pmhub_maddr_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ret;
	uint64_t maddr;
	struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	ret = data->plat->pmhub_read_maddr(data->hub_regs, &maddr);
	if (ret == 0)
		return snprintf(buf, PAGE_SIZE, "%llu\n", maddr);
	else
		return snprintf(buf, PAGE_SIZE, "inv\n");
}

static PMODEL_DEV_ATTR(pmhub, calc_en, 0644, pmhub_calc_en_show, pmhub_calc_en_store);
static PMODEL_DEV_ATTR(pmhub, maddr, 0444, pmhub_maddr_show, NULL);

static struct attribute *pmhub_device_attrs[] = {
	&dev_attr_pmhub_state.attr,
	&dev_attr_pmhub_mode.attr,
	&dev_attr_pmhub_ioval.attr,
	&dev_attr_pmhub_iovah.attr,
	&dev_attr_pmhub_iosize.attr,
	&dev_attr_pmhub_chenl.attr,
	&dev_attr_pmhub_chenh.attr,
	&dev_attr_pmhub_calc_en.attr,
	&dev_attr_pmhub_maddr.attr,
	NULL,
};

static const struct attribute_group pmhub_device_attr_group = {
	.attrs = pmhub_device_attrs,
};

static struct attribute_group pmhub_device_chann_attr_group = {
	.attrs = NULL,
};

static const struct attribute_group *pmhub_device_attr_groups[] = {
	&pmhub_device_attr_group,
	&pmhub_device_chann_attr_group,
	NULL,
};

static ssize_t pmhub_ch_type_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch;
	struct pmodel_data *data = hub_dev_to_pmodel_data(dev);
	struct pmhub_data *pmhub = &data->pmhub;

	if (sscanf(devattr->attr.name, "ch_%d_type", &ch) != 1)
		return -EINVAL;

	return snprintf(buf, PAGE_SIZE, "%s\n", pmhub->ch_desc[ch]);
}

static ssize_t pmhub_ch_state_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch_idx;
	// struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	if (sscanf(devattr->attr.name, "ch_%d_state", &ch_idx) != 1)
		return -EINVAL;

	return snprintf(buf, PAGE_SIZE, "%d\n", ch_idx);
}

static ssize_t pmhub_ch_mode_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch_idx;
	// struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	if (sscanf(devattr->attr.name, "ch_%d_mode", &ch_idx) != 1)
		return -EINVAL;

	return snprintf(buf, PAGE_SIZE, "%d\n", ch_idx);
}

static ssize_t pmhub_ch_period_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch_idx;
	// struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	if (sscanf(devattr->attr.name, "ch_%d_period", &ch_idx) != 1)
		return -EINVAL;

	return snprintf(buf, PAGE_SIZE, "%d\n", ch_idx);
}

static ssize_t pmhub_ch_spwr_sum_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch;
	int ret;
	uint64_t pwr;
	struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	if (sscanf(devattr->attr.name, "ch_%d_spwr_sum", &ch) != 1)
		return -EINVAL;

	ret = data->plat->pmhub_read_pwr_sum(data->hub_regs, ch, NULL, &pwr);
	if (ret == 0)
		return snprintf(buf, PAGE_SIZE, "%llu\n", pwr);
	else
		return snprintf(buf, PAGE_SIZE, "error\n");
}

static ssize_t pmhub_ch_dpwr_sum_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch;
	int ret;
	uint64_t pwr;
	struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	if (sscanf(devattr->attr.name, "ch_%d_dpwr_sum", &ch) != 1)
		return -EINVAL;

	ret = data->plat->pmhub_read_pwr_sum(data->hub_regs, ch, &pwr, NULL);
	if (ret == 0)
		return snprintf(buf, PAGE_SIZE, "%llu\n", pwr);
	else
		return snprintf(buf, PAGE_SIZE, "error\n");
}

static ssize_t pmhub_ch_tpwr_sum_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch;
	int ret;
	uint64_t dpwr_sum;
	uint64_t spwr_sum;
	struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	if (sscanf(devattr->attr.name, "ch_%d_tpwr_sum", &ch) != 1)
		return -EINVAL;

	ret = data->plat->pmhub_read_pwr_sum(data->hub_regs, ch, &dpwr_sum, &spwr_sum);
	if (ret == 0)
		return snprintf(buf, PAGE_SIZE, "%llu\n", dpwr_sum + spwr_sum);
	else
		return snprintf(buf, PAGE_SIZE, "error\n");
}

static ssize_t pmhub_ch_spwr_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch;
	int ret;
	uint64_t pwr;
	struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	if (sscanf(devattr->attr.name, "ch_%d_spwr", &ch) != 1)
		return -EINVAL;

	ret = pmodel_calc_period_pwr(&data->pmhub, ch, SOFT_SAMPLING_PERIOD_MS, NULL, &pwr);
	if (ret == 0)
		return snprintf(buf, PAGE_SIZE, "%llu\n", pwr);
	else
		return snprintf(buf, PAGE_SIZE, "error\n");
}

static ssize_t pmhub_ch_dpwr_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch;
	int ret;
	uint64_t pwr;
	struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	if (sscanf(devattr->attr.name, "ch_%d_dpwr", &ch) != 1)
		return -EINVAL;

	ret = pmodel_calc_period_pwr(&data->pmhub, ch, SOFT_SAMPLING_PERIOD_MS, &pwr, NULL);
	if (ret == 0)
		return snprintf(buf, PAGE_SIZE, "%llu\n", pwr);
	else
		return snprintf(buf, PAGE_SIZE, "error\n");
}

static ssize_t pmhub_ch_tpwr_show(struct device *dev, struct device_attribute *devattr, char *buf)
{
	int ch;
	int ret;
	uint64_t dpwr;
	uint64_t spwr;
	struct pmodel_data *data = hub_dev_to_pmodel_data(dev);

	if (sscanf(devattr->attr.name, "ch_%d_tpwr", &ch) != 1)
		return -EINVAL;

	ret = pmodel_calc_period_pwr(&data->pmhub, ch, SOFT_SAMPLING_PERIOD_MS, &dpwr, &spwr);
	if (ret == 0)
		return snprintf(buf, PAGE_SIZE, "%llu\n", dpwr + spwr);
	else
		return snprintf(buf, PAGE_SIZE, "error\n");
}

static PMODEL_DEV_ATTR(pmhub_ch, type, 0444, pmhub_ch_type_show, NULL);
static PMODEL_DEV_ATTR(pmhub_ch, state, 0444, pmhub_ch_state_show, NULL);
static PMODEL_DEV_ATTR(pmhub_ch, mode, 0444, pmhub_ch_mode_show, NULL);
static PMODEL_DEV_ATTR(pmhub_ch, period, 0444, pmhub_ch_period_show, NULL);

static PMODEL_DEV_ATTR(pmhub_ch, spwr_sum, 0444, pmhub_ch_spwr_sum_show, NULL);
static PMODEL_DEV_ATTR(pmhub_ch, dpwr_sum, 0444, pmhub_ch_dpwr_sum_show, NULL);
static PMODEL_DEV_ATTR(pmhub_ch, tpwr_sum, 0444, pmhub_ch_tpwr_sum_show, NULL);

static PMODEL_DEV_ATTR(pmhub_ch, spwr, 0444, pmhub_ch_spwr_show, NULL);
static PMODEL_DEV_ATTR(pmhub_ch, dpwr, 0444, pmhub_ch_dpwr_show, NULL);
static PMODEL_DEV_ATTR(pmhub_ch, tpwr, 0444, pmhub_ch_tpwr_show, NULL);

static struct device_attribute *pmhub_ch_attrs[] = {
	&dev_attr_pmhub_ch_type,
	&dev_attr_pmhub_ch_state,
	&dev_attr_pmhub_ch_mode,
	&dev_attr_pmhub_ch_period,
	&dev_attr_pmhub_ch_spwr_sum,
	&dev_attr_pmhub_ch_dpwr_sum,
	&dev_attr_pmhub_ch_tpwr_sum,
	&dev_attr_pmhub_ch_spwr,
	&dev_attr_pmhub_ch_dpwr,
	&dev_attr_pmhub_ch_tpwr,
};

int pmodel_setup_pmhub_sysfs(struct class *class, struct device *dev, struct pmodel_data *data)
{
	int i;
	int j;
	int chs;
	int idx = 0;
	int total_attrs;
	struct pmhub_data *pmhub = &data->pmhub;
	struct pmodel_attribute *pmodel_attrs;

	chs = (int)data->pmhub.ch_num;
	total_attrs = chs * ARRAY_SIZE(pmhub_ch_attrs);
	pmhub->pmodel_attrs = devm_kzalloc(dev, total_attrs * sizeof(struct pmodel_attribute), GFP_KERNEL);
	pmhub->attrs        = devm_kzalloc(dev, (total_attrs + 1) * sizeof(struct device_attribute), GFP_KERNEL);
	pmodel_attrs        = pmhub->pmodel_attrs;
	pmhub_device_chann_attr_group.attrs = pmhub->attrs;

	for (i = 0; i < chs; i++) {
		for (j = 0; j < ARRAY_SIZE(pmhub_ch_attrs); j++) {
			memcpy(&pmodel_attrs[idx].attr, pmhub_ch_attrs[j], sizeof(struct device_attribute));
			snprintf(pmodel_attrs[idx].name, PMODEL_DESC_MAX_LEN, "ch_%d_%s", i, pmhub_ch_attrs[j]->attr.name);
			pmodel_attrs[idx].attr.attr.name = pmodel_attrs[idx].name;
			pmhub->attrs[idx] = &pmodel_attrs[idx].attr.attr;
			idx++;
		}
	}

	dev_set_name(&data->hub_dev, "pmhub");
	data->hub_dev.class = class;
	data->hub_dev.groups = pmhub_device_attr_groups;
	return device_register(&data->hub_dev);
}

/* ddr attributes */
#define create_ddr_var(_name, _var)							\
	static ssize_t									\
	ddr##_name##_show(struct device *dev, struct device_attribute *devattr, char *buf) \
	{										\
		int ret;								\
		uint32_t val;								\
		struct pmodel_data *pmodel = ddr_dev_to_pmodel_data(dev);		\
											\
		ret = pmodel_rpc_get_var(pmodel->votemng, PMODEL_DPM_TYPE_DDR, _var, &val); \
		if (ret)								\
			return sprintf(buf, "invalid");					\
		return snprintf(buf, PAGE_SIZE, "%u\n", val);				\
	}										\
	static ssize_t									\
	ddr##_name##_store(struct device *dev, struct device_attribute *devattr,	\
		const char *buf, size_t count)						\
	{										\
		int ret;								\
		uint32_t val;								\
		struct pmodel_data *pmodel = ddr_dev_to_pmodel_data(dev);		\
											\
		if (kstrtos32(buf, 10, &val) != 0)					\
			return -EINVAL;							\
											\
		ret = pmodel_rpc_set_var(pmodel->votemng, PMODEL_DPM_TYPE_DDR, _var, val); \
		return count;								\
	}										\
	static PMODEL_DEV_ATTR(ddr, _name, 0644, ddr##_name##_show, ddr##_name##_store)

create_ddr_var(state, PMODEL_MSG_VAR_STATE);
create_ddr_var(mode, PMODEL_MSG_VAR_MODE);
create_ddr_var(scene, PMODEL_MSG_VAR_SCENE);
create_ddr_var(window, PMODEL_MSG_VAR_SWND);

static struct attribute *ddr_device_attrs[] = {
	&dev_attr_ddr_state.attr,
	&dev_attr_ddr_mode.attr,
	&dev_attr_ddr_scene.attr,
	&dev_attr_ddr_window.attr,
	NULL,
};

static const struct attribute_group ddr_device_attr_group = {
	.attrs = ddr_device_attrs,
};

static const struct attribute_group *ddr_device_attr_groups[] = {
	&ddr_device_attr_group,
	NULL,
};

int pmodel_setup_ddr_sysfs(struct class *class, struct device *dev, struct pmodel_data *data)
{
	dev_set_name(&data->ddr_dev, "ddr");
	data->ddr_dev.class = class;
	data->ddr_dev.groups = ddr_device_attr_groups;
	return device_register(&data->ddr_dev);
}

int pmodel_setup_sysfs(struct pmodel_data *data)
{
	int i;
	struct class *class;

	/* create thermal class */
	class = class_create("xr_pmodel");
	if (IS_ERR(class)) {
		pr_err("sysfs class create error\n");
		return (int)PTR_ERR(class);
	}
	/* setup pmodel sysfs*/
	pmodel_setup_pmhub_sysfs(class, data->dev, data);
	pmodel_setup_ddr_sysfs(class, data->dev, data);

	/* setup wrapper sysfs*/
	for (i = 0; i < data->nr_wrap; i++)
		pmodel_setup_wrap_sysfs(class, data->dev, &data->wrap[i]);
	data->class = class;
	return 0;
}

int pmodel_destory_sysfs(struct pmodel_data *data)
{
	int i;
	struct wrap_data *wrap;

	for (i = 0; i < data->nr_wrap; i++) {
		wrap = &data->wrap[i];
		device_unregister(&wrap->dev);
	}
	device_unregister(&data->hub_dev);
	device_unregister(&data->ddr_dev);
	class_destroy(data->class);
	return 0;
}
