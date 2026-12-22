// SPDX-License-Identifier: GPL-2.0-only
/*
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
#include <linux/fs.h>
#include <linux/module.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/types.h>
#include <linux/sizes.h>
#include <linux/version.h>

#include "xr-acore.h"
#include "xr-acore-api.h"
#include "xr-audio-log.h"
#include "xr-audio-memory.h"
#include "xr-audio-memlayout.h"
#include "xr-audio-nne.h"

#define NNE_IOCTL_MAGIC 'N'
#define XR_NNE_OPEN			_IOW(NNE_IOCTL_MAGIC, 0, void *)
#define XR_NNE_LOADMODEL		_IOW(NNE_IOCTL_MAGIC, 1, void *)
#define XR_NNE_UNLOADMODEL		_IOW(NNE_IOCTL_MAGIC, 2, void *)
#define XR_NNE_CLOSE			_IOW(NNE_IOCTL_MAGIC, 3, void *)
#define XR_DYN_LOAD_LIB		_IOW(NNE_IOCTL_MAGIC, 4, void *)
#define XR_DYN_UNLOAD_LIB		_IOW(NNE_IOCTL_MAGIC, 5, void *)
#define XR_NNE_RESET		    _IOW(NNE_IOCTL_MAGIC, 6, void *)

#define SET_BIT(val, bit)	((val) |= (1U << (bit)))
#define CLR_BIT(val, bit)	((val) &= ~(1U << (bit)))
#define HAS_BIT(mask, bit_num)	(((mask) & (1U << (bit_num))) != 0)
#define COUNT_BITS(val)		__builtin_popcount(val)

static struct mutex nne_array_lock;
static struct mutex nne_mmap_lock;
static uint32_t nne_open_cnt;
static struct nne_mmap_info nne_mmap;
static struct nne_module_context nne_module_info_array[5] = {
	[0] = {0},
	[1] = {0},
	[2] = {0},
	[3] = {0},
	[4] = {0},
};

static DEFINE_SPINLOCK(g_loaded_lock);
static unsigned int g_loaded_scenes;
#define VOIP_LOAD_FLAG 1
#define VOICE_LOAD_FLAG 2
#define HF_LOAD_FLAG 3

#define CHECK_RET(expr) \
do { \
	int _ret = (expr); \
	if (_ret != 0) { \
		AUD_LOG_ERR(AUD_COMM, "Error: line=%d\n", __LINE__); \
	} \
} while (0)

struct device *xr_audio_get_hugemem_dev(void)
{
	if (nne_mmap.nne_device)
		return nne_mmap.nne_device;

	return NULL;
}

static bool xr_audio_nne_negotiate(int scene_id, bool load)
{
	bool ret = true;

	if (scene_id != ADSP_SCENE_VOIP_UL && scene_id != ADSP_SCENE_VOICE_CALL_UL &&
		scene_id != ADSP_SCENE_HF_UL)
		return ret;

	spin_lock(&g_loaded_lock);

	if (load) {

		if (g_loaded_scenes)
			ret = false;

		switch (scene_id) {
		case ADSP_SCENE_VOIP_UL:
			g_loaded_scenes |= VOIP_LOAD_FLAG;
			break;
		case ADSP_SCENE_VOICE_CALL_UL:
			g_loaded_scenes |= VOICE_LOAD_FLAG;
			break;
		default:
			g_loaded_scenes |= HF_LOAD_FLAG;
			break;
		}
	} else {
		switch (scene_id) {
		case ADSP_SCENE_VOIP_UL:
			g_loaded_scenes &= ~VOIP_LOAD_FLAG;
			break;
		case ADSP_SCENE_VOICE_CALL_UL:
			g_loaded_scenes &= ~VOICE_LOAD_FLAG;
			break;
		default:
			g_loaded_scenes &= ~HF_LOAD_FLAG;
			break;
		}

		if (g_loaded_scenes)
			ret = false;
	}
	spin_unlock(&g_loaded_lock);
	return ret;
}

static bool xr_audio_nne_route_scene(int scene_id)
{
	return (scene_id == SCENE_PCM_CAPTURE);
}

static bool xr_audio_nne_route_port(int port_id)
{
	return (port_id == XR_PDM);
}

/************************************************************************
 * function: xr_audio_nne_stream_load
 * description: stream set nne param
 * parameter:
 *		ac_strm	: ac data
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_nne_stream_load(struct acore_stream *ac_strm)
{
	int ret = 0;
	int scene_id = SCENE_MAX;
	int port_id = XR_AUDIO_PORT_MAX;

	if (!ac_strm) {
		AUD_LOG_ERR(AUD_COMM, "Invalid acore data.");
		return -EFAULT;
	}

	if (ac_strm->port_num)
		port_id = ac_strm->port_info[0];

	scene_id = (ac_strm->sess_id & 0xFF00) >> 8;
	if (xr_audio_nne_route_scene(scene_id) && !xr_audio_nne_route_port(port_id)) {
		AUD_LOG_INFO(AUD_COMM, "skip session(0x%x) port(%d %d)", ac_strm->sess_id, ac_strm->port_num, port_id);
		return -EINVAL;
	}

	mutex_lock(&nne_array_lock);
	for (int i = 0; i < ARRAY_SIZE(nne_module_info_array); i++) {
		if (nne_module_info_array[i].module_info.module_num != 0) {
			AUD_LOG_DBG(AUD_COMM, "nne_module_info_array id=%d scene_id=%d ins_mask=%d load_mask=%d module_num=%d",
				i, nne_module_info_array[i].module_info.scene_id, nne_module_info_array[i].ins_mask,
				nne_module_info_array[i].load_mask, nne_module_info_array[i].module_info.module_num);

			for (int j = 0; j < nne_module_info_array[i].module_info.module_num; j++)
				AUD_LOG_DBG(AUD_COMM, "nne module info module_id=%d name=%s type=%d priority=%d modelAddr=0x%x modelSize=0x%x, arena_size=0x%x",
					nne_module_info_array[i].module_info.nne_mudule[j].id, nne_module_info_array[i].module_info.nne_mudule[j].name,
					nne_module_info_array[i].module_info.nne_mudule[j].type, nne_module_info_array[i].module_info.nne_mudule[j].priority,
					nne_module_info_array[i].module_info.nne_mudule[j].modelAddr, nne_module_info_array[i].module_info.nne_mudule[j].modelSize,
					nne_module_info_array[i].module_info.nne_mudule[j].arena_size);
		}
	}

	for (int i = 0; i < ARRAY_SIZE(nne_module_info_array); i++) {
		if (nne_module_info_array[i].module_info.module_num != 0 &&
			nne_module_info_array[i].module_info.scene_id == ac_strm->adsp_sc_t &&
			HAS_BIT(nne_module_info_array[i].ins_mask, ac_strm->adsp_ins_id) &&
			!HAS_BIT(nne_module_info_array[i].load_mask, ac_strm->adsp_ins_id)) {
			AUD_LOG_DBG(AUD_COMM, "find suc: id=%d scene_id=%d ins_id=%d g_loaded_scenes=0x%x",
				i, ac_strm->adsp_sc_t, ac_strm->adsp_ins_id, g_loaded_scenes);

			if (nne_open_cnt == 0) {
				ret = xr_acore_nne_open(ac_strm);
				if (!ret)
					nne_open_cnt = 1;
				else {
					AUD_LOG_ERR(AUD_COMM, "xr_acore_nne_open error");
					mutex_unlock(&nne_array_lock);
					return ret;
				}
			} else
				nne_open_cnt++;

			if (xr_audio_nne_negotiate(ac_strm->adsp_sc_t, true)) {
				struct adsp_nne_module_info module_info = {0};

				module_info.scene_id = nne_module_info_array[i].module_info.scene_id;
				module_info.module_num = nne_module_info_array[i].module_info.module_num;
				memcpy(module_info.nne_mudule, nne_module_info_array[i].module_info.nne_mudule, sizeof(module_info.nne_mudule));
				xr_acore_nne_load(ac_strm, &module_info);
			}

			SET_BIT(nne_module_info_array[i].load_mask, ac_strm->adsp_ins_id);
			AUD_LOG_INFO(AUD_COMM, "exit open_cnt=%d g_loaded_scenes=0x%x", nne_open_cnt, g_loaded_scenes);
			break;
		}
	}
	mutex_unlock(&nne_array_lock);

	return 0;
}

/************************************************************************
 * function: xr_audio_nne_stream_unload
 * description: stream set nne param
 * parameter:
 *		ac_strm	: ac data
 * return:
 *		0: success
 *		other: failure
 ************************************************************************/
