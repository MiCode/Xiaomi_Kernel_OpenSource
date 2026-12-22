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
#include <linux/module.h>
#include <linux/genalloc.h>
#include <linux/iommu.h>
#include <linux/sched.h>
#include <linux/list.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <dt-bindings/xring/platform-specific/slc_common.h>
#include "hpc_internal.h"
#include "soc/xring/xring_smmu_wrapper.h"
#include <soc/xring/ocm_wrapper.h>
#include "soc/../../drivers/xr_mem/smmu_o3/xring_smmu.h"
#include "soc/../../drivers/xr_mem/smmu_o3/xring_smmu_dump_pgtable.h"
#ifdef CONFIG_XRING_HPC_SLC_ENABLE
#include <soc/xring/xring_slc_helper.h>
#include "hpc_partid.h"
#endif

#if KERNEL_VERSION_GE(6, 18, 0)
MODULE_IMPORT_NS("DMA_BUF");
#else
#if KERNEL_VERSION_GREATER_THAN_6_6_0
MODULE_IMPORT_NS(DMA_BUF);
#endif
#endif

#define DUMP_PAGE_TABLE(heap, iova, size)
#define DUMP_MMU_MAP(addr)

static inline int hpc_validate_bool(const bool *field)
{
	u8 val = 0;

	memcpy(&val, field, sizeof(val));
	if (val >= 2) {
		hpcerr("invalid bool field value %u\n", val);
		return -EINVAL;
	}
	return 0;
}

struct hpc_mem_heap_info {
	int id;
	struct list_head node;
};
struct hpc_mem_heap_dev {
	struct list_head hmp;
	struct mutex lock;
};

struct hpc_mem_heap_ctrl g_mem_ctrl;

#ifdef CONFIG_XRING_HPC_SLC_ENABLE
static DEFINE_HPC_SLC_PARTID_INFO_TABLE(g_hpc_slc_partid_table);

static inline enum slc_partid get_partid_from_type(enum mem_buf_type type)
{
	for (int i = 0; i < ARRAY_SIZE(g_hpc_slc_partid_table); i++) {
		if (g_hpc_slc_partid_table[i].buf_type == type)
			return g_hpc_slc_partid_table[i].part_id;
	}

	hpcerr("get partid failed, mem_type(%u) error\n", (u32)type);
	return PARTID_MAX;
}

static inline int is_slc_type(enum mem_buf_type type)
{
	for (int i = 0; i < ARRAY_SIZE(g_hpc_slc_partid_table); i++) {
		if (g_hpc_slc_partid_table[i].buf_type == type)
			return 1;
	}

	return 0;
}

static void hpc_slc_buf_decfg(struct hpc_dma_buf *buf)
{
	if (buf->slc_enabled)
		(void)slc_bypass(buf->part_id);

	buf->part_id = PARTID_MAX;
	buf->slc_enabled = 0;
}
#endif

static int hpc_mem_heap_check_valid(struct hpc_mem_heap *heap)
{
	struct hpc_mem_heap *hp = NULL;
	int ret = -EINVAL;
	int id;

	if (heap && (!heap->dynamic))
		return 0;

	mutex_lock(&g_mem_ctrl.dyn_heap_lock);
	idr_for_each_entry(&g_mem_ctrl.idr_head, hp, id) {
		if (heap != hp)
			continue;

		ret = 0;

		goto out;
	}

out:
	mutex_unlock(&g_mem_ctrl.dyn_heap_lock);

	return ret;
}

static struct hpc_dma_buf *hpc_dma_buf_fill(struct device *dev, struct hpc_rpmsg_mem_info *mem_info)
{
	struct hpc_dma_buf *buf;
	int fd = mem_info->fd;
	size_t size = mem_info->size;

	buf = kzalloc(sizeof(*buf), GFP_KERNEL);
	if (!buf) {
		hpcerr("zalloc hpc dma buf failed, fd %d\n", fd);
		goto err_null;
	}

	buf->fd = fd;
	buf->dmabuf = dma_buf_get(fd);
	if (IS_ERR_OR_NULL(buf->dmabuf)) {
		hpcerr("dma buf get failed, fd %d\n", fd);
		goto err_put_zalloc;
	}
	if (buf->dmabuf->size < ALIGN(size, PAGE_SIZE)) {
		hpcerr("dma buf size 0x%lx less then size 0x%lx", buf->dmabuf->size, size);
		goto err_put_dma_buf;
	}

	buf->size = buf->dmabuf->size;
	buf->attach = dma_buf_attach(buf->dmabuf, dev);
	if (IS_ERR_OR_NULL(buf->attach)) {
		hpcerr("dma buf attach failed, fd %d\n", fd);
		goto err_put_dma_buf;
	}

