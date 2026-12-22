#!/bin/bash

set -e
source ./xring-utils/scripts/para_process.sh
DTC_VERSION="1.6"
LOCAL_PATH=$(pwd)
build_type=""

# DTS Warning intercept
DTC_FLAGS_ERR="-Ereg_format \
               -Eranges_format \
               -Epci_bridge \
               -Espi_bus_bridge \
               -Eunit_address_format \
               -Eavoid_default_addr_size \
               -Echosen_node_stdout_path \
               -Eduplicate_label \
               -Egpios_property \
               -Einterrupt_provider \
               -Egraph_nodes \
               -Egraph_child_address \
               -Egraph_port \
               -Egraph_endpoint \
               -Ei2c_bus_bridge \
               -Edma_ranges_format \
               -Eclocks_property \
               -Ecooling_device_property \
               -Edmas_property \
               -Ehwlocks_property \
               -Einterrupts_extended_property \
               -Eio_channels_property \
               -Eiommus_property \
               -Emboxes_property \
               -Emsi_parent_property \
               -Emux_controls_property \
               -Ephys_property \
               -Epower_domains_property \
               -Epwms_property \
               -Eresets_property \
               -Esound_dai_property \
               -Ethermal_sensors_property \
               -Ealias_paths"

# DTS Warning not care
export DTC_FLAGS="${DTC_FLAGS_ERR} -Wno-pci_device_bus_num \
                  -Wno-pci_device_reg \
                  -Wno-i2c_bus_reg \
                  -Wno-spi_bus_reg \
                  -Wno-simple_bus_reg \
                  -Wno-unit_address_vs_reg \
                  -Wno-deprecated_gpio_property \
                  -Wno-interrupts_property \
                  -Wno-avoid_unnecessary_addr_size \
                  -Wno-unique_unit_address"

# help function, it display the usage of this script.
help() {
cat << EOF
    usage:
        `basename $0` <option>

        options:
           -h/--help                     display this help info
           -j[<num>]                     specify the number of parallel jobs when build the target, the number after -j should be greater than 0
           modules list file path         kernel modules list file represented by absolute path


    an example to build the whole system with maximum parallel jobs as below:
        `basename $0` -j


EOF

exit;
}

apply_gki_patchs()
{
    if [ "$BUILD_VARIANT" == "factory" ]; then
        cp -rf ${GKI_PATCHS_PATH}/*.patch ${GKI_COMMON_PATH}/
        gki_patchs=$(ls ${GKI_COMMON_PATH}/*.patch)

        # cd to gki common
        cd ${GKI_COMMON_PATH}
        for patch in ${gki_patchs[@]}
        do
            # Clean dirty files
            git clean -d -f
            # Clean dirty commit
            git reset --hard $(git rev-parse --abbrev-ref --symbolic-full-name @{u})
            git am --whitespace=fix ${patch}
        done
        # cd back from gki common
        cd -
    fi
}

# Offline fdt overlay apply check
fdt_overlay_apply_check()
{
    # Check the dtc version
    cur_dtc_version=$($DTC -v)
    cur_dtc_version=$(echo "$cur_dtc_version" | awk -F'[ :-]' '{print $4}')
    echo "cur_dtc_version=$cur_dtc_version"
    if [[ $cur_dtc_version < $DTC_VERSION ]]; then
        echo -e "\033[31mError: the dtc version must >= 1.6.0!!!\033[0m"
        exit 1
    fi

    # Kernel fdt overlay apply check
    dtbo_files=$(ls ${KERNEL_DIST_PATH}/*.dtbo)

    for file in ${dtbo_files[@]}
    do
        echo "ufdt_apply_overlay ${KERNEL_DIST_PATH}/*basic.dtb ${file} ${KERNEL_DIST_PATH}/${file##*/}.tmp"
        ufdt_apply_overlay ${KERNEL_DIST_PATH}/*basic.dtb ${file} ${KERNEL_DIST_PATH}/${file##*/}.tmp || exit 1
        ${DTC} ${DTC_FLAGS} -s -O dts -o ${KERNEL_DIST_PATH}/${file##*/}.dts ${KERNEL_DIST_PATH}/${file##*/}.tmp || exit 1
    done

    # Security fdt overlay apply check
    dtbo_files=$(find ${KERNEL_DIST_PATH}/security/ -name "*.dtbo")

    for file in ${dtbo_files[@]}
    do
        echo "ufdt_apply_overlay ${KERNEL_DIST_PATH}/security/*basic.dtb ${file} ${KERNEL_DIST_PATH}/${file##*/}.tmp"
        ufdt_apply_overlay ${KERNEL_DIST_PATH}/security/*basic.dtb ${file} ${KERNEL_DIST_PATH}/${file##*/}.tmp || exit 1
        ${DTC} ${DTC_FLAGS} -s -O dts -o ${KERNEL_DIST_PATH}/${file##*/}.dts ${KERNEL_DIST_PATH}/${file##*/}.tmp || exit 1
    done
}

