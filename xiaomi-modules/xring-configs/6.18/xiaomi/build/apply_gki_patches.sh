#!/bin/bash

set -Eeuo pipefail

RED='\033[1;31m'
GREEN='\033[1;32m'
YELLOW='\033[1;33m'
RESET='\033[0m'

log_info() { echo -e "${GREEN}[INFO] $*${RESET}"; }
log_warn() { echo -e "${YELLOW}[WARN] $*${RESET}"; }
log_err() { echo -e "${RED}[ERR]  $*${RESET}"; }

# Usage: apply_gki_patches.sh <build_variant> <patches_dir> <gki_common_dir>
BUILD_VARIANT="${1:-}"
GKI_PATCHS_PATH="${2:-}"
GKI_COMMON_PATH="${3:-}"

if [[ -z "${BUILD_VARIANT}" || -z "${GKI_PATCHS_PATH}" || -z "${GKI_COMMON_PATH}" ]]; then
    log_err "Usage: $0 <build_variant> <patches_dir> <gki_common_dir>"
    exit 1
fi

apply_gki_patches() {
    if [[ "${BUILD_VARIANT}" != "factory" ]]; then
        log_info "BUILD_VARIANT=${BUILD_VARIANT}, skip gki patches."
        return 0
    fi

    local patches
    patches=($(ls "${GKI_PATCHS_PATH}"/*.patch 2>/dev/null | sort))

    if [[ ${#patches[@]} -eq 0 ]]; then
        log_warn "No patches found in ${GKI_PATCHS_PATH}"
        return 0
    fi

    pushd "${GKI_COMMON_PATH}" > /dev/null

    # Reset to clean state once before applying
    git clean -d -f
    git reset --hard

    local success_count=0
    local skip_count=0

    for patch in "${patches[@]}"; do
        local name
        name=$(basename "${patch}")
        log_info "Applying patch: ${name}"

        local output
        if ! output=$(git am -3 --whitespace=fix "${patch}" 2>&1); then
            if echo "${output}" | grep -qiE \
                "patch is empty|already applied|nothing to commit|No changes"; then
                log_info "Skip (already applied): ${name}"
                git am --skip >/dev/null 2>&1
                ((skip_count++)) || true
                continue
            fi

            log_err "Failed to apply: ${name}"
            echo "${output}"
            git am --abort >/dev/null 2>&1
            popd > /dev/null
            exit 1
        fi

        ((success_count++)) || true
    done

    log_info "Patch result: success=${success_count}, skipped=${skip_count}, total=${#patches[@]}"

    log_info "All ${#patches[@]} patches applied successfully."
    popd > /dev/null
}

apply_gki_patches
