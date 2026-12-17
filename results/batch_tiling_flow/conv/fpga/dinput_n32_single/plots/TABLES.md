# dInput FPGA result tables

FP32 · batch 32 · one dataset · 50 MHz. Kernel-only cycles; lower is better.
Includes all valid single-kernel measurements, including the five earlier m1/V512 results.

## Measurement coverage (all recorded cases)

| Architecture | PASS | Timeout / trap | Not run | Eligible inventory |
|---|---:|---:|---:|---:|
| L2_V256 | 73 | 0 | 65 | 138 |
| L2_V1024 | 87 | 0 | 0 | 87 |
| L2_V4096 | 74 | 1 | 0 | 75 |
| L4_V512 | 53 | 21 | 39 | 113 |
| L4_V2048 | 62 | 14 | 0 | 76 |
| L4_V8192 | 6 | 1 | 65 | 72 |

## Best measured kernel by architecture and layout

* = eligible candidates timed out or were not run. † = only a small baseline control passed.

### conv1_2

| Architecture | Layout | Best kernel | LMUL | Registers | Cycles | Kernel ms | PASS candidates |
|---|---|---|---:|---:|---:|---:|---:|
| L2_V256 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 113,459,688* | 2269.194 | 5 |
| L2_V256 | NCHW | c_n1c4h1k1_m4_sl | 4 | 32 | 105,250,804* | 2105.016 | 15 |
| L2_V256 | NHWC | c_n1h3w2k1_m4_db | 4 | 32 | 105,882,812* | 2117.656 | 16 |
| L2_V1024 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 90,660,492 | 1813.210 | 8 |
| L2_V1024 | NCHW | c_n1c4h7k1_m1_sl | 1 | 32 | 89,321,890 | 1786.438 | 16 |
| L2_V1024 | NHWC | c_n1h7w4k1_m1_db | 1 | 30 | 93,104,216 | 1862.084 | 17 |
| L2_V4096 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 87,355,446* | 1747.109 | 7 |
| L2_V4096 | NCHW | c_n1c4h7k1_m1_sl | 1 | 32 | 89,322,986 | 1786.460 | 16 |
| L2_V4096 | NHWC | c_n1h7w4k1_m1_db | 1 | 30 | 93,095,882 | 1861.918 | 17 |
| L4_V512 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 57,841,812* | 1156.836 | 6 |
| L4_V512 | NCHW | c_n1c4h3k1_m2_sl | 2 | 32 | 60,564,705* | 1211.294 | 12 |
| L4_V512 | NHWC | c_n1h4w3k1_m2_db | 2 | 28 | 60,513,230* | 1210.265 | 10 |
| L4_V2048 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 46,610,019 | 932.200 | 8 |
| L4_V2048 | NCHW | c_n1c4h7k1_m1_sl | 1 | 32 | 58,981,318 | 1179.626 | 16 |
| L4_V2048 | NHWC | c_n1h5w6k1_m1_db | 1 | 32 | 60,623,949 | 1212.479 | 17 |
| L4_V8192 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 44,772,751* | 895.455 | 4 |
| L4_V8192 | NCHW | — | — | — | Not run (policy) | — | 0 |
| L4_V8192 | NHWC | — | — | — | Not run (policy) | — | 0 |

### conv2_2

