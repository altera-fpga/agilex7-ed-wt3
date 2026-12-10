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
# Generate the QSPI flash boot image (.jic) for the WT3 design (HPS-first).
#
# The .jic holds the HPS bootloader (U-Boot SPL). On power-up the HPS boots from
# QSPI, and U-Boot then loads the FPGA fabric from top.core.rbf on the SD card.
#
# The SPL in the .jic and the U-Boot on the SD card are a matched pair, so the
# hex MUST be the u-boot-spl-dtb.hex from the same Yocto build as the SD card
# image. A mismatched SPL may start and then stall at the hand-off. The repo
# ships no SPL, so the hex is a required argument.
#
# Requirements:
#   * Quartus Prime Pro 26.3.1 with quartus_pfg on PATH
#   * A compiled output_files/ag7_wt3_top.sof
#     (quartus_py scripts/create_vds_systems.py --create, then
#      cd scripts && quartus_sh -t project_build.tcl -compile)
#
# Usage:
#   scripts/generate_qspi_jic.sh <path/to/yocto/u-boot-spl-dtb.hex>
#
# Output (in output_files/):
#   ag7_wt3_hpsfirst.hps.jic   program this into QSPI
#   ag7_wt3_hpsfirst.core.rbf  byproduct of the .jic split; deleted unless a core
#                              RBF was already there (e.g. from post-processing),
#                              which is kept.
# ---------------------------------------------------------------------------

# On-board QSPI flash, the FD devkit's FPGA part (flash loader), and AS x4 mode.
DEVICE=MT25QU02G
FLASH_LOADER=AGIB027R31B1E1VC
MODE=ASX4

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
OUT_DIR="${REPO_ROOT}/output_files"

SOF="${SOF:-ag7_wt3_top.sof}"
OUT=ag7_wt3_hpsfirst

HPS_UBOOT_HEX="${1:-}"

if [[ -z "${HPS_UBOOT_HEX}" ]]; then
    echo "ERROR: no bootloader hex given." >&2
    echo "       Pass the Yocto-built u-boot-spl-dtb.hex that matches the SD card image:" >&2
    echo "         scripts/generate_qspi_jic.sh <path/to/yocto/u-boot-spl-dtb.hex>" >&2
    echo "       e.g. src/sw/build/tmp/deploy/images/agilex7_dk_si_agi027fa/u-boot-spl-dtb.hex" >&2
    exit 1
fi
if ! command -v quartus_pfg >/dev/null 2>&1; then
    echo "ERROR: quartus_pfg not on PATH. Set up the Quartus Prime Pro environment first." >&2
    exit 1
fi
if [[ ! -f "${OUT_DIR}/${SOF}" ]]; then
    echo "ERROR: ${OUT_DIR}/${SOF} not found. Compile the design first:" >&2
    echo "       quartus_py scripts/create_vds_systems.py --create" >&2
    echo "       cd scripts && quartus_sh -t project_build.tcl -compile" >&2
    exit 1
fi
if [[ ! -f "${HPS_UBOOT_HEX}" ]]; then
    echo "ERROR: bootloader hex not found: ${HPS_UBOOT_HEX}" >&2
    exit 1
fi
HPS_UBOOT_HEX="$(cd "$(dirname "${HPS_UBOOT_HEX}")" && pwd)/$(basename "${HPS_UBOOT_HEX}")"

cd "${OUT_DIR}"

# The .jic split writes its own core RBF under the same name as the SD card
# flow's. Only remove it if there wasn't one here before.
CORE_RBF="${OUT}.core.rbf"
core_rbf_preexisted=0
[[ -f "${CORE_RBF}" ]] && core_rbf_preexisted=1

echo "# INFO : Generating QSPI .jic (${DEVICE} / ${FLASH_LOADER}) from ${SOF}"
echo "# INFO : Bootloader hex: ${HPS_UBOOT_HEX}"

quartus_pfg -c "${SOF}" "${OUT}.jic" \
    -o hps_path="${HPS_UBOOT_HEX}" \
    -o device="${DEVICE}" \
    -o flash_loader="${FLASH_LOADER}" \
    -o mode="${MODE}" \
    -o hps=1

if [[ "${core_rbf_preexisted}" -eq 0 ]]; then
    rm -f "${CORE_RBF}"
else
    echo "# INFO : Kept existing ${CORE_RBF} (from post-processing)."
fi

echo "# INFO : Done. Program QSPI over JTAG. S9 (MSEL) stays at ASx4, ON/OFF/OFF/X;"
echo "#        JTAG programming works without changing it:"
echo "         quartus_pgm -c 1 -m jtag -o \"pvi;${OUT_DIR}/${OUT}.hps.jic\""
