// SPDX-License-Identifier: GPL-2.0-only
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

#ifndef _OSAL_H_
#define _OSAL_H_

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include "dpu_platform_pipeline.h"

#ifdef __KERNEL__
#include <linux/kernel.h>
#include <linux/log2.h>
#else

#include <Library/DebugLib.h>
#include "Protocol/I2cProtocol.h"

#define likely(x)               __builtin_expect(!!(x), 1)
#define unlikely(x)             __builtin_expect(!!(x), 0)

#define container_of(ptr, type, member) \
		((type *)((char *)(ptr) - offsetof(type, member)))

#define bool    _Bool
#define true    1
#define false   0
#endif

#define PAGE_SHIFT 12
#define DPU_PHY_ADDR uint64_t
typedef uint64_t dma_addr_t;
#define BIT(a) (1UL << (a))
#define dpu_read_reg(addr) (*(volatile uint32_t *)(uintptr_t)(addr))

#define MAX_NAME_LEN 128

enum IO_OPS {
	PULL_DOWN = 0,
	PULL_UP,
};

enum PROP_TYPE {
	PROP_NONE,
	PROP_VAL,
	PROP_STRING,
	PROP_U32_ARRAY,
};

struct dts_update_info {
	char node_path[MAX_NAME_LEN];
	char prop_name[MAX_NAME_LEN];
	enum PROP_TYPE type;
	char new_string[MAX_NAME_LEN];
	uint32_t new_val;
	uint32_t new_array[8];
	uint32_t array_len;
};

int gpio_func_set(uint32_t gpio_id, uint32_t func_id);

/**
 * gpio_pull_status_set - set pull status for this IO
 *
 * @gpio_id: The IO id
 * @pull_status: The IO pull status
 *
 * @return 0 on success, -1 on failure
 */
int gpio_pull_status_set(uint32_t gpio_id, uint8_t pull_status);

/**
 * gpio_pull_status_set - set pull status for this IO
 *
 * @gpio_id: The IO id
 * @func_id: The IO function id
 * @pull_status: The IO pull status
 *
 * @return 0 on success, -1 on failure
 */
int gpio_ioc_prepare(uint32_t gpio_id, uint32_t func_id, uint8_t pull_status);

/**
 * gpio_set_direction_output_value - gpio ops abstracted across os
 *
 * @gpio: gpio pins
 * @value: set pin value
 * @delay_ms: delay ms after gpio operation
 */
void gpio_set_direction_output_value(uint32_t gpio, int32_t value, uint32_t delay_ms);

/**
 * ldo_set_direction_output_value - ldo ops abstracted across os
 *
 * @ldo_num: ldo id
 * @value: set value
 * @delay_ms: delay ms after operation
 */
int ldo_set_direction_output_value(uint32_t ldo_num, enum IO_OPS value, uint32_t delay_ms);

/**
 * gpio_get_direction_input_value - gpio ops abstracted across os
 *
 * @gpio: gpio pins
 * @value: get pin value
 */
void gpio_get_direction_input_value(uint32_t gpio, int32_t *value);

/**
 * gpio_set_direction_input_value - gpio ops abstracted across os
 *
 * @gpio: gpio pins
 * @value: set pin value
 */
void gpio_set_direction_input_value(uint32_t gpio, int32_t value);

void dpu_mem_set(void *buf, uint32_t value, uint32_t size);

/**
 * dpu_mem_cpy - memcpy abstracted across os
 *
 * @dst: dest buf addr
 * @src: src buf addr
 * @size: buf size
 */
void dpu_mem_cpy(void *dst,  const void *src, uint32_t size);

/**
 * dpu_mem_alloc - malloc abstracted across os
 *
 * @size: buf size
 * @return void*
 */
void *dpu_mem_alloc(uint32_t size);

/**
 * dpu_mem_realloc - realloc abstracted across os
 *
 * @old_size: old buf size
 * @new_size: new buf size
 * @old_ptr: old pointer
 * @return new pointer
 */
void *dpu_mem_realloc(uint32_t old_size, uint32_t new_size, void *old_ptr);

/**
 * dpu_mem_free - buf free func abstracted across os
 *
 * @ptr: buf addr
 */
void dpu_mem_free(void *ptr);

