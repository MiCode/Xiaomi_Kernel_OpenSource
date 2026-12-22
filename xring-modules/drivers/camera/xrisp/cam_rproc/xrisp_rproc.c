// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifdef CONFIG_DYNAMIC_DEBUG
#undef CONFIG_DYNAMIC_DEBUG
#endif
#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "rproc", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "rproc", __func__, __LINE__

#include <linux/io.h>
#include <linux/of.h>
#include <linux/idr.h>
#include <linux/list.h>
#include <linux/iova.h>
#include <linux/time.h>
#include <linux/delay.h>
#include <linux/iommu.h>
#include <linux/types.h>
#include <linux/printk.h>
#include <linux/string.h>
#include <linux/stddef.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/kernel.h>
#include <linux/dma-buf.h>
#include <linux/kthread.h>
#include <linux/jiffies.h>
#include <linux/version.h>
#include <linux/firmware.h>
#include <linux/dma-heap.h>
#include <linux/irqreturn.h>
#include <linux/interrupt.h>
#include <linux/of_device.h>
#include <linux/remoteproc.h>
#include <linux/of_address.h>
#include <linux/of_reserved_mem.h>
#include <linux/platform_device.h>
#include <linux/regulator/consumer.h>
#include <soc/xring/xr_timestamp.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include <dt-bindings/xring/xrisp/xrisp_rproc_dt.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
#include <drivers/remoteproc/remoteproc_internal.h>
#include <drivers/remoteproc/remoteproc_elf_helpers.h>
#else
#include "remoteproc_internal.h"
#include "remoteproc_elf_helpers.h"
#endif
#include "xrisp_top.h"
#include "xrisp_log.h"
#include "xrisp_debug.h"
#include "xrisp_rproc.h"
#include "xrisp_pm_hw_api.h"
#include "xrisp_rproc_api.h"
#include "xrisp_ipcm_api.h"
#include "xrisp_edr_common.h"
#include <dt-bindings/xring/platform-specific/isp_edr_interface.h>
#include "xrisp_ramlog_common.h"

struct cam_rproc *g_xrproc;
struct task_struct *provider_task;
struct task_struct *current_task;
//static unsigned long g_poweroff_rss_count = 0;

int xrisp_rproc_state_get(void)
{
	if (g_xrproc == NULL)
		return -EINVAL;
	XRISP_PR_INFO("isp state=%s", RPROC_STATUS(g_xrproc->rproc->state));
	return g_xrproc->rproc->state;
}

bool xrisp_rproc_is_running(void)
{
	if (!g_xrproc)
		return false;

	if (atomic_read(&g_xrproc->rproc->power) > 0)
		return true;

	return false;
}

__maybe_unused
static int xrisp_rproc_handle_bdinfo(struct rproc *rproc)
{
	struct cam_rproc *xrisp_rproc = rproc->priv;
	struct xrisp_rproc_rsc_table *rsc_ptr;
	enum xrisp_mcu_clk_rate_e mcu_rate_id;

	if (!xrisp_rproc)
		return -EINVAL;

	rsc_ptr = (struct xrisp_rproc_rsc_table *)(void *)rproc->table_ptr;
	mcu_rate_id = xrisp_rproc->scene_rate_info_list[xrisp_rproc->scene].mcu_rate_id;

	rsc_ptr->bd_info.mcu_clock = xrisp_rproc->bdinfo_list[mcu_rate_id].mcu_clock;
	rsc_ptr->bd_info.uart_clock = xrisp_rproc->bdinfo_list[mcu_rate_id].uart_clock;
	rsc_ptr->bd_info.timer_clock = xrisp_rproc->bdinfo_list[mcu_rate_id].timer_clock;

	XRISP_PR_DEBUG("mcu clk=%d, uart clk=%d, timer clk=%d", rsc_ptr->bd_info.mcu_clock,
		 rsc_ptr->bd_info.uart_clock, rsc_ptr->bd_info.timer_clock);
	return RSC_HANDLED;
}

ktime_t xrisp_get_time_offset(void)
{
	ktime_t timestamp = 0, ap_syscount = 0;

	timestamp = xr_timestamp_gettime();
	ap_syscount = ktime_get_boottime();
	return ktime_sub(timestamp, ap_syscount);
}

static void xrisp_rproc_time_sync_work(struct work_struct *work)
{
	struct time_sync_msg sync_msg;
	int ret = 0;

	sync_msg.msg = XRISP_RPROC_TIME_SYNC;
	sync_msg.time_offset = xrisp_get_time_offset();
	ret = xrisp_rproc_mbox_send_sync((void *)&sync_msg, sizeof(sync_msg));
	if (ret) {
		XRISP_PR_ERROR("time sync failed");
		return;
	}

	XRISP_PR_INFO("sync time offset=%llu", sync_msg.time_offset);
}

static void xrisp_time_sync_handler(struct timer_list *timer)
{
	queue_work(system_wq, &g_xrproc->time_sync_work);
	mod_timer(&g_xrproc->time_sync_timer, jiffies + msecs_to_jiffies(XRISP_TIME_SYNC_INTERVAL));
}

static void xrisp_time_sync_init(struct rproc *rproc)
{
	struct cam_rproc *xrisp_rproc = rproc->priv;
	struct xrisp_rproc_rsc_table *rsc_ptr;

	if (!xrisp_rproc)
		return;

	rsc_ptr = (struct xrisp_rproc_rsc_table *)(void *)rproc->table_ptr;
	rsc_ptr->bd_info.time_offset = xrisp_get_time_offset();

	timer_setup(&xrisp_rproc->time_sync_timer, xrisp_time_sync_handler, 0);
	mod_timer(&xrisp_rproc->time_sync_timer,
		  jiffies + msecs_to_jiffies(XRISP_TIME_SYNC_INTERVAL));

	XRISP_PR_DEBUG("sync time offset=%llu", rsc_ptr->bd_info.time_offset);
}

static void xrisp_time_sync_delete(struct cam_rproc *xrisp_rproc)
{
	if (!xrisp_rproc)
		return;
	cancel_work_sync(&xrisp_rproc->time_sync_work);
	#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
	timer_delete_sync(&xrisp_rproc->time_sync_timer);
	#else
	del_timer_sync(&xrisp_rproc->time_sync_timer);
	#endif
}

static void xrisp_wakeup_lock_acquire(struct wakeup_source *wakelock)
{
	if (wakelock == NULL)
		return;

	__pm_stay_awake(wakelock);
	XRISP_PR_DEBUG("wakeup lock acquire success");
}

static void xrisp_wakeup_lock_release(struct wakeup_source *wakelock)
{
	if (wakelock == NULL)
		return;

	if (wakelock->active) {
		__pm_relax(wakelock);
		XRISP_PR_DEBUG("wakeup lock release success");
	} else {
		XRISP_PR_INFO("wakeup lock is not taken");
	}

}

#ifdef PR_TABLE
void pr_rsc_table(struct cam_rproc *xrisp_rproc)
{
	XRISP_PR_ERROR("table_ptr 0x%pK cached_table 0x%pK clean_table 0x%pK",
		xrisp_rproc->rproc->table_ptr, xrisp_rproc->rproc->cached_table,
		xrisp_rproc->rproc->clean_table);

	if (xrisp_rproc->rproc->table_ptr) {
		print_hex_dump_debug("rproc", DUMP_PREFIX_OFFSET, 16, 1,
			xrisp_rproc->rproc->table_ptr, 0xd0, true);
	}
}
#else
void pr_rsc_table(struct cam_rproc *xrisp_rproc)
{

}
#endif

int xrisp_power_on(struct cam_rproc *xrisp_rproc)
{
	int ret = 0;

	if (!xrisp_rproc->mcu_rgltr)
		return 0;

	xrisp_wakeup_lock_acquire(xrisp_rproc->xrisp_wakelock);

	ret = regulator_enable(xrisp_rproc->mcu_rgltr);
	if (ret) {
		XRISP_PR_ERROR("mcu regulator enable failed ret = %d", ret);
		return ret;
	}

	ret = xrisp_smmu_power_on(xrisp_rproc);
	if (ret)
		goto mcu_rgltr_release;

	if (xrisp_boot_pipe_rgltr_enable()) {
		XRISP_PR_ERROR("pipe rgltr enable failed");
		goto smmu_power_off;
	}

	XRISP_PR_DEBUG("power on finish");
	return 0;

smmu_power_off:
	xrisp_smmu_power_off(xrisp_rproc);

mcu_rgltr_release:
	regulator_disable(xrisp_rproc->mcu_rgltr);
	XRISP_PR_ERROR("mcu rgltr release");
	xrisp_wakeup_lock_release(xrisp_rproc->xrisp_wakelock);

	return -EINVAL;
}

void xrisp_power_off(struct cam_rproc *xrisp_rproc)
{
	if (!xrisp_rproc->mcu_rgltr)
		return;

	xrisp_pipe_rgltr_release();

	xrisp_smmu_power_off(xrisp_rproc);

	regulator_disable(xrisp_rproc->mcu_rgltr);

	xrisp_wakeup_lock_release(xrisp_rproc->xrisp_wakelock);

	//clear rpc resource
	xrisp_rpc_heap_cleanup_all();

	XRISP_PR_DEBUG("power off finish");
}

static int xrisp_rproc_stop(struct rproc *rproc)
{
	struct cam_rproc *xrisp_rproc = rproc->priv;

	XRISP_PR_DEBUG("rproc stop");
	xrisp_time_sync_delete(xrisp_rproc);

	xrisp_rproc_isp_stop(xrisp_rproc);

	pr_rsc_table(rproc->priv);
	return 0;
}

