// SPDX-License-Identifier: GPL-2.0-only
/*
 * MPMIC MDR(Maintenance Data Record)
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */
#ifndef _WFRST_MDR_H_
#define _WFRST_MDR_H_

#ifdef CFG_XRING_TRIGGER_CRASH

#include <linux/module.h>
#include "mdr_pub.h"

int wcn_mdr_exception_register(void);
int wcn_mdr_exception_unregister(void);
void wcn_mdr_trigger_exception(modid_wcn type);

#endif
#endif
