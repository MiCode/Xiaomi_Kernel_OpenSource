def register_modules(registry):
    registry.register(
        name = "drivers/mihw/millet/millet_core",
        out = "millet_core.ko",
        config = "CONFIG_MILLET_CORE",
        srcs = [
            # do not sort
            "drivers/mihw/millet/millet_core.c",
            "drivers/mihw/millet/millet.h",
            "drivers/mihw/millet/uapi/millet.h",
        ],
    )

    registry.register(
        name = "drivers/mihw/millet/millet_binder",
        out = "millet_binder.ko",
        config = "CONFIG_MILLET_BINDER",
        srcs = [
            # do not sort
            "drivers/mihw/millet/millet_binder.c",
            "drivers/mihw/millet/millet.h",
            "drivers/mihw/millet/binder_oem.h",
            "drivers/mihw/millet/uapi/millet.h",
        ],
        deps = [
            # do not sort
            "drivers/mihw/millet/binder_gki",
            "drivers/mihw/millet/millet_core",
            "drivers/mihw/millet/millet_pkg",
        ],
    )

    registry.register(
        name = "drivers/mihw/millet/binder_gki",
        out = "binder_gki.ko",
        config = "CONFIG_MILLET_BINDER_GKI",
        srcs = [
            # do not sort
            "drivers/mihw/millet/binder_gki.c",
            "drivers/mihw/millet/millet.h",
            "drivers/mihw/millet/binder_oem.h",
            "drivers/mihw/millet/uapi/millet.h",
        ],
        deps = [
            # do not sort
            "drivers/mihw/millet/millet_core",
        ],
    )

    registry.register(
        name = "drivers/mihw/millet/millet_oem_cgroup",
        out = "millet_oem_cgroup.ko",
        config = "CONFIG_MILLET_CGROUP",
        srcs = [
            # do not sort
            "drivers/mihw/millet/oem_cgroup.c",
            "drivers/mihw/millet/millet.h",
            "drivers/mihw/millet/cgrp_oem.h",
            "drivers/mihw/millet/uapi/millet.h",
        ],
    )

    registry.register(
        name = "drivers/mihw/millet/millet_hs",
        out = "millet_hs.ko",
        config = "CONFIG_MILLET_HS",
        srcs = [
            # do not sort
            "drivers/mihw/millet/millet_hs.c",
            "drivers/mihw/millet/millet.h",
            "drivers/mihw/millet/uapi/millet.h",
        ],
        deps = [
            # do not sort
            "drivers/mihw/millet/millet_core",
        ],
    )

    registry.register(
        name = "drivers/mihw/millet/millet_sig",
        out = "millet_sig.ko",
        config = "CONFIG_MILLET_SIG",
        srcs = [
            # do not sort
            "drivers/mihw/millet/millet_sig.c",
            "drivers/mihw/millet/millet.h",
            "drivers/mihw/millet/uapi/millet.h",
        ],
        deps = [
            # do not sort
            "drivers/mihw/millet/millet_core",
        ],
    )

    registry.register(
        name = "drivers/mihw/millet/millet_pkg",
        out = "millet_pkg.ko",
        config = "CONFIG_MILLET_PKG",
        srcs = [
            # do not sort
            "drivers/mihw/millet/millet_pkg.c",
            "drivers/mihw/millet/millet.h",
            "drivers/mihw/millet/uapi/millet.h",
        ],
        deps = [
            # do not sort
            "drivers/mihw/millet/millet_core",
        ],
    )