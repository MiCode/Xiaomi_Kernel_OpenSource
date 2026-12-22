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

#ifndef _DPU_HW_INTR_OPS_H_
#define _DPU_HW_INTR_OPS_H_

#include "dpu_hw_common.h"
#include "dpu_hw_intr_ops_extra.h"

/**
 * dpu_hw_intr_id_get - get intr id.
 * @intr_id: used to index interrupt from intr_map.
 * @pipe_id: pipeline id.
 */
enum dpu_intr_id dpu_hw_intr_id_get(enum dpu_hw_intr_id intr_id, uint32_t pipe_id);
/**
 * dpu_interrupt_id_to_type - switch interrupt id to type.
 * @intr_id: used to index interrupt from intr_map.
 */
enum dpu_intr_type dpu_interrupt_id_to_type(uint32_t intr_id);
/**
 * dpu_hw_intr_enable - enable interrupt.
 * @hw: module_addr
 * @intr_id: used to index interrupt from intr_map.
 * @enable: interrupt enabled status.
 */
void dpu_hw_intr_enable(struct dpu_hw_blk *hw,
		enum dpu_intr_id intr_id, bool enable);

/**
 * dpu_hw_intr_status_get - get interrupt status.
 * @hw: module_addr
 * @intr_id: used to index interrupt from intr_map.
 *
 * Return: true on triggered case, false on non-triggered case.
 */
bool dpu_hw_intr_status_get(struct dpu_hw_blk *hw,
		enum dpu_intr_id intr_id);

/**
 * dpu_hw_intr_raw_get - get raw interrupt status.
 * @hw: module_addr
 * @intr_id: used to index interrupt from intr_map.
 *
 * Return: true on triggered case, false on non-triggered case.
 */
bool dpu_hw_intr_raw_get(struct dpu_hw_blk *hw,
	enum dpu_intr_id intr_id);

/**
 * dpu_hw_intr_status_clear - clear interrupt status.
 * @hw: module_addr
 * @intr_id: used to index interrupt from intr_map.
 */
void dpu_hw_intr_status_clear(struct dpu_hw_blk *hw,
		enum dpu_intr_id intr_id);

/**
 * dpu_hw_intr_irq_status_dump - dump irq status
 *
 * @hw: module_addr
 */
void dpu_hw_intr_irq_status_dump(struct dpu_hw_blk *hw);

/**
 * dpu_hw_intr_pslverr_parse - parse irq status
 *
 * @value: value for parse
 *
 * Return：pslverr reg value
 */
void dpu_hw_intr_pslverr_parse(uint32_t value);

/**
 * dpu_hw_intr_irq_status_dump - dump irq status
 *
 * @hw: module_addr
 * @intr_type
 *
 * Return：pslverr reg value
 */
uint32_t dpu_hw_intr_pslverr_dump(struct dpu_hw_blk *hw, uint32_t intr_type);

/**
 * dpu_hw_intr_pslverr_parse - parse irq status
 *
 * @value: reg value
 *
 * Return：pslverr reg value
 */
void dpu_hw_intr_pslverr_parse(uint32_t value);

/**
 * dpu_hw_intr_pslverr_enable - enable pslv interrupt.
 * @hw: module_addr
 * @intr_type: used to index interrupt from intr_map.
 * @enable: interrupt enabled status.
 */
void dpu_hw_intr_pslverr_enable(struct dpu_hw_blk *hw, enum dpu_intr_type intr_type, bool enable);

/**
 * dpu_hw_intr_pslverr_clear - clear pslv interrupt.
 * @hw: module_addr
 * @intr_type: used to index interrupt from intr_map.
 */
void dpu_hw_intr_pslverr_clear(struct dpu_hw_blk *hw, enum dpu_intr_type intr_type);

/**
 * dpu_hw_intr_irq_status_get_all - get all the intr of the intr_type to intr_reg_val
 * @hw: module_addr
 * @intr_type: the intr type
 * @intr_reg_val: the uint32_t array used to store intr status valuesss
 * @intr_reg_num: the num of intr_reg_val array
 */
void dpu_hw_intr_irq_status_get_all(struct dpu_hw_blk *hw, uint32_t intr_type,
		uint32_t *intr_reg_val, uint32_t intr_reg_num);

/*
 * dpu_hw_intr_irq_status_get_from_cache - check the intr_id is triggered or not
 * @hw: module_addr
 * @intr_id: used to index interrupt from intr_map.
 * @intr_reg_val: store all the intr status of the intr pipe
 * @intr_reg_num: the num of intr_reg_val array
 */
bool dpu_hw_intr_irq_status_get_from_cache(struct dpu_hw_blk *hw, uint32_t intr_id,
		uint32_t *intr_reg_val, uint32_t intr_reg_num);

uint32_t dpu_hw_intr_get_nsec_irq_num(void);

extern struct dpu_intr_map intr_map[];

#endif
