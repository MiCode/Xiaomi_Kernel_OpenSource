/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: head file for sesnorhub dts
 *
 */

#ifndef __SENSORHUB_DTS_H__
#define __SENSORHUB_DTS_H__

#if defined(__KERNEL__) && !defined(__NuttX__)
#include <linux/stddef.h>
#else
#include <stddef.h>
#endif

#define SH_EXCLUDED_TYPE_NUM 25
#define SH_I3C_MASTER_NUM    8
#define SH_DRIVERID_LEN 15
#define SH_UART_NUM 6
#define SH_SPI_NUM 7
#define SH_AOC_SUB_LDO_MAX  10
#define SH_AOC_GPIO_MAX     8
#define SH_AOC_NAME_LEN     12
#define SH_AOC_WLDO_MAX     2
#define SH_AOC_LDO_MAX      8
#define SH_AOC_CAM_RGLTER_MAX 6

#define SH_OIS_CAM_MAX      3
#define SH_OIS_WLDO_MAX     2
#define SH_OIS_GPIO_MAX     4
#define SH_OIS_RGLTR_NAME_LEN 12
#define SH_OIS_NAME_LEN     32

#define SH_DISPLAY_COUNT_MAX 2

enum sensor_index {
	SH_SENSOR_AMG_INDEX = 0,
	SH_SENSOR_MAG_INDEX = 1,
	SH_SENSOR_ALS_INDEX = 2,
	SH_SENSOR_FLICKER_INDEX = 3,
	SH_SENSOR_BAR_INDEX = 4,
	SH_SENSOR_SAR_INDEX = 5,
	SH_SENSOR_TOF_INDEX = 6,
	SH_SENSOR_HALL_INDEX = 7,
	SH_SENSOR_TOUCH_INDEX = 8,
	SH_SENSOR_OIS_INDEX = 9,
	SH_SENSOR_AMG_FLIP_INDEX = 10,
	SH_SENSOR_DIGHALL_INDEX = 11,
	SH_SENSOR_MAG_KEYBOARD_INDEX = 12,
	SH_SENSOR_ALS_FLIP_INDEX = 13,
	SH_SENSOR_MAX_INDEX
};

enum sensor_bus_type {
	SH_BUS_I2C = 0,
	SH_BUS_I3C = 1,
	SH_BUS_SPI = 2,
	SH_BUS_TYPE_MAX
};

enum sh_aoc_cam_id {
	SH_AOC_CAM_REAR,
	SH_AOC_CAM_FRONT,
	SH_AOC_CAM_FRONT_AUX,
	SH_AOC_CAM_MAX,
};

enum sh_aoc_clk_vote_level {
	SH_AOC_CSI_CLK_VOTE_LOW,
	SH_AOC_CSI_CLK_VOTE_STANDBY,
	SH_AOC_CSI_CLK_VOTE_NORMAL,
	SH_AOC_CSI_CLK_VOTE_MAX,
};

enum platform_device_type {
	DEVICE_TYPE_UNKNOWN = 0,
	DEVICE_TYPE_PHONE_FOLD = 1,
	DEVICE_TYPE_PHONE = 2,
	DEVICE_TYPE_PAD = 3,
	DEVICE_TYPE_UDP_CDC = 4,
	DEVICE_TYPE_UDP_PAD = 5,
	DEVICE_TYPE_UDP_PHONE = 6,
	DEVICE_TYPE_MAX
};

struct sh_i3c_master {
	uint16_t i3c_master_id;
	uint16_t i3c_slave_num;
	uint16_t i2c_slave_num;
	uint16_t reserved;
};

struct sh_dts_i3c_info {
	struct sh_i3c_master i3c_master[SH_I3C_MASTER_NUM];
	uint16_t i3c_master_num;
	uint16_t reserved[3];
};

struct sh_uart {
	uint16_t tx_gpio;
	uint16_t rx_gpio;
	uint32_t baud;
	uint16_t is_enable;
	uint16_t reserved[3];
};

