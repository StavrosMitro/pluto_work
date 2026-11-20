# dInput batch-32 FPGA measurements: one kernel per run, 10 seconds

Updated: 2026-10-30T15:45:51+02:00. One dataset, FP32, 50 MHz.

Active coverage: 350 PASS, 0 numerical FAIL, 16 isolated timeouts/traps, 0 pending, of 366 active eligible executions.

Completed active attempts: **366 / 366**. The full measurement table retains **355 recorded kernel results**, including earlier excluded cases.


Execution policy: **skip LMUL 1** with architecture exceptions: **LMUL 1: L2_V1024, L4_V2048, L2_V4096**. (195 originally eligible cases). Earlier excluded results are retained: **5 PASS**, **0 FAIL**, **21 timeout/trap**. **169 unattempted excluded cases are skipped**, not failures.

Cycles cover the kernel call; preparation and correctness checking are excluded.
Only complete hash-verified doses contribute measured rows. The best observed
kernel can change until all measurements are collected.

## Progress by architecture

| Architecture | PASS | FAIL | Timeout / trap | Pending | Total |
|---|---:|---:|---:|---:|---:|
| L4_V512 | 48 | 0 | 0 | 0 | 48 |
| L2_V256 | 73 | 0 | 0 | 0 | 73 |
| L2_V1024 | 87 | 0 | 0 | 0 | 87 |
| L4_V2048 | 62 | 0 | 14 | 0 | 76 |
| L2_V4096 | 74 | 0 | 1 | 0 | 75 |
| L4_V8192 | 6 | 0 | 1 | 0 | 7 |

## Best observed kernel per architecture, layout and layer

This is a summary: each row shows one winner among the measured kernels,
not a single execution or the complete measurement list.

| Architecture | Layout / layer | Measured | Best observed kernel | Cycles | ms |
|---|---|---:|---|---:|---:|
| L2_V1024 | flat / conv1_2 | 8 | c_n1c4k1_m4_sl | 90,660,492 | 1813.210 |
| L2_V1024 | flat / conv2_2 | 9 | c_n1c4k1_m4_sl | 98,754,072 | 1975.081 |
| L2_V1024 | nchw / conv1_2 | 16 | c_n1c4h7k1_m1_sl | 89,321,890 | 1786.438 |
| L2_V1024 | nchw / conv2_2 | 15 | c_n1c7h4k1_m1_sl | 114,151,610 | 2283.032 |
| L2_V1024 | nhwc / conv1_2 | 17 | c_n1h7w4k1_m1_db | 93,104,216 | 1862.084 |
| L2_V1024 | nhwc / conv2_2 | 22 | c_n1h3w4k1_m2_db | 81,172,343 | 1623.447 |
| L2_V256 | flat / conv1_2 | 5 | c_n1c4k1_m4_sl | 113,459,688 | 2269.194 |
| L2_V256 | flat / conv2_2 | 6 | c_n1c4k1_m4_sl | 127,851,884 | 2557.038 |
| L2_V256 | nchw / conv1_2 | 15 | c_n1c4h1k1_m4_sl | 105,250,804 | 2105.016 |
| L2_V256 | nchw / conv2_2 | 11 | c_n1c4h3k1_m2_sl | 128,963,113 | 2579.262 |
| L2_V256 | nhwc / conv1_2 | 16 | c_n1h3w2k1_m4_db | 105,882,812 | 2117.656 |
| L2_V256 | nhwc / conv2_2 | 20 | c_n1h3w2k1_m4_db | 102,600,707 | 2052.014 |
| L2_V4096 | flat / conv1_2 | 7 | c_n1c4k1_m4_sl | 87,355,446 | 1747.109 |
| L2_V4096 | flat / conv2_2 | 8 | c_n1c4k1_m4_sl | 91,997,315 | 1839.946 |
| L2_V4096 | nchw / conv1_2 | 16 | c_n1c4h7k1_m1_sl | 89,322,986 | 1786.460 |
| L2_V4096 | nchw / conv2_2 | 15 | c_n1c7h4k1_m1_sl | 114,139,380 | 2282.788 |
| L2_V4096 | nhwc / conv1_2 | 17 | c_n1h7w4k1_m1_db | 93,095,882 | 1861.918 |
| L2_V4096 | nhwc / conv2_2 | 11 | c_n1h4w7k1_m1_db | 82,877,754 | 1657.555 |
| L4_V2048 | flat / conv1_2 | 8 | c_n1c4k1_m4_sl | 46,610,019 | 932.200 |
| L4_V2048 | flat / conv2_2 | 9 | c_n1c4k1_m4_sl | 54,039,579 | 1080.792 |
| L4_V2048 | nchw / conv1_2 | 16 | c_n1c4h7k1_m1_sl | 58,981,318 | 1179.626 |
| L4_V2048 | nchw / conv2_2 | 1 | c_n1c1h1k1_m1_sl | 321,804,868 | 6436.097 |
| L4_V2048 | nhwc / conv1_2 | 17 | c_n1h5w6k1_m1_db | 60,623,949 | 1212.479 |
| L4_V2048 | nhwc / conv2_2 | 11 | c_n1h4w7k1_m1_db | 49,838,236 | 996.765 |
| L4_V512 | flat / conv1_2 | 5 | c_n1c4k1_m4_sl | 57,841,812 | 1156.836 |
| L4_V512 | flat / conv2_2 | 6 | c_n1c4k1_m4_sl | 67,568,259 | 1351.365 |
| L4_V512 | nchw / conv1_2 | 10 | c_n1c4h3k1_m2_sl | 60,564,705 | 1211.294 |
| L4_V512 | nhwc / conv1_2 | 10 | c_n1h4w3k1_m2_db | 60,513,230 | 1210.265 |
| L4_V512 | nhwc / conv2_2 | 17 | c_n1h3w2k1_m4_db | 51,517,764 | 1030.355 |
| L4_V8192 | flat / conv1_2 | 4 | c_n1c4k1_m4_sl | 44,772,751 | 895.455 |
| L4_V8192 | flat / conv2_2 | 2 | c_n1c12k1_m2_sl | 47,431,033 | 948.621 |

## All completed kernel measurements

Excluded earlier results remain visible below and do not enter active progress or winners.