	buf->attach->dma_map_attrs |= DMA_ATTR_SKIP_CPU_SYNC;

	buf->sgt = dma_buf_map_attachment(buf->attach, DMA_BIDIRECTIONAL);
	if (IS_ERR_OR_NULL(buf->sgt)) {
		hpcerr("dma buf map attachment failed, fd %d\n", fd);
		goto err_put_dma_attach;
	}

	return buf;

err_put_dma_attach:
	dma_buf_detach(buf->dmabuf, buf->attach);

err_put_dma_buf:
	dma_buf_put(buf->dmabuf);

err_put_zalloc:
	kfree(buf);

err_null:
	return NULL;
}

static int hpc_dma_buf_clean(struct hpc_dma_buf *buf)
{
	if (!buf->attach || !buf->sgt) {
		hpcerr("no attachmemt or no buf, fd %d\n", buf->fd);
		return -EINVAL;
	}
	dma_buf_unmap_attachment(buf->attach, buf->sgt, DMA_BIDIRECTIONAL);
	dma_buf_detach(buf->dmabuf, buf->attach);
#ifdef CONFIG_XRING_HPC_SLC_ENABLE
	if (buf->slc_enabled)
		hpc_slc_buf_decfg(buf);
#endif
	dma_buf_put(buf->dmabuf);
	kfree(buf);

	return 0;
}

static int hpc_mem_heap_alloc(bool is_drm_heap)
{
	struct hpc_mem_heap *heap = NULL;
	int id = 0;
	bool found_idr = false;

	if (is_drm_heap) {
		mutex_lock(&g_mem_ctrl.dyn_heap_lock);
		idr_for_each_entry(&g_mem_ctrl.idr_head, heap, id) {
			if (heap->drm_specific) {
				heap->pid = current->pid;
				found_idr = true;
				break;
			}
		}
		mutex_unlock(&g_mem_ctrl.dyn_heap_lock);
	} else {
		mutex_lock(&g_mem_ctrl.dyn_heap_lock);
		idr_for_each_entry(&g_mem_ctrl.idr_head, heap, id) {
			if (heap->drm_specific)
				continue;
			if (heap->ref == 0) {
				heap->ref = 1;
				heap->pid = current->pid;
				found_idr = true;
				break;
			}
		}
		mutex_unlock(&g_mem_ctrl.dyn_heap_lock);
	}

	if (!found_idr) {
		hpcerr("no left heap\n");
		id = -1;
	}

	return id;
}

static int hpc_mem_heap_free(int id)
{
	struct hpc_mem_heap *heap = NULL;

	heap = idr_find(&g_mem_ctrl.idr_head, id);
	if (heap == NULL) {
		hpcerr("id: %d without correspond heap\n", id);
		goto out;
	}
	if (!heap->ref) {
		hpcerr("heap has been freed\n");
		goto out;
	}
	mutex_lock(&g_mem_ctrl.dyn_heap_lock);
	heap->ref = 0;
	heap->pid = 0;
	mutex_unlock(&g_mem_ctrl.dyn_heap_lock);

out:
	return 0;
}

static inline int hpc_mem_alloc_iova(struct hpc_mem_heap *heap, struct hpc_rpmsg_mem_node *mem, u64 *iova)
{
	if (mem->info.fixed_iova) {
		if (mem->info.iova < heap->region.iova ||
			mem->info.iova >= heap->region.iova + heap->region.size) {
			hpcerr("fixed iova 0x%llx outside heap region [0x%llx, 0x%llx)\n",
				mem->info.iova, heap->region.iova,
				heap->region.iova + heap->region.size);
			return -EINVAL;
		}
		*iova = mem->info.iova;
	} else {
		u64 size = mem->buf->size;
		u64 offset = 0;
		u64 addr;

		if (mem->info.mem_debug) {
			size += (PAGE_SIZE * 2);
			offset = PAGE_SIZE;
		}

		addr = gen_pool_alloc(heap->pool, size);
		if (addr == 0) {
			hpcerr("gen pool alloc iova failed\n");
			return -ENOMEM;
		}
		*iova = addr + offset;
	}

	return 0;
}

static inline void hpc_mem_free_iova(struct hpc_mem_heap *heap, struct hpc_rpmsg_mem_node *mem, u64 iova)
{
	if (!mem->info.fixed_iova) {
		u64 size = mem->buf->size;

		if (mem->info.mem_debug) {
			size += (PAGE_SIZE * 2);
			iova -= PAGE_SIZE;
		}
		gen_pool_free(heap->pool, iova, size);
	}
}

