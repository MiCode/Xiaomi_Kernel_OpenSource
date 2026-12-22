/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _HAPTIC_HV_H_
#define _HAPTIC_HV_H_

#include <linux/i2c.h>
#include <linux/delay.h>
#include <linux/vmalloc.h>
#include <linux/workqueue.h>
#include <linux/hrtimer.h>
#include <linux/mutex.h>
#include <linux/input.h>
#include <linux/version.h>
#include <sound/soc.h>
#include <sound/pcm_params.h>

/*********************************************************
 *
 * Haptic_HV CHIPID
 *
 *********************************************************/
#define AW_REG_CHIPID				(0x00) /* AW869X/XX */
#define AW_REG_CHIPIDH				(0x57) /* AW8671X/AW8692X/AW8693X */
#define AW_REG_CHIPIDL				(0x58) /* AW8671X/AW8692X/AW8693X */
#define AW8695_CHIPID				(0x95)
#define AW8697_CHIPID				(0x97)
#define AW86905_CHIPID				(0x05)
#define AW86907_CHIPID				(0x04)
#define AW86915_CHIPID				(0x07)
#define AW86917_CHIPID				(0x06)
#define AW86715_CHIPID				(0x7150)
#define AW86716_CHIPID				(0x7170)
#define AW86717_CHIPID				(0x7171)
#define AW86718_CHIPID				(0x7180)
#define AW86727_CHIPID				(0x7270)
#define AW86728_CHIPID				(0x7280)
#define AW86925_CHIPID				(0x9250)
#define AW86926_CHIPID				(0x9260)
#define AW86927_CHIPID				(0x9270)
#define AW86928_CHIPID				(0x9280)
#define AW86936_CHIPID				(0x9360)
#define AW86937_CHIPID				(0x9370)
#define AW86938_CHIPID				(0x9380)
#define AW86937S_CHIPID				(0x9371)
#define AW86938S_CHIPID				(0x9381)

/*********************************************************
 *
 * Marco
 *
 *********************************************************/
#define AW_I2C_NAME				"haptic_hv"
#define AW_I2C_RETRIES				(5)
#define AW_I2C_RETRY_DELAY			(2)
#define AW_READ_CHIPID_RETRIES			(5)
#define AW_SEQUENCER_SIZE			(8)
#define AW_I2C_READ_MSG_NUM			(2)
#define AW_I2C_BYTE_ONE				(1)
#define AW_I2C_BYTE_TWO				(2)
#define AW_I2C_BYTE_THREE			(3)
#define AW_I2C_BYTE_FOUR			(4)
#define AW_I2C_BYTE_FIVE			(5)
#define AW_I2C_BYTE_SIX				(6)
#define AW_I2C_BYTE_SEVEN			(7)
#define AW_I2C_BYTE_EIGHT			(8)

#define AW_SEQUENCER_LOOP_SIZE			(4)
#define AW_RAM_GET_F0_SEQ			(5)
#define AW_RTP_NAME_MAX				(64)
#define AW_PM_QOS_VALUE_VB			(400)
#define AW_DRV2_LVL_MAX				(0x7F)
#define AW_VBAT_REFER				(4200)
#define AW_CONT_F0_VBAT_REFER			(4000)
#define AW_VBAT_MIN				(3000)
#define AW_VBAT_MAX				(4500)
#define AW_RAM_WORK_DELAY_INTERVAL		(8000)
#define AW_OSC_TRIM_PARAM			(50)
#define AW_OSC_CALI_ACCURACY			(24)
#define AW_OSC_CALI_MAX_LENGTH			(5100000)
#define AW_TRIG_NUM				(3)
#define AW_RAMDATA_RD_BUFFER_SIZE		(1024)
#define AW_RAMDATA_WR_BUFFER_SIZE		(2048)
#define AW_EFFECT_NUMBER			(3)
#define AW_GLBRD_STATE_MASK			(15<<0)
#define AW_STATE_STANDBY			(0x00)
#define AW_STATE_RTP				(0x08)
#define AW_BIT_RESET				(0xAA)
#define CPU_LATENCY_QOC_VALUE			(0)

#define AW_CHECK_RAM_DATA
#define AW_READ_BIN_FLEXBALLY
#define AW_LRA_F0_DEFAULT
#define AW_INPUT_FRAMEWORK
/* #define AW_TIKTAP */
/* #define AW_DOUBLE */
/* #define AW_DURATION_DECIDE_WAVEFORM */
/* #define AW_USE_MAXIMUM_F0_CALI_DATA */
/* #define AW_OSC_MULTI_CALI */
/* #define AW_BOOT_OSC_CALI */
/* #define AW_ENABLE_RTP_PRINT_LOG */
/* #define AW_ENABLE_PIN_CONTROL */
#define AW_SND_SOC_CODEC
/* #define AW869X_MUL_GET_F0 */
#define AW869X_DRIVER_ENABLE
#define AW869XX_DRIVER_ENABLE
#define AW8671X_DRIVER_ENABLE
#define AW8672X_DRIVER_ENABLE
#define AW8692X_DRIVER_ENABLE
#define AW8693X_DRIVER_ENABLE
#define AW8693XS_DRIVER_ENABLE

#ifdef AW8693XS_DRIVER_ENABLE
/* #define AW8693XS_RTP_F0_CALI */
/* #define AW_OVERRIDE_EN */
#define AW_ADD_BRAKE_WAVE
#define AW_CONTINUOUS_ZERO_NUM			(300)
#define AW_LONG_VIB_POINTS			(500)
#endif
/*********************************************************
 *
 * Conditional Marco
 *
 *********************************************************/

