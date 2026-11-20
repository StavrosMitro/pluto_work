# dInput batch-32 FPGA measurements: one kernel per run, 10 seconds

Updated: 2026-10-30T16:39:07+02:00. One dataset, FP32, 50 MHz.

Active coverage: 53 PASS, 0 numerical FAIL, 0 isolated timeouts/traps, 0 pending, of 53 active eligible executions.

Completed active attempts: **53 / 53**. The full measurement table retains **53 recorded kernel results**, including earlier excluded cases.

Cycles cover the kernel call; preparation and correctness checking are excluded.
Only complete hash-verified doses contribute measured rows. The best observed
kernel can change until all measurements are collected.

## Progress by architecture

| Architecture | PASS | FAIL | Timeout / trap | Pending | Total |
|---|---:|---:|---:|---:|---:|
| L4_V512 | 9 | 0 | 0 | 0 | 9 |
| L2_V256 | 15 | 0 | 0 | 0 | 15 |
| L2_V1024 | 9 | 0 | 0 | 0 | 9 |
| L4_V2048 | 6 | 0 | 0 | 0 | 6 |
| L2_V4096 | 6 | 0 | 0 | 0 | 6 |
| L4_V8192 | 8 | 0 | 0 | 0 | 8 |

## Best observed kernel per architecture, layout and layer

This is a summary: each row shows one winner among the measured kernels,
not a single execution or the complete measurement list.

| Architecture | Layout / layer | Measured | Best observed kernel | Cycles | ms |
|---|---|---:|---|---:|---:|
| L2_V1024 | nhwc / conv1_2 | 3 | c_n1h7w4k1_m1_db_r1s3 | 99,013,527 | 1980.271 |
| L2_V1024 | nhwc / conv2_2 | 6 | c_n1h3w4k1_m2_db_r1s3 | 85,162,926 | 1703.259 |
| L2_V256 | nhwc / conv1_2 | 6 | c_n1h3w2k1_m4_db_r1s3 | 112,634,464 | 2252.689 |
| L2_V256 | nhwc / conv2_2 | 9 | c_n1h3w2k1_m4_db_r1s3 | 109,636,711 | 2192.734 |
| L2_V4096 | nhwc / conv1_2 | 3 | c_n1h7w4k1_m1_db_r1s3 | 99,021,074 | 1980.421 |
| L2_V4096 | nhwc / conv2_2 | 3 | c_n1h4w7k1_m1_db_r1s3 | 85,571,275 | 1711.426 |
| L4_V2048 | nhwc / conv1_2 | 3 | c_n1h5w6k1_m1_db_r1s3 | 65,153,712 | 1303.074 |
| L4_V2048 | nhwc / conv2_2 | 3 | c_n1h4w7k1_m1_db_r1s3 | 54,735,587 | 1094.712 |
| L4_V512 | nhwc / conv1_2 | 3 | c_n1h4w3k1_m2_db_r1s3 | 63,634,467 | 1272.689 |
| L4_V512 | nhwc / conv2_2 | 6 | c_n1h3w2k1_m4_db_r1s3 | 54,964,288 | 1099.286 |
| L4_V8192 | nhwc / conv1_2 | 4 | c_n1h7w4k1_m1_db | 62,604,777 | 1252.096 |
| L4_V8192 | nhwc / conv2_2 | 4 | c_n1h4w7k1_m1_db | 49,846,491 | 996.930 |

## All completed kernel measurements

Excluded earlier results remain visible below and do not enter active progress or winners.