static int hpc_mem_map_iova(struct hpc_mem_heap *heap, struct hpc_rpmsg_mem_node *mem,
		u64 *iova, int prot)
{
	int ret;
	struct hpc_dma_buf *buf = mem->buf;

	ret = hpc_mem_heap_check_valid(heap);
	if (ret != 0) {
		hpcerr("heap is not exist\n");
		return ret;
	}

	if (buf->dmabuf->size < ALIGN(mem->info.size, PAGE_SIZE)) {
		hpcerr("dma buf size 0x%lx less then size 0x%llx", buf->dmabuf->size, mem->info.size);
		return -EINVAL;
	}

	mutex_lock(&heap->mutex);

	ret = hpc_mem_alloc_iova(heap, mem, iova);
	if (ret != 0)
		goto heap_unlock;

	ret = xring_smmu_iommu_map_sgtable(heap->domain, *iova, buf->sgt, prot);
	if (ret != 0) {
		hpcerr("iommu map sgtable failed\n");
		ret = -ENOMEM;
		goto free_iova;
	}

	if (mem->info.bell.flag && heap->bind_domain) {

		ret = xring_smmu_iommu_map_sgtable(heap->bind_domain, *iova, buf->sgt, prot);
		if (ret != 0) {
			hpcerr("%s map sgtable failed\n", heap->bind_pdev->name);
			ret = -ENOMEM;
			goto unmap_cu_domain;
		}
	}

	heap->map_ref++;
	goto heap_unlock;

unmap_cu_domain:
	xring_smmu_iommu_unmap_sgtable(heap->domain, *iova, buf->sgt);

free_iova:
	hpc_mem_free_iova(heap, mem, *iova);

heap_unlock:
	mutex_unlock(&heap->mutex);

	return ret;
}

static int hpc_mem_unmap_iova(struct hpc_mem_heap *heap, struct hpc_rpmsg_mem_node *mem, u64 iova)
{
	int ret;
	size_t size;
	struct hpc_dma_buf *buf = mem->buf;

	ret = hpc_mem_heap_check_valid(heap);
	if (ret != 0) {
		hpcerr("heap is not exist\n");
		return ret;
	}

	if (buf->dmabuf->size < ALIGN(mem->info.size, PAGE_SIZE)) {
		hpcerr("dma buf size 0x%lx less then size 0x%llx", buf->dmabuf->size, mem->info.size);
		return -EINVAL;
	}

	mutex_lock(&heap->mutex);
	size = xring_smmu_iommu_unmap_sgtable(heap->domain, iova, buf->sgt);
	if (size > buf->dmabuf->size)
		hpcerr("iommu unmap failed, map size 0x%lx, sgt size 0x%lx\n", size, buf->size);

	if (mem->info.bell.flag && heap->bind_domain) {
		size = xring_smmu_iommu_unmap_sgtable(heap->bind_domain, iova, buf->sgt);
		if (size > buf->dmabuf->size)
			hpcerr("cu bind domain unmap failed, map size 0x%lx, sgt size 0x%lx\n", size, buf->size);
	}

	hpc_mem_free_iova(heap, mem, iova);

	heap->map_ref--;

	mutex_unlock(&heap->mutex);

	return ret;
}

