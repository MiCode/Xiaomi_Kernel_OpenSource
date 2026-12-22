load("//build/kernel/kleaf:kernel.bzl","ddk_headers", "kernel_module_group")
load("//xring/kleaf:xring_module.bzl", "xring_ddk_module")
load("//xring/kleaf:projects.bzl", "get_projects_and_variants")
load("//xring/kleaf:convention.bzl", "module_suffix")

def xiaomi_module_struct (
    name,
    srcs = None,
    out = None,
    defconfig = None,
    kconfig = None,
    conditional_srcs = None,
    deps = [],
    module_deps = [],
    hdrs = None,
    includes = None,
    linux_includes = None,
    local_defines = None,
    copts = None,
):
    out = out if out != None else name + ".ko"
    return struct(
        name = name,
        srcs = srcs,
        out = out,
        defconfig = defconfig,
        kconfig = kconfig,
        conditional_srcs = conditional_srcs,
        deps = deps,
        module_deps = module_deps,
        hdrs = hdrs,
        includes = includes,
        linux_includes = linux_includes,
        local_defines = local_defines,
        copts = copts,
    )

def depend_xiaomi_ko(name):
    return "{}".format(name)

def xiaomi_ddk_modules(name, modules):

    # Define single kernel module
    for mod in modules:
        xring_ddk_module(
            name = mod.name,
            out = mod.out,
            srcs = mod.srcs,
            defconfig = mod.defconfig,
            kconfig = mod.kconfig,
            conditional_srcs = mod.conditional_srcs,
            deps = mod.deps,
            module_deps = mod.module_deps,
            hdrs = mod.hdrs,
            includes = mod.includes,
            copts = mod.copts if mod.copts else [],
	)

    # Define kernel module list
    for project,variant in get_projects_and_variants():
        target_name = "{}{}".format(name, module_suffix(project, variant))

        all_modules = []
        for mod in modules:
            all_modules.append("{}{}".format(mod.name, module_suffix(project, variant)))

        kernel_module_group(
            name = target_name,
            srcs = all_modules,
        )
