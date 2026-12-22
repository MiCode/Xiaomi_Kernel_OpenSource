// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <pmodel_priv.h>
#include <pmodel_rpc.h>

#include <linux/slab.h>
#include <linux/dma-mapping.h>
#include <soc/xring/xring_smmu_wrapper.h>

#define to_pmodel_data(dev) container_of(dev, struct pmodel_data, pmodel_ctrl)

#define PMODEL_USER_MAP_MAX		(16 * 1024 * 1024)

static struct pmodel_ctrl_device *g_pmodel_ctrl_dev;

/* ------------------- pmodel_ctrl ioctl cmd ------------------- */
#ifdef CONFIG_XRING_PMODEL_DEBUG
#define PMODEL_CTRL_DPM_CFG		_IOW('K', 0x01, int) //dpm config
#define PMODEL_CTRL_DPM_STATE		_IOR('K', 0x02, int) //dpm pending state
#define PMODEL_CTRL_OFFLINE_CFG		_IOW('K', 0x03, int) //pmodel offline config
#define PMODEL_CTRL_SWITCH_OFFLINE	_IOWR('K', 0x04, int) //swicth to offline mode
#define PMODEL_CTRL_SWITCH_ONLINE	_IOWR('K', 0x05, int) //swicth to online mode

struct dpm_per_ch_cfg {
	uint32_t ch;
	uint32_t power_mode;
	uint32_t acc_mode;
	uint32_t samp_mode;
	uint32_t samp_times;
	uint32_t samp_duty;
};

struct pmodel_ioctl_dpm_cfg {
	char dpm_name[32];
	uint32_t dpm_ch_num;
	struct dpm_per_ch_cfg cfgs[];
};

static void __pmodel_dpm_cfg(struct pmodel_data *pmodel, struct dpm_per_ch_cfg *cfg, uint32_t ch)
{

}

static int __pmodel_smmu_set_poweroff(struct pmodel_ctrl_device *ctrl_dev)
{
	int ret;

	ret = xring_smmu_tbu_ctrl(&ctrl_dev->dev, "peri_smmu_tbu1", XRING_SMMU_TBU_POWER_OFF);
	if (ret < 0)
		pr_err("disable smmu tbu fail\n");

	ret = xring_smmu_tcu_ctrl(&ctrl_dev->dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret < 0)
		pr_err("disable smmu tcu fail\n");

	return ret;
}

static int __pmodel_smmu_set_poweron(struct pmodel_ctrl_device *ctrl_dev)
{
	int ret;

	ret = xring_smmu_tcu_ctrl(&ctrl_dev->dev, XRING_SMMU_TCU_POWER_ON);
	if (ret < 0) {
		pr_err("enable smmu tcu fail\n");
		return ret;
	}

	ret = xring_smmu_tbu_ctrl(&ctrl_dev->dev, "peri_smmu_tbu1", XRING_SMMU_TBU_POWER_ON);
	if (ret < 0) {
		pr_err("enable smmu tbu fail\n");
		goto tcu_power_down;
	}

	return 0;

tcu_power_down:
	ret = xring_smmu_tcu_ctrl(&ctrl_dev->dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret < 0)
		pr_err("disable smmu tcu fail\n");

	return ret;
}

static int __pmodel_switch_online(struct pmodel_data *pmodel)
{
	int ret = 0;
	struct pmodel_ctrl_device *ctrl_dev = &pmodel->pmodel_ctrl;
	struct pmhub_dev *pmhub = &pmodel->pmhub;

	mutex_lock(&ctrl_dev->mode_sw_lock);
	if (ctrl_dev->offline_mode == 0)
		goto fail;

	ret = pmodel_rpc_pmhub_offline_cfg(pmhub, 0);
	if (ret) {
		pr_err("pmodel switch online failed\n");
		goto fail;
	}

	ret = pmodel_rpc_req_pmhub_restart(pmhub);
	if (ret) {
		pr_err("pmodel restart online failed\n");
		goto fail;
	}

	ret = __pmodel_smmu_set_poweroff(ctrl_dev);
	if (ret) {
		pr_err("pmodel set smmu poweroff failed\n");
		goto fail;
	}

	dma_free_coherent(&ctrl_dev->dev, ctrl_dev->size, ctrl_dev->va, ctrl_dev->pa);
	ctrl_dev->va = NULL;
	ctrl_dev->pa = 0;
	ctrl_dev->size = 0;
	ctrl_dev->offline_mode = 0;

	mutex_unlock(&ctrl_dev->mode_sw_lock);

	return 0;

fail:
	mutex_unlock(&ctrl_dev->mode_sw_lock);
	return ret;
}

