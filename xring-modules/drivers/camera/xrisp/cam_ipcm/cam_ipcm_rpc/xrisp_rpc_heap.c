// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "rpc_heap", __func__, __LINE__

#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/atomic.h>
#include <linux/slab.h>
#include <linux/mutex.h>
#include <linux/list.h>
#include <linux/dma-buf.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/delay.h>
#include <linux/debugfs.h>
#include <linux/stat.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>

#include "xrisp_cbm_api.h"
#include "xrisp_ipcm_api.h"
#include "xrisp_rproc.h"
#include "xrisp_rpc.h"
#include "xrisp_debug.h"
#include "xrisp_log.h"

struct rpc_heap_mgr {
	struct list_head head;
	uint32_t total_size;
	uint32_t max_size;
	uint32_t buf_num;
	char name[16];
	struct xrisp_cam_buf_region region;
	bool region_allocated;
	struct mutex mtx;
	struct dentry *dfs_dir;
	struct dentry *dfs_buf_list;
};

struct rpc_heap_buf {
	uint32_t size;
	struct cam_buf_desc desc;
	struct list_head list;
};

static const char *heap_names[HEAPBUF_MAXTYPES] = { "preview", "snapshot" };
static struct rpc_heap_mgr g_heap_mgr[HEAPBUF_MAXTYPES];
static struct dentry *g_heap_debugfs;

static struct rpc_heap_mgr *xrisp_rpc_heap_get_mgr(uint32_t type)
{
	if (type < HEAPBUF_MAXTYPES)
		return &g_heap_mgr[type];

	return NULL;
}

static inline void heap_mutex_lock(struct rpc_heap_mgr *heap)
{
	mutex_lock(&heap->mtx);
}
static inline void heap_mutex_unlock(struct rpc_heap_mgr *heap)
{
	mutex_unlock(&heap->mtx);
}

static int xrisp_rpc_heap_region_alloc(uint32_t type)
{
	struct rpc_heap_mgr *heap = xrisp_rpc_heap_get_mgr(type);
	uint32_t region_id = 0;
	int ret = 0;

	if (!heap) {
		XRISP_PR_ERROR("Invalid heap type %u", type);
		return -EINVAL;
	}

	heap_mutex_lock(heap);

	if (heap->region_allocated) {
		heap_mutex_unlock(heap);
		return 0;
	}

	if (type == HEAPBUF_PREVIEW)
		region_id = XRISP_CAM_SHM_REGION_FW_PERVIEW;
	else
		region_id = XRISP_CAM_SHM_REGION_FW_SNAPSHOT;

	ret = cbm_iova_region_alloc(region_id, 0);
	if (ret < 0) {
		XRISP_PR_ERROR("heap %s alloc region %u failed, ret %d", heap->name, region_id,
			       ret);
	} else {
		heap->region.region_id = region_id;
		heap->region.region_handle = ret;
		heap->region_allocated = true;
		ret = cbm_iova_region_size(ret);
		if (ret < 0) {
			XRISP_PR_ERROR("heap %s get region size fail, ret %d", heap->name, ret);
			heap_mutex_unlock(heap);
			return ret;
		}
		heap->max_size = ret;
		XRISP_PR_DEBUG("heap %s alloc region %u ok", heap->name, region_id);
		ret = 0;
	}
	heap_mutex_unlock(heap);

	return ret;
}

static int xrisp_rpc_heap_region_free(uint32_t type)
{
	struct rpc_heap_mgr *heap = xrisp_rpc_heap_get_mgr(type);
	uint32_t region_id = 0;
	int ret = 0;

	if (!heap) {
		XRISP_PR_ERROR("Invalid heap type %u", type);
		return -EINVAL;
	}

	heap_mutex_lock(heap);

	if (!heap->region_allocated) {
		heap_mutex_unlock(heap);
		return 0;
	}

	region_id = heap->region.region_id;
	ret = cbm_iova_region_free(heap->region.region_handle);
	if (ret) {
		XRISP_PR_ERROR("heap %s free region %u failed, ret %d", heap->name, region_id, ret);
	} else {
		heap->region.region_id = 0;
		heap->region.region_handle = 0;
		heap->region_allocated = false;
		XRISP_PR_DEBUG("heap %s free region %u ok", heap->name, region_id);
	}

	heap_mutex_unlock(heap);
	return ret;
}

