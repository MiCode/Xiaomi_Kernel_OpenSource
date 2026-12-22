#ccflags-y += -DFPGA_MODEM_TEST
#ccflags-y += -DPCIE_DEBUG

ifneq ($(KERNEL_SRC),)
        CONFIG_MTK_DATA_CPU_LOADING_OPTIMIZE=y
endif

ifeq ($(DEVICE_MODULES_PATH),)
        DEVICE_MODULES_PATH = $(srctree)
endif

# add config for thinmd
CONFIG_MTK_WWAN_PWRCTL_SUPPORT=y

ROOT_DIR := $(abspath $(lastword $(MAKEFILE_LIST)))
ROOT_DIR := $(patsubst %/,%,$(dir $(ROOT_DIR)))

TARGET_FOLDERS := $(shell find $(ROOT_DIR) -maxdepth 1 -mindepth 1 -type d)
FILTER_FOLDERS := common make out
TARGET_FOLDERS := $(foreach folder,$(TARGET_FOLDERS),$(notdir $(folder)))

ccflags-y += $(extra_flags)

ifeq ($(BUS),)
        BUS := pcie
endif

ifneq ($(BUS),)
        ifneq ($(BUS),all)
                TARGET_FOLDERS := $(BUS)
        else
                TARGET_FOLDERS := $(filter-out $(FILTER_FOLDERS),$(TARGET_FOLDERS))
        endif
else
        TARGET_FOLDERS :=
endif
$(info TARGET_FOLDERS:$(TARGET_FOLDERS))
TARGET_PATH := $(foreach tmp_folder,$(TARGET_FOLDERS),$(wildcard $(ROOT_DIR)/$(tmp_folder)))
TARGET_ALL_DIRS := $(shell find -L $(TARGET_PATH) -type d )
TARGET_EXCLUDE_NO_MK := $(foreach dir,$(TARGET_ALL_DIRS),$(if $(wildcard $(dir)/Makefile),$(dir),))
TARGET_CORE := $(foreach tmp_folder,$(TARGET_FOLDERS),$(wildcard $(ROOT_DIR)/$(tmp_folder)/core))
TARGET_UT := $(foreach tmp_folder,$(TARGET_FOLDERS),$(wildcard $(ROOT_DIR)/$(tmp_folder)/ut))
TARGET_EXCLUDE_UT := $(filter-out $(TARGET_UT),$(TARGET_EXCLUDE_NO_MK))
TARGET_EXCLUDE_CORE := $(filter-out $(TARGET_CORE),$(TARGET_EXCLUDE_UT))
$(info TARGET_PATH:$(TARGET_PATH))
$(info TARGET_ALL_DIRS:$(TARGET_ALL_DIRS))
$(info TARGET_EXCLUDE_NO_MK:$(TARGET_EXCLUDE_NO_MK))
$(info TARGET_CORE:$(TARGET_CORE))
$(info TARGET_UT:$(TARGET_UT))
$(info TARGET_EXCLUDE_UT:$(TARGET_EXCLUDE_UT))
$(info TARGET_EXCLUDE_CORE:$(TARGET_EXCLUDE_CORE))
$(info ROOT_DIR:$(ROOT_DIR))


ALL_DIR += $(TARGET_EXCLUDE_CORE)
ALL_DIR += $(TARGET_CORE)
ALL_DIR += $(ROOT_DIR)/common
ccflags-y += -Werror

$(info CONFIG_UBSAN:$(CONFIG_UBSAN))
ifeq ($(CONFIG_UBSAN), y)
        ifeq ($(KERNEL_SRC),)
                ccflags-y += -fsanitize=undefined -fno-sanitize=pointer-overflow,nonnull-attribute,alignment
        else
                ccflags-y += -fsanitize=integer-divide-by-zero
        endif
endif

$(info ALL_DIR:$(ALL_DIR))
INCLUDE_FILES := $(patsubst %,%/Makefile,$(ALL_DIR))
TARGET_MODULES := $(patsubst %,mtk_%.o,$(TARGET_FOLDERS))
OUT := out
$(info INCLUDE_FILES:$(INCLUDE_FILES))
$(info TARGET_MODULES:$(TARGET_MODULES))
$(info OUT:$(OUT))

ifeq ($(CONFIG_MTK_DATA_CPU_LOADING_OPTIMIZE), y)
        ccflags-y += -DCONFIG_DATA_CPU_LOADING_OPTIMIZE
endif

ifeq ($(CONFIG_DATA_GRO_WITHOUT_NAPI_POLL), y)
        ccflags-y += -DCONFIG_DATA_GRO_WITHOUT_NAPI_POLL
endif

ifeq ($(CONFIG_MTK_DATA_FEATURE_TEST), y)
        ccflags-y += -DCONFIG_MTK_DATA_FEATURE_TEST
endif

ifeq ($(CONFIG_MTK_DATA_TEST), y)
        ccflags-y += -DCONFIG_DATA_TEST_MODE
