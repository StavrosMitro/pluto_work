# softmax · forward · NC

Ροή: **handwritten**.

softmax + cross entropy. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 5 μετρήσεις: PASS 5 |
| `rvv/` | οι 1 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 695.957 | `manual` | 32 |
| L2_V1024 | 694.820 | `manual` | 32 |
| L4_V2048 | 650.932 | `manual` | 32 |
| L2_V4096 | 673.829 | `manual` | 32 |
| L4_V4096 | 643.823 | `manual` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
