/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef DWMAC_IPC_H
#define DWMAC_IPC_H

#include <linux/types.h>

struct xr_eth_ipc;

#define ETH_IPC_DEFAULT_TIMEOUT 300 /* ms */

/* ETH IPC message IDs — must match ADSP side */
enum xr_eth_ap_msg_id {
	XR_ETH_AP_MSG_ID_LINK_STATUS = 0x0,
	XR_ETH_AP_MSG_ID_MAX,
};

int xr_eth_ipc_init(struct device *dev);
void xr_eth_ipc_exit(void);
int xr_eth_ipc_send_msg_wait_ack(void *msg, unsigned int len,
				 unsigned long timeout);

#endif /* DWMAC_IPC_H */
