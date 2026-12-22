""" import excel script myexcel.py and clock gen core file clocktree.py"""
import os
import signal
import sys
import clocktree
import myexcel


def sig_handler():
    """ exit if an error happened """
    print('User interrupt process, Bye~')
    sys.exit(0)


if __name__ == '__main__':
    signal.signal(signal.SIGINT, sig_handler)
    print("Copyright (C) 2022-2023 XiaoMi, Inc.")
    print("Wiki: https://xiaomi.f.mioffice.cn/file/boxk4wlV8E3uCxRUR4KRmL7utyh")
    print("Any feedback, contact shushuai@xiaomi.com please.")
    while True:
        DictionaryPath = input('Input directory path where reggen_excel & header file locate:')
        if len(DictionaryPath) < 3:
            continue

        if not os.path.exists(DictionaryPath):
            print('Dictionary path: ' + DictionaryPath + ' not exist!')
            continue

        if os.path.isdir(DictionaryPath):
            filetree = myexcel.analysis_reggen_and_include_file(DictionaryPath)
            if len(filetree.excel_list) == 0:
                print("No available reggen file or header file,please check!")
                continue
            clocktree.gen_clocktree_register_file(filetree)
