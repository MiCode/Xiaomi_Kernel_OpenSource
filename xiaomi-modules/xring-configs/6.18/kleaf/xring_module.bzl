load("//build/kernel/kleaf:kernel.bzl", "ddk_headers", "ddk_module", "ddk_library")
load("//xring/kleaf:projects.bzl", "get_projects_and_variants")
load("//xring/kleaf:convention.bzl", "module_suffix")

def xring_ddk_module(
        name,  #"helloworld"
        srcs,
        out = None,  # custom ko filename
        copts = [],
        deps = [],  # standard bazel deps (like headers, C libraries)
        module_deps = [],  # modules dependent
        visibility = None,
        **kwargs):
    """
    Create ddk_module for each project in XRING_PROJECTS and each variant in XRING_VARIANTS.

    Generated target naming format: <name>_<project>_<variant>
    Example: helloworld_o3_udp_eng
    """

    if visibility == None:
        visibility = ["//visibility:public"]

    # Double loop explosion: Project x Variant
    for project,variant in get_projects_and_variants():
        # -------------------------------------------------------
        # project = "o3_udp", variant = "eng" -> suffix = "_o3_udp_eng"
        # -------------------------------------------------------
        full_suffix = module_suffix(project, variant)

        variant_specific_deps = []
        for dep in module_deps:
            variant_specific_deps.append(dep + full_suffix)

        all_deps = deps + variant_specific_deps

        # Target name: helloworld_o3_udp_eng
        target_name = "{}{}".format(name, full_suffix)

        # //xring/o3_udp:kernel_eng
        kernel_build_label = "//xring/{}:kernel_{}".format(project, variant)

        # Create filegroup wrapping select() and reference it
        variant_srcs_name = "{}_{}_{}_srcs".format(name, project, variant)
        native.filegroup(
            name = variant_srcs_name,
            srcs = srcs,
        )

        # Use custom out name if provided, otherwise use name
        ko_name = out if out else "{}.ko".format(name)

        ddk_module(
            name = target_name,
            srcs = [":{}".format(variant_srcs_name)],
            out = ko_name,
            kernel_build = kernel_build_label,
            deps = all_deps,
            copts = ["-Werror"] + copts,
            visibility = visibility,
            **kwargs
        )

def xring_ddk_library(
        name,
        srcs,
        copts = [],
        deps = [],
        module_deps = [],
        pkvm_el2 = None,
        **kwargs):

    for project,variant in get_projects_and_variants():
        full_suffix = module_suffix(project, variant)

        variant_specific_deps = []
        for dep in module_deps:
            variant_specific_deps.append(dep + full_suffix)

        all_deps = deps + variant_specific_deps
        target_name = "{}{}".format(name, full_suffix)
        kernel_build_label = "//xring/{}:kernel_{}".format(project, variant)

        variant_srcs_name = "{}_{}_{}_srcs".format(name, project, variant)
        native.filegroup(
            name = variant_srcs_name,
            srcs = srcs,
        )

        ddk_library(
            name = target_name,
            srcs = [":{}".format(variant_srcs_name)],
            kernel_build = kernel_build_label,
            deps = all_deps,
            copts = ["-Werror"] + copts,
            pkvm_el2 = pkvm_el2,
            **kwargs
        )

def get_project_drivers(project_name, drivers_list, suffix = ""):
    labels = []
    for module in drivers_list:
        # "//xring-modules/helloworld:helloworld" + "_o3_udp" + "_eng",
        label = "{}_{}{}".format(module, project_name, suffix)
        labels.append(label)
    return labels
