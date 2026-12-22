// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)	"[xr_dfx][dmd]:%s:%d " fmt, __func__, __LINE__

#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/io.h>
#include <linux/string.h>
#include <linux/delay.h>
#include <linux/vmalloc.h>
#if IS_ENABLED(CONFIG_XRING_ATF_DMD)
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/arm-smccc.h>
#endif

/* platform include */
#include "dt-bindings/xring/common/mntn/mdr_pub.h"
#include "dt-bindings/xring/common/mntn/dfx_kernel_user.h"
#if IS_ENABLED(CONFIG_XRING_ATF_DMD)
#include "dt-bindings/xring/common/mntn/dmd_common.h"
#include "dt-bindings/xring/common/smc_id/bl31_smc_id.h"
#include "dt-bindings/xring/platform-specific/dfx_memory_layout.h"
#endif

/* public include */
#include "soc/xring/dmd.h"
#include "soc/xring/securelib/securec.h"

/* internel include */

#if IS_ENABLED(CONFIG_XRING_ATF_DMD)
struct atf_dmd_info {
	int irq_line;
	struct atf_dmd_header *atf_dmd_header;
	int error_no[ATF_DMD_DEVICE_MAX_COUNT];
	struct dmd_client *client[ATF_DMD_DEVICE_MAX_COUNT];
	struct workqueue_struct *atf_dmd_wq;
	struct work_struct atf_dmd_work;
};

static struct atf_dmd_dev g_atf_dmd_dev[ATF_DMD_DEVICE_MAX_COUNT] = {
	{
		.dev_id = ATF_DMD_ACPU_RAS_1BIT_ECC,
		.error_no = DMD_ACPU_RAS_1BIT_ECC_ERROR_NO,
		.dev = {
			.name = "acpu_ras",
			.module_name = "cpu",
			.buff_size = ATF_DMD_BUFF_SIZE,
			.fault_level = "WARNING",
		}
	}
};

#ifdef CONFIG_XRING_ATF_DMD_TEST
static struct atf_dmd_info *g_atf_dmd_info;
#endif
#endif

static struct dmd_server g_dmd_server;
static struct delayed_work g_dmd_delay_work;

static void report_event(const struct dmd_client *client)
{
	u32 size = strlen(client->dump_buff);

	if (mdr_send_nl((char *)client->dump_buff, size) < 0)
		dmd_log_err("dmd log send error\n");
}

static void dmd_client_set_idle(struct dmd_client *client)
{
	if (!client) {
		dmd_log_err("client is null\n");
		return;
	}

	client->error_no = 0;
	memset_s(client->dump_buff, client->buff_size, 0, client->buff_size);
	clear_bit(CBUFF_READY_BIT, &client->buff_flag);
	clear_bit(DMD_CLIENT_NOTIFY_BIT, &g_dmd_server.client_flag[client->client_id]);
}

static void dmd_delay_work_fn(struct work_struct *work)
{
	int i;
	struct dmd_client *client = NULL;

	mutex_lock(&g_dmd_server.mtx_lock);

	if (!is_mdr_nlpid_valid()) {
		dmd_log_err("save log process not exist\n");
		queue_delayed_work(system_wq, &g_dmd_delay_work, msecs_to_jiffies(DMD_WORK_DELAY_TIME));
		mutex_unlock(&g_dmd_server.mtx_lock);
		return;
	}

	for (i = 0; i < CLIENT_SIZE; i++) {
		if (test_bit(DMD_CLIENT_VAILD_BIT, &g_dmd_server.client_flag[i])) {
			if ((!test_bit(DMD_CLIENT_NOTIFY_BIT, &g_dmd_server.client_flag[i])))
				continue;

			dmd_log_info("No.%d client name %s flag 0x%lx\n", i,
					g_dmd_server.client_list[i]->client_name,
					g_dmd_server.client_flag[i]);

			client = g_dmd_server.client_list[i];

			report_event(client);
			dmd_log_info("%s finish notify\n", client->client_name);
			dmd_client_set_idle(client);
		}
	}
	mutex_unlock(&g_dmd_server.mtx_lock);
}