#ifdef AW_TIKTAP
#define AW_TIKTAP_PROCNAME			"tiktap_buf"
#define AW_TIKTAP_PROCNAME_R			"tiktap_buf_r"
#define AW_TIKTAP_MMAP_PAGE_ORDER		(2)
#define AW_TIKTAP_MMAP_BUF_SUM			(16)
#define AW_TIKTAP_MMAP_BUF_SIZE			(1000)

#pragma pack(4)
struct mmap_buf_format {
	uint8_t status;
	uint8_t bit;
	int16_t length;

	struct mmap_buf_format *kernel_next;
	struct mmap_buf_format *user_next;
	uint8_t reg_addr;
	int8_t data[AW_TIKTAP_MMAP_BUF_SIZE];
}; /* 1024 byte */
#pragma pack()

#define TIKTAP_IOCTL_GROUP		0xFF
#define TIKTAP_GET_F0			_IO(TIKTAP_IOCTL_GROUP, 0x01)
#define TIKTAP_GET_HWINFO		_IO(TIKTAP_IOCTL_GROUP, 0x02)
#define TIKTAP_SET_FREQ			_IO(TIKTAP_IOCTL_GROUP, 0x03)
#define TIKTAP_SETTING_GAIN		_IO(TIKTAP_IOCTL_GROUP, 0x04)
#define TIKTAP_SETTING_SPEED		_IO(TIKTAP_IOCTL_GROUP, 0x05)
#define TIKTAP_SETTING_BSTVOL		_IO(TIKTAP_IOCTL_GROUP, 0x06)
#define TIKTAP_ON_MODE			_IO(TIKTAP_IOCTL_GROUP, 0x07)
#define TIKTAP_OFF_MODE			_IO(TIKTAP_IOCTL_GROUP, 0x08)
#define TIKTAP_RTP_MODE			_IO(TIKTAP_IOCTL_GROUP, 0x09)
#define TIKTAP_RTP_IRQ_MODE		_IO(TIKTAP_IOCTL_GROUP, 0x0A)
#define TIKTAP_STOP_MODE		_IO(TIKTAP_IOCTL_GROUP, 0x0B)
#define TIKTAP_STOP_RTP_MODE		_IO(TIKTAP_IOCTL_GROUP, 0x0C)
#define TIKTAP_WRITE_REG		_IO(TIKTAP_IOCTL_GROUP, 0x0D)
#define TIKTAP_READ_REG			_IO(TIKTAP_IOCTL_GROUP, 0x0E)
#define TIKTAP_BST_SWITCH		_IO(TIKTAP_IOCTL_GROUP, 0x0F)
#define TIKTAP_GET_SPEED		_IO(TIKTAP_IOCTL_GROUP, 0x10)

enum {
	MMAP_BUF_DATA_VALID = 0x55,
	MMAP_BUF_DATA_FINISHED = 0xAA,
	MMAP_BUF_DATA_INVALID = 0xFF,
};
#endif

#if KERNEL_VERSION(4, 4, 1) >= LINUX_VERSION_CODE
#define TIMED_OUTPUT
#endif

#if KERNEL_VERSION(4, 19, 1) <= LINUX_VERSION_CODE
#define KERNEL_OVER_4_19
#endif

#if KERNEL_VERSION(5, 10, 0) <= LINUX_VERSION_CODE
#define KERNEL_OVER_5_10
#endif

#if KERNEL_VERSION(6, 1, 0) <= LINUX_VERSION_CODE
#define KERNEL_OVER_6_1
#endif

#ifdef TIMED_OUTPUT
#include <../../../drivers/staging/android/timed_output.h>
typedef struct timed_output_dev cdev_t;
#else
#include <linux/leds.h>
typedef struct led_classdev cdev_t;
#endif

#ifdef KERNEL_OVER_4_19
typedef struct snd_soc_component aw_snd_soc_codec_t;
typedef const struct snd_soc_component_driver aw_snd_soc_codec_driver_t;
#else
typedef struct snd_soc_codec aw_snd_soc_codec_t;
typedef struct snd_soc_codec_driver aw_snd_soc_codec_driver_t;
#endif

struct aw_componet_codec_ops {
	aw_snd_soc_codec_t *(*aw_snd_soc_kcontrol_codec)(struct snd_kcontrol *
			     kcontrol);
	void *(*aw_snd_soc_codec_get_drvdata)(aw_snd_soc_codec_t *codec);
	int (*aw_snd_soc_add_codec_controls)(aw_snd_soc_codec_t *codec,
		const struct snd_kcontrol_new *controls, uint32_t num_controls);
	void (*aw_snd_soc_unregister_codec)(struct device *dev);
	int (*aw_snd_soc_register_codec)(struct device *dev,
		const aw_snd_soc_codec_driver_t *codec_drv,
		struct snd_soc_dai_driver *dai_drv, int num_dai);
};

/*********************************************************
 *
 * AW869X
 *
 *********************************************************/
