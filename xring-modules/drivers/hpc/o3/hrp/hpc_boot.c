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
#include <linux/err.h>
#include <linux/kernel.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/mm.h>
#include <linux/firmware.h>
#include <linux/dma-mapping.h>
#include <linux/dma-heap.h>
#include <memory_layout.h>
#include "asm/memory.h"
#include "soc/xring/xring_smmu_wrapper.h"
#include <soc/xring/xr_dmabuf_helper.h>
#include "hpc_internal.h"
#include <soc/xring/dfx_switch.h>
#include <linux/hwspinlock.h>
#include "npu_usage_mutex.h"
#include <linux/of_platform.h>

const char *hbm_array_name[HBM_TYPE_MAX] = {
	[HBM_IMG_TYPE] = "imgmem",
	[HBM_RPC_TYPE] = "rpcmem",
	[HBM_RS_TYPE] = "rsmem",
	[HBM_RPB_TYPE] = "rpbmem",
	[HBM_HMDR_TYPE] = "hmdrmem",
};

static int hdev_ree_load_fw(struct hpc_device *hdev)
{
	struct device *dev = &hdev->pdev->dev;
	const struct firmware *firmware_p;
	struct hpc_mem_info *mem;
	int ret = 0;

	ret = request_firmware(&firmware_p, "npu_fw.bin", dev);
	if (ret < 0)
		return ret;

	mem = &hdev->hbm[HBM_IMG_TYPE];
	memset(mem->va, 0x0, mem->size);
	memcpy(mem->va, firmware_p->data, firmware_p->size);
	release_firmware(firmware_p);

	return ret;
}

static void hdev_img_mem_deinit(struct hpc_device *hdev)
{
	struct device *dev = &hdev->pdev->dev;
	struct hpc_mem_info *mem;

	mem = &hdev->hbm[HBM_IMG_TYPE];
#ifndef CONFIG_XRING_HPC_BYPASS_SMMU_TBU
	size_t unmapped_size;

	unmapped_size = hpc_boot_mem_unmap(hdev, mem);
	if (unmapped_size != mem->size)
		hpcerr("iommu unmap hdev mem failed, unmapped_size 0x%lx, size 0x%x\n",
				unmapped_size, mem->size);
#endif
	if (mem->va)
		dma_free_coherent(dev, mem->size, mem->va, (dma_addr_t)mem->pa);

	mem->va = NULL;
	mem->pa = 0;
	mem->iova = 0;
}

static int hdev_img_mem_init(struct hpc_device *hdev)
{
	struct device *dev = &hdev->pdev->dev;
	struct hpc_mem_info *mem;

	mem = &hdev->hbm[HBM_IMG_TYPE];
	mem->va = dma_alloc_coherent(dev, mem->size, &mem->pa, GFP_KERNEL);
	if (!mem->va) {
		hpcerr("dma alloc coherent for fw mem failed\n");
		return -ENOMEM;
	}

#ifndef CONFIG_XRING_HPC_BYPASS_SMMU_TBU
	int ret;

	ret = hpc_boot_mem_map(hdev, mem, IOMMU_READ | IOMMU_WRITE);
	if (ret != 0) {
		hpcerr("iommu map for img mem failed\n");
		goto err;
	}
#else
	mem->da = mem->pa;
#endif
	return 0;
#ifndef CONFIG_XRING_HPC_BYPASS_SMMU_TBU
err:
	dma_free_coherent(dev, mem->size, mem->va, (dma_addr_t)mem->pa);
	return -ENOMEM;
#endif
}

static void hdev_sec_img_mem_deinit(struct hpc_device *hdev)
{
	struct hpc_mem_info *mem = &hdev->hbm[HBM_IMG_TYPE];

	mem->va = NULL;
	mem->pa = 0;
	mem->iova = 0;

}

static int hdev_sec_img_mem_init(struct hpc_device *hdev)
{
	struct hpc_mem_info *mem = &hdev->hbm[HBM_IMG_TYPE];

	mem->pa = 0x14600000;
	return 0;
}

static void hdev_boot_mem_deinit(struct hpc_device *hdev)
{
	struct device *dev = &hdev->pdev->dev;
	struct hpc_mem_info *mem;
	int i;

	mem = &hdev->hbm[HBM_IMG_TYPE + 1];

#ifndef CONFIG_XRING_HPC_BYPASS_SMMU_TBU
	size_t unmapped_size;
	struct hpc_mem_info boot_mem;

	boot_mem.da = mem->da;
	boot_mem.size = hdev->hbmsz;
	unmapped_size = hpc_boot_mem_unmap(hdev, &boot_mem);
	if (unmapped_size != hdev->hbmsz)
		hpcerr("iommu unmap vdev mem failed, unmapped_size 0x%lx, size 0x%x\n",
				unmapped_size, hdev->hbmsz);
#endif

	if (mem->va)
		dma_free_coherent(dev, hdev->hbmsz,
			mem->va, (dma_addr_t)mem->pa);

	for (i = HBM_IMG_TYPE + 1; i < HBM_HMDR_TYPE; i++) {
		mem = &hdev->hbm[i];
		mem->va = NULL;
		mem->pa = 0;
	}
}

