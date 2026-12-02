# pool1 · forward · NCHW

Ροή: **tilemind_flow**.

max pooling 2×2/2. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 77 μετρήσεις: PASS 43, TIMEOUT 34 |
| `rvv/` | οι 19 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 7.984.154 | `simple` | 32 |
| L2_V1024 | 10.209.337 | `m1_c1_n1_out_y15_v1` | 32 |
| L4_V2048 | 8.100.254 | `simple` | 32 |
| L2_V4096 | 10.231.143 | `m1_c1_n1_out_y15_v1` | 32 |
| L4_V4096 | 8.090.817 | `simple` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