| Architecture | Layout | Layer | Kernel | Policy | Result | LMUL | Registers | Cycles | Kernel ms |
|---|---|---|---|---|---|---:|---:|---:|---:|
| L2_V1024 | flat | conv1_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 90,660,492 | 1813.210 |
| L2_V1024 | flat | conv1_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 95,043,424 | 1900.868 |
| L2_V1024 | flat | conv1_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 97,791,840 | 1955.837 |
| L2_V1024 | flat | conv1_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 115,511,040 | 2310.221 |
| L2_V1024 | flat | conv1_2 | c_n2c14k1_m1_sl | active | PASS | 1 | 32 | 118,471,153 | 2369.423 |
| L2_V1024 | flat | conv1_2 | c_n1c28k1_m1_sl | active | PASS | 1 | 32 | 128,522,129 | 2570.443 |
| L2_V1024 | flat | conv1_2 | c_n1c3k1_m8_ld | active | PASS | 8 | 32 | 139,391,656 | 2787.833 |
| L2_V1024 | flat | conv1_2 | c_n1c1k1_m1_sl | active | PASS | 1 | 5 | 245,619,248 | 4912.385 |
| L2_V1024 | flat | conv2_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 98,754,072 | 1975.081 |
| L2_V1024 | flat | conv2_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 101,933,071 | 2038.661 |
| L2_V1024 | flat | conv2_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 104,550,850 | 2091.017 |
| L2_V1024 | flat | conv2_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 105,827,264 | 2116.545 |
| L2_V1024 | flat | conv2_2 | c_n2c14k1_m1_sl | active | PASS | 1 | 32 | 123,458,234 | 2469.165 |
| L2_V1024 | flat | conv2_2 | c_n1c3k1_m8_ld | active | PASS | 8 | 32 | 150,422,049 | 3008.441 |
| L2_V1024 | flat | conv2_2 | c_n1c28k1_m1_sl | active | PASS | 1 | 32 | 150,950,119 | 3019.002 |
| L2_V1024 | flat | conv2_2 | c_n4c1k1_m4_sl | active | PASS | 4 | 32 | 159,595,546 | 3191.911 |
| L2_V1024 | flat | conv2_2 | c_n1c1k1_m1_sl | active | PASS | 1 | 5 | 267,434,067 | 5348.681 |
| L2_V1024 | nchw | conv1_2 | c_n1c4h7k1_m1_sl | active | PASS | 1 | 32 | 89,321,890 | 1786.438 |
| L2_V1024 | nchw | conv1_2 | c_n2c4h3k1_m1_sl | active | PASS | 1 | 28 | 90,157,003 | 1803.140 |
| L2_V1024 | nchw | conv1_2 | c_n1c5h5k1_m1_sl | active | PASS | 1 | 29 | 90,186,806 | 1803.736 |
| L2_V1024 | nchw | conv1_2 | c_n1c7h4k1_m1_sl | active | PASS | 1 | 32 | 91,927,123 | 1838.542 |
| L2_V1024 | nchw | conv1_2 | c_n2c3h4k1_m1_sl | active | PASS | 1 | 28 | 94,389,698 | 1887.794 |
| L2_V1024 | nchw | conv1_2 | c_n1c3h9k1_m1_sl | active | PASS | 1 | 31 | 95,510,415 | 1910.208 |
| L2_V1024 | nchw | conv1_2 | c_n1c9h3k1_m1_sl | active | PASS | 1 | 31 | 95,708,560 | 1914.171 |
| L2_V1024 | nchw | conv1_2 | c_n2c7h2k1_m1_sl | active | PASS | 1 | 32 | 96,742,087 | 1934.842 |
| L2_V1024 | nchw | conv1_2 | c_n2c2h7k1_m1_sl | active | PASS | 1 | 32 | 99,416,138 | 1988.323 |
| L2_V1024 | nchw | conv1_2 | c_n1c2h14k1_m1_sl | active | PASS | 1 | 32 | 99,694,418 | 1993.888 |
| L2_V1024 | nchw | conv1_2 | c_n1c14h2k1_m1_sl | active | PASS | 1 | 32 | 100,551,816 | 2011.036 |
| L2_V1024 | nchw | conv1_2 | c_n2c14h1k1_m1_sl | active | PASS | 1 | 32 | 111,731,725 | 2234.635 |
| L2_V1024 | nchw | conv1_2 | c_n1c28h1k1_m1_sl | active | PASS | 1 | 32 | 119,706,450 | 2394.129 |
| L2_V1024 | nchw | conv1_2 | c_n1c1h28k1_m1_sl | active | PASS | 1 | 32 | 120,472,615 | 2409.452 |
| L2_V1024 | nchw | conv1_2 | c_n2c1h14k1_m1_sl | active | PASS | 1 | 32 | 123,867,494 | 2477.350 |
| L2_V1024 | nchw | conv1_2 | c_n1c1h1k1_m1_sl | active | PASS | 1 | 5 | 229,316,255 | 4586.325 |
| L2_V1024 | nchw | conv2_2 | c_n1c7h4k1_m1_sl | active | PASS | 1 | 32 | 114,151,610 | 2283.032 |
| L2_V1024 | nchw | conv2_2 | c_n1c9h3k1_m1_sl | active | PASS | 1 | 31 | 118,529,687 | 2370.594 |
| L2_V1024 | nchw | conv2_2 | c_n2c7h2k1_m1_sl | active | PASS | 1 | 32 | 119,572,704 | 2391.454 |
| L2_V1024 | nchw | conv2_2 | c_n1c3h8k1_m1_sl | active | PASS | 1 | 28 | 119,927,408 | 2398.548 |
| L2_V1024 | nchw | conv2_2 | c_n1c5h5k1_m1_sl | active | PASS | 1 | 29 | 122,236,590 | 2444.732 |
| L2_V1024 | nchw | conv2_2 | c_n1c4h7k1_m1_sl | active | PASS | 1 | 32 | 122,279,511 | 2445.590 |
| L2_V1024 | nchw | conv2_2 | c_n2c4h3k1_m1_sl | active | PASS | 1 | 28 | 122,659,627 | 2453.193 |
| L2_V1024 | nchw | conv2_2 | c_n2c3h4k1_m1_sl | active | PASS | 1 | 28 | 126,673,823 | 2533.476 |
| L2_V1024 | nchw | conv2_2 | c_n2c2h7k1_m1_sl | active | PASS | 1 | 32 | 140,683,795 | 2813.676 |
| L2_V1024 | nchw | conv2_2 | c_n1c2h14k1_m1_sl | active | PASS | 1 | 32 | 141,054,654 | 2821.093 |
| L2_V1024 | nchw | conv2_2 | c_n1c14h2k1_m1_sl | active | PASS | 1 | 32 | 145,311,180 | 2906.224 |
| L2_V1024 | nchw | conv2_2 | c_n2c14h1k1_m1_sl | active | PASS | 1 | 32 | 163,202,592 | 3264.052 |
| L2_V1024 | nchw | conv2_2 | c_n2c1h14k1_m1_sl | active | PASS | 1 | 32 | 181,973,597 | 3639.472 |
| L2_V1024 | nchw | conv2_2 | c_n1c28h1k1_m1_sl | active | PASS | 1 | 32 | 237,424,608 | 4748.492 |
| L2_V1024 | nchw | conv2_2 | c_n1c1h1k1_m1_sl | active | PASS | 1 | 5 | 367,597,056 | 7351.941 |
| L2_V1024 | nhwc | conv1_2 | c_n1h7w4k1_m1_db | active | PASS | 1 | 30 | 93,104,216 | 1862.084 |
| L2_V1024 | nhwc | conv1_2 | c_n1h6w5k1_m1_db | active | PASS | 1 | 32 | 93,473,682 | 1869.474 |
| L2_V1024 | nhwc | conv1_2 | c_n1h5w6k1_m1_db | active | PASS | 1 | 32 | 93,523,911 | 1870.478 |
| L2_V1024 | nhwc | conv1_2 | c_n1h4w7k1_m1_db | active | PASS | 1 | 30 | 94,064,850 | 1881.297 |
| L2_V1024 | nhwc | conv1_2 | c_n1h3w10k1_m1_db | active | PASS | 1 | 32 | 94,931,836 | 1898.637 |
| L2_V1024 | nhwc | conv1_2 | c_n1h2w15k1_m1_db | active | PASS | 1 | 32 | 95,015,258 | 1900.305 |
| L2_V1024 | nhwc | conv1_2 | c_n1h10w3k1_m1_db | active | PASS | 1 | 32 | 102,089,747 | 2041.795 |
| L2_V1024 | nhwc | conv1_2 | c_n2h2w7k1_m1_db | active | PASS | 1 | 30 | 104,363,642 | 2087.273 |
| L2_V1024 | nhwc | conv1_2 | c_n1h15w2k1_m1_db | active | PASS | 1 | 32 | 105,047,681 | 2100.954 |
| L2_V1024 | nhwc | conv1_2 | c_n2h3w5k1_m1_db | active | PASS | 1 | 32 | 105,510,706 | 2110.214 |
| L2_V1024 | nhwc | conv1_2 | c_n2h5w3k1_m1_db | active | PASS | 1 | 32 | 109,773,023 | 2195.460 |
| L2_V1024 | nhwc | conv1_2 | c_n2h7w2k1_m1_db | active | PASS | 1 | 30 | 117,597,452 | 2351.949 |
| L2_V1024 | nhwc | conv1_2 | c_n1h1w30k1_m1_db | active | PASS | 1 | 32 | 123,848,233 | 2476.965 |
| L2_V1024 | nhwc | conv1_2 | c_n2h1w15k1_m1_db | active | PASS | 1 | 32 | 131,684,753 | 2633.695 |
| L2_V1024 | nhwc | conv1_2 | c_n2h15w1k1_m1_db | active | PASS | 1 | 32 | 164,167,673 | 3283.353 |
| L2_V1024 | nhwc | conv1_2 | c_n1h30w1k1_m1_db | active | PASS | 1 | 32 | 171,534,067 | 3430.681 |
| L2_V1024 | nhwc | conv1_2 | c_n1h1w1k1_m1_db | active | PASS | 1 | 3 | 240,872,675 | 4817.453 |
| L2_V1024 | nhwc | conv2_2 | c_n1h3w4k1_m2_db | active | PASS | 2 | 28 | 81,172,343 | 1623.447 |
| L2_V1024 | nhwc | conv2_2 | c_n1h4w3k1_m2_db | active | PASS | 2 | 28 | 81,445,256 | 1628.905 |
| L2_V1024 | nhwc | conv2_2 | c_n2h2w3k1_m2_db | active | PASS | 2 | 28 | 83,067,610 | 1661.352 |
| L2_V1024 | nhwc | conv2_2 | c_n2h3w2k1_m2_db | active | PASS | 2 | 28 | 83,107,147 | 1662.143 |
| L2_V1024 | nhwc | conv2_2 | c_n1h2w7k1_m2_db | active | PASS | 2 | 32 | 85,837,879 | 1716.758 |
| L2_V1024 | nhwc | conv2_2 | c_n1h7w2k1_m2_db | active | PASS | 2 | 32 | 86,849,811 | 1736.996 |
| L2_V1024 | nhwc | conv2_2 | c_n2h1w7k1_m2_db | active | PASS | 2 | 32 | 91,331,105 | 1826.622 |
| L2_V1024 | nhwc | conv2_2 | c_n1h1w14k1_m2_db | active | PASS | 2 | 32 | 96,820,058 | 1936.401 |
| L2_V1024 | nhwc | conv2_2 | c_n2h7w1k1_m2_db | active | PASS | 2 | 32 | 97,548,201 | 1950.964 |
| L2_V1024 | nhwc | conv2_2 | c_n4h1w3k1_m2_db | active | PASS | 2 | 28 | 97,860,593 | 1957.212 |
| L2_V1024 | nhwc | conv2_2 | c_n1h14w1k1_m2_db | active | PASS | 2 | 32 | 100,956,811 | 2019.136 |
| L2_V1024 | nhwc | conv2_2 | c_n1h4w7k1_m1_db | active | PASS | 1 | 30 | 101,746,023 | 2034.920 |
| L2_V1024 | nhwc | conv2_2 | c_n1h7w4k1_m1_db | active | PASS | 1 | 30 | 107,613,809 | 2152.276 |
| L2_V1024 | nhwc | conv2_2 | c_n1h2w15k1_m1_db | active | PASS | 1 | 32 | 110,505,253 | 2210.105 |
| L2_V1024 | nhwc | conv2_2 | c_n2h2w7k1_m1_db | active | PASS | 1 | 30 | 118,158,658 | 2363.173 |
| L2_V1024 | nhwc | conv2_2 | c_n2h3w5k1_m1_db | active | PASS | 1 | 32 | 118,500,613 | 2370.012 |
| L2_V1024 | nhwc | conv2_2 | c_n2h5w3k1_m1_db | active | PASS | 1 | 32 | 130,261,421 | 2605.228 |
| L2_V1024 | nhwc | conv2_2 | c_n2h1w15k1_m1_db | active | PASS | 1 | 32 | 141,797,651 | 2835.953 |
| L2_V1024 | nhwc | conv2_2 | c_n1h15w2k1_m1_db | active | PASS | 1 | 32 | 148,406,186 | 2968.124 |
| L2_V1024 | nhwc | conv2_2 | c_n2h7w2k1_m1_db | active | PASS | 1 | 30 | 151,474,120 | 3029.482 |
| L2_V1024 | nhwc | conv2_2 | c_n2h15w1k1_m1_db | active | PASS | 1 | 32 | 212,104,223 | 4242.084 |
| L2_V1024 | nhwc | conv2_2 | c_n1h1w1k1_m1_db | active | PASS | 1 | 3 | 237,703,453 | 4754.069 |
| L2_V256 | flat | conv1_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 113,459,688 | 2269.194 |
| L2_V256 | flat | conv1_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 137,268,000 | 2745.360 |
| L2_V256 | flat | conv1_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 160,978,136 | 3219.563 |
| L2_V256 | flat | conv1_2 | c_n1c3k1_m8_ld | active | PASS | 8 | 32 | 178,969,751 | 3579.395 |
| L2_V256 | flat | conv1_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 216,547,873 | 4330.957 |
| L2_V256 | flat | conv2_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 127,851,884 | 2557.038 |
| L2_V256 | flat | conv2_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 144,688,139 | 2893.763 |
| L2_V256 | flat | conv2_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 172,669,010 | 3453.380 |
| L2_V256 | flat | conv2_2 | c_n1c3k1_m8_ld | active | PASS | 8 | 32 | 186,763,792 | 3735.276 |
| L2_V256 | flat | conv2_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 191,262,309 | 3825.246 |
| L2_V256 | flat | conv2_2 | c_n4c1k1_m4_sl | active | PASS | 4 | 32 | 239,351,832 | 4787.037 |
| L2_V256 | nchw | conv1_2 | c_n1c4h1k1_m4_sl | active | PASS | 4 | 32 | 105,250,804 | 2105.016 |
| L2_V256 | nchw | conv1_2 | c_n1c2h2k1_m4_sl | active | PASS | 4 | 32 | 110,224,644 | 2204.493 |
| L2_V256 | nchw | conv1_2 | c_n1c4h3k1_m2_sl | active | PASS | 2 | 32 | 123,667,751 | 2473.355 |
| L2_V256 | nchw | conv1_2 | c_n1c6h2k1_m2_sl | active | PASS | 2 | 32 | 128,725,559 | 2574.511 |
| L2_V256 | nchw | conv1_2 | c_n2c2h1k1_m4_sl | active | PASS | 4 | 32 | 129,562,251 | 2591.245 |
| L2_V256 | nchw | conv1_2 | c_n1c1h4k1_m4_sl | active | PASS | 4 | 32 | 129,562,840 | 2591.257 |
| L2_V256 | nchw | conv1_2 | c_n1c3h4k1_m2_sl | active | PASS | 2 | 32 | 130,570,085 | 2611.402 |
| L2_V256 | nchw | conv1_2 | c_n1c2h6k1_m2_sl | active | PASS | 2 | 32 | 139,703,946 | 2794.079 |
| L2_V256 | nchw | conv1_2 | c_n2c3h2k1_m2_sl | active | PASS | 2 | 32 | 141,159,142 | 2823.183 |
| L2_V256 | nchw | conv1_2 | c_n2c2h3k1_m2_sl | active | PASS | 2 | 32 | 147,136,982 | 2942.740 |
| L2_V256 | nchw | conv1_2 | c_n2c6h1k1_m2_sl | active | PASS | 2 | 32 | 149,650,922 | 2993.018 |
| L2_V256 | nchw | conv1_2 | c_n2c1h2k1_m4_sl | active | PASS | 4 | 32 | 154,394,088 | 3087.882 |
| L2_V256 | nchw | conv1_2 | c_n2c1h6k1_m2_sl | active | PASS | 2 | 32 | 189,228,833 | 3784.577 |
| L2_V256 | nchw | conv1_2 | c_n1c12h1k1_m2_sl | active | PASS | 2 | 32 | 202,564,008 | 4051.280 |
| L2_V256 | nchw | conv1_2 | c_n1c1h12k1_m2_sl | active | PASS | 2 | 32 | 217,100,187 | 4342.004 |
| L2_V256 | nchw | conv2_2 | c_n1c4h3k1_m2_sl | active | PASS | 2 | 32 | 128,963,113 | 2579.262 |
| L2_V256 | nchw | conv2_2 | c_n1c3h4k1_m2_sl | active | PASS | 2 | 32 | 129,423,516 | 2588.470 |
| L2_V256 | nchw | conv2_2 | c_n1c6h2k1_m2_sl | active | PASS | 2 | 32 | 135,341,403 | 2706.828 |
| L2_V256 | nchw | conv2_2 | c_n2c3h2k1_m2_sl | active | PASS | 2 | 32 | 137,486,627 | 2749.733 |
| L2_V256 | nchw | conv2_2 | c_n2c2h3k1_m2_sl | active | PASS | 2 | 32 | 146,934,988 | 2938.700 |
| L2_V256 | nchw | conv2_2 | c_n2c6h1k1_m2_sl | active | PASS | 2 | 32 | 154,144,638 | 3082.893 |
| L2_V256 | nchw | conv2_2 | c_n1c2h6k1_m2_sl | active | PASS | 2 | 32 | 159,987,797 | 3199.756 |
| L2_V256 | nchw | conv2_2 | c_n4c3h1k1_m2_sl | active | PASS | 2 | 32 | 167,819,219 | 3356.384 |
| L2_V256 | nchw | conv2_2 | c_n1c12h1k1_m2_sl | active | PASS | 2 | 32 | 168,778,061 | 3375.561 |
| L2_V256 | nchw | conv2_2 | c_n2c1h5k1_m2_sl | active | PASS | 2 | 28 | 190,644,868 | 3812.897 |
| L2_V256 | nchw | conv2_2 | c_n1c1h12k1_m2_sl | active | PASS | 2 | 32 | 212,031,768 | 4240.635 |
| L2_V256 | nhwc | conv1_2 | c_n1h3w2k1_m4_db | active | PASS | 4 | 32 | 105,882,812 | 2117.656 |
| L2_V256 | nhwc | conv1_2 | c_n1h2w3k1_m4_db | active | PASS | 4 | 32 | 105,962,638 | 2119.253 |
| L2_V256 | nhwc | conv1_2 | c_n1h6w1k1_m4_db | active | PASS | 4 | 32 | 114,158,512 | 2283.170 |
| L2_V256 | nhwc | conv1_2 | c_n1h1w6k1_m4_db | active | PASS | 4 | 32 | 114,357,504 | 2287.150 |
| L2_V256 | nhwc | conv1_2 | c_n2h3w1k1_m4_db | active | PASS | 4 | 32 | 114,552,627 | 2291.053 |
| L2_V256 | nhwc | conv1_2 | c_n2h1w3k1_m4_db | active | PASS | 4 | 32 | 115,073,764 | 2301.475 |
| L2_V256 | nhwc | conv1_2 | c_n1h4w3k1_m2_db | active | PASS | 2 | 28 | 119,140,268 | 2382.805 |
| L2_V256 | nhwc | conv1_2 | c_n1h3w4k1_m2_db | active | PASS | 2 | 28 | 120,135,136 | 2402.703 |
| L2_V256 | nhwc | conv1_2 | c_n2h3w2k1_m2_db | active | PASS | 2 | 28 | 126,959,330 | 2539.187 |
| L2_V256 | nhwc | conv1_2 | c_n1h2w7k1_m2_db | active | PASS | 2 | 32 | 131,391,363 | 2627.827 |
| L2_V256 | nhwc | conv1_2 | c_n1h7w2k1_m2_db | active | PASS | 2 | 32 | 131,529,256 | 2630.585 |
| L2_V256 | nhwc | conv1_2 | c_n2h2w3k1_m2_db | active | PASS | 2 | 28 | 133,761,815 | 2675.236 |
| L2_V256 | nhwc | conv1_2 | c_n1h1w14k1_m2_db | active | PASS | 2 | 32 | 153,636,641 | 3072.733 |
| L2_V256 | nhwc | conv1_2 | c_n2h1w7k1_m2_db | active | PASS | 2 | 32 | 164,490,021 | 3289.800 |
| L2_V256 | nhwc | conv1_2 | c_n1h14w1k1_m2_db | active | PASS | 2 | 32 | 168,501,388 | 3370.028 |
| L2_V256 | nhwc | conv1_2 | c_n2h7w1k1_m2_db | active | PASS | 2 | 32 | 174,475,601 | 3489.512 |
| L2_V256 | nhwc | conv2_2 | c_n1h3w2k1_m4_db | active | PASS | 4 | 32 | 102,600,707 | 2052.014 |
| L2_V256 | nhwc | conv2_2 | c_n1h2w3k1_m4_db | active | PASS | 4 | 32 | 102,856,139 | 2057.123 |
| L2_V256 | nhwc | conv2_2 | c_n2h1w3k1_m4_db | active | PASS | 4 | 32 | 110,668,327 | 2213.367 |
| L2_V256 | nhwc | conv2_2 | c_n1h2w1k1_m8_db | active | PASS | 8 | 32 | 113,508,716 | 2270.174 |
| L2_V256 | nhwc | conv2_2 | c_n1h1w2k1_m8_db | active | PASS | 8 | 32 | 114,299,429 | 2285.989 |
| L2_V256 | nhwc | conv2_2 | c_n2h3w1k1_m4_db | active | PASS | 4 | 32 | 114,305,068 | 2286.101 |
| L2_V256 | nhwc | conv2_2 | c_n1h3w4k1_m2_db | active | PASS | 2 | 28 | 116,119,478 | 2322.390 |
| L2_V256 | nhwc | conv2_2 | c_n1h4w3k1_m2_db | active | PASS | 2 | 28 | 120,930,098 | 2418.602 |
| L2_V256 | nhwc | conv2_2 | c_n2h1w1k1_m8_db | active | PASS | 8 | 32 | 121,544,786 | 2430.896 |
| L2_V256 | nhwc | conv2_2 | c_n1h2w7k1_m2_db | active | PASS | 2 | 32 | 135,429,557 | 2708.591 |
| L2_V256 | nhwc | conv2_2 | c_n1h1w6k1_m4_db | active | PASS | 4 | 32 | 136,212,414 | 2724.248 |
| L2_V256 | nhwc | conv2_2 | c_n1h6w1k1_m4_db | active | PASS | 4 | 32 | 136,371,848 | 2727.437 |
| L2_V256 | nhwc | conv2_2 | c_n1h7w2k1_m2_db | active | PASS | 2 | 32 | 145,173,609 | 2903.472 |
| L2_V256 | nhwc | conv2_2 | c_n2h2w3k1_m2_db | active | PASS | 2 | 28 | 149,844,597 | 2996.892 |
| L2_V256 | nhwc | conv2_2 | c_n2h3w2k1_m2_db | active | PASS | 2 | 28 | 154,747,602 | 3094.952 |
| L2_V256 | nhwc | conv2_2 | c_n1h1w14k1_m2_db | active | PASS | 2 | 32 | 200,516,263 | 4010.325 |
| L2_V256 | nhwc | conv2_2 | c_n2h1w7k1_m2_db | active | PASS | 2 | 32 | 209,906,386 | 4198.128 |
| L2_V256 | nhwc | conv2_2 | c_n1h14w1k1_m2_db | active | PASS | 2 | 32 | 236,444,089 | 4728.882 |
| L2_V256 | nhwc | conv2_2 | c_n2h7w1k1_m2_db | active | PASS | 2 | 32 | 256,047,777 | 5120.956 |
| L2_V256 | nhwc | conv2_2 | c_n4h1w3k1_m2_db | active | PASS | 2 | 28 | 273,034,357 | 5460.687 |
| L2_V4096 | flat | conv1_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 87,355,446 | 1747.109 |
| L2_V4096 | flat | conv1_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 88,063,859 | 1761.277 |
| L2_V4096 | flat | conv1_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 90,432,629 | 1808.653 |
| L2_V4096 | flat | conv1_2 | c_n2c14k1_m1_sl | active | PASS | 1 | 32 | 92,501,916 | 1850.038 |
| L2_V4096 | flat | conv1_2 | c_n1c28k1_m1_sl | active | PASS | 1 | 32 | 94,072,980 | 1881.460 |
| L2_V4096 | flat | conv1_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 98,939,060 | 1978.781 |
| L2_V4096 | flat | conv1_2 | c_n1c1k1_m1_sl | active | PASS | 1 | 5 | 157,282,907 | 3145.658 |
| L2_V4096 | flat | conv2_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 91,997,315 | 1839.946 |
| L2_V4096 | flat | conv2_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 94,751,558 | 1895.031 |
| L2_V4096 | flat | conv2_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 95,063,387 | 1901.268 |
| L2_V4096 | flat | conv2_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 95,849,243 | 1916.985 |
| L2_V4096 | flat | conv2_2 | c_n2c14k1_m1_sl | active | PASS | 1 | 32 | 99,140,411 | 1982.808 |
| L2_V4096 | flat | conv2_2 | c_n1c28k1_m1_sl | active | PASS | 1 | 32 | 103,950,481 | 2079.010 |
| L2_V4096 | flat | conv2_2 | c_n4c1k1_m4_sl | active | PASS | 4 | 32 | 134,585,143 | 2691.703 |
| L2_V4096 | flat | conv2_2 | c_n1c1k1_m1_sl | active | PASS | 1 | 5 | 174,979,316 | 3499.586 |
| L2_V4096 | nchw | conv1_2 | c_n1c4h7k1_m1_sl | active | PASS | 1 | 32 | 89,322,986 | 1786.460 |
| L2_V4096 | nchw | conv1_2 | c_n2c4h3k1_m1_sl | active | PASS | 1 | 28 | 90,157,653 | 1803.153 |
| L2_V4096 | nchw | conv1_2 | c_n1c5h5k1_m1_sl | active | PASS | 1 | 29 | 90,179,051 | 1803.581 |
| L2_V4096 | nchw | conv1_2 | c_n1c7h4k1_m1_sl | active | PASS | 1 | 32 | 91,917,430 | 1838.349 |
| L2_V4096 | nchw | conv1_2 | c_n2c3h4k1_m1_sl | active | PASS | 1 | 28 | 94,391,115 | 1887.822 |
| L2_V4096 | nchw | conv1_2 | c_n1c3h9k1_m1_sl | active | PASS | 1 | 31 | 95,518,414 | 1910.368 |
| L2_V4096 | nchw | conv1_2 | c_n1c9h3k1_m1_sl | active | PASS | 1 | 31 | 95,738,043 | 1914.761 |
| L2_V4096 | nchw | conv1_2 | c_n2c7h2k1_m1_sl | active | PASS | 1 | 32 | 96,724,581 | 1934.492 |
| L2_V4096 | nchw | conv1_2 | c_n2c2h7k1_m1_sl | active | PASS | 1 | 32 | 99,417,310 | 1988.346 |
| L2_V4096 | nchw | conv1_2 | c_n1c2h14k1_m1_sl | active | PASS | 1 | 32 | 99,701,552 | 1994.031 |
| L2_V4096 | nchw | conv1_2 | c_n1c14h2k1_m1_sl | active | PASS | 1 | 32 | 100,554,939 | 2011.099 |
| L2_V4096 | nchw | conv1_2 | c_n2c14h1k1_m1_sl | active | PASS | 1 | 32 | 111,733,319 | 2234.666 |
| L2_V4096 | nchw | conv1_2 | c_n1c28h1k1_m1_sl | active | PASS | 1 | 32 | 119,712,018 | 2394.240 |
| L2_V4096 | nchw | conv1_2 | c_n1c1h28k1_m1_sl | active | PASS | 1 | 32 | 120,474,754 | 2409.495 |
| L2_V4096 | nchw | conv1_2 | c_n2c1h14k1_m1_sl | active | PASS | 1 | 32 | 123,872,994 | 2477.460 |
| L2_V4096 | nchw | conv1_2 | c_n1c1h1k1_m1_sl | active | PASS | 1 | 5 | 229,304,480 | 4586.090 |
| L2_V4096 | nchw | conv2_2 | c_n1c7h4k1_m1_sl | active | PASS | 1 | 32 | 114,139,380 | 2282.788 |
| L2_V4096 | nchw | conv2_2 | c_n1c9h3k1_m1_sl | active | PASS | 1 | 31 | 118,521,293 | 2370.426 |
| L2_V4096 | nchw | conv2_2 | c_n2c7h2k1_m1_sl | active | PASS | 1 | 32 | 119,609,085 | 2392.182 |
| L2_V4096 | nchw | conv2_2 | c_n1c3h8k1_m1_sl | active | PASS | 1 | 28 | 119,946,776 | 2398.936 |
| L2_V4096 | nchw | conv2_2 | c_n1c5h5k1_m1_sl | active | PASS | 1 | 29 | 122,248,181 | 2444.964 |
| L2_V4096 | nchw | conv2_2 | c_n1c4h7k1_m1_sl | active | PASS | 1 | 32 | 122,282,426 | 2445.649 |
| L2_V4096 | nchw | conv2_2 | c_n2c4h3k1_m1_sl | active | PASS | 1 | 28 | 122,647,402 | 2452.948 |
| L2_V4096 | nchw | conv2_2 | c_n2c3h4k1_m1_sl | active | PASS | 1 | 28 | 126,715,515 | 2534.310 |
| L2_V4096 | nchw | conv2_2 | c_n2c2h7k1_m1_sl | active | PASS | 1 | 32 | 140,660,054 | 2813.201 |
| L2_V4096 | nchw | conv2_2 | c_n1c2h14k1_m1_sl | active | PASS | 1 | 32 | 141,030,056 | 2820.601 |
| L2_V4096 | nchw | conv2_2 | c_n1c14h2k1_m1_sl | active | PASS | 1 | 32 | 145,307,700 | 2906.154 |
| L2_V4096 | nchw | conv2_2 | c_n2c14h1k1_m1_sl | active | PASS | 1 | 32 | 163,253,559 | 3265.071 |
| L2_V4096 | nchw | conv2_2 | c_n2c1h14k1_m1_sl | active | PASS | 1 | 32 | 181,975,616 | 3639.512 |
| L2_V4096 | nchw | conv2_2 | c_n1c28h1k1_m1_sl | active | PASS | 1 | 32 | 237,401,726 | 4748.035 |
| L2_V4096 | nchw | conv2_2 | c_n1c1h1k1_m1_sl | active | PASS | 1 | 5 | 367,647,481 | 7352.950 |
| L2_V4096 | nhwc | conv1_2 | c_n1h7w4k1_m1_db | active | PASS | 1 | 30 | 93,095,882 | 1861.918 |
| L2_V4096 | nhwc | conv1_2 | c_n1h6w5k1_m1_db | active | PASS | 1 | 32 | 93,481,740 | 1869.635 |
| L2_V4096 | nhwc | conv1_2 | c_n1h5w6k1_m1_db | active | PASS | 1 | 32 | 93,518,615 | 1870.372 |
| L2_V4096 | nhwc | conv1_2 | c_n1h4w7k1_m1_db | active | PASS | 1 | 30 | 94,035,050 | 1880.701 |
| L2_V4096 | nhwc | conv1_2 | c_n1h3w10k1_m1_db | active | PASS | 1 | 32 | 94,934,225 | 1898.685 |
| L2_V4096 | nhwc | conv1_2 | c_n1h2w15k1_m1_db | active | PASS | 1 | 32 | 95,016,341 | 1900.327 |
| L2_V4096 | nhwc | conv1_2 | c_n1h10w3k1_m1_db | active | PASS | 1 | 32 | 102,081,968 | 2041.639 |
| L2_V4096 | nhwc | conv1_2 | c_n2h2w7k1_m1_db | active | PASS | 1 | 30 | 104,388,079 | 2087.762 |
| L2_V4096 | nhwc | conv1_2 | c_n1h15w2k1_m1_db | active | PASS | 1 | 32 | 105,042,657 | 2100.853 |
| L2_V4096 | nhwc | conv1_2 | c_n2h3w5k1_m1_db | active | PASS | 1 | 32 | 105,510,731 | 2110.215 |
| L2_V4096 | nhwc | conv1_2 | c_n2h5w3k1_m1_db | active | PASS | 1 | 32 | 109,777,769 | 2195.555 |
| L2_V4096 | nhwc | conv1_2 | c_n2h7w2k1_m1_db | active | PASS | 1 | 30 | 117,600,978 | 2352.020 |
| L2_V4096 | nhwc | conv1_2 | c_n1h1w30k1_m1_db | active | PASS | 1 | 32 | 123,843,980 | 2476.880 |
| L2_V4096 | nhwc | conv1_2 | c_n2h1w15k1_m1_db | active | PASS | 1 | 32 | 131,694,121 | 2633.882 |
| L2_V4096 | nhwc | conv1_2 | c_n2h15w1k1_m1_db | active | PASS | 1 | 32 | 164,159,859 | 3283.197 |
| L2_V4096 | nhwc | conv1_2 | c_n1h30w1k1_m1_db | active | PASS | 1 | 32 | 171,517,535 | 3430.351 |
| L2_V4096 | nhwc | conv1_2 | c_n1h1w1k1_m1_db | active | PASS | 1 | 3 | 240,933,222 | 4818.664 |
| L2_V4096 | nhwc | conv2_2 | c_n1h4w7k1_m1_db | active | PASS | 1 | 30 | 82,877,754 | 1657.555 |
| L2_V4096 | nhwc | conv2_2 | c_n1h7w4k1_m1_db | active | PASS | 1 | 30 | 83,821,930 | 1676.439 |
| L2_V4096 | nhwc | conv2_2 | c_n1h2w15k1_m1_db | active | PASS | 1 | 32 | 85,727,572 | 1714.551 |
| L2_V4096 | nhwc | conv2_2 | c_n2h3w5k1_m1_db | active | PASS | 1 | 32 | 86,049,913 | 1720.998 |
| L2_V4096 | nhwc | conv2_2 | c_n2h2w7k1_m1_db | active | PASS | 1 | 30 | 86,420,777 | 1728.416 |
| L2_V4096 | nhwc | conv2_2 | c_n2h5w3k1_m1_db | active | PASS | 1 | 32 | 89,174,242 | 1783.485 |
| L2_V4096 | nhwc | conv2_2 | c_n1h15w2k1_m1_db | active | PASS | 1 | 32 | 91,498,227 | 1829.965 |
| L2_V4096 | nhwc | conv2_2 | c_n2h7w2k1_m1_db | active | PASS | 1 | 30 | 94,862,243 | 1897.245 |
| L2_V4096 | nhwc | conv2_2 | c_n2h1w15k1_m1_db | active | PASS | 1 | 32 | 97,348,939 | 1946.979 |
| L2_V4096 | nhwc | conv2_2 | c_n2h15w1k1_m1_db | active | PASS | 1 | 32 | 115,799,265 | 2315.985 |
| L2_V4096 | nhwc | conv2_2 | c_n1h1w1k1_m1_db | active | PASS | 1 | 3 | 176,476,955 | 3529.539 |
| L4_V2048 | flat | conv1_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 46,610,019 | 932.200 |
| L4_V2048 | flat | conv1_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 48,606,712 | 972.134 |
| L4_V2048 | flat | conv1_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 50,387,919 | 1007.758 |
| L4_V2048 | flat | conv1_2 | c_n2c14k1_m1_sl | active | PASS | 1 | 32 | 59,411,521 | 1188.230 |
| L4_V2048 | flat | conv1_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 59,679,980 | 1193.600 |
| L4_V2048 | flat | conv1_2 | c_n1c28k1_m1_sl | active | PASS | 1 | 32 | 64,116,789 | 1282.336 |
| L4_V2048 | flat | conv1_2 | c_n1c3k1_m8_ld | active | PASS | 8 | 32 | 76,292,540 | 1525.851 |
| L4_V2048 | flat | conv1_2 | c_n1c1k1_m1_sl | active | PASS | 1 | 5 | 128,269,931 | 2565.399 |
| L4_V2048 | flat | conv2_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 54,039,579 | 1080.792 |
| L4_V2048 | flat | conv2_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 54,416,423 | 1088.328 |
| L4_V2048 | flat | conv2_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 55,484,438 | 1109.689 |
| L4_V2048 | flat | conv2_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 57,917,960 | 1158.359 |
| L4_V2048 | flat | conv2_2 | c_n2c14k1_m1_sl | active | PASS | 1 | 32 | 64,643,620 | 1292.872 |
| L4_V2048 | flat | conv2_2 | c_n1c28k1_m1_sl | active | PASS | 1 | 32 | 79,471,721 | 1589.434 |
| L4_V2048 | flat | conv2_2 | c_n1c3k1_m8_ld | active | PASS | 8 | 32 | 80,279,664 | 1605.593 |
| L4_V2048 | flat | conv2_2 | c_n4c1k1_m4_sl | active | PASS | 4 | 32 | 92,148,642 | 1842.973 |
| L4_V2048 | flat | conv2_2 | c_n1c1k1_m1_sl | active | PASS | 1 | 5 | 145,183,419 | 2903.668 |
| L4_V2048 | nchw | conv1_2 | c_n1c4h7k1_m1_sl | active | PASS | 1 | 32 | 58,981,318 | 1179.626 |
| L4_V2048 | nchw | conv1_2 | c_n1c5h5k1_m1_sl | active | PASS | 1 | 29 | 59,305,175 | 1186.103 |
| L4_V2048 | nchw | conv1_2 | c_n2c4h3k1_m1_sl | active | PASS | 1 | 28 | 59,833,788 | 1196.676 |
| L4_V2048 | nchw | conv1_2 | c_n1c7h4k1_m1_sl | active | PASS | 1 | 32 | 60,451,025 | 1209.021 |
| L4_V2048 | nchw | conv1_2 | c_n1c9h3k1_m1_sl | active | PASS | 1 | 31 | 64,111,936 | 1282.239 |
| L4_V2048 | nchw | conv1_2 | c_n2c3h4k1_m1_sl | active | PASS | 1 | 28 | 64,255,086 | 1285.102 |
| L4_V2048 | nchw | conv1_2 | c_n2c7h2k1_m1_sl | active | PASS | 1 | 32 | 65,222,942 | 1304.459 |
| L4_V2048 | nchw | conv1_2 | c_n1c3h9k1_m1_sl | active | PASS | 1 | 31 | 65,700,357 | 1314.007 |
| L4_V2048 | nchw | conv1_2 | c_n2c2h7k1_m1_sl | active | PASS | 1 | 32 | 69,081,671 | 1381.633 |
| L4_V2048 | nchw | conv1_2 | c_n1c2h14k1_m1_sl | active | PASS | 1 | 32 | 69,558,165 | 1391.163 |
| L4_V2048 | nchw | conv1_2 | c_n1c14h2k1_m1_sl | active | PASS | 1 | 32 | 69,809,571 | 1396.191 |
| L4_V2048 | nchw | conv1_2 | c_n2c14h1k1_m1_sl | active | PASS | 1 | 32 | 79,927,301 | 1598.546 |
| L4_V2048 | nchw | conv1_2 | c_n1c1h28k1_m1_sl | active | PASS | 1 | 32 | 89,753,358 | 1795.067 |
| L4_V2048 | nchw | conv1_2 | c_n1c28h1k1_m1_sl | active | PASS | 1 | 32 | 91,215,582 | 1824.312 |
| L4_V2048 | nchw | conv1_2 | c_n2c1h14k1_m1_sl | active | PASS | 1 | 32 | 91,504,992 | 1830.100 |
| L4_V2048 | nchw | conv1_2 | c_n1c1h1k1_m1_sl | active | PASS | 1 | 5 | 180,336,919 | 3606.738 |
| L4_V2048 | nchw | conv2_2 | c_n1c1h1k1_m1_sl | active | PASS | 1 | 5 | 321,804,868 | 6436.097 |
| L4_V2048 | nhwc | conv1_2 | c_n1h5w6k1_m1_db | active | PASS | 1 | 32 | 60,623,949 | 1212.479 |
| L4_V2048 | nhwc | conv1_2 | c_n1h6w5k1_m1_db | active | PASS | 1 | 32 | 61,518,990 | 1230.380 |
| L4_V2048 | nhwc | conv1_2 | c_n1h4w7k1_m1_db | active | PASS | 1 | 30 | 62,346,176 | 1246.924 |
| L4_V2048 | nhwc | conv1_2 | c_n1h7w4k1_m1_db | active | PASS | 1 | 30 | 62,602,555 | 1252.051 |
| L4_V2048 | nhwc | conv1_2 | c_n1h3w10k1_m1_db | active | PASS | 1 | 32 | 63,123,415 | 1262.468 |
| L4_V2048 | nhwc | conv1_2 | c_n1h2w15k1_m1_db | active | PASS | 1 | 32 | 64,019,743 | 1280.395 |
| L4_V2048 | nhwc | conv1_2 | c_n1h10w3k1_m1_db | active | PASS | 1 | 32 | 77,583,234 | 1551.665 |
| L4_V2048 | nhwc | conv1_2 | c_n2h2w7k1_m1_db | active | PASS | 1 | 30 | 79,102,665 | 1582.053 |
| L4_V2048 | nhwc | conv1_2 | c_n2h3w5k1_m1_db | active | PASS | 1 | 32 | 81,085,445 | 1621.709 |
| L4_V2048 | nhwc | conv1_2 | c_n1h15w2k1_m1_db | active | PASS | 1 | 32 | 84,507,508 | 1690.150 |
| L4_V2048 | nhwc | conv1_2 | c_n2h5w3k1_m1_db | active | PASS | 1 | 32 | 86,244,908 | 1724.898 |
| L4_V2048 | nhwc | conv1_2 | c_n1h1w30k1_m1_db | active | PASS | 1 | 32 | 94,728,217 | 1894.564 |
| L4_V2048 | nhwc | conv1_2 | c_n2h7w2k1_m1_db | active | PASS | 1 | 30 | 96,276,077 | 1925.522 |
| L4_V2048 | nhwc | conv1_2 | c_n2h1w15k1_m1_db | active | PASS | 1 | 32 | 104,991,193 | 2099.824 |
| L4_V2048 | nhwc | conv1_2 | c_n2h15w1k1_m1_db | active | PASS | 1 | 32 | 145,682,858 | 2913.657 |
| L4_V2048 | nhwc | conv1_2 | c_n1h30w1k1_m1_db | active | PASS | 1 | 32 | 153,416,331 | 3068.327 |
| L4_V2048 | nhwc | conv1_2 | c_n1h1w1k1_m1_db | active | PASS | 1 | 3 | 187,697,738 | 3753.955 |
| L4_V2048 | nhwc | conv2_2 | c_n1h4w7k1_m1_db | active | PASS | 1 | 30 | 49,838,236 | 996.765 |
| L4_V2048 | nhwc | conv2_2 | c_n1h7w4k1_m1_db | active | PASS | 1 | 30 | 52,417,813 | 1048.356 |
| L4_V2048 | nhwc | conv2_2 | c_n1h2w15k1_m1_db | active | PASS | 1 | 32 | 53,598,095 | 1071.962 |
| L4_V2048 | nhwc | conv2_2 | c_n2h2w7k1_m1_db | active | PASS | 1 | 30 | 57,338,617 | 1146.772 |
| L4_V2048 | nhwc | conv2_2 | c_n2h3w5k1_m1_db | active | PASS | 1 | 32 | 57,348,914 | 1146.978 |
| L4_V2048 | nhwc | conv2_2 | c_n2h5w3k1_m1_db | active | PASS | 1 | 32 | 62,674,600 | 1253.492 |
| L4_V2048 | nhwc | conv2_2 | c_n2h1w15k1_m1_db | active | PASS | 1 | 32 | 67,859,942 | 1357.199 |
| L4_V2048 | nhwc | conv2_2 | c_n1h15w2k1_m1_db | active | PASS | 1 | 32 | 70,269,039 | 1405.381 |
| L4_V2048 | nhwc | conv2_2 | c_n2h7w2k1_m1_db | active | PASS | 1 | 30 | 72,501,237 | 1450.025 |
| L4_V2048 | nhwc | conv2_2 | c_n2h15w1k1_m1_db | active | PASS | 1 | 32 | 98,970,777 | 1979.416 |
| L4_V2048 | nhwc | conv2_2 | c_n1h1w1k1_m1_db | active | PASS | 1 | 3 | 118,775,257 | 2375.505 |
| L4_V512 | flat | conv1_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 57,841,812 | 1156.836 |
| L4_V512 | flat | conv1_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 70,056,484 | 1401.130 |
| L4_V512 | flat | conv1_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 78,214,631 | 1564.293 |
| L4_V512 | flat | conv1_2 | c_n1c3k1_m8_ld | active | PASS | 8 | 32 | 96,088,858 | 1921.777 |
| L4_V512 | flat | conv1_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 105,479,971 | 2109.599 |
| L4_V512 | flat | conv1_2 | c_n1c1k1_m1_sl | retained, excluded | PASS | 1 | 5 | 337,580,597 | 6751.612 |
| L4_V512 | flat | conv2_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 67,568,259 | 1351.365 |
| L4_V512 | flat | conv2_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 77,466,155 | 1549.323 |
| L4_V512 | flat | conv2_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 84,315,291 | 1686.306 |
| L4_V512 | flat | conv2_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 92,552,948 | 1851.059 |
| L4_V512 | flat | conv2_2 | c_n1c3k1_m8_ld | active | PASS | 8 | 32 | 104,816,683 | 2096.334 |
| L4_V512 | flat | conv2_2 | c_n4c1k1_m4_sl | active | PASS | 4 | 32 | 129,292,420 | 2585.848 |
| L4_V512 | flat | conv2_2 | c_n1c1k1_m1_sl | retained, excluded | PASS | 1 | 5 | 361,069,321 | 7221.386 |
| L4_V512 | nchw | conv1_2 | c_n1c4h3k1_m2_sl | active | PASS | 2 | 32 | 60,564,705 | 1211.294 |
| L4_V512 | nchw | conv1_2 | c_n1c6h2k1_m2_sl | active | PASS | 2 | 32 | 63,257,755 | 1265.155 |
| L4_V512 | nchw | conv1_2 | c_n1c3h4k1_m2_sl | active | PASS | 2 | 32 | 64,047,582 | 1280.952 |
| L4_V512 | nchw | conv1_2 | c_n1c2h6k1_m2_sl | active | PASS | 2 | 32 | 68,355,915 | 1367.118 |
| L4_V512 | nchw | conv1_2 | c_n2c3h2k1_m2_sl | active | PASS | 2 | 32 | 68,439,018 | 1368.780 |
| L4_V512 | nchw | conv1_2 | c_n2c2h3k1_m2_sl | active | PASS | 2 | 32 | 71,390,968 | 1427.819 |
| L4_V512 | nchw | conv1_2 | c_n2c6h1k1_m2_sl | active | PASS | 2 | 32 | 72,440,671 | 1448.813 |
| L4_V512 | nchw | conv1_2 | c_n2c1h6k1_m2_sl | active | PASS | 2 | 32 | 93,038,348 | 1860.767 |
| L4_V512 | nchw | conv1_2 | c_n1c12h1k1_m2_sl | active | PASS | 2 | 32 | 97,853,368 | 1957.067 |
| L4_V512 | nchw | conv1_2 | c_n1c1h12k1_m2_sl | active | PASS | 2 | 32 | 106,450,039 | 2129.001 |
| L4_V512 | nchw | conv1_2 | c_n1c2h14k1_m1_sl | retained, excluded | PASS | 1 | 32 | 119,868,487 | 2397.370 |
| L4_V512 | nchw | conv1_2 | c_n1c1h1k1_m1_sl | retained, excluded | PASS | 1 | 5 | 320,787,886 | 6415.758 |
| L4_V512 | nchw | conv2_2 | c_n1c1h1k1_m1_sl | retained, excluded | PASS | 1 | 5 | 317,687,430 | 6353.749 |
| L4_V512 | nhwc | conv1_2 | c_n1h4w3k1_m2_db | active | PASS | 2 | 28 | 60,513,230 | 1210.265 |
| L4_V512 | nhwc | conv1_2 | c_n1h3w4k1_m2_db | active | PASS | 2 | 28 | 60,900,690 | 1218.014 |
| L4_V512 | nhwc | conv1_2 | c_n2h3w2k1_m2_db | active | PASS | 2 | 28 | 65,449,285 | 1308.986 |
| L4_V512 | nhwc | conv1_2 | c_n1h2w7k1_m2_db | active | PASS | 2 | 32 | 66,631,025 | 1332.620 |
| L4_V512 | nhwc | conv1_2 | c_n1h7w2k1_m2_db | active | PASS | 2 | 32 | 67,381,713 | 1347.634 |
| L4_V512 | nhwc | conv1_2 | c_n2h2w3k1_m2_db | active | PASS | 2 | 28 | 68,460,997 | 1369.220 |
| L4_V512 | nhwc | conv1_2 | c_n1h1w14k1_m2_db | active | PASS | 2 | 32 | 78,106,842 | 1562.137 |
| L4_V512 | nhwc | conv1_2 | c_n2h1w7k1_m2_db | active | PASS | 2 | 32 | 83,385,550 | 1667.711 |
| L4_V512 | nhwc | conv1_2 | c_n1h14w1k1_m2_db | active | PASS | 2 | 32 | 85,829,451 | 1716.589 |
| L4_V512 | nhwc | conv1_2 | c_n2h7w1k1_m2_db | active | PASS | 2 | 32 | 87,750,682 | 1755.014 |
| L4_V512 | nhwc | conv2_2 | c_n1h3w2k1_m4_db | active | PASS | 4 | 32 | 51,517,764 | 1030.355 |
| L4_V512 | nhwc | conv2_2 | c_n1h2w3k1_m4_db | active | PASS | 4 | 32 | 51,672,731 | 1033.455 |
| L4_V512 | nhwc | conv2_2 | c_n2h1w3k1_m4_db | active | PASS | 4 | 32 | 55,681,274 | 1113.625 |
| L4_V512 | nhwc | conv2_2 | c_n2h3w1k1_m4_db | active | PASS | 4 | 32 | 56,830,500 | 1136.610 |
| L4_V512 | nhwc | conv2_2 | c_n1h3w4k1_m2_db | active | PASS | 2 | 28 | 58,732,883 | 1174.658 |
| L4_V512 | nhwc | conv2_2 | c_n1h4w3k1_m2_db | active | PASS | 2 | 28 | 60,546,548 | 1210.931 |
| L4_V512 | nhwc | conv2_2 | c_n1h2w7k1_m2_db | active | PASS | 2 | 32 | 67,625,209 | 1352.504 |
| L4_V512 | nhwc | conv2_2 | c_n1h6w1k1_m4_db | active | PASS | 4 | 32 | 68,471,124 | 1369.422 |
| L4_V512 | nhwc | conv2_2 | c_n1h1w6k1_m4_db | active | PASS | 4 | 32 | 68,547,512 | 1370.950 |
| L4_V512 | nhwc | conv2_2 | c_n1h7w2k1_m2_db | active | PASS | 2 | 32 | 72,198,382 | 1443.968 |
| L4_V512 | nhwc | conv2_2 | c_n2h2w3k1_m2_db | active | PASS | 2 | 28 | 73,582,795 | 1471.656 |
| L4_V512 | nhwc | conv2_2 | c_n2h3w2k1_m2_db | active | PASS | 2 | 28 | 75,587,085 | 1511.742 |
| L4_V512 | nhwc | conv2_2 | c_n1h1w14k1_m2_db | active | PASS | 2 | 32 | 96,964,111 | 1939.282 |
| L4_V512 | nhwc | conv2_2 | c_n2h1w7k1_m2_db | active | PASS | 2 | 32 | 100,881,013 | 2017.620 |
| L4_V512 | nhwc | conv2_2 | c_n1h14w1k1_m2_db | active | PASS | 2 | 32 | 113,298,056 | 2265.961 |
| L4_V512 | nhwc | conv2_2 | c_n2h7w1k1_m2_db | active | PASS | 2 | 32 | 122,269,834 | 2445.397 |
| L4_V512 | nhwc | conv2_2 | c_n4h1w3k1_m2_db | active | PASS | 2 | 28 | 129,866,619 | 2597.332 |
| L4_V8192 | flat | conv1_2 | c_n1c4k1_m4_sl | active | PASS | 4 | 32 | 44,772,751 | 895.455 |
| L4_V8192 | flat | conv1_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 45,020,716 | 900.414 |
| L4_V8192 | flat | conv1_2 | c_n2c2k1_m4_sl | active | PASS | 4 | 32 | 46,692,316 | 933.846 |
| L4_V8192 | flat | conv1_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 51,987,801 | 1039.756 |
| L4_V8192 | flat | conv2_2 | c_n1c12k1_m2_sl | active | PASS | 2 | 32 | 47,431,033 | 948.621 |
| L4_V8192 | flat | conv2_2 | c_n2c6k1_m2_sl | active | PASS | 2 | 32 | 47,485,109 | 949.702 |

