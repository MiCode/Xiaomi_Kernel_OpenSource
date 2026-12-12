def register_modules(registry):
    registry.register(
        name = "drivers/xiaomi/kshrink_slabd",
        out = "kshrink_slabd.ko",
        config = "CONFIG_KSHRINK_SLABD",
        srcs = [
            "drivers/xiaomi/kshrink_slabd/kshrink_slabd.c",
        ],
    )
