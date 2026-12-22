/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_RPC_H
#define XRISP_RPC_H
#include <dt-bindings/xring/platform-specific/xrisp_ipcc_top.h>

//#define RPC_DEBUG_ENABLE

#define XRISP_RPCHEAP_MAX_SIZE (0x8000000) //128MB

int xrisp_rpc_server_drv_func_register(uint8_t func_id, xrisp_drvrpc_handler_t func,
				       bool allow_reply);
int xrisp_rpc_server_drv_func_unregister(uint8_t func_id);

int xrisp_rpc_client_init(void);
void xrisp_rpc_client_exit(void);

int xrisp_rpc_heap_init(void);
void xrisp_rpc_heap_exit(void);

extern int cbm_iova_region_alloc(uint32_t region_id, int ctx_id);
extern int cbm_iova_region_free(uint32_t region_handle);

int xrisp_rpc_npu_power_init(void);
void xrisp_rpc_npu_power_exit(void);

#endif
