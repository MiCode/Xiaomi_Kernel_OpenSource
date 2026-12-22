// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2015-2017, 2019-2021 Linaro Limited
 */
#define pr_fmt(fmt) "[" KBUILD_MODNAME "][%s:%d]" fmt, __func__, __LINE__

#include <linux/anon_inodes.h>
#include <linux/device.h>
#include <linux/idr.h>
#include <linux/mm.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/uio.h>
#include <linux/highmem.h>
#include <linux/uio.h>
#include <linux/version.h>
#include "tee_drv.h"
#include "tee_private.h"
#include "../optee_private.h"
#include "../tee_bench.h"

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 12, 0))
#include <linux/vmalloc.h>
#endif

static void shm_put_kernel_pages(struct page **pages, size_t page_count)
{
	size_t n;

	for (n = 0; n < page_count; n++)
		put_page(pages[n]);
}

static int shm_get_kernel_pages(unsigned long start, size_t page_count,
				struct page **pages)
{
	struct page *page;
	size_t n;

	if (WARN_ON_ONCE(is_kmap_addr((void *)start))) {
		pr_err("addr is error\n");
		return -EINVAL;
	}

	if (is_vmalloc_addr((void *)start)) {
		struct page *page;

		for (n = 0; n < page_count; n++) {
			page = vmalloc_to_page((void *)(start + PAGE_SIZE * n));
			if (!page) {
				pr_err("vmalloc_to_page is error\n");
				return -ENOMEM;
			}

			get_page(page);
			pages[n] = page;
		}

	}  else {
		page = virt_to_page((void *)start);
		for (n = 0; n < page_count; n++) {
			pages[n] = page + n;
			get_page(pages[n]);
		}
	}

	return page_count;
}

static void release_registered_pages(struct tee_shm *shm)
{
	if (shm->pages && shm->num_pages != 0) {
		if (shm->flags & TEE_SHM_USER_MAPPED)
			unpin_user_pages(shm->pages, shm->num_pages);
		else
			shm_put_kernel_pages(shm->pages, shm->num_pages);
	}

	kfree(shm->pages);
}

static void tee_shm_release(struct tee_device *teedev, struct tee_shm *shm)
{
	if (shm->flags & TEE_SHM_POOL) {
		struct tee_shm_pool_mgr *poolm;

		if (shm->flags & TEE_SHM_DMA_BUF)
			poolm = teedev->pool->dma_buf_mgr;
		else
			poolm = teedev->pool->private_mgr;

		poolm->ops->free(poolm, shm);
	} else if (shm->flags & TEE_SHM_REGISTER) {
		int rc = teedev->desc->ops->shm_unregister(shm->ctx, shm);

		if (rc)
			dev_err(teedev->dev.parent,
				"unregister shm failed: %d", rc);

		release_registered_pages(shm);
		if (shm->flags & TEE_SHM_USER_KERNEL_MAPPED)
			vfree(shm->kaddr);
	}

	if (memcmp(teedev->name, "tee0", strlen("tee0")) == 0)
		teedev_ctx_put(shm->ctx);

	kfree(shm);

	if (memcmp(teedev->name, "tee0", strlen("tee0")) == 0)
		tee_device_put(teedev);
}

struct tee_shm *tee_shm_alloc(struct tee_context *ctx, size_t size, u32 flags)
{
	struct tee_device *teedev = ctx->teedev;
	struct tee_shm_pool_mgr *poolm = NULL;
	struct tee_shm *shm;
	void *ret;
	int rc;

	if (!(flags & TEE_SHM_MAPPED)) {
		dev_err(teedev->dev.parent,
			"only mapped allocations supported\n");
		return ERR_PTR(-EINVAL);
	}

	if ((flags & ~(TEE_SHM_MAPPED | TEE_SHM_DMA_BUF | TEE_SHM_PRIV))) {
		dev_err(teedev->dev.parent, "invalid shm flags 0x%x", flags);
		return ERR_PTR(-EINVAL);
	}

