/* SPDX-License-Identifier: GPL-2.0 */
#ifndef XR_AUDIF_DRV_H_
#define XR_AUDIF_DRV_H_

#include <linux/list.h>

/* todo: include h file by CHIP MACRO */
#if defined(CONFIG_XRING_SND_SOC_V3_0)
#include "V3/xr-audif-hw.h"
#endif

#include "xr-acore.h"
#include "xr-acore-api.h"

struct audif_iis_info {
	uint16_t iis_set0;
	uint16_t iis_set1;
	enum audif_iis_t iis;
};

/* data node structure */
struct data_list_node {
	struct list_head data_list;
	struct buf_blk p_buf;
};

void __iomem *xr_audif_reg_get(void);

void xr_audif_data_type_fill(struct stream_format *fmt, struct data_type *type);
uint16_t xr_audif_ap_fifo_empty_ms_get(void);
void xr_audif_ap_fifo_empty_ms_set(uint16_t val);
uint16_t xr_audif_use_dma_mode_get(void);
void xr_audif_use_dma_mode_set(uint16_t val);

void xr_audif_dma_ap_lock(void);
void xr_audif_dma_ap_unlock(void);
void xr_audif_dma_ar_lock(void);
void xr_audif_dma_ar_unlock(void);

int xr_audif_ap_dma_alloc(struct acore_stream *ac_strm);
void xr_audif_ap_dma_free(void);
int xr_audif_ar_dma_alloc(struct acore_stream *ac_strm);
void xr_audif_ar_dma_free(void);
int xr_audif_da3_dma_alloc(struct acore_stream *ac_strm);
void xr_audif_da3_dma_free(void);
int xr_audif_dma_init(struct platform_device *pdev);

void xr_audif_start(struct acore_stream *ac_strm);
void xr_audif_stop(struct acore_stream *ac_strm);

int xr_audif_ap_buf_put(struct acore_stream *ac_strm, struct buf_blk p_buf);
int xr_audif_ap_data_flush(struct acore_stream *ac_strm);
void xr_audif_ap_cpu_trigger(void *priv);
void xr_audif_ap_dma_handle(void *priv);
int xr_audif_ap_cpu_write_data(void *vir_addr, u64 phy_addr, size_t fifo_size);
int xr_audif_ap_dma_data_set(void *vir_addr, u64 phy_addr, size_t size);
void xr_audif_ap_register(audif_data_cb cb, void *priv);
int xr_audif_ap_unregister(void);

int xr_audif_ar_buf_put(struct acore_stream *ac_strm, struct buf_blk p_buf);
int xr_audif_ar_data_flush(struct acore_stream *ac_strm);
void xr_audif_ar_cpu_trigger(void *priv);
int xr_audif_ar_dma_data_set(void *vir_addr, u64 phy_addr, size_t size);
void xr_audif_ar_dma_handle(void *priv);
int xr_audif_ar_cpu_read_data(void *vir_addr, u64 phy_addr, size_t size);
void xr_audif_ar_register(audif_data_cb cb, void *priv);
int xr_audif_ar_unregister(void);

int xr_audif_da3_buf_put(struct acore_stream *ac_strm, struct buf_blk p_buf);
int xr_audif_da3_data_flush(struct acore_stream *ac_strm);
void xr_audif_da3_cpu_trigger(void *priv);
void xr_audif_da3_dma_handle(void *priv);
int xr_audif_da3_cpu_write_data(void *vir_addr, u64 phy_addr, size_t fifo_size);
int xr_audif_da3_dma_data_set(void *vir_addr, u64 phy_addr, size_t size);
int xr_audif_da3_register(audif_data_cb cb, void *priv);
int xr_audif_da3_unregister(void);

void xr_audif_ap_fifo_workqueue(struct work_struct *work);
void xr_audif_ar_fifo_workqueue(struct work_struct *work);
void xr_audif_da3_fifo_workqueue(struct work_struct *work);
irqreturn_t xr_audif_ap_handler(int irqno, void *dev);
irqreturn_t xr_audif_ar_handler(int irqno, void *dev);
irqreturn_t xr_audif_da3_handler(int irqno, void *dev);
int xr_audif_clk_status_read(void);

int xr_audif_open(struct acore_stream *ac_strm);
int xr_audif_close(struct acore_stream *ac_strm);

int __init xr_audif_init(void);
void xr_audif_exit(void);

#endif //_XR_AUDIF_DRV_H_
