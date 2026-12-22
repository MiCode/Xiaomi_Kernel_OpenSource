/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef _DSI_ESD_H_
#define _DSI_ESD_H_


struct dsi_esd;


#if defined(CONFIG_XRING_DPU_DSI_ESD)

/**
 * @brief Creates debugfs entries for ESD debugging
 *
 * @param display Pointer to the DSI display structure
 * @param root    Parent debugfs directory entry
 *
 * @return 0 on success, negative error code on failure
 */
int dsi_esd_debugfs_create(struct dsi_display *display, struct dentry *root);

/**
 * @brief Clear the ESD recovery state
 *
 * @param esd Pointer to the DSI ESD structure
 */
void dsi_esd_recovery_state_clear(struct dsi_esd *esd);

/**
 * @brief Controls ESD protection for a DSI display
 *
 * @param display Pointer to the DSI display structure
 * @param enable Boolean flag to enable/disable ESD protection
 */
void dsi_esd_ctrl(struct dsi_display *display, bool enable);

/**
 * @brief Initialize ESD protection for DSI display
 *
 * @param display Pointer to the DSI display structure
 * @param np Pointer to the device node containing ESD configuration
 * @return int 0 on success, error code on failure
 */
int dsi_esd_init(struct dsi_display *display, struct device_node *np);

/**
 * @brief Deinitialize ESD protection for DSI display
 *
 * @param display Pointer to the DSI display structure
 */
void dsi_esd_deinit(struct dsi_display *display);

#else	/* CONFIG_XRING_DPU_DSI_ESD */

static inline int dsi_esd_debugfs_create(struct dsi_display *display, struct dentry *root)
{
	return 0;
}

static inline void dsi_esd_recovery_state_clear(struct dsi_esd *esd) { }

static inline void dsi_esd_ctrl(struct dsi_display *display, bool enable) { }

static inline int dsi_esd_init(struct dsi_display *display, struct device_node *np)
{
	return 0;
}

static inline void dsi_esd_deinit(struct dsi_display *display) { }

#endif /* CONFIG_XRING_DPU_DSI_ESD */

#endif /* _DSI_ESD_H_ */
