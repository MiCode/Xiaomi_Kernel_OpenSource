// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <dt-bindings/xring/platform-specific/ipc_resource.h>
#include <dt-bindings/xring/common/tsens/tsens_comm.h>
#include <linux/types.h>
#include <linux/notifier.h>
#include <linux/cpumask.h>
#include <soc/xring/ipc/xr_rproc.h>
#include <soc/xring/vote_mng.h>
#include <soc/xring/sched_walt.h>
#include "thermal_passive_policy.h"
#if IS_ENABLED(CONFIG_XRING_CPU_HOTPLUG_VOTE)
#include "cpu_hotplug_vote.h"
#endif
#define HP_ENABLE_MASK_BUF_SIZE 256

static struct thermal_passive_policy_data passive_policy;

static int __thermal_passive_policy_hotplug(cpumask_t *cpumask, bool offline)
{
#if IS_ENABLED(CONFIG_XRING_CPU_HOTPLUG_VOTE)
	int cpu = 0;
	int ret = 0;

	for_each_cpu(cpu, cpumask)
		ret |= cpu_hotplug_vote(VOTER_THERMAL, cpu, offline ? VOTE_OFFLINE : VOTE_ONLINE);

	return ret;
#else
	// TODO: if hotplug vote is not supported, we should queue add_cpu work
	return 0;
#endif
}

static void thermal_passive_policy_get_cpumask_for_cmd_idx(void *ipc_data, uint32_t cmd_idx, cpumask_t *res)
{
	uint32_t cpu_mask;
	unsigned int *msg = (unsigned int *)(ipc_data);

	cpumask_clear(res);
	if (cmd_idx > THERMAL_IPC_CMD_IDX_MAX)
		return;

	cpu_mask = msg[cmd_idx];
	while (cpu_mask != 0) {
		int cpu = __builtin_ffs(cpu_mask) - 1;

		cpumask_set_cpu(cpu, res);
		cpu_mask &= ~(1 << cpu);
	}
}

static void thermal_passive_policy_hp_update(struct thermal_passive_policy_data *policy)
{
	unsigned long flags;
	cpumask_t ops_cpu = CPU_MASK_NONE, ops_cpu2 = CPU_MASK_NONE;

	spin_lock_irqsave(&policy->state_lock, flags);
	cpumask_and(&ops_cpu, &policy->cpu_hp_mask, &policy->cpu_hp_enable_mask);
	spin_unlock_irqrestore(&policy->state_lock, flags);

	/* considering the cpu status could be set to disabled, use present here to avoid some non-initialize cpus */
	cpumask_andnot(&ops_cpu2, cpu_present_mask, &ops_cpu);

	if (__thermal_passive_policy_hotplug(&ops_cpu, true))
		pr_err("thermal remove cpus failed\n");

	if (__thermal_passive_policy_hotplug(&ops_cpu2, false))
		pr_err("thermal add cpus failed\n");
}

static void thermal_passive_policy_pause_update(struct thermal_passive_policy_data *policy)
{
	unsigned long flags;
	cpumask_t ops_cpu = CPU_MASK_NONE, ops_cpu2 = CPU_MASK_NONE;

	spin_lock_irqsave(&policy->state_lock, flags);
	cpumask_and(&ops_cpu, &policy->cpu_pause_mask, &policy->cpu_pause_enable_mask);
	spin_unlock_irqrestore(&policy->state_lock, flags);

	/* considering the cpu status could be set to disabled, use present here to avoid some non-initialize cpus */
	cpumask_andnot(&ops_cpu2, cpu_present_mask, &ops_cpu);

	if (walt_pause_cpus(&ops_cpu, PAUSE_THERMAL))
		pr_err("thermal pause cpus failed\n");

	if (walt_resume_cpus(&ops_cpu2, PAUSE_THERMAL))
		pr_err("thermal pause cpus failed\n");
}

