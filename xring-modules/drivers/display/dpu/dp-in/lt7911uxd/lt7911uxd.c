// SPDX-License-Identifier: GPL-2.0
/*
 * LT7911UXD DisplayPort Input Driver
 * Lontium Semiconductor Co., Ltd.
 *
 * This driver supports LT7911UXD and related chips for DisplayPort input
 * Chip Names: LT6711GXE, LT8711GXE, LT86121GXE, LT7911GXE, LT6911GXE, LT6911GXD
 */

#define pr_fmt(fmt) "dp-in: " fmt

#include "lt7911uxd.h"
#include "dpu_module_drv.h"
#include "mi_disp_feature.h"

char *ChipName = "lt7911uxd";
struct lt2204_stu *lt2204;
//static struct task_struct *kthread_obj;
bool hpd_status;
static int major;
static struct cdev chip_cdev;
static struct class *chip_class;
static const struct firmware *fw;
static u8 Fw_Crc_Value;
static u64 lt2204_version_value;
BLOCKING_NOTIFIER_HEAD(dp_in_notifier_list);

int WriteI2C_Byte(u8 addr, u8 val)
{
	int ret;

	if (!lt2204 || !READ_ONCE(lt2204->powered_on))
		return -ENODEV;

	ret = regmap_write(lt2204->chip_regmap, addr, val);
	if (ret < 0) {
		pr_err("I2C write failed: addr=0x%02x, reg=0x%02x, err=%d\n",
		       lt2204->trans_i2c->addr, addr, ret);
		return ret;
	}

	return 0;
}
EXPORT_SYMBOL(WriteI2C_Byte);

int ReadI2C_Byte(u8 addr)
{
	int ret;
	unsigned int val = 0;

	if (!lt2204 || !READ_ONCE(lt2204->powered_on))
		return -ENODEV;

	ret = regmap_read(lt2204->chip_regmap, addr, &val);
	if (ret < 0) {
		pr_err("I2C read failed: addr=0x%02x, reg=0x%02x, err=%d\n",
		       lt2204->trans_i2c->addr, addr, ret);
		return ret;
	}

	return (u8)val;
}
EXPORT_SYMBOL(ReadI2C_Byte);

unsigned int BitsReverse(u32 inVal, u8 bits)
{
	u32 outVal = 0;
	u8 i;

	for (i = 0; i < bits; i++) {
		if (inVal & (1 << i))
			outVal |= 1 << (bits - 1 - i);
	}

	return outVal;
}

unsigned int GetCRC(struct crc_info_type_s type, const u8 *buf, u64 bufLen)
{
	u8 width = type.Width;
	u32 poly = type.Poly;
	u32 crc = type.CrcInit;
	u32 xorout = type.XorOut;
	bool refin = type.RefIn;
	bool refout = type.RefOut;
	u8 n;
	u32 bits;
	u32 data;
	u8 i;

	n = (width < 8) ? 0 : (width - 8);
	crc = (width < 8) ? (crc << (8 - width)) : crc;
	bits = (width < 8) ? 0x80 : (1 << (width - 1));
	poly = (width < 8) ? (poly << (8 - width)) : poly;

	while (bufLen--) {
		data = *(buf++);
		if (refin == true)
			data = BitsReverse(data, 8);
		crc ^= (data << n);
		for (i = 0; i < 8; i++) {
			if (crc & bits)
				crc = (crc << 1) ^ poly;
			else
				crc = crc << 1;
		}
	}

	crc = (width < 8) ? (crc >> (8 - width)) : crc;
	if (refout == true)
		crc = BitsReverse(crc, width);
	crc ^= xorout;

	return (crc & ((2 << (width - 1)) - 1));
}

u8 calculate_crc(const u8 *upgradeData, u64 len)
{
	struct crc_info_type_s type = {
		.Width = 8,
		.Poly = 0x31,
		.CrcInit = 0,
		.XorOut = 0,
		.RefOut = false,
		.RefIn = false,
	};
	u64 crc_size = FW_BUFF_SIZE - 1;
	u8 default_val = 0xFF;

	type.CrcInit = GetCRC(type, upgradeData, len);

	crc_size -= len;

	while (crc_size--)
		type.CrcInit = GetCRC(type, &default_val, 1);

	return type.CrcInit;
}

static int LT2204_Power_On_locked(void)
{
	int ret;

	if (lt2204->power_1v1_gpio) {
		gpiod_set_value(lt2204->power_1v1_gpio, 1);
	} else {
		pr_err("power_1v1_gpio not available\n");
		return -ENODEV;
	}

	ret = regulator_set_voltage(lt2204->power_3v3_supply, 3300000, 3300000);
	if (ret < 0) {
		pr_err("Failed to set 3.3V regulator voltage: %d\n", ret);
		return ret;
	}
	ret = regulator_enable(lt2204->power_3v3_supply);
	if (ret < 0) {
		pr_err("Failed to enable 3.3V regulator: %d\n", ret);
		return ret;
	}

	if (lt2204->ls_en1_gpio) {
		gpiod_set_value(lt2204->ls_en1_gpio, 1);
		mdelay(5);
	} else {
		pr_err("ls_en1_gpio not available\n");
		return -ENODEV;
	}

	if (lt2204->ls_en2_gpio) {
		gpiod_set_value(lt2204->ls_en2_gpio, 1);
		mdelay(5);
	} else {
		pr_err("ls_en2_gpio not available\n");
		return -ENODEV;
	}

	msleep(30);
	if (lt2204->reset_gpio) {
		gpiod_set_value(lt2204->reset_gpio, 1);
		mdelay(5);
	} else {
		pr_err("reset_gpio not available\n");
		return -ENODEV;
	}

	WRITE_ONCE(lt2204->powered_on, true);
	pr_info("Power on success\n");
	return ret;
}

static int LT2204_Power_Off_locked(void)
{
	WRITE_ONCE(lt2204->powered_on, false);

	if (lt2204->power_1v1_gpio) {
		gpiod_set_value(lt2204->power_1v1_gpio, 0);
	} else {
		pr_err("power_1v1_gpio not available\n");
		return -ENODEV;
	}

	if (!regulator_disable(lt2204->power_3v3_supply)) {
		mdelay(1);
		pr_debug("3.3V regulator disabled\n");
	} else {
		pr_err("Failed to disable 3.3V regulator\n");
		return -EIO;
	}

	if (lt2204->ls_en1_gpio) {
		gpiod_set_value(lt2204->ls_en1_gpio, 0);
	} else {
		pr_err("ls_en1_gpio not available\n");
		return -ENODEV;
	}

	if (lt2204->ls_en2_gpio) {
		gpiod_set_value(lt2204->ls_en2_gpio, 0);
	} else {
		pr_err("ls_en2_gpio not available\n");
		return -ENODEV;
	}

	if (lt2204->reset_gpio) {
		gpiod_set_value(lt2204->reset_gpio, 0);
	} else {
		pr_err("reset_gpio not available\n");
		return -ENODEV;
	}

	pr_info("Power off success\n");
	return 0;
}

