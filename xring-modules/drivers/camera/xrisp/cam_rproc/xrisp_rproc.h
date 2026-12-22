/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRING_RPROC_H
#define XRING_RPROC_H

#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/version.h>
#include <linux/dma-buf.h>
#include <linux/firmware.h>
#include <linux/irqreturn.h>
#include <linux/remoteproc.h>
#include <linux/miscdevice.h>
#include <soc/xring/ipc/xr_rproc.h>
#include <dt-bindings/xring/xrisp/xrisp_rproc_dt.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include <dt-bindings/xring/platform-specific/ipc_resource.h>
#include <dt-bindings/xring/platform-specific/xrisp_ipcc_top.h>

#include "memory_layout.h"
#include "xrisp_clk_api.h"
#include "xrisp_rproc_api.h"
#include "xrisp_clk_core_hw.h"

#define XRISP_MAX_NAME_LEN (32)
// #define BL31_SUPPROT_DMA_RESET
#define XRISP_TIME_SYNC_INTERVAL (180000)

#define ISP_RPSMG_WAIT_TIME_MS	 (500)
#define ISP_SERVICE_WAIT_TIME_MS (800)

#define STAGE_ISP_BOOT_DONE_WAIT_TIMEOUT     (5000)
#define STAGE_ISP_IPCM_READY_WAIT_TIMEOUT    (5000)
#define STAGE_ISP_SERVICE_READY_WAIT_TIMEOUT (5000)

#define BOOT_STAGE(stage)                                                        \
	((stage == XRISP_BOOT_STAGE_ISP_BOOT_DONE)      ? "isp_boot" :           \
	 (stage == XRISP_BOOT_STAGE_ISP_IPCM_READY)     ? "isp_ipcm_ready" :     \
	 (stage == XRISP_BOOT_STAGE_ISP_SERVICE_ONLINE) ? "isp_service_online" : \
	 "unknown")

extern atomic_t rproc_stop;

struct cam_rproc;
struct xrisp_rproc_mem;

struct cam_mem_info {
	char name[XRISP_MAX_NAME_LEN];
	bool hold_alloc; /* if true alloc mem in probe */
	uint32_t type;
	dma_addr_t base;
	uint64_t size;
	uint64_t acpu_phy;
	uint64_t mcu_phy;
	bool bootable;
	bool is_smmu;
	int (*alloc)(struct rproc *rproc,
		struct xrisp_rproc_mem *mem);
	int (*release)(struct rproc *rproc,
		struct xrisp_rproc_mem *mem);
};

struct xrisp_rproc_mem {
	struct cam_rproc *xrproc;

	struct cam_mem_info info;
	bool allocated;
	bool smmu_mapped;

	dma_addr_t dma_handle;
	void __iomem *va;
	bool is_iomem;

	struct dentry *dentry;
	struct dma_buf *buf;
	struct sg_table *sgtlb;
	struct sg_table_pa *sgt_pa; //safe
	struct dma_buf_attachment *dma_attach;
	enum dma_data_direction dma_dir;
	struct iosys_map kmap;
};

enum xrisp_fw_resource_type {
	XRISP_RSC_VENDOR_START = RSC_VENDOR_START,
	XRISP_RSC_VENDOR_RAMLOG = RSC_VENDOR_START,
	XRISP_RSC_VENDOR_VDEV,
	XRISP_RSC_VENDOR_LAST,
	XRISP_RSC_VENDOR_END = RSC_VENDOR_END,
};

/* fw_rsc_config is not used, just follow nuttx's definition */
struct fw_rsc_config {
	uint32_t h2r_buf_size;
	uint32_t r2h_buf_size;
	uint32_t reserved[14];
} __packed;

struct fw_rsc_vdev_buffer {
	uint32_t da;
	uint32_t pa;
	uint32_t len;
	uint32_t reserved[2];
} __packed;

/* The feature bitmap for virtio rpmsg */
#define VIRTIO_RPMSG_F_NS	0 /* RP supports name service notifications */

struct fw_rsc_bd_info {
	uint32_t mcu_clock;
	uint32_t uart_clock;
	uint32_t timer_clock;
	uint64_t time_offset;
} __packed;

struct xrisp_rproc_rsc_table {
	/* keep `struct xrisp_rproc_rsc_table` same with nuttx */
	struct resource_table rsc_tbl_hdr;
	unsigned int offset[2];
	struct fw_rsc_hdr log_trace_hdr;
	struct fw_rsc_trace log_trace;
	struct fw_rsc_hdr rpmsg_vdev_hdr;
	struct fw_rsc_vdev rpmsg_vdev;
	struct fw_rsc_vdev_vring rpmsg_vring0;
	struct fw_rsc_vdev_vring rpmsg_vring1;
	struct fw_rsc_config config;
	/* xrisp add vendor rsc start */
	struct fw_rsc_vdev_buffer rpmsg_vbuffer;
	/* xrisp add vendor rsc end */
	struct fw_rsc_bd_info bd_info;
} __aligned(8);

