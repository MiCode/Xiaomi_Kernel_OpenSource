// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include "eadvfs.h"
#include <linux/cpufreq.h>
#include <linux/cpumask.h>
#include <linux/cpuhotplug.h>
#include <linux/list.h>
#include <linux/kobject.h>
#include <linux/spinlock.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/workqueue.h>
#include <linux/irq_work.h>

#define INVALID_LEVEL (-1)
static LIST_HEAD(g_eadvfs_rule_list);
static enum cpuhp_state eadvfs_hp_state;
static bool g_eadvfs_init;

struct master_eadvfs_dev {
	struct cpufreq_policy *policy;
	unsigned int *freq_list;
	struct eadvfs_rule *rule;
	struct cpumask cpus;
	struct cpumask idle_mask;
	struct cpumask hp_mask;
};

struct slave_eadvfs_dev {
	unsigned int *freq_list;
	struct freq_qos_request min_req;
	struct freq_qos_request max_req;
	struct eadvfs_rule *rule;
};

struct eadvfs_rule {
	struct list_head node;
	struct kobject kobj;
	struct master_eadvfs_dev *master;
	unsigned int slave_num;
	struct slave_eadvfs_dev *slave_list;
	spinlock_t lock;
	int limit_level;
	unsigned int level_num; /* all masters and slaves should have same level */
	bool up_limit;
	bool enable;
	struct irq_work irq_work;
	struct work_struct qos_work;
};

/*
 * Freq list must be ascending ordered.
 * up_limit: if target_freq <= master->freq_list[i], slave_up_limit <= slave->freq_list[i];
 * dn_limit: if target_freq >= master->freq_list[i], slave_up_limit >= slave->freq_list[i];
 */
static unsigned int get_limit_level(struct master_eadvfs_dev *master, unsigned int target_freq)
{
	unsigned int i;
	struct eadvfs_rule *rule = master->rule;
	bool up_limit = rule->up_limit;
	int level = up_limit ? 0 : INVALID_LEVEL;

	for (i = 0; i < rule->level_num; i++) {
		if ((up_limit && target_freq > master->freq_list[i]) ||
		    (!up_limit && target_freq >= master->freq_list[i]))
			level++;
		else
			break;
	}
	if (up_limit && level == rule->level_num)
		level = INVALID_LEVEL;

	return level;
}

static bool eadvfs_cluster_down(struct eadvfs_rule *rule)
{
	struct cpumask offline_cpus;

	cpumask_or(&offline_cpus, &rule->master->idle_mask, &rule->master->hp_mask);
	return cpumask_subset(&rule->master->cpus, &offline_cpus);
}

static void eadvfs_rule_update(struct eadvfs_rule *rule, unsigned int target_freq)
{
	unsigned long flags;
	unsigned int new_level;

	if (eadvfs_cluster_down(rule))
		target_freq = 0x7fffffff;

	new_level = rule->enable ? get_limit_level(rule->master, target_freq) : INVALID_LEVEL;

	spin_lock_irqsave(&rule->lock, flags);
	if (rule->limit_level != new_level) {
		rule->limit_level = new_level;
		spin_unlock_irqrestore(&rule->lock, flags);
		if (g_eadvfs_init)
			irq_work_queue(&rule->irq_work);
	} else {
		spin_unlock_irqrestore(&rule->lock, flags);
	}
}

static void eadvfs_irq_handler(struct irq_work *work)
{
	struct eadvfs_rule *rule = container_of(work, struct eadvfs_rule, irq_work);

	queue_work(system_freezable_power_efficient_wq, &rule->qos_work);
}

/* limit must change before calling this func */
static void eadvfs_freq_qos_update(struct work_struct *work)
{
	struct eadvfs_rule *rule = container_of(work, struct eadvfs_rule, qos_work);
	unsigned long flags;
	unsigned int limit_freq, limit_level, i;

	spin_lock_irqsave(&rule->lock, flags);
	limit_level = rule->limit_level;
	spin_unlock_irqrestore(&rule->lock, flags);

	for (i = 0; i < rule->slave_num; i++) {
		struct slave_eadvfs_dev *slave = &rule->slave_list[i];

		if (rule->up_limit) {
			limit_freq = limit_level == INVALID_LEVEL ?
				     FREQ_QOS_MAX_DEFAULT_VALUE : slave->freq_list[limit_level];
			freq_qos_update_request(&slave->max_req, limit_freq);
		} else {
			limit_freq = limit_level == INVALID_LEVEL ?
				     1 : slave->freq_list[limit_level];
			freq_qos_update_request(&slave->min_req, limit_freq);
		}
	}
}

