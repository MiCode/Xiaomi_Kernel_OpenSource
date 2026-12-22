/* SPDX-License-Identifier: GPL-2.0 */
#ifndef XR_ACORE_H_
#define XR_ACORE_H_

#include <linux/init.h>
#include <linux/err.h>
#include <linux/list.h>
#include <linux/mutex.h>
#include <linux/atomic.h>
#include <linux/dma-mapping.h>
#include <linux/dma-buf.h>
#include <linux/types.h>
#include <linux/slab.h>

#include "xr-acore-define.h"
#include "xr-acore-api.h"
#include "adsp_ssr_driver.h"
#include "xr-audio-ipc.h"

#include "xr-audio-log.h"

#define XR_AUDIO_USB_OFFLOAD 1

//#define EVENT_WAKEUP_TIMEOUT
#define EVENT_WAKEUP_TIMEOUT 0xc8

#ifndef EOK
#define EOK	(0)
#endif

/****************************** macro define begin ************************/
#define WAIT_TIMEOUT		(200)
#define WAIT_TIMEOUT_SHORT	(10)
#define DRAIN_WAIT_TIMEOUT	(7500)   //30s

#define SAMPLERATE_8K		(8000)
#define SAMPLERATE_12K		(12000)
#define SAMPLERATE_16K		(16000)
#define SAMPLERATE_24K		(24000)
#define SAMPLERATE_32K		(32000)
#define SAMPLERATE_441K		(44100)
#define SAMPLERATE_48K		(48000)

#define PCM_FORMAT_8BIT		(8)
#define PCM_FORMAT_16BIT	(16)
#define PCM_FORMAT_24BIT	(24)
#define PCM_FORMAT_32BIT	(32)

#define CHANNEL_MONO		(1)
#define CHANNEL_STEREO		(2)

#define FRAMES_PER_BLOCK_DEFAULT	(1)

#define BE_DEV_NUM_MAX	(4)

/*UNLOAD & SSR wait_event return val*/
#define VT_RET_VAL			0xFFFFFFFF
/****************************** macro define end **************************/


/****************************** enum define begin *************************/
enum stream_ins {
	STRM_INS_1 = 0x0,
	STRM_INS_2,
	STRM_INS_3,
	STRM_INS_4,
	STRM_INS_5,
	STRM_INS_6,
	STRM_INS_7,
	STRM_INS_8,
	STRM_INS_9,
	STRM_INS_10,
	STRM_INS_11,
	STRM_INS_12,
	STRM_INS_13,
	STRM_INS_14,
	STRM_INS_15,
	STRM_INS_16,
	STRM_INS_17,
	STRM_INS_18,
	STRM_INS_19,
	STRM_INS_20,
	STRM_INS_21,
	STRM_INS_22,
	STRM_INS_23,
	STRM_INS_24,
	STRM_INS_MAX,
};

enum stream_dir {
	STRM_DIR_PLAYBACK = 0x0,
	STRM_DIR_CAPTURE,
	STRM_DIR_DUAL,
	STRM_DIR_MAX,
};

enum acore_stream_state {
	ACORE_STATE_IDLE = 0x0,
	ACORE_STATE_PREPARE,
	ACORE_STATE_PAUSE,
	ACORE_STATE_RUN,
	ACORE_STATE_MAX,
};

enum adsp_scene_mode {
	SCENE_MODE_DSP0,
	SCENE_MODE_DSP1,
	SCENE_MODE_DSP0_1_0,
};

/****************************** enum define end *************************/


/****************************** struct define begin ************************/

struct acore_stream {
	struct list_head strm_list;
	uint16_t sess_id;
	atomic_t init_flag;
	spinlock_t strm_lock;

	/* indicate scene type for adsp */
	enum adsp_scene_type adsp_sc_t;
	/* indicate instance id for adsp scene */
	uint8_t adsp_ins_id;
	/* indicate scene local info */
	enum adsp_scene_mode sc_mode;

	/* ultra data lock*/
	struct mutex cap_lock;
	struct mutex play_lock;

	/* callback function and private parameters */
	xr_acore_cb cb;
	void *priv;

	/* fe info */
	int fe_flag;
	struct stream_format fmt;
	/* TODO: VOICE record and music incall */

