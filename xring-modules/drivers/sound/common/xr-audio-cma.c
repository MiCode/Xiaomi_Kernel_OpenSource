// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/timer.h>
#include <linux/jiffies.h>
#include <linux/module.h>
#include <linux/debugfs.h>
#include <linux/miscdevice.h>
#include <linux/dma-mapping.h>
#include <linux/of_device.h>
#include <linux/of_address.h>
#include <linux/of_reserved_mem.h>
#include <linux/sizes.h>
#include <linux/cma.h>
#include <linux/vmalloc.h>
#include <linux/slab.h>
#include <asm/current.h>
#include <linux/sched.h>
#include <linux/err.h>
#include <linux/kthread.h>
#include <linux/iommu.h>
#include<linux/dmaengine.h>
#include <linux/dma-buf.h>
#include <linux/dma-heap.h>
#include <linux/version.h>
#include <uapi/linux/dma-heap.h>
#include <linux/proc_fs.h>
#include <linux/iommu.h>
#include <linux/platform_device.h>
#include "xr-audio-cma.h"
#include "xr-audio-log.h"
#include "xr-acore-define.h"
#include "xr-audio-memory.h"

static LIST_HEAD(audio_memory_dma_buf_list);
static DEFINE_MUTEX(audio_memory_dma_buf_lock);

#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
MODULE_IMPORT_NS(DMA_BUF);
#else
MODULE_IMPORT_NS("DMA_BUF");
#endif

dma_addr_t audio_memory_phys;
char *audio_memory_vaddr;

dma_addr_t get_audio_memory_phys(void)
{
	AUD_LOG_DBG(AUD_COMM, "audio_memory_phys =0x%llx", audio_memory_phys);
	return audio_memory_phys;
}
EXPORT_SYMBOL(get_audio_memory_phys);

char *get_audio_memory_vaddr(void)
{
	AUD_LOG_DBG(AUD_COMM, "audio_memory_vaddr =0x%llx", (uint64_t)audio_memory_vaddr);
	return audio_memory_vaddr;
}
EXPORT_SYMBOL(get_audio_memory_vaddr);

static void audio_memory_dump_sg_info(struct sg_table *sgt)
{
	struct scatterlist *sgl = NULL;
	int i = 0;

	for_each_sg(sgt->sgl, sgl, sgt->nents, i) {
		AUD_LOG_INFO(AUD_COMM, "sg phys: 0x%llx, dma_address: 0x%llx, dma_len: 0x%x",
			sg_phys(sgl), sg_dma_address(sgl), sg_dma_len(sgl));
	}
}

void xr_audio_buf_free(struct audio_memory_dma_buf *priv)
{
	dma_heap_buffer_free(priv->dma_buf);
	kfree(priv);
}
EXPORT_SYMBOL(xr_audio_buf_free);


char *xr_audio_buffer_alloc(int mem_id, struct device *dev, size_t size, dma_addr_t *dma_handle)
{
	struct xr_audio_memlayout *pdata = xr_audio_memory_pdata_get();
	int nr_pages = 0;
	struct page **pages = NULL;
	void __iomem *va_map = NULL;
	pgprot_t pgprot;
	struct xr_audio_buffer_node *node = NULL;

	if (!dev->cma_area) {
		if ((mem_id == NNE_MEM || mem_id == PCM_DUMP_MEM || mem_id == DIRECT_MEM) && pdata->huge_cma_area)
			dev->cma_area = pdata->huge_cma_area;
		else if (pdata->cma_area)
			dev->cma_area = pdata->cma_area;
	}

	void *va = dma_alloc_coherent(dev, size, dma_handle, GFP_KERNEL);

	if (IS_ERR_OR_NULL(va)) {
		AUD_LOG_ERR(AUD_COMM, "dma_alloc_coherent failed");
		return NULL;
	}

	nr_pages =  size / PAGE_SIZE;
	if (size % PAGE_SIZE != 0)
		nr_pages++;

	pages = kvmalloc_array(nr_pages, sizeof(struct page *), GFP_KERNEL);
	if (!pages) {
		AUD_LOG_ERR(AUD_COMM, "Failed to alloc page array");
		dma_free_coherent(dev, size, va, *dma_handle);
		return NULL;
	}

	for (int i = 0; i < nr_pages; i++)
		pages[i] = phys_to_page(*dma_handle + i * PAGE_SIZE);

	pgprot = pgprot_writecombine(PAGE_KERNEL);//uncached
	va_map = vmap(pages, nr_pages, VM_MAP, pgprot);
	if (!va_map) {
		AUD_LOG_ERR(AUD_COMM, "Failed to vmap memory");
		dma_free_coherent(dev, size, va, *dma_handle);
		kvfree(pages);
		return NULL;
	}

	node = kmalloc(sizeof(struct xr_audio_buffer_node), GFP_KERNEL);
	if (!node) {
		AUD_LOG_ERR(AUD_COMM, "Failed to alloc buffer node");
		vunmap(va_map);
		dma_free_coherent(dev, size, va, *dma_handle);
		kvfree(pages);
		return NULL;
	}

	node->vaddr_map = va_map;
	node->pages = pages;
	node->vaddr = va;
	node->size = size;
	node->dma_handle = *dma_handle;

	spin_lock(&xr_audio_buffer_lock);
	list_add(&node->list, &xr_audio_buffer_list);
	spin_unlock(&xr_audio_buffer_lock);

	return (char *)va_map;
}

