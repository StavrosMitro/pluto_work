#!/usr/bin/env bash

# Locate the canonical workspace and resolve split source/build resources.
WORKSPACE="$(dirname "$(readlink -f "$0")")"
while [ ! -f "$WORKSPACE/.workspace-root" ] && [ ! -d "$WORKSPACE/.git" ]; do
  [ "$WORKSPACE" != / ] || exit 1
  WORKSPACE="$(dirname "$WORKSPACE")"
done
ws_path() { python3 "$WORKSPACE/lib/workspace_paths.py" path "$1"; }
ws_group() { python3 "$WORKSPACE/lib/workspace_paths.py" group "$1"; }
export WORKSPACE
export -f ws_path ws_group 2>/dev/null || true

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
HERE="$WORKSPACE/networks/pluto_unroll_flow/minivggnet"
FPGA="$WORKSPACE/tools/fpga"
TAGS="${*:-L2_V256 L2_V1024 L4_V512 L4_V2048}"
all=""
for tag in $TAGS; do
  for layout in ${NETS:-flat nchw nhwc}; do all="$all ${layout}_$tag"; done
done
# shellcheck disable=SC2086
python3 "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/board.py" deploy $all || exit 1
for net in $all; do
  tag="${net#*_}"
  "$WORKSPACE/tools/fpga/run_board.sh" program "$tag" || { echo "PROGRAM FAILED $tag"; continue; }
  python3 "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/board.py" run "$tag" "$net" || echo "RUN FAILED $tag $net"
  python3 "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/board.py" fetch "$tag" "$net" || echo "FETCH FAILED $tag $net"
done
