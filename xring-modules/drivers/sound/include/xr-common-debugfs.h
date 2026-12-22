/* SPDX-License-Identifier: GPL-2.0 */

#ifndef XR_COMMON_DEBUGFS_H_
#define XR_COMMON_DEBUGFS_H_

#include <linux/types.h>
#include <linux/debugfs.h>
#include <linux/module.h>
#include <linux/string.h>

extern void xr_snd_card_dailinks_info(void);

int audio_debugfs_init(struct acore_client *ac);
void audio_debugfs_deinit(struct acore_client *ac);
extern struct dump_blk dump_blk_g;

#endif //_XR_COMMON_DEBUGFS_H_

