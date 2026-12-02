# conv2_2 · backward ως προς τα βάρη (dWeights) · NCHW

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 88 μετρήσεις: PASS 68, TIMEOUT 20 |
| `rvv/` | οι 76 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 275.046.594 | `m2_rows13_strips1` | 32 |
| L2_V1024 | 200.409.244 | `m2_rows13_strips1` | 32 |
| L4_V2048 | 123.341.951 | `packed_tiled_m1_rows16` | 32 |
| L2_V4096 | 118.540.531 | `packed_tiled_m1_rows16` | 32 |
| L4_V4096 | 85.414.336 | `packed_tiled_m1_rows16` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
