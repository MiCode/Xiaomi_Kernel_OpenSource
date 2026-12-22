# -*- coding: utf-8 -*-
import pytz

from common.util import *


def get_type(log_file):
    """
    :param log_file: logs need to be parsed
    :return: type1 object
    """
    with open(log_file, 'r', encoding='UTF-8', errors='ignore') as f:
        for line in f:
            if re.search("\[\s*\d+\.\d+\s*\]\(\d+\)", line):
                log_path = log_file
                return Type1(log_path)
    return None


class Type1:
    """
    [  632.054356](1)[3798:fsm_evt_thread7][FSM][mtk_fsm_switch_state][755]:Fsm pre notifier(4) processed time :0(ms)
    """

    def __init__(self, path):
        self.priority = 7
        self.path = path
        self.name = 'type1'
        self.event_trace_cfg = None
        self.logger = log
        self.type = "tmilog"

    def get_monotonic_clock_wall_time_map(self):
        """
        :return: time, timestamp, begin_time_info
        """
        # get time rule
        self.logger.info("get monotonic clock ......")
        with open(self.path, 'r', encoding='UTF-8',errors='ignore') as obj_f:
            time_str = None
            for line in obj_f:
                line = remove_invisible_chars(line)
                res_obj = re.match(r'\[.*?],\[.*?]', line)
                if res_obj is None:
                    continue
                else:
                    time_str = res_obj.group()
                    break
            if time_str is None:
                self.logger.error(f"{self.name} can't get wall time!")
                return None, None, None
            time_group = time_str.split(r",")
            if len(time_group[0]) < 27 and len(time_group[1]) < 14:
                self.logger.error(" timestamp length error!")
                return None, None, None
            self.logger.info("time_str = {}".format(time_str))
            utc_time = datetime.datetime.strptime(time_group[0][1:-1], time_fmt)
            timestamp = float(time_group[1][1:-1])
            self.logger.info(f"utc_time = {utc_time}")
            self.logger.info(f"timestamp = {timestamp}")
            return utc_time, timestamp, time_str

    @staticmethod
    def local_timezone():
        """
        :function: get timezone
        :return: transformed timezone
        """
        now = datetime.datetime.now()
        current_tz = now.astimezone().tzinfo
        return current_tz

    @staticmethod
    def get_monotonic_clock(line):
        return re.findall(r'\[\s*(\d+\.\d+)\s*\]', line)

    def set_event_trace(self, cfg_path):
        self.event_trace_cfg = cfg_path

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
