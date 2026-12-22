// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/idr.h>
#include <linux/slab.h>
#include <linux/platform_device.h>
#include <linux/list.h>
#include <linux/delay.h>

#include "xr-audio-log.h"
#include "xr-audio-test.h"
#include "xr-audio-memory.h"

struct test_flag t_flag;

static struct test_flag test_item_table[] = {
	{.id = T_P_IPC_ID, .name = "peri ipc test"},
	{.id = T_PV_IPC_ID, .name = "peri virt ipc test"},
	{.id = T_MEM_ID, .name = "mem test"},
	{.id = T_ADSP_PON_ID, .name = "adsp poweron test"},
	{.id = T_ADSP_POFF_ID, .name = "adsp poweroff test"},
};

/* ------------------------ ipc test code start --------------------------- */
#include "xr-audio-ipc.h"
#include "xr-audio-tool-core.h"
#include "xr-audio-memory.h"
#include "adsp_boot_driver.h"

static void ipc_fifo_write_test(uint8_t *tx)
{
	int i, len;
	uint16_t val;

	len = CONFIG_IPC_MSG_DATA_LEN - sizeof(struct xring_aud_msg_header);
	for (i = 0; i < len; i++) {
		val = 0x9;
		tx[i] = val++;
	}
}

/* ipc st case async msg send*/
static int xr_audio_ipc_test_async_send(struct audio_ipc_drv_priv *ipc_drv)
{
	struct xring_aud_msg test_msg = {0};
	unsigned int len;
	int ret;

	test_msg.header.scene_id = 0x1;
	test_msg.header.ins_id = 0x2;
	test_msg.header.cmd_id = 0x3;
	test_msg.header.func_id = 0x4;
	test_msg.header.len = CONFIG_IPC_MSG_DATA_LEN;
	test_msg.header.result = 0x7;
	test_msg.header.msg_source = ipc_drv->source_id;
	ipc_fifo_write_test((uint8_t *)&test_msg.data);
	len = CONFIG_IPC_MSG_DATA_LEN;

	ret = ipc_drv->ops->send(ipc_drv, (unsigned int *)&test_msg, len);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "send failed");
		return ret;
	}

	return ret;
}

/* peri ipc st case test: async msg send*/
static int xr_audio_peri_ipc_send(const char __user *ubuf, size_t count)
{
	struct audio_ipc_drv_priv *ipc_drv;
	int ret;

	AUD_LOG_INFO(AUD_COMM, "peri_ipc_test: async send test case");
	ipc_drv = xr_audio_ipc_drv_get(AP_AUDIO_MSG);
	if (!ipc_drv) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver!");
		return -1;
	}

	ret = xr_audio_ipc_test_async_send(ipc_drv);
	AUD_LOG_INFO(AUD_COMM, "peri_ipc_test: async send test case end.");

	return ret;
}

/* aon ipc st case test: async msg send*/
static int xr_audio_aon_ipc_send(const char __user *ubuf, size_t count)
{
	struct audio_ipc_drv_priv *ipc_drv;
	int ret;

	AUD_LOG_INFO(AUD_COMM, "aon_ipc_test: async send test case");
	ipc_drv = xr_audio_ipc_drv_get(AP_AUDIO_TOOL);
	if (!ipc_drv) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver!");
		return -1;
	}

	ret = xr_audio_ipc_test_async_send(ipc_drv);
	AUD_LOG_INFO(AUD_COMM, "aon_ipc_test: async send test case end.");
	return ret;
}

/* peri virt ipc st case test: async msg send*/
static int xr_audio_peri_virt_ipc_send(const char __user *ubuf, size_t count)
{
	struct audio_ipc_drv_priv *ipc_drv;
	int ret;

	AUD_LOG_INFO(AUD_COMM, "peri_virt_ipc_test: async send test case");
	ipc_drv = xr_audio_ipc_drv_get(AP_AUDIO_TO_DSP1);
	if (!ipc_drv) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver!");
		return -1;
	}

	ret = xr_audio_ipc_test_async_send(ipc_drv);
	AUD_LOG_INFO(AUD_COMM, "peri_virt_ipc_test: async send test case end.");
	return ret;
}

