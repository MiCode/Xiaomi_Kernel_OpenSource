load("@bazel_skylib//lib:shell.bzl", "shell")
load("@bazel_skylib//rules:copy_file.bzl", "copy_file")
load("@bazel_skylib//rules:write_file.bzl", "write_file")
load("@rules_pkg//pkg:install.bzl", "pkg_install")
load("@rules_pkg//pkg:mappings.bzl", "pkg_files", "strip_prefix")
load("//build/kernel/kleaf:constants.bzl", "COMMON_KCFLAGS")
load(
    "//build/kernel/kleaf:kernel.bzl",
    "boot_image",
    "initramfs",
    "kernel_abi",
    "kernel_build",
    "kernel_compile_commands",
    "kernel_module_group",
    "kernel_modules_install",
    "kernel_unstripped_modules_archive",
    "system_dlkm_image",
    "vendor_boot_image",
    "vendor_dlkm_image",
)
load("//common:bazel/modules.bzl", "get_gki_modules_list", "get_kunit_modules_list")
load(":create_file.bzl", "create_file")
load(":xring_module.bzl", "get_project_drivers")

_GKI_AARCH64_MAKE_GOALS = [
    "Image",
    "modules",
]

_GKI_OUTS = [
    "System.map",
    "modules.builtin",
    "modules.builtin.modinfo",
    "vmlinux",
    "vmlinux.symvers",
    "Image",
]

