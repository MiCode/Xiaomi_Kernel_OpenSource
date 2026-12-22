/*
 * Goodix Touchscreen Driver
 * Copyright (C) 2020 - 2021 Goodix, Inc.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be a reference
 * to you, when you are integrating the GOODiX's CTP IC into your system,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/spi/spi.h>
#include <drm/drm_panel.h>
#include <linux/list.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/err.h>
#include <linux/delay.h>
#include <uapi/linux/sched/types.h>
#include "goodix_ts_core.h"

#define TS_DRIVER_NAME		"xiaomi,touch-spi-9926"

#define SPI_TRANS_PREFIX_LEN    1
#define REGISTER_WIDTH          4
#define SPI_READ_DUMMY_LEN      4
#define SPI_READ_PREFIX_LEN  (SPI_TRANS_PREFIX_LEN + REGISTER_WIDTH + SPI_READ_DUMMY_LEN)
#define SPI_WRITE_PREFIX_LEN (SPI_TRANS_PREFIX_LEN + REGISTER_WIDTH)

#define SPI_SYNC_RETRY                  3
#define ADV4101_POLLING_MAX_RETRY       10
#define ADV4101_DUMMY_BYTE_LENGTH       45
#define ADV4101_OPCODE_FD_ATOMIC_READ   0xA0
#define ADV4101_OPCODE_FD_ATOMIC_WRITE  0x80
#define ADV4101_OPCODE_STATUS_READ      0x20
#define ADV4101_POLLING_DATA_LENGTH     4
#define HEADER_LENGTH                   3
#define SPI_DMA_TRANSFER_SIZE           256  /* Enable DMA transfer when the data length is greater than 256byte. */
#define SPI_WRITE_FLAG  0xF0
#define SPI_READ_FLAG   0xF1

#define MAX_DATA_BUF_SIZE              4096   /* 4KB */
#define SPI_READ_BUF_HEADER_SIZE      (SPI_READ_PREFIX_LEN + ADV4101_DUMMY_BYTE_LENGTH + HEADER_LENGTH)
#define SPI_WRITE_BUF_HEADER_SIZE     (SPI_WRITE_PREFIX_LEN + ADV4101_DUMMY_BYTE_LENGTH + HEADER_LENGTH)
#define SPI_READ_BUF_SIZE             (SPI_READ_BUF_HEADER_SIZE+ MAX_DATA_BUF_SIZE)
#define SPI_WRITE_BUF_SIZE            (SPI_WRITE_BUF_HEADER_SIZE + MAX_DATA_BUF_SIZE)

#define MAX_FULL_RESET_COUNT  3
#define MAX_CONTINUOUS_POLL_FAIL  10

static struct platform_device *goodix_pdev;
struct goodix_bus_interface goodix_spi_bus;
struct device *global_spi_parent_device;
struct device_node *gf_spi_dp;
static struct mutex spi_lock;
/* 1 = transfers allowed, 0 = blocked by set_tp_spi_enable(false) */
atomic_t goodix_spi_transfer_enabled = ATOMIC_INIT(1);
EXPORT_SYMBOL(goodix_spi_transfer_enabled);

static int poll_check_fail = 0;  // SPI polling failed ten times in a row and counted as one time.
static int full_reset = 0;  // The number of times to call aggregate IC global reset.