int LT2204_Reset(void)
{
	if (lt2204->reset_gpio) {
		gpiod_set_value(lt2204->reset_gpio, 0);
		usleep_range(5000, 5000+10);
		gpiod_set_value(lt2204->reset_gpio, 1);
		usleep_range(5000, 5000+10);
	} else {
		pr_err("reset_gpio not available\n");
		return -ENODEV;
	}
	return 0;
}

int LT2204_I2C_Enable(void)
{
	int ret;

	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0xee, 0x01);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_I2C_Disable(void)
{
	int ret;

	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0xee, 0x00);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Read_Version(u64 *version)
{
	int ret;
	int val;

	*version = 0;
	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0)
		return ret;

	val = ReadI2C_Byte(0xAD);
	if (val < 0)
		return val;
	*version = (*version << 8) | val;

	val = ReadI2C_Byte(0x80);
	if (val < 0)
		return val;
	*version = (*version << 8) | val;

	val = ReadI2C_Byte(0x81);
	if (val < 0)
		return val;
	*version = (*version << 8) | val;

	val = ReadI2C_Byte(0x82);
	if (val < 0)
		return val;
	*version = (*version << 8) | val;

	val = ReadI2C_Byte(0x83);
	if (val < 0)
		return val;
	*version = (*version << 8) | val;

	return 0;
}

int LT2204_Config_Parameters(void)
{
	int ret;

	ret = WriteI2C_Byte(0xFF, 0xE0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0xEE, 0x01);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5E, 0xC1);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x58, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x59, 0x50);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5A, 0x10);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5A, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x58, 0x21);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Wren(void)
{
	int ret;

	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x04);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x00);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Wrdi(void)
{
	int ret;

	ret = WriteI2C_Byte(0xFF, 0xE0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5A, 0x08);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5A, 0x00);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_I2C_To_Fifo(void)
{
	int ret;

	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x55, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5e, 0xc0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x20);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x58, 0x21);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_I2C_To_Sram(void)
{
	int ret;

	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x55, 0x80);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5e, 0xc0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x58, 0x21);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Sram_To_Flash(void)
{
	int ret;

	ret = WriteI2C_Byte(0x5A, 0x30);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5A, 0x00);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Flash_To_Fifo(u64 addr)
{
	int ret;

	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5e, 0x40);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x20);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5b, ((addr & 0xFF0000) >> 16));
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5c, ((addr & 0xFF00) >> 8));
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5d, (addr & 0xFF));
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x10);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x00);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Fifo_To_Flash(u64 addr)
{
	int ret;

	ret = WriteI2C_Byte(0x5b, ((addr & 0xFF0000) >> 16));
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5c, ((addr & 0xFF00) >> 8));
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5d, (addr & 0xFF));
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x10);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x00);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Load_Fw_To_Sram(void)
{
	int ret;

	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0xee, 0x01);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x68, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x69, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x6a, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x65, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x66, 0xff);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x67, 0xff);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x6b, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x6c, 0x00);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x60, 0x01);
	if (ret < 0)
		return ret;
	msleep(500);
	ret = WriteI2C_Byte(0x60, 0x00);
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Fifo_Reset(void)
{
	int ret;

	ret = WriteI2C_Byte(0xFF, 0xE1);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x03, 0x3F);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x03, 0xFF);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0xFF, 0xE0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x04);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5a, 0x00);
	if (ret < 0)
		return ret;
	return 0;
}

int Flash_ReadFlashStatusReg(u8 *status)
{
	int ret;
	int val;

	ret = WriteI2C_Byte(0xFF, 0xE1);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x03, 0x3F);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x03, 0xFF);
	if (ret < 0)
		return ret;

	ret = WriteI2C_Byte(0xFF, 0xE0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x5e, 0x40);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x56, 0x05);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x55, 0x25);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x55, 0x01);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x58, 0x21);
	if (ret < 0)
		return ret;

	val = ReadI2C_Byte(0x5f);
	if (val < 0)
		return val;
	*status = (u8)val;
	pr_debug("Flash status reg: 0x%x\n", *status);

	return 0;
}

int LT2204_Block_Erase(void)
{
	int ret;
	u32 i = 0;
	u8 ucFlashStatuss = 0;
	u8 ucBlockNum = 0x00;
	u32 ulFlashAddr = 0x00;

	for (ucBlockNum = 0; ucBlockNum < 2; ucBlockNum++) {
		ulFlashAddr = ucBlockNum * 0x008000;
		ret = WriteI2C_Byte(0x5A, 0x04);
		if (ret < 0)
			return ret;
		ret = WriteI2C_Byte(0x5A, 0x00);
		if (ret < 0)
			return ret;
		ret = WriteI2C_Byte(0x5B, ulFlashAddr >> 16);
		if (ret < 0)
			return ret;
		ret = WriteI2C_Byte(0x5C, ulFlashAddr >> 8);
		if (ret < 0)
			return ret;
		ret = WriteI2C_Byte(0x5D, ulFlashAddr);
		if (ret < 0)
			return ret;
		ret = WriteI2C_Byte(0x5A, 0x01);
		if (ret < 0)
			return ret;
		ret = WriteI2C_Byte(0x5A, 0x00);
		if (ret < 0)
			return ret;
		msleep(100);
		i = 0;
		while (1) {
			ret = Flash_ReadFlashStatusReg(&ucFlashStatuss);
			if (ret < 0)
				return ret;
			if ((ucFlashStatuss & 0x01) == 0)
				break;

			if (i > 50)
				break;
			i++;
			msleep(50);
		}
	}

	pr_info("Flash erase done\n");
	return 0;
}

