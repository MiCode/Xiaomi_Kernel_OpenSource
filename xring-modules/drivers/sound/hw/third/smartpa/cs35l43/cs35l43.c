// SPDX-License-Identifier: GPL-2.0

/*
 * cs35l43.c -- CS35l43 ALSA SoC audio driver
 *
 * Copyright 2021 Cirrus Logic, Inc.
 *
 * Author:	David Rhodes	<david.rhodes@cirrus.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 */
#define DEBUG
#define PROBE_FAILED_REGISTER_DUMMY_DAI

#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/delay.h>
#include <linux/i2c.h>
#include <linux/slab.h>
#include <linux/platform_device.h>
#include <linux/regulator/consumer.h>
#include <linux/gpio/consumer.h>
#include <linux/of_device.h>
#include <linux/of_gpio.h>
#include <linux/regmap.h>
#include <linux/pm_runtime.h>
#include <sound/core.h>
#include <sound/pcm.h>
#include <sound/pcm_params.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>
#include <linux/gpio.h>
#include <sound/initval.h>
#include <sound/tlv.h>
#include <linux/of_irq.h>
#include <linux/completion.h>
#include <linux/spi/spi.h>
#include <linux/err.h>
#include <linux/firmware.h>
#include <linux/timekeeping.h>
#include <linux/lockdep.h>
#include <linux/rwsem.h>

#include <sound/control.h>
#include <sound/soc-component.h>
#include <linux/pinctrl/consumer.h>

#include "../pa-trace.h"

#include "wm_adsp.h"
#include "cs35l43.h"
#include "cs35l43-user.h"
// #include <sound/cs35l43.h>
#if IS_ENABLED(CONFIG_MIEV)
#include <miev/mievent.h>
#endif
#define DRV_NAME "cs35l43"
#define MAX_NAME_LEN	30
#define DEFAULT_CALR    9790//7*8192/5.85714

//#define SMARTPA_I2S_DEBUG
#ifdef SMARTPA_I2S_DEBUG
#define SAMPLE_8000	    (8000)
#define SAMPLE_16000	(16000)
#define SAMPLE_48000	(48000)

#define CHANNEL_TWO	    (2)
#define CHANNEL_FOUR	(4)
#define CHANNEL_SIX	    (6)
#define CHANNEL_EIGHT   (8)

#define FMTBIT_16	(16)
#define FMTBIT_24	(16)
#endif
#define FMTBIT_32	(32)

#define CS35L43_RX_FORMATS (SNDRV_PCM_FMTBIT_S16_LE | SNDRV_PCM_FMTBIT_S24_LE \
						    | SNDRV_PCM_FMTBIT_S32_LE)

#define CS35L43_TX_FORMATS (SNDRV_PCM_FMTBIT_S16_LE | SNDRV_PCM_FMTBIT_S24_LE \
				| SNDRV_PCM_FMTBIT_S32_LE)

#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
#define SND_SOC_DAIFMT_CBS_CFS			SND_SOC_DAIFMT_CBC_CFC
#define SND_SOC_DAIFMT_CBS_CFM			SND_SOC_DAIFMT_CBC_CFP
#define SND_SOC_DAIFMT_CBM_CFS			SND_SOC_DAIFMT_CBP_CFC
#define SND_SOC_DAIFMT_CBM_CFM			SND_SOC_DAIFMT_CBP_CFP
#endif

static const char * const cs35l43_supplies[] = {
	"VA",
	"VP",
};

static const char * const rcv_pctl_names[] = {
	"rcv_gpio_high",
	"rcv_gpio_low",
};

#ifdef SMARTPA_I2S_DEBUG
struct cs35l43_interface_params {
	int sample;
	int channel;
	int phy_format;
	int valid_format;
};

struct cs35l43_interface_params cs35l43_interface_p;
#endif

static int cs35l43_exit_hibernate(struct cs35l43_private *cs35l43);
static void cs35l43_pm_runtime_setup(struct cs35l43_private *cs35l43);
static void cs35l43_log_status(struct cs35l43_private *cs35l43);
static int cs35l43_check_dsp_regs(struct cs35l43_private *cs35l43);
static int cs35l43_component_set_sysclk(struct snd_soc_component *component, int clk_id, int source, unsigned int freq, int dir);

static const DECLARE_TLV_DB_RANGE(dig_vol_tlv,
		0, 0, TLV_DB_SCALE_ITEM(TLV_DB_GAIN_MUTE, 0, 1),
		1, 913, TLV_DB_SCALE_ITEM(-10200, 25, 0));

static DECLARE_TLV_DB_SCALE(amp_gain_tlv, 0, 1, 1);

static const struct snd_kcontrol_new dre_ctrl =
	SOC_DAPM_SINGLE("Switch", CS35L43_BLOCK_ENABLES2, 20, 1, 0);

static const struct snd_kcontrol_new amp_enable_ctrl =
	SOC_DAPM_SINGLE("Switch", SND_SOC_NOPM, 0, 1, 0);

static const char * const cs35l43_pcm_sftramp_text[] =  {
	"Off", ".5ms", "1ms", "2ms", "4ms", "8ms", "15ms", "30ms"};

static SOC_ENUM_SINGLE_DECL(pcm_sft_ramp,
			    CS35L43_AMP_CTRL, 0,
			    cs35l43_pcm_sftramp_text);

static const char * const cs35l43_tx_input_texts[] = {
	"Zero", "ASPRX1", "ASPRX2", "VMON", "IMON", "VMON FS2", "IMON FS2",
	"VPMON", "VBSTMON", "DSP", "DSP FS2"};

static const unsigned int cs35l43_tx_input_values[] = {0x00,
						CS35L43_INPUT_SRC_ASPRX1,
						CS35L43_INPUT_SRC_ASPRX2,
						CS35L43_INPUT_SRC_VMON,
						CS35L43_INPUT_SRC_IMON,
						CS35L43_INPUT_SRC_VMON_FS2,
						CS35L43_INPUT_SRC_IMON_FS2,
						CS35L43_INPUT_SRC_VPMON,
						CS35L43_INPUT_SRC_VBSTMON,
						CS35L43_INPUT_DSP_TX5,
						CS35L43_INPUT_DSP_TX6};

static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_asptx1_enum,
				CS35L43_ASPTX1_INPUT,
				0, CS35L43_INPUT_MASK,
				cs35l43_tx_input_texts,
				cs35l43_tx_input_values);

static const struct snd_kcontrol_new asp_tx1_mux =
	SOC_DAPM_ENUM("ASPTX1 SRC", cs35l43_asptx1_enum);

static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_asptx2_enum,
				CS35L43_ASPTX2_INPUT,
				0, CS35L43_INPUT_MASK,
				cs35l43_tx_input_texts,
				cs35l43_tx_input_values);

static const struct snd_kcontrol_new asp_tx2_mux =
	SOC_DAPM_ENUM("ASPTX2 SRC", cs35l43_asptx2_enum);

static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_asptx3_enum,
				CS35L43_ASPTX3_INPUT,
				0, CS35L43_INPUT_MASK,
				cs35l43_tx_input_texts,
				cs35l43_tx_input_values);

static const struct snd_kcontrol_new asp_tx3_mux =
	SOC_DAPM_ENUM("ASPTX3 SRC", cs35l43_asptx3_enum);

static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_asptx4_enum,
				CS35L43_ASPTX4_INPUT,
				0, CS35L43_INPUT_MASK,
				cs35l43_tx_input_texts,
				cs35l43_tx_input_values);

static const struct snd_kcontrol_new asp_tx4_mux =
	SOC_DAPM_ENUM("ASPTX4 SRC", cs35l43_asptx4_enum);

static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_dsprx1_enum,
				CS35L43_DSP1RX1_INPUT,
				0, CS35L43_INPUT_MASK,
				cs35l43_tx_input_texts,
				cs35l43_tx_input_values);

static const struct snd_kcontrol_new dsp_rx1_mux =
	SOC_DAPM_ENUM("DSPRX1 SRC", cs35l43_dsprx1_enum);

static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_dsprx2_enum,
				CS35L43_DSP1RX2_INPUT,
				0, CS35L43_INPUT_MASK,
				cs35l43_tx_input_texts,
				cs35l43_tx_input_values);

static const struct snd_kcontrol_new dsp_rx2_mux =
	SOC_DAPM_ENUM("DSPRX2 SRC", cs35l43_dsprx2_enum);

static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_dsprx3_enum,
				CS35L43_DSP1RX3_INPUT,
				0, CS35L43_INPUT_MASK,
				cs35l43_tx_input_texts,
				cs35l43_tx_input_values);

static const struct snd_kcontrol_new dsp_rx3_mux =
	SOC_DAPM_ENUM("DSPRX3 SRC", cs35l43_dsprx3_enum);

static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_dacpcm_enum,
				CS35L43_DACPCM1_INPUT,
				0, CS35L43_INPUT_MASK,
				cs35l43_tx_input_texts,
				cs35l43_tx_input_values);

static const struct snd_kcontrol_new dacpcm_mux =
	SOC_DAPM_ENUM("PCM Source", cs35l43_dacpcm_enum);

static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_dacpcm2_enum,
				CS35L43_DACPCM2_INPUT,
				0, CS35L43_INPUT_MASK,
				cs35l43_tx_input_texts,
				cs35l43_tx_input_values);

static const struct snd_kcontrol_new dacpcm2_mux =
	SOC_DAPM_ENUM("High Rate PCM Source", cs35l43_dacpcm2_enum);

static const char * const cs35l43_ultrasonic_mode_texts[] = {
	"Disabled", "In Band", "Out of Band"
};
static SOC_ENUM_SINGLE_DECL(cs35l43_ultrasonic_mode_enum, SND_SOC_NOPM, 0,
				cs35l43_ultrasonic_mode_texts);

static const char * const cs35l43_wd_mode_texts[] = {"Normal", "Mute"};
static const unsigned int cs35l43_wd_mode_values[] = {0x0, 0x3};
static SOC_VALUE_ENUM_SINGLE_DECL(cs35l43_dc_wd_mode_enum, CS35L43_ALIVE_DCIN_WD,
			CS35L43_WD_MODE_SHIFT, 0x3,
			cs35l43_wd_mode_texts, cs35l43_wd_mode_values);

#include "cs35l43-cal.c"
static const char * const delta_enum_text[] = {"null", "music", "voice", "movie", "voip", "video", "game", "handsfree", "handset"};
static const struct soc_enum delta_enum = SOC_ENUM_SINGLE_EXT(ARRAY_SIZE(delta_enum_text), delta_enum_text);

static int cs35l43_delta_select_get(struct snd_kcontrol *kcontrol,
			   struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component;
	struct cs35l43_private *cs35l43;

	component = snd_soc_kcontrol_component(kcontrol);
	cs35l43 = snd_soc_component_get_drvdata(component);

	ucontrol->value.integer.value[0] = cs35l43->delta_applied;

	return 0;
}


static int cs35l43_channel_swap_put(struct snd_kcontrol *kcontrol,
				 struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component =
	   snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 =
	   snd_soc_component_get_drvdata(component);
	int val;
	bool booted = cs35l43->dsp.cs_dsp.booted;

	if (booted) {
	  if (ucontrol->value.integer.value[0])
		 val = 0x7fffff;
	  else
		 val = 0;

	  val = cpu_to_be32(val);
	  cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, "INP_CND_CH_BAL", WMFW_ADSP2_XM, 0x5f20e, (void *)&val, sizeof(__be32));
	}

	return 0;
}

static int cs35l43_channel_swap_get(struct snd_kcontrol *kcontrol,
				 struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component =
	   snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 =
	   snd_soc_component_get_drvdata(component);
	int swapped = 0;
	int val;

	if (cs35l43->dsp.cs_dsp.booted) {
	  cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "INP_CND_CH_BAL", WMFW_ADSP2_XM, 0x5f20e, (void *)&val, sizeof(__be32));

	  dev_dbg(cs35l43->dev, "%s: CH_BAL = 0x%08x\n", __func__, be32_to_cpu(val));
	  swapped = (0x7fffff==be32_to_cpu(val)) ? 1 : 0;
	}

	ucontrol->value.integer.value[0] = swapped;

	return 0;
}

static int wm_adsp_cal_ambient_get(struct snd_kcontrol *kcontrol,
				    struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 = snd_soc_component_get_drvdata(component);
	struct wm_adsp *dsp = &cs35l43->dsp;
	int ret, val;

	if (!cs35l43->dsp.cs_dsp.running) {
		ucontrol->value.enumerated.item[0] = 0;
		return 0;
	}
	
	ret = cs35l43_wm_adsp_read_ctl(dsp, "CAL_AMBIENT", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
	if (ret)
		return -EIO;

	//val = be32_to_cpu(val); to compatible with calibration HAL value type
	ucontrol->value.enumerated.item[0] = val;
	dev_dbg(cs35l43->dev, "%s: get cal_ambient = %d, %d\n", __func__, be32_to_cpu(val),cs35l43->ambient);

	return 0;
}

static int wm_adsp_cal_ambient_put(struct snd_kcontrol *kcontrol,
				    struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 = snd_soc_component_get_drvdata(component);
	struct wm_adsp *dsp = &cs35l43->dsp;

	int ret, val;
	cs35l43->ambient = ucontrol->value.enumerated.item[0];
	if (!cs35l43->dsp.cs_dsp.running) {
		dev_err(cs35l43->dev, "%s: DSP is not running\n", __func__);
		return -EPERM;
	}

	val = ucontrol->value.enumerated.item[0];
	val = cpu_to_be32(val);
	ret = cs35l43_wm_adsp_write_ctl(dsp, "CAL_AMBIENT", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
	if (ret)
		dev_err(cs35l43->dev, "%s: Write CAL_AMBIENT, ret=%d\n", __func__, ret);

	dev_dbg(cs35l43->dev, "%s: set cal_ambient = %d\n", __func__, ucontrol->value.enumerated.item[0]);

	return 0;
}

static int wm_adsp_set_cal_r_get(struct snd_kcontrol *kcontrol,
			     struct snd_ctl_elem_value *ucontrol)
{

	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 = snd_soc_component_get_drvdata(component);
	struct wm_adsp *dsp = &cs35l43->dsp;

	int ret, val;
	
	if (!cs35l43->dsp.cs_dsp.running) {
		ucontrol->value.enumerated.item[0] = 0;
		return 0;
	}
	
	ret = cs35l43_wm_adsp_read_ctl(dsp, "CAL_R_INIT", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
	if (ret)
		return -EIO;
	
	val = be32_to_cpu(val);
	ucontrol->value.enumerated.item[0] = val;
	dev_dbg(cs35l43->dev, "%s: get cal_r_init = %d\n", __func__, val);

	return 0;
}

static int wm_adsp_set_cal_r_put(struct snd_kcontrol *kcontrol,
			     struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 = snd_soc_component_get_drvdata(component);
	struct wm_adsp *dsp = &cs35l43->dsp;

	int ret, val;
	cs35l43->calr = ucontrol->value.enumerated.item[0];

	if (!cs35l43->dsp.cs_dsp.running) {
		dev_err(cs35l43->dev, "%s: DSP is not running\n", __func__);
		return -EPERM;
	}

	val = ucontrol->value.enumerated.item[0];
	val = cpu_to_be32(val);
	ret = cs35l43_wm_adsp_write_ctl(dsp, "CAL_R_SEL", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
	if (ret)
		dev_err(cs35l43->dev, "%s: Write CAL_R_SEL, ret=%d\n", __func__, ret);

	dev_dbg(cs35l43->dev, "%s: set cal_r_sel = %d\n", __func__, ucontrol->value.enumerated.item[0]);

	return 0;
}

 static int wm_adsp_get_cal_r_get(struct snd_kcontrol *kcontrol,
					 struct snd_ctl_elem_value *ucontrol)
 {
	 struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	 struct cs35l43_private *cs35l43 = snd_soc_component_get_drvdata(component);
	 struct wm_adsp *dsp = &cs35l43->dsp;

	 int ret, val;
 
	 if (!cs35l43->dsp.cs_dsp.running) {
		 ucontrol->value.enumerated.item[0] = 0;
		 return 0;
	 }
	 
	 ret = cs35l43_wm_adsp_read_ctl(dsp, "CAL_R", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
	 if (ret)
		 return -EIO;
 
	 //val = be32_to_cpu(val);to compatible with calibration HAL value type
	 ucontrol->value.enumerated.item[0] = val;
	 dev_dbg(cs35l43->dev, "%s: get cal_r = %d\n", __func__, be32_to_cpu(val));
 
	 return 0;
 }
 
 static int wm_adsp_get_cal_r_put(struct snd_kcontrol *kcontrol,
					 struct snd_ctl_elem_value *ucontrol)
 {
	 return 0;
 }

static int wm_adsp_cal_status_get(struct snd_kcontrol *kcontrol,
				    struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 = snd_soc_component_get_drvdata(component);
	struct wm_adsp *dsp = &cs35l43->dsp;

	int ret, val;

	if (!cs35l43->dsp.cs_dsp.running) {
		ucontrol->value.enumerated.item[0] = 0;
		return 0;
	}
	
	ret = cs35l43_wm_adsp_read_ctl(dsp, "CAL_STATUS", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
	if (ret)
		return -EIO;

	//val = be32_to_cpu(val); to compatible with calibration HAL value type
	ucontrol->value.enumerated.item[0] = val;
	dev_dbg(cs35l43->dev, "%s: get cal_status = %d\n", __func__, be32_to_cpu(val));

	return 0;
}

static int wm_adsp_cal_status_put(struct snd_kcontrol *kcontrol,
				    struct snd_ctl_elem_value *ucontrol)
{
	return 0;
}

static int wm_adsp_dsp_mode_get(struct snd_kcontrol *kcontrol,
				    struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 = snd_soc_component_get_drvdata(component);
	struct wm_adsp *dsp = &cs35l43->dsp;

	int ret, val;
	
	if (!cs35l43->dsp.cs_dsp.running) {
		ucontrol->value.enumerated.item[0] = 0;
		return 0;
	}
	
	ret = cs35l43_wm_adsp_read_ctl(dsp, "CAL_EN", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
	if (ret)
		return -EIO;

	val = be32_to_cpu(val);
	if (val)
		ucontrol->value.enumerated.item[0] = 2;
	else
		ucontrol->value.enumerated.item[0] = 1;
	dev_info(cs35l43->dev, "%s: DSP is running in mode: %d [1:Play, 2:Calib]\n",
					__func__, ucontrol->value.enumerated.item[0]);
	return 0;
}

static int wm_adsp_dsp_mode_put(struct snd_kcontrol *kcontrol,
				    struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 = snd_soc_component_get_drvdata(component);
	struct wm_adsp *dsp = &cs35l43->dsp;
	struct snd_card *card = dsp->component->card->snd_card;

	struct snd_kcontrol *kctl;
	struct snd_ctl_elem_value uctl;
	char ctl_name[SNDRV_CTL_ELEM_ID_NAME_MAXLEN];
	int ret, val;

	if (!cs35l43->dsp.cs_dsp.running) {
		dev_err(cs35l43->dev, "%s: DSP is not running\n", __func__);
		return -EPERM;
	}

	if (1 == ucontrol->value.enumerated.item[0]) {
		val = cpu_to_be32(0);
                ret = cs35l43_wm_adsp_write_ctl(dsp, "CALIB_FIRST_RUN", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));

		val = cpu_to_be32(0x611);
		ret = cs35l43_wm_adsp_write_ctl(dsp, "PILOT_THRESH", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
		if (ret)
			dev_err(cs35l43->dev, "%s: Write PILOT_THRESH, ret=%d\n", __func__, ret);
		
		val = cpu_to_be32(0);
		ret = cs35l43_wm_adsp_write_ctl(dsp, "CAL_EN", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
		if (ret)
			dev_err(cs35l43->dev, "%s: Write CAL_EN, ret=%d\n", __func__, ret);
	} else if (2 == ucontrol->value.enumerated.item[0]) {
		val = cpu_to_be32(0);
                ret = cs35l43_wm_adsp_write_ctl(dsp, "CALIB_FIRST_RUN", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));

		val = cpu_to_be32(1);
		ret = cs35l43_wm_adsp_write_ctl(dsp, "CAL_EN", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
		if (ret)
			dev_err(cs35l43->dev, "%s: Write CAL_EN, ret=%d\n", __func__, ret);

		val = cpu_to_be32(0);
		ret = cs35l43_wm_adsp_write_ctl(dsp, "PILOT_THRESH", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
		if (ret)
			dev_err(cs35l43->dev, "%s: Write PILOT_THRESH, ret=%d\n", __func__, ret);
		
		val = cpu_to_be32(1);
		ret = cs35l43_wm_adsp_write_ctl(dsp, "CALIB_FIRST_RUN", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
		if (ret)
			dev_err(cs35l43->dev, "%s: Write CALIB_FIRST_RUN, ret=%d\n", __func__, ret);
		

	}

	if (dsp->component->name_prefix)
		snprintf(ctl_name, SNDRV_CTL_ELEM_ID_NAME_MAXLEN, "%s %s", dsp->component->name_prefix, "Reinit");
	else
		snprintf(ctl_name, SNDRV_CTL_ELEM_ID_NAME_MAXLEN, "%s", "Reinit");

	up_write(&card->controls_rwsem);
	kctl = snd_soc_card_get_kcontrol(dsp->component->card, ctl_name);
	down_write(&card->controls_rwsem);

	if (!kctl) {
		dev_err(cs35l43->dev, "Can't find kcontrol %s\n", ctl_name);
		return -EINVAL;
	}

	if (kctl->put) {
		uctl.value.integer.value[0] = 1;
		kctl->put(kctl, &uctl);
	} else {
		dev_err(cs35l43->dev, "Can't write kcontrol %s\n", ctl_name);
		return -EINVAL;
	}
	//read back cal_en value from dsp
	ret = cs35l43_wm_adsp_read_ctl(dsp, "CAL_EN", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&val, sizeof(__be32));
	//original cal_en control value 0 means playback mode, 1 means calibrate mode
	val = be32_to_cpu(val) + 1;
	dev_info(cs35l43->dev, "%s: DSP is running in mode: %d [1:Play, 2:Calib]\n", __func__, val);
	return 0;
}

static void cs35l43_ignore_suspend_widgets(struct snd_soc_component *component)
{
	struct snd_soc_dapm_context *dapm = snd_soc_component_get_dapm(component);
	struct cs35l43_private *cs35l43 = snd_soc_component_get_drvdata(component);
	char widget[32];
#if LINUX_VERSION_CODE > KERNEL_VERSION(5,10,70)
	if (0) {
#else
	if (component->name_prefix) {
#endif
		dev_info(cs35l43->dev,
        	"Linux kernel version <= 5.10.70, using ignore_suspend with name_prefix");
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "AMP Capture");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "AMP Playback");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASPRX1");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASPRX2");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "DSP RX1 Source");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "DSP RX2 Source");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "DSP RX3 Source");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASPTX1");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASPTX2");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASPTX3");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASPTX4");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASP TX1 Source");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASP TX2 Source");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASP TX3 Source");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "ASP TX4 Source");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "TEMPMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "IMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "VMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "VPMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "VBSTMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "PCM Source");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "High Rate PCM Source");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "Hibernate");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "Ultrasonic Mode");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "Main AMP");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "DSP1");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "DSP1 Preload");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "DSP1 Preloader");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "SPK");
		snd_soc_dapm_ignore_suspend(dapm, widget);
		snprintf(widget, sizeof(widget), "%s %s", component->name_prefix, "AMP Enable");
		snd_soc_dapm_ignore_suspend(dapm, widget);
	} else {
		dev_info(cs35l43->dev,
        	"Linux kernel version > 5.10.70, using ignore_suspend WITHOUT name_prefix");
		snd_soc_dapm_ignore_suspend(dapm, "AMP Capture");
		snd_soc_dapm_ignore_suspend(dapm, "AMP Playback");
		snd_soc_dapm_ignore_suspend(dapm, "ASPRX1");
		snd_soc_dapm_ignore_suspend(dapm, "ASPRX2");
		snd_soc_dapm_ignore_suspend(dapm, "DSP RX1 Source");
		snd_soc_dapm_ignore_suspend(dapm, "DSP RX2 Source");
		snd_soc_dapm_ignore_suspend(dapm, "DSP RX3 Source");
		snd_soc_dapm_ignore_suspend(dapm, "ASPTX1");
		snd_soc_dapm_ignore_suspend(dapm, "ASPTX2");
		snd_soc_dapm_ignore_suspend(dapm, "ASPTX3");
		snd_soc_dapm_ignore_suspend(dapm, "ASPTX4");
		snd_soc_dapm_ignore_suspend(dapm, "ASP TX1 Source");
		snd_soc_dapm_ignore_suspend(dapm, "ASP TX2 Source");
		snd_soc_dapm_ignore_suspend(dapm, "ASP TX3 Source");
		snd_soc_dapm_ignore_suspend(dapm, "ASP TX4 Source");
		snd_soc_dapm_ignore_suspend(dapm, "TEMPMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, "IMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, "VMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, "VPMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, "VBSTMON ADC");
		snd_soc_dapm_ignore_suspend(dapm, "PCM Source");
		snd_soc_dapm_ignore_suspend(dapm, "High Rate PCM Source");
		snd_soc_dapm_ignore_suspend(dapm, "Hibernate");
		snd_soc_dapm_ignore_suspend(dapm, "Ultrasonic Mode");
		snd_soc_dapm_ignore_suspend(dapm, "Main AMP");
		snd_soc_dapm_ignore_suspend(dapm, "DSP1");
		snd_soc_dapm_ignore_suspend(dapm, "DSP1 Preload");
		snd_soc_dapm_ignore_suspend(dapm, "DSP1 Preloader");
		snd_soc_dapm_ignore_suspend(dapm, "SPK");
		snd_soc_dapm_ignore_suspend(dapm, "AMP Enable");
	}
}