struct sh_dts_uart_info {
	struct sh_uart uart[SH_UART_NUM];
	uint16_t uart_num;
	uint16_t reserved[3];
};

struct sh_spi {
	uint8_t is_wrapper;
	uint8_t is_three_wire;
	uint8_t spi_frf;
	uint8_t is_enable;
	uint8_t slave_num;
	uint8_t reserved[3];
};

struct sh_dts_spi_info {
	struct sh_spi spi[SH_SPI_NUM];
	uint16_t spi_num;
	uint16_t reserved[3];
};

struct sh_dts_conn_info {
	uint16_t is_conn_exist;
	uint16_t is_wcn_exist;
	uint16_t is_gnss_exist;
	uint16_t is_modem_exist;
};

struct sh_dts_sensor_common_info {
	uint16_t bus_speed_khz;
	uint16_t chip_id_addr;
	uint8_t chip_id_val;
	uint8_t bus_type;
	uint8_t bus_num;
	uint8_t slave_address;
	uint8_t driver_id[SH_DRIVERID_LEN];
	uint8_t preset;
	uint8_t index;
	uint8_t resv[7];
};

struct sh_dts_sensor_type_info {
	uint8_t index;
	uint8_t child_num;
	uint8_t loaded_idx;
	uint8_t resv[5];
};

struct sh_dts_als_info {
	struct sh_dts_sensor_common_info common_info;
	uint8_t irq_num;
	uint8_t vsync_irq_num;
	uint8_t resv[6];
};

struct sh_dts_amg_info {
	struct sh_dts_sensor_common_info common_info;
	uint64_t i3c_device_id_pid;
	uint8_t i3c_device_id_flags;
	uint8_t i3c_device_id_dcr;

	uint8_t orientation[3];
	uint8_t irq_num;
	uint8_t resv[2];
};

struct sh_dts_mag_info {
	struct sh_dts_sensor_common_info common_info;

	uint8_t orientation[3];
	uint8_t resv[5];
};

struct sh_dts_ois_info {
	struct sh_dts_sensor_common_info common_info;
	uint16_t bus_speed_khz_x;
	uint16_t bus_speed_khz_y;
	uint8_t bus_type_x;
	uint8_t bus_num_x;
	uint8_t slave_address_x;
	uint8_t bus_type_y;
	uint8_t bus_num_y;
	uint8_t slave_address_y;

	uint8_t orientation[3];
	uint8_t resv[3];
};

struct sh_dts_hall_info {
	struct sh_dts_sensor_common_info common_info;
	uint8_t gpio_n;
	uint8_t gpio_s;
	uint8_t resv[6];
};

struct sh_dts_touch_info {
	struct sh_dts_sensor_common_info common_info;
	uint8_t irq_gpio;
	uint8_t cs_gpio;
	uint8_t spi_mode;
	uint8_t spi_bits_per_word;
	uint8_t resv[4];
};

struct sh_dts_kernel_time_sync_info {
	uint64_t kernel_syscount_ns;
	uint64_t shub_timestamp_ns;
	uint64_t utc_time_ns;
};
struct cam_wldo_info {
	uint32_t ldo_volt_base[SH_AOC_LDO_MAX];
	uint32_t ldo_volt_step[SH_AOC_LDO_MAX];
	uint32_t delay_after_rst;
	uint32_t wldo_i2c_freq;
	uint8_t pre_gpio[SH_AOC_GPIO_MAX];
	uint8_t ldo_regaddr[SH_AOC_LDO_MAX];
	uint8_t en_gpio;
	uint8_t ldo_count;
	uint8_t i2c_mst_port;
	uint8_t wldo_chipid;
	uint8_t wldo_chipid_addr;
	uint8_t wldo_en_addr;
	uint8_t wldo_slave_addr;
	uint8_t pre_gpio_cnt;
	uint8_t wldo_name[SH_AOC_NAME_LEN];
	uint8_t i2c_mst_name[SH_AOC_NAME_LEN];
};

