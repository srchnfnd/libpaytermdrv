#!/bin/sh

if [ -z "$PAYTERM_API_SERVER" ]; then
	PAYTERM_API_SERVER=192.168.0.102
fi

libs=`ls libpaytermdrv.so* | grep -v '.debug$'`

export RSYNC_PASSWORD=zoa123
set -x
rsync -arv include/ ~/sysroot/usr/include/
rsync -arv include/ /opt/zec/sysrooti686/usr/include/
for d in ../paytermsample/lib ../smartro6350/lib ../paytermsample/lib/ze6350 ../kovan6350/lib ../koces6350/lib ../kcp6350/lib ../daou6350/lib ../fdk6350/lib ../jtm6350/lib ../kovan6350a4one/lib ../kis6350/lib ../payhub6350

do
if [ -d $d ]; then
cp libpaytermdrv.so  $d
fi
done

rsync -arv $libs rsync://root@$PAYTERM_API_SERVER/appfile/lib
