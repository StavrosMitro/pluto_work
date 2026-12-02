# conv1_1 · backward ως προς την είσοδο (dInput) · FLAT

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 130 μετρήσεις: PASS 129, TIMEOUT 1 |
| `rvv/` | οι 130 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V1024 | 20.953.949 | `v1024_m4_un1_uk3_ur3_us3_uvt2_sp` | 32 |
| L4_V2048 | 12.569.005 | `v2048_m4_un1_uk3_ur3_us3_uvt2_sp` | 32 |
| L2_V4096 | 19.831.152 | `v4096_m4_un1_uk3_ur3_us3_uvt2_sp` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
