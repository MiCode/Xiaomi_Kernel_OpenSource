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
#ifndef XR_AUD_MEMLAYOUT_H_
#define XR_AUD_MEMLAYOUT_H_
//cma
#define ALLOC_MEMORY_MIN 0
#define ALLOC_MEMORY_MAX 0

#define NNE_MAX_SIZE 0x2400000	//36M
#define CAL_MAX_SIZE 0x1D0000	//1856K
#define MBH_MAX_SIZE 0xC000	//48K
#define USB_MAX_SIZE 0x4000	//12K -> 16k
#define KWS_MAX_SIZE 0x4C000	//200K(kws module) + 100k (dyn lib) -> 304k
#define LOG_MAX_SIZE 0x40000	//128K + core1 128k = 256k
#define MMAP_PLAY_MAX_SIZE 0x20000	 //120K + 4K -> 128k
#define MMAP_REC_MAX_SIZE 0x40000	//240K + 4K -> 256k
#define PCM_DUMP_MAX_SIZE 0xBC0000	//3008K
#define DIRECT_MAX_SIZE 0xF4000	//964K -> 976k
#define KWSPCM_MAX_SIZE 0x70000    //440k +4k ->448K
#define IOPERFECT_MAX_SIZE 0x5C000 //360k --> 368k
#define HIFIPLAYBACK_MAX_SIZE 0x30000   //180k --> 192k
#define REGDUMP_MAX_SIZE 0x4000 //16k

#define OFFLOAD_MAX_SIZE 0x17B000 //4504K -> 4512k 1516K
#define MMAP_OFFSET_SIZE 0x4000 //4K -> 16k
#define GENPOOL_MAX_SIZE 0x300000 //3M

//audio tool
#define DSP_LOG_DUMP_MEM_SIZE	0x20000
#define DSP_LOG_DUMP_BLK_SIZE	0xA000
#define DSP_LOG_DUMP_BLK_NUM	3
#define DSP_PCM_DUMP_BLK_SIZE	0x4B000
#define DSP_PCM_DUMP_BLK_NUM	5
#define DSP_REG_DUMP_PACKED_LEN	24

//reserved memory
#define AUDIO_MBX_MEM(base)   (base)
#define AUDIO_CAL_MEM(base, type)   (AUDIO_MBX_MEM(base) + MBH_MAX_SIZE)
#define AUDIO_USB_MEM(base, type)   (AUDIO_CAL_MEM(base, type) + CAL_MAX_SIZE)
#define AUDIO_KWS_MEM(base, type)   (AUDIO_USB_MEM(base, type) + USB_MAX_SIZE)
#define AUDIO_DSP_LOG_MEM(base, type)   (AUDIO_KWS_MEM(base, type) + KWS_MAX_SIZE)
#define AUDIO_MMAP_OFFSET_MEM(base, type) (AUDIO_DSP_LOG_MEM(base, type) + LOG_MAX_SIZE)
#define AUDIO_IOPERFECT_MEM(base, type) (AUDIO_MMAP_OFFSET_MEM(base, type) + MMAP_OFFSET_SIZE)
#define AUDIO_HIFIPLAYBACK_MEM(base, type) (AUDIO_IOPERFECT_MEM(base, type) + IOPERFECT_MAX_SIZE)
#define AUDIO_REG_DUMP_MEM(base, type) (AUDIO_HIFIPLAYBACK_MEM(base, type) + HIFIPLAYBACK_MAX_SIZE)

#define AUDIO_RESERVEMEM_USED_MEM(base, type) (AUDIO_REG_DUMP_MEM(base, type) + REGDUMP_MAX_SIZE)

#endif /*_XR_AUD_MEMLAYOUT_H_*/
