load("@bazel_skylib//rules:common_settings.bzl", "string_flag")

package(default_visibility = ["//visibility:public"])

# Platform selection flag for O1/O3 platform specific source files
string_flag(
    name = "platform",
    build_setting_default = "o3",
    values = ["o1", "o3"],
    visibility = ["//visibility:public"],
)

# Config settings for O1 platform
config_setting(
    name = "platform_o1",
    flag_values = {
        "//xring/kleaf:platform": "o1",
    },
)

# Config settings for O3 platform
config_setting(
    name = "platform_o3",
    flag_values = {
        "//xring/kleaf:platform": "o3",
    },
)
