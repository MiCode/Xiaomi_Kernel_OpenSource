// SPDX-License-Identifier: GPL-2.0-only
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

#include <linux/list.h>
#include <linux/of_irq.h>
#include <linux/device.h>
#include <drm/drm_device.h>
#include <drm/drm_print.h>
#include "dpu_kms.h"
#include "dpu_intr_core.h"
#include "dpu_log.h"
#include "dpu_core_perf.h"
#include "dpu_exception.h"
extern const char *g_irq_type_names[DPU_INTR_TYPE_MAX];

/* Exception interrupts kept active during idle, extend this array as needed */
static const enum dpu_intr_id dpu_exception_intr_ids[] = {
	INTR_ONLINE0_FRM_TIMING_UNDERFLOW,
};

void dpu_interrupt_status_dump(struct dpu_intr_context *intr_ctx,
		enum dpu_intr_type intr_type)
{
	struct dpu_intr_status *intr_status;
	struct dpu_intr_pipe *intr_pipe;
	struct dpu_irq_desc *pos;
	unsigned long flags;
	bool *irq_enabled;
	ktime_t delta;
	int i;

	if (intr_type >= DPU_INTR_TYPE_MAX || !intr_ctx) {
		DPU_ERROR("invalid params %d, %pK\n", intr_type, intr_ctx);
		return;
	}

	intr_status = &intr_ctx->intr_status;
	intr_pipe = &intr_ctx->intr_pipe[intr_type];
	irq_enabled = kcalloc(intr_status->total_irqs,
			sizeof(bool), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(irq_enabled)) {
		DPU_ERROR("alloc memory failed\n");
		return;
	}

	spin_lock_irqsave(&intr_pipe->irq_lock, flags);
	list_for_each_entry(pos, &intr_pipe->irq_list, node) {
		irq_enabled[pos->intr_id] = true;
	}
	spin_unlock_irqrestore(&intr_pipe->irq_lock, flags);

	for (i = 0; i < intr_status->total_irqs; i++) {
		long long curr_us;
		long long last_us;
		int count;

		if (!irq_enabled[i])
			continue;

		count = atomic_read(&intr_status->irq_counts[i]);
		curr_us = ktime_to_us(intr_status->curr_timestamp[i]);
		last_us = ktime_to_us(intr_status->last_timestamp[i]);
		if (count == 0 && curr_us == 0 && last_us == 0)
			continue;

		delta = ktime_sub(intr_status->curr_timestamp[i], intr_status->last_timestamp[i]);
		DPU_INFO("id %3d name %-30s count %8d, curr_time %12lld last_time %12lld delta %12lld(us) %6lld(ms)\n",
				i,
				get_intr_name(intr_type, i),
				count,
				curr_us,
				last_us,
				ktime_to_us(delta),
				ktime_to_ms(delta));
	}

	kfree(irq_enabled);
	irq_enabled = NULL;
}

static inline int __dpu_interrupt_get_type(struct dpu_intr_context *ctx,
		int irq)
{
	int i;

	for (i = DPU_INTR_ONLINE0; i < DPU_INTR_TYPE_MAX; i++)
		if (irq == ctx->intr_pipe[i].irq)
			return i;

	return -EINVAL;
}

static void dpu_interrupt_irq_status_update(struct dpu_intr_context *ctx, int intr_id)
{
	atomic_inc(&ctx->intr_status.irq_counts[intr_id]);

	ctx->intr_status.last_timestamp[intr_id] = ctx->intr_status.curr_timestamp[intr_id];
	ctx->intr_status.curr_timestamp[intr_id] = ktime_get();
}

