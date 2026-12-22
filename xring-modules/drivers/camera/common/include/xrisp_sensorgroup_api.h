/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef XRISP_SENSOR_GROUP_API_H
#define XRISP_SENSOR_GROUP_API_H
#include <dt-bindings/xring/platform-specific/xrisp_sensorgroup_def.h>

#if IS_ENABLED(CONFIG_XRING_ISP_SENSOR_GROUP)
extern int xrisp_sensor_group_get(void);
extern int xrisp_sensor_group_init(void);
extern void xrisp_sensor_group_exit(void);

#else
static inline int xrisp_sensor_group_get(void)
{
	return SENSOR_GROUP_BASE;
}
static inline int xrisp_sensor_group_init(void)
{
	return 0;
}
static inline void xrisp_sensor_group_exit(void)
{
}
#endif
#endif