static int hdev_boot_mem_init(struct hpc_device *hdev)
{
	struct device *dev = &hdev->pdev->dev;
	struct hpc_mem_info *mem, *tmp;
	struct hpc_mem_info boot_mem;
	int ret = 0;
	int i;

	boot_mem.va = dma_alloc_coherent(dev, hdev->hbmsz, &boot_mem.pa, GFP_KERNEL);
	if (!boot_mem.va) {
		hpcerr("dma alloc coherent for boot mem failed\n");
		return -ENOMEM;
	}

#ifndef CONFIG_XRING_HPC_BYPASS_SMMU_TBU
	boot_mem.da = hdev->hbm[HBM_IMG_TYPE + 1].da;
	boot_mem.size = hdev->hbmsz;
	ret = hpc_boot_mem_map(hdev, &boot_mem, IOMMU_READ | IOMMU_WRITE);
	if (ret != 0) {
		hpcerr("iommu map for vdev mem failed\n");
		dma_free_coherent(dev, hdev->hbmsz, boot_mem.va, (dma_addr_t)boot_mem.pa);
		return -ENOMEM;
	}
#endif

	for (tmp = &boot_mem, i = HBM_IMG_TYPE + 1; i < HBM_HMDR_TYPE; i++) {
		mem = &hdev->hbm[i];

		mem->va = tmp->va;
		mem->pa = tmp->pa;

		tmp->va += mem->size;
		tmp->pa += mem->size;
	}
	mem = &hdev->hbm[HBM_RS_TYPE];

	return ret;
}

static void erase_task_mem_deinit(struct hpc_device *hdev)
{
	struct device *dev = &hdev->pdev->dev;
	struct hpc_erase_task_info *erase = &hdev->erase_task_info;
	struct hpc_mem_info *mem;

	for (int i = 0; i < 1; i++) {
		mem = &erase->mem_info[i];
		if (mem->va) {
			size_t unmapped_size;

			unmapped_size = hpc_drm_builtin_mem_unmap(hdev, mem);
			if (unmapped_size != mem->size)
				hpcerr("drm builtin heap unmap mem %d failed, unmapped_size 0x%lx, size 0x%x\n",
						i, unmapped_size, mem->size);

			dma_free_coherent(dev, mem->size, mem->va, (dma_addr_t)mem->pa);
			mem->va = NULL;
		}
	}
}

static void hdev_mem_deinit(struct hpc_device *hdev)
{
	hdev_boot_mem_deinit(hdev);

	if (hdev->load_image_from_ree)
		hdev_img_mem_deinit(hdev);
	else
		hdev_sec_img_mem_deinit(hdev);

	erase_task_mem_deinit(hdev);
}

static void erase_task_ree_load_bin(struct device *dev, struct hpc_mem_info *mem, const char *file_name)
{
	const struct firmware *fwp;
	int ret;

	ret = request_firmware(&fwp, file_name, dev);
	if (ret < 0)
		return;

	memset(mem->va, 0x0, mem->size);
	memcpy(mem->va, fwp->data, fwp->size);
	release_firmware(fwp);
}

static int erase_task_mem_init(struct hpc_device *hdev)
{
	struct device *dev = &hdev->pdev->dev;
	struct hpc_erase_task_info *erase = &hdev->erase_task_info;
	struct hpc_mem_info *mem;
	int i;
	int ret;
	int map_err = 0;

	for (i = 0; i < 1; i++) {
		mem = &erase->mem_info[i];

		mem->va = dma_alloc_coherent(dev, mem->size, &mem->pa, GFP_KERNEL);
		if (!mem->va) {
			hpcerr("dma alloc coherent for drm_erase mem[%u] failed\n", i);
			goto err;
		}

		erase_task_ree_load_bin(dev, mem, erase->bin_names[i]);

		ret = hpc_drm_builtin_mem_map(hdev, mem, IOMMU_READ | IOMMU_WRITE);
		if (ret != 0) {
			hpcerr("drm builtin heap map mem %d failed\n", i);
			map_err = 1;
			goto err;
		}
	}

	return 0;
err:
	for (; i >= 0; i--) {
		mem = &erase->mem_info[i];
		if (mem->va) {
			if (map_err == 0)
				hpc_drm_builtin_mem_unmap(hdev, mem);

			dma_free_coherent(dev, mem->size, mem->va, (dma_addr_t)mem->pa);
			mem->va = NULL;
			map_err = 0;
		}
	}
	return -ENOMEM;
}

