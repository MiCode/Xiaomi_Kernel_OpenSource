// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include "inc/shub_shm_manager.h"
#include "inc/shub_adt.h"
#include "private_inc/shub_buffer.h"
#include <dt-bindings/xring/common/sensorhub/sensor_framework/app_router_protocol.h>
#include <dt-bindings/xring/platform-specific/sensorhub_ddr_layout.h>
#include <linux/io.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <linux/atomic.h>
#include <linux/string.h>
#include <soc/xring/xr_timestamp.h>

static void __iomem *g_ap_shm_manager_base;
static void __iomem *g_ap_shm_data_base;
static struct xrs_shm_manager __iomem *g_shm_manager;
static int g_shm_tx_initialized = 0;
#define SHM_MAX_RETRY_COUNT  10
#define SHM_INIT_RETRY_COUNT  100
static atomic_t g_shm_read_lock = ATOMIC_INIT(0);

int shm_manager_init(void)
{
	int cnt = 0;

	g_ap_shm_manager_base = ioremap(SHUB_NS_DDR_XRS_SHM_ADDR, SHUB_NS_DDR_XRS_SHM_SIZE);
	if (!g_ap_shm_manager_base)
		return -ENOMEM;

	g_shm_manager = (struct xrs_shm_manager __iomem *)g_ap_shm_manager_base;
	g_ap_shm_data_base = g_ap_shm_manager_base + sizeof(struct xrs_shm_manager);
	while (cnt++ < SHM_INIT_RETRY_COUNT) {
		if (readl(&g_shm_manager->init_flag) == 1)
			g_shm_tx_initialized = 1;
		else
			msleep(20);
	}

	pr_info("shm manager init ret:%d  %u", g_shm_tx_initialized, readl(&g_shm_manager->init_flag));

	return 0;
}

void shm_manager_uninit(void)
{
	iounmap(g_ap_shm_manager_base);
}

bool shub_shm_has_packet(void)
{
	if (!g_shm_tx_initialized || !g_shm_manager) {
		pr_err("shub_shm not init %d", g_shm_tx_initialized);
		return false;
	}

	rmb();
	return (readl(&g_shm_manager->produce_count) > readl(&g_shm_manager->consume_count));
}

int shub_shm_read_packet(void *out_buf, uint32_t out_buf_len, uint32_t *real_out_size)
{
	uint32_t read_offset, write_offset;
	struct shm_data_header shm_data_hdr;
	uint32_t new_offset;
	int ret = 0;

	if (!g_shm_tx_initialized || !g_shm_manager)
		return -ENODEV;

	if (atomic_cmpxchg(&g_shm_read_lock, 0, 1) != 0)
		return -EBUSY;

	rmb();
	read_offset = readl(&g_shm_manager->read_offset);
	write_offset = readl(&g_shm_manager->write_offset);

	if (read_offset == write_offset && readl(&g_shm_manager->produce_count) == readl(&g_shm_manager->consume_count)) {
		ret = -ENODATA;
		goto unlock;
	}

	if (read_offset + sizeof(struct shm_data_header) > g_shm_manager->data_size) {
		writel(0, &g_shm_manager->read_offset);
		wmb();
		read_offset = readl(&g_shm_manager->read_offset);
	}

	memcpy_fromio(&shm_data_hdr, g_ap_shm_data_base + read_offset, sizeof(shm_data_hdr));
	if (shm_data_hdr.magic != SHM_DATA_HEAD_MAGIC) {
		writel(write_offset, &g_shm_manager->read_offset);
		wmb();
		ret = -EIO;
		goto unlock;
	}

	if (shm_data_hdr.length == 0 || shm_data_hdr.flags == LAST_NO_DATA_FLAG) {
		writel(0, &g_shm_manager->read_offset);
		wmb();
		read_offset = readl(&g_shm_manager->read_offset);
		memcpy_fromio(&shm_data_hdr, g_ap_shm_data_base + read_offset, sizeof(shm_data_hdr));
		if (shm_data_hdr.magic != SHM_DATA_HEAD_MAGIC) {
			ret = -EFAULT;
			goto unlock;
		}
	}

	if (shm_data_hdr.length > out_buf_len) {
		ret = -ENOMEM;
		goto unlock;
	}
	shm_data_hdr.is_valid = 0;
	memcpy_fromio(out_buf, g_ap_shm_data_base + read_offset + sizeof(shm_data_hdr),
			shm_data_hdr.length);

	*real_out_size = shm_data_hdr.length;

	new_offset = read_offset + sizeof(shm_data_hdr) + shm_data_hdr.length;
	if (new_offset >= g_shm_manager->data_size)
		new_offset = 0;

	writel(new_offset, &g_shm_manager->read_offset);
	writel(readl(&g_shm_manager->consume_count) + 1, &g_shm_manager->consume_count);
	wmb();

unlock:
	atomic_set(&g_shm_read_lock, 0);

	return ret;
}

int shub_shm_get_manager_info(struct xrs_shm_manager *info)
{
	if (!info)
		return -EINVAL;

	if (!g_shm_tx_initialized || !g_shm_manager) {
		memset(info, 0, sizeof(*info));
		return -ENODEV;
	}

	rmb();

	info->total_size = readl(&g_shm_manager->total_size);
	info->data_size = readl(&g_shm_manager->data_size);
	info->write_offset = readl(&g_shm_manager->write_offset);
	info->read_offset = readl(&g_shm_manager->read_offset);
	info->produce_count = readl(&g_shm_manager->produce_count);
	info->sequence = readl(&g_shm_manager->sequence);
	info->overwrite = readl(&g_shm_manager->overwrite);

	return 0;
}