extern const struct xrisp_rproc_rsc_table rproc_rsc_table;

struct xrisp_rproc_ramlog {
	char name[XRISP_MAX_NAME_LEN];
	struct rproc_subdev subdev;
	void *priv;
	int (*ramlog_start)(void *priv);
	void (*ramlog_stop)(void *priv, bool crashed);
	bool avail;
	struct rproc *rproc;
	u32 rsc_offset;
	struct rproc_mem_entry *logmem;
};

struct xrisp_rproc_reg {
	char name[XRISP_MAX_NAME_LEN];
	struct rproc_subdev subdev;
	struct miscdevice regdev;
	void *priv;
	int (*regdev_start)(void *priv);
	void (*regdev_stop)(void *priv, bool crashed);
	bool avail;
	struct rproc *rproc;
	u32 rsc_offset;
	struct rproc_mem_entry *logmem;
	struct completion sig_kill;
	struct task_struct *user_task;
	struct wait_queue_head wait_q;
};

struct xrisp_rproc_mpu {
	char name[XRISP_MAX_NAME_LEN];
	struct rproc_subdev subdev;
	void *priv;
	int (*rproc_mpu_start)(void *priv);
	void (*rproc_mpu_stop)(void *priv, bool crashed);
	struct mutex lock;
	bool avail;
	struct rproc *rproc;
	u32 rsc_offset;
};

struct xrisp_rproc_ipcm {
	struct rproc *rproc;
	struct rproc_subdev subdev;
	int (*ipcm_start)(void *priv);
	void (*ipcm_stop)(void *priv, bool crashed);
	struct rproc_mem_entry *mem;
	bool avail;
	struct completion wfi_ack_complete;
};

struct xrisp_rproc_vring {
	void *va;
	int len;
	u32 da;
	u32 align;
	int notifyid;
	struct xrisp_rproc_vdev *rvdev;
	struct virtqueue *vq;
};

struct xrisp_rproc_vdev {
	struct kref refcount;

	struct rproc_subdev subdev;
	struct device dev;

	unsigned int id;
	struct list_head node;
	struct cam_rproc *xrisp_rproc;
	struct xrisp_rproc_vring vring[RVDEV_NUM_VRINGS];
	u32 rsc_offset;
	u32 index;
};

struct rproc_mbox_work {
	struct work_struct work;
	enum xrisp_rproc_msg_type msg_type;
	uint32_t data[MBOX_MAX_DATA_REG];
	void *priv;
	callback_func_t callback;
};

struct rproc_mbox_msg_cb {
	void *priv;
	callback_func_t callback;
};

struct scene_rate_info {
	const char *scene_name;
	uint8_t mcu_rate_id;
	uint8_t crg_rate_id;
	uint32_t mcu_mask;
	uint32_t crg_mask;
};

struct cam_rproc {
	struct device *dev;
	void *mcu_base;
	struct rproc *rproc;
	struct dentry *dentry;
	struct dentry *rpmsg_dentry;
	struct xrisp_rproc_rsc_table rsc_table;
	size_t rsc_table_size;
	struct completion boot_complete;
	struct completion isp_ipcm_ready;
	struct completion isp_service_online;

	struct completion rpmsg_complete;
	bool uart_mux_enable;
	struct iommu_domain *domain;
	bool bypass_smmu;
	uint32_t sid;
	uint32_t ssid;
	struct xrisp_rproc_mem *mem;
	uint32_t mem_count;
	struct xrisp_rproc_ramlog ramlog;
	struct xrisp_rproc_reg regdev;
	struct xrisp_rproc_mpu rproc_mpu;
	struct xrisp_rproc_ipcm rproc_ipcm;
	struct list_head rvdevs;
	int nb_vdev;
	struct idr notifyids;
	int max_notifyid;
	bool skip_first_kick;
	struct workqueue_struct *workqueue;
	struct work_struct kick_work;
	struct regulator *mcu_rgltr;
	struct regulator *media2_rgltr;
	uint32_t scene;
	atomic_t power_count;
	struct mutex power_lock;
	struct fw_rsc_bd_info bdinfo_list[XRISP_MCU_CLK_RATE_MAX];
	struct scene_rate_info scene_rate_info_list[XRISP_BOOT_SCENE_MAX];
	struct timer_list time_sync_timer;
	struct work_struct time_sync_work;
	struct wakeup_source *xrisp_wakelock;
};

extern struct cam_rproc *g_xrproc;
extern uint64_t boot_timeout_ms;
extern pid_t g_provider_pid;
extern struct task_struct *provider_task;
extern struct task_struct *current_task;
extern const char *xrisp_mcu_rate_prop_name[XRISP_MCU_CLK_RATE_MAX];

