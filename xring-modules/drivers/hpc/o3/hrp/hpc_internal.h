/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 */

#ifndef __HPC_INTERNEL__
#define __HPC_INTERNEL__

#include <linux/types.h>
#include <linux/virtio.h>
#include <linux/idr.h>
#include <linux/device.h>
#include <linux/dma-buf.h>
#include <linux/platform_device.h>
#include <linux/mailbox_client.h>
#include <linux/workqueue.h>
#include <linux/list.h>
#include <linux/irqreturn.h>
#include <linux/completion.h>
#include <linux/mutex.h>
#include <linux/virtio.h>
#include <linux/regulator/consumer.h>
#include <linux/miscdevice.h>
#include <linux/interrupt.h>
#include <linux/iommu.h>
#include <linux/version.h>
#include <linux/delay.h>
#include <linux/jiffies.h>
#include <linux/pm_wakeup.h>
#include <linux/hwspinlock.h>
#include <dt-bindings/xring/common/mntn/mdr_pub.h>
#include <dt-bindings/xring/platform-specific/npu/include/npu_config.h>
#include <dt-bindings/xring/platform-specific/npu/include/addr_define.h>
#ifdef CONFIG_XRING_HPC_SLC_ENABLE
#include <dt-bindings/xring/platform-specific/slc_common.h>
#endif

#define KERNEL_VERSION_HPC(a, b, c) (((a) << 24) + ((b) << 16) + (c))
#define LINUX_VERSION_CODE_HPC \
	KERNEL_VERSION_HPC(LINUX_VERSION_MAJOR, LINUX_VERSION_PATCHLEVEL, LINUX_VERSION_SUBLEVEL)

#define KERNEL_VERSION_EQ(a, b, c)  (KERNEL_VERSION_HPC(a, b, c) == LINUX_VERSION_CODE_HPC)

#define KERNEL_VERSION_GT(a, b, c)  (KERNEL_VERSION_HPC(a, b, c) < LINUX_VERSION_CODE_HPC)

#define KERNEL_VERSION_LT(a, b, c)  (KERNEL_VERSION_HPC(a, b, c) > LINUX_VERSION_CODE_HPC)

#define KERNEL_VERSION_GE(a, b, c)  (KERNEL_VERSION_HPC(a, b, c) <= LINUX_VERSION_CODE_HPC)

#define KERNEL_VERSION_LE(a, b, c)  (KERNEL_VERSION_HPC(a, b, c) >= LINUX_VERSION_CODE_HPC)

#ifndef KERNEL_VERSION_LESS_THAN_6_6_0
#define KERNEL_VERSION_LESS_THAN_6_6_0 \
	(LINUX_VERSION_MAJOR < 6 || \
	(LINUX_VERSION_MAJOR == 6 && LINUX_VERSION_PATCHLEVEL < 6))
#endif

#ifndef KERNEL_VERSION_GREATER_THAN_6_6_0
#define KERNEL_VERSION_GREATER_THAN_6_6_0 \
(LINUX_VERSION_MAJOR > 6 || \
	(LINUX_VERSION_MAJOR == 6 && LINUX_VERSION_PATCHLEVEL > 6) || \
	(LINUX_VERSION_MAJOR == 6 && LINUX_VERSION_PATCHLEVEL == 6 && LINUX_VERSION_SUBLEVEL > 0))
#endif

#if KERNEL_VERSION_GREATER_THAN_6_6_0
#include <linux/iosys-map.h>
#endif

#define hpcerr(fmt, ...) pr_err("HPC_DEV [E][%s:%d]" fmt, __func__, __LINE__, ##__VA_ARGS__)

typedef int (*hpc_notifier_cb)(void *arg, void *data);

enum hpc_boot_mem_type_e {
	HBM_IMG_TYPE = 0,
	HBM_RPC_TYPE,
	HBM_RS_TYPE,
	HBM_RPB_TYPE,
	HBM_HMDR_TYPE,
	HBM_TYPE_MAX,
};

