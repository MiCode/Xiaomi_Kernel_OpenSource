/*
 * Copyright (C) 2025 Novatek, Inc.
 *
 * $Revision: 72896 $
 * $Date: 2020-11-24 17:49:48 +0800 (週二, 24 十一月 2020) $
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/gpio.h>
#include <linux/proc_fs.h>
#include <linux/input/mt.h>
#include <linux/of_gpio.h>
#include <linux/of_irq.h>
#include <uapi/linux/sched/types.h>
#include <linux/sched.h>
#include <linux/cpumask.h>
#include <linux/sched.h>
#include "nt38xxx.h"

#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY)
#include <drm/drm_panel.h>
#elif IS_ENABLED(NVT_MSM_DRM_NOTIFY)
#include <linux/msm_drm_notify.h>
#elif IS_ENABLED(NVT_FB_NOTIFY)
#include <linux/notifier.h>
#include <linux/fb.h>
#elif IS_ENABLED(NVT_EARLYSUSPEND_NOTIFY)
#include <linux/earlysuspend.h>
#elif IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
#include <linux/soc/qcom/panel_event_notifier.h>
#elif IS_ENABLED(NVT_MTK_DRM_NOTIFY)
#include "mtk_panel_ext.h"
#include "mtk_disp_notify.h"
#endif
#include <soc/xring/display/panel_event_notifier.h>

#if NVT_TOUCH_ESD_PROTECT
#include <linux/jiffies.h>
#endif /* #if NVT_TOUCH_ESD_PROTECT */

#if NVT_TOUCH_ESD_PROTECT
static struct delayed_work nvt_esd_check_work;
static struct workqueue_struct *nvt_esd_check_wq;
static unsigned long irq_timer = 0;
uint8_t esd_check = false;
uint8_t esd_retry = 0;
#endif /* #if NVT_TOUCH_ESD_PROTECT */

#if NVT_TOUCH_ESD_PROTECT_SCAN_CNT
static struct delayed_work nvt_esd_scan_cnt_check_work;
static struct workqueue_struct *nvt_esd_scan_cnt_check_wq;
static bool nvt_esd_scan_cnt_initialized = false;
static uint16_t nvt_esd_scan_cnt_last = 0;
static uint8_t nvt_esd_scan_cnt_same_cnt = 0;
#endif /* #if NVT_TOUCH_ESD_PROTECT_SCAN_CNT */

//thp start 6.8
static int htc_ic_mode = 0;
//thp end 6.8


#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#define TOUCH_MAJOR_MAX_VALUE 255
#define TOUCH_FOD_ID 9

extern ssize_t mi_dsi_panel_lockdown_info_read(struct drm_panel *drm_panel, unsigned char *plockdowninfo);
static int32_t nvt_ts_suspend(struct device *dev);
static int32_t nvt_ts_resume(struct device *dev);
static int32_t nvt_ts_resume_suspend(bool is_resume, u8 gesture_type);

extern int pinctrl_select_state(struct pinctrl *p, struct pinctrl_state *s);
extern struct pinctrl * __must_check devm_pinctrl_get(struct device *dev);
extern struct pinctrl_state * __must_check pinctrl_lookup_state(struct pinctrl *p, const char *name);
extern void devm_pinctrl_put(struct pinctrl *p);
extern void dsi_panel_gesture_enable(struct drm_panel *drm_panel, bool on);
extern void mi_display_gesture_callback_register(struct drm_panel *drm_panel, void (*cb)(void));
extern struct pinctrl *devm_pinctrl_get(struct device *dev);
// for ic_self_test
#define NORMAL_MODE 0x00
#define MP_MODE_CC 0x41
#define FREQ_HOP_DISABLE 0x66
//end

#endif	/* #ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

struct nvt_ts_data *ts;

#if BOOT_UPDATE_FIRMWARE
static struct workqueue_struct *nvt_fwu_wq;
#endif


#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY)
static struct drm_panel *active_panel;
static int nvt_drm_panel_notifier_callback(struct notifier_block *self, unsigned long event, void *data);
#elif IS_ENABLED(NVT_MSM_DRM_NOTIFY)
static int nvt_drm_notifier_callback(struct notifier_block *self, unsigned long event, void *data);
#elif IS_ENABLED(NVT_FB_NOTIFY)
static int nvt_fb_notifier_callback(struct notifier_block *self, unsigned long event, void *data);
#elif IS_ENABLED(NVT_EARLYSUSPEND_NOTIFY)
static void nvt_ts_early_suspend(struct early_suspend *h);
static void nvt_ts_late_resume(struct early_suspend *h);
#elif IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
static struct drm_panel *active_panel;
static void *notifier_cookie;
static void nvt_panel_notifier_callback(enum panel_event_notifier_tag tag,
		struct panel_event_notification *event, void *client_data);
#elif IS_ENABLED(NVT_MTK_DRM_NOTIFY)
static int nvt_mtk_drm_notifier_callback(struct notifier_block *nb,
		unsigned long event, void *data);
#endif

enum screen_orientation {
	PANEL_ORIENTATION_DEGREE_0 = 0,	/* normal portrait orientation */
	PANEL_ORIENTATION_DEGREE_90,	/* anticlockwise 90 degrees */
	PANEL_ORIENTATION_DEGREE_180,	/* anticlockwise 180 degrees */
	PANEL_ORIENTATION_DEGREE_270,	/* anticlockwise 270 degrees */
};
// add edge params
enum edge_filter_type {
	ZONE_TYPE_CORNER_ZONE = 0, // 普通角落抑制区域
	ZONE_TYPE_EDGE_ZONE, // 普通边缘抑制
	ZONE_TYPE_GAME_CORNER, // 游戏模式下的角落抑制
	ZONE_TYPE_DEAD_ZONE, // 普通死区
	ZONE_TYPE_BIG_AREA_EDGE, // 存在大面积抑制的边缘抑制
	ZONE_TYPE_BUFFER_FEATURE,//缓冲抑制区
	ZONE_TYPE_GESTURE, //手势区
	ZONE_TYPE_NORMAL // 正常报点区域
};

// type, pos, startx, starty, endx, endy, re, re
static int edge_filter_params[128] = {
	ZONE_TYPE_GAME_CORNER, 0, 0, 0, 0, 0, 0, 0,
	ZONE_TYPE_GAME_CORNER, 1, 0, 0, 0, 0, 0, 0,
	ZONE_TYPE_GAME_CORNER, 2, 0, 0, 0, 2031, 0, 0,
	ZONE_TYPE_GAME_CORNER, 3, 2031, 0, 2031, 3047, 0, 0,
	ZONE_TYPE_EDGE_ZONE, 0, 0, 0, 0, 0, 0, 0,
	ZONE_TYPE_EDGE_ZONE, 1, 0, 0, 0, 0, 0, 0,
	ZONE_TYPE_EDGE_ZONE, 2, 0, 0, 45, 3047, 0, 0,
	ZONE_TYPE_EDGE_ZONE, 3, 1986, 0, 2031, 3047, 0, 0,
	ZONE_TYPE_CORNER_ZONE, 0, 0, 0, 0, 0, 0, 0,
	ZONE_TYPE_CORNER_ZONE, 1, 0, 0, 0, 0, 0, 0,
	ZONE_TYPE_CORNER_ZONE, 2, 0, 2647, 180, 3047, 0, 0,
	ZONE_TYPE_CORNER_ZONE, 3, 1851, 2647, 2031, 3047, 0, 0
};
// add edge params end

#if WAKEUP_GESTURE
const uint16_t gesture_key_array[] = {
	KEY_POWER,  //GESTURE_WORD_C
	KEY_POWER,  //GESTURE_WORD_W
	KEY_POWER,  //GESTURE_WORD_V
	KEY_WAKEUP,  //GESTURE_DOUBLE_CLICK
	KEY_POWER,  //GESTURE_WORD_Z
	KEY_POWER,  //GESTURE_WORD_M
	KEY_POWER,  //GESTURE_WORD_O
	KEY_POWER,  //GESTURE_WORD_e
	KEY_POWER,  //GESTURE_WORD_S
	KEY_POWER,  //GESTURE_SLIDE_UP
	KEY_POWER,  //GESTURE_SLIDE_DOWN
	KEY_POWER,  //GESTURE_SLIDE_LEFT
	KEY_POWER,  //GESTURE_SLIDE_RIGHT
	KEY_GOTO,  //GESTURE_SINGLE_CLICK
};
#endif

//thp start 6.8
enum AVAIL_ADDR{
#if TOUCH_THP_SUPPORT
	EVENT_BUF_ADDR               = 0x33000,
#else
	EVENT_BUF_ADDR               = 0x33000,
#endif
	RAW_PIPE0_ADDR               = 0x2ECB8,
	RAW_PIPE1_ADDR               = 0x2ECB8,
	BASELINE_ADDR                = 0x2F9D8,
	DIFF_PIPE0_ADDR              = 0x30068,
	DIFF_PIPE1_ADDR              = 0x306F8,
	/* FW History */
	MMAP_HISTORY_EVENT0          = 0x2DE00,
	MMAP_HISTORY_EVENT1          = 0x2DE40,
	/* Phase 2 Host Download */
	BOOT_RDY_ADDR                = 0x3F102,
	ACI_ERR_CLR_ADDR             = 0x3F705,
	/* BLD CRC */
	BLD_LENGTH_ADDR              = 0x3F10C,	//0x3F10C ~ 0x3F10E	(3 bytes)
	ILM_LENGTH_ADDR              = 0x3F7B8,	//0x3F7B8 ~ 0x3F7BA	(3 bytes)
	DLM_LENGTH_ADDR              = 0x3FB88,	//0x3FB88 ~ 0x3FB8A	(3 bytes)
	BLD_DES_ADDR                 = 0x3F108,	//0x3F108 ~ 0x3F10E	(3 bytes)
	ILM_DES_ADDR                 = 0x3F7B4,	//0x3F7B4 ~ 0x3F7B6	(3 bytes)
	DLM_DES_ADDR                 = 0x3FB84,	//0x3FB84 ~ 0x3FB86	(3 bytes)
	G_DMA_CHECKSUM_ADDR          = 0x3F110,	//0x3F110 ~ 0x3F113	(4 bytes)
	G_ILM_CHECKSUM_ADDR          = 0x3F7BC,	//0x3F7BC ~ 0x3F7BF	(4 bytes)
	G_DLM_CHECKSUM_ADDR          = 0x3FB8C,	//0x3FB8C ~ 0x3FB8F	(4 bytes)
	R_DMA_CHECKSUM_ADDR          = 0x3F114,	//0x3F114 ~ 0x3F117	(4 bytes)
	R_ILM_CHECKSUM_ADDR          = 0x3FBBC,	//0x3FBBC ~ 0x3FBBF (4 bytes)
	R_DLM_CHECKSUM_ADDR          = 0x3FBC0,	//0x3FBC0 ~ 0x3FBC3 (4 bytes)
	DMA_CRC_EN_ADDR              = 0x3F10F,
	BLD_ILM_DLM_CRC_ADDR         = 0x3F127,
	DMA_CRC_FLAG_ADDR            = 0x3F129,
	PH2_FLASH_EXIST_CODE_ADDR    = 0x3FAF2,
#if TOUCH_THP_SUPPORT
	/* Xiaomi Host Touch Computing */
	XM_HTC_POLL_INFO_ADDR        = 0x26900,
#endif
};

static bool check_address(int addr) {
	switch (addr) {
		case RAW_PIPE0_ADDR :
		case BASELINE_ADDR :
		case DIFF_PIPE0_ADDR :
		case DIFF_PIPE1_ADDR :
		/* FW History */
		case MMAP_HISTORY_EVENT0 :
		case MMAP_HISTORY_EVENT1 :
		/* Phase 2 Host Download */
		case BOOT_RDY_ADDR :
		case ACI_ERR_CLR_ADDR :
		/* BLD CRC */
		case BLD_LENGTH_ADDR :
		case ILM_LENGTH_ADDR :
		case DLM_LENGTH_ADDR :
		case BLD_DES_ADDR :
		case ILM_DES_ADDR :
		case DLM_DES_ADDR :
		case G_DMA_CHECKSUM_ADDR :
		case G_ILM_CHECKSUM_ADDR :
		case G_DLM_CHECKSUM_ADDR :
		case R_DMA_CHECKSUM_ADDR :
		case R_ILM_CHECKSUM_ADDR :
		case R_DLM_CHECKSUM_ADDR :
		case DMA_CRC_EN_ADDR :
		case BLD_ILM_DLM_CRC_ADDR :
		case DMA_CRC_FLAG_ADDR :
		case PH2_FLASH_EXIST_CODE_ADDR :
		NVT_LOG("address is avail 0x:%x\n", addr);
		return true;
#if TOUCH_THP_SUPPORT
	/* Xiaomi Host Touch Computing */
	case XM_HTC_POLL_INFO_ADDR :
		NVT_LOG("address is avail 0x:%x\n", addr);
		return true;
	case EVENT_BUF_ADDR :
		if (ts->enable_touch_raw) {
			NVT_LOG("address is avail 0x:%x\n", addr);
			return true;
		} else {
			NVT_LOG("address is not avail 0x:%x\n", addr);
			return false;
		}
		break;
#else
	case EVENT_BUF_ADDR :
		NVT_LOG("address is avail 0x:%x\n", addr);
		return true;
		break;
#endif


	default:
		NVT_LOG("address is not avail 0x:%x\n", addr);
	}
	return false;
}
//thp end 6.8

#ifdef CONFIG_MTK_SPI
const struct mt_chip_conf spi_ctrdata = {
	.setuptime = 25,
	.holdtime = 25,
	.high_time = 5,	/* 10MHz (SPI_SPEED=100M / (high_time+low_time(10ns)))*/
	.low_time = 5,
	.cs_idletime = 2,
	.ulthgh_thrsh = 0,
	.cpol = 0,
	.cpha = 0,
	.rx_mlsb = 1,
	.tx_mlsb = 1,
	.tx_endian = 0,
	.rx_endian = 0,
	.com_mod = DMA_TRANSFER,
	.pause = 0,
	.finish_intr = 1,
	.deassert = 0,
	.ulthigh = 0,
	.tckdly = 0,
};
#endif

#ifdef CONFIG_SPI_MT65XX
const struct mtk_chip_config spi_ctrdata = {
	.rx_mlsb = 1,
	.tx_mlsb = 1,
	.cs_pol = 0,
};
#endif

static uint8_t bTouchIsAwake = 0;
static void nvt_fw_reload_recovery(void);
#ifdef TOUCH_FOD_SUPPORT
static int32_t nvt_fod_attn_status_recovery(void);
#endif

/* MIPP Start */
#if !TOUCH_THP_SUPPORT
void nvt_pen_data_collect(struct nvt_pen_press* press)
{
	struct nvt_pen_pdata* pdata = NULL;
	struct nvt_pen_press_buff* press_buff = NULL;

	if(IS_ERR_OR_NULL(ts->pen_pdata)) {
		NVT_ERR("MIPP padta has not been registered\n");
		return;
	}
	pdata = ts->pen_pdata;

	spin_lock(&pdata->spinlock);
	press_buff = pdata->buff;
	memcpy(&press_buff->buff[press_buff->head], press, sizeof(struct nvt_pen_press));
	press_buff->head++;
	press_buff->head &= MIPP_MAX_BUFFER_LENGTH - 1;
	spin_unlock(&pdata->spinlock);
}

unsigned int nvt_pen_press_get(void)
{
	int read_pos;
	unsigned int pressure;
	struct nvt_pen_pdata* pdata = NULL;
	struct nvt_pen_press_buff* press_buff = NULL;

	/*attention*/
	if(IS_ERR_OR_NULL(ts->pen_pdata)) {
		NVT_ERR("MIPP pdata has not been registered\n");
		return 0;
	}
	pdata = ts->pen_pdata;

	spin_lock(&pdata->spinlock);
	press_buff = pdata->buff;
	if(press_buff->head) {
		read_pos = press_buff->head - 1;
	} else {
		read_pos = MIPP_MAX_BUFFER_LENGTH - 1;
	}
	pressure = press_buff->buff[read_pos].pressure;
	spin_unlock(&pdata->spinlock);

	return pressure;
}

long long nvt_time_stamp_transfer(char* data, int len)
{
	int i = 0;
	long long time = 0;

	len = (len > 8) ? 8 : len;

	for(i = 0; i < (len / 2); i++) {
		time |= data[i * 2 + 1];
		time <<= 8;
		time |= data[i * 2];
		if(i < (len / 2 - 1)) {
			time <<= 8;
		}
	}

	//NVT_LOG("%lld\n", time);
	return time;
}

static ssize_t nvt_pen_fops_write(struct file *file, const char __user *user, size_t size, loff_t *loff)
{
	int copy = 0;
	struct nvt_pen_press press;
	char data[MIPP_PEN_DATA_LENGTH] = {0};

	copy = min(size, (size_t)MIPP_PEN_DATA_LENGTH);
	if(copy_from_user(data, user, copy)){
		return -EFAULT;
	}

	if(data[0] != 0x05) {
		goto err_data_format;
	}
	press.time_stamp = \
		nvt_time_stamp_transfer(&data[MIPP_PEN_TIME_OFFSET], MIPP_PEN_TIME_LENGTH);
	press.pressure = ((unsigned int)data[2] << 8) | data[1];
	//pressure collect
	nvt_pen_data_collect(&press);

err_data_format:
	return 0;
}

static const struct file_operations nvt_pen_fops = {
	.owner = THIS_MODULE,
	.write = nvt_pen_fops_write,
};
#endif

static void nvt_pen_hopping_frequency(uint8_t pen_id, uint8_t pen_hopping_frequency)
{
	int cmd = 0;
	char* mesg[2];
	char cmd_str[MIPP_MAX_UEVENT_LENGTH];
	struct device* device = NULL;

	if(IS_ERR_OR_NULL(ts->client)) {
		NVT_ERR("spi client has not been registered\n");
		return;
	}

	cmd = ((int)MIPP_PEN_FREQUENCY << 16) | ((pen_id & 0xFF) << 8) | (pen_hopping_frequency & 0xFF);
	if(snprintf(cmd_str, sizeof(cmd_str), "MIPP_PEN_STATE=%d", cmd) < 0) {
		NVT_ERR("failed to copy cmd\n");
		return;
	}

	mesg[0] = cmd_str;
	mesg[1] = NULL;

	device = &ts->client->dev;
	kobject_uevent_env(&device->kobj, KOBJ_CHANGE, mesg);
	NVT_LOG("send pen hopping cmd: %x\n", cmd);
}

#if !TOUCH_THP_SUPPORT
static int nvt_pen_device_register(struct nvt_ts_data* nvt_data)
{
	int ret = 0;
	struct device* dev = &nvt_data->client->dev;
	struct nvt_pen_pdata* pdata = NULL;
	struct nvt_pen_device* device = NULL;

	pdata = devm_kzalloc(dev, sizeof(struct nvt_pen_pdata), GFP_KERNEL);
	if (pdata == NULL) {
		NVT_ERR("MIPP failed to allocated pdata\n");
		ret = -1;
		goto err_malloc_pdata;
	}

	spin_lock_init(&pdata->spinlock);

	pdata->dev = devm_kzalloc(dev, sizeof(struct nvt_pen_device), GFP_KERNEL);
	if(pdata->dev == NULL) {
		NVT_ERR("MIPP failed to allocated device\n");
		ret = -1;
		goto err_malloc_dev;
	}

	pdata->buff = devm_kzalloc(dev, sizeof(struct nvt_pen_press_buff), GFP_KERNEL);
	if(pdata->buff == NULL) {
		NVT_ERR("MIPP failed to allocated buffer\n");
		ret = -1;
		goto err_malloc_buff;
	}

	device = pdata->dev;
	device->dev = NULL;
	device->class.name  = "mipp_pen";
	device->class.owner = THIS_MODULE;

	ret = class_register(&device->class);
	if(ret < 0) {
		NVT_LOG("MIPP class register fail\n");
		goto err_register_class;
	}

	if(alloc_chrdev_region(&device->basedev, 0, 1, "mipp_pen") < 0) {
		NVT_LOG("MIPP alloc region fail\n");
		ret = -1;
		goto err_alloc_region;
	}

	cdev_init(&device->cdev, &nvt_pen_fops);
	if(cdev_add(&device->cdev, (device->basedev + 0), 1)) {
		NVT_LOG("MIPP add character device fail\n");
		ret = -1;
		goto err_add_cdev;
	}

	device->dev = device_create(&device->class, NULL, device->basedev + 0, NULL, "mipp_pen0");
	if(IS_ERR_OR_NULL(device->dev)) {
		NVT_LOG("MIPP create device fail\n");
		ret = -1;
		goto err_device_create;
	}

	nvt_data->pen_pdata = pdata;
	NVT_LOG("MIPP pen device register success\n");
	return 0;

err_device_create:
	cdev_del(&device->cdev);
err_add_cdev:
	unregister_chrdev_region(device->basedev, 1);
err_alloc_region:
	class_destroy(&device->class);
err_register_class:
	device = NULL;
err_malloc_buff:
	if(pdata->buff) {
		devm_kfree(dev, pdata->buff);
		pdata->buff = NULL;
	}
err_malloc_dev:
	if(pdata->dev) {
		devm_kfree(dev, pdata->dev);
		pdata->dev = NULL;
	}
err_malloc_pdata:
	if(pdata) {
		devm_kfree(dev, pdata);
		pdata = NULL;
	}
	return ret;
}

static void nvt_pen_device_release(struct nvt_ts_data* nvt_data)
{
	struct device* dev = &nvt_data->client->dev;
	struct nvt_pen_pdata* pdata = NULL;
	struct nvt_pen_device* device = NULL;

	pdata = nvt_data->pen_pdata;
	device = nvt_data->pen_pdata->dev;
	device_destroy(&device->class, device->basedev + 0);
	cdev_del(&device->cdev);
	unregister_chrdev_region(device->basedev, 1);
	class_destroy(&device->class);
	if(pdata->buff) {
		devm_kfree(dev, pdata->buff);
		pdata->buff = NULL;
	}

	device = NULL;
	if(pdata->dev) {
		devm_kfree(dev, pdata->dev);
		pdata->dev = NULL;
	}

	if(pdata) {
		devm_kfree(dev, pdata);
		pdata = NULL;
	}
	NVT_LOG("MIPP device release success\n");
}
#endif
/* MIPP End */

/*******************************************************
Description:
	Novatek touchscreen irq enable/disable function.

return:
	n.a.
*******************************************************/
static void nvt_irq_enable(bool enable)
{
	struct irq_desc *desc;

	if (enable) {
		if (!ts->irq_enabled) {
			enable_irq(ts->client->irq);
			ts->irq_enabled = true;
		}
	} else {
		if (ts->irq_enabled) {
			disable_irq(ts->client->irq);
			ts->irq_enabled = false;
		}
	}

	desc = irq_to_desc(ts->client->irq);
	NVT_LOG("enable=%d, desc->depth=%d\n", enable, desc->depth);
}

/*******************************************************
Description:
	Novatek touchscreen spi read/write core function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
static inline int32_t spi_read_write(struct spi_device *client, uint8_t *buf, size_t len , NVT_SPI_RW rw)
{
	struct spi_message m;
	struct spi_transfer t[1] = { {0} };
	unsigned len_4X;
	size_t read_len = len - 1;

	memset(ts->xbuf, 0, len + DUMMY_BYTES);
	memcpy(ts->xbuf, buf, len);
	switch (rw) {
		case NVTREAD:
			if (read_len + 2 > 256) {
				len_4X = read_len;
				if (read_len % 4) {
					len_4X = read_len + (4 - (read_len % 4));
				}
				if (len_4X <= 256) {
					len_4X = 260;
				}

				memcpy(ts->xbuf + 1, buf, len);
				ts->xbuf[0] = 2;
				t[0].tx_buf = ts->xbuf;
				t[0].rx_buf = ts->rbuf;
				t[0].len = len_4X;
				spi_message_init(&m);
				spi_message_add_tail(&t[0], &m);
	        } else {
				t[0].tx_buf = ts->xbuf;
				t[0].rx_buf = ts->rbuf;
				t[0].len = (len + DUMMY_BYTES);
				spi_message_init(&m);
				spi_message_add_tail(&t[0], &m);
			}
			break;
		case NVTWRITE:
			t[0].tx_buf = ts->xbuf;
			t[0].len = len;
			spi_message_init(&m);
			spi_message_add_tail(&t[0], &m);
			break;
	}

	return spi_sync(client, &m);
}

/*******************************************************
Description:
	Novatek touchscreen spi read function.

return:
	Executive outcomes. 2---succeed. -5---I/O error
*******************************************************/
int32_t CTP_SPI_READ(struct spi_device *client, uint8_t *buf, uint16_t len)
{
	int32_t ret = -1;
	int32_t retries = 0;

	mutex_lock(&ts->xbuf_lock);

	buf[0] = SPI_READ_MASK(buf[0]);

	while (retries < 5) {
		ret = spi_read_write(client, buf, len, NVTREAD);
		if (ret == 0) break;
		retries++;
	}

	if (unlikely(retries == 5)) {
		NVT_ERR("read error, ret=%d\n", ret);
        ret = -EIO;
    } else {
		if (len - 1 + 2> 256)
			memcpy((buf+1), (ts->rbuf), (len-1));
		else
			memcpy((buf+1), (ts->rbuf+2), (len-1));
    }

	mutex_unlock(&ts->xbuf_lock);

	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen spi write function.

return:
	Executive outcomes. 1---succeed. -5---I/O error
*******************************************************/
int32_t CTP_SPI_WRITE(struct spi_device *client, uint8_t *buf, uint16_t len)
{
	int32_t ret = -1;
	int32_t retries = 0;

	mutex_lock(&ts->xbuf_lock);

	buf[0] = SPI_WRITE_MASK(buf[0]);

	while (retries < 5) {
		ret = spi_read_write(client, buf, len, NVTWRITE);
		if (ret == 0)	break;
		retries++;
	}

	if (unlikely(retries == 5)) {
		NVT_ERR("error, ret=%d\n", ret);
		ret = -EIO;
	}

	mutex_unlock(&ts->xbuf_lock);

	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen set index/page/addr address.

return:
	Executive outcomes. 0---succeed. -5---access fail.
*******************************************************/
int32_t nvt_set_page(uint32_t addr)
{
	uint8_t buf[4] = {0};

	buf[0] = 0xFF;	//set index/page/addr command
	buf[1] = (addr >> 15) & 0xFF;
	buf[2] = (addr >> 7) & 0xFF;

	return CTP_SPI_WRITE(ts->client, buf, 3);
}

/*******************************************************
Description:
	Novatek touchscreen write data to specify address.

return:
	Executive outcomes. 0---succeed. -5---access fail.
*******************************************************/
int32_t nvt_write_addr(uint32_t addr, uint8_t data)
{
	int32_t ret = 0;
	uint8_t buf[4] = {0};

	//---set xdata index---
	ret = nvt_set_page(addr);
	if (ret) {
		NVT_ERR("set page 0x%06X failed, ret = %d\n", addr, ret);
		return ret;
	}

	//---write data to index---
	buf[0] = addr & 0x7F;
	buf[1] = data;
	ret = CTP_SPI_WRITE(ts->client, buf, 2);
	if (ret) {
		NVT_ERR("write data to 0x%06X failed, ret = %d\n", addr, ret);
		return ret;
	}

	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen read value to specific register.

return:
	Executive outcomes. 0---succeed. -5---access fail.
*******************************************************/
int32_t nvt_read_reg(nvt_ts_reg_t reg, uint8_t *val)
{
	int32_t ret = 0;
	uint32_t addr = 0;
	uint8_t mask = 0;
	uint8_t shift = 0;
	uint8_t buf[8] = {0};
	uint8_t temp = 0;

	addr = reg.addr;
	mask = reg.mask;
	/* get shift */
	temp = reg.mask;
	shift = 0;
	while (1) {
		if ((temp >> shift) & 0x01)
			break;
		if (shift == 8) {
			NVT_ERR("mask all bits zero!\n");
			ret = -1;
			break;
		}
		shift++;
	}
	/* read the byte of the register is in */
	nvt_set_page(addr);
	buf[0] = addr & 0xFF;
	buf[1] = 0x00;
	ret = CTP_SPI_READ(ts->client, buf, 2);
	if (ret < 0) {
		NVT_ERR("CTP_SPI_READ failed!(%d)\n", ret);
		goto nvt_read_register_exit;
	}
	/* get register's value in its field of the byte */
	*val = (buf[1] & mask) >> shift;

nvt_read_register_exit:
	return ret;
}


//thp start 6.8
#define MAX_DATA_BUF 256
static int16_t integer_conver(u8* value)
{
	char* p;
	int16_t result = 0;
	NVT_LOG("nvt integer is %s\n", value);
	for (p = value; *p != '\0'; p++) {
		if (*p >= '0' && *p <= '9') {
			result = result * 10 + (*p - '0');
		} else {
			NVT_LOG("integer is %d\n", result);
			return result;
		}
	}
	NVT_LOG("integer is %d\n", result);
	return result;
}


static void nvt_parse_open_data(u8* buf, u8* input)
{
	const char* p = buf;
	bool new_data = false;
	int i = 0;
	int para_cnt = 0;
	int temp = 0;

	memset(input, 0x00, MAX_DATA_BUF);
	for (p = buf; *p != '\0'; p++) {
		if (*p >= '0' && *p <= '9') {
			temp = input[i] * 10 + (*p - '0');
			if (temp > 255)
				temp = 255;
			input[i] = temp;
			if (!new_data) {
				new_data = true;
				para_cnt++;
			}
		} else if (*p == ',' || *p == ' ') {
			if (new_data) {
				i++;
				new_data = false;
			}
		} else {
			break;
		}
	}


	for (i = 0; i < para_cnt; i++)
		NVT_LOG("zhangyanan input[i:%d]:%d \n", i, input[i]);

}

static int nvt_thp_ic_write_interfaces(u_int32_t addr, u8* value, int value_len)
{
	int i;
	int ret = 1;
	u8 input_data[MAX_DATA_BUF] = {0};
	int16_t input = 0;

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++\n");
	mutex_lock(&ts->lock);

	if (htc_ic_mode == IC_MODE_45) {
		if (check_address(addr)) {
			nvt_set_page(addr);
		} else {
			ret = nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);
		}
		nvt_parse_open_data(value, input_data);
		for(i = 0; i < value_len; i++)
			NVT_LOG("zhangyanan input[i:%d]:%d \n", i, input_data[i]);
		ret = CTP_SPI_WRITE(ts->client, input_data, value_len);
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR);
	} else {
		input = integer_conver(value);
		NVT_LOG("cmd: 0x%x input:%d\n", addr & 0xFF, input);
		nvt_set_extend_custom_cmd(addr & 0xFF, input);
	}

	mutex_unlock(&ts->lock);
	NVT_LOG("--\n");
	return ret;
}

static int nvt_thp_ic_read_interfaces(u_int32_t addr, u8* value, int value_len)
{
	int ret;

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}
	
	if (htc_ic_mode != IC_MODE_45) {
		value_len = 2;
	}

	NVT_LOG("++\n");
	mutex_lock(&ts->lock);

	if (check_address(addr)) {
		nvt_set_page(addr);
	} else {
		ret = nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);
	}

	ret = CTP_SPI_READ(ts->client, value, (int16_t)value_len);	//read data_len history
	if (check_address(addr)) {
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR);
	}

	//print all data
	NVT_LOG("read spi common command addr: 0x%x data_len:%d \n", addr, value_len);
	if (ret < 0) {
		NVT_LOG("thp ic read is failed!!\n");
		ret = -1;
		goto out;
	}

	NVT_LOG("mode:%d, addr:%x, readbuf[0]:%x, readbuf[1]:%x\n", htc_ic_mode, addr, value[0], value[1]);

