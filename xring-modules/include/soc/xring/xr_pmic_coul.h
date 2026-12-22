/* SPDX-License-Identifier: GPL-2.0-or-later */
//
// Copyright (c) 2026-2027 Xring.

#ifndef __XR_PMIC_COUL_H__
#define __XR_PMIC_COUL_H__

#if IS_ENABLED(CONFIG_XRING_COUL)
int coul_drv_set_oc_th(int id, int ma);
#else
static inline int coul_drv_set_oc_th(int id, int ma)
{
	return 0;
}
#endif

#endif