	if (memcmp(teedev->name, "tee0", strlen("tee0")) == 0) {
		if (!tee_device_get(teedev))
			return ERR_PTR(-EINVAL);
	} else {
		if (!teedev)
			return ERR_PTR(-EINVAL);
	}

	if (!teedev->pool) {
		/* teedev has been detached from driver */
		ret = ERR_PTR(-EINVAL);
		goto err_dev_put;
	}

	shm = kzalloc(sizeof(*shm), GFP_KERNEL);
	if (!shm) {
		dev_err(teedev->dev.parent, "shm alloc is failed\n");
		ret = ERR_PTR(-ENOMEM);
		goto err_dev_put;
	}

	refcount_set(&shm->refcount, 1);
	shm->flags = flags | TEE_SHM_POOL;
	shm->ctx = ctx;
	if (flags & TEE_SHM_DMA_BUF)
		poolm = teedev->pool->dma_buf_mgr;
	else
		poolm = teedev->pool->private_mgr;

	rc = poolm->ops->alloc(poolm, shm, size);
	if (rc) {
		dev_err(teedev->dev.parent, "shm alloc is failed\n");
		ret = ERR_PTR(rc);
		goto err_kfree;
	}

	if (flags & TEE_SHM_DMA_BUF) {
		mutex_lock(&teedev->mutex);
		shm->id = idr_alloc(&teedev->idr, shm, 1, 0, GFP_KERNEL);
		mutex_unlock(&teedev->mutex);
		if (shm->id < 0) {
			ret = ERR_PTR(shm->id);
			goto err_pool_free;
		}
	}

	if (memcmp(teedev->name, "tee0", strlen("tee0")) == 0)
		teedev_ctx_get(ctx);

	return shm;
err_pool_free:
	poolm->ops->free(poolm, shm);
err_kfree:
	kfree(shm);
err_dev_put:
	if (memcmp(teedev->name, "tee0", strlen("tee0")) == 0)
		tee_device_put(teedev);
	return ret;
}
EXPORT_SYMBOL_GPL(tee_shm_alloc);

/**
 * tee_shm_alloc_kernel_buf() - Allocate shared memory for kernel buffer
 * @ctx:	Context that allocates the shared memory
 * @size:	Requested size of shared memory
 *
 * The returned memory registered in secure world and is suitable to be
 * passed as a memory buffer in parameter argument to
 * tee_client_invoke_func(). The memory allocated is later freed with a
 * call to tee_shm_free().
 *
 * @returns a pointer to 'struct tee_shm'
 */
struct tee_shm *tee_shm_alloc_kernel_buf(struct tee_context *ctx, size_t size)
{
	return tee_shm_alloc(ctx, size, TEE_SHM_MAPPED);
}
EXPORT_SYMBOL_GPL(tee_shm_alloc_kernel_buf);