int LT2204_Write_Data(const u8 *pfile, u64 filesize)
{
	int page = 0, num = 0, i = 0;
	int ret;

	page = (filesize % LT2204_SRAM_PAGE_SIZE) ?
		       ((filesize / LT2204_SRAM_PAGE_SIZE) + 1) :
		       (filesize / LT2204_SRAM_PAGE_SIZE);

	if (page * LT2204_SRAM_PAGE_SIZE > 64 * 1024) {
		pr_err("File size out of range\n");
		return -1;
	}

	pr_info("Writing to SRAM: %u pages, size=%llu bytes\n", page, filesize);

	for (num = 0; num < page; num++) {
		ret = LT2204_I2C_To_Sram();
		if (ret < 0)
			return ret;
		for (i = 0; i < LT2204_SRAM_PAGE_SIZE; i++) {
			if ((num * LT2204_SRAM_PAGE_SIZE + i) < filesize) {
				ret = WriteI2C_Byte(
					0x59,
					*(pfile +
					  (num * LT2204_SRAM_PAGE_SIZE + i)));
				if (ret < 0) {
					pr_err("Write failed at page %u, index %u\n",
					       num, i);
					return ret;
				}
			} else {
				ret = WriteI2C_Byte(0x59, 0xFF);
				if (ret < 0)
					return ret;
			}
		}
		ret = LT2204_Wren();
		if (ret < 0)
			return ret;
		ret = LT2204_Sram_To_Flash();
		if (ret < 0)
			return ret;
	}
	ret = LT2204_Wrdi();
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Write_CRC(u8 crc, u64 filesize, u64 addr)
{
	int ret;

	ret = LT2204_Wren();
	if (ret < 0)
		return ret;
	ret = LT2204_I2C_To_Fifo();
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0x59, crc);
	if (ret < 0)
		return ret;
	ret = LT2204_Fifo_To_Flash(addr);
	if (ret < 0)
		return ret;
	ret = LT2204_Wrdi();
	if (ret < 0)
		return ret;
	return 0;
}

int LT2204_Prepare_Firmware_Data(u64 *crc_val)
{
	int ret;
	*crc_val = 0;

	ret = request_firmware(&fw, FW_FILE, lt2204->dev);
	if (ret) {
		pr_err("Failed to load firmware: %d\n", ret);
		return ret;
	}

	pr_info("Firmware loaded, size: %zu bytes\n", fw->size);

	if (fw->size > FW_BUFF_SIZE - 1) {
		pr_err("Firmware size exceeds 64KB limit\n");
		release_firmware(fw);
		return -1;
	}

	Fw_Crc_Value = calculate_crc(fw->data, fw->size);
	pr_debug("Firmware CRC: 0x%02X\n", Fw_Crc_Value);
	*crc_val = ((*crc_val << 8) | Fw_Crc_Value); //CRC8
	*crc_val = ((*crc_val << 8) | fw->data[FW_VerAddr0]);
	*crc_val = ((*crc_val << 8) | fw->data[FW_VerAddr1]);
	*crc_val = ((*crc_val << 8) | fw->data[FW_VerAddr2]);
	*crc_val = ((*crc_val << 8) | fw->data[FW_VerAddr3]);

	return 0;
}

int LT2204_Firmware_Upgrade(const struct firmware *fw)
{
	int ret;

	if (!fw)
		return -EINVAL;

	ret = LT2204_Config_Parameters();
	if (ret < 0)
		return ret;
	ret = LT2204_Block_Erase();
	if (ret < 0)
		return ret;

	ret = LT2204_Write_Data(fw->data, fw->size);
	if (ret < 0) {
		pr_err("Failed to write firmware data: %d\n", ret);
		return ret;
	}

	ret = LT2204_Config_Parameters();
	if (ret < 0)
		return ret;
	ret = LT2204_Write_CRC(Fw_Crc_Value, 1, FW_BUFF_SIZE - 1);
	if (ret < 0) {
		pr_err("Failed to write CRC: %d\n", ret);
		return ret;
	}

	pr_info("Firmware write complete\n");
	return 0;
}

int LT2204_Upgrade_Result(u8 *crc_result)
{
	int ret;
	int val;

	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0)
		return ret;
	ret = WriteI2C_Byte(0xee, 0x01);
	if (ret < 0)
		return ret;
	val = ReadI2C_Byte(0x23);
	if (val < 0)
		return val;
	*crc_result = (u8)val;
	pr_debug("Upgrade CRC result: 0x%02X\n", *crc_result);
	return 0;
}

static void lt2204_notify_video_timing(const struct video_timing *timings)
{
	u64 val = 0;

	BUILD_BUG_ON(sizeof(*timings) > sizeof(val));
	memcpy(&val, timings, sizeof(*timings));
	mi_disp_feature_event_notify_by_type(0, MI_DISP_EVENT_DP_IN,
					     sizeof(*timings), val);
}

static void lt2204_video_ready_timeout_fn(struct work_struct *work)
{
	struct lt2204_stu *chip =
		container_of(work, struct lt2204_stu, video_ready_timeout_work.work);
	struct video_timing timings = { .status = BRIDGE_STATUS_TIMEOUT };
	int aux_status = -1;
	int rx_state = -1;
	int tx_state = -1;

	mutex_lock(&chip->ocm_lock);
	/* Re-check under lock: IRQ thread may have set video_ready between
	 * our wakeup and grabbing the lock; Deinit may have torn down state.
	 */
	if (chip->shutting_down || atomic_read(&chip->video_ready)) {
		mutex_unlock(&chip->ocm_lock);
		return;
	}

	if (READ_ONCE(chip->powered_on) &&
	    WriteI2C_Byte(0xff, 0xe0) == 0) {
		aux_status = ReadI2C_Byte(0xaa);
		rx_state = ReadI2C_Byte(0xae);
		tx_state = ReadI2C_Byte(0xaf);
	}

	pr_err("Video ready timeout (%d ms), power on may have failed, aux_status = 0x%02x, rx_state = 0x%02x, tx_state = 0x%02x\n",
	       VIDEO_READY_TIMEOUT_MS, aux_status, rx_state, tx_state);
	mutex_unlock(&chip->ocm_lock);

	lt2204_notify_video_timing(&timings);
}

/* Core firmware upgrade flow. Caller must hold ocm_lock and ensure the
 * chip is powered on. Returns 0 on success.
 */
static int lt2204_do_firmware_upgrade(const struct firmware *fw_arg,
				      u8 expected_crc)
{
	int ret;
	u8 upgrade_crc = 0;

	if (!fw_arg)
		return -EINVAL;

	ret = LT2204_I2C_Enable();
	if (ret < 0) {
		pr_err("I2C enable failed: %d\n", ret);
		return ret;
	}
	for (int i = 0; i < MAX_RETRIES; i++) {
		pr_info("Firmware upgrade attempt %d/%d\n", i + 1, MAX_RETRIES);
		ret = LT2204_Firmware_Upgrade(fw_arg);
		if (ret < 0) {
			pr_err("Upgrade failed\n");
			goto fail;
		}
		ret = LT2204_Load_Fw_To_Sram();
		if (ret < 0) {
			pr_err("Load firmware to SRAM failed: %d\n", ret);
			goto fail;
		}
		ret = LT2204_Upgrade_Result(&upgrade_crc);
		if (ret < 0) {
			pr_err("Get upgrade result failed: %d\n", ret);
			goto fail;
		}
		if (upgrade_crc == expected_crc)
			break;
	}
	if (upgrade_crc != expected_crc) {
		pr_err("Upgrade failed after %d attempts\n", MAX_RETRIES);
		ret = -EIO;
		goto fail;
	}
	ret = LT2204_Wrdi();
	if (ret < 0) {
		pr_err("Write disable failed: %d\n", ret);
		goto fail;
	}
	ret = LT2204_I2C_Disable();
	if (ret < 0)
		goto fail;
	ret = LT2204_Reset();
	if (ret < 0)
		return ret;
	msleep(200);
	pr_info("Firmware upgrade success\n");
	return 0;

fail:
	LT2204_I2C_Disable();
	LT2204_Reset();
	return ret;
}

