/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 */

#ifndef __SPMI_CONTROLLER_H__
#define __SPMI_CONTROLLER_H__
#include <linux/err.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/irqchip/chained_irq.h>
#include <linux/irqdomain.h>
#include <linux/irq.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/spmi.h>
#include <linux/delay.h>
#include <dt-bindings/xring/platform-specific/spmi_per.h>
#include <dt-bindings/xring/platform-specific/pmic/top_reg.h>
/*
 * SPMI register addr
 */
#define SPMI_CHANNEL_OFFSET               0x20
#define SPMI_APB_SPMI_CMD_BASE_ADDR       SPMI_PER_APB_BURST0_ENTRY
#define SPMI_APB_SPMI_RDATA0_BASE_ADDR    SPMI_PER_BURST0_DATA0
#define SPMI_APB_SPMI_WDATA0_BASE_ADDR    SPMI_APB_SPMI_RDATA0_BASE_ADDR

/*
 * SPMI cmd register
 */
#define SPMI_APB_SPMI_CMD_EN                   BIT(31)
#define SPMI_APB_SPMI_CMD_SLAVEID_OFFSET       24
#define SPMI_APB_SPMI_CMD_SLAVE_ADDR_OFFSET    8
#define SPMI_APB_SPMI_CMD_TYPE_OFFSET          0
/*
 * SPMI status register
 */
#define SPMI_APB_TRANS_DONE    BIT(29)
#define SPMI_APB_TRANS_FAIL    BIT(30)

#define SPMI_CONTROLLER_TIMEOUT_US         1000
#define SPMI_CONTROLLER_WAIT_DONE_US       5
#define SPMI_CONTROLLER_MAX_TRANS_BYTES    16
#define SPMI_PER_DATAREG_BYTE              4

#define PMIC_LEVEL1_INT_COUNT            2
#define SPMI_SLAVEID                     0xf
#define PMIC_INTERRUPT_BASE_ADDR         TOP_REG_PMIC_LVL2INT_O1_IRQ_INT_RAW
#define PMIC_LEVEL1_INT_STATUS_ADDR(N)   (TOP_REG_PMIC_LVL1INT_1_SIRQ_INT_MASK + N * 2 + 1)
#define PMIC_LEVEL1_INT_MASK_ADDR(N)     (TOP_REG_PMIC_LVL1INT_1_SIRQ_INT_MASK + N * 2)
#define PMIC_LEVEL2_INT_STATUS_ADDR(N)   (PMIC_INTERRUPT_BASE_ADDR + N * 4 + 3)
#define PMIC_LEVEL2_INT_MASK_ADDR(N)     (PMIC_INTERRUPT_BASE_ADDR + N * 4 + 2)
#define PMIC_LEVEL2_INT_RAW_ADDR(N)      (PMIC_INTERRUPT_BASE_ADDR + N * 4)
#define POWER_KEY_RISING_EDGE 0x01
#define POWER_KEY_FALLING_EDGE 0x02
#define POWER_KEY_RISING_FALLING_EDGE 0x3

#define spec_to_hwirq(slave_id, first_irq_id, second_irq_id) \
	((((slave_id)     & 0xF)  << 8) | \
	(((first_irq_id)  & 0xF)  << 4) | \
	(((second_irq_id) & 0x7)  << 0))

#define hwirq_to_sid(hwirq)         (((hwirq) >> 8) & 0xF)
#define hwirq_to_first_irq(hwirq)   (((hwirq) >> 4) & 0xF)
#define hwirq_to_second_irq(hwirq)  (((hwirq) >> 0) & 0x7)

struct spmi_controller_dev;

void pmic_chained_irq(struct irq_desc *desc);
void xr_irq_mask(struct irq_data *d);
void xr_irq_unmask(struct irq_data *d);
void pmic_int_init(struct spmi_controller_dev *spmi_controller);
int xr_irq_domain_translate(struct irq_domain *d, struct irq_fwspec *fwspec,
	unsigned long *out_hwirq, unsigned int *out_type);
void cleanup_irq(struct spmi_controller_dev *spmi_controller,
	u8 first_irq_id, u8 second_irq_id);
#endif

