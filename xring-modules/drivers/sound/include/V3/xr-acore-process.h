/* SPDX-License-Identifier: GPL-2.0 */
#ifndef XR_ACORE_PROCESS_
#define XR_ACORE_PROCESS_

#include <linux/list.h>

/* data node structure */
struct data_list_node {
	struct list_head data_list;
	struct buf_blk p_buf;
};

/******************************* function define begin ***********************************/
uint16_t audif_ap_fifo_empty_ms_get(void);
void audif_ap_fifo_empty_ms_set(uint16_t val);

void xr_acore_process_start(struct acore_stream *ac_strm);
void xr_acore_process_stop(struct acore_stream *ac_strm);

int xr_acore_playback_buf_put(struct acore_stream *ac_strm, struct buf_blk p_buf);
int xr_acore_playback_data_flush(struct acore_stream *ac_strm);
void xr_acore_playback_data_trigger(void *priv);
void xr_acore_playback_data_handle(void *priv);

int xr_acore_capture_buf_put(struct acore_stream *ac_strm, struct buf_blk p_buf);
int xr_acore_capture_data_flush(struct acore_stream *ac_strm);
void xr_acore_capture_data_trigger(void *priv);
void xr_acore_capture_data_handle(void *priv);

int xr_acore_create_data_proc(struct acore_stream *ac_strm);
int xr_acore_destroy_data_proc(struct acore_stream *ac_strm);

/******************************* function define end *************************************/

#endif //_XR_ACORE_PROCESS_
