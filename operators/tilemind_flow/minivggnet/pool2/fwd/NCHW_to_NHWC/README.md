# pool2 · forward · NCHW_to_NHWC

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
| L4_V512 | 3.490.728 | `simple` | 32 |
| L2_V1024 | 3.154.635 | `m2_n1_out_x7_out_y1_v1` | 32 |
| L4_V2048 | 2.623.636 | `m1_n1_out_x8_out_y1_v1` | 32 |
| L2_V4096 | 3.149.305 | `m1_n1_out_x8_out_y1_v1` | 32 |
| L4_V4096 | 2.625.877 | `m1_n1_out_x8_out_y1_v1` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
