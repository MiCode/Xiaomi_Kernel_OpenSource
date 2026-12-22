/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef __FIRQ_PRIVATE_H__
#define __FIRQ_PRIVATE_H__
#include <soc/xring/sensorhub/firq.h>

struct firq_shmem_block_s {
	uint32_t write_seq_num;
	uint32_t data_len;
	uint32_t data_addr;
	uint32_t read_seq_num;
};

struct firq_chan_s {
	int channel;
	uint32_t data_len;
	uint32_t data_addr;
	struct firq_shmem_block_s *firq_shmem_block;
	firq_recv_callback_t recv_callback;
	firq_irq_callback_t irq_callback;
	struct work_struct work;
};

struct firq_dev_s {
	int channel_num;
	uint32_t firq_trigger_reg;
	void __iomem	*base;
	struct firq_chan_s *devs;
	struct workqueue_struct *wq;
};

#define FIRQ_SHMEM_SIZE sizeof(struct firq_shmem_block_s)

void firq_intr_clear(void __iomem *base, uint32_t trigger_reg, int chan);
void firq_recv_message_worker(struct work_struct *work);
int firq_cb_register(struct firq_dev_s *firq_dev_chans, int chan, firq_recv_callback_t recv_callback);
int firq_cb_unregister(struct firq_dev_s *firq_dev_chans, int chan);

#endif /* __FIRQ_PRIVATE_H__ */
