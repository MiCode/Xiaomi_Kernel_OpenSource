""" This file is for clock attributes descript """
import enum
import os
import typing
import myexcel


class ClockMux:
    """
    describe mux necessary attributes and function
    """
    def __init__(self):
        self.name = ""
        self.mux_sel_arrayname = ""
        self.mux_selstring: typing.List[str] = []
        self.regname = "errorregname"
        self.mux_bitshift = "errorbitshift"
        self.mux_bitwidth = -1
        self.selexpression = 'errorselexpression'

    def get_mux_name(self, muxselexpression: str, muxname: str):
        """ gen mux name from excel sheet """
        if "?" in muxselexpression:
            sel0 = str(muxselexpression).split('\n')
            sel1 = sel0[0].split('?')
            muxselexpression = sel1[1]
        self.selexpression = muxselexpression
        if muxname:
            self.name = muxname
        else:
            genmuxname = muxselexpression.replace("sel_", "")
            if (not genmuxname.endswith("_sw")) and (not genmuxname.endswith("_mux")):
                self.name = genmuxname + "_mux"
            else:
                self.name = genmuxname
        self.mux_sel_arrayname = self.name + '_sels'

    def get_mux_regname_bitshift_width(self, filetree: myexcel.Filetree, curexcel: myexcel.ReggenExcel):
        """ get mux regname、bitshift、width marco form header file """
        curexcel.headerfile = open(filetree.filetreename + "/" + curexcel.cursubsys + ".h", 'r', encoding="utf-8")
        if not curexcel.headerfile:
            print("Can't open header file" + curexcel.cursubsys + ".h")
            return
        lines = curexcel.headerfile.readlines()
        for line in lines:
            index = line.find('_' + self.selexpression.upper() + "_MASK")
            if index != -1:
                macros = line.split(' ')
                reg_mux_name_marco = macros[1]
                regname_marcoindex = reg_mux_name_marco.find('_' + self.selexpression.upper() + "_MASK")
                self.regname = reg_mux_name_marco[0:regname_marcoindex].lower()
                self.mux_bitwidth = int(macros[-2])
                self.mux_bitshift = self.regname.upper() + "_" + self.selexpression.upper() + "_SHIFT"
                break
            if "typedef" in line:
                print("get_mux_regname: Can't find " + self.name + " in " + curexcel.cursubsys + ".h")
                break
        curexcel.headerfile.close()

    def get_mux_selarray(self, rawselstr: str):
        """get mux parents name array """
        arr = rawselstr.split('\n')
        for selstr in arr:
            if ':' in selstr:
                self.mux_selstring.append(selstr[2:])
            else:
                self.mux_selstring.append(selstr)

    def gen_mux_register_code(self, filetree: myexcel.Filetree):
        """ gen mux register code and write it into output file """
        filetree.gen_cfile.writelines("\tg_hws[XR_" + self.name.upper()
                                      + '] = devm_xr_clk_hw_mux(dev, "' + self.name
                                      + '",' + ' base + ' + self.regname.upper()
                                      + ', ' + self.mux_bitshift
                                      + ', ' + self.mux_bitwidth.__str__()
                                      + ', CLK_MUX_HIWORD_MASK, '
                                      + self.mux_sel_arrayname
                                      + ', ARRAY_SIZE('
                                      + self.mux_sel_arrayname + '));\n')
        filetree.gen_hfile.writelines('#define\tXR_' + self.name.upper()
                                      + '\t\t\t' + filetree.g_clocknum.__str__() + '\n')
        filetree.g_clocknum += 1
        filetree.gen_selfile.writelines('\nstatic const char *' + self.mux_sel_arrayname + '[] = {\n')
        for parent in self.mux_selstring:
            filetree.gen_selfile.writelines('\t"' + parent + '",')
        filetree.gen_selfile.writelines('\n};\n')
        print("Generate clock register code: " + self.name)