enum hpc_event_type_e {
	HE_MCU_INIT_DONE,
	HE_RPMSG_RPC_INIT,
	HE_RPMSG_RPC_DEINIT,
	HE_LOG_FLUSH,
	HE_LOG_LEVEL_SET,
	HE_MDR_DUMP_KICK,
	HE_CANCEL_PID,
	HE_CANCEL_PID_ACK,
	HE_SR_SUSPEND,
	HE_SR_RESUME_DONE,
	HE_TYPE_MAX,
};

enum hpc_load_iomage_type_e {
	LOAD_IMAGE_FROM_TEE        = 0x0,
	LOAD_IMAGE_FROM_REE        = 0x1,
};

enum hpc_hmdr_status_e {
	HMDR_NV_DISENABLE          = 0x0,
	HMDR_NV_ENABLE             = 0x1,
};

enum hpc_aon_status_e {
	HAON_DISENABLE             = 0x0,
	HAON_ENABLE                = 0x1,
};

enum hpc_log_drop_e {
	HMDR_NORM_LOG_DROP          = 0x0,
	HMDR_EXCE_LOG_DROP          = 0x1,
};

enum hpc_npu_dump_level_e {
	NPU_DEBUGBUS_DUMP_SIMPLE    = 0x0,
	NPU_DEBUGBUS_DUMP_ALL       = 0x1,
};

enum mcu_log_level_e {
	MCU_LOG_LEVEL_ASSERT = 0x01,
	MCU_LOG_LEVEL_ERROR  = 0x03,
	MCU_LOG_LEVEL_WARN   = 0x07,
	MCU_LOG_LEVEL_INFO   = 0x0F,
	MCU_LOG_LEVEL_DEBUG  = 0x1F,
	MCU_LOG_LEVEL_PERF   = 0x3F,
	MCU_LOG_LEVEL_MAX    = 0x3F,
};

enum ipc_rx_type {
	MSG_SENSORHUB	= 1 << 0,
	MSG_ISP		= 1 << 1
};

#pragma pack(1)
struct hpc_log_flush_msg {
	u32 readp_offset;
	u32 wirtep_offset;
};

struct hpc_log_level_msg {
	u32 log_level;
};

struct hpc_log_info {
	enum hpc_hmdr_status_e hmdr_enable;
	uint32_t log_level;
	uint32_t writep;
	uint32_t readp;
	enum hpc_hmdr_status_e wdt_enable;
	enum hpc_log_drop_e log_drop;
	enum hpc_npu_dump_level_e dump_level;
};

struct hpc_ainr_dump_ref_msg {
	u32 frame_num;
	u32 buf_id;
};

struct hpc_cancel_pid_msg {
	uint32_t pid;
};

struct hpc_event_msg {
	u32 type;
	union {
		struct hpc_log_flush_msg hlfm;
		struct hpc_log_level_msg hllm;
		struct hpc_ainr_dump_ref_msg hadfm;
		struct hpc_cancel_pid_msg cancel;
	} msg;
};

struct notifier_send_msg {
	u32 len;
	struct hpc_event_msg event_msg;
};
#pragma pack()

struct hpc_mem_info {
	int fd;
	u32 size;
	int prot;
	u32 da;
	u64 pa;
	u64 iova;
	void *va;
};

struct hpc_dma_buf {
	int fd;
	size_t size;
	void *vaddr;
	struct dma_buf *dmabuf;
	struct dma_buf_attachment *attach;
	struct sg_table *sgt;
#if KERNEL_VERSION_LESS_THAN_6_6_0
	struct dma_buf_map map;
#else
	struct iosys_map map;
#endif
	struct list_head node;
	int part_id;
	int slc_enabled;
};

struct hpc_iova_region {
	u64 iova;
	u64 size;
};

enum mem_buf_type {
	HPC_MEM_BUF_DMA = 0,
	HPC_MEM_BUF_DMA_PROTECTED,
	HPC_MEM_BUF_SLC_POLICY1,
	HPC_MEM_BUF_SLC_POLICY2,
	HPC_MEM_BUF_SLC_POLICY3,
	HPC_MEM_BUF_SLC_AINR,
	HPC_MEM_BUF_SLC_AOC,
	HPC_MEM_BUF_TYPE_MAX,
};

#ifdef CONFIG_XRING_HPC_SLC_ENABLE
struct hpc_slc_partid_info {
	enum mem_buf_type buf_type;
	enum slc_partid part_id;
};