int cs35l43_apply_calibration(struct snd_soc_dapm_widget *w)
{
    int ret = 0;

	struct snd_soc_component *component =
		snd_soc_dapm_to_component(w->dapm);
	struct cs35l43_private *cs35l43 =
		snd_soc_component_get_drvdata(component);
	struct wm_adsp *dsp = &cs35l43->dsp;
	//the driver cached calibrated value
	__be32 calr;

	if (!cs35l43->dsp.cs_dsp.running) {
		dev_err(cs35l43->dev, "%s: DSP is not running\n", __func__);
		return -EPERM;
	}
	if (cs35l43->calr != 0)
		calr = cpu_to_be32(cs35l43->calr);
	else
		calr = cpu_to_be32(DEFAULT_CALR);
	// apply it to dsp
	ret = cs35l43_wm_adsp_write_ctl(dsp, "CAL_R_SEL", WMFW_ADSP2_XM, CS35L43_ALG_ID_PROTECT_LITE, (void *)&calr, sizeof(__be32));
	if (ret)
		dev_err(cs35l43->dev, "%s: Write CAL_R_SEL, ret=%d\n", __func__, ret);

	dev_info(cs35l43->dev, "%s: set cal_r_sel = %d, default:%d \n", __func__, cs35l43->calr, DEFAULT_CALR);

	return 0;
}


static int cs35l43_apply_delta_tuning(struct cs35l43_private *cs35l43)
{
	const struct firmware *firmware;
	struct wm_adsp *dsp = &cs35l43->dsp;
	int ret = 0;
	char filename[NAME_MAX];

	if (!cs35l43->delta_requested ||
	     cs35l43->delta_applied == cs35l43->delta_requested)
		return 0;

	dev_dbg(cs35l43->dev, "Applying delta file %d\n", cs35l43->delta_requested);
	if ((cs35l43->delta_requested < 0) || (cs35l43->delta_requested >= ARRAY_SIZE(delta_enum_text))) {
		dev_err(cs35l43->dev, "Applying delta file index %d is illegal\n", cs35l43->delta_requested);
		return 0;
	}

	if (dsp->tuning_has_prefix || dsp->component->name_prefix)
		snprintf(filename, NAME_MAX, "%s-%s-delta-%s-spk-prot.bin",
			 dsp->component->name_prefix,
			 dsp->part,
			 delta_enum_text[cs35l43->delta_requested]);
	else
		snprintf(filename, NAME_MAX, "%s-delta-%s-spk-prot.bin",
			 dsp->part,
			 delta_enum_text[cs35l43->delta_requested]);

	ret = request_firmware(&firmware, filename, cs35l43->dev);
	if (ret != 0) {
		dev_err(cs35l43->dev, "Failed to request '%s'\n", filename);
		return -EINVAL;
	}
	mutex_lock(&dsp->cs_dsp.pwr_lock);
	ret = cs_dsp_load_coeff(&dsp->cs_dsp, firmware, filename);
	if (ret)
		dev_err(cs35l43->dev, "Error applying delta file %s: %d\n",
				filename, ret);
	else
		cs35l43->delta_applied = cs35l43->delta_requested;
	mutex_unlock(&dsp->cs_dsp.pwr_lock);

	return ret;
}

static int cs35l43_delta_select_put(struct snd_kcontrol *kcontrol,
			   struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component =
				 snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 =
				 snd_soc_component_get_drvdata(component);
	if (cs35l43->dsp.cs_dsp.running) {
		cs35l43->delta_requested = ucontrol->value.integer.value[0];

		mutex_lock(&cs35l43->hb_lock);

		if (cs35l43->low_pwr_mode == CS35L43_LOW_PWR_MODE_HIBERNATE) {
				if (cs35l43->hibernate_state == CS35L43_HIBERNATE_AWAKE)
					cs35l43_apply_delta_tuning(cs35l43);
		} else {
			cs35l43_apply_delta_tuning(cs35l43);
		}
		mutex_unlock(&cs35l43->hb_lock);
	}
	return 0;
}

static int cs35l43_ultrasonic_mode_get(struct snd_kcontrol *kcontrol,
				   struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component;
	struct cs35l43_private *cs35l43;

	component = snd_soc_dapm_kcontrol_component(kcontrol);
	cs35l43 = snd_soc_component_get_drvdata(component);

	ucontrol->value.integer.value[0] = cs35l43->ultrasonic_mode;

	return 0;
}

static int cs35l43_ultrasonic_mode_put(struct snd_kcontrol *kcontrol,
				   struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component;
	struct cs35l43_private *cs35l43;
	unsigned int mon_rates, rx_rates, tx_rates, high_rate_enable;

	component = snd_soc_dapm_kcontrol_component(kcontrol);
	cs35l43 = snd_soc_component_get_drvdata(component);

	cs35l43->ultrasonic_mode = ucontrol->value.integer.value[0];

	switch (cs35l43->ultrasonic_mode) {
	case CS35L43_ULTRASONIC_MODE_INBAND:
		mon_rates = CS35L43_BASE_RATE;
		rx_rates = CS35L43_HIGH_RATE;
		tx_rates = CS35L43_HIGH_RATE;
		high_rate_enable = 1;

		break;
	case CS35L43_ULTRASONIC_MODE_OUT_OF_BAND:
		mon_rates = CS35L43_BASE_RATE;
		rx_rates = CS35L43_HIGH_RATE;
		tx_rates = CS35L43_HIGH_RATE;
		high_rate_enable = 1;
		break;
	case CS35L43_ULTRASONIC_MODE_DISABLED:
	default:
		mon_rates = CS35L43_BASE_RATE;
		rx_rates = CS35L43_BASE_RATE;
		tx_rates = CS35L43_BASE_RATE;
		high_rate_enable = 0;
		break;
	}

	pm_runtime_get_sync(cs35l43->dev);

	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_RX1,
			CS35L43_DSP_RX1_RATE_MASK,
			rx_rates << CS35L43_DSP_RX1_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_RX1,
			CS35L43_DSP_RX2_RATE_MASK,
			rx_rates << CS35L43_DSP_RX2_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_RX1,
			CS35L43_DSP_RX3_RATE_MASK,
			rx_rates << CS35L43_DSP_RX3_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_RX1,
			CS35L43_DSP_RX4_RATE_MASK,
			mon_rates << CS35L43_DSP_RX4_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_RX2,
			CS35L43_DSP_RX5_RATE_MASK,
			mon_rates << CS35L43_DSP_RX5_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_RX2,
			CS35L43_DSP_RX6_RATE_MASK,
			mon_rates << CS35L43_DSP_RX6_RATE_SHIFT);

	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_TX1,
			CS35L43_DSP_TX1_RATE_MASK,
			tx_rates << CS35L43_DSP_TX1_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_TX1,
			CS35L43_DSP_TX2_RATE_MASK,
			tx_rates << CS35L43_DSP_TX2_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_TX1,
			CS35L43_DSP_TX3_RATE_MASK,
			tx_rates << CS35L43_DSP_TX3_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_TX1,
			CS35L43_DSP_TX4_RATE_MASK,
			tx_rates << CS35L43_DSP_TX4_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_TX2,
			CS35L43_DSP_TX5_RATE_MASK,
			CS35L43_BASE_RATE << CS35L43_DSP_TX5_RATE_SHIFT);
	regmap_update_bits(cs35l43->regmap,
			CS35L43_DSP1_SAMPLE_RATE_TX2,
			CS35L43_DSP_TX6_RATE_MASK,
			tx_rates << CS35L43_DSP_TX6_RATE_SHIFT);

	if (high_rate_enable) {
		regmap_update_bits(cs35l43->regmap, CS35L43_DAC_MSM_CONFIG,
				CS35L43_AMP_PCM_FSX2_EN_MASK,
				CS35L43_AMP_PCM_FSX2_EN_MASK);
		regmap_update_bits(cs35l43->regmap, CS35L43_MONITOR_FILT,
				CS35L43_VIMON_DUAL_RATE_MASK,
				CS35L43_VIMON_DUAL_RATE_MASK);
	} else {
		regmap_update_bits(cs35l43->regmap, CS35L43_DAC_MSM_CONFIG,
				CS35L43_AMP_PCM_FSX2_EN_MASK, 0);
		regmap_update_bits(cs35l43->regmap, CS35L43_MONITOR_FILT,
				CS35L43_VIMON_DUAL_RATE_MASK, 0);
	}

	regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
			CS35L43_MBOX_CMD_AUDIO_REINIT);

	pm_runtime_mark_last_busy(cs35l43->dev);
	pm_runtime_put_autosuspend(cs35l43->dev);

	return 0;
}

static int cs35l43_reinit_get(struct snd_kcontrol *kcontrol,
				   struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = 0;

	return 0;
}

static int cs35l43_reinit_put(struct snd_kcontrol *kcontrol,
				   struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component;
	struct cs35l43_private *cs35l43;
	int ret = 0;

	component = snd_soc_kcontrol_component(kcontrol);
	cs35l43 = snd_soc_component_get_drvdata(component);
	dev_dbg(cs35l43->dev, "%s: Reinit = %ld\n", __func__, ucontrol->value.integer.value[0]);

	if (ucontrol->value.integer.value[0]) {
		pm_runtime_get_sync(cs35l43->dev);

		ret = regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_AUDIO_REINIT);

		pm_runtime_mark_last_busy(cs35l43->dev);
		pm_runtime_put_autosuspend(cs35l43->dev);
	}

	return ret;
}
static const char *virt_text[] = { "None", "Ref"};
static SOC_ENUM_SINGLE_DECL(virt_enum, SND_SOC_NOPM, 2, virt_text);
static const struct snd_kcontrol_new virt_mux =
	SOC_DAPM_ENUM("Virt Connect", virt_enum);

static const struct snd_kcontrol_new ultra_mux =
	SOC_DAPM_ENUM_EXT("Ultrasonic Mode", cs35l43_ultrasonic_mode_enum,
			cs35l43_ultrasonic_mode_get, cs35l43_ultrasonic_mode_put);

static const char * const channel_swap_texts[] = {"Off", "On"};
static SOC_ENUM_SINGLE_DECL(channel_swap_enum, SND_SOC_NOPM, 0,
			  channel_swap_texts);

static const char * const dsp_mode_text[] = {"N/A", "Playback", "Calibration"};
static const struct soc_enum dsp_mode_enum = SOC_ENUM_SINGLE_EXT(ARRAY_SIZE(dsp_mode_text), dsp_mode_text);

#ifdef SMARTPA_I2S_DEBUG
static void cs35l43_interface_params_init(void)
{
	cs35l43_interface_p.sample = SAMPLE_48000;
	cs35l43_interface_p.channel = CHANNEL_TWO;
	cs35l43_interface_p.valid_format = FMTBIT_32;
	cs35l43_interface_p.phy_format = FMTBIT_32;
};

static int cs35l43_interface_sample_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = cs35l43_interface_p.sample;

	return 0;
}

static int cs35l43_interface_sample_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 =snd_soc_component_get_drvdata(component);

	if ((ucontrol->value.integer.value[0] == SAMPLE_8000) ||
		(ucontrol->value.integer.value[0] == SAMPLE_16000) ||
		(ucontrol->value.integer.value[0] == SAMPLE_48000))
		cs35l43_interface_p.sample = ucontrol->value.integer.value[0];
	else
		dev_info(cs35l43->dev, "sampel value invalid\n");

	dev_info(cs35l43->dev, "current sampel value = %d\n", cs35l43_interface_p.sample);

	return 1;
}

static int cs35l43_interface_channel_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = cs35l43_interface_p.channel;

	return 0;
}

static int cs35l43_interface_channel_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 =snd_soc_component_get_drvdata(component);

	if ((ucontrol->value.integer.value[0] == CHANNEL_TWO) ||
		(ucontrol->value.integer.value[0] == CHANNEL_FOUR) ||
		(ucontrol->value.integer.value[0] == CHANNEL_SIX) ||
		(ucontrol->value.integer.value[0] == CHANNEL_EIGHT))
		cs35l43_interface_p.channel = ucontrol->value.integer.value[0];
	else
		dev_info(cs35l43->dev, "channel value invalid\n");

	dev_info(cs35l43->dev, "current channel value = %d\n", cs35l43_interface_p.channel);

	return 1;
}

static int cs35l43_interface_phyformat_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = cs35l43_interface_p.phy_format;

	return 0;
}

static int cs35l43_interface_phyformat_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 =snd_soc_component_get_drvdata(component);

	if ((ucontrol->value.integer.value[0] == FMTBIT_16) ||
		(ucontrol->value.integer.value[0] == FMTBIT_24) ||
		(ucontrol->value.integer.value[0] == FMTBIT_32))
		cs35l43_interface_p.phy_format = ucontrol->value.integer.value[0];
	else
		dev_info(cs35l43->dev, "phy_format value invalid\n");

	dev_info(cs35l43->dev, "current phy_format value = %d\n", cs35l43_interface_p.phy_format);

	return 1;
}

static int cs35l43_interface_valid_format_get(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = cs35l43_interface_p.valid_format;

	return 0;
}

static int cs35l43_interface_valid_format_put(struct snd_kcontrol *kcontrol,
				struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private *cs35l43 =snd_soc_component_get_drvdata(component);

	if ((ucontrol->value.integer.value[0] == FMTBIT_16) ||
		(ucontrol->value.integer.value[0] == FMTBIT_24) ||
		(ucontrol->value.integer.value[0] == FMTBIT_32))
		cs35l43_interface_p.valid_format = ucontrol->value.integer.value[0];
	else
		dev_info(cs35l43->dev, "valid_format value invalid\n");

	dev_info(cs35l43->dev, "current valid_format value = %d\n", cs35l43_interface_p.valid_format);

	return 1;
}
#endif

static int cs35l43_rcv_switch_pinctrl_get(struct snd_kcontrol *kcontrol,
				    struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private	*cs35l43 = snd_soc_component_get_drvdata(component);
	if(cs35l43->bind_product && !strcmp(cs35l43->bind_product, "dijun")){
		ucontrol->value.integer.value[0] = 0;
		if (cs35l43->cs35l43_rcv_pinctrl && cs35l43->enable_rcv_pin_control)
			ucontrol->value.integer.value[0] = cs35l43->enable_rcv_switch;
	}
	return 0;
}

static int cs35l43_rcv_switch_pinctrl_put(struct snd_kcontrol *kcontrol,
				    struct snd_ctl_elem_value *ucontrol)
{
	struct snd_soc_component *component = snd_soc_kcontrol_component(kcontrol);
	struct cs35l43_private	*cs35l43 = snd_soc_component_get_drvdata(component);

	//pa_dbg_trace(trace_pa_event, "%s enter", __func__);
	if(cs35l43->bind_product && !strcmp(cs35l43->bind_product, "dijun")){
		cs35l43->enable_rcv_switch = ucontrol->value.integer.value[0];
		if (cs35l43->cs35l43_rcv_pinctrl && cs35l43->enable_rcv_pin_control) {
			int ret = 0;
			if (cs35l43->enable_rcv_switch) {
				dev_info(cs35l43->dev, "%s: enable_rcv_switch %d, rcv switch gpio pull up\n", __func__,
						cs35l43->enable_rcv_switch);
				ret = pinctrl_select_state(cs35l43->cs35l43_rcv_pinctrl,
						cs35l43->pinctrl_state[0]);
			} else {
				dev_info(cs35l43->dev, "%s: enable_rcv_switch %d, rcv switch gpio pull down\n", __func__,
						cs35l43->enable_rcv_switch);
				ret = pinctrl_select_state(cs35l43->cs35l43_rcv_pinctrl,
						cs35l43->pinctrl_state[1]);
			}
			if(ret){
				dev_err(cs35l43->dev, "%s: rcv switch gpio select %d fail \n", __func__,
						cs35l43->enable_rcv_switch);
			}
		}
	}
	//pa_dbg_trace(trace_pa_event, "%s exit", __func__);
    return 0;
}