class ClockGate:
    """
    describe a gate necessary attributes and function
    specially, this gate is different from sc_gt
    """
    def __init__(self, clkname: str, clk_parent: str):
        self.name = clkname.replace("gt_", "")
        self.parentname = clk_parent
        self.regname = "errorregname"
        self.gt_bitmask = "errorbitmask"
        self.gt_bitshift = 'errorbishift'
        self.expression = "errorname"

    def get_gt_regname_bitmask(self, filetree: myexcel.Filetree,
                               curexcel: myexcel.ReggenExcel):
        """ get clk_gate regname、bitshift and bitmask marco form header file """
        curexcel.headerfile = open(filetree.filetreename + "/" + curexcel.cursubsys + ".h", 'r', encoding="utf-8")
        if not curexcel.headerfile:
            print("Can't open header file" + curexcel.cursubsys + ".h")
            return
        lines = curexcel.headerfile.readlines()
        for line in lines:
            index = line.find(self.expression.upper())
            if index != -1:
                # we may find a sc_gt_clkname in header,that is not
                # what we want, find a gt_clkname that whole match
                if "_SC_GT_" in line:
                    continue
                macros = line.split(' ')
                gt_regname_marco = macros[1]
                if '_ini' in line:
                    self.expression = self.expression + '_ini'
                regname_marcoindex = gt_regname_marco.find('_' + self.expression.upper() + "_SHIFT")
                if regname_marcoindex == -1:
                    continue
                self.regname = gt_regname_marco[0:regname_marcoindex]
                self.gt_bitshift = self.regname + '_' + self.expression.upper() + '_SHIFT'
                self.gt_bitmask = '(1UL << ' + self.gt_bitshift + ')'
                break
            if "typedef" in line:
                print("Can't find " + "gt_" + self.name.replace("_gt", "")
                                    + " reg offset in " + curexcel.cursubsys + ".h")
                break
        curexcel.headerfile.close()

    def gen_gt_register_code(self, filetree: myexcel.Filetree):
        """ gen clk_gate register code and write it into output file """
        filetree.gen_cfile.writelines("\tg_hws[XR_" + self.name.upper()
                            + '] = devm_xr_clk_hw_gt(dev, "'
                            + self.name.replace('gt_', '') + '", "'
                            + self.parentname + '", NULL, ' + 'base, '
                            + self.regname.upper() + ", "
                            + self.gt_bitmask.upper() + ', 0, 0);\n')
        filetree.gen_hfile.writelines('#define\tXR_' + self.name.upper()
                            + '\t\t\t' + filetree.g_clocknum.__str__() + '\n')
        filetree.g_clocknum += 1
        print("Generate clock register code: " + self.name)


