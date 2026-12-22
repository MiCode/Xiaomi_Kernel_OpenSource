# O3 LHASA Modules List
load("//xring/o3_udp:modules_list.bzl", GKI_MODULES_BASE = "GKI_MODULES")
load("//xring/o3_udp:modules_list.bzl", BASE_MODULES_BASE = "BASE_MODULES")

# GKI Modules (Kernel Native)
_GKI_MODULES = [

]
GKI_MODULES = GKI_MODULES_BASE + _GKI_MODULES

# Base External Modules (All Variants)
_BASE_MODULES = [
    # mi_net
    "//xiaomi-modules/mi_net:sla",
    "//xiaomi-modules/mi_net:minet",
    "//xiaomi-modules/mi_net:miscore",
    "//xiaomi-modules/ftun:ftun",
    "//xiaomi-modules/matt:matt",
    "//xiaomi-modules/mi_net:miicmpfilter",

    # touch
    "//xiaomi-modules/touch_driver/q18/adv4101_config:adv4101_config",
    "//xiaomi-modules/touch_driver/q18/xiaomi:xiaomi_touch_lhasa",
    "//xiaomi-modules/touch_driver/q18/nt38xxx:nt38900_touch",
    "//xiaomi-modules/touch_driver/q18/goodix9926:goodix_core_9926",

    # nfc
    "//xring-modules/drivers/nfc-mi:nfc_i2c",
    "//xring-modules/drivers/nfc_ese:nfc_ese",

    "//xiaomi-modules/vendor_stability/xring/bootinfo:bootinfo",
    "//xiaomi-modules/vendor_stability/xring/hardwareinfo:hardwareinfo",
    "//xiaomi-modules/vendor_stability_common/stability:bootmonitor",
    "//xiaomi-modules/vendor_stability_common/stability:mi_boottime",
    "//xiaomi-modules/vendor_stability_common/stability:hung_task_enhance",
    "//xiaomi-modules/vendor_stability_common/stability:hung_task_demo",
    "//xiaomi-modules/vendor_stability_common/stability:mqs_device",
    "//xiaomi-modules/vendor_stability_common/stability:mqs_test",
    "//xiaomi-modules/vendor_stability_common/stability:mi_mtdoops",
    "//xiaomi-modules/vendor_stability_common/stability:hung_wp_screen",
    "//xiaomi-modules/vendor_stability_common/stability:pm_test",
    "//xiaomi-modules/vendor_stability_common/stability:mi_stack",
    "//xiaomi-modules/vendor_stability_common/stability:mi_ubt",
    "//xiaomi-modules/vendor_stability_common/stability:mi_ubt_test",
    "//xiaomi-modules/vendor_stability_common/stability:printk_enhance",
    "//xiaomi-modules/vendor_stability_common/stability:mi_io_monitor",
    "//xiaomi-modules/vendor_stability_common/stability:rss_monitor",
    "//xiaomi-modules/vendor_stability_common/stability:init_monitor",

    # ir_spi
    "//xiaomi-modules/consumerir:ir_spi",

    # rf_chip
    "//xring-modules/drivers/rf_chip:xring_t_chip_gpio",
    "//xiaomi-modules/mi_t_chip_jtag:mi_t_chip_jtag_gowin",

    # mi_fp
    "//xiaomi-modules/fingerprint/xring_drv:fingerprint_driver",

    # sfp
    "//xring-modules/drivers/sfp:sfp_core",

    #powerinsight
    "//xiaomi-modules/powerinsight:powerinsight_modules",
    "//xring-modules/drivers/powerinsight/common:xr_powerinsight",
    "//xring-modules/drivers/powerinsight/gpu_stats:xr_powerinsight_gpu_stats",
    "//xring-modules/drivers/powerinsight/gpu_freq_stats:xr_powerinsight_gpu_freq_stats",

]
BASE_MODULES = BASE_MODULES_BASE + _BASE_MODULES


def get_ddk_modules(variant):
    modules = BASE_MODULES
    return modules

def get_gki_modules(variant):
    modules = GKI_MODULES
    return modules
