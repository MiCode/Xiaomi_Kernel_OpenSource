#include <linux/device.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/wait.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/gpio.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/gpio/consumer.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/poll.h>
#include <linux/slab.h>
#include <linux/pm_wakeirq.h>
#include <linux/irq.h>
#include <linux/interrupt.h>
#include <linux/regulator/consumer.h>
#include <linux/cdev.h>
#include <linux/version.h>
#include <linux/delay.h>

#define GPIO_LOW 0
#define GPIO_HIGH 1

#define MINOR_NUMBER_COUNT 1

typedef enum {
    MI_NTN_VENDOR_NTN_JINGSHANG_S701 = (1 << 0), 
    MI_NTN_VENDOR_NTN_54_MSC06A      = (1 << 1), 
    MI_NTN_VENDOR_NTN_JINGSHANG_S702 = (1 << 2), 
    MI_NTN_VENDOR_NTN_XS             = (1 << 3),
    MI_NTN_VENDOR_NTN_NOT_SUPPORT    = (1 << 30)
} MI_NTN_VENDOR_NTN_BITMAP_TYPE;

enum {
    SIM_SUB1 = 1,
    SIM_SUB2,
    SIM_MAX
};

enum {
    BAND_SEL_LOW = 0,
    BAND_SEL_HIGH,
    BAND_SEL_MAX
};

enum {
    SIM_POWER_1P8 = 0,
    SIM_POWER_3P0,
    SIM_POWER_MAX
};

typedef struct power_req {
    int sub;
    int band;
} __attribute__((packed)) power_req;

typedef struct io_gpio_data {
    int gpio_id;
    bool gpio_value;
} __attribute__((packed)) io_gpio_data;

#define TT_IOC_MAGIC 'M'
#define TT_POWER_ON            _IOWR(TT_IOC_MAGIC, 0, power_req)
#define TT_POWER_OFF           _IOWR(TT_IOC_MAGIC, 1, int)
#define TT_POWER_STATUS        _IOWR(TT_IOC_MAGIC, 2, int)
#define TT_POWER_SIM_VOLTAGE   _IOWR(TT_IOC_MAGIC, 3, int)
#define TT_POWER_FLASH         _IOWR(TT_IOC_MAGIC, 4, int)

#define TT_BOOT_MODE           _IOW(TT_IOC_MAGIC, 5, int)
#define TT_REST_N              _IOW(TT_IOC_MAGIC, 6, int)
#define TT_AP2CP_WAKE          _IOW(TT_IOC_MAGIC, 7, int)
#define TT_POWER_32K           _IOW(TT_IOC_MAGIC, 8, int)
#define TT_POWER_19P2M         _IOW(TT_IOC_MAGIC, 9, int)
#define TT_NTN_VENDOR_TYPE     _IOWR(TT_IOC_MAGIC, 10, int)

#define TT_SET_GPIO_VALUE     _IOWR(TT_IOC_MAGIC, 11, io_gpio_data)
#define TT_GET_GPIO_VALUE     _IOWR(TT_IOC_MAGIC, 12, io_gpio_data)

#define TT_POWER_ON_BBIC      _IOWR(TT_IOC_MAGIC, 13, power_req)
#define TT_POWER_ON_SIM_AND_RFFE    _IOWR(TT_IOC_MAGIC, 14, power_req)
#define TT_POWER_OFF_BBIC     _IOWR(TT_IOC_MAGIC, 15, int)
#define TT_POWER_OFF_SIM_AND_RFFE   _IOWR(TT_IOC_MAGIC, 16, int)


#define TIANTONG_DEV_MODE_MSK (S_IRUSR|S_IWUSR|S_IRGRP|S_IWGRP|S_IROTH) /*664*/

//define and register gpio device properties in Linux kernel
#define XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(_name, _gpio_idx) \
 \
static ssize_t gpio_tiantong_get_##_name(struct device *device, \
        struct device_attribute *attr, char *buf) \
{ \
    return gpio_tiantong_get_general(device, _gpio_idx, buf); \
} \
 \
static ssize_t gpio_tiantong_set_##_name(struct device *device, \
                              struct device_attribute *attr, \
                              const char *buf, size_t count) \
{ \
    return gpio_tiantong_set_general(device, _gpio_idx, buf, count); \
} \
 \
static DEVICE_ATTR(_name, TIANTONG_DEV_MODE_MSK, gpio_tiantong_get_##_name, gpio_tiantong_set_##_name);


//define and register regulator device properties in Linux kernel
#define XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(_name, _regulator_idx) \
static ssize_t reg_tiantong_pwr_read_##_name(struct device *device, \
                              struct device_attribute *attr, char *buf) \
{ \
    return reg_tiantong_read_general(device, _regulator_idx, buf); \
} \
 \
static ssize_t reg_tiantong_pwr_ctl_##_name(struct device *device, \
                              struct device_attribute *attr, \
                              const char *buf, size_t count) \
{ \
    return reg_tiantong_set_general(device, _regulator_idx, buf, count); \
} \
 \