static void dmd_client_notify(struct dmd_client *client, int error_no)
{
	int ret;

	if (client) {
		client->error_no = error_no;
		set_bit(CBUFF_READY_BIT, &client->buff_flag);
		set_bit(DMD_CLIENT_NOTIFY_BIT,
				&g_dmd_server.client_flag[client->client_id]);

		ret = queue_delayed_work(system_wq, &g_dmd_delay_work, 0);
		if (!ret)
			dmd_log_err("work was already on the queue.\n");
	}
}

/*
 * This interface can be called at most once in 2s for the same module.
 * LOG_SIZE < 256
 *
 */
int dmd_client_record(struct dmd_client *client, int error_no, const char *fmt, ...)
{
	va_list args;
	int size;
	size_t avail;
	char dmd_log[DMD_MAX_LOG_SIZE];
	char date[DATATIME_MAXLEN];

	if (!client) {
		dmd_log_err("no client to record\n");
		return 0;
	}

	memset_s(dmd_log, DMD_MAX_LOG_SIZE, 0, DMD_MAX_LOG_SIZE);
	memset_s(date, DATATIME_MAXLEN, 0, DATATIME_MAXLEN);

	avail = client->buff_size - 1;

	va_start(args, fmt);
	size = vsnprintf(dmd_log, DMD_MAX_LOG_SIZE, fmt, args);
	va_end(args);

	if (unlikely(size > DMD_MAX_LOG_SIZE)) {
		dmd_log_err("dmd log size error, size: %d!\n", size);
		return -EINVAL;
	}

	size = snprintf(date, DATATIME_MAXLEN - 1, "%s.%04d",
		mdr_get_timestamp(), mdr_get_tick());
	if (unlikely(size > DATATIME_MAXLEN)) {
		dmd_log_err("snprintf size %d!\n", size);
		return -EINVAL;
	}

	size = snprintf(client->dump_buff, avail,
		"Fault_ID[%s:%d], Module[%s], Time[%s], Fault_Level[%s], Data[%s]\n",
		client->client_name, error_no,
		client->module_name,
		date,
		client->fault_level,
		dmd_log);

	if (unlikely(size > avail)) {
		dmd_log_err("dmd dump buff size error, size: %d, avail: %zu!\n", size, avail);
		return -EINVAL;
	}

	dmd_client_notify(client, error_no);

	return size;
}
EXPORT_SYMBOL(dmd_client_record);

/*
 * buff_size < 1024
 * fault_level = CRITICAL/WARNING/INFO
 * clent name len  < 32
 * moudle name len < 32
 *
 */
struct dmd_client *dmd_register_client(struct dmd_dev *dev)
{
	int i;
	int ret;
	int conflict = -1;
	struct dmd_client *ptr = NULL;

	if ((!dev) || (dev->buff_size > DMD_EXTERN_CLIENT_MAX_BUF_SIZE)) {
		dmd_log_err("dmd_dev is NULL or buffer size is too big\n");
		return NULL;
	}

	/*
	 * before add lock , ensure read and write operations
	 * of g_dmd_server are ordered
	 */
	smp_rmb();
	mutex_lock(&g_dmd_server.mtx_lock);

	if (g_dmd_server.client_count >= CLIENT_SIZE) {
		dmd_log_info("clients has full\n");
		goto out;
	}

	ptr = vzalloc(sizeof(*ptr) + dev->buff_size);
	if (!ptr) {
		dmd_log_err("clients malloc fail\n");
		goto out;
	}

	for (i = 0; i < CLIENT_SIZE; i++) {
		if (!test_bit(DMD_CLIENT_VAILD_BIT, &g_dmd_server.client_flag[i]))
			break;

		if (!dev->name) {
			dmd_log_err("Please specify the dmd device name\n");
			vfree(ptr);
			ptr = NULL;
			goto out;
		}

		conflict = strncmp(g_dmd_server.client_list[i]->client_name,
				dev->name,
				CLIENT_NAME_LEN);
		if (!conflict) {
			dmd_log_err("new client %s conflict with No.%d client %s\n",
					dev->name, i,
					g_dmd_server.client_list[i]->client_name);
			break;
		}
	}

