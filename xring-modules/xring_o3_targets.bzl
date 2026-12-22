# Copyright (C) 2021 The Android Open Source Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#       http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

load(":image_opts.bzl", "boot_image_opts")
load(":xring_soc_type.bzl", "SOC_SETS")
load("//xring-dts:dtb_src.bzl","get_dtbo_list","get_dtb_list")
load("//xring-modules:xring_kernel_single.bzl","define_xring_single")
load("//xring-modules:modules_list.bzl","MODULE_OUTS")

_XRING_KMI_SYMBOL_LIST = None

_XIRNG_OUTS = [".config", "Module.symvers"]
_XRING_MAKE_GOALS = [
    "modules",
    "dtbs",
    ]
_GKI_MODULES = []


def get_pack_module(
    soc_type,
    product_type,
    version
):
    # -------------------xring's pcak module list <product_type>-----------------------------------
    vendor_boot_modules = [
        "//xring-configs/{}:vendor_boot_modules.xring_{}.miniboot".format(soc_type, soc_type),
    ]
    vendor_boot_modules_blocklist = [
        "//xring-configs/{}:vendor_boot_modules_blocklist.xring_{}".format(soc_type, soc_type),
    ]
    vendor_dlkm_modules = [
        "//xring-configs/{}:vendor_dlkm_modules.xring_{}.miniboot".format(soc_type, soc_type),
    ]
    modules_recovery_list =[]
    vendor_dlkm_modules_blocklist = [
        "//xring-configs/{}:vendor_dlkm_blocklist.xring_{}.common".format(soc_type, soc_type)
    ]
    if product_type == "fullboot":
        vendor_boot_modules = vendor_boot_modules + [
            "//xring-configs/{}:vendor_boot_modules.xring_{}.common".format(soc_type, soc_type),
            "//xring-configs/{}:vendor_boot_modules.xring_{}.phone_pad".format(soc_type, soc_type),
        ]
        vendor_dlkm_modules = vendor_dlkm_modules + [
            "//xring-configs/{}:vendor_dlkm_modules.xring_{}.common".format(soc_type, soc_type),
            "//xring-configs/{}:vendor_dlkm_modules.xring_{}.phone_pad".format(soc_type, soc_type),
        ]
        modules_recovery_list = modules_recovery_list + [
            "//xring-configs/{}:recovery_modules.xring_{}.common".format(soc_type, soc_type),
            "//xring-configs/{}:recovery_modules.xring_{}.phone_pad".format(soc_type, soc_type),
        ]
        # vendor_dlkm_modules_blocklist = vendor_dlkm_modules_blocklist + [
        #     "//xring-configs/{}:vendor_dlkm_blocklist.xring_{}.phone_pad".format(soc_type, soc_type),
        # ]
    elif product_type == "fullboot_cdc":
        vendor_boot_modules = vendor_boot_modules + [
            "//xring-configs/{}:vendor_boot_modules.xring_{}.common".format(soc_type, soc_type),
            "//xring-configs/{}:vendor_boot_modules.xring_{}.cdc".format(soc_type, soc_type),
        ]
        vendor_dlkm_modules = vendor_dlkm_modules + [
            "//xring-configs/{}:vendor_dlkm_modules.xring_{}.common".format(soc_type, soc_type),
            "//xring-configs/{}:vendor_dlkm_modules.xring_{}.cdc".format(soc_type, soc_type),
        ]
        modules_recovery_list = modules_recovery_list + [
            "//xring-configs/{}:recovery_modules.xring_{}.common".format(soc_type, soc_type),
            "//xring-configs/{}:recovery_modules.xring_{}.cdc".format(soc_type, soc_type),
        ]
        # vendor_dlkm_modules_blocklist = vendor_dlkm_modules_blocklist + [
        #     "//xring-configs/{}:vendor_dlkm_blocklist.xring_{}.cdc".format(soc_type, soc_type),
        # ]
    # -------------------xring's pcak module list <version>-----------------------------------
    if version in ["kasan", "eng", "factory", "slt"]:
        vendor_boot_modules = vendor_boot_modules + [
            "//xring-configs/{}:vendor_boot_modules_eng.xring_{}.miniboot".format(soc_type, soc_type),
        ]
        vendor_dlkm_modules = vendor_dlkm_modules + [
            "//xring-configs/{}:vendor_dlkm_modules_eng.xring_{}.miniboot".format(soc_type, soc_type),
        ]
        if product_type != "miniboot":
            vendor_boot_modules = vendor_boot_modules + [
                "//xring-configs/{}:vendor_boot_modules_eng.xring_{}.common".format(soc_type, soc_type),
            ]
            vendor_dlkm_modules = vendor_dlkm_modules + [
                "//xring-configs/{}:vendor_dlkm_modules_eng.xring_{}.common".format(soc_type, soc_type),
            ]

    modules_recovery_list = vendor_boot_modules + modules_recovery_list
    return {
        "vendor_boot_modules": vendor_boot_modules,
        "vendor_dlkm_modules": vendor_dlkm_modules,
        "modules_recovery_list": modules_recovery_list,
        "vendor_boot_modules_blocklist": vendor_boot_modules_blocklist,
        "vendor_dlkm_modules_blocklist": vendor_dlkm_modules_blocklist,
    }

