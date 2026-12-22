load(":fingerprint_modules.bzl", "fingerprint_driver_modules")
load(":fingerprint_modules_build.bzl", "define_target_variant_modules")
load(":target_variants.bzl", "get_all_la_variants", "get_all_le_variants", "get_all_device_variants")
load(":build/art.bzl", "define_art")
load(":build/madrid.bzl", "define_madrid")
load(":build/venice.bzl", "define_venice")
load(":build/hongkong.bzl", "define_hongkong")
load(":build/popsicle.bzl", "define_popsicle")
load(":build/canoe.bzl", "define_canoe")


def define_fingerprint_target():
    for (t, v) in get_all_la_variants() + get_all_le_variants() + get_all_device_variants():
        if t == "madrid":
            define_madrid(t, v)
        elif t == "venice":
            define_venice(t, v)
        elif t == "hongkong":
            define_hongkong(t, v)
        elif t == "art":
            define_art("art", v)
        elif t == "popsicle":
            define_popsicle(t, v)
        elif t == "canoe":
            define_canoe("canoe", v)

