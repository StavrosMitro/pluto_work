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

# Stream convolution: runs the Spike binaries (fp32; SEWS="32 16" for fp16 too)
# at every VLEN Spike accepts (128 to 4096), at most
# 2 at a time (the machine has 7 GB), and collects the PASS/FAIL/SKIP counts.
#
#   ./run_spike.sh   -> build/run_fp<SEW>_v<VLEN>.log, build/results_spike.tsv
set -u
HERE="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT"
SPIKE="${SPIKE:-$HOME/ara/install/riscv-isa-sim/bin/spike}"
export HERE SPIKE

one() { # $1 = SEW, $2 = VLEN; a log that already ends with the summary line is kept
  if grep -q '^== .* kernels, ' "$(ws_path "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/build/run_fp$1_v$2.log")" 2>/dev/null; then
    echo "fp$1 VLEN $2 already done"
    return
  fi
  ulimit -v 2000000
  timeout 7200 "$SPIKE" --isa=rv64gcv_zfh --varch=vlen:$2,elen:64 "$(ws_path "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/build/dse_fp$1.spike")" \
    > "$(ws_path "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/build/run_fp$1_v$2.log")" 2>&1
  echo "fp$1 VLEN $2 exit $?"
}
export -f one

for sew in ${SEWS:-32}; do
  for vlen in 128 256 512 1024 2048 4096; do
    echo "$sew $vlen"
  done
done | xargs -P 2 -n 2 bash -c 'one "$0" "$1"'

{
  printf 'target\tVLEN\tkernels\tPASS\tFAIL\tSKIP\texit_line\n'
  for sew in ${SEWS:-32}; do
    for vlen in 128 256 512 1024 2048 4096; do
      f="$(ws_path "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/build/run_fp${sew}_v${vlen}.log")"
      printf 'fp%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$sew" "$vlen" \
        "$(grep -cE ' (PASS|FAIL) ' "$f")" "$(grep -c ' PASS ' "$f")" \
        "$(grep -c ' FAIL ' "$f")" "$(grep -c ' SKIP ' "$f")" "$(grep '^== ' "$f" | tail -1)"
    done
  done
} > "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/build/results_spike.tsv"
column -t -s $'\t' "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/build/results_spike.tsv"
