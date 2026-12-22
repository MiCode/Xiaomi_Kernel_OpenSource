// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2024 MediaTek Inc.
 */


/*******************************************************************************
* Dependency
*******************************************************************************/
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/types.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/cdev.h>
#include <linux/errno.h>
#include <linux/io.h>
#ifdef CFG_XRING_SENSORHUB
#include <soc/xring/sensorhub/shub_conn_ipc_if.h>
#endif
#include <linux/uaccess.h>
#include <linux/printk.h>
#include <linux/version.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <linux/pps_kernel.h>
#include <linux/mutex.h>
#ifdef pr_fmt
#undef pr_fmt
#endif
#define pr_fmt(fmt) "["KBUILD_MODNAME"]" fmt

/******************************************************************************
 * Definition
******************************************************************************/
/* device name and major number */
#define GPS_SYNC_EINTCNT_DEVNAME            "gps_sync_eintcnt"
/*******************************************************************************
* structure & enumeration
*******************************************************************************/
/*---------------------------------------------------------------------------*/
struct gps_sync_eintcnt_dev {
	struct class *cls;
	struct device *dev;
	dev_t devno;
	struct cdev chdev;
};
static struct semaphore ring_buf_mtx;
//static const char *g_name_for_log[MODULE_NUM_MAX] = {"GNSS", "BT", "WIFI", "MODEM","CONNSYS","GNSS_TSYNC"};
u64 hw_latch_boottime = 0;
/******************************************************************************
 * local variables
******************************************************************************/
/* static int flag; */
struct gps_sync_eintcnt_dev *gps_sync_eintcnt_devobj;

#define TIMER_LATCH_CTRL    (0x0C20)
#define TIMER_LATCH0_L      (0x0C24)
#define TIMER_LATCH0_H      (0x0C28)
#define EINT_ADDR           (0x12080000)
#define EINT_SIZE           (0x1000)

//static void __iomem *eint_r_addr;
static struct mutex eint_lock;

/*****************************************************************************/
static int gps_sync_eintcnt_open(struct inode *inode, struct file *file)
{
	pr_info("gps_sync_eintcnt_open\n");

	/*mutex_lock(&eint_lock);
	eint_r_addr = ioremap(EINT_ADDR, EINT_SIZE);
	if (!eint_r_addr) {
		pr_info("gps_sync_eintcnt_open failed to map register memory\n");
		mutex_unlock(&eint_lock);
		return -ENOMEM;
	}

	//config eint_r to latch timestamp for eint 137
	writel(0x1A, eint_r_addr + TIMER_LATCH_CTRL);
	mutex_unlock(&eint_lock);*/
	return 0;
}
/*****************************************************************************/
static ssize_t gps_sync_eintcnt_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	int retval = 0;
	/*u64 hw_latch_counter;
	u64 hw_latch_boottime;
	u64 systime_counter_now = arch_timer_read_counter();
	u32 freq_hz = arch_timer_get_cntfrq();
	s64 boottime_now = ktime_get_boottime_ns();

	if (count != sizeof(u64))
		return -EINVAL;

	mutex_lock(&eint_lock);
	if (!eint_r_addr) {
		pr_info("gps_sync_eintcnt_read: register memory is not mapped\n");
		mutex_unlock(&eint_lock);
		return -EFAULT;
	}

	hw_latch_counter = readl(eint_r_addr + TIMER_LATCH0_H);
	hw_latch_counter <<= 32;
	hw_latch_counter |= readl(eint_r_addr + TIMER_LATCH0_L);
	mutex_unlock(&eint_lock);*/

	if (count != sizeof(u64))
		return -EINVAL;

	if (hw_latch_boottime == 0) {
		pr_info("gps_sync_hw_latch_boottime val is zero\n");
		return -ERANGE;
	}

	//hw_latch_boottime = boottime_now - ((systime_counter_now - hw_latch_counter) * 1000000000 / freq_hz);

	pr_info("gps_sync_eintcnt_read  boottime: %llu\n",hw_latch_boottime);

	if (copy_to_user(buf, (void *)&hw_latch_boottime, sizeof(hw_latch_boottime))) {
		pr_info("gps_sync_eintcnt_read failed,because copy_to_user error\n");
		retval = -EFAULT;
	} else {
		retval = count;
	}

	return retval;
}
#ifdef CFG_XRING_SENSORHUB
static void _gnss_sync_cb_for_shub(struct shub_conn_to_ap_msg *shub_request_msg)
{
	/*unsigned int msg_id = 1;
	//unsigned int *buf;
	unsigned int size;
	struct conn_debug_cmd debug_cmd;*/
	if (shub_request_msg->module != MODULE_GNSS_TSYNC) {
		//pr_info("Shub msg target:%s, not GNSS.\n", g_name_for_log[shub_request_msg->module]);
		return;
	}
	/* 	MODULE_GNSS = 0,
	    MODULE_BT,
	    MODULE_WIFI,
	    MODULE_MODEM,
	    MODULE_CONNSYS,
	    MODULE_GNSS_TSYNC,
	    MODULE_NUM_MAX
	 */
	if (shub_request_msg->len != sizeof(u64)) {
		//pr_info("Shub msg size is fail:%d, not GNSS time size.\n", shub_request_msg->len);
		return;
	}
	memcpy(&hw_latch_boottime, shub_request_msg->data, sizeof(u64));
        /*if (shub_request_msg->data) {
          kfree(shub_request_msg->data);
          shub_request_msg->data = NULL;
          shub_request_msg->len = 0;
        }*/
	up(&ring_buf_mtx);
    //pr_info("hw_latch_boottime = 0x%llx\n", hw_latch_boottime);
	//pr_info("Sensorhub request cmd is %d.\n", shub_request_msg->request_cmd);
	//pr_info("GNSS status is %d.\n", g_to_shub_msg[MODULE_GNSS].state);

	//pr_info("GNSS status is %d.\n", g_to_shub_msg[MODULE_GNSS].state);
	//notify_shub_conn_state(&g_to_shub_msg[MODULE_GNSS]);
}
#endif
/*****************************************************************************/
static int gps_sync_eintcnt_close(struct inode *inode, struct file *file)
{
	mutex_lock(&eint_lock);
	/*if (eint_r_addr) {
		iounmap(eint_r_addr);
		eint_r_addr = NULL;
	}*/
	mutex_unlock(&eint_lock);
	pr_info("gps_sync_eintcnt_close\n");
	return 0;
}
/*****************************************************************************/

