// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <pmodel_sysfs.h>
#include <pmodel_priv.h>
#include <pmodel_rpc.h>
#include <linux/errno.h>
#include <linux/printk.h>

struct tpwr_didt_attr {
	struct attribute attr;
	ssize_t (*show)(struct pmodel_pcd_dev *pcd, char *buf);
	ssize_t (*store)(struct pmodel_pcd_dev *pcd, const char *buf, size_t count);
};

struct base_cfg_attr {
	struct attribute attr;
	ssize_t (*show)(struct pmodel_pcd_dev *pcd, char *buf);
	ssize_t (*store)(struct pmodel_pcd_dev *pcd, const char *buf, size_t count);
};

struct dfx_attr {
	struct attribute attr;
	ssize_t (*show)(struct pmodel_pcd_dev *pcd, char *buf);
	ssize_t (*store)(struct pmodel_pcd_dev *pcd, const char *buf, size_t count);
};

static int handle_rpc_error(struct pmodel_msg *msg, char *buf, int *len)
{
	if (msg->ecode == PMODEL_MSG_ECODE_DEVOFFLINE) {
		*len += scnprintf(buf + *len, PAGE_SIZE - *len, "ERR : DEV OFFLINE %u\n", msg->ecode);
		return -EIO;
	}
	if (msg->ecode != PMODEL_MSG_ECODE_OK) {
		*len += scnprintf(buf + *len, PAGE_SIZE - *len, "ERR %u\n", msg->ecode);
		return -EIO;
	}
	return 0;
}

static int parse_uint_params(const char *buf, unsigned int *params, int expected_count)
{
	int parsed_count = 0;
	char *copy, *token;

	copy = kstrdup(buf, GFP_KERNEL);
	if (!copy)
		return -ENOMEM;

	token = strsep(&copy, " ");
	while (token && parsed_count < expected_count) {
		if (kstrtouint(token, 0, &params[parsed_count]) != 0) {
			kfree(copy);
			return -EINVAL;
		}
		token = strsep(&copy, " ");
		parsed_count++;
	}

	kfree(copy);
	return (parsed_count == expected_count) ? 0 : -EINVAL;
}

static ssize_t tpwr_didt_show_common(struct pmodel_pcd_dev *pcd, char *buf,
							const char *attr_name, const char *th_name)
{
	int ret, len = 0;
	struct pmodel_msg msg = {0};
	struct dpm_sw_totpwr_th *totpwr_th;
	int i;

	for (i = 0; i < 2; i++) {
		ret = pmodel_rpc_pcd_tpwr_didt_get(pcd, &msg, attr_name, i);

		if (ret || handle_rpc_error(&msg, buf, &len))
			return len;

		totpwr_th = (struct dpm_sw_totpwr_th *)msg.params;

		len += scnprintf(buf + len, PAGE_SIZE - len, "%s %s th :\n",
				attr_name, i == 0 ? "low" : "high");
		len += scnprintf(buf + len, PAGE_SIZE - len, "pcd_gear0 : %u\n", totpwr_th->totpwr_th0);
		len += scnprintf(buf + len, PAGE_SIZE - len, "pcd_gear1 : %u\n", totpwr_th->totpwr_th1);
		len += scnprintf(buf + len, PAGE_SIZE - len, "pcd_gear2 : %u\n", totpwr_th->totpwr_th2);
	}

	return len;
}

static void tpwr_didt_set_val(uint32_t req_type, unsigned int *params, struct pcd_req *pcd_info)
{
	if (req_type == PMODEL_MSG_VAR_PCD_DIDT_MASK)
		pcd_info->set_val0 = params[0];
	else if (req_type == PMODEL_MSG_VAR_PCD_WIN_REQ) {
		pcd_info->mask = (uint8_t)params[0];
		pcd_info->set_val0 = params[1];
	} else {
		pcd_info->enable = (uint8_t)params[0];
		pcd_info->mask = (uint8_t)params[1];
		pcd_info->set_val0 = params[2];
	}
}

