# Importing to finegrprint module entry api from fingerprintmodules_build.bzl to define module entried for fingerprint drivers
load(":fingerprint_modules_build.bzl", "fingerprint_module_entry")

# Importing the fingerprint driver headers defined in BUILD.bazel
fingerprint_driver_modules = fingerprint_module_entry([":fingerprint_drivers_headers"])

#Including the headers in the modules to be declared
module_entry = fingerprint_driver_modules.register


#--------------- FINGERPRINT-DRIVERS MODULES ------------------

#define ddk_module() for mi_fp
module_entry(
    name = "mi_fp",
    srcs = [
            "fp_driver.c",
            "fp_input.c",
            "fp_netlink.c",
            "fp_platform.c",
    ],
    deps = [
        # Do nothing
    ],
    copts = [
        # Do nothing
    ]
)
