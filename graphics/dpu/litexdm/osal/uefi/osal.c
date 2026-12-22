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

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/UefiLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <ApbGpio.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MiscIdLib.h>

#include <Library/UefiApplicationEntryPoint.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>

#include <Protocol/LoadedImage.h>
#include <Protocol/SerialIo.h>
#include <Protocol/DevicePathUtilities.h>

#include <Protocol/FdtProtocol.h>
#include <Library/UpdateDeviceTree.h>
#include <libfdt.h>

#include "XRRegulator.h"
#include "Clk.h"
#include "dpu_log.h"
#include "dpu_lcd_type.h"
#include "dpu_hw_init_module_ops.h"
#include "dpu_hw_tpc_module_ops.h"
#include "dpu_common_info.h"
#include "litexdm.h"
#include "Protocol/I2cProtocol.h"
#include <ApbGpio.h>
#include "Protocol/Ioc.h"
#include <Library/UefiBootServicesTableLib.h>
#include "PeriMediaDvfs.h"
#include "mipi_dsi_dev.h"
#include "dpu_mmu.h"
#include "dpu_flow_ctrl.h"
#include "pmic/pmic_regulator_def.h"

#define MAX_DTS_UPDATE_ITEM_NUM 10
static bool dts_debug_en;
static struct dts_update_info g_dts_update_info[MAX_DTS_UPDATE_ITEM_NUM] = {0};

struct Regulator *PanelRegulator[MAX_PMIC_REGL_ID + 1] = { 0 };

#define dpu_dts_debug(msg, ...) \
	do { \
		if (dts_debug_en) \
			DPU_DEBUG(msg, ##__VA_ARGS__);\
	} while (0)

void gpio_set_direction_output_value(GPIO_PINS gpio, int32_t value, uint32_t delay_ms)
{
	EFI_XR_APB_GPIO_PROTOCOL *GpioProtocol;

	if (gpio == 0)
		return;

	EFI_STATUS Status = gBS->LocateProtocol (
				&gEfiApbGpioProtocolGuid,
				NULL,
				(VOID **)&GpioProtocol);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Open protocol gEfiApbGpioProtocolGuid error\n");
		return;
	}

	GpioProtocol->GpioSetDirection(gpio, OUTPUT);
	GpioProtocol->GpioSetValue(gpio, value);
	DPU_DEBUG("Set GPIO %d Output value %d\n", gpio, value);

	dpu_mdelay(delay_ms);
}

void gpio_get_direction_input_value(GPIO_PINS gpio, int32_t *value)
{
	EFI_XR_APB_GPIO_PROTOCOL *GpioProtocol;

	EFI_STATUS Status = gBS->LocateProtocol (
				&gEfiApbGpioProtocolGuid,
				NULL,
				(VOID **)&GpioProtocol);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Open protocol gEfiApbGpioProtocolGuid error\n");
		return;
	}

	GpioProtocol->GpioSetDirection(gpio, INPUT);
	dpu_udelay(2000);
	GpioProtocol->GpioGetValue(gpio, (GPIO_PIN_VALUE *)value);
	DPU_DEBUG("Get GPIO %d input value: %d\n", gpio, *value);
}

void gpio_set_direction_input_value(GPIO_PINS gpio, int32_t value)
{
	EFI_XR_APB_GPIO_PROTOCOL *GpioProtocol;

	EFI_STATUS Status = gBS->LocateProtocol (
				&gEfiApbGpioProtocolGuid,
				NULL,
				(VOID **)&GpioProtocol);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Open protocol gEfiApbGpioProtocolGuid error\n");
		return;
	}

	GpioProtocol->GpioSetDirection(gpio, INPUT);
	dpu_udelay(2000);
	GpioProtocol->GpioSetValue(gpio, value);

	DPU_INFO("Get GPIO %d input value: %d\n", gpio, value);
}