	/* be info */
	int be_flag;
	int port_num;
	int port_info[BE_DEV_NUM_MAX];
	/* last operation port id */
	int port_id;
	struct dai_format dai_fmt;
	/* in&out port for bidirectional scene */
	int in_be_flag;
	int out_be_flag;
	int in_port_id;
	int out_port_id;
	struct dai_format in_dai_fmt;
	struct dai_format out_dai_fmt;
	int usb_card_id;
	/* USB stream active flag, used to recover release in multi-port scenes */
	bool rx_usb_active;
	bool tx_usb_active;

	/* channel map info
	 *    fill chan_map_info0 only one ul port used.
	 *    fill chan_map_info0&chan_map_info1 when multi ul port used.
	 *    when used multi port, the smaller seriel port info set
	 *    chan_map_info0, the bigger seriel port info set chan_map_info1.
	 *        bit[0~3]: slot0 channel map info
	 *        bit[4~7]: slot1 channel map info
	 *        bit[8~11]: slot2 channel map info
	 *        bit[12~15]: slot3 channel map info
	 *        bit[16~19]: slot4 channel map info
	 *        bit[20~23]: slot5 channel map info
	 *        bit[24~27]: slot6 channel map info
	 *        bit[28~31]: slot7 channel map info
	 */
	uint32_t chan_map_info0;
	uint32_t chan_map_info1;
	struct channel_map_info *cmap_info;

	enum acore_stream_state state;
	enum stream_dir strm_dir;

	/* share buffer block info */
	atomic_t put_block_no;
	atomic_t rel_block_no;
	/* Remaining data */
	int cur_len;
	int total_len;

	/* data pipeline bypass dsp */
	bool bypass_dsp;
	/* loopback type */
	enum loopback_type lp_type;

	/* share memory info */
	struct share_mem smem;
	/* audif path info */
	//struct adsp_io_buffer adsIOBuffer;
	//struct audif_reg_devpath audifRegDevpath;

	/* operation flag */
	atomic_t write_flag;
	atomic_t start_flag;
	atomic_t stop_flag;
	atomic_t flush_flag;
	atomic_t resume_flag;
	atomic_t last_frame;

	wait_queue_head_t cmd_wait_que;
	atomic_t startup_wait;
	atomic_t start_wait;
	atomic_t stop_wait;
	atomic_t shutdown_wait;
	atomic_t timestamp_wait;
	atomic_t event_wait;
	atomic_t start_rec_wait;
	atomic_t stop_rec_wait;
	atomic_t active_wait;
	atomic_t deactive_wait;
	atomic_t vt_fca_flag_wait;

	/* ultra scene: data process resource */
	/* data list head */
	struct list_head strm_data_list;
	struct buf_blk cur_buf;

	/* compress playback scene */
	uint32_t cur_timestamp;
	uint32_t use_gapless;
	uint32_t initial_samples;
	uint32_t trailing_samples;

	/* voice call pcie bar */
	struct voice_pcie_bar bar_info;
	bool speech_status;

	/*kws scene*/
	uint32_t det_event;

	/*mmap offset*/
	uint32_t mmap_offset_paddr;
	void *mmap_offset_vaddr;

	int audif_clk_status;
	bool work_on;
};

struct acore_client {
	int init_flag;

	struct mutex ac_lock;

	/* define audio client register numbers */
	atomic_t ac_num;

	/* define adsp vote register numbers */
	atomic_t vote_num;
	/* define which audio scene is active */
	uint64_t vote_statue;
	struct list_head vote_list;
	struct mutex vote_lock;

	/* audio stream list */
	struct list_head ac_strm_list;
	struct mutex list_lock;

	/* audio device route table */
	void *route_table;
	/* audio device route number */
	uint32_t items_num;

	struct dentry *dbg_fs_root;
	bool backdoor_boot;

	/* frame number one block on compress capture scene */
	int frames_per_blk;

	bool gapless_mode;

	int usb_conn;

	struct mutex usb_cfg_lock;

	/* core1 stream active number */
	atomic_t core1_act_flag;
	/* core0 stream active trigger */
	atomic_t core0_act_tri;

	/* audio ipc driver priv */
	struct audio_ipc_drv_priv *acore0_ipc;
	struct audio_ipc_drv_priv *acore1_ipc;

	struct adsp_ssr_action *ssr_act;
	atomic_t ssr_flag;

