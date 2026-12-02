# bn1_bn2 · forward · NCHW

Ροή: **tilemind_flow**.

batch normalization. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 25 μετρήσεις: NUMERICAL_FAIL 20, PASS 5 |
| `rvv/` | οι 17 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 30.224.103 | `simple (11-17)` | 32 |
| L2_V1024 | 28.097.193 | `simple (11-17)` | 32 |
| L4_V2048 | 24.799.154 | `simple (11-17)` | 32 |
| L2_V4096 | 28.096.140 | `simple (11-17)` | 32 |
| L4_V4096 | 24.819.675 | `simple (11-17)` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
