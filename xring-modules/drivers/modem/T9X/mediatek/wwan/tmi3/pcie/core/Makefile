#ifneq ($(KERNEL_SRC),)
#        ifneq ($(src),)
#                cp_label := $(shell cp $(ROOT_DIR)/pcie/core/label.ini $(src)/pcie/core/host_driver_tmi3_label.ini)
#        endif
#endif

# find device folder
PWRCTL_DEV_FOLDER :=$(shell find -L $(ROOT_DIR)/../../wwan/pwrctl/device/ -maxdepth 1 -mindepth 1 -type d)
PWRCTL_DEV_FOLDER := $(foreach folderd,$(PWRCTL_DEV_FOLDER),$(notdir $(folderd)))
$(info PWRCTL_DEV_FOLDER:$(PWRCTL_DEV_FOLDER))
KO_CODE_PATH := $(if $(filter /%,$(src)),,$(srctree)/)$(src)
$(info KO_CODE_PATH:$(KO_CODE_PATH))
ccflags-y += -I$(KO_CODE_PATH)/../pwrctl/device/$(PWRCTL_DEV_FOLDER)
ccflags-y += -I$(KO_CODE_PATH)/../wwan/gpio_pwrctl/
ccflags-y += -I$(DEVICE_MODULES_PATH)/drivers/pci/controller

SUB_DIR_CORE := $(abspath $(lastword $(MAKEFILE_LIST)))
SRC_PATH := $(shell dirname $(SUB_DIR_CORE))
SUB_DIR_CORE := $(patsubst $(ROOT_DIR)/%/,%,$(dir $(SUB_DIR_CORE)))

ccflags-y += -I$(ROOT_DIR)/$(SUB_DIR_CORE)/
ccflags-y += -I$(src)/$(SUB_DIR_CORE)/

ifeq ($(DEVICE_MODULES_PATH),)
        DEVICE_MODULES_PATH = $(srctree)
endif

ifneq ($(KERNELRELEASE),)
        $(shell mkdir -p $(src)/$(SUB_DIR_CORE))
        $(shell rm  $(src)/$(SUB_DIR_CORE)/mtk_pci_dev_cfg.h)
        $(shell rm  $(src)/$(SUB_DIR_CORE)/mtk_cldma_hw_interface.h)
        $(shell rm  $(src)/$(SUB_DIR_CORE)/mtk_dpmaif_drv_interface.h)
        $(shell rm  $(src)/$(SUB_DIR_CORE)/mtk_ctrl_cfg.h)
        $(shell rm  $(src)/$(SUB_DIR_CORE)/mtk_utility_cfg.h)
        $(shell rm  $(src)/$(SUB_DIR_CORE)/mtk_build_info.h)
        genfile := $(shell perl $(SRC_PATH)/mtk_auto_gen_hw_interface.pl $(src)/$(SUB_DIR_CORE)/mtk_pci_dev_cfg.h "$(label_product)")
        genfile := $(shell perl $(SRC_PATH)/mtk_auto_gen_hw_interface.pl $(src)/$(SUB_DIR_CORE)/mtk_cldma_hw_interface.h "$(label_product)")
        genfile := $(shell perl $(SRC_PATH)/mtk_auto_gen_hw_interface.pl $(src)/$(SUB_DIR_CORE)/mtk_dpmaif_drv_interface.h "$(label_product)")
        genfile := $(shell perl $(SRC_PATH)/mtk_auto_gen_hw_interface.pl $(src)/$(SUB_DIR_CORE)/mtk_ctrl_cfg.h "$(label_product)")
        genfile := $(shell perl $(SRC_PATH)/mtk_auto_gen_hw_interface.pl $(src)/$(SUB_DIR_CORE)/mtk_utility_cfg.h "$(label_product)")
        genfile := $(shell perl $(SRC_PATH)/mtk_auto_gen_build_info.pl $(src)/$(SUB_DIR_CORE)/mtk_build_info.h)

        MODULE_STR_TIME = $(shell grep 'MODULE_INFO.BUILD_TIME' $(SRC_PATH)/mtk_pci.c)
        MODULE_STR_LABEL = $(shell grep 'MODULE_INFO.BUILD_LABEL' $(SRC_PATH)/mtk_pci.c)

        LABEL ?= $(shell cat $(SRC_PATH)/label.ini)

        ifneq ($(MODULE_STR_LABEL), )
                $(shell sed -i 's/^MODULE_INFO.BUILD_LABEL.*$$/MODULE_INFO(BUILD_LABEL, "$(LABEL)");/' $(SRC_PATH)/mtk_pci.c)
        else
                $(shell sed -i '$$i MODULE_INFO(BUILD_LABEL, "$(LABEL)");' $(SRC_PATH)/mtk_pci.c)
        endif

        ifneq ($(MODULE_STR_TIME), )
                $(shell sed -i 's/^MODULE_INFO.BUILD_TIME.*$$/MODULE_INFO(BUILD_TIME, "$(shell date +%Y-%m-%d,%H:%M:%S)");/' $(SRC_PATH)/mtk_pci.c)
        else
                $(shell sed -i '$$i MODULE_INFO(BUILD_TIME, "$(shell date +%Y-%m-%d,%H:%M:%S)");' $(SRC_PATH)/mtk_pci.c)
        endif
