/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef __BCL_INTERNAL_H__
#define __BCL_INTERNAL_H__

#include <linux/types.h>
#include <linux/list.h>
#include <linux/device.h>
#include <linux/pm_qos.h>
#include <linux/workqueue.h>
#include <linux/notifier.h>
#include <soc/xring/pmodel_common.h>

#define BCL_CPU_MAX_CORES	10
#define BCL_GPU_MAX_CORES	16
#define BCL_MAX_CORES		16

#define BCL_POWER_SIM_DISABLED	0
#define BCL_POWER_SIM_ENABLED	1

#define BCL_MAGIC_FAULT_VAL	0xFF

struct bcl_temp_soc_table {
	int *temp_c;
	unsigned int *soc_pct;
	unsigned int *capacity_flat;
	int num_temps;
	int num_socs;
};

struct bcl_vbd_soc_table {
	int *temp_c;
	unsigned int *vbd_enter_t;
	unsigned int *vbd_exit_t;
	int num_temps;
	int num_vbd;
};

struct bcl_cycle_ratio_map {
	unsigned int cycle_threshold;
	unsigned int ratio;
};

/**
 * cpu_action
 *
 * @CPU_ACTION_UNLIMITED:	Unrestricted: Online and unlimited frequency.
 * @CPU_ACTION_FREQ_LIMIT:	Frequency limiting: The second parameter is the frequency (Hz).
 * @CPU_ACTION_HOTPLUG:		Core removal: Offline mode, while simultaneously canceling frequency limiting.
 */
enum cpu_action {
	CPU_ACTION_UNLIMITED	= 0,
	CPU_ACTION_FREQ_LIMIT	= 1,
	CPU_ACTION_HOTPLUG	= 2,
};

/**
 * struct bcl_policy -  Single policy
 *
 * @power_limit:	Power supply capacity limit (mW), matching when current power ≤ this value.
 * @hysteresis:		Hysteresis window size (mW), default 0 indicates no hysteresis.
 * @cpu_ops:		The value can be obtained from the cpu_action enumeration.
 * @cpu_freq_limits:	This is only valid when the operation is frequency limiting; otherwise, it is 0.
 * @gpu_freq_limit:	Frequency limiting value (Hz), 0 indicates no frequency limiting.
 * @gpu_core_reserved:	The number of cores to retain is 0, indicating that all cores are online, determined by the driver.
 * @npu_freq_limit:	Frequency limiting value (Hz), 0 indicates no frequency limiting.
 */
struct bcl_policy {
	struct list_head	node;
	unsigned int		power_limit;
	unsigned int		hysteresis;

	unsigned int		*cpu_ops;
	unsigned int		*cpu_freq_limits;

	unsigned int		gpu_freq_limit;
	unsigned int		gpu_core_reserved;

	unsigned int		npu_freq_limit;
};

/**
 * struct bcl_drv -  bcl core struct
 *
 * @policies:		The policy list is sorted in ascending order by power_limit.
 * @current_policy:	The current policy in effect.
 * @lock:		Protect policy switching and status.
 * @power_now:		Current power supply capacity (mW).
 * @power_last:		Last power supply capacity (mW).
 * @power_sim_val:	Simulated power supply capacity (mW), 0 indicates using the real value.
 * @power_sim_enabled:	Whether to enable simulation.
 * @poll_interval:	Interval for periodic polling, in jiffies, fixed at 1s.
 * @cpu_qos_req:	CPU QoS request (frequency limiting) - one per CPU core.
 * @gpu_top_qos_req:	GPU Top QoS request (frequency limiting).
 * @gpu_core_qos_req:	GPU Core QoS request (frequency limiting).
 * @npu_qos_req:	NPU QoS request (frequency limiting).
 * @cpu_vote_online:	Tracking CPU hotplug voting status (true=vote online, false=vote offline).
 * @gpu_cores_online:	Number of GPU cores online (managed by this driver).
 * @nr_cpu_cores:	Actual number of CPU cores.
 * @nr_gpu_cores:	Actual number of GPU cores.
 */
struct bcl_drv {
	struct device		*dev;
	struct device		*class_dev;
	struct device		*peripheral_dev;
	struct list_head	policies;
	struct bcl_policy	*current_policy;
	spinlock_t		lock;

	unsigned int		power_now;
	unsigned int		power_last;
	unsigned int		power_sim_val;
	unsigned int		power_sim_enabled;

	struct delayed_work	work;
	unsigned int		poll_interval;

	struct freq_qos_request *cpu_qos_req;
	struct dev_pm_qos_request gpu_top_qos_req;
	struct dev_pm_qos_request gpu_core_qos_req;
	struct dev_pm_qos_request npu_qos_req;

	bool			*cpu_vote_online;
	unsigned int		gpu_cores_online;

	struct notifier_block	pm_notifier;

	unsigned int		nr_cpu_cores;
	unsigned int		nr_gpu_cores;

	struct bcl_temp_soc_table	temp_soc_table;
	struct bcl_vbd_soc_table	vbd_soc_table;
	struct bcl_cycle_ratio_map	*cycle_ratio_maps;
	int			num_cycle_ratios;

	int			battery_temp;
	int			battery_soc;
	int			battery_cycles;
	int			battery_volt;
	int			battery_sim_temp;
	int			battery_sim_soc;
	int			battery_sim_cycles;
	unsigned int		soc_sim_enabled;
	unsigned int		temp_sim_enabled;
	unsigned int		cycles_sim_enabled;

	/* Additional power budgeting inputs (from sysfs) */
	int			audio_power;
	int			display_power;
	int			camera_power;

	/* soc_pcd related fields */
	unsigned int		*soc_pcd_capacities;
	unsigned int		*soc_pcd_thresholds;
	int			soc_pcd_num_pairs;
	unsigned int		current_soc_pcd_th;
};

int bcl_get_battery_power(struct bcl_drv *bcl, unsigned int *power);
int bcl_set_sim_power(struct bcl_drv *bcl, unsigned int power, bool enable);
int bcl_set_sim_soc(struct bcl_drv *bcl, unsigned int soc, bool enable);
int bcl_set_sim_temp(struct bcl_drv *bcl, int temp, bool enable);
int bcl_set_sim_cycles(struct bcl_drv *bcl, unsigned int cycles, bool enable);
int bcl_dfx_read(void);

int bcl_parse_dt(struct bcl_drv *bcl, struct device_node *np);

int bcl_apply_policy(struct bcl_drv *bcl, struct bcl_policy *policy);
void bcl_work_func(struct work_struct *work);
int bcl_start(void);

int bcl_qos_init(struct bcl_drv *bcl);
void bcl_qos_exit(struct bcl_drv *bcl);

int bcl_sysfs_init(struct bcl_drv *bcl);
void bcl_sysfs_exit(struct bcl_drv *bcl);

/* Additional sysfs mounted on class device */
int bcl_sysfs_init_class(struct bcl_drv *bcl);
void bcl_sysfs_exit_class(struct bcl_drv *bcl);

int bcl_format_status(char *buf, int size, struct bcl_drv *bcl);
int bcl_format_policies(char *buf, int size, struct bcl_drv *bcl);

#endif /* __BCL_INTERNAL_H__ */