static void lt2204_fw_upgrade_work_fn(struct work_struct *work)
{
	struct lt2204_stu *chip =
		container_of(work, struct lt2204_stu, fw_upgrade_work);
	int ret;

	mutex_lock(&chip->ocm_lock);

	if (chip->shutting_down)
		goto cleanup;

	ret = lt2204_do_firmware_upgrade(fw, Fw_Crc_Value);
	if (ret < 0)
		goto cleanup;

	ret = LT2204_Read_Version(&lt2204_version_value);
	if (ret < 0) {
		pr_err("Final read version failed: %d\n", ret);
		lt2204_version_value = 0;
		goto cleanup;
	}
	pr_info("Final version: 0x%016llx\n", lt2204_version_value);
	notify_dp_in_event(BridgeIC_EVENT_INIT_COMPLETE);
	atomic_set(&chip->video_ready, 0);
	if (!chip->shutting_down)
		schedule_delayed_work(&chip->video_ready_timeout_work,
				      msecs_to_jiffies(VIDEO_READY_TIMEOUT_MS));

cleanup:
	if (fw) {
		release_firmware(fw);
		fw = NULL;
	}
	mutex_unlock(&chip->ocm_lock);
}

/* Probe-time check: verify firmware version and refresh if mismatch,
 * then power off. Runs as the request_firmware_nowait() completion so it
 * tolerates rootfs/vendor partition not being mounted at probe time.
 */
static void lt2204_probe_check_cb(const struct firmware *fw_arg, void *context)
{
	struct lt2204_stu *chip = context;
	u64 ic_ver = 0, fw_ver = 0;
	int ret;

	if (!fw_arg) {
		if (READ_ONCE(chip->shutting_down))
			goto fail;
		if (chip->probe_fw_retry >= PROBE_FW_RETRY_MAX) {
			pr_err("Probe check: firmware request failed after %d retries\n",
			       PROBE_FW_RETRY_MAX);
			goto fail;
		}
		chip->probe_fw_retry++;
		pr_info("Probe check: firmware not ready, retry %d/%d\n",
			chip->probe_fw_retry, PROBE_FW_RETRY_MAX);
		schedule_delayed_work(&chip->probe_fw_retry_work,
				      msecs_to_jiffies(PROBE_FW_RETRY_INTERVAL_MS));
		return;
fail:
		complete(&chip->probe_check_done);
		return;
	}
	pr_info("Probe check: firmware loaded, size %zu bytes\n", fw_arg->size);

	mutex_lock(&chip->ocm_lock);

	if (fw_arg->size > FW_BUFF_SIZE - 1) {
		pr_err("Probe check: firmware size exceeds 64KB\n");
		goto out_unlock;
	}

	/* Mirror LT2204_Prepare_Firmware_Data: compute CRC + version key. */
	Fw_Crc_Value = calculate_crc(fw_arg->data, fw_arg->size);
	fw_ver = ((u64)Fw_Crc_Value << 32) |
		 ((u64)fw_arg->data[FW_VerAddr0] << 24) |
		 ((u64)fw_arg->data[FW_VerAddr1] << 16) |
		 ((u64)fw_arg->data[FW_VerAddr2] << 8) |
		 (u64)fw_arg->data[FW_VerAddr3];
	pr_info("Probe check: FW file version 0x%016llx\n", fw_ver);

	ret = LT2204_Power_On_locked();
	if (ret < 0) {
		pr_err("Probe check: power on failed: %d\n", ret);
		goto out_unlock;
	}
	ret = LT2204_Reset();
	if (ret < 0) {
		pr_err("Probe check: reset failed: %d\n", ret);
		goto out_poweroff;
	}
	msleep(200);

	ret = LT2204_Read_Version(&ic_ver);
	if (ret < 0) {
		pr_err("Probe check: read IC version failed: %d\n", ret);
		goto out_poweroff;
	}
	pr_info("Probe check: IC version 0x%016llx\n", ic_ver);

	if (ic_ver == fw_ver) {
		pr_info("Probe check: firmware up-to-date, no refresh\n");
	} else {
		pr_info("Probe check: version mismatch, refreshing firmware\n");
		ret = lt2204_do_firmware_upgrade(fw_arg, Fw_Crc_Value);
		if (ret < 0)
			pr_err("Probe check: firmware refresh failed: %d\n", ret);
		else
			pr_info("Probe check: firmware refreshed\n");
	}

out_poweroff:
	if (LT2204_Power_Off_locked() < 0)
		pr_err("Probe check: power off failed\n");
out_unlock:
	mutex_unlock(&chip->ocm_lock);
	release_firmware(fw_arg);
	complete(&chip->probe_check_done);
}

/* Re-issue the firmware request from a delayed work so the retry back-off
 * does not block the firmware loader workqueue.
 */
static void lt2204_probe_fw_retry_fn(struct work_struct *work)
{
	struct lt2204_stu *chip = container_of(to_delayed_work(work),
					       struct lt2204_stu,
					       probe_fw_retry_work);
	int ret;

	if (READ_ONCE(chip->shutting_down)) {
		complete(&chip->probe_check_done);
		return;
	}
	ret = request_firmware_nowait(THIS_MODULE, true, FW_FILE,
				      chip->dev, GFP_KERNEL, chip,
				      lt2204_probe_check_cb);
	if (ret) {
		pr_err("Probe check: failed to reschedule firmware request: %d\n",
		       ret);
		complete(&chip->probe_check_done);
	}
}

