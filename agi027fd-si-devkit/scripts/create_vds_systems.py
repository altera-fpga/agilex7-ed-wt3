#!/usr/bin/env quartus_py

################################################################################
# Copyright (C) Altera Corporation
#
# This code and the related documents are Altera copyrighted materials and your
# use of them is governed by the express license under which they were provided
# to you ("License"). This code and the related documents are provided as is,
# with no express or implied warranties other than those that are expressly
# stated in the License.
################################################################################

"""Build the Visual Design Studio systems and generate their synthesis files.

VDS needs an X display even for a batch build: without one,
vds::create_system/vds::save_system fail with "Failed to create initial save of
system". This wrapper supplies a virtual framebuffer when the caller has no
display of its own, then hands off to the Tcl build flow.
"""

import argparse
import atexit
import os
import shutil
import subprocess
import sys
import time

SCRIPTS_DIR = os.path.dirname(os.path.abspath(__file__))
DEFAULT_DISPLAY = ":77"


def start_xvfb(display):
    """Start an Xvfb server on `display` and return the process, or None if one
    is already listening there."""
    if shutil.which("Xvfb") is None:
        sys.exit(
            "No DISPLAY set and Xvfb is not installed. Either export DISPLAY "
            "against a running X server, or install Xvfb."
        )

    if shutil.which("xdpyinfo") is not None:
        already_up = subprocess.run(
            ["xdpyinfo", "-display", display],
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
        )
        if already_up.returncode == 0:
            return None

    log = open(os.path.join("/tmp", "wt3_xvfb%s.log" % display.replace(":", "_")), "wb")
    proc = subprocess.Popen(
        ["Xvfb", display, "-screen", "0", "1280x1024x24"],
        stdout=log,
        stderr=subprocess.STDOUT,
    )
    # Xvfb needs a moment before it accepts connections.
    for _ in range(20):
        time.sleep(0.5)
        if proc.poll() is not None:
            sys.exit("Xvfb on %s exited immediately; see the log in /tmp." % display)
        if shutil.which("xdpyinfo") is None:
            break
        probe = subprocess.run(
            ["xdpyinfo", "-display", display],
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
        )
        if probe.returncode == 0:
            break
    else:
        sys.exit("Xvfb on %s did not become ready." % display)

    atexit.register(proc.terminate)
    return proc


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--display",
        default=DEFAULT_DISPLAY,
        help="display to start Xvfb on when DISPLAY is unset (default %s)" % DEFAULT_DISPLAY,
    )
    parser.add_argument(
        "--create",
        action="store_true",
        help="also run the project creation step before generating",
    )
    parser.add_argument(
        "--fpga-first",
        action="store_true",
        help="with --create, create the project for FPGA-first boot (default: HPS-first)",
    )
    args = parser.parse_args()
    if args.fpga_first and not args.create:
        sys.exit("--fpga-first only applies with --create: the boot mode is set when the project is created.")

    if not os.environ.get("DISPLAY"):
        start_xvfb(args.display)
        os.environ["DISPLAY"] = args.display
        print("# INFO : started Xvfb on %s" % args.display)

    if shutil.which("quartus_sh") is None:
        sys.exit("quartus_sh is not on PATH. Set up the Quartus 26.3 environment first.")

    # Creation and generation run as separate quartus_sh processes: running
    # both in one process crashes Quartus 26.3 (segfault in dni_dal while VDS
    # creates the first system).
    steps = [["-create"] + (["-fpga_first"] if args.fpga_first else [])] if args.create else []
    steps.append(["-generate"])
    for step in steps:
        cmd = ["quartus_sh", "-t", "project_build.tcl"] + step
        print("# INFO : %s" % " ".join(cmd))
        rc = subprocess.call(cmd, cwd=SCRIPTS_DIR)
        if rc != 0:
            return rc
    return 0


if __name__ == "__main__":
    sys.exit(main())
