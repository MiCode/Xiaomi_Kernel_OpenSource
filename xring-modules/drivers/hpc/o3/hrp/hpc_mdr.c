// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2026 XiaoMi, Inc.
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
#include <linux/fs.h>
#include <linux/module.h>
#include <linux/uaccess.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <dt-bindings/xring/platform-specific/dfx_memory_layout.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include <soc/xring/xr_dmabuf_helper.h>
#include <soc/xring/dfx_switch.h>
#include "hpc_internal.h"

struct irq_num_record {
	int wdt0;
	int sysrst;
};

static char LOG_DROP_PATH[128];
static struct irq_num_record irq_record = {0};
static atomic_t npu_if_exception = ATOMIC_INIT(0);
static struct delayed_work excp_wake_dwork;
static struct hpc_device *excp_wake_hdev;
static struct mdr_exception_info_s g_hexp[3] = {
	[0] = {
		.e_modid            = (u32)MODID_NPU_WDT0_EXCEPTION,
		.e_modid_end        = (u32)MODID_NPU_WDT0_EXCEPTION,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_WAIT,
		.e_notify_core_mask = MDR_NPU,
		.e_reset_core_mask  = MDR_NPU,
		.e_from_core        = MDR_NPU,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = NPU_S_EXCEPTION,
		.e_exce_subtype     = NPU_S_WDT0,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "NPU",
		.e_desc             = "NPU wdt0 exception",
	},
	[1] = {
		.e_modid            = (u32)MODID_NPU_SYSRST_EXCEPTION,
		.e_modid_end        = (u32)MODID_NPU_SYSRST_EXCEPTION,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_WAIT,
		.e_notify_core_mask = MDR_NPU,
		.e_reset_core_mask  = MDR_NPU,
		.e_from_core        = MDR_NPU,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = NPU_S_EXCEPTION,
		.e_exce_subtype     = NPU_S_SYSRST,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "NPU",
		.e_desc             = "NPU sysrst exception",
	},
	[2] = {
		.e_modid            = (u32)MODID_NPU_LOCKUP_EXCEPTION,
		.e_modid_end        = (u32)MODID_NPU_LOCKUP_EXCEPTION,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = 0,
		.e_reset_core_mask  = 0,
		.e_from_core        = MDR_NPU,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = NPU_S_EXCEPTION,
		.e_exce_subtype     = NPU_S_LOCKUP,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "NPU",
		.e_desc             = "NPU error dump",
	},
};

static void set_npu_excp_true(void)
{
	atomic_set(&npu_if_exception, 1);
}

static void set_npu_excp_false(void)
{
	atomic_set(&npu_if_exception, 0);
}

static void excp_wake_work_func(struct work_struct *work)
{
}

static void hmdr_wake_waiters_on_excp(void)
{
	schedule_delayed_work(&excp_wake_dwork, msecs_to_jiffies(10));
}

