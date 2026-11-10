#!/usr/bin/env bash
# Runs every bin/vgg_<net>.spike at the VLEN of its bitstream tag, at most 2 at a
# time (the machine has 7 GB): build/spike_logs/<net>_v<VLEN>.log.
#   ./run_spike.sh [net...]
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
SPIKE="${SPIKE:-$HOME/ara/install/riscv-isa-sim/bin/spike}"
export HERE SPIKE
mkdir -p "$HERE/build/spike_logs"
one() { # $1 = net
  local vlen="${1##*_V}" log
  log="$HERE/build/spike_logs/$1_v$vlen.log"
  ( ulimit -v 3000000
    timeout 3600 "$SPIKE" --isa=rv64gcv_zfh --varch=vlen:$vlen,elen:64 "$HERE/bin/vgg_$1.spike" > "$log" 2>&1
    echo "exit $?" >> "$log" )
  echo "$1 VLEN $vlen: $(grep -c ' PASS$' "$log") VERIFY PASS, $(grep -E '^epoch' "$log" | sed 's/  */ /g'), $(tail -1 "$log")"
}
export -f one
if [ "$#" -gt 0 ]; then printf '%s\n' "$@"; else (cd "$HERE/nets" && ls); fi | xargs -P 2 -I{} bash -c 'one {}'