static int spi_stat_poll_check(struct spi_device *spi)
{
	int poll_count;
	int ret;
	bool read_issued = false, abort_issued = false;
	u8 poll0_tx[4] = {0}, poll0_rx[4];
	u8 poll1_tx[4] = {0}, poll1_rx[4];
	struct spi_transfer poll_xfers[2] = {
		{
			.tx_buf = poll0_tx,
			.rx_buf = poll0_rx,
			.len = 4,
			.bits_per_word = 8,
			.cs_change = 1,
		},
		{
			.tx_buf = poll1_tx,
			.rx_buf = poll1_rx,
			.len = 4,
			.bits_per_word = 8,
			.cs_change = 0,
		}
	};

	/* polling for SPI slave status */
	poll0_tx[0] = ADV4101_OPCODE_STATUS_READ | (spi->chip_select[0] & 0x03);
	poll1_tx[0] = ADV4101_OPCODE_STATUS_READ | (spi->chip_select[0] & 0x03);

	for (poll_count = 0; poll_count < ADV4101_POLLING_MAX_RETRY; poll_count++) {

		ret = spi_sync_transfer(spi, poll_xfers, 2);
		if (ret) {
			ts_err("Polling transfer failed at iteration %d with error %d\n", poll_count, ret);
			return -1;
		}
		/* issue abort commant in case of errors */
		if (((poll0_rx[2] & 0x12) || (poll0_rx[3] & 0x80)) && !abort_issued) {
			poll0_tx[0] = 0x10;
			poll0_tx[1] = 0x01;
			abort_issued = true;
			poll_xfers[0].len = 2;
			continue;
		} else if ((poll1_rx[3] & 0x01) == 0) {
			if (((poll0_rx[3] & 0x04) || (poll1_rx[3] & 0x04)) && !read_issued) {
				poll0_tx[0] = 0x40;
				poll0_tx[1] = 0x01;
				read_issued = true;
				continue;
			}
			/* slave is ready */
			break;
		}
		if (read_issued || abort_issued) {
			poll0_tx[0] = 0x20;
			poll0_tx[1] = 0x00;
			poll_xfers[0].len = 4;
			read_issued = false;
			abort_issued = false;
		}
	}

	if (poll_count == ADV4101_POLLING_MAX_RETRY) {
		poll_check_fail +=1;
		ts_err("Polling timed out after 10 iterations.\n");
		ts_err("poll0_tx: %*ph poll1_tx: %*ph poll0_rx: %*ph poll1_rx: %*ph", 4, poll0_tx, 4, poll1_tx, 4, poll0_rx, 4, poll1_rx);
		return -1;
	}

	return 0;
}

/**
 * goodix_spi_read_bra- read device register through spi bus
 * @dev: pointer to device data
 * @addr: register address
 * @data: read buffer
 * @len: bytes to read
 * return: 0 - read ok, < 0 - spi transter error
 */
static int goodix_spi_read_bra(struct device *dev, unsigned int addr,
	unsigned char *data, unsigned int len)
{
	ts_info("goodix_spi_read_bra enter!!!");
	struct spi_device *spi = to_spi_device(dev);
	u8 *rx_buf = NULL;
	u8 *tx_buf = NULL;
	struct spi_transfer xfers;
	struct spi_message spi_msg;
	int ret = 0;

	rx_buf = kzalloc(SPI_READ_PREFIX_LEN + len, GFP_KERNEL);
	tx_buf = kzalloc(SPI_READ_PREFIX_LEN + len, GFP_KERNEL);
	if (!rx_buf || !tx_buf) {
		ts_err("alloc tx/rx_buf failed, size:%d",
			SPI_READ_PREFIX_LEN + len);
		return -ENOMEM;
	}

	spi_message_init(&spi_msg);
	memset(&xfers, 0, sizeof(xfers));

	/*spi_read tx_buf format: 0xF1 + addr(4bytes) + data*/
	tx_buf[0] = SPI_READ_FLAG;
	tx_buf[1] = (addr >> 24) & 0xFF;
	tx_buf[2] = (addr >> 16) & 0xFF;
	tx_buf[3] = (addr >> 8) & 0xFF;
	tx_buf[4] = addr & 0xFF;
	tx_buf[5] = 0xFF;
	tx_buf[6] = 0xFF;
	tx_buf[7] = 0xFF;
	tx_buf[8] = 0xFF;

	xfers.tx_buf = tx_buf;
	xfers.rx_buf = rx_buf;
	xfers.len = SPI_READ_PREFIX_LEN + len;
	xfers.cs_change = 0;
	spi_message_add_tail(&xfers, &spi_msg);
	ret = spi_sync(spi, &spi_msg);
	if (ret < 0) {
		ts_err("spi transfer error:%d",ret);
		goto exit;
	}
	memcpy(data, &rx_buf[SPI_READ_PREFIX_LEN], len);

exit:
	kfree(rx_buf);
	kfree(tx_buf);
	return ret;
}

