# Sampled generated-code review — 2026-11-11

Reviewed six production variants across NHWC forward, NCHW dInput, and Flat/NCHW/NHWC dWeights. No production sources or generators changed.

All six host models were rebuilt with GCC `-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all` and checked against the existing independent mathematical full-output harness, with poisoned O. All passed with zero numerical error and no address/undefined-behavior diagnostics. Leak detection was disabled (`ASAN_OPTIONS=detect_leaks=0`) because LeakSanitizer cannot operate under this sandbox tracing environment. These checks exercise portable host models, not actual RVV instructions. No fresh Spike or board runs were performed.

| Case | Variant | Outputs | Result |
|---|---|---:|---|
| conv1_1_nhwc_fwd | v256_m1_un1_uh3_uw3_ur3_us3_upc2_uvk3_db | 1048576 | PASS |
| conv2_1_nchw_dinput | v256_m1_un2_uk2_uh3_ur3_us3_uvw2_sl | 262144 | PASS |
| conv1_1_flat_dweights | v1024_m8_uk1_uc1_ur1_us1_uvt1_ld | 864 | PASS |
| conv1_1_flat_dweights | v4096_m1_uk1_uc1_ur1_us3_uvt9_sl | 864 | PASS |
| conv2_1_nchw_dweights | v256_m1_uk2_uc1_ur2_us3_uvw2_sl | 18432 | PASS |
| conv2_1_nhwc_dweights | v256_m1_ur1_us2_uc3_upw2_uvk5_db | 18432 | PASS |

## Findings

1. **Redundant vector configuration in mixed-width strip groups (performance).** In `conv1_1_flat_dweights/unrolls/v4096_m1_uk1_uc1_ur1_us3_uvt9_sl/rvv.c`, lines 48, 56, 64, 72, 80, 88, 96 and 104 all request VL=128 before the final VL=64 request at line 112. The repeated requests survive compilation (`tail.s`). The group requires the full-width setup and a tail transition, not a new setup for every equal-width strip. `Emitter.strand_vl` checks whether any widths differ instead of whether the current width changed. No correctness failure found.

2. **Scalar reuse across SIMD strips is not realized in the inspected NHWC assembly (performance).** In `conv2_1_nhwc_dweights/unrolls/v256_m1_ur1_us2_uc3_upw2_uvk5_db/rvv.c`, lines 83 and 97 use the same scalar I address for different strips. `nhwc.s` reloads it at lines 450 and 506 (`flw fa5, -132(a1)`). The current strip-by-strip event order and memory clobbers do not preserve a scalar value across strips. Multiple strips still have independent accumulators; this finding limits the expected scalar-load saving, not correctness.

## Correctness points inspected

- Flat m8 reduction: four 256-element strips plus a 64-element tail cover 1088 elements; `tu` preserves existing inactive-lane sums; full VL=256 is restored before reduction; LMUL group starts 0/8/16/24 are disjoint.
- Flat nine-strip reduction: eight VL=128 strips plus one VL=64 strip; 27 partial accumulators are initialized at VL=128; all nine groups are reduced at restored full VL and combined per output.
- NCHW dWeights two-strip pipeline: distinct accumulators for origins 0 and 8, then horizontal reduction and scalar combination; the preloaded input buffer is consumed before reuse; memory partials initialize on the first batch tile and accumulate on later tiles.
- NHWC dWeights five-strip group: first group covers k=0..39, cleanup group covers k=40..63; output s/c cleanup loops cover factors that do not divide 3/32; each output strip has distinct accumulators.
- NHWC forward: bias is loaded separately for each output-channel strip; c=3 with pipeline unroll 2 has a one-channel cleanup; uvk3 has a fourth-strip cleanup at origin 24.
- NCHW dInput: flipped/transposed-weight contract remains in the harness; output unroll cleanup and two spatial strips passed full-output checking.

## Manual review checklist

Trace one output from initialization through all reduction tiles to final store; distinguish output SIMD strips from reduction partials. Check strip addresses, S*VL steps, output cleanup bounds, and partial last-strip length. For reduction tails require tu and restoration of initialized VL before horizontal sum. Track every operand buffer from load through last use before overwrite. Verify LMUL-aligned register groups and seed separation. Inspect compiled assembly for repeated vsetvli, repeated scalar loads, spills, and actual instruction order. Run a small board pilot with full-output checking before trusting cycles; host/Spike success does not establish board correctness or speed.