static ssize_t tpwr_didt_store_common(struct pmodel_pcd_dev *pcd, const char *buf, size_t count,
						 uint32_t req_type, int param_count)
{
	int ret;
	unsigned int params[3] = {0};
	struct pmodel_msg msg = {0};
	struct pcd_req *pcd_info = (struct pcd_req *)msg.params;

	pr_info("tpwr didt store!!\n");

	ret = parse_uint_params(buf, params, param_count);
	if (ret) {
		pr_err("Expected %d parameters\n", param_count);
		return ret;
	}

	pcd_info->pcd_id = pcd->pcd_id;
	pcd_info->req_type = req_type;

	tpwr_didt_set_val(req_type, params, pcd_info);

	ret = pmodel_rpc_pcd_info_set(pcd, &msg);
	return ret ? -EIO : count;
}

static ssize_t tpwr_power_show(struct pmodel_pcd_dev *pcd, char *buf)
{
	return tpwr_didt_show_common(pcd, buf, "TPWR_POWER", "tpwr_power");
}

static ssize_t tpwr_power_store(struct pmodel_pcd_dev *pcd, const char *buf, size_t count)
{
	return tpwr_didt_store_common(pcd, buf, count, PMODEL_MSG_VAR_PCD_TPWR_POWER, 3);
}

static struct tpwr_didt_attr tpwr_didt_attr_TPWR_POWER = __ATTR(tpwr_power, 0644,
	tpwr_power_show, tpwr_power_store);

static ssize_t didt_profile_show(struct pmodel_pcd_dev *pcd, char *buf)
{
	return tpwr_didt_show_common(pcd, buf, "DIDT_PROFILE", "DIDT_PROFILE");
}

static ssize_t didt_profile_store(struct pmodel_pcd_dev *pcd, const char *buf, size_t count)
{
	return tpwr_didt_store_common(pcd, buf, count, PMODEL_MSG_VAR_PCD_DIDT_PROFILE, 3);
}

static struct tpwr_didt_attr tpwr_didt_attr_DIDT_PROFILE = __ATTR(didt_profile, 0644,
	didt_profile_show, didt_profile_store);

static ssize_t win_cfg_show(struct pmodel_pcd_dev *pcd, char *buf)
{
	int ret, len = 0;
	struct pmodel_msg msg = {0};
	struct dpm_sw_totpwr_th *totpwr_th;

	ret = pmodel_rpc_pcd_tpwr_didt_get(pcd, &msg, "WIN_CFG", 0);
	if (ret || handle_rpc_error(&msg, buf, &len))
		return len;

	totpwr_th = (struct dpm_sw_totpwr_th *)msg.params;

	len += scnprintf(buf + len, PAGE_SIZE - len, "lowth_win : %u\n", totpwr_th->totpwr_th0);
	len += scnprintf(buf + len, PAGE_SIZE - len, "highth_win : %u\n", totpwr_th->totpwr_th1);
	len += scnprintf(buf + len, PAGE_SIZE - len, "multi_win : %u\n", totpwr_th->totpwr_th2);
	return len;
}

static ssize_t win_cfg_store(struct pmodel_pcd_dev *pcd, const char *buf, size_t count)
{
	return tpwr_didt_store_common(pcd, buf, count, PMODEL_MSG_VAR_PCD_WIN_REQ, 2);
}

static struct tpwr_didt_attr tpwr_didt_attr_WIN_CFG = __ATTR(win_cfg, 0644,
	win_cfg_show, win_cfg_store);

static ssize_t mask_show(struct pmodel_pcd_dev *pcd, char *buf)
{
	int ret, len = 0;
	struct pmodel_msg msg = {0};

	ret = pmodel_rpc_pcd_tpwr_didt_mask_get(pcd, &msg);
	if (ret || handle_rpc_error(&msg, buf, &len))
		return len;

	len += scnprintf(buf + len, PAGE_SIZE - len, "mask : %u\n", msg.params[0]);
	return len;
}