void eadvfs_update(struct cpufreq_policy *policy, unsigned int target_freq)
{
	struct eadvfs_rule *rule;

	/* Find the rule associated with this policy */
	list_for_each_entry(rule, &g_eadvfs_rule_list, node) {
		if (rule->master->policy != policy)
			continue;

		eadvfs_rule_update(rule, target_freq);
	}
}

void eadvfs_idle_enter(unsigned int cpu)
{
	struct eadvfs_rule *rule;

	list_for_each_entry(rule, &g_eadvfs_rule_list, node) {
		if (cpumask_test_cpu(cpu, &rule->master->cpus)) {
			cpumask_set_cpu(cpu, &rule->master->idle_mask);
			eadvfs_rule_update(rule, rule->master->policy->cur);
			break;
		}
	}
}

void eadvfs_idle_exit(unsigned int cpu)
{
	struct eadvfs_rule *rule;

	list_for_each_entry(rule, &g_eadvfs_rule_list, node) {
		if (cpumask_test_cpu(cpu, &rule->master->cpus)) {
			cpumask_clear_cpu(cpu, &rule->master->idle_mask);
			eadvfs_rule_update(rule, rule->master->policy->cur);
			break;
		}
	}
}

static int eadvfs_hp_online(unsigned int cpu)
{
	struct eadvfs_rule *rule;

	list_for_each_entry(rule, &g_eadvfs_rule_list, node) {
		if (cpumask_test_cpu(cpu, &rule->master->cpus)) {
			cpumask_clear_cpu(cpu, &rule->master->hp_mask);
			eadvfs_rule_update(rule, rule->master->policy->cur);
			break;
		}
	}
	return 0;
}

static int eadvfs_hp_offline(unsigned int cpu)
{
	struct eadvfs_rule *rule;

	list_for_each_entry(rule, &g_eadvfs_rule_list, node) {
		if (cpumask_test_cpu(cpu, &rule->master->cpus)) {
			cpumask_set_cpu(cpu, &rule->master->hp_mask);
			eadvfs_rule_update(rule, 0);
			break;
		}
	}
	return 0;
}

static struct cpufreq_policy *find_policy_by_cpu(struct device_node *rule_np,
						 const char *prop_name)
{
	struct device_node *cpu_np;
	struct cpufreq_policy *policy;
	unsigned int cpu;
	int count, i;

	count = of_count_phandle_with_args(rule_np, prop_name, NULL);
	if (count <= 0)
		return NULL;

	for (i = 0; i < count; i++) {
		cpu_np = of_parse_phandle(rule_np, prop_name, i);
		if (cpu_np == NULL)
			continue;

		cpu = of_cpu_node_to_id(cpu_np);
		of_node_put(cpu_np);

		if (cpu >= nr_cpu_ids)
			continue;

		policy = cpufreq_cpu_get_raw(cpu);
		if (policy != NULL)
			return policy;
	}

	return NULL;
}

static int eadvfs_freq_list_init(struct device *dev, struct device_node *np,
				 const char *prop_name, unsigned int level_num,
				 unsigned int **freq_list)
{
	int ret, freq_count;

	freq_count = of_property_count_u32_elems(np, prop_name);
	if ((unsigned int)freq_count != level_num) {
		dev_err(dev, "%s: expect %u elems, got %d\n",
			prop_name, level_num, freq_count);
		return -EINVAL;
	}

	*freq_list = devm_kzalloc(dev, sizeof(u32) * level_num, GFP_KERNEL);
	if (IS_ERR_OR_NULL(*freq_list))
		return -ENOMEM;

	ret = of_property_read_u32_array(np, prop_name, *freq_list, level_num);
	if (ret != 0) {
		dev_err(dev, "failed to read %s\n", prop_name);
		return ret;
	}

	return 0;
}