out:
	mutex_unlock(&ts->lock);
	NVT_LOG("--\n");

	return ret;
}

static int nvt_htc_ic_setModeValue(common_data_t *common_data)
{
	int i = 0;
	int mode = common_data->mode;
	u8 *value = (u8*) common_data->data_buf;
	int value_len = common_data->data_len;
	u_int32_t addr;
	int ret = 0;

	addr = ts->mmap->EVENT_BUF_ADDR;
	NVT_LOG("mode:%d, value:%s, value_len:%d", mode, value, value_len);
	for (i = 0; i < value_len; i++) {
		NVT_LOG("value[i:%d]:%d", i, value[i]);
	}
	if (mode < 3000) {
		NVT_ERR("mode is error!!\n");
		return -1;
	}

	htc_ic_mode = mode;
	switch (mode)
	{
	case IC_MODE_1:
		ret = nvt_thp_ic_write_interfaces(0x02, value, value_len);
		break;
	case IC_MODE_2:
		ret = nvt_thp_ic_write_interfaces(0xff, value, value_len);
		break;
	case IC_MODE_3:
		ret = nvt_thp_ic_write_interfaces(0xff, value, value_len);
		break;
	case IC_MODE_4:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_5:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_6:
		ret = nvt_thp_ic_write_interfaces(0x1A, value, value_len);
		break;
	case IC_MODE_7:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_8:
		ret = nvt_thp_ic_write_interfaces(0x09, value, value_len);
		break;
	case IC_MODE_9:
		ret = nvt_thp_ic_write_interfaces(0x08, value, value_len);
		break;
	case IC_MODE_10:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_11:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_12:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_13:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_14:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_15:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_16:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_17:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_18:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_19:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_20:
		ret = nvt_thp_ic_write_interfaces(0x10, value, value_len);
		break;
	case IC_MODE_21:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_22:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_23:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_24:
		ret = nvt_thp_ic_write_interfaces(0x11, value, value_len);
		break;
	case IC_MODE_25:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_26:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_27:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_28:
		ret = nvt_thp_ic_write_interfaces(0x05, value, value_len);
		break;
	case IC_MODE_29:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_30:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_31:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_32:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_33:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_34:
		ret = nvt_thp_ic_write_interfaces(0x13, value, value_len);
		break;
	case IC_MODE_35:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_36:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_37:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_38:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_39:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_40:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_41:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_42:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	case IC_MODE_43:
		ret = nvt_thp_ic_write_interfaces(0x14, value, value_len);
		break;
	case IC_MODE_44:
		ret = nvt_thp_ic_write_interfaces(0x06, value, value_len);
		break;
	case IC_MODE_45:
		ret = nvt_thp_ic_write_interfaces(addr, value, value_len);
		break;
	default:
		break;
	}

	return ret;
}

static int nvt_htc_ic_getModeValue(common_data_t *common_data)
{
	u_int32_t addr;
	int mode = common_data->mode;
	u8 *value = (u8*) common_data->data_buf;
	int value_len = common_data->data_len;

	addr = ts->mmap->EVENT_BUF_ADDR;
	NVT_LOG("mode:%d, value:%s, value_len:%d", mode, value, value_len);
	if (mode < 3000) {
		NVT_ERR("mode is error!!\n");
		return -1;
	}
	htc_ic_mode = mode;
	switch (mode)
	{
	case IC_MODE_1:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_2:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_3:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_4:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_5:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_6:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_7:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_8:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_9:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_10:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_11:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_12:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_13:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_14:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_15:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_16:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_17:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_18:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_19:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_20:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_21:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_22:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_23:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_24:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_25:
		nvt_thp_ic_read_interfaces(0x12, value, value_len);
		break;
	case IC_MODE_26:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_27:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_28:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_29:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_30:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_31:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_32:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_33:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_34:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_35:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_36:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_37:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_38:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_39:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_40:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_41:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_42:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_43:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_44:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	case IC_MODE_45:
		nvt_thp_ic_read_interfaces(addr, value, value_len);
		break;
	default:
		break;
	}

	return 0;
}
//thp end 6.8

/*******************************************************
Description:
	Novatek touchscreen write value to specific register.

return:
	Executive outcomes. 0---succeed. -5---access fail.
*******************************************************/
int32_t nvt_write_reg(nvt_ts_reg_t reg, uint8_t val)
{
	int32_t ret = 0;
	uint32_t addr = 0;
	uint8_t mask = 0;
	uint8_t shift = 0;
	uint8_t buf[8] = {0};
	uint8_t temp = 0;

	addr = reg.addr;
	mask = reg.mask;
	/* get shift */
	temp = reg.mask;
	shift = 0;
	while (1) {
		if ((temp >> shift) & 0x01)
			break;
		if (shift == 8) {
			NVT_ERR("mask all bits zero!\n");
			break;
		}
		shift++;
	}
	/* read the byte including this register */
	nvt_set_page(addr);
	buf[0] = addr & 0xFF;
	buf[1] = 0x00;
	ret = CTP_SPI_READ(ts->client, buf, 2);
	if (ret < 0) {
		NVT_ERR("CTP_SPI_READ failed!(%d)\n", ret);
		goto nvt_write_register_exit;
	}
	/* set register's value in its field of the byte */
	temp = buf[1] & (~mask);
	temp |= ((val << shift) & mask);
	/* write back the whole byte including this register */
	buf[0] = addr & 0xFF;
	buf[1] = temp;
	ret = CTP_SPI_WRITE(ts->client, buf, 2);
	if (ret < 0) {
		NVT_ERR("CTP_SPI_WRITE failed!(%d)\n", ret);
		goto nvt_write_register_exit;
	}

nvt_write_register_exit:
	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen clear status & enable fw crc function.

return:
	N/A.
*******************************************************/
void nvt_fw_crc_enable(void)
{
	uint8_t buf[4] = {0};

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR);

	//---clear fw reset status---
	buf[0] = EVENT_MAP_RESET_COMPLETE & (0x7F);
	buf[1] = 0x00;
	CTP_SPI_WRITE(ts->client, buf, 2);

	//---enable fw crc---
	buf[0] = EVENT_MAP_HOST_CMD & (0x7F);
	buf[1] = 0xAE;	//enable fw crc command
	CTP_SPI_WRITE(ts->client, buf, 2);
}

/*******************************************************
Description:
	Novatek touchscreen set boot ready function.

return:
	N/A.
*******************************************************/
void nvt_boot_ready(void)
{
	//---write BOOT_RDY status cmds---
	nvt_write_addr(ts->mmap->BOOT_RDY_ADDR, 1);

	mdelay(5);
}

/*******************************************************
Description:
	Novatek touchscreen enable auto copy mode function.

return:
	N/A.
*******************************************************/
void nvt_tx_auto_copy_mode(void)
{
	if (ts->auto_copy == CHECK_SPI_DMA_TX_INFO) {
		//---write TX_AUTO_COPY_EN cmds---
		nvt_write_addr(ts->mmap->TX_AUTO_COPY_EN, 0x69);
	} else if (ts->auto_copy == CHECK_TX_AUTO_COPY_EN) {
		//---write SPI_MST_AUTO_COPY cmds---
		nvt_write_addr(ts->mmap->TX_AUTO_COPY_EN, 0x56);
	}

	NVT_ERR("tx auto copy mode %d enable\n", ts->auto_copy);
}

/*******************************************************
Description:
	Novatek touchscreen check spi dma tx info function.

return:
	Executive outcomes. 0---succeed. -1---fail.
*******************************************************/
static int32_t nvt_check_spi_dma_tx_info(void)
{
	uint8_t buf[8] = {0};
	int32_t i = 0;
	const int32_t retry = 200;

	if (ts->mmap->SPI_DMA_TX_INFO == 0) {
		NVT_ERR("error, SPI_DMA_TX_INFO = 0\n");
		return -1;
	}

	for (i = 0; i < retry; i++) {
		//---set xdata index to SPI_DMA_TX_INFO---
		nvt_set_page(ts->mmap->SPI_DMA_TX_INFO);

		//---read spi dma status---
		buf[0] = ts->mmap->SPI_DMA_TX_INFO & 0x7F;
		buf[1] = 0xFF;
		CTP_SPI_READ(ts->client, buf, 2);

		if (buf[1] == 0x00)
			break;

		usleep_range(1000, 1000);
	}

	if (i >= retry) {
		NVT_ERR("failed, i=%d, buf[1]=0x%02X\n", i, buf[1]);
		return -1;
	} else {
		return 0;
	}
}

/*******************************************************
Description:
	Novatek touchscreen check tx auto copy state function.

return:
	Executive outcomes. 0---succeed. -1---fail.
*******************************************************/
static int32_t nvt_check_tx_auto_copy(void)
{
	uint8_t buf[8] = {0};
	int32_t i = 0;
	const int32_t retry = 200;

	if (ts->mmap->TX_AUTO_COPY_EN == 0) {
		NVT_ERR("error, TX_AUTO_COPY_EN = 0\n");
		return -1;
	}

	for (i = 0; i < retry; i++) {
		//---set xdata index to SPI_MST_AUTO_COPY---
		nvt_set_page(ts->mmap->TX_AUTO_COPY_EN);

		//---read auto copy status---
		buf[0] = ts->mmap->TX_AUTO_COPY_EN & 0x7F;
		buf[1] = 0xFF;
		CTP_SPI_READ(ts->client, buf, 2);

		if (buf[1] == 0x00)
			break;

		usleep_range(1000, 1000);
	}

	if (i >= retry) {
		NVT_ERR("failed, i=%d, buf[1]=0x%02X\n", i, buf[1]);
		return -1;
	} else {
		return 0;
	}
}

/*******************************************************
Description:
	Novatek touchscreen wait auto copy finished function.

return:
	Executive outcomes. 0---succeed. -1---fail.
*******************************************************/
int32_t nvt_wait_auto_copy(void)
{
	if (ts->auto_copy == CHECK_SPI_DMA_TX_INFO) {
		return nvt_check_spi_dma_tx_info();
	} else if (ts->auto_copy == CHECK_TX_AUTO_COPY_EN) {
		return nvt_check_tx_auto_copy();
	} else {
		NVT_ERR("failed, not support mode %d!\n", ts->auto_copy);
		return -1;
	}
}

/*******************************************************
Description:
	Novatek touchscreen reset MCU then into idle mode
	function.

return:
	n.a.
*******************************************************/
void nvt_sw_reset_idle(void)
{
	//---MCU idle cmds to SWRST_SIF_ADDR---
	nvt_write_addr(ts->swrst_sif_addr, 0xAA);

	msleep(35);
}

/*******************************************************
Description:
	Novatek touchscreen reset MCU (boot) function.

return:
	n.a.
*******************************************************/
void nvt_bootloader_reset(void)
{
	//---reset cmds to SWRST_SIF_ADDR---
	nvt_write_addr(ts->swrst_sif_addr, 0x69);

	mdelay(35);	//wait tBRST2FR after Bootload RST

	NVT_LOG("end\n");
}

/*******************************************************
Description:
	Novatek touchscreen bootloader reset and RESX decouple function.

return:
	N/A.
*******************************************************/
void nvt_bootloader_reset_resx_decouple(void)
{
	uint8_t buf[8] = {0};

	NVT_LOG("++\n");

	//---reset cmds to SWRST_SIF_ADDR---
	nvt_write_addr(ts->swrst_sif_addr, 0x69);

	if (ts->mmap->RESX_MASK_PSW_ADDR) {
		udelay(500);

		/* set RESX decouple */
		nvt_set_page(ts->mmap->RESX_MASK_PSW_ADDR);
		buf[0] = ts->mmap->RESX_MASK_PSW_ADDR & (0x7F);
		buf[1] = 0xAA;
		buf[2] = 0x55;
		CTP_SPI_WRITE(ts->client, buf, 3);
	}

	mdelay(35);	//wait tBRST2FR after Bootload RST

	NVT_LOG("--\n");
}

/*******************************************************
Description:
	Novatek touchscreen set RESX couple function.

return:
	N/A.
*******************************************************/
static void nvt_set_resx_couple(void)
{
	uint8_t buf[8] = {0};
	uint32_t i;
	const int32_t retry = 3;

	NVT_LOG("++\n");

	if (ts->mmap->RESX_MASK_PSW_ADDR) {
		for (i = 0; i < retry; i++) {
			nvt_set_page(ts->mmap->RESX_MASK_PSW_ADDR);
			buf[0] = ts->mmap->RESX_MASK_PSW_ADDR & (0x7F);
			buf[1] = 0x00;
			buf[2] = 0x00;
			CTP_SPI_WRITE(ts->client, buf, 3);

			buf[0] = ts->mmap->RESX_MASK_PSW_ADDR & (0x7F);
			buf[1] = 0xFF;
			buf[2] = 0xFF;
			CTP_SPI_READ(ts->client, buf, 3);

			NVT_LOG("i=%d, buf[1]=0x%02X, buf[2]=0x%02X\n", i, buf[1], buf[2]);
			if ((buf[1] == 0x00) && (buf[2] == 0x00))
				break;

			usleep_range(25000, 25100);
		}
	}

	NVT_LOG("--\n");
}

/*******************************************************
Description:
	Novatek touchscreen clear FW status function.

return:
	Executive outcomes. 0---succeed. -1---fail.
*******************************************************/
int32_t nvt_clear_fw_status(void)
{
	uint8_t buf[8] = {0};
	int32_t i = 0;
	const int32_t retry = 20;

	for (i = 0; i < retry; i++) {
		//---set xdata index to EVENT BUF ADDR---
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE);

		//---clear fw status---
		buf[0] = EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE;
		buf[1] = 0x00;
		CTP_SPI_WRITE(ts->client, buf, 2);

		//---read fw status---
		buf[0] = EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE;
		buf[1] = 0xFF;
		CTP_SPI_READ(ts->client, buf, 2);

		if (buf[1] == 0x00)
			break;

		usleep_range(10000, 10000);
	}

	if (i >= retry) {
		NVT_ERR("failed, i=%d, buf[1]=0x%02X\n", i, buf[1]);
		return -1;
	} else {
		return 0;
	}
}

/*******************************************************
Description:
	Novatek touchscreen check FW status function.

return:
	Executive outcomes. 0---succeed. -1---failed.
*******************************************************/
int32_t nvt_check_fw_status(void)
{
	uint8_t buf[8] = {0};
	int32_t i = 0;
	const int32_t retry = 50;

	usleep_range(20000, 20000);

	for (i = 0; i < retry; i++) {
		//---set xdata index to EVENT BUF ADDR---
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE);

		//---read fw status---
		buf[0] = EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE;
		buf[1] = 0x00;
		CTP_SPI_READ(ts->client, buf, 2);

		if ((buf[1] & 0xF0) == 0xA0)
			break;

		usleep_range(10000, 10000);
	}

	if (i >= retry) {
		NVT_ERR("failed, i=%d, buf[1]=0x%02X\n", i, buf[1]);
		return -1;
	} else {
		return 0;
	}
}

/*******************************************************
Description:
	Novatek touchscreen check FW reset state function.

return:
	Executive outcomes. 0---succeed. -1---failed.
*******************************************************/
int32_t nvt_check_fw_reset_state(RST_COMPLETE_STATE check_reset_state)
{
	uint8_t buf[8] = {0};
	int32_t ret = 0;
	int32_t retry = 0;
	int32_t retry_max = (check_reset_state == RESET_STATE_INIT) ? 10 : 50;

	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_RESET_COMPLETE);

	while (1) {
		//---read reset state---
		buf[0] = EVENT_MAP_RESET_COMPLETE;
		buf[1] = 0x00;
		CTP_SPI_READ(ts->client, buf, 6);

		if ((buf[1] >= check_reset_state) && (buf[1] <= RESET_STATE_MAX)) {
			ret = 0;
			break;
		}

		retry++;
		if(unlikely(retry > retry_max)) {
			NVT_ERR("error, retry=%d, buf[1]=0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X\n",
				retry, buf[1], buf[2], buf[3], buf[4], buf[5]);
			ret = -1;
			break;
		}

		usleep_range(10000, 10000);
	}

	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen query firmware config.
	function.

return:
	Executive outcomes. 0---success. negative---fail.
*******************************************************/
static int32_t nvt_query_fw_config(uint8_t segment, uint8_t offset, uint8_t *configs, uint8_t len)
{
	int32_t ret = 0;
	uint8_t buf[16] = {0};
	int32_t i = 0;
	const int32_t retry = 10;

	if (offset > 7 || len > 8) {
		NVT_ERR("offset=%d, len=%d\n", offset, len);
		ret = -EINVAL;
		goto out;
	}

	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);
	buf[0] = EVENT_MAP_HOST_CMD;
	buf[1] = 0x67; /* query cmd */
	buf[2] = 0x00; /* clear handshake fw status */
	buf[3] = 0x01; /* query extend config. */
	buf[4] = segment; /* query which segment */
	CTP_SPI_WRITE(ts->client, buf, 5);

	usleep_range(10000, 10000);

	for (i = 0; i < retry; i++) {
		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0x00;
		buf[2] = 0x00;
		CTP_SPI_READ(ts->client, buf, 13);

		if (buf[1] == 0xFB)
			break;
		if (buf[2] == 0xA0)
			break;
		usleep_range(1000,1000);
	}

	if (unlikely(i >= retry)) {
		NVT_ERR("query failed, segment=%d, buf[1]=0x%02X, buf[2]=0x%02X\n",
				segment, buf[1], buf[2]);
		ret = -1;
	} else if (buf[1] == 0xFB) {
		NVT_ERR("query cmd / extend config / segment not support by this FW, segment=%d\n",
				segment);
		ret = -1;
	} else {
		memcpy(configs, buf + 5 + offset, len);
		for (i = 0; i < len; i++)
			printk("0x%02X, ", *(configs + i));
		printk("\n");
		ret = 0;
	}

out:
	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen get firmware related information
	function.

return:
	Executive outcomes. 0---success. -1---fail.
*******************************************************/
int32_t nvt_get_fw_info(void)
{
	uint8_t buf[64] = {0};
	uint32_t retry_count = 0;
	int32_t ret = 0;
	uint8_t configs[8] = {0};

info_retry:
	//---set xdata index to EVENT BUF ADDR---
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_FWINFO);

	//---read fw info---
	buf[0] = EVENT_MAP_FWINFO;
	CTP_SPI_READ(ts->client, buf, 39);
	if ((buf[1] + buf[2]) != 0xFF) {
		NVT_ERR("FW info is broken! fw_ver=0x%02X, ~fw_ver=0x%02X\n", buf[1], buf[2]);
		if (retry_count < 3) {
			retry_count++;
			NVT_ERR("retry_count=%d\n", retry_count);
			goto info_retry;
		} else {
			ts->fw_ver = 0;
			NVT_ERR("Set default fw_ver=%d\n", ts->fw_ver);
			ret = -1;
			goto out;
		}
	}
	ts->fw_ver = buf[1];
	ts->x_num = buf[3];
	ts->y_num = buf[4];
	ts->fw_type = buf[14];
	ts->query_config_ver = (uint16_t)((buf[20] << 8) | buf[19]);
	ts->nvt_pid = (uint16_t)((buf[36] << 8) | buf[35]);

	NVT_LOG("fw_ver=0x%02X, fw_type=0x%02X, PID=0x%04X\n", ts->fw_ver, buf[14], ts->nvt_pid);

	if (ts->pen_support) {
		NVT_LOG("query config version: 0x%04X\n", ts->query_config_ver);
		if (ts->query_config_ver == 0x01) {
			if (nvt_query_fw_config(1, 0, configs, 8)) {
				ret = -1;
				goto out;
			}
			ts->pen_x_num_x = configs[0];
			ts->pen_x_num_y = configs[1];
			ts->pen_y_num_x = configs[2];
			ts->pen_y_num_y = configs[3];
		}
		NVT_LOG("pen_x_num_x=%d, pen_x_num_y=%d\n", ts->pen_x_num_x, ts->pen_x_num_y);
		NVT_LOG("pen_y_num_x=%d, pen_y_num_y=%d\n", ts->pen_y_num_x, ts->pen_y_num_y);
	}

	ret = 0;
out:

	return ret;
}

//thp start 6.8
/*******************************************************
Description:
	get xiaomi thp poll info 

return:
*******************************************************/
#if TOUCH_THP_SUPPORT
#define XM_HTC_POLL_INFO_LEN 39
int32_t nvt_get_xm_htc_poll_info(void)
{
	int32_t ret;
	uint8_t buf[XM_HTC_POLL_INFO_LEN + 1 + DUMMY_BYTES] = {0};
	int32_t i;

	nvt_set_page(ts->mmap->XM_HTC_POLL_INFO_ADDR);
	buf[0] = ts->mmap->XM_HTC_POLL_INFO_ADDR & 0x7F;
	ret = CTP_SPI_READ(ts->client, buf, XM_HTC_POLL_INFO_LEN + 1);
	if (ret) {
		NVT_ERR("CTP_SPI_READ failed!(%d)\n", ret);
		goto out;
	}
	// ToDo: memcpy(xm_htc_poll_info_buf, buf + 1, sizeof(struct xm_htc_poll_info));

	ts->frame_len = *((uint16_t *)(buf + 1 + 2));
	if (ts->frame_len > XM_HTC_DEFAULT_FRAME_LEN) {
		NVT_ERR("get frame_len = %d > %d! set frame_len = %d.\n",
				ts->frame_len, XM_HTC_DEFAULT_FRAME_LEN, XM_HTC_DEFAULT_FRAME_LEN);
		ts->frame_len = XM_HTC_DEFAULT_FRAME_LEN;
	}

	// temporarily debug print
	NVT_LOG("nvt-ts: frame_len = %d  Xiaomi Host Touch Polling Info \n", ts->frame_len);
	for (i = 0; i < XM_HTC_POLL_INFO_LEN; i++) {
		if ((i + 1) % 8 == 0)
			printk("%02X\n", buf[1 + i]);
		else
			printk("%02X ", buf[1 + i]);
	}
	printk("\n");
	// temporarily debug print

	ret = 0;
out:
	nvt_set_page(ts->mmap->EVENT_BUF_ADDR);

	return ret;
}
static void nvt_thp_signal_work(struct work_struct *work)
{

	if (!ts) {
		NVT_ERR("core data not init\n");
		return;
	}
	if (!ts->enable_touch_raw) {
		NVT_ERR("not enable touch raw\n");
		return;
	}
#ifdef CONFIG_FACTORY_BUILD
	{
		int fod_en = 1;
		NVT_LOG("notify fod enable to hal\n");
		add_common_data_to_buf(0, SET_CUR_VALUE, DATA_MODE_10, 1, &fod_en);
	}
#endif
}
#endif /* #if TOUCH_THP_SUPPORT */
//thp end 6.8

/*******************************************************
  Create Device Node (Proc Entry)
*******************************************************/
#if NVT_TOUCH_PROC
static struct proc_dir_entry *NVT_proc_entry;
#define DEVICE_NAME	"NVTSPI"