static const struct snd_kcontrol_new cs35l43_aud_controls[] = {
	SOC_SINGLE("DC Watchdog Enable", CS35L43_ALIVE_DCIN_WD,
			CS35L43_DCIN_WD_EN_SHIFT, 1, 0),
	SOC_SINGLE("DC Watchdog Threshold", CS35L43_ALIVE_DCIN_WD,
			CS35L43_DCIN_WD_THLD_SHIFT, 0x28, 0),
	SOC_SINGLE("DC Watchdog Duration", CS35L43_ALIVE_DCIN_WD,
			CS35L43_DCIN_WD_DUR_SHIFT, 0x7, 0),
	SOC_ENUM("DC Watchdog Mode", cs35l43_dc_wd_mode_enum),
	SOC_SINGLE_RANGE_TLV("Digital PCM Volume", CS35L43_AMP_CTRL,
			CS35L43_AMP_VOL_PCM_SHIFT, 0, 0x391, 0,
			dig_vol_tlv),
	SOC_SINGLE_TLV("Amp Gain", CS35L43_AMP_GAIN,
			CS35L43_AMP_GAIN_PCM_SHIFT, 20, 0,
			amp_gain_tlv),
	SOC_SINGLE_EXT("Reinit", SND_SOC_NOPM, 0, 1, 0,
			cs35l43_reinit_get, cs35l43_reinit_put),
	SOC_ENUM("PCM Soft Ramp", pcm_sft_ramp),
	SOC_SINGLE_RANGE("ASPTX1 Slot Position", CS35L43_ASP_FRAME_CONTROL1, 0, 0, 7, 0),
	SOC_SINGLE_RANGE("ASPTX2 Slot Position", CS35L43_ASP_FRAME_CONTROL1, 8, 0, 7, 0),
	SOC_SINGLE_RANGE("ASPTX3 Slot Position", CS35L43_ASP_FRAME_CONTROL1, 16, 0, 7, 0),
	SOC_SINGLE_RANGE("ASPTX4 Slot Position", CS35L43_ASP_FRAME_CONTROL1, 24, 0, 7, 0),
	SOC_SINGLE_RANGE("ASPRX1 Slot Position", CS35L43_ASP_FRAME_CONTROL5, 0, 0, 7, 0),
	SOC_SINGLE_RANGE("ASPRX2 Slot Position", CS35L43_ASP_FRAME_CONTROL5, 8, 0, 7, 0),
	SOC_SINGLE_RANGE("ASPRX3 Slot Position", CS35L43_ASP_FRAME_CONTROL5, 16, 0, 7, 0),
	SOC_ENUM_EXT("Delta Select", delta_enum, cs35l43_delta_select_get, cs35l43_delta_select_put),
	WM_ADSP2_PRELOAD_SWITCH("DSP1", 1),
	WM_ADSP_FW_CONTROL("DSP1", 0),
	SOC_ENUM_EXT("Channel Swap", channel_swap_enum,
		cs35l43_channel_swap_get, cs35l43_channel_swap_put),
	SOC_SINGLE("Noise Gate", CS35L43_NG_CONFIG, 0, 0x3FFF, 0),
	/*calibrating ambient get/set, cal_r get/set, dsp mode(playback or calibrate) get/set */
	SOC_SINGLE_EXT("DSP Set CAL_AMBIENT", SND_SOC_NOPM, 0, 0xFFFFFF, 0,
				wm_adsp_cal_ambient_get, wm_adsp_cal_ambient_put),
	SOC_SINGLE_EXT("DSP Set CAL_R", SND_SOC_NOPM, 0, 0xFFFFFF, 0,
			   wm_adsp_set_cal_r_get, wm_adsp_set_cal_r_put),
	SOC_SINGLE_EXT("DSP Get CAL_R", SND_SOC_NOPM, 0, 0xFFFFFF, 0,
			   wm_adsp_get_cal_r_get, wm_adsp_get_cal_r_put),
	SOC_SINGLE_EXT("DSP Get CAL_STATUS", SND_SOC_NOPM, 0, 0xFFFFFF, 0,
			   wm_adsp_cal_status_get, wm_adsp_cal_status_put),
	SOC_ENUM_EXT("DSP Mode", dsp_mode_enum, wm_adsp_dsp_mode_get, wm_adsp_dsp_mode_put),
#ifdef SMARTPA_I2S_DEBUG
	SOC_SINGLE_EXT("Interface Sample", SND_SOC_NOPM, 0, SAMPLE_48000, 0,
		cs35l43_interface_sample_get, cs35l43_interface_sample_put),
	SOC_SINGLE_EXT("Interface Channel", SND_SOC_NOPM, 0, CHANNEL_EIGHT, 0,
		cs35l43_interface_channel_get, cs35l43_interface_channel_put),
	SOC_SINGLE_EXT("Interface Physical Formatbit", SND_SOC_NOPM, 0, FMTBIT_32, 0,
		cs35l43_interface_phyformat_get, cs35l43_interface_phyformat_put),
	SOC_SINGLE_EXT("Interface Valid Formatbit", SND_SOC_NOPM, 0, FMTBIT_32, 0,
		cs35l43_interface_valid_format_get, cs35l43_interface_valid_format_put),
#endif
	SOC_SINGLE_EXT("Enable RCV Pin Control", SND_SOC_NOPM, 0, 1, 0,
			cs35l43_rcv_switch_pinctrl_get, cs35l43_rcv_switch_pinctrl_put),
/*
	SND_SOC_BYTES_TLV("AMP WR Registers", REG_VALUE_SIZE,
                     cs35l43_rw_registers_get, cs35l43_rw_registers_put),
*/
};
static int cs35l43_dsp_preload_ev(struct snd_soc_dapm_widget *w,
		struct snd_kcontrol *kcontrol, int event);
static int cs35l43_dsp_audio_ev(struct snd_soc_dapm_widget *w,
		struct snd_kcontrol *kcontrol, int event);
static int cs35l43_main_amp_event(struct snd_soc_dapm_widget *w,
		struct snd_kcontrol *kcontrol, int event);

static int cs35l43_write_seq_elem_update(struct cs35l43_write_seq_elem *write_seq_elem,
						unsigned int addr, unsigned int value)
{
	switch (write_seq_elem->operation) {
	case CS35L43_POWER_SEQ_OP_WRITE_REG_FULL:
		write_seq_elem->words[0] = (addr & 0xFFFF0000) >> 16;
		write_seq_elem->words[1] = ((addr & 0xFFFF) << 8) |
						((value & 0xFF000000) >> 24);
		write_seq_elem->words[2] = (value & 0xFFFFFF);

		break;
	case CS35L43_POWER_SEQ_OP_WRITE_REG_ADDR8:
		write_seq_elem->words[0] = (CS35L43_POWER_SEQ_OP_WRITE_REG_ADDR8 << 16) |
						((addr & 0xFF) << 8) |
						((value & 0xFF000000) >> 24);
		write_seq_elem->words[1] = (value & 0xFFFFFF);
		break;
	case CS35L43_POWER_SEQ_OP_WRITE_REG_L16:
		write_seq_elem->words[0] = (CS35L43_POWER_SEQ_OP_WRITE_REG_L16 << 16) |
						((addr & 0xFFFF00) >> 8);
		write_seq_elem->words[1] = ((addr & 0xFF) << 16) | (value & 0xFFFF);
		break;
	default:
		break;
	}

	return 0;
}

static int cs35l43_write_seq_add(struct cs35l43_private *cs35l43,
				struct cs35l43_write_seq *sequence,
				unsigned int update_reg, unsigned int update_value,
				bool read)
{
	struct device *dev = cs35l43->dev;
	u32 *buf, *op_words, addr = 0, prev_addr = 0, value = 0;
	u8 operation;
	unsigned int i, j, num_words, ret = 0;
	struct cs35l43_write_seq_elem *write_seq_elem;

	buf = kzalloc(sizeof(u32) * sequence->length, GFP_KERNEL);
	if (!buf) {
		dev_err(cs35l43->dev, "%s: failed to alloc write seq\n",
			__func__);
		return -ENOMEM;
	}

	ret = cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, sequence->name,
			WMFW_ADSP2_XM, CS35L43_ALG_ID_PM, (void *)buf,
			sequence->length * sizeof(u32));
	if (ret != 0) {
		dev_err(dev, "%s: Failed to read control\n", __func__);
		goto exit;
	}

	for (i = 0; i < sequence->length; i++) {
		buf[i] = be32_to_cpu(buf[i]);
		//dev_dbg(dev, "%s[%d] = 0x%x\n", sequence->name, i, buf[i]);
	}

	list_for_each_entry(write_seq_elem, &sequence->list_head, list) {
		switch (write_seq_elem->operation) {
		case CS35L43_POWER_SEQ_OP_WRITE_REG_FULL:
			addr = ((write_seq_elem->words[0] & 0xFFFF) << 16) |
				((write_seq_elem->words[1] & 0xFFFF00) >> 8);
			value = ((write_seq_elem->words[1] & 0xFF) << 24) |
				(write_seq_elem->words[2] & 0xFFFFFF);
			break;
		case CS35L43_POWER_SEQ_OP_WRITE_REG_ADDR8:
			addr = (prev_addr & 0xFFFFFF00) |
				((write_seq_elem->words[0] & 0xFF00) >> 8);
			value = ((write_seq_elem->words[0] & 0xFF) << 24) |
				(write_seq_elem->words[1] & 0xFFFFFF);
			break;
		case CS35L43_POWER_SEQ_OP_WRITE_REG_L16:
			addr = ((write_seq_elem->words[0] & 0xFFFF) << 8) |
				((write_seq_elem->words[1] & 0xFF0000) >> 16);
			value = (write_seq_elem->words[1] & 0xFFFF);
			break;
		default:
			break;
		}
		dev_dbg(dev, "write seq elem: addr=0x%x, prev_addr=0x%x, val=0x%x\n",
								addr, prev_addr, value);
		prev_addr = addr;

		if (addr == update_reg) {
			if (read)
				regmap_read(cs35l43->regmap, addr, &update_value);

			dev_dbg(dev, "%s: Updating register 0x%x with value 0x%x\n",
					__func__, addr, update_value);
			cs35l43_write_seq_elem_update(write_seq_elem, update_reg, update_value);
			memcpy(buf + write_seq_elem->offset, write_seq_elem->words,
					write_seq_elem->size * sizeof(u32));
			goto write_exit;
		}
	}

	i = 0;
	while (i < sequence->length) {
		operation = (buf[i] & CS35L43_POWER_SEQ_OP_MASK) >>
			CS35L43_POWER_SEQ_OP_SHIFT;

		if (operation == CS35L43_POWER_SEQ_OP_END)
			break;

		/* get num words for given operation */
		for (j = 0; j < CS35L43_POWER_SEQ_NUM_OPS; j++) {
			if (cs35l43_write_seq_op_sizes[j][0] == operation) {
				num_words = cs35l43_write_seq_op_sizes[j][1];
				break;
			}
		}

		i += num_words;
	}

	if (operation != CS35L43_POWER_SEQ_OP_END ||
		i + CS35L43_POWER_SEQ_OP_WRITE_REG_FULL_WORDS +
		CS35L43_POWER_SEQ_OP_END_WORDS > sequence->length) {
		dev_err(dev, "WRITE SEQ END_OF_SCRIPT not found or sequence full\n");
		ret = -E2BIG;
		goto exit;
	}

	write_seq_elem = devm_kzalloc(dev, sizeof(*write_seq_elem), GFP_KERNEL);
	if (!write_seq_elem) {
		ret = -ENOMEM;
		goto exit;
	}

	write_seq_elem->size = CS35L43_POWER_SEQ_OP_WRITE_REG_FULL_WORDS;
	write_seq_elem->offset = i;
	write_seq_elem->operation = CS35L43_POWER_SEQ_OP_WRITE_REG_FULL;

	op_words = kzalloc(write_seq_elem->size * sizeof(u32), GFP_KERNEL);
	if (!op_words) {
		ret =  -ENOMEM;
		goto err_elem;
	}

	write_seq_elem->words = op_words;

	if (read)
		regmap_read(cs35l43->regmap, update_reg, &update_value);

	cs35l43_write_seq_elem_update(write_seq_elem, update_reg, update_value);
	list_add_tail(&write_seq_elem->list, &sequence->list_head);

	sequence->num_ops++;

	memcpy(&buf[i], op_words, write_seq_elem->size * sizeof(u32));

	dev_dbg(dev, "%s: Added register 0x%x with value 0x%x\n",
			__func__, update_reg, update_value);
	for (i = 0; i < write_seq_elem->size; i++)
		dev_dbg(dev, "elem[%d]: 0x%x\n", i, write_seq_elem->words[i]);

	buf[write_seq_elem->offset + write_seq_elem->size] = 0xFFFFFFFF;

write_exit:
	for (i = 0; i < sequence->length; i++) {
		//dev_dbg(dev, "%s[%d] = 0x%x\n", sequence->name, i, buf[i]);
		buf[i] = cpu_to_be32(buf[i]);
	}

	ret = cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, sequence->name,
		WMFW_ADSP2_XM, CS35L43_ALG_ID_PM, (void *)buf,
		sequence->length * sizeof(u32));
	goto exit;

err_elem:
	kfree(write_seq_elem);
exit:
	kfree(buf);
	return ret;
}

static int cs35l43_write_seq_update(struct cs35l43_private *cs35l43,
					struct cs35l43_write_seq *sequence)
{
	struct device *dev = cs35l43->dev;
	u32 *buf;
	u32 addr = 0, prev_addr = 0, value = 0, reg_value = 0;
	unsigned int ret = 0, i;
	struct cs35l43_write_seq_elem *write_seq_elem;

	dev_dbg(dev, "%s: begin to update sequencer\n", __func__);
	buf = kzalloc(sizeof(u32) * sequence->length, GFP_KERNEL);
	if (!buf) {
		dev_err(cs35l43->dev, "%s: failed to alloc write seq\n",
			__func__);
		return -ENOMEM;
	}

	ret = cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, sequence->name,
			WMFW_ADSP2_XM, CS35L43_ALG_ID_PM, (void *)buf,
			sequence->length * sizeof(u32));
	if (ret != 0) {
		dev_err(dev, "%s: Failed to read control\n", __func__);
		goto err_free;
	}

	for (i = 0; i < sequence->length; i++) {
		buf[i] = be32_to_cpu(buf[i]);
		dev_dbg(dev, "%s[%d] = 0x%x\n", sequence->name, i, buf[i]);
	}

	dev_dbg(dev, "%s num ops: %d\n", sequence->name, sequence->num_ops);
	dev_dbg(dev, "offset\tsize\twords\n");
	list_for_each_entry(write_seq_elem, &sequence->list_head, list) {
		switch (write_seq_elem->operation) {
		case CS35L43_POWER_SEQ_OP_WRITE_REG_FULL:
			addr = ((write_seq_elem->words[0] & 0xFFFF) << 16) |
				((write_seq_elem->words[1] & 0xFFFF00) >> 8);
			value = ((write_seq_elem->words[1] & 0xFF) << 24) |
				(write_seq_elem->words[2] & 0xFFFFFF);
			break;
		case CS35L43_POWER_SEQ_OP_WRITE_REG_ADDR8:
			addr = (prev_addr & 0xFFFFFF00) |
				((write_seq_elem->words[0] & 0xFF00) >> 8);
			value = ((write_seq_elem->words[0] & 0xFF) << 24) |
				(write_seq_elem->words[1] & 0xFFFFFF);
			break;
		case CS35L43_POWER_SEQ_OP_WRITE_REG_L16:
			addr = ((write_seq_elem->words[0] & 0xFFFF) << 8) |
				((write_seq_elem->words[1] & 0xFF0000) >> 16);
			value = (write_seq_elem->words[1] & 0xFFFF);
			break;
		default:
			break;
		}
		dev_dbg(dev, "write seq elem: addr=0x%x, prev_addr=0x%x, val=0x%x\n",
								addr, prev_addr, value);
		prev_addr = addr;

		regmap_read(cs35l43->regmap, addr, &reg_value);

		if (reg_value != value && addr != CS35L43_TEST_KEY_CTRL &&
					cs35l43_readable_reg(dev, addr)) {
			dev_dbg(dev,
				"%s: Updating register 0x%x with value 0x%x\t(prev value: 0x%x)\n",
					__func__, addr, reg_value, value);
			cs35l43_write_seq_elem_update(write_seq_elem, addr, reg_value);
			memcpy(buf + write_seq_elem->offset, write_seq_elem->words,
					write_seq_elem->size * sizeof(u32));
			for (i = 0; i < write_seq_elem->size; i++)
				dev_dbg(dev, "elem[%d]: 0x%x\n", i, write_seq_elem->words[i]);
		}
	}

	for (i = 0; i < sequence->length; i++) {
		dev_dbg(dev, "%s[%d] = 0x%x\n", sequence->name, i, buf[i]);
		buf[i] = cpu_to_be32(buf[i]);
	}

	ret = cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, sequence->name,
			WMFW_ADSP2_XM, CS35L43_ALG_ID_PM, (void *)buf,
			sequence->length * sizeof(u32));

err_free:
	kfree(buf);
	return ret;

}

static int cs35l43_write_seq_init(struct cs35l43_private *cs35l43,
					struct cs35l43_write_seq *sequence)
{
	struct device *dev = cs35l43->dev;
	u32 *buf, *op_words;
	u8 operation;
	unsigned int i, j, num_words, ret = 0;
	struct cs35l43_write_seq_elem *write_seq_elem;

	INIT_LIST_HEAD(&sequence->list_head);
	sequence->num_ops = 0;
	dev_dbg(dev, "%s: begin to init sequencer\n", __func__);

	buf = kzalloc(sizeof(u32) * sequence->length, GFP_KERNEL);
	if (!buf) {
		dev_err(cs35l43->dev, "%s: failed to alloc write seq\n",
			__func__);
		return -ENOMEM;
	}

	ret = cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, sequence->name,
			WMFW_ADSP2_XM, CS35L43_ALG_ID_PM, (void *)buf,
			sequence->length * sizeof(u32));
	if (ret != 0) {
		dev_err(dev, "%s: Failed to read control\n", __func__);
		goto err_free;
	}


	for (i = 0; i < sequence->length; i++) {
		buf[i] = be32_to_cpu(buf[i]);
		dev_dbg(dev, "%s[%d] = 0x%x\n", sequence->name, i, buf[i]);
	}

	i = 0;
	while (i < sequence->length) {
		operation = (buf[i] & CS35L43_POWER_SEQ_OP_MASK) >>
			CS35L43_POWER_SEQ_OP_SHIFT;

		if (operation == CS35L43_POWER_SEQ_OP_END)
			break;

		/* get num words for given operation */
		for (j = 0; j < CS35L43_POWER_SEQ_NUM_OPS; j++) {
			if (cs35l43_write_seq_op_sizes[j][0] == operation) {
				num_words = cs35l43_write_seq_op_sizes[j][1];
				break;
			}
		}

		if (j == CS35L43_POWER_SEQ_NUM_OPS) {
			dev_err(dev, "Failed to determine op size\n");
			ret = -EINVAL;
			goto err_free;
		}

		op_words = kzalloc(num_words * sizeof(u32), GFP_KERNEL);
		if (!op_words) {
			ret = -ENOMEM;
			goto err_free;
		}

		memcpy(op_words, &buf[i], num_words * sizeof(u32));

		write_seq_elem = devm_kzalloc(dev, sizeof(*write_seq_elem), GFP_KERNEL);
		if (!write_seq_elem) {
			ret = -ENOMEM;
			goto err_parse;
		}

		write_seq_elem->size = num_words;
		write_seq_elem->offset = i;
		write_seq_elem->operation = operation;
		write_seq_elem->words = op_words;
		list_add_tail(&write_seq_elem->list, &sequence->list_head);

		sequence->num_ops++;
		i += num_words;
	}

	dev_dbg(dev, "%s num ops: %d\n", sequence->name, sequence->num_ops);
	dev_dbg(dev, "offset\tsize\twords\n");
	list_for_each_entry(write_seq_elem, &sequence->list_head, list) {
		dev_dbg(dev, "0x%04X\t%d", write_seq_elem->offset,
							write_seq_elem->size);
		for (j = 0; j < write_seq_elem->size; j++)
			dev_dbg(dev, "0x%08X", *(write_seq_elem->words + j));
	}

	if (operation != CS35L43_POWER_SEQ_OP_END) {
		dev_err(dev, "WRITE SEQ END_OF_SCRIPT not found\n");
		ret = -E2BIG;
	}

	kfree(buf);
	return ret;

err_parse:
	kfree(op_words);
err_free:
	kfree(buf);
	return ret;
}

