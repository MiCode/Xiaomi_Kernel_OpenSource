/*
 * Copyright (C) 2022, SI-IN
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/sched.h>
#include <linux/uaccess.h>
#include <asm/current.h>
#include <linux/slab.h>
#include <linux/wait.h>

#include "sipa_tuning_if.h"
#include "sipa_common.h"

#ifndef SIPA_TUNING_USE_KERNEL_IF
/*
 up:     pc/app -> kernel -> hal -> dsp
 down:   dsp -> hal -> kernel -> pc/app
*/

static void myCircularQueueCreate(sipa_sync_t* obj)
{
    int i;
    for (i=0; i < MAX_SIZE; i++) {
        memset(obj->q[i].data, 0, DATA_MAX_LEN);
        obj->q[i].flag = false;
        obj->q[i].len  = 0;
    }

    obj->head = 0;
    obj->tail = 0;
    obj->k = MAX_SIZE;
    mutex_unlock(&obj->lock);

    return;
}

//enter queue
static bool myCircularQueueEnQueue(sipa_sync_t* obj, void __user * arg, uint32_t len) 
{
    //if the queue is full, can't insert
    if (obj->head == 0 && obj->tail + 1 == MAX_SIZE){
        pr_err("[ err] %s: case 1 queue is full \n", __func__);
        return -1;
    }
        
    else if((obj->tail + 1) % MAX_SIZE == obj->head){
        pr_err("[ err] %s: case 2 queue is full \n", __func__);
        return -1;
    }
    
    //insert data
    if (copy_from_user(obj->q[obj->tail].data, arg, len)){
        pr_err("[ err] %s: copy_from_user failed \n", __func__);
        return -EFAULT;
    }
    obj->q[obj->tail].len  = len;
    obj->q[obj->tail].flag = true;
    obj->tail++;
    //Loop subscript to determine .if the boundary is touched, it is corrected manually
    if (obj->tail == obj->k) {
        obj->tail = 0;
    }
    return 0;
}

//exit queue
static bool myCircularQueueDeQueue(void __user * arg, sipa_sync_t* obj) 
{
    mutex_lock(&obj->lock);
    //if the queue is empty , it cannot be deleted.
    if (obj->head == obj->tail) {
        mutex_unlock(&obj->lock);
        pr_err("[ err] %s: queue is empty \n", __func__);
        return -1;
    }
    
    if (copy_to_user(arg, obj->q[obj->head].data, obj->q[obj->head].len)) {
        mutex_unlock(&obj->lock);
        pr_err("[ err] %s: copy_to_user failed \n", __func__);
        return -EFAULT;
    }
    memset(obj->q[obj->head].data, 0, obj->q[obj->head].len);
    obj->q[obj->head].flag = false;
    obj->head++;

    if (obj->head == obj->k) {
        obj->head = 0;
    }
    mutex_unlock(&obj->lock);
    return 0;
}

static int sipa_tuning_write(void __user * arg, sipa_sync_t *pdata)
{
    uint8_t data[DATA_MAX_LEN];
    uint32_t len;
    struct dev_comm_data *msg = NULL;

    mutex_lock(&pdata->lock);
    if (copy_from_user(data, arg, sizeof(dev_comm_data_t))) {
        mutex_unlock(&pdata->lock);
        pr_err("[ err] %s: copy_from_user failed \n", __func__);
        return -EFAULT;
    }

    msg = (struct dev_comm_data *)data;
    len = DEV_COMM_DATA_LEN(msg);
    if (myCircularQueueEnQueue(pdata, arg, len)) {
        pr_err("[ err] %s: enqueue fail\n", __func__);
        mutex_unlock(&pdata->lock);
        return -EFAULT;
    }
    wake_up_interruptible(&pdata->wq);
    mutex_unlock(&pdata->lock);
    pr_info("[ info] %s: datalen:%d payload len:%d\n", __func__, len, msg->payload_size);
    return 0;
}

static int sipa_tuning_read(void __user *arg, sipa_sync_t *pdata)
{
    int ret = 0;
    ret = wait_event_interruptible(pdata->wq, pdata->q[pdata->head].flag);
    if (ret) {
        pr_err("[ err] %s: wait_event return\n", __func__);
        return -ERESTART; 
    }

    if (myCircularQueueDeQueue(arg, pdata)) {
        pr_err("[ err] %s: dequeue fail\n", __func__);
        return -EFAULT;
    } 
    return 0;
}

