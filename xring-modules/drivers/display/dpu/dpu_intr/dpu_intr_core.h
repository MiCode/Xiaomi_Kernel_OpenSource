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

#ifndef _DPU_INTR_CORE_H_
#define _DPU_INTR_CORE_H_

#include <linux/types.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include "dpu_drv.h"
#include "dpu_hw_intr.h"

struct dpu_kms;
struct dpu_intr_pipe;
struct dpu_irq_handler;

/**
 * dpu_hw_intr_info - used for get hw intr info
 * @intr_id: hw intr id
 * @priority: the intr id's priority, lower values indicate higher priority
 */
struct dpu_hw_intr_info {
	int intr_id;
	u32 priority;
};

/**
 * struct dpu_irq_desc - used for logic irq with same intr id
 * @name: the irq's name, eg "eof" means tmg eof irq
 * @intr_id: the hw intr id
 * @priority: the priority for the intr id
 * @refcount: the num of the handlers registered on the intr_id
 * @hw_enabled: whether the hw interrupt mask is enabled
 * @handlers: the same intr id's handlers
 * @node: used for irq list
 */
struct dpu_irq_desc {
	const char *name;
	int intr_id;
	int priority;
	int refcount;
	bool hw_enabled;
	struct list_head handlers;
	struct list_head node;
};


typedef void (*dpu_irq_callback_t)(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler);

/**
 * dpu_irq_handler - manage a cb function and the cb data
 * @cb: the irq's cb function
 * @data: the data used for cb function
 * @node: the list node
 * @intr_id: the hw intr id
 * @intr_type: the pipe this handler belongs to
 * @enabled: soft-enable flag, handler is only invoked when enabled is true
 */
struct dpu_irq_handler {
	dpu_irq_callback_t cb;
	void *data;
	struct list_head node;
	int intr_id;
	enum dpu_intr_type intr_type;
	bool enabled;
};

/*
 * dpu_irq_handle - opaque handle returned to components.
 * Internal structure defined in dpu_intr_core.c.
 * Components should only use the pointer through the API functions.
 */
struct dpu_irq_handle;

/**
 * dpu_intr_pipe - the all interrupt info structure for one pipe
 * @irq: the irq number
 * @is_enabled: the irq is enabled or not
 * @intr_type: the dpu intr type
 * @crtc: the attached crtc pointer for interrupt pipe
 * @irq_lock: the spinlock for irq internal resource protection
 * @irq_list: the list head for all registered interrupt
 */
struct dpu_intr_pipe {
	int irq;
	bool is_enabled;
	enum dpu_intr_type intr_type;
	struct drm_crtc *crtc;

	spinlock_t irq_lock;
	struct list_head irq_list;
};

/**
 * dpu_intr_status - the dpu intr status structure
 * @total_irqs: dpu total irqs num
 * @irq_enable: each dpu irq enable status
 * @irq_counts: each dpu irq trigged times
 * @curr_timestamp: recode current irq happend timestamp
 * @last_timestamp: recode last irq happend timestamp
 */
struct dpu_intr_status {
	u32 total_irqs;
	bool *irq_enable;

	atomic_t *irq_counts;
	ktime_t *curr_timestamp;
	ktime_t *last_timestamp;
};

/**
 * dpu_intr_context - the dpu interrupt context structure
 * @drm_dev: the drm device pointer
 * @intr_status: the dpu interrupt status
 * @hw_intr: the interrupt hardware handle
 * @intr_pipe: the interrupt pipe instances
 */
struct dpu_intr_context {
	struct drm_device *drm_dev;

	struct dpu_intr_status intr_status;
	struct dpu_hw_intr *hw_intr;
	struct dpu_intr_pipe intr_pipe[DPU_INTR_TYPE_MAX];
	struct list_head handle_list;
};

/**
 * dpu_interrupt_register - register an interrupt handler on all pipes
 * @ctx: the interrupt context pointer
 * @irq_name: the interrupt name (e.g., "vsync", "eof")
 * @cb: the callback for interrupt
 * @data: the data for cb (can be NULL)
 *
 * Registers the handler on all pipes internally. Pipes that do not support
 * the given irq_name are silently skipped. The returned handle is used for
 * subsequent enable/disable operations.
 *
 * Return: handle pointer on success, NULL on failure
 */
struct dpu_irq_handle *dpu_interrupt_register(struct dpu_intr_context *ctx,
		const char *irq_name,
		dpu_irq_callback_t cb,
		void *data);

