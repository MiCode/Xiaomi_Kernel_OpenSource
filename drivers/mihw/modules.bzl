def register_modules(registry):

    registry.register(
        name = "drivers/mihw/game/perfmgr",
        out = "perfmgr.ko",
        config = "CONFIG_MI_PERFMGR",
        srcs = [

        ],
        deps = [

        ],
    )