int LT2204_Init(void)
{
	int ret = 0;
	u64 Crc8_Version_I2C = 0;
	u64 Crc8_Version_FwBinFile = 0;

	mutex_lock(&lt2204->ocm_lock);

	if (READ_ONCE(lt2204->powered_on)) {
		mutex_unlock(&lt2204->ocm_lock);
		pr_info("Init: already powered on, skip\n");
		return 0;
	}

	WRITE_ONCE(lt2204->shutting_down, false);

	ret = LT2204_Power_On_locked();
	if (ret < 0) {
		pr_err("Power on failed: %d\n", ret);
		mutex_unlock(&lt2204->ocm_lock);
		return ret;
	}

	ret = LT2204_Reset();
	if (ret < 0) {
		pr_err("Reset failed: %d\n", ret);
		goto err_poweroff;
	}
	msleep(200);

	ret = LT2204_Read_Version(&Crc8_Version_I2C);
	if (ret < 0) {
		pr_err("Read IC version failed: %d\n", ret);
		goto err_poweroff;
	}
	pr_info("IC version: 0x%016llx\n", Crc8_Version_I2C);

	ret = LT2204_Prepare_Firmware_Data(&Crc8_Version_FwBinFile);
	if (ret < 0) {
		pr_err("Prepare firmware failed: %d\n", ret);
		goto err_poweroff;
	}
	pr_info("Firmware version: 0x%016llx\n", Crc8_Version_FwBinFile);

	if (Crc8_Version_I2C == Crc8_Version_FwBinFile) {
		ret = LT2204_Read_Version(&lt2204_version_value);
		if (ret < 0) {
			pr_err("Final read version failed: %d\n", ret);
			lt2204_version_value = 0;
			LT2204_Reset();
			goto err_poweroff;
		}
		pr_info("Final version: 0x%016llx\n", lt2204_version_value);
		notify_dp_in_event(BridgeIC_EVENT_INIT_COMPLETE);
		atomic_set(&lt2204->video_ready, 0);
		schedule_delayed_work(&lt2204->video_ready_timeout_work,
				      msecs_to_jiffies(VIDEO_READY_TIMEOUT_MS));
		if (fw) {
			release_firmware(fw);
			fw = NULL;
		}
	} else {
		schedule_work(&lt2204->fw_upgrade_work);
	}

	if (lt2204->irq > 0)
		enable_irq(lt2204->irq);
	mutex_unlock(&lt2204->ocm_lock);
	return 0;

err_poweroff:
	LT2204_Power_Off_locked();
	if (fw) {
		release_firmware(fw);
		fw = NULL;
	}
	mutex_unlock(&lt2204->ocm_lock);
	return ret;
}

int LT2204_Deinit(void)
{
	int ret;

	/* Mark shutdown so any work that has already passed cancel and is
	 * still in flight (or about to re-arm itself) bails out cleanly.
	 */
	mutex_lock(&lt2204->ocm_lock);
	WRITE_ONCE(lt2204->shutting_down, true);

	if (!READ_ONCE(lt2204->powered_on)) {
		mutex_unlock(&lt2204->ocm_lock);
		pr_info("Deinit: already off, skip\n");
		return 0;
	}
	mutex_unlock(&lt2204->ocm_lock);

	if (lt2204->irq > 0)
		disable_irq(lt2204->irq);

	/* Cancel without holding ocm_lock: workers acquire that lock, so
	 * cancel_*_sync() under it would deadlock. fw_upgrade_work may
	 * re-arm video_ready_timeout_work, so cancel it last.
	 */
	cancel_work_sync(&lt2204->fw_upgrade_work);
	cancel_delayed_work_sync(&lt2204->video_ready_timeout_work);

	mutex_lock(&lt2204->ocm_lock);
	usleep_range(5000, 5000+10);
	ret = LT2204_Power_Off_locked();
	if (ret < 0)
		pr_err("Power off failed: %d\n", ret);

	memset(&lt2204->video_timing, 0, sizeof(lt2204->video_timing));
	atomic_set(&lt2204->video_ready, 0);

	mutex_unlock(&lt2204->ocm_lock);
	pr_info("Deinit complete\n");
	return ret;
}

int LT2204_Check_Working_State(void)
{
	int ret;
	u64 current_version = 0;

	mutex_lock(&lt2204->ocm_lock);
	ret = LT2204_Read_Version(&current_version);
	mutex_unlock(&lt2204->ocm_lock);

	if (ret < 0) {
		pr_err("Failed to read current version: %d\n", ret);
		return ret;
	}

	if (current_version == lt2204_version_value) {
		pr_debug("Bridge chip working state normal: version=0x%016llx\n", current_version);
		return 0;
	}
	pr_err("Bridge chip working state abnormal: current=0x%016llx, expected=0x%016llx\n",
	       current_version, lt2204_version_value);
	return -EIO;
}

static int chip_open(struct inode *inode, struct file *filp)
{
	pr_info("dp_in Device opened\n");
	return 0;
}

static int chip_close(struct inode *node, struct file *file)
{
	pr_debug("dp_in Device closed\n");
	return 0;
}

static ssize_t chip_read(struct file *filp, char __user *buf, size_t cnt,
			 loff_t *offt)
{
	struct chip_control_args parameter;
	int ret;

	mutex_lock(&lt2204->ocm_lock);
	if (copy_from_user(&parameter, buf, sizeof(parameter))) {
		mutex_unlock(&lt2204->ocm_lock);
		return -EFAULT;
	}

	ret = ReadI2C_Byte(parameter.address);
	if (ret < 0) {
		mutex_unlock(&lt2204->ocm_lock);
		return ret;
	}
	parameter.value = (u8)ret;

	if (copy_to_user(buf, &parameter, sizeof(parameter))) {
		mutex_unlock(&lt2204->ocm_lock);
		return -EFAULT;
	}

	mutex_unlock(&lt2204->ocm_lock);

	return sizeof(parameter);
}

static ssize_t chip_write(struct file *filp, const char __user *buf, size_t cnt,
			  loff_t *offt)
{
	struct chip_control_args parameter;
	int ret;

	mutex_lock(&lt2204->ocm_lock);

	if (copy_from_user(&parameter, buf, sizeof(parameter))) {
		mutex_unlock(&lt2204->ocm_lock);
		return -EFAULT;
	}

	ret = WriteI2C_Byte(parameter.address, parameter.value);
	if (ret < 0) {
		mutex_unlock(&lt2204->ocm_lock);
		return ret;
	}

	mutex_unlock(&lt2204->ocm_lock);

	return sizeof(parameter);
}

