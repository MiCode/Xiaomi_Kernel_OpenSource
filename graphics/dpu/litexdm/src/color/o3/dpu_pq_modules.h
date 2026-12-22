/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#ifndef _DPU_POST_PQ_MODULES_H_
#define _DPU_POST_PQ_MODULES_H_

/* post pq hw modules */
enum postpq_modules {
	POSTPQ_PRE_PROC,
	POSTPQ_TOP,
	POSTPQ_DPP_3DLUT,
	POSTPQ_DPP_GAMMA,
	POSTPQ_HIST,
	POSTPQ_SCALER,
	POSTPQ_RC,
	POSTPQ_COLOR_MATRIX,
	POSTPQ_DEMURA,
	POSTPQ_DEBURN_IN,
	POSTPQ_SPR,
	POSTPQ_DE,
	POSTPQ_CM,
	POSTPQ_LM,
	POSTPQ_GCE,
	POSTPQ_LPUS,
	POSTPQ_INSPECT,
	POSTPQ_MODULE_MAX,
};
#endif  /* _DPU_POST_PQ_MODULES_H_ */