struct tee_shm *tee_shm_register(struct tee_context *ctx, unsigned long addr,
				 size_t length, u32 flags)
{
	struct tee_device *teedev;
	const u32 req_user_flags = TEE_SHM_DMA_BUF | TEE_SHM_USER_MAPPED;
	const u32 req_kernel_flags = TEE_SHM_DMA_BUF | TEE_SHM_KERNEL_MAPPED;
	const u32 req_user_kernel_flags = TEE_SHM_DMA_BUF | TEE_SHM_KERNEL_MAPPED | TEE_SHM_USER_KERNEL_MAPPED;
	struct tee_shm *shm;
	unsigned long start;
	size_t num_pages;
	void *ret;
	int rc;

	if (ctx == NULL) {
		pr_err("ctx is failed\n");
		return ERR_PTR(-EINVAL);
	}

	teedev = ctx->teedev;

	mitee_bench_timestamp(0, "tee_shm_register enter");

	if (flags != req_user_flags && flags != req_kernel_flags && flags != req_user_kernel_flags) {
		pr_err("flags is failed (0x%x)\n", flags);
		return ERR_PTR(-ENOTSUPP);
	}

	if (memcmp(teedev->name, "tee0", strlen("tee0")) == 0) {
		if (!tee_device_get(teedev)) {
			pr_err("tee_device_get is failed\n");
			return ERR_PTR(-EINVAL);
		}
	} else {
		if (!teedev)
			return ERR_PTR(-EINVAL);
	}

	if (!teedev->desc->ops->shm_register ||
	    !teedev->desc->ops->shm_unregister) {
		pr_err("ops is failed\n");
		tee_device_put(teedev);
		return ERR_PTR(-ENOTSUPP);
	}

	if (memcmp(teedev->name, "tee0", strlen("tee0")) == 0)
		teedev_ctx_get(ctx);

	shm = kzalloc(sizeof(*shm), GFP_NOIO);
	if (!shm) {
		pr_err("shm alloc is failed\n");
		ret = ERR_PTR(-ENOMEM);
		goto err;
	}

	if (length & (PAGE_SIZE - 1))
		pr_warn("length: %lx is not page aligned.\n", length);

	refcount_set(&shm->refcount, 1);
	shm->flags = flags | TEE_SHM_REGISTER;
	shm->ctx = ctx;
	shm->id = -1;
	addr = untagged_addr(addr);
	start = rounddown(addr, PAGE_SIZE);
	shm->offset = addr - start;
	shm->size = length;
	num_pages = (roundup(addr + length, PAGE_SIZE) - start) / PAGE_SIZE;
	shm->pages = kcalloc(num_pages, sizeof(*shm->pages), GFP_NOIO);
	if (!shm->pages) {
		pr_err("shm->pages alloc is failed. num_pages: %lx\n", num_pages);
		ret = ERR_PTR(-ENOMEM);
		goto err;
	}

	if (flags & TEE_SHM_USER_MAPPED)
		rc = pin_user_pages_fast(start, num_pages, FOLL_WRITE,
					 shm->pages);
	else
		rc = shm_get_kernel_pages(start, num_pages, shm->pages);
	if (rc > 0)
		shm->num_pages = rc;
	if (rc != num_pages) {
		if (rc >= 0)
			rc = -ENOMEM;
		pr_err("rc = 0x%x num_pages = 0x%zx\n", rc, num_pages);
		ret = ERR_PTR(rc);
		goto err;
	}

	if (shm->num_pages == 0) {
		pr_err("shm->num_pages is failed\n");
		ret = ERR_PTR(-ENOMEM);
		goto err;
	}

	mutex_lock(&teedev->mutex);
	shm->id = idr_alloc(&teedev->idr, shm, 1, 0, GFP_NOIO);
	mutex_unlock(&teedev->mutex);

	if (shm->id < 0) {
		pr_err("shm->id is failed\n");
		ret = ERR_PTR(shm->id);
		goto err;
	}

	rc = teedev->desc->ops->shm_register(ctx, shm, shm->pages,
					     shm->num_pages, start);
	if (rc) {
		pr_err("shm_register is failed\n");
		ret = ERR_PTR(rc);
		goto err;
	}

	mitee_bench_timestamp(0, "tee_shm_register exit");
	return shm;
err:
	if (shm) {
		if (shm->id >= 0) {
			mutex_lock(&teedev->mutex);
			idr_remove(&teedev->idr, shm->id);
			mutex_unlock(&teedev->mutex);
		}
		release_registered_pages(shm);
	}
	kfree(shm);
	teedev_ctx_put(ctx);
	if (memcmp(teedev->name, "tee0", strlen("tee0")) == 0)
		tee_device_put(teedev);
	return ret;
}
EXPORT_SYMBOL_GPL(tee_shm_register);

/**
 * tee_shm_register_kernel_buf() - Register kernel memory to be shared with
 *				   secure world
 * @ctx:	Context that registers the shared memory
 * @addr:	The buffer
 * @length:	Length of the buffer
 *
 * @returns a pointer to 'struct tee_shm'
 */

