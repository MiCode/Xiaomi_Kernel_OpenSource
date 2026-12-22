
from io_convert_header import IOConvertor

def main():
    json_file_path = "./ioobj.json"
    output_file_path = "./pinctrl_generated.h"

    ioc = IOConvertor()
    ioc.parse_json_file(json_file_path)
    ioc.debug_iolist(0)
    ioc.generate_header(output_file_path)


if __name__ == "__main__":
    main()