#define AW869X_MUL_GET_F0_NUM			(3)
#define AW869X_MUL_GET_F0_RANGE			(100)
#define AW869X_BST_VOL_MIN			(6000)
#define AW869X_BST_VOL_MAX			(10500)
#define AW869X_BST_VOL_FORMULA(bst_vol)		((((bst_vol) - 6000) / 142) << 1)
#define AW869X_F0_FORMULA(f0_reg, coeff)	(1000000000 / ((f0_reg) * (coeff)))
#define AW869X_LRA_FORMULA(lra_code)		(298 * (lra_code))
#define AW869X_VBAT_FORMULA(vbat_code)		(6100 * (vbat_code) / 256)
#define AW869X_RAM_ADDR_H(base_addr)		((base_addr) >> 8)
#define AW869X_RAM_ADDR_L(base_addr)		((base_addr) & 0x00FF)
#define AW869X_FIFO_AE_ADDR_H(base_addr)	(((base_addr) >> 1) >> 8)
#define AW869X_FIFO_AE_ADDR_L(base_addr)	(((base_addr) >> 1) & 0x00ff)
#define AW869X_FIFO_AF_ADDR_H(base_addr)	(((base_addr) - ((base_addr) >> 2)) >> 8)
#define AW869X_FIFO_AF_ADDR_L(base_addr)	(((base_addr) - ((base_addr) >> 2)) & 0x00ff)

/*********************************************************
 *
 * AW869XX
 *
 *********************************************************/
#define AW869XX_BST_VOL_MIN			(6000)
#define AW869XX_BST_VOL_MAX			(10971)
#define AW869XX_DRV2_LVL_FORMULA(f0, vrms)	((((f0) < 1800) ? 1809920 : 1990912) / 1000 * (vrms) / 30500)
#define AW869XX_BST_VOL_FORMULA(bst_vol)	(((bst_vol) - 6000) * 1000 / 78893)
#define AW869XX_F0_FORMULA(f0_reg)		(384000 * 10 / (f0_reg))
#define AW869XX_LRA_FORMULA(lra_code, d2s_gain)	(((lra_code) * 678 * 1000) / (1024 * d2s_gain))
#define AW869XX_VBAT_FORMULA(vbat_code)		(6100 * (vbat_code) / 1024)
#define AW869XX_OS_FORMULA(os_code, d2s_gain)	(2440 * ((os_code) - 512) / (1024 * ((d2s_gain) + 1)))
#define AW869XX_RAM_ADDR_H(base_addr)		((base_addr) >> 8)
#define AW869XX_RAM_ADDR_L(base_addr)		((base_addr) & 0x00FF)
#define AW869XX_FIFO_AE_ADDR_H(base_addr)	((((base_addr) >> 1) >> 4) & 0xF0)
#define AW869XX_FIFO_AE_ADDR_L(base_addr)	(((base_addr) >> 1) & 0x00ff)
#define AW869XX_FIFO_AF_ADDR_H(base_addr)	((((base_addr) - ((base_addr) >> 2)) >> 8) & 0x0F)
#define AW869XX_FIFO_AF_ADDR_L(base_addr)	(((base_addr) - ((base_addr) >> 2)) & 0x00ff)
#define AW869XX_RATES				SNDRV_PCM_RATE_8000_48000
#define AW869XX_FORMATS				(SNDRV_PCM_FMTBIT_S16_LE | \
						SNDRV_PCM_FMTBIT_S24_LE | \
						SNDRV_PCM_FMTBIT_S32_LE)

/*********************************************************
 *
 * AW8671X
 *
 *********************************************************/
#define AW8671X_DRV2_LVL_FORMULA(f0, vrms)	((((f0) < 1800) ? 1809920 : 1990912) / 1000 * (vrms) / 40000)
#define AW8671X_F0_FORMULA(f0_reg)		(384000 * 10 / (f0_reg))
#define AW8671X_VBAT_FORMULA(vbat)		(6050 * (vbat) / 4095)
#define AW8671X_LRA_FORMULA(lra, d2s_gain)	((164197 * (lra)) / (1000 * (d2s_gain)))
#define AW8671X_FIFO_AE_ADDR_H(base_addr)	((((base_addr) >> 1) >> 4) & 0xF0)
#define AW8671X_FIFO_AE_ADDR_L(base_addr)	(((base_addr) >> 1) & 0x00ff)
#define AW8671X_FIFO_AF_ADDR_H(base_addr)	(((base_addr) - ((base_addr) >> 2)) >> 8 & 0x0F)
#define AW8671X_FIFO_AF_ADDR_L(base_addr)	(((base_addr) - ((base_addr) >> 2)) & 0x00ff)
#define AW8671X_RATES				SNDRV_PCM_RATE_8000_48000
#define AW8671X_FORMATS				(SNDRV_PCM_FMTBIT_S16_LE | \
						SNDRV_PCM_FMTBIT_S24_LE | \
						SNDRV_PCM_FMTBIT_S32_LE)

/*********************************************************
 *
 * AW8672X
 *
 *********************************************************/
#define AW8672X_DRV2_LVL_FORMULA(f0, vrms)	((((f0) < 1800) ? 1809920 : 1990912) / 1000 * (vrms) / 40000)
#define AW8672X_F0_FORMULA(f0_reg)		(384000 * 10 / (f0_reg))
#define AW8672X_VBAT_FORMULA(vbat_code)		(6100 * (vbat_code) / 1023)
#define AW8672X_LRA_FORMULA(lra, d2s_gain)	((610000 * (lra)) / (1023 * (d2s_gain)))
#define AW8672X_OS_FORMULA(os_code, d2s_gain)	(2440 * ((os_code) - 512) / (1023 * ((d2s_gain) + 1)))
#define AW8672X_FIFO_AE_ADDR_H(base_addr)	((((base_addr) >> 1) >> 4) & 0xF0)
#define AW8672X_FIFO_AE_ADDR_L(base_addr)	(((base_addr) >> 1) & 0x00ff)
#define AW8672X_FIFO_AF_ADDR_H(base_addr)	(((base_addr) - ((base_addr) >> 2)) >> 8 & 0x0F)
#define AW8672X_FIFO_AF_ADDR_L(base_addr)	(((base_addr) - ((base_addr) >> 2)) & 0x00ff)

