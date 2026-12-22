#!/bin/bash

# ==============================================================================
# Setup: Error Handling and Logging
# ==============================================================================
set -Eeuo pipefail
trap 'handle_error "${BASH_SOURCE[0]}" ${LINENO} "$BASH_COMMAND" $?' ERR

RED='\033[1;31m'
GREEN='\033[1;32m'
RED='\033[1;31m'
YELLOW='\033[1;33m'
RESET='\033[0m'

log_verbose() { echo "$*"; }
log_info() { echo -e "${GREEN}[INFO] $*${RESET}"; }
log_warn() { echo -e "${YELLOW}[WARN] $*${RESET}"; }
log_err() { echo -e "${RED}[ERR]  $*${RESET}"; }

handle_error() {
    local script="$1"
    local lineno="$2"
    local command="$3"
    local code="$4"

    echo -e "\n${RED}=======================================${RESET}"
    echo -e "${RED} BUILD FAILED ${RESET}"
    echo -e "Script:  $script"
    echo -e "Line:    $lineno"
    echo -e "Command: $command"
    echo -e "Exit:    $code"
    echo -e "${RED}=======================================${RESET}\n"
    exit "$code"
}

# ==============================================================================
# Parallel Jobs Argument Parsing
# ==============================================================================

PARALLEL_JOBS=""
remaining_args=()

