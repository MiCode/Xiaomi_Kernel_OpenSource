/* SPDX-License-Identifier: GPL-2.0 */
#ifndef XR_ACORE_DEFINE_
#define XR_ACORE_DEFINE_

#include <linux/init.h>
#include <linux/err.h>
#include <linux/types.h>
#include <linux/slab.h>

/****************************** macro define begin **************************/
#define RSP_MSG_OK					(0)

#define CONFIG_MSG_DATA_LEN			(256)

#define PCM_FMTBIT_8	(8)
#define PCM_FMTBIT_16	(16)
#define PCM_FMTBIT_24	(24)
#define PCM_FMTBIT_32	(32)

#define PCM_FMTCHS_2	(2)
#define PCM_FMTCHS_4	(4)
#define PCM_FMTCHS_6	(6)
#define PCM_FMTCHS_8	(8)
#define PCM_FMTCHS_16	(16)
#define PCM_FMTCHS_32	(32)
#define PCM_FMTCHS_64	(64)

#define MAX_ELEMS_NUM	5

/* channel map */
#define CHAN_MAP_INFO_0_NUM		(8)
#define CHAN_MAP_INFO_0_1_NUM	(16)
#define SLOT_BIT_WIDTH			(4)
#define SLOT_VAL(val, n)		((val & 0xf) << SLOT_BIT_WIDTH * n)

#define DEV_PORT_MAX	(2)
#define REF_DEV_MAX		(2)
#define MAX_TASK_NAME_LEN       (24)
#define ASSERT_INFO_RES_SIZE    (100)

#define DEV_PORT_MAX	(2)
#define REF_DEV_MAX		(2)

/* cmask for PDM0_1 prot */
#define PDM0_CMASK_MASK		(0x3)
#define PDM1_CMASK_MASK		(0x3)
#define PDM1_CMASK_SHIFT	(2)

/****************************** macro define end **************************/

/****************************** enum define begin *************************/

enum adsp_scene_ctrl_type {
	ADSP_AUD_SCENE_STARTUP = 0x0,
	ADSP_AUD_SCENE_SHUTDOWN,
	ADSP_AUD_SCENE_TRIGGER,
	ADSP_AUD_CTRL,
	ADSP_VOICE_CTRL,
	ADSP_PARAM_CTRL,
	ADSP_HW_MODULE_CTRL,
	ADSP_DEBUG_CTRL,
	ADSP_SYS_CTRL,
	ADSP_GET_VALUE,
	ADSP_GET_RTC_TIME,
	ADSP_SEND_RTC_TIME,
	ADSP_KWS_CTRL,
	ADSP_NNE_CTRL,
	ADSP_ACD_CTRL,
	MAX_CTRL_NUM,
};

enum adsp_scene_type {
	ADSP_SCENE_NONE = 0x0,
	ADSP_SCENE_NORMAL_RECORD,
	ADSP_SCENE_OFFLOAD_RECORD,
	ADSP_SCENE_FAST_RECORD,
	ADSP_SCENE_ULTRA_FAST_RECORD,
	ADSP_SCENE_KWS_RECORD,
	ADSP_SCENE_KMUSIC_RECORD,
	ADSP_SCENE_ULTRA_FAST_PLAY,
	ADSP_SCENE_FAST_PLAY,
	ADSP_SCENE_NORMAL_PLAY,
	ADSP_SCENE_OFFLOAD_PLAY,
	ADSP_SCENE_MUSIC_INCALL_PLAY,
	ADSP_SCENE_VOICE_CALL_DL,
	ADSP_SCENE_VOICE_CALL_UL,
	ADSP_SCENE_VOIP_DL,
	ADSP_SCENE_VOIP_UL,
	ADSP_SCENE_HFP,
	ADSP_SCENE_LOOPBACK,
	ADSP_SCENE_HAPTIC,
	ADSP_SCENE_SPATIAL_PLAY,
	ADSP_SCENE_MMAP_PLAY,
	ADSP_SCENE_MMAP_RECORD,
	ADSP_SCENE_KARAOKE_DL,
	ADSP_SCENE_KARAOKE_UL,
	ADSP_SCENE_VOICE_CALL_RECORD,
	ADSP_SCENE_DIRECT_PLAY,
	ADSP_SCENE_HF_DL,
	ADSP_SCENE_HF_UL,
	ADSP_SCENE_CABIN_QUICK_PLAY,
	ADSP_SCENE_ULTRA_HAPTIC,
	ADSP_SCENE_EPU_PLAY,
	ADSP_SCENE_CORE1_PLAY, //AP->CORE1->CORE0
	ADSP_SCENE_MULTIMIC_RECORD,//MIC NUM > 3
	ADSP_SCENE_PROXY_DL,
	ADSP_SCENE_PROXY_UL,
	ADSP_SCENE_ASR_RECORD,
	ADSP_SCENE_ACD_RECORD,
	ADSP_SCENE_CORE0_PLAY,
	MAX_SCENE_NUM,
};

