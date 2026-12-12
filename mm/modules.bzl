load(":mm/dynamic_readahead/modules.bzl", register_dynamic_readahead = "register_modules")

def register_modules(registry):
    registry.register(
        name = "mm/zsmalloc",
        out = "zsmalloc.ko",
        config = "CONFIG_ZSMALLOC",
        srcs = [
            # do not sort
            "mm/zsmalloc.c",
        ],
    )

    register_dynamic_readahead(registry)