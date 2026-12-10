# 8K Warp, TMO, 3DLUT IP System Example Design - Hardware Functional Description

The hardware design for the 8K Warp, TMO, 3DLUT IP System Example Design is a **Visual Design Studio
(VDS)** based Quartus® project with a top-level Verilog file. The project can be
created and built using the included TCL / Python scripts under `scripts/`.

The video pipeline is implemented by the IP cores in the primary VDS system
`wt3_pipeline` (built by `scripts/vds/subsystems/wt3_pipeline.tcl`). That system
contains a nested subsystem `hps_subsys` (built by
`scripts/vds/subsystems/hps_subsys.tcl`) with the Hard Processor System (HPS)
used to run the Linux software for the 8K Warp, TMO, 3DLUT IP System Example Design.

Generated VDS products land under `src/vds/` and `gen/vds/` (not checked in).

## Build script overview

The VDS systems and the Quartus project are created and built using the scripts
in the `scripts/` folder. Steps (create, generate, compile, post-process) are
orchestrated from `project_build.tcl`. Since Quartus 26.3, create and generate must
run as separate `quartus_sh` processes; `scripts/create_vds_systems.py` does this
and starts `Xvfb` when `DISPLAY` is unset. Run it with `quartus_py`, the Python 3
interpreter that ships with Quartus Prime (in `quartus/bin`), so no separate
Python installation is needed.

The project's pre-flow script, `scripts/wt3.tcl`, runs at the start of every
compile, including compiles started from the Quartus GUI. It runs
`scripts/hdmi.tcl`, which empties the constraint files of unused HDMI PHY
instances, then applies fixes to generated IP files. Currently that is one fix:
it limits the 3D LUT IP's `set_max_skew` targets to the first synchroniser stage.

```
quartus_sh -t project_build.tcl (-clean) (-create) (-generate) (-compile) (-postprocess) (-fpga_first) (-hps_hex=<path>) (-num_cpus=N)
```

Parentheses () indicate optional flags. Because create and generate must run
in separate processes since Quartus 26.3, run them with
`quartus_py scripts/create_vds_systems.py --create`, then use `project_build.tcl`
for `-compile` and `-postprocess`. Run with no flags, `project_build.tcl` prints
the usage and the recommended sequence and exits without building.

* clean: clear generated files/directories toward a fresh checkout
* create: creates the Quartus project (`ag7_wt3_top.qpf` / `.qsf`)
* generate: builds the VDS systems (`wt3_pipeline` and nested `hps_subsys`),
  generates synthesis files, and updates `ag7_wt3_top.qsf`
* compile: synthesizes the design and generates the `.sof`
* postprocess: processes the `.sof` to add the HPS bootloader and produce `.rbf`
  or FPGA-first `.sof` files. Requires `-hps_hex`.
* fpga_first: with `-create`, creates the project to boot the FPGA fabric before
  the HPS (HPS-first is the default); with `-postprocess`, produces the
  FPGA-first `.sof`. The boot mode is fixed at project creation, so FPGA-first is
  a separate build (`create_vds_systems.py --create --fpga-first`)
* hps_hex: the Yocto-built U-Boot SPL (`u-boot-spl-dtb.hex`) to bake in. It
  must come from the same Yocto build as the SD-card image
* num_cpus: number of CPUs for compilation (default 2)

For the HPS-first flow, `scripts/build_qspi_boot.sh <hex>` runs the post-process
and also generates the QSPI `.jic` with the same SPL.

The following top level block diagram shows the main components and subsystems
for the 8K Warp, TMO, 3DLUT IP System Example Design hardware.

<p align="center">
  <img src="./images/HW/agx_wt3_demo_block_diagram.png" alt="top_block_diagram." width="100%">
  <br><em>Top Level Hardware Block Diagram</em>
</p>

* The blue area represents the main VDS system (`wt3_pipeline`) and the IPs in the
  video pipeline. Data flows left-to-right from HDMI 2.1 RX PHY to HDMI 2.1 TX PHY.