def get_img_type_module(img_type):
    if not img_type:
        return None
    vendor_dlkm_modules = [ "//xring-configs:img_type/{}/vendor_dlkm_modules.{}".format(img_type, img_type) ]
    return { "vendor_dlkm_modules": vendor_dlkm_modules, }

def product_entry(
    name,
    version,
    dtstree,
    soc_type,
    product_type,
    build_config,
    define_abi_targets,
    defconfig_fragments,
    diff_cmdline,
    diff_bootconfig,
    outs,
    img_type = None,
):
    pack_module = get_pack_module(soc_type, product_type, version)
    additional_module_outs = MODULE_OUTS[soc_type]["additional_module_outs"][product_type]

    img_type_module = get_img_type_module(img_type) or []

    vendor_boot_modules           = pack_module["vendor_boot_modules"]
    modules_blocklist             = pack_module["vendor_boot_modules_blocklist"] or None
    modules_recovery_list         = pack_module["modules_recovery_list"]
    vendor_dlkm_modules           = pack_module["vendor_dlkm_modules"] + img_type_module["vendor_dlkm_modules"]
    vendor_dlkm_modules_blocklist = pack_module["vendor_dlkm_modules_blocklist"]

    define_xring_single(
        name = name,
        soc_type = soc_type,
        version = version,
        product_type = product_type,
        srcs = ["xring_device_common_sources"],
        outs = outs,
        build_config = build_config,
        make_goals = _XRING_MAKE_GOALS,
        define_abi_targets = define_abi_targets,
        kmi_symbol_list = _XRING_KMI_SYMBOL_LIST or None,
        module_grouping = True,
        defconfig_fragments = defconfig_fragments,
        additional_module_outs = additional_module_outs,
        dtstree = dtstree,
        # pre_defconfig_fragments = ["//xring-configs/o3:o3_eng_defconfig"],
        build_initramfs = True,
        build_vendor_boot = True,
        build_vendor_dlkm = True,

        vendor_boot_modules           = vendor_boot_modules,
        modules_blocklist             = modules_blocklist,
        modules_recovery_list         = modules_recovery_list,
        vendor_dlkm_modules           = vendor_dlkm_modules,
        vendor_dlkm_modules_blocklist = vendor_dlkm_modules_blocklist,

        gki_modules = _GKI_MODULES,
        boot_image_opts = boot_image_opts(
            soc_type = soc_type,
            kernel_vendor_cmdline = diff_cmdline,
            kernel_vendor_bootconfig = diff_bootconfig,
        )
    )

def new_o3_kernel6_12_target_eng(product_type, img_type):
    soc_type = "o3"
    name = "xring_o3_{}_{}_eng_kernel6_12".format(product_type, img_type)
    _XRING_KMI_SYMBOL_LIST = "//common:gki/aarch64/symbols/xiaomi2"
    product_entry(
        name = name,
        product_type = product_type,
        img_type = img_type,
        version = "eng",
        dtstree = "//xring-dts/xring_o3:o3_dt",
        soc_type = soc_type,
        build_config = [ "//xring-configs/o3:build.config.o3.aarch64" ],
        define_abi_targets = False,
        defconfig_fragments = [
            "//xring-configs/o3:o3_eng_defconfig.612",
            "//xring-configs:img_type/{}/defconfig.{}".format(img_type, img_type),
        ],
        diff_cmdline=[""],
        diff_bootconfig=[ "androidboot.selinux=permissive" ],
        outs = _XIRNG_OUTS + get_dtbo_list(soc_type) + get_dtb_list(soc_type),
    )

def new_o3_kernel6_6_target_eng(product_type, img_type):
    soc_type = "o3"
    name = "xring_o3_{}_{}_eng_kernel6_6".format(product_type, img_type)
    product_entry(
        name = name,
        product_type = product_type,
        img_type = img_type,
        version = "eng",
        dtstree = "//xring-dts/xring_o3:o3_dt",
        soc_type = soc_type,
        build_config = [ "//xring-configs/o3:build.config.o3.aarch64" ],
        define_abi_targets = False,
        defconfig_fragments = [
            "//xring-configs/o3:o3_eng_defconfig",
            "//xring-configs:img_type/{}/defconfig.{}".format(img_type, img_type),
        ],
        diff_cmdline=[""],
        diff_bootconfig=[ "androidboot.selinux=permissive" ],
        outs = _XIRNG_OUTS + get_dtbo_list(soc_type) + get_dtb_list(soc_type),
    )


# xring_o3_${product_type}_${device_name}_${img_type}_${build_variant}
# xring_o3_fpga_cdc_eng
