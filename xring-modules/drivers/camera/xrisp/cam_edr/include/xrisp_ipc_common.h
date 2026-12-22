/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __XRING_EDR_IPC_H__
#define __XRING_EDR_IPC_H__

extern atomic_t ramlog_init_done;

void edr_ipc_rcv(void);
void edr_ipc_exit(void);
int edr_ipc_send(void *data, unsigned int len, int flag);

#endif