| Architecture | Layout | Best kernel | LMUL | Registers | Cycles | Kernel ms | PASS candidates |
|---|---|---|---:|---:|---:|---:|---:|
| L2_V256 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 127,851,884* | 2557.038 | 6 |
| L2_V256 | NCHW | c_n1c4h3k1_m2_sl | 2 | 32 | 128,963,113* | 2579.262 | 11 |
| L2_V256 | NHWC | c_n1h3w2k1_m4_db | 4 | 32 | 102,600,707* | 2052.014 | 20 |
| L2_V1024 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 98,754,072 | 1975.081 | 9 |
| L2_V1024 | NCHW | c_n1c7h4k1_m1_sl | 1 | 32 | 114,151,610 | 2283.032 | 15 |
| L2_V1024 | NHWC | c_n1h3w4k1_m2_db | 2 | 28 | 81,172,343 | 1623.447 | 22 |
| L2_V4096 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 91,997,315 | 1839.946 | 8 |
| L2_V4096 | NCHW | c_n1c7h4k1_m1_sl | 1 | 32 | 114,139,380 | 2282.788 | 15 |
| L2_V4096 | NHWC | c_n1h4w7k1_m1_db | 1 | 30 | 82,877,754 | 1657.555 | 11 |
| L4_V512 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 67,568,259* | 1351.365 | 7 |
| L4_V512 | NCHW | c_n1c1h1k1_m1_sl | 1 | 5 | 317,687,430*† | 6353.749 | 1 |
| L4_V512 | NHWC | c_n1h3w2k1_m4_db | 4 | 32 | 51,517,764* | 1030.355 | 17 |
| L4_V2048 | Flat | c_n1c4k1_m4_sl | 4 | 32 | 54,039,579 | 1080.792 | 9 |
| L4_V2048 | NCHW | c_n1c1h1k1_m1_sl | 1 | 5 | 321,804,868*† | 6436.097 | 1 |
| L4_V2048 | NHWC | c_n1h4w7k1_m1_db | 1 | 30 | 49,838,236 | 996.765 | 11 |
| L4_V8192 | Flat | c_n1c12k1_m2_sl | 2 | 32 | 47,431,033* | 948.621 | 2 |
| L4_V8192 | NCHW | — | — | — | Not run (policy) | — | 0 |
| L4_V8192 | NHWC | — | — | — | Not run (policy) | — | 0 |

## Best-per-architecture scaling

| Layer | Bytes / lane | Layout | 2-lane kernel | 4-lane kernel | Speedup | Note |
|---|---:|---|---|---|---:|---|
| conv1_2 | 16 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.962× |  |
| conv1_2 | 16 | NCHW | c_n1c4h1k1_m4_sl | c_n1c4h3k1_m2_sl | 1.738× |  |
| conv1_2 | 16 | NHWC | c_n1h3w2k1_m4_db | c_n1h4w3k1_m2_db | 1.750× |  |
| conv1_2 | 64 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.945× |  |
| conv1_2 | 64 | NCHW | c_n1c4h7k1_m1_sl | c_n1c4h7k1_m1_sl | 1.514× |  |
| conv1_2 | 64 | NHWC | c_n1h7w4k1_m1_db | c_n1h5w6k1_m1_db | 1.536× |  |
| conv1_2 | 256 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.951× |  |
| conv1_2 | 256 | NCHW | c_n1c4h7k1_m1_sl | — | — | Missing endpoint measurement |
| conv1_2 | 256 | NHWC | c_n1h7w4k1_m1_db | — | — | Missing endpoint measurement |
| conv2_2 | 16 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.892× |  |
| conv2_2 | 16 | NCHW | c_n1c4h3k1_m2_sl | c_n1c1h1k1_m1_sl | 0.406× | baseline-only endpoint |
| conv2_2 | 16 | NHWC | c_n1h3w2k1_m4_db | c_n1h3w2k1_m4_db | 1.992× |  |
| conv2_2 | 64 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.827× |  |
| conv2_2 | 64 | NCHW | c_n1c7h4k1_m1_sl | c_n1c1h1k1_m1_sl | 0.355× | baseline-only endpoint |
| conv2_2 | 64 | NHWC | c_n1h3w4k1_m2_db | c_n1h4w7k1_m1_db | 1.629× |  |
| conv2_2 | 256 | Flat | c_n1c4k1_m4_sl | c_n1c12k1_m2_sl | 1.940× |  |
| conv2_2 | 256 | NCHW | c_n1c7h4k1_m1_sl | — | — | Missing endpoint measurement |
| conv2_2 | 256 | NHWC | c_n1h4w7k1_m1_db | — | — | Missing endpoint measurement |

## Fixed-kernel scaling