static int cs35l43_dsp_reset(struct cs35l43_private *cs35l43)
{
	struct snd_soc_dapm_context *dapm = snd_soc_component_get_dapm(cs35l43->component);
	struct snd_soc_dapm_widget fake_dapm_widget = {.dapm = dapm};

	unsigned int val = 0;
	int ret, retry = 10;

	if (!dapm || !cs35l43->component || !cs35l43->dsp.cs_dsp.booted)
		return -EINVAL;

	dev_info(cs35l43->dev, "%s\n", __func__);

	if (pm_runtime_enabled(cs35l43->dev))
		pm_runtime_get_sync(cs35l43->dev);

	regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_PREVENT_HIBERNATE);
	regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_AUDIO_PAUSE);
	usleep_range(5000, 5100);

	/* Disable DSP and reset state variables */
	regmap_write(cs35l43->regmap, CS35L43_DSP1_CCM_CORE_CONTROL, 0x80);
	regmap_write(cs35l43->regmap, CS35L43_PWRMGT_CTL, 0);

	/* Disable WDT */
	regmap_write(cs35l43->regmap, CS35L43_DSP1_WDT_CONTROL, 0x111000);

	/* Clear WDT status */
	regmap_write(cs35l43->regmap, CS35L43_DSP1_WDT_STATUS, 0x03);

	ret = cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, "CALL_RAM_INIT", WMFW_ADSP2_XM,
				cs35l43->dsp.cs_dsp.fw_id,
				&val, sizeof(u32));
	if (ret < 0)
		dev_err(cs35l43->dev, "Failed to clear CALL_RAM_INIT: %d\n", ret);

	ret = cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, "HALO_STATE", WMFW_ADSP2_XM,
				cs35l43->dsp.cs_dsp.fw_id,
				&val, sizeof(u32));
	if (ret < 0)
		dev_err(cs35l43->dev, "Failed to clear HALO_STATE: %d\n", ret);

	ret = cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, "AUDIO_STATE", WMFW_ADSP2_XM, 0x5f212,
				&val, sizeof(u32));
	if (ret < 0)
		dev_err(cs35l43->dev, "Failed to clear AUDIO_STATE: %d\n", ret);

	regmap_write(cs35l43->regmap, CS35L43_DSP1_MPU_LOCK_STATE, 0x5555);
	regmap_write(cs35l43->regmap, CS35L43_DSP1_MPU_LOCK_STATE, 0xAAAA);

	regmap_read(cs35l43->regmap, CS35L43_DSP1_MPU_XM_VIO_STATUS, &val);
	regmap_write(cs35l43->regmap, CS35L43_DSP1_MPU_XM_VIO_STATUS, val);
	regmap_read(cs35l43->regmap, CS35L43_DSP1_MPU_YM_VIO_STATUS, &val);
	regmap_write(cs35l43->regmap, CS35L43_DSP1_MPU_YM_VIO_STATUS, val);
	regmap_read(cs35l43->regmap, CS35L43_DSP1_MPU_PM_VIO_STATUS, &val);
	regmap_write(cs35l43->regmap, CS35L43_DSP1_MPU_PM_VIO_STATUS, val);

	regmap_write(cs35l43->regmap, CS35L43_DSP1_CCM_CORE_CONTROL, 0x281);

	do {
		usleep_range(10000, 10100);
		cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "HALO_STATE",
			WMFW_ADSP2_XM, cs35l43->dsp.cs_dsp.fw_id, &val, sizeof(u32));
		val = be32_to_cpu(val);
		dev_info(cs35l43->dev, "halo_state: %x\n", val);
	} while (val != 2 && retry-- >= 0);

	if (retry < 0)
		dev_err(cs35l43->dev, "%s: Cold boot failed\n", __func__);

	regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_PREVENT_HIBERNATE);
	regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_AUDIO_PAUSE);
	usleep_range(5000, 5100);

	cs35l43_log_status(cs35l43);

	/* Disable WDT */
	regmap_write(cs35l43->regmap, CS35L43_DSP1_WDT_CONTROL, 0x111000);

	/* Clear WDT status */
	regmap_write(cs35l43->regmap, CS35L43_DSP1_WDT_STATUS, 0x03);

	val = 0;
	ret = cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, "AUDIO_STATE", WMFW_ADSP2_XM, 0x5f212,
				&val, sizeof(u32));
	if (ret < 0)
		dev_err(cs35l43->dev, "Failed to clear AUDIO_STATE: %d\n", ret);


	regmap_write(cs35l43->regmap, CS35L43_DSP1_CCM_CORE_CONTROL, 0x80);

	val = cpu_to_be32(1);
	ret = cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, "CALL_RAM_INIT", WMFW_ADSP2_XM,
				cs35l43->dsp.cs_dsp.fw_id,
				&val, sizeof(u32));
	if (ret < 0)
		dev_err(cs35l43->dev, "Failed to set CALL_RAM_INIT: %d\n", ret);

	cs35l43->dsp.preloaded = 0;
	cs35l43_dsp_audio_ev(&fake_dapm_widget, NULL, SND_SOC_DAPM_PRE_PMD);
	cs35l43_main_amp_event(&fake_dapm_widget, NULL, SND_SOC_DAPM_POST_PMD);
	cs35l43_dsp_preload_ev(&fake_dapm_widget, NULL, SND_SOC_DAPM_PRE_PMD);
	regmap_write(cs35l43->regmap, CS35L43_GLOBAL_ENABLES, 0);
	usleep_range(5000, 5100);
	cs35l43_dsp_preload_ev(&fake_dapm_widget, NULL, SND_SOC_DAPM_PRE_PMU);
	cs35l43_dsp_preload_ev(&fake_dapm_widget, NULL, SND_SOC_DAPM_POST_PMU);
	cs35l43_dsp_audio_ev(&fake_dapm_widget, NULL, SND_SOC_DAPM_POST_PMU);
	cs35l43_main_amp_event(&fake_dapm_widget, NULL, SND_SOC_DAPM_POST_PMU);
	cs35l43->dsp.preloaded = 1;

	if (cs35l43_check_dsp_regs(cs35l43) != 0)
		dev_err(cs35l43->dev, "Failed to reset DSP\n");
	else
		cs35l43->reset_times++;

	if (pm_runtime_enabled(cs35l43->dev))
		pm_runtime_put_autosuspend(cs35l43->dev);

	return ret;
}

static void cs35l43_error_work(struct work_struct *wk)
{
	struct cs35l43_private *cs35l43;

	cs35l43 = container_of(wk, struct cs35l43_private, err_work);

	mutex_lock(&cs35l43->err_lock);
	cs35l43_dsp_reset(cs35l43);
	mutex_unlock(&cs35l43->err_lock);
}

static int cs35l43_dsp_preload_ev(struct snd_soc_dapm_widget *w,
		       struct snd_kcontrol *kcontrol, int event)
{
	struct snd_soc_component *component =
		snd_soc_dapm_to_component(w->dapm);
	struct cs35l43_private *cs35l43 =
		snd_soc_component_get_drvdata(component);

	dev_dbg(cs35l43->dev, "%s: event = 0x%x, dsp preloaded = %d, dsp running = %d\n",
		__func__, event, cs35l43->dsp.preloaded, cs35l43->dsp.cs_dsp.running);

	switch (event) {
	case SND_SOC_DAPM_PRE_PMU:
		if (cs35l43->dsp.cs_dsp.booted)
			return 0;
		if (cs35l43->limit_spi_clock) {
			regmap_update_bits(cs35l43->regmap,
					   CS35L43_REFCLK_INPUT,
					   CS35L43_PLL_FORCE_EN_MASK,
					   CS35L43_PLL_FORCE_EN_MASK);
			cs35l43->limit_spi_clock(cs35l43, false);
		}
		cs35l43_wm_adsp_early_event(w, kcontrol, event);
		break;
	case SND_SOC_DAPM_POST_PMU:
		if (cs35l43->dsp.cs_dsp.running)
			return 0;
		regmap_write(cs35l43->regmap, CS35L43_PWRMGT_CTL, CS35L43_MEM_RDY);
		cs35l43_wm_adsp_event(w, kcontrol, event);

		if (cs35l43->low_pwr_mode == CS35L43_LOW_PWR_MODE_STANDBY)
			regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_PREVENT_HIBERNATE);


		cs35l43->first_event = 0;
		cs35l43->delta_applied = 0;
		if (cs35l43->limit_spi_clock) {
			cs35l43->limit_spi_clock(cs35l43, true);
			regmap_update_bits(cs35l43->regmap,
					   CS35L43_REFCLK_INPUT,
					   CS35L43_PLL_FORCE_EN_MASK,
					   0);
		}
		break;
	case SND_SOC_DAPM_PRE_PMD:
		if (cs35l43->dsp.preloaded)
			return 0;

		cs35l43_wm_adsp_early_event(w, kcontrol, event);
		cs35l43_wm_adsp_event(w, kcontrol, event);
		cs35l43->hibernate_state = CS35L43_HIBERNATE_NOT_LOADED;
		break;
	default:
		break;
	}

	return 0;
}

static int cs35l43_dsp_audio_ev(struct snd_soc_dapm_widget *w,
		       struct snd_kcontrol *kcontrol, int event)
{
	struct snd_soc_component *component =
		snd_soc_dapm_to_component(w->dapm);
	struct cs35l43_private *cs35l43 =
		snd_soc_component_get_drvdata(component);
	unsigned int audio_state;
	unsigned int val;

	dev_dbg(cs35l43->dev, "%s: event = 0x%x start \n", __func__, event);

	if (!cs35l43->dsp.cs_dsp.running)
		return 0;

	switch (event) {
	case SND_SOC_DAPM_POST_PMU:

		if (!cs35l43->first_event) {
			regmap_update_bits(cs35l43->regmap, CS35L43_IRQ1_MASK_1,
				CS35L43_DSP_VIRTUAL2_MBOX_WR_EINT1_MASK, 0);
			//apply calibration value
			cs35l43_apply_calibration(w);
			val = cpu_to_be32(1);
			cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, "ALLOW_ACT_BOOT",
						WMFW_ADSP2_XM, 0x5f224, &val, sizeof(u32));
			cs35l43->first_event = true;
		}

		regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
				CS35L43_MBOX_CMD_AUDIO_PLAY);
		usleep_range(2000, 2200);
		cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "AUDIO_STATE",
			WMFW_ADSP2_XM, 0x5f212, &audio_state, sizeof(u32));
		audio_state = be32_to_cpu(audio_state);
		dev_info(cs35l43->dev, "PMU audio state post: 0x%x\n", audio_state);
		if (audio_state != CS35L43_AUDIO_STATE_WAITING &&
			audio_state != CS35L43_AUDIO_STATE_RUNNING &&
			audio_state != CS35L43_AUDIO_STATE_RAMPDOWN &&
			audio_state != CS35L43_AUDIO_STATE_AUX_NG_MUTED)
			dev_err(cs35l43->dev, "Failed to set MBOX cmd PLAY\n");
		break;
	case SND_SOC_DAPM_PRE_PMD:
		regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
				CS35L43_MBOX_CMD_AUDIO_PAUSE);
		usleep_range(2000, 2200);
		cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "AUDIO_STATE",
			WMFW_ADSP2_XM, 0x5f212, &audio_state, sizeof(u32));
		audio_state = be32_to_cpu(audio_state);
		dev_info(cs35l43->dev, "PMD audio state post: 0x%x\n", audio_state);
		if (audio_state != CS35L43_AUDIO_STATE_READY &&
			audio_state != CS35L43_AUDIO_STATE_RUNNING &&
			audio_state != CS35L43_AUDIO_STATE_RAMPDOWN)
			dev_err(cs35l43->dev, "Failed to set MBOX cmd PAUSE\n");
		break;
	default:
		break;
	}

	return 0;
}

static int cs35l43_check_dsp_regs(struct cs35l43_private *cs35l43)
{
	int ret = 0;
	unsigned int val;

	ret = cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "HALO_STATE", WMFW_ADSP2_XM,
				cs35l43->dsp.cs_dsp.fw_id,
				&val, sizeof(u32));
	if (ret < 0) {
		dev_err(cs35l43->dev, "Failed to read HALO_STATE\n");
		return ret;
	}

	val = be32_to_cpu(val);
	if (val != 2) {
		dev_err(cs35l43->dev, "%s: Error HALO_STATE = %u\n", __func__, val);
		return -EINVAL;
	}

	ret = cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "ERROR", WMFW_ADSP2_XM, 0x5f212,
				&val, sizeof(u32));
	if (ret < 0) {
		dev_err(cs35l43->dev, "Failed to read AUDIO_SYSTEM ERROR\n");
		return ret;
	}

	val = be32_to_cpu(val);
	if (val != 0) {
		dev_err(cs35l43->dev, "%s: Error AUDIO_SYSTEM ERROR = %u\n", __func__, val);
		return -EINVAL;
	}

	regmap_read(cs35l43->regmap, CS35L43_DSP1_SCRATCH1, &val);
	if (val)
		ret = -EINVAL;
	regmap_read(cs35l43->regmap, CS35L43_DSP1_SCRATCH2, &val);
	if (val)
		ret = -EINVAL;
	regmap_read(cs35l43->regmap, CS35L43_DSP1_SCRATCH3, &val);
	if (val)
		ret = -EINVAL;
	regmap_read(cs35l43->regmap, CS35L43_DSP1_SCRATCH4, &val);
	if (val)
		ret = -EINVAL;
	if (ret) {
		dev_err(cs35l43->dev, "%s: Error DSP SCRATCH\n", __func__);
		return ret;
	}

	return 0;
}

static int cs35l43_log_dsp_err(struct cs35l43_private *cs35l43)
{
	int i;
	unsigned int reg;
	struct cs35l43_dsp_reg regs[] = {
		{ "PM_CUR_STATE",	CS35L43_ALG_ID_PM },
		{ "AUDIO_STATE",	0x5f212 },
		{ "ERROR",		0x5f212 },
		{ "HALO_STATE",		cs35l43->dsp.cs_dsp.fw_id },
		{ "HALO_HEARTBEAT",	cs35l43->dsp.cs_dsp.fw_id },
		{ "AUDIO_BLK_SIZE",	cs35l43->dsp.cs_dsp.fw_id },
		{ "RAM_INIT_COUNT",	0x5f224 },
		{ "HIBER_COUNT",	0x5f224 },
		{ "WDT_WARN_COUNT",	0x5f224 },
		{ "MIPS_OVERRUN_FLG",	0x5f224 },
		{ "INVALID_STRM_CNT",	0x5f224 },
		{ "ACT_BOOT_CNT",	0x5f224 },
		{ "BOOT_TIN0",		0x5f224 },
		{ "BOOT_LR0",		0x5f224 },
		{ "BOOT_TIN1",		0x5f224 },
		{ "BOOT_LR1",		0x5f224 },
		{ "BOOT_CTX",		0x5f224 },
		{ "BOOT_SP",		0x5f224 } };


	dev_info(cs35l43->dev, "%s\n", __func__);

	for (i = 0; i < ARRAY_SIZE(regs); i++) {
		cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, regs[i].name,
				WMFW_ADSP2_XM, regs[i].id, &reg, sizeof(u32));
		dev_info(cs35l43->dev, "%s (0x%x): 0x%x\n",
				regs[i].name, regs[i].id, reg);
	}

	regmap_read(cs35l43->regmap, CS35L43_DSP1_MPU_XM_VIO_STATUS, &reg);
	dev_info(cs35l43->dev, "%s: CS35L43_DSP1_MPU_XM_VIO_STATUS 0x%x\n", __func__, reg);
	regmap_read(cs35l43->regmap, CS35L43_DSP1_MPU_YM_VIO_STATUS, &reg);
	dev_info(cs35l43->dev, "%s: CS35L43_DSP1_MPU_YM_VIO_STATUS 0x%x\n", __func__, reg);
	regmap_read(cs35l43->regmap, CS35L43_DSP1_MPU_PM_VIO_STATUS, &reg);
	dev_info(cs35l43->dev, "%s: CS35L43_DSP1_MPU_PM_VIO_STATUS 0x%x\n", __func__, reg);
	regmap_read(cs35l43->regmap, DSP1_STREAM_ARB_IRQ1_CONFIG_2, &reg);
	dev_info(cs35l43->dev, "%s: DSP1_STREAM_ARB_IRQ1_CONFIG_2 0x%x\n", __func__, reg);
	regmap_read(cs35l43->regmap, DSP1_STREAM_ARB_IRQ2_CONFIG_2, &reg);
	dev_info(cs35l43->dev, "%s: DSP1_STREAM_ARB_IRQ2_CONFIG_2 0x%x\n", __func__, reg);

	return 0;
}
static void cs35l43_pll_config(struct cs35l43_private *cs35l43)
{

	regmap_update_bits(cs35l43->regmap, CS35L43_REFCLK_INPUT,
			CS35L43_PLL_OPEN_LOOP_MASK,
			CS35L43_PLL_OPEN_LOOP_MASK);
	regmap_update_bits(cs35l43->regmap, CS35L43_REFCLK_INPUT,
			CS35L43_PLL_REFCLK_FREQ_MASK,
			cs35l43->extclk_cfg << CS35L43_PLL_REFCLK_FREQ_SHIFT);
	regmap_update_bits(cs35l43->regmap, CS35L43_REFCLK_INPUT,
			CS35L43_PLL_REFCLK_EN_MASK, 0);
	regmap_update_bits(cs35l43->regmap, CS35L43_REFCLK_INPUT,
			CS35L43_PLL_REFCLK_SEL_MASK, cs35l43->clk_id);
	regmap_update_bits(cs35l43->regmap, CS35L43_REFCLK_INPUT,
			CS35L43_PLL_OPEN_LOOP_MASK,
			0);
	regmap_update_bits(cs35l43->regmap, CS35L43_REFCLK_INPUT,
			CS35L43_PLL_REFCLK_EN_MASK,
			CS35L43_PLL_REFCLK_EN_MASK);
}

static int cs35l43_check_mailbox(struct cs35l43_private *cs35l43)
{
	unsigned int *mbox;
	unsigned int write_ptr, read_ptr, read_idx, write_idx, type, msg;
	int i, ret;

	mbox = kmalloc_array(8, sizeof(*mbox), GFP_KERNEL);
	if (!mbox)
		return -ENOMEM;

	regmap_bulk_read(cs35l43->regmap, CS35L43_DSP_MBOX_1, mbox, 8);
	for (i = 0; i < 8; i++)
		dev_dbg(cs35l43->dev, "mbox[%d]: 0x%x\n", i + 1, mbox[i]);

	ret = cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "QUEUE_WT",
		WMFW_ADSP2_XM, CS35L43_ALG_ID_MAILBOX, &write_ptr, sizeof(u32));
	if (ret < 0)
		return ret;
	ret = cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "QUEUE_RD",
		WMFW_ADSP2_XM, CS35L43_ALG_ID_MAILBOX, &read_ptr, sizeof(u32));
	if (ret < 0)
		return ret;

	write_ptr = be32_to_cpu(write_ptr);
	read_ptr = be32_to_cpu(read_ptr);

	dev_dbg(cs35l43->dev, "QUEUE_WT: 0x%x\n", write_ptr);
	dev_dbg(cs35l43->dev, "QUEUE_RD: 0x%x\n", read_ptr);
	read_idx = (read_ptr & 0x1F) / 4;
	write_idx = (write_ptr & 0x1F) / 4;

	if (write_idx == 0 || write_idx == read_idx)
		goto exit;

	do {
		dev_info(cs35l43->dev, "MESSAGE: 0x%x\n", mbox[read_idx]);

		type = mbox[read_idx] >> 24;
		msg = mbox[read_idx];

		switch (type) {
		case CS35L43_MBOX_TYPE_PWR:
			if (msg == CS35L43_MBOX_MSG_AWAKE)
				dev_info(cs35l43->dev, "AWAKE\n");
			break;
		case CS35L43_MBOX_TYPE_SYS:
			if (msg == CS35L43_MBOX_MSG_ACK)
				dev_info(cs35l43->dev, "ACK\n");
			break;
		case CS35L43_MBOX_TYPE_AUDIO:
			break;
		case CS35L43_MBOX_TYPE_ERROR:
			dev_err(cs35l43->dev, "Mailbox error: 0x%x\n", msg);
			cs35l43_log_dsp_err(cs35l43);
			break;
		case CS35L43_MBOX_TYPE_MEM_VAL:
			dev_err(cs35l43->dev, "Memory Validation error: 0x%x\n", msg);
			cs35l43_log_dsp_err(cs35l43);
			break;
		case CS35L43_MBOX_TYPE_EVENT:
			dev_info(cs35l43->dev, "Mailbox Event: 0x%x\n", msg);
			break;
		case CS35L43_MBOX_TYPE_WDT:
			dev_info(cs35l43->dev, "WDT Warn: 0x%x\n", msg);
			break;
		default:
			dev_err(cs35l43->dev, "Unknown msg type: 0x%x\n", type);
		}

		read_idx++;
		read_idx = read_idx % 8;
		if (read_idx == 0)
			read_idx++;
	}  while (read_idx != write_idx);

	write_ptr = cpu_to_be32(write_ptr);
	cs35l43_wm_adsp_write_ctl(&cs35l43->dsp, "QUEUE_RD",
		WMFW_ADSP2_XM, CS35L43_ALG_ID_MAILBOX, &write_ptr, sizeof(u32));

exit:
	kfree(mbox);
	return 0;
}

static void cs35l43_mbox_work(struct work_struct *wk)
{
	struct cs35l43_private *cs35l43;

	cs35l43 = container_of(wk, struct cs35l43_private, mbox_work);

	cs35l43_check_mailbox(cs35l43);
}
static const struct reg_sequence cs35l43_pup_patch[] = {
	{0x00000040, 0x00000055},
	{0x00000040, 0x000000AA},
	{0x00002084, 0x000F1AA0},
	{0x00000040, 0x000000CC},
	{0x00000040, 0x00000033},
};

static const struct reg_sequence cs35l43_pdn_patch[] = {
	{0x00000040, 0x00000055},
	{0x00000040, 0x000000AA},
	{0x00002084, 0x000F1AA3},
	{0x00000040, 0x000000CC},
	{0x00000040, 0x00000033},
};

