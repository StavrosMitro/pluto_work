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

# Runs every stride-2 NHWC binary (build/<group>.spike) on Spike at the VLENs
# given (default 256 1024 4096: several strips per tile, one strip, a tile
# shorter than VLMAX), at most 2 at a time. A log that already ends with the
# summary line is kept.
#
#   ./run_spike.sh [VLEN...]  -> build/logs/<group>_v<VLEN>.log, build/results_spike.tsv
set -u
HERE="$WORKSPACE/conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC"
SPIKE="${SPIKE:-$HOME/ara/install/riscv-isa-sim/bin/spike}"
VLENS="${*:-256 1024 4096}"
export HERE SPIKE
mkdir -p "$WORKSPACE/artifacts/conv/nhwc_s2/build/logs"

one() { # $1 = binary name without .spike, $2 = VLEN
  log="$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/logs/$1_v$2.log")"
  if grep -q '^== .* kernels, ' "$log" 2>/dev/null; then
    echo "$1 VLEN $2 already done"
    return
  fi
  ulimit -v 2000000
  timeout 300 "$SPIKE" --isa=rv64gcv_zfh --varch=vlen:$2,elen:64 "$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/$1.spike")" > "$log" 2>&1
  echo "$1 VLEN $2 exit $?"
}
export -f one

for bin in "$WORKSPACE/artifacts/conv/nhwc_s2/build/"*.spike; do
  for vlen in $VLENS; do
    echo "$(basename "$bin" .spike) $vlen"
  done
done | xargs -P 2 -n 2 bash -c 'one "$0" "$1"'

{
  printf 'binary\tVLEN\tkernels\tPASS\tFAIL\tsummary\n'
  for log in "$WORKSPACE/artifacts/conv/nhwc_s2/build/logs/"*.log; do
    b="$(basename "$log" .log)"
    printf '%s\t%s\t%s\t%s\t%s\t%s\n' "${b%_v*}" "${b##*_v}" "$(grep -cE ' (PASS|FAIL) ' "$log")" \
      "$(grep -c ' PASS ' "$log")" "$(grep -c ' FAIL ' "$log")" "$(grep '^== ' "$log" | tail -1)"
  done
} > "$WORKSPACE/artifacts/conv/nhwc_s2/build/results_spike.tsv"
column -t -s $'\t' "$WORKSPACE/artifacts/conv/nhwc_s2/build/results_spike.tsv"
