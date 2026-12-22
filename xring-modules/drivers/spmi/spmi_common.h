/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef __SPMI_COMMMON_H__
#define __SPMI_COMMMON_H__


#if IS_ENABLED(CONFIG_XRING_SPMI_O1)
#include "xring_o1/spmi_controller.h"
#endif

#if IS_ENABLED(CONFIG_XRING_SPMI_O3)
#include "xring_o3/spmi_controller.h"
#endif

struct spmi_controller_dev {
	struct device          *dev;
	void __iomem           *base;
	struct spmi_controller *controller;
	struct irq_domain      *domain;
	spinlock_t lock;
	spinlock_t irq_lock;
	u32        channel;
	int        irq;
	bool       spmi_stub;
};

int spmi_read_cmd(struct spmi_controller *ctrl,
			u8 opc, u8 slave_id, u16 slave_addr, u8 *__buf, size_t bc);
int spmi_write_cmd(struct spmi_controller *ctrl,
			u8 opc, u8 slave_id, u16 slave_addr, const u8 *__buf, size_t bc);
void read_pmic_int_reg(struct irq_data *d, u16 reg, void *buf, size_t len);
void write_pmic_int_reg(struct irq_data *d, u16 reg, void *buf, size_t len);
#endif
