# SPDX-License-Identifier: GPL-2.0

DTC_INCLUDE += $(ROOT_DIR)/xring-modules/include

# Project-level DTC flags for xring_o3.
# 直接加在 dtstree Makefile 里走 kbuild 标准 DTC_FLAGS 路径,
# 避免依赖 bazel sandbox env 透传。

# 把这些 warning 升级成 error,作为防回归红线 (沿用旧版 xring-utils 集合)。
# 注意:
#   - reg_format 当前 codebase 还有 9 处真违规 (xring_o3_cpu.dtsi 等),
#     这里暂不升级,仍以 warning 形式保留可见性,等修完再加 -Ereg_format。
#   - avoid_default_addr_size 已经被下方 -Wno- 抵消,这里就不重复声明。
DTC_FLAGS += -Eranges_format \
             -Epci_bridge \
             -Espi_bus_bridge \
             -Eunit_address_format \
             -Echosen_node_stdout_path \
             -Eduplicate_label \
             -Egpios_property \
             -Einterrupt_provider \
             -Egraph_nodes \
             -Egraph_child_address \
             -Egraph_port \
             -Egraph_endpoint \
             -Ei2c_bus_bridge \
             -Edma_ranges_format \
             -Eclocks_property \
             -Ecooling_device_property \
             -Edmas_property \
             -Ehwlocks_property \
             -Einterrupts_extended_property \
             -Eio_channels_property \
             -Eiommus_property \
             -Emboxes_property \
             -Emsi_parent_property \
             -Emux_controls_property \
             -Ephys_property \
             -Epower_domains_property \
             -Epwms_property \
             -Eresets_property \
             -Esound_dai_property \
             -Ethermal_sensors_property \
             -Ealias_paths

# 抑制 dtc 中真没价值的噪声 (历史遗留命名风格、内核早期不严格的属性等)。
DTC_FLAGS += -Wno-pci_device_bus_num \
             -Wno-pci_device_reg \
             -Wno-i2c_bus_reg \
             -Wno-spi_bus_reg \
             -Wno-simple_bus_reg \
             -Wno-unit_address_vs_reg \
             -Wno-deprecated_gpio_property \
             -Wno-interrupts_property \
             -Wno-avoid_unnecessary_addr_size \
             -Wno-avoid_default_addr_size \
             -Wno-unique_unit_address \
             -Wno-status_is_string \
             -Wno-graph_child_address \
             -Wno-alias_paths \
             -Wno-interrupt_map \
             -Wno-node_name_chars_strict \
             -Wno-property_name_chars_strict

# Enable symbol generation for base DTBs (required for runtime overlay application)
DTC_FLAGS_soc/xring_o3_basic := -@

# # Xring_o3 basic
dtb-y += soc/xring_o3_basic.dtb

## UDP
dtb-y += overlay/udp/udp_phone/xring_o3_udp_phone_overlay.dtbo
dtb-y += overlay/udp/udp_pad/xring_o3_udp_pad_overlay.dtbo

# # PRODUCT DTB overlay##
dtb-y += overlay/product/phone/phone_q18/xring_o3_q18_phone_overlay.dtbo
dtb-y += overlay/product/pad/pad_q81a/xring_o3_q81a_pad_overlay.dtbo
dtb-y += overlay/product/phone/phone_q1/xring_o3_q1_phone_overlay.dtbo
