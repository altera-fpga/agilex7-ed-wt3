################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

FILESEXTRAPATHS:append := ":${THISDIR}/files"
#SRC_URI:append = '${@oe.utils.conditional("MACHINE", "agilex7_dk_si_agi027fa", "file://wt3_agilex_omnitek_dts.patch", "", d)}'
#SRC_URI:append = '${@oe.utils.conditional("MACHINE", "agilex7_dk_si_agi027fa", " file://disable_stratix10_service.cfg", "", d)}'