#define DEFINE_HPC_SLC_PARTID_INFO_TABLE(_name)         \
const struct hpc_slc_partid_info _name[] = {            \
	{ HPC_MEM_BUF_SLC_POLICY1, PARTID_NPU_3 },          \
	{ HPC_MEM_BUF_SLC_AINR,    PARTID_AINR },           \
	{ HPC_MEM_BUF_SLC_AOC,     PARTID_AOC_RETENTION },  \
}
#endif

struct hpc_rpmsg_mem_map_info {
	bool flag;
	int prot;
	int sid;
	int ssid;
	u64 da;
};

struct hpc_alloc_heap_info {
	u32 idr;
	u32 sid;
	u32 ssid;
	int drm_flag;
};

struct hpc_iova_reserve_info {
	int idr;
	u64 size;
	u64 iova;
};

struct hpc_rpmsg_mem_info {
	int heap_status;
	int fd;
	u64 size;
	int fixed_iova;
	uint64_t iova;
	enum mem_buf_type buf_type;
	int idr;
	int mem_debug;
	struct hpc_rpmsg_mem_map_info mcu;
	struct hpc_rpmsg_mem_map_info bell;
};

struct hpc_rpmsg_mem_node {
	struct hpc_dma_buf *buf;
	struct hpc_rpmsg_mem_info info;
	struct list_head node;
};

struct hpc_rpmsg_rsv_iova_node {
	struct hpc_iova_reserve_info info;
	struct list_head node;
};

struct hpc_mem_heap {
	struct platform_device *pdev;
	struct platform_device *bind_pdev;
	struct gen_pool *pool;
	struct iommu_domain *domain;
	struct iommu_domain *bind_domain;
	u32 ref;
	u32 map_ref;
	u32 rsv_iova_size;
	u32 sid;
	u32 ssid;
	u32 dynamic;
	bool drm_specific;
	pid_t pid;
	struct hpc_iova_region region;
	struct mutex mutex;
};

struct hpc_mem_heap_ctrl {
	struct mutex dyn_heap_lock;
	struct platform_device *pdev;
	struct miscdevice miscdev;
	struct idr idr_head;
};

struct hpc_mdr_device {
	struct hpc_device *hdev;
	struct mbox_client cl;
	struct mbox_chan *tx_ch;
	struct mbox_chan *rx_ch;
	struct miscdevice miscdev;
	struct device dev;
	struct mdr_module_ops mdr_npu_ops;
	struct mdr_register_module_result mdr_retinfo;
	struct fasync_struct *fasync_q;
	struct hpc_ainr_dump_ref_msg ainr_dump_ref_msg;
	wait_queue_head_t wait;
	struct hpc_log_info *p_hli;
	struct hpc_log_info g_hli;
};

struct hpc_aon_device {
	struct hpc_device *hdev;
	enum hpc_aon_status_e aon_enable;
	struct dma_buf *imgbuf_src;
	struct dma_buf *imgbuf_dst;
	struct dma_buf *imgbuf_run;
	uint32_t imgsrc_sfd;
	uint32_t imgdst_sfd;
	uint32_t cipherimg_size;
	uint32_t imgrun_sfd;
	uint32_t imgrun_size;
	void *imgshm_va;
	uint32_t imgshm_size;
	struct tee_shm *imgshm_tee;
	struct miscdevice miscdev;
	struct device dev;
};

struct hpc_mbox {
	struct mbox_client cl;
	struct mbox_chan *tx_ch;
	struct mbox_chan *rx_ch;
};

struct hpc_erase_task_info {
	struct hpc_mem_info mem_info[1];
	char bin_names[1][64];
};

