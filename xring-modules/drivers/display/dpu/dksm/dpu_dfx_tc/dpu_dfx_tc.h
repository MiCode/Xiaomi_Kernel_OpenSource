/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 * DFX Trace-Capture (TC) module - decoupled from dpu_exception.
 * Provides per-platform TC operations via ops table.
 */

#ifndef _DPU_DFX_TC_H_
#define _DPU_DFX_TC_H_

#include <linux/kthread.h>
#include <linux/types.h>
#include "dpu_cap.h"
#include "dpu_intr_core.h"

struct dpu_kms;
struct drm_crtc;

/**
 * struct dpu_dfx_tc_ctx - TC module private context
 * @en_frame_no: frame number when TC was enabled, per pipeline
 * @tc_cfg: TC configuration (bit[7:0]=pipe mask, bit[15:8]=frame_id enable)
 * @tc_en_frame_id: specific frame id to enable TC
 * @tc_wave_cfg: waveform complete config (bit[7:0]=enable, bit[31:8]=delay frames)
 * @tc_reg: waveform complete register offset
 * @tc_val: waveform complete register value
 * @tc_trigger: TC triggered (SRAM full or timeout)
 * @tc_inited: TC hardware initialized and enabled
 * @dfx_work: kthread work for async dump
 */
struct dpu_dfx_tc_ctx {
	struct dpu_kms *dpu_kms;
	u64 en_frame_no[MAX_PIPELINE_COUNT];
	u32 tc_cfg;
	u32 tc_en_frame_id;
	u32 tc_wave_cfg;
	u32 tc_reg;
	u32 tc_val;
	bool tc_trigger;
	bool tc_inited;
	struct kthread_work dfx_work;
};

/**
 * struct dpu_dfx_tc_ops - platform-specific TC operations
 * @tc_init: platform-specific initialization (e.g. IRQ registration)
 * @tc_work_init: initialize the dfx_work with platform work function
 * @tc_enable: enable TC hardware, IRQ, and configuration
 * @tc_disable: disable TC and reset state
 */
struct dpu_dfx_tc_ops {
	void (*tc_init)(struct dpu_kms *dpu_kms);
	void (*tc_work_init)(struct kthread_work *work);
	void (*tc_enable)(struct dpu_kms *dpu_kms, struct drm_crtc *crtc);
	void (*tc_disable)(struct dpu_kms *dpu_kms, struct drm_crtc *crtc);
	void (*tc_irq_enable)(enum dpu_intr_type intr_type, bool enable);
};

/* --- Module lifecycle --- */

/**
 * dpu_dfx_tc_init - initialize TC module context
 * @dpu_kms: the DPU KMS pointer
 *
 * Allocates TC context and calls platform ops tc_work_init.
 * Called once during driver init.
 */
int dpu_dfx_tc_init(struct dpu_kms *dpu_kms);

/**
 * dpu_dfx_tc_deinit - deinitialize TC module
 * @dpu_kms: the DPU KMS pointer
 */
void dpu_dfx_tc_deinit(struct dpu_kms *dpu_kms);

/* --- Interface for exception layer --- */

/**
 * dpu_dfx_tc_enable - enable TC for current frame
 * @dpu_kms: the DPU KMS pointer
 * @crtc: the CRTC pointer
 *
 * Called from exception layer on each frame commit.
 * Delegates to platform ops tc_enable.
 */
void dpu_dfx_tc_enable(struct dpu_kms *dpu_kms, struct drm_crtc *crtc);

/**
 * dpu_dfx_tc_disable - disable TC
 * @dpu_kms: the DPU KMS pointer
 * @crtc: the CRTC pointer
 *
 * Called from exception layer on display off.
 * Delegates to platform ops tc_disable.
 */
void dpu_dfx_tc_disable(struct dpu_kms *dpu_kms, struct drm_crtc *crtc);

/**
 * dpu_dfx_tc_status_update - update TC status on frame boundary
 * @dpu_kms: the DPU KMS pointer
 * @crtc: the CRTC pointer
 * @is_disp_off: true if display is powering off
 *
 * Called from dpu_exception_status_update. Handles display-off cleanup.
 */
void dpu_dfx_tc_status_update(struct dpu_kms *dpu_kms,
		struct drm_crtc *crtc, bool is_disp_off);

/**
 * dpu_dfx_tc_irq_enable - enable/disable dfx_dbg IRQ at GIC level
 * @intr_type: the interrupt pipe type
 * @enable: true to enable, false to disable
 *
 * Called from dpu_exception_enable_irqs to enable/disable the
 * GIC-level delivery of the dfx_dbg interrupt.
 */
void dpu_dfx_tc_irq_enable(enum dpu_intr_type intr_type, bool enable);

/* --- Platform ops accessor (implemented per-platform) --- */

/**
 * dpu_dfx_tc_get_ops - get platform-specific TC operations
 *
 * Returns: pointer to platform ops table (all NULL on unsupported platforms)
 */
const struct dpu_dfx_tc_ops *dpu_dfx_tc_get_ops(void);

/**
 * dpu_dfx_tc_get_ctx - get TC module context
 *
 * Returns: pointer to TC context, or NULL if not initialized
 */
struct dpu_dfx_tc_ctx *dpu_dfx_tc_get_ctx(void);

#endif /* _DPU_DFX_TC_H_ */
