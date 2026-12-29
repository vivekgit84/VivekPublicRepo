SUMMARY = "A demo application started automatically by systemd"
DESCRIPTION = "Builds a small long-running C application and installs its systemd service."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://COPYING;md5=14cfd6bf10e58f5857a357c4394332d8"

SRC_URI = "file://hello.c file://hello.service file://COPYING"
S = "${WORKDIR}"

inherit systemd

SYSTEMD_SERVICE:${PN} = "hello.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_compile() {
    ${CC} ${CFLAGS} ${LDFLAGS} ${WORKDIR}/hello.c -o hello
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 hello ${D}${bindir}/hello

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/hello.service \
        ${D}${systemd_system_unitdir}/hello.service
}

FILES:${PN} += "${systemd_system_unitdir}/hello.service"
