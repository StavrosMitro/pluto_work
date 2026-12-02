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

# Runs every bin/vgg_<net>.spike at the VLEN of its bitstream tag, at most 2 at a
# time (the machine has 7 GB): build/spike_logs/<net>_v<VLEN>.log.
#   ./run_spike.sh [net...]
set -u
HERE="$WORKSPACE/networks/pluto_unroll_flow/minivggnet"
SPIKE="${SPIKE:-$HOME/ara/install/riscv-isa-sim/bin/spike}"
export HERE SPIKE
mkdir -p "$WORKSPACE/artifacts/conv/vggnet_fwd/build/spike_logs"
one() { # $1 = net
  local vlen="${1##*_V}" log
  log="$(ws_path "$WORKSPACE/artifacts/conv/vggnet_fwd/build/spike_logs/$1_v$vlen.log")"
  ( ulimit -v 3000000
    timeout 3600 "$SPIKE" --isa=rv64gcv_zfh --varch=vlen:$vlen,elen:64 "$(ws_path "$WORKSPACE/artifacts/conv/vggnet_fwd/bin/vgg_$1.spike")" > "$log" 2>&1
    echo "exit $?" >> "$log" )
  echo "$1 VLEN $vlen: $(grep -c ' PASS$' "$log") VERIFY PASS, $(grep -E '^epoch' "$log" | sed 's/  */ /g'), $(tail -1 "$log")"
}
export -f one
if [ "$#" -gt 0 ]; then printf '%s\n' "$@"; else (cd "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/nets" && ls); fi | xargs -P 2 -I{} bash -c 'one {}'