// this notifier is called in the irq context
static int thermal_passive_policy_notify(struct notifier_block *nb, unsigned long action, void *data)
{
	unsigned long flags;
	cpumask_t ops_cpu = CPU_MASK_NONE, hp_cpu = CPU_MASK_NONE, halt_cpu = CPU_MASK_NONE;
	struct thermal_passive_policy_data *policy = container_of(nb, struct thermal_passive_policy_data, nb);

	for (int i = 0; i <= THERMAL_IPC_CMD_IDX_MAX; i++) {
		thermal_passive_policy_get_cpumask_for_cmd_idx(data, i, &ops_cpu);
		switch (i) {
		case THERMAL_IPC_CMD_IDX_CPUB_HOTPLUG:
		case THERMAL_IPC_CMD_IDX_CPUM_HOTPLUG:
			cpumask_or(&hp_cpu, &hp_cpu, &ops_cpu);
			break;
		case THERMAL_IPC_CMD_IDX_CPUB_PAUSE:
		case THERMAL_IPC_CMD_IDX_CPUM_PAUSE:
			cpumask_or(&halt_cpu, &halt_cpu, &ops_cpu);
			break;
		default:
			break;
		}
	}

	spin_lock_irqsave(&policy->state_lock, flags);
	cpumask_copy(&policy->cpu_hp_mask, &hp_cpu);
	cpumask_copy(&policy->cpu_pause_mask, &halt_cpu);
	spin_unlock_irqrestore(&policy->state_lock, flags);

	thermal_passive_policy_hp_update(policy);
	thermal_passive_policy_pause_update(policy);

	return 0;

}

void thermal_passive_policy_hp_enable_mask_update(cpumask_t *cpumask)
{
	unsigned long flags;

	cpumask_and(&passive_policy.cpu_hp_enable_mask, cpumask, cpu_present_mask);

	spin_lock_irqsave(&passive_policy.state_lock, flags);
	cpumask_copy(&passive_policy.cpu_hp_enable_mask, cpumask);
	spin_unlock_irqrestore(&passive_policy.state_lock, flags);

	thermal_passive_policy_hp_update(&passive_policy);
}

void thermal_passive_policy_pause_enable_mask_update(cpumask_t *cpumask)
{
	unsigned long flags;

	cpumask_and(&passive_policy.cpu_pause_enable_mask, cpumask, cpu_present_mask);

	spin_lock_irqsave(&passive_policy.state_lock, flags);
	cpumask_copy(&passive_policy.cpu_pause_enable_mask, cpumask);
	spin_unlock_irqrestore(&passive_policy.state_lock, flags);

	thermal_passive_policy_pause_update(&passive_policy);
}

int thermal_passive_policy_init(struct xr_thermal_data *data)
{
	int ret;
	unsigned int msg[4];
	struct vote_mng *vmng = data->votemng;

	passive_policy.data = data;
	data->policy_data = &passive_policy;
	msg[0] = THERMAL_IPC_START;
	spin_lock_init(&passive_policy.state_lock);

	cpumask_clear(&passive_policy.cpu_hp_mask);
	cpumask_clear(&passive_policy.cpu_pause_mask);
	cpumask_copy(&passive_policy.cpu_hp_enable_mask, cpu_present_mask);
	cpumask_copy(&passive_policy.cpu_pause_enable_mask, cpu_present_mask);


	passive_policy.nb.notifier_call = thermal_passive_policy_notify;
	ret = xr_rproc_recv_register(data->ipc_id, &passive_policy.nb);
	if (ret) {
		pr_err("thermal failed to register rproc recv\n");
		return ret;
	}

	ret = vote_mng_msg_send(vmng, msg, ARRAY_SIZE(msg), VOTE_MNG_MSG_ASYNC);
	if (ret) {
		pr_err("thermal start passive policy fail\n");
		return ret;
	}

	return 0;
}

void thermal_passive_policy_deinit(struct xr_thermal_data *data)
{
	int ret;
	unsigned int msg[4];
	struct vote_mng *vmng = data->votemng;

	msg[0] = THERMAL_IPC_STOP;
	ret = vote_mng_msg_send(vmng, msg, ARRAY_SIZE(msg), VOTE_MNG_MSG_SYNC);
	if (ret)
		pr_err("thermal stop passive policy fail\n");

	ret = xr_rproc_recv_unregister(data->ipc_id, &passive_policy.nb);
	if (ret)
		pr_err("thermal failed to unregister rproc recv\n");
}


/* thermal passive policy sysfs */

#define MAX_IPC_TRIPS 10

