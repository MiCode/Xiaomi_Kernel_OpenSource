
#include <linux/device.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/wait.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/gpio.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/gpio/consumer.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/poll.h>
#include <linux/slab.h>
#include <linux/pm_wakeirq.h>
#include <linux/irq.h>
#include <linux/interrupt.h>
#include <linux/regulator/consumer.h>
#include <linux/ioctl.h>
#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/ktime.h>
#include <linux/notifier.h>
#include <linux/remoteproc/qcom_rproc.h>
#include <linux/kthread.h> 
#include <linux/atomic.h>

#define MI_T1_GPIO_COUNT_MAX 12
static int MI_T1_GPIO_COUNT = 12;//default for N1
static int FIRST_GPIO_ID = 0;
static bool b_legacy_drv = true;
#define MI_T1_MODE_MSK (S_IRUSR|S_IWUSR|S_IRGRP|S_IWGRP|S_IROTH)	/*664*/
#define MI_T1_GPIO_PROC_NAME "modem_t1_gpio_ctrl"
extern bool __clk_is_enabled(struct clk *clk);
static bool clk_reg = false;
//T2 modem crah recover add
static bool t2_reg_enable = false;
static ssize_t gpio_mi_t1_set_general(struct device *device, int gpio_type, const char *buf, size_t count);
//T2 modem crah recover add

int gpio_defalut_value[12] = {0,0,0,0,0,0,0,0,0,0,0,0};
int gpio_defalut_value_t2[11] = {0,0,1,0,0,0,0,0,0,0,1};
enum {
	MI_T1_GPIO_SATELLITE_CTL = 0,
	MI_T1_GPIO_WWAN_WLAN_1,
	MI_T1_GPIO_WWAN_WLAN_2,
	MI_ANT_GPIO_QM13111,
};
static const char * const mi_t1_gpio_names_legacy[] = {
	"gpio-satellite-ctl",
	"gpio-wwan-wlan-1",
	"gpio-wwan-wlan-2",
	"gpio-qm13111",
};
static const char * const mi_t1_gpio_names[] = {
	"mi-t1-gpio-1",
	"mi-t1-gpio-2",
	"mi-t1-gpio-3",
	"mi-t1-gpio-4",
	"mi-t1-gpio-5",
	"mi-t1-gpio-6",
	"mi-t1-gpio-7",
	"mi-t1-gpio-8",
	"mi-t1-gpio-9",
	"mi-t1-gpio-10",
	"mi-t1-gpio-11",
	"mi-t1-gpio-12",
};
struct gpio_data {
	int irq;
	int gpio_num;
	int gpio_status;
	int gpio_offset_num;
};
struct mi_t1_gpio_data {
	struct device *dev;
	struct mutex lock;	/* To set/get exported values in sysfs */
	struct gpio_data *data;
	/*char dev related data */
	char *driver_name;
	dev_t mi_t1_major;
	struct class *mi_t1_class;
	struct device *chardev;
	struct cdev cdev;
	struct clk *clk;
	struct notifier_block nb;
	void *notifier;
	struct task_struct *vctrl2_thread;
	atomic_t vctrl2_event;
	wait_queue_head_t vctrl2_waitq;
};
#define MINOR_NUMBER_COUNT 1
#define MI_T1_IOCTL_MAGIC 'y'
#define MI_T1_IOCTL_GPIO_SATELLITE_CTL_SET		_IOWR(MI_T1_IOCTL_MAGIC, 0, int)
#define MI_T1_IOCTL_GPIO_WWAN_WLAN_1_SET		_IOWR(MI_T1_IOCTL_MAGIC, 1, int)
#define MI_T1_IOCTL_GPIO_WWAN_WLAN_2_SET		_IOWR(MI_T1_IOCTL_MAGIC, 2, int)
#define MI_T1_IOCTL_GPIO_SATELLITE_CTL_GET		_IOWR(MI_T1_IOCTL_MAGIC, 3, int)
#define MI_T1_IOCTL_GPIO_WWAN_WLAN_1_GET		_IOWR(MI_T1_IOCTL_MAGIC, 4, int)
#define MI_T1_IOCTL_GPIO_WWAN_WLAN_2_GET		_IOWR(MI_T1_IOCTL_MAGIC, 5, int)
#define MI_T1_IOCTL_GPIO_QM13111_SET		    _IOWR(MI_T1_IOCTL_MAGIC, 6, int)
#define MI_T1_IOCTL_GPIO_QM13111_GET		    _IOWR(MI_T1_IOCTL_MAGIC, 7, int)