/*******************************************************
Description:
	Novatek touchscreen /proc/NVTSPI read function.

return:
	Executive outcomes. 2---succeed. -5,-14---failed.
*******************************************************/
static ssize_t nvt_flash_read(struct file *file, char __user *buff, size_t count, loff_t *offp)
{
	uint8_t *str = NULL;
	int32_t ret = 0;
	int32_t retries = 0;
	int8_t spi_wr = 0;
	uint8_t *buf;

	if ((count > NVT_TRANSFER_LEN + 3) || (count < 3)) {
		NVT_ERR("invalid transfer len!\n");
		return -EFAULT;
	}

	/* allocate buffer for spi transfer */
	str = (uint8_t *)kzalloc((count), GFP_KERNEL);
	if(str == NULL) {
		NVT_ERR("kzalloc for buf failed!\n");
		ret = -ENOMEM;
		goto kzalloc_failed;
	}

	buf = (uint8_t *)kzalloc((count), GFP_KERNEL | GFP_DMA);
	if(buf == NULL) {
		NVT_ERR("kzalloc for buf failed!\n");
		ret = -ENOMEM;
		kfree(str);
		str = NULL;
		goto kzalloc_failed;
	}

	if (copy_from_user(str, buff, count)) {
		NVT_ERR("copy from user error\n");
		ret = -EFAULT;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	/*
	 * stop esd check work to avoid case that 0x77 report righ after here to enable esd check again
	 * finally lead to trigger esd recovery bootloader reset
	 */
	cancel_delayed_work_sync(&nvt_esd_check_work);
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	spi_wr = str[0] >> 7;
	memcpy(buf, str+2, ((str[0] & 0x7F) << 8) | str[1]);

	if (spi_wr == NVTWRITE) {	//SPI write
		while (retries < 20) {
			ret = CTP_SPI_WRITE(ts->client, buf, ((str[0] & 0x7F) << 8) | str[1]);
			if (!ret)
				break;
			else
				NVT_ERR("error, retries=%d, ret=%d\n", retries, ret);

			retries++;
		}

		if (unlikely(retries == 20)) {
			NVT_ERR("error, ret = %d\n", ret);
			ret = -EIO;
			goto out;
		}
	} else if (spi_wr == NVTREAD) {	//SPI read
		while (retries < 20) {
			ret = CTP_SPI_READ(ts->client, buf, ((str[0] & 0x7F) << 8) | str[1]);
			if (!ret)
				break;
			else
				NVT_ERR("error, retries=%d, ret=%d\n", retries, ret);

			retries++;
		}

		memcpy(str+2, buf, ((str[0] & 0x7F) << 8) | str[1]);
		// copy buff to user if spi transfer
		if (retries < 20) {
			if (copy_to_user(buff, str, count)) {
				ret = -EFAULT;
				goto out;
			}
		}

		if (unlikely(retries == 20)) {
			NVT_ERR("error, ret = %d\n", ret);
			ret = -EIO;
			goto out;
		}
	} else {
		NVT_ERR("Call error, str[0]=%d\n", str[0]);
		ret = -EFAULT;
		goto out;
	}

out:
	kfree(str);
	kfree(buf);
kzalloc_failed:
	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen /proc/NVTSPI open function.

return:
	Executive outcomes. 0---succeed. -12---failed.
*******************************************************/
static int32_t nvt_flash_open(struct inode *inode, struct file *file)
{
	struct nvt_flash_data *dev;

	dev = kmalloc(sizeof(struct nvt_flash_data), GFP_KERNEL);
	if (dev == NULL) {
		NVT_ERR("Failed to allocate memory for nvt flash data\n");
		return -ENOMEM;
	}

	ts->nvt_tool_in_use = true;

	rwlock_init(&dev->lock);
	file->private_data = dev;

	return 0;
}

/*******************************************************
Description:
	Novatek touchscreen /proc/NVTSPI close function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
static int32_t nvt_flash_close(struct inode *inode, struct file *file)
{
	struct nvt_flash_data *dev = file->private_data;

	if (dev)
		kfree(dev);

	ts->nvt_tool_in_use = false;

	return 0;
}

#ifdef HAVE_PROC_OPS
static const struct proc_ops nvt_flash_fops = {
	.proc_open = nvt_flash_open,
	.proc_release = nvt_flash_close,
	.proc_read = nvt_flash_read,
};
#else
static const struct file_operations nvt_flash_fops = {
	.owner = THIS_MODULE,
	.open = nvt_flash_open,
	.release = nvt_flash_close,
	.read = nvt_flash_read,
};
#endif

/*******************************************************
Description:
	Novatek touchscreen /proc/NVTSPI initial function.

return:
	Executive outcomes. 0---succeed. -12---failed.
*******************************************************/
static int32_t nvt_flash_proc_init(void)
{
	NVT_proc_entry = proc_create(DEVICE_NAME, 0444, NULL,&nvt_flash_fops);
	if (NVT_proc_entry == NULL) {
		NVT_ERR("Failed!\n");
		return -ENOMEM;
	} else {
		NVT_LOG("Succeeded!\n");
	}

	NVT_LOG("============================================================\n");
	NVT_LOG("Create /proc/%s\n", DEVICE_NAME);
	NVT_LOG("============================================================\n");

	return 0;
}

/*******************************************************
Description:
	Novatek touchscreen /proc/NVTSPI deinitial function.

return:
	n.a.
*******************************************************/
static void nvt_flash_proc_deinit(void)
{
	if (NVT_proc_entry != NULL) {
		remove_proc_entry(DEVICE_NAME, NULL);
		NVT_proc_entry = NULL;
		NVT_LOG("Removed /proc/%s\n", DEVICE_NAME);
	}
}
#endif

#if WAKEUP_GESTURE
#define GESTURE_WORD_C          12
#define GESTURE_WORD_W          13
#define GESTURE_WORD_V          14
#define GESTURE_DOUBLE_CLICK    15
#define GESTURE_WORD_Z          16
#define GESTURE_WORD_M          17
#define GESTURE_WORD_O          18
#define GESTURE_WORD_e          19
#define GESTURE_WORD_S          20
#define GESTURE_SLIDE_UP        21
#define GESTURE_SLIDE_DOWN      22
#define GESTURE_SLIDE_LEFT      23
#define GESTURE_SLIDE_RIGHT     24
#define GESTURE_SINGLE_CLICK    25
#define GESTURE_FOD             30
/* customized gesture id */
#define DATA_PROTOCOL           30

/* function page definition */
#define FUNCPAGE_GESTURE         1

#define FOD_DOWN 1
#define FOD_UP 2

/*******************************************************
Description:
	Novatek touchscreen wake up gesture key report function.

return:
	n.a.
*******************************************************/
static void nvt_ts_wakeup_gesture_report(uint8_t gesture_id, uint8_t *data)
{
	uint32_t keycode = 0;
	uint8_t func_type = data[2];
	uint8_t func_id = data[3];
	uint8_t fod_status;
	uint32_t input_x;
	uint32_t input_y;

	/* support fw specifal data protocol */
	if ((gesture_id == DATA_PROTOCOL) && (func_type == FUNCPAGE_GESTURE)) {
		gesture_id = func_id;
	} else if (gesture_id > DATA_PROTOCOL) {
		//NVT_ERR("gesture_id %d is invalid, func_type=%d, func_id=%d\n", gesture_id, func_type, func_id);
		return;
	}

	//NVT_LOG("gesture_id = %d\n", gesture_id);

	switch (gesture_id) {
		case GESTURE_WORD_C:
			NVT_LOG("Gesture : Word-C.\n");
			keycode = gesture_key_array[0];
			break;
		case GESTURE_WORD_W:
			NVT_LOG("Gesture : Word-W.\n");
			keycode = gesture_key_array[1];
			break;
		case GESTURE_WORD_V:
			NVT_LOG("Gesture : Word-V.\n");
			keycode = gesture_key_array[2];
			break;
		case GESTURE_DOUBLE_CLICK:
			if (driver_get_touch_mode(TOUCH_ID, DATA_MODE_17) != 0) {
				NVT_LOG("nonui_status is one/two, don't report key wakeup\n");
				return;
			}
			if (ts->gesture_command & 0x01) {
				NVT_LOG("Gesture : Double Click.\n");
				keycode = gesture_key_array[3];
			} else {
				NVT_LOG("Gesture : Double Click Not Enable.\n");
				keycode = 0;
			}
			break;
		case GESTURE_WORD_Z:
			NVT_LOG("Gesture : Word-Z.\n");
			keycode = gesture_key_array[4];
			break;
		case GESTURE_WORD_M:
			NVT_LOG("Gesture : Word-M.\n");
			keycode = gesture_key_array[5];
			break;
		case GESTURE_WORD_O:
			NVT_LOG("Gesture : Word-O.\n");
			keycode = gesture_key_array[6];
			break;
		case GESTURE_WORD_e:
			NVT_LOG("Gesture : Word-e.\n");
			keycode = gesture_key_array[7];
			break;
		case GESTURE_WORD_S:
			NVT_LOG("Gesture : Word-S.\n");
			keycode = gesture_key_array[8];
			break;
		case GESTURE_SLIDE_UP:
			NVT_LOG("Gesture : Slide UP.\n");
			keycode = gesture_key_array[9];
			break;
		case GESTURE_SLIDE_DOWN:
			NVT_LOG("Gesture : Slide DOWN.\n");
			keycode = gesture_key_array[10];
			break;
		case GESTURE_SLIDE_LEFT:
			NVT_LOG("Gesture : Slide LEFT.\n");
			keycode = gesture_key_array[11];
			break;
		case GESTURE_SLIDE_RIGHT:
			NVT_LOG("Gesture : Slide RIGHT.\n");
			keycode = gesture_key_array[12];
			break;
		case GESTURE_SINGLE_CLICK:
			if (driver_get_touch_mode(TOUCH_ID, DATA_MODE_17) != 0) {
				NVT_LOG("nonui_status is one/two, don't report key goto\n");
				return;
			}
			if (ts->gesture_command & 0x02) {
				NVT_LOG("Gesture : Single Click.\n");
				keycode = gesture_key_array[13];
			} else {
				NVT_LOG("Gesture : Single Click Not Enable.\n");
				keycode = 0;
			}
			break;
		case GESTURE_FOD:
			if (driver_get_touch_mode(TOUCH_ID, DATA_MODE_17) == 2) {
				NVT_LOG("nonui_status is two, don't report FOD event \n");
				return;
			}
			fod_status = data[4];
			input_x = (uint16_t)((data[5] << 8) | data[6]);
			input_y = (uint16_t)((data[7] << 8) | data[8]);
			if (fod_status == FOD_DOWN || fod_status == FOD_UP) {
				NVT_LOG("get FOD event, fod_status=%d, display_suspend_ready=%d\n", fod_status, ts->display_suspend_ready);
				// report FOD event.
				if (ts->gesture_command & 0x04) {
					if(ts->display_suspend_ready == true){
						if (fod_status == FOD_DOWN) {
							if(!ts->fod_finger) {
								NVT_LOG("Gesture : FOD Down, input_x=%d, input_y=%d.\n", input_x, input_y);
							}
							nvt_ts_fod_down_report(input_x * SUPER_RESOLUTION_FACOTR, input_y * SUPER_RESOLUTION_FACOTR);
						} else if (fod_status == FOD_UP) {
							if (ts->fod_finger) {
								NVT_LOG("Gesture : FOD Up, fod_id:%d\n", TOUCH_FOD_ID);
								nvt_ts_fod_up_report();
							}
						}
					}else{
						NVT_LOG("display suspend not ready\n");
					}

				} else {
					NVT_LOG("Gesture : FOD Not Enable.\n");
				}
			}
			break;
		default:
			break;
	}

	if (keycode > 0) {
		input_report_key(ts->input_dev, keycode, 1);
		input_sync(ts->input_dev);
		input_report_key(ts->input_dev, keycode, 0);
		input_sync(ts->input_dev);
	}
}

void nvt_ts_fod_down_report(uint32_t fod_x, uint32_t fod_y)
{
	//update_fod_press_status(1);
	ts->fod_finger = true;
	/*report input event*/
	input_mt_slot(ts->input_dev, TOUCH_FOD_ID);
	input_mt_report_slot_state(ts->input_dev, MT_TOOL_FINGER, 1);
	input_report_key(ts->input_dev, BTN_TOUCH, 1);
	input_report_key(ts->input_dev, BTN_INFO, 1);
	input_report_key(ts->input_dev, BTN_TOOL_FINGER, 1);
	input_report_abs(ts->input_dev, ABS_MT_POSITION_X, fod_x);
	input_report_abs(ts->input_dev, ABS_MT_POSITION_Y, fod_y);
	input_sync(ts->input_dev);
}

void nvt_ts_fod_up_report(void)
{
	input_mt_slot(ts->input_dev, TOUCH_FOD_ID);
	input_mt_report_slot_state(ts->input_dev, MT_TOOL_FINGER, 0);
	input_report_key(ts->input_dev, BTN_TOUCH, 0);
	input_report_key(ts->input_dev, BTN_INFO, 0);
	input_report_key(ts->input_dev, BTN_TOOL_FINGER, 0);
	input_sync(ts->input_dev);
    //update_fod_press_status(0);
	ts->fod_finger = false;
}

static void nvt_ts_pen_wakeup_gesture_report(uint8_t pen_gesture_id)
{
	NVT_LOG("pen_gesture_id = %d\n", pen_gesture_id);

	switch (pen_gesture_id) {
		case GESTURE_SINGLE_CLICK:
			NVT_LOG("Gesture : Pen Single Click.\n");
			if (ts->gesture_command & 0x02) {
				//pen down
				input_report_abs(ts->pen_input_dev, ABS_X, 1);
				input_report_abs(ts->pen_input_dev, ABS_Y, 1);
				input_report_abs(ts->pen_input_dev, ABS_PRESSURE, 1);
				input_report_key(ts->pen_input_dev, BTN_TOUCH, 1);
				input_report_abs(ts->pen_input_dev, ABS_TILT_X, 1);
				input_report_abs(ts->pen_input_dev, ABS_TILT_Y, 1);
				input_report_abs(ts->pen_input_dev, ABS_DISTANCE, 0);
				input_report_key(ts->pen_input_dev, BTN_TOOL_PEN, 1);
				input_sync(ts->pen_input_dev);
				//pen release
				input_report_abs(ts->pen_input_dev, ABS_X, 0);
				input_report_abs(ts->pen_input_dev, ABS_Y, 0);
				input_report_abs(ts->pen_input_dev, ABS_PRESSURE, 0);
				input_report_abs(ts->pen_input_dev, ABS_TILT_X, 0);
				input_report_abs(ts->pen_input_dev, ABS_TILT_Y, 0);
				input_report_abs(ts->pen_input_dev, ABS_DISTANCE, 1);
				input_report_key(ts->pen_input_dev, BTN_TOUCH, 0);
				input_report_key(ts->pen_input_dev, BTN_TOOL_PEN, 0);
				input_sync(ts->pen_input_dev);
			} else {
				NVT_LOG("Gesture : Pen Click Not Enable.\n");
			}
			break;
		default:
			break;
	}
}
#endif

/*******************************************************
Description:
	Novatek touchscreen parse device tree function.

return:
	n.a.
*******************************************************/
#ifdef CONFIG_OF
static int32_t nvt_parse_dt(struct device *dev)
{
	struct device_node *np = dev->of_node;
	int32_t ret = 0;

#if defined(TOUCH_PLATFORM_XRING)
	ts->panel = NULL;
	char *property_name = "dsi-panel";
	struct device_node *node;
    int count = 0;
	int i = 0;

	NVT_LOG("start recive panel");

	count = of_count_phandle_with_args(np,  property_name, NULL);
	for (i = 0; i < count; i++) {
		node = of_parse_phandle(np, property_name, i);
		ts->panel = of_drm_find_panel(node);
		if (!IS_ERR(ts->panel)) {
			break;
		} else {
			ts->panel = NULL;
			of_node_put(node);
		}
	}
#endif

#if NVT_TOUCH_SUPPORT_HW_RST
	ts->tp_reset_gpio = of_get_named_gpio(np, "novatek,tp-reset-gpio", 0);
	NVT_LOG("novatek,tp-reset-gpio=%d\n", ts->tp_reset_gpio);
#endif
	ts->irq_gpio = of_get_named_gpio(np, "novatek,irq-gpio", 0);
	NVT_LOG("novatek,irq-gpio=%d\n", ts->irq_gpio);

	ts->pen_support = of_property_read_bool(np, "novatek,pen-support");
	NVT_LOG("novatek,pen-support=%d\n", ts->pen_support);

	ts->lcd_id_gpio1 = of_get_named_gpio(np, "novatek,lcd_id-gpio1", 0);
	ts->lcd_id_gpio2 = of_get_named_gpio(np, "novatek,lcd_id-gpio2", 0);
	NVT_LOG("novatek,lcd_id-gpio1=%d, lcd_id-gpio2=%d\n", ts->lcd_id_gpio1, ts->lcd_id_gpio2);
	gpio_direction_input(ts->lcd_id_gpio1);
	gpio_direction_input(ts->lcd_id_gpio2);
	/* read id pin value, 1 is CSOT, 0 is TM */
	ts->lcd_id_value1 = gpio_get_value(ts->lcd_id_gpio1);
	ts->lcd_id_value2 = gpio_get_value(ts->lcd_id_gpio2);
	NVT_LOG("lcd_id_value1 = %d, lcd_id_value2 = %d this panel is %s", ts->lcd_id_value1, ts->lcd_id_value2, (ts->lcd_id_value1 == 0 && ts->lcd_id_value2 == 1) ? "TM" : (ts->lcd_id_value1 == 1 && ts->lcd_id_value2 == 0) ? "CSOT" : "Unknown");

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	/* gamemode setup */
	ret = of_property_read_u32_array(np, "novatek,touch-game-param-config1", ts->gamemode_config[0], 5);
	if (ret) {
		NVT_LOG("Failed to get touch-game-param-config1\n");
		ret = 0;
	} else {
		NVT_LOG("read touch gamemode parameter config1:[%d, %d, %d, %d, %d]",
		ts->gamemode_config[0][0], ts->gamemode_config[0][1],
		ts->gamemode_config[0][2], ts->gamemode_config[0][3],
		ts->gamemode_config[0][4]);
	}

	ret = of_property_read_u32_array(np, "novatek,touch-game-param-config2", ts->gamemode_config[1], 5);
	if (ret) {
		NVT_LOG("Failed to get touch-game-param-config2\n");
		ret = 0;
	} else {
		NVT_LOG("read touch gamemode parameter config2:[%d, %d, %d, %d, %d]",
		ts->gamemode_config[1][0], ts->gamemode_config[1][1],
		ts->gamemode_config[1][2], ts->gamemode_config[1][3],
		ts->gamemode_config[1][4]);
	}

	ret = of_property_read_u32_array(np, "novatek,touch-game-param-config3", ts->gamemode_config[2], 5);
	if (ret) {
		NVT_LOG("Failed to get touch-game-param-config3\n");
		ret = 0;
	} else {
		NVT_LOG("read touch gamemode parameter config3:[%d, %d, %d, %d, %d]",
		ts->gamemode_config[2][0], ts->gamemode_config[2][1],
		ts->gamemode_config[2][2], ts->gamemode_config[2][3],
		ts->gamemode_config[2][4]);
	}
	/* gamemode setup end */
#endif	/* #ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

	ts->tddi_status = of_property_read_bool(np, "novatek,tddi-status");
	NVT_LOG("novatek,tddi-status=%d\n", ts->tddi_status);

	return ret;
}
#else
static int32_t nvt_parse_dt(struct device *dev)
{
#if NVT_TOUCH_SUPPORT_HW_RST
	ts->tp_reset_gpio = NVTTOUCH_RST_PIN;
#endif
	ts->irq_gpio = NVTTOUCH_INT_PIN;
	ts->pen_support = false;
	return 0;
}
#endif

/*******************************************************
Description:
	Novatek touchscreen config and request gpio

return:
	Executive outcomes. 0---succeed. not 0---failed.
*******************************************************/
static int nvt_gpio_config(struct nvt_ts_data *ts)
{
	int32_t ret = 0;

#if NVT_TOUCH_SUPPORT_HW_RST
	/* request RST-pin (Output/High) */
	if (gpio_is_valid(ts->tp_reset_gpio)) {
		ret = gpio_request_one(ts->tp_reset_gpio, GPIOF_OUT_INIT_HIGH, "NVT-tp-rst");
		if (ret) {
			NVT_ERR("Failed to request NVT-tp-rst GPIO\n");
			goto err_request_tp_reset_gpio;
		}
	}
#endif

	/* request INT-pin (Input) */
	if (gpio_is_valid(ts->irq_gpio)) {
		ret = gpio_request_one(ts->irq_gpio, GPIOF_IN, "NVT-int");
		if (ret) {
			NVT_ERR("Failed to request NVT-int GPIO\n");
			goto err_request_irq_gpio;
		}
	}

	return ret;

err_request_irq_gpio:
#if NVT_TOUCH_SUPPORT_HW_RST
	gpio_free(ts->tp_reset_gpio);
err_request_tp_reset_gpio:
#endif
	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen deconfig gpio

return:
	n.a.
*******************************************************/
static void nvt_gpio_deconfig(struct nvt_ts_data *ts)
{
	if (gpio_is_valid(ts->irq_gpio))
		gpio_free(ts->irq_gpio);
#if NVT_TOUCH_SUPPORT_HW_RST
	if (gpio_is_valid(ts->tp_reset_gpio))
		gpio_free(ts->tp_reset_gpio);
#endif
}

#if !TOUCH_THP_SUPPORT
static uint8_t nvt_fw_recovery(uint8_t *point_data)
{
	uint8_t i = 0;
	uint8_t detected = true;

	/* check pattern */
	for (i=1 ; i<7 ; i++) {
		if (point_data[i] != 0x77) {
			detected = false;
			break;
		}
	}

	return detected;
}
#endif

#if NVT_TOUCH_ESD_PROTECT
void nvt_esd_check_enable(uint8_t enable)
{
	/* update interrupt timer */
	irq_timer = jiffies;
	/* clear esd_retry counter, if protect function is enabled */
	esd_retry = enable ? 0 : esd_retry;
	/* enable/disable esd check flag */
	esd_check = enable;
}

static void nvt_esd_check_func(struct work_struct *work)
{
	unsigned int timer = jiffies_to_msecs(jiffies - irq_timer);

	//NVT_ERR("esd_check = %d (retry %d)\n", esd_check, esd_retry);	//DEBUG

	if ((timer > NVT_TOUCH_ESD_CHECK_PERIOD) && esd_check) {
		mutex_lock(&ts->lock);
		NVT_ERR("do ESD recovery, timer = %d, retry = %d\n", timer, esd_retry);
		/* do esd recovery, reload fw */
		nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
		mutex_unlock(&ts->lock);
		/* update interrupt timer */
		irq_timer = jiffies;
		/* update esd_retry counter */
		esd_retry++;
	}

	queue_delayed_work(nvt_esd_check_wq, &nvt_esd_check_work,
			msecs_to_jiffies(NVT_TOUCH_ESD_CHECK_PERIOD));
}
#endif /* #if NVT_TOUCH_ESD_PROTECT */

#if NVT_TOUCH_ESD_PROTECT_SCAN_CNT
static int32_t nvt_read_esd_scan_cnt(uint16_t *scan_cnt)
{
	int32_t ret = 0;
	uint8_t buf[3] = {0};
	uint32_t scan_cnt_addr;

	if (!scan_cnt)
		return -EINVAL;

	scan_cnt_addr = ts->mmap->ESD_SCAN_CNT_ADDR;
	if (scan_cnt_addr == 0)
		return -EINVAL;

	// kept in eventbuf
	/* ret = nvt_set_page(scan_cnt_addr); */
	/* if (ret) { */
	/* 	NVT_ERR("set page 0x%06X failed, ret = %d\n", scan_cnt_addr, ret); */
	/* 	return ret; */
	/* } */

	buf[0] = scan_cnt_addr & 0x7F;
	ret = CTP_SPI_READ(ts->client, buf, 3);
	if (ret) {
		NVT_ERR("read scan cnt failed, ret = %d\n", ret);
		nvt_set_page(ts->mmap->EVENT_BUF_ADDR);
		return ret;
	}

	*scan_cnt = ((uint16_t)buf[1] << 8) | buf[2];
	// kept in eventbuf
	/* nvt_set_page(ts->mmap->EVENT_BUF_ADDR); */

	return 0;
}

static void nvt_esd_scan_cnt_check_func(struct work_struct *work)
{
	int32_t ret = 0;
	uint16_t scan_cnt = 0;

	if (ts->nvt_tool_in_use) {
		NVT_LOG("NVT tool in use, skip scan cnt check\n");
		nvt_esd_scan_cnt_initialized = false;
		nvt_esd_scan_cnt_same_cnt = 0;
		goto out;
	}

	mutex_lock(&ts->lock);
	ret = nvt_read_esd_scan_cnt(&scan_cnt);
	if (ret) {
		mutex_unlock(&ts->lock);
		goto out;
	}

	if (!nvt_esd_scan_cnt_initialized) {
		nvt_esd_scan_cnt_last = scan_cnt;
		nvt_esd_scan_cnt_same_cnt = 0;
		nvt_esd_scan_cnt_initialized = true;
		mutex_unlock(&ts->lock);
		goto out;
	}

	if (scan_cnt == nvt_esd_scan_cnt_last) {
		nvt_esd_scan_cnt_same_cnt++;
		if (nvt_esd_scan_cnt_same_cnt >= NVT_TOUCH_ESD_SCAN_CNT_MAX_SAME_CNT) {
			NVT_ERR("scan cnt stall detected (%u), same_cnt=%u, do ESD recovery\n",
				scan_cnt, nvt_esd_scan_cnt_same_cnt);
			nvt_read_fw_history_all();
			ret = nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
			if (ret)
				NVT_ERR("nvt_update_firmware failed (%d), skip fw reload recovery\n", ret);
			else
				nvt_fw_reload_recovery();
			nvt_esd_scan_cnt_same_cnt = 0;
		}
	} else {
		nvt_esd_scan_cnt_same_cnt = 0;
	}
	nvt_esd_scan_cnt_last = scan_cnt;
	mutex_unlock(&ts->lock);

out:
	queue_delayed_work(nvt_esd_scan_cnt_check_wq, &nvt_esd_scan_cnt_check_work,
			msecs_to_jiffies(NVT_TOUCH_ESD_SCAN_CNT_CHECK_PERIOD));
}
#endif /* #if NVT_TOUCH_ESD_PROTECT_SCAN_CNT */

#define PEN_DATA_LEN 14
#if CHECK_PEN_DATA_CHECKSUM
static int32_t nvt_ts_pen_data_checksum(uint8_t *buf, uint8_t length)
{
	uint8_t checksum = 0;
	int32_t i = 0;

	// Calculate checksum
	for (i = 0; i < length - 1; i++) {
		checksum += buf[i];
	}
	checksum = (~checksum + 1);

	// Compare ckecksum and dump fail data
	if (checksum != buf[length - 1]) {
		NVT_ERR("pen packet checksum not match. (buf[%d]=0x%02X, checksum=0x%02X)\n",
			length - 1, buf[length - 1], checksum);
		//--- dump pen buf ---
		for (i = 0; i < length; i++) {
			printk("%02X ", buf[i]);
		}
		printk("\n");

		return -1;
	}

	return 0;
}
#endif // #if CHECK_PEN_DATA_CHECKSUM

#if NVT_TOUCH_WDT_RECOVERY
static uint8_t recovery_cnt = 0;
static uint8_t nvt_wdt_fw_recovery(uint8_t *point_data)
{
	uint32_t recovery_cnt_max = 10;
	uint8_t recovery_enable = false;
	uint8_t i = 0;

	recovery_cnt++;

	/* check pattern */
	for (i=1 ; i<7 ; i++) {
		if ((point_data[i] != 0xFD) && (point_data[i] != 0xFE)) {
			recovery_cnt = 0;
			break;
		}
	}

	if (recovery_cnt > recovery_cnt_max){
		recovery_enable = true;
		recovery_cnt = 0;
	}

	return recovery_enable;
}

static void nvt_clear_aci_error_flag(void)
{
	if (ts->mmap->ACI_ERR_CLR_ADDR == 0)
		return;

	nvt_write_addr(ts->mmap->ACI_ERR_CLR_ADDR, 0xA5);

	nvt_set_page(ts->mmap->EVENT_BUF_ADDR);
}
#endif	/* #if NVT_TOUCH_WDT_RECOVERY */

static void nvt_read_fw_history(uint32_t fw_history_addr)
{
	uint8_t i = 0;
	uint8_t buf[65];
	char str[128];

	if (fw_history_addr == 0)
		return;

	nvt_set_page(fw_history_addr);

	buf[0] = (uint8_t) (fw_history_addr & 0x7F);
	CTP_SPI_READ(ts->client, buf, 64+1);	//read 64bytes history

	//print all data
	NVT_LOG("fw history\n");
	for (i = 0; i < 4; i++) {
		snprintf(str, sizeof(str),
				"%02X %02X %02X %02X %02X %02X %02X %02X  "
				"%02X %02X %02X %02X %02X %02X %02X %02X\n",
				buf[1+i*16], buf[2+i*16], buf[3+i*16], buf[4+i*16],
				buf[5+i*16], buf[6+i*16], buf[7+i*16], buf[8+i*16],
				buf[9+i*16], buf[10+i*16], buf[11+i*16], buf[12+i*16],
				buf[13+i*16], buf[14+i*16], buf[15+i*16], buf[16+i*16]);
		NVT_LOG("%s", str);
	}

	nvt_set_page(ts->mmap->EVENT_BUF_ADDR);
}

void nvt_read_fw_history_all(void) {

	/* ICM History */
	nvt_read_fw_history(ts->mmap->MMAP_HISTORY_EVENT0);
	nvt_read_fw_history(ts->mmap->MMAP_HISTORY_EVENT1);

	/* ICS History */
	if (ts->is_cascade) {
		nvt_read_fw_history(ts->mmap->MMAP_HISTORY_EVENT0_ICS);
		nvt_read_fw_history(ts->mmap->MMAP_HISTORY_EVENT1_ICS);
	}
}

#if POINT_DATA_CHECKSUM
static int32_t nvt_ts_point_data_checksum(uint8_t *buf, uint8_t length)
{
	uint8_t checksum = 0;
	int32_t i = 0;

	// Generate checksum
	for (i = 0; i < length - 1; i++) {
		checksum += buf[i + 1];
	}
	checksum = (~checksum + 1);

	// Compare ckecksum and dump fail data
	if (checksum != buf[length]) {
		NVT_ERR("i2c/spi packet checksum not match. (point_data[%d]=0x%02X, checksum=0x%02X)\n",
				length, buf[length], checksum);

		for (i = 0; i < 10; i++) {
			NVT_LOG("%02X %02X %02X %02X %02X %02X\n",
					buf[1 + i*6], buf[2 + i*6], buf[3 + i*6], buf[4 + i*6], buf[5 + i*6], buf[6 + i*6]);
		}

		NVT_LOG("%02X %02X %02X %02X %02X\n", buf[61], buf[62], buf[63], buf[64], buf[65]);

		return -1;
	}

	return 0;
}
#endif /* POINT_DATA_CHECKSUM */

//thp start 6.8
#if TOUCH_THP_SUPPORT
static uint16_t __maybe_unused nvt_xm_htc_cal_checksum(uint16_t u16_message[], int data_len)
{
	int i;
	uint32_t tmp_val = 0;
	uint16_t checksum;

	for (i = 0; i < data_len; i++) {
		tmp_val += u16_message[i];
	}

	checksum = ((~tmp_val) + 1) & 0xFFFF;

	return checksum;
}

#define FRAME_DATA_PACKET_DEBUG_PRINT 0
#define NVT_CRC_DATA_ENABLE 0
#define NVT_PARSE_DATA_ENABLE 0

#if FRAME_DATA_PACKET_DEBUG_PRINT
#if NVT_PARSE_DATA_ENABLE
static void nvt_xm_htc_print_data_log_in_one_line(int16_t *data, uint8_t x_num, uint8_t y_num)
{
	int i, j;
	char *tmp_log = NULL;

	tmp_log = (char *)kzalloc(x_num * 6 + 1, GFP_KERNEL);
	if (!tmp_log) {
		NVT_ERR("kzalloc for tmp_log failed!\n ");
		return;
	}

	for (j = 0; j < y_num; j++) {
		for (i = 0; i < x_num; i++) {
			sprintf(tmp_log + i * 6, "%5d ", data[i * y_num + j]);
		}
		tmp_log[x_num * 6] = '\0';
		printk("nvt-ts:     %s", tmp_log);
		memset(tmp_log, 0, x_num * 6);
		printk("\n");
	}

	if (tmp_log) {
		kfree(tmp_log);
		tmp_log = NULL;
	}

	return;
}
#endif // NVT_PARSE_DATA_ENABLE


static uint32_t debug_print_count = 0; // for debug print
static bool print_debug_data;
static uint8_t hand_data_tmp[50*50*2];
uint16_t hand_data_tmp_offset = 0;
#endif /* #define FRAME_DATA_PACKET_DEBUG_PRINT */
static uint64_t thp_cnt = 0;
#if NVT_PARSE_DATA_ENABLE
static void nvt_ts_parse_data_func(void *data)
{
	uint8_t *frame_data_packet;
	uint16_t head_cnt;
	uint8_t scan_saturation_state;
	uint8_t scan_mode;
	uint16_t frame_no;
	uint16_t drop_frame_no;
	uint16_t noise_r0;
	uint16_t noise_r1;
	uint16_t noise_r2;
	uint16_t noise_r3;
	uint16_t cur_frame_len;
	uint16_t next_frame_len;
	uint8_t numCol;
	uint8_t numRow;
	uint16_t ic_ms_time;
	uint16_t scan_rate;
	uint8_t scan_freq_index;
	uint8_t write_cmd_cnt;
	uint8_t frame_data_type;
	uint8_t debug_buf_size;
	uint16_t reserved_big_buf_size;
	uint16_t write_cmd;
	uint8_t *frame_data;
	uint8_t *reserved_big_buf;
	uint16_t water_bit_map_len;
	uint8_t pen_hopping_index;
	uint16_t pen_tip_scan_freq;
	uint16_t pen_ring_scan_freq;
	uint16_t pen_drop_frame_no;
	uint16_t pen_frame_no;
	uint16_t pen_pressure;
	uint8_t pen_btn1;
	uint8_t pen_numCol1;
	uint8_t pen_numRow1;
	uint8_t pen_numCol2;
	uint8_t pen_numRow2;
	uint8_t hand_data_packet_no;
	uint16_t hand_data_packet_len;
	uint8_t pen_btn2;
	uint8_t pen_battery;
	uint8_t pen_hover_status;
	uint16_t pen_scan_rate;
	uint16_t pen_tip_noise_r0;
	uint16_t pen_tip_noise_r1;
	uint16_t pen_ring_noise_r0;
	uint16_t pen_ring_noise_r1;
	#if FRAME_DATA_PACKET_DEBUG_PRINT
	uint8_t *pen_data;
	uint32_t offset;
	uint8_t *hand_data;
	#endif /* #if FRAME_DATA_PACKET_DEBUG_PRINT */
	#if NVT_CRC_DATA_ENABLE
	uint16_t checksum;
	uint16_t checksum_bar;
	uint16_t checksum_cal;
	bool checksum_correct;
	int32_t crc_len;
	int32_t crc_len_bar;
	uint16_t checksum2;
	uint16_t checksum2_bar;
	uint16_t checksum2_cal;
	bool checksum2_correct;
	int32_t crc2_len;
	int32_t crc2_len_bar;
	#endif //NVT_CRC_DATA_ENABLE

	frame_data_packet = data;
	#if NVT_CRC_DATA_ENABLE
	checksum = *((uint16_t *)(frame_data_packet + 4));
	crc_len = *((int32_t *)(frame_data_packet + 8));
	checksum_bar = *((uint16_t *)(frame_data_packet + 12));
	crc_len_bar = *((int32_t *)(frame_data_packet + 16));
	checksum_cal = nvt_xm_htc_cal_checksum((uint16_t *)(frame_data_packet + 20), crc_len * 4 / 2);
	if ((checksum_bar != ((uint16_t)(~checksum))) || (crc_len_bar != ~crc_len) || (checksum_cal != checksum)) {
		// checksum or crc_len wrong!
		NVT_ERR("checksum wrong(checksum=0x%04X, crc_len=0x%08X, checksum_bar=0x%04X, ~crc_len=0x%08X, checksum_cal=0x%04X)!\n",
				checksum, crc_len, checksum_bar, crc_len_bar, checksum_cal);
		checksum_correct = false;
		goto out;
	} else {
		checksum_correct = true;
	}
	#endif //NVT_CRC_DATA_ENABLE

	head_cnt = *((uint16_t *)(frame_data_packet + 2));
	scan_saturation_state = frame_data_packet[20];
	scan_mode = frame_data_packet[24];
	frame_no = *((uint16_t *)(frame_data_packet + 28));
	drop_frame_no = *((uint16_t *)(frame_data_packet + 30));
	noise_r0 = *((uint16_t *)(frame_data_packet + 32));
	noise_r1 = *((uint16_t *)(frame_data_packet + 34));
	noise_r2 = *((uint16_t *)(frame_data_packet + 36));
	noise_r3 = *((uint16_t *)(frame_data_packet + 38));
	cur_frame_len = *((uint16_t *)(frame_data_packet + 44));
	next_frame_len = *((uint16_t *)(frame_data_packet + 46));
	numCol = frame_data_packet[48];
	numRow = frame_data_packet[49];
	ic_ms_time = *((uint16_t *)(frame_data_packet + 50));
	scan_rate = *((uint16_t *)(frame_data_packet + 52));
	scan_freq_index = frame_data_packet[54];
	write_cmd_cnt = frame_data_packet[55];
	frame_data_type = frame_data_packet[56];
	debug_buf_size = frame_data_packet[59];
	reserved_big_buf_size = *((uint16_t *)(frame_data_packet + 60));
	write_cmd = *((uint16_t *)(frame_data_packet + 62));
	frame_data = frame_data_packet + 64;
	reserved_big_buf = frame_data_packet + cur_frame_len - reserved_big_buf_size;
	water_bit_map_len = *((uint16_t *)(reserved_big_buf + 4));
	pen_hopping_index = reserved_big_buf[6 + water_bit_map_len];
	pen_tip_scan_freq = *((uint16_t *)(reserved_big_buf + 7 + water_bit_map_len));
	pen_ring_scan_freq = *((uint16_t *)(reserved_big_buf + 9 + water_bit_map_len));
	#if FRAME_DATA_PACKET_DEBUG_PRINT
	#if NVT_CRC_DATA_ENABLE
	printk("nvt-ts:      frame_data_type=%d, head_cnt=%d, scan_mode=%d, frame_no=%d, drop_frame_no=%d, checksum=0x%04X, crc_len=0x%08X, checksum_bar=0x%04X, ~crc_len=0x%08X, checksum_cal=0x%04X\n",
			frame_data_type, head_cnt, scan_mode, frame_no, drop_frame_no, checksum, crc_len, checksum_bar, crc_len_bar,  checksum_cal);
	#else
	printk("nvt-ts:      frame_data_type=%d, head_cnt=%d, scan_mode=%d, frame_no=%d, drop_frame_no=%d\n",
			frame_data_type, head_cnt, scan_mode, frame_no, drop_frame_no);
	#endif
	printk("nvt-ts:      noise_r0=%d, noise_r1=%d, noise_r2=%d, noise_r3=%d, ic_ms_time=%d, scan_rate=%d, scan_freq_index=%d, scan_saturation_state=0x%02X, write_cmd_cnt=%d, write_cmd=%d\n",
			noise_r0, noise_r1, noise_r2, noise_r3, ic_ms_time, scan_rate, scan_freq_index, scan_saturation_state, write_cmd_cnt, write_cmd);
	printk("nvt-ts:      cur_frame_len=%d, pen_hopping_index=%d, pen_tip_scan_freq=%d, pen_ring_scan_freq=%d\n", cur_frame_len, pen_hopping_index, pen_tip_scan_freq, pen_ring_scan_freq);
	#endif /* #if FRAME_DATA_PACKET_DEBUG_PRINT */
	#if FRAME_DATA_PACKET_DEBUG_PRINT
	debug_print_count++; // for temporarily debug print
	//print_debug_data = ((debug_print_count%30 == 0) || (debug_print_count%30 == 1) || (debug_print_count%30 == 2) || (debug_print_count%30 == 3));
	//print_debug_data = ((debug_print_count%60 == 0) || (debug_print_count%60 == 1) || (debug_print_count%60 == 2) || (debug_print_count%60 == 3) || (debug_print_count%60 == 4) || (debug_print_count%60 == 5));
	print_debug_data = ((debug_print_count%60 == 0) || (debug_print_count%60 == 1) || (debug_print_count%60 == 2) || (debug_print_count%60 == 3) || (debug_print_count%60 == 4) || (debug_print_count%60 == 5)) || ((head_cnt >= 1) && (head_cnt <= 6)) || ((frame_no >= 1) && (frame_no <= 6));
	#endif /* #if FRAME_DATA_PACKET_DEBUG_PRINT */

	if (frame_data_type == 0 || frame_data_type == 1 || frame_data_type == 3 || frame_data_type == 14) {
		#if FRAME_DATA_PACKET_DEBUG_PRINT
		if (print_debug_data) {
			printk("nvt-ts:     frame_no=%d, numCol x numRow = %d x %d\n", frame_no, numCol, numRow);
			nvt_xm_htc_print_data_log_in_one_line((int16_t *)frame_data, numRow, numCol);
			if (frame_data_type == 1) {
				nvt_xm_htc_print_data_log_in_one_line((int16_t *)(frame_data + numCol * numRow * 2), numRow, 1);
				nvt_xm_htc_print_data_log_in_one_line((int16_t *)(frame_data + numCol * numRow * 2 + numRow * 2), numCol, 1);
			}
		}
		#endif /* #if FRAME_DATA_PACKET_DEBUG_PRINT */
	} else if (frame_data_type == 6 || frame_data_type == 7 || frame_data_type == 9) {
		pen_drop_frame_no = *((uint16_t *)frame_data);
		pen_frame_no = *((uint16_t *)(frame_data + 2));
		pen_pressure = *((uint16_t *)(frame_data + 4));
		pen_btn1 = frame_data[6];
		pen_numCol1 = frame_data[7];
		pen_numRow1 = frame_data[8];
		pen_numCol2 = frame_data[9];
		pen_numRow2 = frame_data[10];
		hand_data_packet_no = frame_data[11];
		hand_data_packet_len = *((uint16_t *)(frame_data + 12));
		pen_btn2 = frame_data[14];
		pen_battery = frame_data[15];
		pen_hover_status = frame_data[16];
		#if NVT_CRC_DATA_ENABLE
		checksum2 = *((uint16_t *)(frame_data + 26 + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 4));
		checksum2_bar = *((uint16_t *)(frame_data + 26 + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 8));
		crc2_len = (44 + 26 + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 4) / 4;
		checksum2_cal = nvt_xm_htc_cal_checksum((uint16_t *)(frame_data_packet + 20), crc2_len * 4 / 2);
		if ((checksum2_bar != ((uint16_t)(~checksum2))) || (checksum2_cal != checksum2)) {
			NVT_ERR("nvt-ts:     checksum2 wrong(checksum2=0x%04X, crc2_len=0x%08X, checksum2_bar=0x%04X, checksum2_cal=0x%04X)!\n",
					checksum2, crc2_len, checksum2_bar, checksum2_cal);
			checksum2_correct = false;
			goto out;
		} else {
			checksum2_correct = true;
		}
		#endif //NVT_CRC_DATA_ENABLE
		#if FRAME_DATA_PACKET_DEBUG_PRINT
		#if NVT_CRC_DATA_ENABLE
		printk("nvt-ts:     PEN: drop_frame_no=%d, frame_no=%d, pressure=%d, btn1=%d, btn2=%d, battery=%d, hover=%d. checksum2=0x%04X, crc2_len=0x%08X, checksum2_bar=0x%04X, checksum2_cal=0x%04X\n",
				pen_drop_frame_no, pen_frame_no, pen_pressure, pen_btn1, pen_btn2, pen_battery, pen_hover_status, checksum2, crc2_len, checksum2_bar, checksum2_cal);
		#else // NVT_CRC_DATA_ENABLE
		printk("PEN: drop_frame_no=%d, frame_no=%d, pressure=%d, btn1=%d, btn2=%d, battery=%d, hover=%d.\n",
				pen_drop_frame_no, pen_frame_no, pen_pressure, pen_btn1, pen_btn2, pen_battery, pen_hover_status);
		#endif // NVT_CRC_DATA_ENABLE
		/* pen data */
		pen_data = frame_data + 26;
		offset = 0;
		if (print_debug_data) {
			printk("nvt-ts:     Tip numCol1 x numRow1 = %d x %d\n", pen_numCol1, pen_numRow1);
			nvt_xm_htc_print_data_log_in_one_line((int16_t *)(pen_data + offset), pen_numRow1, pen_numCol1);
		}
		offset += (pen_numCol1 * pen_numRow1) * 2;
		if (print_debug_data) {
			printk("nvt-ts:     Tip numCol2 x numRow2 = %d x %d\n", pen_numCol2, pen_numRow2);
			nvt_xm_htc_print_data_log_in_one_line((int16_t *)(pen_data + offset), pen_numRow2, pen_numCol2);
		}
		offset += (pen_numCol2 * pen_numRow2) * 2;
		if (print_debug_data) {
			printk("nvt-ts:     Ring numCol1 x numRow1 = %d x %d\n", pen_numCol1, pen_numRow1);
			nvt_xm_htc_print_data_log_in_one_line((int16_t *)(pen_data + offset), pen_numRow1, pen_numCol1);
		}
		offset += (pen_numCol1 * pen_numRow1) * 2;
		if (print_debug_data) {
			printk("nvt-ts:     Ring numCol2 x numRow2 = %d x %d\n", pen_numCol2, pen_numRow2);
			nvt_xm_htc_print_data_log_in_one_line((int16_t *)(pen_data + offset), pen_numRow2, pen_numCol2);
		}
		if (frame_data_type == 6) {
			/* no hand data, only pen data */
		} else if (frame_data_type == 7) {
			/* hand data */
			printk("nvt-ts:     hand_data_packet_no=%d, hand_data_packet_len=%d\n", hand_data_packet_no, hand_data_packet_len);
			hand_data = frame_data + 26 + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 12;
			memset(hand_data_tmp, 0, numCol * numRow * 2);
			memcpy(hand_data_tmp, hand_data, hand_data_packet_len);
			if (print_debug_data) {
				nvt_xm_htc_print_data_log_in_one_line((int16_t *)hand_data_tmp, numRow, numCol);
			}
		} else if (frame_data_type == 9) {
			/* 1/4 hand data */
			printk("nvt-ts:     hand_data_packet_no=%d, hand_data_packet_len=%d\n", hand_data_packet_no, hand_data_packet_len);
			hand_data = frame_data + 26 + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 12;
			if (hand_data_packet_no == 1) {
				memset(hand_data_tmp, 0, numCol * numRow * 2);
			}
			if ((hand_data_packet_no < 1) || (hand_data_packet_no > 4)) {
				printk("nvt-ts:     invalid hand_data_packet_no(%d)!\n", hand_data_packet_no);
				goto out;
			}
			hand_data_tmp_offset = (hand_data_packet_no - 1) * ((numCol * numRow * 2) / 4);
			if ((hand_data_tmp_offset + hand_data_packet_len) > (numCol * numRow * 2)) {
				printk("nvt-ts:     (hand_data_tmp_offset(%d) + hand_data_packet_len(%d)) > numCol(%d) * numRow(%d) * 2!\n",
						hand_data_tmp_offset, hand_data_packet_len, numCol, numRow);
				memset(hand_data_tmp, 0, numCol * numRow * 2);
				goto out;
			}
			memcpy(hand_data_tmp + hand_data_tmp_offset, hand_data, hand_data_packet_len);
			if (print_debug_data) {
				nvt_xm_htc_print_data_log_in_one_line((int16_t *)hand_data_tmp, numRow, numCol);
			}
			if (hand_data_packet_no == 4) {
				hand_data_tmp_offset = 0;
				memset(hand_data_tmp, 0, numCol * numRow * 2);
			}
		}
		#endif /* #if FRAME_DATA_PACKET_DEBUG_PRINT */
	} else if (frame_data_type == 17 || frame_data_type == 29) {
		pen_drop_frame_no = *((uint16_t *)frame_data);
		pen_frame_no = *((uint16_t *)(frame_data + 2));
		pen_pressure = *((uint16_t *)(frame_data + 4));
		pen_btn1 = frame_data[6];
		pen_numCol1 = frame_data[7];
		pen_numRow1 = frame_data[8];
		pen_numCol2 = frame_data[9];
		pen_numRow2 = frame_data[10];
		hand_data_packet_no = frame_data[11];
		hand_data_packet_len = *((uint16_t *)(frame_data + 12));
		pen_btn2 = frame_data[14];
		pen_battery = frame_data[15];
		pen_hover_status = frame_data[16];
		pen_scan_rate = *((uint16_t *)(frame_data + 18));
		pen_tip_scan_freq = *((uint16_t *)(frame_data + 20));
		pen_tip_noise_r0 = *((uint16_t *)(frame_data + 22));
		pen_tip_noise_r1 = *((uint16_t *)(frame_data + 24));
		pen_ring_scan_freq = *((uint16_t *)(frame_data + 26));
		pen_ring_noise_r0 = *((uint16_t *)(frame_data + 28));
		pen_ring_noise_r1 = *((uint16_t *)(frame_data + 30));
		#if NVT_CRC_DATA_ENABLE
		checksum2 = *((uint16_t *)(frame_data + 36 + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 4));
		crc2_len = *((uint32_t *)(frame_data + 36 + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 8));
		checksum2_bar = *((uint16_t *)(frame_data + 36 + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 12));
		crc2_len_bar = *((uint32_t *)(frame_data + 36 + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 16));
		checksum2_cal = nvt_xm_htc_cal_checksum((uint16_t *)(frame_data_packet + 20), crc2_len * 4 / 2);
		if ((checksum2_bar != ((uint16_t)(~checksum2))) || (crc2_len_bar != ~crc2_len) || (checksum2_cal != checksum2)) {
			NVT_ERR("nvt-ts:     checksum2 wrong(checksum2=0x%04X, crc2_len=0x%08X, checksum2_bar=0x%04X, ~crc2_len=0x%08X, checksum2_cal=0x%04X)!\n",
					checksum2, crc2_len, checksum2_bar, crc2_len_bar, checksum2_cal);
			checksum2_correct = false;
			goto out;
		} else {
			checksum2_correct = true;
		}
		#endif //NVT_CRC_DATA_ENABLE
		#if FRAME_DATA_PACKET_DEBUG_PRINT
		#if NVT_CRC_DATA_ENABLE
		printk("nvt-ts:     PEN: drop_frame_no=%d, frame_no=%d, pressure=%d, btn1=%d, btn2=%d, battery=%d, hover=%d. checksum2=0x%04X, crc2_len=0x%08X, checksum2_bar=0x%04X, ~crc2_len=0x%08X, checksum2_cal=0x%04X\n",
				pen_drop_frame_no, pen_frame_no, pen_pressure, pen_btn1, pen_btn2, pen_battery, pen_hover_status, checksum2, crc2_len, checksum2_bar, crc2_len_bar, checksum2_cal);
		#else // NVT_CRC_DATA_ENABLE
		printk("nvt-ts:     PEN: drop_frame_no=%d, frame_no=%d, pressure=%d, btn1=%d, btn2=%d, battery=%d, hover=%d.\n",
				pen_drop_frame_no, pen_frame_no, pen_pressure, pen_btn1, pen_btn2, pen_battery, pen_hover_status);
		#endif // NVT_CRC_DATA_ENABLE
		printk("nvt-ts:     PEN: pen_scan_rate=%d, pen_tip_scan_freq=%d, pen_tip_noise_r0=%d, pen_tip_noise_r1=%d, pen_ring_scan_freq=%d, pen_ring_noise_r0=%d, pen_ring_noise_r1=%d\n",
				pen_scan_rate, pen_tip_scan_freq, pen_tip_noise_r0, pen_tip_noise_r1, pen_ring_scan_freq, pen_ring_noise_r0, pen_ring_noise_r1);
		/* pen data */
		pen_data = frame_data + 36;
		offset = 0;
		if (print_debug_data) {
			printk("nvt-ts:     Tip numCol1 x numRow1 = %d x %d\n", pen_numCol1, pen_numRow1);
			nvt_xm_htc_print_data_log_in_one_line((int16_t *)(pen_data + offset), pen_numRow1, pen_numCol1);
		}
		offset += (pen_numCol1 * pen_numRow1) * 2;
		if (print_debug_data) {
			printk("nvt-ts:     Tip numCol2 x numRow2 = %d x %d\n", pen_numCol2, pen_numRow2);
			nvt_xm_htc_print_data_log_in_one_line((int16_t *)(pen_data + offset), pen_numRow2, pen_numCol2);
		}
		offset += (pen_numCol2 * pen_numRow2) * 2;
		if (print_debug_data) {
			printk("nvt-ts:     Ring numCol1 x numRow1 = %d x %d\n", pen_numCol1, pen_numRow1);
			nvt_xm_htc_print_data_log_in_one_line((int16_t *)(pen_data + offset), pen_numRow1, pen_numCol1);
		}
		offset += (pen_numCol1 * pen_numRow1) * 2;
		if (print_debug_data) {
			printk("nvt-ts:     Ring numCol2 x numRow2 = %d x %d\n", pen_numCol2, pen_numRow2);
			nvt_xm_htc_print_data_log_in_one_line((int16_t *)(pen_data + offset), pen_numRow2, pen_numCol2);
		}
		if (frame_data_type == 17) {
			/* no hand data, only pen data */
		} else if (frame_data_type == 29) {
			/* 1/4 hand data */
			printk("nvt-ts:     hand_data_packet_no=%d, hand_data_packet_len=%d\n", hand_data_packet_no, hand_data_packet_len);
			hand_data = pen_data + (pen_numCol1 * pen_numRow1 + pen_numCol2 * pen_numRow2) * 2 * 2 + 20;
			if (hand_data_packet_no == 1) {
				memset(hand_data_tmp, 0, numCol * numRow * 2);
			}
			if ((hand_data_packet_no < 1) || (hand_data_packet_no > 4)) {
				printk("nvt-ts:     invalid hand_data_packet_no(%d)!\n", hand_data_packet_no);
				goto out;
			}
			hand_data_tmp_offset = (hand_data_packet_no - 1) * ((numCol * numRow * 2) / 4);
			if ((hand_data_tmp_offset + hand_data_packet_len) > (numCol * numRow * 2)) {
				printk("nvt-ts:     (hand_data_tmp_offset(%d) + hand_data_packet_len(%d)) > numCol(%d) * numRow(%d) * 2!\n",
						hand_data_tmp_offset, hand_data_packet_len, numCol, numRow);
				memset(hand_data_tmp, 0, numCol * numRow * 2);
				goto out;
			}
			memcpy(hand_data_tmp + hand_data_tmp_offset, hand_data, hand_data_packet_len);
			if (print_debug_data) {
				nvt_xm_htc_print_data_log_in_one_line((int16_t *)hand_data_tmp, numRow, numCol);
			}
			if (hand_data_packet_no == 4) {
				hand_data_tmp_offset = 0;
				memset(hand_data_tmp, 0, numCol * numRow * 2);
			}
		}
		#endif /* #if FRAME_DATA_PACKET_DEBUG_PRINT */
	} else { // other frame data type
		printk("nvt-ts:     frame_data_type = %d\n", frame_data_type);
	}

#if FRAME_DATA_PACKET_DEBUG_PRINT
out:
#endif // FRAME_DATA_PACKET_DEBUG_PRINT
	return;
}
#endif //NVT_PARSE_DATA_ENABLE

#if NVT_TOUCH_FREQ_HOP_NOTIFY
static bool nvt_freq_hop_state_initialized = false;
static uint8_t nvt_freq_hop_state_last = 0;

void nvt_clear_freq_hop_state(void)
{
	nvt_freq_hop_state_last = 0;
	nvt_freq_hop_state_initialized = true;
}

// event buffer bytes needed to reach the end of an address range, 0 if it is outside
static uint32_t nvt_event_buf_need_len(uint32_t addr, uint32_t len)
{
	if (addr < ts->mmap->EVENT_BUF_ADDR)
		return 0;

	return addr - ts->mmap->EVENT_BUF_ADDR + len;
}

// data_buf bytes the freq hop check needs, so work_func can read that far
static uint32_t nvt_freq_hop_data_buf_len(void)
{
	uint32_t need_len;

	if (ts->mmap->FREQ_HOP_STATE_ADDR == 0)
		return 0;

	need_len = nvt_event_buf_need_len(ts->mmap->FREQ_HOP_STATE_ADDR, 1);
	need_len = max(need_len, nvt_event_buf_need_len(ts->mmap->FLATNESS_INFO1_ADDR,
				NVT_FLATNESS_INFO_ITEM_NUM * 2));
	need_len = max(need_len, nvt_event_buf_need_len(ts->mmap->FLATNESS_INFO2_ADDR,
				NVT_FLATNESS_INFO_ITEM_NUM * 2));

	return need_len + 1;	// data_buf[0] is the leading byte
}

// locate an event buffer address inside the single SPI read done in work_func
static const uint8_t *nvt_get_buf_data(const uint8_t *point_data, uint32_t data_buf_len,
		uint32_t addr, uint32_t len)
{
	uint32_t need_len;

	need_len = nvt_event_buf_need_len(addr, len);
	if (need_len == 0 || need_len + 1 > data_buf_len)
		return NULL;

	return point_data + 1 + (addr - ts->mmap->EVENT_BUF_ADDR);
}

// chars one flatness item takes to print, digits plus the minus sign
static int32_t nvt_flatness_item_width(int16_t value)
{
	int32_t width = 1;
	int32_t tmp = value;

	if (tmp < 0) {
		width++;
		tmp = -tmp;
	}
	while (tmp >= 10) {
		tmp /= 10;
		width++;
	}

	return width;
}

// print 30 x int16(LSB) flatness data in one row, column width scaled to the widest item
static void nvt_print_flatness_info(const char *name, const uint8_t *data)
{
	const int16_t *pdata = (const int16_t *)data;
	char tmp_log[NVT_FLATNESS_INFO_ITEM_NUM * 7 + 1] = {0};
	int32_t width = 1;
	int32_t pos = 0;
	int32_t i;

	if (data == NULL) {
		NVT_ERR("%s out of event buffer read range\n", name);
		return;
	}

	for (i = 0; i < NVT_FLATNESS_INFO_ITEM_NUM; i++) {
		width = max(width, nvt_flatness_item_width(pdata[i]));
	}

	for (i = 0; i < NVT_FLATNESS_INFO_ITEM_NUM; i++) {
		pos += scnprintf(tmp_log + pos, sizeof(tmp_log) - pos, "%*d ", width, pdata[i]);
	}
	NVT_LOG("%s : %s\n", name, tmp_log);
}

static void nvt_check_freq_hop_state(const uint8_t *point_data, uint32_t data_buf_len)
{
	const uint8_t *reset_state_data;
	const uint8_t *state_data;
	uint32_t reset_state_addr;
	uint8_t state = 0;
	uint8_t rek_flag, single_or_dual, freq1, freq2;
	uint8_t last_state, last_single_or_dual, last_freq1, last_freq2;
	bool dump = false;

	if (ts->mmap->FREQ_HOP_STATE_ADDR == 0)
		return;

	// the freq hop state is only meaningful once the FW reached normal run
	reset_state_addr = ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_RESET_COMPLETE;
	reset_state_data = nvt_get_buf_data(point_data, data_buf_len, reset_state_addr, 1);
	if (reset_state_data == NULL) {
		NVT_ERR("reset state 0x%06X out of event buffer read range\n",
				reset_state_addr);
		return;
	}
	if (*reset_state_data != RESET_STATE_NORMAL_RUN)
		return;

	state_data = nvt_get_buf_data(point_data, data_buf_len, ts->mmap->FREQ_HOP_STATE_ADDR, 1);
	if (state_data == NULL) {
		NVT_ERR("freq hop state 0x%06X out of event buffer read range\n",
				ts->mmap->FREQ_HOP_STATE_ADDR);
		return;
	}
	state = *state_data;

	rek_flag = state & 0x01;
	single_or_dual = (state >> 1) & 0x01;	// 0: single, 1: dual
	freq1 = (state >> 2) & 0x07;	// single freq or dual1 freq (1-4)
	freq2 = (state >> 5) & 0x07;	// dual2 freq (1-4), only valid in dual

	if (!nvt_freq_hop_state_initialized) {
		nvt_freq_hop_state_last = state;
		nvt_freq_hop_state_initialized = true;
	}

	last_state = nvt_freq_hop_state_last;
	last_single_or_dual = (last_state >> 1) & 0x01;
	last_freq1 = (last_state >> 2) & 0x07;
	last_freq2 = (last_state >> 5) & 0x07;

	if (rek_flag)
		dump = true;
	else if (single_or_dual != last_single_or_dual)
		dump = true;
	else if (freq1 != last_freq1)
		dump = true;
	else if (single_or_dual && (freq2 != last_freq2))
		dump = true;

	nvt_freq_hop_state_last = state;

	if (dump) {
		NVT_LOG("freq hop state=0x%02X (last=0x%02X), reset_state=0x%02X, rek_flag=%d, mode=%s, freq1=%d, freq2=%d\n",
				state, last_state, *reset_state_data, rek_flag,
				single_or_dual ? "dual" : "single", freq1, freq2);
		nvt_print_flatness_info("flatness_info_1",
				nvt_get_buf_data(point_data, data_buf_len, ts->mmap->FLATNESS_INFO1_ADDR,
						NVT_FLATNESS_INFO_ITEM_NUM * 2));
		nvt_print_flatness_info("flatness_info_2",
				nvt_get_buf_data(point_data, data_buf_len, ts->mmap->FLATNESS_INFO2_ADDR,
						NVT_FLATNESS_INFO_ITEM_NUM * 2));
	}
}
#endif /* #if NVT_TOUCH_FREQ_HOP_NOTIFY */

static irqreturn_t nvt_ts_work_func_irq_handler(int irq, void *data)
{
	// printk("nvt-ts:         ------------ -nvt_ts_work_func_irq_handler  CTP_SPI_READ enter!\n");
	return IRQ_WAKE_THREAD;
}

/*******************************************************
Description:
	Novatek touchscreen work function.

return:
	n.a.
*******************************************************/
static irqreturn_t nvt_ts_work_func(int irq, void *data)
{
	int32_t ret = -1;
	uint8_t *point_data;
	uint32_t position = 0;
	uint32_t input_x = 0;
	uint32_t input_y = 0;
	uint32_t input_w = 0;
	uint32_t input_p = 0;
	uint8_t input_id = 0;
#if MT_PROTOCOL_B
	uint8_t press_id[TOUCH_MAX_FINGER_NUM] = {0};
#endif /* MT_PROTOCOL_B */
	int32_t i = 0;
	int32_t finger_cnt = 0;
	uint8_t pen_format_id = 0;
	uint32_t pen_x = 0;
	uint32_t pen_y = 0;
	uint32_t pen_pressure = 0;
	uint32_t pen_distance = 0;
	int8_t pen_tilt_x = 0;
	int8_t pen_tilt_y = 0;
	uint32_t pen_btn1 = 0;
	uint32_t pen_btn2 = 0;
	uint32_t pen_battery = 0;
	int pm_qos_added = 0;

	//thp start 6.8
#if TOUCH_THP_SUPPORT
	uint16_t pre_data_packet_2bytes;
	uint16_t crc;  	// check packet crc  crc_len  crc_r  crc_r_len
	uint16_t crc_r;
	int32_t crc_len;
	int32_t crc_r_len;
	uint16_t ic_frame_cnt;
	struct tp_frame_drive_nova *tp_frame_drive_nova = (struct tp_frame_drive_nova *)get_raw_data_base(0);
	struct timespec64 time;
	uint8_t *frame_data_packet;
	uint32_t data_buf_len;
	uint32_t fw_debug_frame_data_offset;
	uint8_t *fw_debug_frame_data;
	struct ST_RepotDbgBufThp *pRepotDbgBufThp;
#endif /*TOUCH_THP_SUPPORT*/
	//thp end 6.8
	static struct task_struct *touch_task = NULL;
	struct sched_param par = { .sched_priority = MAX_RT_PRIO - 1 };

	if (touch_task == NULL) {
		/* touch prio improve */
		touch_task = current;
		printk("nvt-ts:     touch_irq_thread prio improve to %d", MAX_RT_PRIO - 1);
		sched_setscheduler_nocheck(touch_task, SCHED_FIFO, &par);
	}

	if (ts->ts_selftest_process) {
		printk("nvt-ts:      ts_selftest_process is true");
		return IRQ_HANDLED;
	}

	if (ts->probe_success) {
		ret = dev_pm_qos_add_request(&ts->client->dev,
				&ts->dev_pm_qos_req_irq,
				DEV_PM_QOS_RESUME_LATENCY, 0);
		if (ret < 0) {
			NVT_ERR("dev_pm_qos_add_request fail %d\n", ret);
		} else {
			pm_qos_added = 1;
		}
	}

#if WAKEUP_GESTURE
	if (bTouchIsAwake == 0) {
		pm_wakeup_event(&ts->client->dev, 5000);
	}
#endif

	mutex_lock(&ts->lock);

	if (ts->dev_pm_suspend) {
		ret = wait_for_completion_timeout(&ts->dev_pm_resume_completion, msecs_to_jiffies(500));
		if (!ret) {
			NVT_ERR("system(bus) can't finished resuming procedure, skip it!\n");
			goto XFER_ERROR;
		}
	}

	point_data = ts->data_buf;
	ts->data_buf[0] = 0x00;
	data_buf_len = 256 + ts->frame_len + 1;
	if (ts->fw_debug_frame_data_switch)
		data_buf_len = max(data_buf_len, (uint32_t)(256 + FW_DEBUG_FRAME_DATA_PACKET_SIZE + 1));
#if NVT_TOUCH_FREQ_HOP_NOTIFY
	// read far enough for the freq hop check even without the fw debug frame data
	data_buf_len = max(data_buf_len, nvt_freq_hop_data_buf_len());
#endif /* #if NVT_TOUCH_FREQ_HOP_NOTIFY */
	if (data_buf_len > XM_HTC_DATA_BUF_READ_MAX) {
		NVT_ERR("data_buf_len %u is over %d, read %d only\n",
				data_buf_len, XM_HTC_DATA_BUF_READ_MAX, XM_HTC_DATA_BUF_READ_MAX);
		data_buf_len = XM_HTC_DATA_BUF_READ_MAX;
	}
	ret = CTP_SPI_READ(ts->client, ts->data_buf, data_buf_len);
	if (ret < 0) {
		NVT_ERR("CTP_SPI_READ failed!(%d)\n", ret);
		goto XFER_ERROR;
	}

#if NVT_TOUCH_WDT_RECOVERY
	/* ESD protect by WDT */
	if (nvt_wdt_fw_recovery(point_data)) {
		
		NVT_ERR("Recover for fw reset, %02X\n", point_data[1]);
		if (nvt_if_power_off_suspend_abort_fw_update_and_reload()) {
			NVT_ERR("FW recovery hit suspend (gesture_command=0, ic_state=%d), skip\n",
				ts->ic_state);
			goto XFER_ERROR;
		}

		if (point_data[1] == 0xFE) {
			nvt_sw_reset_idle();
			nvt_clear_aci_error_flag();
		}
		nvt_read_fw_history_all();
		ret = nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
		if (ret) {
			if (ret == -ECANCELED) {
				NVT_ERR("fw update canceled by suspend condition, skip fw history/reload recovery\n");
			} else {
				NVT_ERR("nvt_update_firmware failed (%d), skip fw history/reload recovery\n", ret);
			}
			goto XFER_ERROR;
		}
		nvt_read_fw_history_all();
		nvt_fw_reload_recovery();
#ifdef TOUCH_FOD_SUPPORT
		if (bTouchIsAwake)
			nvt_fod_attn_status_recovery();
#endif /* #ifdef TOUCH_FOD_SUPPORT */
		goto XFER_ERROR;
	}
#endif /* #if NVT_TOUCH_WDT_RECOVERY */

	if ((bTouchIsAwake == 0) || ts->xm_htc_report_coordinate) {
		ret = nvt_ts_point_data_checksum(point_data, POINT_DATA_CHECKSUM_LEN);
		if (ret) {
			goto XFER_ERROR;
		}
	}

#if WAKEUP_GESTURE
	if (bTouchIsAwake == 0) {
		input_id = (uint8_t)(point_data[1] >> 3);
		nvt_ts_wakeup_gesture_report(input_id, point_data);
		if (ts->pen_support) {
			pen_format_id = point_data[66];
			nvt_ts_pen_wakeup_gesture_report(pen_format_id);
		}
		goto XFER_ERROR;
	}
#endif

	if (ts->xm_htc_report_coordinate) {
		finger_cnt = 0;

		for (i = 0; i < ts->max_touch_num; i++) {
			position = 1 + 6 * i;
			input_id = (uint8_t)(point_data[position + 0] >> 3);
			if ((input_id == 0) || (input_id > ts->max_touch_num))
				continue;

			if (((point_data[position] & 0x07) == 0x01) || ((point_data[position] & 0x07) == 0x02)) {	//finger down (enter & moving)
#if NVT_TOUCH_ESD_PROTECT
				/* update interrupt timer */
				irq_timer = jiffies;
#endif /* #if NVT_TOUCH_ESD_PROTECT */
				input_x = (uint32_t)(point_data[position + 1] << 4) + (uint32_t) (point_data[position + 2]);
				input_y = (uint32_t)(point_data[position + 3] << 4) + (uint32_t) (point_data[position + 4]);
				if ((input_x > (TOUCH_MAX_WIDTH - 1)) || (input_y > (TOUCH_MAX_HEIGHT - 1)))
					continue;
				input_w = (uint32_t)(point_data[position + 5]);
				if (input_w == 0)
					input_w = 1;
				input_p = (uint32_t)(point_data[1 + 98 + i]);
				if (input_p == 0)
					input_p = 1;

#if MT_PROTOCOL_B
				press_id[input_id - 1] = 1;
				input_mt_slot(ts->input_dev, input_id - 1);
				input_mt_report_slot_state(ts->input_dev, MT_TOOL_FINGER, true);
#else /* MT_PROTOCOL_B */
				input_report_abs(ts->input_dev, ABS_MT_TRACKING_ID, input_id - 1);
				input_report_key(ts->input_dev, BTN_TOUCH, 1);
#endif /* MT_PROTOCOL_B */

				input_report_abs(ts->input_dev, ABS_MT_POSITION_X, input_x * SUPER_RESOLUTION_FACOTR);
				input_report_abs(ts->input_dev, ABS_MT_POSITION_Y, input_y * SUPER_RESOLUTION_FACOTR);
				input_report_abs(ts->input_dev, ABS_MT_TOUCH_MAJOR, input_w);
				input_report_abs(ts->input_dev, ABS_MT_PRESSURE, input_p);

#if MT_PROTOCOL_B
#else /* MT_PROTOCOL_B */
				input_mt_sync(ts->input_dev);
#endif /* MT_PROTOCOL_B */

				finger_cnt++;
			}
		}

#if MT_PROTOCOL_B
		for (i = 0; i < ts->max_touch_num; i++) {
			if (press_id[i] != 1) {
				input_mt_slot(ts->input_dev, i);
				input_report_abs(ts->input_dev, ABS_MT_TOUCH_MAJOR, 0);
				input_report_abs(ts->input_dev, ABS_MT_PRESSURE, 0);
				input_mt_report_slot_state(ts->input_dev, MT_TOOL_FINGER, false);
			}
		}

		input_report_key(ts->input_dev, BTN_TOUCH, (finger_cnt > 0));
#else /* MT_PROTOCOL_B */
		if (finger_cnt == 0) {
			input_report_key(ts->input_dev, BTN_TOUCH, 0);
			input_mt_sync(ts->input_dev);
		}
#endif /* MT_PROTOCOL_B */

		input_sync(ts->input_dev);

		if (ts->pen_support) {
	/*
			//--- dump pen buf ---
			printk("%02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X\n",
				point_data[66], point_data[67], point_data[68], point_data[69], point_data[70],
				point_data[71], point_data[72], point_data[73], point_data[74], point_data[75],
				point_data[76], point_data[77], point_data[78], point_data[79]);
	*/
#if CHECK_PEN_DATA_CHECKSUM
			if (nvt_ts_pen_data_checksum(&point_data[66], PEN_DATA_LEN)) {
				// pen data packet checksum not match, skip it
				goto XFER_ERROR;
			}
#endif // #if CHECK_PEN_DATA_CHECKSUM

			// parse and handle pen report
			pen_format_id = point_data[66];
			if (pen_format_id != 0xFF) {
				if (pen_format_id == 0x01) {
					// report pen data
					pen_x = (uint32_t)(point_data[67] << 8) + (uint32_t)(point_data[68]);
					pen_y = (uint32_t)(point_data[69] << 8) + (uint32_t)(point_data[70]);
					if ((pen_x > (PEN_MAX_WIDTH - 1)) || (pen_y > (PEN_MAX_HEIGHT - 1)))
						goto XFER_ERROR;
					pen_pressure = (uint32_t)(point_data[71] << 8) + (uint32_t)(point_data[72]);
					pen_tilt_x = (int32_t)point_data[73];
					pen_tilt_y = (int32_t)point_data[74];
					pen_distance = (uint32_t)(point_data[75] << 8) + (uint32_t)(point_data[76]);
					pen_btn1 = (uint32_t)(point_data[77] & 0x01);
					pen_btn2 = (uint32_t)((point_data[77] >> 1) & 0x01);
					pen_battery = (uint32_t)point_data[78];
	//				printk("x=%d,y=%d,p=%d,tx=%d,ty=%d,d=%d,b1=%d,b2=%d,bat=%d\n", pen_x, pen_y, pen_pressure,
	//						pen_tilt_x, pen_tilt_y, pen_distance, pen_btn1, pen_btn2, pen_battery);

					input_report_abs(ts->pen_input_dev, ABS_X, pen_x * SUPER_RESOLUTION_FACOTR);
					input_report_abs(ts->pen_input_dev, ABS_Y, pen_y * SUPER_RESOLUTION_FACOTR);
					input_report_abs(ts->pen_input_dev, ABS_PRESSURE, pen_pressure);
					input_report_key(ts->pen_input_dev, BTN_TOUCH, !!pen_pressure);
					input_report_abs(ts->pen_input_dev, ABS_TILT_X, pen_tilt_x);
					input_report_abs(ts->pen_input_dev, ABS_TILT_Y, pen_tilt_y);
					input_report_abs(ts->pen_input_dev, ABS_DISTANCE, pen_distance);
					if (!!pen_distance || !!pen_pressure) {
						input_report_key(ts->pen_input_dev, BTN_TOOL_PEN, !!pen_distance || !!pen_pressure);
					} else {
						// if pen_distance = 0 AND pen_pressure = 0, do not report "BTN_DIGI UP" in this situation
					}
					input_report_key(ts->pen_input_dev, BTN_STYLUS, pen_btn1);
					input_report_key(ts->pen_input_dev, BTN_STYLUS2, pen_btn2);
					// TBD: pen battery event report
					// NVT_LOG("pen_battery=%d\n", pen_battery);
				} else if (pen_format_id == 0xF0) {
					// report Pen ID
				} else {
					NVT_ERR("Unknown pen format id!\n");
					goto XFER_ERROR;
				}
			} else { // pen_format_id = 0xFF, i.e. no pen present
				input_report_abs(ts->pen_input_dev, ABS_X, 0);
				input_report_abs(ts->pen_input_dev, ABS_Y, 0);
				input_report_abs(ts->pen_input_dev, ABS_PRESSURE, 0);
				input_report_abs(ts->pen_input_dev, ABS_TILT_X, 0);
				input_report_abs(ts->pen_input_dev, ABS_TILT_Y, 0);
				input_report_abs(ts->pen_input_dev, ABS_DISTANCE, 0);
				input_report_key(ts->pen_input_dev, BTN_TOUCH, 0);
				input_report_key(ts->pen_input_dev, BTN_TOOL_PEN, 0);
				input_report_key(ts->pen_input_dev, BTN_STYLUS, 0);
				input_report_key(ts->pen_input_dev, BTN_STYLUS2, 0);
			}

			input_sync(ts->pen_input_dev);
		} /* if (ts->pen_support) */
	} else {
		//thp start 6.8
		if (NULL == tp_frame_drive_nova) {
			printk("nvt-ts:     tp_frame_drive_nova is null, check get_raw_data_base");
			goto XFER_ERROR;
		}
		memcpy(ts->eventbuf_debug, ts->data_buf + 1, EVENTBUF_DEBUG_LEN);
		frame_data_packet = ts->data_buf + 1 + 256;
		// check packet  crc  crc_len  crc_r  crc_r_len
		pre_data_packet_2bytes =  *((uint16_t *)(frame_data_packet));
		crc = *((uint16_t *)(frame_data_packet + 4));
		crc_len = *((int32_t *)(frame_data_packet + 8));
		crc_r = *((uint16_t *)(frame_data_packet + 12));
		crc_r_len = *((int32_t *)(frame_data_packet + 16));
		ic_frame_cnt = *((int16_t *)(frame_data_packet + 28));
		if (((crc_len != XM_HTC_DEFAULT_FINGER_PACKET_LEN && crc_len != XM_HTC_DEFAULT_STYLUS_PACKET_LEN) || (crc_r != ((uint16_t)(~crc))) || (crc_r_len != ~crc_len)) && (pre_data_packet_2bytes != 0xffff) ) {
			printk("nvt-ts:  packet  wrong(crc=0x%04X, crc_len=0x%08X, crc_r=0x%04X, crc_r_len=0x%08X)!\n",
					crc, crc_len, crc_r, crc_r_len);
			goto XFER_ERROR;
		}
		/* copy data */
		ktime_get_real_ts64(&time);
		if (ts->frame_len > NOVA_THP_FRAME_SIZE) {
			NVT_ERR("ts->frame_len %d is over %d\n", ts->frame_len, NOVA_THP_FRAME_SIZE);
			goto XFER_ERROR;
		}
		memset(tp_frame_drive_nova->thp_frame_buf, 0, NOVA_THP_FRAME_SIZE);
		memcpy(tp_frame_drive_nova->thp_frame_buf, frame_data_packet, ts->frame_len);
		tp_frame_drive_nova->time_ns = timespec64_to_ns(&time);
		tp_frame_drive_nova->fod_pressed = ts->fod_finger;
		tp_frame_drive_nova->fod_trackingId = 0;
		tp_frame_drive_nova->frame_cnt = thp_cnt++;
#if NVT_PARSE_DATA_ENABLE
		nvt_ts_parse_data_func(frame_data_packet);
#endif //NVT_PARSE_DATA_ENABLE
		// ToDo: memcpy(xm_htc_frame_data_buf, frame_data_packet, sizeof(struct xm_htc_frame_data));

		/* start of fw debug frame data */
		if (ts->fw_debug_frame_data_switch) {
			fw_debug_frame_data_offset = ts->mmap->FW_DEBUG_FRAME_DATA_ADDR - ts->mmap->EVENT_BUF_ADDR;
			fw_debug_frame_data = ts->data_buf + 1 + fw_debug_frame_data_offset;
			tp_frame_drive_nova->dump_type =
				*(fw_debug_frame_data - FW_DEBUG_FRAME_DATA_DUMP_TYPE_LEN) |
				(*(fw_debug_frame_data - FW_DEBUG_FRAME_DATA_DUMP_TYPE_LEN + 1) << 8);
			pRepotDbgBufThp = (struct ST_RepotDbgBufThp *)(tp_frame_drive_nova->thp_dbg_buf);
			pRepotDbgBufThp->frame_no = ic_frame_cnt;
			memset(pRepotDbgBufThp->frame_data, 0, NOVA_THP_FRAME_SIZE);
			memcpy(pRepotDbgBufThp->frame_data, fw_debug_frame_data, FW_DEBUG_FRAME_DATA_TOTAL_LEN);
		}
		/* end of fw debug frame data */

		notify_raw_data_update(0);
	} /* if (ts->xm_htc_report_coordinate) */

#if NVT_TOUCH_FREQ_HOP_NOTIFY
	nvt_check_freq_hop_state(point_data, data_buf_len);
#endif /* #if NVT_TOUCH_FREQ_HOP_NOTIFY */

XFER_ERROR:

	mutex_unlock(&ts->lock);

	if (pm_qos_added) {
		dev_pm_qos_remove_request(&ts->dev_pm_qos_req_irq);
		pm_qos_added = 0;
	}

	return IRQ_HANDLED;
}
#endif /* #if TOUCH_THP_SUPPORT */

/*******************************************************
Description:
	Novatek touchscreen check chip version trim function.

return:
	Executive outcomes. 0---NVT IC. -1---not NVT IC.
*******************************************************/
static int32_t nvt_ts_check_chip_ver_trim(struct nvt_ts_hw_reg_addr_info hw_regs)
{
	uint8_t buf[8] = {0};
	int32_t retry = 0;
	int32_t list = 0;
	int32_t i = 0;
	int32_t found_nvt_chip = 0;
	int32_t ret = -1;
	uint8_t enb_casc = 0;

	/* hw reg mapping */
	ts->chip_ver_trim_addr = hw_regs.chip_ver_trim_addr;
	ts->swrst_sif_addr = hw_regs.swrst_sif_addr;
	ts->bld_spe_pups_addr = hw_regs.bld_spe_pups_addr;

	NVT_LOG("check chip ver trim\n");

	//---Check for 5 times---
	for (retry = 5; retry > 0; retry--) {

		nvt_bootloader_reset();

		nvt_set_page(ts->chip_ver_trim_addr);

		buf[0] = ts->chip_ver_trim_addr & 0x7F;
		buf[1] = 0x00;
		buf[2] = 0x00;
		buf[3] = 0x00;
		buf[4] = 0x00;
		buf[5] = 0x00;
		buf[6] = 0x00;
		CTP_SPI_WRITE(ts->client, buf, 7);

		buf[0] = ts->chip_ver_trim_addr & 0x7F;
		buf[1] = 0x00;
		buf[2] = 0x00;
		buf[3] = 0x00;
		buf[4] = 0x00;
		buf[5] = 0x00;
		buf[6] = 0x00;
		CTP_SPI_READ(ts->client, buf, 7);
		NVT_LOG("buf[1]=0x%02X, buf[2]=0x%02X, buf[3]=0x%02X, buf[4]=0x%02X, buf[5]=0x%02X, buf[6]=0x%02X\n",
			buf[1], buf[2], buf[3], buf[4], buf[5], buf[6]);

		// compare read chip id on supported list
		for (list = 0; list < (sizeof(trim_id_table) / sizeof(struct nvt_ts_trim_id_table)); list++) {
			found_nvt_chip = 0;

			// compare each byte
			for (i = 0; i < NVT_ID_BYTE_MAX; i++) {
				if (trim_id_table[list].mask[i]) {
					if (buf[i + 1] != trim_id_table[list].id[i])
						break;
				}
			}

			if (i == NVT_ID_BYTE_MAX) {
				found_nvt_chip = 1;
			}

			if (found_nvt_chip) {
				NVT_LOG("This is NVT touch IC\n");
				if (trim_id_table[list].mmap->ENB_CASC_REG.addr) {
					/* check single or cascade */
					nvt_read_reg(trim_id_table[list].mmap->ENB_CASC_REG, &enb_casc);
					/* NVT_LOG("ENB_CASC=0x%02X\n", enb_casc); */
					if (enb_casc & 0x01) {
						NVT_LOG("Single Chip\n");
						ts->mmap = trim_id_table[list].mmap;
						ts->is_cascade = false;
					} else {
						NVT_LOG("Cascade Chip\n");
						ts->mmap = trim_id_table[list].mmap_casc;
						ts->is_cascade = true;
					}
				} else {
					/* for chip that do not have ENB_CASC */
					ts->mmap = trim_id_table[list].mmap;
				}
				/* hw info */
				ts->hw_crc = trim_id_table[list].hwinfo->hw_crc;
				ts->auto_copy = trim_id_table[list].hwinfo->auto_copy;
				ts->bld_multi_header = trim_id_table[list].hwinfo->bld_multi_header;
				ts->bld_ilm_dlm_crc_info_ver = trim_id_table[list].hwinfo->bld_ilm_dlm_crc_info_ver;
				ts->sensing_mode = trim_id_table[list].hwinfo->sensing_mode;

				/* hw reg re-mapping */
				ts->chip_ver_trim_addr = trim_id_table[list].hwinfo->hw_regs->chip_ver_trim_addr;
				ts->swrst_sif_addr = trim_id_table[list].hwinfo->hw_regs->swrst_sif_addr;
				ts->bld_spe_pups_addr = trim_id_table[list].hwinfo->hw_regs->bld_spe_pups_addr;

				NVT_LOG("set reg chip_ver_trim_addr=0x%06x, "
						"swrst_sif_addr=0x%06x, bld_spe_pups_addr=0x%06x\n",
						ts->chip_ver_trim_addr, ts->swrst_sif_addr, ts->bld_spe_pups_addr);

				ret = 0;
				goto out;
			} else {
				ts->mmap = NULL;
				ret = -1;
			}
		}

		msleep(10);
	}

out:
	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen check chip version trim loop
	function. Check chip version trim via hw regs table.

return:
	Executive outcomes. 0---NVT IC. -1---not NVT IC.
*******************************************************/
static int32_t nvt_ts_check_chip_ver_trim_loop(void) {
	uint8_t i = 0;
	int32_t ret = 0;

	struct nvt_ts_hw_reg_addr_info hw_regs_table[] = {
		hw_reg_addr_info,
		hw_reg_addr_info_old_spe2
	};

	for (i = 0; i < (sizeof(hw_regs_table) / sizeof(struct nvt_ts_hw_reg_addr_info)); i++) {
		//---check chip version trim---
		ret = nvt_ts_check_chip_ver_trim(hw_regs_table[i]);
		if (!ret) {
			break;
		}
	}

	return ret;
}

/* MIPP Start */

static int32_t nvt_set_pen_hopping_ack(void)
{
	uint8_t buf[8] = {0};
	int32_t ret = 0;
	int32_t i = 0;
	int32_t retry = 5;

	if (ts->xm_htc_firmware_updating) {
		NVT_ERR("ts->xm_htc_firmware_updating=%d\n", ts->xm_htc_firmware_updating);
		return -EBUSY;
	}

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++\n");

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */

	//---set xdata index to EVENT BUF ADDR---
	ret = nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);
	if (ret < 0) {
		NVT_ERR("Set event buffer index fail!\n");
		goto out;
	}

	for (i = 0; i < retry; i++) {
		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0x7C;

		ret = CTP_SPI_WRITE(ts->client, buf, 2);
		if (ret < 0) {
			NVT_ERR("spi write fail!\n");
			goto out;
		}

		usleep_range(20000, 20000);

		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0xFF;
		CTP_SPI_READ(ts->client, buf, 2);
		if (buf[1] == 0x00)
			break;
	}

	if (unlikely(i >= retry)) {
		NVT_ERR("send cmd failed, buf[1] = 0x%02X\n", buf[1]);
		ret = -1;
		nvt_read_fw_history(ts->mmap->MMAP_HISTORY_EVENT0);
		nvt_read_fw_history(ts->mmap->MMAP_HISTORY_EVENT1);
	} else {
		NVT_LOG("send cmd success, tried %d times\n", i);
		ret = 0;
	}

out:
	NVT_LOG("--\n");
	return ret;
}

/* MIPP End */

//thp start 6.8
static int nvt_enable_touch_raw(int en)
{
	// if (en) {
		//cleanUp(0);
		ts->enable_touch_raw = true;
		add_common_data_to_buf(0, SET_CUR_VALUE, DATA_MODE_82, 1, &ts->is_usb_exist);
	// } else {
	// 	//cleanUp(1);
	// 	ts->enable_touch_raw = false;
	// }
	// ts->need_update_firmware = true;
	// nvt_match_fw();
	mutex_lock(&ts->lock);
	nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
	mutex_unlock(&ts->lock);
	return 0;
}
//thp end 6.8

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
// static struct xiaomi_touch_interface xiaomi_touch_interfaces;
static hardware_operation_t hardware_operation;
static hardware_param_t hardware_param;
#define VALUE_TYPE_SIZE 5
static int touch_mode[DATA_MODE_49][VALUE_TYPE_SIZE];

static void nvt_init_touchmode_data(void)
{
	int i;

	NVT_LOG("%s,ENTER\n", __func__);
	/* Touch Game Mode Switch */
	touch_mode[DATA_MODE_0][GET_MAX_VALUE] = 1;
	touch_mode[DATA_MODE_0][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_0][GET_DEF_VALUE] = 0;
	touch_mode[DATA_MODE_0][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_0][GET_CUR_VALUE] = 0;

	/* Acitve Mode */
	touch_mode[DATA_MODE_1][GET_MAX_VALUE] = 1;
	touch_mode[DATA_MODE_1][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_1][GET_DEF_VALUE] = 0;
	touch_mode[DATA_MODE_1][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_1][GET_CUR_VALUE] = 0;

	/* Tap Sensivity */
	touch_mode[DATA_MODE_2][GET_MAX_VALUE] = 4;
	touch_mode[DATA_MODE_2][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_2][GET_DEF_VALUE] = 2;
	touch_mode[DATA_MODE_2][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_2][GET_CUR_VALUE] = 0;

	/* Touch Tolerance */
	touch_mode[DATA_MODE_3][GET_MAX_VALUE] = 4;
	touch_mode[DATA_MODE_3][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_3][GET_DEF_VALUE] = 2;
	touch_mode[DATA_MODE_3][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_3][GET_CUR_VALUE] = 0;

	/* Touch Aim Sensitivity */
	touch_mode[DATA_MODE_4][GET_MAX_VALUE] = 4;
	touch_mode[DATA_MODE_4][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_4][GET_DEF_VALUE] = 2;
	touch_mode[DATA_MODE_4][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_4][GET_CUR_VALUE] = 0;

	/* [Touch Tap Stability */
	touch_mode[DATA_MODE_5][GET_MAX_VALUE] = 4;
	touch_mode[DATA_MODE_5][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_5][GET_DEF_VALUE] = 2;
	touch_mode[DATA_MODE_5][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_5][GET_CUR_VALUE] = 0;

	touch_mode[DATA_MODE_6][GET_MAX_VALUE] = 3;
	touch_mode[DATA_MODE_6][GET_MIN_VALUE] = 1;
	touch_mode[DATA_MODE_6][GET_DEF_VALUE] = 1;
	touch_mode[DATA_MODE_6][SET_CUR_VALUE] = 1;
	touch_mode[DATA_MODE_6][GET_CUR_VALUE] = 1;

	/* Panel orientation*/
	touch_mode[DATA_MODE_8][GET_MAX_VALUE] = 3;
	touch_mode[DATA_MODE_8][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_8][GET_DEF_VALUE] = 0;
	touch_mode[DATA_MODE_8][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_8][GET_CUR_VALUE] = 0;

	/* Edge filter area*/
	touch_mode[DATA_MODE_7][GET_MAX_VALUE] = 3;
	touch_mode[DATA_MODE_7][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_7][GET_DEF_VALUE] = 2;
	touch_mode[DATA_MODE_7][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_7][GET_CUR_VALUE] = 0;

	/* Resist RF interference*/
	touch_mode[DATA_MODE_12][GET_MAX_VALUE] = 1;
	touch_mode[DATA_MODE_12][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_12][GET_DEF_VALUE] = 0;
	touch_mode[DATA_MODE_12][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_12][GET_CUR_VALUE] = 0;

	/* DATA_MODE_14 */
	touch_mode[DATA_MODE_14][GET_MAX_VALUE] = 1;
	touch_mode[DATA_MODE_14][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_14][GET_DEF_VALUE] = 0;
	touch_mode[DATA_MODE_14][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_14][GET_CUR_VALUE] = 0;

	/* DATA_MODE_22 */
	touch_mode[DATA_MODE_22][GET_MAX_VALUE] = 0xFFFF;
	touch_mode[DATA_MODE_22][GET_MIN_VALUE] = 1;
	touch_mode[DATA_MODE_22][GET_DEF_VALUE] = 0;
	touch_mode[DATA_MODE_22][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_22][GET_CUR_VALUE] = 0;

	/* DATA_MODE_24 */
	touch_mode[DATA_MODE_24][GET_MAX_VALUE] = 1;
	touch_mode[DATA_MODE_24][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_24][GET_DEF_VALUE] = 0;
	touch_mode[DATA_MODE_24][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_24][GET_CUR_VALUE] = 0;

	/* DATA_MODE_47 */
	touch_mode[DATA_MODE_47][GET_MAX_VALUE] = 1;
	touch_mode[DATA_MODE_47][GET_MIN_VALUE] = 0;
	touch_mode[DATA_MODE_47][GET_DEF_VALUE] = 0;
	touch_mode[DATA_MODE_47][SET_CUR_VALUE] = 0;
	touch_mode[DATA_MODE_47][GET_CUR_VALUE] = 0;

	for (i = 0; i < DATA_MODE_49; i++) {
		NVT_LOG("mode:%d, set cur:%d, get cur:%d, def:%d min:%d max:%d\n",
			i,
			touch_mode[i][SET_CUR_VALUE],
			touch_mode[i][GET_CUR_VALUE],
			touch_mode[i][GET_DEF_VALUE],
			touch_mode[i][GET_MIN_VALUE],
			touch_mode[i][GET_MAX_VALUE]);
	}

	return;
}

static void nvt_set_gesture_mode(int value)
{
	if (!ts) {
		NVT_ERR("Driver data is not initialized");
		return;
	}
	NVT_LOG("set gesture mode:%d\n", value);
	if (ts->ic_state <= NVT_IC_RESUME_IN && ts->ic_state != NVT_IC_INIT ) {
		ts->gesture_command_delayed = value;
		NVT_LOG("Screen off, don't set gesture flag(%02x), ic state is %d", value, ts->ic_state);
	} else if (ts->ic_state >= NVT_IC_RESUME_OUT) {
		NVT_LOG("Screen on, set gesture flag(%02x), ic state is %d", value, ts->ic_state);
		ts->gesture_command = value;
		if (ts->panel)
			dsi_panel_gesture_enable(ts->panel, !!ts->gesture_command);
	}
}

static int nvt_enable_gesture_mode(int value)
{
	int32_t ret = 0;
	uint8_t doubletap_enable = 0;
	uint8_t singletap_enable = 0;
	uint8_t fod_enable = 0;
	uint8_t buf[4] = {0};
	int32_t i;
	const int32_t retry = 3;
	int16_t get_gesture_switch;

	// set gesture enable/disable
	for (i = 0; i < retry; i++) {
		nvt_xm_htc_set_gesture_switch(ts->gesture_command);
		ret = nvt_xm_htc_get_gesture_switch(&get_gesture_switch);
		if ((ret == 0) && (ts->gesture_command == get_gesture_switch))
			break;
	}
	if (unlikely(i >= retry)) {
		NVT_ERR("set gesture switch 0x%04X fail! get_gesture_switch=0x%04X\n", ts->gesture_command, get_gesture_switch);
		nvt_read_fw_history_all();
	} else {
		NVT_LOG("set gesture switch 0x%04X success, tried %d times\n", ts->gesture_command, i);
	}

	if (value) {
		/* DoubleClick wakeup CMD was sent by display to meet timing */
		doubletap_enable = ts->gesture_command & 0x01;
		singletap_enable = ts->gesture_command & 0x02;
		fod_enable = ts->gesture_command & 0x04;
		/*---write command to enter "wakeup gesture mode"---*/
		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0x13;
		ret = CTP_SPI_WRITE(ts->client, buf, 2);
		if (ret < 0) {
			NVT_ERR("set cmd failed!\n");
		}
		NVT_LOG("Gesture mode on, %s singletap gesture, %s doubletap gesture, %s fod\n",
				singletap_enable ? "Enable" : "Disable", doubletap_enable ? "Enable" : "Disable", fod_enable ? "Enable" : "Disable");
	} else {
		/*---write command to enter "deep sleep mode"---*/
		buf[0] = EVENT_MAP_HOST_CMD;
		buf[1] = 0x11;
		ret = CTP_SPI_WRITE(ts->client, buf, 2);
		if (ret < 0) {
			NVT_ERR("set cmd failed!\n");
		}
		/* SPI Pinctrl setup */
		if (ts->ts_pinctrl) {
			ret = pinctrl_select_state(ts->ts_pinctrl, ts->pinctrl_state_suspend);
			if (ret < 0) {
				NVT_ERR("Failed to select %s pinstate %d\n",
					PINCTRL_STATE_SUSPEND, ret);
			}
		} else {
			NVT_ERR("Failed to init pinctrl\n");
		}
		/* SPI Pinctrl setup end */

		NVT_LOG("Enter deep sleep mode\n");
	}

	return ret;
}

//thp start 6.8
static int nvt_enable_game_mode(int value)
{
	int ret;
	uint8_t buf[8] = {0};

	if (ts->xm_htc_firmware_updating) {
		NVT_ERR("ts->xm_htc_firmware_updating=%d\n", ts->xm_htc_firmware_updating);
		return -EBUSY;
	}

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return -EBUSY;
	}

	NVT_LOG("++\n");
	/* ---set xdata index to EVENT BUF ADDR--- */
	ret = nvt_set_page(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD);
	if (ret < 0) {
		NVT_ERR("Set event buffer index fail!\n");
		goto  nvt_enable_game_mode_err;
	}

	buf[0] = EVENT_MAP_HOST_CMD;
	buf[1] = 0xBF;	//0x50
	buf[2] = 0x0F;	//0x51
	buf[3] = 0x00; // 0x52 write:0x00 read:0x01
	buf[4] = value & 0xFF;	//0x53	value_l
	buf[5] = 0x00;	//0x54  value_h

	ret = CTP_SPI_WRITE(ts->client, buf, 6);
	if (ret < 0) {
		NVT_ERR("Write sensitivity switch command fail!\n");
		goto nvt_enable_game_mode_err;
	}

nvt_enable_game_mode_err:
	NVT_LOG("--\n");
	return ret;
}

static int nvt_enable_thp_onoff(u32 value)
{
	ts->enable_touch_raw = !!value;
	return 1;
}

static int nvt_enable_thp_selfcap_scan(int en)
{
	return 0;
}

//thp end 6.8

static void nvt_set_fod_downup(int enable){
	if (enable) {
		NVT_LOG("thp fod down\n");
		ts->fod_finger = true;
		input_report_key(ts->input_dev, BTN_INFO, 1);
		input_sync(ts->input_dev);
		//update_fod_press_status(1);
	} else {
		NVT_LOG("thp fod up\n");
		ts->fod_finger = false;
		input_report_key(ts->input_dev, BTN_INFO, 0);
		input_sync(ts->input_dev);
		//update_fod_press_status(0);
	}
}

int update_pen_status(bool enforce_send_cmd) {
	int32_t ret = 0;
	int enable = 0;
	static int enable_last_time = -1;

	NVT_LOG("++, enforce_send_cmd:%d, bluetooth:%d, charge:%d, gamemode:%d, enable_last_time:%d\n",
		enforce_send_cmd, ts->pen_bluetooth_connect, ts->pen_charge_connect, ts->gamemode_enable, enable_last_time);

	mutex_lock(&ts->pen_switch_lock);
	if (!bTouchIsAwake || !ts) {
		NVT_LOG("touch suspend, stop switch");
		goto nvt_set_pen_enable_out;
	}

	#ifdef CONFIG_FACTORY_BUILD
	/* pen_bluetooth_connect enable by default */
	ts->pen_bluetooth_connect = 1;
	NVT_LOG("This is factory mode, set pen_bluetooth_connect as 1");
	#endif // CONFIG_FACTORY_BUILD
	enable = (ts->pen_bluetooth_connect) && (!(ts->pen_charge_connect) && (!(ts->gamemode_enable)));
	if(enable_last_time == enable) {
		if(!enforce_send_cmd) {
			goto nvt_set_pen_enable_out;
		}
	}

	ret = nvt_xm_htc_set_stylus_enable(!!enable);
	if (ret < 0) {
		NVT_ERR("nvt_xm_htc_set_stylus_enable fail! ret=%d\n", ret);
		goto nvt_set_pen_enable_out;
	}

	#ifdef CONFIG_TOUCHSCREEN_STYLUS_CONNECT_STRATEGY
	/* notify surfaceflinger */
	if(enforce_send_cmd && (enable_last_time == enable) ) {
		/* skip notify surfaceflinger */
		NVT_LOG("enable_last_time = %d, enable = %d, enforce_send_cmd = %d, skip notify surfaceflinger", enable_last_time, enable, enforce_send_cmd);
		goto nvt_set_pen_enable_out;
	}
	#endif //CONFIG_TOUCHSCREEN_STYLUS_CONNECT_STRATEGY

	#if TOUCH_THP_SUPPORT
	add_common_data_to_buf(0, SET_CUR_VALUE, DATA_MODE_161, 1, &enable);
	#endif

	enable_last_time = enable;

nvt_set_pen_enable_out:
	mutex_unlock(&ts->pen_switch_lock);
	NVT_LOG("--\n");

	return ret;
}

static void release_pen_event(void) {
	if (ts && ts->pen_input_dev) {
		input_report_abs(ts->pen_input_dev, ABS_X, 0);
		input_report_abs(ts->pen_input_dev, ABS_Y, 0);
		input_report_abs(ts->pen_input_dev, ABS_PRESSURE, 0);
		input_report_abs(ts->pen_input_dev, ABS_TILT_X, 0);
		input_report_abs(ts->pen_input_dev, ABS_TILT_Y, 0);
		input_report_abs(ts->pen_input_dev, ABS_DISTANCE, 0);
		input_report_key(ts->pen_input_dev, BTN_TOUCH, 0);
		input_report_key(ts->pen_input_dev, BTN_TOOL_PEN, 0);
		input_sync(ts->pen_input_dev);
	}
}

static void nvt_fw_reload_recovery(void)
{
	int i = 0;

	NVT_LOG("++\n");

	/* release all touches */
	if(ts && ts->input_dev) {
#if MT_PROTOCOL_B
		for (i = 0; i < ts->max_touch_num; i++) {
			input_mt_slot(ts->input_dev, i);
			input_report_abs(ts->input_dev, ABS_MT_TOUCH_MAJOR, 0);
			input_report_abs(ts->input_dev, ABS_MT_PRESSURE, 0);
			input_mt_report_slot_state(ts->input_dev, MT_TOOL_FINGER, 0);
		}
#endif
		input_report_key(ts->input_dev, BTN_TOUCH, 0);
#if !MT_PROTOCOL_B
		input_mt_sync(ts->input_dev);
#endif
		input_sync(ts->input_dev);
	}
	/* release pen event */
	release_pen_event();
	/* reload fw should update_pen_status again */
	if (ts->pen_support)
		update_pen_status(true);
	/* reload fw should setup power_supply mode again */
	ts->is_usb_exist = -1;
	queue_work(ts->event_wq, &ts->power_supply_work);
	/* reload gesture cmd when open gesture*/
	if (!(!ts) && (!bTouchIsAwake) && (ts->gesture_command)) {
		nvt_enable_gesture_mode(true);
	}
	if (bTouchIsAwake) {
		nvt_xm_htc_set_gesture_switch(0);

		if (ts->report_rate_status > 0)
			nvt_xm_htc_set_report_rate(ts->report_rate_status);
	}
	/* reload fw should update touchfeature again */
	if(!ts->gamemode_enable) {
		touch_mode[DATA_MODE_8][GET_CUR_VALUE] =
			touch_mode[DATA_MODE_8][GET_DEF_VALUE];

		touch_mode[DATA_MODE_12][GET_CUR_VALUE] =
			touch_mode[DATA_MODE_12][GET_DEF_VALUE];
	} else {
		for(i = 0; i < DATA_MODE_13; i++) {
			touch_mode[i][GET_CUR_VALUE] =
				touch_mode[i][GET_DEF_VALUE];
		}
	}
	// queue_work(ts->set_touchfeature_wq, &ts->set_touchfeature_work);

	NVT_LOG("--\n");
}
#ifdef TOUCH_FOD_SUPPORT
static void nvt_xiaomi_touch_fod_attn_test(int value)
{
	int ret = 0;
	int16_t fod_attn_status;

	if (ts->xm_htc_firmware_updating) {
		NVT_ERR("ts->xm_htc_firmware_updating=%d\n", ts->xm_htc_firmware_updating);
		return;
	}
	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return;
	}
	NVT_LOG("value = %d\n", value);
	mutex_lock(&ts->lock);

	if (value == 0) {
		/*force FOD ATTN INTR2 low*/
		ret = nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_FORCE_LOW);
	} else if (value == 1) {
		/*force FOD ATTN INTR2 high*/
		ret = nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_FORCE_HIGH);
	} else if (value == 2) {
		/*Test clear*/
		ret = nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_DEFAULT);
	} else if (value == 3) {
		/*read FOD ATTN INTR2 status*/
		ret = nvt_xm_htc_get_fod_attn_status(&fod_attn_status);
		goto exit;
	} else {
		NVT_LOG("invalid value\n");
		goto exit;
	}