static void cs35l43_log_status(struct cs35l43_private *cs35l43)
{
	unsigned int pm_state, audio_state, reg;

	dev_info(cs35l43->dev, "%s\n", __func__);

	cs35l43_check_mailbox(cs35l43);

	cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "PM_CUR_STATE",
		WMFW_ADSP2_XM, CS35L43_ALG_ID_PM, &pm_state, sizeof(u32));
	cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "AUDIO_STATE",
		WMFW_ADSP2_XM, 0x5f212, &audio_state, sizeof(u32));

	dev_info(cs35l43->dev, "PM_STATE: 0x%x\tAUDIO_STATE: 0x%x\n",
			       pm_state, audio_state);

	cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "INVALID_STRM_CNT",
		WMFW_ADSP2_XM, 0x5f224, &reg, sizeof(u32));
	dev_info(cs35l43->dev, "INVALID_STRM_CNT: %x\n", reg);

	cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "ACT_BOOT_CNT",
		WMFW_ADSP2_XM, 0x5f224, &reg, sizeof(u32));
	dev_info(cs35l43->dev, "ACT_BOOT_CNT: %x\n", reg);

	regmap_read(cs35l43->regmap, CS35L43_DACPCM1_INPUT, &reg);
	dev_info(cs35l43->dev, "DACPCM1_INPUT: 0x%x\n", reg);

	regmap_read(cs35l43->regmap, CS35L43_AMP_GAIN, &reg);
	dev_info(cs35l43->dev, "AMP_GAIN: 0x%x\n", reg);

	regmap_read(cs35l43->regmap, CS35L43_AMP_CTRL, &reg);
	dev_info(cs35l43->dev, "AMP_CTRL: 0x%x\n", reg);

	regmap_read(cs35l43->regmap, CS35L43_IRQ1_EINT_1, &reg);
	dev_info(cs35l43->dev, "IRQ1_EINT1: 0x%x\n", reg);
}
static int cs35l43_enter_hibernate(struct cs35l43_private *cs35l43)
{
	unsigned int pm_state, audio_state;

	if (cs35l43->hibernate_state != CS35L43_HIBERNATE_AWAKE)
		return 0;

	dev_info(cs35l43->dev, "%s\n", __func__);

	regmap_write(cs35l43->regmap, CS35L43_IRQ1_MASK_1, 0xFFFFFFFF);
	regmap_write(cs35l43->regmap, CS35L43_IRQ1_MASK_2, 0xFFFFFFFF);
	regmap_write(cs35l43->regmap, CS35L43_IRQ1_MASK_3, 0xFFFFFFFF);
	if (cs35l43->limit_spi_clock)
		regmap_write(cs35l43->regmap, CS35L43_WAKESRC_CTL,
						CS35L43_WKSRC_SPI);
	else
		regmap_write(cs35l43->regmap, CS35L43_WAKESRC_CTL,
						CS35L43_WKSRC_I2C);

	cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "PM_CUR_STATE",
		WMFW_ADSP2_XM, CS35L43_ALG_ID_PM, &pm_state, sizeof(u32));
	cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "AUDIO_STATE",
		WMFW_ADSP2_XM, 0x5f212, &audio_state, sizeof(u32));

	dev_dbg(cs35l43->dev, "PM_STATE: 0x%x\tAUDIO_STATE: 0x%x\n",
			       pm_state, audio_state);
	if (cs35l43->write_seq_initialized)
		cs35l43_write_seq_update(cs35l43, &cs35l43->power_on_seq);

	//regmap_write(cs35l43->regmap, CS35L43_GLOBAL_ENABLES, 0);

	regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_ALLOW_HIBERNATE);
	regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_HIBERNATE);

	cs35l43->hibernate_state = CS35L43_HIBERNATE_STANDBY;
	/* Do changes in cache during hibernation */
	regcache_cache_only(cs35l43->regmap, true);
	regcache_mark_dirty(cs35l43->regmap);

	return 0;
}

static int cs35l43_exit_hibernate(struct cs35l43_private *cs35l43)
{
	int timeout = 10, ret  = 0;
	unsigned int status;

	if (cs35l43->hibernate_state != CS35L43_HIBERNATE_STANDBY &&
		cs35l43->hibernate_state != CS35L43_HIBERNATE_UPDATE)
		return 0;

	dev_info(cs35l43->dev, "%s\n", __func__);

	regcache_cache_only(cs35l43->regmap, false);

	do {
		ret = regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_WAKEUP);
	} while (ret < 0 && timeout-- > 0);


	if (timeout == 0)
		dev_err(cs35l43->dev, "Timeout at MBOX_CMD_WAKEUP\n");
	else if (ret == 0)
		dev_info(cs35l43->dev, "%s wakeup command success: %d\n",
						__func__, 10 - timeout);

	regmap_write(cs35l43->regmap, CS35L43_DSP_VIRTUAL1_MBOX_1,
					CS35L43_MBOX_CMD_PREVENT_HIBERNATE);
	dev_info(cs35l43->dev, "%s, set cmd exit hibernate\n", __func__);

	usleep_range(2000, 2100);

	ret = regmap_read(cs35l43->regmap, CS35L43_PWRMGT_STS, &status);
	if (ret < 0 || !(status & CS35L43_WKSRC_STS_MASK))
		dev_err(cs35l43->dev, "Error during wakeup, PWRMGT_STS = 0x%x\n", status);

	/* PM_CUR_STATE should be non-zero */
	cs35l43_wm_adsp_read_ctl(&cs35l43->dsp, "PM_CUR_STATE",
		WMFW_ADSP2_XM, CS35L43_ALG_ID_PM, &status, sizeof(u32));
	if (!status)
		dev_err(cs35l43->dev, "Error during wakeup, PM_CUR_STATE = 0x%x\n", status);
	dev_info(cs35l43->dev, "%s, get pm current state, 0x%x\n", __func__, status);

	/* First MBOX outbound message should be AWAKE = CMD_WAKEUP */
	ret = regmap_read(cs35l43->regmap, CS35L43_DSP_MBOX_2, &status);
	if (ret < 0 || (status != CS35L43_MBOX_CMD_WAKEUP))
		dev_err(cs35l43->dev, "Error during wakeup, MBOX2 = 0x%x\n", status);
	dev_info(cs35l43->dev, "%s, get mbox status is wakeup,  0x%x\n", __func__, status);

	/*
	 * At this point FW applies register values stored in the sequencer
	 * Do sync to apply register values changed in cache during hibernation
	 */
	regcache_sync_region(cs35l43->regmap,  CS35L43_DEVID,
					CS35L43_MIXER_NGATE_CH2_CFG);
	dev_info(cs35l43->dev, "%s, sync all cached registers\n", __func__);

	/* Update write seq with values that could have changed in the cache */
	if (cs35l43->write_seq_initialized)
		cs35l43_write_seq_update(cs35l43, &cs35l43->power_on_seq);

	cs35l43->hibernate_state = CS35L43_HIBERNATE_AWAKE;

	regmap_write(cs35l43->regmap, CS35L43_IRQ1_MASK_1, 0xFFFFFFFF);
	regmap_update_bits(cs35l43->regmap, CS35L43_IRQ1_MASK_1,
				CS35L43_AMP_ERR_EINT1_MASK |
				CS35L43_BST_SHORT_ERR_EINT1_MASK |
				CS35L43_BST_DCM_UVP_ERR_EINT1_MASK |
				CS35L43_BST_OVP_ERR_EINT1_MASK |
				CS35L43_DSP_VIRTUAL2_MBOX_WR_EINT1_MASK |
				CS35L43_DC_WATCHDOG_IRQ_RISE_EINT1_MASK |
				CS35L43_WKSRC_STATUS6_EINT1_MASK |
				CS35L43_WKSRC_STATUS_ANY_EINT1_MASK, 0);
	regmap_write(cs35l43->regmap, CS35L43_IRQ1_MASK_2, 0xFFFFFFFF);
	regmap_update_bits(cs35l43->regmap, CS35L43_IRQ1_MASK_2,
				CS35L43_PLL_UNLOCK_FLAG_RISE_EINT1_MASK |
				CS35L43_PLL_LOCK_EINT1_MASK, 0);
	regmap_write(cs35l43->regmap, CS35L43_IRQ1_MASK_3, 0xFFFFFFFF);
	regmap_update_bits(cs35l43->regmap, CS35L43_IRQ1_MASK_3,
				CS35L43_DSP1_NMI_ERR_EINT1_MASK |
				CS35L43_DSP1_MPU_ERR_EINT1_MASK |
				CS35L43_DSP1_STRM_ARB_ERR_EINT1_MASK, 0);

	regmap_multi_reg_write_bypassed(cs35l43->regmap,
				cs35l43_pdn_patch,
				ARRAY_SIZE(cs35l43_pdn_patch));
	dev_info(cs35l43->dev, "%s finished\n", __func__);

	return 0;
}

int cs35l43_suspend_runtime(struct device *dev)
{
	struct cs35l43_private *cs35l43 = dev_get_drvdata(dev);
	int i, ret = 0;

	dev_dbg(cs35l43->dev, "%s\n", __func__);

	mutex_lock(&cs35l43->hb_lock);

	if (!cs35l43->write_seq_initialized && cs35l43->first_event &&
						cs35l43->dsp.cs_dsp.running) {
		cs35l43->power_on_seq.name = "PM_PWR_ON_SEQ";
		cs35l43->power_on_seq.length = CS35L43_POWER_SEQ_MAX_WORDS;
		ret = cs35l43_write_seq_init(cs35l43, &cs35l43->power_on_seq);
		if (ret == -EINVAL) {
			/* Fall back to control used before 7.15.3 */
			cs35l43->power_on_seq.name = "POWER_ON_SEQUENCE";
			ret = cs35l43_write_seq_init(cs35l43,
							&cs35l43->power_on_seq);
		}

		if (ret)
			goto err;

		cs35l43_write_seq_update(cs35l43, &cs35l43->power_on_seq);

		for (i = 0; i < ARRAY_SIZE(cs35l43_hibernate_update_regs); i++) {
			if (cs35l43_hibernate_update_regs[i] == 0)
				break;
			cs35l43_write_seq_add(cs35l43, &cs35l43->power_on_seq,
					cs35l43_hibernate_update_regs[i],
					0, true);
		}

		cs35l43->write_seq_initialized = true;
	}
	if (cs35l43->hibernate_state == CS35L43_HIBERNATE_NOT_LOADED &&
						cs35l43->dsp.cs_dsp.running)
		cs35l43->hibernate_state = CS35L43_HIBERNATE_AWAKE;

	if (cs35l43->dsp.cs_dsp.running)
		ret = cs35l43_enter_hibernate(cs35l43);
err:
	mutex_unlock(&cs35l43->hb_lock);
	dev_dbg(cs35l43->dev, "%s finished, ret = %d, hibernate state = %d\n",
		__func__, ret, cs35l43->hibernate_state);
	return ret;
}
EXPORT_SYMBOL_GPL(cs35l43_suspend_runtime);

int cs35l43_resume_runtime(struct device *dev)
{
	struct cs35l43_private *cs35l43 = dev_get_drvdata(dev);
	int ret = 0;

	dev_dbg(cs35l43->dev, "%s\n", __func__);

	mutex_lock(&cs35l43->hb_lock);
	if (cs35l43->dsp.cs_dsp.running)
		ret = cs35l43_exit_hibernate(cs35l43);
	mutex_unlock(&cs35l43->hb_lock);
	dev_dbg(cs35l43->dev, "%s finished, ret = %d, hibernate state = %d\n",
		__func__, ret, cs35l43->hibernate_state);

	return ret;
}
EXPORT_SYMBOL_GPL(cs35l43_resume_runtime);

static int cs35l43_hibernate_dapm(struct snd_soc_dapm_widget *w,
		struct snd_kcontrol *kcontrol, int event)
{
	struct snd_soc_component *component =
		snd_soc_dapm_to_component(w->dapm);
	struct cs35l43_private *cs35l43 =
		snd_soc_component_get_drvdata(component);
	int ret = 0;

	if (cs35l43->low_pwr_mode == CS35L43_LOW_PWR_MODE_STANDBY)
		return 0;

	dev_dbg(cs35l43->dev, "%s: event = 0x%x\n", __func__, event);

	switch (event) {
	case SND_SOC_DAPM_PRE_PMU:
		if (pm_runtime_suspended(cs35l43->dev)) {
			dev_info(cs35l43->dev, "resume from hibernate dapm\n");
			pm_runtime_resume(cs35l43->dev);
		}
		break;

	default:
		dev_err(cs35l43->dev, "Invalid event = 0x%x\n", event);
		ret = -EINVAL;
	}
	return ret;
}

static int cs35l43_main_amp_event(struct snd_soc_dapm_widget *w,
		struct snd_kcontrol *kcontrol, int event)
{
	struct snd_soc_component *component =
				snd_soc_dapm_to_component(w->dapm);
	struct cs35l43_private *cs35l43 =
				snd_soc_component_get_drvdata(component);
	int ret = 0;

	dev_dbg(cs35l43->dev, "%s: event = 0x%x, reset times = %d\n", __func__, event, cs35l43->reset_times);

	switch (event) {
	case SND_SOC_DAPM_POST_PMU:
		if (cs35l43->dsp.cs_dsp.running)
			cs35l43_apply_delta_tuning(cs35l43);
		regmap_multi_reg_write_bypassed(cs35l43->regmap,
					cs35l43_pup_patch,
					ARRAY_SIZE(cs35l43_pup_patch));
		regmap_write(cs35l43->regmap, CS35L43_GLOBAL_ENABLES, 1);
		regmap_update_bits(cs35l43->regmap, CS35L43_BLOCK_ENABLES,
				CS35L43_AMP_EN_MASK, CS35L43_AMP_EN_MASK);
		if (cs35l43->limit_spi_clock)
			cs35l43->limit_spi_clock(cs35l43, false);

		//cs35l43_log_status(cs35l43);
		break;
	case SND_SOC_DAPM_POST_PMD:
		if (cs35l43->limit_spi_clock)
			cs35l43->limit_spi_clock(cs35l43, true);
		regmap_update_bits(cs35l43->regmap, CS35L43_BLOCK_ENABLES,
				CS35L43_AMP_EN_MASK, 0);

		//if (cs35l43->low_pwr_mode == CS35L43_LOW_PWR_MODE_STANDBY) {
			regmap_multi_reg_write_bypassed(cs35l43->regmap,
					cs35l43_pdn_patch,
					ARRAY_SIZE(cs35l43_pdn_patch));
			usleep_range(1000, 1100);
			regmap_write(cs35l43->regmap, CS35L43_GLOBAL_ENABLES, 0);
		//}

		break;
	default:
		dev_err(cs35l43->dev, "Invalid event = 0x%x\n", event);
		ret = -EINVAL;
	}
	return ret;
}

static const struct snd_soc_dapm_widget cs35l43_dapm_widgets[] = {

	SND_SOC_DAPM_OUT_DRV_E("Main AMP", SND_SOC_NOPM, 0, 0, NULL, 0,
			cs35l43_main_amp_event,
			SND_SOC_DAPM_POST_PMD |	SND_SOC_DAPM_POST_PMU),
	SND_SOC_DAPM_SUPPLY("Hibernate",  SND_SOC_NOPM, 0, 0,
			    cs35l43_hibernate_dapm, SND_SOC_DAPM_PRE_PMU),
	SND_SOC_DAPM_OUTPUT("SPK"),

	SND_SOC_DAPM_SPK("DSP1 Preload", NULL),
	SND_SOC_DAPM_SUPPLY_S("DSP1 Preloader", 100,
				SND_SOC_NOPM, 0, 0, cs35l43_dsp_preload_ev,
				SND_SOC_DAPM_PRE_PMU | SND_SOC_DAPM_POST_PMU |
				SND_SOC_DAPM_PRE_PMD),
	SND_SOC_DAPM_OUT_DRV_E("DSP1", SND_SOC_NOPM, 0, 0, NULL, 0,
				cs35l43_dsp_audio_ev, SND_SOC_DAPM_POST_PMU |
				SND_SOC_DAPM_PRE_PMD),

	SND_SOC_DAPM_AIF_IN("ASPRX1", NULL, 0, CS35L43_ASP_ENABLES1,
					CS35L43_ASP_RX1_EN_SHIFT, 0),
	SND_SOC_DAPM_AIF_IN("ASPRX2", NULL, 0, CS35L43_ASP_ENABLES1,
					CS35L43_ASP_RX2_EN_SHIFT, 0),
	SND_SOC_DAPM_AIF_OUT("ASPTX1", NULL, 0, CS35L43_ASP_ENABLES1,
					CS35L43_ASP_TX1_EN_SHIFT, 0),
	SND_SOC_DAPM_AIF_OUT("ASPTX2", NULL, 0, CS35L43_ASP_ENABLES1,
					CS35L43_ASP_TX2_EN_SHIFT, 0),
	SND_SOC_DAPM_AIF_OUT("ASPTX3", NULL, 0, CS35L43_ASP_ENABLES1,
					CS35L43_ASP_TX3_EN_SHIFT, 0),
	SND_SOC_DAPM_AIF_OUT("ASPTX4", NULL, 0, CS35L43_ASP_ENABLES1,
					CS35L43_ASP_TX4_EN_SHIFT, 0),

	SND_SOC_DAPM_MUX("ASPTX Ref", SND_SOC_NOPM, 0, 0, &virt_mux),

	SND_SOC_DAPM_MUX("ASP TX1 Source", SND_SOC_NOPM, 0, 0, &asp_tx1_mux),
	SND_SOC_DAPM_MUX("ASP TX2 Source", SND_SOC_NOPM, 0, 0, &asp_tx2_mux),
	SND_SOC_DAPM_MUX("ASP TX3 Source", SND_SOC_NOPM, 0, 0, &asp_tx3_mux),
	SND_SOC_DAPM_MUX("ASP TX4 Source", SND_SOC_NOPM, 0, 0, &asp_tx4_mux),
	SND_SOC_DAPM_MUX("DSP RX1 Source", SND_SOC_NOPM, 0, 0, &dsp_rx1_mux),
	SND_SOC_DAPM_MUX("DSP RX2 Source", SND_SOC_NOPM, 0, 0, &dsp_rx2_mux),
	SND_SOC_DAPM_MUX("DSP RX3 Source", SND_SOC_NOPM, 0, 0, &dsp_rx3_mux),
	SND_SOC_DAPM_MUX("PCM Source", SND_SOC_NOPM, 0, 0, &dacpcm_mux),
	SND_SOC_DAPM_MUX("High Rate PCM Source", SND_SOC_NOPM, 0, 0, &dacpcm2_mux),
	SND_SOC_DAPM_MUX("Ultrasonic Mode", SND_SOC_NOPM, 0, 0, &ultra_mux),

	SND_SOC_DAPM_ADC("VMON ADC", NULL, CS35L43_BLOCK_ENABLES,
					CS35L43_VMON_EN_SHIFT, 0),
	SND_SOC_DAPM_ADC("IMON ADC", NULL, CS35L43_BLOCK_ENABLES,
					CS35L43_IMON_EN_SHIFT, 0),
	SND_SOC_DAPM_ADC("VPMON ADC", NULL, CS35L43_BLOCK_ENABLES,
					CS35L43_VPMON_EN_SHIFT, 0),
	SND_SOC_DAPM_ADC("VBSTMON ADC", NULL, CS35L43_BLOCK_ENABLES,
					CS35L43_VBSTMON_EN_SHIFT, 0),
	SND_SOC_DAPM_ADC("TEMPMON ADC", NULL, CS35L43_BLOCK_ENABLES,
					CS35L43_TEMPMON_EN_SHIFT, 0),
	SND_SOC_DAPM_SWITCH("AMP Enable", SND_SOC_NOPM, 0, 1, &amp_enable_ctrl),
	SND_SOC_DAPM_SWITCH("DRE", SND_SOC_NOPM, 0, 0, &dre_ctrl),
};