static DEVICE_ATTR(_name, TIANTONG_DEV_MODE_MSK, reg_tiantong_pwr_read_##_name, reg_tiantong_pwr_ctl_##_name);

enum {
    TIANTONG_GPIO_AP_SLEEP_BP = 0,
    TIANTONG_GPIO_BP_SLEEP_AP,
    TIANTONG_GPIO_AP_STATUS_BP,
    TIANTONG_GPIO_BP_STATUS_AP,    
    TIANTONG_GPIO_BBIC_RST,
    TIANTONG_GPIO_PMIC_RST,
    TIANTONG_GPIO_PMIC_IRQ,
    TIANTONG_GPIO_TT_SHIFTER_EN, //level shifter between dxs702 and ap
    TIANTONG_GPIO_BOOT_MODE1,
    TIANTONG_GPIO_LS_BOOT_SEL,  //select tt or xw
    TIANTONG_GPIO_SAT_RXFEM_C0,
    TIANTONG_GPIO_XW_SAFEIC_EN,
    TIANTONG_GPIO_TT_VDDIO_1P8_EN, //19.2MHz TCXO - LDO ctrl
    TIANTONG_GPIO_UIM_LS_TT_EN,
    TIANTONG_GPIO_UIM1_LS_EN,
    TIANTONG_GPIO_UIM2_LS_EN,
    TIANTONG_GPIO_VDD_SIM1_QC_EN,
    TIANTONG_GPIO_VDD_SIM1_TT_EN,
    TIANTONG_GPIO_VDD_SIM2_QC_EN,
    TIANTONG_GPIO_VDD_SIM2_TT_EN,
    TIANTONG_GPIO_SIM_SWITCH1_EN,
    TIANTONG_GPIO_SIM_SWITCH2_EN,
    TIANTONG_GPIO_TT_BD_SEL,
    TIANTONG_GPIO_TTPRX_LNA_LDO_EN,
    TIANTONG_GPIO_MAX,
};

static const char * const tiantong_gpio_names[] = {
    "gpio-ap-sleep-bp",
    "gpio-bp-sleep-ap",
    "gpio-ap-status-bp",
    "gpio-bp-status-ap",
    "gpio-bbic-rst",
    "gpio-pmic-rst",
    "gpio-pmic-irq",
    "gpio-tt-shifter-en", //level shifter between dxs702 and ap
    "gpio-boot-mode1",
    "gpio-ls-boot-sel", //select tt or xw
    "gpio-sat-rxfem-c0",
    "gpio-xw-safeic-en",
    "gpio-tt-vddio-1p8-en", //19.2MHz TCXO - LDO ctrl
    "gpio-uim-ls-tt-en",
    "gpio-uim1-ls-en",
    "gpio-uim2-ls-en",
    "gpio-vdd-sim1-qc-en",
    "gpio-vdd-sim1-tt-en",
    "gpio-vdd-sim2-qc-en",
    "gpio-vdd-sim2-tt-en",
    "gpio-sim-switch1-en",
    "gpio-sim-switch2-en",
    "gpio-tt-bd-sel",
    "gpio-ttprx-lna-ldo-en",
};

enum {
    TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8 = 0,
    TIANTONG_REG_PWR_CTL_TT_RF_AVDD_1P3,
    TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8,
    TIANTONG_REG_PWR_CTL_TT_LNA_2P8,
    TIANTONG_REG_PWR_CTL_TT_VDD_IO_1P8, //32.768KHz TCXO - LDO
    TIANTONG_REG_PWR_CTL_TT_VCC_FLASH_1P8,
    TIANTONG_REG_PWR_CTL_TT_RF_1P8,
    TIANTONG_REG_PWR_CTL_TT_DCDC_PAVCC_4P6,
    TIANTONG_REG_PWR_CTL_TT_VDD_SIM_3P0,
    TIANTONG_REG_PWR_MAX,
};

static const char * const tiantong_regulator_name_array[] = {
    "ttvddcore0p8",
    "ttrfavdd1p3",
    "ttvddsim1p8",
    "ttlna2p8",
    "ttvddio1p8", //32.768KHz TCXO - LDO
    "ttvccflash1p8",
    "ttrf1p8",
    "ttdcdcpavcc4p6",
    "ttvddsim3p0",
};

struct regulator_data {
    int   enable_uv;
    int   disable_uv;
};

static struct regulator_data reg_voltage[] = {
    {800000, 700000},
    {1300000, 800000},
    {1800000, 1500000},
    {2800000, 1500000},
    {1800000, 1500000},
    {1800000, 1500000},
    {1800000, 1500000},
    {4600000, 4600000},
    {3000000, 1500000},
};

struct gpio_data {
    int irq;
    int gpio_num;
    int gpio_status;
};

enum {
    TT_POWER_STATUS_OFF = 0, 
    TT_POWER_STATUS_NORMAL_ON = 1, 
    TT_POWER_STATUS_FLASH_ON =2,
};

struct tiantong_gpio_data {
    struct device *dev;
    int debounce_time;
    int current_irq;

    struct mutex lock;  /* To set/get exported values in sysfs */

    struct delayed_work debounce_work;
    struct gpio_data *data;

    struct regulator *tt_regulator_array[TIANTONG_REG_PWR_MAX];

    /* char dev related data */
    char *driver_name;
    dev_t tiantong_major;
    struct class *tiantong_class;
    struct device *chardev;
    struct cdev cdev;
    struct fasync_struct *async;
    struct mutex ioctl_lock;  /* ioctl function lock */
    int is_power_on;
    int ntn_type;
};

static ssize_t gpio_tiantong_set_general(struct device *device, int gpio_type, const char *buf, size_t count)
{
    int rc = -1;
    int gpio = -1;
    int gpio_value = -1;
    struct tiantong_gpio_data *tiantong_data;

    tiantong_data = dev_get_drvdata(device);
    gpio = tiantong_data->data[gpio_type].gpio_num;

    if (!strncmp(buf, "1", strlen("1"))) {
        gpio_value = GPIO_HIGH;
    } else if (!strncmp(buf, "0", strlen("0"))) {
        gpio_value = GPIO_LOW;
    } else {
        rc = -EINVAL;
        dev_err(device, "tiantong %s: invalid input %s.\n", __func__, buf);
        return count;
    }

    mutex_lock(&tiantong_data->lock);
    do {
        if (gpio_is_valid(gpio)) {
            rc = gpio_request(gpio, tiantong_gpio_names[gpio_type]);
            if (rc) {
                dev_err(device, "tiantong %s: fail request %s\n", __func__, tiantong_gpio_names[gpio_type]);
                rc = -EBUSY;
                break;
            }

            rc = gpio_direction_output(gpio, gpio_value);
            if (rc) {
                dev_err(device, "tiantong %s: fail output %s %d\n", __func__, tiantong_gpio_names[gpio_type], gpio_value);
            }

            dev_dbg(device, "tiantong %s: free %s\n", __func__, tiantong_gpio_names[gpio_type]);
            gpio_free(gpio);
        }
    } while (0);

    mutex_unlock(&tiantong_data->lock);

    dev_info(device, "%s, gpio_type [%d] set, rc [%d], buf = %s\n", __func__, gpio_type, rc, buf);
    return count;
}

static ssize_t gpio_tiantong_get_general(struct device *device, int gpio_type, char *buf)
{
    int rc = -1;
    int value = -1;
    int gpio = -1;
    struct tiantong_gpio_data *tiantong_data;
    tiantong_data = dev_get_drvdata(device);
    gpio = tiantong_data->data[gpio_type].gpio_num;

    mutex_lock(&tiantong_data->lock);
    do {
        if (gpio_is_valid(gpio)) {

            if(gpio_type != TIANTONG_GPIO_BP_SLEEP_AP && gpio_type != TIANTONG_GPIO_PMIC_IRQ) {
                rc = gpio_request(gpio, tiantong_gpio_names[gpio_type]);
                if (rc) {
                    dev_err(device, "tiantong %s: fail request %s\n", __func__, tiantong_gpio_names[gpio_type]);
                    break;
                }
            }

            value = gpio_get_value(gpio);
            dev_dbg(device, "tiantong %s: free %s\n", __func__, tiantong_gpio_names[gpio_type]);

            if(gpio_type != TIANTONG_GPIO_BP_SLEEP_AP && gpio_type != TIANTONG_GPIO_PMIC_IRQ) {
                gpio_free(gpio);
            }
        }
    } while (0);

    mutex_unlock(&tiantong_data->lock);

    dev_info(device, "%s, gpio_type [%d] get, value [%d]\n", __func__, gpio_type, value);
    return sysfs_emit(buf, "%d\n", value);
}

//set gpio to specific value
static int tiantong_gpio_set(struct tiantong_gpio_data *tiantong_data, int gpio_type, bool gpio_value)
{
    int rc = -1;
    struct device *dev = tiantong_data->dev;
    int gpio = tiantong_data->data[gpio_type].gpio_num;

    mutex_lock(&tiantong_data->lock);
    do {
        if (gpio_is_valid(gpio)) {
            rc = gpio_request(gpio, tiantong_gpio_names[gpio_type]);
            if (rc) {
                dev_err(dev, "tiantong %s: fail request %s\n", __func__, tiantong_gpio_names[gpio_type]);
                rc = -EBUSY;
                break;
            }

            rc = gpio_direction_output(gpio, gpio_value);
            if (rc) {
                dev_err(dev, "tiantong %s: fail output %s %d\n", __func__, tiantong_gpio_names[gpio_type], gpio_value);
            }

            dev_dbg(dev, "tiantong %s: free %s\n", __func__, tiantong_gpio_names[gpio_type]);
            gpio_free(gpio);
        }
    } while (0);

    mutex_unlock(&tiantong_data->lock);

    dev_info(dev, "%s, gpio_type [%d] set %d, rc [%d]\n", __func__, gpio_type, gpio_value, rc);
    return rc;

}

//get gpio value
static int tiantong_gpio_get(struct tiantong_gpio_data *tiantong_data, int gpio_type, bool *gpio_value)
{
    int rc = 0;
    struct device *dev = tiantong_data->dev;
    int gpio = tiantong_data->data[gpio_type].gpio_num;

    mutex_lock(&tiantong_data->lock);
    do {
        if (gpio_is_valid(gpio)) {
            if(gpio_type != TIANTONG_GPIO_BP_SLEEP_AP && gpio_type != TIANTONG_GPIO_PMIC_IRQ) {
                rc = gpio_request(gpio, tiantong_gpio_names[gpio_type]);
                if (rc) {
                    dev_err(dev, "tiantong %s: fail request %s\n", __func__, tiantong_gpio_names[gpio_type]);
                    rc = -EBUSY;
                    break;
                }
            }

            *gpio_value = gpio_get_value(gpio);
            dev_dbg(dev, "tiantong %s: free %s\n", __func__, tiantong_gpio_names[gpio_type]);
            if (gpio_type != TIANTONG_GPIO_BP_SLEEP_AP && gpio_type != TIANTONG_GPIO_PMIC_IRQ) {
                gpio_free(gpio);
            }
        }
    } while (0);

    mutex_unlock(&tiantong_data->lock);
    dev_info(dev, "%s, gpio_type [%d] get %d, rc [%d]\n", __func__, gpio_type, *gpio_value, rc);
    return rc;
}

static int tiantong_gpio_set_value(struct tiantong_gpio_data *tiantong_data, io_gpio_data *io_gpio_data)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "%s gpio_data %d %d\n", __func__, io_gpio_data->gpio_id, io_gpio_data->gpio_value);
    if( !(io_gpio_data->gpio_id >= 0 && io_gpio_data->gpio_id < TIANTONG_GPIO_MAX) || io_gpio_data->gpio_id== TIANTONG_GPIO_PMIC_IRQ ||io_gpio_data->gpio_id== TIANTONG_GPIO_BP_SLEEP_AP || io_gpio_data->gpio_id== TIANTONG_GPIO_BP_STATUS_AP) {
        dev_err(dev, "%s gpio_data %d %d is invalid\n", __func__, io_gpio_data->gpio_id, io_gpio_data->gpio_value);
        return -EINVAL;
    }

    if( io_gpio_data->gpio_value != GPIO_LOW && io_gpio_data->gpio_value != GPIO_HIGH ) {
        dev_err(dev, "%s gpio_data %d %d is invalid\n", __func__, io_gpio_data->gpio_id, io_gpio_data->gpio_value);
        return -EINVAL;
    }
    return tiantong_gpio_set(tiantong_data, io_gpio_data->gpio_id, io_gpio_data->gpio_value);
}
    
