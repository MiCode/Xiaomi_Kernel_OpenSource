/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * xr-usb-plat.h - Platform driver for XRing USB Module
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef _XR_USB_PLAT_H
#define _XR_USB_PLAT_H

#include <linux/errno.h>
#include <linux/phy/phy.h>
#include <linux/seq_file.h>
#include <linux/types.h>

struct xring_usb;

enum usb_intr_mode {
	USB_INTR_AP_OFF = 0,
	USB_INTR_AP_ON,
	USB_INTR_ADSP_OFF,
	USB_INTR_ADSP_ON,
	USB_INTR_SUSPEND,
	USB_INTR_RESUME,
};

struct xring_usb_plat {
	unsigned int priv_size;
	int (*plat_probe)(struct xring_usb *xr_usb);
	void (*plat_remove)(struct xring_usb *xr_usb);
	void (*set_quirks)(struct xring_usb *xr_usb);
	int (*sys_init)(struct xring_usb *xr_usb);
	int (*sys_exit)(struct xring_usb *xr_usb);
	void (*mask_irq)(struct xring_usb *xr_usb, enum usb_intr_mode mode);
	int (*exit_bus_idle)(struct xring_usb *xr_usb, bool set);
	int (*powerup)(struct xring_usb *xr_usb);
	void (*powerdown)(struct xring_usb *xr_usb);
	int (*plat_suspend)(struct xring_usb *xr_usb);
	int (*plat_resume)(struct xring_usb *xr_usb);
	int (*enter_standby)(struct xring_usb *xr_usb);
	int (*exit_standby)(struct xring_usb *xr_usb);
	void (*usb3_enter_standby)(struct xring_usb *xr_usb);
	void (*usb3_exit_standby)(struct xring_usb *xr_usb);
	bool (*adsp_close_restart)(void);
	void (*usb_flowctrl_qos_cfg)(bool set);
	int (*exit_mem_sdds)(struct xring_usb *xr_usb, bool set);
	int (*clk_enable_deassert)(struct xring_usb *xr_usb);
	int (*clk_disable_assert)(struct xring_usb *xr_usb);
	int (*smmu_config)(struct xring_usb *xr_usb, bool config);
	int (*global_setting_enable)(struct xring_usb *xr_usb, bool enable);
};

static inline int xr_usb_plat_probe(const struct xring_usb_plat *plat,
				    struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->plat_probe)
		return -EINVAL;

	return plat->plat_probe(xr_usb);
}

static inline void xr_usb_plat_remove(const struct xring_usb_plat *plat,
				      struct xring_usb *xr_usb)
{
	if (!plat)
		return;
	if (!plat->plat_remove)
		return;

	plat->plat_remove(xr_usb);
}

static inline void xr_usb_plat_set_quirks(const struct xring_usb_plat *plat,
					  struct xring_usb *xr_usb)
{
	if (!plat)
		return;
	if (!plat->set_quirks)
		return;

	plat->set_quirks(xr_usb);
}

static inline int xr_usb_plat_sys_init(const struct xring_usb_plat *plat,
				       struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->sys_init)
		return -EINVAL;

	return plat->sys_init(xr_usb);
}

static inline int xr_usb_plat_sys_exit(const struct xring_usb_plat *plat,
					struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->sys_exit)
		return -EINVAL;

	return plat->sys_exit(xr_usb);
}

static inline void xr_usb_plat_mask_irq(const struct xring_usb_plat *plat,
					struct xring_usb *xr_usb,
					enum usb_intr_mode mode)
{
	if (!plat)
		return;
	if (!plat->mask_irq)
		return;

	plat->mask_irq(xr_usb, mode);
}

static inline int xr_usb_plat_exit_mem_sd_ds(
			const struct xring_usb_plat *plat,
			struct xring_usb *xr_usb,
			bool set)
{
	if (!plat)
		return -EINVAL;
	if (!plat->exit_mem_sdds)
		return 0;

	return plat->exit_mem_sdds(xr_usb, set);
}

static inline int xr_usb_plat_clk_enable_deassert(const struct xring_usb_plat *plat,
						  struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->clk_enable_deassert)
		return -EINVAL;

	return plat->clk_enable_deassert(xr_usb);
}