	/* NNE */
	wait_queue_head_t nne_wait_que;
	atomic_t nne_load_wait;
	atomic_t nne_unload_wait;
};

/****************************** struct define end **************************/

/****************************** function define begin **********************/
void xr_acore_msg_handle(void *msg, int len, void *priv);

int xr_acore_get_scene_id(uint16_t session_id);
int xr_acore_get_ins_id(uint16_t session_id);
int xr_acore_get_stream_dir(uint16_t session_id);
struct acore_stream *xr_acore_stream_get(uint16_t session_id);
struct acore_stream *xr_acore_stream_get_by_scene(uint8_t scene_id, uint8_t ins_id);
struct acore_stream *xr_acore_stream_get_by_daiid(uint8_t dai_id);
struct acore_stream *xr_acore_stream_alloc(uint16_t session_id);
int xr_acore_stream_prepare(struct acore_stream *ac_strm);
void xr_acore_stream_idle(struct acore_stream *ac_strm);
int xr_acore_stream_free(struct acore_stream *ac_strm);

int xr_acore_stream_restartup(struct acore_stream *ac_strm);
int xr_acore_stream_startup(struct acore_stream *ac_strm);
int xr_acore_stream_shutdown(struct acore_stream *ac_strm);
int xr_acore_stream_trigger_start(struct acore_stream *ac_strm);
int xr_acore_stream_trigger_stop(struct acore_stream *ac_strm);
int xr_acore_stream_trigger_pause(struct acore_stream *ac_strm);
int xr_acore_stream_trigger_resume(struct acore_stream *ac_strm);
int xr_acore_stream_trigger_flush(struct acore_stream *ac_strm);
int xr_acore_stream_trigger_drain(struct acore_stream *ac_strm);
int xr_acore_stream_trigger_next_track(struct acore_stream *ac_strm);
int xr_acore_stream_data_send(struct acore_stream *ac_strm, struct buf_blk p_buf);
int xr_acore_stream_data_recv(struct acore_stream *ac_strm, struct buf_blk p_buf);
int xr_acore_get_timestamp_info(struct acore_stream *ac_strm,
	uint32_t *timestamp);
int xr_acore_set_frames_info(struct acore_stream *ac_strm);
int xr_acore_get_frames_info(void);
int xr_acore_kws_ec_ref(struct acore_stream *ac_strm, struct ec_ctrl *kws_ec_ref);
int xr_acore_nne_open(struct acore_stream *ac_strm);
int xr_acore_nne_load(struct acore_stream *ac_strm, struct adsp_nne_module_info *data);
int xr_acore_nne_unload(struct acore_stream *ac_strm, struct adsp_nne_module_info *data);
int xr_acore_nne_close(struct acore_stream *ac_strm);
int xr_acore_set_acd_flag(struct acore_stream *ac_strm);
int xr_acore_speech_bandwidth(struct acore_stream *ac_strm, enum speech_band band);
int xr_acore_set_volume(struct acore_stream *ac_strm, int volume);
int xr_acore_set_mute_flag(struct acore_stream *ac_strm, uint8_t mute);
int xr_acore_set_mic_mute(uint8_t mute);
int xr_acore_set_peri_reset(void);
int xr_acore_message_send(struct xring_aud_msg *msg);
int xr_aocre_common_message_send(struct xring_aud_msg *msg);

int xr_acore_set_pcie_bar_addr(struct acore_stream *ac_strm, enum voice_type voice_type);
int xr_acore_mmap_offset_get(enum adsp_scene_type adsp_sc_t, void *vaddr);
int xr_acore_mmap_offset_init(enum adsp_scene_type adsp_sc_t, void *vaddr);
int xr_acore_set_dsp_temp(int temp);
int xr_acore_set_lc3_cfg(struct bt_codec_config *lc3_codec);

void *xr_acore_get_acore_client(void);
struct wakeup_source *xr_acore_get_wakeup_source(void);
bool xr_acore_check_kwsrelated_scene(enum adsp_scene_type adsp_sc_t);
int xr_acore_kwsrelated_vote(enum adsp_scene_type adsp_sc_t, uint16_t sess_id, bool enable);
int xr_acore_init(void);
void xr_acore_exit(void);

/****************************** function define end ************************/


#endif //_XR_ACORE_H_