static int hmdr_mem_init(struct hpc_mdr_device *hmdev)
{
	int ret = 0;
	struct hpc_device *hdev = hmdev->hdev;
	struct hpc_mem_info *mem;
	struct hpc_log_info *log_info;
	void *p_log_header_addr;

	mem = &hdev->hbm[HBM_HMDR_TYPE];
	mem->pa = DFX_MEM_NPU_ADDR;
	mem->size = DFX_MEM_NPU_SIZE;
	mem->va = mdr_map(mem->pa, mem->size);
#ifndef CONFIG_XRING_HPC_BYPASS_SMMU_TBU
	ret = hpc_boot_mem_map(hdev, mem, IOMMU_READ | IOMMU_WRITE);
	if (ret != 0) {
		hpcerr("iommu map for hpc mdr mem failed\n");
		mdr_unmap(mem->va);
		return ret;
	}
#else
	mem->da = mem->pa;
#endif
	hmdev->mdr_retinfo.log_addr = mem->pa;
	hmdev->mdr_retinfo.log_len = mem->size;

	log_info = &hmdev->g_hli;
	log_info->writep = 0;
	log_info->readp = 0;

	mem = &hdev->hbm[HBM_RS_TYPE];
	p_log_header_addr = (void *)((u64)mem->va + 0x400UL);
	hdev->hmdev->p_hli = (struct hpc_log_info *)p_log_header_addr;

	hdev->hmdev->g_hli.hmdr_enable = HMDR_NV_ENABLE;
	hdev->hmdev->g_hli.log_level = MCU_LOG_LEVEL_INFO;
	hdev->hmdev->g_hli.log_drop = HMDR_NORM_LOG_DROP;
	hdev->hmdev->g_hli.dump_level = 0;
	if (is_switch_on(SWITCH_NPU_WDT)) {
		hdev->hmdev->g_hli.wdt_enable = HMDR_NV_ENABLE;
	} else {
		hdev->hmdev->g_hli.wdt_enable = HMDR_NV_DISENABLE;
	}

	memcpy(hdev->hmdev->p_hli, &hdev->hmdev->g_hli, sizeof(struct hpc_log_info));
	return ret;
}

static void hmdr_mem_deinit(struct hpc_mdr_device *hmdev)
{
	struct hpc_mem_info *mem;
	struct hpc_device *hdev = hmdev->hdev;

	mem = &hdev->hbm[HBM_HMDR_TYPE];
#ifndef CONFIG_XRING_HPC_BYPASS_SMMU_TBU
	size_t unmapped_size;

	unmapped_size = hpc_boot_mem_unmap(hdev, mem);
	if (unmapped_size != mem->size)
		hpcerr("iommu unmap hdev mdr mem failed, unmapped_size 0x%lx, size 0x%x\n",
				unmapped_size, mem->size);
#endif
	mdr_unmap(mem->va);
	if (hdev->hmdev) {
		hdev->hmdev->g_hli.writep = hdev->hmdev->p_hli->writep;
		hdev->hmdev->p_hli = NULL;
	}
}

static inline void hmdr_npu_disable_irq(void)
{
	disable_irq_nosync(irq_record.sysrst);
	disable_irq_nosync(irq_record.wdt0);
}

static inline void hmdr_npu_enable_irq(void)
{
	enable_irq(irq_record.sysrst);
	enable_irq(irq_record.wdt0);
}

static void hmdr_npu_dump(u32 modid, u32 etype, u64 coreid, char *log_path,
				pfn_cb_dump_done pfn_cb, void *data)
{
	struct hpc_mdr_device *hmdev = NULL;

	if (modid == MODID_NPU_LOCKUP_EXCEPTION)
		return;

	strncpy(LOG_DROP_PATH, log_path, 128 - 1);
	LOG_DROP_PATH[128 - 1] = '\0';
	hmdev = (struct hpc_mdr_device *)data;
	if (!hmdev) {
		hpcerr("get hmdr dev failed, modid 0x%x\n", modid);
		return;
	}

	kill_fasync(&hmdev->fasync_q, SIGRTMAX, POLL_IN);

}

static void hmdr_npu_reset(u32 modid, u32 etype, u64 coreid, void *data)
{
	if (modid == MODID_NPU_LOCKUP_EXCEPTION)
		return;

	if (!(modid == MODID_NPU_SYSRST_EXCEPTION || modid == MODID_NPU_WDT0_EXCEPTION)) {
		hpcerr("modid 0x%x is not npu reset\n", modid);
		return;
	}

}

static int hpc_register_mdr(struct hpc_mdr_device *hmdev)
{
	int ret;
	int i;

	hmdev->mdr_npu_ops.ops_dump = hmdr_npu_dump;
	hmdev->mdr_npu_ops.ops_reset = hmdr_npu_reset;
	hmdev->mdr_npu_ops.ops_data = hmdev;

	for (i = 0; i < 3; i++) {
		ret = mdr_register_exception(&g_hexp[i]);
		if (ret == 0) {
			hpcerr("exception %d register fail, ret %d.\n", i, ret);
			return ret;
		}
	}

	ret = mdr_register_module_ops(MDR_NPU, &hmdev->mdr_npu_ops, &hmdev->mdr_retinfo);
	if (ret < 0) {
		hpcerr("module register fail, ret %d.\n", ret);
		ret = 0;
	}

	return ret;
}