static inline int xr_usb_plat_clk_disable_assert(const struct xring_usb_plat *plat,
						 struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->clk_disable_assert)
		return -EINVAL;

	return plat->clk_disable_assert(xr_usb);
}

static inline int xr_usb_plat_smmu_config(
			const struct xring_usb_plat *plat,
			struct xring_usb *xr_usb,
			bool config)
{
	if (!plat)
		return -EINVAL;
	if (!plat->smmu_config)
		return -EINVAL;

	return plat->smmu_config(xr_usb, config);
}

static inline int xr_usb_plat_global_setting(
			const struct xring_usb_plat *plat,
			struct xring_usb *xr_usb,
			bool enable)
{
	if (!plat)
		return -EINVAL;
	if (!plat->global_setting_enable)
		return -EINVAL;

	return plat->global_setting_enable(xr_usb, enable);
}

static inline int xr_usb_plat_exit_bus_idle(const struct xring_usb_plat *plat,
			struct xring_usb *xr_usb, bool set)
{
	if (!plat)
		return -EINVAL;
	if (!plat->exit_bus_idle)
		return -EINVAL;

	return plat->exit_bus_idle(xr_usb, set);
}

static inline int xr_usb_plat_powerup(const struct xring_usb_plat *plat,
					struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->powerup)
		return 0;

	return plat->powerup(xr_usb);
}

static inline void xr_usb_plat_powerdown(const struct xring_usb_plat *plat,
					struct xring_usb *xr_usb)
{
	if (!plat)
		return;
	if (!plat->powerdown)
		return;

	plat->powerdown(xr_usb);
}

static inline int xr_usb_plat_suspend(const struct xring_usb_plat *plat,
					struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->plat_suspend)
		return 0;

	return plat->plat_suspend(xr_usb);
}

static inline int xr_usb_plat_resume(const struct xring_usb_plat *plat,
					struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->plat_resume)
		return 0;

	return plat->plat_resume(xr_usb);
}

static inline int xr_usb_plat_enter_standby(const struct xring_usb_plat *plat,
					struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->enter_standby)
		return 0;

	return plat->enter_standby(xr_usb);
}

static inline int xr_usb_plat_exit_standby(const struct xring_usb_plat *plat,
					struct xring_usb *xr_usb)
{
	if (!plat)
		return -EINVAL;
	if (!plat->exit_standby)
		return 0;

	return plat->exit_standby(xr_usb);
}

static inline void xr_usb_usb3_enter_standby(const struct xring_usb_plat *plat,
					     struct xring_usb *xr_usb)
{
	if (!plat)
		return;
	if (!plat->usb3_enter_standby)
		return;

	plat->usb3_enter_standby(xr_usb);
}

static inline void xr_usb_usb3_exit_standby(const struct xring_usb_plat *plat,
					    struct xring_usb *xr_usb)
{
	if (!plat)
		return;
	if (!plat->usb3_exit_standby)
		return;

	plat->usb3_exit_standby(xr_usb);
}
static inline bool xr_usb_adsp_close_restart(const struct xring_usb_plat *plat)
{
	if (!plat)
		return false;
	if (!plat->adsp_close_restart)
		return false;

	return plat->adsp_close_restart();
}

static inline void xr_usb_plat_flowctrl_qos_cfg(const struct xring_usb_plat *plat, bool set)
{
	if (!plat)
		return;
	if (!plat->usb_flowctrl_qos_cfg)
		return;

	plat->usb_flowctrl_qos_cfg(set);
}

#if IS_ENABLED(CONFIG_XRING_USB_O1)
extern struct xring_usb_plat g_xr_usb_o1_plat;
#define SET_XR_USB_O1_DATA() .data = &g_xr_usb_o1_plat,
#else
#define SET_XR_USB_O1_DATA()
#endif

#if IS_ENABLED(CONFIG_XRING_USB_O3)
extern struct xring_usb_plat g_xr_usb_o3_plat;
#define SET_XR_USB_O3_DATA() .data = &g_xr_usb_o3_plat,
#else
#define SET_XR_USB_O3_DATA()
#endif

#endif /* _XR_USB_PLAT_H */
