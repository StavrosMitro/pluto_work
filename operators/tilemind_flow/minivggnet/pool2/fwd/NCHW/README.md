# pool2 · forward · NCHW

Ροή: **tilemind_flow**.

max pooling 2×2/2. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 77 μετρήσεις: TIMEOUT 68, PASS 9 |
| `rvv/` | οι 19 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 4.836.693 | `simple` | 32 |
| L2_V1024 | 5.901.616 | `simple` | 32 |
| L4_V2048 | 4.951.371 | `simple` | 32 |
| L2_V4096 | 5.898.015 | `simple` | 32 |
| L4_V4096 | 4.944.744 | `simple` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