static int xrisp_rproc_start(struct rproc *rproc)
{
	int ret = 0;
	struct cam_rproc *xrisp_rproc = rproc->priv;

	XRISP_PR_DEBUG("rproc start");

	// Set fw ramlog cfg to last config
	if (ramlog_set_default_cfg(xrisp_rproc->ramlog.logmem->va))
		XRISP_PR_ERROR("set ramlog default cfg failed");

	xrisp_rproc->skip_first_kick = false;
	reinit_completion(&xrisp_rproc->boot_complete);
	reinit_completion(&xrisp_rproc->isp_ipcm_ready);
	reinit_completion(&xrisp_rproc->isp_service_online);

	xrisp_time_sync_init(rproc);
	xrisp_rproc_isp_start(xrisp_rproc);

	if (xrisp_rproc->skip_first_kick)
		return ret;

	ret = xrisp_rproc_boot_stage_wait(XRISP_BOOT_STAGE_ISP_BOOT_DONE,
					  STAGE_ISP_BOOT_DONE_WAIT_TIMEOUT);
	if (ret) {
		XRISP_PR_ERROR("boot stage wait failed(%d)", ret);
		goto rproc_timeout_err;
	}

	pr_rsc_table(rproc->priv);
	return 0;

rproc_timeout_err:
	xrisp_time_sync_delete(rproc->priv);
	xrisp_rproc_isp_stop(xrisp_rproc);

	return ret;
}

static int xrisp_rproc_rmem_alloc(struct rproc *rproc, struct xrisp_rproc_mem *cam_mem)
{
	int ret = 0;
	struct cam_rproc *xrisp_rproc = rproc->priv;
	int port = IOMMU_READ | IOMMU_WRITE;
	void *va = NULL;

	XRISP_PR_DEBUG("rmem alloc %s", cam_mem->info.name);

	va = ioremap_wc(cam_mem->info.acpu_phy, cam_mem->info.size);
	if (IS_ERR_OR_NULL(va)) {
		XRISP_PR_ERROR("unable to ioremap memory: 0x%llx+0x%llxx",
			cam_mem->info.acpu_phy, cam_mem->info.size);
		return -ENOMEM;
	}

	if (cam_mem->info.bootable) {
		XRISP_PR_DEBUG("memset %s", cam_mem->info.name);
		memset(va, 0, cam_mem->info.size);
	} else {
		port |= IOMMU_NOEXEC;
	}

	if (cam_mem->info.is_smmu) {
		ret = xring_smmu_iommu_map(xrisp_rproc->domain, cam_mem->info.base,
					   cam_mem->info.mcu_phy, cam_mem->info.size,
					   port, GFP_KERNEL);
		if (ret < 0) {
			XRISP_PR_ERROR("iommu map fail mcupa 0x%llx+0x%llx",
					cam_mem->info.mcu_phy, cam_mem->info.size);
			if (va)
				iounmap(va);
			return -ENOMEM;
		}

		//XRISP_PR_INFO("iommu map: port 0x%x mcupa 0x%llx+0x%llx to da 0x%llx+0x%llx",
		//	       port, cam_mem->info.mcu_phy, cam_mem->info.size,
		//	       cam_mem->info.base, cam_mem->info.size);
	}


	cam_mem->va = va;
	cam_mem->is_iomem = true;
	cam_mem->allocated = true;

	rproc_mem_debugfs_install(xrisp_rproc, cam_mem);

	XRISP_PR_DEBUG("rproc mem %s: va 0x%pK+0x%llx da 0x%llx+0x%llx",
		       cam_mem->info.name, cam_mem->va, cam_mem->info.size,
		       cam_mem->info.base, cam_mem->info.size);

	return 0;
}

static int xrisp_rproc_rmem_release(struct rproc *rproc, struct xrisp_rproc_mem *cam_mem)
{
	struct cam_rproc *xrisp_rproc = rproc->priv;


	if (!cam_mem->allocated)
		return -EINVAL;

	cam_mem->allocated = false;

	XRISP_PR_DEBUG("rmem release %s", cam_mem->info.name);

	rproc_mem_debugfs_uninstall(xrisp_rproc, cam_mem);

	if (cam_mem->va)
		iounmap(cam_mem->va);

	if (cam_mem->info.is_smmu) {
		xring_smmu_iommu_unmap(xrisp_rproc->domain,
				       cam_mem->info.base,
				       cam_mem->info.size);
	}

	cam_mem->va = NULL;
	cam_mem->allocated = false;

	return 0;
}

static int xrisp_rproc_buf_alloc(struct rproc *rproc,
				 struct xrisp_rproc_mem *cam_mem)
{
	int ret = 0;
	struct dma_heap *system_heap;
	struct cam_rproc *xrisp_rproc = rproc->priv;
	size_t iommu_size = 0;
	int port;

	KTIME_DEBUG_DEFINE_START();

	XRISP_PR_DEBUG("buf alloc %s", cam_mem->info.name);

	if (!cam_mem->info.is_smmu) {
		XRISP_PR_DEBUG("%s: dma buf not support smmu bypass",
				cam_mem->info.name);
		return -ENOMEM;
	}

	system_heap = dma_heap_find("system-uncached");
	if (IS_ERR_OR_NULL(system_heap)) {
		ret = PTR_ERR(system_heap);
		XRISP_PR_ERROR("system head not find, ret = %d(%pe)",
				ret, system_heap);
		return -EINVAL;
	}
	cam_mem->buf = dma_heap_buffer_alloc(system_heap, cam_mem->info.size, O_RDWR, 0);
	if (IS_ERR(cam_mem->buf)) {
		XRISP_PR_ERROR("dma heap alloc buf fail, ret = %ld(%pe)",
				PTR_ERR(cam_mem->buf), cam_mem->buf);
		ret = -ENOMEM;
		goto out;
	}

	dma_buf_set_name(cam_mem->buf, cam_mem->info.name);

	cam_mem->dma_attach = dma_buf_attach(cam_mem->buf, xrisp_rproc->dev);
	if (IS_ERR_OR_NULL(cam_mem->dma_attach)) {
		ret = PTR_ERR(cam_mem->dma_attach);
		XRISP_PR_ERROR("dma buf attach failed %d", ret);
		goto dam_buf_free;
	}
	cam_mem->dma_dir = DMA_BIDIRECTIONAL;
	cam_mem->sgtlb = dma_buf_map_attachment(cam_mem->dma_attach,
						cam_mem->dma_dir);
	if (IS_ERR_OR_NULL(cam_mem->sgtlb)) {
		ret = PTR_ERR(cam_mem->sgtlb);
		XRISP_PR_ERROR("dma buf attachment map failed %d", ret);
		goto dma_detach;
	}

	//iova map
	port = IOMMU_READ | IOMMU_WRITE;

	if (!cam_mem->info.bootable)
		port |= IOMMU_NOEXEC;

	iommu_size = xring_smmu_iommu_map_sgtable(xrisp_rproc->domain, cam_mem->info.base,
						  cam_mem->sgtlb, port);
	if (iommu_size != 0) {
		XRISP_PR_ERROR("iommu map fail ret = %zu", iommu_size);
		ret = -ENOMEM;
		goto unmap_attachment;
	}

	ret = dma_buf_vmap(cam_mem->buf, &cam_mem->kmap);
	if (ret) {
		XRISP_PR_ERROR("dma buf vmap fail ret = %d", ret);
		goto dam_buf_free;
	}

	dma_heap_put(system_heap);

	cam_mem->va = cam_mem->kmap.vaddr;
	cam_mem->is_iomem = cam_mem->kmap.is_iomem;
	cam_mem->allocated = true;

	if (cam_mem->info.bootable) {
		if (cam_mem->is_iomem)
			memset_io(cam_mem->va, 0, cam_mem->info.size);
		else
			memset(cam_mem->va, 0, cam_mem->info.size);
	}

	rproc_mem_debugfs_install(xrisp_rproc, cam_mem);

	XRISP_PR_DEBUG("%s iommu map to da 0x%llx+0x%llx  va 0x%pK  iomem %s.",
		       cam_mem->info.name, cam_mem->info.base, cam_mem->info.size,
		       cam_mem->va, cam_mem->is_iomem ? "Y" : "N");
	KTIME_DEBUG_TIMEOUT_CHECK(ISP_RPROC_ALLOC_TIME_MAX);
	return 0;

unmap_attachment:
	dma_buf_unmap_attachment(cam_mem->dma_attach, cam_mem->sgtlb,
				 cam_mem->dma_dir);
dma_detach:
	dma_buf_detach(cam_mem->buf, cam_mem->dma_attach);
dam_buf_free:
	dma_heap_buffer_free(cam_mem->buf);
out:
	dma_heap_put(system_heap);
	return ret;
}