static int sipa_tuning_read_unblock(void __user *arg, sipa_sync_t *pdata)
{
    int cnt = 0;

    while(pdata->q[pdata->head].flag == false) {
        cnt++;
        usleep_range(1000, 2000); 
        if (cnt == 300) {
            pr_err("[  err] %s: wait reply event timeout !! \r\n",
				 __func__);
            return -1;
        }
    }

    if (myCircularQueueDeQueue(arg, pdata)) {
        return -EFAULT;
    }  
    return 0;
}

static long sipa_tuning_comm_ioctl(unsigned int cmd, unsigned long arg, sipa_sync_t *up, sipa_sync_t *down)
{
    int ret = 0;

    switch (cmd) {
        case SIPA_TUNING_CTRL_WR_UP: {
                pr_info("[ info] %s: up write cmd\n", __func__);
                ret = sipa_tuning_write((void __user *)arg, up);
            }
            break;
        case SIPA_TUNING_CTRL_RD_UP: {
                ret = sipa_tuning_read((void __user *)arg, up);
                pr_info("[ info] %s: up read cmd, ret:%d \n", __func__, ret);
            }
            break;
        case SIPA_TUNING_CTRL_WR_DOWN: {
                pr_info("[ info] %s: down write cmd\n", __func__);
                ret = sipa_tuning_write((void __user *)arg, down);
            }
            break;
        case SIPA_TUNING_CTRL_RD_DOWN: {
                ret = sipa_tuning_read_unblock((void __user *)arg, down);
                pr_info("[ info] %s: down read cmd, ret:%d \n", __func__, ret );
            }
            break;
        default: {
            pr_info("[ info] %s: unsuport cmd:0x%x\n", __func__, cmd);
            ret = -EFAULT;
            break;
        }
    }

    return ret;
}

#else
/*
 up:     pc/app -> kernel -> dsp
 down:   dsp -> kernel -> pc/app
*/

static int (*sipa_cali_set_smartpa_algo)(char *buffer, int16_t size, bool isSetcal) = NULL;
static int (*sipa_cali_get_smartpa_algo)(char *buffer, int16_t buffer_size, int16_t *date_length) = NULL;

void sipa_register_algo_ops(
	int (*set_func)(char *buffer, int16_t size, bool isSetcal),
	int (*get_func)(char *buffer, int16_t buffer_size, int16_t *date_length)
)
{
	if (set_func == NULL || get_func == NULL) {
		pr_err("[ err] %s: set_func or get_func is NULL\n", __func__);
		return;
	}
	sipa_cali_set_smartpa_algo = set_func;
	sipa_cali_get_smartpa_algo = get_func;
}
EXPORT_SYMBOL(sipa_register_algo_ops);

static int sipa_tuning_write_to_dsp(void __user * arg)
{
	uint8_t data[DATA_MAX_LEN];
	int16_t len;
	struct dev_comm_data *msg = NULL;

	if (!sipa_cali_set_smartpa_algo) {
		pr_err("[ err] %s: algo ops not registered\n", __func__);
		return -ENODEV;
	}

	memset(data, 0, sizeof(data));

	if (copy_from_user(data, arg, sizeof(dev_comm_data_t))) {
		pr_err("[ err] %s: copy_from_user failed \n", __func__);
		return -EFAULT;
	}

	msg = (struct dev_comm_data *)data;
	len = DEV_COMM_DATA_LEN(msg);

	if (len > DATA_MAX_LEN || len < sizeof(dev_comm_data_t)) {
		pr_err("[ err] %s: invalid payload size %d\n", __func__, msg->payload_size);
		return -EINVAL;
	}

	if (copy_from_user(data, arg, len)) {
		pr_err("[ err] %s: copy_from_user failed \n", __func__);
		return -EFAULT;
	}

	if (sipa_cali_set_smartpa_algo(data, len, false)) {
		pr_err("[ err] %s: send param to adsp 0x%X fail\n", __func__, msg->param_id);
		return -EFAULT;
	}

	pr_info("[ info] %s: datalen:%d payload len:%d\n", __func__, len, msg->payload_size);
	return 0;
}

