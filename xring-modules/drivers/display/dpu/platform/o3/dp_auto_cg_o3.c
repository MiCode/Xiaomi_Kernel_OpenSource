// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#include <drm/drm_connector.h>
#include "dp_connector.h"
#include "dpu_core_perf.h"

void dp_encoder_disable_auto_cg(struct drm_encoder *encoder)
{
	/* F3 no need this config */
}

void dp_encoder_enable_auto_cg(struct drm_encoder *encoder)
{
	/* F3 no need this config */
}