static int xrisp_rproc_buf_release(struct rproc *rproc, struct xrisp_rproc_mem *cam_mem)
{
	int ret = 0;
	struct cam_rproc *xrisp_rproc = rproc->priv;

	XRISP_PR_DEBUG("buf release %s", cam_mem->info.name);

	if (!cam_mem->allocated)
		return -EINVAL;

	if (WARN_ON(!cam_mem->dma_attach || !cam_mem->buf || !cam_mem->sgtlb))
		return -EINVAL;

	rproc_mem_debugfs_uninstall(xrisp_rproc, cam_mem);

	dma_buf_vunmap(cam_mem->buf, &cam_mem->kmap);

	ret = xring_smmu_iommu_unmap_sgtable(xrisp_rproc->domain,
					     cam_mem->info.base,
					     cam_mem->sgtlb);
	if (ret <= 0)
		XRISP_PR_ERROR("dmabuf safe_smmu unmap failed ret = %d", ret);

	dma_buf_unmap_attachment(cam_mem->dma_attach,
				 cam_mem->sgtlb,
				 cam_mem->dma_dir);
	dma_buf_detach(cam_mem->buf, cam_mem->dma_attach);
	dma_heap_buffer_free(cam_mem->buf);

	cam_mem->buf = NULL;
	cam_mem->dma_attach = NULL;
	cam_mem->sgtlb = NULL;
	cam_mem->sgt_pa = NULL;
	cam_mem->va = NULL;
	cam_mem->allocated = false;

	return 0;
}

static int xrisp_rproc_cma_alloc(struct rproc *rproc, struct xrisp_rproc_mem *cam_mem)
{
	int ret = 0;
	struct cam_rproc *xrisp_rproc = rproc->priv;
	int port;

	KTIME_DEBUG_DEFINE_START();

	XRISP_PR_DEBUG("cma alloc %s", cam_mem->info.name);

	if (!cam_mem->info.is_smmu) {
		XRISP_PR_DEBUG("%s: cma not support smmu bypass",
				cam_mem->info.name);
		return -ENOMEM;
	}

	if (!cam_mem->allocated) {
		cam_mem->va = dma_alloc_attrs(xrisp_rproc->dev, cam_mem->info.size,
					      &cam_mem->dma_handle, GFP_KERNEL,
					      DMA_ATTR_FORCE_CONTIGUOUS);

		if (!cam_mem->va) {
			XRISP_PR_ERROR("dma alloc coherent fail ret = %ld", PTR_ERR(cam_mem->va));
			return -ENOMEM;
		}
		cam_mem->allocated = true;
		cam_mem->info.acpu_phy = cam_mem->dma_handle;
		cam_mem->info.mcu_phy = cam_mem->dma_handle;
		cam_mem->is_iomem = false;

		rproc_mem_debugfs_install(xrisp_rproc, cam_mem);

		XRISP_PR_DEBUG("dma_alloc_attrs %s", cam_mem->info.name);
	}

	memset(cam_mem->va, 0, cam_mem->info.size);

	port = IOMMU_READ | IOMMU_WRITE;
	if (!cam_mem->info.bootable)
		port |= IOMMU_NOEXEC;

	if (!cam_mem->smmu_mapped) {
		ret = xring_smmu_iommu_map(xrisp_rproc->domain, cam_mem->info.base,
					cam_mem->info.mcu_phy, cam_mem->info.size,
					port, GFP_KERNEL);
		if (ret < 0) {
			XRISP_PR_ERROR("iommu map fail ret = %d", ret);
			ret = -ENOMEM;
			goto dma_free;
		}
		cam_mem->smmu_mapped = true;
	}

	XRISP_PR_DEBUG("%s: iommu map to da 0x%llx+%llx  va 0x%pK",
		       cam_mem->info.name, cam_mem->info.base, cam_mem->info.size,
		       cam_mem->va);
	KTIME_DEBUG_TIMEOUT_CHECK(ISP_RPROC_ALLOC_TIME_MAX);
	return 0;

dma_free:
	if (!cam_mem->info.hold_alloc) {
		rproc_mem_debugfs_install(xrisp_rproc, cam_mem);
		dma_free_attrs(xrisp_rproc->dev, cam_mem->info.size, cam_mem->va,
			       cam_mem->dma_handle, DMA_ATTR_FORCE_CONTIGUOUS);
		cam_mem->va = NULL;
		cam_mem->allocated = false;
		cam_mem->info.acpu_phy = 0;
		cam_mem->info.mcu_phy = 0;
		cam_mem->is_iomem = false;
		XRISP_PR_DEBUG("dma_free_attrs %s", cam_mem->info.name);
	}

	return ret;
}

static int xrisp_rproc_cma_release(struct rproc *rproc, struct xrisp_rproc_mem *cam_mem)
{
	struct cam_rproc *xrisp_rproc = rproc->priv;

	XRISP_PR_DEBUG("cma release %s", cam_mem->info.name);

	if (!cam_mem->allocated)
		return -EINVAL;

	if (cam_mem->smmu_mapped) {
		xring_smmu_iommu_unmap(xrisp_rproc->domain,
				       cam_mem->info.base,
				       cam_mem->info.size);
		cam_mem->smmu_mapped = false;
	}

	if (!cam_mem->info.hold_alloc) {
		rproc_mem_debugfs_uninstall(xrisp_rproc, cam_mem);
		dma_free_attrs(xrisp_rproc->dev, cam_mem->info.size,
			       cam_mem->va, cam_mem->dma_handle,
			       DMA_ATTR_FORCE_CONTIGUOUS);
		cam_mem->va = NULL;
		cam_mem->allocated = false;
		cam_mem->info.acpu_phy = 0;
		cam_mem->info.mcu_phy = 0;
		cam_mem->is_iomem = false;
		XRISP_PR_DEBUG("dma_free_attrs %s", cam_mem->info.name);
	}

	return 0;
}

static int xrisp_rproc_mem_alloc(struct rproc *rproc, struct rproc_mem_entry *mem)
{
	struct xrisp_rproc_mem *cam_mem = mem->priv;
	int ret;

	ret = cam_mem->info.alloc(rproc, cam_mem);

	/* Update memory entry */
	mem->va = cam_mem->va;
	mem->da = cam_mem->info.base;
	mem->dma = cam_mem->info.base;
	mem->len = cam_mem->info.size;
	mem->is_iomem = cam_mem->is_iomem;

	return ret;
}

static int xrisp_rproc_mem_release(struct rproc *rproc, struct rproc_mem_entry *mem)
{
	struct xrisp_rproc_mem *cam_mem = mem->priv;
	int ret;

	ret = cam_mem->info.release(rproc, cam_mem);

	mem->va = NULL;
	mem->da = 0;
	mem->dma = 0;
	mem->len = 0;
	mem->is_iomem = false;

	return ret;
}

static int xrisp_of_parse_device_address(struct device_node *np, struct cam_mem_info *mem_info)
{
	int ret = 0;
	struct device_node *rmemnp = NULL;
	struct reserved_mem *rmem = NULL;

	memcpy(mem_info->name, np->name, XRISP_MAX_NAME_LEN);

	ret = of_property_read_u32(np, "mem-type", &mem_info->type);
	if (ret) {
		XRISP_PR_ERROR("%pOF: has no mem-type property", np);
		return -EINVAL;
	}

	mem_info->bootable = of_property_read_bool(np, "bootable");
	mem_info->hold_alloc = of_property_read_bool(np, "hold-alloc");

	ret = of_property_read_u64(np, "iova", &mem_info->base);
	if (ret) {
		mem_info->is_smmu = false;
		if (mem_info->type != RPROC_MEM_TYPE_RESVERED &&
		    mem_info->type != RPROC_MEM_TYPE_EXTRA &&
		    mem_info->type != RPROC_MEM_TYPE_EMBEDDED) {
			XRISP_PR_ERROR("%pOF: type %d not support bypass iommu",
					np, mem_info->type);
			return ret;
		}
		XRISP_PR_INFO("%pOF: will bypass iommu", np);
	} else {
		mem_info->is_smmu = true;
	}

	if (mem_info->type == RPROC_MEM_TYPE_RESVERED) {
		rmemnp = of_parse_phandle(np, "memory-region", 0);
		if (!rmemnp) {
			XRISP_PR_ERROR("%pOF: has no memory-region node", np);
			return -EINVAL;
		}

		rmem = of_reserved_mem_lookup(rmemnp);
		if (!rmem) {
			XRISP_PR_ERROR("%pOF unable to acquire memory-region", rmemnp);
			return -EINVAL;
		}

		mem_info->acpu_phy = rmem->base;

		ret = of_property_read_u64(np, "size", &mem_info->size);
		if (ret) {
			XRISP_PR_WARN("%pOF: has no size property, mem_info->size = rmem->size",
				       np);
			mem_info->size = rmem->size;
		}

		mem_info->mcu_phy = mem_info->acpu_phy;

		if (!mem_info->is_smmu)
			mem_info->base = mem_info->mcu_phy;

		mem_info->alloc = xrisp_rproc_rmem_alloc;
		mem_info->release = xrisp_rproc_rmem_release;
	} else if (mem_info->type == RPROC_MEM_TYPE_DMABUF) {
		ret = of_property_read_u64(np, "size", &mem_info->size);
		if (ret) {
			XRISP_PR_WARN("%pOF: has no size property", np);
			return -EINVAL;
		}
		mem_info->alloc = xrisp_rproc_buf_alloc;
		mem_info->release = xrisp_rproc_buf_release;
	} else if (mem_info->type == RPROC_MEM_TYPE_EMBEDDED) {
		XRISP_PR_ERROR("%pOF unsupport mem type %d", np, mem_info->type);
		return -EINVAL;
	} else if (mem_info->type == RPROC_MEM_TYPE_EXTRA) {
		ret = of_property_read_u64(np, "size", &mem_info->size);
		if (ret) {
			XRISP_PR_WARN("%pOF: has no size property", np);
			return ret;
		}
		ret = of_property_read_u64(np, "acpu-phy", &mem_info->acpu_phy);
		if (ret) {
			XRISP_PR_ERROR("%pOF: has no acpu-phy property", np);
			return ret;
		}
		ret = of_property_read_u64(np, "mcu-phy", &mem_info->mcu_phy);
		if (ret) {
			XRISP_PR_WARN("%pOF: has no mcu-phy property,mcu-phy = acpu-phy ", np);
			mem_info->mcu_phy = mem_info->acpu_phy;
		}
		mem_info->alloc = xrisp_rproc_rmem_alloc;
		mem_info->release = xrisp_rproc_rmem_release;
	} else if (mem_info->type == RPROC_MEM_TYPE_CMA) {
		ret = of_property_read_u64(np, "size", &mem_info->size);
		if (ret) {
			XRISP_PR_WARN("%pOF: has no size property", np);
			return ret;
		}
		mem_info->alloc = xrisp_rproc_cma_alloc;
		mem_info->release = xrisp_rproc_cma_release;
	} else {
		XRISP_PR_ERROR("%pOF unknown mem type %d", np, mem_info->type);
		return -EINVAL;
	}

	XRISP_PR_DEBUG("%s type %d, base 0x%llx, size 0x%llx, acpu_p 0x%llx, mcu_p 0x%llx, %s %s",
			np->name, mem_info->type, mem_info->base, mem_info->size,
			mem_info->acpu_phy, mem_info->mcu_phy,
			mem_info->bootable ? "bootable" : "",
			mem_info->hold_alloc ? "hold-alloc" : "");

	return 0;
}

