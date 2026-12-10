# 8K Warp, TMO, 3DLUT IP System Example Design for Agilex™ 7 Devices

The 8K Warp, TMO, 3DLUT IP System Example Design (WT3) demonstrates the Warp,
Tone Mapping Operator (TMO) and 3D LUT IP cores from the Altera® Video and
Vision Processing (VVP) Suite in an HDMI 2.1 video pipeline, at up to 8K30 or
4K120.

* This design targets the [Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit](https://www.altera.com/products/devkit/po-3013/agilex-7-fpga-i-series-transceiver-soc-development-kit-4x-f-tile) (DK-SI-AGI027FD) with a Bitec FMC HDMI 2.1 Rev9 daughter card on FMC-B.
* For instructions on using and building the design, refer to the [User Guide](./docs/doc-wt3.md).
* To run the design without building it, use the pre-built binaries described in [Quick Start](#quick-start).

## Description

The design is a hardware and software co-design. It demonstrates:

* HDMI 2.1 receive and transmit, up to Fixed Rate Link (FRL) 6 at 48 Gbit/s,
  with Transition-Minimized Differential Signaling (TMDS) fallback.
* A VVP video pipeline: chroma resamplers, color space converters, TMO, 3D LUT,
  Warp, and a mixer with a test pattern generator background and a logo overlay.
* 10 bits per color component.
* Linux on the Hard Processor System (HPS), which discovers and configures the
  IP cores at run time, keeps the pipeline in step with the video source and
  sink, and serves a web GUI to control the IP cores in real time.
* Two boot flows:
  * **HPS-first** (full VVP licence): the board self-boots from QSPI flash and the microSD card.
  * **FPGA-first** (OpenCore Plus evaluation licence): the FPGA is programmed with a `.sof` over JTAG.

<p align="center">
  <img src="./docs/images/WT3_ED_Top_level.png" alt="High-level block diagram" width="80%">
</p>

## Project Details

- **Title**: 8K Warp, TMO, 3DLUT IP System Example Design for Agilex™ 7 Devices
- **Source**: GitHub
- **Family**: Agilex 7
- **Quartus Version**: 26.3.1
- **Development Kit**: Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit DK-SI-AGI027FD
- **Device Part**: AGIB027R31B1E1VC
- **Category**: Video/Vision
- **URL**: https://github.com/altera-fpga/agilex7-ed-wt3/tree/rel/26.3.1/agi027fd-si-devkit
- **Download URL**: https://github.com/altera-fpga/agilex7-ed-wt3/releases/tag/rel-26.3.1

---

## Documentation

- **Title**: User Guide
- **URL**: https://github.com/altera-fpga/agilex7-ed-wt3/blob/rel/26.3.1/agi027fd-si-devkit/docs/doc-wt3.md

---

## Repository Overview

The repository contains the files to create and build the 8K Warp, TMO, 3DLUT
IP System Example Design. The hardware (Quartus) and software (Yocto) flows
produce:

| Product | Type | Description |
|----|----|----|
| `.sof` | SRAM Object File | FPGA bitstream loaded over JTAG (FPGA-first flow) |
| `.rbf` | Raw Binary File | FPGA core (fabric) bitstream, loaded from the microSD card (HPS-first flow) |
| `.jic` | JTAG Indirect Configuration File | QSPI flash image carrying the HPS bootloader (HPS-first flow) |
| `.wic.gz` | Image File | microSD card image: Linux and the WT3 application |

---

## Quick Start

To run the design without building it, use the pre-built binaries.
[Getting Started](./docs/doc-wt3.md#getting-started) in the user guide has the
full procedure, including board switch and serial console settings.

1. Download the files for your boot flow from the
   [rel-26.3.1 release](https://github.com/altera-fpga/agilex7-ed-wt3/releases/tag/rel-26.3.1):
   * HPS-first: `ag7_wt3_hpsfirst.hps.jic.gz` and `ag7_wt3_ed_hpsfirst.wic.gz`.
     Unzip the `.jic` before programming it: `gunzip ag7_wt3_hpsfirst.hps.jic.gz`.
   * FPGA-first: `ag7_wt3_fpgafirst.sof` and `ag7_wt3_ed_fpgafirst.wic.gz`.
2. [Write the `.wic.gz` image to a microSD card](./docs/doc-wt3.md#writing-the-microsd-card)
   and insert it in the board.
3. Program the board. Find the cable name with `quartus_pgm -l`.
   * HPS-first, once: with S9 at ON/OFF/OFF/X, [program the QSPI flash](./docs/doc-wt3.md#programming-the-qspi-flash-hps-first),
     then power-cycle the board.

     ```bash
     quartus_pgm -c "<cable>" -m jtag -o "pvi;ag7_wt3_hpsfirst.hps.jic"
     ```

   * FPGA-first, after every power-up: with S9 at ON/ON/ON/X, [program the SOF](./docs/doc-wt3.md#programming-the-fpga-sof-fpga-first).

     ```bash
     quartus_pgm -c "<cable>" -m jtag -o "p;ag7_wt3_fpgafirst.sof"
     ```

4. Connect an HDMI source and an HDMI sink. Linux boots and the application
   starts. Open the [web GUI](./docs/doc-wt3.md#accessing-the-web-gui) at the
   address printed on the serial console.

## Building the Design

1. Clone the repository:

   ```bash
   git clone -b rel/26.3.1 https://github.com/altera-fpga/agilex7-ed-wt3.git
   cd agilex7-ed-wt3/agi027fd-si-devkit
   ```

2. Follow
   [Compiling the Example Design from Scratch](./docs/doc-wt3.md#compiling-the-example-design-from-scratch).
   In outline, for the HPS-first flow:

   ```bash
   # SW build host: build the U-Boot SPL, then copy it to this folder as u-boot-spl-dtb.hex
   (cd src/sw && KAS_MACHINE=agilex7_dk_si_agi027fa kas build kas/wt3-agilex.yml --target virtual/bootloader)

   # HW build machine: create, compile, and make the core RBF and QSPI .jic
   quartus_py scripts/create_vds_systems.py --create
   (cd scripts && quartus_sh -t project_build.tcl -compile)
   scripts/build_qspi_boot.sh u-boot-spl-dtb.hex

   # SW build host: copy the core RBF into the bitstream recipe, then build the SD image
   cp output_files/ag7_wt3_hpsfirst.core.rbf src/sw/meta-wt3-demo/recipes-bsp/fpga-bitstream/files/
   (cd src/sw && KAS_MACHINE=agilex7_dk_si_agi027fa kas build kas/wt3-agilex.yml)
   ```

   The Yocto/KAS build is described in [src/sw/README.md](./src/sw/README.md).
