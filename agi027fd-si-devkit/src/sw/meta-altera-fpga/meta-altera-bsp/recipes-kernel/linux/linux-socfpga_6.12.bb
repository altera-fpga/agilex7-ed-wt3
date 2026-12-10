LINUX_VERSION = "6.12.33"
LINUX_VERSION_SUFFIX = "-lts"
RT_LINUX_VERSION = "6.12.28"
RT_PATCH_VERSION = "10"

LIC_FILES_CHKSUM = "file://COPYING;md5=6bc538ed5bd9a7fc9398086aedcd7e46"

SRCREV = "3234b1ed89566a5e8b6c22c68bdfd36347174267"

include linux-socfpga.inc

SRC_URI:append = "${@bb.utils.contains('SOCFPGA_FEATURES', 'rt', ' https://cdn.kernel.org/pub/linux/kernel/projects/rt/6.12/older/patch-${RT_LINUX_VERSION}-rt${RT_PATCH_VERSION}.patch.gz;name=rt-patch;apply=yes', '', d)}"

SRC_URI[rt-patch.sha256sum] = "17135815ed9321c32c7c56aac1adafb66942f3a4990bd7dc7486d6237b42876f"