static int tiantong_gpio_get_value(struct tiantong_gpio_data *tiantong_data, io_gpio_data *io_gpio_data)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "%s gpio_data %d\n", __func__, io_gpio_data->gpio_id);

    if( !(io_gpio_data->gpio_id >= 0 && io_gpio_data->gpio_id < TIANTONG_GPIO_MAX)) {
        dev_err(dev, "%s gpio_data %d is invalid\n", __func__, io_gpio_data->gpio_id);
        return -EINVAL;
    }
    
    return tiantong_gpio_get(tiantong_data, io_gpio_data->gpio_id, &io_gpio_data->gpio_value);
}

XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(ap_sleep_bp, TIANTONG_GPIO_AP_SLEEP_BP)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(bp_sleep_ap, TIANTONG_GPIO_BP_SLEEP_AP)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(ap_status_bp, TIANTONG_GPIO_AP_STATUS_BP)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(bp_status_ap, TIANTONG_GPIO_BP_STATUS_AP)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(bbic_rst, TIANTONG_GPIO_BBIC_RST)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(pmic_rst, TIANTONG_GPIO_PMIC_RST)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(pmic_irq, TIANTONG_GPIO_PMIC_IRQ)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(tt_shifter_en, TIANTONG_GPIO_TT_SHIFTER_EN) //level shifter between dxs702 and ap
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(boot_mode1, TIANTONG_GPIO_BOOT_MODE1)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(ls_boot_sel, TIANTONG_GPIO_LS_BOOT_SEL)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(sat_rxfem_c0, TIANTONG_GPIO_SAT_RXFEM_C0)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(xw_safeic_en, TIANTONG_GPIO_XW_SAFEIC_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(tt_vddio_1p8_en, TIANTONG_GPIO_TT_VDDIO_1P8_EN) //19.2MHz TCXO - LDO ctrl
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(uim_ls_tt_en, TIANTONG_GPIO_UIM_LS_TT_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(uim1_ls_en, TIANTONG_GPIO_UIM1_LS_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(uim2_ls_en, TIANTONG_GPIO_UIM2_LS_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(sim_switch1_en, TIANTONG_GPIO_SIM_SWITCH1_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(sim_switch2_en, TIANTONG_GPIO_SIM_SWITCH2_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(vdd_sim1_qc_en, TIANTONG_GPIO_VDD_SIM1_QC_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(vdd_sim1_tt_en, TIANTONG_GPIO_VDD_SIM1_TT_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(vdd_sim2_qc_en, TIANTONG_GPIO_VDD_SIM2_QC_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(vdd_sim2_tt_en, TIANTONG_GPIO_VDD_SIM2_TT_EN)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(tt_bd_sel, TIANTONG_GPIO_TT_BD_SEL)
XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(ttprx_lna_ldo_en, TIANTONG_GPIO_TTPRX_LNA_LDO_EN)
//XIAOMI_GPIO_TIANTONG_DEVICE_ATTR(tt_gps_en, TIANTONG_GPIO_GPS_EN)

static ssize_t reg_tiantong_set_general(struct device *device,
            int pwr_ctl_type,
            const char *buf, size_t count)
{
    bool enable = false;
    int ret_val = -1;
    struct regulator * reg = NULL;

    struct tiantong_gpio_data *tiantong_data;
    tiantong_data = dev_get_drvdata(device);

    pr_info("%s enter, pwr_ctl_type %d\n", __func__, pwr_ctl_type);

    if (!strncmp(buf, "1", strlen("1"))) {
        enable = true;
    } else {
        enable = false;
    }

    mutex_lock(&tiantong_data->lock);

    if(pwr_ctl_type >= TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8 && pwr_ctl_type < TIANTONG_REG_PWR_MAX) {
        reg = tiantong_data->tt_regulator_array[pwr_ctl_type];
    } else {
        dev_info(device, "%s: no valid regulator %d\n", __func__, pwr_ctl_type);
    }

    if(reg) {
        if(enable) {
            if(!regulator_is_enabled(reg)) {
                dev_info(device, "%s: regulator_set_voltage %d\n", __func__, reg_voltage[pwr_ctl_type].enable_uv);
                regulator_set_voltage(reg, reg_voltage[pwr_ctl_type].enable_uv, reg_voltage[pwr_ctl_type].enable_uv);
                ret_val = regulator_enable(reg);
                if (ret_val < 0) {
                    dev_info(device, "%s: Failed to enable power regulator %d\n", __func__, pwr_ctl_type);
                }
            } else {
                dev_info(device, "tiantong %s already enabled\n", tiantong_regulator_name_array[pwr_ctl_type]);
            }
        } else {
            if(regulator_is_enabled(reg)) {
                ret_val = regulator_disable(reg);
                regulator_set_voltage(reg, 0, reg_voltage[pwr_ctl_type].disable_uv);
                dev_info(device, "tiantong disable %s ret %d.\n", tiantong_regulator_name_array[pwr_ctl_type], ret_val);
            } else {
                dev_info(device, "tiantong %s already disabled\n", tiantong_regulator_name_array[pwr_ctl_type]);
            }
        }
    } else {
        dev_info(device, "%s, type: %d, enable: %d, reg is NULL\n", __func__, pwr_ctl_type, enable);
    }
    mutex_unlock(&tiantong_data->lock);
    dev_info(device, "%s, type: %d, enable: %d, result: %d\n", __func__, pwr_ctl_type, enable, ret_val);
    return count;
}


static ssize_t reg_tiantong_read_general(struct device *device, int pwr_ctl_type, char *buf)
{
    int value = -1;
    struct regulator * reg = NULL;
    struct tiantong_gpio_data *tiantong_data;
    tiantong_data = dev_get_drvdata(device);

    pr_info("%s enter\n", __func__);

    mutex_lock(&tiantong_data->lock);

    if(pwr_ctl_type >= TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8 && pwr_ctl_type < TIANTONG_REG_PWR_MAX) {
        reg = tiantong_data->tt_regulator_array[pwr_ctl_type];
    } else {
        dev_info(device, "%s: no valid regulator %d\n", __func__, pwr_ctl_type);
    }

    if (reg) {
        value = regulator_get_voltage(reg);
        if (value < 0) {
            dev_info(device, "%s: Failed to get  valtage for regulator %d, vol = %d\n", __func__, pwr_ctl_type, value);
        }
    }
    scnprintf(buf, PAGE_SIZE, "%d\n", value);

    mutex_unlock(&tiantong_data->lock);
    dev_info(device, "%s, reg_type [%d] get, value [%d], buf = %s\n", __func__, pwr_ctl_type, value, buf);
    return sysfs_emit(buf, "%d\n", value);
}

//enable or disable LDO power supply
static int tiantong_pwr_ctl(struct tiantong_gpio_data *tiantong_data, int pwr_ctl_type, bool pwr_enable)
{
    bool enable = pwr_enable;
    int ret_val = -1;
    struct regulator * reg = NULL;
    struct device *dev = tiantong_data->dev;

    dev_info(dev, "%s enter, pwr_ctl_type %d enable %d\n", __func__, pwr_ctl_type, enable);

    mutex_lock(&tiantong_data->lock);

    if(pwr_ctl_type >= TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8 && pwr_ctl_type < TIANTONG_REG_PWR_MAX) {
        reg = tiantong_data->tt_regulator_array[pwr_ctl_type];
    } else {
        dev_info(dev, "%s: no valid regulator %d\n", __func__, pwr_ctl_type);
    }

    if(reg) {
        if(enable) {
            if(!regulator_is_enabled(reg)) {
                dev_info(dev, "%s: regulator_set_voltage %d\n", __func__, reg_voltage[pwr_ctl_type].enable_uv);
                regulator_set_voltage(reg, reg_voltage[pwr_ctl_type].enable_uv, reg_voltage[pwr_ctl_type].enable_uv);
                ret_val = regulator_enable(reg);
                if (ret_val < 0) {
                    dev_info(dev, "%s: Failed to enable power regulator %d\n", __func__, pwr_ctl_type);
                }
            } else {
                dev_info(dev, "tiantong %s already enabled\n", tiantong_regulator_name_array[pwr_ctl_type]);
            }
        } else {
            if(regulator_is_enabled(reg)) {
                ret_val = regulator_disable(reg);
                regulator_set_voltage(reg, 0, reg_voltage[pwr_ctl_type].disable_uv);
                dev_info(dev, "tiantong disable %s ret %d.\n", tiantong_regulator_name_array[pwr_ctl_type], ret_val);
            } else {
                dev_info(dev, "tiantong %s already disabled\n", tiantong_regulator_name_array[pwr_ctl_type]);
            }
        }
    } else {
        dev_info(dev, "%s, type: %d, enable: %d, reg is NULL\n", __func__, pwr_ctl_type, enable);
    }
    mutex_unlock(&tiantong_data->lock);
    dev_info(dev, "%s, type: %d, enable: %d, result: %d\n", __func__, pwr_ctl_type, enable, ret_val);
    return ret_val;
}

XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(ldo1_vdd_core_0p8, TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8)
XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(ldo2_rf_avdd_1p3, TIANTONG_REG_PWR_CTL_TT_RF_AVDD_1P3)
XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(ldo3_vdd_sim_1p8, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8)
XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(ldo4_lna_2P8, TIANTONG_REG_PWR_CTL_TT_LNA_2P8)
XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(ldo5_vdd_io_1p8, TIANTONG_REG_PWR_CTL_TT_VDD_IO_1P8)
XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(ldo6_vcc_flash_1p8, TIANTONG_REG_PWR_CTL_TT_VCC_FLASH_1P8)
XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(ldo7_rf_1p8, TIANTONG_REG_PWR_CTL_TT_RF_1P8)
XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(dcdc_pavcc_4p6, TIANTONG_REG_PWR_CTL_TT_DCDC_PAVCC_4P6)
XIAOMI_TIANTONG_REGULATOR_PWR_DEVICE_ATTR(ldo3_vdd_sim_3p0, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_3P0)


static struct attribute *attributes[] = {
    &dev_attr_ap_sleep_bp.attr,
    &dev_attr_bp_sleep_ap.attr,
    &dev_attr_ap_status_bp.attr,
    &dev_attr_bp_status_ap.attr,
    &dev_attr_bbic_rst.attr,
    &dev_attr_pmic_rst.attr,
    &dev_attr_pmic_irq.attr,
    &dev_attr_tt_shifter_en.attr,
    &dev_attr_boot_mode1.attr,
    &dev_attr_ls_boot_sel.attr,
    &dev_attr_sat_rxfem_c0.attr,
    &dev_attr_xw_safeic_en.attr,
    &dev_attr_tt_vddio_1p8_en.attr,
    &dev_attr_uim_ls_tt_en.attr,
    &dev_attr_uim1_ls_en.attr,
    &dev_attr_uim2_ls_en.attr, 
    &dev_attr_vdd_sim1_qc_en.attr,
    &dev_attr_vdd_sim1_tt_en.attr,
    &dev_attr_vdd_sim2_qc_en.attr,
    &dev_attr_vdd_sim2_tt_en.attr,
    &dev_attr_sim_switch1_en.attr,
    &dev_attr_sim_switch2_en.attr,
    &dev_attr_tt_bd_sel.attr,
    &dev_attr_ttprx_lna_ldo_en.attr,

    &dev_attr_ldo1_vdd_core_0p8.attr,
    &dev_attr_ldo2_rf_avdd_1p3.attr,
    &dev_attr_ldo3_vdd_sim_1p8.attr,    
    &dev_attr_ldo4_lna_2P8.attr,
    &dev_attr_ldo5_vdd_io_1p8.attr,
    &dev_attr_ldo6_vcc_flash_1p8.attr,
    &dev_attr_ldo7_rf_1p8.attr,
    &dev_attr_dcdc_pavcc_4p6.attr,
    &dev_attr_ldo3_vdd_sim_3p0.attr,
    NULL
};

static const struct attribute_group attribute_group = {
    .attrs = attributes,
};


#define MAX_MSG_LENGTH 20
static void gpio_debounce_work(struct work_struct *work)
{
    struct tiantong_gpio_data *tiantong_data =
            container_of(work, struct tiantong_gpio_data, debounce_work.work);
    struct device *dev = tiantong_data->dev;
    char status_env[MAX_MSG_LENGTH];
    char *envp[] = { status_env, NULL };

    pr_info("%s enter", __func__);

    //only update changed gpio.
    if ( tiantong_data->data[TIANTONG_GPIO_BP_SLEEP_AP].irq == tiantong_data->current_irq ) {
        pr_debug("%s bp_sleep_ap irq", __func__);
        int gpio_status = gpio_get_value(tiantong_data->data[TIANTONG_GPIO_BP_SLEEP_AP].gpio_num);
        if (gpio_status == tiantong_data->data[TIANTONG_GPIO_BP_SLEEP_AP].gpio_status) {
            snprintf(status_env, MAX_MSG_LENGTH, "STATUS=%d", gpio_status);
            dev_info(dev, "Update BP_SLEEP_AP status: %d\n", gpio_status);
            kobject_uevent_env(&dev->kobj, KOBJ_CHANGE, envp);
        }
    } else if(tiantong_data->data[TIANTONG_GPIO_PMIC_IRQ].irq == tiantong_data->current_irq) {
        pr_err("%s PMIC IRQ", __func__);
        int gpio_status = gpio_get_value(tiantong_data->data[TIANTONG_GPIO_PMIC_IRQ].gpio_num);
        if (gpio_status == tiantong_data->data[TIANTONG_GPIO_PMIC_IRQ].gpio_status) {
            snprintf(status_env, MAX_MSG_LENGTH, "PMIC_STATUS=%d", gpio_status);
            dev_info(dev, "Update PMIC_STATUS status: %d\n", gpio_status);
            kobject_uevent_env(&dev->kobj, KOBJ_CHANGE, envp);
        }
    } else {
        dev_err(dev, "unknow irq %d\n", tiantong_data->current_irq);
    }

    // send signal to userspace
    if (tiantong_data->async) {
        pr_info("%s tiantong irq wake\n", __func__);
        kill_fasync(&tiantong_data->async, SIGUSR2, POLL_IN);
    } else {
        pr_info("%s tiantong irq wake, but no async\n", __func__);
    }

    pr_info("%s exit", __func__);
}

static irqreturn_t gpio_tiantong_threaded_irq_handler(int irq, void *irq_data)
{
    struct tiantong_gpio_data *tiantong_data = irq_data;
    struct device *dev = tiantong_data->dev;

    dev_info(dev, "irq [%d] triggered\n", irq);
    if ( irq == tiantong_data->data[TIANTONG_GPIO_BP_SLEEP_AP].irq ) {
        tiantong_data->data[TIANTONG_GPIO_BP_SLEEP_AP].gpio_status =
            gpio_get_value(tiantong_data->data[TIANTONG_GPIO_BP_SLEEP_AP].gpio_num);
    } else if ( irq == tiantong_data->data[TIANTONG_GPIO_PMIC_IRQ].irq ) {
        tiantong_data->data[TIANTONG_GPIO_PMIC_IRQ].gpio_status =
            gpio_get_value(tiantong_data->data[TIANTONG_GPIO_PMIC_IRQ].gpio_num);
    } else {
        dev_err(dev, "unknow irq [%d]\n", irq);
    }

    tiantong_data->current_irq = irq;

    mod_delayed_work(system_wq, &tiantong_data->debounce_work, msecs_to_jiffies(tiantong_data->debounce_time));

    return IRQ_HANDLED;
}

static int gpio_tiantong_reuqest_gpio(struct platform_device *pdev,
    struct tiantong_gpio_data * tiantong_data,
    const char* gpio_name)
{
    int i;
    int idx = -1;
    int ret = 0;
    int gpio_num = -1;
    struct device *dev = &pdev->dev;
    struct device_node *np = dev->of_node;

    for(i = 0; i < TIANTONG_GPIO_MAX; i++) {
        if(!strcmp(gpio_name, tiantong_gpio_names[i])) {
            idx = i;
            break;
        }
    }

    if(idx == -1) {
        dev_err(dev, "Invalid gpio config name: %s", gpio_name);
        return -1;
    }

    gpio_num = of_get_named_gpio(np, gpio_name, 0);
    if (gpio_num < 0) {
        dev_err(dev, "Failed to get gpio %s, error: %d.\n", gpio_name, gpio_num);
        return -EINVAL;
    }
    ret = gpio_request(gpio_num, gpio_name);
    if (ret) {
        dev_err(dev, "Request gpio failed %s, error: %d.\n",  gpio_name, gpio_num);
        return ret;
    }
    dev_dbg(dev, "tiantong_gpio %s, #%u.\n", gpio_name, gpio_num);
    tiantong_data->data[idx].gpio_num = gpio_num;

    if(!strcmp(gpio_name, tiantong_gpio_names[TIANTONG_GPIO_BP_SLEEP_AP])) {
        gpio_direction_input(gpio_num);
        tiantong_data->data[idx].irq = gpio_to_irq(gpio_num);
        tiantong_data->data[idx].gpio_status = gpio_get_value(tiantong_data->data[idx].gpio_num);
        ret = devm_request_threaded_irq(dev, tiantong_data->data[idx].irq, NULL, gpio_tiantong_threaded_irq_handler,
            IRQF_ONESHOT|IRQF_TRIGGER_FALLING|IRQF_TRIGGER_RISING, "gpio_tiantong", tiantong_data);
        if (ret < 0) {
            dev_err(dev, "Failed to request irq.\n");
            return -EINVAL;
        }
        dev_pm_set_wake_irq(dev, tiantong_data->data[idx].irq);
    } else if(!strcmp(gpio_name, tiantong_gpio_names[TIANTONG_GPIO_PMIC_IRQ])) {
        gpio_direction_input(gpio_num);
        tiantong_data->data[idx].irq = gpio_to_irq(gpio_num);
        tiantong_data->data[idx].gpio_status = gpio_get_value(tiantong_data->data[idx].gpio_num);
        ret = devm_request_threaded_irq(dev, tiantong_data->data[idx].irq, NULL, gpio_tiantong_threaded_irq_handler,
            IRQF_ONESHOT|IRQF_TRIGGER_FALLING|IRQF_TRIGGER_RISING, "gpio_tiantong_pmic", tiantong_data);
        if (ret < 0) {
            dev_err(dev, "Failed to request irq.\n");
            return -EINVAL;
        }
    } else {
        dev_dbg(dev, "tiantong %s: free %s\n", __func__, gpio_name);
        gpio_free(gpio_num);
    }

    return ret;
}


static int gpio_tiantong_reuqest_regulator(struct platform_device *pdev,
    struct tiantong_gpio_data * tiantong_data)
{
    int ret_val = 0;
    struct device *dev = &pdev->dev;

    int index = 0;
    for(index = 0; index < TIANTONG_REG_PWR_MAX; index++) {       

        if(index == TIANTONG_REG_PWR_CTL_TT_VDD_SIM_3P0) {
            dev_info(dev, "sim 3.0 and 1.8 same ldo");
            tiantong_data->tt_regulator_array[index] = tiantong_data->tt_regulator_array[TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8];
            continue;
        }

        tiantong_data->tt_regulator_array[index] = regulator_get(dev, tiantong_regulator_name_array[index]);
        dev_info(dev, "%s: regulator_get index:%d regulator %p\n", __func__, index, tiantong_data->tt_regulator_array[index]);
        if (IS_ERR(tiantong_data->tt_regulator_array[index])) {
            dev_info(dev, "%s: Failed to get power regulator %s\n", __func__, tiantong_regulator_name_array[index]);
            ret_val = PTR_ERR(tiantong_data->tt_regulator_array[index]);
            break;
        }
    }

    dev_info(dev, "%s: index %d\n", __func__, index);
    if(index != TIANTONG_REG_PWR_MAX) {
        for(int idx = 0; idx < index; idx++) {  

            if(idx == TIANTONG_REG_PWR_CTL_TT_VDD_SIM_3P0) {
                dev_info(dev, "sim 3.0 and 1.8 same ldo");
                tiantong_data->tt_regulator_array[idx] = tiantong_data->tt_regulator_array[TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8];
                continue;
            }

            if (tiantong_data->tt_regulator_array[idx]) {
                regulator_put(tiantong_data->tt_regulator_array[idx]);
                tiantong_data->tt_regulator_array[idx] = NULL;
                dev_info(dev, "%s: free regulator %s\n", __func__, tiantong_regulator_name_array[idx]);
            }
        }
    }else{
        // disable all regulator in case the regulator enabled before device reboot.
        for(index = 0; index < TIANTONG_REG_PWR_MAX; index++) {
            if(index == TIANTONG_REG_PWR_CTL_TT_VDD_SIM_3P0) {
                dev_info(dev, "init sim 3.0 and 1.8 same ldo skip");
                continue;
            }
            if(regulator_is_enabled(tiantong_data->tt_regulator_array[index])) {
                ret_val = regulator_disable(tiantong_data->tt_regulator_array[index]);
                dev_info(dev, "init tiantong disable %s ret %d.\n", tiantong_regulator_name_array[index], ret_val);
            } else {
                dev_info(dev, "init tiantong %s already disabled\n", tiantong_regulator_name_array[index]);
            }
        }
    }

    return ret_val;
}


static int tiantong_dxs702_gpio_fops_open(struct inode *inode, struct file *file)
{
    int ret = 0;
    struct tiantong_gpio_data *tiantong_data = container_of(inode->i_cdev,
                        struct tiantong_gpio_data,
                        cdev);
    struct device *dev = tiantong_data->chardev;
    pr_info("Inside %s\n", __func__);
    get_device(dev);
    return ret;
}

static int tiantong_dxs702_gpio_fops_release(struct inode *inode, struct file *file)
{
    struct tiantong_gpio_data *tiantong_data = container_of(inode->i_cdev,
                        struct tiantong_gpio_data,
                        cdev);
    struct device *dev = tiantong_data->chardev;
    pr_info("Inside %s\n", __func__);
    put_device(dev);
    return 0;
}

static int tiantong_fasync(int fd, struct file *filp, int mode)
{
    struct tiantong_gpio_data *tiantong_data = container_of(filp->f_inode->i_cdev, struct tiantong_gpio_data, cdev);
    pr_info("%s fd=%d, mode=%d\n", __func__, fd, mode);
    int ret;
    ret = fasync_helper(fd, filp, mode, &tiantong_data->async);
    pr_info("%s ret %d\n", __func__, ret);
    return ret;
}

static int tiantong_power_on(struct tiantong_gpio_data *tiantong_data, power_req *power_data)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "%s power_data %d %d\n", __func__, power_data->sub, power_data->band);

    if(!(power_data->sub >= SIM_SUB1 && power_data->sub < SIM_MAX) ||
        !(power_data->band >= BAND_SEL_LOW && power_data->band < BAND_SEL_MAX)) {
        return -EINVAL;
    }

    // disable QC SIM level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM1_LS_EN, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM2_LS_EN, GPIO_LOW);
    // disable QC SIM power
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_QC_EN, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_QC_EN, GPIO_LOW);
    mdelay(1);

    // enable TT SIM1 or SIM2
    if(power_data->sub == 1) {
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_TT_EN, GPIO_HIGH);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_TT_EN, GPIO_LOW);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH1_EN, GPIO_HIGH);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH2_EN, GPIO_LOW);
    } else {
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_TT_EN, GPIO_LOW);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_TT_EN, GPIO_HIGH);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH1_EN, GPIO_LOW);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH2_EN, GPIO_HIGH);
    }

    // enable sim level shift
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM_LS_TT_EN, GPIO_HIGH);

    // set BBIC boot mode
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BOOT_MODE1, GPIO_HIGH);

    // power supply 19.2MHz TCXO
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_VDDIO_1P8_EN, GPIO_HIGH);
    mdelay(5);

    if(power_data->band == BAND_SEL_LOW){
    // select TT firmware - S band
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_LS_BOOT_SEL, GPIO_LOW);
    }else{
    // select XW firmware - L band
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_LS_BOOT_SEL, GPIO_HIGH);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_XW_SAFEIC_EN, GPIO_HIGH);
    }

    // powerup all voltage
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_PMIC_RST, GPIO_HIGH);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_IO_1P8, GPIO_HIGH); //LDO5
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VCC_FLASH_1P8, GPIO_HIGH);  //LDO6
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_1P8, GPIO_HIGH);  //LDO7
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8, GPIO_HIGH); //LDO3
    mdelay(3);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8, GPIO_HIGH); //LDO1
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_AVDD_1P3, GPIO_HIGH); //LDO2
    mdelay(1);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_LNA_2P8, GPIO_HIGH);  //LDO4
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_DCDC_PAVCC_4P6, GPIO_HIGH); //dcdc

    //rffe switch ctl
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_BD_SEL, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SAT_RXFEM_C0, GPIO_HIGH);

    // enable tt level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_SHIFTER_EN, GPIO_HIGH);

    //BBIC reset - low and delay 5ms
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BBIC_RST, GPIO_LOW);
    mdelay(2);
    //BBIC reset - high
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BBIC_RST, GPIO_HIGH);
    mdelay(2);

    //ap wakeup cp
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_AP_SLEEP_BP, GPIO_HIGH);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_AP_STATUS_BP, GPIO_HIGH);

    dev_info(dev, "%s exit\n", __func__);
    return 0;
}