# handle special args, now it is used to handle the option for make parallel jobs option(-j).
# the number after "-j" is the jobs in parallel, if no number after -j, use the max jobs in parallel.
# kernel now can't be controlled from this script, so by default use the max jobs in parallel to compile.
handle_special_arg()
{
    # options other than -j are all illegal
    local jobs;
    if [ ${1:0:2} = "-j" ]; then
        jobs=${1:2};
        if [ -z ${jobs} ]; then                                                # just -j option provided
            if [ "$KERNEL_VERSION" == "5" ];then
                parallel_option="-j";
            else
                parallel_option="--jobs=1"
            fi
        else
            if [[ ${jobs} =~ ^[0-9]+$ ]] && [ ${jobs} -gt 0 ]; then           # integer bigger than 0 after -j
                if [ "$KERNEL_VERSION" == "5" ];then
                    parallel_option="-j${jobs}";
                else
                    parallel_option="--jobs=${jobs}"
                fi

            else
                echo invalid -j parameter;
                exit;
            fi
        fi
    else
        if [ -f ${arg} ];then \
            list=`cat ${arg}`
        else
            echo Unknown option: ${1};
            help;
        fi
    fi
}

# function_name : clear_cache
# function description:
#      clear copy header file and build_utils.sh
clear_cache() {
    rm -r ${XRING_MODULES_PATH}/include/dt-bindings/xring/common
    rm -r ${XRING_MODULES_PATH}/include/dt-bindings/xring/platform-specific
    rm -f ${FSTAB_COPY_PATH}/fstab.*
    if [ "$KERNEL_VERSION" == "6" ];then
        rm ${BUILD_KERNEL_PATH}/build_utils.sh
        mv ${BUILD_KERNEL_PATH}/build_utils.sh.bak ${BUILD_KERNEL_PATH}/build_utils.sh
    fi
}

# function_name : gki_common_repo_clear
# function description:
#      check kernel image version
check_kernel_image_version() {
    local version=$(strings ${KERNEL_DIST_PATH}/vmlinux | grep -m 1 "Linux version")
    echo "${version}"

    local is_dirty=$(echo "${version}" | grep -o "dirty")
    if [ "${is_dirty}" == "dirty" ]; then
        echo -e "\033[31m*********************************************\033[0m"
        echo -e "\033[31m******The kernel build version is dirty******\033[0m"
        echo -e "\033[31m*********************************************\033[0m"
    fi
}

# function_name : link_header_file
# function description:
#      copy platform/<common/o1> to xring-modules/include
link_header_file() {
    if [ -d "${XRING_MODULES_PATH}/include/dt-bindings/xring/platform-specific" ]; then
        rm -r ${XRING_MODULES_PATH}/include/dt-bindings/xring/platform-specific
    fi

    if [ -d "${XRING_MODULES_PATH}/include/dt-bindings/xring/common" ]; then
        rm -r ${XRING_MODULES_PATH}/include/dt-bindings/xring/common
    fi

    ln -s -f ${LOCAL_PATH}/../platform/${TARGET_PLATFORM} ${XRING_MODULES_PATH}/include/dt-bindings/xring/platform-specific || exit 1
    ln -s -f ${LOCAL_PATH}/../platform/common ${XRING_MODULES_PATH}/include/dt-bindings/xring  || exit 1
}

