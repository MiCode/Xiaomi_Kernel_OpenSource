# -*- coding: utf-8 -*-
import math
import os.path
import xml.etree.ElementTree as Etree

from common.util import *

magic_number = 0x5A5AA5A5

def is_event_trace(region):
    """
    @function:parse if the fourth bit of region head is 1(event_trace)
    @param region:region head
    @return:True-is event_trace  False-not event_trace
    """
    if '=' in region:
        pattern = re.compile(r'0x[0-9a-fA-F]+')
        match = pattern.search(region)
        region_number = int(match.group(0), 16)
    else:
        region_number = int(region.split(' ')[-1], 16)
    bit_position = 4
    try:
        number = list(bin(region_number))[2:]
        pad_length = (-len(number)) % 4
        # get a 'zero fill' list
        number = ['0'] * pad_length + number
        # Number of digits to check (from left to right, indexed from 0)
        if number[-bit_position - 1] == '1':
            return True
        else:
            return False
    except IndexError:
        return False


class HandleConfig:
    """
    @function:function to parse event config file
    """

    def __init__(self, config_path):
        """
        @param config_path:config path
        """
        self.config_path = config_path
        self.db_dict = {
            'Enums': {},
            'Structs': {},
            'endian': ''
        }
        self.root = None

    def get_cells(self):
        """
        @function:save config content in to a dictionary
        """
        self.root = Etree.parse(self.config_path)
        for enum in self.root.iter('Enum'):
            enum_name = enum.get('name')
            enum_size = enum.get('size')
            self.db_dict['Enums'][enum_name] = {int(entry.get('value')): 'event_' + entry.get('key').lower() for entry
                                                in enum.iter('Enumerator')}
            self.db_dict['Enums'][enum_name]['size'] = int(enum_size)

        for struct in self.root.iter('Struct'):
            struct_name = struct.get('name').strip()  # Removing extra whitespace
            struct_fields = []
            for field in struct.iter('Field'):
                item = {}
                for key in field.keys():
                    item[key] = field.get(key)
                    if 'offset' in key or 'count' in key or 'size' in key:
                        item[key] = int(field.get(key))
                struct_fields.append(item)
            self.db_dict['Structs'][struct_name] = {'size': struct.get('size'), 'fields': struct_fields}

        self.db_dict['endian'] = self.root.find('endian').get('type')

    def get_structs_info(self, struct_name):
        """
        @function:expand the nested data int to a dictionary
        @param struct_name:expended struct name
        @return:expended dictionary
        """
        expand_dict = {'size': 0, 'member': []}
        fields = self.db_dict['Structs'][struct_name]['fields']
        expand_list = fields.copy()
        while True:
            expand_flag, expand_list = self.get_expand_list(expand_list)
            if expand_flag is False:
                break
        expand_dict['size'] = int(self.db_dict['Structs'][struct_name]['size'])
        expand_dict['member'] = expand_list
        return expand_dict

    def get_expand_list(self, unexpanded_list):
        """
        :function: expand list member
        :param unexpanded_list: unexpanded list
        :return: expand list
        """
        expand_list = unexpanded_list.copy()
        for index, member in enumerate(expand_list):
            if 'type' not in member:
                continue
            if member['type'].strip() == 'struct':
                child_struct_name = member['type_name'].strip()
                child_struct = self.db_dict['Structs'][child_struct_name]['fields']
                expand_data = []
                if 'array_size' in member:
                    for array_idx in range(member['array_size']):
                        self.get_struct_expand_list(member, child_struct, expand_data, True, array_idx)
                else:
                    self.get_struct_expand_list(member, child_struct, expand_data, False)
                expand_list[index:index + 1] = expand_data
                return True, expand_list
            elif member['type'].strip() == 'enum':
                members = self.db_dict['Enums'][member['type_name']]
                _type = 'unsigned'
                for mem in members.keys():
                    if mem == 'size':
                        continue
                    if mem < 0:
                        _type = 'signed'
                    member['type'] = _type
                member['size'] = members['size']
                return True, expand_list
        return False, expand_list

    def get_struct_expand_list(self, member, child_struct, expand_data, is_array, array_idx = 0):
        """
        :function: expand struct list member
        :param member: unexpanded struct list member
        :param child_struct: child struct info
        :param expand_data: used to record expanded struct info
        :is_array: indicate whether this is a struct array
        :array_idx: struct array index
        """
        for child_member in child_struct:
            new_member = child_member.copy()
            if 'offset' in child_member.keys():
                new_member['offset'] = member['offset'] + child_member['offset'] + member['size'] * array_idx
            else:
                new_member['byte_offset'] = member['offset'] + child_member['byte_offset'] + member['size'] * array_idx
            if member['name'].strip() not in new_member['name']:
                if is_array:
                    new_member['name'] = member['name'].strip() + '[' + str(array_idx) + ']' + '.' + child_member['name'].strip()
                else:
                    new_member['name'] = member['name'].strip() + '.' + child_member['name'].strip()
            expand_data.append(new_member)