static int hpc_unregister_mdr(struct hpc_mdr_device *hmdev)
{
	int ret;
	int i;

	for (i = 0; i < 3; i++) {
		ret = mdr_unregister_exception(g_hexp[i].e_modid);
		if (ret != 0)
			hpcerr("exception %d unregister fail, ret %d.\n", i, ret);
	}

	ret = mdr_unregister_module_ops(MDR_NPU);
	if (ret < 0) {
		hpcerr("mdr npu module unregister fail, ret %d.\n", ret);
		ret = 0;
	}

	hmdev->mdr_npu_ops.ops_dump = NULL;
	hmdev->mdr_npu_ops.ops_reset = NULL;
	hmdev->mdr_npu_ops.ops_data = NULL;

	return ret;
}

static irqreturn_t hpc_exception_isr(int irq, void *dev_id)
{
	struct hpc_mdr_device *hmdev = (struct hpc_mdr_device *)dev_id;
	struct hpc_device *hdev = hmdev->hdev;

	set_npu_excp_true();

	hmdr_npu_disable_irq();

	if (hdev_booted(hdev)) {
		if (hmdev->p_hli != NULL) {
			hmdev->g_hli.log_drop = hmdev->p_hli->log_drop;
			hmdev->g_hli.writep = hmdev->p_hli->writep;
		} else {
			hpcerr("hmdev->p_hli is NULL, happen error");
		}
	}

	if (irq == irq_record.wdt0) {
		mdr_system_error(MODID_NPU_WDT0_EXCEPTION, 0, 0);
	} else if (irq == irq_record.sysrst) {
		mdr_system_error(MODID_NPU_SYSRST_EXCEPTION, 0, 0);
	} else {
		hpcerr("Error: irq Value does not match any record.\n");
	}

	hmdr_wake_waiters_on_excp();

	return IRQ_HANDLED;
}

static int hpc_register_exception_irq(struct hpc_mdr_device *hmdev)
{
	int ret = 0;
	int irq_line;
	struct platform_device *pdev;
	struct device *dev;

	pdev = hmdev->hdev->pdev;
	dev = &pdev->dev;

	irq_line = platform_get_irq(pdev, 0);
	if (irq_line < 0) {
		dev_err(dev, "Failed to get wdt0 interrupt\n");
		return irq_line;
	}
	dev_info(dev, "wdt0_irq = %d\n", irq_line);
	irq_record.wdt0 = irq_line;
	ret = devm_request_irq(dev, irq_line, hpc_exception_isr, 0, "wdt0", hmdev);
	if (ret) {
		dev_err(dev, "Failed to request wdt0 interrupt\n");
		return ret;
	}

	irq_line = platform_get_irq(pdev, 1);
	if (irq_line < 0) {
		dev_err(dev, "Failed to get sysrst interrupt\n");
		return irq_line;
	}
	dev_info(dev, "sysrst_irq = %d\n", irq_line);
	irq_record.sysrst = irq_line;
	ret = devm_request_irq(dev, irq_line, hpc_exception_isr, 0, "sysrst", hmdev);
	if (ret) {
		dev_err(dev, "Failed to request sysrst interrupt\n");
		return ret;
	}

	return ret;
}

static int hpc_get_log_level(struct hpc_mdr_device *hmdev, unsigned long *log_level)
{
	struct hpc_log_info *log_info;
	struct hpc_device *hdev = NULL;

	if (!hmdev)
		goto out;
	hdev = hmdev->hdev;
	if (atomic_read(&hdev->power) == 0) {
		*log_level = hmdev->g_hli.log_level;
		goto out;
	}
	mutex_lock(&hdev->lock);
	log_info = hmdev->p_hli;
	*log_level = log_info->log_level;
	mutex_unlock(&hdev->lock);
out:
	return 0;
}

