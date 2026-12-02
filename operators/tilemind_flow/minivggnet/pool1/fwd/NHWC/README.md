# pool1 · forward · NHWC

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
| L4_V512 | 4.653.253 | `simple` | 32 |
| L2_V1024 | 4.440.871 | `simple` | 32 |
| L4_V2048 | 3.345.179 | `simple` | 32 |
| L2_V4096 | 4.434.163 | `simple` | 32 |
| L4_V4096 | 3.348.053 | `simple` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