static long chip_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	int ret;

	if (_IOC_TYPE(cmd) != LT7911_MAGIC) {
		pr_err("Invalid ioctl magic: 0x%x\n", _IOC_TYPE(cmd));
		return -ENOTTY;
	}

	switch (cmd) {
	case LT7911_POWER_ON:
		pr_info("Power ON via ioctl\n");
		ret = LT2204_Init();
		if (ret < 0) {
			pr_err("Init failed: %d\n", ret);
			return ret;
		}
		break;
	case LT7911_POWER_OFF:
		pr_info("Power OFF via ioctl\n");
		ret = LT2204_Deinit();
		if (ret < 0) {
			pr_err("Deinit failed: %d\n", ret);
			return ret;
		}
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static const struct file_operations chip_drv = {
	.owner = THIS_MODULE,
	.open = chip_open,
	.release = chip_close,
	.read = chip_read,
	.write = chip_write,
	.unlocked_ioctl = chip_ioctl,
};

static int chip_dev_init(void)
{
	int ret;
	dev_t devid;

	ret = alloc_chrdev_region(&devid, 0, 1, ChipName);
	if (ret < 0)
		return ret;

	major = MAJOR(devid);
	cdev_init(&chip_cdev, &chip_drv);
	ret = cdev_add(&chip_cdev, devid, 1);
	if (ret < 0) {
		pr_err("Failed to add character device: %d\n", ret);
		unregister_chrdev(major, ChipName);
		return ret;
	}
	chip_class = class_create("chip_class");
	if (IS_ERR(chip_class)) {
		unregister_chrdev(major, ChipName);
		return -1;
	}

	if (IS_ERR(device_create(chip_class, NULL, MKDEV(major, 0), NULL,
				 ChipName))) {
		class_destroy(chip_class);
		cdev_del(&chip_cdev);
		unregister_chrdev_region(devid, 1);
		return -1;
	}

	return 0;
}

static void chip_dev_exit(void)
{
	device_destroy(chip_class, MKDEV(major, 0));
	class_destroy(chip_class);
	cdev_del(&chip_cdev);
	unregister_chrdev_region(MKDEV(major, 0), 1);
}

int enable_video_stream(bool enable)
{
	int ret;

	mutex_lock(&lt2204->ocm_lock);
	ret = WriteI2C_Byte(0xff, 0xe0); //write bank to 0xE0
	if (ret < 0) {
		mutex_unlock(&lt2204->ocm_lock);
		return ret;
	}
	if (enable)
		ret = WriteI2C_Byte(0xb0, 0x01); //Enable MIPI Stream
	else
		ret = WriteI2C_Byte(0xb0, 0x00); //Disable MIPI Stream
	if (ret < 0) {
		mutex_unlock(&lt2204->ocm_lock);
		return ret;
	}
	msleep(50);
	pr_info("%s MIPI stream\n", enable ? "Enable" : "Disable");
	mutex_unlock(&lt2204->ocm_lock);
	return 0;
}

static bool LT2204_check_timings(struct video_timing *t1, struct video_timing *t2)
{
	if (t1->width == t2->width && t1->height == t2->height &&
	    t1->framerate == t2->framerate &&
	    t1->data_format == t2->data_format &&
	    t1->color_depth == t2->color_depth)
		return true;
	return false;
}

static int LT2204_get_source_timings(struct video_timing *timings)
{
	u32 hact, vact, htotal, vtotal;
	u32 pixel_clock, halt_pix_clk;
	u32 mid = (LT2204_FPS_LOW + LT2204_FPS_HIGH) / 2;
	int clk_h, clk_m, clk_l;
	int val_h, val_l;
	int mipi_format, color_depth;
	u64 byte_clk, mipi_clk, mipi_data_rate;
	int ret;

	memset(timings, 0, sizeof(struct video_timing));
	ret = WriteI2C_Byte(0xff, 0xe0); //write bank to 0xE0
	if (ret < 0)
		return ret;

	clk_h = ReadI2C_Byte(0x85); //PixelClock[23:16] KHZ
	if (clk_h < 0)
		return clk_h;
	clk_m = ReadI2C_Byte(0x86); //PixelClock[15:8] KHZ
	if (clk_m < 0)
		return clk_m;
	clk_l = ReadI2C_Byte(0x87); //PixelClock[7:0] KHZ
	if (clk_l < 0)
		return clk_l;
	halt_pix_clk = ((clk_h << 16) | (clk_m << 8) | clk_l);
	pixel_clock = halt_pix_clk * 1000;

	clk_h = ReadI2C_Byte(0x92); //ByteClock[23:16] KHZ
	if (clk_h < 0)
		return clk_h;
	clk_m = ReadI2C_Byte(0x93); //ByteClock [15:8] KHZ
	if (clk_m < 0)
		return clk_m;
	clk_l = ReadI2C_Byte(0x94); //ByteClock [7:0] KHZ
	if (clk_l < 0)
		return clk_l;
	byte_clk = ((u64)clk_h << 16 | (u64)clk_m << 8 | clk_l) * 1000;
	mipi_clk = byte_clk * 4;
	mipi_data_rate = byte_clk * 8;

	val_h = ReadI2C_Byte(0x88); //Htotal[15:8]
	if (val_h < 0)
		return val_h;
	val_l = ReadI2C_Byte(0x89); //Htotal[7:0]
	if (val_l < 0)
		return val_l;
	htotal = ((val_h << 8) | val_l);

	val_h = ReadI2C_Byte(0x8a); //Vtotal[15:8]
	if (val_h < 0)
		return val_h;
	val_l = ReadI2C_Byte(0x8b); //Vtotal[7:0]
	if (val_l < 0)
		return val_l;
	vtotal = (val_h << 8) | val_l;

	val_h = ReadI2C_Byte(0x8c); //Hactive[15:8]
	if (val_h < 0)
		return val_h;
	val_l = ReadI2C_Byte(0x8d); //Hactive[7:0]
	if (val_l < 0)
		return val_l;
	hact = ((val_h << 8) | val_l);

	val_h = ReadI2C_Byte(0x8e); //Vactive[15:8]
	if (val_h < 0)
		return val_h;
	val_l = ReadI2C_Byte(0x8f); //Vactive[7:0]
	if (val_l < 0)
		return val_l;
	vact = (val_h << 8) | val_l;

	mipi_format = ReadI2C_Byte(0xa1); //mipi format
	if (mipi_format < 0)
		return mipi_format;
	color_depth = ReadI2C_Byte(0x96); //color depth
	if (color_depth < 0)
		return color_depth;

	// lt7911uxd->nosignal = false;
	// lt7911uxd->is_audio_present = true;

	timings->width = hact;
	timings->height = vact;
	timings->data_format = mipi_format;
	timings->color_depth = color_depth;
	timings->framerate = DIV_ROUND_UP(pixel_clock, htotal * vtotal);
	if (timings->framerate)
		timings->framerate = (timings->framerate <= mid) ? LT2204_FPS_LOW : LT2204_FPS_HIGH;

	pr_debug("act:%dx%d, total:%dx%d, pixclk:%d, fps:%d\n", hact, vact,
		 htotal, vtotal, pixel_clock, timings->framerate);
	pr_debug("byte_clk:%llu, mipi_clk:%llu, mipi_data_rate:%llu\n",
		 byte_clk, mipi_clk, mipi_data_rate);

	if (timings->width == 0 || timings->height == 0 ||
	    timings->framerate == 0 || timings->data_format > 0x03 ||
	    timings->color_depth > 0x03) {
		pr_warn("Invalid timing format\n");
		return -1;
	}

	pr_info("Video: %dx%d@%dHz, MIPI format:0x%x, color depth:0x%x\n", hact,
		vact, timings->framerate, mipi_format, color_depth);
	return 0;
}

static bool lt2204_is_resolution_supported(u16 width, u16 height)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(lt2204_supported_resolutions); i++) {
		if (lt2204_supported_resolutions[i].width == width &&
		    lt2204_supported_resolutions[i].height == height)
			return true;
	}
	return false;
}