# function_name : sign_dtb_img
sign_dtb_img() {
    in_dtb=$1
    out_dtb=$2
    cd ${SIGN_TOOLS_PATH}
    ./cert_request.sh image=${in_dtb} sub_image0=${in_dtb} sub_image0_path=${KERNEL_DIST_PATH}/${in_dtb} \
            product_type=${product_type} device_name=${DEVICE_NAME} platform=${TARGET_PLATFORM} build_variant=${BUILD_VARIANT} \
            image_type=${IMG_TYPE} output_path=${KERNEL_DIST_PATH}
    mv ${KERNEL_DIST_PATH}/sec_sdtb.img ${KERNEL_DIST_PATH}/${out_dtb}
    if [ $? -ne 0 ]; then
        echo "Error: Renaming sec_sdtb.img to sec_dtb.img failed"
        cd ${LOCAL_PATH}
        exit 1
    fi
    cd ${LOCAL_PATH}
}


# function_name : create_pack_dtb_img
# function description:
#      build security_dtb.dtb, pack dtbo.img & security_dtb.img
create_pack_dtb_img(){
    echo "Building  dtbo ..."
    cp ${XRING_CONFIG_PATH}/${SOC_NAME}/dtboimg.cfg ${KERNEL_DIST_PATH}/dtboimg.cfg
    sed -i "s/\${BRANCH}/$BRANCH/g" ${KERNEL_DIST_PATH}/dtboimg.cfg
    ${MKDTIMG} cfg_create ${KERNEL_DIST_PATH}/dtbo.img ${KERNEL_DIST_PATH}/dtboimg.cfg

    echo "Building Security dtb ..."
    cp ${XRING_CONFIG_PATH}/${SOC_NAME}/security_dtbimg.cfg ${KERNEL_DIST_PATH}/security_dtbimg.cfg
    mkdir -p ${KERNEL_DIST_PATH}/security
    sec_dtb_files=$(find ${KERNEL_DIST_PATH} -maxdepth 1 -type f -name "*security*.dtb" -o -name "*security*.dtbo")
    for file in ${sec_dtb_files[@]}
    do
        mv $file ${KERNEL_DIST_PATH}/security/
    done
    sed -i "s/\${BRANCH}/$BRANCH/g" ${KERNEL_DIST_PATH}/security_dtbimg.cfg
    ${MKDTIMG} cfg_create ${KERNEL_DIST_PATH}/sdtb.img ${KERNEL_DIST_PATH}/security_dtbimg.cfg

    # Sign the dtb img
    sign_dtb_img sdtb.img sec_dtb.img
}