else
        ifneq ($(KERNEL_SRC),)
		ifneq ($(wildcard $(abspath $(OUT_DIR)/$(DEVICE_MODULES_REL_DIR)/Module.symvers)), )
                        extra_symbols += $(wildcard $(OUT_DIR)/$(DEVICE_MODULES_REL_DIR)/Module.symvers)
		else
			extra_symbols += $(wildcard $(OUT_DIR)/$(subst kernel/,,$(DEVICE_MODULES_REL_DIR))/Module.symvers)
                endif
                ifneq ($(wildcard $(abspath $(OUT_DIR)/../vendor/mediatek/kernel_modules/wwan/gpio_pwrctl/Module.symvers)), )
                        extra_symbols += $(OUT_DIR)/../vendor/mediatek/kernel_modules/wwan/gpio_pwrctl/Module.symvers
                endif
                ifneq ($(wildcard $(abspath $(OUT_DIR)/../vendor/mediatek/kernel_modules/wwan/pwrctl/common/Module.symvers)), )
                        extra_symbols += $(OUT_DIR)/../vendor/mediatek/kernel_modules/wwan/pwrctl/common/Module.symvers
                endif
        endif
endif

mtk_pcie-y += $(SUB_DIR_CORE)/mtk_pcie_trace.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_pci.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_trans_ctrl.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_except.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_pm.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_dpmaif.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_cldma.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_dpmaif_drv.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_cldma_drv.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_dpmaif_ring.o
mtk_pcie-y += $(SUB_DIR_CORE)/mtk_frc.o

clean:
	@sed -i '/BUILD_LABEL/, /BUILD_TIME/d' $(SRC_PATH)/mtk_pci.c
	@sed -i '/BUILD_LABEL/, /BUILD_LABEL/d' $(SRC_PATH)/mtk_pci.c
	@rm -rf $(src)/$(SUB_DIR_CORE)/mtk_pci_dev_cfg.h
	@rm -rf $(src)/$(SUB_DIR_CORE)/mtk_cldma_hw_interface.h
	@rm -rf $(src)/$(SUB_DIR_CORE)/mtk_dpmaif_drv_interface.h
	@rm -rf $(src)/$(SUB_DIR_CORE)/mtk_ctrl_cfg.h
	@rm -rf $(src)/$(SUB_DIR_CORE)/mtk_utility_cfg.h
	@rm -rf $(src)/$(SUB_DIR_CORE)/mtk_build_info.h
.PHONY:clean
