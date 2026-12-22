#
# O3 UDP 模块列表
#
# 功能说明:
#   本文件定义 o3_udp 项目使用的所有外部内核模块 (DDK) 和 GKI 模块
#
# 各数组的作用:
#   GKI_MODULES:       所有编译变体都会包含的 GKI (内核原生) 模块
#   BASE_MODULES:      所有编译变体都会包含的外部 DDK 模块
#
# 重要提示:
#   1. 本文件中模块的顺序对加载顺序没有实际影响!
#   2. 如果要控制自己的 ko 加载顺序, 请在以下文件中配置:
#      modules/vendor_boot.base.kolist
#      modules/vendor_dlkm.base.kolist
#
# 函数说明:
#   get_ddk_modules(variant):  返回指定编译变体的外部 DDK 模块列表
#   get_gki_modules(variant):  返回指定编译变体的 GKI 模块列表
#

load("//xring/xiaomi/build:fingerprint.bzl", "FINGERPRINT")

# ============================================
# Build Configuration (Offset Injection)
# ============================================

BUILD_CONFIG_CONTENT = [
    "BASE_ADDRESS=0",
    "KERNEL_OFFSET=0x00C00000",
    "DTB_OFFSET=0x08C00000",
    "RAMDISK_OFFSET=0x08E00000",
    "PAGE_SIZE=4096",
]

# ============================================
# Cmdline and Bootconfig Definitions
# ============================================

# Base cmdline (list format)
BASE_CMDLINE = [
    "log_buf_len=1M",
    "firmware_class.path=/vendor/firmware,/odm/firmware,",
    "loglevel=7",
    "erofs.reserved_pages=64",
    "fw_devlink.strict=1",
    "sched_proxy_exec=false",
    "workqueue.power_efficient=true",
    "android_arch_task_struct_size=1024",
    "kvm-arm.ffa-unmap-on-lend",
    "kvm-arm.ffa_max_nr_constituents=40960",
    "kvm-arm.host_s2=carveout",
    "dump_display.fingerprint={}".format(FINGERPRINT),
    "mem_sleep_default=s2idle",
    "loop.max_part=7",
]

# user cmdline (list format)
KVM_CMDLINE_USER = [
    "kvm-arm.protected_modules=pkvm_console,pkvm_lib,xring_pkvm_smmu,xring_pkvm_display",
]

BASE_CMDLINE_USER = BASE_CMDLINE + KVM_CMDLINE_USER

# Base bootconfig (list format)
BASE_BOOTCONFIG = [
    "androidboot.boot_device_root=super",
    "androidboot.force_super_partition=super",
    "androidboot.super_partition=super",
    "androidboot.hypervisor.protected_vm.supported=true",
    "androidboot.hypervisor.vm.supported=true",
    "androidboot.hardware.platform=xring_o3_asic",
    "androidboot.hardware=xring_o3_asic",
]

GKI_MODULES = [
    "drivers/gpu/drm/display/drm_display_helper.ko",
    "drivers/gpu/drm/display/drm_dp_aux_bus.ko",
    "drivers/gpu/drm/bridge/parade-ps8640.ko",
    # "net/mac80211/mac80211.ko",
    "net/wireless/cfg80211.ko",
]

