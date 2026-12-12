def register_modules(registry):
    registry.register(
        name = "mm/dynamic_readahead/dynamic_readahead",
        out = "dynamic_readahead.ko",
        config = "CONFIG_MI_DYNAMIC_READAHEAD",
        srcs = [
            "mm/dynamic_readahead/dynamic_readahead.c",
        ],
    )
