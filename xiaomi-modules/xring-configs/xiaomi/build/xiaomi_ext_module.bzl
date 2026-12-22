load(
    "//build/kernel/kleaf:kernel.bzl",
    "kernel_module",
)

load("//xring-modules:xring_soc_type.bzl", "SOC_SETS")

load(":modules_list.bzl", "F1_XIAOMI_MODULE_DICT")
load(":modules_list.bzl", "F3_XIAOMI_MODULE_DICT")

def get_module_list(
    soc_set = None,
    product_type = None,
    version = None,
    soc_type = None,
):
    if product_type == None or version == None:
        print("incorrect product_type or incorrect version")

    if product_type in soc_set["boot_modes"]:
        product_type="xring"

    if product_type in SOC_SETS[0]["product_types"]:
        XIAOMI_MODULE_DICT= F1_XIAOMI_MODULE_DICT
    elif product_type in SOC_SETS[1]["product_types"]:
        XIAOMI_MODULE_DICT= F3_XIAOMI_MODULE_DICT
    else:
        if soc_type in [ "o3" ]:
            XIAOMI_MODULE_DICT = F3_XIAOMI_MODULE_DICT
        else:
            XIAOMI_MODULE_DICT = F1_XIAOMI_MODULE_DICT
        print("not found product_type, use default F3_XIAOMI_MODULE_DICT".format(product_type))

    mod_list= XIAOMI_MODULE_DICT[product_type]["module_outs"]
    if version == "eng":
        mod_list = mod_list + XIAOMI_MODULE_DICT[product_type]["module_outs_eng"]
    return mod_list


def xiaomi_ext_module(
        name,
        srcs = None,
        outs = None,
        deps = []):
    if srcs == None:
        srcs = native.glob(
            [
                "**/*.c",
                "**/*.h",
                "**/Kbuild",
                "**/Makefile",
            ],
            exclude = [
                ".*",
                ".*/**",
            ],
        )
    for soc_set in SOC_SETS:
        soc_type=soc_set["soc_type"]
        product_types=soc_set["product_types"] + soc_set["boot_modes"]
        for version, config in  soc_set["diff_version_config"].items():
            for product_type in product_types:
                # xring_{o1/o3/...}_{miniboot/fullboot/dijun/...}_{eng/user/kasan}
                kernel_build_name = "xring_{}_{}_{}".format(soc_type, product_type, version)
                mod_outs = get_module_list(
                    soc_set=soc_set,
                    product_type=product_type,
                    version=version,
                    soc_type = soc_type,
                )
                kernel_module(
                    name = "{}_{}".format(name, kernel_build_name),
                    srcs = srcs,
                    outs = mod_outs,
                    kernel_build = "//xring-modules:{}".format(kernel_build_name),
                    deps = [
                        "//xring-modules:{}_external_modules".format(kernel_build_name),
                        "//xiaomi-modules/hwid:hwid_modules_{}".format(kernel_build_name),
                    ] + [
                        "{}_{}".format(dep, kernel_build_name) for dep in deps
                    ],
                )