int hpc_dma_buf_map(struct hpc_device *hdev, struct hpc_rpmsg_mem_node *mem)
{
	struct hpc_mem_heap *mcu_heap = platform_get_drvdata(hdev->hmp_pdev);
	struct hpc_mem_heap *cu_heap = NULL;
	int ret;
	int prot;
	u64 iova;
	int buf_type_raw;

	memcpy(&buf_type_raw, &mem->info.buf_type, sizeof(buf_type_raw));
	if (buf_type_raw >= HPC_MEM_BUF_TYPE_MAX ||
	    buf_type_raw < HPC_MEM_BUF_DMA) {
		hpcerr("invalid buf_type %d\n", buf_type_raw);
		return -EINVAL;
	}

	if (hpc_validate_bool(&mem->info.bell.flag) ||
	    hpc_validate_bool(&mem->info.mcu.flag))
		return -EINVAL;

	if (mem->info.bell.flag) {
		cu_heap = idr_find(&g_mem_ctrl.idr_head, mem->info.idr);
		if (cu_heap == NULL) {
			hpcerr("heap idr: %d not found\n", mem->info.idr);
			return -EINVAL;
		}
	}

	mem->buf = hpc_dma_buf_fill(&hdev->pdev->dev, &mem->info);
	if (!mem->buf) {
		hpcerr("hdev dma buf fill failed\n");
		return -ENOMEM;
	}

	if (mem->buf == ((void *)-1)) {
		hpcerr("heap is not enough\n");
		return -ENOMEM;
	}

	if (mem->info.bell.flag) {
		prot = mem->info.bell.prot;
#ifdef CONFIG_XRING_HPC_SLC_ENABLE
		enum slc_partid partid;

		if (is_slc_type(mem->info.buf_type)) {
			partid = get_partid_from_type(mem->info.buf_type);

			ret = slc_dma_buf_set_partid(mem->buf->dmabuf, partid);
			if (ret) {
				hpcerr("hpc slc set dma buf partid %u failed\n", (u32)partid);
				goto put_map_cu_iova;
			}

			ret = npu_slc_config_with_smmu(PARTID_TYPE_BELL_SLC);
			if (ret) {
				hpcerr("hpc slc cfg partid %u hw source failed\n", (u32)partid);
				goto put_map_cu_iova;
			}

			ret = slc_enable(partid);
			if (ret) {
				hpcerr("hpc slc enable partid 0x%x failed\n", (u32)partid);
				goto put_map_cu_iova;
			}

			mem->buf->part_id = partid;
			mem->buf->slc_enabled = 1;

			prot = IOMMU_SET_PROT_PARTID((unsigned int)prot, partid);
		}
#endif
		ret = hpc_mem_map_iova(cu_heap, mem, &iova, prot);
		if (ret != 0) {
			hpcerr("map bell iova failed\n");
			goto put_map_cu_iova;
		}

		mem->info.bell.da = iova;
		mem->info.bell.sid = cu_heap->sid;
		mem->info.bell.ssid = cu_heap->ssid;

	}

	if (mem->info.mcu.flag) {
		ret = hpc_mem_map_iova(mcu_heap, mem, &iova, mem->info.mcu.prot);
		if (ret != 0) {
			hpcerr("map mcu iova failed\n");
			goto put_map_mcu_iova;
		}
		DUMP_PAGE_TABLE(mcu_heap, iova, mem->buf->dmabuf->size);

		mem->info.mcu.da = iova;
		mem->info.mcu.sid = mcu_heap->sid;
		mem->info.mcu.ssid = mcu_heap->ssid;

		DUMP_MMU_MAP(mem->info.iova);
	}

	return 0;

put_map_mcu_iova:
	if (mem->info.bell.flag)
		(void)hpc_mem_unmap_iova(cu_heap, mem, mem->info.bell.da);

put_map_cu_iova:
	(void)hpc_dma_buf_clean(mem->buf);

	return ret;
}
EXPORT_SYMBOL_GPL(hpc_dma_buf_map);

int hpc_dma_buf_unmap(struct hpc_device *hdev, struct hpc_rpmsg_mem_node *mem)
{
	struct hpc_mem_heap *mcu_heap = platform_get_drvdata(hdev->hmp_pdev);
	struct hpc_mem_heap *cu_heap = NULL;
	int ret;

	if (mem->info.bell.flag) {
		cu_heap = idr_find(&g_mem_ctrl.idr_head, mem->info.idr);
		if (cu_heap == NULL) {
			hpcerr("heap idr: %d not found\n", mem->info.idr);
			return -EINVAL;
		}
	}

	if (mem->info.mcu.flag && mem->info.mcu.da) {
		ret = hpc_mem_unmap_iova(mcu_heap, mem, mem->info.mcu.da);
		if (ret != 0) {
			hpcerr("unmap mcu iova failed: %d\n", ret);
			return ret;
		}
		DUMP_PAGE_TABLE(mcu_heap, mem->info.mcu.da, mem->buf->dmabuf->size);
			mem->info.mcu.da = 0;
	}

	if (mem->info.bell.flag && mem->info.bell.da) {
		ret = hpc_mem_unmap_iova(cu_heap, mem, mem->info.bell.da);
		if (ret != 0) {
			hpcerr("unmap cu iova failed: %d\n", ret);
			return ret;
		}

		DUMP_PAGE_TABLE(cu_heap, mem->info.bell.da, mem->buf->dmabuf->size);

		mem->info.bell.da = 0;
	}

	ret = hpc_dma_buf_clean(mem->buf);
	if (ret != 0) {
		hpcerr("hdev dma buf clean failed\n");
		return ret;
	}

	return 0;
}
EXPORT_SYMBOL_GPL(hpc_dma_buf_unmap);

int hpc_iova_reserve(struct hpc_device *hdev, struct hpc_iova_reserve_info *rsv_info)
{
	struct hpc_mem_heap *heap;
	int ret;
	u64 iova;

	if (!hdev || !rsv_info) {
		hpcerr("%s invalid input para\n", __func__);
		return -EINVAL;
	}

	heap = idr_find(&g_mem_ctrl.idr_head, rsv_info->idr);
	if (!heap) {
		hpcerr("heap idr: %d not found\n", rsv_info->idr);
		return -EINVAL;
	}

	ret = hpc_mem_heap_check_valid(heap);
	if (ret != 0) {
		hpcerr("heap check valid failed\n");
		return ret;
	}

	if (rsv_info->size == 0 || rsv_info->size > heap->region.size) {
		hpcerr("invalid reserve size 0x%llx, heap region size 0x%llx\n",
			rsv_info->size, heap->region.size);
		return -EINVAL;
	}

	mutex_lock(&heap->mutex);
	iova = gen_pool_alloc(heap->pool, rsv_info->size);
	if (iova == 0) {
		hpcerr("gen pool alloc iova failed\n");
		mutex_unlock(&heap->mutex);
		return -ENOMEM;
	}

	rsv_info->iova = iova;
	heap->rsv_iova_size += rsv_info->size;
	mutex_unlock(&heap->mutex);

	return 0;
}
EXPORT_SYMBOL_GPL(hpc_iova_reserve);

