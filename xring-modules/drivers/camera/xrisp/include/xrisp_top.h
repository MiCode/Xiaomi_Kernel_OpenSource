/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_MAIN_H
#define XRISP_MAIN_H

#include "xrisp_aoc_api.h"

struct xrisp_driver_submodule {
	char *submodule_name;
	int (*submodule_init)(void);
	void (*submodule_exit)(void);
};

extern const struct xrisp_driver_submodule xrisp_driver_modules[];
extern const unsigned int xrisp_driver_modules_size;

extern int xrisp_sysfs_init(void);
extern void xrisp_sysfs_exit(void);

extern int xrisp_cdm_init(void);
extern void xrisp_cdm_exit(void);

extern int xrisp_cbm_init(void);
extern void xrisp_cbm_exit(void);

extern int xrisp_ipcm_init(void);
extern void xrisp_ipcm_exit(void);

extern int xrisp_rpc_init(void);
extern void xrisp_rpc_exit(void);

extern int xrisp_rproc_init(void);
extern void xrisp_rproc_exit(void);

extern int xrisp_rpmsg_ping_init(void);
extern void xrisp_rpmsg_ping_exit(void);

extern int xrisp_rpmsg_epts_init(void);
extern void xrisp_rpmsg_epts_exit(void);

extern int xrisp_clk_init(void);
extern void xrisp_clk_exit(void);

extern int xrisp_regulator_init(void);
extern void xrisp_regulator_exit(void);

extern int xrisp_flash_init(void);
extern void xrisp_flash_exit(void);

extern int xrisp_tof_init(void);
extern void xrisp_tof_exit(void);

extern int xrisp_multi_tof_init(void);
extern void xrisp_multi_tof_exit(void);

extern int xrisp_ca_init(void);
extern void xrisp_ca_exit(void);

extern int xrisp_sensor_init(void);
extern void xrisp_sensor_exit(void);

extern int xrisp_csiphy_init(void);
extern void xrisp_csiphy_exit(void);

extern int xrisp_parklens_init(void);
extern void xrisp_parklens_exit(void);

extern int xring_edr_event_init(void);
extern void xring_edr_event_exit(void);

extern int xring_edr_wdt_init(void);
extern void xring_edr_wdt_exit(void);

extern int xring_edr_ramlog_init(void);
extern void xring_edr_ramlog_exit(void);

extern int xrisp_edr_ipc_init(void);
extern void xrisp_edr_ipc_exit(void);

extern int xring_fatal_monitor_init(void);
extern void xring_fatal_monitor_exit(void);

extern int xring_mdr_init(void);
extern void xring_mdr_exit(void);

extern int xrisp_aoc_init(void);
extern void xrisp_aoc_exit(void);

extern int xrisp_privacy_led_init(void);
extern void xrisp_privacy_led_exit(void);
#endif /* XRISP_MAIN_H */