static irqreturn_t dpu_interrupt_irq_handler(int irq, void *data)
{
	struct dpu_intr_context *ctx = data;
	struct dpu_intr_pipe *intr_pipe;
	struct dpu_hw_intr *hw_intr;
	struct list_head *irq_list;
	struct dpu_irq_desc *desc;
	struct dpu_irq_handler *handler;
	struct drm_crtc *crtc;
	unsigned long flags;
	bool is_triggered;
	int intr_type;
	int intr_id;

	intr_type = __dpu_interrupt_get_type(ctx, irq);
	if (intr_type < 0) {
		DRM_ERROR_RATELIMITED("incorrect irq number %d\n", irq);
		return IRQ_HANDLED;
	}

	intr_pipe = &ctx->intr_pipe[intr_type];
	irq_list = &intr_pipe->irq_list;
	hw_intr = ctx->hw_intr;

	crtc = intr_pipe->crtc;
	if (!crtc)
		return IRQ_HANDLED;

	dpu_core_perf_clk_active();

	spin_lock_irqsave(&intr_pipe->irq_lock, flags);

	if (!intr_pipe->is_enabled) {
		spin_unlock_irqrestore(&intr_pipe->irq_lock, flags);
		DRM_ERROR_RATELIMITED("interrupt is not enabled %d\n", irq);
		return IRQ_HANDLED;
	}

	hw_intr->ops.status_get_all(&hw_intr->hw, intr_type,
			hw_intr->intr_reg_val, hw_intr->intr_reg_num);

	is_triggered = false;
	list_for_each_entry(desc, &intr_pipe->irq_list, node) {
		intr_id = desc->intr_id;
		is_triggered = hw_intr->ops.status_get_from_cache(&hw_intr->hw, intr_id,
				hw_intr->intr_reg_val, hw_intr->intr_reg_num);
		if (is_triggered) {
			dpu_interrupt_irq_status_update(ctx, intr_id);
			list_for_each_entry(handler, &desc->handlers, node) {
				if (handler->cb && READ_ONCE(handler->enabled))
					handler->cb(intr_pipe, handler);
			}
		}
	}

	spin_unlock_irqrestore(&intr_pipe->irq_lock, flags);

	dpu_core_perf_clk_deactive();

	return IRQ_HANDLED;
}

static void dpu_enable_hw_intr(struct dpu_intr_context *intr_ctx,
		u32 intr_id,
		bool enable)
{
	if (enable) {
		intr_ctx->hw_intr->ops.status_clear(&intr_ctx->hw_intr->hw, intr_id);
		intr_ctx->hw_intr->ops.enable(&intr_ctx->hw_intr->hw, intr_id, true);
		intr_ctx->intr_status.irq_enable[intr_id] = true;
	} else {
		intr_ctx->hw_intr->ops.enable(&intr_ctx->hw_intr->hw, intr_id, false);
		intr_ctx->intr_status.irq_enable[intr_id] = false;
	}
}

/*
 * dpu_irq_handle - opaque handle for interrupt management.
 * Components receive a pointer to this; they cannot see its internals.
 */
struct dpu_irq_handle {
	const char *irq_name;
	dpu_irq_callback_t cb;
	void *data;
	struct dpu_irq_handler *handler[DPU_INTR_TYPE_MAX];
	struct dpu_irq_handler *active;
	struct list_head node;
};

/*
 * _do_pipe_register - register a single handler on a specific pipe
 *
 * Internal function called by dpu_interrupt_register for each pipe.
 * Adds handler to the irq_list without touching HW registers.
 * Returns handler pointer on success, NULL if this pipe does not support
 * the given irq_name.
 */
static struct dpu_irq_handler *_do_pipe_register(struct dpu_intr_context *intr_ctx,
		const char *irq_name,
		enum dpu_intr_type intr_type,
		dpu_irq_callback_t cb,
		void *data)
{
	struct dpu_irq_desc *desc = NULL;
	struct dpu_irq_desc *pos = NULL;
	struct dpu_irq_desc *new_desc = NULL;
	struct dpu_hw_intr_info hw_intr_info;
	struct dpu_irq_handler *handler = NULL;
	struct dpu_intr_pipe *intr_pipe;
	unsigned long flags;
	bool exist = false;
	bool inserted = false;
	int ret;

	ret = dpu_get_hw_intr_info(irq_name, intr_type, &hw_intr_info);
	if (ret) {
		DPU_INT_DEBUG("intr type[%d] has no irq %s, skip\n", intr_type, irq_name);
		return NULL;
	}

	DPU_INT_DEBUG("register irq %s hw_id %d on pipe %d\n",
		irq_name, hw_intr_info.intr_id, intr_type);

	new_desc = kzalloc(sizeof(*new_desc), GFP_KERNEL);
	if (!new_desc) {
		DPU_ERROR("failed to alloc irq desc for %s on pipe %d\n", irq_name, intr_type);
		return NULL;
	}

	new_desc->name = irq_name; /* string literal, no need to copy */

	handler = kzalloc(sizeof(*handler), GFP_KERNEL);
	if (!handler) {
		DPU_ERROR("failed to alloc irq handler for %s on pipe %d\n", irq_name, intr_type);
		kfree(new_desc);
		return NULL;
	}

	handler->cb = cb;
	handler->data = data;
	handler->intr_id = hw_intr_info.intr_id;
	handler->intr_type = intr_type;
	handler->enabled = false;

	INIT_LIST_HEAD(&new_desc->handlers);
	new_desc->refcount = 1;
	new_desc->priority = hw_intr_info.priority;
	new_desc->intr_id = hw_intr_info.intr_id;
	new_desc->hw_enabled = false;
	intr_pipe = &intr_ctx->intr_pipe[intr_type];

	spin_lock_irqsave(&intr_pipe->irq_lock, flags);
	list_for_each_entry(pos, &intr_pipe->irq_list, node) {
		if (pos->intr_id == hw_intr_info.intr_id) {
			pos->refcount++;
			desc = pos;
			exist = true;
			list_add_tail(&handler->node, &desc->handlers);
			break;
		}
	}

	if (!exist) {
		list_for_each_entry(pos, &intr_pipe->irq_list, node) {
			if (pos->priority > hw_intr_info.priority) {
				list_add_tail(&new_desc->node, &pos->node);
				inserted = true;
				break;
			}
		}

		if (!inserted)
			list_add_tail(&new_desc->node, &intr_pipe->irq_list);

		list_add_tail(&handler->node, &new_desc->handlers);
	}
	spin_unlock_irqrestore(&intr_pipe->irq_lock, flags);

	if (exist)
		kfree(new_desc);

	return handler;
}

