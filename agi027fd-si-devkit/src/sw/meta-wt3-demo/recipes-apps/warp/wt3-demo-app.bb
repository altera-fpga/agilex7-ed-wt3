################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

DESCRIPTION = "Builds the WT3 demo application"
LICENSE = "CLOSED"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
FILESEXTRAPATHS:prepend := "${THISDIR}/../../../:"

SRC_URI += " \
             file://application/ \
             file://start.sh \
             file://21-warp \
             file://warp.service \
             file://uio_pdrv_genirq.conf \
            "

inherit cmake systemd

S = "${WORKDIR}"
OECMAKE_SOURCEPATH = "${S}/application"

BUILDDIR = "${WORKDIR}/build"

do_install() {
    install -d ${D}${sysconfdir}/local.d
    install -m 0644 ${WORKDIR}/21-warp ${D}${sysconfdir}/local.d

    install -d ${D}/home/root
    install -m 0755 ${BUILDDIR}/WarpDemo ${D}/home/root
    install -m 0755 ${WORKDIR}/start.sh ${D}/home/root

    if ${@bb.utils.contains('DISTRO_FEATURES','systemd','true','false',d)}; then
       	install -d ${D}${systemd_system_unitdir}
        install -m 644 ${S}/warp.service ${D}${systemd_system_unitdir}/warp.service
    fi

    install -d ${D}${sysconfdir}/modprobe.d
    install -m 0755 ${WORKDIR}/uio_pdrv_genirq.conf ${D}${sysconfdir}/modprobe.d/    
}

FILES:${PN} += " \
	/home/root \
	/etc/local.d \
        ${@bb.utils.contains('DISTRO_FEATURES','systemd','${systemd_system_unitdir}/warp.service','',d)} \
"

SYSTEMD_SERVICE:${PN} = "${@bb.utils.contains('DISTRO_FEATURES','systemd','warp.service','',d)}"
SYSTEMD_AUTO_ENABLE = "enable"