exit:
	mutex_unlock(&ts->lock);

	return;
}

static void nvt_xiaomi_touch_fod_low_attn(int value)
{
	int ret = 0;

	if (ts->xm_htc_firmware_updating) {
		NVT_ERR("ts->xm_htc_firmware_updating=%d\n", ts->xm_htc_firmware_updating);
		return;
	}
	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return;
	}
	NVT_LOG("value = %d\n", value);
	mutex_lock(&ts->lock);

	if (value == 0) {
		ret = nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_FOREVER_LOW);
		ts->fod_attn_forever_low_status = 1;
	} else if (value == 1) {
		ret = nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_DEFAULT);
		ts->fod_attn_forever_low_status = 0;
	} else {
		NVT_LOG("invalid value\n");
		goto exit;
	}
exit:
	mutex_unlock(&ts->lock);

	return;
}

static int32_t nvt_fod_attn_status_recovery(void)
{
	int32_t ret = 0;

	NVT_LOG("++\n");

	if (ts->fod_attn_forever_low_status) {
		ret = nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_FOREVER_LOW);
	} else {
		if (ts->thp_fod_attn_status == 1) {
			ret = nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_USER_HIGH);
		} else if (ts->thp_fod_attn_status == 0 && ts->fod_finger == 0) {
			ret = nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_USER_LOW);
		}
	}

	NVT_LOG("--\n");

	return ret;
}
#endif /* #ifdef TOUCH_FOD_SUPPORT */