static int eadvfs_slave_freq_qos_init(struct device *dev, struct device_node *np,
				      unsigned int idx, struct slave_eadvfs_dev *slave)
{
	char prop_name[32];
	struct cpufreq_policy *policy;
	int ret;

	snprintf(prop_name, sizeof(prop_name), "slave%u", idx);

	policy = find_policy_by_cpu(np, prop_name);
	if (policy == NULL) {
		dev_err(dev, "%s: no cpufreq policy found\n", prop_name);
		return -EINVAL;
	}

	ret = freq_qos_add_request(&policy->constraints,
				   &slave->min_req,
				   FREQ_QOS_MIN,
				   FREQ_QOS_MIN_DEFAULT_VALUE);
	if (ret < 0) {
		dev_err(dev, "%s: failed to add min_qos\n", prop_name);
		return ret;
	}

	ret = freq_qos_add_request(&policy->constraints,
				   &slave->max_req,
				   FREQ_QOS_MAX,
				   FREQ_QOS_MAX_DEFAULT_VALUE);
	if (ret < 0) {
		dev_err(dev, "%s: failed to add max_qos\n", prop_name);
		freq_qos_remove_request(&slave->min_req);
		return ret;
	}

	return 0;
}

static int eadvfs_dev_init(struct device *dev, struct device_node *np,
			   struct eadvfs_rule *rule)
{
	char freq_prop[32];
	unsigned int i;
	int ret;

	/* allocate and init master */
	rule->master = devm_kzalloc(dev, sizeof(struct master_eadvfs_dev), GFP_KERNEL);
	if (IS_ERR_OR_NULL(rule->master))
		return -ENOMEM;

	rule->master->policy = find_policy_by_cpu(np, "master");
	if (rule->master->policy == NULL) {
		dev_err(dev, "master: no cpufreq policy found\n");
		return -EINVAL;
	}
	dev_info(dev, "find cpu%u policy\n", rule->master->policy->cpu);
	cpumask_copy(&rule->master->cpus, rule->master->policy->related_cpus);
	ret = eadvfs_freq_list_init(dev, np, "master_freq", rule->level_num,
				    &rule->master->freq_list);
	if (ret != 0)
		return ret;

	rule->master->rule = rule;

	/* allocate and init slave list */
	rule->slave_list = devm_kzalloc(dev,
					sizeof(struct slave_eadvfs_dev) * rule->slave_num,
					GFP_KERNEL);
	if (IS_ERR_OR_NULL(rule->slave_list))
		return -ENOMEM;

	for (i = 0; i < rule->slave_num; i++) {
		(void)snprintf(freq_prop, sizeof(freq_prop), "slave%u_freq", i);

		ret = eadvfs_freq_list_init(dev, np, freq_prop, rule->level_num,
					    &rule->slave_list[i].freq_list);
		if (ret != 0)
			return ret;

		ret = eadvfs_slave_freq_qos_init(dev, np, i, &rule->slave_list[i]);
		if (ret != 0)
			return ret;

		rule->slave_list[i].rule = rule;
	}

	return 0;
}

/* sysfs attributes */
static ssize_t enable_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	struct eadvfs_rule *rule = container_of(kobj, struct eadvfs_rule, kobj);

	return sysfs_emit(buf, "%d\n", rule->enable);
}

static ssize_t enable_store(struct kobject *kobj, struct kobj_attribute *attr,
			    const char *buf, size_t count)
{
	struct eadvfs_rule *rule = container_of(kobj, struct eadvfs_rule, kobj);
	bool enable;
	int ret;

	ret = kstrtobool(buf, &enable);
	if (ret)
		return ret;

	rule->enable = enable;
	eadvfs_rule_update(rule, rule->master->policy->cur);

	return count;
}

static ssize_t info_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	struct eadvfs_rule *rule = container_of(kobj, struct eadvfs_rule, kobj);

	return sysfs_emit(buf, "master: %s\nslave_num: %u\nlevel_num: %u\n"
			  "up_limit: %d\nlimit_level: %d\n",
			  rule->master->policy->freq_table ?
			  "valid" : "null",
			  rule->slave_num, rule->level_num,
			  rule->up_limit, rule->limit_level);
}