class ClockScgate:
    """
    describe a sc_gate(gate before divider) necessary attributes
    and function. Specially,sc_gt is different from class gate
    """
    def __init__(self, clkname: str, clk_parent: str):
        self.name = clkname.replace("sc_gt_", "") + "_sc_gt"
        self.parentname = clk_parent
        self.regname = "errorregname"
        self.scgt_bitshift = "errorbitshift"

    def get_scgt_regname_bitshift(self, filetree: myexcel.Filetree, curexcel: myexcel.ReggenExcel):
        """ get clk_scgate regname、bitshift marco form header file """
        curexcel.headerfile = open(filetree.filetreename + "/" + curexcel.cursubsys + ".h", 'r', encoding="utf-8")
        if not curexcel.headerfile:
            print("Can't open header file" + curexcel.cursubsys + ".h")
            return
        lines = curexcel.headerfile.readlines()
        scgt_expression = "sc_gt_" + self.name.replace("_sc_gt", "")
        # sometimes the scgtname contains with "_div" in regfile
        # but not exists in header file
        if "_div" in scgt_expression:
            scgt_expression = scgt_expression.replace("_div", "")
        for line in lines:
            index = line.find('_' + scgt_expression.upper() + '_')
            if index != -1:
                macros = line.split(' ')
                scgt_regname_marco = macros[1]
                regname_marcoindex = scgt_regname_marco.find('_' + scgt_expression.upper() + "_")
                self.regname = scgt_regname_marco[0:regname_marcoindex].lower()
                if "_DIV" in line:
                    self.scgt_bitshift = self.regname.upper() + '_' + scgt_expression.upper() + '_DIV_SHIFT'
                else:
                    self.scgt_bitshift = self.regname.upper() + '_' + scgt_expression.upper() + '_SHIFT'
                break
            if "typedef" in line:
                print("get_scgt_regname: Can't find " + self.name + " in " + curexcel.cursubsys + ".h")
                break
        curexcel.headerfile.close()

    def gen_scgt_register_code(self, filetree: myexcel.Filetree):
        """ gen clk_scgate register code and write it into output file """
        filetree.gen_cfile.writelines("\tg_hws[XR_" + self.name.upper()
                          + '] = devm_xr_clk_hw_scgt(dev, "' + self.name
                          + '", "' + self.parentname + '",' + ' base + '
                          + self.regname.upper() + ', ' + self.scgt_bitshift
                          + ', CLK_GATE_HIWORD_MASK);\n')
        filetree.gen_hfile.writelines('#define\tXR_' + self.name.upper()
                          + '\t\t\t' + filetree.g_clocknum.__str__() + '\n')
        filetree.g_clocknum += 1
        print("Generate clock register code: " + self.name)


class DividerType(enum.IntEnum):
    """ the occ is considered as a fixed factor that factor is 1 """
    NONE = 0
    DYN = 1
    FIX = 2
    VIRTUAL = 3


class ClockDivider:
    """
    describe a divider necessary attributes and function
    we need its parent and max div factor
    """
    def __init__(self, parent: str, max_n: int):
        self.name = ""
        self.regname = "errorregname"
        self.parentname = parent
        self.div_type = DividerType.NONE
        self.default_div = -1
        self.max_div = max_n
        self.div_bitshift = "errorbitshift"
        self.div_bitwidth = -1

    def get_div_name(self, divexpression: str, divname: str):
        """ gen divider name from excel sheet """
        if divname:
            self.name = divname
        else:
            if divexpression.count("div") == 1:
                self.name = divexpression.replace("div_", "") + "_div"
            else:
                self.name = divexpression.replace("div_", "")

    def get_div_regname_bitshift_and_bitwidth(self, filetree: myexcel.Filetree, curexcel: myexcel.ReggenExcel):
        """ get clk_divider regname、bitshift and bitwidth marco form header file """
        curexcel.headerfile = open(filetree.filetreename + "/" + curexcel.cursubsys + ".h", 'r', encoding="utf-8")
        if not curexcel.headerfile:
            print("Can't open header file" + curexcel.cursubsys + ".h")
            return
        lines = curexcel.headerfile.readlines()
        # some clock end with '_div1' ,we can't replace
        # this suffix with other name,replace it only if suffix='_div'
        if self.name.endswith("_div"):
            divepression = 'div_' + self.name.replace("_div", "")
        else:
            divepression = 'div_' + self.name
        for line in lines:
            index = line.find('_' + divepression.upper() + "_MASK")
            if index != -1:
                macros = line.split(' ')
                reg_div_name_marco = macros[1]
                regname_marcoindex = reg_div_name_marco.find('_' + divepression.upper() + "_MASK")
                self.regname = reg_div_name_marco[0:regname_marcoindex].lower()
                self.div_bitwidth = int(macros[-2])
                self.div_bitshift = self.regname.upper() + '_' + divepression.upper() + "_SHIFT"
                break
            if "typedef" in line:
                print("get_div_regname: Can't find " + self.name + " in " + curexcel.cursubsys + ".h")
                break
        curexcel.headerfile.close()

    def gen_div_register_code(self, filetree: myexcel.Filetree):
        """ generate clk_divider register code and write it into output file """
        if self.div_type == DividerType.FIX:
            filetree.gen_cfile.writelines("\tg_hws[XR_" + self.name.upper()
                                  + '] = devm_xr_clk_hw_fixed_factor(dev, "'
                                  + self.name + '", "' + self.parentname
                                  + '", 1, '
                                  + self.default_div.__str__() + ');\n')
            filetree.gen_hfile.writelines('#define\tXR_' + self.name.upper()
                            + '\t\t\t' + filetree.g_clocknum.__str__() + '\n')
            filetree.g_clocknum += 1
        elif self.div_type == DividerType.DYN:
            filetree.gen_cfile.writelines("\tg_hws[XR_" + self.name.upper()
                          + '] = devm_xr_clk_hw_divider(dev, "' + self.name
                          + '", "' + self.parentname + '",' + ' base + '
                          + self.regname.upper() + ', ' + self.div_bitshift
                          + ", " + self.div_bitwidth.__str__()
                          + ', CLK_DIVIDER_HIWORD_MASK);\n')
            filetree.gen_hfile.writelines('#define\tXR_' + self.name.upper()
                          + '\t\t\t' + filetree.g_clocknum.__str__() + '\n')
            filetree.g_clocknum += 1
        elif self.div_type == DividerType.VIRTUAL:
            # virtual node -> fix_factor: mult = div = 1
            filetree.gen_cfile.writelines("\tg_hws[XR_" + self.name.upper()
                      + '] = devm_xr_clk_hw_fixed_factor(dev, "' + self.name
                      + '", "' + self.parentname + '", 1, 1);\n')
            filetree.gen_hfile.writelines('#define\tXR_' + self.name.upper()
                          + '\t\t\t' + filetree.g_clocknum.__str__() + '\n')
            filetree.g_clocknum += 1
            print("Generate clock register code: " + self.name)
        else:
            filetree.gen_cfile.writelines("\tERROR: fail to gen divider:" + self.name + '\n')


