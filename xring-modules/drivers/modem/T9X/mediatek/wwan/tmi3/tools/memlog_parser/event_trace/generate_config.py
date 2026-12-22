# -*- coding: utf-8 -*-
import xml.dom.minidom
import xml.etree.ElementTree as EleTree
from elftools.elf.elffile import ELFFile
from common.util import *

bypass_enum_lst = ["EXTERN_EVT_TYPE"]

class ElfStructureParser:
    def __init__(self):
        self.Endian = None
        self.even_trace_enum = dict()
        self.event_structs = dict()
        self.even_trace_is_exist = False
        self.elffiles = list()
        self.event_trace_struct_names = list()
        self.version = ""
        self.version_flag = False
        param_cfg = ParamConfig()
        self.even_trace_enum_name_lst = param_cfg.param

    def get_db_version(self, die):
        """
        @function: get db version from elf config
        @param content: elf file content
        """
        for child in die.iter_children():
            if child.tag == 'DW_TAG_enumerator':
                enumerator_name = self.get_type_name(child)
                if "MEMLOG_EVENT_VERSION" == enumerator_name and child.attributes.get("DW_AT_const_value"):
                    enumerator_value = child.attributes['DW_AT_const_value'].value
                    self.version = str(enumerator_value).strip()
                    self.version_flag = True
                    break

    @staticmethod
    def get_type_name(die):
        """
        @function: get type name of DIE
        @param die: debugging information entry object
        @return:type name
        """
        while die.tag == 'DW_TAG_array_type':
            die = die.get_DIE_from_attribute('DW_AT_type')
        if 'DW_AT_name' in die.attributes:
            return die.attributes['DW_AT_name'].value.decode('utf-8')
        else:
            return 'unnamed'

    def parse_file(self, file_list):
        """
        @function:main function to get elffile information
        @param file_list: elf file list
        @return:
        """
        last_endian = None
        current_endian = None
        for filename in file_list:
            f = open(filename, 'rb')
            elffile = ELFFile(f)
            if not elffile.has_dwarf_info():
                log.warning('File has no DWARF info.')
                return False

            # Get the endianness from the ELF header
            endianness = elffile.little_endian
            if endianness:
                current_endian = "little"
            else:
                current_endian = "big"
            if last_endian:
                if current_endian != last_endian:
                    log.warning(f"{filename} has different endian with other files.")
                    return False
            last_endian = current_endian

            dwarfinfo = elffile.get_dwarf_info()
            self.elffiles.append({"file": f, "dwarf": dwarfinfo})
            self.get_trace_event_enum(dwarfinfo)
        self.Endian = current_endian

        if not self.even_trace_is_exist:
            log.warning("can't find key enum,exit parse.")
            return False

        for dwarffile in self.elffiles:
            self.process_dwarf(dwarffile["dwarf"])
            # close elffile object after get info
            dwarffile["file"].close()

        return True

    def process_dwarf(self, dwarfinfo):
        """
        @function: find structure info by enum member
        @param dwarfinfo: dwarf information
        @return:
        """
        for comp_unit in dwarfinfo.iter_CUs():
            for die in comp_unit.iter_DIEs():
                if die.tag == 'DW_TAG_structure_type':
                    self.process_struct(die)

    def get_trace_event_enum(self, dwarfinfo):
        """
        @function: get trace event enum information
        @param dwarfinfo: dwarf information
        @return:
        """
        for comp_unit in dwarfinfo.iter_CUs():
            # find key enum
            for die in comp_unit.iter_DIEs():
                if die.tag == 'DW_TAG_enumeration_type':
                    for even_trace_enum_name in self.even_trace_enum_name_lst:
                        self.describe_enum(die, even_trace_enum_name)
                        if even_trace_enum_name in self.even_trace_enum.keys():
                            for enum_member in self.even_trace_enum[even_trace_enum_name]['members'].keys():
                                self.event_trace_struct_names.append(f'event_{enum_member.lower()}')
                            self.even_trace_is_exist = True

    def describe_enum(self, die, filter_enum_name=None):
        """
        @function: find event trace enum
        @param die: debugging information entry object
        @param filter_enum_name: specifies the enum name
        @return:
        """
        enum_name = self.get_type_name(die)
        if not self.version_flag and enum_name=="memlog_event_version":
            self.get_db_version(die)


        if filter_enum_name:
            if enum_name != filter_enum_name:
                return

        enum_size = die.attributes.get('DW_AT_byte_size').value
        enumerators = {}

        for child in die.iter_children():
            if child.tag == 'DW_TAG_enumerator':
                enumerator_name = self.get_type_name(child)
                enumerator_value = child.attributes['DW_AT_const_value'].value
                if enumerator_name in bypass_enum_lst:
                    continue
                enumerators[enumerator_name] = enumerator_value
        self.even_trace_enum[enum_name] = {'size': enum_size, 'members': enumerators}

    def process_struct(self, die, filter_structure_name=None):
        """
        @function: find event trace structure information
        @param die: debugging information entry object
        @param filter_structure_name: specifies the structure name
        @return:
        """
        struct_name = self.get_type_name(die)
        if struct_name not in self.event_trace_struct_names and not filter_structure_name:
            return

        if struct_name in self.event_structs.keys():
            return

        self.event_structs[struct_name] = {"size": 0, "members": []}
        for child in die.iter_children():
            child_info = dict()
            if child.tag == 'DW_TAG_member':
                member_name = self.get_type_name(child)
                member_type_die = child.get_DIE_from_attribute('DW_AT_type')

                if member_type_die.tag == 'DW_TAG_array_type':
                    array_type_die = member_type_die
                    while array_type_die.tag == 'DW_TAG_array_type':
                        array_type_die = array_type_die.get_DIE_from_attribute('DW_AT_type')
                    if array_type_die.tag == 'DW_TAG_structure_type':
                        array_type_name = self.get_type_name(array_type_die)
                        self.process_struct(array_type_die, array_type_name)

                if 'DW_AT_data_member_location' in child.attributes:
                    member_offset = child.attributes['DW_AT_data_member_location']
                    child_info['offset'] = member_offset.value
                child_info['name'] = member_name
                child_info = self.get_type_die_info(member_type_die, child_info)

                if "struct" == child_info['type']:
                    self.process_struct(member_type_die, member_name)

                if 'DW_AT_bit_size' in child.attributes:
                    bit_size_attr = child.attributes.get('DW_AT_bit_size')
                    bit_offset_attr = child.attributes.get('DW_AT_data_bit_offset')
                    if bit_size_attr:
                        bit_size = bit_size_attr.value
                        bit_offset = bit_offset_attr.value if bit_offset_attr else 0
                        child_info['bit_count'] = bit_size
                        child_info['bit_offset'] = bit_offset

            if 'DW_AT_byte_size' in die.attributes:
                self.event_structs[struct_name]['size'] = die.attributes.get('DW_AT_byte_size').value
                self.event_structs[struct_name]['members'].append(child_info)
            else:
                continue

    def get_type_die_info(self, die, child_info):
        """
        @function: get structure detail information by tag
        @param die: debugging information entry object
        @param child_info: structure member details
        @return: structure type & child DIE info
        """
        if die is None:
            return child_info
        if die.tag == 'DW_TAG_base_type':
            type_name = self.get_type_name(die)
            child_info['size'] = die.attributes.get('DW_AT_byte_size').value
            child_info['type'] = type_name
            child_info['type_name'] = type_name
            return child_info
        elif die.tag == 'DW_TAG_typedef':
            type_attr = die.attributes.get('DW_AT_type')
            if type_attr:
                actual_type_die = die.get_DIE_from_attribute('DW_AT_type')
                child_info = self.get_type_die_info(actual_type_die, child_info)
                child_info['type_name'] = self.get_type_name(die)
            else:
                log.info(f"types < typedef {self.get_type_name(die)}> are not supported")
            return child_info
        elif die.tag == 'DW_TAG_structure_type':
            child_info['type_name'] = self.get_type_name(die) if self.get_type_name(die) else "Anonymous_struct"
            child_info['type'] = "struct"
            child_info['size'] = die.attributes.get('DW_AT_byte_size').value
            return child_info
        elif die.tag == 'DW_TAG_enumeration_type':
            child_info['type_name'] = self.get_type_name(die)
            child_info['type'] = "Enum"
            child_info['size'] = die.attributes.get('DW_AT_byte_size').value
            self.describe_enum(die, child_info['type_name'])
            return child_info
        elif die.tag == 'DW_TAG_array_type':
            type_attr = die.attributes.get('DW_AT_type')
            array_size = None
            if type_attr:
                element_type_die = die.get_DIE_from_attribute('DW_AT_type')
                child_info = self.get_type_die_info(element_type_die, child_info)
                # Look for the subrange type to determine the array size
                for child_die in die.iter_children():
                    if child_die.tag == 'DW_TAG_subrange_type':
                        array_size = self.get_array_size(child_die)
                        break
                if array_size is not None:
                    child_info['array_size'] = array_size
                    return child_info
            else:
                child_info['type'] = "untyped array"
                return child_info
        # Add more type processing as needed
        child_info['type_name'] = self.get_type_name(die)
        return child_info

    @staticmethod
    def is_original_type(type_name):
        """
        @function: get true original type name
        @param type_name:
        @return:
        """
        original_type_define = {'u8': 'unsigned char', 'u16': 'short unsigned int', 'u32': 'unsigned int',
                                'u64': 'long long unsigned int'}
        if type_name in original_type_define.keys():
            return original_type_define[type_name]
        return "<unsupported type>"

    @staticmethod
    def get_array_size(subrange_die):
        """
        @function: get array member size
        @param subrange_die: array member DIE
        @return: array member size / None
        """
        count_attr = subrange_die.attributes.get('DW_AT_count')
        if count_attr:
            return count_attr.value
        upper_bound_attr = subrange_die.attributes.get('DW_AT_upper_bound')
        if upper_bound_attr:
            # In DWARF, array size is upper_bound + 1 because indexing starts at 0
            return upper_bound_attr.value + 1
        return None