static int __pmodel_switch_offline(struct pmodel_data *pmodel, uint64_t offline_mask, uint64_t map_size)
{
	int ret;
	struct pmodel_ctrl_device *ctrl_dev = &pmodel->pmodel_ctrl;
	struct pmhub_dev *pmhub = &pmodel->pmhub;

	if (map_size > PMODEL_USER_MAP_MAX || offline_mask == 0UL)
		return -EINVAL;

	mutex_lock(&ctrl_dev->mode_sw_lock);

	/* alloc coherent memory for user space mapping */
	ctrl_dev->size = PAGE_ALIGN(map_size);
	ctrl_dev->va = dma_alloc_coherent(&ctrl_dev->dev, ctrl_dev->size, &ctrl_dev->pa, GFP_KERNEL);
	if (!ctrl_dev->va) {
		pr_err("alloc coherent memory failed\n");
		ctrl_dev->size = 0;
		mutex_unlock(&ctrl_dev->mode_sw_lock);
		return -ENOMEM;
	}

	if (ctrl_dev->offline_mode == 0) {
		ret = __pmodel_smmu_set_poweron(ctrl_dev);
		if (ret)
			goto fail;
	}

	ret = pmodel_rpc_pmhub_io_cfg(pmhub, ctrl_dev->pa, ctrl_dev->size);
	if (ret) {
		pr_err("pmodel config io failed\n");
		goto fail;
	}

	ret = pmodel_rpc_pmhub_offline_cfg(pmhub, offline_mask);
	if (ret) {
		pr_err("pmodel switch online failed\n");
		goto fail;
	}

	ret = pmodel_rpc_req_pmhub_restart(pmhub);
	if (ret) {
		pr_err("pmodel restart online failed\n");
		goto fail;
	}

	ctrl_dev->offline_mode = 1;
	mutex_unlock(&ctrl_dev->mode_sw_lock);
	return 0;

fail:
	dma_free_coherent(&ctrl_dev->dev, ctrl_dev->size, ctrl_dev->va, ctrl_dev->pa);
	ctrl_dev->va = NULL;
	ctrl_dev->pa = 0;
	ctrl_dev->size = 0;
	ctrl_dev->offline_mode = 0;
	mutex_unlock(&ctrl_dev->mode_sw_lock);
	return ret;
}

/* ------------------------------------ pmodel_ctrl device ops ------------------------------------ */
static int pmodel_ctrl_open(struct inode *inode, struct file *file)
{
	file->private_data = g_pmodel_ctrl_dev;
	return 0;
}

static int pmodel_ctrl_release(struct inode *inode, struct file *file)
{
	return 0;
}

static int pmodel_ctrl_mmap(struct file *filp, struct vm_area_struct *vma)
{
	int ret = 0;
	struct pmodel_ctrl_device *ctrl_dev = filp->private_data;
	size_t size = vma->vm_end - vma->vm_start;

	/* mmap is allowed only when offline, however, if ctrl_device is switched to online after mmap,
	 * the mapping is still valid, which is not safe. It might not be a critical problem, because
	 * the dma coherent physical address is read-only.
	 */
	mutex_lock(&ctrl_dev->mode_sw_lock);
	if (!(ctrl_dev->offline_mode) || (vma->vm_flags & VM_WRITE)) {
		ret = -EPERM;
		goto fail;
	}

	if (size > ctrl_dev->size) {
		ret = -EINVAL;
		goto fail;
	}

	vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);
	if (remap_pfn_range(vma, vma->vm_start, ctrl_dev->pa >> PAGE_SHIFT, size, vma->vm_page_prot)) {
		ret = -EAGAIN;
		goto fail;
	}

	mutex_unlock(&ctrl_dev->mode_sw_lock);
	return 0;