static int mi_t1_modem_notify(struct notifier_block *nb, unsigned long action, void *data)
{
	struct mi_t1_gpio_data *mi_t1_data = container_of(nb, struct mi_t1_gpio_data, nb);
	struct qcom_ssr_notify_data *notify_data = data;
	struct device *dev = mi_t1_data->dev;
	switch (action) {
	case QCOM_SSR_BEFORE_POWERUP:
		dev_info(dev, "QCOM_SSR_BEFORE_POWERUP\n");
		break;
	case QCOM_SSR_AFTER_POWERUP:
		dev_info(dev, "QCOM_SSR_AFTER_POWERUP\n");
		if (t2_reg_enable) {
		atomic_set(&mi_t1_data->vctrl2_event, 1);
		wake_up(&mi_t1_data->vctrl2_waitq);
		dev_info(dev, "T2 Exit Modem recover mode\n");
		}
		else {
			dev_info(dev, "do not Modem recover mode\n");
		}
		break;
	case QCOM_SSR_BEFORE_SHUTDOWN:
		dev_info(dev, "QCOM_SSR_BEFORE_SHUTDOWN %s \n", notify_data->crashed ? "crashed" : "stopping");
		if (t2_reg_enable) {
			dev_info(dev, "Enter T2 Modem recover mode\n");
			char t2_default_value[] = "0000000000";
			const char *t2_vctr2_high = "1";
  			for (int i = 0; i < 10; i++) {
			 gpio_mi_t1_set_general(mi_t1_data->dev, i, &t2_default_value[i], 1);
			}
			gpio_mi_t1_set_general(mi_t1_data->dev, 2, t2_vctr2_high, 1);
		}
		else {
			dev_info(dev, "do not Modem recover mode\n");
		}
		break;
	case QCOM_SSR_AFTER_SHUTDOWN:
		dev_info(dev, "QCOM_SSR_AFTER_SHUTDOWN\n");
		break;
	default:
		dev_err(dev, "received unrecognized event %lu\n", action);
		break;
	}
	return NOTIFY_OK;
}

int mi_t1_modem_config(struct mi_t1_gpio_data *mi_t1_data)
{
	void *notifier;

	dev_dbg(mi_t1_data->dev, "%s, enter\n", __func__);

	mi_t1_data->nb.notifier_call = mi_t1_modem_notify;

	notifier = qcom_register_ssr_notifier("mpss", &mi_t1_data->nb);
	if (IS_ERR(notifier))
		return PTR_ERR(notifier);

	mi_t1_data->notifier = notifier;

	return 0;
}

void mi_t1_modem_deconfig(struct mi_t1_gpio_data *mi_t1_data)
{
	struct device *dev = mi_t1_data->dev;
	int ret;

	dev_dbg(dev, "%s, enter\n", __func__);

	ret = qcom_unregister_ssr_notifier(mi_t1_data->notifier, &mi_t1_data->nb);
	if (ret)
		dev_err(dev, "error %d unregistering notifier", ret);

	mi_t1_data->notifier = NULL;
	memset(&mi_t1_data->nb, 0, sizeof(mi_t1_data->nb));
}

static int vctrl2_thread_func(void *data)
{
    struct mi_t1_gpio_data *mi_t1_data = data;
    while (!kthread_should_stop()) {
        wait_event_interruptible(mi_t1_data->vctrl2_waitq,
            atomic_read(&mi_t1_data->vctrl2_event) || kthread_should_stop());
        if (kthread_should_stop())
            break;

        atomic_set(&mi_t1_data->vctrl2_event, 0);
        ssleep(10);
        const char *t2_vctr2_low = "0";
        gpio_mi_t1_set_general(mi_t1_data->dev, 2, t2_vctr2_low, 1);
        dev_info(mi_t1_data->dev, "vctrl2_thread_func set t2_vctr2_low\n");
        }
    return 0;
}

