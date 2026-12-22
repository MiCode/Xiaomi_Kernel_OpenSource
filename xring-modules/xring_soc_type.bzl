O1_DIFF_VERSION_CONFIG = {
    #user
    "user": {
        "define_abi_targets": True,
        "diff_cmdline": [
        "",
        ],
        "diff_bootconfig": [
            "androidboot.selinux=enforcing",
        ],
    },
    #eng
    "eng": {
        "define_abi_targets": False,
        "diff_cmdline": [
        "",
        ],
        "diff_bootconfig":[
        "androidboot.selinux=enforcing",
        ]
    },
    #slt
    "slt": {
        "define_abi_targets": False,
        "diff_cmdline": [
        "",
        ],
        "diff_bootconfig":[
        "androidboot.selinux=permissive",
        ]
    },
    #factory
    "factory": {
        "define_abi_targets": False,
        "diff_cmdline": [
        "",
        ],
        "diff_bootconfig":[
        "androidboot.selinux=permissive",
        "androidboot.factorybuild=1",
        ]
    },
    #kasan
    "kasan": {
        "define_abi_targets": False,
        "diff_cmdline": [
        "kasan.fault=panic",
        "kasan.stacktrace=on",
        "stack_depot_disable=off",
        "page_owner=on",
        ],
        "diff_bootconfig": [
        "androidboot.selinux=permissive",
    ],
    },
}

O1_PRODUCT_TYEPS = [
    "dijun",
    "jinghu",
    "violin",
]
O1_BOOT_MODE = [
    "fullboot",
    "uft",
]
O1_CONFIG = {
    "soc_type": "o1",
    "boot_modes": O1_BOOT_MODE,
    "build_config": [
            "//xring-configs/o1:build.config.o1.aarch64",
    ],
    "diff_version_config": O1_DIFF_VERSION_CONFIG,
    "product_types": O1_PRODUCT_TYEPS,
}

O3_DIFF_VERSION_CONFIG = {
    #user
    "user": {
        "define_abi_targets": True,
        "diff_cmdline": [
        "",
        ],
        "diff_bootconfig": [
            "androidboot.selinux=enforcing",
        ],
    },
    #eng
    "eng": {
        "define_abi_targets": False,
        "diff_cmdline": [
        "",
        ],
        "diff_bootconfig":[
        "androidboot.selinux=enforcing",
        ]
    },
    #slt
    "slt": {
        "define_abi_targets": False,
        "diff_cmdline": [
        "",
        ],
        "diff_bootconfig":[
        "androidboot.selinux=permissive",
        ]
    },
    #factory
    "factory": {
        "define_abi_targets": False,
        "diff_cmdline": [
        "",
        ],
        "diff_bootconfig":[
        "androidboot.selinux=permissive",
        "androidboot.factorybuild=1",
        ]
    },
    #kasan
    "kasan": {
        "define_abi_targets": False,
        "diff_cmdline": [
	"kasan=on",
        "kasan.fault=panic",
        "kasan.stacktrace=on",
        "stack_depot_disable=off",
        "page_owner=on",
        ],
        "diff_bootconfig": [
        "androidboot.selinux=permissive",
    ],
    },
    "cpprobe": {
        "define_abi_targets": False,
        "diff_cmdline": [ "", ],
        "diff_bootconfig":[ "androidboot.selinux=enforcing", ]
    },
}

O3_PRODUCT_TYEPS = [
    "lhasa",
    "yingtian",
]
O3_BOOT_MODE = [
    "miniboot",
    "fullboot",
    "fullboot_cdc",
]

O3_CONFIG = {
    "soc_type": "o3",
    "boot_modes": O3_BOOT_MODE,
    "diff_version_config": O3_DIFF_VERSION_CONFIG,
    "build_config": [
            "//xring-configs/o3:build.config.o3.aarch64",
    ],
    "product_types": O3_PRODUCT_TYEPS,
}

SOC_SETS=[
    O1_CONFIG,
    O3_CONFIG,
]