static int xrisp_rpc_heap_buf_alloc(void *arg, uint32_t size, void *result, uint32_t *result_size)
{
	struct rpc_heap_alloc_req *alloc_req = arg;
	struct rpc_heap_buf *buf_info;
	struct rpc_heap_alloc_result result_out;
	struct cam_buf_request req = { 0 };
	struct rpc_heap_mgr *heap;
	int ret = 0;

	if (!alloc_req || size != sizeof(*alloc_req) || !result || !result_size) {
		XRISP_PR_ERROR("Invalid parameters, arg=%p, size=%u, result=%p, result_size=%p",
			       arg, size, result, result_size);
		return -EINVAL;
	}

	if (alloc_req->size == 0 || alloc_req->size > XRISP_RPCHEAP_MAX_SIZE) {
		XRISP_PR_ERROR("Invalid buffer size: %u", alloc_req->size);
		return -EINVAL;
	}

	ret = xrisp_rpc_heap_region_alloc(alloc_req->type);
	if (ret)
		return ret;

	heap = xrisp_rpc_heap_get_mgr(alloc_req->type);
	if (!heap) {
		XRISP_PR_ERROR("failed to get heap mgr for type=%u", alloc_req->type);
		return -ENODEV;
	}

	buf_info = kzalloc(sizeof(*buf_info), GFP_KERNEL);
	if (!buf_info) {
		XRISP_PR_ERROR("failed to alloc buf_info");
		return -ENOMEM;
	}
	buf_info->size = alloc_req->size;

	req.size = alloc_req->size;
	req.region_handle = alloc_req->region_handle;
	req.flags = CAM_BUF_HW_READ_WRITE | CAM_BUF_KERNEL_ACCESS | CAM_BUF_USER_READ_ONLY |
		    CAM_BUF_RPC_ALLOC;
	req.ctx_id = 0;

	heap_mutex_lock(heap);

	if (heap->total_size + alloc_req->size > heap->max_size) {
		heap_mutex_unlock(heap);
		XRISP_PR_WARN("heap %s exceeded: cur=%u req=%u max=%u", heap->name,
			       heap->total_size, alloc_req->size, heap->max_size);
		ret = -ENOMEM;
		goto free_buf_desc;
	}

	XRISP_PR_DEBUG("rpc heap %s alloc start: size=%u", heap->name, alloc_req->size);
	ret = cbm_buf_get(&req, &buf_info->desc);
	if (ret) {
		heap_mutex_unlock(heap);
		XRISP_PR_ERROR("cbm_buf_get failed: %d", ret);
		goto free_buf_desc;
	}

	heap->total_size += alloc_req->size;
	heap->buf_num++;
	list_add_tail(&buf_info->list, &heap->head);
	heap_mutex_unlock(heap);

	result_out.buf_handle = buf_info->desc.buf_handle;
	result_out.iova = buf_info->desc.iovaddr;
	result_out.size = buf_info->size;
	result_out.type = alloc_req->type;

	memcpy(result, &result_out, sizeof(result_out));
	*result_size = sizeof(result_out);

	XRISP_PR_DEBUG("heap %s alloc: hdl=0x%llx iova=0x%llx size=%u", heap->name,
		      result_out.buf_handle, result_out.iova, result_out.size);
	return 0;

free_buf_desc:
	kfree(buf_info);
	return ret;
}

static int xrisp_rpc_heap_buf_free_all(void *arg, uint32_t size, void *result,
				       uint32_t *result_size)
{
	struct rpc_heap_free_req *free_req = (struct rpc_heap_free_req *)arg;
	struct rpc_heap_buf *buf_info;
	struct list_head *pos, *tmp;
	struct rpc_heap_mgr *heap;
	int ret = 0;

	if (!arg || size != sizeof(*free_req) || !result || !result_size) {
		XRISP_PR_ERROR("invalid params, size=%u", size);
		return -EINVAL;
	}

	heap = xrisp_rpc_heap_get_mgr(free_req->type);
	if (!heap) {
		XRISP_PR_ERROR("failed to get heap mgr for type=%u", free_req->type);
		return -ENODEV;
	}

	*result_size = 0;
	heap_mutex_lock(heap);

	list_for_each_safe((pos), (tmp), (&heap->head)) {
		buf_info = list_entry(pos, struct rpc_heap_buf, list);
		list_del(pos);
		//buf real free in xrisp_rpc_heap_region_free
		XRISP_PR_INFO("free buf_desc hdl=0x%llx size=%u", buf_info->desc.buf_handle,
			      buf_info->size);
		kfree(buf_info);
	}

	heap->total_size = 0;
	heap->buf_num = 0;

	heap_mutex_unlock(heap);

	ret = xrisp_rpc_heap_region_free(free_req->type);
	return ret;
}