struct tee_shm *tee_shm_register_kernel_buf(struct tee_context *ctx,
					    void *addr, size_t length)
{
	u32 flags = TEE_SHM_DMA_BUF | TEE_SHM_KERNEL_MAPPED;

	return tee_shm_register(ctx, (unsigned long)addr, length, flags);
}
EXPORT_SYMBOL_GPL(tee_shm_register_kernel_buf);

static int tee_shm_fop_release(struct inode *inode, struct file *filp)
{
	tee_shm_put(filp->private_data);
	return 0;
}

static int tee_shm_fop_mmap(struct file *filp, struct vm_area_struct *vma)
{
	struct tee_shm *shm = filp->private_data;
	size_t size = vma->vm_end - vma->vm_start;
	int ret;

	/* Refuse sharing shared memory provided by application */
	if (shm->flags & TEE_SHM_USER_MAPPED) {
		pr_err("flag is 0x%x\n", shm->flags);
		return -EINVAL;
	}

	if (shm->flags & TEE_SHM_USER_KERNEL_MAPPED) {
		for (int i = 0; i < shm->num_pages; i++) {
			ret = remap_pfn_range(vma, vma->vm_start + i * PAGE_SIZE, page_to_pfn(shm->pages[i]),
			       PAGE_SIZE, vma->vm_page_prot);
			if (ret) {
				pr_err("remap_pfn_range is error\n");
				return ret;
			}
		}
		return 0;

	} else {
		/* check for overflowing the buffer's size */
		if (vma->vm_pgoff + vma_pages(vma) > shm->size >> PAGE_SHIFT) {
			pr_err("val is error\n");
			return -EINVAL;
		}
		return remap_pfn_range(vma, vma->vm_start, shm->paddr >> PAGE_SHIFT,
					size, vma->vm_page_prot);
	}
}

static const struct file_operations tee_shm_fops = {
	.owner = THIS_MODULE,
	.release = tee_shm_fop_release,
	.mmap = tee_shm_fop_mmap,
};

/**
 * tee_shm_get_fd() - Increase reference count and return file descriptor
 * @shm:	Shared memory handle
 * @returns user space file descriptor to shared memory
 */
int tee_shm_get_fd(struct tee_shm *shm)
{
	int fd;

	if (!(shm->flags & TEE_SHM_DMA_BUF)) {
		pr_err("flag is 0x%x\n", shm->flags);
		return -EINVAL;
	}

	/* matched by tee_shm_put() in tee_shm_op_release() */
	refcount_inc(&shm->refcount);
	fd = anon_inode_getfd("tee_shm", &tee_shm_fops, shm, O_RDWR);
	if (fd < 0) {
		pr_err("fd is error\n");
		tee_shm_put(shm);
	}
	return fd;
}

/**
 * tee_shm_free() - Free shared memory
 * @shm:	Handle to shared memory to free
 */
void tee_shm_free(struct tee_shm *shm)
{
	tee_shm_put(shm);
}
EXPORT_SYMBOL_GPL(tee_shm_free);

#ifdef DEBUG
static int idr_dump_id(int id, void *p, void *_data)
{
	pr_info("dump id: %d\n", id);
	return 0;
}
#endif

void tee_suppl_shm_free(struct tee_shm *shm)
{
	bool do_release = false;
	struct tee_device *teedev = get_optee_drv_state()->supp_teedev;
#ifdef DEBUG
	pr_info("TEE Dead shm free, dump idr:\n");
	idr_for_each(&teedev->idr, idr_dump_id, 0);
#endif
	if (!idr_find(&teedev->idr, shm->id)) {
		pr_err("Not suppl shm!!!\n");
		return;
	}

	mutex_lock(&teedev->mutex);
	if (refcount_dec_and_test(&shm->refcount)) {
		/*
		 * refcount has reached 0, we must now remove it from the
		 * IDR before releasing the mutex. This will guarantee that
		 * the refcount_inc() in tee_shm_get_from_id() never starts
		 * from 0.
		 */
		if (shm->flags & TEE_SHM_DMA_BUF)
			idr_remove(&teedev->idr, shm->id);
		do_release = true;
	} else {
		pr_err("Should release but not!!!\n");
	}
	mutex_unlock(&teedev->mutex);

	if (do_release)
		tee_shm_release(teedev, shm);
}

