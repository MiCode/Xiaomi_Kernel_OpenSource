"""
io_convert_header.py

This script generates a pinctrl header file for the xring_o1 SoC based on the
provided JSON file containing pad and function information.
"""


import json
import os
import shutil

from xring_o1_iolist import *

class IOConvertor:
    def __init__(self):
        self.iolist = IOList(0, [], 0)

    def parse_json_file(self, fname: str) -> None:
        with open(fname) as json_file:
            data = json.load(json_file)

        pads = data["pads"]
        for pad_name, pad_info in pads.items():
            func_list, n_valid_func = self.extract_func_list(pad_info)
            power_domain = pad_info.get("powerDomain")
            config_addr = pad_info.get("addrCfg")
            mux_addr = pad_info.get("addrMux")
            pad_type = pad_info.get("padType")

            new_pad = Pad(pad_name, power_domain, pad_type, config_addr, mux_addr,
                          func_list, n_valid_func)
            self.iolist.insert_pad(new_pad)

    def extract_func_list(self, pad_info):
        func = pad_info.get("func")
        func_list = [None] * LIMITED_FUNCS
        for func_id, func_info in func.items():
            func_id = int(func_id)
            if func_info is not None:
                sig = func_info["sig"]
                sig_name = sig["name"]
                func_list[func_id] = sig_name
        nfunc = sum(1 for item in func_list if item is not None)
        return func_list, nfunc

    def generate_header(self, header_fname: str) ->None:
        out = os.path.splitext(os.path.basename(header_fname))[0]
        ext = os.path.splitext(TEMPLATE_HEADER_FNAME)[1]
        new_header = os.path.join(os.path.dirname(header_fname), out) + ext

        shutil.copyfile(TEMPLATE_HEADER_FNAME, new_header)

        with open(new_header, "a") as out_file:

            # define struct pinctrl_pin_desc xring_o1_pins
            out_file.write(f"\nstatic const struct pinctrl_pin_desc {SOC_NAME}_pins[] = {{\n")
            i = 0
            for pad in self.iolist.pads:
                if pad.pad_name.startswith("PAD_GPIO_"):
                    out_file.write(f'\tPINCTRL_PIN({i}, "{pad.pad_name}"),\n')
                    i += 1
            for pad in self.iolist.pads:
                if not pad.pad_name.startswith("PAD_GPIO_"):
                    out_file.write(f'\tPINCTRL_PIN({i}, "{pad.pad_name}"),\n')
                    i += 1
            out_file.write("};\n\n")

            # define XR_GPIO_PINS
            for i in range(self.iolist.ngpios):
                out_file.write(f"DECLARE_XR_GPIO_PINS({i});\n")

            # define dedicated IO PINS, not GPIO
            i += 1
            for pad in self.iolist.pads:
                if not pad.pad_name.startswith("PAD_GPIO_"):
                    out_file.write(f"static const unsigned int {pad.pad_name}_PINS[] = {{ {i} }};\n")
                    i += 1
            out_file.write("\n")

            # define FUNCTIONS ENUM
            out_file.write(f"enum {SOC_NAME}_function {{\n")
            out_file.write("\tXR_MUX_GPIO,\n")
            for func in self.iolist.unique_funcs:
                out_file.write(f"\tXR_MUX_{func.upper()},\n")
            # dummy function enum
            out_file.write("\tXR_MUX__,\n")
            out_file.write("};\n\n")

            # define char *const gpio_groups[]
            out_file.write("static const char * const GPIO_GROUPS[] = {\n\t")
            pad_names = []
            for i, pad in enumerate(self.iolist.pads, start=0):
                if pad.pad_name.startswith("PAD_GPIO_"):
                    if i % 4 != 1:
                        pad_names.append(", ")
                    pad_names.append(f'"{pad.pad_name}"')

                    if i % 4 == 0:
                        pad_names.append(",\n\t")

            out_file.write("".join(pad_names))
            out_file.write("\n};\n\n")

            # define others char *const xxx_func_groups[]
            for group in self.iolist.pin_groups:
                out_file.write(f"static const char * const {group.upper()}_GROUPS[] = {{\n\t")
                pad_names = []
                for i, pad in enumerate(self.iolist.pin_groups[group], start=1):
                    if i % 4 != 1:
                        pad_names.append(", ")
                    pad_names.append(f'"{pad}"')
                    if i % 4 == 0 and pad != self.iolist.pin_groups[group][-1]:
                            pad_names.append(",\n\t")

                out_file.write("".join(pad_names))
                out_file.write("\n};\n\n")

            # define const struct xr_function xring_o1_funtions[]
            out_file.write(f"static const struct xr_function {SOC_NAME}_functions[] = {{\n")
            out_file.write(f"\tFUNCTION(GPIO),\n")
            for func in self.iolist.unique_funcs:
                out_file.write(f"\tFUNCTION({func.upper()}),\n")
            out_file.write("};\n\n")

            # define cosnt struct xr_pingroup xring_o1_groups[]
            out_file.write(f"static const struct xr_pingroup {SOC_NAME}_groups[] = {{\n")
            gpio_num = 0
            for pad in self.iolist.pads:
                if not pad.pad_name.startswith("PAD_GPIO_"):
                    continue
                line_head = []
                line_funcs = []
                line_head.append(f"\tGPIO_PINGROUP({gpio_num}, {pad.pad_type}, {pad.tile_cfg}, {pad.tile_mux}, ")
                line_head.append(f"{pad.addr_cfg}, {pad.addr_mux},")

                for i, f in enumerate(pad.generic_func_list[1:]):
                    if f is not None:
                        line_funcs.append(f"{f.upper()}")
                    else:
                        line_funcs.append("_")
                    if i != 6:
                        line_funcs.append(", ")

                line_head = "".join(line_head)
                line_funcs = "".join(line_funcs)
                if len(line_head) + len(line_funcs) >= 90:
                    line_head += "\n"
                    line_funcs = "\t\t" + line_funcs
                else:
                    line_head += " "
                out_file.write(line_head)
                out_file.write(line_funcs)
                out_file.write("),\n")
                gpio_num += 1

            for pad in self.iolist.pads:
                if not pad.pad_name.startswith("PAD_GPIO_") and not pad.pad_name.startswith("PAD_UART5_"):
                    out_file.write(f"\tDEDICATED_PINGROUP({pad.pad_name}, {pad.pad_type}, {pad.tile_cfg}, {pad.tile_mux}, {pad.addr_cfg}, {pad.addr_mux}),\n")

            for pad in self.iolist.pads:
                if pad.pad_name.startswith("PAD_UART5"):
                    out_file.write(f"\tUART5_PINGROUP({pad.pad_name}, {pad.pad_type}, {pad.tile_cfg}, {pad.tile_mux}, {pad.addr_cfg}, {pad.addr_mux},\n\t\t")
                    for i, f in enumerate(pad.generic_func_list[:]):
                        if f is not None:
                            out_file.write(f"{f.upper()}")
                        else:
                            out_file.write("_")
                        if i != 7:
                            out_file.write(", ")
                    out_file.write("),\n")
            out_file.write("};\n\n")

            #define xring_o1_tiles
            out_file.write(f"static const char * const {SOC_NAME}_tiles[] = {{\n")
            for key in TILE_TYPE:
                out_file.write(f"\t\"{key}\",\n")
            out_file.write("};\n\n")


            # define soc_data
            out_file.write(f"static const struct xr_pinctrl_soc_data {SOC_NAME}_pctrl_data = {{\n")
            out_file.write(f"\t.pins = {SOC_NAME}_pins,\n")
            out_file.write(f"\t.npins = ARRAY_SIZE({SOC_NAME}_pins),\n")
            out_file.write(f"\t.functions = {SOC_NAME}_functions,\n")
            out_file.write(f"\t.nfunctions = ARRAY_SIZE({SOC_NAME}_functions),\n")
            out_file.write(f"\t.groups = {SOC_NAME}_groups,\n")
            out_file.write(f"\t.ngroups = ARRAY_SIZE({SOC_NAME}_groups),\n")
            out_file.write(f"\t.ngpios = {self.iolist.ngpios},\n")
            out_file.write(f"\t.gpio_func = 0,\n")
            out_file.write(f"\t.tiles = {SOC_NAME}_tiles,\n")
            out_file.write(f"\t.ntiles = ARRAY_SIZE({SOC_NAME}_tiles),\n")
            out_file.write("};\n\n")

            # define pinctrl_probe function
            out_file.write(f"static int {SOC_NAME}_pinctrl_probe(struct platform_device *pdev)\n")
            out_file.write(f"{{\n\treturn xr_pinctrl_probe(pdev, &{SOC_NAME}_pctrl_data);\n}};\n\n")

            # define of_match
            out_file.write(f"static const struct of_device_id {SOC_NAME}_pinctrl_of_match[] = {{\n")
            out_file.write(f'\t{{ .compatible = "xr,{SOC_NAME}-pinctrl",}},\n')
            out_file.write("\t{ },\n")
            out_file.write("};\n\n")

            #define platform_driver
            out_file.write(f"static struct platform_driver {SOC_NAME}_pinctrl_driver = {{\n")
            out_file.write("\t.driver = {\n")
            out_file.write(f"\t\t.name = \"{SOC_NAME}-pinctrl\",\n")
            out_file.write(f"\t\t.of_match_table = {SOC_NAME}_pinctrl_of_match,\n")
            out_file.write("\t},\n")
            out_file.write(f"\t.probe = {SOC_NAME}_pinctrl_probe,\n}};\n\n")

            #define module init and exit
            out_file.write(f"static int __init {SOC_NAME}_pinctrl_init(void)\n")
            out_file.write(f"{{\n\treturn platform_driver_register(&{SOC_NAME}_pinctrl_driver);\n}}\n")
            out_file.write(f"arch_initcall({SOC_NAME}_pinctrl_init);\n\n")
            out_file.write(f"static void __exit {SOC_NAME}_pinctrl_exit(void)\n")
            out_file.write(f"{{\n\treturn platform_driver_unregister(&{SOC_NAME}_pinctrl_driver);\n}}\n")
            out_file.write(f"module_exit({SOC_NAME}_pinctrl_exit);\n\n")

            #define License
            out_file.write(f"MODULE_DEVICE_TABLE(of, {SOC_NAME}_pinctrl_of_match);\n");
            out_file.write("MODULE_DESCRIPTION(\"XRing Pinctrl Driver\");\n")
            out_file.write("MODULE_LICENSE(\"GPL v2\");\n")


    def debug_iolist(self, debug_select):
        if debug_select >= 1:
            print(f"Total GPIO nums: {self.iolist.ngpios}")
        if debug_select >= 2:
            print("Pads number: ", len(self.iolist.pads))
            for pad in self.iolist.pads:
                print(f"Pad name: {pad.pad_name}, "
                      f"PowerDomain: {pad.power_domain}, "
                      f"gpio_addr: {pad.addr_gpio}",
                      f"config_addr: {pad.addr_cfg}, "
                      f"mux_addr: {pad.addr_mux}")
                print(f"nfuncs: {pad.nfuncs}, {pad.func_list}")
        if debug_select >= 3:
            print("Unique function list number: ", len(self.iolist.unique_funcs))
            for func in self.iolist.unique_funcs:
                print(func)