int xr_audio_nne_stream_unload(struct acore_stream *ac_strm)
{

	if (!ac_strm) {
		AUD_LOG_ERR(AUD_COMM, "Invalid acore data.");
		return -EFAULT;
	}

	mutex_lock(&nne_array_lock);
	for (int i = 0; i < ARRAY_SIZE(nne_module_info_array); i++) {
		if (nne_module_info_array[i].module_info.module_num != 0 &&
			nne_module_info_array[i].module_info.scene_id == ac_strm->adsp_sc_t &&
			HAS_BIT(nne_module_info_array[i].ins_mask, ac_strm->adsp_ins_id)) {
			AUD_LOG_INFO(AUD_COMM, "nne_module_info_array id=%d scene_id=%d ins_id=%d ins_mask=%d load_mask=%d g_loaded_scenes=0x%x",
				i, nne_module_info_array[i].module_info.scene_id, ac_strm->adsp_ins_id,
				nne_module_info_array[i].ins_mask, nne_module_info_array[i].load_mask, g_loaded_scenes);

			if (xr_audio_nne_negotiate(ac_strm->adsp_sc_t, false) &&
				HAS_BIT(nne_module_info_array[i].load_mask, ac_strm->adsp_ins_id)) {
				struct adsp_nne_module_info module_info = {0};

				module_info.scene_id = nne_module_info_array[i].module_info.scene_id;
				module_info.module_num = nne_module_info_array[i].module_info.module_num;
				memcpy(module_info.nne_mudule, nne_module_info_array[i].module_info.nne_mudule, sizeof(module_info.nne_mudule));
				CHECK_RET(xr_acore_nne_unload(ac_strm, &module_info));
			}

			CLR_BIT(nne_module_info_array[i].ins_mask, ac_strm->adsp_ins_id);

			if (HAS_BIT(nne_module_info_array[i].load_mask, ac_strm->adsp_ins_id)) {
				CLR_BIT(nne_module_info_array[i].load_mask, ac_strm->adsp_ins_id);
				if (nne_open_cnt > 0) {
					nne_open_cnt--;
					if (nne_open_cnt == 0)
						CHECK_RET(xr_acore_nne_close(ac_strm));
				}
			}

			if (COUNT_BITS(nne_module_info_array[i].ins_mask) == 0)
				memset(&nne_module_info_array[i], 0, sizeof(struct nne_module_context));
			break;
		}
	}
	AUD_LOG_INFO(AUD_COMM, "exit open_cnt=%d g_loaded_scenes=0x%x scene_id=%d", nne_open_cnt, g_loaded_scenes, ac_strm->adsp_sc_t);
	mutex_unlock(&nne_array_lock);

	return 0;
}

