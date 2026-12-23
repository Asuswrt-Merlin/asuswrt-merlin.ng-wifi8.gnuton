#!/bin/bash

# fill in wif releated features which may neeeded, this is a hook to PROFILE being build
declare -A FEATURE_CONFIG_MAP
FEATURE_CONFIG_MAP["BRCM_DRIVER_WIRELESS"]="BRCM_WIFI_SUPPORT"
FEATURE_CONFIG_MAP["BUILD_RDK_ONEWIFI"]="RDKB_ONE_WIFI"
FEATURE_CONFIG_MAP["BUILD_BCM_WLMLO"]="WLMLO_ENABLED"

function rdkb_setup_wifi() {
    #disable hal-wifi-generic all the time
    if [[ $BRCM_WIFI_SUPPORT == 'y' ]]; then
        rdk_conf_write "WLIMPL_PATH"      "${rdk_profile_confs[0]}"
        wlimpl_dir="${rdk_profile_confs[0]}"
        if [[ -f ${wlimpl_dir}/main/components/router/emf/emf/emf_linux.c ]]; then
            find ${wlimpl_dir} -type d -name prebuilt |xargs rm -rf
        fi
        rdk_conf_write "WIFI_SOURCE_VER" "$(rdk_get_wifi_ver ${rdk_profile_confs[0]})"
        if [[ -d ${BCASDK_ROOT}/userspace/private/apps/wlan/rdk/meta-wifi ]]; then
            rdk_conf_add 'BBLAYERS =+ "${RDKROOT}/meta-rdk-broadcom-bca-soc/meta-wifi"' conf/bblayers.conf "-${BRCM_WIFI_SUPPORT}"
            rdk_conf_add 'BBLAYERS += "${BCASDK_ROOT}/userspace/private/apps/wlan/rdk/meta-wifi"' conf/bblayers.conf
            rdk_conf_write "BCRM_METAWIFI"  "${BCASDK_ROOT}/userspace/private/apps/wlan/rdk/meta-wifi"
        fi
        if [[ -f ${rdk_profile_confs[0]}/version.wlan ]]; then
            wifi_version_number=$(cat ${rdk_profile_confs[0]}/version.wlan)
            rdk_conf_add "BRCM_WIFI_DRIVER_VER=\"${wifi_version_number}\""
        fi
    else
        rdk_conf_add 'WIFI_AGENT = " "' conf/bblayers.conf
    fi
    #to exclude this recipe from the build
    rdk_conf_add 'BBMASK += "ccsp-hotspot-kmod"'
    #to cancel the dependency of other packgaes on this recipe
    rdk_conf_write "RDEPENDS_packagegroup-rdk-ccsp-broadband_remove"  "ccsp-hotspot ccsp-hotspot-kmod"
    #remove hostapd from rdk build, using bca hostapd
    rdk_conf_write "RDEPENDS_packagegroup-rdk-oss-broadband_remove"   "hostapd"
    #don't need the meta-rtlwifi layer
    sed -in 's/^BBLAYERS.*meta-rtlwifi.*$//' conf/bblayers.conf

    # handle ONEWIFI
    if [[ ${RDKB_ONE_WIFI} == "y" ]]; then
        echo "onewifi enabled"
        rdk_conf_add 'DISTRO_FEATURES:append = " OneWifi HOSTAPD_2_11 halVersion3"'
        rdk_conf_add 'DISTRO_FEATURES:append = " onewifi_integration CONFIG_IEEE80211BE"'
        rdk_conf_add 'BBMASK += "hal-wifi-cfg80211"'
        rdk_conf_add 'OVERRIDES .= ":onewifi"'
        rdk_conf_add 'IMAGE_INSTALL:remove = "wireless-regdb"'
        rdk_conf_add 'DISTRO_FEATURES:append_broadband = " CONFIG_DRIVER_BRCM"'
    else
        echo "onewifi not enabled"
        rdk_conf_add 'BBMASK += "meta-rdk-broadband/recipes-ccsp/hal/rdk_wifi_hal.bb"' conf/bblayers.conf
        rdk_conf_add 'RDEPENDS_packagegroup-rdk-ccsp-broadband_remove = "rdk-wifi-hal"'
    fi

    if [[ ${WLMLO_ENABLED} == "y" ]]; then
        rdk_conf_add 'OVERRIDES .= ":wlmlo"'
        rdk_conf_add 'DISTRO_FEATURES:append = " WLMLO_ENABLED"'
    fi

    if [[ $_ENABLE_GDB_ -eq 1 ]]; then
        rdk_conf_write "WIFI_AGENT_DEBUG" "y"
    fi
    rdk_conf_add 'PREFERRED_PROVIDER_iw = "bcm-userspace"'
}