static int hpc_set_log_level(struct hpc_mdr_device *hmdev, unsigned long log_level)
{
	int ret = 0;
	struct hpc_device *hdev = NULL;
	struct notifier_send_msg msg;

	if (!hmdev)
		goto out;

	hmdev->g_hli.log_level = log_level;
	hmdev->p_hli->log_level = log_level;
	hdev = hmdev->hdev;
	if (atomic_read(&hdev->power) == 0)
		goto out;

	msg.event_msg.type = HE_LOG_LEVEL_SET;
	msg.event_msg.msg.hllm.log_level = log_level;
	ret = hpc_send_event(hdev, &msg);
	if (ret < 0) {
		hpcerr("hpc send event failed: %d\n", ret);
		return ret;
	}
out:
	return ret;
}

static int hpc_get_debugbus_dump_level(struct hpc_mdr_device *hmdev,
										enum hpc_npu_dump_level_e *dump_level)
{
	struct hpc_device *hdev;

	if (!hmdev)
		goto out;

	hdev = hmdev->hdev;
	if (atomic_read(&hdev->power) == 0) {
		*dump_level = hmdev->g_hli.dump_level;
		goto out;
	}

	mutex_lock(&hdev->lock);
	*dump_level = hmdev->p_hli->dump_level;
	mutex_unlock(&hdev->lock);

out:
	return 0;
}

static int hpc_set_debugbus_dump_level(struct hpc_mdr_device *hmdev,
										enum hpc_npu_dump_level_e dump_level)
{
	if (!hmdev)
		return -ENXIO;

	hmdev->g_hli.dump_level = dump_level;
	hmdev->p_hli->dump_level = dump_level;

	return 0;
}

static int hpc_flush_log_handler(void *arg, void *data)
{
	struct hpc_mdr_device *hmdev;

	hmdev = (struct hpc_mdr_device *)arg;

	if (hmdev->p_hli == NULL) {
		hpcerr("p_hli is NULL\n");
		return -ENODEV;
	}

	hmdev->g_hli.writep = hmdev->p_hli->writep;
	kill_fasync(&hmdev->fasync_q, SIGRTMAX, POLL_IN);
	return 0;
}

static ssize_t pressure_store(struct device *dev, struct device_attribute *attr, const char *buf,
								size_t count)
{
	unsigned long log_level;
	struct hpc_device *hdev = dev_get_drvdata(dev);
	struct hpc_mdr_device *hmdev;
	int ret;

	if (kstrtoul(buf, 0, &log_level))
		return -EAGAIN;

	if (log_level > 0xFFFFFFFF) {
		hpcerr("log_level is llegal para, %lu\n", log_level);
		return -EAGAIN;
	}

	hmdev = hdev->hmdev;
	ret = hpc_set_log_level(hmdev, log_level);
	if (ret < 0)
		hpcerr("hpc set log level fail\n");
	return count;
}

static ssize_t state_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	unsigned long log_level;
	struct hpc_device *hdev = dev_get_drvdata(dev);
	struct hpc_mdr_device *hmdev;
	int ret;

	hmdev = hdev->hmdev;
	ret = hpc_get_log_level(hmdev, &log_level);
	if (ret != 0)
		hpcerr("hpc set log level fail\n");

	return snprintf(buf, 8, "%lu\n", log_level);
}

