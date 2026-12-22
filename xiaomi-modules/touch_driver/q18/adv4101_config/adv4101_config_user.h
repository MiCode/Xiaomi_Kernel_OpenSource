/********************************************************************************************************
*																										*
* Copyright(c) 2020 Analog Devices, Inc. All Rights Reserved.											*
* This software is proprietary and confidential to Analog Devices, Inc. and its licensors.				*
* By using this software you agree to the terms of the associated Analog Devices License Agreement.		*
*																										*
********************************************************************************************************/

#ifndef ADV4101_CONFIG_USER_H
#define ADV4101_CONFIG_USER_H
/* All the parameters in this file are set to default, please modify based on the requirement */

#define AUDIO_MODE                                                                                 \
	0 // Provide Audio Mode: 0-Bidirectional I2S: 1-I2S in and SPDIF out: 2-SPDIF in and I2S
	  // output: 3-SPDIF IN/OUT
#define P2_LINK_CLK_MULT                                                                           \
	6 // Select Multiplier 'N' in 19.2xN for P2 mode frequency:- N can range from 1-6, e.g:
	  // 6-> 19.2x6 = 115.2MHz
#define P2_LINK_CLK_HZ (19200000 * P2_LINK_CLK_MULT) // in Hz
#define P0_LINK_CLK_HZ 4000000			     // Set 2 or 4 MHz for P0 mode
#define LOCAL_I2C_SLAVE_ADDR  0x22		     // Set the Local device 7-bit slave address
#define REMOTE_I2C_SLAVE_ADDR 0x20		     // Set the Remote device 7-bit slave address
#define LOCAL_I2C_SLAVE_ADDR_old  0x0A		     // Set the Local device 7-bit slave address
#define REMOTE_I2C_SLAVE_ADDR_old 0x0B		     // Set the Remote device 7-bit slave address

#include "adv4101_config.h"
#include "adv4101_pinmux.h"

// ADV4101's interfaces' parameters configuration
static struct adv4101_device_config dev_config = {
	//#7 I2C INTERFACE(S) CONFIGURATION
	{
	/*
	 * bit_stretch_en = 0: I2C Bit Stretching is used as default; = 1: I2C Byte Stretching is
	 * used as default rd_prefetch_en = 1: enables, 0: disables the read prefetch
	 * rd_prefetch_len ranges from 0-3: number of read prefetch bytes; only works when set along
	 * with rd_prefetch_en
	 */
	{.enable = 1,
	 .i2c_freq = 400000,
	 .bit_stretch_en = 1,
	 .eack_en = 0,
	 .rd_prefetch_en = 0,
	 .rd_prefetch_len = 0}, // I2C_0
	{.enable = 1,
	 .i2c_freq = 400000,
	 .bit_stretch_en = 1,
	 .eack_en = 0,
	 .rd_prefetch_en = 0,
	 .rd_prefetch_len = 0}, // I2C_1
	{.enable = 0,
	 .i2c_freq = 400000,
	 .bit_stretch_en = 1,
	 .eack_en = 0,
	 .rd_prefetch_en = 0,
	 .rd_prefetch_len = 0}, // I2C_2
	{.enable = 1,
	 .i2c_freq = 1000000,
	 .bit_stretch_en = 1,
	 .eack_en = 0,
	 .rd_prefetch_en = 0,
	 .rd_prefetch_len = 0}, // I2C_3
	{.enable = 1,
	 .i2c_freq = 1000000,
	 .bit_stretch_en = 1,
	 .eack_en = 0,
	 .rd_prefetch_en = 0,
	 .rd_prefetch_len = 0}, // I2C_4
	{.enable = 0,
	 .i2c_freq = 400000,
	 .bit_stretch_en = 1,
	 .eack_en = 0,
	 .rd_prefetch_en = 0,
	 .rd_prefetch_len = 0}, // I2C_5
	{.enable = 0,
	 .i2c_freq = 400000,
	 .bit_stretch_en = 1,
	 .eack_en = 0,
	 .rd_prefetch_en = 0,
	 .rd_prefetch_len = 0} // I2C_6
	},