struct ipc_trip_kobj {
	int trip_index;
	uint32_t zone_id;
	struct kobject kobj;
	struct xr_thermal_data *data;
};

struct passive_policy_zone {
	uint32_t zone_id;
	int trip_num;
	struct kobject kobj;
	struct ipc_trip_kobj trips[MAX_IPC_TRIPS];
};

struct passive_policy_sysfs {
	struct kobject *policy_kobj;
	struct xr_thermal_data *data;
	struct passive_policy_zone cpub;
	struct passive_policy_zone cpum;
};

static struct passive_policy_sysfs pp_sysfs;

/* common attrs */
static ssize_t hp_enable_mask_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	int ret;
	unsigned long flags;
	struct xr_thermal_data *data = pp_sysfs.data;
	struct thermal_passive_policy_data *policy = data->policy_data;

	spin_lock_irqsave(&policy->state_lock, flags);
	ret = snprintf(buf, HP_ENABLE_MASK_BUF_SIZE, "%*pbl\n", cpumask_pr_args(&policy->cpu_hp_enable_mask));
	spin_unlock_irqrestore(&policy->state_lock, flags);

	return ret;
}

static ssize_t hp_enable_mask_store(struct kobject *kobj, struct kobj_attribute *attr,
		const char *buf, size_t count)
{
	unsigned int val;
	cpumask_t ops_cpu = CPU_MASK_NONE;

	if (kstrtouint(buf, 16, &val) != 0)
		return -EINVAL;

	while (val != 0) {
		int cpu = __builtin_ffs(val) - 1;

		if (cpumask_test_cpu(cpu, cpu_possible_mask))
			cpumask_set_cpu(cpu, &ops_cpu);
		val &= ~(1 << cpu);
	}

	thermal_passive_policy_hp_enable_mask_update(&ops_cpu);
	return count;
}
static struct kobj_attribute dev_attr_hp_enable_mask = __ATTR_RW(hp_enable_mask);


static ssize_t halt_enable_mask_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	int ret;
	unsigned long flags;
	struct xr_thermal_data *data = pp_sysfs.data;
	struct thermal_passive_policy_data *policy = data->policy_data;

	spin_lock_irqsave(&policy->state_lock, flags);
	ret = snprintf(buf, HP_ENABLE_MASK_BUF_SIZE, "%*pbl\n", cpumask_pr_args(&policy->cpu_pause_enable_mask));
	spin_unlock_irqrestore(&policy->state_lock, flags);

	return ret;
}

static ssize_t halt_enable_mask_store(struct kobject *kobj, struct kobj_attribute *attr,
		const char *buf, size_t count)
{
	unsigned int val;
	cpumask_t ops_cpu = CPU_MASK_NONE;

	if (kstrtouint(buf, 16, &val) != 0)
		return -EINVAL;

	while (val != 0) {
		int cpu = __builtin_ffs(val) - 1;

		if (cpumask_test_cpu(cpu, cpu_possible_mask))
			cpumask_set_cpu(cpu, &ops_cpu);
		val &= ~(1 << cpu);
	}

	thermal_passive_policy_pause_enable_mask_update(&ops_cpu);
	return count;
}
static struct kobj_attribute dev_attr_halt_enable_mask = __ATTR_RW(halt_enable_mask);

static struct attribute *passive_policy_common_attrs[] = {
	&dev_attr_hp_enable_mask.attr,
	&dev_attr_halt_enable_mask.attr,
	NULL,
};

static const struct attribute_group passive_policy_common_attr_group = {
	.attrs = passive_policy_common_attrs,
};

/* zone attrs */

