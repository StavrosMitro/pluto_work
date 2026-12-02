# conv1_2 · backward ως προς τα βάρη (dWeights) · NCHW

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 69 μετρήσεις: PASS 52, TIMEOUT 17 |
| `rvv/` | οι 61 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 349.784.941 | `direct_gather_untiled_m2_rows13` | 32 |
| L2_V1024 | 279.140.730 | `direct_gather_untiled_m2_rows13` | 32 |
| L4_V2048 | 182.645.118 | `packed_full_batch_m1_rows16` | 32 |
| L2_V4096 | 180.786.825 | `packed_tiled_m1_rows16` | 32 |
| L4_V4096 | 137.424.673 | `packed_full_batch_m1_rows16` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