int hpc_iova_release(struct hpc_device *hdev, struct hpc_iova_reserve_info *rsv_info)
{
	struct hpc_mem_heap *heap;
	int ret;

	if (!hdev || !rsv_info) {
		hpcerr("%s invalid input para\n", __func__);
		return -EINVAL;
	}

	heap = idr_find(&g_mem_ctrl.idr_head, rsv_info->idr);
	if (!heap) {
		hpcerr("heap idr: %d not found\n", rsv_info->idr);
		return -EINVAL;
	}

	ret = hpc_mem_heap_check_valid(heap);
	if (ret != 0) {
		hpcerr("heap check valid failed\n");
		return ret;
	}

	mutex_lock(&heap->mutex);

	if (heap->rsv_iova_size < rsv_info->size) {
		hpcerr("heap[%s] rsv_iova_size[0x%x] < rsv_size[0x%llx]\n", heap->pdev->name, heap->rsv_iova_size, rsv_info->size);
		mutex_unlock(&heap->mutex);
		return -EINVAL;
	}

	gen_pool_free(heap->pool, rsv_info->iova, rsv_info->size);
	heap->rsv_iova_size -= rsv_info->size;
	mutex_unlock(&heap->mutex);

	return 0;
}
EXPORT_SYMBOL_GPL(hpc_iova_release);

int hpc_boot_mem_map(struct hpc_device *hdev, struct hpc_mem_info *mem, int prot)
{
	int ret;
	struct hpc_mem_heap *heap = platform_get_drvdata(hdev->hmp_pdev);

	if ((mem->da + mem->size) > heap->region.iova) {
		hpcerr("boot mem map failed: da overflow\n");
		return -EINVAL;
	}

	ret = xring_smmu_iommu_map(heap->domain, (unsigned long)mem->da, mem->pa,
			(size_t)mem->size, prot, GFP_KERNEL);

	return ret;
}

size_t hpc_boot_mem_unmap(struct hpc_device *hdev, struct hpc_mem_info *mem)
{
	struct hpc_mem_heap *heap = platform_get_drvdata(hdev->hmp_pdev);

	if ((mem->da + mem->size) > heap->region.iova) {
		hpcerr("boot mem unmap failed: da overflow\n");
		return 0;
	}

	return xring_smmu_iommu_unmap(heap->domain, (unsigned long)mem->da, (size_t)mem->size);
}

int hpc_drm_builtin_mem_map(struct hpc_device *hdev, struct hpc_mem_info *mem, int prot)
{
	int ret;
	struct hpc_mem_heap *drm_cu_heap = platform_get_drvdata(hdev->hmp_drm_builtin_pdev);

	if ((mem->da < drm_cu_heap->region.iova) ||
		((mem->da + mem->size) >= (drm_cu_heap->region.iova + drm_cu_heap->region.size))) {
		hpcerr("drm builtin mem map failed: da overflow\n");
		return -EINVAL;
	}

	ret = xring_smmu_iommu_map(drm_cu_heap->domain, (unsigned long)mem->da, mem->pa,
			(size_t)mem->size, prot, GFP_KERNEL);
	if (ret != 0) {
		hpcerr("drm builtin mem map cu failed, ret %d\n", ret);
		return -EIO;
	}
	DUMP_PAGE_TABLE(drm_cu_heap, mem->da, mem->size);


	if (drm_cu_heap->bind_domain) {
		ret = xring_smmu_iommu_map(drm_cu_heap->bind_domain, (unsigned long)mem->da, mem->pa,
				(size_t)mem->size, prot, GFP_KERNEL);
		if (ret != 0) {
			hpcerr("drm builtin mem map cp failed, ret %d\n", ret);
			ret = -EIO;
			goto upmap_cu_heap;
		}
	} else {
		hpcerr("no cp heap is bound to the drm builtin heap\n");
		ret = -EIO;
		goto upmap_cu_heap;
	}

	return 0;

upmap_cu_heap:
	xring_smmu_iommu_unmap(drm_cu_heap->domain, (unsigned long)mem->da, (size_t)mem->size);

	return ret;
}