/**
 * tee_shm_va2pa() - Get physical address of a virtual address
 * @shm:	Shared memory handle
 * @va:		Virtual address to tranlsate
 * @pa:		Returned physical address
 * @returns 0 on success and < 0 on failure
 */
int tee_shm_va2pa(struct tee_shm *shm, void *va, phys_addr_t *pa)
{
	if (!(shm->flags & TEE_SHM_MAPPED)) {
		pr_err("flag is 0x%x\n", shm->flags);
		return -EINVAL;
	}
	/* Check that we're in the range of the shm */
	if ((char *)va < (char *)shm->kaddr) {
		pr_err("addr is error\n");
		return -EINVAL;
	}
	if ((char *)va >= ((char *)shm->kaddr + shm->size)) {
		pr_err("va is error\n");
		return -EINVAL;
	}

	return tee_shm_get_pa(
		shm, (unsigned long)va - (unsigned long)shm->kaddr, pa);
}
EXPORT_SYMBOL_GPL(tee_shm_va2pa);

/**
 * tee_shm_pa2va() - Get virtual address of a physical address
 * @shm:	Shared memory handle
 * @pa:		Physical address to tranlsate
 * @va:		Returned virtual address
 * @returns 0 on success and < 0 on failure
 */
int tee_shm_pa2va(struct tee_shm *shm, phys_addr_t pa, void **va)
{
	if (!(shm->flags & TEE_SHM_MAPPED)) {
		pr_err("flag is 0x%x\n", shm->flags);
		return -EINVAL;
	}
	/* Check that we're in the range of the shm */
	if (pa < shm->paddr) {
		pr_err("pa is error\n");
		return -EINVAL;
	}
	if (pa >= (shm->paddr + shm->size)) {
		pr_err("pa is error\n");
		return -EINVAL;
	}

	if (va) {
		void *v = tee_shm_get_va(shm, pa - shm->paddr);

		if (IS_ERR(v)) {
			pr_err("get va is error\n");
			return PTR_ERR(v);
		}
		*va = v;
	}
	return 0;
}
EXPORT_SYMBOL_GPL(tee_shm_pa2va);

/**
 * tee_shm_get_va() - Get virtual address of a shared memory plus an offset
 * @shm:	Shared memory handle
 * @offs:	Offset from start of this shared memory
 * @returns virtual address of the shared memory + offs if offs is within
 *	the bounds of this shared memory, else an ERR_PTR
 */
void *tee_shm_get_va(struct tee_shm *shm, size_t offs)
{
	if (!(shm->flags & TEE_SHM_MAPPED)) {
		pr_err("flag is 0x%x\n", shm->flags);
		return ERR_PTR(-EINVAL);
	}
	if (offs >= shm->size) {
		pr_err("offs is error\n");
		return ERR_PTR(-EINVAL);
	}
	return (char *)shm->kaddr + offs;
}
EXPORT_SYMBOL_GPL(tee_shm_get_va);

/**
 * tee_shm_get_pa() - Get physical address of a shared memory plus an offset
 * @shm:	Shared memory handle
 * @offs:	Offset from start of this shared memory
 * @pa:		Physical address to return
 * @returns 0 if offs is within the bounds of this shared memory, else an
 *	error code.
 */
int tee_shm_get_pa(struct tee_shm *shm, size_t offs, phys_addr_t *pa)
{
	if (offs >= shm->size) {
		pr_err("offs is error\n");
		return -EINVAL;
	}
	if (pa)
		*pa = shm->paddr + offs;
	return 0;
}
EXPORT_SYMBOL_GPL(tee_shm_get_pa);