static int xrisp_rproc_prepare(struct rproc *rproc)
{
	int ret = 0;
	int i = 0;
	struct cam_rproc *xrisp_rproc = rproc->priv;
	struct rproc_mem_entry *mem = NULL;
	struct xrisp_rproc_mem *cam_mem = NULL;
	u32 da = 0;

	XRISP_PR_DEBUG("rproc prepare\n");

	xrisp_rproc->nb_vdev = 0;
	xrisp_rproc->max_notifyid = -1;
	xrisp_rproc->rsc_table_size = sizeof(rproc_rsc_table);
	memcpy(&xrisp_rproc->rsc_table, &rproc_rsc_table, sizeof(rproc_rsc_table));

	ret = xrisp_power_on(xrisp_rproc);
	if (ret)
		return ret;

	for (i = 0; i < xrisp_rproc->mem_count; i++) {
		cam_mem = &xrisp_rproc->mem[i];
		/* Register memory region */
		da = cam_mem->info.base;
		mem = rproc_mem_entry_init(xrisp_rproc->dev, NULL, 0,
					   cam_mem->info.size, da,
					   xrisp_rproc_mem_alloc,
					   xrisp_rproc_mem_release,
					   cam_mem->info.name);

		if (!mem) {
			ret = -ENOMEM;
			goto power_off;
		}
		mem->priv = cam_mem;
		rproc_add_carveout(rproc, mem);
	}

	XRISP_PR_DEBUG("rproc prepare finish");
	return 0;

power_off:
	xrisp_power_off(xrisp_rproc);
	return ret;
}

__printf(2, 3)
struct rproc_mem_entry *
xrisp_rproc_find_carveout_by_name(struct rproc *rproc, const char *name, ...)
{
	va_list args;
	char buf[32];
	struct rproc_mem_entry *carveout, *mem = NULL;

	if (!name)
		return NULL;

	va_start(args, name);
	vsnprintf(buf, sizeof(buf), name, args);
	va_end(args);

	list_for_each_entry(carveout, &rproc->carveouts, node) {
		/* Compare carveout and requested names */
		if (!strcmp(carveout->name, buf)) {
			mem = carveout;
			break;
		}
	}

	return mem;
}

static int xrisp_rproc_unprepare(struct rproc *rproc)
{
	struct cam_rproc *xrisp_rproc = rproc->priv;
	struct xrisp_rproc_vdev *rvdev, *rvtmp;

	list_for_each_entry_safe((rvdev), (rvtmp), (&xrisp_rproc->rvdevs), node) {
		kref_put(&rvdev->refcount, xrisp_rproc_vdev_release);
	}

	xrisp_power_off(xrisp_rproc);

	return 0;
}

static void xrisp_rproc_kick(struct rproc *rproc, int vqid)
{
	int ret = 0;
	struct cam_rproc *xrisp_rproc = rproc->priv;
	uint32_t msg[2] = {
		XRISP_RPROC_MSG_KICK,
		vqid
	};

	//XRISP_PR_DEBUG("rproc kikc vqid %d", vqid);
	if (xrisp_rproc->skip_first_kick) {
		XRISP_PR_INFO("skip first kick");
		xrisp_rproc->skip_first_kick = false;
		return;
	}

	ret = xrisp_rproc_mbox_send_sync(msg, sizeof(msg));
	if (ret)
		XRISP_PR_ERROR("kick fail ret = %d", ret);

}

static void *xrisp_rproc_da_to_va(struct rproc *rproc, u64 da, size_t len, bool *is_iomem)
{
	struct cam_rproc *xrisp_rproc = rproc->priv;
	int i = 0;
	void *va = NULL;
	struct xrisp_rproc_mem *mem = xrisp_rproc->mem;

	if (len == 0)
		return NULL;

	for (i = 0; i < xrisp_rproc->mem_count; i++) {
		if (da >= mem[i].info.base &&
		    len <= mem[i].info.size &&
		    da + len <= mem[i].info.base + mem[i].info.size) {
			s64 offset = da - mem[i].info.base;

			va = (__force void *)(mem[i].va + offset);
			if (is_iomem)
				*is_iomem = mem[i].is_iomem;
			break;
		}
	}

	XRISP_PR_DEBUG("da 0x%llx  len 0x%zx va %pK iomem %s",
			da, len, va, is_iomem ? "Y" : "N");

	return va;
}

static int xrisp_rproc_load_rsc_table(struct rproc *rproc)
{
	bool is_iomem = false;
	void *ptr;
	struct cam_rproc *xrisp_rproc = rproc->priv;
	struct rproc_mem_entry *mem;
	struct xrisp_rproc_mem *cam_mem;

	mem = xrisp_rproc_find_carveout_by_name(xrisp_rproc->rproc, "rsc-table");
	if (!mem) {
		XRISP_PR_WARN("can not fild rsc-table mem, rsc table will not load");
		return -ENOMEM;
	}
	cam_mem = mem->priv;

	ptr = rproc_da_to_va(rproc, cam_mem->info.base, xrisp_rproc->rsc_table_size, &is_iomem);

	if (!ptr)
		return -ENOMEM;

	if (is_iomem) {
		memcpy_toio((void __iomem *)ptr, &xrisp_rproc->rsc_table,
			    xrisp_rproc->rsc_table_size);
	} else {
		memcpy(ptr, &xrisp_rproc->rsc_table, xrisp_rproc->rsc_table_size);
	}

	return 0;
}

static int xrisp_rproc_load(struct rproc *rproc, const struct firmware *fw)
{
	int ret  = 0;
	bool is_iomem = false;
	void *ptr;

	ret = xrisp_rproc_load_rsc_table(rproc);
	if (ret) {
		XRISP_PR_ERROR("rproc load rsc_table fail");
		return ret;
	}

	if (rproc->elf_class != ELFCLASS64) {
		ptr = rproc_da_to_va(rproc, rproc->bootaddr, fw->size, &is_iomem);
		if (!ptr) {
			XRISP_PR_ERROR("bad da 0x%llx mem 0x%zx", rproc->bootaddr, fw->size);
			return -EINVAL;
		}
		if (fw->size) {
			if (is_iomem)
				memcpy_toio((void __iomem *)ptr, fw->data, fw->size);
			else
				memcpy(ptr, fw->data, fw->size);
		}
	} else {
		ret = rproc_elf_load_segments(rproc, fw);
	}

	return ret;
}

static int xrisp_rproc_parse_fw(struct rproc *rproc, const struct firmware *fw)
{
	int ret = 0;
	struct cam_rproc *xrisp_rproc = rproc->priv;

	rproc->cached_table = kmemdup(&xrisp_rproc->rsc_table,
				      xrisp_rproc->rsc_table_size,
				      GFP_KERNEL);
	if (!rproc->cached_table)
		return -ENOMEM;

	rproc->table_ptr = rproc->cached_table;
	rproc->table_sz = xrisp_rproc->rsc_table_size;

	return ret;
}

typedef int (*handle_vendor_resource_t)(struct rproc *rproc,
				 void *rsc, int offset, int avail);

static handle_vendor_resource_t vendor_rsc_handlers[XRISP_RSC_VENDOR_LAST] = {
	[XRISP_RSC_VENDOR_RAMLOG] = xrisp_rproc_handle_ramlog,
	[XRISP_RSC_VENDOR_VDEV] = xrisp_rproc_handle_vdev,
};

static int xrisp_rproc_handle_rsc(struct rproc *rproc, u32 rsc_type, void *rsc,
				  int offset, int avail)
{
	handle_vendor_resource_t handler;

	if (rsc_type < XRISP_RSC_VENDOR_START ||
	    rsc_type >= XRISP_RSC_VENDOR_LAST) {
		XRISP_PR_WARN("unknown vendor rsc type");
		return RSC_IGNORED;
	}
	handler = vendor_rsc_handlers[rsc_type];
	if (!handler) {
		XRISP_PR_WARN("no handler to this vendor rsc type %d", rsc_type);
		return RSC_IGNORED;
	}

	return handler(rproc, rsc, offset, avail);
}

