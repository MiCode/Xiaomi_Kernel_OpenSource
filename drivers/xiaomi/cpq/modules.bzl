def register_modules(registry):
    registry.register(
        name = "drivers/xiaomi/cpq",
        out = "cpq.ko",
        config = "CONFIG_CPQ_IOSCHED",
        srcs = [
            # do not sort
            "drivers/xiaomi/cpq/cpq.c",
        ],
    )
