# NHWC dInput: matched filter-tap unroll comparison

FP32 · batch 32 · double-buffer scheduler · one dataset · kernel-only cycles.
Output block and LMUL are fixed within each comparison. V8192 anchors are transferred from V4096 and measured afresh.
A one-tap body cannot prefetch a second visible weight: reduced unrolling also reduces cross-tap scheduling scope.

| Architecture | Layer | Output block / LMUL | Ur | Us | Status | Cycles | Speedup vs (3,3) |
|---|---|---|---:|---:|---|---:|---:|
| L2_V256 | conv1_2 | c_n1h4w3k1_m2_db | 3 | 3 | PASS | 119,140,268 | 1.000× |
| L2_V256 | conv1_2 | c_n1h4w3k1_m2_db | 1 | 1 | PASS | 156,855,972 | 0.760× |
| L2_V256 | conv1_2 | c_n1h4w3k1_m2_db | 1 | 3 | PASS | 124,748,991 | 0.955× |
| L2_V256 | conv1_2 | c_n1h4w3k1_m2_db | 3 | 1 | PASS | 153,451,405 | 0.776× |
| L2_V256 | conv1_2 | c_n1h3w2k1_m4_db | 3 | 3 | PASS | 105,882,812 | 1.000× |
| L2_V256 | conv1_2 | c_n1h3w2k1_m4_db | 1 | 1 | PASS | 147,862,875 | 0.716× |
| L2_V256 | conv1_2 | c_n1h3w2k1_m4_db | 1 | 3 | PASS | 112,634,464 | 0.940× |
| L2_V256 | conv1_2 | c_n1h3w2k1_m4_db | 3 | 1 | PASS | 147,962,737 | 0.716× |
| L2_V1024 | conv1_2 | c_n1h7w4k1_m1_db | 3 | 3 | PASS | 93,104,216 | 1.000× |
| L2_V1024 | conv1_2 | c_n1h7w4k1_m1_db | 1 | 1 | PASS | 114,357,402 | 0.814× |
| L2_V1024 | conv1_2 | c_n1h7w4k1_m1_db | 1 | 3 | PASS | 99,013,527 | 0.940× |
| L2_V1024 | conv1_2 | c_n1h7w4k1_m1_db | 3 | 1 | PASS | 110,389,298 | 0.843× |
| L2_V4096 | conv1_2 | c_n1h7w4k1_m1_db | 3 | 3 | PASS | 93,095,882 | 1.000× |
| L2_V4096 | conv1_2 | c_n1h7w4k1_m1_db | 1 | 1 | PASS | 114,346,306 | 0.814× |
| L2_V4096 | conv1_2 | c_n1h7w4k1_m1_db | 1 | 3 | PASS | 99,021,074 | 0.940× |
| L2_V4096 | conv1_2 | c_n1h7w4k1_m1_db | 3 | 1 | PASS | 110,402,103 | 0.843× |
| L4_V512 | conv1_2 | c_n1h4w3k1_m2_db | 3 | 3 | PASS | 60,513,230 | 1.000× |
| L4_V512 | conv1_2 | c_n1h4w3k1_m2_db | 1 | 1 | PASS | 79,872,880 | 0.758× |
| L4_V512 | conv1_2 | c_n1h4w3k1_m2_db | 1 | 3 | PASS | 63,634,467 | 0.951× |
| L4_V512 | conv1_2 | c_n1h4w3k1_m2_db | 3 | 1 | PASS | 78,165,176 | 0.774× |
| L4_V2048 | conv1_2 | c_n1h5w6k1_m1_db | 3 | 3 | PASS | 60,623,949 | 1.000× |
| L4_V2048 | conv1_2 | c_n1h5w6k1_m1_db | 1 | 1 | PASS | 78,844,351 | 0.769× |
| L4_V2048 | conv1_2 | c_n1h5w6k1_m1_db | 1 | 3 | PASS | 65,153,712 | 0.930× |
| L4_V2048 | conv1_2 | c_n1h5w6k1_m1_db | 3 | 1 | PASS | 78,985,015 | 0.768× |
| L2_V256 | conv2_2 | c_n1h3w4k1_m2_db | 3 | 3 | PASS | 116,119,478 | 1.000× |
| L2_V256 | conv2_2 | c_n1h3w4k1_m2_db | 1 | 1 | PASS | 150,101,983 | 0.774× |
| L2_V256 | conv2_2 | c_n1h3w4k1_m2_db | 1 | 3 | PASS | 119,439,190 | 0.972× |
| L2_V256 | conv2_2 | c_n1h3w4k1_m2_db | 3 | 1 | PASS | 148,919,196 | 0.780× |
| L2_V256 | conv2_2 | c_n1h3w2k1_m4_db | 3 | 3 | PASS | 102,600,707 | 1.000× |
| L2_V256 | conv2_2 | c_n1h3w2k1_m4_db | 1 | 1 | PASS | 144,947,185 | 0.708× |
| L2_V256 | conv2_2 | c_n1h3w2k1_m4_db | 1 | 3 | PASS | 109,636,711 | 0.936× |
| L2_V256 | conv2_2 | c_n1h3w2k1_m4_db | 3 | 1 | PASS | 144,962,601 | 0.708× |
| L2_V256 | conv2_2 | c_n1h2w1k1_m8_db | 3 | 3 | PASS | 113,508,716 | 1.000× |
| L2_V256 | conv2_2 | c_n1h2w1k1_m8_db | 1 | 1 | PASS | 186,181,483 | 0.610× |
| L2_V256 | conv2_2 | c_n1h2w1k1_m8_db | 1 | 3 | PASS | 132,587,507 | 0.856× |
| L2_V256 | conv2_2 | c_n1h2w1k1_m8_db | 3 | 1 | PASS | 186,191,789 | 0.610× |
| L2_V1024 | conv2_2 | c_n1h4w7k1_m1_db | 3 | 3 | PASS | 101,746,023 | 1.000× |
| L2_V1024 | conv2_2 | c_n1h4w7k1_m1_db | 1 | 1 | PASS | 129,823,397 | 0.784× |
| L2_V1024 | conv2_2 | c_n1h4w7k1_m1_db | 1 | 3 | PASS | 113,098,161 | 0.900× |
| L2_V1024 | conv2_2 | c_n1h4w7k1_m1_db | 3 | 1 | PASS | 131,838,688 | 0.772× |
| L2_V1024 | conv2_2 | c_n1h3w4k1_m2_db | 3 | 3 | PASS | 81,172,343 | 1.000× |
| L2_V1024 | conv2_2 | c_n1h3w4k1_m2_db | 1 | 1 | PASS | 97,772,098 | 0.830× |
| L2_V1024 | conv2_2 | c_n1h3w4k1_m2_db | 1 | 3 | PASS | 85,162,926 | 0.953× |
| L2_V1024 | conv2_2 | c_n1h3w4k1_m2_db | 3 | 1 | PASS | 97,851,676 | 0.830× |
| L2_V4096 | conv2_2 | c_n1h4w7k1_m1_db | 3 | 3 | PASS | 82,877,754 | 1.000× |
| L2_V4096 | conv2_2 | c_n1h4w7k1_m1_db | 1 | 1 | PASS | 93,898,988 | 0.883× |
| L2_V4096 | conv2_2 | c_n1h4w7k1_m1_db | 1 | 3 | PASS | 85,571,275 | 0.969× |
| L2_V4096 | conv2_2 | c_n1h4w7k1_m1_db | 3 | 1 | PASS | 94,790,109 | 0.874× |
| L4_V512 | conv2_2 | c_n1h3w4k1_m2_db | 3 | 3 | PASS | 58,732,883 | 1.000× |
| L4_V512 | conv2_2 | c_n1h3w4k1_m2_db | 1 | 1 | PASS | 76,003,719 | 0.773× |
| L4_V512 | conv2_2 | c_n1h3w4k1_m2_db | 1 | 3 | PASS | 60,495,960 | 0.971× |
| L4_V512 | conv2_2 | c_n1h3w4k1_m2_db | 3 | 1 | PASS | 75,343,660 | 0.780× |
| L4_V512 | conv2_2 | c_n1h3w2k1_m4_db | 3 | 3 | PASS | 51,517,764 | 1.000× |
| L4_V512 | conv2_2 | c_n1h3w2k1_m4_db | 1 | 1 | PASS | 72,546,713 | 0.710× |
| L4_V512 | conv2_2 | c_n1h3w2k1_m4_db | 1 | 3 | PASS | 54,964,288 | 0.937× |
| L4_V512 | conv2_2 | c_n1h3w2k1_m4_db | 3 | 1 | PASS | 72,640,693 | 0.709× |
| L4_V2048 | conv2_2 | c_n1h4w7k1_m1_db | 3 | 3 | PASS | 49,838,236 | 1.000× |
| L4_V2048 | conv2_2 | c_n1h4w7k1_m1_db | 1 | 1 | PASS | 62,397,925 | 0.799× |
| L4_V2048 | conv2_2 | c_n1h4w7k1_m1_db | 1 | 3 | PASS | 54,735,587 | 0.911× |
| L4_V2048 | conv2_2 | c_n1h4w7k1_m1_db | 3 | 1 | PASS | 63,378,495 | 0.786× |
| L4_V8192 | conv1_2 | c_n1h7w4k1_m1_db | 3 | 3 | PASS | 62,604,777 | 1.000× |
| L4_V8192 | conv1_2 | c_n1h7w4k1_m1_db | 1 | 1 | PASS | 84,832,388 | 0.738× |
| L4_V8192 | conv1_2 | c_n1h7w4k1_m1_db | 1 | 3 | PASS | 66,865,180 | 0.936× |
| L4_V8192 | conv1_2 | c_n1h7w4k1_m1_db | 3 | 1 | PASS | 80,107,611 | 0.782× |
| L4_V8192 | conv2_2 | c_n1h4w7k1_m1_db | 3 | 3 | PASS | 49,846,491 | 1.000× |
| L4_V8192 | conv2_2 | c_n1h4w7k1_m1_db | 1 | 1 | PASS | 62,413,435 | 0.799× |
| L4_V8192 | conv2_2 | c_n1h4w7k1_m1_db | 1 | 3 | PASS | 54,729,483 | 0.911× |
| L4_V8192 | conv2_2 | c_n1h4w7k1_m1_db | 3 | 1 | PASS | 63,365,614 | 0.787× |
