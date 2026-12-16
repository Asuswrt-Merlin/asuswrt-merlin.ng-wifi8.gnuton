FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

python() {
    import re
    rdk_branch = d.getVar('CMF_GIT_BRANCH')
    rel_year = 0
    rel_q = 0
    mt = re.match(r'rdkb-(\d+)q(\d).*',rdk_branch)
    if mt:
        rel_year = int(mt.group(1))
        rel_q = int(mt.group(2))

    if rel_year < 2025 or ( rel_year == 2025 and rel_q <= 2):
        d.appendVar('SRC_URI',' file://0001-fix-wifi-apply-timeout.patch')
    else:
        d.appendVar('SRC_URI',' file://0001-fix-wifi-apply-timeout-after2025q4.patch')
}