struct csiphy_info {
	uint8_t csi_fixvp[SH_AOC_NAME_LEN];
	uint8_t volt_names[SH_AOC_NAME_LEN];
	uint8_t clk_name[SH_AOC_NAME_LEN];
	uint16_t clk_rate_low;
	uint16_t clk_rate_standby;
	uint16_t clk_rate_normal;
	uint8_t resv[6];
};

struct cam_power_seq {
	uint32_t seq_type;
	uint32_t config_val;
	uint32_t delay_ms;
	uint8_t resv[4];
};

struct ldo_info {
	uint8_t index;
	uint8_t ldo_name[SH_AOC_NAME_LEN];
	uint8_t resv[3];
};

struct rgltr_dev_info {
	struct ldo_info ldo_dev;
	uint32_t min_volt;
	uint32_t max_volt;
	uint8_t name[SH_AOC_NAME_LEN];
	uint8_t resv[4];
};

struct cam_rgltr_info {
	struct rgltr_dev_info rgltr_dev[SH_AOC_CAM_RGLTER_MAX];
	uint8_t wldo_name[SH_AOC_NAME_LEN];
	uint8_t cam_rgltr_cnt;
	uint8_t resv[3];
};

struct gpio_config {
	uint32_t gpio_num;
	uint8_t name[SH_AOC_NAME_LEN];
	uint16_t mode;
	uint8_t resv[6];
};

struct cam_io_info {
	struct gpio_config gpios[SH_AOC_GPIO_MAX];
	uint32_t gpio_count;
	uint8_t resv[4];
};

struct cam_clk_info {
	uint32_t clk_cnt;
	uint32_t clock;
	uint32_t clk_rate_normal;
	uint8_t name[SH_AOC_NAME_LEN];
};

struct cam_power_info {
	struct cam_rgltr_info cam_rgltr;
	struct cam_io_info cam_io;
	struct cam_clk_info cam_clk;
	uint8_t aoc_cam_id;
	uint8_t ap_cam_id;
	uint8_t int_gpio;
	uint8_t is_used;
	uint8_t resv[4];
};

struct sh_dts_aoc_cam_power_info {
	struct cam_wldo_info wldo_dev[SH_AOC_WLDO_MAX];
	struct cam_power_info cam_power[SH_AOC_CAM_MAX];
	struct csiphy_info csiphy;
	uint8_t wldo_dev_cnt;
	uint8_t aoc_cam_cnt;
	uint8_t resv[6];
};

struct sh_dts_aitp_cfg_t {
	uint8_t rx_num;
	uint8_t tx_num;
	uint8_t reserved[6];
};

struct sh_misc_info {
	uint32_t vdd_csi;
	uint32_t reserved;
};

struct sh_dts_dsi_ctrl_info {
	uint32_t video_mode_type;
	uint32_t dsi_panel_bpp;
	uint32_t ipi_clk;
	uint32_t ipi_clk_div;
	uint8_t manual_mode_en;
	uint8_t auto_calc_en;
	uint8_t is_video_mode;
	uint8_t hs_link_en;
	uint8_t dsc_en;
	uint8_t bta_en;
	uint8_t eotp_en;
	uint8_t reserved;
};

struct sh_dts_dsi_phy_info {
	uint32_t phy_select;
	uint32_t phy_ppi_width;
	uint32_t phy_lanes_num;
	uint32_t phy_clk_type;
	uint32_t phy_amplitude;
	uint32_t phy_sys_clk;
	uint32_t phy_lp_speed;
	uint32_t phy_hs_speed;
	uint32_t phy_oa_setr;
	uint32_t phy_eqa;
	uint32_t phy_eqb;
	uint32_t phy_type;
};

struct sh_dts_dsi_timing_info {
	uint32_t timing_hsa;
	uint32_t timing_hbp;
	uint32_t timing_hfp;
	uint32_t timing_hact;
	uint32_t timing_vsa;
	uint32_t timing_vbp;
	uint32_t timing_vfp;
	uint32_t timing_vact;
};

struct sh_dts_dsi_panel_info {
	uint32_t brightness_min_level;
	uint32_t brightness_max_level;
	uint16_t dsi_port_mask;
	uint16_t is_cmd_backlight_send_mode;
	uint16_t is_fake_panel;
	uint16_t enable;
};