static long gps_sync_eintcnt_ioctl(struct file *file,
		unsigned int cmd, unsigned long arg)
{
	//struct pps_device *pps = file->private_data;
	void __user *uarg = (void __user *) arg;
	//int __user *iuarg = (int __user *) arg;
	int err = 0;
	int ret = 0;

	switch (cmd) {
		case PPS_FETCH: {
			struct pps_fdata fdata;
			//dev_dbg(pps->dev, "PPS_FETCH\n");
			err = copy_from_user(&fdata, uarg, sizeof(struct pps_fdata));
			if (err)
				return -EFAULT;
			ret = down_interruptible(&ring_buf_mtx);
			if (ret) {
				pr_info("wait gps_sync_eintcnt_ioctl  semaphore interrupted!\n");
				return -EINTR;
			}
			/* Return the fetched timestamp */
			//spin_lock_irq(&pps->lock);
	                struct timespec64 now;
                        pr_info("the sensorhub sent the up callback\n");
			fdata.info.assert_sequence = 101;
			fdata.info.clear_sequence = 0;
			ktime_get_real_ts64(&now);
			fdata.info.assert_tu.sec  = now.tv_sec;
			fdata.info.assert_tu.nsec = now.tv_nsec;
			fdata.info.assert_tu.flags = 0;
			fdata.info.current_mode = PPS_CAPTUREASSERT;
			fdata.info.clear_tu.sec  = 0;
			fdata.info.clear_tu.nsec = 0;
			fdata.info.clear_tu.flags = 0;
			err = copy_to_user(uarg, &fdata, sizeof(struct pps_fdata));
			if (err)
				return -EFAULT;
			break;
		}
		default:
			return -ENOTTY;
	}

	return 0;
}

/* Kernel interface */
static const struct file_operations gps_sync_eintcnt_fops = {
	.owner = THIS_MODULE,
	.open = gps_sync_eintcnt_open,
	.read = gps_sync_eintcnt_read,
	.release = gps_sync_eintcnt_close,
	.unlocked_ioctl	= gps_sync_eintcnt_ioctl,
};