int ldo_set_direction_output_value(uint32_t ldo_num, enum IO_OPS ops, uint32_t delay_ms)
{
	EFI_STATUS Status;
	static EFI_XR_REGULATOR_PROTOCOL *RegulatorProtocol = NULL;
	int Ret;

	Status = gBS->LocateProtocol(&gEfiXRRegulatorProtocolGuid, NULL,
			(void **)&RegulatorProtocol);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Failed to open gEfiXRRegulatorProtocolGuid\n");
		return -1;
	}

	if (!PanelRegulator[ldo_num]) {
		PanelRegulator[ldo_num] = RegulatorProtocol->XRRegulatorGet(ldo_num,
				REGULATOR_TYPE_PMIC);
		if (!PanelRegulator[ldo_num]) {
			DPU_ERROR("Failed to get regulator, ldo-%d\n", ldo_num);
			return -1;
		}
	}

	if (ops == PULL_DOWN) {
		Status = RegulatorProtocol->XRRegulatorDisable(PanelRegulator[ldo_num]);
		Ret = RegulatorProtocol->XRRegulatorIsEnabled(PanelRegulator[ldo_num]);
		DPU_DEBUG("XRRegulatorIsEnabled ret %d\n", Ret);
		RegulatorProtocol->XRRegulatorPut(PanelRegulator[ldo_num]);
		PanelRegulator[ldo_num] = NULL;
	} else {
		Status = RegulatorProtocol->XRRegulatorEnable(PanelRegulator[ldo_num]);
	}
	if (EFI_ERROR(Status)) {
		DPU_ERROR("%a regulator error, ldo-%d\n", ops ? "enable" : "disable", ldo_num);
		goto error;
	}

	dpu_mdelay(delay_ms);
	DPU_DEBUG("set LDO %d value %d\n", ldo_num, ops);
	return 0;

error:
	if (RegulatorProtocol->XRRegulatorIsEnabled(PanelRegulator[ldo_num])) {
		DPU_ERROR("Power Get failed(id=%d), Status:%d\n", ldo_num, Status);
		RegulatorProtocol->XRRegulatorPut(PanelRegulator[ldo_num]);
	}

	PanelRegulator[ldo_num] = NULL;
	return -1;
}

void dpu_mem_cpy(void *dst, const void *src, uint32_t size)
{
	CopyMem(dst, src, size);
}

void dpu_mem_set(void *buf,  uint32_t value, uint32_t size)
{
	SetMem(buf, size, value);
}

void *dpu_mem_alloc(uint32_t size)
{
	return AllocateZeroPool(size);
}

void *dpu_mem_realloc(uint32_t old_size, uint32_t new_size, void *old_ptr)
{
	return ReallocatePool(old_size, new_size, old_ptr);
}

void dpu_mem_free(void *ptr)
{
	if (ptr)
		FreePool(ptr);
}

void dpu_write_reg(const char *name, uint64_t addr, uint32_t value)
{
	*(volatile uint32_t *)addr = value;
	DPU_DEBUG("[W] name:%a addr:0x%x value:0x%x\n", name, addr, value);
}

void dpu_udelay(uint32_t us)
{
	if (us)
		gBS->Stall(us);
}

void dpu_usleep_range(uint32_t us, uint32_t us_max)
{
	gBS->Stall(us);
	if (us_max)
		gBS->Stall(us_max / 2);
}

void dpu_mdelay(uint32_t ms)
{
	dpu_udelay((uint64_t)1000 * ms);
}

void dpu_str_cpy(char* dest, const char* src, uint32_t max_len)
{
	AsciiStrCpyS(dest, max_len, src);
}

int32_t dpu_str_cmp(const char *str1, const char *str2)
{
	return AsciiStrCmp(str1, str2);
}

int32_t dpu_get_subnode_offset(void *fdt, int parent_offset, const char *name)
{
	int offset;

	if (!fdt || !name) {
		DPU_ERROR("can not get fdt address\n");
		return -1;
	}

	offset = fdt_subnode_offset(fdt, parent_offset, name);
	return offset;
}

int32_t dpu_get_fdt_offset(void *fdt, const char *path)
{
	int32_t offset;

	if (!fdt || !path) {
		DPU_ERROR("can not get fdt address\n");
		return -1;
	}

	offset = fdt_path_offset(fdt, path);

	return offset;
}

