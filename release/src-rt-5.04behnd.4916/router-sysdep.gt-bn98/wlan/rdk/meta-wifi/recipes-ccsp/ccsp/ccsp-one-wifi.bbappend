require ccsp_common_onewifi.inc
FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

INHIBIT_PACKAGE_STRIP = "${@bb.utils.contains('WIFI_AGENT_DEBUG', 'y', "1", "",d)}"
INHIBIT_PACKAGE_DEBUG_SPLIT = "${@bb.utils.contains('WIFI_AGENT_DEBUG', 'y', "1", "",d)}"

DEPENDS_append = " mesh-agent rdk-wifi-hal " 
CFLAGS_append = " -DWIFI_HAL_VERSION_3 -Wno-unused-function -D_PLATFORM_BROADCOM_"
CFLAGS_append = " -D_XB7_PRODUCT_REQ_"
CFLAGS_append = " -D_XB8_PRODUCT_REQ_"
CFLAGS_append = " -D_XB6_PRODUCT_REQ_"
LDFLAGS_append = " -ldl"
CFLAGS_remove_dunfell = " -Wno-mismatched-dealloc -Wno-enum-conversion "
CFLAGS_append_aarch64 = " -Wno-error "

do_install:append() {
    install -d ${D}${sysconfdir}/wlan
    install -d ${D}${libdir}/tmpfiles.d
    install -m 0644 ${WORKDIR}/InterfaceMap.json ${D}${sysconfdir}/wlan/InterfaceMap.json
    install -m 0644 ${WORKDIR}/brcm_wl_maplink.conf ${D}${libdir}/tmpfiles.d/brcm_wl_maplink.conf
}

FILES:${PN} += "/usr/bin/wifi_events_consumer"
FILES:${PN} += "${sysconfdir}/wlan/InterfaceMap.json"
FILES:${PN} += "${libdir}/tmpfiles.d/brcm_wl_maplink.conf"

SRC_URI:append := " file://InterfaceMap.json"
SRC_URI:append := " file://brcm_wl_maplink.conf"

SRC_URI:append := " file://0001-dash-c-nodaemon-fix.patch"
SRC_URI:append := " file://0002-enable-2G-mlo-for-brcm.patch"

