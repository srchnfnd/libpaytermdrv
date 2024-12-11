#!/bin/sh

if [ -z "$PAYTERM_API_SERVER" ]; then
	PAYTERM_API_SERVER=192.168.0.102
fi

OBJDUMP=arm-linux-gnueabihf-objdump
if ! which $OBJDUMP >/dev/null; then
  echo "$0: command $OBJDUMP not found. Try installing it by issuing \"sudo apt install binutils-arm-linux-gnueabihf\"." 
  exit 1
fi

HOST=ze6350
if $OBJDUMP -p libpaytermdrv.so| grep -qs hard-float; then
    HOST=clt2300
fi

libs=`ls libpaytermdrv.so* | grep -v '.debug$'`

export RSYNC_PASSWORD=zoa123
set -x
rsync -arv include/ ~/sysroot/usr/include/
rsync -arv include/ /opt/zec/sysrooti686/usr/include/
for d in ../payhub6350/lib/${HOST} ../paytermsample/lib/${HOST} ../smartro6350/lib/${HOST} ../paytermsample/lib/${HOST} ../kovan6350/lib/${HOST} \
        ../koces6350/lib/${HOST} ../kcp6350/lib/${HOST} ../daou6350/lib/${HOST} ../fdk6350/lib/${HOST} ../jtm6350/lib/${HOST} \
        ../kovan6350a4one/lib/ ../kis6350/lib/${HOST} ../payhub6350/lib/${HOST} ../libpayterm-ncapi/samples/${HOST}/lib \
        ../koces6350/lib/

do
if [ -d $d ]; then
cp libpaytermdrv.so  $d
fi
done

rsync -arv $libs rsync://root@$PAYTERM_API_SERVER/appfile/lib