/*********************************************************
 *
 * AW8692X
 *
 *********************************************************/
#define AW8692X_BST_VOL_MIN			(6000)
#define AW8692X_BST_VOL_MAX			(11437)
#define AW8692X_BOOT_DETECTION			(5)
#define AW8692X_DRV2_LVL_FORMULA(f0, vrms)	((((f0) < 1800) ? 1809920 : 1990912) / 1000 * (vrms) / 40000)
#define AW8692X_BST_VOL_FORMULA(bst_vol)	(((bst_vol) - 3500) * 10 / 625)
#define AW8692X_F0_FORMULA(f0_reg)		(384000 * 10 / (f0_reg))
#define AW8692X_LRA_FORMULA(lra, d2s_gain)	((6075 * 100 * (lra)) / \
						(1024 * (d2s_gain)))
#define AW8692X_VBAT_FORMULA(vbat)		(5 * 1215 * (vbat) / 1024)
#define AW8692X_RAMADDR_H(base_addr)		((base_addr) >> 8)
#define AW8692X_RAMADDR_L(base_addr)		((base_addr) & 0x00FF)
#define AW8692X_BASEADDR_H(base_addr)		((base_addr) >> 8)
#define AW8692X_BASEADDR_L(base_addr)		((base_addr) & 0x00FF)
#define AW8692X_FIFO_AE_ADDR_H(base_addr)	((((base_addr) >> 1) >> 4) & 0xF0)
#define AW8692X_FIFO_AE_ADDR_L(base_addr)	(((base_addr) >> 1) & 0x00ff)
#define AW8692X_FIFO_AF_ADDR_H(base_addr)	((((base_addr) - ((base_addr) >> 2)) >> 8) & 0x0F)
#define AW8692X_FIFO_AF_ADDR_L(base_addr)	(((base_addr) - ((base_addr) >> 2)) & 0x00ff)

/*********************************************************
 *
 * AW8693X
 *
 *********************************************************/
#define AW8693X_BST_VOL_MIN			(6000)
#define AW8693X_BST_VOL_MAX			(11000)
#define AW8693X_DRV2_LVL_FORMULA(f0, vrms)	((((f0) < 1800) ? 1809920 : 1990912) / 1000 * (vrms) / 40000)
#define AW8693X_BST_VOL_FORMULA(bst_vol)	(((bst_vol) - 6000) / 250 + 5)
#define AW8693X_F0_FORMULA(f0_reg)		(384000 * 10 / (f0_reg))
#define AW8693X_LRA_FORMULA(lra, d2s_gain)	((610000 * (lra)) / (1023 * (d2s_gain)))
#define AW8693X_VBAT_FORMULA(vbat)		(6100 * (vbat) / 1023)
#define AW8693X_OS_FORMULA(os_code, d2s_gain)	(2440 * ((os_code) - 512) / (1023 * ((d2s_gain) + 1)))
#define AW8693X_F_PRE_FORMULA(f0_pre)		(240000 / (f0_pre))
#define AW8693X_BASEADDR_H(base_addr)		((base_addr) >> 8)
#define AW8693X_BASEADDR_L(base_addr)		((base_addr) & 0x00FF)
#define AW8693X_FIFO_AE_ADDR_H(base_addr)	((((base_addr) >> 1) >> 4) & 0xF0)
#define AW8693X_FIFO_AE_ADDR_L(base_addr)	(((base_addr) >> 1) & 0x00ff)
#define AW8693X_FIFO_AF_ADDR_H(base_addr)	((((base_addr) - ((base_addr) >> 2)) >> 8) & 0x0F)
#define AW8693X_FIFO_AF_ADDR_L(base_addr)	(((base_addr) - ((base_addr) >> 2)) & 0x00ff)

/*********************************************************
 *
 * AW8693XS
 *
 *********************************************************/