| Layer | Bytes / lane | Layout | 2-lane kernel | 4-lane kernel | Speedup | Note |
|---|---:|---|---|---|---:|---|
| conv1_2 | 16 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.962× |  |
| conv1_2 | 16 | NCHW | c_n1c4h3k1_m2_sl | c_n1c4h3k1_m2_sl | 2.042× | best shared kernel |
| conv1_2 | 16 | NHWC | c_n1h4w3k1_m2_db | c_n1h4w3k1_m2_db | 1.969× | best shared kernel |
| conv1_2 | 64 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.945× |  |
| conv1_2 | 64 | NCHW | c_n1c4h7k1_m1_sl | c_n1c4h7k1_m1_sl | 1.514× |  |
| conv1_2 | 64 | NHWC | c_n1h7w4k1_m1_db | c_n1h7w4k1_m1_db | 1.487× |  |
| conv1_2 | 256 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.951× |  |
| conv1_2 | 256 | NCHW | c_n1c4h7k1_m1_sl | — | — | Missing endpoint measurement |
| conv1_2 | 256 | NHWC | c_n1h7w4k1_m1_db | — | — | Missing endpoint measurement |
| conv2_2 | 16 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.892× |  |
| conv2_2 | 16 | NCHW | — | — | — | No shared PASS kernel |
| conv2_2 | 16 | NHWC | c_n1h3w2k1_m4_db | c_n1h3w2k1_m4_db | 1.992× |  |
| conv2_2 | 64 | Flat | c_n1c4k1_m4_sl | c_n1c4k1_m4_sl | 1.827× |  |
| conv2_2 | 64 | NCHW | c_n1c1h1k1_m1_sl | c_n1c1h1k1_m1_sl | 1.142× | best shared kernel; baseline-only endpoint |
| conv2_2 | 64 | NHWC | c_n1h4w7k1_m1_db | c_n1h4w7k1_m1_db | 2.042× | best shared kernel |
| conv2_2 | 256 | Flat | c_n2c6k1_m2_sl | c_n2c6k1_m2_sl | 1.995× | best shared kernel |
| conv2_2 | 256 | NCHW | c_n1c7h4k1_m1_sl | — | — | Missing endpoint measurement |
| conv2_2 | 256 | NHWC | c_n1h4w7k1_m1_db | — | — | Missing endpoint measurement |

## Best unroll per LMUL

U = (n,c,h,w), Uk=1. VR = physical vector registers.

### Flat / conv1_2

| Architecture | LMUL | Unroll U | Mode | VR | Cycles | PASS | Timeout / trap | Status |
|---|---:|---|---|---:|---:|---:|---:|---|
| L2_V256 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L2_V256 | 2 | (2,6,1,1) | slides | 32 | 160,978,136 | 2 | 0 | PASS |
| L2_V256 | 4 | (1,4,1,1) | slides | 32 | 113,459,688 | 2 | 0 | PASS |
| L2_V256 | 8 | (1,3,1,1) | loads | 32 | 178,969,751 | 1 | 0 | PASS |
| L2_V1024 | 1 | (2,14,1,1) | slides | 32 | 118,471,153 | 3 | 0 | PASS |
| L2_V1024 | 2 | (2,6,1,1) | slides | 32 | 95,043,424 | 2 | 0 | PASS |
| L2_V1024 | 4 | (1,4,1,1) | slides | 32 | 90,660,492 | 2 | 0 | PASS |
| L2_V1024 | 8 | (1,3,1,1) | loads | 32 | 139,391,656 | 1 | 0 | PASS |
| L2_V4096 | 1 | (2,14,1,1) | slides | 32 | 92,501,916 | 3 | 0 | PASS |
| L2_V4096 | 2 | (2,6,1,1) | slides | 32 | 88,063,859 | 2 | 0 | PASS |
| L2_V4096 | 4 | (1,4,1,1) | slides | 32 | 87,355,446 | 2 | 0 | PASS |
| L2_V4096 | 8 | — | — | — | — | 0 | 1 | TIMEOUT |
| L4_V512 | 1 | (1,1,1,1) | slides | 5 | 337,580,597 | 1 | 2 | PASS; baseline control only |
| L4_V512 | 2 | (2,6,1,1) | slides | 32 | 78,214,631 | 2 | 0 | PASS |
| L4_V512 | 4 | (1,4,1,1) | slides | 32 | 57,841,812 | 2 | 0 | PASS |
| L4_V512 | 8 | (1,3,1,1) | loads | 32 | 96,088,858 | 1 | 0 | PASS |
| L4_V2048 | 1 | (2,14,1,1) | slides | 32 | 59,411,521 | 3 | 0 | PASS |
| L4_V2048 | 2 | (2,6,1,1) | slides | 32 | 48,606,712 | 2 | 0 | PASS |
| L4_V2048 | 4 | (1,4,1,1) | slides | 32 | 46,610,019 | 2 | 0 | PASS |
| L4_V2048 | 8 | (1,3,1,1) | loads | 32 | 76,292,540 | 1 | 0 | PASS |
| L4_V8192 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L4_V8192 | 2 | (2,6,1,1) | slides | 32 | 45,020,716 | 2 | 0 | PASS |
| L4_V8192 | 4 | (1,4,1,1) | slides | 32 | 44,772,751 | 2 | 0 | PASS |
| L4_V8192 | 8 | — | — | — | — | 0 | 1 | TIMEOUT |

