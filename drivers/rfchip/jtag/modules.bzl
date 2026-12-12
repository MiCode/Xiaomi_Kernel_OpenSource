def register_modules(registry):
    registry.register(
        name = "drivers/rfchip/jtag/jtag-io",
        out = "jtag-io.ko",
        config = "CONFIG_MI_T2_JTAG",
        srcs = [
            # do not sort
            "drivers/rfchip/jtag/jtag-io.c",
        ],
        hdrs = [
            "drivers/rfchip/jtag/define.h",  # 显式声明头文件
        ],
        includes = ["drivers/rfchip/jtag"],  # 添加头文件搜索路径
        deps = [
            # do not sort
        ],
    )
