/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef XRISP_AOC_API_H
#define XRISP_AOC_API_H

#include <linux/errno.h>
#include <dt-bindings/xring/platform-specific/aoc/aoc_ap_sh.h>

/* todo power sync */
#if IS_ENABLED(CONFIG_XRING_ISP_AOC)
int xrisp_aoc_init(void);
void xrisp_aoc_exit(void);
int xrisp_aoc_set_power_status(unsigned int cam_id,
		enum aoc_cam_power_status st, unsigned int is_force);
int xrisp_aoc_get_power_status(unsigned int cam_id);
int xrisp_aoc_ap_to_sh_pw_request(unsigned int cam_id);
void xrisp_aoc_power_status_cleanup(void);
__maybe_unused int xrisp_aoc_is_cam_sh_using(unsigned int cam_id);
__maybe_unused int xrisp_aoc_get_shared_pos_sh_cam(unsigned int cam_id);
int xrisp_aoc_get_shared_sh_cam_status(unsigned int cam_id, unsigned int *real_cam_id);

#else
static inline int xrisp_aoc_init(void)
{
	return 0;
}

static inline void xrisp_aoc_exit(void)
{}

static inline int xrisp_aoc_set_power_status(unsigned int cam_id,
		enum aoc_cam_power_status st, unsigned int is_force)
{
	return 0;
}

static inline int xrisp_aoc_get_power_status(unsigned int cam_id)
{
	return 0;
}

static inline int xrisp_aoc_ap_to_sh_pw_request(unsigned int cam_id)
{
	return 0;
}

static inline void xrisp_aoc_power_status_cleanup(void)
{}

static inline __maybe_unused int xrisp_aoc_is_cam_sh_using(unsigned int cam_id)
{
	return 0;
}

static inline __maybe_unused int xrisp_aoc_get_shared_pos_sh_cam(unsigned int cam_id)
{
	return -ENODEV;
}

static inline int xrisp_aoc_get_shared_sh_cam_status(unsigned int cam_id, unsigned int *real_cam_id)
{
	return -ENODEV;
}
#endif

#endif /* XRISP_AOC_API_H */