# function_name : build_kernel
build_kernel() {
    SOC_NAME=$(echo $TARGET_PLATFORM | awk -F"_" '{print $NF}')
    echo "SOC_NAME=${SOC_NAME}"
    PRODUCT_TYPE=${TARGET_PRODUCT#${TARGET_PLATFORM}_}
    echo "PRODUCT_TYPE=${PRODUCT_TYPE}"

    # step 1: copy platform/<common/o1> to xring-modules/include
    link_header_file

    # apply gki patchs for factory
    apply_gki_patchs

    if [ "$LTO_TYPE" = "full" -o "$LTO_TYPE" = "thin" ]; then
        LTO_FLAGS="--lto=${LTO_TYPE}"
    else
        LTO_FLAGS="--lto=none --nokmi_symbol_list_strict_mode --notrim --nokmi_symbol_list_violations_check"
    fi

    # kernel6.12 force lto=none to avoid rust_binder.ko error
    if [ "$KERNEL_PATCHLEVEL" == "12" ]; then
        LTO_FLAGS="--lto=none --nokmi_symbol_list_strict_mode --notrim --nokmi_symbol_list_violations_check"
        echo "kernel6.12 force LTO_FLAGS to $LTO_FLAGS"
    fi
    echo "LTO_FLAGS=${LTO_FLAGS}"

    # copy fstab and determining if it's a product
    FSTAB_SOURCE_PATH=${LOCAL_PATH}/../../../device/xring/${TARGET_PLATFORM}/${TARGET_PRODUCT}/config/fstab.${TARGET_PRODUCT}
    FSTAB_COPY_PATH=$XRING_CONFIG_PATH/fstab.${TARGET_PRODUCT}
    if [[ $DEVICE_NAME == "udp" ]]; then
        if [ "${SOC_NAME}" = "o1" ]; then
            FSTAB_SOURCE_PATH=${LOCAL_PATH}/../../../device/xring/${TARGET_PLATFORM}/${TARGET_PRODUCT}/config/fstab.O1_${PRODUCT_TYPE}
            FSTAB_COPY_PATH=$XRING_CONFIG_PATH/fstab.O1_${PRODUCT_TYPE}
        fi
    else
        if [[ "${SOC_NAME}" == "o1" ]]; then
            FSTAB_SOURCE_PATH=${LOCAL_PATH}/../../../device/xiaomi/mivendor/config/fstab.${SOC_NAME^^}_asic
            FSTAB_COPY_PATH=${XRING_CONFIG_PATH}/xiaomi/${DEVICE_NAME}
        else
            if [[ $PRODUCT_TYPE == "asic_cdc" ]]; then
                FSTAB_SOURCE_PATH=${LOCAL_PATH}/../../../device/xiaomi/mivendor/mivendor_${SOC_NAME}_auto/config/fstab.${TARGET_PRODUCT}
            else
                FSTAB_SOURCE_PATH=${LOCAL_PATH}/../../../device/xiaomi/mivendor/mivendor_${SOC_NAME}/config/fstab.${TARGET_PRODUCT}
            fi
            FSTAB_COPY_PATH=${XRING_CONFIG_PATH}/xiaomi/${DEVICE_NAME}/fstab.${TARGET_PRODUCT}
        fi
        ODM_FLAGS="ANDROID_VERSION=${ANDROID_VERSION},BUILD_NUMBER=${BUILD_NUMBER},BUILD_VARIANT=${BUILD_VARIANT}"
        PRODUCT_FLAGS="--action_env=ODM_FLAGS="$ODM_FLAGS""
    fi
    rm -f ${FSTAB_COPY_PATH}/fstab.* || exit 0
    cp $FSTAB_SOURCE_PATH $FSTAB_COPY_PATH || exit 1

    # set build's target
    echo "determine_build_target call"
    echo "platform=$TARGET_PLATFORM"
    echo "product_type=$PRODUCT_TYPE"
    echo "device_name=$DEVICE_NAME"
    echo "img_type=$IMG_TYPE"
    echo "build_variant=$BUILD_VARIANT"

    build_target=$(determine_build_target $TARGET_PLATFORM $PRODUCT_TYPE $DEVICE_NAME $IMG_TYPE $BUILD_VARIANT)

    if [ $? -eq 0 ]; then
        echo "Build Target: $build_target"
    else
        echo "determine_build_target call failed!!!"
    fi

    mv ${BUILD_KERNEL_PATH}/build_utils.sh ${BUILD_KERNEL_PATH}/build_utils.sh.bak
    cp -f ${XRING_UTILS_PATH}/scripts/build_utils.sh.6${KERNEL_PATCHLEVEL} ${BUILD_KERNEL_PATH}/build_utils.sh

    if [ "${INCREMENTAL_COMPILE}" == "1" ]; then
        echo "alreday set config local: --config=local"
        set_config_local="--config=local"
    fi
    set_config_local="${set_config_local} --config=stamp"
    DEFCONFIG_FRAGMENT=""
    if [ "$build_type" = "dtbs" ]; then
        # dtb
        if [ "$BUILD_VARIANT" = "eng" ];then
            sed -i 's/\/\/#define CONFIG_XRING_DEBUG/#define CONFIG_XRING_DEBUG/g' ${LOCAL_PATH}/xring-modules/include/dt-bindings/xring/xring_dt_debug.h
        fi
        tools/bazel run ${set_config_local} --lto=none $parallel_option //xring-dts:${dtb_target}_dist --action_env=DTC_FLAGS="$DTC_FLAGS"
        if [ "$BUILD_VARIANT" = "eng" ];then
            sed -i 's/#define CONFIG_XRING_DEBUG/\/\/#define CONFIG_XRING_DEBUG/g' ${LOCAL_PATH}/xring-modules/include/dt-bindings/xring/xring_dt_debug.h
        fi
    elif [ "$build_type" = "kernel" ]; then
        if [ "$BUILD_VARIANT" = "menuconfig" ]; then
            # menuconfig
            echo "begin bazel menuconfig"
            tools/bazel run $parallel_option //xring-modules:${build_target} --action_env=TARGET_PRODUCT=$TARGET_PRODUCT --action_env=DEVICE_NAME=$DEVICE_NAME -- menuconfig
        elif [ "$BUILD_VARIANT" = "update" ]; then
            # update symbol list
            echo "begin bazel update symbol list"
            tools/bazel run --lto=full $parallel_option //xring-modules:${build_target} ${PRODUCT_FLAGS} \
                --action_env=TARGET_PRODUCT=$TARGET_PRODUCT --action_env=DEVICE_NAME=$DEVICE_NAME --action_env=DTC_FLAGS="$DTC_FLAGS"
        elif [ "$BUILD_VARIANT" = "user" ]; then
            # user
            tools/bazel run ${set_config_local} ${LTO_FLAGS} $parallel_option //xring-modules:${build_target} ${PRODUCT_FLAGS} \
                --action_env=TARGET_PRODUCT=$TARGET_PRODUCT --action_env=DEVICE_NAME=$DEVICE_NAME --action_env=DTC_FLAGS="$DTC_FLAGS"
        elif [[ "$BUILD_VARIANT" =~ ^(san|kasan)$ ]] || [[ "$IMG_TYPE"  =~ ^(san|kasan)$ ]]; then
            # kasan
            if [ "$IMG_TYPE" = "fuzz" ]; then
                echo "------------build fuzz------------------"
                DEFCONFIG_FRAGMENT="--defconfig_fragment=xring-configs:xring_fuzz_defconfig"
            fi
            sed -i 's/\/\/#define CONFIG_XRING_DEBUG/#define CONFIG_XRING_DEBUG/g' ${LOCAL_PATH}/xring-modules/include/dt-bindings/xring/xring_dt_debug.h
            tools/bazel run ${set_config_local} $parallel_option ${LTO_FLAGS} ${DEFCONFIG_FRAGMENT} //xring-modules:${build_target} ${PRODUCT_FLAGS} \
                --action_env=TARGET_PRODUCT=$TARGET_PRODUCT --action_env=DEVICE_NAME=$DEVICE_NAME --action_env=DTC_FLAGS="$DTC_FLAGS"
            sed -i 's/#define CONFIG_XRING_DEBUG/\/\/#define CONFIG_XRING_DEBUG/g' ${LOCAL_PATH}/xring-modules/include/dt-bindings/xring/xring_dt_debug.h
        else
            # eng/ate/slt
            if [ "$BUILD_VARIANT" = "ate" ] || [ "$IMG_TYPE" = "ate" ];then
                echo "------------build ate------------------"
                DEFCONFIG_FRAGMENT="--defconfig_fragment=xring-configs:xring_ate_defconfig"
            elif [ "$BUILD_VARIANT" = "slt" ] || [ "$IMG_TYPE" = "slt" ]; then
                echo "------------build slt------------------"
            elif [ "$BUILD_VARIANT" = "factory" ]; then
                echo "------------build factory------------------"
            else
                echo "------------build eng------------------"
            fi
            sed -i 's/\/\/#define CONFIG_XRING_DEBUG/#define CONFIG_XRING_DEBUG/g' ${LOCAL_PATH}/xring-modules/include/dt-bindings/xring/xring_dt_debug.h
            tools/bazel run ${set_config_local} $parallel_option ${LTO_FLAGS} ${DEFCONFIG_FRAGMENT} //xring-modules:${build_target} ${PRODUCT_FLAGS} \
                --action_env=TARGET_PRODUCT=$TARGET_PRODUCT --action_env=DEVICE_NAME=$DEVICE_NAME --action_env=DTC_FLAGS="$DTC_FLAGS"
            sed -i 's/#define CONFIG_XRING_DEBUG/\/\/#define CONFIG_XRING_DEBUG/g' ${LOCAL_PATH}/xring-modules/include/dt-bindings/xring/xring_dt_debug.h
        fi
    fi

    if [ "$BUILD_VARIANT" != "menuconfig" ] && [ "$BUILD_VARIANT" != "update" ] || [ "$build_type" = "dtbs" ]; then
        # step4: pack dtbo.img and sec_dtb.img
        create_pack_dtb_img

        # o3 remove vendor_boot-debug.img
        if [ "${SOC_NAME}" = "o1" ]; then
            if [ "$build_type" != "dtbs" ];then
                # pack vendor_boot-debug.img
                cp -f ${KERNEL_DIST_PATH}/vendor_boot.img ${KERNEL_DIST_PATH}/vendor_boot-debug.img
                repack_bootimg --local --dst_bootimg ${KERNEL_DIST_PATH}/vendor_boot-debug.img \
                    --ramdisk_add ${XRING_CONFIG_PATH}/xiaomi/force_debuggable:force_debuggable\
                    --ramdisk_add ${XRING_CONFIG_PATH}/xiaomi/adb_debug.prop:adb_debug.prop \
                    --ramdisk_add ${XRING_CONFIG_PATH}/xiaomi/${ANDROID_VERSION: -1}/userdebug_plat_sepolicy.cil:userdebug_plat_sepolicy.cil
                if [ "${IMG_TYPE}" = "userroot" ]; then
                    cp -f ${KERNEL_DIST_PATH}/vendor_boot-debug.img ${KERNEL_DIST_PATH}/vendor_boot.img
                fi
            fi
        fi
    fi

    # check build kernel verrsion
    check_kernel_image_version

    # step 5: clear copy file
    clear_cache
}

args=( "$@" )
for arg in ${args[*]} ; do
    case ${arg} in
        -h) help;;
        --help) help;;
        dtbs) build_type=dtbs;;
        kernel) build_type=kernel;;
        *) handle_special_arg ${arg};;
    esac
