// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 */
#define pr_fmt(fmt)     "VOLT_SWITCH_MNG: " fmt
#define dev_fmt(fmt)    pr_fmt(fmt)

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/debugfs.h>
#include "drivers/regulator/internal.h"
#include "soc/xring/xr_regulator_mng.h"

#define VOLT_SWTICH_DEBUGFS_DIRNAME  "xr_volt_switch"
#define REGL_NAME_LEN  32
static struct dentry *s_debug_root;

struct volt_switch_notifier_info {
	struct notifier_block nb;
	char             regl_name[REGL_NAME_LEN];
	struct regulator *regl;  /* sub regulator consumer */

	u32  parent_vote_uv; /* volt voltage to parent regulator */
	bool en_stat;        /* this sub regultor enable stat */

	struct volt_switch_mng_info *mng_info;
};

struct volt_switch_mng_info {
	struct device    *dev;
	struct regulator *supply_regl; /* parent regulator */
	char             supply_regl_name[REGL_NAME_LEN];
	u32              supply_regl_max_uv;
	u32              supply_vote_uv;

	bool             vote_en;
	/* all the sub reglator notifier and vote info */
	struct volt_switch_notifier_info *notifier_infos;
	int notifier_info_num;
	struct mutex en_stat_lock;

	struct dentry *debug_entry;
};

static int volt_switch_decision(struct volt_switch_mng_info *mng_info,
		struct volt_switch_notifier_info *notifier_infos, int vote_num)
{
	struct device *dev = mng_info->dev;
	struct volt_switch_notifier_info *ni;
	int index;
	u32 volt_vote_uv = 0;
	int ret;

	if (!mng_info->vote_en)
		return 0;

	for (index = 0; index < vote_num; index++) {
		ni = &notifier_infos[index];
		if (!ni->en_stat)
			continue;
		if (volt_vote_uv < ni->parent_vote_uv)
			volt_vote_uv = ni->parent_vote_uv;
	}

	if (volt_vote_uv && (volt_vote_uv != mng_info->supply_vote_uv)) {
		if (volt_vote_uv > mng_info->supply_regl_max_uv)
			volt_vote_uv = mng_info->supply_regl_max_uv;
		ret = regulator_set_voltage(mng_info->supply_regl, volt_vote_uv,
				mng_info->supply_regl_max_uv);
		if (ret) {
			dev_err(dev, "vote %d uv failed(%d)\n", volt_vote_uv, ret);
			return ret;
		}
		mng_info->supply_vote_uv = volt_vote_uv;
		dev_dbg(dev, "vote %d uv success\n", volt_vote_uv);
	}

	return 0;
}

static int volt_switch_regl_notifier_callback(struct notifier_block *nb,
		unsigned long event, void *data)
{
	struct volt_switch_notifier_info *ni;
	struct volt_switch_mng_info *mng_info;
	bool en_stat = false;

	ni = container_of(nb, struct volt_switch_notifier_info, nb);
	mng_info = ni->mng_info;

	switch (event) {
	case REGULATOR_EVENT_PRE_ENABLE:
		en_stat = true;
		break;
	case REGULATOR_EVENT_ABORT_ENABLE:
		en_stat = false;
		break;
	case REGULATOR_EVENT_DISABLE:
		en_stat = false;
		break;
	default:
		return NOTIFY_DONE;
	}

	mutex_lock(&mng_info->en_stat_lock);
	ni->en_stat = en_stat;
	volt_switch_decision(mng_info,
			mng_info->notifier_infos, mng_info->notifier_info_num);
	mutex_unlock(&mng_info->en_stat_lock);

	return NOTIFY_OK;
}

static int update_sub_regl_en_stat(struct volt_switch_mng_info *mng_info,
		struct volt_switch_notifier_info *notifier_infos, int vote_num)
{
	struct volt_switch_notifier_info *ni;
	struct device *dev = mng_info->dev;
	int index;
	int ret;

	mutex_lock(&mng_info->en_stat_lock);
	for (index = 0; index < vote_num; index++) {
		ni = &notifier_infos[index];
		ret = regulator_is_enabled(ni->regl);
		if (ret < 0) {
			mutex_unlock(&mng_info->en_stat_lock);
			dev_err(dev, "vote%d get enable stat failed(%d)\n", index, ret);
			return ret;
		}
		ni->en_stat = !!ret;
	}
	ret = volt_switch_decision(mng_info, notifier_infos, vote_num);
	mutex_unlock(&mng_info->en_stat_lock);