def get_region_size(source_file_path):
    """
    @function:get region value and region size
    @param source_file_path:log path
    """
    # open the file in binary mode
    with open(source_file_path, 'rb') as file:
        content = file.read()
        end_position = len(content)

        # use regular expressions to search for the location of a particular string pattern
        pattern = rb'={10}REGION_\w+.*={10}\n'
        matches = [(match.start(), match.group(0).decode('utf-8'), len(match.group(0))) for match in
                   re.finditer(pattern, content)]
        if len(matches) == 0:
            pattern = rb'={10}REGION_\w+.*={10}\r\n'
            matches = [(match.start(), match.group(0).decode('utf-8'), len(match.group(0))) for match in
                   re.finditer(pattern, content)]
            if len(matches) != 0:
                log.error("Tmi log's format is CRLF, not LF.")
            else:
                log.error("Failed to find region title in tmi log.")
            return False, None
    def generate_region_dict():
        # matches content, position, and length
        counter = 0
        for match_start, matched_content, match_length in matches:
            try:
                region_dict = {"region_range": [match_start, matches[counter + 1][0]],
                                                "content_range": [match_start + match_length, matches[counter + 1][0]]}
            except IndexError:
                region_dict = {"region_range": [match_start, end_position],
                                                "content_range": [match_start + match_length, end_position]}
            counter += 1
            yield matched_content,region_dict

    return True, generate_region_dict()


def parse_to_tmp_file(tmp_file_path, source_file_path, _cfg_path, db_version):
    """
    @function:generate a file with parsed bytes content
    @param tmp_file_path:tmp file path
    @param source_file_path:log path
    @param _cfg_path:config path
    @param db_version: config db version
    @return:tmp file path
    """
    cfg_handle = None
    if os.path.exists(tmp_file_path):
        os.remove(tmp_file_path)
    result, region_dict = get_region_size(source_file_path)
    if not result:
        return None

    with open(source_file_path, 'rb') as source_file:
        content = source_file.read()

    for region in region_dict:
        if is_event_trace(region[0]):
            with open(tmp_file_path, 'a') as plain_f:
                plain_f.write(f'{region[0]}\n')
                # init cfg
                if not cfg_handle:
                    cfg_handle = HandleConfig(_cfg_path)
                    cfg_handle.get_cells()
                # parse event region
                event_region_offset = region[1]['content_range']
                res, stop = parse_event_region(content[event_region_offset[0]:event_region_offset[1]], cfg_handle,
                                        plain_f, db_version)
                if res == False and stop == True:
                    log.error("Parsing stop by version error!")
                    return None
        else:
            region_range = region[1]['region_range']
            with open(tmp_file_path, 'ab') as f:
                f.write(content[region_range[0]:region_range[1]])
    return tmp_file_path