static void nvt_ic_switch_mode(u8 gesture_type)
{
	int gesture_command = 0;
	int nonui_status = driver_get_touch_mode(TOUCH_ID, DATA_MODE_17);
	NVT_LOG("nvt_ic_switch_mode receive gesture_type %d \n",gesture_type);
	if (!bTouchIsAwake && ts->gesture_command && nonui_status != ts->nonui_status) {
		NVT_LOG("nonui status changed from %d to %d\n", ts->nonui_status, nonui_status);
		ts->nonui_status = nonui_status;
		mutex_lock(&ts->lock);
		nvt_xm_htc_set_nonui_tp_on_off(nonui_status);
		mutex_unlock(&ts->lock);
		return;
	}

	if (driver_get_touch_mode(TOUCH_ID, DATA_MODE_14))
		gesture_command |= 0x01;
	if (driver_get_touch_mode(TOUCH_ID, DATA_MODE_11))
		gesture_command |= 0x02;
	if (driver_get_touch_mode(TOUCH_ID, DATA_MODE_10)) {
		gesture_command |= 0x04;
		if (driver_get_touch_mode(TOUCH_ID, DATA_MODE_16))
			gesture_command |= 0x02;
	}
	nvt_set_gesture_mode(gesture_command);
}

/* THP scheme this function will not be called */
static void nvt_cmd_mode_update(long mode_update_flag, int mode_value[DATA_MODE_49])
{
#ifdef TOUCH_THP_SUPPORT
	return;
#endif
	int nvt_value;

	if (mode_update_flag & (1 << DATA_MODE_0)) {
		nvt_value = mode_value[DATA_MODE_0];
		NVT_LOG("Touch gamemode %s", nvt_value ? "on" : "off");
		mutex_lock(&ts->lock);
		nvt_enable_game_mode(nvt_value);
		mutex_unlock(&ts->lock);
		ts->gamemode_enable = !!nvt_value;
	}
}