int xr_audio_nne_route_switch(uint16_t session_id, int port_id, bool en)
{
	int ret = 0;
	int scene_id = SCENE_MAX;
	bool match_stream = false;
	bool match_port = false;
	struct acore_stream *ac_strm = NULL;

	if (!en)
		return ret;

	ac_strm = xr_acore_stream_get(session_id);
	if (!ac_strm) {
		AUD_LOG_ERR(AUD_COMM, "get 0x%x fail.", session_id);
		return -EINVAL;
	}

	scene_id = (session_id & 0xFF00) >> 8;
	match_stream = xr_audio_nne_route_scene(scene_id);
	match_port = xr_audio_nne_route_port(port_id);

	if (match_stream) {
		AUD_LOG_INFO(AUD_COMM, "session_id(0x%x) port_id(%d) state(%d)", scene_id, port_id, ac_strm->state);
		if (ac_strm->state == ACORE_STATE_IDLE)
			return ret;

		if (match_port) {
			xr_audio_nne_stream_load(ac_strm);
		} else {
			mutex_lock(&nne_array_lock);
			for (int i = 0; i < ARRAY_SIZE(nne_module_info_array); i++) {
				if (nne_module_info_array[i].module_info.module_num != 0 &&
					nne_module_info_array[i].module_info.scene_id == ac_strm->adsp_sc_t &&
					HAS_BIT(nne_module_info_array[i].ins_mask, ac_strm->adsp_ins_id)) {
					if (xr_audio_nne_negotiate(ac_strm->adsp_sc_t, false) &&
						HAS_BIT(nne_module_info_array[i].load_mask, ac_strm->adsp_ins_id)) {
						struct adsp_nne_module_info module_info = {0};

						module_info.scene_id = nne_module_info_array[i].module_info.scene_id;
						module_info.module_num = nne_module_info_array[i].module_info.module_num;
						memcpy(module_info.nne_mudule, nne_module_info_array[i].module_info.nne_mudule, sizeof(module_info.nne_mudule));
						CHECK_RET(xr_acore_nne_unload(ac_strm, &module_info));
					}

					if (HAS_BIT(nne_module_info_array[i].load_mask, ac_strm->adsp_ins_id)) {
						CLR_BIT(nne_module_info_array[i].load_mask, ac_strm->adsp_ins_id);
						if (nne_open_cnt > 0) {
							nne_open_cnt--;
							if (nne_open_cnt == 0)
								CHECK_RET(xr_acore_nne_close(ac_strm));
						}
						AUD_LOG_INFO(AUD_COMM, "open_cnt=%d g_loaded_scenes=0x%x scene_id=%d",
							nne_open_cnt, g_loaded_scenes, ac_strm->adsp_sc_t);
					}
					break;
				}
			}
			mutex_unlock(&nne_array_lock);
		}
	}
	return ret;
}

