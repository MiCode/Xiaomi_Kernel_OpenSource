# -*- coding: utf-8 -*-
import logging
import os
import re
import time

log_res_folder = 'log_parse_result'
file_handler = None

def tool_log_init(log_path=log_res_folder):
    """
    Initialize logging
    """
    # Get logger
    logger = logging.getLogger("tmi_log")
    # Set log level
    logger.setLevel(logging.DEBUG)

    return logger

def remove_last_log(folder=log_res_folder):
    """
    :function: delete previously generated log files
    :return: -
    """
    date_pattern = re.compile(r'^\d{14}\.log$')
    files = os.listdir(folder)

    for filename in files:
        if date_pattern.match(filename):
            rmfile_path = os.path.join(folder, filename)
            try:
                os.remove(rmfile_path)
            except WindowsError:
                pass


def add_log_console_handler(logger):
    # Set output formatter for console
    console_handler = logging.StreamHandler()
    console_handler.setLevel(logging.INFO)
    console_handler.setFormatter(logging.Formatter('[%(asctime)s] {%(filename)s:%(lineno)d} %(levelname)s - %(message)s',
                                                   datefmt='%Y-%m-%d %H:%M:%S'))
    logger.addHandler(console_handler)
    return

def reset_log_file_handler(logger):
    global file_handler

    if file_handler is not None:
        logger.removeHandler(file_handler)
        file_handler.close()
        remove_last_log(log_res_folder)
    log_file = "{}.log".format(time.strftime('%Y%m%d%H%M%S'))
    log_file_path = os.path.join(os.curdir, os.path.join(log_res_folder, log_file))
    file_handler = logging.FileHandler(log_file_path, mode='a')
    file_handler.setLevel(logging.DEBUG)
    file_handler.setFormatter(logging.Formatter('%(asctime)s - %(levelname)s - %(filename)s - %(message)s'))
    logger.addHandler(file_handler)
    return

if __name__ == '__main__':
    log = tool_log_init()
    log.info('test1')
