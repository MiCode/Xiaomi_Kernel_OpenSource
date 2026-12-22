KERNEL_SRC ?= /lib/modules/$(shell uname -r)/build

EXTRA_SYMBOLS += $(OUT_DIR)/../xring-modules/Module.symvers
EXTRA_SYMBOLS += $(shell find $(OUT_DIR)/../ -name "hwid*Module.symvers" -type f 2>/dev/null | head -1)

all:
	$(MAKE) -C $(KERNEL_SRC) M=$(M)  KBUILD_EXTRA_SYMBOLS="$(EXTRA_SYMBOLS)" modules

modules_install:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) modules_install

clean:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) clean
