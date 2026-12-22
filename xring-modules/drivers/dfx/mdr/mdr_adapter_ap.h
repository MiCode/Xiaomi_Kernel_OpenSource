/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef __MDR_ADAPTER_AP_H__
#define __MDR_ADAPTER_AP_H__

#define MDR_CONSOLE_LOGLEVEL_DEFAULT 7
#define MDR_COMMON_CALLBACK 0x1ull
#define LPM3_ADDR_SHIFT 26
#define LPM3_NMI_SIZE	0x100
#define ACPU_WDT_FIQ	"acpu wdt fiq"

int mdr_ap_adapter_init(void);
int mdr_ap_panic_notify(struct notifier_block *nb, unsigned long event, void *buf);
int mdr_ap_die_notify(struct notifier_block *nb, unsigned long event, void *buf);

#endif
