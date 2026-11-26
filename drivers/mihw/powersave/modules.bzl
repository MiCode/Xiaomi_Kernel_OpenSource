def register_modules(registry):
    registry.register(
        name = "drivers/mihw/powersave/task_attribute",
        out = "task_attribute.ko",
        config = "CONFIG_MI_TASK_ATTRIBUTE",
        srcs = [
            # do not sort
            "drivers/mihw/powersave/task_attribute/task_attribute.c",
            "drivers/mihw/powersave/task_attribute/task_attribute.h",
        ],
        deps = [
            "kernel/sched/walt/sched-walt",
        ]
    )
    registry.register(
        name = "drivers/mihw/powersave",
        out = "powersave.ko",
        config = "CONFIG_MI_POWER_SAVE",
        srcs = [
            # do not sort
            "drivers/mihw/powersave/powersave_main.c",
            "drivers/mihw/powersave/soc_policy_control.c",
            "drivers/mihw/powersave/powersave.h",
        ],
    )