void xr_audio_buffer_free(int mem_id, struct device *dev, size_t size, void *vaddr, dma_addr_t dma_handle)
{
	struct xr_audio_buffer_node *node, *tmp;
	unsigned int list_len;

	if (!vaddr) {
		AUD_LOG_DBG(AUD_COMM, "vaddr is NULL");
		return;
	}

	spin_lock(&xr_audio_buffer_lock);
	list_for_each_entry_safe(node, tmp, &xr_audio_buffer_list, list) {
		if (node->vaddr_map == vaddr) {

			if (node->size != size || node->dma_handle != dma_handle) {
				AUD_LOG_ERR(AUD_COMM, "mem_id:%d size:%zx %zx phy:%llx %llx", mem_id, node->size, size,
									node->dma_handle, dma_handle);
				spin_unlock(&xr_audio_buffer_lock);

				return;
			}

			list_del(&node->list);
			list_len = list_count_nodes(&xr_audio_buffer_list);
			spin_unlock(&xr_audio_buffer_lock);

			vunmap(node->vaddr_map);
			kvfree(node->pages);
			dma_free_coherent(dev, node->size, node->vaddr, node->dma_handle);

			kfree(node);
			AUD_LOG_DBG(AUD_COMM, "xr_audio_buffer_list length: %u", list_len);
			return;
		}
	}
	list_len = list_count_nodes(&xr_audio_buffer_list);
	spin_unlock(&xr_audio_buffer_lock);

	AUD_LOG_DBG(AUD_COMM, "xr_audio_buffer_list length: %u", list_len);
	AUD_LOG_DBG(AUD_COMM, "not found in buffer list, size:%zx phy: %llx", size, dma_handle);

}

static struct audio_memory_dma_buf *audio_memory_map(struct device *dev, int fd)
{
	struct audio_memory_dma_buf *priv = NULL;
	int ret = 0;

	AUD_LOG_DBG_LIM(AUD_COMM, "audio_memory");
	priv = kzalloc(sizeof(struct audio_memory_dma_buf), GFP_KERNEL);
	if (!priv) {
		AUD_LOG_ERR(AUD_COMM, "audio_memory: alloc mem for priv fail");
		return NULL;
	}

	priv->dma_buf = dma_buf_get(fd);
	if (IS_ERR(priv->dma_buf)) {
		AUD_LOG_ERR(AUD_COMM, "audio_memory: dma_buf_get fail");
		goto fail_free;
	}

	priv->attachment = dma_buf_attach(priv->dma_buf, dev);
	if (IS_ERR(priv->attachment)) {
		AUD_LOG_ERR(AUD_COMM, "audio_memory: dma_buf_attach fail");
		goto fail_put;
	}

	priv->sgt = dma_buf_map_attachment(priv->attachment, DMA_BIDIRECTIONAL);
	if (IS_ERR(priv->sgt)) {
		AUD_LOG_ERR(AUD_COMM, "audio_memory: dma_buf_map_attachment fail");
		goto fail_detach;
	}

	audio_memory_dump_sg_info(priv->sgt);

	/* map to kernel and access the mem */
	ret = dma_buf_vmap(priv->dma_buf, &priv->map);
	if (ret != 0) {
		AUD_LOG_ERR(AUD_COMM, "audio_memory: dma_buf_vmap fail");
		goto fail_unmap;
	}

	priv->fd = fd;
	priv->buf = (char *)priv->map.vaddr;
	priv->len = sg_dma_len(priv->sgt->sgl);
	priv->src_dma_addr = sg_dma_address(priv->sgt->sgl);
	audio_memory_phys = priv->src_dma_addr;
	audio_memory_vaddr = priv->buf;
	memset(priv->buf, 0, priv->len);
	AUD_LOG_DBG_LIM(AUD_COMM, "priv->len=%d priv->buf=0x%llx",
		priv->len, (uint64_t)priv->buf);
	return priv;

fail_unmap:
	dma_buf_unmap_attachment(priv->attachment, priv->sgt, DMA_BIDIRECTIONAL);
fail_detach:
	dma_buf_detach(priv->dma_buf, priv->attachment);
fail_put:
	dma_buf_put(priv->dma_buf);
fail_free:
	kfree(priv);