#define THERMAL_PASSIVE_ATTR_RW(_name, ops)									\
static ssize_t _name##_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)			\
{														\
		int ret;											\
		unsigned int val;										\
		uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];								\
		struct xr_thermal_data *data = pp_sysfs.data;							\
		struct passive_policy_zone *zone = container_of(kobj, struct passive_policy_zone, kobj);	\
														\
		if (data == NULL || data->votemng == NULL || zone == NULL)					\
			return -EINVAL;										\
		msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_GET_VAR;					\
		msg[THERMAL_VOTEMNG_P1_WORD] = zone->zone_id;							\
		msg[THERMAL_VOTEMNG_P2_WORD] = ops;								\
		ret = vote_mng_msg_send(data->votemng, msg, THERMAL_VOTEMNG_MAX_WORD, VOTE_MNG_MSG_SYNC);	\
		if (ret)											\
			return sprintf(buf, "ERR");								\
		val = msg[THERMAL_VOTEMNG_RET_WORD];								\
		return sprintf(buf, "%d\n", val);								\
}														\
static ssize_t _name##_store(struct kobject *kobj, struct kobj_attribute *attr,					\
		const char *buf, size_t count)									\
{														\
		int ret;											\
		unsigned int val;										\
		uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];								\
		struct xr_thermal_data *data = pp_sysfs.data;							\
		struct passive_policy_zone *zone = container_of(kobj, struct passive_policy_zone, kobj);	\
														\
		if (data == NULL || data->votemng == NULL || zone == NULL)					\
			return -EINVAL;										\
		if (kstrtouint(buf, 10, &val) != 0)								\
			return -EINVAL;										\
														\
		msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_SET_VAR;					\
		msg[THERMAL_VOTEMNG_P1_WORD] = zone->zone_id;							\
		msg[THERMAL_VOTEMNG_P2_WORD] = ops;								\
		msg[THERMAL_VOTEMNG_P3_WORD] = val;								\
		ret = vote_mng_msg_send(data->votemng, msg, THERMAL_VOTEMNG_MAX_WORD, VOTE_MNG_MSG_SYNC);	\
		if (ret)											\
			return ret;										\
		return count;											\
}														\
static struct kobj_attribute _name = __ATTR_RW(_name)								\

THERMAL_PASSIVE_ATTR_RW(aftc_trigger_temp, THERMAL_PROTO_ZONE_AFTC_ACTIVE_TEMP);
THERMAL_PASSIVE_ATTR_RW(aftc_release_temp, THERMAL_PROTO_ZONE_AFTC_RELEASE_TEMP);

static struct attribute *passive_policy_zone_attrs[] = {
	&aftc_trigger_temp.attr,
	&aftc_release_temp.attr,
	NULL,
};


static const struct attribute_group passive_policy_zone_attr_group = {
	.attrs = passive_policy_zone_attrs,
};

static ssize_t zone_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct kobj_attribute *ka = container_of(attr, struct kobj_attribute, attr);

	if (ka->show)
		return ka->show(kobj, ka, buf);
	return -EIO;
}

static ssize_t zone_store(struct kobject *kobj, struct attribute *attr,
			  const char *buf, size_t count)
{
	struct kobj_attribute *ka = container_of(attr, struct kobj_attribute, attr);

	if (ka->store)
		return ka->store(kobj, ka, buf, count);
	return -EIO;
}

static const struct sysfs_ops zone_sysfs_ops = {
	.show = zone_show,
	.store = zone_store,
};

ATTRIBUTE_GROUPS(passive_policy_zone);

static struct kobj_type zone_ktype = {
	.sysfs_ops	= &zone_sysfs_ops,
	.default_groups	= passive_policy_zone_groups,
};

#define IPC_TRIP_PACKED_ID(trip) \
	((trip)->zone_id | ((uint32_t)(trip)->trip_index << 8))

struct ipc_trip_attr {
	struct attribute attr;
	ssize_t (*show)(struct ipc_trip_kobj *trip, char *buf);
	ssize_t (*store)(struct ipc_trip_kobj *trip, const char *buf, size_t count);
};