	if ((i >= CLIENT_SIZE) || (!conflict)) {
		dmd_log_err("clients register failed, index %d, conflict %d\n",
				i, conflict);
		vfree(ptr);
		ptr = NULL;
		goto out;
	}

	ret = strncpy_s(ptr->client_name, CLIENT_NAME_LEN - 1, dev->name, strlen(dev->name));
	if (ret != 0) {
		dmd_log_err("strncpy client name failed\n");
		vfree(ptr);
		ptr = NULL;
		goto out;
	}

	if (dev->module_name) {
		ret = strncpy_s(ptr->module_name, DMD_MAX_MODULE_NAME_LEN - 1,
				dev->module_name, strlen(dev->module_name));
		if (ret != 0) {
			dmd_log_err("strncpy module name failed\n");
			vfree(ptr);
			ptr = NULL;
			goto out;
		}
	}

	if (dev->fault_level) {
		ret = strncpy_s(ptr->fault_level, DMD_MAX_FAULT_LEVEL - 1,
				dev->fault_level, strlen(dev->fault_level));
		if (ret != 0) {
			dmd_log_err("strncpy fault level failed\n");
			vfree(ptr);
			ptr = NULL;
			goto out;
		}
	}

	ptr->client_id = i;
	ptr->buff_size = dev->buff_size;
	g_dmd_server.client_list[i] = ptr;
	set_bit(DMD_CLIENT_VAILD_BIT, &g_dmd_server.client_flag[i]);
	g_dmd_server.client_count++;
	dmd_log_info("client %s register success\n", ptr->client_name);

	/*
	 * before release lock. ensure read and write operations
	 * of g_dmd_server are ordered
	 */
	smp_wmb();
out:
	mutex_unlock(&g_dmd_server.mtx_lock);
	return ptr;
}
EXPORT_SYMBOL(dmd_register_client);

void dmd_unregister_client(struct dmd_client *dmd_client, struct dmd_dev *dev)
{
	int i;
	int conflict;

	if ((!dmd_client) || (!dev) || (!dev->name)) {
		dmd_log_err("pointer is NULL, please check the parameters\n");
		return;
	}

	mutex_lock(&g_dmd_server.mtx_lock);
	for (i = 0; i < CLIENT_SIZE; i++) {
		/* find the client and free it */
		if (g_dmd_server.client_list[i] == NULL)
			continue;
		conflict = strncmp(g_dmd_server.client_list[i]->client_name,
				dev->name,
				CLIENT_NAME_LEN);
		if (!conflict) {
			__clear_bit(DMD_CLIENT_VAILD_BIT,
					&g_dmd_server.client_flag[i]);
			g_dmd_server.client_list[i] = NULL;
			g_dmd_server.client_count--;
			vfree(dmd_client);
			dmd_client = NULL;
			break;
		}
	}
	mutex_unlock(&g_dmd_server.mtx_lock);
}
EXPORT_SYMBOL(dmd_unregister_client);

#if IS_ENABLED(CONFIG_XRING_ATF_DMD)

#ifdef CONFIG_XRING_ATF_DMD_TEST
void atf_dmd_register_client(struct atf_dmd_dev *dev)
{
	u32 dev_id = dev->dev_id;
	int error_no = dev->error_no;
	struct dmd_dev *dmd_dev = &dev->dev;

	if (g_atf_dmd_info->error_no[dev_id] &&
			g_atf_dmd_info->client[dev_id]) {
		dmd_log_err("atf dmd NO.%u:%s already register\n", dev_id, dmd_dev->name);
		return;
	}

	g_atf_dmd_info->error_no[dev_id] = error_no;
	g_atf_dmd_info->client[dev_id] = dmd_register_client(dmd_dev);
	if (!g_atf_dmd_info->client[dev_id])
		dmd_log_err("atf dmd NO.%u:%s register fail\n", dev_id, dmd_dev->name);
}
EXPORT_SYMBOL(atf_dmd_register_client);
#endif

