/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef __DW_WDT__
#define __DW_WDT__

#include <linux/watchdog.h>

#define WDOG_CONTROL_REG_WDT_EN_MASK	0x01
#define WDOG_CONTROL_REG_RESP_MODE_MASK	0x02
#define WDOG_COUNTER_RESTART_KICK_VALUE	0x76
#define WDT_TORR_MASK	0xf0
#define WDOG_PAUSE	1
#define PAUSE_MASK	0xffff0000
#define WDOG_UNPAUSE	0
#define WDOG_MASK	0
#define WDOG_MASK_VALUE	0xffbf
#define WDOG_UNMASK	1
#define WDOG_UNMASK_SHIFT	6
#define PERI_CRG_SIZE	0x200
#define WDOG_COMP_ENABLE	0
#define RESET	0
#define NORESET	1
#define CPU0	0
#define CPU1	1
#define TIME_STR_LEN	16

#define to_dw_wdt(wdd)    container_of(wdd, struct dw_wdt, wdd)

enum dw_wdt_rmod {
	DW_WDT_RMOD_RESET = 1,
	DW_WDT_RMOD_IRQ = 2
};

enum dw_wdt_timeout {
	C256 = 0,
	C512,
	C1K,
	C2K,
	C4K,
	C8K,
	C16K,
	C32K,
	C64K,
	C128K,
	C256K,
	C512K,
	C1M,
	C2M,
	C4M,
	C8M
};

enum wdt_irq_status {
	WDT_IRQ_HANDLER_STEP1 = 1,
	WDT_IRQ_HANDLER_STEP2 = 2,
	WDT_IRQ_HANDLER_STEP3 = 3
};

struct dw_wdt {
	void __iomem	*regs;
	void __iomem	*wdt_pause;
	void __iomem	*peri_crg_base;
	struct device	*dev;
	u32	pctrl_wdt_debug;
	u32	peri_crg_reg;
	u32	clk_mask;
	u32	rst_mask;
	u32	clk_set;
	u32	clk_clr;
	u32	rst_set;
	u32	rst_clr;
	u32	top_time;
	u32	top_init_time;
	u32	restart_time;
	struct clk	*tclk;
	struct clk	*pclk;
	enum dw_wdt_rmod	rmod;
	struct watchdog_device	wdd;
	struct delayed_work	wdt_delay_wq;
	struct workqueue_struct *wdt_wq;
};

int dw_wdt_set_timeout_ctl(unsigned int timeout);
int dw_wdt_update_mode_ctl(enum dw_wdt_rmod rmod);
int dw_wdt_top_init(u32 timeout);
int dw_wdt_pause(u32 val);
int dw_wdt_rst_set(u32 val);
u32 dw_wdt_ccvr(void);

void dw_wdt_start_ctl(void);
void dw_wdt_clear_irq(void);
int dw_wdt_reset_crg(u32 reset_val);
void show_state_filter_wdt(unsigned long state_filter);

#endif