static const struct snd_soc_dapm_route cs35l43_audio_map[] = {


	{ "DSP1", NULL, "DSP1 Preloader" },
	{ "DSP1 Preload", NULL, "DSP1 Preloader" },

	{"DSP1", NULL, "DSP RX1 Source"},
	{"DSP1", NULL, "DSP RX2 Source"},
	{"DSP1", NULL, "DSP RX3 Source"},

	{"PCM Source", "ASPRX1", "ASPRX1"},
	{"PCM Source", "ASPRX2", "ASPRX2"},
	{"PCM Source", "DSP", "DSP1"},
	{"PCM Source", "DSP FS2", "DSP1"},
	{"High Rate PCM Source", "ASPRX1", "ASPRX1"},
	{"High Rate PCM Source", "ASPRX2", "ASPRX2"},
	{"High Rate PCM Source", "DSP", "DSP1"},
	{"High Rate PCM Source", "DSP FS2", "DSP1"},
	{"Ultrasonic Mode", "In Band", "High Rate PCM Source"},
	{"Ultrasonic Mode", "Out of Band", "High Rate PCM Source"},
	{"Main AMP", NULL, "Ultrasonic Mode"},
	{"Main AMP", NULL, "PCM Source"},
	{"SPK", NULL, "Main AMP"},
	{"SPK", NULL, "Hibernate"},

	{"VMON ADC", NULL, "DRE"},
	{"DRE", "Switch", "SPK"},

	{"ASP TX1 Source", "ASPRX1", "ASPRX1"},
	{"ASP TX2 Source", "ASPRX1", "ASPRX1"},
	{"ASP TX3 Source", "ASPRX1", "ASPRX1"},
	{"ASP TX4 Source", "ASPRX1", "ASPRX1"},
	{"DSP RX1 Source", "ASPRX1", "ASPRX1"},
	{"DSP RX2 Source", "ASPRX1", "ASPRX1"},
	{"DSP RX3 Source", "ASPRX1", "ASPRX1"},
	{"ASP TX1 Source", "ASPRX2", "ASPRX2"},
	{"ASP TX2 Source", "ASPRX2", "ASPRX2"},
	{"ASP TX3 Source", "ASPRX2", "ASPRX2"},
	{"ASP TX4 Source", "ASPRX2", "ASPRX2"},
	{"DSP RX1 Source", "ASPRX2", "ASPRX2"},
	{"DSP RX2 Source", "ASPRX2", "ASPRX2"},
	{"DSP RX3 Source", "ASPRX2", "ASPRX2"},
	{"ASP TX1 Source", "VMON", "VMON ADC"},
	{"ASP TX2 Source", "VMON", "VMON ADC"},
	{"ASP TX3 Source", "VMON", "VMON ADC"},
	{"ASP TX4 Source", "VMON", "VMON ADC"},
	{"DSP RX1 Source", "VMON", "VMON ADC"},
	{"DSP RX2 Source", "VMON", "VMON ADC"},
	{"DSP RX3 Source", "VMON", "VMON ADC"},
	{"ASP TX1 Source", "VMON FS2", "VMON ADC"},
	{"ASP TX2 Source", "VMON FS2", "VMON ADC"},
	{"ASP TX3 Source", "VMON FS2", "VMON ADC"},
	{"ASP TX4 Source", "VMON FS2", "VMON ADC"},
	{"DSP RX1 Source", "VMON FS2", "VMON ADC"},
	{"DSP RX2 Source", "VMON FS2", "VMON ADC"},
	{"DSP RX3 Source", "VMON FS2", "VMON ADC"},
	{"ASP TX1 Source", "IMON", "IMON ADC"},
	{"ASP TX2 Source", "IMON", "IMON ADC"},
	{"ASP TX3 Source", "IMON", "IMON ADC"},
	{"ASP TX4 Source", "IMON", "IMON ADC"},
	{"DSP RX1 Source", "IMON", "IMON ADC"},
	{"DSP RX2 Source", "IMON", "IMON ADC"},
	{"DSP RX3 Source", "IMON", "IMON ADC"},
	{"ASP TX1 Source", "IMON FS2", "IMON ADC"},
	{"ASP TX2 Source", "IMON FS2", "IMON ADC"},
	{"ASP TX3 Source", "IMON FS2", "IMON ADC"},
	{"ASP TX4 Source", "IMON FS2", "IMON ADC"},
	{"DSP RX1 Source", "IMON FS2", "IMON ADC"},
	{"DSP RX2 Source", "IMON FS2", "IMON ADC"},
	{"DSP RX3 Source", "IMON FS2", "IMON ADC"},
	{"ASP TX1 Source", "VPMON", "VPMON ADC"},
	{"ASP TX2 Source", "VPMON", "VPMON ADC"},
	{"ASP TX3 Source", "VPMON", "VPMON ADC"},
	{"ASP TX4 Source", "VPMON", "VPMON ADC"},
	{"DSP RX1 Source", "VPMON", "VPMON ADC"},
	{"DSP RX2 Source", "VPMON", "VPMON ADC"},
	{"DSP RX3 Source", "VPMON", "VPMON ADC"},
	{"ASP TX1 Source", "VBSTMON", "VBSTMON ADC"},
	{"ASP TX2 Source", "VBSTMON", "VBSTMON ADC"},
	{"ASP TX3 Source", "VBSTMON", "VBSTMON ADC"},
	{"ASP TX4 Source", "VBSTMON", "VBSTMON ADC"},
	{"DSP RX1 Source", "VBSTMON", "VBSTMON ADC"},
	{"DSP RX2 Source", "VBSTMON", "VBSTMON ADC"},
	{"DSP RX3 Source", "VBSTMON", "VBSTMON ADC"},
	{"ASP TX1 Source", "DSP", "DSP1"},
	{"ASP TX2 Source", "DSP", "DSP1"},
	{"ASP TX3 Source", "DSP", "DSP1"},
	{"ASP TX4 Source", "DSP", "DSP1"},
	{"ASP TX1 Source", "DSP FS2", "DSP1"},
	{"ASP TX2 Source", "DSP FS2", "DSP1"},
	{"ASP TX3 Source", "DSP FS2", "DSP1"},
	{"ASP TX4 Source", "DSP FS2", "DSP1"},
	{"ASPTX1", NULL, "ASP TX1 Source"},
	{"ASPTX2", NULL, "ASP TX2 Source"},
	{"ASPTX3", NULL, "ASP TX3 Source"},
	{"ASPTX4", NULL, "ASP TX4 Source"},
	{"AMP Capture", NULL, "ASPTX1"},
	{"AMP Capture", NULL, "ASPTX2"},
	{"AMP Capture", NULL, "ASPTX3"},
	{"AMP Capture", NULL, "ASPTX4"},

	{"ASPTX Ref", "Ref", "ASPTX1"},
	{"ASPTX Ref", "Ref", "ASPTX2"},
	{"ASPTX Ref", "Ref", "ASPTX3"},
	{"ASPTX Ref", "Ref", "ASPTX4"},
	{"Main AMP", NULL, "ASPTX Ref"},

	{"DSP1", NULL, "IMON ADC"},
	{"DSP1", NULL, "VMON ADC"},
	{"DSP1", NULL, "VBSTMON ADC"},
	{"DSP1", NULL, "VPMON ADC"},
	{"DSP1", NULL, "TEMPMON ADC"},

	{"AMP Enable", "Switch", "AMP Playback"},

	{"ASPRX1", NULL, "AMP Enable"},
	{"ASPRX2", NULL, "AMP Enable"},
	{"VMON ADC", NULL, "AMP Enable"},
	{"IMON ADC", NULL, "AMP Enable"},
	{"VPMON ADC", NULL, "AMP Enable"},
	{"VBSTMON ADC", NULL, "AMP Enable"},
	{"TEMPMON ADC", NULL, "AMP Enable"},
};


static irqreturn_t cs35l43_irq(int irq, void *data)
{
	struct cs35l43_private *cs35l43 = data;
	unsigned int status[3], masks[3];
	int ret = IRQ_NONE, i;

	pm_runtime_get_sync(cs35l43->dev);

	for (i = 0; i < ARRAY_SIZE(status); i++) {
		regmap_read(cs35l43->regmap,
			    CS35L43_IRQ1_EINT_1 + (i * 4),
			    &status[i]);
		regmap_read(cs35l43->regmap,
			    CS35L43_IRQ1_MASK_1 + (i * 4),
			    &masks[i]);
	}

	/* Check to see if unmasked bits are active */
	if (!(status[0] & ~masks[0]) &&
		!(status[1] & ~masks[1]) &&
		!(status[2] & ~masks[2])) {
		ret = IRQ_NONE;
		goto done;
	}

	/*
	 * The following interrupts require a
	 * protection release cycle to get the
	 * speaker out of Safe-Mode.
	 */
	if (status[0] & CS35L43_AMP_ERR_EINT1_MASK) {
		dev_crit(cs35l43->dev, "Amp short error\n");
#if IS_ENABLED(CONFIG_MIEV)
		mievent_report(906001352,"PA detection exception",cs35l43->dev);
#endif
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
					CS35L43_AMP_ERR_EINT1_MASK);
		regmap_write(cs35l43->regmap, CS35L43_ERROR_RELEASE, 0);
		regmap_update_bits(cs35l43->regmap, CS35L43_ERROR_RELEASE,
					CS35L43_AMP_SHORT_ERR_RLS_MASK,
					CS35L43_AMP_SHORT_ERR_RLS_MASK);
		regmap_update_bits(cs35l43->regmap, CS35L43_ERROR_RELEASE,
					CS35L43_AMP_SHORT_ERR_RLS_MASK, 0);
	}

	if (status[0] & CS35L43_BST_OVP_ERR_EINT1_MASK) {
		dev_crit(cs35l43->dev, "VBST Over Voltage error\n");
		regmap_update_bits(cs35l43->regmap, CS35L43_BLOCK_ENABLES,
					CS35L43_BST_EN_MASK <<
					CS35L43_BST_EN_SHIFT, 0);
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
					CS35L43_BST_OVP_ERR_EINT1_MASK);
		regmap_write(cs35l43->regmap, CS35L43_ERROR_RELEASE, 0);
		regmap_update_bits(cs35l43->regmap, CS35L43_ERROR_RELEASE,
					CS35L43_BST_OVP_ERR_RLS_MASK,
					CS35L43_BST_OVP_ERR_RLS_MASK);
		regmap_update_bits(cs35l43->regmap, CS35L43_ERROR_RELEASE,
					CS35L43_BST_OVP_ERR_RLS_MASK, 0);
		regmap_update_bits(cs35l43->regmap, CS35L43_BLOCK_ENABLES,
					CS35L43_BST_EN_MASK <<
					CS35L43_BST_EN_SHIFT,
					CS35L43_BST_EN_DEFAULT <<
					CS35L43_BST_EN_SHIFT);
	}

	if (status[0] & CS35L43_BST_DCM_UVP_ERR_EINT1_MASK) {
		dev_crit(cs35l43->dev, "DCM VBST Under Voltage Error\n");
		regmap_update_bits(cs35l43->regmap, CS35L43_BLOCK_ENABLES,
					CS35L43_BST_EN_MASK <<
					CS35L43_BST_EN_SHIFT, 0);
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
					CS35L43_BST_DCM_UVP_ERR_EINT1_MASK);
		regmap_write(cs35l43->regmap, CS35L43_ERROR_RELEASE, 0);
		regmap_update_bits(cs35l43->regmap, CS35L43_ERROR_RELEASE,
					CS35L43_BST_UVP_ERR_RLS_MASK,
					CS35L43_BST_UVP_ERR_RLS_MASK);
		regmap_update_bits(cs35l43->regmap, CS35L43_ERROR_RELEASE,
					CS35L43_BST_UVP_ERR_RLS_MASK, 0);
		regmap_update_bits(cs35l43->regmap, CS35L43_BLOCK_ENABLES,
					CS35L43_BST_EN_MASK <<
					CS35L43_BST_EN_SHIFT,
					CS35L43_BST_EN_DEFAULT <<
					CS35L43_BST_EN_SHIFT);
	}

	if (status[0] & CS35L43_BST_SHORT_ERR_EINT1_MASK) {
		dev_crit(cs35l43->dev, "LBST error: powering off!\n");
		regmap_update_bits(cs35l43->regmap, CS35L43_BLOCK_ENABLES,
					CS35L43_BST_EN_MASK <<
					CS35L43_BST_EN_SHIFT, 0);
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
					CS35L43_BST_SHORT_ERR_EINT1_MASK);
		regmap_write(cs35l43->regmap, CS35L43_ERROR_RELEASE, 0);
		regmap_update_bits(cs35l43->regmap, CS35L43_ERROR_RELEASE,
					CS35L43_BST_SHORT_ERR_RLS_MASK,
					CS35L43_BST_SHORT_ERR_RLS_MASK);
		regmap_update_bits(cs35l43->regmap, CS35L43_ERROR_RELEASE,
					CS35L43_BST_SHORT_ERR_RLS_MASK, 0);
		regmap_update_bits(cs35l43->regmap, CS35L43_BLOCK_ENABLES,
					CS35L43_BST_EN_MASK <<
					CS35L43_BST_EN_SHIFT,
					CS35L43_BST_EN_DEFAULT <<
					CS35L43_BST_EN_SHIFT);
	}

	if (status[0] & CS35L43_DC_WATCHDOG_IRQ_RISE_EINT1_MASK) {
		dev_err(cs35l43->dev, "DC Detect INT\n");
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
				CS35L43_DC_WATCHDOG_IRQ_RISE_EINT1_MASK);
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
				CS35L43_DC_WATCHDOG_IRQ_RISE_EINT1_MASK);
	}

	if (status[0] & CS35L43_WKSRC_STATUS_ANY_EINT1_MASK ||
		status[0] & CS35L43_WKSRC_STATUS6_EINT1_MASK) {
		dev_info(cs35l43->dev, "Wakeup INT\n");
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
				CS35L43_WKSRC_STATUS_ANY_EINT1_MASK);
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
				CS35L43_WKSRC_STATUS6_EINT1_MASK);
	}


	if (status[0] & CS35L43_DSP_VIRTUAL2_MBOX_WR_EINT1_MASK) {
		dev_info(cs35l43->dev, "Received Mailbox INT\n");
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
				CS35L43_DSP_VIRTUAL2_MBOX_WR_EINT1_MASK);
		queue_work(cs35l43->mbox_wq, &cs35l43->mbox_work);
	}

	if (status[1] & CS35L43_PLL_UNLOCK_FLAG_RISE_EINT1_MASK) {
		dev_info(cs35l43->dev, "PLL Unlock INT\n");
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_2,
				CS35L43_PLL_UNLOCK_FLAG_RISE_EINT1_MASK);
	}

	if (status[1] & CS35L43_PLL_LOCK_EINT1_MASK) {
		dev_info(cs35l43->dev, "PLL Lock INT\n");
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_2,
				CS35L43_PLL_LOCK_EINT1_MASK);
	}

	if (status[2] & CS35L43_DSP1_NMI_ERR_EINT1_MASK) {
		dev_err(cs35l43->dev, "NMI Error INT\n");
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_3,
				CS35L43_DSP1_NMI_ERR_EINT1_MASK);
		cs35l43_log_dsp_err(cs35l43);

		if (!mutex_is_locked(&cs35l43->err_lock))
			queue_work(cs35l43->err_wq, &cs35l43->err_work);
	}

	if (status[2] & CS35L43_DSP1_MPU_ERR_EINT1_MASK) {
		dev_err(cs35l43->dev, "MPU Error INT\n");
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_3,
				CS35L43_DSP1_MPU_ERR_EINT1_MASK);
		cs35l43_log_dsp_err(cs35l43);

		if (!mutex_is_locked(&cs35l43->err_lock))
			queue_work(cs35l43->err_wq, &cs35l43->err_work);
	}

	if (status[2] & CS35L43_DSP1_STRM_ARB_ERR_EINT1_MASK) {
		dev_err(cs35l43->dev, "Stream Arb Error INT\n");
		regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_3,
				CS35L43_DSP1_STRM_ARB_ERR_EINT1_MASK);
		cs35l43_log_dsp_err(cs35l43);

		//if (!mutex_is_locked(&cs35l43->err_lock))
		//	queue_work(cs35l43->err_wq, &cs35l43->err_work);
	}

	ret = IRQ_HANDLED;

done:
	pm_runtime_mark_last_busy(cs35l43->dev);
	pm_runtime_put_autosuspend(cs35l43->dev);

	return ret;
}

static int cs35l43_set_dai_fmt(struct snd_soc_dai *codec_dai, unsigned int fmt)
{
	struct cs35l43_private *cs35l43 =
			snd_soc_component_get_drvdata(codec_dai->component);

	dev_dbg(cs35l43->dev, "%s: fmt = 0x%x\n", __func__, fmt);

	switch (fmt & SND_SOC_DAIFMT_MASTER_MASK) {
	case SND_SOC_DAIFMT_CBS_CFS:
		break;
	default:
		dev_warn(cs35l43->dev,
			"%s: Clock provider mode unsupported\n", __func__);
		return -EINVAL;
	}

	switch (fmt & SND_SOC_DAIFMT_FORMAT_MASK) {
	case SND_SOC_DAIFMT_DSP_A:
		cs35l43->asp_fmt = 0;
		break;
	case SND_SOC_DAIFMT_I2S:
		cs35l43->asp_fmt = 2;
		break;
	default:
		dev_warn(cs35l43->dev,
			"%s: Invalid or unsupported DAI format\n", __func__);
		return -EINVAL;
	}

	switch (fmt & SND_SOC_DAIFMT_INV_MASK) {
	case SND_SOC_DAIFMT_NB_IF:
		cs35l43->lrclk_fmt = 1;
		cs35l43->sclk_fmt = 0;
		break;
	case SND_SOC_DAIFMT_IB_NF:
		cs35l43->lrclk_fmt = 0;
		cs35l43->sclk_fmt = 1;
		break;
	case SND_SOC_DAIFMT_IB_IF:
		cs35l43->lrclk_fmt = 1;
		cs35l43->sclk_fmt = 1;
		break;
	case SND_SOC_DAIFMT_NB_NF:
		cs35l43->lrclk_fmt = 0;
		cs35l43->sclk_fmt = 0;
		break;
	default:
		dev_warn(cs35l43->dev,
			"%s: Invalid DAI clock INV\n", __func__);
		return -EINVAL;
	}

	regmap_update_bits(cs35l43->regmap, CS35L43_ASP_CONTROL2,
				CS35L43_ASP_FMT_MASK | CS35L43_ASP_BCLK_INV_MASK |
				CS35L43_ASP_FSYNC_INV_MASK,
				(cs35l43->asp_fmt << CS35L43_ASP_FMT_SHIFT) |
				(cs35l43->lrclk_fmt << CS35L43_ASP_FSYNC_INV_SHIFT) |
				(cs35l43->sclk_fmt << CS35L43_ASP_BCLK_INV_SHIFT));
	return 0;
}

struct cs35l43_global_fs_config {
	int rate;
	int fs_cfg;
};

static const struct cs35l43_global_fs_config cs35l43_fs_rates[] = {
	{ 12000,	0x01 },
	{ 24000,	0x02 },
	{ 48000,	0x03 },
	{ 96000,	0x04 },
	{ 192000,	0x05 },
	{ 11025,	0x09 },
	{ 22050,	0x0A },
	{ 44100,	0x0B },
	{ 88200,	0x0C },
	{ 176400,	0x0D },
	{ 8000,		0x11 },
	{ 16000,	0x12 },
	{ 32000,	0x13 },
};

static int cs35l43_pcm_hw_params(struct snd_pcm_substream *substream,
				 struct snd_pcm_hw_params *params,
				 struct snd_soc_dai *dai)
{
	int i;
	unsigned int rate = params_rate(params);
	unsigned int channel = params_channels(params);
	u8 asp_width, asp_wl;
	struct cs35l43_private *cs35l43 =
				snd_soc_component_get_drvdata(dai->component);

	for (i = 0; i < ARRAY_SIZE(cs35l43_fs_rates); i++) {
		if (rate == cs35l43_fs_rates[i].rate)
			break;
	}

	if (i < ARRAY_SIZE(cs35l43_fs_rates) &&
			cs35l43->ultrasonic_mode == CS35L43_ULTRASONIC_MODE_DISABLED)
		regmap_update_bits(cs35l43->regmap, CS35L43_GLOBAL_SAMPLE_RATE,
			CS35L43_GLOBAL_FS_MASK, cs35l43_fs_rates[i].fs_cfg);
	else if (cs35l43->ultrasonic_mode != CS35L43_ULTRASONIC_MODE_DISABLED)
		/* Assume 48k base rate */
		regmap_update_bits(cs35l43->regmap, CS35L43_GLOBAL_SAMPLE_RATE,
			CS35L43_GLOBAL_FS_MASK, 0x03);
	else {
		dev_err(cs35l43->dev, "%s: Unsupported rate\n", __func__);
		return -EINVAL;
	}

	asp_wl = params_width(params);
	asp_width = cs35l43->slot_width ?
			    cs35l43->slot_width : params_physical_width(params);
	if (asp_width <= FMTBIT_32)
		asp_width = FMTBIT_32;

#ifdef SMARTPA_I2S_DEBUG
	rate = cs35l43_interface_p.sample;
	channel = cs35l43_interface_p.channel;
	asp_wl = cs35l43_interface_p.valid_format;
	asp_width = cs35l43_interface_p.phy_format;
#endif
	dev_info(cs35l43->dev, "%s: wl=%d, width=%d, rate=%d, channels=%d\n", __func__,
				asp_wl, asp_width, rate, channel);

	if (channel <= 2)
		cs35l43_set_dai_fmt(dai, SND_SOC_DAIFMT_CBS_CFS|SND_SOC_DAIFMT_I2S);
	else
		cs35l43_set_dai_fmt(dai, SND_SOC_DAIFMT_CBS_CFS|SND_SOC_DAIFMT_DSP_A);