enum adsp_ctrl_type {
	/* audio ctrl */
	ADSP_AUD_CTRL_VOL = 0x0,
	ADSP_AUD_CTRL_MIXER,
	ADSP_AUD_CTRL_EFFECT,
	ADSP_AUD_CTRL_START,
	ADSP_AUD_CTRL_WRITE,
	ADSP_AUD_CTRL_READ,
	ADSP_AUD_CTRL_PAUSE,
	ADSP_AUD_CTRL_FLUSH,
	ADSP_AUD_CTRL_RESUME,
	ADSP_AUD_CTRL_STOP,
	ADSP_AUD_CTRL_GET_TIMESTAMP,
	ADSP_AUD_CTRL_LAST_FRAME,
	ADSP_AUD_CTRL_SET_GAPLESS,
	ADSP_AUD_CTRL_SET_FRAME_PER_BLK,
	ADSP_AUD_CTRL_SET_NEXT_TRACK,
	ADSP_AUD_CTRL_SEND_TIMESTAMP,
	ADSP_AUD_CTRL_ACTIVE,
	ADSP_AUD_CTRL_DEACTIVE,
	/* voice ctrl */
	ADSP_VOICE_CTRL_START = 0x20,
	ADSP_VOICE_CTRL_STOP,
	ADSP_VOICE_CTRL_PCIE_BAR,
	ADSP_VOICE_CTRL_SPEECH_ON,
	ADSP_VOICE_CTRL_SPEECH_OFF,
	ADSP_VOICE_CTRL_VOL,
	ADSP_VOICE_CTRL_RECORD,
	ADSP_VOICE_CTRL_MIXER,
	ADSP_VOICE_CTRL_REPLACE,
	ADSP_VOICE_CTRL_UL_MUTE,
	ADSP_VOICE_CTRL_DL_MUTE,
	ADSP_VOICE_CTRL_TONE_GENERATE,
	ADSP_VOICE_CTRL_DTMF_GENERATE,
	ADSP_VOICE_CTRL_SET_SAMPLERATE,
	ADSP_VOICE_CTRL_SET_BANDWIDTH,
	/* ADSP_VOICE_CTRL_WRITE, */
	/* ADSP_VOICE_CTRL_READ, */
	/* KWS CTRL */
	ADSP_KWS_CTRL_LOAD_MODEL = 0x40,
	ADSP_KWS_CTRL_UNLOAD_MODEL,
	ADSP_KWS_CTRL_START_RECOGNITION,
	ADSP_KWS_CTRL_STOP_RECOGNITION,
	ADSP_KWS_CTRL_EVT_REPORT,
	ADSP_KWS_CTRL_READ,
	ADSP_KWS_CTRL_VT_FCA_FLAG,
	ADSP_KWS_CTRL_FCA_EVENT,
	ADSP_KWS_CTRL_CUSTOM_INVOKE,

