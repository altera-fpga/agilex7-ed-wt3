# 8K Warp, TMO, 3DLUT IP System Example Design for Agilex™ 7 Devices - Web Graphical User Interface Functional Description

The example design uses a web GUI to control and demonstrate various features of the 8K Warp, TMO, and 3DLUT IP cores.
The software application includes a web server that delivers the UI to web clients running on the same LAN as the development board. The web address of the GUI is printed to the serial console when the application starts.

Follow the [**instructions**](./doc-wt3.md#setting-up-the-development-kit) to set up the development board and run the example design.

### Accessing the Web GUI
* The software application will print the web address of the GUI in the serial console at startup.
* To view the address, launch a serial terminal emulator on the host PC (minicom,
  [teraterm], [PuTTY], `screen`, etc.):
* Select the correct serial (`COMx` / `/dev/ttyUSB0`) port. If unsure, check which one appears
  after connecting the OOBE USB mini-B cable (FTDI FT232R).
* Set the port configuration as follows:
  * 115200 baud rate, 8 Data bits, 1 Stop bit, parity and flow control disabled.
* Power cycle the board if necessary. When the software application starts running, you will see the GUI web address in a form similar to:
```
Connect your browser to http://agilex7dksiagi027fa-<suffix>
or http://10.0.27.17

```
> **Note:** The board's Linux hostname still uses the FA Yocto machine name
> (`agilex7dksiagi027fa-…`) even though this release targets the **FD**
> development kit (`DK-SI-AGI027FD`).

* Login over the serial console as `root` with no password.
* To view the web address again, run:
```
# cat /tmp/warp-demo.log | grep http://
```
* Alternatively, use the following command to show the IP addresses of the development board:
```
# ip a show eth0
2: eth0: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc mq qlen 1000
    link/ether ee:96:01:f9:8a:fe brd ff:ff:ff:ff:ff:ff
    inet 10.0.27.17/24 brd 10.0.27.255 scope global dynamic eth0
       valid_lft 86243sec preferred_lft 86243sec
    inet6 fe80::ec96:1ff:fef9:8afe/64 scope link
       valid_lft forever preferred_lft forever
```
  By default, the example design is configured to automatically receive an IP address from a DHCP server on the local network. You can also assign a **static IPv4 address** (see "Using a Static IP Address" in the Software Functional Description). Alternatively, if connected directly
  to a host PC with IPv6 enabled, a link-local IPv6 address should be assigned to the board and can
  be used to access the UI.
* Use a web browser of your choice (such as Chrome) on any device connected to
the same LAN as the development board. Direct the web browser to the web address printed by the application or to the IP address of the board.
  * To connect using IPv4 for the DHCP example above you would use
    `http://10.0.27.17`

    <p align="center">
  <img src="./images/browser-ipv4.png" alt="ed-conn" width="50%">
</p>  * To connect using IPv6 for the examples above you would use
    `http://[fe80::ec96:1ff:fef9:8afe]` (note the square brackets)

    <p align="center">
  <img src="./images/browser-ipv6.png" alt="ed-conn" width="50%">
</p>* During connection, you will see the Altera® splash screen, after which you
  will be presented with the web GUI:

<p align="center">
  <img src="./images/web-ui-main.png" alt="ed-conn" width="100%">
  <br><em>WT3 System Example Design GUI</em>
</p>

To assign a static IPv4 address, see
[Using a Static IP Address](./sw-funct-descr.md#using-a-static-ip-address).

## Descriptions of the GUI controls

This section summarizes the GUI controls in the 8K Warp, TMO, 3DLUT IP 
System Example Design.

The GUI is optimized for full-screen display at 1920x1080
resolution. Press F11 in your browser to enter full-screen mode. Note that there
may be slight variations in the GUI compared to the example images shown in this section.

The WT3 web GUI enables control of the primary IP components of the design:

* [Warp](#warp)
* [Tone Mapping Operator](#tone-mapping-operator)
* [3D LUT](#3d-lut)
* [HDMI Input](#hdmi-input)
* [Logo](#logo)
* [HDMI Output](#hdmi-output)

### Warp

The main Warp UI is a pop-up interface that you open by clicking the Show Controls
button in the Warp tile.
If the warp IP has been configured with output video buffers, you can bypass
warping on the fly by checking the Bypass checkbox in the top tile as well as in the main
Warp control dialog.

<p align="center">
  <img src="./images/SW/Warp.png" alt="WarpControls." width="50%">
  <br><em>Warp Controls</em>
</p>

The dialog box has three blue buttons at the center bottom that
switch between the three warp editing modes: Fixed, Corners, and Arbitrary.

If any transformations go outside the warp IP's capability, the mesh will
change color from blue to red, indicating an invalid configuration. When the
parameterization ranges become valid again, the mesh color will change back to
blue. The Scale View slider zooms out the Mesh Editor, which makes it possible
to view transforms that could extend outside the target window. The Show
alignment guide box lets you turn the 16x9 grid of squares on and off.

<p align="center">
  <img src="./images/SW/WarpFullFixed.png" alt="WarpFullFixedControls." width="100%">
  <br><em>Fixed Warp Controls</em>
</p>

The Fixed Controls panel has high-level controls for specifying a warp mesh
based on various mathematical transforms. Clicking on the 3x3 mesh button on
the Fixed Controls panel snapshots the current mesh and changes the warp
editing mode to arbitrary mesh control mode. Clicking the circular arrow next
to it resets the functionality of these controls to their default values.

<p align="center">
  <img src="./images/SW/WarpFullCorners.png" alt="WarpFullCorners." width="100%">
  <br><em>Corner Warp Controls</em>
</p>

Corner Controls mode allows you to drag 4 corners of the transformation mesh
rectangle. There is also a control to apply additional radial distortion.

<p align="center">
  <img src="./images/SW/WarpFullArbitrary.png" alt="WarpFullArbitrary." width="100%">
  <br><em>Arbitrary Warp Controls</em>
</p>

The mesh editor in Arbitrary Controls mode lets you manually adjust the mesh
by dragging any control points. The number of control points can be changed
with the slider. The interface also allows you to export and import mesh files
to and from your host device.

### Tone Mapping Operator

The Tone Mapping Operator (TMO) UI has controls to bypass the tone mapping and
sliders to adjust the threshold and level. The threshold slider controls the
strength of the tone mapping. The level slider controls the alpha blending
percentage between fully processed TMO output and its original input. The tone
mapping feature can use an ROI which can be adjusted from a pop-up panel.

<p align="center">
  <img src="./images/SW/TMOControls.png" alt="TMOControls." width="50%">
  <br><em>TMO Controls</em>
</p>

<p align="center">
  <img src="./images/SW/TMOControls-ROI.png" alt="TMOControls-ROI." width="100%">
  <br><em>TMO ROI Editor</em>
</p>

### 3D LUT

The 3D LUT has controls to bypass the 3D LUT and to upload LUTs to 
the 3D LUT IP memory. Clicking on "Import Cube File" allows for a LUT
to be selected and uploaded from the device viewing the web GUI. 

The 3D LUT IP supports dual buffer mode to allow two LUT files to be loaded
and switched between by clicking the button named after the uploaded file.
In the screenshot below, two files, "pb_SantaFe_nrm_17" and "pb_Prague_nrm_17", have been
uploaded, and clicking each button selects which one is applied.

3D LUT files are not supplied with the 8K Warp, TMO, 3DLUT IP System
Example Design.

<p align="center">
  <img src="./images/SW/3d-lut-gui-enabled.png" alt="3D-LUT-enabled" width="50%">
  <br><em>3D LUT Controls with two CUBEs loaded</em>
</p>

### HDMI Input

The HDMI Input section of the web GUI displays the detected resolution, frame rate,
color space, and bit depth of the current input video stream from the
HDMI Input IP.

<p align="center">
  <img src="./images/SW/hdmi-input-gui.png" alt="HDMI-input." width="50%">
  <br><em>HDMI Input</em>
</p>

### Logo

A mixer IP is included in the pipeline which allows you to overlay 
video fields from multiple inputs on top of each other. The base 
layer is generated by a Test Pattern Generator IP, and layer 1 comes
from the output of the main video pipeline. The software running on
the HPS automatically enables layer 1 based on whether input video is
present.

Layer 2 is a small Altera® logo and the the checkbox in the web GUI will 
enable or disable the logo layer if it is checked or unchecked, respectively. 
The opacity slider controls the transparency of the layer with 100 
representing fully opaque and 0 fully transparent.

<p align="center">
  <img src="./images/SW/logo-gui.png" alt="Logo." width="50%">
  <br><em>Logo Controls</em>
</p>

### HDMI Output

The HDMI Output allows the output resolution to be selected based on the
capabilities of the connected sink.

The HDMI Output section also displays information relating to the currently
connected sink. This is similar to the information displayed for the HDMI
Input but also includes the name of the sink.

<p align="center">
  <img src="./images/SW/hdmi-output.png" alt="HDMI-output." width="50%">
  <br><em>HDMI Output</em>
</p>

Below is an example of possible output resolution options. The actual list will depend on what the connected sink supports. The "Follow Input" option ensures the input video resolution is replicated by the HDMI Output if possible; otherwise, the maximum currently supported resolution is chosen.

<p align="center">
  <img src="./images/SW/hdmi-output-options.png" alt="HDMI-output-options" width="20%">
  <br><em>HDMI Output selection</em>
</p>

[Return to the Main User Guide](./doc-wt3.md#functional-description)

[teraterm]: https://github.com/TeraTermProject/teraterm/releases
[PuTTY]: https://www.chiark.greenend.org.uk/~sgtatham/putty/latest.html