done

build_config_type=${TARGET_PLATFORM}
if [ "$build_type" = "dtbs" ]; then
    build_config_type=${TARGET_PLATFORM}_dtb
fi

if [ "$IMG_TYPE" = "fuzz" ]; then
    BUILD_VARIANT="kasan"
fi

echo "*****Build Kernel with $BUILD_VARIANT*****"

# Default is OGKI
if [ "$TARGET_GKI_TYPE" == "gki" ] || [ "$TARGET_GKI_TYPE" == "gki6.12" ]; then
    target_gki_type=${TARGET_GKI_TYPE}
    set -x
    echo "current build gki_type: ${TARGET_GKI_TYPE}"
    if [ -d ${LOCAL_PATH}/common-gki ]; then
        rm -rf ${LOCAL_PATH}/common
        ln -fs ${LOCAL_PATH}/common-gki ${LOCAL_PATH}/common
    else
        echo "Error: not supported gki build, Please check for it!"
        exit 1
    fi
    set +x
else
    set -x
    echo "current build gki_type: ${TARGET_GKI_TYPE}"
    if [ -d ${LOCAL_PATH}/common-ogki ]; then
        rm -rf ${LOCAL_PATH}/common
        ln -fs ${LOCAL_PATH}/common-ogki ${LOCAL_PATH}/common
    else
        echo "Error: not supported ogki build, Please check for it!"
        exit 1
    fi
    set +x
