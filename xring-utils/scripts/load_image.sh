#!/bin/bash

RAMDISK_TYPE="buildroot"
PLATFORM="z2"
BOOT_TYPE="console"

if [[ $# -eq 0 ]]; then
  echo "No input parameters, using default values."
else
  if [[ -n "$1" ]]; then
    if [ "$1" = "buildroot" ] || [ "$1" = "aosp" ]; then
        RAMDISK_TYPE="$1"
    else
        echo "Parameter 1 must be 'buildroot' or 'aosp'"
        exit 1
    fi
  fi

  if [[ -n "$2" ]]; then
    if [ "$2" = "z2" ] || [ "$2" = "zebu" ] || [ "$2" = "px2" ]; then
        PLATFORM="$2"
    else
        echo "Parameter 2 must be 'z2'/'zebu'/'px2'"
        exit 1
    fi
  fi

  if [[ -n "$3" ]]; then
    if [ "$3" = "console" ] || [ "$3" = "launcher" ]; then
        BOOT_TYPE="$3"
    else
        echo "Parameter 3 must be 'console' or 'launcher'"
        exit 1
    fi
  fi
fi

echo "Parameter1 RAMDISK_TYPE: $RAMDISK_TYPE"
echo "Parameter2 PLATFORM: $PLATFORM"
echo "Parameter3 BOOT_TYPE: $BOOT_TYPE"

LOCAL_PATH=$(pwd)
echo $LOCAL_PATH
SOFTWARE_IMAGE=$LOCAL_PATH/software_image
IMAGE_PATH=$SOFTWARE_IMAGE/image
if [ "$PLATFORM" = "z2" ]; then
    DDR_LOAD_PATH=$SOFTWARE_IMAGE
    # add zebu ufs backdoor's script path to $PATH
elif [ "$PLATFORM" = "zebu" ]; then
    DDR_LOAD_PATH=$SOFTWARE_IMAGE/ddr
    export PATH=$PATH:/proj/franklin3/emu1/users/taoyinghui/f3_zebu_AE/utils
elif [ "$PLATFORM" = "px2" ]; then
    DDR_LOAD_PATH=$LOCAL_PATH/data
fi
LOAD_IMAGE_FILE=$IMAGE_PATH/ddr_img.cfg
INIT_BOOT=$IMAGE_PATH/init_boot.img
VENDOR_BOOT=$IMAGE_PATH/vendor_boot.img

AOSP_RAMDISK=$IMAGE_PATH/aosp_glibc.cpio
MNT_DIR=$IMAGE_PATH/mnt
ROOTFS_DIR=$MNT_DIR/rootfs

CURR_EMU_ROOT=/proj/franklin3/emu1
EMU_RELEASE_PATH=$CURR_EMU_ROOT/users/wangyandong5/rom_release/E050

# merge init_boot and vendor_boot image to aosp_ramdisk.cpio
merge_aosp_ramdisk()
{
    if [ !  -s "$INIT_BOOT" ]; then
        echo -e "File $INIT_BOOT is not valid!"
        exit 1
    fi

    if [ !  -s "$VENDOR_BOOT" ]; then
        echo -e "File $VENDOR_BOOT is not valid!"
        exit 1
    fi
    if [ -d "$MNT_DIR" ]; then
        rm -rf $MNT_DIR
    fi

    if [ ! -d "$ROOTFS_DIR" ]; then
        mkdir -p $ROOTFS_DIR
    fi

    if [ -f "$AOSP_RAMDISK" ]; then
        rm -rf $AOSP_RAMDISK
    fi

    #Unpack bootimg
    $IMAGE_PATH/unpack_bootimg --boot_img $INIT_BOOT --out $MNT_DIR
    $IMAGE_PATH/unpack_bootimg --boot_img $VENDOR_BOOT --out $MNT_DIR

    #Unpress ramdisk
    lz4 -d $MNT_DIR/ramdisk $MNT_DIR/ramdisk.cpio
    lz4 -d $MNT_DIR/vendor_ramdisk $MNT_DIR/vendor_ramdisk.cpio

    #Unpack ramdisk & merge vendor_ramdisk
    cd $ROOTFS_DIR
    cpio -iF $MNT_DIR/ramdisk.cpio
    cpio -iF $MNT_DIR/vendor_ramdisk.cpio
    find . | cpio -o -H newc > $AOSP_RAMDISK
    cd $LOCAL_PATH
}  > /dev/null

if [ "$RAMDISK_TYPE" = "aosp" ]; then
    merge_aosp_ramdisk
    cp $AOSP_RAMDISK $SOFTWARE_IMAGE/ramdisk.bin
    echo "Renamed aosp_glibc.cpio to ramdisk.bin"
elif [ "$RAMDISK_TYPE" = "buildroot" ]; then
    mkdir -p $IMAGE_PATH/glibc_ramdisk
    cd $IMAGE_PATH/glibc_ramdisk
    cpio -i -F $IMAGE_PATH/ramdisk_glibc.cpio
    cp -rf $IMAGE_PATH/xring_ramdisk.ko $IMAGE_PATH/glibc_ramdisk/root
    find . | cpio -o  -H newc > $IMAGE_PATH/ramdisk_new.cpio
    cp $IMAGE_PATH/ramdisk_new.cpio $SOFTWARE_IMAGE/ramdisk.bin
    cd $LOCAL_PATH
    rm -rf $IMAGE_PATH/glibc_ramdisk $IMAGE_PATH/ramdisk_new.cpio
    echo "Pack xring_ramdisk.ko to ramdisk and renamed to ramdisk.bin"
fi

if [ "$BOOT_TYPE" = "console" ]; then
    cp -f $IMAGE_PATH/xring_o3_emu_minisoc_overlay.dtbo.tmp $SOFTWARE_IMAGE/xring_o3_emu_dtb.bin
    echo "Renamed xring_o3_emu_minisoc_overlay.dtbo.tmp to xring_o3_emu_dtb.bin"
elif [ "$BOOT_TYPE" = "launcher" ]; then
    cp -f $IMAGE_PATH/xring_o3_emu_fullboot_overlay.dtbo.tmp $SOFTWARE_IMAGE/xring_o3_emu_dtb.bin
    echo "Renamed xring_o3_emu_fullboot_overlay.dtbo.tmp to xring_o3_emu_dtb.bin"
fi

cp -f $IMAGE_PATH/Image $SOFTWARE_IMAGE/Image.bin
echo "Renamed Image to Image.bin"

cp $EMU_RELEASE_PATH/bootrom.bin $SOFTWARE_IMAGE/bootrom.bin
echo 'copy bootrom.bin'

cp -f $IMAGE_PATH/xloader.img $SOFTWARE_IMAGE/xloader.bin
echo 'copy xloader.bin'

cp -f $IMAGE_PATH/bl31.bin $SOFTWARE_IMAGE/bl31.bin
echo 'copy bl31.bin'

cp -f $IMAGE_PATH/xctrl_cpu.img  $SOFTWARE_IMAGE/xctrl_cpu.bin
echo 'copy xctrl_cpu.bin'

cp -f $IMAGE_PATH/xctrl_ddr.img  $SOFTWARE_IMAGE/xctrl_ddr.bin
echo 'copy xctrl_ddr.bin'

cp -f $IMAGE_PATH/lpctrl.bin  $SOFTWARE_IMAGE/lpctrl.bin
echo 'copy lpctrl.bin'

if [ "$PLATFORM" = "z2" ]; then
    echo "--------------Current emu platform is z2--------------"

    # rom and mem's generate file: <path-to-proj>/data
    # rom backdoor load
    ./scripts/gen_lpis_rom.pl $SOFTWARE_IMAGE/bootrom.bin
    # ram backdoor load
    ./scripts/gen_lpis_mem.pl $SOFTWARE_IMAGE/xloader.bin

    #ddr backdoor load
    cd $SOFTWARE_IMAGE
    while read line; do
        if [ -z "$line" ]; then
            break
        fi
        echo "Loading $line"
        ../scripts/gen_ddr_dat_lp6.pl $line
    done < $IMAGE_PATH/ddr_img.cfg
    cd $LOCAL_PATH

    #  ufs backdoor load

elif [ "$PLATFORM" = "zebu" ]; then
    echo "--------------Current emu platform is zebu--------------"

    # rom and mem's generate file: <path-to-proj>/software_image/<rom/ram>
    # rom backdoor load
    ./scripts/gen_lpis_rom.pl $SOFTWARE_IMAGE/bootrom.bin
    # ram backdoor load
    ./scripts/gen_lpis_ram.pl $SOFTWARE_IMAGE/xloader.bin

    #ddr backdoor load
    cd $SOFTWARE_IMAGE/ddr
    while read line; do
        if [ -z "$line" ]; then
            break
        fi
        echo "Loading $line"
        ../../scripts/gen_ddr_data_LP6.pl ../$line
    done < $IMAGE_PATH/ddr_img.cfg
    cd $LOCAL_PATH

    # ufs backdoor load
    if [ "$RAMDISK_TYPE" = "aosp" ]; then
        cd $SOFTWARE_IMAGE/ufs
        make run
        cd $LOCAL_PATH
    fi
elif [ "$PLATFORM" = "px2" ]; then
    echo "--------------Current emu platform is px2--------------"

    # rom and mem's generate file: <path-to-proj>/data
    # rom backdoor load
    ./scripts/gen_lpis_rom.pl $SOFTWARE_IMAGE/bootrom.bin
    # ram backdoor load
    ./scripts/gen_lpis_mem.pl $SOFTWARE_IMAGE/xloader.bin

    #ddr backdoor load
    cd $DDR_LOAD_PATH
    while read line; do
        if [ -z "$line" ]; then
            break
        fi
        echo "Loading $line"
        ./gen_ddr_data_LP6_x2_perf_0212.pl $SOFTWARE_IMAGE/$line
    done < $IMAGE_PATH/ddr_img.cfg
    cd $LOCAL_PATH

    #  ufs backdoor load

fi