static struct kobj_attribute enable_attr = __ATTR_RW(enable);
static struct kobj_attribute info_attr = __ATTR_RO(info);

static struct attribute *eadvfs_rule_attrs[] = {
	&enable_attr.attr,
	&info_attr.attr,
	NULL,
};
ATTRIBUTE_GROUPS(eadvfs_rule);

static void eadvfs_rule_kobj_release(struct kobject *kobj)
{
	/* kobject is part of eadvfs_rule allocated with devm_kzalloc */
}

static struct kobj_type eadvfs_rule_ktype = {
	.release = eadvfs_rule_kobj_release,
	.sysfs_ops = &kobj_sysfs_ops,
	.default_groups = eadvfs_rule_groups,
};

static int eadvfs_probe(struct platform_device *pdev)
{
	int ret;
	struct device *dev = &pdev->dev;
	struct eadvfs_rule *rule = NULL;
	struct device_node *child = NULL;
	struct device_node *np = pdev->dev.of_node;
	unsigned int rule_idx = 0;

	for_each_child_of_node(np, child) {
		rule = devm_kzalloc(&pdev->dev, sizeof(struct eadvfs_rule), GFP_KERNEL);
		if (rule == NULL) {
			of_node_put(child);
			return -ENOMEM;
		}

		rule->enable = of_property_read_bool(child, "enable_default");
		rule->up_limit = of_property_read_bool(child, "up_limit");
		ret = of_property_read_u32(child, "slave_num", &rule->slave_num);
		if (ret != 0 || rule->slave_num == 0) {
			dev_err(dev, "slave_num err\n");
			of_node_put(child);
			return ret;
		}
		ret = of_property_read_u32(child, "level_num", &rule->level_num);
		if (ret != 0 || rule->level_num == 0) {
			dev_err(dev, "level_num err\n");
			of_node_put(child);
			return ret;
		}
		ret = eadvfs_dev_init(dev, child, rule);
		if (ret != 0) {
			of_node_put(child);
			return ret;
		}

		spin_lock_init(&rule->lock);
		init_irq_work(&rule->irq_work, eadvfs_irq_handler);
		INIT_WORK(&rule->qos_work, eadvfs_freq_qos_update);

		/* update initial state */
		eadvfs_rule_update(rule, rule->master->policy->cur);

		/* init kobject */
		ret = kobject_init_and_add(&rule->kobj, &eadvfs_rule_ktype,
					   &dev->kobj, "rule%u", rule_idx++);
		if (ret != 0) {
			kobject_put(&rule->kobj);
			of_node_put(child);
			return ret;
		}

		list_add_tail(&rule->node, &g_eadvfs_rule_list);
	}

	return 0;
}

int eadvfs_init(void)
{
	struct device_node *np;
	struct platform_device *pdev;
	int ret;

	np = of_find_compatible_node(NULL, NULL, "xring,eadvfs");
	if (!np)
		return -ENODEV;

	pdev = of_find_device_by_node(np);
	of_node_put(np);
	if (!pdev)
		return -ENODEV;

	ret = eadvfs_probe(pdev);
	if (ret != 0)
		return ret;

	ret = cpuhp_setup_state(CPUHP_AP_ONLINE_DYN, "eadvfs:online",
				eadvfs_hp_online, eadvfs_hp_offline);
	if (ret < 0)
		return ret;

	eadvfs_hp_state = ret;
	g_eadvfs_init = true;
	return 0;
}

void eadvfs_exit(void)
{
	struct eadvfs_rule *rule, *tmp;
	unsigned int i;

	cpuhp_remove_state(eadvfs_hp_state);

	list_for_each_entry_safe(rule, tmp, &g_eadvfs_rule_list, node) {
		irq_work_sync(&rule->irq_work);
		cancel_work_sync(&rule->qos_work);

		for (i = 0; i < rule->slave_num; i++) {
			freq_qos_remove_request(&rule->slave_list[i].min_req);
			freq_qos_remove_request(&rule->slave_list[i].max_req);
		}

		kobject_put(&rule->kobj);
		list_del(&rule->node);
	}
}