static int LT2204_check_format_change(void)
{
	struct video_timing timings;
	bool changed;
	bool video_ready = atomic_read(&lt2204->video_ready);

	if (LT2204_get_source_timings(&timings)) {
		pr_warn("Invalid input signal\n");
		return -EINVAL;
	}

	timings.status = BRIDGE_STATUS_NORMAL;
	if (!lt2204_is_resolution_supported(timings.width, timings.height))
		timings.status = BRIDGE_STATUS_TIMEOUT;

	changed = !LT2204_check_timings(&lt2204->video_timing, &timings);

	/* Notify on timing change, or unsupported while video is ready. */
	if (changed || (video_ready && timings.status == BRIDGE_STATUS_TIMEOUT)) {
		lt2204->video_timing = timings;
		pr_info("Format changed: %dx%d@%dHz, status=%u\n",
			timings.width, timings.height, timings.framerate, timings.status);
		lt2204_notify_video_timing(&timings);
		return 1;
	}
	pr_debug("Format unchanged\n");
	return 0;
}

static irqreturn_t lt2204_irq_thread_handler(int irq, void *dev_id)
{
	int intr_type;
	int ret;
	int fmt_check;
	int ecc_status;
	bool video_ready, audio_ready, prev_video_ready;

	if (!lt2204 || !READ_ONCE(lt2204->powered_on) || READ_ONCE(lt2204->shutting_down))
		return IRQ_NONE;

	msleep(50);

	ret = WriteI2C_Byte(0xff, 0xe0);
	if (ret < 0) {
		pr_err("IRQ: I2C write failed: %d\n", ret);
		return IRQ_NONE;
	}

	intr_type = ReadI2C_Byte(0x84);
	if (intr_type < 0) {
		pr_err("IRQ: Read intr_type failed: %d\n", intr_type);
		return IRQ_NONE;
	}

	ecc_status = ReadI2C_Byte(0x9a);
	if (ecc_status < 0)
		pr_warn("IRQ: Read ecc_status failed: %d\n", ecc_status);
	else
		pr_info("IRQ: intr_type=0x%02x ecc_status=0x%02x\n", intr_type, ecc_status);

	video_ready = intr_type & BIT(0);
	audio_ready = intr_type & BIT(1);
	prev_video_ready = atomic_read(&lt2204->video_ready);

	if (video_ready) {
		pr_info("IRQ: Video ready\n");
		atomic_set(&lt2204->video_ready, 1);
		cancel_delayed_work(&lt2204->video_ready_timeout_work);
	} else {
		atomic_set(&lt2204->video_ready, 0);
	}
	if (audio_ready)
		pr_debug("IRQ: Audio ready\n");
	if (intr_type & BIT(2))
		pr_debug("IRQ: HDR stream enabled\n");

	/* Notification policy:
	 *  - timing change always wins, reports NORMAL (0) or TIMEOUT for unsupported resolutions, regardless of video_ready
	 *  - else, video_ready 1->0 reports SOURCE_SLEEP (2)
	 *  - else, video_ready 0->1 reports SOURCE_WAKE (3)
	 *  - other transitions are logged only
	 */
	fmt_check = LT2204_check_format_change();
	if (fmt_check > 0) {
		pr_info("IRQ: timing changed, status=%u\n", lt2204->video_timing.status);
	} else {
		struct video_timing timings = {};

		if (fmt_check < 0)
			pr_info("IRQ: timing read invalid (intr_type=0x%02x)\n", intr_type);

		if (prev_video_ready && !video_ready) {
			enable_video_stream(false);
			timings.status = BRIDGE_STATUS_SOURCE_SLEEP;
			pr_info("IRQ: video_ready 1->0, status=SOURCE_SLEEP\n");
			lt2204_notify_video_timing(&timings);
		} else if (!prev_video_ready && video_ready) {
			timings = lt2204->video_timing;
			timings.status = BRIDGE_STATUS_SOURCE_WAKE;
			pr_info("IRQ: video_ready 0->1, status=SOURCE_WAKE, %dx%d@%dHz\n",
				timings.width, timings.height, timings.framerate);
			lt2204_notify_video_timing(&timings);
		}
	}

	return IRQ_HANDLED;
}

static const struct regmap_range chip_ranges[] = {
	{ .range_min = 0, .range_max = 0xffff },
};

static const struct regmap_access_table chip_table = {
	.yes_ranges = chip_ranges,
	.n_yes_ranges = ARRAY_SIZE(chip_ranges),
};

static const struct regmap_config chip_regmap_config = {
	.reg_bits = 8,
	.val_bits = 8,
	.volatile_table = &chip_table,
	.cache_type = REGCACHE_NONE,
};

