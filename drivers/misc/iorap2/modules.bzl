def register_modules(registry):
    registry.register(
        name = "drivers/misc/iorap2",
        out = "iorap2.ko",
        config = "CONFIG_MI_IORAP",
        srcs = [
            # do not sort
            "drivers/misc/iorap2/launch_boost_com.c",
            "drivers/misc/iorap2/launch_boost.c",
            "drivers/misc/iorap2/launch_boost_collect.c", 
            "drivers/misc/iorap2/launch_boost_preread.c",
            "drivers/misc/iorap2/launch_boost_clear.c",
            "drivers/misc/iorap2/launch_boost_flush.c",
            "drivers/misc/iorap2/launch_boost_dbg.c",
            "drivers/misc/iorap2/pte_hot_preread.c",
            "drivers/misc/iorap2/mi_lb_def.h",   
            "drivers/misc/iorap2/launch_boost_clear.h", 
            "drivers/misc/iorap2/launch_boost_collect.h",
            "drivers/misc/iorap2/launch_boost_com.h", 
            "drivers/misc/iorap2/launch_boost_debug.h",
            "drivers/misc/iorap2/launch_boost_flush.h",
            "drivers/misc/iorap2/launch_boost_preread.h",
            "drivers/misc/iorap2/pte_hot_preread.h",
        ],
    )