* The orange area is the nested HPS subsystem (`hps_subsys`): the Agilex™ 7 HPS
  plus auxiliary IP required by the HPS.
* The grey top level is Verilog (`ag7_wt3_top.v`) that instantiates the VDS system
  with small auxiliary IP and FPGA pin connections.

## Quartus® Project

The Quartus® project and its VDS systems are described in greater detail below.

8K Warp, TMO, 3DLUT IP System Example Design:

* [Clocks and resets](#clocks-and-resets)
* [WT3 Pipeline](#wt3-pipeline)
* [HPS Subsystem](#hps-subsystem)
* [Top level](#top-level)

## Clocks and resets
The design uses a number of main clocks and resets detailed below:

**Clocks**

| Clock | Frequency | Description |
| ---- | ---- | ---- |
| core_refclk_100 | 100MHz | Board input reference clock (Si5332 OUT6) and agent interface clock |
| fgt_refclk_frl | 100MHz | Reference clock for the F-tile System PLL (Si5391-B OUT9). Its power-on default is 156.25MHz; the HPS software programs it to 100MHz at start-up, then enables the System PLL reference (see hps_ftile_pio) |
| fgt_refclk_tmds_rx | Variable | Reference clock for HDMI Rx TMDS. Sourced from HDMI Rx connector in TMDS mode |
| fgt_refclk_tmds_tx | Variable | Reference clock for HDMI Tx TMDS (Si5391-B OUT5). Set by the HPS software for each output mode; corresponds to the TMDS clock in TMDS mode |
| core_vidclk_tx | Variable | HDMI Tx video clock (Si5391-B OUT6), passed through the HDMI Tx Phy to the HDMI Tx core. Set by the HPS software to the pixel clock divided by the pixels in parallel (8) |
| HDMI AXIS clk | 200MHz | AXI4-Stream clock for the HDMI Rx and Tx cores' video interfaces and the adapters next to them. Generated from PLL in wt3_pipeline |
| AXIS Vid Clk | 600MHz | Video Clock for main video pipeline. Generated from PLL in wt3_pipeline |

**Resets**

| Reset | Domain | Description |
| ---- | ---- | ---- |
| device_not_ready | Async | Active high, indicates device has finished initialisation. Sourced from reset release IP which produces ninit_done signal|
| fgt_enable | core_refclk_100 | Used to hold F-tile systempll in reset until HPS has programmed Si5391 clock controller. Sourced from PIO driven by HPS after clock programming |
| phy_reset_sync | core_refclk_100 | Reset bridge for the VDS system. Holds HDMI Rx and Tx Phy in reset until clocks programmed |
| sys_rst | core_refclk_100 | Reset bridge for the VDS system. Main system reset, releasing all video IP cores once device is ready and PLL locked |

## WT3 Pipeline
The WT3 Pipeline contains IP related to the video data pipeline and can
be considered as having five functional groups: ingress, pre-processing,
processing, post-process, egress.

The IPs are arranged in the VDS system roughly according to data-flow order,
beginning with the HDMI Rx Phy core and ending with the HDMI Tx Phy core.
The video processing cores pass video data using either the VVP AXI4-S Full
or VVP AXI4-S Lite streaming interface. 

Ancillary cores, such as clock/reset bridges, I2C connectivity or external
memory interface are included above or below the primary video data path.

**WT3 Pipeline VDS System (`wt3_pipeline`)**

| Instance | IP | Version | Function |
| ---- | ---- | ---- | ---- |
| sys_clk | altera_clock_bridge | 19.2.0 | Clock bridge |
| sys_rst | intel_vvp_reset_control | 24.3.0 | VVP reset controller |
| pll_rst | altera_reset_controller | 19.2.5 | Reset controller |
| phy_rst_sync | altera_reset_controller | 19.2.5 | Reset controller |
| axis_clock_pll | altera_iopll | 21.1.0 | IOPLL for the video clocks |
| txclk_i2c_master | altera_avalon_i2c | 19.2.6 | I2C host for the HDMI Tx clock |
| redriver_i2c_master | altera_avalon_i2c | 19.2.6 | I2C host for the FMC redriver |
| tx_5v_pio_out | altera_avalon_pio | 19.2.4 | PIO for the HDMI Tx 5V signal |
| hdmi_rx_phy | intel_hdmi_rx_phy | 1.0.5 | HDMI Rx PHY |
| hdmi_rx | altera_hdmi | 19.7.9 | HDMI receiver |
| hdmi_rx_bps_adapter | intel_vvp_pixel_adapter | 24.10.0 | Bits-per-colour-sample adapter |
| vvp_pip_8_to_4 | intel_vvp_pip_conv | 24.9.0 | Pixels-in-parallel converter |
| vvp_crs_in | intel_vvp_crs | 24.9.0 | Chroma resampler (input) |
| vvp_csc_in | intel_vvp_csc | 24.9.0 | Color space converter (input) |
| vvp_full_to_lite | intel_vvp_protocol_conv | 24.10.0 | Protocol converter, VVP Full to Lite |
| vvp_tmo | intel_vvp_tmo | 26.4.0 | Tone Mapping Operator |
| vvp_3d_lut | intel_vvp_3d_lut | 24.8.0 | 3D LUT |
| vvp_warp | intel_vvp_warp | 24.10.0 | Warp |
| vvp_lite_to_full | intel_vvp_protocol_conv | 24.10.0 | Protocol converter, VVP Lite to Full |
| vvp_tpg_base | intel_vvp_tpg | 24.9.0 | Test pattern generator (mixer background) |
| vvp_icon | intel_vvp_icon | 99.0 | Icon generator (logo), custom IP in `src/custom_ip` |
| vvp_mixer | intel_vvp_mixer | 24.9.0 | Mixer |
| vvp_csc_out | intel_vvp_csc | 24.9.0 | Color space converter (output) |
| vvp_crs_out | intel_vvp_crs | 24.9.0 | Chroma resampler (output) |
| vvp_pip_2_to_8 | intel_vvp_pip_conv | 24.9.0 | Pixels-in-parallel converter |
| hdmi_tx_bps_adapter | intel_vvp_pixel_adapter | 24.10.0 | Bits-per-colour-sample adapter |
| hdmi_tx | altera_hdmi | 19.7.9 | HDMI transmitter |
| hdmi_tx_phy | intel_hdmi_tx_phy | 1.0.5 | HDMI Tx PHY |
| systemclk_f | systemclk_f | 4.0.6 | F-tile reference and system PLL clocks |
| dr_f | dr_f | 12.0.1 | F-tile dynamic reconfiguration suite |
| hdmi_phy_arbiter | intel_phy_arbiter | 1.0.2 | Arbitrates Rx/Tx PHY access to dynamic reconfiguration |
| hps_subsys | (VDS subsystem) | | HPS subsystem, see [HPS Subsystem](#hps-subsystem) |
| mm_pipeline_bridge | altera_avalon_mm_bridge | 20.1.0 | Memory-mapped pipeline bridge to the Warp DDR4 |
| address_span_extender_warp_dimm | altera_address_span_extender | 19.2.1 | Address span extender for the Warp DDR4 |
| ddr4_dimm_emif | altera_emif_fm | 2.8.0 | External memory interface, DDR4 DIMM |
| ddr4_emif_cal | altera_emif_cal | 2.8.0 | EMIF calibration |
| hps_ftile_pio | altera_avalon_pio | 19.2.4 | PIO driven by the HPS (F-tile enable) |

IP names and versions are taken from `scripts/vds/subsystems/wt3_pipeline.tcl`.
Register base addresses are listed in the
[HPS Subsystem to FPGA Memory Map](#hps-subsystem).

### Ingress
Video data enters the pipeline through the HDMI Rx Phy IP, which receives data
from the 4 differential pairs of the Rx HDMI connector on the FMC daughtercard. 
The HDMI Rx Phy IP contains the simplex transceiver instantiation and passes 
the parallel data to the HDMI IP core configured as a receiver, which implements
higher levels of the HDMI protocol. Together the HDMI Rx Phy and core IPs are 
configured to support HDMI 2.0 TMDS rates and HDMI 2.1 rates up to FRL 6 (48 Gbps).

This allows the system to receive video data at resolutions up to 7680 x 4320 at
30Hz with 10 bits per symbol. When configured to support FRL mode with HDMI 2.1 
the HDMI core operates at 8 pixels in parallel and, for this design, it's also
configured with the VVP-AXIS output interface. This interface runs off the 200Mhz
clock from the axis_clk IOPLL.

The HDMI Rx IP output allows for up to 16 bits per symbol pixels, however the WT3 
pipeline is designed to support 8 or 10 bits per symbol pixels, so a BPS adapter 
follows the HDMI Rx IP core to step the video pixel data down from 16 to 10 bits 
per symbol. Similarly, the main video processing pipeline operates on the 600MHz 
clock from the IOPLL, so the Pixels in Parallel (PIP) Converter is used to step the 
AXI4-S interface down to 4 PIP to reduce logic area.

### Pre-processing
The Chroma Resampler (CRS) and Color Space Converter (CSC) are used for pre-processing 
the data. The main video pipeline is configured to process data in RGB format. Therefore, 
if the data received is in YCbCr format, it can be resampled, if necessary, by the
Chroma Resampler before being converted from YCbCr to RGB by the Color Space Converter.

The control software running on the HPS will monitor the incoming data format and 
configure the CRS and CSC accordingly.

### Processing
A VVP protocol converter is used to convert the video data from AXI4-S Full to AXI4-S 
Lite, as the Tone Mapping Operator (TMO), the 3D LUT and Warp IP cores expect data in this 
format.

The TMO Intel FPGA IP dynamically adapts the processing of an image based on a regional 
(tile-based) approach. It improves the visibility of latent image detail and enhances 
the overall viewing experience.

The 3D LUT IP maps a video stream’s color space to another using interpolated values from 
a lookup table. This can be used for Color space conversion, Chroma keying Dynamic range 
conversion and Artistic effects (e.g. sepia, hue rotation, color volume adjustment).

The Warp IP is able to apply an arbitrary warp (image transform) to the video stream
which can be used for simple rotations or more complex geometric distortions for
camera lens or projector system corrections.

Following the TMO, 3D LUT and Warp IP cores, the remaining IP cores of the pipeline are 
configured with the AXI4-S Full interface, so another protocol converter is added to 
convert the video back into AXI4-S Full.

A mixer IP core is included as the last part of the processing section. It allows you 
to overlay video fields from multiple inputs on each other, either with or without alpha 
blending (transparency). In this design, it is configured to have three input layers. 
Layer 0 is the base layer onto which, all other layers are overlayed. 

Layer 0 is supplied by a Test Pattern Generator (TPG) IP core which is configured to 
generate a constant color image, set to blue during initial configuration. Layer 1 is
the output from Warp IP core and layer 2 is a small logo, typically overlayed in the top
right corner of the output frames.

By having a TPG act as the base layer, the design is able to maintain output video 
continuity in the event that input video is either not present or disconnected.

All of the IPs in the processing section are controlled by the Linux based application 
software running on the HPS and additioanlly can be controlled by a user through the 
respective control elements on the [web based GUI](./ui-funct-descr.md).

### Post-processing
The post-processing stage prepares video data for outputin a way which mirrors the
pre-processing stage. The video data from the main pipeline will be in RGB so having
another CSC and CRS IP core before the output allows the video data to be converted to 
YCbCr and possibly subsampled if desired, or required by the video sink device.

Both of these IP cores are controlled by the application software running on the HPS.

### Egress
The egress portion of the pipeline again looks like a mirrored version of the ingress
section. Video data is transmitted through the 4 differential pairs of the HDMI 
Tx connector on the FMC daughter card. This functionality is implemented by an HDMI IP 
core configured as a transmitter in conjunction with a HDMI Tx Phy IP. 

Similar to the HDMI Rx core and Rx Phy, the HDMI Tx core and Phy are configured to support 
HDMI 2.0 TMDS rates and HDMI 2.1 rates up to FRL 6 (48 Gbps) which allows transmission of 
video resolutions up to 7680 x 4320 at 30Hz with 10 bits per symbol. As before, the HDMI core
operates at 8 Pixels in parallel at these rates and can suport up to 16 bits per symbol, so
antoher PIP converter and BPS adapter are used to bridge the video pipeline with the HDMI
core. 

The HDMI Tx core and Phy IPs are controlled by the application software running on the HPS
and the output video format of the design can be controlled by a user through the relevant 
control elements of the web GUI.

### EMIF
External DDR memory is used by the Warp IP for both input and output frame buffers, as well
as for reading the warp coefficients which define the current transform. The coefficients 
are calculated by the HPS, according to the requested transform depicted by the mesh control
element of the Web based GUI, then written to the relevant location in the DDR memory address
space.

Both the HPS and the Warp IP core access the DDR memory through the EMIF. To improve system 
performance, both these interfaces are connected to the EMIF through an Avalon Memory-mapped
pipeline bridge. There is also an address span extender in the path before the EMIF, as the 
Warp IPs memory interface has a 32bit address field, allowing for a 4GB address span. The 
address span extender IP maps this 4GB space into the 16GB space provided by the EMIF which 
is configured to use the 16GB DDR4 DIMM module included with the 
[Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit]. 

Again for system performance purposes, the maximum pending read transactions parameter in 
the pipelined transfers section of the Avalon memory-mapped port is set at 64 for all 
connections between the Warp and the EMIF IP. This will ensure the Warp IP can maximise 
DDR bandwidth efficiency. The EMIF interface is 512-bit wide running at a clock frequency 
of 333.33MHz. This provides enough bandwidth to perform Warps at up to 7680 x 4320 at 30Hz

The FPGA DDR4 SDRAM memory map is detailed in the following table:

**FPGA DDR4 SDRAM Memory Map**

| Address Start | Address End | Module | Description |
| ---- | ---- | ---- | ---- |
| 0x0_0000_0000 | 0x0_5FFF_FFFF | VVP Warp IP | Warp Input Buffers |
| 0x0_6000_0000 | 0x0_7FFF_FFFF | VVP Warp IP | Warp Output Buffers |
| 0x0_8000_0000 | 0x0_82FF_FFFF | VVP Warp IP | Warp Coefficients |
| 0x0_8300_0000 | 0x3_FFFF_FFFF | - | Unused |

### Ancillary cores
In addition to all the cores detailed so far, which implement the main video pipeline, there
are several other cores prividing ancillary functions. These are:

**systemclk_f**: An instance of the F-tile Reference and System PLL Clocks IP which generates 
the reference clock to the transceiver Tx PLL and transceiver Rx CDR. This block also 
generates system clock to clock the data between transceiver and core fabrics. The input
clocks are the FGT refclks for System PLL in FRL mode (refclk 0 100MHz), and the Rx and Tx TMDS
clocks (refclk 1 and 2 respectively, variable). 

**hps_ftile_pio**: It's important that the refclk to the F-tile System PLL is stable when it 
comes out of reset. As the default rate of the external clock source (Si5391) is incorrect, it's 
necessary to gate the System PLL reflck until the external clock source has been reconfigured by
the software on the HPS. The hps_ftile_pio is a single bit register that the HPS software writes
to, indicating the external clock source has been reconfigured and System PLL refclk can be enabled
and both HDMI Rx and Tx Phy cores can be released from reset.

**dr_f**: Dynamic reconfiguration IP is used to change TX and RX transceiver configurations to 
run at different FRL rate.

**hdmi_phy_arbiter**: Video Phy Arbiter IP is generic functional block which prevents transceivers 
from simultaneous reconfiguration when either RX or TX transceivers within the same physical 
channel require reconfiguration. The simultaneous reconfiguration impacts applications where RX 
and TX transceivers within the same channel are assigned to independent IP implementations.

**txclk_i2c_master**: An Avalon I2C IP core used to communicate with the onboard Si5391 programmable 
oscillator to set the F-tile System PLL refclk and the desired HDMI TMDS clock. Controlled by the
software running on the HPS.

**redriver_i2c_master**: An Avalon I2C IP core used to communicate with the redriver on the FMC daughter 
card. Controlled by the software running on the HPS.

**tx_5v_pio_out**: A Parallel I/O IP (PIO) used to toggle the HDMI Tx 5V signal. Controlled by the
software running on the HPS.

## HPS Subsystem
The HPS Subsystem (Hard Processor System) is mainly an instance of the “Agilex™ 7 Hard
Processor System Compopnent IP” and is configured similarly to the GSRD: 
[HPS GSRD User Guide for the Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit (4x F-Tile)]. 
The HPS boots a custom version of Linux based on Yocto to drive the 8K Warp, TMO, 3DLUT IP System Example Design.

**HPS Subsystem VDS System (`hps_subsys`)**

| Instance | IP | Version | Function | h2f_lw offset |
| ---- | ---- | ---- | ---- | ---- |
| fpga_axi_clk_bridge | altera_clock_bridge | 19.2.0 | Clock bridge (FPGA AXI) | |
| fpga_axi_rst_bridge | altera_reset_bridge | 19.2.0 | Reset bridge (FPGA AXI) | |
| hps_axi_clk_bridge | altera_clock_bridge | 19.2.0 | Clock bridge (HPS AXI) | |
| hps_axi_rst_bridge | altera_reset_bridge | 19.2.0 | Reset bridge (HPS AXI) | |
| mm_bridge | altera_avalon_mm_bridge | 20.1.0 | Bridge to the WT3 pipeline registers | 0x0010_0000 |
| hps | intel_agilex_hps | 25.0.0 | Agilex™ 7 Hard Processor System | |
| intel_offset_capability | intel_offset_capability | 1.1 | Offset Capability Structure (OCS), custom IP in `src/custom_ip` | 0x0000_0000 |
| emif_fm_hps | altera_emif_fm_hps | 2.8.0 | External memory interface, HPS DDR4 | |
| emif_cal | altera_emif_cal | 2.8.0 | EMIF calibration | |
| hps_subsys_msgdma | altera_msgdma | 19.3.3 | Modular scatter-gather DMA (CSR and descriptor agent) | 0x0002_0000, 0x0003_0000 |

IP names, versions and offsets are taken from `scripts/vds/subsystems/hps_subsys.tcl`.
The h2f_lw bridge starts at 0xF900_0000 on the HPS.

Internally the HPS Subsystem is composed of the HPS, EMIF for external 8GB
HPS DDR4 component SDRAM (available on the development board), a Modular 
Scater-Gather DMA (MSGDMA) IP core, an Offset Capability Structure IP and 
several clock/reset/AvMM bridges for interfacing with the parent VDS system. 

The HPS is configured with the full FPGA to HPS (f2h) interface bridge and 
the lightwidght HPS to FPGA interface bridge (h2f_lw) bridges enabled. 

The full FPGA to HPS interface bridge is used to update the Warp IP coefficient
tables in the external DDR memory, detailed above as part of the main WT3 
pipeline. When a new Warp is requested, the HPS calculates the updated 
coefficient values, then instructs the MSGDMA to transfer these new values, 
reading from the HPS DDR memory through the F2H interface brideg and writing
to the FPGA DDR. Using the MSGDMA improves memory transfer performance and 
reduces computational load on the HPS.

The lightweight HPS to FPGA bridge allows the HPS software to read and write 
IP registers to configure the WT3 Pipeline and control the 8K Warp, TMO, 3DLUT IP System Example Design
The HPS Subsystem to FPGA memory map is detailed in the following table (h2f_lw):

**HPS Subsystem to FPGA Memory Map**

| Address Start | Address End | VDS System | Description |
| ---- | ---- | ---- | ---- |
| 0xF900_0000 | 0xF900_1FFF | HPS | Offset Capability Structure subsystem IP |
| 0xF902_0000 | 0xF902_001F | HPS | MSGDMA CSR |
| 0xF903_0000 | 0xF903_001F | HPS | MSGDMA Descriptor agent |
| 0xF910_0000 | 0xF910_7FFF | WT3 | Warp |
| 0xF910_8000 | 0xF910_83FF | WT3 | Mixer |
| 0xF910_8400 | 0xF910_85FF | WT3 | TMO |
| 0xF910_8800 | 0xF910_89FF | WT3 | TPG |
| 0xF910_8A00 | 0xF910_8BFF | WT3 | Lite to Full Converter |
| 0xF910_8C00 | 0xF910_8DFF | WT3 | CSC In |
| 0xF910_8E00 | 0xF910_8FFF | WT3 | CSC Out |
| 0xF910_9000 | 0xF910_91FF | WT3 | CRS Out |
| 0xF910_9240 | 0xF910_924F | WT3 | hps Ftile PIO |
| 0xF910_9600 | 0xF910_963F | WT3 | Tx Clk I2C |
| 0xF910_9640 | 0xF910_964F | WT3 | Tx 5V PIO |
| 0xF910_9680 | 0xF910_96BF | WT3 | Tx Redriver I2C |
| 0xF911_0000 | 0xF911_01FF | WT3 | 3D LUT |
| 0xF912_1400 | 0xF912_17FF | WT3 | HDMI Rx Phy |
| 0xF914_0000 | 0xF915_FFFF | WT3 | HDMI Tx |
| 0xF916_0000 | 0xF916_03FF | WT3 | HDMI Tx Phy |
| 0xF918_0000 | 0xF919_FFFF | WT3 | HDMI Rx |

### OCS IP
The OCS (Offset Capability Structure) IP provides a method to allow
the HPS software to self-discover all the IP within the project that it can
interact with.

All VVP IP contain an OCS entry in the form of:

* Type - A unique identifier for the IP.
* Version - The IP version.
* ID Component - Instance number of the IP.
* Base - Base address of the IP register map.
* Size - Size of the IP Register map.

OCS entries are stored within the OCS IP inside a ROM. The IP itself can
contain any number of ROMs which are linked together within the IP with the
first ROM always being at a base address offset of 0x0. The HPS is programmed
to always assume that the OCS IP is the first IP on the lightweight HPS to 
FPGA (h2f) bridge (at a base address offset of 0x0) facilitating the auto 
discovery process.

Upon boot, the HPS reads the entries from the ROMs to determine where the IP is; 
the driver version to load; and how it should be used (using its instance number).

## Top Level
The Quartus® project top level Verilog file is included in the source RTL directory
along with supporting `.sdc` files. The Quartus® directory includes `dawf` waiver 
file as well as the project `.qsf`, which gets generated through the TCL create step.

The top level Verilog file declares all the input and output ports and instantiates the
main WT3 pipeline. 

### Build Results

The following tables show typical build results for the
8K Warp, TMO, 3DLUT IP System Example Design Quartus® project. They are taken from a
Quartus® Prime Pro 26.3.1 compile (HPS-first).

**Flow Summary**

| Item | Value |
| ---- | ---- |
| Quartus Prime Version | 26.3.1 SC Pro Edition |
| Device | AGIB027R31B1E1VC |
| Logic utilization (ALMs) | 144,260 / 912,800 (16 %) |
| Dedicated logic registers | 320,648 |
| Pins | 349 / 1,096 (32 %) |
| Block memory bits | 54,929,960 / 271,810,560 (20 %) |
| RAM blocks | 3,153 / 13,272 (24 %) |
| DSP blocks | 478 / 8,528 (6 %) |
| HSSI HPS | 1 / 1 (100 %) |
| PLLs | 11 / 36 (31 %) |

**Resource Use by Major Block** (ALMs needed, from the Fitter "Resource Utilization by Entity" report)

| Block | ALMs | M20Ks | DSP blocks |
| ---- | ----: | ----: | ----: |
| Whole design | 144,281 | 3,153 | 478 |
| `u_wt3_pipeline` (VDS system) | 133,805 | 3,137 | 478 |
| &nbsp;&nbsp;hdmi_rx | 27,939 | 77 | 0 |
| &nbsp;&nbsp;vvp_warp | 24,620 | 1,136 | 167 |
| &nbsp;&nbsp;hdmi_tx | 21,406 | 41 | 0 |
| &nbsp;&nbsp;vvp_tmo | 18,775 | 142 | 203 |
| &nbsp;&nbsp;dr_f | 7,258 | 1,064 | 0 |
| &nbsp;&nbsp;vvp_3d_lut | 4,481 | 444 | 24 |
| &nbsp;&nbsp;ddr4_dimm_emif | 4,029 | 17 | 0 |
| &nbsp;&nbsp;vvp_crs_in | 3,817 | 64 | 24 |
| &nbsp;&nbsp;vvp_crs_out | 2,877 | 41 | 0 |
| &nbsp;&nbsp;vvp_mixer | 2,686 | 3 | 24 |
| &nbsp;&nbsp;hps_subsys | 2,221 | 34 | 0 |
| &nbsp;&nbsp;vvp_csc_out | 1,469 | 3 | 18 |
| &nbsp;&nbsp;vvp_csc_in | 1,441 | 3 | 18 |
| &nbsp;&nbsp;hdmi_tx_phy | 1,348 | 16 | 0 |
| &nbsp;&nbsp;hdmi_rx_phy | 1,133 | 4 | 0 |
| F-tile reset controller (auto-generated tile logic) | 9,415 | 16 | 0 |

**Fmax Summary** (slow 100 °C model; selected design clocks)

| Clock | Fmax |
| ---- | ----: |
| `u_wt3_pipeline\|axis_clock_pll\|axis_clock_pll_outclk1` (AXIS video clock, 600 MHz) | 619.2 MHz |
| `u_wt3_pipeline\|axis_clock_pll\|axis_clock_pll_outclk0` (HDMI video clock, 200 MHz) | 288.02 MHz |
| `u_wt3_pipeline\|ddr4_dimm_emif\|ddr4_dimm_emif_core_usr_clk` | 377.36 MHz |
| `core_vidclk_tx` | 362.45 MHz |
| HDMI Rx PHY `rx_clkout` | 608.64 MHz |
| HDMI Tx PHY `tx_clkout` | 547.35 MHz |
| HDMI Rx PHY `rx_clkout2` | 432.9 MHz |
| HDMI Tx PHY `tx_clkout2` | 378.64 MHz |
| HDMI Rx FRL PLL `pll_frl_rx_outclk0` | 412.54 MHz |
| HDMI Tx FRL PLL `pll_frl_tx_outclk0` | 457.25 MHz |
| `u_wt3_pipeline\|hps_subsys\|emif_fm_hps\|emif_fm_hps_phy_clk_0` | 843.17 MHz |

All timing checks pass, with no negative slack. The worst setup slack is
0.051 ns, on `axis_clock_pll_outclk1`.

[Return to the Main User Guide](./doc-wt3.md#functional-description)

[HPS GSRD User Guide for the Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit (4x F-Tile)]: https://altera-fpga.github.io/rel-25.3.1/embedded-designs/agilex-7/i-series/soc/gsrd/ug-gsrd-agx7i-soc/
[Agilex™ 7 FPGA I-Series Transceiver-SoC Development Kit]: https://www.altera.com/products/devkit/po-3013/agilex-7-fpga-i-series-transceiver-soc-development-kit-4x-f-tile