static unsigned int force_cnt = 3000;
static unsigned int delay_time = 400;
/* audio ipc force test */
static int xr_audio_ipc_force_cnt_set(const char __user *ubuf, size_t count)
{
	char test_c[32];
	size_t buf_size;
	int ret;

	buf_size = min(count, (sizeof(test_c)-1));
	if (copy_from_user(test_c, ubuf, buf_size))
		return -1;

	AUD_LOG_INFO(AUD_COMM, "test_c:%s.", test_c);

	ret = sscanf(test_c, "ipc_force_cnt %u", &force_cnt);
	if (ret <= 0) {
		AUD_LOG_ERR(AUD_COMM, "invalid input param.");
		return -1;
	}

	AUD_LOG_INFO(AUD_COMM, "ipc force test force_cnt %d.", force_cnt);
	return 0;
}

/* audio ipc force test */
static int xr_audio_ipc_force_test(const char __user *ubuf, size_t count)
{
	struct audio_ipc_drv_priv *ipc_drv1, *ipc_drv2;
	int i, ret1, ret2;

	AUD_LOG_INFO(AUD_COMM, "audio ipc force test start");
	AUD_LOG_INFO(AUD_COMM, "ipc force test force_cnt %d.", force_cnt);

	ipc_drv1 = xr_audio_ipc_drv_get(AP_AUDIO_MSG);
	if (!ipc_drv1) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver!");
		return -1;
	}

	ipc_drv2 = xr_audio_ipc_drv_get(AP_AUDIO_TO_DSP1);
	if (!ipc_drv2) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver!");
		return -1;
	}

	for (i = 0; i < force_cnt; i++) {
		ret1 = xr_audio_ipc_test_async_send(ipc_drv1);
		mdelay(delay_time);
		ret2 = xr_audio_ipc_test_async_send(ipc_drv2);
		mdelay(delay_time);
		if (ret1 || ret2) {
			AUD_LOG_ERR(AUD_COMM, "force test fail, force cnt: %d", force_cnt);
			break;
		}
	}

	AUD_LOG_INFO(AUD_COMM, "audio ipc force test end.");
	return 0;
}

/* audio ipc test: delay time between each msg */
static int xr_audio_ipc_send_delay(const char __user *ubuf, size_t count)
{
	char test_c[32];
	size_t buf_size;
	int ret;

	buf_size = min(count, (sizeof(test_c)-1));
	if (copy_from_user(test_c, ubuf, buf_size))
		return -1;

	AUD_LOG_INFO(AUD_COMM, "test_c:%s.", test_c);

	ret = sscanf(test_c, "ipc_send_delay %u", &delay_time);
	if (ret <= 0) {
		AUD_LOG_ERR(AUD_COMM, "invalid input param.");
		return -1;
	}

	AUD_LOG_INFO(AUD_COMM, "delay %d(ms) between each msg.", delay_time);
	return 0;
}

/* audio ipc auto tests */
static int xr_audio_ipc_test(const char __user *ubuf, size_t count)
{
	int ret1, ret2;

	test_item_table[T_P_IPC_ID].start_flag = 1;
	ret1 = xr_audio_peri_ipc_send(ubuf, count);
	if (!ret1)
		test_item_table[T_P_IPC_ID].pass_flag = 1;
	else
		test_item_table[T_P_IPC_ID].pass_flag = 0;

	mdelay(delay_time);
	test_item_table[T_PV_IPC_ID].start_flag = 1;
	ret2 = xr_audio_peri_virt_ipc_send(ubuf, count);
	if (!ret2)
		test_item_table[T_PV_IPC_ID].pass_flag = 1;
	else
		test_item_table[T_PV_IPC_ID].pass_flag = 0;

	AUD_LOG_INFO(AUD_COMM, "audio ipc test end.\n.");
	return 0;
}
/* ------------------------ ipc test code end --------------------------- */

/* ------------------------ i2s test code start --------------------------- */

#include "../hw/soc/i2s/xr-i2s-drv.h"

/* i2s cpu mode cb */
static void xr_audio_i2s_test_cb(void *priv)
{
	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);
	static long long count;

	if (count % 20 == 0)
		AUD_LOG_INFO(AUD_COMM, "count=%lld", count);
	count++;

	if ((!i2s_p->regmap) || (!i2s_p->crg_regmap))
		return;

	if ((!i2s_p->ops) || (!i2s_p->ops->read))
		return;

	i2s_p->sample_nums = 320;
	i2s_p->ops->read(i2s_p, NULL, 0, 0);
}

