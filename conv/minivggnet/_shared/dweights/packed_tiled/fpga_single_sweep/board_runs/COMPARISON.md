# Cache-tiled packed dWeights comparison

Completed 60/60. {'PASS': 45, 'TIMEOUT': 15}. Executable limit: 60s.

Total includes input padding, dY packing, X im2col packing, all GEMM calls and output combination. Three reset/load runs per case; medians use numerical PASS runs only.

| Bitstream | Layer | PASS / TO | Historical packed median | Flow packed median | Direct gather median | Flow / old packed |
|---|---|---:|---:|---:|---:|---:|
| L4_V512 | conv1_2 | 0 / 3 | — | — | 373,690,582 | — |
| L4_V512 | conv2_2 | 0 / 3 | — | — | 275,292,933 | — |
| L2_V1024 | conv1_2 | 3 / 0 | 266,106,903 | 291,531,842 | 307,614,376 | 1.096× |
| L2_V1024 | conv2_2 | 3 / 0 | 236,469,759 | 238,255,402 | 200,448,595 | 1.008× |
| L4_V2048 | conv1_2 | 0 / 3 | 159,718,149 | — | 225,447,709 | — |
| L4_V2048 | conv2_2 | 3 / 0 | 121,283,107 | 123,341,951 | 144,710,323 | 1.017× |
| L2_V4096 | conv1_2 | 3 / 0 | 157,954,381 | 180,786,825 | 199,946,827 | 1.145× |
| L2_V4096 | conv2_2 | 3 / 0 | 117,636,547 | 118,540,531 | 144,720,426 | 1.008× |
| L4_V4096 | conv1_2 | 0 / 3 | 122,097,364 | — | 174,276,468 | — |
| L4_V4096 | conv2_2 | 3 / 0 | 83,643,938 | 85,414,336 | 123,349,329 | 1.021× |

## New packed method: component medians in cycles

| Bitstream | Layer | Total | dY packing | X im2col packing | GEMM | Combine |
|---|---|---:|---:|---:|---:|---:|
| L4_V512 | conv1_1 | 50,478,620 | 4,334,042 | 4,442,301 | 39,861,487 | 31,198 |
| L4_V512 | conv1_2 | — | — | — | — | — |
| L4_V512 | conv2_1 | — | — | — | — | — |
| L4_V512 | conv2_2 | — | — | — | — | — |
| L2_V1024 | conv1_1 | 33,247,523 | 4,545,991 | 4,205,177 | 22,590,479 | 26,330 |
| L2_V1024 | conv1_2 | 291,531,842 | 4,498,619 | 42,860,368 | 220,361,773 | 564,418 |
| L2_V1024 | conv2_1 | 120,440,265 | 2,373,152 | 14,909,476 | 99,160,118 | 495,704 |
| L2_V1024 | conv2_2 | 238,255,402 | 2,316,395 | 29,621,153 | 197,553,202 | 1,835,803 |
| L4_V2048 | conv1_1 | 27,951,764 | 2,219,881 | 3,811,961 | 20,092,578 | 21,102 |
| L4_V2048 | conv1_2 | — | — | — | — | — |
| L4_V2048 | conv2_1 | 67,222,122 | 1,165,296 | 13,436,458 | 49,860,330 | 261,779 |
| L4_V2048 | conv2_2 | 123,341,951 | 1,156,111 | 26,879,686 | 89,479,883 | 910,040 |
| L2_V4096 | conv1_1 | 31,349,533 | 2,655,952 | 4,207,367 | 22,583,829 | 26,138 |
| L2_V4096 | conv1_2 | 180,786,825 | 2,637,255 | 42,798,712 | 111,699,236 | 409,710 |
| L2_V4096 | conv2_1 | 65,051,711 | 1,386,927 | 14,893,929 | 44,926,925 | 352,973 |
| L2_V4096 | conv2_2 | 118,540,531 | 1,374,037 | 29,622,709 | 79,334,143 | 1,289,893 |
| L4_V4096 | conv1_1 | 27,336,562 | 1,612,925 | 3,807,493 | 20,088,118 | 21,134 |
| L4_V4096 | conv1_2 | — | — | — | — | — |
| L4_V4096 | conv2_1 | 48,092,928 | 848,462 | 13,433,436 | 31,105,889 | 219,236 |
| L4_V4096 | conv2_2 | 85,414,336 | 844,432 | 26,874,900 | 52,016,478 | 763,627 |

Ratio below 1 means the new flow-packed implementation took fewer total cycles. A complete comparison requires 3/3 PASS for both methods; TIMEOUT has no cycle value. Component medians need not sum to the total median, and total includes additional padding/initialization/profiling overhead.

Cache selection is scalar and common to all VLENs. This compares concrete implementations and does not isolate a single instruction. Existing matched packed/gather records are read without modification.