	return ret;
}

static void volt_switch_mng_deinit(struct volt_switch_mng_info *mng_info)
{
	struct volt_switch_notifier_info *notifier_infos;
	u32 vote_num;
	int index = 0;

	notifier_infos = mng_info->notifier_infos;
	if (!notifier_infos)
		return;
	vote_num = mng_info->notifier_info_num;

	for (index = 0; index < vote_num; index++) {
		if (notifier_infos[index].nb.notifier_call) {
			regulator_unregister_notifier(notifier_infos[index].regl,
					&notifier_infos[index].nb);
			notifier_infos[index].nb.notifier_call = NULL;
		}

		if (notifier_infos[index].regl) {
			regulator_put(notifier_infos[index].regl);
			notifier_infos[index].regl = NULL;
		}
	}

	kfree(notifier_infos);
	mng_info->notifier_infos = NULL;
}

static int of_parse_volt_vote_info(struct volt_switch_mng_info *mng_info)
{
	struct device *dev = mng_info->dev;
	const struct device_node *np = dev->of_node;
	struct of_phandle_args phandle_args;
	struct volt_switch_notifier_info *notifier_infos;
	char prop_name[32] = {'\0'};
	char prop_prefix[32] = {'\0'};
	u32 vote_num = 0;
	int index = 0;
	int ret = 0;

	ret = of_property_read_u32(np, "volt_vote_num", &vote_num);
	if (ret) {
		dev_err(dev, "get volt_vote_num failed(%d)\n", ret);
		return ret;
	}

	notifier_infos = kcalloc(vote_num,
			sizeof(struct volt_switch_notifier_info), GFP_KERNEL);
	if (!notifier_infos)
		return -ENOMEM;

	/* get votex-supply */
	for (index = 0; index < vote_num; index++) {
		struct regulator *vote_regl;
		struct regulator_dev *vote_rdev;

		snprintf(prop_prefix, sizeof(prop_prefix), "vote%d", index);
		snprintf(prop_name, sizeof(prop_name), "vote%d-supply", index);
		ret = of_parse_phandle_with_fixed_args(np, prop_name, 1,
				0, &phandle_args);
		if (ret) {
			dev_info(dev, "get %s failed(%d)\n", prop_name, ret);
			goto fail_put_vote_supplys;
		}
		of_node_put(phandle_args.np);

		vote_regl = regulator_get(dev, prop_prefix);
		if (IS_ERR(vote_regl)) {
			dev_err(dev, "get %s failed(%ld)\n", prop_prefix, PTR_ERR(vote_regl));
			ret = PTR_ERR(vote_regl);
			goto fail_put_vote_supplys;
		}

		vote_rdev = vote_regl->rdev;
		strncpy(notifier_infos[index].regl_name, rdev_get_name(vote_rdev),
				sizeof(notifier_infos[index].regl_name) - 1);

		notifier_infos[index].regl = vote_regl;
		notifier_infos[index].parent_vote_uv = phandle_args.args[0] * 1000;
		notifier_infos[index].mng_info = mng_info;
	}

	/* register notifier */
	for (index = 0; index < vote_num; index++) {
		notifier_infos[index].nb.notifier_call = volt_switch_regl_notifier_callback;
		ret = regulator_register_notifier(notifier_infos[index].regl,
				&notifier_infos[index].nb);
		if (ret) {
			notifier_infos[index].nb.notifier_call = NULL;
			dev_err(dev, "register regulator notifier failed(%d)\n", ret);
			goto fail_unregister_notifier;
		}
	}

	/* update en_stat */
	ret = update_sub_regl_en_stat(mng_info, notifier_infos, vote_num);
	if (ret)
		dev_warn(dev, "update sub_regl en_stat failed(%d)\n", ret);

	mng_info->notifier_infos = notifier_infos;
	mng_info->notifier_info_num = vote_num;

	return 0;

fail_unregister_notifier:
	for (index = 0; index < vote_num; index++) {
		if (notifier_infos[index].nb.notifier_call) {
			regulator_unregister_notifier(notifier_infos[index].regl,
					&notifier_infos[index].nb);
			notifier_infos[index].nb.notifier_call = NULL;
		}
	}
fail_put_vote_supplys:
	for (index = 0; index < vote_num; index++) {
		if (notifier_infos[index].regl) {
			regulator_put(notifier_infos[index].regl);
			notifier_infos[index].regl = NULL;
		}
	}
	kfree(notifier_infos);

	return ret;
}

