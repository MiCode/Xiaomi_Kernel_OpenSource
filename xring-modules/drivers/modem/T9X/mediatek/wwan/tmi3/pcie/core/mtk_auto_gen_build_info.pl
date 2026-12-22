#!/usr/bin/perl -s
# SPDX-License-Identifier: BSD-3-Clause-Clear
# Copyright (c) 2023, MediaTek Inc.

use POSIX qw(strftime);
use FindBin '$Bin';

$output = $ARGV[0]; #param1
open(OUTPUT, ">$output") || die "$0 : can't open $output for writing\n";

$build_time = strftime "%Y-%m-%d,%H:%M:%S", localtime;

$build_label_file = "$Bin/label.ini";
open(label_fd, '<', $build_label_file) or die "can't open $build_label_file for reading";
$build_label = <label_fd>;
chomp($build_label);

($_ = $0) =~ s%.*/%%; #% is separator instead of "/", because "/" show in matched string.
print OUTPUT "/* SPDX-License-Identifier: BSD-3-Clause-Clear\n *\n * Copyright (c) 2023, MediaTek Inc.\n */\n";
print OUTPUT "/* DO NOT EDIT - the file is created automatically by ".$_." */\n";
print OUTPUT "#define BUILD_INFO_STR \"build time:$build_time,build label:$build_label\"";
print OUTPUT "\n";

close(label_fd);
close(OUTPUT);