/**
 * dpu_interrupt_enable - enable the handler on a specific pipe
 * @handle: the handle returned from dpu_interrupt_register
 * @intr_type: the pipe to enable on
 *
 * If the handle was previously enabled on a different pipe, the old pipe's
 * handler is automatically disabled. The active handler is recorded internally
 * so that dpu_interrupt_disable does not need intr_type.
 *
 * Return: 0 on success, -EINVAL if the pipe does not support this interrupt
 */
int dpu_interrupt_enable(struct dpu_irq_handle *handle,
		enum dpu_intr_type intr_type);

/**
 * dpu_interrupt_disable - disable the currently active handler
 * @handle: the handle returned from dpu_interrupt_register
 *
 * Uses the internally recorded active handler. No dependency on crtc or
 * hw_mixer. Safe to call from any context.
 */
void dpu_interrupt_disable(struct dpu_irq_handle *handle);

/**
 * dpu_irq_handle_match - check if a handler belongs to a given handle
 * @handle: the handle returned from dpu_interrupt_register
 * @handler: the handler passed to the callback
 *
 * Use this in shared callbacks to identify which registered IRQ triggered
 * the current invocation. For example, when wb0_done and wb1_done share
 * the same callback, use dpu_irq_handle_match(virt_pipe->wb0_done_irq,
 * handler) to distinguish them.
 *
 * Return: true if handler is the currently active handler for this handle
 */
bool dpu_irq_handle_match(struct dpu_irq_handle *handle,
		struct dpu_irq_handler *handler);

/**
 * dpu_interrupt_irq_enable - enable/disable the Linux IRQ line for a pipe
 * @ctx: the interrupt context pointer
 * @crtc: the crtc pointer (used to set intr_pipe->crtc on enable, can be NULL on disable)
 * @enable: true for enabling, false for disabling
 *
 * Return: zero on success, -errno on failure
 */
int dpu_interrupt_irq_enable(struct dpu_intr_context *ctx,
		struct drm_crtc *crtc,
		bool enable);

/**
 * dpu_interrupt_irq_enable_except - disable IRQs except exception interrupts
 * @ctx: the interrupt context pointer
 * @crtc: the crtc pointer
 * @enable: true to restore all, false to disable non-exception IRQs only
 *
 * Unlike dpu_interrupt_irq_enable, keeps Linux IRQ line and exception HW masks
 * active during idle so error interrupts (underflow, overflow) still report.
 *
 * Return: zero on success, -errno on failure
 */
int dpu_interrupt_irq_enable_except(struct dpu_intr_context *ctx,
		struct drm_crtc *crtc, bool enable);

/**
 * dpu_interrupt_context_init - initialize the interrupt context
 * @ctx: the interrupt context pointer
 * @drm_dev: the drm device pointer
 *
 * Return: zero on success, -errno on failure
 */
int dpu_interrupt_context_init(struct dpu_intr_context **ctx,
		struct drm_device *drm_dev);

/**
 * dpu_interrupt_context_deinit - deinitialize the interrupt context
 * @ctx: the interrupt context pointer
 */
void dpu_interrupt_context_deinit(struct dpu_intr_context *ctx);

/**
 * dpu_intr_type_get - get the intr type of crtc
 * @crtc: drm crtc pointer
 * @type_out: intr type result output pointer
 *
 * Return: zero on success, -errno on failure
 */
int dpu_intr_type_get(struct drm_crtc *crtc, u32 *type_out);

/**
 * get_intr_name - get intr name
 * @intr_type: the intr type
 * @id: the intr id
 *
 * Return: the intr's name
 */
const char *get_intr_name(enum dpu_intr_type intr_type, int id);

/**
 * dpu_get_hw_intr_info - platform function, used to get dpu hw int info with a given irq name
 * @irq_name: irq name
 * @intr_type: the intr type
 * @hw_intr_info: get irq's hw info
 *
 * Return: zero on success, -errno on failure
 */
int dpu_get_hw_intr_info(const char *irq_name, enum dpu_intr_type intr_type,
		struct dpu_hw_intr_info *hw_intr_info);

/**
 * dpu_interrupt_status_dump - dump dpu interrupt's of the give intr_type
 * @intr_ctx: the dpu intr ctx
 * @intr_type: the dpu intr type
 */
void dpu_interrupt_status_dump(struct dpu_intr_context *intr_ctx,
		enum dpu_intr_type intr_type);

static inline void dpu_irq_debugfs_register(struct dpu_intr_context *ctx,
		struct dentry *debug_root)
{

}

#endif /* _DPU_INTR_CORE_H_ */