static int hdev_mem_init(struct hpc_device *hdev)
{
	int ret;

	if (hdev->load_image_from_ree) {
		ret = hdev_img_mem_init(hdev);
		if (ret != 0) {
			hpcerr("npu sec img mem init failed");
			return ret;
		}
	} else {
		ret = hdev_sec_img_mem_init(hdev);
		if (ret != 0) {
			hpcerr("npu ree img mem init failed");
			return ret;
		}
	}

	ret = hdev_boot_mem_init(hdev);
	if (ret != 0)
		goto err_vdev_mem;

	ret = erase_task_mem_init(hdev);
	if (ret != 0)
		goto err_vdev_mem;

	return 0;

err_vdev_mem:
	if (hdev->load_image_from_ree)
		hdev_img_mem_deinit(hdev);
	else
		hdev_sec_img_mem_deinit(hdev);

	return ret;
}

static void hpc_npu_smmu_tcu_link_down(struct hpc_device *hdev)
{
	int ret;
	struct device *dev = &hdev->hmp_pdev->dev;

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret != 0)
		hpcerr("npu smmu tcu link down failed: %d\n", ret);
}

static int hpc_npu_smmu_tcu_link_up(struct hpc_device *hdev)
{
	int ret;
	struct device *dev = &hdev->hmp_pdev->dev;

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
	if (ret != 0) {
		hpcerr("npu smmu tcu link up failed: %d\n", ret);
		return ret;
	}

	return 0;
}

static void hpc_mcu_tbu_link_down(struct hpc_device *hdev)
{
	int ret;
	struct device *dev = &hdev->hmp_pdev->dev;

	ret = xring_smmu_tbu_ctrl(dev, "npu_smmu_tbu7", XRING_SMMU_TBU_POWER_OFF);
	if (ret != 0)
		hpcerr("mcu tbu link down failed: %d\n", ret);
}

static int hpc_mcu_tbu_link_up(struct hpc_device *hdev)
{
	int ret;
	struct device *dev = &hdev->hmp_pdev->dev;

	ret = xring_smmu_tbu_ctrl(dev, "npu_smmu_tbu7", XRING_SMMU_TBU_POWER_ON);
	if (ret != 0) {
		hpcerr("mcu tbu7 link up failed: %d\n", ret);
		return ret;
	}

	return 0;
}

static void hpc_npu_bell_smmu_link_down(struct hpc_device *hdev)
{
	int ret;
	struct device *dev = &hdev->hmp_bell_pdev->dev;

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret != 0)
		hpcerr("smmu tcu link down failed: %d\n", ret);
}

static int hpc_npu_bell_smmu_link_up(struct hpc_device *hdev)
{
	int ret;
	struct device *dev = &hdev->hmp_bell_pdev->dev;

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
	if (ret != 0) {
		hpcerr("npu bell smmu tcu link up failed: %d\n", ret);
		return ret;
	}

	return 0;
}

static int hdev_pwup(struct hpc_device *hdev)
{
	int ret;

	ret = regulator_enable(hdev->regulator);
	if (ret != 0)
		return ret;

	if (hdev->load_image_from_ree) {
		ret = hdev_ree_load_fw(hdev);
		if (ret != 0)
			goto err_load_fw;
	}

	ret = hpc_npu_smmu_tcu_link_up(hdev);
	if (ret != 0)
		goto err_tcu_linkup;

	ret = hpc_mcu_tbu_link_up(hdev);
	if (ret != 0)
		goto err_tbu_linkup;

	return 0;

err_tbu_linkup:
	(void)hpc_npu_smmu_tcu_link_down(hdev);

err_tcu_linkup:
err_load_fw:
	(void)regulator_disable(hdev->regulator);

	return ret;
}

static int hdev_pwdn(struct hpc_device *hdev)
{
	int ret;

	if (!regulator_is_enabled(hdev->regulator))
		return 0;

	hpc_mcu_tbu_link_down(hdev);
	hpc_npu_smmu_tcu_link_down(hdev);

	ret = regulator_disable(hdev->regulator);
	if (ret != 0)
		hpcerr("hpc subsys power off failed: %d\n", ret);

	return ret;
}

static int hdev_rproc_init(struct hpc_device *hdev)
{
	int ret;

	ret = hdev_pwup(hdev);
	if (ret != 0)
		return ret;

	ret = hpc_event_mbox_init(hdev);
	if (ret != 0)
		goto err_pwdn_hpc;

	return 0;

err_pwdn_hpc:
	(void)hdev_pwdn(hdev);

	return ret;
}

static int hdev_rproc_deinit(struct hpc_device *hdev)
{
	int ret;

	hpc_event_mbox_deinit(hdev);
	ret = hdev_pwdn(hdev);
	if (ret != 0)
		hpcerr("hpc power down failed: %d\n", ret);

	return ret;
}

static int check_npu_usage_before_powerup(struct hpc_device *hdev)
{
	unsigned long timeout;
	uint32_t npu_status;

	if (!hdev->lpis_actrl_va) {
		hpcerr("Invalid lpis_actrl_va\n");
		return -ENOMEM;
	}

	timeout = jiffies + msecs_to_jiffies(200);

	while (!time_after(jiffies, timeout)) {
		npu_status = readl(hdev->lpis_actrl_va);
		npu_status = (npu_status >> 8) & 3;
		if (npu_status == 0 || npu_status == 1)
			return 0;

		usleep_range(300, 500);
	}

	hpcerr("wait npu idle timeout, npu_status:0x%x\n", npu_status);
	return -EBUSY;
}

