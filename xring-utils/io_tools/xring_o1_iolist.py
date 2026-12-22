
import re

LIMITED_FUNCS = 8
SOC_NAME = "xring_o1"
TEMPLATE_HEADER_FNAME = "./xring_o1_template.h"

TILE_TYPE = {
    "PERIL_IOC": 0,
    "PERIR_IOC": 1,
    "CSI_IOC": 2,
    "PERI_IOM": 3,
    "LPIS_IOC": 4,
    "LPIS_IOM": 5,
    "HSS2_IOC": 6,
    "HSS2_IOM": 7,
}

FILTER_FUNC_LIST = [
    "I2C",
    "I3C",
    "I2S",
    "UART",
    "SPI",
    "DDIC",
    "EMMC",
    "PDM",
    "PCIE",
    "JTAG"
]

class Pad:
    def __init__(self, pad_name, power_domain, pad_type,
                 config_addr, mux_addr, func_list, n_valid_funcs):
        """
        Initialize a Pad object.

        :param pad_name: The name of the pad.
        :param power_domain: The power domain of the pad.
        :param config_addr: The configuration address of the pad.
        :param mux_addr: The multiplexer address of the pad.
        :param func_list: The list of functions for the pad.
        :param n_valid_funcs: The number of valid functions for the pad.
        """
        if len(func_list) != LIMITED_FUNCS:
            raise ValueError(f"function size must be {LIMITED_FUNCS}, "
                             f"func_list length is {len(func_list)}")
        self.pad_name = pad_name
        self.power_domain = power_domain
        self.pad_type = pad_type
        self.addr_cfg = int(config_addr, 0)
        self.addr_mux = int(mux_addr, 0)
        self.func_list = func_list
        self.generic_func_list = [None] * 8
        self.nfuncs = n_valid_funcs
        self.tile_cfg = 0
        self.tile_mux = 0

        _, ioc_domain = self.power_domain.split(',')
        self.set_tile_values(ioc_domain)
        self.set_addr_gpio()

    def set_tile_values(self, ioc_domain):
        """
        Set the tile values based on the ioc_domain.

        :param ioc_domain: The ioc_domain of the pad.
        """
        if ioc_domain == "peril":
            self.tile_cfg = TILE_TYPE["PERIL_IOC"]
            self.tile_mux = TILE_TYPE["PERI_IOM"]
        elif ioc_domain == 'perir':
            self.tile_cfg = TILE_TYPE["PERIR_IOC"]
            self.tile_mux = TILE_TYPE["PERI_IOM"]
        elif ioc_domain == 'lpis':
            self.tile_cfg = TILE_TYPE["LPIS_IOC"]
            self.tile_mux = TILE_TYPE["LPIS_IOM"]
        elif ioc_domain == 'csi':
            self.tile_cfg = TILE_TYPE["CSI_IOC"]
            self.tile_mux = TILE_TYPE["PERI_IOM"]
        elif ioc_domain == 'hss2':
            self.tile_cfg = TILE_TYPE["HSS2_IOC"]
            self.tile_mux = TILE_TYPE["HSS2_IOM"]

    def set_addr_gpio(self):
        """
        Set the addr_gpio value based on the pad_name.
        """
        if self.pad_name.startswith("PAD_GPIO_"):
            _, gpio = self.pad_name.split('PAD_GPIO_')
            gpio = int(gpio)
            if gpio >= 0 and gpio <= 80:
                self.addr_gpio = gpio * 4
            elif gpio >= 81 and gpio <= 170:
                self.addr_gpio = (gpio - 81) * 4
            elif gpio >= 171 and gpio <= 176:
                self.addr_gpio = (gpio - 171) * 4
            elif gpio >= 177 and gpio <= 182:
                self.addr_gpio = (gpio - 177) * 4
            elif gpio >= 183 and gpio <= 234:
                self.addr_gpio = (gpio - 183) * 4


class IOList:
    def __init__(self, ngpios, pads, nfuncs):
        """
        Initialize an IOList object.

        :param ngpios: The number of GPIOs.
        :param pads: The list of Pad objects.
        :param nfuncs: The number of functions.
        """
        self.ngpios = ngpios
        self.pads = pads
        self.unique_funcs = []
        self.pin_groups = {}

    def insert_pad(self, pad):
        """
        Insert a Pad object into the IOList.

        :param pad: The Pad object to be inserted.
        """
        pattern = r"(\w+?)(_\d)?_\w+"
        if pad.pad_name.startswith("PAD_GPIO_"):
            num = int(pad.pad_name[-3:])
            pad.pad_name = f"{pad.pad_name[:-3]}{num}"
            self.ngpios += 1
            self.process_gpio_pad(pad, pattern)
        elif pad.pad_name.startswith("PAD_UART5"):
            self.process_uart5_pad(pad, pattern)

        self.unique_funcs = sorted(set(self.unique_funcs))
        self.pin_groups = dict(sorted(self.pin_groups.items()))
        self.pads.append(pad)

    def process_gpio_pad(self, pad, pattern):
        """
        Process a GPIO pad and update unique_funcs and pin_groups.

        :param pad: The Pad object to be processed.
        :param pattern: The regex pattern to match function names.
        """
        for i, func_name in enumerate(pad.func_list):
            if func_name and func_name not in self.unique_funcs \
                    and not func_name.startswith("GPIO_"):
                self.update_unique_funcs_and_pin_groups(pad,
                                                i, func_name, pattern, True)

    def process_uart5_pad(self, pad, pattern):
        """
        Process a UART5 pad and update unique_funcs and pin_groups.

        :param pad: The Pad object to be processed.
        :param pattern: The regex pattern to match function names.
        """
        for i, func_name in enumerate(pad.func_list):
            if func_name and func_name not in self.unique_funcs \
                    and not func_name.startswith("UART5"):
                self.update_unique_funcs_and_pin_groups(pad,
                                                i, func_name, pattern, False)

    def update_unique_funcs_and_pin_groups(self, pad,
                                    i, func_name, pattern, add_pin_group):
        """
        Update unique_funcs and pin_groups based on the given function name.

        :param pad: The Pad object to be processed.
        :param i: The index of the function in the func_list.
        :param func_name: The function name to be processed.
        :param pattern: The regex pattern to match function names.
        """
        added = False
        for prefix in FILTER_FUNC_LIST:
            if func_name.startswith(prefix):
                match = re.match(pattern, func_name)
                if match:
                    res = match.group(1)
                    if match.group(2):
                        res += match.group(2)
                    if res not in self.pin_groups:
                        self.pin_groups.update({res: []})
                    if add_pin_group:
                        self.pin_groups[res].append(pad.pad_name)
                    self.unique_funcs.append(res)
                    pad.generic_func_list[i] = res
                    added = True
        if not added:
            self.update_pin_groups_for_non_matched_functions(pad, i, func_name)

    def update_pin_groups_for_non_matched_functions(self, pad, i, func_name):
        """
        Update pin_groups for non-matched functions.

        :param pad: The Pad object to be processed.
        :param i: The index of the function in the func_list.
        :param func_name: The function name to be processed.
        """
        if func_name.startswith("TRACE"):
            func_name = "TRACE"
            if func_name not in self.pin_groups:
                self.pin_groups.update({func_name: []})
            self.pin_groups[func_name].append(pad.pad_name)
        else:
            self.pin_groups.update({func_name: [pad.pad_name]})
        self.unique_funcs.append(func_name)
        pad.generic_func_list[i] = func_name