static int sipa_tuning_write_to_dsp_true(void __user * arg)
{
	uint8_t data[DATA_MAX_LEN];
	int16_t len;
	struct dev_comm_data *msg = NULL;

	if (!sipa_cali_set_smartpa_algo) {
		pr_err("[ err] %s: algo ops not registered\n", __func__);
		return -ENODEV;
	}

	memset(data, 0, sizeof(data));

	if (copy_from_user(data, arg, sizeof(dev_comm_data_t))) {
		pr_err("[ err] %s: copy_from_user failed \n", __func__);
		return -EFAULT;
	}

	msg = (struct dev_comm_data *)data;
	len = DEV_COMM_DATA_LEN(msg);

	if (len > DATA_MAX_LEN || len < sizeof(dev_comm_data_t)) {
		pr_err("[ err] %s: invalid payload size %d\n", __func__, msg->payload_size);
		return -EINVAL;
	}

	if (copy_from_user(data, arg, len)) {
		pr_err("[ err] %s: copy_from_user failed \n", __func__);
		return -EFAULT;
	}

	if (sipa_cali_set_smartpa_algo(data, len, true)) {
		pr_err("[ err] %s: send param to adsp 0x%X fail\n", __func__, msg->param_id);
		return -EFAULT;
	}

	pr_info("[ info] %s: datalen:%d payload len:%d\n", __func__, len, msg->payload_size);
	return 0;
}

static int sipa_tuning_read_from_dsp(void __user * arg)
{
	int16_t len;
	uint8_t data[DATA_MAX_LEN];
	int16_t DataLength = 0;
	struct dev_comm_data *msg = NULL;

	if (!sipa_cali_set_smartpa_algo || !sipa_cali_get_smartpa_algo) {
		pr_err("[ err] %s: algo ops not registered\n", __func__);
		return -ENODEV;
	}

	memset(data, 0, sizeof(data));

	if (copy_from_user(data, arg, sizeof(dev_comm_data_t))) {
		pr_err("[ err] %s: copy_from_user failed \n", __func__);
		return -EFAULT;
	}

	msg = (struct dev_comm_data *)data;
	len = DEV_COMM_DATA_LEN(msg);

	if (len > DATA_MAX_LEN || len < sizeof(dev_comm_data_t)) {
		pr_err("[ err] %s: invalid payload size %d\n", __func__, msg->payload_size);
		return -EINVAL;
	}

	// if (copy_from_user(data, arg, len)) {
	// 	pr_err("[ err] %s: copy_from_user failed \n", __func__);
	// 	return -EFAULT;
	// }

	// if (sipa_cali_set_smartpa_algo(data, len, false)) {
	// 	pr_err("[ err] %s: send param to adsp 0x%X fail\n", __func__, msg->param_id);
	// 	return -EFAULT;
	// }

	if (sipa_cali_get_smartpa_algo(data, len, &DataLength)) {
		pr_err("[ err] %s: sipa_cali_get_smartpa_algo failed \n", __func__);
		return -EFAULT;
	}

	if (DataLength > DATA_MAX_LEN || DataLength <= 0) {
		pr_err("[ err] %s: invalid DataLength %d\n", __func__, DataLength);
		return -EFAULT;
	}

	if (copy_to_user(arg, data, DataLength)) {
		pr_err("[ err] %s: copy_to_user failed \n", __func__);
		return -EFAULT;
	}
	pr_info("[ info] %s: len:%d DataLength:%d\n", __func__, len, DataLength);
	return 0;
}

static int sipa_tuning_read_from_dsp_true(void __user * arg)
{
	int16_t len;
	uint8_t data[DATA_MAX_LEN];
	int16_t DataLength = 0;
	struct dev_comm_data *msg = NULL;

	if (!sipa_cali_set_smartpa_algo || !sipa_cali_get_smartpa_algo) {
		pr_err("[ err] %s: algo ops not registered\n", __func__);
		return -ENODEV;
	}

	memset(data, 0, sizeof(data));

	if (copy_from_user(data, arg, sizeof(dev_comm_data_t))) {
		pr_err("[ err] %s: copy_from_user failed \n", __func__);
		return -EFAULT;
	}

	msg = (struct dev_comm_data *)data;
	len = DEV_COMM_DATA_LEN(msg);

	if (len > DATA_MAX_LEN || len < sizeof(dev_comm_data_t)) {
		pr_err("[ err] %s: invalid payload size %d\n", __func__, msg->payload_size);
		return -EINVAL;
	}

	if (copy_from_user(data, arg, len)) {
		pr_err("[ err] %s: copy_from_user failed \n", __func__);
		return -EFAULT;
	}

	if (sipa_cali_set_smartpa_algo(data, len, true)) {
		pr_err("[ err] %s: send param to adsp 0x%X fail\n", __func__, msg->param_id);
		return -EFAULT;
	}

	if (sipa_cali_get_smartpa_algo(data, len, &DataLength)) {
		pr_err("[ err] %s: sipa_cali_get_smartpa_algo failed \n", __func__);
		return -EFAULT;
	}

	if (DataLength > DATA_MAX_LEN || DataLength <= 0) {
		pr_err("[ err] %s: invalid DataLength %d\n", __func__, DataLength);
		return -EFAULT;
	}

	if (copy_to_user(arg, data, DataLength)) {
		pr_err("[ err] %s: copy_to_user failed \n", __func__);
		return -EFAULT;
	}
	pr_info("[ info] %s: len:%d DataLength:%d\n", __func__, len, DataLength);
	return 0;
}

