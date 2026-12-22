# -*- coding: utf-8 -*-
import datetime
import re

from common.tmi_logger import *

time_fmt = "%Y-%m-%d %H:%M:%S.%f"
# create log parse result folder
if not os.path.exists(log_res_folder):
    os.mkdir(log_res_folder)
# delete last log file
remove_last_log(log_res_folder)
log = tool_log_init(log_res_folder)

def remove_invisible_chars(invisible_chars):
    """
    :param invisible_chars: Invisible characters
    :return: Visible character
    """
    visible_chars = ''
    for x in invisible_chars:
        if x != '\n' and not x.isprintable():
            visible_chars += ''
        else:
            visible_chars += x
    return visible_chars

def get_kernel_monotonic_clock_wall_time_map_info(file_name):
    """
        :param file_name:source file name
        :return: time, timestamp
        """
    time_str = []
    with open(file_name, 'r', encoding='UTF-8', errors='ignore') as obj_f:
        for line in obj_f:
            res_obj = re.search(r'android time', line)
            if res_obj is None:
                continue
            else:
                time_str.append(line)
        if len(time_str) == 0:
            log.error("error! no android time!")
            return None, None, None
        try:
            for idx in range(len(time_str)):
                obj_str = time_str[-1 - idx]
                timestamp_obj = re.findall(r'\[\s*(\d+\.\d+)\s*\]', obj_str)
                try:
                    timestamp = float(timestamp_obj[0])
                except IndexError:
                    timestamp = None
                log.info("timestamp = {} type{}".format(timestamp, type(timestamp)))

                time_obj = re.search(r'.*UTC', obj_str)
                match_str = re.search(r'\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d+', time_obj.group())
                if match_str is None:
                    if idx == len(time_str) - 1:
                        log.error("Failed to find timstamp<->utc_time")
                        return None, None, None
                    continue
                utc_time = datetime.datetime.strptime(match_str.group(), time_fmt)
                log.info(f"utc_time = {utc_time}")
                log.info(f"timestamp = {timestamp}")
                begin_time_info = "[{}], [{}]".format(match_str, timestamp)
                break
        except Exception as err:
            log.error('error [{}]'.format(err))
            return None, None, None
        return utc_time, timestamp, begin_time_info


def has_wall_time(line):
    # Create a regex pattern to match the dates
    date_pattern = r"""
        (^[A-Z][a-z]*\s*\d{1,2}\s*\d{2}:\d{2}:\d{2}\b) |
        ([A-Z][a-z]{2}\s[A-Z][a-z]{2}\s+\d{1,2}\s\d{2}:\d{2}:\d{2}\s\d{4})
    """
    # Find all the date strings that matches the pattern
    matched_dates = re.search(date_pattern, line, re.VERBOSE)
    if matched_dates:
        return matched_dates
    else:
        return None


def get_enum_value(data, enum_name_lst, key):
    for enum_name in enum_name_lst:
        # Check if enum_name exists in data['Enums']
        if enum_name in data['Enums']:
            enum_dict = data['Enums'][enum_name]
            # Check if key exists in the enum dictionary
            if key in enum_dict:
                return True, enum_dict[key]
        else:
            return False, f"Enum {enum_name} not found"
    return False, f"Key {key} not found in any provided enums"


class ParamConfig:
    _instance = None
    _initialized = False

    def __new__(cls, *args, **kwargs):
        if not cls._instance:
            cls._instance = super(ParamConfig, cls).__new__(cls, *args, **kwargs)
        return cls._instance

    def __init__(self):
        if not self._initialized:
            self.param = list()
            self._initialized = True