static int tiantong_power_on_bbic(struct tiantong_gpio_data *tiantong_data, power_req *power_data)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "enter func:%s, power_data: band %d\n", __func__, power_data->band);

    if(!(power_data->band >= BAND_SEL_LOW && power_data->band < BAND_SEL_MAX)) {
        return -EINVAL;
    }

    // set BBIC boot mode
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BOOT_MODE1, GPIO_HIGH);

    // power supply 19.2MHz TCXO
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_VDDIO_1P8_EN, GPIO_HIGH);
    mdelay(5);

    if(power_data->band == BAND_SEL_LOW){
    // select TT firmware - S band
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_LS_BOOT_SEL, GPIO_LOW);
    }else{
    // select XW firmware - L band
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_LS_BOOT_SEL, GPIO_HIGH);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_XW_SAFEIC_EN, GPIO_HIGH);
    }

    // powerup bbic
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_PMIC_RST, GPIO_HIGH);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_IO_1P8, GPIO_HIGH); //LDO5
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VCC_FLASH_1P8, GPIO_HIGH);  //LDO6
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_1P8, GPIO_HIGH);  //LDO7
    mdelay(3);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8, GPIO_HIGH); //LDO1
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_AVDD_1P3, GPIO_HIGH); //LDO2
    mdelay(1);

    // enable tt level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_SHIFTER_EN, GPIO_HIGH);

    //BBIC reset - low and delay 5ms
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BBIC_RST, GPIO_LOW);
    mdelay(2);
    //BBIC reset - high
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BBIC_RST, GPIO_HIGH);
    mdelay(2);

    //ap wakeup cp
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_AP_SLEEP_BP, GPIO_HIGH);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_AP_STATUS_BP, GPIO_HIGH);

    dev_info(dev, "exit func: %s\n", __func__);
    return 0;
}

