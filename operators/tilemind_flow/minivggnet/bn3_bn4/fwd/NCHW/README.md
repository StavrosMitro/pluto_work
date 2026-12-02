# bn3_bn4 · forward · NCHW

Ροή: **tilemind_flow**.

batch normalization. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 20 μετρήσεις: NUMERICAL_FAIL 15, PASS 5 |
| `rvv/` | οι 14 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 43.572.171 | `simple (11-17)` | 32 |
| L2_V1024 | 47.689.419 | `simple (11-17)` | 32 |
| L4_V2048 | 43.181.591 | `simple (11-17)` | 32 |
| L2_V4096 | 47.662.041 | `simple (11-17)` | 32 |
| L4_V4096 | 43.177.035 | `simple (11-17)` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