static int xr_audio_nne_open(struct inode *inode, struct file *f)
{
	AUD_LOG_INFO(AUD_COMM, "enter.open pid=%d comm=%s,f_count = %ld", current->pid, current->comm, file_count(f));
	return 0;
}

static void xr_audio_nne_vma_close(struct vm_area_struct *vma)
{
	AUD_LOG_DBG(AUD_COMM, "enter");
}

static const struct vm_operations_struct xr_audio_nne_vm_ops = {
	.close = xr_audio_nne_vma_close,
};

static int xr_audio_nne_mmap(struct file *filp, struct vm_area_struct *vma)
{
	unsigned long start = (unsigned long)vma->vm_start;
	unsigned long size = (unsigned long)(vma->vm_end - vma->vm_start);
	int ret = 0;

	AUD_LOG_DBG(AUD_COMM, "enter size=%lu MB", size / SZ_1M);

	vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);
	vm_flags_set(vma, VM_DONTEXPAND | VM_DONTDUMP);

	if (size > NNE_LEN(get_device_snd_type())) {
		AUD_LOG_ERR(AUD_COMM, "NNE_LEN:%d MB", NNE_LEN(get_device_snd_type()) / SZ_1M);
		return -EAGAIN;
	}

	mutex_lock(&nne_mmap_lock);

	if (nne_mmap.paddr) {
		AUD_LOG_INFO(AUD_COMM, "nne_mmap already allocated, paddr=0x%llx, free old one",
			(unsigned long long)nne_mmap.paddr);
		xr_audio_memory_free(NNE_MEM, nne_mmap.nne_device, nne_mmap.size, nne_mmap.vaddr, nne_mmap.paddr);
		nne_mmap.paddr = 0;
		nne_mmap.vaddr = NULL;
		nne_mmap.size = 0;
	}

	nne_mmap.vaddr = xr_audio_memory_alloc(NNE_MEM, nne_mmap.nne_device, &nne_mmap.paddr, size);
	if (!nne_mmap.vaddr || remap_pfn_range(vma, start, nne_mmap.paddr >> PAGE_SHIFT, size, vma->vm_page_prot)) {
		xr_audio_memory_free(NNE_MEM, nne_mmap.nne_device, size, nne_mmap.vaddr, nne_mmap.paddr);
		AUD_LOG_ERR(AUD_COMM, "Error: remap_pfn_range");
		nne_mmap.paddr = 0;
		nne_mmap.vaddr = NULL;
		ret = -EAGAIN;
		goto out;
	}
	nne_mmap.size = size;
	vma->vm_ops = &xr_audio_nne_vm_ops;

	AUD_LOG_DBG(AUD_COMM, "exit success.");
out:
	mutex_unlock(&nne_mmap_lock);
	return ret;
}

