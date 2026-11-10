#!/usr/bin/env bash
# Runs the vggnet_fwd networks on the ZCU102. First deploys every binary of the
# requested tags (board.py deploy, ~1.3 MB each), then for each network:
# program the FPGA with its tag's bitstream (fpga/run_board.sh program), run it
# until the forward report is in the console and reset the core (board.py run),
# and fetch the console into results/ (board.py fetch).
#
#   ./run_nets.sh [tag...]      default: L2_V256 L2_V1024 L4_V512 L4_V2048
#   NETS="flat nchw" ./run_nets.sh L4_V2048
#
# Needs the board console and the SD card mounted (fpga/run_board.sh check).
# The core is left in reset; run `python3 board.py park` at the very end.
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
FPGA="$(dirname "$HERE")/fpga"
TAGS="${*:-L2_V256 L2_V1024 L4_V512 L4_V2048}"
all=""
for tag in $TAGS; do
  for layout in ${NETS:-flat nchw nhwc}; do all="$all ${layout}_$tag"; done
done
# shellcheck disable=SC2086
python3 "$HERE/board.py" deploy $all || exit 1
for net in $all; do
  tag="${net#*_}"
  "$FPGA/run_board.sh" program "$tag" || { echo "PROGRAM FAILED $tag"; continue; }
  python3 "$HERE/board.py" run "$tag" "$net" || echo "RUN FAILED $tag $net"
  python3 "$HERE/board.py" fetch "$tag" "$net" || echo "FETCH FAILED $tag $net"
done
