#!/bin/bash
cd build
source /opt/poky-agl/5.90.0+snapshot/environment-setup-aarch64-agl-linux
make package
echo build finish
scp package/windowmanager-service-2017.wgt root@192.168.200.17:~
ssh root@192.168.200.17 sync
ssh root@192.168.200.17 afm-util remove windowmanager-service-2017@0.1
ssh root@192.168.200.17 sync
ssh root@192.168.200.17 afm-util install windowmanager-service-2017.wgt
ssh root@192.168.200.17 sync
#scp ../src/layout_manager/db/layout_als.db root@192.168.200.17:/var/local/lib/afm/applications/windowmanager-service-2017/0.1/etc/layers.json
#scp ../src/policy_manager/db/role.db root@192.168.200.17:/var/local/lib/afm/applications/windowmanager-service-2017/0.1/etc/layers.json
#scp ../src/db/app.db root@192.168.200.17:/var/local/lib/afm/applications/windowmanager-service-2017/0.1/etc/layers.json
#ssh root@192.168.200.17 sync
#ssh root@192.168.200.17 cp /home/root/afm-service-soundmanager-service-2017@0.1.service //var/local/lib/systemd/user/
#ssh root@192.168.200.17 sync
#ssh root@192.168.200.17 systemctl --user restart afm-service-soundmanager-service-2017@0.1
#ssh root@192.168.200.17 /home/root/cat-service.sh
