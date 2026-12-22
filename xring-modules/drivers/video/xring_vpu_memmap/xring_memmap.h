/* SPDX-License-Identifier: GPL-2.0 */
/**
 * xring dec support smmu
 *
 */

#ifndef __MEMMAP__H__
#define __MEMMAP__H__

#include <linux/kernel.h>
#include <linux/dma-buf.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/platform_device.h>
#include "xring_vpu_log.h"

#ifdef CONFIG_SLC_ENABLE
#define ENC_PART_ID 7
#define DEC_PART_ID 8
#endif

struct vpu_dma_buf {
	int fd;
	unsigned long iova;
	int flag;
	unsigned int slc_enable;
};

extern int vsi_kloglvl;
#define memmap_klog(lvl, fmt, ...) {	\
	if (lvl <= XRING_LOGLVL_INFO) {	\
		vpu_klog_base("[VPU  %s][MEMMAP]", lvl, fmt, ##__VA_ARGS__);	\
	} else if (lvl <= vsi_kloglvl) {	\
		vpu_klog_base("[VPU  %s][MEMMAP]", lvl, fmt, ##__VA_ARGS__);	\
	}	\
}

#define MEMMAP_IOC_MAGIC 'V'
#define MEMMAP_IOVA _IOWR(MEMMAP_IOC_MAGIC, 1, struct vpu_dma_buf)
#define MEMUNMAP_IOVA  _IOWR(MEMMAP_IOC_MAGIC, 2, struct vpu_dma_buf)
#define MEMMAP_ABNORMAL  _IO(MEMMAP_IOC_MAGIC, 3)
#define MEMMAP_IOC_MAXNR 3

int xring_memmap_set_device(struct device *dev, int flag);
/*
 * get_dma_buf_by_iova - Get dma_buf pointer from iova address
 * @iova: iova address to lookup
 * @offset: output parameter for offset within the dma_buf
 * @dma_buf: output parameter for dma_buf pointer
 * @need_get: whether to call dma_buf_get() on the returned dma_buf
 *
 * NOTE: If @need_get is true, the caller MUST call dma_buf_put() later
 * to release the reference obtained by this function. This ensures proper
 * reference counting for the dma_buf object.
 *
 * Return: 0 on success, negative error code on failure
 */
int get_dma_buf_by_iova(unsigned long iova, unsigned long *offset, struct dma_buf **dma_buf, bool need_get);

#endif //__MEMMAP__H__
