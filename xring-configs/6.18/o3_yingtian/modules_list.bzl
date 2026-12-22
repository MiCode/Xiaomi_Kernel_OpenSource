# O3 YINGTIAN Modules List
load("//xring/o3_udp:modules_list.bzl", GKI_MODULES_BASE = "GKI_MODULES")
load("//xring/o3_udp:modules_list.bzl", BASE_MODULES_BASE = "BASE_MODULES")

# GKI Modules (Kernel Native)
_GKI_MODULES = [
    "drivers/regulator/rt6160-regulator.ko",
    "drivers/misc/ntsync.ko",
]
GKI_MODULES = GKI_MODULES_BASE + _GKI_MODULES

# Base External Modules (All Variants)
_BASE_MODULES = [
    #minet
    "//xiaomi-modules/mi_net:sla",
    "//xiaomi-modules/mi_net:minet",
    "//xiaomi-modules/mi_net:mibbr",
    "//xiaomi-modules/ftun:ftun",
    "//xiaomi-modules/mi_net:miicmpfilter",

    #touch
    "//xiaomi-modules/touch_driver/q81a/xiaomi:xiaomi_touch_yingtian",
    "//xiaomi-modules/touch_driver/q81a:nt36536e_tc_touch",

    # ntag
    "//xring-modules/drivers/ntag:ntag_i2c",

    # ir_spi
    "//xiaomi-modules/consumerir:ir_spi",

    # mi_fp
    "//xiaomi-modules/fingerprint/xring_drv:fingerprint_driver",

    # mi_hall
    "//xiaomi-modules/mi_hall:hall_key",

    # keyboard
    "//xiaomi-modules/keyboard_driver/yingtian/nanosic_driver:nanosic_driver",
    "//xiaomi-modules/keyboard_driver/yingtian/xiaomi_keyboard_driver:xiaomi_keyboard_driver",
    # flash led ocp81377
    "//xiaomi-modules/mi_camera:ocp81377",

    #powerinsight
    "//xiaomi-modules/powerinsight:powerinsight_modules",

]
BASE_MODULES = [m for m in BASE_MODULES_BASE if m != "//xring-modules/switch:fsa4480-i2c"] + _BASE_MODULES


def get_ddk_modules(variant):
    modules = BASE_MODULES
    return modules

def get_gki_modules(variant):
    modules = GKI_MODULES
    return modules