#define IPC_TRIP_ATTR_RW(_name, ops)									\
static ssize_t _name##_show(struct ipc_trip_kobj *trip, char *buf)					\
{													\
	int ret;											\
	struct xr_thermal_data *data = trip->data;							\
	uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];								\
	uint32_t packed_id = IPC_TRIP_PACKED_ID(trip);							\
													\
	if (!data || !data->votemng)									\
		return sprintf(buf, "NAN");								\
	msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_GET_VAR;					\
	msg[THERMAL_VOTEMNG_P1_WORD] = packed_id;							\
	msg[THERMAL_VOTEMNG_P2_WORD] = ops;								\
	ret = vote_mng_msg_send(data->votemng, msg, THERMAL_VOTEMNG_MAX_WORD, VOTE_MNG_MSG_SYNC);	\
	if (ret)											\
		return sprintf(buf, "ERR");								\
	return sprintf(buf, "%d\n", msg[THERMAL_VOTEMNG_RET_WORD]);					\
}													\
static ssize_t _name##_store(struct ipc_trip_kobj *trip, const char *buf, size_t count)			\
{													\
	int ret;											\
	int val;											\
	struct xr_thermal_data *data = trip->data;							\
	uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];								\
	uint32_t packed_id = IPC_TRIP_PACKED_ID(trip);							\
													\
	if (!data || !data->votemng)									\
		return -EINVAL;										\
	if (kstrtos32(buf, 10, &val) != 0)								\
		return -EINVAL;										\
	msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_SET_VAR;					\
	msg[THERMAL_VOTEMNG_P1_WORD] = packed_id;							\
	msg[THERMAL_VOTEMNG_P2_WORD] = ops;								\
	msg[THERMAL_VOTEMNG_P3_WORD] = (uint32_t)val;							\
	ret = vote_mng_msg_send(data->votemng, msg, THERMAL_VOTEMNG_MAX_WORD, VOTE_MNG_MSG_SYNC);	\
	if (ret)											\
		return ret;										\
	return count;											\
}													\
static struct ipc_trip_attr _name = {									\
	.attr = { .name = __stringify(_name), .mode = 0664 },						\
	.show = _name##_show,										\
	.store = _name##_store,										\
}

IPC_TRIP_ATTR_RW(trigger_temp, THERMAL_PROTO_ZONE_IPC_TRIP_ACTIVE_TEMP);
IPC_TRIP_ATTR_RW(release_temp, THERMAL_PROTO_ZONE_IPC_TRIP_RELEASE_TEMP);
IPC_TRIP_ATTR_RW(release_period, THERMAL_PROTO_ZONE_IPC_TRIP_RELEASE_PERIOD);

static ssize_t ipc_trip_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct ipc_trip_kobj *trip = container_of(kobj, struct ipc_trip_kobj, kobj);
	struct ipc_trip_attr *ipc_attr = container_of(attr, struct ipc_trip_attr, attr);

	if (ipc_attr->show)
		return ipc_attr->show(trip, buf);
	return -EIO;
}

static ssize_t ipc_trip_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct ipc_trip_kobj *trip = container_of(kobj, struct ipc_trip_kobj, kobj);
	struct ipc_trip_attr *ipc_attr = container_of(attr, struct ipc_trip_attr, attr);

	if (ipc_attr->store)
		return ipc_attr->store(trip, buf, count);
	return -EIO;
}

static const struct sysfs_ops ipc_trip_sysfs_ops = {
	.show	= ipc_trip_show,
	.store	= ipc_trip_store,
};

static struct attribute *ipc_trip_attrs[] = {
	&trigger_temp.attr,
	&release_temp.attr,
	&release_period.attr,
	NULL,
};
ATTRIBUTE_GROUPS(ipc_trip);

static struct kobj_type ipc_trip_ktype = {
	.sysfs_ops = &ipc_trip_sysfs_ops,
	.default_groups = ipc_trip_groups,
};

static void ipc_trip_init(struct ipc_trip_kobj *trip, int index, uint32_t zone_id,
			   struct xr_thermal_data *data)
{
	trip->trip_index = index;
	trip->zone_id = zone_id;
	trip->data = data;
}

static int init_zone_ipc_trips(struct passive_policy_zone *zone, uint32_t zone_id,
				struct kobject *parent_kobj, struct xr_thermal_data *data)
{
	uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];
	int num, i, ret;

	msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_GET_VAR;
	msg[THERMAL_VOTEMNG_P1_WORD] = zone_id;
	msg[THERMAL_VOTEMNG_P2_WORD] = THERMAL_PROTO_ZONE_IPC_TRIP_NUM;
	ret = vote_mng_msg_send(data->votemng, msg, THERMAL_VOTEMNG_MAX_WORD, VOTE_MNG_MSG_SYNC);
	if (ret) {
		dev_err(&data->xctrl_dev, "get ipc trip num for zone %u fail %d\n", zone_id, ret);
		num = 0;
	} else {
		num = min_t(int, msg[THERMAL_VOTEMNG_RET_WORD], MAX_IPC_TRIPS);
	}
	zone->trip_num = num;
	for (i = 0; i < num; i++) {
		char name[16];

		ipc_trip_init(&zone->trips[i], i, zone_id, data);
		snprintf(name, sizeof(name), "ipc_trip%d", i);
		if (kobject_init_and_add(&zone->trips[i].kobj, &ipc_trip_ktype, parent_kobj, name))
			dev_err(&data->xctrl_dev, "failed to create ipc_trip%d\n", i);
	}
	return 0;
}

