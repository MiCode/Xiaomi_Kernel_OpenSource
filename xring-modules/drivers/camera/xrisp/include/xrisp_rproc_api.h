/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRING_RPROC_API_H
#define XRING_RPROC_API_H
#include <linux/kernel.h>

typedef void (*callback_func_t)(void *priv, void *msg);

enum xrisp_rproc_msg_type {
	XRISP_RPROC_MSG_INVALED = 0,
	XRISP_RPROC_MSG_BOOT_DONE,
	XRISP_RPROC_MSG_BOOT_FAIL,
	XRISP_RPROC_MSG_KICK,
	XRISP_RPROC_SET_MUP_REGION,
	XRISP_RPROC_SET_MUP_REGION_DONE,
	XRISP_RPROC_SET_WFI,
	XRISP_RPROC_TIME_SYNC,
	XRISP_RPROC_MSG_MAX
};

struct xrisp_rproc_ctx_data {
	int ctx_id;
	atomic_t power_count;
};

extern bool shutdown_on_release;

int xrisp_rproc_boot(int scene);
int xrisp_rproc_shutdown(void);

int xrisp_isp_power_up(struct xrisp_power_up *powerup_set);
int xrisp_isp_power_down(void);

int xrisp_rproc_ioctl(void *cmd, struct xrisp_rproc_ctx_data *data);

int xrisp_rproc_state_get(void);
bool xrisp_rproc_is_running(void);

int xrisp_rproc_mbox_send_sync(unsigned int *tx_buffer, unsigned int len);
int xrisp_rproc_ipcc_msg_send_sync(unsigned int *tx_buffer, unsigned int len);
void xrisp_rproc_msg_register(enum xrisp_rproc_msg_type msg_type,
			     callback_func_t callback, void *priv);
void xrisp_rproc_msg_unregister(enum xrisp_rproc_msg_type msg_type);

void xrisp_rproc_rpmsg_complete(void);
int xrisp_rpmsg_wait_complete(uint32_t times);

bool xrisp_rproc_mpu_avail(void);
void xrisp_rproc_mpu_lock(void);
void xrisp_rproc_mpu_unlock(void);
int xrisp_register_rproc_mpu_ops(void *priv, int (*start)(void *priv),
			      void (*stop)(void *priv, bool crashed));
int xrisp_unregister_rproc_mpu_ops(void);

int xrisp_mcu_set_rate(int rate);

#endif /* XRING_RPROC_API_H */