static int chip_parse_dts(struct device *dev)
{
	// prase 1.1V(GPIO_180)
	lt2204->power_1v1_gpio = devm_gpiod_get_optional(
		dev, "dp_in_power_1v1_supply", GPIOD_OUT_LOW);
	if (IS_ERR(lt2204->power_1v1_gpio)) {
		pr_err("Failed to get 1.1V power GPIO\n");
		return PTR_ERR(lt2204->power_1v1_gpio);
	}

	// prase 3.3V regulator
	lt2204->power_3v3_supply = regulator_get(dev, DTS_DP_IN_REGULATER_3V3);
	if (IS_ERR(lt2204->power_3v3_supply)) {
		pr_err("Failed to get 3.3V power supply\n");
		return PTR_ERR(lt2204->power_3v3_supply);
	}

	// prase LS_EN1
	lt2204->ls_en1_gpio =
		devm_gpiod_get_optional(dev, "dp_in_ls_en_1", GPIOD_OUT_LOW);
	if (IS_ERR(lt2204->ls_en1_gpio)) {
		pr_err("Failed to get LS_EN1 GPIO\n");
		return PTR_ERR(lt2204->ls_en1_gpio);
	}

	// prase LS_EN2 GPIO (GPIO_161)
	lt2204->ls_en2_gpio =
		devm_gpiod_get_optional(dev, "dp_in_ls_en_2", GPIOD_OUT_LOW);
	if (IS_ERR(lt2204->ls_en2_gpio)) {
		pr_err("Failed to get LS_EN2 GPIO\n");
		return PTR_ERR(lt2204->ls_en2_gpio);
	}

	// reset GPIO (GPIO_187)
	lt2204->reset_gpio =
		devm_gpiod_get_optional(dev, "dp_in_reset", GPIOD_OUT_LOW);
	if (IS_ERR(lt2204->reset_gpio)) {
		pr_err("Failed to get reset GPIO\n");
		return PTR_ERR(lt2204->reset_gpio);
	}

	//interrupt GPIO
	lt2204->interrupt_gpio =
		devm_gpiod_get_optional(dev, "dp_in_interrupt", GPIOD_IN);
	if (IS_ERR(lt2204->interrupt_gpio)) {
		pr_err("Failed to get interrupt GPIO\n");
		return PTR_ERR(lt2204->interrupt_gpio);
	}

	return 0;
}

static int chip_probe(struct i2c_client *client)
{
	int status;

	chip_dev_init();
	pr_info("Probe enter\n");
	lt2204 = devm_kzalloc(&client->dev, sizeof(struct lt2204_stu), GFP_KERNEL);
	if (!lt2204) {
		pr_err("Failed to allocate memory\n");
		return -ENOMEM;
	}
	if (!i2c_check_functionality(client->adapter, I2C_FUNC_I2C)) {
		pr_err("I2C adapter doesn't support I2C_FUNC_I2C\n");
		return -EIO;
	}
	lt2204->trans_i2c = client;

	lt2204->dev = &client->dev;
	lt2204->chip_regmap = devm_regmap_init_i2c(client, &chip_regmap_config);
	if (IS_ERR(lt2204->chip_regmap)) {
		pr_err("Failed to initialize regmap\n");
		return PTR_ERR(lt2204->chip_regmap);
	}

	status = chip_parse_dts(lt2204->dev);
	if (status) {
		pr_err("Failed to parse device tree: %d\n", status);
		return status;
	}
	i2c_set_clientdata(client, lt2204);
	mutex_init(&lt2204->ocm_lock);
	init_completion(&lt2204->probe_check_done);
	INIT_WORK(&lt2204->fw_upgrade_work, lt2204_fw_upgrade_work_fn);
	INIT_DELAYED_WORK(&lt2204->video_ready_timeout_work,
			  lt2204_video_ready_timeout_fn);
	INIT_DELAYED_WORK(&lt2204->probe_fw_retry_work,
			  lt2204_probe_fw_retry_fn);

	if (lt2204->interrupt_gpio) {
		lt2204->irq = gpiod_to_irq(lt2204->interrupt_gpio);
		if (lt2204->irq < 0) {
			pr_err("Failed to get IRQ number\n");
			return lt2204->irq;
		}
		status = devm_request_threaded_irq(
			lt2204->dev, lt2204->irq, NULL,
			lt2204_irq_thread_handler,
			IRQF_TRIGGER_FALLING | IRQF_ONESHOT | IRQF_NO_AUTOEN,
			"lt2204_interrupt_irq", lt2204);
		if (status < 0) {
			pr_err("Failed to request IRQ: %d\n", status);
			return status;
		}
	} else {
		pr_warn("Interrupt GPIO not available\n");
	}

	status = request_firmware_nowait(THIS_MODULE, true, FW_FILE,
					 lt2204->dev, GFP_KERNEL, lt2204,
					 lt2204_probe_check_cb);
	if (status) {
		pr_err("Failed to schedule firmware request: %d\n", status);
		complete(&lt2204->probe_check_done);
		/* Not fatal: ioctl path will retry firmware load on power-on. */
	}

	pr_info("Probe success\n");
	return 0;
}

static void chip_remove(struct i2c_client *client)
{
	if (lt2204->irq > 0)
		disable_irq(lt2204->irq);
	mutex_lock(&lt2204->ocm_lock);
	WRITE_ONCE(lt2204->shutting_down, true);
	mutex_unlock(&lt2204->ocm_lock);
	/* Wait without a timeout: any outstanding firmware loader callback
	 * still holds a reference to this chip, and proceeding to free it
	 * before the callback fires would cause use-after-free. The retry
	 * cap ensures this completes within seconds.
	 */
	wait_for_completion(&lt2204->probe_check_done);
	cancel_delayed_work_sync(&lt2204->probe_fw_retry_work);
	cancel_work_sync(&lt2204->fw_upgrade_work);
	cancel_delayed_work_sync(&lt2204->video_ready_timeout_work);
	mutex_destroy(&lt2204->ocm_lock);
	chip_dev_exit();
	pr_info("Driver removed\n");
}

int register_dp_in_notifier(struct notifier_block *nb)
{
	return blocking_notifier_chain_register(&dp_in_notifier_list, nb);
}
EXPORT_SYMBOL(register_dp_in_notifier);

int unregister_dp_in_notifier(struct notifier_block *nb)
{
	return blocking_notifier_chain_unregister(&dp_in_notifier_list, nb);
}
EXPORT_SYMBOL(unregister_dp_in_notifier);

void notify_dp_in_event(unsigned long event)
{
	pr_debug("Notify event: %ld\n", event);
	blocking_notifier_call_chain(&dp_in_notifier_list, event, NULL);
}

static const struct of_device_id chip_id_table[] = {
	{ .compatible = "lontium,lt7911uxd" },
	{}
};
MODULE_DEVICE_TABLE(of, chip_id_table);

static struct i2c_driver chip_driver = {
	.driver = {
		.name = "lt2204",
		.of_match_table = chip_id_table,
	},
	.probe = chip_probe,
	.remove = chip_remove,
};

int lt7911uxd_driver_init(void)
{
	int ret;

	ret = i2c_add_driver(&chip_driver);
	if (ret != 0)
		pr_err("i2c add lt7911uxd_driver failed %d\n", ret);
	else
		pr_info("i2c add lt7911uxd_driver success, ret %d\n", ret);

	return ret;
}

void lt7911uxd_driver_exit(void)
{
	i2c_del_driver(&chip_driver);
}

MODULE_DESCRIPTION("LT7911UXD DisplayPort Input Driver");
MODULE_LICENSE("GPL");
MODULE_AUTHOR("zhaopeng16@xiaomi.com");
