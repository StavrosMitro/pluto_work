# bn5 · forward · NC

Ροή: **tilemind_flow**.

batch normalization. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 23 μετρήσεις: NUMERICAL_FAIL 18, PASS 5 |
| `rvv/` | οι 16 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 1.100.935 | `simple (11-17)` | 32 |
| L2_V1024 | 1.053.885 | `simple (11-17)` | 32 |
| L4_V2048 | 1.037.352 | `simple (11-17)` | 32 |
| L2_V4096 | 1.037.565 | `simple (11-17)` | 32 |
| L4_V4096 | 1.027.073 | `simple (11-17)` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