static int gps_sync_eintcnt_init(void)
{
	int ret = 0;
	int err = 0;

	mutex_init(&eint_lock);

	gps_sync_eintcnt_devobj = kzalloc(sizeof(*gps_sync_eintcnt_devobj), GFP_KERNEL);
	if (gps_sync_eintcnt_devobj == NULL) {
		err = -ENOMEM;
		ret = -ENOMEM;
		goto err_out;
	}

	pr_info("Registering gps_sync_eintcnt chardev\n");
	ret = alloc_chrdev_region(&gps_sync_eintcnt_devobj->devno, 0, 1, GPS_SYNC_EINTCNT_DEVNAME);
	if (ret) {
		pr_info("alloc_chrdev_region fail: %d\n", ret);
		err = -ENOMEM;
		goto err_out;
	} else {
		pr_info("major: %d, minor: %d\n",
			MAJOR(gps_sync_eintcnt_devobj->devno), MINOR(gps_sync_eintcnt_devobj->devno));
	}
	cdev_init(&gps_sync_eintcnt_devobj->chdev, &gps_sync_eintcnt_fops);
	gps_sync_eintcnt_devobj->chdev.owner = THIS_MODULE;
	err = cdev_add(&gps_sync_eintcnt_devobj->chdev, gps_sync_eintcnt_devobj->devno, 1);
	if (err) {
		pr_info("cdev_add fail: %d\n", err);
		goto err_out;
	}
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 4, 0)
	gps_sync_eintcnt_devobj->cls = class_create("gps_sync_eintcnt");
#else
	gps_sync_eintcnt_devobj->cls = class_create(THIS_MODULE, "gps_sync_eintcnt");
#endif
	if (IS_ERR(gps_sync_eintcnt_devobj->cls)) {
		pr_info("Unable to create class, err = %d\n", (int)PTR_ERR(gps_sync_eintcnt_devobj->cls));
	goto err_out;
	}

	gps_sync_eintcnt_devobj->dev = device_create(gps_sync_eintcnt_devobj->cls,
		NULL, gps_sync_eintcnt_devobj->devno, gps_sync_eintcnt_devobj, "gps_sync_eintcnt");
	#ifdef CFG_XRING_SENSORHUB
	shub_conn_regist_callback(MODULE_GNSS_TSYNC, _gnss_sync_cb_for_shub);
	#endif
	sema_init(&ring_buf_mtx, 0);
	pr_info("GPS_SYNC_EINTCNT device init Done\n");
	return 0;

err_out:
	if (gps_sync_eintcnt_devobj != NULL) {
		if (err == 0)
			cdev_del(&gps_sync_eintcnt_devobj->chdev);
		if (ret == 0)
			unregister_chrdev_region(gps_sync_eintcnt_devobj->devno, 1);
		kfree(gps_sync_eintcnt_devobj);
		gps_sync_eintcnt_devobj = NULL;
	}
	mutex_destroy(&eint_lock);
	return -1;
}

static void gps_sync_eintcnt_exit(void)
{
	if (!gps_sync_eintcnt_devobj) {
		pr_info("null pointer: %p\n", gps_sync_eintcnt_devobj);
		return;
	}

	pr_info("Unregistering gps_sync_eintcnt chardev\n");
	cdev_del(&gps_sync_eintcnt_devobj->chdev);
	unregister_chrdev_region(gps_sync_eintcnt_devobj->devno, 1);
	device_destroy(gps_sync_eintcnt_devobj->cls, gps_sync_eintcnt_devobj->devno);
	class_destroy(gps_sync_eintcnt_devobj->cls);
	kfree(gps_sync_eintcnt_devobj);
	gps_sync_eintcnt_devobj = NULL;
	mutex_destroy(&eint_lock);
	pr_info("Done\n");
}

static int mtk_gps_sync_eintcnt_init(void)
{
	pr_info("gps_sync_eintcnt init begin");
	return gps_sync_eintcnt_init();
}

static void mtk_gps_sync_eintcnt_exit(void)
{
	pr_info("gps_sync_eintcnt exit begin");
	return gps_sync_eintcnt_exit();
}

/*****************************************************************************/
module_init(mtk_gps_sync_eintcnt_init);
module_exit(mtk_gps_sync_eintcnt_exit);
/*****************************************************************************/
MODULE_AUTHOR("Leni Lee <Leni.Lee@mediatek.com>");
MODULE_DESCRIPTION("GPS_SYNC_EINTCNT dev");
MODULE_LICENSE("GPL");