struct sh_dts_display_info {
	struct sh_dts_dsi_ctrl_info ctrl[SH_DISPLAY_COUNT_MAX];
	struct sh_dts_dsi_phy_info phy[SH_DISPLAY_COUNT_MAX];
	struct sh_dts_dsi_timing_info timing[SH_DISPLAY_COUNT_MAX];
	struct sh_dts_dsi_panel_info panel[SH_DISPLAY_COUNT_MAX];
	uint32_t sh_aod_enable;
	uint32_t reserved;

};

struct ois_ldo_name {
	uint8_t index;
	uint8_t ldo_name[SH_OIS_RGLTR_NAME_LEN];
	uint8_t resv[3];
};

struct ois_rgltr_info {
	uint32_t wldo_i2c_freq;
	uint32_t ldo_regaddrs;
	uint32_t volt;
	uint16_t i2c_mst_port;
	uint16_t rgltr_slave_addr;
	uint8_t shub_power_ctl;
	uint8_t wldo_name[SH_OIS_RGLTR_NAME_LEN];
	uint8_t resv[3];
};

struct ois_gpio_config {
	uint8_t name[SH_OIS_RGLTR_NAME_LEN];
	uint8_t gpio_num;
	uint8_t mode;
	uint8_t resv[2];
};
struct ois_io_info {
	struct ois_gpio_config gpios_config[SH_OIS_GPIO_MAX];
	uint8_t gpio_count;
	uint8_t resv[7];
};

struct ois_config_info {
	uint16_t spi_bus_speed_khz;
	uint16_t ois_slave_addr;
	uint16_t bus_speed_khz;
	uint8_t spi_bus_num;
	uint8_t ois_bus_num;
};

struct ois_dvs_info {
	uint16_t gpio_num;
	uint16_t dvs_bus_speed_khz;
	uint8_t dvs_en;
	uint8_t dvs_slave_addr;
	uint8_t dvs_bus_num;
	uint8_t resv[1];
};

struct ois_info {
	struct ois_rgltr_info ois_rgltr;
	struct ois_io_info ois_io;
	struct ois_config_info ois_config;
	struct ois_dvs_info ois_dvs;
	uint8_t ois_ic_name[SH_OIS_NAME_LEN];
	uint8_t cam_id;
	uint8_t resv[7];
};

struct sh_dts_multi_ois_info {
	struct ois_info ois_info[SH_OIS_CAM_MAX];
	uint8_t ois_cnt;
	uint8_t resv[7];
};

struct sh_dts_platform_info {
	uint8_t sh_device_type;
	uint8_t sh_device_time;
	uint8_t sh_device_series;
	uint8_t reserved[5];
};

struct sh_bsp_dts {
	uint32_t bsp_dts_size;
	uint32_t reserved;
	struct sh_dts_i3c_info i3c_info;
	struct sh_dts_conn_info conn_info;
	struct sh_dts_kernel_time_sync_info time_sync_info;
	struct sh_dts_uart_info uart_info;
	struct sh_dts_spi_info spi_info;
	struct sh_dts_aoc_cam_power_info aoc_power_info;
	struct sh_dts_aitp_cfg_t aitp_cfg;
	struct sh_dts_display_info display_info;
	struct sh_dts_multi_ois_info multi_ois_info;
	struct sh_dts_platform_info plat_info;
	uint8_t wdt_switch;
	uint8_t reserved1[7];
};

struct sh_dts_virtualsensor_info {
	uint32_t excluded_types[SH_EXCLUDED_TYPE_NUM];
};

struct sh_app_dts {
	uint32_t app_dts_start;
	uint32_t app_dts_size;
	struct sh_dts_virtualsensor_info virtualsensor_info;
	uint32_t thp_sub_enabled;

};

struct sh_misc_dts {
	struct sh_misc_info misc_info;
	uint32_t misc_dts_size;
	uint32_t reserved;
};

 #endif
