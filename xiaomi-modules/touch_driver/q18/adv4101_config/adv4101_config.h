/********************************************************************************************************
*																										*
* Copyright(c) 2020 Analog Devices, Inc. All Rights Reserved.											*
* This software is proprietary and confidential to Analog Devices, Inc. and its licensors.				*
* By using this software you agree to the terms of the associated Analog Devices License Agreement.		*
*																										*
********************************************************************************************************/

#ifndef ADV4101_CONFIG_H
#define ADV4101_CONFIG_H

#include <linux/gpio.h>
#include <linux/i2c.h>
#include <linux/interrupt.h>
#include <linux/module.h>

#define I2C_INTERFACE_COUNT 7
#define SPI_INTERFACE_COUNT 2
#define GPIO_INTERFACE_COUNT 51
#define LINK_CLK_HZ 115200000
#define P1MODE_I2C_CLK_HZ 10000000
#define P2MODE_I2C_CLK_HZ 10000000
#define P2_INITIAL_CLK_HZ 19200000
#define P1_P2_I2C_SYS_CLK_HZ 9600000

struct adv4101_i2c_params {
    bool enable;
    int i2c_freq;
    bool bit_stretch_en;  // 0 for bit stretch, 1 for byte stretch
    bool eack_en;         // enable or disable early ACK.
    bool rd_prefetch_en;  // prefetch read value
    int rd_prefetch_len;  // read prefetch length
};

struct adv4101_spi_params {
    bool enable;
    int cs_spi_freq[4];  // 0-20MHz
};

struct adv4101_audio_params {
    bool enable;
};

struct adv4101_gpio_params {
    bool enable;
    bool gpio_dir;  // 0 - local input remote output; 1- remote input local output
};

struct adv4101_device_config {
    struct adv4101_i2c_params i2c[7];
    struct adv4101_spi_params spi[2];
    struct adv4101_audio_params audio_param;
    struct adv4101_gpio_params gpio[51];
};

#endif  // ADV4101_CONFIG_H
