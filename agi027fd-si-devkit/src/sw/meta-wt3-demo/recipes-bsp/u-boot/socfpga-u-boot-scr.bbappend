# *******************************************************************************
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided to
# you ("License"). This code and the related documents are provided as is, with no
# express or implied warranties other than those that are expressly stated in the 
# License.
# *******************************************************************************/

# WT3 has no full HPS-to-FPGA bridge (S2F_Width = 0), so a plain "bridge enable"
# fails. Enable only the lightweight HPS-to-FPGA (bit 1) and FPGA-to-HPS (bit 2)
# bridges, in both boot modes: the base recipe enables none in FPGA-first.
do_configure:append() {
    if [ -f ${S}/uboot.txt ]; then
        sed -i -e '/^bridge enable;$/d' -e '/^booti /i bridge enable 0x6;' ${S}/uboot.txt
    fi
}
