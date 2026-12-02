# conv2_1 · backward ως προς την είσοδο (dInput) · NHWC

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 102 μετρήσεις: PASS 102 |
| `rvv/` | οι 102 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V1024 | 47.035.823 | `v1024_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` | 32 |
| L4_V2048 | 32.251.191 | `v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` | 32 |
| L2_V4096 | 46.727.136 | `v4096_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