class DwarfStructureParser:
    def __init__(self):
        self.Endian = None
        self.even_trace_enum = dict()
        self.event_structs = dict()
        self.even_trace_is_exist = False
        self.dwarffiles = list()
        self.event_trace_struct_names = list()
        self.version = ""
        param_cfg = ParamConfig()
        self.even_trace_enum_name_lst = param_cfg.param

    @staticmethod
    def get_db_version(content):
        """
        @function: get db version from dwarffile config
        @param content: dwarf file content
        """
        db_version = "1"
        for index,line in enumerate(content):
            if "MEMLOG_EVENT_VERSION" in line:
                version = re.findall(r'\d+', content[index+1])
                if version:
                    db_version = version[0]
        return db_version

    @staticmethod
    def get_endian(content):
        """
        @function:get endian information
        @param content: dwarf file content
        @return:
        """
        pattern = re.compile(r'file format elf(?:32|64)-(.*?)aarch(?:32|64)')

        match = pattern.search(content)
        if match:
            return match.group(1)
        else:
            return None

    def parse_file(self, file_list):
        """
        @function:main function to get dwarf file information
        @param file_list: dwarf file list
        @return:
        """
        last_endian = None
        current_endian = None
        for filename in file_list:
            f = open(filename, 'r')
            # Get the endianness from the ELF header
            content = f.readlines()
            content_in_one = ''.join(content.copy())
            current_endian = self.get_endian(content_in_one)
            if not self.version:
                self.version = self.get_db_version(content)
            if not current_endian:
                log.warning(f"{filename} fail to get endian information.")
                return False
            if last_endian:
                if current_endian != last_endian:
                    log.warning(f"{filename} has different endian with other files.")
                    return False
            last_endian = current_endian

            self.dwarffiles.append({"file": f, "dwarf": content})
            self.get_trace_event_enum(content_in_one)

        self.Endian = current_endian

        if not self.even_trace_is_exist:
            log.error("can't find key enum,exit parse.")
            return False

        for dwarffile in self.dwarffiles:
            for struct_name in self.event_trace_struct_names:
                self.process_struct(dwarffile["dwarf"], struct_name)
            # close elffile object after get info
            dwarffile["file"].close()

        return True

    def get_trace_event_enum(self, content):
        """
        @function: get key trace event enum name
        @param content: dwarf information
        @return:
        """
        for even_trace_enum_name in self.even_trace_enum_name_lst:
            self.describe_enum(content, even_trace_enum_name)
            if even_trace_enum_name in self.even_trace_enum.keys():
                self.even_trace_is_exist = True
                for enum_member in self.even_trace_enum[even_trace_enum_name]['members'].keys():
                    self.event_trace_struct_names.append(f'event_{enum_member.lower()}')

    def describe_enum(self, data, filter_enum_name=None):
        """
        @function: get trace event enum information
        @param data: dwarf file content
        @param filter_enum_name: filter enum name
        @return:
        """
        # Regular expression pattern
        enum_type_pattern = re.compile(
            r'DW_TAG_enumeration_type\s+.*?DW_AT_name\s+\("([^"]+)"\).*?DW_AT_byte_size\s+\(0x([0-9a-fA-F]+)\)',
            re.DOTALL)
        enumerator_pattern = re.compile(
            r'DW_TAG_enumerator\s+.*?DW_AT_name\s+\("([^"]+)"\)\s+.*?DW_AT_const_value\s+\(([^)]+)\)', re.DOTALL)

        # Finds all DW_TAG_enumeration_type
        enum_types = enum_type_pattern.findall(data)

        # Iterate over all DW_TAG_enumeration_type
        for enum_name, byte_size_hex in enum_types:
            # Convert byte_size to decimal
            byte_size = int(byte_size_hex, 16)

            if filter_enum_name:
                if enum_name != filter_enum_name:
                    continue
            # Finds all DW_TAG_enumeration_type after the current DW_TAG_enumerator
            start_index = data.find(enum_name) + len(enum_name)
            end_index = data.find('DW_TAG_enumeration_type', start_index)
            if end_index == -1:
                end_index = len(data)

            # get name of DW_TAG_enumerator
            enumerators = enumerator_pattern.findall(data[start_index:end_index])

            # Store the result in the dictionary
            values_dict = {name: int(const_value) for name, const_value in enumerators if name not in bypass_enum_lst}

            self.even_trace_enum[enum_name] = {'size': byte_size, 'members': values_dict}

    def process_struct(self, data_lines, filter_structure_name):
        """
        @function: get structure information
        @param data_lines: dwarf file content
        @param filter_structure_name: filter structure name
        @return:
        """
        if filter_structure_name in self.event_structs.keys():
            return

        cur_struct = ''
        collect_member = None
        collect_members_info = []
        members_info = {}
        collect_struct_info = False

        for index, line in enumerate(data_lines):
            if "DW_TAG_structure_type" in line:
                collect_struct_info = True
                continue
            # get struct name
            if "DW_AT_name" in line and collect_struct_info:
                struct_name = re.search(r'DW_AT_name\s*\(\s*"([^"]+)"\s*\)', line).group(1)
                if struct_name == filter_structure_name:
                    cur_struct = struct_name
                    self.event_structs[struct_name] = {'size': 0, 'members': []}
                    continue
                else:
                    cur_struct = None
                    continue

            if not cur_struct:
                continue

            # get struct size
            if 'DW_AT_byte_size' in line and collect_struct_info:
                collect_member = True
                struct_size = re.search(r'DW_AT_byte_size\s*\(\s*0x([0-9a-fA-F]+)\s*\)', line).group(1)
                struct_size = int(struct_size, 16)
                self.event_structs[cur_struct]['size'] = struct_size
                collect_struct_info = False
                continue
            # get struct members
            if collect_member is True:
                if re.match(r'^0x[0-9a-fA-F]+:\s', line) and "NULL" in line:
                    self.event_structs[cur_struct]['members'] = collect_members_info.copy()
                    collect_member = False
                    collect_members_info.clear()
                    cur_struct = ''
            # get struct member details
            if collect_member is True:
                members_info, collect_members_info = self.fetch_member_details(line, members_info, collect_members_info,
                                                                               data_lines)

    def fetch_member_details(self, line, members_info, collect_members_info, data_lines):
        """
        @function: get structure member info details
        @param line: dwarf file content lines
        @param members_info: member info details
        @param collect_members_info: structure members info
        @param data_lines: dwarf file content
        @return:
        """
        if line == '\n' and members_info:
            # get member struct/enum info
            if 'type' in members_info.keys():
                if members_info['type'] == 'struct' and members_info['type_name'] not in self.event_structs.keys():
                    self.process_struct(data_lines, members_info['type_name'])

                if members_info['type'] == 'enum' and members_info['type_name'] not in self.even_trace_enum.keys():
                    content_in_one = ''.join(data_lines.copy())
                    self.describe_enum(content_in_one, members_info['type_name'])

            collect_members_info.append(members_info.copy())
            members_info.clear()
        elif 'DW_AT_name' in line:
            member_name = re.search(r'DW_AT_name\s*\(\s*"([^"]+)"\s*\)', line).group(1)
            members_info['name'] = member_name
        elif 'DW_AT_type' in line:
            member_type_name = re.search(r'DW_AT_type\s*\(0x[0-9a-fA-F]+\s*"([^"]+)"\)', line).group(1)
            real_type = re.search(r'DW_AT_type\s*\(0x([0-9a-fA-F]+)', line)
            members_info['type'] = member_type_name
            members_info['type_name'] = member_type_name
            if real_type:
                members_info = self.get_type_dwarf_info(data_lines, '0x' + real_type.group(1), members_info)
        elif 'DW_AT_data_member_location' in line:
            member_offset = re.search(r'DW_AT_data_member_location\s*\(\s*0x([0-9a-fA-F]+)\s*\)', line).group(1)
            member_offset = int(member_offset, 16)
            members_info['offset'] = member_offset
        elif 'DW_AT_bit_size' in line:
            member_bit_size = re.search(r'DW_AT_bit_size\s*\(\s*0x([0-9a-fA-F]+)\s*\)', line).group(1)
            member_bit_size = int(member_bit_size, 16)
            members_info['bit_count'] = member_bit_size
        elif 'DW_AT_data_bit_offset' in line:
            member_bit_offset = re.search(r'DW_AT_data_bit_offset\s*\(\s*0x([0-9a-fA-F]+)\s*\)', line).group(1)
            member_bit_offset = int(member_bit_offset, 16)
            members_info['bit_offset'] = member_bit_offset

        return members_info, collect_members_info

    def get_type_dwarf_info(self, data_lines, type_addr, members_info):
        """
        @function: get dwarf type detail info
        @param data_lines: dwarf file content
        @param type_addr: dwarf type addr
        @param members_info: detail information dict
        @return:
        """
        parse_type = False
        base_or_struct_type = False

        for index, line in enumerate(data_lines):
            if line.startswith(type_addr):
                parse_type = True
                if 'DW_TAG_structure_type' in line:
                    members_info['type'] = 'struct'
                    base_or_struct_type = True
                if 'DW_TAG_base_type' in line:
                    base_or_struct_type = True
                if 'DW_TAG_enumeration_type' in line:
                    members_info['type'] = 'enum'
                    base_or_struct_type = True
                if 'DW_TAG_array_type' in line:
                    members_info['array_size'] = re.search(r'\[\s*(\d+)\s*\]', members_info['type']).group(1)
                continue
            if parse_type and not base_or_struct_type:
                if 'DW_AT_type' in line:
                    real_type = re.search(r'DW_AT_type\s*\(0x([0-9a-fA-F]+)', line)
                    if real_type:
                        return self.get_type_dwarf_info(data_lines, '0x' + real_type.group(1), members_info)
                    else:
                        return members_info

            if base_or_struct_type:
                if 'DW_AT_name' in line:
                    if members_info['type'] not in ('struct', 'enum'):
                        members_info['type'] = re.search(r'DW_AT_name\s*\(\s*"([^"]+)"\s*\)', line).group(1)
                    else:
                        members_info['type_name'] = re.search(r'DW_AT_name\s*\(\s*"([^"]+)"\s*\)', line).group(1)
                if 'DW_AT_byte_size' in line:
                    member_size = re.search(r'DW_AT_byte_size\s*\(\s*0x([0-9a-fA-F]+)\s*\)', line).group(1)
                    member_size = int(member_size, 16)
                    members_info['size'] = member_size

                if line == '\n':
                    return members_info

        log.warning(f'no address <{type_addr}> type info!')
        return members_info


