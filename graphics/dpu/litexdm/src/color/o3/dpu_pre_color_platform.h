#ifndef _DPU_PRE_COLOR_PLATFORM_H_
#define _DPU_PRE_COLOR_PLATFORM_H_

#include "dpu_hw_color.h"
#include "dpu_hw_prepipe_top.h"
#include "dpu_hw_pre_scaler.h"
#include "dpu_hw_tm.h"
#include "dpu_hw_pre_hist.h"
#include "dpu_hw_pre_3dlut.h"
#include "dpu_hw_pre_cmlite.h"
#include "dpu_hw_pre_ltm.h"
#include "dpu_hw_pre_de.h"
#include "dpu_hw_pre_scaler_1d.h"
#include "dpu_color_platform_private.h"

struct plane_color {
	struct dpu_hw_prepipe_top *hw_prepipe_top;
	struct dpu_hw_pre_scaler *hw_scaler;
	struct dpu_hw_tm *hw_tm;
	struct dpu_hw_pre_hist *hw_hist;
	struct dpu_hw_pre_3dlut *hw_3dlut;

	struct dpu_hw_pre_cmlite *hw_cmlite;
	struct dpu_hw_pre_ltm *hw_ltm;
	struct dpu_hw_pre_de *hw_de;
	struct dpu_hw_pre_scaler_1d *hw_scaler_1d;

	uint32_t enabled_features;

	void *color_private;

	struct plane_color_funcs *funcs;

	bool enable;
};

int dpu_pre_color_commit(disp_layer_t *layer);
#endif
