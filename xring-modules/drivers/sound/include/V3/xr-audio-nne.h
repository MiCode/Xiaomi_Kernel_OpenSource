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

#ifndef XR_AUDIO_NNE_
#define XR_AUDIO_NNE_

struct nne_mmap_info {
	struct device *nne_device;
	dma_addr_t paddr;
	char *vaddr;
	unsigned long size;
};

struct dyn_lib_info {
	uint16_t dyalg_id;
	uint64_t addr;
	uint32_t len;
} __packed;

enum nne_module_state {
	NNE_UNLOAD,
	NNE_LOAD,
};

int xr_audio_nne_stream_load(struct acore_stream *ac_strm);
int xr_audio_nne_stream_unload(struct acore_stream *ac_strm);
int xr_audio_nne_route_switch(uint16_t session_id, int port_id, bool en);
struct device *xr_audio_get_hugemem_dev(void);
#endif //_XR_AUDIO_NNE_
