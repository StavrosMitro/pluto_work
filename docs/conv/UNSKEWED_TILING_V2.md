> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Regenerated unskewed dInput / dWeights scalar tiling

2026-10-27.36/36 scalar sources generated with private Pluto v2: 18 dInput +18 dWeights. Both layers, three layouts, N16/32/64, FP32/cache2 MiB.

All36 pre/final schedules use original axes only (no mixed/skewed coordinates). All36 accepted logical footprint bounds agree with independent rectangular convolution formulas and are <=2,097,152 bytes. Every case has at least one effective tile split.

Eight selected native numerical checks PASS, one bounded integer dataset each, full independent output comparison with UBSan/bounds. Other28 cases are numerical-not-sampled. No RVV regeneration, Spike or FPGA runs in this step.

| Operation | Layout | Layer | N | Selected tiles | Bound MiB | Numerical check |
|---|---|---|---:|---|---:|---|
| dInput | nchw | conv1_2 | 16 | `n=32, c=18, h=18, w=512, k=36` | 1.980713 | PASS |
| dInput | nchw | conv1_2 | 32 | `n=24, c=14, h=14, w=399, k=28` | 1.982208 | not_sampled |
| dInput | nchw | conv1_2 | 64 | `n=24, c=14, h=14, w=399, k=28` | 1.982208 | not_sampled |
| dInput | nchw | conv2_2 | 16 | `n=32, c=18, h=18, w=512, k=36` | 1.015411 | not_sampled |
| dInput | nchw | conv2_2 | 32 | `n=31, c=17, h=17, w=511, k=35` | 1.876095 | PASS |
| dInput | nchw | conv2_2 | 64 | `n=31, c=17, h=17, w=511, k=35` | 1.876095 | not_sampled |
| dInput | nhwc | conv1_2 | 16 | `n=12, h=24, w=24, c=203, k=49` | 1.869141 | not_sampled |
| dInput | nhwc | conv1_2 | 32 | `n=12, h=24, w=24, c=203, k=49` | 1.869141 | not_sampled |
| dInput | nhwc | conv1_2 | 64 | `n=12, h=24, w=24, c=203, k=49` | 1.869141 | not_sampled |
| dInput | nhwc | conv2_2 | 16 | `n=14, h=28, w=28, c=235, k=57` | 1.986542 | not_sampled |
| dInput | nhwc | conv2_2 | 32 | `n=14, h=28, w=28, c=235, k=57` | 1.986542 | not_sampled |
| dInput | nhwc | conv2_2 | 64 | `n=14, h=28, w=28, c=235, k=57` | 1.986542 | PASS |
| dInput | flat | conv1_2 | 16 | `n=29, c=234, t=468, k=468` | 2.000000 | not_sampled |
| dInput | flat | conv1_2 | 32 | `n=21, c=174, t=348, k=348` | 1.998779 | not_sampled |
| dInput | flat | conv1_2 | 64 | `n=21, c=174, t=348, k=348` | 1.998779 | PASS |
| dInput | flat | conv2_2 | 16 | `n=14, c=119, t=239, k=239` | 1.904297 | not_sampled |
| dInput | flat | conv2_2 | 32 | `n=14, c=119, t=239, k=239` | 1.904297 | not_sampled |
| dInput | flat | conv2_2 | 64 | `n=14, c=119, t=239, k=239` | 1.904297 | not_sampled |
| dWeights | nhwc | conv1_2 | 16 | `k=20, r=4, s=4, c=335, n=9` | 1.995117 | PASS |
| dWeights | nhwc | conv1_2 | 32 | `k=20, r=4, s=4, c=335, n=9` | 1.995117 | not_sampled |
| dWeights | nhwc | conv1_2 | 64 | `k=20, r=4, s=4, c=335, n=9` | 1.995117 | not_sampled |
| dWeights | nhwc | conv2_2 | 16 | `k=32, r=7, s=7, c=512, n=14` | 1.615234 | not_sampled |
| dWeights | nhwc | conv2_2 | 32 | `k=32, r=7, s=7, c=512, n=14` | 1.615234 | not_sampled |
| dWeights | nhwc | conv2_2 | 64 | `k=32, r=7, s=7, c=512, n=14` | 1.615234 | PASS |
| dWeights | flat | conv1_2 | 16 | `k=11, c=17, r=17, s=17, n=35` | 1.938427 | not_sampled |
| dWeights | flat | conv1_2 | 32 | `k=8, c=11, r=11, s=11, n=23` | 1.884300 | not_sampled |
| dWeights | flat | conv1_2 | 64 | `k=8, c=11, r=11, s=11, n=23` | 1.884300 | not_sampled |
| dWeights | flat | conv2_2 | 16 | `k=32, c=47, r=47, s=47, n=94` | 1.549316 | not_sampled |
| dWeights | flat | conv2_2 | 32 | `k=21, c=31, r=31, s=31, n=63` | 1.994274 | not_sampled |
| dWeights | flat | conv2_2 | 64 | `k=15, c=22, r=22, s=22, n=45` | 1.984062 | PASS |
| dWeights | nchw | conv1_2 | 16 | `k=18, c=12, r=12, s=12, n=25` | 1.979095 | PASS |
| dWeights | nchw | conv1_2 | 32 | `k=14, c=10, r=10, s=10, n=20` | 1.980515 | not_sampled |
| dWeights | nchw | conv1_2 | 64 | `k=14, c=10, r=10, s=10, n=20` | 1.980515 | not_sampled |
| dWeights | nchw | conv2_2 | 16 | `k=32, c=22, r=22, s=22, n=44` | 0.959229 | not_sampled |
| dWeights | nchw | conv2_2 | 32 | `k=32, c=22, r=22, s=22, n=44` | 1.894287 | not_sampled |
| dWeights | nchw | conv2_2 | 64 | `k=28, c=19, r=19, s=19, n=38` | 1.949692 | not_sampled |

Flags: identity + nodiamond-tile in every case. dInput keeps intra-tile loop permutation enabled; dWeights NCHW/Flat disables it to retain w/t innermost; dWeights NHWC enables it for c innermost. This permutation does not introduce skewing.

Selected sizes may exceed finite dimensions and clip to them. Effective split counts are in unskewed_tiling_v2.json; they are per-axis counts, not total tasks. Logical bounds do not guarantee physical cache-line residency, associativity behavior or performance.

## Locations

- dInput: `dinput/paired_v2/noskew/<layout>_<layer>_n<batch>/out.c`.
- dWeights NCHW/Flat: `dweights/dataflows_v2/reduction/<layout>_<layer>_n<batch>/out.c`.
- dWeights NHWC: `dweights/dataflows_v2/output_stationary/nhwc_<layer>_n<batch>/out.c`.

Per-case metadata retains commands, source/tool hashes, schedules and check status; log files retain both the seed and accepted footprint. Exact generation sources are snapshotted under each output root in generation_sources/. Obsolete v1 artifacts were removed; see CLEANUP_V1.md.

## Reproduction

```
python3 dinput/paired.py --mode noskew --sample-checks
python3 dweights/prepare_dataflows.py
python3 dinput/audit_unskewed_v2.py
```

The audit reads retained artifacts and does not execute kernels. The obsolete4473-source RVV pool was deleted by request. The corrected v2 migration is now complete under dinput/fpga_v2/:3709 sources, with sampled validation documented in its README.md.