	/* parameter ctrl */
	ADSP_PARAM_CTRL_VOICE_ALGO = 0x60,
	ADSP_PARAM_CTRL_AUDIO_ALGO,
	ADSP_PARAM_CTRL_AUDIF_REGS,
	ADSP_PARAM_CTRL_FREE,
	ADSP_PARAM_CTRL_EC,
	ADSP_PARAM_CTRL_DYN_PARAMTER,
	ADSP_PARAM_CTRL_GET_ALGO,
	ADSP_PARAM_CTRL_MIC_MUTE,
	ADSP_PARAM_CTRL_MIC_UNMUTE,
	ADSP_PARAM_CTRL_PERI_RESET,

	/* HW module ctrl */
	ADSP_SET_AUDIOIF_MODULE = 0x80,
	ADSP_GET_AUDIOIF_MODULE,
	ADSP_SET_DEV_PATH,
	ADSP_SET_DEV_PATH_COMPLETE,
	ADSP_SET_USB_CONNECT,
	ADSP_SET_USB_DISCONNECT,
	/* debug ctrl */
	ADSP_DEBUG_CTRL_DSP_LOG = 0xA0,
	ADSP_DEBUG_CTRL_PCM_DUMP_OPEN,
	ADSP_DEBUG_CTRL_PCM_DUMP_CLOSE,
	ADSP_DEBUG_CTRL_ASK_DSP_WDT,
	ADSP_DEBUG_CTRL_ASK_DSP_ASSERT,
	ADSP_DEBUG_CTRL_DSP_PANIC,
	ADSP_DEBUG_CTRL_DSP_LOG_TELL_AP,
	ADSP_DEBUG_CTRL_PCM_DUMP_TELL_AP,
	ADSP_DEBUG_CTRL_REG_VALUE,
	ADSP_DEBUG_CTRL_REG_VALUE_TELL_AP,
	ADSP_DEBUG_CTRL_UNCACHE_LOG_ENABLE,
	ADSP_DEBUG_CTRL_UNCACHE_MEM_TELL_AP,
	ADSP_DEBUG_CTRL_ASK_DSP_NNE,
	ADSP_DEBUG_CTRL_DSP_LOG_CORE1_TELL_AP,
	ADSP_DEBUG_CTRL_PCM_DUMP_CORE1_TELL_AP,

	/* system ctrl */
	ADSP_SYS_CTRL_SMARTAMP = 0xC0,
	ADSP_SYS_CTRL_BT_CODEC,
	ADSP_SYS_CTRL_GET_VER,
	ADSP_SYS_CTRL_RCV_VER,
	ADSP_SYS_CTRL_SET_DVFS,
	ADSP_SYS_CTRL_AP_WAKEUP,
	ADSP_SYS_CTRL_TEMP,
	ADSP_SYS_CTRL_RESET_CORE1,
	ADSP_SYS_CTRL_POWERON_CORE1,
	ADSP_SYS_CTRL_DYLIB_LOAD,
	ADSP_SYS_CTRL_DYLIB_UNLOAD,

	/* nne ctrl */
	ADSP_NNE_CTRL_OPEN = 0xD0,
	ADSP_NNE_CTRL_LOAD,
	ADSP_NNE_CTRL_UNLOAD,
	ADSP_NNE_CTRL_CLOSE,
	ADSP_NNE_CTRL_RESET,
};

enum codec_type {
	CODEC_NONE = 0x0,
	CODEC_SBC,
	CODEC_LC3,
	CODEC_MSBC,
	CODEC_CVSD,
	CODEC_MP3,
	CODEC_AAC,
	CODEC_AMR,
	CODEC_LDAC,
	CODEC_LHDCV3,
	CODEC_LHDCV5,
};

enum loopback_type {
	LP_TYPE_PCM_ALGO = 0x0,
	LP_TYPE_PCM,
	LP_TYPE_COMPRESS,
	LP_TYPE_BT,
	LP_TYPE_MODEM,
	LP_TYPE_VOICE_CALL,
	LP_TYPE_HW_LOOP,
	LP_TYPE_MAX,
};

enum voice_type {
	VOICE_TYPE_NORMAL = 0x0,
	VOICE_TYPE_LOOPBACK,
	VOICE_TYPE_MAX,
};

