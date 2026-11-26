def register_modules(registry):
    registry.register(
        name = "drivers/mimon/mimon",
        out = "mimon.ko",
        config = "CONFIG_XM_MIMON",
        srcs = [
            # do not sort
            "drivers/mimon/cpu_load_monitor.h",
            "drivers/mimon/cpu_load_monitor.c",
            "drivers/mimon/cpu_netlink.h",
            "drivers/mimon/mimon_main.c",
            "drivers/mimon/mimon_trace.h",
            "drivers/mimon/cpu_genetlink.c",
            "drivers/mimon/cpu_time_stats.c",
            "drivers/mimon/cpu_time_stats.h",
            "drivers/mimon/sys_proc.c",
            "drivers/mimon/sys_proc.h",
            "drivers/mimon/task_track.c",
            "drivers/mimon/task_track.h",
            "drivers/mimon/cpu_stat.c",
            "drivers/mimon/cpu_stat.h",
        ]
    )