## Isolated timeouts and traps

These cases have no completed kernel timing; they are not numerical FAIL results.

| Architecture | Layout | Layer | Kernel | Policy | Result | Program limit, seconds |
|---|---|---|---|---|---|---:|
| L2_V4096 | flat | conv1_2 | c_n1c3k1_m8_ld | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n1c14h2k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n1c28h1k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n1c2h14k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n1c3h8k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n1c4h7k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n1c5h5k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n1c7h4k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n1c9h3k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n2c14h1k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n2c1h14k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n2c2h7k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n2c3h4k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n2c4h3k1_m1_sl | active | TIMEOUT | 10 |
| L4_V2048 | nchw | conv2_2 | c_n2c7h2k1_m1_sl | active | TIMEOUT | 10 |
| L4_V512 | flat | conv1_2 | c_n1c28k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | flat | conv1_2 | c_n2c14k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | flat | conv2_2 | c_n1c28k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | flat | conv2_2 | c_n2c14k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n1c14h2k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n1c1h28k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n1c28h1k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n1c3h9k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n1c4h7k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n1c5h5k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n1c7h4k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n1c9h3k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n2c14h1k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n2c1h14k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n2c2h7k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n2c3h4k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n2c4h3k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv1_2 | c_n2c7h2k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv2_2 | c_n1c14h2k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv2_2 | c_n1c28h1k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V512 | nchw | conv2_2 | c_n1c2h14k1_m1_sl | retained, excluded | TIMEOUT | 10 |
| L4_V8192 | flat | conv1_2 | c_n1c3k1_m8_ld | active | TIMEOUT | 10 |

[All measured rows as CSV](../../../results/conv/fpga/dinput_n32_single/measurements.csv). [Coverage and missing cases](coverage.json).
