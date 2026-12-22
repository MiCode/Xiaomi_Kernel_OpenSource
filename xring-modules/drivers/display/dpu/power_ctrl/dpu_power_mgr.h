/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef _DPU_POWER_MGR_H_
#define _DPU_POWER_MGR_H_

#include <linux/regulator/consumer.h>
#include <drm/drm_device.h>

#include "dpu_hw_common.h"
#include "dpu_kms.h"
#include "dpu_cap.h"
#include "dpu_hw_power_ops.h"

struct dpu_power_client;
struct dpu_core_perf;
struct dpu_power_ctrl;

/* define dpu power status */
enum dpu_power_status {
	DPU_POWER_OFF,
	DPU_POWER_ON,
};

/**
 * dpu_power_ctrl_info - used do dpu power get
 * @part_mask: the dpu partition mask to do power get
 * @scene_ctrl_id: the scene ctrl id used for cmdlist to do dpu hw init configure
 */
struct dpu_power_ctrl_info {
	u32 part_mask;
	int scene_ctrl_id;
};

/**
 * dpu_power_client_info - used for create a new client
 * scene_ctrl_id: the client's scene ctrl id
 */
struct dpu_power_client_info {
	int scene_ctrl_id;
};

/**
 * dpu_power_client_ops - the dpu power client's ops
 * @enable: used to do power enable
 * @disable: used to do power disable
 * @is_powered_on: used to check the client is powered on or not
 */
struct dpu_power_client_ops {
	void (*enable)(struct dpu_power_client *client, u32 part_mask);
	void (*disable)(struct dpu_power_client *client, u32 part_mask);
	bool (*is_powered_on)(struct dpu_power_client *client);
};

/**
 * dpu_power_client - the dpu power client structure
 * @list: used for power mgr manage all clients
 * @power_mask: the client current powered on partition mask
 * @scene_ctrl_id: the client's scene ctrl id
 * @power_status: the client's current power status
 * @ops: the client's ops to do power opeartion
 */
struct dpu_power_client {
	struct list_head list;

	u32 power_mask;
	int scene_ctrl_id;

	enum dpu_power_status power_status;

	struct dpu_power_client_ops *ops;
};

/**
 * dpu_power_client_alloc - alloc a new client struct
 * @info: the dpu client's info to do init
 *
 * Returns: the new client instance pointer
 */
struct dpu_power_client *dpu_power_client_alloc(
		struct dpu_power_client_info *info);

/**
 * dpu_power_client_free - free a dpu client instance
 * @client: the client need to be freed
 */
void dpu_power_client_free(struct dpu_power_client *client);

/**
 * dpu_power_off_cb_node - Power off callback node structure
 * @list: list head used to link this node into the power off callback list
 * @cb: callback function pointer
 * @data: private data pointer to be passed to the callback function
 */
struct dpu_power_off_cb_node {
	struct list_head list;
	void (*cb)(u32 part_id, void *data);
	void *data;
};

/**
 * dpu_power_mgr - dpu power manager structure
 * @drm_dev: pointer of drm device
 * @dpu_kms: pointer for dpu kms ctx
 * @dpu_partitions: all the dpu's partitions
 * @media1: media1's regulator
 * @power_count: count for each dpu partition
 * @depend_mask: the dependencies between DPU partitions
 * @clk_mgr: pointer of dpu clk mgr
 * @suspend_block: whether dpu driver is in suspend state
 * @clients: the list of dpu clients
 * @client_lock: the spinlock to protect clients list
 * @lock: protect power_count
 * @power_task: dpu power task pointer
 * @power_worker: dpu power worker
 * @cb_lock: protect power_off_cb_list
 * @power_off_cb_list: array of callback lists for each DPU partition
 * @power_lock: protect power_in_progress
 * @power_in_progress: reference count of in-progress power operations
 * @platform_ops: the dpu power platform's ops
 */
struct dpu_power_mgr {
	struct drm_device *drm_dev;
	struct dpu_kms *dpu_kms;

	struct regulator *dpu_partitions[DPU_PARTITION_MAX_NUM];
	struct regulator *media1;

	u32 power_count[DPU_PARTITION_MAX_NUM];
	u32 depend_mask[DPU_PARTITION_MAX_NUM];

	bool suspend_block;

	struct list_head clients;
	spinlock_t client_lock;

	struct mutex lock;

	struct task_struct *power_task;
	struct kthread_worker power_worker;

