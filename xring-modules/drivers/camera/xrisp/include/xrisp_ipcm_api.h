/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRING_IPCM_API_H
#define XRING_IPCM_API_H

#include <linux/poll.h>

#define XRISP_DRV_USER_ID (0)
/* ================= Function Pointer Types ================= */
typedef int (*msg_cb)(void *data, unsigned int len);

/* ================= API ================= */
ktime_t xrisp_ipcm_get_ts_us(void);

int xrisp_ipcm_msg_send_from_drv(void *buff, size_t len, uint8_t flags, uint8_t topic);

int xrisp_ipcm_topic_ops_register(uint8_t topic, msg_cb cb);
void xrisp_ipcm_topic_ops_unregister(uint8_t topic);

__poll_t xrisp_ipcm_poll_msg(struct file *file, struct poll_table_struct *wait, uint8_t uid);

int xrisp_ipcm_user_shm_unregister(uint8_t uid);

int xrisp_ipcm_ioctl(void *arg, uint32_t uid);

#endif /* XRING_IPCM_API_H */