static int tiantong_power_on_sim_and_rffe(struct tiantong_gpio_data *tiantong_data, power_req *power_data)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "enter func:%s, power_data: sub %d\n", __func__, power_data->sub);

    if(!(power_data->sub >= SIM_SUB1 && power_data->sub < SIM_MAX)) {
        return -EINVAL;
    }

    // disable QC SIM level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM1_LS_EN, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM2_LS_EN, GPIO_LOW);
    // disable QC SIM power
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_QC_EN, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_QC_EN, GPIO_LOW);
    mdelay(1);

    // enable TT SIM1 or SIM2
    if(power_data->sub == 1) {
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_TT_EN, GPIO_HIGH);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_TT_EN, GPIO_LOW);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH1_EN, GPIO_HIGH);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH2_EN, GPIO_LOW);
    } else {
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_TT_EN, GPIO_LOW);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_TT_EN, GPIO_HIGH);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH1_EN, GPIO_LOW);
        tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH2_EN, GPIO_HIGH);
    }

    // enable sim level shift
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM_LS_TT_EN, GPIO_HIGH);

    //enable SIM power
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8, GPIO_HIGH); //LDO3
    mdelay(3);
    //enable RFFE power
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_LNA_2P8, GPIO_HIGH);  //LDO4
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_DCDC_PAVCC_4P6, GPIO_HIGH); //dcdc
    mdelay(3);

    //rffe switch ctl
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_BD_SEL, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SAT_RXFEM_C0, GPIO_HIGH);

    dev_info(dev, "exit func: %s\n", __func__);
    return 0;
}


