# 8K Warp, TMO, 3DLUT IP System (WT3) Example Design

# WT3 Example Design SD card build (Yocto Linux)
This folder contains all necessary files to build a bootable SD card image containing complete Linux system to run the 8K Warp, TMO, 3DLUT IP System Example Design on supported Agilex™ 7 SoC FPGA devkits.<br>
The build uses [Yocto project](https://www.yoctoproject.org/) along with [KAS](https://github.com/siemens/kas). This folder provides all necessary Yocto layers and KAS input files required to build the image.

The SD-card build and the FPGA build depend on each other: the FPGA
post-process needs the U-Boot SPL from this build, and the HPS-first image
needs the FPGA core RBF from the FPGA build. See the
[user guide](../../docs/doc-wt3.md#build-and-program-flow) for the full
sequence; this page covers the Yocto side.

## System requirements

The build process requires a Linux host (native, or Ubuntu under WSL2) with at least **70 GB** of free disk storage and about **32 GB** of RAM.

To use Yocto on a Ubuntu linux host please use the command below to install required packages
```
sudo apt install build-essential chrpath cpio debianutils diffstat file gawk gcc git iputils-ping libacl1 liblz4-tool locales python3 python3-git python3-jinja2 python3-pexpect python3-pip python3-subunit socat texinfo unzip wget xz-utils zstd
```

Generate the `en_US.UTF-8` locale (bitbake refuses to run without it):
```
sudo locale-gen en_US.UTF-8
```

To install KAS please run
```
sudo apt install -y python3 python3-pip
sudo pip3 install kas
```

For detailed information on system requirements and dependencies please refer to:

[Yocto system requirements](https://docs.yoctoproject.org/ref-manual/system-requirements.html)

[KAS dependencies and installation](https://kas.readthedocs.io/en/1.0/userguide.html#dependencies-installation)

> **WSL tips:** Build in the Linux home folder (`~`), not under `/mnt/c`. Corporate
> VPNs can block WSL internet access — disconnect the VPN for the build. Windows
> can reach WSL files at `\\wsl.localhost\Ubuntu\home\<user>\...`.

## Folder Contents
- `kas`
  
  Input files for KAS tool. Required to set up and configure Yocto project
  
- `meta-altera-fpga`
  
  Yocto layer adding support for Altera® FPGAs to the system build
  
- `meta-altera-fpga-ocs`

  Yocto layer providing communication between the WT3 software application and the Programmable Logic.

- `meta-altera-fpga-msgdma`

  Yocto layer adding software support for Altera® MSGDMA IP core used to transfer Warp data from HPS to FPGA
  
- `meta-wt3-demo`

  Yocto layer containing the software application as well as all other system configuration and runtime settings required to build and run the design.

## Supported Designs
 - `wt3-agilex-fpga-first`
 
   builds an SD card image for the FPGA configuration first mode. Use this for OpenCore Plus IP evaluation licensed build
   
 - `wt3-agilex`
 
   builds an SD card image for the HPS boot first mode. Use this for fully licensed build, or prebuilt RBF and JIC binaries

## Supported Machines

 - `agilex7_dk_si_agi027fa`

> **FD development kit:** The only I-Series machine name in the Yocto layers is
> `agilex7_dk_si_agi027fa`. It is used on the **DK-SI-AGI027FD** board for this
> release. The board's Linux hostname will still start with `agilex7dksiagi027fa-`.

## Supported Image Types

 - `mmc` (SD Card)

## Building the HPS bootloader only (HPS-first, run 1)

The FPGA post-process needs the U-Boot SPL (`u-boot-spl-dtb.hex`) from this
build, and the full HPS-first image needs the FPGA core RBF. Break the loop by
building the bootloader first:

```bash
KAS_MACHINE=agilex7_dk_si_agi027fa kas build kas/wt3-agilex.yml --target virtual/bootloader
```

This is quick and does not need the core RBF. The SPL is written to
`build/tmp/deploy/images/agilex7_dk_si_agi027fa/u-boot-spl-dtb.hex`; copy it to
the root of the board folder on the FPGA build machine. It is a symlink to the
versioned file, so use `scp` or `cp -L` (Windows Explorer can't copy it over
`\\wsl.localhost`).

The repo ships no prebuilt SPL. Always use the SPL from the same Yocto build
that produces the SD-card image: the SPL in QSPI hands off to the U-Boot on the
card, and a mismatched pair can stall at boot.

## Building SD Card Image
 > **Make sure you have installed the [required dependencies](meta-altera-fpga/README.md#dependencies) before proceeding.**

```bash
KAS_MACHINE=${MACHINE} kas build kas/${DESIGN}.yml
```
For example:

```bash
# HPS-first (full licence): run 2, after the core RBF is in place (see below)
KAS_MACHINE=agilex7_dk_si_agi027fa kas build kas/wt3-agilex.yml

# FPGA-first (OpenCore Plus): one run; also produces the SPL for the FPGA-first SOF
KAS_MACHINE=agilex7_dk_si_agi027fa kas build kas/wt3-agilex-fpga-first.yml
```

See above for a list of supported `MACHINE` and `DESIGN` identifiers.

Run the HPS-first image build in the same build directory as the bootloader-only
build, so U-Boot is reused from the sstate cache rather than rebuilt.

Once the build has finished successfully you will have a `.wic.gz` image
(`wt3-demo-image-agilex7_dk_si_agi027fa.wic.gz`) available in
`build/tmp/deploy/images/${MACHINE}` which can be [flashed to an SD card](meta-altera-fpga/docs/flash_sd_card.md).

The first full image build takes several hours.

## HPS-first: FPGA core bitstream

For the HPS-first image, the recipe `meta-wt3-demo/recipes-bsp/fpga-bitstream`
expects a file named exactly **`ag7_wt3_hpsfirst.core.rbf`** in:

```text
meta-wt3-demo/recipes-bsp/fpga-bitstream/files/ag7_wt3_hpsfirst.core.rbf
```

Use the core RBF produced by `scripts/build_qspi_boot.sh` from the SPL of the
bootloader-only build above. Yocto installs it on the SD card boot (FAT)
partition as **`top.core.rbf`**. Alternatively, replace `top.core.rbf` on an
already-written card directly.

Re-flash the QSPI `.jic` when the U-Boot SPL changes, or when an FPGA rebuild
changes I/O, PLL or transceiver settings (the `.jic` also holds the FPGA's
periphery configuration). When in doubt, re-flash.

## SD Card Contents

Generated SD card will contain two partitions:

- `boot` - FAT32 partition containing u-boot, Linux kernel and the device tree, the FPGA configuration file: `top.core.rbf` (for HPS boot first design variant)
- `root` - Linux EXT4 partition containing Linux root filesystem, which includes the software application