static struct resource_table *xrisp_rproc_find_loaded_rsc_table(struct rproc *rproc,
						       const struct firmware *fw)
{
	struct cam_rproc *xrisp_rproc = rproc->priv;
	struct resource_table *rsc_tab;
	struct rproc_mem_entry *mem;
	struct xrisp_rproc_mem *cam_mem;

	pr_rsc_table(rproc->priv);

	mem = xrisp_rproc_find_carveout_by_name(rproc, "rsc-table");
	if (!mem) {
		XRISP_PR_WARN("can not find rsc-table mem, rsc table will not load");
		return NULL;
	}
	cam_mem = mem->priv;

	rsc_tab = rproc_da_to_va(rproc, cam_mem->info.base, xrisp_rproc->rsc_table_size, NULL);

	XRISP_PR_DEBUG("rsc table 0x%pK", rsc_tab);
	return rsc_tab;
}

static struct resource_table *xrisp_rproc_get_loaded_rsc_table(struct rproc *rproc,
							       size_t *table_sz)
{
	struct cam_rproc *xrisp_rproc = rproc->priv;

	*table_sz = xrisp_rproc->rsc_table_size;

	return (struct resource_table *)(void *)(&xrisp_rproc->rsc_table);
}

static int xrisp_rproc_fw_sanity_check(struct cam_rproc *xrisp_rproc, const struct firmware *fw)
{
	int ret = 0;
	return ret;
}

static int xrisp_rproc_sanity_check(struct rproc *rproc, const struct firmware *fw)
{
	int ret = 0;
	struct cam_rproc *xrisp_rproc = rproc->priv;
	const struct elf32_hdr *ehdr;
	const unsigned char elfmag[] = ELFMAG;

	ret = xrisp_rproc_fw_sanity_check(xrisp_rproc, fw);
	if (ret) {
		XRISP_PR_ERROR("xrisp fw check fail ret = %d", ret);
		return ret;
	}
	ehdr = (const struct elf32_hdr *)(const void *)fw->data;
	if (memcmp(ehdr->e_ident, elfmag, SELFMAG)) {
		XRISP_PR_DEBUG("load bin fmt fw");
		rproc->elf_class = ELFCLASSNONE;
		rproc->elf_machine = EM_NONE;
	} else {
		rproc->elf_class = ELFCLASS64;
		rproc->elf_machine = EM_AARCH64;
		ret = rproc_elf_sanity_check(rproc, fw);
		if (ret)
			XRISP_PR_ERROR("fw elf fmt cheak fail ret = %d", ret);
	}
	XRISP_PR_DEBUG("elf_class %d elf_machine %d", rproc->elf_class, rproc->elf_machine);
	return ret;
}

static u64 xrisp_rproc_get_boot_addr(struct rproc *rproc, const struct firmware *fw)
{
	int ret = 0;
	u64 boot_addr = 0;
	struct cam_rproc *xrisp_rproc = rproc->priv;

	if (rproc->elf_class != ELFCLASS64) {
		ret = of_property_read_u64(xrisp_rproc->dev->of_node, "boot-addr", &boot_addr);
		if (ret)
			XRISP_PR_ERROR("get boot_addr from dt fail ret = %d", ret);
		else
			XRISP_PR_DEBUG("bin fmt boot_addr 0x%llx", boot_addr);
	} else {
		if (!fw)
			return boot_addr;
		boot_addr = rproc_elf_get_boot_addr(rproc, fw);
		XRISP_PR_DEBUG("elf fmt boot_addr 0x%llx", boot_addr);
	}
	return boot_addr;
}

static void xrisp_rproc_coredump(struct rproc *rproc)
{
	if (rproc->dump_conf == RPROC_COREDUMP_DISABLED)
		return;
	rproc_coredump(rproc);
}

static const struct rproc_ops xrisp_rporc_ops = {
	.prepare = xrisp_rproc_prepare,
	.unprepare = xrisp_rproc_unprepare,
	.start = xrisp_rproc_start,
	.stop = xrisp_rproc_stop,
	.kick = xrisp_rproc_kick,
	.da_to_va = xrisp_rproc_da_to_va,
	.parse_fw = xrisp_rproc_parse_fw,
	.handle_rsc = xrisp_rproc_handle_rsc,
	.find_loaded_rsc_table = xrisp_rproc_find_loaded_rsc_table,
	.get_loaded_rsc_table = xrisp_rproc_get_loaded_rsc_table,
	.load = xrisp_rproc_load,
	.sanity_check = xrisp_rproc_sanity_check,
	.get_boot_addr = xrisp_rproc_get_boot_addr,
	.coredump = xrisp_rproc_coredump,
};

static void xrisp_rproc_rpmsg_work(struct work_struct *work)
{
	if (!g_xrproc)
		return;
	if (!xrisp_rproc_is_running()) {
		XRISP_PR_INFO("rproc has already shutdown");
		return;
	}

	xrisp_rproc_vq_interrupt(g_xrproc, 0);
	xrisp_rproc_vq_interrupt(g_xrproc, 1);
}

static void xrisp_rproc_boot_complete(void *priv, void *data)
{
	if (!g_xrproc)
		return;

	XRISP_PR_INFO("rproc boot complete");
	complete(&g_xrproc->boot_complete);
}

int xrisp_rpmsg_wait_complete(uint32_t times)
{
	unsigned long timeout;

	if (!g_xrproc)
		return -ENODEV;

	XRISP_PR_INFO("wait rpmsg completion");
	timeout = wait_for_completion_timeout(&g_xrproc->rpmsg_complete,
					      msecs_to_jiffies(times));
	if (timeout)
		XRISP_PR_DEBUG("rpmsg complete use time %d ms", times - jiffies_to_msecs(timeout));
	else {
		XRISP_PR_ERROR("rpmsg ept timeout");
		return -EINVAL;
	}
	return 0;
}

void xrisp_rproc_rpmsg_complete(void)
{
	if (!g_xrproc)
		return;
	complete(&g_xrproc->rpmsg_complete);
}

int xrisp_rproc_boot(int scene)
{
	int ret = 0;
	int power_cnt = 0;

	if (!g_xrproc)
		return -ENODEV;

	g_xrproc->scene = scene;

	power_cnt = atomic_read(&g_xrproc->rproc->power);
	XRISP_PR_INFO("xrisp rproc scene = %d, state = %d, power_cnt=%d", scene,
		      g_xrproc->rproc->state, power_cnt);

	if (power_cnt > 0) {
		XRISP_PR_WARN("isp already power on, exit");
		return -EBUSY;
	}

	ret = rproc_boot(g_xrproc->rproc);
	if (ret) {
		g_xrproc->scene = XRISP_NORMAL_BOOT;
		return ret;
	}

	return 0;
}

int xrisp_rproc_shutdown(void)
{
	int power_cnt = 0;
	int ret;

	if (!g_xrproc)
		return -ENODEV;

	power_cnt = atomic_read(&g_xrproc->rproc->power);
	if (power_cnt <= 0) {
		XRISP_PR_WARN("isp already power off, exit");
		return -EBUSY;
	}

	XRISP_PR_INFO("xrisp rproc scene =%d, state = %d, power_cnt=%d",
		      g_xrproc->scene, g_xrproc->rproc->state, power_cnt);

	ret = rproc_shutdown(g_xrproc->rproc);

	g_xrproc->scene = XRISP_NORMAL_BOOT;
	return ret;
}

int xrisp_mcu_set_rate(int rate)
{
	int mcu_enabled;

	if (rate != XRISP_MCU_CLK_RATE_1190M && rate != XRISP_MCU_CLK_RATE_960M) {
		XRISP_PR_ERROR("input mcu rate invalid, in_rate=%d", rate);
		return -EINVAL;
	}

	if (g_xrproc->mcu_rgltr == NULL) {
		XRISP_PR_ERROR("mcu_rgltr is NULL");
		return -EINVAL;
	}

	mcu_enabled = regulator_is_enabled(g_xrproc->mcu_rgltr);
	if (mcu_enabled == 0) {
		XRISP_PR_ERROR("mcu rate set need to rgltr_isp_mcu enable, exit");
		return -EINVAL;
	}

	if (xrisp_mcu_clk_set_rate(rate)) {
		XRISP_PR_ERROR("mcu rate set fail, rate=%d", rate);
		return -EINVAL;
	}
	if (rate == XRISP_MCU_CLK_RATE_1190M)
		XRISP_PR_INFO("mcu rate set 1190M success");
	else
		XRISP_PR_INFO("mcu rate set 960M success");

	return 0;
}

__maybe_unused
static int xrisp_bdinfo_dts_parse(struct cam_rproc *xrisp_rproc)
{
	//const char *const mcu_clk_name[] = { "clk_isp_mcu", "pclk_isp_uart", "clk_isp_timer" };
	struct fw_rsc_bd_info *bdinfo_list;
	struct device_node *np;
	//int match_idx;
	//int ret = 0;
	//t i, j;

	if (!xrisp_rproc)
		return -EINVAL;

	np = of_find_node_by_name(NULL, "xrisp_mcu_clk");
	if (!np) {
		XRISP_PR_ERROR("failed to find mcu_clk node\n");
		return -EINVAL;
	}

	bdinfo_list = xrisp_rproc->bdinfo_list;

	//r (i = 0; i < ARRAY_SIZE(mcu_clk_name); i++) {
		//match_idx = of_property_match_string(np, "clk-names", mcu_clk_name[i]);
		//if (match_idx < 0) {
		//	XRISP_PR_ERROR("failed to find clk name %s\n", mcu_clk_name[i]);
		//	return -EINVAL;
		//}

		//for (j = 0; j < XRISP_MCU_CLK_RATE_MAX; j++) {
			//ret = of_property_read_u32_index(np, xrisp_mcu_rate_prop_name[j], match_idx,
			//				 (uint32_t *)(bdinfo_list + j) + i);
			//if (ret) {
				//XRISP_PR_ERROR("failed to read %s %s\n", xrisp_mcu_rate_prop_name[j],
				//       mcu_clk_name[i]);
			//	return -EINVAL;
			//}
			//XRISP_PR_DEBUG("%s %s=%d", xrisp_mcu_rate_prop_name[j], mcu_clk_name[i],
			//	 *((uint32_t *)(bdinfo_list + j) + i));
		//}
	//}

	return 0;
}