static void nvt_set_cur_value(int mode, int *value)
{
	int nvt_mode = mode;
	int nvt_value = value[0];
	int idle_scan_cycle = value[1];
	int idle_scan_time = value[2];
	int touch_boost = -1;

	NVT_LOG("mode:%d, value:%d, bTouchIsAwake:%d", nvt_mode, nvt_value, bTouchIsAwake);

	if (nvt_mode < DATA_MODE_49 && nvt_mode != DATA_MODE_35) {
		if (nvt_value > touch_mode[nvt_mode][GET_MAX_VALUE]) {
			nvt_value = touch_mode[nvt_mode][GET_MAX_VALUE];
		} else if (nvt_value < touch_mode[nvt_mode][GET_MIN_VALUE]) {
			nvt_value = touch_mode[nvt_mode][GET_MIN_VALUE];
		}
		touch_mode[nvt_mode][SET_CUR_VALUE] = nvt_value;
	}


	/* MIPP Start */
	if (nvt_mode == DATA_MODE_22 && ts && nvt_value >= 0) {
		if (ts->pen_bluetooth_connect == 0) {
			NVT_LOG("MIPP stylus is disconnect, skip hopping frequency");
			return;
		}

		NVT_LOG("MIPP stylus hopping mode received: %d", nvt_value);
		if ((nvt_value & 0xFF) == MIPP_PEN_FREQUENCY) {
			if (ts->need_send_hopping_ack) {
				mutex_lock(&ts->lock);
				nvt_set_pen_hopping_ack();
				mutex_unlock(&ts->lock);
			}
		} else if ((nvt_value & 0xFF) == MIPP_PEN_VOLTAGE) {
			NVT_LOG("MIPP stylus voltage has mofified");
		} else if ((nvt_value & 0xFF) >= MIPP_BOTH_HOPPING_OFFSET &&
			(nvt_value & 0xFF) < MIPP_PEN_HOPPING_OFFSET) {
			ts->need_send_hopping_ack = true;
			nvt_pen_hopping_frequency(0, (nvt_value & 0xFF) - MIPP_BOTH_HOPPING_OFFSET);
		} else if ((nvt_value & 0xFF) >= MIPP_PEN_HOPPING_OFFSET &&
			(nvt_value & 0xFF) < MIPP_PEN_FREQUENCY) {
			ts->need_send_hopping_ack = false;
			nvt_pen_hopping_frequency(0, (nvt_value & 0xFF) - MIPP_PEN_HOPPING_OFFSET);
		} else {
			NVT_LOG("MIPP stylus id update %d", (nvt_value >> 8) & 0xFF);
		}
		return;
	}
	/* MIPP End */

	if (nvt_mode == DATA_MODE_6) {
		NVT_LOG("This is Expert Mode, mode is %d", nvt_value);
		touch_mode[DATA_MODE_2][SET_CUR_VALUE] =
			ts->gamemode_config[nvt_value - 1][0];
		touch_mode[DATA_MODE_3][SET_CUR_VALUE] =
			ts->gamemode_config[nvt_value - 1][1];
		touch_mode[DATA_MODE_4][SET_CUR_VALUE] =
			ts->gamemode_config[nvt_value - 1][2];
		touch_mode[DATA_MODE_5][SET_CUR_VALUE] =
			ts->gamemode_config[nvt_value - 1][3];
		touch_mode[DATA_MODE_7][SET_CUR_VALUE] =
			ts->gamemode_config[nvt_value - 1][4];
	}

#ifdef TOUCH_THP_SUPPORT
	if (nvt_mode == DATA_MODE_19 && ts && nvt_value >= 0) {
		NVT_LOG("DATA_MODE_19 value %d", nvt_value);
		if (nvt_value) {
			flush_workqueue(ts->event_wq);
			queue_work(ts->event_wq, &ts->resume_work);
		} else {
			nvt_ts_suspend(&ts->client->dev);
		}
		return;
	}

	if (nvt_mode == DATA_MODE_35 && ts && nvt_value >=0) {
		//enable fod: 5, disable fod: 6
		if (nvt_value != ts->fod_setting) {
			NVT_LOG("fod setting changed from %d to %d\n", ts->fod_setting, nvt_value);
			ts->fod_setting = nvt_value;
		}
		return;
	}

	if (nvt_mode == DATA_MODE_72 && ts && nvt_value >= 0) {
		if (ts->ts_selftest_process) {
			ts->ts_selftest_process_cmd = true;
			NVT_ERR("ts_selftest_process in true, delay!");
			return;
		}
		if (ts->enable_touch_raw && ts->ic_state >= NVT_IC_RESUME_OUT) {
			mutex_lock(&ts->lock);
			if (ts->ts_probe_start) {
				//disable_pen_input_device(ts->pen_input_dev_enable);
				if (ts->pen_support)
					update_pen_status(ts->pen_bluetooth_connect);
				ts->ts_probe_start = false;
			}
			switch (nvt_value) {
				case 0:
					nvt_xm_htc_set_op_mode(1);
					break;
				case 1:
					if (idle_scan_cycle != 0 && idle_scan_time != 0)
						nvt_xm_htc_set_idle_high_base_en(1);
					else
						nvt_xm_htc_set_op_mode(2);
					break;
				case 2:
					nvt_xm_htc_set_op_mode(1);
					break;
				default:
					NVT_LOG("DATA_MODE_72 not support value %d", nvt_value);
					break;
			}
			mutex_unlock(&ts->lock);
		}
		return;
	}

	if(nvt_mode == DATA_MODE_73 && ts && nvt_value>= 0){
		nvt_set_fod_downup(nvt_value);
		return;
	}

	if (nvt_mode == DATA_MODE_143 && ts && nvt_value >= 0) {
		if (ts->ts_selftest_process) {
			ts->ts_selftest_process_cmd = true;
			NVT_ERR("ts_selftest_process in true, delay!");
			return;
		}
		if (ts->enable_touch_raw && ts->ic_state >= NVT_IC_RESUME_OUT) {
			mutex_lock(&ts->lock);
			nvt_xm_htc_set_idle_baseline_update();
			mutex_unlock(&ts->lock);
		}
		return;
	}

	if (nvt_mode == DATA_MODE_74 && nvt_value >= 0) {
		if (ts->enable_touch_raw)
			nvt_enable_thp_selfcap_scan(nvt_value);
		return;
	}

	if (nvt_mode == DATA_MODE_75 && ts && nvt_value >= 0) {
		nvt_enable_thp_onoff(nvt_value);
		return;
	}

	if (nvt_mode == DATA_MODE_76 && ts && nvt_value >= 0) {
		NVT_LOG("hal init ready\n");
		schedule_delayed_work(&ts->thp_signal_work, 1 * HZ);
		return;
	}

	if (nvt_mode == DATA_MODE_57 && ts && nvt_value >= 0) {
		NVT_LOG("notify hal to boost\n");
		add_common_data_to_buf(0, SET_CUR_VALUE, DATA_MODE_202, 1, &touch_boost);
		return;
	}

	if (nvt_mode == DATA_MODE_184 && ts && nvt_value >= 0) {
		if (ts->gamemode_enable) {
			return;
		}
		if (ts->fod_attn_forever_low_status == 1) {
			return;
		}
		mutex_lock(&ts->lock);
		if (nvt_value == 1) {
			ts->thp_fod_attn_status = 1;
			nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_USER_HIGH);
		} else if(nvt_value == 0) {
			ts->thp_fod_attn_status = 0;
			nvt_xm_htc_set_fod_attn_status(FOD_ATTN_STATUS_USER_LOW);
		}
		mutex_unlock(&ts->lock);
		return;
	}

	if (nvt_mode == DATA_MODE_83 && ts && nvt_value >= 0) {
		//60Hz/120Hz/240Hz
		mutex_lock(&ts->lock);
		if (ts->mic_lock_active) {
			ts->saved_report_rate = nvt_value;
			NVT_LOG("mic locked, defer report_rate=%d, IC keeps 120Hz\n", nvt_value);
		} else {
			ts->report_rate_status = nvt_value;
			nvt_xm_htc_set_report_rate(ts->report_rate_status);
		}
		mutex_unlock(&ts->lock);
		return;
	}

	if (nvt_mode == DATA_MODE_47 && ts && nvt_value >= 0) {
		mutex_lock(&ts->lock);
		if (nvt_value == 1 && !ts->mic_lock_active) {
			ts->saved_report_rate = ts->report_rate_status;
			ts->mic_lock_active = true;
			ts->report_rate_status = 135;
			NVT_LOG("mic on, lock report_rate to 120Hz, saved=%d\n", ts->saved_report_rate);
			nvt_xm_htc_set_report_rate(135);
		} else if (nvt_value == 0 && ts->mic_lock_active) {
			ts->mic_lock_active = false;
			ts->report_rate_status = ts->saved_report_rate;
			NVT_LOG("mic off, restore report_rate to %d\n", ts->saved_report_rate);
			nvt_xm_htc_set_report_rate(ts->saved_report_rate);
		} else {
			NVT_LOG("mic status %d ignored, lock_active=%d\n", nvt_value, ts->mic_lock_active);
		}
		mutex_unlock(&ts->lock);
		return;
	}

	if (nvt_mode == DATA_MODE_148 && ts) {
		NVT_LOG("DATA_MODE_148 value %d\n", nvt_value);
		ts->fw_debug_frame_data_switch = !!nvt_value;
		if (!nvt_value) {
			int i;
			struct tp_frame_drive_nova *frame;
			for (i = 0; i < 10; i++) {
				frame = (struct tp_frame_drive_nova *)get_raw_data_base(0);
				if (frame)
					frame->dump_type = 0;
				notify_raw_data_update(0);
			}
		}
		return;
	}
#endif

	return;
}

static int nvt_pen_charge_state_notifier_callback(struct notifier_block *self, unsigned long event, void *data) {
	ts->pen_charge_connect = !!event;
	NVT_LOG("pen_charge_connect is %d", ts->pen_charge_connect);
	release_pen_event();
	schedule_work(&ts->pen_charge_state_change_work);
	return 0;
}

static void nvt_pen_charge_state_change_work(struct work_struct *work)
{
	if (ts->pen_support) {
		mutex_lock(&ts->lock);
		update_pen_status(false);
		mutex_unlock(&ts->lock);
	}
}

static void nvt_set_charge_state(int state)
{
	int32_t ret;

	if (!ts) {
		NVT_ERR("Driver data is not initialized");
		return;
	}

	if (ts->xm_htc_firmware_updating) {
		NVT_ERR("ts->xm_htc_firmware_updating=%d\n", ts->xm_htc_firmware_updating);
		return;
	}

	if (ts->nvt_tool_in_use) {
		NVT_ERR("NVT tool in use.\n");
		return;
	}

	mutex_lock(&ts->lock);
	if (bTouchIsAwake) {
		NVT_LOG("state = 0x%02X\n", state);
		ret = nvt_xm_htc_set_charger(state);
		if (ret < 0) {
			NVT_ERR("nvt_xm_htc_set_charger fail! ret=%d\n", ret);
		}
	}
	mutex_unlock(&ts->lock);
}

static void nvt_power_supply_work(struct work_struct *work)
{
	int is_usb_exist = 0;

	is_usb_exist = !!power_supply_is_system_supplied();
	nvt_set_charge_state(is_usb_exist);
}

static char nvt_touch_vendor_read(void)
{
	char value = '4';
	NVT_LOG("%s Get touch vendor: %c\n", __func__, value);
	return value;
}

static int nvt_lockdown_info_read(u8 *lockdown_info_buf)
{
	int ret = 0;
	int32_t retries = 0;
	const u8 lockdown_csot_p0 [] = {0x53, 0x42, 0x32, 0x01, 0x10, 0x75, 0x32, 0x00};
	const u8 lockdown_tm_p0 [] = {0x46, 0x36, 0x32, 0x01, 0x10, 0x75, 0x32, 0x00};
	if (!ts)
		return 0;

	if (ts->lkdown_readed) {
		NVT_LOG("lockdown info already read,cpy once\n");
		memcpy(lockdown_info_buf, ts->lockdown_info, sizeof(lockdown_info_buf));
		return 0;
	}

	while (retries < 3) {
		if (ts->panel) {
			ret = mi_dsi_panel_lockdown_info_read(ts->panel, ts->lockdown_info);
		}
		if (ret > 0)	break;
		retries++;
		msleep(50);
		NVT_LOG("read lockdown info from dsi_panel fail,retry = %d\n", retries);
	}
	NVT_LOG("read lockdown info from dsi_panel \n");
	if (ts->lockdown_info[3] == 0x2b) {
		NVT_LOG("p01 can't get lockdown info from dsi,try copy from arry");
		if(ts->lcd_id_value1) {
			memcpy(ts->lockdown_info, lockdown_csot_p0, sizeof(ts->lockdown_info));
		} else {
			memcpy(ts->lockdown_info, lockdown_tm_p0, sizeof(ts->lockdown_info));
		}
	}

	memcpy(lockdown_info_buf, ts->lockdown_info, sizeof(lockdown_info_buf));
	ts->lkdown_readed = true;

	NVT_LOG("read lockdown info end\n");
	return 0;
}

static u8 nvt_panel_vendor_read(void)
{
	char value = '0';
	int ret = 0;
	if (!ts)
		return value;
	if (ts->lkdown_readed) {
		value = ts->lockdown_info[0];
	} else {
		ret = nvt_lockdown_info_read(ts->lockdown_info);
		if (ret <= 0) {
			NVT_ERR("can't get lockdown info");
			return value;
		}
		value = ts->lockdown_info[0];
		ts->lkdown_readed = true;
	}
	NVT_LOG("%s Get panel vendor: %d\n", __func__, value);

	return value;
}


static u8 nvt_panel_color_read(void)
{
	char value = '2';
	return value;
}


static u8 nvt_panel_display_read(void)
{
	char value = '0';
	int ret = 0;
	if (!ts)
		return value;

	if (ts->lkdown_readed) {
		value = ts->lockdown_info[1];
	} else {
		ret = nvt_lockdown_info_read(ts->lockdown_info);
		if (ret <= 0) {
			NVT_ERR("can't get lockdown info");
			return value;
		}
		value = ts->lockdown_info[1];
		ts->lkdown_readed = true;
	}
	NVT_LOG("%s Get panel display: %d\n", __func__, value);
	return value;
}

static int nvt_ic_self_test(char *type, int *result)
{
	int32_t ret = 0;
	//todo nvt_ic_self_test
	// nvt_selftest_open
	if (!ts) {
		NVT_LOG("ts data is null");
		return -EIO;
	}
	NVT_LOG("type = %s", type);

	if (!strncmp("short", type, 5)) {
		ret = nvt_ic_self_test_short();
			if(ret){
				NVT_LOG("[DIS-TF-TOUCH] ts selfcheck short fail");
			}
	} else if (!strncmp("open", type, 4)) {
		ret = nvt_ic_self_test_open();
			if(ret){
				NVT_LOG("[DIS-TF-TOUCH] ts selfcheck open fail");
			}
	} else if (!strncmp("i2c", type, 3)) {
		ret = nvt_get_fw_info();
	} else {
		ret = 1;
	}

	if (ret == 0) {
		*result = 2;//NVT_RESULT_PASS;
	} else {
		*result = 1;//NVT_RESULT_FAIL;
	}

	return 0;
}

/*
 *  nvt_touch_doze_analysis 用于冻屏
 *
*/
static int nvt_touch_doze_analysis(int input)
{
	int ret = 0;
	int irq_status = -1;

	NVT_LOG("input:%d", input);
	if (!ts){
		NVT_LOG("ts is null!!\n");
		return -EINVAL;
	}
	switch(input) {
		case POWER_RESET:
			flush_workqueue(ts->event_wq);
			ts->doze_test = 1;
			nvt_ts_suspend(&ts->client->dev);
			queue_work(ts->event_wq, &ts->resume_work);
			flush_workqueue(ts->event_wq);
			ts->doze_test = 0;
			NVT_LOG("POWER_RESET success");
			break;
		case RELOAD_FW:
			mutex_lock(&ts->lock);
			ret = nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false);
			mutex_unlock(&ts->lock);
			if (ret) {
				NVT_ERR("nvt_update_firmware failed. ret = %d\n", ret);
			}
			NVT_LOG("RELOAD_FW success");
			break;
		case ENABLE_IRQ:
			nvt_irq_enable(true);
			NVT_LOG("ENABLE_IRQ success");
			break;
		case DISABLE_IRQ:
			nvt_irq_enable(false);
			NVT_LOG("DISABLE_IRQ success");
			break;
		case REGISTER_IRQ:
			if (ts->client->irq) {
				ret = request_threaded_irq(ts->client->irq, nvt_ts_work_func_irq_handler, nvt_ts_work_func,
						ts->int_trigger_type | IRQF_ONESHOT, "xiaomi_tp", ts);
				if (ret != 0) {
					NVT_ERR("request irq failed. ret=%d\n", ret);
				} else {
					nvt_irq_enable(true);
					NVT_LOG("REGISTER_IRQ %d succeed\n", ts->client->irq);
				}
			}
			break;
		case IRQ_PIN_LEVEL:
			irq_status = gpio_get_value(ts->irq_gpio) == 0 ? 0 : 1;
			NVT_LOG("IRQ_PIN_LEVEL %d succeed\n", irq_status);
			break;
		case ENTER_SUSPEND:
			nvt_ts_suspend(&ts->client->dev);
			NVT_LOG("POWER_RESET success");
			break;
		case ENTER_RESUME:
			flush_workqueue(ts->event_wq);
			queue_work(ts->event_wq, &ts->resume_work);
			NVT_LOG("POWER_RESET success");
			break;
		default:
			NVT_LOG("touch_doze_analysis dont supported,failed with(input:%d)\n", input);
	}
	return irq_status;
}

static bool nvt_get_tddi_status(void)
{
	return ts && ts->tddi_status;
}

static int nvt_ic_get_fw_version(char *fw_version_buf)
{
	int cnt = 0;
	if (nvt_get_fw_info()) {
		NVT_ERR("nvt_get_fw_info ERROR\n");
		return -EAGAIN;
	}
	cnt = snprintf(&fw_version_buf[cnt], 64 - cnt, "fw_ver:0x%02X  ", ts->fw_ver);
	cnt += snprintf(&fw_version_buf[cnt], 64 - cnt, "fw_type:0x%02X  ", ts->fw_type);
	cnt += snprintf(&fw_version_buf[cnt], 64 - cnt, "nvt_pid:0x%04X\n", ts->nvt_pid);
	NVT_LOG("end\n");

	return 0;
}

static int nvt_limit_version_read(char *limit_version)
{
	int ret = 0;

	ret = nvt_get_mp_limit_version_from_csv();

	if (ret) {
		NVT_ERR("nvt_get_limit_version ERROR\n");
	} else {
		snprintf(limit_version, 30, "%u", ts->limit_version);
		NVT_LOG("limit_version: %d\n",ts->limit_version);
	}
	return ret;
}

/*
static int nvt_fw_version_info_read(char *fw_version_buf)
{
	int cnt = 0;

	cnt = snprintf(&fw_version_buf[cnt], 64 - cnt, "fw_ver:0x%02X  ", 0x0E);
	cnt += snprintf(&fw_version_buf[cnt], 64 - cnt, "fw_type:0x%02X  ", 0x01);
	cnt += snprintf(&fw_version_buf[cnt], 64 - cnt, "nvt_pid:0x%04X\n", 0x5981);
	cnt = snprintf(&fw_version_buf[cnt], 64 - cnt, "fw_ver:0x%02X  ", ts->fw_ver);
	cnt += snprintf(&fw_version_buf[cnt], 64 - cnt, "fw_type:0x%02X  ", ts->fw_type);
	cnt += snprintf(&fw_version_buf[cnt], 64 - cnt, "nvt_pid:0x%04X\n", ts->nvt_pid);
	NVT_LOG("end\n");

	return 0;
}
*/
#endif /*#if CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE*/

#ifdef CONFIG_TOUCHSCREEN_NVT_DEBUG_FS

static void nvt_set_dbgfw_status(bool enable)
{
	ts->fw_debug = enable;
}

static void tpdbg_shutdown(struct nvt_ts_data *ts_core, bool enable)
{
	int ret = 0;
	mutex_lock(&ts->lock);
	if (enable) {
		ret = nvt_write_addr(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD, 0x1A) ;
		if (ret < 0) {
			NVT_ERR("disable tp sensor failed!");
		}
	} else {
		ret = nvt_write_addr(ts->mmap->EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD, 0x15) ;
		if (ret < 0) {
			NVT_ERR("enable tp sensor failed!");
		}
	}
	mutex_unlock(&ts->lock);
}

static void tpdbg_suspend(struct nvt_ts_data *ts_core, bool enable)
{
	if (enable)
		nvt_ts_suspend(&ts_core->client->dev);
	else
		nvt_ts_resume(&ts_core->client->dev);
}

static int tpdbg_open(struct inode *inode, struct file *file)
{
	file->private_data = inode->i_private;

	return 0;
}

static ssize_t tpdbg_read(struct file *file, char __user *buf, size_t size,
			  loff_t *ppos)
{
	const char *str = "cmd support as below:\n \
				echo \"irq-disable\" or \"irq-enable\" to ctrl irq\n \
				echo \"tp-sd-en\" or \"tp-sd-off\" to ctrl panel on or off sensor\n \
				echo \"tp-suspend-en\" or \"tp-suspend-off\" to ctrl panel in or off suspend status\n \
				echo \"fw-debug-on\" or \"fw-debug-off\" to on or off fw debug function\n";

	loff_t pos = *ppos;
	int len = strlen(str);

	if (pos < 0)
		return -EINVAL;
	if (pos >= len)
		return 0;

	if (copy_to_user(buf, str, len))
		return -EFAULT;

	*ppos = pos + len;

	return len;
}

static ssize_t tpdbg_write(struct file *file, const char __user *buf,
			   size_t size, loff_t *ppos)
{
	struct nvt_ts_data *ts_core = file->private_data;
	char *cmd = kzalloc(size + 1, GFP_KERNEL);
	int ret = size;

	if (!cmd)
		return -ENOMEM;

	if (copy_from_user(cmd, buf, size)) {
		ret = -EFAULT;
		goto out;
	}

#if NVT_TOUCH_ESD_PROTECT
	cancel_delayed_work_sync(&nvt_esd_check_work);
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */
#if NVT_TOUCH_ESD_PROTECT_SCAN_CNT
	cancel_delayed_work_sync(&nvt_esd_scan_cnt_check_work);
	nvt_esd_scan_cnt_initialized = false;
	nvt_esd_scan_cnt_same_cnt = 0;
#endif /* #if NVT_TOUCH_ESD_PROTECT_SCAN_CNT */

	cmd[size] = '\0';

	if (!strncmp(cmd, "irq-disable", 11))
		nvt_irq_enable(false);
	else if (!strncmp(cmd, "irq-enable", 10))
		nvt_irq_enable(true);
	else if (!strncmp(cmd, "tp-sd-en", 8))
		tpdbg_shutdown(ts_core, true);
	else if (!strncmp(cmd, "tp-sd-off", 9))
		tpdbg_shutdown(ts_core, false);
	else if (!strncmp(cmd, "tp-suspend-en", 13))
		tpdbg_suspend(ts_core, true);
	else if (!strncmp(cmd, "tp-suspend-off", 14))
		tpdbg_suspend(ts_core, false);
	else if (!strncmp(cmd, "fw-debug-on", 11))
		nvt_set_dbgfw_status(true);
	else if (!strncmp(cmd, "fw-debug-off", 12))
		nvt_set_dbgfw_status(false);
out:
	kfree(cmd);

	return ret;
}

static int tpdbg_release(struct inode *inode, struct file *file)
{
	file->private_data = NULL;

	return 0;
}

static ssize_t pen_hopping_write(struct file *file, const char __user *buf,
			   size_t count, loff_t *pos)
{
	int retval = -1;
	int8_t cmd[4] = {0};
	uint8_t pen_id = 0x01;
	uint8_t pen_hopping_frequency = 0x03;

	if (copy_from_user(cmd, buf, min(sizeof(cmd), count))) {
		retval = -EFAULT;
		goto out;
	}

	/*pen_id: 0x00, 0x01 0x02, 0x03*/
	if(cmd[0] >= '1' && cmd[0] <= '4') {
		pen_id = cmd[0] - '1';
	}

	/*pen_hopping_frequency: 0x00, 0x01 0x02, 0x03*/
	if(cmd[1] >= '1' && cmd[1] <= '4') {
		pen_hopping_frequency = cmd[1] - '1';
	}

	ts->need_send_hopping_ack = false;
	nvt_pen_hopping_frequency(pen_id, pen_hopping_frequency);
	NVT_LOG("MIPP send pen_id:%x, pen_hopping_frequency:%x", pen_id, pen_hopping_frequency);
	retval = count;

out:
	return retval;
}

static const struct file_operations tpdbg_ops = {
	.owner = THIS_MODULE,
	.open = tpdbg_open,
	.read = tpdbg_read,
	.write = tpdbg_write,
	.release = tpdbg_release,
};

static const struct file_operations pen_hopping_frequency_ops = {
	.owner = THIS_MODULE,
	.write = pen_hopping_write,
};

static void nvt_resume_work(struct work_struct *work)
{
	struct nvt_ts_data *ts_core = container_of(work, struct nvt_ts_data, resume_work);
	nvt_ts_resume(&ts_core->client->dev);
}

 static int nvt_pinctrl_init(struct nvt_ts_data *nvt_data)
 {
 	int retval = 0;
 	/* Get pinctrl if target uses pinctrl */
 	nvt_data->ts_pinctrl = devm_pinctrl_get(&nvt_data->client->dev);
 	NVT_LOG("%s Enter\n", __func__);
 	if (IS_ERR_OR_NULL(nvt_data->ts_pinctrl)) {
 		retval = PTR_ERR(nvt_data->ts_pinctrl);
 		NVT_ERR("Target does not use pinctrl %d\n", retval);
 		goto err_pinctrl_get;
 	}

 	nvt_data->pinctrl_state_active
 		= pinctrl_lookup_state(nvt_data->ts_pinctrl, PINCTRL_STATE_ACTIVE);

 	if (IS_ERR_OR_NULL(nvt_data->pinctrl_state_active)) {
 		retval = PTR_ERR(nvt_data->pinctrl_state_active);
 		NVT_ERR("Can not lookup %s pinstate %d\n",
 			PINCTRL_STATE_ACTIVE, retval);
 		goto err_pinctrl_lookup;
 	}

 	nvt_data->pinctrl_state_suspend
 		= pinctrl_lookup_state(nvt_data->ts_pinctrl, PINCTRL_STATE_SUSPEND);

 	if (IS_ERR_OR_NULL(nvt_data->pinctrl_state_suspend)) {
 		retval = PTR_ERR(nvt_data->pinctrl_state_suspend);
 		NVT_ERR("Can not lookup %s pinstate %d\n",
 			PINCTRL_STATE_SUSPEND, retval);
 		goto err_pinctrl_lookup;
 	}

 	return 0;
 err_pinctrl_lookup:
 	devm_pinctrl_put(nvt_data->ts_pinctrl);
 err_pinctrl_get:
 	nvt_data->ts_pinctrl = NULL;
 	return retval;
 }