static int xr_audio_nne_release(struct inode *inode, struct file *f)
{
	AUD_LOG_INFO(AUD_COMM, "enter 0x%llx", (unsigned long long)nne_mmap.paddr);

	mutex_lock(&nne_mmap_lock);
	if (nne_mmap.paddr)
		xr_audio_memory_free(NNE_MEM, nne_mmap.nne_device, nne_mmap.size, nne_mmap.vaddr, nne_mmap.paddr);

	nne_mmap.paddr = 0;
	nne_mmap.vaddr = NULL;
	nne_mmap.size = 0;
	mutex_unlock(&nne_mmap_lock);

	return 0;
}

static int xr_acore_dyn_load(struct dyn_lib_info *dyn_data)
{
	int ret = 0;
	struct xring_aud_msg nne_model_ipc_msg = {0};
	struct dyn_lib_info *dyn_lib_info;
	struct acore_client *aclient = xr_acore_get_acore_client();

	atomic_set(&aclient->nne_load_wait, 1);

	/* fill message */
	nne_model_ipc_msg.header.scene_id = 0;
	nne_model_ipc_msg.header.ins_id = 0;
	nne_model_ipc_msg.header.cmd_id = ADSP_SYS_CTRL;
	nne_model_ipc_msg.header.func_id = ADSP_SYS_CTRL_DYLIB_LOAD;
	nne_model_ipc_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct dyn_lib_info);
	nne_model_ipc_msg.header.result = 0;
	nne_model_ipc_msg.header.msg_source = AP_AUDIO_MSG;

	/* update reg read info */
	dyn_lib_info = (struct dyn_lib_info *)&nne_model_ipc_msg.data[0];
	memcpy(dyn_lib_info, dyn_data, sizeof(struct dyn_lib_info));

	AUD_LOG_INFO(AUD_COMM, "id: 0x%x, addr: 0x%llx len: %d", dyn_lib_info->dyalg_id,
		dyn_lib_info->addr, dyn_lib_info->len);

	/* send tool message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&nne_model_ipc_msg);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");

	ret = wait_event_timeout(aclient->nne_wait_que,
				!atomic_read(&aclient->nne_load_wait), WAIT_TIMEOUT);
	if (!ret && atomic_read(&aclient->nne_load_wait)) {
		AUD_LOG_ERR(AUD_CORE, "audio ipc timeout dynlib load timeout. ssr_flag=%d wait=%d",
				atomic_read(&aclient->ssr_flag), atomic_read(&aclient->nne_load_wait));
	} else {
		ret = EOK;
		AUD_LOG_DBG(AUD_CORE, "dynlib load success");
	}

	return ret;
}

static int xr_acore_dyn_unload(struct dyn_lib_info *dyn_data)
{
	int ret = 0;
	struct xring_aud_msg nne_model_ipc_msg = {0};
	struct dyn_lib_info *dyn_lib_info;
	struct acore_client *aclient = xr_acore_get_acore_client();

	atomic_set(&aclient->nne_unload_wait, 1);

	/* fill message */
	nne_model_ipc_msg.header.scene_id = 0;
	nne_model_ipc_msg.header.ins_id = 0;
	nne_model_ipc_msg.header.cmd_id = ADSP_SYS_CTRL;
	nne_model_ipc_msg.header.func_id = ADSP_SYS_CTRL_DYLIB_UNLOAD;
	nne_model_ipc_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct dyn_lib_info);
	nne_model_ipc_msg.header.result = 0;
	nne_model_ipc_msg.header.msg_source = AP_AUDIO_MSG;

	/* update reg read info */
	dyn_lib_info = (struct dyn_lib_info *)&nne_model_ipc_msg.data[0];
	memcpy(dyn_lib_info, dyn_data, sizeof(struct dyn_lib_info));

	AUD_LOG_INFO(AUD_COMM, "id: 0x%x, addr: 0x%llx len: %d", dyn_lib_info->dyalg_id,
		dyn_lib_info->addr, dyn_lib_info->len);

	/* send tool message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&nne_model_ipc_msg);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");

	ret = wait_event_timeout(aclient->nne_wait_que,
				!atomic_read(&aclient->nne_unload_wait), WAIT_TIMEOUT);
	if (!ret && atomic_read(&aclient->nne_unload_wait)) {
		AUD_LOG_ERR(AUD_CORE, "audio ipc timeout dynlib unload timeout. ssr_flag=%d wait=%d",
				atomic_read(&aclient->ssr_flag), atomic_read(&aclient->nne_unload_wait));
	} else {
		ret = EOK;
		AUD_LOG_DBG(AUD_CORE, "dynlib unload success");
	}

	return ret;
}

static int xr_audio_nne_reset(struct nne_load_module_info *info)
{
	int ret = 0;
	struct xring_aud_msg nne_model_ipc_msg = {0};
	struct adsp_nne_module_info *tmp_info;
	int i;

	mutex_lock(&nne_array_lock);
	for (i = 0; i < ARRAY_SIZE(nne_module_info_array); i++) {
		if (nne_module_info_array[i].module_info.module_num == info->module_num &&
			nne_module_info_array[i].module_info.scene_id == info->scene_id &&
			HAS_BIT(nne_module_info_array[i].ins_mask, info->ins_id)) {
			AUD_LOG_DBG(AUD_COMM, "nne_module_info_array id=%d scene_id=%d ins_id=%d",
				i, nne_module_info_array[i].module_info.scene_id, info->ins_id);
			if (!HAS_BIT(nne_module_info_array[i].load_mask, info->ins_id)) {
				AUD_LOG_INFO(AUD_COMM, "return immediately");
				mutex_unlock(&nne_array_lock);
				return 0;
			}
			break;
		}
	}
	mutex_unlock(&nne_array_lock);

	if (i == ARRAY_SIZE(nne_module_info_array)) {
		AUD_LOG_INFO(AUD_COMM, "nne_module not load");
		return 0;
	}
	/* fill message */
	nne_model_ipc_msg.header.scene_id = info->scene_id;
	nne_model_ipc_msg.header.ins_id = info->ins_id;
	nne_model_ipc_msg.header.cmd_id = ADSP_NNE_CTRL;
	nne_model_ipc_msg.header.func_id = ADSP_NNE_CTRL_RESET;
	nne_model_ipc_msg.header.len = sizeof(struct xring_aud_msg_header) +
		sizeof(struct adsp_nne_module_info);
	nne_model_ipc_msg.header.result = 0;
	nne_model_ipc_msg.header.msg_source = AP_AUDIO_MSG;

	/* update reg read info */
	tmp_info = (struct adsp_nne_module_info *)&nne_model_ipc_msg.data[0];
	tmp_info->scene_id   = info->scene_id;
	tmp_info->module_num = info->module_num;
	tmp_info->reserve    = 0;
	memcpy(tmp_info->nne_mudule, info->nne_mudule, sizeof(tmp_info->nne_mudule));

	AUD_LOG_INFO(AUD_COMM, "scene_id %d  module_num %d",
		tmp_info->scene_id, tmp_info->module_num);

	for (int j = 0; j < tmp_info->module_num; j++)
		AUD_LOG_DBG(AUD_COMM, "nne module info module_id=%d name=%s type=%d priority=%d modelAddr=0x%x modelSize=0x%x, arena_size=0x%x",
						tmp_info->nne_mudule[j].id, tmp_info->nne_mudule[j].name,
						tmp_info->nne_mudule[j].type, tmp_info->nne_mudule[j].priority,
						tmp_info->nne_mudule[j].modelAddr, tmp_info->nne_mudule[j].modelSize,
						tmp_info->nne_mudule[j].arena_size);

	/* send tool message */
	ret = xr_acore_message_send((struct xring_aud_msg *)&nne_model_ipc_msg);
	if (ret < 0)
		AUD_LOG_ERR(AUD_COMM, "send log info message failure.");

	return ret;
}