def gen_clocktree_register_file(filetree: myexcel.Filetree):
    """
    crate three files to output the clk register code
    """
    # create a dir path "/out" for new files
    if not os.path.exists(filetree.filetreename + '/out'):
        os.mkdir(filetree.filetreename + '/out')
    # create a file clk_xring_o1.c , writing register code in this file.
    filetree.gen_cfile = open(filetree.filetreename + "/out/clk_xring_o1.c", 'w', encoding="utf-8")
    filetree.gen_cfile.writelines("\n/* ======== Generated Register Code Start,Do not modify by hand! ======== */\n\n")

    # create a header file   xr-o1-clock.h  to write clkname marco
    filetree.gen_hfile = open(filetree.filetreename + "/out/xr-o1-clock.h", 'w', encoding="utf-8")
    filetree.gen_hfile.writelines("\n/* ======== Generated XR_CLK_ID Start,Do not modify by hand! ======== */\n\n")

    # create a file to save mux parents arrys,
    # needs to copy it to clk_xring_o1.c by hand
    filetree.gen_selfile = open(filetree.filetreename + "/out/clk_xring_o1_sel.c", 'w', encoding="utf-8")
    filetree.gen_selfile.writelines("\n/* ======== Generated Mux Sel Array START,Do not modify by hand! ======== */\n")

    # process reggen file one by one
    for curexcel in filetree.excel_list:
        myexcel.process_a_reggen_file(filetree, curexcel)

    # gen code ending info
    filetree.gen_cfile.writelines("\n /* ======== Generated Register Code End,Do not modify by hand! ======== */\n\n")
    filetree.gen_hfile.writelines('#define\tXR_CLK_END\t\t\t' + filetree.g_clocknum.__str__() + '\n')
    filetree.gen_hfile.writelines("\n /* ======== Generated XR_CLK_ID End,Do not modify by hand! ======== */\n")
    filetree.gen_selfile.writelines("\n /* ======== Generated Mux Sel Array End,Do not modify by hand! ======== */\n")

    filetree.gen_hfile.close()
    filetree.gen_cfile.close()
    filetree.gen_selfile.close()
