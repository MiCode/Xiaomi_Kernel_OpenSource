""" This file is for processing reggen excel"""
import typing
import os
from openpyxl.reader.excel import ExcelReader
import clocktree


class Filetree:
    """
    each dictionary instantiate an object of this class type
    specially,it's a global object while tool exists.
    """
    def __init__(self, dicpath: str):
        self.filetreename = dicpath
        self.excel_list: typing.List[ReggenExcel] = []
        self.allfiles: typing.List[str] = []
        self.gen_cfile = None
        self.gen_hfile = None
        self.gen_selfile = None
        self.g_clocknum = 0


class ReggenExcel:
    """
    this class describe an Excel we are going to deal with
    every excel instantiate an object of this class type
    """
    def __init__(self, dictionary: str, filename: str):
        self.dictionarypath = dictionary    # file dictionary
        self.filename = filename            # file name
        self.reader = None                  # file reader handler
        self.excel = None                   # current reggen_excel handler
        self.cursheet = None                # current sheet handler
        self.sysnames: typing.Dict = {}     # current reggen_excel contains subsys and its include file status
        self.sys_start_row: typing.Dict = {}  # every subsys start row number
        self.cursubsys = ""                 # current processing subsysname
        self.headerfile = None              # current processing subsys header file handler
        self.available_sys_count = 0
        self.onesheetonly = False           # if this excel contains a 'clk_ret_gen' sheet,we could read it only


def update_reggen_needs_includefile_exists(filetree: Filetree, curexcel: ReggenExcel):
    """
    if crg include file exists,update its status in filetree object
    :param filetree: this is an object of input dictionary
    :param curexcel: processing excel handler
    :return: none
    """
    if 0 == len(curexcel.sysnames):
        return
    for sysname in curexcel.sysnames.keys():
        if sysname + '.h' in filetree.allfiles or \
                sysname + '_crg.h' in filetree.allfiles:
            curexcel.sysnames[sysname] = True
            curexcel.available_sys_count += 1
        else:
            print("Can't find " + sysname + " include file in " + curexcel.dictionarypath)
    # add to processing list only if subsys include file exists
    if curexcel.available_sys_count > 0:
        filetree.excel_list.append(curexcel)
    else:
        print(curexcel.filename + " is lack of information to generate code!")


def get_subsysname_in_reggenfile(filetree: Filetree, curexcel: ReggenExcel):
    """
    get the sysname from reggen excel sheet[A:]
    :param filetree: this is an object of input dictionary
    :param curexcel: processing excel handler
    :return:NA
    """
    for row_in_sheet in range(7, curexcel.cursheet.max_row):
        sysname = curexcel.cursheet['A' + str(row_in_sheet)].value
        # add sysname and its include file exists status
        if sysname:
            curexcel.sys_start_row.update({sysname: row_in_sheet})
            curexcel.sysnames.update({sysname: False})
    return update_reggen_needs_includefile_exists(filetree, curexcel)


def get_subsysname_by_reggenfilename(filetree: Filetree, curexcel: ReggenExcel):
    """
    get the sysname from excel file name,use for file contains secondary subsystem.
    :param filetree: this is an object of input dictionary
    :param curexcel: processing excel handler
    :return: NA
    """
    filename_notail = curexcel.filename.replace('.xlsx', '')
    filename = filename_notail.lower()
    strs = filename.split('_')
    filename_set = {'xring_o1', 'crg', 'clkrst', 'gen'}
    sysnames = list(set(strs) - filename_set)
    for sysname in sysnames:
        if '&' in sysname:
            sysname_sp = sysname.split('&')
            for name in sysname_sp:
                curexcel.sysnames.update({name: False})
        else:
            curexcel.sysnames.update({sysname: False})
    return update_reggen_needs_includefile_exists(filetree, curexcel)


def find_sys_include_file(filetree: Filetree, dictionarypath: str, filename: str):
    """
    find sys header file form input dictionary path
    :param filetree: this is an object of input dictionary
    :param dictionarypath: path contains reggen file and header file
    :param filename:reggen file name
    :return:NA
    """
    filename_c = dictionarypath + '/' + filename
    try:
        with open(filename_c, 'r',  encoding="utf-8") as file_try:
            file_try.close()
    except PermissionError:
        return
    myexcel = ReggenExcel(dictionarypath, filename)
    myexcel.reader = ExcelReader(filename_c, read_only=True)
    myexcel.reader.read()
    myexcel.excel = myexcel.reader.wb
    for sheetname in myexcel.excel.sheetnames:
        if sheetname == "clk_rst_gen":
            myexcel.onesheetonly = True
            myexcel.cursheet = myexcel.excel[sheetname]
    if myexcel.onesheetonly:
        get_subsysname_in_reggenfile(filetree, myexcel)
    else:
        get_subsysname_by_reggenfilename(filetree, myexcel)