struct dpu_irq_handle *dpu_interrupt_register(struct dpu_intr_context *intr_ctx,
		const char *irq_name,
		dpu_irq_callback_t cb,
		void *data)
{
	struct dpu_irq_handle *handle;
	enum dpu_intr_type type;
	int registered = 0;

	if (!irq_name || !intr_ctx || !cb) {
		DPU_ERROR("invalid params %s, %pK, %pK\n",
				irq_name ? irq_name : "(null)", intr_ctx, cb);
		return NULL;
	}

	handle = kzalloc(sizeof(*handle), GFP_KERNEL);
	if (!handle) {
		DPU_ERROR("failed to alloc irq handle for %s\n", irq_name);
		return NULL;
	}

	handle->irq_name = irq_name;
	handle->cb = cb;
	handle->data = data;
	handle->active = NULL;

	for (type = 0; type < DPU_INTR_TYPE_MAX; type++) {
		handle->handler[type] = _do_pipe_register(intr_ctx, irq_name,
				type, cb, data);
		if (handle->handler[type])
			registered++;
	}

	if (!registered) {
		DPU_ERROR("irq %s not supported on any pipe\n", irq_name);
		kfree(handle);
		return NULL;
	}

	list_add_tail(&handle->node, &intr_ctx->handle_list);

	DPU_INT_DEBUG("registered irq %s on %d pipes\n", irq_name, registered);
	return handle;
}

int dpu_interrupt_enable(struct dpu_irq_handle *handle,
		enum dpu_intr_type intr_type)
{
	if (!handle)
		return -EINVAL;

	if (intr_type >= DPU_INTR_TYPE_MAX)
		return -EINVAL;

	if (!handle->handler[intr_type])
		return -EINVAL;

	/* disable the previously active handler if switching pipes */
	if (handle->active && handle->active != handle->handler[intr_type])
		WRITE_ONCE(handle->active->enabled, false);

	handle->active = handle->handler[intr_type];
	WRITE_ONCE(handle->active->enabled, true);

	return 0;
}

void dpu_interrupt_disable(struct dpu_irq_handle *handle)
{
	if (!handle || !handle->active)
		return;

	WRITE_ONCE(handle->active->enabled, false);
	handle->active = NULL;
}

bool dpu_irq_handle_match(struct dpu_irq_handle *handle,
		struct dpu_irq_handler *handler)
{
	if (!handle || !handler)
		return false;

	return handle->active == handler;
}