#if IS_ENABLED(CONFIG_XRING_DEBUG)
static int xrisp_rpc_heap_buf_dump(void *arg, uint32_t size, void *result, uint32_t *result_size)
{
	struct rpc_heap_dump_req *dump_req = (struct rpc_heap_dump_req *)arg;
	struct rpc_heap_buf *buf_info;
	struct list_head *pos, *tmp;
	struct rpc_heap_mgr *heap;
	char filp_path[128];
	struct file *filp;
	loff_t file_pos = 0;
	ssize_t written;

	if (!arg || size != sizeof(*dump_req) || !result || !result_size) {
		XRISP_PR_ERROR("invalid params, size=%u", size);
		return -EINVAL;
	}

	heap = xrisp_rpc_heap_get_mgr(dump_req->type);
	if (!heap) {
		XRISP_PR_ERROR("failed to get heap mgr for type=%u", dump_req->type);
		return -ENODEV;
	}
	*result_size = 0;
	heap_mutex_lock(heap);

	list_for_each_safe(pos, tmp, &heap->head) {
		buf_info = list_entry(pos, struct rpc_heap_buf, list);

		if (buf_info->desc.buf_handle == dump_req->buf_handle &&
		    buf_info->size == dump_req->size) {
			snprintf(filp_path, sizeof(filp_path), "/tmp/rpcbuf_%llx.bin",
				 buf_info->desc.buf_handle);

			filp = filp_open(filp_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (IS_ERR(filp)) {
				heap_mutex_unlock(heap);
				XRISP_PR_ERROR("failed to open file %s", filp_path);
				return PTR_ERR(filp);
			}

			written = kernel_write(filp, (void *)buf_info->desc.kvaddr, buf_info->size,
					       &file_pos);
			filp_close(filp, NULL);

			if (written != buf_info->size) {
				heap_mutex_unlock(heap);
				XRISP_PR_ERROR("failed to write to file %s", filp_path);
				return -EIO;
			}

			heap_mutex_unlock(heap);
			XRISP_PR_INFO("buffer 0x%llx dumped to %s", dump_req->buf_handle,
				      filp_path);
			return 0;
		}
	}

	heap_mutex_unlock(heap);
	XRISP_PR_ERROR("no matching buf_handle=0x%llx found", dump_req->buf_handle);
	return -ENOENT;
}
#endif

//isp poweroff need to clean up heap resource
void xrisp_rpc_heap_cleanup_all(void)
{
	struct rpc_heap_buf *buf_info;
	struct list_head *pos, *temp;
	int i;

	for (i = 0; i < HEAPBUF_MAXTYPES; i++) {
		mutex_lock(&g_heap_mgr[i].mtx);
		list_for_each_safe((pos), (temp), (&g_heap_mgr[i].head)) {
			buf_info = list_entry(pos, struct rpc_heap_buf, list);
			list_del(pos);

			kfree(buf_info);
		}
		mutex_unlock(&g_heap_mgr[i].mtx);
		g_heap_mgr[i].total_size = 0;
		g_heap_mgr[i].buf_num = 0;

		xrisp_rpc_heap_region_free(i);
	}

	XRISP_PR_DEBUG("heap resource cleanup done");
}

static int heap_buf_show(struct seq_file *s, void *v)
{
	struct rpc_heap_mgr *heap = s->private;
	struct rpc_heap_buf *buf_info;

	heap_mutex_lock(heap);

	list_for_each_entry((buf_info), (&heap->head), list) {
		seq_printf(s, "buf_handle: 0x%llx", buf_info->desc.buf_handle);
		seq_printf(s, "size:       %u", buf_info->size);
		seq_printf(s, "iova:       0x%llx", (u64)buf_info->desc.iovaddr);
		seq_printf(s, "kva:        0x%llx", (u64)buf_info->desc.kvaddr);
	}

	heap_mutex_unlock(heap);
	return 0;
}

static int heap_buf_open(struct inode *inode, struct file *file)
{
	return single_open(file, heap_buf_show, inode->i_private);
}

static const struct file_operations heap_buf_ops = {
	.owner = THIS_MODULE,
	.open = heap_buf_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

static void xrisp_rpc_heap_debugfs_create(struct rpc_heap_mgr *heap, const char *name)
{
	struct dentry *heap_dir;

	if (!g_heap_debugfs)
		return;

	heap_dir = debugfs_create_dir(name, g_heap_debugfs);
	if (IS_ERR_OR_NULL(heap_dir)) {
		XRISP_PR_ERROR("failed to create heap %s dir", name);
		return;
	}

	debugfs_create_u32("size", 0400, heap_dir, &heap->total_size);
	debugfs_create_u32("buf_num", 0400, heap_dir, &heap->buf_num);

	heap->dfs_buf_list = debugfs_create_file("buf_list", 0400, heap_dir, heap, &heap_buf_ops);

	heap->dfs_dir = heap_dir;
}

static int xrisp_rpc_heap_debugfs_init(void)
{
	struct dentry *root;
	int i;

	root = xrisp_debugfs_get_root();
	if (!root) {
		XRISP_PR_ERROR("failed to get debugfs root");
		return -ENOENT;
	}

	g_heap_debugfs = debugfs_create_dir("rpc_heap", root);
	if (IS_ERR_OR_NULL(g_heap_debugfs)) {
		XRISP_PR_ERROR("failed to create rpc_heap dir: %ld", PTR_ERR(g_heap_debugfs));
		return PTR_ERR(g_heap_debugfs);
	}

	for (i = 0; i < HEAPBUF_MAXTYPES; i++)
		xrisp_rpc_heap_debugfs_create(&g_heap_mgr[i], heap_names[i]);

	return 0;
}

static void xrisp_rpc_heap_debugfs_exit(void)
{
	for (int i = 0; i < HEAPBUF_MAXTYPES; i++)
		debugfs_remove(g_heap_mgr[i].dfs_dir);

	debugfs_remove(g_heap_debugfs);
	g_heap_debugfs = NULL;
}

int xrisp_rpc_heap_init(void)
{
	for (int i = 0; i < HEAPBUF_MAXTYPES; i++) {
		INIT_LIST_HEAD(&g_heap_mgr[i].head);
		g_heap_mgr[i].total_size = 0;
		g_heap_mgr[i].max_size = XRISP_RPCHEAP_MAX_SIZE;
		g_heap_mgr[i].buf_num = 0;
		g_heap_mgr[i].region_allocated = false;
		snprintf(g_heap_mgr[i].name, sizeof(g_heap_mgr[i].name), heap_names[i]);
		g_heap_mgr[i].dfs_dir = NULL;
		g_heap_mgr[i].dfs_buf_list = NULL;
		mutex_init(&g_heap_mgr[i].mtx);
	}

	xrisp_rpc_server_drv_func_register(XRRPC_FUNCID_HEAP_ALLOC, xrisp_rpc_heap_buf_alloc, true);
	xrisp_rpc_server_drv_func_register(XRRPC_FUNCID_HEAP_FREE, xrisp_rpc_heap_buf_free_all,
					   true);

#if IS_ENABLED(CONFIG_XRING_DEBUG)
	xrisp_rpc_server_drv_func_register(XRRPC_FUNCID_HEAP_DUMP, xrisp_rpc_heap_buf_dump, true);
#endif

	xrisp_rpc_heap_debugfs_init();
	return 0;
}

void xrisp_rpc_heap_exit(void)
{
	xrisp_rpc_heap_cleanup_all();
	xrisp_rpc_heap_debugfs_exit();
	xrisp_rpc_server_drv_func_unregister(XRRPC_FUNCID_HEAP_ALLOC);
	xrisp_rpc_server_drv_func_unregister(XRRPC_FUNCID_HEAP_FREE);

#if IS_ENABLED(CONFIG_XRING_DEBUG)
	xrisp_rpc_server_drv_func_unregister(XRRPC_FUNCID_HEAP_DUMP);
#endif
}

#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
MODULE_IMPORT_NS("VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver");
#else
MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver);
#endif