static int tiantong_power_off(struct tiantong_gpio_data *tiantong_data)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "%s enter\n", __func__);

    // bbic reset - low
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BBIC_RST, GPIO_LOW);
    //ap sleep bp
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_AP_STATUS_BP, GPIO_LOW);
    mdelay(5);

    // power off all voltage
    tiantong_pwr_ctl(tiantong_data, TIANTONG_GPIO_PMIC_RST, GPIO_LOW);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_IO_1P8, GPIO_LOW); //LDO5
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VCC_FLASH_1P8, GPIO_LOW); //LDO6
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_1P8, GPIO_LOW); //LDO7
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8, GPIO_LOW); //LDO3
    mdelay(2);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8, GPIO_LOW); //LDO1
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_AVDD_1P3, GPIO_LOW); //LDO2
    mdelay(2);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_LNA_2P8, GPIO_LOW); //LDO4
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_DCDC_PAVCC_4P6, GPIO_LOW); //dcdc
    
    //rffe switch ctl - disable
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SAT_RXFEM_C0, GPIO_LOW);

    // disable tt level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_SHIFTER_EN, GPIO_LOW);

    // disable 19.2MHz TCXO power supply 
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_VDDIO_1P8_EN, GPIO_LOW);

    // sim1/2 switch  to QC modem
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH1_EN, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH2_EN, GPIO_LOW);

    // disable tt sim level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM_LS_TT_EN, GPIO_LOW);

    // disable tt SIM power
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_TT_EN, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_TT_EN, GPIO_LOW);
    mdelay(1);

    // enable QC SIM power
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_QC_EN, GPIO_HIGH);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_QC_EN, GPIO_HIGH);
    // enable QC SIM level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM1_LS_EN, GPIO_HIGH);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM2_LS_EN, GPIO_HIGH);

    dev_info(dev, "%s exit\n", __func__);
    return 0;
}

static int tiantong_power_off_bbic(struct tiantong_gpio_data *tiantong_data)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "enter func:%s \n", __func__);

    // bbic reset - low
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BBIC_RST, GPIO_LOW);
    //ap sleep bp
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_AP_STATUS_BP, GPIO_LOW);
    mdelay(5);

    //bbic power off
    tiantong_pwr_ctl(tiantong_data, TIANTONG_GPIO_PMIC_RST, GPIO_LOW);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_IO_1P8, GPIO_LOW); //LDO5
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VCC_FLASH_1P8, GPIO_LOW); //LDO6
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_1P8, GPIO_LOW); //LDO7
    mdelay(2);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8, GPIO_LOW); //LDO1
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_AVDD_1P3, GPIO_LOW); //LDO2
    mdelay(2);

    // disable tt level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_SHIFTER_EN, GPIO_LOW);

    // disable 19.2MHz TCXO power supply 
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_VDDIO_1P8_EN, GPIO_LOW);

    dev_info(dev, "exit func: %s \n", __func__);
    return 0;
}

static int tiantong_power_off_sim_and_rffe(struct tiantong_gpio_data *tiantong_data)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "enter func:%s \n", __func__);

    //sim power off
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8, GPIO_LOW); //LDO3
    mdelay(3);
    //rffe power off
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_LNA_2P8, GPIO_LOW); //LDO4
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_DCDC_PAVCC_4P6, GPIO_LOW); //dcdc	
    mdelay(3);

    //rffe switch ctl - disable
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SAT_RXFEM_C0, GPIO_LOW);

    // sim1/2 switch  to QC modem
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH1_EN, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_SIM_SWITCH2_EN, GPIO_LOW);

    // disable tt sim level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM_LS_TT_EN, GPIO_LOW);

    // disable tt SIM power
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_TT_EN, GPIO_LOW);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_TT_EN, GPIO_LOW);
    mdelay(1);

    // enable QC SIM power
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM1_QC_EN, GPIO_HIGH);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_VDD_SIM2_QC_EN, GPIO_HIGH);
    // enable QC SIM level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM1_LS_EN, GPIO_HIGH);
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_UIM2_LS_EN, GPIO_HIGH);
 
    dev_info(dev, "exit func: %s \n", __func__);
    return 0;
}

static int tiantong_power_sim_voltage(struct tiantong_gpio_data *tiantong_data, int sim_pwr_value)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "%s enter\n", __func__);
    if(!(sim_pwr_value >= SIM_POWER_1P8 && sim_pwr_value < SIM_POWER_MAX)) {
        dev_err(dev, "%s unsupport sim power %d\n", __func__, sim_pwr_value);
        return -EINVAL;
    }

    if(sim_pwr_value == SIM_POWER_1P8) {
        tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_3P0, GPIO_LOW);
        tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8, GPIO_HIGH);
    } else if(sim_pwr_value == SIM_POWER_3P0) {
        tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8, GPIO_LOW);
        tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_3P0, GPIO_HIGH);
    } else {
        dev_err(dev, "%s unsupport sim power %d\n", __func__, sim_pwr_value);
    }

    dev_info(dev, "%s exit\n", __func__);
    return 0;
}