def xring_variant_build(
        project_name = None,
        variant_name = None,
        defconfig_fragments = None,
        ddk_modules_list = None,
        gki_modules = None,
        build_config = None,
        kernel_vendor_cmdline = None,
        vendor_fstab = None,
        vendor_bootconfig = None,
        vendor_boot_kolist = None,
        vendor_boot_blocklist = None,
        recovery_kolist = None,
        vendor_dlkm_kolist = None,
        vendor_dlkm_blocklist = None,
        system_dlkm_blocklist = None,
        kmi_symbol_list = None,
        **kwargs):
    """
    project_name: e.g., "o3_udp", "o3_udp_cdc"
    variant_name: e.g., "eng", "user", "factory", "slt", "kasan"
    kernel_vendor_cmdline: list of strings, e.g., ["log_buf_len=1M", "firmware_class.path=..."]
    vendor_bootconfig: list of strings, e.g., ["androidboot.boot_device_root=super", ...]
    vendor_boot_kolist: list of file labels, e.g., ["//path:file1", "//path:file2"]
    vendor_boot_blocklist: list of file labels
    recovery_kolist: list of file labels
    vendor_dlkm_kolist: list of file labels
    vendor_dlkm_blocklist: list of file labels
    system_dlkm_blocklist: list of file labels

    All list parameters are automatically merged using create_file.
    """
    name_suffix = "_" + variant_name

    # Handle file lists - always use create_file for lists
    create_file(
        name = "vendor_boot_kolist_merged" + name_suffix,
        out = "vendor_boot_kolist{}.txt".format(name_suffix),
        srcs = vendor_boot_kolist,
    )
    vendor_boot_kolist = ":vendor_boot_kolist_merged" + name_suffix

    create_file(
        name = "vendor_boot_blocklist_merged" + name_suffix,
        out = "vendor_boot_blocklist{}.txt".format(name_suffix),
        srcs = vendor_boot_blocklist,
    )
    vendor_boot_blocklist = ":vendor_boot_blocklist_merged" + name_suffix

    create_file(
        name = "recovery_kolist_merged" + name_suffix,
        out = "recovery_kolist{}.txt".format(name_suffix),
        srcs = recovery_kolist,
    )
    recovery_kolist = ":recovery_kolist_merged" + name_suffix

    # Create modules.blocklist from vendor_boot_blocklist
    copy_file(
        name = "modules_blocklist" + name_suffix,
        out = "{}/modules.blocklist".format(variant_name),
        src = vendor_boot_blocklist,
    )

    create_file(
        name = "vendor_dlkm_kolist_merged" + name_suffix,
        out = "vendor_dlkm_kolist{}.txt".format(name_suffix),
        srcs = vendor_dlkm_kolist,
    )
    vendor_dlkm_kolist = ":vendor_dlkm_kolist_merged" + name_suffix

    create_file(
        name = "vendor_dlkm_blocklist_merged" + name_suffix,
        out = "vendor_dlkm_blocklist{}.txt".format(name_suffix),
        srcs = vendor_dlkm_blocklist,
    )
    vendor_dlkm_blocklist = ":vendor_dlkm_blocklist_merged" + name_suffix

    create_file(
        name = "system_dlkm_blocklist_merged" + name_suffix,
        out = "system_dlkm_blocklist{}.txt".format(name_suffix),
        srcs = system_dlkm_blocklist,
    )
    system_dlkm_blocklist = ":system_dlkm_blocklist_merged" + name_suffix

    # Handle kernel_vendor_cmdline - save raw list first, then use shell.quote for safety
    raw_kernel_vendor_cmdline = kernel_vendor_cmdline
    kernel_vendor_cmdline = shell.quote(" ".join(kernel_vendor_cmdline))

    # Write cmdline.txt
    write_file(
        name = "cmdline_txt" + name_suffix,
        out = "{}/cmdline.txt".format(variant_name),
        content = [" ".join(raw_kernel_vendor_cmdline)],
    )

    # eng
    base_kernel = None
    outs = _GKI_OUTS
    module_implicit_outs = get_gki_modules_list("arm64") + get_kunit_modules_list("arm64")
    implicit_outs = [
        "scripts/sign-file",
        "certs/signing_key.pem",
        "certs/signing_key.x509",
    ]

    if variant_name == "user":
        base_kernel = select({
            Label("//build/kernel/kleaf:page_size_4k"): "//common:kernel_aarch64",
            Label("//build/kernel/kleaf:page_size_16k"): "//common:kernel_aarch64_16k",
            Label("//build/kernel/kleaf:page_size_64k"): "//common:kernel_aarch64_64k",
            "//conditions:default": "//common:kernel_aarch64",
        })
        outs = None
        module_implicit_outs = None
        implicit_outs = None

    kcflags = list(COMMON_KCFLAGS)
    if variant_name == "factory":
        kcflags.append("-DCONFIG_FACTORY_BUILD")
    if variant_name == "slt":
        kcflags.append("-DCONFIG_XR_VERSION_SLT")

    if gki_modules:
        # Debug: print extra GKI modules
        print("[DEBUG] Extra GKI modules for {}{}: {}".format(project_name, name_suffix, gki_modules))

    kernel_build(
        name = "kernel" + name_suffix,
        srcs = ["//common:kernel_aarch64_sources"],
        outs = outs,
        base_kernel = base_kernel,
        check_defconfig = "match",
        ddk_module_headers = ["//common:all_headers"],
        defconfig = "//common:arch/arm64/configs/gki_defconfig",
        keep_dot_config = True,
        make_goals = _GKI_AARCH64_MAKE_GOALS,
        makefile = "//common:Makefile",
        module_outs = gki_modules or [],
        module_implicit_outs = module_implicit_outs,
        implicit_outs = implicit_outs,
        post_defconfig_fragments = [
            "//build/kernel/kleaf/impl/defconfig:signing_modules_disabled",
        ] + defconfig_fragments,
        strip_modules = True,
        visibility = ["//visibility:public"],
        build_config = build_config,
        collect_unstripped_modules = True,
        kcflags = kcflags,
        kmi_symbol_list = kmi_symbol_list or "//common:gki/aarch64/symbols/xring",
        **kwargs
    )

    kernel_abi(
        name = "kernel_abi" + name_suffix,
        kernel_build = ":kernel" + name_suffix,
        kernel_modules = [":all_external_modules" + name_suffix],
        kmi_symbol_list_add_only = True,
        module_grouping = False,
    )

    # --- External Modules ---
    kernel_module_group(
        name = "all_external_modules" + name_suffix,
        srcs = get_project_drivers(project_name, ddk_modules_list, suffix = name_suffix),
    )

    # 4. Modules Install
    kernel_modules_install(
        name = "kernel_modules_install" + name_suffix,
        kernel_modules = [
            ":all_external_modules" + name_suffix,
        ],
    )

    kernel_unstripped_modules_archive(
        name = "unstripped_modules_archive" + name_suffix,
        kernel_build = ":kernel" + name_suffix,
        kernel_modules = [
            ":all_external_modules" + name_suffix,
        ],
    )

    # 5. Compile Commands
    if variant_name == "eng":
        kernel_compile_commands(
            name = "compile_commands",
            kernel_build = ":kernel" + name_suffix,
            visibility = ["//visibility:public"],
        )

    # 6. System DLKM
    system_dlkm_image(
        name = "system_dlkm_image" + name_suffix,
        kernel_modules_install = ":kernel_modules_install" + name_suffix,
        base = "//common:kernel_aarch64_system_dlkm_image" if base_kernel else None,
        modules_list = "//common:gki/aarch64/system_dlkm_modules",
        modules_blocklist = system_dlkm_blocklist,
    )

    initramfs(
        name = "vendor_boot_initramfs" + name_suffix,
        kernel_modules_install = ":kernel_modules_install" + name_suffix,
        modules_list = vendor_boot_kolist,
        modules_blocklist = vendor_boot_blocklist,
        modules_recovery_list = recovery_kolist,
        ramdisk_compression = "lz4",
    )

    # 7. Vendor Boot

    vendor_boot_image(
        name = "vendor_boot_image" + name_suffix,
        outs = [
            "ramdisk.lz4",
            "vendor_boot.img",
        ],
        initramfs = ":vendor_boot_initramfs" + name_suffix,
        kernel_build = ":kernel" + name_suffix,
        dtb_image = "//xring-dts/xring_o3:dtb_image",
        unpack_ramdisk = True,
        vendor_boot_name = "vendor_boot",
        ramdisk_compression = "lz4",
        header_version = 4,
        kernel_vendor_cmdline = kernel_vendor_cmdline,
        vendor_bootconfig = vendor_bootconfig,
        vendor_fstab = vendor_fstab,
    )

    # 8. Vendor DLKM
    vendor_dlkm_image(
        name = "vendor_dlkm_image" + name_suffix,
        kernel_modules_install = ":kernel_modules_install" + name_suffix,
        vendor_boot_modules_load = ":vendor_boot_initramfs" + name_suffix,
        modules_list = vendor_dlkm_kolist,
        modules_blocklist = vendor_dlkm_blocklist,
        archive = True,
        dedup_dlkm_modules = True,
        base_system_dlkm_image = ":system_dlkm_image" + name_suffix,
    )

    # 9. Boot Image
    boot_image(
        name = "boot_image" + name_suffix,
        outs = ["boot.img"],
        kernel_binary = ":kernel" + name_suffix + "/Image",
        kernel_build = ":kernel" + name_suffix,
        header_version = 4,
    )

    # 10. Dist Files
    dist_files_srcs = [
        ":kernel" + name_suffix,
        ":kernel_modules_install" + name_suffix,
        ":vendor_boot_initramfs" + name_suffix,
        ":vendor_boot_image" + name_suffix,
        ":vendor_dlkm_image" + name_suffix,
        ":modules_blocklist" + name_suffix,
        ":system_dlkm_image" + name_suffix,
        ":cmdline_txt" + name_suffix,
        ":unstripped_modules_archive" + name_suffix,
        "//xring-dts/xring_o3:all_images",
    ]

    if variant_name == "user":
        dist_files_srcs += [
            "//common:kernel_aarch64",
            "//common:kernel_aarch64_headers",
            "//common:kernel_aarch64_kmi_symbol_list",
            "//common:kernel_aarch64_raw_kmi_symbol_list",
            "//common:kernel_aarch64_gki_artifacts",
        ]
    else:
        dist_files_srcs += [
            ":boot_image" + name_suffix,
        ]

    # 11. Packaging (Dist)
    pkg_files(
        name = "dist_files" + name_suffix,
        srcs = dist_files_srcs,
        strip_prefix = strip_prefix.files_only(),
        visibility = ["//visibility:private"],
    )

    pkg_install(
        name = "dist_" + variant_name,
        srcs = [":dist_files" + name_suffix],
        destdir = "out/{}/dist_{}".format(project_name, variant_name),
    )