size_t hpc_drm_builtin_mem_unmap(struct hpc_device *hdev, struct hpc_mem_info *mem)
{
	size_t size;
	struct hpc_mem_heap *drm_cu_heap = platform_get_drvdata(hdev->hmp_drm_builtin_pdev);

	if (drm_cu_heap->bind_domain) {
		size = xring_smmu_iommu_unmap(drm_cu_heap->bind_domain, (unsigned long)mem->da, (size_t)mem->size);
		if (size != mem->size)
			hpcerr("drm builtin cp heap unmap failed, unmapped_size 0x%lx, size 0x%x\n", size, mem->size);
	}

	size = xring_smmu_iommu_unmap(drm_cu_heap->domain, (unsigned long)mem->da, (size_t)mem->size);
	if (size != mem->size)
		hpcerr("drm builtin cu heap unmap failed, unmapped_size 0x%lx, size 0x%x\n", size, mem->size);

	return size;
}

static int hpc_mem_of_parse_node(struct hpc_mem_heap *hmp, struct device *dev)
{
	struct device_node *np = dev->of_node;
	struct device_node *node = NULL;
	int ret;

	if (of_property_present(np, "iova-start")) {
		ret = of_property_read_u64(np, "iova-start", &hmp->region.iova);
		if (ret < 0) {
			hpcerr("%s get iova failed: %d\n", dev_name(dev), ret);
			return ret;
		}
	} else {
		hmp->region.iova = PAGE_SIZE;
	}

	ret = of_property_read_u64(np, "iova-len", &hmp->region.size);
	if (ret < 0) {
		hpcerr("%s get iova len failed: %d\n", dev_name(dev), ret);
		return ret;
	}

	ret = of_property_read_u32(np, "sid", &hmp->sid);
	if (ret < 0) {
		hpcerr("%s get sid failed: %d\n", dev_name(dev), ret);
		return ret;
	}

	ret = of_property_read_u32(np, "ssid", &hmp->ssid);
	if (ret < 0) {
		hpcerr("%s get ssid failed: %d\n", dev_name(dev), ret);
		return ret;
	}

	ret = of_property_read_u32(np, "dynamic", &hmp->dynamic);
	if (ret < 0) {
		hpcerr("%s get dynamic flag failed: %d\n", dev_name(dev), ret);
		return ret;
	}

	if (of_property_read_bool(np, "drm_specific"))
		hmp->drm_specific = true;
	else
		hmp->drm_specific = false;

	node = of_parse_phandle(np, "bind-smmu-dev", 0);
	if (node) {
		hmp->bind_pdev = of_find_device_by_node(node);
		of_node_put(node);
		if (!hmp->bind_pdev) {
			hpcerr("find bind-smmu-dev by node failed\n");
			return -EINVAL;
		}
	}

	return ret;
}

static int hpc_mem_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct hpc_mem_heap *hmp = NULL;
	int ret;
	int fd;

	hmp = devm_kzalloc(&pdev->dev, sizeof(*hmp), GFP_KERNEL);
	if (!hmp) {
		hpcerr("%s zalloc failed\n", dev_name(dev));
		return -ENOMEM;
	}

	ret = hpc_mem_of_parse_node(hmp, dev);
	if (ret != 0)
		return ret;

	if (hmp->region.size) {
		hmp->pool = gen_pool_create(PAGE_SHIFT, -1);

		if (!hmp->pool) {
			hpcerr("%s gen pool create failed: %d\n", dev_name(dev), ret);
			return ret;
		}

		ret = gen_pool_add(hmp->pool, hmp->region.iova, hmp->region.size, -1);
		if (ret != 0) {
			hpcerr("%s gen pool add failed: %d\n", dev_name(dev), ret);
			gen_pool_destroy(hmp->pool);
			return ret;
		}
	}

	hmp->domain = iommu_get_domain_for_dev(dev);
	if (!hmp->domain) {
		hpcerr("%s get iommu domain failed\n", dev_name(dev));
		if (hmp->pool)
			gen_pool_destroy(hmp->pool);
		return -ENODEV;
	}

	if (hmp->bind_pdev) {

		struct device *bind_dev = &hmp->bind_pdev->dev;

		hmp->bind_domain = iommu_get_domain_for_dev(bind_dev);
		if (!hmp->bind_domain) {
			hpcerr("%s get bind dev iommu domain failed\n", dev_name(dev));
			gen_pool_destroy(hmp->pool);
			return -ENODEV;
		}
	}

	if (hmp->dynamic) {
		mutex_lock(&g_mem_ctrl.dyn_heap_lock);
		fd = idr_alloc(&g_mem_ctrl.idr_head, hmp, 1, 12, GFP_KERNEL);
		if (fd < 0)
			hpcerr("%s idr alloc failed, heap id: %d\n", dev_name(dev), fd);
		mutex_unlock(&g_mem_ctrl.dyn_heap_lock);
	}

	mutex_init(&hmp->mutex);

	hmp->pdev = pdev;
	platform_set_drvdata(pdev, hmp);
	return 0;
}

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
static int hpc_mem_remove(struct platform_device *pdev)
#else
static void hpc_mem_remove(struct platform_device *pdev)
#endif
{
	struct hpc_mem_heap *hmp = platform_get_drvdata(pdev);

	mutex_destroy(&hmp->mutex);

	if (hmp->pool)
		gen_pool_destroy(hmp->pool);
#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
	return 0;
#endif
}

