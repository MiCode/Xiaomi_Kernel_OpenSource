LOCAL_PATH := $(call my-dir)

ifeq ($(call get-miodm-device-name), shuntian)
$(info "keyboard driver build for $(call get-miodm-device-name)")
include $(LOCAL_PATH)/shuntian/Android.mk
endif