static int volt_switch_mng_init(struct volt_switch_mng_info *mng_info)
{
	struct device *dev = mng_info->dev;
	struct regulator *supply_regl;
	struct regulator_dev *rdev_parent;
	int ret = 0;

	if (!mng_info->supply_regl) {
		supply_regl = devm_regulator_get(dev, "parent");
		if (IS_ERR(supply_regl)) {
			dev_err(dev, "get parent supply failed(%ld)\n", PTR_ERR(supply_regl));
			return PTR_ERR(supply_regl);
		}
		mng_info->supply_regl = supply_regl;

		rdev_parent = supply_regl->rdev;
		strncpy(mng_info->supply_regl_name, rdev_get_name(rdev_parent),
				sizeof(mng_info->supply_regl_name) - 1);
		mng_info->supply_regl_max_uv = rdev_parent->constraints->max_uV;
	}

	ret = of_parse_volt_vote_info(mng_info);

	return ret;
}

static int vote_info_show(struct seq_file *s, void *data)
{
	struct device *dev = s->private;
	struct volt_switch_mng_info *mng_info = dev_get_drvdata(dev);
	struct volt_switch_notifier_info *notifier_infos;
	u32 vote_num;
	int index;

	notifier_infos = mng_info->notifier_infos;
	if (!notifier_infos)
		return 0;

	vote_num = mng_info->notifier_info_num;

	seq_printf(s, "%s: vote_volt=%d uv\n", mng_info->supply_regl_name, mng_info->supply_vote_uv);
	seq_printf(s, "vote_en=%d\n", mng_info->vote_en);
	seq_puts(s, "vote_id                   vote_regl_name vote_volt(uv) en_stat\n");
	seq_puts(s, "--------------------------------------------------------------\n");
	for (index = 0; index < vote_num; index++) {
		struct volt_switch_notifier_info *ni = &notifier_infos[index];

		seq_printf(s, "vote%3d %32s %13d %7d\n",
				index, ni->regl_name, ni->parent_vote_uv, ni->en_stat);
	}

	return 0;
}

static int volt_vote_open(struct inode *inode, struct file *filp)
{
	filp->private_data = inode->i_private;

	return nonseekable_open(inode, filp);
}

/*
 * u_buf format:  "vote_regl_name voltage_uv"
 * example:       "vir_regl_test 3150"
 */
static ssize_t volt_vote_write(struct file *filp, const char __user *u_buf,
			 size_t count, loff_t *ppos)
{
	struct volt_switch_mng_info *mng_info = filp->private_data;
	struct device *dev = mng_info->dev;
	char k_buf[64];
	size_t buf_size;
	char *regl_name_str = k_buf;
	char *volt_str = NULL;
	u32 vote_num = 0;
	u16 volt_vote_mv = 0;
	int index;

	if (!mng_info->notifier_infos) {
		dev_err(dev, "vote info is not inited!\n");
		return -EINVAL;
	}

	buf_size = min_t(size_t, count, (sizeof(k_buf) - 1));
	if (copy_from_user(k_buf, u_buf, buf_size))
		return -EFAULT;
	k_buf[buf_size] = '\0';

	volt_str = strchr(k_buf, ' ');
	if (!volt_str) {
		dev_err(dev, "invalid param %s\n", k_buf);
		return -EINVAL;
	}
	*volt_str = '\0';
	volt_str++;

	if (kstrtou16(volt_str, 10, &volt_vote_mv)) {
		dev_err(dev, "invalid volt %s\n", volt_str);
		return -EINVAL;
	}

	vote_num = mng_info->notifier_info_num;
	for (index = 0; index < vote_num; index++) {
		struct volt_switch_notifier_info *ni;

		ni = &mng_info->notifier_infos[index];
		if (!strcmp(ni->regl_name, regl_name_str)) {
			ni->parent_vote_uv = volt_vote_mv * 1000;
			return buf_size;
		}
	}

	dev_err(dev, "%s is not found\n", regl_name_str);
	return -EINVAL;
}