static int create_zone_sysfs(struct passive_policy_zone *zone, uint32_t zone_id,
			      const char *name, struct kobject *parent, struct xr_thermal_data *data)
{
	int ret;

	zone->zone_id = zone_id;
	ret = kobject_init_and_add(&zone->kobj, &zone_ktype, parent, "%s", name);
	if (ret)
		dev_err(&data->xctrl_dev, "failed to create %s kobject\n", name);
	return ret;
}


static int __init xr_thermal_passive_policy_init(void)
{
	int ret;
	struct xr_thermal_data *data = get_xr_thermal_data();

	if (!data)
		return -ENODEV;

	ret = thermal_passive_policy_init(data);
	if (ret) {
		pr_err("xr_thermal init passive policy failed\n");
		return -EINVAL;
	}

	pp_sysfs.data = data;
	pp_sysfs.policy_kobj = kobject_create_and_add("passive_policy", &data->xctrl_dev.kobj);
	if (!pp_sysfs.policy_kobj) {
		dev_err(&data->xctrl_dev, "failed to create passive_policy kobject\n");
		return -ENOMEM;
	}
	ret = sysfs_create_group(pp_sysfs.policy_kobj, &passive_policy_common_attr_group);
	if (ret)
		dev_err(&data->xctrl_dev, "add passive_policy common attrs fail %d\n", ret);

	ret = create_zone_sysfs(&pp_sysfs.cpub, THERMAL_ZONE_ID_CPUB, "cpub", pp_sysfs.policy_kobj, data);
	if (ret)
		return ret;
	ret = create_zone_sysfs(&pp_sysfs.cpum, THERMAL_ZONE_ID_CPUM, "cpum", pp_sysfs.policy_kobj, data);
	if (ret)
		return ret;

	init_zone_ipc_trips(&pp_sysfs.cpub, THERMAL_ZONE_ID_CPUB, &pp_sysfs.cpub.kobj, data);
	init_zone_ipc_trips(&pp_sysfs.cpum, THERMAL_ZONE_ID_CPUM, &pp_sysfs.cpum.kobj, data);

	return 0;
}

static void __exit xr_thermal_passsive_policy_exit(void)
{
	int i;
	struct xr_thermal_data *data = get_xr_thermal_data();

	if (!data)
		return;

	if (pp_sysfs.cpub.kobj.name) {
		for (i = 0; i < pp_sysfs.cpub.trip_num; i++)
			kobject_put(&pp_sysfs.cpub.trips[i].kobj);
		kobject_put(&pp_sysfs.cpub.kobj);
	}
	if (pp_sysfs.cpum.kobj.name) {
		for (i = 0; i < pp_sysfs.cpum.trip_num; i++)
			kobject_put(&pp_sysfs.cpum.trips[i].kobj);
		kobject_put(&pp_sysfs.cpum.kobj);
	}
	if (pp_sysfs.policy_kobj) {
		sysfs_remove_group(pp_sysfs.policy_kobj, &passive_policy_common_attr_group);
		kobject_put(pp_sysfs.policy_kobj);
	}

	thermal_passive_policy_deinit(data);
}

module_init(xr_thermal_passive_policy_init);
module_exit(xr_thermal_passsive_policy_exit);

MODULE_SOFTDEP("pre: xr_ipc xring_thermal cpu_hotplug_vote");
MODULE_AUTHOR("Anyi Deng <denganyi@xiaomi.com>");
MODULE_DESCRIPTION("XRing thermal passive policy");
MODULE_LICENSE("GPL v2");