	if (substream->stream == SNDRV_PCM_STREAM_PLAYBACK) {
		cs35l43_component_set_sysclk(dai->component, 0, 0, channel * rate * asp_width, 0);
		regmap_update_bits(cs35l43->regmap, CS35L43_ASP_CONTROL2,
				CS35L43_ASP_RX_WIDTH_MASK, asp_width <<
				CS35L43_ASP_RX_WIDTH_SHIFT);
		regmap_update_bits(cs35l43->regmap, CS35L43_ASP_DATA_CONTROL5,
				CS35L43_ASP_RX_WL_MASK, asp_wl);

		regmap_update_bits(cs35l43->regmap, CS35L43_ASP_CONTROL2,
				CS35L43_ASP_TX_WIDTH_MASK, asp_width <<
				CS35L43_ASP_TX_WIDTH_SHIFT);
		regmap_update_bits(cs35l43->regmap, CS35L43_ASP_DATA_CONTROL1,
				CS35L43_ASP_TX_WL_MASK, asp_wl);
	}

	return 0;
}

static int cs35l43_get_clk_config(int freq)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(cs35l43_pll_sysclk); i++) {
		if (cs35l43_pll_sysclk[i].freq == freq)
			return cs35l43_pll_sysclk[i].clk_cfg;
	}

	return -EINVAL;
}

static const unsigned int cs35l43_src_rates[] = {
	8000, 12000, 11025, 16000, 22050, 24000, 32000,
	44100, 48000, 88200, 96000, 176400, 192000
};

static const struct snd_pcm_hw_constraint_list cs35l43_constraints = {
	.count = ARRAY_SIZE(cs35l43_src_rates),
	.list = cs35l43_src_rates,
};

static int cs35l43_pcm_startup(struct snd_pcm_substream *substream,
			       struct snd_soc_dai *dai)
{
	struct cs35l43_private *cs35l43 =
				snd_soc_component_get_drvdata(dai->component);
	int ret = 0;

	dev_dbg(cs35l43->dev, "%s\n", __func__);

	if (substream->runtime)
		return snd_pcm_hw_constraint_list(substream->runtime, 0,
				SNDRV_PCM_HW_PARAM_RATE, &cs35l43_constraints);
	return ret;
}

static int cs35l43_get_fs_mon_config_index(int freq)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(cs35l43_fs_mon); i++) {
		if (cs35l43_fs_mon[i].freq == freq)
			return i;
	}

	return -EINVAL;
}

static int cs35l43_component_set_sysclk(struct snd_soc_component *component,
				int clk_id, int source, unsigned int freq,
				int dir)
{
	struct cs35l43_private *cs35l43 =
				snd_soc_component_get_drvdata(component);
	bool update_required = true;
	unsigned int extclk_cfg_new;
	unsigned int fs1_val;
	unsigned int fs2_val;
	unsigned int val;
	int fsIndex;

	dev_dbg(cs35l43->dev, "%s\n", __func__);
	dev_dbg(cs35l43->dev, "%s id = %d, freq=%d\n", __func__, clk_id, freq);

	extclk_cfg_new = cs35l43_get_clk_config(freq);
	update_required = (cs35l43->extclk_cfg != extclk_cfg_new);
	cs35l43->extclk_cfg = extclk_cfg_new;
	cs35l43->clk_id = clk_id;

	if (freq <= 6000000) {
		/* Use the lookup table */
		fsIndex = cs35l43_get_fs_mon_config_index(freq);
		if (fsIndex < 0) {
			dev_err(cs35l43->dev, "Invalid CLK Config freq: %u\n", freq);
			return -EINVAL;
		}

		fs1_val = cs35l43_fs_mon[fsIndex].fs1;
		fs2_val = cs35l43_fs_mon[fsIndex].fs2;
	} else {
		/* Use hard-coded values */
		fs1_val = 18;
		fs2_val = 33;
	}

	val = fs1_val;
	val |= (fs2_val << CS35L43_FS2_START_WINDOW_SHIFT) & CS35L43_FS2_START_WINDOW_MASK;

	if (cs35l43->extclk_cfg < 0) {
		dev_err(cs35l43->dev, "Invalid CLK Config: %d, freq: %u\n",
			cs35l43->extclk_cfg, freq);
		return -EINVAL;
	}

	if (cs35l43->hibernate_state != CS35L43_HIBERNATE_STANDBY) {
		if (update_required) {
			cs35l43_pll_config(cs35l43);
			regmap_write(cs35l43->regmap, CS35L43_FS_MON_0, val);
		}
		if (cs35l43->limit_spi_clock)
			cs35l43->limit_spi_clock(cs35l43, false);
	}

	return 0;
}

static int cs35l43_dai_set_sysclk(struct snd_soc_dai *dai,
					int clk_id, unsigned int freq, int dir)
{
	struct cs35l43_private *cs35l43 =
				snd_soc_component_get_drvdata(dai->component);

	dev_dbg(cs35l43->dev, "%s\n", __func__);

	return 0;
}

int cs35l43_component_write(struct snd_soc_component *component,
				unsigned int reg, unsigned int val)
{
	struct cs35l43_private *cs35l43 =
				snd_soc_component_get_drvdata(component);
	int ret = 0;

	mutex_lock(&cs35l43->hb_lock);
	ret = regmap_write(cs35l43->regmap, reg, val);
	mutex_unlock(&cs35l43->hb_lock);

	return ret;
}

unsigned int cs35l43_component_read(struct snd_soc_component *component,
				unsigned int reg)
{
	struct cs35l43_private *cs35l43 =
				snd_soc_component_get_drvdata(component);
	unsigned int val;

	regmap_read(cs35l43->regmap, reg, &val);

	return val;
}

static int cs35l43_irq_gpio_config(struct cs35l43_private *cs35l43)
{
	int irq_pol = IRQF_TRIGGER_NONE;

	if (cs35l43->pdata.gpio1_out_enable)
		regmap_update_bits(cs35l43->regmap,
					CS35L43_GPIO1_CTRL1,
					CS35L43_GP1_DIR_MASK,
					0);
	if (cs35l43->pdata.gpio1_src_sel)
		regmap_update_bits(cs35l43->regmap,
					CS35L43_GPIO_PAD_CONTROL,
					CS35L43_GP1_CTRL_MASK,
					cs35l43->pdata.gpio1_src_sel <<
					CS35L43_GP1_CTRL_SHIFT);

	if (cs35l43->pdata.gpio2_out_enable)
			regmap_update_bits(cs35l43->regmap,
						CS35L43_GPIO2_CTRL1,
						CS35L43_GP2_DIR_MASK,
						0);
	if (cs35l43->pdata.gpio2_src_sel)
		regmap_update_bits(cs35l43->regmap,
					CS35L43_GPIO_PAD_CONTROL,
					CS35L43_GP2_CTRL_MASK,
					cs35l43->pdata.gpio2_src_sel <<
					CS35L43_GP2_CTRL_SHIFT);

	if (cs35l43->pdata.gpio2_src_sel ==
		  (CS35L43_GP2_CTRL_OPEN_DRAIN_ACTV_LO | CS35L43_VALID_PDATA) ||
		  cs35l43->pdata.gpio2_src_sel ==
		  (CS35L43_GP2_CTRL_PUSH_PULL_ACTV_LO | CS35L43_VALID_PDATA))
		irq_pol = IRQF_TRIGGER_LOW;
	else if (cs35l43->pdata.gpio2_src_sel ==
		     (CS35L43_GP2_CTRL_PUSH_PULL_ACTV_HI | CS35L43_VALID_PDATA))
		irq_pol = IRQF_TRIGGER_HIGH;

	return irq_pol;
}

static int cs35l43_set_pdata(struct cs35l43_private *cs35l43)
{
	if (cs35l43->pdata.bst_vctrl)
		regmap_update_bits(cs35l43->regmap, CS35L43_VBST_CTL_1,
				CS35L43_BST_CTL_MASK, cs35l43->pdata.bst_vctrl);

	if (cs35l43->pdata.classh_disable)
		regmap_update_bits(cs35l43->regmap, CS35L43_VBST_CTL_2,
				CS35L43_BST_CTL_SEL_MASK, 0);
	else {
		if (cs35l43->pdata.bst_vctrl)
			regmap_update_bits(cs35l43->regmap, CS35L43_VBST_CTL_2,
				CS35L43_BST_CTL_LIM_EN_MASK,
				CS35L43_BST_CTL_LIM_EN_MASK);
	}

	if (cs35l43->pdata.bst_ipk) {
		regmap_update_bits(cs35l43->regmap,
				CS35L43_BST_IPK_CTL,
				CS35L43_BST_IPK_MASK,
				cs35l43->pdata.bst_ipk);
	}

	if (cs35l43->pdata.dsp_ng_enable) {
		regmap_update_bits(cs35l43->regmap,
				CS35L43_MIXER_NGATE_CH1_CFG,
				CS35L43_AUX_NGATE_CH1_EN_MASK,
				CS35L43_AUX_NGATE_CH1_EN_MASK);
		regmap_update_bits(cs35l43->regmap,
				CS35L43_MIXER_NGATE_CH2_CFG,
				CS35L43_AUX_NGATE_CH2_EN_MASK,
				CS35L43_AUX_NGATE_CH2_EN_MASK);

		if (cs35l43->pdata.dsp_ng_pcm_thld) {
			regmap_update_bits(cs35l43->regmap,
				CS35L43_MIXER_NGATE_CH1_CFG,
				CS35L43_AUX_NGATE_CH1_THR_MASK,
				cs35l43->pdata.dsp_ng_pcm_thld);
			regmap_update_bits(cs35l43->regmap,
				CS35L43_MIXER_NGATE_CH2_CFG,
				CS35L43_AUX_NGATE_CH2_THR_MASK,
				cs35l43->pdata.dsp_ng_pcm_thld);
		}

		if (cs35l43->pdata.dsp_ng_delay) {
			regmap_update_bits(cs35l43->regmap,
				CS35L43_MIXER_NGATE_CH1_CFG,
				CS35L43_AUX_NGATE_CH1_HOLD_MASK,
				cs35l43->pdata.dsp_ng_delay <<
				CS35L43_AUX_NGATE_CH1_HOLD_SHIFT);
			regmap_update_bits(cs35l43->regmap,
				CS35L43_MIXER_NGATE_CH2_CFG,
				CS35L43_AUX_NGATE_CH2_HOLD_MASK,
				cs35l43->pdata.dsp_ng_delay <<
				CS35L43_AUX_NGATE_CH2_HOLD_SHIFT);
		}
	}

	if (cs35l43->pdata.asp_sdout_hiz)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_ASP_CONTROL3,
				CS35L43_ASP_DOUT_HIZ_MASK,
				cs35l43->pdata.asp_sdout_hiz);

	if (cs35l43->pdata.hw_ng_sel)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_NG_CONFIG,
				CS35L43_NG_EN_SEL_MASK,
				cs35l43->pdata.hw_ng_sel <<
				CS35L43_NG_EN_SEL_SHIFT);

	if (cs35l43->pdata.hw_ng_thld)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_NG_CONFIG,
				CS35L43_NG_PCM_THLD_MASK,
				cs35l43->pdata.hw_ng_thld <<
				CS35L43_NG_PCM_THLD_SHIFT);

	if (cs35l43->pdata.hw_ng_delay)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_NG_CONFIG,
				CS35L43_NG_DELAY_MASK,
				cs35l43->pdata.hw_ng_delay <<
				CS35L43_NG_DELAY_SHIFT);

	if (cs35l43->pdata.vpbr_rel_rate)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_VPBR_CONFIG,
				CS35L43_VPBR_REL_RATE_MASK,
				cs35l43->pdata.vpbr_rel_rate <<
				CS35L43_VPBR_REL_RATE_SHIFT);
	if (cs35l43->pdata.vpbr_wait)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_VPBR_CONFIG,
				CS35L43_VPBR_WAIT_MASK,
				cs35l43->pdata.vpbr_wait <<
				CS35L43_VPBR_WAIT_SHIFT);
	if (cs35l43->pdata.vpbr_atk_rate)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_VPBR_CONFIG,
				CS35L43_VPBR_ATK_RATE_MASK,
				cs35l43->pdata.vpbr_atk_rate <<
				CS35L43_VPBR_ATK_RATE_SHIFT);
	if (cs35l43->pdata.vpbr_atk_vol)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_VPBR_CONFIG,
				CS35L43_VPBR_ATK_VOL_MASK,
				cs35l43->pdata.vpbr_atk_vol <<
				CS35L43_VPBR_ATK_VOL_SHIFT);
	if (cs35l43->pdata.vpbr_max_att)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_VPBR_CONFIG,
				CS35L43_VPBR_MAX_ATT_MASK,
				cs35l43->pdata.vpbr_max_att <<
				CS35L43_VPBR_MAX_ATT_SHIFT);
	if (cs35l43->pdata.vpbr_thld)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_VPBR_CONFIG,
				CS35L43_VPBR_THLD1_MASK,
				cs35l43->pdata.vpbr_thld <<
				CS35L43_VPBR_THLD1_SHIFT);
	if (cs35l43->pdata.vpbr_enable)
		regmap_update_bits(cs35l43->regmap,
				CS35L43_BLOCK_ENABLES2,
				CS35L43_VPBR_EN_MASK,
				CS35L43_VPBR_EN_MASK);

	return 0;
}

static int cs35l43_handle_of_data(struct device *dev,
				  struct cs35l43_platform_data *pdata,
				  struct cs35l43_private *cs35l43)
{
	struct device_node *np = dev->of_node;
	int ret, val;

	if (!np)
		return 0;

	pdata->dsp_ng_enable = of_property_read_bool(np,
					"cirrus,dsp-noise-gate-enable");
	pdata->tuning_has_prefix = of_property_read_bool(np,
					"cirrus,tuning-has-prefix");
	if (of_property_read_u32(np,
				"cirrus,dsp-noise-gate-threshold", &val) >= 0)
		pdata->dsp_ng_pcm_thld = val | CS35L43_VALID_PDATA;
	if (of_property_read_u32(np, "cirrus,dsp-noise-gate-delay", &val) >= 0)
		pdata->dsp_ng_delay = val | CS35L43_VALID_PDATA;

	if (of_property_read_u32(np, "cirrus,hw-noise-gate-select", &val) >= 0)
		pdata->hw_ng_sel = val | CS35L43_VALID_PDATA;
	if (of_property_read_u32(np,
				"cirrus,hw-noise-gate-threshold", &val) >= 0)
		pdata->hw_ng_thld = val | CS35L43_VALID_PDATA;
	if (of_property_read_u32(np, "cirrus,hw-noise-gate-delay", &val) >= 0)
		pdata->hw_ng_delay = val | CS35L43_VALID_PDATA;

	if (of_property_read_u32(np, "cirrus,gpio1-src-sel", &val) >= 0)
		pdata->gpio1_src_sel = val | CS35L43_VALID_PDATA;
	if (of_property_read_u32(np, "cirrus,gpio2-src-sel", &val) >= 0)
		pdata->gpio2_src_sel = val | CS35L43_VALID_PDATA;
	pdata->gpio1_out_enable = of_property_read_bool(np,
					"cirrus,gpio1-output-enable");
	pdata->gpio2_out_enable = of_property_read_bool(np,
					"cirrus,gpio2-output-enable");

	pdata->vpbr_enable = of_property_read_bool(np,
					"cirrus,vpbr-enable");
	if (of_property_read_u32(np, "cirrus,vpbr-rel-rate", &val) >= 0)
		pdata->vpbr_rel_rate = val | CS35L43_VALID_PDATA;
	if (of_property_read_u32(np, "cirrus,vpbr-wait", &val) >= 0)
		pdata->vpbr_wait = val | CS35L43_VALID_PDATA;
	if (of_property_read_u32(np, "cirrus,vpbr-atk-rate", &val) >= 0)
		pdata->vpbr_atk_rate = val | CS35L43_VALID_PDATA;
	if (of_property_read_u32(np, "cirrus,vpbr-atk-vol", &val) >= 0)
		pdata->vpbr_atk_vol = val | CS35L43_VALID_PDATA;
	if (of_property_read_u32(np, "cirrus,vpbr-max-att", &val) >= 0)
		pdata->vpbr_max_att = val | CS35L43_VALID_PDATA;
	if (of_property_read_u32(np, "cirrus,vpbr-thld", &val) >= 0)
		pdata->vpbr_thld = val | CS35L43_VALID_PDATA;

	if (of_property_read_u32(np, "cirrus,asp-sdout-hiz", &val) >= 0)
		pdata->asp_sdout_hiz = val | CS35L43_VALID_PDATA;

	if (of_property_read_u32(np, "cirrus,bst-ipk-ma", &val) >= 0) {
		if ((val < 1600) || (val > 4500)) {
			dev_err(dev, "Invalid boost inductor peak current: %d mA\n",
					val);
			return -EINVAL;
		}
		pdata->bst_ipk = ((val - 1600) / 50) + 0x10;
	}

	pdata->classh_disable = of_property_read_bool(np,
						"cirrus,classh-disable");
	ret = of_property_read_u32(np, "cirrus,boost-ctl-millivolt", &val);
	if (ret >= 0) {
		if (val < 2550 || val > 11000) {
			dev_err(dev,
				"Invalid Boost Voltage %u mV\n", val);
			return -EINVAL;
		}
		pdata->bst_vctrl = ((val - 2550) / 100) + 1;
	}

	// ret = of_property_read_u32(np, "cirrus,i2c-addr", &val);
	// if (ret >= 0)
	// 	cs35l43->addr = val;

	ret = of_property_read_string(np, "cirrus,dsp-part-name",
						&pdata->dsp_part_name);
	if (ret < 0)
		pdata->dsp_part_name = "cs35l43";

	cs35l43->low_pwr_mode = of_property_read_bool(np, "cirrus,low-pwr-mode-standby");

	return 0;
}


static int cs35l43_component_probe(struct snd_soc_component *component)
{
	int ret = 0;
	struct cs35l43_private *cs35l43 =
		snd_soc_component_get_drvdata(component);
	dev_info(cs35l43->dev, "DEBUG cs35l43_component_probe enter\n");
#ifdef SMARTPA_I2S_DEBUG
	cs35l43_interface_params_init();
#endif
	cs35l43_set_pdata(cs35l43);
	cs35l43->component = component;
	cs35l43_wm_adsp2_component_probe(&cs35l43->dsp, component);

	cs35l43_ignore_suspend_widgets(component);
	return ret;
}

static void cs35l43_component_remove(struct snd_soc_component *component)
{

}

static const struct cs_dsp_region cs35l43_dsp1_regions[] = {
	{ .type = WMFW_HALO_PM_PACKED,	.base = CS35L43_DSP1_PMEM_0 },
	{ .type = WMFW_HALO_XM_PACKED,	.base = CS35L43_DSP1_XMEM_PACKED_0 },
	{ .type = WMFW_HALO_YM_PACKED,	.base = CS35L43_DSP1_YMEM_PACKED_0 },
	{. type = WMFW_ADSP2_XM,	.base = CS35L43_DSP1_XMEM_UNPACKED24_0},
	{. type = WMFW_ADSP2_YM,	.base = CS35L43_DSP1_YMEM_UNPACKED24_0},
};

static int cs35l43_dsp_init(struct cs35l43_private *cs35l43)
{
	struct wm_adsp *dsp;
	int ret;

	dsp = &cs35l43->dsp;
	dsp->part = cs35l43->pdata.dsp_part_name;
	dsp->cs_dsp.num = 1;
	dsp->cs_dsp.type = WMFW_HALO;
	dsp->cs_dsp.rev = 0;
	dsp->fw = 9; /* 9 is WM_ADSP_FW_SPK_PROT in wm_adsp.c */
	dsp->cs_dsp.dev = cs35l43->dev;
	dsp->cs_dsp.regmap = cs35l43->regmap;
	dsp->tuning_has_prefix = cs35l43->pdata.tuning_has_prefix;
	dsp->cs_dsp.base = CS35L43_DSP1_CLOCK_FREQ;
	dsp->cs_dsp.base_sysinfo = CS35L43_DSP1_SYS_INFO_ID;
	dsp->cs_dsp.mem = cs35l43_dsp1_regions;
	dsp->cs_dsp.num_mems = ARRAY_SIZE(cs35l43_dsp1_regions);
	dsp->cs_dsp.lock_regions = 0xFFFFFFFF;
	dsp->toggle_preload = true;

	ret = cs35l43_wm_halo_init(dsp);
	if (ret != 0) {
		dev_err(cs35l43->dev, "cs35l43_wm_halo_init failed\n");
		goto err;
	}

	cs_dsp_stop(&dsp->cs_dsp);

	regmap_write(cs35l43->regmap, CS35L43_DSP1RX3_INPUT, CS35L43_INPUT_SRC_VBSTMON);
	regmap_write(cs35l43->regmap, CS35L43_DSP1RX4_INPUT, CS35L43_INPUT_SRC_IMON);
	regmap_write(cs35l43->regmap, CS35L43_DSP1RX5_INPUT, CS35L43_INPUT_SRC_VMON);
	regmap_write(cs35l43->regmap, CS35L43_DSP1RX6_INPUT, CS35L43_INPUT_SRC_VPMON);

	return 0;

err:
	return ret;
}