### NCHW / conv1_2

| Architecture | LMUL | Unroll U | Mode | VR | Cycles | PASS | Timeout / trap | Status |
|---|---:|---|---|---:|---:|---:|---:|---|
| L2_V256 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L2_V256 | 2 | (1,4,3,1) | slides | 32 | 123,667,751 | 10 | 0 | PASS |
| L2_V256 | 4 | (1,4,1,1) | slides | 32 | 105,250,804 | 5 | 0 | PASS |
| L2_V256 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L2_V1024 | 1 | (1,4,7,1) | slides | 32 | 89,321,890 | 16 | 0 | PASS |
| L2_V1024 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V1024 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V1024 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L2_V4096 | 1 | (1,4,7,1) | slides | 32 | 89,322,986 | 16 | 0 | PASS |
| L2_V4096 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V4096 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V4096 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V512 | 1 | (1,2,14,1) | slides | 32 | 119,868,487 | 2 | 14 | PASS |
| L4_V512 | 2 | (1,4,3,1) | slides | 32 | 60,564,705 | 10 | 0 | PASS |
| L4_V512 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V512 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V2048 | 1 | (1,4,7,1) | slides | 32 | 58,981,318 | 16 | 0 | PASS |
| L4_V2048 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V2048 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V2048 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V8192 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L4_V8192 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V8192 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V8192 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |

### NHWC / conv1_2

| Architecture | LMUL | Unroll U | Mode | VR | Cycles | PASS | Timeout / trap | Status |
|---|---:|---|---|---:|---:|---:|---:|---|
| L2_V256 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L2_V256 | 2 | (1,1,4,3) | double buffer | 28 | 119,140,268 | 10 | 0 | PASS |
| L2_V256 | 4 | (1,1,3,2) | double buffer | 32 | 105,882,812 | 6 | 0 | PASS |
| L2_V256 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L2_V1024 | 1 | (1,1,7,4) | double buffer | 30 | 93,104,216 | 17 | 0 | PASS |
| L2_V1024 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V1024 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V1024 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L2_V4096 | 1 | (1,1,7,4) | double buffer | 30 | 93,095,882 | 17 | 0 | PASS |
| L2_V4096 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V4096 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V4096 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V512 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L4_V512 | 2 | (1,1,4,3) | double buffer | 28 | 60,513,230 | 10 | 0 | PASS |
| L4_V512 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V512 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V2048 | 1 | (1,1,5,6) | double buffer | 32 | 60,623,949 | 17 | 0 | PASS |
| L4_V2048 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V2048 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V2048 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V8192 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L4_V8192 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V8192 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V8192 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |

### Flat / conv2_2

| Architecture | LMUL | Unroll U | Mode | VR | Cycles | PASS | Timeout / trap | Status |
|---|---:|---|---|---:|---:|---:|---:|---|
| L2_V256 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L2_V256 | 2 | (2,6,1,1) | slides | 32 | 172,669,010 | 2 | 0 | PASS |
| L2_V256 | 4 | (1,4,1,1) | slides | 32 | 127,851,884 | 3 | 0 | PASS |
| L2_V256 | 8 | (1,3,1,1) | loads | 32 | 186,763,792 | 1 | 0 | PASS |
| L2_V1024 | 1 | (2,14,1,1) | slides | 32 | 123,458,234 | 3 | 0 | PASS |
| L2_V1024 | 2 | (2,6,1,1) | slides | 32 | 101,933,071 | 2 | 0 | PASS |
| L2_V1024 | 4 | (1,4,1,1) | slides | 32 | 98,754,072 | 3 | 0 | PASS |
| L2_V1024 | 8 | (1,3,1,1) | loads | 32 | 150,422,049 | 1 | 0 | PASS |
| L2_V4096 | 1 | (2,14,1,1) | slides | 32 | 99,140,411 | 3 | 0 | PASS |
| L2_V4096 | 2 | (2,6,1,1) | slides | 32 | 94,751,558 | 2 | 0 | PASS |
| L2_V4096 | 4 | (1,4,1,1) | slides | 32 | 91,997,315 | 3 | 0 | PASS |
| L2_V4096 | 8 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V512 | 1 | (1,1,1,1) | slides | 5 | 361,069,321 | 1 | 2 | PASS; baseline control only |
| L4_V512 | 2 | (2,6,1,1) | slides | 32 | 84,315,291 | 2 | 0 | PASS |
| L4_V512 | 4 | (1,4,1,1) | slides | 32 | 67,568,259 | 3 | 0 | PASS |
| L4_V512 | 8 | (1,3,1,1) | loads | 32 | 104,816,683 | 1 | 0 | PASS |
| L4_V2048 | 1 | (2,14,1,1) | slides | 32 | 64,643,620 | 3 | 0 | PASS |
| L4_V2048 | 2 | (2,6,1,1) | slides | 32 | 54,416,423 | 2 | 0 | PASS |
| L4_V2048 | 4 | (1,4,1,1) | slides | 32 | 54,039,579 | 3 | 0 | PASS |
| L4_V2048 | 8 | (1,3,1,1) | loads | 32 | 80,279,664 | 1 | 0 | PASS |
| L4_V8192 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L4_V8192 | 2 | (1,12,1,1) | slides | 32 | 47,431,033 | 2 | 0 | PASS |
| L4_V8192 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V8192 | 8 | — | — | — | — | 0 | 0 | No VL gain (filtered) |