	//#2 SPI INTERFACE(S) CONFIGURATION
	{
	/*
	 * Set the frequency in Hz for each CS that's active, for inactive CS set -1
	 */
	{.enable = 1,
	 .cs_spi_freq[0] = 7020000,
	 .cs_spi_freq[1] = -1,
	 .cs_spi_freq[2] = -1,
	 .cs_spi_freq[3] = -1}, // SPI_0

	{.enable = 1,
	 .cs_spi_freq[0] = 16000000,
	 .cs_spi_freq[1] = -1,
	 .cs_spi_freq[2] = -1,
	 .cs_spi_freq[3] = -1} // SPI_1
	},

	// AUDIO INTERFACE CONFIGURATION
	{.enable = 1}, // AUDIO

	// GPIO CONFIGURATION
	{
	/*
	 * gpio_dir = 0: Local as GPIO IN & Remote as GPIO OUT; = 1: Local as GPIO OUT & Remote as
	 * GPIO IN This GPIO configuration is only applicable when the corresponding pin is
	 * configured as GPIO in the pinmux configuration
	 */
	{.enable = true, .gpio_dir = 0}, // GPIO0_0
	{.enable = true, .gpio_dir = 1},  // GPIO0_1
	{.enable = true, .gpio_dir = 1},  // GPIO0_2
	{.enable = true, .gpio_dir = 1},  // GPIO0_3
	{.enable = true, .gpio_dir = 1}, // GPIO0_4
	{.enable = true, .gpio_dir = 0}, // GPIO0_5
	{.enable = true, .gpio_dir = 0},  // GPIO0_6
	{.enable = true, .gpio_dir = 1},  // GPIO0_7
	{.enable = true, .gpio_dir = 0}, // GPIO0_8
	{.enable = false, .gpio_dir = 0}, // GPIO0_9
	{.enable = false, .gpio_dir = 0}, // GPIO0_10
	{.enable = false, .gpio_dir = 0}, // GPIO0_11
	{.enable = false, .gpio_dir = 0}, // GPIO1_0
	{.enable = false, .gpio_dir = 0}, // GPIO1_1
	{.enable = false, .gpio_dir = 1},  // GPIO1_2
	{.enable = false, .gpio_dir = 1},  // GPIO1_3
	{.enable = false, .gpio_dir = 0}, // GPIO1_4
	{.enable = false, .gpio_dir = 0}, // GPIO1_5
	{.enable = false, .gpio_dir = 0}, // GPIO1_6
	{.enable = false, .gpio_dir = 0}, // GPIO1_7
	{.enable = true, .gpio_dir = 1},  // GPIO1_8
	{.enable = false, .gpio_dir = 0}, // GPIO1_9
	{.enable = false, .gpio_dir = 0}, // GPIO1_10
	{.enable = false, .gpio_dir = 0}, // GPIO1_11
	{.enable = false, .gpio_dir = 0}, // GPIO1_12
	{.enable = false, .gpio_dir = 0}, // GPIO2_0
	{.enable = false, .gpio_dir = 0}, // GPIO2_1
	{.enable = false, .gpio_dir = 0}, // GPIO2_2
	{.enable = false, .gpio_dir = 0}, // GPIO2_3
	{.enable = false, .gpio_dir = 0}, // GPIO2_4
	{.enable = false, .gpio_dir = 1},  // GPIO2_5
	{.enable = false, .gpio_dir = 1},  // GPIO2_6
	{.enable = true, .gpio_dir = 0},  // GPIO2_7
	{.enable = true, .gpio_dir = 1},  // GPIO2_8
	{.enable = true, .gpio_dir = 1},  // GPIO2_9
	{.enable = true, .gpio_dir = 0}, // GPIO2_10
	{.enable = true, .gpio_dir = 1}, // GPIO2_11
	{.enable = true, .gpio_dir = 1},  // GPIO3_0
	{.enable = true, .gpio_dir = 0}, // GPIO3_1
	{.enable = true, .gpio_dir = 0},  // GPIO3_2
	{.enable = true, .gpio_dir = 0},  // GPIO3_3
	{.enable = false, .gpio_dir = 0},  // GPIO3_4
	{.enable = false, .gpio_dir = 0},  // GPIO3_5
	{.enable = false, .gpio_dir = 0},  // GPIO3_6
	{.enable = false, .gpio_dir = 0},  // GPIO3_7
	{.enable = false, .gpio_dir = 1},  // GPIO3_8
	{.enable = false, .gpio_dir = 0}, // GPIO3_9
	{.enable = true, .gpio_dir = 1}, // GPIO3_10
	{.enable = true, .gpio_dir = 0}, // GPIO3_11
	{.enable = true, .gpio_dir = 1},  // GPIO3_12
	{.enable = true, .gpio_dir = 1},  // GPIO0_14
	}};

