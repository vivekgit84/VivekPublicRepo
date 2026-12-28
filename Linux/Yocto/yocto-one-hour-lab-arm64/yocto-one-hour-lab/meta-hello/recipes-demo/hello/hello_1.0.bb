SUMMARY = "A tiny hello-world application"
DESCRIPTION = "A minimal C application packaged by a custom Yocto layer"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://COPYING;md5=bafbd63b289753d483c5cd14a6e4abd8"

SRC_URI = "file://hello.c file://COPYING"
S = "${WORKDIR}"

do_compile() {
    ${CC} ${CFLAGS} ${LDFLAGS} ${WORKDIR}/hello.c -o hello
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 hello ${D}${bindir}/hello
}
