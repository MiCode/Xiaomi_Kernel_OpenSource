# -*- coding: utf-8 -*-
from common.util import *


def get_type(log_file):
    """
    :param log_file: logs need to be parsed
    :return: type2 object
    """
    with open(log_file, 'r', encoding='UTF-8', errors='ignore') as f:
        for line in f:
            if re.search(r"^[A-Z][a-z]*\s*\d{1,2}\s*\d{2}:\d{2}:\d{2}\b", line):
                log_path = log_file
                return Type2(log_path)
    return None


class Type2:
    """
    Dec 13 15:27:44 PCTestBox kernel: [10290.467532] [PORT_IO][common_close] Close port ADB
    """

    def __init__(self, path):
        self.priority = 5
        self.path = path
        self.name = 'type2'
        self.filter_parse = True
        self.logger = log
        self.type = "syslog_ubuntu"

    def get_monotonic_clock_wall_time_map(self):
        """
        :return: time, timestamp, begin_time_info
        """
        # get time rule
        self.logger.info("get monotonic clock ......")
        """
        :param file_name:source file name
        :return: time, timestamp, begin_time_info
        """
        time_line = None
        with open(self.path, 'r', encoding='UTF-8', errors='ignore') as obj_f:
            for line in obj_f:
                if len(line) == 0:
                    continue
                time_str = has_wall_time(line)
                if time_str:
                    time_line = line
                    break
        if not time_line:
            self.logger.error("error! can't get syslog wall time!")
            return None, None, None
        try:
            # Assume the current year is used
            current_year = datetime.datetime.now().year
            log_time_str = f"{current_year} " + time_line[:15]  # This grabs "Feb 22 21:19:37"
            log_datetime = datetime.datetime.strptime(log_time_str, '%Y %b %d %H:%M:%S')
            utc_time = log_datetime.strftime('%Y-%m-%d %H:%M:%S.%f')
            utc_time = log_datetime.strptime(utc_time, '%Y-%m-%d %H:%M:%S.%f')
            timestamp_obj = re.findall(r'\[\s*(\d+\.\d+)\s*\]', time_line)
            timestamp = float(timestamp_obj[0])
            begin_time_info = "[{}], [{}]".format(utc_time, timestamp)
            self.logger.info(f"utc_time = {utc_time}")
            self.logger.info(f"timestamp = {timestamp}")
        except Exception as err:
            self.logger.error('error [{}]'.format(err))
            return None, None, None
        return utc_time, timestamp, begin_time_info

    @staticmethod
    def get_monotonic_clock(line):
        return re.findall(r'\[\s*(\d+\.\d+)\s*\]', line)
