
ifneq (, $(filter $(call get-component-name), miodm))
# Build mi_fp.ko
DLKM_DIR   := device/qcom/common/dlkm

LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
# For incremental compilation
LOCAL_MODULE              := mi_fp.ko
LOCAL_MODULE_DDK_BUILD    := true
LOCAL_MODULE_KBUILD_NAME  := mi_fp.ko
LOCAL_MODULE_TAGS         := optional
LOCAL_MODULE_DEBUG_ENABLE := true
LOCAL_MODULE_OWNER := xiaomi
LOCAL_MODULE_PATH         := $(KERNEL_MODULES_OUT)
include $(DLKM_DIR)/Build_external_kernelmodule.mk
endif