/**
 * tee_shm_get_from_id() - Find shared memory object and increase reference
 * count
 * @ctx:	Context owning the shared memory
 * @id:		Id of shared memory object
 * @returns a pointer to 'struct tee_shm' on success or an ERR_PTR on failure
 */
struct tee_shm *tee_shm_get_from_id(struct tee_context *ctx, int id)
{
	struct tee_device *teedev;
	struct tee_shm *shm;

	if (!ctx)
		return ERR_PTR(-EINVAL);

	teedev = ctx->teedev;
	mutex_lock(&teedev->mutex);
	shm = idr_find(&teedev->idr, id);
	/*
	 * If the tee_shm was found in the IDR it must have a refcount
	 * larger than 0 due to the guarantee in tee_shm_put() below. So
	 * it's safe to use refcount_inc().
	 */
	if (!shm || shm->ctx != ctx)
		shm = ERR_PTR(-EINVAL);
	else
		refcount_inc(&shm->refcount);
	mutex_unlock(&teedev->mutex);
	return shm;
}
EXPORT_SYMBOL_GPL(tee_shm_get_from_id);

/**
 * tee_shm_put() - Decrease reference count on a shared memory handle
 * @shm:	Shared memory handle
 */
void tee_shm_put(struct tee_shm *shm)
{
	if (!shm || !shm->ctx || !shm->ctx->teedev) {
		pr_err("shm is error\n");
		return;
	}
	struct tee_device *teedev = shm->ctx->teedev;
	bool do_release = false;

	mutex_lock(&teedev->mutex);
	if (refcount_dec_and_test(&shm->refcount)) {
		/*
		 * refcount has reached 0, we must now remove it from the
		 * IDR before releasing the mutex. This will guarantee that
		 * the refcount_inc() in tee_shm_get_from_id() never starts
		 * from 0.
		 */
		if (shm->flags & TEE_SHM_DMA_BUF)
			idr_remove(&teedev->idr, shm->id);
		do_release = true;
	}
	mutex_unlock(&teedev->mutex);

	if (do_release)
		tee_shm_release(teedev, shm);
}
EXPORT_SYMBOL_GPL(tee_shm_put);

struct tee_ldm *tee_ldm_register(struct tee_context *ctx, unsigned long addr,
				 size_t length, u32 flags)
{
	struct tee_device *teedev;
	const u32 req_kernel_flags = TEE_LDM_DMA_BUF | TEE_LDM_KERNEL_MAPPED;
	struct tee_shm *ldm;
	unsigned long start;
	size_t num_pages;
	void *ret;
	int rc;

	if (ctx == NULL) {
		pr_err("ctx is failed\n");
		return ERR_PTR(-EINVAL);
	}

	teedev = ctx->teedev;

	if (flags != req_kernel_flags) {
		pr_err("flags is failed (0x%x)\n", flags);
		return ERR_PTR(-ENOTSUPP);
	}

	if (!tee_device_get(teedev)) {
		pr_err("tee_device_get is failed\n");
		return ERR_PTR(-EINVAL);
	}

	if (!teedev->desc->ops->ldm_register) {
		pr_err("ops is failed\n");
		tee_device_put(teedev);
		return ERR_PTR(-ENOTSUPP);
	}

	teedev_ctx_get(ctx);

	ldm = kzalloc(sizeof(*ldm), GFP_KERNEL);
	if (!ldm) {
		ret = ERR_PTR(-ENOMEM);
		goto err;
	}

	if (length & (PAGE_SIZE - 1))
		pr_warn("length: %lx is not page aligned.\n", length);

	refcount_set(&ldm->refcount, 1);
	/* we share the process with ffa shared memory */
	ldm->flags = flags | TEE_SHM_REGISTER;
	ldm->ctx = ctx;
	ldm->id = -1;
	addr = untagged_addr(addr);
	start = rounddown(addr, PAGE_SIZE);
	ldm->offset = addr - start;
	ldm->size = length;
	num_pages = (roundup(addr + length, PAGE_SIZE) - start) / PAGE_SIZE;
	ldm->pages = kcalloc(num_pages, sizeof(*ldm->pages), GFP_KERNEL);
	if (!ldm->pages) {
		pr_err("ldm->pages alloc is failed. num_pages: %lx\n", num_pages);
		ret = ERR_PTR(-ENOMEM);
		goto err;
	}

	rc = shm_get_kernel_pages(start, num_pages, ldm->pages);
	if (rc > 0)
		ldm->num_pages = rc;
	if (rc != num_pages) {
		if (rc >= 0)
			rc = -ENOMEM;
		pr_err("rc = 0x%x num_pages = 0x%zx\n", rc, num_pages);
		ret = ERR_PTR(rc);
		goto err;
	}

	mutex_lock(&teedev->mutex);
	ldm->id = idr_alloc(&teedev->idr, ldm, 1, 0, GFP_KERNEL);
	mutex_unlock(&teedev->mutex);

	if (ldm->id < 0) {
		pr_err("ldm->id is failed\n");
		ret = ERR_PTR(ldm->id);
		goto err;
	}

	rc = teedev->desc->ops->ldm_register(ctx, ldm, ldm->pages,
					     ldm->num_pages, start);
	if (rc) {
		pr_err("ldm_register is failed\n");
		ret = ERR_PTR(rc);
		goto err;
	}

	return (struct tee_ldm *)ldm;
err:
	if (ldm) {
		if (ldm->id >= 0) {
			mutex_lock(&teedev->mutex);
			idr_remove(&teedev->idr, ldm->id);
			mutex_unlock(&teedev->mutex);
		}
		release_registered_pages(ldm);
	}
	kfree(ldm);
	teedev_ctx_put(ctx);
	tee_device_put(teedev);
	return ret;
}
EXPORT_SYMBOL_GPL(tee_ldm_register);