| Architecture | Layout | Layer | Kernel | Policy | Result | LMUL | Registers | Cycles | Kernel ms |
|---|---|---|---|---|---|---:|---:|---:|---:|
| L2_V1024 | nhwc | conv1_2 | c_n1h7w4k1_m1_db_r1s3 | active | PASS | 1 | 30 | 99,013,527 | 1980.271 |
| L2_V1024 | nhwc | conv1_2 | c_n1h7w4k1_m1_db_r3s1 | active | PASS | 1 | 30 | 110,389,298 | 2207.786 |
| L2_V1024 | nhwc | conv1_2 | c_n1h7w4k1_m1_db_r1s1 | active | PASS | 1 | 30 | 114,357,402 | 2287.148 |
| L2_V1024 | nhwc | conv2_2 | c_n1h3w4k1_m2_db_r1s3 | active | PASS | 2 | 28 | 85,162,926 | 1703.259 |
| L2_V1024 | nhwc | conv2_2 | c_n1h3w4k1_m2_db_r1s1 | active | PASS | 2 | 28 | 97,772,098 | 1955.442 |
| L2_V1024 | nhwc | conv2_2 | c_n1h3w4k1_m2_db_r3s1 | active | PASS | 2 | 28 | 97,851,676 | 1957.034 |
| L2_V1024 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r1s3 | active | PASS | 1 | 30 | 113,098,161 | 2261.963 |
| L2_V1024 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r1s1 | active | PASS | 1 | 30 | 129,823,397 | 2596.468 |
| L2_V1024 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r3s1 | active | PASS | 1 | 30 | 131,838,688 | 2636.774 |
| L2_V256 | nhwc | conv1_2 | c_n1h3w2k1_m4_db_r1s3 | active | PASS | 4 | 32 | 112,634,464 | 2252.689 |
| L2_V256 | nhwc | conv1_2 | c_n1h4w3k1_m2_db_r1s3 | active | PASS | 2 | 28 | 124,748,991 | 2494.980 |
| L2_V256 | nhwc | conv1_2 | c_n1h3w2k1_m4_db_r1s1 | active | PASS | 4 | 32 | 147,862,875 | 2957.258 |
| L2_V256 | nhwc | conv1_2 | c_n1h3w2k1_m4_db_r3s1 | active | PASS | 4 | 32 | 147,962,737 | 2959.255 |
| L2_V256 | nhwc | conv1_2 | c_n1h4w3k1_m2_db_r3s1 | active | PASS | 2 | 28 | 153,451,405 | 3069.028 |
| L2_V256 | nhwc | conv1_2 | c_n1h4w3k1_m2_db_r1s1 | active | PASS | 2 | 28 | 156,855,972 | 3137.119 |
| L2_V256 | nhwc | conv2_2 | c_n1h3w2k1_m4_db_r1s3 | active | PASS | 4 | 32 | 109,636,711 | 2192.734 |
| L2_V256 | nhwc | conv2_2 | c_n1h3w4k1_m2_db_r1s3 | active | PASS | 2 | 28 | 119,439,190 | 2388.784 |
| L2_V256 | nhwc | conv2_2 | c_n1h2w1k1_m8_db_r1s3 | active | PASS | 8 | 32 | 132,587,507 | 2651.750 |
| L2_V256 | nhwc | conv2_2 | c_n1h3w2k1_m4_db_r1s1 | active | PASS | 4 | 32 | 144,947,185 | 2898.944 |
| L2_V256 | nhwc | conv2_2 | c_n1h3w2k1_m4_db_r3s1 | active | PASS | 4 | 32 | 144,962,601 | 2899.252 |
| L2_V256 | nhwc | conv2_2 | c_n1h3w4k1_m2_db_r3s1 | active | PASS | 2 | 28 | 148,919,196 | 2978.384 |
| L2_V256 | nhwc | conv2_2 | c_n1h3w4k1_m2_db_r1s1 | active | PASS | 2 | 28 | 150,101,983 | 3002.040 |
| L2_V256 | nhwc | conv2_2 | c_n1h2w1k1_m8_db_r1s1 | active | PASS | 8 | 32 | 186,181,483 | 3723.630 |
| L2_V256 | nhwc | conv2_2 | c_n1h2w1k1_m8_db_r3s1 | active | PASS | 8 | 32 | 186,191,789 | 3723.836 |
| L2_V4096 | nhwc | conv1_2 | c_n1h7w4k1_m1_db_r1s3 | active | PASS | 1 | 30 | 99,021,074 | 1980.421 |
| L2_V4096 | nhwc | conv1_2 | c_n1h7w4k1_m1_db_r3s1 | active | PASS | 1 | 30 | 110,402,103 | 2208.042 |
| L2_V4096 | nhwc | conv1_2 | c_n1h7w4k1_m1_db_r1s1 | active | PASS | 1 | 30 | 114,346,306 | 2286.926 |
| L2_V4096 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r1s3 | active | PASS | 1 | 30 | 85,571,275 | 1711.426 |
| L2_V4096 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r1s1 | active | PASS | 1 | 30 | 93,898,988 | 1877.980 |
| L2_V4096 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r3s1 | active | PASS | 1 | 30 | 94,790,109 | 1895.802 |
| L4_V2048 | nhwc | conv1_2 | c_n1h5w6k1_m1_db_r1s3 | active | PASS | 1 | 32 | 65,153,712 | 1303.074 |
| L4_V2048 | nhwc | conv1_2 | c_n1h5w6k1_m1_db_r1s1 | active | PASS | 1 | 32 | 78,844,351 | 1576.887 |
| L4_V2048 | nhwc | conv1_2 | c_n1h5w6k1_m1_db_r3s1 | active | PASS | 1 | 32 | 78,985,015 | 1579.700 |
| L4_V2048 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r1s3 | active | PASS | 1 | 30 | 54,735,587 | 1094.712 |
| L4_V2048 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r1s1 | active | PASS | 1 | 30 | 62,397,925 | 1247.958 |
| L4_V2048 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r3s1 | active | PASS | 1 | 30 | 63,378,495 | 1267.570 |
| L4_V512 | nhwc | conv1_2 | c_n1h4w3k1_m2_db_r1s3 | active | PASS | 2 | 28 | 63,634,467 | 1272.689 |
| L4_V512 | nhwc | conv1_2 | c_n1h4w3k1_m2_db_r3s1 | active | PASS | 2 | 28 | 78,165,176 | 1563.304 |
| L4_V512 | nhwc | conv1_2 | c_n1h4w3k1_m2_db_r1s1 | active | PASS | 2 | 28 | 79,872,880 | 1597.458 |
| L4_V512 | nhwc | conv2_2 | c_n1h3w2k1_m4_db_r1s3 | active | PASS | 4 | 32 | 54,964,288 | 1099.286 |
| L4_V512 | nhwc | conv2_2 | c_n1h3w4k1_m2_db_r1s3 | active | PASS | 2 | 28 | 60,495,960 | 1209.919 |
| L4_V512 | nhwc | conv2_2 | c_n1h3w2k1_m4_db_r1s1 | active | PASS | 4 | 32 | 72,546,713 | 1450.934 |
| L4_V512 | nhwc | conv2_2 | c_n1h3w2k1_m4_db_r3s1 | active | PASS | 4 | 32 | 72,640,693 | 1452.814 |
| L4_V512 | nhwc | conv2_2 | c_n1h3w4k1_m2_db_r3s1 | active | PASS | 2 | 28 | 75,343,660 | 1506.873 |
| L4_V512 | nhwc | conv2_2 | c_n1h3w4k1_m2_db_r1s1 | active | PASS | 2 | 28 | 76,003,719 | 1520.074 |
| L4_V8192 | nhwc | conv1_2 | c_n1h7w4k1_m1_db | active | PASS | 1 | 30 | 62,604,777 | 1252.096 |
| L4_V8192 | nhwc | conv1_2 | c_n1h7w4k1_m1_db_r1s3 | active | PASS | 1 | 30 | 66,865,180 | 1337.304 |
| L4_V8192 | nhwc | conv1_2 | c_n1h7w4k1_m1_db_r3s1 | active | PASS | 1 | 30 | 80,107,611 | 1602.152 |
| L4_V8192 | nhwc | conv1_2 | c_n1h7w4k1_m1_db_r1s1 | active | PASS | 1 | 30 | 84,832,388 | 1696.648 |
| L4_V8192 | nhwc | conv2_2 | c_n1h4w7k1_m1_db | active | PASS | 1 | 30 | 49,846,491 | 996.930 |
| L4_V8192 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r1s3 | active | PASS | 1 | 30 | 54,729,483 | 1094.590 |
| L4_V8192 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r1s1 | active | PASS | 1 | 30 | 62,413,435 | 1248.269 |
| L4_V8192 | nhwc | conv2_2 | c_n1h4w7k1_m1_db_r3s1 | active | PASS | 1 | 30 | 63,365,614 | 1267.312 |

## Isolated timeouts and traps

These cases have no completed kernel timing; they are not numerical FAIL results.

| Architecture | Layout | Layer | Kernel | Policy | Result | Program limit, seconds |
|---|---|---|---|---|---|---:|
No isolated timeouts or traps recorded.


[All measured rows as CSV](../../../results/conv/fpga/dinput_nhwc_taps/measurements.csv). [Coverage and missing cases](coverage.json).