/* i2s dma mode cb */
static void xr_audio_i2s_test_dma_cb(void *priv)
{
	static long long count1;

	if (count1 % 20 == 0)
		AUD_LOG_INFO(AUD_COMM, "count1=%lld", count1);

	count1++;
}

static int xr_audio_i2s_open(const char __user *ubuf, size_t count)
{
	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);
	struct param_type strm_t;
	int ret;

	AUD_LOG_INFO(AUD_COMM, "i2s_test: i2s start test");

	if ((!i2s_p->regmap) || (!i2s_p->crg_regmap))
		return -1;

	if ((!i2s_p->ops) || (!i2s_p->ops->startup) ||
		(!i2s_p->ops->trigger_start))
		return -1;

	/* set strm type */
	strm_t.sample_rate = 32000;
	strm_t.bit_width = 16;
	strm_t.channel_num = 2;

	if (!i2s_p->dma_p->use_dma) {
		ret = i2s_p->ops->startup(xr_audio_i2s_test_cb, (void *)i2s_p);
	} else {
		/* set dma rx mem */
		i2s_p->p_buf_len = 320 * 4;
		i2s_p->r_buf_len = i2s_p->p_buf_len * 10;
		i2s_p->rx_addr = dma_alloc_coherent(i2s_p->dev,
						i2s_p->r_buf_len,
						&i2s_p->fifo_dma_addr,
						GFP_KERNEL);
		AUD_LOG_INFO(AUD_COMM, "i2s_test: fifo_dma_addr: 0x%llx.", i2s_p->fifo_dma_addr);
		ret = i2s_p->ops->startup(xr_audio_i2s_test_dma_cb, (void *)i2s_p);
	}

	AUD_LOG_INFO(AUD_COMM, "i2s_test: i2s start test end.");

	return ret;
}

static int xr_audio_i2s_close(const char __user *ubuf, size_t count)
{
	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);
	int ret;

	AUD_LOG_INFO(AUD_COMM, "i2s_test: i2s stop test");

	if ((!i2s_p->regmap) || (!i2s_p->crg_regmap))
		return -1;

	if ((!i2s_p->ops) || (!i2s_p->ops->shutdown) ||
		(!i2s_p->ops->trigger_stop))
		return -1;

	ret = i2s_p->ops->trigger_stop((void *)i2s_p);

	mdelay(20);

	ret = i2s_p->ops->shutdown((void *)i2s_p);

	if (i2s_p->rx_addr) {
		dma_free_coherent(i2s_p->dev,
				i2s_p->r_buf_len,
				i2s_p->rx_addr,
				i2s_p->fifo_dma_addr);
		i2s_p->rx_addr = NULL;
		i2s_p->fifo_dma_addr = 0;
	}

	AUD_LOG_INFO(AUD_COMM, "i2s_test: i2s stop test end.");

	return ret;
}

static int xr_audio_i2s_dma_open(const char __user *ubuf, size_t count)
{
	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);

	AUD_LOG_INFO(AUD_COMM, "i2s_test: dma enable");

	i2s_p->dma_p->use_dma = 1;

	return 0;
}

static int xr_audio_i2s_dma_close(const char __user *ubuf, size_t count)
{
	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);

	AUD_LOG_INFO(AUD_COMM, "i2s_test: dma disable");

	i2s_p->dma_p->use_dma = 0;

	return 0;
}

static int xr_audio_i2s_trigger(const char __user *ubuf, size_t count)
{
	struct i2s_drv_priv *i2s_p = i2s_drv_get(AP_MI2S16);
	int ret;

	AUD_LOG_INFO(AUD_COMM, "i2s_test: trigger enable");

	if ((!i2s_p->regmap) || (!i2s_p->crg_regmap))
		return -1;

	ret = i2s_p->ops->trigger_start((void *)i2s_p);

	return ret;
}
/* ------------------------ i2s test code end --------------------------- */

