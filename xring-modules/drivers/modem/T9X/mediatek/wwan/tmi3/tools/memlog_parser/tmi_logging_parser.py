# -*- coding: utf-8 -*-

import argparse
import sys

from common.param_handler import *
from common.tmi_database import *
from common.ui import *
from common.util import *

def process_with_cmd_line(parser, args):
    if args.output_dir is None:
        set_file_path()
    else:
        set_file_path(os.path.normpath(args.output_dir))
    log.info("tool_version = '{}".format(tool_version))

    logs_list, timezone, adjust_time, event_cfg, db_version = process_param_from_cmdline(parser, args)
    param_error = (
        logs_list is None and
        timezone is None and
        adjust_time is None and
        event_cfg is None and
        db_version is None
    )
    if param_error:
        return -1

    ret = process_log(logs_list, timezone, adjust_time, event_cfg, db_version)
    return ret

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=tool_version)
    parser.add_argument('-f', '--log_file_path', required=False, default=None, nargs='+', type=str,
                        help='support multiple files and folders')
    parser.add_argument('-t', '--time_zone', required=False, default=None,
                        help=("time zone [China: Asia/Shanghai] [India: Asia/Calcutta]"
                              " [Finland: Europe/Helsinki] [America: US/Eastern]"))
    parser.add_argument('-e', '--event_trace_database', required=False, default=None, nargs='+', type=str,
                        help='support event_trace xml & kernel module *.ko')
    parser.add_argument('-a', '--adjust_time', required=False, default=None, type=float,
                        help='time zones that require manual adjustment.Expected unit: hours.')
    parser.add_argument('-d', '--device', type=str,
                        help='Specify the device type for additional enum (e.g., pcie, sdio)')
    parser.add_argument('-o', '--output_dir', required=False, default=None, type=str,
                        help='Specify output directory')
    args = parser.parse_args()

    no_args = (
        args.log_file_path is None and
        args.time_zone is None and
        args.event_trace_database is None and
        args.adjust_time is None and
        args.device is None and
        args.output_dir is None
    )
    if no_args:
        if sys.platform.startswith("win"):
            ui = LogParseUI(tool_version, log)
            ui.mainloop()
            sys.exit(0)
        else:
            parser.print_help()
            sys.exit(-1)
    add_log_console_handler(log)
    reset_log_file_handler(log)
    ret = process_with_cmd_line(parser, args)
    if ret < 0:
        sys.exit(-1)
    sys.exit(0)