/**
 * dpu_write_reg - write reg abstracted across os
 *
 * @reg_name: reg name
 * @addr: reg addr
 * @value: reg value
 */
void dpu_write_reg(const char *reg_name, uint64_t addr, uint32_t value);

/**
 * dpu_udelay - udelay abstracted across os
 *
 * @us: time
 */
void dpu_udelay(uint32_t us);

/**
 * dpu_usleep_range - udelay abstracted range across os
 *
 * @us: time
 */
void dpu_usleep_range(uint32_t us, uint32_t us_max);
/**
 * dpu_mdelay - mdelay abstracted across os
 *
 * @ms: time
 */
void dpu_mdelay(uint32_t ms);

/**
 * dpu_str_cpy - strcpy abstracted across os
 *
 * @dest: dest addr
 * @src: src addr
 * @max_len: str len
 */
void dpu_str_cpy(char* dest, const char* src, uint32_t max_len);

/**
 * dpu_str_cmp - strcmp abstracted across os
 *
 * @str1: first string
 * @str2: second string
 *
 * @return 0: str1 is identical to str2.
 */
int32_t dpu_str_cmp(const char *str1, const char *str2);

/**
 * dpu_get_fdt - Get fdt root node pointer
 *
 * @return The fdt root node pointer
 */
void *dpu_get_fdt(void);

/**
 * dpu_get_subnode_offset - get offset of sub node
 *
 * @fdt: The fdt root node pointer
 * @parent_offset: offset of parent node
 * @name: prop name
 * @return 0 on success, -1 on failure
 */
int32_t dpu_get_subnode_offset(void *fdt, int parent_offset, const char *name);

/**
 * dpu_get_fdt_offset - get fdt node offset
 *
 * @fdt: The fdt root node pointer
 * @path: node path
 * @return FDT node offset
 */
int32_t dpu_get_fdt_offset(void *fdt, const char *path);

/**
 * dpu_str_n_cmp - strncmp abstracted across os
 *
 * @str1: first string
 * @str2: second string
 * @length: The maximum number of ASCII characters for compare.
 *
 * @return 0: the first n characters of str1 and str2 are identical
 */
int32_t dpu_str_n_cmp(const char *str1, const char *str2, uint32_t length);

/**
 * @brief check dpu hardware module whether existed
 *
 * @return true if dpu enable
 * @return false if dpu disabled
 */
bool dpu_check_existence(void);

/**
 * @brief check whether board is udp phone
 *
 * @return true if is
 * @return false if is not
 */
bool is_o3_udp_phone(void);

/**
 * @brief - Check if fake_dsi_panel_sec node is existed and enabled in DTS.
 *
 * @return 1: if fake panel sec enabled, 0: not enabled
 */
int is_fake_panel_sec_enabled(void);

/**
 * ilog2 - log 2
 *
 * @gray: log gray
 */
int32_t ilog2(int64_t gray);

/**
 * dpu_save_update_dts_string - save the string property to be updated
 *
 * @path: The fdt node path
 * @prop_name: prop name
 * @new_str: new str to update
 */
void dpu_save_update_dts_string(const char *path, const char *prop_name, const char *new_str);

/**
 * dpu_save_update_dts_u32_val - save u32 val property to be updated
 *
 * @path: The fdt node path
 * @prop_name: prop name
 * @new_val: new u32 val to update
 */
void dpu_save_update_dts_u32_val(const char *path, const char *prop_name, uint32_t new_val);

/**
 * dpu_save_update_dts_u32_array - save u32 array property to be updated
 *
 * @path: The fdt node path
 * @prop_name: prop name
 * @array: new u32 array to update
 * @len: array length
 */
void dpu_save_update_dts_u32_array(const char *path, const char *prop_name, const uint32_t *array, uint32_t len);

/**
 * dpu_update_dts_info - dpu update dts info
 *
 * @fdt: The fdt to modify, it is from soc when GBL enable
 */
void dpu_update_dts_info(void *fdt);

/**
 * dpu_dts_parse_u8 - ops of parse u8 property
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @out_data: out data
 * @return 0 on success, -1 on failure
 */
int dpu_dts_parse_u8(void *fdt, int32_t offset, const char *name, uint8_t *out_data);

