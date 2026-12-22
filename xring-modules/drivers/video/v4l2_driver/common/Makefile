#   VSI V4L2 kernel driver private header file.
#
#   Copyright (c) 2019, VeriSilicon Inc.
#
#   This program is free software; you can redistribute it and/or modify
#   it under the terms of the GNU General Public License, version 2, as
#   published by the Free Software Foundation.
#
#   This program is distributed in the hope that it will be useful,
#   but WITHOUT ANY WARRANTY; without even the implied warranty of
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#   GNU General Public License version 2 for more details.
#
#   You may obtain a copy of the GNU General Public License
#   Version 2 at the following locations:
#   https://opensource.org/licenses/gpl-2.0.php


export KBUILD_VERBOSE=1
export ARCH=arm64
ifeq ($(strip $(CROSS_COMPILE)),)
export CROSS_COMPILE=aarch64-linux-gnu-
endif

KDIR := /home/vsi/jam/NXP865/k51y/linux-imx
obj-m := vsiv4l2.o
vsiv4l2-objs = vsi-v4l2.o vsi-v4l2daemon.o vsi-v4l2-config.o vsi-v4l2-dec.o vsi-v4l2-enc.o vsi-v4l2-params.o vsi-dma-contig.o vsi-v4l2-msgbuf.o

ifeq ($(USE_VPP),y)
	vsiv4l2-objs += vsi-v4l2-vpp.o
	EXTRA_CFLAGS += -DUSE_VPP
endif

default:
	$(MAKE) -C $(KDIR) M=$(PWD)  modules

clean::
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	-rm -f .version