#define AW8693XS_OSC_CALI_ACCURACY		(22)
#define AW8693XS_BST_VOL_MIN			(6000)
#define AW8693XS_BST_VOL_MAX			(11000)
#define AW8693XS_PRO_BSTMAX_MIN			(5000)
#define AW8693XS_PRO_BSTMAX_MAX			(12500)
#define AW8693XS_PRO_IPEAK_MIN			(1500)
#define AW8693XS_PRO_IPEAK_MAX			(4750)
#define AW8693XS_VBAT_PRO1_BST_DEFAULT		(6000)
#define AW8693XS_VBAT_PRO1_BST_IPEAK_DEFAULT	(2500)
#define AW8693XS_VBAT_PRO2_BST_DEFAULT		(5000)
#define AW8693XS_VBAT_PRO2_BST_IPEAK_DEFAULT	(1500)
#define AW8693XS_DRV2_LVL_FORMULA(f0, vrms)	((((f0) < 1800) ? 1809920 : 1990912) / 1000 * (vrms) / 40000)
#define AW8693XS_BST_VOL_FORMULA(bst_vol)	(((bst_vol) - 6000) / 250 + 5)
#define AW8693XS_BST_MAX_FORMULA(bst_max)	(((bst_max) - 5000) / 500)
#define AW8693XS_IPEAK_FORMULA(ipeak)		(((ipeak) - 1500) / 250)
#define AW8693XS_F0_FORMULA(f0_reg)		(384000 * 10 / (f0_reg))
#define AW8693XS_LRA_FORMULA(lra, d2s_gain)	((2440 * 1000 * (lra)) / (4 * 1023 * (d2s_gain)) * 2000 / 1933)
#define AW8693XS_VBAT_FORMULA(vbat)		(6100 * (vbat) / 1023)
#define AW8693XS_OS_FORMULA(os_code, d2s_gain)	(2440 * ((os_code) - 512) / (1023 * ((d2s_gain) + 1)))
#define AW8693XS_F_PRE_FORMULA(f0_pre)		(240000 / (f0_pre))
#define AW8693XS_BASEADDR_H(base_addr)		((base_addr) >> 8)
#define AW8693XS_BASEADDR_L(base_addr)		((base_addr) & 0x00FF)
#define AW8693XS_FIFO_AE_ADDR_H(base_addr)	((((base_addr) >> 1) >> 4) & 0xF0)
#define AW8693XS_FIFO_AE_ADDR_L(base_addr)	(((base_addr) >> 1) & 0x00ff)
#define AW8693XS_FIFO_AF_ADDR_H(base_addr)	((((base_addr) - ((base_addr) >> 2)) >> 8) & 0x0F)
#define AW8693XS_FIFO_AF_ADDR_L(base_addr)	(((base_addr) - ((base_addr) >> 2)) & 0x00ff)
#define AW8693XS_CALI_DATA_FORMULA(f0, f0_pre, s) \
						(10 * ((int)f0_pre * (10000 + s * AW8693XS_OSC_CALI_ACCURACY) - \
							10000 * (int)f0) / ((int)f0 * AW8693XS_OSC_CALI_ACCURACY))

#define AW_DRV_WIDTH_FORMULA(f0_pre, brk_gain, track_margain) (240000 / \
				    (f0_pre) - 8 - (brk_gain) - (track_margain))

/*********************************************************
 *
 * Log Format
 *
 *********************************************************/