	struct mutex cb_lock;
	struct list_head power_off_cb_list[DPU_PARTITION_MAX_NUM];

	spinlock_t power_lock;
	int power_in_progress;

	struct dpu_power_platform_ops *platform_ops;
};

/**
 * dpu_power_platform_ops - the dpu power platform's ops
 *@prepare_for_aod: platform-specific aod prepare, called before prepare.
 *                  Used to extend cfg_done timeout for DOZE transitions
 *                  with misync enabled.
 *@prepare: used to do power prepare
 *@finish: used to do power finish
 *@get: used to do power up
 *@put: used to do power down
 *@exception_recovery: used to do power exception recovery
 *@power_state_get: get power state from map
 */
struct dpu_power_platform_ops {
	void (*prepare_for_aod)(struct dpu_kms_module_param *param);
	void (*prepare)(struct dpu_kms_module_param *param);
	void (*finish)(struct dpu_kms_module_param *param);
	void (*get)(struct dpu_power_mgr *mgr,
		struct dpu_power_ctrl_info *ctrl_info, u32 part_id);
	void (*put)(struct dpu_power_mgr *mgr, u32 part_id);
	void (*exception_recovery)(struct dpu_power_ctrl *power_ctrl);
	struct dpu_power_state* (*power_state_get)(uint32_t current_power, uint32_t new_power);
};

/**
 * dpu_power_platform_ops_init - init dpu power platform ops
 * @mgr: the dpu power mgr pointer
 *
 * Returns: 0 on success, otherwise error code
 */
int dpu_power_platform_ops_init(struct dpu_power_mgr *mgr);

/**
 * dpu_power_platform_ops_deinit - deinit dpu power platform ops
 * @mgr: the dpu power mgr pointer
 */
void dpu_power_platform_ops_deinit(struct dpu_power_mgr *mgr);

/**
 * dpu_power_get_helper - helper function for power get
 * @part_mask: partition mask to power on
 */
void dpu_power_get_helper(u32 part_mask);

/**
 * dpu_power_put_helper - helper function for power put
 * @part_mask: partition mask to power off
 */
void dpu_power_put_helper(u32 part_mask);

/**
 * is_dpu_powered_on - whether the partition is powered on
 * Return: true on powered on, false on powered off
 */
bool is_dpu_powered_on(void);

/**
 * dpu_power_is_in_suspending - whether dpu is in suspending
 *
 * Return: true for dpu is in suspending , false for not
 */
bool dpu_power_is_in_suspending(void);

/**
 * dpu_power_register_power_off_cb - register callback for power off
 * @part_id: the partition id
 * @data: the pointer for callback
 * @cb: the callback pointer
 *
 * Return: 0 for register success, others for failure
 */
int dpu_power_register_power_off_cb(u32 part_id, void *data,
	void (*cb)(u32 part_id, void *data));

/**
 * dpu_power_unregister_power_off_cb - unregister callback
 * @part_id: the partition id
 * @cb: the callback pointer, which is registered before
 */
void dpu_power_unregister_power_off_cb(u32 part_id, void (*cb)(u32 part_id, void *data));

/**
 * dpu_power_resume - dpu power resume
 */
int dpu_power_resume(void);

/**
 * dpu_power_suspend - dpu power suspend
 */
int dpu_power_suspend(void);

/**
 * dpu_power_in_progress_trylock - check if power is in progress
 * @flags: pointer to save irq flags
 *
 * Return: true if power is NOT in progress (lock acquired),
 *         false if power IS in progress (caller should skip hw access)
 */
bool dpu_power_in_progress_trylock(unsigned long *flags);

/**
 * dpu_power_in_progress_unlock - release the power in progress lock
 * @flags: irq flags saved by dpu_power_in_progress_trylock
 */
void dpu_power_in_progress_unlock(unsigned long flags);

/**
 * dpu_power_mgr_init - init dpu power mgr
 * @drm_dev: pointer of drm_device
 * @mgr: pointer of power mgr
 *
 * Return: zero on success, -ERRNO on failure
 */
int dpu_power_mgr_init(struct dpu_power_mgr **mgr,
		struct drm_device *drm_dev);

/**
 * dpu_power_mgr_deinit - deinit dpu power mgr
 * @power_mgr: pointer of power mgr
 */
void dpu_power_mgr_deinit(struct dpu_power_mgr *power_mgr);

#endif /* _DPU_POWER_MGR_H_ */
