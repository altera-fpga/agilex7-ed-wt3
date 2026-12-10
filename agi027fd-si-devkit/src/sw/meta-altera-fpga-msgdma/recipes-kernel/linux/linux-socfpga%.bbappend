################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI += "file://0001-altera-msgdma-driver.patch \
            file://0002-altera-msgdma-terminate-all.patch \
            file://devtool-fragment.cfg \
            "

