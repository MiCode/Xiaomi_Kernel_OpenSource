CUR_DIR := $(abspath $(lastword $(MAKEFILE_LIST)))
CUR_DIR := $(patsubst %/,%,$(dir $(CUR_DIR)))
CUR_FLODER := $(notdir $(CUR_DIR))
ifneq ($(KERNELRELEASE),)
        MODULE_COMMON_STR_TIME = $(shell grep 'MODULE_INFO.BUILD_TIME' $(CUR_DIR)/mtk_dev.c)
        MODULE_COMMON_STR_LABEL = $(shell grep 'MODULE_INFO.BUILD_LABEL' $(CUR_DIR)/mtk_dev.c)

        LABEL ?= $(shell cat $(CUR_DIR)/label.ini)

        ifneq ($(MODULE_COMMON_STR_LABEL), )
                $(shell sed -i 's/^MODULE_INFO.BUILD_LABEL.*$$/MODULE_INFO(BUILD_LABEL, "$(LABEL)");/' $(CUR_DIR)/mtk_dev.c)
        else
                $(shell sed -i '$$i MODULE_INFO(BUILD_LABEL, "$(LABEL)");' $(CUR_DIR)/mtk_dev.c)
        endif

        ifneq ($(MODULE_COMMON_STR_TIME), )
                $(shell sed -i 's/^MODULE_INFO.BUILD_TIME.*$$/MODULE_INFO(BUILD_TIME, "$(shell date +%Y-%m-%d,%H:%M:%S)");/' $(CUR_DIR)/mtk_dev.c)
        else
                $(shell sed -i '$$i MODULE_INFO(BUILD_TIME, "$(shell date +%Y-%m-%d,%H:%M:%S)");' $(CUR_DIR)/mtk_dev.c)
        endif
endif

ccflags-y += -I$(CUR_DIR)/
ifeq ($(CONFIG_SUPPORT_DBG), y)
ccflags-y += -DDEBUG
endif

mtk_common-y += $(CUR_FLODER)/mtk_dev.o
mtk_common-y += $(CUR_FLODER)/mtk_debug.o
mtk_common-y += $(CUR_FLODER)/mtk_ctrl_plane.o
mtk_common-y += $(CUR_FLODER)/mtk_port.o
mtk_common-y += $(CUR_FLODER)/mtk_port_io.o
mtk_common-y += $(CUR_FLODER)/mtk_bm.o
mtk_common-y += $(CUR_FLODER)/mtk_ctrl_plane.o
mtk_common-y += $(CUR_FLODER)/mtk_trace.o
mtk_common-y += $(CUR_FLODER)/mtk_fsm.o
mtk_common-y += $(CUR_FLODER)/mtk_memlog.o
mtk_common-y += $(CUR_FLODER)/mtk_ethtool.o
mtk_common-y += $(CUR_FLODER)/mtk_data_plane.o
mtk_common-y += $(CUR_FLODER)/mtk_statistics.o

ifeq ($(CONFIG_DEBUG_FS), y)
mtk_common-y += $(CUR_FLODER)/mtk_debugfs.o
endif

ifeq ($(CONFIG_MTK_DEVLINK), y)
mtk_common-y += $(CUR_FLODER)/mtk_devlink.o
endif

ifeq ($(CONFIG_MTK_HOST_DRV_WWAN_SUPPORT), y)
mtk_common-y += $(CUR_FLODER)/mtk_wwan.o
else
mtk_common-y += $(CUR_FLODER)/mtk_wwan_legacy.o
endif

$(info CUR_DIR=$(CUR_DIR))
clean:
	@sed -i '/BUILD_LABEL/, /BUILD_TIME/d' $(CUR_DIR)/mtk_dev.c
	@sed -i '/BUILD_LABEL/, /BUILD_LABEL/d' $(CUR_DIR)/mtk_dev.c
.PHONY:clean