static ssize_t set_dump_level_store(struct device *dev, struct device_attribute *attr,
									const char *buf, size_t count)
{
	unsigned long dump_level;
	struct hpc_device *hdev = dev_get_drvdata(dev);
	struct hpc_mdr_device *hmdev;
	int ret;

	if (kstrtoul(buf, 0, &dump_level))
		return -EAGAIN;

	if (dump_level > NPU_DEBUGBUS_DUMP_ALL) {
		hpcerr("dump_level is llegal para, %lu\n", dump_level);
		return -EAGAIN;
	}

	hmdev = hdev->hmdev;
	ret = hpc_set_debugbus_dump_level(hmdev, (enum hpc_npu_dump_level_e)dump_level);
	if (ret < 0)
		hpcerr("hpc set debugbus dump level fail\n");

	return count;
}

static ssize_t get_dump_level_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	enum hpc_npu_dump_level_e dump_level;
	struct hpc_device *hdev = dev_get_drvdata(dev);
	struct hpc_mdr_device *hmdev;
	int ret;

	hmdev = hdev->hmdev;
	ret = hpc_get_debugbus_dump_level(hmdev, &dump_level);
	if (ret != 0)
		hpcerr("hpc get dump level fail\n");

	return snprintf(buf, 8, "%lu\n", (unsigned long)dump_level);
}

static ssize_t flush_npu_log_store(struct device *dev, struct device_attribute *attr,
									const char *buf, size_t count)
{
	int ret;
	struct hpc_device *hdev = dev_get_drvdata(dev);
	struct hpc_mdr_device *hmdev;

	hmdev = hdev->hmdev;
	if (hmdev == NULL) {
		hpcerr("hpc get dump level fail\n");
		return -EINVAL;
	}

	ret = hpc_flush_log_handler(hmdev, NULL);
	if (ret < 0)
		hpcerr("hpc flush log fail\n");

	return count;
}

static DEVICE_ATTR_WO(pressure);
static DEVICE_ATTR_RO(state);
static DEVICE_ATTR_WO(set_dump_level);
static DEVICE_ATTR_RO(get_dump_level);
static DEVICE_ATTR_WO(flush_npu_log);

static struct attribute *hmdr_attributes[] = {
	&dev_attr_state.attr,
	&dev_attr_pressure.attr,
	&dev_attr_set_dump_level.attr,
	&dev_attr_get_dump_level.attr,
	&dev_attr_flush_npu_log.attr,
	NULL,
};

static const struct attribute_group hmdr_attr_group = {
	.name = "hmdr_debug",
	.attrs = hmdr_attributes,
};

static inline struct hpc_mdr_device *miscdev_to_hmdev(struct miscdevice *miscdev)
{
	return container_of(miscdev, struct hpc_mdr_device, miscdev);
}

static int hmdr_cdev_open(struct inode *inode, struct file *filp)
{
	struct hpc_mdr_device *hmdev = miscdev_to_hmdev(filp->private_data);

	filp->private_data = hmdev;
	return 0;
}

static ssize_t hmdr_cdev_read(struct file *filp,
		char __user *buf, size_t len, loff_t *pos)
{
	int ret = 0;

	return ret;
}

static ssize_t hmdr_cdev_write(struct file *filp,
		const char __user *buf, size_t len, loff_t *pos)
{
	int ret = 0;

	return ret;
}

static int hmdr_cdev_mmap(struct file *filp, struct vm_area_struct *vma)
{
	struct hpc_mdr_device *hmdev;
	struct mdr_register_module_result *mdr_retinfo;
	unsigned long size;
	unsigned long long pfn;
	int ret = 0;

	if (!filp->private_data) {
		hpcerr("filp->private_data is null");
		return -EPERM;
	}
	hmdev = filp->private_data;
	mdr_retinfo = &hmdev->mdr_retinfo;
	size = vma->vm_end - vma->vm_start;

	if ((vma->vm_pgoff + vma_pages(vma) > mdr_retinfo->log_len >> PAGE_SHIFT)
			|| (vma->vm_pgoff + vma_pages(vma) < vma->vm_pgoff)) {
		hpcerr("vma size is over hpc mdr size\n");
		return -EINVAL;
	}

	vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);
	pfn = (mdr_retinfo->log_addr >> PAGE_SHIFT) + vma->vm_pgoff;
	ret = remap_pfn_range(vma, vma->vm_start, pfn, size, vma->vm_page_prot);
	if (ret < 0) {
		hpcerr("remap_pfn_range fail, ret%d.\n", ret);
		return ret;
	}

	return 0;
}