__maybe_unused
static int xrisp_clk_name_to_id(const char *name, const char *clk_arr_name[], int count)
{
	int i;

	for (i = 0; i < count; i++) {
		if (!strcmp(name, clk_arr_name[i]))
			return i;
	}
	return -EINVAL;
}

static void xrisp_scene_set_rate_mask(uint32_t scene, struct scene_rate_info *scene_info)
{
	switch (scene) {
	case XRISP_NORMAL_BOOT:
	case XRISP_SAFE_FACE_BOOT:
		// scene_info->crg_mask = (1 << CLK_ISP_CRG_OUT_MAX) - 1;
		break;

	case XRISP_SAFE_AON_BOOT:
		// scene_info->crg_mask = ((1 << CLK_ISP2CSI_FE) | (1 << CLK_ISP_CVE) |
		//			(1 << CLK_ISP_FE_CORE0) | (1 << CLK_ISP_FE_ROUTER));
		break;

	case XRISP_SHAKE_BOOT:
		scene_info->crg_mask = 0;
		break;

	default:
		scene_info->crg_mask = 0;
		break;
	}

	// scene_info->mcu_mask = (1 << ISP_MCU_OUT_MAX) - 1;
}

__maybe_unused
static int xrisp_scene_info_dts_parse(struct cam_rproc *xrisp_rproc)
{
	//extern const char *xrisp_mcu_rate_prop_name[XRISP_MCU_CLK_RATE_MAX];
	//extern const char *xrisp_rate_prop_name[XRISP_CLK_RATE_MAX];
	const char *mcu_rate_name, *crg_rate_name;
	struct scene_rate_info *scene_info;
	struct device_node *np_scene;
	struct device_node *np;
	int scene_num = 0;
	int ret = 0;
	int i = 0;

	if (!xrisp_rproc)
		return -EINVAL;

	np = xrisp_rproc->dev->of_node;
	np_scene = of_get_child_by_name(np, "scene-info");
	if (!np_scene) {
		XRISP_PR_ERROR("failed to get scene info node\n");
		return -EINVAL;
	}

	scene_num = of_property_count_strings(np_scene, "scene_names");
	if (scene_num < 0 || scene_num != XRISP_BOOT_SCENE_MAX) {
		XRISP_PR_ERROR("failed to get scene_names num, scene_num=%d\n", scene_num);
		return -EINVAL;
	}

	scene_info = xrisp_rproc->scene_rate_info_list;

	for (i = 0; i < scene_num; i++) {
		ret = of_property_read_string_index(np_scene, "scene_names", i,
						    &scene_info[i].scene_name);
		if (ret) {
			XRISP_PR_ERROR("failed to get idx=%d scene name\n", i);
			return -EINVAL;
		}
	}

	for (i = 0; i < scene_num; i++) {
		ret = of_property_read_string_index(np_scene, scene_info[i].scene_name, 0,
						    &mcu_rate_name);
		if (ret) {
			XRISP_PR_ERROR("failed to get scene:%s mcu_rate_name, ret = %d\n",
				       scene_info[i].scene_name, ret);
			return -EINVAL;
		}
		//ret = xrisp_clk_name_to_id(mcu_rate_name, xrisp_mcu_rate_prop_name,
		//			   XRISP_MCU_CLK_RATE_MAX);
		if (ret < 0) {
			XRISP_PR_ERROR("failed to get scene:%s mcu_rate_id(%s)\n",
				       scene_info[i].scene_name, mcu_rate_name);
			return -EINVAL;
		}
		scene_info[i].mcu_rate_id = ret;
	}

	for (i = 0; i < scene_num; i++) {
		ret = of_property_read_string_index(np_scene, scene_info[i].scene_name, 1,
						    &crg_rate_name);
		if (ret) {
			XRISP_PR_ERROR("failed to get scene:%s crg_rate_name, ret = %d\n",
				       scene_info[i].scene_name, ret);
			return -EINVAL;
		}
		//ret = xrisp_clk_name_to_id(crg_rate_name, xrisp_rate_prop_name, XRISP_CLK_RATE_MAX);
		if (ret < 0) {
			XRISP_PR_ERROR("failed to get scene:%s crg_rate_id(%s)\n",
				       scene_info[i].scene_name, crg_rate_name);
			return -EINVAL;
		}
		scene_info[i].crg_rate_id = ret;
	}

	for (i = 0; i < scene_num; i++)
		xrisp_scene_set_rate_mask(i, &scene_info[i]);

	XRISP_PR_INFO("get scene info success\n");
	return 0;
}

int xrisp_isp_power_up(struct xrisp_power_up *powerup_set)
{
	int ret = 0;

	if (!g_xrproc)
		return -ENODEV;

	if (powerup_set->scene >= XRISP_BOOT_SCENE_MAX) {
		XRISP_PR_ERROR("scene %d is invalid", powerup_set->scene);
		return -EINVAL;
	}
	mutex_lock(&g_xrproc->power_lock);
	if (atomic_inc_return(&g_xrproc->power_count) > 1) {
		XRISP_PR_INFO("power_count %d ", atomic_read(&g_xrproc->power_count));
		mutex_unlock(&g_xrproc->power_lock);
		return 0;
	}
	XRISP_PR_INFO("power_count %d ", atomic_read(&g_xrproc->power_count));


	xrisp_store_pipergltr_set(powerup_set->domain, MAX_XISP_DOMAIN_NUM);
	ret = xrisp_rproc_boot(powerup_set->scene);
	if (ret) {
		edr_drv_submit_api(EDR_MCU, EDR_FW_BOOT_ERROR,
				EDR_RAMLOG | EDR_LOGCAT | EDR_KERNEL_KMSG | EDR_OFFLINELOG, 1, 1, 0);
		goto boot_fail;
	}

	mutex_unlock(&g_xrproc->power_lock);
	xrisp_rproc_boot_stage_wait(XRISP_BOOT_STAGE_ISP_SERVICE_ONLINE,
				STAGE_ISP_SERVICE_READY_WAIT_TIMEOUT);
	return 0;

boot_fail:

	atomic_dec(&g_xrproc->power_count);
	mutex_unlock(&g_xrproc->power_lock);
	return ret;
}

int xrisp_isp_power_down(void)
{
	int ret = 0;

	if (!g_xrproc)
		return -ENODEV;

	mutex_lock(&g_xrproc->power_lock);
	if (!atomic_dec_and_test(&g_xrproc->power_count)) {
		XRISP_PR_INFO("power_count != 0, power_count = %d ", atomic_read(&g_xrproc->power_count));
		mutex_unlock(&g_xrproc->power_lock);
		return 0;
	}

	XRISP_PR_INFO("power_count = %d ", atomic_read(&g_xrproc->power_count));


	ret = xrisp_rproc_shutdown();


	mutex_unlock(&g_xrproc->power_lock);

	return ret;
}

void xrisp_rproc_boot_stage_complete(uint32_t stage)
{
	if (!g_xrproc) {
		XRISP_PR_ERROR("g_xrproc is not initialized");
		return;
	}

	if (stage >= XRISP_BOOT_STAGE_INVALID) {
		XRISP_PR_ERROR("Unknown stage: %u", stage);
		return;
	}

	switch (stage) {
	case XRISP_BOOT_STAGE_ISP_BOOT_DONE:
		complete(&g_xrproc->boot_complete);
		pr_info("ISP boot done");
		break;

	case XRISP_BOOT_STAGE_ISP_IPCM_READY:
		complete(&g_xrproc->isp_ipcm_ready);
		pr_info("ISP IPCM ready");
		break;

	case XRISP_BOOT_STAGE_ISP_SERVICE_ONLINE:
		complete(&g_xrproc->isp_service_online);
		pr_info("ISP service online");
		break;

	default:
		XRISP_PR_ERROR("Unknown stage: %u", stage);
		break;
	}
}

int xrisp_rproc_boot_stage_wait(uint32_t stage, uint32_t timeout_ms)
{
	unsigned long time_left;
	struct completion *comp;
	int ret = 0;

	if (!g_xrproc) {
		XRISP_PR_ERROR("g_xrproc is not initialized");
		return -ENODEV;
	}

	if (stage >= XRISP_BOOT_STAGE_INVALID) {
		XRISP_PR_ERROR("Unknown stage: %u", stage);
		return -EINVAL;
	}

	switch (stage) {
	case XRISP_BOOT_STAGE_ISP_BOOT_DONE:
		comp = &g_xrproc->boot_complete;
		break;

	case XRISP_BOOT_STAGE_ISP_IPCM_READY:
		comp = &g_xrproc->isp_ipcm_ready;
		break;

	case XRISP_BOOT_STAGE_ISP_SERVICE_ONLINE:
		comp = &g_xrproc->isp_service_online;
		break;

	default:
		XRISP_PR_ERROR("Invalid stage: %u", stage);
		ret = -EINVAL;
		break;
	}

	if (ret)
		return ret;

	time_left = wait_for_completion_interruptible_timeout(comp, msecs_to_jiffies(timeout_ms));
	if (!time_left) {
		XRISP_PR_WARN("Stage %s timeout", BOOT_STAGE(stage));
		// return -ETIMEDOUT;
		return 0;
	}

	XRISP_PR_DEBUG("Stage %s done, waited %u ms", BOOT_STAGE(stage),
		timeout_ms - jiffies_to_msecs(time_left));
	return 0;
}