static ssize_t mask_store(struct pmodel_pcd_dev *pcd, const char *buf, size_t count)
{
	return tpwr_didt_store_common(pcd, buf, count, PMODEL_MSG_VAR_PCD_DIDT_MASK, 1);
}

static struct tpwr_didt_attr tpwr_didt_attr_MASK = __ATTR(tpwr_didt_mask, 0644,
	mask_show, mask_store);

static struct attribute *tpwr_didt_attrs[] = {
	&tpwr_didt_attr_TPWR_POWER.attr,
	&tpwr_didt_attr_DIDT_PROFILE.attr,
	&tpwr_didt_attr_WIN_CFG.attr,
	&tpwr_didt_attr_MASK.attr,
	NULL,
};

ATTRIBUTE_GROUPS(tpwr_didt);

static ssize_t base_cfg_show_common(struct pmodel_pcd_dev *pcd, char *buf,
						 const char *func_name, uint32_t req_type)
{
	int ret, len = 0;
	struct pmodel_msg msg = {0};

	ret = (req_type == PMODEL_MSG_VAR_PCD_COMMON) ?
		pmodel_rpc_pcd_common_cfg_get(pcd, &msg) :
		pmodel_rpc_pcd_event_vot_get(pcd, &msg);

	if (ret || handle_rpc_error(&msg, buf, &len))
		return len;

	len += scnprintf(buf + len, PAGE_SIZE - len, "%s : %u\n", func_name, msg.params[0]);
	return len;
}

static ssize_t base_cfg_store_common(struct pmodel_pcd_dev *pcd, const char *buf, size_t count,
						uint32_t req_type)
{
	int ret;
	unsigned int param;
	struct pmodel_msg msg = {0};
	struct pcd_req *pcd_info = (struct pcd_req *)msg.params;

	pr_info("%s_store!!\n", (req_type == PMODEL_MSG_VAR_PCD_COMMON) ? "common_cfg" : "pcd_event_vot");

	ret = parse_uint_params(buf, &param, 1);
	if (ret) {
		pr_err("Expected 1 parameter\n");
		return ret;
	}

	pcd_info->pcd_id = pcd->pcd_id;
	pcd_info->req_type = req_type;
	pcd_info->set_val0 = param;

	ret = pmodel_rpc_pcd_info_set(pcd, &msg);
	return ret ? -EIO : count;
}

static ssize_t common_cfg_show(struct pmodel_pcd_dev *pcd, char *buf)
{
	return base_cfg_show_common(pcd, buf, "common_cfg", PMODEL_MSG_VAR_PCD_COMMON);
}

static ssize_t common_cfg_store(struct pmodel_pcd_dev *pcd, const char *buf, size_t count)
{
	return base_cfg_store_common(pcd, buf, count, PMODEL_MSG_VAR_PCD_COMMON);
}

static struct base_cfg_attr base_cfg_attr_COMMON_CFG = __ATTR(common_cfg, 0644, common_cfg_show, common_cfg_store);

static ssize_t pcd_event_vot_show(struct pmodel_pcd_dev *pcd, char *buf)
{
	return base_cfg_show_common(pcd, buf, "pcd_event_vot", PMODEL_MSG_VAR_PCD_EVENT_VOT);
}

static ssize_t pcd_event_vot_store(struct pmodel_pcd_dev *pcd, const char *buf, size_t count)
{
	return base_cfg_store_common(pcd, buf, count, PMODEL_MSG_VAR_PCD_EVENT_VOT);
}

static struct base_cfg_attr base_cfg_attr_PCD_EVENT_VOT = __ATTR(pcd_event_vot, 0644, pcd_event_vot_show, pcd_event_vot_store);

static struct attribute *base_cfg_attrs[] = {
	&base_cfg_attr_COMMON_CFG.attr,
	&base_cfg_attr_PCD_EVENT_VOT.attr,
	NULL,
};

ATTRIBUTE_GROUPS(base_cfg);

