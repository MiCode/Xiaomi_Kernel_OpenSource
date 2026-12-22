load(":fingerprint_modules.bzl", "fingerprint_driver_modules")
load(":fingerprint_modules_build.bzl", "define_target_variant_modules")

# this is default list of xiaom fingerprint modules for SM8850
def define_art(d,v):
    module_config_options = {

    }
    define_target_variant_modules(
        target = "art",
        device = d,
        variant = v,
        registry = fingerprint_driver_modules,
        modules = [
            "mi_fp",
        ],
        module_config_options = module_config_options,
)