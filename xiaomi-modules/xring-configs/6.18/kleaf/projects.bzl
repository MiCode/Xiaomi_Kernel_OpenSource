XRING_VARIANTS = [
    "eng",
    "user",
    "factory",
    "slt",
    "kasan",
    "fuzz",
]

XRING_PROJECTS = [
    "o3_udp",
    "o3_yingtian",
    "o3_lhasa",
]

def get_projects_and_variants():
    """
    Generate combinations of projects and variants as list of tuples

    Example: ["project1", "project2"] × ["eng", "user"]
    Output: [("project1", "eng"), ("project1", "user"), ("project2", "eng"), ("project2", "user")]
    """

    return [(project, variant) for project in XRING_PROJECTS for variant in XRING_VARIANTS]