static int goodix_spi_read(struct device *dev, unsigned int addr,
	unsigned char *data, unsigned int len)
{
	struct spi_device *spi = to_spi_device(dev);
	struct spi_read_write_buf *spi_buffer = dev_get_drvdata(&spi->dev);
	struct spi_transfer xfers[2] = { {0} };
	struct spi_message spi_msg;
	u8 *rx_buf = NULL;
	u8 *tx_buf = NULL;
	int ret = -1;
	int retry = 0;
	unsigned int actual_len = SPI_READ_PREFIX_LEN - 1 + HEADER_LENGTH + ADV4101_DUMMY_BYTE_LENGTH + len;
	u16 framed = (u16)(SPI_READ_PREFIX_LEN - 1 + len + ADV4101_DUMMY_BYTE_LENGTH -1);

	if (mutex_lock_interruptible(&spi_lock)) {
		ts_err("SPI BUSY");
        return -ERESTARTSYS;
    }

	if (!atomic_read(&goodix_spi_transfer_enabled)) {
		ts_err("SPI transfer disabled");
		ret = -EBUSY;
		goto exit;
	}

	if (spi_stat_poll_check(spi) != 0) {

		if (full_reset >= MAX_FULL_RESET_COUNT) {
			ts_err("Full reset has reached the maximum number of times.");
			mutex_unlock(&spi_lock);
			return -1;
		}

		if (poll_check_fail == MAX_CONTINUOUS_POLL_FAIL) {
			full_reset +=1;
			poll_check_fail = 0;
			mutex_unlock(&spi_lock);

			if (adv4101_full_reset()) {
				ts_err("adv4101_full_reset failed");
			} else {
				ts_info("adv4101_full_reset success");
			}
			return -1;
		}

		mutex_unlock(&spi_lock);
		if (adv4101_spi1_reset()) {
			ts_err("adv4101_spi1_reset failed");
		} else {
			ts_info("adv4101_spi1_reset success");
		}
		return -1;
	}

	poll_check_fail = 0;
	full_reset = 0;

	if (!spi_buffer) {
		ts_err("spi_buffer is NULL");
		ret = -ENOMEM;
		goto exit;
	}

	if (!spi_buffer->tx_buf) {
		ts_err("tx_buf is NULL");
		ret = -ENOMEM;
		goto exit;
	}

	if (!spi_buffer->rx_buf) {
		ts_err("rx_buf is NULL");
		ret = -ENOMEM;
		goto exit;
	}

	if (len <= MAX_DATA_BUF_SIZE) {
		tx_buf = spi_buffer->tx_buf;
		rx_buf = spi_buffer->rx_buf;
	} else {
		size_t resize_write = SPI_WRITE_BUF_HEADER_SIZE + len;
		size_t resize_read = SPI_READ_BUF_HEADER_SIZE + len;

		/* 4 byte alignment */
		if (resize_write % 4)
			resize_write = resize_write + (4 - resize_write % 4);

		/* 4 byte alignment */
		if (resize_read % 4)
			resize_read = resize_read + (4 - resize_read % 4);

		tx_buf = (u8 *)kmalloc(resize_write, GFP_KERNEL);
		rx_buf = (u8 *)kmalloc(resize_read, GFP_KERNEL);

		if (!tx_buf || !rx_buf) {
			ts_err("realloc tx/rx_buf failed");
			ret = -ENOMEM;
			goto exit;
		}
	}

	spi_message_init(&spi_msg);
	memset(&xfers[0], 0, sizeof(xfers[0]));

	if (actual_len <= SPI_DMA_TRANSFER_SIZE) {

		/* spi_read tx_buf format: 0xF1 + addr(4bytes) + data */
		/* Initialize the first three bytes of new_tx_buf with the HEADER_BYTES. */
		tx_buf[0] = ADV4101_OPCODE_FD_ATOMIC_READ;
		tx_buf[1] = (framed >> 8) & 0xFF;
		tx_buf[2] = framed & 0xFF;

		/* spi_read tx_buf format: 0xF1 + addr(4bytes) + data */
		tx_buf[3] = SPI_READ_FLAG;
		tx_buf[4] = (addr >> 24) & 0xFF;
		tx_buf[5] = (addr >> 16) & 0xFF;
		tx_buf[6] = (addr >> 8) & 0xFF;
		tx_buf[7] = addr & 0xFF;
		tx_buf[8] = 0xFF;
		tx_buf[9] = 0xFF;
		tx_buf[10] = 0xFF;

		xfers[0].tx_buf = tx_buf;
		xfers[0].rx_buf = rx_buf;
		xfers[0].len = actual_len;

		spi_message_add_tail(&xfers[0], &spi_msg);

		while (retry < SPI_SYNC_RETRY && ret < 0) {
			ret = spi_sync(spi, &spi_msg);
			if (ret < 0) {
				retry++;
				mdelay(2);
			}
		}

		if (ret < 0) {
			ts_err("spi transfer error: %d", ret);
			goto exit;
		}

		memcpy(data, (u8*)rx_buf + SPI_READ_PREFIX_LEN - 1 + HEADER_LENGTH + ADV4101_DUMMY_BYTE_LENGTH, len);
	} else {

		memset(&xfers[1], 0, sizeof(xfers[1]));

		u8 *wrapper_header_buf = NULL;

		wrapper_header_buf = kzalloc(HEADER_LENGTH, GFP_KERNEL);
		if (!wrapper_header_buf) {
			ts_err("alloc wrapper_header_buf failed");
			ret = -ENOMEM;
			goto exit;
		}

		wrapper_header_buf[0] = ADV4101_OPCODE_FD_ATOMIC_READ | 0x00;
		wrapper_header_buf[1] = (framed >> 8) & 0xFF;
		wrapper_header_buf[2] = framed & 0xFF;

		xfers[0].tx_buf = wrapper_header_buf;
		xfers[0].rx_buf = NULL;
		xfers[0].len = HEADER_LENGTH;

		spi_message_add_tail(&xfers[0], &spi_msg);

		actual_len = len + ADV4101_DUMMY_BYTE_LENGTH + 3;

		/* 4 byte alignment */
		if (actual_len <= SPI_DMA_TRANSFER_SIZE) {
			actual_len = 260;
		}

		/* 4 byte alignment */
		if (actual_len % 4)
			actual_len = actual_len + (4 - actual_len % 4);

		/* spi_read tx_buf format: 0xF1 + addr(4bytes) + data */
		tx_buf[0] = REGISTER_WIDTH + SPI_TRANS_PREFIX_LEN;
		tx_buf[1] = SPI_READ_FLAG;
		tx_buf[2] = (addr >> 24) & 0xFF;
		tx_buf[3] = (addr >> 16) & 0xFF;
		tx_buf[4] = (addr >> 8) & 0xFF;
		tx_buf[5] = addr & 0xFF;
		tx_buf[6] = 0xFF;
		tx_buf[7] = 0xFF;
		tx_buf[8] = 0xFF;

		xfers[1].tx_buf = tx_buf;
		xfers[1].rx_buf = rx_buf;
		xfers[1].len = actual_len;

		spi_message_add_tail(&xfers[1], &spi_msg);

		while (retry < SPI_SYNC_RETRY && ret < 0) {
			ret = spi_sync(spi, &spi_msg);
			if (ret < 0) {
				retry++;
				mdelay(2);
			}
		}
		kfree(wrapper_header_buf);

		if (ret < 0) {
			ts_err("spi transfer error: %d", ret);
			goto exit;
		}

		memcpy(data, (u8*)rx_buf + 3 + ADV4101_DUMMY_BYTE_LENGTH, len);
	}

exit:
	if (retry != 0)
		ts_info("spi_sync retry: %d", retry);

	if (len > MAX_DATA_BUF_SIZE) {
		kfree(tx_buf);
		kfree(rx_buf);
		tx_buf = NULL;
		rx_buf = NULL;
	}

	mutex_unlock(&spi_lock);

	return ret;
}


