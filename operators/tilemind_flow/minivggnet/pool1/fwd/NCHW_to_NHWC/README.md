# pool1 · forward · NCHW_to_NHWC

Ροή: **tilemind_flow**.

max pooling 2×2/2. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 77 μετρήσεις: PASS 77 |
| `rvv/` | οι 19 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 7.148.760 | `simple` | 32 |
| L2_V1024 | 7.071.017 | `m1_n1_out_x15_out_y1_v1` | 32 |
| L4_V2048 | 5.944.727 | `m1_n1_out_x15_out_y1_v1` | 32 |
| L2_V4096 | 7.092.257 | `m1_n1_out_x15_out_y1_v1` | 32 |
| L4_V4096 | 5.949.176 | `m1_n1_out_x15_out_y1_v1` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