/**
 * dpu_dts_get_u8_array_size - ops of get u8 property array size
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @return -1 on failure, otherwise on valid
 */
int dpu_dts_get_u8_array_size(void *fdt, int32_t offset, const char *name);

/**
 * dpu_dts_parse_u8_array - ops of parse u8 property array
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @out_data: out data
 * @return 0 on success, -1 on failure
 */
int dpu_dts_parse_u8_array(void *fdt, int32_t offset, const char *name, uint8_t *out_data);

/**
 * dpu_dts_parse_u32 - ops of parse u32 property
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @out_data: out data
 * @return 0 on success, -1 on failure
 */
int dpu_dts_parse_u32(void *fdt, int32_t offset, const char *name, uint32_t *out_data);

/**
 * dpu_dts_get_u32_array_size - ops of get u32 property array size
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @return -1 on failure, otherwise on valid
 */
int dpu_dts_get_u32_array_size(void *fdt, int32_t offset, const char *name);

/**
 * dpu_dts_parse_u32_index - ops of parse u32 property by index
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @index: index of data
 * @out_data: out data
 * @return 0 on success, -1 on failure
 */
int dpu_dts_parse_u32_index(void *fdt, int32_t offset, const char *name, uint32_t index, uint32_t *out_data);

/**
 * dpu_dts_parse_u32_array - ops of parse u32 property array
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @out_data: out data
 * @return 0 on success, -1 on failure
 */
int dpu_dts_parse_u32_array(void *fdt, int32_t offset, const char *name, uint32_t *out_data);

/**
 * dpu_dts_parse_string - ops of parse string property
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @out_string: out data
 * @return 0 on success, -1 on failure
 */
int dpu_dts_parse_string(void *fdt, int32_t offset, const char *name, const char **out_string);

/**
 * dpu_dts_get_string_array_size - ops of get string property array size
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @return -1 on failure, others for success
 */
int dpu_dts_get_string_array_size(void *fdt, int32_t offset, const char *name);

/**
 * dpu_dts_parse_string_array - ops of parse string property array
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @out_strs: output array of string pointers.
 * @size: number of array elements to read.
 * @return -1 on failure, others for success.
 */
int dpu_dts_parse_string_array(void *fdt, int32_t offset,
		const char *name, const char **out_strs, size_t size);

/**
 * dpu_dts_read_bool - ops of read bool property
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @name: prop name
 * @return true if the property exists false otherwise
 */
bool dpu_dts_read_bool(void *fdt, int32_t offset, const char *name);

/**
 * dpu_dts_update_string_prop - ops of set string property
 *
 * @fdt: The fdt root node pointer
 * @offset: offset of parent node
 * @prop_name: prop name
 * @new_value: set new value
 * @return 0 on success, -1 on failure
 */
void dpu_dts_update_string_prop(void *fdt, int32_t offset, const char *prop_name, const char *new_value);

void dpu_dts_update_u32_prop(void *fdt, int32_t offset, const char *prop_name, const uint32_t new_value);

void dpu_dts_update_u32_array_prop(void *fdt, int32_t offset, const char *prop_name, const uint32_t *new_value, uint32_t len);

/**
 * dpu_dts_get_offset_by_phandle - ops of get node offset by phandle
 *
 * @fdt: The fdt root node pointer
 * @phandle: phandle of node
 * @return 0 on success, -1 on failure
 */
int dpu_dts_get_offset_by_phandle(void *fdt, uint32_t phandle);

/**
 * i2c_write - I2C write
 *
 * @bus_id: I2C bus id
 * @addr: I2C slave address
 * @reg: Slave register
 * @reg_len: Slave register length
 * @buf: Write buffer
 * @data_len: Write data length
 */
int i2c_write(uint32_t bus_id, uint16_t addr, uint32_t reg, uint32_t reg_len,
		uint8_t *buf, uint32_t data_len);

/**
 * i2c_read - I2C read
 *
 * @bus_id: I2C bus id
 * @addr: I2C slave address
 * @reg: Slave register
 * @reg_len: Slave register length
 * @buf: Read buffer
 * @data_len: Read data length
 */
int i2c_read(uint32_t bus_id, uint16_t addr, uint32_t reg, uint32_t reg_len,
		uint8_t *buf, uint32_t data_len);

#endif /* _OSAL_H_ */