static int check_npu_usage_before_powerdown(struct hpc_device *hdev)
{
	uint32_t npu_status;

	if (!hdev->lpis_actrl_va) {
		hpcerr("Invalid lpis_actrl_va\n");
		return -ENOMEM;
	}

	npu_status = readl(hdev->lpis_actrl_va);
	npu_status = (npu_status >> 8) & 3;
	if (npu_status == 1)
		return 0;

	hpcerr("npu status[0x%x] is not expected!!", npu_status);

	return -ENODEV;
}

static int set_npu_usage_status(struct hpc_device *hdev, enum npu_usage_status st)
{
	int ret = 0;
	uint32_t npu_status;

	if (!hdev->lpis_actrl_va) {
		hpcerr("Invalid lpis_actrl_va\n");
		return -ENODEV;
	}

	npu_status = (3 << (16 + 8)) |
			(st << 8);
	writel(npu_status, hdev->lpis_actrl_va);
	return ret;
}

static bool is_wakelock_active(struct wakeup_source *wakelock)
{
	if ((wakelock != NULL) && (wakelock->active))
		return true;

	return false;
}

static void _wakeup_lock_get(struct wakeup_source *wakelock)
{
	if (wakelock == NULL)
		return;

	__pm_stay_awake(wakelock);
}

static void _wakeup_lock_put(struct wakeup_source *wakelock)
{
	if (wakelock == NULL)
		return;

	if (wakelock->active)
		__pm_relax(wakelock);
}

static int get_hardware_spinlock(struct hwspinlock *hwlock)
{
	int ret = 0;
	unsigned long time, timeout;

	if (!hwlock) {
		hpcerr("Invalid hardware spinlock\n");
		return -ENODEV;
	}

	timeout = jiffies + msecs_to_jiffies(10);

	do {
		ret = hwspin_trylock_raw(hwlock);
		if (ret == 0)
			break;

		time = jiffies;
		if (time_after(time, timeout)) {
			hpcerr("Get hwspinlock timeout\n");
			return -EBUSY;
		}

		usleep_range(100, 200);
	} while (ret < 0);

	return ret;
}

int hdev_boot(struct hpc_device *hdev)
{
	int ret = 0;

	mutex_lock(&hdev->lock);

	if (is_npu_excp_true()) {
		ret = atomic_read(&hdev->power);
		if (ret != 0) {
			hpcerr("npu exception and pwr_cnt(%d) abnormal, boot rejected\n", ret);
			ret = -EREMOTEIO;
			goto err_unlock_mutex;
		}
	}

	if (atomic_inc_return(&hdev->power) > 1)
		goto err_unlock_mutex;

	ret = get_hardware_spinlock(hdev->hwspin_lock);
	if (ret != 0) {
		hpcerr("hw spinlock is not available!!");
		atomic_dec(&hdev->power);
		goto err_unlock_mutex;
	}

	ret = check_npu_usage_before_powerup(hdev);
	if (ret != 0) {
		hpcerr("npu is not available!!");
		hwspin_unlock_raw(hdev->hwspin_lock);
		atomic_dec(&hdev->power);
		goto err_unlock_mutex;
	}

	ret = set_npu_usage_status(hdev, 1);
	if (ret != 0) {
		hpcerr("failed to set npu status to 1!!");
		hwspin_unlock_raw(hdev->hwspin_lock);
		atomic_dec(&hdev->power);
		goto err_unlock_mutex;
	}

	hwspin_unlock_raw(hdev->hwspin_lock);

	if (!is_wakelock_active(hdev->wakelock))
		_wakeup_lock_get(hdev->wakelock);

	ret = hdev_rproc_init(hdev);
	if (ret != 0)
		goto err_dec_atomic;

	if (hdev->load_image_from_ree) {
		ret = hpc_smc_set_boot_info(hdev->hbm, hdev->hbmsz);
		if (ret != 0)
			goto err_deinit_rproc;

		ret = hpc_smc_boot();
#ifdef CONFIG_XRING_HPC_MITEE_IF_ENABLE
	} else {
		ret = hree_ca_boot(hdev->load_image_from_ree);
#endif
	}
	if (ret != 0)
		goto err_deinit_rproc;

	ret = hpc_npu_bell_smmu_link_up(hdev);
	if (ret != 0)
		goto err_pwdn_mcu;

	ret = wait_for_completion_timeout(&hdev->boot, msecs_to_jiffies(1500));
	if (ret == 0) {
		ret = -ETIMEDOUT;
		goto err_bell_smmu_link_down;
	}

	hmdr_status_clean();
	mutex_unlock(&hdev->lock);
	hpc_pm_sr_debug_mem(hdev);

	return 0;

err_bell_smmu_link_down:
	hpc_npu_bell_smmu_link_down(hdev);

err_pwdn_mcu:
	if (hdev->load_image_from_ree)
		(void)hpc_smc_shutdown();
#ifdef CONFIG_XRING_HPC_MITEE_IF_ENABLE
	else
		(void)hree_ca_shutdown();
#endif

err_deinit_rproc:
	(void)hdev_rproc_deinit(hdev);

err_dec_atomic:
	(void)set_npu_usage_status(hdev, 0);
	atomic_dec(&hdev->power);
	_wakeup_lock_put(hdev->wakelock);

err_unlock_mutex:
	mutex_unlock(&hdev->lock);

	return ret;
}
EXPORT_SYMBOL_GPL(hdev_boot);