# Parse -j/--jobs argument first (before any other parsing)
parse_jobs_arg() {
    local args=("$@")
    local i=0

    while [[ $i -lt ${#args[@]} ]]; do
        local arg="${args[$i]}"
        if [[ "$arg" =~ ^-j([0-9]+)$ ]]; then
            PARALLEL_JOBS="${BASH_REMATCH[1]}"
        elif [[ "$arg" == "-j" || "$arg" == "--jobs" ]]; then
            i=$((i + 1))
            if [[ $i -lt ${#args[@]} ]] && [[ "${args[$i]}" =~ ^[0-9]+$ ]]; then
                PARALLEL_JOBS="${args[$i]}"
            fi
        else
            remaining_args+=("$arg")
        fi
        i=$((i + 1))
    done

    # Set default jobs: half of system cores (minimum 1)
    if [[ -z "$PARALLEL_JOBS" ]]; then
        local total_cores
        if command -v nproc &>/dev/null; then
            total_cores=$(nproc)
        elif [[ -f /proc/cpuinfo ]]; then
            total_cores=$(grep -c ^processor /proc/cpuinfo)
        else
            total_cores=4 # Fallback
        fi
        PARALLEL_JOBS=$((total_cores / 2))
        # Ensure at least 1 job
        if [[ $PARALLEL_JOBS -lt 1 ]]; then
            PARALLEL_JOBS=1
        fi
    fi

    log_info "Using ${PARALLEL_JOBS} parallel jobs for build" >&2
}

# Process jobs argument first and get remaining args
parse_jobs_arg "$@"

# ==============================================================================
# Argument Parsing Strategy (Short-hand Mode)
# ==============================================================================

parse_shorthand_args() {
    if [[ -z "${1:-}" ]] || [[ "$1" =~ ^(kernel|dts|prepare|update_abi|help|clean)$ ]]; then
        return 0
    fi

    log_info "Detected Short-hand Mode. Parsing arguments..."

    local soc_input="$1"
    export TARGET_PLATFORM="xring_${soc_input}"
    shift

    if [[ -z "${1:-}" ]]; then
        log_err "Short-hand mode requires at least [SoC] and [Device/Type]."
        show_usage
        exit 1
    fi

    local type_input="$1"
    shift

    if [[ "${type_input}" == "emu" ]] || [[ "${type_input}" == "fpga" ]]; then
        export TARGET_PRODUCT="${TARGET_PLATFORM}_${type_input}"
        export BUILD_VARIANT="eng" # 强制 eng
        export IMG_TYPE="normal"
        export DEVICE_NAME=""
    else
        export DEVICE_NAME=${type_input%_cdc}
        if [[ ${type_input} == *"_cdc" ]]; then
            export TARGET_PRODUCT="${TARGET_PLATFORM}_asic_cdc"
        else
            export TARGET_PRODUCT="${TARGET_PLATFORM}_asic"
        fi

        if [[ -n "${1:-}" ]] && ! [[ "$1" =~ ^(kernel|dts|prepare)$ ]]; then
            local variant_input="$1"
            shift

            case "${variant_input}" in
                user)
                    export BUILD_VARIANT="user"
                    export IMG_TYPE="normal"
                    ;;
                eng)
                    export BUILD_VARIANT="eng"
                    export IMG_TYPE="normal"
                    ;;
                factory | slt | kasan | fuzz | asan)
                    export BUILD_VARIANT="eng"
                    export IMG_TYPE="${variant_input}"
                    ;;
                *)
                    log_err "Unknown variant: ${variant_input}"
                    exit 1
                    ;;
            esac
        else
            export BUILD_VARIANT="eng"
            export IMG_TYPE="normal"
        fi
    fi

    if [[ -n "${1:-}" ]]; then
        export OVERRIDE_CMD="$1"
    fi
}

parse_shorthand_args "${remaining_args[@]}"

# ==============================================================================
# Configuration & Defaults
# ==============================================================================

: "${TARGET_PLATFORM:=xring_o3}"
: "${TARGET_PRODUCT:=xring_o3_asic}"
: "${BUILD_VARIANT:=eng}"
: "${DEVICE_NAME:=udp}"
: "${IMG_TYPE:=normal}"
: "${TARGET_GKI_TYPE:=gki6.18}"
: "${LTO_TYPE:=none}"

CUR_DIR=$(pwd)
XIAOMI_MODULES_PATH="${CUR_DIR}/xiaomi-modules"
XRING_MODULES_PATH="${CUR_DIR}/xring-modules"
XRING_DTS_PATH="${CUR_DIR}/xring-dts"
XRING_CONFIG_PATH="${CUR_DIR}/xring"

SIGN_TOOLS_PATH="${CUR_DIR}/../tools/hsm_cert_generator"
# ==============================================================================
# Core Functions
# ==============================================================================

safe_link() {
    local src="$1"
    local dest="$2"

    if [ ! -e "$src" ]; then
        log_err "Source file not found: $src"
        return 1
    fi

    if [ -L "$dest" ]; then
        local current_target
        current_target=$(readlink -f "$dest")
        local real_src
        real_src=$(readlink -f "$src")

        if [ "$current_target" = "$real_src" ]; then
            return 0
        fi
        rm "$dest"
        ln -s "$src" "$dest"
    elif [ -e "$dest" ]; then
        log_err "Destination exists and is NOT a symlink. Conflict: $dest"
        return 1
    else
        ln -s "$src" "$dest"
    fi
}

log_build_context() {
    log_info "=================================================="
    log_info "       Build Configuration Summary"
    log_info "=================================================="
    log_info "TARGET_PLATFORM     : ${TARGET_PLATFORM}"
    log_info "TARGET_PRODUCT      : ${TARGET_PRODUCT}"
    log_info "SOC_NAME            : ${SOC_NAME}"
    log_info "FORM_FACTOR         : ${FORM_FACTOR}"
    log_info "DEVICE_NAME         : ${DEVICE_NAME}"
    log_info "BUILD_VARIANT       : ${BUILD_VARIANT}"
    log_info "IMG_TYPE            : ${IMG_TYPE}"
    log_info "TARGET_GKI_TYPE     : ${TARGET_GKI_TYPE}"
    log_info "LTO_TYPE            : ${LTO_TYPE}"
    log_info "=================================================="
}

init_global_vars() {
    # 1. Extract SoC Name (xring_o3 -> o3)
    SOC_NAME="${TARGET_PLATFORM#xring_}"

    if [[ "${TARGET_PRODUCT}" == *"_asic"* ]] && [[ -z "${DEVICE_NAME}" ]]; then
        log_err "ASIC build requires DEVICE_NAME."
        return 1
    fi

    # 2. Determine Form Factor
    if [[ "${TARGET_PRODUCT}" == *"_emu"* ]]; then
        FORM_FACTOR="emu"
    elif [[ "${TARGET_PRODUCT}" == *"_fpga"* ]]; then
        FORM_FACTOR="fpga"
    elif [[ "${TARGET_PRODUCT}" == *"_cdc"* ]]; then
        FORM_FACTOR="${DEVICE_NAME}_cdc"
    else
        FORM_FACTOR="${DEVICE_NAME}"
    fi

    # 3. Validation
    if [[ ! -x "tools/bazel" ]]; then
        log_err "tools/bazel executable not found."
        return 1
    fi

    # 4. Calculate Bazel Package Path
    BAZEL_PKG="//xring/${SOC_NAME}_${FORM_FACTOR}"

    log_info "Derived Config: Form=[${FORM_FACTOR^^}] Pkg=[${BAZEL_PKG}]"
}

prepare_fingerprint() {
    local FP_FILE="${XRING_CONFIG_PATH}/xiaomi/build/fingerprint.bzl"
    if [[ "$DEVICE_NAME" == "udp" ]]; then
        echo 'FINGERPRINT = ""' > ${FP_FILE}
        log_info "Generated empty fingerprint.bzl for UDP build"
    else
        FP_DEVICE="${DEVICE_NAME}"
        FP_ANDROID="${ANDROID_VERSION:-}"
        FP_BUILD="${BUILD_NUMBER:-}"
        FP_VARIANT="${BUILD_VARIANT:-}"
        if [[ -n "$FP_ANDROID" && -n "$FP_BUILD" && -n "$FP_VARIANT" ]]; then
            FP_FINGERPRINT="${FP_DEVICE}:${FP_ANDROID}/${FP_BUILD}:${FP_VARIANT}"
            printf '# Generated by mk_kernel.sh\nFINGERPRINT = "%s"\n' "${FP_FINGERPRINT}" > ${FP_FILE}
            log_info "Generated fingerprint.bzl: ${FP_FINGERPRINT}"
        else
            echo 'FINGERPRINT = ""' > ${FP_FILE}
            log_warn "Missing version info, generated empty fingerprint.bzl"
        fi
    fi
}

prepare_env() {
    log_info "Preparing build environment..."

    find -L "${XRING_MODULES_PATH}/" "${XIAOMI_MODULES_PATH}/" -name "BUILD.ddk" -print0 | while IFS= read -r -d '' file; do
        target_dir=$(dirname "$file")
        (
            cd "$target_dir" || exit 1
            safe_link "BUILD.ddk" "BUILD.bazel"
        )
    done

    if [[ "${TARGET_GKI_TYPE}" == ogki* ]]; then
        safe_link "${CUR_DIR}/common-ogki" "${CUR_DIR}/common"
    else
        safe_link "${CUR_DIR}/common-gki" "${CUR_DIR}/common"
    fi

    safe_link "${XRING_MODULES_PATH}/BUILD.bazel.618" "${XRING_MODULES_PATH}/BUILD.bazel"
    safe_link "${XRING_DTS_PATH}/xring_${SOC_NAME}/BUILD.bazel.618" "${XRING_DTS_PATH}/xring_${SOC_NAME}/BUILD.bazel"

    safe_link "${CUR_DIR}/../platform/O3" "${XRING_MODULES_PATH}/include/dt-bindings/xring/platform-specific"
    safe_link "${CUR_DIR}/../platform/O3/common" "${XRING_MODULES_PATH}/include/dt-bindings/xring/common"
    safe_link "${CUR_DIR}/../android-kernel/xring-configs/6.18/xiaomi/xiaomi_ddk" "${CUR_DIR}/build/kernel/xiaomi"


    local FSTAB_SOURCE_FILE=""
    if [[ $DEVICE_NAME == "udp" ]]; then
        local TOP_DIR="${CUR_DIR}/../../.."
        local DEVICE_DIR="$TOP_DIR/device/xring/${TARGET_PLATFORM}/${TARGET_PRODUCT}"
        FSTAB_SOURCE_FILE="$DEVICE_DIR/config/fstab.${TARGET_PRODUCT}"
    else
        if [[ "${TARGET_PRODUCT}" == *"_cdc"* ]]; then
            FSTAB_SOURCE_FILE="${CUR_DIR}/../../../device/xiaomi/mivendor/mivendor_o3_auto/config/fstab.${TARGET_PRODUCT}"
        else
            FSTAB_SOURCE_FILE="${CUR_DIR}/../../../device/xiaomi/mivendor/mivendor_o3/config/fstab.${TARGET_PRODUCT}"
        fi
    fi
    FSTAB_DEST_FILE="${XRING_CONFIG_PATH}/${SOC_NAME}_${FORM_FACTOR}/fstab.${TARGET_PRODUCT}"

    if [ -f "$FSTAB_SOURCE_FILE" ]; then
        safe_link $FSTAB_SOURCE_FILE $FSTAB_DEST_FILE
    else
        log_err "Fstab source file ${FSTAB_SOURCE_FILE} not exist!"
    fi

    prepare_fingerprint

    ${CUR_DIR}/xring-utils/scripts/secdts_env_gen.sh \
        --build_variant ${BUILD_VARIANT} \
        --product_type ${TARGET_PRODUCT#${TARGET_PLATFORM}_} \
        --target_platform ${TARGET_PLATFORM} \
        --device_name ${DEVICE_NAME}

    if [[ "${BUILD_VARIANT}" == "factory" ]]; then
        log_info "BUILD_VARIANT=${BUILD_VARIANT}, start gki patches."
        ${XRING_CONFIG_PATH}/xiaomi/build/apply_gki_patches.sh \
            ${BUILD_VARIANT} \
            ${XRING_CONFIG_PATH}/xiaomi/build \
            ${CUR_DIR}/common
    fi
}

# ==============================================================================
# DTB Signing Functions
# ==============================================================================

sign_dtb_img() {
    local in_dtb=$1
    local out_dtb=$2
    local product_type="${TARGET_PRODUCT#${TARGET_PLATFORM}_}"

    pushd "${SIGN_TOOLS_PATH}" >/dev/null || return 1
    ./cert_request.sh \
        image="${in_dtb}" \
        sub_image0="${in_dtb}" \
        sub_image0_path="${KERNEL_DIST_PATH}/${in_dtb}" \
        product_type="${product_type}" \
        device_name="${DEVICE_NAME}" \
        platform="${TARGET_PLATFORM}" \
        build_variant="${BUILD_VARIANT}" \
        image_type="${IMG_TYPE}" \
        output_path="${KERNEL_DIST_PATH}"
    popd >/dev/null

    if [[ -f "${KERNEL_DIST_PATH}/sec_sdtb.img" ]]; then
        mv "${KERNEL_DIST_PATH}/sec_sdtb.img" "${KERNEL_DIST_PATH}/${out_dtb}"
        log_info "Created: ${KERNEL_DIST_PATH}/${out_dtb}"
        return 0
    else
        log_err "Signing failed: sec_sdtb.img not found"
        return 1
    fi
}

# ==============================================================================
# DTB Overlay Assembly Functions
# ==============================================================================

# Helper function to extract device name from DTB/DTBO
_extract_device_name() {
    local dtb_file="$1"
    local fallback_name="$2"
    local DTC="$3"

    local device_name
    device_name=$(${DTC} -I dtb -O dts "${dtb_file}" 2>/dev/null | grep "model =" | head -1 | sed 's/.*"\(.*\)".*/\1/' | tr ' ' '_' || true)

    # Fallback to board_id if no model found
    if [[ -z "${device_name}" ]]; then
        device_name=$(${DTC} -I dtb -O dts "${dtb_file}" 2>/dev/null | grep "board_id" | head -1 | sed 's/.*<\(.*\)>.*/board_id_\1/' || true)
    fi

    # Fallback to provided name if still empty
    if [[ -z "${device_name}" ]]; then
        device_name="${fallback_name}"
    fi

    echo "${device_name}"
}

# Helper function to decompile DTB/DTBO
_decompile_dtb() {
    local input_file="$1"
    local output_file="$2"
    local DTC="$3"
    local DTC_FLAGS="$4"

    ${DTC} ${DTC_FLAGS} -I dtb -O dts -o "${output_file}" "${input_file}" 2>/dev/null

    if [[ -f "${output_file}" ]]; then
        log_verbose "Created: ${output_file}"
        return 0
    else
        log_warn "Failed to decompile ${input_file}"
        return 1
    fi
}

# Helper function to merge DTBO with base DTB
_merge_dtb() {
    local base_dtb="$1"
    local overlay_file="$2"
    local output_dtb="$3"
    local UFDT_APPLY_OVERLAY="$4"

    ${UFDT_APPLY_OVERLAY} "${base_dtb}" "${overlay_file}" "${output_dtb}" 2>/dev/null

    if [[ -f "${output_dtb}" ]]; then
        log_verbose "Created merged DTB: ${output_dtb}"
        return 0
    else
        log_warn "Failed to merge ${overlay_file}"
        return 1
    fi
}

# Helper function to process DTBO files
_process_dtbo_files() {
    local base_dtb="$1"
    local dtbo_files="$2"
    local output_dir="$3"
    local DTC="$4"
    local DTC_FLAGS="$5"
    local UFDT_APPLY_OVERLAY="$6"

    for dtbo_file in ${dtbo_files}; do
        local dtbo_name
        dtbo_name=$(basename "${dtbo_file}")

        # Extract device name
        local device_name
        device_name=$(_extract_device_name "${dtbo_file}" "${dtbo_name}" "${DTC}")

        # Decompile DTBO
        local output_dts="${output_dir}/${device_name}.dts"
        log_verbose "Decompiling DTBO: ${dtbo_name} (Device: ${device_name})..."
        _decompile_dtb "${dtbo_file}" "${output_dts}" "${DTC}" "${DTC_FLAGS}"

        # Merge with base DTB
        local merged_dtb="${output_dir}/${device_name}_merged.dtb"
        local merged_dts="${output_dir}/${device_name}_merged.dts"

        log_verbose "Merging DTBO: ${dtbo_name} with base DTB..."
        if _merge_dtb "${base_dtb}" "${dtbo_file}" "${merged_dtb}" "${UFDT_APPLY_OVERLAY}"; then
            # Decompile merged DTB
            log_info "Decompiling merged DTB: ${merged_dtb}..."
            _decompile_dtb "${merged_dtb}" "${merged_dts}" "${DTC}" "${DTC_FLAGS}"
        fi
    done
}

assemble_dtbs() {
    local dist_dir="$1"
    local output_dir="${dist_dir}/assembled_dtbs"
    local sdtb_output_dir="${dist_dir}/assembled_sdtb"

    log_info "Decompiling DTB files for inspection..."

    # Set tool paths
    local DTC="prebuilts/kernel-build-tools/linux_musl-x86/bin/dtc"
    local DTC_FLAGS="-s"
    local UFDT_APPLY_OVERLAY="prebuilts/kernel-build-tools/linux_musl-x86/bin/ufdt_apply_overlay"
    local MKDTIMG="prebuilts/kernel-build-tools/linux_musl-x86/bin/mkdtimg"

    # Check if dist images exist
    local dtb_img="${dist_dir}/dtb.img"
    local dtbo_img="${dist_dir}/dtbo.img"
    local sdtb_img="${dist_dir}/sdtb.img"

    if [[ ! -f "${dtb_img}" ]]; then
        log_warn "DTB image not found: ${dtb_img}, skipping decompilation"
        return 0
    fi

    mkdir -p "${output_dir}"

    # ==============================================================================
    # Process dtb.img (Base DTB)
    # ==============================================================================
    log_info "Processing dtb.img..."
    local base_dtb="${output_dir}/dtb_base.dtb"
    local base_dts="${output_dir}/dtb_base.dts"

    cp "${dtb_img}" "${base_dtb}"
    log_verbose "Extracted base DTB from dtb.img"

    _decompile_dtb "${base_dtb}" "${base_dts}" "${DTC}" "${DTC_FLAGS}"

    # ==============================================================================
    # Process dtbo.img (Overlay DTBOs)
    # ==============================================================================
    if [[ -f "${dtbo_img}" ]]; then
        log_verbose "Processing dtbo.img..."

        local dtbo_extract_dir="${output_dir}/dtbo_extracted"
        mkdir -p "${dtbo_extract_dir}"

        ${MKDTIMG} dump "${dtbo_img}" -b "${dtbo_extract_dir}/dtbo" >/dev/null 2>&1

        local dtbo_files
        dtbo_files=$(find "${dtbo_extract_dir}" -name "dtbo.*" -type f 2>/dev/null | sort)

        if [[ -n "${dtbo_files}" ]]; then
            log_verbose "Found DTBO files in dtbo.img"
            _process_dtbo_files "${base_dtb}" "${dtbo_files}" "${output_dir}" "${DTC}" "${DTC_FLAGS}" "${UFDT_APPLY_OVERLAY}"
        else
            log_warn "No DTBO files found in dtbo.img"
        fi
    else
        log_warn "DTBO image not found: ${dtbo_img}, skipping DTBO processing"
    fi

    # ==============================================================================
    # Process sdtb.img (Security DTB + DTBOs)
    # ==============================================================================
    if [[ -f "${sdtb_img}" ]]; then
        log_verbose "Processing sdtb.img..."

        mkdir -p "${sdtb_output_dir}"

        local sdtb_extract_dir="${sdtb_output_dir}/extracted"
        mkdir -p "${sdtb_extract_dir}"

        ${MKDTIMG} dump "${sdtb_img}" -b "${sdtb_extract_dir}/dtb" >/dev/null 2>&1

        local sdtb_files
        sdtb_files=$(find "${sdtb_extract_dir}" -name "dtb.*" -type f 2>/dev/null | sort)

        if [[ -n "${sdtb_files}" ]]; then
            log_verbose "Found DTB/DTBO files in sdtb.img"

            # First file is base DTB
            local base_sdtb_file
            base_sdtb_file=$(echo "${sdtb_files}" | head -1)

            local base_sdtb_dts="${sdtb_output_dir}/dtb_base.dts"
            log_verbose "Decompiling Security base DTB..."
            _decompile_dtb "${base_sdtb_file}" "${base_sdtb_dts}" "${DTC}" "${DTC_FLAGS}"

            # Process overlay DTBO files (skip first file)
            local sdtb_overlays
            sdtb_overlays=$(echo "${sdtb_files}" | tail -n +2)

            if [[ -n "${sdtb_overlays}" ]]; then
                _process_dtbo_files "${base_sdtb_file}" "${sdtb_overlays}" "${sdtb_output_dir}" "${DTC}" "${DTC_FLAGS}" "${UFDT_APPLY_OVERLAY}"
            fi
        else
            log_warn "No DTB/DTBO files found in sdtb.img"
        fi
    else
        log_warn "Security DTB image not found: ${sdtb_img}, skipping Security DTB processing"
    fi

    log_info "DTB decompilation and merge complete."
    log_info "  - Normal DTB output: ${output_dir}"
    log_info "  - Security DTB output: ${sdtb_output_dir}"
}

# ==============================================================================
# Build Targets
# ==============================================================================
build_kernel_dist() {
    local target_rule=""

    if [[ "${IMG_TYPE}" == "normal" || "${IMG_TYPE}" == "userroot" ]]; then
        target_rule="dist_${BUILD_VARIANT}"
    else
        target_rule="dist_${IMG_TYPE}"
    fi

    local final_target="${BAZEL_PKG}:${target_rule}"
    log_info "Building Kernel Dist: ${final_target}"

    local BUILD_ARGS=(
        "--jobs=${PARALLEL_JOBS}"
        "--make_jobs=${PARALLEL_JOBS}"
        "--allow_ddk_unsafe_headers"
        "--//build/kernel/kleaf:user_ddk_unsafe_headers=//common:common_kernel_sources"
    )

    case "$TARGET_GKI_TYPE" in
    *"_4k")
        BUILD_ARGS+=("--page_size=4k")
        ;;
    *"_16k")
        BUILD_ARGS+=("--page_size=16k")
        ;;
    *"_64k")
        BUILD_ARGS+=("--page_size=64k")
        ;;
    *)
        ;;
    esac

    if [ "$LTO_TYPE" = "full" -o "$LTO_TYPE" = "thin" ]; then
        BUILD_ARGS+=("--lto=${LTO_TYPE}")
    else
        BUILD_ARGS+=(
            "--lto=none"
            "--nokmi_symbol_list_strict_mode"
            "--notrim"
            "--nokmi_symbol_list_violations_check"
        )
    fi

    echo tools/bazel run "${final_target}" "${BUILD_ARGS[@]}"
    tools/bazel run "${final_target}" "${BUILD_ARGS[@]}"

    if [[ $? != 0 ]]; then
        return 1
    fi

    # Create system_dlkm.blocklist in dist directory
    local pkg_name
    pkg_name="${BAZEL_PKG#//xring/}"
    local src_dir="out/${pkg_name}/${target_rule}"

    if [[ -d "${src_dir}" ]]; then
        # Always create system_dlkm.blocklist from system_dlkm.modules.blocklist
        if [[ -f "${src_dir}/system_dlkm.modules.blocklist" ]]; then
            cp -rf "${src_dir}/system_dlkm.modules.blocklist" "${src_dir}/system_dlkm.blocklist"
            log_info "Created: ${src_dir}/system_dlkm.blocklist"
        fi

        # Use prebuilt sec_dtb.img (signing tools not open-sourced)
        if [[ -f "${src_dir}/sdtb.img" ]]; then
            local prebuilt_sec="${CUR_DIR}/xring-utils/prebuilts/sec_dtb/sec_dtb.img"
            if [[ -f "${prebuilt_sec}" ]]; then
                log_info "Using prebuilt sec_dtb.img from ${prebuilt_sec}"
                cp -f "${prebuilt_sec}" "${src_dir}/sec_dtb.img"
            else
                log_err "prebuilt sec_dtb.img not found at ${prebuilt_sec}"
                return 1
            fi
        fi

        # Assemble DTB overlays and decompile to DTS
        assemble_dtbs "${src_dir}"

        mv "${src_dir}"/vendor_boot.img "${src_dir}/vendor_boot_without_recovery.img"

        # If KERNEL_OUT_PATH is set, copy all artifacts to custom location
        if [[ -n "${KERNEL_OUT_PATH:-}" ]]; then
            mkdir -p "${KERNEL_OUT_PATH}"
            cp -rf "${src_dir}/." "${KERNEL_OUT_PATH}/"
            cp -rf "${src_dir}/system_dlkm.modules.blocklist" "${KERNEL_OUT_PATH}/system_dlkm.blocklist"
            # FIXME: VENDOR find *.dtb to pack vendor_boot.img
            cp -rfv "${src_dir}/dtb.img" "${KERNEL_OUT_PATH}/xring_${SOC_NAME}_${FORM_FACTOR}.dtb"

            # Prebuilt kernel: overwrite with release images
            if [[ "${PREBUILT_KERNEL:-}" == "yes" ]]; then
                local prebuilt_dir
                case "${SOC_NAME}" in
                    o1) prebuilt_dir="${CUR_DIR}/xring-utils/release_img/ogki-202606-r28" ;;
                    o3) prebuilt_dir="${CUR_DIR}/xring-utils/release_img/ogki-202606-r28" ;;
                    *)  log_err "Unsupported SOC ${SOC_NAME} for prebuilt kernel"
                        return 1 ;;
                esac
                if [[ "${TARGET_GKI_TYPE}" == *_16k ]]; then
                    prebuilt_dir="${prebuilt_dir}/16k"
                fi
                if [[ -f "${prebuilt_dir}/boot.img" ]]; then
                    cp -f "${prebuilt_dir}/Image" "${KERNEL_OUT_PATH}/"
                    cp -f "${prebuilt_dir}/boot.img" "${KERNEL_OUT_PATH}/"
                    cp -f "${prebuilt_dir}/vmlinux" "${KERNEL_OUT_PATH}/"
                    cp -f "${prebuilt_dir}/system_dlkm_staging_archive.tar.gz" "${KERNEL_OUT_PATH}/"
                    log_info "Prebuilt kernel images applied from: ${prebuilt_dir}"
                else
                    log_err "Prebuilt kernel images not found at: ${prebuilt_dir}"
                fi
            fi

            log_info "Artifacts copied to: ${KERNEL_OUT_PATH}"
        fi
    else
        log_warn "Could not find source dir ${src_dir}, skipping copy."
    fi
}