/* ------------------------ audio mem test code start --------------------------- */
static int xr_audio_mem_test(const char __user *ubuf, size_t count)
{
	int ret;
	int memid, size;
	char kbuf[20];
	char *vaddr = NULL;
	dma_addr_t paddr = 0;
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();

	memset(kbuf, 0, sizeof(kbuf));
	if (count > 16 || copy_from_user(kbuf, ubuf, count))
		return -EFAULT;

	ret = sscanf(kbuf, "mem_test %d %d", &memid, &size);
	if (ret != 2) {
		AUD_LOG_ERR(AUD_COMM, "Invalid input");
		return -EINVAL;
	}

	if (size == 0) {
		test_item_table[T_MEM_ID].start_flag = 0;
		AUD_LOG_ERR(AUD_COMM, "size=%d ----***stop test****----", size);
		return count;
	}

	test_item_table[T_MEM_ID].start_flag = 1;
	size *= 1024;
	vaddr = xr_audio_memory_alloc(memid, drvdata->dev, &paddr, size);

	if (vaddr == NULL || paddr == 0) {
		AUD_LOG_ERR(AUD_COMM, "memid=%d size=%d alloc err", memid, size);
		test_item_table[T_MEM_ID].pass_flag = 0;
		return -EFAULT;
	}

	test_item_table[T_MEM_ID].pass_flag = 1;

	AUD_LOG_DBG(AUD_COMM, "memid=%d size=%d paddr=0x%llx, vaddr=0x%llx", memid, size, paddr, (uint64_t)vaddr);

	xr_audio_memory_free(memid, drvdata->dev, size, vaddr, paddr);

	return count;
}
/* ------------------------ audio mem test code end --------------------------- */

/* ------------------------ adsp power test code start --------------------------- */
static int xr_audio_adsp_poweron_test(const char __user *ubuf, size_t count)
{
	int ret = 0;

	AUD_LOG_INFO(AUD_COMM, "audio adsp poweron test start.\n.");
	test_item_table[T_ADSP_PON_ID].start_flag = 1;

	ret = adsp_poweron();
	if (ret < 0) {
		test_item_table[T_ADSP_PON_ID].pass_flag = 0;
		AUD_LOG_ERR(AUD_COMM, "adsp poweron failed");
	}

	test_item_table[T_ADSP_PON_ID].pass_flag = 1;
	AUD_LOG_INFO(AUD_COMM, "audio adsp poweron test end.\n.");
	return ret;
}

static int xr_audio_adsp_poweroff_test(const char __user *ubuf, size_t count)
{
	int ret = 0;

	AUD_LOG_INFO(AUD_COMM, "audio adsp poweroff test start.\n.");
	test_item_table[T_ADSP_POFF_ID].start_flag = 1;

	ret = adsp_poweroff();
	if (ret < 0) {
		test_item_table[T_ADSP_POFF_ID].pass_flag = 0;
		AUD_LOG_ERR(AUD_COMM, "adsp poweroff failed");
	}

	test_item_table[T_ADSP_POFF_ID].pass_flag = 1;
	AUD_LOG_INFO(AUD_COMM, "audio adsp poweroff test end.\n.");
	return ret;
}
/* ------------------------ adsp power test code end --------------------------- */

static struct audio_drv_case drv_test_case_table[] = {
	/* audio ipc test case start */
	{.test_cmd = "ipc_peri_send", .handler = xr_audio_peri_ipc_send},
	{.test_cmd = "ipc_aon_send", .handler = xr_audio_aon_ipc_send},
	{.test_cmd = "ipc_peri_v_send", .handler = xr_audio_peri_virt_ipc_send},
	{.test_cmd = "ipc_force_cnt", .handler = xr_audio_ipc_force_cnt_set},
	{.test_cmd = "ipc_force", .handler = xr_audio_ipc_force_test},
	{.test_cmd = "ipc_send_delay", .handler = xr_audio_ipc_send_delay},
	{.test_cmd = "ipc_test", .handler = xr_audio_ipc_test},
	/* audio ipc test case end */

	/* audio i2s test case start */
	{.test_cmd = "i2s16_o", .handler = xr_audio_i2s_open},
	{.test_cmd = "i2s16_c", .handler = xr_audio_i2s_close},
	{.test_cmd = "i2s16_dma_o", .handler = xr_audio_i2s_dma_open},
	{.test_cmd = "i2s16_dma_c", .handler = xr_audio_i2s_dma_close},
	{.test_cmd = "i2s16_trig", .handler = xr_audio_i2s_trigger},
	/* audio i2s test case end */

