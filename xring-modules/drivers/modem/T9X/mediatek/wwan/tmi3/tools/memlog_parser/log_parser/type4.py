# -*- coding: utf-8 -*-
import pytz

from common.util import *


def get_type(log_file):
    """
    :param log_file: logs need to be parsed
    :return: type4 object
    """
    with open(log_file, 'r', encoding='UTF-8', errors='ignore') as f:
        for line in f:
            if re.search("<\d+>\[\s*\d+\.\d+\]\[\s*T\d+\]", line):
                log_path = log_file
                return Type4(log_path)
    return None


class Type4:
    """
    <6>[  106.432188][  T211] wdtk-0: [name:aee_hangdet&][thread:211]
     2023-04-11 08:27:11.956216 UTC;android time 2023-04-11 16:27:11.956216
    """

    def __init__(self, path):
        self.priority = 2
        self.path = path
        self.name = 'type4'
        self.logger = log
        self.type = "kerlog_android"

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

    def get_timezone(self):
        with open(self.path, 'r', encoding='UTF-8', errors='ignore') as soc_f:
            for str_info in soc_f:
                res_obj = re.search(r'timezone.*', str_info)
                if res_obj is not None:
                    self.logger.info("res_obj = {}".format(res_obj))
                    result_timezone = res_obj.group().split(":")[1]
                    return result_timezone
            return None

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