def get_magic_offset(content_offset, event_content, endian, magic_struct):
    """
    @function:parse magic number in log
    @param content_offset: magic number offset
    @param event_content:bytes content by region
    @param endian:big/little
    @param magic_struct:magic number structure information
    @return:magic number offset or None(not find)
    """
    # get four bytes
    magic_bytes = event_content[content_offset:content_offset + magic_struct['size']]
    # match magic number
    if trans_byte(magic_bytes, endian, magic_struct['type'].split(' ')[0]) == magic_number:
        # print(f"find magic number: {magic_bytes}")
        return content_offset
    return None

def bytes_to_hex_str(data):
    return ' '.join(f'"0x{byte:02x}"' for byte in data)

def parse_event(cfg_handle, magic_offset, event_content, endian, common_struct, plain_f, db_version):
    """
    @function:parse content by region with structure config
    @param cfg_handle: configuration file operation object
    @param magic_offset: magic number location
    @param event_content: bytes content by region
    @param endian: big/little
    @param common_struct: "memlog_event_msg" structure
    @param plain_f: file object
    @param db_version: config db version
    @return:return parsed offset
    """
    class_struct = common_struct[1]
    version_struct = common_struct[2]
    # get class type
    class_start_byte = magic_offset + class_struct['byte_offset']
    class_end_byte = magic_offset + class_struct['byte_offset'] + math.ceil(class_struct['bit_count'] / 8)
    class_type = trans_byte(event_content[class_start_byte:class_end_byte], endian,
                            class_struct['type'].split(' ')[0],
                            bit_info=(class_struct['bit_offset'], class_struct['bit_count']))
    # get version info
    version_start_byte = magic_offset + version_struct['byte_offset']
    version_end_byte = magic_offset + version_struct['byte_offset'] + math.ceil(version_struct['bit_count'] / 8)
    version = trans_byte(event_content[version_start_byte:version_end_byte], endian,
                         version_struct['type'].split(' ')[0],
                         bit_info=(version_struct['bit_offset'], version_struct['bit_count']))
    if not version or not db_version:
        log.error(f"The version for comparison could not be found, region:{version} config db:{db_version}.")
        return (False, -1)
    if int(version) != int(db_version):
        log.error(f"The versions of region({version}) and config db({db_version}) do not match.")
        return (False, -1)

    # verify class
    param_cfg = ParamConfig()
    event_trace_enum_name_lst = param_cfg.param
    ret = get_enum_value(cfg_handle.db_dict, event_trace_enum_name_lst, class_type)
    if not ret[0]:
        log.debug(ret[1])
        return (False, class_end_byte)

    class_name = ret[1]

    # get parse content
    struct_info = cfg_handle.get_structs_info(class_name)
    # The remaining members in addition to the length、magic_number、class、type of structure
    parse_members = struct_info['member'][3:]
    parse_size = struct_info['size']
    parse_content = event_content[magic_offset:magic_offset + parse_size]
    # get member plaintext content
    parsed_dict = {}
    if len(parse_content) < parse_size:
        log.info(f"The structure <{class_name}> length is not enough to parse.")
        return (False, magic_offset + len(parse_content))

    for mem in parse_members:
        mem_unsigned = mem['type'].split(' ')[0]
        # get bit member values
        if 'bit_offset' in mem:
            mem_start_byte = magic_offset + mem['byte_offset']
            mem_end_byte = magic_offset + mem['byte_offset'] + math.ceil(mem['bit_count'] / 8)
            parsed_dict[mem['name']] = trans_byte(event_content[mem_start_byte:mem_end_byte], endian,
                                                  mem['type'].split(' ')[0],
                                                  bit_info=(mem['bit_offset'], mem['bit_count']))
        # get array values
        elif 'array_size' in mem:
            array_start_off = mem['offset']
            array_end_off = mem['offset'] + mem['size']
            array_collect = []
            for _ in range(mem['array_size']):
                array_buffer = parse_content[array_start_off:array_end_off]
                array_collect.append(trans_byte(array_buffer, endian, mem_unsigned))
                array_start_off += mem['size']
                array_end_off += mem['size']
            parsed_dict[mem['name']] = array_collect
        # get normal values
        else:
            mem_buffer = parse_content[mem['offset']:mem['offset'] + mem['size']]
            parsed_dict[mem['name']] = trans_byte(mem_buffer, endian, mem_unsigned)
    # trans plaintext data to str
    plaintext_str = get_plaintext(parsed_dict, class_name)
    # write parsed str to file
    plain_f.write(plaintext_str)
    return (True, magic_offset + parse_size)