struct hpc_device {
	struct hpc_mem_info hbm[HBM_TYPE_MAX];
	struct hpc_erase_task_info erase_task_info;
	struct platform_device *pdev;
	struct hpc_mdr_device *hmdev;
	struct hpc_aon_device *hadev;
	struct platform_device *hcdev_pdev;
	struct platform_device *hmp_pdev;
	struct platform_device *hmp_bell_pdev;
	struct platform_device *hmp_drm_builtin_pdev;
	struct device *hpcore_dev;
	struct regulator *regulator;
	struct hpc_mbox event_mbox;
	struct workqueue_struct *event_wq;
	struct workqueue_struct *ipc_external_wq;
	struct work_struct event_rx_work;
	struct work_struct ipc_boot_on_work;
	struct work_struct ipc_boot_off_work;
	u32 hbmsz;
	u32 hbm_info_size;
	int load_image_from_ree;
	atomic_t power;
	struct mutex lock;
	struct completion boot;
	void __iomem *lpis_actrl_va;
	wait_queue_head_t cancel_all_wait;
	bool cancel_all_flag;
	struct wakeup_source *wakelock;
	struct hwspinlock *hwspin_lock;
	void (*cancel_all_user_ctx)(void);
	bool is_powering_off;
};

int hdev_boot(struct hpc_device *hdev);
int hdev_shutdown(struct hpc_device *hdev);
bool hdev_booted(struct hpc_device *hdev);
int hdev_resume(struct hpc_device *hdev);
int hdev_suspend(struct hpc_device *hdev);

int hpc_smc_set_boot_info(struct hpc_mem_info *hbm, u32 hbmsz);
int hpc_smc_boot(void);
int hpc_smc_shutdown(void);
int hpc_smc_bell_top_pwon(void);
int hpc_smc_bell_top_pwdn(void);

int hpc_mem_heap_register(void);
void hpc_mem_heap_unregister(void);
int hpc_boot_mem_map(struct hpc_device *hdev, struct hpc_mem_info *mem, int prot);
int hpc_drm_builtin_mem_map(struct hpc_device *hdev, struct hpc_mem_info *mem, int prot);
size_t hpc_boot_mem_unmap(struct hpc_device *hdev, struct hpc_mem_info *mem);
size_t hpc_drm_builtin_mem_unmap(struct hpc_device *hdev, struct hpc_mem_info *mem);
int hpc_dma_buf_map(struct hpc_device *hdev, struct hpc_rpmsg_mem_node *mem);
int hpc_dma_buf_unmap(struct hpc_device *hdev, struct hpc_rpmsg_mem_node *mem);
int hpc_iova_reserve(struct hpc_device *hdev, struct hpc_iova_reserve_info *reserve_info);
int hpc_iova_release(struct hpc_device *hdev, struct hpc_iova_reserve_info *reserve_info);

void hpc_cdev_platform_drv_register(void);
void hpc_cdev_platform_drv_unregister(void);

void hmdr_status_clean(void);
bool is_npu_excp_true(void);
int hmdr_init(struct hpc_device *hdev);
int hmdr_exit(struct hpc_device *hdev);

int hree_ca_init(struct hpc_mem_info *mem, u32 size);
int hree_ca_exit(void);
int hree_ca_boot(int boot_flag);
int hree_ca_shutdown(void);
int hree_ca_load_aonfw(struct hpc_aon_device *hadev);

int haon_init(struct hpc_device *hdev);
int haon_exit(struct hpc_device *hdev);

int hpc_ipc_external_handler_init(struct hpc_device *hdev, unsigned int flag);
int hpc_ipc_external_handler_deinit(struct hpc_device *hdev, unsigned int flag);

int hpc_event_mbox_init(struct hpc_device *hdev);
void hpc_event_mbox_deinit(struct hpc_device *hdev);
void hpc_event_notify_init(struct hpc_device *hdev);
void hpc_event_notify_deinit(struct hpc_device *hdev);
int hpc_event_notifier_register(struct hpc_device *hdev, u32 event, void *arg, hpc_notifier_cb cb);
int hpc_event_notifier_unregister(struct hpc_device *hdev, u32 event);
int hpc_send_event(struct hpc_device *hdev, struct notifier_send_msg *msg);
int hpc_send_cancel_event(uint32_t pid);

struct hpc_device *hpc_get_device(void);
void hpc_set_device(struct hpc_device *hdev);
void hpc_clear_device(void);

static inline int hpc_pm_sr_suspend(struct hpc_device *hdev) { return 0; }
static inline int hpc_pm_sr_resume(struct hpc_device *hdev) { return 0; }
static inline int hpc_pm_sr_debug_mem(struct hpc_device *hdev) { return 0; }
static inline void hpc_pm_sr_lock(void) {}
static inline void hpc_pm_sr_unlock(void) {}

#endif
