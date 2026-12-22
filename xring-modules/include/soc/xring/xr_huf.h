/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 * Description: huf pub header
 */

#ifndef __XR_HUF_H__
#define __XR_HUF_H__

#include <linux/types.h>
#include <dt-bindings/xring/platform-specific/mntn/mdr_public_if.h>

/* huf_bus_cb return value */
enum huf_bus_ops_ret {
	HUF_CB_FAIL = -1,
	HUF_CB_SUCCESS = 0,
	HUF_CB_BYPASS = 1,
};

/*
 * huf_bus_cb
 * @brief: huf bus callback ops
 *
 * @param data: bus cb private data
 *
 * @return: use enum huf_bus_ops_ret
 *  HUF_CB_FAIL, fail
 *  HUF_CB_SUCCESS, success
 */
typedef enum huf_bus_ops_ret (*huf_bus_cb)(void *data);

struct huf_bus_ops {
	huf_bus_cb cb;
	void *data;
};

#if IS_ENABLED(CONFIG_XRING_UB)
/*
 * huf_bus_register_ops
 * @brief: register huf bus callback ops
 *
 * @param bus_num: use enum huf_bus_num in mdr_public_if.h
 * @param ops: callback ops
 *
 * @return:
 *  negative, fail
 *  0, success
 */
int huf_bus_register_ops(u8 bus_num, const struct huf_bus_ops *ops);
/*
 * huf_bus_unregister_ops
 * @brief: unregister huf bus callback ops
 *
 * @param bus_num: use enum huf_bus_num in mdr_public_if.h
 *
 * @return: void
 */
void huf_bus_unregister_ops(u8 bus_num);
#else
static inline int huf_bus_register_ops(u8 bus_num, const struct huf_bus_ops *ops)
{
	return 0;
}
static inline void huf_bus_unregister_ops(u8 bus_num) {}
#endif

#endif