fi

KERNEL_VERSION=$(grep '^VERSION' common/Makefile | awk '{print $3}')
KERNEL_PATCHLEVEL=$(grep '^PATCHLEVEL' common/Makefile | awk '{print $3}')
echo "KERNEL_VERSION=$KERNEL_VERSION"
echo "KERNEL_PATCHLEVEL=$KERNEL_PATCHLEVEL"
KERNEL_DIR=${LOCAL_PATH}/common
XRING_MODULES_PATH=${LOCAL_PATH}/xring-modules
DTC=${LOCAL_PATH}/prebuilts/kernel-build-tools/linux-x86/bin/dtc
MKDTIMG=prebuilts/kernel-build-tools/linux-x86/bin/mkdtimg
XRING_DTS_PATH=${LOCAL_PATH}/xring-dts
XRING_CONFIG_PATH=${LOCAL_PATH}/xring-configs
XRING_UTILS_PATH=${LOCAL_PATH}/xring-utils
COMMON_TOOLS_PATH=${XRING_UTILS_PATH}/common_tools/bin
BUILD_KERNEL_PATH=${LOCAL_PATH}/build/kernel
SIGN_TOOLS_PATH=${LOCAL_PATH}/../tools/hsm_cert_generator
GKI_COMMON_PATH=${LOCAL_PATH}/common
GKI_PATCHS_PATH=${LOCAL_PATH}/xring-utils/gki_patchs
if [ "$KERNEL_PATCHLEVEL" == "6" ]; then
    BRANCH=android15-6.6