int hdev_shutdown(struct hpc_device *hdev)
{
	int ret = 0, err = 0;
	int power;
	struct hpc_mdr_device *hmdev = hdev->hmdev;

	mutex_lock(&hdev->lock);

	if (atomic_read(&hdev->power) == 0)
		goto out;

	if (!atomic_dec_and_test(&hdev->power))
		goto out;

	ret = check_npu_usage_before_powerdown(hdev);
	if (ret != 0) {
		hpcerr("npu status is not in 1!!");
		atomic_inc(&hdev->power);
		goto out;
	}

	hdev->is_powering_off = true;
	if (hdev->cancel_all_user_ctx)
		hdev->cancel_all_user_ctx();

	hpc_npu_bell_smmu_link_down(hdev);

	if (hdev->load_image_from_ree)
		ret = hpc_smc_shutdown();
#ifdef CONFIG_XRING_HPC_MITEE_IF_ENABLE
	else
		ret = hree_ca_shutdown();
#endif
	if (ret != 0) {
		hpcerr("hpc mcu reset failed %d", ret);
		err = ret;
	}

	ret = hdev_rproc_deinit(hdev);
	if (ret != 0) {
		hpcerr("hpc rproc deinit failed %d", ret);
		err = ret;
	}

	ret = set_npu_usage_status(hdev, 0);
	if (ret != 0) {
		hpcerr("failed to set npu status to 0!!");
		err = ret;
	}

	reinit_completion(&hdev->boot);

	if (hmdev)
		kill_fasync(&hmdev->fasync_q, SIGRTMAX, POLL_IN);

	if (is_wakelock_active(hdev->wakelock))
		_wakeup_lock_put(hdev->wakelock);

out:
	power = atomic_read(&hdev->power);
	mutex_unlock(&hdev->lock);

	hdev->is_powering_off = false;
	return ret | err;
}
EXPORT_SYMBOL_GPL(hdev_shutdown);

bool hdev_booted(struct hpc_device *hdev)
{
	if (!hdev)
		return false;

	return atomic_read(&hdev->power) != 0;
}
EXPORT_SYMBOL_GPL(hdev_booted);

int hdev_resume(struct hpc_device *hdev)
{
	int ret = 0;

	mutex_lock(&hdev->lock);

	if (atomic_read(&hdev->power) < 1)
		goto err_unlock_mutex;

	ret = check_npu_usage_before_powerup(hdev);
	if (ret != 0) {
		hpcerr("npu is not available!!");
		goto err_unlock_mutex;
	}

	ret = hdev_rproc_init(hdev);
	if (ret != 0)
		goto err_unlock_mutex;

	if (hdev->load_image_from_ree) {
		ret = hpc_smc_set_boot_info(hdev->hbm, hdev->hbmsz);
		if (ret != 0)
			goto err_deinit_rproc;

		ret = hpc_smc_boot();
	}
#ifdef CONFIG_XRING_HPC_MITEE_IF_ENABLE
	else
		ret = hree_ca_boot(LOAD_IMAGE_FROM_REE);
#endif
	if (ret != 0)
		goto err_deinit_rproc;

	ret = hpc_npu_bell_smmu_link_up(hdev);
	if (ret != 0)
		goto err_pwdn_mcu;

	mutex_unlock(&hdev->lock);
	return 0;

err_pwdn_mcu:
	if (hdev->load_image_from_ree)
		(void)hpc_smc_shutdown();
	else
		(void)hree_ca_shutdown();

err_deinit_rproc:
	(void)hdev_rproc_deinit(hdev);

err_unlock_mutex:
	mutex_unlock(&hdev->lock);

	return ret;
}