static long hmdr_cdev_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	int ret = 0;
	unsigned long log_level = 0;
	unsigned long readp = 0;
	struct hpc_mdr_device *hmdev;
	struct hpc_device *hdev = NULL;
	struct mdr_register_module_result *mdr_retinfo;

	if (!filp->private_data) {
		hpcerr("filp->private_data is null");
		return -EPERM;
	}
	hmdev = filp->private_data;
	mdr_retinfo = &hmdev->mdr_retinfo;
	hdev = hmdev->hdev;

	switch (cmd) {
	case _IOWR('M', 1, unsigned long):
		if (copy_from_user(&log_level, (unsigned long __user *)arg, sizeof(unsigned long)))
			return -EFAULT;

		ret = hpc_set_log_level(hmdev, log_level);
		if (ret < 0)
			hpcerr("hpc set log level fail\n");

		break;
	case _IOWR('M', 3, struct hpc_log_info):
		if (hmdev->p_hli) {
			if (hmdev->g_hli.writep != hmdev->p_hli->writep)
				hmdev->g_hli.writep = hmdev->p_hli->writep;
		}
		if (copy_to_user((unsigned long __user *)arg, &hmdev->g_hli, sizeof(struct hpc_log_info))) {
			hpcerr("get hpc log info fail\n");
			return -EFAULT;
		}
		break;
	case _IOWR('M', 4, unsigned long):
		if (copy_from_user(&readp, (unsigned int __user *)arg, sizeof(unsigned long))) {
			hpcerr("hpc set log readp fail\n");
			return -EFAULT;
		}
		mutex_lock(&hdev->lock);
		hmdev->g_hli.readp = readp;
		if (hdev_booted(hdev)) {
			if (hmdev->p_hli)
				hmdev->p_hli->readp = readp;
		}
		mutex_unlock(&hdev->lock);
		break;
	case _IOWR('M', 5, unsigned long):
		if (copy_to_user((unsigned long __user *)arg, LOG_DROP_PATH, sizeof(LOG_DROP_PATH))) {
			hpcerr("get LOG_DROP_PATH fail\n");
			return -EFAULT;
		}
		break;
	default:
		return -ENOTTY;
	}

	return ret;
}

static int hmdr_cdev_fasync(int fd, struct file *filp, int mode)
{
	int ret = 0;
	struct hpc_mdr_device *hmdev;

	if (!filp->private_data) {
		hpcerr("filp->private_data is null");
		return -EPERM;
	}
	hmdev = filp->private_data;
	ret = fasync_helper(fd, filp, mode, &hmdev->fasync_q);
	return ret;
}

static int hmdr_cdev_release(struct inode *inode, struct file *filp)
{
	int ret = 0;

	filp->private_data = NULL;
	return ret;
}

static const struct file_operations hmdev_fops = {
	.owner = THIS_MODULE,
	.open = hmdr_cdev_open,
	.read = hmdr_cdev_read,
	.write = hmdr_cdev_write,
	.mmap = hmdr_cdev_mmap,
	.unlocked_ioctl = hmdr_cdev_ioctl,
	.compat_ioctl = compat_ptr_ioctl,
	.fasync = hmdr_cdev_fasync,
	.release = hmdr_cdev_release,
};

static int hmdr_miscdev_init(struct hpc_mdr_device *hmdev)
{
	struct miscdevice *miscdev = &hmdev->miscdev;
	int ret;

	miscdev->parent = &hmdev->hdev->pdev->dev;
	miscdev->minor = MISC_DYNAMIC_MINOR;
	miscdev->name = "hpc-mdr";
	miscdev->fops = &hmdev_fops;
	ret = misc_register(miscdev);
	if (ret != 0)
		hpcerr("register hpc mdr miscdev failed: %d\n", ret);

	return ret;
}