#endif


#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY) || IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
static int nvt_ts_check_dt(struct device_node *np)
{
	int i;
	int count;
	struct device_node *node;
	struct drm_panel *panel;
	NVT_LOG("%s Enter\n", __func__);

	count = of_count_phandle_with_args(np, "panel", NULL);
	if (count <= 0)
		return 0;

	for (i = 0; i < count; i++) {
		node = of_parse_phandle(np, "panel", i);
		panel = of_drm_find_panel(node);
		of_node_put(node);
		if (!IS_ERR(panel)) {
			active_panel = panel;
			return 0;
		}
	}

	return PTR_ERR(panel);
}
#endif

#ifdef TOUCH_FOD_SUPPORT
static void nvt_xiaomi_touch_fod_test(int value)
{
	NVT_LOG("fod test value = %d\n", value);
	if (value) {
		//update_fod_press_status(1);
		input_mt_slot(ts->input_dev, 0);
		input_mt_report_slot_state(ts->input_dev, MT_TOOL_FINGER, 1);
		input_report_key(ts->input_dev, BTN_TOUCH, 1);
		input_report_key(ts->input_dev, BTN_TOOL_FINGER, 1);
		input_report_abs(ts->input_dev, ABS_MT_TRACKING_ID, 0);
		input_report_abs(ts->input_dev, ABS_MT_WIDTH_MAJOR, 1);
		input_report_abs(ts->input_dev, ABS_MT_WIDTH_MINOR, 1);
		input_report_abs(ts->input_dev, ABS_MT_POSITION_X, 640 * SUPER_RESOLUTION_FACOTR);
		input_report_abs(ts->input_dev, ABS_MT_POSITION_Y, 2518 * SUPER_RESOLUTION_FACOTR);
		input_sync(ts->input_dev);
	} else {
		input_mt_slot(ts->input_dev, 0);
		input_report_abs(ts->input_dev, ABS_MT_WIDTH_MAJOR, 0);
		input_report_abs(ts->input_dev, ABS_MT_WIDTH_MINOR, 0);
		input_mt_report_slot_state(ts->input_dev, MT_TOOL_FINGER, 0);
		input_report_abs(ts->input_dev, ABS_MT_TRACKING_ID, -1);
		input_sync(ts->input_dev);
		//update_fod_press_status(0);
	}
}
#endif

static void mi_display_gesture_callback(void) {
	NVT_LOG("enter mi display gesture callback\n");
}

static void nvt_display_suspend_ready(void){
	NVT_LOG("enter display_suspend_ready\n");
	ts->display_suspend_ready = true;
}

#if defined(TOUCH_THERMAL_TEMPERATURE) && !defined(CONFIG_FACTORY_BUILD)
static int nvt_set_thermal_temp(int temp) {
	int retval = 0;
	if (!bTouchIsAwake) {
		NVT_LOG("ic is not awake!\n");
		return -1;
	}
	mutex_lock(&ts->lock);
	retval = nvt_xm_htc_set_temperature(temp);
	NVT_LOG("current temperature is %d\n", temp);
	mutex_unlock(&ts->lock);
	return retval;
}
#endif

/*******************************************************
Description:
	Novatek touchscreen driver probe function.

return:
	Executive outcomes. 0---succeed. negative---failed
*******************************************************/
static int32_t nvt_ts_probe(struct spi_device *client)
{
	int32_t ret = 0;
#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY) || IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
	struct device_node *dp = NULL;
#endif
#if IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
	void *cookie = NULL;
#endif
/*#if WAKEUP_GESTURE
	int32_t retry = 0;
#endif*/

#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY) || IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
	dp = client->dev.of_node;

	ret = nvt_ts_check_dt(dp);
	if (ret == -EPROBE_DEFER) {
		return ret;
	}

	if (ret) {
		ret = -ENODEV;
		return ret;
	}
#endif
	/*set priority to 99*/
	struct sched_param par = { .sched_priority = MAX_RT_PRIO -1 };

	NVT_LOG("start\n");

	/*set spi controller rt thread priority to 99*/
	if(client->controller) {
		ret = sched_setscheduler_nocheck(client->controller->kworker->task, SCHED_FIFO, &par);
		if(ret < 0) {
			NVT_ERR("Failed to improve SPI thread prio\n");
		} else {
			NVT_LOG("spi controller thread PID is %d, set prio to 99", client->controller->kworker->task->pid);
		}
	}

	ts = (struct nvt_ts_data *)kzalloc(sizeof(struct nvt_ts_data), GFP_KERNEL);
	if (ts == NULL) {
		NVT_ERR("failed to allocated memory for nvt ts data\n");
		return -ENOMEM;
	}

	ts->probe_success = false;

	ts->xbuf = (uint8_t *)kzalloc(NVT_XBUF_LEN, GFP_KERNEL);
	if (ts->xbuf == NULL) {
		NVT_ERR("kzalloc for xbuf failed!\n");
		ret = -ENOMEM;
		goto err_malloc_xbuf;
	}

	ts->rbuf = (uint8_t *)kzalloc(NVT_READ_LEN, GFP_KERNEL);
	if(ts->rbuf == NULL) {
		NVT_ERR("kzalloc for rbuf failed!\n");
		ret = -ENOMEM;
		goto err_malloc_rbuf;
	}

#if TOUCH_THP_SUPPORT
	ts->data_buf = (uint8_t *)kzalloc(DATA_BUF_LEN, GFP_KERNEL);
	if(ts->data_buf == NULL) {
		NVT_ERR("kzalloc for data_buf failed!\n");
		ret = -ENOMEM;
		goto err_malloc_data_buf;
	}

	ts->eventbuf_debug = (uint8_t *)kzalloc(EVENTBUF_DEBUG_LEN , GFP_KERNEL);
	if(ts->eventbuf_debug == NULL) {
		NVT_ERR("kzalloc for eventbuf_debug failed!\n");
		ret = -ENOMEM;
		goto err_malloc_eventbuf_debug;
	}

	ts->frame_len = XM_HTC_DEFAULT_FRAME_LEN;
#endif /* #if TOUCH_THP_SUPPORT */

	/* MIPP Start */
#if !TOUCH_THP_SUPPORT
	ts->pen_pdata = NULL;
#endif
	/* MIPP End */
	ts->client = client;
	spi_set_drvdata(client, ts);

	//---prepare for spi parameter---
	if (ts->client->controller->flags & SPI_CONTROLLER_HALF_DUPLEX) {
		NVT_ERR("Full duplex not supported by this SPI controller\n");
		ret = -EIO;
        goto err_ckeck_full_duplex;
	}
	ts->client->bits_per_word = 8;
	ts->client->mode = SPI_MODE_0;

#ifdef SPI_CS_DELAY
	// cs setup time 300ns, cs hold time 300ns
	ts->client->cs_setup.value = 300;
	ts->client->cs_setup.unit = SPI_DELAY_UNIT_NSECS;
	ts->client->cs_hold.value = 300;
	ts->client->cs_hold.unit = SPI_DELAY_UNIT_NSECS;
	NVT_LOG("set cs_setup %d (uint %d) and cs_hold %d (uint %d)\n",
			ts->client->cs_setup.value, ts->client->cs_setup.unit,
			ts->client->cs_hold.value, ts->client->cs_hold.unit);
#endif

	ret = spi_setup(ts->client);
	if (ret < 0) {
		NVT_ERR("Failed to perform SPI setup\n");
		goto err_spi_setup;
	}

#ifdef CONFIG_MTK_SPI
	/* old usage of MTK spi API */
	memcpy(&ts->spi_ctrl, &spi_ctrdata, sizeof(struct mt_chip_conf));
	ts->client->controller_data = (void *)&ts->spi_ctrl;
#endif

#ifdef CONFIG_SPI_MT65XX
	/* new usage of MTK spi API */
	memcpy(&ts->spi_ctrl, &spi_ctrdata, sizeof(struct mtk_chip_config));
	ts->client->controller_data = (void *)&ts->spi_ctrl;
#endif

	NVT_LOG("mode=%d, max_speed_hz=%d\n", ts->client->mode, ts->client->max_speed_hz);

	//---parse dts---
	ret = nvt_parse_dt(&client->dev);
	if (ret) {
		NVT_ERR("[DIS-TF-TOUCH] parse dt error\n");
		goto err_spi_setup;
	}
	/* SPI Pinctrl setup */
	 ret = nvt_pinctrl_init(ts);
	 if (!ret && ts->ts_pinctrl) {
	 	ret = pinctrl_select_state(ts->ts_pinctrl, ts->pinctrl_state_active);
	 	if (ret < 0) {
	 		NVT_ERR("Failed to select %s pinstate %d\n",
	 			PINCTRL_STATE_ACTIVE, ret);
	 	}
	 } else {
	 	NVT_ERR("Failed to init pinctrl\n");
	 }
	/* SPI Pinctrl setup end */

	//---request and config GPIOs---
	ret = nvt_gpio_config(ts);
	if (ret) {
		NVT_ERR("[DIS-TF-TOUCH] gpio config error!\n");
		goto err_gpio_config_failed;
	}

	mutex_init(&ts->lock);
	mutex_init(&ts->xbuf_lock);

	// need 10ms delay after POR(power on reset)
	msleep(10);

	//---check chip version trim---
	ret = nvt_ts_check_chip_ver_trim_loop();
	if (ret) {
		NVT_ERR("[DIS-TF-TOUCH] chip is not identified\n");
		ret = -EINVAL;
		goto err_chipvertrim_failed;
	}

	ts->max_touch_num = TOUCH_MAX_FINGER_NUM;

	ts->int_trigger_type = INT_TRIGGER_TYPE;

	//thp start 6.8
	ts->ts_probe_start = true;
	//thp end 6.8
  
	struct input_dev *input_dev = NULL;

#if 1
	input_dev = register_xiaomi_input_dev(TOUCH_ID, TOUCH_MAX_WIDTH * SUPER_RESOLUTION_FACOTR - 1, TOUCH_MAX_HEIGHT * SUPER_RESOLUTION_FACOTR - 1, NVT_PRI);
	if (!input_dev) {
		NVT_ERR("Failed to allocate memory for input device\n");
		ret = -ENOMEM;
		goto err_chipvertrim_failed;
	}
	ts->input_dev = input_dev;
	input_set_drvdata(input_dev, ts);
#else
	//---allocate input device---
	ts->input_dev = input_allocate_device();
	if (ts->input_dev == NULL) {
		NVT_ERR("allocate input device failed\n");
		ret = -ENOMEM;
		goto err_input_dev_alloc_failed;
	}

	//---set input device info.---
	ts->input_dev->evbit[0] = BIT_MASK(EV_SYN) | BIT_MASK(EV_KEY) | BIT_MASK(EV_ABS);
	ts->input_dev->keybit[BIT_WORD(BTN_TOUCH)] = BIT_MASK(BTN_TOUCH);
	ts->input_dev->keybit[BIT_WORD(BTN_TOOL_FINGER)] |= BIT_MASK(BTN_TOOL_FINGER);
	ts->input_dev->keybit[BIT_WORD(BTN_INFO)] |= BIT_MASK(BTN_INFO);
	ts->input_dev->propbit[0] = BIT(INPUT_PROP_DIRECT);

#if MT_PROTOCOL_B
	input_mt_init_slots(ts->input_dev, ts->max_touch_num, 0);
#endif

	input_set_abs_params(ts->input_dev, ABS_MT_PRESSURE, 0, TOUCH_FORCE_NUM, 0, 0);    //pressure = TOUCH_FORCE_NUM

#if TOUCH_MAX_FINGER_NUM > 1

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	input_set_abs_params(ts->input_dev, ABS_MT_TOUCH_MAJOR, 0, TOUCH_MAJOR_MAX_VALUE, 0, 0);
#else
	input_set_abs_params(ts->input_dev, ABS_MT_TOUCH_MAJOR, 0, 255, 0, 0);    //area = 255
#endif // CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE

	input_set_abs_params(ts->input_dev, ABS_MT_POSITION_X, 0, TOUCH_MAX_WIDTH * SUPER_RESOLUTION_FACOTR - 1, 0, 0);
	input_set_abs_params(ts->input_dev, ABS_MT_POSITION_Y, 0, TOUCH_MAX_HEIGHT * SUPER_RESOLUTION_FACOTR - 1, 0, 0);
#if MT_PROTOCOL_B
	// no need to set ABS_MT_TRACKING_ID, input_mt_init_slots() already set it
#else
	input_set_abs_params(ts->input_dev, ABS_MT_TRACKING_ID, 0, ts->max_touch_num, 0, 0);
#endif //MT_PROTOCOL_B
#endif //TOUCH_MAX_FINGER_NUM > 1

#if WAKEUP_GESTURE
	for (retry = 0; retry < (sizeof(gesture_key_array) / sizeof(gesture_key_array[0])); retry++) {
		input_set_capability(ts->input_dev, EV_KEY, gesture_key_array[retry]);
	}
#endif

	sprintf(ts->phys, "input/ts");
	ts->input_dev->name = NVT_TS_NAME;
	ts->input_dev->phys = ts->phys;
	ts->input_dev->id.bustype = BUS_SPI;

	//---register input device---
	ret = input_register_device(ts->input_dev);
	if (ret) {
		NVT_ERR("register input device (%s) failed. ret=%d\n", ts->input_dev->name, ret);
		goto err_input_register_device_failed;
	}
#endif

	/* MIPP Start */
#if !TOUCH_THP_SUPPORT
	ret = nvt_pen_device_register(ts);
	if(ret < 0) {
		NVT_ERR("register pen device failed. ret=%d\n", ret);
		goto err_pen_register_device_failed;
	}
#endif
	/* MIPP End */

	if (ts->pen_support) {
		//---allocate pen input device---
		ts->pen_input_dev = input_allocate_device();
		if (ts->pen_input_dev == NULL) {
			NVT_ERR("allocate pen input device failed\n");
			ret = -ENOMEM;
			goto err_pen_input_dev_alloc_failed;
		}

		//---set pen input device info.---
		ts->pen_input_dev->evbit[0] = BIT_MASK(EV_SYN) | BIT_MASK(EV_KEY) | BIT_MASK(EV_ABS);
		ts->pen_input_dev->keybit[BIT_WORD(BTN_TOUCH)] = BIT_MASK(BTN_TOUCH);
		ts->pen_input_dev->keybit[BIT_WORD(BTN_TOOL_PEN)] |= BIT_MASK(BTN_TOOL_PEN);
		//ts->pen_input_dev->keybit[BIT_WORD(BTN_TOOL_RUBBER)] |= BIT_MASK(BTN_TOOL_RUBBER);
		//ts->pen_input_dev->keybit[BIT_WORD(BTN_STYLUS)] |= BIT_MASK(BTN_STYLUS);
		//ts->pen_input_dev->keybit[BIT_WORD(BTN_STYLUS2)] |= BIT_MASK(BTN_STYLUS2);
		ts->pen_input_dev->propbit[0] = BIT(INPUT_PROP_DIRECT);

		input_set_abs_params(ts->pen_input_dev, ABS_X, 0, PEN_MAX_WIDTH * SUPER_RESOLUTION_FACOTR - 1, 0, 0);
		input_set_abs_params(ts->pen_input_dev, ABS_Y, 0, PEN_MAX_HEIGHT * SUPER_RESOLUTION_FACOTR - 1, 0, 0);
		input_set_abs_params(ts->pen_input_dev, ABS_PRESSURE, 0, PEN_PRESSURE_MAX, 0, 0);
		input_set_abs_params(ts->pen_input_dev, ABS_DISTANCE, 0, PEN_DISTANCE_MAX, 0, 0);
		input_set_abs_params(ts->pen_input_dev, ABS_TILT_X, PEN_TILT_MIN, PEN_TILT_MAX, 0, 0);
		input_set_abs_params(ts->pen_input_dev, ABS_TILT_Y, PEN_TILT_MIN, PEN_TILT_MAX, 0, 0);

#if WAKEUP_GESTURE
		input_set_capability(ts->pen_input_dev, EV_KEY, KEY_WAKEUP);
#endif

		sprintf(ts->pen_phys, "input/pen");
		ts->pen_input_dev->name = NVT_PEN_NAME;
		ts->pen_input_dev->phys = ts->pen_phys;
		ts->pen_input_dev->id.bustype = BUS_SPI;
		//---improve evdev buffer size to 1024---
		ts->pen_input_dev->hint_events_per_packet = 128;

		//---register pen input device---
		ret = input_register_device(ts->pen_input_dev);
		if (ret) {
			NVT_ERR("register pen input device (%s) failed. ret=%d\n", ts->pen_input_dev->name, ret);
			goto err_pen_input_register_device_failed;
		}
	} /* if (ts->pen_support) */

	//---set int-pin & request irq---
	client->irq = gpio_to_irq(ts->irq_gpio);
	if (client->irq) {
		NVT_LOG("int_trigger_type=%d\n", ts->int_trigger_type);
		ts->irq_enabled = true;
		ret = request_threaded_irq(client->irq, nvt_ts_work_func_irq_handler, nvt_ts_work_func,
				ts->int_trigger_type | IRQF_ONESHOT, "xiaomi_tp", ts);
		if (ret != 0) {
			NVT_ERR("request irq failed. ret=%d\n", ret);
			goto err_int_request_failed;
		} else {
			nvt_irq_enable(false);
			NVT_LOG("request irq %d succeed\n", client->irq);
		}
	}

#if WAKEUP_GESTURE
	device_init_wakeup(&ts->client->dev, 1);
#endif

	ts->nvt_tool_in_use = false;
	ts->thp_fod_attn_status = 0;
	ts->limit_version = 0;
	ts->display_esd_recovery = false;

#if BOOT_UPDATE_FIRMWARE
	nvt_fwu_wq = alloc_workqueue("nvt_fwu_wq", WQ_UNBOUND | WQ_MEM_RECLAIM, 1);
	if (!nvt_fwu_wq) {
		NVT_ERR("nvt_fwu_wq create workqueue failed\n");
		ret = -ENOMEM;
		goto err_create_nvt_fwu_wq_failed;
	}
	INIT_DELAYED_WORK(&ts->nvt_fwu_work, Boot_Update_Firmware);
	// please make sure boot update start after display reset(RESX) sequence
	queue_delayed_work(nvt_fwu_wq, &ts->nvt_fwu_work, msecs_to_jiffies(1000));
#endif

	NVT_LOG("NVT_TOUCH_ESD_PROTECT is %d\n", NVT_TOUCH_ESD_PROTECT);
#if NVT_TOUCH_ESD_PROTECT
	INIT_DELAYED_WORK(&nvt_esd_check_work, nvt_esd_check_func);
	nvt_esd_check_wq = alloc_workqueue("nvt_esd_check_wq", WQ_MEM_RECLAIM, 1);
	if (!nvt_esd_check_wq) {
		NVT_ERR("nvt_esd_check_wq create workqueue failed\n");
		ret = -ENOMEM;
		goto err_create_nvt_esd_check_wq_failed;
	}
	queue_delayed_work(nvt_esd_check_wq, &nvt_esd_check_work,
			msecs_to_jiffies(NVT_TOUCH_ESD_CHECK_PERIOD));
#endif /* #if NVT_TOUCH_ESD_PROTECT */
#if NVT_TOUCH_ESD_PROTECT_SCAN_CNT
	NVT_LOG("NVT_TOUCH_ESD_PROTECT_SCAN_CNT is %d\n", NVT_TOUCH_ESD_PROTECT_SCAN_CNT);
	INIT_DELAYED_WORK(&nvt_esd_scan_cnt_check_work, nvt_esd_scan_cnt_check_func);
	nvt_esd_scan_cnt_initialized = false;
	nvt_esd_scan_cnt_same_cnt = 0;
	nvt_esd_scan_cnt_check_wq = alloc_workqueue("nvt_esd_scan_cnt_check_wq", WQ_MEM_RECLAIM, 1);
	if (!nvt_esd_scan_cnt_check_wq) {
		NVT_ERR("nvt_esd_scan_cnt_check_wq create workqueue failed\n");
		ret = -ENOMEM;
		goto err_create_nvt_esd_scan_cnt_check_wq_failed;
	}
	queue_delayed_work(nvt_esd_scan_cnt_check_wq, &nvt_esd_scan_cnt_check_work,
			msecs_to_jiffies(NVT_TOUCH_ESD_SCAN_CNT_CHECK_PERIOD));
#endif /* #if NVT_TOUCH_ESD_PROTECT_SCAN_CNT */

	//---set device node---
#if NVT_TOUCH_PROC
	ret = nvt_flash_proc_init();
	if (ret != 0) {
		NVT_ERR("nvt flash proc init failed. ret=%d\n", ret);
		goto err_flash_proc_init_failed;
	}
#endif

#if NVT_TOUCH_EXT_PROC
	ret = nvt_extra_proc_init();
	if (ret != 0) {
		NVT_ERR("nvt extra proc init failed. ret=%d\n", ret);
		goto err_extra_proc_init_failed;
	}
#endif

#if NVT_TOUCH_MP
	ret = nvt_mp_proc_init();
	if (ret != 0) {
		NVT_ERR("nvt mp proc init failed. ret=%d\n", ret);
		goto err_mp_proc_init_failed;
	}
#endif

#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY)
	ts->drm_panel_notif.notifier_call = nvt_drm_panel_notifier_callback;
	if (active_panel) {
		ret = drm_panel_notifier_register(active_panel, &ts->drm_panel_notif);
		if (ret < 0) {
			NVT_ERR("register drm_panel_notifier failed. ret=%d\n", ret);
			goto err_register_suspend_resume_failed;
		}
	}
#elif IS_ENABLED(NVT_MSM_DRM_NOTIFY)
	ts->drm_notif.notifier_call = nvt_drm_notifier_callback;
	ret = msm_drm_register_client(&ts->drm_notif);
	if(ret) {
		NVT_ERR("register drm_notifier failed. ret=%d\n", ret);
		goto err_register_suspend_resume_failed;
	}
#elif IS_ENABLED(NVT_FB_NOTIFY)
	ts->fb_notif.notifier_call = nvt_fb_notifier_callback;
	ret = fb_register_client(&ts->fb_notif);
	if(ret) {
		NVT_ERR("register fb_notifier failed. ret=%d\n", ret);
		goto err_register_suspend_resume_failed;
	}
#elif IS_ENABLED(NVT_EARLYSUSPEND_NOTIFY)
	ts->early_suspend.level = EARLY_SUSPEND_LEVEL_BLANK_SCREEN + 1;
	ts->early_suspend.suspend = nvt_ts_early_suspend;
	ts->early_suspend.resume = nvt_ts_late_resume;
	ret = register_early_suspend(&ts->early_suspend);
	if(ret) {
		NVT_ERR("register early suspend failed. ret=%d\n", ret);
		goto err_register_suspend_resume_failed;
	}
#elif IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
	if (active_panel) {
		cookie = panel_event_notifier_register(PANEL_EVENT_NOTIFICATION_PRIMARY,
				PANEL_EVENT_NOTIFIER_CLIENT_PRIMARY_TOUCH, active_panel,
				&nvt_panel_notifier_callback, ts);
	}

	if (!cookie) {
		NVT_ERR("register qcom panel_event_notifier failed\n");
		goto err_register_suspend_resume_failed;
	}

	notifier_cookie = cookie;
#elif IS_ENABLED(NVT_MTK_DRM_NOTIFY)
	ts->disp_notifier.notifier_call = nvt_mtk_drm_notifier_callback;
	ret = mtk_disp_notifier_register(NVT_SPI_NAME, &ts->disp_notifier);
	if (ret) {
		NVT_ERR("register mtk_disp_notifier failed\n");
		goto err_register_suspend_resume_failed;
	}
#endif

#ifdef CONFIG_TOUCHSCREEN_NVT_DEBUG_FS
	ts->fw_debug = false;
#endif

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	/* lockdown info read */
	ts->lkdown_readed = false;
	ts->xm_htc_polled = false;
	ts->ts_selftest_process = false;
	ts->ts_selftest_process_cmd = false;

	/* event_wq setup */
	ts->event_wq = alloc_workqueue("nvt-event-queue",
		WQ_UNBOUND | WQ_HIGHPRI | WQ_CPU_INTENSIVE, 1);
	if (!ts->event_wq) {
		NVT_ERR("Can not create work thread for suspend/resume!!");
		ret = -ENOMEM;
		goto err_alloc_work_thread_failed;
	}
	/* event_wq setup end */

	/* power supply */
	ts->is_usb_exist = -1;
	INIT_WORK(&ts->power_supply_work, nvt_power_supply_work);
	/* power supply end*/
	//thp start 6.8
	#if TOUCH_THP_SUPPORT
	ts->xm_htc_firmware_updating = true;
	ts->xm_htc_report_coordinate = false;
	ts->enable_touch_raw = true;
	ts->fw_debug_frame_data_switch = false;
	#endif
	//thp end 6.8

	/* gesture mode setup */
	ts->gesture_command = 0;
	ts->nonui_status = 0;
	ts->ic_state = NVT_IC_INIT;
	ts->dev_pm_suspend = false;
	init_completion(&ts->dev_pm_resume_completion);
	ts->gesture_command_delayed = -1;
	ts->fod_setting = 0;
	/* gesture mode setup end */
	ts->fod_attn_forever_low_status = 0;
	/* pen_connect_strategy setup */
	ts->pen_bluetooth_connect = 0;
	ts->pen_count = 0;
	ts->pen_shield_flag = 0;
	ts->gamemode_enable = 0;
	mutex_init(&ts->pen_switch_lock);
	INIT_WORK(&ts->pen_charge_state_change_work, nvt_pen_charge_state_change_work);	//use system_wq (schedule_work)
	ts->pen_charge_connect = false;
	ts->pen_charge_state_notifier.notifier_call = nvt_pen_charge_state_notifier_callback;
	/*ret = pen_charge_state_notifier_register_client(&ts->pen_charge_state_notifier);*/
	if(ret) {
		NVT_ERR("register pen_connect_status change notifier failed. ret=%d\n", ret);
		//goto err_register_pen_charge_state_failed;
	}
	/* pen_connect_strategy end */

	/* resume use work queue setup */
	INIT_WORK(&ts->resume_work, nvt_resume_work);
	/* resume use work queue setup end */

	//nvt hardware_param
	memset(hardware_param.config_file_name, 0, 64);
	memcpy(hardware_param.config_file_name, BOOT_UPDATE_CONFIG_NAME_TM, strlen(BOOT_UPDATE_CONFIG_NAME_TM));
	memset(hardware_param.driver_version, 0, 64);
	memcpy(hardware_param.driver_version, NVT38xxx_DRIVER_VERSION, strlen(NVT38xxx_DRIVER_VERSION));
	nvt_lockdown_info_read(hardware_param.lockdown_info);
	//nvt_fw_version_info_read(hardware_param.fw_version);
	hardware_param.x_resolution = TOUCH_MAX_WIDTH;
	hardware_param.y_resolution = TOUCH_MAX_HEIGHT;
	hardware_param.super_resolution_factor = SUPER_RESOLUTION_FACOTR;
	hardware_param.rx_num = TOUCH_RX_NUM;
	hardware_param.tx_num = TOUCH_TX_NUM;
	hardware_param.frame_data_page_size = 3;
	hardware_param.frame_data_buf_size = 10;
	hardware_param.raw_data_page_size = 8;
	hardware_param.raw_data_buf_size = 5;

	//nvt  hardware_operation
	memset(&hardware_operation, 0, sizeof(hardware_operation_t));
	hardware_operation.ic_resume_suspend = nvt_ts_resume_suspend;
	hardware_operation.ic_self_test = nvt_ic_self_test;
	hardware_operation.ic_data_collect = NULL;
	hardware_operation.ic_get_lockdown_info = nvt_lockdown_info_read;
	hardware_operation.ic_set_charge_state = nvt_set_charge_state;
	hardware_operation.ic_get_fw_version = nvt_ic_get_fw_version;
	hardware_operation.get_limit_csv_version = nvt_limit_version_read;
	hardware_operation.ic_switch_mode = nvt_ic_switch_mode;
	hardware_operation.set_mode_value = nvt_set_cur_value;
	hardware_operation.set_mode_long_value = NULL;
	hardware_operation.palm_sensor_write = NULL;
	hardware_operation.cmd_update_func = nvt_cmd_mode_update;
	hardware_operation.panel_vendor_read = nvt_panel_vendor_read;
	hardware_operation.panel_color_read = nvt_panel_color_read;
	hardware_operation.panel_display_read = nvt_panel_display_read;
	hardware_operation.touch_vendor_read = nvt_touch_vendor_read;
	hardware_operation.get_touch_ic_buffer = NULL;
	hardware_operation.touch_doze_analysis = nvt_touch_doze_analysis;
	hardware_operation.display_suspend_ready = nvt_display_suspend_ready;
	hardware_operation.get_tddi_status = nvt_get_tddi_status;
	#if TOUCH_THP_SUPPORT
	hardware_operation.enable_touch_raw = nvt_enable_touch_raw;
	hardware_operation.htc_ic_setModeValue = nvt_htc_ic_setModeValue;
	hardware_operation.htc_ic_getModeValue = nvt_htc_ic_getModeValue;
	#endif /*TOUCH_THP_SUPPORT*/
	#ifdef TOUCH_FOD_SUPPORT
	hardware_operation.xiaomi_touch_fod_test = nvt_xiaomi_touch_fod_test;
	hardware_operation.xiaomi_touch_fod_attn_test = nvt_xiaomi_touch_fod_attn_test;
	hardware_operation.xiaomi_touch_fod_low_attn = nvt_xiaomi_touch_fod_low_attn;
	#endif /*TOUCH_FOD_SUPPORT*/

#if defined(TOUCH_THERMAL_TEMPERATURE) && !defined(CONFIG_FACTORY_BUILD)
	hardware_operation.set_thermal_temp = nvt_set_thermal_temp;
#else
	hardware_operation.set_thermal_temp = NULL;
#endif
	nvt_init_touchmode_data();
	register_touch_panel(&client->dev, TOUCH_ID, &hardware_param, &hardware_operation);

#if defined(TOUCH_PLATFORM_XRING)
	xiaomi_register_panel_notifier(&client->dev, TOUCH_ID,
		XRING_PANEL_EVENT_TAG_PRIMARY, XRING_PANEL_EVENT_CLIENT_PRIMARY_TOUCH);
	NVT_LOG("xiaomi_register_panel_notifier success\n");
#else
	xiaomi_register_panel_notifier(&client->dev, TOUCH_ID,
		PANEL_EVENT_NOTIFICATION_PRIMARY, PANEL_EVENT_NOTIFIER_CLIENT_PRIMARY_TOUCH);
#endif
#endif /* #if CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

#ifdef CONFIG_TOUCHSCREEN_NVT_DEBUG_FS
	ts->debugfs = debugfs_create_dir("tp_debug", NULL);
	if (ts->debugfs) {
		debugfs_create_file("switch_state", 0660, ts->debugfs, ts, &tpdbg_ops);
		debugfs_create_file("pen_hopping_frequency", 0660, ts->debugfs, ts, &pen_hopping_frequency_ops);
	}
#endif
	if (ts->panel)
		mi_display_gesture_callback_register(ts->panel, mi_display_gesture_callback);
	bTouchIsAwake = 1;

	nvt_irq_enable(true);
	ret = nvt_lockdown_info_read(ts->lockdown_info);
	if (ret < 0) {
		NVT_ERR("can't get lockdown info");
	} else {
		NVT_LOG("Lockdown:0x%02x,0x%02x,0x%02x,0x%02x,0x%02x,0x%02x,0x%02x,0x%02x\n",
		ts->lockdown_info[0], ts->lockdown_info[1], ts->lockdown_info[2], ts->lockdown_info[3],
		ts->lockdown_info[4], ts->lockdown_info[5], ts->lockdown_info[6], ts->lockdown_info[7]);
		NVT_LOG("READ LOCKDOWN!!!");
	}
	// send edge filter params
	add_common_data_to_buf(0, SET_LONG_VALUE, DATA_MODE_15, 96, (int *)edge_filter_params);
#ifdef TOUCH_THP_SUPPORT
	INIT_DELAYED_WORK(&ts->thp_signal_work, nvt_thp_signal_work);
#endif
	ts->probe_success = true;
	NVT_LOG("end\n");

	return 0;

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
/*err_register_pen_charge_state_failed:
	if (pen_charge_state_notifier_unregister_client(&ts->pen_charge_state_notifier)) {
		NVT_ERR("Error occurred while unregistering pen status switch state notifier.\n");
	}*/
err_alloc_work_thread_failed:
	if(ts->event_wq){
		cancel_work_sync(&ts->power_supply_work);
		destroy_workqueue(ts->event_wq);
		ts->event_wq = NULL;
	}
	mutex_destroy(&ts->pen_switch_lock);
#endif /* #if CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY)
	if (active_panel) {
		if (drm_panel_notifier_unregister(active_panel, &ts->drm_panel_notif))
			NVT_ERR("Error occurred while unregistering drm_panel_notifier.\n");
	}
#elif IS_ENABLED(NVT_MSM_DRM_NOTIFY)
	if (msm_drm_unregister_client(&ts->drm_notif))
		NVT_ERR("Error occurred while unregistering drm_notifier.\n");
#elif IS_ENABLED(NVT_FB_NOTIFY)
	if (fb_unregister_client(&ts->fb_notif))
		NVT_ERR("Error occurred while unregistering fb_notifier.\n");
#elif IS_ENABLED(NVT_EARLYSUSPEND_NOTIFY)
	unregister_early_suspend(&ts->early_suspend);
#elif IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
	if (active_panel && notifier_cookie)
		panel_event_notifier_unregister(notifier_cookie);
#elif IS_ENABLED(NVT_MTK_DRM_NOTIFY)
	mtk_disp_notifier_unregister(&ts->disp_notifier);
#endif
//err_register_suspend_resume_failed:
#if NVT_TOUCH_MP
	nvt_mp_proc_deinit();
err_mp_proc_init_failed:
#endif
#if NVT_TOUCH_EXT_PROC
	nvt_extra_proc_deinit();
err_extra_proc_init_failed:
#endif
#if NVT_TOUCH_PROC
	nvt_flash_proc_deinit();
err_flash_proc_init_failed:
#endif
#if NVT_TOUCH_ESD_PROTECT
	if (nvt_esd_check_wq) {
		cancel_delayed_work_sync(&nvt_esd_check_work);
		destroy_workqueue(nvt_esd_check_wq);
		nvt_esd_check_wq = NULL;
	}
err_create_nvt_esd_check_wq_failed:
#endif
#if NVT_TOUCH_ESD_PROTECT_SCAN_CNT
err_create_nvt_esd_scan_cnt_check_wq_failed:
	if (nvt_esd_scan_cnt_check_wq) {
		cancel_delayed_work_sync(&nvt_esd_scan_cnt_check_work);
		destroy_workqueue(nvt_esd_scan_cnt_check_wq);
		nvt_esd_scan_cnt_check_wq = NULL;
	}
#if NVT_TOUCH_ESD_PROTECT
	if (nvt_esd_check_wq) {
		cancel_delayed_work_sync(&nvt_esd_check_work);
		destroy_workqueue(nvt_esd_check_wq);
		nvt_esd_check_wq = NULL;
	}
#endif /* #if NVT_TOUCH_ESD_PROTECT */
#endif
#if BOOT_UPDATE_FIRMWARE
	if (nvt_fwu_wq) {
		cancel_delayed_work_sync(&ts->nvt_fwu_work);
		destroy_workqueue(nvt_fwu_wq);
		nvt_fwu_wq = NULL;
	}
err_create_nvt_fwu_wq_failed:
#endif
#if WAKEUP_GESTURE
	device_init_wakeup(&ts->client->dev, 0);
#endif
	free_irq(client->irq, ts);
err_int_request_failed:
	if (ts->pen_support) {
		input_unregister_device(ts->pen_input_dev);
		ts->pen_input_dev = NULL;
	}
err_pen_input_register_device_failed:
	if (ts->pen_support) {
		if (ts->pen_input_dev) {
			input_free_device(ts->pen_input_dev);
			ts->pen_input_dev = NULL;
		}
	}
err_pen_input_dev_alloc_failed:
#if !TOUCH_THP_SUPPORT
err_pen_register_device_failed:
#endif
#if 1
	unregister_xiaomi_input_dev(TOUCH_ID);
#else
	input_unregister_device(ts->input_dev);
#endif
	ts->input_dev = NULL;
/*err_input_register_device_failed:
	if (ts->input_dev) {
		input_free_device(ts->input_dev);
		ts->input_dev = NULL;
	}
err_input_dev_alloc_failed:*/
err_chipvertrim_failed:
	mutex_destroy(&ts->xbuf_lock);
	mutex_destroy(&ts->lock);
	nvt_gpio_deconfig(ts);
err_gpio_config_failed:
err_spi_setup:
err_ckeck_full_duplex:
	spi_set_drvdata(client, NULL);
//thp start 6.8
#if TOUCH_THP_SUPPORT
	if (ts->eventbuf_debug) {
		kfree(ts->eventbuf_debug);
		ts->eventbuf_debug = NULL;
	}
err_malloc_eventbuf_debug:
	if (ts->data_buf) {
		kfree(ts->data_buf);
		ts->data_buf = NULL;
	}
err_malloc_data_buf:
#endif /* #if TOUCH_THP_SUPPORT */
//thp end 6.8
	if (ts->rbuf) {
		kfree(ts->rbuf);
		ts->rbuf = NULL;
	}
err_malloc_rbuf:
	if (ts->xbuf) {
		kfree(ts->xbuf);
		ts->xbuf = NULL;
	}
err_malloc_xbuf:
	if (ts) {
		kfree(ts);
		ts = NULL;
	}
	return ret;
}