enum port_dai_codec_type {
	PORT_DAI_CODEC_TYPE_NORMAL = 0x0,
	PORT_DAI_CODEC_TYPE_DUALADC,
	PORT_DAI_CODEC_TYPE_OZO,
	PORT_DAI_CODEC_TYPE_HEADSET,
	PORT_DAI_CODEC_TYPE_VA,
	PORT_DAI_CODEC_TYPE_MAX,
};

/*enum for ec reference */
enum echo_type_t {
	FROM_EC_NONE = 0x0,
	FROM_IIS_RX,
	FROM_AUDIF_ADC,
	FROM_DSP,
	FROM_DSP_IIS_TX,
	FROM_DSP_AUDIF_DAC,
};

enum mixer_ctrl_type {
	MIXER_CTRL_NONE = 0x0,
	CAPTURE_SWITCH,
	CAPTURE_VOLUME,
	PLAYBACK_SWITCH,
	PLAYBACK_VOLUME,
	MIXER_CTRL_MAX,
};

enum speech_band {
	SPEECH_NB,
	SPEECH_WB,
	SPEECH_SWB,
	NUM_SPEECH_BAND,
};

enum chn_iis_slot_num_t {
	CHN_SLOT_0 = 0,
	CHN_SLOT_1,
	CHN_SLOT_2,
	CHN_SLOT_3,
	CHN_SLOT_4,
	CHN_SLOT_5,
	CHN_SLOT_6,
	CHN_SLOT_7,
	CHN_SLOT_8,
	CHN_SLOT_9,
	CHN_SLOT_10,
	CHN_SLOT_11,
	CHN_SLOT_12,
	CHN_SLOT_13,
	CHN_SLOT_14,
	CHN_SLOT_15,
	CHN_SLOT_MAX = 64,
	CHN_SLOT_INVALID,
};

/* audio_dev_port_id_t:
 *		port	phone		pad
 *		IIS0	BT			BT
 *		IIS1	HAPTIC		HAPTIC
 *		IIS2	CODEC		CODEC
 *		IIS3	MODEM		--
 *		IIS4	MODEM1		--
 *		IIS5	--			--
 *		IIS6	PA*2		HDMI-IN
 *		IIS7	--			PA*8
 *		IIS8	--			--
 *		IIS9	DP			DP
 *		IIS10	BT/CODEC	BT/CODEC(IIS0/2)
 *		IIS11	HAPTIC/M	HAPTIC/-(IIS1/3)
 *		IIS12	M1			--(IIS4/5)
 *		IIS13	PA*2		HDMI-IN(IIS6)
 *		IIS14	--			PA(IIS7/8)
 */
enum audio_dev_port_id_t {
	PORT_ID_ADSP_IIS0 = 0,
	PORT_ID_ADSP_IIS1,
	PORT_ID_ADSP_IIS2,
	PORT_ID_ADSP_IIS3,
	PORT_ID_ADSP_IIS4,
	PORT_ID_ADSP_IIS5,
	PORT_ID_LMS_IIS6,
	PORT_ID_LMS_IIS7,
	PORT_ID_LMS_IIS8,
	PORT_ID_ADSP_IIS9,       //DPTX
	PORT_ID_AUDIFIIS10 = 10,
	PORT_ID_AUDIFIIS11 = 11,
	PORT_ID_AUDIFIIS12 = 12,
	PORT_ID_AUDIFIIS13 = 13,
	PORT_ID_AUDIFIIS14 = 14,
	PORT_ID_AUDIF_PDM0,      //2DMIC
	PORT_ID_AUDIF_PDM1,      //2DMIC
	PORT_ID_AUDIF_PDM2,      //2DMIC
	PORT_ID_VAD_PDM3,        //2DMIC
	PORT_ID_VAD_IIS15,       //CODEC
	PORT_ID_USB = 20,
	PORT_ID_PCIE,
	PORT_ID_AVB,
	PORT_ID_PROXY,
	PORT_ID_AUDIF_PDM_COMBINATION, //6DMIC
	PORT_ID_MAX,
	PORT_ID_INVALID = 0xFF,
};

