
FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

INHIBIT_PACKAGE_STRIP = "${@bb.utils.contains('WIFI_AGENT_DEBUG', 'y', "1", "",d)}"
INHIBIT_PACKAGE_DEBUG_SPLIT = "${@bb.utils.contains('WIFI_AGENT_DEBUG', 'y', "1", "",d)}"

EXTRA_OEMAKE:append= " 'CONFIG_DRIVER_BRCM=y' "
CFLAGS:append= " -DCONFIG_DRIVER_BRCM -DCONFIG_DRIVER_BRCM_MAP "

SRC_URI:append:onewifi = " file://hostapd_assocresp_PerSta_fix_2.patch"
SRC_URI:append:onewifi = " file://MLO_Correct_PerStaProfile_rx_link_id_new.patch"

