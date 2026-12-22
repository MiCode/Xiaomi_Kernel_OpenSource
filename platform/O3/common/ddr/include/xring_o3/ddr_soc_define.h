/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __DDR_SOC_DEFINE_H__
#define __DDR_SOC_DEFINE_H__
enum ddr_temp_scene {
	DDR_NORMAL_TEMP_SCENE = 0,
	DDR_LOW_TEMP_SCENE = 1,
	DDR_TEMP_SCENE_MAX,
};
enum ddr_drate_scene {
	DDR_DRATE_IDX = 0,
	DDR_SCENE_IDX,
	DRATE_SCENE_MAX,
};
#endif