static const struct of_device_id hpc_mem_id_table[] = {
	{ .compatible = "xring,hpc_mem_heap" },
	{ /* Sentinel */ },
};
MODULE_DEVICE_TABLE(of, hpc_mem_id_table);

static struct platform_driver hpc_mem_driver = {
	.probe = hpc_mem_probe,
	.remove = hpc_mem_remove,
	.driver = {
		.name = "hpc-mem-dev",
		.of_match_table = of_match_ptr(hpc_mem_id_table),
	},
};

static int hpc_mem_ctrl_heap_free_all(struct hpc_mem_heap_ctrl *mem_ctrl,
		struct hpc_mem_heap_dev *hmem_dev)
{
	int ret = 0;
	struct hpc_mem_heap_info *heap_info = NULL, *tmp = NULL;

	list_for_each_entry_safe(heap_info, tmp, &hmem_dev->hmp, node) {
		ret = hpc_mem_heap_free(heap_info->id);
		if (ret != 0) {
			hpcerr("hpc heap free failed: %d\n", ret);
			continue;
		}
		mutex_lock(&hmem_dev->lock);
		list_del(&heap_info->node);
		kfree(heap_info);
		mutex_unlock(&hmem_dev->lock);
	}

	return ret;
}

static int hpc_mem_ctrl_heap_alloc(struct hpc_mem_heap_ctrl *mem_ctrl,
		struct hpc_mem_heap_dev *hmem_dev, void *argp)
{
	struct hpc_mem_heap_info *heap_info = NULL;
	struct hpc_alloc_heap_info alloc_heap_info;
	struct hpc_mem_heap *heap = NULL;
	int ret;
	int id;

	heap_info = kzalloc(sizeof(*heap_info), GFP_KERNEL);
	if (!heap_info) {
		hpcerr("malloc device heap info node failed\n");
		return -ENOMEM;
	}

#ifdef NPU_DRM_SMMU_MASTER
	ret = copy_from_user(&alloc_heap_info, argp, sizeof(alloc_heap_info));
	if (ret) {
		hpcerr("copy_to_user failed: %d\n", ret);
		goto err_idr;
	}
#else
	alloc_heap_info.drm_flag = 0;
#endif

	id = hpc_mem_heap_alloc(alloc_heap_info.drm_flag);
	if (id < 0) {
		hpcerr("hpc heap alloc failed\n");
		ret = -ENOMEM;
		goto err_idr;
	}

	alloc_heap_info.idr = id;
	heap = idr_find(&g_mem_ctrl.idr_head, alloc_heap_info.idr);
	if (!heap) {
		hpcerr("heap idr: %d not found\n", alloc_heap_info.idr);
		ret = -ENOMEM;
		goto err_idr;
	}

	alloc_heap_info.sid = heap->sid;
	alloc_heap_info.ssid = heap->ssid;
	ret = copy_to_user(argp, &alloc_heap_info, sizeof(alloc_heap_info));
	if (ret != 0) {
		hpcerr("copy_to_user failed: %d\n", ret);
		goto err_copy;
	}

	heap_info->id = alloc_heap_info.idr;
	mutex_lock(&hmem_dev->lock);
	list_add_tail(&heap_info->node, &hmem_dev->hmp);
	mutex_unlock(&hmem_dev->lock);

	return 0;

err_copy:
	hpc_mem_heap_free(alloc_heap_info.idr);

err_idr:
	kfree(heap_info);

	return ret;
}

static long hpc_mem_ctrl_ioctl(struct file *filp, unsigned int cmd,
				unsigned long arg)
{
	int ret;
	struct hpc_mem_heap_dev *hmem_dev;
	void __user *argp = (void __user *)arg;

	if (!filp->private_data) {
		hpcerr("filp->private_data is null");
		return -EPERM;
	}
	hmem_dev = filp->private_data;

	switch (cmd) {
	case _IOR('X', 0, struct hpc_alloc_heap_info):
		ret = hpc_mem_ctrl_heap_alloc(&g_mem_ctrl, hmem_dev, argp);
		break;
	default:
		hpcerr("%s: invalid cmd=%x\n", __func__, cmd);
		ret = -EINVAL;
	}
	return ret;
}

