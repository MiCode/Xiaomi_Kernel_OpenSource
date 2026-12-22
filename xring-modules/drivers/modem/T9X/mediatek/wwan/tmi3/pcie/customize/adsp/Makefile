SUB_DIR_ADSP := $(abspath $(lastword $(MAKEFILE_LIST)))
SUB_DIR_ADSP := $(patsubst $(ROOT_DIR)/%/,%,$(dir $(SUB_DIR_ADSP)))

$(info adsp makefile SUB_DIR_ADSP:$(SUB_DIR_ADSP))
$(info adsp makefile ROOT_DIR:$(ROOT_DIR))



ccflags-y += -I$(ROOT_DIR)/$(SUB_DIR_ADSP)/

ifneq ($(CONFIG_MTK_AUDIODSP_SUPPORT),)
mtk_pcie-y += $(SUB_DIR_ADSP)/mtk_pcimsg_adsp.o
ccflags-y += -I$(DEVICE_MODULES_PATH)/drivers/misc/mediatek/adsp/include
ccflags-y += -I$(DEVICE_MODULES_PATH)/drivers/misc/mediatek/audio_ipi/include
endif