static void dmd_report_atf_event_done(u32 atf_dev_id)
{
	struct arm_smccc_res res = {0};

	dmd_log_info("atf_dmd No.%u report done\n", atf_dev_id);

	arm_smccc_smc(FID_BL31_MNTN_DMD, atf_dev_id, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		dmd_log_err("smc return fail.\n");
}

static void atf_dmd_work_handler(struct work_struct *work)
{
	int i;

	struct atf_dmd_info *atf_dmd = container_of(work, struct atf_dmd_info, atf_dmd_work);
	struct atf_dmd_header *atf_dmd_header;
	struct dmd_client *client;

	dmd_log_info("atf_dmd work ==>\n");

	if (!atf_dmd) {
		dmd_log_err("atf_dmd is NULL\n");
		return;
	}

	atf_dmd_header = atf_dmd->atf_dmd_header;
	if (!atf_dmd_header) {
		dmd_log_err("atf_dmd_header is NULL\n");
		return;
	}

	for (i = 0; i < ATF_DMD_DEVICE_MAX_COUNT; i++) {
		if (!test_bit(ATF_DMD_DEVICE_STS_NOTIFY_BIT, &atf_dmd_header->device[i].status))
			continue;

		client = atf_dmd->client[i];

		if (!client) {
			dmd_log_err("atf_dmd No.%d client is NULL\n", i);
		} else {
			dmd_log_info("atf dmd No.%d report\n", i);
			dmd_client_record(client, atf_dmd->error_no[i], atf_dmd_header->device[i].dmd_log);
		}

		dmd_report_atf_event_done(i);
	}

	dmd_log_info("atf_dmd work <==\n");
}

static irqreturn_t atf_dmd_spi_handler(int irq, void *data)
{
	int ret;
	struct atf_dmd_info *atf_dmd = (struct atf_dmd_info *)data;

	dmd_log_info("atf_dmd spi irq handler\n");

	ret = queue_work(atf_dmd->atf_dmd_wq, &atf_dmd->atf_dmd_work);
	if (!ret)
		dmd_log_err("atf_dmd work was already on the queue.\n");

	return IRQ_HANDLED;
}

static int atf_dmd_probe(struct platform_device *pdev)
{
	int i, j;
	int ret = 0;
	struct atf_dmd_info *atf_dmd = NULL;

	atf_dmd = devm_kzalloc(&pdev->dev, sizeof(*atf_dmd), GFP_KERNEL);
	if (!atf_dmd) {
		dmd_log_err("malloc atf_dmd fail\n");
		return -ENOMEM;
	}

	atf_dmd->atf_dmd_header = devm_memremap(&pdev->dev, ATF_DMD_ADDR, ATF_DMD_SIZE, MEMREMAP_WB);
	if (!atf_dmd->atf_dmd_header) {
		dmd_log_err("atf_dmd remap share-memory failed\n");
		return -ENOMEM;
	}

	if (atf_dmd->atf_dmd_header->magic != ATF_DMD_HEADER_MAGIC) {
		dmd_log_err("atf_dmd magic not match\n");
		return -EINVAL;
	}

	for (i = 0; i < ATF_DMD_DEVICE_MAX_COUNT; i++) {
		u32 dev_id = g_atf_dmd_dev[i].dev_id;
		int error_no = g_atf_dmd_dev[i].error_no;
		struct dmd_dev *dev = &g_atf_dmd_dev[i].dev;

		if (!error_no)
			continue;

		atf_dmd->error_no[dev_id] = error_no;
		atf_dmd->client[dev_id] = dmd_register_client(dev);
		if (!atf_dmd->client[dev_id]) {
			dmd_log_err("atf_dmd register No.%u:%s client failed\n", dev_id, dev->name);
			ret = -ENOMEM;
			goto err_unregister;
		}
	}

	atf_dmd->atf_dmd_wq = create_singlethread_workqueue("atf_dmd_wq");
	if (!atf_dmd->atf_dmd_wq) {
		dmd_log_err("atf_dmd workqueue create failed\n");
		ret = -ENOMEM;
		goto err_unregister;
	}

	INIT_WORK(&atf_dmd->atf_dmd_work, atf_dmd_work_handler);

	atf_dmd->irq_line = platform_get_irq(pdev, 0);
	if (atf_dmd->irq_line < 0) {
		dmd_log_err("get atf spi interrupt fail\n");
		ret = atf_dmd->irq_line;
		goto err_destroy_wq;
	}

	/**
	 * request irq after atf_dmd init, in case of irq triggered before kernel start,
	 * immediately call atf_dmd_spi_handler but atf_dmd not init.
	 */
	ret = devm_request_irq(&pdev->dev, atf_dmd->irq_line, atf_dmd_spi_handler,
			IRQF_SHARED, "atf-dmd", atf_dmd);
	if (ret) {
		dmd_log_err("request spi irq fail ret=%d!\n", ret);
		goto err_destroy_wq;
	}

	platform_set_drvdata(pdev, atf_dmd);

#ifdef CONFIG_XRING_ATF_DMD_TEST
	g_atf_dmd_info = atf_dmd;
#endif

	dmd_log_info("atf_dmd kernel part init success\n");

	return 0;

err_destroy_wq:
	destroy_workqueue(atf_dmd->atf_dmd_wq);
err_unregister:
	for (j = 0; j < i; j++)
		if (atf_dmd->client[j]) {
			atf_dmd->error_no[j] = 0;
			dmd_unregister_client(atf_dmd->client[j], &g_atf_dmd_dev[j].dev);
		}
	return ret;
}

static void atf_dmd_remove(struct platform_device *pdev)
{
	int i;
	struct atf_dmd_info *atf_dmd = platform_get_drvdata(pdev);

	if (atf_dmd->atf_dmd_wq) {
		flush_work(&atf_dmd->atf_dmd_work);
		cancel_work_sync(&atf_dmd->atf_dmd_work);
		destroy_workqueue(atf_dmd->atf_dmd_wq);
	}

	for (i = 0; i < ATF_DMD_DEVICE_MAX_COUNT; i++)
		if (atf_dmd->client[i])
			dmd_unregister_client(atf_dmd->client[i], &g_atf_dmd_dev[i].dev);

#ifdef CONFIG_XRING_ATF_DMD_TEST
	g_atf_dmd_info = NULL;
#endif
}

static const struct of_device_id atf_dmd_of_match[] = {
	{ .compatible = "xring,atf_dmd", },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, atf_dmd_of_match);

static struct platform_driver atf_dmd_driver = {
	.probe     = atf_dmd_probe,
	.remove    = atf_dmd_remove,
	.driver    = {
		.name  = "atf-dmd-drv",
		.of_match_table = of_match_ptr(atf_dmd_of_match),
	},
};
#endif

static int dmd_init(void)
{
	memset(&g_dmd_server, 0, sizeof(struct dmd_server));
	mutex_init(&g_dmd_server.mtx_lock);
	INIT_DELAYED_WORK(&g_dmd_delay_work, dmd_delay_work_fn);

#if IS_ENABLED(CONFIG_XRING_ATF_DMD)
	platform_driver_register(&atf_dmd_driver);
#endif

	dmd_log_info("dmd init success\n");

	return 0;
}

static void dmd_exit(void)
{
#if IS_ENABLED(CONFIG_XRING_ATF_DMD)
	platform_driver_unregister(&atf_dmd_driver);
#endif

	pr_info("dmd exit!\n");
}

module_init(dmd_init);
module_exit(dmd_exit);

MODULE_AUTHOR("Ren Jie");
MODULE_DESCRIPTION("dmd driver");
MODULE_LICENSE("GPL");
