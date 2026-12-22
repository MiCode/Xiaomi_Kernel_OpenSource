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

#ifndef _DSI_MIPI_FREQ_H_
#define _DSI_MIPI_FREQ_H_


#define WAIT_MIPI_DYN_FREQ_TIMEOUT_MS 1000

struct dsi_mipi_dyn_freq;
struct dpu_kms_module_param;
struct dsi_connector;
/**
 * dsi_mipi_dyn_freq_state - MIPI dynamic frequency state
 * @DSI_MIPI_DYN_FREQ_POWEROFF: panel power off
 * @DSI_MIPI_DYN_FREQ_POWERON: panel power on
 * @DSI_MIPI_DYN_FREQ_WAIT: wait for dyn freq request
 * @DSI_MIPI_DYN_FREQ_ACCEPTED: begin to prepare
 * @DSI_MIPI_DYN_FREQ_PREPARE: prepare done
 * @DSI_MIPI_DYN_FREQ_TRIG: be triggered
 * @DSI_MIPI_DYN_FREQ_DOING: begin to run
 */
enum dsi_mipi_dyn_freq_state {
	DSI_MIPI_DYN_FREQ_POWEROFF = 0,
	DSI_MIPI_DYN_FREQ_POWERON,
	DSI_MIPI_DYN_FREQ_WAIT,
	DSI_MIPI_DYN_FREQ_ACCEPTED,
	DSI_MIPI_DYN_FREQ_PREPARE,
	DSI_MIPI_DYN_FREQ_TRIG,
	DSI_MIPI_DYN_FREQ_DOING,
};

/**
 * enum dsi_mipi_dyn_freq_tmg_state - MIPI dynamic frequency TMG state
 * @DSI_MIPI_DYN_FREQ_TMG_SUSPEND_NONE: not in TMG suspend state
 * @DSI_MIPI_DYN_FREQ_TMG_SUSPEND_ENTER: enter TMG suspend state
 * @DSI_MIPI_DYN_FREQ_TMG_SUSPEND_EXIT: exit TMG suspend state
 */
enum dsi_mipi_dyn_freq_tmg_state {
	DSI_MIPI_DYN_FREQ_TMG_SUSPEND_NONE = 0,
	DSI_MIPI_DYN_FREQ_TMG_SUSPEND_ENTER,
	DSI_MIPI_DYN_FREQ_TMG_SUSPEND_EXIT,
};

struct dsi_mipi_freq_ops {
	int (*update)(struct dsi_mipi_dyn_freq *mipi_dyn_freq);
	int (*prepare)(struct dsi_mipi_dyn_freq *mipi_dyn_freq);
	int (*wait)(struct dsi_mipi_dyn_freq *mipi_dyn_freq, enum dsi_mipi_dyn_freq_tmg_state tmg_state);
	void (*init)(struct dsi_mipi_dyn_freq *mipi_dyn_freq);
};

/**
 * struct dsi_mipi_dyn_freq - Dynamic MIPI frequency control structure
 * @display: Pointer to DSI display structure
 * @cfg: MIPI frequency configuration
 * @enable: Flag to enable/disable dynamic frequency
 * @request_freq_id: Requested frequency ID
 * @dyn_freq_lock: Mutex for frequency operations
 * @commit_lock: Mutex for commit operations
 * @dyn_freq_state: Atomic state of frequency change
 * @commit_state: Atomic state of commit
 * @force_refresh_flag: Flag to force refresh
 * @dyn_freq_waitqueue: Wait queue for frequency changes
 * @dyn_freq_work: Work struct for frequency operations
 * @dyn_freq_workqueue: Workqueue for frequency operations
 */
struct dsi_mipi_dyn_freq {
	struct dsi_display *display;
	bool enable;

	u8 request_freq_id;
	u8 current_freq_id;
	u8 ipi_pll_type;
	int pipe_id;

	atomic_t dyn_freq_state;
	atomic_t tmg_state;

