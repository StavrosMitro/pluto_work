#!/usr/bin/env bash
# Host reference of the end-to-end step. ref.bin / ref_stats.bin = scalar fp32 reference (the verdict reference, same
# precision class as the kernels); ref_double.bin / ref_stats_double.bin = double accumulation (informational: the BN
# backward is ill-conditioned, so fp32 and fp64 gradients of the first layers differ by up to ~3 %).
set -eu
cd "$(dirname "$0")"
D="$(dirname "$(readlink -f "$0")")/../src/kernel"
OUT="$(mktemp -d)"
gcc -O2 -ffp-contract=off -DREF_FLOAT -o "$OUT/ref_float" ref_step.c -lm
gcc -O2 -ffp-contract=off -o "$OUT/ref_double" ref_step.c -lm
"$OUT/ref_float" "$D" "$OUT" 2>"$OUT/float.log"; cp "$OUT/ref.bin" ref.bin; cp "$OUT/ref_stats.bin" ref_stats.bin
"$OUT/ref_double" "$D" "$OUT" 2>"$OUT/double.log"; cp "$OUT/ref.bin" ref_double.bin; cp "$OUT/ref_stats.bin" ref_stats_double.bin
tail -n 1 "$OUT/float.log"; tail -n 1 "$OUT/double.log"; rm -rf "$OUT"