enum dsp_iis_ms_mode {
	DSP_IIS_SLAVE_MODE = 0,
	DSP_IIS_MASTER_MODE = 1,
};

enum ex_proc_unit_type {
	TYPE_NONE = 0,    //default value is 0
	TYPE_BT = 1,      //for hfp call
	TYPE_MODEM_I2S,   //for 5G modem call using i2s interface
	TYPE_MODEM_PCIE,  //for 5G modem call using pcie interface
	TYPE_SATCOM,      //for satcom call
	TYPE_EDSP,        //for external ADI DSP
	TYPE_DSP1,        //for data form DSP1
	TYPE_HDMI,        //for HDMI IN device
	TYPE_EX_PROC_MAX, // max value
};

enum echo_ref_type {
	NO_EC = 0, //disable echo cancle
	FROM_DSP_PLAY_LAST_NODE = 1,
	FROM_DEV_LOOPBACK = 2,
	MAX_EC_REF_TYPE,
};

enum rec_type {
	REC_DEFAULT = 0,
	RAW_DATA = 1,
	AFTER_NR = 2,
	MAX_REC_TYPE,
};

enum snd_card_type {
	SND_TYPE_PHONE = 0,
	SND_TYPE_PAD,
	SND_TYPE_MAX,
};

enum snd_product_type {
	PRODUCT_TYPE_UDP = 0,
	PRODUCT_TYPE_Q18,
	PRODUCT_TYPE_Q81A,
	PRODUCT_TYPE_MAX,
};

enum dev_loop_type {
	TYPE_LOOP_DISABLE = 0, // non-PA device, default 0
	TYPE_PA_PCM_LOOP, // PA device, itself includes protection algo
	TYPE_PA_IV_LOOP, // PA device, IV loop to AudioDsp for PA protection algo
	TYPE_LOOP_MAX,
};
/****************************** enum define end *************************/

/****************************** struct define begin *************************/
struct usb_ctrl_param {
	uint8_t ctrl_type;
	uint32_t pipe;
	uint8_t request;
	uint8_t request_type;
	uint16_t value;
	uint16_t index;
	uint32_t buf;
	uint16_t size;
} __packed;

struct usb_mixer_info {
	uint8_t ctrl_num;
	struct usb_ctrl_param ctrl_msg[MAX_ELEMS_NUM];
};

struct xring_aud_msg_header {
	uint8_t scene_id;
	uint8_t ins_id;
	uint8_t cmd_id;
	uint8_t func_id;
	uint16_t len;
	/* indicate message result
	 *		0: success
	 *		other: fail
	 */
	uint8_t result;
	/* adsp_source_type */
	uint8_t msg_source;
} __packed;

struct xring_aud_msg {
	struct xring_aud_msg_header header;
	uint8_t data[CONFIG_MSG_DATA_LEN];
} __packed;

struct sbc_enc_info {
	uint16_t hci_handle;
	uint16_t l2cap_cid;
	uint16_t a2dp_mtu;
	uint32_t a2dp_bitrate;
	uint8_t channel_mode;
	uint8_t blocks;
	uint8_t subbands;
	uint8_t alloc_method;
	uint16_t min_bitpool;
	uint16_t max_bitpool;
} __packed;

struct aac_enc_info {
	uint16_t hci_handle;
	uint16_t l2cap_cid;
	uint16_t a2dp_mtu;
	uint32_t a2dp_bitrate;
	uint32_t profile;
	uint32_t vbr;
} __packed;

struct lc3_codec_info {
	uint16_t hci_handle;
	uint16_t hci_handle_r;
	uint32_t octets_per_frame;
	uint32_t frame_dus;
	uint8_t channel_mode;
	uint16_t bips;
} __packed;

struct ldac_enc_info {
	uint16_t hci_handle;
	uint16_t l2cap_cid;
	uint16_t a2dp_mtu;
	uint32_t a2dp_bitrate;
	uint8_t qualityIndex;
} __packed;

