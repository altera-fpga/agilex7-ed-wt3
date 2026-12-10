#!/bin/bash

################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

set -euo pipefail

# ---------------------------------------------------------------------------
# Build the HPS-first boot files for WT3 from one compiled SOF and one SPL:
#
#   Step 1  post-process  -> output_files/ag7_wt3_hpsfirst.core.rbf  (FPGA fabric, for the SD card)
#   Step 2  generate .jic -> output_files/ag7_wt3_hpsfirst.hps.jic   (HPS bootloader, for QSPI)
#
# It doesn't recompile the FPGA. Compile first if needed:
#   quartus_py scripts/create_vds_systems.py --create
#   cd scripts && quartus_sh -t project_build.tcl -compile
#
# The SPL hex must be the u-boot-spl-dtb.hex from the same Yocto build as the SD
# card image. Defaults to u-boot-spl-dtb.hex in the project root; pass a path to
# override.
#
# Requirements: Quartus Prime Pro 26.3.1 with quartus_sh and quartus_pfg on PATH.
#
# Usage:
#   scripts/build_qspi_boot.sh [path/to/yocto/u-boot-spl-dtb.hex]
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
OUT_DIR="${REPO_ROOT}/output_files"

HPS_HEX="${1:-${REPO_ROOT}/u-boot-spl-dtb.hex}"

if [[ ! -f "${HPS_HEX}" ]]; then
    echo "ERROR: Yocto U-Boot SPL hex not found: ${HPS_HEX}" >&2
    echo "       Pass the Yocto-built u-boot-spl-dtb.hex that matches the SD card image:" >&2
    echo "         scripts/build_qspi_boot.sh <path/to/yocto/u-boot-spl-dtb.hex>" >&2
    exit 1
fi
if [[ ! -f "${OUT_DIR}/ag7_wt3_top.sof" && -f "${OUT_DIR}/ag7_wt3_top_time_limited.sof" ]]; then
    echo "ERROR: only an OpenCore Plus evaluation image (ag7_wt3_top_time_limited.sof) was found." >&2
    echo "       The HPS-first flow needs full IP licences. Use the FPGA-first flow to evaluate:" >&2
    echo "       quartus_py scripts/create_vds_systems.py --create --fpga-first" >&2
    exit 1
fi
if [[ ! -f "${OUT_DIR}/ag7_wt3_top.sof" ]]; then
    echo "ERROR: ${OUT_DIR}/ag7_wt3_top.sof not found. Compile the design first:" >&2
    echo "       quartus_py scripts/create_vds_systems.py --create" >&2
    echo "       cd scripts && quartus_sh -t project_build.tcl -compile" >&2
    exit 1
fi
if ! command -v quartus_sh >/dev/null 2>&1 || ! command -v quartus_pfg >/dev/null 2>&1; then
    echo "ERROR: quartus_sh/quartus_pfg not on PATH. Set up the Quartus Prime Pro environment first." >&2
    exit 1
fi

HPS_HEX="$(cd "$(dirname "${HPS_HEX}")" && pwd)/$(basename "${HPS_HEX}")"

echo "############################################################"
echo "# QSPI boot build"
echo "#   SOF     : ${OUT_DIR}/ag7_wt3_top.sof"
echo "#   SPL hex : ${HPS_HEX}"
echo "############################################################"

echo
echo "===== Step 1/2: post-process (core RBF) ====="
( cd "${SCRIPT_DIR}" && quartus_sh -t project_build.tcl -postprocess -hps_hex="${HPS_HEX}" )

echo
echo "===== Step 2/2: generate QSPI .jic ====="
"${SCRIPT_DIR}/generate_qspi_jic.sh" "${HPS_HEX}"

echo
echo "############################################################"
echo "# Done. Files in ${OUT_DIR}:"
for f in ag7_wt3_hpsfirst.core.rbf ag7_wt3_hpsfirst.hps.jic; do
    if [[ -f "${OUT_DIR}/${f}" ]]; then
        echo "#   OK       ${f}"
    else
        echo "#   MISSING  ${f}   (check the step output above)"
    fi
done
echo "#"
echo "# Next. S9 (MSEL) stays at ASx4, ON/OFF/OFF/X, throughout; no switch changes:"
echo "#   1. SD card: copy ag7_wt3_hpsfirst.core.rbf to the boot partition as top.core.rbf"
echo "#      (or into src/sw/meta-wt3-demo/recipes-bsp/fpga-bitstream/files/ before the kas build)"
echo "#   2. Program QSPI over JTAG:"
echo "#        quartus_pgm -c \"<cable>\" -m jtag -o \"pvi;${OUT_DIR}/ag7_wt3_hpsfirst.hps.jic\""
echo "#      (list cable names with: quartus_pgm -l)"
echo "#   3. Insert the SD card and power-cycle the board."
echo "############################################################"
