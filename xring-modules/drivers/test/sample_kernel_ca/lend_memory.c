// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2015, Linaro Limited
 * Copyright (C) 2021 XiaoMi, Inc.
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/gfp.h>
#include <linux/kernel.h>
#include <linux/scatterlist.h>
#include <linux/slab.h>
#include <tee_drv.h>
#include <linux/uuid.h>
#include "sample_ca.h"
#include <linux/random.h>
#include <linux/hw_random.h>
#include <linux/version.h>

#define TA_UUID \
	UUID_INIT(0x8c0841f3, 0xabd8, 0x4b19, 0x81, 0x5f, 0x50, 0x4f, 0x12, 0x86, 0x5a, 0xef)

static struct sample_kernel_ca_private g_pvt_data;
static unsigned int get_random_range(unsigned int min, unsigned int max);

static int mitee_ctx_match(struct tee_ioctl_version_data *ver, const void *data)
{
	if (ver->impl_id == TEE_IMPL_ID_OPTEE)
		return 1;
	else
		return 0;
}

static int initialize_pvt_data(void)
{
	struct tee_ioctl_open_session_arg sess_arg;
	int ret = 0;

	memset(&sess_arg, 0, sizeof(sess_arg));

	/* Open context with MITEE driver */
	g_pvt_data.ctx = tee_client_open_context(NULL, mitee_ctx_match, NULL, NULL);
	if (IS_ERR(g_pvt_data.ctx)) {
		pr_err("tee_client_open_context error\n");
		return -ENODEV;
	}

	/* Open session with sample_test TA */
	export_uuid(sess_arg.uuid, &TA_UUID);
	sess_arg.clnt_login = TEE_IOCTL_LOGIN_REE_KERNEL;
	sess_arg.num_params = 0;

	ret = tee_client_open_session(g_pvt_data.ctx, &sess_arg, NULL);
	if ((ret < 0) || (sess_arg.ret != 0)) {
		pr_err("tee_client_open_session error: %x, %x\n", ret, sess_arg.ret);
		tee_client_close_context(g_pvt_data.ctx);
		return -EINVAL;
	}

	g_pvt_data.session = sess_arg.session;
	return 0;
}

static void finish_pvt_data(void)
{
	tee_client_close_session(g_pvt_data.ctx, g_pvt_data.session);
	tee_client_close_context(g_pvt_data.ctx);
}

struct mem_desc {
	struct sg_table *sgt;
	uint64_t global_id;
	uint32_t mem_size;
	struct list_head node;
};

struct mitee_dynamic_mem_queue {
	struct list_head mem_node;
	struct mutex mem_mut;
};

struct mitee_sgl_page {
	struct page *pages;
	uint32_t order;
};

struct mitee_page_frag_entry {
	struct mitee_sgl_page sgl_pages;
	struct list_head node;
};

struct mitee_page_fragment {
	uint32_t n_entries;
	struct list_head page_node;
};

static void mitee_free_memory_sgt(uint32_t mem_size, struct sg_table *sgt)
{
	struct scatterlist *sg = NULL;
	int i;
	uint32_t total_size = 0;

	for_each_sg(sgt->sgl, sg, sgt->orig_nents, i) {
		if (sg_page(sg)) {
			__free_pages(sg_page(sg), get_order(sg->length));
			total_size += sg->length;
		}
	}

	if (mem_size != total_size)
		pr_err("mitee dynamic mem: error, sgt(0x%x) not compatible with target(0x%x)\n", total_size, mem_size);

	sg_free_table(sgt);
	kfree(sgt);
}