int hdev_suspend(struct hpc_device *hdev)
{
	int ret = 0, err = 0;
	struct hpc_mdr_device *hmdev = hdev->hmdev;

	mutex_lock(&hdev->lock);

	if (atomic_read(&hdev->power) < 1)
		goto out;

	ret = check_npu_usage_before_powerdown(hdev);
	if (ret != 0) {
		hpcerr("npu status is not in 1!!");
		goto out;
	}

	pm_stay_awake(&hdev->pdev->dev);
	if (hdev->cancel_all_user_ctx)
		hdev->cancel_all_user_ctx();

	hpc_npu_bell_smmu_link_down(hdev);

	if (hdev->load_image_from_ree)
		ret = hpc_smc_shutdown();
#ifdef CONFIG_XRING_HPC_MITEE_IF_ENABLE
	else
		ret = hree_ca_shutdown();
#endif

	if (ret != 0) {
		hpcerr("hpc mcu reset failed %d", ret);
		err = ret;
	}

	ret = hdev_rproc_deinit(hdev);
	if (ret != 0) {
		hpcerr("hpc rproc deinit failed %d", ret);
		err = ret;
	}

	reinit_completion(&hdev->boot);

	if (hmdev)
		kill_fasync(&hmdev->fasync_q, SIGRTMAX, POLL_IN);

	pm_relax(&hdev->pdev->dev);

out:
	mutex_unlock(&hdev->lock);
	return ret | err;
}

static int hpc_of_parse_smmu_dev(struct hpc_device *hdev, struct device *dev)
{
	struct device_node *np = dev->of_node;
	struct device_node *node = NULL;

	node = of_parse_phandle(np, "npu-smmu-dev", 0);
	if (!node) {
		hpcerr("can't parse npu-smmu-dev property\n");
		return -EINVAL;
	}

	hdev->hmp_pdev = of_find_device_by_node(node);
	of_node_put(node);
	if (!hdev->hmp_pdev) {
		hpcerr("find npu-smmu-dev by node failed\n");
		return -EINVAL;
	}

	node = of_parse_phandle(np, "npu-bell-smmu-dev", 0);
	if (!node) {
		hpcerr("can't parse npu-bell-smmu-dev property\n");
		goto err_hmp_bell_pdev;
	}

	hdev->hmp_bell_pdev = of_find_device_by_node(node);
	of_node_put(node);
	if (!hdev->hmp_bell_pdev) {
		hpcerr("find npu-bell-smmu-dev by node failed\n");
		goto err_hmp_bell_pdev;
	}

	node = of_parse_phandle(np, "npu-drm-builtin-dev", 0);
	if (!node) {
		hpcerr("can't parse npu-drm-builtin-dev property\n");
		goto err_hmp_rease_pdev;
	}

	hdev->hmp_drm_builtin_pdev = of_find_device_by_node(node);
	of_node_put(node);
	if (!hdev->hmp_drm_builtin_pdev) {
		hpcerr("find npu-drm-builtin-dev by node failed\n");
		goto err_hmp_rease_pdev;
	}

	return 0;

err_hmp_rease_pdev:
	put_device(&hdev->hmp_bell_pdev->dev);
	hdev->hmp_bell_pdev = NULL;

err_hmp_bell_pdev:
	put_device(&hdev->hmp_pdev->dev);
	hdev->hmp_pdev = NULL;

	return -EINVAL;
}

static void hpc_unregister_sub_pdev(struct hpc_device *hdev)
{
	if (hdev->hmdev)
		(void)hmdr_exit(hdev);
	if (hdev->hcdev_pdev)
		platform_device_unregister(hdev->hcdev_pdev);
}

static int hpc_register_sub_pdev(struct hpc_device *hdev, struct device *dev)
{
	int ret = 0;

	hdev->hcdev_pdev = platform_device_register_data(dev, "hpc-cdev",
			PLATFORM_DEVID_AUTO, NULL, 0);
	if (IS_ERR(hdev->hcdev_pdev)) {
		hpcerr("register hcdev pdev fail\n");
		return PTR_ERR(hdev->hcdev_pdev);
	}

	if (is_switch_on(SWITCH_HMDR)) {
		ret = hmdr_init(hdev);
		if (IS_ERR(hdev->hmdev)) {
			hpcerr("register hmdr dev failed\n");
			goto unregister_pdev;
		}
	}

	return 0;

unregister_pdev:
	hpc_unregister_sub_pdev(hdev);
	return ret;
}

static int erase_task_of_node_init(struct hpc_device *hdev, struct device_node *np)
{
	struct hpc_erase_task_info *erase = &hdev->erase_task_info;
	struct hpc_mem_info *mem;
	const char *str;
	int ret;

	for (int i = 0; i < 1; i++) {
		mem = &erase->mem_info[i];

		ret = of_property_read_u32_index(np, "builtin_erase_mem", i * 2, &mem->da);
		if (ret) {
			hpcerr("failed to read da from builtin_erase_mem at index %u\n", i);
			return ret;
		}

		ret = of_property_read_u32_index(np, "builtin_erase_mem", i * 2 + 1, &mem->size);
		if (ret) {
			hpcerr("failed to read size from builtin_erase_mem at index %u\n", i);
			return ret;
		}

		if (of_property_read_string_index(np, "builtin_erase_name", i, &str)) {
			hpcerr("failed to read builtin_erase_name at index %u\n", i);
			return -EINVAL;
		}
		strncpy(erase->bin_names[i], str, 64);

		mem->size = ALIGN(mem->size, 0x1000);
	}

	return 0;
}

