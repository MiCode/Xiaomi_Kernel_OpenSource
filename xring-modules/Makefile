KERNEL_SRC ?= /lib/modules/$(shell uname -r)/build

EXTRA_SYMBOLS += $(shell find $(OUT_DIR)/../ -name "hwid*Module.symvers" -type f 2>/dev/null | head -1)
EXTRA_SYMBOLS += $(shell find $(OUT_DIR)/../ -name "powerinsight*Module.symvers" -type f 2>/dev/null | head -1)

all:
	$(MAKE) -C $(KERNEL_SRC) M=$(M)  KBUILD_EXTRA_SYMBOLS="$(EXTRA_SYMBOLS)" modules

modules_install:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) modules_install

clean:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) clean

compile_commands.json:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) compile_commands.json