elif [ "$KERNEL_PATCHLEVEL" == "12" ]; then
    BRANCH=android16-6.12
fi

ln -s -f ${XRING_MODULES_PATH}/xring_kernel_single.bzl.6${KERNEL_PATCHLEVEL} ${XRING_MODULES_PATH}/xring_kernel_single.bzl
ln -s -f ${XRING_MODULES_PATH}/modules_list.bzl.6${KERNEL_PATCHLEVEL} ${XRING_MODULES_PATH}/modules_list.bzl
ln -s -f ${XRING_MODULES_PATH}/xring_o1.bzl.6${KERNEL_PATCHLEVEL} ${XRING_MODULES_PATH}/xring_o1.bzl
ln -s -f ${XRING_MODULES_PATH}/xring_o3.bzl.6${KERNEL_PATCHLEVEL} ${XRING_MODULES_PATH}/xring_o3.bzl
ln -s -f ${XRING_MODULES_PATH}/Kbuild.6${KERNEL_PATCHLEVEL} ${XRING_MODULES_PATH}/Kbuild
ln -s -f ${XRING_MODULES_PATH}/drivers/Kbuild.6${KERNEL_PATCHLEVEL} ${XRING_MODULES_PATH}/drivers/Kbuild
ln -s -f ${XRING_MODULES_PATH}/Kconfig.ext.6${KERNEL_PATCHLEVEL} ${XRING_MODULES_PATH}/Kconfig.ext
ln -s -f ${XRING_MODULES_PATH}/drivers/Kconfig.6${KERNEL_PATCHLEVEL} ${XRING_MODULES_PATH}/drivers/Kconfig
ln -s -f ${XRING_CONFIG_PATH}/o1/o1_gki.fragment.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/o1/o1_gki.fragment
ln -s -f ${XRING_CONFIG_PATH}/o3/o3_gki.fragment.common.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/o3/o3_gki.fragment.common
ln -s -f ${XRING_CONFIG_PATH}/o3/o3_gki.fragment.phone_pad.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/o3/o3_gki.fragment.phone_pad
ln -s -f ${XRING_CONFIG_PATH}/o3/o3_gki.fragment.cdc.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/o3/o3_gki.fragment.cdc
ln -s -f ${XRING_CONFIG_PATH}/xiaomi/xiaomi_deconfig.common.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/xiaomi/xiaomi_deconfig.common
ln -s -f ${XRING_CONFIG_PATH}/xiaomi/jinghu/xiaomi_deconfig.jinghu.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/xiaomi/jinghu/xiaomi_deconfig.jinghu
ln -s -f ${XRING_CONFIG_PATH}/xiaomi/dijun/xiaomi_deconfig.dijun.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/xiaomi/dijun/xiaomi_deconfig.dijun
ln -s -f ${XRING_CONFIG_PATH}/xiaomi/violin/xiaomi_deconfig.violin.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/xiaomi/violin/xiaomi_deconfig.violin
ln -s -f ${XRING_CONFIG_PATH}/xiaomi/lhasa/xiaomi_deconfig.lhasa.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/xiaomi/lhasa/xiaomi_deconfig.lhasa
ln -s -f ${XRING_CONFIG_PATH}/xiaomi/yingtian/xiaomi_deconfig.yingtian.6${KERNEL_PATCHLEVEL} ${XRING_CONFIG_PATH}/xiaomi/yingtian/xiaomi_deconfig.yingtian
ln -s -f ${XRING_CONFIG_PATH}/xiaomi/build/modules_list.bzl.6${KERNEL_PATCHLEVEL} ${LOCAL_PATH}/xiaomi-modules/modules_list.bzl