static int hpc_mem_ctrl_open(struct inode *inode, struct file *filp)
{
	struct hpc_mem_heap_dev *hmem_dev;
	int ret = 0;

	hmem_dev = devm_kzalloc(&g_mem_ctrl.pdev->dev, sizeof(*hmem_dev), GFP_KERNEL);
	if (!hmem_dev) {
		hpcerr("hpc mem dev zalloc failed\n");
		ret = -ENOMEM;
		goto err;
	}
	filp->private_data = hmem_dev;
	INIT_LIST_HEAD(&hmem_dev->hmp);
	mutex_init(&hmem_dev->lock);

err:
	return ret;
}

static int hpc_mem_ctrl_release(struct inode *inode, struct file *filp)
{
	struct hpc_mem_heap_dev *hmem_dev;
	int ret = 0;

	if (!filp->private_data) {
		hpcerr("filp->private_data is null");
		return -EPERM;
	}
	hmem_dev = filp->private_data;
	ret = hpc_mem_ctrl_heap_free_all(&g_mem_ctrl, hmem_dev);
	if (ret != 0)
		hpcerr("heap free all failed: %d\n", ret);
	devm_kfree(&g_mem_ctrl.pdev->dev, hmem_dev);

	return ret;
}

static const struct file_operations hpc_mem_ctrl_fops = {
	.owner = THIS_MODULE,
	.open = hpc_mem_ctrl_open,
	.release = hpc_mem_ctrl_release,
	.unlocked_ioctl = hpc_mem_ctrl_ioctl,
};

static int hpc_mem_ctrl_probe(struct platform_device *pdev)
{
	struct miscdevice *miscdev = NULL;
	int ret;

	g_mem_ctrl.pdev = pdev;
	mutex_init(&g_mem_ctrl.dyn_heap_lock);
	idr_init(&g_mem_ctrl.idr_head);
	ret = platform_driver_register(&hpc_mem_driver);
	if (ret) {
		hpcerr("regist mem heap driver failed");
		goto err;
	}
	ret = of_platform_populate(pdev->dev.of_node, NULL, NULL, &pdev->dev);
	if (ret) {
		hpcerr("%s probe child device failed: %d\n", dev_name(&pdev->dev), ret);
		ret = -EINVAL;
		goto err;
	}
	miscdev = &g_mem_ctrl.miscdev;
	miscdev->parent = &pdev->dev;
	miscdev->minor = MISC_DYNAMIC_MINOR;
	miscdev->name = "hpc-heap";
	miscdev->fops = &hpc_mem_ctrl_fops;
	ret = misc_register(miscdev);
	if (ret != 0) {
		hpcerr("register hpc cdev failed: %d\n", ret);
		ret = -EINVAL;
		goto err;
	}
	platform_set_drvdata(pdev, &g_mem_ctrl);

	goto out;
err:
	idr_destroy(&g_mem_ctrl.idr_head);
	mutex_destroy(&g_mem_ctrl.dyn_heap_lock);
out:
	return ret;
}

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
static int hpc_mem_ctrl_remove(struct platform_device *pdev)
#else
static void hpc_mem_ctrl_remove(struct platform_device *pdev)
#endif
{
	struct hpc_mem_heap_ctrl *mem_ctrl = NULL;

	mem_ctrl = platform_get_drvdata(pdev);
	if (mem_ctrl == NULL) {
		hpcerr("get mem ctrl error\n");
#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
		return -EINVAL;
#endif
	}
	mutex_destroy(&mem_ctrl->dyn_heap_lock);
	idr_destroy(&mem_ctrl->idr_head);
	misc_deregister(&mem_ctrl->miscdev);
	platform_driver_unregister(&hpc_mem_driver);

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
	return 0;
#endif
}

static const struct of_device_id hpc_mem_ctrl_table[] = {
	{ .compatible = "xring,hpc_heap_ctrl" },
	{ /* Sentinel */ },
};
MODULE_DEVICE_TABLE(of, hpc_mem_ctrl_table);

static struct platform_driver hpc_mem_ctrl_driver = {
	.probe = hpc_mem_ctrl_probe,
	.remove = hpc_mem_ctrl_remove,
	.driver = {
		.name = "hpc-mem-ctrl-dev",
		.of_match_table = of_match_ptr(hpc_mem_ctrl_table),
	},
};

int hpc_mem_heap_register(void)
{
	int ret = 0;

	ret = platform_driver_register(&hpc_mem_ctrl_driver);
	if (ret != 0)
		hpcerr("regist mem heap driver failed");

	return ret;
}

void hpc_mem_heap_unregister(void)
{
	platform_driver_unregister(&hpc_mem_ctrl_driver);
}