def trans_byte(byte_data, endian, signed, bit_info=None):
    """
    @function:transform bytes content to plaintext number
    @param byte_data:bytes content
    @param endian:big/little
    @param signed:signed/unsigned type
    @param bit_info:if bit content,bit content range
    @return:plaintext number
    """
    signed = False if signed == "unsigned" else True
    number = int.from_bytes(byte_data, byteorder=endian, signed=signed)
    if bit_info:
        start_bit = bit_info[0]
        bit_len = bit_info[1]
        number = (number >> start_bit) & (2 ** bit_len - 1)
    return number


def parse_event_region(event_region, cfg_handler, plain_f, db_version):
    """
    @function:parse bytes content in log
    @param event_region:bytes content by region
    @param cfg_handler:configuration file operation object
    @param plain_f: file object
    @param db_version: config db version
    @return:True- parse success  False- parse fail
    """
    # get endian
    endian = cfg_handler.db_dict['endian']
    common_struct = cfg_handler.get_structs_info("memlog_event_msg")['member']
    # get magic number info
    magic_struct = common_struct[0]
    has_magic = False
    parsed_offset = 0
    last_parsed_tail = 0
    while True:
        if parsed_offset >= len(event_region) - (magic_struct['size'] - 1):
            break
        for content_offset in range(parsed_offset, len(event_region) - (magic_struct['size'] - 1)):
            magic_offset = get_magic_offset(content_offset, event_region, endian, magic_struct)
            if magic_offset is not None:
                if last_parsed_tail != magic_offset:
                    plain_f.write(bytes_to_hex_str(event_region[last_parsed_tail: magic_offset]) + "\n")
                    last_parsed_tail = magic_offset
                result, parsed_offset = parse_event(cfg_handler, magic_offset, event_region, endian, common_struct, plain_f, db_version)
                if parsed_offset == -1:
                    return False, True
                if result == True:
                    last_parsed_tail = parsed_offset
                has_magic = True
                break
            else:
                parsed_offset += 1

    if not has_magic:
        return False, False
    return True, False


def get_plaintext(parsed_dict, class_name):
    """
    @function:process the format of the plaintext
    @param parsed_dict:plaintext data information dictionary
    @param class_name:the class name corresponding to the plaintext data
    @return:
    """
    plaintext_content = f'[{class_name}]' + ' '
    time_stamp = ''
    cpu_id = ''
    pid_no = ''
    for k, v in parsed_dict.items():
        if 'reserve' in k:
            continue
        if 'time_stamp' in k:
            time_stamp = "{: >12.6f}".format(v / 1_000_000_000)
            time_stamp = f"[{time_stamp}]"
            continue
        if 'cpu_id' in k:
            cpu_id = f"({v})"
            continue
        if 'pid_no' in k:
            pid_no = f"[{v}]"
            continue
        if isinstance(v, list):
            val = [hex(num) for num in v]
        else:
            val = hex(v)
        plaintext_content += k + ':' + str(val) + ' '
    plaintext_content = time_stamp + cpu_id + pid_no + plaintext_content + '\n'
    return plaintext_content


if __name__ == '__main__':
    tmp_file = './tmp_file.log'
    tmi = r'..\bit_field_test\tmiTest.log'
    cfg_path = '../log_parse_result/dbg_symbol.xml'
    parse_to_tmp_file(tmp_file, tmi, cfg_path)

    # # H = HandleConfig('./test_config.xml')
    # H = HandleConfig('../log_parse_result/dbg_symbol.xml')
    # H.get_cells()
    # # print(H.db_dict)
    # H.get_structs_info("event_ctrl_add_header")
    # print(H.get_structs_info("event_ctrl_add_header"))
