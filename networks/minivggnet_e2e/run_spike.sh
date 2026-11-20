#!/usr/bin/env bash
# run_spike.sh <net> [logname]   : runs build/bin/e2e_<net>_spike.spike at the VLEN of its bitstream (ulimit -v 3 GB, timeout)
set -u
HERE="$(dirname "$(readlink -f "$0")")"
net="$1"; vlen="${net##*_V}"; log="$HERE/build/logs/${2:-$net}.log"
mkdir -p "$HERE/build/logs"
( ulimit -v 3000000; S=$(date +%s)
  timeout "${E2E_TIMEOUT:-3000}" "${SPIKE:-$HOME/ara/install/riscv-isa-sim/bin/spike}" --isa=rv64gcv_zfh --varch=vlen:$vlen,elen:64 "$HERE/build/bin/e2e_${net}_spike.spike" > "$log" 2>&1
  echo "exit $? wall $(( $(date +%s)-S ))s" >> "$log" )
grep -E "E2E_TOTAL|E2E_LOSS|E2E_RESULT|^exit" "$log"
