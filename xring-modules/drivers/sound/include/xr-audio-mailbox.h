/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef XR_AUDIO_MAILBOX_H_
#define XR_AUDIO_MAILBOX_H_

/* define audio mailbox channel index. */
enum aud_mbx_ch_idx {
	MBX_CH_AP_DSP = 0,
	MBX_CH_DSP_AP,
	MBX_CH_MAX,
};

/* define parameter operation command ID */
enum aud_mbx_param_cmd {
	MBX_PARAM_OV_INFO = 0,
	MBX_PARAM_PUT_INFO,
	MBX_PARAM_GET_INFO,
	MBX_PARAM_BLK_SIZE_INFO,
	MBX_PARAM_MAX,
};

#define AP_DSP_MBX_BLK_NUM		(28)
#define DSP_AP_MBX_BLK_NUM		(28)
#define MBX_BLK_SIZE			(256)
#define MBX_PERI_SIZE			(0x4000)

/* define head info of mailbox channel */
struct aud_mbx_head {
	/* message queue base physical address */
	uint32_t msg_base;
	/* mailbox block number */
	uint16_t mbx_blk_num;
	/* size one block. unit byte */
	uint16_t mbx_blk_size;
	/* total message count put to mailbox */
	uint32_t put_msg_cnt;
	/* indicate next index to be put */
	uint32_t put_msg_idx;
	/* total message count get from mailbox */
	uint32_t get_msg_cnt;
	/* indicate next index to be get */
	uint32_t get_msg_idx;
	uint32_t ov_flag;
	uint32_t reserver;
} __packed;

struct aud_mbx_ch_info {
	/* virtual address of share memory */
	void *smem_vir_base;
	uint32_t smem_phy_h;
	uint32_t smem_phy_l;
	uint32_t mbx_blk_num;
	uint32_t mbx_blk_size;

	struct mutex lock;
};

/* define audio mailbox id index. */
enum aud_mbx_id_idx {
	AUD_MBX_ID_1 = 0,
	AUD_MBX_ID_2,
	AUD_MBX_ID_3,
	AUD_MBX_ID_MAX,
};

struct aud_mbx_drv {
	enum aud_mbx_id_idx mbx_id;
	void *virt_base;
	uint32_t phy_base;
	uint32_t base_offset;
	struct aud_mbx_ch_info mbx_info[MBX_CH_MAX];
};

struct aud_mbx_drv_ops {
	int (*msg_put)(void *priv, void *msg, uint32_t len);
	int (*msg_get)(void *priv, void *msg);
	void (*msg_dump)(void *priv);
	int (*msg_param_get)(void *priv, int cmd, void *val, enum aud_mbx_ch_idx ch);
	void (*reset)(void *priv);
};

struct aud_mbx_drv_priv {
	struct aud_mbx_drv_ops *ops;
	struct aud_mbx_drv mbx_drv;
};

struct aud_mbx_base_priv {
	void *smem_base_ptr;
	uint32_t mbx_ch_base;
};

struct audio_mbx_dev {
	struct device *dev;

	uint32_t id;
	uint32_t mbx_base_offset;
};

struct aud_mbx_drv_priv *aud_mbx_drv_get(enum aud_mbx_id_idx mbx_id);

#endif
