# 8K Warp, TMO, 3DLUT IP System Example Design for Agilex™ 7 Devices

## Overview

![wt3-8k-overview](agi027fd-si-devkit/docs/images/canary_warp.png)

This repository contains the 8K Warp, TMO, 3DLUT IP System Example Design (WT3),
a hardware and software co-design that demonstrates the Warp, Tone Mapping
Operator (TMO) and 3D LUT IP cores from Altera®'s
[Video and Vision Processing (VVP) Suite](https://www.altera.com/products/ip/po-3150/video-and-vision-processing-suite)
in an HDMI 2.1 video pipeline. Linux on the Hard Processor System (HPS)
configures the IP at runtime and serves a web GUI.

The project is stored in a folder for its target development kit.

---

## 8K Warp, TMO, 3DLUT IP System Example Design

| | |
|---|---|
| **Target device family** | [Agilex™ 7](https://www.altera.com/products/fpga/agilex/7) |
| **Development kit** | [Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit](https://www.altera.com/products/devkit/po-3013/agilex-7-fpga-i-series-transceiver-soc-development-kit-4x-f-tile) (DK-SI-AGI027FD) |
| **Quartus® tool** | [Altera® Quartus® Prime Pro Edition version 26.3.1](https://www.altera.com/downloads/fpga-development-tools/quartus-prime-pro-edition-design-software-version-26-3-1-linux) |
| **Control plane** | Hard Processor System (HPS) running Yocto Linux and a web-GUI application |
| **Boot flows** | HPS-first (full VVP licence; self-boots from QSPI and microSD) and FPGA-first (OpenCore Plus evaluation; SOF over JTAG) |
| **Pre-built binaries** | [Release rel-26.3.1](https://github.com/altera-fpga/agilex7-ed-wt3/releases/tag/rel-26.3.1) |
| **Source code** | [agi027fd-si-devkit](https://github.com/altera-fpga/agilex7-ed-wt3/tree/rel/26.3.1/agi027fd-si-devkit) |
| **User guide** | [Documentation for the WT3 example design](https://github.com/altera-fpga/agilex7-ed-wt3/blob/rel/26.3.1/agi027fd-si-devkit/docs/doc-wt3.md) |

---

## About this repository

* Clone the repository with:

  ```bash
  git clone -b rel/26.3.1 https://github.com/altera-fpga/agilex7-ed-wt3.git
  ```

* Each release is tagged `rel-<Quartus version>` (for example `rel-26.3.1`),
  and its branch `rel/<Quartus version>` is the default branch.