/**
 * goodix_spi_write- write device register through spi bus
 * @dev: pointer to device data
 * @addr: register address
 * @data: write buffer
 * @len: bytes to write
 * return: 0 - write ok; < 0 - spi transter error.
 */
static int goodix_spi_write(struct device *dev, unsigned int addr,
		unsigned char *data, unsigned int len)
{
	struct spi_device *spi = to_spi_device(dev);
	struct spi_read_write_buf *spi_buffer = dev_get_drvdata(&spi->dev);
	struct spi_transfer xfers;
	struct spi_message spi_msg;
	u8 *tx_buf = NULL;
	int ret = -1;
	int retry = 0;
	unsigned int actual_len = SPI_WRITE_PREFIX_LEN + len + HEADER_LENGTH;
	u16 framed = (u16)(SPI_WRITE_PREFIX_LEN + len - 1);

	if (mutex_lock_interruptible(&spi_lock)) {
		ts_err("SPI BUSY");
        return -ERESTARTSYS;
    }

	if (!atomic_read(&goodix_spi_transfer_enabled)) {
		ts_err("SPI transfer disabled");
		ret = -EBUSY;
		goto exit;
	}

	if (spi_stat_poll_check(spi) != 0) {

		if (full_reset >= MAX_FULL_RESET_COUNT) {
			ts_err("Full reset has reached the maximum number of times.");
			mutex_unlock(&spi_lock);
			return -1;
		}

		if (poll_check_fail == MAX_CONTINUOUS_POLL_FAIL) {
			full_reset +=1;
			poll_check_fail = 0;
			mutex_unlock(&spi_lock);

			if (adv4101_full_reset()) {
				ts_err("adv4101_full_reset failed");
			} else {
				ts_info("adv4101_full_reset success");
			}
			return -1;
		}

		mutex_unlock(&spi_lock);
		if (adv4101_spi1_reset()) {
			ts_err("adv4101_spi1_reset failed");
		} else {
			ts_info("adv4101_spi1_reset success");
		}
		return -1;
	}

	poll_check_fail = 0;
	full_reset = 0;

	if (!spi_buffer) {
		ts_err("spi_buffer is NULL");
		ret = -ENOMEM;
		goto exit;
	}

	if (!spi_buffer->tx_buf) {
		ts_err("tx_buf is NULL");
		ret = -ENOMEM;
		goto exit;
	}

	if (len <= MAX_DATA_BUF_SIZE) {
		tx_buf = spi_buffer->tx_buf;
	} else {
		size_t resize_write = SPI_WRITE_BUF_HEADER_SIZE + len;

		/* 4 byte alignment */
		if (resize_write % 4)
			resize_write = resize_write + (4 - resize_write % 4);

		tx_buf = (u8 *)kmalloc(resize_write, GFP_KERNEL);

		if (!tx_buf) {
			ts_err("realloc tx_buf failed");
			ret = -ENOMEM;
			goto exit;
		}
	}

	spi_message_init(&spi_msg);
	memset(&xfers, 0, sizeof(xfers));

	/* Initialize the first three bytes of new_tx_buf with the HEADER_BYTES. */
	tx_buf[0] = ADV4101_OPCODE_FD_ATOMIC_WRITE | 0x00;
	tx_buf[1] = (framed >> 8) & 0xFF;
	tx_buf[2] = framed & 0xFF;

	tx_buf[3] = SPI_WRITE_FLAG;
	tx_buf[4] = (addr >> 24) & 0xFF;
	tx_buf[5] = (addr >> 16) & 0xFF;
	tx_buf[6] = (addr >> 8) & 0xFF;
	tx_buf[7] = addr & 0xFF;

	memcpy(&tx_buf[SPI_WRITE_PREFIX_LEN + HEADER_LENGTH], data, len);
	xfers.tx_buf = tx_buf;
	xfers.len = actual_len;

	spi_message_add_tail(&xfers, &spi_msg);
	while (retry < SPI_SYNC_RETRY && ret < 0) {
		ret = spi_sync(spi, &spi_msg);
		if (ret < 0) {
			retry++;
			mdelay(2);
		}
	}
	if (ret < 0)
		ts_err("spi transfer error: %d", ret);
	if (retry != 0)
		ts_info("spi_sync retry: %d", retry);

exit:

	if (len > MAX_DATA_BUF_SIZE) {
		kfree(tx_buf);
		tx_buf = NULL;
	}

	mutex_unlock(&spi_lock);

	return ret;
}

