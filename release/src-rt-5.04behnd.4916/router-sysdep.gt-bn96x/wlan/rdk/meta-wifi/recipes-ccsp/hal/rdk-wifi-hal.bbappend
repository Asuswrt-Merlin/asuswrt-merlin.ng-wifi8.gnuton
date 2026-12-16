inherit coverity
require ccsp_common_onewifi.inc
FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

INHIBIT_PACKAGE_STRIP = "${@bb.utils.contains('WIFI_AGENT_DEBUG', 'y', "1", "",d)}"
INHIBIT_PACKAGE_DEBUG_SPLIT = "${@bb.utils.contains('WIFI_AGENT_DEBUG', 'y', "1", "",d)}"

DEPENDS_remove = "mountutils"

#DEPENDS_append += " ${@bb.utils.contains('DISTRO_FEATURES', 'OneWifi', ' broadcom-wifi', '', d)}"
ONEWIFI_CONFIG_FLAGS_BROADCOM_remove = "-DTCXB7_PORT"
CFLAGS_append = " ${@bb.utils.contains('DISTRO_FEATURES', 'OneWifi', ' -DRDKB_ONE_WIFI_PROD -DRDKB_ONE_WIFI_3_RADIO_SUPPORT ', '', d)}"
EXTRA_OECONF_append = " ${@bb.utils.contains('DISTRO_FEATURES', 'OneWifi', '  RDKB_ONE_WIFI_PROD=true RDKB_ONE_WIFI_3_RADIO_SUPPORT=true ', '', d)}"

ONEWIFI_CONFIG_FLAGS_BROADCOM = " \
    -DCONFIG_DRIVER_BRCM \
    -DCONFIG_DRIVER_BRCM_MAP \
    -DCONFIG_HW_CAPABILITIES \
    -DCONFIG_OWE \
    -D_64BIT_ARCH_SUPPORT_ \
    -I${PKG_CONFIG_SYSROOT_DIR}/usr/include/wifi \
"
CFLAGS_append = " ${@bb.utils.contains('DISTRO_FEATURES', 'OneWifi', '${ONEWIFI_CONFIG_FLAGS_BROADCOM}', '', d)}"
CFLAGS_append = " -I${WLIMPL_PATH}/cmwifi/apps/nvram/include "
CFLAGS_append = " -I${WLIMPL_PATH}/cmwifi/libs/wlcsm/include "
CFLAGS_append = " -I${WLIMPL_PATH}/cmwifi/mods/wlcsm_ext/include "
CFLAGS_append = " -I${WLIMPL_PATH}/main/components/rdk/onewifi/mods/include "
CFLAGS_append = " -I${WLIMPL_PATH}/main/components/wlioctl/include "
CFLAGS_append = " -I${WLIMPL_PATH}/main/components/proto/include "
CFLAGS_append = " -I${WLIMPL_PATH}/main/src/shared/bcmwifi/include "
CFLAGS_append = " -I${WLIMPL_PATH}/main/src/include "
CFLAGS_append = " ${@bb.utils.contains('WIFI_AGENT_DEBUG', 'y', '-DWIFI_AGENT_DBG', '', d)}"

python() {
    import re
    rdk_branch = d.getVar('CMF_GIT_BRANCH')
    rel_year = 0
    rel_q = 0
    mt = re.match(r'rdkb-(\d+)q(\d).*',rdk_branch)
    if mt:
        rel_year = int(mt.group(1))
        rel_q = int(mt.group(2))

    if (rel_year == 2025 and rel_q <= 2):
        d.appendVar('SRC_URI',' file://0001-rdk-wifi-hal-changes.patch;patchdir=.')
        d.appendVar('SRC_URI',' file://0002-fix-CPEROUTER-build-error-and-remap-fix.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://0003-remap-simplified.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://0004-brcm-nband-nvram.patch;patchdir=..')

    else:
        d.appendVar('SRC_URI',' file://NetXL_in_OneWifi.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://rdk-wifi-hal-changes.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://wifi_hal_nl80211.c.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://wifi_hal_nl80211_utils.c.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://0001-rdk-wifi-hal-Add-BCA_CPEROUTER_RDK-support-for-wlioc.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://0002-simplify-remap-implementation-using-iw-devinfo.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://0003-fix-brcm-nband-nvram.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://0004-snyc-mld-wl-mlo-conf.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://0005-fix-empty-ssid-passcode.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://0006-add-dmcli-ap-exmple-file-for-dbg.patch;patchdir=..')
        d.appendVar('SRC_URI',' file://0007-fix-6766-sizet-compiling.patch;patchdir=..')

    # Get the variable
    # src_uri = d.getVar('S') or "None"
    
    # Print it as a warning so it is easy to see
    # bb.warn("DEBUG: SRC_URI is: %s" % src_uri)
}