static int mitee_alloc_memory_sgt(uint32_t mem_size, struct sg_table **out_sgt)
{
	int index, rc;
	uint32_t left_size = mem_size;
	struct page *pages = NULL;
	struct mitee_page_fragment page_frag = { .n_entries = 0 };
	struct mitee_page_frag_entry *tmp_page_frag_entry = NULL;
	struct mitee_page_frag_entry *tmp = NULL;
	struct sg_table *sgt = NULL;
	struct scatterlist *sg = NULL;

	INIT_LIST_HEAD(&page_frag.page_node);

#if (KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE)
	for (index = MAX_ORDER - 1; index >= 0; index--) {
#else
	for (index = MAX_PAGE_ORDER - 1; index >= 0; index--) {
#endif
		while (left_size >= (1 << index) * PAGE_SIZE) {
			pages = alloc_pages(GFP_KERNEL, index);
			if (!pages) {
				// go through next order
				break;
			}

			tmp_page_frag_entry = kvmalloc(sizeof(*tmp_page_frag_entry), GFP_KERNEL);
			if (!tmp_page_frag_entry) {
				rc = -ENOMEM;
				goto out_free;
			}

			tmp_page_frag_entry->sgl_pages.pages = pages;
			tmp_page_frag_entry->sgl_pages.order = index;
			list_add_tail(&tmp_page_frag_entry->node, &page_frag.page_node);
			page_frag.n_entries++;
			left_size -= ((1 << index) * PAGE_SIZE);
		}
	}

	if (left_size > 0) {
		pr_err("mitee dynamic mem: system without enough memory, still need 0x%x\n", left_size);
		rc = -ENOMEM;
		goto out_free;
	}

	// transfer sgl_page_fragment to sgl_page_table
	sgt = kzalloc(sizeof(*sgt), GFP_KERNEL);
	if (!sgt) {
		rc = -ENOMEM;
		goto out_free;
	}

	rc = sg_alloc_table(sgt, page_frag.n_entries, GFP_KERNEL);
	if (rc) {
		pr_err("mitee dynamic mem: failed to alloc sg_table with %d", rc);
		goto out_free;
	}

	sg = sgt->sgl;
	list_for_each_entry_safe(tmp_page_frag_entry, tmp, &page_frag.page_node, node) {
		sg_set_page(sg, tmp_page_frag_entry->sgl_pages.pages,
			     (1 << tmp_page_frag_entry->sgl_pages.order) * PAGE_SIZE, 0);
		sg = sg_next(sg);
		list_del(&tmp_page_frag_entry->node);
		kfree(tmp_page_frag_entry);
	}

	if (sg != NULL)
		pr_err("mitee dynamic mem: error, sgt not compatible with page_fragment\n");

	*out_sgt = sgt;
	return 0;

out_free:
	list_for_each_entry_safe(tmp_page_frag_entry, tmp, &page_frag.page_node, node) {
		list_del(&tmp_page_frag_entry->node);
		__free_pages(tmp_page_frag_entry->sgl_pages.pages, tmp_page_frag_entry->sgl_pages.order);
		kfree(tmp_page_frag_entry);
	}
	return rc;
}

static void print_sg_table_info(struct sg_table *sg_table)
{
	struct scatterlist *sg;
	int i;

	if (!sg_table || !sg_table->sgl) {
		pr_err("Invalid sg_table\n");
		return;

	}

	// 如果需要遍历所有 scatterlist
	pr_info("\nAll scatterlists:\n");
	for_each_sg(sg_table->sgl, sg, sg_table->nents, i) {
		pr_info("SG[%d]:\n", i);
		pr_info("  length: %u\n", sg->length);
		pr_info("  offset: %u\n", sg->offset);
		if (sg_page(sg)) {
			pr_info("  page: %p\n", sg_page(sg));
			pr_info("  Physical address: 0x%llx\n",
				(u64)page_to_phys(sg_page(sg)));
		}
		pr_info("---\n");
	}
}

static unsigned int get_random_range(unsigned int min, unsigned int max)
{
	unsigned int range = max - min + 1;
	unsigned int random_val;

	if (range == 0) {
		pr_warn("Invalid range: min=%u, max=%u\n", min, max);
		return min;

	}

	// 获取随机数并映射到指定范围
	get_random_bytes(&random_val, sizeof(random_val));
	return min + (random_val % range);

}

// see tee_easy_shell_ta/tee_easy_shell_ta.h
#define TA_CMD_TEST_LEND_MEMORY 4
int do_test_lend_memory(void)
{
	struct tee_ioctl_invoke_arg inv_arg;
	struct tee_param param[4];
	int ret = 0;
	int result = TEST_SUCCESS;
	struct sg_table *sgt = NULL;
	uint32_t size_aligned = 0;
	unsigned int page_num;
	uint64_t mem_handle;

	page_num = get_random_range(1, 100);
	size_aligned = page_num * PAGE_SIZE;

	ret = initialize_pvt_data();
	if (ret) {
		pr_err("initialize_pvt_data err: %d\n", ret);
		result = TEST_FAIL;
		return ret;
	}

	memset(&inv_arg, 0, sizeof(inv_arg));
	memset(&param, 0, sizeof(param));

	ret  = mitee_alloc_memory_sgt(size_aligned, &sgt);
	if (ret) {
		pr_err("mitee: failed to allocate 0x%xB dynamic memory with %d\n", size_aligned, ret);
		result = TEST_FAIL;
		goto out;
	}

	print_sg_table_info(sgt);

	/* Register lend memory */
	ret = lend_memory_register(g_pvt_data.ctx, sgt, size_aligned, &mem_handle);
	if (ret) {
		pr_err("lend_memory_register failed\n");
		result = TEST_FAIL;
		goto free_temp;
	}

	/* Invoke commands */
	inv_arg.func = TA_CMD_TEST_LEND_MEMORY;
	inv_arg.session = g_pvt_data.session;
	inv_arg.num_params = 4;

	/* handle is 64bit, split it to 2 parts */
	param[0].attr = TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INPUT;
	param[0].u.value.a = mem_handle & 0xFFFFFFFF;
	param[0].u.value.b = (mem_handle >> 32) & 0xFFFFFFFF;
	pr_info("mitee: mem handle: 0x%llx, %d pages\n", mem_handle, page_num);

	ret = tee_client_invoke_func(g_pvt_data.ctx, &inv_arg, param);
	if ((ret < 0) || ((inv_arg.ret != 0))) {
		pr_err("tee_client_invoke_func error: %x, %x\n", ret, inv_arg.ret);
		result = TEST_FAIL;
	}

	ret = lend_memory_free(g_pvt_data.ctx, mem_handle);
	if (ret) {
		pr_err("lend_memory_free failed\n");
		result = TEST_FAIL;
	}
free_temp:
	mitee_free_memory_sgt(size_aligned, sgt);
out:
	finish_pvt_data();
	return result;
}

