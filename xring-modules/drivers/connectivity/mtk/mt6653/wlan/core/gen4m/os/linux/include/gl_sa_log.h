/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2021 MediaTek Inc.
 */

#ifndef _SA_LOG_H_
#define _SA_LOG_H_

#if (CFG_SUPPORT_SA_LOG == 1)
typedef void (*salog_event_func_cb)(int, int);
extern ssize_t wifi_salog_write(char *buf, size_t count);
extern bool wifi_salog_closed(void);
extern bool wifi_salog_opened(void);
extern bool wifi_salog_full(void);
extern void wifi_salog_event_func_register(salog_event_func_cb pflog);
int SalogInit(void);
int SalogDeInit(void);
#endif /* CFG_SUPPORT_SA_LOG */

#endif /*_SA_LOG_H_*/
