LOCAL_PATH := $(call my-dir)

DLKM_DIR   := device/qcom/common/dlkm

include $(CLEAR_VARS)
# For incremental compilation
LOCAL_SRC_FILES           := $(wildcard $(LOCAL_PATH)/**/*) $(wildcard $(LOCAL_PATH)/*)
LOCAL_MODULE              := xiaomi_keyboard_driver_shuntian-module-symvers
LOCAL_MODULE_DDK_BUILD    := true
LOCAL_MODULE_STEM         := Module.symvers
LOCAL_MODULE_KBUILD_NAME  := Module.symvers
LOCAL_MODULE_PATH         := $(KERNEL_MODULES_OUT)

LOCAL_ADDITIONAL_DEPENDENCY := xiaomi_qmi_client_kernel_shuntian.ko
LOCAL_REQUIRED_MODULES    := xiaomi_qmi_client_kernel_shuntian-module-symvers
LOCAL_ADDITIONAL_DEPENDENCIES := $(call intermediates-dir-for,DLKM,xiaomi_qmi_client_kernel_shuntian-module-symvers)/Module.symvers
KBUILD_OPTIONS += KBUILD_EXTRA_SYMBOLS=$(PWD)/$(call intermediates-dir-for,DLKM,xiaomi_qmi_client_kernel_shuntian-module-symvers)/Module.symvers
include $(DLKM_DIR)/Build_external_kernelmodule.mk

include $(CLEAR_VARS)
# For incremental compilation
LOCAL_SRC_FILES           := $(wildcard $(LOCAL_PATH)/**/*) $(wildcard $(LOCAL_PATH)/*)
LOCAL_MODULE              := xiaomi_keyboard_driver_shuntian.ko
LOCAL_MODULE_DDK_BUILD    := true
LOCAL_MODULE_KBUILD_NAME  := xiaomi_keyboard_driver_shuntian.ko
LOCAL_MODULE_TAGS         := optional
LOCAL_MODULE_DEBUG_ENABLE := true
LOCAL_MODULE_OWNER := xiaomi
LOCAL_MODULE_PATH         := $(KERNEL_MODULES_OUT)
BOARD_VENDOR_KERNEL_MODULES += $(LOCAL_MODULE_PATH)/$(LOCAL_MODULE)

LOCAL_ADDITIONAL_DEPENDENCY := xiaomi_qmi_client_kernel_shuntian.ko
LOCAL_REQUIRED_MODULES    := xiaomi_qmi_client_kernel_shuntian-module-symvers
LOCAL_ADDITIONAL_DEPENDENCIES := $(call intermediates-dir-for,DLKM,xiaomi_qmi_client_kernel_shuntian-module-symvers)/Module.symvers
KBUILD_OPTIONS += KBUILD_EXTRA_SYMBOLS=$(PWD)/$(call intermediates-dir-for,DLKM,xiaomi_qmi_client_kernel_shuntian-module-symvers)/Module.symvers
include $(DLKM_DIR)/Build_external_kernelmodule.mk
