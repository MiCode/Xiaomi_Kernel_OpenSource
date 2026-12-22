/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_LOG_H
#define XRISP_LOG_H

#include <linux/kobject.h>
#include <linux/device.h>

enum xrisp_log_level_e {
	XRISP_LOG_ERROR = 0,
	XRISP_LOG_FORCE,
	XRISP_LOG_WARN,
	XRISP_LOG_INFO,
	XRISP_LOG_DEBUG,
};

#define XRISP_PR_ERROR(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_ERROR ? pr_err(fmt, ##__VA_ARGS__) : 0)
#define XRISP_PR_FORCE(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_FORCE ? pr_info(fmt, ##__VA_ARGS__) : 0)
#define XRISP_PR_WARN(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_WARN ? pr_warn(fmt, ##__VA_ARGS__) : 0)
#define XRISP_PR_INFO(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_INFO ? pr_info(fmt, ##__VA_ARGS__) : 0)
#define XRISP_PR_DEBUG(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_DEBUG ? pr_debug(fmt, ##__VA_ARGS__) : 0)

#define XRISP_DEV_ERROR(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_ERROR ? dev_err(fmt, ##__VA_ARGS__) : 0)
#define XRISP_DEV_FORCE(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_FORCE ? dev_info(fmt, ##__VA_ARGS__) : 0)
#define XRISP_DEV_WARN(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_WARN ? dev_warn(fmt, ##__VA_ARGS__) : 0)
#define XRISP_DEV_INFO(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_INFO ? dev_info(fmt, ##__VA_ARGS__) : 0)
#define XRISP_DEV_DEBUG(fmt, ...) \
	(cam_log_get_level() >= XRISP_LOG_DEBUG ? dev_dbg(fmt, ##__VA_ARGS__) : 0)

struct xrisp_log_data {
	int log_level;
	struct kobject *sysfs_root;
	struct dentry *debugfs_root;
};

extern int cam_log_get_level(void);
extern int xrisp_log_init(void);
extern void xrisp_log_exit(void);

extern struct kobject *xrisp_get_isp_kobj(void);
extern void xrisp_put_isp_kobj(void);

extern struct dentry *xrisp_debugfs_get_root(void);
#endif /* XRISP_LOG_H */