static ssize_t debug_en_mask_show(struct pmodel_pcd_dev *pcd, char *buf)
{
	int ret, len = 0;
	struct pmodel_msg msg = {0};
	struct pcd_debug_info *pcd_debug_info;

	ret = pmodel_rpc_pcd_dfx_get(pcd, &msg, 0);
	if (ret || handle_rpc_error(&msg, buf, &len))
		return len;

	pcd_debug_info = (struct pcd_debug_info *)msg.params;

	len += scnprintf(buf + len, PAGE_SIZE - len, "debug_en       : %u\n", pcd_debug_info->pcd_debug_info0);
	len += scnprintf(buf + len, PAGE_SIZE - len, "debug_info_sel : %u\n", pcd_debug_info->pcd_debug_info1);
	return len;
}

static ssize_t debug_en_mask_store(struct pmodel_pcd_dev *pcd, const char *buf, size_t count)
{
	int ret;
	unsigned int params[2];
	struct pmodel_msg msg = {0};
	struct pcd_req *pcd_info = (struct pcd_req *)msg.params;

	ret = parse_uint_params(buf, params, 2);
	if (ret) {
		pr_err("Expected 2 parameters\n");
		return ret;
	}

	pcd_info->pcd_id = pcd->pcd_id;
	pcd_info->req_type = PMODEL_MSG_VAR_PCD_DFX_INFO;
	pcd_info->set_val0 = (uint8_t)params[0];
	pcd_info->set_val1 = (uint8_t)params[1];

	ret = pmodel_rpc_pcd_info_set(pcd, &msg);
	return ret ? -EIO : count;
}

static struct dfx_attr dfx_attr_DEBUG_EN_MASK = __ATTR(debug_en_mask, 0644,
	debug_en_mask_show, debug_en_mask_store);

static ssize_t debug_info_show(struct pmodel_pcd_dev *pcd, char *buf)
{
	int ret, len = 0;
	struct pmodel_msg msg = {0};
	struct pcd_debug_info *pcd_debug_info;

	ret = pmodel_rpc_pcd_dfx_get(pcd, &msg, 1);
	if (ret || handle_rpc_error(&msg, buf, &len))
		return len;

	pcd_debug_info = (struct pcd_debug_info *)msg.params;

	len += scnprintf(buf + len, PAGE_SIZE - len, "debuginfo0 : %u\n", pcd_debug_info->pcd_debug_info0);
	len += scnprintf(buf + len, PAGE_SIZE - len, "debuginfo1 : %u\n", pcd_debug_info->pcd_debug_info1);
	len += scnprintf(buf + len, PAGE_SIZE - len, "debuginfo2 : %u\n", pcd_debug_info->pcd_debug_info2);
	return len;
}

static struct dfx_attr dfx_attr_DEBUG_INFO = __ATTR_RO(debug_info);

static struct attribute *dfx_attrs[] = {
	&dfx_attr_DEBUG_EN_MASK.attr,
	&dfx_attr_DEBUG_INFO.attr,
	NULL,
};

ATTRIBUTE_GROUPS(dfx);

static ssize_t _tpwr_didt_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct pmodel_pcd_dev *pcd = container_of(kobj, struct pmodel_pcd_dev, tpwr_didt_kobj);
	struct tpwr_didt_attr *tpwr_didt_attr = container_of(attr, struct tpwr_didt_attr, attr);
	ssize_t ret = -EIO;

	if (tpwr_didt_attr->show)
		ret = tpwr_didt_attr->show(pcd, buf);

	return ret;
}

static ssize_t _tpwr_didt_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct pmodel_pcd_dev *pcd = container_of(kobj, struct pmodel_pcd_dev, tpwr_didt_kobj);
	struct tpwr_didt_attr *tpwr_didt_attr = container_of(attr, struct tpwr_didt_attr, attr);
	ssize_t ret = -EIO;

	if (tpwr_didt_attr->store)
		ret = tpwr_didt_attr->store(pcd, buf, count);

	return ret;
}

