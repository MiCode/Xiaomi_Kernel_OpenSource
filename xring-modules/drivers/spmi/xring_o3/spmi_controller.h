/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 */

#ifndef __SPMI_CONTROLLER_H__
#define __SPMI_CONTROLLER_H__
#include <linux/bitmap.h>
#include <linux/delay.h>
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
#include <dt-bindings/xring/platform-specific/spmi_per.h>
#include <dt-bindings/xring/platform-specific/pmic/top_reg.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/pmic/rtc_ctrl.h>
#include <dt-bindings/xring/platform-specific/pmic/vr_ctrl.h>
#include <dt-bindings/xring/platform-specific/pmic/pmic_ctrl.h>
#include <dt-bindings/xring/platform-specific/pmic/coul2_ctrl.h>
#include <dt-bindings/xring/platform-specific/pmic/coul1_ctrl.h>
#include <dt-bindings/xring/platform-specific/pmic/auxadc_ctrl.h>
#include <dt-bindings/xring/platform-specific/pmic/otp_ctrl.h>

/*
 * SPMI register addr
 */
#define SPMI_CHANNEL_OFFSET               0x200
#define SPMI_APB_SPMI_CMD_BASE_ADDR       SPMI_PER_APB_BURST0_INFOR0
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

#define PMIC_LVL1_INT_COUNT               1
#define SPMI_SLAVEID                      0xf
#define PMIC_INTERRUPT_BASE_ADDR          0x1300

/*
 * SPMI Interupte
 */
#define PMIC_LVL3_INT_STATUS      TOP_REG_PMIC_INT3LVL_INT_STATUS
#define NO_LVL2_INT_STATUS_ADDR    0

#define OTP_LVL2_NUM               1
#define AUXADC_LVL2_NUM            1
#define RTC_LVL2_NUM               1
#define COUL1_LVL2_NUM             1
#define COUL2_LVL2_NUM             1
#define PCTRL_LVL2_NUM             9
#define VR_LVL2_NUM                2
#define SPMI_LVL2_NUM              2

#define OTP_LVL1_INT_BASE_ADDR        OTP_CTRL_INTR_INT_RAW
#define AUXADC_LVL1_INT_BASE_ADDR     AUXADC_CTRL_INT_INT_RAW
#define RTC_LVL1_INT_BASE_ADDR        RTC_CTRL_RTC_INT_INT_RAW
#define COUL1_LVL1_INT_BASE_ADDR      COUL1_CTRL_INT_INT_RAW
#define COUL2_LVL1_INT_BASE_ADDR      COUL2_CTRL_INT_INT_RAW
#define PCTRL_LVL2_INT_STATUS_ADDR    PMIC_CTRL_PCTRL_INT2LVL_1_INT_STATUS
#define PCTRL_LVL1_INT_BASE_ADDR      PMIC_CTRL_PCTRL_INT1LVL_1_INT_RAW
#define VR_LVL2_INT_STATUS_ADDR       VR_CTRL_VRCTRL_INT2LVL_1_INT_STATUS
#define VR_LVL1_INT_BASE_ADDR         VR_CTRL_VRCTRL_INT1LVL_1_INT_RAW
#define SPMI_LVL2_INT_STATUS_ADDR     TOP_REG_SPMI_INT2LVL_1_INT_STATUS
#define SPMI_LVL1_INT_BASE_ADDR       TOP_REG_SPMI_INT1LVL_1_INT_RAW

#define MPMIC_LVL1_INT_RAW(base, second_irq)        ((base) + (second_irq) * 4)
#define MPMIC_LVL1_INT_MASK(base, second_irq)       ((base) + (second_irq) * 4 + 2)
#define MPMIC_LVL1_INT_STATUS(base, second_irq)     ((base) + (second_irq) * 4 + 3)

#define spec_to_hwirq(slave_id, first_irq_id, second_irq_id, third_irq_id) \
	((((slave_id)     & 0xF)  << 12) | \
	(((first_irq_id)  & 0xF)  << 8) | \
	(((second_irq_id) & 0xF)  << 4) | \
	(((third_irq_id)  & 0x7)  << 0))

#define hwirq_to_sid(hwirq)         (((hwirq) >> 12) & 0xF)
#define hwirq_to_first_irq(hwirq)   (((hwirq) >> 8) & 0xF)
#define hwirq_to_second_irq(hwirq)  (((hwirq) >> 4) & 0xF)
#define hwirq_to_third_irq(hwirq)  (((hwirq) >> 0) & 0x7)

struct pmic_lvl3_irq_map {
	u16		lvl2_num;
	u16		lvl2_status_reg;
	u16		lvl1_base;
};

struct spmi_controller_dev;

void pmic_chained_irq(struct irq_desc *desc);
void xr_irq_mask(struct irq_data *d);
void xr_irq_unmask(struct irq_data *d);
void pmic_int_init(struct spmi_controller_dev *spmi_controller);
int xr_irq_domain_translate(struct irq_domain *d, struct irq_fwspec *fwspec,
	unsigned long *out_hwirq, unsigned int *out_type);

#endif