# TODO:  因要兼容6.18 区分这些文件，待 6.18 上线后清理
# 先把 BUILD.ddk 的软链接全部删除，再创建对应软链接
find ${XRING_MODULES_PATH}/ -name "BUILD.bazel" -type l -delete
ln -s -f ${XRING_MODULES_PATH}/BUILD.bazel.612 ${XRING_MODULES_PATH}/BUILD.bazel
ln -s -f ${XRING_DTS_PATH}/xring_o3/BUILD.bazel.612 ${XRING_DTS_PATH}/xring_o3/BUILD.bazel

# wlan
ln -s -f ${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/wlan/core/gen4m/BUILD.bazel.612 \
	${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/wlan/core/gen4m/BUILD.bazel
ln -s -f ${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/wlan/adaptor/BUILD.bazel.612 \
	${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/wlan/adaptor/BUILD.bazel
ln -s -f ${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/connfem/BUILD.bazel.612 \
	${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/connfem/BUILD.bazel
ln -s -f ${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/conninfra/BUILD.bazel.612 \
	${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/conninfra/BUILD.bazel
ln -s -f ${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/bt/linux_v2/BUILD.bazel.612 \
    ${XRING_MODULES_PATH}/drivers/connectivity/mtk/mt6653/bt/linux_v2/BUILD.bazel

KERNEL_DIST_PATH=${LOCAL_PATH}/out/${BRANCH}/dist

export PATH="${COMMON_TOOLS_PATH}:${PATH}"

${LOCAL_PATH}/xring-utils/scripts/secdts_env_gen.sh \
    --build_variant ${BUILD_VARIANT} \
    --product_type ${TARGET_PRODUCT#${TARGET_PLATFORM}_} \
    --target_platform ${TARGET_PLATFORM} \
    --device_name ${DEVICE_NAME}

echo "go to kernel6.6 build entry"
build_kernel

if [ "$?" != "0" ]; then
    clear_cache
    exit 1
fi

# DTB Overlay check
if [ "$BUILD_VARIANT" != "update" ] && [ "$BUILD_VARIANT" != "menuconfig" ]; then
    fdt_overlay_apply_check
fi
