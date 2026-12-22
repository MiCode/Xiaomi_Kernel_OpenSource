# -*- coding: utf-8 -*-
import pytz

from common.util import *


def get_type(log_file):
    """
    :param log_file: logs need to be parsed
    :return: type5 object
    """
    with open(log_file, 'r', encoding='UTF-8', errors='ignore') as f:
        for line in f:
            if re.search("^\[\s*\d+\.\d+\s*\]\s*\[T\d+\]", line):
                log_path = log_file
                return Type5(log_path)
    return None


class Type5:
    """
    [  829.738550] [T302958] mtk8250_uart_hub_dev0_set_tx_request: set res status as 1
    """

    def __init__(self, path):
        self.priority = 3
        self.path = path
        self.name = 'type5'
        self.begin_time_info = ''
        self.logger = log
        self.type = "kerlog_aee"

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

    @staticmethod
    def get_time_with_timezone(utc_date, time_zone):
        """
        :param utc_date: utc time
        :param time_zone: Time zone
        :return:The time zone for the utc time
        """
        utc = pytz.utc
        utc_loc_time = utc.localize(utc_date)
        timezone_time = utc_loc_time.astimezone(time_zone).strftime(time_fmt)
        return timezone_time