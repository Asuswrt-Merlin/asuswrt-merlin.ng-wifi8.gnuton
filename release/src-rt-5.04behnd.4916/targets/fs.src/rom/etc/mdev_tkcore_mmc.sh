#!/bin/sh
source /etc/profile

PROG=$(basename $0)
SYSFS_DEVPATH="/sys/class/${2}/${1}"
SYSFS_TKCORE_STORAGE="/sys/module/tkcore/parameters/store"
SYSFS_TKCORE_MMCDEV="/sys/module/tkcore/parameters/mmcdev"

# tinykcore active
if [ ! -e $SYSFS_TKORE_STORAGE ]; then
	exit
fi

# tinykcore setup for MMC support?
if [ ! -e $SYSFS_TKCORE_MMCDEV ]; then
	exit
fi

tkcore_volname=$(cat $SYSFS_TKCORE_STORAGE)

case "$ACTION" in
    "add")
	mmc_volname=$(grep PARTNAME ${SYSFS_DEVPATH}/uevent)
	mmc_volname=${mmc_volname#PARTNAME=}
        if [ "$mmc_volname" != "$tkcore_volname" ]; then
        	exit
        fi
        echo ${1} > $SYSFS_TKCORE_MMCDEV
        ;;
    "remove")
        ;;
esac
