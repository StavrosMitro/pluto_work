#!/usr/bin/env bash
# Local checks of the 2026-12-10 audit for the four coalesced layers (no board).
#   bash conv/pluto_coalesced_flow/investigation/scripts/run_audit_checks.sh [layer ...]
# Outputs: conv/pluto_coalesced_flow/investigation/validation_audit/{host,compile,spike}/<layer>/ (results.tsv,
# commands.txt, per-run logs; spike/<layer>/coverage.tsv lists the variants and the code paths they cover).
set -euo pipefail
flow=$(cd "$(dirname "$0")/../.." && pwd)
out=$flow/investigation/validation_audit
jobs=${JOBS:-5}
layers=${*:-conv2_2 conv2_1 conv1_2 conv1_1}
for layer in $layers; do
    dir=$flow/minivggnet/$layer
    echo "== $layer $(date +%T)"
    (cd "$dir" && python3 -B generate_unrolls.py --check-only > "$out/check_only_$layer.log")
    (cd "$dir" && python3 -B verify.py host --out "$out/host/$layer" --jobs "$jobs" > "$out/host_$layer.log" 2>&1)
    tail -1 "$out/host_$layer.log"
    (cd "$dir" && python3 -B verify.py compile --out "$out/compile/$layer" --jobs "$jobs" > "$out/compile_$layer.log" 2>&1)
    tail -1 "$out/compile_$layer.log"
    (cd "$dir" && python3 -B verify.py spike --coverage --out "$out/spike/$layer" --jobs "$jobs" > "$out/spike_$layer.log" 2>&1)
    tail -1 "$out/spike_$layer.log"
done
python3 -B "$flow/investigation/scripts/lint_rvv.py" --objects "$out/compile" > "$out/lint_rvv.log" 2>&1 || true
tail -1 "$out/lint_rvv.log"