### NCHW / conv2_2

| Architecture | LMUL | Unroll U | Mode | VR | Cycles | PASS | Timeout / trap | Status |
|---|---:|---|---|---:|---:|---:|---:|---|
| L2_V256 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L2_V256 | 2 | (1,4,3,1) | slides | 32 | 128,963,113 | 11 | 0 | PASS |
| L2_V256 | 4 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L2_V256 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L2_V1024 | 1 | (1,7,4,1) | slides | 32 | 114,151,610 | 15 | 0 | PASS |
| L2_V1024 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V1024 | 4 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L2_V1024 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L2_V4096 | 1 | (1,7,4,1) | slides | 32 | 114,139,380 | 15 | 0 | PASS |
| L2_V4096 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V4096 | 4 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L2_V4096 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V512 | 1 | (1,1,1,1) | slides | 5 | 317,687,430 | 1 | 3 | PASS; baseline control only |
| L4_V512 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V512 | 4 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V512 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V2048 | 1 | (1,1,1,1) | slides | 5 | 321,804,868 | 1 | 14 | PASS; baseline control only |
| L4_V2048 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V2048 | 4 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V2048 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V8192 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L4_V8192 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V8192 | 4 | — | — | — | — | 0 | 0 | Not in kernel pool |
| L4_V8192 | 8 | — | — | — | — | 0 | 0 | Not in kernel pool |

### NHWC / conv2_2

| Architecture | LMUL | Unroll U | Mode | VR | Cycles | PASS | Timeout / trap | Status |
|---|---:|---|---|---:|---:|---:|---:|---|
| L2_V256 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L2_V256 | 2 | (1,1,3,4) | double buffer | 28 | 116,119,478 | 11 | 0 | PASS |
| L2_V256 | 4 | (1,1,3,2) | double buffer | 32 | 102,600,707 | 6 | 0 | PASS |
| L2_V256 | 8 | (1,1,2,1) | double buffer | 32 | 113,508,716 | 3 | 0 | PASS |
| L2_V1024 | 1 | (1,1,4,7) | double buffer | 30 | 101,746,023 | 11 | 0 | PASS |
| L2_V1024 | 2 | (1,1,3,4) | double buffer | 28 | 81,172,343 | 11 | 0 | PASS |
| L2_V1024 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V1024 | 8 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V4096 | 1 | (1,1,4,7) | double buffer | 30 | 82,877,754 | 11 | 0 | PASS |
| L2_V4096 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V4096 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L2_V4096 | 8 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V512 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L4_V512 | 2 | (1,1,3,4) | double buffer | 28 | 58,732,883 | 11 | 0 | PASS |
| L4_V512 | 4 | (1,1,3,2) | double buffer | 32 | 51,517,764 | 6 | 0 | PASS |
| L4_V512 | 8 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V2048 | 1 | (1,1,4,7) | double buffer | 30 | 49,838,236 | 11 | 0 | PASS |
| L4_V2048 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V2048 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V2048 | 8 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V8192 | 1 | — | — | — | — | 0 | 0 | Not run (policy) |
| L4_V8192 | 2 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V8192 | 4 | — | — | — | — | 0 | 0 | No VL gain (filtered) |
| L4_V8192 | 8 | — | — | — | — | 0 | 0 | No VL gain (filtered) |

[Plots and methodology](README.md) · [Top-five tables as CSV](top5_kernel_measurements.csv)