BASE_MODULES = [
    # keep sorted
    # 启动时 ko 加载会按当前列表的顺序加载
    # 顺序请与 kolist 顺序一致：
    # * 第一阶段：modules/vendor_boot.base.kolist
    # * 第二阶段：modules/vendor_dlkm.base.kolist

    # dfx
    "//xring-modules/drivers/dfx_bootup:xr_bootup_stage1",

    # securelib
    "//xring-modules/secure/securelib:securelib",

    # dfx
    "//xring-modules/drivers/dfx:xr_dfx",
    "//xring-modules/drivers/dmd:dmd",
    "//xring-modules/drivers/noc:xring-noc",
    "//xring-modules/drivers/wdt:dw_wdt",
    "//xring-modules/drivers/noc:xring-ub",

    # xr_kdump
    "//xring-modules/drivers/xr_kdump:xr_kdump",
    "//xring-modules/drivers/xr_minidump:xr_minidump",

    # cpu ras
    "//xring-modules/drivers/cpu_sched/ras:xring_ras",

    # clk
    "//xring-modules/drivers/clk:xr-clk",
    "//xring-modules/drivers/vote_mng:xr_vote_mng",
    "//xring-modules/drivers/clk:peri-dvfs",
    "//xring-modules/drivers/clk:media-dvfs",

    # bcl - cpu hotplug vote
    "//xring-modules/drivers/bcl:cpu_hotplug_vote",
    "//xring-modules/drivers/pinctrl_618:pinctrl-xr",

    # perf
    "//xring-modules/drivers/perf/perf_actuator:perf_actuator",

    # os-cpu
    "//xring-modules/drivers/cpu_sched/xiaomi_sched:os_cpu_plat_common",
    "//xring-modules/drivers/cpu_sched/xiaomi_sched:os_cpu_vip_sched",

    #cpufreq
    "//xring-modules/drivers/cpufreq:xr_cpufreq",

    # cpu_sched
    "//xring-modules/drivers/cpu_sched/walt:sched-walt",

    # thermal
    "//xring-modules/drivers/thermal:xring_thermal",

    # xr_gpufreq
    "//xring-modules/drivers/gpufreq:xr_dynamic_governor",

    # reset & timestamp & rtc & timer
    "//xring-modules/drivers/timestamp:xr_timestamp",

    # xring-hook
    "//xring-modules/xring-hook/printk:xr_vh_printk",
    "//xring-modules/drivers/reset:xr_ip_reset",
    "//xring-modules/drivers/timer:apb_timer",
    "//xring-modules/drivers/rtc:dw_apb_rtc",

    # smmu
    "//xring-modules/drivers/xr_mem/smmu_o3:xring_smmu",

    # pmodel
    "//xring-modules/drivers/pmodel:xr_pmodel",

    # dma
    "//xring-modules/drivers/dma:xring_axi_dmac",
    "//xring-modules/drivers/dio_dma_mapper:dio_dma_mapper",

    # hwspinlock
    "//xring-modules/drivers/hwspinlock:xr_hwspinlock",

    # i2c
    "//xring-modules/drivers/i2c:xring_i2c",

    # uart
    "//xring-modules/drivers/uart:xr_uart",

    # boot
    "//xring-modules/drivers/ab_slot:ab_slot_bootable_ctrl",
    "//xring-modules/drivers/bootup_track:xr_bootup_track_stage1",

    # usb
    "//xring-modules/drivers/usb:xring-dwc3",
    "//xring-modules/drivers/usb:xring-xhci-hcd",
    "//xring-modules/drivers/usb:xring_usb_reset",
    "//xring-modules/drivers/usb:xring_usb_repeater",
    "//xring-modules/drivers/usb:xring_usb_phy",

    # mca
    "//xring-modules/mca_common/driver/mca/mca_hardware_ic/redriver:redriver",
    "//xring-modules/mca_common/driver/mca/mca_hardware_ic/redriver:ps5169",
    "//xring-modules/mca_common/driver/mca/mca_hardware_ic/redriver:whs3844",
    "//xring-modules/drivers/usb:xring_usb",
    "//xring-modules/drivers/usb:xring_usb_adsp_stub",

    # xr_mem
    "//xring-modules/drivers/xr_mem:xr_mem_s1",
    "//xring-modules/drivers/xr_mem:xr_mem_s2",

    # spmi, pmic, regulator
    "//xring-modules/drivers/spmi:xr-spmi-controller",
    "//xring-modules/drivers/pmic:xr-pmic-spmi",
    "//xring-modules/drivers/pmic:xr_pmic",
    "//xring-modules/drivers/regulator:xr_regulator",
    "//xring-modules/drivers/regulator:xr_volt_switch_mng",

    # privacy_key
    "//xring-modules/drivers/privacy_key:xr_privacy_key",

    # ufs
    "//xring-modules/drivers/ufs:xr_ufs",

    # rpmb
    "//xring-modules/drivers/rpmb:xr_rpmb",

    # pkvm smmu
    "//xring-modules/drivers/pkvm_modules/pvsmmu:xring_pkvm_smmu",

    # pkvm
    "//xring-modules/drivers/pkvm_modules/console:pkvm_console",
    "//xring-modules/drivers/pkvm_modules/pkvm_lib:pkvm_lib",
    # pkvm display
    "//xring-modules/drivers/pkvm_modules/display:xring_pkvm_display",

    # xsp & ffa
    "//xring-modules/drivers/xr_arm_ffa:xr_ffa-module",
    "//xring-modules/drivers/xsp/xsp1:xrsp_driver",

    # tee
    "//xring-modules/drivers/tee:mitee",

    # miev
    "//xring-modules/drivers/miev:miev",

    # fbe
    "//xring-modules/drivers/fbe:fbe",

    # ipc
    "//xring-modules/drivers/ipc:xr_ipc",

    # slc
    "//xring-modules/drivers/xr_mem/slc:xring_slc",

    # ddr
    "//xring-modules/drivers/ddr:xr_ddr",

    # dpu
    "//xring-modules/drivers/display/dpu:xring-drm",
    "//xring-modules/drivers/display/ade:xring-ade",

    # doze
    "//xring-modules/drivers/doze:xr_doze",

    # lpctrl
    "//xring-modules/drivers/lpctrl:lp-dfx",

    # perf
    "//xring-modules/drivers/perf/flowctrl:flowctrl",
    "//xring-modules/drivers/perf/flowctrl_vote:flowctrl_vote",

    # hwid
    "//xiaomi-modules/hwid:hwid",

    # dump_display
    "//xring-modules/drivers/dump_display:dump_display",

    #########################################################################
    #########################################################################
    # 下面是第二阶段 ko

    # atf
    "//xring-modules/drivers/atf_shmem:atf_shmem",
    "//xring-modules/drivers/dfx_bootup:xr_bootup_stage2",
    "//xring-modules/drivers/dfx:dfx_switch_rw",

    # sensorhub
    "//xring-modules/drivers/sensorhub/boot_prepare:shub_boot_prepare",
    "//xring-modules/drivers/sensorhub/boot:shub_boot",
    "//xring-modules/drivers/sensorhub/chre:shub_chre_router",
    "//xring-modules/drivers/sensorhub/connectivity:shub_conn_ipc_if",
    "//xring-modules/drivers/sensorhub/dfx:shub_dfx",
    "//xring-modules/drivers/sensorhub/firq:xr_firq",
    "//xring-modules/drivers/sensorhub/framework/app_router:shub_app_router",
    "//xring-modules/drivers/sensorhub/framework/direct_channel:shub_direct_channel",
    "//xring-modules/drivers/sensorhub/ipc:shub_ipc_drv",
    "//xring-modules/drivers/sensorhub/sensor:shub_sensor",
    "//xring-modules/drivers/pmic:xr_pmic_coul_defense",

    # coul
    "//xring-modules/drivers/xr_coul:xr_coul",

    # sdio
    "//xring-modules/drivers/sdio:xr_sdio",

    # pcie
    "//xring-modules/drivers/pci:pcie_xring",

    # uwb
    "//xring-modules/drivers/uwb_sr200:uwb_sr200",
    "//xring-modules/switch:fsa4480-i2c",
    "//xring-modules/mca_common/driver/mca:mca_voter",
    "//xring-modules/mca_common/driver/mca:mca_sysfs",
    "//xring-modules/mca_common/driver/mca:mca_event",
    "//xring-modules/mca_common/driver/mca:mca_parse_dts",
    "//xring-modules/mca_common/driver/mca:mca_charge_interface",
    "//xring-modules/mca_common/driver/mca:mca_log",
    "//xring-modules/mca_common/driver/mca:mca_hwid",
    "//xring-modules/mca_common/driver/mca:mca_xring_panel",
    "//xring-modules/mca_common/driver/mca:mca_charge_mievent",
    "//xring-modules/mca_common/driver/mca:mca_workqueue",
    "//xring-modules/mca_common/driver/mca:mca_strategy_class",
    "//xring-modules/mca_common/driver/mca:mca_platform_buckchg_class",
    "//xring-modules/mca_common/driver/mca:mca_platform_fg_ic_ops",
    "//xring-modules/mca_common/driver/mca:mca_platform_subpmic_cid_class",
    "//xring-modules/mca_common/driver/mca:mca_protocol_class",
    "//xring-modules/mca_common/driver/mca:mca_platform_cp_class",
    "//xring-modules/mca_common/driver/mca:mca_platform_loadsw_class",
    "//xring-modules/mca_common/driver/mca:mca_platform_wireless_class",
    "//xring-modules/mca_common/driver/mca:mca_protocol_pd_class",
    "//xring-modules/mca_common/driver/mca:mca_platform_bc12_class",
    "//xring-modules/mca_common/driver/mca:mca_connector_antiburn",
    "//xring-modules/mca_common/driver/mca:nuvolta_1652",
    "//xring-modules/mca_common/driver/mca:sc96231_comp",
    "//xring-modules/mca_common/driver/mca:sc96281_comp",
    "//xring-modules/mca_common/driver/mca:external_tcpc",
    "//xring-modules/mca_common/driver/mca:tcpc_sc660x",
    "//xring-modules/mca_common/driver/mca:tcpc_sc2150",
    "//xring-modules/mca_common/driver/mca:subpmic_sc6601a_cid",
    "//xring-modules/mca_common/driver/mca:subpmic_sc6601a",
    "//xring-modules/mca_common/driver/mca:subpmic_sc6601a_driver",
    "//xring-modules/mca_common/driver/mca:mca_xring_usb",
    "//xring-modules/mca_common/driver/mca:hl7603",
    "//xring-modules/mca_common/driver/mca:sc8315",
    "//xring-modules/mca_common/driver/mca:sc8510",
    "//xring-modules/mca_common/driver/mca:sc8577",
    "//xring-modules/mca_common/driver/mca:sc8581",
    "//xring-modules/mca_common/driver/mca:sc7611",
    "//xring-modules/mca_common/driver/mca:bq27z561",
    "//xring-modules/mca_common/driver/mca:sc9625_comp",
    "//xring-modules/mca_common/driver/mca:mca_business_battery_comp",
    "//xring-modules/mca_common/driver/mca:mca_business_charger_comp",
    "//xring-modules/mca_common/driver/mca:mca_business_misc_comp",
    "//xring-modules/mca_common/driver/mca:mca_strategy_quickchg_comp",
    "//xring-modules/mca_common/driver/mca:mca_strategy_buckchg",
    "//xring-modules/mca_common/driver/mca:mca_charger_thermal",
    "//xring-modules/mca_common/driver/mca:mca_buckchg_jeita",
    "//xring-modules/mca_common/driver/mca:mca_strategy_fg_comp",
    "//xring-modules/mca_common/driver/mca:mca_strategy_fg_class",
    "//xring-modules/mca_common/driver/mca:mca_pd_auth",
    "//xring-modules/mca_common/driver/mca:mca_basic_wireless",
    "//xring-modules/mca_common/driver/mca:mca_quick_wireless",
    "//xring-modules/mca_common/driver/mca:mca_wireless_revchg",
    "//xring-modules/mca_common/driver/mca:mca_platform_base",
    "//xring-modules/mca_common/driver/mca:protocol_pd_manager",
    "//xring-modules/mca_common/driver/mca:ex_pd_protocol",
    "//xring-modules/mca_common/driver/mca:mca_protocol_qc_class",
    "//xring-modules/mca_common/driver/mca:mca_bmd",
    "//xring-modules/mca_common/driver/mca:mca_path_control",
    "//xring-modules/mca_common/driver/mca:mca_lpd_detect",
    "//xring-modules/mca_common/driver/mca:mca_vbat_ovp_monitor",
    "//xring-modules/mca_common/driver/mca:mca_ibat_ocp_monitor",
    "//xring-modules/mca_common/driver/mca:mca_xring_o1_sysfs",
    "//xring-modules/mca_common/driver/mca:mca_subpmic_sysfs",
    "//xring-modules/mca_common/driver/mca:mca_smart_charge",
    "//xring-modules/mca_common/driver/mca:charger_partition",
    "//xring-modules/mca_common/driver/mca:xm_charger",
    "//xring-modules/mca_common/driver/mca:nanosic_platform",
    "//xring-modules/mca_common/driver/mca:xm_battmngr_init",
    "//xring-modules/mca_common/driver/mca:xm_utils",
    "//xring-modules/mca_common/driver/mca:xring_usb_gpio",
    "//xring-modules/mca_common/driver/mca:xm_usb_pri_interface",
    "//xring-modules/mca_common/driver/mca:mca_usb_dp_in",
    "//xring-modules/drivers/bootup_track:xr_bootup_track_stage2",
    "//xring-modules/drivers/cpufreq:cpufreq_xres",
    "//xring-modules/drivers/cpufreq:cpu_stats",

    # lbmnt
    "//xring-modules/drivers/cpu_sched/lbmnt:lbmnt",

    # dvfs-gov
    "//xring-modules/drivers/cpu_sched/dvfs_gov:dvfs-gov",

    # os-cpu qis
    "//xring-modules/drivers/cpu_sched/xiaomi_sched:os_cpu_qi",
    "//xring-modules/drivers/cpu_sched/xiaomi_sched:os_cpu_qs",

    # qis
    # "//xring-modules/drivers/cpu_sched/qis:xr-qi",
    # "//xring-modules/drivers/cpu_sched/qis:xr-qs",

    # npufreq_drv
    "//xring-modules/drivers/npufreq:npu_freq_drv",

    # npufreq_qos
    "//xring-modules/drivers/npufreq:npu_freq_qos",
    "//xring-modules/drivers/cpu_sched/touch_boost:touch_boost",

    # cpucfg
    "//xring-modules/drivers/cpu_sched/cpucfg:xr_cpucfg",

    # cbqc
    "//xring-modules/drivers/cbqc:xr_cbqc",

    # cme
    "//xring-modules/drivers/cme:xr_cme",

    # l3_lp_ctrl
    "//xring-modules/drivers/l3/l3_lp_ctrl:l3_lp_ctrl",
    "//xring-modules/drivers/thermal:gpu_hotplug_cdev",

    # thermal
    "//xring-modules/drivers/thermal:thermal_trace",
    "//xring-modules/drivers/thermal:thermal_passive_policy",

    # bigdata
    "//xring-modules/drivers/bigdata:xr_bigdata",

    "//xring-modules/drivers/gpufreq:xr_gpufreq",

    # usb
    "//xring-modules/drivers/usb:xring_usb_rndis",
    "//xring-modules/drivers/usb:xring_usb_adsp_v2",

    # mtk
    "//xring-modules/drivers/connectivity/mtk/mt6653/connfem:connfem",
    "//xring-modules/drivers/connectivity/mtk/mt6653/conninfra:conninfra",
    "//xring-modules/drivers/connectivity/mtk/mt6653/wlan/core/gen4m:wlan_drv_gen4m_eap_6653",
    "//xring-modules/drivers/connectivity/mtk/mt6653/wlan/adaptor:wmt_chrdev_wifi_connac3",
    "//xring-modules/drivers/connectivity/mtk/mt6653/bt/linux_v2:btmtk_uart_unify",
    "//xring-modules/drivers/modem/mediatek/gps_mi_t9x:gps_scp",
    "//xring-modules/drivers/modem/mediatek/gps_sync_eintcnt:gps_sync_eintcnt",

    # isp
    "//xring-modules/drivers/camera/flash:xrisp_flash",
    "//xring-modules/drivers/camera/flash:sgm37864",
    "//xring-modules/drivers/camera/tof:vi5301",
    "//xring-modules/drivers/camera/xredr:xrisp_edr",
    "//xring-modules/drivers/camera/common:xrisp_com",
    "//xring-modules/drivers/camera/pmic/ldo:xrisp_ldo",
    "//xring-modules/drivers/camera/xrisp:xrisp_regulator",
    "//xring-modules/drivers/camera/xrisp:xrisp_clk",
    "//xring-modules/drivers/camera/xrisp:xr_isp_onetrack",

    # mpam
    "//xring-modules/drivers/cpu_sched/mpam:xring_mpam",

    # sr
    "//xring-modules/drivers/pm:xring_sys_pm",
    "//xring-modules/drivers/pm_comm:xr_pm_comm",

    # dse
    "//xring-modules/drivers/dse:dse",

    # avs
    "//xring-modules/drivers/cpu_sched/avs:xring_avs",

    # gic_routing
    "//xring-modules/drivers/cpu_sched/gic_routing:gic_routing",

    # cpuidle
    "//xring-modules/drivers/cpuidle:xr_cpuidle",

    # nt_touch
    "//xring-modules/drivers/nt_touch:nt_touch",

    # i2c_dev
    "//xring-modules/drivers/i2c_dev:i2c_dev",

    # spidev
    "//xring-modules/drivers/spidev:spidev",

    # pwm
    "//xring-modules/drivers/pwm:xring_pwm",

    # hpc
    "//xring-modules/drivers/hpc/o3:hpc_mbox",
    "//xring-modules/drivers/hpc/o3:hpc_boot",
    "//xring-modules/drivers/hpc/o3:hpc_rpc",
    "//xring-modules/drivers/hpc/o3:hpc_xrp_boot",
    "//xring-modules/drivers/hpc/o3:hpc_xrp_task",

    # gpu
    "//xring-modules/drivers/gpu/arm/avalon_r56p0-15bet0:mali_kbase",

    # synaptics_tcm2
    "//xring-modules/drivers/synaptics_tcm2:xr_synaptics_tcm2",

    # i3c
    "//xring-modules/drivers/i3c:xring_i3c",

    # spi
    "//xring-modules/drivers/spi:xr_spi_mmio",
    "//xring-modules/drivers/dsu_pmu:dsu_pmu",

    # vpu
    "//xring-modules/drivers/video/vdec:xring_vdec",
    "//xring-modules/drivers/video/venc:xring_venc",
    "//xring-modules/drivers/video/xring_vpu_memmap:xring_vpu_memmap",

    # modem
    "//xring-modules/drivers/modem/T9X/mediatek/gpio_sap_ctrl:gpio_sap_ctrl",
    "//xring-modules/drivers/modem/T9X/mediatek/thinmd_exception:thinmd_exception",
    "//xring-modules/drivers/modem/T9X/mediatek/wwan:wwan_gpio_pwrctl",
    "//xring-modules/drivers/modem/T9X/mediatek/wwan:tmi3",
    "//xring-modules/drivers/modem/T9X/mediatek/wwan:tmi3_pcie",

    # l3_devfreq
    "//xring-modules/drivers/l3/l3_devfreq:l3_devfreq",

    # profile_monitor
    "//xring-modules/drivers/profile_monitor:xr_ip_freq_trace",

    # nv
    "//xring-modules/drivers/nv:xr_nv",

    # bcl - cpu hotplug vote
    "//xring-modules/drivers/bcl:bcl",

    # audio
    "//xring-modules/drivers/sound:xring_audio_asoc",
    "//xring-modules/drivers/sound:xring_audio_hw_third",
    "//xring-modules/drivers/sound:xring_audio_hw_soc",

    # 32 bit
    "//xring-modules/drivers/tango:tango32",

    # kernel_guardian
    "//xring-modules/drivers/kernel_guardian:kernel_guardian",

    # migt
    "//xring-modules/drivers/migt:migt",
]

# LHASA Specific Modules
LHASA_MODULES = [
    # touch
    "//xring-modules/touch_driver/q18/xiaomi:xiaomi_touch_lhasa",
    "//xring-modules/touch_driver/q18/nt38xxx:nt38900_touch",
]

def get_ddk_modules(variant):
    modules = BASE_MODULES + LHASA_MODULES
    return modules

def get_gki_modules(variant):
    modules = GKI_MODULES
    return modules