/**
 * tee_ldm_free() - Free leded memory
 * @shm:	Handle to shared memory to free
 */
void tee_ldm_free(struct tee_ldm *ldm)
{
	tee_shm_put((struct tee_shm *)ldm);
}
EXPORT_SYMBOL_GPL(tee_ldm_free);

int lend_memory_register(struct tee_context *ctx, struct sg_table *sgt, uint32_t size_aligned, uint64_t *mem_handle)
{
	struct tee_device *teedev;
	int rc = 0;

	if (ctx == NULL) {
		pr_err("ctx is failed\n");
		return -EINVAL;
	}

	teedev = ctx->teedev;

	if (!tee_device_get(teedev)) {
		pr_err("tee_device_get is failed\n");
		return -EINVAL;
	}

	if (!teedev->desc->ops->lend_memory_register) {
		pr_err("ops is failed\n");
		tee_device_put(teedev);
		return -ENOTSUPP;
	}

	teedev_ctx_get(ctx);

	rc = teedev->desc->ops->lend_memory_register(ctx, sgt, size_aligned, mem_handle);
	if (rc) {
		pr_err("ldm_register is failed\n");
		goto err;
	}

err:
	teedev_ctx_put(ctx);
	tee_device_put(teedev);
	return rc;
}
EXPORT_SYMBOL_GPL(lend_memory_register);

int lend_memory_free(struct tee_context *ctx, uint64_t mem_handle)
{
	struct tee_device *teedev;
	int rc = 0;

	if (ctx == NULL) {
		pr_err("ctx is failed\n");
		return -EINVAL;
	}

	teedev = ctx->teedev;

	if (!tee_device_get(teedev)) {
		pr_err("tee_device_get is failed\n");
		return -EINVAL;
	}

	if (!teedev->desc->ops->lend_memory_free) {
		pr_err("ops is failed\n");
		tee_device_put(teedev);
		return -ENOTSUPP;
	}

	teedev_ctx_get(ctx);

	rc = teedev->desc->ops->lend_memory_free(ctx, mem_handle);
	if (rc)
		goto err;

err:
	teedev_ctx_put(ctx);
	tee_device_put(teedev);
	return rc;
}
EXPORT_SYMBOL_GPL(lend_memory_free);
