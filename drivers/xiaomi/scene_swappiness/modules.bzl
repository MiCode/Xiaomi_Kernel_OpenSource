def register_modules(registry):
    registry.register(
        name = "drivers/xiaomi/scene_swappiness/scene_swappiness",
        out = "scene_swappiness.ko",
        config = "CONFIG_SCENE_SWAPPINESS",
        srcs = [
            # do not sort
            "drivers/xiaomi/scene_swappiness/scene_swappiness.c",
        ],
    )