fail:
	mutex_unlock(&ctrl_dev->mode_sw_lock);
	return ret;
}

static long pmodel_ctrl_unlocked_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	char *input;
	int ret = 0;
	struct pmodel_ctrl_device *ctrl_dev = filp->private_data;
	struct pmodel_data *pmodel = to_pmodel_data(ctrl_dev);

	if (_IOC_TYPE(cmd) != 'K') {
		pr_err("invalid ioctl magic: 0x%x\n", _IOC_TYPE(cmd));
		return -ENOTTY;
	}

	input = kzalloc(PAGE_SIZE, GFP_KERNEL);
	if (!input)
		return -ENOMEM;

	switch (cmd) {
	case PMODEL_CTRL_SWITCH_ONLINE:
		if (__pmodel_switch_online(pmodel))
			goto err;
		break;

	case PMODEL_CTRL_SWITCH_OFFLINE: {
		uint64_t *offline_param = (uint64_t *)input;

		ret = copy_from_user((char *)offline_param, (char __user *)arg, sizeof(uint64_t) * 2);
		if (ret < 0)
			goto err;

		if (__pmodel_switch_offline(pmodel, *offline_param, *(offline_param + 1)))
			goto err;
		break;
	}

	case PMODEL_CTRL_DPM_CFG: {
		uint32_t dpm_ch;
		struct pmodel_ioctl_dpm_cfg *cfg = (struct pmodel_ioctl_dpm_cfg *)input;

		ret = copy_from_user((char *)cfg, (char __user *)arg, PAGE_SIZE);
		if (ret < 0)
			goto err;

		for (dpm_ch = 0; dpm_ch < cfg->dpm_ch_num; dpm_ch++)
			__pmodel_dpm_cfg(pmodel, &cfg->cfgs[dpm_ch], dpm_ch);

		break;
	}

	default:
		goto err;
	}

	kfree(input);
	return ret;

err:
	kfree(input);
	return -EINVAL;
}

static const struct file_operations pmodel_ctrl_fops = {
	.owner = THIS_MODULE,

	.open = pmodel_ctrl_open,
	.release = pmodel_ctrl_release,
	.unlocked_ioctl = pmodel_ctrl_unlocked_ioctl,
	.mmap = pmodel_ctrl_mmap,
};

static void pmodel_ctrl_dev_release(struct device *dev)
{

}

#endif /* CONFIG_XRING_PMODEL_DEBUG */

void pmodel_ctrl_device_register(struct pmodel_data *data)
{
#ifdef CONFIG_XRING_PMODEL_DEBUG
	int ret;
#endif

	struct pmodel_ctrl_device *ctrl_dev = &data->pmodel_ctrl;

#ifdef CONFIG_XRING_PMODEL_DEBUG
	ret = alloc_chrdev_region(&ctrl_dev->devno, 0, 1, "pmodel_ctrl");
	if (ret < 0) {
		pr_err("failed to alloc pmodel_ctrl chrdev region\n");
		return;
	}

	cdev_init(&ctrl_dev->cdev, &pmodel_ctrl_fops);
	ctrl_dev->cdev.owner = THIS_MODULE;
	ret = cdev_add(&ctrl_dev->cdev, ctrl_dev->devno, 1);
	if (ret < 0) {
		pr_err("failed to add pmodel_ctrl cdev\n");
		unregister_chrdev_region(ctrl_dev->devno, 1);
		return;
	}

	ctrl_dev->dev.parent = data->plat_dev;
	ctrl_dev->dev.class = data->class;
	ctrl_dev->dev.devt = ctrl_dev->devno;
	ctrl_dev->dev.coherent_dma_mask = data->plat_dev->coherent_dma_mask;
	ctrl_dev->dev.release = pmodel_ctrl_dev_release;
	dev_set_name(&ctrl_dev->dev, "pmodel_ctrl");
	ret = device_register(&ctrl_dev->dev);
	if (ret) {
		pr_err("failed to register pmodel_ctrl\n");
		cdev_del(&ctrl_dev->cdev);
		unregister_chrdev_region(ctrl_dev->devno, 1);
		return;
	}

	mutex_init(&ctrl_dev->mode_sw_lock);
#endif

	g_pmodel_ctrl_dev = ctrl_dev;
}

