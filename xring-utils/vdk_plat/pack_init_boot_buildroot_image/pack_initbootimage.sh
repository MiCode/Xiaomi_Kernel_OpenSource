#!/bin/bash

TARGET_OUT=./out_image/init_boot_buildroot.img
OS_VERSION=13
HEADER_VERSION=4

./unpack_bootimg --boot_img ./init_boot_buildroot.img --out ./obj

#decompress ramdisk with lz4
cd obj/
lz4 -d ./ramdisk ./ramdisk_glibc.cpio

#unpack ramdisk with cpio
mkdir tmp && cd tmp/
cpio -i -F ../ramdisk_glibc.cpio

#copy ko file to the ramdisk and pack ramdisk with cpio
cp -r ../../src/* ./root
find . | cpio -o -H newc > ../ramdisk_new.cpio

#Compress ramdisk with lz4
cd .. && lz4 -l ramdisk_new.cpio

#pack init_boot_buildroot.img
cd ..
./mkbootimg --ramdisk ./obj/ramdisk_new.cpio.lz4 --os_version ${OS_VERSION} --header_version ${HEADER_VERSION} --output ${TARGET_OUT}
rm -rf obj/