static int goodix_spi_polling(struct device *dev)
{
	struct spi_device *spi = to_spi_device(dev);
	int ret = 0;

	if (mutex_lock_interruptible(&spi_lock)) {
		ts_err("SPI BUSY");
        return -ERESTARTSYS;
    }

	if (!atomic_read(&goodix_spi_transfer_enabled)) {
		ts_err("SPI transfer disabled");
		ret = -EBUSY;
		goto exit;
	}

	spi_stat_poll_check(spi);

exit:
	mutex_unlock(&spi_lock);
	return ret;
}

static void goodix_pdev_release(struct device *dev)
{
	ts_info("goodix pdev released");
	kfree(goodix_pdev);
}

static int goodix_spi_probe(struct spi_device *spi)
{
	int ret = 0;
	struct device_node *dp = spi->dev.of_node;
	/*set spi kworker thread priority to 99*/
	struct sched_param par = { .sched_priority = MAX_RT_PRIO -1 };
	struct spi_read_write_buf *spi_buffer;

	ts_info("goodix spi probe in");
#ifdef TOUCH_TRUSTED_SUPPORT
	goodix_set_spi_device(spi);
#endif /* TOUCH_TRUSTED_SUPPORT */

	/*set spi controller rt thread priority to 99*/
	if(spi->controller) {
		ret = sched_setscheduler_nocheck(spi->controller->kworker->task, SCHED_FIFO, &par);
		if(ret < 0) {
			ts_info("Failed to improve SPI thread prio\n");
		} else {
			ts_info("spi controller thread PID is %d, set prio to 99", spi->controller->kworker->task->pid);
		}
	}
	/* init spi_device */
	spi->mode            = SPI_MODE_0;
	spi->bits_per_word   = 8;
	spi->rt = true;
	ret = spi_setup(spi);
	if (ret) {
		ts_err("[DIS-TF-TOUCH] failed set spi mode, %d", ret);
		return ret;
	}

	spi_buffer = devm_kzalloc(&spi->dev, sizeof(struct spi_read_write_buf), GFP_KERNEL);
	if (!spi_buffer) {
		ts_err("alloc spi_buffer failed, size:%lu", sizeof(struct spi_read_write_buf));
		return -ENOMEM;
	}

	spi_buffer->tx_buf = (u8 *)kmalloc(SPI_WRITE_BUF_SIZE, GFP_KERNEL);
	if (!spi_buffer->tx_buf) {
		ts_err("alloc spi tx_buf failed, size:%d", SPI_WRITE_BUF_SIZE);
		return -ENOMEM;
	}
	spi_buffer->rx_buf = (u8 *)kzalloc(SPI_READ_BUF_SIZE, GFP_KERNEL);
	if (!spi_buffer->rx_buf) {
		ts_err("alloc spi rx_buf failed, size:%d", SPI_READ_BUF_SIZE);
		return -ENOMEM;
	}
	dev_set_drvdata(&spi->dev, spi_buffer);

	/* get ic type */
	ret = goodix_get_ic_type(spi->dev.of_node);
	if (ret < 0)
		goto exit;

	goodix_spi_bus.ic_type = ret;
	goodix_spi_bus.bus_type = GOODIX_BUS_TYPE_SPI;
	goodix_spi_bus.dev = &spi->dev;
	if (goodix_spi_bus.ic_type == IC_TYPE_BERLIN_A)
		goodix_spi_bus.read = goodix_spi_read_bra;
	else
		goodix_spi_bus.read = goodix_spi_read;
	goodix_spi_bus.write = goodix_spi_write;
	goodix_spi_bus.polling = goodix_spi_polling;
	mutex_init(&spi_lock);
	global_spi_parent_device = spi->controller->dev.parent;
	/* ts core device */
	goodix_pdev = kzalloc(sizeof(struct platform_device), GFP_KERNEL);
	if (!goodix_pdev) {
		ret = -ENOMEM;
		goto exit;
	}

	goodix_pdev->name = GOODIX_CORE_DRIVER_NAME;
	goodix_pdev->id = 0;
	goodix_pdev->num_resources = 0;
	/*
	 * you can find this platform dev in
	 * /sys/devices/platfrom/goodix_ts.0
	 * goodix_pdev->dev.parent = &client->dev;
	 */
	goodix_pdev->dev.platform_data = &goodix_spi_bus;
	goodix_pdev->dev.release = goodix_pdev_release;

	/* register platform device, then the goodix_ts_core
	 * module will probe the touch deivce.
	 */
	ret = platform_device_register(goodix_pdev);
	if (ret) {
		ts_err("[DIS-TF-TOUCH] failed register goodix platform device, %d", ret);
		goto err_pdev;
	}
	gf_spi_dp = dp;
	ts_info("spi probe out");
	return 0;

err_pdev:
	kfree(goodix_pdev);
	goodix_pdev = NULL;
exit:
	kfree(spi_buffer->rx_buf);
	kfree(spi_buffer->tx_buf);
	spi_buffer->rx_buf = NULL;
	spi_buffer->tx_buf = NULL;
	kfree(spi_buffer);

	ts_info("spi probe out, %d", ret);
	return ret;
}