// PINMUX CONFIGURATION
static const struct pinmux_options pin_options[] = {
	/*
	 * List of functions supported by each pin is provided in comments
	 * Below is the default pin configuration
	 * Users can select/change a pin function from the provided list for each pin
	 */
	{P0_GPIO0_0},    //{P0_GPIO0_0,    P0_I2C2_SCL,     P0_SPI1_CLK}
	{P1_GPIO0_1},    //{P1_GPIO0_1,    P1_I2C2_SDA,     P1_SPI1_MOSI}
	{P2_GPIO0_2},    //{P2_GPIO0_2,    P2_I2C3_SCL,     P2_SPI1_MISO}
	{P3_GPIO0_3},    //{P3_GPIO0_3,    P3_I2C3_SDA,     P3_SPI1_CS0}
	{P4_GPIO0_4},    //{P4_GPIO0_4,    P4_I2C4_SCL,     P4_SPI1_CS1}
	{P5_GPIO0_5},    //{P5_GPIO0_5,    P5_I2C4_SDA,     P5_SPI0_CLK}
	{P6_GPIO0_6},    //{P6_GPIO0_6,    P6_I2C5_SCL,     P6_SPI0_MOSI,    P6_I2C6_SCL}
	{P7_GPIO0_7},    //{P7_GPIO0_7,    P7_I2C5_SDA,     P7_SPI0_MISO,    P7_I2C6_SDA}
	{P8_GPIO0_8},    //{P8_GPIO0_8,    P8_I2C6_SCL,     P8_SPI0_CS0}
	{P9_GPIO0_9},    //{P9_GPIO0_9,    P9_I2C6_SDA,     P9_SPI0_CS1}
	{P10_GPIO0_10},  //{P10_GPIO0_10,  P10_I2C1_SCL,    P10_SPI0_CS2,    P10_SPI1_CS2}
	{P11_GPIO0_11},  //{P11_GPIO0_11,  P11_I2C1_SDA,    P11_SPI0_CS3,    P11_SPI1_CS3}
	{P12_I2C0_SCL},  //{P12_I2C0_SCL,  P12_GPIO1_0,     P12_SPI1_CS2,    P12_I2C4_SCL}
	{P13_I2C0_SDA},  //{P13_I2C0_SDA,  P13_GPIO1_1,     P13_SPI1_CS1,    P13_I2C4_SDA}
	{P14_I2C1_SCL},  //{P14_I2C1_SCL,  P14_GPIO1_2,     P14_SPI1_CS2,    P14_I2C5_SCL}
	{P15_I2C1_SDA},  //{P15_I2C1_SDA,  P15_GPIO1_3,     P15_SPI1_CS1,    P15_I2C5_SDA}
	{P16_SPI0_CLK},  //{P16_GPIO1_4,   P16_SPI0_CLK,    P16_I2C2_SCL}
	{P17_SPI0_MOSI}, //{P17_GPIO1_5,   P17_SPI0_MOSI,   P17_I2C2_SDA}
	{P18_SPI0_MISO}, //{P18_GPIO1_6,   P18_SPI0_MISO,   P18_I2C3_SCL}
	{P19_SPI0_CS0},  //{P19_GPIO1_7,   P19_SPI0_CS0,    P19_I2C3_SDA}
	{P20_GPIO1_8},   //{P20_GPIO1_8,   P20_SPI0_CS1,    P20_I2C4_SCL}
	{P21_I2S_CLK},   //{P21_I2S_CLK,   P21_GPIO1_9,     P21_I2C4_SDA,    P21_SPI1_CLK}
	{P22_I2S_WS},    //{P22_I2S_WS,    P22_GPIO1_10,    P22_I2C5_SCL,    P22_SPI1_MOSI}
	{P23_I2S_DI},    //{P23_I2S_DI,    P23_GPIO1_11,    P23_I2C5_SDA,    P23_SPI1_MISO}
	{P24_I2S_DO},    //{P24_I2S_DO,    P24_GPIO1_12,    P24_SPI1_CS0}
	{P25_SPI1_CLK},  //{P25_GPIO2_0,   P25_SPI1_CLK,    P25_I2C2_SCL,    P25_I2S_CLK}
	{P26_SPI1_MOSI}, //{P26_GPIO2_1,   P26_SPI1_MOSI,   P26_I2C2_SDA,    P26_I2S_WS}
	{P27_SPI1_MISO}, //{P27_GPIO2_2,   P27_SPI1_MISO,   P27_I2C3_SCL,    P27_I2S_DI}
	{P28_SPI1_CS0},  //{P28_GPIO2_3,   P28_SPI1_CS0,    P28_I2C3_SDA,    P28_I2S_DO}
	{P29_GPIO2_4},   //{P29_GPIO2_4,   P29_I2C4_SCL,    P29_SPI1_CS1}
	{P30_GPIO2_5},   //{P30_GPIO2_5,   P30_I2C4_SDA,    P30_SPI0_CLK}
	{P31_GPIO2_6},   //{P31_GPIO2_6,   P31_I2C5_SCL,    P31_SPI0_MOSI}
	{P32_GPIO2_7},   //{P32_GPIO2_7,   P32_I2C5_SDA,    P32_SPI0_MISO}
	{P33_GPIO2_8},   //{P33_I2C6_SCL,  P33_GPIO2_8,     P33_SPI0_CS0}
	{P34_GPIO2_9},   //{P34_I2C6_SDA,  P34_GPIO2_9,     P34_SPI0_CS1}
	{P35_GPIO2_10},  //{P35_GPIO2_10,  P35_I2C0_SCL,    P35_SPI0_CS2}
	{P36_GPIO2_11},  //{P36_GPIO2_11,  P36_I2C0_SDA,    P36_SPI0_CS3,    P36_I2C6_SCL}
	{P37_GPIO3_0},   //{P37_GPIO3_0,   P37_I2C0_SCL,    P37_SPI1_CS2,    P37_I2C4_SCL}
	{P38_GPIO3_1},   //{P38_GPIO3_1,   P38_I2C0_SDA,    P38_SPI1_CS1,    P38_I2C4_SDA}
	{P39_GPIO3_2},   //{P39_GPIO3_2,   P39_I2C1_SCL,    P39_SPI0_CS3,    P39_I2C5_SCL}
	{P40_GPIO3_3},   //{P40_GPIO3_3,   P40_I2C1_SDA,    P40_SPI0_CS2,    P40_I2C5_SDA}
	{P41_I2C2_SCL},   //{P41_I2C2_SCL,  P41_GPIO3_4,     P41_SPI0_CLK}
	{P42_I2C2_SDA},   //{P42_I2C2_SDA,  P42_GPIO3_5,     P42_SPI0_MOSI}
	{P43_I2C3_SCL},  //{P43_I2C3_SCL,  P43_GPIO3_6,     P43_SPI0_MISO}
	{P44_I2C3_SDA},  //{P44_I2C3_SDA,  P44_GPIO3_7,     P44_SPI0_CS0}
	{P45_I2C4_SCL},  //{P45_I2C4_SCL,  P45_GPIO3_8,     P45_SPI0_CS1}
	{P46_I2C4_SDA},  //{P46_I2C4_SDA,  P46_GPIO3_9,     P46_SPI1_CLK}
	{P47_GPIO3_10},  //{P47_I2C5_SCL,  P47_GPIO3_10,    P47_SPI1_MOSI}
	{P48_GPIO3_11},  //{P48_I2C5_SDA,  P48_GPIO3_11,    P48_SPI1_MISO}
	{P49_GPIO3_12},  //{P49_GPIO3_12,  P49_SPI1_CS0}
	{P50_GPIO0_14}   //{P50_GPIO0_14,  P50_IRQ,         P50_I2C6_SDA
};
#endif // ADV4101_CONFIG_USER_H