/*******************************************************
Description:
	Novatek touchscreen driver release function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
#ifdef BUS_DRIVER_REMOVE_VOID_RETURN
static void nvt_ts_remove(struct spi_device *client)
#else
static int32_t nvt_ts_remove(struct spi_device *client)
#endif
{
	ts->probe_success = false;
	NVT_LOG("Removing driver...\n");

#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY)
	if (active_panel) {
		if (drm_panel_notifier_unregister(active_panel, &ts->drm_panel_notif))
			NVT_ERR("Error occurred while unregistering drm_panel_notifier.\n");
	}
#elif IS_ENABLED(NVT_MSM_DRM_NOTIFY)
	if (msm_drm_unregister_client(&ts->drm_notif))
		NVT_ERR("Error occurred while unregistering drm_notifier.\n");
#elif IS_ENABLED(NVT_FB_NOTIFY)
	if (fb_unregister_client(&ts->fb_notif))
		NVT_ERR("Error occurred while unregistering fb_notifier.\n");
#elif IS_ENABLED(NVT_EARLYSUSPEND_NOTIFY)
	unregister_early_suspend(&ts->early_suspend);
#elif IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
	if (active_panel && notifier_cookie)
		panel_event_notifier_unregister(notifier_cookie);
#elif IS_ENABLED(NVT_MTK_DRM_NOTIFY)
	mtk_disp_notifier_unregister(&ts->disp_notifier);
#endif

#if NVT_TOUCH_MP
	nvt_mp_proc_deinit();
#endif
#if NVT_TOUCH_EXT_PROC
	nvt_extra_proc_deinit();
#endif
#if NVT_TOUCH_PROC
	nvt_flash_proc_deinit();
#endif

#if NVT_TOUCH_ESD_PROTECT
	if (nvt_esd_check_wq) {
		cancel_delayed_work_sync(&nvt_esd_check_work);
		nvt_esd_check_enable(false);
		destroy_workqueue(nvt_esd_check_wq);
		nvt_esd_check_wq = NULL;
	}
#endif
#if NVT_TOUCH_ESD_PROTECT_SCAN_CNT
	if (nvt_esd_scan_cnt_check_wq) {
		cancel_delayed_work_sync(&nvt_esd_scan_cnt_check_work);
		destroy_workqueue(nvt_esd_scan_cnt_check_wq);
		nvt_esd_scan_cnt_check_wq = NULL;
	}
#endif

#if BOOT_UPDATE_FIRMWARE
	if (nvt_fwu_wq) {
		cancel_delayed_work_sync(&ts->nvt_fwu_work);
		destroy_workqueue(nvt_fwu_wq);
		nvt_fwu_wq = NULL;
	}
#endif

#if WAKEUP_GESTURE
	device_init_wakeup(&ts->client->dev, 0);
#endif

	nvt_irq_enable(false);
	free_irq(client->irq, ts);

	mutex_destroy(&ts->xbuf_lock);
	mutex_destroy(&ts->lock);

	nvt_gpio_deconfig(ts);

	if (ts->pen_support) {
		if (ts->pen_input_dev) {
			input_unregister_device(ts->pen_input_dev);
			ts->pen_input_dev = NULL;
		}
	}

	if (ts->input_dev) {
#if 1
		unregister_xiaomi_input_dev(TOUCH_ID);
#else
		input_unregister_device(ts->input_dev);
#endif
		ts->input_dev = NULL;
	}

	spi_set_drvdata(client, NULL);

	/* MIPP Start */
#if !TOUCH_THP_SUPPORT
	if(ts->pen_pdata) {
		nvt_pen_device_release(ts);
		ts->pen_pdata = NULL;
	}
#endif
	/* MIPP End */

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	/*if (pen_charge_state_notifier_unregister_client(&ts->pen_charge_state_notifier)) {
		NVT_ERR("Error occurred while unregistering pen status switch state notifier.\n");
	}*/

	// if (ts->set_touchfeature_wq)
	// 	destroy_workqueue(ts->set_touchfeature_wq);
	if(ts->event_wq){
		cancel_work_sync(&ts->power_supply_work);
		destroy_workqueue(ts->event_wq);
		ts->event_wq = NULL;
	}

#endif /* #ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

//thp start 6.8
#if TOUCH_THP_SUPPORT
	if (ts->eventbuf_debug) {
		kfree(ts->eventbuf_debug);
		ts->eventbuf_debug = NULL;
	}

	if (ts->data_buf) {
		kfree(ts->data_buf);
		ts->data_buf = NULL;
	}
#endif /* #if TOUCH_THP_SUPPORT */
//thp end 6.8
	if (ts->rbuf) {
		kfree(ts->rbuf);
		ts->rbuf = NULL;
	}

	if (ts->xbuf) {
		kfree(ts->xbuf);
		ts->xbuf = NULL;
	}

	if (ts) {
		kfree(ts);
		ts = NULL;
	}

#ifdef BUS_DRIVER_REMOVE_VOID_RETURN
	return;
#else
	return 0;
#endif
}

static void nvt_ts_shutdown(struct spi_device *client)
{
	NVT_LOG("Shutdown driver...\n");

	nvt_irq_enable(false);

#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY)
	if (active_panel) {
		if (drm_panel_notifier_unregister(active_panel, &ts->drm_panel_notif))
			NVT_ERR("Error occurred while unregistering drm_panel_notifier.\n");
	}
#elif IS_ENABLED(NVT_MSM_DRM_NOTIFY)
	if (msm_drm_unregister_client(&ts->drm_notif))
		NVT_ERR("Error occurred while unregistering drm_notifier.\n");
#elif IS_ENABLED(NVT_FB_NOTIFY)
	if (fb_unregister_client(&ts->fb_notif))
		NVT_ERR("Error occurred while unregistering fb_notifier.\n");
#elif IS_ENABLED(NVT_EARLYSUSPEND_NOTIFY)
	unregister_early_suspend(&ts->early_suspend);
#elif IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
	if (active_panel && notifier_cookie)
		panel_event_notifier_unregister(notifier_cookie);
#elif IS_ENABLED(NVT_MTK_DRM_NOTIFY)
	mtk_disp_notifier_unregister(&ts->disp_notifier);
#endif

#if NVT_TOUCH_MP
	nvt_mp_proc_deinit();
#endif
#if NVT_TOUCH_EXT_PROC
	nvt_extra_proc_deinit();
#endif
#if NVT_TOUCH_PROC
	nvt_flash_proc_deinit();
#endif

#if NVT_TOUCH_ESD_PROTECT
	if (nvt_esd_check_wq) {
		cancel_delayed_work_sync(&nvt_esd_check_work);
		nvt_esd_check_enable(false);
		destroy_workqueue(nvt_esd_check_wq);
		nvt_esd_check_wq = NULL;
	}
#endif /* #if NVT_TOUCH_ESD_PROTECT */
#if NVT_TOUCH_ESD_PROTECT_SCAN_CNT
	if (nvt_esd_scan_cnt_check_wq) {
		cancel_delayed_work_sync(&nvt_esd_scan_cnt_check_work);
		destroy_workqueue(nvt_esd_scan_cnt_check_wq);
		nvt_esd_scan_cnt_check_wq = NULL;
	}
#endif /* #if NVT_TOUCH_ESD_PROTECT_SCAN_CNT */

#if BOOT_UPDATE_FIRMWARE
	if (nvt_fwu_wq) {
		cancel_delayed_work_sync(&ts->nvt_fwu_work);
		destroy_workqueue(nvt_fwu_wq);
		nvt_fwu_wq = NULL;
	}
#endif

#if WAKEUP_GESTURE
	device_init_wakeup(&ts->client->dev, 0);
#endif
}

static int32_t nvt_ts_resume_suspend(bool is_resume, u8 gesture_type)
{
	int result = 0;

	result = is_resume ? nvt_ts_resume(&ts->client->dev) : nvt_ts_suspend(&ts->client->dev);
	return result;
}

/*******************************************************
Description:
	Novatek touchscreen driver suspend function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
static int32_t nvt_ts_suspend(struct device *dev)
{
	ts->nvt_tool_in_use = false;



	if (!bTouchIsAwake) {
		NVT_LOG("Touch is already suspend\n");
		return 0;
	}

	//enter nonui mode when the phone in the nonui scene (pocket/invert)
	if (ts->gesture_command && driver_get_touch_mode(TOUCH_ID, DATA_MODE_17) != 0) {
		ts->nonui_status = driver_get_touch_mode(TOUCH_ID, DATA_MODE_17);
		NVT_LOG("enter nonui status %d\n", ts->nonui_status);
		mutex_lock(&ts->lock);
		nvt_xm_htc_set_nonui_tp_on_off(ts->nonui_status);
		mutex_unlock(&ts->lock);
	}

	NVT_LOG("start, gesture_command:0x%02x\n", ts->gesture_command);
	pm_stay_awake(dev);
	ts->ic_state = NVT_IC_SUSPEND_IN;

	//notify dp to enable gesture
	if ((ts->gesture_command & 0x04) == 0 && ts->fod_setting == 5) {
		ts->gesture_command |= 0x04;
		if (driver_get_touch_mode(TOUCH_ID, DATA_MODE_16))
			ts->gesture_command |= 0x02;
		NVT_LOG("enable fod, gesture_command switch to:0x%02x\n", ts->gesture_command);
		if (ts->panel)
			dsi_panel_gesture_enable(ts->panel, !!ts->gesture_command);
	}

	/* gesture mode setup */
	if (!ts->gesture_command)
		nvt_irq_enable(false);
	/* gesture mode setup end */

#if NVT_TOUCH_ESD_PROTECT
	NVT_LOG("cancel delayed work sync\n");
	cancel_delayed_work_sync(&nvt_esd_check_work);
	nvt_esd_check_enable(false);
#endif /* #if NVT_TOUCH_ESD_PROTECT */
#if NVT_TOUCH_ESD_PROTECT_SCAN_CNT
	NVT_LOG("cancel scan cnt delayed work sync\n");
	cancel_delayed_work_sync(&nvt_esd_scan_cnt_check_work);
	nvt_esd_scan_cnt_initialized = false;
	nvt_esd_scan_cnt_same_cnt = 0;
#endif /* #if NVT_TOUCH_ESD_PROTECT_SCAN_CNT */

	mutex_lock(&ts->lock);

	/* gesture mode setup */
	if (ts->gesture_command) {
		nvt_enable_gesture_mode(true);
	} else {
		nvt_set_resx_couple();
		nvt_enable_gesture_mode(false);
	}
	/* gesture mode setup end */

	msleep(50);

	mutex_unlock(&ts->lock);

	ts->gamemode_enable = 0;  /*suspend, gamemode to false, resume wait thp update*/
	if(ts->fod_finger) {
		ts->fod_finger = false;
		//update_fod_press_status(0);
		NVT_LOG("fod up for suspend. \n");
	}
	if (likely(ts->ic_state == NVT_IC_SUSPEND_IN)) {
		ts->ic_state = NVT_IC_SUSPEND_OUT;
	} else {
		NVT_ERR("IC state may error,caused by suspend/resume flow, please CHECK!!");
	}

	bTouchIsAwake = 0;

	pm_relax(dev);

	NVT_LOG("end\n");

	return 0;
}

/*******************************************************
Description:
	Novatek touchscreen driver resume function.

return:
	Executive outcomes. 0---succeed.
*******************************************************/
static int32_t nvt_ts_resume(struct device *dev)
{
	int ret = 0;
	bool pm_wake_status = 0;
	int32_t i = 0;
	const int32_t retry = 3;
	int16_t get_gesture_switch;
	int32_t download_fw_retry = 0;

	ts->nvt_tool_in_use = false;

	if (bTouchIsAwake) {
		NVT_LOG("Touch is already resume\n");
		return 0;
	}

	NVT_LOG("start, gesture_command:0x%02x, fod_finger: %d, display_esd_recovery: %d\n", ts->gesture_command, ts->fod_finger, ts->display_esd_recovery);
	if (ts->dev_pm_suspend) {
		pm_stay_awake(dev);
		pm_wake_status = true;
	}
	ts->ic_state = NVT_IC_RESUME_IN;

	mutex_lock(&ts->lock);

	/* SPI Pinctrl setup */
	if (!ts->gesture_command) {
		if (ts->ts_pinctrl) {
			ret = pinctrl_select_state(ts->ts_pinctrl, ts->pinctrl_state_active);
			if (ret < 0) {
				NVT_ERR("Failed to select %s pinstate %d\n",
					PINCTRL_STATE_ACTIVE, ret);
			}
		} else {
			NVT_ERR("Failed to init pinctrl\n");
		}
	}
	/* SPI Pinctrl setup end */

	// please make sure display reset(RESX) sequence and mipi dsi cmds sent before this
#if NVT_TOUCH_SUPPORT_HW_RST
	gpio_set_value(ts->tp_reset_gpio, 1);
#endif
	if (ts->gesture_command && (!ts->display_esd_recovery)) {
		NVT_LOG("skip download firmware\n");
		if (nvt_check_fw_reset_state(RESET_STATE_REK)) {
			// if nvt_check_fw_reset_state failed, download firmware
			if (download_fw_retry < 1) {
				download_fw_retry++;
				goto retry_download_fw;
			}
		} else {
			nvt_get_fw_info();
			if (!ts->fod_finger) {
				nvt_xm_htc_set_sw_reset(1);
			}
		}
	} else {
retry_download_fw:
		if (nvt_update_firmware(BOOT_UPDATE_FIRMWARE_NAME, false)) {
			NVT_ERR("download firmware failed, ignore check fw state\n");
		} else {
			nvt_check_fw_reset_state(RESET_STATE_REK);
#ifdef TOUCH_FOD_SUPPORT
			nvt_fod_attn_status_recovery();
#endif
		}
	}
	ts->display_esd_recovery = false;

	NVT_LOG("exit gesture mode\n");
	for (i = 0; i < retry; i++) {
		nvt_xm_htc_set_gesture_switch(0);
		ret = nvt_xm_htc_get_gesture_switch(&get_gesture_switch);
		if ((ret == 0) && (0 == get_gesture_switch))
			break;
	}
	if (unlikely(i >= retry)) {
		NVT_ERR("set gesture switch 0 fail! get_gesture_switch=0x%04X\n", get_gesture_switch);
		nvt_read_fw_history_all();
		if (download_fw_retry < 1) {
			download_fw_retry++;
			goto retry_download_fw;
		}
	} else {
		NVT_LOG("set gesture switch 0 success, tried %d times\n", i);
	}

	/* gesture mode setup */
	if (!ts->gesture_command) {
		nvt_irq_enable(true);
	}
	/* gesture mode setup end */

#if NVT_TOUCH_ESD_PROTECT
	nvt_esd_check_enable(false);
	queue_delayed_work(nvt_esd_check_wq, &nvt_esd_check_work,
			msecs_to_jiffies(NVT_TOUCH_ESD_CHECK_PERIOD));
#endif /* #if NVT_TOUCH_ESD_PROTECT */
#if NVT_TOUCH_ESD_PROTECT_SCAN_CNT
	nvt_esd_scan_cnt_initialized = false;
	nvt_esd_scan_cnt_same_cnt = 0;
	queue_delayed_work(nvt_esd_scan_cnt_check_wq, &nvt_esd_scan_cnt_check_work,
			msecs_to_jiffies(NVT_TOUCH_ESD_SCAN_CNT_CHECK_PERIOD));
#endif /* #if NVT_TOUCH_ESD_PROTECT_SCAN_CNT */

	bTouchIsAwake = 1;

	mutex_unlock(&ts->lock);

	if (likely(ts->ic_state == NVT_IC_RESUME_IN)) {
		ts->ic_state = NVT_IC_RESUME_OUT;
	} else {
		NVT_ERR("IC state may error,caused by suspend/resume flow, please CHECK!!");
	}

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	/* resume should update_pen_status again */
	if (ts->pen_support) {
		mutex_lock(&ts->lock);
		update_pen_status(true);
		mutex_unlock(&ts->lock);
	}

	if (ts->gesture_command_delayed >= 0) {
		nvt_set_gesture_mode(ts->gesture_command_delayed);
		ts->gesture_command_delayed = -1;
	}
#endif /* #ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

	if (pm_wake_status)
		pm_relax(dev);
	ts->display_suspend_ready = false;
	NVT_LOG("end\n");

	return 0;
}

#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY)
static int nvt_drm_panel_notifier_callback(struct notifier_block *self, unsigned long event, void *data)
{
	struct drm_panel_notifier *evdata = data;
	int *blank;
	struct nvt_ts_data *ts =
		container_of(self, struct nvt_ts_data, drm_panel_notif);

	if (!evdata)
		return 0;

	if (!(event == DRM_PANEL_EARLY_EVENT_BLANK ||
		event == DRM_PANEL_EVENT_BLANK)) {
		//NVT_LOG("event(%lu) not need to process\n", event);
		return 0;
	}

	if (evdata->data && ts) {
		blank = evdata->data;
		if (event == DRM_PANEL_EARLY_EVENT_BLANK) {
			if (*blank == DRM_PANEL_BLANK_POWERDOWN) {
				NVT_LOG("event=%lu, *blank=%d\n", event, *blank);
				nvt_ts_suspend(&ts->client->dev);
			}
		} else if (event == DRM_PANEL_EVENT_BLANK) {
			if (*blank == DRM_PANEL_BLANK_UNBLANK) {
				NVT_LOG("event=%lu, *blank=%d\n", event, *blank);
				nvt_ts_resume(&ts->client->dev);
			}
		}
	}

	return 0;
}
#elif IS_ENABLED(NVT_MSM_DRM_NOTIFY)
static int nvt_drm_notifier_callback(struct notifier_block *self, unsigned long event, void *data)
{
	struct msm_drm_notifier *evdata = data;
	int *blank;
	struct nvt_ts_data *ts =
		container_of(self, struct nvt_ts_data, drm_notif);

	if (!evdata || (evdata->id != 0))
		return 0;

	if (evdata->data && ts) {
		blank = evdata->data;
		if (event == MSM_DRM_EARLY_EVENT_BLANK) {
			if (*blank == MSM_DRM_BLANK_POWERDOWN) {
				NVT_LOG("event=%lu, *blank=%d\n", event, *blank);
				nvt_ts_suspend(&ts->client->dev);
			}
		} else if (event == MSM_DRM_EVENT_BLANK) {
			if (*blank == MSM_DRM_BLANK_UNBLANK) {
				NVT_LOG("event=%lu, *blank=%d\n", event, *blank);
				nvt_ts_resume(&ts->client->dev);
			}
		}
	}

	return 0;
}
#elif IS_ENABLED(NVT_FB_NOTIFY)
static int nvt_fb_notifier_callback(struct notifier_block *self, unsigned long event, void *data)
{
	struct fb_event *evdata = data;
	int *blank;
	struct nvt_ts_data *ts =
		container_of(self, struct nvt_ts_data, fb_notif);

	if (evdata && evdata->data && event == FB_EARLY_EVENT_BLANK) {
		blank = evdata->data;
		if (*blank == FB_BLANK_POWERDOWN) {
			NVT_LOG("event=%lu, *blank=%d\n", event, *blank);
			nvt_ts_suspend(&ts->client->dev);
		}
	} else if (evdata && evdata->data && event == FB_EVENT_BLANK) {
		blank = evdata->data;
		if (*blank == FB_BLANK_UNBLANK) {
			NVT_LOG("event=%lu, *blank=%d\n", event, *blank);
			nvt_ts_resume(&ts->client->dev);
		}
	}

	return 0;
}
#elif IS_ENABLED(NVT_EARLYSUSPEND_NOTIFY)
/*******************************************************
Description:
	Novatek touchscreen driver early suspend function.

return:
	n.a.
*******************************************************/
static void nvt_ts_early_suspend(struct early_suspend *h)
{
	nvt_ts_suspend(ts->client, PMSG_SUSPEND);
}

/*******************************************************
Description:
	Novatek touchscreen driver late resume function.

return:
	n.a.
*******************************************************/
static void nvt_ts_late_resume(struct early_suspend *h)
{
	nvt_ts_resume(ts->client);
}
#elif IS_ENABLED(NVT_QCOM_PANEL_EVENT_NOTIFY)
static void nvt_panel_notifier_callback(enum panel_event_notifier_tag tag,
		struct panel_event_notification *notification, void *client_data)
{
	struct nvt_ts_data *ts = client_data;

	if (!notification) {
		NVT_ERR("Invalid notification\n");
		return;
	}

	NVT_LOG("Notification type:%d, early_trigger:%d",
			notification->notif_type,
			notification->notif_data.early_trigger);

	switch (notification->notif_type) {
		case DRM_PANEL_EVENT_UNBLANK:
			if (notification->notif_data.early_trigger)
				NVT_LOG("resume notification pre commit\n");
			else
				nvt_ts_resume(&ts->client->dev);
			break;

		case DRM_PANEL_EVENT_BLANK:
			if (notification->notif_data.early_trigger)
				nvt_ts_suspend(&ts->client->dev);
			else
				NVT_LOG("suspend notification post commit\n");
			break;

		case DRM_PANEL_EVENT_BLANK_LP:
			NVT_LOG("received lp event\n");
			break;

		case DRM_PANEL_EVENT_FPS_CHANGE:
			NVT_LOG("Received fps change old fps:%d new fps:%d\n",
					notification->notif_data.old_fps,
					notification->notif_data.new_fps);
			break;
		default:
			NVT_LOG("notification serviced :%d\n",
					notification->notif_type);
			break;
	}
}
#elif IS_ENABLED(NVT_MTK_DRM_NOTIFY)
static int nvt_mtk_drm_notifier_callback(struct notifier_block *nb,
		unsigned long event, void *data)
{
	int *blank = (int *)data;

	if (!blank) {
		NVT_ERR("Invalid blank\n");
		return -1;
	}

	if (event == MTK_DISP_EARLY_EVENT_BLANK) {
		if (*blank == MTK_DISP_BLANK_POWERDOWN) {
			NVT_LOG("event=%lu, *blank=%d\n", event, *blank);
			nvt_ts_suspend(&ts->client->dev);
		}
	} else if (event == MTK_DISP_EVENT_BLANK) {
		if (*blank == MTK_DISP_BLANK_UNBLANK) {
			NVT_LOG("event=%lu, *blank=%d\n", event, *blank);
			nvt_ts_resume(&ts->client->dev);
		}
	}

	return 0;
}
#endif

static const struct spi_device_id nvt_ts_id[] = {
	{ NVT_SPI_NAME, 0 },
	{ }
};

#ifdef CONFIG_OF
static struct of_device_id nvt_match_table[] = {
	{ .compatible = "novatek,NVT-ts-spi-lhasa",},
	{ },
};
#endif

#ifdef CONFIG_PM
static int nvt_ts_pm_suspend(struct device *dev)
{
	NVT_LOG("++\n");

	if (device_may_wakeup(dev) && ts->gesture_command) {
		NVT_LOG("enable touch irq wake\n");
		enable_irq_wake(ts->client->irq);
	}
	ts->dev_pm_suspend = true;
	reinit_completion(&ts->dev_pm_resume_completion);

	NVT_LOG("--\n");

	return 0;
}

static int nvt_ts_pm_resume(struct device *dev)
{
	NVT_LOG("++\n");

	if (device_may_wakeup(dev) && ts->gesture_command) {
		NVT_LOG("disable touch irq wake\n");
		disable_irq_wake(ts->client->irq);
	}
	ts->dev_pm_suspend = false;
	complete(&ts->dev_pm_resume_completion);

	NVT_LOG("--\n");

	return 0;
}

static const struct dev_pm_ops nvt_ts_dev_pm_ops = {
	.suspend = nvt_ts_pm_suspend,
	.resume  = nvt_ts_pm_resume,
};
#endif /* #ifdef CONFIG_PM */

static struct spi_driver nvt_spi_driver = {
	.probe		= nvt_ts_probe,
	.remove		= nvt_ts_remove,
	.shutdown	= nvt_ts_shutdown,
	.id_table	= nvt_ts_id,
	.driver = {
		.name	= NVT_SPI_NAME,
		.owner	= THIS_MODULE,
#ifdef CONFIG_OF
		.of_match_table = nvt_match_table,
#endif
#ifdef CONFIG_PM
		.pm = &nvt_ts_dev_pm_ops,
#endif
	},
};

/*******************************************************
Description:
	Driver Install function.

return:
	Executive Outcomes. 0---succeed. not 0---failed.
********************************************************/
static int32_t __init nvt_driver_init(void)
{
	int32_t ret = 0;

	NVT_LOG("start\n");

	//---add spi driver---
	ret = spi_register_driver(&nvt_spi_driver);
	if (ret) {
		NVT_ERR("failed to add spi driver");
		goto err_driver;
	}

	NVT_LOG("finished\n");

err_driver:
	return ret;
}

/*******************************************************
Description:
	Driver uninstall function.

return:
	n.a.
********************************************************/
static void __exit nvt_driver_exit(void)
{
	spi_unregister_driver(&nvt_spi_driver);
}

#if IS_ENABLED(NVT_DRM_PANEL_NOTIFY)
late_initcall(nvt_driver_init);
#else
module_init(nvt_driver_init);
#endif
module_exit(nvt_driver_exit);

MODULE_DESCRIPTION("Novatek Touchscreen Driver");
MODULE_LICENSE("GPL");
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 4, 0)
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver);
#else
MODULE_IMPORT_NS("VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver");
#endif
#endif
