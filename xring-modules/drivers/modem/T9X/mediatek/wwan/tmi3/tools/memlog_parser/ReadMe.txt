only suppurt python3

1. python modules
	a. Python Standard Library
		os
		re
		copy
		datetime
		argparse
		sqlite3

	b. Third-Party Libraries
		pytz
		xml
		pyelftools

2. Usage
	python tmi_logging_parser.py [-f log_path] [-t TIME_ZONE] [-e event trace database]
		Parameter:
			--f: log_file_path
				tmi log file paths, support mutiple files or folder.

			--t: Time zone
				If you want to specify a time zone, you can use this parameter.
				The default is to automatically detect the current computer's time zone.
				e.g.
				-t [China: Asia/Shanghai]
				-t [India: Asia/Calcutta]
				-t [America: US/Eastern]
				-t [Finland: Europe/Helsinki]

			--e: event_trace_database
				If TMI log contains TMI trace events, you must specify the event_trace database.
				If driver is built with clang, it is recommended to use DWARF to parse TMI trace events.
				DWARF information can be obtained using llvm-dwarfdump.
				Windows:
				https://android.googlesource.com/platform/prebuilts/clang/host/windows-x86/+/refs/heads/main/clang-r510928/
				llvm-dwarfdump.exe mtk_pcie.ko > mtk_pcie_dwarf.txt
				llvm-dwarfdump.exe mtk_common.ko > mtk_common_dwarf.txt
				Linux:
				https://android.googlesource.com/platform/prebuilts/clang/host/linux-x86/+/refs/heads/main/clang-r510928/
				./llvm-dwarfdump mtk_pcie.ko > mtk_pcie_dwarf.txt
				./llvm-dwarfdump mtk_common.ko > mtk_common_dwarf.txt
				e.g.
					-e dbg_symbol.xml
					-e mtk_pcie.ko mtk_common.ko
					-e mtk_pcie_dwarf.txt mtk_common_dwarf.txt
			--a: adjust_time
				If you want to uniformly add or subtract a few hours from the datetime in the log, you can use this parameter.
				e.g.
					-a 4
					-a -4
					-a 2.5
			--d: device
				Specify the event type to search.
				e.g.
					-d pcie [search enum -> `memlog_event_type` and `pcie_memlog_event_type`]
					-d sdio [search enum -> `memlog_event_type` and `sdio_memlog_event_type`]
				By default, if the -d parameter is not specified, search in emlog_event_type and `pcie_memlog_event_type`.
			--o: output_dir
				Specify output directory.

		Result
			--the new log file in path.

3. Example
	a. Only parsing TMI log
		# with TMI trace event, must provide event structure database(dbg_symbol.xml) or kernel module (mtk_pcie.ko and mtk_common.ko) or dwarf file (mtk_pcie_dwarf.txt mtk_common_dwarf.txt)
			python tmi_logging_parser.py -f tmi5.log -e dbg_symbol.xml
			python tmi_logging_parser.py -f tmi5.log -e mtk_pcie.ko mtk_common.ko
			python tmi_logging_parser.py -f tmi5.log -e mtk_pcie_dwarf.txt mtk_common_dwarf.txt

		# without TMI trace event
			# one TMI log file
			python tmi_logging_parser.py -f D:\tmi_logging_parser\tmi_log0.log

			# one TMI log folder
			python tmi_logging_parser.py -f D:\tmi_logging_parser\parse_log_folder

			# with time zone specified
			python tmi_logging_parser.py -f D:\tmi_logging_parser\tmi_log0.log -t Asia/Shanghai

	b. Parsing TMI log and other kernel log
		# only android kernel log
			python tmi_logging_parser.py -f kernel_log_6__2023_0411_163500

		# multiple log file, e.g. TMI log(without event trace), android kernel log,
			python tmi_logging_parser.py -f tmi_log0.log kernel_log_6__2023_0411_163500