build_dts() {
    local dts_target="//xring-dts/xring_${SOC_NAME}:all_images"
    log_info "Building DTS: ${dts_target}"
    tools/bazel build "${dts_target}"
}

build_custom_target() {
    local module_name="$1"
    local custom_target="${BAZEL_PKG}:${module_name}"
    log_info "Building Custom Module: ${custom_target}"
    tools/bazel build "${custom_target}"
}

show_usage() {
    local pad_var="%-22s"
    local pad_val="%-22s"

    echo "Usage:"
    echo "  Standard Mode:   TARGET_PLATFORM=... $0 [command]"
    echo "  Short-hand Mode: $0 [SoC] [Device/Type] [Variant] [command]"
    echo ""
    echo "Commands:"
    echo "  kernel      Build full kernel distribution (Default)"
    echo "  update_abi  Update KMI symbol list and GKI abi.stg"
    echo "  dts         Build Device Tree only"
    echo "  prepare     Refresh environment symlinks only (Dry run)"
    echo "  <name>      Build specific target (e.g., 'gpu_driver')"
    echo ""

    echo "Environment Variables (Current/Default):"
    echo "  Controls build configuration. Defaults are shown below."
    echo ""
    printf "  ${pad_var} ${pad_val} %s\n" "VARIABLE" "CURRENT VALUE" "DESCRIPTION"
    printf "  ${pad_var} ${pad_val} %s\n" "--------" "-------------" "-----------"
    printf "  ${pad_var} ${pad_val} %s\n" "TARGET_PLATFORM" "${TARGET_PLATFORM}" "SoC Platform (e.g., xring_o3)"
    printf "  ${pad_var} ${pad_val} %s\n" "TARGET_PRODUCT" "${TARGET_PRODUCT}" "Product Definition (asic/emu/fpga)"
    printf "  ${pad_var} ${pad_val} %s\n" "DEVICE_NAME" "${DEVICE_NAME}" "Device Code Name (required for ASIC)"
    printf "  ${pad_var} ${pad_val} %s\n" "BUILD_VARIANT" "${BUILD_VARIANT}" "Build Mode (user/eng)"
    printf "  ${pad_var} ${pad_val} %s\n" "IMG_TYPE" "${IMG_TYPE}" "Sub-variant (normal/kasan/factory...)"
    echo ""

    echo "Examples:"
    echo "  [1] Standard ASIC Eng Build"
    echo "      $0 o3 udp"
    echo ""
    echo "  [2] ASIC User Build"
    echo "      $0 o3 udp user"
    echo ""
    echo "  [3] Build Specific Module"
    echo "      $0 o3 udp user gpu_driver"
}

