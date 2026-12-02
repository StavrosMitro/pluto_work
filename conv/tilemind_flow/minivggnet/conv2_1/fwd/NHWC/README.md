# conv2_1 · forward · NHWC

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 138 μετρήσεις: PASS 138 |
| `rvv/` | οι 138 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V1024 | 41.973.930 | `v1024_m2_un1_uh3_uw4_ur3_us3_upc2_uvk1_db` | 32 |
| L4_V2048 | 22.167.576 | `v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` | 32 |
| L2_V4096 | 41.284.870 | `v4096_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