#ifdef AW_DOUBLE
#define aw_err(format, ...) \
	pr_err("[haptic_hv]<%s>%s: " format "\n", aw_haptic->name,  __func__, ##__VA_ARGS__)

#define aw_info(format, ...) \
	pr_info("[haptic_hv]<%s>%s: " format "\n", aw_haptic->name,  __func__, ##__VA_ARGS__)

#define aw_dbg(format, ...) \
	pr_debug("[haptic_hv]<%s>%s: " format "\n", aw_haptic->name, __func__, ##__VA_ARGS__)
#else

#define aw_err(format, ...) \
	pr_err("[%s][%04d]%s: " format "\n", AW_I2C_NAME, __LINE__, __func__, ##__VA_ARGS__)

#define aw_info(format, ...) \
	pr_info("[%s][%04d]%s: " format "\n", AW_I2C_NAME, __LINE__, __func__, ##__VA_ARGS__)

#define aw_dbg(format, ...) \
	pr_debug("[%s][%04d]%s: " format "\n", AW_I2C_NAME, __LINE__, __func__, ##__VA_ARGS__)
#endif

/*********************************************************
 *
 * Enum Define
 *
 *********************************************************/
enum aw_haptic_flags {
	AW_FLAG_NONR = 0,
	AW_FLAG_SKIP_INTERRUPTS = 1,
};

enum aw_haptic_work_mode {
	AW_STANDBY_MODE = 0,
	AW_RAM_MODE = 1,
	AW_RTP_MODE = 2,
	AW_TRIG_MODE = 3,
	AW_CONT_MODE = 4,
	AW_RAM_LOOP_MODE = 5,
	AW_IIS_MODE = 6,
};

enum aw_haptic_irq_status {
	AW_IRQ_ALMOST_EMPTY = 1,
	AW_IRQ_ALMOST_FULL = 2,
	AW_IRQ_BST_SCP = 3,
	AW_IRQ_BST_OVP = 4,
	AW_IRQ_UVLO = 5,
	AW_IRQ_OCD = 6,
	AW_IRQ_OT = 7,
	AW_IRQ_LOW_VBAT = 8,
	AW_IRQ_OV = 9,
	AW_IRQ_DONE = 10,
	AW_IRQ_CP_OVP = 11,
};

enum aw_haptic_bst_mode {
	AW_BST_BYPASS_MODE = 0,
	AW_BST_BOOST_MODE = 1,
};

enum aw_haptic_bst_pc {
	AW_BST_PC_L1 = 0,
	AW_BST_PC_L2 = 1,
};

typedef enum {
	AW_VBAT_PRO1 = 0,
	AW_VBAT_PRO2 = 1,
} aw_pro_pc;

enum aw_haptic_cont_vbat_comp_mode {
	AW_CONT_VBAT_SW_COMP_MODE = 0,
	AW_CONT_VBAT_HW_COMP_MODE = 1,
};

enum aw_haptic_ram_vbat_comp_mode {
	AW_RAM_VBAT_COMP_DISABLE = 0,
	AW_RAM_VBAT_COMP_ENABLE = 1,
};

enum aw_haptic_pwm_mode {
	AW_PWM_48K = 0,
	AW_PWM_24K = 1,
	AW_PWM_12K = 2,
	AW_PWM_8K = 3,
};

enum aw_haptic_play {
	AW_PLAY_NULL = 0,
	AW_PLAY_ENABLE = 1,
	AW_PLAY_STOP = 2,
	AW_PLAY_GAIN = 8,
};

enum aw_haptic_cmd {
	AW_CMD_NULL = 0,
	AW_CMD_ENABLE = 1,
	AW_CMD_HAPTIC = 0x0f,
	AW_CMD_TP = 0x10,
	AW_CMD_R_EN = 0x40,
	AW_CMD_L_EN = 0x80,
	AW_CMD_SYS = 0xf0,
	AW_CMD_STOP = 255,
};

enum aw_haptic_cali_lra {
	AW_WRITE_ZERO = 0,
	AW_F0_CALI_LRA = 1,
	AW_OSC_CALI_LRA = 2,
};

enum aw_haptic_awrw_flag {
	AW_SEQ_WRITE = 0,
	AW_SEQ_READ = 1,
};

enum aw_trim_lra {
	AW_TRIM_LRA_BOUNDARY = 0x20,
	AW8672X_TRIM_LRA_BOUNDARY = 0x40,
	AW8693X_TRIM_LRA_BOUNDARY = 0x40,
	AW8693XS_TRIM_LRA_BOUNDARY = 0x80,
};

enum aw_reg_value {
	AW_REG_VALUE_MIN = 0,
	AW_REG_VALUE_MAX = 0xFF,
};

enum aw_trim_config {
	AW_TRIM_EFUSE = 0x00,
	AW_TRIM_REGISTER = 0x20,
};

/*********************************************************
 *
 * Enum aw8671x
 *
 *********************************************************/
enum aw8671x_haptic_chargepump {
	AW8671X_CHARGEPUMP_CODE0  = 4950,
	AW8671X_CHARGEPUMP_CODE1  = 5300,
	AW8671X_CHARGEPUMP_CODE2  = 5600,
	AW8671X_CHARGEPUMP_CODE3  = 5800,
	AW8671X_CHARGEPUMP_CODE4  = 6300,
};

/*********************************************************
 *
 * Enum aw8672x
 *
 *********************************************************/
enum aw8672x_haptic_chargepump {
	AW8672X_CHARGEPUMP_6V     = 6000,
	AW8672X_CHARGEPUMP_6P25V  = 6250,
	AW8672X_CHARGEPUMP_6P5V   = 6500,
	AW8672X_CHARGEPUMP_6P75V  = 6750,
	AW8672X_CHARGEPUMP_7V     = 7000,
	AW8672X_CHARGEPUMP_7P25V  = 7250,
	AW8672X_CHARGEPUMP_7P5V   = 7500,
	AW8672X_CHARGEPUMP_7P75V  = 7750,
	AW8672X_CHARGEPUMP_8V     = 8000,
	AW8672X_CHARGEPUMP_8P25V  = 8250,
	AW8672X_CHARGEPUMP_8P5V   = 8500,
	AW8672X_CHARGEPUMP_8P75V  = 8750,
	AW8672X_CHARGEPUMP_9V     = 9000,
	AW8672X_CHARGEPUMP_9P25V  = 9250,
	AW8672X_CHARGEPUMP_9P5V   = 9500,
};

/*********************************************************
 *
 * Enum aw8692x
 *
 *********************************************************/
enum aw8692x_haptic_trig {
	AW8692X_TRIG1,
	AW8692X_TRIG2,
	AW8692X_TRIG3,
};

/*********************************************************
 *
 * Enum aw8693xs
 *
 *********************************************************/
enum d2s_gain_sel {
	AW8693XS_D2S_GAIN,
	AW8693XS_BEMF_D2S_GAIN,
};

enum aw8693xs_vbat_pro3_gain {
	AW8693XS_PRO3_GAIN_1, // 1
	AW8693XS_PRO3_GAIN_3_4,// 3/4
	AW8693XS_PRO3_GAIN_1_2,// 1/2
	AW8693XS_PRO3_GAIN_0,// 0
};
/*********************************************************
 *
 * Struct Define
 *
 *********************************************************/
struct trig {
	/* AW869X */
	uint8_t enable;
	uint8_t dual_edge;
	uint8_t frist_seq;
	uint8_t second_seq;
	uint8_t default_level;

	/* AW869XX AW8671X AW8692X */
	uint8_t trig_brk;
	uint8_t trig_bst;
	uint8_t trig_level;
	uint8_t trig_polar;
	uint8_t pos_enable;
	uint8_t neg_enable;
	uint8_t pos_sequence;
	uint8_t neg_sequence;
};

struct aw_haptic_ram {
	uint32_t len;
	uint32_t check_sum;
	uint32_t base_addr;
	uint8_t ram_num;
	uint8_t version;
	uint8_t ram_shift;
	uint8_t baseaddr_shift;
};

struct aw_haptic_ctr {
	uint8_t cnt;
	uint8_t cmd;
	uint8_t play;
	uint8_t loop;
	uint8_t gain;
	uint8_t wavseq;
	struct list_head list;
};

struct aw_i2c_info {
	uint32_t flag;
	uint32_t reg_num;
	uint8_t *reg_data;
};

struct aw_haptic_audio {
	int tz_num;
	int tz_cnt_thr;
	int tz_cnt_max;
	int tz_high_num;
	int delay_val;
	int timer_val;
	uint32_t uevent_report_flag;
	uint32_t hap_cnt_outside_tz;
	uint32_t hap_cnt_max_outside_tz;
	struct mutex lock;
	struct hrtimer timer;
	struct work_struct work;
	struct list_head list;
	struct list_head ctr_list;
	struct aw_haptic_ctr ctr;
};

struct aw_haptic_dts_info {
	/* COMMON */
	uint8_t mode;
	uint8_t f0_cali_percent;
	uint8_t duration_time[3];
	uint32_t f0_pre;
	uint32_t bst_vol_default;
	uint32_t fitting_coeff;

	/* AW869X */
	uint8_t tset;
	uint8_t r_spare;
	uint8_t cont_drv_lvl;
	uint8_t cont_num_brk;
	uint8_t cont_drv_lvl_ov;
	uint8_t bstdbg[6];
	uint8_t bemf_config[4];
	uint8_t f0_trace_parameter[4];
	uint32_t f0_coeff;
	uint32_t cont_td;
	uint32_t cont_zc_thr;

	/* AW869XX */
	uint8_t bstcfg[5];

	/* AW869XX AW8671X AW8692X AW8693X */
	uint8_t d2s_gain;
	uint8_t bemf_d2s_gain;
	uint8_t gain_bypass;
	uint8_t uvlo_vol_default;
	uint8_t cont_smart_loop;
	uint8_t cont_drv1_lvl;
	uint8_t cont_drv2_lvl;
	uint8_t cont_brk_time;
	uint8_t cont_brk_gain;
	uint8_t cont_drv1_time;
	uint8_t cont_drv2_time;
	uint8_t cont_track_margin;
	uint8_t trig_cfg[24];
	uint32_t cont_lra_vrms;
	bool is_enabled_track_en;
	bool is_enabled_inter_brake;
	bool is_enabled_low_power;
	bool is_enabled_vbat_pro;
	bool is_enabled_auto_bst;
	bool is_enabled_i2s;
	bool is_enabled_one_wire;
};

struct aw_haptic {
	/* AW869X */
	uint32_t interval_us;

	/* AW869XX */
	bool i2s_config;
	bool rtp_init;
	bool ram_init;
	bool dual_flag;

	/* COMMON */
	uint8_t flags;
	uint8_t bst_pc;
	uint8_t play_mode;
	uint8_t auto_boost;
	uint8_t max_pos_beme;
	uint8_t max_neg_beme;
	uint8_t activate_mode;
	uint8_t ram_vbat_comp;
	uint8_t seq[AW_SEQUENCER_SIZE];
	uint8_t loop[AW_SEQUENCER_SIZE];
	uint8_t name[15];
	uint8_t trim_lra_boundary;

	uint16_t fitting_coeff;
	uint16_t sample_param[9];
	uint16_t s_scale_coff;//short vib gain param
	uint16_t vbat_pro_params[5];/* 0:pro1 bstmax 1: pro1 boost ipeak 2:pro2 bstmax 3: pro2 boost ipeak 4: pro3 gain level*/

	int osc_trim_s;
	int vmax;
	int gain;
	int rate;
	int width;
	int state;
	int index;
	int chipid;
	int irq_gpio;
	int duration;
	int amplitude;
	int reset_gpio;

	uint32_t f0;
	uint32_t lra_f0;
	uint32_t cont_f0;
	uint32_t lra;
	uint32_t vbat;
	uint32_t pre_f0;
	uint32_t rtp_cnt;
	uint32_t rtp_len;
	uint32_t rtp_num;
	uint32_t gun_type;
	uint32_t bullet_nr;
	uint32_t theory_time;
	uint32_t f0_cali_data;
	uint32_t rtp_file_num;
	uint32_t timeval_flags;
	uint32_t osc_cali_data;
	uint32_t efuse_cali_data;
	uint64_t microsecond;

	cdev_t vib_dev;

	ktime_t kend;
	ktime_t kstart;
	ktime_t kcurrent_time;
	ktime_t kpre_enter_time;
	aw_snd_soc_codec_t *codec;
#ifdef AW_TIKTAP
	bool tiktap_ready;
	bool vib_stop_flag;
	bool tiktap_stop_flag;
	struct work_struct tiktap_work;
	struct proc_dir_entry *aw_config_proc;
	struct mmap_buf_format *start_buf;
#endif
	struct device *dev;
	struct i2c_client *i2c;
	struct input_dev *input_dev;
	struct semaphore sema;
	struct work_struct gain_work;
	struct work_struct input_vib_work;
	struct mutex lock;
	struct hrtimer timer;
	struct mutex rtp_lock;
	struct work_struct rtp_work;
	struct work_struct stop_work;
	struct delayed_work ram_work;
	struct work_struct vibrator_work;
	struct work_struct error_work;
	atomic_t irq_error_state;
	struct workqueue_struct *work_queue;
	struct aw_haptic_ram ram;
	struct aw_haptic_dts_info info;
	struct aw_haptic_audio haptic_audio;
	struct pinctrl *pinctrl;
	struct pinctrl_state *pinctrl_state;
	struct aw_haptic_func *func;
	struct aw_i2c_info i2c_info;
	struct trig trig[AW_TRIG_NUM];
	struct aw_haptic_container *aw_rtp;
	struct pm_qos_request aw_pm_qos_req_vb;
};

struct aw_haptic_container {
	int len;
	uint8_t data[];
};

struct aw_haptic_func {
	int (*get_f0)(struct aw_haptic *aw_haptic);
	int (*ram_get_f0)(struct aw_haptic *aw_haptic);
	int (*creat_node)(struct aw_haptic *aw_haptic);
	int (*offset_cali)(struct aw_haptic *aw_haptic);
	int (*get_irq_state)(struct aw_haptic *aw_haptic);
	int (*check_qualify)(struct aw_haptic *aw_haptic);
	int (*judge_rtp_going)(struct aw_haptic *aw_haptic);
	int (*container_update)(struct aw_haptic *aw_haptic, struct aw_haptic_container *awinic_cont);
	void (*play_stop)(struct aw_haptic *aw_haptic);
	void (*get_vbat)(struct aw_haptic *aw_haptic);
	void (*cont_config)(struct aw_haptic *aw_haptic);
	void (*play_go)(struct aw_haptic *aw_haptic, bool flag);
	void (*ram_init)(struct aw_haptic *aw_haptic, bool flag);
	void (*set_bst_peak_cur)(struct aw_haptic *aw_haptic);
	void (*get_lra_resistance)(struct aw_haptic *aw_haptic);
	void (*set_pwm)(struct aw_haptic *aw_haptic, uint8_t mode);
	void (*set_gain)(struct aw_haptic *aw_haptic, uint8_t gain);
	void (*play_mode)(struct aw_haptic *aw_haptic, uint8_t play_mode);
	void (*set_bst_vol)(struct aw_haptic *aw_haptic, uint32_t bst_vol);
	void (*set_repeat_seq)(struct aw_haptic *aw_haptic, uint8_t seq);
	void (*auto_bst_enable)(struct aw_haptic *aw_haptic, uint8_t flag);
	void (*vbat_mode_config)(struct aw_haptic *aw_haptic, uint8_t flag);
	void (*set_wav_seq)(struct aw_haptic *aw_haptic, uint8_t wav, uint8_t seq);
	void (*set_wav_loop)(struct aw_haptic *aw_haptic, uint8_t wav, uint8_t loop);
	void (*set_rtp_data)(struct aw_haptic *aw_haptic, uint8_t *data, uint32_t len);
	void (*protect_config)(struct aw_haptic *aw_haptic, uint8_t prtime, uint8_t prlvl);
	void (*parse_dt)(struct device *dev, struct aw_haptic *aw_haptic, struct device_node *np);
	void (*trig_init)(struct aw_haptic *aw_haptic);
	void (*irq_clear)(struct aw_haptic *aw_haptic);
	void (*set_ram_addr)(struct aw_haptic *aw_haptic);
	void (*misc_para_init)(struct aw_haptic *aw_haptic);
	void (*interrupt_setup)(struct aw_haptic *aw_haptic);
	void (*set_rtp_aei)(struct aw_haptic *aw_haptic, bool flag);
	void (*upload_lra)(struct aw_haptic *aw_haptic, uint32_t flag);
	void (*get_wav_seq)(struct aw_haptic *aw_haptic, uint32_t len);
	void (*get_ram_data)(struct aw_haptic *aw_haptic, char *buf);
	void (*bst_mode_config)(struct aw_haptic *aw_haptic, uint8_t mode);
	void (*get_first_wave_addr)(struct aw_haptic *aw_haptic, uint8_t *wave_addr);
	size_t (*get_wav_loop)(struct aw_haptic *aw_haptic, char *buf);
	ssize_t (*get_reg)(struct aw_haptic *aw_haptic, ssize_t len, char *buf);
	uint8_t (*get_prctmode)(struct aw_haptic *aw_haptic);
	uint8_t (*get_trim_lra)(struct aw_haptic *aw_haptic);
	uint8_t (*get_glb_state)(struct aw_haptic *aw_haptic);
	uint8_t (*get_osc_status)(struct aw_haptic *aw_haptic);
	uint8_t (*rtp_get_fifo_afs)(struct aw_haptic *aw_haptic);
	uint8_t (*rtp_get_fifo_aes)(struct aw_haptic *aw_haptic);
	uint64_t (*get_theory_time)(struct aw_haptic *aw_haptic);
	void (*get_bemf_peak)(struct aw_haptic *aw_haptic, uint16_t *peak);

#ifdef AW_SND_SOC_CODEC
	int (*snd_soc_init)(struct device *dev);
#endif
};

/*********************************************************
 *
 * Function Call
 *
 *********************************************************/
#ifdef AW869X_DRIVER_ENABLE
extern struct aw_haptic_func aw869x_func_list;
#endif

#ifdef AW869XX_DRIVER_ENABLE
extern struct aw_haptic_func aw869xx_func_list;
#endif

#ifdef AW8671X_DRIVER_ENABLE
extern struct aw_haptic_func aw8671x_func_list;
#endif

#ifdef AW8672X_DRIVER_ENABLE
extern struct aw_haptic_func aw8672x_func_list;
#endif

#ifdef AW8692X_DRIVER_ENABLE
extern struct aw_haptic_func aw8692x_func_list;
#endif

#ifdef AW8693X_DRIVER_ENABLE
extern struct aw_haptic_func aw8693x_func_list;
#endif

#ifdef AW8693XS_DRIVER_ENABLE
extern struct aw_haptic_func aw8693xs_func_list;
#endif

extern void sw_reset(struct aw_haptic *aw_haptic);
extern int haptic_hv_i2c_reads(struct aw_haptic *aw_haptic, uint8_t reg_addr, uint8_t *buf, uint32_t len);
extern int haptic_hv_i2c_writes(struct aw_haptic *aw_haptic, uint8_t reg_addr, uint8_t *buf, uint32_t len);
extern int haptic_hv_i2c_write_bits(struct aw_haptic *aw_haptic, uint8_t reg_addr, uint32_t mask, uint8_t reg_data);
int aw_i2c_probe(struct i2c_client *i2c);
#ifdef KERNEL_OVER_6_1
void aw_remove(struct i2c_client *i2c);
#else
int aw_remove(struct i2c_client *i2c);
#endif
int aw_i2c_suspend(struct device *dev);
int aw_i2c_resume(struct device *dev);
//int __init aw_i2c_init(void);
//void __exit aw_i2c_exit(void);
#endif
