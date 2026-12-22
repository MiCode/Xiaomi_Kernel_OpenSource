/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 * Description: noc pub header
 */

#ifndef __XR_NOC_H__
#define __XR_NOC_H__

#include <linux/types.h>
#include <dt-bindings/xring/platform-specific/mntn/mdr_public_if.h>

/* noc_bus_cb return value */
enum noc_bus_ops_ret {
	NOC_CB_FAIL = -1,
	NOC_CB_SLV = 0,
	NOC_CB_DEC = 1,
	NOC_CB_UNS = 2,
	NOC_CB_DISC = 3,
	NOC_CB_SEC = 4,
	NOC_CB_HIDE = 5,
	NOC_CB_TMO = 6,
	NOC_CB_BYPASS = 7,
};

/*
 * noc_bus_cb
 * @brief: noc bus callback ops
 *
 * @param data: bus cb private data
 *
 * @return: use enum noc_bus_ops_ret
 *  NOC_CB_FAIL, fail
 *  others errorcode, success
 */
typedef enum noc_bus_ops_ret (*noc_bus_cb)(void *data);

struct noc_bus_ops {
	noc_bus_cb cb;
	void *data;
};

#if IS_ENABLED(CONFIG_XRING_NOC_CB)
/*
 * noc_bus_register_ops
 * @brief: register noc bus callback ops
 *
 * @param bus_num: use enum noc_bus_num in mdr_public_if.h
 * @param ops: callback ops
 *
 * @return:
 *  negative, fail
 *  0, success
 */
int noc_bus_register_ops(u8 bus_num, const struct noc_bus_ops *ops);
/*
 * noc_bus_unregister_ops
 * @brief: unregister noc bus callback ops
 *
 * @param bus_num: use enum noc_bus_num in mdr_public_if.h
 *
 * @return: void
 */
void noc_bus_unregister_ops(u8 bus_num);
#else
static inline int noc_bus_register_ops(u8 bus_num, const struct noc_bus_ops *ops)
{
	return 0;
}
static inline void noc_bus_unregister_ops(u8 bus_num) {}
#endif

#endif
