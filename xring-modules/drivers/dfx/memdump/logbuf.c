// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: memory dump driver
 */

#include <linux/init.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/err.h>
#include <linux/printk.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/io.h>
#include <linux/slab.h>
#include <linux/arm-smccc.h>
#include <trace/hooks/logbuf.h>
#include <kernel/printk/printk_ringbuffer.h>

/* platform include */
#include "dt-bindings/xring/platform-specific/dfx_memory_layout.h"
#include "dt-bindings/xring/platform-specific/mntn/mdr_public_if.h"

/* public include */
#include "soc/xring/logbuf.h"

/* internel include */
#include "mdump.h"

static void *g_mem_addr;
static char *g_logbuf_addr;
static size_t g_logbuf_size;

#if IS_ENABLED(CONFIG_XRING_MDR_LOGBUF_GUARDER)
static void __iomem *s_guarder_addr;
#endif

u64 get_logbuf_addr(void)
{
	return (u64)g_logbuf_addr;
}

size_t get_logbuf_size(void)
{
	return g_logbuf_size;
}

static void android_vh_logbuf_handler(void *unused, struct printk_ringbuffer *rb,
		struct printk_record *r)
{
	u64 phys_addr;

	if (g_logbuf_addr)
		return;

	if (!rb->text_data_ring.data) {
		pr_err("logbuf addr is null\n");
		return;
	}

	g_logbuf_addr = rb->text_data_ring.data;
	g_logbuf_size = _DATA_SIZE(rb->text_data_ring.size_bits);
	phys_addr = virt_to_phys(g_logbuf_addr);
	if (!phys_addr) {
		pr_err("Unable to get phy address\n");
		return;
	}

	memcpy(g_mem_addr, &phys_addr, sizeof(phys_addr));

#if IS_ENABLED(CONFIG_XRING_MDR_LOGBUF_GUARDER)
	if (s_guarder_addr) {
		writel(DFX_MEM_GUARDER_MAGIC, s_guarder_addr);
		pr_info("write logbuf guarder magic");
	}
#endif
}

int memdump_logbuf_init(void)
{
	int ret;

	g_mem_addr = get_memdump_vaddr();

#if IS_ENABLED(CONFIG_XRING_MDR_LOGBUF_GUARDER)
	s_guarder_addr = memremap(DFX_MEM_VALID_MAGIC_ADDR, DFX_MEM_VALID_MAGIC_SIZE, MEMREMAP_WB);
	if (!s_guarder_addr)
		pr_err("logbuf guarder memremap fail\n");
#endif

	ret = register_trace_android_vh_logbuf(android_vh_logbuf_handler, NULL);
	if (ret) {
		pr_err("register_trace_android_vh_logbuf failed (ret=%d)\n", ret);
		return ret;
	}

	return 0;
}

void memdump_logbuf_deinit(void)
{
	unregister_trace_android_vh_logbuf(android_vh_logbuf_handler, NULL);

	if (g_mem_addr)
		g_mem_addr = NULL;

	if (g_logbuf_addr)
		g_logbuf_addr = NULL;

#if IS_ENABLED(CONFIG_XRING_MDR_LOGBUF_GUARDER)
	if (s_guarder_addr) {
		memunmap(s_guarder_addr);
		s_guarder_addr = NULL;
	}
#endif
}
