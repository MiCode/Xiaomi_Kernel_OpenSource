include $(wildcard $(KERNEL_SRC)/$(DEVICE_MODULES_REL_DIR)/Makefile.include)

export AUTOCONF_H=$(0)include/generated/autoconf.h

#EXTRA_SYMBOLS += $(OUT_DIR)/../vendor/mediatek/kernel_modules/mtkcam/mtk-hcp/legacy/Module.symvers
#EXTRA_SYMBOLS += $(OUT_DIR)/../vendor/mediatek/kernel_modules/aee/Module.symvers
#EXTRA_SYMBOLS += $(DEVICE_MODULES_PATH)/drivers/misc/mediatek/aee/Module.symvers

$(info thinmd_exception KERNEL_SRC=$(KERNEL_SRC))

all:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) modules $(KBUILD_OPTIONS) KBUILD_EXTRA_SYMBOLS="$(EXTRA_SYMBOLS)"

modules modules_install clean:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) $(KBUILD_OPTIONS) KBUILD_EXTRA_SYMBOLS="$(EXTRA_SYMBOLS)" $(@)