void *dpu_get_fdt(void)
{
	STATIC EFI_FDT_PROTOCOL *fdt_protocol;
	uint32_t ret = 0;

	ret = gBS->LocateProtocol(&gEfiFdtDxeProtocolGuid, NULL,
			(VOID **)&fdt_protocol);
	if (EFI_ERROR(ret) || fdt_protocol == NULL) {
		DPU_ERROR("can not open Fdt protocal\n");
		return NULL;
	}

	return fdt_protocol->GetDtbAddr();
}

int32_t dpu_str_n_cmp(const char *str1, const char *str2, uint32_t length)
{
	return AsciiStrnCmp(str1, str2, length);
}

bool is_o3_udp_phone(void)
{
	int32_t offset;
	void *fdt;

	fdt = dpu_get_fdt();
	offset = dpu_get_fdt_offset(fdt, DPU_DTS_PATH);
	if (offset < 0) {
		DPU_ERROR("get dpu root fdt failed!\n");
		return false;
	}

	return dpu_dts_read_bool(fdt, offset, "is_o3_udp_phone");
}

int is_fake_panel_sec_enabled(void)
{
	void *fdt;
	int32_t offset;
	const char *status;
	int ret;

	fdt = dpu_get_fdt();
	if (!fdt)
		return 0;

	offset = dpu_get_fdt_offset(fdt, "/" FAKE_PANEL_SEC_NAME);
	if (offset < 0)
		return 0;

	ret = dpu_dts_parse_string(fdt, offset, "status", &status);
	if (!ret && !dpu_str_cmp(status, "okay"))
		return 1;

	return 0;
}

bool dpu_check_existence(void)
{
	const char *prop_val;
	int32_t prop_len;
	int32_t offset;
	uint32_t board_id;
	void *fdt;

	board_id = GetChipId();
	if (board_id == 0x8830f504 || board_id == 0x8830f512 ||
		board_id == 0x8830f513 || board_id == 0x8830f514 || board_id == 0x8830f515) {
		DPU_INFO("board_id:0x%x, not support\n", board_id);
		return false;
	}

	fdt = dpu_get_fdt();
	if (!fdt) {
		DPU_ERROR("fdt is NULL\n");
		return false;
	}
	offset = dpu_get_fdt_offset(fdt, DPU_DTS_PATH);
	if (offset < 0) {
		DPU_ERROR("get dpu support fdt offset failed!\n");
		return false;
	}

	prop_val = fdt_getprop(fdt, offset, "status", &prop_len);
	if (prop_val != NULL) {
		return (dpu_str_n_cmp(prop_val, "okay", strlen(prop_val)) == 0);
	}

	return false;
}

int32_t ilog2(int64_t gray)
{
	DPU_INFO("nothing to do\n");

	return 0;
}

int dpu_dts_parse_u8(void *fdt, int32_t offset, const char *name, uint8_t *out_data)
{
	int32_t prop_len;
	const uint8_t *val;

	val = fdt_getprop(fdt, offset, name, &prop_len);
	if ((val == NULL) || (prop_len < 0)) {
		DPU_ERROR("fdt_getprop parse %a failed\n", name);
		return -1;
	}

	*out_data = *val;
	dpu_dts_debug("prop:%a value:%u\n", name, *out_data);
	return 0;
}

int dpu_dts_get_u8_array_size(void *fdt, int32_t offset, const char *name)
{
	int32_t prop_len;
	const uint8_t *val;

	val = fdt_getprop(fdt, offset, name, &prop_len);
	if ((val == NULL) || (prop_len < 0)) {
		DPU_DEBUG("fdt_getprop parse %a failed\n", name);
		return -1;
	}

	return prop_len / sizeof(uint8_t);
}

int dpu_dts_parse_u8_array(void *fdt, int32_t offset, const char *name, uint8_t *out_data)
{
	int32_t prop_len;
	const uint8_t *val;
	int i;

	val = fdt_getprop(fdt, offset, name, &prop_len);
	if ((val == NULL) || (prop_len < 0)) {
		DPU_DEBUG("fdt_getprop parse %a failed\n", name);
		return -1;
	}

	uint32_t count = prop_len / sizeof(uint8_t);
	dpu_dts_debug("prop:%a count:%u\n", name, count);
	for (i = 0; i < count; i++) {
		out_data[i] = ((uint8_t *)val)[i];
		dpu_dts_debug("prop:%a idx:%u value:%u\n", name, i, out_data[i]);
	}

	return 0;
}