static const struct file_operations volt_vote_fops = {
	.owner	 = THIS_MODULE,
	.open	 = volt_vote_open,
	.write	 = volt_vote_write,
};

static int vote_en_get(void *data, u64 *val)
{
	struct volt_switch_mng_info *mng_info = (struct volt_switch_mng_info *)data;

	*val = mng_info->vote_en;
	return 0;
}

static int vote_en_set(void *data, u64 val)
{
	struct volt_switch_mng_info *mng_info = (struct volt_switch_mng_info *)data;
	int ret = 0;

	mng_info->vote_en = !!val;
	if (mng_info->vote_en) {
		ret = update_sub_regl_en_stat(mng_info,
				mng_info->notifier_infos, mng_info->notifier_info_num);
	}

	return ret;
}
DEFINE_DEBUGFS_ATTRIBUTE(vote_en_fops, vote_en_get, vote_en_set, "%llu\n");

static int volt_switch_debug_init(struct volt_switch_mng_info *mng_info)
{
	struct device *dev = mng_info->dev;
	struct dentry *debug_entry;

	debug_entry = debugfs_create_dir(mng_info->supply_regl_name, s_debug_root);
	if (IS_ERR_OR_NULL(debug_entry)) {
		dev_err(dev, "create debugfs dir failed(%ld)\n", PTR_ERR(debug_entry));
		return PTR_ERR(debug_entry);
	}
	mng_info->debug_entry = debug_entry;

	debugfs_create_devm_seqfile(dev, "vote_info", debug_entry, vote_info_show);
	debugfs_create_file("volt_vote", 0600, debug_entry, mng_info, &volt_vote_fops);
	debugfs_create_file("vote_en", 0600, debug_entry, mng_info, &vote_en_fops);

	return 0;
}

static void volt_switch_debug_deinit(struct volt_switch_mng_info *mng_info)
{
	debugfs_remove(mng_info->debug_entry);
	mng_info->debug_entry = NULL;
}

static int volt_switch_mng_probe(struct platform_device *pdev)
{
	int ret;
	struct volt_switch_mng_info *mng_info;

	mng_info = devm_kzalloc(&pdev->dev, sizeof(*mng_info), GFP_KERNEL);
	if (!mng_info)
		return -ENOMEM;
	mng_info->dev = &pdev->dev;
	mng_info->vote_en = true;
	mutex_init(&mng_info->en_stat_lock);

	ret = volt_switch_mng_init(mng_info);
	if (ret) {
		dev_err(&pdev->dev, "volt_switch_mng_init failed(%d)\n", ret);
		return ret;
	}

	platform_set_drvdata(pdev, mng_info);

	volt_switch_debug_init(mng_info);

	return 0;
}

static void volt_switch_mng_remove(struct platform_device *pdev)
{
	struct volt_switch_mng_info *mng_info = platform_get_drvdata(pdev);

	volt_switch_debug_deinit(mng_info);
	volt_switch_mng_deinit(mng_info);
}

static const struct of_device_id volt_switch_mng_match_table[] = {
	{ .compatible = "xring,volt_switch_mng", },
	{}
};
MODULE_DEVICE_TABLE(of, volt_switch_mng_match_table);

static struct platform_driver volt_switch_mng_driver = {
	.driver = {
		.name = "volt_switch_mng",
		.of_match_table = volt_switch_mng_match_table,
	},
	.probe = volt_switch_mng_probe,
	.remove = volt_switch_mng_remove,
};

static int volt_switch_mng_driver_init(void)
{
	s_debug_root = debugfs_create_dir(VOLT_SWTICH_DEBUGFS_DIRNAME, NULL);
	if (IS_ERR_OR_NULL(s_debug_root)) {
		pr_err("create debugfs dir %s failed(%ld)\n",
				VOLT_SWTICH_DEBUGFS_DIRNAME, PTR_ERR(s_debug_root));
		return PTR_ERR(s_debug_root);
	}

	return platform_driver_register(&volt_switch_mng_driver);
}

static void volt_switch_mng_driver_exit(void)
{
	platform_driver_unregister(&volt_switch_mng_driver);

	debugfs_remove(s_debug_root);
	s_debug_root = NULL;
}

module_init(volt_switch_mng_driver_init);
module_exit(volt_switch_mng_driver_exit);

MODULE_DESCRIPTION("X-Ring VOLT SWITCH MNG Driver");
MODULE_LICENSE("GPL v2");