struct lhdc_enc_info {
	uint16_t hci_handle;
	uint16_t l2cap_cid;
	uint16_t a2dp_mtu;
	uint32_t a2dp_bitrate;
	uint8_t version;
	uint16_t quality_target_index;
	uint16_t quality_max_index;
	uint16_t quality_min_index;
	uint8_t frame_duration;
	uint8_t data_interval;
	uint8_t codec_specific1;
	uint8_t codec_specific2;
	uint8_t meta_data[8];
} __packed;

union bt_codec_info {
	struct sbc_enc_info sbc_config;
	struct aac_enc_info aac_config;
	struct lc3_codec_info lc3_config;
	struct ldac_enc_info ldac_config;
	struct lhdc_enc_info lhdc_config;
};

struct bt_codec_port_info {
	uint8_t codec_type;
	uint8_t channels;
	uint8_t bit_width;
	uint32_t sample_rate;
	uint8_t idle_run_flag;
} __packed;

struct bt_codec_config {
	struct bt_codec_port_info port_info;
	union bt_codec_info data;
};

struct ap_dsp_usb_info {
	uint8_t intf_num;
	uint8_t alt_num;
	uint8_t idle_intf_num;
	uint8_t idle_alt_num;
	uint8_t datainterval;
	uint32_t pipe;
	uint16_t clock_id;
	uint8_t protocol;
	uint8_t ctrl_intf;
	uint32_t sync_pipe;
	uint8_t sync_interval;
	uint8_t format;
	uint8_t bits;
	uint8_t attributes;
	/*
	 * 0: capture & playback
	 * 1: capture
	 * 2: playback
	 */
	uint8_t dev_type;
} __packed;

struct stream_info {
	uint8_t codec_type;
	uint32_t sample_rate;
	uint8_t channels;
	uint8_t format; //define as enum pcm_format
} __packed;

struct port_dai_info {
	uint8_t port_id;
	uint8_t codec_type;
	uint32_t sample_rate;
	uint8_t channels;
	uint8_t bit_width;
	uint8_t ms_mode;
	uint8_t tdm_frame_offset;
	/* cmask is param of phone/pad's dsp ul scene, dl scene set 0.
	 * cmask parameter describes whether the dmic corresponding to
	 * the slot is enabled.
	 */
	uint8_t cmask;
	/* loop_type parameter describes the configuration strategy for
	 * the PA protection algorithm.
	 */
	uint8_t reserve;
} __packed;

/* for pcm stream:
 *    play stream:
 *        r_off: current read block index(frame no), update by dsp.
 *        w_off: current write block index(frame no), update by ap.
 *    capture stream:
 *        r_off: current read block index(frame no), update by ap.
 *        w_off: current write block index(frame no), update by dsp.
 */
struct adsp_pcm_smem_head {
	uint32_t r_off;
	uint32_t w_off;
	uint8_t flag;
	uint32_t len;
} __packed;

struct adsp_share_mem {
	/* ring buffer head info physical address of share memory */
	uint32_t p_addr_head;
	/* physical address of share memory */
	uint32_t p_addr;
	/* size one block buffer, unit byte */
	uint32_t blk_buf_size;
	/* block buffer number */
	uint16_t blk_buf_num;
} __packed;

struct voice_pcie_bar_info {
	uint64_t BAR0_1_addr;
	uint64_t BAR2_3_addr;
	uint8_t  voice_type;
} __packed;

struct ex_proc_unit {
	uint8_t unit_type;
	union {
		struct port_dai_info i2s;
		struct voice_pcie_bar_info pcie;
	} u;
} __packed;

struct adsp_dev_port_info {
	/* 1: enable port
	 * 0: disable port
	 */
	uint8_t enable_flag;
	struct port_dai_info dai_info[DEV_PORT_MAX];
	struct ap_dsp_usb_info usb_info;
	struct bt_codec_config bt_config;
	uint8_t channel_map[CHN_SLOT_MAX];//use default. TODO:will be config by hal
} __packed;

struct adsp_dualcore_info {
	/*
	 * 0: bypass dsp1
	 * 1: ap->dsp0->dsp1->dsp0
	 */
	uint8_t enable_flag;
	uint32_t topo_id;
	uint32_t channel_mask; //bit mask
} __packed;