static void goodix_spi_remove(struct spi_device *spi)
{
	struct spi_read_write_buf *spi_buffer = dev_get_drvdata(&spi->dev);

	kfree(spi_buffer->rx_buf);
	kfree(spi_buffer->tx_buf);
	spi_buffer->rx_buf = NULL;
	spi_buffer->tx_buf = NULL;
	kfree(spi_buffer);
	mutex_destroy(&spi_lock);
	platform_device_unregister(goodix_pdev);
}

#ifdef CONFIG_OF
static const struct of_device_id spi_matchs[] = {
	{.compatible = "xiaomi,touch-spi",},
	{.compatible = "xiaomi,touch-gt9926",},
	{},
};
#endif

static const struct spi_device_id spi_id_table[] = {
	{TS_DRIVER_NAME, 0},
	{},
};

static struct spi_driver goodix_spi_driver = {
	.driver = {
		.name = TS_DRIVER_NAME,
		/*.owner = THIS_MODULE,*/
		.of_match_table = spi_matchs,
	},
	.id_table = spi_id_table,
	.probe = goodix_spi_probe,
	.remove = goodix_spi_remove,
};

int goodix_spi_bus_init(void)
{
	ts_info("Goodix spi driver init");
	return spi_register_driver(&goodix_spi_driver);
}

void goodix_spi_bus_exit(void)
{
	ts_info("Goodix spi driver exit");
	spi_unregister_driver(&goodix_spi_driver);
}