static void hmdr_miscdev_destroy(struct hpc_mdr_device *hmdev)
{
	misc_deregister(&hmdev->miscdev);
}

bool is_npu_excp_true(void)
{
	return atomic_read(&npu_if_exception) != 0;
}
EXPORT_SYMBOL_GPL(is_npu_excp_true);

static int hpc_mdr_dump_kick(void *arg, void *data)
{
	struct hpc_mdr_device *hmdev;

	hmdev = (struct hpc_mdr_device *)arg;
	if (hmdev == NULL) {
		hpcerr("hmdev is null");
		return -EINVAL;
	}
	mdr_system_error(MODID_NPU_LOCKUP_EXCEPTION, 0, 0);

	return 0;
}

int hmdr_init(struct hpc_device *hdev)
{
	int ret;
	struct hpc_mdr_device *hmdev = NULL;
	struct device *dev = &hdev->pdev->dev;

	hmdev = devm_kzalloc(dev, sizeof(*hmdev), GFP_KERNEL);
	if (!hmdev) {
		hpcerr("hpc mdr device zalloc failed\n");
		return -ENOMEM;
	}

	hmdev->hdev = hdev;
	hdev->hmdev = hmdev;

	excp_wake_hdev = hdev;
	INIT_DELAYED_WORK(&excp_wake_dwork, excp_wake_work_func);

	ret = hmdr_mem_init(hmdev);
	if (ret != 0) {
		hpcerr("mdr mem init failed: %d\n", ret);
		return ret;
	}

	ret = hmdr_miscdev_init(hmdev);
	if (ret != 0)
		return ret;

	ret = hpc_register_mdr(hmdev);
	if (ret != 0) {
		hpcerr("mdr register npu failed: %d\n", ret);
		hmdr_miscdev_destroy(hmdev);
		return ret;
	}

	ret = hpc_register_exception_irq(hmdev);
	if (ret != 0) {
		hpcerr("hmdr register exception isr failed: %d\n", ret);
		hmdr_miscdev_destroy(hmdev);
		return ret;
	}

	ret = hpc_event_notifier_register(hdev, HE_LOG_FLUSH, hmdev, hpc_flush_log_handler);
	if (ret != 0) {
		hpcerr("hpc notifier register log_flush failed: %d\n", ret);
		hmdr_miscdev_destroy(hmdev);
		return ret;
	}

	ret = hpc_event_notifier_register(hdev, HE_MDR_DUMP_KICK, hmdev, hpc_mdr_dump_kick);
	if (ret != 0) {
		hpcerr("hpc notifier register MDR_DUMP_KICK failed: %d\n", ret);
		hmdr_miscdev_destroy(hmdev);
		return ret;
	}

	ret = sysfs_create_group(&dev->kobj, &hmdr_attr_group);
	if (ret < 0)
		dev_err(dev, "attr group create failed\n");
	else
		dev_info(dev, "attr group create success!\n");

	return 0;
}

int hmdr_exit(struct hpc_device *hdev)
{
	struct hpc_mdr_device *hmdev = hdev->hmdev;
	struct device *dev = &hdev->pdev->dev;

	cancel_delayed_work_sync(&excp_wake_dwork);
	excp_wake_hdev = NULL;
	sysfs_remove_group(&dev->kobj, &hmdr_attr_group);
	hpc_event_notifier_unregister(hdev, HE_LOG_FLUSH);
	hpc_event_notifier_unregister(hdev, HE_MDR_DUMP_KICK);
	hpc_unregister_mdr(hmdev);
	hmdr_miscdev_destroy(hmdev);
	hmdr_mem_deinit(hmdev);
	hdev->hmdev = NULL;
	return 0;
}

void hmdr_status_clean(void)
{
	if (is_npu_excp_true()) {
		set_npu_excp_false();
		hmdr_npu_enable_irq();
	}
}