static int tiantong_power_flash(struct tiantong_gpio_data *tiantong_data)
{
    struct device *dev = tiantong_data->dev;
    dev_info(dev, "%s enter\n", __func__);

    // set TT boot mode1
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BOOT_MODE1, GPIO_LOW);

    // bbic reset - low
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BBIC_RST, GPIO_LOW);
    mdelay(2);

    // power supply 19.2MHz TCXO
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_VDDIO_1P8_EN, GPIO_HIGH);

    // enable tt level shifter
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_SHIFTER_EN, GPIO_HIGH);
    mdelay(5);

    // powerup all voltage
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_PMIC_RST, GPIO_HIGH);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_IO_1P8, GPIO_HIGH); //LDO5
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VCC_FLASH_1P8, GPIO_HIGH); //LDO6
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_1P8, GPIO_HIGH); //LDO7
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_SIM_1P8, GPIO_HIGH); //LDO3
    mdelay(2);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_CORE_0P8, GPIO_HIGH); //LDO1
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_RF_AVDD_1P3, GPIO_HIGH); //LDO2
    mdelay(2);
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_LNA_2P8, GPIO_HIGH); //LDO4
    tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_DCDC_PAVCC_4P6, GPIO_HIGH); //DCDC

    mdelay(5);

    // bbic reset high
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BBIC_RST, GPIO_HIGH);
    mdelay(1000);

    //ap sleep bp
    tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_AP_STATUS_BP, GPIO_HIGH);

    dev_info(dev, "%s exit\n", __func__);
    return 0;

}

static long tiantong_dxs702_gpio_fops_ioctl(struct file *file, unsigned int ioctl_num,
                unsigned long __user ioctl_param)
{
    int ret = 0;
    int gpio_value = 0;
    struct tiantong_gpio_data *tiantong_data =
            container_of(file->f_inode->i_cdev, struct tiantong_gpio_data, cdev);

    pr_info("%s ioctl num %u\n", __func__, _IOC_NR(ioctl_num));

    mutex_lock(&tiantong_data->ioctl_lock);
    switch (ioctl_num) {
        case TT_POWER_ON: {
            power_req tt_power_req = {0, 0};
            ret = copy_from_user(&tt_power_req, (power_req *)ioctl_param, sizeof(power_req));
            if (ret != 0) {
                pr_err("%s get argument error %d", __func__, ret);
                ret = -EINVAL;
                break;
            }

            if(TT_POWER_STATUS_OFF == tiantong_data->is_power_on) {
                ret = tiantong_power_on(tiantong_data, &tt_power_req);
                if(ret == 0) {
                    tiantong_data->is_power_on = TT_POWER_STATUS_NORMAL_ON;
                }
            } else {
                ret = -EBUSY;
                pr_err("%s tt already on", __func__);
            }
            break;
        }

        case TT_POWER_ON_BBIC: {
            power_req tt_power_req = {0, 0};
            ret = copy_from_user(&tt_power_req, (power_req *)ioctl_param, sizeof(power_req));
            if (ret != 0) {
                pr_err("%s get argument error %d", __func__, ret);
                ret = -EINVAL;
                break;
            }

            if(TT_POWER_STATUS_OFF == tiantong_data->is_power_on) {
                ret = tiantong_power_on_bbic(tiantong_data, &tt_power_req);
                if(ret == 0) {
                    tiantong_data->is_power_on = TT_POWER_STATUS_NORMAL_ON;
                }
            } else {
                ret = -EBUSY;
                pr_err("%s tt bbic already on", __func__);
            }
            break;
        }

        case TT_POWER_ON_SIM_AND_RFFE: {
            power_req tt_power_req = {0, 0};
            ret = copy_from_user(&tt_power_req, (power_req *)ioctl_param, sizeof(power_req));
            if (ret != 0) {
                pr_err("%s get argument error %d", __func__, ret);
                ret = -EINVAL;
                break;
            }

            if(TT_POWER_STATUS_NORMAL_ON == tiantong_data->is_power_on) {
                ret = tiantong_power_on_sim_and_rffe(tiantong_data, &tt_power_req);
            }else{
                ret = -EPERM;
                pr_err("%s tt bbic is power off", __func__);
            }
            break;
        }

        case TT_POWER_OFF: {
            if((TT_POWER_STATUS_NORMAL_ON == tiantong_data->is_power_on) || (TT_POWER_STATUS_FLASH_ON  == tiantong_data->is_power_on)) {
                ret = tiantong_power_off(tiantong_data);
                if(ret == 0) {
                    tiantong_data->is_power_on = TT_POWER_STATUS_OFF;
                }
            } else {
                ret = -EPERM;
                pr_err("%s tt already off", __func__);
            }
            break;
        }

        case TT_POWER_OFF_BBIC: {
            if((TT_POWER_STATUS_NORMAL_ON == tiantong_data->is_power_on) || (TT_POWER_STATUS_FLASH_ON  == tiantong_data->is_power_on)) {
                ret = tiantong_power_off_bbic(tiantong_data);
                if(ret == 0) {
                    tiantong_data->is_power_on = TT_POWER_STATUS_OFF;
                }
            } else {
                ret = -EPERM;
                pr_err("%s tt bbic already off", __func__);
            }
            break;
        }

        case TT_POWER_OFF_SIM_AND_RFFE: {
            if(TT_POWER_STATUS_NORMAL_ON == tiantong_data->is_power_on) {
                ret = tiantong_power_off_sim_and_rffe(tiantong_data);
            } else {
                ret = -EPERM;
                pr_err("%s, no need, bbic is power off", __func__);
            }
            break;
        }

        case TT_POWER_STATUS: {
            ret = copy_to_user((int *)ioctl_param, (int*)&tiantong_data->is_power_on, sizeof(int));
            if(ret != 0) {
                pr_err("%s set response data error %d", __func__, ret);
            }
            break;
        }
        case TT_POWER_SIM_VOLTAGE: {
            int sim_pwr = 0;
            if (copy_from_user(&sim_pwr, (int *)ioctl_param, sizeof(sim_pwr)) != 0) {
                ret = -EINVAL;
                break;
            }

            if(TT_POWER_STATUS_NORMAL_ON == tiantong_data->is_power_on) {
                ret = tiantong_power_sim_voltage(tiantong_data, sim_pwr);
            } else {
                ret = -EPERM;
                pr_err("%s tt is off", __func__);
            }
            break;
        }
        case TT_POWER_FLASH: {
            if(TT_POWER_STATUS_OFF == tiantong_data->is_power_on) {
                ret = tiantong_power_flash(tiantong_data);
                if(ret == 0) {
                    tiantong_data->is_power_on = TT_POWER_STATUS_FLASH_ON;
                }
            } else {
                ret = -EBUSY;
                pr_err("%s tt already on", __func__);
            }
            break;
        }
        case TT_NTN_VENDOR_TYPE: {
            tiantong_data->ntn_type = (int) MI_NTN_VENDOR_NTN_JINGSHANG_S702;
            pr_info("%s ntn_type %d\n", __func__, tiantong_data->ntn_type);
            ret = copy_to_user((int *)ioctl_param, (int*)&tiantong_data->ntn_type, sizeof(int));
            if(ret != 0) {
                pr_err("%s set response data error %d", __func__, ret);
            }
            break;
        }
        case TT_BOOT_MODE: {
            pr_info("DXS702 TT_BOOT_MODE SET !\n");
            get_user(gpio_value, (int *)ioctl_param);
            tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BOOT_MODE1, gpio_value);
            break;
        }
        case TT_REST_N: {
            pr_info("DXS702 TT_REST_N SET !\n");
            get_user(gpio_value, (int *)ioctl_param);
            tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_BBIC_RST, gpio_value);
            break;
        }
        case TT_AP2CP_WAKE: {
            pr_info("DXS702 TT_AP2CP_WAKE SET !\n");
            get_user(gpio_value, (int *)ioctl_param);
            tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_AP_SLEEP_BP, gpio_value);
            break;
        }
        case TT_POWER_32K: {
            pr_info("DXS702 TT_POWER_32K SET !\n");
            get_user(gpio_value, (int *)ioctl_param);
            tiantong_pwr_ctl(tiantong_data, TIANTONG_REG_PWR_CTL_TT_VDD_IO_1P8, gpio_value);
            break;
        }
        case TT_POWER_19P2M: {
            pr_info("DXS702 TT_POWER_19P2M SET !\n");
            get_user(gpio_value, (int *)ioctl_param);
            tiantong_gpio_set(tiantong_data, TIANTONG_GPIO_TT_VDDIO_1P8_EN, gpio_value);
            break;
        }
        case TT_SET_GPIO_VALUE: {
            pr_info("DXS702 TT_SET_GPIO_VALUE SET !\n");
            io_gpio_data io_gpio_value = {0, 0};
            ret = copy_from_user(&io_gpio_value, (io_gpio_data *)ioctl_param, sizeof(io_gpio_value));
            if (ret != 0) {
                pr_err("%s get argument error %d", __func__, ret);
                ret = -EINVAL;
                break;
            }

            if(TT_POWER_STATUS_NORMAL_ON == tiantong_data->is_power_on) {
                ret = tiantong_gpio_set_value(tiantong_data, &io_gpio_value);
            } else {
                ret = -EPERM;
                pr_err("%s not allow because powroff", __func__);
            }
            break;
        }
        case TT_GET_GPIO_VALUE: {
            pr_info("DXS702 TT_GET_GPIO_VALUE GET !\n");
            io_gpio_data io_gpio_value = {0, 0};
            ret = copy_from_user(&io_gpio_value, (io_gpio_data *)ioctl_param, sizeof(io_gpio_data));
            if (ret != 0) {
                pr_err("%s get argument error %d", __func__, ret);
                ret = -EINVAL;
                break;
            }

            ret = tiantong_gpio_get_value(tiantong_data, &io_gpio_value);
            if(ret != 0) {
                pr_err("%s get gpio value error %d", __func__, ret);
                ret = -ENOTTY;
            } else {
                ret = copy_to_user((io_gpio_data *)ioctl_param, &io_gpio_value, sizeof(io_gpio_data));
            }
            break;
        }
        default:
            pr_err("%s Entered default. Invalid ioctl num %u", __func__, ioctl_num);
            ret = -EINVAL;
    }

    mutex_unlock(&tiantong_data->ioctl_lock);
    return ret;
}

