# 8K Warp, TMO, 3DLUT IP System Example Design for Agilex™ 7 Devices

This design is compatible with
[Altera® Quartus® Prime Pro Edition software version 26.3.1](https://www.altera.com/downloads/fpga-development-tools/quartus-prime-pro-edition-design-software-version-26-3-1-linux).

> **Important:** This document contains hyperlinks to related documentation. Figures and screenshots are examples. The hardware and software that you observe may differ slightly from the figures in this document.

---

## Contents

* [Overview](#overview)
* [Features and Specifications](#features-and-specifications)
* [Prerequisites](#prerequisites)
* [How the Design Boots](#how-the-design-boots)
* [Getting Started](#getting-started)
* [Setting Up the Development Kit](#setting-up-the-development-kit)
* [Testing the Example Design on the Development Kit](#testing-the-example-design-on-the-development-kit)
* [Compiling the Example Design from Scratch](#compiling-the-example-design-from-scratch)
* [Functional Description](#functional-description)
* [Additional Information](#additional-information)
* [Related Documents](#related-documents)
* [Notices & Disclaimers](#notices--disclaimers)

---

## Overview

The 8K Warp, TMO, 3DLUT IP System Example Design (WT3) demonstrates the Warp,
Tone Mapping Operator (TMO) and 3D LUT IP cores from the Altera® Video and
Vision Processing (VVP) Suite as part of a video processing system. The wider
pipeline contains further VVP IP cores and HDMI 2.1 connectivity IP for both
ingress and egress of external video. The design is an example of an advanced
video processing system.

<table>
  <tr>
    <td align="center"><img src="./images/wt3-input.jpg" alt="Input frame" width="100%"><br><em>Input frame</em></td>
    <td align="center"><img src="./images/wt3-processed.jpg" alt="Processed frame" width="100%"><br><em>Processed frame</em></td>
  </tr>
</table>
<p align="center"><em>WT3 System Example Design Processing Example</em></p>

The HDMI 2.1 links support data rates up to 48 Gbit/s (FRL 6). The main video
pipeline processes 4 pixels in parallel at 600 MHz, so it handles resolutions
up to 8K30 or 4K120. The HDMI Rx core converts video into the Altera® FPGA
Streaming Video Protocol, an AXI4-Stream based protocol that connects to the
other IP cores in the VVP Suite.

The design is a hardware and software co-design:

* The hardware comprises HDMI connectivity IP, the Hard Processor System (HPS)
  and VVP IP cores including Warp, TMO and 3D LUT. A Chroma Resampler and a
  Color Space Converter at each end of the pipeline convert YCbCr input to RGB
  (the main pipeline works in RGB) and can convert the output back to YCbCr.
  * The **Warp** applies an arbitrary image transform to the video stream, from
    simple rotations to complex geometric corrections for camera lenses or
    projectors.
  * The **TMO** adapts the processing of an image region by region (tile
    based), bringing out latent image detail.
  * The **3D LUT** maps one colour space to another using interpolated values
    from a lookup table, for example for chroma keying, dynamic range
    conversion or artistic effects.
* The software is an application running on Linux on the HPS. Its backend
  discovers the IP cores at run time and configures them, and feedback loops
  keep the hardware in step, for example when the video source or sink
  changes resolution. Its frontend is a web-based Graphical User Interface
  (GUI), served by the board, that controls the IP cores in real time.

The following diagram shows how the software on the HPS Arm CPUs interacts
with the hardware in the programmable logic.

<p align="center">
  <img src="./images/WT3_ED_Top_level.png" alt="High-level block diagram" width="80%">
  <br><em>High-Level Block Diagram of the WT3 System Example Design</em>
</p>

---

## Features and Specifications

* **HDMI 2.1 input**, up to 48 Gbit/s (FRL 6). Supported modes:
  * 8K30, 8-bit and 10-bit colour depth
  * 4K30, 4K60, 4K120, 8-bit and 10-bit colour depth
  * 1080p30, 1080p60, 8-bit and 10-bit colour depth
* **Frontend video pipeline** (RGB or YCbCr):
  * Chroma resampler to convert from 4:2:2 or 4:2:0 to 4:4:4
  * Color space converter to convert from YCbCr to RGB
* **Backend video pipeline** (RGB, 10 bits per colour):
  * WT3 pipeline: Tone Mapping Operator, 3D LUT and Warp IP cores
  * Mixer: test pattern generator background, WT3 output, and logo overlay
  * Color space converter to optionally convert from RGB to YCbCr
  * Chroma resampler to optionally convert from 4:4:4 to 4:2:2 or 4:2:0
* **HDMI 2.1 output**, up to 48 Gbit/s (FRL 6), with the same modes as the input
* **Software on the HPS** (quad-core Arm Cortex-A53):
  * Yocto (Poky) Linux with Altera® FPGA layers, built with KAS
  * Web GUI to control the Warp, TMO, 3D LUT, mixer, logo and HDMI output
* **Two boot flows**: HPS-first (self-boots from QSPI and microSD; full VVP
  licence) and FPGA-first (SOF over JTAG; OpenCore Plus evaluation licence)

---

## Prerequisites

### Hardware Requirements

* [Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit](https://www.altera.com/products/devkit/po-3013/agilex-7-fpga-i-series-transceiver-soc-development-kit-4x-f-tile) (**DK-SI-AGI027FD**)

<p align="center">
  <img src="./images/ag7-xcvr-soc-devkit.png" alt="Development kit" width="80%">
  <br><em>Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit (DK-SI-AGI027FD)</em>
</p>

* [Bitec FMC HDMI 2.1 Rev9 Daughter Card](https://bitec-dsp.com/product/fmc-hdmi-2-1-daughter-card/), installed on **FMC-B**
* HPS OOBE daughter card (included with the kit)
* microSD card, U1, 16 GB or larger
* 16 GB DDR4 DIMM (MTA18ASF2G72PZ-3G2J3, included with the kit)
* USB cable for JTAG programming
* USB mini-B cable for the HPS serial console (FTDI FT232R on the OOBE card)
* RJ45 Ethernet cable for the HPS network connection
* 8K HDMI 2.1 monitor or TV (4K sinks also work)
* Video source, up to 8K30
* Two HDMI 2.1 certified cables (Rx and Tx)
* Laptop or PC

### Software Requirements to Run

* Host PC with about 8 GB of RAM, running Linux or Windows
* Serial terminal: GtkTerm, picocom or `screen` on Linux;
  [Tera Term](https://github.com/TeraTermProject/teraterm/releases) or
  [PuTTY](https://www.chiark.greenend.org.uk/~sgtatham/putty/latest.html) on Windows
  * Windows: the FTDI FT232R USB UART driver
  * Linux: membership of the `dialout` group (or `sudo`) to open `/dev/ttyUSB0`
* A microSD card writer: [USBImager](https://bztsrc.gitlab.io/usbimager/)
  (Windows, Linux, macOS), [Win32DiskImager](https://sourceforge.net/projects/win32diskimager)
  (Windows), or `bmaptool` or `dd` (Linux)
* Altera® Quartus® Prime Pro Edition 26.3.1 Programmer and Tools
* An Ethernet connection from the host to the board, direct or through a
  switch or router. You may need to disconnect a VPN on the host.
* A web browser

### Software Requirements to Build

* Linux (Ubuntu 22.04 tested, including under WSL2)
* About 72 GB free disk (about 2 GB for the Quartus® build and 70 GB for Yocto/KAS)
* About 32 GB of RAM for the Yocto/KAS build
* Python, pip and [KAS](https://kas.readthedocs.io/en/latest/) for the Yocto build
* The `en_US.UTF-8` locale (`sudo locale-gen en_US.UTF-8`); bitbake refuses to run without it
* [Altera® Quartus® Prime Pro Edition 26.3.1 Linux](https://www.altera.com/downloads/fpga-development-tools/quartus-prime-pro-edition-design-software-version-26-3-1-linux)
  with Agilex™ 7 support
* An X display for Visual Design Studio. On a headless machine,
  `scripts/create_vds_systems.py` starts `Xvfb` when `DISPLAY` is unset.

> **WSL tips:** Build in the Linux home folder (`~`), not under `/mnt/c`. Corporate VPNs can block WSL's network access, so disconnect the VPN for the Yocto build. Windows can reach WSL files at `\\wsl.localhost\Ubuntu\home\<user>\...`.

### License Requirements

* **HPS-first flow** (self-boots from QSPI and microSD): full licences for the
  [VVP IP Suite, VVP Warp IP, VVP Tone Mapping Operator IP and VVP 3D LUT IP](https://www.altera.com/products/ip/po-3150/video-and-vision-processing-suite).
* **FPGA-first flow**: the OpenCore Plus evaluation licence.

> **Note:** The free OpenCore Plus feature lets you evaluate licensed IP cores in simulation and hardware before purchase. It has two modes: untethered, where the design runs for a limited time, and tethered, where it runs for longer or indefinitely while a JTAG cable connects the development kit to the host. All video IP cores that use OpenCore Plus time out together when any one of them times out.

### Repository and Release Tag

| Component | Location | Branch / Tag |
|-----------|----------|--------------|
| Source repository | [altera-fpga/agilex7-ed-wt3](https://github.com/altera-fpga/agilex7-ed-wt3/tree/rel/26.3.1/agi027fd-si-devkit) | `rel/26.3.1` |
| Pre-built binaries | [Release rel-26.3.1](https://github.com/altera-fpga/agilex7-ed-wt3/releases/tag/rel-26.3.1) | `rel-26.3.1` |

> **Note:** This system example design is provided for demonstration only. The design is not suitable for production or final deployment.

---

## How the Design Boots

In the **HPS-first** flow the board **self-boots from QSPI flash**. The boot
order is **HPS bootloader (from QSPI) → FPGA core (from SD) → Linux → application**:

1. The **microSD card** holds the Yocto Linux image *and* the FPGA core
   configuration (`ag7_wt3_hpsfirst.core.rbf`, installed on the card as
   `top.core.rbf`).
2. The **HPS bootloader** (U-Boot SPL) is written **once** into the on-board
   QSPI flash (`MT25QU02G`) as `ag7_wt3_hpsfirst.hps.jic`, over JTAG, with
   **S9** left at its default **ASx4 (QSPI)** setting.
3. On every power-up the HPS runs the SPL from QSPI, U-Boot loads the FPGA core
   from the SD card, then Linux boots and starts the WT3 application, with no
   host attached.

> **Note:** The U-Boot SPL in the `.jic` must come from the same Yocto build as the SD-card image. The SPL hands off to the U-Boot on the SD card, and the two are a matched pair; a mismatched SPL can start and then stall at the hand-off.

> **Note:** JTAG is rarely needed. Program the `.jic` the first time, and again when the U-Boot SPL changes or an FPGA rebuild changes I/O, PLL or transceiver settings. Changes that only affect the core fabric or the application don't need a re-flash.

In the **FPGA-first** flow you program `ag7_wt3_fpgafirst.sof` over JTAG after
each power-up; it carries its own copy of the SPL. QSPI is not used.

---

## Getting Started

There are three ways to use the design:

| Flow | Licence | What you do |
|------|---------|-------------|
| **1. Run the pre-built binaries** | None to run | [Download the binaries](#downloading-the-pre-built-binaries), [set up the kit](#setting-up-the-development-kit), [write the SD card](#writing-the-microsd-card), [program the QSPI flash](#programming-the-qspi-flash-hps-first) and [start the design](#starting-the-design) |
| **2. Build FPGA-first** | OpenCore Plus evaluation | [Build the FPGA-first SD image and SOF](#fpga-first-flow), [write the SD card](#writing-the-microsd-card), then [program the SOF](#programming-the-fpga-sof-fpga-first) after each power-up |
| **3. Build HPS-first** | Full VVP licence | [Build the bootloader, FPGA, boot files and SD image](#hps-first-flow), [write the SD card](#writing-the-microsd-card) and [program the QSPI flash](#programming-the-qspi-flash-hps-first) |

### Downloading the Pre-built Binaries

Download the binaries from the [rel-26.3.1 release](https://github.com/altera-fpga/agilex7-ed-wt3/releases/tag/rel-26.3.1):

| File | Description |
|------|-------------|
| `ag7_wt3_hpsfirst.hps.jic.gz` | HPS-first QSPI image, compressed. Program once; the board then boots from the microSD card. |
| `ag7_wt3_ed_hpsfirst.wic.gz` | HPS-first microSD image: the complete HPS-first design (full VVP licence flow) |
| `ag7_wt3_ed_fpgafirst.wic.gz` | FPGA-first microSD image |
| `ag7_wt3_fpgafirst.sof` | FPGA-first SOF. Program it over JTAG after every power-up. |
| `u-boot-spl-dtb.hex` | The U-Boot SPL built into the `.jic` and the `.sof`. Only needed to rebuild the FPGA for use with the pre-built microSD images. |

Unzip the `.jic` before programming it: `gunzip ag7_wt3_hpsfirst.hps.jic.gz` on
Linux, or 7-Zip on Windows. To write a `.wic.gz` image, see
[Writing the microSD Card](#writing-the-microsd-card).

The QSPI `.jic` and the HPS-first microSD image are a matched pair (the same
U-Boot SPL). Use them together.

---

## Setting Up the Development Kit

> **Warning:** Handle electrostatic discharge (ESD)-sensitive equipment, such as boards and microSD cards, only when you are properly grounded and working at an ESD-safe workstation.

1. Install the DDR4 DIMM in the slot shown in the image below, the Bitec HDMI
   2.1 Rev9 daughter card on **FMC-B**, and the HPS OOBE card.
2. Set the switches as follows (X = don't care):

   | Switch | Configuration |
   |-|-|
   | S20 [1:4] | ON/ON/ON/ON |
   | S19 [1:4] | OFF/OFF/ON/ON |
   | S22 [1:4] | OFF/OFF/OFF/OFF |
   | S1 [1:4] | OFF/OFF/OFF/OFF |
   | S9 [1:4] (MSEL) | ASx4 (QSPI): ON/OFF/OFF/X (factory default; HPS-first flow, including QSPI programming)<br>JTAG: ON/ON/ON/X (FPGA-first SOF flow only) |
   | S6 [1:4] | OFF/OFF/OFF/OFF |
   | S23 [1:4] | OFF/ON/ON/ON |
   | S4 [1:4] | X/X/X/ON |
   | S10 [1:4] | ON/OFF/OFF/OFF |
   | S15 [1:4] | OFF/OFF/OFF/OFF |

   S23 and S4[4] are clock multiplexer selects. S23 routes the Si5391B outputs
   to the FPGA: OUT0 (HDMI Rx TMDS reference), OUT6 (HDMI Tx video clock),
   OUT9 (FRL reference) and OUT5 (HDMI Tx TMDS reference), in switch order.
   S4[4] routes the Si5332 OUT3 output and must be ON; S4[1:3] don't affect
   this design. The application programs the Si5391B output frequencies over
   I2C at start-up; you don't set them.

<p align="center">
  <img src="./images/devkit_setup_cutout_labelled_small.png" alt="Development kit connections" width="80%">
  <br><em>Development Kit (DK-SI-AGI027FD) with Daughter Cards and Connections</em>
</p>

3. Connect the USB cable from the port labelled JTAG to the host PC, for JTAG.
4. Connect the USB mini-B cable from the OOBE card's serial port (labelled
   HPS UART) to the host PC. This is the HPS serial console (FTDI FT232R), not
   a JTAG UART. Use the port that appears when you plug the cable in:
   * Windows: a COM port (install the FTDI driver if needed); use PuTTY or Tera Term.
   * Linux: usually `/dev/ttyUSB0`; for example `screen /dev/ttyUSB0 115200`
     (exit with Ctrl-A then K).
   * Settings: **115200 baud, 8N1, no flow control**. Open the terminal before
     powering on to see the whole boot.
5. Connect an Ethernet cable from the OOBE card's Ethernet port (labelled HPS
   ethernet) to the same network as the host PC.
6. Connect an HDMI source to the daughter card's **Rx** port and a monitor to its **Tx** port.

---

## Testing the Example Design on the Development Kit

### Writing the microSD Card

The `.wic` inside the `.wic.gz` is a complete, partitioned disk image: a FAT
`boot` partition (U-Boot, the kernel, the device tree and, for HPS-first,
`top.core.rbf`) and an ext4 `root` partition. Write it to the whole card in
one operation.

* **Linux:** `sudo bmaptool copy <name>.wic.gz /dev/sd<X>`. This uses the
  `.wic.bmap` from the same folder, which a local Yocto build produces; for
  the pre-built images, which have no `.wic.bmap`, add `--nobmap`. Find the
  device with `lsblk` or `cat /proc/partitions`. Alternatively, `gunzip -k <name>.wic.gz`, then
  `sudo dd if=<name>.wic of=/dev/sd<X> bs=1M && sync`.
* **Windows, Linux or macOS:** [USBImager](https://bztsrc.gitlab.io/usbimager/)
  writes the `.wic.gz` directly.
* **Windows:** extract the `.wic` with [7-Zip](https://www.7-zip.org), then
  write it with [Win32DiskImager](https://sourceforge.net/projects/win32diskimager)
  (set the file filter to `*.*` to see the `.wic`):

<p align="center">
  <img src="./images/wic.jpg" alt="Win32DiskImager with the .wic image selected" width="60%">
  <br><em>Writing the microSD Card with Win32DiskImager</em>
</p>

> **Note:** WSL cannot write a raw SD card, so do the write on the Windows side. Copy the timestamped `.wic.gz` (not the symlink) out of `\\wsl.localhost\Ubuntu\home\<user>\...\deploy\images\agilex7_dk_si_agi027fa\` to a normal Windows folder first, and extract it there.

Turn off the board and insert the microSD card in the slot on the OOBE card.

### Programming the QSPI Flash (HPS-first)

This is a one-time step for the HPS-first flow. It writes the HPS bootloader
(U-Boot SPL) into the on-board QSPI flash; the board then self-boots on power
alone. Leave **S9** at **ON/OFF/OFF/X** throughout: JTAG programming of the
QSPI flash does not depend on S9.

1. With the board powered and the JTAG cable connected, program the `.jic`:

   ```bash
   quartus_pgm -c "<cable>" -m jtag -o "pvi;ag7_wt3_hpsfirst.hps.jic"
   ```

   Find the cable name with `quartus_pgm -l`. For the kit's on-board USB-Blaster
   it looks like `Agilex I-Series SOC Dev Kit [3-4]`; the bracketed port varies.

   The `pvi;` prefix and the quotes are required. If the JTAG chain has more
   than one device, append the device index, for example
   `-o "pvi;ag7_wt3_hpsfirst.hps.jic@1"`.

   Or use the Quartus® Programmer GUI. Set up the hardware as shown, click
   **Auto Detect**, select **AGIB027R31B1E1VC**, click **Change File** and
   choose `ag7_wt3_hpsfirst.hps.jic`. The flash shows as **MT25QU02G**. Tick
   **Program/Configure** and click **Start**; programming takes several minutes.

<p align="center">
  <img src="./images/hw-setup-set.png" alt="Programmer hardware setup" width="60%">
  <br><em>Programmer GUI—Hardware Settings</em>
</p>

<p align="center">
  <img src="./images/programmer-agx7.png" alt="Programmer after Auto Detect" width="100%">
  <br><em>Programmer After Auto Detect</em>
</p>

<p align="center">
  <img src="./images/programmer-agx7-2.png" alt="Programming the QSPI flash" width="100%">
  <br><em>Programming the QSPI Flash with the JIC File</em>
</p>

> **Note:** `jtagconfig` may show the device as `AGFB027R24C…` plus a `10M16S` MAX 10 board controller. In the Programmer GUI, select **AGIB027R31B1E1VC**.

2. Check that **S9** is **ON/OFF/OFF/X**, then power-cycle the board.

> **Note:** Re-flash the QSPI when the U-Boot SPL changes (a new SD-card image with a new bootloader), or when an FPGA rebuild changes I/O, PLL or transceiver settings. The `.jic` holds the FPGA's periphery configuration as well as the SPL. When in doubt, re-flash.

> **Note:** If nothing boots after power-up, the usual cause is S9 left in JTAG mode (ON/ON/ON/X). Check that S9 is at ON/OFF/OFF/X and that the QSPI flash was programmed.

### Programming the FPGA SOF (FPGA-first)

1. Set **S9** to JTAG configuration (**ON/ON/ON/X**), so nothing boots from
   QSPI, and power on the board.
2. Program the SOF, after every power-up:

   ```bash
   quartus_pgm -c "<cable>" -m jtag -o "p;ag7_wt3_fpgafirst.sof"
   ```

   With an OpenCore Plus evaluation build, the file is
   `ag7_wt3_fpgafirst_time_limited.sof`, and the video IP cores stop after a
   limited time. See the OpenCore Plus note under [License Requirements](#license-requirements).

### Starting the Design

1. Power up the board. Linux boots and the WT3 application starts automatically.
2. A few seconds after Linux boots, the application reads the monitor's EDID
   and picks an output format (for example `1920x1080p @60 RGB 8 bit` on an HD
   TV). Video from the HDMI source is processed and shown. With no source
   connected, the mixer shows a solid background.
3. The Altera logo appears in the top-right corner.

The output uses FRL whenever the sink supports it, and TMDS otherwise. The
application reads the sink's EDID only on a hot-plug, so after changing the
EDID on an HDMI analyser, re-plug the HDMI output cable.

### Accessing the Web GUI

The application prints the web address of the GUI on the serial console when
it starts, in a form like:

```
Connect your browser to http://agilex7dksiagi027fa-<suffix>
or http://10.0.27.17
```

> **Note:** The board's Linux hostname uses the FA Yocto machine name (`agilex7dksiagi027fa-…`) even though this release targets the FD development kit (DK-SI-AGI027FD).

To see the address again, log in on the serial console as `root` (no
password) and run:

```
# cat /tmp/warp-demo.log | grep http://
```

or show the board's IP addresses:

```
# ip a show eth0
2: eth0: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc mq qlen 1000
    link/ether ee:96:01:f9:8a:fe brd ff:ff:ff:ff:ff:ff
    inet 10.0.27.17/24 brd 10.0.27.255 scope global dynamic eth0
       valid_lft 86243sec preferred_lft 86243sec
    inet6 fe80::ec96:1ff:fef9:8afe/64 scope link
       valid_lft forever preferred_lft forever
```

By default the board takes an IP address from a DHCP server on the local
network. To assign a static IPv4 address, see
[Using a Static IP Address](./sw-funct-descr.md#using-a-static-ip-address). If
the board is connected directly to a host PC with IPv6 enabled, it gets a
link-local IPv6 address, which you can also use.

Open the address in a web browser (such as Chrome) on any device on the same
network, for example `http://10.0.27.17` for IPv4, or
`http://[fe80::ec96:1ff:fef9:8afe]` for IPv6 (note the square brackets).

<table>
  <tr>
    <td align="center"><img src="./images/browser-ipv4.png" alt="Connecting with IPv4" width="100%"><br><em>IPv4</em></td>
    <td align="center"><img src="./images/browser-ipv6.png" alt="Connecting with IPv6" width="100%"><br><em>IPv6</em></td>
  </tr>
</table>

After the Altera® splash screen, the web GUI appears:

<p align="center">
  <img src="./images/web-ui-main.png" alt="WT3 web GUI" width="100%">
  <br><em>WT3 System Example Design Web GUI</em>
</p>

For a description of the GUI controls, see the
[Web GUI Functional Description](./ui-funct-descr.md).

---

## Compiling the Example Design from Scratch

### Build-and-Program Flow

The hardware (Quartus) and software (Yocto) builds are independent except for
**two files that cross between them** in the HPS-first flow:

| File | Built by | Consumed by | Direction |
|------|----------|-------------|-----------|
| **`u-boot-spl-dtb.hex`** (HPS bootloader, U-Boot SPL) | SW build (Yocto run 1) | HW post-process: baked into the core RBF and the `.jic` | SW → HW |
| **`ag7_wt3_hpsfirst.core.rbf`** (FPGA fabric) | HW post-process | SW build (Yocto run 2): baked into the `.wic` as `top.core.rbf` | HW → SW |

The diagram is an overview of the HPS-first flow; the steps with exact
commands follow it.

```mermaid
flowchart TB
    repo[("Git repo: agilex7-ed-wt3")]

    subgraph SW["Software domain: Linux or WSL build host"]
        direction TB
        k1["Yocto/KAS run 1: bootloader only<br/>kas build kas/wt3-agilex.yml --target virtual/bootloader"]
        spl["u-boot-spl-dtb.hex"]
        k2["Yocto/KAS run 2: full image<br/>kas build kas/wt3-agilex.yml"]
        wic["wt3-demo-image .wic.gz<br/>core RBF installed as top.core.rbf"]
        sd["Write the .wic to the microSD card"]
    end

    subgraph HW["Hardware domain: Quartus build machine"]
        direction TB
        q1["Create, generate, compile<br/>create_vds_systems.py --create<br/>project_build.tcl -compile"]
        sof["ag7_wt3_top.sof"]
        pp["Post-process and JIC<br/>scripts/build_qspi_boot.sh u-boot-spl-dtb.hex"]
        jic["ag7_wt3_hpsfirst.hps.jic"]
        rbf["ag7_wt3_hpsfirst.core.rbf"]
        pgm["Program the .jic to QSPI over JTAG<br/>quartus_pgm -c &lt;cable&gt; -m jtag -o pvi;ag7_wt3_hpsfirst.hps.jic"]
    end

    board(["Board programmed: S9 at ASx4, power on"])

    repo --> k1 --> spl
    repo --> q1 --> sof --> pp
    spl -- "SW to HW" --> pp
    pp --> jic --> pgm --> board
    pp --> rbf
    rbf -- "HW to SW" --> k2 --> wic --> sd --> board

    classDef hwArt fill:#cfe2ff,stroke:#3d6fb6,color:#000
    classDef swArt fill:#fff3bf,stroke:#b59b00,color:#000
    classDef bothArt fill:#c3f0ea,stroke:#2a9d8f,color:#000
    class sof hwArt
    class spl swArt
    class jic,rbf,wic bothArt
    style HW fill:#f3f7fd,stroke:#3d6fb6
    style SW fill:#fdfbef,stroke:#b59b00
```

*Colour key: blue = hardware artifact, yellow = software artifact, teal = combined hardware + software artifact.*

The HPS-first sequence:

1. **Yocto run 1** builds only the bootloader and produces `u-boot-spl-dtb.hex`.
   It needs nothing from the hardware side.
2. **FPGA compile** produces `ag7_wt3_top.sof`. It needs nothing from the
   software side, so run it in parallel with step 1.
3. **Post-process** combines the `.sof` and the SPL into
   `ag7_wt3_hpsfirst.core.rbf` and `ag7_wt3_hpsfirst.hps.jic`.
4. **Yocto run 2** builds the full SD-card image with the core RBF inside.
5. **Program** the `.jic` to QSPI once, write the SD card, and power on.

The FPGA-first flow is simpler: one Yocto build produces both the SD-card
image and the SPL, and the SPL goes into `ag7_wt3_fpgafirst.sof`. Only that one
file crosses between the builds; there is no core RBF and no `.jic`, and the
FPGA is programmed over JTAG after every power-up:

```mermaid
flowchart TB
    repo[("Git repo: agilex7-ed-wt3")]

    subgraph SW["Software domain: Linux or WSL build host"]
        direction TB
        k1["Yocto/KAS: full FPGA-first image<br/>kas build kas/wt3-agilex-fpga-first.yml"]
        spl["u-boot-spl-dtb.hex"]
        wic["wt3-demo-image .wic.gz<br/>no core RBF"]
        sd["Write the .wic to the microSD card"]
    end

    subgraph HW["Hardware domain: Quartus build machine"]
        direction TB
        q1["Create (FPGA-first) and compile<br/>create_vds_systems.py --create --fpga-first<br/>project_build.tcl -compile"]
        sof["ag7_wt3_top.sof"]
        pp["Post-process<br/>project_build.tcl -postprocess -fpga_first -hps_hex=../u-boot-spl-dtb.hex"]
        ffsof["ag7_wt3_fpgafirst.sof"]
        pgm["Program the SOF over JTAG after every power-up<br/>quartus_pgm -c &lt;cable&gt; -m jtag -o p;ag7_wt3_fpgafirst.sof"]
    end

    board(["Board running: S9 at JTAG (ON/ON/ON/X)"])

    repo --> q1 --> sof --> pp
    repo --> k1
    k1 --> spl
    spl -- "SW to HW" --> pp
    pp --> ffsof --> pgm --> board
    k1 --> wic --> sd --> board

    classDef hwArt fill:#cfe2ff,stroke:#3d6fb6,color:#000
    classDef swArt fill:#fff3bf,stroke:#b59b00,color:#000
    classDef bothArt fill:#c3f0ea,stroke:#2a9d8f,color:#000
    class sof hwArt
    class spl,wic swArt
    class ffsof bothArt
    style HW fill:#f3f7fd,stroke:#3d6fb6
    style SW fill:#fdfbef,stroke:#b59b00
```

*FPGA-first build-and-program flow. Same colour key as above; here the SD-card image is a pure software artifact, because it carries no FPGA bitstream.*

If the FPGA and the software are built on the same machine, no copying is
needed between steps. Each command block below says where it runs:

| Label | Where | Typical commands |
|-------|-------|------------------|
| **HW build machine** | Linux machine with Quartus Prime Pro and the IP licences | `quartus_sh`, `quartus_pfg`, `quartus_pgm` |
| **SW build host** | Linux host (Ubuntu 22.04 tested, including under WSL2) | `kas`, `git`, `scp` |

### Cloning the Repository

Clone on each build machine (or once, if one machine does both):

```bash
cd <workspace>
git clone -b rel/26.3.1 https://github.com/altera-fpga/agilex7-ed-wt3.git
cd agilex7-ed-wt3/agi027fd-si-devkit
```

All paths below are relative to
`agi027fd-si-devkit/`. See [Software Requirements to Build](#software-requirements-to-build)
for the tools and the Yocto host packages ([src/sw/README.md](../src/sw/README.md)
lists them).

### HPS-first Flow

#### Step 1. Yocto/KAS Run 1: Build the Bootloader

**SW build host.** Start this first. It builds only the HPS bootloader (U-Boot
SPL), which the hardware post-process needs. It does not need the core RBF.

```bash
cd src/sw
KAS_MACHINE=agilex7_dk_si_agi027fa kas build kas/wt3-agilex.yml --target virtual/bootloader
```

The SPL is written to
`src/sw/build/tmp/deploy/images/agilex7_dk_si_agi027fa/u-boot-spl-dtb.hex`.
Copy it to the root of the board folder on the HW build machine as
`u-boot-spl-dtb.hex`, for example:

```bash
scp build/tmp/deploy/images/agilex7_dk_si_agi027fa/u-boot-spl-dtb.hex \
    user@<HW_BUILD_MACHINE>:/path/to/agilex7-ed-wt3/agi027fd-si-devkit/u-boot-spl-dtb.hex
```

> **Note:** The hex in the deploy folder is a symlink (to `u-boot-spl-dtb.hex-agilex-socdk-atf-v2025.07`). `scp` and `cp -L` copy the real file. Windows Explorer can't copy it over `\\wsl.localhost`, so copy it from inside WSL, for example `cp -L <deploy>/u-boot-spl-dtb.hex /mnt/c/Users/<you>/`.

> **Note:** The Yocto build downloads a lot of source. If your network needs a proxy, export `http_proxy`, `https_proxy` and `no_proxy` in the build shell before running `kas build`.

#### Step 2. Create and Compile the FPGA Design

**HW build machine.** Run this in parallel with step 1.

```bash
quartus_py scripts/create_vds_systems.py --create
cd scripts
quartus_sh -t project_build.tcl -compile
cd ..
```

`quartus_py` is the Python 3 interpreter that ships with Quartus Prime (in
`quartus/bin`). `create_vds_systems.py` runs project creation and Visual Design Studio (VDS)
generation as separate `quartus_sh` processes (required since Quartus 26.3) and
provides an X display if needed. Generation takes about 10 minutes and
compilation about 1.5 hours on a server. The result is
`output_files/ag7_wt3_top.sof`.

#### Step 3. Make the Boot Files (Core RBF and QSPI `.jic`)

**HW build machine.** With `ag7_wt3_top.sof` compiled and `u-boot-spl-dtb.hex`
copied in, one command bakes the SPL into the `.sof` and produces both boot
files without recompiling:

```bash
scripts/build_qspi_boot.sh u-boot-spl-dtb.hex
```

| Output file (in `output_files/`) | Use |
|-------------|-----|
| **`ag7_wt3_hpsfirst.core.rbf`** | FPGA fabric. Copy to the SW build host for step 4. |
| **`ag7_wt3_hpsfirst.hps.jic`** | QSPI flash image (HPS bootloader). Program it as in [Programming the QSPI Flash](#programming-the-qspi-flash-hps-first). |

The post-process also produces `ag7_wt3_hpsfirst.hps.rbf`, which this flow
does not use.

#### Step 4. Yocto/KAS Run 2: Build the SD-Card Image

**SW build host.** Copy the core RBF into the bitstream recipe. The file name
must match exactly, because the recipe references
`file://ag7_wt3_hpsfirst.core.rbf`:

```bash
scp user@<HW_BUILD_MACHINE>:/path/to/agilex7-ed-wt3/agi027fd-si-devkit/output_files/ag7_wt3_hpsfirst.core.rbf \
    src/sw/meta-wt3-demo/recipes-bsp/fpga-bitstream/files/ag7_wt3_hpsfirst.core.rbf
```

Then build the full image, in the same build directory as run 1 (so U-Boot is
reused rather than rebuilt):

```bash
cd src/sw
KAS_MACHINE=agilex7_dk_si_agi027fa kas build kas/wt3-agilex.yml
```

A clean build takes several hours. The image is written to
`src/sw/build/tmp/deploy/images/agilex7_dk_si_agi027fa/`:

```text
wt3-demo-image-agilex7_dk_si_agi027fa.wic.gz    (symlink to the latest timestamped image)
wt3-demo-image-agilex7_dk_si_agi027fa.wic.bmap
```

#### Step 5. Write the SD Card and Program the QSPI Flash

Write the image as in [Writing the microSD Card](#writing-the-microsd-card),
and program `output_files/ag7_wt3_hpsfirst.hps.jic` as in
[Programming the QSPI Flash](#programming-the-qspi-flash-hps-first).

> **Note:** To try a new core RBF without rebuilding the image, copy it onto the card's `boot` partition as `top.core.rbf`, overwriting the existing file; U-Boot loads the fabric by that exact name. The `.jic` already in QSPI can stay, unless the rebuild changed I/O, PLL or transceiver settings.

### FPGA-first Flow

1. **SW build host.** Build the FPGA-first image. It needs no RBF, and it also
   produces the SPL:

   ```bash
   cd src/sw
   KAS_MACHINE=agilex7_dk_si_agi027fa kas build kas/wt3-agilex-fpga-first.yml
   ```

   Copy `build/tmp/deploy/images/agilex7_dk_si_agi027fa/u-boot-spl-dtb.hex` to
   the board-folder root on the HW build machine (as in HPS-first step 1), and
   write the `.wic.gz` to the SD card as in
   [Writing the microSD Card](#writing-the-microsd-card).

2. **HW build machine.** Create, compile and post-process an FPGA-first
   project. The boot mode is fixed when the project is created, so this is a
   separate build from the HPS-first one:

   ```bash
   quartus_py scripts/create_vds_systems.py --create --fpga-first
   cd scripts
   quartus_sh -t project_build.tcl -compile
   quartus_sh -t project_build.tcl -postprocess -fpga_first -hps_hex=../u-boot-spl-dtb.hex
   ```

   This produces `output_files/ag7_wt3_fpgafirst.sof`. Without full IP licences,
   Quartus writes only an OpenCore Plus evaluation image, and the post-process
   produces `output_files/ag7_wt3_fpgafirst_time_limited.sof` instead. The
   HPS-first flow needs full licences and stops with an error. Both flows write to
   `output_files/`, so build one mode at a time, or use a separate checkout for
   each. The post-process refuses to run for a different boot mode than the
   project was created with.

3. Program the SOF as in [Programming the FPGA SOF](#programming-the-fpga-sof-fpga-first).

### Build Script Options

```bash
quartus_sh -t project_build.tcl (-clean) (-create) (-generate) (-compile) (-postprocess) (-fpga_first) (-hps_hex=<path>) (-num_cpus=N)
```

Run with no flags, `project_build.tcl` prints the usage and the recommended
sequence and exits.

| Option | What it does |
|--------|--------------|
| `-clean` | Removes generated files and directories, back toward a fresh checkout. Back up any changes first. |
| `-create` | Creates the Quartus project (`ag7_wt3_top.qpf` / `.qsf`). |
| `-generate` | Builds the VDS systems (`wt3_pipeline` and its nested `hps_subsys`), generates their synthesis files, and updates `ag7_wt3_top.qsf`. |
| `-compile` | Synthesizes, fits and assembles `output_files/ag7_wt3_top.sof`. |
| `-postprocess` | Adds the HPS bootloader to the `.sof` and produces the `.rbf` files (or, with `-fpga_first`, the FPGA-first `.sof`). Requires `-hps_hex`. |
| `-fpga_first` | With `-create`, creates the project for the FPGA-first boot order (HPS-first is the default); with `-postprocess`, produces the FPGA-first `.sof`. Use it at both steps. `create_vds_systems.py --create --fpga-first` does the create step. |
| `-hps_hex=<path>` | The Yocto-built `u-boot-spl-dtb.hex`, relative to `scripts/`. |
| `-num_cpus=N` | Number of CPUs for compilation (default 2). |

### Example Design Directory Structure

```text
agi027fd-si-devkit/
├── ag7_wt3_top.qpf / .qsf    # Quartus project (created by the flow; not in git)
├── ag7_wt3_top.v             # Top-level RTL
├── hssi_param_assignment.tcl # HSSI and pin assignments, sourced from the .qsf
├── README.md                 # Board README (project details, quick start)
├── docs/                     # This user guide and its images
├── output_files/             # Build products: .sof, .rbf, .jic (not in git)
├── scripts/                  # Build scripts: project_build.tcl, create_vds_systems.py,
│   │                         #   build_qspi_boot.sh, generate_qspi_jic.sh,
│   │                         #   wt3.tcl (pre-flow script; runs hdmi.tcl)
│   └── vds/subsystems/       # VDS builders: wt3_pipeline.tcl, hps_subsys.tcl
└── src/
    ├── custom_ip/            # Custom IP (_hw.tcl)
    ├── ip/                   # Standalone .ip files outside the VDS systems
    ├── rtl/                  # RTL and memory initialisation files other than the top level
    ├── sdc/                  # Timing constraints
    ├── sw/                   # HPS software: Yocto layers, kas files, application
    └── vds/                  # VDS systems (created by the build; not in git)
```

---

## Functional Description

* [Hardware Functional Description](./hw-funct-descr.md): the Quartus project,
  the VDS systems, clocks and resets, the video pipeline, the HPS subsystem and
  memory map, and build results.
* [Software Functional Description](./sw-funct-descr.md): the Yocto Linux
  system, the application and its drivers, and network configuration.
* [Web GUI Functional Description](./ui-funct-descr.md): the GUI controls for
  each IP core.

---

## Additional Information

* [Design Security Considerations](./design-security-considerations.md)
* [Acronyms and Terminology](./glossary.md)

---

## Related Documents

* [Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit User Guide](https://docs.altera.com/r/docs/721605/current/agilextm-7-fpga-i-series-transceiver-soc-development-kit-user-guide/overview)
* [Agilex™ 7 Hard Processor System Technical Reference Manual](https://docs.altera.com/r/docs/683567/25.3.1/agilextm-7-hard-processor-system-technical-reference-manual/introduction-to-the-hard-processor-system)
* [Video and Vision Processing Suite Altera® FPGA IP User Guide](https://docs.altera.com/r/docs/683329/25.1/video-and-vision-processing-suite-ip-user-guide/about-the-video-and-vision-processing-suite)
* [Warp IP](https://www.altera.com/products/ip/po-3156/warp-fpga-ip),
  [Tone Mapping Operator IP](https://www.altera.com/products/ip/po-3151/tone-mapping-operator-fpga-ip),
  [3D LUT IP](https://www.altera.com/products/ip/po-3152/3d-lut-altera-fpga-ip)
* [Altera® FPGA Streaming Video Protocol Specification](https://docs.altera.com/r/docs/683397/current/streaming-video-protocol-specification/about-the-intel-fpga-streaming-video-protocol)
* [F-Tile HDMI IP Design Example User Guide](https://docs.altera.com/r/docs/709314/24.3/f-tile-hdmi-ip-design-example-user-guide/hdmi-intel-fpga-ip-design-example-quick-start-guide-for-agilextm-7-f-tile-devices)
* [HDMI IP User Guide](https://docs.altera.com/r/docs/683798/23.4/hdmi-ip-user-guide/hdmi-intel-fpga-ip-quick-reference)
* [HDMI PHY IP User Guide](https://docs.altera.com/r/docs/732147/22.3/hdmi-phy-fpga-ip-user-guide/hdmi-phy-intel-fpga-ip-quick-reference)
* [HPS GSRD User Guide for the Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit](https://altera-fpga.github.io/rel-25.3.1/embedded-designs/agilex-7/i-series/soc/gsrd/ug-gsrd-agx7i-soc/)

Other repositories used:

| Component | Location | Branch |
|-|-|-|
| Linux | [altera-fpga/linux-socfpga](https://github.com/altera-fpga/linux-socfpga) | socfpga-6.12.33-lts |
| Arm Trusted Firmware | [altera-fpga/arm-trusted-firmware](https://github.com/altera-fpga/arm-trusted-firmware) | socfpga_v2.13.0 |
| U-Boot | [altera-fpga/u-boot-socfpga](https://github.com/altera-fpga/u-boot-socfpga) | v2025.07 |
| Yocto Project: poky | [git.yoctoproject.org/poky](https://git.yoctoproject.org/git/poky) | scarthgap |

---

## Notices & Disclaimers

Altera<sup>&reg;</sup> Corporation technologies may require enabled hardware, software or service activation.
No product or component can be absolutely secure.
Performance varies by use, configuration and other factors.
Your costs and results may vary.
You may not use or facilitate the use of this document in connection with any infringement or other legal analysis concerning Altera or Intel products described herein. You agree to grant Altera Corporation a non-exclusive, royalty-free license to any patent claim thereafter drafted which includes subject matter disclosed herein.
No license (express or implied, by estoppel or otherwise) to any intellectual property rights is granted by this document, with the sole exception that you may publish an unmodified copy. You may create software implementations based on this document and in compliance with the foregoing that are intended to execute on the Altera or Intel product(s) referenced in this document. No rights are granted to create modifications or derivatives of this document.
The products described may contain design defects or errors known as errata which may cause the product to deviate from published specifications. Current characterized errata are available on request.
Altera disclaims all express and implied warranties, including without limitation, the implied warranties of merchantability, fitness for a particular purpose, and non-infringement, as well as any warranty arising from course of performance, course of dealing, or usage in trade.
You are responsible for safety of the overall system, including compliance with applicable safety-related requirements or standards.
<sup>&copy;</sup> Altera Corporation. Altera, the Altera logo, and other Altera marks are trademarks of Altera Corporation. Other names and brands may be claimed as the property of others.

OpenCL* and the OpenCL* logo are trademarks of Apple Inc. used by permission of the Khronos Group™.