	/* audio memory alloc/free test case start */
	{.test_cmd = "mem_test", .handler = xr_audio_mem_test},
	/* audio memory alloc/free test case end */

	/* adsp power test case start */
	{.test_cmd = "adsp_poweron", .handler = xr_audio_adsp_poweron_test},
	{.test_cmd = "adsp_poweroff", .handler = xr_audio_adsp_poweroff_test},
	/* adsp power test case end */
};

/* ------------------------ audio test driver init --------------------------- */

ssize_t audio_drv_test_result_show(void **buf)
{
	int table_size, i, written;
	size_t capacity, buf_size = 0;
	char *test_result;

	if (*buf != NULL) {
		kfree(*buf);
		*buf = NULL;
	}

	table_size = sizeof(test_item_table) / sizeof(struct test_flag);
	capacity = ITEM_NAME_SIZE * table_size;

	*buf = kzalloc(capacity, GFP_KERNEL);
	if (*buf == NULL) {
		AUD_LOG_ERR(AUD_COMM, "Memory allocation failed.");
		return buf_size;
	}

	test_result = (char *)*buf;
	for (i = 0; i < table_size; i++) {
		if (capacity > 0 && test_item_table[i].start_flag) {
			written = snprintf(test_result, capacity, "%s: %s\n",
				test_item_table[i].name,
				test_item_table[i].pass_flag ? "pass" : "fail");
			AUD_LOG_DBG(AUD_COMM, "written: %d.", written);
			if (written < 0) {
				AUD_LOG_ERR(AUD_COMM, "Format error.");
				return 0;
			}
			test_result += written;
			capacity -= written;
			buf_size += written;

			test_item_table[i].start_flag = 0;
		}
	}

	return buf_size;
}

struct audio_drv_test_list {
	struct list_head test_list;
	struct audio_drv_case node;
};

static LIST_HEAD(aud_drv_test_list);

static void audio_drv_test_list_add(struct audio_drv_case *drv_case)
{
	struct audio_drv_test_list *test_node = NULL;

	AUD_LOG_DBG(AUD_COMM, "case cmd: %s.", drv_case->test_cmd);

	test_node = kzalloc(sizeof(struct audio_drv_test_list), GFP_KERNEL);
	if (!test_node) {
		AUD_LOG_ERR(AUD_COMM, "alloc test node failure.");
		return;
	}

	test_node->node.test_cmd = drv_case->test_cmd;
	test_node->node.handler = drv_case->handler;

	list_add_tail(&test_node->test_list, &aud_drv_test_list);
}

int xr_audio_test_handler(const char __user *ubuf, size_t count)
{
	char test_c[32];
	size_t buf_size;
	int ret;
	struct audio_drv_test_list *test_node = NULL;
	struct list_head *ptr, *next;

	if (list_empty(&aud_drv_test_list)) {
		AUD_LOG_INFO(AUD_COMM, "nothing case to test.");
		return count;
	}

	list_for_each_safe(ptr, next, &aud_drv_test_list) {
		test_node = list_entry(ptr, struct audio_drv_test_list, test_list);
		buf_size = min(count, strlen(test_node->node.test_cmd));
		if (copy_from_user(test_c, ubuf, buf_size))
			return -EFAULT;

		if (!strncmp(test_c, test_node->node.test_cmd, strlen(test_node->node.test_cmd))) {
			AUD_LOG_INFO(AUD_COMM, "drv_test match:%s.\n", test_c);
			ret = test_node->node.handler(ubuf, count);
			break;
		}
	}

	return count;
}

int xr_audio_test_init(void)
{
	int table_size, i;

	table_size = sizeof(drv_test_case_table) / sizeof(struct audio_drv_case);
	for (i = 0; i < table_size; i++)
		audio_drv_test_list_add(&drv_test_case_table[i]);

	AUD_LOG_INFO(AUD_COMM, "init end");

	return 0;
}

void xr_audio_test_exit(void)
{
	struct audio_drv_test_list *test_node = NULL;
	struct list_head *ptr, *next;

	if (list_empty(&aud_drv_test_list))
		return;

	list_for_each_safe(ptr, next, &aud_drv_test_list) {
		test_node = list_entry(ptr, struct audio_drv_test_list, test_list);
		if (test_node) {
			list_del(&test_node->test_list);
			/* free data node resource */
			kfree(test_node);
		}
	}
}