static const struct sysfs_ops tpwr_didt_sysfs_ops = {
	.show = _tpwr_didt_show,
	.store = _tpwr_didt_store,
};

static ssize_t _base_cfg_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct pmodel_pcd_dev *pcd = container_of(kobj, struct pmodel_pcd_dev, base_cfg_kobj);
	struct base_cfg_attr *base_cfg_attr = container_of(attr, struct base_cfg_attr, attr);
	ssize_t ret = -EIO;

	if (base_cfg_attr->show)
		ret = base_cfg_attr->show(pcd, buf);

	return ret;
}

static ssize_t _base_cfg_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct pmodel_pcd_dev *pcd = container_of(kobj, struct pmodel_pcd_dev, base_cfg_kobj);
	struct base_cfg_attr *base_cfg_attr = container_of(attr, struct base_cfg_attr, attr);
	ssize_t ret = -EIO;

	if (base_cfg_attr->store)
		ret = base_cfg_attr->store(pcd, buf, count);

	return ret;
}

static const struct sysfs_ops base_cfg_sysfs_ops = {
	.show = _base_cfg_show,
	.store = _base_cfg_store,
};

static ssize_t _dfx_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct pmodel_pcd_dev *pcd = container_of(kobj, struct pmodel_pcd_dev, dfx_kobj);
	struct dfx_attr *dfx_attr = container_of(attr, struct dfx_attr, attr);
	ssize_t ret = -EIO;

	if (dfx_attr->show)
		ret = dfx_attr->show(pcd, buf);

	return ret;
}

static ssize_t _dfx_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct pmodel_pcd_dev *pcd = container_of(kobj, struct pmodel_pcd_dev, dfx_kobj);
	struct dfx_attr *dfx_attr = container_of(attr, struct dfx_attr, attr);
	ssize_t ret = -EIO;

	if (dfx_attr->store)
		ret = dfx_attr->store(pcd, buf, count);

	return ret;
}

static const struct sysfs_ops dfx_sysfs_ops = {
	.show = _dfx_show,
	.store = _dfx_store,
};

static struct kobj_type tpwr_didt_ktype = {
	.sysfs_ops = &tpwr_didt_sysfs_ops,
	.default_groups = tpwr_didt_groups,
};

static struct kobj_type base_cfg_ktype = {
	.sysfs_ops = &base_cfg_sysfs_ops,
	.default_groups = base_cfg_groups,
};

static struct kobj_type dfx_ktype = {
	.sysfs_ops = &dfx_sysfs_ops,
	.default_groups = dfx_groups,
};

void __pmodel_sysfs_dpm_pcd_sub_init(struct pmodel_pcd_dev *pcd)
{
	int ret;

	kobject_init(&pcd->tpwr_didt_kobj, &tpwr_didt_ktype);
	ret = kobject_add(&pcd->tpwr_didt_kobj, &pcd->kobj, "tpwr_didt");
	if (ret != 0) {
		pr_err("Failed to add tpwr_didt kobject: %d\n", ret);
		kobject_put(&pcd->tpwr_didt_kobj);
	}

	kobject_init(&pcd->base_cfg_kobj, &base_cfg_ktype);
	ret = kobject_add(&pcd->base_cfg_kobj, &pcd->kobj, "base_cfg");
	if (ret != 0) {
		pr_err("Failed to add base_cfg kobject: %d\n", ret);
		kobject_put(&pcd->base_cfg_kobj);
	}

	kobject_init(&pcd->dfx_kobj, &dfx_ktype);
	ret = kobject_add(&pcd->dfx_kobj, &pcd->kobj, "dfx");
	if (ret != 0) {
		pr_err("Failed to add dfx kobject: %d\n", ret);
		kobject_put(&pcd->dfx_kobj);
	}
}

void __pmodel_sysfs_dpm_pcd_sub_exit(struct pmodel_pcd_dev *pcd)
{
	kobject_del(&pcd->dfx_kobj);
	kobject_del(&pcd->base_cfg_kobj);
	kobject_del(&pcd->tpwr_didt_kobj);
}


