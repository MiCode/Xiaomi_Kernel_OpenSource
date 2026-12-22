def module_suffix(project, variant):
    """
    Generates a suffix for the kernel module name.
    The suffix will be concatenated with a module base name to form the full kernel module name.

    Naming convention: _{project}_{variant}
    Full module name format: <module_name>_<project>_<variant>

    Example:
        project = "o3_udp", variant = "eng" -> suffix = "_o3_udp_eng"
        Full module name example: hello_o3_udp_eng
    """
    return "_{}_{}".format(project, variant)
