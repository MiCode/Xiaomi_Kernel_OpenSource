load(":fingerprint_modules.bzl", "fingerprint_driver_modules")
load(":fingerprint_modules_build.bzl", "define_target_variant_modules")

def define_popsicle(d,v):
    #for user version
    module_config_options_perf = {
        "mi_fp": [

        ],
    }
    #for userdebug version
    module_config_options_consolidate = {
        "mi_fp": [
            
        ],
    }

    if v == "consolidate":
        module_config_options = module_config_options_consolidate
    else:
        module_config_options = module_config_options_perf
    define_target_variant_modules(
        target = "canoe",
        device = d,
        variant = v,
        registry = fingerprint_driver_modules,
        modules = [
            "mi_fp",
        ],
        module_config_options = module_config_options,
)