#define RPROC_STATUS(state)	(state == RPROC_OFFLINE ? "offline" :		\
				(state == RPROC_SUSPENDED) ? "suspend" :	\
				(state == RPROC_RUNNING) ? "running" :		\
				(state == RPROC_CRASHED) ? "crashed" :		\
				(state == RPROC_DELETED) ? "deleted" :		\
				(state == RPROC_ATTACHED) ? "attached" :	\
				 "unkonw")

struct time_sync_msg {
	uint32_t msg;
	uint64_t time_offset;
};

#define XRISP_RPROC_IPC_ID IPC_VC_PERI_NS_AP_ISP_CAMERA

ktime_t xrisp_get_time_offset(void);
int rproc_debugfs_init(struct cam_rproc *xrisp_rproc);
void rproc_debugfs_exit(struct cam_rproc *xrisp_rproc);
struct dentry *rpmsg_debugfs_get_root(void);

int rproc_mem_debugfs_install(struct cam_rproc *xrisp_rproc, struct xrisp_rproc_mem *mem);
void rproc_mem_debugfs_uninstall(struct cam_rproc *xrisp_rproc, struct xrisp_rproc_mem *mem);

int xrisp_rproc_mbox_init(void);
void xrisp_rproc_mbox_exit(void);
int xrisp_rproc_mbox_send_sync(unsigned int *tx_buffer, unsigned int len);

int xrisp_power_on(struct cam_rproc *xrisp_rproc);
void xrisp_power_off(struct cam_rproc *xrisp_rproc);
int xrisp_smmu_power_on(struct cam_rproc *xrisp_rproc);
void xrisp_smmu_power_off(struct cam_rproc *xrisp_rproc);
void xrisp_rproc_isp_start(struct cam_rproc *xrisp_rproc);
void xrisp_rproc_isp_stop(struct cam_rproc *xrisp_rproc);
int xring_isp_reg_iomap(void);
void xring_isp_reg_iounmap(void);
int xrisp_dvfs_set(uint8_t dvfs_level);
int xrisp_rproc_wfi_ack_irq_register(struct cam_rproc *xrisp_rproc);
void xrisp_rproc_wfi_ack_irq_mask(struct cam_rproc *xrisp_rproc);

int xrisp_rproc_handle_ramlog(struct rproc *rproc, void *ptr,
			      int offset, int avail);

void xrisp_rproc_add_ramlog_subdev(struct cam_rproc *xrisp_rproc);
void xrisp_rproc_remove_ramlog_subdev(struct cam_rproc *xrisp_rproc);
int xrisp_rproc_add_reg_subdev(struct cam_rproc *xrisp_rproc);
void xrisp_rproc_remove_reg_subdev(struct cam_rproc *xrisp_rproc);
void xrisp_rproc_add_mpu_subdev(struct cam_rproc *xrisp_rproc);
void xrisp_rproc_remove_mpu_subdev(struct cam_rproc *xrisp_rproc);
void xrisp_rproc_add_ipcm_subdev(struct cam_rproc *xrisp_rproc);
void xrisp_rproc_remove_ipcm_subdev(struct cam_rproc *xrisp_rproc);

__printf(2, 3)
struct rproc_mem_entry *
xrisp_rproc_find_carveout_by_name(struct rproc *rproc, const char *name, ...);

static inline struct xrisp_rproc_vdev *vdev_to_xrisp_rvdev(struct virtio_device *vdev)
{
	return container_of(vdev->dev.parent, struct xrisp_rproc_vdev, dev);
}

static inline struct cam_rproc *vdev_to_xrisp_rproc(struct virtio_device *vdev)
{
	struct xrisp_rproc_vdev *rvdev = vdev_to_xrisp_rvdev(vdev);

	return rvdev->xrisp_rproc;
}

int xrisp_rproc_handle_vdev(struct rproc *rproc, void *ptr,
			     int offset, int avail);

int xrisp_rproc_add_virtio_dev(struct xrisp_rproc_vdev *rvdev, int id);
int xrisp_rproc_remove_virtio_dev(struct device *dev, void *data);
void xrisp_rproc_free_vring(struct xrisp_rproc_vring *rvring);

irqreturn_t xrisp_rproc_vq_interrupt(struct cam_rproc *xrisp_rproc, int notifyid);
void xrisp_rproc_vdev_release(struct kref *ref);

int xrisp_rproc_topic_ops_register(void);
void xrisp_rproc_topic_ops_unregister(void);
void xrisp_rpc_heap_cleanup_all(void);
void xrisp_rpc_npu_power_cleanup(void);

void pr_rsc_table(struct cam_rproc *xrisp_rproc);

void xrisp_rproc_boot_stage_complete(uint32_t stage);
int xrisp_rproc_boot_stage_wait(uint32_t stage, uint32_t timeout_ms);


#endif