int dpu_dts_parse_u32(void *fdt, int32_t offset, const char *name, uint32_t *out_data)
{
	int32_t prop_len;
	const fdt32_t *val;

	val = fdt_getprop(fdt, offset, name, &prop_len);
	if ((val == NULL) || (prop_len < 0)) {
		DPU_DEBUG("fdt_getprop parse %a failed\n", name);
		return -1;
	}

	*out_data = fdt32_to_cpu (*val);
	dpu_dts_debug("prop:%a value:%u\n", name, *out_data);
	return 0;
}

int dpu_dts_get_u32_array_size(void *fdt, int32_t offset, const char *name)
{
	int32_t prop_len;
	const fdt32_t *val;

	val = fdt_getprop(fdt, offset, name, &prop_len);
	if ((val == NULL) || (prop_len < 0)) {
		DPU_DEBUG("fdt_getprop parse %a failed\n", name);
		return -1;
	}

	return prop_len / sizeof(uint32_t);
}

int dpu_dts_parse_u32_index(void *fdt, int32_t offset, const char *name, uint32_t index, uint32_t *out_data)
{
	int32_t prop_len;
	const fdt32_t *val;

	val = fdt_getprop(fdt, offset, name, &prop_len);
	if ((val == NULL) || (prop_len < 0)) {
		DPU_ERROR("fdt_getprop parse %a failed\n", name);
		return -1;
	}

	uint32_t count = prop_len / sizeof(uint32_t);

	if (index >= count) {
		DPU_ERROR("error index\n");
		return -1;
	}

	*out_data = fdt32_to_cpu(((uint32_t *)val)[index]);
	dpu_dts_debug("prop:%a value:%u\n", name, *out_data);

	return 0;
}

int dpu_dts_parse_u32_array(void *fdt, int32_t offset, const char *name, uint32_t *out_data)
{
	int32_t prop_len;
	const fdt32_t *val;
	int i;

	val = fdt_getprop(fdt, offset, name, &prop_len);
	if ((val == NULL) || (prop_len < 0)) {
		DPU_DEBUG("fdt_getprop parse %a failed\n", name);
		return -1;
	}

	uint32_t count = prop_len / sizeof(uint32_t);
	for (i = 0; i < count; i++) {
		out_data[i] = fdt32_to_cpu(((uint32_t *)val)[i]);
		dpu_dts_debug("prop:%a idx:%u value:%u\n", name, i, out_data[i]);
	}

	return 0;
}

int dpu_dts_get_string_array_size(void *fdt, int32_t offset, const char *name)
{
	int32_t prop_len;
	const void *prop;
	const char *p;
	int string_count = 0;

	prop = fdt_getprop(fdt, offset, name, &prop_len);
	if ((prop == NULL) || (prop_len < 0)) {
		DPU_ERROR("fdt_getprop failed\n");
		return -1;
	}

	p = prop;
	while (prop_len > 0) {
		const char *next_string = memchr(p, '\0', prop_len);
		if (!next_string) {
			DPU_ERROR("Error: Malformed string property '%a'.\n", name);
			return -1;
		}

		string_count++;
		prop_len -= (next_string - p) + 1;
		p = next_string + 1;
	}

	return string_count;
}

int dpu_dts_parse_string_array(void *fdt, int32_t offset,
		const char *name, const char **out_strs, size_t size)
{
	int32_t prop_len;
	const void *prop;
	const char *p, *end;
	int i = 0, l = 0;

	if (!out_strs) {
		DPU_ERROR("get invalid parameter\n");
		return -1;
	}
	prop = fdt_getprop(fdt, offset, name, &prop_len);
	if ((prop == NULL) || (prop_len < 0)) {
		DPU_ERROR("fdt_getprop failed\n");
		return -1;
	}

	p = prop;
	end = p + prop_len;
	for (i = 0; p < end && i < size; i++, p += l) {
		const char *next_string = memchr(p, '\0', prop_len);
		if (!next_string) {
			DPU_ERROR("Error: Malformed string property '%a'.\n", name);
			return -1;
		}

		l = (next_string - p) + 1;
		*out_strs++ = p;
	}

	return i <= 0 ? -1 : i;
}