void pmodel_ctrl_device_unregister(struct pmodel_data *data)
{
	g_pmodel_ctrl_dev = NULL;
#ifdef CONFIG_XRING_PMODEL_DEBUG
	struct pmodel_ctrl_device *ctrl_dev = &data->pmodel_ctrl;

	cdev_del(&ctrl_dev->cdev);
	unregister_chrdev_region(ctrl_dev->devno, 1);
	device_unregister(&ctrl_dev->dev);
	mutex_destroy(&ctrl_dev->mode_sw_lock);
#endif
}

static struct pmodel_dpm_dev *pmodel_ctrl_get_dpm_dev(void)
{
	if (!g_pmodel_ctrl_dev) {
		pr_debug("pmodel: module not initialized\n");
		return NULL;
	}

	struct pmodel_data *pmodel = to_pmodel_data(g_pmodel_ctrl_dev);

	if (!pmodel || !pmodel->inited) {
		pr_debug("pmodel: not initialized\n");
		return NULL;
	}

	if (pmodel->dpm_num == 0) {
		pr_debug("pmodel: no DPM devices configured\n");
		return NULL;
	}

	return &pmodel->dpm_devices[0];
}

static int dpm_get_bw_soc_th(uint32_t var_type, void *result, uint32_t high_low_type, uint32_t gear_mask)
{
	struct pmodel_msg msg;
	union _cmd_param *para;
	struct pcd_req *pcd_info;
	int ret;
	struct pmodel_dpm_dev *dpm_dev;

	dpm_dev = pmodel_ctrl_get_dpm_dev();

	if (!dpm_dev || !result) {
		pr_err("pmodel: invalid get parameters\n");
		return -EINVAL;
	}

	pcd_info = (struct pcd_req *)msg.params;
	pcd_info->req_type = var_type;
	pcd_info->enable = high_low_type;
	pcd_info->mask = gear_mask;

	ret = pmodel_rpc_dpm_bw_cfg(dpm_dev, &msg, PMODEL_MSG_CMD_VAR_GET, PMODEL_MSG_VAR_PCD_SOC_BW);
	if (ret) {
		pr_err("pmodel_rpc_dpm_bw_cfg get failed: %d, type: %u\n", ret, var_type);
		return ret;
	}

	para = (union _cmd_param *)(msg.params);

	switch (var_type) {
	case PMODEL_MSG_VAR_SW_PTH_CFG:
		*(struct dpm_sw_pth_cfg *)result = para->sw_pth_cfg;
		break;
	case PMODEL_MSG_VAR_SW_POWER_LEVEL:
		*(struct dpm_sw_glv_cfg *)result = para->sw_glv_cfg;
		break;
	case PMODEL_MSG_VAR_SW_TOTPWR_TH:
		*(struct dpm_sw_totpwr_th *)result = para->totpwr_th;
		break;
	default:
		pr_err("pmodel: unknown get var_type: 0x%x\n", var_type);
		return -EINVAL;
	}
	return 0;
}

