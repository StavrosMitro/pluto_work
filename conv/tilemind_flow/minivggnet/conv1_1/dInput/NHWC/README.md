# conv1_1 · backward ως προς την είσοδο (dInput) · NHWC

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 105 μετρήσεις: TIMEOUT 96, PASS 9 |
| `rvv/` | οι 35 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V1024 | 98.711.267 | `m1_un1_uh10_uw3_ur3_us3_upc2_uvk1_db` | 32 |
| L4_V2048 | 92.028.521 | `m1_un1_uh10_uw3_ur3_us3_upc2_uvk1_db` | 32 |
| L2_V4096 | 98.163.885 | `m1_un1_uh10_uw3_ur3_us3_upc2_uvk1_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
