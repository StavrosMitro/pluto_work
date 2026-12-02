# Unified dWeights comparison: packed and direct gather

Paired gather progress: 120/120; {'PASS': 120}. Phase: finished.

**All numeric table entries are millions of cycles, median of3 numerical PASS runs unless marked(n/3).** All totals include padding and the complete dWeights operation; all required X/dY packing is inside the packed totals. Same runtime/data/60s executable deadline. No timeout is assigned a cycle value.

| Bitstream | Layer | Packed TN1/TN2 | Packed full TN32 | Flow packed | Direct gather untiled | Direct gather tiled |
|---|---|---:|---:|---:|---:|---:|
| L2_V1024 | conv1_1 | n/a | n/a | 33.248 | 41.398 | 41.386 |
| L2_V1024 | conv1_2 | 266.107 | 336.557 | 291.532 | 279.141 | 307.585 |
| L2_V1024 | conv2_1 | n/a | n/a | 120.440 | 107.338 | 105.813 |
| L2_V1024 | conv2_2 | 236.470 | 259.955 | 238.255 | 204.755 | 200.422 |
| L4_V2048 | conv1_1 | n/a | n/a | 27.952 | 38.541 | 38.537 |
| L4_V2048 | conv1_2 | 159.718 | 182.645 | TIMEOUT:3 | 224.707 | 225.454 |
| L4_V2048 | conv2_1 | n/a | n/a | 67.222 | 77.879 | 77.451 |
| L4_V2048 | conv2_2 | 121.283 | 128.657 | 123.342 | 145.962 | 144.700 |
| L2_V4096 | conv1_1 | n/a | n/a | 31.350 | 41.398 | 41.387 |
| L2_V4096 | conv1_2 | 157.954 | 182.188 | 180.787 | 200.828 | 199.944 |
| L2_V4096 | conv2_1 | n/a | n/a | 65.052 | 80.301 | 79.801 |
| L2_V4096 | conv2_2 | 117.637 | 125.584 | 118.541 | 147.072 | 144.705 |
| L4_V4096 | conv1_1 | n/a | n/a | 27.337 | 38.543 | 38.533 |
| L4_V4096 | conv1_2 | 122.097 | 137.425 | TIMEOUT:3 | 173.105 | 174.277 |
| L4_V4096 | conv2_1 | n/a | n/a | 48.093 | 68.636 | 68.475 |
| L4_V4096 | conv2_2 | 83.644 | 87.438 | 85.414 | 124.480 | 123.346 |
| L4_V512 | conv1_1 | n/a | n/a | 50.479 | 38.540 | 38.536 |
| L4_V512 | conv1_2 | TIMEOUT:3 | TIMEOUT:3 | TIMEOUT:3 | 349.785 | 373.702 |
| L4_V512 | conv2_1 | n/a | n/a | TIMEOUT:3 | 137.329 | 136.056 |
| L4_V512 | conv2_2 | TIMEOUT:3 | TIMEOUT:3 | TIMEOUT:3 | 275.969 | 275.275 |

n/a means the historical/full-batch packed baseline is not defined for that layer. pending means that case has not produced a terminal run. TIMEOUT/FAIL/TRAP counts are shown explicitly. The two gather columns are fresh paired measurements with identical R/S/LMUL; previous8s sweep minima are not substituted.

## Controlled cache-tiling comparison

| Bitstream | Layer | Shared R / S / LMUL | Untiled PASS / TO | Tiled PASS / TO | Untiled / tiled time |
|---|---|---|---:|---:|---:|
| L2_V1024 | conv1_1 | 8 / 1 / m1 | 3 / 0 | 3 / 0 | 1.000× |
| L2_V1024 | conv1_2 | 13 / 1 / m2 | 3 / 0 | 3 / 0 | 0.908× |
| L2_V1024 | conv2_1 | 13 / 1 / m2 | 3 / 0 | 3 / 0 | 1.014× |
| L2_V1024 | conv2_2 | 13 / 1 / m2 | 3 / 0 | 3 / 0 | 1.022× |
| L4_V2048 | conv1_1 | 8 / 1 / m1 | 3 / 0 | 3 / 0 | 1.000× |
| L4_V2048 | conv1_2 | 16 / 1 / m1 | 3 / 0 | 3 / 0 | 0.997× |
| L4_V2048 | conv2_1 | 13 / 1 / m2 | 3 / 0 | 3 / 0 | 1.006× |
| L4_V2048 | conv2_2 | 13 / 1 / m2 | 3 / 0 | 3 / 0 | 1.009× |
| L2_V4096 | conv1_1 | 8 / 1 / m1 | 3 / 0 | 3 / 0 | 1.000× |
| L2_V4096 | conv1_2 | 16 / 1 / m1 | 3 / 0 | 3 / 0 | 1.004× |
| L2_V4096 | conv2_1 | 29 / 1 / m1 | 3 / 0 | 3 / 0 | 1.006× |
| L2_V4096 | conv2_2 | 29 / 1 / m1 | 3 / 0 | 3 / 0 | 1.016× |
| L4_V4096 | conv1_1 | 8 / 1 / m1 | 3 / 0 | 3 / 0 | 1.000× |
| L4_V4096 | conv1_2 | 16 / 1 / m1 | 3 / 0 | 3 / 0 | 0.993× |
| L4_V4096 | conv2_1 | 29 / 1 / m1 | 3 / 0 | 3 / 0 | 1.002× |
| L4_V4096 | conv2_2 | 29 / 1 / m1 | 3 / 0 | 3 / 0 | 1.009× |
| L4_V512 | conv1_1 | 8 / 1 / m2 | 3 / 0 | 3 / 0 | 1.000× |
| L4_V512 | conv1_2 | 13 / 1 / m2 | 3 / 0 | 3 / 0 | 0.936× |
| L4_V512 | conv2_1 | 13 / 1 / m2 | 3 / 0 | 3 / 0 | 1.009× |
| L4_V512 | conv2_2 | 13 / 1 / m2 | 3 / 0 | 3 / 0 | 1.003× |

Ratio>1 means cache tiling was faster for these fixed microkernel factors. Ratio is emitted only for3/3 PASS on both schedules. Removing cache tiles preserves register/SIMD blocking and direct vluxei loads; no packing is introduced.

[Protocol/source proofs](../../README.md) · [Raw paired CSV](measurements.csv). Packed columns use the separately completed matched-series medians; paired gather order alternates within each architecture/layer.
