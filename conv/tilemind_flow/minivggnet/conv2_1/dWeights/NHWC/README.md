# conv2_1 · backward ως προς τα βάρη (dWeights) · NHWC

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 45 μετρήσεις: PASS 45 |
| `rvv/` | οι 45 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V1024 | 42.590.207 | `v1024_m2_ur3_us3_uc1_upw2_uvk1_db` | 32 |
| L4_V2048 | 22.255.674 | `v2048_m1_ur3_us3_uc3_upw2_uvk1_db` | 32 |
| L2_V4096 | 40.396.119 | `v4096_m1_ur3_us3_uc3_upw2_uvk1_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
