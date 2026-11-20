# Historical packed GEMM: full batch versus batch blocking

Completed 30/30. {'PASS': 24, 'TIMEOUT': 6}. Deadline60s.

All totals include padding, packing X and dY, GEMM and combine. Full batch uses TN32 / exactly one top-level panel. Three reset/load attempts per case; numerical PASS medians only. The copied16-row register microkernel is unchanged.

| Bitstream | Layer | Full batch PASS / TO | Historical TN1/TN2 | Full batch TN32 | Flow tiled packed | Direct gather | Full / historical |
|---|---|---:|---:|---:|---:|---:|---:|
| L2_V1024 | conv1_2 | 3 / 0 | 266,106,903 | 336,557,406 | 291,531,842 | 307,614,376 | 1.265× |
| L2_V1024 | conv2_2 | 3 / 0 | 236,469,759 | 259,954,945 | 238,255,402 | 200,448,595 | 1.099× |
| L4_V2048 | conv1_2 | 3 / 0 | 159,718,149 | 182,645,118 | — | 225,447,709 | 1.144× |
| L4_V2048 | conv2_2 | 3 / 0 | 121,283,107 | 128,656,637 | 123,341,951 | 144,710,323 | 1.061× |
| L2_V4096 | conv1_2 | 3 / 0 | 157,954,381 | 182,188,017 | 180,786,825 | 199,946,827 | 1.153× |
| L2_V4096 | conv2_2 | 3 / 0 | 117,636,547 | 125,584,370 | 118,540,531 | 144,720,426 | 1.068× |
| L4_V4096 | conv1_2 | 3 / 0 | 122,097,364 | 137,424,673 | — | 174,276,468 | 1.126× |
| L4_V4096 | conv2_2 | 3 / 0 | 83,643,938 | 87,437,810 | 85,414,336 | 123,349,329 | 1.045× |
| L4_V512 | conv1_2 | 0 / 3 | — | — | — | 373,690,582 | — |
| L4_V512 | conv2_2 | 0 / 3 | — | — | — | 275,292,933 | — |

## Full-batch component medians (cycles)

| Bitstream | Layer | Total | X+dY packing | GEMM | Combine |
|---|---|---:|---:|---:|---:|
| L2_V1024 | conv1_2 | 336,557,406 | 58,336,082 | 254,824,929 | 28,021 |
| L2_V1024 | conv2_2 | 259,954,945 | 36,272,986 | 216,610,927 | 111,971 |
| L4_V2048 | conv1_2 | 182,645,118 | 46,432,088 | 115,386,918 | 14,007 |
| L4_V2048 | conv2_2 | 128,656,637 | 28,795,894 | 94,868,625 | 55,894 |
| L2_V4096 | conv1_2 | 182,188,017 | 58,334,256 | 100,471,699 | 17,789 |
| L2_V4096 | conv2_2 | 125,584,370 | 36,272,245 | 82,281,224 | 70,374 |
| L4_V4096 | conv1_2 | 137,424,673 | 46,432,775 | 70,168,850 | 10,353 |
| L4_V4096 | conv2_2 | 87,437,810 | 28,793,817 | 53,663,418 | 41,313 |
| L4_V512 | conv1_2 | — | — | — | — |
| L4_V512 | conv2_2 | — | — | — | — |

Require3/3 PASS for a full repeated comparison. TIMEOUT is not a numeric timing. Executable deadline includes untimed BSS initialization; full-batch scratch is much larger. Stage logs must be inspected before assigning a timeout cause.

The only hardware-source changes from the historical baseline are DW_TN32 and entry renaming. See [provenance and memory](../../README.md).
