# 8K Warp, TMO, 3DLUT IP System Example Design - Acronyms and Terminology

| **Term**  | **Description**                                           |
| :------:  | :-------------------------------------------------------- |
| 3D LUT    | 3D Look-Up Table: the VVP IP core that maps each input colour to an output colour by interpolating between entries in a three-dimensional table |
| ASx4      | Active Serial x4: the configuration mode in which the device boots from the on-board QSPI flash, selected by S9 = ON/OFF/OFF/X (the factory default) |
| AXI       | Advanced eXtensible Interface bus protocol                |
| BPS       | Bits Per Symbol                                           |
| CDR       | Clock and Data Recovery                                   |
| CRS       | Chroma Resampler: converts between 4:4:4, 4:2:2 and 4:2:0 chroma sampling |
| CSC       | Color Space Converter: converts between YCbCr and RGB     |
| CSR       | Control/Status Registers                                  |
| DHCP      | Dynamic Host Configuration Protocol: how the board gets its IP address on the network |
| DMA       | Direct Memory Access                                      |
| DTB       | Device Tree Blob: the compiled device tree that describes the board's hardware to U-Boot and Linux |
| EDID      | Extended Display Identification Data: the block a monitor reports over HDMI that describes the formats it supports |
| EMIF      | External Memory Interface                                 |
| FMC       | FPGA Mezzanine Card                                       |
| FPGA      | Field Programmable Gate Array                             |
| FPGA-first | Boot order in which the FPGA is configured first (here, from a `.sof` over JTAG) and then releases the HPS |
| FRL       | Fixed Rate Link: the HDMI 2.1 signalling mode, up to 48 Gbit/s on 4 lanes |
| F-tile    | The Agilex™ 7 transceiver tile that carries the HDMI 2.1 links |
| GUI       | Graphical User Interface                                  |
| HAPI      | Hardware Abstraction Programming Interface: the C++ driver stack that discovers the FPGA IP through OCS and provides a driver for each IP |
| HPS       | Hard Processor System: the quad-core Arm Cortex-A53 subsystem in the Agilex™ 7 SoC FPGA |
| HPS-first | Boot order in which the HPS boots first from QSPI and U-Boot then configures the FPGA core from the microSD card |
| HSSI      | High-Speed Serial Interface                               |
| I2C       | Inter-Integrated Circuit bus                              |
| IP        | Intellectual Property (hardware)                          |
| JIC       | JTAG Indirect Configuration file: the image written to the QSPI flash over JTAG (`ag7_wt3_hpsfirst.hps.jic`). It holds the U-Boot SPL and the FPGA periphery configuration |
| JTAG      | Joint Test Action Group (industry standard for testing)   |
| KAS       | Setup tool for Yocto projects; reads YAML files (`kas/*.yml`), fetches the layers and runs bitbake |
| LAN       | Local Area Network                                        |
| LUT       | Look-Up Table                                             |
| Mixer     | The VVP IP core that blends the test pattern background, the processed video and the logo overlay |
| MSEL      | Mode Select: the configuration-mode pins, set on this kit by switch S9 |
| MSGDMA    | Modular Scatter-Gather DMA                                |
| OCS       | Offset Capability Structure: the ROM in the FPGA that lists each IP's type, version, instance, base address and size, read by HAPI at start-up |
| OOBE      | Out-Of-Box Experience (the HPS daughter card)             |
| OpenCore Plus | The Altera® evaluation feature that lets licensed IP cores run in hardware for a limited time without a full licence |
| PHY       | Physical layer                                            |
| PIO       | Parallel Input/Output                                     |
| PIP       | Pixels In Parallel                                        |
| PLL       | Phase-Locked Loop                                         |
| QSPI      | Quad Serial Peripheral Interface flash (`MT25QU02G` on this kit), which holds the HPS bootloader in the HPS-first flow |
| RBF       | Raw Binary File: an FPGA configuration bitstream. The HPS-first post-process produces the core RBF (`ag7_wt3_hpsfirst.core.rbf`, loaded by U-Boot from the microSD card) and the periphery RBF (`ag7_wt3_hpsfirst.hps.rbf`, built into the `.jic`) |
| RGB       | Red, Green and Blue                                       |
| SDC       | Synopsys Design Constraints                               |
| SOF       | SRAM Object File: the FPGA bitstream produced by the Quartus® compile (`ag7_wt3_fpgafirst.sof` for the FPGA-first flow) |
| SPL       | Secondary Program Loader: the U-Boot first-stage bootloader (`u-boot-spl-dtb.hex`) |
| TMDS      | Transition-Minimized Differential Signalling: the HDMI signalling mode used before FRL |
| TMO       | Tone Mapping Operator: the VVP IP core that adjusts brightness and contrast region by region (tile based) to bring out image detail |
| `top.core.rbf` | The name of the core RBF on the microSD card's boot partition. U-Boot loads the FPGA core by this exact name |
| TPG       | Test Pattern Generator                                    |
| UART      | Universal Asynchronous Receiver-Transmitter: the HPS serial console |
| UIO       | Userspace I/O (Linux)                                     |
| VDS       | Visual Design Studio: the Quartus® tool that builds the systems of IP cores (replacing Platform Designer) |
| VVP       | Video and Vision Processing                               |
| Warp      | The VVP IP core that applies an arbitrary geometric transform to the video, from simple rotations to lens or projector correction |
| WIC       | The partitioned disk image that Yocto builds for the microSD card (supplied compressed as `.wic.gz`): a FAT boot partition and the Linux root file system |
| WSL       | Windows Subsystem for Linux                               |
| YCbCr     | Colour encoding with one luma (Y) and two chroma (Cb, Cr) components |
| Yocto     | The Yocto Project: the build system that produces the board's Linux image |

[Return to the Main User Guide](./doc-wt3.md#additional-information)