static ssize_t gpio_mi_t1_set_general(struct device *device, int gpio_type, const char *buf, size_t count)
{
	int rc = -1;
	int gpio = 0;
	struct mi_t1_gpio_data *mi_t1_data;
	
	mi_t1_data = dev_get_drvdata(device);
	gpio = mi_t1_data->data[gpio_type].gpio_num;

	mutex_lock(&mi_t1_data->lock);
	if (!strncmp(buf, "1", strlen("1"))) {
		if (gpio_is_valid(gpio)) {
			rc = gpio_direction_output(gpio, 1);
			if (rc) {
				dev_err(device, "mi_t1 %s: fail to set gpio %d !\n", __func__, gpio);
				goto unlock_ret;
			}
		} else {
			dev_err(device, "mi_t1 %s: unable to get gpio %d!\n", __func__, gpio);
		}
	} 
	else if (!strncmp(buf, "0", strlen("0"))) {
		if (gpio_is_valid(gpio)) {
			rc = gpio_direction_output(gpio, 0);
			if (rc) {
				dev_err(device, "mi_t1 %s: fail to set gpio %d !\n", __func__, gpio);
				goto unlock_ret;
			}
		} else {
			dev_err(device, "mi_t1 %s: unable to get gpio %d!\n", __func__, gpio);
		}
	} 
	else 
	{
		rc = -EINVAL;
		dev_err(device, "mi_t1 %s: invalid input %s!only 0 or 1 is valid.\n", __func__, buf);
	}
unlock_ret:
	mutex_unlock(&mi_t1_data->lock);
	dev_info(device, "%s, gpio[%d] set, rc [%d], buf = %s\n", __func__, mi_t1_data->data[gpio_type].gpio_offset_num, rc, buf);
	return count;
}
static ssize_t gpio_mi_t1_get_general(struct device *device, int gpio_type, char *buf)
{
	int value = -1;
	int gpio = 0;
	struct mi_t1_gpio_data *mi_t1_data;
	mi_t1_data = dev_get_drvdata(device);
	mutex_lock(&mi_t1_data->lock);
	gpio = mi_t1_data->data[gpio_type].gpio_num;
	if (gpio_is_valid(gpio)) {
		value = gpio_get_value(gpio);
	} else {
		dev_err(device, "mi_t1 %s: unable to get gpio %d!\n", __func__, gpio);
	}
	mutex_unlock(&mi_t1_data->lock);
	dev_info(device, "%s, gpio_type [%d] get, value [%d]\n", __func__, gpio_type, value);
	return sysfs_emit(buf, "%d\n", value);
}
static int gpio_mi_t1_request_gpio(struct platform_device *pdev, 
	struct mi_t1_gpio_data * mi_t1_data, 
	const char* gpio_name, int idx)
{
	int ret = 0;
	int gpio_num = -1;
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;
	static int gpio_offset = 0;
	if(idx == -1) {
		dev_err(dev, "Invalid gpio config name: %s",gpio_name);
		return -1;
	}
	gpio_num = of_get_named_gpio(np, gpio_name, 0);
	if (gpio_num < 0) {
		dev_err(dev, "Failed to get gpio %s, error: %d.\n", gpio_name, gpio_num);
	}

	if (t2_reg_enable) {
		ret = gpio_direction_output(gpio_num, gpio_defalut_value_t2[idx]);
		dev_info(dev, "mi_t2_gpio %s, gpio_value =%d\n", gpio_name, gpio_defalut_value_t2[idx]);
		
	} else {
		ret = gpio_direction_output(gpio_num, gpio_defalut_value[idx]);
		dev_info(dev, "mi_t1_gpio %s, gpio_value =%d\n", gpio_name, gpio_defalut_value[idx]);
	}

	if (ret) {
		dev_err(dev, "fail to set gpio %s !\n",gpio_name);
	}
    if(idx == 0) {
	   	gpio_offset = gpio_num - FIRST_GPIO_ID;
    }
    mi_t1_data->data[idx].gpio_offset_num = gpio_num-gpio_offset;
	ret = devm_gpio_request(dev, gpio_num, gpio_name);
	if (ret) {
		dev_err(dev, "Request gpio failed %s, error: %d.\n",  gpio_name, gpio_num);
		return ret;
	}
	dev_info(dev, "mi_t1_gpio %s, #%u. offset=%u\n", gpio_name, gpio_num,mi_t1_data->data[idx].gpio_offset_num);
	mi_t1_data->data[idx].gpio_num = gpio_num;
	return ret;
}
static int mi_t1_gpio_open(struct inode *inode, struct file *file)
{
	int ret = 0;
	struct mi_t1_gpio_data *mi_t1_data = container_of(inode->i_cdev,
						struct mi_t1_gpio_data,
						cdev);
	struct device *dev = mi_t1_data->chardev;
	dev_dbg(dev,"Inside %s\n", __func__);
	get_device(dev);
	return ret;
}
static int mi_t1_gpio_release(struct inode *inode, struct file *file)
{
	struct mi_t1_gpio_data *mi_t1_data = container_of(inode->i_cdev,
						struct mi_t1_gpio_data,
						cdev);
	struct device *dev = mi_t1_data->chardev;
	dev_dbg(dev,"Inside %s\n", __func__);
	put_device(dev);
	return 0;
}
static ssize_t gpio_mi_t1_get_satellite_ctl(struct device *device,
		struct device_attribute *attr, char *buf)
{
	return gpio_mi_t1_get_general(device, MI_T1_GPIO_SATELLITE_CTL, buf);
}
static ssize_t gpio_mi_t1_set_satellite_ctl(struct device *device,
                              struct device_attribute *attr,
                              const char *buf, size_t count)
{
	return gpio_mi_t1_set_general(device, MI_T1_GPIO_SATELLITE_CTL, buf, count);
}
static DEVICE_ATTR(satellite_ctl, MI_T1_MODE_MSK, gpio_mi_t1_get_satellite_ctl, gpio_mi_t1_set_satellite_ctl);
static ssize_t gpio_mi_t1_get_wwan_wlan_1(struct device *device,
		struct device_attribute *attr, char *buf)
{
	return gpio_mi_t1_get_general(device, MI_T1_GPIO_WWAN_WLAN_1, buf);
}
static ssize_t gpio_mi_t1_set_wwan_wlan_1(struct device *device,
                              struct device_attribute *attr,
                              const char *buf, size_t count)
{
	return gpio_mi_t1_set_general(device, MI_T1_GPIO_WWAN_WLAN_1, buf, count);
}
static DEVICE_ATTR(wwan_wlan_1, MI_T1_MODE_MSK, gpio_mi_t1_get_wwan_wlan_1, gpio_mi_t1_set_wwan_wlan_1);
static ssize_t gpio_mi_t1_get_wwan_wlan_2(struct device *device,
		struct device_attribute *attr, char *buf)
{
	return gpio_mi_t1_get_general(device, MI_T1_GPIO_WWAN_WLAN_2, buf);
}
static ssize_t gpio_mi_t1_set_wwan_wlan_2(struct device *device,
                              struct device_attribute *attr,
                              const char *buf, size_t count)
{
	return gpio_mi_t1_set_general(device, MI_T1_GPIO_WWAN_WLAN_2, buf, count);
}
static DEVICE_ATTR(wwan_wlan_2, MI_T1_MODE_MSK, gpio_mi_t1_get_wwan_wlan_2, gpio_mi_t1_set_wwan_wlan_2);
static ssize_t gpio_mi_t1_get_qm13111(struct device *device,
		struct device_attribute *attr, char *buf)
{
	return gpio_mi_t1_get_general(device, MI_ANT_GPIO_QM13111, buf);
}
static ssize_t gpio_mi_t1_set_qm13111(struct device *device,
                              struct device_attribute *attr,
                              const char *buf, size_t count)
{
	return gpio_mi_t1_set_general(device, MI_ANT_GPIO_QM13111, buf, count);
}
static DEVICE_ATTR(qm13111_ctl, MI_T1_MODE_MSK, gpio_mi_t1_get_qm13111, gpio_mi_t1_set_qm13111);
static struct attribute *attributes[] = {
	&dev_attr_satellite_ctl.attr,
	&dev_attr_wwan_wlan_1.attr,
	&dev_attr_wwan_wlan_2.attr,
	&dev_attr_qm13111_ctl.attr,
	NULL
};
static const struct attribute_group attribute_group = {
	.attrs = attributes,
};
static long mi_t1_gpio_ioctl(struct file *file, unsigned int ioctl_num,
				unsigned long __user ioctl_param)
{
	int ret = 0;
	void __user *argp = (void __user *)ioctl_param;
	int __user *p = argp;
	int gpio_num;
	int gpio_value = 0;
	struct mi_t1_gpio_data *mi_t1_data =
			container_of(file->f_inode->i_cdev, struct mi_t1_gpio_data, cdev);
	pr_info("%s ioctl num %u\n", __func__, ioctl_num);
	switch (ioctl_num) {
	case MI_T1_IOCTL_GPIO_SATELLITE_CTL_SET:
		pr_info("mi_t1 MI_T1_IOCTL_GPIO_SATELLITE_CTL_SET !\n");
		get_user(gpio_value, p);
		if(!(mi_t1_data->data))
			break;
		gpio_num = mi_t1_data->data[MI_T1_GPIO_SATELLITE_CTL].gpio_num;
		if (gpio_is_valid(gpio_num)) {
			ret = gpio_direction_output(gpio_num, gpio_value);
			if (ret) {
				pr_info("mi_t1 %s: fail to set gpio %d !\n", __func__, gpio_num);
			}
		} else {
			pr_info("mi_t1 %s: unable to get gpio %d!\n", __func__, gpio_num);
		}
		break;
	case MI_T1_IOCTL_GPIO_WWAN_WLAN_1_SET:
		pr_info("mi_t1 MI_T1_IOCTL_GPIO_WWAN_WLAN_1_SET !\n");
		get_user(gpio_value, p);
		if(!(mi_t1_data->data))
			break;
		gpio_num = mi_t1_data->data[MI_T1_GPIO_WWAN_WLAN_1].gpio_num;
		if (gpio_is_valid(gpio_num)) {
			ret = gpio_direction_output(gpio_num, gpio_value);
			if (ret) {
				pr_info("mi_t1 %s: fail to set gpio %d !\n", __func__, gpio_num);
			}
		} else {
			pr_info("mi_t1 %s: unable to get gpio %d!\n", __func__, gpio_num);
		}
		break;
	case MI_T1_IOCTL_GPIO_WWAN_WLAN_2_SET:
		pr_info("mi_t1 MI_T1_IOCTL_GPIO_WWAN_WLAN_2_SET !\n");
		get_user(gpio_value, p);
		if(!(mi_t1_data->data))
			break;
		gpio_num = mi_t1_data->data[MI_T1_GPIO_WWAN_WLAN_2].gpio_num;
		if (gpio_is_valid(gpio_num)) {
			ret = gpio_direction_output(gpio_num, gpio_value);
			if (ret) {
				pr_info("mi_t1 %s: fail to set gpio %d !\n", __func__, gpio_num);
			}
		} else {
			pr_info("mi_t1 %s: unable to get gpio %d!\n", __func__, gpio_num);
		}
		break;
	case MI_T1_IOCTL_GPIO_SATELLITE_CTL_GET:
		pr_info("mi_t1 MI_T1_IOCTL_GPIO_SATELLITE_CTL_GET !\n");
		if(!(mi_t1_data->data))
			break;
		gpio_num = mi_t1_data->data[MI_T1_GPIO_SATELLITE_CTL].gpio_num;
		if (gpio_is_valid(gpio_num)) {
			gpio_value = gpio_get_value(gpio_num);
			put_user(gpio_value, p);
		} else {
			pr_info("mi_t1 %s: unable to read gpio %d!\n", __func__, gpio_num);
		}
		break;
	case MI_T1_IOCTL_GPIO_WWAN_WLAN_1_GET:
		pr_info("mi_t1 MI_T1_IOCTL_GPIO_WWAN_WLAN_1_GET !\n");
		if(!(mi_t1_data->data))
			break;
		gpio_num = mi_t1_data->data[MI_T1_GPIO_WWAN_WLAN_1].gpio_num;
		if (gpio_is_valid(gpio_num)) {
			gpio_value = gpio_get_value(gpio_num);
			put_user(gpio_value, p);
		} else {
			pr_info("mi_t1 %s: unable to read gpio %d!\n", __func__, gpio_num);
		}
		break;
	case MI_T1_IOCTL_GPIO_WWAN_WLAN_2_GET:
		pr_info("mi_t1 MI_T1_IOCTL_GPIO_WWAN_WLAN_1_GET !\n");
		if(!(mi_t1_data->data))
			break;
		gpio_num = mi_t1_data->data[MI_T1_GPIO_WWAN_WLAN_2].gpio_num;
		if (gpio_is_valid(gpio_num)) {
			gpio_value = gpio_get_value(gpio_num);
			put_user(gpio_value, p);
		} else {
			pr_info("mi_t1 %s: unable to read gpio %d!\n", __func__, gpio_num);
		}
		break;
    case MI_T1_IOCTL_GPIO_QM13111_SET:
		pr_info("mi_t1 MI_T1_IOCTL_GPIO_QM13111_SET !\n");
		get_user(gpio_value, p);
		if(!(mi_t1_data->data))
			break;
		gpio_num = mi_t1_data->data[MI_ANT_GPIO_QM13111].gpio_num;
		if (gpio_is_valid(gpio_num)) {
			ret = gpio_direction_output(gpio_num, gpio_value);
			if (ret) {
				pr_info("mi_t1 %s: fail to set gpio %d !\n", __func__, gpio_num);
			}
		} else {
			pr_info("mi_t1 %s: unable to get gpio %d!\n", __func__, gpio_num);
		}
		break;
    case MI_T1_IOCTL_GPIO_QM13111_GET:
		pr_info("mi_t1 MI_T1_IOCTL_GPIO_QM13111_GET !\n");
		if(!(mi_t1_data->data))
			break;
		gpio_num = mi_t1_data->data[MI_ANT_GPIO_QM13111].gpio_num;
		if (gpio_is_valid(gpio_num)) {
			gpio_value = gpio_get_value(gpio_num);
			put_user(gpio_value, p);
		} else {
			pr_info("mi_t1 %s: unable to read gpio %d!\n", __func__, gpio_num);
		}
		break;
	default:
		pr_err("%s Entered default. Invalid ioctl num %u",
			__func__, ioctl_num);
		ret = -EINVAL;
		break;
	}
	return ret;
}
static  struct file_operations mi_t1_gpio_fops = {
	.owner = THIS_MODULE,
	.open = mi_t1_gpio_open,
	.release = mi_t1_gpio_release,
};
static int set_clk(struct device *dev, int clk_value) {
	int ret = 0;
    int clk_state = clk_value;
    struct mi_t1_gpio_data *mi_t1_data;
	dev_dbg(dev,"%s  enter\n", __func__);
    if (!dev) {
        dev_err(dev,"%s: Invalid parameter\n", __func__);
        return -EINVAL;
    }
    mi_t1_data = dev_get_drvdata(dev);
    if (!mi_t1_data) {
        dev_err(dev,"%s: Failed to get device data\n", __func__);
        return -ENODEV;
    }
    if (clk_state && !__clk_is_enabled(mi_t1_data->clk)) {
        ret = clk_prepare_enable(mi_t1_data->clk);
        if (ret) {
            dev_err(dev,"%s: Failed to enable clk: %d\n", __func__, ret);
            return ret;
        }
        pr_info("%s: Successfully enabled clk\n", __func__);
    } else if (!clk_state && __clk_is_enabled(mi_t1_data->clk)) {
        clk_disable_unprepare(mi_t1_data->clk);
        dev_info(dev,"%s: Successfully disabled clk\n", __func__);
    } else {
        dev_info(dev,"%s: Clk is already in the undesired state\n", __func__);
    }
    return ret;
}
ssize_t t1_gpio_write(struct file *file,const char __user *buffer,size_t count,loff_t *ops)
{
	unsigned char config[MI_T1_GPIO_COUNT_MAX+1];
	char clk_config[256] = {0};
	int i = 0;
	struct mi_t1_gpio_data *mi_t1_data = NULL;
	mi_t1_data = (struct mi_t1_gpio_data *) file_inode(file)->i_private;
	if(mi_t1_data == NULL)
	{
		pr_err("%s  failed.  data = null", __func__);
		return 0;
	}
	if(count <= 0) {
		pr_err("%s  failed. support count: %d : write count:%zu", __func__, MI_T1_GPIO_COUNT,count);
		return -EINVAL;
	}
	if (clk_reg) {
		if (count > sizeof(clk_config)) {
			return -EINVAL;
		}
		if (copy_from_user(clk_config, buffer, count)) {
        	return -EFAULT;
    	}
		pr_info("%s  clk_config= %s\n", __func__, clk_config);
		if (strncmp(clk_config, "ON", 2) == 0) {
			pr_info("%s  enter clk enable\n", __func__);
			set_clk(mi_t1_data->dev, 1);
			return count;
    	} else if (strncmp(clk_config, "OFF", 3) == 0) {
			pr_info("%s enter clk disable\n", __func__);
			set_clk(mi_t1_data->dev, 0);
			return count;
    	} else {
        	printk(KERN_INFO "Invalid input clk set\n");
    	}
	}
	memset(config,0xff,MI_T1_GPIO_COUNT_MAX);

	pr_info("%s  count = %zu\n", __func__, count);

	size_t gpio_count = (count > MI_T1_GPIO_COUNT) ? MI_T1_GPIO_COUNT : count;
	if (copy_from_user(config, buffer, gpio_count)) {
		return -EFAULT;
	}
	config[gpio_count] = '\0'; 

	dev_info(mi_t1_data->dev,"%s  config[0]= 0x%x\n", __func__, config[0]);
	for(i=0;i<MI_T1_GPIO_COUNT;i++)
	{
		if(config[i] != 0xff)
		{
			gpio_mi_t1_set_general(mi_t1_data->dev, i, config+i, 1);
		}
	}
	if (t2_reg_enable) {
		//const char *t2_vctr2_low = "0";
		const char *t2_vctr2_high = "1";
		if ((!strncmp(config, "1000110100", 10)) || (!strncmp(config, "1000110000", 10))
		 || (!strncmp(config, "1000111100", 10)) || (!strncmp(config, "1000111000", 10))) {
		    gpio_mi_t1_set_general(mi_t1_data->dev, 2, t2_vctr2_high, 1);
		}
		else {
		    //gpio_mi_t1_set_general(mi_t1_data->dev, 2, t2_vctr2_high, 1);
		    //udelay(100);
		    //gpio_mi_t1_set_general(mi_t1_data->dev, 2, t2_vctr2_low, 1);
		    dev_info(mi_t1_data->dev,"do nothing\n");
		}	
	}
	return count;
}
static int gpio_t1_get_state(struct device *device, int gpio_type, char *buf)
{
	int value = -1;
	int gpio = 0;
	struct mi_t1_gpio_data *mi_t1_data;
	mi_t1_data = dev_get_drvdata(device);
	mutex_lock(&mi_t1_data->lock);
	gpio = mi_t1_data->data[gpio_type].gpio_num;
	if (gpio_is_valid(gpio)) {
		value = gpio_get_value(gpio);
	} else {
		dev_err(device, "mi_t1 %s: unable to get gpio %d!\n", __func__, gpio);
	}
	mutex_unlock(&mi_t1_data->lock);
	dev_info(device, "%s, gpio_type [%d] get, value [%d]\n", __func__, gpio_type, value);
	*buf = (char)value;
	return mi_t1_data->data[gpio_type].gpio_offset_num;
}
static int t1_gpio_show(struct seq_file *m, void *v)
{
	int i = 0,gpio=0;
	char config[4];
	struct mi_t1_gpio_data *mi_t1_data =(struct mi_t1_gpio_data *) m->private;;
	seq_printf(m, "GPIO cout=%d : \n",MI_T1_GPIO_COUNT);
#if 1
	for(i=0;i<MI_T1_GPIO_COUNT;i++)
	{
		gpio=gpio_t1_get_state(mi_t1_data->dev,i,config);
		seq_printf(m, "GPIO-%d state=%d \n",gpio,config[0]);
	}
#endif
	return 0;
}
static int t1_gpio_open(struct inode *inode, struct file *file)
{
	return single_open(file, t1_gpio_show, file_inode(file)->i_private);
}
static struct proc_ops   t1_gpio_fops = {
	.proc_open	= t1_gpio_open,
	.proc_read	= seq_read,
	.proc_lseek	= seq_lseek,
	.proc_release	= single_release,
	.proc_write	= t1_gpio_write,
};
static int gpio_mi_t1_reg_chrdev(struct mi_t1_gpio_data * mi_t1_data)
{
	int ret = 0;
	mi_t1_data->driver_name = "mi_t1_chip";
	ret = alloc_chrdev_region(&mi_t1_data->mi_t1_major, 0,
				MINOR_NUMBER_COUNT, mi_t1_data->driver_name);
	if (ret < 0) {
		pr_err("%s alloc_chr_dev_region failed ret : %d\n",
			__func__, ret);
		return ret;
	}
	pr_info("%s major number %d", __func__, MAJOR(mi_t1_data->mi_t1_major));
	mi_t1_data->mi_t1_class = class_create(mi_t1_data->driver_name);
	if (IS_ERR(mi_t1_data->mi_t1_class)) {
		ret = PTR_ERR(mi_t1_data->mi_t1_class);
		pr_err("%s class create failed. ret : %d", __func__, ret);
		goto err_class;
	}
	mi_t1_data->chardev = device_create(mi_t1_data->mi_t1_class, NULL,
				mi_t1_data->mi_t1_major, NULL,
				mi_t1_data->driver_name);
	if (IS_ERR(mi_t1_data->chardev)) {
		ret = PTR_ERR(mi_t1_data->chardev);
		pr_err("%s device create failed ret : %d\n", __func__, ret);
		goto err_device;
	}
	cdev_init(&mi_t1_data->cdev, &mi_t1_gpio_fops);
	ret = cdev_add(&mi_t1_data->cdev, mi_t1_data->mi_t1_major, 1);
	if (ret) {
		pr_err("%s cdev add failed, ret : %d\n", __func__, ret);
		goto err_cdev;
	}
	return ret;
err_cdev:
	device_destroy(mi_t1_data->mi_t1_class, mi_t1_data->mi_t1_major);
err_device:
	class_destroy(mi_t1_data->mi_t1_class);
err_class:
	unregister_chrdev_region(0, MINOR_NUMBER_COUNT);
	return ret;
}
static int gpio_mi_t1_probe(struct platform_device *pdev)
{
	int i;
	int ret = 0;
	struct device *dev = &pdev->dev;
	struct mi_t1_gpio_data *mi_t1_data;
	u32 config_gpio_count = 0;
#if 0
	const char *clk_names = NULL;
#endif
	const char *product_name = NULL;
	dev_dbg(dev,"%s.\n", __func__);
	mi_t1_data = devm_kzalloc(dev, sizeof(struct mi_t1_gpio_data), GFP_KERNEL);
	if (!mi_t1_data) {
		dev_err(dev, "Memor allocation error!.\n");
		return -ENOMEM;
	}
	ret = of_property_read_u32(dev->of_node, "gpio-count", &config_gpio_count);
	if (ret == 0) {
		if(MI_T1_GPIO_COUNT_MAX <= config_gpio_count) {
			dev_err(dev, "Too many gpio controlled,  please enlarge MI_T1_GPIO_COUNT_MAX if it is right !\n");
			return -ENOMEM;
		}
		MI_T1_GPIO_COUNT = config_gpio_count;
		b_legacy_drv  = false;
		dev_dbg(dev,"t1_gpio_count = %d.\n", config_gpio_count);
	} else {
		dev_err(dev, " Get t1_gpio_count failed %d use default value 4 !\n",ret);
		ret = 0;
	}
	config_gpio_count = 0;
	ret = of_property_read_u32(dev->of_node, "first-gpio", &config_gpio_count);
	dev_info(dev,"first gpio = %d.\n", config_gpio_count);
	FIRST_GPIO_ID = config_gpio_count;
	mi_t1_data->data = devm_kcalloc(dev, MI_T1_GPIO_COUNT, sizeof(struct gpio_data), GFP_KERNEL);
	if (!mi_t1_data->data) {
		dev_err(dev, "Memor allocation error!.\n");
		return -ENOMEM;
	}
#if 0
	ret = of_property_read_string(dev->of_node, "clock-names", &clk_names);
	if (ret == 0) {
		dev_info(dev,"clock-names = %s.\n", clk_names);
		mi_t1_data->clk = devm_clk_get(dev, clk_names);
		if (!IS_ERR(mi_t1_data->clk)) {
			clk_reg = true;
			dev_info(dev,"clk_get success\n");
			if (__clk_is_enabled(mi_t1_data->clk)) {
				clk_disable_unprepare(mi_t1_data->clk);
				dev_info(dev,"clk default is set disable \n");
			}
		} else {
			dev_info(dev,"clk_get failed\n");
		}
	} else {
		dev_err(dev, "This project does not support clocks,ret= %d use default value!\n",ret);
		ret = 0;
	}
#endif
	ret = of_property_read_string(dev->of_node, "product-name", &product_name);
	if (ret == 0) {
	 dev_dbg(dev,"product_name = %s.\n", product_name);
	 if(strcmp(product_name, "nezha") == 0) 
	 t2_reg_enable = true;
    }
	else{
		dev_err(dev, "This project does not support product-name,ret= %d !\n",ret);
		ret = 0;
	}
	mutex_init(&mi_t1_data->lock);
	mi_t1_data->dev = dev;
	platform_set_drvdata(pdev, mi_t1_data);
	for(i=0; i<MI_T1_GPIO_COUNT; i++) {
		gpio_mi_t1_request_gpio(pdev, mi_t1_data, b_legacy_drv?mi_t1_gpio_names_legacy[i]:mi_t1_gpio_names[i],i);
	}
	//if(t2_reg_enable)
	//   gpio_mi_t1_request_gpio(pdev, mi_t1_data, mi_t1_gpio_names[2],11);

	if(b_legacy_drv) {
		ret = sysfs_create_group(&dev->kobj, &attribute_group);
		if (ret < 0) {
			dev_err(dev, "Failed to create sysfs node.\n");
			return -EINVAL;
		}
		mi_t1_gpio_fops.unlocked_ioctl = mi_t1_gpio_ioctl;
	}
	device_init_wakeup(dev, true);
	ret = gpio_mi_t1_reg_chrdev(mi_t1_data);
	if (ret) {
		pr_err("%s register char dev failed, rc : %d", __func__, ret);
		return ret;
	}

	init_waitqueue_head(&mi_t1_data->vctrl2_waitq);
	atomic_set(&mi_t1_data->vctrl2_event, 0);
	
	mi_t1_data->vctrl2_thread = kthread_run(vctrl2_thread_func, mi_t1_data, "mi_t1_vctrl2");
	if (IS_ERR(mi_t1_data->vctrl2_thread)) {
		dev_err(dev, "Failed to create vctrl2 thread\n");
		ret = PTR_ERR(mi_t1_data->vctrl2_thread);
		mi_t1_data->vctrl2_thread = NULL;
	}
	ret = mi_t1_modem_config(mi_t1_data);
	if (ret) { mi_t1_modem_deconfig(mi_t1_data); }

	proc_create_data(MI_T1_GPIO_PROC_NAME, 0777, NULL, &t1_gpio_fops,(void*)mi_t1_data);
	return ret;
}
static void gpio_mi_t1_remove(struct platform_device *pdev)
{
	struct mi_t1_gpio_data *mi_t1_data = platform_get_drvdata(pdev);
	remove_proc_entry(MI_T1_GPIO_PROC_NAME,NULL);

	if (mi_t1_data->vctrl2_thread) {
		kthread_stop(mi_t1_data->vctrl2_thread);
		mi_t1_data->vctrl2_thread = NULL;
	}
	sysfs_remove_group(&pdev->dev.kobj, &attribute_group);
	dev_pm_clear_wake_irq(mi_t1_data->dev);
	mutex_destroy(&mi_t1_data->lock);
}
#if defined(CONFIG_OF)
static const struct of_device_id gpio_mi_t1_of_match[] = {
	{ .compatible = "mdm,mi_t1_chip", },
	{},
};
MODULE_DEVICE_TABLE(of, gpio_mi_t1_of_match);
#endif
#ifdef CONFIG_PM
static int gpio_mi_t1_suspend(struct device *dev)
{
	struct mi_t1_gpio_data *mi_t1_data;
	mi_t1_data = dev_get_drvdata(dev);
	dev_info(dev, "mi_t1_suspend.\n");
	return 0;
}
static int gpio_mi_t1_resume(struct device *dev)
{
	struct mi_t1_gpio_data *mi_t1_data;
	mi_t1_data = dev_get_drvdata(dev);
	dev_info(dev, "mi_t1_resume.\n");
	return 0;
}
static const struct dev_pm_ops gpio_mi_t1_pm_ops = {
	.suspend = gpio_mi_t1_suspend,
	.resume = gpio_mi_t1_resume,
	.freeze = gpio_mi_t1_suspend,
	.restore = gpio_mi_t1_resume,
};
#endif
static struct platform_driver gpio_mi_t1_driver = {
	.driver = {
	.name = "gpio-mi-t1",
	.owner = THIS_MODULE,
	.of_match_table = of_match_ptr(gpio_mi_t1_of_match),
#ifdef CONFIG_PM
	.pm = &gpio_mi_t1_pm_ops,
#endif
	},
	.probe = gpio_mi_t1_probe,
	.remove = gpio_mi_t1_remove,
};
static int __init gpio_mi_t1_driver_init(void)
{
	int err;
	pr_info("%s.\n", __func__);
	err = platform_driver_register(&gpio_mi_t1_driver);
	if (err) {
		pr_err("%s error: %d\n", __func__, err);
	}
	return err;
}
static void __exit gpio_mi_t1_driver_exit(void)
{
	platform_driver_unregister(&gpio_mi_t1_driver);
}
module_init(gpio_mi_t1_driver_init);
module_exit(gpio_mi_t1_driver_exit);
//module_platform_driver(gpio_mi_t1_driver);
MODULE_AUTHOR("huangqianhong@xiaomi.com");
MODULE_DESCRIPTION("Driver for mi_t1 GPIO control");
MODULE_LICENSE("GPL v2");
