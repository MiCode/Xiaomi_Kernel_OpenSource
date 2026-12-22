# -*- coding: utf-8 -*-
from common.util import *


def get_type(log_file):
    """
    :param log_file: logs need to be parsed
    :return: type3 object
    """
    with open(log_file, 'r', encoding='UTF-8', errors='ignore') as f:
        for line in f:
            if re.search("[A-Z][a-z]{2}\s[A-Z][a-z]{2}\s+\d{1,2}\s\d{2}:\d{2}:\d{2}\s\d{4}", line):
                log_path = log_file
                return Type3(log_path)
    return None


class Type3:
    """
    Fri Dec  1 08:01:48 2023 kern.info kernel:
    [    0.000000] -(0)[0:swapper]Booting Linux on physical CPU 0x0000000000 [0x412fd050]
    """

    def __init__(self, path):
        self.priority = 4
        self.path = path
        self.name = 'type3'
        self.logger = log
        self.type = "logread_openwrt"

    def get_monotonic_clock_wall_time_map(self):
        """
        :return: time, timestamp, begin_time_info
        """
        # get time rule
        self.logger.info("get monotonic clock ......")
        wall_time, timestamp, begin_time_info = get_kernel_monotonic_clock_wall_time_map_info(self.path)
        if wall_time and timestamp:
            return wall_time, timestamp, begin_time_info
        else:
            return None, None, None

    @staticmethod
    def get_monotonic_clock(line):
        return re.findall(r'\[\s*(\d+\.\d+)\s*\]', line)