# ==============================================================================
# Main Execution Flow
# ==============================================================================

init_global_vars

if [[ -n "${OVERRIDE_CMD:-}" ]]; then
    CMD="${OVERRIDE_CMD}"
elif [[ "${remaining_args[0]:-}" =~ ^(kernel|dts|prepare|update_abi|help|-h|--help)$ ]]; then
    CMD="${remaining_args[0]}"
elif [[ -n "${remaining_args[0]:-}" ]] && [[ ! "${remaining_args[0]}" =~ ^o[0-9]+ ]]; then
    CMD="${remaining_args[0]}"
else
    CMD="kernel"
fi


# ==============================================================================
# ABI Update Function
# ==============================================================================
update_abi() {
    local ABI_ARGS=(
        "--jobs=${PARALLEL_JOBS}"
        "--make_jobs=${PARALLEL_JOBS}"
        "--allow_ddk_unsafe_headers"
        "--//build/kernel/kleaf:user_ddk_unsafe_headers=//common:common_kernel_sources"
    )

    # Step 1: Update xring symbol list
    log_info "[1/2] Updating xring symbol list..."
    log_info "tools/bazel run ${BAZEL_PKG}:kernel_abi_user_update_symbol_list"
    tools/bazel run "${BAZEL_PKG}:kernel_abi_user_update_symbol_list" "${ABI_ARGS[@]}"

    # Check if symbols/xring changed
    local symbols_file="gki/aarch64/symbols/xring"
    if git -C common diff --quiet -- "${symbols_file}" 2>/dev/null; then
        log_info "No symbol changes detected in common/${symbols_file}"
        log_info "ABI update skipped (no new symbols)"
        return 0
    fi

    log_info "Symbol list updated. Changes:"
    git -C common diff --stat -- "${symbols_file}"

    # Step 2: Update GKI abi.stg using base kernel
    log_info "[2/2] Updating GKI ABI definition (//common:kernel_aarch64_abi_update)..."
    # stgdiff returns exit code 4 when ABI differences are detected (expected)
    local rc=0
    tools/bazel run //common:kernel_aarch64_abi_update || rc=$?
    if [ "$rc" -ne 0 ] && [ "$rc" -ne 4 ]; then
        log_err "kernel_aarch64_abi_update failed (exit code: $rc)"
        return "$rc"
    fi

    log_info "=================================================="
    log_info "ABI update completed. Files changed:"
    log_info "  - common/gki/aarch64/symbols/xring"
    log_info "  - common/gki/aarch64/abi.stg"
    log_info "=================================================="
}

case "${CMD}" in
    prepare)
        prepare_env
        log_info "Preparation complete."
        ;;
    kernel)
        log_build_context
        prepare_env
        build_kernel_dist
        ;;
    update_abi)
        log_build_context
        prepare_env
        update_abi
        ;;
    dts)
        log_build_context
        prepare_env
        build_dts
        ;;
    help | -h | --help)
        show_usage
        ;;
    *)
        log_build_context
        prepare_env
        build_custom_target "${CMD}"
        ;;
esac

exit 0