	wait_queue_head_t dyn_freq_waitqueue;
	struct dsi_cmd_lock_handle *lock;
	struct work_struct dyn_freq_work;
	struct workqueue_struct *dyn_freq_workqueue;
	struct dsi_mipi_freq_ops ops;
};

#if defined(CONFIG_XRING_DPU_DSI_MIPI_FREQ)

/**
 * @brief MIPI frequency event handler
 *
 * @display Pointer to DSI display structure
 */
void dsi_mipi_freq_handler(struct dsi_display *display);

/**
 * @brief Set the MIPI dynamic frequency state
 *
 * @param mipi_dyn_freq Pointer to MIPI dynamic frequency structure
 * @param state Target state to set
 * @return int 0 on success, negative error code on failure
 */
int dsi_mipi_freq_state_set(struct dsi_mipi_dyn_freq *mipi_dyn_freq,
		enum dsi_mipi_dyn_freq_state state);

/**
 * @brief Triggers MIPI frequency work for the display
 *
 * @param display Pointer to the dsi_display structure
 */
inline void dsi_mipi_freq_work_trigger(struct dsi_display *display);

/**
 * @brief Request dynamic MIPI frequency change
 *
 * @param mipi_dyn_freq Pointer to MIPI dynamic frequency structure
 * @param freq_id Target frequency ID to switch to
 * @return int 0 on success, negative error code on failure
 */
int dsi_mipi_freq_prepare(struct dsi_mipi_dyn_freq *mipi_dyn_freq);

/**
 * @brief Waits for MIPI frequency to stabilize
 * @param param Pointer to DPU KMS module parameters
 * @note This function blocks until the MIPI frequency meets expected values
 */
int dsi_mipi_freq_wait(struct dsi_mipi_dyn_freq *mipi_dyn_freq,
		enum dsi_mipi_dyn_freq_tmg_state tmg_state);

/*
 * dsi_mipi_freq_task_wakeup - wake sw commit waiting event
 * @param param Pointer to DPU KMS module parameters
 */
void dsi_mipi_freq_task_wakeup(struct dpu_kms_module_param *param);

/**
 * Creates debugfs entries for MIPI frequency
 *
 * @param display Pointer to the DSI display structure
 * @param root    Parent debugfs directory entry
 * @return        0 on success, negative error code on failure
 */
int dsi_mipi_freq_debugfs_create(struct dsi_display *display, struct dentry *root);

/**
 * @brief Initialize MIPI frequency contex for DSI display
 *
 * @param display Pointer to the DSI display structure
 * @return int 0 on success, error code on failure
 */
int dsi_mipi_freq_init(struct dsi_display *display);

/**
 * @brief Deinitialize MIPI frequency contex for DSI display
 *
 * @param display Pointer to the DSI display structure
 */
void dsi_mipi_freq_deinit(struct dsi_display *display);


#else /* no defined(CONFIG_XRING_DPU_DSI_MIPI_FREQ) */


static inline int dsi_mipi_freq_state_set(struct dsi_mipi_dyn_freq *mipi_dyn_freq, enum dsi_mipi_dyn_freq_state state)
{
	return 0;
}

static inline void dsi_mipi_freq_work_trigger(struct dsi_display *display)
{
}

static inline int dsi_mipi_freq_prepare(struct dsi_mipi_dyn_freq *mipi_dyn_freq)
{
	return 0;
}

static inline int dsi_mipi_freq_wait(struct dsi_mipi_dyn_freq *mipi_dyn_freq,
		enum dsi_mipi_dyn_freq_tmg_state tmg_state)
{
	return 0;
}

static inline void dsi_mipi_freq_task_wakeup(struct dpu_kms_module_param *param)
{
}

static inline int dsi_mipi_freq_debugfs_create(struct dsi_display *display, struct dentry *root)
{
	return 0;
}

static inline int dsi_mipi_freq_init(struct dsi_display *display)
{
	return 0;
}

static inline void dsi_mipi_freq_deinit(struct dsi_display *display)
{
}

#endif /* defined(CONFIG_XRING_DPU_DSI_MIPI_FREQ) */

#endif /* _DSI_MIPI_FREQ_H_ */