static int xrisp_rproc_isp_service_online_comp(void *data, unsigned int len)
{
	uint32_t stage = *(uint32_t *)data;

	xrisp_rproc_boot_stage_complete(stage);
	return 0;
}

static void xrisp_rproc_register_isp_service_ops(void)
{
	xrisp_ipcm_topic_ops_register(IPCC_TOPIC_START, xrisp_rproc_isp_service_online_comp);
}

static void xrisp_rproc_unregister_isp_service_ops(void)
{
	xrisp_ipcm_topic_ops_unregister(IPCC_TOPIC_START);
}

int xrisp_rproc_ioctl(void *cmd, struct xrisp_rproc_ctx_data *data)
{
	int ret = 0;
	struct xrisp_control_arg *arg;

	if (!cmd)
		return -EINVAL;

	if (!g_xrproc) {
		XRISP_PR_ERROR("no device");
		return -ENODEV;
	}

	arg = (struct xrisp_control_arg *)cmd;

	switch (arg->op_code) {
	case XRISP_RPROC_POWER_UP: {
		struct xrisp_power_up isp_powerup_set;

		ret = copy_from_user(&isp_powerup_set, u64_to_user_ptr(arg->handle),
				     sizeof(struct xrisp_power_up));
		if (ret)
			break;

		XRISP_PR_DEBUG("CAMERA_IOC_CMD_ISP_POWER_UP start");

		if (atomic_read(&data->power_count) == 1) {
			ret = -EBUSY;
			break;
		}

		if (atomic_inc_return(&data->power_count) > 1) {
			XRISP_PR_INFO("skip power on ctx %d power_count %d",
				      data->ctx_id, atomic_read(&data->power_count));
			goto power_up_done;
		}

		ret = xrisp_isp_power_up(&isp_powerup_set);

power_up_done:
		XRISP_PR_DEBUG("ctx %d power_count %d", data->ctx_id,
			       atomic_read(&data->power_count));
		if (ret) {
			atomic_dec(&data->power_count);
			XRISP_PR_ERROR("CAMERA_IOC_CMD_ISP_POWER_UP failed");
		} else {
			XRISP_PR_DEBUG("CAMERA_IOC_CMD_ISP_POWER_UP success");
		}
	}
	break;

	case XRISP_RPROC_POWER_DOWN: {
		struct xrisp_power_down isp_powerdown_set;

		ret = copy_from_user(&isp_powerdown_set, u64_to_user_ptr(arg->handle),
				     sizeof(struct xrisp_power_down));
		if (ret)
			break;

		XRISP_PR_DEBUG("CAMERA_IOC_CMD_ISP_POWER_DOWN start");

		if (atomic_read(&data->power_count) == 0) {
			ret = -ENODEV;
			break;
		}

		if (!atomic_dec_and_test(&data->power_count)) {
			XRISP_PR_INFO("skip power down ctx %d power_count %d",
				       data->ctx_id, atomic_read(&data->power_count));
			goto power_down_done;
		}

		ret = xrisp_isp_power_down();

power_down_done:
		XRISP_PR_DEBUG("ctx %d power_count %d", data->ctx_id,
			       atomic_read(&data->power_count));
		if (ret) {
			atomic_inc(&data->power_count);
			XRISP_PR_ERROR("CAMERA_IOC_CMD_ISP_POWER_DOWN failed");
		} else
			XRISP_PR_DEBUG("CAMERA_IOC_CMD_ISP_POWER_DOWN success");
	}
	break;

	case XRISP_RPROC_SET_DVFS: {
		struct xrisp_dvfs dvfs;

		if (arg->size != sizeof(dvfs)) {
			XRISP_PR_ERROR("invalid cmd size %d\n", arg->size);
			ret = -EINVAL;
			break;
		}

		if (copy_from_user(&dvfs, u64_to_user_ptr(arg->handle), arg->size) != 0) {
			XRISP_PR_ERROR("failed copy from user\n");
			ret = -EFAULT;
			break;
		}

		mutex_lock(&g_xrproc->power_lock);
		if (!xrisp_rproc_is_running()) {
			XRISP_PR_ERROR("isp is not running, can't set dvfs!\n");
			mutex_unlock(&g_xrproc->power_lock);
			ret = -EINVAL;
			break;
		}

		ret = xrisp_dvfs_set(dvfs.dvfs_set);
		mutex_unlock(&g_xrproc->power_lock);

		if (ret)
			XRISP_PR_ERROR("dvfs set level[%d] failed, ret = %d\n", dvfs.dvfs_set, ret);
		else
			XRISP_PR_DEBUG("dvfs set level[%d] success\n", dvfs.dvfs_set);

	} break;
	case XRISP_RPROC_SET_MCU_RATE: {
		struct xrisp_mcu_rate rate;

		if (arg->size != sizeof(rate)) {
			XRISP_PR_ERROR("invalid cmd size %d\n", arg->size);
			ret = -EINVAL;
			break;
		}

		if (copy_from_user(&rate, u64_to_user_ptr(arg->handle), arg->size) != 0) {
			XRISP_PR_ERROR("failed copy from user\n");
			ret = -EFAULT;
			break;
		}

		mutex_lock(&g_xrproc->power_lock);
		if (!xrisp_rproc_is_running()) {
			XRISP_PR_ERROR("isp is not running, can't set dvfs!\n");
			mutex_unlock(&g_xrproc->power_lock);
			ret = -EINVAL;
			break;
		}

		ret = xrisp_mcu_clk_set_rate(rate.mcu_rate);
		mutex_unlock(&g_xrproc->power_lock);

		if (ret)
			XRISP_PR_ERROR("mcu rate set level[%d] failed, ret = %d\n", rate.mcu_rate, ret);
		else
			XRISP_PR_DEBUG("mcu rate set level[%d] success\n", rate.mcu_rate);

	} break;

	default:
		XRISP_PR_ERROR("no such cmd");
		ret = -ENOIOCTLCMD;
		break;
	}

	return ret;
}

