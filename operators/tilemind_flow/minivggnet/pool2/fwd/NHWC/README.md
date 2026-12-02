# pool2 · forward · NHWC

Ροή: **tilemind_flow**.

max pooling 2×2/2. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 95 μετρήσεις: PASS 95 |
| `rvv/` | οι 37 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 2.150.442 | `simple` | 32 |
| L2_V1024 | 1.607.043 | `m2_n1_out_x1_out_y7_v1` | 32 |
| L4_V2048 | 1.024.837 | `simple` | 32 |
| L2_V4096 | 1.526.041 | `simple` | 32 |
| L4_V4096 | 1.028.148 | `simple` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
