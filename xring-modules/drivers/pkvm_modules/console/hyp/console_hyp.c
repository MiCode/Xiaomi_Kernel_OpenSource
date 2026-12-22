// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 * Description: pKVM console hyp driver
 * Modify time: 2025-07-09
 */
#include <asm/alternative-macros.h>
#include <asm/barrier.h>
#include <asm/kvm_mmu.h>
#include <asm/kvm_pkvm_module.h>
#include <asm/io.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/dfx_memory_layout.h>
#include <dt-bindings/xring/platform-specific/xhee_memory_def.h>
#include <dt-bindings/xring/platform-specific/xr_uart_ap_ctrl.h>

#include "console_hyp.h"

#define CHAR_MAX             0x7F

#define DW_UART_BASE         ACPU_PERI_UART5          /* DW_UART base */
#define DW_UART_SIZE         ACPU_PERI_UART5_SIZE     /* dw uart size */

#define UART_THR_INCR        0                        /* (DLAB =0) Transmit Holding Register */
#define UART_LSR_INCR        5                        /* Line Status Register */
#define UART_LSR_TEMT        (1 << 6)                 /* Bit 6:  Transmitter Empty */
#define CONFIG_16550_REGINCR 4
#define UART_THR             (CONFIG_16550_REGINCR * UART_THR_INCR)
#define UART_LSR             (CONFIG_16550_REGINCR * UART_LSR_INCR)

static unsigned long uart_addr;
static unsigned long log_addr;
static unsigned long log_buff_addr;
static unsigned long log_buff_offset;
static bool is_uart_usable;

static inline unsigned int __hyp_readw(void *ioaddr)
{
	unsigned int val;

	asm volatile("ldr %w0, [%1]" : "=r" (val) : "r" (ioaddr));
	return val;
}

static inline void __hyp_writew(unsigned int val, void *ioaddr)
{
	asm volatile("str %w0, [%1]" : : "r" (val), "r" (ioaddr));
}

/* single character transmit */
static void uart_transmit(char ch)
{
	void *base = (void *)uart_addr;

	while (!(__hyp_readw(base + UART_LSR) & UART_LSR_TEMT))
		;
	__hyp_writew(ch, base + UART_THR);
}

static inline void save_wroffset(void)
{
	*(unsigned long *)(log_addr + XHEE_LOG_WROFFSET_OFFSET) = log_buff_offset;
}

/* single character write to logbuffer */
static void log_transmit(char ch)
{
	char *dest = (char *)(log_buff_addr + log_buff_offset);

	*dest = ch;
	log_buff_offset = (log_buff_offset + 1) % XHEE_LOG_BUFFER_SIZE;
	save_wroffset();
}

static void dw_hyp_putc(char ch)
{
	if (ch > CHAR_MAX)
		return;

	log_transmit(ch);

	if (!is_uart_usable)
		return;

	if (ch == '\n')
		uart_transmit('\r');
	uart_transmit(ch);
}

static int uart_ctrl_set(const struct pkvm_module_ops *ops)
{
	unsigned long ctrl_base_addr, uart_ctrl_addr;
	unsigned int sctrl;
	int ret;

	ret = ops->create_private_mapping(ACPU_ACTRL_UART_AP_CTRL_USEC_ADDR & PAGE_MASK,
				DW_UART_SIZE, PAGE_HYP_DEVICE, &ctrl_base_addr);
	if (ret)
		return ret;

	/* enable uart */
	uart_ctrl_addr = ctrl_base_addr + (ACPU_ACTRL_UART_AP_CTRL_USEC_ADDR & ~PAGE_MASK);
	sctrl = __hyp_readw((void *)uart_ctrl_addr);
	if (uart_output_is_enabled(ACPU_UART_SYSTEM_HYP, sctrl))
		is_uart_usable = true;
	else
		is_uart_usable = false;

	return 0;
}

int console_hyp_init(const struct pkvm_module_ops *ops)
{
	int ret;
	unsigned long *val = NULL;

	uart_ctrl_set(ops);

	ret = ops->create_private_mapping(DW_UART_BASE, DW_UART_SIZE, PAGE_HYP_DEVICE, &uart_addr);
	if (ret)
		return ret;

	ret = ops->create_private_mapping(DFX_MEM_XHEE_LOG_ADDR, DFX_MEM_XHEE_LOG_SIZE, PAGE_HYP_DEVICE, &log_addr);
	if (ret)
		return ret;

	for (log_buff_offset = 0; log_buff_offset < DFX_MEM_XHEE_LOG_SIZE; log_buff_offset += sizeof(*val)) {
		val = (unsigned long *)(log_addr + log_buff_offset);
		*val = 0;
	}
	log_buff_addr = log_addr + XHEE_LOG_BUFFER_HEAD_SIZE;
	log_buff_offset = 0;
	save_wroffset();

	ret = ops->register_serial_driver(dw_hyp_putc);
	if (ret)
		return ret;

	return 0;
}