static int xrisp_rproc_probe(struct platform_device *pdev)
{
	int ret = 0;
	int count = 0;
	struct device_node *np = pdev->dev.of_node;
	struct device_node *memnp;
	struct device_node *child;
	struct cam_rproc *xrisp_rproc;
	struct rproc *rproc;
	const char *fw_name;
	const char *uart_mux;
	struct of_phandle_args iommu_spec;

	XRISP_PR_DEBUG("probe start");

	ret = xring_isp_reg_iomap();
	if (ret)
		return ret;

	ret = rproc_of_parse_firmware(&pdev->dev, 0, &fw_name);
	if (ret) {
		XRISP_DEV_ERROR(&pdev->dev, "failed to parse firmware-name property, ret = %d\n",
			ret);
		return ret;
	}

	rproc = devm_rproc_alloc(&pdev->dev, pdev->name, &xrisp_rporc_ops,
				  fw_name, sizeof(*xrisp_rproc));
	if (!rproc) {
		XRISP_DEV_ERROR(&pdev->dev, "rproc alloc fail");
		return -ENOMEM;
	}

	XRISP_DEV_INFO(&pdev->dev, "rproc index %d", rproc->index);

	rproc->auto_boot = false;
	rproc->dump_conf = RPROC_COREDUMP_DISABLED;

	xrisp_rproc = (struct cam_rproc *)rproc->priv;

	dev_set_name(&rproc->dev, "xrisp-rproc");
	xrisp_rproc->dev = &pdev->dev;
	xrisp_rproc->rproc = rproc;
	atomic_set(&xrisp_rproc->power_count, 0);
	mutex_init(&xrisp_rproc->power_lock);
	platform_set_drvdata(pdev, xrisp_rproc);

	ret = of_property_read_string_index(np, "isp-uart-mux",
					0, &uart_mux);
	if (ret == 0 && strcmp(uart_mux, "enable") == 0)
		xrisp_rproc->uart_mux_enable = true;
	else
		xrisp_rproc->uart_mux_enable = false;

	memnp = of_find_node_by_name(np, "xrisp,device-memory");
	if (!memnp) {
		XRISP_PR_ERROR("%pOF has no xrisp,device-memory property", np);
		ret = -ENODEV;
		goto free_rproc;
	}
	xrisp_rproc->mem_count = of_get_child_count(memnp) + 1;
	xrisp_rproc->mem = devm_kmalloc_array(&pdev->dev, xrisp_rproc->mem_count,
					      sizeof(struct xrisp_rproc_mem),
					      GFP_KERNEL);
	if (!xrisp_rproc->mem) {
		XRISP_PR_ERROR("alloc mem info fail");
		ret = -ENOMEM;
		goto free_rproc;
	}

	for_each_child_of_node(memnp, child) {
		if (strcmp(child->name, "fw-boot") == 0) {
			u64 buf_size = 0;
			u64 base = 0;
			struct cam_mem_info *mem_info;
			u64 fw_size = 0xc00000;
			char fw_run_name[32] = "fw-run";
			u32 mem_type = 0;
			bool bootable = true;

			ret = of_property_read_u64(child, "size", &buf_size);
			if (ret) {
				XRISP_PR_WARN("%pOF: has no size property", child);
				goto free_rproc;
			}

			ret = of_property_read_u64(child, "iova", &base);
			if (ret) {
				XRISP_PR_WARN("%pOF: has no iova property", child);
				goto free_rproc;
			}

			ret = of_property_read_u32(child, "mem-type", &mem_type);
			if (ret) {
				XRISP_PR_ERROR("%pOF: has no mem-type property", child);
				return -EINVAL;
			}

			bootable = of_property_read_bool(child, "bootable");

			mem_info = &xrisp_rproc->mem[count].info;
			mem_info->is_smmu = true;
			mem_info->type = mem_type;
			mem_info->bootable = bootable;
			mem_info->size = fw_size;
			mem_info->base = base;
			strscpy(mem_info->name, child->name, sizeof(mem_info->name));
			mem_info->alloc = xrisp_rproc_buf_alloc;
			mem_info->release = xrisp_rproc_buf_release;
			count++;

			mem_info = &xrisp_rproc->mem[count].info;
			mem_info->is_smmu = true;
			mem_info->type = mem_type;
			mem_info->bootable = false;
			mem_info->size = buf_size - fw_size;
			mem_info->base = base + fw_size;
			strscpy(mem_info->name, fw_run_name, sizeof(mem_info->name));
			mem_info->alloc = xrisp_rproc_buf_alloc;
			mem_info->release = xrisp_rproc_buf_release;
			count++;
			continue;
		}

		ret = xrisp_of_parse_device_address(child, &xrisp_rproc->mem[count].info);
		if (ret) {
			XRISP_PR_ERROR("parse xrisp,device-memory fail");
			goto free_rproc;
		}
		count++;
	}

	xrisp_rproc->workqueue = create_workqueue("xrisp-rproc-wq");
	if (!xrisp_rproc->workqueue) {
		XRISP_PR_ERROR("create workqueue fail");
		ret = -ENODEV;
		goto free_rproc;

	}
	INIT_WORK(&xrisp_rproc->kick_work, xrisp_rproc_rpmsg_work);
	INIT_WORK(&xrisp_rproc->time_sync_work, xrisp_rproc_time_sync_work);

	xrisp_rproc->bypass_smmu = of_property_read_bool(np, "iommu-bypass");

	if (!xrisp_rproc->bypass_smmu) {
		xrisp_rproc->domain = iommu_get_domain_for_dev(xrisp_rproc->dev);
		if (!xrisp_rproc->domain) {
			XRISP_DEV_ERROR(&pdev->dev, "get iommu domain fail");
			ret = -ENODEV;
			goto destroy_workqueue;
		}
		ret = of_parse_phandle_with_args(np, "iommus",
						"#iommu-cells", 0, &iommu_spec);
		if (ret) {
			XRISP_DEV_ERROR(&pdev->dev, "parse iommus sid fail");
			ret = -ENODEV;
			goto destroy_workqueue;
		}
		xrisp_rproc->sid = iommu_spec.args[0];
		xrisp_rproc->ssid = iommu_spec.args[1];
	}

	xrisp_rproc->mcu_rgltr = devm_regulator_get(xrisp_rproc->dev, "isp_mcu");
	if (IS_ERR_OR_NULL(xrisp_rproc->mcu_rgltr)) {
		ret = -ENODEV;
		goto destroy_workqueue;
	}

	init_completion(&xrisp_rproc->boot_complete);
	init_completion(&xrisp_rproc->isp_ipcm_ready);
	init_completion(&xrisp_rproc->isp_service_online);

	init_completion(&xrisp_rproc->rpmsg_complete);

	xrisp_rproc->xrisp_wakelock = wakeup_source_register(NULL, "xrisp_wakelock");
	if (!xrisp_rproc->xrisp_wakelock) {
		pr_err("wakelock register fail");
		ret = -ENODEV;
		goto destroy_workqueue;
	}

	ret = xrisp_rproc_mbox_init();
	if (ret)
		goto free_wakelock;

	xrisp_rproc_topic_ops_register();
	xrisp_rproc_msg_register(XRISP_RPROC_MSG_BOOT_DONE,
				xrisp_rproc_boot_complete, xrisp_rproc);
	ret = devm_rproc_add(&pdev->dev, rproc);
	if (ret) {
		XRISP_DEV_ERROR(&pdev->dev, "rproc add fail ret = %d", ret);
		goto mbox_exit;
	}

	xrisp_rproc_wfi_ack_irq_register(xrisp_rproc);

	xrisp_rproc_add_ipcm_subdev(xrisp_rproc);
	xrisp_rproc_add_mpu_subdev(xrisp_rproc);
	xrisp_rproc_add_ramlog_subdev(xrisp_rproc);
	xrisp_rproc_register_isp_service_ops();


	idr_init(&xrisp_rproc->notifyids);
	INIT_LIST_HEAD(&xrisp_rproc->rvdevs);

	rproc_debugfs_init(xrisp_rproc);
	xrisp_mem_misc_init();

	g_xrproc = xrisp_rproc;
	XRISP_DEV_INFO(&pdev->dev, "probe done iommu %s",
			 xrisp_rproc->bypass_smmu ? "disable" : "enable");
	return 0;
mbox_exit:
	xrisp_rproc_mbox_exit();
free_wakelock:
	wakeup_source_unregister(xrisp_rproc->xrisp_wakelock);
destroy_workqueue:
	flush_workqueue(xrisp_rproc->workqueue);
	destroy_workqueue(xrisp_rproc->workqueue);
free_rproc:
	g_xrproc = NULL;
	XRISP_PR_ERROR("probe fail ret = %d", ret);

	return ret;
}

static void xrisp_rproc_remove(struct platform_device *pdev)
{
	struct cam_rproc *xrisp_rproc = NULL;
	struct xrisp_rproc_mem *mem = NULL;
	int i = 0;

	XRISP_PR_INFO("remove start");
	xrisp_rproc = platform_get_drvdata(pdev);
	if (!xrisp_rproc)
		return;

	xrisp_rproc_shutdown();
	xrisp_mem_misc_exit();

	for (i = 0; i < xrisp_rproc->mem_count; i++) {
		mem = &xrisp_rproc->mem[i];
		mem->info.hold_alloc = false;
		mem->info.release(xrisp_rproc->rproc, mem);
	}

	rproc_debugfs_exit(xrisp_rproc);

	wakeup_source_unregister(xrisp_rproc->xrisp_wakelock);

	idr_destroy(&xrisp_rproc->notifyids);

	xrisp_rproc_topic_ops_unregister();
	xrisp_rproc_mbox_exit();
	cancel_work_sync(&xrisp_rproc->kick_work);
	flush_workqueue(xrisp_rproc->workqueue);
	destroy_workqueue(xrisp_rproc->workqueue);
	xrisp_rproc_remove_mpu_subdev(xrisp_rproc);
	//xrisp_rproc_remove_reg_subdev(xrisp_rproc);
	xrisp_rproc_remove_ipcm_subdev(xrisp_rproc);
	xrisp_rproc_remove_ramlog_subdev(xrisp_rproc);
	xrisp_rproc_unregister_isp_service_ops();

	xring_isp_reg_iounmap();

	XRISP_PR_INFO("remove done");
}

#ifdef CONFIG_PM_SLEEP
static int xrisp_runtime_suspend(struct device *dev)
{
	int ret = 0;

	pr_info("%s +\n", __func__);

	if (!xrisp_rproc_is_running())
		XRISP_PR_INFO("%s isp already closed\n", __func__);
	else
		XRISP_PR_INFO("%s isp is running\n", __func__);

	pr_info("%s -\n", __func__);

	return ret;
}

static int xrisp_runtime_resume(struct device *dev)
{
	int ret = 0;

	pr_info("%s +\n", __func__);

	pr_info("%s -\n", __func__);
	return ret;
}
#else
static int xrisp_runtime_suspend(struct device *dev)
{
	return 0;
}
static int xrisp_runtime_resume(struct device *dev)
{
	return 0;
}
#endif /* !CONFIG_PM_SLEEP */

static const struct dev_pm_ops xrisp_pm_ops = {
	SET_SYSTEM_SLEEP_PM_OPS(xrisp_runtime_suspend, xrisp_runtime_resume)
};

static const struct of_device_id rproc_match_table[] = {

	{ .compatible = "xring,cam-remote-proc", },
	{}
};

static struct platform_driver xrisp_rproc_driver = {
	.probe = xrisp_rproc_probe,
	.remove = xrisp_rproc_remove,
	.driver = {
		.name = "cam-remote-proc",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(rproc_match_table),
		.pm = &xrisp_pm_ops,
	},
};

int xrisp_rproc_init(void)
{
	int ret = 0;

	ret = platform_driver_register(&xrisp_rproc_driver);
	if (ret)
		XRISP_PR_ERROR("register driver failed");

	return ret;
}

void xrisp_rproc_exit(void)
{
	platform_driver_unregister(&xrisp_rproc_driver);
}

MODULE_AUTHOR("Zhen Bin<zhenbin@xiaomi.com>");
MODULE_DESCRIPTION("x-ring camera rproc");
MODULE_LICENSE("GPL v2");