int dpu_interrupt_irq_enable(struct dpu_intr_context *ctx,
		struct drm_crtc *crtc,
		 bool enable)
{
	struct dpu_irq_desc *pos;
	struct dpu_intr_pipe *intr_pipe;
	enum dpu_intr_type type;
	unsigned long flags;
	int ret;

	if (!ctx) {
		DPU_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	ret = dpu_intr_type_get(crtc, &type);
	if (ret) {
		DPU_ERROR("failed to get interrupt type\n");
		return -EINVAL;
	}

	intr_pipe = &ctx->intr_pipe[type];

	dpu_power_get_helper(BIT(DPU_PARTITION_0));
	if (enable) {
		spin_lock_irqsave(&intr_pipe->irq_lock, flags);
		intr_pipe->is_enabled = true;
		intr_pipe->crtc = crtc;
		list_for_each_entry(pos, &intr_pipe->irq_list, node) {
			dpu_enable_hw_intr(ctx, pos->intr_id, true);
		}
		spin_unlock_irqrestore(&intr_pipe->irq_lock, flags);

		enable_irq(intr_pipe->irq);
	} else {
		disable_irq(intr_pipe->irq);

		spin_lock_irqsave(&intr_pipe->irq_lock, flags);
		list_for_each_entry(pos, &intr_pipe->irq_list, node) {
			dpu_enable_hw_intr(ctx, pos->intr_id, false);
		}
		intr_pipe->is_enabled = false;
		intr_pipe->crtc = NULL;
		spin_unlock_irqrestore(&intr_pipe->irq_lock, flags);
	}
	dpu_power_put_helper(BIT(DPU_PARTITION_0));

	DPU_INT_DEBUG("irq enabled: %d\n", intr_pipe->is_enabled);

	return 0;
}

int dpu_interrupt_irq_enable_except(struct dpu_intr_context *ctx,
		struct drm_crtc *crtc, bool enable)
{
	struct dpu_irq_desc *pos;
	struct dpu_intr_pipe *intr_pipe;
	enum dpu_intr_type type;
	unsigned long flags;
	bool is_exception;
	int i, ret;

	if (!ctx) {
		DPU_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	ret = dpu_intr_type_get(crtc, &type);
	if (ret) {
		DPU_ERROR("failed to get interrupt type\n");
		return -EINVAL;
	}

	intr_pipe = &ctx->intr_pipe[type];

	dpu_power_get_helper(BIT(DPU_PARTITION_0));
	if (enable) {
		spin_lock_irqsave(&intr_pipe->irq_lock, flags);
		intr_pipe->is_enabled = true;
		intr_pipe->crtc = crtc;
		list_for_each_entry(pos, &intr_pipe->irq_list, node) {
			dpu_enable_hw_intr(ctx, pos->intr_id, true);
		}
		spin_unlock_irqrestore(&intr_pipe->irq_lock, flags);
	} else {
		/* disable non-exception HW masks only, keep IRQ line and is_enabled */
		spin_lock_irqsave(&intr_pipe->irq_lock, flags);
		list_for_each_entry(pos, &intr_pipe->irq_list, node) {
			is_exception = false;
			for (i = 0; i < ARRAY_SIZE(dpu_exception_intr_ids); i++) {
				if (pos->intr_id == dpu_exception_intr_ids[i]) {
					is_exception = true;
					break;
				}
			}

			if (!is_exception)
				dpu_enable_hw_intr(ctx, pos->intr_id, false);
		}
		spin_unlock_irqrestore(&intr_pipe->irq_lock, flags);
	}
	dpu_power_put_helper(BIT(DPU_PARTITION_0));

	DPU_INT_DEBUG("irq except enabled: %d\n", intr_pipe->is_enabled);

	return 0;
}

static int dpu_interrupt_irq_parser(struct dpu_intr_context *ctx,
		struct device_node *np)
{
	int irq;
	int i;

	if (!np || !ctx) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", np, ctx);
		return -EINVAL;
	}
	for (i = 0; i < DPU_INTR_TYPE_MAX; i++) {
		irq = of_irq_get_byname(np, g_irq_type_names[i]);
		if (irq <= 0) {
			DPU_ERROR("failed to get %s\n", g_irq_type_names[i]);
			return irq;
		}
		ctx->intr_pipe[i].irq = irq;
		DPU_INT_DEBUG("ctx->intr_pipe[%d].irq = %d\n", i, ctx->intr_pipe[i].irq);
	}

	return 0;
}

int dpu_interrupt_context_init(struct dpu_intr_context **ctx,
		struct drm_device *drm_dev)
{
	struct dpu_res_mgr_ctx *res_mgr_ctx;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_intr_context *new_ctx;
	struct dpu_hw_blk *hw_blk;
	struct dpu_kms *dpu_kms;
	int ret;
	int i;

	DPU_DEBUG("Enter\n");

	if (!ctx || !drm_dev) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", ctx, drm_dev);
		return -EINVAL;
	}

	new_ctx = kzalloc(sizeof(*new_ctx), GFP_KERNEL);
	if (!new_ctx)
		return -ENOMEM;

	dpu_drm_dev = to_dpu_drm_dev(drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	res_mgr_ctx = dpu_kms->res_mgr_ctx;

	ret = dpu_interrupt_irq_parser(new_ctx, drm_dev->dev->of_node);
	if (ret) {
		DPU_ERROR("failed to parse irq, ret %d\n", ret);
		goto err_parse;
	}

	hw_blk = dpu_res_mgr_block_reserve(res_mgr_ctx,
			VIRTUAL_CTRL_PIPE_ID, BLK_DPU_INTR, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve dpu interrupt\n");
		ret = PTR_ERR(hw_blk);
		goto err_parse;
	}

	new_ctx->hw_intr = to_dpu_hw_intr(hw_blk);
	new_ctx->drm_dev = drm_dev;

	new_ctx->intr_status.total_irqs = INTR_TOTAL_HW_IRQ_NUM;
	new_ctx->intr_status.curr_timestamp = kcalloc(new_ctx->intr_status.total_irqs,
			sizeof(ktime_t), GFP_KERNEL);
	new_ctx->intr_status.last_timestamp = kcalloc(new_ctx->intr_status.total_irqs,
			sizeof(ktime_t), GFP_KERNEL);
	new_ctx->intr_status.irq_counts = kcalloc(new_ctx->intr_status.total_irqs,
			sizeof(atomic_t), GFP_KERNEL);
	new_ctx->intr_status.irq_enable = kcalloc(new_ctx->intr_status.total_irqs,
			sizeof(bool), GFP_KERNEL);

	if (!new_ctx->intr_status.curr_timestamp || !new_ctx->intr_status.last_timestamp ||
			!new_ctx->intr_status.irq_counts || !new_ctx->intr_status.irq_enable) {
		DPU_ERROR("failed to alloc memory\n");
		goto err_alloc;
	}

	for (i = 0; i < DPU_INTR_TYPE_MAX; i++) {
		ret = request_irq(new_ctx->intr_pipe[i].irq,
				&dpu_interrupt_irq_handler, IRQF_SHARED,
				g_irq_type_names[i], new_ctx);
		if (ret) {
			DPU_ERROR("failed to request %s, ret %d\n", g_irq_type_names[i], ret);
			if (i)
				goto err_request;
			else
				goto err_online0;
		}
		new_ctx->intr_pipe[i].intr_type = i;
		disable_irq(new_ctx->intr_pipe[i].irq);
	}
	for (i = 0; i < DPU_INTR_TYPE_MAX; i++) {
		INIT_LIST_HEAD(&new_ctx->intr_pipe[i].irq_list);
		spin_lock_init(&new_ctx->intr_pipe[i].irq_lock);
	}

	INIT_LIST_HEAD(&new_ctx->handle_list);

	*ctx = new_ctx;

	DPU_DEBUG("Exit\n");
	return 0;

err_request:
	for (--i; i >= 0; i--)
		free_irq(new_ctx->intr_pipe[i].irq, new_ctx);
err_alloc:
	kfree(new_ctx->intr_status.curr_timestamp);
	kfree(new_ctx->intr_status.last_timestamp);
	kfree(new_ctx->intr_status.irq_counts);
	kfree(new_ctx->intr_status.irq_enable);
err_online0:
	dpu_res_mgr_block_release(res_mgr_ctx, hw_blk);
err_parse:
	kfree(new_ctx);
	return ret;
}

void dpu_interrupt_context_deinit(struct dpu_intr_context *ctx)
{
	struct dpu_res_mgr_ctx *res_mgr_ctx;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;
	struct dpu_irq_desc *desc, *desc_tmp;
	struct dpu_irq_handler *handler, *handler_tmp;
	struct dpu_irq_handle *h, *h_tmp;
	int i;

	if (!ctx)
		return;

	dpu_drm_dev = to_dpu_drm_dev(ctx->drm_dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	res_mgr_ctx = dpu_kms->res_mgr_ctx;

	for (i = 0; i < DPU_INTR_TYPE_MAX; i++)
		free_irq(ctx->intr_pipe[i].irq, ctx);

	if (ctx->hw_intr)
		dpu_res_mgr_block_release(res_mgr_ctx, &ctx->hw_intr->hw);

	for (i = 0; i < DPU_INTR_TYPE_MAX; i++) {
		list_for_each_entry_safe(desc, desc_tmp,
				&ctx->intr_pipe[i].irq_list, node) {
			list_for_each_entry_safe(handler, handler_tmp,
					&desc->handlers, node) {
				list_del(&handler->node);
				kfree(handler);
			}
			list_del(&desc->node);
			kfree(desc);
		}
	}

	list_for_each_entry_safe(h, h_tmp, &ctx->handle_list, node) {
		list_del(&h->node);
		kfree(h);
	}

	kfree(ctx->intr_status.curr_timestamp);
	kfree(ctx->intr_status.last_timestamp);
	kfree(ctx->intr_status.irq_counts);
	kfree(ctx->intr_status.irq_enable);
	kfree(ctx);
}