static int cs35l43_dai_set_tdm_slot(struct snd_soc_dai *dai,
				    unsigned int tx_mask, unsigned int rx_mask,
				    int slots, int slot_width)
{
	struct cs35l43_private *cs35l43 =
			snd_soc_component_get_drvdata(dai->component);

	dev_info(cs35l43->dev, "%s: slots=%d, slot_width=%d\n", __func__, slots, slot_width);

	cs35l43->slot_width = slot_width;

	return 0;
}

static int cs35l43_compr_open(struct snd_soc_component *component,
			       struct snd_compr_stream *stream)
{
	struct snd_soc_pcm_runtime *rtd = stream->private_data;
	struct cs35l43_private *cs35l43 =
			snd_soc_component_get_drvdata(component);
	struct snd_soc_dai *codec_dai = NULL;
	int i;

	for_each_rtd_dais(rtd, i, codec_dai) {
		if (!strcmp(codec_dai->name, "cs35l43-dsp-textlog"))
			return cs35l43_wm_adsp_compr_open(&cs35l43->dsp, stream);
	}

	dev_err(cs35l43->dev, "No DSP log DAI found\n");

	return -EINVAL;
}

static const struct snd_soc_dai_ops cs35l43_ops = {
	.startup = cs35l43_pcm_startup,
	.set_fmt = cs35l43_set_dai_fmt,
	.hw_params = cs35l43_pcm_hw_params,
	.set_sysclk = cs35l43_dai_set_sysclk,
	.set_tdm_slot = cs35l43_dai_set_tdm_slot,
};
static const struct snd_soc_dai_ops cs35l43_compress_ops = {
	.compress_new = &snd_soc_new_compress,
};

static struct snd_soc_dai_driver cs35l43_dai[] = {
	{
		.name = "xring-spk",
		.id = 0,
		.playback = {
			.stream_name = "AMP Playback",
			.channels_min = 1,
			.channels_max = 2,
			.rates = SNDRV_PCM_RATE_KNOT,
			.formats = CS35L43_RX_FORMATS,
		},
		.capture = {
			.stream_name = "AMP Capture",
			.channels_min = 1,
			.channels_max = 8,
			.rates = SNDRV_PCM_RATE_KNOT,
			.formats = CS35L43_TX_FORMATS,
		},
		.ops = &cs35l43_ops,
		.symmetric_rate = 1,
	},
	{
		.name = "cs35l43-cpu-textlog",
		.capture = {
			.stream_name = "Audio Log CPU",
			.channels_min = 1,
			.channels_max = 1,
			.rates = SNDRV_PCM_RATE_KNOT,
			.formats = CS35L43_RX_FORMATS,
		},
		.ops = &cs35l43_compress_ops,
	},
	{
		.name = "cs35l43-dsp-textlog",
		.capture = {
			.stream_name = "Audio Log DSP",
			.channels_min = 1,
			.channels_max = 1,
			.rates = SNDRV_PCM_RATE_KNOT,
			.formats = CS35L43_RX_FORMATS,
		},
	}
};

static const struct snd_compress_ops cs35l43_compr_ops = {
	.open = &cs35l43_compr_open,
	.free = &cs35l43_wm_adsp_compr_free,
	.set_params = &cs35l43_wm_adsp_compr_set_params,
	.get_caps = &cs35l43_wm_adsp_compr_get_caps,
	.trigger = &cs35l43_wm_adsp_compr_trigger,
	.pointer = &cs35l43_wm_adsp_compr_pointer,
	.copy = &cs35l43_wm_adsp_compr_copy,
};

static const struct snd_soc_component_driver soc_component_dev_cs35l43 = {
	.name = DRV_NAME,
	.probe = cs35l43_component_probe,
	.remove = cs35l43_component_remove,

	.dapm_widgets = cs35l43_dapm_widgets,
	.num_dapm_widgets = ARRAY_SIZE(cs35l43_dapm_widgets),
	.dapm_routes = cs35l43_audio_map,
	.num_dapm_routes = ARRAY_SIZE(cs35l43_audio_map),

	.controls = cs35l43_aud_controls,
	.num_controls = ARRAY_SIZE(cs35l43_aud_controls),

	.set_sysclk = cs35l43_component_set_sysclk,

	.write = cs35l43_component_write,
	.read = cs35l43_component_read,

	.compress_ops = &cs35l43_compr_ops,
};

#ifdef PROBE_FAILED_REGISTER_DUMMY_DAI
static struct snd_soc_dai_driver dummy_dai = {
	.name = "xring-spk",
	.id = 0,
	.playback = {
	.stream_name = "AMP Playback",
	.channels_min = 1,
	.channels_max = 2,
	.rates = SNDRV_PCM_RATE_KNOT,
	.formats = CS35L43_RX_FORMATS,
	},
	.capture = {
	.stream_name = "AMP Capture",
	.channels_min = 1,
	.channels_max = 8,
	.rates = SNDRV_PCM_RATE_KNOT,
	.formats = CS35L43_RX_FORMATS,
	},
};

static struct snd_soc_component_driver dummy_codec;
#endif

static struct reg_sequence cs35l43_errata_patch[] = {
	{CS35L43_TST_DAC_MSM_CONFIG,	0x11330000},
	{ CS35L43_BST_RSVD_1,		0x50000802},
};

static int cs35l43_rcv_handset_switch_init(struct cs35l43_private *cs35l43)
{
	int ret = 0, i =0;

	cs35l43->enable_rcv_pin_control = 0;
	cs35l43->cs35l43_rcv_pinctrl = devm_pinctrl_get(cs35l43->dev);
	if (IS_ERR(cs35l43->cs35l43_rcv_pinctrl)) {
		if (PTR_ERR(cs35l43->cs35l43_rcv_pinctrl) == -EPROBE_DEFER) {
			dev_err(cs35l43->dev, "pinctrl not ready\n");
			ret = -EPROBE_DEFER;
			return ret;
		}
		dev_info(cs35l43->dev, "Target does not use pinctrl\n");
		cs35l43->cs35l43_rcv_pinctrl = NULL;
		ret = -EINVAL;
		return ret;
	}
	for (i = 0; i < ARRAY_SIZE(rcv_pctl_names); i++) {
		const char *n = rcv_pctl_names[i];
		struct pinctrl_state *state =
			pinctrl_lookup_state(cs35l43->cs35l43_rcv_pinctrl, n);
		if (IS_ERR(state)) {
			dev_err(cs35l43->dev, "cannot find '%s'\n", n);
			cs35l43->enable_rcv_pin_control = 0;
			ret = -EINVAL;
			return ret;
		}
		dev_info(cs35l43->dev, "found pin control %s\n", n);
		cs35l43->pinctrl_state[i] = state;
		cs35l43->enable_rcv_pin_control = 1;
	}
	return ret;
}

int cs35l43_probe(struct cs35l43_private *cs35l43,
				struct cs35l43_platform_data *pdata)
{
	int ret, i;
	unsigned int regid, revid;
	int irq_pol = IRQF_TRIGGER_HIGH;
	static u32 probe_err_count = 0;
	int probe_max_count = 3;

	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 1\n");

	for (i = 0; i < ARRAY_SIZE(cs35l43_supplies); i++)
		cs35l43->supplies[i].supply = cs35l43_supplies[i];

	cs35l43->num_supplies = ARRAY_SIZE(cs35l43_supplies);

	ret = devm_regulator_bulk_get(cs35l43->dev, cs35l43->num_supplies,
					cs35l43->supplies);
	if (ret != 0) {
		dev_err(cs35l43->dev,
			"Failed to request core supplies: %d\n",
			ret);
		return ret;
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 2\n");

	if (pdata) {
		cs35l43->pdata = *pdata;
	} else if (cs35l43->dev->of_node) {
		ret = cs35l43_handle_of_data(cs35l43->dev, &cs35l43->pdata,
					     cs35l43);
		if (ret != 0)
			return ret;
	} else {
		ret = -EINVAL;
		goto err;
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 3\n");

	ret = regulator_bulk_enable(cs35l43->num_supplies, cs35l43->supplies);
	if (ret != 0) {
		dev_err(cs35l43->dev,
			"Failed to enable core supplies: %d\n", ret);
		return ret;
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 4\n");

	if(cs35l43->dev->of_node){
		if(!of_property_read_string(cs35l43->dev->of_node, "bind-product", &cs35l43->bind_product)){
			dev_info(cs35l43->dev, "note, it's %s product \n", cs35l43->bind_product);
		}
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 5\n");
	usleep_range(100000, 110000);
	if(cs35l43->bind_product && !strcmp(cs35l43->bind_product, "dijun")){
		struct pinctrl *cs35l43_len_pinctrl = devm_pinctrl_get(cs35l43->dev);
		if (IS_ERR(cs35l43_len_pinctrl)) {
			if (PTR_ERR(cs35l43_len_pinctrl) == -EPROBE_DEFER) {
				dev_err(cs35l43->dev, "pinctrl not ready\n");
				goto err;
			}
			dev_info(cs35l43->dev, "Target does not use pinctrl\n");
			cs35l43_len_pinctrl = NULL;
			goto err;
		}
		struct pinctrl_state *state = pinctrl_lookup_state(cs35l43_len_pinctrl, "gpio_len_enable");
		if (IS_ERR(state)) {
			dev_err(cs35l43->dev, "cannot find'\n");
			goto err;
		}
		ret = pinctrl_select_state(cs35l43_len_pinctrl, state);
		if (ret) {
			dev_err(cs35l43->dev, "cannot select pinctrl state'\n");
			goto err;
		}
		struct pinctrl *cs35l43_default_pinctrl = devm_pinctrl_get(cs35l43->dev);
		if (IS_ERR(cs35l43_default_pinctrl)) {
			if (PTR_ERR(cs35l43_default_pinctrl) == -EPROBE_DEFER) {
				dev_err(cs35l43->dev, "pinctrl not ready\n");
				goto err;
			}
			dev_info(cs35l43->dev, "Target does not use pinctrl\n");
			cs35l43_default_pinctrl = NULL;
			goto err;
		}
		struct pinctrl_state *state1 = pinctrl_lookup_state(cs35l43_default_pinctrl, "default");
		if (IS_ERR(state1)) {
			dev_err(cs35l43->dev, "cannot find'\n");
			goto err;
		}
		ret = pinctrl_select_state(cs35l43_default_pinctrl, state1);
		if (ret) {
			dev_err(cs35l43->dev, "cannot select pinctrl state'\n");
			goto err;
		}
	}

	if(cs35l43->bind_product && !strcmp(cs35l43->bind_product, "jinghu")) {
		struct pinctrl *cs35l43_len_pinctrl = devm_pinctrl_get(cs35l43->dev);
		if (IS_ERR(cs35l43_len_pinctrl)) {
			if (PTR_ERR(cs35l43_len_pinctrl) == -EPROBE_DEFER) {
				dev_err(cs35l43->dev, "pinctrl not ready\n");
				goto err;
			}
			dev_info(cs35l43->dev, "Target does not use pinctrl\n");
			cs35l43_len_pinctrl = NULL;
			goto err;
		}
		struct pinctrl_state *state = pinctrl_lookup_state(cs35l43_len_pinctrl, "gpio_len_enable");
		if (IS_ERR(state)) {
			dev_err(cs35l43->dev, "cannot find'\n");
			goto err;
		}
		ret = pinctrl_select_state(cs35l43_len_pinctrl, state);
		if (ret) {
			dev_err(cs35l43->dev, "cannot select pinctrl state'\n");
			goto err;
		}
		struct pinctrl *cs35l43_default_pinctrl = devm_pinctrl_get(cs35l43->dev);
		if (IS_ERR(cs35l43_default_pinctrl)) {
			if (PTR_ERR(cs35l43_default_pinctrl) == -EPROBE_DEFER) {
				dev_err(cs35l43->dev, "pinctrl not ready\n");
				goto err;
			}
			dev_info(cs35l43->dev, "Target does not use pinctrl\n");
			cs35l43_default_pinctrl = NULL;
			goto err;
		}
		struct pinctrl_state *state1 = pinctrl_lookup_state(cs35l43_default_pinctrl, "default");
		if (IS_ERR(state1)) {
			dev_err(cs35l43->dev, "cannot find'\n");
			goto err;
		}
		ret = pinctrl_select_state(cs35l43_default_pinctrl, state1);
		if (ret) {
			dev_err(cs35l43->dev, "cannot select pinctrl state'\n");
			goto err;
		}
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 6\n");

	/* returning NULL can be an option if in stereo mode */
	cs35l43->reset_gpio = devm_gpiod_get_optional(cs35l43->dev, "reset",
							GPIOD_OUT_LOW);
	if (IS_ERR(cs35l43->reset_gpio)) {
		ret = PTR_ERR(cs35l43->reset_gpio);
		cs35l43->reset_gpio = NULL;
		if (ret == -EBUSY) {
			dev_info(cs35l43->dev,
				 "Reset line busy, assuming shared reset\n");
		} else {
			dev_err(cs35l43->dev,
				"Failed to get reset GPIO: %d\n", ret);
			goto err;
		}
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 7\n");
	if (cs35l43->reset_gpio) {
		/* satisfy minimum reset pulse width spec */
		usleep_range(2000, 2100);
		gpiod_set_value_cansleep(cs35l43->reset_gpio, 1);
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 8\n");

	usleep_range(200000, 210000);

	/* Add for rcv/spk switch */
	if(cs35l43->bind_product && !strcmp(cs35l43->bind_product, "dijun")){
		cs35l43_rcv_handset_switch_init(cs35l43);
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 9\n");

	ret = regmap_read(cs35l43->regmap, CS35L43_DEVID, &regid);
	if (ret < 0) {
		dev_err(cs35l43->dev, "Get Device ID failed\n");
		goto err;
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 10\n");

	ret = regmap_read(cs35l43->regmap, CS35L43_REVID, &revid);
	if (ret < 0) {
		dev_err(cs35l43->dev, "Get Revision ID failed\n");
		goto err;
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 11\n");

	ret = regmap_register_patch(cs35l43->regmap,
			cs35l43_errata_patch,
			ARRAY_SIZE(cs35l43_errata_patch));
	if (ret < 0) {
		dev_err(cs35l43->dev, "Failed to apply errata patch %d\n", ret);
		goto err;
	}
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 12\n");
	cs35l43->reset_times = 0;

	cs35l43->hibernate_state = CS35L43_HIBERNATE_NOT_LOADED;
	mutex_init(&cs35l43->hb_lock);
	mutex_init(&cs35l43->err_lock);

	cs35l43->mbox_wq = create_singlethread_workqueue("cs35l43_mbox");
	INIT_WORK(&cs35l43->mbox_work, cs35l43_mbox_work);

	cs35l43->err_wq = create_singlethread_workqueue("cs35l43_err");
	INIT_WORK(&cs35l43->err_work, cs35l43_error_work);

	irq_pol = cs35l43_irq_gpio_config(cs35l43);
	regmap_write(cs35l43->regmap, CS35L43_IRQ1_MASK_1, 0xFFFFFFFF);
	regmap_update_bits(cs35l43->regmap, CS35L43_IRQ1_MASK_1,
				CS35L43_AMP_ERR_EINT1_MASK |
				CS35L43_BST_SHORT_ERR_EINT1_MASK |
				CS35L43_BST_DCM_UVP_ERR_EINT1_MASK |
				CS35L43_BST_OVP_ERR_EINT1_MASK |
				CS35L43_DC_WATCHDOG_IRQ_RISE_EINT1_MASK |
				CS35L43_WKSRC_STATUS6_EINT1_MASK |
				CS35L43_WKSRC_STATUS_ANY_EINT1_MASK, 0);
	regmap_write(cs35l43->regmap, CS35L43_IRQ1_MASK_2, 0xFFFFFFFF);
	regmap_update_bits(cs35l43->regmap, CS35L43_IRQ1_MASK_2,
				CS35L43_PLL_UNLOCK_FLAG_RISE_EINT1_MASK |
				CS35L43_PLL_LOCK_EINT1_MASK, 0);
	regmap_write(cs35l43->regmap, CS35L43_IRQ1_MASK_3, 0xFFFFFFFF);
	regmap_update_bits(cs35l43->regmap, CS35L43_IRQ1_MASK_3,
				CS35L43_DSP1_NMI_ERR_EINT1_MASK |
				CS35L43_DSP1_MPU_ERR_EINT1_MASK |
				CS35L43_DSP1_STRM_ARB_ERR_EINT1_MASK, 0);

	regmap_update_bits(cs35l43->regmap, CS35L43_ALIVE_DCIN_WD,
				CS35L43_DCIN_WD_EN_MASK,
				CS35L43_DCIN_WD_EN_MASK);
	regmap_update_bits(cs35l43->regmap, CS35L43_ALIVE_DCIN_WD,
				CS35L43_DCIN_WD_THLD_MASK,
				1 << CS35L43_DCIN_WD_THLD_SHIFT);

	/* ACK core wakeup message before core disabled in dsp_init */
	regmap_write(cs35l43->regmap, CS35L43_IRQ1_EINT_1,
					CS35L43_DSP_VIRTUAL2_MBOX_WR_EINT1_MASK);

	ret = devm_request_threaded_irq(cs35l43->dev, cs35l43->irq, NULL,
				cs35l43_irq, IRQF_ONESHOT | IRQF_SHARED |
				irq_pol, "cs35l43", cs35l43);
	dev_info(cs35l43->dev, "DEBUG cs35l43 probe 13\n");

	cs35l43_dsp_init(cs35l43);

	if (cs35l43->low_pwr_mode == CS35L43_LOW_PWR_MODE_HIBERNATE)
		cs35l43_pm_runtime_setup(cs35l43);

	ret = snd_soc_register_component(cs35l43->dev,
					&soc_component_dev_cs35l43,
					cs35l43_dai, ARRAY_SIZE(cs35l43_dai));
	if (ret < 0) {
		dev_err(cs35l43->dev, "%s: Register codec failed\n", __func__);
#if IS_ENABLED(CONFIG_MIEV)
		mievent_report(906001352,"PA detection exception",cs35l43->dev);
#endif
		goto err_pm;
	}

	if (cs35l43->low_pwr_mode == CS35L43_LOW_PWR_MODE_HIBERNATE)
		pm_runtime_put_autosuspend(cs35l43->dev);

	dev_info(cs35l43->dev, "Cirrus Logic cs35l43 (%x), Revision: %02X\n",
			regid, revid);

	return 0;

err_pm:
	pm_runtime_disable(cs35l43->dev);
	pm_runtime_put_noidle(cs35l43->dev);
	cs35l43_wm_adsp2_remove(&cs35l43->dsp);
	mutex_destroy(&cs35l43->hb_lock);
err:
probe_err_count++;
#ifdef PROBE_FAILED_REGISTER_DUMMY_DAI
if (probe_err_count >= probe_max_count) {
	dev_warn(cs35l43->dev, "%s: Register dummy codec\n", __func__);
#if IS_ENABLED(CONFIG_MIEV)
	mievent_report(906001351,"PA internal exception",cs35l43->dev);
#endif
	memset(&dummy_codec, 0, sizeof(struct snd_soc_component_driver));
	ret =  snd_soc_register_component(cs35l43->dev, &dummy_codec,
	&dummy_dai, 1);
	if (ret < 0) {
		dev_err(cs35l43->dev, "%s: Register dummy codec failed\n", __func__);
	}
	probe_err_count = 0;
	return 0;
}
#endif
	regulator_bulk_disable(cs35l43->num_supplies, cs35l43->supplies);
	return ret;
}

int cs35l43_remove(struct cs35l43_private *cs35l43)
{
	pm_runtime_get_sync(cs35l43->dev);
	pm_runtime_disable(cs35l43->dev);
	regulator_bulk_disable(cs35l43->num_supplies, cs35l43->supplies);
	snd_soc_unregister_component(cs35l43->dev);
	cs35l43_wm_adsp2_remove(&cs35l43->dsp);
	pm_runtime_put_noidle(cs35l43->dev);
	mutex_destroy(&cs35l43->hb_lock);

	return 0;
}

static void cs35l43_pm_runtime_setup(struct cs35l43_private *cs35l43)
{
	struct device *dev = cs35l43->dev;

	pm_runtime_set_autosuspend_delay(dev, 3000);
	pm_runtime_use_autosuspend(dev);
	pm_runtime_mark_last_busy(dev);
	pm_runtime_set_active(dev);
	pm_runtime_get_noresume(dev);
	pm_runtime_enable(dev);
}

int mievent_report(unsigned int eventid,const char *value,struct device *dev)
{
#if IS_ENABLED(CONFIG_MIEV)
	struct misight_mievent *mievent;
	char i2c_info[20];

	sprintf(i2c_info,"%s",dev->kobj.name);
	dev_info(dev, "%s: reg = %s, KeyWord = %s DFS report\n", __func__, i2c_info,value);
	mievent  = cdev_tevent_alloc(eventid);
	cdev_tevent_add_str(mievent, "I2cAddress",i2c_info);
	cdev_tevent_add_str(mievent, "Keyword", value);
	cdev_tevent_write(mievent);
	cdev_tevent_destroy(mievent);
#endif
	return 0;
}

MODULE_DESCRIPTION("ASoC CS35L43 driver");
MODULE_AUTHOR("David Rhodes, Cirrus Logic Inc, <david.rhodes@cirrus.com>");
MODULE_LICENSE("GPL");
