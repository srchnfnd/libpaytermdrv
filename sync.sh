#!/bin/sh

if [ -z "$PAYTERM_API_SERVER" ]; then
	PAYTERM_API_SERVER=192.168.0.102
fi

libs=`ls libpaytermdrv.so* | grep -v '.debug$'`

export RSYNC_PASSWORD=zoa123
set -x
rsync -arv include/ ~/sysroot/usr/include/
rsync -arv include/ /opt/zec/sysrooti686/usr/include/
cp libpaytermdrv.so ../smartro6350/lib
cp libpaytermdrv.so ../paytermsample/lib/ze6350

rsync -arv $libs rsync://root@$PAYTERM_API_SERVER/appfile/lib