static int hdev_of_node_mem_init(struct hpc_device *hdev, struct device *dev)
{
	struct device_node *np = dev->of_node;
	int ret, i;

	ret = of_property_read_u32(np, "hbmsz", &hdev->hbmsz);
	if (ret < 0) {
		hpcerr("read boot memory size failed: %d\n", ret);
		return ret;
	}
	for (i = 0; i < HBM_TYPE_MAX; i++) {
		ret = of_property_read_u32_array(np, hbm_array_name[i],
			(u32 *)&hdev->hbm[i], 4);
		if (ret < 0) {
			hpcerr("read boot %s failed: %d\n", hbm_array_name[i], ret);
			return ret;
		}
	}

	hdev->hbm_info_size = HBM_TYPE_MAX * sizeof(struct hpc_mem_info);

	ret = erase_task_of_node_init(hdev, np);
	if (ret)
		return ret;

	return hdev_mem_init(hdev);
}

static int hdev_of_node_init(struct hpc_device *hdev,
		struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;
	unsigned int hw_spinlock_id = 0;
	struct resource *reg = NULL;
	int ret;

	ret = hpc_of_parse_smmu_dev(hdev, dev);
	if (ret < 0)
		return ret;

	ret = hdev_of_node_mem_init(hdev, dev);
	if (ret < 0)
		return ret;

	hdev->regulator = devm_regulator_get(dev, "hpc");
	if (IS_ERR_OR_NULL(hdev->regulator)) {
		hpcerr("hpc regulator get failed\n");
		return PTR_ERR(hdev->regulator);
	}

	ret = of_property_read_u32(np, "hw-spinlock", &hw_spinlock_id);
	if (ret < 0)
		return ret;
	hdev->hwspin_lock = hwspin_lock_request_specific(hw_spinlock_id);
	if (!hdev->hwspin_lock) {
		hpcerr("hwspin_lock request failed\n");
		return -EBUSY;
	}

	reg = platform_get_resource_byname(pdev, IORESOURCE_MEM, "sc_rsv_ns_14");
	if (!reg) {
		hpcerr("SC_RSV_NS_14 registers not found\n");
		return -EIO;
	}
	hdev->lpis_actrl_va = devm_ioremap_resource(dev, reg);
	return 0;
}

static int hpc_remote_init_done(void *arg, void *data)
{
	struct hpc_device *hdev = (struct hpc_device *)arg;
	(void)data;

	complete_all(&hdev->boot);

	return 0;
}

static int hpc_cancel_pid_handler(void *arg, void *data)
{
	struct hpc_device *hdev;

	hdev = (struct hpc_device *)arg;
	hdev->cancel_all_flag = true;
	wake_up(&hdev->cancel_all_wait);

	return 0;
}

static int hpc_probe(struct platform_device *pdev)
{
	struct hpc_device *hdev = NULL;
	int ret;

	ret = hpc_mem_heap_register();
	if (ret != 0) {
		hpcerr("hpc mem heap register failed\n");
		return ret;
	}

	hdev = (struct hpc_device *)__get_free_page(GFP_KERNEL);
	if (!hdev) {
		hpcerr("hpc dev get free page failed\n");
		return -ENOMEM;
	}

	memset((void *)hdev, 0, PAGE_SIZE);
	hdev->pdev = pdev;
	hdev->hmdev = NULL;
	platform_set_drvdata(pdev, hdev);

	ret = hdev_of_node_init(hdev, pdev);
	if (ret < 0) {
		hpcerr("hdev get dtsi info failed\n");
		goto err_put_hdev;
	}

	ret = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(64));
	if (ret != 0) {
		hpcerr("Failed to enable 64-bit DMA.\n");
		goto err_put_node_init;
	}

	hpc_event_notify_init(hdev);

	ret = hpc_register_sub_pdev(hdev, &pdev->dev);
	if (ret != 0) {
		hpcerr("register sub device failed.\n");
		goto err_put_node_init;
	}

#ifdef CONFIG_XRING_HPC_MITEE_IF_ENABLE
	hdev->load_image_from_ree = LOAD_IMAGE_FROM_TEE;
	ret = hree_ca_init(&hdev->hbm[0], hdev->hbm_info_size);
	if (ret != 0)
		goto err_put_sub_pdev;
#else
	hdev->load_image_from_ree = LOAD_IMAGE_FROM_REE;