static long xr_audio_nne_ioctl(struct file *f,
		unsigned int cmd, unsigned long arg)
{
	void __user *argp = (void __user *)arg;
	struct nne_load_module_info data = { 0 };
	int ret = 0;
	uint32_t baseAddr;
	bool found_slot = false;

	AUD_LOG_DBG(AUD_COMM, "enter cmd=%d sizeof=%lu", _IOC_NR(cmd), sizeof(struct nne_load_module_info));

	if (!arg) {
		AUD_LOG_ERR(AUD_COMM, "Invalid data pointer.");
		return -EINVAL;
	}

	if (cmd == XR_NNE_LOADMODEL || cmd == XR_NNE_UNLOADMODEL || cmd == XR_NNE_RESET) {
		if (copy_from_user((void *)&data, argp, sizeof(struct nne_load_module_info))) {
			AUD_LOG_ERR(AUD_COMM, "Could not copy data from user.");
			return  -EFAULT;
		}
		if (data.module_num > NNE_MODULE_MAX || data.ins_id >= sizeof(nne_module_info_array[0].ins_mask) * 8) {
			AUD_LOG_ERR(AUD_COMM, "Invalid module_num=%d ins_id=%d, max=%d",
				data.module_num, data.ins_id, NNE_MODULE_MAX);
			return -EINVAL;
		}
	}

	struct dyn_lib_info dyn_data = { 0 };

	if (cmd == XR_DYN_LOAD_LIB || cmd == XR_DYN_UNLOAD_LIB) {
		if (copy_from_user((void *)&dyn_data, argp, sizeof(struct dyn_lib_info))) {
			AUD_LOG_ERR(AUD_COMM, "Could not copy data from user.");
			return  -EFAULT;
		}
	}

	switch (cmd) {
	case XR_NNE_OPEN:
		//ret = xr_acore_nne_open();
		break;
	case XR_NNE_LOADMODEL:
		mutex_lock(&nne_mmap_lock);
		baseAddr = nne_mmap.paddr;
		mutex_unlock(&nne_mmap_lock);

		mutex_lock(&nne_array_lock);
		for (int i = 0; i < ARRAY_SIZE(nne_module_info_array); i++) {
			if (nne_module_info_array[i].module_scene_id == data.scene_id &&
				nne_module_info_array[i].module_info.module_num == data.module_num) {
				if (!HAS_BIT(nne_module_info_array[i].ins_mask, data.ins_id))
					SET_BIT(nne_module_info_array[i].ins_mask, data.ins_id);

				AUD_LOG_DBG(AUD_COMM, "nne_module_info_array id=%d scend_id:%d ins_id:%d module_num:%d had saved, return",
						i, data.scene_id, data.ins_id, data.module_num);
				mutex_unlock(&nne_array_lock);
				return 0;
			}
		}
		for (int i = 0; i < ARRAY_SIZE(nne_module_info_array); i++) {
			if (nne_module_info_array[i].module_info.module_num == 0) {
				AUD_LOG_INFO(AUD_COMM, "nne_module_info_array id=%d scene_id=%d ins_id:%d multi:%d module_num=%d",
						i, data.scene_id, data.ins_id, data.multi_ins, data.module_num);
				nne_module_info_array[i].module_scene_id = data.scene_id;
				nne_module_info_array[i].multi_instance = data.multi_ins;
				SET_BIT(nne_module_info_array[i].ins_mask, data.ins_id);
				memcpy(&nne_module_info_array[i].module_info, &data, sizeof(struct nne_load_module_info));
				nne_module_info_array[i].module_info.ins_id = 0;

				for (int j = 0; j < nne_module_info_array[i].module_info.module_num; j++) {
					nne_module_info_array[i].module_info.nne_mudule[j].modelAddr += baseAddr;
					AUD_LOG_DBG(AUD_COMM, "nne module info module_id=%d name=%s type=%d priority=%d modelAddr=0x%x modelSize=0x%x, arena_size=0x%x",
						nne_module_info_array[i].module_info.nne_mudule[j].id, nne_module_info_array[i].module_info.nne_mudule[j].name,
						nne_module_info_array[i].module_info.nne_mudule[j].type, nne_module_info_array[i].module_info.nne_mudule[j].priority,
						nne_module_info_array[i].module_info.nne_mudule[j].modelAddr, nne_module_info_array[i].module_info.nne_mudule[j].modelSize,
						nne_module_info_array[i].module_info.nne_mudule[j].arena_size);
				}
				found_slot = true;
				break;
			}
		}
		if (!found_slot) {
			AUD_LOG_INFO(AUD_COMM, "nne_module_info_array full");
			ret = -EINVAL;
		}
		mutex_unlock(&nne_array_lock);
		break;
	case XR_NNE_UNLOADMODEL: {
		struct acore_stream *ac_strm = xr_acore_stream_get_by_scene(data.scene_id, data.ins_id);

		if (ac_strm != NULL)
			ret = xr_audio_nne_stream_unload(ac_strm);
		else
			AUD_LOG_ERR(AUD_COMM, "XR_NNE_UNLOADMODEL err get acore_stream");
		break;
	}
	case XR_NNE_CLOSE:
		//ret = xr_acore_nne_close();
		break;
	case XR_DYN_LOAD_LIB:
		mutex_lock(&nne_mmap_lock);
		dyn_data.addr = nne_mmap.paddr;
		mutex_unlock(&nne_mmap_lock);
		ret = xr_acore_dyn_load(&dyn_data);
		break;
	case XR_DYN_UNLOAD_LIB:
		mutex_lock(&nne_mmap_lock);
		dyn_data.addr = nne_mmap.paddr;
		mutex_unlock(&nne_mmap_lock);
		ret = xr_acore_dyn_unload(&dyn_data);
		break;
	case XR_NNE_RESET:
		ret = xr_audio_nne_reset(&data);
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "ioctl cmd not found.");
		ret = -EINVAL;
		break;
	}

	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "Error.");
		return -1;
	}
	return 0;
}

