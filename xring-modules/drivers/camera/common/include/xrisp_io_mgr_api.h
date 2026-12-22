/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *  <liangpan@xiaomi.com>
 */
#ifndef XRISP_IO_MGR_API_H
#define XRISP_IO_MGR_API_H
#include <linux/device.h>

#if IS_ENABLED(CONFIG_XRING_ISP_IO_MANAGER)
extern int xrisp_io_mgr_init(void);
extern void xrisp_io_mgr_exit(void);

extern int xrisp_io_mgr_pin_active(struct device *dev, uint32_t gpio_num);
extern int xrisp_io_mgr_pin_suspend(struct device *dev, uint32_t gpio_num);
extern int xrisp_io_mgr_pin_request(struct device *dev, uint32_t gpio_num);
extern int xrisp_io_mgr_pin_free(struct device *dev, uint32_t gpio_num);
extern int xrisp_io_mgr_pin_get_value(uint32_t gpio_num);
extern int xrisp_io_mgr_pin_set_value(uint32_t gpio_num, int value);
#else
static inline int xrisp_io_mgr_init(void)
{
	return 0;
}
static inline void xrisp_io_mgr_exit(void)
{
}

static inline int xrisp_io_mgr_pin_active(struct device *dev, uint32_t gpio_num)
{
	return 0;
}
static inline int xrisp_io_mgr_pin_suspend(struct device *dev, uint32_t gpio_num)
{
	return 0;
}
static inline int xrisp_io_mgr_pin_request(struct device *dev, uint32_t gpio_num)
{
	return 0;
}
static inline int xrisp_io_mgr_pin_free(struct device *dev, uint32_t gpio_num)
{
	return 0;
}
static inline int xrisp_io_mgr_pin_get_value(uint32_t gpio_num)
{
	return 0;
}
static inline int xrisp_io_mgr_pin_set_value(uint32_t gpio_num, int value)
{
	return 0;
}

#endif

#endif /* XRISP_IO_MGR_API_H */