endif

ifeq ($(CONFIG_WWAN), )
        override CONFIG_MTK_HOST_DRV_WWAN_SUPPORT = n
endif

ifeq ($(CONFIG_MTK_HOST_DRV_WWAN_SUPPORT), y)
        ccflags-y += -DCONFIG_MTK_HOST_DRV_WWAN_SUPPORT
        ifeq ($(CONFIG_SUPPORT_RELAYFS), y)
                ccflags-y += -DCONFIG_SUPPORT_RELAYFS
        endif
endif

ifeq ($(CONFIG_MTK_WWAN_PWRCTL_SUPPORT), y)
ccflags-y += -DCONFIG_MTK_WWAN_PWRCTL_SUPPORT
endif

ifeq ($(CONFIG_MTK_MEMLOG_EVENT_SUPPORT), y)
ccflags-y += -DCONFIG_MTK_MEMLOG_EVENT_SUPPORT
endif

ifeq ($(CONFIG_MTK_DEVLINK), y)
        ccflags-y += -DCONFIG_MTK_DEVLINK
        ifeq ($(CONFIG_MTK_DEVLINK_COREDUMP_SUPPORT), y)
                ccflags-y += -DCONFIG_MTK_DEVLINK_COREDUMP_SUPPORT
        endif
        ifeq ($(CONFIG_MTK_DEVLINK_LOGDUMP_SUPPORT), y)
                ccflags-y += -DCONFIG_MTK_DEVLINK_LOGDUMP_SUPPORT
        endif
        ifeq ($(CONFIG_MTK_DEVLINK_FLASH_SUPPORT), y)
                ccflags-y += -DCONFIG_MTK_DEVLINK_FLASH_SUPPORT
        endif
endif

ifneq ($(PRINT_DBG_INFO),)
        $(info DEVICE_MODULES_PATH:$(DEVICE_MODULES_PATH))
        $(info srctree:$(srctree))
        $(info ROOT_DIR:$(ROOT_DIR))
        $(info KERNEL_SRC:$(KERNEL_SRC))
        $(info src:$(src))
        $(info KERNELRELEASE:$(KERNELRELEASE))
        #$(info TARGET_EXCLUDE_NO_MK:$(TARGET_EXCLUDE_NO_MK))
        #$(info TARGET_EXCLUDE_UT:$(TARGET_EXCLUDE_UT))
        #$(info Target ALL:$(ALL_DIR))
endif

include $(INCLUDE_FILES)
ifneq ($(KERNELRELEASE),)
        obj-m += mtk_common.o
        obj-m += $(TARGET_MODULES)
else
        ifeq ($(KERNEL_SRC),)
                COMPILER = "gcc"
                LINKER = "ld"
                TARGET_ARCH := x86_64

                ifneq ($(KERNEL),)
                        KDIR=$(KERNEL)
                else
                        ifeq ($(KERN_VER),)
                                KDIR=/lib/modules/$(shell uname -r)/build
                        else
                                KDIR=/lib/modules/$(KERN_VER)/build
                        endif
                endif

                define clean_ops
	                make -C $(KDIR) M=$(ROOT_DIR) clean
	                rm -rf $(ROOT_DIR)/$(OUT)
                endef
                all:
	                @mkdir -p $(ROOT_DIR)/$(OUT)/tools/utilities/
	                make -C $(KDIR) M=$(ROOT_DIR) modules 2>&1 | tee $(ROOT_DIR)/$(OUT)/build.log
	                @echo current dir: $(shell pwd)
	                @echo root dir: $(ROOT_DIR)
	                @mv $(ROOT_DIR)/*.ko $(ROOT_DIR)/$(OUT)/
	                cp -rf $(ROOT_DIR)/tools/utilities/*.sh $(ROOT_DIR)/$(OUT)/tools/utilities/
                clean:
	                make -C $(KDIR) M=$(ROOT_DIR) clean
	                @rm -rf $(ROOT_DIR)/$(OUT)
	                @rm -rf $(ROOT_DIR)/*.mod
	                @rm -rf $(ROOT_DIR)/common/*.mod
	                make -C $(ROOT_DIR)/common/ clean
	                @for submake in $(TARGET_CORE); do \
		                make -C $$submake clean; \
	                done
                .PHONY:all clean
                .DEFAULT_GOAL:=all
        else
                #$(info extra_symbols:$(extra_symbols))
                all: PRIVATE_SYMBOLS := $(extra_symbols)
                all:
	                $(MAKE) -C $(KERNEL_SRC) M=$(M) modules $(KBUILD_OPTIONS) KBUILD_EXTRA_SYMBOLS="$(PRIVATE_SYMBOLS)"

                modules_install:
	                $(MAKE) M=$(M) -C $(KERNEL_SRC) modules_install

                clean:
	                $(MAKE) -C $(KERNEL_SRC) M=$(M) clean
                .DEFAULT_GOAL:=all
        endif
endif