static void xr_audio_nne_pre_recovery(void *priv)
{
	AUD_LOG_INFO(AUD_COMM, "enter open_cnt:%d g_loaded_scenes=0x%x", nne_open_cnt, g_loaded_scenes);

	mutex_lock(&nne_array_lock);

	for (int i = 0; i < ARRAY_SIZE(nne_module_info_array); i++) {
		if (nne_module_info_array[i].module_info.module_num != 0)
			AUD_LOG_INFO(AUD_COMM, "nne_module_info_array id=%d scene_id=%d load_flag=%d g_loaded_scenes=0x%x",
							i, nne_module_info_array[i].module_info.scene_id, nne_module_info_array[i].load_mask, g_loaded_scenes);

		memset(&nne_module_info_array[i], 0, sizeof(struct nne_module_context));
	}
	nne_open_cnt = 0;
	g_loaded_scenes = 0;
	mutex_unlock(&nne_array_lock);
}

static const struct file_operations audio_nne_fops = {
	.owner = THIS_MODULE,
	.open = xr_audio_nne_open,
	.mmap = xr_audio_nne_mmap,
	.release = xr_audio_nne_release,
	.unlocked_ioctl = xr_audio_nne_ioctl,
};

struct miscdevice audio_nne_misc = {
	.minor	= MISC_DYNAMIC_MINOR,
	.name	= "xring_audio_nne",
	.fops	= &audio_nne_fops,
};

