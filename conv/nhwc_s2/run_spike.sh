#!/usr/bin/env bash
# Runs every stride-2 NHWC binary (build/<group>.spike) on Spike at the VLENs
# given (default 256 1024 4096: several strips per tile, one strip, a tile
# shorter than VLMAX), at most 2 at a time. A log that already ends with the
# summary line is kept.
#
#   ./run_spike.sh [VLEN...]  -> build/logs/<group>_v<VLEN>.log, build/results_spike.tsv
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
SPIKE="${SPIKE:-$HOME/ara/install/riscv-isa-sim/bin/spike}"
VLENS="${*:-256 1024 4096}"
export HERE SPIKE
mkdir -p "$HERE/build/logs"

one() { # $1 = binary name without .spike, $2 = VLEN
  log="$HERE/build/logs/$1_v$2.log"
  if grep -q '^== .* kernels, ' "$log" 2>/dev/null; then
    echo "$1 VLEN $2 already done"
    return
  fi
  ulimit -v 2000000
  timeout 300 "$SPIKE" --isa=rv64gcv_zfh --varch=vlen:$2,elen:64 "$HERE/build/$1.spike" > "$log" 2>&1
  echo "$1 VLEN $2 exit $?"
}
export -f one

for bin in "$HERE"/build/*.spike; do
  for vlen in $VLENS; do
    echo "$(basename "$bin" .spike) $vlen"
  done
done | xargs -P 2 -n 2 bash -c 'one "$0" "$1"'

{
  printf 'binary\tVLEN\tkernels\tPASS\tFAIL\tsummary\n'
  for log in "$HERE"/build/logs/*.log; do
    b="$(basename "$log" .log)"
    printf '%s\t%s\t%s\t%s\t%s\t%s\n' "${b%_v*}" "${b##*_v}" "$(grep -cE ' (PASS|FAIL) ' "$log")" \
      "$(grep -c ' PASS ' "$log")" "$(grep -c ' FAIL ' "$log")" "$(grep '^== ' "$log" | tail -1)"
  done
} > "$HERE/build/results_spike.tsv"
column -t -s $'\t' "$HERE/build/results_spike.tsv"