class GenerateEventTtraceConfig:
    def __init__(self, config_path):
        self.config_path = config_path
        if os.path.exists(self.config_path):
            os.remove(self.config_path)
        self.parsed_data = {"endian": '', "enums": {}, "structs": {}}
        self.version = ""

    def set_event_trace_info(self, endian, enums, structs, verison):
        """
        @function: assign a value to the xml generation data source
        @param endian: endian big/little
        @param enums: enums data
        @param structs: structs data
        @param verison:version of db
        @return:
        """
        self.parsed_data["endian"] = endian
        self.parsed_data["enums"] = enums
        self.parsed_data["structs"] = structs
        self.version = verison

    def generate_config(self):
        """
        @function:get data into config xml
        @return:config xml path
        """
        # Create root element
        root = EleTree.Element("DB", version=self.version)

        # Add child element endian
        EleTree.SubElement(root, "endian", type=self.parsed_data["endian"])
        self.generate_enum(root, self.parsed_data['enums'])
        self.generate_structure(root, self.parsed_data['structs'])

        # Use minidom to get formatted XML
        formatted_xml = xml.dom.minidom.parseString(EleTree.tostring(root)).toprettyxml(indent="    ")

        with open(self.config_path, "w", encoding="utf-8") as f:
            f.write(formatted_xml)
        log.info(f'Generate config <{self.config_path}> done!')

    @staticmethod
    def generate_enum(root_elem, enums):
        """
        @function:Convert the content of enums into the desired format
        @param root_elem:xml main operation object
        @param enums:enums data
        @return:
        """
        # Create the <Enums> tag
        root_elem = EleTree.SubElement(root_elem, 'Enums')

        for enum in enums:
            # Create a <Enum> tag and give it a name
            enum_elem = EleTree.SubElement(root_elem, 'Enum', name=enum, size=str(enums[enum]['size']))

            # Create a <Member> tag for each enumeration member and add it to the <Enum> tag
            for member, value in enums[enum]['members'].items():
                EleTree.SubElement(enum_elem, 'Enumerator', key=member.strip(), value=str(value))

    @staticmethod
    def generate_structure(root_elem, structs):
        """
        @function:Convert the content of structs into the desired format
        @param root_elem:xml main operation object
        @param structs:structs data
        @return:
        """
        # Create XML structure elements
        root_elem = EleTree.SubElement(root_elem, 'Structs')

        for struct in structs:
            # Create XML structure elements
            members = structs[struct]['members']
            struct_elem = EleTree.SubElement(root_elem, 'Struct', name=struct, size=str(structs[struct]['size']))

            # Create an XML field element for each field and add it to the struct element
            for item in members:
                field_elem = EleTree.SubElement(struct_elem, 'Field')
                field_elem.set('name', item['name'])
                field_elem.set('type_name', item['type_name'])
                field_elem.set('type', item['type'].lower())
                if 'bit_count' in item.keys():
                    byte_offset = int(item['bit_offset']) // 8
                    field_elem.set('byte_offset', str(byte_offset))
                    bit_offset = int(item['bit_offset']) % 8
                    field_elem.set('bit_offset', str(bit_offset))
                    field_elem.set('bit_count', str(item['bit_count']))
                else:
                    if 'array_size' in item.keys():
                        field_elem.set('array_size', str(item['array_size']))
                    field_elem.set('offset', str(item['offset']))
                    field_elem.set('size', str(item['size']))


def main_generator(log_result_folder, file_list):
    """
    @function: main function
    @param log_result_folder: result folder path
    @param file_list: elffile/dwarffile list
    @return: config path,config db version
    """
    # get file list type
    sp = None
    for file in file_list:
        if file.endswith('ko'):
            sp = ElfStructureParser()
            break
        else:
            sp = DwarfStructureParser()
            break
    if not sp:
        log.error("Failed to init file parser object!Please check the file validity.")
        return None
    # get data from elf file
    create_res = sp.parse_file(file_list)
    if not create_res:
        return None

    # generate xml config by elf data
    config_path = f"{log_result_folder}/dbg_symbol.xml"
    gc = GenerateEventTtraceConfig(config_path)
    gc.set_event_trace_info(sp.Endian, sp.even_trace_enum, sp.event_structs, sp.version)
    gc.generate_config()

    return config_path, sp.version


if __name__ == '__main__':
    default_config_path = './log_parse_result.xml'
    main_generator(default_config_path, ['../bit_field_test/pcie.txt', '../bit_field_test/common.txt'])