static int dpm_set_bw_soc_th(uint32_t var_type, unsigned int val, uint32_t high_low_type, uint32_t gear_mask)
{
	int ret;
	struct pmodel_msg msg;
	struct pcd_req *pcd_info;
	struct pmodel_dpm_dev *dpm_dev;

	dpm_dev = pmodel_ctrl_get_dpm_dev();

	if (!dpm_dev) {
		pr_err("pmodel: invalid set parameters\n");
		return -EINVAL;
	}

	pcd_info = (struct pcd_req *)msg.params;
	pcd_info->req_type = var_type;
	pcd_info->enable = high_low_type;
	pcd_info->mask = gear_mask;

	pcd_info->set_val0 = val;

	ret = pmodel_rpc_dpm_bw_cfg(dpm_dev, &msg, PMODEL_MSG_CMD_VAR_SET, PMODEL_MSG_VAR_PCD_SOC_BW);
	if (ret) {
		pr_err("pmodel_rpc_dpm_bw_cfg get failed: %d, type: %u\n", ret, var_type);
		return ret;
	}

	return 0;
}

int pmodel_get_dpm_sw_pth_cfg(struct dpm_sw_pth_cfg *pth_cfg)
{
	if (!pth_cfg) {
		pr_err("pmodel: pth_cfg is NULL\n");
		return -EINVAL;
	}
	return dpm_get_bw_soc_th(PMODEL_MSG_VAR_SW_PTH_CFG, pth_cfg, 0, 0);
}
EXPORT_SYMBOL(pmodel_get_dpm_sw_pth_cfg);

int pmodel_get_dpm_sw_glv_cfg(struct dpm_sw_glv_cfg *glv_cfg)
{
	if (!glv_cfg) {
		pr_err("pmodel: glv_cfg is NULL\n");
		return -EINVAL;
	}
	return dpm_get_bw_soc_th(PMODEL_MSG_VAR_SW_POWER_LEVEL, glv_cfg, 0, 0);
}
EXPORT_SYMBOL(pmodel_get_dpm_sw_glv_cfg);

int pmodel_get_dpm_soc_pcd_cfg(int high_low_type, int gear_mask, struct dpm_sw_totpwr_th *totpwr_th)
{
	if (!totpwr_th) {
		pr_err("pmodel: totpwr_th is NULL\n");
		return -EINVAL;
	}
	return dpm_get_bw_soc_th(PMODEL_MSG_VAR_SW_TOTPWR_TH, totpwr_th, high_low_type, gear_mask);
}
EXPORT_SYMBOL(pmodel_get_dpm_soc_pcd_cfg);

int pmodel_set_dpm_sw_pth_cfg(int sw_mask, unsigned int val)
{
	return dpm_set_bw_soc_th(PMODEL_MSG_VAR_SW_PTH_CFG, val, 0, sw_mask);
}
EXPORT_SYMBOL(pmodel_set_dpm_sw_pth_cfg);

int pmodel_set_dpm_sw_glv_cfg(int sw_mask, unsigned int val)
{
	return dpm_set_bw_soc_th(PMODEL_MSG_VAR_SW_POWER_LEVEL, val, 0, sw_mask);
}
EXPORT_SYMBOL(pmodel_set_dpm_sw_glv_cfg);

int pmodel_set_dpm_sw_plmt(int sw_mask, unsigned int val)
{
	return dpm_set_bw_soc_th(PMODEL_MSG_VAR_SW_PLMT_CFG, val, 0, sw_mask);
}
EXPORT_SYMBOL(pmodel_set_dpm_sw_plmt);

int pmodel_set_dpm_sw_plmt_rsend(void)
{
	return dpm_set_bw_soc_th(PMODEL_MSG_VAR_SW_PLMT_RSEND, 0, 0, 0);
}
EXPORT_SYMBOL(pmodel_set_dpm_sw_plmt_rsend);

int pmodel_set_dpm_soc_pcd_cfg(int high_low_type, int gear_mask, unsigned int val)
{
	return dpm_set_bw_soc_th(PMODEL_MSG_VAR_SW_TOTPWR_TH, val, high_low_type, gear_mask);
}
EXPORT_SYMBOL(pmodel_set_dpm_soc_pcd_cfg);
