FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

SRC_URI:append = " file://0001-support-sae-ext.patch"
SRC_URI:append:onewifi = " file://0002-add-sig-dmb-support-mgmt-frame.patch"

