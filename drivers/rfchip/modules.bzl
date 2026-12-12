load(":drivers/rfchip/jtag/modules.bzl", register_rfchip_jtag = "register_modules")
def register_modules(registry):
    register_rfchip_jtag(registry)
    registry.register(
        name = "drivers/rfchip/gpio-mi-t1",
        out = "gpio-mi-t1.ko",
        config = "CONFIG_MI_T1_CHIP",
        srcs = [
            # do not sort
            "drivers/rfchip/gpio-mi-t1.c",
        ],
        deps = [
            # do not sort
        "drivers/remoteproc/rproc_qcom_common",
        ],
    )