#endif
	mutex_init(&hdev->lock);
	init_completion(&hdev->boot);
	atomic_set(&hdev->power, 0);

	ret = hpc_event_notifier_register(hdev, HE_MCU_INIT_DONE, hdev, hpc_remote_init_done);
	if (ret != 0) {
		hpcerr("hpc notifier register boot_done_event cb failed: %d\n", ret);
		goto err_put_sub_pdev;
	}

	init_waitqueue_head(&hdev->cancel_all_wait);
	hdev->cancel_all_flag = false;
	ret = hpc_event_notifier_register(hdev, HE_CANCEL_PID_ACK, hdev, hpc_cancel_pid_handler);
	if (ret != 0) {
		hpcerr("hpc notifier register cancel_pid failed: %d\n", ret);
		goto err_unreg_initdone;
	}

	ret = of_platform_populate(pdev->dev.of_node, NULL, NULL, &pdev->dev);
	if (ret != 0) {
		hpcerr("hpc child node probe failed, %d\n", ret);
		goto err_unreg_initdone;
	}

#ifdef CONFIG_XRING_HPC_AOC_ENABLE
	ret = hpc_ipc_external_handler_init(hdev, MSG_SENSORHUB);
	if (ret != 0) {
		hpcerr("hpc ipc external handler init failed: %d\n", ret);
		goto depopulate_child_node;
	}
#endif

	hdev->wakelock = wakeup_source_register(NULL, "npu_sys_wakelock");
	if (!hdev->wakelock) {
		hpcerr("npu wakelock register fail\n");
		ret = -ENODEV;
		goto deinit_ipc_hdl;
	}

	hpc_cdev_platform_drv_register();
	hpc_set_device(hdev);
	return 0;

deinit_ipc_hdl:
#ifdef CONFIG_XRING_HPC_AOC_ENABLE
	hpc_ipc_external_handler_deinit(hdev, MSG_SENSORHUB);

depopulate_child_node:
#endif
	of_platform_depopulate(&pdev->dev);

err_unreg_initdone:
	(void)hpc_event_notifier_unregister(hdev, HE_MCU_INIT_DONE);

err_put_sub_pdev:
	hpc_unregister_sub_pdev(hdev);

err_put_node_init:
	hdev_mem_deinit(hdev);

err_put_hdev:
	free_page((unsigned long)hdev);
	return ret;
}

static int hpc_remove_implement(struct platform_device *pdev)
{
#if defined(CONFIG_XRING_HPC_MITEE_IF_ENABLE) || defined(CONFIG_XRING_HPC_AOC_ENABLE)
	int ret;
#endif

	struct hpc_device *hdev = platform_get_drvdata(pdev);

	hpc_cdev_platform_drv_unregister();

	atomic_set(&hdev->power, 0);
	mutex_destroy(&hdev->lock);
#ifdef CONFIG_XRING_HPC_MITEE_IF_ENABLE
	ret = hree_ca_exit();
	if (ret) {
		hpcerr("ca exit failed, %d\n", ret);
		return ret;
	}
#endif
	wakeup_source_unregister(hdev->wakelock);
#ifdef CONFIG_XRING_HPC_AOC_ENABLE
	ret = hpc_ipc_external_handler_deinit(hdev, MSG_SENSORHUB);
	if (ret) {
		hpcerr("hpc ipc external handler deinit failed: %d\n", ret);
		return ret;
	}
#endif
	hpc_event_notify_deinit(hdev);
	hpc_event_mbox_deinit(hdev);
	hpc_unregister_sub_pdev(hdev);
	hdev_mem_deinit(hdev);
	put_device(&hdev->hmp_pdev->dev);
	put_device(&hdev->hmp_bell_pdev->dev);
	put_device(&hdev->hmp_drm_builtin_pdev->dev);
	hpc_mem_heap_unregister();
	if (hdev->hwspin_lock)
		hwspin_lock_free(hdev->hwspin_lock);

	hpc_clear_device();
	free_page((unsigned long)hdev);
	return 0;
}

#if KERNEL_VERSION_LT(6, 12, 0)
static int hpc_remove(struct platform_device *pdev)
{
	return hpc_remove_implement(pdev);
}
#else
static void hpc_remove(struct platform_device *pdev)
{
	(void)hpc_remove_implement(pdev);
}
#endif

static const struct of_device_id hpc_id_table[] = {
	{ .compatible = "xring,hpc" },
	{ /* Sentinel */ },
};
MODULE_DEVICE_TABLE(of, hpc_id_table);

static int hpc_pm_suspend(struct device *dev)
{
	return 0;
}

static int hpc_pm_resume(struct device *dev)
{
	return 0;
}

static const struct dev_pm_ops hpc_pm_ops = {
	.suspend = hpc_pm_suspend,
	.resume = hpc_pm_resume,
};

static struct platform_driver hpc_driver = {
	.probe = hpc_probe,
	.remove = hpc_remove,
	.driver = {
		.name = "hpc-boot",
		.of_match_table = of_match_ptr(hpc_id_table),
		.pm = &hpc_pm_ops,
	},
};
module_platform_driver(hpc_driver);

MODULE_SOFTDEP("pre: hpc-mbox");
MODULE_SOFTDEP("pre: xring_hwspinlock");
MODULE_AUTHOR("High Performance Computing Group");
MODULE_DESCRIPTION("HPC Boot Driver");
MODULE_LICENSE("GPL v2");