int dpu_dts_parse_string(void *fdt, int32_t offset, const char *name, const char **out_string)
{
	int32_t prop_len;
	const char *str;

	str = fdt_getprop(fdt, offset, name, &prop_len);
	if ((str == NULL) || (prop_len < 0)) {
		DPU_DEBUG("fdt_getprop parse %a failed\n", name);
		return -1;
	}

	*out_string = str;
	dpu_dts_debug("prop:%a value:%a\n", name, *out_string);
	return 0;
}

bool dpu_dts_read_bool(void *fdt, int32_t offset, const char *name)
{
	int32_t prop_len;
	const char *prop;

	prop = fdt_getprop(fdt, offset, name, &prop_len);
	return prop ? true : false;
}

int dpu_dts_get_offset_by_phandle(void *fdt, uint32_t phandle)
{
	int offset;

	offset = fdt_node_offset_by_phandle(fdt, phandle);
	if (offset <= 0) {
		DPU_DEBUG("get offset failed\n");
		return -1;
	}
	return offset;
}

void dpu_dts_update_string_prop(void *fdt, int32_t offset, const char *prop_name, const char *new_value)
{
	struct fdt_property *blob;
	int32_t prop_len;
	int ret;

	blob = fdt_get_property_w(fdt, offset, prop_name, &prop_len);
	if (blob) {
		ret = fdt_setprop(fdt, offset, prop_name, new_value, strlen(new_value) + 1);
		if (ret) {
			DPU_ERROR("ERROR:fdt_setprop(): %a\n", fdt_strerror(ret));
		} else {
			DPU_DEBUG("update %a as %a\n", prop_name, new_value);
		}
	} else {
		DPU_WARN("get null blob for prop:%a, new_value:%a\n", prop_name, new_value);
	}
}

void dpu_dts_update_u32_prop(void *fdt, int32_t offset, const char *prop_name, const uint32_t new_value)
{
	struct fdt_property *blob;
	int32_t prop_len;
	uint32_t value;
	int ret;

	value = fdt32_to_cpu(new_value);
	blob = fdt_get_property_w(fdt, offset, prop_name, &prop_len);
	if (blob) {
		ret = fdt_setprop(fdt, offset, prop_name, (VOID *)&value, sizeof(UINT32));
		if (ret) {
			DPU_ERROR("ERROR:fdt_setprop(): %a\n", fdt_strerror(ret));
		} else {
			DPU_INFO("update %a as %u, size:%u\n", prop_name, value, sizeof(value));
		}
	} else {
		DPU_WARN("get null blob for prop:%a, value:%u, new_value:%u, size:%u\n", prop_name, value, new_value);
	}
}

void dpu_dts_update_u32_array_prop(void *fdt, int32_t offset, const char *prop_name, const uint32_t *new_value, uint32_t len)
{
	struct fdt_property *blob;
	int32_t prop_len;
	uint32_t *u32_array;
	int ret, i;

	u32_array = dpu_mem_alloc(len * sizeof(uint32_t));
	if (!u32_array)
		return;

	for(i=0; i<len; i++)
		*(u32_array+i) = fdt32_to_cpu(*(new_value+i));

	blob = fdt_get_property_w(fdt, offset, prop_name, &prop_len);
	if (blob) {
		ret = fdt_setprop(fdt, offset, prop_name, (VOID *)u32_array, sizeof(UINT32)*len);
		if (ret) {
			DPU_ERROR("ERROR:fdt_setprop(): %a\n", fdt_strerror(ret));
		} else {
			DPU_INFO("update %a size:%u\n", prop_name, prop_len);
		}
	} else {
		DPU_WARN("get null blob for prop:%a\n", prop_name);
	}

	dpu_mem_free((void *)u32_array);
}

