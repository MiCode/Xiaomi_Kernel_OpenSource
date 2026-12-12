def register_modules(registry):

    registry.register(
        name = "drivers/ntn/p1/et5907mv-regulator",
        out = "et5907mv-regulator.ko",
        config = "CONFIG_ET5907MV_REGULATOR",
        srcs = [
            # do not sort
            "drivers/ntn/p1/et5907mv-regulator.c",
        ],
        deps = [
            # do not sort
        ],
    )

    registry.register(
        name = "drivers/ntn/p1/hl7603-regulator",
        out = "hl7603-regulator.ko",
        config = "CONFIG_HL7603_REGULATOR",
        srcs = [
            # do not sort
            "drivers/ntn/p1/hl7603-regulator.c",
        ],
        deps = [
            # do not sort
        ],
    )

    registry.register(
        name = "drivers/ntn/p1/gpio-tiantong-dxs702",
        out = "gpio-tiantong-dxs702.ko",
        config = "CONFIG_GPIO_TIANTONG_DXS702",
        srcs = [
            # do not sort
            "drivers/ntn/p1/gpio-tiantong-dxs702.c",
        ],
        deps = [
            # do not sort
            "drivers/ntn/p1/et5907mv-regulator",
            "drivers/ntn/p1/hl7603-regulator",
        ],
    )