static long sipa_tuning_comm_ioctl(unsigned int cmd, unsigned long arg)
{
	int ret = 0;

	pr_info("[ info] %s: enter cmd:0x%x\n", __func__, cmd);
	switch (cmd) {
	case SIPA_TUNING_CTRL_WR_UP: {
		ret = sipa_tuning_write_to_dsp((void __user *)arg);
		pr_info("[ info] %s: up write cmd, ret:%d \n", __func__, ret );
	}
	break;

	case SIPA_TUNING_CTRL_RD_DOWN: {
		ret = sipa_tuning_read_from_dsp((void __user *)arg);
		pr_info("[ info] %s: down read cmd, ret:%d \n", __func__, ret );
	}
	break;

	case SIPA_TUNING_CTRL_WR_DOWN: {
		ret = sipa_tuning_write_to_dsp_true((void __user *)arg);
        pr_info("[ info] %s: down write cmd, ret:%d \n", __func__, ret );
	}
	break;

	case SIPA_TUNING_CTRL_RD_UP: {
		ret = sipa_tuning_read_from_dsp_true((void __user *)arg);
        pr_info("[ info] %s: up read cmd, ret:%d \n", __func__, ret );
	}
	break;

	default: {
		pr_info("[ info] %s: unsuport cmd:0x%x\n", __func__, cmd);
		ret = -EFAULT;
		break;
	}
	}

	return ret;
}
#endif
static long sipa_tuning_cmd_unlocked_ioctl(struct file *fp,
	unsigned int cmd, unsigned long arg)
{
    sipa_turning_t *priv = g_sipa_turning;
#if 0
    scene_data_t scene_data;
    box_name_t fwname;
    char *pstr = NULL;
#endif
    int ret = 0;

    pr_info("[ info] %s: enter cmd:0x%x\n", __func__, cmd);
    switch (cmd) {
        case SIPA_TUNING_CTRL_WR_UP:
        case SIPA_TUNING_CTRL_RD_UP:
        case SIPA_TUNING_CTRL_WR_DOWN:
        case SIPA_TUNING_CTRL_RD_DOWN: {
#ifndef SIPA_TUNING_USE_KERNEL_IF
            ret = sipa_tuning_comm_ioctl(cmd, arg, &(priv->cmdup), &(priv->cmddown));
#else
			mutex_lock(&priv->lock);
			ret = sipa_tuning_comm_ioctl(cmd, arg);
			mutex_unlock(&priv->lock);
#endif
            break;
        }
        default: {
            pr_err("%s: not support ioctl:0x%x\n", __func__, cmd);
            break;
        }
    }
    return ret;
}

struct file_operations sipa_turning_cmd_fops = {
    .owner = THIS_MODULE,
	.unlocked_ioctl = sipa_tuning_cmd_unlocked_ioctl,
	.compat_ioctl = sipa_tuning_cmd_unlocked_ioctl,
};

static int sipa_tuning_tool_open(struct inode *inode, struct file *fp)
{
#ifndef SIPA_TUNING_USE_KERNEL_IF
    sipa_turning_t *priv = g_sipa_turning;
    myCircularQueueCreate(&priv->toolup);
    myCircularQueueCreate(&priv->tooldown);
    myCircularQueueCreate(&priv->cmdup);
    myCircularQueueCreate(&priv->cmddown);
#endif
	pr_info("[ info] %s: run !! \r\n", __func__);
	return 0 ;
}

static long sipa_tuning_tool_unlocked_ioctl(struct file *fp,
	unsigned int cmd, unsigned long arg)
{
    sipa_turning_t *priv = g_sipa_turning;
    int ret = 0;

	pr_info("[ info] %s: enter cmd:0x%x\n", __func__, cmd);
#ifndef SIPA_TUNING_USE_KERNEL_IF
    return sipa_tuning_comm_ioctl(cmd, arg, &(priv->toolup), &(priv->tooldown));
#else
	mutex_lock(&priv->lock);
	ret = sipa_tuning_comm_ioctl(cmd, arg);
	mutex_unlock(&priv->lock);
	return ret;
#endif
}

struct file_operations sipa_turning_tool_fops = {
    .owner = THIS_MODULE,
    .open  = sipa_tuning_tool_open,
	.unlocked_ioctl = sipa_tuning_tool_unlocked_ioctl,
	.compat_ioctl = sipa_tuning_tool_unlocked_ioctl,
};