void dpu_save_update_dts_string(const char *path, const char *prop_name, const char *new_str)
{
	int32_t i;

	for (i = 0; i < MAX_DTS_UPDATE_ITEM_NUM; i++) {
		if (g_dts_update_info[i].node_path[0] == '\0') {
			dpu_str_cpy(g_dts_update_info[i].node_path, path, MAX_NAME_LEN);
			g_dts_update_info[i].node_path[MAX_NAME_LEN - 1] = '\0';

			dpu_str_cpy(g_dts_update_info[i].prop_name, prop_name, MAX_NAME_LEN);
			g_dts_update_info[i].prop_name[MAX_NAME_LEN - 1] = '\0';

			dpu_str_cpy(g_dts_update_info[i].new_string, new_str, MAX_NAME_LEN);
			g_dts_update_info[i].new_string[MAX_NAME_LEN - 1] = '\0';

			g_dts_update_info[i].type = PROP_STRING;

			return;
		}
	}
	DPU_WARN("no enough item to update prop %a", prop_name);
}

void dpu_save_update_dts_u32_val(const char *path, const char *prop_name, uint32_t new_val)
{
	int32_t i;

	for (i = 0; i < MAX_DTS_UPDATE_ITEM_NUM; i++) {
		if (g_dts_update_info[i].node_path[0] == '\0') {
			dpu_str_cpy(g_dts_update_info[i].node_path, path, MAX_NAME_LEN);
			g_dts_update_info[i].node_path[MAX_NAME_LEN - 1] = '\0';

			dpu_str_cpy(g_dts_update_info[i].prop_name, prop_name, MAX_NAME_LEN);
			g_dts_update_info[i].prop_name[MAX_NAME_LEN - 1] = '\0';

			g_dts_update_info[i].new_val = new_val;
			g_dts_update_info[i].type = PROP_VAL;

			return;
		}
	}
	DPU_WARN("no enough item to update prop %a", prop_name);
}

void dpu_save_update_dts_u32_array(const char *path, const char *prop_name, const uint32_t *array, uint32_t len)
{
	int32_t i;
	uint32_t copy_len = len > 8 ? 8 : len;

	for (i = 0; i < MAX_DTS_UPDATE_ITEM_NUM; i++) {
		if (g_dts_update_info[i].node_path[0] == '\0') {
			dpu_str_cpy(g_dts_update_info[i].node_path, path, MAX_NAME_LEN);
			g_dts_update_info[i].node_path[MAX_NAME_LEN - 1] = '\0';

			dpu_str_cpy(g_dts_update_info[i].prop_name, prop_name, MAX_NAME_LEN);
			g_dts_update_info[i].prop_name[MAX_NAME_LEN - 1] = '\0';

			memcpy(g_dts_update_info[i].new_array, array, copy_len * sizeof(uint32_t));
			g_dts_update_info[i].array_len = copy_len;
			g_dts_update_info[i].type = PROP_U32_ARRAY;

			return;
		}
	}
	DPU_WARN("no enough item to update prop %a", prop_name);
}

void dpu_update_dts_info(void *fdt)
{
	int32_t offset;
	int i;

	if (!fdt) {
		fdt = dpu_get_fdt();
		DPU_DEBUG("get own fdt\n");
	}

	for (i = 0; i < MAX_DTS_UPDATE_ITEM_NUM; i++) {
		if (g_dts_update_info[i].node_path[0] == '\0') {
			continue;
		}

		offset = dpu_get_fdt_offset(fdt, g_dts_update_info[i].node_path);
		if (offset < 0) {
			DPU_ERROR("get %a fdt offset failed\n", g_dts_update_info[i].node_path);
			continue;
		}

		switch (g_dts_update_info[i].type) {
		case PROP_STRING:
			DPU_INFO("update path %a, prop %a, str %a\n", g_dts_update_info[i].node_path,
				g_dts_update_info[i].prop_name, g_dts_update_info[i].new_string);

			dpu_dts_update_string_prop(fdt, offset, g_dts_update_info[i].prop_name, g_dts_update_info[i].new_string);
			break;
		case PROP_VAL:
			dpu_dts_update_u32_prop(fdt, offset, g_dts_update_info[i].prop_name, g_dts_update_info[i].new_val);
			break;
		case PROP_U32_ARRAY:
			dpu_dts_update_u32_array_prop(fdt, offset, g_dts_update_info[i].prop_name,
				g_dts_update_info[i].new_array, g_dts_update_info[i].array_len);
			break;
		default:
			DPU_ERROR("unsupport type\n");
			break;
		}
	}
}