static struct recovery_ops nne_ssr_ops = {
	.pre_recovery = xr_audio_nne_pre_recovery,
};

static int xr_audio_nne_probe(struct platform_device *pdev)
{
	int ret = 0;

	mutex_init(&nne_array_lock);
	mutex_init(&nne_mmap_lock);
	ret = misc_register(&audio_nne_misc);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "audio_nne: misc_register fail, ret=%d.", ret);
		return ret;
	}

	nne_mmap.nne_device = &pdev->dev;

	if (xr_adsp_ssr_register(&nne_ssr_ops, NULL) == NULL)
		AUD_LOG_ERR(AUD_COMM, "audio nne register adsp ssr action failed");

	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_audio_nne_remove(struct platform_device *pdev)
{
	misc_deregister(&audio_nne_misc);
}
#else
static int xr_audio_nne_remove(struct platform_device *pdev)
{
	misc_deregister(&audio_nne_misc);
	return 0;
}
#endif

static const struct of_device_id xr_audio_nne_dt_match[] = {
	{.compatible = "xring,xr-audio-nne"},
	{}
};

static struct platform_driver xr_audio_nne_driver = {
	.probe  = xr_audio_nne_probe,
	.remove = xr_audio_nne_remove,
	.driver = {
		.name = "xr-audio-nne",
		.owner = THIS_MODULE,
		.of_match_table = xr_audio_nne_dt_match,
		.suppress_bind_attrs = true,
	},
};

int __init xr_audio_nne_init(void)
{
	return platform_driver_register(&xr_audio_nne_driver);
}

void xr_audio_nne_exit(void)
{
	platform_driver_unregister(&xr_audio_nne_driver);
}
MODULE_LICENSE("GPL");
