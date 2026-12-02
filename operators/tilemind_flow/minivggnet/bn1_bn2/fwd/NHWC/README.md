# bn1_bn2 · forward · NHWC

Ροή: **tilemind_flow**.

batch normalization. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 5 μετρήσεις: PASS 5 |
| `rvv/` | οι 4 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) (δεν σώθηκε tiled έξοδος: εδώ είναι το scalar input του Pluto) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 113.159.149 | `simple (11-17)` | 32 |
| L2_V1024 | 112.133.932 | `simple (11-17)` | 32 |
| L4_V2048 | 109.330.989 | `simple (11-17)` | 32 |
| L2_V4096 | 112.136.632 | `simple (11-17)` | 32 |
| L4_V4096 | 109.337.977 | `simple (11-17)` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
