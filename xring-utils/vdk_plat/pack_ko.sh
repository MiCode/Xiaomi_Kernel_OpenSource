#!/bin/bash
set -x
rm -rf tmp/
mkdir tmp/ && cd tmp/
cpio -i -F ../$1
cd ..
for i in "$@"
do
	if [ "$i" = "$1" ]
	then
		continue
	fi
	cp -r $i tmp/root
done
cd tmp/
find . | cpio -o -H newc > ../ramdisk_new.cpio
cd .. && rm -rf tmp/
#end