int i2c_write(uint32_t bus_id, uint16_t addr, uint32_t reg, uint32_t reg_len,
		uint8_t *buf, uint32_t data_len)
{
	EFI_I2C_PROTOCOL *i2c = NULL;
	EFI_STATUS status;
	int index;

	status = gBS->LocateProtocol(&gEfiI2cMasterProtocolGuid, NULL,
		(VOID **)&i2c);
	if (EFI_ERROR (status) || !i2c) {
		DEBUG((DEBUG_ERROR, "Open i2c protocol failed\n"));
		return -1;
	}

	status = i2c->Write(i2c, bus_id, addr, reg, reg_len, buf, data_len);
	if (EFI_ERROR(status)) {
		DPU_ERROR("i2c write failed, bus_id:%d addr:0x%x reg:0x%x, status:%d\n",
			bus_id, addr, reg, (int)status);
		return -1;
	}

	for (index = 0; index < data_len; index++)
		DPU_DEBUG("i2c write, bus_id: %d reg:0x%X, buf[%d]:0x%x\n",
			bus_id, reg, index, buf[index]);

	return 0;
}

int i2c_read(uint32_t bus_id, uint16_t addr, uint32_t reg, uint32_t reg_len,
		uint8_t *buf, uint32_t data_len)
{
	EFI_I2C_PROTOCOL *i2c = NULL;
	EFI_STATUS status;
	int index;

	status = gBS->LocateProtocol(&gEfiI2cMasterProtocolGuid, NULL,
		(VOID **)&i2c);
	if (EFI_ERROR (status) || !i2c) {
		DEBUG((DEBUG_ERROR, "Open i2c protocol failed\n"));
		return -1;
	}

	status = i2c->Read(i2c, bus_id, addr, reg, reg_len, buf, data_len);
	if (EFI_ERROR(status)) {
		DPU_ERROR("i2c read failed, bus_id:%d addr:0x%x reg:0x%x, status:%d\n",
			bus_id, addr, reg, (int)status);
		return -1;
	}

	for (index = 0; index < data_len; index++)
		DPU_DEBUG("i2c read, bus_id:%d reg:0x%X, buf[%d]:0x%x\n",
			bus_id, reg, index, buf[index]);

	return 0;
}

int gpio_pull_status_set(uint32_t gpio_id, uint8_t pull_status)
{
	EFI_XR_IOC_PROTOCOL *IocProtocol;
	EFI_STATUS Status;

	Status = gBS->LocateProtocol(&gEfiIocProtocolGuid, NULL,
                      (VOID **)&IocProtocol);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("failed to locate IOC protocol, status:%d\n", Status);
		return -1;
	}

	Status = IocProtocol->IocSetPull(gpio_id, pull_status);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("set gpio %d pull down error, status:%d\n",
				gpio_id, Status);
		return -1;
	}

	return 0;
}

int gpio_func_set(uint32_t gpio_id, uint32_t func_id)
{
	EFI_XR_IOC_PROTOCOL *IocProtocol;
	EFI_STATUS Status;


	Status = gBS->LocateProtocol(&gEfiIocProtocolGuid, NULL,
                      (VOID **)&IocProtocol);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("failed to locate IOC protocol, status:%d\n", Status);
		return -1;
	}

	Status = IocProtocol->IocSetFunc(gpio_id, func_id);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("set gpio %d as func %d error, status:%d\n",
				gpio_id, func_id, Status);
		return -1;
	}

	return 0;
}

int gpio_ioc_prepare(uint32_t gpio_id, uint32_t func_id, uint8_t pull_status)
{
	EFI_XR_IOC_PROTOCOL *IocProtocol;
	EFI_STATUS Status;


	Status = gBS->LocateProtocol(&gEfiIocProtocolGuid, NULL,
                      (VOID **)&IocProtocol);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("failed to locate IOC protocol, status:%d\n", Status);
		return -1;
	}

	Status = IocProtocol->IocSetPull(gpio_id, pull_status);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("set gpio %d pull down error, status:%d\n",
				gpio_id, Status);
		return -1;
	}

	Status = IocProtocol->IocSetFunc(gpio_id, func_id);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("set gpio %d as func %d error, status:%d\n",
				gpio_id, func_id, Status);
		return -1;
	}

	return 0;
}
