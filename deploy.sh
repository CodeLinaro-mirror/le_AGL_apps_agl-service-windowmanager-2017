#!/bin/bash
cd build
source /opt/agl-sdk/6.0.0-aarch64/environment-setup-aarch64-agl-linux
make package
scp package/windowmanager-service-2017.wgt root@192.168.200.45:~
ssh root@192.168.200.45 afm-util remove  windowmanager-service-2017@0.1
ssh root@192.168.200.45 afm-util install windowmanager-service-2017.wgt
ssh root@192.168.200.45 sync
ssh root@192.168.200.45 reboot