	return NULL;
}

static long audio_memory_ioctl(struct file *file, unsigned int ioctl,
			unsigned long arg)
{
	long ret = 0;
	int dmabuf_fd = 0;
	struct miscdevice *misc_dev = file->private_data;
	struct audio_memory_dma_buf *priv = NULL;

	AUD_LOG_INFO_LIM(AUD_COMM, "ioctl = %d", ioctl);
	if (copy_from_user(&dmabuf_fd, (int __user *)arg,
			sizeof(dmabuf_fd))) {
		AUD_LOG_ERR(AUD_COMM, "audio_memory: copy_from_user fail");
		return -1;
	}
	AUD_LOG_INFO(AUD_COMM, "dmabuf_fd = %d", dmabuf_fd);
	priv = audio_memory_map(misc_dev->parent, dmabuf_fd);

	return ret;
}

static const struct file_operations audio_memory_fops = {
	.owner          = THIS_MODULE,
	.unlocked_ioctl = audio_memory_ioctl,
#ifdef CONFIG_COMPAT
	.compat_ioctl   = audio_memory_ioctl,
#endif
};

static struct miscdevice audio_memory_misc = {
	.minor          = MISC_DYNAMIC_MINOR,
	.name           = "audio_memory",
	.fops           = &audio_memory_fops,
};

static int xr_audio_find_huge_cma_cb(struct cma *cma, void *data)
{
	struct xr_audio_memlayout *pdata = data;

	if (!strcmp(cma_get_name(cma), "adsp_share_gcma2")) {
		pdata->cma_area = cma;
		return 1;
	}

	return 0;
}

static int xr_audio_find_huge_cma(void)
{
	struct xr_audio_memlayout *pdata = xr_audio_memory_pdata_get();
	int ret;

	ret = cma_for_each_area(xr_audio_find_huge_cma_cb, pdata);
	if (ret == 1) {
		AUD_LOG_INFO(AUD_COMM, "found huge_cma_area: %s",
				cma_get_name(pdata->cma_area));
		return 0;
	}

	AUD_LOG_ERR(AUD_COMM, "failed to find adsp_share_gcma");
	return -1;
}

static int xr_audio_cma_probe(struct platform_device *pdev)
{
	int ret = 0;

	ret = misc_register(&audio_memory_misc);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "misc_register fail, ret=%d", ret);
		return -1;
	}
	audio_memory_misc.parent = &pdev->dev;

	struct device *dev = &pdev->dev;
	struct xr_audio_memlayout *pdata = xr_audio_memory_pdata_get();

	ret = xr_audio_reserved_mem_init();
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "Failed to init rsv_mem_adsp_share");
		return ret;
	}

	ret = xr_audio_find_huge_cma();
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "Failed to find cma");
		return ret;
	}

	ret = of_reserved_mem_device_init(dev);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "Failed to init reserved_mem for device");
		return ret;
	}

	pdata->huge_cma_area = dev->cma_area;


	/*
	 * don't check return value here, sometimes user forget to insmod
	 * carveout_heap.ko or don't need to test carveout heap, here will not
	 * cause error and will continue other test
	 */

	mutex_init(&audio_memory_dma_buf_lock);
	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_audio_cma_remove(struct platform_device *pdev)
{
	misc_deregister(&audio_memory_misc);
}
#else
static int xr_audio_cma_remove(struct platform_device *pdev)
{
	misc_deregister(&audio_memory_misc);
	return 0;
}
#endif

static const struct of_device_id xr_audio_cma_dt_match[] = {
	{.compatible = "xring,xr-audio-cma"},
	{}
};

static struct platform_driver xr_audio_cma_driver = {
	.probe  = xr_audio_cma_probe,
	.remove = xr_audio_cma_remove,
	.driver = {
		.name = "xr-audio-cma",
		.owner = THIS_MODULE,
		.of_match_table = xr_audio_cma_dt_match,
		.suppress_bind_attrs = true,
	},
};

int __init xr_audio_cma_init(void)
{
	return platform_driver_register(&xr_audio_cma_driver);
}

void xr_audio_cma_exit(void)
{
	platform_driver_unregister(&xr_audio_cma_driver);
}

/* Module information */
MODULE_DESCRIPTION("XRING AUDIO COMMON CMA");
MODULE_LICENSE("Dual BSD/GPL");
