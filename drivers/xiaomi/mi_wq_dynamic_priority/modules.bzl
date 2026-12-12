def register_modules(registry):
    registry.register(
        name = "drivers/xiaomi/mi_wq_dynamic_priority",
        out = "mi_wq_dynamic_priority.ko",
        config = "CONFIG_MI_FEATURE_WQ_DYNPRIO",
        srcs = [
            # do not sort
            "drivers/xiaomi/mi_wq_dynamic_priority/mi_wq_dynamic_priority.c",
            "drivers/xiaomi/mi_wq_dynamic_priority/mi_wq_dynamic_priority.h",
        ],
    )