static const struct file_operations tiantong_dxs702_gpio_fops = {
    .owner = THIS_MODULE,
    .open = tiantong_dxs702_gpio_fops_open,
    .release = tiantong_dxs702_gpio_fops_release,
    .unlocked_ioctl = tiantong_dxs702_gpio_fops_ioctl,
    .fasync = tiantong_fasync,
};


static int gpio_tiantong_reg_chrdev(struct tiantong_gpio_data * tiantong_data)
{
    int ret = 0;

    tiantong_data->driver_name = "ntn_chip";
    ret = alloc_chrdev_region(&tiantong_data->tiantong_major, 0,
                MINOR_NUMBER_COUNT, tiantong_data->driver_name);
    if (ret < 0) {
        pr_err("%s alloc_chr_dev_region failed ret : %d\n",
            __func__, ret);
        return ret;
    }
    pr_info("%s major number %d", __func__, MAJOR(tiantong_data->tiantong_major));

#if (KERNEL_VERSION(6, 3, 0) <= LINUX_VERSION_CODE)
    tiantong_data->tiantong_class = class_create(tiantong_data->driver_name);
#else
    tiantong_data->tiantong_class = class_create(THIS_MODULE, tiantong_data->driver_name);
#endif

    if (IS_ERR(tiantong_data->tiantong_class)) {
        ret = PTR_ERR(tiantong_data->tiantong_class);
        pr_err("%s class create failed. ret : %d", __func__, ret);
        goto err_class;
    }

    tiantong_data->chardev = device_create(tiantong_data->tiantong_class, NULL,
                tiantong_data->tiantong_major, NULL,
                tiantong_data->driver_name);
    if (IS_ERR(tiantong_data->chardev)) {
        ret = PTR_ERR(tiantong_data->chardev);
        pr_err("%s device create failed ret : %d\n", __func__, ret);
        goto err_device;
    }

    cdev_init(&tiantong_data->cdev, &tiantong_dxs702_gpio_fops);
    ret = cdev_add(&tiantong_data->cdev, tiantong_data->tiantong_major, 1);
    if (ret) {
        pr_err("%s cdev add failed, ret : %d\n", __func__, ret);
        goto err_cdev;
    }
    return ret;

err_cdev:
    device_destroy(tiantong_data->tiantong_class, tiantong_data->tiantong_major);
err_device:
    class_destroy(tiantong_data->tiantong_class);
err_class:
    unregister_chrdev_region(0, MINOR_NUMBER_COUNT);
    return ret;
}


static int gpio_tiantong_probe(struct platform_device *pdev)
{
    int i;
    int ret = 0;
    struct device *dev = &pdev->dev;
    struct device_node *np = dev->of_node;
    struct tiantong_gpio_data *tiantong_data;

    pr_info("%s enter\n", __func__);

    tiantong_data = devm_kzalloc(dev, sizeof(struct tiantong_gpio_data), GFP_KERNEL);
    if (!tiantong_data)
        return -ENOMEM;

    tiantong_data->data = devm_kcalloc(dev, TIANTONG_GPIO_MAX, sizeof(struct gpio_data), GFP_KERNEL);
    if (!tiantong_data->data)
        return -ENOMEM;

    mutex_init(&tiantong_data->lock);
    mutex_init(&tiantong_data->ioctl_lock);
    tiantong_data->is_power_on = TT_POWER_STATUS_OFF;

    tiantong_data->dev = dev;
    platform_set_drvdata(pdev, tiantong_data);

    for(i = 0; i < TIANTONG_GPIO_MAX; i++) {
        gpio_tiantong_reuqest_gpio(pdev, tiantong_data, tiantong_gpio_names[i]);
    }

    gpio_tiantong_reuqest_regulator(pdev, tiantong_data);

    ret = sysfs_create_group(&dev->kobj, &attribute_group);
    if (ret < 0) {
        dev_err(dev, "Failed to create sysfs node.\n");
        return -EINVAL;
    }

    if ( of_property_read_u32(np, "debounce-time", &tiantong_data->debounce_time) ) {
        dev_info(dev, "Failed to get debounce-time, use default.\n");
        tiantong_data->debounce_time = 5;
    }

    device_init_wakeup(dev, true);
    INIT_DELAYED_WORK(&tiantong_data->debounce_work, gpio_debounce_work);

    ret = gpio_tiantong_reg_chrdev(tiantong_data);
    if (ret) {
        pr_err("%s register char dev failed, rc : %d", __func__, ret);
        return ret;
    }

    return ret;
}

static void gpio_tiantong_remove(struct platform_device *pdev)
{
    struct tiantong_gpio_data *tiantong_data = platform_get_drvdata(pdev);

    sysfs_remove_group(&pdev->dev.kobj, &attribute_group);
    cancel_delayed_work_sync(&tiantong_data->debounce_work);
    dev_pm_clear_wake_irq(tiantong_data->dev);

    mutex_destroy(&tiantong_data->lock);
    mutex_destroy(&tiantong_data->ioctl_lock);

    dev_info(&pdev->dev, "gpio_tiantong_remove\n");

}

static const struct of_device_id gpio_tiantong_dxs702_of_match[] = {
    { .compatible = "mdm,gpio-tiantong-dxs702", },
    {},
};

#ifdef CONFIG_PM
static int gpio_tiantong_suspend(struct device *dev)
{
    int gpio, rc;
    struct tiantong_gpio_data *tiantong_data;

    tiantong_data = dev_get_drvdata(dev);
    gpio = tiantong_data->data[TIANTONG_GPIO_AP_SLEEP_BP].gpio_num;

    rc = gpio_direction_output(gpio, 0);
    dev_info(dev, "tiantong_suspend, %d.\n", rc);

    return 0;
}

static int gpio_tiantong_resume(struct device *dev)
{
    int gpio, rc;
    struct tiantong_gpio_data *tiantong_data;

    tiantong_data = dev_get_drvdata(dev);
    gpio = tiantong_data->data[TIANTONG_GPIO_AP_SLEEP_BP].gpio_num;

    rc = gpio_direction_output(gpio, 1);
    dev_info(dev, "tiantong_resume, %d.\n", rc);

    return 0;
}

static const struct dev_pm_ops gpio_tiantong_pm_ops = {
    .suspend = gpio_tiantong_suspend,
    .resume = gpio_tiantong_resume,
    .freeze = gpio_tiantong_suspend,
    .restore = gpio_tiantong_resume,
};
#endif

static struct platform_driver gpio_tiantong_dxs702_driver = {
    .driver = {
        .name = "gpio-tiantong-dxs702",
        .owner = THIS_MODULE,
        .of_match_table = of_match_ptr(gpio_tiantong_dxs702_of_match),
#ifdef CONFIG_PM
        .pm = &gpio_tiantong_pm_ops,
#endif
    },
    .probe = gpio_tiantong_probe,
    .remove = gpio_tiantong_remove,
};

module_platform_driver(gpio_tiantong_dxs702_driver);
MODULE_DESCRIPTION("Driver for tiantong GPIO control");
MODULE_LICENSE("GPL");


