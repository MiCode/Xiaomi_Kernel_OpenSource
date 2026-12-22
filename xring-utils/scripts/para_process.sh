#!/bin/bash

# build_target:xring_o1_{fullboot/uft/}_{eng/kasan/user}
### Usage example
# result=$(determine_build_target "xring_o1" "asic" "udp" "uft" "eng")
# return:
#       0-success
#       1-fail
determine_build_target() {
    # check parameters
    if [ "$#" -ne 5 ]; then
        echo "ERROR: 5 parameters need to be passed in: <platform> <product_type> <device_name> <img_type> <build_variant>" >&2
        exit 1
    fi

    local platform="${1:-"xring_o1"}"
    local product_type="${2:-"asic"}"
    local device_name="${3:-"udp"}"
    local img_type="${4:-"normal"}"
    local build_variant="${5:-"eng"}"
    local build_target=""
    local defconfig_fragment=""

    local prefix=$platform

    # generate build_taget according to product_type
    case ${product_type} in
        emu)
            build_target=${prefix}_miniboot
            ;;
        asic|fpga)
            case ${device_name} in
                udp)
                    build_target=${prefix}_fullboot
                    ;;
                dijun|jinghu|violin|lhasa|yingtian)
                    build_target=${prefix}_${device_name}
                    ;;
                *)
                    echo "ERROR: unsupport device_name: ${device_name}" >&2
                    exit 1
                    ;;
            esac
            ;;
        asic_cdc|fpga_cdc)
            case ${device_name} in
                udp)
                    build_target=${prefix}_fullboot_cdc
                    ;;
                *)
                    echo "ERROR: unsupport device_name: ${device_name}" >&2
                    exit 1
                ;;
            esac
            ;;
        *)
            echo "ERROR: unsupport product_type: ${product_type}" >&2
            exit 1
            ;;
    esac
    # override build_target accroding to: img_type）
    case $img_type in
        uft)
            build_target="${prefix}_${img_type}"
            ;;
        normal|userroot)
            ;;
        san|asan|kasan|hwasan|fuzz)
            build_target="${build_target}_kasan_dist"
            ;;
        slt|cpprobe)
            build_target="${build_target}_${img_type}_dist"
            ;;
        ate)
            build_target="${build_target}_eng_dist"
            ;;
        *)
            ;;
    esac

    if [ ${img_type} = "uft" ] || [ ${img_type} = "normal" ] || [ ${img_type} = "userroot" ]; then
        case ${build_variant} in
            menuconfig)
                build_target="${build_target}_user_config"
                ;;
            update)
                build_target="${build_target}_user_abi_update_symbol_list"
                ;;
            eng|user|factory)
                build_target="${build_target}_${build_variant}_dist"
                ;;
            *)
                echo "ERROR: unsupport build_variant: ${build_variant}" >&2
                exit 1
                ;;
        esac
    fi

    echo "$build_target"
    exit 0
}