def analysis_reggen_and_include_file(dictionarypath: str):
    """
    import reggen file and find include file in input dictionary path
    if no available reggen file or has no subsys include file, return
    """
    filetree = Filetree(dictionarypath)
    filetree.allfiles = os.listdir(dictionarypath)
    for filename in filetree.allfiles:
        if filename.endswith('.xlsx'):
            print(filename + " is found!")
            find_sys_include_file(filetree, dictionarypath, filename)
    return filetree


def gen_clk_register_code_oneline(filetree: Filetree, curexcel: ReggenExcel, cur_row: int):
    """
    According to the gen file, gen clk register code here one by one.
    process one line to gen clock node by order:
        sc_gt -> div -> mux -> occ(virtual div) -> gt
    """
    clktype = curexcel.cursheet['D' + str(cur_row)].value
    if clktype == "Input":
        return

    # get all clk name info
    clockname = curexcel.cursheet['C' + str(cur_row)].value
    if not clockname:
        return

    source = curexcel.cursheet['E' + str(cur_row)].value
    scgt_name = curexcel.cursheet['F' + str(cur_row)].value
    div_expression = curexcel.cursheet['I' + str(cur_row)].value
    mux_expression = curexcel.cursheet['Q' + str(cur_row)].value
    occ_type = curexcel.cursheet['V' + str(cur_row)].value
    gt_name = curexcel.cursheet['X' + str(cur_row)].value

    latest_clock = source    # refresh it after registered a clock

    if scgt_name:
        if "sc_gt" in str(scgt_name):
            new_scgt = clocktree.ClockScgate(scgt_name, latest_clock)
            new_scgt.get_scgt_regname_bitshift(filetree, curexcel)
            new_scgt.gen_scgt_register_code(filetree)
            latest_clock = new_scgt.name
        else:
            new_gt = clocktree.ClockGate(scgt_name, latest_clock)
            new_gt.expression = scgt_name
            new_gt.get_gt_regname_bitmask(filetree, curexcel)
            new_gt.gen_gt_register_code(filetree)
            latest_clock = new_gt.name

    if div_expression:
        div_type = curexcel.cursheet['J' + str(cur_row)].value
        dft_default_div = curexcel.cursheet['L' + str(cur_row)].value
        max_div = curexcel.cursheet['N' + str(cur_row)].value
        divname = curexcel.cursheet['O' + str(cur_row)].value

        new_div = clocktree.ClockDivider(latest_clock, int(max_div))
        if div_type == "DIV_DYN":
            new_div.div_type = clocktree.DividerType.DYN
        elif div_type == "DIV_FIX":
            new_div.div_type = clocktree.DividerType.FIX
        else:
            new_div.div_type = clocktree.DividerType.NONE
        # when div_type is DIV_FIX, we need to register its default factor
        if dft_default_div:
            new_div.default_div = int(dft_default_div)
        else:
            new_div.default_div = int(max_div)
        # gen div info then gen div register code
        new_div.get_div_name(div_expression, divname)
        new_div.get_div_regname_bitshift_and_bitwidth(filetree, curexcel)
        new_div.gen_div_register_code(filetree)
        latest_clock = new_div.name

    if mux_expression:
        mux_name = curexcel.cursheet['U' + str(cur_row)].value
        mux_rawselstr = curexcel.cursheet['P' + str(cur_row)].value
        # gen mux info then gen mux register code
        new_mux = clocktree.ClockMux()
        if clktype == 'Middle' and (not occ_type) and (not gt_name):
            new_mux.get_mux_name(mux_expression, clockname)
        else:
            new_mux.get_mux_name(mux_expression, mux_name)
        new_mux.get_mux_regname_bitshift_width(filetree, curexcel)
        new_mux.get_mux_selarray(mux_rawselstr)
        new_mux.gen_mux_register_code(filetree)
        latest_clock = new_mux.name

    if occ_type:
        occ_clkname = curexcel.cursheet['W' + str(cur_row)].value
        if occ_clkname:
            virtualname = occ_clkname
        else:
            if clockname.endswith("_ini"):
                virtualname = clockname
            else:
                virtualname = clockname + "_ini"
        new_virtual_div = clocktree.ClockDivider(latest_clock, 1)
        new_virtual_div.name = virtualname
        new_virtual_div.div_type = clocktree.DividerType.VIRTUAL
        new_virtual_div.gen_div_register_code(filetree)
        latest_clock = new_virtual_div.name

    if gt_name:
        # when the last gt exists, gen its name same with "clockname"
        new_gt = clocktree.ClockGate(gt_name.replace("_ini", ""), latest_clock)
        new_gt.expression = gt_name
        new_gt.get_gt_regname_bitmask(filetree, curexcel)
        new_gt.gen_gt_register_code(filetree)
        latest_clock = new_gt.name


    # this clock has no clock,soure and ouput linked directly,
    # create a virtual clk node to link them
    if latest_clock == source:
        new_virtual_div = clocktree.ClockDivider(latest_clock, 1)
        new_virtual_div.div_type = clocktree.DividerType.VIRTUAL
        new_virtual_div.get_div_name("errorname", clockname)
        new_virtual_div.gen_div_register_code(filetree)
        latest_clock = new_virtual_div.name


