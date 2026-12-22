/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _MMAP_TRACK_H
#define _MMAP_TRACK_H

#include <linux/version.h>

#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
int mmap_track_init(void);
void mmap_track_exit(void);
#else
static inline int mmap_track_init(void) { return 0; }
static inline void mmap_track_exit(void) {}
#endif

#endif
