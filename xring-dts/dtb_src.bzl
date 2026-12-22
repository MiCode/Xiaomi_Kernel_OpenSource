def get_dtbo_list(
    soc_type = None,
):
    if soc_type == None:
        return []

    return DTB_LIST[soc_type]["dtbo_list"]

def get_dtb_list(
    soc_type = None,
):
    if soc_type == None:
        return []

    return DTB_LIST[soc_type]["dtb_list"]

O3_DTBS = [
    "soc/xring_o3_basic.dtb",
]

O3_DTBOS = [
    # udp dtbo
    "overlay/udp/udp_phone/xring_o3_udp_phone_overlay.dtbo",
    "overlay/udp/udp_pad/xring_o3_udp_pad_overlay.dtbo",

    # product dtbo
    "overlay/product/phone/phone_q18/xring_o3_q18_phone_overlay.dtbo",
    "overlay/product/pad/pad_q81a/xring_o3_q81a_pad_overlay.dtbo",
    "overlay/product/phone/phone_q1/xring_o3_q1_phone_overlay.dtbo",
]

DTB_LIST = {
    "o3": {
        "dtb_list": O3_DTBS,
        "dtbo_list": O3_DTBOS,
    },
}