struct ec_ref_info {
	uint8_t ec_type; //enum echo_ref_type
	uint8_t port_id;
	uint32_t channel_mask;
} __packed;

struct adsp_scene_startup_info {
	struct stream_info strm_info;
	struct adsp_share_mem smem;
	struct adsp_dev_port_info port_info;
	struct ex_proc_unit epu_info;
	struct adsp_dualcore_info dualcore_info;
	struct ec_ref_info ec_info[REF_DEV_MAX];
} __packed;

struct adsp_scene_lp_startup_info {
	uint16_t lp_type;
	struct port_dai_info ul_dai_info;
	struct port_dai_info dl_dai_info;
} __packed;

struct adsp_multimic_record_startup_info {
	uint8_t record_type;
	struct stream_info strm_info;
	struct adsp_share_mem smem;
	struct adsp_dev_port_info port_info;
	struct ec_ref_info ec_info[REF_DEV_MAX];
} __packed;

struct adsp_scene_active_info {
	struct stream_info strm_info;
	struct adsp_share_mem smem;
	struct adsp_dev_port_info port_info;
	struct ex_proc_unit epu_info;
	struct adsp_dualcore_info dualcore_info;
	struct ec_ref_info ec_info[REF_DEV_MAX];
} __packed;

struct adsp_scene_deactive_info {
	struct stream_info strm_info;
	struct adsp_share_mem smem;
	struct adsp_dev_port_info port_info;
	struct ex_proc_unit epu_info;
	struct adsp_dualcore_info dualcore_info;
	struct ec_ref_info ec_info[REF_DEV_MAX];
} __packed;

struct adsp_data_buf_info {
	uint32_t phy_addr;
	uint32_t len;
	uint32_t frame_no;
} __packed;

struct rtc_time_s {
	uint8_t rtc_year;
	uint8_t rtc_month;
	uint8_t rtc_day;
	uint8_t rtc_hour;
	uint8_t rtc_min;
	uint8_t rtc_sec;
} __packed;

struct adsp_last_buf_info {
	uint32_t write_offset;
	uint32_t data_len;
} __packed;

struct gapless_info {
	/* gapless mode state */
	uint32_t gapless_mode;
	/* encoder padding */
	uint32_t initial_samples;
	/* encoder delay */
	uint32_t trailing_samples;
};

struct adsp_vote_info {
	struct list_head vote_info_list;
	uint16_t sess_id;
	uint16_t vote_flag;
	uint32_t pu_vote_cnt;
	uint32_t pd_vote_cnt;
};

struct dsp_assert_info_header {
	uint16_t core_id;
	uint32_t exccause;
	uint32_t excvaddr;
	uint32_t excpc;
	uint8_t tcb_name[MAX_TASK_NAME_LEN];
	uint32_t scene_flag;
	uint16_t stackoverflow;
	uint16_t deadlock;
	uint32_t heap;
	uint64_t int_enable;
	uint64_t int_stauts;
	uint16_t enter_int_flag;
	uint16_t which_int;
	uint16_t int_storm;
	uint16_t freq_index;
	uint16_t dsp_flow;
	uint32_t ipc_rec;
	uint32_t ipc_send;
	uint32_t ipc_ack;
};

struct dsp_assert_info {
	struct dsp_assert_info_header header;
	uint8_t reserved[ASSERT_INFO_RES_SIZE];
} __packed;

struct eth_adsp_msg {
	struct xring_aud_msg_header header;
	uint8_t link_status;
	uint8_t gcl_status;
	uint8_t vlan_tag;
	uint64_t stream_id;
	uint32_t max_transit_time;
	uint8_t format;
	uint32_t nsr;
	uint16_t channels_per_frame;
	uint8_t bit_depth;
	uint16_t data_length;
	uint8_t sparse_timestamp;
	uint16_t reserved1;
	uint32_t reserved2;
} __packed;

/****************************** struct define end ***************************/

#endif /* _XR_ACORE_DEFINE_ */


