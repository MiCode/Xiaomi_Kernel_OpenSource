load(":drivers/ntn/p1/modules.bzl", register_p1 = "register_modules")

def register_modules(registry):
    register_p1(registry)
