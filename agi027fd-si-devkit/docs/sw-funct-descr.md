# 8K Warp, TMO, 3DLUT IP System Example Design - Software Functional Description

## Overview

The primary software components are summarized in the following diagram and
described below:

<p align="center">
  <img src="./images/SW/WT3_SW_Top_level.png" alt="top-swm." width="60%">
  <br><em>Software Top Block Diagram</em>
</p>

Summary:

* A Software application running on an embedded Linux system.
* The application provides Web based UI to control the video pipeline and
individual IP cores.
* User accesses Web UI from a remote PC or tablet over the network with a Web
browser e.g. Chrome.
* Linux system includes necessary drivers allowing the software application to
access and control FPGA using register read/write interface.

## Yocto-based Embedded Linux configured using KAS

For the 8K Warp, TMO, 3DLUT IP System Example Design, Altera® provides the files to build a custom embedded
Linux system to run the WT3 demo application. A Yocto-based embedded Linux system is configured
and built using [KAS] (setup tool for Yocto projects, see [KAS]) and is composed of the following
meta-layers:

* **[meta-altera-fpga]** - Altera® FPGA Layer
* **[meta-altera-fpga-ocs]** - Altera® FPGA OCS (Offset Capability Structure) Layer
* **[meta-altera-fpga-msgdma]** - Altera® MSGDMA Software Support Layer
* **[meta-wt3-demo]** - WT3 Demo Layer

> **Note:** The KAS files and Yocto layers are in [`src/sw/`](../src/sw/README.md).

### Necessary elements in the meta-layers to bind Software and Hardware

This section details the various elements included in the meta-layers that
facilitate running the WT3 Demo application. These elements assist in "binding"
the FPGA Soft IP with the Linux software running on the HPS. The following
sections explain these elements to clarify the interaction between the HPS
software stack and the FPGA soft IP. This interaction serves as an example 
of how to interface any soft IP in the FPGA fabric with higher-level software.

#### Device Tree

The main device tree file for Linux kernel boot up stage is called `socfpga_agilex_socdk.dts`
Custom .dtsi (device tree fragment) files included into to the main device tree during 
compilation. The resuling DTB (device tree blob) file is produced during kernel compilation 
and added to the microSD card image during the Yocto build. The relevant Yocto recipe file is
called `device-tree.bb`. Custom device tree fragments required for this example design 
are appended using `device-tree.bbappend` directive. Look for these files in the different
meta-layers provided.

#### FPGA Bitstream

When building Example desing in HPS boots first mode the FPGA is initialized after the HPS
has booted up. To facilitate this FPGA bitstream support is enabled by adding the following 
directive to the Yocto project configuration:

```
SOCFPGA_FEATURES:append = " bitstream"
```

When enabled this feature will update the u-boot bootloader script to try and load the 
FPGA bitstream from the microSD card and initilize FPGA before loading the Linux.

The FPGA configuration bitstream in RBF format is generated after the FPGA project has been
compiled by the Quartus®.
The file should be added to the WT3 Demo Layer before the build under the following directory:
```
meta-wt3-demo/recipes-bsp/fpga-bitstream/files/
```
When configured and built correctly you should see a similar output in the serial console at startup:

``` #5
Found U-Boot script /boot.scr.uimg
1671 bytes read in 3 ms (543.9 KiB/s)
## Executing script at 05ff0000
crc32+ 14614528 bytes read in 715 ms (19.5 MiB/s)
..............FPGA reconfiguration OK!
47030784 bytes read in 2277 ms (19.7 MiB/s)
32080 bytes read in 5 ms (6.1 MiB/s)
Failed to enable the HPS bridges, check bridges availability. Status 4.
## Flattened Device Tree blob at 06000000
   Booting using the fdt blob at 0x6000000
Working FDT set to 6000000
   Loading Device Tree to 000000007eade000, end 000000007eae8d4f ... OK
Working FDT set to 7eade000

Starting kernel ...
```
**FPGA configuration during HPS booting process**

Look for the print **"..... FPGA reconfiguration OK "** during the device booting
process, as shown in the previous figure to ensure the FPGA bitstream (`top.core.rbf`)
has been properly loaded.

## Using a Static IP Address

Linux on the microSD card obtains an IP address automatically via DHCP if the
Ethernet network has a DHCP server. Alternatively, you may configure the
network with a static IP address by editing the following file via the terminal
interface:

```
/etc/systemd/network/11-eth.network
```

Find the following lines in the file:
```
[Network]
DHCP=yes
```

Replace the lines with the following content:
```
[Network]
DHCP=no
Gateway=192.168.1.1
Address=192.168.1.123/24
```

Use the gateway and the static IP address as appropriate for your network. Save
the file and reboot the board.

[Return to the Main User Guide](./doc-wt3.md#functional-description)

[meta-altera-fpga]: https://github.com/altera-fpga/agilex7-ed-wt3/tree/rel-26.3.1/agi027fd-si-devkit/src/sw/meta-altera-fpga
[meta-altera-fpga-ocs]: https://github.com/altera-fpga/agilex7-ed-wt3/tree/rel-26.3.1/agi027fd-si-devkit/src/sw/meta-altera-fpga-ocs
[meta-altera-fpga-msgdma]: https://github.com/altera-fpga/agilex7-ed-wt3/tree/rel-26.3.1/agi027fd-si-devkit/src/sw/meta-altera-fpga-msgdma
[meta-wt3-demo]: https://github.com/altera-fpga/agilex7-ed-wt3/tree/rel-26.3.1/agi027fd-si-devkit/src/sw/meta-wt3-demo
[KAS]: https://kas.readthedocs.io/en/latest/
