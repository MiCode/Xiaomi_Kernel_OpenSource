/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Camera Reserve Pool Manager
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef CAM_RSV_POOL_H
#define CAM_RSV_POOL_H

#include <linux/types.h>
#include "page_pool.h"

enum camera_scene_type {
	CAMERA_FG = 1,
	CAMERA_BG,
	CAMERA_SCENE_NR,
};

struct camera_scene_config {
	enum camera_scene_type scene;
	unsigned long fill_mark;
};

int cam_rsv_pool_init(void);
void cam_rsv_pool_exit(void);

void cam_rsv_pool_wakeup_refill(void);
bool cam_rsv_pool_is_valid(struct dmabuf_page_pool *pool);
struct page *cam_rsv_pool_alloc(struct dmabuf_page_pool *pool);

#endif