def gen_subsys_reminder_info(filetree:Filetree, curexcel:ReggenExcel, prefix: str = '\n\t '):
    """gen a reminder infomation for a new sys"""
    filetree.gen_cfile.writelines(prefix + "/*****" + curexcel.cursubsys.upper() + "*****/\n")


def process_onesheetonly_output(filetree: Filetree, curexcel: ReggenExcel, sysname: str, max_row: int):
    """
    process the sheet that contains 'clk_rst_gen' sheet
    """
    if not curexcel.sysnames[sysname]:
        return
    curexcel.cursubsys = sysname
    gen_subsys_reminder_info(filetree, curexcel)
    for cur_row in range(curexcel.sys_start_row[sysname], max_row):
        cursys = curexcel.cursheet['A' + str(cur_row)].value
        if cursys and cursys != sysname:
            break
        gen_clk_register_code_oneline(filetree, curexcel, cur_row)


def process_file_onesheet(filetree:Filetree, curexcel: ReggenExcel):
    """
    process a sheet to gen clk code
    :param curexcel: current gen excel to process
    :return: NA
    """
    max_row = curexcel.cursheet.max_row
    if curexcel.onesheetonly:
        for sysname in curexcel.sysnames.keys():
            process_onesheetonly_output(filetree, curexcel, sysname, max_row)
    else:
        gen_subsys_reminder_info(filetree, curexcel)
        for cur_row in range(7, max_row):
            gen_clk_register_code_oneline(filetree, curexcel, cur_row)


def multisheets_onesheet_is_available(curexcel: ReggenExcel, sheetname: str):
    """
    judging the Excel which contains secondary sys is available or not
    """
    ret = False
    # ignore this sheet if it's a demo
    if 'demo' in sheetname:
        return ret
    curexcel.cursheet = curexcel.excel[sheetname]
    for sysname in curexcel.sysnames.keys():
        if sysname in sheetname:
            curexcel.cursubsys = sysname
            ret = True
    return ret


def process_file_multisheets(filetree:Filetree, curexcel: ReggenExcel):
    """
    when gen_file has multiple sheet available to
    gen clk register code,process them one by one
    :param curexcel: current gen excel to process
    :return: NA
    """
    for sheetname in curexcel.excel.sheetnames:
        ret = multisheets_onesheet_is_available(curexcel, sheetname)
        a1_val = str(curexcel.cursheet['A1'].value)
        if ret and 'ClockResetGeneratorTool' in a1_val:
            process_file_onesheet(filetree, curexcel)


def process_a_reggen_file(filetree: Filetree, curexcel: ReggenExcel):
    """
    process a reggen file from filetree,it ought to be a Excel file
    """
    print("File:" + curexcel.filename + " is processing...")
    if curexcel.onesheetonly:
        process_file_onesheet(filetree, curexcel)
    else:
        process_file_multisheets(filetree, curexcel)
    print("File:" + curexcel.filename + " process done!")
    curexcel.reader.archive.close()
