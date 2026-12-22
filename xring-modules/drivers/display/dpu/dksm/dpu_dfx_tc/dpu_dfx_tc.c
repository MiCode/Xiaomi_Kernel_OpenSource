// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 * DFX Trace-Capture (TC) module - common logic.
 * Platform-specific operations are in dpu_dfx_tc_ops_<platform>.c
 */

#include <linux/slab.h>
#include <linux/seq_file.h>
#include <linux/moduleparam.h>

#include "dpu_log.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"
#include "dpu_dfx_tc.h"

static struct dpu_dfx_tc_ctx *g_tc_ctx;

struct dpu_dfx_tc_ctx *dpu_dfx_tc_get_ctx(void)
{
	return g_tc_ctx;
}

int dpu_dfx_tc_init(struct dpu_kms *dpu_kms)
{
	const struct dpu_dfx_tc_ops *ops;

	if (!dpu_kms)
		return -EINVAL;

	g_tc_ctx = kzalloc(sizeof(*g_tc_ctx), GFP_KERNEL);
	if (!g_tc_ctx)
		return -ENOMEM;

	g_tc_ctx->dpu_kms = dpu_kms;

	ops = dpu_dfx_tc_get_ops();
	if (ops) {
		if (ops->tc_init)
			ops->tc_init(dpu_kms);
		if (ops->tc_work_init)
			ops->tc_work_init(&g_tc_ctx->dfx_work);
	}

	DPU_DEBUG("dfx tc module initialized\n");
	return 0;
}

void dpu_dfx_tc_deinit(struct dpu_kms *dpu_kms)
{
	const struct dpu_dfx_tc_ops *ops;

	if (!g_tc_ctx)
		return;

	ops = dpu_dfx_tc_get_ops();

	/*
	 * Disable IRQ first to prevent new handler invocations.
	 * intr_type is unused by tc_irq_enable in the disable path,
	 * pass DPU_INTR_TYPE_MAX as a clear "all pipes" sentinel.
	 */
	if (ops && ops->tc_irq_enable)
		ops->tc_irq_enable(DPU_INTR_TYPE_MAX, false);

	/* Disable TC hardware and reset state */
	if (ops && ops->tc_disable)
		ops->tc_disable(g_tc_ctx->dpu_kms, NULL);

	kfree(g_tc_ctx);
	g_tc_ctx = NULL;
}

void dpu_dfx_tc_enable(struct dpu_kms *dpu_kms, struct drm_crtc *crtc)
{
	const struct dpu_dfx_tc_ops *ops;

	if (!g_tc_ctx)
		return;

	ops = dpu_dfx_tc_get_ops();
	if (ops && ops->tc_enable)
		ops->tc_enable(dpu_kms, crtc);
}

void dpu_dfx_tc_disable(struct dpu_kms *dpu_kms, struct drm_crtc *crtc)
{
	const struct dpu_dfx_tc_ops *ops;

	if (!g_tc_ctx)
		return;

	ops = dpu_dfx_tc_get_ops();
	if (ops && ops->tc_disable)
		ops->tc_disable(dpu_kms, crtc);
}

void dpu_dfx_tc_status_update(struct dpu_kms *dpu_kms,
		struct drm_crtc *crtc, bool is_disp_off)
{
	if (is_disp_off)
		dpu_dfx_tc_disable(dpu_kms, crtc);
}

void dpu_dfx_tc_irq_enable(enum dpu_intr_type intr_type, bool enable)
{
	const struct dpu_dfx_tc_ops *ops;

	ops = dpu_dfx_tc_get_ops();
	if (ops && ops->tc_irq_enable)
		ops->tc_irq_enable(intr_type, enable);
}

