/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef __FIRQ_H__
#define __FIRQ_H__

typedef int(*firq_recv_callback_t) (uint32_t buf_addr, uint32_t buf_size);

int firq_sh_recv_cb_register(int chan, firq_recv_callback_t recv_callback);
int firq_sh_recv_cb_unregister(int chan);

typedef int(*firq_irq_callback_t) (uint32_t buf_addr, uint32_t buf_size);
#ifdef CONFIG_XRING_FIRQ_V2
int firq_sh_irq_cb_register(int chan, firq_irq_callback_t irq_callback);
int firq_sh_irq_cb_unregister(int chan);
#else
static inline int firq_sh_irq_cb_register(int chan, firq_irq_callback_t irq_callback) { return 0; }
static inline int firq_sh_irq_cb_unregister(int chan) { return 0; }
#endif

#endif /* __FIRQ_H__ */
