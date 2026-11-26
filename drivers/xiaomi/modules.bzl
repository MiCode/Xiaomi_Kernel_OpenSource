load(":drivers/xiaomi/kshrink_slabd/modules.bzl", register_kshrink_slabd = "register_modules")
load(":drivers/xiaomi/mi_kernel_monitor/modules.bzl", register_mi_kernel_monitor = "register_modules")
load(":drivers/xiaomi/mi_qmi_trace/modules.bzl", register_mi_qmi_trace = "register_modules")

def register_modules(registry):
    register_kshrink_slabd(registry)
    register_mi_kernel_monitor(registry)
    register_mi_qmi_trace(registry)
